/* The trophy shelf (Lab "trophy_shelf"; port/include/port/postgame.h): on a visit to Mario's house (the
 * Special places, port/include/port/special_places.h), what the player has earned stands along the house's
 * shelf, each trophy one of the game's own item models: the Paper Cut records' (achievements_pc.c's earned
 * achievements, with the date each was earned; the modes' bests: the Paper Tower, the Pit in co-op, the Pit of
 * 1000, the roguelike's medals). Facing one, the game's own "!" shows; A reads what it's for and when it was
 * earned, in a message of the game's.
 *
 * Why Mario's house: TTYD's only room of Mario's own is the brothers' house (aaa_00), which the story shows
 * in its prologue and epilogue and Paper Cut's Special places let the player walk into, partner along, the
 * save words kept and put back. A trophy shelf belongs at home, and nothing of the story plays there on a
 * visit, so nothing the shelf adds can meet a scene.
 *
 * Draw-only: nothing is written, not the records, not the save. Each trophy is a field item (fixed, can't be
 * touched, picked up or fetched by Koops) put in while Mario is inside the house (its inside shown: the
 * door's "S_naka" group) and taken out when he leaves. The shelf is looked at the way the game's rooms let
 * Mario check a sign, a door or a piece of furniture: a case event on the room's own collision in front of
 * him (evt_run_case_evt's CASE_COND_FRONT_A with the balloon flag, here through evtRunCaseEntry), so the
 * game's own "!" (mario_balloon.c) and A (caseMain) do the rest. The case is put on whatever the house's
 * collision in front of Mario is (the shelf's furniture or the wall behind it: the map's own object, found as
 * he faces it, not a name guessed) only while he stands before a trophy, and taken off when he steps away,
 * so the rest of that wall has no prompt; a hit object the room already has a case on is left alone. A reads
 * the trophies of the shelf's column he stands at. No trophy, no case, so an empty shelf has no prompt.
 *
 * Tests: $TTYD_TROPHY_SHELF_SEED=id[:YYYY-MM-DD],... the achievements the shelf counts as earned (the file's
 * own and the records left out; "none": nothing earned), $TTYD_TROPHY_SHELF_AT=x,y,z,dx,dy,reach the shelf's
 * first place, the step along it (the house's back wall, a diagonal of the world's) and up to its next row,
 * and how far before it Mario can stand to look at it (calibration); $TTYD_TROPHY_SHELF_DEBUG=1 each trophy's item
 * and icon every 2 seconds inside. Logs "[trophy-shelf] ...". */
#include "port/postgame.h"
#include "port/postgame_extra.h"
#include "port/labs.h"
#include "port/mod_host.h"
#include "port/practice.h"
#include "port/special_places.h"
#include "port/tr.h"
#include "port/glitz_career.h"
#include "port/pit1000.h"
#include "port/playmodes.h"
#include "port/rogue_meta.h"
#include "driver/casedrv.h"
#include "driver/hitdrv.h"
#include "driver/icondrv.h"
#include "driver/itemdrv.h"
#include "driver/mapdrv.h"
#include "driver/seqdrv.h"
#include "evt/evt_case.h"
#include "evt/evt_cmd.h"
#include "evt/evt_msg.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SHELF_MAP "aaa_00"
#define SHELF_TAG "pc_trophy_shelf"
#define SHELF_MAX 20

/* --- the trophies ------------------------------------------------------------- */

enum { REC_NONE, REC_TOWER, REC_PITCOOP, REC_PIT1000, REC_ROGUE, REC_CAREER, REC_COUNT };

/* each place on the shelf, in its order: the achievements that earn it (the best first: the one shown), the
 * record it also tells (REC_*), and its item when no achievement gives one */
typedef struct Trophy {
    const char* ach[4];
    int rec;
    int item;
} Trophy;

