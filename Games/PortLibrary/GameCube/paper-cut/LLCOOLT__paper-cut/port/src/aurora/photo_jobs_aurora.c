/* Photo assignments (port/include/port/side_jobs.h; the setting "photo_jobs", Experimental). A reporter (the
 * game's own reporter, c_report) stands in Rogueport's plaza from chapter 1 on and hands out photo jobs one at a
 * time; each job's subject is people the game keeps where the file can go back to them from its story point on.
 * A picture taken (photo mode's or a screenshot: shot_aurora.c calls portPhotoJobShot as it is read back) counts
 * the game's people in it: on screen, drawn, within the camera's reach and of the job's model; enough of them
 * (and in the job's area, when it names one) is the job shot. The reporter pays for it and runs it with Mario's
 * byline. The job taken and each one's shot and paid marks are the file's own (PORT_SJ_PHOTO_JOB,
 * PORT_SJF_PHOTO_*). */
#include "port/side_jobs.h"
#include "side_jobs_int.h"
#include "port/achievements.h"
#include "port/discover.h"
#include "port/world_npc_clear.h"
#include "driver/camdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_cmd.h"
#include "evt/evt_msg.h"
#include "evt/evt_npc.h"
#include "evt/evt_story.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "wide_x.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#define KEY "photo_jobs"
#define REPORTER "pc_sj_reporter"
#define REPORTER_TRIBE "\x83\x8A\x83\x7C\x81\x5B\x83\x5E\x81\x5B" /* リポーター, the game's reporter */
#define REACH 1100.0f /* a subject farther from the camera is too small to count */
#define ALL_PAY 100

typedef struct Job {
    const char* title; /* English: the job as the reporter says it */
    const char* model; /* the subjects' model (its name's start: c_kuribo is every Goomba's) */
    int count;         /* at least this many in the picture */
    const char* area;  /* in this area ("hei"), or NULL anywhere */
    int story;         /* offered from this story point */
    int pay;
} Job;

static const Job kJobs[] = {
    {"Toads in the plaza: three of them, in Rogueport's plaza.", "c_kinopi", 3, "gor", STORY_STG1_00_PETAL_MEADOWS, 20},
    {"Professor Frankly, at home among his books.", "c_kuri_h", 1, NULL, STORY_STG1_00_PETAL_MEADOWS, 20},
    {"Merluvlee, the fortune teller under the town.", "c_uranai", 1, NULL, STORY_STG1_00_PETAL_MEADOWS, 20},
    {"Goombas in the wild: two of them, in Petal Meadows.", "c_kuribo", 2, "hei", STORY_STG1_00_PETAL_MEADOWS, 25},
    {"The Koopas of Petalburg: two in one shot.", "c_noko", 2, "nok", STORY_STG1_00_PETAL_MEADOWS, 25},
    {"Punies of the Great Tree: four in one shot.", "c_puni", 4, NULL, STORY_STG2_END_TO_GLITZVILLE, 35},
    {"Don Pianta himself. Careful!", "c_m_boss", 1, NULL, STORY_STG2_END_TO_GLITZVILLE, 30},
    {"The people of Twilight Town: two in one shot.", "c_f_", 2, "usu", STORY_STG4_END_OFF_TO_THE_KEYS, 30},
    {"Three Boos in one shot, in Creepy Steeple.", "c_teresa", 3, "jin", STORY_STG4_END_OFF_TO_THE_KEYS, 40},
    {"The Bob-ombs of Fahr Outpost: two in one shot.", "c_hito_b", 2, "bom", STORY_STG7_00_START, 40},
};
#define JOBS ((int)(sizeof(kJobs) / sizeof(kJobs[0])))
_Static_assert(JOBS <= 16, "the job flags (PORT_SJF_PHOTO_SHOT, PORT_SJF_PHOTO_PAID: 16 each)");

static int paid(int j) {
    return swGet(PORT_SJF_PHOTO_PAID + j) != 0;
}

static int shot(int j) {
    return swGet(PORT_SJF_PHOTO_SHOT + j) != 0;
}

