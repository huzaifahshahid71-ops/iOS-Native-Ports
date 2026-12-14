#ifndef _DOLPHIN_OSFASTCAST_H_
#define _DOLPHIN_OSFASTCAST_H_

#ifdef __cplusplus
extern "C" {
#endif

#define OS_GQR_F32 0x0000
#define OS_GQR_U8  0x0004
#define OS_GQR_U16 0x0005
#define OS_GQR_S8  0x0006
#define OS_GQR_S16 0x0007

#define OS_FASTCAST_U8  2
#define OS_FASTCAST_U16 3
#define OS_FASTCAST_S8  4
#define OS_FASTCAST_S16 5
#ifndef __MWERKS__
extern u32 portGQR5; /* (runtime_pc.c: GQR5 as the game last set it) */
#endif
// clang-format off
static inline void OSInitFastCast(void) {
#ifdef __MWERKS__
  asm
  {
        li      r3, OS_GQR_U8
        oris    r3, r3, OS_GQR_U8
        mtspr   GQR2, r3

        li      r3, OS_GQR_U16
        oris    r3, r3, OS_GQR_U16
        mtspr   GQR3, r3

        li      r3, OS_GQR_S8
        oris    r3, r3, OS_GQR_S8
        mtspr   GQR4, r3

        li      r3, OS_GQR_S16
        oris    r3, r3, OS_GQR_S16
        mtspr   GQR5, r3
  }
#else
  /* GQR5 back to signed 16-bit with scale 0, as the mtspr above: hitdrv and the Maya effects (effdrv) leave
   * their own scale in it, which OSs16tof32 after this call must not keep (Tornado Jump's twister drew as
   * slivers 1/64 its size) */
  portGQR5 = (OS_GQR_S16 << 16) | OS_GQR_S16;
#endif
}
// clang-format off

#ifndef __MWERKS__
/* Portable equivalents of the paired-single quantized loads/stores (GQR
 * scale 0): stores clamp to the integer range and truncate. */
static inline s16 __OSf32tos16(f32 inF) {
    if (inF >= 32767.0f) return 32767;
    if (inF <= -32768.0f) return -32768;
    return (s16)inF;
}

static inline void OSf32tos16(f32* f, s16* out) {
    *out = __OSf32tos16(*f);
}

/* psq_l's dequantization by GQR5's load scale (a signed 6-bit power of two),
 * the register as the game last set it (hwaccess.h HW_SET_GQR5). */
extern u32 portGQR5;
static inline f32 __OSs16tof32(const s16* in) {
    union {
        u32 u;
        f32 f;
    } scale;
    s32 n = (s32)((portGQR5 >> 24) & 0x3F);
    if (n == 0) {
        return (f32)*in;
    }
    if (n & 0x20) {
        n -= 0x40;
    }
    scale.u = (u32)(127 - n) << 23; /* 2^-n, exact */
    return (f32)*in * scale.f;
}

static inline void OSs16tof32(const s16* in, f32* out) {
    *out = __OSs16tof32(in);
}

static inline f32 __OSs8tof32(const s8* in) {
    return (f32)*in;
}

static inline void OSs8tof32(const s8* in, f32* out) {
    *out = __OSs8tof32(in);
}
#else
static inline s16 __OSf32tos16(register f32 inF) {
    u32 tmp;
    register u32* tmpPtr = &tmp;
    register s16 out;
    asm {
        psq_st inF, 0(tmpPtr), 0x1, OS_FASTCAST_S16
        lha out, 0(tmpPtr)
    }
    return out;
}

static inline void OSf32tos16(f32* f, s16* out) {
    *out = __OSf32tos16(*f);
}

static inline f32 __OSs16tof32(register const s16* in) {
    register f32 out;
    asm {
        psq_l out, 0(in), 1, OS_FASTCAST_S16
    }
    return out;
}

static inline void OSs16tof32(const s16* in, f32* out) {
    *out = __OSs16tof32(in);
}

static inline f32 __OSs8tof32(register const s8* in) {
    register f32 out;
    asm {
        psq_l out, 0(in), 1, OS_FASTCAST_S8
    }
    return out;
}

static inline void OSs8tof32(const s8* in, f32* out) {
    *out = __OSs8tof32(in);
}

#endif

#ifdef __cplusplus
}
#endif

#endif // _DOLPHIN_OSFASTCAST