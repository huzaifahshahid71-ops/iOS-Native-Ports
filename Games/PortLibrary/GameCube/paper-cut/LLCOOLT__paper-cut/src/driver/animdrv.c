#include "port_hook.h"
// Animation driver: loads the paper animation files (.bin) and their textures, evaluates the
// keyframes and draws the animation poses of Mario, the partners, NPCs and items. Many helpers here
// are inlined into their callers.
#include "driver/animdrv.h"
#include <dolphin/os/OSFastCast.h>
#include "driver/dispdrv.h"
#include "driver/mapdrv.h"
#include "mario/mariost.h"
#include "memory.h"
#include "system.h"
#include "addr_word.h"

#include <stdio.h>
#ifdef TARGET_PC
#include <stdlib.h> /* malloc: the pose buffer heap grows (testAlloc) */
#include "port/superluigi.h"
#endif

#include <string.h>
#include "driver/camdrv.h"
#include "manager/filemgr.h"
#include "himo.h"
#include "libc_decls.h"
#include "version.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <dolphin/os.h>
#include "sdk/texPalette.h"

#ifdef TARGET_PC
#include "port/anim_pc.h"
#include "port/bedecode.h"
#include "port/luigi.h"
#include "port/flip3d.h"
#include "port/costume.h"
#include "port/emblem.h"
#include "port/toggles.h"
#include "port/paper.h"
#include "port/paper_box.h"
#include "port/remake_3d.h"
#include "port/gxlog.h"
int portPm64ShapeTex(const void* pose, int shapeId, int texCount, const void* boxTex); /* (port/pm64.h) */
static void animBoxTexOf(AnimPoseShapeDraw* draw, PortBoxTex* t);
/* PC port: a loaded model blob starts with a marker and the native root
 * (port/anim_pc.h), where the GameCube code casts the blob itself. Index
 * tables stay big-endian in the blob: ANIM_IDX16 reads the low half of an
 * entry (a pointer to it), ANIM_IDX32 a whole entry. */
#define ANIM_FILE_DATA(blob) portAnimRoot(blob)
#define ANIM_IDX16(p) portBE16(p)
#define ANIM_IDX32(p) portBE32(p)
/* PC port: a draw's texDataIds entry can name no texture (c_kamek_bb/be draw
 * 34 holds -1, on a plane hidden in every animation). Drawn on the GameCube it
 * would read the words before texData / texAnimEntries, and the bindId range
 * check would then fall back to bind 0; the port takes bind 0, the texture's
 * own wrap and an identity texture matrix without the stray reads. */
#define ANIM_TEX_ID_OK(data, id) \
    ((id) >= 0 && (id) < (data)->texDataCount && (u32)(id) < (data)->bufferTexAnimNum)
#include "port/gx_arrays.h"
/* PC port: an array's extent for GXSetArray, keeping its endianness (model
 * arrays in the blob are big-endian, skinned buffers native). */
static void portAnimArrayRange(const void* base, u32 size) {
    if (base == NULL || size == 0) {
        return;
    }
    /* endianness from the disc-data records only: a range left over a freed
     * buffer must not make this one big-endian (the title's curtain) */
    portGXRegisterArrayRange(base, size, !portGXIsDiscData(base));
}
#else
#define ANIM_FILE_DATA(blob) ((AnimationPoseData*)(blob))
#define ANIM_IDX16(p) (*(p))
#define ANIM_IDX32(p) (*(p))
#endif
#ifdef TARGET_PC
/* PC port: twice the GameCube's 1.5 MB, as the pose buffers' node tables hold 8-byte pointers; it also
 * grows (testAlloc) rather than overflow. */
#define TESTHEAP_SIZE (u32)(3 * 1024 * 1024)
#else
#define TESTHEAP_SIZE (u32)(1.5 * 1024 * 1024)
#endif
#define PI 3.14159265358979323846264338327950288419716939937510f

//.data
u8 _vivihimoData[3][0x400] ATTRIBUTE_ALIGN(32) = {
    // G5: target .data is 32-aligned
    0x00,
    0x00,
    0x00,
    0x00,
    0x3F,
    0x4C,
    0xCC,
    0xCD,
    0x3F,
    0x99,
    0x99,
    0x9A,
    0x3F,
    0x4C,
    0xCC,
    0xCD,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x3F,
    0x4C,
    0xCC,
    0xCD,
    0x3F,
    0x33,
    0x33,
    0x33,
    0x3F,
    0x00,
    0x00,
    0x00,
    0x3F,
    0x33,
    0x33,
    0x33,
    0x3E,
    0xCC,
    0xCC,
    0xCD,
    0x3F,
    0x33,
    0x33,
    0x33,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x3E,
    0x4C,
    0xCC,
    0xCD,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x3E,
    0x4C,
    0xCC,
    0xCD,
    0x3F,
    0x4C,
    0xCC,
    0xCD,
    0x00,
    0x00,
    0x00,
    0x00,
    0x3F,
    0x4C,
    0xCC,
    0xCD,
    0x00,
    0x00,
    0x00,
    0x00,
    0x3F,
    0x4C,
    0xCC,
    0xCD,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x3F,
    0x4C,
    0xCC,
    0xCD,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x3F,
    0x4C,
    0xCC,
    0xCD,
    0x00,
    0x00,
    0x00,
    0x00,
    0x3F,
    0x4C,
    0xCC,
    0xCD,
    0x00,
    0x00,
    0x00,
    0x00,
    0x3F,
    0x4C,
    0xCC,
    0xCD,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x3F,
    0x4C,
    0xCC,
    0xCD,
    0x3F,
    0x66,
    0x66,
    0x66,
    0x3F,
    0x33,
    0x33,
    0x33,
    0x3F,
    0x19,
    0x99,
    0x9A,
    0x3F,
    0x33,
    0x33,
    0x33,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
    0x3F,
    0x80,
    0x00,
    0x00,
};

#if VERSION <= VERSION_DEMO_JP
// the demo's -sdata 8 puts these in .data, ahead of the chain table
s32 vivihimoTailGroupNo[4] ATTRIBUTE_ALIGN(32) = {0, 2, -1, -1}; // G5: target .sdata is 32-aligned
/**
 * Vivian's hair (himo) swing data for each type:
 * entry 0 none, 1-3 the three blocks of _vivihimoData (two floats per animation),
 * filled from a/vivian.bin when the driver starts.
 */
void* vivihimoData[4] = {
    NULL,
    _vivihimoData[0],
    _vivihimoData[1],
    _vivihimoData[2],
};
#endif

/**
 * The Smorg's 47 body chains as pairs of model joints: the Tattle Log picture and the ending's Smorg scene
 * spread its swarm of small pieces along the line between each pair.
 */
const s32 g_moamoa_chain_max = 0x2F;
MoaChain g_moamoa_chain_tbl[47] = {
    { "joint_00", "jointdai1_A01" },
    { "jointdai1_A01", "jointdai1_A02" },
    { "jointdai1_A02", "jointdai1_A03" },
    { "jointdai1_A03", "jointdai1_A04" },
    { "jointdai1_A04", "jointdai1_A05" },
    { "joint_00", "jointdai1_B01" },
    { "jointdai1_B01", "jointdai1_B02" },
    { "jointdai1_B02", "jointdai1_B03" },
    { "jointdai1_B03", "jointdai1_B04" },
    { "jointdai1_B04", "jointdai1_B05" },
    { "joint_00", "jointdai1_C01" },
    { "jointdai1_C01", "jointdai1_C02" },
    { "jointdai1_C02", "jointdai1_C03" },
    { "jointdai1_C03", "jointdai1_C04" },
    { "jointdai1_C04", "jointdai1_C05" },
    { "joint_00", "jointdai2_01" },
    { "jointdai2_01", "jointdai2_02" },
    { "jointdai2_02", "jointdai2_03" },
    { "jointdai2_03", "jointdai2_04" },
    { "jointdai2_04", "jointdai2_05" },
    { "jointdai2_05", "jointdai2_06" },
    { "jointdai2_06", "jointdai2_07" },
    { "jointdai2_07", "jointdai2_upper01" },
    { "jointdai2_upper01", "jointdai2_upper02" },
    { "jointdai2_upper02", "jointdai2_upper03" },
    { "jointdai2_upper03", "jointdai2_upper04" },
    { "jointdai2_07", "jointdai2_lower01" },
    { "jointdai2_lower01", "jointdai2_lower02" },
    { "jointdai2_lower02", "jointdai2_lower03" },
    { "jointdai2_lower03", "jointdai2_lower04" },
    { "joint_00", "jointasi_A01" },
    { "jointasi_A01", "jointasi_A02" },
    { "jointasi_A02", "jointasi_A03" },
    { "jointasi_A03", "jointasi_A04" },
    { "joint_00", "jointasi_B01" },
    { "jointasi_B01", "jointasi_B02" },
    { "jointasi_B02", "jointasi_B03" },
    { "jointasi_B03", "jointasi_B04" },
    { "joint_00", "jointasi_C01" },
    { "jointasi_C01", "jointasi_C02" },
    { "jointasi_C02", "jointasi_C03" },
    { "jointasi_C03", "jointasi_C04" },
    { "joint_00", "jointasi_D01" },
    { "jointasi_D01", "jointasi_D02" },
    { "jointasi_D02", "jointasi_D03" },
    { "jointasi_D03", "jointasi_D04" },
    { "joint_00", "joint_core" },
};

//.bss
#ifdef TARGET_PC
/* PC port: the model matrix stack, one a level of a pose's group tree. The game's 32 is as deep as its own models
 * go; Super Paper Mario's are deeper (Fracktail, a/e_zun_all: a chain of body segments, each its last's child, over
 * 32 deep), and the levels past 32 were written over the work after the stack (wp's pose pointers): a crash reading
 * 0xffffffffffffffff in dispProc as Fracktail came into view at 16:9 (L idea #59's first fight). A tree deeper than
 * this still is drawn only to this depth (animTooDeep) */
#define ANIM_MTX_STACK 256
#else
#define ANIM_MTX_STACK 32
#endif
#if VERSION <= VERSION_DEMO_JP
// the demo defines these before animPoseDrawMtx, so its local static mtx is emitted first in .bss (target order mtx, g_modeling_mtx_stack, work, tanfTbl)
f32 tanfTbl[0xB2];
AnimationWork work;
Mtx g_modeling_mtx_stack[ANIM_MTX_STACK];
#else
extern Mtx g_modeling_mtx_stack[ANIM_MTX_STACK];
extern AnimationWork work;
extern f32 tanfTbl[0xB2];
#endif


#ifdef TARGET_PC
extern Vec blurPos[8];
/**
 * tanfTbl[deg + 0x59] for a node delta's out-tangent. The table holds tan(-89..88 degrees), one short of the
 * +-89 the anim files clamp to, and only the in-tangent is range-checked: Mario's hammer swings M_H_1R/2R/4R/5R/
 * 7R/8R (a_mario_r/lr/wr/wlr, one delta each) and Jabble's PM_J_1F/3A carry an out-tangent of 89 on every disc.
 * On the console tanfTbl[178] is the next .bss object, blurPos (mario.c), so the swing used Mario's blur-trail
 * x as the tangent; read the same word here. Nothing on disc goes further; anything else clamps to the table.
 */
static inline f32 animOutTangent(s32 idx) {
    if (idx >= 0xB2 && idx < 0xB2 + (s32)(sizeof(blurPos) / sizeof(blurPos[0]) * 3)) {
        return ((f32*)blurPos)[idx - 0xB2];
    }
    return tanfTbl[idx < 0 ? 0 : idx >= 0xB2 ? 0xB2 - 1 : idx];
}
#define ANIM_OUT_TANGENT(idx) animOutTangent(idx)
#else
#define ANIM_OUT_TANGENT(idx) tanfTbl[idx]
#endif

//.sdata
#if VERSION >= VERSION_JP
s32 vivihimoTailGroupNo[4] ATTRIBUTE_ALIGN(32) = {0, 2, -1, -1}; // G5: target .sdata is 32-aligned
/**
 * Vivian's hair (himo) swing data for each type:
 * entry 0 none, 1-3 the three blocks of _vivihimoData (two floats per animation),
 * filled from a/vivian.bin when the driver starts.
 */
void* vivihimoData[4] = {
    NULL,
    _vivihimoData[0],
    _vivihimoData[1],
    _vivihimoData[2],
};
#endif
/** Points at the animation driver's work (files, textures, pose pool, scratch buffers). */
static AnimationWork* wp = &work;

#ifdef TARGET_PC
#include "port/platform.h"
/* PC port: a pose id that isn't a loaded pose (animPoseEntry's -2 for a missing file, a released pose, out of
 * range) is skipped by the functions that take one, said once per function ("[anim] ... skipped"), instead of
 * reading or writing past the pose pool. The game's own data never asks for one; a port script might. */
static int portAnimPoseBad(s32 poseId, const char* fn, const void* caller) {
    static const char* sSaid[32];
    static int sSaidCount;
    char name[160];
    int i;
    if (poseId >= 0 && poseId < wp->totalPoses && (wp->poses[poseId].flags & ANIM_POSE_FLAG_USED)) {
        return 0;
    }
    for (i = 0; i < sSaidCount; i++) {
        if (sSaid[i] == fn) {
            return 1;
        }
    }
    if (sSaidCount < 32) {
        sSaid[sSaidCount++] = fn;
    }
    printf("[anim] %s skipped: pose %d not loaded (from %s)\n", fn, (int)poseId,
           portSymbolName(caller, name, sizeof(name)));
    fflush(stdout);
    return 1;
}
#define PORT_POSE_GUARD(poseId, ret)                                                \
    if (portAnimPoseBad((poseId), __func__, __builtin_return_address(0))) { \
        return ret;                                                                 \
    }
/* an animation name the model hasn't: its first animation, as the game does, said once per name */
static void portAnimNameMissing(const AnimationPoseData* data, const char* name) {
    static char sSaid[32][64];
    static int sSaidCount;
    char key[64];
    int i;
    snprintf(key, sizeof(key), "%.31s/%.31s", data->fileName, name);
    for (i = 0; i < sSaidCount; i++) {
        if (strcmp(sSaid[i], key) == 0) {
            return;
        }
    }
    if (sSaidCount < 32) {
        snprintf(sSaid[sSaidCount++], sizeof(sSaid[0]), "%s", key);
    }
    printf("[anim] pose name not found: '%s' in '%s' (its first animation instead)\n", name, data->fileName);
    fflush(stdout);
}
/* A pool of animPoseEntry's full (poses, files or textures): no pose (-1), said each time, instead of the
 * GameCube's write through NULL (GitHub #83: the second screen's menu's own pool, leaked full, crashed
 * winPartyInit). Every port caller already takes a negative id as "no model" (PORT_POSE_GUARD skips the rest). */
static void portAnimPoolFull(const char* pool, const char* animName, const void* caller) {
    char name[160];
    printf("[anim] pool full: no %s for '%s' (from %s)\n", pool, animName, portSymbolName(caller, name, sizeof(name)));
    fflush(stdout);
}
#else
#define PORT_POSE_GUARD(poseId, ret)
#endif

//.sbss
Mtx* g_modeling_mtx;
s32 g_modeling_mtx_lv;

#ifdef TARGET_PC
/* a group tree deeper than the matrix stack: drawn to its depth, said once a run for each model */
static int animTooDeep(void) {
    static const AnimationPoseData* sSaid[16];
    static int sSaidCount;
    const AnimationPoseData* data = wp->curPoseData;
    int i;
    if (g_modeling_mtx_lv < ANIM_MTX_STACK - 1) {
        return 0;
    }
    for (i = 0; i < sSaidCount && sSaid[i] != data; i++) {
    }
    if (i == sSaidCount && sSaidCount < 16) {
        sSaid[sSaidCount++] = data;
        printf("[anim] %s: its group tree is deeper than %d levels: drawn to that depth\n",
               data != NULL ? data->fileName : "?", ANIM_MTX_STACK);
        fflush(stdout);
    }
    return 1;
}
#endif

// local declarations
void animPoseRefresh(void);
static void animPaperPoseDisp(CameraId camId, void* param);
static void animPaperPoseDispSub(s32 unused, AnimationPose* pose);
static void renderProc(s32 shapeId, s32 unused);
static void pushGXModelMtx_JointNode__(AnimPoseNode* node, f32 sx, f32 sy, f32 sz);
static void pushGXModelMtx_TransformNode__(AnimPoseNode* node);
static void evalProc(s32 parentId, s32 groupId);

/** Returns the animation driver's work (files, textures, pose pool, scratch buffers). */
AnimationWork* animGetPtr(void) {
    return wp;
}

/**
 * Current time in milliseconds on the battle render clock (globalTime TRUE) or the field one;
 * pose timing runs on it, so field poses pause while a battle runs.
 */
OSTime animTimeGetTime(BOOL globalTime) {
    if (globalTime == FALSE) {
        return OSTicksToMilliseconds(gp->renderFieldTime);
    }
    return OSTicksToMilliseconds(gp->renderTime);
}

/** Allocates the 1.5 MB per-frame vertex heap on first use and rewinds it. */
static void initTestHeap(void) {
    if (!wp->testHeap) { // allocate 1.5MiB test heap
        wp->testHeap = __memAlloc(HEAP_DEFAULT, TESTHEAP_SIZE);
    }
    wp->testAlloc = wp->testHeap;
}

#ifdef TARGET_PC
/* PC port: the GameCube's testAlloc, on running past the heap's end, rebuilt every live pose's buffers
 * (animPoseRefresh) and tried again, from inside that rebuild too: when the live poses needed more than
 * the whole heap (a crowded scene: Sir Grodus and his summons, the Shadow Queen's hands, the ending's
 * crowds), it recursed until the stack overflowed and the game crashed. Here a rebuild that doesn't fit
 * only marks the heap short; animPoseRefresh then doubles it and builds again. */
/* the grown heaps and their sizes (the game's work and the second screen's each have one; a heap not listed
 * is a first one, TESTHEAP_SIZE from the game heap) */
static struct {
    void* heap;
    u32 size;
} sGrownHeaps[4];
static BOOL sTestHeapRefreshing, sTestHeapShort;

static u32 testHeapSize(void) {
    int i;
    for (i = 0; i < 4; i++) {
        if (sGrownHeaps[i].heap != NULL && sGrownHeaps[i].heap == wp->testHeap) {
            return sGrownHeaps[i].size;
        }
    }
    return TESTHEAP_SIZE;
}

static void growTestHeap(void) {
    const u32 size = testHeapSize() * 2;
    u8* grown;
    int i, slot = -1;
    for (i = 0; i < 4; i++) {
        if (sGrownHeaps[i].heap == wp->testHeap || (slot < 0 && sGrownHeaps[i].heap == NULL)) {
            slot = i;
        }
    }
    if (slot < 0 || (grown = (u8*)malloc(size)) == NULL) {
        return;
    }
    printf("[anim] pose buffer heap grown to %u KB\n", (unsigned)(size / 1024));
    fflush(stdout);
    if (sGrownHeaps[slot].heap == wp->testHeap) {
        free(wp->testHeap); /* a grown one: every pose's buffers are rebuilt in the new one next */
    }
    sGrownHeaps[slot].heap = grown;
    sGrownHeaps[slot].size = size;
    wp->testHeap = grown;
    wp->testAlloc = grown;
}

static void* testAlloc(u32 size) {
    void* alloc;
    if (size & 31) {
        size += 32 - (size & 31);
    }
    if (wp->testAlloc + size >= (u8*)wp->testHeap + testHeapSize()) {
        if (sTestHeapRefreshing) {
            sTestHeapShort = TRUE; /* animPoseRefresh grows the heap and builds again */
            return wp->testHeap;
        }
        animPoseRefresh();
        if (wp->testAlloc + size >= (u8*)wp->testHeap + testHeapSize()) {
            growTestHeap();
            animPoseRefresh();
        }
    }
    alloc = wp->testAlloc;
    wp->testAlloc += size;
    return alloc;
}
#else
/** heavily inlined */
static void* testAlloc(u32 size) {
    void* alloc = wp->testAlloc;

    if (size & 31) {
        size += 32 - (size & 31);
    }
    wp->testAlloc += size;
    if (wp->testAlloc >= (u8*)wp->testHeap + TESTHEAP_SIZE) { // need to allocate more
        animPoseRefresh();
        alloc = testAlloc(size);
    }
    return alloc;
}
#endif

#ifndef TARGET_PC /* PC port: the host libc declares these */
int printf(const char*, ...);
#endif
void _animPoseDrawMtx(AnimationPose* pose, Mtx matrix, s32 xluMode, f32 rotY, f32 scale);
static void animPose_AllocBuffer(AnimationPose* pose);
/* PC port: another player's character drawn beside this player's own (port/include/port/cosmetics.h): its
 * textures are copies in that player's colours while one is worn; the texture's own texels otherwise. */
#if defined(TARGET_PC) && defined(TTYD_BACKEND_AURORA)
const void* portCosmeticsWornTex(const void* data);
#define ANIM_TEX_DATA(p) ((void*)portCosmeticsWornTex(p))
/* (and a map edit's blue pipe's texture: port/include/port/map_edits.h) */
void portMapEditsTintPose(const void* pose);
const void* portMapEditsTintTex(const void* data, int width, int height, int fmt);
/* (and a guard's rating's letters: the guards' copies, port/include/port/remake_icons.h) */
const void* portRemakeGuardTex(const void* data, int width, int height, int fmt);
#define ANIM_TEX_TINT(h)                                                                                               \
    ((void*)portRemakeGuardTex(portMapEditsTintTex(ANIM_TEX_DATA((h)->data), (h)->width, (h)->height, (h)->format),  \
                               (h)->width, (h)->height, (h)->format))
#else
#define ANIM_TEX_DATA(p) (p)
#define ANIM_TEX_TINT(h) ((h)->data)
#endif
#ifdef TARGET_PC
/* PC port: a model texture's object kept from one draw to the next. Each GXInitTexObj makes a new object, and Aurora
 * finds a new object's picture by hashing every byte of it (its mips too), then keeps the object for 600 frames:
 * Star Haven's bosses, Sticker Star's and Super Paper Mario's models, carry textures of up to 4 MiB, bound for each
 * of their up to 160 shapes, and with all of them there Aurora's GX thread spent 62% of its time hashing the same
 * pictures again (28-70 ms a frame, the perf_tik_hv_bosses row). The same object for the same texture finds Aurora's
 * object cache at once, as a map's textures do. Only a texture straight from its loaded file (no worn, tinted or
 * guard copy: those can change in place), and all are dropped when a texture file comes or goes, those in memory
 * freed or moved with it (portAnimTexKeptDrop, portAnimTexKeptForget), so a new picture at an old one's address is
 * hashed anew.
 * Every size is kept, in a table big enough for a room full of bosses: it held only textures of 32 KB and up, in
 * 256 places of which a texture could take 4, and with the bosses spread over the whole room (12-05, 12-06) more
 * of them were drawn at once while Mario walked past than it held: a texture pushed out by another was made anew,
 * and hashed whole, on each draw (2-4 MiB at a time), while every small texture drawn made one more of Aurora's
 * objects (a frame's thousands of shapes, kept 600 frames each and walked every frame). */
#define ANIM_TEX_KEEP_BITS 11
#define ANIM_TEX_KEEP (1u << ANIM_TEX_KEEP_BITS)
#define ANIM_TEX_KEEP_WAYS 8u
typedef struct AnimTexKept {
    const TEXHeader* hdr;
    const void* data;
    u32 gen;
    u32 used; /* (sAnimTexKeptTick when last found or kept: the least recent one makes way) */
    u16 width, height;
    u32 format;
    s32 wrapS, wrapT;
    s32 minFilter, magFilter;
    f32 lodBias;
    u8 edgeLOD, minLOD, maxLOD;
    GXTexObj obj;
} AnimTexKept;
static AnimTexKept sAnimTexKept[ANIM_TEX_KEEP];
static u32 sAnimTexKeptGen = 1;
static u32 sAnimTexKeptTick;
/* the kept textures' texels all lie in [lo, hi) (since the last drop): a free elsewhere looks at none of them */
static uintptr_t sAnimTexKeptLo = ~(uintptr_t)0, sAnimTexKeptHi;
/* tests ($TTYD_ANIM_TEX_STATS=1): every 5 s, the objects found, made and pushed out, and the drops */
static int sAnimTexStats = -1;
static u32 sAnimTexFound, sAnimTexMade, sAnimTexPushed, sAnimTexDrops;
static OSTime sAnimTexStatsAt;

void portAnimTexKeptDrop(void) {
    sAnimTexKeptGen++;
    sAnimTexKeptLo = ~(uintptr_t)0;
    sAnimTexKeptHi = 0;
    sAnimTexDrops++;
}

void portAnimTexKeptForget(const void* lo, const void* hi) {
    u32 i;
    if ((uintptr_t)lo >= sAnimTexKeptHi || (uintptr_t)hi <= sAnimTexKeptLo) {
        return;
    }
    for (i = 0; i < ANIM_TEX_KEEP; i++) {
        AnimTexKept* k = &sAnimTexKept[i];
        if (k->gen == sAnimTexKeptGen && (const u8*)k->data < (const u8*)hi &&
            (const u8*)k->data + (u32)k->width * k->height * 4u > (const u8*)lo) { /* (4 a texel: every format's most) */
            k->gen = 0;
        }
    }
}

static BOOL animTexKeptSame(const AnimTexKept* k, const TEXHeader* hdr, const void* data, s32 wrapS, s32 wrapT) {
    return k->gen == sAnimTexKeptGen && k->hdr == hdr && k->data == data && k->width == hdr->width &&
           k->height == hdr->height && k->format == hdr->format && k->wrapS == wrapS && k->wrapT == wrapT &&
           k->minFilter == (s32)hdr->minFilter && k->magFilter == (s32)hdr->magFilter && k->lodBias == hdr->LODBias &&
           k->edgeLOD == hdr->edgeLODEnable && k->minLOD == hdr->minLOD && k->maxLOD == hdr->maxLOD;
}

static void animTexStatsTick(void) {
    OSTime now;
    if (sAnimTexStats < 0) {
        sAnimTexStats = getenv("TTYD_ANIM_TEX_STATS") != NULL;
    }
    if (!sAnimTexStats) {
        return;
    }
    now = OSGetTime();
    if (sAnimTexStatsAt == 0) {
        sAnimTexStatsAt = now;
    } else if (OSTicksToMilliseconds(now - sAnimTexStatsAt) >= 5000) {
        printf("[anim] model textures' objects in 5 s: %u found kept, %u made, %u pushed out, %u drops\n",
               (unsigned)sAnimTexFound, (unsigned)sAnimTexMade, (unsigned)sAnimTexPushed, (unsigned)sAnimTexDrops);
        fflush(stdout);
        sAnimTexFound = sAnimTexMade = sAnimTexPushed = sAnimTexDrops = 0;
        sAnimTexStatsAt = now;
    }
}

/* obj just made for hdr's texture at data (wrapS, wrapT): the one kept for it in its place (the same object as the
 * last draw's), else this one kept */
static void animTexObjKeep(GXTexObj* obj, const TEXHeader* hdr, const void* data, s32 wrapS, s32 wrapT) {
    u32 at, i;
    AnimTexKept* k;
    AnimTexKept* way = NULL;
    animTexStatsTick();
    if (data == NULL || data != (const void*)hdr->data) {
        return;
    }
    sAnimTexKeptTick++;
    at = ((u32)((uintptr_t)data >> 5) * 2654435761u ^ (u32)((uintptr_t)hdr >> 2) * 2246822519u) >>
         (32 - ANIM_TEX_KEEP_BITS);
    for (i = 0; i < ANIM_TEX_KEEP_WAYS; i++) {
        k = &sAnimTexKept[(at + i) & (ANIM_TEX_KEEP - 1)];
        if (animTexKeptSame(k, hdr, data, wrapS, wrapT)) {
            k->used = sAnimTexKeptTick;
            *obj = k->obj;
            sAnimTexFound++;
            return;
        }
    }
    for (i = 0; i < ANIM_TEX_KEEP_WAYS; i++) { /* (a free or stale place, else the least recently drawn) */
        k = &sAnimTexKept[(at + i) & (ANIM_TEX_KEEP - 1)];
        if (k->gen != sAnimTexKeptGen) {
            way = k;
            break;
        }
        if (way == NULL || sAnimTexKeptTick - k->used > sAnimTexKeptTick - way->used) {
            way = k;
        }
    }
    k = way;
    if (k->gen == sAnimTexKeptGen) {
        sAnimTexPushed++;
    }
    sAnimTexMade++;
    k->hdr = hdr;
    k->data = data;
    k->gen = sAnimTexKeptGen;
    k->used = sAnimTexKeptTick;
    k->width = hdr->width;
    k->height = hdr->height;
    k->format = hdr->format;
    k->wrapS = wrapS;
    k->wrapT = wrapT;
    k->minFilter = (s32)hdr->minFilter;
    k->magFilter = (s32)hdr->magFilter;
    k->lodBias = hdr->LODBias;
    k->edgeLOD = hdr->edgeLODEnable;
    k->minLOD = hdr->minLOD;
    k->maxLOD = hdr->maxLOD;
    k->obj = *obj;
    if ((uintptr_t)data < sAnimTexKeptLo) {
        sAnimTexKeptLo = (uintptr_t)data;
    }
    if ((uintptr_t)data + (uintptr_t)k->width * k->height * 4u > sAnimTexKeptHi) {
        sAnimTexKeptHi = (uintptr_t)data + (uintptr_t)k->width * k->height * 4u;
    }
}
#endif
static void animSetMaterial_Texture(s32 texCount, s32* texIdRemap, AnimPoseTexEntry* pTexEntries, AnimTexMtx* animEntries, s32 texBindsCapacity, AnimTexBind* texBinds, AnimationTextureFile* texFile);
static void dispProc(s32 parentId, s32 groupId, s32 xluStage, s32 nextKeyframe, f32 blend);
static void materialProc(s32 shapeId, s32 xluStage);
/**
 * Boot setup: allocates the pools (64 animation files, 64 texture files, 256 poses,
 * a 1024-vector scratch buffer), the per-frame vertex heap and the tangent table used to bend paper,
 * and loads a/vivian.bin (the hair and tail chain data of Vivian and her sisters)
 * and a/ag2tg.bin (the animation-group to texture-group map).
 */
