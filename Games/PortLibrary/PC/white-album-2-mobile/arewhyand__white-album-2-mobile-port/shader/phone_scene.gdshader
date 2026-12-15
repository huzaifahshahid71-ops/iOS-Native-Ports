// SPDX-License-Identifier: Apache-2.0
// Original transition timing/mask, with independent framing for each image.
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
uniform bool soft_surround=false;
uniform vec2 screen_size = vec2(1280.0,720.0);
uniform vec4 cur_rect = vec4(0.0,0.0,1280.0,720.0);
uniform vec4 next_rect = vec4(0.0,0.0,1280.0,720.0);
uniform vec4 incoming_cg_rect = vec4(0.0);
uniform float outgoing_margin_opacity = 1.0;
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
bool in_frame(vec2 uv) {
    return all(greaterThanEqual(uv,vec2(0.0))) && all(lessThanEqual(uv,vec2(1.0)));
}
vec4 get_color(sampler2D input_texture,vec2 input_size,vec2 uv,vec2 scale,vec2 offset){
	if(any(lessThan(abs(scale),vec2(0.00001)))){
		return vec4(0);
	}
	if (!in_frame(uv)) return vec4(0.0,0.0,0.0,soft_surround ? 0.0 : 1.0);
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
		return vec4(0.0,0.0,0.0,1.0);
	}
	vec4 bg_color=texture(input_texture,centered_uv);
	return bg_color;
}
void fragment() {
    vec2 current_uv = (UV * screen_size - cur_rect.xy) / cur_rect.zw;
    vec2 following_uv = (UV * screen_size - next_rect.xy) / next_rect.zw;
	vec4 mask_color=mask_valid ? texture(mask_texture,clamp(following_uv,vec2(0.0),vec2(1.0))) : vec4(1.0);
	vec4 cur_color=cur_valid ? get_color(cur_texture,cur_texture_size,current_uv,cur_scale,cur_offset) : vec4(0.0);
	vec4 next_color=next_valid ? get_color(next_texture,next_texture_size,following_uv,next_scale,next_offset) : vec4(0.0);
	if (next_color.a==0.0){
		next_color=vec4(0.0);
	}
	float result=(blend*2.0-(1.0-mask_color.r))*fead_weight;
	float final=clamp(result,0.0,1.0);

    if(soft_surround && cur_valid && next_valid && (!in_frame(current_uv) || !in_frame(following_uv))){
        // An empty margin belongs to the composition, so it follows the
        // same wipe as the framed art. Mix in premultiplied space to avoid a
        // dark seam appearing before the soft surround becomes visible.
        float alpha=mix(cur_color.a,next_color.a,final);
        COLOR=vec4(mix(cur_color.rgb*cur_color.a,next_color.rgb*next_color.a,final)/max(alpha,0.00001),alpha);
    }else if(cur_color.a==0.0){
		COLOR=next_color*vec4(1.0,1.0,1.0,blend);
	}else if(next_color.a==0.0){
		COLOR=cur_color*vec4(1.0,1.0,1.0,1.0-blend);
	}else{
		COLOR=mix(cur_color,next_color,final);
	}
	COLOR=fb_color(COLOR);
    COLOR.rgb *= background_light;
    if(outgoing_margin_opacity<1.0 && !in_frame((UV*screen_size-incoming_cg_rect.xy)/incoming_cg_rect.zw))
        COLOR.a *= outgoing_margin_opacity;
}

