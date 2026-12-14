/* Audience notes (port/include/port/battle_notes.h): what each kind in the crowd does.
 *
 * The lines say what the game's audience code does with each kind (src/battle/battle_audience.c):
 *  - Star Power: each fan's share is its kind's spWeight (battle_audience_kind_data.c: Toads 3, Dull Bones 0, the
 *    rest 1); a fan asleep, in its shell or leaving gives none (BattleAudience_GetPPAudienceNum_Sub).
 *  - the phase reactions (BattleAudience_CheckReactionPerPhase): a pleased crowd (BattleAudience_PerAct) sends
 *    Toads', Shy Guys' and Luigi's items and brings Punies; a displeased one hides the Koopas in their shells, sends
 *    the Dull Bones' bones and the X-Nauts' rocks, and the Shy Guys onto the stage and the Bulky Bob-ombs' fuses;
 *    a failed Hammer brings a Hammer Bro's hammer; at a turn's end, by chance, a Boo makes a unit invisible, a Shy
 *    Guy runs on stage, a Crazee Dayzee sings the crowd to sleep, a Bulky Bob-omb lights its fuse, a Piranha
 *    Plant bites a neighbour.
 *  - the throws: each kind's item table (audience_item_*): who throws good items, who junk.
 *  - Bulky Bob-ombs' blasts clear their neighbours (BattleAudienceCtrlProcessKinopioFireSub); Punies all run off
 *    after a blast or a fall into the stands (BattleAudiencePuniAllEscape).
 *
 * Read only; the pages go through the game's own message window (the Tactics entry's message route, as Tattle
 * without a turn's tattles do), the card is drawn by the UI kit, keeping the game's random numbers. */
#include "port/battle_aids.h"
#include "port/battle_notes.h"
#include "port/discover.h"
#include "port/labs.h"
#include "port/menu_tap.h"
#include "port/pause_forms.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/speech.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "port/versus.h"
#include "battle/battle.h"
#include "battle/battle_audience.h"
#include "battle/battle_disp.h"
#include "battle/battle_seq_command.h"
#include "driver/dispdrv.h"
#include "driver/seqdrv.h"
#include "evt/evt_cmd.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mariost.h"
#include <dolphin/vi.h>
#include <stdio.h>
#include <string.h>

/* each kind (AudienceMemberType's order): its name and what it does (English, portTr keys) */
static const struct {
    const char* name;
    const char* does;
} kKind[AUDIENCE_MAX] = {
    {"Toad", "Toads cheer the loudest: each brings three times a fan's Star Power. Please the crowd and one may "
             "throw you a Mushroom, a Fire Flower or even a Shooting Star."},
    {"X-Naut", "X-Nauts heckle: a flop, or a hit that does no damage, can bring a rock or a can down on you, and "
               "more of them as a battle drags on."},
    {"Boo", "Boos play tricks: one may fly down and make anyone on the stage see-through for a while, friend or "
            "foe. They throw Boo's Sheets, Repel Capes, Spite Pouches or junk."},
    {"Hammer Bro", "Hammer Bros. throw hammers at you, most of all after a Hammer attack goes wrong."},
    {"Dull Bones", "Dull Bones bring no Star Power at all, and throw bones when the crowd is unhappy."},
    {"Shy Guy", "Shy Guys make trouble: one may run onto the stage and drop a prop or set off its sprays. They "
                "throw items too, good or bad."},
    {"Crazee Dayzee", "Crazee Dayzees sing the crowd to sleep, and sleeping fans bring no Star Power until they "
                      "wake."},
    {"Puni", "Punies flock in after a Stylish move, and all run off when something falls into the stands or a "
             "Bulky Bob-omb blows up. They throw small treats."},
    {"Koopa", "Koopas hide in their shells when you flop, and bring no Star Power until they come out. They may "
              "throw a Courage Shell, a POW Block or junk."},
    {"Bulky Bob-omb", "Bulky Bob-ombs light their fuses when the crowd gets restless. A few turns later they blow "
                      "up, and the fans around them run off."},
    {"Goomba", "Goombas now and then throw a rock or a can at you."},
    {"Piranha Plant", "Piranha Plants may bite the fan next to them, who leaves the show."},
    {"Luigi", "Luigi cheers his brother on, and may throw a Mushroom, a Jammin' Jelly or a Shooting Star."},
};

