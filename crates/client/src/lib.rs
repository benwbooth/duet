//! duet for native apps (the iOS app in acorn): the library, one open book
//! ([`DuetBook`]: chapters, what's being said when, where a sentence is in the
//! recording, saving your place), and books kept on the device to read and
//! hear offline. The reading logic is duet-common's, the same the web reader
//! uses; this crate only fetches, keeps and answers.

use duet_common::reading::{self, SyncIndex};
use duet_common::{Asset, AssetKind, BookLayout, Chapter, Position, ReadMode, SyncMap, WorkDetail, WorkSummary};
use std::path::{Path, PathBuf};
use std::sync::{Arc, Mutex, OnceLock};
use std::time::Duration;

#[cfg(feature = "uniffi")]
uniffi::setup_scaffolding!();

#[derive(Debug, thiserror::Error)]
#[cfg_attr(feature = "uniffi", derive(uniffi::Error))]
pub enum DuetError {
    #[error("Can't reach duet's server: {message}")]
    Offline { message: String },
    #[error("{message}")]
    Failed { message: String },
}

fn failed(e: impl std::fmt::Display) -> DuetError {
    DuetError::Failed { message: e.to_string() }
}

fn runtime() -> &'static tokio::runtime::Runtime {
    static RT: OnceLock<tokio::runtime::Runtime> = OnceLock::new();
    RT.get_or_init(|| {
        let _ = rustls::crypto::ring::default_provider().install_default();
        tokio::runtime::Builder::new_multi_thread().worker_threads(2).thread_name("duet-client").enable_all().build().expect("tokio runtime")
    })
}

// ---- what the app sees (UniFFI can't carry usize or chrono, so these are the app's copies) ----

#[derive(Debug, Clone)]
#[cfg_attr(feature = "uniffi", derive(uniffi::Record))]
pub struct BookSummary {
    pub id: i64,
    pub title: String,
    pub author: String,
    pub series: String,
    pub series_index: Option<f64>,
    pub year: Option<i32>,
    pub has_ebook: bool,
    pub has_audiobook: bool,
    pub has_sync: bool,
    /// Absolute (or a local file when kept offline).
    pub cover_url: String,
    pub progress: f64,
    pub kept: bool,
}

#[derive(Debug, Clone)]
#[cfg_attr(feature = "uniffi", derive(uniffi::Record))]
pub struct Edition {
    pub id: i64,
    /// "ebook" or "audiobook".
    pub kind: String,
    pub format: String,
    pub origin: String,
    pub label: String,
    pub duration: f64,
    pub tracks: u32,
}

#[derive(Debug, Clone)]
#[cfg_attr(feature = "uniffi", derive(uniffi::Record))]
pub struct TocItem {
    pub title: String,
    pub chapter: u32,
    pub depth: u32,
}

#[derive(Debug, Clone)]
#[cfg_attr(feature = "uniffi", derive(uniffi::Record))]
pub struct TrackItem {
    pub index: u32,
    pub title: String,
    pub duration: f64,
    /// To play: absolute, or a file:// address when kept offline.
    pub url: String,
}

#[derive(Debug, Clone, Default)]
#[cfg_attr(feature = "uniffi", derive(uniffi::Record))]
pub struct Place {
    pub chapter: u32,
    pub sentence: u32,
    pub track: u32,
    pub seconds: f64,
    pub fraction: f64,
}

#[derive(Debug, Clone)]
#[cfg_attr(feature = "uniffi", derive(uniffi::Record))]
pub struct BookInfo {
    pub id: i64,
    pub title: String,
    pub author: String,
    pub series: String,
    pub description: String,
    pub year: Option<i32>,
    pub cover_url: String,
    pub editions: Vec<Edition>,
    pub ebook: Option<i64>,
    pub audio: Option<i64>,
    /// "chapters", "images" (comics, PDF) or "unsupported".
    pub mode: String,
    pub chapters: u32,
    pub pages: u32,
    pub toc: Vec<TocItem>,
    pub tracks: Vec<TrackItem>,
    pub synced: bool,
    pub place: Place,
    pub kept: bool,
}

#[derive(Debug, Clone)]
#[cfg_attr(feature = "uniffi", derive(uniffi::Record))]
pub struct ChapterDoc {
    pub index: u32,
    /// Every sentence in `<span class="s" data-s="N">`.
    pub html: String,
    pub sentences: u32,
    /// Load the HTML against this (the server, or the kept book's folder).
    pub base_url: String,
}

