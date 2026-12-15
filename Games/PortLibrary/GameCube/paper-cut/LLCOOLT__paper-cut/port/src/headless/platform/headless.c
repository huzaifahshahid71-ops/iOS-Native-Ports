/* Headless platform backend: no window, no input. Lets the game run (and
 * be tested) before a windowed backend exists. */
#include "port/file_pc.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <dolphin/gx.h>
#include "wide_x.h"
#include "port/platform.h"
#include "port/settings.h"
#include "port/luigi_setting.h"
#include "port/spm.h" /* portSpmPixlSpreadCarryOver */
#include "battle/battle_unit.h"
#include "port/directors_cut.h"
#include "port/dungeon_master.h"
#include "port/open_world.h"
#include "evt/evt_cmd.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"

void portPlatformInit(void) {}

BOOL portPlatformPoll(void) {
    return TRUE;
}

void portPlatformPresent(void) {}

BOOL portPlatformReadPad(s32 chan, PADStatus* status) {
    return chan == 0; /* a controller in port 1 with nothing pressed */
}

/* Frame captures: nothing is drawn headless. A capture is "pending" for as
 * many retraces as Aurora's takes (the frame drawn, then its readback), so a
 * script's end after a shot step leaves at the same frame on both backends. */
#define SHOT_FRAMES 3
static int sShotLeft;
static int sShotUncopied; /* asked for, its frame not over yet (portShotQueued: the input script's shot waits) */

void portShotRequest(const char* name) {
    (void)name;
    sShotLeft = SHOT_FRAMES;
    sShotUncopied = 1;
}

/* as Aurora's: the shot step waits for the frame it was asked in to be over, so both backends count the same */
int portShotQueued(const char* name) {
    (void)name;
    return sShotUncopied;
}

void portShotRequestIn(const char* name, int frames) {
    (void)name, (void)frames;
}

BOOL portShotPending(void) {
    return sShotLeft > 0;
}

int portShotUserPending(void) {
    return 0;
}

void portShotSavesWait(int ms) {
    (void)ms; /* (no pictures saved here) */
}

void portShotFrame(void) {
    sShotUncopied = 0;
    if (sShotLeft > 0) {
        sShotLeft--;
    }
}

void portInterpSceneDrawn(void) {}
/* text to speech and the message log (port/include/port/speech.h): the settings page's, not here */
void portSpeechMessage(const void* window, const char* text) {
    (void)window;
    (void)text;
}
void portSpeechAppend(const void* window, const char* text) {
    (void)window;
    (void)text;
}
void portSpeechPage(const void* window, int page, const char* speaker) {
    (void)window;
    (void)page;
    (void)speaker;
}
void portSpeechClosed(const void* window) {
    (void)window;
}
void portSpeechMenu(const char* text) {
    (void)text;
}
void portSpeechMenuAgain(void) {
}
int portSpeechBusy(void) {
    return 0;
}
/* Hazard outlines draw on the Aurora build only (port/hazard_view.h) */
void portHazardSpot(float x, float y, float z, float radius, float height) {
    (void)x, (void)y, (void)z, (void)radius, (void)height;
}
/* captions for sound cues (port/include/port/captions.h): the settings page's, not here */
void portCaptionSfx(const char* name, const float* pos) {
    (void)name;
    (void)pos;
}

void portCaptionPan(int pan) {
    (void)pan;
}

BOOL portInterpInBetween(void) {
    return FALSE;
}

BOOL portInterpStepsHere(void) {
    return TRUE;
}

BOOL portInterpPlaysHere(void) {
    return TRUE;
}

void portInterpOneShotDraw(void* callback) {
    (void)callback;
}
BOOL portInterpScratchOwns(const void* entry) {
    (void)entry;
    return FALSE;
}
void* portInterpScratchAlloc(u32 size) {
    (void)size;
    return NULL;
}

void portInterpKeep(void* p, unsigned int n) {
    (void)p;
    (void)n;
}

void portInterpHold(void* p, unsigned int n) {
    (void)p;
    (void)n;
}

const void* portInterpHeld(const void* p) {
    (void)p;
    return NULL;
}

/* Play as Luigi's faces (port/src/aurora/luigi_faces_aurora.c): none headless, the game's own icons */
int portIconTexOverride(unsigned int iconId, void* texObj) {
    (void)iconId;
    (void)texObj;
    return 0;
}

