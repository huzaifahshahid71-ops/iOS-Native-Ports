# SPDX-License-Identifier: Apache-2.0
extends SceneTree

func _initialize() -> void:
    check_progression.call_deferred()

func check_progression() -> void:
    var launcher = load("res://scene/Launcher.tscn").instantiate()
    root.add_child(launcher)
    current_scene = launcher
    for frame in range(120):
        await process_frame
    var game = current_scene
    if game == launcher:
        push_error("Game did not mount.")
        quit(1)
        return
    game.call("SkipOpening")
    var title = game.get("UiMgr").get("TitleMenu")
    for frame in range(4): await process_frame
    await settle_title(title)
    var old_ic = game.call("ReadSysFlag", 0)
    var old_cc = game.call("ReadSysFlag", 1)
    var ok = true
    for flags in [[0, 0], [0, 1], [1, 0], [1, 1]]:
        game.call("WirtSysFlag", 0, flags[0])
        game.call("WirtSysFlag", 1, flags[1])
        var picker: Control = title.get("InitalStart")
        if flags[0] == 0:
            # Direct entry is still gated when a later clear flag appears on
            # its own, such as after importing incomplete progress.
            title.call("StartChapter", "2001")
            title.call("StartChapter", "3001")
            await process_frame
            ok = ok and game.call("GetPortDiagnostics")["script"] == ""
        title.call("OnStartButtonDown")
        if flags[0] == 0:
            ok = ok and not picker.is_visible_in_tree()
            var started = false
            for frame in range(180):
                await process_frame
                if game.call("GetPortDiagnostics")["script"] == "1001":
                    started = true
                    break
            ok = ok and started
            var transition: Node = game.get("UiMgr").get("Transition")
            for frame in range(90):
                if not transition.get("Busy"):
                    break
                await process_frame
            game.get("UiMgr").call("OpenTitleMenu")
            await settle_title(title)
        else:
            ok = ok and picker.is_visible_in_tree()
            ok = ok and not title.get("ICButton").disabled
            ok = ok and not title.get("CcButton").disabled
            ok = ok and title.get("CodeaButton").disabled == (flags != [1, 1])
            title.call("OnStartBackButtonDown")
    game.call("WirtSysFlag", 0, old_ic)
    game.call("WirtSysFlag", 1, old_cc)
    if not ok:
        push_error("New Game or the chapter picker did not match persistent completion flags.")
        quit(1)
        return
    print("WA2_PROGRESSION_MENU passed: fresh start and chapter unlocks; original flags restored")
    for child in root.get_children(): child.queue_free()
    for frame in range(4): await process_frame
    quit(0)

func settle_title(title: Control) -> void:
    var animation: AnimationPlayer = title.get("AnimationPlayer")
    for frame in range(8):
        if animation.is_playing():
            animation.advance(animation.current_animation_length + 0.01)
        await process_frame
