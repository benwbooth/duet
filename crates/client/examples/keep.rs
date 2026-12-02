//! cargo run -p duet-client --example keep -- https://duet.example.org DATA_DIR WORK
//! Keeps a book, then opens it again through an unreachable server (the kept copy).
use duet_client::{DuetClient, KeepListener};
use std::sync::{Arc, Mutex};

struct Done(Mutex<Option<String>>);
impl KeepListener for Done {
    fn progress(&self, _w: i64, done: u32, total: u32, finished: bool, error: String) {
        if finished { *self.0.lock().unwrap() = Some(error); } else if done % 10 == 0 { println!("{done}/{total}"); }
    }
}

fn main() {
    let a: Vec<String> = std::env::args().skip(1).collect();
    let work: i64 = a[2].parse().unwrap();
    let client = DuetClient::new(a[0].clone(), a[1].clone());
    let done = Arc::new(Done(Mutex::new(None)));
    client.clone().keep(work, done.clone());
    loop {
        std::thread::sleep(std::time::Duration::from_secs(1));
        if let Some(e) = done.0.lock().unwrap().clone() { println!("finished: {}", if e.is_empty() { "ok".into() } else { e }); break; }
    }
    let rt = tokio::runtime::Runtime::new().unwrap();
    let offline = DuetClient::new("http://127.0.0.1:9".into(), a[1].clone());
    let lib = rt.block_on(offline.library()).expect("offline library");
    println!("offline library: {:?}", lib.iter().map(|b| (b.title.clone(), b.kept)).collect::<Vec<_>>());
    let book = rt.block_on(offline.clone().open(work)).expect("offline open");
    let info = book.info();
    println!("offline: {} kept={} chapters={} cover={}", info.title, info.kept, info.chapters, info.cover_url.starts_with("file://"));
    let ch = rt.block_on(book.chapter(info.place.chapter)).expect("offline chapter");
    println!("chapter {} {} sentences base {} res-links {}", ch.index, ch.sentences, &ch.base_url[..20.min(ch.base_url.len())], ch.html.matches("\"res/").count());
}