void animInit(void) {
    int i;
    FileEntry* file;

    wp->totalFiles = 64; // pool sizes: files, textures, poses
    wp->totalTextures = 64;
    wp->totalPoses = 256;
    wp->floatScratchRP = 1024;
    wp->floatScratchWP = 0;
    wp->files = __memAlloc(HEAP_DEFAULT, sizeof(AnimationPoseFile) * wp->totalFiles);
    wp->textures = __memAlloc(HEAP_DEFAULT, sizeof(AnimationTextureFile) * wp->totalTextures);
    wp->poses = __memAlloc(HEAP_DEFAULT, sizeof(AnimationPose) * wp->totalPoses);
    wp->useFloatScratch = 0;
    wp->floatScratch = __memAlloc(HEAP_DEFAULT, sizeof(Vec) * wp->floatScratchRP);

    wp->texObjs[0] = NULL;
    wp->texObjs[1] = NULL;
    wp->curTexObj = NULL;

    wp->texDatas[0] = NULL;
    wp->texDatas[1] = NULL;
    wp->curTexData = NULL;

    wp->paperMtxPtr[0] = NULL;
    wp->paperMtxPtr[1] = NULL;
    wp->paperMtxPtr[2] = NULL;

    wp->paperTexMode0 = 1;
    wp->paperTexMode1 = 1;

    wp->testHeap = NULL;
    wp->inBattle = FALSE;
    initTestHeap(); // inlined

    for (i = 0; i < 0xB2; i++) {
        tanfTbl[i] = (f32)tan((i - 0x59) * 0.017453289f);
    }
#ifdef TARGET_PC
    static BOOL vivihimoNative = FALSE;
#endif
    file = fileAllocf(0, "a/vivian.bin");
    if (file) {
        memcpy_as4(vivihimoData[1], *file->data, sizeof(_vivihimoData));
        memcpy_as4(vivihimoTailGroupNo, (u8*)*file->data + sizeof(_vivihimoData), sizeof(vivihimoTailGroupNo));
#ifdef TARGET_PC
        /* PC port: a/vivian.bin is big-endian f32 pairs + s32[4]. */
        portSwap32Run(_vivihimoData, sizeof(_vivihimoData) / 4);
        portSwap32Run(vivihimoTailGroupNo, sizeof(vivihimoTailGroupNo) / 4);
        vivihimoNative = TRUE;
#endif
        fileFree(file);
    }
#ifdef TARGET_PC
    if (!vivihimoNative) {
        /* PC port: _vivihimoData's initializer holds the big-endian f32 bytes. */
        portSwap32Run(_vivihimoData, sizeof(_vivihimoData) / 4);
        vivihimoNative = TRUE;
    }
#endif
    fileSetCurrentArchiveType(0);
    wp->mp_ag2tg = fileAllocf(0, "a/ag2tg.bin");
}

/** Once per frame: queues the offscreen pass that renders the paper (effect overlay) poses. */
void animMain(void) {
    dispEntry(CAMERA_OFFSCREEN, 0.0f, 1, animPaperPoseDisp, NULL);
}

/** The animation file data of pose pose. */
inline AnimationPoseData* animPoseGetBaseData(AnimationPose* pose) {
    return ANIM_FILE_DATA(*wp->files[pose->fileId].handle->data);
}

#define animPoseGetBaseData(pose) ANIM_FILE_DATA(*wp->files[(pose)->fileId].handle->data)

/**
 * Allocates the pose's vertex buffers.
 * animPoseGetBaseData is animPoseGetAnimBaseDataPtr for a pose pointer;
 * the original inlines that lookup at every use.
 */
static void animPose_AllocBuffer(AnimationPose* pose) {
    pose->bufferVtxPos = testAlloc(sizeof(Vec) * animPoseGetBaseData(pose)->bufferPosNum);
    pose->vtxArrayPos = testAlloc(sizeof(Vec) * animPoseGetBaseData(pose)->bufferPosNum);

    pose->bufferVtxNrm = testAlloc(sizeof(Vec) * animPoseGetBaseData(pose)->bufferNrmNum);
    pose->vtxArrayNrm = testAlloc(sizeof(Vec) * animPoseGetBaseData(pose)->bufferNrmNum);

    pose->bufferGroupVisibility = testAlloc(sizeof(s8) * animPoseGetBaseData(pose)->bufferVisibilityNum);
    pose->groupVisibility = pose->bufferGroupVisibility;

    pose->bufferNode = testAlloc(sizeof(AnimPoseNode*) * animPoseGetBaseData(pose)->bufferNodeNum);
    pose->nodes = testAlloc(sizeof(AnimPoseNode*) * animPoseGetBaseData(pose)->bufferNodeNum);

    pose->bufferTexAnimEntries = testAlloc(sizeof(AnimTexMtx) * animPoseGetBaseData(pose)->bufferTexAnimNum);
    pose->texAnimEntries = pose->bufferTexAnimEntries;

    pose->lastFrameZero = -1;
}

/** heavily inlined */
void animPoseRefresh(void) {
    int i;

#ifdef TARGET_PC
    sTestHeapRefreshing = TRUE;
    for (;;) {
        sTestHeapShort = FALSE;
        initTestHeap();
        for (i = 0; i < wp->totalPoses; i++) {
            AnimationPose* pose = &wp->poses[i];
            if (pose->flags) {
                if ((!wp->inBattle || pose->type != 0) && (wp->inBattle || pose->type != 1)) {
                    animPose_AllocBuffer(pose);
                    pose->lastFrameZero = -1;
                }
            }
        }
        if (!sTestHeapShort) {
            break;
        }
        {
            const void* before = wp->testHeap;
            growTestHeap();
            if (wp->testHeap == before) {
                break; /* out of memory: the old behaviour's overlap, but no recursion */
            }
        }
    }
    sTestHeapRefreshing = FALSE;
#else
    initTestHeap(); // inline
    for (i = 0; i < wp->totalPoses; i++) {
        AnimationPose* pose = &wp->poses[i]; // inline
        if (pose->flags) {
            if ((!wp->inBattle || pose->type != 0) && (wp->inBattle || pose->type != 1)) {
                animPose_AllocBuffer(pose);
                pose->lastFrameZero = -1;
            }
        }
    }
#endif
}

#ifdef TARGET_PC
/* The second screen's Start menu (port/companion_menu.h): a work of its own
 * (its files, textures and poses), made in its memory as animInit makes the
 * game's, and swapped in for its frames. The work holds the game's ag2tg
 * table (read only). */
void portAnimWorkInit(AnimationWork* w) {
    /* (the game's own work, not wp: the second screen's frame swaps its work in before it makes it, so wp was w
       itself, cleared below, and the table came out NULL: animGetTexName read through it, the dashboard's first
       enemy picture crashed) */
    AnimationWork* game = &work;
    AnimationWork* was = wp;
    memset(w, 0, sizeof(*w));
    wp = w;
    wp->totalFiles = 64;
    wp->totalTextures = 64;
    wp->totalPoses = 64;
    wp->floatScratchRP = 1024;
    wp->files = __memAlloc(HEAP_DEFAULT, sizeof(AnimationPoseFile) * wp->totalFiles);
    wp->textures = __memAlloc(HEAP_DEFAULT, sizeof(AnimationTextureFile) * wp->totalTextures);
    wp->poses = __memAlloc(HEAP_DEFAULT, sizeof(AnimationPose) * wp->totalPoses);
    wp->floatScratch = __memAlloc(HEAP_DEFAULT, sizeof(Vec) * wp->floatScratchRP);
    wp->paperTexMode0 = 1;
    wp->paperTexMode1 = 1;
    initTestHeap();
    wp->mp_ag2tg = game->mp_ag2tg;
    wp = was;
}

AnimationWork* portAnimSwapWork(AnimationWork* w) {
    AnimationWork* old = wp;
    wp = w;
    return old;
}

/* (port/anim_pc.h) */
int portAnimGamePool(void) {
    return wp == &work;
}
#endif

/** Switches the driver to battle mode and reallocates the vertex buffers of the battle and shared poses. */
void animPoseBattleInit(void) {
    wp->inBattle = TRUE;
    animPoseRefresh();
}

// FAKE: free-file search as an inline: its local p gets a definition-time @ label (numbered above the call-site @ temps), as the target colouring needs; the result goes through q (hit copies p, not-found sets q = NULL before id = -1) so the not-found exit emits `li ptr,0` before `li idx,-1` and the hit keeps its `bne; b` pair
static inline AnimationPoseFile* apeFreeFile(s32* id) {
    AnimationPoseFile* p;
    AnimationPoseFile* q;
    for (id[0] = 0; id[0] < wp->totalFiles; id[0]++) {
        p = &wp->files[id[0]];
        if (!p->active) {
            q = p;
            goto found;
        }
    }
    q = NULL;
    id[0] = -1;
found:
    return q;
}
/**
 * Creates a pose for animation file animName (e.g. "c_kuribo") and returns its id,
 * or -2 if it could not be loaded. type picks the archive and clock: 0 field, 1 battle, 2 shared.
 * Loads the model file and its texture file (sharing ones already loaded),
 * allocates the vertex buffers and resets time, material and turning state;
 * Vivian, Marilyn and Beldam get their hair and tail chain data.
 */
s32 animPoseEntry(const char* animName, s32 type) {
    static s32 _dummy = -1;
    // FAKE: counters and found-slot temps are one-element s32 arrays (IRO scalarizes them into @ window temps, giving the
    // target's `li c,0; mr off,c` loop starts and @ numbering). pc is the pose-loop counter, copied into poseId on a hit
    // (poseId then numbers below pose), and reused as both texture loops' counter (its second web gets a late @ label).
    AnimationPose* t[1];
    AnimationTextureFile* tt[1];
    AnimationPoseFile* file;
    AnimationTextureFile* tex[1];
    AnimationPoseData* data;
    FileEntry* handle;
    s32 poseId[1];
    s32 pc[1];
    s32 fileId[1];
    s32 count;
    s32 gz;
    AnimationPose* pose;
    char textureName[256];
#ifdef TARGET_PC
    /* A frame drawn between the game's (Frame rate above 60, stereo 3D's first eye) makes no pose: its pose table is
     * put back after it, and the pose would be lost with its buffers (the port's stand-ins make theirs while drawing:
     * the game's own frame makes them) */
    if (portInterpInBetween()) {
        return -1;
    }
#endif
    switch (type) {
        case 0:
            fileSetCurrentArchiveType(1);
            break;

        case 1:
            fileSetCurrentArchiveType(2);
            break;

        case 2:
            fileSetCurrentArchiveType(0);
            break;
    }

    for (pc[0] = 0; pc[0] < wp->totalPoses; pc[0]++) {
        t[0] = &wp->poses[pc[0]];
        if (!t[0]->flags) {
            pose = t[0];
            poseId[0] = pc[0];
            goto have_pose;
        }
    }
    pose = NULL;
    poseId[0] = -1;
have_pose:
#ifdef TARGET_PC
    if (pose == NULL) {
        portAnimPoolFull("pose", animName, __builtin_return_address(0));
        return -1;
    }
#endif
    pose->flags |= ANIM_POSE_FLAG_USED;

    pose->references = pose->typeFlags = fileId[0] = 0;
    count = wp->totalFiles;
    for (; fileId[0] < count; fileId[0]++) {
        file = &wp->files[fileId[0]];
        if (file->active) {
            data = ANIM_FILE_DATA(*file->handle->data);
            if (!strcmp(data->fileName, animName)) {
                file->references++;
                goto have_file;
            }
        }
    }

    file = apeFreeFile(fileId);
#ifdef TARGET_PC
    if (file == NULL) {
        pose->flags = 0;
        portAnimPoolFull("file", animName, __builtin_return_address(0));
        return -1;
    }
#endif
    file->active = 1;

    file->references++;
    file->handle = fileAllocf(5, "%s/%s", "a", animName);
    handle = file->handle;
    if (!file->handle) {
        fileId[0] = -2;
        file->active = 0;
        file->references--;
    } else {
        data = ANIM_FILE_DATA(*file->handle->data);
        if (!data) {
            fileFree(handle);
            fileId[0] = -2;
            file->active = 0;
            file->references--;
        } else {
            sprintf(textureName, "%s/%s-", "a", data->textureName);
            count = wp->totalTextures;
            for (pc[0] = 0; pc[0] < count; pc[0]++) {
                tex[0] = &wp->textures[pc[0]];
                if (*((u32*)(&tex[0]->active))) {
                    if (tex[0]->handle) {
                        if (!strcmp(tex[0]->handle->filename, textureName)) {
                            // FAKE: dead int guard (COLOURING W), deleted after colouring; its division temps add the texture pointer/count neighbours (no guard, or one or two of the divisions: animPoseEntry differs)
                            gz = 0;
                            if (gz != 0)
                                pc[0] = (((s32)(AddrWord)tex[0] / count) / (count / (s32)(AddrWord)tex[0])) / ((pc[0] / count) / (count / pc[0]));
                            tex[0]->references++;
                            goto have_texture;
                        }
                    }
                }
            }

            for (pc[0] = 0; pc[0] < wp->totalTextures; pc[0]++) {
                tt[0] = &wp->textures[pc[0]];
                if (!(*((u32*)(&tt[0]->active)))) {
                    tex[0] = tt[0];
                    goto new_texture;
                }
            }
            tex[0] = NULL;
            pc[0] = -1;
#ifdef TARGET_PC
            if (tex[0] == NULL) { /* (the texture pool full: the file given back, no pose) */
                portAnimPoolFull("texture", animName, __builtin_return_address(0));
                fileFree(handle);
                fileId[0] = -2;
                file->active = 0;
                file->references--;
                goto have_file;
            }
#endif
        new_texture:
            tex[0]->active = 1;

            tex[0]->references++;
            tex[0]->handle = fileAlloc(textureName, 4);
#ifdef TARGET_PC
            portAnimTexKeptDrop(); /* (a texture file came: no kept object stands for its address) */
#endif
        have_texture:
            file->textureId = pc[0];
        }
    }
have_file:
    pose->fileId = fileId[0];

    if (pose->fileId == (-2)) {
        pose->flags = 0;
        return -2;
    }
    pose->animId = 0;
    pose->localTime = animTimeGetTime(type);
    pose->lastFrameZero = -1;
    pose->lastFrameTime = 0.0f;
    pose->curKeyValue = 0;
    pose->loopTime = 0.0f;
    pose->peraRotY = 0.0f;
    pose->rotationY = 0.0f;
    pose->peraTargetRotY = 0.0f;
    pose->type = type;
    pose->paperId = -1;
    animPose_AllocBuffer(pose);
    pose->gxCallback = NULL;
    pose->disableDraw = 0;
    pose->materialFlag = 0;
    pose->materialLightFlag = 0;
    pose->materialColor = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
    pose->materialColor2 = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
    pose->paperScaleXZ = (pose->paperScaleY = 1.0f);
    pose->paperOfsY = 0.0f;
    pose->localTimeRate = 1.0f;
    PSMTXIdentity(pose->matrix);
    if (!strcmp(animName, "tst_vivi")) {
        pose->vivianType = 1;
        pose->vivianGroupNo = &vivihimoTailGroupNo[0];
    } else if (!strcmp(animName, "c_vivian")) {
        pose->vivianType = 1;
        pose->vivianGroupNo = &vivihimoTailGroupNo[1];
    } else if (!strcmp(animName, "c_maririn")) {
        pose->vivianType = 2;
        pose->vivianGroupNo = &vivihimoTailGroupNo[2];
    } else if (!strcmp(animName, "c_majyorin")) {
        pose->vivianType = 3;
        pose->vivianGroupNo = &vivihimoTailGroupNo[3];
    } else {
        pose->vivianType = 0;
        pose->vivianGroupNo = &_dummy;
    }
    pose->dispCallback = NULL;
    pose->dispUserDataCallback = NULL;
    return poseId[0];
}

/**
 * Returns the shared paper pose for animName in group, creating it if needed and counting another user;
 * -2 if it could not be loaded.
 */
s32 animPaperPoseEntry(const char* animName, s32 group) {
    s32 i;
    AnimationPose* pose;

    i = animPaperPoseGetId(animName, group);
    if (i >= 0) {
        pose = animPoseGetAnimPosePtr(i);
        pose->references++;
        return i;
    }
    i = animPoseEntry(animName, group);
    if (i == -2) {
        return i;
    }
    pose = animPoseGetAnimPosePtr(i);
    pose->typeFlags = ANIM_POSE_TYPE_PAPER | ANIM_POSE_TYPE_SHARED_PAPER;
    pose->references = 0;
    pose->flags |= ANIM_POSE_FLAG_USED;
    return i;
}

const char* animGetTexName(const char* name);

/**
 * Starts loading animation file animName and its textures in group's archive in the background;
 * TRUE once both are loaded (or missing), FALSE while still loading.
 */
BOOL animEffectAsync(const char* animName, u32 group) {
    FileEntry* model;
    FileEntry* anim;
    BOOL ret;

    switch (group) {
        case 0:
            fileSetCurrentArchiveType(1);
            break;
        case 1:
            fileSetCurrentArchiveType(2);
            break;
        case 2:
            fileSetCurrentArchiveType(0);
            break;
    }
    model = fileAsyncf(5, NULL, "%s/%s", "a", animName);
    anim = fileAsyncf(4, NULL, "%s/%s-", "a", animGetTexName(animName));
    if (fileAsyncMissing(model)) {
        ret = TRUE;
    } else if (model == NULL) {
        ret = FALSE;
    } else if (fileAsyncMissing(anim)) {
        ret = TRUE;
    } else if (anim == NULL) {
        ret = FALSE;
    } else {
        ret = TRUE;
    }
    return ret;
}

/** Turns on pose poseId's paper turning (the flat character flips to face its new direction). */
void animPosePeraOn(s32 poseId) {
    PORT_POSE_GUARD(poseId, )
    wp->poses[poseId].flags |= ANIM_POSE_FLAG_PERA;
}

/** Turns off pose poseId's paper turning. */
void animPosePeraOff(s32 poseId) {
    PORT_POSE_GUARD(poseId, )
    wp->poses[poseId].flags &= ~ANIM_POSE_FLAG_PERA;
}

/** Turns on paper turning for pose poseId's paper overlay pose, copying the pose's current turn angles to it. */
void animPosePaperPeraOn(s32 poseId) {
    PORT_POSE_GUARD(poseId, )
    AnimationPose* dst = &wp->poses[wp->poses[poseId].paperId];
    AnimationPose* src = &wp->poses[poseId];

    dst->flags |= ANIM_POSE_FLAG_PERA;
    dst->peraRotY = src->peraRotY;
    dst->rotationY = src->rotationY;
    dst->peraTargetRotY = src->peraTargetRotY;
}

/** Turns off paper turning for pose poseId's paper overlay pose. */
void animPosePaperPeraOff(s32 poseId) {
    PORT_POSE_GUARD(poseId, )
    wp->poses[wp->poses[poseId].paperId].flags &= ~ANIM_POSE_FLAG_PERA;
}

/** Sets how fast pose poseId's animation plays (1.0 normal speed). */
void animPoseSetLocalTimeRate(s32 poseId, f32 localTimeRate) {
    PORT_POSE_GUARD(poseId, )
    AnimationPose* pose = &wp->poses[poseId];
    pose->localTimeRate = localTimeRate;
}

/**
 * Moves pose poseId's animation clock to localTimeFrames frames in (at 60 per second),
 * and its own paper overlay's too.
 */
void animPoseSetLocalTime(s32 poseId, f32 localTimeFrames) {
    PORT_POSE_GUARD(poseId, )
    AnimationPose *pose, *pera;

    pose = &wp->poses[poseId];
    pose->localTime = animTimeGetTime(pose->type) - (u64)(16.666666f * localTimeFrames);
    pose->localTimeInit = pose->localTime;
    if (pose->paperId != -1) {
        pera = &wp->poses[pose->paperId];
        if (!(pera->typeFlags & ANIM_POSE_TYPE_SHARED_PAPER)) {
            pera->localTime = pose->localTime;
        }
    }
}

/** Sets the time pose poseId's animation counts from, in animTimeGetTime milliseconds. */
void animPoseSetStartTime(s32 poseId, OSTime startTime) {
    PORT_POSE_GUARD(poseId, )
    AnimationPose* pose = &wp->poses[poseId];
    pose->localTime = startTime;
}

#define animPosePaperAnimId(pose) ((pose)->paperAnimIdx)
/* An anim name parameter holds a name (an address in main memory, negative as
 * an s32) or an anim index (non-negative). */
#ifdef TARGET_PC
/* PC port: a 64-bit address truncated to s32 can be non-negative; anim
 * indices are small, names never live in the first 64 KiB. */
#define ANIM_NAME_INDEX(name) ((AddrWord)(name) < 0x10000 ? (s32)(AddrWord)(name) : -1)
#else
#define ANIM_NAME_INDEX(name) ((s32)(AddrWord)(name))
#endif
#define ANIM_INDEX_NAME(idx) ((const char*)(AddrWord)(idx))
#define animPoseGetBaseDataId(id) ANIM_FILE_DATA(*wp->files[wp->poses[id].fileId].handle->data)

/**
 * Looks up an animation in data: by name, or directly by index when name holds a non-negative index.
 * Unknown names and indices give 0.
 */
inline s32 animPoseGetAnimIdx(AnimationPoseData* data, const char* name) {
    s32 i = ANIM_NAME_INDEX(name);
    s32 count = data->animCount;

    if (i < 0) {
        for (i = 0; i < count; i++) {
            if (!strcmp(data->anims[i].name, name)) {
                return i;
            }
        }
    } else if (i < count) {
        return i;
    }
#ifdef TARGET_PC
    if (ANIM_NAME_INDEX(name) < 0) {
        portAnimNameMissing(data, name);
    }
#endif
    return 0;
}

/**
 * Switches pose poseId to animation animName (e.g. "S_1", "W_1"), restarting it from the beginning;
 * with reset FALSE nothing happens if it already plays that animation.
 */
#ifdef TARGET_PC
/* Remake-only animation names: a pose the remake's own tables play that the GameCube model has no animation for
 * (battle_unit.c BtlUnit_GetPoseNameFromType, remake models on: Flurrie's and Vivian's battle jump, the remake's
 * N_JumpA1 / N_BoundA1, where the GameCube's tables leave them standing). The GameCube model plays the stand it had
 * (its tables' pick), and the pose remembers the name for the remake's draw (portAnimPoseRemakeClip ->
 * remake_3d_pc.c; the alias tables map it), until the pose's next animation change. */
static const char* const kRemakeOnlyAnims[][2] = {
    {"PWD_J_1A", "PWD_S_1"}, /* Flurrie: partyClauda_pose_table_clauda_stay 49 N_JumpA1 */
    {"PTR_J_1A", "PTR_S_1"}, /* Vivian: partyVivian_pose_table_vivian_stay 49 N_BoundA1 */
};
/* and the ones known at run time (portAnimRemakeOnlyAdd: remake_battle_pose_pc.c, a remake battle pose table's
   entry naming one of the remake's own clips, N_WaitB1 or the alias "*N_DamageF1"), by the name's own pointer: the
   GameCube animation its table answers there, which the GameCube model plays meanwhile */
#define REMAKE_ONLY_EXTRA 2048
static struct {
    const char* name;
    const char* gcName;
} sRemakeOnlyExtra[REMAKE_ONLY_EXTRA];
static int sRemakeOnlyExtraCount;

void portAnimRemakeOnlyAdd(const char* name, const char* gcName) {
    int i;
    if (name == NULL || gcName == NULL) {
        return;
    }
    for (i = 0; i < sRemakeOnlyExtraCount; i++) {
        if (sRemakeOnlyExtra[i].name == name) {
            sRemakeOnlyExtra[i].gcName = gcName;
            return;
        }
    }
    if (sRemakeOnlyExtraCount < REMAKE_ONLY_EXTRA) {
        sRemakeOnlyExtra[sRemakeOnlyExtraCount].name = name;
        sRemakeOnlyExtra[sRemakeOnlyExtraCount].gcName = gcName;
        sRemakeOnlyExtraCount++;
    }
}

/* the GameCube stand-in of a remake-only name (the run-time ones, then the static table), or NULL; *name: the name
   kept for the draw (one that lives on) */
static const char* remakeOnlyStandIn(const char* animName, const char** name) {
    int i;
    for (i = 0; i < sRemakeOnlyExtraCount; i++) {
        if (sRemakeOnlyExtra[i].name == animName) {
            *name = sRemakeOnlyExtra[i].name;
            return sRemakeOnlyExtra[i].gcName;
        }
    }
    for (i = 0; i < (int)(sizeof(kRemakeOnlyAnims) / sizeof(kRemakeOnlyAnims[0])); i++) {
        if (strcmp(animName, kRemakeOnlyAnims[i][0]) == 0) {
            *name = kRemakeOnlyAnims[i][0];
            return kRemakeOnlyAnims[i][1];
        }
    }
    return NULL;
}

#define REMAKE_CLIP_SLOTS 16
static struct {
    const AnimationPose* pose;
    const char* name;
} sRemakeClip[REMAKE_CLIP_SLOTS];

/* the GameCube name to play for animName on pose (its stand for a remake-only name the model lacks); sets or clears
   the pose's remembered remake name, *changed when that differs from before */
static const char* portAnimRemakeOnly(AnimationPose* pose, const char* animName, BOOL* changed) {
    const char* gcName = animName;
    const char* rmName = NULL;
    int i, slot = -1, free = -1;
    if (animName != NULL && ANIM_NAME_INDEX(animName) < 0) {
        const char* kept = NULL;
        const char* standIn = remakeOnlyStandIn(animName, &kept);
        if (standIn != NULL) {
            AnimationPoseData* data = animPoseGetBaseData(pose);
            s32 j;
            for (j = 0; j < data->animCount; j++) {
                if (!strcmp(data->anims[j].name, animName)) {
                    break;
                }
            }
            if (j == data->animCount) { /* (a model that has it plays its own) */
                gcName = standIn;
                rmName = kept;
            }
        }
    }
    for (i = 0; i < REMAKE_CLIP_SLOTS; i++) {
        if (sRemakeClip[i].pose == pose) {
            slot = i;
        } else if (sRemakeClip[i].pose == NULL && free < 0) {
            free = i;
        }
    }
    *changed = (slot >= 0 ? sRemakeClip[slot].name : NULL) != rmName;
    if (rmName == NULL) {
        if (slot >= 0) {
            sRemakeClip[slot].pose = NULL;
            sRemakeClip[slot].name = NULL;
        }
    } else {
        if (slot < 0) {
            slot = free >= 0 ? free : 0;
        }
        sRemakeClip[slot].pose = pose;
        sRemakeClip[slot].name = rmName;
    }
    return gcName;
}

/* the remake-only animation name pose poseId plays (animPoseSetAnim above), or NULL */
const char* portAnimPoseRemakeClip(int poseId) {
    const AnimationPose* pose;
    int i;
    if (poseId < 0 || poseId >= wp->totalPoses) {
        return NULL;
    }
    pose = &wp->poses[poseId];
    for (i = 0; i < REMAKE_CLIP_SLOTS; i++) {
        if (sRemakeClip[i].pose == pose) {
            return sRemakeClip[i].name;
        }
    }
    return NULL;
}
#endif

void animPoseSetAnim(s32 poseId, const char* animName, BOOL reset) {
    PORT_POSE_GUARD(poseId, )
    AnimationPose* pose;
    s32 animId;

    pose = &wp->poses[poseId];
#ifdef TARGET_PC
    {
        BOOL changed;
        animName = portAnimRemakeOnly(pose, animName, &changed);
        if (changed) {
            reset = TRUE; /* (the jump starts from its first frame, though the GameCube's stand plays on) */
        }
        animName = portSlPoseAlias(animPoseGetBaseData(pose)->fileName, animName);
    }
#endif
    animId = animPoseGetAnimIdx(animPoseGetBaseData(pose), animName);
    if (reset || animId != pose->animId) {
        pose->animId = animId;
        if (pose->paperId != -1 && pose->flags & ANIM_POSE_FLAG_PAPER_RECT_CACHE) {
            pose->flags |= ANIM_POSE_FLAG_PAPER_RECT_DIRTY;
        }
        pose->localTime = animTimeGetTime(pose->type);
        pose->lastFrameZero = -1;
        pose->lastFrameTime = 0.0f;
        pose->curKeyValue = 0;
        pose->loopTime = 0.0f;
    }
}

/** Returns the id of the shared paper pose loaded from animName in group, or -1. */
s32 animPaperPoseGetId(const char* animName, s32 group) {
    AnimationPose* pose;
    s32 i;

    for (i = 0; i < wp->totalPoses; i++) {
        pose = &wp->poses[i];
        if (pose->flags & ANIM_POSE_FLAG_USED && pose->typeFlags & ANIM_POSE_TYPE_PAPER &&
            pose->typeFlags & ANIM_POSE_TYPE_SHARED_PAPER && pose->type == group &&
            !strcmp(animPoseGetBaseData(pose)->fileName, animName)) {
            break;
        }
    }
    if (i == wp->totalPoses) {
        i = -1;
    }
    return i;
}

/**
 * Attaches the shared paper pose animName (from the pose's group, or the shared group) to pose poseId as its
 * paper overlay; NULL detaches it. someflag turns on caching of the overlay's screen rectangle.
 */
void animPoseSetPaperAnimGroup(s32 poseId, const char* animName, BOOL someflag) {
    PORT_POSE_GUARD(poseId, )
    AnimationPose* pose = animPoseGetAnimPosePtr(poseId);

    if (!animName) {
        pose->paperId = -1;
        animPoseSetMaterialLightFlagOff(poseId, ANIM_MATERIAL_LIGHT_PAPER);
        return;
    }
    pose->paperId = animPaperPoseGetId(animName, pose->type);
    if (pose->paperId < 0) {
        pose->paperId = animPaperPoseGetId(animName, 2);
    }
    animPosePaperAnimId(pose) = -1;
    pose->localTimeInit = animTimeGetTime(pose->type);
    if (someflag) {
        pose->flags |= ANIM_POSE_FLAG_PAPER_RECT_CACHE;
        pose->flags |= ANIM_POSE_FLAG_PAPER_RECT_DIRTY;
    } else {
        pose->flags &= ~ANIM_POSE_FLAG_PAPER_RECT_CACHE;
        pose->flags &= ~ANIM_POSE_FLAG_PAPER_RECT_DIRTY;
    }
    animPoseSetMaterialLightFlagOn(poseId, ANIM_MATERIAL_LIGHT_PAPER);
}

