#ifndef PORT_REMAKE_MUSIC_H
#define PORT_REMAKE_MUSIC_H

/* The remake's soundtrack (docs/REMAKE_MUSIC.md): Settings > Audio > Soundtrack "The remake's"
 * ("remake_music" 1; 2: the remake's in about half the areas, the game's in the rest) plays music the player
 * already extracted from their own copy of the remake, read from the folder they picked (Link the Switch remake;
 * port/src/common/remake_music_pc.c). Nothing is decrypted, downloaded or shipped: the files are only read where
 * they are, and only Switch Opus (port/include/port/nx_opus.h), BFSTM, BWAV and BARS (port/include/port/nx_audio.h)
 * files are, and rips of them converted to WAV, OGG, FLAC or MP3 (music_pc.c's readers). Packed game files (NSP, XCI, NCA) are never opened: the check only says they aren't what it reads.
 *
 * Each file is matched to the game's tracks (BGM_STG1_NOK1, ...): by remake_tracks.txt in the user folder (a line
 * "BGM_STG1_NOK1 = <file name> [loop start] [loop end]", in samples at 48 kHz; "BGM_X@hei,tik = ..." for some
 * areas only; written there the first time with every track's name and what was found), else by the remake's
 * track titles (port/include/port/remake_tracks.h: the chapter battle themes by area), else by its name. A track
 * loops at the file's own loop, else remake_tracks.txt's, else a .txtp file of the same name beside it
 * ("#I start end"), else whole. Your music (the music folder) still wins over it, as with Paper Mario 64's. Only
 * the player hears it. */

#include <stddef.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

/* What the folder check found (portRemakeMusicCheck) */
enum {
    PORT_REMAKE_NO_FOLDER,  /* none picked */
    PORT_REMAKE_UNREADABLE, /* the folder isn't there, or can't be read (its access lost) */
    PORT_REMAKE_NO_MUSIC,   /* no music files in it (.lopus, .opus, .bfstm, .bwav, .bars; .wav, .ogg, .flac, .mp3) */
    PORT_REMAKE_NOT_MUSIC,  /* files with those names, none of them music this reads */
    PORT_REMAKE_NO_MATCH,   /* music, but none matched to one of the game's tracks */
    PORT_REMAKE_OK,
    PORT_REMAKE_PACKED,     /* no music, only packed game files (NSP, XCI, NCA: never opened) */
    PORT_REMAKE_UNSUPPORTED /* the remake's game files of a release this doesn't read yet (port/remake_elf.h's
                               rtRemakeVersion): none of the folder is read */
};
typedef struct PortRemakeCheck {
    int state;
    int files;    /* music files found (each sound of a BARS archive one) */
    int playable; /* of them, ones this plays */
    int matched;  /* the game's tracks that have one (somewhere) */
    int tracks;   /* the game's tracks, all told (matched is out of these, not out of the files) */
    int packed;   /* packed game files seen and left unopened */
} PortRemakeCheck;

/* The folder picked ("" none): its path (a content:// tree on Android), as it is shown */
const char* portRemakeMusicFolder(void);
/* A folder kept from before that can't be used now ("" none): not there, a file, can't be listed (a phone's
 * tree whose access is lost or which was moved). It is left out:
 * portRemakeMusicFolder is "" and nothing of it is read; the check says PORT_REMAKE_UNREADABLE. The link shows it
 * as not found, with Pick again and Unlink (portRemakeMusicSetFolder(NULL)). */
const char* portRemakeFolderNotFound(void);
/* 1: a path kept from before (a 2D set's ready.txt: the folder it was made from) is the folder picked now, `now`:
 * the same, or the same place under this launch's app container (iOS moves /var/mobile/Containers/Data/
 * Application/<id>/ on each app update, /private/var/... and /var/... alike), so an update doesn't make the sets
 * again */
int portRemakeSameFolder(const char* before, const char* now);
/* A folder picked (the settings page's picker; NULL or "" forgets it): kept in remake_music_folder.txt in the
 * user folder, then looked at again. */
