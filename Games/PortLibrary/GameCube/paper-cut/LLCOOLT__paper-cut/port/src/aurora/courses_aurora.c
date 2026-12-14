/* Time trials (port/include/port/courses.h): the courses, their start by save states, the checkpoints, the
 * medals and the files. Draws nothing: the box, the Start menu's rows and the result are
 * port/settings/features/courses.cpp's. */
#include "port/courses.h"
#include "port/ap_native.h"
#include "port/area_maps.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/playmodes.h"
#include "port/playbill.h"
#include "port/practice_more.h"
#include "port/practice_tools.h"
#include "port/race_room.h"
#include "port/replay.h"
#include "port/results.h"
#include "port/savestate.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "data/item_data.h"
#include "mario/mario_pouch.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include <dolphin/vi.h>

#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Course {
    const char* key;
    const char* name;
    const char* start;  /* the start room (its safe spawn) */
    const char* finish; /* the finish room */
    int story;          /* the story at least this far (the chapter after the one that opens it) */
    unsigned par;       /* frames: the par run's (PROVISIONAL until recorded in real play) */
} Course;

/* Only ever grows at its end (a race room sends a course's index; files keep its key). */
static const Course kCourses[] = {
    {"petal_dash", "Petal Meadows Dash", "hei_00", "nok_00", STORY_STG2_00_BOGGLY_WOODS, 30 * 60},
    {"shhwonk_road", "Shhwonk Road", "nok_01", "hei_07", STORY_STG2_00_BOGGLY_WOODS, 50 * 60},
    {"rogueport_rush", "Rogueport Rush", "gor_00", "gor_04", STORY_STG2_00_BOGGLY_WOODS, 25 * 60},
    {"boggly_run", "Boggly Woods Run", "win_06", "win_03", STORY_STG3_00_WELCOME_TO_GLITZVILLE, 45 * 60},
    {"twilight_trail", "Twilight Trail", "usu_01", "gra_06", STORY_STG5_00_LOGBOOK, 70 * 60},
    {"keelhaul_jungle", "Keelhaul Jungle", "muj_01", "muj_05", STORY_STG6_00_START, 50 * 60},
    {"fahr_loop", "Fahr Outpost Loop", "bom_00", "bom_02", STORY_STG8_00_START, 45 * 60},
    {"sewer_sprint", "Sewer Sprint", "tik_01", "tik_04", STORY_STG8_00_START, 35 * 60},
};
#define COURSES ((int)(sizeof(kCourses) / sizeof(kCourses[0])))

/* --- the routes: the rooms on the way, by the game's own exits --- */

typedef struct Route {
    int ready;
    int count; /* rooms after the start, the finish the last */
    char room[PORT_COURSE_ROOMS][8];
} Route;
static Route sRoutes[COURSES];

static int roomIndex(const char* map) {
    int i;
    for (i = 0; i < portAreaRoomCount; i++) {
        if (strncmp(portAreaRooms[i].map, map, 6) == 0) {
            return i;
        }
    }
    return -1;
}

static const Route* routeOf(int c) {
    Route* r = &sRoutes[c];
    if (!r->ready) {
        const int from = roomIndex(kCourses[c].start), to = roomIndex(kCourses[c].finish);
        int* prev = (int*)malloc(sizeof(int) * (size_t)portAreaRoomCount);
        int* queue = (int*)malloc(sizeof(int) * (size_t)portAreaRoomCount);
        r->ready = 1;
        r->count = 0;
        if (prev != NULL && queue != NULL && from >= 0 && to >= 0) {
            int head = 0, tail = 0, i;
            for (i = 0; i < portAreaRoomCount; i++) {
                prev[i] = -2;
            }
            prev[from] = -1;
            queue[tail++] = from;
            while (head < tail && prev[to] == -2) {
                const int at = queue[head++];
                for (i = 0; i < portAreaExitCount; i++) {
                    const int next = portAreaExits[i].toRoom;
                    if (portAreaExits[i].room == at && next >= 0 && next < portAreaRoomCount && prev[next] == -2) {
                        prev[next] = at;
                        queue[tail++] = next;
                    }
                }
            }
            if (prev[to] != -2) {
                int path[64], n = 0, at = to;
                while (at != from && at >= 0 && n < 64) {
                    path[n++] = at;
                    at = prev[at];
                }
                for (i = n - 1; i >= 0 && r->count < PORT_COURSE_ROOMS; i--) {
                    snprintf(r->room[r->count++], sizeof(r->room[0]), "%.6s", portAreaRooms[path[i]].map);
                }
            }
        }
        free(prev);
        free(queue);
        printf("[course] %s: %d rooms\n", kCourses[c].key, r->count);
        fflush(stdout);
    }
    return r;
}