/**
 * Plays animation animName of pose poseId's paper overlay, restarting its clock;
 * an overlay of its own (not shared) is evaluated at once.
 */
void animPoseSetPaperAnim(s32 poseId, const char* animName, BOOL reset) {
    PORT_POSE_GUARD(poseId, )
    AnimationPose* pose = animPoseGetAnimPosePtr(poseId);
    AnimationPoseData* data;
    s32 id;
    s32 idx;

    data = animPoseGetAnimBaseDataPtr(pose->paperId);
    idx = animPoseGetAnimIdx(data, animName);
    animPosePaperAnimId(pose) = idx;
    pose->localTimeInit = animTimeGetTime(pose->type);
    id = pose->paperId;
    if (id != -1 && !(animPoseGetAnimPosePtr(id)->typeFlags & ANIM_POSE_TYPE_SHARED_PAPER)) {
        animPoseMain(pose->paperId);
    }
}

void animPoseFileRelease(s32 fileId);

/** Creates a paper overlay pose owned by one pose (not shared), returning its id or -2. */
inline s32 animEffectPoseEntry(const char* animName, s32 group) {
    s32 i;
    AnimationPose* pose;

    i = animPoseEntry(animName, group);
    if (i == -2) {
        return i;
    }
    pose = animPoseGetAnimPosePtr(i);
    pose->typeFlags = ANIM_POSE_TYPE_PAPER;
    pose->references = 0;
    pose->flags |= ANIM_POSE_FLAG_USED;
    return i;
}

/**
 * Gives pose poseId its own paper overlay loaded from animName (e.g. a status or transformation effect),
 * releasing the previous one; NULL removes it.
 * Does nothing if that overlay is already attached with the same someflag (screen rectangle caching).
 */
