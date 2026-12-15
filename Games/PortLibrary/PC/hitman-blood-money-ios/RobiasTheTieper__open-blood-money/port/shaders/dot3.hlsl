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
    float3 Vector : TEXCOORD1;
};

[[vk::binding(0, 1)]]
cbuffer VertexUniforms : register(b0, space1)
{
    row_major float4x4 ObjectToClip;
    float4 FogDepth;
    float4 ColorScale;
    float4 UVOffset;
};

[[vk::combinedImageSampler]] [[vk::binding(0, 2)]]
Texture2D<float4> NormalMap : register(t0, space2);
[[vk::combinedImageSampler]] [[vk::binding(0, 2)]]
SamplerState NormalMapSampler : register(s0, space2);

[[vk::binding(0, 3)]]
cbuffer FragmentUniforms : register(b0, space3)
{
    float4 Mode;
    float4 Unused0;
    float4 Unused1;
};

static const float NORMAL_SCALE = 255.0 / 127.0;
static const float NORMAL_BIAS = 128.0 / 127.0;
static const float SPECULAR_POWER = 16.0;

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

VSOutput VSDot3(VSInput Input)
{
    VSOutput Output;
    Output.Position = mul(float4(Input.Position.xyz, 1.0), ObjectToClip);
    Output.UV = Input.UV + UVOffset.xy;
    Output.Vector = Input.Color.xyz * 2.0 - 1.0;
    return Output;
}

float4 PSDot3(VSOutput Input) : SV_Target0
{
    float3 Normal = float3(0.0, 0.0, 1.0);
    if (Mode.y == 0.0)
        Normal = NormalMap.Sample(NormalMapSampler, Input.UV).xyz * NORMAL_SCALE - NORMAL_BIAS;
    float Length = length(Normal) * length(Input.Vector);
    float Dot = Length > 0.0 ? saturate(dot(Normal, Input.Vector) / Length) : 0.0;
    if (Mode.x != 0.0)
        Dot = SafePow(Dot, SPECULAR_POWER);
    return float4(0.0, 0.0, 0.0, Dot);
}
