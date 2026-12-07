import AcornKit
import DuetClient
import AVFoundation
import Foundation
import MediaPlayer
import Observation
import UIKit

/// The Duet app's state: duet-client (Rust) for the library, the open book
/// and what's spoken when; AVPlayer for the recording, track by track.
@MainActor
@Observable
public final class DuetModel {
    public static let defaultServer = "https://duet.benwbooth-nixos.duckdns.org"

    var serverURL: String {
        didSet { UserDefaults.standard.set(serverURL, forKey: "duet.server") }
    }
    private(set) var client: DuetClient
    var library: [BookSummary] = []
    var loadingLibrary = false
    var libraryError: String?
    /// Download progress by work id: (done, total).
    var keeping: [Int64: (UInt32, UInt32)] = [:]
    var message: String?
    /// A link asked to open this book's reader.
    var readNow: Int64?

    // The open book.
    private(set) var book: DuetBook?
    private(set) var info: BookInfo?
    /// The sentence being spoken (chapter, sentence, word), -1 none.
    var spoken: (chapter: Int, sentence: Int, word: Int) = (-1, -1, -1)
    var playing = false
    var track = 0
    var position: Double = 0
    var rate: Float = UserDefaults.standard.object(forKey: "duet.rate") as? Float ?? 1.0 {
        didSet { UserDefaults.standard.set(rate, forKey: "duet.rate"); if playing { av.rate = rate } }
    }
    /// The chapter the reader shows.
    var chapter = 0

    @ObservationIgnored private let av = AVPlayer()
    @ObservationIgnored private var timeObserver: Any?
    @ObservationIgnored private var endObserver: NSObjectProtocol?
    @ObservationIgnored private let controls = Controls()

    init() {
        let url = UserDefaults.standard.string(forKey: "duet.server") ?? Self.defaultServer
        serverURL = url
        client = DuetClient(baseUrl: url, dataDir: Self.dataDir())
        controls.model = self
        MediaCenter.shared.register(.duet, player: controls)
        timeObserver = av.addPeriodicTimeObserver(forInterval: CMTime(seconds: 0.25, preferredTimescale: 600), queue: .main) { [weak self] t in
            MainActor.assumeIsolated { self?.tick(t.seconds) }
        }
    }

    static func dataDir() -> String {
        let base = FileManager.default.urls(for: .applicationSupportDirectory, in: .userDomainMask).first!
        let dir = base.appendingPathComponent("Duet", isDirectory: true)
        try? FileManager.default.createDirectory(at: dir, withIntermediateDirectories: true)
        return dir.path
    }

    func flash(_ text: String) {
        message = text
        Task {
            try? await Task.sleep(for: .seconds(4))
            if message == text { message = nil }
        }
    }

    // MARK: library

    func loadLibrary() async {
        loadingLibrary = true
        defer { loadingLibrary = false }
        do {
            library = try await client.library()
            libraryError = nil
        } catch {
            libraryError = error.localizedDescription
        }
    }

    func keep(_ id: Int64) {
        keeping[id] = (0, 0)
        client.keep(work: id, listener: KeepEvents(model: self))
    }

    func forget(_ id: Int64) {
        client.forget(work: id)
        flash("Removed from this phone")
        Task { await loadLibrary() }
    }

    // MARK: the open book

    func open(_ id: Int64, ebook: Int64 = 0, audio: Int64 = 0) async -> Bool {
        if book != nil, info?.id == id, ebook == 0, audio == 0 { return true }
        stopAudio()
        do {
            let b = try await client.openWith(work: id, ebook: ebook, audio: audio)
            book = b
            let i = b.info()
            info = i
            chapter = Int(i.place.chapter)
            track = Int(i.place.track)
            position = i.place.seconds
            spoken = (-1, -1, -1)
            return true
        } catch {
            flash(error.localizedDescription)
            return false
        }
    }

    func close() {
        savePlace(now: true)
        stopAudio()
        book = nil
        info = nil
        Task { await loadLibrary() }
    }

    /// Note where the reader is (the sentence at the top of the page) when not listening.
    func readerAt(chapter: Int, sentence: Int) {
        guard !playing, let book else { return }
        self.chapter = chapter
        book.setPlace(chapter: UInt32(chapter), sentence: UInt32(max(0, sentence)), track: UInt32(track), seconds: position, now: false)
    }

    func savePlace(now: Bool) {
        guard let book else { return }
        let s = spoken.sentence >= 0 ? spoken : (chapter: chapter, sentence: Int(book.place().sentence), word: -1)
        book.setPlace(chapter: UInt32(max(0, s.chapter)), sentence: UInt32(max(0, s.sentence)), track: UInt32(track), seconds: position, now: now)
    }

