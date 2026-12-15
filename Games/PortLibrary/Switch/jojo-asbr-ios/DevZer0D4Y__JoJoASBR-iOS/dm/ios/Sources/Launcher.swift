// Launcher: the settings screen shown before the game starts (front_ios.m dm_show_launcher). Its settings come from the app's dm/launcher.json (an app of several programs: dm/p<N>/launcher.json),
// which build_ipa.sh writes for this game from dm/games/settings.tsv (dm/games/settings.py): each sets an environment variable the host reads when the game starts. A variable an env file set
// (Documents/env.txt, the bundle's dm/env.txt; main.m lists them in DM_ENV_FILE_KEYS) is shown but kept. Shares the Switch-style card/row system and Basic/Advanced split with the Mac settings
// window (LauncherRow.swift). Choices that differ from the game's default are kept in UserDefaults; Reset to Tested Defaults shows the defaults, and Play then forgets them. DM_LAUNCHER=0 in
// Documents/env.txt starts the game at once with the saved choices; DM_SAVED_CHOICES=0 ignores them (and keeps them).
import SwiftUI
import UIKit
import UniformTypeIdentifiers
import os

private func info(_ key: String) -> Any? { Bundle.main.object(forInfoDictionaryKey: key) }

/// Cloud saves: an iCloud Drive folder shared with the Mac app (chosen in its settings window's
/// Cloud saves row too). The host brings the save in from there when the game starts and
/// sends it there after each save (dm/host/save_sync.h); the folder is a bookmark (CloudSaves.m).
private struct IOSCloudSavesRow: View {
    let checking: Bool
    let folder: String
    let note: String
    let choose: () -> Void
    let clear: () -> Void

    var body: some View {
        HStack(spacing: 12) {
            RowLabel(icon: "icloud", changed: !folder.isEmpty, changedHelp: "Cloud saves enabled") {
                HStack(spacing: 6) {
                    Text("Cloud saves")
                    InfoButton(title: "Cloud saves",
                               text: "Choose a folder in iCloud Drive, and the same one in the Mac app's Cloud saves. The save comes in when the game starts and goes out after each save; a save that is replaced is kept in save-backups.")
                }
                if !folder.isEmpty {
                    Text((folder as NSString).lastPathComponent)
                        .font(.footnote).foregroundStyle(.secondary).lineLimit(1).truncationMode(.middle)
                }
                if !note.isEmpty {
                    Text(note).font(.footnote).foregroundStyle(.secondary).fixedSize(horizontal: false, vertical: true)
                }
            }
            Spacer(minLength: 8)
            if folder.isEmpty {
                Button("Choose Folder…", action: choose).disabled(checking)
            } else {
                Menu("Change…") {
                    Button("Choose Another Folder…", action: choose)
                    Button("Turn Off Cloud Saves", role: .destructive, action: clear)
                }
                .disabled(checking)
                .fixedSize()
            }
        }
    }
}

/// The game files: imported on the device from the player's own dump (GameImport.m, importer.c). The launcher shows even when they are missing, with Play off until they are in place.
final class GameFilesModel: ObservableObject {
    @Published var ready = dm_game_files_ready()
    @Published var running = false
    @Published var fraction = 0.0
    @Published var phase = ""
    @Published var message = ""
    @Published var failed = false
    private var timer: Timer?

    /// What the player picked: the dump (.nsp .nsz .xci .xcz), prod.keys (any *.keys but title.keys, or keys.txt), title.keys
    func handle(_ urls: [URL]) {
        var games: [URL] = [], keys: URL?, titleKeys: URL?
        for u in urls {
            let n = u.lastPathComponent.lowercased(), ext = u.pathExtension.lowercased()
            if n == "title.keys" { titleKeys = u }
            else if ext == "keys" || n == "keys.txt" { keys = u }
            else if ["nsp", "nsz", "xci", "xcz"].contains(ext) { games.append(u) }
        }
        guard !games.isEmpty else {
            fail(keys != nil ? "Saved your keys. Now pick the game dump (.nsp, .nsz, .xci or .xcz)." : "Pick your game dump (.nsp, .nsz, .xci or .xcz) and prod.keys.")
            if let k = keys { keepKeysOnly(k) }
            return
        }
        start(games: games, keys: keys, titleKeys: titleKeys)
    }