/// The sentence being spoken, and its word when word times are known (-1 not).
#[derive(Debug, Clone)]
#[cfg_attr(feature = "uniffi", derive(uniffi::Record))]
pub struct Spoken {
    pub chapter: u32,
    pub sentence: u32,
    pub word: i32,
    pub start: f64,
    pub end: f64,
}

#[derive(Debug, Clone)]
#[cfg_attr(feature = "uniffi", derive(uniffi::Record))]
pub struct AudioPlace {
    pub track: u32,
    pub seconds: f64,
    /// Synced exactly (false: estimated from the sentences around it).
    pub exact: bool,
}

/// Told about a download's progress.
#[cfg_attr(feature = "uniffi", uniffi::export(with_foreign))]
pub trait KeepListener: Send + Sync {
    /// `done` of `total` files; `finished` when it's all there (or `error` set).
    fn progress(&self, work: i64, done: u32, total: u32, finished: bool, error: String);
}

fn edition_label(a: &Asset) -> String {
    let what = match (a.kind, a.origin.as_str()) {
        (AssetKind::Audiobook, "generated") => "Full cast".to_string(),
        (AssetKind::Audiobook, _) => "Narrated".to_string(),
        (AssetKind::Ebook, "generated") => "From the audiobook".to_string(),
        (AssetKind::Ebook, _) => a.format.to_uppercase(),
    };
    let size = if a.kind == AssetKind::Audiobook {
        a.duration_secs.map(|d| format!(" · {}h {:02}m", (d / 3600.0) as u64, (d / 60.0) as u64 % 60)).unwrap_or_default()
    } else {
        String::new()
    };
    format!("{what}{size}")
}

// ---- the server ----

#[cfg_attr(feature = "uniffi", derive(uniffi::Object))]
pub struct DuetClient {
    base: String,
    http: reqwest::Client,
    /// Books kept offline live here, one folder per work.
    dir: PathBuf,
}

#[cfg_attr(feature = "uniffi", uniffi::export(async_runtime = "tokio"))]
impl DuetClient {
    /// `base_url`: duet's server; `data_dir`: where kept books go.
    #[cfg_attr(feature = "uniffi", uniffi::constructor)]
    pub fn new(base_url: String, data_dir: String) -> Arc<Self> {
        let _ = runtime();
        let http = reqwest::Client::builder().connect_timeout(Duration::from_secs(10)).timeout(Duration::from_secs(60)).build().expect("http client");
        let dir = PathBuf::from(data_dir).join("books");
        let _ = std::fs::create_dir_all(&dir);
        Arc::new(DuetClient { base: base_url.trim_end_matches('/').to_string(), http, dir })
    }

    pub fn base_url(&self) -> String {
        self.base.clone()
    }

    /// Every book; when the server can't be reached, the kept ones.
    pub async fn library(&self) -> Result<Vec<BookSummary>, DuetError> {
        let kept = self.kept_ids();
        match self.get_json::<Vec<WorkSummary>>("/api/library").await {
            Ok(works) => Ok(works.into_iter().map(|w| self.summary(w, &kept)).collect()),
            Err(e) => {
                let local: Vec<BookSummary> = kept
                    .iter()
                    .filter_map(|id| read_json::<WorkDetail>(&self.dir.join(id.to_string()).join("work.json")))
                    .map(|d| {
                        let progress = read_json::<Position>(&self.dir.join(d.id.to_string()).join("position.json")).map(|p| p.fraction).unwrap_or(0.0);
                        let s = WorkSummary {
                            id: d.id,
                            title: d.title.clone(),
                            author: d.author.clone(),
                            series: d.series.clone(),
                            series_index: d.series_index,
                            year: d.year,
                            has_ebook: d.assets.iter().any(|a| a.kind == AssetKind::Ebook),
                            has_audiobook: d.assets.iter().any(|a| a.kind == AssetKind::Audiobook),
                            has_narration: false,
                            has_cast: false,
                            has_sync: d.has_sync,
                            cover_url: d.cover_url.clone(),
                            progress: Some(progress),
                        };
                        self.summary(s, &kept)
                    })
                    .collect();
                if local.is_empty() { Err(e) } else { Ok(local) }
            }
        }
    }

