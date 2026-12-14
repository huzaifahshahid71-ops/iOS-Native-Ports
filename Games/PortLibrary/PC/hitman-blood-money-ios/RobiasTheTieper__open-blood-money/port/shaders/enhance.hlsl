// Optional picture enhancements (docs/guide/enhancements.md): screen-space
// ambient occlusion, FXAA-style anti-aliasing and the brightness setting. Every pass draws one
// full-screen triangle; each fragment entry reads Source (slot 0) and the
// scene's depth (slot 1).

struct VSOutput
{
    float4 Position : SV_Position;
    float2 UV : TEXCOORD0;
};

[[vk::combinedImageSampler]] [[vk::binding(0, 2)]]
Texture2D<float4> Source : register(t0, space2);
[[vk::combinedImageSampler]] [[vk::binding(0, 2)]]
SamplerState SourceSampler : register(s0, space2);
[[vk::combinedImageSampler]] [[vk::binding(1, 2)]]
Texture2D<float4> Depth : register(t1, space2);
[[vk::combinedImageSampler]] [[vk::binding(1, 2)]]
SamplerState DepthSampler : register(s1, space2);

[[vk::binding(0, 3)]]
cbuffer EnhanceUniforms : register(b0, space3)
{
    // Clip space (x, y, depth, 1) to camera space, and back.
    row_major float4x4 ClipToCamera;
    row_major float4x4 CameraToClip;
    // Width, height, 1 / width, 1 / height of the target in pixels.
    float4 Target;
    // Radius in camera units, strength, depth bias, unused.
    float4 Occlusion;
    // The camera's fog: scale and offset of clip w, as the scene shaders use.
    float4 Fog;
    // Blur direction in pixels and depth sharpness.
    float4 Blur;
    // Brightness: the exponent applied to each colour channel (1 / gamma).
    float4 Grade;
};

static const float GOLDEN_ANGLE = 2.39996323;
static const float FAR_DEPTH = 0.000001;
static const int BLUR_RADIUS = 4;

VSOutput VSFull(uint Id : SV_VertexID)
{
    VSOutput Output;
    float2 UV = float2((Id << 1) & 2, Id & 2);
    Output.Position = float4(UV.x * 2.0 - 1.0, 1.0 - UV.y * 2.0, 0.0, 1.0);
    Output.UV = UV;
    return Output;
}

float SceneDepth(int2 Pixel)
{
    return Depth.Load(int3(Pixel, 0)).r;
}

// Reversed depth: the clear value 0 is the far plane (sky, background).
float3 CameraPosition(float2 Pixel, float D)
{
    float2 Ndc = float2(Pixel.x * Target.z * 2.0 - 1.0, 1.0 - Pixel.y * Target.w * 2.0);
    float4 Camera = mul(float4(Ndc, D, 1.0), ClipToCamera);
    return Camera.xyz / Camera.w;
}

float3 CameraAt(int2 Pixel)
{
    return CameraPosition(float2(Pixel) + 0.5, SceneDepth(Pixel));
}

float2 PixelOf(float3 Camera)
{
    float4 Clip = mul(float4(Camera, 1.0), CameraToClip);
    float2 Ndc = Clip.xy / Clip.w;
    return float2((Ndc.x + 1.0) * 0.5 * Target.x, (1.0 - Ndc.y) * 0.5 * Target.y);
}

// The neighbour on each axis whose depth is closer gives the surface's slope,
// so edges do not smear the normal across a depth jump.
float3 CameraNormal(int2 Pixel, float3 P)
{
    float3 Right = CameraAt(Pixel + int2(1, 0)) - P;
    float3 Left = P - CameraAt(Pixel - int2(1, 0));
    float3 Down = CameraAt(Pixel + int2(0, 1)) - P;
    float3 Up = P - CameraAt(Pixel - int2(0, 1));
    float3 X = abs(Right.z) < abs(Left.z) ? Right : Left;
    float3 Y = abs(Down.z) < abs(Up.z) ? Down : Up;
    float3 Cross = cross(X, Y);
    float3 N = Cross * rsqrt(max(dot(Cross, Cross), 1e-12));
    return dot(N, P) > 0.0 ? -N : N;
}