static int paidCount(void) {
    int j, n = 0;
    for (j = 0; j < JOBS; j++) {
        n += paid(j);
    }
    return n;
}

/* the job taken, or -1 */
static int current(void) {
    const int j = swByteGet(PORT_SJ_PHOTO_JOB) - 1;
    return j >= 0 && j < JOBS && !paid(j) ? j : -1;
}

/* the next job open after from (not paid, its story point reached), or -1 */
static int nextJob(int from) {
    const int story = swByteGet(0);
    int i;
    for (i = 1; i <= JOBS; i++) {
        const int j = (from + i + JOBS) % JOBS;
        if (!paid(j) && story >= kJobs[j].story) {
            return j;
        }
    }
    return -1;
}

/* --- the picture ---------------------------------------------------------------------------------------------- */

/* pos is in the picture and within reach of the 3D camera */
static int inPicture(const CameraEntry* camera, const Vec* pos) {
    float v[3], clip[4], dx, dy, dz;
    const float p[3] = {pos->x, pos->y + 20.0f, pos->z}; /* (its middle, not its feet) */
    int i;
    for (i = 0; i < 3; i++) {
        v[i] = camera->view[i][0] * p[0] + camera->view[i][1] * p[1] + camera->view[i][2] * p[2] + camera->view[i][3];
    }
    for (i = 0; i < 4; i++) {
        clip[i] = camera->projection[i][0] * v[0] + camera->projection[i][1] * v[1] + camera->projection[i][2] * v[2] +
                  camera->projection[i][3];
    }
    if (camera->projType != GX_PERSPECTIVE) {
        clip[3] = 1.0f;
    }
    if (clip[3] <= 0.001f) {
        return 0;
    }
    if (fabsf(clip[0] / clip[3] * 304.0f) > 304.0f * portWidescreenEdgeScale() - 8.0f ||
        fabsf(clip[1] / clip[3] * 240.0f) > 232.0f) {
        return 0;
    }
    dx = p[0] - camera->cameraPos.x;
    dy = p[1] - camera->cameraPos.y;
    dz = p[2] - camera->cameraPos.z;
    return dx * dx + dy * dy + dz * dz < REACH * REACH;
}

void portPhotoJobShot(void) {
    const int j = current();
    const CameraEntry* camera = camGetPtr(CAMERA_3D);
    NpcWork* work;
    int i, n = 0;
    if (j < 0 || !portSideJobOn(KEY) || shot(j) || gp->inBattle || camera == NULL || (work = npcGetWorkPtr()) == NULL) {
        return;
    }
    if (kJobs[j].area != NULL && strncmp(gp->currentMapName, kJobs[j].area, strlen(kJobs[j].area)) != 0) {
        printf("[photo jobs] a picture in %s: not the job's area\n", gp->currentMapName);
        fflush(stdout);
        return;
    }
    for (i = 0; i < work->total; i++) {
        const NpcEntry* e = &work->entries[i];
        if ((e->flags & (NPC_FLAG_USED | NPC_FLAG_ACTIVE)) != (NPC_FLAG_USED | NPC_FLAG_ACTIVE) ||
            (e->flags & (NPC_FLAG_HIDDEN | NPC_FLAG_NO_DISPLAY)) != 0 || e->tribe == NULL ||
            e->tribe->modelName == NULL || portWorldNpcIsOurs(e->description) ||
            strncmp(e->tribe->modelName, kJobs[j].model, strlen(kJobs[j].model)) != 0) {
            continue;
        }
        n += inPicture(camera, &e->position);
    }
    printf("[photo jobs] a picture for job %d: %d of %d in it\n", j, n, kJobs[j].count);
    fflush(stdout);
    if (n >= kJobs[j].count) {
        swSet(PORT_SJF_PHOTO_SHOT + j);
        sjNotice(sjTr("Photo assignment: got it! Show the reporter in Rogueport's plaza."));
    }
}

/* --- the reporter ---------------------------------------------------------------------------------------------- */

