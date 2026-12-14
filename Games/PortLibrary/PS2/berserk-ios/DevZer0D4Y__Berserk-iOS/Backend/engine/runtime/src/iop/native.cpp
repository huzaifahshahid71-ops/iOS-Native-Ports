#include "native.hpp"

#include "ps2/os.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

#ifdef PS2_IOP_NATIVE
void register_generated_iop();
#endif

namespace ps2::iop::native {

namespace {

// The IOP allocates in steps of 256 bytes, and a module's units are 16 KiB steps from its base: a 256-byte page never holds two units.
constexpr std::uint32_t kPage = 256;
constexpr std::uint32_t kPages = kRamSize / kPage;

struct Mapped {
    const Unit *unit = nullptr;
};

std::vector<const Module *> g_modules;
std::array<const Unit *, kPages> g_pages{};
// A page of a module that was linked without compiled code: its name, for the message when something calls into it.
std::array<std::string, kPages> g_missing;
bool g_registered = false;

void clear_range(std::uint32_t base, std::uint32_t size) {
    const std::uint32_t first = (base & (kRamSize - 1)) / kPage;
    const std::uint32_t last = std::min<std::uint32_t>(kPages, ((base & (kRamSize - 1)) + size + kPage - 1) / kPage);
    for (std::uint32_t p = first; p < last; ++p) {
        g_pages[p] = nullptr;
        g_missing[p].clear();
    }
}

void map_unit(const Unit &u) {
    const std::uint32_t at = u.base & (kRamSize - 1);
    for (std::uint32_t p = at / kPage; p < kPages && p * kPage < at + u.size; ++p) g_pages[p] = &u;
}

void capture(const std::string &name, std::uint32_t base, std::uint32_t size, std::uint32_t text) {
#ifdef PS2APPLE_AOT_PROBE
    static const std::string dir = os::env("PS2_IOP_CAPTURE");
    if (dir.empty()) return;
    std::string safe;
    for (char ch : name) safe += (std::isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-') ? ch : '_';
    if (safe.empty()) safe = "module";
    char file[160];
    std::snprintf(file, sizeof file, "%s@%08X.bin", safe.c_str(), base);
    std::error_code ignored;
    std::filesystem::create_directories(os::path(dir), ignored);
    std::FILE *out = os::open((os::path(dir) / file).string(), "wb");
    if (!out) return;
    const std::uint32_t header[4] = {base, size, text, 0};
    std::fwrite(header, sizeof header, 1, out);
    std::fwrite(ram_ptr(base), 1, size, out);
    std::fclose(out);
    std::fprintf(stderr, "[iop-native] captured %s at 0x%08X (%u bytes, text %u)\n", name.c_str(), base, size, text);
#else
    (void)name, (void)base, (void)size, (void)text;
#endif
}

bool is_stub_pair(std::uint32_t w0, std::uint32_t w1) {
    return ((w0 >> 26) == 2u && w1 == 0u) || ((w0 >> 26) == kHleOpcode && (w1 & 0xFFFF0000u) == 0x24000000u) ||
           (w0 == 0x03E00008u && (w1 & 0xFFFF0000u) == 0x24000000u);
}

}

void register_modules(const Module *const *modules, std::uint32_t count) {
    for (std::uint32_t k = 0; k < count; ++k)
        if (modules[k]) g_modules.push_back(modules[k]);
}

bool active() {
#ifdef PS2_IOP_NATIVE
    return true;
#else
    return false;
#endif
}

std::uint64_t image_hash(std::uint32_t base, std::uint32_t size) {
    const std::uint32_t n = size / 4;
    std::vector<std::uint32_t> words(n);
    for (std::uint32_t i = 0; i < n; ++i) words[i] = ram32(base + 4 * i);
    std::vector<bool> stub(n, false);
    for (std::uint32_t i = 0; i + 5 < n; ++i) {
        if (words[i] != 0x41E00000u) continue;
        for (std::uint32_t j = i + 5; j + 1 < n && is_stub_pair(words[j], words[j + 1]); j += 2) stub[j] = stub[j + 1] = true;
    }
    std::uint64_t h = 0xCBF29CE484222325ull;
    for (std::uint32_t i = 0; i < n; ++i) {
        const std::uint32_t w = stub[i] ? 0u : words[i];
        for (int k = 0; k < 4; ++k) h = (h ^ ((w >> (8 * k)) & 0xFFu)) * 0x100000001B3ull;
    }
    return h;
}

void reset() {
    g_pages.fill(nullptr);
    for (auto &m : g_missing) m.clear();
#ifdef PS2_IOP_NATIVE
    if (!g_registered) {
        g_registered = true;
        register_generated_iop();
        std::fprintf(stderr, "[iop-native] %zu compiled IOP modules\n", g_modules.size());
    }
#endif
}

void module_linked(const std::string &name, std::uint32_t base, std::uint32_t size, std::uint32_t text) {
    capture(name, base, size, text);
    if (!active()) return;
    clear_range(base, size);
    const std::uint64_t hash = image_hash(base, size);
    for (const Module *m : g_modules) {
        if (m->base != base || m->size != size || m->hash != hash) continue;
        for (std::uint32_t k = 0; k < m->count; ++k) map_unit(m->units[k]);
        std::fprintf(stderr, "[iop-native] %s at 0x%08X runs as compiled code (%u units)\n", name.c_str(), base, m->count);
        return;
    }
    std::fprintf(stderr, "[iop-native] no compiled code for %s at 0x%08X (size %u, hash %016llX)\n", name.c_str(), base, size,
                 static_cast<unsigned long long>(hash));
    const std::uint32_t at = base & (kRamSize - 1);
    for (std::uint32_t p = at / kPage; p < kPages && p * kPage < at + std::max<std::uint32_t>(text, 4); ++p) g_missing[p] = name;
}

void native_bad(Cpu &c, std::uint32_t pc, std::uint32_t word) {
    std::fprintf(stderr, "[iop] unknown instruction %08X at 0x%08X (ra 0x%08X)\n", word, pc, c.r[31]);
    kernel::fault("unknown instruction");
}

void native_stub_fault(Cpu &c, std::uint32_t pc, std::uint32_t word) {
    std::fprintf(stderr, "[iop-native] import stub at 0x%08X holds 0x%08X, neither a host call nor a jump (ra 0x%08X)\n", pc, word, c.r[31]);
    kernel::fault("import stub");
}

}

#ifdef PS2_IOP_NATIVE
namespace ps2::iop {

std::uint32_t fetch(std::uint32_t pc) {
    const std::uint32_t p = phys(pc);
    if (p < 0x00800000u) return ram32(p);
    return kernel::fetch_special(pc);
}

// The IOP without an interpreter: compiled module code, and the host functions behind HLE opcode words (kernel stubs).
void execute(Cpu &c, std::int64_t &budget) {
    using namespace native;
    while (budget > 0) {
        const std::uint32_t pc = c.pc;
        const std::uint32_t p = phys(pc);
        if (p >= 0x00800000u || (pc & 3u)) {
            kernel::fetch_special(pc);
            return;
        }
        const std::uint32_t at = p & (kRamSize - 1);
        const std::uint32_t w = ram32(at);
        if ((w >> 26) == kHleOpcode) {
            --budget;
            c.pc = c.r[31];
            c.npc = c.pc + 4;
            c.r[0] = 0;
            call_hle(c, w & 0x03FFFFFFu);
            c.r[0] = 0;
            if (kernel::switch_pending()) return;
            continue;
        }
        const Unit *u = g_pages[at / kPage];
        if (!u || at - (u->base & (kRamSize - 1)) >= u->size) {
            static int lines = 0;
            const std::string &owner = g_missing[at / kPage];
            if (lines++ < 8)
                std::fprintf(stderr, "[iop-native] no compiled code at 0x%08X%s%s (ra 0x%08X): this build has no interpreter\n", pc,
                             owner.empty() ? "" : " in module ", owner.c_str(), c.r[31]);
            kernel::fault("no compiled IOP code");
            return;
        }
        u->function(c, budget);
        if (kernel::switch_pending()) return;
    }
}

}
#endif
