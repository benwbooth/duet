import AcornKit
import DuetClient
import SwiftUI

/// The Duet app: the library, a book's page, the reader.
public struct DuetView: View {
    @State private var model = DuetModel()
    @State private var path: [Int64] = []

    public init() {}

    public var body: some View {
        NavigationStack(path: $path) {
            DuetLibrary()

                .navigationDestination(for: Int64.self) { DuetBookPage(id: $0) }
        }
        .tint(Color(red: 0.78, green: 0.55, blue: 0.16))
        .overlay(alignment: .top) {
            if let m = model.message {
                Text(m).font(.subheadline).padding(.horizontal, 14).padding(.vertical, 9)
                    .background(.thickMaterial, in: .capsule).padding(.top, 8)
                    .transition(.move(edge: .top).combined(with: .opacity))
            }
        }
        .animation(.snappy, value: model.message)
        .environment(model)
        .onAcornRoute { r in
            // acorn://duet/book/<id>, acorn://duet/read/<id>
            let parts = r.split(separator: "/").map(String.init)
            guard parts.count == 2, let id = Int64(parts[1]) else { path = []; return }
            path = [id]
            if parts[0] == "read" { model.readNow = id }
        }
    }
}

struct DuetLibrary: View {
    @Environment(DuetModel.self) private var model
    @State private var query = ""
    @State private var sort = 0

    var body: some View {
        let books = model.library
            .filter { query.isEmpty || $0.title.localizedCaseInsensitiveContains(query) || $0.author.localizedCaseInsensitiveContains(query) }
            .sorted { a, b in
                switch sort {
                case 1: return a.title.localizedCompare(b.title) == .orderedAscending
                case 2: return a.author.localizedCompare(b.author) == .orderedAscending
                default: return (a.progress > 0 ? 1 : 0, a.progress) > (b.progress > 0 ? 1 : 0, b.progress)
                }
            }
        ScrollView {
            if let err = model.libraryError, model.library.isEmpty {
                ContentUnavailableView {
                    Label("Couldn't reach duet", systemImage: "wifi.exclamationmark")
                } description: {
                    Text("\(err)\nAway from home, connect the VPN. Downloaded books open without it.")
                } actions: {
                    Button("Try Again") { Task { await model.loadLibrary() } }
                }
                .padding(.top, 60)
            }
            let reading = query.isEmpty ? model.library.filter { $0.progress > 0.005 && $0.progress < 0.995 }.sorted { $0.progress > $1.progress } : []
            VStack(alignment: .leading, spacing: 14) {
                if !reading.isEmpty {
                    Text("Continue").font(.title2.bold()).padding(.horizontal)
                    ScrollView(.horizontal, showsIndicators: false) {
                        LazyHStack(alignment: .top, spacing: 16) {
                            ForEach(reading, id: \.id) { b in
                                NavigationLink(value: b.id) { BookTile(book: b).frame(width: 130) }.buttonStyle(.plain)
                            }
                        }
                        .padding(.horizontal)
                    }
                    Text("All Books").font(.title2.bold()).padding(.horizontal).padding(.top, 10)
                }
                LazyVGrid(columns: [GridItem(.adaptive(minimum: 140), spacing: 16, alignment: .top)], alignment: .leading, spacing: 22) {
                    ForEach(books, id: \.id) { b in
                        NavigationLink(value: b.id) { BookTile(book: b) }.buttonStyle(.plain)
                    }
                }
                .padding(.horizontal)
            }
            .padding(.vertical)
        }
        .navigationTitle("Books")
        .searchable(text: $query, placement: .navigationBarDrawer(displayMode: .always), prompt: "Title or author")
        .refreshable { await model.loadLibrary() }
        .toolbar {
            ToolbarItem(placement: .topBarTrailing) {
                Menu {
                    Picker("Sort", selection: $sort) {
                        Text("Reading now").tag(0)
                        Text("Title").tag(1)
                        Text("Author").tag(2)
                    }
                    Button { Task { try? await model.client.scan(); await model.loadLibrary() } } label: {
                        Label("Look for New Books", systemImage: "arrow.clockwise")
                    }
                } label: { Image(systemName: "line.3.horizontal.decrease.circle") }
            }
        }
        .overlay { if model.loadingLibrary && model.library.isEmpty { ProgressView() } }
        .task { if model.library.isEmpty { await model.loadLibrary() } }
    }
}