static const Trophy kTrophies[] = {
    {{"credits", "chapter8"}, REC_NONE, 0},
    {{"pit_cleared", "pit_50"}, REC_NONE, 0},
    {{"pit_whacka"}, REC_NONE, 0},
    {{"bossrush_won"}, REC_NONE, 0},
    {{"pm64_rush"}, REC_NONE, 0},
    {{"refight_won"}, REC_NONE, 0},
    {{"glitz_10"}, REC_NONE, 0},
    {{"gc_hall", "gc_belt", "gc_major"}, REC_CAREER, ITEM_CHAMPS_BELT},
    {{"tower_top", "tower_20", "tower_10"}, REC_TOWER, 0},
    {{"pitcoop_100", "pitcoop_25"}, REC_PITCOOP, 0},
    {{"pit1000_won", "pit1000_100"}, REC_PIT1000, ITEM_SKULL_GEM}, /* (0.6.0's achievements; the record alone too) */
    {{"rogue_encore", "rogue_won"}, REC_ROGUE, ITEM_STAR_PIECE},
    {{"mq_done", "mq_chapter"}, REC_NONE, 0},
    {{"hardcore_game", "hardcore_ch1"}, REC_NONE, 0},
    {{"rando_everything", "rando_7", "rando_3", "rando_file"}, REC_NONE, 0},
    {{"daily_7", "daily_done"}, REC_NONE, 0},
    {{"party_all", "versus_won"}, REC_NONE, 0},
    {{"raid_all", "raid_5", "raid_first"}, REC_NONE, 0},
    {{"gold_medal"}, REC_NONE, 0},
    {{NULL}, REC_COUNT, ITEM_GOLD_STAR},
};
#define TROPHIES ((int)(sizeof(kTrophies) / sizeof(kTrophies[0])))

/* the trophies set out this visit */
typedef struct Placed {
    int trophy;     /* kTrophies index */
    int ach;        /* the achievement shown (portAchievement index), -1 none */
    int item;
    float x, y, z;
    char item_name[16];
} Placed;

static Placed sPlaced[SHELF_MAX];
static int sCount;
static int sState;     /* 0 none, 2 ready */
static int sInside;    /* the items are in (Mario in the house) */
static int sColumn;    /* the shelf's column Mario stands before, -1 none */
static int sCase = -1; /* the examine case's id (casedrv), -1 none */
static char sCaseHit[64]; /* the hit object it is on (CaseEntry.hitObjName's size) */
static char sMapAt[16];

/* --- what's earned (or the test's seed) -------------------------------------- */

static const char* seedEnv(void) {
    return getenv("TTYD_TROPHY_SHELF_SEED");
}

/* the date achievement i was earned, or NULL */
static const char* earnedOn(int i) {
    static char sDate[16];
    const char* seed = seedEnv();
    if (i < 0) {
        return NULL;
    }
    if (seed != NULL) {
        /* id[:date],...: the entry naming achievement i */
        const char* p = seed;
        while (*p != '\0') {
            const size_t len = strcspn(p, ",");
            char name[48];
            char* colon;
            snprintf(name, sizeof(name), "%.*s", (int)len, p);
            colon = strchr(name, ':');
            if (colon != NULL) {
                *colon = '\0';
            }
            if (portAchievementFind(name) == i) {
                snprintf(sDate, sizeof(sDate), "%s", colon != NULL ? colon + 1 : "2026-11-13");
                return sDate;
            }
            p += len;
            if (*p == ',') {
                p++;
            }
        }
        return NULL;
    }
    return portAchievementEarned(i);
}

static int seeded(void) {
    return seedEnv() != NULL;
}