/* --- the files --- */

typedef struct Record {
    unsigned best; /* 0 none */
    int count;
    unsigned at[PORT_COURSE_ROOMS];
} Record;
static Record sBest[COURSES], sLast[COURSES];
static int sBeaten; /* ghosts beaten in all (a finish ahead of the raced ghost): the Playbill's rank */
static int sRead;

static void filePath(char* out, size_t size) {
    snprintf(out, size, "%s/courses.txt", portSettingsUserPath());
}

static void ghostPath(int c, int last, char* out, size_t size) {
    snprintf(out, size, "%s/course_%s_%s.ghost", portSettingsUserPath(), kCourses[c].key, last ? "last" : "best");
}

static void readRecords(void) {
    char p[1024], line[512];
    FILE* f;
    sRead = 1;
    memset(sBest, 0, sizeof(sBest));
    memset(sLast, 0, sizeof(sLast));
    filePath(p, sizeof(p));
    f = portFopen(p, "r");
    if (f == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        char key[64];
        int c, used = 0;
        const char* at;
        if (line[0] == '#' || sscanf(line, "%63s%n", key, &used) != 1) {
            continue;
        }
        if (strcmp(key, "_beaten") == 0) {
            sBeaten = atoi(line + used);
            continue;
        }
        for (c = 0; c < COURSES; c++) {
            const size_t n = strlen(kCourses[c].key);
            Record* rec = NULL;
            if (strcmp(key, kCourses[c].key) == 0) {
                rec = &sBest[c];
            } else if (strncmp(key, kCourses[c].key, n) == 0 && strcmp(key + n, "_last") == 0) {
                rec = &sLast[c];
            }
            if (rec != NULL) {
                unsigned v;
                int more = 0;
                at = line + used;
                memset(rec, 0, sizeof(*rec));
                if (sscanf(at, "%u%n", &rec->best, &more) == 1) {
                    at += more;
                    while (rec->count < PORT_COURSE_ROOMS && sscanf(at, "%u%n", &v, &more) == 1) {
                        rec->at[rec->count++] = v;
                        at += more;
                    }
                }
                break;
            }
        }
    }
    fclose(f);
}

static void writeRecords(void) {
    char p[1024];
    FILE* f;
    int c, i;
    filePath(p, sizeof(p));
    f = portFileWriteOpen(p, "w");
    if (f == NULL) {
        return;
    }
    fprintf(f, "# Paper Cut's time trials: course, frames, then each checkpoint's frames\n");
    fprintf(f, "_beaten %d\n", sBeaten);
    for (c = 0; c < COURSES; c++) {
        const Record* recs[2] = {&sBest[c], &sLast[c]};
        int k;
        for (k = 0; k < 2; k++) {
            if (recs[k]->best == 0) {
                continue;
            }
            fprintf(f, "%s%s %u", kCourses[c].key, k ? "_last" : "", recs[k]->best);
            for (i = 0; i < recs[k]->count; i++) {
                fprintf(f, " %u", recs[k]->at[i]);
            }
            fprintf(f, "\n");
        }
    }
    portFileWriteClose(f, p);
}

static void records(void) {
    if (!sRead) {
        readRecords();
    }
}