void portLuigiFaceForce(int luigi) {
    (void)luigi;
}

/* Cool Mode's sunglasses (luigi_faces_aurora.c): none headless */
int portFunCoolTexture(void* texObj) {
    (void)texObj;
    return 0;
}

/* settings.txt (port/src/aurora/settings_aurora.c): none headless; the
 * costumes' and skins' choices (costume_pc.c, skin_pc.c) stay for the run */
void portSettingsSave(void) {
}
int portSettingsSaveIfChanged(void) {
    return 0;
}
void portSettingsAutoSaveTick(void) {
}
/* a setting changed by key (the dojo's suggestions, dojo_pc.c): the declared ones only */
int portSettingsSetKey(const char* key, const char* value) {
    return portSettingsExtraSet(key, value);
}

/* Button tokens in the game's text (port/settings/features/button_markup.cpp): left as written headless */
const char* portButtonsGame(const char* text) {
    return text;
}

/* Menu speed (port/settings/features/menu_speed.cpp): the game's own slides headless */
int portMenuFrames(int frames) {
    return frames;
}

float portMenuEase(float n) {
    return n;
}

/* Confirm and back in Paper Cut's menus (port/settings/features/menu_buttons.cpp): the game's
 * buttons as they are headless (no controller of a kind) */
unsigned portMenuButtons(int port, unsigned buttons) {
    (void)port;
    return buttons;
}

unsigned portMenuButtonsAsOwn(int port, unsigned buttons) {
    (void)port;
    return buttons;
}

/* Levels (port/src/aurora/levels_aurora.c): no level holds the file headless, so coins are the pouch's */
int portLevelCoinsKept(int coins) {
    (void)coins;
    return 0;
}

/* Paper Cut's open world (port/include/port/open_world.h): its seed side (port/archipelago/open_world.cpp) and
 * the randomizer's settings that arm a new file (ttyd_rando.cpp: portOpenArmNewFile, portOpenArmRules,
 * portRandoRunMystery) are built headless too, with Archipelago's client (ttyd_ap_headless) */
/* hub lobbies' name tags and balloons (port/src/aurora/hub_aurora.c): none drawn headless */
void portHubBalloonsFrame(void) {
}
/* paper notes' lists (port/settings/features/notes.cpp) as the hub lobbies' set phrases check them: the sizes of
   tools/port/notes_lists.txt (18 phrases, 72 words); phrases 12-14 take no word */
int portNotePhraseCount(void) {
    return 18;
}
int portNoteWordCount(void) {
    return 72;
}
int portNotePhraseTakesWord(int phrase) {
    return phrase >= 0 && phrase < 18 && (phrase < 12 || phrase > 14);
}
/* The port's translations (port/settings/tr.cpp): none headless, its English */
const char* portTr(const char* english) {
    return english;
}
const char* portTrGame(const char* english) {
    return english;
}
const char* portTrMessage(const char* english) { /* (Remix v2's Tattle lines, remix2_pc.c) */
    return english;
}
void portTextForGame(const char* utf8, char* out, size_t size) { /* its ASCII */
    size_t n = 0;
    for (; utf8 != NULL && *utf8 != '\0' && n + 1 < size; utf8++) {
        if ((unsigned char)*utf8 < 0x80) {
            out[n++] = *utf8 == '<' ? '(' : *utf8 == '>' ? ')' : *utf8;
        }
    }
    if (size != 0) {
        out[n] = '\0';
    }
}
void portTextFromGame(const char* game, char* out, size_t size) { /* its ASCII */
    size_t n = 0;
    for (; game != NULL && *game != '\0' && n + 1 < size; game++) {
        if ((unsigned char)*game < 0x80) {
            out[n++] = *game;
        }
    }
    if (size != 0) {
        out[n] = '\0';
    }
}
void portTextSjis(const char* utf8, char* out, size_t size) { /* (no font map headless: as it is) */
    if (size != 0) {
        snprintf(out, size, "%s", utf8 != NULL ? utf8 : "");
    }
}
int portTrLanguage(void) { /* English */
    return 0;
}
/* the European disc's text in the US release's place (port/include/port/text_language.h): none headless */
const char* portTextLanguageDir(void) {
    return NULL;
}

const char* portRemakeTextLangMsg(const char* tag, const char* langDir, int lang) {
    (void)tag;
    (void)langDir;
    (void)lang;
    return NULL;
}

