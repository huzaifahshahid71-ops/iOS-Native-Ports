// The built-in randomizer (docs/RANDOMIZER.md): a single-player item
// randomizer without an Archipelago server. Its settings (<user>/
// randomizer.json) name a seed and what is shuffled; at the game's start the
// seed is generated here (port/archipelago/rando_gen.cpp) and applied by the
// Archipelago support's own machinery (ttyd_ap.cpp: each location's item
// written where the game gives it), and its spoiler log goes in
// <user>/randomizer/. The location data is the TTYD apworld's, made for the
// US disc; ttyd_ap_data.h maps it onto the JP and PAL discs too.
#pragma once

#ifdef __cplusplus
#include <cstdint>
#include <string>
#include <utility>
#include <vector>
extern "C" {
#endif

typedef struct PortRandoSettings {
    int enabled;      /* applies from the next start */
    char seed[48];
    int badges, items, starPieces, shineSprites;
    int keyItems;     /* key items too: the TTYD AP mod's open world */
    int spoiler;      /* write the spoiler log */
    int openWorld;    /* Paper Cut's own open world: each new file stamped with the seed (port/open_world.h) */
    int openGoal;     /* its goal: the Crystal Stars it asks for (0: all the chapters it has) */
    /* 0.5.0 */
    int logicLevel;   /* 0 glitchless, 1 glitchless plus the chosen tricks, 2 no logic (ttyd_rando::LogicLevel) */
    int tricks;       /* the tricks counted at level 1 (ttyd_rando::tricks()' bits) */
    int shops;        /* shop stock moves among the shops' shelves */
    int troubles;     /* troubles' rewards take part */
    int mystery;      /* items lying about show as a Mystery until picked up */
    int music;        /* the music shuffled (port/archipelago/sound_shuffle.cpp) */
    int sounds;       /* the sound effects shuffled */
    int gates;        /* the open world's chapter pipes lead to other chapters (the entrance shuffle) */
    int rooms;        /* its room doors swap within their area (port/archipelago/pc_doors.h) */
    int mixWays;      /* its ways between areas lead to one another's areas */
    int transports;   /* the blimp, Flavio's ship and the train lead to one another's destinations */
    int pm64;         /* the eight Paper Mario 64 partners wait at eight places, each found with its place's item (the classic randomizer) */
    int moves;        /* the partners' rank-up moves wait at fourteen places, each learned with its place's item (rando_gen.h's kExtraMoves) */
    /* next release */
    int shineGoal;    /* the open world's Shine Sprite hunt: 0 off (the Crystal Stars), 1..7: 5 x that many Shine Sprites
                         open the Thousand-Year Door (portRandoShineGoal) */
} PortRandoSettings;
/* the Shine Sprites a shineGoal asks for (0: none) */
#define PORT_RANDO_SHINES_PER_STEP 5
#define PORT_RANDO_SHINE_STEPS 7

/* A permalink: one text for the seed and every setting above that makes the
 * game ("PC1-<settings>-<seed>"); the spoiler log's choice isn't in it. */
const char* portRandoPermalink(void);
/* The settings and seed from a permalink (saved); NULL, or why it isn't one. */
const char* portRandoApplyPermalink(const char* text);
/* Plan your own (port/settings/features/rando_plan.cpp): the settings' seed with its plan as one text to share
 * ("<permalink>|<plan>"; "" when the seed has no plan), and such a text put in place (the plan kept on this
 * device, the permalink applied); NULL, or why it isn't one. */
const char* portRandoPlanCode(void);
const char* portRandoApplyPlanCode(const char* text);
/* Named presets: the built-in ones, then the player's (randomizer.json).
 * Applying one keeps the seed. */
int portRandoPresetCount(void);
const char* portRandoPresetName(int i);
const char* portRandoPresetNote(int i); /* a built-in's one line ("" for the player's) */
int portRandoPresetBuiltIn(int i);
void portRandoApplyPreset(int i);
/* the settings now as a preset of this name (replacing one of the player's of that name) */
void portRandoSavePreset(const char* name);
void portRandoDeletePreset(int i); /* the player's only */
/* The sound editor (<user>/sound_editor.json; port/include/port/sound_shuffle.h): music
 * (sfx 0) or sound effects (1) replaced by name. Applied at once and at every start. */
int portRandoSoundEditCount(int sfx);
const char* portRandoSoundEditFrom(int sfx, int i);
const char* portRandoSoundEditTo(int sfx, int i);
/* from -> to (to "" or NULL: the replacement taken out) */
void portRandoSoundEditSet(int sfx, const char* from, const char* to);
/* At start (portApInit): the music and sound shuffle and the editor's choices applied. */
void portRandoApplySound(const char* userPath);

/* This build has the location data (every version now: 1). */
int portRandoSupported(void);
/* The TTYD AP mod's open world (key items without Paper Cut's): the US version only. */
int portRandoApWorldSupported(void);
/* The settings, read from <userPath>/randomizer.json the first time. */
PortRandoSettings* portRandoSettings(const char* userPath);
void portRandoSaveSettings(void);
/* A new random seed in the settings (saved). */
void portRandoNewSeed(void);
/* Generates the settings' seed now, without applying it: what it would do
 * ("403 locations, 370 moved"), or why it can't. */
const char* portRandoCheck(void);
/* This run's seed and what it shuffled, or "" when the game started without one. */
const char* portRandoActive(void);
/* An enabled code mod that looks like the TTYD AP mod (its id or name). */
int portRandoApModFound(void);
/* Online and in replays the settings are the session's (the host's, the
 * recording's: portRandoSettingsForRun), not this player's randomizer.json:
 * 1 while they are, so the open world can stamp a new file there. */
int portRandoShared(void);
/* At start-up, as the built-in randomizer would apply (ttyd_ap.cpp's portApInit). */
void portRandoBoot(void);

#ifdef __cplusplus
}

