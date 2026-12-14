/* Guard notes in the Tattle Log (port/include/port/guard_notes.h): the moves seen, kept in <user>/guard_notes.txt,
 * and their window beside a Tattle card in the Journal. */
#include "port/guard_notes.h"
#include "port/discover.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/heads_up.h"
#include "port/labs.h"
#include "port/menu_tap.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "battle/battle.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "battle/battle_database_common.h"
#include "battle/battle_unit.h"
#include "battle/battle_weapon_power.h"
#include "mario/mariost.h"
#include <dolphin/pad.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern BattleUnitType* battle_monosiri_same_tbl[]; /* battle_monosiri.c: the Tattle Log's groups */

#define NOTES_MAX 1024

static PortGuardNote sNotes[NOTES_MAX];
static int sCount, sRead, sDirty;

int portGuardNotesOn(void) {
    const int* v = portSettingsFind("guard_notes");
    return (v == NULL || *v != 0) && portLabOn("guard_notes");
}

/* --- the signature (gen_guard_notes.py's, the same numbers in the same order) --- */

static unsigned fnvWord(unsigned h, int v) {
    unsigned u = (unsigned)v;
    int i;
    for (i = 0; i < 4; i++) {
        h ^= (u >> (8 * i)) & 0xFFu;
        h *= 0x01000193u;
    }
    return h;
}

static int powerWord(WeaponPowerFn fn, const u32* work) {
    if (fn == NULL) {
        return -2;
    }
    return fn == weaponGetPowerDefault ? (int)(s32)work[0] : -1;
}

unsigned portGuardNotesSignature(const BattleWeapon* w) {
    /* the 46 status bytes, sleepChance .. fpRegenStrength: the chances unsigned, the times and strengths signed
       (battle_database_common.h's types) */
    static const unsigned char kSigned[46] = {
        0, 1, 0, 1, 0, 1, 0, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 0,
        1, 1, 0, 1, 1, 0, 1, 1, 1, 0, 1, 0, 1, 0, 0, 1, 1, 0, 1, 1, 1, 1, 1};
    const unsigned char* st = (const unsigned char*)&w->sleepChance;
    unsigned h = 0x811C9DC5u;
    int i;
    h = fnvWord(h, powerWord(w->hpDamageFn, w->hpDamageWork));
    h = fnvWord(h, powerWord(w->fpDamageFn, w->fpDamageWork));
    h = fnvWord(h, w->superguardsAllowed);
    h = fnvWord(h, w->element);
    h = fnvWord(h, w->damagePattern);
    h = fnvWord(h, w->acLevel);
    h = fnvWord(h, w->baseAccuracy);
    h = fnvWord(h, (int)w->targetClassFlags);
    h = fnvWord(h, (int)w->targetPropertyFlags);
    h = fnvWord(h, (int)w->special);
    h = fnvWord(h, (int)w->counterResistFlags);
    h = fnvWord(h, (int)w->targetWeightFlags);
    for (i = 0; i < 46; i++) {
        h = fnvWord(h, kSigned[i] ? (int)(signed char)st[i] : (int)st[i]);
    }
    for (i = 0; i < 12; i++) {
        h = fnvWord(h, w->stageEffectRates[i]);
    }
    return h;
}