float InterleavedNoise(float2 Pixel)
{
    return frac(52.9829189 * frac(dot(Pixel, float2(0.06711056, 0.00583715))));
}

// Ground-truth ambient occlusion (GTAO; Jimenez et al. 2016) at half the
// target's resolution: for a few directions on the screen, the highest
// horizon on each side of the pixel within the radius, and the visible arc
// between them weighted by the surface's normal, integrated in closed form.
// R is the occlusion, G the point's distance from the camera, which the blur
// and the upsample compare. Each pixel's directions are turned by a noise
// that the blur averages away.
static const uint GTAO_SLICES = 3;
static const uint GTAO_STEPS = 6;
// The radius on the screen at most: a share of the target's height, so the
// occlusion looks the same at any resolution, up to a cap that keeps the
// samples near each other at very high ones.
static const float GTAO_MAX_RADIUS_SHARE = 0.15;
static const float GTAO_MAX_RADIUS = 320.0;
static const float PI = 3.14159265;

int2 FullPixel(int2 HalfPixel)
{
    return min(HalfPixel * 2, int2(Target.xy) - 1);
}

// GTAO's thickness: the share of the radius towards the eye past which a
// sample is taken for something thin in front.
static const float GTAO_THICKNESS = 0.75;

float4 PSOcclusion(VSOutput Input) : SV_Target0
{
    int2 Pixel = FullPixel(int2(Input.Position.xy));
    float D = SceneDepth(Pixel);
    if (D <= FAR_DEPTH)
        return float4(1.0, 1e9, 0.0, 1.0);
    float3 P = CameraPosition(float2(Pixel) + 0.5, D);
    float Distance = length(P);
    float3 V = -P / Distance;
    float3 N = CameraNormal(Pixel, P);
    float Radius = Occlusion.x;
    float3 RawTangent = cross(P, N) + float3(1e-5, 0.0, 0.0);
    float3 Tangent = RawTangent * rsqrt(max(dot(RawTangent, RawTangent), 1e-12));
    float MaxRadius = min(Target.y * GTAO_MAX_RADIUS_SHARE, GTAO_MAX_RADIUS);
    float ScreenRadius = min(length(PixelOf(P + Tangent * Radius) - (float2(Pixel) + 0.5)), MaxRadius);
    if (ScreenRadius < 2.0)
        return float4(1.0, Distance, 0.0, 1.0);
    float Noise = InterleavedNoise(Input.Position.xy);
    float Step = frac(Noise * 7.31);
    float Visibility = 0.0;
    float Weight = 0.0;
    for (uint s = 0; s != GTAO_SLICES; s++) {
        float Phi = (float(s) + Noise) * PI / float(GTAO_SLICES);
        float2 Direction = float2(cos(Phi), sin(Phi));
        // The slice's direction in camera space, from a point beside P at its
        // depth, and the plane of V and that direction.
        float3 Beside = CameraPosition(float2(Pixel) + 0.5 + Direction, D) - P;
        float3 Along = Beside - V * dot(Beside, V);
        float3 Axis = cross(Along, V);
        float AxisLength = length(Axis);
        if (AxisLength < 1e-6)
            continue;
        Axis /= AxisLength;
        float3 Projected = N - Axis * dot(N, Axis);
        float ProjectedLength = length(Projected);
        if (ProjectedLength < 1e-4)
            continue;
        float CosN = clamp(dot(Projected / ProjectedLength, V), -1.0, 1.0);
        float n = (dot(Projected, Along) >= 0.0 ? 1.0 : -1.0) * acos(CosN);
        float Horizon[2] = { -1.0, -1.0 };
        for (uint side = 0; side != 2; side++) {
            float Sign = side == 0 ? 1.0 : -1.0;
            for (uint k = 0; k != GTAO_STEPS; k++) {
                float t = (float(k) + Step) / float(GTAO_STEPS);
                float2 Offset = Direction * Sign * (t * t * ScreenRadius + 1.0);
                int2 SamplePixel = clamp(int2(float2(Pixel) + 0.5 + Offset), int2(0, 0), int2(Target.xy) - 1);
                float3 Delta = CameraAt(SamplePixel) - P;
                float Length2 = dot(Delta, Delta);
                float CosH = dot(Delta, V) * rsqrt(max(Length2, 1e-6));
                float Falloff = saturate(1.0 - Length2 / (Radius * Radius));
                // Thin things in front (reeds, railings, a chair leg before a
                // wall) lie mostly towards the eye: past GTAO_THICKNESS of the
                // radius that way they count less, or they would cast dark
                // smears on what is behind them.
                Falloff *= saturate(2.0 - dot(Delta, V) / (Radius * GTAO_THICKNESS));
                Horizon[side] = max(Horizon[side], lerp(-1.0, CosH, Falloff));
            }
        }
        float h1 = acos(clamp(Horizon[0], -1.0, 1.0));
        float h0 = -acos(clamp(Horizon[1], -1.0, 1.0));
        h0 = n + max(h0 - n, -PI * 0.5);
        h1 = n + min(h1 - n, PI * 0.5);
        float SinN = sin(n);
        float Arc = 0.25 * ((-cos(2.0 * h0 - n) + CosN + 2.0 * h0 * SinN) + (-cos(2.0 * h1 - n) + CosN + 2.0 * h1 * SinN));
        Visibility += ProjectedLength * Arc;
        Weight += ProjectedLength;
    }
    float Ao = Weight > 0.0 ? saturate(Visibility / Weight) : 1.0;
    Ao = pow(Ao, Occlusion.y);
    // Fog hides the occlusion as it hides the surface.
    float4 Clip = mul(float4(P, 1.0), CameraToClip);
    float Fogged = saturate(Clip.w * Fog.x + Fog.y);
    Ao = lerp(Ao, 1.0, Fogged);
    return float4(Ao, Distance, 0.0, 1.0);
}