    /// Open a book (the editions it opens with, its layout and sync map).
    pub async fn open(self: Arc<Self>, work: i64) -> Result<Arc<DuetBook>, DuetError> {
        DuetBook::open(self, work, None, None).await
    }

    /// Open a book with chosen editions (0 = the usual choice).
    pub async fn open_with(self: Arc<Self>, work: i64, ebook: i64, audio: i64) -> Result<Arc<DuetBook>, DuetError> {
        DuetBook::open(self, work, (ebook > 0).then_some(ebook), (audio > 0).then_some(audio)).await
    }

    /// Ask the server to look for new books in its folders.
    pub async fn scan(&self) -> Result<(), DuetError> {
        let resp = self.http.post(self.url("/api/library/scan")).send().await.map_err(offline)?;
        if resp.status().is_success() { Ok(()) } else { Err(failed(resp.status())) }
    }

    pub fn is_kept(&self, work: i64) -> bool {
        self.dir.join(work.to_string()).join("complete").exists()
    }

    /// Keep a book on the device: its editions as it opens, every chapter
    /// (with pictures), the recording and the sync map.
    pub fn keep(self: Arc<Self>, work: i64, listener: Arc<dyn KeepListener>) {
        runtime().spawn(async move {
            let result = self.clone().download(work, listener.clone()).await;
            if let Err(e) = result {
                listener.progress(work, 0, 0, true, e.to_string());
            }
        });
    }

    /// Delete a kept book (your place stays on the server).
    pub fn forget(&self, work: i64) {
        let _ = std::fs::remove_dir_all(self.dir.join(work.to_string()));
    }
}

impl DuetClient {
    fn url(&self, path: &str) -> String {
        if path.starts_with("http") { path.to_string() } else { format!("{}{path}", self.base) }
    }

    async fn get_json<T: serde::de::DeserializeOwned>(&self, path: &str) -> Result<T, DuetError> {
        let resp = self.http.get(self.url(path)).send().await.map_err(offline)?;
        if !resp.status().is_success() {
            return Err(failed(format!("{} ({})", resp.status(), path)));
        }
        resp.json().await.map_err(failed)
    }

    async fn get_bytes(&self, path: &str) -> Result<Vec<u8>, DuetError> {
        self.get_typed(path).await.map(|(b, _)| b)
    }

    /// The bytes and their content type.
    async fn get_typed(&self, path: &str) -> Result<(Vec<u8>, String), DuetError> {
        let resp = self.http.get(self.url(path)).timeout(Duration::from_secs(1800)).send().await.map_err(offline)?;
        if !resp.status().is_success() {
            return Err(failed(format!("{} ({})", resp.status(), path)));
        }
        let kind = resp.headers().get(reqwest::header::CONTENT_TYPE).and_then(|v| v.to_str().ok()).unwrap_or("").to_string();
        Ok((resp.bytes().await.map_err(offline)?.to_vec(), kind))
    }

    fn kept_ids(&self) -> Vec<i64> {
        std::fs::read_dir(&self.dir)
            .into_iter()
            .flatten()
            .flatten()
            .filter(|e| e.path().join("complete").exists())
            .filter_map(|e| e.file_name().to_str()?.parse().ok())
            .collect()
    }

    fn summary(&self, w: WorkSummary, kept: &[i64]) -> BookSummary {
        let is_kept = kept.contains(&w.id);
        let local_cover = self.dir.join(w.id.to_string()).join("cover.jpg");
        let cover_url = if is_kept && local_cover.exists() { file_url(&local_cover) } else { w.cover_url.as_deref().map(|u| self.url(u)).unwrap_or_default() };
        BookSummary {
            id: w.id,
            title: w.title,
            author: w.author.unwrap_or_default(),
            series: w.series.unwrap_or_default(),
            series_index: w.series_index,
            year: w.year,
            has_ebook: w.has_ebook,
            has_audiobook: w.has_audiobook,
            has_sync: w.has_sync,
            cover_url,
            progress: w.progress.unwrap_or(0.0),
            kept: is_kept,
        }
    }

