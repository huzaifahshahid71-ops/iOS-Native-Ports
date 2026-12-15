// SPDX-License-Identifier: Apache-2.0
// Separable background-only Gaussian. Fixed bounded work, no frame readback.
shader_type canvas_item;
uniform vec2 direction = vec2(1.0, 0.0);
void fragment() {
    vec4 color = texture(TEXTURE, UV);
    float total = 1.0;
    // Pair adjacent taps through linear filtering: a continuous 49-tap kernel
    // in 25 samples, without skipping pixels and aliasing fine fences/patterns.
    for (int i = 1; i <= 12; i++) {
        float a = float(i * 2 - 1);
        float b = a + 1.0;
        float wa = exp(-a * a / 128.0);
        float wb = exp(-b * b / 128.0);
        float weight = wa + wb;
        vec2 offset = direction * TEXTURE_PIXEL_SIZE * ((a * wa + b * wb) / weight);
        vec2 lower = TEXTURE_PIXEL_SIZE * 0.5;
        vec2 upper = vec2(1.0) - lower;
        color += (texture(TEXTURE, clamp(UV + offset, lower, upper)) +
            texture(TEXTURE, clamp(UV - offset, lower, upper))) * weight;
        total += weight * 2.0;
    }
    COLOR = color / total;
}