static int notesOn(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("audience_notes", 1, 0, 1);
    }
    return sOn != NULL && *sOn != 0 && portLabOn("audience_notes");
}

/* a battle of the story's own: no versus, shared online battle or replay (their menus must be the recorded ones) */
static int ownBattle(void) {
    return gp != NULL && gp->inBattle && _battleWorkPointer != NULL &&
           (seqGetSeq() == SEQ_BATTLE || seqGetSeq() == SEQ_GAME) && !portVersusOn() &&
           !portStateSyncOn() && !portReplayActive();
}

/* the members of each kind in the stands now (asleep or in a shell too; leaving ones not): the kinds counted */
static int countKinds(int count[AUDIENCE_MAX]) {
    int i, kinds = 0;
    memset(count, 0, sizeof(int) * AUDIENCE_MAX);
    if (BattleAudienceBaseGetPtr() == NULL) {
        return 0;
    }
    for (i = 0; i < AUDIENCE_MEMBER_MAX; i++) {
        const BattleAudienceMember* m = BattleAudienceGetPtr(i);
        if (!BattleAudience_GetExist(i) || (m->flags & (MEMBER_FLAG_WIDE_TAIL | MEMBER_FLAG_REMOVED)) ||
            m->status == 12 || m->type >= AUDIENCE_MAX) {
            continue;
        }
        if (count[m->type]++ == 0) {
            kinds++;
        }
    }
    return kinds;
}

/* --- Tactics: The crowd ----------------------------------------------------------------------------------- */

static int sPage = -1;      /* the next kind to read, -1: not reading */
static int sRouteAsked;     /* the entry was picked: the message route is ours */
static int sPageKind;       /* the kind the page asked for last */

int portCrowdNotesOffered(void) {
    int count[AUDIENCE_MAX];
    return notesOn() && ownBattle() && BattleAudience_GetAudienceNum() > 0 && countKinds(count) > 0 &&
           portTacticsExtrasOn();
}

void portCrowdNotesBegin(void) {
    sPage = 0;
    sRouteAsked = 1;
    portDiscoverUsed("audience_notes");
    printf("[crowd notes] The crowd chosen in Tactics\n");
    fflush(stdout);
}

int portEvtCrowdNotes(EventEntry* event, int isFirstCall) {
    BattleWork* wp = _battleWorkPointer;
    (void)isFirstCall;
    evtSetValue(event, event->args[0],
                sRouteAsked && wp != NULL && wp->commandMenu.disableReason == PORT_OPERATION_CROWD);
    sRouteAsked = 0;
    return EVT_RETURN_DONE;
}

int portEvtCrowdNext(EventEntry* event, int isFirstCall) {
    static char sTag[32];
    int count[AUDIENCE_MAX];
    (void)isFirstCall;
    countKinds(count);
    while (sPage >= 0 && sPage < AUDIENCE_MAX && count[sPage] == 0) {
        sPage++;
    }
    if (sPage < 0 || sPage >= AUDIENCE_MAX) {
        sPage = -1;
        evtSetValue(event, event->args[0], 0);
        return EVT_RETURN_DONE;
    }
    sPageKind = sPage++;
    snprintf(sTag, sizeof(sTag), "pc_btlaid_crowd_p%d", sPageKind);
    printf("[crowd notes] page: %s x%d\n", kKind[sPageKind].name, count[sPageKind]);
    fflush(stdout);
    evtSetValue(event, event->args[0], (EvtWord)sTag);
    return EVT_RETURN_DONE;
}

/* A kind's pages in the game's message format, as the game's tattles read: each page "<name> x<n>" over two lines
 * of its words, a page ending where a sentence does (a sentence too long for one page split where a clause ends:
 * a colon, a semicolon or a comma; only a clause too long for a page by its lines). The window sits low, in the
 * battle tattle's place, so the HP, FP and Star Power banners at the top stay in view. */
#define PAGE_COLS 30
#define PAGE_BODY 2 /* the head's line, then two of words: the message window's three */
#define CROWD_WPOS "<wpos -280 -10 560 176>" /* (its foot over the audience count, bottom left) */

