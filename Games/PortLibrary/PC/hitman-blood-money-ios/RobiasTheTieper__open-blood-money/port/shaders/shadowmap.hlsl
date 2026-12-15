// Character shadows (docs/guide/enhancements.md): the PS2 version's projected
// character shadows ("drop shadows" on the PC) and the PC version's self
// shadows. Each caster is drawn from its light into a tile of a depth atlas
// (nearest and farthest depth per texel, relative to the caster's centre);
// a full-screen pass per shadow projects the scene's depth into the light and
// writes the shadow into a mask; one pass multiplies the picture by the mask.

struct CasterInput
{
    [[vk::location(0)]] float4 Position : TEXCOORD0;
    [[vk::location(1)]] float2 UV : TEXCOORD1;
    [[vk::location(2)]] float4 Color : TEXCOORD2;
};

struct CasterOutput
{
    float4 Position : SV_Position;
    float Depth : TEXCOORD0;
};

struct FullOutput
{
    float4 Position : SV_Position;
    float2 UV : TEXCOORD0;
};

[[vk::binding(0, 1)]]
cbuffer CasterUniforms : register(b0, space1)
{
    // Object to the light's clip space; w is the distance along the light.
    row_major float4x4 ObjectToLight;
    // x: the caster centre's distance along the light.
    float4 CasterDepth;
};

[[vk::combinedImageSampler]] [[vk::binding(0, 2)]]
Texture2D<float4> SceneDepth : register(t0, space2);
[[vk::combinedImageSampler]] [[vk::binding(0, 2)]]
SamplerState SceneDepthSampler : register(s0, space2);
[[vk::combinedImageSampler]] [[vk::binding(1, 2)]]
Texture2D<float4> Atlas : register(t1, space2);
[[vk::combinedImageSampler]] [[vk::binding(1, 2)]]
SamplerState AtlasSampler : register(s1, space2);
// The PC data's static shadows the frame was multiplied by already
// (ZOldViewSDL::DrawPcStaticShadows), when Color.w is 1.
[[vk::combinedImageSampler]] [[vk::binding(2, 2)]]
Texture2D<float4> StaticShadows : register(t2, space2);
[[vk::combinedImageSampler]] [[vk::binding(2, 2)]]
SamplerState StaticShadowsSampler : register(s2, space2);

[[vk::binding(0, 3)]]
cbuffer MaskUniforms : register(b0, space3)
{
    // The view's clip space (x, y, depth, 1) to root space.
    row_major float4x4 ClipToRoot;
    // Root space to the light's clip space, as ObjectToLight.
    row_major float4x4 RootToLight;
    // Width, height, 1 / width, 1 / height of the target in pixels.
    float4 Target;
    // The caster's tile in the atlas: u, v, width, height.
    float4 Tile;
    // The light's position, and 1 for a directional (environment) light.
    float4 Light;
    // The light's axis towards the caster, and the caster centre's distance.
    float4 LightAxis;
    // Strength, depth bias, filter radius in texels, self-shadow strength.
    float4 Shadow;
    // Light near and far range (0 for no falloff), shadow length, caster radius.
    float4 Fade;
    // The camera position.
    float4 Camera;
    // 1 / atlas width, 1 / atlas height.
    float4 AtlasSize;
    // The share of each channel the shadow takes: 1 for the PS2's grey
    // shadows; with pc_lighting, one minus the light's static shadow colour
    // (the PC's g_vDropShadowColor, ShadowDrop_VS20 in Standard20.fx).
    // w: 1 when StaticShadows holds the static shadows of this view.
    float4 Color;
};

static const float EMPTY_DEPTH = 30000.0;
static const float FAR_DEPTH = 0.000001;

CasterOutput VSCaster(CasterInput Input)
{
    CasterOutput Output;
    Output.Position = mul(Input.Position, ObjectToLight);
    Output.Depth = Output.Position.w - CasterDepth.x;
    return Output;
}

// Colour blends with MIN, alpha with MAX: rgb keeps the nearest depth, alpha
// the farthest.
float4 PSCaster(CasterOutput Input) : SV_Target0
{
    return Input.Depth.xxxx;
}

FullOutput VSFull(uint Id : SV_VertexID)
{
    FullOutput Output;
    float2 UV = float2((Id << 1) & 2, Id & 2);
    Output.Position = float4(UV.x * 2.0 - 1.0, 1.0 - UV.y * 2.0, 0.0, 1.0);
    Output.UV = UV;
    return Output;
}

// The shadow at one atlas texel: 1 behind the whole caster (its drop shadow),
// the self-shadow strength inside its depth range, 0 in front or off it.
float ShadowTap(float2 UV, float Depth)
{
    float4 Stored = Atlas.SampleLevel(AtlasSampler, UV, 0.0);
    if (Stored.r > EMPTY_DEPTH)
        return 0.0;
    float Bias = Shadow.y;
    if (Depth > Stored.a + Bias)
        return Fade.z > 0.0 ? saturate(1.0 - (Depth - Stored.a) / Fade.z) : 1.0;
    if (Shadow.w > 0.0 && Depth > Stored.r + Bias * 3.0)
        return Shadow.w;
    return 0.0;
}

// The root position of the scene at a pixel's centre (reversed depth: the
// clear value 0 is the far plane).
float3 RootAt(int2 Pixel, float D)
{
    float2 Centre = float2(Pixel) + 0.5;
    float2 Ndc = float2(Centre.x * Target.z * 2.0 - 1.0, 1.0 - Centre.y * Target.w * 2.0);
    float4 Root = mul(float4(Ndc, D, 1.0), ClipToRoot);
    return Root.xyz / Root.w;
}

