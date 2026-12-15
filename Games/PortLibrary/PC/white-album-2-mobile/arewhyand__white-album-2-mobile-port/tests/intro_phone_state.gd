# SPDX-License-Identifier: Apache-2.0
# Read-only resource probe against a separately supplied local game fixture.
extends SceneTree
func _initialize(): run.call_deferred()
func run():
    var launcher = load("res://scene/Launcher.tscn").instantiate()
    root.add_child(launcher); current_scene = launcher
    for n in range(3): await process_frame
    var game = current_scene
    if game == launcher: quit(1); return
    game.call("VerifyIntroSurround")
