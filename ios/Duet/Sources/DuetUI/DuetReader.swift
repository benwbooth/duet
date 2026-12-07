import AcornKit
import DuetClient
import SwiftUI
import WebKit

/// The reader: a chapter at a time in the reader's own typography, the
/// sentence being spoken highlighted and followed, tap a sentence to hear it.
struct DuetReader: View {
    @Environment(DuetModel.self) private var model
    @Environment(\.dismiss) private var dismiss
    @AppStorage("duet.fontSize") private var fontSize = 19.0
    @AppStorage("duet.theme") private var theme = "light"
    @AppStorage("duet.follow") private var follow = true
    @State private var doc: ChapterDoc?
    @State private var showToc = false
    @State private var showSettings = false
    @State private var chrome = true
    @State private var startAt = -1

    var body: some View {
        let info = model.info
        ZStack {
            background.ignoresSafeArea()
            if info?.mode == "chapters", let doc {
                ChapterWeb(doc: doc, fontSize: fontSize, theme: theme, highlight: model.spoken.chapter == Int(doc.index) ? model.spoken.sentence : -1,
                           word: model.spoken.word, follow: follow && model.playing, startAt: startAt,
                           onTap: { s in
                               if model.hasAudio { model.listen(chapter: Int(doc.index), sentence: s) }
                               else { withAnimation { chrome.toggle() } }
                           },
                           onTop: { s in model.readerAt(chapter: Int(doc.index), sentence: s) },
                           onEnd: { next() },
                           onBackground: { withAnimation { chrome.toggle() } })
                    .ignoresSafeArea(edges: .bottom)
            } else if info?.mode == "chapters" {
                ProgressView()
            } else {
                // Audiobook only: cover and the player.
                VStack(spacing: 20) {
                    Cover(url: info?.coverUrl ?? "", title: info?.title ?? "").frame(maxWidth: 260)
                    Text(info?.title ?? "").font(.title2.bold())
                    if let t = info?.tracks, model.track < t.count { Text(t[model.track].title).foregroundStyle(.secondary) }
                }
                .padding()
            }
        }
        .safeAreaInset(edge: .top) { if chrome { topBar } }
        .safeAreaInset(edge: .bottom) { if chrome || model.playing { if model.hasAudio { PlayerBar() } } }
        .statusBarHidden(!chrome)
        .sheet(isPresented: $showToc) { TocSheet { c in Task { await load(c) } } }
        .sheet(isPresented: $showSettings) { ReaderSettings(fontSize: $fontSize, theme: $theme, follow: $follow).presentationDetents([.height(320)]) }
        .task { await load(model.chapter, sentence: Int(model.info?.place.sentence ?? 0)) }
        .onChange(of: model.spoken.chapter) { _, c in
            // The recording moved on to the next chapter: follow it.
            if follow, model.playing, c >= 0, c != Int(doc?.index ?? 0) { Task { await load(c) } }
        }
        .onDisappear { model.savePlace(now: true) }
        .preferredColorScheme(theme == "dark" ? .dark : .light)
    }

    private var background: Color {
        switch theme {
        case "dark": return Color(red: 0.08, green: 0.08, blue: 0.09)
        case "sepia": return Color(red: 0.97, green: 0.93, blue: 0.84)
        default: return .white
        }
    }

    private var topBar: some View {
        HStack(spacing: 14) {
            Button { dismiss() } label: { Image(systemName: "chevron.down").font(.title3.weight(.semibold)) }
                .accessibilityLabel("Close")
            VStack(spacing: 1) {
                Text(model.info?.title ?? "").font(.subheadline.weight(.semibold)).lineLimit(1)
                Text(chapterTitle).font(.caption).foregroundStyle(.secondary).lineLimit(1)
            }
            .frame(maxWidth: .infinity)
            if model.info?.mode == "chapters" {
                Button { showToc = true } label: { Image(systemName: "list.bullet") }.accessibilityLabel("Contents")
                Button { showSettings = true } label: { Image(systemName: "textformat.size") }.accessibilityLabel("Text settings")
            }
        }
        .padding(.horizontal)
        .padding(.vertical, 8)
        .background(.bar)
    }