void portRemakeMusicSetFolder(const char* path);
/* The link made now, as a pick in Games and mods makes it (main_aurora.c: RecompLauncher's setup step, --link-remake=):
 * path picked and looked at; a folder with none of the remake's files that play (can't be read, no music, packed
 * files only, a release not read yet) is refused, the folder before kept, and why gets the check's English words.
 * 1 linked (music found, matched or not). */
int portRemakeLinkFolderNow(const char* path, char* why, size_t whySize);
/* The folder looked at again (files added since); the check's state */
int portRemakeMusicRescan(void);
/* The same behind the link's stage at the next frame, the window drawing while a large folder is read
 * (port/include/port/link_wait.h; a page's buttons, a menu's rows): a folder picked (NULL or "" forgets it), and
 * the folder looked at again (an Android tree listed anew). done(NULL, ok) after, on the frame's thread (or NULL). */
void portRemakeMusicSetFolderLater(const char* path, void (*done)(void* user, int ok));
void portRemakeMusicLookAgainLater(void (*done)(void* user, int ok));
/* The folder kept from before read (an Android tree: listed whole, the listing kept for every reader after: the
 * slow part of a first look, done behind the link's stage at start; with the remake's music on, its files looked at
 * too); 1 when it is such a tree. Any thread. */
int portRemakeFolderPrime(void);
/* A tree's listing made already (portAndroidListTree's, malloc'd: taken), kept for the next look at that tree, so a
 * folder Add a game just listed isn't listed twice. Elsewhere than Android: freed. */
void portRemakeTreeAdopt(const char* tree, char* list);
void portRemakeMusicCheck(PortRemakeCheck* out);
/* The same folder for the remake's other files (remake icons, port/settings/features/remake_icons.cpp): rel, a
 * path inside the remake's RomFS ("ui/icon/icon.bntx.zst"), found in the folder, its romfs folder, or a folder up
 * to three above the one picked (on Android: by its name in the picked tree); 1 with its path (or document URI) in
 * out. portRemakeOpenRead opens such a path for reading (a content:// URI too); NULL if it can't. */
int portRemakeFolderFile(const char* rel, char* out, size_t size);
FILE* portRemakeOpenRead(const char* path);
/* Every file of the remake's RomFS, by its path inside it ("data/<file>.elf.zst"): under root when given (a plain
 * folder, the RomFS root), else in the linked folder (found as portRemakeFolderFile finds a file; a picked tree on
 * Android through its listing). fn is called once a file; returns how many, 0 when it can't be listed. */
int portRemakeFolderEach(const char* root, void (*fn)(const char* rel, void* user), void* user);
/* A folder picked with Android's own picker is a content:// tree with no path. The remake's 3D readers
 * (port/settings/hd, remake_elf_pc.c) find their folder as PORT_REMAKE_TREE_ROOT instead (the folder picked, its
 * romfs folder under it): paths under it are answered from the tree's listing and read through the content
 * resolver, nothing copied. portRemakeIsTreePath: path is under it (never on other systems). portRemakeTreeStat: 0
 * nothing there, 1 a file, 2 a folder. portRemakeTreeOpen: a file there for reading, NULL if none.
 * portRemakeTreeList: the folder's entries, "name\t0\n" a file and "name\t1\n" a folder (free it), NULL when it
 * isn't a picked tree's. portRemakeFolderEach takes such a root too. Any thread. */
#define PORT_REMAKE_TREE_ROOT "/papercut-remake-tree"
int portRemakeIsTreePath(const char* path);
int portRemakeTreeStat(const char* path);
FILE* portRemakeTreeOpen(const char* path);
char* portRemakeTreeList(const char* dir);
/* The RomFS root anywhere in the picked tree (a folder two or more above romfs picked: the 3D readers' tries reach
 * only the tree and its romfs): the shallowest folder holding character/pera/ or map/field/, written to out as a
 * PORT_REMAKE_TREE_ROOT path; 0 when the folder isn't a picked tree or none is listed. *files (may be NULL) gets how
 * many files the tree's listing holds (0: not listed). Any thread. */
