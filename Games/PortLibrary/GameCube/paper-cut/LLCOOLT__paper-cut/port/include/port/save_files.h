#ifndef PORT_SAVE_FILES_H
#define PORT_SAVE_FILES_H
/* Unlimited save files (port/settings/features/save_files.cpp): every save
 * the game writes is also kept in a library of named files, beside the
 * memory card's four, each with a thumbnail of where it was saved; any of
 * them goes back into one of the card's files to be played. The card stays
 * the GameCube's (Dolphin's) .gci. What a slot image says about its save
 * (port/src/common/save_info_pc.c), from the GameCube image itself: */
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct PortSaveInfo {
    int valid;          /* a save (not empty, not broken) */
    char name[64];      /* the file's player name, UTF-8 */
    char map[16];       /* the map it was saved on ("gor_01") */
    int story;          /* GSW 0 */
    int chapter;        /* 0 the prologue, 1-8, 9 after the end */
    int level;          /* Mario's level */
    int stars;          /* Crystal Stars (star powers) obtained */
    long long seconds;  /* play time */
    long long saveTime; /* OSTime of the save, in seconds since 2000-01-01 */
    int saveCount;
    unsigned partners;  /* bit n: partner n (PartyId) has joined */
    int luigiTalk;      /* Luigi's first talk at the inn done (his stories begun) */
} PortSaveInfo;

/* After each settings.txt write (settings_aurora.c): a setting kept per save file, changed while a loaded file is
 * played, is kept for that file until its next save (a load sets it over the file's own). */
void portSaveFilesSettingsWritten(void);

/* The settings kept with each save file, one by one (NULL past the last, or while Settings per save file is off):
 * their rows' notes say so (settings_ui.cpp). */
const char* portSaveFilesPerFileKeyAt(int i);

/* A save file's own run (port/settings/features/save_files.cpp): a file
 * keeps the built-in randomizer's game and the Archipelago seed file it was started with, and loading it in a start
 * that applied others starts the game again for it, through <library>/next_run.txt. At start, before either
 * applies (ttyd_ap.cpp's portApInit): that file read and dropped, this start's randomizer made the file's, and the
 * file asked to load at the title. */
void portSaveFilesRunBoot(void);
/* ...this start's Archipelago seed file for that file ("" none), or NULL: the settings' own */
const char* portSaveFilesRunApSeed(void);
/* The one question (decision 5): 1 while it waits (the randomizer was on at the first start after 0.6.0 and no file
 * from before has been named); answered with the card's file 0-3 (its id: that file keeps the randomizer the
 * switch has, the switch turns off for new files) or -1 (none of them). Answer: 0 when that file has no id. */
int portSaveFilesRandoAsking(void);
int portSaveFilesRandoAnswer(int file);

/* The furthest of the card's four files, from the card file itself (the title, before the game reads the card): the
 * highest GSW 0, the partners any file has had join (bit n: PartyId n) and whether any has begun Luigi's stories.
 * 0 when no file is saved (all set to 0). (save_files.cpp) */
int portSaveFilesFurthest(int* story, unsigned* partners, int* luigiTalk);
/* The card's file saved last (the newest save time), from the card file itself: its slot 0-3 and its info, or -1
 * (out zeroed) when no file is saved. (save_files.cpp; the title's cast, port/src/aurora/title_cast_aurora.c) */
int portSaveFilesLatest(PortSaveInfo* out);

/* Reads a slot's GameCube image (PORT_CARD_SLOT_SIZE bytes); returns info->valid. */
int portSaveImageInfo(const uint8_t* image, PortSaveInfo* info);

#ifdef __cplusplus
}
#endif
#endif