static unsigned char* readGhost(int c, int last, size_t* size) {
    char p[1024];
    FILE* f;
    long n;
    unsigned char* data;
    *size = 0;
    ghostPath(c, last, p, sizeof(p));
    f = portFopen(p, "rb");
    if (f == NULL) {
        return NULL;
    }
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    fseek(f, 0, SEEK_SET);
    data = n > 0 && n < (64l << 20) ? (unsigned char*)malloc((size_t)n) : NULL;
    if (data != NULL && fread(data, 1, (size_t)n, f) != (size_t)n) {
        free(data);
        data = NULL;
    }
    fclose(f);
    *size = data != NULL ? (size_t)n : 0;
    return data;
}

static void writeGhost(int c, int last) {
    char p[1024];
    const size_t n = portGhostCourseBlob(NULL, 0);
    unsigned char* data = n > 0 ? (unsigned char*)malloc(n) : NULL;
    if (data == NULL) {
        return;
    }
    portGhostCourseBlob(data, n);
    ghostPath(c, last, p, sizeof(p));
    portFileWriteAll(p, data, n);
    free(data);
}

/* --- the API: the list --- */

int portCourseCount(void) {
    return COURSES;
}

const char* portCourseKey(int i) {
    return i >= 0 && i < COURSES ? kCourses[i].key : "";
}

const char* portCourseName(int i) {
    return i >= 0 && i < COURSES ? kCourses[i].name : "";
}

int portCourseOpen(int i) {
    if (i < 0 || i >= COURSES || seqGetSeq() != SEQ_GAME || gp == NULL) {
        return 0;
    }
    return swByteGet(GSW_STORY_PROGRESS) >= kCourses[i].story && routeOf(i)->count > 0;
}

int portCourseRoomCount(int i) {
    return i >= 0 && i < COURSES ? routeOf(i)->count : 0;
}

unsigned portCourseParFrames(int i) {
    return i >= 0 && i < COURSES ? kCourses[i].par : 0;
}

unsigned portCourseBest(int i) {
    records();
    return i >= 0 && i < COURSES ? sBest[i].best : 0;
}

int portCourseMedalFor(int i, unsigned frames) {
    const double par = (double)portCourseParFrames(i);
    if (frames == 0 || par <= 0.0) {
        return PORT_MEDAL_NONE;
    }
    if (frames <= par) {
        return PORT_MEDAL_CRYSTAL_STAR;
    }
    if (frames <= par * 1.15) {
        return PORT_MEDAL_SHINE_SPRITE;
    }
    if (frames <= par * 1.4) {
        return PORT_MEDAL_STAR_PIECE;
    }
    return PORT_MEDAL_NONE;
}

int portCourseBestMedal(int i) {
    return portCourseMedalFor(i, portCourseBest(i));
}

const char* portMedalName(int medal) {
    switch (medal) {
    case PORT_MEDAL_STAR_PIECE: return "Star Piece";
    case PORT_MEDAL_SHINE_SPRITE: return "Shine Sprite";
    case PORT_MEDAL_CRYSTAL_STAR: return "Crystal Star";
    default: return "No medal";
    }
}

int portCourseHasGhost(int i, int ghost) {
    char p[1024];
    if (i < 0 || i >= COURSES || ghost == PORT_COURSE_GHOST_NONE) {
        return 0;
    }
    ghostPath(i, ghost == PORT_COURSE_GHOST_LAST, p, sizeof(p));
    return portPathKind(p) == 1;
}

/* --- the run --- */

static struct {
    int state;
    int course;
    int ghost;
    int keepBefore;     /* a course started over another: the before state is the first one's */
    int step;           /* within STARTING: 0 before state, 1 warp asked, 2 warping, 3 settle, 4 start state */
    unsigned seen;      /* the retrace count at the hook's last call (a map change skips it) */
    int changed;        /* STARTING: the warp's map change seen */
    int wait;
    unsigned frames;
    int next;           /* the route's next room */
    char room[8];       /* the room Mario is in */
    int offRoute;
    float sx, sz;       /* where Mario stood at READY */
    Record run;
    Record raced;       /* the raced ghost's checkpoints (best or last) */
    unsigned cpSerial;
    int cpDelta, cpHasDelta;
    unsigned resultSerial;
    PortCourseResult result;
    unsigned raceId;    /* the race room's race this game started a course for */
} S = {PORT_COURSE_OFF, -1};

