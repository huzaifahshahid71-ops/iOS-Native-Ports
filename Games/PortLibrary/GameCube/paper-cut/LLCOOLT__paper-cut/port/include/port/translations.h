#ifndef PORT_TRANSLATIONS_H
#define PORT_TRANSLATIONS_H

/* Bring your own translation (docs/TRANSLATIONS.md; GitHub #69): a fan translation's patch the player
 * supplies, applied on their device to their own disc image (port/include/port/patch_apply.h). Paper Cut
 * never ships, bundles, mirrors or downloads a translation, a patch or game data, and never writes the
 * player's disc file.
 *
 * How it's kept: Paper Cut runs the game's code itself and reads the disc only for its files, so a
 * translation is kept as the files it changes (an overlay), not a second disc image. Adding one writes the
 * patched image to a temporary file in the user folder, keeps the files that differ from the player's disc
 * in <user>/translations/<id>/files/, writes <user>/translations/<id>/translation.txt (what it is, which
 * disc it's for, the language slot it takes), and deletes the temporary image. At the game's start the
 * chosen translation's files are laid over the player's own disc (port/mods/mods.cpp, below every mod).
 *
 * The core (the known translations, the description file, what a set of changed files means) is plain C
 * here (port/src/common/translation_pc.c); the adding, the launcher's entry and the settings row are in
 * port/settings/features/translations.cpp. */

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A translation Paper Cut knows by name (names and checksums only: no data). */
typedef struct PortKnownTranslation {
    const char* id;        /* its folder's name ("ptbr-sbraz-eu") */
    const char* name;      /* in its own language ("Português (BR)") */
    const char* lang;      /* Paper Cut's menus' language code for it ("pt-br") */
    const char* gameId;    /* the disc it's for ("G8MP01") */
    const char* slot;      /* the game's language it takes the place of ("es"), or NULL (the disc's own) */
    uint32_t sourceCrc;    /* the CRC-32 of the unmodified disc image it applies to */
    uint32_t targetCrc;    /* the CRC-32 of the patched image, 0 where it isn't published */
    const char* credits;   /* as its authors ask it to be shown */
    const char* textDir;   /* the message folder it translates ("/msg/SP/"): how its patch is told apart */
    const char* textMark;  /* a letter its language's text has and the disc's hasn't (pt-BR: "ã", as the game's
                              Latin-1 byte), looked for in the message files it changed */
} PortKnownTranslation;

/* The known translation a patch applied to a disc of crc sourceCrc made, by the patched image's CRC
 * (targetCrc), or where that isn't published, by what it changed (changedText: a message file under the
 * known one's textDir with its textMark in it: portTranslationTextMarked), or NULL. */
const PortKnownTranslation* portTranslationKnown(uint32_t sourceCrc, uint32_t targetCrc, int changedText);
/* 1 if a message file's bytes have k's textMark (in the game's Latin-1, or as UTF-8). */
int portTranslationTextMarked(const PortKnownTranslation* k, const uint8_t* text, size_t len);
/* The known translations whose source is the disc with this CRC (i-th of them), or NULL. */
const PortKnownTranslation* portTranslationKnownForDisc(uint32_t sourceCrc, int i);

/* A language slot's code ("en" "de" "fr" "es" "it") and back: the European release's language
 * (OSGetLanguage's OS_LANG_*: 0 English .. 4 Italian), -1 if none. */
int portTranslationSlotIndex(const char* code);
const char* portTranslationSlotCode(int slot);

/* What a translation's changed files mean for online play and replays. */
enum {
    PORT_TRANSLATION_COSMETIC = 0, /* text, fonts, textures only: each player's own */
    PORT_TRANSLATION_DATA = 1,     /* other game data too: everyone online needs the same translation */
};
/* A changed file's kind by its path: text (/msg/), a font (.bfn) or a texture (.tpl) is cosmetic. */
int portTranslationFileKind(const char* path);
/* A changed file that is a message file of the disc (under /msg/). */
int portTranslationIsText(const char* path);

/* The description file (translation.txt): key=value lines. */
typedef struct PortTranslationInfo {
    char id[64];          /* its folder's name */
    char name[96];        /* shown in menus */
    char lang[16];        /* Paper Cut's menus' language for it ("pt-br"), "" for none */
    char gameId[8];       /* the disc it's for */
    char slot[4];         /* the game's language it takes the place of, "" for the disc's own */
    uint32_t sourceCrc;
    uint32_t targetCrc;
    char credits[256];
    char known[64];       /* the known translation's id, "" for one the player named */
    int files;            /* files in its overlay */
    uint64_t bytes;       /* their size */
    unsigned system;      /* PORT_DISC_*: what it changed outside the file system (not used: no code runs) */
    int kind;             /* PORT_TRANSLATION_COSMETIC or _DATA */
    int removed;          /* files the patched image doesn't have (kept as the disc has them) */
} PortTranslationInfo;

/* Writes info as the description file's text into out; returns its length (0 if it didn't fit). */
size_t portTranslationFormat(const PortTranslationInfo* info, char* out, size_t size);
/* Reads the description file's text; 0 if a required key (name, game, source_crc) is missing. */
int portTranslationParse(const char* text, size_t len, PortTranslationInfo* info);
/* A folder name for a translation's name ("Português (BR)" -> "portugues-br"), into out. */
void portTranslationMakeId(const char* name, char* out, size_t size);

/* --- the chosen translation (port/settings/features/translations.cpp) --- */

/* The translation in use this run, or NULL (none, or the disc open isn't the one it's for). Set by
 * portTranslationsDiscOpened (translations.cpp; port/src/common/translation_pc.c keeps it, so the headless
 * build, which has no translations, links the same code). */
const PortTranslationInfo* portTranslationActive(void);
void portTranslationSetActive(const PortTranslationInfo* info); /* NULL: none */
/* Called once this build's disc is open (disc_aurora.c), before the mods: the choice checked against the
 * disc (its ID); a translation for another disc is left off, said once over the game. */
void portTranslationsDiscOpened(const char* discId);
/* The active translation's overlay: count, and each file's disc path, size and file on this device. */
int portTranslationOverlayCount(void);
int portTranslationOverlayFile(int i, const char** discPath, uint64_t* size, const char** hostPath);
/* The game's language the active translation takes (OS_LANG_*), -1 for none. */
int portTranslationSlot(void);
/* Paper Cut's menus' language code for the active translation ("pt-br"), or NULL. */
const char* portTranslationMenuLanguage(void);
/* For online play (the mods list): "tr-<crc>" if the active translation changes game data, else "". */
const char* portTranslationOnlineToken(void);
/* For replays: "tr-<crc>" for any active translation (text decides when a window closes), else "". */
const char* portTranslationReplayToken(void);

/* Tests (offscreen): $TTYD_TRANSLATION_ADD=<patch> (with $TTYD_TRANSLATION_DISC=<the disc image> and
 * $TTYD_TRANSLATION_NAME) adds one from the launcher without the file picker. */

#ifdef __cplusplus
}
#endif

#endif
