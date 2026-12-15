import XCTest

/// Drives TheftPad in the Simulator through its real touch controls: the
/// overlay's buttons and sticks feed reG2's gamepad input exactly as on a
/// device. Screenshots are kept as attachments in the result bundle
/// (scripts/ios-uitest.sh exports them). GTA2 data must already be installed
/// in the app container (scripts/sim-seed-game-data.sh).
final class TheftPadUITests: XCTestCase {
    private var app: XCUIApplication!

    override func setUp() {
        continueAfterFailure = true
        XCUIDevice.shared.orientation = .landscapeLeft
        app = XCUIApplication()
        // TEST_RUNNER_GTA2* and TEST_RUNNER_TP_README* variables given to xcodebuild reach the app.
        for (key, value) in ProcessInfo.processInfo.environment
        where key.hasPrefix("GTA2") || key.hasPrefix("TP_README") {
            app.launchEnvironment[key] = value
        }
        app.launch()
    }

    private func snapshot(_ name: String) {
        let attachment = XCTAttachment(screenshot: XCUIScreen.main.screenshot())
        attachment.name = name
        attachment.lifetime = .keepAlways
        add(attachment)
    }

    private func button(_ identifier: String) -> XCUIElement {
        app.buttons.matching(identifier: identifier).firstMatch
    }

    private func pause(_ seconds: TimeInterval) {
        Thread.sleep(forTimeInterval: seconds)
    }

    /// From the intro to a city with the OK button only, as a player would.
    /// The Simulator draws OpenGL ES in software, a few frames a second, so
    /// presses are long and patient.
    private func enterGame() {
        let fire = button("fire")
        XCTAssertTrue(fire.waitForExistence(timeout: 30))
        for _ in 0..<40 where fire.label != "Fire" {
            fire.press(forDuration: 0.6)
            pause(5)
        }
        XCTAssertEqual(fire.label, "Fire", "the game did not start")
    }

    private func hold(_ element: XCUIElement, towards offset: CGVector, seconds: TimeInterval) {
        let center = element.coordinate(withNormalizedOffset: CGVector(dx: 0.5, dy: 0.5))
        let edge = element.coordinate(withNormalizedOffset: offset)
        center.press(forDuration: 0.05, thenDragTo: edge, withVelocity: .fast, thenHoldForDuration: seconds)
    }

    /// On a Simulator without game data: the import screen TheftPad shows first.
    func testFirstLaunchScreen() {
        let choose = app.buttons["Choose GTA2 Folder or File…"]
        XCTAssertTrue(choose.waitForExistence(timeout: 20))
        XCTAssertTrue(app.buttons["Import from TheftPad Folder"].exists)
        snapshot("00-first-launch")
        app.buttons["Import from TheftPad Folder"].tap()
        pause(2)
        snapshot("00-first-launch-empty-import-folder")
    }

    /// On a Simulator without game data, with a GTA2 folder in Files › TheftPad › Import
    /// (scripts/prepare-game-data.sh): the import runs and the game starts.
    func testImportFromTheftPadFolder() {
        let folderImport = app.buttons["Import from TheftPad Folder"]
        XCTAssertTrue(folderImport.waitForExistence(timeout: 20))
        folderImport.tap()
        pause(3)
        snapshot("05-importing")
        XCTAssertTrue(button("TheftPadMenu").waitForExistence(timeout: 300), "the game did not start after the import")
        pause(5)
        snapshot("06-game-started")
    }

