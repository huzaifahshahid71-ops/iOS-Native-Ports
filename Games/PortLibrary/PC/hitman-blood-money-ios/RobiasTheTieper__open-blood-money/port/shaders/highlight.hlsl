// Instinct mode's character highlights (docs/guide/enhancements.md). The
// characters drawn this frame are drawn again into a mask: their colour where
// they are the nearest surface (alpha 1), and where a wall hides them (alpha
// 0.5) when they are close enough to be seen through it. Two full-screen
// passes then tint the filled characters' visible parts (PSTint), show the
// hidden parts as a silhouette and draw a glowing outline around both
// (PSApply). Overlay highlights (Reprisal's Instinct and interaction
// highlights) take their fill and outline colours from a palette instead.

struct MeshInput
{
    [[vk::location(0)]] float4 Position : TEXCOORD0;
    [[vk::location(1)]] float2 UV : TEXCOORD1;
    [[vk::location(2)]] float4 Color : TEXCOORD2;
};

struct MeshOutput
{
    float4 Position : SV_Position;
};

struct FullOutput
{
    float4 Position : SV_Position;
    float2 UV : TEXCOORD0;
};

[[vk::binding(0, 1)]]
cbuffer MeshUniforms : register(b0, space1)
{
    // Object space to the view's clip space over the whole target.
    row_major float4x4 ObjectToClip;
};

[[vk::combinedImageSampler]] [[vk::binding(0, 2)]]
Texture2D<float4> Source : register(t0, space2);
[[vk::combinedImageSampler]] [[vk::binding(0, 2)]]
SamplerState SourceSampler : register(s0, space2);

[[vk::binding(0, 3)]]
cbuffer HighlightUniforms : register(b0, space3)
{
    // The character's highlight colour.
    float4 Color;
    // Mask: x 1 to show the character through walls, 2 for 47 (who clears
    // the mask where he is in front); y the depth tolerance.
    // Apply and tint: x how far the scene darkens, y the vignette, z the pulse
    // (0 to 1), w how strongly filled characters show (0 to 1).
    float4 Params;
    // Apply: x the overlay outline's width in pixels.
    float4 Overlay;
    // Apply: the overlay highlights' colours, fill then outline per entry.
    float4 Palette[16];
};

MeshOutput VSMesh(MeshInput Input)
{
    MeshOutput Output;
    Output.Position = mul(Input.Position, ObjectToClip);
    return Output;
}

// Source is the scene's depth here (reversed: nearer is larger, 0 is empty).
float4 PSMask(MeshOutput Input) : SV_Target0
{
    float Scene = Source.Load(int3(int2(Input.Position.xy), 0)).r;
    bool Visible = Input.Position.z >= Scene * (1.0 - Params.y);
    if (Params.x > 1.5) {
        // 47: the pipeline writes zero where he is the nearest surface.
        if (!Visible)
            discard;
        return float4(0.0, 0.0, 0.0, 0.0);
    }
    // Color.a: 1 for a highlighted character, 0.875 for a bystander who gets
    // only a thin outline, 0.6875 for one filled with the colour, 0.375 for
    // an overlay (its red names the palette entry).
    if (Visible)
        return float4(Color.rgb, Color.a);
    if (Params.x < 0.5)
        discard;
    return float4(Color.rgb, 0.5);
}

FullOutput VSFull(uint Id : SV_VertexID)
{
    FullOutput Output;
    float2 UV = float2((Id << 1) & 2, Id & 2);
    Output.Position = float4(UV.x * 2.0 - 1.0, 1.0 - UV.y * 2.0, 0.0, 1.0);
    Output.UV = UV;
    return Output;
}

// A mask texel counts as inside a shape when it is covered, or when a gap of
// up to three texels lies between covered texels on both sides (between an
// arm and the body, or two people side by side): only the outside of a
// group gets an outline.
bool Inside(int2 Pixel)
{
    if (Source.Load(int3(Pixel, 0)).a > 0.0)
        return true;
    bool Left = Source.Load(int3(Pixel + int2(-1, 0), 0)).a > 0.0 || Source.Load(int3(Pixel + int2(-2, 0), 0)).a > 0.0;
    bool Right = Source.Load(int3(Pixel + int2(1, 0), 0)).a > 0.0 || Source.Load(int3(Pixel + int2(2, 0), 0)).a > 0.0;
    if (Left && Right)
        return true;
    bool Up = Source.Load(int3(Pixel + int2(0, -1), 0)).a > 0.0 || Source.Load(int3(Pixel + int2(0, -2), 0)).a > 0.0;
    bool Down = Source.Load(int3(Pixel + int2(0, 1), 0)).a > 0.0 || Source.Load(int3(Pixel + int2(0, 2), 0)).a > 0.0;
    return Up && Down;
}

