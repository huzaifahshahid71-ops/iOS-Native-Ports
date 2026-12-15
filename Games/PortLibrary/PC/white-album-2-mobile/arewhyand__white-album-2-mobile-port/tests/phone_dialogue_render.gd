# SPDX-License-Identifier: Apache-2.0
# Synthetic ornament only: no game artwork is committed with this GPU test.
extends SceneTree
var checks = {}
func frame():
    for n in range(3): await process_frame
    RenderingServer.force_draw(false)
    return root.get_texture().get_image()
func bright_bounds(image):
    var low=Vector2i(10000,10000)
    var high=Vector2i(-1,-1)
    for y in range(min(400,image.get_height())):
        for x in range(min(160,image.get_width())):
            var p=image.get_pixel(x,y)
            if p.r>0.8 and p.g>0.8:
                low=low.min(Vector2i(x,y));high=high.max(Vector2i(x,y))
    return Rect2i(low,high-low+Vector2i.ONE) if high.x>=0 else Rect2i()
func _initialize(): run.call_deferred()
func run():
    root.size=Vector2i(440,500)
    root.content_scale_size=Vector2i(440,500)
    root.content_scale_mode=Window.CONTENT_SCALE_MODE_CANVAS_ITEMS
    var background=ColorRect.new();background.color=Color.BLACK;background.size=Vector2(440,500);root.add_child(background)
    var source=Image.create(1248,208,false,Image.FORMAT_RGBA8);source.fill(Color.TRANSPARENT)
    for y in range(72,137):
        for x in range(168,233):
            if Vector2(x-200,y-104).length()<=32:source.set_pixel(x,y,Color.WHITE)
    source.fill_rect(Rect2i(608,37,32,10),Color.RED)
    source.fill_rect(Rect2i(608,159,32,10),Color.GREEN)
    var ornament=TextureRect.new();ornament.texture=ImageTexture.create_from_image(source)
    ornament.expand_mode=TextureRect.EXPAND_IGNORE_SIZE;ornament.stretch_mode=TextureRect.STRETCH_SCALE
    var material=ShaderMaterial.new();material.shader=load("res://shader/phone_dialogue_frame.gdshader");ornament.material=material;root.add_child(ornament)
    var previous=Vector2i.ZERO
    for height in [100,240]:
        ornament.size=Vector2(440,height)
        material.set_shader_parameter("height_ratio",height/(440.0/6.0))
        material.set_shader_parameter("frame_height",float(height))
        material.set_shader_parameter("region_height",float(height))
        var rendered=await frame()
        var bounds=bright_bounds(rendered)
        checks["ornament_is_round_"+str(height)]=bounds.size.x>=14 and abs(bounds.size.x-bounds.size.y)<=1
        checks["ornament_in_left_gutter_"+str(height)]=bounds.position.x>=20 and bounds.end.x<60
        if previous!=Vector2i.ZERO:checks["taller_panel_does_not_stretch_ornament"]=abs(previous.x-bounds.size.x)<=1 and abs(previous.y-bounds.size.y)<=1
        previous=bounds.size
        var upper_red=false;var lower_green=false;var doubled=false
        for y in range(height):
            var color=rendered.get_pixel(220,y)
            if y<height/2:
                upper_red=upper_red or color.r>.7
                doubled=doubled or color.g>.7
            else:
                lower_green=lower_green or color.g>.7
                doubled=doubled or color.r>.7
        checks["each_arc_stays_in_its_half_"+str(height)]=upper_red and lower_green and not doubled
    ornament.modulate=Color(1,1,1,0)
    checks["authored_window_fade_hides_ornament"]=bright_bounds(await frame()).size==Vector2i.ZERO
    ornament.modulate=Color.WHITE;material.set_shader_parameter("region_height",40.0)
    checks["decoration_cannot_bleed_below_reading_region"]=bright_bounds(await frame()).size==Vector2i.ZERO
    var field_source=Image.create(1248,208,false,Image.FORMAT_RGBA8)
    field_source.fill(Color(0,.55,1,1))
    field_source.fill_rect(Rect2i(0,0,150,208),Color(0,.55,1,.15))
    var field=TextureRect.new()
    field.texture=ImageTexture.create_from_image(field_source)
    field.expand_mode=TextureRect.EXPAND_IGNORE_SIZE
    field.stretch_mode=TextureRect.STRETCH_SCALE
    field.position=Vector2(0,300);field.size=Vector2(440,180)
    var field_material=ShaderMaterial.new()
    field_material.shader=load("res://shader/phone_dialogue_panel.gdshader")
    field_material.set_shader_parameter("frame_height",180.0)
    field_material.set_shader_parameter("region_height",180.0)
    field.material=field_material;root.add_child(field)
    var field_image=await frame()
    var middle=field_image.get_pixel(220,390).b
    var edge=field_image.get_pixel(45,390).b
    checks["expanded_field_retains_source_side_alpha"]=middle>.7 and abs(edge/middle-.15)<.025
    var passed=true
    for key in checks:
        print("DIALOGUE ",key,"=",checks[key]);passed=passed and checks[key]
    quit(0 if passed else 1)
