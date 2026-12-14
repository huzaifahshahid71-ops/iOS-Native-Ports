// SPDX-License-Identifier: Apache-2.0
shader_type canvas_item;

uniform sampler2D artwork : filter_linear, repeat_disable;
uniform vec4 atlas_region;
uniform bool trace_artwork = false;
uniform float intensity = 0.27;
uniform float weight = 1.0;
uniform float strength = 0.0;
uniform vec2 art_size;
uniform vec2 spread;
varying float parent_alpha;

void vertex() {
    parent_alpha = COLOR.a;
}

vec4 sample_artwork(vec2 p) {
    vec2 uv = p / art_size + 0.5;
    vec2 inside = step(vec2(0.0), uv) * step(uv, vec2(1.0));
    vec4 pixel = texture(artwork, atlas_region.xy + clamp(uv, vec2(0.0), vec2(1.0)) * atlas_region.zw);
    return pixel * inside.x * inside.y;
}

float ink_mask(vec2 p) {
    vec4 pixel = sample_artwork(p);
    // The dock art includes a dim reflection. Trace its painted highlights.
    return pixel.a * smoothstep(0.10, 0.60, max(pixel.r, max(pixel.g, pixel.b)));
}

void fragment() {
    vec2 p = (UV - 0.5) * (art_size + 2.0 * spread);
    float alpha;
    vec3 color;
    if (trace_artwork) {
        vec2 d = spread * 0.52;
        float near = ink_mask(p + vec2(d.x, 0.0)) + ink_mask(p - vec2(d.x, 0.0))
                   + ink_mask(p + vec2(0.0, d.y)) + ink_mask(p - vec2(0.0, d.y));
        float corners = ink_mask(p + d) + ink_mask(p - d)
                      + ink_mask(p + vec2(d.x, -d.y)) + ink_mask(p + vec2(-d.x, d.y));
        float halo = ink_mask(p) * 0.25 + near * 0.16 + corners * 0.07;
        alpha = smoothstep(0.005, 0.46, halo) * 0.68;
        color = mix(vec3(0.07, 0.48, 0.70), vec3(0.31, 0.82, 0.99), smoothstep(0.02, 0.40, halo));
    } else {
        vec2 half_size = art_size * 0.5;
        float radius = min(8.0, min(half_size.x, half_size.y) * 0.60);
        vec2 corner = abs(p) - half_size + radius;
        float edge = length(max(corner, vec2(0.0))) + min(max(corner.x, corner.y), 0.0) - radius;
        // The controls are painted over this continuous field.
        float falloff = 1.0 - smoothstep(1.0, spread.y, edge);
        alpha = falloff * intensity;
        color = mix(vec3(0.12, 0.54, 0.70), vec3(0.28, 0.80, 0.95), falloff);
    }
    COLOR = vec4(color, alpha * strength * parent_alpha * weight);
}