    private func keepKeysOnly(_ k: URL) {   // keys picked alone: kept for the next pick (dm_import_start copies them; without a dump it is not started)
        let dir = FileManager.default.urls(for: .applicationSupportDirectory, in: .userDomainMask)[0].appendingPathComponent("keys")
        try? FileManager.default.createDirectory(at: dir, withIntermediateDirectories: true)
        let scoped = k.startAccessingSecurityScopedResource()
        defer { if scoped { k.stopAccessingSecurityScopedResource() } }
        if let d = try? Data(contentsOf: k), !d.isEmpty { try? d.write(to: dir.appendingPathComponent("prod.keys")) }
    }

    func start(games: [URL], keys: URL?, titleKeys: URL?) {
        var err: NSString?
        guard dm_import_start(games, keys, titleKeys, &err) else { fail((err as String?) ?? "The import couldn't start."); return }
        running = true; failed = false; message = ""; fraction = 0; phase = "Opening the game file"
        timer?.invalidate()
        timer = Timer.scheduledTimer(withTimeInterval: 0.25, repeats: true) { [weak self] t in self?.tick(t) }
    }

    private func tick(_ t: Timer) {
        var f = 0.0; var ph: NSString?; var er: NSString?
        let s = dm_import_state(&f, &ph, &er)
        fraction = f; phase = (ph as String?) ?? phase
        guard s != 1 else { return }
        t.invalidate(); timer = nil; running = false
        if s == 2 { ready = dm_game_files_ready(); failed = false; message = dm_import_restart() ? "Installed. Close the app and open it again to play." : "Installed. You can delete the dump from Files to free its space." }
        else { fail((er as String?) ?? "The import failed.") }
    }

    private func fail(_ m: String) { failed = true; message = m }
}

/// The game files' rows on the launcher's first page: their state, the import and its progress
private struct GameFilesBox: View {
    @ObservedObject var g: GameFilesModel
    let choose: () -> Void

    var body: some View {
        Box {
            HStack(spacing: 12) {
                RowLabel(icon: "opticaldisc") {
                    Text("Game files")
                    Text(note).font(.footnote).foregroundStyle(g.failed ? AnyShapeStyle(Color.orange) : AnyShapeStyle(.secondary)).fixedSize(horizontal: false, vertical: true)
                }
                Spacer(minLength: 8)
                if g.running {
                    Button("Cancel", role: .destructive) { dm_import_cancel() }
                } else if dm_import_available() {
                    Button(g.ready ? "Add Update or DLC…" : "Choose Files…", action: choose)
                }
            }
            if g.running {
                VStack(alignment: .leading, spacing: 6) {
                    ProgressView(value: g.fraction)
                    Text("\(g.phase) · \(Int((g.fraction * 100).rounded())) %").font(.footnote).monospacedDigit().foregroundStyle(.secondary)
                }
            } else if !g.ready, case let found = dm_import_found_dumps(), !found.isEmpty {
                Button(found.count == 1 ? "Import the dump in this app's folder" : "Import the \(found.count) files in this app's folder") { g.start(games: found, keys: nil, titleKeys: nil) }
            }
        }
    }
    private var note: String {
        if !g.message.isEmpty { return g.message }
        if g.running { return "Keep the app open until it is done." }
        if g.ready { let n = dm_dlc_count(); return n > 0 ? "Ready, with \(n) DLC. Add an update or more DLC at any time." : "Ready. Add an update or DLC at any time." }
        return dm_import_hint()
    }
}

/// A game's own look for the launcher: dm/theme.json in the app (build_ipa.sh copies the profile's launcher_theme.json), all optional:
/// {"accent": "#RRGGBB", "background": ["#RRGGBB", "#RRGGBB"], "title": "...", "subtitle": "...", "labels": {"DM_RENDER_SCALE": "Resolution"}, "defaults": {"DM_RENDER_SCALE": "0.85"}}
/// defaults: the game's own defaults on iOS for some rows (Reset to tested defaults returns to them; a saved choice still wins)
struct LauncherTheme: Decodable {
    var accent: String?
    var background: [String]?
    var title: String?
    var subtitle: String?
    var labels: [String: String]?
    var defaults: [String: String]?
    var pattern: String?   // "manga": rays and dots over the background (LauncherBackdrop)

