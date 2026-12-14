# SPDX-License-Identifier: Apache-2.0
extends SceneTree
func _initialize():
    var stage = load("res://script/Wa2PhoneStage.cs").new()
    root.add_child.call_deferred(stage)
    stage.call_deferred("VerifySurroundPipeline")
