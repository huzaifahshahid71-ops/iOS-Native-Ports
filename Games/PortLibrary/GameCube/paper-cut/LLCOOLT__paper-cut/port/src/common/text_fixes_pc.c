/* Text fixes (port/include/port/text_fixes.h): the original English text's slips that the remake corrected, each a
 * small piece of a line swapped while the line still holds the original piece. */
#include "port/text_fixes.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "port/settings.h"
#include "evt/evt_cmd.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"

/* Koopie Koo after the game (nok_01, stg1_nok_78_01): the US file holds her chapter 8 line under the tag, known by
 * its FNV-1a hash (never the text); her post-game line in its place, Paper Cut's own words for the Japanese line's
 * (Koops seems grown-up now, though she misses the old wimpy Koops a little) */
#define KOOPIE_US_HASH 0xD8ECD54Au
static const char kKoopieLine[] = "Koops has gotten so grown-up\nlately...<wait 250> He's actually\nkind of dreamy now!\n<k>\n"
                                  "<p>\n...But I kind of miss the old\nwimpy Koops, too. <icon HM 0.6 -20 31 0> \n<k>";

/* each fix: the tag, the original English piece, the piece in its place (a tag may have several, applied in order) */
static const struct {
    const char* tag;
    const char* from;
    const char* to;
} kFixes[] = {
    /* Rawk Hawk: Attack 4, Defense 0 (the Japanese text and the European release's English and translations) */
    {"btl_hlp_champion", "Attack is 3,\nand Defense is 1.", "Attack is 4,\nand Defense is 0."},
    {"menu_enemy_142", "Attack: 3\nDefense: 1\n", "Attack: 4\nDefense: 0\n"},
    /* the Red Spike Top: Defense 4 (rels/tou2/src/unit/unit_crimson_togemet.c: 4 against all but fire and
       explosions) */
    {"btl_hlp_crimson_togemet", "Defense is a whopping 5.", "Defense is a whopping 4."},
    {"menu_enemy_191", "Attack: 3\nDefense: 5\n", "Attack: 3\nDefense: 4\n"},
    /* the Dark Lakitu and the Sky-Blue Spiny: the Japanese text's Spiny Eggs (the plain Lakitu's Tattle says so) */
    {"btl_hlp_hyper_jyugem", "by throwing pipes at you.", "by throwing Spiny Eggs."},
    {"btl_hlp_hyper_jyugem", "holding up a pipe\n", "holding up an egg\n"},
    {"btl_hlp_hyper_jyugem", "the pipes it\n", "the eggs it\n"},
    {"menu_enemy_186", "It throws pipes at you\n", "It throws Spiny Eggs\n"},
    {"btl_hlp_hyper_togezo", "It appeared from a pipe\n", "It hatched from a Spiny Egg\n"},
    {"menu_enemy_173", "Spawned from a pipe thrown\nby Dark Lakitu, it will\ncharge at you. When it's\nballed up, your attacks\n",
     "Spawned from a Spiny Egg\nthrown by Dark Lakitu, it\nwill charge at you. When\nit's balled up, your\nattacks "},
    /* the Koopa Troopa: Max HP 4, Attack 2, Defense 1 (rels/hei/src/unit/unit_nokonoko.c), a page as the others' */
    {"btl_hlp_nokonoko", "Gotta respect the longevity!\n<k>\n",
     "Gotta respect the longevity!\n<k>\n<p>\nMax HP is 4, Attack is 2,\nand Defense is 1.\n<k>\n"},
    /* Freddy back to normal (usu_00's 村人Ａ, its tag in Shift-JIS): his name, as his Tattle as a pig says */
    {"\x91\xBA\x90\x6C\x82\x60", "That's Gloomer of", "That's Freddy of"},
    /* Pine T. Jr.'s e-mail (the Japanese text's ブーブー: Toad Town's Li'l Oinks) */
    {"irai_mail_01", "\nBubu in Toad Town.", "\nLi'l Oinks in Toad Town."},
    /* the Hide-and-Seek Koopa's e-mail (the Japanese text's Crystal Palace, as every translation has it) */
    {"irai_mail_00", "called Goomstar Temple.", "called the Crystal Palace."},
};
#define FIX_COUNT (sizeof(kFixes) / sizeof(kFixes[0]))