struct BookTile: View {
    @Environment(DuetModel.self) private var model
    let book: BookSummary

    var body: some View {
        VStack(alignment: .leading, spacing: 6) {
            Cover(url: book.coverUrl, title: book.title)
                .overlay(alignment: .bottom) {
                    if book.progress > 0.005 {
                        GeometryReader { g in
                            Rectangle().fill(.tint).frame(width: g.size.width * book.progress, height: 4)
                        }
                        .frame(height: 4)
                    }
                }
                .overlay(alignment: .topTrailing) {
                    HStack(spacing: 4) {
                        if book.hasSync { badge("text.and.command.macwindow") }
                        if book.kept { badge("arrow.down.circle.fill") }
                    }
                    .padding(6)
                }
            Text(book.title).font(.subheadline.weight(.semibold)).lineLimit(2)
            Text(book.author).font(.caption).foregroundStyle(.secondary).lineLimit(1)
            HStack(spacing: 4) {
                if book.hasEbook { Image(systemName: "book") }
                if book.hasAudiobook { Image(systemName: "headphones") }
                if let p = model.keeping[book.id] { Text(p.1 > 0 ? "\(p.0)/\(p.1)" : "…").monospacedDigit() }
            }
            .font(.caption2).foregroundStyle(.tertiary)
        }
    }

    private func badge(_ symbol: String) -> some View {
        Image(systemName: symbol).font(.caption2.bold()).padding(4).background(.thinMaterial, in: .circle)
    }
}

/// A book cover (or its title on a coloured card when there's none).
struct Cover: View {
    let url: String
    let title: String

    var body: some View {
        // Every cover the same 2:3 box, the art filling it (never wider than
        // its column, whatever the image's own shape).
        Color.clear
            .aspectRatio(2 / 3, contentMode: .fit)
            .overlay {
                AsyncImage(url: URL(string: url)) { phase in
                    if let img = phase.image {
                        img.resizable().scaledToFill()
                    } else {
                        ZStack {
                            LinearGradient(colors: [Color(hue: Double(abs(title.hashValue % 360)) / 360, saturation: 0.35, brightness: 0.55), .black.opacity(0.6)],
                                           startPoint: .top, endPoint: .bottom)
                            Text(title).font(.headline).foregroundStyle(.white).multilineTextAlignment(.center).padding(10)
                        }
                    }
                }
            }
            .clipped()
            .clipShape(.rect(cornerRadius: 6, style: .continuous))
        .shadow(color: .black.opacity(0.25), radius: 5, y: 3)
    }
}

/// A book: its editions, where you are, read / listen, keep on the phone.
struct DuetBookPage: View {
    @Environment(DuetModel.self) private var model
    let id: Int64
    @State private var opened = false
    @State private var reading = false

