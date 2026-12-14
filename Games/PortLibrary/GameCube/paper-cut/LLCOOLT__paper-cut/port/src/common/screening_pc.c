/* The screening room's engine (port/include/port/screening.h): the scenes, the trip to one with the file kept and
 * put back, the fence, the end and home. Plain C, every build; the room itself is Aurora's
 * (port/src/aurora/screening_room_aurora.c). */
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "port/area_maps.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/labs.h"
#include "port/mode_lending.h"
#include "port/open_world.h"
#include "port/practice_jump.h"
#include "port/practice_tools.h"
#include "port/replay.h"
#include "port/screening.h"
#include "port/settings.h"
#include "port/special_places.h"
#include "port/statesync.h"
#include "port/toggles.h"
#include "driver/camdrv.h"
#include "driver/casedrv.h"
#include "driver/hitdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_badgeshop.h"
#include "evt/evt_johoya.h"
#include "evt/evt_story.h"
#include "evt/evt_yuugijou.h"
#include "event.h"
#include "party.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "statuswindow.h"
#include "pmario_sound.h"

void portCoopNotice(const char* english); /* second_player_pc.c: a notice over the picture (keeps the pointer) */

/* --- the scenes -----------------------------------------------------------------------------------------------
 * Each: its record's key, its name, its chapter card, its row of the story table (stage, text id, which of that
 * id: the story set up as the table has it there, every row's set-up up to it, and the row's room and entrance), and
 * the rooms it plays in (the fence: a map change into another goes home). Each row's start was checked in the rooms'
 * sources (the file and line in each row's comment):
 *  - most start on arrival: the room's init script plays the scene at the row's story value (the value before the
 *    row's own: portEventTableRow's prevId), or at .story where rows share a value (the scene there is the block's
 *    first: STORY_STG8_15's Bowser plays at 399, the dark world's at 400, the epilogue's at 402);
 *  - some a walk or a talk starts: .trig, once Mario has the controls in the room: 'p' puts him where the room's
 *    position check fires (x, z; KEEP keeps his own; on the floor under y, or under where he stands), 'c' marks the
 *    room's case event on that hit object as hit this frame (casedrv starts it as it would: the pedestal, the
 *    elevator's switch, the inn's bed), 't' starts that person's talk (npcdrv's own talk mode). A second step waits
 *    for the controls again;
 *  - a scene that goes on into a battle ends at the battle's curtain: no fight, home (portScreeningSeqRedirect);
 *    the credits' return to the title goes home too (SF_TITLE).
 * .flagOn / .clearFlag: a GSWF the scene needs that only a later row's set-up gives (or one set it mustn't have: the
 * Great Tree's bomb timer, which ends in a Game Over). SF_ANY: a scene that runs on through many rooms (the dark
 * world, the epilogue): every map change is its own until the battle or the title.
 * Left out: the playable sections (Peach's potion and disk rooms, her disguise, Bowser's side-scrolling stages and
 * free walks, which have a scene row each that starts the same scene), the Glitz Pit's ring (a ride check on the
 * ring's hit object), Blooper (the tentacle must be struck) and the Card Key door (no scene). */
#define ROOMS 4
#define KEEP -100000.0f
typedef struct Trig {
    char kind; /* 0 none, 'p' put Mario there, 'c' a case event's hit object, 't' a person's talk */
    float x, y, z;
    const char* what; /* the hit object, the person's name (the game's Shift-JIS) */
} Trig;
typedef struct Scene {
    const char* key;
    const char* name;
    int chapter;
    int stage;
    const char* textId;
    int nth;
    const char* rooms[ROOMS];
    int story;              /* the story value it plays at (0: the row's prevId) */
    const char* map;        /* another room to start in (NULL: the row's) */
    const char* bero;       /* and its entrance */
    int flagOn, clearFlag;    /* a GSWF set, one cleared (0: none) */
    unsigned flags;         /* SF_* */
    Trig trig[2];
} Scene;
#define SF_ANY 1   /* every room is the scene's */
#define SF_TITLE 2 /* its return to the title goes home */
#define POS(x, y, z) {'p', (x), (y), (z), NULL}
#define CASE(h) {'c', 0.0f, 0.0f, 0.0f, (h)}
#define TALK(n) {'t', 0.0f, 0.0f, 0.0f, (n)}
#define NPC_GUIDE "\x83\x4B\x83\x43\x83\x68"            /* ガイド, tik_03's guide Puni */
#define NPC_GRODUS "\x83\x56\x83\x85\x83\x8A\x83\x87\x81\x5B" /* シュリョー */