    private var chapterTitle: String {
        guard let info = model.info, let d = doc else { return "" }
        let t = info.toc.last { Int($0.chapter) <= Int(d.index) }?.title ?? ""
        return t.isEmpty ? "Chapter \(d.index + 1) of \(info.chapters)" : t
    }

    private func load(_ c: Int, sentence: Int = -1) async {
        guard let book = model.book, let info = model.info, c >= 0, c < Int(info.chapters) else { return }
        do {
            let d = try await book.chapter(n: UInt32(c))
            startAt = sentence
            doc = d
            model.chapter = c
        } catch {
            model.flash(error.localizedDescription)
        }
    }

    private func next() {
        guard let d = doc, let info = model.info, Int(d.index) + 1 < Int(info.chapters) else { return }
        Task { await load(Int(d.index) + 1, sentence: 0) }
    }
}

/// The recording's controls.
struct PlayerBar: View {
    @Environment(DuetModel.self) private var model

    var body: some View {
        let tracks = model.info?.tracks ?? []
        let dur = model.track < tracks.count ? tracks[model.track].duration : 0
        VStack(spacing: 4) {
            if dur > 0 {
                ProgressView(value: min(model.position, dur), total: dur).tint(.accentColor)
                HStack {
                    Text(formatTime(model.position))
                    Spacer()
                    if tracks.count > 1 { Text("Part \(model.track + 1) of \(tracks.count)") }
                    Spacer()
                    Text("-" + formatTime(max(0, dur - model.position)))
                }
                .font(.caption2.monospacedDigit()).foregroundStyle(.secondary)
            }
            HStack {
                Color.clear.frame(width: 44, height: 1)
                Spacer()
                Button { model.skip(-15) } label: { Image(systemName: "gobackward.15").font(.title2) }
                    .accessibilityLabel("Back 15 seconds")
                Spacer()
                Button { model.togglePlay() } label: {
                    Image(systemName: model.playing ? "pause.circle.fill" : "play.circle.fill").font(.system(size: 46))
                }
                .accessibilityLabel(model.playing ? "Pause" : "Play")
                Spacer()
                Button { model.skip(30) } label: { Image(systemName: "goforward.30").font(.title2) }
                    .accessibilityLabel("Forward 30 seconds")
                Spacer()
                Menu {
                    ForEach([0.75, 1.0, 1.15, 1.25, 1.5, 1.75, 2.0], id: \.self) { r in
                        Button { model.rate = Float(r) } label: {
                            if abs(Double(model.rate) - r) < 0.01 { Label("\(r, specifier: "%g")×", systemImage: "checkmark") } else { Text("\(r, specifier: "%g")×") }
                        }
                    }
                } label: {
                    Text("\(Double(model.rate), specifier: "%g")×").font(.callout.weight(.semibold).monospacedDigit()).frame(minWidth: 44)
                }
                .accessibilityLabel("Speed")
            }
        }
        .padding(.horizontal)
        .padding(.vertical, 8)
        .background(.bar)
    }

    private func formatTime(_ s: Double) -> String {
        let t = Int(s.isFinite ? s : 0)
        return t >= 3600 ? String(format: "%d:%02d:%02d", t / 3600, t / 60 % 60, t % 60) : String(format: "%d:%02d", t / 60, t % 60)
    }
}

struct TocSheet: View {
    @Environment(DuetModel.self) private var model
    @Environment(\.dismiss) private var dismiss
    let go: (Int) -> Void

    var body: some View {
        NavigationStack {
            List(Array((model.info?.toc ?? []).enumerated()), id: \.offset) { _, t in
                Button {
                    go(Int(t.chapter))
                    dismiss()
                } label: {
                    Text(t.title)
                        .padding(.leading, CGFloat(t.depth) * 14)
                        .foregroundStyle(Int(t.chapter) == model.chapter ? Color.accentColor : Color.primary)
                }
            }
            .navigationTitle("Contents")
            .navigationBarTitleDisplayMode(.inline)
            .toolbar { ToolbarItem(placement: .confirmationAction) { Button("Done") { dismiss() } } }
        }
    }
}