static int refusal(const char** why) {
    if (!portSaveStateSupported()) {
        *why = "Not here: time trials need save states (not online or in a replay).";
        return 1;
    }
    if (portStateSyncOn() || portReplayActive()) {
        *why = "Not during online play or a replay.";
        return 1;
    }
    if (portHardcoreActive()) {
        *why = "Not on a hardcore file.";
        return 1;
    }
    if (portApSessionOn()) {
        /* (its end puts the start's state back: the server keeps what was sent and received meanwhile) */
        *why = "Not in an Archipelago game: items sent and received can't go back.";
        return 1;
    }
    if (seqGetSeq() != SEQ_GAME || gp == NULL || gp->inBattle) {
        *why = "Start a time trial in the field, with a file loaded.";
        return 1;
    }
    if (portPracticeModeRefusal() != NULL || portChapterActive() || portGhostRacing()) {
        *why = "Not while a mode or a race runs.";
        return 1;
    }
    return 0;
}

static void say(const char* what) {
    printf("[course] %s: %s\n", S.course >= 0 ? kCourses[S.course].key : "-", what);
    fflush(stdout);
}

int portCourseStart(int i, int ghost, const char** why) {
    *why = NULL;
    if (i < 0 || i >= COURSES) {
        *why = "No such course.";
        return 0;
    }
    if (S.state != PORT_COURSE_OFF && S.state != PORT_COURSE_READY && S.state != PORT_COURSE_RUNNING &&
        S.state != PORT_COURSE_FINISHED) {
        *why = "Wait a moment: the course is still setting up.";
        return 0;
    }
    if (S.state == PORT_COURSE_OFF && refusal(why)) {
        return 0;
    }
    if (!portCourseOpen(i)) {
        *why = "This course opens later in the story.";
        return 0;
    }
    records();
    S.keepBefore = S.state != PORT_COURSE_OFF;
    if (S.keepBefore) {
        portGhostCourseEnd();
    }
    S.course = i;
    S.ghost = ghost >= 0 && ghost < PORT_COURSE_GHOSTS ? ghost : PORT_COURSE_GHOST_BEST;
    S.state = PORT_COURSE_STARTING;
    S.step = S.keepBefore ? 1 : 0;
    S.wait = 0;
    say(S.keepBefore ? "start (over another)" : "start");
    return 1;
}

int portCourseRestart(const char** why) {
    *why = NULL;
    if (S.state != PORT_COURSE_READY && S.state != PORT_COURSE_RUNNING && S.state != PORT_COURSE_FINISHED) {
        *why = "No time trial to start again.";
        return 0;
    }
    if (!portSaveStateHas(PORT_SAVE_STATE_COURSE_START)) {
        *why = "The course's start wasn't kept.";
        return 0;
    }
    portGhostCourseEnd();
    S.state = PORT_COURSE_RESTARTING; /* (the load once the menu or the results are closed: freeInField) */
    S.wait = 0;
    say("try again");
    return 1;
}

int portCourseLeave(const char** why) {
    *why = NULL;
    if (S.state == PORT_COURSE_OFF) {
        *why = "No time trial runs.";
        return 0;
    }
    portGhostCourseEnd();
    if (portSaveStateHas(PORT_SAVE_STATE_COURSE_BEFORE)) {
        S.state = PORT_COURSE_LEAVING; /* (loaded once the menu is closed) */
    } else {
        S.state = PORT_COURSE_OFF;
    }
    S.wait = 0;
    say("leave");
    return 1;
}

int portCourseState(void) {
    return S.state;
}

int portCourseActive(void) {
    return S.state != PORT_COURSE_OFF ? S.course : -1;
}

int portCourseGhost(void) {
    return S.ghost;
}

unsigned portCourseFrames(void) {
    return S.state == PORT_COURSE_RUNNING || S.state == PORT_COURSE_FINISHED ? S.frames : 0;
}

