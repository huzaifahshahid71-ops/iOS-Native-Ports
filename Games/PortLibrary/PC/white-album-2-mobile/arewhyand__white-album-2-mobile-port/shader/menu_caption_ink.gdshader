// SPDX-License-Identifier: Apache-2.0
shader_type canvas_item;
uniform sampler2D ink_strip : filter_linear, repeat_disable;
uniform float ink_top=0.0;
uniform float ink_height=12.0;
uniform float ink_pitch=0.0;
uniform float ink_lift=0.0;
varying float text_y;
void vertex(){text_y=VERTEX.y;}
void fragment(){
    float offset=text_y-ink_top;
    if(ink_pitch>0.0 && offset>=ink_pitch)offset=mod(offset,ink_pitch);
    float row=clamp(offset/max(1.0,ink_height),0.05,0.9);
    COLOR.rgb*=mix(texture(ink_strip,vec2(0.5,row)).rgb,vec3(1.0),ink_lift);
}