/* a record's numbers; 0 when there is none */
static int record(int rec, int* a, int* b, unsigned long long* ms) {
    *a = *b = 0;
    *ms = 0;
    if (seeded()) {
        return 0;
    }
    switch (rec) {
        case REC_TOWER:
            portTowerBest(a, ms);
            return *a > 0;
        case REC_PITCOOP:
            portPitCoopBest(a, ms);
            return *a > 0;
        case REC_PIT1000:
            if (portLabOn("pit1000")) {
                PortPit1000Totals t;
                memset(&t, 0, sizeof(t));
                portPit1000HistoryTotals(&t);
                *a = t.bestFloor;
                *b = t.runs;
                *ms = t.bestMs;
            }
            return *a > 0;
        case REC_ROGUE:
            if (portLabOn("rogue")) {
                *a = portRogueMedalsEarned();
            }
            return *a > 0;
        case REC_CAREER:
            if (portLabOn("glitz_career")) {
                PortGlitzCareerInfo c;
                portGlitzCareerInfo(&c);
                *a = c.recordRank;
                *b = c.recordDefences;
                *ms = (unsigned long long)c.recordFans;
            }
            return *a > 0;
        default:
            return 0;
    }
}

static int earnedCount(int* all) {
    int i, n = 0, total = 0;
    for (i = 0; i < portAchievementCount(); i++) {
        if (portAchievementHidden(i)) {
            continue;
        }
        total++;
        n += earnedOn(i) != NULL;
    }
    *all = total;
    return n;
}

/* --- the shelf's places ---------------------------------------------------------- */

/* The house stands turned: aaa_00's A_ie / S_ie joints are R(0,-45,0), so its back wall (the one the room's
 * camera faces: aaa_00.c's evt_cam3d_evt_set -376,154,65 -> -63,75,-247) runs along the house's own x, a
 * diagonal of the world's (+x and +z together), and "toward the wall" is the house's -z, the world's +x -z.
 * Along that wall stand the dresser with the cups (S_kagu/S_tana pCube303: its open shelf at y ~52) and the
 * sideboard under the picture (S_kagu/S_tana polySurface871 x2: top y 55); the shelf's row is their front,
 * from the dresser's left to the sideboard's right end (mapdump: the wall's face ~u 213, their fronts ~u 188,
 * u and v the distances toward the wall and along it). A row more stands at the wall shelf's height (the jars'
 * shelf above the picture, S_komo/S_tanakomo2: its board top y 111).
 * The row stands on the furniture's tops, not at their fronts (review: at u 186 the trophies hung flat in the
 * air before the shelf, and the one Mario faced drew over his head). The room's collision keeps Mario out of
 * the furniture with a tall fence at u 174..190 (mapdump's triangles, v 0..150 along the row), so at u 200,
 * halfway between the fronts and the wall (u 210 in the collision), every trophy stands on a top, behind him. */
#define HOUSE_YAW_DEG (-45.0f)

/* the first place (x, y, z), the step along the wall, up to the next row, and how far before the row Mario
 * can stand to look at it (u 200: -45 -308 moved 14 toward the wall; reach 84, the same spots as before) */
static float sAt[6] = {-35.1f, 56.0f, -317.9f, 24.0f, 56.0f, 84.0f};
#define PER_ROW 7

/* along the wall (the house's +x) and toward it (the house's -z), in the world's x and z */
static float sAlongX, sAlongZ, sWallX, sWallZ;

static void readAt(void) {
    const char* env = getenv("TTYD_TROPHY_SHELF_AT");
    const float yaw = HOUSE_YAW_DEG * 3.14159265f / 180.0f;
    if (env != NULL) {
        sscanf(env, "%f,%f,%f,%f,%f,%f", &sAt[0], &sAt[1], &sAt[2], &sAt[3], &sAt[4], &sAt[5]);
    }
    /* (mapdump's joint matrix: a joint's x axis is (cos, -sin) in the world's x, z; its z axis (sin, cos)) */
    sAlongX = cosf(yaw);
    sAlongZ = -sinf(yaw);
    sWallX = -sinf(yaw);
    sWallZ = -cosf(yaw);
}