int portRemakeTreeRomfs(char* out, size_t size, size_t* files);
/* The settings page (music.cpp): the folder and its Pick / Forget buttons, the same link as the music's, for
 * another page's section (remake icons); id keeps the buttons' ids apart. */
void portRemakeFolderPicker(const char* id);

/* "remake_music" on, with a folder that has music */
int portRemakeMusicOn(void);
/* once a game frame (trace_pc.c): the remake's soundtrack chosen but none of it to play (no folder, its access
 * lost, no music there, another release), said at the top of the screen when a track starts, once for each
 * reason a run, in the Remake music page's own words; logs "[remake] soundtrack: the remake's chosen, none of it
 * to play (<why>)" */
void portRemakeMusicFrame(void);

/* The remake's tracks found (the jukebox's list): each one's name (its file's, without the extension) and the
 * game's track it plays for (0 none). */
int portRemakeMusicTrackCount(void);
const char* portRemakeMusicTrackName(int i);
int portRemakeMusicTrackBgm(int i);
/* the i-th's own name (its file's, without the extension; "" one this can't play): what Places' music keeps a
   pick by (port/place_music.h) */
const char* portRemakeMusicTrackKey(int i);
/* The jukebox: remake track i next on the field channel, through the game's own call (gameplus2_pc.c) */
void portRemakeMusicJukeboxPlay(int i);

/* music_pc.c: the remake's file for BGM id in room map ("gor_01", for the by-area themes) when the remake's
 * soundtrack is on, else 0. Its path into path (what portRemakeMusicStreamOpen takes, and what a save state keeps;
 * a BARS archive's sound is "<archive>|<sound>") and its name into name. */
int portRemakeMusicFor(int id, const char* map, char* path, size_t pathSize, char* name, size_t nameSize);
/* music_pc.c: the folder's part of the remake track at path, as the remake names its parts after the file's own
 * name ("Intro", "Intro_Mario", "Think": BGM_X has BGM_X_Think), its path into out: 1, or
 * 0 when the folder has no such file. A battle's music plays its intro first and its Think layer while a battle
 * menu is up; after a fight, its own Win file plays for BGM_BATTLE_WIN1/2 (portRemakeMusicFor). */
int portRemakeMusicPart(const char* path, const char* part, char* out, size_t size);
/* music_pc.c: when a battle's Think layer comes in, from the player's remake files (the sound's own values,
 * remake_sound_tables.h): how long (ms) the command menu is up first, Mario's (partner 0) or the partner's, and the
 * crossfade's length (ms) both ways. 1 read from the files; 0 none there (the values are left as they were) */
int portRemakeMusicThinkTimes(int partner, float* delayMs, float* fadeMs);
/* 1 if path is one of the folder's tracks (or looks like a remake music file's), but for the WAV, OGG, FLAC and MP3
 * ones (portRemakeMusicPlainFile). A path longer than the players' 512-byte slots (an Android document URI in a
 * long-named folder) is given out as "remake:<its file name>" and taken back as such. */
int portRemakeMusicIsFile(const char* path);

/* Its stream: interleaved stereo s16 at info->rate; the loop the file, the map, a .txtp or the remake's sound archive
 * (sound/sound.bfsar: its stream sound named as the file, "BGM_X_opus.opus" -> BGM_X) gives it, or nothing */
typedef struct PortRemakeStreamInfo {
    int rate;
    unsigned length;    /* frames */
    unsigned loopStart; /* frames */
    unsigned loopEnd;   /* frames, 0 none */
    int once;           /* the remake's own word: it plays once (a jingle, an intro, a win), never loops */
} PortRemakeStreamInfo;
void* portRemakeMusicStreamOpen(const char* path, PortRemakeStreamInfo* info, char* why, size_t whySize);
/* A remake Opus file playing with no loop because the folder has no sound archive (a phone's stream folder picked
 * alone: iOS and Android read only the folder picked), length frames long: its loop found from its own sound (its
 * tail past the loop end is a copy of the music after the loop start), on a thread of its own and kept in the user
 * folder. music_pc.c asks while a looping track plays (game thread): 1 found (start, end in its frames), 0 not yet,
 * -1 none (not such a file, or none found: then said on screen once, with what to add) */