    static func load(_ dir: URL?) -> LauncherTheme {
        guard let u = dir?.appendingPathComponent("theme.json"), let d = try? Data(contentsOf: u), let t = try? JSONDecoder().decode(LauncherTheme.self, from: d) else { return LauncherTheme() }
        return t
    }
    static func color(_ hex: String?) -> Color? {
        guard var h = hex?.trimmingCharacters(in: .whitespaces) else { return nil }
        if h.hasPrefix("#") { h.removeFirst() }
        guard h.count == 6, let v = UInt32(h, radix: 16) else { return nil }
        return Color(red: Double(v >> 16 & 0xff) / 255, green: Double(v >> 8 & 0xff) / 255, blue: Double(v & 0xff) / 255)
    }
    /// launcher.json's rows with the game's own names and defaults for some of them
    func relabeled(_ data: Data) -> Data {
        let labels = labels ?? [:], defaults = defaults ?? [:]
        guard !labels.isEmpty || !defaults.isEmpty, var root = (try? JSONSerialization.jsonObject(with: data)) as? [String: Any], let rows = root["settings"] as? [[String: Any]] else { return data }
        root["settings"] = rows.map { r -> [String: Any] in
            var r = r
            if let env = r["env"] as? String, let l = labels[env] { r["label"] = l }
            if let env = r["env"] as? String, let d = defaults[env] { r["default"] = d }
            return r
        }
        return (try? JSONSerialization.data(withJSONObject: root)) ?? data
    }
    var accentColor: Color? { LauncherTheme.color(accent) }
    var backgroundColors: [Color] { (background ?? []).compactMap { LauncherTheme.color($0) } }
}

/// A themed launcher's background: the theme's colours behind rays and a field of dots, as a comic page is inked
private struct LauncherBackdrop: View {
    let theme: LauncherTheme
    var body: some View {
        let dark = Color.black.opacity(0.28)
        ZStack {
            LinearGradient(colors: theme.backgroundColors, startPoint: .topLeading, endPoint: .bottomTrailing)
            Canvas { c, size in
                guard theme.pattern == "manga" else { return }
                let o = CGPoint(x: size.width * 0.17, y: size.height * 0.42), R = hypot(size.width, size.height)
                var rays = Path()
                for i in 0..<28 {
                    let a = Double(i) * 2 * .pi / 28, w = i % 2 == 0 ? 0.055 : 0.03
                    rays.move(to: o)
                    rays.addLine(to: CGPoint(x: o.x + cos(a - w) * R, y: o.y + sin(a - w) * R))
                    rays.addLine(to: CGPoint(x: o.x + cos(a + w) * R, y: o.y + sin(a + w) * R))
                    rays.closeSubpath()
                }
                c.fill(rays, with: .color(.white.opacity(0.07)))
                let step = 13.0
                var dots = Path(), y = 0.0, row = 0
                while y < size.height + step {
                    let r = 5.2 * max(0, (y / size.height) - 0.25)
                    if r > 0.4 {
                        var x = row % 2 == 0 ? 0.0 : step / 2
                        while x < size.width + step { dots.addEllipse(in: CGRect(x: x - r, y: y - r, width: 2 * r, height: 2 * r)); x += step }
                    }
                    y += step * 0.87; row += 1
                }
                c.fill(dots, with: .color(dark))
            }
        }
    }
}

