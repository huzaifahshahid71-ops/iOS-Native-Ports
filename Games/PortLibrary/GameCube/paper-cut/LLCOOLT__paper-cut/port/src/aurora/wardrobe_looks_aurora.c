/* The Wardrobe's saved looks (port/include/port/wardrobe_looks.h): read from and written to the user
 * folder's wardrobe_looks.txt, one block a look:
 *
 *   look=<name>
 *   pick=<Play as pick>  costume=<0 none, else 1 + its index>  theme=<n>  pm64=<0 or 1>
 *   slots=<choice>:<own colour, hex>,...   (each Wardrobe slot in PORT_COSMETIC_* order)
 *
 * A slot a newer build adds is left as it is when an older look is worn. */
#include "port/wardrobe_looks.h"
#include "port/brothers.h"
#include "port/cosmetics.h"
#include "port/costume.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/luigi.h"
#include "port/pm64.h"
#include "port/pm64_media.h"
#include "port/practice.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SLOTS_MAX 48

typedef struct {
    char name[PORT_LOOK_NAME];
    int pick, costume, theme, pm64;
    int slots;
    int choice[SLOTS_MAX];
    int rgb[SLOTS_MAX];
} Look;

static Look sLooks[PORT_LOOKS_MAX];
static int sCount = -1; /* -1: not read yet */
static int sLast = -1;

static void path(char* out, size_t size) {
    snprintf(out, size, "%s/wardrobe_looks.txt", portPracticeUserDir());
}

static void readLooks(void) {
    char p[512], line[1024];
    FILE* f;
    if (sCount >= 0) {
        return;
    }
    sCount = 0;
    path(p, sizeof(p));
    if ((f = portFopen(p, "r")) == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        char* eq = strchr(line, '=');
        char* v;
        Look* l = sCount > 0 ? &sLooks[sCount - 1] : NULL;
        line[strcspn(line, "\r\n")] = '\0';
        if (eq == NULL) {
            continue;
        }
        *eq = '\0';
        v = eq + 1;
        if (!strcmp(line, "look")) {
            if (sCount >= PORT_LOOKS_MAX) {
                break;
            }
            l = &sLooks[sCount++];
            memset(l, 0, sizeof(*l));
            snprintf(l->name, sizeof(l->name), "%s", v);
        } else if (l == NULL) {
            continue;
        } else if (!strcmp(line, "pick")) {
            l->pick = atoi(v);
        } else if (!strcmp(line, "costume")) {
            l->costume = atoi(v);
        } else if (!strcmp(line, "theme")) {
            l->theme = atoi(v);
        } else if (!strcmp(line, "pm64")) {
            l->pm64 = atoi(v) != 0;
        } else if (!strcmp(line, "slots")) {
            l->slots = 0;
            while (*v != '\0' && l->slots < SLOTS_MAX) {
                char* end;
                const long c = strtol(v, &end, 10);
                if (end == v || *end != ':') {
                    break; /* (a hand-edited line: what was read so far is kept) */
                }
                l->choice[l->slots] = (int)c;
                l->rgb[l->slots] = (int)strtol(end + 1, &v, 16);
                l->slots++;
                v += *v == ',';
            }
        }
    }
    fclose(f);
}

static void writeLooks(void) {
    char p[512];
    FILE* f;
    int i, s;
    path(p, sizeof(p));
    if ((f = portFileWriteOpen(p, "w")) == NULL) {
        return;
    }
    for (i = 0; i < sCount; i++) {
        const Look* l = &sLooks[i];
        fprintf(f, "look=%s\npick=%d\ncostume=%d\ntheme=%d\npm64=%d\nslots=", l->name, l->pick, l->costume,
                l->theme, l->pm64);
        for (s = 0; s < l->slots; s++) {
            fprintf(f, "%s%d:%06x", s ? "," : "", l->choice[s], (unsigned)l->rgb[s] & 0xFFFFFFu);
        }
        fprintf(f, "\n");
    }
    portFileWriteClose(f, p);
}

/* the look worn now into l (its name kept) */
static void take(Look* l) {
    const int* pick = portSettingsFind("playable_luigi");
    int s;
    l->pick = pick != NULL ? *pick : portPlayAs();
    l->costume = portCostumeCurrent();
    l->theme = portCosmeticsTheme();
    l->pm64 = portPm64MarioLookOn() != 0;
    l->slots = portCosmeticsSlotCount() < SLOTS_MAX ? portCosmeticsSlotCount() : SLOTS_MAX;
    for (s = 0; s < l->slots; s++) {
        const int own = portCosmeticsSlotOwnRgb(s);
        l->choice[s] = portCosmeticsChoice(s);
        l->rgb[s] = own >= 0 ? own : (int)portCosmeticsSlotRgb(s);
    }
}

