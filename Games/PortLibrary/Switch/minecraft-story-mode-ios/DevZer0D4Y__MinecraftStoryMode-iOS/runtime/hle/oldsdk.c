// Support for games built with an older SDK (MCSM's, 2018) that run in the Switch's 36-bit address space
// (main.npdm address space type 1: ipc.c g_guest_36bit).
#include "../hle.h"

extern bool g_guest_36bit;

// nn::os::detail::AddressSpaceAllocator(begin, end, guard) - tools/gen.py --hle (hle_symbols.txt).
// The older nnosInitialize builds its two allocators over fixed ranges of the 36-bit layout, 0x8000000-0x1000000000
// and 0x8000000-0x80000000, and maps thread stacks, shared memory and the like at random free pages there. The guest
// window (rt.h) is elsewhere: for a 36-bit game they take the alias region's two halves instead (the 39-bit SDKs map
// such things in the alias region too). Same object as the SDK's: {critical section @0, begin page @8, end page
// (+ guard) @0x10, guard pages @0x18}.
void hle__ZN2nn2os6detail21AddressSpaceAllocatorC1Emmm(Cpu *c) {
    uint64_t self = c->x[0], begin = c->x[1], end = c->x[2], guard = c->x[3];
    if (g_guest_36bit && end <= (1ull << 36)) {
        uint64_t half = ALIAS_SIZE / 2, lo = end > 0x100000000ull ? ALIAS_BASE : ALIAS_BASE + half;
        LOG("[os] address space allocator %llx-%llx -> %llx-%llx\n", (unsigned long long)begin, (unsigned long long)end,
            (unsigned long long)lo, (unsigned long long)(lo + half));
        begin = lo, end = lo + half;
    }
    c->x[0] = self;
    guest_call(c, guest_sym("_ZN2nn2os6detail36InternalCriticalSectionImplByHorizonC1Ev"));
    uint64_t *o = (uint64_t *)(uintptr_t)self;
    uint64_t guard_pages = (guard + 0xFFF) >> 12;
    o[3] = guard_pages;
    o[1] = begin >> 12;
    o[2] = (end >> 12) + guard_pages;
}
void hle__ZN2nn2os6detail21AddressSpaceAllocatorC2Emmm(Cpu *c) { hle__ZN2nn2os6detail21AddressSpaceAllocatorC1Emmm(c); }