    async fn download(self: Arc<Self>, work: i64, listener: Arc<dyn KeepListener>) -> Result<(), DuetError> {
        let book = DuetBook::open(self.clone(), work, None, None).await?;
        let dir = self.dir.join(work.to_string());
        let _ = std::fs::remove_file(dir.join("complete"));
        std::fs::create_dir_all(dir.join("res")).map_err(failed)?;
        std::fs::create_dir_all(dir.join("audio")).map_err(failed)?;
        let (detail, layout, sync_map, ebook, audio) = {
            let st = book.state.lock().unwrap();
            (st.detail.clone(), st.layout.clone(), st.sync_map.clone(), st.ebook.clone(), st.audio.clone())
        };
        write_json(&dir.join("work.json"), &detail);
        write_json(&dir.join("editions.json"), &serde_json::json!({ "ebook": ebook.as_ref().map(|a| a.id), "audio": audio.as_ref().map(|a| a.id) }));
        if let Some(l) = &layout {
            write_json(&dir.join("layout.json"), l);
        }
        if let Some(m) = &sync_map {
            write_json(&dir.join("sync.json"), m);
        }
        if let Some(cover) = &detail.cover_url {
            if let Ok(bytes) = self.get_bytes(cover).await {
                let _ = std::fs::write(dir.join("cover.jpg"), bytes);
            }
        }
        let chapters = match (&ebook, &layout) {
            (Some(_), Some(l)) if l.mode == ReadMode::Chapters => l.chapters,
            _ => 0,
        };
        let tracks = audio.as_ref().map(|a| a.tracks.clone()).unwrap_or_default();
        let total = (chapters + tracks.len()) as u32;
        let mut done = 0u32;
        listener.progress(work, done, total, false, String::new());
        // Chapters, with their pictures kept beside them.
        if let Some(e) = &ebook {
            for n in 0..chapters {
                let ch: Chapter = self.get_json(&format!("/api/assets/{}/chapters/{n}", e.id)).await?;
                let prefix = format!("/api/assets/{}/res/", e.id);
                let mut html = ch.html.clone();
                for path in resource_paths(&ch.html, &prefix) {
                    let local = dir.join("res").join(path.replace("%20", " "));
                    if !local.exists() {
                        if let Ok(bytes) = self.get_bytes(&format!("{prefix}{path}")).await {
                            if let Some(p) = local.parent() {
                                let _ = std::fs::create_dir_all(p);
                            }
                            let _ = std::fs::write(&local, bytes);
                        }
                    }
                }
                html = html.replace(&prefix, "res/");
                write_json(&dir.join(format!("chapter-{n}.json")), &Chapter { index: ch.index, html, sentences: ch.sentences });
                done += 1;
                listener.progress(work, done, total, false, String::new());
            }
        }
        // The recording, track by track.
        for t in &tracks {
            // Named with its real extension: players tell a local file's format by it.
            if kept_track(&dir, t.index as usize).is_none() {
                let (bytes, kind) = self.get_typed(&t.url).await?;
                let ext = match kind.as_str() {
                    k if k.contains("mp4") || k.contains("m4a") || k.contains("m4b") || k.contains("aac") => "m4a",
                    k if k.contains("ogg") || k.contains("opus") => "ogg",
                    k if k.contains("flac") => "flac",
                    k if k.contains("wav") => "wav",
                    _ => "mp3",
                };
                let file = dir.join("audio").join(format!("{}.{ext}", t.index));
                let tmp = file.with_extension("part");
                std::fs::write(&tmp, bytes).map_err(failed)?;
                std::fs::rename(&tmp, &file).map_err(failed)?;
            }
            done += 1;
            listener.progress(work, done, total, false, String::new());
        }
        std::fs::write(dir.join("complete"), b"").map_err(failed)?;
        listener.progress(work, total, total, true, String::new());
        Ok(())
    }
}

fn offline(e: reqwest::Error) -> DuetError {
    DuetError::Offline { message: e.without_url().to_string() }
}

fn read_json<T: serde::de::DeserializeOwned>(path: &Path) -> Option<T> {
    std::fs::read_to_string(path).ok().and_then(|t| serde_json::from_str(&t).ok())
}

fn write_json<T: serde::Serialize>(path: &Path, value: &T) {
    if let Ok(text) = serde_json::to_string(value) {
        let tmp = path.with_extension("tmp");
        if std::fs::write(&tmp, text).is_ok() {
            let _ = std::fs::rename(tmp, path);
        }
    }
}

