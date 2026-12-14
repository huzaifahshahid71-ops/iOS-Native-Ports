/*
 * What a game's PPU scaffold (runtime/ppu/*.cpp) provides and the runtime
 * library references, for the host harness, which has no game: the PRX
 * loader's function registration, the overlay's language lists, a guest read.
 * None of them is reached by the harness's scenes.
 */
#include <stddef.h>
#include <stdint.h>
#include <string.h>

struct ppu_context;
extern uint8_t* vm_base;

void ppu_register_function(uint64_t addr, void (*fn)(struct ppu_context*)) { (void)addr; (void)fn; }

uint64_t vm_read64(uint64_t a)
{
    uint64_t v;
    memcpy(&v, vm_base + (uint32_t)a, 8);
    return __builtin_bswap64(v);   /* guest memory is big-endian */
}

void ps3_lang_in_use(int kind, char* asked, char* given, size_t n)
{
    (void)kind;
    if (n) { asked[0] = 0; given[0] = 0; }
}

int ps3_lang_available(int kind, char (*out)[24], int max) { (void)kind; (void)out; (void)max; return 0; }