void animPoseSetEffect(s32 poseId, const char* animName, BOOL someflag) {
    PORT_POSE_GUARD(poseId, )
    AnimationPose* paper;
    AnimationPose* pose = animPoseGetAnimPosePtr(poseId);

    if (pose->paperId != -1) {
#ifdef TARGET_PC
        if (animName && !strcmp(ANIM_FILE_DATA(*wp->files[animPoseGetAnimPosePtr(pose->paperId)->fileId].handle->data)->fileName, animName) &&
#else
        if (animName && !strcmp((*(AnimationPoseData**)(((AnimationPoseFile*)((u8*)wp->files + animPoseGetAnimPosePtr(pose->paperId)->fileId * 16))->handle->data))->fileName, animName) &&
#endif
            (s32)((pose->flags >> 1) & 1) == someflag) { // ANIM_POSE_FLAG_PAPER_RECT_CACHE
            return;
        }
        paper = &wp->poses[pose->paperId];
        paper->references--;
        if (paper->references < 0) {
            animPoseFileRelease(paper->fileId);
            paper->flags = 0;
        }
    }
    if (!animName) {
        pose->paperId = -1;
        animPoseSetMaterialLightFlagOff(poseId, ANIM_MATERIAL_LIGHT_PAPER);
        return;
    }
    pose->paperId = animEffectPoseEntry(animName, pose->type);
    animPosePaperAnimId(pose) = -1;
    pose->localTimeInit = animTimeGetTime(pose->type);
    if (someflag) {
        pose->flags |= ANIM_POSE_FLAG_PAPER_RECT_CACHE;
        pose->flags |= ANIM_POSE_FLAG_PAPER_RECT_DIRTY;
    } else {
        pose->flags &= ~ANIM_POSE_FLAG_PAPER_RECT_CACHE;
    }
    animPoseSetMaterialLightFlagOn(poseId, ANIM_MATERIAL_LIGHT_PAPER);
}

/** Plays animation animName on pose poseId's paper overlay, if it has one. */
void animPoseSetEffectAnim(s32 poseId, const char* animName, BOOL reset) {
    PORT_POSE_GUARD(poseId, )
    AnimationPose* pose = &wp->poses[poseId];

    if (pose->paperId != -1) {
        animPoseSetAnim(pose->paperId, animName, reset);
    }
}

/**
 * Sets a GX callback that runs before each of pose poseId's draw stages (to change TEV or blend setup);
 * disableDraw skips the normal drawing.
 */
void animPoseSetGXFunc(s32 poseId, void (*callback)(s32 wXluStage), BOOL disableDraw) {
    PORT_POSE_GUARD(poseId, )
    AnimationPose* pose = &wp->poses[poseId];
    pose->gxCallback = callback;
    pose->disableDraw = disableDraw;
}

/** Pose poseId's radius from its animation file, in world units. */
f32 animPoseGetRadius(s32 poseId) {
    PORT_POSE_GUARD(poseId, 0.0f)
    return 2.0f * animPoseGetAnimBaseDataPtr(poseId)->radius;
}

/** Pose poseId's height from its animation file, in world units. */
f32 animPoseGetHeight(s32 poseId) {
    PORT_POSE_GUARD(poseId, 0.0f)
    return 2.0f * animPoseGetAnimBaseDataPtr(poseId)->height;
}

/** How many times pose poseId's current animation has looped (fractional). */
f32 animPoseGetLoopTimes(s32 id) {
    AnimationPose* pose = &wp->poses[id];
    return pose->loopTime;
}

/**
 * Tells whether pose poseId has finished its paper turn (within 10 degrees of the target),
 * TRUE also when turning is off.
 */
BOOL animPoseGetPeraEnd(s32 poseId) {
    PORT_POSE_GUARD(poseId, TRUE)
    AnimationPose* pose = &wp->poses[poseId];

    if (!(pose->flags & ANIM_POSE_FLAG_PERA)) {
        return TRUE;
    }
    if (__fabs(pose->peraTargetRotY - pose->rotationY) < 10.0) {
        return TRUE;
    }
    return FALSE;
}

/** Sets material flag bits mask on pose poseId (draw modifiers such as the event colour or blending). */
void animPoseSetMaterialFlagOn(s32 poseId, u32 mask) {
    PORT_POSE_GUARD(poseId, )
    AnimationPose* pose = &wp->poses[poseId];
    pose->materialFlag |= mask;
}

/** Clears material flag bits mask on pose poseId. */
void animPoseSetMaterialFlagOff(s32 poseId, u32 mask) {
    PORT_POSE_GUARD(poseId, )
    AnimationPose* pose = &wp->poses[poseId];
    pose->materialFlag &= ~mask;
}

/** Sets material light flag bits mask on pose poseId (lighting and paper overlay modes). */
void animPoseSetMaterialLightFlagOn(s32 poseId, u32 mask) {
    PORT_POSE_GUARD(poseId, )
    AnimationPose* pose = &wp->poses[poseId];
    pose->materialLightFlag |= mask;
}

/** Clears material light flag bits mask on pose poseId. */
void animPoseSetMaterialLightFlagOff(s32 poseId, u32 mask) {
    PORT_POSE_GUARD(poseId, )
    AnimationPose* pose = &wp->poses[poseId];
    pose->materialLightFlag &= ~mask;
}

/**
 * Sets the colour pose poseId is tinted with while ANIM_MATERIAL_FLAG_EVT_COLOR is on (scripts use it to fade or
 * colour characters).
 */
void animPoseSetMaterialEvtColor(s32 poseId, GXColor color) {
    PORT_POSE_GUARD(poseId, )
    AnimationPose* pose = &wp->poses[poseId];
    pose->materialColor = color;
}

/** Pose poseId's material flags. */
u32 animPoseGetMaterialFlag(s32 poseId) {
    PORT_POSE_GUARD(poseId, 0)
    AnimationPose* pose = &wp->poses[poseId];
    return pose->materialFlag;
}

/** Pose poseId's material light flags. */
u32 animPoseGetMaterialLightFlag(s32 poseId) {
    PORT_POSE_GUARD(poseId, 0)
    AnimationPose* pose = &wp->poses[poseId];
    return pose->materialLightFlag;
}

/** Pose poseId's event tint colour. */
GXColor animPoseGetMaterialEvtColor(s32 poseId) {
    AnimationPose* pose = &wp->poses[poseId];
    return pose->materialColor;
}

// FAKE: t3 = t * t2 through an inline so t3 is an inline return temp (numbered above the LICM temp of t2),
// giving the target FPR order (t3 f7, t2 f8). Behaviour-identical.
static inline f32 apmMul(f32 a, f32 b) {
    return a * b;
}
#ifdef TARGET_PC
#include "port/platform.h"
/* PC port: frames the port draws between the game's (higher frame rates,
 * port/src/aurora/interp_aurora.c) pose models at in-between moments. What
 * that changes in the poses (times, keyframe buffers, the paper turn that
 * _animPoseDrawMtx steps per draw) is put back afterwards: the game's own
 * frames continue from their own state, whether or not they draw the pose. */
/* PORT_HOST_DATA (port_prefix.h): host scratch (malloc'd), not game state,
 * kept out of the save states' sections */
static AnimationPose* sInterpPoses PORT_HOST_DATA = NULL; /* the pose table as it was */
static u8* sInterpKept PORT_HOST_DATA = NULL;             /* (address, size, bytes)... of buffers */
static size_t sInterpUsed PORT_HOST_DATA = 0, sInterpCap PORT_HOST_DATA = 0;
static u8 sInterpBuffersKept[256];
/* Poses released while such a frame is drawn (a stand-in's model let go when a setting changed): the pose table is
 * put back after the frame, which would mark a freed pose used again; they are released after it instead. */
static s32 sInterpReleases[64];
static int sInterpReleaseCount;
static BOOL sInterpReleasing;
/* (tests, $TTYD_INTERP_FIFO_CHECK: interp_aurora.c) the buffers the last animPoseInterpEnd changed back, and the
 * poses the in-between frame posed first (never posed with their animation: their buffers as allocated) */
BOOL gAnimPoseInterpCount PORT_HOST_DATA = FALSE;
u32 gAnimPoseInterpChanged PORT_HOST_DATA = 0;
u32 gAnimPoseInterpFresh PORT_HOST_DATA = 0;


static void animPoseInterpKeep(void* p, size_t n) {
    if (p == NULL || n == 0) {
        return;
    }
    if (sInterpUsed + sizeof(void*) + sizeof(size_t) + n > sInterpCap) {
        sInterpCap = (sInterpUsed + sizeof(void*) + sizeof(size_t) + n) * 2;
        sInterpKept = realloc(sInterpKept, sInterpCap);
    }
    memcpy(sInterpKept + sInterpUsed, &p, sizeof(void*));
    memcpy(sInterpKept + sInterpUsed + sizeof(void*), &n, sizeof(size_t));
    memcpy(sInterpKept + sInterpUsed + sizeof(void*) + sizeof(size_t), p, n);
    sInterpUsed += sizeof(void*) + sizeof(size_t) + n;
}

/* Before an in-between frame's draw. */
void animPoseInterpBegin(void) {
    size_t size = wp->totalPoses * sizeof(AnimationPose);
    if (sInterpPoses == NULL) {
        sInterpPoses = malloc(size);
    }
    memcpy(sInterpPoses, wp->poses, size);
    memset(sInterpBuffersKept, 0, sizeof(sInterpBuffersKept));
    gAnimPoseInterpFresh = 0;
    sInterpUsed = 0;
}

/* animPoseMain, in an in-between frame: keep the buffers it is about to change. */
static void animPoseInterpKeepBuffers(s32 poseId, AnimationPose* pose, AnimationPoseData* file) {
    if (poseId < 0 || poseId >= (s32)sizeof(sInterpBuffersKept) || sInterpBuffersKept[poseId]) {
        return;
    }
    sInterpBuffersKept[poseId] = 1;
    if (gAnimPoseInterpCount && pose->lastFrameZero == -1) {
        gAnimPoseInterpFresh++;
    }
    animPoseInterpKeep(pose->bufferVtxPos, file->bufferPosNum * sizeof(Vec));
    animPoseInterpKeep(pose->vtxArrayPos, file->bufferPosNum * sizeof(Vec));
    animPoseInterpKeep(pose->bufferVtxNrm, file->bufferNrmNum * sizeof(Vec));
    animPoseInterpKeep(pose->vtxArrayNrm, file->bufferNrmNum * sizeof(Vec));
    animPoseInterpKeep(pose->bufferGroupVisibility, file->bufferVisibilityNum);
    animPoseInterpKeep(pose->bufferNode, file->bufferNodeNum * 4);
    animPoseInterpKeep(pose->nodes, file->bufferNodeNum * 4);
    animPoseInterpKeep(pose->bufferTexAnimEntries, file->bufferTexAnimNum * sizeof(AnimTexMtx));
    /* the world positions and matrices it exports (dispProc), which logic reads */
    if (pose->worldPositions != NULL) {
        animPoseInterpKeep(*pose->worldPositions, file->groupCount * sizeof(Vec));
    }
    if (pose->worldMatrices != NULL) {
        animPoseInterpKeep(*pose->worldMatrices, file->groupCount * sizeof(Mtx));
    }
}

/* After it: the buffers, then the pose table, as they were. (Aurora draws from these buffers on its FIFO thread,
 * behind the game: interp_aurora.c waits for it to catch up before this, #118.) */
void animPoseInterpEnd(void) {
    size_t at = 0;
    gAnimPoseInterpChanged = 0;
    while (at < sInterpUsed) {
        void* p;
        size_t n;
        memcpy(&p, sInterpKept + at, sizeof(void*));
        memcpy(&n, sInterpKept + at + sizeof(void*), sizeof(size_t));
        if (gAnimPoseInterpCount && memcmp(p, sInterpKept + at + sizeof(void*) + sizeof(size_t), n) != 0) {
            gAnimPoseInterpChanged++;
        }
        memcpy(p, sInterpKept + at + sizeof(void*) + sizeof(size_t), n);
        at += sizeof(void*) + sizeof(size_t) + n;
    }
    memcpy(wp->poses, sInterpPoses, wp->totalPoses * sizeof(AnimationPose));
    sInterpReleasing = TRUE;
    while (sInterpReleaseCount > 0) {
        animPoseRelease(sInterpReleases[--sInterpReleaseCount]);
    }
    sInterpReleasing = FALSE;
}
#endif
#if VERSION <= VERSION_DEMO_JP
/**
 * The demo copies the frame buffers through small inline helpers.
 * Kept: writing the copies out as `if (n != 0) memcpy_as4(...)` changes the demo animPoseMain's registers,
 * and calling the helpers from the later versions' animPoseMain changes theirs.
 */
static inline void apmCopy4(void* src, void* dst, s32 count, s32 size) {
    if (count != 0)
        memcpy_as4(dst, src, count * size);
}

/** Copies count bytes of a frame buffer when there are any (demo animPoseMain helper). */
static inline void apmCopy(void* src, void* dst, s32 count) {
    if (count != 0)
        memcpy(dst, src, count);
}

/**
 * Copies count elements of size bytes from src to dst, 4 bytes at a time,
 * when there are any (demo animPoseMain helper).
 */
static inline void apmCopyTo(void* dst, void* src, s32 count, s32 size) {
    if (count != 0)
        memcpy_as4(dst, src, count * size);
}

/** the demo converts the s8 deltas with plain casts (no fast-cast setup) and walks the keyframes and deltas by index */
void PORT_HOOKABLE(animPoseMain)(s32 poseId) {
    PORT_POSE_GUARD(poseId, )
    s32 frame;
    s32 nA;
    s32 nB;
    s32 nD;
    s32 nextFrame;
    s32 k;
    AnimKeyframe* kf;
    s32 i;
    s32 j;
    s32 n;
    AnimationPoseData* file;
    AnimData* anim;
    AnimationPose* poses;
    u8* grpB;
    u8* grpA;
    u8* q;
    f32 key;
    u8* v;
    u8* d;
    AnimTexDelta* td;
    AnimationPose* pose;
    s32 loop;
    s32 cnt;
    s32 b;
    s32 nC;
    s32 nE;
    f32 t;
    f32 f;
    f32 cur;
    f32 start;
    f32 len;
    f32 tm;
    f32 dt;
    f32 s;
    f32 t2;
    f32 t3;
    s64 ms;
    s32 paperId;

    poses = wp->poses;
    pose = &poses[poseId];
    file = animPoseGetBaseData(pose);
    anim = file->anims[pose->animId].data;
    if ((s32)wp->useFloatScratch != 0) {
        grpA = (u8*)wp->vtxArrayPos;
        grpB = (u8*)wp->vtxArrayNrm;
    } else {
        grpA = (u8*)pose->vtxArrayPos;
        grpB = (u8*)pose->vtxArrayNrm;
    }
#ifdef TARGET_PC
    if (portInterpInBetween()) {
        animPoseInterpKeepBuffers(poseId, pose, file);
    }
#endif
    paperId = pose->paperId;
    if (paperId != -1 && !(animPoseGetAnimPosePtr(paperId)->typeFlags & ANIM_POSE_TYPE_SHARED_PAPER)) {
        animPoseMain(paperId);
    }
    if (anim == NULL)
        return;
    loop = *(s32*)anim->loopInfo;
    if (pose->type == 0) {
        ms = OSTicksToMilliseconds(gp->renderFieldTime);
    } else {
        ms = OSTicksToMilliseconds(gp->renderTime);
    }
    tm = (f32)(u64)(ms - pose->localTime);
    pose->rawFrame = 60.0f * tm / 1000.0f;
    pose->rawFrame *= pose->localTimeRate;
    cur = pose->rawFrame;
    f = anim->loopInfo[2];
    start = anim->loopInfo[1];
    len = f - start;
    if (0.0f == len) {
        pose->loopTime = cur - start;
    } else if (loop != 0) {
        tm = cur - start;
        if (tm < 0.0f) {
            pose->loopTime = 0.0f;
        } else {
            pose->loopTime = tm / len;
            start = cur - (f32)(s32)pose->loopTime * len;
        }
    } else if (cur < start) {
        pose->loopTime = 0.0f;
    } else if (cur > f) {
        pose->loopTime = (cur - start) / len;
        start = f;
    } else {
        pose->loopTime = (cur - start) / len;
        start = cur;
    }
    pose->localFrame = start;
    key = pose->localFrame;
    cnt = anim->keyframeCount;
    q = (u8*)anim->keyframes;
    for (i = 0; i < cnt; q += 0x2c, i++) {
        if (*(f32*)q > key)
            break;
    }
    pose->keyframeIdx = i - 1;
    pose->nextKeyframeIdx = pose->keyframeIdx + 1;
    key = pose->localFrame;
    q = (u8*)anim->valueKeys;
    cnt = anim->valueKeyCount;
    for (i = 0; i < cnt; q += 8, i++) {
        if (*(f32*)q > key)
            break;
    }
    pose->valueKeyIdx = i - 1;
    pose->nextValueKeyIdx = pose->valueKeyIdx + 1;
    if (loop == 0) {
        if (pose->nextKeyframeIdx >= anim->keyframeCount)
            pose->nextKeyframeIdx = pose->keyframeIdx;
        if (pose->nextValueKeyIdx >= anim->valueKeyCount)
            pose->nextValueKeyIdx = pose->valueKeyIdx;
    }
    pose->curKeyValue = anim->valueKeys[pose->valueKeyIdx].value;
    start = anim->keyframes[pose->keyframeIdx].time;
    tm = pose->localFrame - start;
    if (loop != 0) {
        if (pose->nextKeyframeIdx >= anim->keyframeCount) {
            pose->nextKeyframeIdx = 0;
            len = anim->loopInfo[2] - anim->keyframes[pose->keyframeIdx].time;
        } else {
            len = anim->keyframes[pose->nextKeyframeIdx].time - start;
        }
    } else {
        len = anim->keyframes[pose->nextKeyframeIdx].time - start;
    }
    if (0.0f == len) {
        pose->keyframeBlend = 0.0f;
    } else {
        pose->keyframeBlend = tm / len;
    }
    frame = pose->keyframeIdx;
    nextFrame = pose->nextKeyframeIdx;
    t = pose->keyframeBlend;
    nA = file->bufferPosNum;
    nB = file->bufferNrmNum;
    nC = file->bufferVisibilityNum;
    nD = file->bufferNodeNum;
    nE = file->bufferTexAnimNum;
    if (pose->lastFrameZero != frame) {
        if (pose->lastFrameZero == -1 || pose->lastFrameZero > frame) {
            apmCopy4((u8*)file->bufferVtxPos, (u8*)pose->bufferVtxPos, nA, sizeof(Vec));
            apmCopy4((u8*)file->nrmVtxBuffer, (u8*)pose->bufferVtxNrm, nB, sizeof(Vec));
            apmCopy(file->groupVisibility, pose->bufferGroupVisibility, nC);
            apmCopy4((u8*)file->nodeData, (u8*)pose->bufferNode, nD, 4);
            apmCopy4((u8*)file->texAnimEntries, (u8*)pose->bufferTexAnimEntries, nE, sizeof(AnimTexMtx));
            if (pose->lastFrameZero == -1)
                pose->lastFrameZero = 0;
            s = 0.0625f;
            for (k = 0; k <= frame; k++) {
                kf = &anim->keyframes[k];
                {
                    u8* delta;
                    u8* pos;
                    pos = (u8*)pose->bufferVtxPos;
                    delta = anim->vtxPosDeltas + kf->vtxPosStart * 4;
                    n = kf->vtxPosCount;
                    for (j = 0; j < n; j++, delta += 4) {
                        pos += delta[0] * sizeof(Vec);
                        ((Vec*)pos)->x += s * (f32)(s8)delta[1];
                        ((Vec*)pos)->y += s * (f32)(s8)delta[2];
                        ((Vec*)pos)->z += s * (f32)(s8)delta[3];
                    }
                }
                {
                    u8* delta;
                    u8* nrm;
                    nrm = (u8*)pose->bufferVtxNrm;
                    delta = anim->vtxNrmDeltas + kf->vtxNrmStart * 4;
                    n = kf->vtxNrmCount;
                    for (j = 0; j < n; j++, delta += 4) {
                        nrm += delta[0] * sizeof(Vec);
                        ((Vec*)nrm)->x += s * (f32)(s8)delta[1];
                        ((Vec*)nrm)->y += s * (f32)(s8)delta[2];
                        ((Vec*)nrm)->z += s * (f32)(s8)delta[3];
                    }
                }
                {
                    u8* delta;
                    u8* vis;
                    vis = (u8*)pose->bufferGroupVisibility;
                    delta = anim->visDeltas + kf->visStart * 2;
                    n = kf->visCount;
                    for (j = 0; j < n; j++, delta += 2) {
                        vis += delta[0];
                        vis[0] += delta[1];
                    }
                }
                {
                    u8* delta;
                    u8* node;
                    node = (u8*)pose->bufferNode;
                    delta = anim->nodeDeltas + kf->nodeStart * 4;
                    n = kf->nodeCount;
                    for (j = 0; j < n; j++, delta += 4) {
                        node += delta[0] * 4;
                        *(f32*)node += s * (f32)(s8)delta[1];
                    }
                }
                {
                    u8* tex;
                    tex = (u8*)pose->bufferTexAnimEntries;
                    td = &anim->texDeltas[kf->texStart];
                    n = kf->texCount;
                    for (j = 0; j < n; j++, td++) {
                        tex += td->step * sizeof(AnimTexMtx);
                        tex[0] = tex[0] + td->bindAdd;
                        ((AnimTexMtx*)tex)->transS += td->transS;
                        ((AnimTexMtx*)tex)->transT += td->transT;
                    }
                }
            }
        } else if (pose->lastFrameZero < frame) {
            s = 0.0625f;
            for (k = pose->lastFrameZero + 1; k <= frame; k++) {
                kf = &anim->keyframes[k];
                {
                    u8* delta;
                    u8* pos;
                    pos = (u8*)pose->bufferVtxPos;
                    delta = anim->vtxPosDeltas + kf->vtxPosStart * 4;
                    n = kf->vtxPosCount;
                    for (j = 0; j < n; j++, delta += 4) {
                        pos += delta[0] * sizeof(Vec);
                        ((Vec*)pos)->x += s * (f32)(s8)delta[1];
                        ((Vec*)pos)->y += s * (f32)(s8)delta[2];
                        ((Vec*)pos)->z += s * (f32)(s8)delta[3];
                    }
                }
                {
                    u8* delta;
                    u8* nrm;
                    nrm = (u8*)pose->bufferVtxNrm;
                    delta = anim->vtxNrmDeltas + kf->vtxNrmStart * 4;
                    n = kf->vtxNrmCount;
                    for (j = 0; j < n; j++, delta += 4) {
                        nrm += delta[0] * sizeof(Vec);
                        ((Vec*)nrm)->x += s * (f32)(s8)delta[1];
                        ((Vec*)nrm)->y += s * (f32)(s8)delta[2];
                        ((Vec*)nrm)->z += s * (f32)(s8)delta[3];
                    }
                }
                {
                    u8* delta;
                    u8* vis;
                    vis = (u8*)pose->bufferGroupVisibility;
                    delta = anim->visDeltas + kf->visStart * 2;
                    n = kf->visCount;
                    for (j = 0; j < n; j++, delta += 2) {
                        vis += delta[0];
                        vis[0] += delta[1];
                    }
                }
                {
                    u8* delta;
                    u8* node;
                    node = (u8*)pose->bufferNode;
                    delta = anim->nodeDeltas + kf->nodeStart * 4;
                    n = kf->nodeCount;
                    for (j = 0; j < n; j++, delta += 4) {
                        node += delta[0] * 4;
                        *(f32*)node += s * (f32)(s8)delta[1];
                    }
                }
                {
                    u8* tex;
                    tex = (u8*)pose->bufferTexAnimEntries;
                    td = &anim->texDeltas[kf->texStart];
                    n = kf->texCount;
                    for (j = 0; j < n; j++, td++) {
                        tex += td->step * sizeof(AnimTexMtx);
                        tex[0] = tex[0] + td->bindAdd;
                        ((AnimTexMtx*)tex)->transS += td->transS;
                        ((AnimTexMtx*)tex)->transT += td->transT;
                    }
                }
            }
        }
    } else {
        if (pose->lastFrameTime > t)
            pose->lastFrameTime = 0.0f;
    }
    if (frame == nextFrame) {
        apmCopyTo(grpA, (u8*)pose->bufferVtxPos, nA, sizeof(Vec));
        apmCopyTo(grpB, (u8*)pose->bufferVtxNrm, nB, sizeof(Vec));
        apmCopyTo((u8*)pose->nodes, (u8*)pose->bufferNode, nD, 4);
    } else if (frame <= nextFrame) {
        kf = &anim->keyframes[nextFrame];
        s = 0.0625f * t;
        d = anim->vtxPosDeltas + kf->vtxPosStart * 4;
        v = (u8*)pose->bufferVtxPos;
        n = kf->vtxPosCount;
        apmCopyTo(grpA, v, nA, sizeof(Vec));
        v = grpA;
        for (j = 0; j < n; j++, d += 4) {
            v += d[0] * sizeof(Vec);
            ((Vec*)v)->x += (f32)(s8)d[1] * s;
            ((Vec*)v)->y += (f32)(s8)d[2] * s;
            ((Vec*)v)->z += (f32)(s8)d[3] * s;
        }
        d = anim->vtxNrmDeltas + kf->vtxNrmStart * 4;
        v = (u8*)pose->bufferVtxNrm;
        n = kf->vtxNrmCount;
        apmCopyTo(grpB, v, nB, sizeof(Vec));
        v = grpB;
        for (j = 0; j < n; j++, d += 4) {
            v += d[0] * sizeof(Vec);
            ((Vec*)v)->x += (f32)(s8)d[1] * s;
            ((Vec*)v)->y += (f32)(s8)d[2] * s;
            ((Vec*)v)->z += (f32)(s8)d[3] * s;
        }
        d = anim->nodeDeltas + kf->nodeStart * 4;
        v = (u8*)pose->bufferNode;
        dt = anim->keyframes[nextFrame].time - anim->keyframes[frame].time;
        n = kf->nodeCount;
        apmCopyTo((u8*)pose->nodes, v, nD, 4);
        v = (u8*)pose->nodes;
        for (j = 0; j < n; j++, d += 4) {
            b = (s8)d[3];
            v += d[0] * 4;
            if (b < 0x59 && b > -0x59) {
                f32 hb;

                t2 = t * t;
                t3 = apmMul(t, t2);
                hb = -2.0f * t3 + 3.0f * t2;
                *(f32*)v = *(f32*)v + ((t + (t3 - 2.0f * t2)) * (dt * tanfTbl[(s8)d[2] + 0x59]) +
                                       hb * (0.0625f * (f32)(s8)d[1]) +
                                       (t3 - t2) * (dt * tanfTbl[b + 0x59]));
            }
        }
    }
    pose->lastFrameZero = frame;
    pose->lastFrameTime = t;
    if (pose->flags & ANIM_POSE_FLAG_PERA) {
        CameraEntry* cam = camGetPtr(CAMERA_3D);
        f = 57.29579f * (f32)atan2(-(cam->cameraAt.x - cam->cameraPos.x), -(cam->cameraAt.z - cam->cameraPos.z));
#ifdef TARGET_PC
        f -= portFlip3dPoseYaw(); /* Flip to 3D: an NPC keeps its 2D facing (port/flip3d.h) */
#endif
        while (f < -360.0f)
            f += 360.0f;
        while (f >= 360.0f)
            f -= 360.0f;
        if (f < 0.0f)
            f += 360.0f;
        f -= pose->rotationY;
        while (f < -360.0f)
            f += 360.0f;
        while (f >= 360.0f)
            f -= 360.0f;
        if ((f > 90.0f && f <= 270.0f) || (f < -90.0f && f >= -270.0f)) {
            pose->scaleZFlip = -1.0f;
        } else {
            pose->scaleZFlip = 1.0f;
        }
    }
}
#else
/**
 * Advances pose poseId to the current time and evaluates its animation:
 * works out the frame (at the pose's time rate, looping by the animation's loop range and counting loops),
 * then decodes the keyframes into the pose's node transforms, vertex positions and normals,
 * texture animation and group visibility, blending towards the next keyframe.
 * A pose's own paper overlay is evaluated first.
 */
void PORT_HOOKABLE(animPoseMain)(s32 poseId) {
    PORT_POSE_GUARD(poseId, )
    s32 frame;
    s32 nA;
    s32 nB;
    s32 nD;
    s32 nextFrame;
    AnimKeyframe* kf;
    AnimKeyframe* kfEnd;
    s32 i;
    AnimationPoseData* file;
    AnimData* anim;
    AnimationPose* poses;
    u8* grpB;
    u8* grpA;
    u8* q;
    f32 key;
    u8* v;
    f32 x;
    f32 y;
    AnimationPose* pose;
    f32 z;
    s32 loop;
    s32 cnt;
    s32 b;
    s32 nC;
    s32 nE;
    f32 t;
    f32 f;
    f32 cur;
    f32 start;
    f32 len;
    f32 tm;
    f32 dt;
    f32 s;
    f32 t2;
    f32 t3;
    u8* p;
    s64 ms;
    s32 paperId;

    poses = wp->poses;
    pose = &poses[poseId];
    file = animPoseGetBaseData(pose);
    anim = file->anims[pose->animId].data;
    OSInitFastCast();
    if ((s32)wp->useFloatScratch != 0) {
        grpA = (u8*)wp->vtxArrayPos;
        grpB = (u8*)wp->vtxArrayNrm;
    } else {
        grpA = (u8*)pose->vtxArrayPos;
        grpB = (u8*)pose->vtxArrayNrm;
    }
#ifdef TARGET_PC
    if (portInterpInBetween()) {
        animPoseInterpKeepBuffers(poseId, pose, file);
    }
#endif
    paperId = pose->paperId;
    if (paperId != -1 && !(animPoseGetAnimPosePtr(paperId)->typeFlags & ANIM_POSE_TYPE_SHARED_PAPER)) {
        animPoseMain(paperId);
    }
    if (anim == NULL)
        return;
    loop = *(s32*)anim->loopInfo;
    if (pose->type == 0) {
        ms = OSTicksToMilliseconds(gp->renderFieldTime);
    } else {
        ms = OSTicksToMilliseconds(gp->renderTime);
    }
    tm = (f32)(u64)(ms - pose->localTime);
    pose->rawFrame = 60.0f * tm / 1000.0f;
    pose->rawFrame *= pose->localTimeRate;
    cur = pose->rawFrame;
    f = anim->loopInfo[2];
    start = anim->loopInfo[1];
    len = f - start;
    if (0.0f == len) {
        pose->loopTime = cur - start;
    } else if (loop != 0) {
        tm = cur - start;
        if (tm < 0.0f) {
            pose->loopTime = 0.0f;
        } else {
            pose->loopTime = tm / len;
            start = cur - (f32)(s32)pose->loopTime * len;
        }
    } else if (cur < start) {
        pose->loopTime = 0.0f;
    } else if (cur > f) {
        pose->loopTime = (cur - start) / len;
        start = f;
    } else {
        pose->loopTime = (cur - start) / len;
        start = cur;
    }
    pose->localFrame = start;
    key = pose->localFrame;
    cnt = anim->keyframeCount;
    q = (u8*)anim->keyframes;
    for (i = 0; i < cnt; q += 0x2c, i++) {
        if (*(f32*)q > key)
            break;
    }
    pose->keyframeIdx = i - 1;
    pose->nextKeyframeIdx = pose->keyframeIdx + 1;
    key = pose->localFrame;
    q = (u8*)anim->valueKeys;
    cnt = anim->valueKeyCount;
    for (i = 0; i < cnt; q += 8, i++) {
        if (*(f32*)q > key)
            break;
    }
    pose->valueKeyIdx = i - 1;
    pose->nextValueKeyIdx = pose->valueKeyIdx + 1;
    if (loop == 0) {
        if (pose->nextKeyframeIdx >= anim->keyframeCount)
            pose->nextKeyframeIdx = pose->keyframeIdx;
        if (pose->nextValueKeyIdx >= anim->valueKeyCount)
            pose->nextValueKeyIdx = pose->valueKeyIdx;
    }
    pose->curKeyValue = anim->valueKeys[pose->valueKeyIdx].value;
    start = anim->keyframes[pose->keyframeIdx].time;
    tm = pose->localFrame - start;
    if (loop != 0) {
        if (pose->nextKeyframeIdx >= anim->keyframeCount) {
            pose->nextKeyframeIdx = 0;
            len = anim->loopInfo[2] - anim->keyframes[pose->keyframeIdx].time;
        } else {
            len = anim->keyframes[pose->nextKeyframeIdx].time - start;
        }
    } else {
        len = anim->keyframes[pose->nextKeyframeIdx].time - start;
    }
    if (0.0f == len) {
        pose->keyframeBlend = 0.0f;
    } else {
        pose->keyframeBlend = tm / len;
    }
    frame = pose->keyframeIdx;
    nextFrame = pose->nextKeyframeIdx;
    t = pose->keyframeBlend;
    nA = file->bufferPosNum;
    nB = file->bufferNrmNum;
    nC = file->bufferVisibilityNum;
    nD = file->bufferNodeNum;
    nE = file->bufferTexAnimNum;
    if (pose->lastFrameZero != frame) {
        if (pose->lastFrameZero == -1 || pose->lastFrameZero > frame) {
            kfEnd = &anim->keyframes[frame] + 1;
            kf = anim->keyframes;
            if (nA != 0)
                memcpy_as4((u8*)pose->bufferVtxPos, (u8*)file->bufferVtxPos, nA * sizeof(Vec));
            if (nB != 0)
                memcpy_as4((u8*)pose->bufferVtxNrm, (u8*)file->nrmVtxBuffer, nB * sizeof(Vec));
            if (nC != 0)
                memcpy(pose->bufferGroupVisibility, file->groupVisibility, nC);
            if (nD != 0)
                memcpy_as4((u8*)pose->bufferNode, (u8*)file->nodeData, nD * 4);
            if (nE != 0)
                memcpy_as4((u8*)pose->bufferTexAnimEntries, (u8*)file->texAnimEntries, nE * sizeof(AnimTexMtx));
            if (pose->lastFrameZero == -1)
                pose->lastFrameZero = 0;
            s = 0.0625f;
            for (; kf < kfEnd; kf++) {
                {
                    u8* d;
                    u8* e;
                    v = (u8*)pose->bufferVtxPos;
                    d = anim->vtxPosDeltas + kf->vtxPosStart * 4;
                    e = d + kf->vtxPosCount * 4;
                    for (; d < e; d += 4) {
                        v += d[0] * sizeof(Vec);
                        x = __OSs8tof32((s8*)(d + 1));
                        y = __OSs8tof32((s8*)(d + 2));
                        z = __OSs8tof32((s8*)(d + 3));
                        ((Vec*)v)->x += s * x;
                        ((Vec*)v)->y += s * y;
                        ((Vec*)v)->z += s * z;
                    }
                }
                {
                    u8* d;
                    u8* e;
                    v = (u8*)pose->bufferVtxNrm;
                    d = anim->vtxNrmDeltas + kf->vtxNrmStart * 4;
                    e = d + kf->vtxNrmCount * 4;
                    for (; d < e; d += 4) {
                        v += d[0] * sizeof(Vec);
                        x = __OSs8tof32((s8*)(d + 1));
                        y = __OSs8tof32((s8*)(d + 2));
                        z = __OSs8tof32((s8*)(d + 3));
                        ((Vec*)v)->x += s * x;
                        ((Vec*)v)->y += s * y;
                        ((Vec*)v)->z += s * z;
                    }
                }
                {
                    u8* d;
                    u8* e;
                    s8* vis;
                    vis = pose->bufferGroupVisibility;
                    d = anim->visDeltas + kf->visStart * 2;
                    e = d + kf->visCount * 2;
                    for (; d < e; d += 2) {
                        vis += d[0];
                        vis[0] += d[1];
                    }
                }
                {
                    u8* d;
                    u8* e;
                    v = (u8*)pose->bufferNode;
                    d = anim->nodeDeltas + kf->nodeStart * 4;
                    e = d + kf->nodeCount * 4;
                    for (; d < e; d += 4) {
                        v += d[0] * 4;
                        x = __OSs8tof32((s8*)(d + 1));
                        *(f32*)v += s * x;
                    }
                }
                {
                    u8* d;
                    u8* e;
                    v = (u8*)pose->bufferTexAnimEntries;
                    d = (u8*)&anim->texDeltas[kf->texStart];
                    e = d + kf->texCount * sizeof(AnimTexDelta);
                    for (; d < e; d += sizeof(AnimTexDelta)) {
                        v += d[0] * sizeof(AnimTexMtx);
                        v[0] += d[1];
                        ((AnimTexMtx*)v)->transS += ((AnimTexDelta*)d)->transS;
                        ((AnimTexMtx*)v)->transT += ((AnimTexDelta*)d)->transT;
                    }
                }
            }
        } else if (pose->lastFrameZero < frame) {
            kf = &anim->keyframes[pose->lastFrameZero + 1];
            kfEnd = &anim->keyframes[frame + 1];
            s = 0.0625f;
            for (; kf < kfEnd; kf++) {
                {
                    u8* d;
                    u8* e;
                    v = (u8*)pose->bufferVtxPos;
                    d = anim->vtxPosDeltas + kf->vtxPosStart * 4;
                    e = d + kf->vtxPosCount * 4;
                    for (; d < e; d += 4) {
                        v += d[0] * sizeof(Vec);
                        x = __OSs8tof32((s8*)(d + 1));
                        y = __OSs8tof32((s8*)(d + 2));
                        z = __OSs8tof32((s8*)(d + 3));
                        ((Vec*)v)->x += s * x;
                        ((Vec*)v)->y += s * y;
                        ((Vec*)v)->z += s * z;
                    }
                }
                {
                    u8* d;
                    u8* e;
                    v = (u8*)pose->bufferVtxNrm;
                    d = anim->vtxNrmDeltas + kf->vtxNrmStart * 4;
                    e = d + kf->vtxNrmCount * 4;
                    for (; d < e; d += 4) {
                        v += d[0] * sizeof(Vec);
                        x = __OSs8tof32((s8*)(d + 1));
                        y = __OSs8tof32((s8*)(d + 2));
                        z = __OSs8tof32((s8*)(d + 3));
                        ((Vec*)v)->x += s * x;
                        ((Vec*)v)->y += s * y;
                        ((Vec*)v)->z += s * z;
                    }
                }
                {
                    u8* d;
                    u8* e;
                    s8* vis;
                    vis = pose->bufferGroupVisibility;
                    d = anim->visDeltas + kf->visStart * 2;
                    e = d + kf->visCount * 2;
                    for (; d < e; d += 2) {
                        vis += d[0];
                        vis[0] += d[1];
                    }
                }
                {
                    u8* d;
                    u8* e;
                    v = (u8*)pose->bufferNode;
                    d = anim->nodeDeltas + kf->nodeStart * 4;
                    e = d + kf->nodeCount * 4;
                    for (; d < e; d += 4) {
                        v += d[0] * 4;
                        x = __OSs8tof32((s8*)(d + 1));
                        *(f32*)v += s * x;
                    }
                }
                {
                    u8* d;
                    u8* e;
                    v = (u8*)pose->bufferTexAnimEntries;
                    d = (u8*)&anim->texDeltas[kf->texStart];
                    e = d + kf->texCount * sizeof(AnimTexDelta);
                    for (; d < e; d += sizeof(AnimTexDelta)) {
                        v += d[0] * sizeof(AnimTexMtx);
                        v[0] += d[1];
                        ((AnimTexMtx*)v)->transS += ((AnimTexDelta*)d)->transS;
                        ((AnimTexMtx*)v)->transT += ((AnimTexDelta*)d)->transT;
                    }
                }
            }
        }
    } else {
        if (pose->lastFrameTime > t)
            pose->lastFrameTime = 0.0f;
    }
    if (frame == nextFrame) {
        if (nA != 0)
            memcpy_as4(grpA, (u8*)pose->bufferVtxPos, nA * sizeof(Vec));
        if (nB != 0)
            memcpy_as4(grpB, (u8*)pose->bufferVtxNrm, nB * sizeof(Vec));
        if (nD != 0)
            memcpy_as4((u8*)pose->nodes, (u8*)pose->bufferNode, nD * 4);
    } else if (frame <= nextFrame) {
        AnimKeyframe* nextKf;
        nextKf = &anim->keyframes[nextFrame];
        {
            u8* d;
            u8* e;
            s = 0.0625f * t;
            v = grpA;
            d = anim->vtxPosDeltas + nextKf->vtxPosStart * 4;
            e = d + nextKf->vtxPosCount * 4;
            p = (u8*)pose->bufferVtxPos;
            if (nA != 0)
                memcpy_as4(grpA, p, nA * sizeof(Vec));
            for (; d < e; d += 4) {
                v += d[0] * sizeof(Vec);
                x = __OSs8tof32((s8*)(d + 1));
                y = __OSs8tof32((s8*)(d + 2));
                z = __OSs8tof32((s8*)(d + 3));
                ((Vec*)v)->x += x * s;
                ((Vec*)v)->y += y * s;
                ((Vec*)v)->z += z * s;
            }
        }
        {
            u8* d;
            u8* e;
            u8* nrm;
            nrm = grpB;
            d = anim->vtxNrmDeltas + nextKf->vtxNrmStart * 4;
            e = d + nextKf->vtxNrmCount * 4;
            p = (u8*)pose->bufferVtxNrm;
            if (nB != 0)
                memcpy_as4(grpB, p, nB * sizeof(Vec));
            for (; d < e; d += 4) {
                nrm += d[0] * sizeof(Vec);
                x = __OSs8tof32((s8*)(d + 1));
                y = __OSs8tof32((s8*)(d + 2));
                z = __OSs8tof32((s8*)(d + 3));
                ((Vec*)nrm)->x += x * s;
                ((Vec*)nrm)->y += y * s;
                ((Vec*)nrm)->z += z * s;
            }
        }
        {
            u8* d;
            u8* e;
            u8* node;
            d = anim->nodeDeltas + nextKf->nodeStart * 4;
            e = d + nextKf->nodeCount * 4;
            dt = anim->keyframes[nextFrame].time - anim->keyframes[frame].time;
            p = (u8*)pose->bufferNode;
            node = (u8*)pose->nodes;
            if (nD != 0)
                memcpy_as4(node, p, nD * 4);
            for (; d < e; d += 4) {
                b = (s8)d[3];
                node += d[0] * 4;
                if (b < 0x59 && b > -0x59) {
                    f32 h;
                    x = __OSs8tof32((s8*)(d + 1));
                    t2 = t * t;
                    t3 = apmMul(t, t2);
                    h = -2.0f * t3 + 3.0f * t2;
                    *(f32*)node = *(f32*)node + ((t + (t3 - 2.0f * t2)) * (dt * ANIM_OUT_TANGENT((s8)d[2] + 0x59)) +
                                                 h * (0.0625f * x) +
                                                 (t3 - t2) * (dt * tanfTbl[b + 0x59]));
                }
            }
        }
    }
    pose->lastFrameZero = frame;
    pose->lastFrameTime = t;
    if (pose->flags & ANIM_POSE_FLAG_PERA) {
        CameraEntry* cam = camGetPtr(CAMERA_3D);
        f = 57.29579f * (f32)atan2(-(cam->cameraAt.x - cam->cameraPos.x), -(cam->cameraAt.z - cam->cameraPos.z));
#ifdef TARGET_PC
        f -= portFlip3dPoseYaw(); /* Flip to 3D: an NPC keeps its 2D facing (port/flip3d.h) */
#endif
        while (f < -360.0f)
            f += 360.0f;
        while (f >= 360.0f)
            f -= 360.0f;
        if (f < 0.0f)
            f += 360.0f;
        f -= pose->rotationY;
        while (f < -360.0f)
            f += 360.0f;
        while (f >= 360.0f)
            f -= 360.0f;
        if ((f > 90.0f && f <= 270.0f) || (f < -90.0f && f >= -270.0f)) {
            pose->scaleZFlip = -1.0f;
        } else {
            pose->scaleZFlip = 1.0f;
        }
    }
}

#endif

#if VERSION <= VERSION_DEMO_JP
/** the demo always builds every matrix and concatenates them all */
static void pushGXModelMtx_TransformNode__(AnimPoseNode* node) {
    Mtx trans, scale, rot, tmp;
    Mtx sc1, sc2, sc3;
    Mtx rc1, rc2, rc3;

    PSMTXTrans(trans, node->translation.x, node->translation.y, node->translation.z);
    PSMTXScale(scale, node->scale.x, node->scale.y, node->scale.z);
    if (0.0f != node->scaleCenter.x || 0.0f != node->scaleCenter.y || 0.0f != node->scaleCenter.z) {
        PSMTXTrans(sc2, -node->scaleCenter.x, -node->scaleCenter.y, -node->scaleCenter.z);
        PSMTXTrans(sc1, node->scaleCenter.x, node->scaleCenter.y, node->scaleCenter.z);
        PSMTXTrans(sc3, node->scaleTranslation.x, node->scaleTranslation.y, node->scaleTranslation.z);
        PSMTXConcat(sc3, sc1, tmp);
        PSMTXConcat(tmp, scale, tmp);
        PSMTXConcat(tmp, sc2, scale);
    }
    PSMTXIdentity(rot);
    if (2.0f * node->rot1.z) {
        PSMTXRotRad(tmp, 'z', 0.017453292f * (2.0f * node->rot1.z));
        PSMTXConcat(rot, tmp, rot);
    }
    if (2.0f * node->rot1.y) {
        PSMTXRotRad(tmp, 'y', 0.017453292f * (2.0f * node->rot1.y));
        PSMTXConcat(rot, tmp, rot);
    }
    if (2.0f * node->rot1.x) {
        PSMTXRotRad(tmp, 'x', 0.017453292f * (2.0f * node->rot1.x));
        PSMTXConcat(rot, tmp, rot);
    }
    if (0.0f != node->rotationCenter.x || 0.0f != node->rotationCenter.y || 0.0f != node->rotationCenter.z) {
        PSMTXTrans(rc2, -node->rotationCenter.x, -node->rotationCenter.y, -node->rotationCenter.z);
        PSMTXTrans(rc1, node->rotationCenter.x, node->rotationCenter.y, node->rotationCenter.z);
        PSMTXTrans(rc3, node->rotationTranslation.x, node->rotationTranslation.y, node->rotationTranslation.z);
        PSMTXConcat(rc3, rc1, tmp);
        PSMTXConcat(tmp, rot, rot);
        PSMTXConcat(rot, rc2, rot);
    }
    g_modeling_mtx_lv++;
    g_modeling_mtx = &g_modeling_mtx_stack[g_modeling_mtx_lv];
    PSMTXConcat(trans, rot, tmp);
    PSMTXConcat(tmp, scale, trans);
    PSMTXConcat(g_modeling_mtx_stack[g_modeling_mtx_lv - 1], trans, g_modeling_mtx_stack[g_modeling_mtx_lv]);
}

/**
 * Pushes the modelling matrix of a joint node (translation, two rotations and a scale,
 * cancelling the parent's scale): demo version, which always builds and concatenates every matrix.
 */
static void pushGXModelMtx_JointNode__(AnimPoseNode* node, f32 sx, f32 sy, f32 sz) {
    Mtx trans, scale, iscale, rot, tmp;

    PSMTXTrans(trans, node->translation.x, node->translation.y, node->translation.z);
    if (sx && sy && sz) {
        PSMTXScale(iscale, 1.0f / sx, 1.0f / sy, 1.0f / sz);
    } else {
        PSMTXScale(iscale, 1.0f, 1.0f, 1.0f);
    }
    PSMTXScale(scale, node->scale.x, node->scale.y, node->scale.z);
    PSMTXIdentity(rot);
    if (node->rot2.z) {
        PSMTXRotRad(tmp, 'z', 0.017453292f * node->rot2.z);
        PSMTXConcat(rot, tmp, rot);
    }
    if (node->rot2.y) {
        PSMTXRotRad(tmp, 'y', 0.017453292f * node->rot2.y);
        PSMTXConcat(rot, tmp, rot);
    }
    if (node->rot2.x) {
        PSMTXRotRad(tmp, 'x', 0.017453292f * node->rot2.x);
        PSMTXConcat(rot, tmp, rot);
    }
    if (2.0f * node->rot1.z) {
        PSMTXRotRad(tmp, 'z', 0.017453292f * (2.0f * node->rot1.z));
        PSMTXConcat(rot, tmp, rot);
    }
    if (2.0f * node->rot1.y) {
        PSMTXRotRad(tmp, 'y', 0.017453292f * (2.0f * node->rot1.y));
        PSMTXConcat(rot, tmp, rot);
    }
    if (2.0f * node->rot1.x) {
        PSMTXRotRad(tmp, 'x', 0.017453292f * (2.0f * node->rot1.x));
        PSMTXConcat(rot, tmp, rot);
    }
    g_modeling_mtx_lv++;
    g_modeling_mtx = &g_modeling_mtx_stack[g_modeling_mtx_lv];
    PSMTXConcat(trans, iscale, tmp);
    PSMTXConcat(tmp, rot, tmp);
    PSMTXConcat(tmp, scale, trans);
    PSMTXConcat(g_modeling_mtx_stack[g_modeling_mtx_lv - 1], trans, g_modeling_mtx_stack[g_modeling_mtx_lv]);
}
#else
/**
 * Pushes the modelling matrix of a plain transform node onto the modelling stack:
 * translation, rotation and scale about their pivot points, building only the parts that are not identity.
 */
static void pushGXModelMtx_TransformNode__(AnimPoseNode* node) {
    Mtx trans, scale, rot, tmp;
    Mtx sc1, sc2, sc3;
    Mtx rc1, rc2, rc3;
    MtxPtr p;
    u32 flags;
    f32 sx, sy, sz;
    f32 rx, ry, rz;
    f32 rcx, rcy, rcz;
    f32 scx, scy, scz;
    f32 rtx, rty, rtz;
    f32 stx, sty, stz;
    f32 tx, ty, tz;

    flags = 0;
    tx = node->translation.x;
    ty = node->translation.y;
    tz = node->translation.z;
    sx = node->scale.x;
    sy = node->scale.y;
    sz = node->scale.z;
    rx = 2.0f * node->rot1.x;
    ry = 2.0f * node->rot1.y;
    rz = 2.0f * node->rot1.z;
    rcx = node->rotationCenter.x;
    rcy = node->rotationCenter.y;
    rcz = node->rotationCenter.z;
    scx = node->scaleCenter.x;
    scy = node->scaleCenter.y;
    scz = node->scaleCenter.z;
    rtx = node->rotationTranslation.x;
    rty = node->rotationTranslation.y;
    rtz = node->rotationTranslation.z;
    stx = node->scaleTranslation.x;
    sty = node->scaleTranslation.y;
    stz = node->scaleTranslation.z;

    if (tx || ty || tz) {
        PSMTXTrans(trans, tx, ty, tz);
        flags |= 1;
    }
    if (sx != 1.0f || sy != 1.0f || sz != 1.0f) {
        PSMTXScale(scale, sx, sy, sz);
        flags |= 2;
    }
    if (scx != 0.0f || scy != 0.0f || scz != 0.0f) {
        if (flags & 2) {
            PSMTXTrans(sc2, -scx, -scy, -scz);
            PSMTXTrans(sc1, scx, scy, scz);
            PSMTXTrans(sc3, stx, sty, stz);
            PSMTXConcat(sc3, sc1, tmp);
            PSMTXConcat(tmp, scale, tmp);
            PSMTXConcat(tmp, sc2, scale);
        } else if (stx || sty || stz) {
            PSMTXTrans(scale, stx, sty, stz);
            flags |= 2;
        }
    }
    PSMTXIdentity(rot);
    if (rz) {
        PSMTXRotRad(tmp, 'z', 0.017453292f * rz);
        PSMTXConcat(rot, tmp, rot);
        flags |= 4;
    }
    if (ry) {
        PSMTXRotRad(tmp, 'y', 0.017453292f * ry);
        PSMTXConcat(rot, tmp, rot);
        flags |= 4;
    }
    if (rx) {
        PSMTXRotRad(tmp, 'x', 0.017453292f * rx);
        PSMTXConcat(rot, tmp, rot);
        flags |= 4;
    }
    if (rcx != 0.0f || rcy != 0.0f || rcz != 0.0f) {
        if (flags & 4) {
            PSMTXTrans(rc2, -rcx, -rcy, -rcz);
            PSMTXTrans(rc1, rcx, rcy, rcz);
            PSMTXTrans(rc3, rtx, rty, rtz);
            PSMTXConcat(rc3, rc1, tmp);
            PSMTXConcat(tmp, rot, rot);
            PSMTXConcat(rot, rc2, rot);
        } else if (rtx || rty || rtz) {
            PSMTXTrans(rot, rtx, rty, rtz);
            flags |= 4;
        }
    }
    g_modeling_mtx_lv++;
    g_modeling_mtx = &g_modeling_mtx_stack[g_modeling_mtx_lv];
    switch (flags) {
        case 0:
            PSMTXIdentity(tmp);
            p = tmp;
            break;
        case 1:
            p = trans;
            break;
        case 2:
            p = scale;
            break;
        case 3:
            PSMTXConcat(trans, scale, tmp);
            p = tmp;
            break;
        case 4:
            p = rot;
            break;
        case 5:
            PSMTXConcat(trans, rot, tmp);
            p = tmp;
            break;
        case 6:
            PSMTXConcat(rot, scale, tmp);
            p = tmp;
            break;
        case 7:
            PSMTXConcat(trans, rot, tmp);
            PSMTXConcat(tmp, scale, trans);
            p = trans;
            break;
    }
    PSMTXConcat(g_modeling_mtx_stack[g_modeling_mtx_lv - 1], p, g_modeling_mtx_stack[g_modeling_mtx_lv]);
}
/**
 * Pushes the modelling matrix of a joint node onto the modelling stack:
 * translation, rotations and scale, with the parent's scale cancelled (sx, sy, sz).
 */
static void pushGXModelMtx_JointNode__(AnimPoseNode* node, f32 sx, f32 sy, f32 sz) {
    Mtx trans, scale, iscale, rot, tmp;
    MtxPtr p;
    u32 flags;
    f32 tx, ty, tz;
    f32 nsx, nsy, nsz;
    f32 r1x, r1y, r1z;
    f32 r2x, r2y, r2z;

    tx = node->translation.x;
    ty = node->translation.y;
    tz = node->translation.z;
    nsx = node->scale.x;
    nsy = node->scale.y;
    nsz = node->scale.z;
    r1x = 2.0f * node->rot1.x;
    r1y = 2.0f * node->rot1.y;
    r1z = 2.0f * node->rot1.z;
    r2x = node->rot2.x;
    r2y = node->rot2.y;
    r2z = node->rot2.z;
    flags = 0;

    if (tx || ty || tz) {
        PSMTXTrans(trans, tx, ty, tz);
        flags |= 1;
    }
    if (1.0f != sx || 1.0f != sy || 1.0f == sz) {
        if (sx && sy && sz) {
            PSMTXScale(iscale, 1.0f / sx, 1.0f / sy, 1.0f / sz);
        } else {
            PSMTXScale(iscale, 1.0f, 1.0f, 1.0f);
        }
        flags |= 2;
    }
    if (1.0f != nsx || 1.0f != nsy || 1.0f == nsz) {
        PSMTXScale(scale, nsx, nsy, nsz);
        flags |= 4;
    }
    PSMTXIdentity(rot);
    if (r2z) {
        PSMTXRotRad(tmp, 'z', 0.017453292f * r2z);
        PSMTXConcat(rot, tmp, rot);
        flags |= 8;
    }
    if (r2y) {
        PSMTXRotRad(tmp, 'y', 0.017453292f * r2y);
        PSMTXConcat(rot, tmp, rot);
        flags |= 8;
    }
    if (r2x) {
        PSMTXRotRad(tmp, 'x', 0.017453292f * r2x);
        PSMTXConcat(rot, tmp, rot);
        flags |= 8;
    }
    if (r1z) {
        PSMTXRotRad(tmp, 'z', 0.017453292f * r1z);
        PSMTXConcat(rot, tmp, rot);
        flags |= 8;
    }
    if (r1y) {
        PSMTXRotRad(tmp, 'y', 0.017453292f * r1y);
        PSMTXConcat(rot, tmp, rot);
        flags |= 8;
    }
    if (r1x) {
        PSMTXRotRad(tmp, 'x', 0.017453292f * r1x);
        PSMTXConcat(rot, tmp, rot);
        flags |= 8;
    }
    g_modeling_mtx_lv++;
    g_modeling_mtx = &g_modeling_mtx_stack[g_modeling_mtx_lv];
    switch (flags) {
        case 0:
            PSMTXIdentity(tmp);
            p = tmp;
            break;
        case 1:
            p = trans;
            break;
        case 2:
            p = iscale;
            break;
        case 3:
            PSMTXConcat(trans, iscale, tmp);
            p = tmp;
            break;
        case 4:
            p = scale;
            break;
        case 5:
            PSMTXConcat(trans, scale, tmp);
            p = tmp;
            break;
        case 6:
            PSMTXConcat(iscale, scale, tmp);
            p = tmp;
            break;
        case 7:
            PSMTXConcat(trans, iscale, tmp);
            PSMTXConcat(tmp, scale, trans);
            p = trans;
            break;
        case 8:
            p = rot;
            break;
        case 9:
            PSMTXConcat(trans, rot, tmp);
            p = tmp;
            break;
        case 10:
            PSMTXConcat(iscale, rot, tmp);
            p = tmp;
            break;
        case 11:
            PSMTXConcat(trans, iscale, tmp);
            PSMTXConcat(tmp, rot, trans);
            p = trans;
            break;
        case 12:
            PSMTXConcat(rot, scale, tmp);
            p = tmp;
            break;
        case 13:
            PSMTXConcat(trans, rot, tmp);
            PSMTXConcat(tmp, scale, trans);
            p = trans;
            break;
        case 14:
            PSMTXConcat(iscale, rot, tmp);
            PSMTXConcat(tmp, scale, trans);
            p = trans;
            break;
        case 15:
            PSMTXConcat(trans, iscale, tmp);
            PSMTXConcat(tmp, rot, trans);
            PSMTXConcat(trans, scale, tmp);
            p = tmp;
            break;
    }
    PSMTXConcat(g_modeling_mtx_stack[g_modeling_mtx_lv - 1], p, g_modeling_mtx_stack[g_modeling_mtx_lv]);
}
#endif

static void animSetMaterial_Texture(s32 texCount, s32* texIdRemap, AnimPoseTexEntry* pTexEntries, AnimTexMtx* animEntries, s32 texBindsCapacity, AnimTexBind* texBinds, AnimationTextureFile* texFile);
#ifdef TARGET_PC
/* PC port: stand-ins for a texDataIds entry that names no texture (see ANIM_TEX_ID_OK). */
static AnimPoseTexEntry sAnimNoTexEntry = { 0, -1 }; /* wrapFlags < 0: the texture's own wrap */
static AnimTexMtx sAnimNoTexMtx = { 0, { 0, 0, 0 }, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f }; /* identity */
#endif
#if VERSION <= VERSION_DEMO_JP
/**
 * the demo sets up each texture object, then builds the full texture matrix
 * unless the animation is the identity.
 * The local declaration order is load-bearing: it decides the register colouring (wrapFlags r30, params
 * r23-r29).
 */
static void animSetMaterial_Texture(s32 texCount, s32* texIdRemap, AnimPoseTexEntry* pTexEntries, AnimTexMtx* animEntries, s32 texBindsCapacity, AnimTexBind* texBinds, AnimationTextureFile* texFile) {
    u32 mipmap;
    u32 texId;
    s32 id;
    s32 wrapT;
    TEXDescriptor* desc;
    s32 bindId;
    s32 wrapS;
    s32 i;
    GXTlutObj tlut;
    TEXHeader* hdr;
    GXTexObj obj;
    s32 wrapFlags;
    AnimPoseTexEntry* entry;
    s32 tex2;
    for (i = 0; i < texCount; i++) {
        id = texIdRemap[(u32)((texCount - i) - 1)];
        entry = &pTexEntries[id];
        bindId = entry->bindId + animEntries[id].texBindIdx;
        if ((bindId < 0) || (bindId >= texBindsCapacity)) {
            bindId = 0;
            printf("Error: dispSetTevMode: \203x\201[\203X\203\202\203f\203\213%s \203A\203j\203\201 %s \223\340\202\305 \203t\203\214\201[\203\200\203G\203N\203X\203e\203\223\203V\203\207\203\223\202\314\220\335\222\350\202\252\215s\202\355\202\352\202\304\202\242\202\334\202\267\202\252\201A\212Y\223\226\202\267\202\351\203e\203N\203X\203`\203\203\202\252\202\240\202\350\202\334\202\271\202\361 \nframeExt\224\324\215\206 %d? \202\252\226\263\202\242\202\346\202\244\202\305\202\267\201B\203\202\203f\203\213\202\334\202\275\202\315\203A\203j\203\201\202\311\217C\220\263\202\252\225K\227v\202\305\202\267\201BtextureIdx=%d\n",
                   animPoseGetBaseData(wp->curPose)->fileName,
                   animPoseGetBaseData(wp->curPose)->anims[wp->curPose->animId].name,
                   animEntries[id].texBindIdx, entry->bindId);
        }
        wrapFlags = entry->wrapFlags;
        texId = texBinds[bindId].texId;
        if (texBinds[bindId].texType != 0) {
            continue;
        }
        tex2 = texId; // FAKE: s32 copy after the continue: texId loads into r4 for the first TEXGet, then mr r20,r4 as in the target
        if (TEXGet(*((TEXPalette**)texFile->handle->data), texId)->CLUTHeader) {
            desc = TEXGet(*((TEXPalette**)texFile->handle->data), tex2);
            hdr = desc->textureHeader;
            wrapS = hdr->wrapS;
            wrapT = hdr->wrapT;
            if (wrapFlags >= 0) {
                if (wrapFlags & 4) {
                    wrapS = GX_MIRROR;
                } else {
                    wrapS = wrapFlags;
                    wrapS = wrapS & 1;
                }
                if (wrapFlags & 8) {
                    wrapT = GX_MIRROR;
                } else {
                    wrapT = (wrapFlags >> 1) & 1;
                }
            }
            mipmap = hdr->minLOD != hdr->maxLOD;
            GXInitTlutObj(&tlut, desc->CLUTHeader->data, desc->CLUTHeader->format, desc->CLUTHeader->numEntries);
            GXInitTexObjCI(&obj, ANIM_TEX_DATA(desc->textureHeader->data), desc->textureHeader->width, desc->textureHeader->height, (GXCITexFmt)desc->textureHeader->format, wrapS, wrapT, mipmap, 0);
            hdr = desc->textureHeader;
            GXInitTexObjLOD(&obj, hdr->minFilter, hdr->magFilter, hdr->minLOD, hdr->maxLOD, hdr->LODBias, (GXBool)0, hdr->edgeLODEnable, GX_ANISO_1);
            GXLoadTlut(&tlut, 0);
            GXLoadTexObj(&obj, (GXTexMapID)i);
        } else {
            desc = TEXGet(*((TEXPalette**)texFile->handle->data), tex2);
            hdr = desc->textureHeader;
            wrapS = hdr->wrapS;
            wrapT = hdr->wrapT;
            if (wrapFlags >= 0) {
                if (wrapFlags & 4) {
                    wrapS = GX_MIRROR;
                } else {
                    // FAKE: `!= 0` (same value, wrapFlags & 1 is 0 or 1) leaves a temp beside wrapFlags that lifts it to r30; with the
                    // plain `wrapFlags & 1` the branch becomes a li/bne select, and the two-step form of the CI path keeps wrapFlags at r22
                    wrapS = (wrapFlags & 1) != 0;
                }
                if (wrapFlags & 8) {
                    wrapT = GX_MIRROR;
                } else {
                    wrapT = (wrapFlags >> 1) & 1;
                }
            }
            GXInitTexObj(&obj, ANIM_TEX_TINT(hdr), hdr->width, hdr->height, (GXTexFmt)hdr->format, wrapS, wrapT, hdr->minLOD != hdr->maxLOD);
            hdr = desc->textureHeader;
            GXInitTexObjLOD(&obj, hdr->minFilter, hdr->magFilter, hdr->minLOD, hdr->maxLOD, hdr->LODBias, (GXBool)0, hdr->edgeLODEnable, GX_ANISO_1);
            GXLoadTexObj(&obj, (GXTexMapID)i);
        }
    }
    {
        // FAKE: the texture-matrix pass is a block here rather than an inlined helper (as an inline its counter colours r21 not
        // r22); j is a one-element array (an IRO temp, so j colours r20 and texMtx r21), and the dead gz guard keeps k = 0 from
        // being propagated into j, giving the target's li r22,0 / mr r20,r22 (the guard leaves no code after RA)
        s32 gz;
        s32 texMtx;
        f32 scaleS;
        f32 scaleT;
        f32 transS;
        f32 transT;
        Mtx m;
        AnimTexMtx* anim;
        f32 rotate;
        Mtx tmp;
        s32 j[1];
        s32 k;
        k = 0;
        // FAKE: dead guard (see the block note above); the demos need it, JP builds the same without it
        gz = 0;
        if (gz != 0) {
            k = 0;
        }
        for (j[0] = k; k < texCount; k++, j[0] += 3) {
            anim = &animEntries[texIdRemap[(u32)((texCount - k) - 1)]];
            scaleS = anim->scaleS;
            scaleT = anim->scaleT;
            transS = anim->transS;
            transT = anim->transT;
            rotate = anim->rotate;
            if (scaleS == 1.0f && scaleT == 1.0f && transS == 0.0f && transT == 0.0f && rotate == 0.0f) {
                GXSetTexCoordGen2((GXTexCoordID)k, GX_TG_MTX2x4, (GXTexGenSrc)(GX_TG_TEX0 + k), GX_IDENTITY, (GXBool)0, GX_PTIDENTITY);
                continue;
            }
            PSMTXIdentity(m);
            PSMTXTrans(tmp, 0.5f, 0.5f, 0.0f);
            PSMTXConcat(m, tmp, m);
            PSMTXRotRad(tmp, 'z', 0.017453292f * (-rotate));
            PSMTXConcat(m, tmp, m);
            PSMTXTrans(tmp, -0.5f, -0.5f, 0.0f);
            PSMTXConcat(m, tmp, m);
            PSMTXTrans(tmp, transS, (1.0f - transT) - scaleT, 0.0f);
            PSMTXConcat(m, tmp, m);
            PSMTXScale(tmp, scaleS, scaleT, 0.0f);
            PSMTXConcat(m, tmp, m);
            texMtx = GX_TEXMTX0 + j[0];
            GXSetTexCoordGen2((GXTexCoordID)k, GX_TG_MTX2x4, (GXTexGenSrc)(GX_TG_TEX0 + k), texMtx, (GXBool)0, GX_PTIDENTITY);
            GXLoadTexMtxImm(m, texMtx, GX_MTX2x4);
        }
    }
}
#else
/**
 * Loads a shape's textures: sets up each texture object from the pose's texture file (wrap modes and filters
 * from its binding) and loads it with its animated texture matrix.
 */
static void animSetMaterial_Texture(s32 texCount_, s32* texIdRemap_, AnimPoseTexEntry* pTexEntries_, AnimTexMtx* animEntries, s32 texBindsCapacity, AnimTexBind* texBinds, AnimationTextureFile* texFile) {
    s32 texCount;
    s32* texIdRemap;
    AnimPoseTexEntry* pTexEntries;
    s32 wrapT;
    s32 gz;
    s32 wrapFlags;
    s32 bindId;
    Mtx rot;
    Mtx trans;
    MtxPtr m;
    TEXHeader* hdr;
    u32 flags;
    AnimTexMtx* anim;
    u32 texId;
    s32 texMtx;
    u32 j;
    TEXDescriptor* desc;
    f32 scaleS;
    f32 scaleT;
    GXTexObj obj;
    GXTlutObj tlut;
    f32 transS;
    s32 i[1];
    Mtx scale;
    Mtx tmp;
    s32 wrapS;
    f32 transT;
    f32 rotate;
    u32 mipmap;
    // FAKE: texCount/texIdRemap/pTexEntries copied into locals (kept as separate webs by the dead guard before loop 2); the incoming
    // param nodes then neighbour the other params and m but not the counter, which with the counter as a one-element array
    // (IRO @ temp, numbered above m) makes the counter colour last (r23) and the 7 params r24..r30 in order, as in the target
    texCount = texCount_;
    texIdRemap = texIdRemap_;
    pTexEntries = pTexEntries_;
#ifdef TARGET_PC
    /* PC port: a letter on a character seen mirrored, drawn the right way round (port/include/port/emblem.h): each
     * texture's s mirrored about this (the letter's middle), or -1 */
    f32 emblemFlip[8];
    Mtx emblemMv;
    PSMTXConcat(camGetCurPtr()->view, *g_modeling_mtx, emblemMv);
#endif
    for (i[0] = 0; i[0] < texCount; i[0]++) {
        s32 tex2;
        AnimPoseTexEntry* entry;
        s32 id;
        id = texIdRemap[(u32)((texCount - i[0]) - 1)];
        entry = &pTexEntries[id];
#ifdef TARGET_PC
        if (i[0] < 8) {
            emblemFlip[i[0]] = -1.0f;
        }
        if (!ANIM_TEX_ID_OK(wp->curPoseData, id)) {
            entry = &sAnimNoTexEntry;
            bindId = 0;
        } else
#endif
        bindId = entry->bindId + animEntries[id].texBindIdx;
        if ((bindId < 0) || (bindId >= texBindsCapacity)) {
            bindId = 0;
            printf("Error: dispSetTevMode: \203x\201[\203X\203\202\203f\203\213%s \203A\203j\203\201 %s \223\340\202\305 \203t\203\214\201[\203\200\203G\203N\203X\203e\203\223\203V\203\207\203\223\202\314\220\335\222\350\202\252\215s\202\355\202\352\202\304\202\242\202\334\202\267\202\252\201A\212Y\223\226\202\267\202\351\203e\203N\203X\203`\203\203\202\252\202\240\202\350\202\334\202\271\202\361 \nframeExt\224\324\215\206 %d? \202\252\226\263\202\242\202\346\202\244\202\305\202\267\201B\203\202\203f\203\213\202\334\202\275\202\315\203A\203j\203\201\202\311\217C\220\263\202\252\225K\227v\202\305\202\267\201BtextureIdx=%d\n",
                   animPoseGetBaseData(wp->curPose)->fileName,
                   animPoseGetBaseData(wp->curPose)->anims[wp->curPose->animId].name,
                   animEntries[id].texBindIdx, entry->bindId); // correctness: target passes frameExt (r6) and textureIdx (r7) for the two %d
        }
        wrapFlags = entry->wrapFlags;
        texId = texBinds[bindId].texId;
        if (texBinds[bindId].texType != 0) {
            continue;
        }
        tex2 = texId; // FAKE: s32 copy after the continue: texId loads into r4 for the first TEXGet, then mr r19,r4 as in the target
        if (TEXGet(*((TEXPalette**)texFile->handle->data), texId)->CLUTHeader) {
            desc = TEXGet(*((TEXPalette**)texFile->handle->data), tex2);
            hdr = desc->textureHeader;
            wrapS = hdr->wrapS;
            wrapT = hdr->wrapT;
            if (wrapFlags >= 0) {
                if (wrapFlags & 4) {
                    wrapS = GX_MIRROR;
                } else {
                    wrapS = wrapFlags;
                    wrapS = wrapS & 1;
                }
                if (wrapFlags & 8) {
                    wrapT = GX_MIRROR;
                } else {
                    wrapT = (wrapFlags >> 1) & 1;
                }
            }
            mipmap = hdr->minLOD != hdr->maxLOD;
            GXInitTlutObj(&tlut, desc->CLUTHeader->data, desc->CLUTHeader->format, desc->CLUTHeader->numEntries);
            GXInitTexObjCI(&obj, ANIM_TEX_DATA(desc->textureHeader->data), desc->textureHeader->width, desc->textureHeader->height, (GXCITexFmt)desc->textureHeader->format, wrapS, wrapT, mipmap, 0);
            hdr = desc->textureHeader;
            GXInitTexObjLOD(&obj, hdr->minFilter, hdr->magFilter, hdr->minLOD, hdr->maxLOD, hdr->LODBias, (GXBool)0, hdr->edgeLODEnable, GX_ANISO_1);
            GXLoadTlut(&tlut, 0);
            GXLoadTexObj(&obj, (GXTexMapID)i[0]);
        } else {
            desc = TEXGet(*((TEXPalette**)texFile->handle->data), tex2);
            hdr = desc->textureHeader;
            wrapS = hdr->wrapS;
            wrapT = hdr->wrapT;
            if (wrapFlags >= 0) {
                if (wrapFlags & 4) {
                    wrapS = GX_MIRROR;
                } else {
                    wrapS = wrapFlags;
                    wrapS = wrapS & 1;
                }
                if (wrapFlags & 8) {
                    wrapT = GX_MIRROR;
                } else {
                    wrapT = (wrapFlags >> 1) & 1;
                }
            }
#ifdef TARGET_PC
            {
                void* texData = ANIM_TEX_TINT(hdr);
                GXInitTexObj(&obj, texData, hdr->width, hdr->height, (GXTexFmt)hdr->format, wrapS, wrapT, hdr->minLOD != hdr->maxLOD);
                hdr = desc->textureHeader;
                GXInitTexObjLOD(&obj, hdr->minFilter, hdr->magFilter, hdr->minLOD, hdr->maxLOD, hdr->LODBias, (GXBool)0, hdr->edgeLODEnable, GX_ANISO_1);
                animTexObjKeep(&obj, hdr, texData, wrapS, wrapT); /* (a big texture: the same object as before) */
            }
#else
            GXInitTexObj(&obj, ANIM_TEX_TINT(hdr), hdr->width, hdr->height, (GXTexFmt)hdr->format, wrapS, wrapT, hdr->minLOD != hdr->maxLOD);
            hdr = desc->textureHeader;
            GXInitTexObjLOD(&obj, hdr->minFilter, hdr->magFilter, hdr->minLOD, hdr->maxLOD, hdr->LODBias, (GXBool)0, hdr->edgeLODEnable, GX_ANISO_1);
#endif
            GXLoadTexObj(&obj, (GXTexMapID)i[0]);
        }
#ifdef TARGET_PC
        if (i[0] < 8) {
            hdr = desc->textureHeader;
            emblemFlip[i[0]] = portEmblemFlipCenter((const char*)&texBinds[bindId] + 0xC, hdr->data, hdr->width, hdr->height,
                                                    hdr->format, (const float(*)[4])emblemMv);
        }
#endif
    }

    // FAKE: dead int guard (no code after RA) keeps the three copies from being propagated away
    gz = 0;
    if (gz != 0) {
        texCount = 0;
        texIdRemap = 0;
        pTexEntries = 0;
    }
    for (i[0] = 0; i[0] < texCount; i[0]++) {
        flags = 0;
        anim = &animEntries[texIdRemap[(u32)((texCount - i[0]) - 1)]];
#ifdef TARGET_PC
        if (!ANIM_TEX_ID_OK(wp->curPoseData, texIdRemap[(u32)((texCount - i[0]) - 1)])) {
            anim = &sAnimNoTexMtx;
        }
#endif
        rotate = anim->rotate;
        scaleS = anim->scaleS;
        scaleT = anim->scaleT;
        transS = anim->transS;
        transT = anim->transT;
        if (rotate != 0.0f) {
            flags |= 1;
            PSMTXTrans(tmp, 0.5f, 0.5f, 0.0f);
            PSMTXRotRad(rot, 'z', 0.017453292f * (-rotate));
            PSMTXConcat(tmp, rot, trans);
            PSMTXTrans(tmp, -0.5f, -0.5f, 0.0f);
            PSMTXConcat(trans, tmp, rot);
        }
        if (((transS != 0.0f) || (transT != 0.0f)) || (scaleT != 0.0f)) {
            flags |= 2;
            PSMTXTrans(trans, transS, (1.0f - transT) - scaleT, 0.0f);
        }
        if ((scaleS != 1.0f) || (scaleT != 1.0f)) {
            flags |= 4;
            PSMTXScale(scale, scaleS, scaleT, 1.0f);
        }
        switch (flags) {
            case 0:
#ifdef TARGET_PC
                if (i[0] < 8 && emblemFlip[i[0]] >= 0.0f) {
                    PSMTXIdentity(tmp); /* (the letter's own mirror, below) */
                    m = tmp;
                    break;
                }
#endif
                GXSetTexCoordGen2((GXTexCoordID)i[0], GX_TG_MTX2x4, (GXTexGenSrc)(GX_TG_TEX0 + i[0]), GX_IDENTITY, (GXBool)0, GX_PTIDENTITY);
                continue;

            case 1:
                m = rot;
                break;

            case 2:
                m = trans;
                break;

            case 3:
                PSMTXConcat(rot, trans, tmp);
                m = tmp;
                break;

            case 4:
                m = scale;
                break;

            case 5:
                PSMTXConcat(rot, scale, tmp);
                m = tmp;
                break;

            case 6:
                PSMTXConcat(trans, scale, tmp);
                m = tmp;
                break;

            case 7:
                PSMTXConcat(rot, trans, tmp);
                PSMTXConcat(tmp, scale, trans);
                m = trans;
                break;
        }

        j = (u32)i[0] * 3; // FAKE: unsigned multiply (i >= 0, same value) shifts loop-2 colouring toward target
        texMtx = GX_TEXMTX0 + j;
#ifdef TARGET_PC
        if (i[0] < 8 && emblemFlip[i[0]] >= 0.0f) {
            /* s' = 2c - s after the animation's own matrix: the letter mirrored about its middle, in its circle */
            Mtx flip;
            Mtx flipped;
            PSMTXIdentity(flip);
            flip[0][0] = -1.0f;
            flip[0][3] = 2.0f * emblemFlip[i[0]];
            PSMTXConcat(flip, m, flipped);
            GXSetTexCoordGen2((GXTexCoordID)i[0], GX_TG_MTX2x4, (GXTexGenSrc)(GX_TG_TEX0 + i[0]), texMtx, (GXBool)0, GX_PTIDENTITY);
            GXLoadTexMtxImm(flipped, texMtx, GX_MTX2x4);
            continue;
        }
#endif
        GXSetTexCoordGen2((GXTexCoordID)i[0], GX_TG_MTX2x4, (GXTexGenSrc)(GX_TG_TEX0 + i[0]), texMtx, (GXBool)0, GX_PTIDENTITY);
        GXLoadTexMtxImm(m, texMtx, GX_MTX2x4);
    }
}
#endif

/**
 * Replaces the shape's texture of kind texType with texObj (and texture matrix mtx, if given),
 * for paper overlays and other substituted textures; TRUE if the shape uses such a texture.
 */
inline BOOL animSetMaterial_ChangeTexture(AnimationPoseData* data, AnimPoseShapeDraw* draw, AnimationPose* pose, GXTexObj* texObj, void** texData, Mtx mtx, s32 texType) {
    AnimTexBind* bind;
    s32 bindCount;
    AnimTexMtx* texAnim;
    AnimPoseTexEntry* texEntry;
    s32 texCount;
    s32 dataId, bindId, frameExt;
    GXTexObj* smartObj;
    int i;

    bind = data->texBinds;
    bindCount = data->texBindCount;
    texAnim = pose->texAnimEntries;
    texEntry = data->texData;
    texCount = draw->texCount;

    for (i = 0; i < texCount; i++) {
        dataId = texCount - i - 1;
        dataId = draw->texDataIds[dataId];
#ifdef TARGET_PC
        if (!ANIM_TEX_ID_OK(data, dataId)) {
            frameExt = 0;
            bindId = 0;
        } else {
#endif
        frameExt = texAnim[dataId].texBindIdx;
        bindId = texEntry[dataId].bindId + texAnim[dataId].texBindIdx;
#ifdef TARGET_PC
        }
#endif
        if (bindId < 0 || bindId >= bindCount) {
            bindId = 0;
            //"Error: animSetMaterial_ChangeTexture: テクスチャがありません frameExt=%d\n"
            printf("Error: animSetMaterial_ChangeTexture: "
                   "\x83\x65\x83\x4E\x83\x58\x83\x60\x83\x83\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1 "
                   "frameExt=%d\n",
                   frameExt);
        }
        if (bind[bindId].texType == texType) {
            if (texObj) {
                smartObj = smartTexObj(texObj, texData);
                GXLoadTexObj(smartObj, i);
                if (mtx) {
                    GXLoadTexMtxImm(mtx, GX_TEXMTX0 + (u32)(i * 3), GX_MTX2x4);
                    GXSetTexCoordGen(i, GX_TG_MTX2x4, GX_TG_TEX0 + i, GX_TEXMTX0 + (u32)(i * 3));
                } else {
                    GXSetTexCoordGen(i, GX_TG_MTX2x4, GX_TG_TEX0 + i, GX_IDENTITY);
                }
            }
            return TRUE;
        }
    }
    return FALSE;
}

/**
 * Sets GX culling for a shape's cull mode.
 * The demo map has one static local tbl$1109 that materialProc and renderProc both read,
 * so the table sits in a helper both inline.
 */
static inline void animSetCullMode(s32 cullMode) {
    static s32 tbl[4] = {2, 1, 3, 0};
#ifdef TARGET_PC
    /* PC port: a made model's shape (port/anim_pc.h PORT_ANIM_CULL_OWN) culls by its own winding: its back or
       front, the other way round while the modeling matrix mirrors it (a negative determinant) */
    if (cullMode >= PORT_ANIM_CULL_OWN) {
        Mtx* m = g_modeling_mtx;
        const f32 det = (*m)[0][0] * ((*m)[1][1] * (*m)[2][2] - (*m)[1][2] * (*m)[2][1]) -
                        (*m)[0][1] * ((*m)[1][0] * (*m)[2][2] - (*m)[1][2] * (*m)[2][0]) +
                        (*m)[0][2] * ((*m)[1][0] * (*m)[2][1] - (*m)[1][1] * (*m)[2][0]);
        cullMode = ((cullMode - PORT_ANIM_CULL_OWN) & 1) ^ (det < 0.0f ? 1 : 0);
    } else if (cullMode < 0) {
        cullMode = 3;
    }
#endif
    GXSetCullMode(tbl[cullMode]);
}

/**
 * Sets up the material of shape shapeId for draw stage xluStage:
 * the matrices, lighting, cull mode, alpha test and blending, the tint colours and textures,
 * including substituted paper textures.
 */
static void materialProc(s32 shapeId, s32 xluStage) {
    AnimationPoseData* cd;
    int i;
    s32 drawCount;
    AnimPoseShapeDraw* draw;
    CameraEntry* camera;
    AnimationPose* pose;
    GXTexObj* texObj;
    GXTexObj* currTexObj;
    BOOL texChange1;
    BOOL check1;
    s32 dispMode;
    AnimPoseShape* shape;
#if VERSION >= VERSION_JP
    Mtx camMtx;
    Mtx invCamMtx;
#endif
    Vec lightPos;
    if (shapeId != (-1)) {
#if VERSION >= VERSION_JP
        camera = camGetCurPtr();
        PSMTXConcat(camera->view, *g_modeling_mtx, camMtx);
        GXLoadPosMtxImm(camMtx, 0);
        PSMTXInvXpose(camMtx, invCamMtx);
        GXLoadNrmMtxImm(invCamMtx, 0);
        GXSetCurrentMtx(0);
#endif
        shape = &wp->curPoseData->shapes[shapeId];
        dispMode = shape->dispMode;
        drawCount = shape->shapeDrawCount;
        draw = &wp->curPoseData->draws[shape->shapeDrawStart];
        if ((dispMode == 0 && wp->currDispMode == 2) || dispMode == wp->currDispMode || wp->curPose->materialColor.a != 0xFF || wp->curPose->materialColor2.a != 0xFF) {
            animSetCullMode(shape->cullMode);
            for (i = 0; i < drawCount; i++, draw++) {
                s32 texCount = draw->texCount;
                if ((u32)wp->curPose->disableDraw == 0) {
                    lightPos = (Vec){0.0f, 0.0f, 0.0f};
                    PSMTXMultVec(*g_modeling_mtx, &lightPos, &lightPos);
                    mapSetMaterialLight(wp->curPose->materialLightFlag, lightPos);
                    animSetMaterial_Texture(draw->texCount, draw->texDataIds, wp->curPoseData->texData, wp->curPose->texAnimEntries, wp->curPoseData->texBindCount, wp->curPoseData->texBinds, &wp->textures[wp->files[wp->curPose->fileId].textureId]);
                    mapSetMaterialLastStageBlend(wp->curPose->materialFlag, wp->curPose->materialColor, wp->curPose->materialColor2);
                    camera = camGetPtr(CAMERA_3D);
                    if (camGetCurPtr() == camera) {
                        mapSetMaterialFog();
                    }
                    mapSetMaterialTev(texCount, draw->drawMode, wp->curPose->materialFlag, *g_modeling_mtx);
#ifdef TARGET_PC
                    /* PC port: a PM64 partner's model part drawn in its sprite's pixels (pm64_models_pc.c) */
                    {
                        PortBoxTex boxTex;
                        animBoxTexOf(draw, &boxTex);
                        portPm64ShapeTex(wp->curPose, shapeId, texCount, &boxTex);
                    }
                    /* a marked character in a remake room: no GameCube light (the deferred light is its light) */
                    portRemakeDeferredCharLight(wp->curPose->materialLightFlag);
#endif
                }
                pose = wp->curPose;
                if ((u32)pose->typeFlags != 0) {
                    cd = wp->curPoseData;
                    texChange1 = animSetMaterial_ChangeTexture(cd, draw, pose, wp->texObjs[0], wp->texDatas[0], *wp->paperMtxPtr[0], 1);
                    check1 = texChange1;
                    if (!texChange1) {
                        cd = wp->curPoseData;
                        check1 = animSetMaterial_ChangeTexture(cd, draw, wp->curPose, wp->texObjs[1], wp->texDatas[1], *wp->paperMtxPtr[1], 2);
                    }
                    if (check1 && (!draw->drawMode)) {
                        currTexObj = wp->curTexObj;
                        if (currTexObj) {
                            smartTexObj(currTexObj, wp->curTexData);
                            if (wp->currDispMode != 3) {
                                GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
                                GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
                                GXSetZCompLoc(GX_FALSE);
                                GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
                            }
                            texObj = wp->texObjs[texChange1 == 0];
                            if (texObj) {
                                GXLoadTexObj(texObj, GX_TEXMAP0);
                                GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
                                GXLoadTexMtxImm(*wp->paperMtxPtr[!texChange1], GX_TEXMTX0, GX_MTX2x4);
                            }
                            GXLoadTexObj(currTexObj, GX_TEXMAP1);
                            GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, GX_FALSE, GX_PTIDENTITY);
                            GXLoadTexMtxImm(*wp->paperMtxPtr[2], GX_TEXMTX1, GX_MTX2x4);
                            mapSetMaterialTev(2, 12, wp->curPose->materialFlag, *g_modeling_mtx);
                        }
                    }
                }
                { // own pose web for the third ChangeTexture copy (a split web of pose numbers below cd)
                    AnimationPose* pose2;
                    pose2 = wp->curPose;
                    if (pose2->flags & ANIM_POSE_FLAG_TEX_OVERLAY) {
                        texObj = wp->texObjs[0];
                        if (texObj) {
                            if (wp->paperMtxPtr[0]) {
                                cd = wp->curPoseData;
                                animSetMaterial_ChangeTexture(cd, draw, pose2, texObj, wp->texDatas[0], *wp->paperMtxPtr[0], 1);
                            }
                        }
                    }
                }
            }
        }
    }
}

