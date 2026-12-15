/* The practice state library's game side (port/include/port/practice_states.h): the page's saves and loads
 * taken between frames, each library state's exact copy in a save-state library slot (savestate_aurora.c),
 * its portable part written to and read from its file. */
#include "port/practice_states.h"
#include "port/area_maps.h"
#include "port/cardsave_pc.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/labs.h"
#include "port/mode_lending.h"
#include "port/platform.h"
#include "port/playmodes.h"
#include "port/postgame_extra.h"
#include "port/practice.h"
#include "port/replay.h"
#include "port/savestate.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/title_menu.h"
#include "port/tr.h"
#include <SDL3/SDL.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "pmario_sound.h"

BOOL portCardSnapshot(void* image); /* cardmgr.c: a save of the game as it is, as quick resume makes one */

#define GCI_HEADER 0x40
#define FILE_BODY (GCI_HEADER + PORT_CARD_META_SIZE + PORT_CARD_SLOT_SIZE)
#define SAVE_TIMEOUT 900 /* frames a library slot's save may wait (the disc busy) before it's given up */

enum { ASK_NONE, ASK_SAVE, ASK_LOAD };

static SDL_SpinLock sLock;
static struct {
    int kind;
    char folder[PORT_PSTATE_NAME];
    char name[PORT_PSTATE_NAME];
} sAsk;

static char sStatus[256];
static Uint64 sStatusAt;
static SDL_AtomicInt sChanged;

/* the library slots' exact states: which file's (its id), and when last used */
static struct {
    char id[24];
    unsigned long long used;
} sLib[PORT_SAVE_STATE_LIBRARY_SLOTS];
static unsigned long long sClock;

/* the save or load in flight through a library slot */
static struct {
    int active, load, slot, frames;
    char folder[PORT_PSTATE_NAME], name[PORT_PSTATE_NAME], id[24];
} sWork;
static int sWarpLoads = -1; /* a portable load asked: the file loads count then (portPracticeFileLoads) */
static char sWarpName[PORT_PSTATE_NAME];

/* english: a format in English, shown in the menu language (the log's line in English, as every log's) */
static void say(const char* english, ...) {
    static char sEnglish[sizeof(sStatus)];
    va_list args, again;
    va_start(args, english);
    va_copy(again, args);
    vsnprintf(sStatus, sizeof(sStatus), portTr(english), args);
    vsnprintf(sEnglish, sizeof(sEnglish), english, again);
    va_end(again);
    va_end(args);
    sStatusAt = SDL_GetTicks();
    printf("[pstate] %s\n", sEnglish);
    fflush(stdout);
    portSaveStateNoticeMade(sStatus, sEnglish); /* (over the picture too: the page closes on a load) */
}

const char* portPracticeStatesRefusal(void) {
    if (!portLabOn("practice_states")) {
        return "Practice states: in Labs."; /* (its section hidden too: only a test's call gets this far) */
    }
    if (portReplayActive()) {
        return "Practice states: not in a replay.";
    }
    if (portStateSyncOn() || portStateSyncHostWorld() || portStateSyncSharedBattle()) {
        return "Practice states: not while playing online.";
    }
    return NULL;
}

const char* portPracticeStatesDir(void) {
    static char dir[1024];
    portPracticeGameDir("practice_states");
    snprintf(dir, sizeof(dir), "%s/practice_states/%s", portPracticeUserDir(), PORT_GAME_ID);
    return dir;
}

/* a name or folder as a file name: letters (UTF-8's too), digits, spaces, - _ . ( ); others as _; no leading
   dot or space, no trailing space or dot (Windows), never empty */
static void fileName(const char* in, char* out, size_t size) {
    size_t n = 0;
    const char* p;
    for (p = in; *p != '\0' && n + 1 < size; p++) {
        const unsigned char c = (unsigned char)*p;
        const int ok = c >= 0x80 || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
                       c == ' ' || c == '-' || c == '_' || c == '(' || c == ')' || (c == '.' && n > 0);
        if (n == 0 && c == ' ') {
            continue;
        }
        out[n++] = ok ? (char)c : '_';
    }
    while (n > 0 && (out[n - 1] == ' ' || out[n - 1] == '.')) {
        n--;
    }
    if (n == 0) {
        out[n++] = '_';
    }
    out[n] = '\0';
}