    func testIPadWindowRotationKeepsControlsAndMenu() throws {
        try XCTSkipUnless(UIDevice.current.userInterfaceIdiom == .pad, "iPad window resizing")
        let menu = button("TheftPadMenu")
        XCTAssertTrue(menu.waitForExistence(timeout: 45))
        defer { XCUIDevice.shared.orientation = .landscapeLeft }
        for orientation in [UIDeviceOrientation.portrait, .landscapeLeft] {
            XCUIDevice.shared.orientation = orientation
            let window = app.windows.firstMatch
            let shape = NSPredicate { _, _ in
                let bounds = window.frame
                return orientation == .portrait ? bounds.height > bounds.width : bounds.width > bounds.height
            }
            let resized = XCTNSPredicateExpectation(predicate: shape, object: nil)
            XCTAssertEqual(XCTWaiter.wait(for: [resized], timeout: 15), .completed)
            XCTAssertTrue(menu.isHittable)
            XCTAssertGreaterThan(menu.frame.midX, window.frame.maxX - 100, "menu must follow the window’s right edge")
            XCTAssertTrue(window.frame.contains(button("fire").frame))
            XCTAssertTrue(button("fire").isHittable)
            menu.tap()
            XCTAssertTrue(app.buttons["Controls"].firstMatch.waitForExistence(timeout: 10))
            app.coordinate(withNormalizedOffset: CGVector(dx: 0.25, dy: 0.5)).tap()
        }
    }

    func testMenusAndSettings() {
        pause(30)
        snapshot("01-frontend")
        let menu = button("TheftPadMenu")
        XCTAssertTrue(menu.waitForExistence(timeout: 10))
        menu.tap()
        pause(12)
        snapshot("02-three-dot-menu")
        let controls = app.buttons["Controls"].firstMatch
        XCTAssertTrue(controls.waitForExistence(timeout: 15))
        controls.tap()
        pause(2)
        snapshot("02b-controls-menu")
        let settings = app.buttons["Touch Control Settings…"].firstMatch
        XCTAssertTrue(settings.waitForExistence(timeout: 15))
        settings.tap()
        pause(3)
        snapshot("03-touch-settings")
        app.buttons["Close touch control settings"].firstMatch.tap()
    }

    func testTouchControlsPlayTheGame() {
        enterGame()
        pause(6)
        snapshot("10-in-game")
        let pickup = app.coordinate(withNormalizedOffset: CGVector(dx: 0.38, dy: 0.72))
        pickup.press(forDuration: 0.05, thenDragTo: pickup.withOffset(CGVector(dx: 0, dy: -85)),
                     withVelocity: .fast, thenHoldForDuration: 4)
        snapshot("11-after-walking")
        button("fire").press(forDuration: 1.5)
        snapshot("12-after-firing")
        button("jump").tap()
        pause(1)
        button("next").tap()
        pause(1)
        snapshot("13-weapon-cycled")
        button("TheftPadMenu").tap()
        pause(2)
        snapshot("14-menu-pauses-game")
        app.buttons["Resume Game"].firstMatch.tap()
        pause(2)
        snapshot("15-resumed")
    }

    /// The three-dot menu's game-data, log and about actions.
    func testMenuActions() {
        let menu = button("TheftPadMenu")
        XCTAssertTrue(menu.waitForExistence(timeout: 60))
        pause(5)
        menu.tap()
        app.buttons["Help & About"].firstMatch.tap()
        pause(1)
        app.buttons["About TheftPad"].firstMatch.tap()
        XCTAssertTrue(app.alerts["TheftPad"].waitForExistence(timeout: 15))
        snapshot("20-about")
        app.alerts["TheftPad"].buttons["OK"].tap()
        pause(2)
        menu.tap()
        app.buttons["Game Data & Saves"].firstMatch.tap()
        pause(2)
        snapshot("21-game-data-menu")
        app.buttons["Back Up Saves to Files"].firstMatch.tap()
        let backup = app.alerts.firstMatch
        XCTAssertTrue(backup.waitForExistence(timeout: 15))
        snapshot("22-save-backup")
        backup.buttons["OK"].tap()
        pause(2)
        menu.tap()
        app.buttons["Help & About"].firstMatch.tap()
        pause(1)
        app.buttons["Share Diagnostic Log…"].firstMatch.tap()
        pause(4)
        snapshot("23-share-log")
    }

    // MARK: - Interface (docs/TOUCH-AND-MENU-GOAL-LOOP.md T1-T5)