/* For ttyd_ap.cpp, at start: the settings' seed, generated, when the
 * randomizer is on (and the spoiler log written). */
struct PortRandoRun {
    std::string seed;
    bool openWorld = false;
    std::vector<std::pair<int, int64_t>> placements; /* kTtydApLocations index, Archipelago item id */
    std::vector<std::pair<int, int>> pm64;       /* kTtydApLocations index, Paper Mario 64 partner (port/pm64.h's ids) */
    std::vector<std::pair<int, int>> moves;      /* kTtydApLocations index, partner move (rando_gen.h's moveIndex) */
};
bool portRandoStartRun(const char* userPath, PortRandoRun& out);
/* What portRandoStartRun applied this run (the tracker's): false if nothing. */
namespace ttyd_rando {
struct Options;
struct Placement;
struct Plannable;
}
/* Plan your own: the settings' seed's plan (Archipelago location id, item id; false: none); a plan set (kept on
 * this device, the seed made "<text>~<id>"; an empty one takes the plan off), NULL or why; and what can be
 * planned with the settings now (why: the generator's trouble, when nothing) */
bool portRandoPlanOf(std::vector<std::pair<int64_t, int64_t>>& out);
const char* portRandoSetPlan(const std::vector<std::pair<int64_t, int64_t>>& plan);
std::vector<ttyd_rando::Plannable> portRandoPlannable(std::string* why);
bool portRandoRunSeed(ttyd_rando::Options& options, std::vector<ttyd_rando::Placement>& placements);
/* Partner moves as items: this open-world file's seed's (kTtydApLocations index, move; rando_tracker.cpp, made
 * once per seed), empty when it has none */
std::vector<std::pair<int, int>> portRandoFileMoves();

/* The settings as text, for online's setup and a replay's "RAND" trailer (a
 * seed made first when it is on with none, so every side has the same). */
std::string portRandoSessionText(const char* userPath);
/* What the classic randomizer applied at this start-up, as settings text
 * ("" none); booted false: it hasn't started yet. */
std::string portRandoRunText(bool* booted);
/* What the classic randomizer would apply at a start-up on settings text ("" none). */
std::string portRandoRunTextOf(const std::string& settingsText);
/* The session's settings for this run, never saved (text from
 * portRandoSessionText); "": this player's randomizer.json again. A
 * playback's come before the classic randomizer applies (replay.cpp's
 * portReplayEarly, at start-up). */
void portRandoSettingsForRun(const std::string& text);
/* Settings per save file (port/settings/features/save_files.cpp): settings text (portRandoRunText's) as its
 * permalink, "" for none (off, or Paper Cut's open world, which is the file's own already). */
std::string portRandoPermalinkOf(const std::string& settingsText);
/* This start is for a save file with a randomizer of its own: the classic randomizer applies the permalink's game
 * ("" or "-": none) instead of randomizer.json's, for this run only. randomizer.json, the Randomizer page and new
 * files stay the player's. Before portApInit; false when it isn't a permalink (nothing changed). */
bool portRandoFileRun(const std::string& permalink);
#endif