static const Scene kScenes[] = {
    /* the prologue */
    {"pro_arrival", "The ship comes in", 0, 0, "STG0_03", 1, {"gor_00"}, .story = 2}, /* gor_00.c:6806 */
    {"pro_goombella", "Goombella in a corner", 0, 0, "STG0_04", 0, {"gor_00"},
     .trig = {POS(0.0f, KEEP, -110.0f)}}, /* gor_00.c:6810, its walk check 2584 (z <= -100) */
    {"pro_crump", "Lord Crump's X-Naut army", 0, 0, "STG0_05", 0, {"gor_00"},
     .trig = {POS(0.0f, KEEP, -110.0f)}}, /* gor_00.c:6814, 2715 (z <= -100, x >= -25); the fight: home */
    {"pro_charge", "The X-Nauts charge", 0, 0, "STG0_06", 0, {"gor_00"}}, /* gor_00.c:6828 */
    {"pro_stairs", "The stairs to the pedestal", 0, 0, "STG0_14", 0, {"tik_05"},
     .trig = {POS(0.0f, KEEP, -30.0f)}}, /* tik_05.c:3254, 652 (|x| < 130, z < 0) */
    {"pro_pedestal", "The map on the pedestal", 0, 0, "STG0_15", 0, {"tik_05"},
     .trig = {POS(0.0f, KEEP, -30.0f), CASE("a_dai")}}, /* tik_05.c:3255 mahojin_event, after the stairs' line */
    {"pro_frankly", "Frankly reads the map", 0, 0, "STG0_16", 0, {"gor_02"}},
    /* chapter 1 */
    {"ch1_shadow", "Hooktail's shadow", 1, 1, "STG1_00_01", 0, {"hei_00"},
     .trig = {POS(-80.0f, KEEP, KEEP)}}, /* hei_00.c:1379, 430 (x >= -100) */
    {"ch1_hooktail", "Hooktail wakes up", 1, 1, "STG1_16", 0, {"gon_11"}}, /* gon_11.c:1092; the fight: home */
    {"ch1_peach", "Peach in the X-Naut Fortress", 1, 1, "STG1_18", 0, {"aji_10"}},
    {"ch1_peach_door", "Peach finds an open door", 1, 1, "STG1_18_01", 0, {"aji_16"},
     .flagOn = GSWF_AJI15_PEACH1_SHOWER_ROOM_ENTERED}, /* aji_16.c:490 */
    {"ch1_peach_tec", "Peach meets TEC", 1, 1, "STG1_19", 0, {"aji_17"}}, /* aji_17.c:3230 */
    {"ch1_bowser_castle", "Bowser comes home", 1, 1, "STG1_19_01", 0, {"kpa_00", "kpa_01"}}, /* kpa_00.c:228 */
    {"ch1_kammy", "Kammy brings news", 1, 1, "STG1_19_02", 1, {"kpa_01", "kpa_00"},
     .story = 60}, /* kpa_01.c:1180 */
    {"ch1_mail", "Peach's mail, Chapter 1", 1, 1, "STG1_21", 0, {"hei_01"},
     .trig = {POS(190.0f, KEEP, KEEP)}}, /* hei_01.c:995, 839 (x <= 200) */
    {"ch1_frankly", "At Frankly's, after Chapter 1", 1, 1, "STG1_31", 0, {"gor_02"}},
    {"ch1_puni", "A Puni in the sewers", 1, 1, "STG1_32", 0, {"tik_04"},
     .trig = {POS(-250.0f, KEEP, KEEP)}}, /* tik_04.c:407, 225 (x >= -275) */
    {"ch1_puni_plea", "A Puni asks for help", 1, 1, "STG1_33", 0, {"tik_03"}}, /* tik_03.c:602 */
    {"ch1_puni_passage", "The secret passage", 1, 1, "STG1_34", 0, {"tik_03"},
     .trig = {TALK(NPC_GUIDE)}}, /* tik_03.c:215 guide_talk */
    {"ch1_puni_joins", "Punio joins", 1, 1, "STG1_35", 0, {"tik_03"},
     .trig = {POS(320.0f, -50.0f, -60.0f)}}, /* tik_03.c:617, 526 (z >= -90, x >= 300) */
    /* chapter 2 */
    {"ch2_ambush", "X-Nauts at the Great Tree", 2, 2, "STG2_11", 0, {"mri_01"},
     .trig = {POS(-100.0f, KEEP, KEEP)}}, /* mri_01.c:3760, 988 (x >= -120); the fight: home */
    {"ch2_crump", "Lord Crump spots Mario", 2, 2, "STG2_22", 0, {"mri_14"}}, /* mri_14.c:951 */
    {"ch2_magnus", "Magnus von Grapple", 2, 2, "STG2_24", 0, {"mri_01"},
     .clearFlag = GSWF_MRI_BOMB_COUNTDOWN_PENDING,
     .trig = {POS(-20.0f, KEEP, KEEP)}}, /* mri_01.c:3771, 2410 (x <= 0); the fight: home */
    {"ch2_peach", "Peach overhears Lord Crump", 2, 2, "STG2_25_01", 0, {"aji_10"}},
    {"ch2_peach_door", "Peach's second open door", 2, 2, "STG2_25_01", 1, {"aji_16"}, .story = 112,
     .flagOn = GSWF_AJI16_PEACH2_SCENE_DONE}, /* aji_16.c:495 */
    {"ch2_peach_dance", "Peach dances with TEC", 2, 2, "STG2_25_02", 0, {"aji_17"}}, /* aji_17.c:3233 */
    {"ch2_bowser_meadows", "Bowser in Petal Meadows", 2, 2, "STG2_25_03", 0, {"hei_00"}},
    {"ch2_bowser_petalburg", "Bowser in Petalburg", 2, 2, "STG2_25_05", 0, {"nok_00"}},
    {"ch2_punies", "The Punies say thanks", 2, 2, "STG2_26", 0, {"mri_00"}}, /* mri_00.c:1785 */
    {"ch2_mail", "Peach's mail, Chapter 2", 2, 2, "STG2_27", 0, {"win_01"},
     .trig = {POS(-230.0f, KEEP, -150.0f)}}, /* win_01.c:383, 253 (z >= -200, |x| > 200) */
    {"ch2_frankly", "At Frankly's, after Chapter 2", 2, 2, "STG2_41", 0, {"gor_02"}},
    /* chapter 3 */
    {"ch3_peach", "Peach and the secret weapon", 3, 3, "STG3_33", 0, {"aji_10"}},
    {"ch3_peach_request", "TEC's secret request", 3, 3, "STG3_33_01", 0, {"aji_17", "aji_01"}}, /* aji_17.c:3236 */
    {"ch3_peach_grodus", "Peach meets Sir Grodus", 3, 3, "STG3_33_03", 0, {"aji_10"},
     .trig = {TALK(NPC_GRODUS)}}, /* aji_10.c:1326, the talk 1036 */
    {"ch3_peach_back", "Peach back with TEC", 3, 3, "STG3_33_04", 0, {"aji_17"}}, /* aji_17.c:3239 */
    {"ch3_bowser_tree", "Bowser at the Great Tree", 3, 3, "STG3_33_05", 0, {"mri_01"}}, /* mri_01.c:3794 */
    {"ch3_bowser_elder", "Bowser and the Puni Elder", 3, 3, "STG3_33_06", 1, {"mri_01"},
     .story = 170}, /* mri_01.c:3836 */
    {"ch3_mail", "Peach's mail, Chapter 3", 3, 3, "STG3_35", 0, {"gor_03"},
     .trig = {POS(0.0f, KEEP, -250.0f)}}, /* gor_03.c:6228, 5241 (z >= -300) */
    {"ch3_frankly", "At Frankly's, after Chapter 3", 3, 3, "STG3_51", 0, {"gor_02"}},
    /* chapter 4 */
    {"ch4_doopliss", "Doopliss on the steeple", 4, 4, "STG4_10", 0, {"jin_04"},
     .trig = {CASE("a_yuka")}}, /* jin_04.c:1014 ranperu_toujou; the fight: home */
    {"ch4_fake", "The fake Mario", 4, 4, "STG4_15", 0, {"jin_04"},
     .trig = {CASE("a_yuka")}}, /* jin_04.c:1017 ranperu_lastbattle; the fight: home */
    {"ch4_sirens", "The Shadow Sirens find Doopliss", 4, 4, "STG4_15_04", 0, {"usu_00"}},
    {"ch4_peach", "Peach and the X-Nauts' report", 4, 4, "STG4_15_05", 0, {"aji_10"}},
    {"ch4_peach_quiz", "TEC's quiz", 4, 4, "STG4_15_05", 1, {"aji_17"}, .story = 214}, /* aji_17.c:3243 */
    {"ch4_bowser_station", "Bowser at the blimp station", 4, 4, "STG4_15_06", 0, {"gor_04"}},
    {"ch4_bowser_flight", "Bowser flies over", 4, 4, "STG4_15_06", 1, {"tou_00", "muj_20"},
     .story = 215}, /* tou_00.c:668, muj_20.c:2516 */
    {"ch4_bowser_harbour", "Bowser at Rogueport's harbour", 4, 4, "STG4_15_08", 0, {"gor_00"}},
    {"ch4_leaving", "Leaving Twilight Town", 4, 4, "STG4_16", 0, {"usu_00"}}, /* usu_00.c:4167 */
    {"ch4_mail", "Peach's mail, Chapter 4", 4, 4, "STG4_17", 0, {"tik_07"}}, /* tik_07.c:451 */
    {"ch4_frankly", "At Frankly's, after Chapter 4", 4, 4, "STG4_31", 0, {"gor_02"}},
    /* chapter 5 */
    {"ch5_cortez", "Cortez's warning", 5, 5, "STG5_32", 0, {"muj_11"}}, /* muj_11.c:132 */
    {"ch5_pirates", "Pirates vs. the X-Nauts", 5, 5, "STG5_42", 0, {"muj_00"}}, /* muj_00.c:4209; the fight */
    {"ch5_peach", "Peach and TEC's request", 5, 5, "STG5_44", 0, {"aji_10"}},
    {"ch5_peach_report", "Peach reports to TEC", 5, 5, "STG5_47", 0, {"aji_17"}}, /* aji_17.c:3249 */
    {"ch5_bowser_town", "Bowser reaches Twilight Town", 5, 5, "STG5_48", 0, {"usu_00"}}, /* usu_00.c:3962 */
    {"ch5_bowser_xnauts", "Bowser vs. the X-Nauts", 5, 5, "STG5_49", 1, {"usu_00"}, .story = 266}, /* usu_00.c:4156 */
    {"ch5_mail", "Peach's mail, Chapter 5", 5, 5, "STG5_59_01", 0, {"gor_00"},
     .trig = {POS(-150.0f, 15.0f, 225.0f)}}, /* gor_00.c:6797, 5226 (z <= 250, x <= -120) */
    {"ch5_frankly", "At Frankly's, after Chapter 5", 5, 5, "STG5_61", 0, {"gor_02"}},
    /* chapter 6 */
    {"ch6_day1", "The end of day one", 6, 6, "STG6_20", 0, {"rsh_02_c", "rsh_02_a"},
     .trig = {CASE("bed")}}, /* rsh_02.c:1550 evt_bed (its yes or no), then day two's morning 1740 */
    {"ch6_smorg", "Smorgs at the station", 6, 6, "STG6_39", 0, {"eki_00"},
     .trig = {CASE("a_suitti")}}, /* eki_00.c:2236 evt_elv, 1984 */
    {"ch6_day2", "The end of day two", 6, 6, "STG6_44", 0, {"rsh_02_c", "rsh_02_a"},
     .trig = {CASE("bed")}}, /* rsh_02.c:922, then day three's morning 1749 */
    {"ch6_peach", "Peach and Sir Grodus", 6, 6, "STG6_55", 0, {"aji_10"}},
    {"ch6_peach_tec", "TEC is deleted", 6, 6, "STG6_55_01", 0, {"aji_17"}}, /* aji_17.c:3252 */
    {"ch6_bowser_town", "Bowser in Rogueport", 6, 6, "STG6_55_02", 0, {"gor_01"}}, /* gor_01.c:6596 */
    {"ch6_bowser_hawk", "Bowser meets Rawk Hawk", 6, 6, "STG6_55_04", 0, {"kpa_07"}}, /* kpa_07.c:448 */
    {"ch6_mail", "Peach's mail, Chapter 6", 6, 6, "STG6_57", 0, {"gor_04"},
     .trig = {POS(-250.0f, KEEP, KEEP)}}, /* gor_04.c:2349, 1014 (x >= -275) */
    {"ch6_frankly", "At Frankly's, after Chapter 6", 6, 6, "STG6_71", 0, {"gor_02"}},
    /* chapter 7 */
    {"ch7_bowser_heights", "Bowser in Poshley Heights", 7, 7, "STG7_25_00", 0, {"pik_01"}}, /* pik_01.c:1630 */
    {"ch7_bowser_star", "Bowser's fake Crystal Star", 7, 7, "STG7_25_00_1", 1, {"pik_02"},
     .story = 374}, /* pik_02.c:1325 */
    {"ch7_mail", "Peach's last mail", 7, 7, "STG7_25", 0, {"aji_17", "aji_16"}, .map = "aji_17", .bero = "w_bero",
     .clearFlag = GSWF_AJI17_POST_BOSS_SCENE_STARTED}, /* aji_17.c:3261 evt_last, aji_16.c:473, aji_17.c:3279 */
    {"ch7_teleporter", "The teleporter to the Moon", 7, 7, "STG7_26", 0, {"aji_07", "moo_04", "tik_00"},
     .trig = {CASE("A__sui"), POS(-115.0f, 9.0f, 0.0f)}}, /* aji_07.c:318 tensou_switch, 210 tensou_ride */
    {"ch7_frankly", "Frankly waits in the sewers", 7, 7, "STG7_50", 0, {"tik_00"}},
    {"ch7_pedestal", "The last pedestal", 7, 7, "STG7_52", 0, {"tik_05"},
     .trig = {CASE("a_dai")}}, /* tik_05.c:3262 mahojin_event7 */
    /* chapter 8 and the ending */
    {"ch8_gloomtail", "Gloomtail", 8, 8, "STG8_04", 0, {"las_26"}}, /* las_26.c:540; the fight: home */
    {"ch8_chamber", "The Shadow Queen's chamber", 8, 8, "STG8_14_01", 0, {"las_28"}}, /* las_28.c:1413 */
    {"ch8_grodus", "Sir Grodus", 8, 8, "STG8_15", 0, {"las_28"},
     .trig = {POS(-140.0f, KEEP, KEEP)}}, /* las_28.c:1419, 454 (x >= -160); the fight: home */
    {"ch8_bowser", "Bowser drops in", 8, 8, "STG8_15", 1, {"las_28"}, .story = 399}, /* las_28.c:1419 koopa_evt */
    {"ch8_rises", "The Shadow Queen rises", 8, 8, "STG8_16", 0, {"las_29"}, .story = 400,
     .flags = SF_ANY}, /* las_29.c:3235 last_evt_1, the dark world's rooms, then her fight: home */
    {"ch8_queen", "The Shadow Queen", 8, 8, "STG8_16", 4, {"las_29"}, .story = 400}, /* las_29.c:3208; the fight */
    {"ch8_after", "After the Shadow Queen", 8, 8, "STG8_END", 0, {"las_29"}}, /* las_29.c:3243 */
    {"ch8_epilogue", "The epilogue", 8, 9, "STG9_00", 0, {"gor_11"}, .story = 402,
     .flags = SF_ANY | SF_TITLE}, /* gor_11.c:62, each room's epilogue_evt on to the credits */
    {"ch8_credits", "The credits", 8, 9, "STG9_01", 0, {"end_00"}, .flags = SF_TITLE}, /* end_00.c:1418 */
    {"ch8_return", "Back in Rogueport", 8, 9, "STG9_02", 0, {"gor_00"}}, /* gor_00.c:6873 */
};
#define SCENES ((int)(sizeof(kScenes) / sizeof(kScenes[0])))