unsigned portCourseCheckpoint(int* index, int* count, int* delta, int* hasDelta) {
    *index = S.run.count;
    *count = S.course >= 0 ? routeOf(S.course)->count : 0;
    *delta = S.cpDelta;
    *hasDelta = S.cpHasDelta;
    return S.cpSerial;
}

int portCourseOffRoute(void) {
    return S.state == PORT_COURSE_RUNNING && S.offRoute;
}

unsigned portCourseResult(PortCourseResult* out) {
    if (out != NULL) {
        *out = S.result;
    }
    return S.resultSerial;
}

/* Mario free in the field: no menu, scene or message up (a state taken or put back only then: the Start
 * menu's own state is partly the port's, outside the save state) */
static int freeInField(void) {
    return seqGetSeq() == SEQ_GAME && gp != NULL && !gp->inBattle && !seqCheckSeq() && marioStGetSystemLevel() == 0;
}

/* the run begins (READY, or again after Try again) */
static void ready(void) {
    const MarioWork* mw = marioGetPtr();
    S.state = PORT_COURSE_READY;
    S.frames = 0;
    S.next = 0;
    S.offRoute = 0;
    memset(&S.run, 0, sizeof(S.run));
    S.raced = S.ghost == PORT_COURSE_GHOST_LAST ? sLast[S.course] : sBest[S.course];
    S.cpSerial++;
    S.cpHasDelta = 0;
    S.cpDelta = 0;
    snprintf(S.room, sizeof(S.room), "%.6s", gp->currentMapName);
    S.sx = mw->position.x;
    S.sz = mw->position.z;
    say("ready");
}

static void go(void) {
    size_t size = 0;
    unsigned char* ghost = NULL;
    if (S.ghost != PORT_COURSE_GHOST_NONE) {
        ghost = readGhost(S.course, S.ghost == PORT_COURSE_GHOST_LAST, &size);
    }
    portGhostCourseBegin(ghost, size, S.ghost == PORT_COURSE_GHOST_LAST ? PORT_GHOST_PENCIL : PORT_GHOST_INK);
    free(ghost);
    S.state = PORT_COURSE_RUNNING;
    S.frames = 0;
    say(size > 0 ? "go (a ghost raced)" : "go");
}

/* the Playbill (port/include/port/playbill.h): a finish played; a new best; a ghost beaten (ranks at 1, 3, 10
 * and 25 beaten); a race room's course won (the first runner home: rank 5) */
static void playbill(const PortCourseResult* r) {
    portModePlayed(PB_RACES);
    if (r->newBest && r->before != 0) {
        portModeGoal(PB_RACES, "best");
    }
    if (r->hasDelta && r->checkpoints > 0 && r->delta[r->checkpoints - 1] < 0) {
        static const int kAt[] = {1, 3, 10, 25};
        int i;
        sBeaten++;
        writeRecords();
        portModeGoal(PB_RACES, "ghost");
        for (i = 3; i >= 0; i--) {
            if (sBeaten >= kAt[i]) {
                portModeRank(PB_RACES, i + 1);
                break;
            }
        }
    }
    if (portRaceRunning() && portRaceCourse() == r->course) {
        PortRaceRunner list[PORT_RACE_RUNNERS];
        const int n = portRaceRunners(list, PORT_RACE_RUNNERS);
        int i, first = n > 1;
        for (i = 0; i < n; i++) {
            first &= list[i].me || !list[i].finished;
        }
        portModeGoal(PB_RACES, "room");
        if (first) {
            portModeRank(PB_RACES, 5);
            printf("[course] the race room's course won\n");
        }
    }
}

/* the shared results screen's keys (port/include/port/results.h): the game frame after it closes */
static int resultAct(unsigned action) {
    const char* why = NULL;
    if (action == PORT_RESULTS_RETRY) {
        portCourseRestart(&why);
        return 1;
    }
    if (action == PORT_RESULTS_NEXT) {
        /* the next course this file has opened (after the one just run), the same ghost choice */
        int i;
        for (i = 1; i <= COURSES; i++) {
            const int next = (S.course + i) % COURSES;
            if (portCourseOpen(next)) {
                portCourseStart(next, S.ghost, &why);
                break;
            }
        }
        return 1;
    }
    /* Leave and the Modes hub: the trial is over, the game as it was before it (the kit opens the hub) */
    portCourseLeave(&why);
    return action == PORT_RESULTS_MODES ? 0 : 1;
}