/* lines text takes wrapped to the page's columns */
static int pageLines(const char* text) {
    char wrapped[700];
    int lines = 1;
    const char* q;
    portPauseWrapCols(text, wrapped, sizeof(wrapped), PAGE_COLS);
    for (q = wrapped; *q != '\0'; q++) {
        lines += *q == '\n' && q[1] != '\0';
    }
    return lines;
}

/* the next piece of text from p: up to and with the sentence's end (stop 0) or a clause's (stop 1), its length; the
 * spaces after it skipped by the caller */
static size_t pieceLen(const char* start, const char* p, int clause) {
    const char* q;
    for (q = p; *q != '\0'; q++) {
        const int sentence = (*q == '.' || *q == '!' || *q == '?') && (q[1] == ' ' || q[1] == '\0') &&
                             (*q != '.' || !portUiDotInSentence(start, q));
        const int part = clause && (*q == ':' || *q == ';' || *q == ',') && q[1] == ' ';
        if (sentence || part) {
            return (size_t)(q - p) + 1;
        }
    }
    return strlen(p);
}

static const char* kindPage(int kind) {
    static char sMsg[1536];
    char head[96], body[600], page[600], wrapped[700];
    int count[AUDIENCE_MAX];
    size_t n = 0, used = 0;
    const char* p;
    countKinds(count);
    snprintf(head, sizeof(head), portTrGame("%s x%d"), portTrGame(kKind[kind].name), count[kind]);
    snprintf(body, sizeof(body), "%s", portTrGame(kKind[kind].does));
    page[0] = '\0';
    for (p = body; *p != '\0' || used > 0;) {
        char piece[600];
        size_t len = 0;
        int flush = *p == '\0';
        if (!flush) {
            /* a sentence; past a page's lines, its first clause; past those too, the words that fit */
            len = pieceLen(body, p, 0);
            snprintf(piece, sizeof(piece), "%.*s", (int)len, p);
            if (pageLines(piece) > PAGE_BODY) {
                len = pieceLen(body, p, 1);
                snprintf(piece, sizeof(piece), "%.*s", (int)len, p);
            }
            while (len > 1 && pageLines(piece) > PAGE_BODY) {
                const char* sp = strrchr(piece, ' ');
                len = sp != NULL && sp > piece ? (size_t)(sp - piece) : len - 1;
                piece[len] = '\0';
            }
            {
                char joined[sizeof(page) + sizeof(piece) + 2];
                snprintf(joined, sizeof(joined), "%s%s%s", page, used > 0 ? " " : "", piece);
                if (used > 0 && pageLines(joined) > PAGE_BODY) {
                    flush = 1; /* the piece starts the next page */
                } else {
                    size_t jl = strlen(joined); /* (two lines' worth: always in the page's room) */
                    jl = jl < sizeof(page) ? jl : sizeof(page) - 1;
                    memcpy(page, joined, jl);
                    page[jl] = '\0';
                    used++;
                    p += len;
                    while (*p == ' ') {
                        p++;
                    }
                    flush = *p == '\0';
                }
            }
        }
        if (flush && used > 0) {
            portPauseWrapCols(page, wrapped, sizeof(wrapped), PAGE_COLS);
            n += (size_t)snprintf(sMsg + n, sizeof(sMsg) - n, "%s%s\n%s", n == 0 ? CROWD_WPOS : "\n<k>\n<p>\n", head,
                                  wrapped);
            if (n >= sizeof(sMsg) - 8) {
                n = sizeof(sMsg) - 8;
                break;
            }
            page[0] = '\0';
            used = 0;
        }
    }
    snprintf(sMsg + n, sizeof(sMsg) - n, "\n<k>");
    return sMsg;
}

/* --- the card: the pointer on a crowd member --------------------------------------------------------------- */

#define CARD_TAP_FRAMES 240u /* a tap's card stays four seconds */

static struct {
    float gx, gy;      /* the pointer, last seen (2D units) */
    int have;          /* seen in this battle */
    int member;        /* the card's member, -1 none */
    int pinned;        /* by a tap or click: until pinnedAt + CARD_TAP_FRAMES */
    unsigned pinnedAt;
    int said;          /* its kind's words read aloud already (-1 none) */
    int byMouse;       /* the last point came from the mouse (a move with no button, or a click), not a finger */
} sCard = {0, 0, 0, -1, 0, 0, -1, 0};