/* each scene's row of the table (looked up once: -2 not yet, -1 not found) and the story value it plays at */
static int sRow[SCENES];
static int sRowStage[SCENES], sRowIdx[SCENES], sRowPrev[SCENES], sRowId[SCENES];
static int sRowsDone;

static void rowsFind(void) {
    int i;
    if (sRowsDone) {
        return;
    }
    sRowsDone = 1;
    for (i = 0; i < SCENES; i++) {
        int stage = 0, idx = 0, prev = 0;
        const int row = portEventTableFind(kScenes[i].stage, kScenes[i].textId, kScenes[i].nth);
        EventData* d = row >= 0 ? portEventTableRow(row, &stage, &idx, &prev) : NULL;
        sRow[i] = d != NULL ? row : -1;
        sRowStage[i] = stage;
        sRowIdx[i] = idx;
        sRowPrev[i] = prev;
        sRowId[i] = d != NULL ? d->id : 0x7FFFFFFF;
        if (d == NULL) {
            printf("[screening] %s: no row %s in the story table\n", kScenes[i].key, kScenes[i].textId);
            fflush(stdout);
        }
    }
}

/* --- the watched record (this device's: <user>/screening.txt, a key a line) ---------------------------------- */

static unsigned char sWatched[SCENES];
static int sRecordRead;
static unsigned sSerial;

