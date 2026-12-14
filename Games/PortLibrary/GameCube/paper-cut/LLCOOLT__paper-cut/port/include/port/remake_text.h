#ifndef PORT_REMAKE_TEXT_H
#define PORT_REMAKE_TEXT_H

/* The Switch remake's text: msg/<language>/<file>.msbt in the player's own extracted remake folder (found and
 * opened through port/include/port/remake_music.h's portRemakeFolderFile / portRemakeOpenRead). Written from the
 * public format notes only; nothing is copied or written anywhere: a file is read when asked, into memory.
 *
 * MSBT ("MsgStdBn", little-endian, UTF-16 in every remake file): LBL1 (labels in a hash table: a label's slot is
 * its bytes hashed h = h * 0x492 + c, modulo the slot count; each slot a run of length-prefixed labels with their
 * text index), ATR1 (one fixed-size attribute record per text), TXT2 (the texts, UTF-16 with control tags: 0x0E,
 * group, type, parameter size, parameters; 0x0F, group, type closes a span), plus ATO1 and TSY1 (not read).
 * Most labels are the GameCube game's own message keys ("btl_hlp_kuriboo", "menu_enemy_001", "msg_*", "mac_*"),
 * gathered into fewer files than the GameCube's per-room ones.
 *
 * Languages are the game's numbers (msgdrv.c's language_dir), then the remake's others. English is the US
 * folder when the folder has it, else the European one; French and Spanish prefer the US folders on the US
 * release and the European ones elsewhere, each falling back to the other.
 *
 * Pure C, no game state (tests can parse an in-memory file with portRemakeMsbtParse). */

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

enum {
    PORT_REMAKE_LANG_JA = 0,
    PORT_REMAKE_LANG_EN = 1,
    PORT_REMAKE_LANG_DE = 2,
    PORT_REMAKE_LANG_FR = 3,
    PORT_REMAKE_LANG_ES = 4,
    PORT_REMAKE_LANG_IT = 5,
    PORT_REMAKE_LANG_EN_US = 6, /* the game's 6th entry (msg/US): English */
    PORT_REMAKE_LANG_NL = 7,
    PORT_REMAKE_LANG_KO = 8,
    PORT_REMAKE_LANG_ZH_CN = 9,
    PORT_REMAKE_LANG_ZH_TW = 10,
    PORT_REMAKE_LANG_COUNT
};

/* What a text's control tags become */
enum {
    PORT_REMAKE_TAGS_DROP = 0, /* left out; a page break (System 4) becomes "\n" */
    PORT_REMAKE_TAGS_RAW = 1   /* written as "<group.type:hex parameters>" and "</group.type>" */
};

/* A tag's own conversion: write what the tag becomes into out (at most outSize bytes, no terminator needed) and
 * return the bytes written; close is 1 for a 0x0F closing tag (params NULL). Return -1 for the default (mode). */
typedef int (*PortRemakeTagFn)(void* user, int close, int group, int type, const unsigned char* params, int size,
                               char* out, size_t outSize);

typedef struct PortRemakeMsbt PortRemakeMsbt;

/* One file from memory (copied): NULL if it isn't an MSBT this reads */
PortRemakeMsbt* portRemakeMsbtParse(const void* data, size_t size);
/* One file of the folder: lang as above, file without its extension ("hint"); NULL if not there */
PortRemakeMsbt* portRemakeMsbtLoad(int lang, const char* file);
void portRemakeMsbtFree(PortRemakeMsbt* m);

/* Texts in the file; the text index of label (-1 none); label of text index i into out (0 none) */
int portRemakeMsbtCount(const PortRemakeMsbt* m);
int portRemakeMsbtFind(const PortRemakeMsbt* m, const char* label);
int portRemakeMsbtLabelOf(const PortRemakeMsbt* m, int index, char* out, size_t outSize);
/* Text index i as UTF-8 into out (always terminated when outSize > 0): its full length in bytes (as snprintf:
 * more than outSize - 1 means cut), -1 if there is no such text. fn may be NULL. */
int portRemakeMsbtText(const PortRemakeMsbt* m, int index, int mode, char* out, size_t outSize);
int portRemakeMsbtTextEx(const PortRemakeMsbt* m, int index, int mode, PortRemakeTagFn fn, void* user, char* out,
                         size_t outSize);
/* Text index i's ATR1 record (its size into *size); NULL if the file has none */
const unsigned char* portRemakeMsbtAttr(const PortRemakeMsbt* m, int index, size_t* size);

/* The folder name lang reads ("EU_German"; the player's name): NULL when the folder has none of its folders */
const char* portRemakeTextLangFolder(int lang);
/* The remake's files, by name without extension (46): the list this searches; count into *count. Some are keys:
 * rtNameOf each (port/remake_names.h) */
const char* const* portRemakeTextFiles(int* count);
/* A label's text in lang as UTF-8 (tags as mode): its length as portRemakeMsbtText, -1 if not found. file NULL
 * looks in every file (the label's file kept for the next look); loaded files stay cached until
 * portRemakeTextReset. */
int portRemakeTextGet(int lang, const char* file, const char* label, int mode, char* out, size_t outSize);
int portRemakeTextGetEx(int lang, const char* file, const char* label, int mode, PortRemakeTagFn fn, void* user,
                        char* out, size_t outSize);
/* Forgets the cached files and folders (a new folder picked) */
void portRemakeTextReset(void);

#ifdef __cplusplus
}
#endif

#endif
