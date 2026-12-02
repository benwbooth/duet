//! cargo run -p duet-client --example smoke -- https://duet.example.org DATA_DIR
//! Opens the first synced book, reads a chapter, looks up what's said 60 s in and back again.
use duet_client::DuetClient;

fn main() {
    let a: Vec<String> = std::env::args().skip(1).collect();
    let rt = tokio::runtime::Runtime::new().unwrap();
    let client = DuetClient::new(a[0].clone(), a[1].clone());
    let lib = rt.block_on(client.library()).expect("library");
    println!("{} books", lib.len());
    let w = lib.iter().find(|b| b.has_sync).expect("a synced book");
    let book = rt.block_on(client.clone().open(w.id)).expect("open");
    let info = book.info();
    println!("{} — {}: {} chapters, {} tracks, synced {}, mode {}, at chapter {} sentence {}", info.title, info.author, info.chapters, info.tracks.len(), info.synced, info.mode, info.place.chapter, info.place.sentence);
    let at = book.audio_for(info.place.chapter, info.place.sentence + 5);
    println!("chapter {} sentence {} is at {at:?}", info.place.chapter, info.place.sentence + 5);
    let spoken = at.and_then(|p| book.spoken_at(p.track, p.seconds + 0.5));
    println!("spoken there: {spoken:?}");
    if let Some(s) = spoken {
        let ch = rt.block_on(book.chapter(s.chapter)).expect("chapter");
        let needle = format!("data-s=\"{}\"", s.sentence);
        let at = ch.html.find(&needle).unwrap_or(0);
        let text: String = ch.html[at..].split('>').nth(1).unwrap_or("").chars().take(80).collect();
        println!("chapter {} ({} sentences): \"{}\"", ch.index, ch.sentences, text);
        println!("back: {:?}", book.audio_for(s.chapter, s.sentence));
        println!("unsynced estimate: {:?}", book.audio_for(s.chapter, s.sentence + 3));
    }
    println!("first track: {}", info.tracks.first().map(|t| t.url.clone()).unwrap_or_default());
}
