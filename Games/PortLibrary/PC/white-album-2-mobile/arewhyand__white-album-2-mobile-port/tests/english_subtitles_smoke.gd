# SPDX-License-Identifier: Apache-2.0
extends SceneTree

var game: Control
var checks := 0

func _initialize() -> void:
    run.call_deferred()

func frames(count := 8) -> void:
    for n in range(count):
        if paused and is_instance_valid(game): game.notification(MainLoop.NOTIFICATION_APPLICATION_FOCUS_IN)
        await process_frame

func require(ok: bool, message: String) -> void:
    checks += 1
    if not ok:
        push_error(message)
        quit(1)
        await process_frame
        assert(false, message)

func run() -> void:
    var launcher = load("res://scene/Launcher.tscn").instantiate()
    root.add_child(launcher)
    current_scene = launcher
    await frames(180)
    await require(current_scene != launcher, "Game did not mount")
    game = current_scene
    game.set_process(false)
    game.set("Label", 2001)
    game.set("CurMessageIdx", 0)
    var manager = game.get("SubtitleMgr")
    var label: Label = manager.get("TextLabel")
    var sound = game.get("SoundMgr")
    sound.call("PlaySe", 0, 8365, false, 0.0, 255)
    await frames()
    var audio = sound.get("SeAudios")[0]
    await require(audio.stream != null and audio.playing, "Real station announcement did not decode and play")
    await require(audio.stream.get_length() > 5, "Real announcement duration invalid")
    await require(label.text == "Houjou Station", "English sound-effect caption did not trigger")
    # A fixed-length stream tests seek beyond the cue independently of the
    # real announcement ending (which correctly detaches its subtitle).
    print("WA2_REAL_ANNOUNCEMENT seconds=", audio.stream.get_length())
    var silence = AudioStreamWAV.new()
    silence.format = AudioStreamWAV.FORMAT_16_BITS
    silence.mix_rate = 8000
    var data = PackedByteArray()
    data.resize(8000 * 2 * 10)
    silence.data = data
    audio.stream = silence
    audio.play()
    manager.call("ListenSe", 8365, audio)
    audio.seek(5.2)
    await frames()
    await require(label.text == "", "Caption survived its duration")
    audio.seek(0.3)
    await frames()
    await require(label.text == "Houjou Station", "Caption did not follow seek")
    audio.stream_paused = true
    await frames()
    await require(label.text == "Houjou Station", "Caption disappeared during pause")
    game.set("CurMessageIdx", 5)
    await frames()
    await require(label.text == "", "Caption ignored story cutoff")
    audio.stream_paused = false
    game.set("CurMessageIdx", 0)
    sound.call("PlaySe", 0, 8365, false, 0.0, 255)
    await frames()
    await require(label.text == "Houjou Station", "Caption did not restart")
    audio.stop()
    await frames()
    await require(label.text == "", "Caption remained after audio stop")
    print("WA2_ENGLISH_SUBTITLE_PLAYBACK passed checks=", checks)
    for child in root.get_children(): child.queue_free()
    await frames()
    quit(0)