    private let gameplayControls = ["move", "aim", "fire", "jump", "enter", "horn", "prev", "next", "pause",
                                    "brake", "gas"]

    private func control(_ identifier: String) -> XCUIElement {
        identifier == "move" || identifier == "aim" ? app.otherElements[identifier].firstMatch : button(identifier)
    }

    /// reG2's HUD on a wide screen, as fractions of the window: the respect bars at the top left, the multiplier,
    /// money and lives at the top right.
    private let hudZones = [CGRect(x: 0.0, y: 0.0, width: 0.22, height: 0.20),
                            CGRect(x: 0.55, y: 0.0, width: 0.33, height: 0.15)]

    /// The visible controls: at least 44 pt, inside the window, clear of reG2's HUD, overlapping neither each other
    /// nor the menu button.
    /// One accessibility snapshot for every frame: at software-rendered frame rates each query takes seconds.
    private func visibleFrames() -> [String: CGRect] {
        var frames: [String: CGRect] = [:]
        guard let root = try? app.snapshot() else { return frames }
        var pending: [XCUIElementSnapshot] = [root]
        while let node = pending.popLast() {
            if !node.identifier.isEmpty && !node.frame.isEmpty {
                frames[node.identifier] = node.frame
            }
            pending.append(contentsOf: node.children)
        }
        return frames
    }

    /// Whether two controls' shapes touch: discs as circles, pills and sticks by their frames shrunk to the
    /// rounded ends' inner edge.
    private func shapesOverlap(_ a: CGRect, _ b: CGRect) -> Bool {
        let round = { (r: CGRect) in abs(r.width - r.height) < 1 }
        if round(a) && round(b) {
            let distance = hypot(a.midX - b.midX, a.midY - b.midY)
            return distance < (a.width + b.width) / 2
        }
        let inset = { (r: CGRect) in r.insetBy(dx: round(r) ? r.width * 0.15 : 0, dy: round(r) ? r.height * 0.15 : 0) }
        return inset(a).intersects(inset(b))
    }

    private func checkLayout(_ name: String) {
        let all = visibleFrames()
        let window = app.windows.firstMatch.frame
        let hud = hudZones.map { CGRect(x: window.width * $0.minX, y: window.height * $0.minY,
                                        width: window.width * $0.width, height: window.height * $0.height) }
        var frames: [(String, CGRect)] = [("menu", all["TheftPadMenu"] ?? .zero)]
        for identifier in gameplayControls {
            guard let frame = all[identifier] else { continue }
            XCTAssertGreaterThanOrEqual(min(frame.width, frame.height), 43.5, "\(name): \(identifier) is under 44 pt")
            XCTAssertTrue(window.contains(frame), "\(name): \(identifier) leaves the window")
            for zone in hud {
                XCTAssertFalse(frame.intersects(zone), "\(name): \(identifier) covers the HUD")
            }
            frames.append((identifier, frame))
        }
        for (i, a) in frames.enumerated() {
            for b in frames[(i + 1)...] {
                XCTAssertFalse(shapesOverlap(a.1, b.1), "\(name): \(a.0) overlaps \(b.0)")
            }
        }
        snapshot("70-layout-\(name)")
    }

    /// MeleePad's menu: the titled root, the four groups, and the Controls toggles at work.
    /// Taps the three-dot menu, then each item of path in turn, retrying while a slow frame swallows a tap.
    private func choose(_ path: [String]) {
        let menu = button("TheftPadMenu")
        for attempt in 0..<4 {
            if attempt > 0 {
                // Close whatever is half open before trying again.
                app.coordinate(withNormalizedOffset: CGVector(dx: 0.4, dy: 0.5)).tap()
                pause(2)
            }
            menu.tap()
            var reached = true
            for item in path {
                let element = app.buttons[item].firstMatch
                guard element.waitForExistence(timeout: 8) else {
                    reached = false
                    break
                }
                element.tap()
                pause(1)
            }
            if reached {
                return
            }
        }
        XCTFail("could not choose \(path.joined(separator: " › "))")
    }

