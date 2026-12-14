#ifndef PORT_STICKER_STAR_H
#define PORT_STICKER_STAR_H

/* Link your Paper Mario: Sticker Star (Games and mods > Sticker Star; port/src/common/sticker_star_pc.c,
 * port/settings/features/ss_link.cpp; Experimental, "ss_link"). The player picks what their own tools made of their
 * own 3DS game: a decrypted .3ds/.cci (NCSD), a decrypted .cia, or a RomFS folder they extracted. An encrypted file
 * is refused with a message saying so: Paper Cut never decrypts anything, never holds or asks for a key.
 *
 * Identified by the game's title ID and product code (CTR-P-AG5E US, AG5P Europe, AG5J Japan, AG5K Korea) or, for a
 * RomFS folder, by files every release has (sound/554G_sound.bcsar beside Graphics/ and messages/). Read where it
 * is, on this device only: what Paper Cut keeps is under <user>/sticker_star/: source.txt (where it is) and
 * tracks.txt (which of its tracks plays for which of the game's, the player's to change). Nothing from the game is
 * copied there, uploaded or shipped; unlinking deletes source.txt. Every feature reads through here, and everything
 * it adds appears only while a game is linked (portSsOn): without one nothing changes.
 *
 * This is the API the Sticker Star features are written against: the files (paths as the game names them inside its
 * RomFS, "/Graphics/enemy/e_kuribo.bcrez"), its models and their animations made into the game's own model files
 * (what spm_models_pc.c does for Super Paper Mario's), its textures, its music streams (with their loop points) and
 * its text. Lower down: port/include/port/ctr_rom.h (the containers, the compression, MSBT text) and
 * port/include/port/ctr_cgfx.h (CGFX models, textures and animations, decoded), both plain C with no game state.
 *
 * What the game's files are (a US release, 3785 files):
 *   Graphics/<kind>/<name>.bcrez   CGFX (BCRES), BLZ-compressed (the 3DS's backward LZ; portSsLoad undoes it): one
 *                                  model ("base_model"), its textures, and its animations by name: skeletal
 *                                  (bones' scale / rotation / translation curves), material (texture coordinate
 *                                  translate and rotate, colours) and visibility (meshes shown and hidden). Kinds:
 *                                  enemy, npc, party (Kersti: p_lucie02), player, item, mobj, robj (the Things'
 *                                  real-world objects), pera (paper), effect, map, battlemap, ui, world, bg...
 *                                  Animation names follow the Paper Mario convention: S_1 stand, W_1 walk, R_1 run,
 *                                  D_1 hurt, K_1 knocked out, N_1 talk, A_* attacks, Z_1 idle (a model's own prefix
 *                                  in front: "M_W_1", "BPK_A_1a", "p_lucie02_t").
 *   sound/stream/<x>.bcstm         the music (and a few long sound effects): BCSTM, DSP-ADPCM or PCM16, 32-44.1 kHz,
 *                                  loop points in the file. Names: STRM_BGM_* / SEQ_BGM_* music, *_PINCH a fight's
 *                                  low-HP version, STRM_BGM_M_ART_* / STRM_BTL_M_ART_* the Things' cues.
 *   sound/554G_sound.bcsar         the sound effects (not read yet).
 *   messages/<lang>/<x>.msbt       the text (MSBT): US_English, US_French, US_Spanish on a US release.
 *   Data/kdm_<x>.bin, Script/..    the game's own data tables and scripts (KSMR / KDMR; not read).
 *
 * Threads: everything here may be called from any thread unless it says "main thread" (the reads are locked). */

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- The link ---- */

/* portSsLinkPath's outcome */
enum {
    PORT_SS_LINKED,
    PORT_SS_UNREADABLE,  /* not there, or can't be read */
    PORT_SS_ENCRYPTED,   /* a 3DS file whose game data is still encrypted: never read */
    PORT_SS_NOT_3DS,     /* not a 3DS game's file or RomFS folder */
    PORT_SS_NOT_SS,      /* a 3DS game's, but not Sticker Star */
    PORT_SS_DAMAGED,     /* a 3DS file whose tables don't hold together (cut short, a bad dump) */
    PORT_SS_ONLINE,      /* not while playing online */
};