/// A kept track's file ("3.mp3", "3.m4a"…).
fn kept_track(dir: &Path, index: usize) -> Option<PathBuf> {
    let prefix = format!("{index}.");
    std::fs::read_dir(dir.join("audio")).ok()?.flatten().map(|e| e.path()).find(|p| {
        p.file_name().and_then(|n| n.to_str()).is_some_and(|n| n.starts_with(&prefix) && !n.ends_with(".part"))
    })
}

fn file_url(p: &Path) -> String {
    format!("file://{}", p.to_string_lossy().replace(' ', "%20"))
}

/// The resource paths a chapter's HTML points at (after `prefix`).
fn resource_paths(html: &str, prefix: &str) -> Vec<String> {
    let mut out = Vec::new();
    let mut rest = html;
    while let Some(i) = rest.find(prefix) {
        rest = &rest[i + prefix.len()..];
        let end = rest.find(['"', '\'', ')', ' ', '?', '#']).unwrap_or(rest.len());
        let path = &rest[..end];
        if !path.is_empty() && !path.contains("..") && !out.iter().any(|p| p == path) {
            out.push(path.to_string());
        }
    }
    out
}

// ---- one open book ----

struct BookState {
    detail: WorkDetail,
    ebook: Option<Asset>,
    audio: Option<Asset>,
    layout: Option<BookLayout>,
    sync_map: Option<SyncMap>,
    index: SyncIndex,
    /// Sentence counts of the chapters seen (for estimates).
    sentences: std::collections::HashMap<usize, usize>,
    place: Position,
    last_saved: Option<std::time::Instant>,
}

#[cfg_attr(feature = "uniffi", derive(uniffi::Object))]
pub struct DuetBook {
    client: Arc<DuetClient>,
    work: i64,
    /// The kept copy's folder, when the book is kept offline.
    local: Option<PathBuf>,
    state: Mutex<BookState>,
}

impl DuetBook {
    async fn open(client: Arc<DuetClient>, work: i64, want_e: Option<i64>, want_a: Option<i64>) -> Result<Arc<Self>, DuetError> {
        let dir = client.dir.join(work.to_string());
        let kept = dir.join("complete").exists();
        // Online first (the place may have moved on elsewhere); the kept copy when offline.
        let online: Result<WorkDetail, DuetError> = client.get_json(&format!("/api/works/{work}")).await;
        let (detail, local) = match online {
            Ok(d) => (d, kept.then(|| dir.clone())),
            Err(e) if kept => (read_json::<WorkDetail>(&dir.join("work.json")).ok_or(e)?, Some(dir.clone())),
            Err(e) => return Err(e),
        };
        // The kept copy is of particular editions; use those when it's what plays.
        let kept_editions: Option<serde_json::Value> = local.as_ref().and_then(|d| read_json(&d.join("editions.json")));
        let kept_e = kept_editions.as_ref().and_then(|v| v["ebook"].as_i64());
        let kept_a = kept_editions.as_ref().and_then(|v| v["audio"].as_i64());
        let (open_e, open_a) = reading::opening_editions(&detail, (None, None));
        let pick = |want: Option<i64>, kind: AssetKind| want.and_then(|w| detail.assets.iter().find(|a| a.id == w && a.kind == kind).cloned());
        let ebook = pick(want_e.or(kept_e).or(open_e), AssetKind::Ebook);
        // The synced pairing, when the chosen ebook has one.
        let pairs: Vec<(i64, i64)> = client.get_json(&format!("/api/works/{work}/sync")).await.unwrap_or_default();
        let audio = pick(want_a.or(kept_a), AssetKind::Audiobook)
            .or_else(|| reading::pick_audio(&detail.assets, ebook.as_ref().map(|e| e.id), &pairs).filter(|_| want_a.is_none() && kept_a.is_none() && open_a.is_some()))
            .or_else(|| pick(open_a, AssetKind::Audiobook));
        let use_local = local.as_ref().filter(|_| ebook.as_ref().map(|e| e.id) == kept_e || audio.as_ref().map(|a| a.id) == kept_a).cloned();
        let layout: Option<BookLayout> = match &ebook {
            Some(e) => match &use_local {
                Some(d) if Some(e.id) == kept_e => read_json(&d.join("layout.json")),
                _ => client.get_json(&format!("/api/assets/{}/layout", e.id)).await.ok(),
            },
            None => None,
        };
        let sync_map: Option<SyncMap> = match (&ebook, &audio) {
            (Some(e), Some(a)) => match &use_local {
                Some(d) if Some(e.id) == kept_e && Some(a.id) == kept_a => read_json(&d.join("sync.json")),
                _ => client.get_json::<Option<SyncMap>>(&format!("/api/works/{work}/sync?ebook={}&audio={}", e.id, a.id)).await.ok().flatten(),
            },
            _ => None,
        };
        // Your place: the server's, or the kept one when it's newer (read offline).
        let server_place = detail.position.clone();
        let local_place: Option<Position> = local.as_ref().and_then(|d| read_json(&d.join("position.json")));
        let place = match (server_place, local_place) {
            (Some(s), Some(l)) => if l.updated_at > s.updated_at { l } else { s },
            (s, l) => s.or(l).unwrap_or_default(),
        };
        let index = SyncIndex::new(sync_map.as_ref().map(|m| m.spans.clone()).unwrap_or_default());
        Ok(Arc::new(DuetBook {
            client,
            work,
            local: use_local,
            state: Mutex::new(BookState { detail, ebook, audio, layout, sync_map, index, sentences: Default::default(), place, last_saved: None }),
        }))
    }

