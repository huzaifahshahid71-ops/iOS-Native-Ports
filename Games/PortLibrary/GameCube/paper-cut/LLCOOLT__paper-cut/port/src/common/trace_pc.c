/* Bring-up trace ($TTYD_TRACE): one line whenever the game sequence or map
 * changes, with the frame number, so a headless run shows how far it got. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <dolphin/vi.h>
#include "port/luigi.h"
#include "driver/seqdrv.h"
#include "mario/mariost.h"
#include "manager/evtmgr.h"
#include "evt/evt_cmd.h"
#include "driver/swdrv.h"
#include "port/open_world.h"
#include "mario/mario_party.h"
#include "party.h"
#include "mario/mario_pouch.h"
#include "mario/mario_motion.h"
#include "mario/mario.h"
#include "mario/mario_hit.h"
#include "event.h"
#include "port/platform.h"
#include "port/bg_write.h"
#include "port/prompt_check.h"
#include "port/gameplus.h"
#include "port/toggles.h"
#include "port/legend_rank.h"
#include "port/members.h"
#include "port/pm64.h"
#include "port/practice.h"
#include "port/practice_more.h"
#include "port/story_test.h"
#include "port/map_edits.h"
#include "port/remake_music.h"
#include "port/remake_toggle.h"
#include "port/settings.h"
#include "port/hud.h"
#include "port/spm.h"
#include "port/superluigi.h" /* $TTYD_LUIGI_JOINED, _RANK, _WORN */

/* $TTYD_TRACE=2: every running script, where it is and what it calls. */
static void traceEvents(u32 frame) {
    EventWork* wp = evtGetWork();
    char a[160], b[160];
    s32 i;
    printf("[trace] frame %u: events\n", (unsigned)frame);
    for (i = 0; i < wp->count; i++) {
        EventEntry* e = &wp->entries[i];
        if (!(e->flags & 1)) {
            continue;
        }
        printf("  #%d id %d op %d at %s", (int)i, (int)e->eventId, (int)e->opcode, portSymbolName(e->nextCommand, a, sizeof(a)));
        if (e->opcode == OPCODE_USER_FUNC && e->args != NULL) {
            printf(" -> %s", portSymbolName((void*)e->args[0], b, sizeof(b)));
        }
        /* the flags (stopped 0x?), the clock WAIT_MS reads and its start, the speed: why a wait never ends */
        printf(" flags 0x%x lifetime %lld ms ud %lld/%lld/%lld blocked %d scale %.2f%s\n", (unsigned)e->flags,
               (long long)OSTicksToMilliseconds(e->lifetime), (long long)e->userdata[0], (long long)e->userdata[1],
               (long long)e->userdata[2], (int)e->blocked, (double)e->timescale,
               e->waitingOnEvent ? " (waiting on a child)" : "");
    }
    fflush(stdout);
}

/* $TTYD_TRACE=3: every command run by any script, with its script and the
 * user function it calls (first 4000 commands after a map's REL is linked). */
void portTraceCmd(EventEntry* e) {
    static int level = -1;
    static u32 budget = 4000;
    static const char* filter;
    char a[160], b[160];
    if (level < 0) {
        const char* v = getenv("TTYD_TRACE");
        level = v ? atoi(v) : 0;
        /* $TTYD_TRACE_CMD=<text>[,<text>...]: only scripts whose name contains one;
         * $TTYD_TRACE_BUDGET: how many commands (default 4000) */
        filter = getenv("TTYD_TRACE_CMD");
        if ((v = getenv("TTYD_TRACE_BUDGET")) != NULL) {
            budget = (u32)strtoul(v, NULL, 10);
        }
    }
    if (level < 3 || budget == 0 || gp == NULL || gp->currentMapName[0] == '\0') {
        return;
    }
    portSymbolName(e->currCommand, a, sizeof(a));
    if (filter != NULL) {
        const char* f = filter;
        for (;;) {
            size_t n = strcspn(f, ",");
            snprintf(b, sizeof(b), "%.*s", (int)n, f);
            if (strstr(a, b) != NULL) {
                break;
            }
            if (f[n] == '\0') {
                return;
            }
            f += n + 1;
        }
    }
    budget--;
    printf("[cmd] f %u ev %d op %3d %s", (unsigned)VIGetRetraceCount(), (int)e->eventId, (int)e->opcode, a);
    if (e->opcode == OPCODE_USER_FUNC && e->args != NULL) {
        printf(" -> %s", portSymbolName((void*)e->args[0], b, sizeof(b)));
    }
    printf("\n");
}