/* the member under the 2D point (the front-most: the nearest to the camera of those it is on), or -1 */
static int memberAt(float gx, float gy) {
    int i, best = -1;
    float bestZ = 1e9f;
    for (i = 0; i < AUDIENCE_MEMBER_MAX; i++) {
        const BattleAudienceMember* m = BattleAudienceGetPtr(i);
        Vec foot, head, side, s0, s1, s2;
        float hw, top, bottom;
        if (!BattleAudience_GetExist(i) || !(m->flags & MEMBER_FLAG_VISIBLE) ||
            (m->flags & (MEMBER_FLAG_WIDE_TAIL | MEMBER_FLAG_REMOVED)) || m->status == 12 || m->type >= AUDIENCE_MAX) {
            continue;
        }
        /* its quad: 40 units wide and 40 high at scale 1 (BattleAudienceDispAudience), standing on its place */
        foot = m->position;
        head = foot;
        head.y += 40.0f * (m->scale.y > 0.1f ? m->scale.y : 1.0f);
        side = foot;
        side.x += 20.0f * (m->scale.x > 0.1f ? m->scale.x : 1.0f);
        btlGetScreenPoint(&foot, &s0);
        btlGetScreenPoint(&head, &s1);
        btlGetScreenPoint(&side, &s2);
        hw = s2.x - s0.x;
        hw = hw < 0.0f ? -hw : hw;
        hw = hw < 10.0f ? 10.0f : hw;
        bottom = s0.y < s1.y ? s0.y : s1.y;
        top = s0.y < s1.y ? s1.y : s0.y;
        if (gx >= s0.x - hw && gx <= s0.x + hw && gy >= bottom && gy <= top && m->position.z < bestZ) {
            bestZ = m->position.z;
            best = i;
        }
    }
    return best;
}

static void cardDisp(CameraId camId, void* param) {
    const BattleAudienceMember* m;
    Vec at, screen;
    char head[96];
    const char* does;
    float scale, w, h, x, y;
    int lines, count[AUDIENCE_MAX];
    (void)camId;
    (void)param;
    if (sCard.member < 0) {
        return;
    }
    m = BattleAudienceGetPtr(sCard.member);
    countKinds(count);
    snprintf(head, sizeof(head), portUiGameText("%s x%d"), portUiGameText(kKind[m->type].name), count[m->type]);
    does = portUiGameText(kKind[m->type].does);
    scale = 0.62f * portUiReadScale();
    w = 300.0f;
    lines = portUiTextLines(scale, w - 24.0f, does);
    h = 24.0f * scale * (float)(lines + 1) + 22.0f;
    /* over the member, kept on the picture: the crowd sits low, so the card goes up */
    at = m->position;
    at.y += 40.0f * (m->scale.y > 0.1f ? m->scale.y : 1.0f);
    btlGetScreenPoint(&at, &screen);
    x = screen.x - w * 0.5f;
    y = screen.y + h + 12.0f;
    if (x < -portUiSafeHalfWidth() + 8.0f) {
        x = -portUiSafeHalfWidth() + 8.0f;
    } else if (x + w > portUiSafeHalfWidth() - 8.0f) {
        x = portUiSafeHalfWidth() - 8.0f - w;
    }
    if (y > portUiSafeTop() - 8.0f) {
        y = portUiSafeTop() - 8.0f;
    }
    portUiWindowKind(PORT_UI_WIN_BATTLE, x, y, w, h, PORT_UI_WHITE, 1.0f);
    portUiText(x + 12.0f, y - 10.0f, scale, PORT_UI_BLUE, PORT_UI_LEFT | PORT_UI_SQUEEZE, w - 24.0f, head);
    portUiText(x + 12.0f, y - 10.0f - 24.0f * scale, scale, PORT_UI_INK, PORT_UI_LEFT, w - 24.0f, does);
}