#ifdef TARGET_PC
/* PC port: the paper capture's box as the hardware measures it (port/paper_box.h): the texture a draw samples on
 * texture map 0, as animSetMaterial_Texture loads it (its first texDataIds entry is the last loaded, map 0) */
static void animBoxTexOf(AnimPoseShapeDraw* draw, PortBoxTex* t) {
    AnimationPoseData* data = wp->curPoseData;
    AnimationTextureFile* texFile = &wp->textures[wp->files[wp->curPose->fileId].textureId];
    AnimPoseTexEntry* entry;
    AnimTexMtx* anim;
    TEXDescriptor* desc;
    TEXHeader* hdr;
    s32 id, bindId, wrapFlags;
    Mtx m, a, b;

    t->hasTex = 0;
    if (draw->texCount < 1) {
        return;
    }
    id = draw->texDataIds[draw->texCount - 1];
    if (!ANIM_TEX_ID_OK(data, id)) {
        entry = &sAnimNoTexEntry;
        anim = &sAnimNoTexMtx;
        bindId = 0;
    } else {
        entry = &data->texData[id];
        anim = &wp->curPose->texAnimEntries[id];
        bindId = entry->bindId + anim->texBindIdx;
    }
    if (bindId < 0 || bindId >= data->texBindCount) {
        bindId = 0;
    }
    if (data->texBinds[bindId].texType != 0) {
        return; /* map 0 keeps what was loaded before: none known here, its colour alone */
    }
    desc = TEXGet(*((TEXPalette**)texFile->handle->data), data->texBinds[bindId].texId);
    hdr = desc->textureHeader;
    t->hasTex = 1;
    t->data = (const u8*)hdr->data;
    t->width = hdr->width;
    t->height = hdr->height;
    t->format = (int)hdr->format;
    t->linear = hdr->magFilter != GX_NEAR;
    t->wrapS = hdr->wrapS;
    t->wrapT = hdr->wrapT;
    wrapFlags = entry->wrapFlags;
    if (wrapFlags >= 0) {
        t->wrapS = (wrapFlags & 4) ? GX_MIRROR : (wrapFlags & 1);
        t->wrapT = (wrapFlags & 8) ? GX_MIRROR : ((wrapFlags >> 1) & 1);
    }
    t->tlut = NULL;
    t->tlutFormat = 0;
    t->tlutCount = 0;
    if (desc->CLUTHeader != NULL) {
        t->tlut = (const u8*)desc->CLUTHeader->data;
        t->tlutFormat = (int)desc->CLUTHeader->format;
        t->tlutCount = desc->CLUTHeader->numEntries;
    }
    /* the texture matrix, built as animSetMaterial_Texture does (rotate, then the shift, then the scale) */
    PSMTXIdentity(m);
    if (anim->rotate != 0.0f) {
        PSMTXTrans(a, 0.5f, 0.5f, 0.0f);
        PSMTXRotRad(b, 'z', 0.017453292f * (-anim->rotate));
        PSMTXConcat(a, b, m);
        PSMTXTrans(a, -0.5f, -0.5f, 0.0f);
        PSMTXConcat(m, a, m);
    }
    if (anim->transS != 0.0f || anim->transT != 0.0f || anim->scaleT != 0.0f) {
        PSMTXTrans(a, anim->transS, (1.0f - anim->transT) - anim->scaleT, 0.0f);
        PSMTXConcat(m, a, m);
    }
    if (anim->scaleS != 1.0f || anim->scaleT != 1.0f) {
        PSMTXScale(a, anim->scaleS, anim->scaleT, 1.0f);
        PSMTXConcat(m, a, m);
    }
    for (id = 0; id < 4; id++) {
        t->mtx[0][id] = m[0][id];
        t->mtx[1][id] = m[1][id];
    }
}