// The step to the neighbour at Offset, or a very long one when it is the far
// plane or off the target, so that the other side is taken.
float3 NeighbourStep(int2 Pixel, int2 Offset, float3 Position)
{
    int2 Other = clamp(Pixel + Offset, int2(0, 0), int2(Target.xy) - 1);
    float D = SceneDepth.Load(int3(Other, 0)).r;
    if (D <= FAR_DEPTH || all(Other == Pixel))
        return float3(1e6, 1e6, 1e6);
    return (RootAt(Other, D) - Position) * float(Offset.x + Offset.y);
}

// The surface normal from the depth. The neighbour on each axis nearer to
// the pixel gives the slope, so a pixel beside a depth jump (a character's
// outline, a kerb, a stair edge) keeps its own surface's normal; ddx and ddy
// take the other pixel of the 2 x 2 quad, which may lie on the far side of
// the jump, and the garbage normal faded the shadow off every other pixel
// there (a dashed bright line along the edges inside a character shadow).
float3 SurfaceNormal(int2 Pixel, float3 Position)
{
    float3 Right = NeighbourStep(Pixel, int2(1, 0), Position);
    float3 Left = NeighbourStep(Pixel, int2(-1, 0), Position);
    float3 Down = NeighbourStep(Pixel, int2(0, 1), Position);
    float3 Up = NeighbourStep(Pixel, int2(0, -1), Position);
    float3 X = dot(Right, Right) < dot(Left, Left) ? Right : Left;
    float3 Y = dot(Down, Down) < dot(Up, Up) ? Down : Up;
    float3 Cross = cross(X, Y);
    return Cross * rsqrt(max(dot(Cross, Cross), 1e-12));
}

float4 PSMask(FullOutput Input) : SV_Target0
{
    int2 Pixel = int2(Input.Position.xy);
    float D = SceneDepth.Load(int3(Pixel, 0)).r;
    if (D <= FAR_DEPTH)
        return float4(0.0, 0.0, 0.0, 0.0);
    float3 Position = RootAt(Pixel, D);
    float4 Projected = mul(float4(Position, 1.0), RootToLight);
    if (Projected.w <= 1.0)
        return float4(0.0, 0.0, 0.0, 0.0);
    float2 Clip = Projected.xy / Projected.w;
    if (abs(Clip.x) >= 1.0 || abs(Clip.y) >= 1.0)
        return float4(0.0, 0.0, 0.0, 0.0);
    float2 UV = Tile.xy + float2(Clip.x * 0.5 + 0.5, 0.5 - Clip.y * 0.5) * Tile.zw;
    float Depth = Projected.w - LightAxis.w;
    // Hard: four taps half a texel apart. Soft: twelve on two rings.
    float Sum = 0.0;
    float Taps = 0.0;
    float2 Texel = AtlasSize.xy;
    if (Shadow.z <= 0.5) {
        Sum += ShadowTap(UV + float2(-0.5, -0.5) * Texel, Depth);
        Sum += ShadowTap(UV + float2(0.5, -0.5) * Texel, Depth);
        Sum += ShadowTap(UV + float2(-0.5, 0.5) * Texel, Depth);
        Sum += ShadowTap(UV + float2(0.5, 0.5) * Texel, Depth);
        Taps = 4.0;
    } else {
        for (int i = 0; i < 12; i++) {
            float Angle = float(i) * 0.5235988 + (i >= 6 ? 0.2617994 : 0.0);
            float Radius = Shadow.z * (i >= 6 ? 1.0 : 0.5);
            Sum += ShadowTap(UV + float2(cos(Angle), sin(Angle)) * Radius * Texel, Depth);
        }
        Taps = 12.0;
    }
    float Amount = Sum / Taps;
    if (Amount <= 0.0)
        return float4(0.0, 0.0, 0.0, 0.0);
    // Surfaces facing away from the light are dark already (the PC version's
    // clamp(8 N.L) fade); the normal comes from the depth.
    float3 Normal = SurfaceNormal(Pixel, Position);
    if (dot(Normal, Camera.xyz - Position) < 0.0)
        Normal = -Normal;
    float3 LightDelta = Light.xyz - Position;
    float3 ToLight = Light.w > 0.5 ? -LightAxis.xyz : LightDelta * rsqrt(max(dot(LightDelta, LightDelta), 1e-12));
    float Facing = saturate(8.0 * dot(Normal, ToLight));
    // A point or spot light's own range fades its shadows, as its light.
    float Range = 1.0;
    if (Fade.y > Fade.x) {
        float Distance = length(Light.xyz - Position);
        Range = saturate((Fade.y - Distance) / (Fade.y - Fade.x));
    }
    float Mask = Shadow.x * Amount * Facing * Range;
    float3 Mask3 = Mask * Color.rgb;
    // The PC draws the static shadows and the drop shadows into one shadow
    // buffer with the blend MAX, so a drop shadow inside a darker static
    // shadow adds nothing. The port multiplied the frame by the static
    // shadows S already: the drop shadow takes what MAX would add on top.
    if (Color.w > 0.5) {
        float3 Static = StaticShadows.Load(int3(Pixel, 0)).rgb;
        Mask3 = saturate((max(Static, Mask3) - Static) / max(1.0 - Static, 1.0 / 255.0));
    }
    return float4(Mask3, Mask);
}

// Multiplies the picture (the pipeline blends destination times source).
// Slot 0 holds the mask here. The character shadows write the same value to
// every channel; the PC's projected static shadows (staticprojection.hlsl) a
// colour, as the PC's shadow buffer holds one.
float4 PSApply(FullOutput Input) : SV_Target0
{
    float3 Mask = SceneDepth.Load(int3(int2(Input.Position.xy), 0)).rgb;
    return float4(1.0 - Mask, 1.0);
}