static void collect(void) {
    int t, k, a, b;
    unsigned long long ms;
    sCount = 0;
    readAt();
    for (t = 0; t < TROPHIES && sCount < SHELF_MAX; t++) {
        const Trophy* tr = &kTrophies[t];
        int ach = -1, item = tr->item;
        int has = 0;
        for (k = 0; k < 4 && tr->ach[k] != NULL; k++) {
            const int i = portAchievementFind(tr->ach[k]);
            if (i >= 0 && !portAchievementHidden(i) && earnedOn(i) != NULL) {
                ach = i;
                break;
            }
        }
        if (ach >= 0) {
            has = 1;
            if (portAchievementItem(ach) > 0) {
                item = portAchievementItem(ach);
            }
        }
        if (tr->rec == REC_COUNT) {
            has = earnedCount(&a) > 0;
        } else if (tr->rec != REC_NONE && record(tr->rec, &a, &b, &ms)) {
            has = 1;
            if (item <= 0 && tr->ach[0] != NULL) {
                item = portAchievementItem(portAchievementFind(tr->ach[0]));
            }
        }
        if (!has || item <= 0) {
            continue;
        }
        if (item == ITEM_UP_ARROW) {
            /* (the Paper Tower's achievements carry the Up Arrow, fine as a menu's mark; on a shelf it read as
             * the UI's arrow: there the climb's trophy is the Ultra Stone, the item that takes a partner to the
             * top rank) */
            item = ITEM_ULTRA_STONE;
        }
        {
            Placed* p = &sPlaced[sCount];
            const int col = sCount % PER_ROW, row = sCount / PER_ROW;
            memset(p, 0, sizeof(*p));
            p->trophy = t;
            p->ach = ach;
            p->item = item;
            p->x = sAt[0] + sAlongX * sAt[3] * (float)col;
            p->y = sAt[1] + sAt[4] * (float)row;
            p->z = sAt[2] + sAlongZ * sAt[3] * (float)col;
            snprintf(p->item_name, sizeof(p->item_name), "pc_shelf%02d", sCount);
            sCount++;
        }
    }
}

/* --- the message ----------------------------------------------------------------- */

static void timeText(char* out, size_t size, unsigned long long ms) {
    const unsigned s = (unsigned)(ms / 1000ull);
    if (s >= 3600u) {
        snprintf(out, size, "%u:%02u:%02u", s / 3600u, s / 60u % 60u, s % 60u);
    } else {
        snprintf(out, size, "%u:%02u", s / 60u, s % 60u);
    }
}

