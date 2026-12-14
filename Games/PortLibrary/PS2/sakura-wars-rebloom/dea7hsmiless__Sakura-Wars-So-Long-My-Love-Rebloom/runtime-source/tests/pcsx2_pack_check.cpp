// Checks the PCSX2 pack reader against a real pack.
//
//   packcheck <pack-dir>          scan every file: names parse, headers read, pixels decode
//   packcheck --png <name> <out>  write one decoded file as a PNG, to look at it
//
// Build (from the repository root):
//   clang++ -std=c++20 -O2 -Iruntime/src/gs test_pcsx2_pack.cpp runtime/src/gs/pcsx2_pack.cpp -o packcheck
#include "pcsx2_pack.hpp"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <map>
#include <string>
#include <vector>

namespace fs = std::filesystem;
using namespace ps2::gs::pcsx2pack;

namespace {

std::vector<std::uint8_t> read_file(const fs::path &p) {
    std::FILE *f = std::fopen(p.string().c_str(), "rb");
    if (!f) return {};
    std::fseek(f, 0, SEEK_END);
    const long n = std::ftell(f);
    std::fseek(f, 0, SEEK_SET);
    std::vector<std::uint8_t> data(static_cast<std::size_t>(std::max(0L, n)));
    if (!data.empty() && std::fread(data.data(), 1, data.size(), f) != data.size()) data.clear();
    std::fclose(f);
    return data;
}

std::uint32_t crc32_of(const std::uint8_t *d, std::size_t n) {
    static std::uint32_t table[256];
    static bool ready = false;
    if (!ready) {
        for (std::uint32_t i = 0; i < 256; ++i) {
            std::uint32_t c = i;
            for (int k = 0; k < 8; ++k) c = (c & 1u) ? 0xEDB88320u ^ (c >> 1) : c >> 1;
            table[i] = c;
        }
        ready = true;
    }
    std::uint32_t c = 0xFFFFFFFFu;
    for (std::size_t i = 0; i < n; ++i) c = table[(c ^ d[i]) & 0xFFu] ^ (c >> 8);
    return c ^ 0xFFFFFFFFu;
}

void be32(std::vector<std::uint8_t> &o, std::uint32_t v) {
    o.push_back(static_cast<std::uint8_t>(v >> 24));
    o.push_back(static_cast<std::uint8_t>(v >> 16));
    o.push_back(static_cast<std::uint8_t>(v >> 8));
    o.push_back(static_cast<std::uint8_t>(v));
}

void chunk(std::vector<std::uint8_t> &o, const char *type, const std::vector<std::uint8_t> &body) {
    be32(o, static_cast<std::uint32_t>(body.size()));
    const std::size_t from = o.size();
    o.insert(o.end(), type, type + 4);
    o.insert(o.end(), body.begin(), body.end());
    be32(o, crc32_of(o.data() + from, 4 + body.size()));
}

std::uint32_t adler32_of(const std::uint8_t *d, std::size_t n) {
    std::uint32_t a = 1, b = 0;
    for (std::size_t i = 0; i < n; ++i) {
        a = (a + d[i]) % 65521u;
        b = (b + a) % 65521u;
    }
    return (b << 16) | a;
}

std::vector<std::uint8_t> stored_deflate(const std::uint8_t *d, std::size_t n) {
    std::vector<std::uint8_t> o = {0x78, 0x01};
    std::size_t at = 0;
    do {
        const std::size_t take = std::min<std::size_t>(n - at, 65535);
        const bool last = at + take >= n;
        o.push_back(last ? 1 : 0);
        o.push_back(static_cast<std::uint8_t>(take & 0xFF));
        o.push_back(static_cast<std::uint8_t>(take >> 8));
        o.push_back(static_cast<std::uint8_t>(~take & 0xFF));
        o.push_back(static_cast<std::uint8_t>((~take >> 8) & 0xFF));
        o.insert(o.end(), d + at, d + at + take);
        at += take;
    } while (at < n);
    be32(o, adler32_of(d, n));
    return o;
}

bool write_png(const fs::path &path, const Image &img) {
    std::vector<std::uint8_t> raw;
    raw.reserve(static_cast<std::size_t>(img.height) * (1 + static_cast<std::size_t>(img.width) * 4));
    for (std::uint32_t y = 0; y < img.height; ++y) {
        raw.push_back(0);
        raw.insert(raw.end(), img.rgba.begin() + static_cast<std::size_t>(y) * img.width * 4,
                   img.rgba.begin() + static_cast<std::size_t>(y + 1) * img.width * 4);
    }
    std::vector<std::uint8_t> png = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A};
    std::vector<std::uint8_t> ihdr;
    be32(ihdr, img.width);
    be32(ihdr, img.height);
    ihdr.push_back(8);
    ihdr.push_back(6);
    ihdr.push_back(0);
    ihdr.push_back(0);
    ihdr.push_back(0);
    chunk(png, "IHDR", ihdr);
    chunk(png, "IDAT", stored_deflate(raw.data(), raw.size()));
    chunk(png, "IEND", {});
    std::FILE *f = std::fopen(path.string().c_str(), "wb");
    if (!f) return false;
    const bool ok = std::fwrite(png.data(), 1, png.size(), f) == png.size();
    std::fclose(f);
    return ok;
}

