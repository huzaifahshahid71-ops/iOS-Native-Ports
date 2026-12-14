// SPDX-License-Identifier: Apache-2.0
shader_type canvas_item;
#include "res://shader/phone_dialogue_contour.gdshaderinc"
uniform float height_ratio=1.0;
uniform float frame_height=100.0;
uniform float frame_top=0.0;
uniform float region_height=200.0;
varying vec4 tint;
void vertex(){tint=COLOR;}
void fragment(){
    // Expand the quiet field while keeping the original soft alpha around
    // all four sides. A synthesized ellipse loses the authored feather.
    float y=UV.y;
    vec4 field=texture(TEXTURE,UV);
    vec3 blue=texture(TEXTURE,vec2(0.18,y)).rgb;
    // Keep the original watermark at its proportional scale in the center.
    vec2 original=vec2(UV.x,0.5+(UV.y-0.5)*height_ratio);
    if(original.y>=0.0 && original.y<=1.0){
        vec3 lettering=texture(TEXTURE,original).rgb-texture(TEXTURE,vec2(0.18,original.y)).rgb;
        blue+=lettering;
    }
    float local_y=frame_top+UV.y*frame_height;
    float feather=phone_dialogue_frame_feather(local_y,region_height);
    // The wider colored field can compete with white glyphs across several lines.
    blue*=mix(1.0,0.82,smoothstep(0.45,0.85,y));
    COLOR=tint*vec4(blue,field.a*feather);
}
