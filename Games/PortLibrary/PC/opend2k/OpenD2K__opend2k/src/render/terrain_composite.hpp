#pragma once
// Smooth zoomed-in tiles (Enhanced, Terrain "Upscaled" and the fallback of Designed / Faithful when the
// SDL GPU renderer is missing: Windows 7 / 8.1 on Direct3D 11, OpenGL, software).
//
// The built-in upscaled tile atlas is Scale2x applied twice (render/upscale.hpp). Scale2x only acts
// where neighbouring texels are exactly equal; on the noisy terrain tiles that almost never happens,
// so a tile is in effect a 4x4-block copy of the original and, zoomed in, the terrain shows its
// pixels while the redesigned units and buildings stay sharp (sebastiannowak8443, YouTube
// 2026-12-02). Filtering each tile on its own does not help: a tile does not know its neighbours,
// so every tile edge becomes a visible seam. Instead, zoomed in, MapRenderer draws the visible cells
// at 1 texel per world pixel into an offscreen target (their real neighbours next to them) and
// magnifies that whole block linearly onto the screen with the tiles' own screen mapping: no blocks,
// no seams. Pure (no SDL), tested by game_test.

namespace d2k::render {

// Zoom (output pixels per world pixel) above which the smooth composite replaces the per-tile draw.
// Up to 1:1 the 4x atlas (and its half copy) is minified, which already filters.
constexpr float kTerrainCompositeMinZoom = 1.0f;

// The composite applies to the built-in upscaled atlas only: the Original tiles (scale 1) stay
// pixel-exact on purpose (Graphics: Original, Terrain "Original tiles"), and an art pack's tiles
// carry their own detail at the pack's scale.
constexpr bool useTerrainComposite(float zoom, int atlasScale, int packTiles) {
    return atlasScale > 1 && packTiles == 0 && zoom > kTerrainCompositeMinZoom;
}

// Size of the offscreen target for cells [x0, x1) x [y0, y1) at tileSize texels per cell, grown in
// steps of 256 so a scroll or a small zoom change does not re-create it. 0 x 0 when it would not
// fit the renderer's maximum texture size (maxTex <= 0: unknown, no limit): draw the tiles instead.
struct CompositeSize {
    int w = 0, h = 0;
};
constexpr CompositeSize terrainCompositeSize(int x0, int y0, int x1, int y1, int tileSize, int maxTex,
                                             int haveW = 0, int haveH = 0) {
    const int needW = (x1 - x0) * tileSize, needH = (y1 - y0) * tileSize;
    if (needW <= 0 || needH <= 0) return {};
    if (needW <= haveW && needH <= haveH) return {haveW, haveH};
    auto up = [](int v) { return (v + 255) / 256 * 256; };
    int w = needW > haveW ? up(needW) : haveW, h = needH > haveH ? up(needH) : haveH;
    if (maxTex > 0) {
        if (needW > maxTex || needH > maxTex) return {};
        if (w > maxTex) w = maxTex;
        if (h > maxTex) h = maxTex;
    }
    return {w, h};
}

}  // namespace d2k::render
