// The wormsign is a brief discharge from the crest of moving sand. Its channels live in
// world space. Only at draw time do we face their cross sections towards the viewer.
#pragma once

#include "render/effects_internal.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace d2k::render::wormsign {

struct Discharge {
    float x = 0, y = 0, heading = 0;
    float age = 0, life = 0.48f;
    std::uint32_t seed = 0;
    bool detail = true;
};

struct Point {
    float x, y, z;  // map position and height over the ground
    float radius, light;
};

constexpr int kSegments = 32;
struct Channel {
    std::array<Point, kSegments + 1> p;
    int n;          // n segments, n + 1 points
    float arrival;  // seconds to the strike at the far end, or zero for a fine branch
};

struct Offset { float x, y; };

// Same edge for the end of one quad and the start of its neighbour, even on a steep
// projected segment. Limit the extension where the channel doubles back towards the eye.
inline Offset join(Offset a, Offset b) {
    auto unit = [](Offset d) {
        const float k = 1 / std::max(0.0001f, std::hypot(d.x, d.y));
        return Offset{d.x * k, d.y * k};
    };
    a = unit(a);
    b = unit(b);
    // An open end has just one tangent. It needs no miter extension.
    if (a.x == 0 && a.y == 0) return {-b.y, b.x};
    if (b.x == 0 && b.y == 0) return {-a.y, a.x};
    const Offset n = unit({-a.y - b.y, a.x + b.x});
    if (n.x == 0 && n.y == 0) return {-a.y, a.x};
    const float k = 1 / std::max(0.62f, n.y * a.x - n.x * a.y);
    return {n.x * k, n.y * k};
}

// From close inspection down to a tactical view, keep a subpixel filament surrounded by
// a band of blue at normal camera distances. The tips and small forks stay finer than the main strike.
inline float halfWidth(float radius, float pixelsPerUnit) {
    return std::max(radius * pixelsPerUnit, std::min(5.2f, 1.15f + radius * 0.89f));
}

// Project the centre line before computing its joins. A vertical section can point in
// a completely different direction from its footprint on tilted or uneven terrain.
struct Projected { float x, y, scale; };
template<class Project, class Emit>
void ribbon(const Channel& c, Project project, Emit emit) {
    std::array<Projected, kSegments + 1> screen;
    for (int j = 0; j <= c.n; ++j) {
        screen[j] = project(c.p[j], j);
        if (screen[j].scale <= 0) return;
    }
    Offset last{};
    for (int j = 0; j <= c.n; ++j) {
        const auto& p = screen[j];
        const auto& l = screen[std::max(0, j - 1)];
        const auto& r = screen[std::min(c.n, j + 1)];
        auto side = join({p.x - l.x, p.y - l.y}, {r.x - p.x, r.y - p.y});
        const float k = halfWidth(c.p[j].radius, p.scale) / p.scale;
        side.x *= k;
        side.y *= k;
        if (j && std::max(c.p[j - 1].light, c.p[j].light) > 0.008f) emit(j - 1, last, side);
        last = side;
    }
}

// Fast travelling leader, brighter return current, then a smaller pulse in the same path.
inline float current(float age) {
    using fx::smooth01;
    const float strike = smooth01(0, 0.105f, age) * (1 - smooth01(0.22f, 0.53f, age));
    const float echo = smooth01(0.33f, 0.49f, age) * (1 - smooth01(0.54f, 0.975f, age));
    return std::min(1.0f, strike + 0.9f * echo);
}

