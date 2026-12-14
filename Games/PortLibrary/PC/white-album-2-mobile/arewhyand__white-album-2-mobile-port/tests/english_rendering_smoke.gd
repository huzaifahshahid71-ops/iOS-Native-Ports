# SPDX-License-Identifier: Apache-2.0
extends SceneTree

var game: Control
var checks := 0

func _initialize() -> void:
    run.call_deferred()

func require(condition: bool, message: String) -> void:
    checks += 1
    if not condition:
        push_error(message)
        quit(1)
        await process_frame
        assert(false, message)

func frame() -> void:
    if paused and is_instance_valid(game):
        game.notification(MainLoop.NOTIFICATION_APPLICATION_FOCUS_IN)
    await process_frame

func ready_dialogue() -> bool:
    var status = game.call("GetPortDiagnostics")
    return status["ui"] == "AdvMain" and status["dialogue_state"] == "WAIT_CLICK" and not status["wait"] and not status["animation_wait"]

func run() -> void:
    var launcher = load("res://scene/Launcher.tscn").instantiate()
    root.add_child(launcher)
    current_scene = launcher
    for n in range(180): await frame()
    await require(current_scene != launcher, "English game failed to mount")
    game = current_scene
    var adv = game.get("AdvMain")
    var label = adv.get("TextLabel")
    await require(label.get("EnglishLayout"), "English renderer not selected")

    # Advance the real VM to an authored multi-line passage, without injecting
    # translated dialogue or manufacturing the game background.
    var reached := false
    var last_advance := -120
    for n in range(6000):
        if n % 120 == 0 and game.get("VideoPlayer").get("IsPlaying"):
            game.call("OnVideoFinished")
        if ready_dialogue() and n - last_advance >= 30:
            var text = str(label.get("Text"))
            if text.length() > 100 and text.count("\\n") >= 2:
                reached = true
                break
            game.call("ClickAdv", true)
            last_advance = n
        await frame()
    await require(reached, "Did not reach the opening three-line English passage")
    game.set_process(false)
    var original_text: String = label.get("Text")
    print("WA2_ENGLISH_SCENE ", game.call("GetPortDiagnostics"))
    var original_segment: int = label.get("Segment")
    var actual = label.call("InspectLayout", original_text, -1, original_segment)
    await require(actual.bounds.end.y <= 150, "Opening English text extends below the dialogue box")
    await require(actual.bounds.size.x <= 784, "Opening English text exceeds the dialogue width")
    var rows := {}
    for glyph in actual.glyphs: rows[glyph.y] = true
    await require(rows.size() == 3, "Authored three-line passage should occupy three lines")
    await frame()
    RenderingServer.force_draw(false)
    await require(root.get_texture().get_image().save_png("res://build/english-opening.png") == OK, "Screenshot failed")
    await require(game.call("VerifyPortSaveRoundTrip"), "English dialogue save/load round trip failed")

    var punctuation = label.call("InspectLayout", "Hello~^world`", -1, -1)
    var decoded := ""
    for glyph in punctuation.glyphs: decoded += glyph.character
    await require(decoded == "Hello, world'", "English punctuation markers were lost")
    await require(label.get("VisiblePlainText") == decoded, "Native reader punctuation differs from game")
    await require(punctuation.glyphs[1].x == 14, "Latin glyph advance is not half-width")
    var escaped = label.call("InspectLayout", "\\<\\>\\^\\|", -1, -1)
    decoded = ""
    for glyph in escaped.glyphs: decoded += glyph.character
    await require(decoded == "<>^|", "Escaped literal symbols were dropped")
    await require(label.get("VisiblePlainText") == decoded, "Native reader dropped escaped literal symbols")
    var nested = label.call("InspectLayout", "<F20:A<F14:B>C>D", -1, -1)
    await require(nested.glyphs.map(func(g): return g.size) == [20, 14, 20, 28], "Nested font sizes do not restore correctly")
    var first = label.call("InspectLayout", "First\\kSecond", 9999, 0)
    await require(first.wait and first.complete and first.glyphs.size() == 5, "Click pause did not stop at first segment")
    await require(label.get("VisiblePlainText") == "First", "Native reader revealed text beyond a click pause")
    var second = label.call("InspectLayout", "First\\kSecond", 9999, 1)
    await require(not second.wait and second.complete and second.glyphs.size() == 11, "Click pause did not reveal second segment")
    var revealing = label.call("InspectLayout", "abcdef", 2, 0)
    await require(not revealing.complete and revealing.glyphs.size() == 2, "Typewriter reveal is not bounded by progress")
    await require(label.get("VisiblePlainText") == "ab", "Native reader typewriter reveal is not bounded")
    var wrapped = label.call("InspectLayout", "a".repeat(50) + " example", -1, -1)
    await require(wrapped.glyphs[51].x == 0 and wrapped.glyphs[51].y == 41, "English word was split instead of moved to next line")
    await require(label.get("VisiblePlainText") == "a".repeat(50) + " example", "Native reader inserted spaces at visual wraps")
    label.call("InspectLayout", "A\\nnew <F20:line>.", -1, -1)
    await require(label.get("VisiblePlainText") == "A new line.", "Native reader did not clean authored line breaks and tags")
    label.call("InspectLayout", "<Rbase|ruby> text", -1, -1)
    await require(label.get("VisiblePlainText") == "base text", "Ruby annotations were merged into native dialogue")
    for malformed in ["<", "\\", "<Rbase|ruby"]:
        label.call("InspectLayout", malformed, -1, -1)
    await require(true, "Truncated formatting must not crash")
    label.call("InspectLayout", original_text, -1, original_segment)
    print("WA2_ENGLISH_RENDERING passed checks=", checks, " rows=", rows.size(), " bounds=", actual.bounds)
    quit(0)