    fn track_url(&self, audio: &Asset, index: usize) -> String {
        if let Some(f) = self.local.as_ref().and_then(|d| kept_track(d, index)) {
            return file_url(&f);
        }
        audio.tracks.get(index).map(|t| self.client.url(&t.url)).unwrap_or_default()
    }
}

#[cfg_attr(feature = "uniffi", uniffi::export(async_runtime = "tokio"))]
impl DuetBook {
    pub fn info(&self) -> BookInfo {
        let st = self.state.lock().unwrap();
        let d = &st.detail;
        let tracks = st
            .audio
            .as_ref()
            .map(|a| a.tracks.iter().enumerate().map(|(i, t)| TrackItem { index: i as u32, title: t.title.clone(), duration: t.duration_secs, url: self.track_url(a, i) }).collect())
            .unwrap_or_default();
        let cover = self.local.as_ref().map(|l| l.join("cover.jpg")).filter(|p| p.exists());
        BookInfo {
            id: d.id,
            title: d.title.clone(),
            author: d.author.clone().unwrap_or_default(),
            series: d.series.clone().unwrap_or_default(),
            description: d.description.clone().unwrap_or_default(),
            year: d.year,
            cover_url: cover.map(|c| file_url(&c)).or_else(|| d.cover_url.as_deref().map(|u| self.client.url(u))).unwrap_or_default(),
            editions: d
                .assets
                .iter()
                .map(|a| Edition {
                    id: a.id,
                    kind: a.kind.as_str().into(),
                    format: a.format.clone(),
                    origin: a.origin.clone(),
                    label: edition_label(a),
                    duration: a.duration_secs.unwrap_or(0.0),
                    tracks: a.tracks.len() as u32,
                })
                .collect(),
            ebook: st.ebook.as_ref().map(|a| a.id),
            audio: st.audio.as_ref().map(|a| a.id),
            mode: match st.layout.as_ref().map(|l| l.mode) {
                Some(ReadMode::Chapters) => "chapters",
                Some(ReadMode::Images) => "images",
                Some(ReadMode::Unsupported) => "unsupported",
                None => "",
            }
            .into(),
            chapters: st.layout.as_ref().map(|l| l.chapters as u32).unwrap_or(0),
            pages: st.layout.as_ref().map(|l| l.pages as u32).unwrap_or(0),
            toc: st.layout.as_ref().map(|l| l.toc.iter().map(|t| TocItem { title: t.title.clone(), chapter: t.chapter as u32, depth: t.depth as u32 }).collect()).unwrap_or_default(),
            tracks,
            synced: !st.index.is_empty(),
            place: place(&st.place),
            kept: self.local.is_some(),
        }
    }

    /// A chapter's HTML (from the kept copy when there is one).
    pub async fn chapter(&self, n: u32) -> Result<ChapterDoc, DuetError> {
        let ebook = self.state.lock().unwrap().ebook.clone().ok_or_else(|| failed("No ebook"))?;
        let (ch, base) = match self.local.as_ref().and_then(|d| read_json::<Chapter>(&d.join(format!("chapter-{n}.json"))).map(|c| (c, d.clone()))) {
            Some((c, d)) => (c, file_url(&d) + "/"),
            None => (self.client.get_json::<Chapter>(&format!("/api/assets/{}/chapters/{n}", ebook.id)).await?, self.client.base.clone() + "/"),
        };
        self.state.lock().unwrap().sentences.insert(ch.index, ch.sentences);
        Ok(ChapterDoc { index: ch.index as u32, html: ch.html, sentences: ch.sentences as u32, base_url: base })
    }