// One axis of a depth-aware blur of the half-size occlusion (R), weighted by
// how close each neighbour's distance (G) is to the pixel's.
float4 PSBlur(VSOutput Input) : SV_Target0
{
    int2 Pixel = int2(Input.Position.xy);
    int2 Size = (int2(Target.xy) + 1) / 2;
    float2 Center = Source.Load(int3(Pixel, 0)).rg;
    float Sum = 0.0;
    float Weights = 0.0;
    for (int i = -BLUR_RADIUS; i <= BLUR_RADIUS; i++) {
        int2 SamplePixel = clamp(Pixel + int2(Blur.xy * float(i)), int2(0, 0), Size - 1);
        float2 Q = Source.Load(int3(SamplePixel, 0)).rg;
        float Spatial = exp(-float(i * i) / 8.0);
        float Range = exp(-abs(Q.y - Center.y) * Blur.z / max(Center.y, 1.0));
        float Weight = Spatial * Range;
        Sum += Q.x * Weight;
        Weights += Weight;
    }
    return float4(Sum / max(Weights, 1e-4), Center.y, 0.0, 1.0);
}

// The occlusion brought up to the target's size from the four nearest
// half-size texels, weighted by position and by how close their distance is
// to this pixel's; multiplied into the picture by the pipeline's blend
// (destination times source colour).
float4 PSApply(VSOutput Input) : SV_Target0
{
    int2 Pixel = int2(Input.Position.xy);
    float D = SceneDepth(Pixel);
    if (D <= FAR_DEPTH)
        return float4(1.0, 1.0, 1.0, 1.0);
    float Distance = length(CameraAt(Pixel));
    int2 Size = (int2(Target.xy) + 1) / 2;
    float2 HalfPos = (float2(Pixel) + 0.5) * 0.5 - 0.5;
    int2 Base = int2(floor(HalfPos));
    float2 f = HalfPos - float2(Base);
    float Sum = 0.0;
    float Weights = 0.0;
    for (int y = 0; y <= 1; y++) {
        for (int x = 0; x <= 1; x++) {
            float2 Q = Source.Load(int3(clamp(Base + int2(x, y), int2(0, 0), Size - 1), 0)).rg;
            float Bilinear = (x == 0 ? 1.0 - f.x : f.x) * (y == 0 ? 1.0 - f.y : f.y);
            float Range = exp(-abs(Q.y - Distance) * Blur.z / max(Distance, 1.0));
            float Weight = Bilinear * Range + 1e-5;
            Sum += Q.x * Weight;
            Weights += Weight;
        }
    }
    float Ao = Sum / Weights;
    return float4(Ao, Ao, Ao, 1.0);
}

