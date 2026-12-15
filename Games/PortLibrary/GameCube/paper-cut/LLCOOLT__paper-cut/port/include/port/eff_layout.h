/* The effects' data layouts for the in-between frames above 60 Hz (docs/FRAME_INTERPOLATION.md, step 3).
 *
 * Each effect file ends with a table written by tools/port/gen_eff_layouts.py from its own structs: for each
 * callback, the size of one element of its data and where its f32 words are (offsetof, so the compiler places
 * them). port/src/aurora/interp_regions_aurora.c blends those words between two game frames and nothing else: a
 * packed colour, a flag or an id is drawn as the game frame has it. An effect with no table isn't blended. */
#pragma once

#include <stddef.h>
#include "driver/effdrv.h"

/* words f32 words from offset, repeated reps times stride bytes apart (an array of structs) */
typedef struct PortEffRun {
    u32 offset;
    u32 words;
    u32 reps;
    u32 stride;
} PortEffRun;

enum {
    PORT_EFF_ELEMS_ONE,   /* the data is one element */
    PORT_EFF_ELEMS_COUNT, /* EffectEntry.count elements (a block of more parts after them) */
    PORT_EFF_ELEMS_BLOCK, /* as many elements as the block holds */
};

typedef struct PortEffLayout {
    EffectCallback callback;
    u32 elemSize;
    u32 elems;             /* PORT_EFF_ELEMS_* */
    const PortEffRun* runs; /* ends with words 0 */
} PortEffLayout;

#define PORT_EFF_WORDS(T, member) ((u32)(sizeof(((T*)0)->member) / sizeof(f32)))
#define PORT_EFF_REPS(T, member, Elem) ((u32)(sizeof(((T*)0)->member) / sizeof(Elem)))

void portEffLayoutRegister(const PortEffLayout* layouts, int count);
const PortEffLayout* portEffLayoutFind(EffectCallback callback);

/* registers a file's table at start-up (port/src/common/eff_layout_pc.c) */
#define PORT_EFF_LAYOUTS(table)                                                                                 \
    __attribute__((constructor)) static void portEffLayoutsInit(void) {                                         \
        portEffLayoutRegister(table, (int)(sizeof(table) / sizeof(table[0])));                                  \
    }