struct ReaderSettings: View {
    @Binding var fontSize: Double
    @Binding var theme: String
    @Binding var follow: Bool

    var body: some View {
        Form {
            Section("Text") {
                HStack {
                    Image(systemName: "textformat.size.smaller")
                    Slider(value: $fontSize, in: 14...30, step: 1)
                    Image(systemName: "textformat.size.larger")
                }
                Picker("Page", selection: $theme) {
                    Text("Light").tag("light")
                    Text("Sepia").tag("sepia")
                    Text("Dark").tag("dark")
                }
                .pickerStyle(.segmented)
            }
            Toggle("Follow the recording", isOn: $follow)
        }
    }
}

/// The chapter in a web view: the server's HTML (every sentence a
/// `<span class="s" data-s="N">`), styled here; JavaScript highlights and
/// reports taps and the sentence at the top of the page.
struct ChapterWeb: UIViewRepresentable {
    let doc: ChapterDoc
    let fontSize: Double
    let theme: String
    let highlight: Int
    let word: Int
    let follow: Bool
    let startAt: Int
    let onTap: (Int) -> Void
    let onTop: (Int) -> Void
    let onEnd: () -> Void
    let onBackground: () -> Void

    func makeCoordinator() -> Coordinator { Coordinator() }

    func makeUIView(context: Context) -> WKWebView {
        let config = WKWebViewConfiguration()
        let ucc = WKUserContentController()
        ucc.add(context.coordinator, name: "duet")
        config.userContentController = ucc
        let web = WKWebView(frame: .zero, configuration: config)
        web.isOpaque = false
        web.backgroundColor = .clear
        web.scrollView.backgroundColor = .clear
        web.navigationDelegate = context.coordinator
        return web
    }

    func updateUIView(_ web: WKWebView, context: Context) {
        let c = context.coordinator
        c.parent = self
        let key = "\(doc.index)-\(doc.baseUrl)"
        if c.loaded != key {
            c.loaded = key
            c.ready = false
            c.lastStyle = ""
            let page = "<!doctype html><html lang=en><head><meta name=viewport content=\"width=device-width,initial-scale=1\"><style id=duet-style>\(css)</style></head><body><article>\(doc.html)</article><div id=duet-end><button onclick=\"webkit.messageHandlers.duet.postMessage({end:1})\">Next chapter</button></div><script>\(script)</script></body></html>"
            if doc.baseUrl.hasPrefix("file://"), let dir = URL(string: doc.baseUrl) {
                let file = dir.appendingPathComponent("reader-\(doc.index).html")
                try? page.write(to: file, atomically: true, encoding: .utf8)
                web.loadFileURL(file, allowingReadAccessTo: dir)
            } else {
                web.loadHTMLString(page, baseURL: URL(string: doc.baseUrl))
            }
            return
        }
        guard c.ready else { return }
        if c.lastStyle != css {
            c.lastStyle = css
            web.evaluateJavaScript("document.getElementById('duet-style').textContent = \(jsString(css))")
        }
        if c.lastHighlight != "\(highlight)-\(word)-\(follow)" {
            c.lastHighlight = "\(highlight)-\(word)-\(follow)"
            web.evaluateJavaScript("duet.hl(\(highlight), \(word), \(follow))")
        }
    }

