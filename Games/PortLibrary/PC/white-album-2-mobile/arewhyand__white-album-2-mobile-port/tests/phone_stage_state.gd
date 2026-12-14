# SPDX-License-Identifier: Apache-2.0
# Real imported planes and transitions, without opening a desktop window.
extends SceneTree
var checks = {}
func require(value, label): checks[label] = bool(value)
func frames(count):
    for n in range(count): await process_frame
func _initialize(): run.call_deferred()
func run():
    var launcher = load("res://scene/Launcher.tscn").instantiate()
    root.add_child(launcher); current_scene = launcher
    await frames(30)
    var game = current_scene
    if game == launcher: quit(1); return
    game.set_anchors_and_offsets_preset(Control.PRESET_TOP_LEFT)
    game.size = Vector2(1280,720); game.scale = Vector2.ONE*(440.0/1280.0); game.position = Vector2(0,140)
    var stage = load("res://script/Wa2PhoneStage.cs").new(); root.add_child(stage)
    stage.call("Configure",game,Vector2(440,956),62.0,false,false,true,false)
    stage.call("PrepareSceneProbe",1,false)
    await frames(8)
    var settled = stage.call("InspectPresentation")
    require(settled.backdrop_visible and not settled.backdrop_rendering,"static soft surround retains its image without repeating GPU passes")
    stage.call("FadeProbe",0.3); await frames(2)
    require(stage.call("InspectPresentation").backdrop_rendering,"authored fade restarts background passes")
    await frames(6)
    require(not stage.call("InspectPresentation").backdrop_rendering,"passes stop again after a transition settles")
    stage.call("Configure",game,Vector2(440,956),62.0,false,true,true,true)
    for count in [1,2,3]:
        stage.call("PrepareSceneProbe",count,false); await frames(4)
        var state = stage.call("InspectPresentation")
        require(state.recomposed == (count<=2),"cast framing policy " + str(count))
        if count<=2:
            require(state.portrait_count == count and state.uniform_portraits,"visible cast remains proportional " + str(count))
            require(state.authored_draw_order,"authored overlap order remains intact " + str(count))
    stage.call("PrepareSceneProbe",0,true); await frames(4)
    var original = stage.call("InspectPresentation").current_frame
    for amount in [0.0,0.5,1.0]:
        stage.call("FadeProbe",amount); await frames(2)
        var state = stage.call("InspectPresentation")
        require(state.recomposed and state.current_frame == original,"outgoing CG framing remains fixed through fade " + str(amount))
    stage.call("Configure",game,Vector2(440,956),62.0,false,false,false,false); await frames(4)
    require(not stage.call("InspectPresentation").backdrop_rendering,"disabled surround consumes no auxiliary render passes")
    require(stage.call("InspectPresentation").original_viewport == Vector2(1280,720),"presentation leaves the original save viewport unchanged")
    var file = FileAccess.open("res://build/phone-stage-state.json",FileAccess.WRITE); file.store_string(JSON.stringify(checks,"  ")); file.close()
    for label in checks: print("STAGE_STATE ",label,"=",checks[label])
    quit(0 if checks.values().all(func(value): return value) else 1)