float Luma(float3 Color)
{
    return dot(Color, float3(0.299, 0.587, 0.114));
}

float LumaAt(float2 UV)
{
    return Luma(Source.SampleLevel(SourceSampler, UV, 0.0).rgb);
}

// Edge anti-aliasing after FXAA's quality path: find a high-contrast edge, its
// direction and how far it runs each way, and shift the sample across it in
// proportion to where this pixel sits on the edge.
float4 PSFxaa(VSOutput Input) : SV_Target0
{
    static const float EDGE_THRESHOLD = 0.125;
    static const float EDGE_THRESHOLD_MIN = 0.0312;
    static const float SUBPIXEL = 0.75;
    static const uint SEARCH_STEPS = 10;
    static const float STEP_SIZES[10] = { 1.0, 1.0, 1.0, 1.0, 1.0, 1.5, 2.0, 2.0, 4.0, 8.0 };
    float2 Texel = Target.zw;
    float2 UV = Input.Position.xy * Texel;
    float4 Center = Source.SampleLevel(SourceSampler, UV, 0.0);
    float L = Luma(Center.rgb);
    float N = LumaAt(UV + float2(0.0, -Texel.y));
    float S = LumaAt(UV + float2(0.0, Texel.y));
    float E = LumaAt(UV + float2(Texel.x, 0.0));
    float W = LumaAt(UV + float2(-Texel.x, 0.0));
    float Highest = max(max(max(N, S), max(E, W)), L);
    float Lowest = min(min(min(N, S), min(E, W)), L);
    float Contrast = Highest - Lowest;
    if (Contrast < max(EDGE_THRESHOLD_MIN, Highest * EDGE_THRESHOLD))
        return Center;
    float NE = LumaAt(UV + float2(Texel.x, -Texel.y));
    float NW = LumaAt(UV + float2(-Texel.x, -Texel.y));
    float SE = LumaAt(UV + float2(Texel.x, Texel.y));
    float SW = LumaAt(UV + float2(-Texel.x, Texel.y));
    // Sub-pixel blend from the 3 x 3 neighbourhood's average.
    float Average = (2.0 * (N + S + E + W) + NE + NW + SE + SW) / 12.0;
    float SubpixelBlend = saturate(abs(Average - L) / Contrast);
    SubpixelBlend = smoothstep(0.0, 1.0, SubpixelBlend);
    SubpixelBlend = SubpixelBlend * SubpixelBlend * SUBPIXEL;
    // Horizontal edge (contrast between rows) or vertical.
    float Horizontal = abs(N + S - 2.0 * L) * 2.0 + abs(NE + SE - 2.0 * E) + abs(NW + SW - 2.0 * W);
    float Vertical = abs(E + W - 2.0 * L) * 2.0 + abs(NE + NW - 2.0 * N) + abs(SE + SW - 2.0 * S);
    bool bHorizontal = Horizontal >= Vertical;
    float Positive = bHorizontal ? S : E;
    float Negative = bHorizontal ? N : W;
    float GradientPositive = abs(Positive - L);
    float GradientNegative = abs(Negative - L);
    float StepLength = bHorizontal ? Texel.y : Texel.x;
    float OppositeLuma = Positive;
    float Gradient = GradientPositive;
    if (GradientPositive < GradientNegative) {
        StepLength = -StepLength;
        OppositeLuma = Negative;
        Gradient = GradientNegative;
    }
    float2 EdgeUV = UV;
    if (bHorizontal)
        EdgeUV.y += StepLength * 0.5;
    else
        EdgeUV.x += StepLength * 0.5;
    float2 EdgeStep = bHorizontal ? float2(Texel.x, 0.0) : float2(0.0, Texel.y);
    float EdgeLuma = (L + OppositeLuma) * 0.5;
    float GradientThreshold = Gradient * 0.25;
    float2 PositiveUV = EdgeUV + EdgeStep;
    float2 NegativeUV = EdgeUV - EdgeStep;
    float PositiveDelta = LumaAt(PositiveUV) - EdgeLuma;
    float NegativeDelta = LumaAt(NegativeUV) - EdgeLuma;
    bool bPositiveDone = abs(PositiveDelta) >= GradientThreshold;
    bool bNegativeDone = abs(NegativeDelta) >= GradientThreshold;
    for (uint i = 1; i != SEARCH_STEPS && !(bPositiveDone && bNegativeDone); i++) {
        if (!bPositiveDone) {
            PositiveUV += EdgeStep * STEP_SIZES[i];
            PositiveDelta = LumaAt(PositiveUV) - EdgeLuma;
            bPositiveDone = abs(PositiveDelta) >= GradientThreshold;
        }
        if (!bNegativeDone) {
            NegativeUV -= EdgeStep * STEP_SIZES[i];
            NegativeDelta = LumaAt(NegativeUV) - EdgeLuma;
            bNegativeDone = abs(NegativeDelta) >= GradientThreshold;
        }
    }
    float PositiveDistance = bHorizontal ? PositiveUV.x - UV.x : PositiveUV.y - UV.y;
    float NegativeDistance = bHorizontal ? UV.x - NegativeUV.x : UV.y - NegativeUV.y;
    bool bNearerPositive = PositiveDistance <= NegativeDistance;
    float Nearest = min(PositiveDistance, NegativeDistance);
    float EdgeLength = PositiveDistance + NegativeDistance;
    // Only blend when the edge end nearest to us bends the way this pixel
    // differs from the edge.
    bool bCenterSmaller = L - EdgeLuma < 0.0;
    float EndDelta = bNearerPositive ? PositiveDelta : NegativeDelta;
    float EdgeBlend = (EndDelta < 0.0) != bCenterSmaller ? 0.5 - Nearest / EdgeLength : 0.0;
    float Offset = max(EdgeBlend, SubpixelBlend);
    float2 FinalUV = UV;
    if (bHorizontal)
        FinalUV.y += Offset * StepLength;
    else
        FinalUV.x += Offset * StepLength;
    return float4(Source.SampleLevel(SourceSampler, FinalUV, 0.0).rgb, Center.a);
}

