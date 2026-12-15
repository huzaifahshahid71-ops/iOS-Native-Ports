// A moving sand crest follows a short section of the worm's route. Only the renderer owns
// this state. No change to occupied cells, path finding or the instant a worm reaches its prey.
#pragma once

#include "game/world.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <numbers>

namespace d2k::render::wormsign {

struct Course {
    float x = 0, y = 0, heading = 0, rear = 0;
    float rawX = 0, rawY = 0;  // position supplied by the normal unit interpolator

    bool sameWorm(const game::Unit& u) const { return valid_ && born_ == u.bornTick; }

    // Returns the distance along the arc since the previous draw, zero across a discontinuity.
    float advance(const game::Unit& u, bool travelling, float dt) {
        const float px = float(u.posX) / 65536, py = float(u.posY) / 65536;
        const float step = std::max(std::abs(px - rawX), std::abs(py - rawY));
        const bool reset = !sameWorm(u) || step > kReach;
        if (!reset && dt <= 0) return 0;
        const float lastX = x, lastY = y;
        rawX = px;
        rawY = py;
        if (reset || !travelling) {
            born_ = u.bornTick;
            valid_ = true;
            x = px;
            y = py;
            legX_ = legY_ = 0;
            if (reset) heading = rear = 0;
            if (!travelling) return 0;
        }

        // At halfway the simulation moves blockFrom onto blockTo. Keep the direction
        // of the reserved leg through that handover and any last subpixel correction.
        const bool first = !legX_ && !legY_;
        const int ax = u.blockToX - u.blockFromX, ay = u.blockToY - u.blockFromY;
        const float tx = float(u.stepTargetX) / 65536 - px, ty = float(u.stepTargetY) / 65536 - py;
        const bool reserved = std::max(std::abs(ax), std::abs(ay)) == 1;
        if (reserved) {
            legX_ = ax;
            legY_ = ay;
        } else if (first && u.posSteps) {
            auto direction = [](float delta) { return (delta > 1.25f) - (delta < -1.25f); };
            legX_ = direction(tx);
            legY_ = direction(ty);
        }
        if (!legX_ && !legY_) {
            x = px;
            y = py;
            return 0;
        }

        // Look less than half a tile ahead along the actual legs. A diagonal advances by
        // the same amount on each axis as a horizontal step advances along X.
        float gx = px + kReach * legX_, gy = py + kReach * legY_;
        const float ahead = std::max(0.0f, kReach - std::max(std::abs(tx), std::abs(ty)));
        if ((u.posSteps || !reserved) && u.routeSteps > 0 && u.routeSteps <= int(u.routeX.size()) &&
            !(u.flags & game::unit_flags::kRecheckRoute)) {
            const auto next = std::size_t(u.routeSteps - 1);
            const int nx = u.routeX[next] - u.blockToX, ny = u.routeY[next] - u.blockToY;
            if (std::max(std::abs(nx), std::abs(ny)) == 1) {
                // A right angle or tighter needs less lead so the inside bank stays on the sand.
                const float lead = (nx * legX_ + ny * legY_ <= 0) ? ahead * 0.75f : ahead;
                gx += (nx - legX_) * lead;
                gy += (ny - legY_) * lead;
            }
        } else if (!reserved && !u.routeSteps && (u.targetX || u.targetY)) {
            // At the end of a route chunk a fresh order can turn the worm right round.
            // Lean into that turn without assuming it can reverse through an obstacle.
            const float dx = float(u.targetX - u.blockToX), dy = float(u.targetY - u.blockToY);
            const float distance = std::max(std::abs(dx), std::abs(dy));
            if (distance > 1) {
                const float nx = std::round(dx / distance), ny = std::round(dy / distance);
                // Remove the backwards component until the next tile is actually reserved.
                const float back = std::min(0.0f, (legX_ * nx + legY_ * ny) / (legX_ * legX_ + legY_ * legY_));
                gx += (nx - (1 + back) * legX_) * ahead * 0.80f;
                gy += (ny - (1 + back) * legY_) * ahead * 0.80f;
            }
        }
        if (first) {
            x = px;
            y = py;
            vx_ = float(legX_);
            vy_ = float(legY_);
            guideX_ = gx;
            guideY_ = gy;
            if (reset && u.posSteps) heading = rear = std::atan2(vy_, vx_);
        }
        // While the simulation turns in place toward a new reservation the crest
        // keeps rolling a little. No movement while paused or waiting for a route.
        const float roll = reserved && !u.posSteps ? dt * 5 : 0;
        const float distance = std::max(roll, step);
        if (!first && distance > 0.0001f) {
            follow(x, vx_, guideX_, gx, distance);
            follow(y, vy_, guideY_, gy, distance);
        }

        // A fresh target can invalidate a predicted corner in a single tick. Keep the
        // displacement inside the crest and take the short way around the angle seam.
        const float d = std::hypot(x - px, y - py);
        if (d > 6) {
            x = px + (x - px) * (6 / d);
            y = py + (y - py) * (6 / d);
        }
        constexpr float turn = 2 * std::numbers::pi_v<float>;
        if (vx_ * vx_ + vy_ * vy_ > 0.01f) {
            const float angle = std::remainder(std::atan2(vy_, vx_) - heading, turn);
            const float limit = 1.08f * dt;  // 3.1 degrees per simulation tick
            heading = std::remainder(heading + std::clamp(angle, -limit, limit), turn);
        }
        const float moved = first ? 0 : std::hypot(x - lastX, y - lastY);
        const float drag = 1 - std::exp(-std::max(moved, roll) / 7);  // the shoulders follow seven pixels behind
        rear = std::remainder(rear + std::remainder(heading - rear, turn) * drag, turn);
        return moved;
    }

private:
    // Exact critically damped response to a linearly moving guide. The independent
    // variable is distance travelled. The lag of two half-reaches cancels the lookahead
    // on a straight run, and the velocity stays continuous when the guide turns.
    static constexpr float kReach = 14;
    static void follow(float& position, float& velocity, float& guide, float target, float step) {
        constexpr double k = 2.0 / kReach;
        const double speed = double(target - guide) / step;
        const double a = double(position - guide) + kReach * speed;
        const double b = velocity - speed + k * a;
        const double decay = std::exp(-k * step);
        position = float(target - kReach * speed + (a + step * b) * decay);
        velocity = float(speed + (velocity - speed - k * step * b) * decay);
        guide = target;
    }

    bool valid_ = false;
    std::uint32_t born_ = 0;
    int legX_ = 0, legY_ = 0;
    float guideX_ = 0, guideY_ = 0, vx_ = 0, vy_ = 0;
};

}  // namespace d2k::render::wormsign
