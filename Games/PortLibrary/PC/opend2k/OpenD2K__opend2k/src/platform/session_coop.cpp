// Session parts of the co-op features (strategyfun and MrChaser, YouTube co-op stream; the owner; docs/multiplayer.md):
// "Transfers to allies" (give the selected units / send credits to an allied human player through the queued
// GiveUnits / SendCredits orders, game/transfer.cpp): the receiving player (cycled by repeated key presses when there
// are several), the J / Shift+J keys, the Enhanced command panel row, Alt + drag onto the ally's unit or building, and
// the notices of what arrived.
// Co-op awareness (presentation only; net::NetSession "co-op awareness", MsgType::Aware outside the order stream): this
// player's placement / camera / pings go to the allies; theirs are drawn here - a translucent footprint in the ally's
// colour with the name (red where it cannot be placed), pulsing pings on the map and the minimap with a short sound, and
// the ally's camera frame on the minimap. Settings::showPartnerAwareness.

#include "platform/community_menu.hpp"
#include "platform/net_game.hpp"
#include "platform/pointer.hpp"
#include "platform/session.hpp"
#include "platform/ui.hpp"
#include "render/classic_sidebar.hpp"
#include "render/command_panel.hpp"
#include "render3d/renderer3d.hpp"
#include "render/side_colour.hpp"
#include "render/ui_text.hpp"

#include <SDL3/SDL.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <tuple>