// The launcher's brightness, as the PC version's GammaValue gamma ramp: the
// whole finished picture, HUD included.
float4 PSGamma(VSOutput Input) : SV_Target0
{
    float4 Color = Source.SampleLevel(SourceSampler, Input.UV, 0.0);
    // A black channel stays black: pow() is undefined at a zero base in
    // SPIR-V (pcmaterial.hlsl SafePow).
    float3 Base = saturate(Color.rgb);
    return float4(select(Base > 0.0, pow(Base, Grade.xxx), 0.0), Color.a);
}

// High-quality full-resolution optical circular-aperture bokeh DoF for the
// launcher's 3D Dual Silverballers showcase.
// Uniform packing in EnhanceUniforms:
//   Target    = (width, height, 1/width, 1/height)
//   Occlusion = (near, far, focusDist, focusHalfRange)
//   Blur      = (maxRadiusPx, farSpan, nearSpan, nearScale)
static const uint LAUNCHER_DOF_TAPS = 64;

float DofLinearZ(float d)
{
    float fNear = Occlusion.x;
    float fFar = Occlusion.y;
    return (fNear * fFar) / max(fFar - d * (fFar - fNear), 1e-5);
}

float DofSignedCoC(float d, out float zLinear, out bool bBg)
{
    bBg = (d >= 0.99995);
    if (bBg) {
        zLinear = Occlusion.y * 2.0;
        return Blur.x;
    }
    zLinear = DofLinearZ(d);
    float fDelta = zLinear - Occlusion.z;
    float fRange = Occlusion.w;
    if (fDelta > fRange)
        return saturate((fDelta - fRange) / max(Blur.y, 1e-4)) * Blur.x;
    if (fDelta < -fRange)
        return -saturate((-fDelta - fRange) / max(Blur.z, 1e-4)) * (Blur.x * Blur.w);
    return 0.0;
}

// The DoF tiles: LAUNCHER_DOF_TILE square blocks of the picture. For each,
// whether any geometry lies within the gather's reach of it and the most
// negative circle of confusion there (the nearest blur), so PSLauncherDof can
// skip the 64 taps where they could only return the pixel unchanged.
static const int LAUNCHER_DOF_TILE = 8;

[[vk::combinedImageSampler]] [[vk::binding(2, 2)]]
Texture2D<float4> Tiles : register(t2, space2);
[[vk::combinedImageSampler]] [[vk::binding(2, 2)]]
SamplerState TilesSampler : register(s2, space2);