/* Lua mods (port/include/port/lua_mods.h): none headless */
int portLuaRule(const char* key, int* value) {
    (void)key;
    (void)value;
    return 0;
}
void portLuaGuard(void* unit, int super) {
    (void)unit;
    (void)super;
}
int portLuaGuardResult(int result) {
    return result;
}
int portLuaCommandLevel(int level) {
    return level;
}
int portLuaSkinChoice(int party) {
    (void)party;
    return -2;
}
int portLuaCostumeChoice(void) {
    return -1;
}

/* Practice's developer view and noclip (port/include/port/dev_view.h, dev_view_aurora.c): none headless */
struct MarioWork;
int portNoclipStep(struct MarioWork* wp) {
    (void)wp;
    return 0;
}

/* Director's Cut (port/src/aurora/directors_cut_aurora.c): off headless */
int portDirectorsCut(void) {
    return 0;
}
int portDirectorsCutFlag(int gswf) {
    (void)gswf;
    return 0;
}
int portDirectorsCutDazzle(void) {
    return 0;
}
int portDirectorsCutDazzleCount(void) {
    return 0;
}
int portDirectorsCutCoinStock(int* out, int max) {
    (void)out;
    (void)max;
    return 0;
}
int portDirectorsCutBadge(int item) {
    (void)item;
    return 0;
}
/* Tattle cards (port/src/aurora/cards_aurora.c): gor_02's card players only talk headless */
struct EventEntry;
int portEvtCardsAsk(struct EventEntry* event, int isFirstCall) {
    (void)isFirstCall;
    (void)event;
    return 2; /* EVT_RETURN_DONE (LW 15 left 0: the talk only) */
}
int portEvtCardsTalk(struct EventEntry* event, int isFirstCall) {
    (void)event;
    (void)isFirstCall;
    return 2; /* EVT_RETURN_DONE */
}
const char* portDirectorsCutMsg(const char* tag) {
    (void)tag;
    return 0;
}
void portDirectorsCutRel(const char* rel, const PortDirectorsCutSelect* selects,
                         const PortDirectorsCutEnemy* enemies) {
    (void)rel;
    (void)selects;
    (void)enemies;
}
void portRemakeAmbushRel(const char* rel, const PortDirectorsCutEnemy* ambushes) {
    (void)rel;
    (void)ambushes;
}
void* portDirectorsCutSelect(void* select) {
    return select;
}
int portBoardRunState(void) {
    return 0; /* (no leaderboard runs in the headless build) */
}
void portDirectorsCutSetup(const char* map, void** data, unsigned int* size) {
    (void)map;
    (void)data;
    (void)size;
}
void portDirectorsCutSetupDone(const char* map) {
    (void)map;
}
int portDirectorsCutLevelUpConfirm(void) {
    return 0;
}
int portEvtDirectorsCutOn(struct EventEntry* event, int isFirstCall) {
    (void)isFirstCall;
    evtSetValue(event, event->args[0], 0);
    return 2; /* EVT_RETURN_DONE */
}
int portEvtDirectorsCutBero(struct EventEntry* event, int isFirstCall) {
    (void)event;
    (void)isFirstCall;
    return 2; /* EVT_RETURN_DONE */
}
/* Back to your Pit floor (port/pit_return.h): Aurora builds only */
int portEvtPitKeep(struct EventEntry* event, int isFirstCall) {
    (void)event;
    (void)isFirstCall;
    return 2; /* EVT_RETURN_DONE */
}
struct BeroEntry;
void portDirectorsCutTik06(struct BeroEntry* table) {
    (void)table;
}

/* Versus battles (port/src/aurora/versus_aurora.c): none headless */
int portVersusOn(void) {
    return 0;
}

int portVersusPlayerUnit(const void* unit) {
    return unit != NULL && ((const BattleUnit*)unit)->alliance == 0;
}

void* portVersusGuardPad(const void* unit, int* handled) {
    (void)unit;
    *handled = 0;
    return NULL;
}

int portVersusRoute(void) {
    return 0;
}

/* Dungeon master (port/src/aurora/dungeon_master_aurora.c): none here. */
int gPortDmLive;

int portDmUserFunc(struct EventEntry* entry, int first, int* result) {
    (void)entry;
    (void)first;
    (void)result;
    return 0;
}