/* Linked now: 1 */
int portSsLinked(void);
/* Linked and the feature on (Experimental "ss_link"): what every feature checks before it shows anything */
int portSsOn(void);
/* Its release: "US", "Europe", "Japan", "Korea", "" unknown (a folder with no header) */
const char* portSsRegion(void);
/* Its product code ("CTR-P-AG5E"; "" unknown) and title ID (0x00040000000A5E00 US; 0 unknown) */
const char* portSsProductCode(void);
uint64_t portSsTitleId(void);
/* "3DS file", "CIA", "RomFS folder" (English, for portTr) */
const char* portSsKindName(void);
/* What the player picked ("" none) */
const char* portSsSource(void);
/* Link path (a .3ds/.cci/.cia file, a RomFS folder, a content:// URI): an outcome above; why gets the English
 * words for it (portTr them). Linking again replaces the link. */
int portSsLinkPath(const char* path, char* why, size_t whySize);
/* 1 if path would link as Sticker Star: what Your games lists as found. Opens it, so not every frame. */
int portSsIsCandidate(const char* path);
/* Unlinked: source.txt deleted (tracks.txt stays: the player's own choices). Everything below answers "none". */
void portSsUnlink(void);
/* Linked at start from $TTYD_SS_SOURCE (tests: a path, or "unlink"), else from source.txt */
void portSsInit(void);
/* The English words for an outcome (for portTr) */
const char* portSsError(int outcome);

/* ---- Its files ---- */

int portSsFileCount(void);
/* File i's path ("/sound/stream/STRM_BGM_TITLE.bcstm"), i < portSsFileCount(); "" past the end. The pointer is the
   link's own: an unlink frees it, so another thread (or code that can run across an unlink) copies it instead */
const char* portSsFilePath(int i);
/* File i's path copied into buf under the link's lock; 1 when there is one ("" and 0 past the end or unlinked) */
int portSsFilePathCopy(int i, char* buf, size_t size);
/* Its size as stored (before decompression) */
uint64_t portSsFileSize(int i);
/* A path's index (case-insensitive; "/" in front or not), -1 none. A bare name with no '/' ("e_kuribo" or
 * "e_kuribo.bcrez") finds the first file of that name under /Graphics/ (with or without its extension). */
int portSsFind(const char* path);
/* A file read whole, malloc'd (free it), decompressed when it is BLZ, LZ11 or LZ13-packed; NULL if it isn't there,
 * can't be read or is past max bytes (after decompression). path as portSsFind takes it. */
void* portSsLoad(const char* path, size_t max, size_t* size);
/* n bytes of path at off, as stored (never decompressed): the bytes read */
size_t portSsReadAt(const char* path, uint64_t off, void* buf, size_t n);

/* ---- Its models (port/src/common/ss_models_pc.c) ----
 *
 * A CGFX model made into the game's own model file (an AnimPose file, include/driver/animdrv.h) and its texture file
 * (a TPL), handed to the game as disc files of their own: a/ss_<name> and a/ss_<name>- (portModsSetHostFile, as
 * spm_models_pc.c's), which animPoseEntry("ss_<name>", ...) then loads like any of the disc's and every animation
 * plays through the game's own animation driver (animPoseSetAnim by the Sticker Star name, "BPK_W_1"). How:
 *  - each bone is a group (its rest scale, rotation and translation the group's node), each mesh drawn on a bone a
 *    group under it with its own visibility; a smooth-skinned vertex goes with the bone that weighs most on it
 *    (the game's models have no skinning; nearly all of Sticker Star's characters are rigid);
 *  - each texture is decoded (every PICA format: ETC1, ETC1A4, RGBA8, RGB8, RGBA5551, RGB565, RGBA4, LA8, HILO8,
 *    L8, A8, LA4, L4, A4) to RGBA8 in the TPL; a material's first texture and its texture coordinator's transform
 *    (scale, rotate, translate) are its draw's;
 *  - each skeletal animation is sampled every frame (PORT_SS_KEY_STEP of its frames) into the game's keyframes
 *    (cubic Hermite through them, slopes from the curve), its texture-coordinate translations into the texture
 *    slots' offsets and its mesh visibility into the groups' visibility; looping ones loop.
 * Units: PORT_SS_MODEL_SCALE takes Sticker Star's units to the game's (Mario's height in one against the other);
 * PORT_SS_FRAME_RATE its animation frames to the game's 60 a second. */