// Pass 1, one fragment a tile: (geometry in it, its smallest signed CoC).
float4 PSLauncherDofTile(VSOutput Input) : SV_Target0
{
    int2 First = int2(Input.Position.xy) * LAUNCHER_DOF_TILE;
    int2 Last = int2(Target.xy) - 1;
    float fGeometry = 0.0;
    float fMinCoC = 1e9;
    for (int y = 0; y != LAUNCHER_DOF_TILE; y++) {
        for (int x = 0; x != LAUNCHER_DOF_TILE; x++) {
            float d = Depth.Load(int3(min(First + int2(x, y), Last), 0)).r;
            float z = 0.0;
            bool bBg = false;
            float coc = DofSignedCoC(d, z, bBg);
            if (!bBg) {
                fGeometry = 1.0;
                fMinCoC = min(fMinCoC, coc);
            }
        }
    }
    return float4(fGeometry, fMinCoC, 0.0, 0.0);
}

// Pass 2: each tile takes in the tiles within the gather's reach of any of
// its pixels: a tap lands at most Blur.x away, and its colour's bilinear
// footprint a pixel further.
float4 PSLauncherDofTileReach(VSOutput Input) : SV_Target0
{
    int2 Tile = int2(Input.Position.xy);
    int2 Last = (int2(Target.xy) + LAUNCHER_DOF_TILE - 1) / LAUNCHER_DOF_TILE - 1;
    int Reach = int(ceil((max(Blur.x, 1.0) + 2.0) / float(LAUNCHER_DOF_TILE)));
    float fGeometry = 0.0;
    float fMinCoC = 1e9;
    for (int y = -Reach; y <= Reach; y++) {
        for (int x = -Reach; x <= Reach; x++) {
            float2 T = Tiles.Load(int3(clamp(Tile + int2(x, y), int2(0, 0), Last), 0)).rg;
            fGeometry = max(fGeometry, T.x);
            fMinCoC = min(fMinCoC, T.y);
        }
    }
    return float4(fGeometry, fMinCoC, 0.0, 0.0);
}

