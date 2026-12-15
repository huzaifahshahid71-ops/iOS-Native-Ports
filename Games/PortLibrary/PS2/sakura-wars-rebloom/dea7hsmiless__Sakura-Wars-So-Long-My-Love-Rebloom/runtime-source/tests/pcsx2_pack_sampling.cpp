#include "pcsx2_pack.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unordered_map>
using namespace ps2::gs::pcsx2pack;
static void check(bool ok, const char* what) {
    if (!ok) { std::fprintf(stderr, "FAIL %s\n", what); std::exit(1); }
}
static void put(std::vector<unsigned char>& b, unsigned at, unsigned value) {
    std::memcpy(b.data() + at, &value, 4);
}
static std::vector<unsigned char> rgba_dds(unsigned size, unsigned mips) {
    std::vector<unsigned char> b(128 + size * size * 4 + (mips > 1 ? 16 : 0), 0);
    put(b,0,0x20534444); put(b,4,124); put(b,12,size); put(b,16,size);
    put(b,28,mips); put(b,76,32); put(b,80,0x40); put(b,88,32);
    put(b,92,0xff); put(b,96,0xff00); put(b,100,0xff0000); put(b,104,0xff000000);
    for (unsigned i = 0; i < size * size; ++i) {
        b[128 + i * 4] = static_cast<unsigned char>(i);
        b[128 + i * 4 + 3] = 128;
    }
    if (mips > 1) for (unsigned i = 0; i < 4; ++i) {
        b[128 + size * size * 4 + i * 4] = 42;
        b[128 + size * size * 4 + i * 4 + 3] = 128;
    }
    return b;
}
int main() {
    std::unordered_map<std::uint64_t, int> choices{{1,11},{2,22},{3,33},{4,44}};
    prune_choice_cache(choices, std::vector<std::uint64_t>{2,4,5}, 3);
    check(choices.size()==2 && choices.at(2)==22 && choices.at(4)==44 && !choices.count(5),
          "cache rollover retains current batch hits and leaves new requests unresolved");
    choices.emplace(5,55);
    check(choices.at(2)==22 && choices.at(5)==55,"resolving new miss cannot discard existing batch hit");
    auto dds = rgba_dds(4,1);
    std::vector<Image> levels;
    check(decode_mip_chain(dds.data(),dds.size(),levels),"generate mip chain");
    check(levels.size()==3 && levels[1].width==2 && levels[2].width==1,"complete mip dimensions");
    check(levels[1].rgba[0]==3 && levels[2].rgba[0]==8,"generated mip pixels");
    for (const auto& im:levels) for (unsigned i=3;i<im.rgba.size();i+=4)
        check(im.rgba[i]==128,"GS alpha preserved through mip generation");
    dds=rgba_dds(4,2);
    check(decode_mip_chain(dds.data(),dds.size(),levels) && levels[1].rgba[0]==42 &&
          levels[2].rgba[0]==42,"authored mips retained before generating tail");
    dds=rgba_dds(3,1);
    check(decode_mip_chain(dds.data(),dds.size(),levels) && levels[1].rgba[0]==4,
          "odd-size reduction includes last row/column");
    dds.resize(130);
    check(!decode_mip_chain(dds.data(),dds.size(),levels),"truncated DDS rejected");
    // BC2 stores sixteen four-bit alpha samples in the first eight bytes,
    // not a byte per pixel and never in the colour endpoint/index bytes.
    dds.assign(144,0);
    put(dds,0,0x20534444);put(dds,4,124);put(dds,12,4);put(dds,16,4);
    put(dds,76,32);put(dds,80,4);put(dds,84,0x33545844);
    for(unsigned i=0;i<8;++i) dds[128+i]=static_cast<unsigned char>((2*i)|((2*i+1)<<4));
    dds[136]=dds[138]=0;dds[137]=dds[139]=0xf8;
    check(decode_mip_chain(dds.data(),dds.size(),levels),"BC2 alpha ramp decode");
    for(unsigned i=0;i<16;++i)
        check(levels[0].rgba[i*4]==255 && levels[0].rgba[i*4+1]==0 &&
              levels[0].rgba[i*4+2]==0 && levels[0].rgba[i*4+3]==i*17,"BC2 alpha nibble order and expansion");
    // A constant mode-6 BC7 block: RGBA=(254,0,0,128).
    dds.assign(164,0);
    put(dds,0,0x20534444);put(dds,4,124);put(dds,12,4);put(dds,16,4);
    put(dds,76,32);put(dds,80,4);put(dds,84,0x30315844);
    put(dds,128,98);put(dds,132,3);put(dds,140,1);
    unsigned bit=0;
    const auto bits=[&](unsigned value,unsigned count) {
        for(unsigned i=0;i<count;++i,++bit) if(value&(1u<<i)) dds[148+bit/8]|=1u<<(bit%8);
    };
    bits(64,7);
    for(unsigned v:{127u,127u,0u,0u,0u,0u,64u,64u}) bits(v,7);
    bits(0,2);bits(0,3);for(unsigned i=1;i<16;++i) bits(0,4);
    check(decode_mip_chain(dds.data(),dds.size(),levels),"BC7 DX10 decode");
    for(unsigned i=0;i<levels[0].rgba.size();i+=4)
        check(levels[0].rgba[i]==254 && levels[0].rgba[i+1]==0 &&
              levels[0].rgba[i+2]==0 && levels[0].rgba[i+3]==128,"BC7 known block pixels");
    ReplacementArena arena{16};unsigned a=0,b=0;
    check(arena.reserve(12,a)&&a==0,"first allocation");
    check(!arena.reserve(8,b)&&arena.used==12&&arena.reset_pending,"cannot overwrite live allocation");
    check(arena.reserve(4,b)&&b==12,"remaining space stays usable without overlap");
    arena.release(0,12);
    check(arena.reserve(8,a)&&a==0&&b==12,"released range reused without disturbing live range");
    arena.release(a,8);arena.release(b,4);
    check(arena.reserve(16,a)&&a==0,"adjacent free ranges coalesce");
    arena.retired();check(arena.reserve(8,b)&&b==0,"storage reused only after retirement");
    check(!arena.reserve(17,b)&&arena.used==8,"oversized texture cannot corrupt allocation");
    std::puts("PASS: cache rollover, authored/generated mips, GS alpha, BC2 alpha ramp, BC7 fixture and cache retirement");
}
