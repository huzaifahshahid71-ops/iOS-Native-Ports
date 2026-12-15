# SPDX-License-Identifier: Apache-2.0
extends SceneTree
var game
var checks := 0
var failed := false
func _initialize(): run.call_deferred()
func require(value, message: String):
    checks += 1
    if not value:
        failed = true
        push_error(message)
        quit(1)
func frame():
    if paused and is_instance_valid(game): game.notification(MainLoop.NOTIFICATION_APPLICATION_FOCUS_IN)
    await process_frame
func run():
    var launcher = load("res://scene/Launcher.tscn").instantiate()
    root.add_child(launcher)
    current_scene = launcher
    for n in range(90): await frame()
    game = current_scene
    require(game != launcher, "Game did not mount")
    if failed: return
    var ready := false
    for n in range(9000):
        var status = game.call("GetPortDiagnostics")
        if status.dialogue_state == "WAIT_CLICK" and not status.wait and not status.animation_wait:
            ready = true
            break
        if n % 120 == 0 and game.get("VideoPlayer").get("IsPlaying"): game.call("OnVideoFinished")
        await frame()
    require(ready, "No stable opening dialogue reached")
    if failed: return
    game.set_process(false)
    require(game.call("VerifyPortNestedSaveRoundTrip"), "Nested script stack or following state changed after save/load")
    require(game.call("VerifyPortSaveRecovery"), "Corrupt slot recovery or rejection before live-state reset failed")
    var adv = game.get("AdvMain")
    game.call("BeginPortRemoteChoiceProbe")
    var choice_flag = game.get("SelectIdx")
    var before = game.call("ReadSysFlag", choice_flag)
    require(not adv.call("CanSelectChoice", 1), "Disabled route choice reported enabled")
    adv.call("OnSelectMessageButtonDown", 1)
    require(adv.get("SelectMessageContainer").visible, "Disabled choice advanced the story")
    require(game.call("ReadSysFlag", choice_flag) == before, "Disabled choice changed persistent flags")
    adv.call("OnSelectMessageButtonDown", -1)
    adv.call("OnSelectMessageButtonDown", 99)
    require(adv.get("SelectMessageContainer").visible, "Invalid choice altered story state")
    require(adv.call("CanSelectChoice", 2), "Valid route choice rejected")
    adv.call("OnSelectMessageButtonDown", 2)
    require(not adv.get("SelectMessageContainer").visible, "Valid choice failed to commit")
    adv.call("OnSelectMessageButtonDown", 2) # stale duplicate must be harmless
    require(game.call("EndPortRemoteChoiceProbe") == 2, "Valid choice selected wrong route")
    require(game.call("VerifyPortSkipPolicy"), "Skip defaults, migration, consent or script gate failed")
    if failed: quit(1)
    else:
        print("WA2_READER_POLICY passed checks=", checks)
        quit(0)
