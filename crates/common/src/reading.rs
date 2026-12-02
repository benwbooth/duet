//! Reading and listening logic shared by every duet front end (the web UI and the iOS app):
//! which editions a book opens with, and the sync map as an index from audio times to sentences
//! and back (with estimates for sentences not synced yet).

use crate::{Asset, AssetKind, SyncSpan, Track, WorkDetail};

/// Ebook formats the server renders as chapters.
pub const READABLE: [&str; 7] = ["epub", "txt", "md", "html", "htm", "xhtml", "transcript"];

pub fn readable(a: &Asset) -> bool {
    READABLE.contains(&a.format.as_str())
}

/// The edition to read: an original EPUB or text first, then a generated one, then PDF, then
/// anything (shown as needing conversion).
pub fn pick_ebook(assets: &[Asset]) -> Option<Asset> {
    let ebooks = || assets.iter().filter(|a| a.kind == AssetKind::Ebook);
    ebooks()
        .find(|a| readable(a) && a.origin != "generated")
        .or_else(|| ebooks().find(|a| readable(a)))
        .or_else(|| ebooks().find(|a| a.format == "pdf"))
        .or_else(|| ebooks().next())
        .cloned()
}

/// The audiobook to play: one synced with the chosen ebook if possible, originals first.
pub fn pick_audio(assets: &[Asset], ebook: Option<i64>, pairs: &[(i64, i64)]) -> Option<Asset> {
    let audio = || assets.iter().filter(|a| a.kind == AssetKind::Audiobook);
    let synced = |a: &&Asset| ebook.is_some_and(|e| pairs.contains(&(e, a.id)));
    audio()
        .filter(synced)
        .min_by_key(|a| a.origin == "generated")
        .or_else(|| audio().min_by_key(|a| a.origin == "generated"))
        .cloned()
}

/// The ebook and recording a book opens with: its default when set (or `remembered`, a choice
/// kept from before defaults were saved on the server), else the best guess.
pub fn opening_editions(w: &WorkDetail, remembered: (Option<i64>, Option<i64>)) -> (Option<i64>, Option<i64>) {
    let (old_e, old_a) = remembered;
    let has = |want: Option<i64>| want.filter(|want| w.assets.iter().any(|a| a.id == *want));
    let e = has(w.default_ebook.or(old_e)).or_else(|| pick_ebook(&w.assets).map(|a| a.id));
    let a = has(w.default_audio.or(old_a)).or_else(|| pick_audio(&w.assets, e, &[]).map(|a| a.id));
    (e, a)
}

/// Sync spans in playback order, for looking up what's being said at a time.
#[derive(Clone, Default)]
pub struct SyncIndex {
    pub by_time: Vec<SyncSpan>,
}

impl SyncIndex {
    /// Whether any of a chapter's sentences are synced.
    pub fn has_chapter(&self, chapter: usize) -> bool {
        self.by_time.iter().any(|sp| sp.chapter == chapter)
    }

    pub fn new(mut spans: Vec<SyncSpan>) -> Self {
        spans.sort_by(|a, b| (a.track, a.start).partial_cmp(&(b.track, b.start)).unwrap());
        SyncIndex { by_time: spans }
    }

    /// Adds newly placed sentences, replacing earlier placements of the same ones.
    pub fn merge(&mut self, new: Vec<SyncSpan>) {
        let fresh: std::collections::HashSet<(usize, usize)> = new.iter().map(|s| (s.chapter, s.sentence)).collect();
        self.by_time.retain(|s| !fresh.contains(&(s.chapter, s.sentence)));
        self.by_time.extend(new);
        self.by_time.sort_by(|a, b| (a.track, a.start).partial_cmp(&(b.track, b.start)).unwrap());
    }

    /// How far past `t` the sync reaches without a gap, on this track.
    pub fn covered_until(&self, track: usize, t: f64) -> f64 {
        let mut reach = t;
        // (A sentence synced before word times were measured counts as not synced yet: it's
        // done again, exactly, as the recording reaches it.)
        for s in self.by_time.iter().filter(|s| s.track == track && s.end >= t - 3.0 && !s.words.is_empty()) {
            if s.start > reach + 6.0 {
                break;
            }
            reach = reach.max(s.end);
        }
        reach
    }

    pub fn at(&self, track: usize, t: f64) -> Option<&SyncSpan> {
        let i = self.by_time.partition_point(|s| (s.track, s.start) <= (track, t + 0.05));
        self.by_time[..i].last().filter(|s| s.track == track && t <= s.end + 2.0)
    }

    pub fn of(&self, chapter: usize, sentence: usize) -> Option<&SyncSpan> {
        self.by_time.iter().find(|s| s.chapter == chapter && s.sentence == sentence)
    }

    pub fn is_empty(&self) -> bool {
        self.by_time.is_empty()
    }