/* $TTYD_MAP=<map>[,<bero>]: at the first field map (the opening demo) or the
 * title, start a new game on that map (as seq_load's new game does, plus a
 * partner: $TTYD_PARTY), run $TTYD_EXIT_FRAMES frames there (default 600) and
 * exit 0; exit 3 if the map is not reached within $TTYD_WARP_LIMIT seconds of
 * wall time (default 60). tools/port/map_sweep.py runs every map this way. */
static const int* sWarpState; /* warpFrame's state, once it runs (portWarpSettled) */

int portWarpSettled(void) {
    return sWarpState != NULL && (*sWarpState == 0 || *sWarpState == 3);
}

int portWarpLimitOver(long long start, unsigned limitSeconds, unsigned framesSinceStart) {
    const long long wall = (long long)time(NULL) - start;
    return (wall >= (long long)limitSeconds && framesSinceStart >= limitSeconds * 60u) ||
           wall >= (long long)limitSeconds * 10;
}

/* a start with no entrance puts Mario at the map's origin: no floor there by the game's own check
 * (searchUnder2, what the event scripts place Mario with: 37 above down to 1000 below) and Mario still
 * at the origin, he falls for good (las_01: its floors at 300) and the test proves nothing. Only a floor at or
 * under his feet counts (the cast from 1 above them): hei_00 has one 25 above the origin that he falls through,
 * to -1300, where the field's enemies never come (playas_look_*_field_fight: "no enemy NPC on this map") */
static int warpOriginNoFloor(void) {
    MarioWork* mario = marioGetPtr();
    f32 y;
    if (mario == NULL || mario->position.x < -1.0f || mario->position.x > 1.0f || mario->position.z < -1.0f ||
        mario->position.z > 1.0f) {
        return 0;
    }
    return searchUnder2(&y, 0.0f, mario->position.y - 36.0f, 0.0f) == NULL;
}