static f32 animBoxF32(const f32* p, int be) {
    if (be) {
        const u32 v = portBE32(p);
        f32 f;
        memcpy(&f, &v, sizeof(f));
        return f;
    }
    return *p;
}

/* one fan of renderProc into the box: its index entries (32-bit, big-endian, the low 16 bits used) */
static void animBoxFan(MtxPtr camMtx, const PortBoxTex* tex, const Vec* posArr, const GXColor* clrArr,
                       const f32* texArr, const u32* posIdx, const u32* clrIdx, const u32* texIdx, s32 count) {
    Vec pos[64];
    f32 uv[64][2];
    u8 alpha[64];
    const int posBE = portGXIsDiscData(posArr), texBE = texArr != NULL && portGXIsDiscData(texArr);
    s32 k;
    if (count > 64) {
        portPaperBoxFan(camMtx, tex, count, NULL, NULL, NULL); /* too many corners: the GX box stands */
        return;
    }
    for (k = 0; k < count; k++) {
        const u32 pi = portBE32(&posIdx[k]) & 0xFFFF;
        const f32* p = (const f32*)&posArr[pi];
        pos[k].x = animBoxF32(&p[0], posBE);
        pos[k].y = animBoxF32(&p[1], posBE);
        pos[k].z = animBoxF32(&p[2], posBE);
        alpha[k] = clrArr[portBE32(&clrIdx[k]) & 0xFFFF].a;
        if (texArr != NULL && texIdx != NULL) {
            const u32 ti = portBE32(&texIdx[k]) & 0xFFFF;
            uv[k][0] = animBoxF32(&texArr[2 * ti], texBE);
            uv[k][1] = animBoxF32(&texArr[2 * ti + 1], texBE);
        } else {
            uv[k][0] = uv[k][1] = 0.0f;
        }
    }
    portPaperBoxFan(camMtx, tex, count, pos, (const f32(*)[2])uv, alpha);
}
#endif

// I'm so sorry, whoever gets tasked with matching this function
// note: I detect at least 8 inlined functions here, good luck finding the separation
// FAKE: renderProc's per-draw pose-data read as an inline (the source notes "inlined function here"); its call-site temp gives the target wp/data register order
static inline AnimationPoseData* rpCurData(void) {
    return wp->curPoseData;
}
/**
 * Draws shape shapeId of the current pose: points GX at the pose's evaluated vertex positions and normals
 * and the file's colours and texture coordinates, then sends its polygons.
 */
static void renderProc(s32 shapeId, s32 unused) {
    AnimationPoseData* cd;
    s32 texIndex;
    int i;
    AnimationPose* pose;
    AnimPoseShape *shapes, *shape;
    AnimPoseShapeDraw *draws, *draw;
    s32 dispMode, drawId;
    s32 posFirstVtx, nrmFirstVtx, clr0FirstVtx;

    BOOL texChange1, check1, texChange2, check2;
    Vec *posVtxPtr, *nrmVtxPtr;

    int j, k, l, k2, jj;

    // stack variables
    s32 clr0VtxSize, posVtxSize, nrmVtxSize;
    s32 drawCount;
    Mtx camMtx, invCamMtx;
    Vec lightPos, lightPos2;

    if (shapeId != -1) {
        GXColor* clr0VtxPtr;
        u16 count;
        AnimationPoseData* data;
        GXTexObj* texObj;
        CameraEntry* camera;
        s32 index;
#if VERSION <= VERSION_DEMO_JP
        Mtx* model = g_modeling_mtx;
        camera = camGetCurPtr();
        MTXConcat(camera->view, *model, camMtx);
        GXLoadPosMtxImm(camMtx, 0);
        MTXInverse(camMtx, invCamMtx);
        MTXTranspose(invCamMtx, camMtx);
        GXLoadNrmMtxImm(camMtx, 0);
#else
        camera = camGetCurPtr();
        MTXConcat(camera->view, *g_modeling_mtx, camMtx);
        GXLoadPosMtxImm(camMtx, 0);
        MTXInvXpose(camMtx, invCamMtx);
        GXLoadNrmMtxImm(invCamMtx, 0);
#endif
        GXSetCurrentMtx(0);

        data = wp->curPoseData;
        shapes = data->shapes;
        draws = data->draws;
        shape = &shapes[shapeId];
        dispMode = shape->dispMode;
        drawId = shape->shapeDrawStart;
        posFirstVtx = shape->vtxPos.first;
        nrmFirstVtx = shape->vtxNrm.first;
        clr0FirstVtx = shape->vtxClr0.first;
        drawCount = shape->shapeDrawCount;
        draw = &draws[drawId];

        if ((dispMode == 0 && wp->currDispMode == 2) || dispMode == wp->currDispMode ||
            wp->curPose->materialColor.a != 0xFF || wp->curPose->materialColor2.a != 0xFF) {
            f32* buffer;
            s32 firstDrawId;
            f32* texVtxIndices[8];
            animSetCullMode(shape->cullMode);
            data = wp->curPoseData;
            clr0VtxSize = (s32)sizeof(GXColor) * clr0FirstVtx;
            buffer = data->texVtxBuffer;
            texVtxIndices[0] = &buffer[2 * shape->vtxTex[0].first];
            texVtxIndices[1] = &buffer[2 * shape->vtxTex[1].first];
            texVtxIndices[2] = &buffer[2 * shape->vtxTex[2].first];
            texVtxIndices[3] = &buffer[2 * shape->vtxTex[3].first];
            texVtxIndices[4] = &buffer[2 * shape->vtxTex[4].first];
            texVtxIndices[5] = &buffer[2 * shape->vtxTex[5].first];
            texVtxIndices[6] = &buffer[2 * shape->vtxTex[6].first];
            texVtxIndices[7] = &buffer[2 * shape->vtxTex[7].first];
            posVtxSize = (s32)sizeof(Vec) * posFirstVtx;
            nrmVtxSize = (s32)sizeof(Vec) * nrmFirstVtx;

            for (i = 0; i < drawCount; i++, draw++) {
                int tc2;
                s32 texCount;
                s8* texIds;
                s32 drawCallCount;
                s32 posFirstId;
                s32 nrmFirstId;
                s32 clr0FirstId;
                s32* firstId;
                AnimDrawCallEntry* drawCall;
                texCount = draw->texCount;
                if ((u32)wp->curPose->disableDraw == 0) {
                    lightPos = (Vec){0.0f, 0.0f, 0.0f};
                    MTXMultVec(*g_modeling_mtx, &lightPos, &lightPos);
                    lightPos2 = lightPos;
                    mapSetMaterialLight(wp->curPose->materialLightFlag, lightPos2);
                    animSetMaterial_Texture(draw->texCount, draw->texDataIds, wp->curPoseData->texData,
                                            wp->curPose->texAnimEntries, wp->curPoseData->texBindCount,
                                            wp->curPoseData->texBinds,
                                            &wp->textures[wp->files[wp->curPose->fileId].textureId]);
                    mapSetMaterialLastStageBlend(wp->curPose->materialFlag, wp->curPose->materialColor,
                                                 wp->curPose->materialColor2);
                    camera = camGetPtr(CAMERA_3D);
                    if (camGetCurPtr() == camera) {
                        mapSetMaterialFog();
                    }
                    mapSetMaterialTev(texCount, draw->drawMode, wp->curPose->materialFlag, *g_modeling_mtx);
#ifdef TARGET_PC
                    /* PC port: a PM64 partner's model part drawn in its sprite's pixels (pm64_models_pc.c) */
                    {
                        PortBoxTex boxTex;
                        animBoxTexOf(draw, &boxTex);
                        portPm64ShapeTex(wp->curPose, shapeId, texCount, &boxTex);
                    }
                    /* a marked character in a remake room: no GameCube light (the deferred light is its light) */
                    portRemakeDeferredCharLight(wp->curPose->materialLightFlag);
#endif
                }
                pose = wp->curPose;
                if ((u32)pose->typeFlags != 0) {
                    GXTexObj* currTexObj;
                    cd = wp->curPoseData;
                    texChange1 = animSetMaterial_ChangeTexture(cd, draw, pose, wp->texObjs[0], wp->texDatas[0], *wp->paperMtxPtr[0], 1);
                    check1 = texChange1;
                    if (!texChange1) {
                        cd = wp->curPoseData;
                        pose = wp->curPose;
                        texChange2 = animSetMaterial_ChangeTexture(cd, draw, pose, wp->texObjs[1], wp->texDatas[1], *wp->paperMtxPtr[1], 2);
                        check1 = texChange2;
                        check2 = texChange2;
                    } else {
                        check2 = FALSE;
                    }

                    if (check1 && (texChange1 && (s32)wp->paperTexMode0 == 0 || check2 && (s32)wp->paperTexMode1 == 0) && !draw->drawMode) {
                        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
                    }
                    if (check1 && !draw->drawMode) {
                        currTexObj = wp->curTexObj;
                        if (currTexObj) {
                            smartTexObj(currTexObj, wp->curTexData);
                            if (wp->currDispMode != 3) {
                                GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
                                GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
                                GXSetZCompLoc(GX_FALSE);
                                GXSetAlphaCompare(GX_GEQUAL, 0x80u, GX_AOP_OR, GX_NEVER, 0);
                            }
                            texObj = wp->texObjs[texChange1 == 0];
                            if (texObj) {
                                GXLoadTexObj(texObj, GX_TEXMAP0);
                                GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE,
                                                  GX_PTIDENTITY);
                                GXLoadTexMtxImm(*wp->paperMtxPtr[!texChange1], GX_TEXMTX0, GX_MTX2x4);
                            }
                            GXLoadTexObj(currTexObj, GX_TEXMAP1);
                            GXSetTexCoordGen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX1, GX_FALSE,
                                              GX_PTIDENTITY);
                            GXLoadTexMtxImm(*wp->paperMtxPtr[2], GX_TEXMTX1, GX_MTX2x4);
                            mapSetMaterialTev(2, 12, wp->curPose->materialFlag, *g_modeling_mtx);
                        }
                    }
                }

                {
                    AnimationPose* pose2;
                    pose2 = wp->curPose;
                    if (pose2->flags & ANIM_POSE_FLAG_TEX_OVERLAY) {
                        texObj = wp->texObjs[0];
                        if (texObj) {
                            if (wp->paperMtxPtr[0]) {
                                cd = wp->curPoseData;
                                animSetMaterial_ChangeTexture(cd, draw, pose2, texObj, wp->texDatas[0], *wp->paperMtxPtr[0], 1);
                            }
                        }
                    }
                }

                texIds = (s8*)draw->texArrayIds;
                firstId = draw->firstIdTex;
                data = rpCurData();
                drawCall = &data->drawCalls[draw->firstDrawCall];
#ifdef TARGET_PC
                /* the paper capture's box (port/paper_box.h): this draw's fans as the pixel engine counts them */
                if (gPortPaperBox) {
                    PortBoxTex boxTex;
                    const s32 tc0 = draw->texCount > 0 ? texIds[draw->texCount - 1] : -1; /* texture coordinate 0's array */
                    AnimDrawCallEntry* dc = drawCall;
                    s32 n;
                    if ((u32)wp->curPose->typeFlags != 0 || (u32)wp->curPose->disableDraw != 0) {
                        portPaperBoxUnknown(); /* a substituted texture (or none set up): not followed here */
                    } else {
                        animBoxTexOf(draw, &boxTex);
                        for (n = 0; n < draw->drawCallCount; n++, dc++) {
                            const s32 fd = dc->first;
                            animBoxFan(camMtx, &boxTex,
                                       (const Vec*)((u8*)(wp->useFloatScratch ? (void*)wp->vtxArrayPos : (void*)wp->curPose->vtxArrayPos) + posVtxSize),
                                       (const GXColor*)((u8*)data->clr0VtxBuffer + clr0VtxSize),
                                       tc0 >= 0 ? texVtxIndices[tc0] : NULL, data->posIndex + (fd + draw->firstIdPos),
                                       data->clr0Index + (fd + draw->firstIdClr0),
                                       tc0 >= 0 ? data->texIndex[tc0] + (fd + firstId[tc0]) : NULL, dc->count);
                        }
                    }
                }
#endif
                tc2 = draw->texCount;
                drawCallCount = draw->drawCallCount;
                clr0VtxPtr = (GXColor*)((u8*)data->clr0VtxBuffer + clr0VtxSize);
                posFirstId = draw->firstIdPos;
                nrmFirstId = draw->firstIdNrm;
                clr0FirstId = draw->firstIdClr0;

                if ((s32)wp->useFloatScratch != 0) {
                    posVtxPtr = (Vec*)((u8*)wp->vtxArrayPos + posVtxSize);
                    nrmVtxPtr = (Vec*)((u8*)wp->vtxArrayNrm + nrmVtxSize);
                } else {
                    pose = wp->curPose;
                    posVtxPtr = (Vec*)((u8*)pose->vtxArrayPos + posVtxSize);
                    nrmVtxPtr = (Vec*)((u8*)pose->vtxArrayNrm + nrmVtxSize);
                }
                GXClearVtxDesc();
                GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
                GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
                GXSetArray(GX_VA_POS, posVtxPtr, sizeof(Vec));
                GXSetVtxDesc(GX_VA_NRM, GX_INDEX16);
                GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);
                GXSetArray(GX_VA_NRM, nrmVtxPtr, sizeof(Vec));
                GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
                GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
                GXSetArray(GX_VA_CLR0, clr0VtxPtr, sizeof(GXColor));

                if (tc2 == 1) { // just use texIndex[0]
                    GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
                    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
                    GXSetArray(GX_VA_TEX0, texVtxIndices[texIds[0]], sizeof(f32) * 2);
                    for (j = 0; j < drawCallCount; j++, drawCall++) {
                        u16 *posIndexPtr, *nrmIndexPtr, *clr0IndexPtr, *texIndexPtr;
                        firstDrawId = drawCall->first;
                        data = wp->curPoseData;
                        count = (u16)drawCall->count;
                        posIndexPtr = (u16*)(data->posIndex + (firstDrawId + posFirstId)) + 1;
                        nrmIndexPtr = (u16*)(data->nrmIndex + (firstDrawId + nrmFirstId)) + 1;
                        clr0IndexPtr = (u16*)(data->clr0Index + (firstDrawId + clr0FirstId)) + 1;
                        texIndexPtr = (u16*)(data->texIndex[texIds[0]] + (firstDrawId + firstId[texIds[0]])) + 1;
                        GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, count);
                        for (k = count; k > 0; k--) {
                            GXPosition1x16(ANIM_IDX16(posIndexPtr));
                            posIndexPtr += 2;
                            GXNormal1x16(ANIM_IDX16(nrmIndexPtr));
                            nrmIndexPtr += 2;
                            GXColor1x16(ANIM_IDX16(clr0IndexPtr));
                            clr0IndexPtr += 2;
                            GXTexCoord1x16(ANIM_IDX16(texIndexPtr));
                            texIndexPtr += 2;
                        }
                    }
                } else { // enumerate texIndex
                    for (jj = 0; jj < tc2; jj++) {
                        GXSetVtxDesc(GX_VA_TEX0 + jj, GX_INDEX16);
                        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0 + jj, GX_TEX_ST, GX_F32, 0);
                        GXSetArray(GX_VA_TEX0 + jj, texVtxIndices[texIds[tc2 - jj - 1]], sizeof(f32) * 2);
                    }
                    for (jj = 0; jj < drawCallCount; jj++, drawCall++) {
                        s32 fd2;
                        u16 cnt2;
                        u16 *posIndexPtr, *nrmIndexPtr, *clr0IndexPtr;
                        fd2 = drawCall->first;
                        data = wp->curPoseData;
                        cnt2 = (u16)drawCall->count;
                        posIndexPtr = (u16*)(data->posIndex + (fd2 + posFirstId)) + 1;
                        nrmIndexPtr = (u16*)(data->nrmIndex + (fd2 + nrmFirstId)) + 1;
                        clr0IndexPtr = (u16*)(data->clr0Index + (fd2 + clr0FirstId)) + 1;
                        GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, cnt2);
                        for (k2 = 0; k2 < cnt2; k2++, posIndexPtr += 2, nrmIndexPtr += 2, clr0IndexPtr += 2) {
                            GXPosition1x16(ANIM_IDX16(posIndexPtr));
                            GXNormal1x16(ANIM_IDX16(nrmIndexPtr));
                            GXColor1x16(ANIM_IDX16(clr0IndexPtr));
                            for (l = tc2, index = 0; l > 0; l--, index++) {
                                texIndex = texIds[(u32)(tc2 - index - 1)];
                                GXTexCoord1x16(ANIM_IDX32(&(&wp->curPoseData->texIndex[texIndex][fd2 + firstId[texIndex]])[k2]));
                            }
                        }
                    }
                }
            }
        }
    }
}

// dispProc

static void materialProc(s32 shapeId, s32 xluStage);

/**
 * Walks the pose's group tree from groupId (children, then siblings) and draws each visible group:
 * pushes its node matrix, sets up its material and draws its shape.
 * Vivian, Marilyn and Beldam's hair and tail chains are bent towards their movement on the way.
 */
#ifdef TARGET_PC
/* a pose's joint bent further about its own z (radians), for an authored part animation (port/boss_tells.h: an
 * other game's boss's bite); NULL: none */
int (*gPortPoseJointBend)(const AnimationPose* pose, s32 groupId, f32* rad);

static void portJointBend(s32 groupId) {
    f32 rad;
    if (gPortPoseJointBend != NULL && gPortPoseJointBend(wp->curPose, groupId, &rad)) {
        Mtx r;
        PSMTXRotRad(r, 'z', rad);
        PSMTXConcat(*g_modeling_mtx, r, *g_modeling_mtx);
    }
}
#endif

static void dispProc(s32 parentId, s32 groupId, s32 xluStage, s32 nextKeyframe, f32 blend) {
    AnimPoseGroup* group;
    AnimPoseGroup* parent;
    AnimPoseNode* node;
    AnimationPose* pose;
    AnimationPoseData* data;
    f32 sx, sy, sz;

    if (groupId == -1) {
        return;
    }
#ifdef TARGET_PC
    if (animTooDeep()) {
        return;
    }
#endif
    pose = wp->curPose;
    data = wp->curPoseData;
    group = &data->groups[groupId];
    if (pose->groupVisibility[group->visibilityId]) {
        pose = wp->curPose;
        node = (AnimPoseNode*)((u32*)pose->nodes + group->nodeId);
        if (group->useSSC) {
#ifdef TARGET_PC
            /* a model made from Sticker Star's (port/src/common/ss_model_make_pc.c): useSSC is 2 plus its parent
             * group's index, whose own scale is taken off, flagged or not. parentId can't be used: a brother is
             * drawn with the one before it as parentId */
            if (group->useSSC >= 2 && group->useSSC - 2 < data->groupCount) {
                AnimPoseNode* pnode =
                    (AnimPoseNode*)((u32*)pose->nodes + data->groups[group->useSSC - 2].nodeId);
                sx = pnode->scale.x;
                sy = pnode->scale.y;
                sz = pnode->scale.z;
            } else
#endif
            if (parentId == -1) {
                sx = sy = sz = 1.0f;
            } else {
                parent = &data->groups[parentId];
                if (!parent->useSSC) {
                    sx = sy = sz = 1.0f;
                } else {
                    AnimPoseNode* pnode = (AnimPoseNode*)((u32*)pose->nodes + parent->nodeId);
                    sx = pnode->scale.x;
                    sy = pnode->scale.y;
                    sz = pnode->scale.z;
                }
            }
            pushGXModelMtx_JointNode__(node, sx, sy, sz);
        } else {
            pushGXModelMtx_TransformNode__(node);
        }
#ifdef TARGET_PC
        portJointBend(groupId);
#endif
        if (wp->curPose->flags & ANIM_POSE_FLAG_WORLD_POSITIONS) {
            Vec pos = {0.0f, 0.0f, 0.0f};
            pos.x = (*g_modeling_mtx)[0][3];
            pos.y = (*g_modeling_mtx)[1][3];
            pos.z = (*g_modeling_mtx)[2][3];
            (*wp->curPose->worldPositions)[groupId] = pos;
        }
        if (wp->curPose->flags & ANIM_POSE_FLAG_WORLD_MATRICES) {
            PSMTXCopy(*g_modeling_mtx, (*wp->curPose->worldMatrices)[groupId]);
        }
#ifdef TARGET_PC
        {
            /* fun toggles: big heads, grown about the head's pivot (draw only: after
             * the world positions the game keeps; port/toggles.h) */
            f32 k;
            f32 c[3] = {node->rotationCenter.x, node->rotationCenter.y, node->rotationCenter.z};
            if (portFunHeadScale(data, groupId, &k, c) || portLuigiGroupScale(data, wp->curPose->bufferVtxPos, wp->curPose->animId, groupId, &k, c)) {
                Mtx t;
                PSMTXTrans(t, c[0], c[1], c[2]);
                PSMTXConcat(*g_modeling_mtx, t, *g_modeling_mtx);
                PSMTXScale(t, k, k, k);
                PSMTXConcat(*g_modeling_mtx, t, *g_modeling_mtx);
                PSMTXTrans(t, -c[0], -c[1], -c[2]);
                PSMTXConcat(*g_modeling_mtx, t, *g_modeling_mtx);
            }
            portFunCoolMark(data, groupId, *g_modeling_mtx); /* Cool Mode: the head the glasses sit on */
        }
#endif
        pose = wp->curPose;
        if (pose->flags & ANIM_POSE_FLAG_VIVIAN && groupId == pose->vivianGroupNo[0]) {
            Mtx* m;
            MtxPtr mat;
            f32* speed;
            f32 offA, offB;
            int i, j;
            s32 type;

            offB = offA = 0.0f;
            type = pose->vivianType;
            speed = (f32*)vivihimoData[type] + pose->animId * 2;
            m = g_modeling_mtx;
            mat = pose->matrix;
            switch (type) {
#if VERSION <= VERSION_DEMO_JP
                case 1:
                    offA = -2.0f;
                    offB = 2.0f;
                    break;
                case 2:
                    offA = -3.0f;
                    offB = 1.0f;
                    break;
                case 3:
                    offA = -1.0f;
                    offB = 1.0f;
                    break;
#else
                case 1:
                    offA = -2.0f;
                    offB = 0.5f;
                    break;
                case 2:
                    offA = -3.0f;
                    offB = 0.5f;
                    break;
                case 3:
                    offA = -1.0f;
                    offB = 0.5f;
                    break;
#endif
            }
            materialProc(group->shapeId, xluStage);
#ifdef TARGET_PC
            /* the paper capture's box (port/paper_box.h): the tail ribbon counts as its pixels do. Left out, it
             * stayed on screen where the capture is drawn while she sank into her shadow (Shade Fist, Veil) */
            if (gPortPaperBox) {
                AnimPoseShape* ribbon = group->shapeId != -1 ? &data->shapes[group->shapeId] : NULL;
                gPortPaperBoxRibbonTex.hasTex = 0;
                if (ribbon == NULL || ribbon->shapeDrawCount < 1 || (u32)wp->curPose->typeFlags != 0 ||
                    (u32)wp->curPose->disableDraw != 0) {
                    portPaperBoxUnknown(); /* a substituted texture (or none): the GX box stands */
                } else {
                    static int sSaid;
                    /* materialProc's last draw sets the material the ribbon is drawn with */
                    animBoxTexOf(&data->draws[ribbon->shapeDrawStart + ribbon->shapeDrawCount - 1],
                                 &gPortPaperBoxRibbonTex);
                    if (!sSaid) {
                        sSaid = 1; /* (once a run: tests/port/testpass/gh54_vivian_tail_*.json) */
                        printf("[paper] tail ribbon counted in the paper capture's box (%s)\n", data->fileName);
                        fflush(stdout);
                    }
                }
            }
#endif
            vivihimo(*m, mat, speed[0], speed[1], offA, offB);
            wp->curPose->flags &= ~ANIM_POSE_FLAG_VIVIAN;
            for (i = 0; i < 3; i++) {
                for (j = 0; j < 3; j++) {
                    mat[i][j] += 0.04f * ((*m)[i][j] - mat[i][j]);
                }
            }
        } else {
            if (pose->dispCallback) {
                ((void (*)(void*, s32, Mtx*))pose->dispCallback)(pose->dispUserDataCallback, groupId, g_modeling_mtx);
            }
#ifdef TARGET_PC
            /* PC port: a costume or sticker draws only some of its parts
             * (port/include/port/costume.h); their children still follow */
            if (gPortAnimShapeMask == NULL || gPortAnimShapeMask[groupId])
#endif
            renderProc(group->shapeId, xluStage);
            dispProc(groupId, group->childGroupId, xluStage, nextKeyframe, blend);
        }
        g_modeling_mtx_lv--;
        g_modeling_mtx = &g_modeling_mtx_stack[g_modeling_mtx_lv];
    }
    dispProc(groupId, group->brotherGroupId, xluStage, nextKeyframe, blend);
}

/** Draws pose poseId at x, y, z turned by rotY degrees and scaled, for draw stage xluMode. */
void animPoseDraw(s32 poseId, f32 x, f32 y, f32 z, f32 rotY, f32 scale, s32 xluMode) {
    PORT_POSE_GUARD(poseId, )
    Mtx matrix;

    MTXTrans(matrix, x, y, z);
    animPoseDrawMtx(poseId, matrix, xluMode, rotY, scale);
}

// _animPoseDrawMtx
void animPoseMainSub(AnimationPose* pose);

/** Wraps an angle in degrees into 0..360. */
static inline f32 _animClampAngle(f32 a) {
    while (a < -360.0f)
        a += 360.0f;
    while (a >= 360.0f)
        a -= 360.0f;
    if (a < 0.0f)
        a += 360.0f;
    return a;
}

/** Wraps an angle in degrees into -360..360. */
static inline f32 _animClampAngle2(f32 a) {
    while (a < -360.0f)
        a += 360.0f;
    while (a >= 360.0f)
        a -= 360.0f;
    return a;
}

/** The 3D camera's yaw in degrees (0..360), from the direction it looks along. */
static inline f32 _animCamAngle(void) {
    CameraEntry* cam = camGetPtr(CAMERA_3D);
#ifdef TARGET_PC
    /* Flip to 3D: an NPC turns to the camera as it was, edge-on to the flipped one (port/flip3d.h) */
    return _animClampAngle(57.29579f * (f32)atan2(-(cam->cameraAt.x - cam->cameraPos.x), -(cam->cameraAt.z - cam->cameraPos.z)) -
                           portFlip3dPoseYaw());
#else
    return _animClampAngle(57.29579f * (f32)atan2(-(cam->cameraAt.x - cam->cameraPos.x), -(cam->cameraAt.z - cam->cameraPos.z)));
#endif
}

