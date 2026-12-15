#include <metal_stdlib>
using namespace metal;

struct PresentVertex {
    float4 position [[position]];
    float2 uv;
};

vertex PresentVertex presentVertex(uint id [[vertex_id]]) {
    float2 uv = float2((id << 1) & 2, id & 2);
    return {float4(uv.x * 2.0f - 1.0f, 1.0f - uv.y * 2.0f, 0.0f, 1.0f), uv};
}

fragment half4 presentFragment(PresentVertex input [[stage_in]],
                               texture2d<half> frameTexture [[texture(0)]]) {
    constexpr sampler bilinear(coord::normalized, filter::linear, address::clamp_to_edge);
    return frameTexture.sample(bilinear, input.uv);
}

// Narrow the bilinear transition to approximately one output pixel on magnification.
// Combine a 4x4 cubic B-spline footprint into four bilinear samples.
fragment half4 cubicFragment(PresentVertex input [[stage_in]],
                             texture2d<half> frameTexture [[texture(0)]]) {
    constexpr sampler bilinear(coord::normalized, filter::linear, address::clamp_to_edge);
    const float2 size(frameTexture.get_width(), frameTexture.get_height());
    const float2 pos = input.uv * size - 0.5f;
    const float2 base = floor(pos);
    const float2 f = pos - base;
    const float2 g = 1.0f - f;
    const float2 w0 = g * g * g / 6.0f;
    const float2 w1 = (4.0f - 6.0f * f * f + 3.0f * f * f * f) / 6.0f;
    const float2 w2 = (4.0f - 6.0f * g * g + 3.0f * g * g * g) / 6.0f;
    const float2 w3 = f * f * f / 6.0f;
    const float2 left = w0 + w1;
    const float2 right = w2 + w3;
    const float2 a = (base - 0.5f + w1 / left) / size;
    const float2 b = (base + 1.5f + w3 / right) / size;
    const float4 top = mix(float4(frameTexture.sample(bilinear, a)),
                           float4(frameTexture.sample(bilinear, float2(b.x, a.y))), right.x);
    const float4 bottom = mix(float4(frameTexture.sample(bilinear, float2(a.x, b.y))),
                              float4(frameTexture.sample(bilinear, b)), right.x);
    return half4(mix(top, bottom, right.y));
}

fragment half4 crispFragment(PresentVertex input [[stage_in]],
                             texture2d<half> frameTexture [[texture(0)]]) {
    constexpr sampler linearSampler(coord::normalized, filter::linear, address::clamp_to_edge);
    float2 size(frameTexture.get_width(), frameTexture.get_height());
    float2 p = input.uv * size;
    float2 footprint = clamp(fwidth(p), float2(0.001f), float2(1.0f));
    float2 center = floor(p) + 0.5f;
    float2 distance = p - center;
    float2 offset = sign(distance) * max(abs(distance) - 0.5f * (1.0f - footprint), 0.0f) / footprint;
    return frameTexture.sample(linearSampler, (center + offset) / size);
}

// AMD Contrast Adaptive Sharpening (CAS) for crisp textures without edge ringing
fragment half4 casFragment(PresentVertex input [[stage_in]],
                           texture2d<half> frameTexture [[texture(0)]]) {
    constexpr sampler smp(coord::normalized, filter::linear, address::clamp_to_edge);
    float2 texSize(frameTexture.get_width(), frameTexture.get_height());
    float2 dx = float2(1.0f / texSize.x, 0.0f);
    float2 dy = float2(0.0f, 1.0f / texSize.y);
    float2 uv = input.uv;

    // 5-tap cross fetch
    half3 a = frameTexture.sample(smp, uv - dy).rgb;
    half3 b = frameTexture.sample(smp, uv - dx).rgb;
    half3 e = frameTexture.sample(smp, uv).rgb;
    half3 d = frameTexture.sample(smp, uv + dx).rgb;
    half3 c = frameTexture.sample(smp, uv + dy).rgb;

    half3 min_rgb = min(min(a, b), min(c, d));
    half3 max_rgb = max(max(a, b), max(c, d));

    half3 amp = clamp(min(min_rgb, 2.0h - max_rgb) / (max_rgb + 1e-4h), 0.0h, 1.0h);
    half3 w = -sqrt(amp) * 0.20h;

    half3 peak = (a + b + c + d) * w + e;
    half3 sharpened = clamp(peak / (1.0h + 4.0h * w), 0.0h, 1.0h);
    return half4(sharpened, 1.0h);
}