int portDmHold(struct EventEntry* entry) {
    (void)entry;
    return 0;
}

int portDmPlayer(void) {
    return 0;
}

int portDmPlaysEnemies(int player) {
    (void)player;
    return 0;
}

void portDmRegister(void) {
}

int portVersusShowstopperSoft(void) {
    return 0;
}

int portSacFoeAlliance(void) {
    return 1;
}

int portVersusStopTime(const void* attacker, int time) {
    (void)attacker;
    return time;
}

/* Photo mode's depth of field (view_pc.c) asks the frame's shape: 4:3 here. */
int portWidescreenWide(void) {
    return 0;
}

float portWidescreenAspect(void) {
    return 4.0f / 3.0f;
}

/* EFB copies of the frame (include/wide_x.h): the game's own 4:3 frame here */
float portWidescreenScaleX(void) {
    return 1.0f;
}

void portScreenSpaceBegin(void) {
}

void portScreenSpaceEnd(void) {
}

float portGameEfbX(float x) {
    return x;
}

void portTexCopySrcGame(u16 left, u16 top, u16 wd, u16 ht) {
    GXSetTexCopySrc(left, top, wd, ht);
}

int portMirrorReadable(float (*model)[4]) {
    (void)model;
    return 0;
}

void portMirrorReadableEnd(int on) {
    (void)on;
}

int portMirrorHold(void) {
    return 0;
}

int portMirrorAs3D(void) {
    return 0;
}

/* a 3D view inside a picture (include/wide_x.h): the game's own 4:3 frame here */
float portWideFrameStretch(void) {
    return 1.0f;
}

void portWideView3DStretch(float stretch) {
    (void)stretch;
}

void portWideSqueezeBegin(void) {
}

void portWideSqueezeEnd(void) {
}

/* the inns' bed shot's bars (widescreen_aurora.c): nothing is drawn here */
void portWideBedShot(int on) {
    (void)on;
}

int portVersusAutoCommand(const void* unit) {
    (void)unit;
    return -1;
}

/* paper looks (port/include/port/paper.h): nothing is drawn here */
void portPaperGxShadow(float strength, float soft, const float* feetView, float length) {
    (void)strength;
    (void)soft;
    (void)feetView;
    (void)length;
}

void portPaperGxEdges(int on) {
    (void)on;
}

/* Battery saver (port/src/aurora/battery_aurora.c): headless draws every frame, but for a test's undrawn frames
   (undrawn_pc.c: portBatterySkipDraw and the rest) */

/* Battle extras (port/include/port/battlex.h): the enemy variants' texts are
 * game messages set on Aurora; headless keeps the game's */
/* Paper Mario 64's bosses (pm64_bosses_aurora.c): none headless */
struct BattleUnit;
int portPm64BossDraw(const struct BattleUnit* unit, int* sprite, int* palette, int* anim, float* scale) {
    (void)unit;
    (void)sprite;
    (void)palette;
    (void)anim;
    (void)scale;
    return 0;
}
int portPm64BossCardRow(const struct BattleUnit* unit, int* sprite, int* palette, int* row) {
    (void)unit;
    (void)sprite;
    (void)palette;
    (void)row;
    return 0;
}
int portPm64BossLayer(const struct BattleUnit* unit, int row, int n, int* anim) {
    (void)unit;
    (void)row;
    (void)n;
    (void)anim;
    return 0;
}
void portBossFxPm64Draw(const struct BattleUnit* u, int row, unsigned state, float height, float turn) {
    (void)u, (void)row, (void)state, (void)height, (void)turn;
}
int portPm64BossProp(const struct BattleUnit* unit, int* sprite, int* palette, int* row, float off[3]) {
    (void)unit;
    (void)sprite;
    (void)palette;
    (void)row;
    (void)off;
    return 0;
}
int portPm64BossVine(const struct BattleUnit* unit, int* rowA, int* rowB, float* height) {
    (void)unit;
    (void)rowA;
    (void)rowB;
    (void)height;
    return 0;
}
int portBossFxProject(const float p[3], float out[2]) {
    (void)p, (void)out;
    return 0;
}
void portPm64BossNoteDrawn(const struct BattleUnit* unit, float lo, float hi) {
    (void)unit, (void)lo, (void)hi;
}
int portPm64BossFx(const struct BattleUnit* unit, int* glow, float from[3], float to[3], int* age) {
    (void)unit;
    (void)from;
    (void)to;
    (void)age;
    *glow = 0;
    return 0;
}