    var body: some View {
        Group {
            if let info = model.info, info.id == id {
                List {
                    // Apple Books' header: the cover large over its own blurred colours.
                    VStack(spacing: 6) {
                        Cover(url: info.coverUrl, title: info.title).frame(width: 150)
                            .shadow(color: .black.opacity(0.35), radius: 14, y: 8)
                            .padding(.bottom, 10)
                        Text(info.title).font(.title2.bold()).multilineTextAlignment(.center)
                        Text(info.author).font(.headline).foregroundStyle(.secondary)
                        let meta = [info.series, info.year.map { String($0) } ?? ""].filter { !$0.isEmpty }.joined(separator: " · ")
                        if !meta.isEmpty { Text(meta).font(.caption).foregroundStyle(.secondary) }
                        if info.place.fraction >= 0.01 {
                            HStack(spacing: 8) {
                                ProgressView(value: info.place.fraction).frame(width: 120)
                                Text("\(Int(info.place.fraction * 100))%").font(.caption.monospacedDigit()).foregroundStyle(.secondary)
                            }
                            .padding(.top, 4)
                        }
                    }
                    .frame(maxWidth: .infinity)
                    .padding(.vertical, 18)
                    .listRowBackground(
                        ZStack {
                            AsyncImage(url: URL(string: info.coverUrl)) { $0.resizable().scaledToFill() } placeholder: { Color.clear }
                                .blur(radius: 40).opacity(0.45)
                            LinearGradient(colors: [.clear, Color(.systemGroupedBackground)], startPoint: .center, endPoint: .bottom)
                        }
                        .clipped()
                    )
                    .listRowInsets(EdgeInsets())
                    .listRowSeparator(.hidden)
                    Section {
                        Button {
                            reading = true
                        } label: {
                            Label(info.place.fraction > 0 ? "Continue" : (info.mode == "chapters" ? "Read" : "Listen"),
                                  systemImage: info.synced ? "text.and.command.macwindow" : (info.mode == "chapters" ? "book" : "headphones"))
                                .frame(maxWidth: .infinity)
                        }
                        .buttonStyle(.borderedProminent)
                        .controlSize(.large)
                        .disabled(info.mode != "chapters" && info.tracks.isEmpty)
                        .listRowBackground(Color.clear)
                        .listRowInsets(EdgeInsets())
                    } footer: {
                        if info.synced {
                            Text("Read and listen in sync: the sentence being read is highlighted, and tapping a sentence plays from there.")
                        } else if info.mode == "images" {
                            Text("Comics and PDFs open in the duet web app for now.")
                        }
                    }
                    Section("Editions") {
                        let ebooks = info.editions.filter { $0.kind == "ebook" }
                        let audios = info.editions.filter { $0.kind == "audiobook" }
                        if !ebooks.isEmpty {
                            Picker("Read", selection: Binding(get: { info.ebook ?? 0 }, set: { new in reopen(ebook: new, audio: info.audio ?? 0) })) {
                                ForEach(ebooks, id: \.id) { Text($0.label).tag($0.id) }
                            }
                        }
                        if !audios.isEmpty {
                            Picker("Listen", selection: Binding(get: { info.audio ?? 0 }, set: { new in reopen(ebook: info.ebook ?? 0, audio: new) })) {
                                ForEach(audios, id: \.id) { Text($0.label).tag($0.id) }
                            }
                        }
                    }
                    Section {
                        if let p = model.keeping[id] {
                            HStack {
                                ProgressView(value: Double(p.0), total: Double(max(1, p.1)))
                                Text(p.1 > 0 ? "\(p.0)/\(p.1)" : "Starting…").font(.caption.monospacedDigit())
                            }
                        } else if info.kept {
                            Button(role: .destructive) { model.forget(id) } label: { Label("Remove from This Phone", systemImage: "trash") }
                        } else {
                            Button { model.keep(id) } label: { Label("Download for Offline", systemImage: "arrow.down.circle") }
                        }
                    } footer: {
                        Text("Downloads the chapters, the recording and the sync, to read and listen without a connection.")
                    }
                    if !info.description.isEmpty {
                        Section("About") { Text(info.description.replacingOccurrences(of: "<[^>]+>", with: "", options: .regularExpression)).font(.callout) }
                    }
                }
                .fullScreenCover(isPresented: $reading) { DuetReader().environment(model) }
            } else {
                ProgressView()
            }
        }
        .navigationBarTitleDisplayMode(.inline)
        .task {
            if !opened { opened = await model.open(id) }
            if model.readNow == id { model.readNow = nil; reading = true }
        }
    }

    private func reopen(ebook: Int64, audio: Int64) {
        Task {
            _ = await model.open(id, ebook: ebook, audio: audio)
            model.book?.makeDefault(edition: ebook)
            if audio > 0 { model.book?.makeDefault(edition: audio) }
        }
    }
}