static unsigned long long msOf(unsigned frames) {
    return (unsigned long long)frames * 1000ull / 60ull;
}

static void showResult(const PortCourseResult* r) {
    static const int kMedalItem[] = {0, ITEM_STAR_PIECE, ITEM_SHINE_SPRITE, ITEM_CRYSTAL_STAR};
    char key[64], text[128];
    const unsigned long long cs = (unsigned long long)kCourses[r->course].par * 100 / 60;
    int i;
    snprintf(key, sizeof(key), "race.%s", kCourses[r->course].key);
    portResultsBegin(key, kCourses[r->course].name, PORT_RESULTS_WON, 0);
    portResultsSubtitle(S.ghost == PORT_COURSE_GHOST_NONE   ? "No ghost"
                        : S.ghost == PORT_COURSE_GHOST_LAST ? "Against your last run"
                                                            : "Against your best");
    portResultsTime(msOf(r->frames), r->before != 0 ? msOf(r->before) : PORT_RESULTS_AUTO);
    for (i = 0; i < r->checkpoints; i++) {
        const unsigned segment = r->at[i] - (i > 0 ? r->at[i - 1] : 0);
        if (i == r->checkpoints - 1) {
            snprintf(text, sizeof(text), "%s", portTr("Finish"));
        } else {
            snprintf(text, sizeof(text), portTr("Checkpoint %d"), i + 1);
        }
        portResultsSplit(text, msOf(segment), 1);
        if (r->hasDelta) {
            snprintf(text, sizeof(text), portTr("%+.2f s against the ghost"), r->delta[i] / 60.0);
            portResultsSplitNote(text);
        }
    }
    if (r->medal != PORT_MEDAL_NONE) {
        portResultsReward(itemDataTable[kMedalItem[r->medal]].icon_id, portMedalName(r->medal));
    }
    snprintf(text, sizeof(text), "%llu:%02llu.%02llu", cs / 6000, cs / 100 % 60, cs % 100);
    portResultsStat("Par", text);
    portResultsActions(PORT_RESULTS_RETRY | PORT_RESULTS_NEXT | PORT_RESULTS_MODES | PORT_RESULTS_LEAVE, resultAct);
    portResultsRetryLabel("Try again");
    portResultsNextLabel("Next course");
    portResultsShow(PORT_RESULTS_IN_FIELD);
}

static void finish(void) {
    const int c = S.course;
    PortCourseResult* r = &S.result;
    int i;
    memset(r, 0, sizeof(*r));
    r->course = c;
    r->frames = S.frames;
    r->medal = portCourseMedalFor(c, S.frames);
    r->before = sBest[c].best;
    r->newBest = sBest[c].best == 0 || S.frames < sBest[c].best;
    r->checkpoints = S.run.count;
    r->hasDelta = S.raced.best != 0 && S.raced.count == S.run.count;
    for (i = 0; i < S.run.count; i++) {
        r->at[i] = S.run.at[i];
        r->delta[i] = r->hasDelta ? (int)S.run.at[i] - (int)S.raced.at[i] : 0;
    }
    S.run.best = S.frames;
    sLast[c] = S.run;
    writeGhost(c, 1);
    if (r->newBest) {
        sBest[c] = S.run;
        writeGhost(c, 0);
    }
    writeRecords();
    portGhostCourseEnd();
    S.state = PORT_COURSE_FINISHED;
    S.resultSerial++;
    playbill(r);
    showResult(r);
    if (portRaceRunning() && portRaceCourse() == c) {
        portRaceCourseSplit(S.run.count, S.frames, 1);
    }
    printf("[course] %s: finished in %u frames (%.2f s), %s%s\n", kCourses[c].key, S.frames, S.frames / 60.0,
           portMedalName(r->medal), r->newBest ? ", a new best" : "");
    fflush(stdout);
}

