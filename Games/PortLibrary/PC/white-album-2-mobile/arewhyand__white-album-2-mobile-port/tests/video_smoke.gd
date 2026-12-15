# SPDX-License-Identifier: Apache-2.0
# Plays the first opening video without skipping and checks frames advance.
extends SceneTree

var first_frame := -1
var started := 0
var first_seen := 0

func _initialize() -> void:
    setup.call_deferred()

func setup() -> void:
    var launcher = load("res://scene/Launcher.tscn").instantiate()
    root.add_child(launcher)
    current_scene = launcher
    started = Time.get_ticks_msec()

func _process(_delta: float) -> bool:
    var game = current_scene
    if started != 0 and Time.get_ticks_msec() - started > 20000:
        push_error("Opening video did not advance by 30 decoded frames within 20 seconds.")
        quit(1)
        return false
    if game == null or game.name != "EngineMain":
        return false
    var player = game.get("VideoPlayer")
    if player == null or not player.get("IsPlaying"):
        return false
    var current: int = player.get("CurrentFrame")
    if first_frame < 0:
        first_frame = current
        first_seen = Time.get_ticks_msec()
        return false
    if current < first_frame + 30:
        return false
    RenderingServer.force_draw(false)
    root.get_texture().get_image().save_png("res://build/video_smoke.png")
    print("WA2_VIDEO_SMOKE passed: frame %d -> %d in %d ms" % [first_frame, current, Time.get_ticks_msec() - first_seen])
    quit(0)
    return false
