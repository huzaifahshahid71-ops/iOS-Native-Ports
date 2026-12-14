// Modern effects of the Rise from rock build-up (render/building_rise.hpp, docs/3d-mode.md "Rise from rock"): the
// sand at the footprint darkens and cracks and grit is kicked up while the ground heaves; while the model pushes up
// dust rolls out round its base, small rocks fall off the walls coming up (each kicks a puff where it lands) and the
// earth it pushed aside lies heaped round the edge; a last ring of dust when it seats. Selling plays it backwards
// (it sinks back, the same dust and rocks). Render-only, own RNG; the emitters run on the progress the building's
// build-up counter makes between two updates, so a paused game spawns nothing.
#include "render/building_rise.hpp"
#include "render/effects.hpp"
#include "render/effects_internal.hpp"
#include "render/map_renderer.hpp"

#include <algorithm>
#include <cmath>

namespace d2k::render {

using namespace fx;

namespace {
// A small deterministic hash (the cracks of one building stay put from frame to frame).
float hash01(std::uint32_t x) {
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    x ^= x >> 16;
    return float(x & 0xFFFFFF) / float(0x1000000);
}
}  // namespace

void Effects::updateRises(const game::World& w, const TileAtlas& atlas, float dt, const Camera& cam, int viewW, int viewH,
                          bool showShroud) {
    for (auto& r : rises_) r.seen = false;
    if (rise_) {
        const float vx0 = cam.x - 96, vy0 = cam.y - 96;
        const float vx1 = cam.x + viewW / cam.zoom + 96, vy1 = cam.y + viewH / cam.zoom + 160;
        for (int s = 0; s < int(w.sides().size()) && s < game::kMaxSides; ++s) {
            const auto& side = w.sides()[std::size_t(s)];
            for (int i = side.firstBuilding; i >= 0; i = side.nextObject(i)) {
                const auto& b = side.buildings[std::size_t(i)];
                if (!b.alive || b.type < 0 || b.type >= formats::kMaxBuildingTypes) continue;
                float height = 0;
                const float p = rise_->buildingRise(w, s, i, &height);
                if (p < 0) continue;
                RiseSeen* r = nullptr;
                for (auto& o : rises_)
                    if (o.side == s && o.index == i && o.type == b.type && o.tileX == b.tileX && o.tileY == b.tileY) r = &o;
                if (!r) {
                    RiseSeen n;
                    n.side = s;
                    n.index = i;
                    n.type = b.type;
                    n.tileX = b.tileX;
                    n.tileY = b.tileY;
                    const auto& t = t_.bin.buildings[b.type];
                    const std::uint32_t m = t.tilesOccupiedSolid ? t.tilesOccupiedSolid : t.tilesOccupiedAll;
                    int c0 = 4, c1 = -1, r0 = 4, r1 = -1;
                    for (int q = 0; q < 16; ++q)
                        if ((m >> q) & 1) {
                            c0 = std::min(c0, q % 4), c1 = std::max(c1, q % 4);
                            r0 = std::min(r0, q / 4), r1 = std::max(r1, q / 4);
                        }
                    if (c1 < 0) c0 = r0 = c1 = r1 = 0;
                    n.x0 = float((b.tileX + c0) * 32);
                    n.y0 = float((b.tileY + r0) * 32);
                    n.x1 = float((b.tileX + c1 + 1) * 32);
                    n.y1 = float((b.tileY + r1 + 1) * 32);
                    n.sand = terrainColour(w, atlas, (n.x0 + n.x1) * 0.5f, n.y1 + 6);
                    n.seed = std::uint32_t(b.tileX * 73856093) ^ std::uint32_t(b.tileY * 19349663) ^ std::uint32_t(b.type * 83492791);
                    rises_.push_back(n);
                    r = &rises_.back();
                }
                r->seen = true;
                r->p = p;
                r->height = height;
                const float cx = (r->x0 + r->x1) * 0.5f, cy = (r->y0 + r->y1) * 0.5f;
                const int tx = int(cx) >> 5, ty = int(cy) >> 5;
                const bool shrouded = showShroud && w.inBounds(tx, ty) && (w.cell(tx, ty).shroud & 0xF) == 1;
                r->visible = !shrouded && cx >= vx0 && cx <= vx1 && cy >= vy0 && cy <= vy1;
                const float last = r->lastP;
                r->lastP = p;
                if (dt <= 0 || !r->visible || last < 0) continue;
                const float dp = std::fabs(p - last);
                if (dp <= 0 || dp > 0.2f) continue;  // (no change / a jump: a load, a first frame far into it)
                const float W = r->x1 - r->x0, H = r->y1 - r->y0;
                const float k = std::clamp((W + H) / 192.0f, 0.5f, 1.4f);  // 3 x 3 cells = 1
                const float det = std::max(detail_, 0.5f);
                const std::uint32_t dust = lerpColour(r->sand, rgba(246, 222, 184, 255), 0.35f);
                const std::uint32_t rock = scaleRgb(r->sand, 0.55f);
                auto edge = [&](float u, float& x, float& y, float& nx, float& ny) {
                    const float per = 2 * (W + H), q = u * per;
                    if (q < W) x = r->x0 + q, y = r->y0, nx = 0, ny = -1;
                    else if (q < W + H) x = r->x1, y = r->y0 + (q - W), nx = 1, ny = 0;
                    else if (q < 2 * W + H) x = r->x1 - (q - W - H), y = r->y1, nx = 0, ny = 1;
                    else x = r->x0, y = r->y1 - (q - 2 * W - H), nx = -1, ny = 0;
                };
                auto puff = [&](float x, float y, float z, float vx, float vy, float vz, float size, float alpha, float life) {
                    Particle q{};
                    q.x = x;
                    q.y = y;
                    q.z = z;
                    q.vx = vx + kWindX * 0.5f;
                    q.vy = vy + kWindY * 0.5f;
                    q.vz = vz;
                    q.drag = 2.0f;
                    q.life = life;
                    q.size0 = size * 0.3f;
                    q.size1 = size;
                    q.c0 = withAlpha(scaleRgb(dust, rnd(0.92f, 1.05f)), int(alpha));
                    q.c1 = withAlpha(dust, 0);
                    q.tex = kSmoke;
                    q.blend = Blend::Alpha;
                    q.rot = rnd(0, 2 * kPi);
                    q.vrot = rnd(-0.7f, 0.7f);
                    add(q);
                };
                auto stone = [&](float x, float y, float z, float vx, float vy, float vz, float size) {
                    Particle g{};
                    g.x = x;
                    g.y = y;
                    g.z = z;
                    g.vx = vx;
                    g.vy = vy;
                    g.vz = vz;
                    g.gravity = -320;
                    g.drag = 0.4f;
                    g.life = rnd(0.8f, 1.4f);
                    g.size0 = g.size1 = size;
                    g.c0 = withAlpha(scaleRgb(rock, rnd(0.75f, 1.2f)), 245);
                    g.c1 = withAlpha(rock, 170);
                    g.tex = kDebris;
                    g.blend = Blend::Alpha;
                    g.rot = rnd(0, 2 * kPi);
                    g.vrot = rnd(-10, 10);
                    g.fx = kFxLateFade | kFxLandDust;
                    add(g);
                };
                const float lo = std::min(p, last), hi = std::max(p, last);
                // The ground heaving (before the roof breaks through): grit and puffs out of the cracks.
                if (lo < kRiseUp0) {
                    const float share = (std::min(hi, kRiseUp0) - lo) / kRiseUp0;
                    r->crackAcc += share * 34.0f * k * det;
                    for (; r->crackAcc >= 1.0f; r->crackAcc -= 1.0f) {
                        const float x = rnd(r->x0 + 4, r->x1 - 4), y = rnd(r->y0 + 4, r->y1 - 4);
                        if (rnd() < 0.55f) puff(x, y, rnd(0.5f, 2), rnd(-10, 10), rnd(-10, 10), rnd(8, 20), rnd(22, 36) * k, rnd(110, 160), rnd(1.4f, 2.2f));
                        else stone(x, y, 1, rnd(-25, 25), rnd(-25, 25), rnd(40, 90), rnd(1.6f, 2.8f));
                    }
                }
                // Coming up: dust rolling out round the base, rocks falling off the walls.
                if (hi > kRiseUp0 && lo < kRiseUp1) {
                    const float share = (std::min(hi, kRiseUp1) - std::max(lo, kRiseUp0)) / (kRiseUp1 - kRiseUp0);
                    const float stands = risePose(p, height).stands;
                    const float top = std::max(height * stands, 2.0f);  // the part out of the ground
                    r->dustAcc += share * std::clamp((W + H) / 3.0f, 30.0f, 90.0f) * det;
                    for (; r->dustAcc >= 1.0f; r->dustAcc -= 1.0f) {
                        float x, y, nx, ny;
                        edge(rnd(), x, y, nx, ny);
                        const float sp = rnd(20, 55) * k;
                        puff(x + nx * rnd(0, 3), y + ny * rnd(0, 3), rnd(0.5f, 3), nx * sp, ny * sp, rnd(4, 16), rnd(30, 50) * k,
                             rnd(140, 200), rnd(1.6f, 2.6f));
                    }
                    r->rockAcc += share * std::clamp((W + H) / 4.0f, 18.0f, 60.0f) * det;
                    for (; r->rockAcc >= 1.0f; r->rockAcc -= 1.0f) {
                        float x, y, nx, ny;
                        edge(rnd(), x, y, nx, ny);
                        const float sp = rnd(8, 30);
                        stone(x - nx * rnd(0, 3), y - ny * rnd(0, 3), rnd(0.2f, 0.95f) * top, nx * sp + rnd(-6, 6), ny * sp + rnd(-6, 6),
                              rnd(0, 25), rnd(1.5f, 3.2f));
                    }
                }
                // Seated (building up): a last soft ring of dust.
                if ((b.flags & game::building_flags::kBuildup) && last < kRiseUp1 && p >= kRiseUp1) {
                    const int ring = int(std::clamp((W + H) / 6.0f, 18.0f, 48.0f) * det);
                    for (int j = 0; j < ring; ++j) {
                        float x, y, nx, ny;
                        edge((float(j) + rnd(0, 0.8f)) / float(ring), x, y, nx, ny);
                        const float sp = rnd(50, 95) * k;
                        puff(x, y, rnd(0.5f, 2), nx * sp, ny * sp, rnd(3, 10), rnd(40, 58) * k, rnd(150, 200), rnd(1.5f, 2.4f));
                    }
                }
            }
        }
    }
    std::erase_if(rises_, [](const RiseSeen& r) { return !r.seen; });
}

void Effects::riseMarks() {
    for (const RiseSeen& r : rises_) {
        if (!r.visible) continue;
        const float cx = (r.x0 + r.x1) * 0.5f, cy = (r.y0 + r.y1) * 0.5f;
        const float hw = (r.x1 - r.x0) * 0.5f, hh = (r.y1 - r.y0) * 0.5f;
        // How much of the disturbed ground shows: grows while the ground heaves, holds, clears as it completes.
        const float in = std::clamp(r.p / kRiseUp0, 0.0f, 1.0f);
        const float out = 1.0f - std::clamp((r.p - kRiseUp1) / (1.0f - kRiseUp1), 0.0f, 1.0f);
        const float a = in * out;
        if (a <= 0) continue;
        // The dark broken patch, broken rock over the footprint (what the building pushes up through) ...
        marks_.push_back({cx, cy, hw * 1.25f, hh * 1.2f, 0, kGlow, Blend::Alpha, withAlpha(scaleRgb(r.sand, 0.42f), int(150 * a))});
        marks_.push_back({cx, cy, hw * 1.02f, hh * 1.02f, 0, kSoft, Blend::Alpha, withAlpha(scaleRgb(r.sand, 0.36f), int(215 * a))});
        marks_.push_back({cx, cy, hw * 0.9f, hh * 0.9f, hash01(r.seed) * kPi, kScorch, Blend::Alpha, withAlpha(scaleRgb(r.sand, 0.22f), int(170 * a))});
        // ... the cracks running out of it (fixed per building) ...
        const int cracks = std::clamp(int((hw + hh) / 9.0f), 6, 16);
        for (int j = 0; j < cracks; ++j) {
            const float u = hash01(r.seed + std::uint32_t(j) * 7919u), v = hash01(r.seed ^ (std::uint32_t(j) * 104729u + 17u));
            const float an = u * 2 * kPi;
            const float len = (4.0f + 5.0f * v) * (0.4f + 0.6f * in);  // half length
            const float x = cx + std::cos(an) * (hw * 0.95f + len), y = cy + std::sin(an) * (hh * 0.95f + len);
            marks_.push_back({x, y, len, 1.6f + 0.8f * u, an + 0.4f * (v - 0.5f), kLine, Blend::Alpha, withAlpha(scaleRgb(r.sand, 0.3f), int(170 * a))});
        }
        // ... and the earth pushed aside, heaped round the edge while it comes up.
        const float heap = std::clamp((r.p - kRiseUp0) / 0.3f, 0.0f, 1.0f) * out;
        if (heap > 0) {
            const int n = std::clamp(int((hw + hh) / 7.0f), 8, 22);
            for (int j = 0; j < n; ++j) {
                const float u = (float(j) + hash01(r.seed + 31u * std::uint32_t(j))) / float(n);
                const float per = 4 * (hw + hh), q = u * per;
                float x, y;
                if (q < 2 * hw) x = r.x0 + q, y = r.y0 - 3;
                else if (q < 2 * hw + 2 * hh) x = r.x1 + 3, y = r.y0 + (q - 2 * hw);
                else if (q < 4 * hw + 2 * hh) x = r.x1 - (q - 2 * hw - 2 * hh), y = r.y1 + 3;
                else x = r.x0 - 3, y = r.y1 - (q - 4 * hw - 2 * hh);
                const float s = (5.0f + 4.0f * hash01(r.seed ^ (977u * std::uint32_t(j)))) * heap;
                marks_.push_back({x, y, s, s * 0.7f, hash01(r.seed + 13u * std::uint32_t(j)) * kPi, kMound, Blend::Alpha,
                                  withAlpha(lerpColour(r.sand, rgba(255, 242, 214, 255), 0.3f), int(150 * heap))});
            }
        }
    }
}

}  // namespace d2k::render