static void roomEntered(const char* room) {
    const Route* route = routeOf(S.course);
    int i, onRoute = 0;
    if (S.next < route->count && strcmp(room, route->room[S.next]) == 0) {
        S.run.at[S.run.count++] = S.frames;
        S.cpHasDelta = S.raced.best != 0 && S.raced.count >= S.run.count;
        S.cpDelta = S.cpHasDelta ? (int)S.frames - (int)S.raced.at[S.run.count - 1] : 0;
        S.cpSerial++;
        S.next++;
        S.offRoute = 0;
        printf("[course] checkpoint %d/%d: %s at %u%s\n", S.run.count, route->count, room, S.frames,
               S.cpHasDelta ? (S.cpDelta <= 0 ? " (ahead)" : " (behind)") : "");
        fflush(stdout);
        if (S.next == route->count) {
            finish();
        } else if (portRaceRunning() && portRaceCourse() == S.course) {
            portRaceCourseSplit(S.run.count, S.frames, 0);
        }
        return;
    }
    if (strncmp(room, kCourses[S.course].start, 6) == 0) {
        onRoute = 1;
    }
    for (i = 0; i < S.next; i++) {
        onRoute |= strcmp(room, route->room[i]) == 0;
    }
    S.offRoute = !onRoute;
    if (S.offRoute) {
        say("off the course");
    }
}

/* $TTYD_COURSE_TEST / _EXIT */
static void testFrame(void) {
    static int sAsked;
    static int sExitIn = -1;
    const char* t = getenv("TTYD_COURSE_TEST");
    if (t != NULL && !sAsked && seqGetSeq() == SEQ_GAME && gp != NULL && !gp->inBattle && !seqCheckSeq()) {
        char key[64];
        int c, ghost = 0;
        const char* colon = strchr(t, ':');
        snprintf(key, sizeof(key), "%.*s", colon != NULL ? (int)(colon - t) : (int)strlen(t), t);
        if (colon != NULL) {
            ghost = atoi(colon + 1);
        }
        for (c = 0; c < COURSES; c++) {
            if (strcmp(kCourses[c].key, key) == 0) {
                const char* why = NULL;
                sAsked = portCourseStart(c, ghost, &why);
                if (!sAsked && why != NULL) {
                    static const char* sSaid;
                    if (why != sSaid) {
                        printf("[course] test not started: %s\n", why);
                        fflush(stdout);
                    }
                    sSaid = why;
                }
            }
        }
    }
    if (S.state == PORT_COURSE_FINISHED && sExitIn < 0 && getenv("TTYD_COURSE_TEST_EXIT") != NULL) {
        sExitIn = atoi(getenv("TTYD_COURSE_TEST_EXIT"));
    }
    if (sExitIn >= 0 && sExitIn-- == 0) {
        printf("[course] test: done\n");
        fflush(stdout);
        exit(0);
    }
}

/* a race room's race on a course: every runner's game starts it */
static void raceRoomFrame(void) {
    const int c = portRaceCourse();
    if (!portRaceRunning() || c < 0 || c >= COURSES || portRaceId() == S.raceId) {
        return;
    }
    if (seqGetSeq() != SEQ_GAME || gp == NULL || gp->inBattle || seqCheckSeq()) {
        return; /* (in the field first) */
    }
    {
        const char* why = NULL;
        S.raceId = portRaceId();
        if (!portCourseStart(c, S.ghost >= 0 ? S.ghost : PORT_COURSE_GHOST_BEST, &why)) {
            printf("[course] the race room's course can't start here: %s\n", why != NULL ? why : "?");
            fflush(stdout);
        }
    }
}

static char sWarpFrom[8]; /* the room the course's warp left (step 1): the map change seen by its name too */

