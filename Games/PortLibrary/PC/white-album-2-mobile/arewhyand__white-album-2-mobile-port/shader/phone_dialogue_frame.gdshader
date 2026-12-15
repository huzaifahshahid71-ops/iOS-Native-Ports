// SPDX-License-Identifier: Apache-2.0
shader_type canvas_item;
#include "res://shader/phone_dialogue_contour.gdshaderinc"
uniform float height_ratio = 1.0;
uniform float frame_height=100.0;
uniform float frame_top=0.0;
uniform float region_height=200.0;
varying vec4 tint;
void vertex(){tint=COLOR;}
void fragment() {
    // Recompose the plain middle arcs around the taller reading region. Their
    // original texture supplies the light/rings; no snowflake is stretched.
    float y=phone_dialogue_sample_y(UV);
    float arc=y<0.5?0.20:0.79;
    // The curve expands with the reading band. Keep its highlight thinner
    // than the field so a tall passage does not turn it into a hard border.
    float rim_y=arc+(y-arc)*mix(1.0,height_ratio,0.55);
    vec4 rim=texture(TEXTURE,vec2(0.5,clamp(rim_y,0.0,1.0)));
    rim.a*=phone_dialogue_contour(UV.x,y);
    if((y<0.5)!=(rim_y<0.5))rim.a=0.0;
    bool left=UV.x<0.5;
    // Fit each complete ornament group into the corresponding text gutter.
    // This is a uniform scale in source coordinates, not a squeezed snowflake.
    float group_scale=0.82;
    float source_x=left?0.16+(UV.x-0.075)/group_scale:0.84+(UV.x-0.92)/group_scale;
    vec2 source=vec2(source_x,0.5+(UV.y-0.5)*height_ratio/group_scale);
    vec4 ornament=texture(TEXTURE,source);
    // White snowflake branches and particles are distinct from the blue rim.
    ornament.a*=smoothstep(0.48,0.72,ornament.r/max(0.001,ornament.b));
    if(source.y<0.0 || source.y>1.0 || (left && (source.x<0.06 || source.x>0.29)) || (!left && (source.x<0.74 || source.x>0.93)))ornament=vec4(0.0);
    float a=ornament.a+rim.a*(1.0-ornament.a);
    vec3 rgb=(ornament.rgb*ornament.a+rim.rgb*rim.a*(1.0-ornament.a))/max(a,0.001);
    float local_y=frame_top+UV.y*frame_height;
    a*=phone_dialogue_frame_feather(local_y,region_height);
    COLOR=tint*vec4(rgb,a);
}
