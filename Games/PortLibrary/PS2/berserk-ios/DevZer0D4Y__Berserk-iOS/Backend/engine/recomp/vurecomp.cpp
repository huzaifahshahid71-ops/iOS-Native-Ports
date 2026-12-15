#include "vurecomp_gen.hpp"

#include "ps2/os.hpp"
#include "ps2/vu_ops.hpp"

#include <cstdio>
#include <cstring>
#include <filesystem>
#include <set>
#include <fstream>
#include <string>
#include <vector>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <shellapi.h>
#endif

namespace fs = std::filesystem;

int main(int argc, char **argv) {
#ifdef _WIN32
    // argv is in the ANSI code page and loses every character outside it: take the UTF-16 command line and use it as UTF-8
    std::vector<std::string> utf8_args;
    std::vector<char *> utf8_argv;
    int wide_argc = 0;
    if (wchar_t **wide = CommandLineToArgvW(GetCommandLineW(), &wide_argc)) {
        for (int i = 0; i < wide_argc; ++i) utf8_args.push_back(ps2::os::utf8(wide[i]));
        LocalFree(wide);
        for (std::string &a : utf8_args) utf8_argv.push_back(a.data());
        utf8_argv.push_back(nullptr);
        argc = wide_argc;
        argv = utf8_argv.data();
    }
#endif
    // --snapshots <dir>: VU code memory as MPG uploads left it (runtime/src/vif.cpp, PS2_VU_SNAPSHOT), named vu<unit>_<hash>_<start>.bin.
    // Every program that can start in it is compiled: at the upload's start, after each program end (the E bit and its delay slot)
    // and at the entries listed in <dir>/entries.txt (unit address, one per line). A port that must never interpret VU code uses
    // it to compile the game's programs without having reached them in a test run.
    std::string snapshots;
    for (int i = 1; i + 1 < argc; ++i)
        if (std::string(argv[i]) == "--snapshots") {
            snapshots = argv[i + 1];
            for (int k = i; k + 2 < argc; ++k) argv[k] = argv[k + 2];
            argc -= 2;
            break;
        }
    if ((argc != 3 && argc != 5) || (argc == 5 && std::string(argv[3]) != "--vu0-dir") ||
        (argc == 3 && std::string(argv[1]) == "-" && snapshots.empty())) {
        std::fprintf(stderr, "usage: vurecomp <recorded VU1 dir | -> <out dir> [--vu0-dir <recorded VU0 dir>] [--snapshots <dir>]\n");
        return 1;
    }
    const fs::path out_dir = ps2::os::path(argv[2]);
    std::vector<ps2::vurecomp::Input> inputs;
    const auto load = [&](const fs::path &dir, int unit) {
        std::error_code error;
        if (!fs::is_directory(dir, error)) {
            std::fprintf(stderr, "VU%d recording directory is unavailable: %s\n", unit, ps2::os::utf8(dir).c_str());
            return false;
        }
        for (const auto &e : fs::directory_iterator(dir)) {
            if (e.path().extension() != ".bin" || !e.is_regular_file()) continue;
            unsigned long long key = 0;
            unsigned entry = 0;
            int consumed = 0;
            const std::string stem = ps2::os::utf8(e.path().stem());
            const unsigned bytes = unit == 0 ? 4096u : 16384u;
            const bool seeded = stem.starts_with("seed_");
            char seed_id[9] = {};
            const int fields = seeded
                ? std::sscanf(stem.c_str(), "seed_%8[0123456789abcdefABCDEF]_%x%n", seed_id, &entry, &consumed)
                : std::sscanf(stem.c_str(), "%llx_%x%n", &key, &entry, &consumed);
            if (fields != 2 || static_cast<std::size_t>(consumed) != stem.size() || entry >= bytes || (entry & 7u)) {
                std::fprintf(stderr, "VU%d invalid recording name: %s\n", unit, ps2::os::utf8(e.path()).c_str());
                continue;
            }
            ps2::vurecomp::Input in{key, entry, std::vector<std::uint8_t>(bytes), unit};
            std::ifstream f(e.path(), std::ios::binary);
            if (!f.read(reinterpret_cast<char *>(in.code.data()), bytes) || f.peek() != std::ifstream::traits_type::eof()) {
                std::fprintf(stderr, "VU%d recording must contain %u bytes: %s\n", unit, bytes, ps2::os::utf8(e.path()).c_str());
                continue;
            }
            if (seeded) {
                const auto pcs = ps2::vu::reachable(in.code.data(), bytes - 1, entry);
                in.key = ps2::vu::program_key(in.code.data(), pcs, entry);
            }
            inputs.push_back(std::move(in));
        }
        return true;
    };
    if (std::string(argv[1]) != "-" && !load(ps2::os::path(argv[1]), 1)) return 1;
    if (argc == 5 && !load(ps2::os::path(argv[4]), 0)) return 1;
    if (!snapshots.empty()) {
        const fs::path dir = ps2::os::path(snapshots);
        std::vector<std::pair<int, std::uint32_t>> listed;
        if (std::ifstream list(dir / "entries.txt"); list) {
            int unit = 0;
            std::uint32_t entry = 0;
            while (list >> unit >> std::hex >> entry >> std::dec) listed.emplace_back(unit, entry);
        }
        std::set<std::pair<int, std::uint64_t>> seen;
        for (const auto &in : inputs) seen.emplace(in.unit, in.key);
        std::size_t added = 0, rejected = 0;
        std::error_code error;
        for (const auto &e : fs::directory_iterator(dir, error)) {
            if (e.path().extension() != ".bin" || !e.is_regular_file()) continue;
            int unit = -1;
            unsigned long long hash = 0;
            unsigned start = 0;
            if (std::sscanf(ps2::os::utf8(e.path().stem()).c_str(), "vu%d_%llx_%x", &unit, &hash, &start) != 3 || (unit != 0 && unit != 1)) continue;
            const std::uint32_t bytes = unit == 0 ? 4096u : 16384u, mask = bytes - 1u;
            std::vector<std::uint8_t> code(bytes);
            std::ifstream f(e.path(), std::ios::binary);
            if (!f.read(reinterpret_cast<char *>(code.data()), bytes)) continue;
            std::set<std::uint32_t> entries{start & mask & ~7u};
            for (std::uint32_t pc = 0; pc < bytes; pc += 8) {
                std::uint32_t hi;
                std::memcpy(&hi, code.data() + pc + 4, 4);
                if (hi & 0x40000000u) entries.insert((pc + 16u) & mask);
            }
            for (const auto &[u, at] : listed)
                if (u == unit) entries.insert(at & mask & ~7u);
            for (const std::uint32_t entry : entries) {
                const auto pcs = ps2::vu::reachable(code.data(), mask, entry);
                bool ends = false;
                for (const std::uint32_t pc : pcs) {
                    std::uint32_t lo, hi;
                    std::memcpy(&lo, code.data() + pc, 4);
                    std::memcpy(&hi, code.data() + pc + 4, 4);
                    // a program end (E bit), or a routine's return (JR, JALR)
                    ends = ends || (hi & 0x40000000u) || (!(hi & 0x80000000u) && ((lo >> 25) == 0x24u || (lo >> 25) == 0x25u));
                }
                // A program runs to an E bit; a stretch that never reaches one, or nearly fills the memory, is data or stale code.
                if (!ends || pcs.size() * 8u > bytes * 3u / 4u) { ++rejected; continue; }
                const std::uint64_t key = ps2::vu::program_key(code.data(), pcs, entry);
                if (!seen.emplace(unit, key).second) continue;
                inputs.push_back(ps2::vurecomp::Input{key, entry, code, unit});
                ++added;
            }
        }
        std::printf("%zu VU programs from code snapshots (%zu candidate entries rejected)\n", added, rejected);
    }
    const ps2::vurecomp::Result result = ps2::vurecomp::generate_files(std::move(inputs), out_dir, 0);
    std::printf("%zu VU programs, %zu of them jump targets%s\n", result.programs, result.jump_targets, result.skipped ? ", the rest left to the interpreter" : "");
    return 0;
}