static void recordPath(char* out, size_t size) {
    snprintf(out, size, "%s/screening.txt", portSettingsUserPath());
}

static void recordRead(void) {
    char path[1024], line[128];
    FILE* f;
    if (sRecordRead) {
        return;
    }
    sRecordRead = 1;
    recordPath(path, sizeof(path));
    f = portFopen(path, "r");
    if (f == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        int i;
        line[strcspn(line, "\r\n")] = '\0';
        for (i = 0; i < SCENES; i++) {
            if (strcmp(line, kScenes[i].key) == 0) {
                sWatched[i] = 1;
            }
        }
    }
    fclose(f);
}

static void recordWrite(void) {
    char path[1024];
    FILE* f;
    int i;
    recordPath(path, sizeof(path));
    f = portFileWriteOpen(path, "w");
    if (f == NULL) {
        return;
    }
    fprintf(f, "# the screening room's scenes watched (port/include/port/screening.h)\n");
    for (i = 0; i < SCENES; i++) {
        if (sWatched[i]) {
            fprintf(f, "%s\n", kScenes[i].key);
        }
    }
    portFileWriteClose(f, path);
}

static void watchedNow(int i) {
    recordRead();
    if (i < 0 || i >= SCENES || sWatched[i]) {
        return;
    }
    sWatched[i] = 1;
    sSerial++;
    recordWrite();
    printf("[screening] %s: watched for the first time (%d of %d)\n", kScenes[i].key, portScreeningWatchedCount(),
           SCENES);
    fflush(stdout);
}

/* --- the visit's state ------------------------------------------------------------------------------------------ */

enum {
    SC_NONE,  /* no screening */
    SC_SHUT,  /* asked: the curtains close over the room (the file kept as they start) */
    SC_GOING, /* the story set up, the trip's map change asked */
    SC_IN,    /* in the scene's rooms */
    SC_HOME,  /* the way home asked: the file comes back as the room unloads */
    SC_SPOT,  /* home: who plays, Mario's spot and his partners put back */
};
#define SHUT_FRAMES 24  /* the curtains closing */
#define OPEN_FRAMES 40  /* and opening, on the scene and at home */
#define END_FREE 30     /* the scene played and Mario free this long: it is over */
#define IDLE_FREE 600   /* free this long and nothing played: the scene didn't start here */
#define HELD_PLAYED 120 /* Mario held this long by the room's events: its scene played (some scenes leave their
                           room before they move the story on: Peach's in Sir Grodus's office) */
#define LEAVE_HOLD 60   /* {Z} held this long leaves */

static int sPhase;
static int sScene = -1;
static int sAsk = -1;
static int sFrames;     /* frames in the phase */
static int sFree;       /* frames running Mario has had the controls in the scene */
static int sHeld;       /* frames in all the scene's events held him */
static int sStart;      /* the story value the scene was set up at */
static int sMoved;      /* the scene played: the story moved on from it, or its events held Mario a while */
static int sLeaveAsked; /* the leave asked for (the key, the menu) */
static int sFixed;      /* the early leave's controls and picture seen to */
static int sLeftEarly;  /* home before the scene's end: Mario's keys and the picture's shape seen to */
static int sHold;       /* the leave key's hold */
static int sOpen = OPEN_FRAMES; /* frames of the curtains opening (OPEN_FRAMES: open) */
static int sQuiet;      /* portScreeningLending reads 0 (the refusal's own check of the other modes) */
static int sStep;       /* the scene's start steps done (Scene.trig) */
static int sStepFree;   /* frames Mario has had the controls since the last step */
static int sBattle;     /* home from a battle's start: its set-up undone at home */

#ifdef TTYD_BACKEND_AURORA
#define ROOM_HERE() portScreeningRoomHere()
#else
#define ROOM_HERE() 0 /* (the room is Aurora's) */
#endif