/* each tag's slot: its first fix's index (Koopie Koo's line: FIX_COUNT), for the log and the made lines */
static int* sOn;         /* the switch (text_fixes) */
static unsigned sLogged; /* (each tag's "[text-fix]" line once) */
static struct {
    unsigned source; /* the hash of the text it was made from */
    char* fixed;
} sMade[FIX_COUNT];

static int on(void) {
    if (sOn == NULL) {
        sOn = portSettingsDeclare(PORT_TEXT_FIXES_KEY, 1, 0, 1);
    }
    return *sOn != 0;
}

static unsigned fnv1a(const char* s) {
    unsigned h = 0x811C9DC5u;
    for (; *s != '\0'; s++) {
        h = (h ^ (unsigned char)*s) * 0x01000193u;
    }
    return h;
}

static int tagSlot(const char* tag) {
    size_t i;
    if (strcmp(tag, "stg1_nok_78_01") == 0) {
        return (int)FIX_COUNT;
    }
    for (i = 0; i < FIX_COUNT; i++) {
        if (strcmp(tag, kFixes[i].tag) == 0) {
            return (int)i;
        }
    }
    return -1;
}

static void logOnce(int slot, const char* tag, const char* what) {
    if (!(sLogged & (1u << slot))) {
        sLogged |= 1u << slot;
        printf("[text-fix] %s: %s\n", tag, what);
        fflush(stdout);
    }
}

/* text with every piece of tag's fixes swapped (NULL: none of them there) */
static char* applyFixes(const char* tag, const char* text) {
    size_t i, need = strlen(text) + 1;
    char* out;
    int any = 0;
    for (i = 0; i < FIX_COUNT; i++) {
        if (strcmp(tag, kFixes[i].tag) == 0 && strstr(text, kFixes[i].from) != NULL) {
            any = 1;
            if (strlen(kFixes[i].to) > strlen(kFixes[i].from)) {
                need += strlen(kFixes[i].to) - strlen(kFixes[i].from);
            }
        }
    }
    if (!any) {
        return NULL;
    }
    out = (char*)malloc(need);
    if (out == NULL) {
        return NULL;
    }
    strcpy(out, text);
    for (i = 0; i < FIX_COUNT; i++) {
        char* at;
        size_t from, to;
        if (strcmp(tag, kFixes[i].tag) != 0 || (at = strstr(out, kFixes[i].from)) == NULL) {
            continue;
        }
        from = strlen(kFixes[i].from);
        to = strlen(kFixes[i].to);
        memmove(at + to, at + from, strlen(at + from) + 1);
        memcpy(at, kFixes[i].to, to);
    }
    return out;
}

const char* portTextFixesMsg(const char* tag, const char* text) {
    int slot;
    unsigned hash;
    char* fixed;
    if (tag == NULL || text == NULL || (slot = tagSlot(tag)) < 0) {
        return text;
    }
    if (!on()) {
        logOnce(slot, tag, "switched off");
        return text;
    }
    hash = fnv1a(text);
    if (slot == (int)FIX_COUNT) {
        if (hash != KOOPIE_US_HASH) {
            return text; /* (not the US file's stand-in: the European disc's line, a translation's, a pack's) */
        }
        logOnce(slot, tag, "fixed");
        return kKoopieLine;
    }
    if (sMade[slot].fixed == NULL || sMade[slot].source != hash) {
        fixed = applyFixes(tag, text);
        if (fixed == NULL) {
            return text; /* (the original pieces aren't there: corrected, translated or a pack's) */
        }
        /* (an earlier text's fixed line is kept, not freed: a window may still be showing it) */
        sMade[slot].source = hash;
        sMade[slot].fixed = fixed;
    }
    logOnce(slot, tag, "fixed");
    return sMade[slot].fixed;
}

int portEvtTextFixes(struct EventEntry* event, int isFirstCall) {
    (void)isFirstCall;
    evtSetValue(event, event->args[0], on() ? 1 : 0);
    return EVT_RETURN_DONE;
}