/// A themed launcher's title: heavy slanted lettering inked in black, the subtitle on a black strip
private struct LauncherTitle: View {
    let title: String
    let subtitle: String?
    let accent: Color
    var body: some View {
        VStack(spacing: 4) {
            ZStack {
                ForEach(0..<8, id: \.self) { i in
                    lettering.foregroundStyle(.black).offset(x: 2.5 * cos(Double(i) * .pi / 4), y: 2.5 * sin(Double(i) * .pi / 4))
                }
                lettering.foregroundStyle(LinearGradient(colors: [.white, accent], startPoint: .top, endPoint: .bottom))
            }
            if let subtitle {
                Text(subtitle).font(.system(size: 15, weight: .heavy)).italic().foregroundStyle(.white)
                    .padding(.horizontal, 10).padding(.vertical, 3).background(Color.black).rotationEffect(.degrees(-2))
            }
        }
        .accessibilityElement(children: .combine)
    }
    private var lettering: some View {
        Text(title).font(.system(size: 34, weight: .black)).italic().multilineTextAlignment(.center).lineLimit(2).minimumScaleFactor(0.5)
    }
}

private struct LauncherView: View {
    @ObservedObject var m: LauncherModel
    @ObservedObject var files: GameFilesModel
    var theme = LauncherTheme()
    let play: () -> Void
    @State private var memory = os_proc_available_memory()
    @State private var inAdvanced = false
    @State private var checking = false
    @State private var check = 0   // which Play the running check is for: one the player went on from without it is dropped
    @State private var report: SaveSyncReport?
    @State private var asking: SaveSyncReport.Step?
    @State private var pickingCloudFolder = false
    @State private var pickingGame = false
    @State private var cloudFolder = ""
    @State private var cloudNote = ""
    @Environment(\.accessibilityReduceMotion) private var reduceMotion

    private static let publisher: String? = LauncherPublisher.read()

    private var advancedChangedCount: Int {
        m.settings.filter { !$0.basic && !m.fixed.contains($0.env) && !$0.isDefault(m.values[$0.env] ?? $0.def) }.count
    }

    private func openAdvanced() {
        if reduceMotion { inAdvanced = true } else { withAnimation(.snappy(duration: 0.24, extraBounce: 0)) { inAdvanced = true } }
    }

    private func closeAdvanced() {
        if reduceMotion { inAdvanced = false } else { withAnimation(.snappy(duration: 0.24, extraBounce: 0)) { inAdvanced = false } }
    }