#define WORDS_SIZE (offsetof(GlobalWork, lastSlot) - offsetof(GlobalWork, gsw0)) /* gsw0 gswf gsw lswf lsw */
static struct {
    u8 words[WORDS_SIZE];
    PouchData pouch;
    NpcDeadInfo dead[64];
    BadgeShopWork badgeShop;
    PiantaParlorWork parlor;
    InformantUnknown informant;
    OSTime played;
    s32 story;
    int character;
    int party[2];
    Vec pos;
    f32 dir;
    char map[16];
    char bero[32];
} sSnap;

static int fieldFree(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !seqCheckSeq() && !gp->inBattle &&
           marioStGetSystemLevel() == 0 && marioChkKey() && marioChkCtrl();
}

static int inFence(int scene, const char* map) {
    int k;
    if (map != NULL && (kScenes[scene].flags & SF_ANY)) {
        return 1;
    }
    for (k = 0; map != NULL && k < ROOMS && kScenes[scene].rooms[k] != NULL; k++) {
        if (strcmp(map, kScenes[scene].rooms[k]) == 0) {
            return 1;
        }
    }
    return 0;
}

static void snapTake(void) {
    MarioWork* mp = marioGetPtr();
    PartyEntry* party;
    memcpy(sSnap.words, &gp->gsw0, sizeof(sSnap.words));
    memcpy(&sSnap.pouch, pouchGetPtr(), sizeof(PouchData));
    memcpy(sSnap.dead, fbatGetPointer()->deadInfo, sizeof(sSnap.dead));
    memcpy(&sSnap.badgeShop, bdsw, sizeof(BadgeShopWork));
    memcpy(&sSnap.parlor, yuwp, sizeof(PiantaParlorWork));
    memcpy(&sSnap.informant, &_jdt.readFlags, sizeof(InformantUnknown));
    sSnap.played = gp->retraceLocalTime;
    sSnap.story = gp->gsw0;
    sSnap.character = mp->characterId;
    party = partyGetPtr(marioGetPartyId());
    sSnap.party[0] = party != NULL ? party->currentMemberId : mp->prevPartyMemberId[0];
    party = partyGetPtr(marioGetExtraPartyId());
    sSnap.party[1] = party != NULL ? party->currentMemberId : mp->prevPartyMemberId[1];
    sSnap.pos = mp->position;
    sSnap.dir = mp->displayDirection;
    snprintf(sSnap.map, sizeof(sSnap.map), "%s", gp->currentMapName);
    snprintf(sSnap.bero, sizeof(sSnap.bero), "%s", gp->beroEnterName);
}

/* the file back as it was (the play clock runs on: the time watched was played) */
static void snapPut(void) {
    const OSTime played = gp->retraceLocalTime;
    memcpy(&gp->gsw0, sSnap.words, sizeof(sSnap.words));
    memcpy(pouchGetPtr(), &sSnap.pouch, sizeof(PouchData));
    memcpy(fbatGetPointer()->deadInfo, sSnap.dead, sizeof(sSnap.dead));
    memcpy(bdsw, &sSnap.badgeShop, sizeof(BadgeShopWork));
    memcpy(yuwp, &sSnap.parlor, sizeof(PiantaParlorWork));
    memcpy(&_jdt.readFlags, &sSnap.informant, sizeof(InformantUnknown));
    gp->retraceLocalTime = played > sSnap.played ? played : sSnap.played;
    statusWinForceUpdate();
}

/* --- the scenes' lists ------------------------------------------------------------------------------------------- */

int portScreeningCount(void) {
    return SCENES;
}

const char* portScreeningName(int i) {
    return i >= 0 && i < SCENES ? kScenes[i].name : "";
}

const char* portScreeningKey(int i) {
    return i >= 0 && i < SCENES ? kScenes[i].key : "";
}

int portScreeningChapter(int i) {
    return i >= 0 && i < SCENES ? kScenes[i].chapter : -1;
}

int portScreeningSeen(int i) {
    s32 story;
    if (i < 0 || i >= SCENES || gp == NULL || pouchGetPtr() == NULL) {
        return 0;
    }
    rowsFind();
    story = sPhase != SC_NONE && sPhase != SC_SHUT ? sSnap.story : swStoryPeek(); /* (the file's own, mid-visit) */
    return sRow[i] >= 0 && story >= sRowId[i];
}

int portScreeningWatched(int i) {
    recordRead();
    return i >= 0 && i < SCENES && sWatched[i];
}

int portScreeningChapterCount(int chapter, int* watched) {
    int i, n = 0, w = 0;
    for (i = 0; i < SCENES; i++) {
        if (kScenes[i].chapter == chapter && portScreeningSeen(i)) {
            n++;
            w += portScreeningWatched(i);
        }
    }
    if (watched != NULL) {
        *watched = w;
    }
    return n;
}

int portScreeningWatchedCount(void) {
    int i, n = 0;
    recordRead();
    for (i = 0; i < SCENES; i++) {
        n += sWatched[i];
    }
    return n;
}

unsigned portScreeningWatchSerial(void) {
    return sSerial;
}

int portScreeningOn(void) {
    return portLabOn("screening_room") && portModeOn("screening");
}

/* --- asking ------------------------------------------------------------------------------------------------------ */

const char* portScreeningRefusal(int i) {
    const char* why;
    if (i < 0 || i >= SCENES) {
        return "No such scene.";
    }
    if (!portScreeningOn()) {
        return "The screening room is off (Settings, Modes).";
    }
    if (portConsoleAccurate()) {
        return "Off in Console-accurate mode.";
    }
    if (portStateSyncOn() || portReplayActive()) {
        return "Not online or in a replay.";
    }
    if (gp == NULL || pouchGetPtr() == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle) {
        return "Only in the field, with a file loaded.";
    }
    if (portOpenOn()) {
        return "Not on an open-world randomizer file.";
    }
    if (sPhase != SC_NONE) {
        return "A scene is showing.";
    }
    if (portSpecialVisiting() >= 0) {
        return "Not during a Special places visit.";
    }
    sQuiet = 1; /* (the room itself is lent; another mode isn't this) */
    why = portPracticeModeRefusal();
    sQuiet = 0;
    if (why != NULL) {
        return "Not while a mode runs.";
    }
    if (!portScreeningSeen(i)) {
        return "Not seen in the story yet.";
    }
    rowsFind();
    if (sRow[i] < 0) {
        return "This scene can't be shown on this disc.";
    }
    return NULL;
}