void portBattlexVariantTexts(int kind, const char* name, const char* tattle) {
    (void)kind;
    (void)name;
    (void)tattle;
}

/* a stylish turn's instant replay (port/include/port/turn_replay.h): Aurora's save states only */
struct PADStatus;
void portTurnReplayNote(int what, int amount) {
    (void)what;
    (void)amount;
}
void portTurnReplayPad(struct PADStatus* pads) {
    (void)pads;
}
void portTurnReplayMenu(int opened) {
    (void)opened;
}
int portTurnReplayPlaying(void) {
    return 0;
}

/* the user folder (settings_aurora.c on Aurora): $TTYD_USER_DIR, else here */
const char* portSettingsUserPath(void) {
    /* without a trailing separator, as on Aurora: "<user>/<name>" joins have exactly one */
    static char sDir[1024];
    const char* dir = getenv("TTYD_USER_DIR");
    size_t n;
    if (dir == NULL || dir[0] == '\0') {
        return ".";
    }
    snprintf(sDir, sizeof(sDir), "%s", dir);
    n = strlen(sDir);
    while (n > 1 && (sDir[n - 1] == '/' || sDir[n - 1] == '\\') && sDir[n - 2] != ':') {
        sDir[--n] = '\0';
    }
    return sDir;
}

/* settings.txt in the user folder ($TTYD_USER_DIR), as Aurora reads it at
 * start (settings_aurora.c): the settings that change how the game plays
 * (the others are the window's, the picture's and the sound device's), and
 * every feature's own (settings_extra.c); $TTYD_SET_<key> over them for the
 * run. The same file gives the same game on both backends. */
#include <stdio.h>
#include <string.h>
#include "port/gameplay.h"
#include "port/ac_cue.h"
#include "port/widescreen.h"
#include "port/pause_settings.h"
#include "port/labs.h"
#include "port/pm64_media.h"
#include "port/tr.h"
#include "driver/msgdrv.h"

typedef struct {
    const char* key;
    int value, min, max;
} HeadlessField;

static HeadlessField sFields[] = {
    {"skip_intro", 0, 0, 1}, {"text_speed", 0, 0, 3}, {"run_speed", 100, 100, 150},
    {"ac_cue", 0, 0, 2},     {"wide_hud", 1, 0, 1},
};
#define HEADLESS_FIELDS (int)(sizeof(sFields) / sizeof(sFields[0]))

/* the fixed fields one by one ("sync what matters" online's battle settings, statesync_battle_pc.c):
 * key i and its value now, "" for one with no number, NULL past the last */
const char* portSettingsFieldAt(int i, int* value) {
    if (i < 0 || i >= HEADLESS_FIELDS) {
        return NULL;
    }
    *value = sFields[i].value;
    return sFields[i].key;
}

/* tests: $TTYD_SETTINGS_DUMP's fixed fields (port/src/common/settings_extra.c) */
void portSettingsDumpFields(void* file) {
    int i;
    for (i = 0; i < HEADLESS_FIELDS; i++) {
        fprintf((FILE*)file, "field\t%s\t%d\t%d\t%d\n", sFields[i].key, sFields[i].value, sFields[i].min,
                sFields[i].max);
    }
}

static void headlessSet(const char* key, const char* value) {
    int i;
    for (i = 0; i < HEADLESS_FIELDS; i++) {
        if (strcmp(key, sFields[i].key) == 0) {
            const int v = atoi(value);
            sFields[i].value = v < sFields[i].min ? sFields[i].min : v > sFields[i].max ? sFields[i].max : v;
            return;
        }
    }
    portSettingsExtraSet(key, value); /* a feature's own */
}

/* the fields into the game's globals */
static void headlessGlobals(void) {
    static const int kTextSpeeds[] = {100, 200, 400, 10000};
    gPortSkipIntro = sFields[0].value;
    gPortTextSpeed = kTextSpeeds[sFields[1].value];
    gPortRunSpeed = sFields[2].value / 100.0f;
    gPortAcCue = sFields[3].value;
    gPortWideHud = sFields[4].value;
}

/* a setting's value for this run ("sync what matters" online's shared battle: settings.h);
 * nothing is saved headless, so holding saves is nothing here */