// FXAA / Fast Approximate Anti-Aliasing for smoothing polygon jaggies
fragment half4 fxaaFragment(PresentVertex input [[stage_in]],
                            texture2d<half> frameTexture [[texture(0)]]) {
    constexpr sampler smp(coord::normalized, filter::linear, address::clamp_to_edge);
    float2 texSize(frameTexture.get_width(), frameTexture.get_height());
    float2 invSize = 1.0f / texSize;
    float2 uv = input.uv;

    half3 rgbM  = frameTexture.sample(smp, uv).rgb;
    half3 rgbNW = frameTexture.sample(smp, uv + float2(-0.5f, -0.5f) * invSize).rgb;
    half3 rgbNE = frameTexture.sample(smp, uv + float2( 0.5f, -0.5f) * invSize).rgb;
    half3 rgbSW = frameTexture.sample(smp, uv + float2(-0.5f,  0.5f) * invSize).rgb;
    half3 rgbSE = frameTexture.sample(smp, uv + float2( 0.5f,  0.5f) * invSize).rgb;

    const half3 luma = half3(0.299h, 0.587h, 0.114h);
    half lumaM  = dot(rgbM,  luma);
    half lumaNW = dot(rgbNW, luma);
    half lumaNE = dot(rgbNE, luma);
    half lumaSW = dot(rgbSW, luma);
    half lumaSE = dot(rgbSE, luma);

    half lumaMin = min(lumaM, min(min(lumaNW, lumaNE), min(lumaSW, lumaSE)));
    half lumaMax = max(lumaM, max(max(lumaNW, lumaNE), max(lumaSW, lumaSE)));

    float2 dir;
    dir.x = -((lumaNW + lumaNE) - (lumaSW + lumaSE));
    dir.y =  ((lumaNW + lumaSW) - (lumaNE + lumaSE));

    half dirReduce = max((lumaNW + lumaNE + lumaSW + lumaSE) * 0.25h * (1.0h / 8.0h), (1.0h / 128.0h));
    half rcpDirMin = 1.0h / (min(abs(dir.x), abs(dir.y)) + dirReduce);
    dir = min(float2(8.0f), max(float2(-8.0f), dir * float(rcpDirMin))) * invSize;

    half3 rgbA = 0.5h * (
        frameTexture.sample(smp, uv + dir * (1.0f / 3.0f - 0.5f)).rgb +
        frameTexture.sample(smp, uv + dir * (2.0f / 3.0f - 0.5f)).rgb);
    half3 rgbB = rgbA * 0.5h + 0.25h * (
        frameTexture.sample(smp, uv + dir * -0.5f).rgb +
        frameTexture.sample(smp, uv + dir *  0.5f).rgb);

    half lumaB = dot(rgbB, luma);
    half3 result = ((lumaB < lumaMin) || (lumaB > lumaMax)) ? rgbA : rgbB;
    return half4(result, 1.0h);
}

// Retro CRT Trinitron display mode with authentic scanlines and phosphor glow
fragment half4 crtFragment(PresentVertex input [[stage_in]],
                           texture2d<half> frameTexture [[texture(0)]]) {
    constexpr sampler smp(coord::normalized, filter::linear, address::clamp_to_edge);
    float2 size(frameTexture.get_width(), frameTexture.get_height());
    float2 uv = input.uv;

    // Subtle CRT barrel curvature
    float2 cc = uv - 0.5f;
    float dist = dot(cc, cc);
    float2 curvedUv = uv + cc * (dist * 0.04f);
    if (curvedUv.x < 0.0f || curvedUv.x > 1.0f || curvedUv.y < 0.0f || curvedUv.y > 1.0f) {
        return half4(0.0h, 0.0h, 0.0h, 1.0h);
    }

    half3 color = frameTexture.sample(smp, curvedUv).rgb;

    // Scanlines based on native PS2 vertical line rasterization
    float scanline = sin(curvedUv.y * size.y * 3.14159265f);
    half scanMod = half(0.85f + 0.15f * scanline * scanline);

    // Subtle vignette
    float vig = clamp(1.0f - dist * 1.1f, 0.0f, 1.0f);

    return half4(color * scanMod * half(vig), 1.0h);
}
