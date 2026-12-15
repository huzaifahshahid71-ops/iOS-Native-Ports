#ifndef OPENBLOOD_ENGINE_TYPES_H
#define OPENBLOOD_ENGINE_TYPES_H

typedef unsigned int uint32;
typedef int int32;
typedef unsigned int endian_uint32;
typedef endian_uint32 endian_REF;
#if defined(OPENBLOOD_TARGET_PS2)
typedef int intptr;
typedef unsigned int uintptr;
#else
typedef __INTPTR_TYPE__ intptr;
typedef __UINTPTR_TYPE__ uintptr;
#endif
typedef uintptr REF;
typedef unsigned char uint8;
typedef char int8;
typedef unsigned short uint16;
typedef signed short int16;
typedef unsigned long long uint64;
typedef signed long long int64;
// The EE's long is 64 bits, and the PS2 headers spell its 64-bit GS and DMA
// words as unsigned long. The PS2 and hosts with a 64-bit long keep exactly
// that type (and so the same mangled names); Windows and wasm32, whose long is
// 32 bits, get a 64-bit type instead.
#if (defined(_WIN32) || defined(__EMSCRIPTEN__)) && !defined(OPENBLOOD_TARGET_PS2)
typedef unsigned long long ee_ulong;
typedef long long ee_long;
#else
typedef unsigned long ee_ulong;
typedef long ee_long;
#endif
typedef unsigned short ZMSG;
typedef uint32 AUDIOREF;
typedef uint32 SREF;
typedef uint32 UTC4CHAR;
typedef uint32 TypeID;
typedef uint32 FILTER;
typedef float endian_float;
typedef short anim;

typedef float V1;
typedef float V2[2];
typedef float V3[3];
typedef float M33[9];

#include "engine/timetype.h"

struct ZAnimVariationHandle {
    ZAnimVariationHandle() : iIndex(-1) {}
    bool IsValid() const { return iIndex >= 0; }
    short iIndex;
};

typedef char check_animvariationhandle_size[(sizeof(ZAnimVariationHandle) == 2) ? 1 : -1];
typedef char check_animvariationhandle_align[(__alignof__(ZAnimVariationHandle) == 2) ? 1 : -1];

#endif
