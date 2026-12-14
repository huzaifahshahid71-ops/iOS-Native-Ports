// A sector overlay over the original disc image: a fan patch (translation) applied without changing the player's ISO. A port makes
// one from the patch and the original disc (ports/berserk/mods.py, which describes the format). PS2_DISC_OVERLAY=<file> applies one
// on the desktop (disc.cpp); a port's host calls open_with_overlay itself.
#pragma once

#ifndef _WIN32  // POSIX file reads (pread): macOS, iOS, Linux

#include "ps2/disc.hpp"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fcntl.h>
#include <memory>
#include <string>
#include <sys/stat.h>
#include <unistd.h>
#include <vector>

namespace ps2::disc {

struct OverlayRun {
    std::uint32_t first, count;
    std::uint64_t offset;
};

struct OverlayDisc {
    int iso = -1, overlay = -1;
    std::uint64_t iso_size = 0, target_size = 0;
    std::vector<OverlayRun> runs;
    ~OverlayDisc() {
        if (iso >= 0) ::close(iso);
        if (overlay >= 0) ::close(overlay);
    }
};

inline bool read_exact(int fd, void *out, std::size_t size, std::uint64_t at) {
    auto *bytes = static_cast<std::uint8_t *>(out);
    while (size) {
        const ssize_t got = ::pread(fd, bytes, size, static_cast<off_t>(at));
        if (got <= 0) return false;
        bytes += got;
        size -= static_cast<std::size_t>(got);
        at += static_cast<std::uint64_t>(got);
    }
    return true;
}

inline std::uint64_t fnv_sector(const std::uint8_t *data) {
    std::uint64_t h = 0xCBF29CE484222325ull;
    for (std::size_t i = 0; i < ps2::disc::kSector; ++i) h = (h ^ data[i]) * 0x100000001B3ull;
    return h;
}

inline bool open_with_overlay(const std::string &iso_path, const char *overlay_path, const char *serial, std::string &why) {
    auto disc = std::make_shared<OverlayDisc>();
    disc->iso = ::open(iso_path.c_str(), O_RDONLY);
    disc->overlay = ::open(overlay_path, O_RDONLY);
    struct stat st{};
    if (disc->iso < 0 || ::fstat(disc->iso, &st) != 0) return why = "the ISO could not be opened", false;
    if (disc->overlay < 0) return why = "the overlay file is missing", false;
    disc->iso_size = static_cast<std::uint64_t>(st.st_size);
    char magic[4];
    std::uint32_t version = 0, checks = 0, runs = 0;
    char made_for[16] = {};
    std::uint64_t base_size = 0;
    std::uint64_t at = 0;
    const auto field = [&](void *out, std::size_t size) {
        const bool ok = read_exact(disc->overlay, out, size, at);
        at += size;
        return ok;
    };
    if (!field(magic, 4) || std::memcmp(magic, "BKOV", 4) != 0 || !field(&version, 4) || version != 1)
        return why = "the overlay file is damaged", false;
    if (!field(made_for, 16) || !field(&base_size, 8) || !field(&disc->target_size, 8) || !field(&checks, 4) || !field(&runs, 4))
        return why = "the overlay file is damaged", false;
    if (serial && *serial && std::strncmp(made_for, serial, sizeof made_for) != 0) return why = std::string("the translation is for ") + made_for, false;
    if (disc->iso_size < base_size) return why = "the ISO is shorter than the original disc (an incomplete copy?)", false;
    // Sectors of the original disc the overlay was made against: a different revision or a damaged copy is refused.
    for (std::uint32_t i = 0; i < checks; ++i) {
        std::uint32_t sector = 0, pad = 0;
        std::uint64_t expected = 0;
        if (!field(&sector, 4) || !field(&pad, 4) || !field(&expected, 8)) return why = "the overlay file is damaged", false;
        std::uint8_t data[ps2::disc::kSector];
        if (!read_exact(disc->iso, data, sizeof data, std::uint64_t{sector} * ps2::disc::kSector) || fnv_sector(data) != expected) {
            char text[192];
            std::snprintf(text, sizeof text, sector > 337 ? "the ISO is already a modified copy (sector %u is not the original disc's): it is played as it is"
                                                          : "the ISO differs from the original disc at sector %u", sector);
            return why = text, false;
        }
    }
    disc->runs.resize(runs);
    for (auto &r : disc->runs)
        if (!field(&r.first, 4) || !field(&r.count, 4) || !field(&r.offset, 8)) return why = "the overlay file is damaged", false;
    const std::uint64_t size = std::max(disc->iso_size, disc->target_size);
    const bool opened = open(iso_path, size, [disc](std::uint64_t offset, void *out, std::size_t bytes) -> std::size_t {
        auto *dst = static_cast<std::uint8_t *>(out);
        std::size_t got = 0;
        if (offset < disc->iso_size) {
            const std::size_t base = static_cast<std::size_t>(std::min<std::uint64_t>(bytes, disc->iso_size - offset));
            const ssize_t n = ::pread(disc->iso, dst, base, static_cast<off_t>(offset));
            if (n > 0) got = static_cast<std::size_t>(n);
        }
        if (!bytes) return 0;
        const std::uint64_t first = offset / ps2::disc::kSector, last = (offset + bytes - 1) / ps2::disc::kSector;
        auto it = std::upper_bound(disc->runs.begin(), disc->runs.end(), first,
                                   [](std::uint64_t s, const OverlayRun &r) { return s < r.first; });
        if (it != disc->runs.begin()) --it;
        std::size_t covered = got;
        for (; it != disc->runs.end() && it->first <= last; ++it) {
            const std::uint64_t lo = std::max<std::uint64_t>(first, it->first), hi = std::min<std::uint64_t>(last, it->first + it->count - 1);
            if (lo > hi) continue;
            for (std::uint64_t s = lo; s <= hi; ++s) {
                const std::uint64_t sector_at = s * ps2::disc::kSector;
                const std::uint64_t from = std::max(sector_at, offset), to = std::min(sector_at + ps2::disc::kSector, offset + bytes);
                const std::uint64_t source = it->offset + (s - it->first) * ps2::disc::kSector + (from - sector_at);
                if (!read_exact(disc->overlay, dst + (from - offset), static_cast<std::size_t>(to - from), source)) return got;
                covered = std::max(covered, static_cast<std::size_t>(to - offset));
            }
        }
        return covered;
    });
    if (!opened) return why = "the disc reader refused the overlay", false;
    return true;
}

}

#endif
