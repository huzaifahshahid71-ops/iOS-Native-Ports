#pragma once

// Reading a PCSX2 texture pack.
//
// PCSX2 names each replacement
//     <TEX0Hash>-<CLUTHash>-r<region>-<bits>.dds      (current)
//     <TEX0Hash>-<CLUTHash>-<bits>.dds                (older, no region)
//     <TEX0Hash>-<bits>.dds                           (older still, no palette)
// where TEX0Hash and CLUTHash are XXH3-64 values over the console's own graphics memory, `<region>`
// is a packed pair of 16-bit bounds, and `<bits>` packs TEX0's PSM/TW/TH with TEXA's TA0/AEM/TA1.
//
// This file owns the two pieces that need no graphics device: the filename grammar and the image
// decoder. The hashing lives in pcsx2_hash.hpp, because it needs the block layout.
//
// The .dds files are BC1/BC2/BC3/BC7 or supported uncompressed RGBA layouts. Decoding them here keeps the whole
// format inside this project instead of pulling in an image library.

#include <cstdint>
#include <algorithm>
#include <string>
#include <vector>
#include <unordered_set>

namespace ps2::gs::pcsx2pack {

// Trim lookup history before gathering misses, retaining answers for every
// draw in the current batch. Clearing it during resolution loses known hits
// that were not queued as misses and makes those draws fall back for a frame.
template <typename Map>
void prune_choice_cache(Map& choices, const std::vector<std::uint64_t>& active, std::size_t limit = 16384) {
    if (choices.size() <= limit) return;
    const std::unordered_set<std::uint64_t> keep(active.begin(), active.end());
    for (auto it = choices.begin(); it != choices.end();) {
        if (!keep.count(it->first)) it = choices.erase(it); else ++it;
    }
}

// One parsed filename. `valid` is false when the name is not a replacement at all.
struct Name {
    bool valid = false;
    std::uint64_t tex0_hash = 0;
    std::uint64_t clut_hash = 0;      // 0 when the name has no palette field
    bool has_clut = false;
    std::uint64_t region = 0;         // 0 when the name has no region field
    bool has_region = false;
    bool sized_region = false;       // current PCSX2 r<width>x<height> spelling
    std::uint32_t region_w = 0, region_h = 0;

    // <bits>, unpacked.
    std::uint32_t psm = 0;
    std::uint32_t tw = 0, th = 0;
    std::uint32_t ta0 = 0, aem = 0, ta1 = 0;

    // The size the texture had on the console (not the size of the replacement).
    std::uint32_t width() const { return 1u << tw; }
    std::uint32_t height() const { return 1u << th; }

    // A region entry replaces one sub-rectangle of a larger texture, so the size that matters is the
    // region's, not 1 << TW. PCSX2 packs these as four signed 16-bit bounds, low to high.
    std::uint32_t region_width() const;
    std::uint32_t region_height() const;

    // The size a replacement must be a whole multiple of.
    std::uint32_t effective_width() const;
    std::uint32_t effective_height() const;

    bool indexed() const { return psm == 0x13 || psm == 0x14; }
    std::uint32_t palette_entries() const { return psm == 0x14 ? 16u : (psm == 0x13 ? 256u : 0u); }
};

// The rectangle selected by GS region clamp/repeat, in console texels. Zero in
// region_w/region_h means that axis uses the full TEX0 size, as in PCSX2.
struct Region {
    std::uint32_t x = 0, y = 0, width = 0, height = 0;
    std::uint32_t region_w = 0, region_h = 0;
};
Region source_region(std::uint32_t width, std::uint32_t height, std::uint32_t modes,
                     std::uint32_t clamp_u, std::uint32_t clamp_v);
bool matches(const Name& name, std::uint32_t psm, std::uint32_t width, std::uint32_t height,
             const Region& region, std::uint64_t palette_hash, std::uint32_t ta0,
             std::uint32_t aem, std::uint32_t ta1);

// Parses a file name (with or without a directory, any case of .dds).
Name parse_name(const std::string &file_name);

// A decoded image, always RGBA8 so the caller has one layout to deal with.
struct Image {
    std::uint32_t width = 0;
    std::uint32_t height = 0;
    std::vector<std::uint8_t> rgba;   // width * height * 4

    bool empty() const { return width == 0 || height == 0 || rgba.empty(); }
};

// Decodes a .dds file held in memory. Supports DXT1 (BC1), DXT2/3 (BC2), DXT4/5 (BC3) and the
// BC7 DX10 and supported uncompressed RGBA layouts. `mip` > 0 decodes that level when present.
bool decode_dds(const std::uint8_t *data, std::size_t size, Image &out, std::uint32_t mip = 0);
// Preserve supplied DDS levels, then generate any missing levels through 1x1.
bool decode_mip_chain(const std::uint8_t* data, std::size_t size, std::vector<Image>& levels);

// Never wrap live replacement storage. The renderer may reset it only after
// submitting the batches that reference it.
struct ReplacementArena {
    std::uint32_t capacity = 0, used = 0;
    bool reset_pending = false;
    bool initialized = false;
    std::vector<std::pair<std::uint32_t, std::uint32_t>> free;
    bool reserve(std::uint32_t words, std::uint32_t& offset) {
        if (words > capacity) return false;
        if (!initialized) { free = {{0, capacity}}; initialized = true; }
        for (auto it = free.begin(); it != free.end(); ++it) {
            if (it->second < words) continue;
            offset = it->first; it->first += words; it->second -= words;
            if (!it->second) free.erase(it);
            used += words; return true;
        }
        reset_pending = true; return false;
    }
    void release(std::uint32_t offset, std::uint32_t words) {
        free.emplace_back(offset, words); used -= words;
        std::sort(free.begin(), free.end());
        for (unsigned i = 1; i < free.size();) {
            if (free[i-1].first + free[i-1].second == free[i].first) {
                free[i-1].second += free[i].second; free.erase(free.begin() + i);
            } else ++i;
        }
    }
    void retired() { used = 0; reset_pending = false; initialized = false; free.clear(); }
};

// XXH3-64, the hash PCSX2 names its replacements with. Exposed here so the hashing rule can be
// tried against a real pack without a second copy of the algorithm.
std::uint64_t xxh3_64(const void *data, std::size_t size);

// What a .dds header says, without decoding the pixels. Cheap enough to scan a whole pack.
struct DdsInfo {
    bool valid = false;
    std::uint32_t width = 0, height = 0;
    std::uint32_t mips = 0;
    const char *format = "";        // "BC1", "BC2", "BC3", "RGBA8", "BGRA8", or "?"
    bool block_compressed = false;
    std::uint32_t data_offset = 0;  // where the first mip's pixels begin
};
DdsInfo read_dds_info(const std::uint8_t *data, std::size_t size);

}  // namespace ps2::gs::pcsx2pack