// Source is the mask here. The pipeline blends ONE, ONE_MINUS_SRC_ALPHA: the
// colour adds, alpha covers the picture. The scene darkens (more towards the
// corners); the highlighted characters do not, so they stand out from it.
float4 PSApply(FullOutput Input) : SV_Target0
{
    int2 Pixel = int2(Input.Position.xy);
    float4 Centre = Source.Load(int3(Pixel, 0));
    // An overlay, as Reprisal draws its highlights: the fill blended over the
    // visible parts, and the outline over the shape's edge, Overlay.x pixels
    // wide. The rest of the picture is not darkened under it.
    if (Centre.a > 0.3 && Centre.a < 0.45) {
        int Entry = clamp(int(Centre.r * 7.0 + 0.5), 0, 7);
        int Width = int(Overlay.x);
        bool OverlayEdge = false;
        [loop] for (int oy = -Width; oy <= Width && !OverlayEdge; oy++) {
            [loop] for (int ox = -Width; ox <= Width && !OverlayEdge; ox++) {
                int2 Neighbour = Pixel + int2(ox, oy);
                if (Source.Load(int3(Neighbour, 0)).a <= 0.0 && !Inside(Neighbour))
                    OverlayEdge = true;
            }
        }
        float4 Colour = OverlayEdge ? Palette[Entry * 2 + 1] : Palette[Entry * 2];
        return float4(Colour.rgb * Colour.a, Colour.a);
    }
    float Pulse = Params.z;
    float2 FromCentre = (Input.UV - 0.5) * float2(1.6, 1.0);
    float Dim = saturate(Params.x + Params.y * smoothstep(0.25, 0.85, length(FromCentre)));
    // The edge of a highlighted shape: a pixel inside it with an empty
    // neighbour next to it gets the solid outline, one texel wide so it stays
    // crisp when the picture is scaled up (two for a filled one, as Reprisal
    // draws its Instinct target). Only highlighted characters glow, and only
    // two texels out.
    bool Bystander = Centre.a > 0.75 && Centre.a < 0.95;
    bool Fill = Centre.a > 0.625 && Centre.a < 0.75;
    int Reach = Fill ? 2 : 1;
    bool Edge = false;
    float4 Near = float4(0.0, 0.0, 0.0, 0.0);
    for (int y = -2; y <= 2; y++) {
        for (int x = -2; x <= 2; x++) {
            float4 Sample = Source.Load(int3(Pixel + int2(x, y), 0));
            if (Sample.a <= 0.0) {
                if (abs(x) <= Reach && abs(y) <= Reach && !Edge && !Inside(Pixel + int2(x, y)))
                    Edge = true;
            } else if (Sample.a > Near.a) {
                Near = Sample;
            }
        }
    }
    if (Centre.a > 0.0 && Edge) {
        if (Bystander)
            return float4(Centre.rgb * 0.55, 0.55 + Dim * 0.45);
        if (Fill)
            return float4(Centre.rgb * Params.w, Params.w);
        return float4(Centre.rgb, 1.0);
    }
    if (Bystander)
        return float4(0.0, 0.0, 0.0, Dim);
    // The tint pass has coloured a filled character's visible parts.
    if (Fill)
        return float4(0.0, 0.0, 0.0, 0.0);
    if (Centre.a > 0.75)
        return float4(Centre.rgb * (0.04 + 0.04 * Pulse), 0.0);
    if (Centre.a > 0.25)
        return float4(Centre.rgb * 0.22, 0.22 + Dim * 0.78);
    if (Near.a > 0.95)
        return float4(Near.rgb * (0.22 + 0.1 * Pulse), 0.25 + Dim * 0.75);
    return float4(0.0, 0.0, 0.0, Dim);
}

// Source is the mask here. Drawn before PSApply with the picture multiplying
// the output: a filled character's visible parts take the colour over their
// own shading, as Reprisal's Instinct shows its target; the rest stays as it
// is.
float4 PSTint(FullOutput Input) : SV_Target0
{
    float4 Centre = Source.Load(int3(int2(Input.Position.xy), 0));
    if (Centre.a > 0.625 && Centre.a < 0.75)
        return float4(lerp(float3(1.0, 1.0, 1.0), Centre.rgb, Params.w), 1.0);
    return float4(1.0, 1.0, 1.0, 1.0);
}
