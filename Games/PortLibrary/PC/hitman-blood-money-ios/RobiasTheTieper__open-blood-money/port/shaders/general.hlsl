struct VSInput
{
    [[vk::location(0)]] float4 Position : TEXCOORD0;
    [[vk::location(1)]] float2 UV : TEXCOORD1;
    [[vk::location(2)]] float4 Color : TEXCOORD2;
};

struct VSOutput
{
    precise float4 Position : SV_Position;
    float2 UV : TEXCOORD0;
    float4 Color : TEXCOORD1;
    float Fog : TEXCOORD2;
    float Clip : SV_ClipDistance0;
};

[[vk::binding(0, 1)]]
cbuffer VertexUniforms : register(b0, space1)
{
    row_major float4x4 ObjectToClip;
    float4 FogDepth;
    float4 ColorScale;
    float4 UVOffset;
    float4 ClipPlane;
    // The PS2 angle blend's distance fade (StripsAngleBlendFade in
    // zoldviewsdl.cpp): Material[0] = near scale, near offset, far scale, far
    // offset; Material[1] = the eye in object space and the opacity (w 0: off).
    float4 Material[2];
};

[[vk::combinedImageSampler]] [[vk::binding(0, 2)]]
Texture2D<float4> Diffuse : register(t0, space2);
[[vk::combinedImageSampler]] [[vk::binding(0, 2)]]
SamplerState DiffuseSampler : register(s0, space2);

[[vk::binding(0, 3)]]
cbuffer FragmentUniforms : register(b0, space3)
{
    float4 AlphaTest;
    float4 FogColor;
    float4 Modulate;
    // Per-pixel character lighting (PSBonePixel): the bone draw's three
    // directional lights in object space, their colours and the ambient, in
    // the 0 to 255 units of the per-vertex lighting.
    float4 BoneDirection[3];
    float4 BoneColor[3];
    float4 BoneAmbient;
};

static const float GS_COLOR_SCALE = 255.0 / 128.0;

VSOutput VSMain(VSInput Input)
{
    VSOutput Output;
    Output.Position = mul(Input.Position, ObjectToClip);
    Output.UV = Input.UV + UVOffset.xy;
    Output.Color = saturate(Input.Color * ColorScale);
    if (Material[1].w > 0.0) {
        float fDistance = length(Material[1].xyz - Input.Position.xyz);
        Output.Color.a *= saturate(fDistance * Material[0].x + Material[0].y) * saturate(fDistance * Material[0].z + Material[0].w) * Material[1].w;
    }
    float fFogDist = FogDepth.w > 0.5 ? length(Material[1].xyz - Input.Position.xyz) : Output.Position.w;
    Output.Fog = saturate(fFogDist * FogDepth.x + FogDepth.y);
    Output.Clip = dot(Output.Position, ClipPlane);
    return Output;
}

bool AlphaPasses(float Alpha)
{
    float Reference = AlphaTest.y;
    if (AlphaTest.x == 2.0)
        return Alpha < Reference;
    if (AlphaTest.x == 3.0)
        return Alpha <= Reference;
    if (AlphaTest.x == 4.0)
        return abs(Alpha - Reference) < 0.5 / 255.0;
    if (AlphaTest.x == 5.0)
        return Alpha >= Reference;
    if (AlphaTest.x == 6.0)
        return Alpha > Reference;
    if (AlphaTest.x == 7.0)
        return abs(Alpha - Reference) >= 0.5 / 255.0;
    return true;
}

float4 PSMain(VSOutput Input) : SV_Target0
{
    float4 Texel = Diffuse.Sample(DiffuseSampler, Input.UV);
    float4 Untextured = float4(Input.Color.rgb, Input.Color.a * GS_COLOR_SCALE);
    float4 Textured = float4(Texel.rgb * Input.Color.rgb * GS_COLOR_SCALE, Texel.a * Input.Color.a * GS_COLOR_SCALE * GS_COLOR_SCALE);
    float4 Color = saturate(lerp(Untextured, Textured, Modulate.x));
    if (!AlphaPasses(Color.a))
        discard;
    Color.rgb = lerp(Color.rgb, FogColor.rgb, Input.Fog * FogColor.a);
    return Color;
}

static const float BONE_NORMAL_SCALE = 63.0;
static const float BONE_COLOR_MAX = 255.0;

// normalize() that returns 0 for a zero vector instead of NaN (opposite vertex
// normals interpolated across a silhouette triangle can cross zero).
float3 SafeNormalize(float3 v)
{
    return v * rsqrt(max(dot(v, v), 1e-12));
}

// The launcher's per-pixel character lighting. The vertex colour carries the
// skinned normal (RGB, biased into 0..1) and the lighting alpha; the light is
// the per-vertex formula of the bone draw, evaluated for every pixel.
float4 PSBonePixel(VSOutput Input) : SV_Target0
{
    float3 Normal = SafeNormalize(Input.Color.rgb * 2.0 - 1.0) * BONE_NORMAL_SCALE;
    float3 Light = BoneAmbient.rgb;
    for (uint k = 0; k != 3; k++)
        Light += BoneColor[k].rgb * max(0.0, dot(BoneDirection[k].xyz, Normal));
    float3 Lit = min(Light, BONE_COLOR_MAX) / BONE_COLOR_MAX;
    float4 Texel = Diffuse.Sample(DiffuseSampler, Input.UV);
    float4 Untextured = float4(Lit, Input.Color.a * GS_COLOR_SCALE);
    float4 Textured = float4(Texel.rgb * Lit * GS_COLOR_SCALE, Texel.a * Input.Color.a * GS_COLOR_SCALE * GS_COLOR_SCALE);
    float4 Color = saturate(lerp(Untextured, Textured, Modulate.x));
    if (!AlphaPasses(Color.a))
        discard;
    Color.rgb = lerp(Color.rgb, FogColor.rgb, Input.Fog * FogColor.a);
    return Color;
}
