#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <unordered_map>
#include <vector>

struct SDL_Texture;

namespace d2k::render {

// A single frame's animated infantry. Each soldier occupies a square in the left half, with
// the matching projected shadow in the right half. Unlisted units keep their normal sprites.
// Positions are in screen pixels and the pivot is always the point between the feet.
struct InfantrySheet {
    static constexpr float span = 44.0f;  // world pixels, including transparent padding
    static constexpr float foot = 0.60f;
    // The top-down map has equal X/Y scale. Only the local pose has foreshortening.
    float sine = .65605903f, cosine = .75470958f;  // a fixed 41 degree camera
    float groundZ(float y) const { return y / sine; }
    float bearing(float yaw) const { return std::atan2(sine * std::sin(yaw), std::cos(yaw)); }
    // The barracks art covers the back of the exit cell. Begin the walk half a tile
    // inside it and blend the last step into the displayed path at matching speed.
    struct Door {
        float remaining;
        float inset() const { return 16.f * remaining * remaining; }
        float light() const { return 1.f - .72f * remaining * remaining * (3.f - 2.f * remaining); }
    };
    static Door leaving(std::uint32_t ticks, float phase) {
        const float age = float(ticks) + std::clamp(phase, 0.f, 1.f);
        return {std::max(0.f, 1.f - age / 16.f)};
    }
    struct Slot { int tile = -1; float alpha = 1.f; Door door{}; };
    struct Cell { int x, y; };
    struct Rect { float x, y, size; };

    // Known from the pack before the asynchronous sprite prefetch runs.
    std::vector<std::uint8_t> rigged;
    bool supports(int type, int action) const {
        return std::size_t(type) < rigged.size() && rigged[std::size_t(type)] && unsigned(action) < 16 && action != 13;
    }
    SDL_Texture* texture = nullptr;  // owned by render3d::InfantryAtlas
    int grid = 0, pitch = 0, edge = 0;
    // Ground projection, in screen coordinates per pixel of height. Centre a long
    // shadow in its own tile. Shift that tile back to the feet when compositing.
    float castX = 0.585f, castY = 0.151f;
    float offsetX() const { return 8 * castX; }
    float offsetY() const { return 8 * castY; }
    static int capacity(int limit) { return (limit / 32) * (limit / 32); }
    bool layout(int count, float pixelsPerUnit, int limit) {
        slots_.clear();
        texture = nullptr;
        if (count < 1 || count > capacity(limit)) return false;
        grid = int(std::ceil(std::sqrt(double(count))));
        // Keep subpixel detail at normal zoom and spend fewer texels per soldier in large armies.
        const float ideal = std::clamp(pixelsPerUnit * span * 1.18f, 48.0f, 448.0f);
        pitch = std::min(int(std::ceil(ideal / 8.0f)) * 8, (limit / grid) & ~1);
        edge = grid * pitch;
        return true;
    }
    Cell source(int i, bool shadow) const {
        return {i % grid * pitch + (shadow ? edge : 0), i / grid * pitch};
    }
    static Rect target(float x, float y, float scale) {
        const float w = scale * span;
        return {x - .5f * w, y - foot * w, w};
    }
    void assign(int side, int index, int i, float alpha = 1.f, Door door = {}) {
        slots_[key(side, index)] = {i, alpha, door};
    }
    Slot slot(int side, int index) const {
        const auto it = slots_.find(key(side, index));
        return it == slots_.end() ? Slot{} : it->second;
    }

private:
    static std::uint32_t key(int side, int index) { return std::uint32_t(side) << 16 | std::uint32_t(index); }
    std::unordered_map<std::uint32_t, Slot> slots_;
};

}  // namespace d2k::render