const char* portGuardNotesName(int kind, unsigned signature) {
    int lo = 0, hi = gPortGuardNoteNamesCount - 1;
    while (lo <= hi) { /* (sorted by kind, then signature) */
        const int mid = (lo + hi) / 2;
        const PortGuardNoteName* r = &gPortGuardNoteNames[mid];
        if (r->kind == kind && r->signature == signature) {
            return r->name;
        }
        if (r->kind < kind || (r->kind == kind && r->signature < signature)) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return NULL;
}

/* --- the file --- */

static void notesPath(char* out, size_t size) {
    snprintf(out, size, "%s/guard_notes.txt", portSettingsUserPath());
}

static void readNotes(void) {
    char path[1024], line[200];
    FILE* f;
    if (sRead) {
        return;
    }
    sRead = 1;
    notesPath(path, sizeof(path));
    f = portFopen(path, "r");
    if (f == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL && sCount < NOTES_MAX) {
        PortGuardNote n;
        memset(&n, 0, sizeof(n));
        if (line[0] == '#' || sscanf(line, "%d %x %d %d %d %d %d %d %d", &n.kind, &n.signature, &n.damage,
                                     &n.superguard, &n.element, &n.status, &n.hits, &n.guarded,
                                     &n.superguarded) != 9) {
            continue;
        }
        n.english = portGuardNotesName(n.kind, n.signature);
        sNotes[sCount++] = n;
    }
    fclose(f);
}

static void writeNotes(void) {
    char path[1024];
    FILE* f;
    int i;
    if (!sDirty) {
        return;
    }
    sDirty = 0;
    notesPath(path, sizeof(path));
    f = portFileWriteOpen(path, "w");
    if (f == NULL) {
        return;
    }
    fprintf(f, "# Paper Cut's Guard notes (the Tattle Log): kind signature damage superguard element status hits "
               "guarded superguarded\n");
    for (i = 0; i < sCount; i++) {
        const PortGuardNote* n = &sNotes[i];
        fprintf(f, "%d %08x %d %d %d %d %d %d %d\n", n->kind, n->signature, n->damage, n->superguard, n->element,
                n->status, n->hits, n->guarded, n->superguarded);
    }
    portFileWriteClose(f, path);
}

void portGuardNotesBattleEnd(void) {
    writeNotes();
}

/* --- seeing moves --- */

/* the statuses a weapon can leave on Mario's side (PORT_GUARD_NOTE_ST_* bits) */
static int statusBits(const BattleWeapon* w) {
    int b = 0;
    if (w->sleepChance > 0) b |= 1 << PORT_GUARD_NOTE_ST_SLEEP;
    if (w->stopChance > 0) b |= 1 << PORT_GUARD_NOTE_ST_STOP;
    if (w->dizzyChance > 0) b |= 1 << PORT_GUARD_NOTE_ST_DIZZY;
    if (w->poisonChance > 0) b |= 1 << PORT_GUARD_NOTE_ST_POISON;
    if (w->confuseChance > 0) b |= 1 << PORT_GUARD_NOTE_ST_CONFUSE;
    if (w->burnChance > 0) b |= 1 << PORT_GUARD_NOTE_ST_BURN;
    if (w->freezeChance > 0) b |= 1 << PORT_GUARD_NOTE_ST_FREEZE;
    if (w->sizeChangeChance > 0 && w->sizeChangeStrength < 0) b |= 1 << PORT_GUARD_NOTE_ST_TINY;
    if (w->atkChangeChance > 0 && w->atkChangeStrength < 0) b |= 1 << PORT_GUARD_NOTE_ST_ATK_DOWN;
    if (w->defChangeChance > 0 && w->defChangeStrength < 0) b |= 1 << PORT_GUARD_NOTE_ST_DEF_DOWN;
    if (w->allergicChance > 0) b |= 1 << PORT_GUARD_NOTE_ST_ALLERGIC;
    if (w->slowChance > 0) b |= 1 << PORT_GUARD_NOTE_ST_SLOW;
    if (w->frightChance > 0) b |= 1 << PORT_GUARD_NOTE_ST_FRIGHT;
    if (w->ohkoChance > 0) b |= 1 << PORT_GUARD_NOTE_ST_KO;
    return b;
}

static PortGuardNote* find(int kind, unsigned signature) {
    int i;
    for (i = 0; i < sCount; i++) {
        if (sNotes[i].kind == kind && sNotes[i].signature == signature) {
            return &sNotes[i];
        }
    }
    return NULL;
}

/* the hit being judged now (its guard comes from the same BattleCheckDamage) */
static PortGuardNote* sLast;
static BattleUnit* sLastAttacker;

void portGuardNotesHit(BattleUnit* attacker, BattleUnit* target, BattleUnitPart* part, BattleWeapon* weapon) {
    PortGuardNote* n;
    unsigned sig;
    int damage = -1;
    sLast = NULL;
    if (attacker == NULL || target == NULL || weapon == NULL || attacker->alliance != 1 || target->alliance != 0 ||
        attacker->currentKind <= 0 || attacker->currentKind >= UNIT_MAX) {
        return;
    }
    readNotes();
    sig = portGuardNotesSignature(weapon);
    if (weapon->hpDamageFn != NULL) {
        damage = weapon->hpDamageFn(attacker, weapon, target, part);
        if (damage < 0) {
            damage = 0;
        }
    }
    n = find(attacker->currentKind, sig);
    if (n == NULL) {
        if (sCount >= NOTES_MAX) {
            return;
        }
        n = &sNotes[sCount++];
        memset(n, 0, sizeof(*n));
        n->kind = attacker->currentKind;
        n->signature = sig;
        n->english = portGuardNotesName(n->kind, sig);
        n->damage = damage;
        printf("[guard_notes] new move: kind %d sig %08x %s, damage %d\n", n->kind, sig,
               n->english != NULL ? n->english : "(described)", damage);
        fflush(stdout);
    }
    if (damage > n->damage) {
        n->damage = damage;
    }
    n->superguard = (weapon->special & SPECIAL_UNGUARDABLE) ? -1 : weapon->superguardsAllowed;
    n->element = weapon->element;
    n->status = statusBits(weapon);
    n->hits++;
    sDirty = 1;
    sLast = n;
    sLastAttacker = attacker;
    if (portGuardNotesOn() && portTattleLogHas(n->kind)) {
        portDiscoverReady("guard_notes"); /* Things to try: a Tattled foe's move is in its notes now */
    }
}

void portGuardNotesRetried(void) {
    sLast = NULL;
    sLastAttacker = NULL;
}

void portGuardNotesGuard(BattleUnit* attacker, BattleUnit* target, int guard) {
    (void)target;
    if (sLast == NULL || attacker != sLastAttacker) {
        return;
    }
    if (guard == 2) {
        sLast->superguarded++;
    } else if (guard == 1) {
        sLast->guarded++;
    }
    printf("[guard_notes] %s: kind %d sig %08x\n", guard == 2 ? "Superguarded" : "guarded", sLast->kind,
           sLast->signature);
    fflush(stdout);
    sLast = NULL;
}

/* --- reading the notes --- */

static const char* const kStatusNames[PORT_GUARD_NOTE_ST_COUNT] = {
    "",        "Sleep",    "Stopped", "Dizzy",    "Poison",   "Confused", "Electrified", "Burn",
    "Freeze",  "Tiny",     "Attack down", "Defense down", "Allergic", "Slow", "Fright", "KO"};

const char* portGuardNoteStatusName(int status) {
    return status > 0 && status < PORT_GUARD_NOTE_ST_COUNT ? kStatusNames[status] : "";
}

/* a and b are one Tattle Log entry: the same kind, or in one of its groups (Blooper and his tentacles, the
   Shadow Queen and her hands) */
static int sameEntry(int a, int b) {
    int i, j, ia, ib;
    if (a == b) {
        return 1;
    }
    for (i = 0; battle_monosiri_same_tbl[i] != NULL; i++) {
        const BattleUnitType* g = battle_monosiri_same_tbl[i];
        ia = ib = 0;
        for (j = 0; g[j] != UNIT_NULL; j++) {
            ia |= (int)g[j] == a;
            ib |= (int)g[j] == b;
        }
        if (ia && ib) {
            return 1;
        }
    }
    return 0;
}

/* the moves of one entry, and one move named once (two kinds of an entry using the same move: one line) */
static int collect(int kind, int* idx, int max) {
    int i, j, n = 0;
    readNotes();
    for (i = 0; i < sCount && n < max; i++) {
        int dup = 0;
        if (!sameEntry(sNotes[i].kind, kind)) {
            continue;
        }
        for (j = 0; j < n; j++) {
            const PortGuardNote* o = &sNotes[idx[j]];
            if (o->signature == sNotes[i].signature ||
                (o->english != NULL && sNotes[i].english != NULL && strcmp(o->english, sNotes[i].english) == 0 &&
                 o->superguard == sNotes[i].superguard)) {
                dup = 1;
                break;
            }
        }
        if (!dup) {
            idx[n++] = i;
        }
    }
    return n;
}

/* a move merged with its namesakes of the entry (their hits and guards added, the most damage) */
static void merged(int kind, int at, PortGuardNote* out) {
    int i;
    *out = sNotes[at];
    out->hits = out->guarded = out->superguarded = 0;
    for (i = 0; i < sCount; i++) {
        const PortGuardNote* o = &sNotes[i];
        if (!sameEntry(o->kind, kind)) {
            continue;
        }
        if (o->signature == sNotes[at].signature ||
            (o->english != NULL && out->english != NULL && strcmp(o->english, out->english) == 0 &&
             o->superguard == out->superguard)) {
            out->hits += o->hits;
            out->guarded += o->guarded;
            out->superguarded += o->superguarded;
            out->status |= o->status;
            if (o->damage > out->damage) {
                out->damage = o->damage;
            }
        }
    }
}

int portGuardNotesCount(int kind) {
    int idx[64];
    return collect(kind, idx, 64);
}

int portGuardNotesGet(int kind, int i, PortGuardNote* out) {
    int idx[64];
    const int n = collect(kind, idx, 64);
    if (i < 0 || i >= n) {
        return 0;
    }
    merged(kind, idx[i], out);
    return 1;
}

int portGuardNotesAll(void) {
    readNotes();
    return sCount;
}

int portGuardNotesAt(int i, PortGuardNote* out) {
    readNotes();
    if (i < 0 || i >= sCount) {
        return 0;
    }
    *out = sNotes[i];
    return 1;
}

static const char* describe(const PortGuardNote* n) {
    static const char* const kElement[5] = {"An attack", "A fire attack", "An ice attack", "An explosion",
                                            "An electric attack"};
    if (n->damage < 0) {
        return "A spell";
    }
    return n->element >= 0 && n->element < 5 ? kElement[n->element] : kElement[0];
}

const char* portGuardNoteTitle(const PortGuardNote* n) {
    return portUiGameText(n->english != NULL ? n->english : describe(n));
}

const char* portGuardNoteTitleUtf8(const PortGuardNote* n) {
    return portTr(n->english != NULL ? n->english : describe(n));
}

/* --- the window beside the Tattle card --- */

/* The window stands in the Tattle Log's left margin, from the picture's safe left edge (past the Start menu's
 * window on a wide screen) to the list's page, between the page's title and the Tattles count, so the list's
 * entries beside the card stay in sight (it stood over the list's top, 113 to 118 hidden under it). Its lines wrap
 * where the margin is narrow (4:3); as many moves to a page as fit, Y or a click turning the page. */
#define NOTES_RIGHT (-176.0f) /* (the list's page starts at -168, the Start menu's window at -285) */
#define NOTES_BOTTOM (-24.0f) /* (the Tattles count's box tops out at -30) */
#define NOTES_S 0.56f
#define NOTES_LINE (24.0f * NOTES_S)
#define NOTES_HEAD 34.0f /* (the title tab's room over the first line, and the air under the last) */
#define NOTES_MORE (NOTES_LINE + 6.0f)
#define PAGES_MAX 64
static int sPage, sPageKind = -1;
static float sRect[4]; /* the window as drawn last (2D units: left, bottom, right, top), for a click */
static int sRectShown;
static int sDrawKind;
static float sDrawCardX, sDrawCardY;

static void notesBox(float* left, float* right, float* top) {
    *left = -portUiSafeHalfWidth() + 10.0f;
    *right = NOTES_RIGHT;
    *top = sDrawCardY + 6.0f < 110.0f ? sDrawCardY + 6.0f : 110.0f; /* (under the page's title) */
}

static const char* guardWord(const PortGuardNote* n);

/* a move's third line: its element and statuses (an electric move's own Electrified once), then how your guards
   went, in UTF-8 in the menu language's words */
static void statusLine(const PortGuardNote* m, char* buf, size_t size) {
    int st, words = 0;
    buf[0] = '\0';
    if (m->element >= 1 && m->element <= 4) {
        static const char* const kEl[5] = {"", "Fire", "Ice", "Explosion", "Electric"};
        snprintf(buf, size, "%s", portTr(kEl[m->element]));
        words++;
    }
    for (st = 1; st < PORT_GUARD_NOTE_ST_COUNT && words < 3; st++) {
        if ((m->status & (1 << st)) && !(st == PORT_GUARD_NOTE_ST_ELECTRIC && m->element == 4) &&
            !(st == PORT_GUARD_NOTE_ST_FREEZE && m->element == 2) && !(st == PORT_GUARD_NOTE_ST_BURN && m->element == 1)) {
            const size_t len = strlen(buf);
            snprintf(buf + len, size - len, "%s%s", words > 0 ? ", " : "", portTr(kStatusNames[st]));
            words++;
        }
    }
    {
        const size_t len = strlen(buf);
        snprintf(buf + len, size - len, "%s%s", words > 0 ? " - " : "",
                 portTrf("Guarded %d of %d", m->guarded + m->superguarded, m->hits));
    }
}

/* a move's height in the window w wide: its name's line, then its guard and its third line, each wrapped */
static float noteHeight(const PortGuardNote* m, float w) {
    char buf[160];
    int lines = 1;
    lines += portUiTextLines(NOTES_S * 0.92f, w - 36.0f, portUiGameText(guardWord(m)));
    statusLine(m, buf, sizeof(buf));
    lines += portUiTextLines(NOTES_S * 0.92f, w - 36.0f, portUiGameTextMade(buf));
    return (float)lines * NOTES_LINE + 8.0f;
}

/* the pages of a foe's moves in the window w wide and room tall: each page's first move (starts), how many */
static int notesPages(int kind, float w, float room, int* starts) {
    const int n = portGuardNotesCount(kind);
    float total = 0.0f, at = 0.0f;
    int i, pages = 1;
    starts[0] = 0;
    for (i = 0; i < n; i++) {
        PortGuardNote m;
        if (portGuardNotesGet(kind, i, &m)) {
            total += noteHeight(&m, w);
        }
    }
    if (NOTES_HEAD + total <= room) {
        return 1;
    }
    for (i = 0; i < n; i++) {
        PortGuardNote m;
        const float h = portGuardNotesGet(kind, i, &m) ? noteHeight(&m, w) : 0.0f;
        if (at > 0.0f && NOTES_HEAD + at + h + NOTES_MORE > room && pages < PAGES_MAX) {
            starts[pages++] = i; /* (a page holds one move at least, however tall) */
            at = 0.0f;
        }
        at += h;
    }
    return pages;
}

int portGuardNotesCardInput(unsigned buttonTrg) {
    int starts[PAGES_MAX], pages;
    float gx, gy, left, right, top;
    notesBox(&left, &right, &top);
    pages = sPageKind >= 0 ? notesPages(sPageKind, right - left, top - NOTES_BOTTOM, starts) : 1;
    int turn = 0;
    if (!portGuardNotesOn() || sPageKind < 0 || pages <= 1) {
        return 0;
    }
    if (buttonTrg & PAD_BUTTON_Y) {
        turn = 1;
    } else if (sRectShown && portMenuPoint(&gx, &gy) == 1 && gx >= sRect[0] && gx <= sRect[2] && gy >= sRect[1] &&
               gy <= sRect[3]) {
        turn = 1; /* (a click or a tap on the window: its next page, as Y) */
    }
    if (turn) {
        sPage = (sPage + 1) % pages;
        portUiSfx(PORT_UI_SFX_MOVE);
        printf("[guard_notes] page %d of %d (kind %d)\n", sPage + 1, pages, sPageKind);
        fflush(stdout);
        return 1;
    }
    return 0;
}

static const char* guardWord(const PortGuardNote* n) {
    if (n->superguard < 0) {
        return "Can't be guarded";
    }
    if (n->superguard == 0) {
        return "Guard only: no Superguard";
    }
    if (n->superguard == 1) {
        return "Superguard: hits it back";
    }
    return "Superguard: blocks it";
}

/* the window in the Tattle Log's left margin (notesBox), drawn in its own display entry between the Start menu's
 * windows (250) and the card (0): the kit's posts stand under the menu */
static void notesDisp(CameraId cam, void* param) {
    const int kind = sDrawKind;
    const float s = NOTES_S, line = NOTES_LINE;
    float left, right, top, w, y, h;
    int starts[PAGES_MAX];
    int n, i, first, last, pages;
    char buf[160];
    (void)cam;
    (void)param;
    notesBox(&left, &right, &top);
    w = right - left;
    n = portGuardNotesCount(kind);
    pages = n > 0 ? notesPages(kind, w, top - NOTES_BOTTOM, starts) : 1;
    if (sPage >= pages) {
        sPage = 0;
    }
    first = n > 0 ? starts[sPage] : 0;
    last = sPage + 1 < pages ? starts[sPage + 1] : n;
    if (n == 0) {
        h = NOTES_HEAD + (float)portUiTextLines(s, w - 28.0f,
                                                portUiGameText("No moves seen yet. Guard its attacks in battle to fill "
                                                               "this in.")) *
                             line;
    } else {
        h = NOTES_HEAD + (pages > 1 ? NOTES_MORE : 0.0f);
        for (i = first; i < last; i++) {
            PortGuardNote m;
            if (portGuardNotesGet(kind, i, &m)) {
                h += noteHeight(&m, w);
            }
        }
    }
    portUiWindowKind(PORT_UI_WIN_MENU, left, top, w, h, PORT_UI_WHITE, 1.0f);
    sRect[0] = left;
    sRect[1] = top - h;
    sRect[2] = right;
    sRect[3] = top;
    sRectShown = 1;
    portUiTitleTab(left + w / 2.0f, top + 14.0f, w * 0.8f, portUiGameText("Guard notes"), 255);
    y = top - 26.0f;
    if (n == 0) {
        portUiText(left + 14.0f, y, s, PORT_UI_DIM, PORT_UI_LEFT, w - 28.0f,
                   portUiGameText("No moves seen yet. Guard its attacks in battle to fill this in."));
        return;
    }
    for (i = first; i < last; i++) {
        PortGuardNote m;
        int lines;
        if (!portGuardNotesGet(kind, i, &m)) {
            break;
        }
        /* the name, and its damage at the right */
        {
            /* (the damage's own width kept clear: the name squeezes into what's left) */
            float dw = 0.0f;
            if (m.damage >= 0) {
                snprintf(buf, sizeof(buf), "%s", portUiGameFormat("Damage %d", m.damage));
                dw = portUiTextWidth(buf, s) + 10.0f;
                portUiText(right - 14.0f, y, s, PORT_UI_INK, PORT_UI_RIGHT, 0.0f, buf);
            }
            portUiText(left + 14.0f, y, s, PORT_UI_BLUE, PORT_UI_LEFT | PORT_UI_SQUEEZE, w - 28.0f - dw,
                       portGuardNoteTitle(&m));
        }
        y -= line;
        lines = portUiText(left + 22.0f, y, s * 0.92f, m.superguard > 0 ? PORT_UI_GOOD : PORT_UI_INK, PORT_UI_LEFT,
                           w - 36.0f, portUiGameText(guardWord(&m)));
        y -= (float)(lines > 0 ? lines : 1) * line;
        /* (put together in UTF-8, the menu language's words, then made the font's) */
        statusLine(&m, buf, sizeof(buf));
        lines = portUiText(left + 22.0f, y, s * 0.92f, PORT_UI_DIM, PORT_UI_LEFT, w - 36.0f, portUiGameTextMade(buf));
        y -= (float)(lines > 0 ? lines : 1) * line + 8.0f;
    }
    if (pages > 1) {
        snprintf(buf, sizeof(buf), "%s", portUiGameFormat("{Y} More (%d/%d)", sPage + 1, pages));
        portUiText(left + w / 2.0f, y - 2.0f, s * 0.92f, PORT_UI_HEAD, PORT_UI_CENTRE | PORT_UI_SQUEEZE, w - 20.0f,
                   buf);
    }
}

void portGuardNotesCard(int kind, float cardX, float cardY, int closing) {
    float left, right, top;
    sRectShown = 0;
    sDrawCardX = cardX;
    sDrawCardY = cardY;
    notesBox(&left, &right, &top);
    if (!portGuardNotesOn() || closing || right - left < 110.0f) {
        return;
    }
    if (kind != sPageKind) {
        sPageKind = kind;
        sPage = 0;
        printf("[guard_notes] card: kind %d, %d moves seen\n", kind, portGuardNotesCount(kind));
        fflush(stdout);
    }
    sDrawKind = kind;
    sRectShown = 1; /* (the rect as last drawn: a click this frame reads it) */
    dispEntry(CAMERA_2D, 100.0f, 0, notesDisp, NULL);
}
