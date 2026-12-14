# SPDX-License-Identifier: Apache-2.0
extends SceneTree

func _initialize() -> void:
    check_subtitles.call_deferred()

func frames(count: int = 8) -> void:
    for frame in range(count): await process_frame

func key(code: Key) -> void:
    for pressed in [true, false]:
        var event = InputEventKey.new()
        event.keycode = code
        event.pressed = pressed
        root.push_input(event, true)
        await process_frame
    await frames()

func require(ok: bool, message: String) -> bool:
    if ok: return true
    push_error(message)
    quit(1)
    return false

# English radio captions come from one aligned dialogue track per chapter.
# Cue text and timestamps belong to the local media and can differ by patch.
func english_drama_cue(tracks: Array, chapter: int, milliseconds: int) -> String:
    for track in tracks:
        if track.id != 80 or track.chapter != chapter: continue
        for cue in track.cues:
            if cue.begin <= milliseconds and milliseconds < cue.end: return cue.text
    return ""

func expect_english_cue(label: Label, expected: String, message: String) -> bool:
    if not require(not expected.is_empty(), "English fixture lacks the cue under test"): return false
    # Audio seeks take effect on a mixer tick. Fast headless frames can leave
    # the preceding caption on screen until the next tick even after seek().
    var deadline = Time.get_ticks_msec() + 1000
    while label.text != expected and Time.get_ticks_msec() < deadline:
        await process_frame
    return require(label.text == expected, message)

func check_subtitles() -> void:
    var launcher = load("res://scene/Launcher.tscn").instantiate()
    root.add_child(launcher)
    current_scene = launcher
    await frames(120)
    var game = current_scene
    if not require(game != launcher, "Subtitle test must launch with --play and original resource path"): return
    var manager = game.get("SubtitleMgr")
    var profile = str(game.get("SavPath")).replace("\\", "/").trim_suffix("/").get_file()
    var japanese = profile == "ja"
    var english = profile == "en" or profile.begins_with("en-")
    # Detect the edition using its actual UI, avoiding custom types over interop.
    var special = game.get("UiMgr").find_child("SpecialContentsMenu", true, false) != null
    if special:
        var tracks: Array = []
        var without_english_captions = english and OS.get_environment("WA2_TEST_DRAMA_NO_CAPTIONS") == "1"
        if english:
            var args = OS.get_cmdline_user_args()
            var resource_arg = args.find("--resources")
            var root_path = ""
            if resource_arg >= 0 and resource_arg + 1 < args.size():
                root_path = args[resource_arg + 1]
            else:
                for arg in args:
                    if arg.begins_with("--resources="): root_path = arg.trim_prefix("--resources=")
            if not require(not root_path.is_empty(), "Pass the imported folder with --resources"): return
            var subdir = "subtitles" if profile == "en" else "translations/" + profile.trim_prefix("en-")
            var path = root_path.path_join(subdir).path_join("special.en.json")
            if without_english_captions:
                if not require(not FileAccess.file_exists(path) and manager.get("EnglishDramaChapterCount") == 0, "Expected an English profile without imported radio captions"): return
            else:
                if not require(FileAccess.file_exists(path), "Provide aligned English radio captions or explicitly test their absence"): return
                var fixture = JSON.parse_string(FileAccess.get_file_as_string(path))
                if not require(fixture is Dictionary and fixture.get("chapters") is Array, "Invalid English radio caption fixture"): return
                tracks = fixture.chapters
        # Opening and closing a collection restores and writes its radio
        # bookmark. Keep the test independent of a listener's last chapter.
        var original_save_path = game.get("SavPath")
        var radio_fixture = DirAccess.create_temp("wa2-radio-caption-smoke")
        if not require(radio_fixture != null, "Could not create the radio playback test folder"): return
        game.set("SavPath", radio_fixture.get_current_dir() + "/")
        var player = load("res://script/Wa2DramaPlayer.cs").new()
        game.get("UiMgr").add_child(player)
        player.call("Open")
        if not require(player.find_child("Drama80Chapter0", true, false) != null, "Drama chapter selector missing"): return
        await key(KEY_DOWN)
        var focus = root.gui_get_focus_owner()
        if not require(focus != null and focus.name == "Drama80Chapter0", "Remote focus did not reach drama chapter"): return
        await key(KEY_ENTER)
        await frames()
        var audio = player.get_node("DramaAudio")
        if not require(player.get("CurrentChapter") == 0, "Remote activation did not start the selected chapter"): return
        audio.seek(3.0)
        await frames()
        var caption = player.find_child("DramaCaption", true, false)
        if not require(audio.playing, "Drama track did not play"): return
        if english and not without_english_captions:
            var cue = english_drama_cue(tracks, 0, 3000)
            if not await expect_english_cue(caption, cue, "First English drama cue did not match the imported chapter"): return
        elif not require(caption.text.is_empty() if japanese or without_english_captions else not caption.text.is_empty(), "Drama caption or language isolation failed"): return
        await key(KEY_P)
        if not require(audio.stream_paused, "Drama pause failed"): return
        await key(KEY_P)
        player.call("PlayChapter", 2)
        # The English song line in this chapter is in the same stream as
        # speech. The Chinese dataset has two overlapping streams at 457.1s.
        audio.seek(452.0 if english else 457.1)
        await frames()
        var song = player.find_child("SongCaption", true, false)
        if english:
            if not require(song.text.is_empty(), "A separate song track leaked into English playback"): return
            if without_english_captions:
                if not require(caption.text.is_empty(), "Another English profile's caption leaked into this track"): return
            else:
                var lyric = english_drama_cue(tracks, 2, 452000)
                if not await expect_english_cue(caption, lyric, "English lyric did not match the imported dialogue track"): return
        else:
            if not require(song.text.length() == 0 if japanese else song.text.length() > 0, "Song captions failed"): return
            if not require(caption.text.length() == 0 if japanese else caption.text.length() > 0, "Concurrent drama dialogue failed"): return
        await key(KEY_ESCAPE)
        await frames()
        if not require(not is_instance_valid(player), "Closing drama player did not release playback"): return
        game.set("SavPath", original_save_path)
    else:
        var audio = load("res://script/Wa2Audio.cs").new()
        var silence = AudioStreamWAV.new()
        silence.format = AudioStreamWAV.FORMAT_16_BITS
        silence.mix_rate = 8000
        var data = PackedByteArray()
        data.resize(8000 * 2 * 8)
        silence.data = data
        game.add_child(audio)
        audio.stream = silence
        audio.play()
        manager.call("ListenSe", 8365, audio)
        await frames()
        var label = manager.get("TextLabel")
        if not require(label.text.length() == 0 if japanese else label.text.length() > 0, "Main subtitle or Japanese isolation failed"): return
        if "Override test" == label.text: print("WA2_SUBTITLE_EXTERNAL_OVERRIDE passed")
        audio.seek(5.5)
        await frames()
        if not require(label.text == "", "Subtitle remained after interval end"): return
        audio.seek(0.3)
        await frames()
        if not require(label.text.length() == 0 if japanese else label.text.length() > 0, "Seek back failed"): return
        audio.stop()
        await frames()
        if not require(label.text == "", "Subtitle remained after audio stop"): return
    print("WA2_SUBTITLE_PLAYBACK passed special=", special, " profile=", profile)
    for child in root.get_children(): child.queue_free()
    await frames()
    quit(0)