int portLooksCount(void) {
    readLooks();
    return sCount;
}

const char* portLooksName(int i) {
    readLooks();
    return i >= 0 && i < sCount ? sLooks[i].name : "";
}

int portLooksPick(int i) {
    readLooks();
    return i >= 0 && i < sCount && sLooks[i].pick > 0 && sLooks[i].pick < PORT_PLAY_AS_COUNT
               ? sLooks[i].pick
               : 0; /* (a pick not offered: Mario's) */
}

int portLooksLast(void) {
    readLooks();
    return sLast < sCount ? sLast : -1;
}

int portLooksSaveNew(void) {
    Look* l;
    int n, i, used;
    readLooks();
    if (sCount >= PORT_LOOKS_MAX) {
        return -1;
    }
    l = &sLooks[sCount];
    memset(l, 0, sizeof(*l));
    /* "Look <n>": the first number no other look's name has */
    for (n = 1;; n++) {
        snprintf(l->name, sizeof(l->name), "Look %d", n);
        for (used = 0, i = 0; i < sCount; i++) {
            used |= !strcmp(sLooks[i].name, l->name);
        }
        if (!used) {
            break;
        }
    }
    take(l);
    sLast = sCount++;
    writeLooks();
    printf("[wardrobe] look %d saved: %s (pick %d, costume %d)\n", sLast + 1, l->name, l->pick, l->costume);
    fflush(stdout);
    return sLast;
}

void portLooksSaveOver(int i) {
    readLooks();
    if (i >= 0 && i < sCount) {
        take(&sLooks[i]);
        sLast = i;
        writeLooks();
    }
}

void portLooksRename(int i, const char* name) {
    readLooks();
    if (i >= 0 && i < sCount && name != NULL && name[0] != '\0') {
        snprintf(sLooks[i].name, sizeof(sLooks[i].name), "%s", name);
        sLooks[i].name[strcspn(sLooks[i].name, "\r\n")] = '\0';
        writeLooks();
    }
}

void portLooksDelete(int i) {
    readLooks();
    if (i < 0 || i >= sCount) {
        return;
    }
    memmove(&sLooks[i], &sLooks[i + 1], sizeof(Look) * (size_t)(sCount - i - 1));
    sCount--;
    sLast = sLast == i ? -1 : sLast > i ? sLast - 1 : sLast;
    writeLooks();
}

/* the Play as pick can change now as the settings page would change it: not online (the host's pick
 * is everyone's), in a replay or in Brothers mode (no pick then) */
static int pickFree(void) {
    return !portReplayActive() && !portStateSyncOn() && !portBrothersSetting();
}

const char* portLooksWear(int i) {
    const Look* l;
    const char* why = NULL;
    int* pick;
    int s;
    readLooks();
    if (i < 0 || i >= sCount) {
        return "No saved look.";
    }
    l = &sLooks[i];
    for (s = 0; s < l->slots && s < portCosmeticsSlotCount(); s++) {
        portCosmeticsSetSlot(s, l->choice[s], l->rgb[s]);
    }
    portCosmeticsSetTheme(l->theme);
    /* (a costume not unlocked on this file isn't worn: set, its row named it while nothing was drawn, the "(in part)"
       look after a restart, test infra #9 ti9wW_6 02_koopa_worn; said below) */
    portCostumeSet(l->costume > 0 && l->costume <= portCostumeCount() && portCostumeUnlocked(l->costume - 1)
                       ? l->costume
                       : 0);
    if (portPm64Linked() != PM64_NONE) {
        portPm64MarioLookSet(l->pm64);
    }
    pick = portSettingsFind("playable_luigi");
    if (pick != NULL && *pick != l->pick && l->pick >= 0 &&
        l->pick < PORT_PLAY_AS_COUNT) { /* (a look saved with a pick not offered now: its colours, Play as kept) */
        if (pickFree()) {
            *pick = l->pick;
        } else {
            why = "Worn, but Play as stays as it is here (online, a replay or Brothers mode).";
        }
    }
    portSettingsSave();
    if (why == NULL && l->costume > 0 && !portCostumeUnlocked(l->costume - 1)) {
        why = "Worn, but its costume isn't unlocked on this file yet.";
    }
    sLast = i;
    printf("[wardrobe] look %d worn: %s%s\n", i + 1, l->name, why != NULL ? " (in part)" : "");
    fflush(stdout);
    return why;
}