/* out: 0 no job left (all paid), 1 a job told (the choice to take another follows), 2 a job paid; pc_pj_text set */
USER_FUNC(evt_pj_talk) {
    char text[700], line[300];
    int j = current();
    (void)isFirstCall;
    portDiscoverUsed("photo_jobs");
    if (j >= 0 && shot(j)) {
        swSet(PORT_SJF_PHOTO_PAID + j);
        swByteSet(PORT_SJ_PHOTO_JOB, 0);
        pouchAddCoin(kJobs[j].pay);
        portAchievementCounterAdd("photo_jobs", 1);
        snprintf(text, sizeof(text), sjTr("What a shot! It's going on the front page, with your byline. Here's %d coins."),
                 kJobs[j].pay);
        if (paidCount() == JOBS) {
            pouchAddCoin(ALL_PAY);
            snprintf(line, sizeof(line), "<p>%s", sjTr("That's every job I had! Take 100 coins more: you're the best photographer in Rogueport."));
            snprintf(text + strlen(text), sizeof(text) - strlen(text), "%s", line);
        } else {
            snprintf(line, sizeof(line), sjTr("Bylines so far: %d of %d. Come back for the next job!"), paidCount(), JOBS);
            snprintf(text + strlen(text), sizeof(text) - strlen(text), "<p>%s", line);
        }
        sjSay("pc_pj_text", text, "<k>");
        printf("[photo jobs] job %d paid: %d coins\n", j, kJobs[j].pay);
        fflush(stdout);
        evtSetValue(event, event->args[0], 2);
        return EVT_RETURN_DONE;
    }
    if (j < 0) {
        j = nextJob(-1);
        if (j < 0) {
            sjSay("pc_pj_text",
                  paidCount() == JOBS ? sjTr("The best photographer in Rogueport! Every front page this season was yours.")
                                      : sjTr("No jobs for now. Come back once you've seen more of the world!"),
                  "<k>");
            evtSetValue(event, event->args[0], 0);
            return EVT_RETURN_DONE;
        }
        swByteSet(PORT_SJ_PHOTO_JOB, j + 1);
    }
    snprintf(text, sizeof(text), "%s<p>%s", sjTr("Got a camera? I need a picture for the paper:"), sjTr(kJobs[j].title));
    snprintf(line, sizeof(line), sjTr("Photo mode or a screenshot, with them in the shot. It pays %d coins."), kJobs[j].pay);
    snprintf(text + strlen(text), sizeof(text) - strlen(text), "<p>%s", line);
    sjSay("pc_pj_text", text, "<o>");
    evtSetValue(event, event->args[0], 1);
    return EVT_RETURN_DONE;
}