// Pure function of a render event and its age. The same paths feed both views, with no
// advancing RNG or per-frame particle coupling. Steps in the simulation never depend on these.
template<class Emit>
void trace(const Discharge& a, Emit emit) {
    if (a.age <= 0 || a.age >= a.life) return;
    using fx::hashf;
    using fx::smooth01;
    const float time = a.age / a.life;
    const float hx = std::cos(a.heading), hy = std::sin(a.heading);
    const float side = hashf(a.seed, 4) < 0.5f ? -1.0f : 1.0f;
    // Both banks draw charge from the same moving point on top of the ridge.
    const float advance = -3.0f + 7.0f * smooth01(0, 0.63f, time);
    const Point start{a.x + hx * advance, a.y + hy * advance, 3.25f, 0, 0};
    const int count = a.detail ? 3 : 2;
    for (int i = 0; i < count; ++i) {
        const auto seed = fx::hash32(a.seed + 719u * std::uint32_t(i + 1));
        auto r = [seed](unsigned n) { return hashf(seed, n); };
        const float delay = i == 0 ? 0 : (i == 1 ? 0.045f : 0.25f) + 0.054f * r(41);
        const float span = i == 0 ? 1.0f : 0.84f - 0.19f * float(i - 1);
        const float t = (time - delay) / span;
        if (t <= 0 || t >= 1) continue;

        // A long sideways flash, an answering one on the opposite bank, and a short arc
        // down the furrow. The three pulses arrive at slightly different times.
        const float bank = i == 1 ? -side : side;
        const float bearing = i == 0 ? 1.0f + 1.3f * r(1) : i == 1 ? 0.85f + 1.15f * r(1) : 2.85f + 0.56f * r(1);
        const float angle = a.heading + bank * bearing;
        const float length = i == 0 ? 33 + 16 * r(2) : i == 1 ? 24 + 14 * r(2) : 19 + 10 * r(2);
        const float rise = i == 0 ? 4.9f + 5.2f * r(3) : 1.4f + 3.9f * r(3);
        const Point end{a.x + length * std::cos(angle), a.y + length * std::sin(angle), 0.45f, 0, 0};
        const float scale = i == 0 ? 1.0f : i == 1 ? 0.87f : 0.71f;
        const float pulse = current(t);
        if (pulse < 0.003f) continue;
        auto grow = [&](Point from, Point to, int n, int fork, float height, float power, float lead) {
            Channel c{};
            c.n = n;
            c.arrival = fork ? 0.0f : (delay + span * 0.115f) * a.life;
            c.p[0] = from;
            c.p[n] = to;
            const float dx = to.x - from.x, dy = to.y - from.y;
            // Keep the large bends, with a much smaller travelling disturbance on the fine ones.
            for (int step = n; step > 1; step /= 2) {
                const float f = float(step) / n;
                for (int j = step / 2; j < n; j += step) {
                    const auto& p = c.p[j - step / 2];
                    const auto& q = c.p[j + step / 2];
                    const unsigned id = unsigned(64 + j + fork * 128);
                    const float wiggle = std::sin(29 * t + 6.28f * r(id + 32));
                    const float bend = (0.43f * (r(id) - 0.5f) + 0.087f * (1 - f) * wiggle) * f;
                    const float lift = (r(id + 64) - 0.5f) * f * height;
                    c.p[j] = {(p.x + q.x) * 0.5f - dy * bend, (p.y + q.y) * 0.5f + dx * bend,
                              (p.z + q.z) * 0.5f + lift, 0, 0};
                }
            }
            const float hot = scale * power * (0.43f + 0.57f * pulse);
            for (int j = 0; j <= n; ++j) {
                auto& p = c.p[j];
                const float f = float(j) / n;
                if (j > 0 && j < n) p.z = std::max(0.45f, p.z + height * (4 * f * (1 - f)));
                const float front = smooth01(0, 0.052f, t - lead - f * (fork ? 0.063f : 0.095f));
                const float taper = (1 - (fork ? 0.68f : 0.4f) * f) * (j == 0 ? 0.78f : 1.0f);
                // After contact, a short white return runs in from the sand. The
                // smaller second pulse follows the path without redrawing the forks.
                const float d = (t - 0.15f - 0.16f * (1 - f)) * 12;
                const float back = fork ? 0 : std::max(0.0f, 1 - d * d);
                p.radius = 5.15f * hot * taper * (0.88f + 0.24f * r(520u + unsigned(j)) + 0.32f * back);
                p.light = front * std::min(1.0f, pulse * (fork ? 0.96f * (1 - f * f) : 1.0f - 0.09f * f) + 0.37f * back);
            }
            return c;
        };
        const int n = i == 2 ? 16 : kSegments;
        const Channel main = grow(start, end, n, 0, rise, 1.0f, 0);
        emit(main);
        // Each fork starts at a real bend and dies away before its parent.
        const int forks = a.detail ? (i == 0 ? 3 : 2) : 1;
        for (int j = 0; j < forks; ++j) {
            const unsigned id = 16u + unsigned(j) * 4;
            const int at = int((0.18f + 0.22f * j + 0.14f * r(id)) * n);
            const float lead = 0.035f + 0.095f * float(at) / n;
            if (t <= lead) continue;
            const auto& base = main.p[at];
            const float turn = (j % 2 ? -bank : bank) * (0.47f + r(id + 1) * 0.91f);
            const float reach = length * (0.18f + 0.31f * r(id + 2));
            const Point tip{base.x + reach * std::cos(angle + turn), base.y + reach * std::sin(angle + turn), 0.4f, 0, 0};
            Channel branch = grow(base, tip, reach > 13 ? 16 : 8, j + 1, 1.3f, 0.64f, lead);
            const float fade = 1 - smooth01(0.42f, 0.63f + 0.31f * r(id + 3), t);
            if (fade < 0.01f) continue;
            for (int q = 0; q <= branch.n; ++q) branch.p[q].light *= fade;
            emit(branch);
        }
    }
}

}  // namespace d2k::render::wormsign