const char* portScreeningRequest(int i) {
    const char* why = portScreeningRefusal(i);
    if (why != NULL) {
        printf("[screening] refused: %s: %s\n", portScreeningName(i), why);
        fflush(stdout);
        return why;
    }
    sAsk = i;
    printf("[screening] asked: %s\n", kScenes[i].key);
    fflush(stdout);
    return NULL;
}

int portScreeningActive(void) {
    return sPhase == SC_GOING || sPhase == SC_IN || sPhase == SC_HOME ? sScene : -1;
}

const char* portScreeningLeave(void) {
    if (sPhase != SC_IN) {
        return "No scene is showing.";
    }
    sLeaveAsked = 1;
    return NULL;
}

float portScreeningCurtain(void) {
    if (sPhase == SC_SHUT) {
        const float t = (float)sFrames / (float)SHUT_FRAMES;
        return t > 1.0f ? 1.0f : t;
    }
    if (sPhase == SC_GOING || sPhase == SC_HOME) {
        return 1.0f;
    }
    if ((sPhase == SC_IN || sPhase == SC_SPOT || sPhase == SC_NONE) && sOpen < OPEN_FRAMES) {
        return 1.0f - (float)sOpen / (float)OPEN_FRAMES;
    }
    return 0.0f;
}

float portScreeningLeaveHold(void) {
    if (sPhase != SC_IN || sFrames < 90) {
        return 0.0f; /* (the key comes up once the scene is under way) */
    }
    return sHold > 0 ? (float)sHold / (float)LEAVE_HOLD : 0.0001f;
}

void portScreeningLeaveInput(int held, int clicked) {
    if (sPhase != SC_IN || sFrames < 90) {
        sHold = 0;
        return;
    }
    if (clicked) {
        sHold = LEAVE_HOLD;
    } else {
        sHold = held ? sHold + 1 : 0;
    }
    if (sHold >= LEAVE_HOLD && !sLeaveAsked) {
        printf("[screening] %s: leave asked (%s)\n", kScenes[sScene].key, clicked ? "the key" : "{Z} held");
        fflush(stdout);
        sLeaveAsked = 1;
    }
}

/* --- the trip ----------------------------------------------------------------------------------------------------- */

static void start(int i) {
    static char sBero[32]; /* (seqSetSeq keeps the pointer) */
    EventData* d;
    int stage, idx, prev;
    const char* map;
    rowsFind();
    d = portEventTableRow(sRow[i], &stage, &idx, &prev);
    if (d == NULL) {
        sPhase = SC_NONE;
        return;
    }
    sScene = i;
    portEventTableSetUp(d, stage, idx, prev); /* (a new file's pouch and words, the story up to the row) */
    gp->retraceLocalTime = sSnap.played;      /* (stg0_00_init zeroes the play clock) */
    if (kScenes[i].story != 0) {
        swByteSet(GSW_STORY_PROGRESS, kScenes[i].story); /* (a block of rows sharing a value: the block's first) */
    }
    if (kScenes[i].flagOn != 0) {
        swSet(kScenes[i].flagOn);
    }
    if (kScenes[i].clearFlag != 0) {
        swClear(kScenes[i].clearFlag);
    }
    statusWinForceUpdate();
    sStart = gp->gsw0;
    sStep = 0;
    sStepFree = 0;
    sBattle = 0;
    sMoved = 0;
    sFree = 0;
    sHeld = 0;
    sLeaveAsked = 0;
    sLeftEarly = 0;
    sFixed = 0;
    sHold = 0;
    map = kScenes[i].map != NULL ? kScenes[i].map : d->mapName;
    snprintf(sBero, sizeof(sBero), "%s",
             kScenes[i].map != NULL ? (kScenes[i].bero != NULL ? kScenes[i].bero : "")
             : d->beroName != NULL  ? d->beroName
                                    : "");
    printf("[screening] %s: row %d (%s), story %d, to %s %s; home %s %s\n", kScenes[i].key, sRow[i], kScenes[i].textId,
           (int)sStart, map, sBero[0] != '\0' ? sBero : "(start)", sSnap.map, sSnap.bero);
    fflush(stdout);
    sPhase = SC_GOING;
    sFrames = 0;
    portAreaMapsJumped();
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, map, sBero[0] != '\0' ? sBero : NULL);
}

/* --- a scene's start by a walk or a talk (Scene.trig) --------------------------------------------------------- */

#define STEP_FREE 20 /* Mario free this long in the room: the next step */
int portCaseCount(void); /* casedrv.c: the case table's slots */
static void goHome(const char* why);

/* the floor under (x, from, z) (from itself when none) */
static float floorUnder(float x, float from, float z) {
    f32 hx, hy, hz, d = 600.0f, nx, ny, nz;
    if (hitCheckFilter(NULL, &hx, &hy, &hz, &d, &nx, &ny, &nz, x, from + 60.0f, z, 0.0f, -1.0f, 0.0f) != NULL) {
        return hy;
    }
    return from;
}

/* one step: 1 done (0: not now, asked again next frame) */
static int stepRun(const Trig* t) {
    MarioWork* mp = marioGetPtr();
    int i;
    if (t->kind == 'p') {
        const float x = t->x != KEEP ? t->x : mp->position.x, z = t->z != KEEP ? t->z : mp->position.z;
        const float y = floorUnder(x, t->y != KEEP ? t->y : mp->position.y, z);
        PartyEntry* party;
        mp->position.x = x;
        mp->position.y = y;
        mp->position.z = z;
        for (i = 0; i < 2; i++) {
            if ((party = partyGetPtr(i == 0 ? marioGetPartyId() : marioGetExtraPartyId())) != NULL) {
                party->position = mp->position;
                party->position.x -= 30.0f;
            }
        }
        printf("[screening] %s: Mario put at %.0f %.0f %.0f\n", kScenes[sScene].key, x, y, z);
        return 1;
    }
    if (t->kind == 'c') {
        for (i = 0; i < portCaseCount(); i++) {
            CaseEntry* c = caseIdToPtr(i);
            if (c != NULL && (c->flags & CASE_ENTRY_FLAG_IN_USE) && strcmp(c->hitObjName, t->what) == 0) {
                c->flags |= CASE_ENTRY_FLAG_TRIGGERED; /* (caseMain starts its event, as when Mario meets it) */
                printf("[screening] %s: the case on %s started\n", kScenes[sScene].key, t->what);
                return 1;
            }
        }
        return 0;
    }
    if (t->kind == 't') {
        NpcEntry* n = npcNameToPtr_NoAssert(t->what);
        FieldBattleData* f = gp->fbatData;
        if (n == NULL || n->talkEvt == NULL || f == NULL || f->mode != 1) {
            return 0;
        }
        f->mode = 2; /* (npcdrv's own talk: A in front of the person) */
        f->subState = 0;
        f->npc = n;
        n->fbatHitKind = 0;
        printf("[screening] %s: the talk started\n", kScenes[sScene].key);
        return 1;
    }
    return 1;
}