void portCourseFrame(void) {
    const unsigned now = VIGetRetraceCount();
    const int gap = now - S.seen > 3;
    S.seen = now;
    testFrame();
    raceRoomFrame();
    switch (S.state) {
    case PORT_COURSE_STARTING:
        if (S.step == 0) {
            if (S.wait == 0) {
                if (!freeInField()) {
                    break; /* (the Start menu closed first: the state kept is the field's, no menu in it) */
                }
                portSaveStateRequest(PORT_SAVE_STATE_COURSE_BEFORE, 0);
                S.wait = 1;
            } else if (!portSaveStatePending()) {
                if (!portSaveStateLastDone()) {
                    say("the game as it was couldn't be kept: not started");
                    S.state = PORT_COURSE_OFF;
                    return;
                }
                S.step = 1;
                S.wait = 0;
            }
        } else if (S.step == 1) {
            if (seqGetSeq() == SEQ_GAME && gp != NULL && !gp->inBattle && !seqCheckSeq() &&
                marioStGetSystemLevel() == 0) {
                const char* ways[1];
                const char* map = kCourses[S.course].start;
                snprintf(sWarpFrom, sizeof(sWarpFrom), "%.6s", gp->currentMapName);
                printf("[course] %s: warp to %s\n", kCourses[S.course].key, map);
                fflush(stdout);
                marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
                seqSetSeq(SEQ_MAP_CHANGE, map, portRoomWarpEntrances(map, ways, 1) > 0 ? ways[0] : NULL);
                S.step = 2;
                S.changed = 0;
                S.wait = 0;
            }
        } else if (S.step == 2) {
            /* (this hook runs in the field only: the first frame back is the start room's. The change is seen by a
               gap in the hook's frames, or by the room's name when the warp left another room: a fast run's load
               can leave no gap of more than 3 frames) */
            S.changed |= gap || (gp != NULL && strncmp(gp->currentMapName, sWarpFrom, 6) != 0);
            if (S.changed && seqGetSeq() == SEQ_GAME && gp != NULL &&
                strncmp(gp->currentMapName, kCourses[S.course].start, 6) == 0) {
                S.step = 3;
                S.wait = 0;
            }
        } else if (S.step == 3) {
            /* past the entrance's walk in, Mario free */
            if (!seqCheckSeq() && marioStGetSystemLevel() == 0 && ++S.wait >= 30) {
                portSaveStateRequest(PORT_SAVE_STATE_COURSE_START, 0);
                S.step = 4;
                S.wait = 0;
            }
        } else if (S.step == 4 && !portSaveStatePending()) {
            if (!portSaveStateLastDone()) {
                say("the course's start couldn't be kept: Try again won't work");
            }
            ready();
        }
        break;
    case PORT_COURSE_RESTARTING:
        if (S.wait == 0) {
            if (freeInField()) {
                portSaveStateRequest(PORT_SAVE_STATE_COURSE_START, 1);
                S.wait = 1;
            }
        } else if (!portSaveStatePending()) {
            ready();
        }
        break;
    case PORT_COURSE_LEAVING:
        if (S.wait == 0) {
            if (freeInField()) {
                portSaveStateRequest(PORT_SAVE_STATE_COURSE_BEFORE, 1);
                S.wait = 1;
            }
        } else if (!portSaveStatePending()) {
            say(portSaveStateLastDone() ? "left: the game as it was" : "left (the game as it was couldn't be put back)");
            S.state = PORT_COURSE_OFF;
            S.course = -1;
        }
        break;
    case PORT_COURSE_READY: {
        const MarioWork* mw = marioGetPtr();
        const float dx = mw->position.x - S.sx, dz = mw->position.z - S.sz;
        if (dx * dx + dz * dz > 4.0f || strncmp(gp->currentMapName, S.room, 6) != 0) {
            go();
        }
        break;
    }
    case PORT_COURSE_RUNNING:
        if (gp == NULL || seqGetSeq() != SEQ_GAME) {
            break;
        }
        S.frames++;
        if (strncmp(gp->currentMapName, S.room, 6) != 0) {
            snprintf(S.room, sizeof(S.room), "%.6s", gp->currentMapName);
            roomEntered(S.room);
        }
        break;
    default:
        break;
    }
}