    private var css: String {
        let (bg, fg, hl) = switch theme {
        case "dark": ("#141416", "#e6e3dc", "rgba(255,200,90,0.28)")
        case "sepia": ("#f7eed6", "#3b2f22", "rgba(200,140,40,0.25)")
        default: ("#ffffff", "#1d1d1f", "rgba(255,190,60,0.32)")
        }
        return """
        html{-webkit-text-size-adjust:none} body{margin:0;background:\(bg);color:\(fg);font:\(Int(fontSize))px/1.6 'New York',Georgia,serif;-webkit-user-select:text}
        article{padding:18px 22px 40px;max-width:680px;margin:0 auto} p{margin:0 0 .9em;text-align:start;hyphens:auto;-webkit-hyphens:auto}
        h1,h2,h3{font-family:-apple-system,sans-serif;line-height:1.25;text-align:center} img{max-width:100%;height:auto}
        a{color:inherit;text-decoration:none}
        .s{border-radius:3px;transition:background .25s} .s.on{background:\(hl)} .s.on .w{border-bottom:2px solid currentColor}
        #duet-end{text-align:center;padding:10px 0 80px} #duet-end button{font:600 16px -apple-system,sans-serif;padding:10px 20px;border-radius:20px;border:0;background:rgba(127,127,127,.18);color:\(fg)}
        """
    }

    private var script: String {
        """
        window.duet = {
          hl: function(s, w, follow) {
            document.querySelectorAll('.s.on').forEach(function(e){ e.classList.remove('on'); });
            if (s < 0) return;
            var els = document.querySelectorAll('.s[data-s="' + s + '"]');
            els.forEach(function(e){ e.classList.add('on'); });
            if (follow && els.length) {
              var r = els[0].getBoundingClientRect();
              if (r.top < 70 || r.bottom > innerHeight - 160) window.scrollBy({top: r.top - innerHeight * 0.3, behavior: 'smooth'});
            }
          },
          go: function(s) {
            var e = document.querySelector('.s[data-s="' + s + '"]');
            if (e) window.scrollTo(0, e.getBoundingClientRect().top + scrollY - 80);
          },
          top: function() {
            var all = document.querySelectorAll('.s');
            for (var i = 0; i < all.length; i++) { if (all[i].getBoundingClientRect().bottom > 70) return +all[i].dataset.s; }
            return 0;
          }
        };
        document.addEventListener('click', function(ev) {
          var a = ev.target.closest('a'); if (a) ev.preventDefault();
          if (ev.target.closest('#duet-end')) return;
          if (window.getSelection().toString()) return;
          var s = ev.target.closest('.s');
          webkit.messageHandlers.duet.postMessage(s ? {tap: +s.dataset.s} : {background: 1});
        });
        var t; window.addEventListener('scroll', function() {
          clearTimeout(t); t = setTimeout(function(){ webkit.messageHandlers.duet.postMessage({top: duet.top()}); }, 600);
        });
        """
    }

    private func jsString(_ s: String) -> String {
        let d = try! JSONSerialization.data(withJSONObject: [s])
        return String(String(decoding: d, as: UTF8.self).dropFirst().dropLast())
    }

    final class Coordinator: NSObject, WKScriptMessageHandler, WKNavigationDelegate {
        var parent: ChapterWeb?
        var loaded = ""
        var ready = false
        var lastStyle = ""
        var lastHighlight = ""

        func webView(_ web: WKWebView, didFinish navigation: WKNavigation!) {
            ready = true
            guard let p = parent else { return }
            lastStyle = p.css
            lastHighlight = "\(p.highlight)-\(p.word)-\(p.follow)"
            let target = p.highlight >= 0 ? p.highlight : p.startAt
            if target > 0 { web.evaluateJavaScript("duet.go(\(target))") }
            web.evaluateJavaScript("duet.hl(\(p.highlight), \(p.word), false)")
        }

        func userContentController(_ ucc: WKUserContentController, didReceive message: WKScriptMessage) {
            guard let body = message.body as? [String: Any], let p = parent else { return }
            if let s = body["tap"] as? Int { p.onTap(s) }
            else if let s = body["top"] as? Int { p.onTop(s) }
            else if body["end"] != nil { p.onEnd() }
            else if body["background"] != nil { p.onBackground() }
        }

        // Links inside the book don't navigate away.
        func webView(_ web: WKWebView, decidePolicyFor action: WKNavigationAction) async -> WKNavigationActionPolicy {
            action.navigationType == .linkActivated ? .cancel : .allow
        }
    }
}