/**
 * Draws a pose with matrix for draw stage xluMode (skipped when the animation file has nothing for that stage,
 * or for a field pose in battle and a battle pose on the field):
 * applies the event colour and GX callback, turns a paper-turning pose smoothly to face the camera (from behind
 * when seen from the back), scales it, evaluates the animation if needed and draws its group tree.
 */
void _animPoseDrawMtx(AnimationPose* pose, Mtx matrix, s32 xluMode, f32 rotY, f32 scale) {
    Mtx result;
    Mtx tmp2;
    Mtx tmp1;
    Mtx tmp3;
    GXColor col1;
    GXColor col2;
    AnimationPoseData* data;
    AnimData* anim;
    s32 keyframeIdx, nextKeyframeIdx;
    f32 keyframeBlend;
    f32 diff;
    s32 mode;

#if defined(TARGET_PC) && defined(TTYD_BACKEND_AURORA)
    portMapEditsTintPose(pose); /* (a blue pipe's: its textures drawn blue, port/include/port/map_edits.h) */
#endif
    data = animPoseGetBaseData(pose);
    keyframeIdx = pose->keyframeIdx;
    nextKeyframeIdx = pose->nextKeyframeIdx;
    keyframeBlend = pose->keyframeBlend;
    anim = data->anims[pose->animId].data;
    if (anim == NULL) {
        return;
    }
    if (wp->inBattle && pose->type == 0) {
        return;
    }
    if (!wp->inBattle && pose->type == 1) {
        return;
    }
    if (!(xluMode == 2 && (data->flags & 1)) && !(data->flags & (1 << xluMode))) {
        return;
    }
    mode = xluMode;
    col2 = pose->materialColor2;
    col1 = pose->materialColor;
    if (mapTestXLU(pose->materialFlag, &col1, &col2)) {
        mode = 3;
    }
    if (pose->gxCallback != NULL) {
        pose->gxCallback(mode);
    } else {
        switch (mode) {
            case 1:
                GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
                GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
                GXSetZCompLoc(GX_TRUE);
                GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
                break;
            case 0:
            case 2:
                GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
                GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
                GXSetZCompLoc(GX_FALSE);
                GXSetAlphaCompare(GX_GEQUAL, 0x80, GX_AOP_OR, GX_NEVER, 0);
                break;
            case 3:
                GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
                GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
                GXSetZCompLoc(GX_TRUE);
                GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
                break;
        }
        wp->currDispMode = mode;
    }
    if (pose->flags & ANIM_POSE_FLAG_PERA) {
#ifdef TARGET_PC
        /* paper shadows (port/paper.h): the shadow's draw leaves the turn as it
         * was, so the character's own draw steps it once a frame, as always
         * (the game waits on it: animPoseGetPeraEnd) */
        const f32 keepRot = pose->rotationY, keepPera = pose->peraRotY, keepTarget = pose->peraTargetRotY;
#endif
        rotY += -90.0f;
        pose->peraRotY = rotY;
        diff = _animClampAngle2(_animCamAngle() - pose->peraRotY);
        if ((diff > 90.0f && diff <= 270.0f) || (diff < -90.0f && diff >= -270.0f)) {
            pose->peraTargetRotY = _animClampAngle2(180.0f + _animCamAngle());
        } else {
            pose->peraTargetRotY = _animCamAngle();
        }
        while (pose->peraTargetRotY - pose->rotationY > 180.0f) {
            pose->rotationY += 360.0f;
        }
        while (pose->peraTargetRotY - pose->rotationY < -180.0f) {
            pose->rotationY -= 360.0f;
        }
        if (pose->flags & ANIM_POSE_FLAG_INSTANT_TURN) {
            pose->rotationY = pose->peraTargetRotY;
        } else {
#ifdef TARGET_PC
            /* battery saver: the turn of each frame that wasn't drawn too (port/toggles.h) */
            int n;
            for (n = portDrawFramesPose(); n > 1; n--) {
                pose->rotationY += 0.1f * (pose->peraTargetRotY - pose->rotationY);
            }
#endif
            pose->rotationY += 0.1f * (pose->peraTargetRotY - pose->rotationY);
        }
        rotY = pose->rotationY;
#ifdef TARGET_PC
        if (portPaperShadowPass()) {
            pose->rotationY = keepRot;
            pose->peraRotY = keepPera;
            pose->peraTargetRotY = keepTarget;
        }
#endif
        if (rotY != 0.0f) {
            PSMTXRotRad(tmp2, 'y', 0.017453292f * rotY);
            PSMTXConcat(matrix, tmp2, result);
            matrix = result;
        }
        if (pose->scaleZFlip == -1.0f) {
            PSMTXScale(tmp2, 1.0f, 1.0f, -1.0f);
            PSMTXConcat(matrix, tmp2, result);
            matrix = result;
        }
    } else if (rotY) {
        PSMTXRotRad(tmp1, 'y', 0.017453292f * rotY);
        PSMTXConcat(matrix, tmp1, result);
        matrix = result;
    }
    if (scale != 1.0f) {
        PSMTXScale(tmp3, scale, scale, scale);
        PSMTXConcat(matrix, tmp3, result);
        matrix = result;
    }
#ifdef TARGET_PC
    matrix = portFunPoseMtx(data->fileName, matrix, result); /* fun toggles: paper-thin, spinning (draw only) */
#endif
    if (pose->lastFrameZero == -1) {
        animPoseMainSub(pose);
    }
    g_modeling_mtx_lv = 0;
    g_modeling_mtx = &g_modeling_mtx_stack[0];
    PSMTXCopy(matrix, *g_modeling_mtx);
    wp->curPose = pose;
    wp->curAnimData = anim;
    wp->curPoseData = data;
    if ((s32)wp->useFloatScratch != 0) {
        DCFlushRange(wp->vtxArrayPos, animPoseGetBaseData(pose)->bufferPosNum * sizeof(Vec));
        DCFlushRange(wp->vtxArrayNrm, animPoseGetBaseData(pose)->bufferNrmNum * sizeof(Vec));
    } else {
        DCFlushRange(pose->vtxArrayPos, animPoseGetBaseData(pose)->bufferPosNum * sizeof(Vec));
        DCFlushRange(pose->vtxArrayNrm, animPoseGetBaseData(pose)->bufferNrmNum * sizeof(Vec));
    }
#ifdef TARGET_PC
    /* PC port: the model's vertex arrays' extents (port/gx_arrays.h), so Aurora
     * uploads each array, not a 64K-entry window, per draw after this. */
    if ((s32)wp->useFloatScratch != 0) {
        portAnimArrayRange(wp->vtxArrayPos, animPoseGetBaseData(pose)->bufferPosNum * sizeof(Vec));
        portAnimArrayRange(wp->vtxArrayNrm, animPoseGetBaseData(pose)->bufferNrmNum * sizeof(Vec));
    } else {
        portAnimArrayRange(pose->vtxArrayPos, animPoseGetBaseData(pose)->bufferPosNum * sizeof(Vec));
        portAnimArrayRange(pose->vtxArrayNrm, animPoseGetBaseData(pose)->bufferNrmNum * sizeof(Vec));
    }
    portAnimArrayRange(data->clr0VtxBuffer, data->clr0Num * sizeof(GXColor));
    portAnimArrayRange(data->texVtxBuffer, data->texVtxNum * 2 * sizeof(f32));
#endif
    GXInvalidateVtxCache();
    dispProc(-1, data->groupCount - 1, keyframeIdx, nextKeyframeIdx, keyframeBlend);
#ifdef TARGET_PC
    /* Cool Mode: the glasses on the head dispProc kept, in the model's solid stages (1 and 2: flag 2 is
     * stage 1, flags 1 and 4 stage 2; drawn twice is the same picture), and in stage 3 (see-through,
     * flag 8) only for a model with nothing solid. Some draws (menus) ask for one stage only. */
    portFunCoolDraw(pose, (xluMode != 3 || !(data->flags & 7)) ? mode : -1, matrix);
#endif
}

/** Stores the three paper texture matrices for the next draw (NULL for none). */
inline void animSetPaperMtx(Mtx m0, Mtx* m1, Mtx* m2) {
    if (m0 == NULL) {
        wp->paperMtxPtr[0] = NULL;
    } else {
        PSMTXCopy(m0, wp->paperMtx[0]);
        wp->paperMtxPtr[0] = &wp->paperMtx[0];
    }
    wp->paperMtxPtr[1] = m1;
    wp->paperMtxPtr[2] = m2;
}

// FAKE: the float-scratch block of animPoseDrawMtx as an inline helper (same code as animPoseMainSub); the sum becomes an inline local, numbered/coloured before posNum as in the target
static inline void apdScratchN(s32 posNum, s32 nrmNum) {
    s32 n = posNum + nrmNum;
    if (n <= wp->floatScratchRP) {
        if (wp->floatScratchWP + n > wp->floatScratchRP) {
            wp->floatScratchWP = 0;
        }
        wp->useFloatScratch = 1;
        wp->vtxArrayPos = &wp->floatScratch[wp->floatScratchWP];
        wp->floatScratchWP += posNum;
        wp->vtxArrayNrm = &wp->floatScratch[wp->floatScratchWP];
        wp->floatScratchWP += nrmNum;
    }
}
// FAKE: the C0 block of animPoseDrawMtx written as an inline helper; its locals become inline temps, which gives the target nonvolatile colours (m/data) and stack slots
static inline void apdEval(AnimationPose* pose, Mtx matrix, f32 rotY, f32 scale) {
    Mtx tmp;
    Mtx* m;
    Mtx rot;
    Mtx scl;
    AnimationPoseData* data;
  data = ANIM_FILE_DATA(*wp->files[pose->fileId].handle->data);
    m = (Mtx*)matrix;
    if ((!(pose->flags & ANIM_POSE_FLAG_PERA)) && rotY) {
        PSMTXRotRad(rot, 'y', 0.017453292f * rotY);
        PSMTXConcat(matrix, rot, tmp);
        m = &tmp;
    }
    if (1.0f != scale) {
        PSMTXScale(scl, scale, scale, scale);
        PSMTXConcat(*m, scl, tmp);
        m = &tmp;
    }
    g_modeling_mtx_lv = 0;
    g_modeling_mtx = &g_modeling_mtx_stack[0];
    PSMTXCopy(*m, *g_modeling_mtx);
    wp->curPose = pose;
    wp->curPoseData = data;
    evalProc(-1, data->groupCount - 1);
}
#pragma push
// FAKE: turns off lifetime splitting so the register allocation matches the target; removing it changes the code
#pragma opt_lifetimes off
/**
 * Draws pose poseId with matrix for draw stage xluMode, rotY and scale.
 * A pose with a paper overlay is drawn as that overlay,
 * textured with the pose's own image rendered offscreen and stretched to the overlay's shape.
 */
void animPoseDrawMtx(s32 poseId, Mtx matrix, s32 xluMode, f32 rotY, f32 scale) {
    PORT_POSE_GUARD(poseId, )
#ifdef TARGET_PC
    /* tests: the draws that follow named by the pose's model file (the lighting log, port/gxlog.h) */
    PORT_GXLOG_NAME(animPoseGetBaseDataId(poseId)->fileName);
    {
        static BOOL sCharMarked PORT_HOST_DATA = FALSE; /* (the pose drawn again below, marked: once) */
        if (!sCharMarked) {
            /* Remake models: drawn as the remake's model (port/remake_3d.h) */
            if (portRemakeModelDraw(poseId, matrix, xluMode, rotY, scale)) {
                return;
            }
            /* a GameCube-drawn character in a remake room (ours: the PM64, SPM and SS characters, the dojo, the
               Toadettes; or any with no remake model): its pixels marked, so the deferred light lights them as the
               remake's own characters (port/remake_3d.h portRemakeDeferredCharBegin) */
            if (portRemakeDeferredCharBegin()) {
                sCharMarked = TRUE;
                animPoseDrawMtx(poseId, matrix, xluMode, rotY, scale);
                sCharMarked = FALSE;
                portRemakeDeferredCharEnd();
                return;
            }
        }
    }
#endif
    Mtx m1;
    static Mtx mtx;
    Mtx m2;
    const char* name;
    AnimationPose* paper;
    AnimationPose* pose;
    s32 scratchNum[2];
    AnimationPoseData* pd;
    pose = &wp->poses[poseId];
    if (pose->paperId != (-1)) {
        if (pose->flags & (ANIM_POSE_FLAG_WORLD_POSITIONS | ANIM_POSE_FLAG_WORLD_MATRICES)) {
            apdEval(pose, matrix, rotY, scale);
        }
        paper = &wp->poses[pose->paperId];
        // FAKE: (animPoseGetBaseData) bypasses the macro so the real inline is used; its return temp keeps the paper wp load out of the early simplify pushes (wp r3 / files r4 / poses r5)
        pd = (animPoseGetBaseData)(paper);
        if (((xluMode != 2) || (!(pd->flags & 1))) && (!(pd->flags & (1 << xluMode)))) {
            return;
        }
        if (paper->typeFlags & ANIM_POSE_TYPE_SHARED_PAPER) {
            scratchNum[1] = pd->bufferPosNum;
            scratchNum[0] = pd->bufferNrmNum;
            apdScratchN(scratchNum[1], scratchNum[0]);
            name = ANIM_INDEX_NAME(pose->paperAnimIdx);
            if (ANIM_NAME_INDEX(name) != -1) {
                // FAKE: the inlined animPoseSetAnim (its animName param re-reads the paper anim id) adds the coalesced param copy the target has (p2 r29 / xluMode r28)
                animPoseSetAnim(pose->paperId, ANIM_INDEX_NAME(animPosePaperAnimId(pose)), FALSE);
            }
            paper->localTime = animTimeGetTime(paper->type);
            paper->lastFrameZero = -1;
            paper->lastFrameTime = 0.0f;
            paper->curKeyValue = 0;
            paper->loopTime = 0.0f;
            paper->localTime = pose->localTimeInit;
            animPoseMain(pose->paperId);
        }
        {
            struct smartEntry* t0 = pose->paperCapture0;
            struct smartEntry* t1 = pose->paperCapture1;
            wp->texObjs[0] = (t0) ? &pose->paperTexObj[0] : (NULL);
            wp->texObjs[1] = (t1) ? &pose->paperTexObj[1] : (NULL);
            wp->curTexObj = NULL;
            wp->texDatas[0] = t0;
            wp->texDatas[1] = t1;
            wp->curTexData = NULL;
            wp->paperTexMode0 = 1;
            wp->paperTexMode1 = 1;
        }
        paper->materialFlag = pose->materialFlag;
        paper->materialLightFlag = pose->materialLightFlag;
        paper->materialColor = pose->materialColor;
        paper->materialColor2 = pose->materialColor2;
        if (pose->flags & ANIM_POSE_FLAG_PAPER_RECT_CACHE) {
            PSMTXScale(m1, pose->paperTexScaleX, pose->paperTexScaleY, 1.0f);
#ifdef TARGET_PC
            PSMTXTrans(m2, pose->paperTexOfsX, pose->paperTexOfsY, 0.0f); /* GameCube byte 0x104 */
#else
            PSMTXTrans(m2, *((f32*)(0x104 + ((u8*)pose))), pose->paperTexOfsY, 0.0f);
#endif
            PSMTXConcat(m1, m2, m1);
            animSetPaperMtx(m1, NULL, NULL);
            PSMTXScale(m1, pose->paperScaleXZ, pose->paperScaleY, pose->paperScaleXZ);
            if (wp->inBattle) {
                PSMTXTrans(m2, 0.0f, 2.0f * pose->paperOfsY, 0.0f);
            } else {
                PSMTXTrans(m2, 0.0f, pose->paperOfsY, 0.0f);
            }
            PSMTXConcat(m2, m1, m1);
            PSMTXConcat(matrix, m1, mtx);
            matrix = mtx;
        } else {
            PSMTXScale(m1, pose->paperTexScaleX, pose->paperTexScaleY, 1.0f);
            PSMTXTrans(m2, pose->paperTexOfsX, pose->paperTexOfsY, 0.0f);
            PSMTXConcat(m1, m2, m1);
            PSMTXTrans(m2, 0.5f, 1.0f, 0.0f);
            PSMTXConcat(m1, m2, m1);
            PSMTXScale(m2, 1.0f / pose->paperScaleXZ, 1.0f / pose->paperScaleY, 1.0f);
            PSMTXConcat(m1, m2, m1);
            PSMTXTrans(m2, -0.5f, -1.0f, 0.0f);
            PSMTXConcat(m1, m2, m1);
            animSetPaperMtx(m1, NULL, NULL);
        }
    } else {
    pd = ANIM_FILE_DATA(*wp->files[pose->fileId].handle->data);
        if (((xluMode != 2) || (!(pd->flags & 1))) && (!(pd->flags & (1 << xluMode)))) {
            return;
        }
    }
    if (pose->paperId != (-1)) {
        _animPoseDrawMtx(paper, matrix, xluMode, rotY, scale);
        wp->paperMtxPtr[0] = NULL;
        wp->paperMtxPtr[1] = NULL;
        wp->paperMtxPtr[2] = NULL;
        if (paper->typeFlags & ANIM_POSE_TYPE_SHARED_PAPER) {
            wp->useFloatScratch = 0;
        }
    } else {
        _animPoseDrawMtx(pose, matrix, xluMode, rotY, scale);
    }
}
#pragma pop

#ifdef TARGET_PC
/* port/anim_pc.h: the paper overlay stepped as animPoseDrawMtx above steps it (a shared overlay at the pose's own
 * clock), for the remake's own model of a paper form drawn in its place; the game's timing stays */
int portAnimPaperState(int poseId, const char** file, const char** anim, float* frame) {
    AnimationPose* pose;
    AnimationPose* paper;
    AnimationPoseData* pd;
    AnimTableEntry* cur;
    if (poseId < 0 || poseId >= wp->totalPoses) {
        return 0;
    }
    pose = &wp->poses[poseId];
    if (pose->paperId == -1) {
        return 0;
    }
    paper = &wp->poses[pose->paperId];
    pd = animPoseGetBaseData(paper);
    if (paper->typeFlags & ANIM_POSE_TYPE_SHARED_PAPER) {
        const char* name = ANIM_INDEX_NAME(pose->paperAnimIdx);
        apdScratchN(pd->bufferPosNum, pd->bufferNrmNum);
        if (ANIM_NAME_INDEX(name) != -1) {
            animPoseSetAnim(pose->paperId, ANIM_INDEX_NAME(animPosePaperAnimId(pose)), FALSE);
        }
        paper->lastFrameZero = -1;
        paper->lastFrameTime = 0.0f;
        paper->curKeyValue = 0;
        paper->loopTime = 0.0f;
        paper->localTime = pose->localTimeInit;
        animPoseMain(pose->paperId);
        wp->useFloatScratch = 0;
    }
    cur = animPoseGetCurrentAnim(pose->paperId);
    *file = pd->fileName;
    *anim = cur != NULL ? cur->name : NULL;
    *frame = paper->localFrame;
    return 1;
}
#endif

u32 anim_ext_tex_size;

/** Sets the textures (and their data) the next paper overlay draw substitutes, and the paper texture mode. */
void animSetPaperTexObj(GXTexObj* obj1, GXTexObj* obj2, GXTexObj* obj3, void* data1, void* data2, void* data3, s32 paperTexMode, s32 unused) {
    wp->texObjs[0] = data1 ? obj1 : NULL;
    wp->texObjs[1] = data2 ? obj2 : NULL;
    wp->curTexObj = data3 ? obj3 : NULL;
    wp->texDatas[0] = data1;
    wp->texDatas[1] = data2;
    wp->curTexData = data3;
    wp->paperTexMode0 = paperTexMode;
    wp->paperTexMode1 = paperTexMode;
}

/**
 * Drops a reference to animation file fileId; the last user frees it
 * and its texture file (when nobody else uses that).
 */
inline void animPoseFileRelease(s32 fileId) {
    AnimationPoseFile* file = &wp->files[fileId];
    AnimationTextureFile* tex;

    file->references--;
    if (file->references <= 0) {
        file->active = 0;
        tex = &wp->textures[file->textureId];
        tex->references--;
        if (tex->references <= 0) {
            fileFree(tex->handle);
            tex->active = FALSE;
#ifdef TARGET_PC
            portAnimTexKeptDrop(); /* (a texture file went: its kept objects with it) */
#endif
        }
        fileFree(file->handle);
    }
}

/**
 * Releases pose poseId: paper overlays drop a reference;
 * normal poses free their world position and matrix buffers and their animation file.
 */
void animPoseRelease(s32 poseId) {
    PORT_POSE_GUARD(poseId, )
    AnimationPose* pose = &wp->poses[poseId];
#ifdef TARGET_PC
    if (portInterpInBetween() && !sInterpReleasing && sInterpReleaseCount < (int)(sizeof(sInterpReleases) / sizeof(s32))) {
        sInterpReleases[sInterpReleaseCount++] = poseId; /* after the frame drawn between the game's (animPoseInterpEnd) */
        return;
    }
#endif

    if ((u32)pose->typeFlags != 0) {
        animPaperPoseRelease(poseId);
    } else {
        if (pose->flags & ANIM_POSE_FLAG_WORLD_POSITIONS) {
            smartFree((smartEntry*)pose->worldPositions);
        }
        if (pose->flags & ANIM_POSE_FLAG_WORLD_MATRICES) {
            smartFree((smartEntry*)pose->worldMatrices);
        }
        animPoseFileRelease(pose->fileId);
        pose->flags = 0;
#ifdef TARGET_PC
        {
            int i;
            for (i = 0; i < REMAKE_CLIP_SLOTS; i++) { /* (its remake-only name goes with it) */
                if (sRemakeClip[i].pose == pose) {
                    sRemakeClip[i].pose = NULL;
                    sRemakeClip[i].name = NULL;
                }
            }
        }
#endif
    }
#ifdef TARGET_PC
    if (!(pose->flags & ANIM_POSE_FLAG_USED)) {
        portLuigiPoseGone(poseId); /* (Play as: an NPC stand-in made for this pose is forgotten, not left to its id's next user) */
    }
#endif
}

/** Drops a reference to the paper pose poseId and releases it with its file when no user is left. */
void animPaperPoseRelease(s32 poseId) {
    PORT_POSE_GUARD(poseId, )
    AnimationPose* pose = &wp->poses[poseId];

    pose->references--;
    if (pose->references < 0) {
        animPoseFileRelease(pose->fileId);
        pose->flags = 0;
    }
}

/**
 * Releases every pose of type type (0 field, 1 battle, 2 shared), e.g. when leaving a map or a battle;
 * releasing the battle poses also leaves battle mode. Then reallocates the vertex buffers of the rest.
 */
void animPoseAutoRelease(s32 type) {
    int i;
    AnimationPose* pose;

    for (i = 0; i < wp->totalPoses; i++) {
        pose = animPoseGetAnimPosePtr(i);
        if (pose->flags & ANIM_POSE_FLAG_USED && pose->type == type) {
            animPoseRelease(i);
        }
    }
    if (type == 1) {
        wp->inBattle = FALSE;
    }
    animPoseRefresh();
}

/** Offscreen draw callback: renders every pose that has a paper overlay into its own texture. */
static void animPaperPoseDisp(CameraId camId, void* param) {
    int i;
    AnimationPose* pose;

    for (i = 0, pose = wp->poses; i < wp->totalPoses; i++, pose++) {
        if (pose->flags & ANIM_POSE_FLAG_USED && pose->paperId != -1) {
            animPaperPoseDispSub(0, pose);
        }
    }
}

#include "sdk/DEMOInit.h"
void _animPoseDrawMtx(AnimationPose* pose, Mtx matrix, s32 xluMode, f32 rotY, f32 scale);
/**
 * Renders one pose with a paper overlay offscreen (unturned) into a texture sized to its screen bounding box,
 * so the overlay can be drawn with the character's image;
 * with rectangle caching on, the rectangle is only remeasured when it changes.
 */
static void animPaperPoseDispSub(s32 unused, AnimationPose* arg) {
    AnimationPose* pose;
    AnimData* d;
    Mtx m, save;
    GXColor col1;
    u16 h;
    GXColor col2;
    s32 lightFlag;
    u32 flags;
    s32 matFlag;
    u16 left, top, right, bottom;
    f32 scale, hh;
    s32 t, b, e, a, x1, y0, y1;
    u16 w;

    pose = arg;
    scale = 8.0f;
    if (!(arg->flags & ANIM_POSE_FLAG_USED)) {
        return;
    }
    // FAKE: dead int-guarded re-definition (COLOURING M). The second reaching def stops IRO pass-0 copy
    // propagation, so 'pose' stays a named local (numbered above d) instead of the low parameter vreg;
    // the arm is folded away (t is reassigned before its next use). Behaviour-identical.
    t = 0;
    if (t != 0) {
        pose = arg;
    }
    d = animPoseGetBaseData(pose)->anims[pose->animId].data;
#ifdef TARGET_PC
    /* Play as Luigi: a paper form (spin, plane, boat, ...) captures Luigi's
     * stand-in pose with its bounds; Mario's pose keeps the capture's state */
    pose = portLuigiPaperPose(arg);
    d = animPoseGetBaseData(pose)->anims[pose->animId].data;
#endif
    scale *= 25.74f / (d->bboxMax.y - d->bboxMin.y);
    hh = 0.75f * DEMOGetRenderModeObj()->efbHeight;
    sysWaitDrawSync();
    GXClearBoundingBox();
    MTXTrans(m, 0.0f, 0.25f * -(f32)DEMOGetRenderModeObj()->efbHeight - d->bboxMin.y * scale, 0.0f);
    flags = pose->flags;
    matFlag = pose->materialFlag;
    lightFlag = pose->materialLightFlag;
    col1 = pose->materialColor;
    col2 = pose->materialColor2;
    pose->flags = flags & ~ANIM_POSE_FLAG_PERA;
    pose->materialColor = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
    pose->materialColor2 = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
    pose->materialLightFlag = 0;
    if (pose->vivianType) {
        PSMTXCopy(pose->matrix, save);
        PSMTXCopy(m, pose->matrix);
    }
#ifdef TARGET_PC
    portPaperBoxBegin(); /* the box as the pixel engine counts it (port/paper_box.h) */
    /* Remake models: the remake's character drawn into the capture, so the paper form (plane, boat, tube, side-step,
     * pipe, spring, spin) wears it; the box is then the GX one (its vertices), and the sizes below stay the game's */
    if (!portRemakePaperCapture((s32)(pose - wp->poses), m, scale))
#endif
    _animPoseDrawMtx(pose, m, 2, 0.0f, scale);
    pose->flags = flags;
    pose->materialFlag = matFlag;
    pose->materialColor = col1;
    pose->materialColor2 = col2;
    pose->materialLightFlag = lightFlag;
    if (pose->vivianType) {
        PSMTXCopy(save, pose->matrix);
    }
#ifdef TARGET_PC
    pose = arg;
#endif
    sysWaitDrawSync();
    GXReadBoundingBox(&left, &top, &right, &bottom);
#ifdef TARGET_PC
    {
        /* PC port: the GameCube's box holds the pixels that passed the alpha test; the GX box here is the
         * vertices' extent, see-through margins and all (a lying sheet sank 1.7 units, under the inns' pillows) */
        u16 l2, t2, r2, b2;
        if (portPaperBoxEnd(&l2, &t2, &r2, &b2) && left <= right) {
            left = l2;
            top = t2;
            right = r2;
            bottom = b2;
        }
    }
#endif
    if (left > right) {
        left = 0;
        top = 0;
        right = 16;
        bottom = 16;
    }
    if (pose->flags & ANIM_POSE_FLAG_PAPER_RECT_CACHE && pose->flags & ANIM_POSE_FLAG_PAPER_RECT_DIRTY &&
        gp->inBattle) {
        a = d->bboxMin.x * scale + (s32)(DEMOGetRenderModeObj()->fbWidth / 2);
        x1 = d->bboxMax.x * scale + (s32)(DEMOGetRenderModeObj()->fbWidth / 2);
        y0 = hh - scale * (d->bboxMax.y - d->bboxMin.y);
        y1 = hh;
        if (a <= left && x1 >= right && y0 <= top && y1 >= bottom) {
            left = a;
            right = x1;
            top = y0;
            bottom = y1;
        }
    }
    if (left < 2) {
        left = 2;
    }
    if (top < 2) {
        top = 2;
    }
    if (right > DEMOGetRenderModeObj()->fbWidth - 2) {
        right = DEMOGetRenderModeObj()->fbWidth - 2;
    }
    if (bottom > DEMOGetRenderModeObj()->efbHeight - 2) {
        bottom = DEMOGetRenderModeObj()->efbHeight - 2;
    }
    if (pose->flags & ANIM_POSE_FLAG_PAPER_RECT_CACHE) {
        if (pose->flags & ANIM_POSE_FLAG_PAPER_RECT_DIRTY) {
            a = DEMOGetRenderModeObj()->fbWidth / 2 - left;
            t = right - DEMOGetRenderModeObj()->fbWidth / 2;
            b = a;
            if (a < t) {
                b = t;
            }
            a = 0.5f * b;
            e = 0.14881f * (bottom - top);
            pose->paperRectLeft = DEMOGetRenderModeObj()->fbWidth / 2 - b - a;
            pose->paperRectRight = DEMOGetRenderModeObj()->fbWidth / 2 + b + a;
            pose->paperRectTop = top - e;
            pose->paperRectBottom = bottom + e;
            pose->paperScaleXZ = (8.0f / scale) * ((f32)(pose->paperRectRight - pose->paperRectLeft) / 150.0f);
            pose->paperScaleY = (8.0f / scale) * ((f32)(pose->paperRectBottom - pose->paperRectTop) / 215.0f);
            pose->paperOfsY = d->bboxMin.y + (hh - bottom) / scale;
            pose->flags &= ~ANIM_POSE_FLAG_PAPER_RECT_DIRTY;
        }
    } else {
        s32 padX; // first the left half-width, then the horizontal padding
        s32 padY;
        padX = DEMOGetRenderModeObj()->fbWidth / 2 - left;
        t = right - DEMOGetRenderModeObj()->fbWidth / 2;
        b = padX;
        if (padX < t) {
            b = t;
        }
        padX = 0.5f * b;
        padY = 0.14881f * (bottom - top);
        pose->paperRectLeft = DEMOGetRenderModeObj()->fbWidth / 2 - b - padX;
        pose->paperRectRight = DEMOGetRenderModeObj()->fbWidth / 2 + b + padX;
        pose->paperRectTop = top - padY;
        pose->paperRectBottom = bottom + padY;
        pose->paperScaleXZ = (8.0f / scale) * ((f32)(pose->paperRectRight - pose->paperRectLeft) / 150.0f);
        pose->paperScaleY = (8.0f / scale) * ((f32)(pose->paperRectBottom - pose->paperRectTop) / 215.0f);
        pose->paperOfsY = d->bboxMin.y + (hh - bottom) / scale;
    }
    left -= 2;
    top -= 2;
    right += 2;
    bottom += 2;
    left -= left & 1;
    top -= top & 1;
    right += right & 1;
    bottom += bottom & 1;
    w = right - left;
    h = bottom - top;
    pose->paperTexOfsX = -((f32)left - pose->paperRectLeft) / (f32)(pose->paperRectRight - pose->paperRectLeft);
    pose->paperTexOfsY = -((f32)top - pose->paperRectTop) / (f32)(pose->paperRectBottom - pose->paperRectTop);
    pose->paperTexScaleX = (f32)(pose->paperRectRight - pose->paperRectLeft) / (f32)w;
    pose->paperTexScaleY = (f32)(pose->paperRectBottom - pose->paperRectTop) / (f32)h;
    GXSetTexCopySrc(left, top, w, h);
    GXSetTexCopyDst(w, h, GX_TF_RGB5A3, GX_FALSE);
    pose->paperCapture0 = smartAlloc(GXGetTexBufferSize(w, h, GX_TF_RGB5A3, GX_FALSE, 0), 3);
#ifdef TARGET_PC
    if (!pose->paperCapture0) {
        pose->paperCapture1 = 0;
        return;
    }
#endif
    GXCopyTex(pose->paperCapture0->address, GX_TRUE);
    GXPixModeSync();
    GXInitTexObj(&pose->paperTexObj[0], pose->paperCapture0->address, w, h, GX_TF_RGB5A3, GX_CLAMP, GX_CLAMP, GX_FALSE);
    pose->paperCapture1 = 0;
}