static void warpFrame(u32 frame) {
    /* -1 unread, 0 off, 1 waiting for the title, 2 warped, 3 on the map, 5 warped again (by the room's first
     * way in: no floor at the origin) */
    static int state = -1;
    static int originChecked;
    sWarpState = &state;
    static char map[32], bero[32];
    static u32 exitFrames = 600, limit = 60, onMap;
    static time_t start;
    static u32 startFrame;
    if (state < 0) {
        const char* v = getenv("TTYD_MAP");
        const char* comma;
        state = 0;
        if (v && *v) {
            comma = strchr(v, ',');
            snprintf(map, sizeof(map), "%.*s", comma ? (int)(comma - v) : (int)strlen(v), v);
            snprintf(bero, sizeof(bero), "%s", comma ? comma + 1 : "");
            if ((v = getenv("TTYD_EXIT_FRAMES")) && atoi(v) > 0) {
                exitFrames = (u32)atoi(v);
            }
            if ((v = getenv("TTYD_WARP_LIMIT")) && atoi(v) > 0) {
                limit = (u32)atoi(v);
            }
            state = 1;
            start = time(NULL);
            startFrame = frame;
        } else if ((v = getenv("TTYD_EXIT_FRAMES")) && atoi(v) > 0 && getenv("TTYD_INPUT") == NULL &&
                   getenv("TTYD_EVENT") == NULL &&
                   (getenv("TTYD_LOAD_SAVE") == NULL || getenv("TTYD_RESTARTED") != NULL)) {
            /* no warp and no input script: TTYD_EXIT_FRAMES counts from the start (a run left at
             * the title, the attract demo after it), so it ends without its time limit. A test's
             * program started again (TTYD_RESTARTED, restart.cpp under TTYD_RESTART_WAIT: a ghost race's
             * end, back where it was by quick resume's save) ends the same way: it ran on with no end,
             * and the test's first program waited for it until the timeout (r56 lab_ghost_races_*) */
            exitFrames = (u32)atoi(v);
            state = 4;
        }
    }
    if (state == 4) {
        if (frame >= exitFrames) {
            printf("[warp] ok: no warp, %u frames from the start\n", (unsigned)exitFrames);
            fflush(stdout);
            portTestExit(0);
        }
        return;
    }
    if (state == 0 || gp == NULL) {
        return;
    }
    /* the title, or the opening demo's map (its narration stalls in $TTYD_FAST runs) */
    if (state == 1 && (seqGetSeq() == SEQ_TITLE || (seqGetSeq() == SEQ_GAME && strcmp(gp->currentMapName, map) != 0))) {
        const char* row = getenv("TTYD_STORY_ROW");
        /* $TTYD_STORY_ROW: the file as the story table's row sets it up (its
         * story, flags and partners: port/include/port/story_test.h), else a
         * new game with $TTYD_STORY and $TTYD_PARTY */
        const int rowSet = row != NULL && *row && portStoryTestRowSetUp(atoi(row));
        if (!rowSet) {
            stg0_00_init();
            marioPartyKill();
            swInit();
            {
                /* the story so far (GSW 0, which map scripts branch on):
                 * $TTYD_STORY, default 0 (a new game) */
                const char* v = getenv("TTYD_STORY");
                swByteSet(0, v ? atoi(v) : 0);
                /* scenes a real save past that point has played, which wait on the story alone and would
                   start over a test's first steps: hei_01's Koopie Koo send-off (from STORY_STG1_07_KOOPS_JOINS,
                   33, until GSWF_HEI01_KOOPIE_KOO_FAREWELL 1782) took Mario's control for good with no Koops in
                   the party (gm_achv_toast_battle, gm_battle_recap_*: no control in 1500 frames at 70 and 405) */
                if (v != NULL && atoi(v) > 33) {
                    swSet(1782);
                }
            }
        }
        {
            /* tests: $TTYD_GSWF=N,N,... flags set, $TTYD_GSW=N:V,... save values set, over
             * either set-up (a placement that waits on a flag: Last Stand P taken) */
            const char* f = getenv("TTYD_GSWF");
            const char* w = getenv("TTYD_GSW");
            for (; f != NULL && *f; f = strchr(f, ',') != NULL ? strchr(f, ',') + 1 : NULL) {
                swSet(atoi(f));
            }
            for (; w != NULL && *w; w = strchr(w, ',') != NULL ? strchr(w, ',') + 1 : NULL) {
                const char* c = strchr(w, ':');
                if (c != NULL) {
                    swByteSet(atoi(w), atoi(c + 1));
                }
            }
        }
        if (!rowSet) {
            /* a partner, as a save at that point of the game would have
             * ($TTYD_PARTY: party id, default 1 = Goombella; 0 = none;
             * more after commas join too, the first one out) */
            const char* v = getenv("TTYD_PARTY");
            s32 party = v ? atoi(v) : 1;
            if (party > 0 && party < 8) {
                const char* more = v != NULL ? strchr(v, ',') : NULL;
                partyJoin(party);
                for (; more != NULL; more = strchr(more + 1, ',')) {
                    const s32 other = atoi(more + 1);
                    if (other > 0 && other < 8) {
                        partyJoin(other);
                    }
                }
                marioPartyEntry(party);
            }
            {
                /* $TTYD_FOLLOWER=<member>: a story follower out beside the partner, in Mario's follower slot
                   (8 the egg ... 12 Craw-Daddy; 10 ch2's Punio), as a save on that leg of the story has him */
                const char* f = getenv("TTYD_FOLLOWER");
                const s32 member = f != NULL ? atoi(f) : 0;
                if (member >= PARTY_MEMBER_EGG && member <= PARTY_MEMBER_CRAW) {
                    printf("[trace] follower %d out: slot %d\n", (int)member, (int)marioPartyEntry((PartyId)member));
                    fflush(stdout);
                }
            }
            {
                /* $TTYD_PARTY_RANK: every partner at that rank (0 Normal, 1 Super, 2 Ultra), as Merlon ranks
                   them: their moves of that rank in the menu (HP left as it was); 3: Ultra and Legend rank, the HP
                   the Legend rank's, full (port/include/port/legend_rank.h; "rules_legend_rank" on for it to count) */
                const char* r = getenv("TTYD_PARTY_RANK");
                if (r != NULL && r[0] >= '0' && r[0] <= '3') {
                    s32 i;
                    for (i = 1; i < 8; i++) {
                        PouchPartyData* pd = &pouchGetPtr()->partyData[i];
                        pd->HPLevel = pd->attackLevel = pd->techLevel = (s16)(r[0] == '3' ? 2 : r[0] - '0');
                    }
                    /* and the Paper Mario 64 partners, whose rank is their own (members.h, not the pouch's): at
                       Normal their Super and Ultra moves are not in the list */
                    for (i = 1; i < PM64_PARTNER_COUNT; i++) {
                        portMemberSetRank(portMemberOfPm64(i), r[0] == '3' ? 2 : r[0] - '0');
                    }
                    /* and the Pixls, whose rank is their own too (the story's rank moments raise it later, one
                       at a time: a battle soon after the start had a worn Pixl at Normal, two of its four moves) */
                    for (i = 1; i <= PORT_SPM_PIXLS; i++) {
                        portMemberSetRank(portMemberOfPixl(i), r[0] == '3' ? 2 : r[0] - '0');
                    }
                }
                /* (and with $TTYD_LEGEND_LOG=1, each partner's rank and HP: "[legend] partner ...") */
                portLegendTraceStart(r != NULL && r[0] == '3');
            }
            {
                /* $TTYD_SP=<units>: Star Power, that much and as much at most (100 a gauge), and every
                   Special learned (the Magical Map's and the seven Crystal Stars') */
                const char* sp = getenv("TTYD_SP");
                if (sp != NULL && sp[0] != '\0') {
                    PouchData* pouch = pouchGetPtr();
                    pouch->maximumSP = pouch->currentSP = (s16)atoi(sp);
                    pouch->starPowersObtained = 0xFF;
                }
            }
            {
                /* $TTYD_BP=<n>: Mario's most BP (as levels up would give; what's left recounted from the badges) */
                const char* bp = getenv("TTYD_BP");
                if (bp != NULL && bp[0] != '\0') {
                    pouchGetPtr()->maximumBP = (s16)atoi(bp);
                    pouchReviseMarioParam();
                }
            }
            {
                /* $TTYD_BADGES=<item id>,...: those badges in the bag and worn (BP not counted) */
                const char* b = getenv("TTYD_BADGES");
                for (; b != NULL && *b; b = strchr(b, ',') != NULL ? strchr(b, ',') + 1 : NULL) {
                    const s32 id = (s32)strtol(b, NULL, 0);
                    const BOOL got = pouchGetItem((ItemType)id);
                    printf("[badges] TTYD_BADGES: %d (0x%x) %s\n", (int)id, (unsigned)id,
                           got && pouchEquipBadgeID(id) ? "worn" : "not given");
                }
                if (getenv("TTYD_BADGES") != NULL) {
                    pouchReviseMarioParam();
                    pouchGetPtr()->currentFP = pouchGetPtr()->maximumFP; /* (an FP Plus: its FP there to spend) */
                    fflush(stdout);
                }
            }
            {
                /* $TTYD_ITEMS=<item id>,...: those items in the bag (a dish, an ingredient) */
                const char* b = getenv("TTYD_ITEMS");
                for (; b != NULL && *b; b = strchr(b, ',') != NULL ? strchr(b, ',') + 1 : NULL) {
                    const s32 id = (s32)strtol(b, NULL, 0);
                    printf("[items] TTYD_ITEMS: %d (0x%x) %s\n", (int)id, (unsigned)id,
                           pouchGetItem((ItemType)id) ? "given" : "not given");
                    fflush(stdout);
                }
            }
            {
                /* $TTYD_MARIO_HP=<hp>[,<fp>]: Mario's HP and FP now (what a dish restores shows) */
                const char* hp = getenv("TTYD_MARIO_HP");
                if (hp != NULL && hp[0] != '\0') {
                    PouchData* pouch = pouchGetPtr();
                    pouch->currentHP = (s16)atoi(hp);
                    if (strchr(hp, ',') != NULL) {
                        pouch->currentFP = (s16)atoi(strchr(hp, ',') + 1);
                    }
                    printf("[items] TTYD_MARIO_HP: %d HP %d FP\n", pouch->currentHP, pouch->currentFP);
                    fflush(stdout);
                }
            }
            {
                /* $TTYD_PARTY_HP=<hp>: every partner's HP now (5 or less: their low-HP poses in the field,
                   party.c's partyIsPinch; the pfollow_*_pinch rows) */
                const char* hp = getenv("TTYD_PARTY_HP");
                if (hp != NULL && hp[0] != '\0') {
                    s32 i;
                    for (i = 1; i < 8; i++) {
                        PouchPartyData* pd = &pouchGetPtr()->partyData[i];
                        pd->currentHP = (s16)(atoi(hp) < pd->maximumHP ? atoi(hp) : pd->maximumHP);
                    }
                    printf("[items] TTYD_PARTY_HP: %d HP each partner\n", atoi(hp));
                    fflush(stdout);
                }
            }
        }
        {
            /* Luigi's partners (port/superluigi.h, members 29..34), as a file that has walked to them would have:
               $TTYD_LUIGI_JOINED=<mask> joined (bit f, PORT_SL_BIT: Blooey 2, Jerry 4, Torque 8, Hayzee 16,
               Screamy 32, Patty 64; 126 all), $TTYD_LUIGI_RANK=<f:r,...> each one's rank (0-2),
               $TTYD_LUIGI_WORN=<f,...> each one put on his host's place (his host joined: $TTYD_PARTY or the story
               row's). After either set-up */
            const char* j = getenv("TTYD_LUIGI_JOINED");
            const char* rk = getenv("TTYD_LUIGI_RANK");
            const char* wn = getenv("TTYD_LUIGI_WORN");
            const unsigned mask = j != NULL ? (unsigned)strtoul(j, NULL, 0) : 0u;
            s32 f;
            if (j != NULL || rk != NULL || wn != NULL) {
                portMemberMigrate(); /* (the file's own migration first, as its first frame would: then the test's) */
            }
            for (f = 1; f < PORT_SL_FRIENDS; f++) {
                if (mask & (unsigned)PORT_SL_BIT(f)) {
                    portMemberSetJoined(portMemberOfLuigi(f));
                    printf("[trace] Luigi's partner %d joined\n", (int)f);
                }
            }
            for (; rk != NULL && *rk; rk = strchr(rk, ',') != NULL ? strchr(rk, ',') + 1 : NULL) {
                const char* c = strchr(rk, ':');
                f = atoi(rk);
                if (c != NULL && f > 0 && f < PORT_SL_FRIENDS) {
                    portMemberSetRank(portMemberOfLuigi(f), atoi(c + 1));
                }
            }
            for (; wn != NULL && *wn; wn = strchr(wn, ',') != NULL ? strchr(wn, ',') + 1 : NULL) {
                f = atoi(wn);
                if (f > 0 && f < PORT_SL_FRIENDS) {
                    portMemberWear(portMemberOfLuigi(f));
                    printf("[trace] Luigi's partner %d worn on partner %d: worn member %d\n", (int)f,
                           portMemberEngine(portMemberOfLuigi(f)),
                           portMemberWorn(portMemberEngine(portMemberOfLuigi(f))));
                }
            }
            fflush(stdout);
        }
        {
            /* $TTYD_OPEN_SEED: the file is an open-world randomizer file with this seed
             * (port/include/port/open_world.h), its story as $TTYD_STORY says; never
             * online or in a replay (portOpenTestSeed) */
            const char* v = portOpenTestSeed();
            if (v != NULL) {
                const char* ap = getenv("TTYD_OPEN_AP"); /* an Archipelago file's (open_world.h, portOpenApFile) */
                if (ap != NULL && ap[0] == '1') {
                    portOpenApStamp(v, 0);
                } else {
                    portOpenStamp(v, 0x0F, 0);
                }
                if (getenv("TTYD_OPEN_SELFTEST") != NULL) {
                    portOpenSelfTest();
                }
            } else {
                /* else as a new file is: the randomizer's settings' open world, if on (a test's
                 * randomizer.json: its seed, goal, logic and entrance shuffle) */
                portOpenNewFile();
            }
        }
        if (getenv("TTYD_MARIO_SHIP") != NULL) {
            /* $TTYD_MARIO_SHIP: in by water, on the boat (Pirate's Grotto's
             * channels), as the story table's boat rows arrive */
            marioChgShipMotion();
        }
        /* the HUD on the set-up's numbers (HP, FP, badges' FP, coins), with no change blink left from the title's
           demo or the set-up (it blinked Mario's face and HP away as the HUD came in) */
        portStatusWinSnap();
        printf("[warp] frame %u: to %s%s%s\n", (unsigned)frame, map, bero[0] ? " " : "", bero);
        fflush(stdout);
        marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
        seqSetSeq(SEQ_MAP_CHANGE, map, bero[0] ? bero : NULL);
        state = 2;
    } else if (state == 2 && seqGetSeq() == SEQ_GAME &&
               (strcmp(gp->currentMapName, map) == 0 ||
                (getenv("TTYD_MAP_ARRIVE") != NULL && strcmp(gp->currentMapName, getenv("TTYD_MAP_ARRIVE")) == 0))) {
        /* ($TTYD_MAP_ARRIVE: the room the map change ends in instead, where the game sends it on: a skipped
         * interlude or scene) */
        if (strcmp(gp->currentMapName, map) != 0) {
            printf("[warp] frame %u: arrived in %s instead\n", (unsigned)frame, gp->currentMapName);
            fflush(stdout);
        }
        if (bero[0] == '\0' && !originChecked && strcmp(gp->currentMapName, map) == 0) {
            /* no entrance: a room whose origin has floor starts there as ever; one without starts at its
             * first way in (the practice warp's safe spawn), else there as before */
            originChecked = 1;
            if (warpOriginNoFloor()) {
                const char* ways[1];
                if (portRoomWarpEntrances(map, ways, 1) > 0) {
                    printf("[warp] 0 0 0 has no floor in %s: start at %s\n", map, ways[0]);
                    fflush(stdout);
                    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
                    seqSetSeq(SEQ_MAP_CHANGE, map, ways[0]);
                    state = 5;
                    return;
                }
                printf("[warp] 0 0 0 has no floor in %s and the room has no way in: start at 0 0 0\n", map);
                fflush(stdout);
            }
        }
        state = 3;
        onMap = frame;
        portInputStart(); /* a $TTYD_INPUT script runs from here and decides when to exit */
    } else if (state == 5 && seqGetSeq() != SEQ_GAME) {
        state = 2; /* (the second map change under way: arrived once it ends) */
    } else if (state == 3 && !portInputActive() && frame - onMap >= exitFrames) {
        /* $TTYD_SHOT_DIR: save the last frame as <map>.png first (Aurora) */
        static int shot = 0;
        if (shot == 0 && getenv("TTYD_SHOT_DIR") != NULL) {
            portTestEnding(); /* (the fingerprint file ends here, as an input script's end) */
            portShotRequest(map);
            shot = 1;
        }
        if (shot && portShotPending() && frame - onMap < exitFrames + 60) {
            return;
        }
        printf("[warp] ok: %s ran %u frames\n", map, (unsigned)exitFrames);
        fflush(stdout);
        portSettingsDumpNow(); /* tests: $TTYD_SETTINGS_DUMP (tools/port/settings_fuzz.py) */
        portTestExit(0); /* no teardown: Aurora's GPU threads are still running */
    }
    if ((state < 3 || state == 5) && portWarpLimitOver(start, limit, frame - startFrame)) {
        printf("[warp] FAIL: %s not reached in %us (and its frames), frame %u (sequence %d, map '%s')\n", map, (unsigned)limit,
               (unsigned)frame, (int)seqGetSeq(), gp->currentMapName);
        fflush(stdout);
        portTestExit(3);
    }
}

