/* The clue notebook (port/include/port/clue_notebook.h). */
#include "port/clue_notebook.h"
#include "port/discover.h"
#include "port/qol.h"
#include "port/save_words.h"
#include "port/settings.h"
#include "driver/swdrv.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include <stdio.h>
#include <string.h>

/* Each clue: its group (English), the message tag and the room whose message file has it, and the pages of it that
 * are the clue (the English text's: 0 the first; -1 to the end). A clue's flag is its place here, so the table only
 * ever grows at its end. */
static const struct {
    const char* group;
    const char* tag;
    const char* file;
    int first, last;
} kClues[] = {
    /* Merlon's omen, as his crystal shows it (the verse alone) */
    {"Merlon's omen", "powerup_ev_02", "gor_02", 2, 3},
    /* the Puni elder, on what lies at the Great Tree's bottom */
    {"The Great Tree", "stg2_mri_e15_14", "mri_01", 2, 3},
    /* the Excess Express: the threat, then what the passengers and crew say */
    {"The Excess Express", "stg6_rsh_pro_03", "rsh_02", 0, -1},
    {"The Excess Express", "stg6_rsh_117", "rsh_02", 0, 2},
    {"The Excess Express", "stg6_rsh_111", "rsh_04", 1, 4},
    {"The Excess Express", "stg6_rsh_122", "rsh_02", 0, 0},
    {"The Excess Express", "stg6_rsh_169_04", "rsh_04", 0, 4},
    /* the X-Naut Fortress: the memo with the code of the day */
    {"The X-Naut Fortress", "stg7_aji_33", "aji_09", 0, -1},
    /* the Palace of Shadow's Riddle Tower: each room's plate */
    {"The Riddle Tower", "stg8_las_36", "las_11", 0, -1},
    {"The Riddle Tower", "stg8_las_37", "las_12", 0, -1},
    {"The Riddle Tower", "stg8_las_38", "las_13", 0, -1},
    {"The Riddle Tower", "stg8_las_39", "las_14", 0, -1},
    {"The Riddle Tower", "stg8_las_40", "las_15", 0, -1},
    {"The Riddle Tower", "stg8_las_41", "las_16", 0, -1},
    {"The Riddle Tower", "stg8_las_42", "las_17", 0, -1},
    {"The Riddle Tower", "stg8_las_43", "las_18", 0, -1},
};
#define CLUES ((int)(sizeof(kClues) / sizeof(kClues[0])))
#if !defined(__cplusplus)
_Static_assert(PORT_GSWF_CLUE_NOTEBOOK_FIRST + CLUES - 1 <= PORT_GSWF_CLUE_NOTEBOOK_LAST, "clues fit");
#endif

int portClueNotebookOn(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("clue_notebook", 1, 0, 1);
    }
    return sOn != NULL && *sOn != 0;
}

static int game(void) {
    return gp != NULL && pouchGetPtr() != NULL;
}

void portClueRead(const char* tag) {
    int i;
    if (tag == NULL || !game()) {
        return;
    }
    if (strcmp(tag, "powerup_ev_03") == 0) {
        tag = "powerup_ev_02"; /* (the same omen, told again) */
    }
    for (i = 0; i < CLUES; i++) {
        if (strcmp(kClues[i].tag, tag) == 0) {
            if (!swGet(PORT_GSWF_CLUE_NOTEBOOK_FIRST + i)) {
                swSet(PORT_GSWF_CLUE_NOTEBOOK_FIRST + i);
                printf("[clues] %s read: %s (%s)\n", kClues[i].group, tag, kClues[i].file);
                fflush(stdout);
                portDiscoverReady("clue_notebook");
            }
            return;
        }
    }
}

int portClueCount(void) {
    return CLUES;
}

const char* portClueGroup(int i) {
    return i >= 0 && i < CLUES ? kClues[i].group : "";
}

int portClueIsRead(int i) {
    return i >= 0 && i < CLUES && game() && swGet(PORT_GSWF_CLUE_NOTEBOOK_FIRST + i);
}

void portClueText(int i, char* out, int size) {
    /* kept once read from the disc (each clue's room's file is read once, not every frame the page is up) */
    static char sText[CLUES][640];
    static signed char sLanguage[CLUES];
    static unsigned char sHave[CLUES];
    int english;
    if (size <= 0) {
        return;
    }
    out[0] = 0;
    if (i < 0 || i >= CLUES || !game()) {
        return;
    }
    if (!sHave[i] || sLanguage[i] != (signed char)gp->language) {
        /* (the clue's own pages in English; another language's pages may break elsewhere: the whole message) */
        english = PORT_GAME_ID[3] != 'J' && gp->language == 0;
        portMapMessagePages(kClues[i].file, kClues[i].tag, english ? kClues[i].first : 0, english ? kClues[i].last : -1,
                            sText[i], (int)sizeof(sText[i]));
        sLanguage[i] = (signed char)gp->language;
        sHave[i] = sText[i][0] != 0;
    }
    snprintf(out, (size_t)size, "%s", sText[i]);
}