/* 1 while a step is still to come */
static int stepFrame(void) {
    const Scene* sc = &kScenes[sScene];
    if (sStep >= 2 || sc->trig[sStep].kind == 0) {
        return 0;
    }
    sStepFree = fieldFree() ? sStepFree + 1 : 0;
    if (sStepFree >= STEP_FREE && stepRun(&sc->trig[sStep])) {
        fflush(stdout);
        sStep++;
        sStepFree = 0;
        sMoved = 0; /* (what came before the step was its lead-in) */
        sHeld = 0;
        sFree = 0;
        sStart = gp->gsw0;
    } else if (sStepFree >= IDLE_FREE) {
        printf("[screening] %s: its start (step %d) not found here\n", sc->key, sStep + 1);
        fflush(stdout);
        goHome("the scene didn't start");
    }
    return 1;
}

int portScreeningSeqRedirect(int* seq, const char** map, const char** bero) {
    if (sPhase != SC_IN || sScene < 0) {
        return 0;
    }
    if (*seq != SEQ_BATTLE && *seq != SEQ_GAME_OVER && !(*seq == SEQ_TITLE && (kScenes[sScene].flags & SF_TITLE))) {
        return 0;
    }
    printf("[screening] %s: %s: the curtain, home to %s\n", kScenes[sScene].key,
           *seq == SEQ_BATTLE ? "a battle starts" : *seq == SEQ_TITLE ? "the credits are over" : "a Game Over",
           sSnap.map);
    fflush(stdout);
    sMoved = 1;
    sBattle = *seq == SEQ_BATTLE;
    sLeftEarly = 1; /* (the controls and the picture seen to at home) */
    sPhase = SC_HOME;
    sFrames = 0;
    portAreaMapsJumped();
    marioStSystemLevel(0);
    *seq = SEQ_MAP_CHANGE;
    *map = sSnap.map;
    *bero = sSnap.bero[0] != '\0' ? sSnap.bero : NULL;
    return 1;
}

static void goHome(const char* why) {
    if (sPhase != SC_IN) {
        return;
    }
    printf("[screening] %s: %s, home to %s\n", kScenes[sScene].key, why, sSnap.map);
    fflush(stdout);
    sPhase = SC_HOME;
    sFrames = 0;
    portAreaMapsJumped();
    marioStSystemLevel(0);
    seqSetSeq(SEQ_MAP_CHANGE, sSnap.map, sSnap.bero[0] != '\0' ? sSnap.bero : NULL);
}

/* the screening over, the file back now (a reset, a load, a Game Over: no map change of ours to wait for) */
static void endNow(const char* why) {
    if (sPhase == SC_GOING || sPhase == SC_IN || sPhase == SC_HOME) {
        snapPut();
        printf("[screening] over (%s): %s; the file put back\n", why, sScene >= 0 ? kScenes[sScene].key : "-");
        fflush(stdout);
    }
    sPhase = SC_NONE;
    sScene = -1;
    sOpen = OPEN_FRAMES;
}

int portScreeningMapChange(const char** map, const char** bero) {
    if (sPhase == SC_GOING) {
        return 1; /* (the trip itself) */
    }
    if (sPhase == SC_HOME) {
        /* (home, whatever else asks this frame: a scene's own map change after the leave mustn't win) */
        *map = sSnap.map;
        *bero = sSnap.bero[0] != '\0' ? sSnap.bero : NULL;
        return 1;
    }
    if (sPhase != SC_IN) {
        return 0;
    }
    if (*map != NULL && inFence(sScene, *map)) {
        printf("[screening] %s: on in %s\n", kScenes[sScene].key, *map);
        fflush(stdout);
        return 1;
    }
    /* any other way out (the scene's own map change on into the story, a door, the title): home */
    printf("[screening] %s: the scene goes on to %s: it's over, home to %s\n", kScenes[sScene].key,
           *map != NULL ? *map : "", sSnap.map);
    fflush(stdout);
    sMoved |= gp != NULL && gp->gsw0 != sStart;
    sPhase = SC_HOME;
    sFrames = 0;
    sLeftEarly = 1;
    portAreaMapsJumped();
    marioStSystemLevel(0);
    *map = sSnap.map;
    *bero = sSnap.bero[0] != '\0' ? sSnap.bero : NULL;
    return 1;
}

void portScreeningAreaReset(void) {
    if (sPhase == SC_GOING) {
        sPhase = SC_IN;
        sFrames = 0;
        sOpen = 0;
    } else if (sPhase == SC_HOME) {
        snapPut();
        printf("[screening] %s: home, the file put back%s\n", kScenes[sScene].key,
               sMoved ? " (the scene played)" : "");
        fflush(stdout);
        if (sMoved) {
            watchedNow(sScene);
        } else if (!sLeftEarly) {
            portCoopNotice("That scene didn't start from here. Back to your seat.");
        }
        sPhase = SC_SPOT;
        sFrames = 0;
        sOpen = 0;
    }
}

void portScreeningSeq(int seq) {
    if (seq == SEQ_TITLE || seq == SEQ_LOAD || seq == SEQ_GAME_OVER) {
        endNow(seq == SEQ_GAME_OVER ? "Game Over" : "the title");
        sAsk = -1;
    }
}

int portScreeningLending(void) {
    if (sQuiet) {
        return 0;
    }
    if (sPhase == SC_GOING || sPhase == SC_IN || sPhase == SC_HOME || sPhase == SC_SPOT) {
        return PORT_LEND_MAP | PORT_LEND_WORDS | PORT_LEND_POUCH;
    }
    /* (the room itself, as the trophy room: one of the modes' maps, no quick resume or autosave in it) */
    return ROOM_HERE() ? PORT_LEND_MAP : 0;
}

