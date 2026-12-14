#include "formats/templates.hpp"

#include "formats/io.hpp"

#include <algorithm>
#include <bit>
#include <stdexcept>
#include <string>
#include <cstring>

namespace d2k::formats {

static_assert(std::endian::native == std::endian::little,
              "Templates.bin is loaded by memcpy and requires a little-endian host");

namespace {

// Mirrors TStructures.compute_image_indexes (D2kEditor): DATA.R16 is laid out as
// technical entries, then unit art, building art, projectiles, animations, icons,
// build-up art and building animations, each sized from the counts in Templates.bin.
void computeImageIndexes(Templates& t) {
    const auto& b = t.bin;
    int index = kNumTechnicalGraphicalEntries;
    t.unitArtFirstFrame.assign(kMaxUnitArt, index);
    for (int i = 0; i < b.unitArtCount && i < kMaxUnitArt; ++i) {
        t.unitArtFirstFrame[i] = index;
        index += b.unitArtAnimationFrames[i] * b.unitArtDirectionFrames[i];
    }
    t.buildingArtFirstFrame.assign(kMaxBuildingArt, index);
    for (int i = 0; i < b.buildingArtCount && i < kMaxBuildingArt; ++i) {
        t.buildingArtFirstFrame[i] = index;
        index += b.buildingArtDirections[i] * 2 + 1;
    }
    t.projectileArtFirstFrame.assign(kMaxWeapons, index);
    for (int i = 0; i < b.projectileArtCount && i < kMaxWeapons; ++i) {
        t.projectileArtFirstFrame[i] = index;
        index += b.projectileArtDirections[i];
    }
    t.animationArtFirstFrame.assign(kMaxExplosions, index);
    for (int i = 0; i < b.animationArtCount && i < static_cast<int>(t.animationArtFrames.size()); ++i) {
        t.animationArtFirstFrame[i] = index;
        index += t.animationArtFrames[i];
    }
    t.firstUnitIconFrame = index;
    index += b.unitCount + kNumEmptyUnitSidebarIcons;
    t.firstBuildingIconFrame = index;
    index += b.buildingCount + 1;
    t.buildupArtFirstFrame.assign(kMaxBuildingTypes, 0);
    for (int i = 0; i < b.buildingCount; ++i) {
        t.buildupArtFirstFrame[i] = index;
        index += b.buildupArtFrames[i];
    }
    t.buildingAnimationFirstFrame.assign(kMaxBuildingTypes, 0);
    for (int i = 0; i < b.buildingCount; ++i) {
        t.buildingAnimationFirstFrame[i] = index;
        index += b.buildingAnimationFrames[i];
    }
}

// Mirrors compute_building_and_unit_house_versions: for each group and house pick the
// template whose OwnerHouse bit matches, falling back to the first of that group.
void computeHouseVersions(Templates& t) {
    const auto& b = t.bin;
    for (int g = 0; g < kMaxUnitTypes; ++g)
        for (int h = 0; h < 8; ++h) {
            t.unitHouseVersion[g][h] = -1;
            for (int i = 0; i < b.unitCount; ++i) {
                if (b.units[i].unitGroup != g) continue;
                if (t.unitHouseVersion[g][h] == -1) t.unitHouseVersion[g][h] = i;
                if (b.units[i].ownerHouse & (1 << h)) t.unitHouseVersion[g][h] = i;
            }
        }
    for (int g = 0; g < kMaxBuildingTypes; ++g)
        for (int h = 0; h < 8; ++h) {
            t.buildingHouseVersion[g][h] = -1;
            for (int i = 0; i < b.buildingCount; ++i) {
                if (b.buildings[i].buildingGroup != g) continue;
                if (t.buildingHouseVersion[g][h] == -1) t.buildingHouseVersion[g][h] = i;
                if (b.buildings[i].ownerHouse & (1 << h)) t.buildingHouseVersion[g][h] = i;
            }
        }
}

// Templates.bin may come from a mod, a community campaign or a multiplayer host (the lobby transfer carries
// CustomCampaignData/.../data/bin): clamp every count to its array and refuse a file whose index fields point outside
// the tables the game indexes with them. All original and community files checked pass unchanged.
void sanitize(Templates& t, bool checkIndexes) {
    auto& b = t.bin;
    const int nExpl = static_cast<int>(t.explosions.size());
    b.unitCount = std::min<std::uint8_t>(b.unitCount, kMaxUnitTypes);
    b.buildingCount = std::min<std::uint8_t>(b.buildingCount, kMaxBuildingTypes);
    b.unitGroupCount = std::min<std::uint8_t>(b.unitGroupCount, kMaxUnitTypes);
    b.buildingGroupCount = std::min<std::uint8_t>(b.buildingGroupCount, kMaxBuildingTypes);
    b.projectileArtCount = std::min<std::uint8_t>(b.projectileArtCount, kMaxWeapons);
    b.explosionCount = static_cast<std::uint8_t>(std::min<int>(b.explosionCount, nExpl));
    // TemplatesBin is packed (the file's exact layout): its int fields can sit at odd addresses, so read them into
    // values before std::clamp (a reference to a misaligned int is undefined behaviour; UBSan, 2026-12-13).
    b.unitArtCount = std::clamp(int{b.unitArtCount}, 0, kMaxUnitArt);
    b.buildingArtCount = std::clamp(int{b.buildingArtCount}, 0, kMaxBuildingArt);
    b.weaponCount = std::clamp(int{b.weaponCount}, 0, kMaxWeapons);
    b.animationArtCount = std::clamp(int{b.animationArtCount}, 0, nExpl);
    // Frame counts feed running sums of DATA.R16 indexes: keep them small enough that no sum overflows.
    constexpr int kMaxFrames = 4096;
    // By index and by value, never a reference (or a reference to the whole array) into the packed struct.
#define D2K_CLAMP_FRAMES(arr) \
    for (std::size_t i = 0; i < sizeof(b.arr) / sizeof(b.arr[0]); ++i) b.arr[i] = std::clamp(int{b.arr[i]}, 0, kMaxFrames)
    D2K_CLAMP_FRAMES(unitArtAnimationFrames);
    D2K_CLAMP_FRAMES(unitArtDirectionFrames);
    D2K_CLAMP_FRAMES(projectileArtDirections);
    D2K_CLAMP_FRAMES(buildingArtDirections);
#undef D2K_CLAMP_FRAMES
    for (auto& v : t.animationArtFrames) v = std::clamp(v, 0, kMaxFrames);
    // Names are read as C strings.
    for (auto& n : b.buildingNames) n[sizeof n - 1] = 0;
    for (auto& n : b.weaponNames) n[sizeof n - 1] = 0;
    for (auto& n : b.explosionNames) n[sizeof n - 1] = 0;
    for (auto& n : b.unitNames) n[sizeof n - 1] = 0;
    for (auto& n : b.unitGroupNames) n[sizeof n - 1] = 0;
    for (auto& n : b.buildingGroupNames) n[sizeof n - 1] = 0;
    if (!checkIndexes) return;

    auto bad = [](const char* what, int i) { throw std::runtime_error("Templates.bin: " + std::string(what) + " out of range in entry " + std::to_string(i)); };
    auto inRange = [](int v, int lo, int hi) { return v >= lo && v < hi; };
    auto weaponOk = [&](int w) { return w == -1 || inRange(w, 0, kMaxWeapons); };
    auto explOk = [&](int e) { return e == -1 || inRange(e, 0, nExpl); };
    auto groupOk = [&](int g) { return g == -1 || inRange(g, 0, kMaxBuildingTypes); };
    for (int i = 0; i < kMaxUnitTypes; ++i) {
        const UnitTemplate& u = b.units[i];
        if (u.unitGroup >= kMaxUnitTypes) bad("unit group", i);
        if (!weaponOk(u.primaryWeapon) || !weaponOk(u.secondaryWeapon)) bad("unit weapon", i);
        if (!explOk(u.deathExplosion) || !explOk(u.muzzleFlashExplosion)) bad("unit explosion", i);
        if (!inRange(u.unitArt, -1, kMaxUnitArt) || !inRange(u.barrelArt, -1, kMaxUnitArt)) bad("unit art", i);
        if (!groupOk(u.prereq1BuildingGroup) || !groupOk(u.prereq2BuildingGroup)) bad("unit prerequisite", i);
    }
    for (int i = 0; i < kMaxBuildingTypes; ++i) {
        const BuildingTemplate& u = b.buildings[i];
        if (u.buildingGroup >= kMaxBuildingTypes) bad("building group", i);
        if (u.buildupArt >= kMaxBuildingTypes || u.buildingAnimation >= kMaxBuildingTypes) bad("building animation", i);
        if (!weaponOk(u.primaryWeapon) || !weaponOk(u.secondaryWeapon)) bad("building weapon", i);
        if (!explOk(u.deathExplosion) || !explOk(u.muzzleFlashExplosion)) bad("building explosion", i);
        if (!inRange(u.buildingArt, -1, kMaxBuildingArt) || !inRange(u.barrelArt, -1, kMaxBuildingArt)) bad("building art", i);
        if (!groupOk(u.prereq1BuildingGroup) || !groupOk(u.prereq2BuildingGroup)) bad("building prerequisite", i);
    }
    for (int i = 0; i < kMaxWeapons; ++i) {
        const WeaponTemplate& w = b.weapons[i];
        if (w.projectileArt >= kMaxWeapons) bad("weapon projectile art", i);
        if (!explOk(w.hitExplosion) || !explOk(w.trailExplosion)) bad("weapon explosion", i);
    }
}

}  // namespace

const UnitTemplate* Templates::unitFor(int group, int house) const {
    if (group < 0 || group >= kMaxUnitTypes || house < 0 || house >= 8) return nullptr;
    const int i = unitHouseVersion[group][house];
    return i < 0 ? nullptr : &bin.units[i];
}

const BuildingTemplate* Templates::buildingFor(int group, int house) const {
    if (group < 0 || group >= kMaxBuildingTypes || house < 0 || house >= 8) return nullptr;
    const int i = buildingHouseVersion[group][house];
    return i < 0 ? nullptr : &bin.buildings[i];
}

Templates parseTemplates(std::span<const std::uint8_t> data) {
    constexpr std::size_t kExtSize =
        (kMaxExplosions - kMaxOrigExplosions) * (sizeof(ExplosionTemplate) + 50 + 4 + 4);
    const bool extended = data.size() == sizeof(TemplatesBin) + kExtSize;
    if (data.size() != sizeof(TemplatesBin) && !extended)
        throw std::runtime_error("Templates.bin: unexpected size " + std::to_string(data.size()));
    Templates t;
    std::memcpy(&t.bin, data.data(), sizeof(TemplatesBin));

    const auto& b = t.bin;
    for (int i = 0; i < kMaxOrigExplosions; ++i) {
        t.explosions.push_back(b.explosions[i]);
        t.explosionNames.emplace_back(b.explosionNames[i], strnlen(b.explosionNames[i], 50));
        t.animationArtFrames.push_back(std::int32_t{b.animationArtFrames[i]});  // by value: packed members
        t.animationArtFlags.push_back(std::uint32_t{b.animationArtFlags[i]});
    }
    if (extended) {
        // Extension block order (D2kEditor load_templates_bin): definitions, names, frames, flags.
        ByteReader rd(data.subspan(sizeof(TemplatesBin)));
        constexpr int n = kMaxExplosions - kMaxOrigExplosions;
        for (int i = 0; i < n; ++i) {
            ExplosionTemplate e;
            std::memcpy(&e, rd.bytes(sizeof e).data(), sizeof e);
            t.explosions.push_back(e);
        }
        for (int i = 0; i < n; ++i) {
            auto s = rd.bytes(50);
            const char* c = reinterpret_cast<const char*>(s.data());
            t.explosionNames.emplace_back(c, strnlen(c, 50));
        }
        for (int i = 0; i < n; ++i) t.animationArtFrames.push_back(rd.i32());
        for (int i = 0; i < n; ++i) t.animationArtFlags.push_back(rd.u32());
    }
    sanitize(t, true);
    computeImageIndexes(t);
    computeHouseVersions(t);
    return t;
}

Templates loadTemplates(const std::string& path) { return parseTemplates(readFile(path)); }

void recomputeDerived(Templates& t) {
    const auto& b = t.bin;
    for (int i = 0; i < kMaxOrigExplosions && i < static_cast<int>(t.explosions.size()); ++i) {
        t.explosions[std::size_t(i)] = b.explosions[i];
        t.explosionNames[std::size_t(i)].assign(b.explosionNames[i], strnlen(b.explosionNames[i], 50));
        t.animationArtFrames[std::size_t(i)] = b.animationArtFrames[i];
        t.animationArtFlags[std::size_t(i)] = b.animationArtFlags[i];
    }
    sanitize(t, false);  // (our own edits of a loaded file: the counts only)
    computeImageIndexes(t);
    computeHouseVersions(t);
}

}  // namespace d2k::formats
