// SPDX-License-Identifier: Apache-2.0
// Original portrait transition shader with an expandable presentation plane.
shader_type canvas_item;
uniform float background_light = 1.0;
uniform sampler2D cur_texture;
uniform sampler2D mask_texture;
uniform sampler2D next_texture;
uniform bool cur_valid = false;
uniform bool next_valid = false;
uniform bool mask_valid = false;
uniform vec2 cur_scale=vec2(1.0,1.0);
uniform vec2 cur_offset=vec2(0.0,0.0);
uniform vec2 next_scale=vec2(1.0,1.0);
uniform vec2 next_offset=vec2(0.0,0.0);
uniform float blend:hint_range(0.0, 1.0, 0.01)=0;
uniform float fead_weight:hint_range(0,50)=1;
uniform vec2 canvas_size=vec2(1280,720);
uniform bool center=false;
uniform vec2 draw_size = vec2(1280.0, 720.0);
uniform vec4 cast_y = vec4(0.0, 1.0, 720.0, 1.0);
uniform vec4 incoming_cg_rect = vec4(0.0);
uniform float outgoing_margin_opacity = 1.0;
uniform vec2 plane_origin = vec2(0.0);
uniform vec2 cur_draw_offset = vec2(0.0);
uniform vec2 next_draw_offset = vec2(0.0);
uniform float cur_draw_scale = 1.0;
uniform float next_draw_scale = 1.0;
uniform float cur_shift = 0.0;
uniform float next_shift = 0.0;
global uniform vec3 fb;
varying vec2 cur_texture_size;
varying vec2 mask_texture_size;
varying vec2 next_texture_size;
void vertex() {
    // Sample in the source texture's original dimensions.
    cur_texture_size = vec2(textureSize(cur_texture, 0));
	mask_texture_size = vec2(textureSize(mask_texture, 0));
	next_texture_size = vec2(textureSize(next_texture, 0));
}
vec4 fb_color(vec4 tex_color){
    float bias = length(fb- vec3(0.5)) * 2.0;
    vec3 target_color = vec3(step(0.5, fb));
    vec3 final_color = mix(tex_color.rgb, target_color, clamp(bias*0.6, 0.0, 1.0));
    return vec4(final_color, tex_color.a);
}
vec4 get_color(sampler2D input_texture,vec2 input_size,vec2 uv,vec2 scale,vec2 offset){
	if(any(lessThan(abs(scale),vec2(0.00001)))){
		return vec4(0);
	}
	vec2 size=vec2(input_size)/canvas_size;
	vec2 scaled_uv = (uv /scale);
	if(!center){
		offset-=vec2(0,0);
	}else{
		offset-=vec2((canvas_size.x-input_size.x)*0.5,canvas_size.y-input_size.y);
	}

    vec2 bg_offset = ((vec2(1.0)-scale)*0.5/scale)-(offset/canvas_size);
    vec2 centered_uv = (scaled_uv - bg_offset)/size;

	if (centered_uv.x > 1.0 || centered_uv.y > 1.0 || centered_uv.x < 0.0 ||centered_uv.y < 0.0) {
		return vec4(0.0);
	}
	vec4 bg_color=texture(input_texture,centered_uv);
    // Soften the lower crop where clothing meets the reading band.
    float pixel_y=centered_uv.y*input_size.y;
    bg_color.a*=1.0-smoothstep(input_size.y-45.0,input_size.y,pixel_y);
	return bg_color;
}
void fragment() {
    vec2 point=UV*draw_size;
    vec2 cur_uv=((point+cur_draw_offset)/cur_draw_scale-vec2(cur_shift,0.0))/canvas_size;
    vec2 next_uv=((point+next_draw_offset)/next_draw_scale-vec2(next_shift,0.0))/canvas_size;
	vec4 mask_color=mask_valid ? texture(mask_texture,clamp(cur_valid?cur_uv:next_uv,vec2(0.0),vec2(1.0))) : vec4(1.0);
	vec4 cur_color=cur_valid ? get_color(cur_texture,cur_texture_size,cur_uv,cur_scale,cur_offset) : vec4(0.0);
	vec4 next_color=next_valid ? get_color(next_texture,next_texture_size,next_uv,next_scale,next_offset) : vec4(0.0);
	if (next_color.a==0.0){
		next_color=vec4(0.0);
	}
	float result=(blend*2.0-(1.0-mask_color.r))*fead_weight;
	float final=clamp(result,0.0,1.0);

	if(cur_color.a==0.0){
		COLOR=next_color*vec4(1.0,1.0,1.0,blend);
	}else if(next_color.a==0.0){
		COLOR=cur_color*vec4(1.0,1.0,1.0,1.0-blend);
	}else{
		COLOR=mix(cur_color,next_color,final);
	}
	COLOR=fb_color(COLOR);
	COLOR.rgb *= background_light;
	float band_y=point.y+cast_y.x;
	COLOR.a*=smoothstep(0.0,cast_y.y,band_y)*
		(1.0-smoothstep(cast_y.z-cast_y.w,cast_y.z,band_y));
    vec2 screen_point=point+plane_origin;
    if(outgoing_margin_opacity<1.0 && (any(lessThan(screen_point,incoming_cg_rect.xy)) ||
        any(greaterThan(screen_point,incoming_cg_rect.xy+incoming_cg_rect.zw))))
        COLOR.a *= outgoing_margin_opacity;
}