/* "A different job": the next open one */
USER_FUNC(evt_pj_other) {
    const int j = nextJob(current());
    (void)isFirstCall;
    if (j >= 0) {
        swByteSet(PORT_SJ_PHOTO_JOB, j + 1);
    }
    evtSetValue(event, event->args[0], j >= 0 && j != current() ? 1 : 0);
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(reporter_talk)
    CALL(evt_pj_talk, LW(0))
    CALL(evt_msg_print, 0, STRING("pc_pj_text"), 0, STRING(REPORTER))
    IF_INT_EQUAL(LW(0), 1)
        CALL(evt_msg_select, 0, STRING("pc_pj_sel"))
        CALL(evt_msg_continue)
        IF_INT_EQUAL(LW(0), 1)
            CALL(evt_pj_other, LW(1))
            CALL(evt_pj_talk, LW(0))
            CALL(evt_msg_print, 0, STRING("pc_pj_text"), 0, STRING(REPORTER))
            IF_INT_EQUAL(LW(0), 1)
                CALL(evt_msg_select, 0, STRING("pc_pj_sel2"))
                CALL(evt_msg_continue)
            END_IF
        END_IF
    END_IF
    RETURN
EVT_END()

static NpcSetupInfo sReporterSetup[] = {
    {REPORTER, NPC_FLAG_SHADOW_NO_COLLISION | NPC_FLAG_TALK_ANIM, 0, NULL, NULL, reporter_talk},
    {NULL},
};

/* LW(0) the name, LW(1) the model, LW(2) the tribe, LW(3)-LW(5) the place, LW(6) the setup, LW(7) the animation */
static EVT_BEGIN(reporter_spawn)
    CALL(evt_npc_entry, LW(0), LW(1))
    CALL(evt_npc_set_tribe, LW(0), LW(2))
    CALL(evt_npc_set_position, LW(0), LW(3), LW(4), LW(5))
    CALL(evt_npc_setup, LW(6))
    CALL(evt_npc_set_anim, LW(0), LW(7))
    RETURN
EVT_END()

/* the plaza's spots, the first clear one taken: east of the gallows (the stagehand west of it), then by the harbour
 * steps' east side, both off the walks from the
 * harbour and between the side streets (the first was the newsletter's editor's own, 200 0 160: with both on they
 * stood in one another, placement rows place_gor_01) */
static const int kSpots[][3] = {{120, 0, 330}, {250, 0, 480}};

void portPhotoJobsFrame(void) {
    static char sMap[16];
    static int sAsked, sWas;
    const int on = portSideJobOn(KEY) && swByteGet(0) >= STORY_STG1_00_PETAL_MEADOWS;
    NpcEntry* npc;
    int i;
    if (on && swByteGet(0) >= STORY_STG1_00_PETAL_MEADOWS) {
        static unsigned sTick;
        if ((++sTick % 300) == 0) {
            portDiscoverReady("photo_jobs");
        }
    }
    if (gp->inBattle || seqCheckSeq() || marioStGetSystemLevel() != 0) {
        return;
    }
    if (strncmp(sMap, gp->currentMapName, sizeof(sMap)) != 0) {
        snprintf(sMap, sizeof(sMap), "%s", gp->currentMapName);
        sAsked = 0;
    }
    if (strcmp(sMap, "gor_01") != 0) {
        return;
    }
    if (sAsked && on != sWas) {
        /* the setting turned in the room: taken away (once Mario is free), or set now */
        if (!marioChkCtrl()) {
            return;
        }
        if (!on && (npc = npcNameToPtr_NoAssert(REPORTER)) != NULL) {
            npcDeleteGroup(npc);
            printf("[photo jobs] the reporter taken away\n");
            fflush(stdout);
        }
        sAsked = 0;
    }
    if (sAsked) {
        return;
    }
    sAsked = 1;
    sWas = on;
    if (!on || npcNameToPtr_NoAssert(REPORTER) != NULL) {
        return;
    }
    for (i = 0; i < (int)(sizeof(kSpots) / sizeof(kSpots[0])); i++) {
        char what[64];
        float dist = 0.0f;
        EventEntry* e;
        if (portWorldSpotBlocks((float)kSpots[i][0], (float)kSpots[i][1], (float)kSpots[i][2], REPORTER, what,
                                sizeof(what), &dist)) {
            printf("[photo jobs] spot %d %d %d: %s %.0f away\n", kSpots[i][0], kSpots[i][1], kSpots[i][2], what, dist);
            continue;
        }
        e = evtEntry(reporter_spawn, 10, 0);
        if (e != NULL) {
            e->lwData[0] = (EvtWord)REPORTER;
            e->lwData[1] = (EvtWord) "c_report";
            e->lwData[2] = (EvtWord)REPORTER_TRIBE;
            e->lwData[3] = kSpots[i][0];
            e->lwData[4] = kSpots[i][1];
            e->lwData[5] = kSpots[i][2];
            e->lwData[6] = (EvtWord)sReporterSetup;
            e->lwData[7] = (EvtWord) "S_1";
            printf("[photo jobs] the reporter set in gor_01 at %d %d %d\n", kSpots[i][0], kSpots[i][1], kSpots[i][2]);
        }
        break;
    }
    fflush(stdout);
}

const PortPgText kPhotoTexts[] = {
    {"pc_pj_text", "Got a camera?<k>", 1},
    {"pc_pj_sel", "I'm on it|A different job", 2},
    {"pc_pj_sel2", "I'm on it|Later", 2},
};
const int kPhotoTextCount = (int)(sizeof(kPhotoTexts) / sizeof(kPhotoTexts[0]));