#define PORT_SS_MODEL_SCALE 0.55f /* (Mario: 43 units tall standing in Sticker Star, 23.5 in the game) */
#define PORT_SS_FRAME_RATE 1.0f /* the game's frames per Sticker Star frame: both 60 a second (a run cycle 20 in each) */
#define PORT_SS_KEY_STEP 2      /* Sticker Star frames between keys (Hermite between, with the curve's slopes) */

typedef struct PortSsModelOptions {
    float scale;       /* 0: PORT_SS_MODEL_SCALE. Applied to vertices and translations alike */
    float frameRate;   /* 0: PORT_SS_FRAME_RATE */
    const char* anims; /* the animations to include, comma-separated names; NULL or "": all */
    const char* as;    /* the name it is given ("ss_<name>" when NULL); at most 50 characters */
    int noAnimTex;     /* 1: texture-coordinate animations left out */
    const char* hide;  /* comma-separated material names whose meshes are left out (a layer the linked game blends
                          by a shader of its own); NULL or "": none */
} PortSsModelOptions;

/* The model at path (a .bcrez path, or its bare name: portSsFind) made and handed to the game, once a run for each
 * name: 1 done (or done already), with the name to give animPoseEntry in as; else 0 and why (English). Main thread
 * (it hands files to the game). opt NULL: the defaults. */
int portSsModelInstall(const char* path, const PortSsModelOptions* opt, char* as, size_t asSize, char* why,
                       size_t whySize);
/* The same made into memory, not handed over (tests, tools): the model file and its texture file, malloc'd (free
 * them), big-endian as the disc's. 1 done, else 0 and why. Any thread. */
int portSsModelMake(const char* path, const PortSsModelOptions* opt, const char* name, uint8_t** model,
                    uint32_t* modelSize, uint8_t** texture, uint32_t* textureSize, char* why, size_t whySize);

/* A model's animations: name, length in Sticker Star frames, whether it loops; their count (more than max: only max
 * filled), -1 if path isn't a model. Reads and decompresses the file each call: once, not every frame. */
typedef struct PortSsAnimInfo {
    char name[60];
    float frames;
    int loops;
    int kinds; /* PORT_SS_ANIM_*: which of the three kinds has an animation of this name */
} PortSsAnimInfo;
enum { PORT_SS_ANIM_SKELETAL = 1, PORT_SS_ANIM_MATERIAL = 2, PORT_SS_ANIM_VISIBILITY = 4 };
int portSsModelAnims(const char* path, PortSsAnimInfo* out, int max);
/* A model's bounds at rest over its meshes shown at rest (Sticker Star units, Y up: bbox min x y z, max x y z, so
 * bbox[1] its feet and bbox[4] its top): 1, or -1 not a model (bbox left alone). Its bones' names (into names, max
 * of nameSize bytes each): their count, -1 not a model. */
int portSsModelBounds(const char* path, float bbox[6]);
/* The same posed: in animation anim's first frame, over the meshes it shows (anim NULL or not the model's: at rest).
 * A model whose rest pose isn't how it stands (Gooper Blooper's tentacles stretched out at rest) gets its size here. */
int portSsModelPoseBounds(const char* path, const char* anim, float bbox[6]);
/* The same at a frame of the animation (Sticker Star frames from its start) */
int portSsModelPoseBoundsAt(const char* path, const char* anim, float frame, float bbox[6]);
int portSsModelBones(const char* path, char* names, int max, int nameSize);

/* ---- Its textures ---- */

/* A CGFX file's textures by name (into names, max of nameSize bytes each): their count, -1 none */
int portSsTextureNames(const char* path, char* names, int max, int nameSize);
/* One decoded: straight RGBA8, its top row first, *w x *h, malloc'd (free it); NULL none. name NULL: the first. */
unsigned char* portSsTextureDecode(const char* path, const char* name, int* w, int* h);
/* One of the game's named textures (/NWTexture/<region>_<lang>.bin, listed by its _info.bin: each a BLZ-packed CGFX
 * of one texture), decoded as above: "slr_fan" a Thing's own sticker. English's file, else the first. NULL none. */
unsigned char* portSsNamedTextureDecode(const char* name, int* w, int* h);

/* ---- Its music ---- */

/* The streams of sound/stream/ that are music (the soundtrack: STRM_BGM_* and SEQ_BGM_*, the Things' cues among them),
 * by name (the file's, without .bcstm), each with Paper Cut's own English title for it ("Decalburg"), its kind and
 * the game's track it plays for (a BGM id, 0 none; tracks.txt) */