    // MARK: audio

    var hasAudio: Bool { !(info?.tracks.isEmpty ?? true) }

    func togglePlay() {
        if playing { pause() } else { play() }
    }

    func play() {
        guard let info, !info.tracks.isEmpty else { return }
        MediaCenter.shared.willPlay(.duet)
        if av.currentItem == nil { load(track: track, at: position) }
        av.playImmediately(atRate: rate)
        playing = true
        updateNowPlaying()
    }

    func pause() {
        av.pause()
        playing = false
        savePlace(now: true)
        updateNowPlaying()
    }

    func skip(_ seconds: Double) {
        seek(track: track, to: max(0, position + seconds))
    }

    /// Jump the recording to a sentence (tapped in the reader).
    func listen(chapter: Int, sentence: Int) {
        guard let book, let place = book.audioFor(chapter: UInt32(chapter), sentence: UInt32(sentence)) else {
            flash("That part isn't in the recording")
            return
        }
        seek(track: Int(place.track), to: place.seconds)
        if !place.exact { flash("About here (not synced yet)") }
        if !playing { play() }
    }

    func seek(track t: Int, to seconds: Double) {
        if t != track || av.currentItem == nil {
            load(track: t, at: seconds)
            if playing { av.playImmediately(atRate: rate) }
        } else {
            av.seek(to: CMTime(seconds: seconds, preferredTimescale: 600), toleranceBefore: .zero, toleranceAfter: .zero)
        }
        position = seconds
    }

    private func load(track t: Int, at seconds: Double) {
        guard let info, t >= 0, t < info.tracks.count, let url = URL(string: info.tracks[t].url) else { return }
        track = t
        let item = AVPlayerItem(url: url)
        item.audioTimePitchAlgorithm = .timeDomain
        av.replaceCurrentItem(with: item)
        if seconds > 0.3 { av.seek(to: CMTime(seconds: seconds, preferredTimescale: 600)) }
        if let endObserver { NotificationCenter.default.removeObserver(endObserver) }
        endObserver = NotificationCenter.default.addObserver(forName: .AVPlayerItemDidPlayToEndTime, object: item, queue: .main) { [weak self] _ in
            MainActor.assumeIsolated { self?.trackEnded() }
        }
    }

    private func trackEnded() {
        guard let info else { return }
        if track + 1 < info.tracks.count {
            load(track: track + 1, at: 0)
            av.playImmediately(atRate: rate)
        } else {
            playing = false
            savePlace(now: true)
        }
    }

    private func stopAudio() {
        av.pause()
        av.replaceCurrentItem(with: nil)
        playing = false
        MediaCenter.shared.stopped(.duet)
    }

    private func tick(_ seconds: Double) {
        guard playing, let book, seconds.isFinite else { return }
        position = seconds
        if let s = book.spokenAt(track: UInt32(track), seconds: seconds) {
            let now = (Int(s.chapter), Int(s.sentence), Int(s.word))
            if now != spoken {
                spoken = now
                chapter = now.0
            }
        }
        savePlace(now: false)
        if Int(seconds * 4) % 8 == 0 { updateNowPlaying() }
    }

    private func updateNowPlaying() {
        guard let info else { return }
        let t = track < info.tracks.count ? info.tracks[track] : nil
        let np = MediaCenter.NowPlaying(title: info.title, artist: info.author, album: t?.title ?? "",
                                        duration: t?.duration ?? 0, position: position, playing: playing)
        MediaCenter.shared.update(.duet, np)
    }

    @MainActor final class Controls: MediaPlayerControls {
        weak var model: DuetModel?
        func play() { model?.play() }
        func pause() { model?.pause() }
        func next() { model?.skip(30) }
        func previous() { model?.skip(-15) }
        func seek(to seconds: TimeInterval) { if let m = model { m.seek(track: m.track, to: seconds) } }
    }

    final class KeepEvents: KeepListener, @unchecked Sendable {
        weak var model: DuetModel?
        init(model: DuetModel) { self.model = model }
        func progress(work: Int64, done: UInt32, total: UInt32, finished: Bool, error: String) {
            Task { @MainActor [weak model] in
                guard let model else { return }
                if finished {
                    model.keeping[work] = nil
                    model.flash(error.isEmpty ? "Downloaded" : "Download failed: \(error)")
                    await model.loadLibrary()
                } else {
                    model.keeping[work] = (done, total)
                }
            }
        }
    }
}
