#ifndef PORT_CHAR_PACK_H
#define PORT_CHAR_PACK_H

/* Character packs (port/src/common/char_pack_pc.c, docs/CHARACTER_PACKS.md): a folder (or, in the full
 * game, a .zip or .ttydmod) in the mods folder holding character.txt, a new Play as look made by the
 * player or the community. Paper Cut ships the format, the tools and an empty template, and no character
 * art. Each pack is checked whole when the game starts (every size, offset, count and index the game's
 * model code reads) and refused with a plain message when anything is off; one that loads is a pick of
 * its own in the table (port/include/port/play_as_picks.h), on top of the built-in it names as its base.
 * Look only: it never changes play, so online and replays see its base (docs/CHARACTER_PACKS.md, Online). */

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* the format this build reads (character.txt's format=) */
#define PORT_CHAR_PACK_FORMAT 1
#define PORT_CHAR_PACKS_MAX 16

/* At startup, after Play as's own models (portLuigiModelInit): the mods folder's packs read and checked,
 * the ones that pass added to Play as's picks. Once. */
void portCharPacksInit(void);

/* the packs found (refused ones too), in their folders' order */
int portCharPackCount(void);
const char* portCharPackId(int i);
const char* portCharPackFolder(int i);  /* its folder's or file's name in the mods folder */
const char* portCharPackAuthor(int i);
const char* portCharPackVersion(int i);
/* why it was refused (plain words, English), NULL when it loaded */
const char* portCharPackError(int i);
/* its pick in the table (play_as_picks.h), -1 when refused */
int portCharPackPick(int i);
/* its name in a language of tr.h's (0 English .. 5 Japanese), upper: in capitals, utf8: UTF-8 (else the
 * game's own: Latin-1, Shift-JIS in Japanese); NULL: none in that form */
const char* portCharPackName(int i, int lang, int upper, int utf8);
/* how many of Mario's animations (of PORT_CHAR_PACK_MARIO_ANIMS) it has its own of; the rest are its
 * base's (docs/CHARACTER_PACKS.md, Fallbacks) */
int portCharPackAnimCount(int i);
#define PORT_CHAR_PACK_MARIO_ANIMS 196
/* A partner's pack (character.txt's base a partner: goombella, koops, flurrie, yoshi, vivian, bobbery or mowz):
 * the partner it dresses (party.h's id, 1 Goombella .. 7 Ms. Mowz), 0 for a Play as pack (or a refused one). It is
 * a partner skin (port/include/port/costume.h, worn from the Wardrobe's Skin row of that partner), never a pick.
 * portCharPackAnimTotal: the animations it is counted against (Mario's 196, or its partner's own);
 * portCharPackStandIn: its own animation for the partner's want ("PKR_A_1"), NULL none; portCharPackScale: its size
 * on top of the partner's height (1 for a Play as pack: its pick has its own). */
int portCharPackPartner(int i);
int portCharPackAnimTotal(int i);
const char* portCharPackStandIn(int i, const char* want);
float portCharPackScale(int i);

/* the player's pick of pack (-1: none), kept in character_pack.txt in the user folder by its id */
int portCharPackChosen(void);
/* choose one (-1 none); choosing a pack also sets Play as to its base (the caller writes the setting) */
void portCharPackChoose(int i);

/* the pack's voice for one of Mario's voice clips (sound ids as searchPSSFXList gives them): 1 with *out
 * the clip to play instead (0: nothing), 0 when the pack doesn't say (its base's voice then); pitch and
 * volume of its own clips */
int portCharPackVoice(int i, int marioSid, int* out, int* pitch, int* volume);

/* a file of the pack (relative path, "faces/hud.png"), read whole: malloc'd, the caller frees; NULL if
 * it has none (or it's over max bytes) */
void* portCharPackRead(int i, const char* rel, size_t max, size_t* size);
/* its files under dir/ ("tabs/"): the i-th one's relative path, NULL past the end */
const char* portCharPackListed(int i, const char* dir, int k);

/* The full game's zip reader (mods.cpp): a member of a .zip/.ttydmod, malloc'd (NULL: none or damaged),
 * and its member names (k-th, NULL past the end; the string stays until the next call). Without it (the
 * headless test build) a zipped pack is refused with a note to unzip it. */
typedef void* (*PortCharPackZipRead)(const char* zip, const char* member, size_t max, size_t* size);
typedef const char* (*PortCharPackZipList)(const char* zip, int k);
void portCharPackSetZip(PortCharPackZipRead read, PortCharPackZipList list);

/* the checks themselves, for the fuzz test and tools: a model file (the game's AnimationPoseData, big-
 * endian as on the disc) and its texture file (TPL); 1 if the game can load and play it safely, else 0
 * with why (plain words) */
int portCharPackCheckModel(const uint8_t* data, size_t size, uint32_t tplImages, char* why, size_t whySize);
int portCharPackCheckTpl(const uint8_t* data, size_t size, uint32_t* images, char* why, size_t whySize);
/* a manifest (character.txt): 1 if it reads, else 0 with why */
int portCharPackCheckManifest(const char* text, size_t size, char* why, size_t whySize);

/* $TTYD_CHAR_PACK_FUZZ=<n> (portCharPacksInit): each loaded pack's manifest, model and texture file
 * mutated n times and checked; "[charpack] fuzz: ..." logged, the counts and that nothing crashed */
void portCharPackFuzz(int n);

#ifdef __cplusplus
}
#endif

#endif