static void pathOf(const char* folder, const char* name, char* out, size_t size, int makeFolder) {
    char f[PORT_PSTATE_NAME], n[PORT_PSTATE_NAME];
    fileName(folder[0] != '\0' ? folder : "General", f, sizeof(f));
    fileName(name, n, sizeof(n));
    snprintf(out, size, "%s/%s", portPracticeStatesDir(), f);
    if (makeFolder) {
        portMkdir(out);
    }
    snprintf(out + strlen(out), size - strlen(out), "/%s.ttydstate", n);
}

static int asked(int kind, const char* folder, const char* name, const char** why) {
    const char* refusal = portPracticeStatesRefusal();
    if (refusal != NULL) {
        *why = refusal;
        return 0;
    }
    if (name == NULL || name[0] == '\0') {
        *why = "Give the state a name first.";
        return 0;
    }
    SDL_LockSpinlock(&sLock);
    sAsk.kind = kind;
    snprintf(sAsk.folder, sizeof(sAsk.folder), "%s", folder != NULL ? folder : "");
    snprintf(sAsk.name, sizeof(sAsk.name), "%s", name);
    SDL_UnlockSpinlock(&sLock);
    *why = NULL;
    return 1;
}

int portPracticeStateSave(const char* folder, const char* name, const char** why) {
    return asked(ASK_SAVE, folder, name, why);
}

int portPracticeStateLoad(const char* folder, const char* name, const char** why) {
    return asked(ASK_LOAD, folder, name, why);
}

const char* portPracticeStateStatus(void) {
    return sStatus[0] != '\0' && SDL_GetTicks() - sStatusAt < 5000 ? sStatus : NULL;
}

unsigned portPracticeStatesChanged(void) {
    return (unsigned)SDL_GetAtomicInt(&sChanged);
}

int portPracticeStateHeld(const char* id) {
    int i, held = 0;
    if (id == NULL || id[0] == '\0') {
        return 0;
    }
    SDL_LockSpinlock(&sLock);
    for (i = 0; i < PORT_SAVE_STATE_LIBRARY_SLOTS; i++) {
        if (strcmp(sLib[i].id, id) == 0 && portSaveStateHas(PORT_SAVE_STATE_LIBRARY + i)) {
            held = 1;
        }
    }
    SDL_UnlockSpinlock(&sLock);
    return held;
}

/* the field with Mario in control, outside a house and any mode's lending: a save now loads as it was (as quick
   resume's own snapshots are taken: resume_aurora.c's safe()) */
static int portableNow(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !seqCheckSeq() && !gp->inBattle && marioChkKey() &&
           marioChkCtrl() && !(psndGetFlag() & PSND_FLAG_MUTE_DOOR_SFX) && !portStateSyncCopyHeld() &&
           !portModeLending() && !portTitleTempFile() && !portExhibitionRoom();
}

/* the file: the save as a GCI (the save warps read it), then the library's lines */
static int writeFile(const char* folder, const char* name, const char* id) {
    static uint8_t body[FILE_BODY];
    char path[1024], lines[1024];
    const int portable = portableNow() && portCardSnapshot(body + GCI_HEADER + PORT_CARD_META_SIZE);
    const char* map = gp != NULL ? gp->currentMapName : "";
    const char* area = portAreaName(map);
    FILE* f;
    memset(body, 0, GCI_HEADER + PORT_CARD_META_SIZE);
    if (!portable) {
        memset(body + GCI_HEADER + PORT_CARD_META_SIZE, 0, PORT_CARD_SLOT_SIZE);
    }
    memcpy(body, PORT_GAME_ID, 6);
    memcpy(body + 0x30, "PCSTATE", 7); /* (inside the card's unused file header: the save warps read past it) */
    snprintf(lines, sizeof(lines),
             PORT_PSTATE_MAGIC "id=%s\nname=%s\nfolder=%s\nmap=%s\narea=%s\nbattle=%d\nportable=%d\ntime=%lld\n"
                               "story=%d\ngame=%s\n",
             id, name, folder, map, area != NULL ? area : "", gp != NULL && gp->inBattle ? 1 : 0, portable,
             (long long)time(NULL), (int)swStoryPeek(), PORT_GAME_ID);
    pathOf(folder, name, path, sizeof(path), 1);
    f = portFileWriteOpen(path, "wb");
    if (f == NULL) {
        return 0;
    }
    fwrite(body, 1, sizeof(body), f);
    fwrite(lines, 1, strlen(lines), f);
    if (!portFileWriteClose(f, path)) {
        return 0;
    }
    SDL_AddAtomicInt(&sChanged, 1);
    return portable ? 1 : 2;
}