static void cardFrame(void) {
    BattleWork* wp = _battleWorkPointer;
    const unsigned now = VIGetRetraceCount();
    float gx, gy;
    int point, at;
    if (!notesOn() || !ownBattle() || wp == NULL || !(wp->flags & BATTLE_FLAG_COMMAND_INPUT) ||
        !(wp->commandMenu.flags & (CMD_MENU_FLAG_ACT | CMD_MENU_FLAG_WEAPON_SELECT | CMD_MENU_FLAG_OPERATION)) ||
        portSpeechWindowUp() || portBattleBadgesUp() || BattleAudience_GetAudienceNum() <= 0) {
        sCard.member = -1;
        sCard.pinned = 0;
        return;
    }
    point = portMenuPoint(&gx, &gy);
    if (point != 0) {
        sCard.gx = gx;
        sCard.gy = gy;
        sCard.have = 1;
        sCard.byMouse = point == 2 || portMenuPointMouse(); /* (a finger moving is a drag, 3) */
    }
    if (!sCard.have) {
        return;
    }
    at = memberAt(sCard.gx, sCard.gy);
    if (point == 1) { /* a click or a tap: on a member, its card stays a while; elsewhere, the card goes */
        sCard.pinned = at >= 0;
        sCard.pinnedAt = now;
    }
    if (sCard.pinned && now - sCard.pinnedAt > CARD_TAP_FRAMES) {
        sCard.pinned = 0;
    }
    if (at < 0 && sCard.pinned && sCard.member >= 0) {
        at = sCard.member; /* (a tap's card: the finger has gone, the card stays its time) */
    }
    if (at >= 0 && at != sCard.member) {
        const BattleAudienceMember* m = BattleAudienceGetPtr(at);
        if (sCard.said != m->type) {
            char said[700];
            sCard.said = m->type;
            snprintf(said, sizeof(said), "%s. %s", portTrGame(kKind[m->type].name), portTrGame(kKind[m->type].does));
            portSpeechMenu(said);
            portDiscoverUsed("audience_notes");
            printf("[crowd notes] card: %s (member %d, by %s)\n", kKind[m->type].name, at,
                   sCard.byMouse ? "the mouse" : "a finger");
            fflush(stdout);
        }
    }
    if (at < 0) {
        sCard.said = -1;
    }
    sCard.member = at;
    if (at >= 0) {
        dispEntry(CAMERA_2D, PORT_BATTLE_WINDOW_ORDER + 1.0f, 1, cardDisp, NULL); /* (over the battle's HUD) */
    }
}

/* --- the texts, the frame ------------------------------------------------------------------------------- */

const char* portCrowdNotesMsg(const char* tag);
const char* portCrowdNotesMsg(const char* tag) {
    int kind;
    if (strcmp(tag, PORT_CROWD_NAME_TAG) == 0) {
        return portTrGame("The crowd");
    }
    if (strcmp(tag, PORT_CROWD_HELP_TAG) == 0) {
        return portTrGame("What each kind in the stands does:\nwho throws, who heckles, who sings.");
    }
    if (strncmp(tag, "pc_btlaid_crowd_p", 17) == 0 && sscanf(tag + 17, "%d", &kind) == 1 && kind >= 0 &&
        kind < AUDIENCE_MAX) {
        return kindPage(kind);
    }
    return NULL;
}

void portCrowdNotesFrame(void);
void portCrowdNotesFrame(void) {
    static char sLast[160];
    if (gp == NULL || !gp->inBattle) {
        sCard.have = 0;
        sCard.member = -1;
        sCard.said = -1;
        sLast[0] = '\0';
        return;
    }
    { /* (tests: what the notes see of the stands, a line each time it changes) */
        char now[160];
        int count[AUDIENCE_MAX], i, active = 0, visible = 0;
        const int kinds = countKinds(count);
        if (BattleAudienceBaseGetPtr() != NULL) {
            for (i = 0; i < AUDIENCE_MEMBER_MAX; i++) {
                const BattleAudienceMember* m = BattleAudienceGetPtr(i);
                active += (m->flags & MEMBER_FLAG_ACTIVE) != 0;
                visible += (m->flags & MEMBER_FLAG_VISIBLE) != 0;
            }
        }
        snprintf(now, sizeof(now), "on %d, own battle %d (seq %d), num %d, active %d, visible %d, kinds %d", notesOn(),
                 ownBattle(), (int)seqGetSeq(),
                 BattleAudienceBaseGetPtr() != NULL ? (int)BattleAudience_GetAudienceNum() : -1, active, visible,
                 kinds);
        if (strcmp(now, sLast) != 0) {
            snprintf(sLast, sizeof(sLast), "%s", now);
            printf("[crowd notes] stands: %s\n", now);
            fflush(stdout);
        }
    }
    cardFrame();
}