    func testThreeDotMenuStructure() {
        enterGame()
        pause(4)
        XCTAssertFalse(control("aim").isHittable, "the aim stick shows by default")
        let menu = button("TheftPadMenu")
        menu.tap()
        pause(2)
        snapshot("71-menu-root")
        for item in ["Resume Game", "Controls", "Game Data & Saves", "Help & About"] {
            XCTAssertTrue(app.buttons[item].firstMatch.waitForExistence(timeout: 10), "no \(item) in the menu")
        }
        app.buttons["Controls"].firstMatch.tap()
        pause(2)
        snapshot("72-menu-controls")
        app.buttons["Aim Stick"].firstMatch.tap()
        pause(3)
        XCTAssertTrue(control("aim").isHittable, "Aim Stick did not show the aim stick")
        snapshot("73-aim-stick-on")
        choose(["Controls", "Aim Stick"])
        pause(3)
        XCTAssertFalse(control("aim").isHittable, "Aim Stick did not hide the aim stick")
        choose(["Game Data & Saves"])
        pause(1)
        snapshot("74-menu-game-data")
        XCUIApplication().coordinate(withNormalizedOffset: CGVector(dx: 0.4, dy: 0.5)).tap()
        pause(2)
        choose(["Help & About"])
        pause(1)
        snapshot("75-menu-help")
        XCUIApplication().coordinate(withNormalizedOffset: CGVector(dx: 0.4, dy: 0.5)).tap()
        pause(2)
        choose(["Resume Game"])
    }

    /// The README's pictures (scripts/readme-images.sh): the controls on foot and in a car, the three-dot menu, its
    /// Controls group and the Touch Control Settings panel, over TP_README_BACKDROP in place of the game.
    /// Starts beside a parked car (scripts/sim-play-city.sh ste).
    func testReadmeImages() {
        let fire = button("fire")
        XCTAssertTrue(fire.waitForExistence(timeout: 60))
        XCTAssertTrue(waitForLabel(fire, "Fire", timeout: 60), "the city did not start")
        pause(4)
        snapshot("readme-on-foot")
        let enter = button("enter")
        var driving = false
        for attempt in 0..<4 where !driving {
            if attempt > 0 {
                hold(app.otherElements["move"], towards: CGVector(dx: 0.0, dy: 0.5), seconds: 1.0)
            }
            enter.press(forDuration: 0.6)
            driving = waitForLabel(enter, "Exit vehicle", timeout: 15)
        }
        XCTAssertTrue(driving, "the player did not get into a car")
        pause(3)
        snapshot("readme-driving")
        button("TheftPadMenu").tap()
        XCTAssertTrue(app.buttons["Controls"].firstMatch.waitForExistence(timeout: 10))
        pause(2)
        snapshot("readme-menu")
        app.buttons["Controls"].firstMatch.tap()
        XCTAssertTrue(app.buttons["Aim Stick"].firstMatch.waitForExistence(timeout: 10))
        pause(2)
        snapshot("readme-menu-controls")
        app.buttons["Touch Control Settings…"].firstMatch.tap()
        pause(3)
        snapshot("readme-settings")
    }

    /// Default layouts on foot and in a car. Starts beside a parked car (scripts/sim-play-city.sh ste).
    /// With reG2's TWIN STICK controls (port_controls = 1 in gta2_registry.ini): the aim stick shows on foot.
    func testTwinStickShowsAimStick() {
        let fire = button("fire")
        XCTAssertTrue(fire.waitForExistence(timeout: 60))
        XCTAssertTrue(waitForLabel(fire, "Fire", timeout: 60), "the city did not start")
        pause(4)
        XCTAssertNotNil(visibleFrames()["aim"], "TWIN STICK did not show the aim stick")
        checkLayout("twin-stick")
        hold(app.otherElements["aim"], towards: CGVector(dx: 1.0, dy: 0.5), seconds: 1.0)
        snapshot("79-twin-stick-aimed")
    }