/* a line of the file's ("key=") into out; 0 when it has none */
static int fileLine(const char* text, const char* key, char* out, size_t size) {
    const size_t k = strlen(key);
    const char* p = text;
    while (p != NULL && *p != '\0') {
        if (strncmp(p, key, k) == 0 && p[k] == '=') {
            const char* v = p + k + 1;
            const char* e = strchr(v, '\n');
            const size_t n = e != NULL ? (size_t)(e - v) : strlen(v);
            snprintf(out, size, "%.*s", (int)(n < size ? n : size - 1), v);
            return 1;
        }
        p = strchr(p, '\n');
        p = p != NULL ? p + 1 : NULL;
    }
    return 0;
}

static int newestFree(void) {
    int i, best = 0;
    for (i = 0; i < PORT_SAVE_STATE_LIBRARY_SLOTS; i++) {
        if (!portSaveStateHas(PORT_SAVE_STATE_LIBRARY + i)) {
            return i;
        }
        if (sLib[i].used < sLib[best].used) {
            best = i;
        }
    }
    return best; /* the least used one given up */
}

static void startSave(const char* folder, const char* name) {
    char id[24];
    snprintf(id, sizeof(id), "%08llx%08x", (unsigned long long)time(NULL) & 0xFFFFFFFFull,
             (unsigned)(SDL_GetTicksNS() & 0xFFFFFFFFu));
    if (!portSaveStateSupported() || seqGetSeq() == SEQ_GAME_OVER) {
        /* no save states (this build, or now): the portable part alone */
        const int r = portableNow() ? writeFile(folder, name, id) : 0;
        if (r == 1) {
            say("Practice state \"%s\" saved.", name);
        } else {
            say("Practice states: only in the field with Mario free to move here.");
        }
        return;
    }
    sWork.active = 1;
    sWork.load = 0;
    sWork.frames = 0;
    sWork.slot = newestFree();
    snprintf(sWork.folder, sizeof(sWork.folder), "%s", folder);
    snprintf(sWork.name, sizeof(sWork.name), "%s", name);
    snprintf(sWork.id, sizeof(sWork.id), "%s", id);
    portSaveStateRequest(PORT_SAVE_STATE_LIBRARY + sWork.slot, 0);
}

