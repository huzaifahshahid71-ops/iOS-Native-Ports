struct VSInput
{
    [[vk::location(0)]] float4 Position : TEXCOORD0;
    [[vk::location(1)]] float2 UV : TEXCOORD1;
    [[vk::location(2)]] float4 Color : TEXCOORD2;
};

struct VSOutput
{
    precise float4 Position : SV_Position;
    float2 Offset : TEXCOORD0;
    noperspective float4 Color : TEXCOORD1;
    float Fog : TEXCOORD2;
};

[[vk::binding(0, 1)]]
cbuffer VertexUniforms : register(b0, space1)
{
    row_major float4x4 ObjectToClip;
    float4 FogDepth;
    float4 ColorScale;
    float4 UVOffset;
    // The PC water (VSWaterPc) only: SDrawUniformsSDL::ClipPlane, then
    // Material[0] and [1].
    float4 ClipPlane;
    float4 WaterEye;            // the eye (root space); w: the patch's surface height
    float4 WaterLight;          // the direction to the light (root space)
};

[[vk::combinedImageSampler]] [[vk::binding(0, 2)]]
Texture2D<float4> Frame : register(t0, space2);
[[vk::combinedImageSampler]] [[vk::binding(0, 2)]]
SamplerState FrameSampler : register(s0, space2);

[[vk::binding(0, 3)]]
cbuffer FragmentUniforms : register(b0, space3)
{
    float4 AlphaTest;
    float4 FogColor;
    float4 ScreenScale;
};

static const float GS_COLOR_SCALE = 255.0 / 128.0;

// pow() for a base that can be 0. DXC emits GLSL.std.450 Pow, whose result
// SPIR-V leaves undefined for some bases, and on the Vulkan driver the port
// was measured on pow(saturate(x), y) with x <= 0 and y > 0 gave NaN, which
// left single white pixels on characters' seams and edges
// (docs/development/port/pc-data.md "Seams and white dots"). A zero base
// gives 0, the power's limit for a positive exponent.
float SafePow(float Base, float Exponent)
{
    return Base > 0.0 ? pow(Base, Exponent) : 0.0;
}

float3 SafeNormalize(float3 v)
{
    return v * rsqrt(max(dot(v, v), 1e-12));
}

VSOutput VSWater(VSInput Input)
{
    VSOutput Output;
    Output.Position = mul(Input.Position, ObjectToClip);
    Output.Offset = Input.UV;
    Output.Color = Input.Color * ColorScale;
    Output.Fog = saturate(Output.Position.w * FogDepth.x + FogDepth.y);
    return Output;
}

float4 PSWater(VSOutput Input) : SV_Target0
{
    float2 UV = Input.Position.xy * ScreenScale.xy + Input.Offset * ScreenScale.zw;
    float4 Texel = Frame.Sample(FrameSampler, UV);
    float4 Color = saturate(float4(Texel.rgb * Input.Color.rgb * GS_COLOR_SCALE, Input.Color.a * GS_COLOR_SCALE));
    Color.rgb = lerp(Color.rgb, FogColor.rgb, Input.Fog * FogColor.a);
    return Color;
}

// The PC water surface (PC-data mode only): WaterSurface.fx's
// AmbientHQ_VS20/AmbientHQ_PS20 as the PC release draws it. Sampler 0 is the
// frame behind the water (its alpha marks the water's own pixels, the PC's
// RefractionMask), sampler 1 the frame with the mirror group's reflected view
// drawn into the water, sampler 2 the material's normal map. Positions are
// root-space grid vertices with the waves and ripples applied; UV is the
// normal-map coordinate and Color.rg the wave normal's x and z (0.5 is 0).

struct VSWaterPcOutput
{
    precise float4 Position : SV_Position;
    float4 BumpUV1 : TEXCOORD0;
    float4 BumpUV2 : TEXCOORD1;
    float2 Slope : TEXCOORD2;
    float Fog : TEXCOORD3;
    float3 EyeTS : TEXCOORD4;
    float3 HalfTS : TEXCOORD5;
};

[[vk::combinedImageSampler]] [[vk::binding(1, 2)]]
Texture2D<float4> Reflection : register(t1, space2);
[[vk::combinedImageSampler]] [[vk::binding(1, 2)]]
SamplerState ReflectionSampler : register(s1, space2);
[[vk::combinedImageSampler]] [[vk::binding(2, 2)]]
Texture2D<float4> NormalMap : register(t2, space2);
[[vk::combinedImageSampler]] [[vk::binding(2, 2)]]
SamplerState NormalMapSampler : register(s2, space2);

[[vk::binding(0, 3)]]
cbuffer WaterPcUniforms : register(b0, space3)
{
    float4 EyeFlags;            // eye position (root space, unused here: WaterEye); w: 1 with a bump map
    float4 PcFogColor;          // fog colour; a: 1 when the material has fog
    float4 PcScreenScale;       // 1 / target width, 1 / target height
    float4 BumpFresnel;         // bump scale x, y; Fresnel power; specular level
    float4 FresnelScales;       // Fresnel min, max; reflection scale; refraction scale
    float4 LightPower;          // direction to the light (root space); specular power
    float4 ReflectionColor;     // gm_vReflection2DColor; w: 1 with the reflection pass
    float4 RefractionColor;     // gm_vRefraction2DColor; w: 1 with the refraction pass
    float4 SpecularColor;       // v4SpecularColor; w: 1 with SpecularEnabled
    float4 WaterDebug;          // x: OPENBLOOD_WATER_DEBUG view (0: off)
};