    func testInterfaceLayout() {
        let fire = button("fire")
        XCTAssertTrue(fire.waitForExistence(timeout: 60))
        XCTAssertTrue(waitForLabel(fire, "Fire", timeout: 60), "the city did not start")
        pause(4)
        let onFoot = visibleFrames()
        XCTAssertNil(onFoot["aim"], "the aim stick shows by default")
        XCTAssertNil(onFoot["gas"], "GAS shows on foot")
        checkLayout("on-foot")
        let enter = button("enter")
        var driving = false
        for attempt in 0..<4 where !driving {
            if attempt > 0 {
                hold(app.otherElements["move"], towards: CGVector(dx: 0.0, dy: 0.5), seconds: 1.0)
            }
            enter.press(forDuration: 0.6)
            driving = waitForLabel(enter, "Exit vehicle", timeout: 15)
        }
        XCTAssertTrue(driving, "the player did not get into a car")
        pause(2)
        checkLayout("driving")
    }

    /// Every control at once, aim stick and pedals included, as the layout editor shows them, right- and
    /// left-handed. From the start menu, where the game draws little, so it also runs on the iPad Simulator.
    func testAllControlsLayout() {
        let menu = button("TheftPadMenu")
        XCTAssertTrue(menu.waitForExistence(timeout: 60))
        pause(10)
        for (index, mirrored) in [false, true].enumerated() {
            if mirrored {
                menu.tap()
                app.buttons["Controls"].firstMatch.tap()
                pause(1)
                app.buttons["Left-Handed Layout"].firstMatch.tap()
                pause(2)
            }
            menu.tap()
            app.buttons["Controls"].firstMatch.tap()
            pause(1)
            app.buttons["Touch Control Settings…"].firstMatch.tap()
            pause(2)
            let move = app.switches["Move controls"].firstMatch
            for _ in 0..<3 where !move.isHittable {
                app.otherElements["TouchControlSettings"].firstMatch.swipeUp()
            }
            // Turning it on hides the panel and shows the editor's Done button.
            let done = app.buttons["Finish moving touch controls"].firstMatch
            move.press(forDuration: 0.3)
            XCTAssertTrue(done.waitForExistence(timeout: 10), "Move controls did not open the layout editor")
            let frames = visibleFrames()
            // From the start menu the editor shows the on-foot layout: the accelerator shares the next weapon's
            // slot and the brake shows in vehicles.
            for identifier in gameplayControls where identifier != "gas" && identifier != "brake" {
                XCTAssertNotNil(frames[identifier], "\(identifier) is missing from the layout editor")
            }
            checkLayout(index == 0 ? "all-controls" : "all-controls-left-handed")
            app.buttons["Finish moving touch controls"].firstMatch.tap()
            pause(2)
        }
        menu.tap()
        app.buttons["Controls"].firstMatch.tap()
        pause(1)
        app.buttons["Left-Handed Layout"].firstMatch.tap()
    }

    /// The layout editor and the left-handed mirror, from the Touch Control Settings panel.
    func testLayoutEditorAndLeftHanded() {
        enterGame()
        pause(4)
        choose(["Controls", "Left-Handed Layout"])
        pause(3)
        checkLayout("left-handed")
        choose(["Controls", "Left-Handed Layout"])
        pause(2)
        choose(["Controls", "Touch Control Settings…"])
        pause(2)
        snapshot("76-touch-settings")
        let move = app.switches["Move controls"].firstMatch
        for _ in 0..<3 where !move.isHittable {
            app.otherElements["TouchControlSettings"].firstMatch.swipeUp()
        }
        let done = app.buttons["Finish moving touch controls"].firstMatch
        for _ in 0..<3 where !done.exists {
            move.coordinate(withNormalizedOffset: CGVector(dx: 0.5, dy: 0.5)).press(forDuration: 0.8)
            _ = done.waitForExistence(timeout: 8)
        }
        XCTAssertTrue(done.waitForExistence(timeout: 10), "Move controls did not open the layout editor")
        snapshot("77-layout-editor")
        button("fire").tap()
        pause(1)
        snapshot("78-layout-editor-selected")
        done.tap()
        pause(2)
        app.buttons["Resume Game"].firstMatch.exists ? app.buttons["Resume Game"].firstMatch.tap() : ()
    }