static void startLoad(const char* folder, const char* name) {
    char path[1024], id[24] = "", portable[8] = "", game[16] = "";
    static char text[2048];
    long long size;
    FILE* f;
    size_t n;
    int i;
    pathOf(folder, name, path, sizeof(path), 0);
    size = portFileSize(path);
    f = size >= FILE_BODY ? portFopen(path, "rb") : NULL;
    if (f == NULL) {
        say("Practice state \"%s\" isn't there any more.", name);
        return;
    }
    fseek(f, FILE_BODY, SEEK_SET);
    n = fread(text, 1, sizeof(text) - 1, f);
    fclose(f);
    text[n] = '\0';
    if (strncmp(text, PORT_PSTATE_MAGIC, strlen(PORT_PSTATE_MAGIC)) != 0) {
        say("That isn't a practice state file.");
        return;
    }
    fileLine(text, "id", id, sizeof(id));
    fileLine(text, "portable", portable, sizeof(portable));
    fileLine(text, "game", game, sizeof(game));
    if (strcmp(game, PORT_GAME_ID) != 0) {
        say("That state is of another release of the game (%s).", game);
        return;
    }
    if (portHardcoreActive()) {
        say("Not on a hardcore file");
        return;
    }
    /* the exact state, while this run holds it */
    for (i = 0; i < PORT_SAVE_STATE_LIBRARY_SLOTS; i++) {
        if (id[0] != '\0' && strcmp(sLib[i].id, id) == 0 && portSaveStateHas(PORT_SAVE_STATE_LIBRARY + i)) {
            sWork.active = 1;
            sWork.load = 1;
            sWork.frames = 0;
            sWork.slot = i;
            snprintf(sWork.name, sizeof(sWork.name), "%s", name);
            snprintf(sWork.id, sizeof(sWork.id), "%s", id);
            portSaveStateRequest(PORT_SAVE_STATE_LIBRARY + i, 1);
            return;
        }
    }
    /* else its save, through the save warp (it waits for a battle's end, or a map change) */
    if (strcmp(portable, "1") != 0) {
        say("\"%s\" was saved in a battle or a scene: it loads only in the run that made it.", name);
        return;
    }
    if (gp == NULL || (seqGetSeq() != SEQ_GAME && seqGetSeq() != SEQ_BATTLE && seqGetSeq() != SEQ_TITLE)) {
        say("Practice states: only in the field, a battle or the title.");
        return;
    }
    sWarpLoads = portPracticeFileLoads();
    snprintf(sWarpName, sizeof(sWarpName), "%s", name);
    portWarpRequestSave(path);
    printf("[pstate] load \"%s\": from its save (%s)\n", name, path);
    fflush(stdout);
}

void portPracticeStatesFrame(void) {
    int kind;
    char folder[PORT_PSTATE_NAME], name[PORT_PSTATE_NAME];
    if (sWarpLoads >= 0 && portPracticeFileLoads() > sWarpLoads) {
        /* the save warp loaded it: practice, not a file's own play */
        sWarpLoads = -1;
        portPracticeTaint();
        say("Practice state \"%s\" loaded (from its save).", sWarpName);
    }
    if (sWork.active && ++sWork.frames > SAVE_TIMEOUT) {
        sWork.active = 0; /* (the save state's request was refused: it said why) */
    }
    SDL_LockSpinlock(&sLock);
    kind = sAsk.kind;
    sAsk.kind = ASK_NONE;
    memcpy(folder, sAsk.folder, sizeof(folder));
    memcpy(name, sAsk.name, sizeof(name));
    SDL_UnlockSpinlock(&sLock);
    if (kind == ASK_NONE || sWork.active) {
        if (kind != ASK_NONE) {
            say("Practice states: one at a time.");
        }
        return;
    }
    {
        const char* why = portPracticeStatesRefusal();
        if (why != NULL) {
            say("%s", portTr(why));
            return;
        }
    }
    if (kind == ASK_SAVE) {
        startSave(folder, name);
    } else {
        startLoad(folder, name);
    }
}

void portPracticeStateDone(int libSlot, int load, int ok) {
    if (!sWork.active || sWork.slot != libSlot || sWork.load != load) {
        return;
    }
    sWork.active = 0;
    if (!ok) {
        return; /* (the save state said why) */
    }
    SDL_LockSpinlock(&sLock);
    if (!load) {
        snprintf(sLib[libSlot].id, sizeof(sLib[libSlot].id), "%s", sWork.id);
    }
    sLib[libSlot].used = ++sClock;
    SDL_UnlockSpinlock(&sLock);
    if (load) {
        portPracticeTaint();
        say("Practice state \"%s\" loaded.", sWork.name);
        return;
    }
    switch (writeFile(sWork.folder, sWork.name, sWork.id)) {
    case 1:
        say("Practice state \"%s\" saved.", sWork.name);
        break;
    case 2:
        say("Practice state \"%s\" saved, for this run only (a battle or a scene).", sWork.name);
        break;
    default:
        say("Practice state \"%s\" couldn't be written in the user folder.", sWork.name);
        break;
    }
}
