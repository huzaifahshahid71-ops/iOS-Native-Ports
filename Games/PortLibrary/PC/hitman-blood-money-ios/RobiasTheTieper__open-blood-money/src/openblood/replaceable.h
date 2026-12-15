#ifndef OPENBLOOD_REPLACEABLE_H
#define OPENBLOOD_REPLACEABLE_H

// OBM_FN marks a game function that another build may replace with a definition
// of its own, and OBM_VAR a variable. On the PS2 both are empty. Elsewhere the
// definition is weak: a definition of the same name in another file takes its
// place, for calls from this file too, since the compiler can neither inline a
// weak function nor assume what it does.
//
//     OBM_FN void ZScriptC::SchedUpdate() {
//
// OBM_STATIC is static on the PS2 and external elsewhere, for a file-level
// variable that such a replacement uses.

#if defined(OPENBLOOD_TARGET_PS2)
#define OBM_FN
#define OBM_VAR
#define OBM_STATIC static
#else
#define OBM_FN __attribute__((weak))
#define OBM_VAR __attribute__((weak))
#define OBM_STATIC
#endif

#endif