    /// Where in the recording a sentence that isn't synced yet most likely is: between the
    /// nearest synced sentences either side of it in its chapter (by how far it is between them),
    /// or, in a chapter with none, the same way through the track that chapter is read on (the
    /// track found from how other chapters line up with tracks). `n` is the chapter's sentence
    /// count; `tracks` the tracks' lengths.
    pub fn estimate(&self, chapter: usize, sentence: usize, n: usize, tracks: &[f64]) -> Option<(usize, f64)> {
        let mut before: Option<&SyncSpan> = None;
        let mut after: Option<&SyncSpan> = None;
        for sp in self.by_time.iter().filter(|sp| sp.chapter == chapter) {
            if sp.sentence <= sentence && before.is_none_or(|b| sp.sentence > b.sentence) {
                before = Some(sp);
            }
            if sp.sentence >= sentence && after.is_none_or(|a| sp.sentence < a.sentence) {
                after = Some(sp);
            }
        }
        // Times through the whole recording (so a guess can cross from one track into another).
        let start_of = |t: usize| tracks.iter().take(t).sum::<f64>();
        let global = |sp: &SyncSpan| start_of(sp.track) + sp.start;
        let local = |g: f64| -> (usize, f64) {
            let mut left = g.max(0.0);
            for (i, d) in tracks.iter().enumerate() {
                if left < *d || i + 1 == tracks.len() {
                    return (i, left.min(*d));
                }
                left -= d;
            }
            (0, 0.0)
        };
        // How long a sentence usually takes here, from the sentences already timed.
        let per = {
            let mut gaps: Vec<f64> = self
                .by_time
                .windows(2)
                .filter(|w| w[0].chapter == w[1].chapter && w[1].sentence == w[0].sentence + 1 && w[0].track == w[1].track)
                .map(|w| w[1].start - w[0].start)
                .filter(|g| *g > 0.2 && *g < 60.0)
                .collect();
            gaps.sort_by(|a, b| a.total_cmp(b));
            gaps.get(gaps.len() / 2).copied().unwrap_or(4.5)
        };
        match (before, after) {
            (Some(b), Some(a)) if a.sentence > b.sentence => {
                let f = (sentence - b.sentence) as f64 / (a.sentence - b.sentence) as f64;
                return Some(local(global(b) + (global(a) - global(b)) * f));
            }
            (Some(b), Some(_)) => return Some((b.track, b.start)),
            // Only timed sentences further on (or only earlier ones): counted back (or on) from
            // the nearest at the usual pace, rather than jumping to it.
            (None, Some(a)) => return Some(local(global(a) - (a.sentence - sentence) as f64 * per)),
            (Some(b), None) => return Some(local(global(b) + (sentence - b.sentence) as f64 * per)),
            _ => {}
        }
        // The chapter → track offset most of the sync agrees on.
        let mut votes: std::collections::HashMap<i64, usize> = std::collections::HashMap::new();
        for sp in &self.by_time {
            *votes.entry(sp.track as i64 - sp.chapter as i64).or_default() += 1;
        }
        let offset = votes.into_iter().max_by_key(|(_, v)| *v)?.0;
        let track = usize::try_from(chapter as i64 + offset).ok().filter(|t| *t < tracks.len())?;
        Some((track, tracks[track] * sentence as f64 / n.max(1) as f64))
    }
}


/// The words of a chapter or track title that say which one it is: "CHAPTER I: AN UNEXPECTED
/// PARTY" and "Chapter 01 - An Unexpected Party" both come to {unexpected, party}.
pub fn title_words(title: &str) -> std::collections::HashSet<String> {
    const SKIP: &[&str] = &["chapter", "part", "book", "track", "the", "a", "an", "of", "and", "in", "to", "on", "at", "disc", "cd"];
    title
        .split(|c: char| !c.is_alphanumeric())
        .map(str::to_lowercase)
        .filter(|w| !w.is_empty() && !SKIP.contains(&w.as_str()) && !w.chars().all(|c| c.is_ascii_digit()))
        .filter(|w| !w.chars().all(|c| "ivxlc".contains(c)))
        .collect()
}

/// The track a chapter is read on, when the recording's tracks are named after the chapters
/// (most are): the one whose title shares the most words with the chapter's, if just one does.
pub fn track_for_chapter(chapter_title: &str, tracks: &[Track]) -> Option<usize> {
    let want = title_words(chapter_title);
    if want.is_empty() {
        return None;
    }
    let scores: Vec<usize> = tracks.iter().map(|t| title_words(&t.title).intersection(&want).count()).collect();
    let best = *scores.iter().max()?;
    (best > 0 && (best * 2 >= want.len()) && scores.iter().filter(|s| **s == best).count() == 1).then(|| scores.iter().position(|s| *s == best)).flatten()
}


/// How far through a book a place is (0..=1), for the library: by time in the recording when
/// listening, else by page (picture books) or chapter.
pub fn position_fraction(audio: Option<&Asset>, layout: Option<&crate::BookLayout>, chapter: usize, sentence: usize, track: usize, seconds: f64) -> f64 {
    match (audio, layout) {
        (Some(a), _) if a.duration_secs.unwrap_or(0.0) > 0.0 => {
            let before: f64 = a.tracks.iter().take(track).map(|t| t.duration_secs).sum();
            ((before + seconds) / a.duration_secs.unwrap()).clamp(0.0, 1.0)
        }
        (_, Some(l)) if l.mode == crate::ReadMode::Images && l.pages > 0 => ((sentence as f64 + 1.0) / l.pages as f64).clamp(0.0, 1.0),
        (_, Some(l)) if l.chapters > 0 => ((chapter as f64 + 0.5) / l.chapters as f64).clamp(0.0, 1.0),
        _ => 0.0,
    }
}
