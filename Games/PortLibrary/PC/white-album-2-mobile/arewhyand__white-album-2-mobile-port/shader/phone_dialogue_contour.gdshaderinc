// SPDX-License-Identifier: Apache-2.0
// Both layers use the same contour for the expanded phone reading window.
float phone_dialogue_sample_y(vec2 uv) {
    float edge = abs(uv.x * 2.0 - 1.0);
    float belly = sqrt(max(0.002, 1.0 - edge * edge * edge));
    return 0.5 + (uv.y - 0.5) / belly;
}

float phone_dialogue_contour(float x, float y) {
    return smoothstep(0.0, 0.05, y) * (1.0 - smoothstep(0.95, 1.0, y)) *
        (1.0 - smoothstep(0.88, 1.0, abs(x * 2.0 - 1.0)));
}

float phone_dialogue_frame_feather(float y, float region_height) {
    return smoothstep(0.0, 12.0, y) *
        (1.0 - smoothstep(region_height - 12.0, region_height, y));
}