    var body: some View {
        GeometryReader { geometry in
            // Landscape: the game's tile, name and Play on the left third, the settings beside them; upright (Rotation, an iPad turned), the header above the settings
            if geometry.size.width >= geometry.size.height {
                HStack(spacing: 0) {
                    header(icon: 96)
                        .padding(16)
                        .frame(width: geometry.size.width / 3, height: geometry.size.height)
                    settingsPane.frame(width: geometry.size.width * 2 / 3)
                }
            } else {
                VStack(spacing: 0) {
                    header(icon: 72).padding(.horizontal, 16).padding(.vertical, 12)
                    settingsPane
                }
            }
        }
        .background {
            if theme.backgroundColors.isEmpty { Surface.ground.ignoresSafeArea() }
            else { LauncherBackdrop(theme: theme).ignoresSafeArea() }
        }
        .tint(theme.accentColor)
        .preferredColorScheme(.dark)
        // The dump and its keys, several files at once and read where they are (a view of its own: a view takes one fileImporter)
        .background {
            Color.clear.fileImporter(isPresented: $pickingGame, allowedContentTypes: [.item], allowsMultipleSelection: true) { result in
                if case .success(let urls) = result, !urls.isEmpty { files.handle(urls) }
            }
        }
        // Native fileImporter above the landscape/portrait split: presents UIDocumentPickerViewController directly (not embedded as a child of a SwiftUI sheet host), avoids per-row Section modifiers (LNPANDY/NX2Apple#315), and keeps picker identity across orientation changes (seedds/nxnative#3278).
        .fileImporter(isPresented: $pickingCloudFolder, allowedContentTypes: [.folder]) { result in
            switch result {
            case .success(let url):
                if dm_store_cloud_saves(url) {
                    cloudNote = "Saved. The game uses this folder when you press Play."
                    refreshCloudSaves()
                } else {
                    cloudNote = "That folder could not be remembered — try a different one."
                }
            case .failure(let error):
                let ns = error as NSError
                if error is CancellationError || (ns.domain == NSCocoaErrorDomain && ns.code == NSUserCancelledError) { return }
                fputs("launcher: cloud-save folder picker failed: \(error.localizedDescription)\n", stderr)
                cloudNote = "That folder could not be opened — try a different one."
            }
        }
        .confirmationDialog(SaveSyncReport.chooseTitle, isPresented: isAsking(.choose), titleVisibility: .visible, presenting: report) { r in
            Button(r.localLabel(here: "iPhone")) { go(r.localChoice) }
            Button(r.cloudLabel) { go(r.cloudChoice) }
            Button("Cancel", role: .cancel) {}
        } message: { r in Text(r.chooseMessage(here: "iPhone")) }
        .confirmationDialog(SaveSyncReport.unreadableTitle, isPresented: isAsking(.unreadable), titleVisibility: .visible, presenting: report) { r in
            Button("Play This iPhone's Save") { go("offline") }   // the mount does not wait for the cloud again
            Button("Try Again") { DispatchQueue.main.async { start() } }
            Button("Cancel", role: .cancel) {}
        } message: { r in Text(r.unreadableMessage(here: "iPhone")) }
        .confirmationDialog(SaveSyncReport.missingTitle, isPresented: isAsking(.missing), titleVisibility: .visible, presenting: report) { r in
            Button("Try Again") { DispatchQueue.main.async { start() } }
            Button("Play Without Sending") { go("offline") }   // this iPhone's save, not sent: the next start compares again
            Button(r.sendLabel(here: "iPhone"), role: .destructive) { go(r.localChoice) }   // local:none
            Button("Cancel", role: .cancel) {}
        } message: { r in Text(r.missingMessage(here: "iPhone")) }
        .task {
            while !Task.isCancelled {
                memory = os_proc_available_memory()
                try? await Task.sleep(for: .seconds(2))
            }
        }
        // Rotation turns the screen as soon as it is picked, before Play (front_ios.m dm_rotation_set); the saved pick at once when the screen shows
        .onAppear {
            refreshCloudSaves()
            LanPlay.follow(m)
            if let v = m.values["DM_ROTATION"] { dm_rotation_set(v) }
        }
        .onChange(of: m.values["DM_NETWORK"] ?? "") { _, _ in LanPlay.follow(m) }
        .onChange(of: m.values["DM_ROTATION"]) { _, v in if let v { dm_rotation_set(v) } }
    }

    private func refreshCloudSaves() {
        var stale: ObjCBool = false
        cloudFolder = dm_cloud_saves_path(&stale) ?? ""
        if stale.boolValue && cloudFolder.isEmpty {
            cloudNote = "The folder you chose before is no longer readable. Please choose it again."
        }
    }

    private func header(icon size: CGFloat) -> some View {
        VStack(spacing: size > 72 ? 14 : 8) {
            GameIcon(art: appIcon().map { Image(uiImage: $0) }, side: size)
            if let title = theme.title { LauncherTitle(title: title, subtitle: theme.subtitle, accent: theme.accentColor ?? .accentColor) }   // the game's own title lettering (theme.json)
            else {
                Text((info("CFBundleDisplayName") as? String) ?? "Game")
                    .font(.system(.title, design: .rounded).weight(.bold)).multilineTextAlignment(.center).lineLimit(3)
            }
            Text(([Self.publisher] + ["Ver. \((info("CFBundleShortVersionString") as? String) ?? "1.0")"]).compactMap { $0 }.joined(separator: " · "))
                .font(.callout).foregroundStyle(.secondary).lineLimit(1)
            playButton
        }
    }

    private var settingsPane: some View {
        ZStack {
            if inAdvanced {
                advancedPage
                    .transition(reduceMotion ? .opacity : .asymmetric(insertion: .move(edge: .trailing), removal: .move(edge: .trailing)))
            } else {
                mainPage
                    .transition(reduceMotion ? .opacity : .asymmetric(insertion: .move(edge: .leading), removal: .move(edge: .leading)))
            }
        }
        .clipped()
    }

