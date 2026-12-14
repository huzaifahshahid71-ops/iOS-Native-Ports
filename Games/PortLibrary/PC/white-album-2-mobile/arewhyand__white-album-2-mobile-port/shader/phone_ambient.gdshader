// SPDX-License-Identifier: Apache-2.0
// Surround only: the original scene is never blurred or recolored.
shader_type canvas_item;
uniform float background_light = 1.0;
uniform float display_aspect = 0.5;
uniform bool winter = false;
uniform sampler2D winter_texture : filter_linear, repeat_disable;
uniform vec2 display_size = vec2(440.0, 956.0);
uniform vec4 art_rect = vec4(0.0, 140.0, 440.0, 247.5);
varying vec4 canvas_tint;
void vertex() {
    canvas_tint = COLOR;
}
float frost(vec2 point, vec2 center, float size, float angle) {
    vec2 p=(point-center)/max(1.0,size);
    p=mat2(vec2(cos(angle),sin(angle)),vec2(-sin(angle),cos(angle)))*p;
    return texture(winter_texture,p+0.5).a;
}
void fragment() {
    float source_aspect = TEXTURE_PIXEL_SIZE.y / TEXTURE_PIXEL_SIZE.x;
    vec2 aspect = vec2(min(1.0, display_aspect / source_aspect), min(1.0, source_aspect / display_aspect));
    // This is an already-blurred color surround, not the scene artwork. A full
    // cover crop on a tall phone discards almost all horizontal variation and
    // turns patterned locations into a flat strip. Retain most of the source
    // color field; the sharp original scene keeps its separate authored aspect.
    vec2 uv = (UV - 0.5) * mix(vec2(1.0), aspect, 0.25) + 0.5;
    vec3 c = texture(TEXTURE, uv).rgb;
    float shade = 0.18 + 0.14 * smoothstep(0.25, 1.0, UV.y);
    // Preserve authored fades to black without adding a blue glow.
    vec3 result = c * (1.0 - shade);
    if (winter) {
        vec2 point = UV * display_size;
        bool portrait = display_size.y > display_size.x;
        float span = portrait ? display_size.x : display_size.y;
        float border = portrait ? art_rect.y : art_rect.x;
        float far_border = portrait ? art_rect.y+art_rect.w : art_rect.x+art_rect.z;
        float axis = portrait ? point.y : point.x;
        bool before = axis < border;
        float gap = before ? border : (portrait ? display_size.y : display_size.x)-far_border;
        if(gap>14.0 && (before || axis>far_border)){
            float along = portrait ? point.x : point.y;
            float across = before ? axis : axis-far_border;
            vec2 fan = vec2(along,across);
            float v = across/gap;
            float u = along/span;
            float edge = smoothstep(0.0, 0.38, before ? 1.0-v : v);
            float light = max(c.r,max(c.g,c.b));
            float luma = dot(result,vec3(0.2126,0.7152,0.0722));
            vec3 blue = luma*vec3(0.47,0.76,1.03);
            result = mix(result,blue,edge*0.72);
            // A broad glow echoes the dialogue window without duplicating
            // its outline. Feather it at the original artwork's boundary.
            float center = before ? 0.35 : 0.65;
            float glow = exp(-pow((v-center)/0.31,2.0)-pow((u-0.52)/0.47,2.0));
            result += vec3(0.026,0.15,0.23)*glow*light*edge;
            float weight = min(gap*(portrait ? 0.60 : 0.75),span*0.28);
            float main = frost(fan,vec2(span*(before ? 0.26 : 0.72),gap*(before ? 0.48 : 0.62)),weight,before ? -0.28 : 0.17);
            float mid = frost(fan,vec2(span*(before ? 0.55 : 0.43),gap*(before ? 0.63 : 0.48)),weight*0.43,0.42);
            float small = frost(fan,vec2(span*(before ? 0.76 : 0.24),gap*(before ? 0.28 : 0.77)),weight*0.23,-0.46);
            result += vec3(0.32,0.65,0.84)*(main*0.40+mid*0.36+small*0.46)*light*edge;
        }
    }
    COLOR = vec4(result, 1.0) * canvas_tint;
    COLOR.rgb *= background_light;
}
