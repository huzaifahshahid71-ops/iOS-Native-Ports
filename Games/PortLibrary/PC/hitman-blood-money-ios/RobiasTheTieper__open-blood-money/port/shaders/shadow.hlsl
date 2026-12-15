struct VSInput
{
    [[vk::location(0)]] float4 Position : TEXCOORD0;
    [[vk::location(1)]] float2 UV : TEXCOORD1;
    [[vk::location(2)]] float4 Color : TEXCOORD2;
};

struct VSOutput
{
    precise float4 Position : SV_Position;
    float3 Projection : TEXCOORD0;
    float4 Color : TEXCOORD1;
};

[[vk::binding(0, 1)]]
cbuffer VertexUniforms : register(b0, space1)
{
    row_major float4x4 RootToClip;
    float4 Fade;
    float4 ColorScale;
    float4 Unused;
};

[[vk::combinedImageSampler]] [[vk::binding(0, 2)]]
Texture2D<float4> Source : register(t0, space2);
[[vk::combinedImageSampler]] [[vk::binding(0, 2)]]
SamplerState SourceSampler : register(s0, space2);

[[vk::binding(0, 3)]]
cbuffer FragmentUniforms : register(b0, space3)
{
    float4 Cull;
    float4 Channel;
    float4 Textured;
};

static const float GS_ALPHA_SCALE = 255.0 / 256.0;

VSOutput VSShadow(VSInput Input)
{
    VSOutput Output;
    Output.Position = mul(float4(Input.Position.xyz, 1.0), RootToClip);
    Output.Projection = float3(Input.UV, Input.Position.w);
    float Intensity = Input.Color.x * saturate(Output.Position.w * Fade.x + Fade.y);
    Output.Color = float4(ColorScale.rgb * Intensity, 0.0);
    return Output;
}

float4 PSShadow(VSOutput Input, bool bFront : SV_IsFrontFace) : SV_Target0
{
    if (Cull.x != 0.0 && bFront == (Cull.x < 0.0))
        discard;
    float4 Color = Input.Color;
    if (Textured.x != 0.0)
        Color.rgb *= Source.Sample(SourceSampler, Input.Projection.xy / Input.Projection.z).rgb;
    return Color;
}

VSOutput VSShadowMerge(VSInput Input)
{
    VSOutput Output;
    Output.Position = mul(float4(Input.Position.xyz, 1.0), RootToClip);
    Output.Projection = float3(Input.UV, 1.0);
    Output.Color = Input.Color;
    return Output;
}

float4 PSShadowMerge(VSOutput Input) : SV_Target0
{
    float Amount = dot(Source.Sample(SourceSampler, Input.Projection.xy), Channel);
    return float4(Input.Color.rgb, Amount * GS_ALPHA_SCALE);
}