enum {
    PORT_SS_TRACK_FIELD = 1, /* a place's theme */
    PORT_SS_TRACK_BATTLE,    /* a fight's (its _PINCH twin too) */
    PORT_SS_TRACK_BOSS,
    PORT_SS_TRACK_SCENE,     /* a scene's, the title's, the credits' */
    PORT_SS_TRACK_JINGLE,    /* a fanfare, a short cue */
    PORT_SS_TRACK_THING,     /* a Thing sticker's cue (M_ART) */
};
int portSsTrackCount(void);
const char* portSsTrackName(int i);  /* "STRM_BGM_MAP_TOWN1" */
const char* portSsTrackTitle(int i); /* "Decalburg" (English, for portTr; the name itself when it has none) */
const char* portSsTrackPath(int i);  /* "/sound/stream/STRM_BGM_MAP_TOWN1.bcstm" */
int portSsTrackKind(int i);
int portSsTrackBgm(int i);
int portSsTrackFind(const char* name); /* by name, -1 none */

/* A stream (any .bcstm of it, music or not): stereo s16 at its own rate (the first two channels; mono doubled), read
 * from the linked file in place. NULL with why (English) if it can't be played. Any thread, one stream per thread. */
typedef struct PortSsStreamInfo {
    int rate;
    int channels;       /* the file's */
    unsigned length;    /* frames */
    int loops;
    unsigned loopStart; /* frames */
    unsigned loopEnd;   /* frames, exclusive (length when it loops to the end) */
} PortSsStreamInfo;
typedef struct PortSsStream PortSsStream;
PortSsStream* portSsStreamOpen(const char* path, PortSsStreamInfo* info, char* why, size_t whySize);
/* frames into out (2 shorts a frame): the frames given; a looping stream goes on from its loop start at its loop
 * end by itself (never 0), one that doesn't loop gives 0 at its end */
int portSsStreamRead(PortSsStream* s, short* out, int frames);
int portSsStreamSeek(PortSsStream* s, unsigned frame);
/* loop 0: it plays through once and gives 0 at its end even when it has a loop (a caller that loops it itself:
 * music_pc.c); 1 again: its own loop */
void portSsStreamLoop(PortSsStream* s, int loop);
void portSsStreamClose(PortSsStream* s);

/* "ss_music" on (Audio > Soundtrack "Sticker Star's") and linked */
int portSsMusicOn(void);
/* music_pc.c: the stream for BGM id in room map when Sticker Star's soundtrack is on (or an override is set,
 * below), else 0: its path ("ss:<path>", what portSsStreamOpen takes and a save state keeps) and its name */
int portSsMusicFor(int id, const char* map, char* path, size_t pathSize, char* name, size_t nameSize);
/* 1 if path is one of these ("ss:...") */
int portSsIsMusicPath(const char* path);
/* A feature's own music (a Sticker Star boss's fight, Kersti's scene): track (a name portSsTrackFind knows) plays in
 * place of the game's battle music (battleOnly 1) or of every track (0) until cleared with NULL, whatever the
 * Soundtrack setting; with no game linked it does nothing. Main thread. */
void portSsMusicOverride(const char* track, int battleOnly);
/* The override set now: its track's name (NULL none) and whether it's for battles only */
const char* portSsMusicOverrideTrack(int* battleOnly);
/* The jukebox: track i plays now on the field channel, until the next room's music (gameplus2.cpp's rows) */
void portSsMusicJukeboxPlay(int i);
/* The track the jukebox plays now, -1 none */
int portSsMusicJukeboxPlaying(void);

/* ---- Its text ---- */

/* Label's text in messages/<language>/<file>.msbt ("Enemy", "global"; with or without .msbt), as UTF-8 with the
 * game's control codes left out (a line break stays '\n'); NULL none. language as gp->language (0 Japanese,
 * 1 English, 2 German, 3 French, 4 Spanish, 5 Italian): that language's folder when the release has it, else
 * English, else the first it has. Kept until the link changes. */
const char* portSsText(const char* file, const char* label, int language);
/* The labels of a text file, in the file's order: label i ("" past the end), and their count (-1 no such file) */
int portSsTextCount(const char* file, int language);
const char* portSsTextLabel(const char* file, int language, int i);

#ifdef __cplusplus
}
#endif

#endif