float4 PSLauncherDof(VSOutput Input) : SV_Target0
{
    float2 UV = Input.UV;
    float2 Texel = Target.zw;
    float3 cCenter = Source.SampleLevel(SourceSampler, UV, 0.0).rgb;
    float dC = Depth.SampleLevel(DepthSampler, UV, 0.0).r;
    float zC = 0.0;
    bool bBgC = false;
    float cocC = DofSignedCoC(dC, zC, bBgC);
    float rC = abs(cocC);
    float fMaxR = max(Blur.x, 1.0);
    float fDepthEps = max(Occlusion.w * 0.15, 0.25);

    // Where the taps cannot change the pixel, skip them: background with no
    // geometry in reach averages only the background colour, and a sharp
    // pixel takes only nearer geometry blurred past 0.75 pixels.
    float2 Reach = Tiles.Load(int3(int2(Input.Position.xy) / LAUNCHER_DOF_TILE, 0)).rg;
    if (bBgC && Reach.x == 0.0)
        return float4(cCenter, 0.0);
    if (!bBgC && rC < 0.75 && Reach.y >= -0.75)
        return float4(cCenter, saturate(rC / fMaxR));

    // Angle jitter breaks concentric rings; PSLauncherDofFinish polishes any micro-noise.
    float fBaseAngle = InterleavedNoise(Input.Position.xy) * 6.2831853;
    float2 Turn = float2(cos(fBaseAngle), sin(fBaseAngle));

    // Fast path for clean interior sharp foreground pixels (still check for near-blurred overlap).
    float fCenterW = (!bBgC && rC < 0.75) ? 4.0 : 1.0;
    float3 Sum = cCenter * fCenterW;
    float TotalW = fCenterW;
    float fBlurPresence = bBgC ? 0.0 : saturate(rC / fMaxR);

    // Unrolled, each tap's place on the unit disk folds to constants; the
    // jitter turns them all by the same angle.
    [unroll] for (uint i = 0; i != LAUNCHER_DOF_TAPS; i++) {
        float fRadius = sqrt((float(i) + 0.5) / float(LAUNCHER_DOF_TAPS));
        float2 Disk = float2(cos(float(i) * GOLDEN_ANGLE), sin(float(i) * GOLDEN_ANGLE)) * fRadius;
        float fDistPx = fRadius * fMaxR;
        float2 Dir = float2(Disk.x * Turn.x - Disk.y * Turn.y, Disk.x * Turn.y + Disk.y * Turn.x);
        float2 OffsetUV = Dir * (fMaxR * Texel);
        float2 SampleUV = clamp(UV + OffsetUV, Texel * 0.5, 1.0 - Texel * 0.5);

        float dS = Depth.SampleLevel(DepthSampler, SampleUV, 0.0).r;
        float zS = 0.0;
        bool bBgS = false;
        float cocS = DofSignedCoC(dS, zS, bBgS);
        float rS = abs(cocS);

        float w = 0.0;
        if (bBgC) {
            // Background pixel: keep pure background around sharp foreground (rS == 0),
            // gather creamy bokeh from out-of-focus rear geometry whose disk reaches here.
            if (bBgS) {
                w = 1.0;
            } else if (rS > 0.5) {
                w = smoothstep(fDistPx - 1.5, fDistPx + 1.5, rS);
                fBlurPresence = max(fBlurPresence, w * saturate(rS / fMaxR));
            }
        } else if (rC < 0.75) {
            // Sharp foreground pixel: stay tack-sharp unless strictly nearer blurred geometry overlaps.
            if (!bBgS && zS < zC - fDepthEps && cocS < -0.75) {
                w = smoothstep(fDistPx - 1.5, fDistPx + 1.5, -cocS);
                fBlurPresence = max(fBlurPresence, w * saturate(-cocS / fMaxR));
            }
        } else if (cocC > 0.0) {
            // Out-of-focus rear pixel: seamlessly mix with background & rear geometry across rC,
            // while rejecting sharp foreground pixels in front of us so they never bleed backward.
            if (bBgS) {
                w = smoothstep(fDistPx - 1.5, fDistPx + 1.5, rC);
            } else if (zS >= zC - fDepthEps) {
                w = smoothstep(fDistPx - 1.5, fDistPx + 1.5, max(rC, rS));
            } else {
                w = smoothstep(fDistPx - 1.5, fDistPx + 1.5, rS);
            }
        } else {
            // Near out-of-focus foreground pixel: blends freely across its own near disk rC.
            w = smoothstep(fDistPx - 1.5, fDistPx + 1.5, max(rC, rS));
        }

        if (w > 0.0001) {
            float3 cSample = Source.SampleLevel(SourceSampler, SampleUV, 0.0).rgb;
            Sum += cSample * w;
            TotalW += w;
        }
    }

    return float4(Sum / max(TotalW, 1e-4), saturate(fBlurPresence));
}

// Velvety CoC-gated micro-polish pass: leaves sharp foreground pixels 100% untouched
// and removes any subtle Vogel-disk noise in out-of-focus bokeh regions.
float4 PSLauncherDofFinish(VSOutput Input) : SV_Target0
{
    float4 Center = Source.SampleLevel(SourceSampler, Input.UV, 0.0);
    float fBlur = Center.a;
    if (fBlur < 0.03)
        return float4(Center.rgb, 1.0);

    float2 Texel = Target.zw;
    float fStep = lerp(0.6, 1.85, fBlur);
    static const float2 aOffsets[8] = {
        float2( 1.0,  0.0), float2(-1.0,  0.0), float2( 0.0,  1.0), float2( 0.0, -1.0),
        float2( 0.7071,  0.7071), float2(-0.7071,  0.7071), float2( 0.7071, -0.7071), float2(-0.7071, -0.7071)
    };
    float3 Sum = Center.rgb * 1.5;
    float TotalW = 1.5;
    for (uint i = 0; i != 8; i++) {
        float4 S = Source.SampleLevel(SourceSampler, Input.UV + aOffsets[i] * Texel * fStep, 0.0);
        // Only average with neighbouring pixels that are also out of focus so sharp
        // foreground silhouettes stay razor-crisp.
        float w = smoothstep(0.02, 0.15, S.a);
        Sum += S.rgb * w;
        TotalW += w;
    }
    return float4(Sum / TotalW, 1.0);
}