static void textOf(const Placed* p, char* out, size_t size) {
    const Trophy* tr = &kTrophies[p->trophy];
    char line[256], t[32];
    int a, b, at = 0;
    unsigned long long ms;
    out[0] = '\0';
#define TEXT_ADD(...)                                                                                                  \
    do {                                                                                                          \
        if (at < (int)size) {                                                                                     \
            at += snprintf(out + at, size - (size_t)at, __VA_ARGS__);                                             \
        }                                                                                                         \
    } while (0)
    if (p->ach >= 0) {
        char date[16];
        snprintf(date, sizeof(date), "%s", earnedOn(p->ach) != NULL ? earnedOn(p->ach) : "");
        /* (each looked up into its own copy: portPgTr's text may be a buffer of its own) */
        snprintf(line, sizeof(line), "%s", portPgTr(portAchievementName(p->ach)));
        TEXT_ADD("%s", line);
        snprintf(line, sizeof(line), "%s", portPgTr(portAchievementNote(p->ach)));
        TEXT_ADD("<p>%s", line);
        if (date[0] != '\0') {
            char shown[32];
            portDateShown(date, shown, sizeof(shown)); /* (the language's own order, not the file's ISO) */
            snprintf(line, sizeof(line), portPgTr("Earned on %s."), shown);
            TEXT_ADD("<p>%s", line);
        }
    }
    if (tr->rec == REC_COUNT) {
        const int n = earnedCount(&a);
        snprintf(line, sizeof(line), portPgTr("Achievements: %d of %d earned on this file."), n, a);
        TEXT_ADD("%s%s", at > 0 ? "<p>" : "", line);
    } else if (tr->rec != REC_NONE && record(tr->rec, &a, &b, &ms)) {
        switch (tr->rec) {
            case REC_TOWER:
                snprintf(line, sizeof(line), portPgTr("Paper Tower: the highest floor reached is %d."), a);
                TEXT_ADD("%s%s", at > 0 ? "<p>" : "", line);
                if (ms > 0) {
                    timeText(t, sizeof(t), ms);
                    snprintf(line, sizeof(line), portPgTr("Best time to the top: %s."), t);
                    TEXT_ADD("<p>%s", line);
                }
                break;
            case REC_PITCOOP:
                snprintf(line, sizeof(line),
                         portPgTr("Pit of 100 Trials in co-op: the deepest floor reached is %d."), a);
                TEXT_ADD("%s%s", at > 0 ? "<p>" : "", line);
                if (ms > 0) {
                    timeText(t, sizeof(t), ms);
                    snprintf(line, sizeof(line), portPgTr("Best time to the bottom: %s."), t);
                    TEXT_ADD("<p>%s", line);
                }
                break;
            case REC_PIT1000:
                snprintf(line, sizeof(line), portPgTr("Pit of 1000: the deepest floor reached is %d; runs played: %d."),
                         a, b);
                TEXT_ADD("%s%s", at > 0 ? "<p>" : "", line);
                break;
            case REC_ROGUE:
                snprintf(line, sizeof(line), portPgTr("Roguelike mode: %d medals earned in all."), a);
                TEXT_ADD("%s%s", at > 0 ? "<p>" : "", line);
                break;
            case REC_CAREER:
                snprintf(line, sizeof(line),
                         portPgTr("Glitz Pit career: the best place held is %d, with %d title defences and %d fans."),
                         a, b, (int)ms);
                TEXT_ADD("%s%s", at > 0 ? "<p>" : "", line);
                break;
            default:
                break;
        }
    }
    TEXT_ADD("<k>");
#undef TEXT_ADD
}

/* --- the scripts ------------------------------------------------------------------ */

USER_FUNC(evt_shelf_text);

/* the examine case's script (caseMain starts it on A, Mario facing the shelf before a trophy) */
static EVT_BEGIN(shelf_examine)
    CALL(evt_shelf_text)
    CALL(evt_msg_print, 0, STRING(SHELF_TAG), 0, 0)
    RETURN
EVT_END()

