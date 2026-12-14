/* Cook from the recipe book (port/include/port/recipe_cook.h): the setting, the list the item-select window shows
 * (src/manager/winmgr.c PORT_SELECT_RECIPE_BOOK) and Zess T.'s lines. Her side, the recipes and the cooking:
 * rels/gor/src/gor_01.c (pc_book_*). */
#include "port/recipe_cook.h"
#include "port/settings.h"
#include "port/tr.h"
#ifdef TTYD_BACKEND_AURORA
#include "port/postgame_extra.h" /* portGameLayout */
#endif

#include "version.h"
#include "mario/mariost.h"
#include "evt/evt_msg.h"

#include <stdio.h>
#include <string.h>

const char* portRecipeCookAnItem(const char* name, char* out, int size) {
    /* the game's own article rules (evt_msg.c evtMsgFmtStr: the name's gender and plural tags), as her own
     * "So you want me to cook a ...?" gets them: only where Zess T.'s line and the item names are one language
     * (the menu language's line, the release's text), else the name alone (ja, ko, zh and Italian: no article
     * marker in the game's either) */
    const char* marker = NULL;
    snprintf(out, (size_t)size, "%s", name != NULL ? name : "?");
#if VERSION >= VERSION_US
    {
        const int menu = portTrLanguage();
        const int game = gp != NULL ? (int)gp->language : -1;
        if (menu == 0 && (game == 1 || game == 6)) {
            marker = "<AN_ITEM>";
        } else if (menu == 1 && game == 2) {
            marker = "<einen_ITEM>"; /* ("brauche ich einen/eine/ein ...": the accusative) */
        } else if ((menu == 2 && game == 3) || (menu == 3 && game == 4)) {
            marker = "<un_ITEM>";
        }
        if (marker != NULL && name != NULL && size >= 64) {
            char buf[0xA00];
            snprintf(buf, sizeof(buf), "%s", marker);
            evtMsgFmtStr(buf, name);
            snprintf(out, (size_t)size, "%s", buf);
        }
    }
#endif
    return out;
}

int portRecipeCookOn(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("recipe_cook", 1, 0, 1);
    }
    return sOn != NULL && *sOn != 0;
}

/* --- the list --- */

static int sIds[PORT_RECIPE_COOK_MAX];
static unsigned char sGrey[PORT_RECIPE_COOK_MAX];
static int sCount;

void portRecipeCookSetList(const int* ids, const int* grey, int n) {
    int i;
    sCount = 0;
    for (i = 0; i < n && sCount < PORT_RECIPE_COOK_MAX; i++) {
        sIds[sCount] = ids[i];
        sGrey[sCount++] = (unsigned char)(grey != NULL && grey[i] != 0);
    }
}

int portRecipeCookListCount(void) {
    return sCount;
}

int portRecipeCookListAt(int i, int* grey) {
    if (i < 0 || i >= sCount) {
        return 0;
    }
    if (grey != NULL) {
        *grey = sGrey[i];
    }
    return sIds[i];
}

/* --- the choice --- */

const char* portRecipeCookChoice(const char* gameSelect) {
    static char sChoice[512];
    const char *tag, *close, *p, *rows[3];
    int lens[3], n = 0, def = 0, cancel = 0, width = 0, top = 0;
    if (gameSelect == NULL || (tag = strstr(gameSelect, "<select")) == NULL || (close = strchr(tag, '>')) == NULL) {
        return NULL;
    }
    if (sscanf(tag + 7, "%d %d %d %d", &def, &cancel, &width, &top) < 2 || cancel != 1 || def < 0 || def > 1) {
        return NULL; /* (Yes and No, No the cancel: anything else is not the choice this is made for) */
    }
    /* the rows: a line each after the tag */
    for (p = close + 1; *p != 0;) {
        const char* end = strchr(p, '\n');
        const int len = end != NULL ? (int)(end - p) : (int)strlen(p);
        if (len > 0) {
            if (n >= 2) {
                return NULL;
            }
            rows[n] = p;
            lens[n++] = len;
        }
        p += len;
        if (*p == '\n') {
            p++;
        }
    }
    if (n != 2) {
        return NULL;
    }
    rows[2] = portTrGame("From the recipe book");
    lens[2] = (int)strlen(rows[2]);
    /* Yes, the book, No (the cancel: B); the default as the game's (Yes); the width the game's own measure */
    snprintf(sChoice, sizeof(sChoice), "%.*s<select %d 2 %d %d>\n%.*s\n%.*s\n%.*s", (int)(tag - gameSelect),
             gameSelect, def == 1 ? 2 : 0, width, top, lens[0], rows[0], lens[2], rows[2], lens[1], rows[1]);
    return sChoice;
}

/* --- her lines --- */

const char* portRecipeCookSay(int which, const char* fmt, const char* a, const char* b, const char* c,
                              const char* end) {
    static char sOut[4][768];
    char text[640];
    const char* laid;
    which = which < 0 || which > 3 ? 0 : which;
    snprintf(text, sizeof(text), portTrGame(fmt), a != NULL ? a : "", b != NULL ? b : "", c != NULL ? c : "");
    laid = text;
#ifdef TTYD_BACKEND_AURORA
    if (PORT_GAME_ID[3] != 'J') {
        laid = portGameLayout(text, 30, 3);
    }
#endif
    snprintf(sOut[which], sizeof(sOut[which]), "%s%s", laid, end != NULL ? end : "");
    return sOut[which];
}
