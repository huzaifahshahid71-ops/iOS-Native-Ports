// The PC version's projected static shadows on characters (pc_lighting,
// docs/guide/enhancements.md "PC lighting"). The PC draws each character
// again once per projection its draw entry holds (PC 0x4b4110, the
// TextureProjection and TextureProjectionMPS techniques of Standard20.fx)
// into its shadow buffer, whose blend is MAX (PC 0x4b08f0), and multiplies the
// picture by one minus the buffer (PC 0x4b0984). The port draws the meshes
// the bone drawing recorded into the character shadows' mask, which works the
// same way (shadowmap.hlsl PSApply).
//
// Standard20.fx, per projection:
//   vTex0 = mul(mul(m44World, position), m44TextureProjectionMatrix)
//   fDot  = saturate(2 * dot(normalize(v4TextureProjectionLightPos - position), normal))
//           (saturate(dot(...)) for rigid meshes)
//   colour = (1 - v4TextureProjectionColor) * (0.3 + 0.45 * fDot) * tex2Dproj(map, vTex0)
// with fog towards black. v4TextureProjectionColor is the record's colour
// faded towards white (PC 0x4929c0): colour * fade + (1 - fade). The same
// program draws the additive kind (TextureProjectionAdditive, M12's windows)
// into the picture, whose pipeline blends it as DESTCOLOR, ONE.

struct MeshInput
{
    [[vk::location(0)]] float4 Position : TEXCOORD0;
    [[vk::location(1)]] float2 UV : TEXCOORD1;
    // The mesh's object-space normal: the bone drawing's per-pixel lighting
    // encoding (n * 0.5 + 0.5), or a PC material vertex's float normal.
    [[vk::location(2)]] float4 Color : TEXCOORD2;
};

struct MeshOutput
{
    float4 Position : SV_Position;
    float3 Root : TEXCOORD0;
    float3 Normal : TEXCOORD1;
    float Fog : TEXCOORD2;
};

[[vk::binding(0, 1)]]
cbuffer MeshUniforms : register(b0, space1)
{
    // The transform the mesh was drawn with (its depth bias included), so the
    // depth matches the scene's.
    row_major float4x4 ObjectToClip;
    // Object space to root (world) space.
    row_major float4x4 ObjectToRoot;
    // x, y: the view's fog scale and offset (general.hlsl); z: 1 when the
    // normal is a float vector (a PC material's vertices), 0 when it is the
    // per-pixel lighting's colour encoding.
    float4 FogDepth;
};

[[vk::combinedImageSampler]] [[vk::binding(0, 2)]]
Texture2D<float4> SceneDepth : register(t0, space2);
[[vk::combinedImageSampler]] [[vk::binding(0, 2)]]
SamplerState SceneDepthSampler : register(s0, space2);
[[vk::combinedImageSampler]] [[vk::binding(1, 2)]]
Texture2D<float4> ShadowTexture : register(t1, space2);
[[vk::combinedImageSampler]] [[vk::binding(1, 2)]]
SamplerState ShadowSampler : register(s1, space2);

[[vk::binding(0, 3)]]
cbuffer ProjectionUniforms : register(b0, space3)
{
    // The record's matrix: root space to the texture (row vectors, then
    // divided by w).
    row_major float4x4 RootToTexture;
    // rgb: 1 - v4TextureProjectionColor; w: the N.L scale (2 skinned, 1 rigid).
    float4 Amount;
    // xyz: the light's root position; w: the depth tolerance.
    float4 Light;
};

MeshOutput VSProject(MeshInput Input)
{
    MeshOutput Output;
    Output.Position = mul(Input.Position, ObjectToClip);
    Output.Root = mul(Input.Position, ObjectToRoot).xyz;
    float3 Normal = FogDepth.z > 0.5 ? Input.Color.xyz : Input.Color.xyz * 2.0 - 1.0;
    Output.Normal = mul(float4(Normal, 0.0), ObjectToRoot).xyz;
    Output.Fog = saturate(Output.Position.w * FogDepth.x + FogDepth.y);
    return Output;
}

// SceneDepth is reversed: nearer is larger. Only the surfaces the main pass
// left in the depth buffer receive the shadow, as the PC's LessEqual pass.
float4 PSProject(MeshOutput Input) : SV_Target0
{
    float Scene = SceneDepth.Load(int3(int2(Input.Position.xy), 0)).r;
    if (Input.Position.z < Scene * (1.0 - Light.w))
        discard;
    float4 Projected = mul(float4(Input.Root, 1.0), RootToTexture);
    if (Projected.w <= 0.0)
        discard;
    float3 Texel = ShadowTexture.Sample(ShadowSampler, Projected.xy / Projected.w).rgb;
    float3 Normal = Input.Normal * rsqrt(max(dot(Input.Normal, Input.Normal), 1e-12));
    float3 LightDelta = Light.xyz - Input.Root;
    float3 ToLight = LightDelta * rsqrt(max(dot(LightDelta, LightDelta), 1e-12));
    float Lit = 0.3 + 0.45 * saturate(Amount.w * dot(ToLight, Normal));
    float3 Shadow = Amount.rgb * Lit * Texel * (1.0 - Input.Fog);
    return float4(Shadow, max(Shadow.r, max(Shadow.g, Shadow.b)));
}