void portSettingsSetForRun(const char* key, const char* value) {
    int i;
    for (i = 0; i < HEADLESS_FIELDS; i++) {
        if (strcmp(key, sFields[i].key) == 0) {
            headlessSet(key, value);
            return;
        }
    }
    portSettingsExtraForce(key, value);
}

void portSettingsHoldSaves(int hold) {
    (void)hold;
}
void portSettingsHoldSavesFor(int who, int hold) {
    (void)who;
    (void)hold;
}
void portSettingsSaveSoon(void) {
}

void portSettingsApply(void) {
    headlessGlobals();
}

/* settings.txt was there at start (port/include/port/settings.h; a default changed since: settings_layout.cpp) */
static int sFileFound;
int portSettingsFileFound(void) {
    return sFileFound;
}

void portHeadlessSettingsLoad(void) {
    char path[1100], line[512];
    FILE* f;
    int i;
    snprintf(path, sizeof(path), "%s/settings.txt", portSettingsUserPath());
    f = portFopen(path, "r");
    if (f != NULL) {
        sFileFound = 1;
        while (fgets(line, sizeof(line), f) != NULL) {
            char* eq = strchr(line, '=');
            line[strcspn(line, "\r\n")] = '\0';
            if (eq != NULL) {
                *eq = '\0';
                headlessSet(line, eq + 1);
            }
        }
        fclose(f);
    }
    portSettingsCarryBegin(); /* (the presets' migrations judge the file as it was before the steps) */
    portLabsCarryOver(); /* (a graduated feature's one switch: port/include/port/labs.h) */
    portSpmPixlSpreadCarryOver(); /* (the Pixls spread from Koops' place: spm_pixl_party_pc.c) */
    portLuigiPartnersCarryOver(); /* (Luigi's partners' one switch: luigi_setting_pc.c) */
    portSettingsCarryEnd();
    for (i = 0; i < HEADLESS_FIELDS; i++) {
        char env[64];
        const char* over;
        snprintf(env, sizeof(env), "TTYD_SET_%s", sFields[i].key);
        if ((over = getenv(env)) != NULL) {
            headlessSet(sFields[i].key, over);
        }
    }
    headlessGlobals();
}

/* the pause menu's tab row (port/src/aurora/pause_settings_aurora.c): Aurora's places, Paper Cut's
 * three tabs included (src/window/win_root.c), so the menu moves as on Aurora */
float portPauseTabX(int n, int i) {
    return n >= 8 ? i * 74.0f - 259.0f : n >= 7 ? i * 78.0f - 234.0f : n >= 6 ? i * 90.0f - 225.0f : i * 105.0f - 205.0f;
}

/* (Quit's small X at the row's end: as pause_settings_aurora.c's, the same places on both backends) */
static int rowHasQuit(WindowWork* w) {
    return w->tabNum > 1 && w->tabNum <= 9 && w->tab[w->tabNum - 1].id == PORT_PAUSE_QUIT_TAB;
}

static float quitRowScale(int m) {
    return m >= 8 ? 0.62f : portPauseTabScale(m);
}

static float quitRowX(int m, int i) {
    return m >= 8 ? i * 70.0f - 265.0f : portPauseTabX(m, i);
}

float portPauseRowTabScale(WindowWork* w, int i) {
    if (!rowHasQuit(w)) {
        return portPauseTabScale(w->tabNum);
    }
    return i == w->tabNum - 1 ? quitRowScale(w->tabNum - 1) * 0.5f : quitRowScale(w->tabNum - 1);
}

float portPauseRowTabX(WindowWork* w, int i) {
    int m;
    float s, right, shift;
    if (!rowHasQuit(w)) {
        return portPauseTabX(w->tabNum, i);
    }
    m = w->tabNum - 1;
    s = quitRowScale(m);
    right = quitRowX(m, m - 1) + 54.0f * s;
    shift = right > 256.0f ? right - 256.0f : 0.0f;
    if (i < m) {
        return quitRowX(m, i) - shift;
    }
    return right - shift + 4.0f + 27.0f * s;
}

/* Quit's tab: a desktop's, as on Aurora (headless is one) */
int portPauseQuitShown(void) {
    return 1;
}

float portPauseTabScale(int n) {
    return n >= 8 ? 0.64f : n >= 7 ? 0.76f : n >= 6 ? 0.86f : 1.0f;
}