int failures = 0;
void check(const std::string &what, bool ok) {
    if (!ok) {
        std::printf("FAIL %s\n", what.c_str());
        ++failures;
    }
}

}  // namespace

int main(int argc, char **argv) {
    if (argc >= 4 && std::strcmp(argv[1], "--one") == 0) {
        const auto data = read_file(argv[2]);
        if (data.empty()) {
            std::printf("cannot read %s\n", argv[2]);
            return 1;
        }
        Image img;
        if (!decode_dds(data.data(), data.size(), img)) {
            std::printf("decode failed (%zu bytes)\n", data.size());
            return 1;
        }
        std::printf("decoded %ux%u\n", img.width, img.height);
        return write_png(argv[3], img) ? 0 : 1;
    }
    if (argc < 2) {
        std::printf("usage: packcheck <pack-dir>\n"
                    "       packcheck --one <file.dds> <out.png>\n");
        return 2;
    }

    const fs::path root = argv[1];
    std::error_code ec;
    if (!fs::is_directory(root, ec)) {
        std::printf("not a directory: %s (%s)\n", root.string().c_str(), ec.message().c_str());
        return 2;
    }
    std::size_t total = 0, parsed = 0, decoded = 0, size_ok = 0;
    std::map<std::string, std::size_t> formats, psms;
    std::map<std::pair<std::uint32_t, std::uint32_t>, std::size_t> declared;
    std::map<std::string, std::size_t> failed_names;
    std::uint64_t bytes = 0;
    std::uint32_t max_mips = 0;

    for (const auto &entry : fs::directory_iterator(root, ec)) {
        if (ec) break;
        if (!entry.is_regular_file(ec)) continue;
        const std::string name = entry.path().filename().string();
        std::string lower = name;
        std::transform(lower.begin(), lower.end(), lower.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        if (lower.size() < 4 || lower.compare(lower.size() - 4, 4, ".dds") != 0) continue;
        ++total;
        bytes += entry.file_size();

        const Name parsed_name = parse_name(name);
        if (!parsed_name.valid) {
            ++failed_names[name.substr(0, 40)];
            check("name parses: " + name, false);
            continue;
        }
        ++parsed;

        char psm_tag[16];
        std::snprintf(psm_tag, sizeof psm_tag, "0x%02X", parsed_name.psm);
        ++psms[psm_tag];
        ++declared[{parsed_name.width(), parsed_name.height()}];

        const auto data = read_file(entry.path());
        if (data.empty()) {
            check("file readable: " + name, false);
            continue;
        }
        const DdsInfo info = read_dds_info(data.data(), data.size());
        if (!info.valid) {
            check("dds header: " + name, false);
            continue;
        }
        ++formats[info.format];
        max_mips = std::max(max_mips, info.mips);

        Image img;
        if (!decode_dds(data.data(), data.size(), img)) {
            check("dds decodes: " + name, false);
            continue;
        }
        ++decoded;

        // The replacement is the console texture at 1x, 2x, 4x or 8x. A region entry is sized by its
        // region instead of 1 << TW, so ask the parsed name for the size that applies.
        const bool ok = img.width % parsed_name.effective_width() == 0 &&
                        img.height % parsed_name.effective_height() == 0 &&
                        img.width / parsed_name.effective_width() ==
                            img.height / parsed_name.effective_height();
        check("size is a whole multiple: " + name, ok);
        if (ok) ++size_ok;
    }

    std::printf("\n=== %s ===\n", root.string().c_str());
    std::printf("files          : %zu\n", total);
    std::printf("names parsed   : %zu\n", parsed);
    std::printf("dds decoded    : %zu\n", decoded);
    std::printf("size multiple  : %zu\n", size_ok);
    std::printf("bytes          : %.2f GB\n", static_cast<double>(bytes) / 1e9);
    std::printf("max mip levels : %u\n", max_mips);

    std::printf("\nformats:");
    for (const auto &[k, v] : formats) std::printf("  %s=%zu", k.c_str(), v);
    std::printf("\npsm    :");
    for (const auto &[k, v] : psms) std::printf("  %s=%zu", k.c_str(), v);
    std::printf("\ndeclared sizes (top 8):\n");
    std::vector<std::pair<std::pair<std::uint32_t, std::uint32_t>, std::size_t>> sorted(declared.begin(), declared.end());
    std::sort(sorted.begin(), sorted.end(), [](const auto &a, const auto &b) { return a.second > b.second; });
    for (std::size_t i = 0; i < sorted.size() && i < 8; ++i)
        std::printf("   %ux%-4u %zu\n", sorted[i].first.first, sorted[i].first.second, sorted[i].second);

    if (!failed_names.empty()) {
        std::printf("\nunparsed names (first 5):\n");
        std::size_t shown = 0;
        for (const auto &[n, count] : failed_names) {
            if (shown++ >= 5) break;
            std::printf("   %s  (x%zu)\n", n.c_str(), count);
        }
    }

    std::printf("\n%s\n", failures ? "FAILED" : "ALL OK");
    return failures ? 1 : 0;
}
