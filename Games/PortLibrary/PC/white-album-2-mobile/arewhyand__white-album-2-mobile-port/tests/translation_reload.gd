# SPDX-License-Identifier: Apache-2.0
extends SceneTree
func _initialize(): run.call_deferred()
func run():
    var launcher = load("res://scene/Launcher.tscn").instantiate()
    root.add_child(launcher); current_scene = launcher
    for n in range(3): await process_frame
    launcher.call("VerifyTranslationReload")
