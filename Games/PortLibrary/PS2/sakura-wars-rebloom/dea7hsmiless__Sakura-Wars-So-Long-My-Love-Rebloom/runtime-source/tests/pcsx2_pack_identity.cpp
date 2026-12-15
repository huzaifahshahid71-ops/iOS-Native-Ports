#include "pcsx2_pack.hpp"
#include <cstdio>
#include <cstdlib>

using namespace ps2::gs::pcsx2pack;
static void require(bool value, const char* message) {
    if (!value) { std::fprintf(stderr, "FAIL: %s\n", message); std::exit(1); }
}
int main() {
    const auto old = parse_name("100050ae854cef6d-cd4328a311862c8e-r400000010000c0-00006213.dds");
    require(old.valid && old.region_width() == 64 && old.region_height() == 64, "existing packed region");
    const auto current = parse_name("100050ae854cef6d-cd4328a311862c8e-r64x64-00006213.dds");
    require(current.valid && current.effective_width() == old.effective_width() &&
            current.effective_height() == old.effective_height(), "current and old region names agree");
    require(!parse_name("100050ae854cef6d-r64x-00006213.dds").valid, "reject incomplete dimensions");
    require(!parse_name("100050ae854cef6d-r0x0-00006213.dds").valid, "reject empty region");
    require(!parse_name("100050ae854cef6d-r64x64-r64x64-00006213.dds").valid, "reject duplicate region");
    const auto r = source_region(256, 256, 2 | (2 << 2), 192 | (255 << 16), 64 | (127 << 16));
    require(r.x == 192 && r.y == 64 && r.width == 64 && r.height == 64, "offset region clamp");
    require(matches(old, 0x13, 256, 256, r, 0xcd4328a311862c8eULL, 0, 0, 0), "correct palette matches");
    require(!matches(old, 0x13, 256, 256, r, 0x1234, 0, 0, 0), "different palette must not match");
    require(!matches(old, 0x13, 256, 256, source_region(256, 256, 0, 0, 0),
                     0xcd4328a311862c8eULL, 0, 0, 0), "region cannot replace a full texture");
    const auto repeat = source_region(256, 256, 3, 63 | (192 << 16), 0);
    require(repeat.x == 192 && repeat.width == 64 && repeat.region_h == 0, "offset region repeat");
    const auto vertical = parse_name("246c521d6e9641e0-r0x448-00002580.dds");
    require(vertical.valid && vertical.region_width() == 0 && vertical.region_height() == 448,
            "one-axis region from actual English-disc dump");
    std::puts("PASS: PCSX2 region grammar, clamp/repeat and palette identity");
}