void portTraceCard(const char* step, s32 result) {
    if (getenv("TTYD_TRACE") != NULL) {
        printf("[card] %s: %d\n", step, (int)result);
        fflush(stdout);
    }
}

/* a message log line's first time for this tag in this room (kind: which line), so a lookup each frame logs once */
static int msgFirstTime(char kind, const char* tag) {
    static char seen[512][64];
    static int count;
    char key[64];
    int i;
    snprintf(key, sizeof(key), "%c%s@%s", kind, tag, gp != NULL ? gp->currentMapName : "");
    for (i = 0; i < count; i++) {
        if (strcmp(seen[i], key) == 0) {
            return 0;
        }
    }
    if (count < 512) {
        snprintf(seen[count++], sizeof(seen[0]), "%s", key);
    }
    return 1;
}

void portTraceMsgElsewhere(const char* tag, const char* file, const char* area) {
    if (tag == NULL || !msgFirstTime('e', tag)) {
        return;
    }
    printf("[msg] '%s' not in the room's file '%s': from '%s' (map '%s', seq %d)\n", tag, area != NULL ? area : "",
           file != NULL ? file : "", gp != NULL ? gp->currentMapName : "", (int)seqGetSeq());
    fflush(stdout);
}

void portTraceMsgMissing(const char* tag, const char* area, s32 areaCount, const char* global, s32 globalCount) {
    if (tag == NULL || !msgFirstTime('m', tag)) {
        return;
    }
    printf("[msg] missing '%s' (map '%s', seq %d; area file '%s' %d messages, global '%s' %d)\n", tag,
           gp != NULL ? gp->currentMapName : "", (int)seqGetSeq(), area != NULL ? area : "", (int)areaCount,
           global != NULL ? global : "", (int)globalCount);
    fflush(stdout);
}

