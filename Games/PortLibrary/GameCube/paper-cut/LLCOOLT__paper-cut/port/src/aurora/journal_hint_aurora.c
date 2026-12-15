/* The Journal's "where next?" hint (port/include/port/journal_hint.h): on the
 * Start menu's Journal tab the help box says Y gives a hint; Y shows where
 * the story goes next: the area of the first step of the story past where it
 * is now (story_hints.inc, from include/evt/evt_story.h), named as the game
 * names it in its own language (menu_monosiri_<area>), and with the menus in
 * English the step's name too. Nothing is shown until it is asked for. */
#include "port/journal_hint.h"
#include "port/pause_settings.h"
#include "port/place_names.h"
#include "driver/msgdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mariost.h"
#include "port/tr.h"
#include <stdio.h>
#include <string.h>

typedef struct StoryStep {
    short value;
    const char* area;
    const char* name;
} StoryStep;

#include "story_hints.inc"

/* the first step past value whose area the game names (not the prologue's
 * house, Bowser's interludes or the credits), or NULL at the story's end */
static const StoryStep* nextStep(int value) {
    size_t i;
    for (i = 0; i < sizeof(kStorySteps) / sizeof(kStorySteps[0]); i++) {
        const StoryStep* s = &kStorySteps[i];
        if (s->value > value && strcmp(s->area, "aaa") != 0 && strcmp(s->area, "kpa") != 0 &&
            strcmp(s->area, "end") != 0) {
            return s;
        }
    }
    return NULL;
}

int portJournalNextStep(const char** area, const char** name) {
    const StoryStep* s = gp != NULL ? nextStep(swStoryPeek()) : NULL;
    if (s == NULL) {
        return 0;
    }
    *area = s->area;
    *name = s->name;
    return 1;
}

const char* portJournalHintMsg(const char* tag) {
    static char sText[512];
    char raw[512];
    if (strcmp(tag, "pc_menu_kiroku") == 0) {
        /* how to ask for a hint first (the box shows two lines), then the
         * Journal tab's own help */
        portPauseWrap(portTrGame("{Y}: a hint for where to go next."), raw, sizeof(raw));
        snprintf(sText, sizeof(sText), "%s\n%s", raw, msgSearch("msg_menu_kiroku"));
        return sText;
    }
    if (strcmp(tag, "pc_menu_hint") == 0) {
        const StoryStep* s = gp != NULL ? nextStep(swStoryPeek()) : NULL;
        char tagArea[40];
        if (s == NULL) {
            portPauseWrap(portTrGame("The story is over: go wherever you like."), sText, sizeof(sText));
            return sText;
        }
        snprintf(tagArea, sizeof(tagArea), "menu_monosiri_%s", s->area);
        {
            /* the step's name after the place: in the menu's language (where it has one; else none), and not
               when it is the place again ("Rogueport (Rogueport)") */
            /* (the remake's name where "remake_place_names" renames it, as the banner and the partner hint) */
            const char* remake = portPlaceNameRemakeArea(s->area);
            char place[96], step[96];
            snprintf(place, sizeof(place), "%s", remake != NULL ? portTrGame(remake) : msgSearch(tagArea));
            snprintf(step, sizeof(step), "%s", portTrGame(s->name));
            if ((portTrLanguage() == 0 || strcmp(step, s->name) != 0) && strcmp(step, place) != 0) {
                snprintf(raw, sizeof(raw), "%s %s (%s)", portTrGame("Where next:"), place, step);
            } else {
                snprintf(raw, sizeof(raw), "%s %s", portTrGame("Where next:"), place);
            }
        }
        portPauseWrap(raw, sText, sizeof(sText));
        return sText;
    }
    return NULL;
}
