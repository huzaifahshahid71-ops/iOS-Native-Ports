// EvtWord: the type of one script word, which holds a value or a pointer to a string, script or data table.
#pragma once

#include <dolphin/types.h>

/* One script word: scripts store values and pointers (strings, other
 * scripts, data tables) in their words and variables. */
#ifdef TARGET_PC
#include <stdint.h>
typedef intptr_t EvtWord; /* PC port: script words hold pointers */
#ifndef __cplusplus
/* The same widths on every host ABI (LLP64 Windows, LP64 Linux/macOS/Android/iOS): the game's s32/u32 are 32 bits
 * whatever `long` is, and a script word is a pointer's width (a recipe's dish, an item list's address). */
_Static_assert(sizeof(s32) == 4 && sizeof(u32) == 4 && sizeof(s64) == 8, "s32/u32/s64 must be fixed-width");
_Static_assert(sizeof(EvtWord) == sizeof(void*), "a script word must hold a pointer");
#endif
#else
typedef s32 EvtWord;
#endif