    private var mainPage: some View {
        ScrollView {
            VStack(spacing: 12) {
                if dm_import_available() || !files.ready { GameFilesBox(g: files) { pickingGame = true } }
                Box {
                    ForEach(m.settings.filter { $0.basic && m.visible($0) }) { SettingLine($0, m).equatable() }
                    AccountUserRow(checking: checking)
                    IOSCloudSavesRow(
                        checking: checking,
                        folder: cloudFolder,
                        note: cloudNote,
                        choose: { pickingCloudFolder = true },
                        clear: { dm_clear_cloud_saves(); refreshCloudSaves(); cloudNote = "" }
                    )
                }
                if PrewarmManifestUpdate.available || PrewarmUpload.available {
                    Box {
                        if PrewarmManifestUpdate.available { PrewarmManifestRow() }
                        if PrewarmUpload.available { PrewarmUploadRow() }
                    }
                }
                Box(inset: false) {
                    AdvancedNavRow(changed: advancedChangedCount, open: openAdvanced)
                }
                Box {
                    HStack(spacing: 12) {
                        RowLabel(icon: "memorychip") { Text("Memory available") }
                        Spacer(minLength: 8)
                        Text(ByteCountFormatter.string(fromByteCount: Int64(memory), countStyle: .memory))
                            .monospacedDigit().foregroundStyle(.secondary)
                    }
                }
            }
            .padding(.horizontal, 16).padding(.vertical, 16)
        }
        .scrollBounceBehavior(.basedOnSize)
    }

    private var advancedPage: some View {
        VStack(spacing: 0) {
            HStack(spacing: 10) {
                Button(action: closeAdvanced) {
                    Label("Back", systemImage: "chevron.left")
                }
                .accessibilityLabel("Back to game settings")
                Text("Advanced settings").font(.headline).lineLimit(1)
                Spacer(minLength: 8)
            }
            .padding(.horizontal, 16).padding(.vertical, 12)
            .background(Surface.ground)
            .overlay(alignment: .bottom) { Divider() }
            ScrollView {
                AdvancedSettingsContent(m: m)
            }
            .scrollBounceBehavior(.basedOnSize)
        }
    }

    @ViewBuilder var playButton: some View {
        let button = Button(action: start) {
            Label("Play", systemImage: "play.fill").font(.system(.title3, design: .rounded).weight(.semibold)).frame(maxWidth: 220)
        }.controlSize(.large).disabled(checking || !files.ready || files.running)   // no game files yet: the Game files row imports them
        if #available(iOS 26.0, *) { button.buttonStyle(.glassProminent) } else { button.buttonStyle(.borderedProminent) }
        if checking {
            VStack(spacing: 6) {
                HStack(spacing: 6) { ProgressView(); Text("Checking the cloud save…").font(.callout).foregroundStyle(.secondary) }
                Button("Play Without It") { check += 1; go("offline") }.font(.callout)
            }
        }
    }

    private func isAsking(_ step: SaveSyncReport.Step) -> Binding<Bool> {
        Binding(get: { asking == step }, set: { if !$0 && asking == step { asking = nil } })
    }

    /// Play, once the cloud's save is compared with this iPhone's (save_sync_report, SaveSyncReport): a save that changed on both sides is the player's pick, not the
    /// newer file's, and a cloud save that did not come is said so before the game starts without it.
    private func start() {
        dm_cloud_saves_env()   // DM_SAVE_SYNC from the picked folder, as the game's mount will read it (front_ios.m calls it again at the start)
        let folder = getenv("DM_SAVE_SYNC").map { String(cString: $0) }
        guard let folder, SaveSyncReport.syncEnabled(folder) else { go(nil); return }
        check += 1; checking = true; asking = nil
        let mine = check
        DispatchQueue.global(qos: .userInitiated).async {
            let r = Self.compare(folder: folder)
            DispatchQueue.main.async {
                guard checking, check == mine else { return }   // the player played without it
                checking = false
                switch SaveSyncReport.step(r) {
                case .play(let choice): go(choice)
                case let step: report = r; asking = step
                }
            }
        }
    }