    /// What's being said at `seconds` into `track` (None: nothing synced there).
    pub fn spoken_at(&self, track: u32, seconds: f64) -> Option<Spoken> {
        let st = self.state.lock().unwrap();
        let sp = st.index.at(track as usize, seconds)?;
        let word = if sp.words.is_empty() { -1 } else { sp.words.partition_point(|w| *w <= seconds + 0.02) as i32 - 1 };
        Some(Spoken { chapter: sp.chapter as u32, sentence: sp.sentence as u32, word, start: sp.start, end: sp.end })
    }

    /// Where a sentence is read in the recording: exactly when synced, else estimated.
    pub fn audio_for(&self, chapter: u32, sentence: u32) -> Option<AudioPlace> {
        let st = self.state.lock().unwrap();
        if let Some(sp) = st.index.of(chapter as usize, sentence as usize) {
            return Some(AudioPlace { track: sp.track as u32, seconds: sp.start, exact: true });
        }
        let audio = st.audio.as_ref()?;
        let lengths: Vec<f64> = audio.tracks.iter().map(|t| t.duration_secs).collect();
        let n = st.sentences.get(&(chapter as usize)).copied().unwrap_or(sentence as usize + 1);
        // Without any sync, a chapter's track by its title (when tracks are named after chapters).
        if st.index.is_empty() {
            let title = st.layout.as_ref().and_then(|l| l.toc.iter().find(|t| t.chapter == chapter as usize)).map(|t| t.title.clone()).unwrap_or_default();
            let track = reading::track_for_chapter(&title, &audio.tracks)?;
            return Some(AudioPlace { track: track as u32, seconds: lengths[track] * sentence as f64 / n.max(1) as f64, exact: false });
        }
        st.index.estimate(chapter as usize, sentence as usize, n, &lengths).map(|(t, s)| AudioPlace { track: t as u32, seconds: s, exact: false })
    }

    /// Note your place: kept on the device at once, sent to the server at most
    /// every few seconds (`now` sends it straight away, e.g. on leaving).
    pub fn set_place(self: Arc<Self>, chapter: u32, sentence: u32, track: u32, seconds: f64, now: bool) {
        let (position, send) = {
            let mut st = self.state.lock().unwrap();
            let fraction = reading::position_fraction(st.audio.as_ref(), st.layout.as_ref(), chapter as usize, sentence as usize, track as usize, seconds);
            st.place = Position { chapter: chapter as usize, sentence: sentence as usize, track: track as usize, seconds, fraction, updated_at: None };
            let due = now || st.last_saved.is_none_or(|t| t.elapsed() > Duration::from_secs(5));
            if due {
                st.last_saved = Some(std::time::Instant::now());
            }
            (st.place.clone(), due)
        };
        if let Some(d) = &self.local {
            write_json(&d.join("position.json"), &position);
        }
        if send {
            let me = self.clone();
            runtime().spawn(async move {
                let _ = me.client.http.put(me.client.url(&format!("/api/works/{}/position", me.work))).json(&position).send().await;
            });
        }
    }

    pub fn place(&self) -> Place {
        place(&self.state.lock().unwrap().place)
    }

    /// The editions this book opens with from now on (on every device).
    pub fn make_default(&self, edition: i64) {
        let (client, work) = (self.client.clone(), self.work);
        runtime().spawn(async move {
            let _ = client.http.put(client.url(&format!("/api/works/{work}/default-edition"))).json(&serde_json::json!({ "asset": edition })).send().await;
        });
    }
}

fn place(p: &Position) -> Place {
    Place { chapter: p.chapter as u32, sentence: p.sentence as u32, track: p.track as u32, seconds: p.seconds, fraction: p.fraction }
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn finds_resources() {
        let html = r#"<img src="/api/assets/4/res/OEBPS/img%201.jpg"><img src='/api/assets/4/res/a.png?x'>"#;
        assert_eq!(resource_paths(html, "/api/assets/4/res/"), vec!["OEBPS/img%201.jpg", "a.png"]);
    }
}