namespace d2k::platform {

namespace {
using render::tr;
using render::trf;
constexpr Uint64 kGiveCycleMs = 1500;  // repeated key presses within this cycle the receiver; the gift goes after it
}  // namespace

// The players' names of a side (co-op shared command: several), from the game start.
std::string Session::sideOwnerName(int side) const {
    std::string out;
    if (data_ && data_->start.mp) {
        const game::MpStart& m = *data_->start.mp;
        for (int p = 0; p < m.humanCount() && p < int(m.players.size()); ++p) {
            if (m.sideOf(p) != side) continue;
            if (!out.empty()) out += " / ";
            out += uiUtf8(m.players[std::size_t(p)].name);
        }
    }
    return out.empty() ? trf("Player %d", side + 1) : out;
}

// The allied human sides this player may give units (credits: `credits`) to, in side order.
std::vector<int> Session::transferTargets(bool credits) const {
    std::vector<int> v;
    if (!world_ || !world_->multiplayer()) return v;
    for (int s = 0; s < game::kMaxSides; ++s)
        if (credits ? world_->canSendCredits(playerSide_, s) : world_->canGiveUnits(playerSide_, s)) v.push_back(s);
    return v;
}

int Session::transferTarget(bool credits) const {
    const std::vector<int> v = transferTargets(credits);
    if (v.empty()) return -1;
    for (int s : v)
        if (s == transferSide_) return s;
    return v.front();
}

std::vector<int> Session::selectedTransferable() const {
    std::vector<int> v;
    const game::Side& me = world_->sides()[std::size_t(playerSide_)];
    for (int i = me.firstUnit; i != -1; i = me.nextObject(i))
        if (me.units[std::size_t(i)].selected && world_->unitTransferable(playerSide_, i)) v.push_back(i);
    return v;
}

void Session::coopNotice(const std::string& text, Uint64 ms) { netNotices_.push_back({text, SDL_GetTicks() + ms}); }

bool Session::giveSelectedTo(int side) {
    if (!world_ || side < 0 || myEndState() != game::GameEnd::None) return false;
    const std::vector<int> units = selectedTransferable();
    if (units.empty()) {
        coopNotice(tr("Select your ground units first (not aircraft or the MCV)"), 3000);
        return false;
    }
    const int n = world_->orderGiveUnits(playerSide_, side, units);
    if (n <= 0) return false;
    coopNotice(trf("%d unit(s) given to %s", n, sideOwnerName(side).c_str()), 4000);
    return true;
}

bool Session::sendCreditsTo(int side, int amount) {
    if (!world_ || side < 0 || myEndState() != game::GameEnd::None) return false;
    if (world_->transferableCredits(playerSide_) < amount) {
        coopNotice(trf("Not enough credits to send %d", amount), 3000);
        return false;
    }
    if (!world_->orderSendCredits(playerSide_, side, amount)) return false;
    coopNotice(trf("%d credits sent to %s", amount, sideOwnerName(side).c_str()), 4000);
    return true;
}

// The Give key: one ally - the selection goes at once; several - each press within kGiveCycleMs moves to the next
// ally (its name shows), and the units go to the one shown when the presses stop.
void Session::giveKey() {
    const std::vector<int> v = transferTargets(false);
    if (v.empty()) {
        if (world_ && world_->multiplayer()) coopNotice(tr("Giving units is off in this game (or no ally plays here)"), 3000);
        return;
    }
    if (v.size() == 1) {
        transferSide_ = v.front();
        giveSelectedTo(v.front());
        return;
    }
    const Uint64 now = SDL_GetTicks();
    int cur = transferTarget(false);
    if (giveDue_ != 0 && now < giveDue_) {  // a repeated press: the next ally
        const auto it = std::find(v.begin(), v.end(), cur);
        cur = (it == v.end() || it + 1 == v.end()) ? v.front() : *(it + 1);
    }
    transferSide_ = cur;
    giveDue_ = now + kGiveCycleMs;
    coopNotice(trf("Give to %s (press again for the next ally)", sideOwnerName(cur).c_str()), kGiveCycleMs);
}

// Alt + drag from an own selected unit onto an allied player's unit or building: the selection goes to that player.
bool Session::coopDropGive(float x0, float y0, float x1, float y1) {
    if (!world_ || !world_->multiplayer()) return false;
    float wx = 0, wy = 0;
    int s = -1, i = -1;
    screenToWorld(x0, y0, wx, wy);
    const game::Unit* from = world_->unitAt(int(wx), int(wy), s, i, true);
    if (!from || s != playerSide_ || !from->selected) return false;
    screenToWorld(x1, y1, wx, wy);
    int ts = -1, ti = -1;
    if (!world_->unitAt(int(wx), int(wy), ts, ti, true)) {
        if (wx < 0 || wy < 0 || !world_->buildingAt(int(wx) / 32, int(wy) / 32, ts, ti)) return false;
    }
    if (ts < 0 || ts == playerSide_ || !world_->canGiveUnits(playerSide_, ts)) return false;
    transferSide_ = ts;
    return giveSelectedTo(ts);
}

// Every frame: the delayed gift of the cycling Give key, the command panel row, and old notices out.
void Session::coopFrame() {
    if (!world_) return;
    const Uint64 now = SDL_GetTicks();
    if (giveDue_ != 0 && now >= giveDue_) {
        giveDue_ = 0;
        giveSelectedTo(transferTarget(false));
    }
    if (command_) {
        const int give = transferTarget(false), credits = transferTarget(true);
        const int partner = give >= 0 ? give : credits;
        command_->setCoop(give >= 0, credits >= 0, partner >= 0 ? sideOwnerName(partner) : std::string(), !selectedTransferable().empty());
    }
    if (!net_) {  // (a network game ages its notices in netEvents)
        netNotices_.erase(std::remove_if(netNotices_.begin(), netNotices_.end(), [&](const NetNotice& n) { return n.until < now; }),
                          netNotices_.end());
        while (netNotices_.size() > 8) netNotices_.erase(netNotices_.begin());
        netPings_.erase(std::remove_if(netPings_.begin(), netPings_.end(), [&](const NetPing& p) { return now - p.since > 4000; }),
                        netPings_.end());
    }
}

// After every tick: what the allies gave this player (the model's render-only transfer events).
void Session::coopAfterTick(const game::World& world) {
    for (const game::World::TransferEvent& e : world.transferEvents()) {
        if (e.toSide != playerSide_) continue;
        const std::string who = sideOwnerName(e.fromSide);
        if (e.units > 0) coopNotice(trf("%s gave you %d unit(s)", who.c_str(), e.units), 6000);
        if (e.credits > 0) coopNotice(trf("%s sent you %d credits", who.c_str(), e.credits), 6000);
    }
}

// The notices without a network game (hot-seat): the same place and look as drawNetOverlay's.
void Session::drawCoopNotices(Ui& ui) {
    if (net_ || netNotices_.empty()) return;
    int ow = 0, oh = 0;
    d2k::platform::currentRenderOutputSize(r_, &ow, &oh);
    SDL_Rect vp{};
    SDL_GetRenderViewport(r_, &vp);
    float rsx = 1, rsy = 1;
    SDL_GetRenderScale(r_, &rsx, &rsy);
    SDL_SetRenderViewport(r_, nullptr);
    SDL_SetRenderScale(r_, 1, 1);
    Ui::ModernScope modern(ui, true);
    const float s = std::max(1.0f, Ui::bodyScaleFor(ow, oh));
    float y = oh * 0.60f;
    const float lineH = ui.textHeight(s) + 6 * s;
    const float maxW = std::min(ow * 0.55f, 640 * s);
    for (const NetNotice& n : netNotices_) {
        const std::string t = ui.ellipsize(n.text, maxW - 16 * s, s);
        const SDL_FRect r{12 * s, y, ui.textWidth(t, s) + 16 * s, lineH};
        ui.fill(r, Colour{20, 13, 8, 190});
        ui.fill({r.x, r.y, 3 * s, r.h}, Colour{230, 160, 60, 255});
        ui.text(t, r.x + 9 * s, r.y + 3 * s, Colour{255, 232, 180, 255}, s);
        y += lineH + 3 * s;
    }
    SDL_SetRenderScale(r_, rsx, rsy);
    SDL_SetRenderViewport(r_, &vp);
}

// --- co-op awareness -------------------------------------------------------------------------

SDL_Color Session::sideRgb(int side) const {
    if (!world_ || !data_) return {255, 255, 255, 255};
    const auto& row = data_->colours[std::size_t(render::sideColour(*world_, side))];
    const formats::Rgba c = row[8];
    return {Uint8(c & 0xFF), Uint8((c >> 8) & 0xFF), Uint8((c >> 16) & 0xFF), 255};  // (0xAABBGGRR)
}

// Every frame: this player's placement and camera to the NetSession; the allies' views (or the D2K_DEMO_PARTNER hook).
void Session::updatePartners() {
    partners_.clear();
    if (!world_) return;
    const Uint64 now = SDL_GetTicks();
    if (net_ && net_->session) {
        net::NetSession& ns = *net_->session;
        int ptype = -1, px = 0, py = 0;
        if (placingType_ >= 0 && mouseX_ < viewW_ && mouseY_ >= 0) {
            ptype = placingType_;
            std::tie(px, py) = placementTile(mouseX_, mouseY_);
        }
        float x0 = cam_.x, y0 = cam_.y, x1 = cam_.x + viewW_ / cam_.zoom, y1 = cam_.y + viewH_ / cam_.zoom;
        std::vector<SDL_FPoint> fp;
        if (view3d() && viewFootprint3D(fp) && !fp.empty()) {
            x0 = x1 = fp[0].x;
            y0 = y1 = fp[0].y;
            for (const SDL_FPoint& q : fp) x0 = std::min(x0, q.x), x1 = std::max(x1, q.x), y0 = std::min(y0, q.y), y1 = std::max(y1, q.y);
        }
        ns.setAwareness(ptype, px, py, int(x0), int(y0), int(x1 - x0), int(y1 - y0));
        for (int p = 0; p < int(ns.start().players.size()); ++p) {
            if (!ns.alliedPlayer(p) || ns.leftGame(p)) continue;
            const net::NetSession::PartnerView& v = ns.partnerView(p);
            if (!v.known || now - v.heardMs > 3000) continue;  // (gone quiet: nothing stale on the map; the clocks are SDL_GetTicks)
            Partner pr;
            pr.player = p;
            pr.side = ns.start().sideOf(p);
            pr.name = uiUtf8(ns.playerName(p));
            pr.placeType = v.placeType;
            pr.placeX = v.placeX;
            pr.placeY = v.placeY;
            pr.camX = float(v.camX), pr.camY = float(v.camY), pr.camW = float(v.camW), pr.camH = float(v.camH);
            partners_.push_back(pr);
        }
    }
    // D2K_DEMO_PARTNER=type:tx:ty (screenshots, hot-seat with --mp-teams): an allied human side shows a placement of
    // building `type` at that tile, a camera frame round it and a ping next to it.
    if (const char* demo = std::getenv("D2K_DEMO_PARTNER")) {
        int type = 0, tx = 0, ty = 0;
        if (std::sscanf(demo, "%d:%d:%d", &type, &tx, &ty) == 3)
            for (int s = 0; s < game::kMaxSides; ++s) {
                if (s == playerSide_ || !world_->isHuman(s) || world_->diplomacy(s, playerSide_) != 0) continue;
                Partner pr;
                pr.player = s;
                pr.side = s;
                pr.name = sideOwnerName(s);
                pr.placeType = type;
                pr.placeX = tx;
                pr.placeY = ty;
                pr.camX = (tx - 10) * 32.0f, pr.camY = (ty - 6) * 32.0f, pr.camW = 20 * 32.0f, pr.camH = 12 * 32.0f;
                partners_.push_back(pr);
                if (!demoPinged_) {
                    demoPinged_ = true;
                    netPings_.push_back({(tx + 6) * 32.0f + 16, (ty + 2) * 32.0f + 16, s, now - 600});
                    coopNotice(trf("%s pinged the map", pr.name.c_str()), 5000);
                }
                break;
            }
    }
}

bool Session::coopRadarPoint(float sx, float sy, float& wx, float& wy) const {
    if (!classicUi()) return minimapPoint(sx, sy, wx, wy);
    int ix = 0, iy = 0;
    if (!world_ || !classic_ || !classic_->radarToWorld(sx, sy, *world_, playerSide_, ix, iy)) return false;
    wx = float(ix);
    wy = float(iy);
    return true;
}

// The ping key / Alt+click: a ping at world pixel (wx, wy) for the allies (at most one per second).
void Session::coopPing(float wx, float wy) {
    if (!net_ || !net_->session || !settings_.showPartnerAwareness) return;
    net::NetSession& ns = *net_->session;
    if (!ns.sendPing(int(wx), int(wy))) return;  // (the rate limit)
    netPings_.push_back({wx, wy, ns.localPlayer(), SDL_GetTicks()});
    uiSound("S_CHATMSG");
}

// The allies' placement footprints (map draw; the same projection as drawPlacement).
void Session::drawPartnerPlacements(Ui& ui, const game::World& world) {
    if (!settings_.showPartnerAwareness || partners_.empty() || !data_) return;
    const float camX = classicUi() ? std::floor(cam_.x) : cam_.x, camY = classicUi() ? std::floor(cam_.y) : cam_.y;
    SDL_SetRenderDrawBlendMode(r_, SDL_BLENDMODE_BLEND);
    for (const Partner& p : partners_) {
        if (p.placeType < 0 || p.placeType >= int(data_->templates.bin.buildingCount)) continue;
        std::array<bool, 16> ok{};
        world.canPlaceBuilding(p.side, p.placeType, p.placeX, p.placeY, &ok);
        const auto& bt = data_->templates.bin.buildings[std::size_t(p.placeType)];
        const std::uint32_t mask = bt.specialBehavior == game::building_behaviour::kConcrete ? bt.tilesOccupiedSolid : bt.tilesOccupiedAll;
        const SDL_Color c = sideRgb(p.side);
        float labelX = 0, labelY = 1e9f, minX = 1e9f, maxX = -1e9f;
        bool any = false;
        for (int i = 0; i < 16; ++i) {
            if (!((mask >> i) & 1)) continue;
            const float tx = (p.placeX + i % 4) * 32.0f, ty = (p.placeY + i / 4) * 32.0f;
            if (view3d()) {
                const SDL_FColor tint{c.r / 255.0f, c.g / 255.0f, c.b / 255.0f, 0.35f};
                view3d()->fillGroundRect(tx, ty, tx + 32, ty + 32, ok[i] ? tint : SDL_FColor{0.9f, 0.2f, 0.16f, 0.4f},
                                         SDL_FColor{tint.r, tint.g, tint.b, 0.8f});
                float sx = 0, sy = 0;
                if (view3d()->worldToScreen(tx + 16, ty, 0, sx, sy) && sy < labelY) labelX = sx, labelY = sy, any = true;
                continue;
            }
            const SDL_FRect rc{std::round((tx - camX) * cam_.zoom), std::round((ty - camY) * cam_.zoom), 32 * cam_.zoom, 32 * cam_.zoom};
            if (ok[i]) SDL_SetRenderDrawColor(r_, c.r, c.g, c.b, 85);
            else SDL_SetRenderDrawColor(r_, 230, 50, 40, 100);
            SDL_RenderFillRect(r_, &rc);
            SDL_SetRenderDrawColor(r_, c.r, c.g, c.b, 210);
            SDL_RenderRect(r_, &rc);
            labelY = std::min(labelY, rc.y);
            minX = std::min(minX, rc.x);
            maxX = std::max(maxX, rc.x + rc.w);
            labelX = (minX + maxX) / 2;  // (the footprint's middle)
            any = true;
        }
        if (!any) continue;
        Ui::ModernScope modern(ui, true);
        const float s = std::max(1.0f, Ui::bodyScaleFor(outW_, outH_));
        ui.text(p.name, labelX, labelY - ui.textHeight(s) - 3 * s, Colour{c.r, c.g, c.b, 255}, s, Align::Centre);
    }
}

// Pings on the map: rings growing out of the point, the pinger's name (every graphics mode).
void Session::drawPartnerPings(Ui& ui, const std::function<bool(float, float, float&, float&)>& toScreen, float zoom) {
    if (netPings_.empty()) return;
    Ui::ModernScope modern(ui, true);
    const Uint64 now = SDL_GetTicks();
    const float s = std::max(1.0f, Ui::bodyScaleFor(outW_, outH_));
    constexpr float kLife = 4.0f;
    SDL_SetRenderDrawBlendMode(r_, SDL_BLENDMODE_BLEND);
    for (const NetPing& p : netPings_) {
        float sx = 0, sy = 0;
        if (!toScreen(p.x, p.y, sx, sy)) continue;
        const float t = float(now - p.since) / 1000.0f;
        const SDL_Color base = pingColour(p.player);
        Colour c{base.r, base.g, base.b, 255};
        for (int ring = 0; ring < 3; ++ring) {
            const float phase = std::fmod(t + ring * 0.33f, 1.0f);
            const float rad = (6 + 34 * phase) * std::max(0.6f, zoom);
            c.a = static_cast<Uint8>(220 * (1 - phase) * std::clamp(kLife - t, 0.0f, 1.0f));
            SDL_SetRenderDrawColor(r_, c.r, c.g, c.b, c.a);
            constexpr int kSeg = 40;
            for (float rr : {rad, rad + 1.0f})
                for (int i = 0; i < kSeg; ++i) {
                    const float a0 = 6.2831853f * i / kSeg, a1 = 6.2831853f * (i + 1) / kSeg;
                    SDL_RenderLine(r_, sx + rr * std::cos(a0), sy + rr * std::sin(a0), sx + rr * std::cos(a1), sy + rr * std::sin(a1));
                }
        }
        c.a = static_cast<Uint8>(255 * std::clamp(kLife - t, 0.0f, 1.0f));
        const SDL_FRect dot{sx - 3 * s, sy - 3 * s, 6 * s, 6 * s};
        SDL_SetRenderDrawColor(r_, c.r, c.g, c.b, c.a);
        SDL_RenderFillRect(r_, &dot);
        ui.text(pingName(p.player), sx, sy - 44 * std::max(0.6f, zoom) - ui.textHeight(s), c, s, Align::Centre);
    }
}

// The minimap / radar: the allies' camera frames and pulsing pings.
void Session::drawPartnerMinimap(const std::function<bool(float, float, float&, float&)>& toMinimap, float scale) {
    if (!settings_.showPartnerAwareness) return;
    SDL_SetRenderDrawBlendMode(r_, SDL_BLENDMODE_BLEND);
    for (const Partner& p : partners_) {
        if (p.camW <= 0 || p.camH <= 0) continue;
        float ax = 0, ay = 0, bx = 0, by = 0;
        if (!toMinimap(p.camX, p.camY, ax, ay) || !toMinimap(p.camX + p.camW, p.camY + p.camH, bx, by)) continue;
        const SDL_Color c = sideRgb(p.side);
        SDL_SetRenderDrawColor(r_, c.r, c.g, c.b, 230);
        const SDL_FRect rc{std::min(ax, bx), std::min(ay, by), std::fabs(bx - ax), std::fabs(by - ay)};
        SDL_RenderRect(r_, &rc);
    }
    const Uint64 now = SDL_GetTicks();
    for (const NetPing& p : netPings_) {
        float sx = 0, sy = 0;
        if (!toMinimap(p.x, p.y, sx, sy)) continue;
        const float t = float(now - p.since) / 1000.0f;
        const float phase = std::fmod(t * 1.5f, 1.0f);
        const SDL_Color c = pingColour(p.player);
        SDL_SetRenderDrawColor(r_, c.r, c.g, c.b, Uint8(255 * (1 - phase * 0.7f)));
        const float rad = (3 + 9 * phase) * scale;
        constexpr int kSeg = 24;
        for (float rr : {rad, rad + 1.0f})
            for (int i = 0; i < kSeg; ++i) {
                const float a0 = 6.2831853f * i / kSeg, a1 = 6.2831853f * (i + 1) / kSeg;
                SDL_RenderLine(r_, sx + rr * std::cos(a0), sy + rr * std::sin(a0), sx + rr * std::cos(a1), sy + rr * std::sin(a1));
            }
        SDL_SetRenderDrawColor(r_, 255, 255, 255, 255);
        const float d = std::max(1.0f, 1.5f * scale);
        const SDL_FRect dot{sx - d, sy - d, 2 * d, 2 * d};
        SDL_RenderFillRect(r_, &dot);
    }
}

// A ping's colour / name: the pinger's side colour (network: by player; the demo hook: by side).
SDL_Color Session::pingColour(int player) const {
    if (net_ && net_->session) return sideRgb(net_->session->start().sideOf(player));
    return sideRgb(player);
}

std::string Session::pingName(int player) const {
    if (net_ && net_->session) return uiUtf8(net_->session->playerName(player));
    return sideOwnerName(player);
}

}  // namespace d2k::platform