VSWaterPcOutput VSWaterPc(VSInput Input)
{
    VSWaterPcOutput Output;
    Output.Position = mul(float4(Input.Position.xyz, 1.0), ObjectToClip);
    // gm_vScrollPosition (ColorScale.xy) moves the four normal-map samples.
    float2 Scroll = ColorScale.xy;
    float2 UV = Input.UV;
    Output.BumpUV1.xy = UV + float2(Scroll.x, 0.0);
    Output.BumpUV1.zw = UV.yx + float2(Scroll.x, 0.0);
    Output.BumpUV2.xy = (UV - float2(0.0, Scroll.y * 1.2)) * 1.03;
    Output.BumpUV2.zw = (UV.yx - float2(0.0, Scroll.y * 1.2)) * 1.03;
    Output.Slope = Input.Color.rg * 2.0 - 1.0;
    // AmbientHQ_VS20 is a vs_1_1 program: the eye and light directions are
    // per vertex, in the tangent space of the tangent (1, 0, 0), the
    // binormal (0, 0, 1) and the unnormalised wave normal, the eye from the
    // flat grid position (IN.v4Position, without the waves). The pixel shader
    // gets them interpolated across the PC's coarse grid (M00's sea: 7 x 7
    // quads of 2,143 units), so the Fresnel term and the highlight follow the
    // vertices' directions, not each pixel's.
    float3 Normal = float3(Output.Slope.x, 1.0, Output.Slope.y);
    float3 Eye = WaterEye.xyz - float3(Input.Position.x, WaterEye.w, Input.Position.z);
    float3 LightTS = SafeNormalize(float3(WaterLight.x, WaterLight.z, dot(Normal, WaterLight.xyz)));
    Output.EyeTS = SafeNormalize(float3(Eye.x, Eye.z, dot(Normal, Eye)));
    Output.HalfTS = LightTS + Output.EyeTS;
    float fFogDist = FogDepth.w > 0.5 ? length(WaterEye.xyz - Input.Position.xyz) : Output.Position.w;
    Output.Fog = saturate(fFogDist * FogDepth.x + FogDepth.y);
    return Output;
}

float3 WaterPcNormal(float2 UV)
{
    return float3((NormalMap.Sample(NormalMapSampler, UV).rg * 2.0 - 1.0) * BumpFresnel.xy, 0.0);
}

float4 PSWaterPc(VSWaterPcOutput Input) : SV_Target0
{
    float3 Bump = float3(0.0, 0.0, 1.0);
    if (EyeFlags.w != 0.0) {
        Bump = (WaterPcNormal(Input.BumpUV1.xy) + WaterPcNormal(Input.BumpUV1.zw) + WaterPcNormal(Input.BumpUV2.xy) +
            WaterPcNormal(Input.BumpUV2.zw)) * 0.25;
        Bump.z = sqrt(saturate(1.0 - dot(Bump.xy, Bump.xy)));
    }
    float3 EyeTS = SafeNormalize(Input.EyeTS);
    float CosAngleEye = abs(dot(Bump, EyeTS));
    float Fresnel = lerp(FresnelScales.x, FresnelScales.y, SafePow(saturate(1.0 - CosAngleEye), BumpFresnel.z));
    float2 Coords = Input.Position.xy * PcScreenScale.xy;
    float4 Reflect = 0.0;
    if (ReflectionColor.w != 0.0)
        Reflect = Reflection.Sample(ReflectionSampler, Coords + Bump.xy * FresnelScales.z) * float4(ReflectionColor.rgb, 1.0);
    if (SpecularColor.w != 0.0) {
        float3 Half = SafeNormalize(Input.HalfTS);
        Reflect.rgb += SpecularColor.rgb * SafePow(saturate(dot(Half, Bump)), LightPower.w) * BumpFresnel.w;
    }
    float4 Refract = 0.0;
    if (RefractionColor.w != 0.0) {
        float4 Distort = Frame.Sample(FrameSampler, Coords - Bump.xy * FresnelScales.w);
        Refract = Distort.a > 0.9 ? Distort : Frame.Sample(FrameSampler, Coords);
        Refract.rgb *= RefractionColor.rgb;
    }
    float3 Color;
    if (ReflectionColor.w != 0.0 && RefractionColor.w != 0.0)
        Color = lerp(Refract.rgb, Reflect.rgb, Fresnel);
    else if (ReflectionColor.w != 0.0)
        Color = Reflect.rgb * Fresnel;
    else
        Color = Refract.rgb;
    // OPENBLOOD_WATER_DEBUG: one term alone, without fog.
    if (WaterDebug.x == 1.0)
        return float4(saturate(Refract.rgb), 0.5);
    if (WaterDebug.x == 2.0)
        return float4(saturate(Reflect.rgb), 0.5);
    if (WaterDebug.x == 3.0)
        return float4(Fresnel.xxx, 0.5);
    if (WaterDebug.x == 4.0)
        return float4(Input.Fog * PcFogColor.a, CosAngleEye, 0.0, 0.5);
    Color = lerp(saturate(Color), PcFogColor.rgb, Input.Fog * PcFogColor.a);
    return float4(Color, 0.5);
}
