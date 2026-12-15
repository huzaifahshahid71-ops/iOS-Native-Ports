# SPDX-License-Identifier: Apache-2.0
extends SceneTree
var checks := 0
func _initialize() -> void: run.call_deferred()
func require(value: bool, message: String) -> void:
    checks += 1
    if not value:
        push_error(message)
        quit(1)
        assert(false, message)
func run() -> void:
    var launcher = load("res://scene/Launcher.tscn").instantiate()
    root.add_child(launcher)
    current_scene = launcher
    for n in range(30): await process_frame
    require(current_scene != launcher, "Game did not mount")
    var game = current_scene
    root.size = Vector2i(440, 956)
    root.content_scale_size = Vector2i(440, 956)
    root.content_scale_mode = Window.CONTENT_SCALE_MODE_CANVAS_ITEMS
    game.set_anchors_and_offsets_preset(Control.PRESET_TOP_LEFT)
    game.size = Vector2(1280, 720)
    game.scale = Vector2.ONE * (440.0 / 1280.0)
    game.position = Vector2(0, 140)
    var stage = load("res://script/Wa2PhoneStage.cs").new()
    root.add_child(stage)
    stage.call("Configure", game, Vector2(440, 956), 62.0, false, false, false)
    stage.call("PrepareSceneProbe", 1, false)
    await process_frame
    var defaults = stage.call("InspectPresentation")
    require(not defaults.recomposed, "Default framing changed the original scene")
    require(not defaults.backdrop_visible and not defaults.backdrop_rendering, "Disabled backdrop still renders")
    stage.call("Configure", game, Vector2(440, 956), 62.0, false, false, true)
    await process_frame
    require(stage.call("InspectPresentation").backdrop_visible, "Optional backdrop did not enable")
    for n in range(3): await process_frame
    RenderingServer.force_draw(false)
    root.get_texture().get_image().save_png("res://build/phone-soft-portrait.png")
    var backdrop_hash = stage.call("BackdropProbeHash")
    stage.call("PrepareSceneProbe", 2, false)
    for n in range(3): await process_frame
    RenderingServer.force_draw(false)
    require(stage.call("BackdropProbeHash") == backdrop_hash, "Characters leaked into the background-only ambient image")
    root.size = Vector2i(956, 440)
    root.content_scale_size = Vector2i(956, 440)
    game.scale = Vector2.ONE * (440.0 / 720.0)
    game.position = Vector2((956 - 1280 * game.scale.x) / 2, 0)
    stage.call("Configure", game, Vector2(956, 440), 0.0, false, false, true)
    for n in range(5): await process_frame
    RenderingServer.force_draw(false)
    root.get_texture().get_image().save_png("res://build/phone-soft-landscape.png")
    root.size = Vector2i(440, 956)
    root.content_scale_size = Vector2i(440, 956)
    game.scale = Vector2.ONE * (440.0 / 1280.0)
    game.position = Vector2(0, 140)
    stage.call("Configure", game, Vector2(440, 956), 62.0, false, true, false)
    for count in [1, 2]:
        stage.call("PrepareSceneProbe", count, false)
        for n in range(5): await process_frame
        var state = stage.call("InspectPresentation")
        require(state.recomposed, "Layered scene did not enter portrait composition")
        require(state.portrait_count == count, "A character disappeared from portrait composition")
        require(state.uniform_portraits, "Portraits are stretched")
        require(state.authored_draw_order, "Character overlap order differs from the original scene")
        require(state.reader_top >= 162 and state.reader_top < 700, "Reading area does not adapt to portrait height")
        require(state.original_viewport == Vector2(1280, 720), "Original save/render viewport was changed")
        for rect in state.bounds:
            require(rect.size.y > 600, "Cast was shrunk into floating half-bodies")
            require(rect.position.y >= -0.1 and rect.end.y <= 805, "Character baseline is not behind the reading area")
        RenderingServer.force_draw(false)
        root.get_texture().get_image().save_png("res://build/phone-portrait-%d.png" % count)
    game.call("SetWeather", 3, 1, 4, 0, 50, 0, 0)
    for n in range(3): await process_frame
    require(stage.call("InspectPresentation").weather_layers == 2, "Snow's foreground/background layers were lost")
    game.call("SetWeather", 1, 1, 4, 0, 50, 0, 0)
    for n in range(3): await process_frame
    require(stage.call("InspectPresentation").weather_layers == 3, "Petal layers were not replaced safely")
    stage.call("Configure", game, Vector2(440, 956), 62.0, true, true, false)
    await process_frame
    require(not stage.call("InspectPresentation").recomposed, "View original scene must restore authored framing")
    stage.call("Configure", game, Vector2(440, 956), 62.0, false, true, false)
    stage.call("PrepareSceneProbe", 3, false)
    await process_frame
    require(not stage.call("InspectPresentation").recomposed, "Crowded ensemble must keep the complete authored shot")
    stage.call("PrepareSceneProbe", 0, true)
    for n in range(3): await process_frame
    require(stage.call("InspectPresentation").recomposed, "CG must stay in the same transition compositor")
    RenderingServer.force_draw(false)
    root.get_texture().get_image().save_png("res://build/phone-cg-preserved.png")
    var cg_frame = stage.call("InspectPresentation").current_frame
    var samples = []
    for amount in [0.0, 0.5, 1.0]:
        stage.call("FadeProbe", amount)
        for n in range(2): await process_frame
        require(stage.call("InspectPresentation").recomposed, "CG fade changed renderer")
        require(stage.call("InspectPresentation").current_frame == cg_frame, "Outgoing CG reframed before fade finished")
        RenderingServer.force_draw(false)
        var shot = root.get_texture().get_image()
        var pixel = shot.get_pixel(220, 240)
        samples.append(pixel.r + pixel.g + pixel.b)
    require(samples[0] > 0.1 and samples[1] < samples[0] * 0.65 and samples[1] > samples[0] * 0.35, "CG did not fade smoothly in place")
    require(samples[2] < 0.02, "CG did not finish fading to black")
    stage.call("PrepareSceneProbe", 1, false)
    stage.call("Configure", game, Vector2(956, 440), 0.0, false, true, false)
    await process_frame
    require(stage.call("InspectPresentation").recomposed, "Adaptive landscape compositor did not activate")
    root.size = Vector2i(956, 440)
    root.content_scale_size = Vector2i(956, 440)
    game.scale = Vector2.ONE * (440.0 / 720.0)
    game.position = Vector2((956 - 1280 * game.scale.x) / 2, 0)
    stage.call("Configure", game, Vector2(956, 440), 0.0, false, false, true)
    stage.call("FadeProbe", 1.0)
    for n in range(6): await process_frame
    RenderingServer.force_draw(false)
    var faded_surround = root.get_texture().get_image().get_pixel(20, 220)
    require(faded_surround.r + faded_surround.g + faded_surround.b < 0.02, "Soft surround adds light after the background fades to black")
    stage.call("Configure", game, Vector2(956, 440), 0.0, false, false, false)
    await process_frame
    require(not stage.call("InspectPresentation").backdrop_rendering, "An intermediate blur pass remains active after backdrop is disabled")
    stage.call("ExportThemeProbe")
    print("WA2_PHONE_STAGE passed checks=", checks)
    quit(0)
