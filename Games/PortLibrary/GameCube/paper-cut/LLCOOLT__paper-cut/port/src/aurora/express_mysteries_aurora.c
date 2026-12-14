/* Excess Express mysteries (port/include/port/express_mysteries.h; ballot 2 #5).
 *
 * After Chapter 6 (STORY_STG6_57_A_MAIL_FROM_PEACH), when the setting is on (off by default, not online or in a
 * replay), places an Express Detective in rsh_02* and two witnesses in rsh_03* and rsh_04* using
 * portPeopleAdd (world_people_aurora.c). Each mystery is tracked in GSW_EXPRESS_MYSTERY (bits 0..2: mystery
 * index 0..2, bits 3..4: step 0..3, bit 5: solved on this ride) and GSWF_EXPRESS_MYSTERY (first-time solve). */
#include "port/express_mysteries.h"
#include "port/replay.h"
#include "port/save_words.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/world_people.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"

#include <stdio.h>
#include <string.h>

#define MYSTERY_COUNT 3

_Static_assert(PORT_GSW_EXPRESS_MYSTERY_FIRST <= PORT_GSW_EXPRESS_MYSTERY_LAST, "save_words.h");
_Static_assert(PORT_GSWF_EXPRESS_MYSTERY_FIRST + MYSTERY_COUNT - 1 <= PORT_GSWF_EXPRESS_MYSTERY_LAST,
               "save_words.h");

int portExpressMysteriesOn(void) {
    int* v = portSettingsDeclare(PORT_EXPRESS_MYSTERIES_KEY, 0, 0, 1);
    return v != NULL && *v != 0 && !portStateSyncOn() && !portReplayActive();
}

static int mysteriesReady(int id) {
    (void)id;
    return portExpressMysteriesOn() && gp != NULL &&
           swByteGet(GSW_STORY_PROGRESS) >= STORY_STG6_57_A_MAIL_FROM_PEACH;
}

static int currentMystery(void) {
    const u8 raw = (u8)swByteGet(PORT_GSW_EXPRESS_MYSTERY_FIRST);
    int m = raw & 7;
    if (m >= MYSTERY_COUNT) {
        m = 0;
    }
    return m;
}

static int currentStep(void) {
    return (swByteGet(PORT_GSW_EXPRESS_MYSTERY_FIRST) >> 3) & 3;
}

static void setMysteryState(int mystery, int step) {
    const u8 val = (u8)((mystery & 7) | ((step & 3) << 3));
    swByteSet(PORT_GSW_EXPRESS_MYSTERY_FIRST, val);
}

static void advanceNextMystery(int solvedMystery) {
    int next = (solvedMystery + 1) % MYSTERY_COUNT;
    int i;
    swSet(PORT_GSWF_EXPRESS_MYSTERY_FIRST + solvedMystery);
    for (i = 0; i < MYSTERY_COUNT; i++) {
        const int cand = (solvedMystery + 1 + i) % MYSTERY_COUNT;
        if (!swGet(PORT_GSWF_EXPRESS_MYSTERY_FIRST + cand)) {
            next = cand;
            break;
        }
    }
    setMysteryState(next, 0);
}