    private func waitForLabel(_ element: XCUIElement, _ label: String, timeout: TimeInterval) -> Bool {
        let deadline = Date().addingTimeInterval(timeout)
        while Date() < deadline {
            if element.label == label {
                return true
            }
            pause(1)
        }
        return element.label == label
    }

    /// Driving through the touch controls. The game must start beside a parked car, as Residential does
    /// (scripts/sim-play-city.sh ste).
    func testDrivingByTouch() {
        let fire = button("fire")
        XCTAssertTrue(fire.waitForExistence(timeout: 60))
        XCTAssertTrue(waitForLabel(fire, "Fire", timeout: 60), "the city did not start")
        pause(4)
        snapshot("30-on-foot")
        let enter = button("enter")
        var driving = false
        for attempt in 0..<4 where !driving {
            if attempt > 0 {
                // Closer to the cars parked to the west.
                hold(app.otherElements["move"], towards: CGVector(dx: 0.0, dy: 0.5), seconds: 1.0)
            }
            enter.press(forDuration: 0.6)
            driving = waitForLabel(enter, "Exit vehicle", timeout: 15)
        }
        XCTAssertTrue(driving, "the player did not get into a car")
        snapshot("31-in-car")
        let gas = button("gas")
        let brake = button("brake")
        XCTAssertTrue(gas.exists && gas.isHittable, "GAS does not show while driving")
        XCTAssertTrue(brake.exists && brake.isHittable, "BRAKE does not show while driving")
        XCTAssertEqual(button("jump").label, "Handbrake")
        // Full throttle: the last quarter of the GAS slider.
        gas.coordinate(withNormalizedOffset: CGVector(dx: 0.92, dy: 0.5)).press(forDuration: 3.0)
        snapshot("32-after-gas")
        hold(app.otherElements["move"], towards: CGVector(dx: 1.0, dy: 0.5), seconds: 1.5)
        snapshot("33-after-steering")
        brake.press(forDuration: 2.0)
        button("jump").press(forDuration: 0.6)
        snapshot("34-after-braking")
        enter.press(forDuration: 0.6)
        XCTAssertTrue(waitForLabel(enter, "Enter vehicle", timeout: 20), "the player did not get out")
        pause(2)
        XCTAssertFalse(gas.isHittable, "GAS still shows on foot")
        snapshot("35-on-foot-again")
    }

    /// Saving with reG2's AUTOSAVE on: PAUSE, then QUIT GAME tapped on the screen, then SAVE AND QUIT.
    func testSaveAndQuitByTouch() {
        enterGame()
        pause(6)
        button("pause").press(forDuration: 0.6)
        pause(3)
        snapshot("40-paused")
        // QUIT GAME, the pause menu's last line, tapped where reG2 draws it.
        app.coordinate(withNormalizedOffset: CGVector(dx: 0.40, dy: 0.59)).tap()
        pause(3)
        snapshot("41-quit-choices")
        button("fire").press(forDuration: 0.6)
        pause(8)
        snapshot("42-after-save-and-quit")
        XCTAssertTrue(waitForLabel(button("fire"), "OK", timeout: 30), "the game did not return to the start menu")
    }

    /// After testSaveAndQuitByTouch: OK through PLAY, LOAD GAME (selected when a save exists) and the city's
    /// autosave, back into the game.
    func testLoadSavedGameByTouch() {
        let fire = button("fire")
        XCTAssertTrue(fire.waitForExistence(timeout: 30))
        for step in 0..<5 {
            fire.press(forDuration: 0.6)
            pause(5)
            snapshot("5\(step)-frontend")
            if fire.label == "Fire" {
                break
            }
        }
        XCTAssertEqual(fire.label, "Fire", "the saved game did not load")
    }
}