/* Paper Cut's tags its shared code asks for here that only Aurora's sources answer
 * (tools/port/msg_tags.py): the tab row's help (the Journal's is the game's own, d-pad down opening
 * the menu on it) and Dizzy Stomp's name and description (pm64_badges_aurora.c), in Aurora's words.
 * Nothing is drawn; a message that is there keeps the "missing message" lines out of the log. */
const char* portHeadlessMsg(const char* tag) {
    static char sDesc[256];
    char name[64];
    if (strcmp(tag, "pc_menu_kiroku") == 0) {
        return msgSearch("msg_menu_kiroku");
    }
    if (strcmp(tag, "pc_menu_settings") == 0) {
        return portTrGame("Change Paper Cut's settings here.");
    }
    if (strcmp(tag, "pc_menu_wardrobe") == 0) {
        /* (the Modes tab's, in the place the Wardrobe's tab had: its tag kept, src/window/win_root.c msg_help) */
        return portTrGame("Extra things to play: party games, battles, runs and more.");
    }
    if (strcmp(tag, "pc_menu_online") == 0) {
        return portTrGame("Play together, on this screen or online: the adventure, party games, who's who.");
    }
    if (strcmp(tag, "pc_menu_quit") == 0) {
        return portTrGame("Quit Paper Cut. It asks first, and says if there is progress since your last save.");
    }
    if (strcmp(tag, "pc_pm64_dizzy_stomp") == 0) {
        return portPm64BadgeEnglish(PORT_PM64_BADGE_DIZZY_STOMP);
    }
    if (strcmp(tag, "pc_pm64_dizzy_stomp_desc") == 0) {
        if (!portPm64BadgeText(PORT_PM64_BADGE_DIZZY_STOMP, name, sizeof(name), sDesc, sizeof(sDesc))) {
            snprintf(sDesc, sizeof(sDesc), "%s", portPm64BadgeEnglish(PORT_PM64_BADGE_DIZZY_STOMP));
        }
        return sDesc;
    }
    return NULL;
}

/* $TTYD_OFFSCREEN: only Aurora has a window to keep hidden (main_aurora.c) */
int portOffscreen(void) {
    return 0;
}

/* finding features (port/include/port/discover.h): the registry and its notice are both backends' (the notice's
   window drawn by Aurora alone); the other notices it waits for and the settings side's polls are Aurora's */
int portDiscoverOthersUp(void) {
    return 0;
}

void portDiscoverPoll(void) {
}

/* first-time tips (port/include/port/tips.h): Aurora's only */
int portTipOffer(int tip) {
    (void)tip;
    return 0;
}

int portTipsAllowed(void) {
    return 0;
}

int portTipSeen(int tip) {
    (void)tip;
    return 1;
}

/* the second screen's taps whose doing is Aurora's (port/include/port/companion.h): none here */
int portCompanionPortTap(int kind, unsigned value) {
    (void)kind;
    (void)value;
    return 0;
}

/* The curtain call after the credits (port/include/port/wrapped.h): Aurora's alone; here the title follows the
 * credits as the game has it (rels/end/src/end_00.c's end_return_title_evt). */
USER_FUNC(evt_curtain_after_credits);
USER_FUNC(evt_curtain_after_credits) {
    (void)isFirstCall;
    evtSetValue(event, event->args[0], 0);
    return EVT_RETURN_DONE;
}

/* split screen's picture (port/include/port/split_screen.h, split_aurora.c): there is none here, so the picture is
 * never split (the game's side, when to split, runs as on Aurora) */
int portSplitScreenDrawAllowed(void) {
    return 0;
}

int portSplitScreenShown(void) {
    return 0;
}

void portP2WindowCapture(void) {}
void portP2WindowPresentFrame(const void* rgba, int w, int h) {
    (void)rgba;
    (void)w;
    (void)h;
}
void portP2WindowDraw(void) {}
int portP2WindowEvent(const void* sdlEvent) {
    (void)sdlEvent;
    return 0;
}
void portP2WindowShutdown(void) {}

/* Labs' switches before settings.txt is read (port/include/port/labs.h, portLabOnAtStart): headless has no
 * launcher fonts to make, so nothing asks before the start; a setting peeked is its default */
int portSettingsPeek(const char* userPath, const char* key, int def) {
    (void)userPath;
    (void)key;
    return def;
}