void _animPoseDrawMtx(AnimationPose* pose, Mtx matrix, s32 xluMode, f32 rotY, f32 scale);
#include "sdk/DEMOInit.h"
// target .bss/.sbss pad (uninitialised objects are emitted in reverse order, so this sits last)

#ifdef PORT_MODS
#include "port/hooks/src_driver_animdrv.h"
#endif
/** Returns the id of the first used pose of type type loaded from animation file name, or -1. */
inline s32 animPoseSearchName(const char* name, s32 type) {
    AnimationPose* pose;
    s32 i;

    for (i = 0; i < wp->totalPoses; i++) {
        pose = &wp->poses[i];
        if (pose->flags & ANIM_POSE_FLAG_USED && pose->type == type &&
            !strcmp(animPoseGetBaseData(pose)->fileName, name)) {
            break;
        }
    }
    if (i == wp->totalPoses) {
        i = -1;
    }
    return i;
}

#pragma push
// FAKE: turns off lifetime splitting so the register allocation matches the target; removing it changes the code
#pragma opt_lifetimes off
/**
 * Renders frame frame of animation anim of the loaded pose group at scale into the EFB (white material, no paper
 * effect), copies its bounding box to a new RGB5A3 texture (*image, obj)
 * and returns the box relative to the screen centre in x0..y1; the pose is restored afterwards.
 * Used by extdrv for its crowds of flat sprites.
 * The clamp of the bottom edge tests top instead of bottom, as in the original.
 */
void animPoseDisp_MakeExtTexture(const char* group, const char* anim, f32 frame, f32 scale, GXTexObj* obj,
                                 smartEntry** image, s32* x0, s32* y0, s32* x1, s32* y1) {
    AnimationPose* pose;
    AnimationPose backup;
    Mtx m;
    GXColor col1, col2;
    u32 flags;
    s32 matFlag;
    u16 left, top, right, bottom;
    u16 w, h;
    f32 hw, hh;
    s32 i;

    i = animPoseSearchName(group, gp->inBattle != 0);
    if (i < 0) {
        return;
    }
    pose = &wp->poses[i];
    backup = *pose;
    pose->paperId = -1;
    animPoseSetAnim(i, anim, FALSE);
    pose->localTime = animTimeGetTime(pose->type);
    pose->lastFrameZero = -1;
    pose->lastFrameTime = 0.0f;
    pose->curKeyValue = 0;
    pose->loopTime = 0.0f;
    animPoseSetLocalTime(i, frame);
    animPoseMain(i);

    hw = 0.5f * DEMOGetRenderModeObj()->fbWidth;
    hh = 0.75f * DEMOGetRenderModeObj()->efbHeight;
    sysWaitDrawSync();
    GXClearBoundingBox();
    MTXTrans(m, 0.0f, 0.25f * -(f32)DEMOGetRenderModeObj()->efbHeight, 0.0f);
    flags = pose->flags;
    matFlag = pose->materialFlag;
    col1 = pose->materialColor;
    col2 = pose->materialColor2;
    pose->flags = flags & ~ANIM_POSE_FLAG_PERA;
    pose->materialFlag = 0;
    pose->materialColor = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
    pose->materialColor2 = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
    _animPoseDrawMtx(pose, m, 1, 0.0f, scale);
    _animPoseDrawMtx(pose, m, 2, 0.0f, scale);
    _animPoseDrawMtx(pose, m, 3, 0.0f, scale);
    pose->materialColor = col1;
    pose->materialColor2 = col2;
    pose->flags = flags;
    pose->materialFlag = matFlag;
    sysWaitDrawSync();
    GXReadBoundingBox(&left, &top, &right, &bottom);
    if (left > right) {
        top = left = 0;
        bottom = right = 16;
    }
    if (left < 2) {
        left = 2;
    }
    if (top < 2) {
        top = 2;
    }
    if (right > DEMOGetRenderModeObj()->fbWidth - 2) {
        right = DEMOGetRenderModeObj()->fbWidth - 2;
    }
    if (top > DEMOGetRenderModeObj()->efbHeight - 2) {
        top = DEMOGetRenderModeObj()->efbHeight - 2;
    }
    left -= left & 1;
    top -= top & 1;
    right += right & 1;
    bottom += bottom & 1;
    w = right - left;
    h = bottom - top;
    GXSetTexCopySrc(left, top, w, h);
    GXSetTexCopyDst(w, h, GX_TF_RGB5A3, GX_FALSE);
    anim_ext_tex_size += GXGetTexBufferSize(w, h, GX_TF_RGB5A3, GX_FALSE, 0);
    *image = smartAlloc(GXGetTexBufferSize(w, h, GX_TF_RGB5A3, GX_FALSE, 0), 1);
#ifdef TARGET_PC
    if (*image == NULL) {
        /* PC port: smartAlloc returns NULL when the heap has no room: no texture (an empty box, *image NULL) */
        *x0 = *y0 = *x1 = *y1 = 0;
        *pose = backup;
        return;
    }
#endif
    GXCopyTex((*image)->address, GX_TRUE);
    GXPixModeSync();
    GXInitTexObj(obj, (*image)->address, w, h, GX_TF_RGB5A3, GX_CLAMP, GX_CLAMP, GX_FALSE);
    *x0 = left - (s32)hw;
    *y0 = top - (s32)hh;
    *x1 = right - (s32)hw;
    *y1 = bottom - (s32)hh;
    *pose = backup;
}
#pragma pop

/** Copies the three paper texture matrices for the next draw (NULL for none). */
void animSetPaperTexMtx(Mtx mtx1, Mtx mtx2, Mtx mtx3) {
    if (mtx1 == NULL) {
        wp->paperMtxPtr[0] = NULL;
    } else {
        PSMTXCopy(mtx1, wp->paperMtx[0]);
        wp->paperMtxPtr[0] = &wp->paperMtx[0];
    }
    if (mtx2 == NULL) {
        wp->paperMtxPtr[1] = NULL;
    } else {
        PSMTXCopy(mtx2, wp->paperMtx[1]);
        wp->paperMtxPtr[1] = &wp->paperMtx[1];
    }
    if (mtx3 == NULL) {
        wp->paperMtxPtr[2] = NULL;
    } else {
        PSMTXCopy(mtx3, wp->paperMtx[2]);
        wp->paperMtxPtr[2] = &wp->paperMtx[2];
    }
}

/**
 * Starts loading animation file name and its textures in group's archive in the background,
 * with callback for the model; TRUE once both are loaded (or missing), FALSE while still loading.
 */
BOOL animGroupBaseAsync(const char* name, s32 group, void* callback) {
    FileEntry* model;
    FileEntry* anim;

    switch (group) {
        case 0:
            fileSetCurrentArchiveType(1);
            break;
        case 1:
            fileSetCurrentArchiveType(2);
            break;
        case 2:
            fileSetCurrentArchiveType(0);
            break;
    }
    model = fileAsyncf(5, callback, "%s/%s", "a", name);
    anim = fileAsyncf(4, NULL, "%s/%s-", "a", animGetTexName(name));
    if (fileAsyncMissing(model)) {
        return TRUE;
    }
    if (model == NULL) {
        return FALSE;
    }
    if (fileAsyncMissing(anim)) {
        return TRUE;
    }
    return anim != NULL;
}

/** Returns the texture file name the animation file name uses, from a/ag2tg.bin; "" if it is not listed. */
const char* animGetTexName(const char* name) {
    void** data = wp->mp_ag2tg->data;
    s32 size;
    s32 i;
    char* entry;

    size = ((smartEntry*)data)->size; // file data handle: address, then size
    entry = data[0];

    for (i = 0; i < size; entry += 0x20, i += 0x20) {
        if (!strcmp(entry, name)) {
            return entry + 0x20;
        }
    }
    return "";
}

// FAKE: stand-in for a function the linker stripped; codegen runs bottom-up, so its 0.0f, the
// degrees-to-radians factor and the int-to-float conversion constant land in the pool in the target
// order. It is dead-stripped at link and emits nothing in the DOL.
void animStrippedPool(f32* p, u32 n) {
    p[0] = 0.0f;
    p[1] = 0.017453292f * p[1];
    p[2] = n;
}

/** Returns pose poseId's entry. */
AnimationPose* animPoseGetAnimPosePtr(s32 poseId) {
    return &wp->poses[poseId];
}

/** Returns the data of pose poseId's current animation. */
AnimData* animPoseGetAnimDataPtr(s32 poseId) {
    AnimationPose* pose = animPoseGetAnimPosePtr(poseId);
    return animPoseGetAnimBaseDataPtr(poseId)->anims[pose->animId].data;
}

/** Returns the animation file data pose poseId was loaded from. */
AnimationPoseData* animPoseGetAnimBaseDataPtr(s32 poseId) {
    AnimationPose* pose = animPoseGetAnimPosePtr(poseId);
    return ANIM_FILE_DATA(*wp->files[pose->fileId].handle->data);
}

/** Returns the table entry (name and data) of pose poseId's current animation. */
AnimTableEntry* animPoseGetCurrentAnim(s32 poseId) {
    AnimationPoseData* data = animPoseGetAnimBaseDataPtr(poseId);
    return &data->anims[animPoseGetAnimPosePtr(poseId)->animId];
}

/** Tells whether pose poseId's animation file has translucent parts (file flag 8). */
BOOL animPoseTestXLU(s32 poseId) {
    PORT_POSE_GUARD(poseId, FALSE)
    return (animPoseGetAnimBaseDataPtr(poseId)->flags >> 3) & 1;
}

/**
 * Walks the pose's group tree from groupId and pushes each visible group's node matrix,
 * storing the groups' world positions or matrices when the pose asked for them; it does not draw.
 */
static void evalProc(s32 parentId, s32 groupId) {
    AnimPoseGroup* group;
    AnimPoseGroup* parent;
    AnimPoseNode* node;
    AnimationPose* pose;
    AnimationPoseData* data;
    f32 sx, sy, sz;

    if (groupId == -1) {
        return;
    }
#ifdef TARGET_PC
    if (animTooDeep()) {
        return;
    }
#endif
    pose = wp->curPose;
    data = wp->curPoseData;
    group = &data->groups[groupId];
    if (pose->groupVisibility[group->visibilityId]) {
        pose = wp->curPose;
        node = (AnimPoseNode*)((u32*)pose->nodes + group->nodeId);
        if (group->useSSC) {
#ifdef TARGET_PC
            /* a model made from Sticker Star's (port/src/common/ss_model_make_pc.c): useSSC is 2 plus its parent
             * group's index, whose own scale is taken off, flagged or not. parentId can't be used: a brother is
             * drawn with the one before it as parentId */
            if (group->useSSC >= 2 && group->useSSC - 2 < data->groupCount) {
                AnimPoseNode* pnode =
                    (AnimPoseNode*)((u32*)pose->nodes + data->groups[group->useSSC - 2].nodeId);
                sx = pnode->scale.x;
                sy = pnode->scale.y;
                sz = pnode->scale.z;
            } else
#endif
            if (parentId == -1) {
                sx = sy = sz = 1.0f;
            } else {
                parent = &data->groups[parentId];
                if (!parent->useSSC) {
                    sx = sy = sz = 1.0f;
                } else {
                    AnimPoseNode* pnode = (AnimPoseNode*)((u32*)pose->nodes + parent->nodeId);
                    sx = pnode->scale.x;
                    sy = pnode->scale.y;
                    sz = pnode->scale.z;
                }
            }
            pushGXModelMtx_JointNode__(node, sx, sy, sz);
        } else {
            pushGXModelMtx_TransformNode__(node);
        }
#ifdef TARGET_PC
        portJointBend(groupId);
#endif
        if (wp->curPose->flags & ANIM_POSE_FLAG_WORLD_POSITIONS) {
            Vec pos = {0.0f, 0.0f, 0.0f};
            pos.x = (*g_modeling_mtx)[0][3];
            pos.y = (*g_modeling_mtx)[1][3];
            pos.z = (*g_modeling_mtx)[2][3];
            (*wp->curPose->worldPositions)[groupId] = pos;
        }
        if (wp->curPose->flags & ANIM_POSE_FLAG_WORLD_MATRICES) {
            PSMTXCopy(*g_modeling_mtx, (*wp->curPose->worldMatrices)[groupId]);
        }
        if (!(wp->curPose->flags & ANIM_POSE_FLAG_VIVIAN) || groupId != wp->curPose->vivianGroupNo[0]) {
            evalProc(groupId, group->childGroupId);
        }
        g_modeling_mtx_lv--;
        g_modeling_mtx = &g_modeling_mtx_stack[g_modeling_mtx_lv];
    }
    evalProc(groupId, group->brotherGroupId);
}

#ifdef TARGET_PC
const unsigned char* gPortAnimShapeMask;

/* PC port (port/include/port/costume.h): each group's model matrix of pose
 * poseId as its animation is now, under matrix, as a draw would push them
 * (evalProc), into out[]; groups hidden (or under a hidden one) are left all
 * zero. The pose's own state is as it was. */
s32 portAnimPoseGroupMatrices(s32 poseId, Mtx matrix, Mtx* out, s32 max) {
    AnimationPose* pose;
    AnimationPoseData* data;
    AnimationPose* curPose;
    AnimationPoseData* curPoseData;
    Mtx** worldMatrices;
    Mtx* array;
    u32 flags;

    if (poseId < 0 || poseId >= wp->totalPoses) {
        return 0;
    }
    pose = &wp->poses[poseId];
    if (!(pose->flags & ANIM_POSE_FLAG_USED) || pose->lastFrameZero == -1) {
        return 0; /* (not stepped yet: its nodes aren't set) */
    }
    data = animPoseGetBaseData(pose);
    if (data == NULL || data->groupCount <= 0 || data->groupCount > max) {
        return 0;
    }
    memset(out, 0, sizeof(Mtx) * data->groupCount);
    flags = pose->flags;
    worldMatrices = pose->worldMatrices;
    curPose = wp->curPose;
    curPoseData = wp->curPoseData;
    array = out;
    pose->worldMatrices = &array;
    pose->flags = (flags | ANIM_POSE_FLAG_WORLD_MATRICES) & ~(ANIM_POSE_FLAG_WORLD_POSITIONS | ANIM_POSE_FLAG_VIVIAN);
    g_modeling_mtx_lv = 0;
    g_modeling_mtx = &g_modeling_mtx_stack[0];
    PSMTXCopy(matrix, *g_modeling_mtx);
    wp->curPose = pose;
    wp->curPoseData = data;
    evalProc(-1, data->groupCount - 1);
    pose->flags = flags;
    pose->worldMatrices = worldMatrices;
    wp->curPose = curPose;
    wp->curPoseData = curPoseData;
    return data->groupCount;
}
#endif

/**
 * Makes pose poseId record the world position of each of its groups
 * when evaluated (for attaching things to body parts), allocating the buffer from the pose's heap.
 */
void animPoseWorldPositionEvalOn(s32 poseId) {
    PORT_POSE_GUARD(poseId, )
    AnimationPose* pose = &wp->poses[poseId];
    AnimationPoseData* data = animPoseGetBaseData(pose);
    u8 heap;

    if (!(pose->flags & ANIM_POSE_FLAG_WORLD_POSITIONS)) {
        pose->flags |= ANIM_POSE_FLAG_WORLD_POSITIONS;
        switch (pose->type) {
            case 0:
                heap = 1;
                break;
            case 1:
                heap = 2;
                break;
            case 2:
                heap = 0;
                break;
        }
        pose->numWorldPositions = data->groupCount;
        pose->worldPositions = (Vec**)smartAlloc(sizeof(Vec) * data->groupCount, heap);
    }
}

/** Stops pose poseId recording group world positions and frees the buffer. */
void L_animPoseWorldPositionEvalOff(s32 poseId) {
    PORT_POSE_GUARD(poseId, )
    AnimationPose* pose = &wp->poses[poseId];

    if (pose->flags & ANIM_POSE_FLAG_WORLD_POSITIONS) {
        pose->flags &= ~ANIM_POSE_FLAG_WORLD_POSITIONS;
        smartFree((smartEntry*)pose->worldPositions);
        pose->worldPositions = NULL;
    }
}

/**
 * Makes pose poseId record the world matrix of each of its groups when evaluated,
 * allocating the buffer from the pose's heap.
 */
void animPoseWorldMatrixEvalOn(s32 poseId) {
    PORT_POSE_GUARD(poseId, )
    AnimationPose* pose = &wp->poses[poseId];
    AnimationPoseData* data = animPoseGetBaseData(pose);
    u8 heap;

    if (!(pose->flags & ANIM_POSE_FLAG_WORLD_MATRICES)) {
        pose->flags |= ANIM_POSE_FLAG_WORLD_MATRICES;
        switch (pose->type) {
            case 0:
                heap = 1;
                break;
            case 1:
                heap = 2;
                break;
            case 2:
                heap = 0;
                break;
        }
        pose->numWorldMatrices = data->groupCount;
        pose->worldMatrices = (Mtx**)smartAlloc(sizeof(Mtx) * data->groupCount, heap);
    }
}

/** Updates Vivian's (or Marilyn's or Beldam's) hair and tail chain this frame with the character's position pos. */
void animPoseVivianMain(s32 poseId, Vec* pos) {
    PORT_POSE_GUARD(poseId, )
    AnimationPose* pose = &wp->poses[poseId];

    pose->flags |= ANIM_POSE_FLAG_VIVIAN;
    pose->matrix[0][3] = pos->x;
    pose->matrix[1][3] = pos->y;
    pose->matrix[2][3] = pos->z;
}

/** Which of the chain-haired characters pose poseId is: 0 none, 1 Vivian, 2 Marilyn, 3 Beldam. */
s32 animPoseGetVivianType(s32 poseId) {
    PORT_POSE_GUARD(poseId, 0)
    AnimationPose* pose = &wp->poses[poseId];
    return pose->vivianType;
}

/** Sets a callback called with userData before each group of pose poseId is drawn. */
void animPoseSetDispCallBack(s32 poseId, void* callback, void* userData) {
    PORT_POSE_GUARD(poseId, )
    AnimationPose* pose = &wp->poses[poseId];
    pose->dispCallback = callback;
    pose->dispUserDataCallback = userData;
}

/**
 * Evaluates a pose's animation; shared paper poses evaluate into the float scratch buffer instead of their own
 * vertex buffers.
 */
inline void animPoseMainSub(AnimationPose* pose) {
    s32 id = (u32)((u8*)pose - (u8*)wp->poses) / sizeof(AnimationPose);
    if (pose->typeFlags & ANIM_POSE_TYPE_SHARED_PAPER) {
        AnimationPoseData* data = animPoseGetBaseData(pose);
        s32 posNum = data->bufferPosNum;
        s32 nrmNum = data->bufferNrmNum;
        if (posNum + nrmNum <= wp->floatScratchRP) {
            if (wp->floatScratchWP + (posNum + nrmNum) > wp->floatScratchRP) {
                wp->floatScratchWP = 0;
            }
            wp->useFloatScratch = 1;
            wp->vtxArrayPos = &wp->floatScratch[wp->floatScratchWP];
            wp->floatScratchWP += posNum;
            wp->vtxArrayNrm = &wp->floatScratch[wp->floatScratchWP];
            wp->floatScratchWP += nrmNum;
        }
        animPoseMain(id);
        wp->useFloatScratch = 0;
    } else {
        animPoseMain(id);
    }
}

/**
 * Draws one shape shapeId of pose poseId on its own (evaluating the pose first if needed),
 * saving and restoring the driver's current draw state around it.
 */
void animPoseDrawShape(s32 poseId, s32 shapeId) {
    PORT_POSE_GUARD(poseId, )
    AnimationPose* pose;
    GXTexObj* texObj0;
    GXTexObj* texObj1;
    GXTexObj* curTexObj;
    void* texData0;
    void* texData1;
    void* curTexData;
    Mtx* paperMtx0;
    Mtx* paperMtx1;
    Mtx* paperMtx2;
    AnimationPose* curPose;
    AnimData* curAnimData;
    AnimationPoseData* curPoseData;
    u32 d8;
    u32 dc;

    pose = &wp->poses[poseId];
    curPose = wp->curPose;
    curAnimData = wp->curAnimData;
    curPoseData = wp->curPoseData;
    texObj0 = wp->texObjs[0];
    texObj1 = wp->texObjs[1];
    curTexObj = wp->curTexObj;
    texData0 = wp->texDatas[0];
    texData1 = wp->texDatas[1];
    curTexData = wp->curTexData;
    paperMtx0 = wp->paperMtxPtr[0];
    paperMtx1 = wp->paperMtxPtr[1];
    paperMtx2 = wp->paperMtxPtr[2];
    d8 = wp->paperTexMode0;
    dc = wp->paperTexMode1;

    wp->curPose = pose;
    wp->curAnimData = animPoseGetBaseData(pose)->anims[pose->animId].data;
    wp->curPoseData = animPoseGetBaseData(pose);
    wp->texObjs[0] = NULL;
    wp->texObjs[1] = NULL;
    wp->curTexObj = NULL;
    wp->texDatas[0] = NULL;
    wp->texDatas[1] = NULL;
    wp->curTexData = NULL;
    wp->paperMtxPtr[0] = NULL;
    wp->paperMtxPtr[1] = NULL;
    wp->paperMtxPtr[2] = NULL;
    wp->paperTexMode0 = 0;
    wp->paperTexMode1 = 0;

    if (pose->lastFrameZero == -1) {
        animPoseMainSub(pose);
    }
    renderProc(shapeId, pose->keyframeIdx);

    wp->curPose = curPose;
    wp->curAnimData = curAnimData;
    wp->curPoseData = curPoseData;
    wp->texObjs[0] = texObj0;
    wp->texObjs[1] = texObj1;
    wp->curTexObj = curTexObj;
    wp->texDatas[0] = texData0;
    wp->texDatas[1] = texData1;
    wp->curTexData = curTexData;
    wp->paperMtxPtr[0] = paperMtx0;
    wp->paperMtxPtr[1] = paperMtx1;
    wp->paperMtxPtr[2] = paperMtx2;
    wp->paperTexMode0 = d8;
    wp->paperTexMode1 = dc;
}

/** Returns the index of the shape named name in pose poseId's animation file, or -1. */
s32 animPoseGetShapeIdx(s32 poseId, const char* name) {
    PORT_POSE_GUARD(poseId, -1)
    AnimationPoseData* data;
    AnimPoseShape* shape;
    s32 i;

    data = animPoseGetAnimBaseDataPtr(poseId);
    shape = data->shapes;
    for (i = 0; i < data->shapeCount; i++, shape++) {
        if (!strcmp(shape->name, name)) {
            return i;
        }
    }
    return -1;
}

/** Returns the index of the group named name in pose poseId's animation file, or -1. */
s32 animPoseGetGroupIdx(s32 poseId, const char* name) {
    PORT_POSE_GUARD(poseId, -1)
    AnimationPoseData* data;
    AnimPoseGroup* group;
    s32 i;

    data = animPoseGetAnimBaseDataPtr(poseId);
    group = data->groups;
    for (i = 0; i < data->groupCount; i++, group++) {
        if (!strcmp(group->name, name)) {
            return i;
        }
    }
    return -1;
}

/** Returns the name of group group of pose poseId's animation file. */
const char* animPoseGetGroupName(s32 poseId, s32 group) {
    return animPoseGetAnimBaseDataPtr(poseId)->groups[group].name;
}

// .bss definitions last, reverse target order: emitted g_modeling_mtx_stack, work, tanfTbl as in the target
// (asm references alone would order them by first use)
#if VERSION >= VERSION_JP
f32 tanfTbl[0xB2];
AnimationWork work;
Mtx g_modeling_mtx_stack[ANIM_MTX_STACK];
#endif

#ifdef TARGET_PC
#include "port/cosmetics.h"
/* Cosmetics (port/include/port/cosmetics.h): a loaded texture file's
 * textures, as animSetMaterial_Texture reads them */
static int portAnimFileTextures(AnimationTextureFile* t, PortTexInfo* out, int max) {
    TEXPalette* pal = *(TEXPalette**)t->handle->data;
    s32 n;
    if (pal == NULL) {
        return 0;
    }
    for (n = 0; n < (s32)pal->numDescriptors && n < max; n++) {
        TEXDescriptor* d = TEXGet(pal, n);
        if (d == NULL || d->textureHeader == NULL) {
            break;
        }
        out[n].data = d->textureHeader->data;
        out[n].width = d->textureHeader->width;
        out[n].height = d->textureHeader->height;
        out[n].format = (int)d->textureHeader->format;
        out[n].tlut = d->CLUTHeader != NULL ? d->CLUTHeader->data : NULL;
        out[n].tlutFormat = d->CLUTHeader != NULL ? (int)d->CLUTHeader->format : 0;
        out[n].tlutCount = d->CLUTHeader != NULL ? d->CLUTHeader->numEntries : 0;
        out[n].mipmap = d->textureHeader->minLOD != d->textureHeader->maxLOD;
    }
    return n;
}

int portAnimTextures(const char* file, PortTexInfo* out, int max) {
    s32 i;
    if (wp->textures == NULL) {
        return 0; /* (before animInit) */
    }
    for (i = 0; i < wp->totalTextures; i++) {
        AnimationTextureFile* t = &wp->textures[i];
        if (!t->active || t->handle == NULL || t->handle->data == NULL || strcmp(t->handle->filename, file) != 0) {
            continue;
        }
        return portAnimFileTextures(t, out, max);
    }
    return 0;
}

int portAnimTexturesAt(int slot, PortTexInfo* out, int max) {
    AnimationTextureFile* t;
    if (wp->textures == NULL || slot < 0 || slot >= wp->totalTextures) {
        return -1;
    }
    t = &wp->textures[slot];
    if (!t->active || t->handle == NULL || t->handle->data == NULL) {
        return 0;
    }
    return portAnimFileTextures(t, out, max);
}

#endif

#ifdef TARGET_PC
/* A pose drawn by the port as something else (port/src/common/pm64_partner_pc.c): its paper turn stepped
 * once, as _animPoseDrawMtx steps it for the pose it draws (the overlay when it has one), without drawing
 * it (a pose drawn with disableDraw still draws its shapes, in whatever material was set last: another
 * model's textures on it). The game waits on the turn (animPoseGetPeraEnd). *flip: -1 when the pose is
 * drawn mirrored (scaleZFlip). Returns the angle it faces (rotY when it isn't turning). */
float portAnimPoseStepTurn(int poseId, float rotY, float* flip) {
    AnimationPose* pose = &wp->poses[poseId];
    f32 diff;
    int n;
    if (pose->paperId != -1) {
        pose = &wp->poses[pose->paperId];
    }
    *flip = 1.0f;
    if (!(pose->flags & ANIM_POSE_FLAG_PERA)) {
        return rotY;
    }
    *flip = pose->scaleZFlip == -1.0f ? -1.0f : 1.0f;
    if (portPaperShadowPass()) {
        return pose->rotationY;
    }
    pose->peraRotY = rotY + -90.0f;
    diff = _animClampAngle2(_animCamAngle() - pose->peraRotY);
    if ((diff > 90.0f && diff <= 270.0f) || (diff < -90.0f && diff >= -270.0f)) {
        pose->peraTargetRotY = _animClampAngle2(180.0f + _animCamAngle());
    } else {
        pose->peraTargetRotY = _animCamAngle();
    }
    while (pose->peraTargetRotY - pose->rotationY > 180.0f) {
        pose->rotationY += 360.0f;
    }
    while (pose->peraTargetRotY - pose->rotationY < -180.0f) {
        pose->rotationY -= 360.0f;
    }
    if (pose->flags & ANIM_POSE_FLAG_INSTANT_TURN) {
        pose->rotationY = pose->peraTargetRotY;
    } else {
        for (n = portDrawFramesPose() > 1 ? portDrawFramesPose() : 1; n > 0; n--) {
            pose->rotationY += 0.1f * (pose->peraTargetRotY - pose->rotationY);
        }
    }
    return pose->rotationY;
}
#endif

#ifdef PORT_MODS
#include "port/hooks/src_driver_animdrv.inc"
#endif
