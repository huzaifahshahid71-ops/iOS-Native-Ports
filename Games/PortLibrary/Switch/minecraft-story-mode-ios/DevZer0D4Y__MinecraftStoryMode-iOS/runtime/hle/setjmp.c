// setjmp / longjmp across recompiled code (MCSM's Lua: luaD_rawrunprotected / luaD_throw).
//
// A guest longjmp goes back to the instruction after a setjmp call, in a function whose host frame is still on the
// host stack - below the frames of everything called since. Jumping there through the dispatcher would land in the
// middle of a function with those frames still live. So tools/gen.py turns each `bl setjmp` into a host _setjmp in the
// calling function's own frame (rt_setjmp_prepare first records the guest registers setjmp saves), and the guest's
// longjmp - a host function here - puts those registers back and _longjmps to it: the host stack unwinds to that
// frame, and the generated code goes on after the call with x0 = the value, as the guest's setjmp would return it.
//
// The records live on the host side, found by the jmp_buf's guest address (a table: jmp_bufs are on guest stacks,
// so the guest's memory can't vouch for anything kept in it - a reused stack slot kept a stale pointer, 2026-11-08).
// An address is one thread's at a time (its stack), so a record is only ever used by the thread that filled it.
#include <setjmp.h>
#include <stdlib.h>
#include <string.h>

#include "../hle.h"

typedef struct {
    jmp_buf host;
    uint64_t x[12];        // x19-x30
    uint64_t sp;
    __uint128_t v[8];      // v8-v15 (d8-d15 are callee-saved; the whole register, as cheap)
} SjRecord;

#define SJ_SLOTS 8192  // (open addressing, power of two; Lua's live pcalls are a few per thread)
static struct { uint64_t addr; SjRecord *rec; } sj_tab[SJ_SLOTS];
static pthread_mutex_t sj_lock = PTHREAD_MUTEX_INITIALIZER;

static SjRecord *sj_find(uint64_t addr, bool create) {
    uint32_t i = (uint32_t)((addr >> 3) * 0x9E3779B97F4A7C15ull >> 51) & (SJ_SLOTS - 1);
    pthread_mutex_lock(&sj_lock);
    for (uint32_t k = 0; k < SJ_SLOTS; k++, i = (i + 1) & (SJ_SLOTS - 1)) {
        if (sj_tab[i].addr == addr) { SjRecord *r = sj_tab[i].rec; pthread_mutex_unlock(&sj_lock); return r; }
        if (!sj_tab[i].addr) {
            SjRecord *r = NULL;
            if (create) {
                r = calloc(1, sizeof *r);
                sj_tab[i].addr = addr, sj_tab[i].rec = r;
            }
            pthread_mutex_unlock(&sj_lock);
            return r;
        }
    }
    pthread_mutex_unlock(&sj_lock);
    FATAL("setjmp: more than %d jmp_bufs\n", SJ_SLOTS);
}

jmp_buf *rt_setjmp_prepare(Cpu *c) {
    SjRecord *r = sj_find(c->x[0], true);
    memcpy(r->x, &c->x[19], sizeof r->x);
    r->sp = c->sp;
    memcpy(r->v, &c->v[8], sizeof r->v);
    return &r->host;
}

static void guest_longjmp(Cpu *c) {
    int val = (int)c->x[1];
    SjRecord *r = sj_find(c->x[0], false);
    if (!r) FATAL("longjmp to a jmp_buf no setjmp filled (%llx)\n", (unsigned long long)c->x[0]);
    memcpy(&c->x[19], r->x, sizeof r->x);
    c->sp = r->sp;
    memcpy(&c->v[8], r->v, sizeof r->v);
    c->x[0] = val ? (uint64_t)val : 1;
    _longjmp(r->host, 1);
}

HLE_FUNC("longjmp", hle_guest_longjmp) { guest_longjmp(c); }
HLE_FUNC("_longjmp", hle_guest_longjmp_) { guest_longjmp(c); }