int portRemakeMusicLoopFromSound(const char* path, unsigned length, unsigned* start, unsigned* end);
/* Each game frame (music_pc.c): that on-screen note, while it shows */
void portRemakeMusicLoopNoteFrame(void);
/* A rip converted to WAV, OGG, FLAC or MP3 ("BGM_X_opus.wav", "BGM_X_opus.opus.flac": matched as the remake's own
 * names are): 1 if path is one of those, with the file (or document URI) to read in real and the folder's loop for it
 * in info (remake_tracks.txt's, a .txtp's or the remake's sound archive's, in samples at 48 kHz, loopEnd 0 none;
 * once: it plays once). music_pc.c reads it with its own readers; the file's own loop (a WAV's sampler loop, its
 * LOOPSTART tags) wins. */
int portRemakeMusicPlainFile(const char* path, char* real, size_t size, PortRemakeStreamInfo* info);
int portRemakeMusicStreamRead(void* stream, short* out, int frames);
int portRemakeMusicStreamSeek(void* stream, unsigned frame);
/* the Switch Opus file at path laid over stream's start (a battle's intro over its music, which the remake starts
   together: the music opens with 1.7 s of silence under the intro's last notes), until its end or a seek back;
   only before stream's first read. 1: laid over */
int portRemakeMusicStreamOverlay(void* stream, const char* path);
void portRemakeMusicStreamClose(void* stream);
/* (game thread, each frame) a stream opened before the remake's sound tables were read gets its table stems, volume
   and duck once they are: opened and sought here, taken by the mixer at their frame */
void portRemakeMusicLateStems(void);
/* (game thread, each frame; tests) TTYD_REMAKE_MUSIC_AUDIT=<file>: what every remake music file of the folder would
   mix (its loop, its stems and their gains) written once the sound tables are read (tools/port/remake_music_audit.py) */
void portRemakeMusicAuditFrame(void);

/* The remake's ducking (its sound data's rules, remake_ducking.inc): some of its sounds duck some of its music while
   they play (a boss theme dips to 0.7 under a spell's start). The kinds of duck the remake sound named sound
   (its sound archive's name) fires, a bit each, 0 none; and, once a frame from the remake's sound effects
   (port/include/port/remake_sfx.h), the kinds its playing sounds fire now: the music that answers to one ducks,
   fading as the remake's rule says, and comes back when none does. */
unsigned portRemakeDuckKindsFor(const char* sound);
void portRemakeMusicDuck(unsigned kinds);

/* Rogueport's town music: all five stems (A, B, C, D and the harbour's) run together and their volumes crossfade by where Mario is: A and B on the
   streets, C in Podley's, D in the shops, the harbour stem alone at gor_00 after Fair Winds. The door a house
   script opens or closes (src/event/evt_door.c: its map object, and its hit, hitIn or else hitOut) */
void portRemakeMusicDoor(const char* mapobj, const char* hit);
/* once a frame (game thread): the room, whether Mario is inside a house (evt_door.c's snd_door_in / _out),
   whether the story is past Fair Winds (STORY_STG5_58_FAIR_WINDS) and the camera road curve the camera is on or
   heading to (cam_road.c's, NULL none: the back alley's music follows it) */
void portRemakeMusicTownFrame(const char* room, int inside, int fairWinds, const char* curve);
/* Event command for the town's scripted dips: CALL(portEvtRemakeTown, PORT_TOWN_*, FLOAT(volume), fade ms) */
enum { PORT_TOWN_FIELD_VOLUME = 0, PORT_TOWN_STEM_C = 1 };
struct EventEntry;
int portEvtRemakeTown(struct EventEntry* event, int isFirstCall);

#ifdef __cplusplus
}
#endif

#endif
