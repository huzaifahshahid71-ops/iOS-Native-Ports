# SPDX-License-Identifier: Apache-2.0
extends SceneTree

func _initialize() -> void:
    run.call_deferred()

func run() -> void:
    if OS.get_environment("WA2_NATIVE_UI_TEST") != "1":
        push_error("Set WA2_NATIVE_UI_TEST=1 to exercise the phone startup path")
        quit(1)
        return
    var launcher = load("res://scene/Launcher.tscn").instantiate()
    root.add_child(launcher)
    current_scene = launcher
    for n in range(4): await process_frame
    var phone = root.get_node_or_null("PhoneUi")
    if phone == null or not phone.is_inside_tree() or not phone.is_node_ready():
        push_error("Phone interface was not attached after launcher startup")
        quit(1)
        return
    if launcher.visible:
        push_error("Legacy launcher should yield to the initialized phone interface")
        quit(1)
        return
    print("WA2_NATIVE_STARTUP passed: interface attached and ready, launcher hidden")
    quit(0)