void portTraceFrame(u32 frame) {
    static int enabled = -1;
    static int textDump = 1;
    if (textDump) { /* $TTYD_PLAY_AS_TEXT_DUMP: Play as's text check (luigi_pc.c), then out */
        const char* dump = getenv("TTYD_PLAY_AS_TEXT_DUMP");
        textDump = 0;
        if (dump != NULL && *dump != '\0') {
            portPlayAsTextDump(dump);
            portTestExit(0);
        }
    }
    portLogFlushFrame(); /* (the frame's log lines out in one write: port/bg_write.h) */
    portWatchdogFrame();
    warpFrame(frame);
    portStoryTestEventFrame(); /* $TTYD_EVENT: from the title, as $TTYD_MAP */
    portGameplusFrame();
    portChaosFrame();    /* chaos mode's timer and effects (port/toggles.h) */
    portPracticeFrame(); /* the speedrun timer, achievements */
    portMapEditsLiveFrame(); /* a room setting changed in the room: applied at once (port/map_edits.h) */
    portPromptAuditFrame();  /* $TTYD_PROMPT_AUDIT (port/prompt_check.h) */
    portRemakeLookFrame();   /* the live remake toggle's flip at a safe frame, its notice (port/remake_toggle.h) */
    portRemakeMusicFrame();  /* the remake's soundtrack chosen with none of it to play: why (port/remake_music.h) */
    static s32 lastSeq = -2;
    static char lastMap[sizeof(gp->currentMapName)];
    s32 seq;

    if (gp != NULL) {
        /* the crash report's "game:" line, kept current */
        static s32 sCtxSeq = -3;
        static char sCtxMap[sizeof(gp->currentMapName)];
        const s32 s = (s32)seqGetSeq();
        if (s != sCtxSeq || strncmp(sCtxMap, gp->currentMapName, sizeof(sCtxMap)) != 0) {
            char ctx[160];
            sCtxSeq = s;
            memcpy(sCtxMap, gp->currentMapName, sizeof(sCtxMap));
            snprintf(ctx, sizeof(ctx), "sequence %d, map '%.*s', frame %u", (int)s, (int)sizeof(sCtxMap),
                     sCtxMap, (unsigned)frame);
            portCrashSetContext(ctx);
        }
    }
    if (enabled < 0) {
        const char* v = getenv("TTYD_TRACE");
        enabled = v == NULL ? 0 : atoi(v) > 1 ? 2 : 1;
    }
    if (!enabled || gp == NULL) {
        return;
    }
    seq = (s32)seqGetSeq();
    static u32 every;
    if (every == 0) {
        const char* v = getenv("TTYD_TRACE_EVERY");
        every = v != NULL && atoi(v) > 0 ? (u32)atoi(v) : 3000;
    }
    if (enabled > 1 && frame % every == 0) {
        traceEvents(frame);
    }
    if (frame % 600 == 0) {
        printf("[trace] frame %u: dvdError %d renderTime %lld\n", (unsigned)frame, (int)gp->dvdError,
               (long long)gp->renderTime);
        fflush(stdout);
    }
    {
        static s32 lastStory = -1;
        if (swByteGet(0) != lastStory) { /* the story advanced (GSW 0) */
            lastStory = swByteGet(0);
            printf("[trace] frame %u: story %d (map '%.*s')\n", (unsigned)frame, (int)lastStory,
                   (int)sizeof(gp->currentMapName), gp->currentMapName);
            fflush(stdout);
        }
    }
    if (seq != lastSeq || strncmp(lastMap, gp->currentMapName, sizeof(lastMap)) != 0) {
        lastSeq = seq;
        memcpy(lastMap, gp->currentMapName, sizeof(lastMap));
        printf("[trace] frame %u: sequence %d, map '%.*s', area '%.*s', story %d\n", (unsigned)frame, (int)seq,
               (int)sizeof(gp->currentMapName), gp->currentMapName, (int)sizeof(gp->currentAreaName),
               gp->currentAreaName, (int)swByteGet(0));
        fflush(stdout);
    }
}