/* id 0: Express Detective in rsh_02*, id 1: Dining Car Witness in rsh_03*, id 2: Front Car Witness in rsh_04* */
static int mysteryStep(int id, int step, int answer, char* line, int lineSize, char* rows, int rowsSize, int* made) {
    const int m = currentMystery();
    const int st = currentStep();
    (void)made;
    rows[0] = '\0';

    if (id == 0) {
        if (step == 0) {
            if (m == 0) {
                if (st == 0) {
                    snprintf(line, lineSize,
                             "Excuse me, Mario! The conductor's timetable went missing on this run. "
                             "Could you ask around the dining car and the front car?");
                } else if (st == 1) {
                    snprintf(line, lineSize,
                             "So someone hurried toward the front car with a folded paper? "
                             "Check the front car next!");
                } else {
                    snprintf(line, lineSize,
                             "You found the timetable! Thank you, Mario. Please take these 30 coins "
                             "for solving the case!");
                    pouchAddCoin(30);
                    advanceNextMystery(0);
                }
            } else if (m == 1) {
                if (st < 2) {
                    snprintf(line, lineSize,
                             "A passenger's trunk is locked with a 3-digit code! "
                             "Folks in the dining car and front car might remember the numbers.");
                } else {
                    snprintf(line, lineSize,
                             "Do you know the 3-digit combination for the locked trunk?");
                    snprintf(rows, rowsSize, "3-1-4|2-7-1|4-2-0");
                    return 1;
                }
            } else {
                if (st == 0) {
                    snprintf(line, lineSize,
                             "Someone's been whistling in the corridor at odd hours. "
                             "Ask in the dining car and front car if anyone saw who it is.");
                } else if (st == 1) {
                    snprintf(line, lineSize,
                             "A floating shadow headed toward the front car? Keep following that lead!");
                } else {
                    snprintf(line, lineSize,
                             "A stowaway Boo playing pranks! Case closed, Mario. Here are 30 coins "
                             "for your trouble!");
                    pouchAddCoin(30);
                    advanceNextMystery(2);
                }
            }
            return 0;
        }
        /* step 1 for mystery 1 combination choice */
        if (answer == 0) {
            snprintf(line, lineSize,
                     "Click! 3-1-4 opened the trunk! Thank you, Mario. Here are 30 coins for your help!");
            pouchAddCoin(30);
            advanceNextMystery(1);
        } else {
            snprintf(line, lineSize, "Hmm, that didn't open it. Double-check the clues in the other cars!");
        }
        return 0;
    }

    if (id == 1) {
        if (m == 0) {
            snprintf(line, lineSize,
                     "I saw a passenger in a hurry grab a folded timetable off the counter and head "
                     "toward the front car!");
            if (st < 1) {
                setMysteryState(m, 1);
            }
        } else if (m == 1) {
            snprintf(line, lineSize,
                     "The owner of that trunk said the first digit is 3, and the second digit is 1.");
            if (st < 1) {
                setMysteryState(m, 1);
            }
        } else {
            snprintf(line, lineSize,
                     "I heard a spooky whistle right outside, then saw a pale shadow drift toward "
                     "the front car!");
            if (st < 1) {
                setMysteryState(m, 1);
            }
        }
        return 0;
    }

    /* id == 2: front car (rsh_04*) */
    if (m == 0) {
        if (st >= 1) {
            snprintf(line, lineSize,
                     "Oh! Is this the conductor's timetable? I thought it was a souvenir menu! "
                     "Please take it back to the detective.");
            setMysteryState(m, 2);
        } else {
            snprintf(line, lineSize, "I just got here from the dining car. Did someone drop something?");
        }
    } else if (m == 1) {
        if (st >= 1) {
            snprintf(line, lineSize,
                     "Oh, the locked trunk? The last digit of the code is 4! Tell the detective!");
            setMysteryState(m, 2);
        } else {
            snprintf(line, lineSize, "I heard someone forgot a 3-digit trunk code. Maybe the dining car knows?");
        }
    } else {
        if (st >= 1) {
            snprintf(line, lineSize,
                     "Heehee! Caught me! I was just whistling to pass the ride. I'll behave, "
                     "let the detective know!");
            setMysteryState(m, 2);
        } else {
            snprintf(line, lineSize, "Boo? Who said anything about a Boo?");
        }
    }
    return 0;
}

/* the game's tribes (their Shift-JIS names), so the game's NPC code has its sizes and shadow: a blue Toad for the
 * detective, a Toad and a pink Toadette for the witnesses (a NULL tribe placed nobody) */
#define TOAD "\x83\x4C\x83\x6D\x83\x73\x83\x49"                         /* the Toad */
#define TOAD_BLUE "\x83\x4C\x83\x6D\x83\x73\x83\x49\x90\xC2"            /* the blue Toad */
#define TOADETTE_PINK "\x83\x4C\x83\x6D\x83\x73\x83\x49\x8F\x97\x93\x8D" /* the pink Toadette */

void portExpressMysteriesInit(void) {
    static const PortPerson kDetective = {"pc_rsh_det", "rsh_02*", "c_kinopio_b", "KNP_S_1", TOAD_BLUE, 0.0f, 35.0f,
                                          mysteriesReady, mysteryStep, 0, 0, 0.0f, 0};
    static const PortPerson kWitness1 = {"pc_rsh_wit1", "rsh_03*", "c_kinopio", "KNP_S_1", TOAD, 0.0f, 35.0f,
                                         mysteriesReady, mysteryStep, 1, 0, 0.0f, 0};
    static const PortPerson kWitness2 = {"pc_rsh_wit2", "rsh_04*", "c_kinopiko_p", "KNF_S_1", TOADETTE_PINK, 0.0f,
                                         35.0f, mysteriesReady, mysteryStep, 2, 0, 0.0f, 0};
    portPeopleAdd(&kDetective);
    portPeopleAdd(&kWitness1);
    portPeopleAdd(&kWitness2);
}