    /// Blocks while the cloud's file downloads (SaveSyncReport.waitMs at most). nil: no report (the host then decides as it always did)
    private static func compare(folder: String) -> SaveSyncReport? {
        // getenv, not ProcessInfo.environment: main.m sets DM_SAVE and applies env.txt after that snapshot
        let slot = AccountUsers.effectiveSlot()
        guard let save = AccountUsers.saveDir(slot: slot) else { fputs("launcher: save sync: no DM_SAVE\n", stderr); return nil }
        var buf = [CChar](repeating: 0, count: 1024)
        let r = save.withCString { savePtr in
            folder.withCString { save_sync_report_user(savePtr, dm_save_title(), $0, Int32(slot), SaveSyncReport.waitMs, &buf, buf.count) }
        }
        guard r == 0 else {
            fputs("launcher: save sync: no report on \(save)\n", stderr)
            return nil
        }
        let line = String(cString: buf)
        fputs("launcher: save sync: \(line)\n", stderr)
        return SaveSyncReport(line: line)
    }

    private func go(_ choice: String?) {
        asking = nil
        AccountUsers.applyToEnv()
        if let choice { setenv("DM_SAVE_SYNC_CHOICE", choice, 1); fputs("launcher: DM_SAVE_SYNC_CHOICE=\(choice)\n", stderr) }
        play()
    }

    private func appIcon() -> UIImage? {
        if let i = UIImage(named: "AppIcon") { return i }
        guard let icons = info("CFBundleIcons") as? [String: Any], let primary = icons["CFBundlePrimaryIcon"] as? [String: Any],
              let files = primary["CFBundleIconFiles"] as? [String], let last = files.last else { return nil }
        return UIImage(named: last)
    }
}

// Whether this app has a launcher (front_ios.m shows it even without the game files, so they can be imported there)
@_cdecl("dm_launcher_present")
public func dmLauncherPresent() -> Bool {
    let dir = getenv("DM_APP_DM").map { URL(fileURLWithPath: String(cString: $0)) } ?? Bundle.main.resourceURL?.appendingPathComponent("dm")
    guard let url = dir?.appendingPathComponent("launcher.json") else { return false }
    return FileManager.default.fileExists(atPath: url.path)
}

// Shows the launcher over the root view controller and calls done once the settings are in the environment; false (done is not called) when there is no launcher
@_cdecl("dm_show_launcher")
public func dmShowLauncher(_ viewController: UnsafeMutableRawPointer, _ done: @convention(c) () -> Void) -> Bool {
    // a game of several programs (main.m): the running program's settings, in its dm/p<N>
    let dir = getenv("DM_APP_DM").map { URL(fileURLWithPath: String(cString: $0)) } ?? Bundle.main.resourceURL?.appendingPathComponent("dm")
    guard let url = dir?.appendingPathComponent("launcher.json"), let data = try? Data(contentsOf: url) else { return false }
    let theme = LauncherTheme.load(dir)
    guard let file = try? JSONDecoder().decode(SettingsFile.self, from: theme.relabeled(data)), !file.settings.isEmpty else { fputs("[RED] launcher: dm/launcher.json cannot be read; starting the game\n", stderr); return false }
    let model = LauncherModel(file.settings)
    let files = GameFilesModel()
    gameMenuModel = model   // the in-game menu shows and saves the same choices (GameMenu.swift)
    if ProcessInfo.processInfo.environment["DM_LAUNCHER"] == "0" && files.ready {   // (without the game files the launcher shows anyway: it imports them)
        fputs("launcher: off (DM_LAUNCHER=0)\n", stderr); model.apply(persist: false); return false }
    let parent = Unmanaged<UIViewController>.fromOpaque(viewController).takeUnretainedValue()
    var host: UIViewController?
    let view = LauncherView(m: model, files: files, theme: theme) {
        guard let h = host else { return }
        model.apply()
        LanPlay.finish()
        host = nil
        h.dismiss(animated: false) { done() }
    }
    let h = DmHostingController(rootView: view)
    h.modalPresentationStyle = .fullScreen
    host = h
    parent.present(h, animated: false)
    fputs("launcher: \(file.settings.count) settings shown\n", stderr)
    return true
}
