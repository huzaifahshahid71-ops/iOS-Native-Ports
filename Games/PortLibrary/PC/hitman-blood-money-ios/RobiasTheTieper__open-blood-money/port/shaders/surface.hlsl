#include "general.hlsl"

[[vk::binding(1, 1)]]
cbuffer SurfaceTransform : register(b1, space1)
{
    row_major float4x4 ObjectToWorld;
};

struct SurfaceLight
{
    float4 PositionRadius;
    float4 DirectionCone;
    float4 Radiance;
};

[[vk::binding(1, 3)]]
cbuffer SurfaceLights : register(b1, space3)
{
    int4 LightCount;
    SurfaceLight Lamps[16];
};

struct SurfaceVaryings
{
    precise float4 Position : SV_Position;
    float2 UV : TEXCOORD0;
    float4 Color : TEXCOORD1;
    float Fog : TEXCOORD2;
    float3 World : TEXCOORD3;
    float Clip : SV_ClipDistance0;
};

SurfaceVaryings VSSurface(VSInput Input)
{
    VSOutput Base = VSMain(Input);
    SurfaceVaryings Output;
    Output.Position = Base.Position;
    Output.UV = Base.UV;
    Output.Color = Base.Color;
    Output.Fog = Base.Fog;
    Output.Clip = Base.Clip;
    Output.World = mul(Input.Position, ObjectToWorld).xyz;
    return Output;
}

float4 PSSurface(SurfaceVaryings Input) : SV_Target0
{
    float4 Texel = Diffuse.Sample(DiffuseSampler, Input.UV);
    float4 Untextured = float4(Input.Color.rgb, Input.Color.a * GS_COLOR_SCALE);
    float4 Textured = Texel * Input.Color * GS_COLOR_SCALE;
    Textured.a *= GS_COLOR_SCALE;
    float4 Color = lerp(Untextured, Textured, Modulate.x);
    if (!AlphaPasses(saturate(Color.a)))
        discard;
    float3 Normal = SafeNormalize(cross(ddx(Input.World), ddy(Input.World)));
    float3 Irradiance = 0;
    for (int i = 0; i < LightCount.x; i++) {
        SurfaceLight Lamp = Lamps[i];
        float3 Delta = Lamp.PositionRadius.xyz - Input.World;
        float DistSq = dot(Delta, Delta);
        float Range = saturate(1 - DistSq * Lamp.PositionRadius.w);
        float3 Direction = Delta * rsqrt(max(DistSq, 0.0001));
        float Cone = Lamp.DirectionCone.w;
        float Spot = Cone < -1 ? 1 : smoothstep(Cone, lerp(Cone, 1, 0.25), dot(-Direction, Lamp.DirectionCone.xyz));
        Irradiance += Lamp.Radiance.rgb * (Range * Range * abs(dot(Normal, Direction)) * Spot);
    }
    Color.rgb += Irradiance * lerp(1, Texel.rgb, Modulate.x);
    Color = saturate(Color);
    Color.rgb = lerp(Color.rgb, FogColor.rgb, Input.Fog * FogColor.a);
    return Color;
}
