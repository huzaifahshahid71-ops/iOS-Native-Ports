// SPDX-License-Identifier: Apache-2.0
shader_type canvas_item;
varying vec4 window_tint;
uniform float extension = 0.0;
void vertex() { window_tint=COLOR; }
// Mobile-only contrast for text taller than the proportional original window.
// Its ornament, watermark and bright glow are rendered separately, unchanged.
void fragment() {
    // Sample only opaque, undecorated blue from the imported window. RGB in
    // transparent edge texels is not visible artwork and must not be exposed.
    // Preserve the source window's blue-to-cyan vertical light, rather than
    // enlarging one flat blue sample. This column contains no title lettering
    // or snowflakes, so the imported decoration is never stretched.
    vec3 quiet=texture(TEXTURE,vec2(.18,clamp(UV.y,.18,.82))).rgb;
    float envelope=texture(TEXTURE,UV).a;
    COLOR=vec4(quiet*window_tint.rgb,envelope*window_tint.a*.65*extension);
}