/* home before the scene's end: its key-off and letterbox went with its room, not their undoing */
static void leftEarlyFix(void) {
    MarioWork* mp = marioGetPtr();
    /* (left in the middle of a scene: its key-off and its letterbox went with its room, not their undoing) */
    CameraEntry* cam = camGetPtr(CAMERA_3D);
    while (marioKeyOffChk() > 0) {
        marioKeyOn();
    }
    while (marioCtrlOffChk() > 0) {
        marioCtrlOn();
    }
    if (cam != NULL) {
        cam->viewport[0] = 0.0f;
        cam->viewport[1] = 0.0f;
        cam->viewport[2] = 608.0f;
        cam->viewport[3] = 480.0f;
        cam->scissor[0] = 0; /* (as aji_10's own viewport call leaves them: viewport, 0, 0, 608, 480) */
        cam->scissor[1] = 0;
        cam->scissor[2] = 608;
        cam->scissor[3] = 480;
    }
    if (sBattle) {
        /* (a battle's start: Mario readied for it, his partner's controls and its sounds' flag) */
        marioFBattlePost();
        mp->flags &= ~MARIO_FLAG_PRE_BATTLE_PHYSICS;
        partyCtrlOn();
        psndClearFlag(PSND_FLAG_SFX_WITH_BGM);
        sBattle = 0;
    }
    printf("[screening] left early: the controls and the picture's shape back\n");
    fflush(stdout);
    sFixed = 1;
}

/* home: who played, then (once Mario can move) where he sat, and his partners */
static void spotFrame(void) {
    MarioWork* mp = marioGetPtr();
    int i;
    if (gp == NULL || mp == NULL || seqGetSeq() != SEQ_GAME || seqCheckSeq() || gp->inBattle) {
        return;
    }
    sFrames++;
    if (mp->characterId != sSnap.character) {
        printf("[screening] %s again\n", sSnap.character == 0 ? "Mario" : "the pick");
        fflush(stdout);
        marioSetCharMode(sSnap.character);
    }
    if (sLeftEarly && !sFixed && sFrames == 20) {
        leftEarlyFix();
    }
    if (!fieldFree()) {
        if (sFrames > 600) {
            sPhase = SC_NONE; /* (somewhere else's scene: let it be) */
        }
        return;
    }
    if (strcmp(gp->currentMapName, sSnap.map) == 0) {
        PartyEntry* party;
        mp->position = sSnap.pos;
        mp->displayDirection = sSnap.dir;
        mp->displayDirectionTarget = sSnap.dir;
        for (i = 0; i < 2; i++) {
            if ((party = partyGetPtr(i == 0 ? marioGetPartyId() : marioGetExtraPartyId())) != NULL) {
                party->position = sSnap.pos; /* (a step to Mario's left, as Special places put it) */
                party->position.x -= 30.0f;
                party->position.z -= 10.0f;
            }
        }
    }
    for (i = 0; i < 2 && mp->characterId == 0; i++) {
        if (sSnap.party[i] > 0 && mp->currPartySlotId[i] < 0) {
            marioPartyEntry((PartyId)sSnap.party[i]);
        }
    }
    if (sLeftEarly && !sFixed) {
        leftEarlyFix(); /* (free before the 20th frame: the fix still to be seen to) */
    }
    printf("[screening] back in %s at %.0f %.0f %.0f\n", gp->currentMapName, sSnap.pos.x, sSnap.pos.y, sSnap.pos.z);
    fflush(stdout);
    sPhase = SC_NONE;
    sScene = -1;
}

/* tests: $TTYD_SCREENING_TEST=<scene> (its index or key) plays it once a game runs and Mario is free */
static void testFrame(void) {
    static int sAsked, sFreeFor;
    const char* env;
    int i;
    if (sAsked || !fieldFree()) {
        sFreeFor = 0;
        return;
    }
    if (++sFreeFor < 120) {
        return; /* (two seconds of the controls first: the tests' first steps, not a scene, take the room's start) */
    }
    env = getenv("TTYD_SCREENING_TEST");
    if (env == NULL || env[0] == '\0') {
        sAsked = 1;
        return;
    }
    sAsked = 1;
    for (i = 0; i < SCENES; i++) {
        if (strcmp(env, kScenes[i].key) == 0) {
            break;
        }
    }
    if (i == SCENES) {
        i = atoi(env);
    }
    printf("[screening] test: %s\n", portScreeningName(i));
    fflush(stdout);
    portScreeningRequest(i);
}

void portScreeningFrame(void) {
    testFrame();
    if (sOpen < OPEN_FRAMES && (sPhase == SC_IN || sPhase == SC_SPOT || sPhase == SC_NONE) && gp != NULL &&
        seqGetSeq() == SEQ_GAME && !seqCheckSeq()) {
        sOpen++;
    }
    switch (sPhase) {
    case SC_NONE:
        if (sAsk < 0) {
            return;
        }
        if (gp == NULL || (seqGetSeq() != SEQ_GAME && seqGetSeq() != SEQ_MAP_CHANGE)) {
            sAsk = -1; /* (the title, a Game Over: dropped) */
            return;
        }
        if (!fieldFree()) {
            return; /* (the programme's talk still closing) */
        }
        {
            const char* why = portScreeningRefusal(sAsk);
            if (why != NULL) {
                printf("[screening] dropped: %s\n", why);
                fflush(stdout);
                sAsk = -1;
                return;
            }
        }
        snapTake();
        sScene = sAsk;
        sAsk = -1;
        sPhase = SC_SHUT;
        sFrames = 0;
        return;
    case SC_SHUT:
        if (gp == NULL || seqGetSeq() != SEQ_GAME) {
            sPhase = SC_NONE;
            return;
        }
        if (++sFrames >= SHUT_FRAMES && fieldFree()) {
            snapTake(); /* (the file as it is now: the curtains' frames changed nothing, but Mario may have stepped) */
            start(sScene);
        }
        return;
    case SC_IN:
        if (gp == NULL || seqGetSeq() != SEQ_GAME || seqCheckSeq()) {
            return;
        }
        sFrames++;
        sMoved |= gp->gsw0 != sStart;
        if (!fieldFree() && ++sHeld >= HELD_PLAYED) {
            sMoved = 1;
        }
        if (sLeaveAsked) {
            sLeaveAsked = 0;
            sLeftEarly = 1;
            goHome("left");
            return;
        }
        if (stepFrame()) {
            return; /* (its start's steps still to come: no end yet) */
        }
        sFree = fieldFree() ? sFree + 1 : 0;
        if (sMoved && sFree >= END_FREE) {
            goHome("the scene is over");
        } else if (!sMoved && sFree >= IDLE_FREE) {
            goHome("the scene didn't start");
        }
        return;
    case SC_SPOT:
        if (gp == NULL || seqGetSeq() == SEQ_TITLE || seqGetSeq() == SEQ_LOAD) {
            sPhase = SC_NONE;
            return;
        }
        spotFrame();
        return;
    default:
        return;
    }
}
