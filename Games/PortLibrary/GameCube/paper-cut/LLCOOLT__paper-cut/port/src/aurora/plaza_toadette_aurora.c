/* Toadette back in Rogueport's plaza after the story (port/include/port/plaza_toadette.h). */
#include "port/plaza_toadette.h"
#include "port/postgame_extra.h"
#include "port/world_people.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mariost.h"
#include <stdio.h>

#define NAME "pc_plaza_piko"
/* npc_data.c's tribe for c_jpiko_p (情開キノピコ): the lessons' Toadette, her sizes and shadow */
#define TRIBE "\x8F\xEE\x8A\x4A\x83\x4C\x83\x6D\x83\x73\x83\x52"

static int sTalked; /* she has said her piece this run */

static int toadetteWanted(int id) {
    (void)id;
    return gp != NULL && swByteGet(GSW_STORY_PROGRESS) >= STORY_STG8_END_AFTER_THE_BATTLE;
}

static int toadetteStep(int id, int step, int answer, char* line, int lineSize, char* rows, int rowsSize, int* made) {
    static const char* const kFirst[] = {
        "Mario! Oh, it really is you! The last time I saw you was right here, when that Ultra Hammer came crashing "
        "down!",
        "And now you've gone and saved the whole world! Everybody in Rogueport is talking about you!",
        "I'm so happy to see you again! If you ever need a refresher lesson, you know where to find me!",
    };
    (void)id;
    (void)answer;
    (void)rows;
    (void)rowsSize;
    (void)made;
    if (sTalked) {
        snprintf(line, (size_t)lineSize, "%s", "Teehee! Seeing you around the plaza always makes my day, Mario!");
        printf("[toadette] talks again\n");
        fflush(stdout);
        return 0;
    }
    snprintf(line, (size_t)lineSize, "%s", kFirst[step < 2 ? step : 2]);
    printf("[toadette] talks: line %d\n", step);
    fflush(stdout);
    if (step >= 2) {
        sTalked = 1;
        return 0;
    }
    return 1;
}

void portPlazaToadetteInit(void) {
    /* (by the barrels under the water tower, a few steps from where the Ultra Hammer's chest fell (275 0 75) and
       she gave the lesson, facing the plaza: the search from that spot found it, 71 to spare in talk reach, off
       the way to the shop's door; kept as her spot, rows plaza_toadette_on and _rm) */
    static const PortPerson kToadette = {NAME, "gor_01", "c_jpiko_p", "S_1", TRIBE, 250.0f, 0.0f,
                                         toadetteWanted, toadetteStep, 0, 1, 0.0f, 0};
    static const PortPgText kTexts[] = {
        /* Goombella's Tattle of her (npc_tattles_aurora.c: an NPC's own, under its name) */
        {NAME,
         "That's the Toad girl who taught you the Ultra Hammer, right here in the plaza.<p>She came all the way "
         "back just to see you again. Aww! Somebody has a fan, Mario!<k>",
         1},
    };
    portPeopleAdd(&kToadette);
    portPgAddTexts(kTexts, (int)(sizeof(kTexts) / sizeof(kTexts[0])));
}
