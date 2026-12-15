#ifndef PORT_ANIM_PC_H
#define PORT_ANIM_PC_H
/* Anim model loading on PC ('a/<name>' files, filemgr type 5, animdrv.c).
 * See docs/TECHNICAL.md, "Loader design".
 *
 * portAnimDecode decodes the big-endian model with the generated descriptors
 * (port/bedecode/anim.spec) into a per-blob arena:
 *   - the AnimationPoseData root and every CPU-read table (shapes, draws,
 *     groups, textures, anim table, each AnimData with its keyframes) become
 *     native structs; vertex position/normal/node base values become native
 *     floats (the CPU copies and animates them into the pose's own buffers);
 *   - GX arrays (colors, texcoords) stay big-endian in the blob, which filemgr
 *     registers with portGXRegisterDiscBlob;
 *   - index tables (posIndex & co., a u32 per index) and the byte-only delta
 *     tables stay in the blob: animdrv reads indices with portBE16/portBE32.
 * The native root does not fit in the disc header (25 pointers), so it lives
 * in the arena and the blob's first 16 bytes are overwritten with a marker
 * and the root pointer: portAnimRoot(blob) is what animdrv uses wherever the
 * GameCube code casts *handle->data to AnimationPoseData*.
 *
 * Idempotent (a decoded blob is recognised by its marker and the registry);
 * decoding a new model at an address that held an earlier one frees the old
 * arena. The blob must not move afterwards (filemgr pins typed files). */
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_ANIM_MAGIC 0x4D494E41u /* "ANIM" read little-endian; never a disc mSize (BE) here */

/* A shape's cullMode past the game's own four (0 back, 1 front, 2 all, 3 none; a disc model never has more):
 * PORT_ANIM_CULL_OWN + 0 or 1, its back or its front faces culled as its model winds them, swapped while the
 * matrix it's drawn with mirrors it (a negative scale: an NPC turned back, a partner facing left), as a GPU culls
 * by the winding it sees. Models made from Sticker Star's (ss_model_make_pc.c): its two-sided paper is a front sheet
 * and a back sheet a hair behind, each drawn only from its own side. */
#define PORT_ANIM_CULL_OWN 4

struct AnimationPoseData;
typedef struct PortAnimHeader {
    uint32_t magic;                 /* PORT_ANIM_MAGIC */
    uint32_t discSize;              /* the file's mSize */
    struct AnimationPoseData* root; /* native root (arena) */
} PortAnimHeader;

/* size: blob size in bytes, or PORT_DECODE_SIZE_UNKNOWN. name: for errors.
 * Returns the native root, or NULL on error (after the error hook). */
struct AnimationPoseData* portAnimDecode(void* blob, uint32_t size, const char* name);
/* Frees the decoded graph of a blob that is about to be freed. No-op if none. */
void portAnimRelease(void* blob);
/* Releases every decoded model whose blob starts in [lo, hi) (portMemForget). */
void portAnimForgetRange(const void* lo, const void* hi);
/* The big textures' objects animdrv.c keeps from one draw to the next: all dropped (a texture file loaded or freed),
 * or those whose texels are in [lo, hi) (memory freed or moved: the address may hold another picture now). */
void portAnimTexKeptDrop(void);
void portAnimTexKeptForget(const void* lo, const void* hi);
/* A pose the port draws as something else: its paper turn stepped as its own draw would (once a frame),
 * without drawing it; *flip -1 when it is drawn mirrored. The angle it faces (src/driver/animdrv.c). */
float portAnimPoseStepTurn(int poseId, float rotY, float* flip);
/* Pose poseId's paper overlay (a paper form: plane, boat, tube, spring...) stepped as animPoseDrawMtx steps it, for
 * a model drawn in its place (remake_3d_pc.c): the overlay's file, its animation and frame. 0: no overlay. */
int portAnimPaperState(int poseId, const char** file, const char** anim, float* frame);
/* The remake-only animation name pose poseId plays (one its GameCube model lacks, the GameCube's stand standing in:
 * animdrv.c animPoseSetAnim), for the remake's draw; NULL when it plays its own. */
const char* portAnimPoseRemakeClip(int poseId);
/* A remake-only name known at run time (a remake battle pose naming one of the remake's own clips): set to that very
 * pointer, a pose whose GameCube model lacks it plays gcName and the remake's draw plays the name. The name must live
 * on (it is kept, not copied). */
void portAnimRemakeOnlyAdd(const char* name, const char* gcName);
/* The pose pool current is the game's own, not the second screen's menu's (its own 64 poses, swapped in for its
 * frames: port/companion_menu.h). The port's stand-in tables hold the game's pose ids: none is looked up, made or
 * freed against the other pool (src/driver/animdrv.c). */
int portAnimGamePool(void);
/* poseId as a key for the port's tables kept per pose outside the save states' section (so kept across the second
 * screen's menu's frames): the game's pool's ids as they are, the menu's pool's apart from them */
#define PORT_ANIM_MENU_POOL_KEY 0x100000
static inline int portAnimPoseKey(int poseId) {
    return poseId < 0 || portAnimGamePool() ? poseId : poseId + PORT_ANIM_MENU_POOL_KEY;
}
/* Native root of a decoded blob (NULL for NULL). */
static inline struct AnimationPoseData* portAnimRoot(void* blob) {
    return blob ? ((PortAnimHeader*)blob)->root : (struct AnimationPoseData*)0;
}
/* Error handler for tests (NULL: OSPanic). */
struct PortDecodeCtx;
extern void (*portAnimErrorHook)(struct PortDecodeCtx* ctx, const char* msg);
/* Number of live decoded models (tests, diagnostics). */
uint32_t portAnimLiveCount(void);

#ifdef __cplusplus
}
#endif
#endif
