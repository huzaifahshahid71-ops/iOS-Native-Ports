/* ARQ completion callbacks, run later as on hardware.
 *
 * On GameCube an ARQ transfer completes in a DMA interrupt some time after
 * ARQPostRequest returns, and the game relies on that: aramMgrToAramAsync
 * links its entry into the list the callback searches only after posting.
 * Both PC backends (port/src/headless/sdk/ar_pc.c, Aurora's AR.cpp) copy at
 * once and call the callback before returning, so the game's calls are routed
 * here (port_prefix.h renames ARQPostRequest): the backend completes the copy,
 * and the game's callback runs at the next portARQPoll, which runs at each
 * retrace and in the game's empty wait loops (PORT_SPIN, include/pc_call.h). */
#undef ARQPostRequest
#include <stdint.h>
#include <dolphin/types.h>
#include <dolphin/arq.h> /* addresses as uintptr_t: Aurora's arq.h has no ARQAddr */
#include <dolphin/ar.h>  /* ARGetSize */
#include <stdio.h>
#include <stdlib.h>
#include "port/platform.h"

#define PENDING_MAX 256

typedef struct Pending {
    ARQRequest* request;
    ARQCallback callback; /* the game's */
    BOOL done;
} Pending;

static Pending sPending[PENDING_MAX];
static u32 sHead, sCount;

static void onComplete(uintptr_t request) {
    u32 i;
    for (i = 0; i < sCount; i++) {
        Pending* p = &sPending[(sHead + i) % PENDING_MAX];
        if ((uintptr_t)p->request == request && !p->done) {
            p->done = TRUE;
            return;
        }
    }
}

/* The ARAM side of a transfer kept inside ARAM: both backends copy whatever length they are given, and a copy
 * running past ARAM's end read or wrote past the host's buffer (#133: aramMgrGarbage's last 32 KB piece, a crash
 * in bmapLoad). Cut to ARAM's end, said once; the game's callback still runs. */
static u32 inAram(u32 type, uintptr_t source, uintptr_t dest, u32 length) {
    static int sSaid;
    const uintptr_t size = ARGetSize();
    const uintptr_t at = type == ARQ_TYPE_MRAM_TO_ARAM ? dest : source;
    u32 fit;
    if (size == 0) {
        return length; /* (no ARAM: the backend copies nothing) */
    }
    fit = at >= size ? 0 : (size - at < length ? (u32)(size - at) : length);
    if (fit != length && !sSaid) {
        sSaid = 1;
        fprintf(stderr, "portARQPostRequest: %s 0x%x bytes at ARAM 0x%x, past its end 0x%x: cut to 0x%x\n",
                type == ARQ_TYPE_MRAM_TO_ARAM ? "to" : "from", (unsigned)length, (unsigned)at, (unsigned)size,
                (unsigned)fit);
    }
    return fit;
}

void portARQPostRequest(ARQRequest* request, u32 owner, u32 type, u32 priority, uintptr_t source, uintptr_t dest,
                        u32 length, ARQCallback callback) {
    Pending* p;
    length = inAram(type, source, dest, length);
    if (callback == NULL) {
        ARQPostRequest(request, owner, type, priority, source, dest, length, NULL);
        return;
    }
    if (sCount == PENDING_MAX) {
        portARQPoll();
        if (sCount == PENDING_MAX) {
            fprintf(stderr, "portARQPostRequest: %u transfers pending\n", (unsigned)sCount);
            abort();
        }
    }
    p = &sPending[(sHead + sCount++) % PENDING_MAX];
    p->request = request;
    p->callback = callback;
    p->done = FALSE;
    ARQPostRequest(request, owner, type, priority, source, dest, length, onComplete);
}

u32 portARQPendingCount(void) {
    return sCount;
}

void portARQPoll(void) {
    /* completed transfers, in posting order; a callback may post more */
    while (sCount > 0 && sPending[sHead].done) {
        Pending p = sPending[sHead];
        sHead = (sHead + 1) % PENDING_MAX;
        sCount--;
        p.request->callback = p.callback;
        p.callback((uintptr_t)p.request);
    }
}