/* the message of the column Mario stands at: each of its trophies, top row first, a page each */
USER_FUNC(evt_shelf_text) {
    static char sText[2048];
    char raw[2048], one[1024];
    const int col = sColumn >= 0 ? sColumn : 0;
    int i, at = 0;
    (void)event;
    (void)isFirstCall;
    raw[0] = '\0';
    for (i = col; i < sCount; i += PER_ROW) {
        textOf(&sPlaced[i], one, sizeof(one));
        if (at < (int)sizeof(raw)) {
            at += snprintf(raw + at, sizeof(raw) - (size_t)at, "%s%s", at > 0 ? "<p>" : "", one);
        }
        printf("[trophy-shelf] examine %d (%s)\n", i,
               sPlaced[i].ach >= 0 ? portAchievementName(sPlaced[i].ach) : "record");
    }
    snprintf(sText, sizeof(sText), "%s", portGameLayout(raw, 30, 3));
    portModsSetMessage(SHELF_TAG, sText);
    printf("[trophy-shelf] examine column %d: %s\n", col, raw);
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* --- the frame ----------------------------------------------------------------- */

static int here(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && strcmp(gp->currentMapName, SHELF_MAP) == 0 &&
           portSpecialVisiting() == 0;
}

/* Mario is inside the house: its inside drawn (the door shows "S_naka" on the way in) */
static int inside(void) {
    MapObject* o = mapGetMapObj("S_naka");
    return o != NULL && !(o->flags & MAPOBJ_FLAG_HIDE);
}

int portMarioHouseInside(void) {
    if (gp == NULL || seqGetSeq() != SEQ_GAME || strcmp(gp->currentMapName, SHELF_MAP) != 0) {
        return -1;
    }
    return inside() ? 1 : 0;
}

int portTrophyShelfShown(void) {
    return here() && portLabOn("trophy_shelf") && sState != 0 && sInside ? sCount : 0;
}

static void itemsIn(int in) {
    int i;
    for (i = 0; i < sCount; i++) {
        Placed* p = &sPlaced[i];
        if (in) {
            ItemEntry* it = itemEntry(p->x, p->y, p->z, p->item_name, p->item, ITEM_ENTRY_FIXED_NO_TOUCH, -1, NULL);
            if (it != NULL) {
                it->status |= ITEM_STATUS_NO_KOOPS;
                /* Unblended, as the door's own listed items are (evt_door.c npc_dark): going in, the door
                 * blends the map to black with alpha 0 (evt_dark), and iconGX's blend stage takes that alpha,
                 * so an icon the door doesn't list fails the alpha test and never draws (it was every trophy
                 * but the Gold Star, an effect). port/include/port/house_light.h. */
                iconFlagOn(p->item_name, ICON_FLAG_ITEM_NO_BLEND);
            }
            printf("[trophy-shelf] placed %d: %s, item %d at %.0f %.0f %.0f%s\n", i,
                   p->ach >= 0 ? portAchievementName(p->ach) : "record", p->item, p->x, p->y, p->z,
                   it != NULL ? "" : " (no item slot)");
        } else {
            itemDelete(p->item_name);
        }
    }
    printf("[trophy-shelf] %s the house: %d trophies %s\n", in ? "inside" : "outside", sCount, in ? "out" : "away");
    fflush(stdout);
}

/* the examine case off (only if its slot is still ours: a map change's caseReInit frees every slot, and the
   next room's cases may have taken it) */
static void caseOff(void) {
    if (sCase >= 0) {
        CaseEntry* ce = caseIdToPtr(sCase);
        if (ce != NULL && ce->evtCode == (EvtWord*)shelf_examine && strcmp(ce->hitObjName, sCaseHit) == 0) {
            caseDelete(sCase);
        }
    }
    sCase = -1;
    sCaseHit[0] = '\0';
}

/* the shelf's column Mario stands before (in front of the row, no further than reach, and along the wall
   within half a step of a trophy), -1 none */
static int columnAt(const MarioWork* mario) {
    const float dx = mario->position.x - sAt[0], dz = mario->position.z - sAt[2];
    const float along = dx * sAlongX + dz * sAlongZ;
    const float before = -(dx * sWallX + dz * sWallZ); /* (how far in front of the row: toward the camera) */
    const int col = (int)(along / sAt[3] + (along >= 0.0f ? 0.5f : -0.5f));
    if (before < -10.0f || before > sAt[5] || col < 0 || col >= PER_ROW || col >= sCount) {
        return -1;
    }
    return col;
}

/* the examine case on the house's collision in front of Mario while he stands before a trophy, off when he
   steps away */
static void examineFrame(void) {
    MarioWork* mario = marioGetPtr();
    HitEntry* front = mario != NULL ? mario->hitobjFront : NULL;
    const int col = sInside && mario != NULL ? columnAt(mario) : -1;
    const char* name;
    if (col < 0 || front == NULL || (hitGetAttr(front) & HIT_ATTR_MOBJ)) {
        if (sCase >= 0) {
            caseOff();
            printf("[trophy-shelf] prompt off\n");
            fflush(stdout);
        }
        sColumn = -1;
        return;
    }
    name = hitGetName(front);
    if (name == NULL || name[0] == '\0') {
        return;
    }
    if (sCase < 0 || strcmp(name, sCaseHit) != 0) {
        caseOff();
        if (caseCheckHitObj(front) == NULL) { /* (one the room has its own case on stays the room's) */
            snprintf(sCaseHit, sizeof(sCaseHit), "%s", name);
            sCase = evtRunCaseEntry(CASE_COND_FRONT_A, TRUE, sCaseHit, 0, (void*)shelf_examine, NULL);
        }
        sColumn = -1; /* (logged below) */
    }
    if (sCase >= 0 && col != sColumn) {
        sColumn = col;
        printf("[trophy-shelf] prompt: column %d (%s) on %s\n", col,
               sPlaced[col].ach >= 0 ? portAchievementName(sPlaced[col].ach) : "record", sCaseHit);
        fflush(stdout);
    }
}

void portTrophyShelfFrame(void) {
    if (!here() || !portLabOn("trophy_shelf")) {
        if (sState != 0) {
            caseOff();
            if (here() && sInside) {
                itemsIn(0); /* (the Lab turned off in the house; otherwise the room's items go with it) */
            }
            sState = 0;
            sInside = 0;
            sColumn = -1;
        }
        sMapAt[0] = '\0';
        return;
    }
    if (sState == 0) {
        if (seqCheckSeq() || marioStGetSystemLevel() != 0) {
            return;
        }
        collect();
        {
            int i;
            printf("[trophy-shelf] %d trophies%s:", sCount, sCount == 0 ? " (an empty shelf)" : "");
            for (i = 0; i < sCount; i++) {
                printf(" %s", sPlaced[i].ach >= 0 ? portAchievementName(sPlaced[i].ach) : "record");
            }
            printf("\n");
            fflush(stdout);
        }
        sInside = 0;
        sColumn = -1;
        sCase = -1; /* (a new room load: caseReInit freed every slot) */
        sCaseHit[0] = '\0';
        snprintf(sMapAt, sizeof(sMapAt), "%s", gp->currentMapName);
        sState = 2;
        return;
    }
    if (sCount == 0) {
        return;
    }
    if (inside() != sInside) {
        sInside = !sInside;
        itemsIn(sInside);
    }
    {
        static int sDbg;
        if (sInside && getenv("TTYD_TROPHY_SHELF_DEBUG") != NULL && ++sDbg % 120 == 0) {
            int i;
            GXColor blend;
            mapGetBlend(&blend);
            printf("[trophy-shelf] dbg map blend %s %d,%d,%d,%d\n",
                   (mapGetWork()->entries[0].flags & MAPENT_FLAG_BLEND) ? "on" : "off", blend.r, blend.g, blend.b,
                   blend.a);
            for (i = 0; i < sCount; i++) {
                ItemEntry* it = itemNameToPtr(sPlaced[i].item_name);
                IconEntry* ic = iconNameToPtr(sPlaced[i].item_name);
                printf("[trophy-shelf] dbg %d: item %s mode %d status %x flags %x pos %.0f %.0f %.0f; icon %s fl %x "
                       "id %d %dx%d col %d,%d,%d,%d sc %.2f pos %.0f %.0f %.0f\n",
                       i, it ? "yes" : "NO", it ? it->mode : -1, it ? (unsigned)it->status : 0u,
                       it ? (unsigned)it->flags : 0u, it ? it->position.x : 0.f, it ? it->position.y : 0.f,
                       it ? it->position.z : 0.f, ic ? "yes" : "NO", ic ? (unsigned)ic->uflags : 0u,
                       ic ? ic->iconId : -1, ic ? ic->width : 0, ic ? ic->height : 0, ic ? ic->color.r : 0,
                       ic ? ic->color.g : 0, ic ? ic->color.b : 0, ic ? ic->color.a : 0, ic ? ic->scale : 0.f,
                       ic ? ic->position.x : 0.f, ic ? ic->position.y : 0.f, ic ? ic->position.z : 0.f);
            }
            fflush(stdout);
        }
    }
    examineFrame();
}
