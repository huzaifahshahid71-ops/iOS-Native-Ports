struct VSInput
{
    [[vk::location(0)]] float2 Position : TEXCOORD0;
    [[vk::location(1)]] float2 UV : TEXCOORD1;
    [[vk::location(2)]] float4 Color : TEXCOORD2;
};

struct VSOutput
{
    precise float4 Position : SV_Position;
    float2 UV : TEXCOORD0;
    float4 Color : TEXCOORD1;
};

[[vk::combinedImageSampler]] [[vk::binding(0, 2)]]
Texture2D<float4> Source : register(t0, space2);
[[vk::combinedImageSampler]] [[vk::binding(0, 2)]]
SamplerState SourceSampler : register(s0, space2);
[[vk::combinedImageSampler]] [[vk::binding(1, 2)]]
Texture2D<float4> Second : register(t1, space2);
[[vk::combinedImageSampler]] [[vk::binding(1, 2)]]
SamplerState SecondSampler : register(s1, space2);
[[vk::combinedImageSampler]] [[vk::binding(2, 2)]]
Texture2D<float4> Third : register(t2, space2);
[[vk::combinedImageSampler]] [[vk::binding(2, 2)]]
SamplerState ThirdSampler : register(s2, space2);
[[vk::combinedImageSampler]] [[vk::binding(3, 2)]]
Texture2D<float4> Lut : register(t3, space2);
[[vk::combinedImageSampler]] [[vk::binding(3, 2)]]
SamplerState LutSampler : register(s3, space2);

[[vk::binding(0, 3)]]
cbuffer PostUniforms : register(b0, space3)
{
    float4 Pass;
    float4 Step;
    float4 Tint;
};

static const float GS_COLOR_SCALE = 255.0 / 128.0;
static const float MODE_COPY = 0.0;
static const float MODE_BLUR = 1.0;
static const float MODE_CURVES = 2.0;
static const float MODE_DEPTH_KEY = 3.0;
static const float MODE_LUMA_KEY = 4.0;
static const float MODE_FINISH = 5.0;
static const float MODE_BLUR_PC = 7.0;
static const float Z24_MAX = 16777215.0;
static const float Z24_PALETTE_RANGE = 65535.0;

VSOutput VSMain(VSInput Input)
{
    VSOutput Output;
    Output.Position = float4(Input.Position.x * 2.0 - 1.0, 1.0 - Input.Position.y * 2.0, 0.0, 1.0);
    Output.UV = Input.UV;
    Output.Color = Input.Color;
    return Output;
}

uint ToByte(float Value)
{
    return (uint)(saturate(Value) * 255.0 + 0.5);
}

float4 LutEntry(uint Index, float Row)
{
    return Lut.Load(int3(Index, (int)Row, 0));
}

float4 Blur(float2 UV)
{
    float Scale = -0.5 / (Pass.w * Pass.w);
    int Taps = (int)Pass.z;
    float4 Sum = Source.SampleLevel(SourceSampler, UV, 0);
    float Total = 1.0;
    for (int i = 1; i <= Taps; i += 2) {
        float WeightA = exp(float(i * i) * Scale);
        float WeightB = exp(float((i + 1) * (i + 1)) * Scale);
        float Weight = WeightA + WeightB;
        float Offset = (float(i) * WeightA + float(i + 1) * WeightB) / Weight;
        float2 Delta = Step.xy * Offset;
        Sum += (Source.SampleLevel(SourceSampler, UV + Delta, 0) + Source.SampleLevel(SourceSampler, UV - Delta, 0)) * Weight;
        Total += 2.0 * Weight;
    }
    return Sum / Total;
}

// The PC's blur pass (ZPostFilterWintelD3D, PC 0x4a6c40): four taps at
// (+-Step.x, +-Step.y), each weighed by Step.z, into an 8-bit target.
float4 BlurPc(float2 UV)
{
    float4 Sum = Source.SampleLevel(SourceSampler, UV + float2(-Step.x, -Step.y), 0) + Source.SampleLevel(SourceSampler, UV + float2(Step.x, -Step.y), 0) +
        Source.SampleLevel(SourceSampler, UV + float2(-Step.x, Step.y), 0) + Source.SampleLevel(SourceSampler, UV + float2(Step.x, Step.y), 0);
    return saturate(Sum * Step.z);
}

float4 Curves(float4 Color)
{
    float3 Sum = LutEntry(ToByte(Color.r), Pass.y).rgb + LutEntry(ToByte(Color.g), Pass.y + 1.0).rgb + LutEntry(ToByte(Color.b), Pass.y + 2.0).rgb;
    return float4(saturate(Sum), Color.a);
}

float DepthKey(float Depth)
{
    float Z = floor(Depth * Z24_MAX + 0.5);
    float Index = Z <= Z24_PALETTE_RANGE ? floor(Z / 256.0) : 255.0;
    return LutEntry((uint)Index, Pass.y).a * GS_COLOR_SCALE;
}

// Pass.z 1: the PC's key (ZPostFilterWintelD3D, PC 0x4a94c0): the luminance
// is the pixel shader's dp3 of the colour with itself, saturated.
float4 LumaKey(float4 Color)
{
    uint Luma = ((ToByte(Color.r) * 38) >> 7) + ((ToByte(Color.g) * 75) >> 7) + ((ToByte(Color.b) * 15) >> 7);
    if (Pass.z > 0.5)
        Luma = ToByte(dot(Color.rgb, Color.rgb));
    return LutEntry(min(Luma, 255u), Pass.y).rrrr;
}

float4 PSMain(VSOutput Input) : SV_Target0
{
    int3 Pixel = int3(Input.Position.xy, 0);
    float4 Color = Input.Color * Tint;
    if (Pass.x == MODE_BLUR)
        return saturate(Blur(Input.UV) * Color * GS_COLOR_SCALE);
    if (Pass.x == MODE_BLUR_PC)
        return BlurPc(Input.UV);
    if (Pass.x == MODE_CURVES)
        return Curves(Source.Load(Pixel));
    if (Pass.x == MODE_DEPTH_KEY)
        return float4(0.0, 0.0, 0.0, saturate(DepthKey(Source.Load(Pixel).r)));
    if (Pass.x == MODE_LUMA_KEY)
        return LumaKey(Source.Load(Pixel));
    if (Pass.x == MODE_FINISH) {
        float4 Frame = Source.Load(Pixel);
        float3 Curved = Second.SampleLevel(SecondSampler, Input.UV, 0).rgb;
        // The GS takes the key's 0x80 as 1.0; the PC writes half the key into
        // the frame's alpha (mov_d2) and blends by it.
        float Key = Third.SampleLevel(ThirdSampler, Input.UV, 0).r * (Pass.z > 0.5 ? 0.5 : GS_COLOR_SCALE);
        return float4(saturate(Frame.rgb + (Curved - Frame.rgb) * Key), Frame.a);
    }
    float4 Texel = Source.SampleLevel(SourceSampler, Input.UV, 0);
    if (Pass.x == MODE_COPY)
        return saturate(Texel * Color * GS_COLOR_SCALE);
    return saturate(float4(Texel.rgb * Color.rgb * GS_COLOR_SCALE, Texel.a * Color.a * GS_COLOR_SCALE * GS_COLOR_SCALE));
}
