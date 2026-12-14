/* The second screen's dashboard (port/include/port/companion_dash.h, docs/SECOND_SCREEN_MENU.md).
 *
 * Drawn in the second screen's frame (companion_menu_aurora.c), with the game's own drawing code and art only:
 * - the Start menu's (src/window/win_*.c, win.tpl): its cut-out boxes (winKirinukiGX), name plates (winNameGX),
 *   font (winFontSet*), hand (win.tpl's texture 0), the Journal's map dots, line and arrows (0xB8-0xBF);
 * - the HUD's (statuswindow.c): its banners, faces, numbers (iconNumberDispGx) and Star Power gauge, and the
 *   D-pad menu hints' word labels (Party, Gear, Badges, Journal) and control pad;
 * - the item and badge icons (winIconSet), the Mario page's level and BP icons;
 * - the Journal's world map (map0-7.tpl, as winLogDisp's map loads it) with its places' dots (portLogAreaDot),
 *   and the chapter's goal icon;
 * - the area's map from the game's rooms (port/include/port/area_maps.h), in the Journal map's dots and lines;
 * - in a battle, the battle's own HP bar art (BattleDrawEnemyHPBar's textures), the Tattle Log's text and its
 *   pictures' models (in the frame's own animation work).
 * Its files (win.tpl, the map) are the second screen's own (fileAllocf in its frame: companion_menu_pc.c). What it
 * would change is a tap (port/companion.h). Its statics are outside the save states' sections (port/src/aurora is):
 * the frame's copy back leaves them. */
#include "port/companion_dash.h"
#include "port/area_maps.h"
#include "port/b2_adventure.h" /* portLogAreaDot */
#include "port/button_markup.h"
#include "port/companion.h"
#include "port/companion_menu.h"
#include "port/gameplus.h" /* the partner menu's order */
#include "port/journal_hint.h"
#include "port/members.h"
#include "port/pause_forms.h" /* the badge loadouts' form (Wear, as the Start menu's Settings row) */
#include "port/pause_settings.h"
#include "port/pm64.h"       /* the Paper Mario 64 partners' faces */
#include "port/pm64_enemy.h" /* (a PM64 enemy's Tattle card: no model of its own) */
#include "port/spm.h"        /* the Pixls' */
#include "port/spm_foes.h"   /* a Super Paper Mario enemy's own model */
#include "port/superluigi.h" /* Luigi's partners' */
#include "port/settings.h"
#include "port/tr.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "battle/battle.h"
#include "battle/battle_disp.h"
#include "battle/battle_monosiri.h"
#include "battle/battle_unit.h"
#include "data/item_data.h"
#include "driver/animdrv.h"
#include "driver/camdrv.h"
#include "driver/icondrv.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "icon_ids.h"
#include "manager/filemgr.h"
#include "manager/fontmgr.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "sdk/texPalette.h"
#include "system.h"
#include "version.h"
#include "win/win_log.h"
#include "win/win_main.h"
#include "win/win_root.h"

static const GXColor kWhite = {0xFF, 0xFF, 0xFF, 0xFF};
static const GXColor kBlack = {0x00, 0x00, 0x00, 0xFF};
static const GXColor kShade = {0x00, 0x00, 0x00, 0x80};
static const GXColor kDim = {0x70, 0x70, 0x70, 0xFF};
static const GXColor kRed = {0xA7, 0x3C, 0x3C, 0xFF}; /* the Mario page's HP ruby */

/* --- the view --- */

static int sDash = -1;      /* the view: 1 the dashboard, 0 the Start menu (-1 not chosen yet) */
static int sAskPage = -1;   /* the Start menu's page asked with the change */
static int sDump = -1;      /* $TTYD_COMPANION_DUMP: what it does, in the log (tests) */

static int dump(void) {
    if (sDump < 0) {
        sDump = getenv("TTYD_COMPANION_DUMP") != NULL;
    }
    return sDump;
}

static int* sSetting;
static int sSeen = -1;

int portCompanionDashView(void) {
    static int sEnv = -2;
    if (sEnv == -2) {
        const char* v = getenv("TTYD_COMPANION_VIEW");
        sEnv = v == NULL || v[0] == '\0' ? -1 : (v[0] == 'm' || v[0] == 'M' || v[0] == '0') ? 0 : 1;
    }
    if (sSetting == NULL) {
        sSetting = portSettingsDeclare("second_screen_view", 0, 0, 1);
    }
    if (sDash < 0) {
        /* (the desktop's test window too: the Start menu's own rows ask for it with $TTYD_COMPANION_VIEW=menu) */
        sDash = sEnv >= 0 ? sEnv : sSetting == NULL || *sSetting == 0;
        sSeen = sSetting != NULL ? *sSetting : 0;
    } else if (sSetting != NULL && *sSetting != sSeen) {
        sSeen = *sSetting;
        sDash = *sSetting == 0; /* (the setting changed: its view) */
    }
    return sDash;
}

void portCompanionDashSetView(int dash, int page) {
    (void)portCompanionDashView();
    if (dash && !sDash) {
        portCompanionFocusLeave(); /* (the controller on the Start menu: given back to the game) */
    }
    sDash = dash != 0;
    sAskPage = dash ? -1 : page;
    if (sSetting != NULL && (dash || page < 0)) {
        /* (remembered: Menu and {B} Dashboard set the setting's view; Journal, Tattle log and Settings only visit the
           Start menu; $TTYD_COMPANION_VIEW only picks the first view) */
        *sSetting = sDash ? 0 : 1;
        sSeen = *sSetting;
        portSettingsSave();
    }
    if (dump()) {
        printf("[companion] dash view: %s (page %d)\n", dash ? "the dashboard" : "the Start menu", page);
        fflush(stdout);
    }
}

int portCompanionDashCopyScale(void) {
    static int sScale;
    if (sScale == 0) {
        const char* v = getenv("TTYD_COMPANION_DASH_SCALE");
        sScale = v != NULL && atoi(v) >= 2 ? 2 : 1;
    }
    return sScale;
}

int portCompanionDashTakePage(void) {
    const int page = sAskPage;
    sAskPage = -1;
    return page;
}

/* --- its own art: win.tpl, the world map --- */

static WindowWork sWin; /* only its res (win.tpl): what the Start menu's box and plate code reads */
static FileEntry* sMapRes;
static char sMapTpl[16];

static int resReady(void) {
#if VERSION >= VERSION_US
    static const char* const kLang[] = {"jp", "us", "ge", "fr", "sp", "it"};
#else
    static const char* const kLang[] = {"jp", "us"};
#endif
    if (sWin.res == NULL && gp != NULL) {
        const u32 lang = (u32)gp->language < sizeof(kLang) / sizeof(kLang[0]) ? (u32)gp->language : 1;
        sWin.res = fileAllocf(4, WIN_DIR "%s/win.tpl", getMarioStDvdRoot(), kLang[lang]);
    }
    return sWin.res != NULL;
}

static TEXPalette* winTpl0(void) {
    return (TEXPalette*)*sWin.res->data;
}

/* the Journal's map for the story so far (winLogMain's own file) */
static TEXPalette* worldTpl(void) {
    const char* name = winGetMapTplName();
    if (sMapRes == NULL || strcmp(sMapTpl, name) != 0) {
#if VERSION >= VERSION_US
        sMapRes = fileAllocf(4, "%s/w/%s/%s", getMarioStDvdRoot(), (u32)gp->language == 0 ? "jp" : "us", name);
#else
        sMapRes = fileAllocf(4, WIN_DIR "jp/%s", getMarioStDvdRoot(), name);
#endif
        snprintf(sMapTpl, sizeof(sMapTpl), "%s", name);
    }
    return sMapRes != NULL ? *(TEXPalette**)sMapRes->data : NULL;
}

/* --- what it shows, and where (hit boxes, as last drawn) --- */

enum {
    HIT_TAB = 1,  /* arg: 0 Party, 1 Items, 2 Badges */
    HIT_MAP,      /* arg: 0 this area, 1 the world */
    HIT_PARTNER,  /* arg: the partner (1-7) */
    HIT_ITEM,     /* arg: its place in the bag */
    HIT_TARGET,   /* arg: the member (0 Mario) */
    HIT_BADGE,    /* arg: its place in the worn list */
    HIT_JOURNAL,
    HIT_TATTLE,
    HIT_SETTINGS,
    HIT_MENU,
    HIT_ENEMY,    /* arg: its card */
    HIT_LOADOUT,  /* arg: the loadout */
};

typedef struct Hit {
    float x0, y0, x1, y1; /* left, top, right, bottom (y up) */
    int what, arg;
} Hit;

#define HITS 72
static Hit sHits[HITS];
static int sHitCount;

static void hit(float x, float y, float w, float h, int what, int arg) {
    if (sHitCount < HITS) {
        Hit* t = &sHits[sHitCount++];
        t->x0 = x;
        t->y0 = y;
        t->x1 = x + w;
        t->y1 = y - h;
        t->what = what;
        t->arg = arg;
    }
}

static int sTab;          /* 0 Party, 1 Items, 2 Badges */
static int sMapWorld;     /* the map: 0 this area, 1 the world */
static int sCursor;       /* the hand in the tab's grid */
static int sItemPick = -1; /* an item picked (its place in the bag): its target next */
static int sTargetCursor; /* 0 Mario, 1 the partner out */
static int sEnemy;        /* the enemy card chosen */
static int sSetUpEnv;

static void envOnce(void) {
    const char* v;
    if (sSetUpEnv) {
        return;
    }
    sSetUpEnv = 1;
    if ((v = getenv("TTYD_COMPANION_DASH_TAB")) != NULL) { /* tests: the tab it shows first */
        sTab = atoi(v) % 3;
    }
    if ((v = getenv("TTYD_COMPANION_DASH_MAP")) != NULL) { /* tests: area or world */
        sMapWorld = v[0] == 'w' || v[0] == 'W' || v[0] == '1';
    }
}

/* tests ($TTYD_COMPANION_DASH_SCENE=field or battle): that page whatever the game is in */
static int scene(int battle) {
    static int sForced = -2;
    if (sForced == -2) {
        const char* v = getenv("TTYD_COMPANION_DASH_SCENE");
        sForced = v == NULL ? -1 : (v[0] == 'b' || v[0] == 'B' || v[0] == '2') ? 1 : 0;
    }
    return sForced >= 0 ? sForced : battle != 0;
}

/* --- the game's data, read (never written) --- */

/* the partner out (an engine, 1-7; 0 none) */
static int partnerOut(void) {
    MarioWork* mp = marioGetPtr();
    if (mp == NULL) {
        return 0;
    }
    return !marioBgmodeChk() ? marioGetParty() : mp->prevPartyMemberId[0];
}

/* the HUD's face for a partner (statuswindow.c's party_icon, Yoshi's by his colour) */
static u16 faceIcon(int party) {
    switch (party) {
    case 1: return ICON_1A4;
    case 2: return ICON_1A5;
    case 3: return ICON_1A6;
    case 4:
        switch (pouchGetPartyColor(4)) {
        case 0: return ICON_1A7;
        case 1: return ICON_1A8;
        case 2: return ICON_1A9;
        case 3: return ICON_1AA;
        case 4: return ICON_1AB;
        case 5: return ICON_1AC;
        default: return ICON_1AD;
        }
    case 5: return ICON_1AE;
    case 6: return ICON_1AF;
    case 7: return ICON_1B0;
    default: return ICON_1A3; /* Mario's */
    }
}

/* the D-pad menu hints' word labels (statuswindow.c): 0 Party, 1 Gear, 2 Badges, 3 Journal */
#if VERSION == VERSION_US || VERSION == VERSION_EU
extern s16 party_icon_tbl[6];
extern s16 gear_icon_tbl[6];
extern s16 badge_icon_tbl[6];
extern s16 journal_icon_tbl[6];
#endif
static u16 labelIcon(int which) {
#if VERSION == VERSION_US || VERSION == VERSION_EU
    const int lang = gp != NULL && (u32)gp->language < 6 ? gp->language : 0;
    switch (which) {
    case 0: return (u16)party_icon_tbl[lang];
    case 1: return (u16)gear_icon_tbl[lang];
    case 2: return (u16)badge_icon_tbl[lang];
    default: return (u16)journal_icon_tbl[lang];
    }
#else
    return (u16)(0x213 + which);
#endif
}

typedef struct Values {
    int hp, maxHp, fp, maxFp, sp, party, partyHp, partyMaxHp, starPoints, coins, level, bpUsed, bpMax;
} Values;

/* what the HUD shows (statuswindow.c's statusGetValue): the pouch's in the field, the units' in a battle */
static void values(Values* v, int battle) {
    PouchData* p = pouchGetPtr();
    memset(v, 0, sizeof(*v));
    v->sp = p->currentSP;
    v->starPoints = p->starPoints;
    v->coins = p->coins;
    v->level = p->level;
    v->bpMax = p->maximumBP;
    v->bpUsed = p->maximumBP - p->availableBP;
    if (battle && seqGetSeq() == SEQ_BATTLE && _battleWorkPointer != NULL) {
        BattleUnit* mario = BattleGetMarioPtr(_battleWorkPointer);
        BattleUnit* party = BattleGetPartyPtr(_battleWorkPointer);
        if (mario != NULL) {
            v->hp = mario->currentHp;
            v->maxHp = mario->maxHp;
            v->fp = mario->currentFp;
            v->maxFp = mario->maxFp;
        }
        if (party != NULL) {
            v->party = BattleTransPartyId(party->currentKind);
            v->partyHp = party->currentHp;
            v->partyMaxHp = party->maxHp;
        }
        return;
    }
    v->hp = p->currentHP;
    v->maxHp = p->maximumHP;
    v->fp = p->currentFP;
    v->maxFp = p->maximumFP;
    v->party = partnerOut();
    if (v->party > 0 && v->party < 8) {
        v->partyHp = p->partyData[v->party].currentHP;
        v->partyMaxHp = p->partyData[v->party].maximumHP;
    } else {
        v->party = 0;
    }
}

/* The party: who has joined (members, port/members.h), each with the Partner wheel's id a tap names (0: none a tap
 * can name: Luigi's partners' are past its 31). TTYD's partners in the partner menu's order, then Paper Mario 64's,
 * the Pixls, Luigi's partners. */
typedef struct Member {
    int m, wheel;
} Member;
#define MEMBERS 21

static int members(Member* out) {
    PouchData* p = pouchGetPtr();
    int i, n = 0;
    for (i = 0; i < PORT_PARTNER_MENU_COUNT && n < MEMBERS; i++) {
        const int id = gPortPartnerMenuOrder[i];
        if (p->partyData[id].flags & POUCH_PARTY_FLAG_JOINED) {
            out[n].m = id;
            out[n++].wheel = id;
        }
    }
    for (i = 1; i < PM64_PARTNER_COUNT && n < MEMBERS; i++) {
        const int m = portMemberOfPm64(i);
        if (m > 0 && portMemberJoined(m) && portMemberAvailable(m)) {
            out[n].m = m;
            out[n++].wheel = PM64_WHEEL_BASE + i;
        }
    }
    for (i = 1; i <= PORT_SPM_PIXLS && n < MEMBERS; i++) {
        const int m = portMemberOfPixl(i);
        if (m > 0 && portMemberJoined(m) && portMemberAvailable(m)) {
            out[n].m = m;
            out[n++].wheel = PORT_PIXL_WHEEL_BASE + i;
        }
    }
    for (i = 1; i < PORT_SL_FRIENDS && n < MEMBERS; i++) {
        const int m = portMemberOfLuigi(i);
        if (m > 0 && portMemberJoined(m) && portMemberAvailable(m)) {
            out[n].m = m;
            out[n++].wheel = 0;
        }
    }
    return n;
}

/* the member out with Mario now (0 none) */
static int memberOut(void) {
    const int engine = partnerOut();
    return engine >= 1 && engine <= 7 ? portMemberWorn(engine) : 0;
}

static int items(int* out) {
    PouchData* p = pouchGetPtr();
    int i, n = 0;
    for (i = 0; i < MAX_HELD_ITEMS && i < 21; i++) {
        if (p->heldItems[i] == ITEM_NULL) {
            break;
        }
        out[n++] = p->heldItems[i];
    }
    return n;
}

static int usable(int id) {
    return id > ITEM_NULL && (itemDataTable[id].usable_locations & 4) != 0;
}

/* the badges worn, each kind once (its count) */
static int worn(int* ids, int* counts) {
    PouchData* p = pouchGetPtr();
    int i, j, n = 0;
    for (i = 0; i < MAX_BADGES; i++) {
        const int id = p->equippedBadges[i];
        if (id == ITEM_NULL) {
            continue;
        }
        for (j = 0; j < n && ids[j] != id; j++) {
        }
        if (j < n) {
            counts[j]++;
        } else if (n < 21) {
            ids[n] = id;
            counts[n++] = 1;
        }
    }
    return n;
}

/* the enemies a battle shows (as the second screen's snapshot: companion_pc.c's fillBattle) */
#define ENEMIES 8
typedef struct Enemy {
    BattleUnit* unit;
    const TattleEntry* tattle;
    int known, hpShown, acting;
} Enemy;

static int tattled(BattleWork* wp, const BattleUnit* unit) {
    int kind = unit->currentKind;
    int flag = swGet(kind + GSWF_TATTLE_BASE) || (wp->tattledUnitTypeFlags[kind / 32] & (1u << (kind % 32)));
    if (unit->flags & UNIT_FLAG_KIND_CHANGED) {
        kind = unit->initialKind;
        flag |= (wp->tattledUnitTypeFlags[kind / 32] & (1u << (kind % 32))) != 0;
    }
    return flag;
}

static int enemies(Enemy* out) {
    BattleWork* wp = _battleWorkPointer;
    int i, n = 0;
    if (seqGetSeq() != SEQ_BATTLE || wp == NULL) {
        return 0;
    }
    for (i = 0; i < BATTLE_UNIT_MAX && n < ENEMIES; i++) {
        BattleUnit* unit = wp->units[i];
        const TattleEntry* t;
        if (unit == NULL || unit->alliance != 1 || unit->kindParams == NULL ||
            (unit->attributeFlags & (UNIT_ATTR_HIDDEN | UNIT_ATTR_NOT_SAMPLED_AS_TARGET))) {
            continue;
        }
        t = battleGetUnitMonosiriPtr(unit->currentKind);
        if (t == NULL || t->tattleBtlTag == NULL) {
            continue; /* (a part of another: a boss's arm) */
        }
        out[n].unit = unit;
        out[n].tattle = t;
        out[n].known = tattled(wp, unit);
        out[n].hpShown = out[n].known || (wp->badgeEquippedFlags & BADGE_FLAG_PEEKABOO);
        out[n].acting = unit->unitId == wp->activeUnitId;
        n++;
    }
    return n;
}

/* --- drawing: the game's primitives --- */

static void drew(float x, float y);

static void textAt(float x, float y, float s, GXColor color, float width, int edge, const char* str) {
    const float before = portButtonsGameTextScale(s);
    drew(x, y);
    winFontInit();
#if VERSION >= VERSION_US
    if (edge) {
        winFontSetEdgeWidth((Vec){x, y, 0.0f}, (Vec){s, s, s}, color, width, "%s", str);
    } else {
        winFontSetWidth((Vec){x, y, 0.0f}, (Vec){s, s, s}, color, width, "%s", str);
    }
#else
    {
        /* JP has no winFontSet(Edge)Width: narrowed to width by its x scale, as winmgr.c does there */
        const float full = s * (float)FontGetMessageWidth(str);
        const float sx = (width > 0.0f && full > width) ? s * width / full : s;
        if (edge) {
            winFontSetEdge((Vec){x, y, 0.0f}, (Vec){sx, s, s}, color, "%s", str);
        } else {
            winFontSet((Vec){x, y, 0.0f}, (Vec){sx, s, s}, color, "%s", str);
        }
    }
#endif
    portButtonsGameTextScale(before);
}

static float textWidth(const char* str, float s) {
    const float before = portButtonsGameTextScale(s);
    const float w = s * FontGetMessageWidth(str);
    portButtonsGameTextScale(before);
    return w;
}

/* centred across (x the middle), squeezed to width */
static void textMid(float x, float y, float s, GXColor color, float width, int edge, const char* str) {
    float w = textWidth(str, s);
    if (w > width) {
        w = width;
    }
    textAt(x - w / 2.0f, y, s, color, width, edge, str);
}

/* Text (the game's encoding, no tags) as lines at most width across at scale s: broken at its spaces and at its
 * own line breaks; a word wider than the width alone on its line (narrowed as it is drawn). How many lines. */
#define DASH_LINE_MAX 112
static int wrapText(const char* text, float s, float width, char lines[][DASH_LINE_MAX], int most) {
    char cur[DASH_LINE_MAX], cand[2 * DASH_LINE_MAX];
    int n = 0;
    cur[0] = '\0';
    while (*text != '\0' && n < most) {
        const char* end;
        int len;
        if (*text == '\n') {
            if (cur[0] != '\0') {
                snprintf(lines[n++], DASH_LINE_MAX, "%s", cur);
                cur[0] = '\0';
            }
            text++;
            continue;
        }
        if (*text == ' ') {
            text++;
            continue;
        }
        for (end = text; *end != '\0' && *end != ' ' && *end != '\n'; end++) {
        }
        len = (int)(end - text) > DASH_LINE_MAX - 2 ? DASH_LINE_MAX - 2 : (int)(end - text);
        snprintf(cand, sizeof(cand), "%s%s%.*s", cur, cur[0] != '\0' ? " " : "", len, text);
        if (cur[0] != '\0' && (strlen(cand) >= DASH_LINE_MAX || textWidth(cand, s) > width)) {
            snprintf(lines[n++], DASH_LINE_MAX, "%s", cur);
            snprintf(cur, sizeof(cur), "%.*s", len, text);
        } else {
            snprintf(cur, sizeof(cur), "%s", cand);
        }
        text = end;
    }
    if (cur[0] != '\0' && n < most) {
        snprintf(lines[n++], DASH_LINE_MAX, "%s", cur);
    }
    return n;
}

static void box(float x, float y, float w, float h) {
    drew(x, y);
    winKirinukiGX(&sWin, 0, x, y, w, h);
}

/* the menu's hand, its fingertip at (x, y), with its shadow (winRootDisp's) */
static void hand(float x, float y) {
    const float bob = (float)fabs(2.0 * sin((double)gp->retraceCount / 8.0));
    winTexInit(winTpl0());
    winTexSet(0, (Vec){x - 16.0f - bob + 2.0f, y - 2.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, kShade);
    winTexSet(0, (Vec){x - 16.0f - bob, y, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, kWhite);
}

/* a GX RGBA8 picture (a face another game's disc or ROM gave), centred at (x, y), d across */
static void texFace(const void* tex, int size, float x, float y, float d, GXColor c) {
    GXTexObj obj;
    Mtx t, sc, m;
    winIconInit();
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXInitTexObj(&obj, (void*)tex, (u16)size, (u16)size, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&obj, GX_TEXMAP0);
    GXSetTevColor(GX_TEVREG0, c);
    PSMTXTrans(t, x, y, 0.0f);
    PSMTXScale(sc, d, d, 1.0f);
    PSMTXConcat(t, sc, m);
    PSMTXConcat(camGetPtr(CAMERA_2D)->view, m, m);
    GXLoadPosMtxImm(m, 0);
    GXSetCurrentMtx(0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-0.5f, -0.5f, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(0.5f, -0.5f, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(0.5f, 0.5f, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(-0.5f, 0.5f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXEnd();
}

/* A member's face, as the Partner wheel and the battle's partner list draw it (ui_kit_pc.c's portUiPartnerIcon):
 * a TTYD partner's own (the battle menu's partner icon, whatever is worn in its place), a Paper Mario 64 partner's
 * from the ROM, a Pixl's from the linked disc, one of Luigi's partners' over its engine's; centred at (x, y). */
static void memberFace(int m, float x, float y, float s, GXColor c) {
    static const u16 kOwn[8] = {0, ICON_155, ICON_156, ICON_157, ICON_158, ICON_15F, ICON_160, ICON_161};
    const int pm64 = m >= PORT_MEMBER_PM64_FIRST && m < PORT_MEMBER_PIXL_FIRST ? portMemberPm64(m) : 0;
    drew(x, y);
    const int pixl = m >= PORT_MEMBER_PIXL_FIRST && m < PORT_MEMBER_LUIGI_FIRST ? portMemberPixl(m) : 0;
    const int luigi = m >= PORT_MEMBER_LUIGI_FIRST ? portMemberLuigi(m) : 0;
    const int host = m >= 1 && m <= 7 ? m : portMemberEngine(m);
    int size = 0;
    const void* tex = pm64 > 0 ? portPm64MenuFace(pm64, &size) : pixl > 0 ? portSpmPixlFace(pixl, &size) : NULL;
    if (tex != NULL && size > 0) {
        texFace(tex, size, x, y, 38.0f * s, c);
        return;
    }
    if (host < 1 || host > 7) {
        return;
    }
    portSpmPixlIconForce(pixl > 0 ? pixl : -1);
    portSlFriendIconForce(luigi > 0 ? luigi : -1);
    winIconInit();
    winIconSet(kOwn[host], (Vec){x, y, 0.0f}, (Vec){s, s, 1.0f}, c);
    portSlFriendIconForce(0);
    portSpmPixlIconForce(0);
}

/* an HUD icon: its quad stands on (x, y), centred across (iconDispGxCol's) */
static void hudIcon(float x, float y, u16 icon, float s) {
    Mtx m, sc;
    drew(x, y);
    PSMTXTrans(m, x, y, 0.0f);
    PSMTXScale(sc, s, s, s);
    PSMTXConcat(m, sc, m);
    iconDispGxCol(m, ICON_DISP_2D, icon, kWhite);
}

static void hudNum(float x, float y, int value, int small) {
    Mtx m;
    PSMTXTrans(m, x, y, 0.0f);
    iconNumberDispGx(m, value, small, kWhite);
}

/* The HUD's rows (statuswindow.c's alwaysDt / partysDt, numDisp, gaugeDisp), each at its own origin (ox, oy) as
 * the HUD's: so each shows at the HUD's sizes and spacing, its parts where the HUD has them. */
static void hudHp(float ox, float oy, u16 face, int hp, int maxHp, int partnerRow) {
    if (!partnerRow) { /* alwaysDt's first three, numDisp's HP and max */
        hudIcon(ox + 108.0f, oy - 40.0f, ICON_1D0, 1.0f);
        hudIcon(ox + 38.0f, oy - 40.0f, face, 1.0f);
        hudIcon(ox + 124.0f, oy - 34.0f, ICON_1D8, 1.0f);
        hudNum(ox + 120.0f - 16.0f, oy - 36.0f, hp, 0);
        hudNum(ox + 186.0f - 16.0f, oy - 35.0f, maxHp, 1);
        return;
    }
    /* partysDt's, the partner's HP and max */
    hudIcon(ox + 108.0f, oy - 76.0f, ICON_1D0, 1.0f);
    hudIcon(ox + 38.0f, oy - 80.0f, face, 1.0f);
    hudIcon(ox + 124.0f, oy - 70.0f, ICON_1D8, 1.0f);
    hudNum(ox + 120.0f - 16.0f, oy - 72.0f, hp, 0);
    hudNum(ox + 186.0f - 16.0f, oy - 72.0f, maxHp, 1);
}

static void hudFp(float ox, float oy, int fp, int maxFp) {
    hudIcon(ox + 288.0f, oy - 40.0f, ICON_1D1, 1.0f);
    hudIcon(ox + 220.0f, oy - 40.0f, ICON_1B1, 1.0f);
    hudIcon(ox + 305.0f, oy - 34.0f, ICON_1D8, 1.0f);
    hudNum(ox + 292.0f - 6.0f, oy - 36.0f, fp, 0);
    hudNum(ox + 358.0f - 6.0f, oy - 35.0f, maxFp, 1);
}

static void hudSp(float ox, float oy, int sp) {
    static const u16 kBack[8] = {ICON_1B7, ICON_1B8, ICON_1B9, ICON_1BA, ICON_1BB, ICON_1BC, ICON_1BD, ICON_1BE};
    static const u16 kWakka[16] = {ICON_1C0, ICON_1C1, ICON_1C2, ICON_1C3, ICON_1C4, ICON_1C5, ICON_1C6, ICON_1C7,
                                   ICON_1C8, ICON_1C9, ICON_1CA, ICON_1CB, ICON_1CC, ICON_1CD, ICON_1CE, ICON_1CF};
    const unsigned got = pouchGetPtr()->starPowersObtained;
    const float x = ox + 260.0f, y = oy - 87.0f + 4.0f;
    int i, max = 0, full, part;
    hudIcon(ox + 360.0f, oy - 76.0f, ICON_1D2, 1.0f);
    hudIcon(ox + 220.0f, oy - 80.0f, ICON_1B2, 0.9f);
    for (i = 0; i < 8; i++) {
        max += (got & (1u << i)) ? 100 : 0;
    }
    sp = sp > max ? max : sp < 0 ? 0 : sp;
    full = sp / 100;
    part = sp % 100 * 15 / 99;
    if (sp % 100 && !part) {
        part = 1;
    }
    if (part) {
        hudIcon(x + (float)(full * 32), y, kWakka[part], 1.0f);
    }
    for (i = 0; i < 8 && (got & (1u << i)); i++) {
        hudIcon(x + (float)(i * 32), y + 12.0f, i < full ? kBack[i] : ICON_1BF, 1.0f);
    }
}

static void hudCoins(float ox, float oy, int starPoints, int coins) {
    hudIcon(ox + 492.0f, oy - 40.0f, ICON_1D3, 1.0f);
    hudIcon(ox + 400.0f, oy - 40.0f, ICON_1B3, 1.0f);
    hudIcon(ox + 490.0f, oy - 40.0f, ICON_1B4, 1.0f);
    hudIcon(ox + 422.0f, oy - 34.0f, ICON_1D6, 1.0f);
    if (coins <= 999) {
        hudIcon(ox + 512.0f, oy - 34.0f, ICON_1D6, 1.0f);
    }
    hudNum(ox + 462.0f, oy - 36.0f, starPoints, 0);
    hudNum(ox + 572.0f, oy - 36.0f, coins, 0);
}

/* The stats panel (the right column's top, x..x+w, from top): the HUD's rows, and beside them the Mario page's
 * level and BP and the Star Points to the next level. */
#define STATS_H 176.0f

static void statsPanel(float x, float top, float w, const Values* v) {
    enum { ROW_HP, ROW_PARTNER, ROW_FP, ROW_SP, ROW_COINS };
    const float left = x + 14.0f;
    const float side = x + w - 98.0f; /* the column beside the HUD's rows */
    int rows[5], n = 0, k;
    float pitch;
    char buf[64];
    box(x, top, w, STATS_H);
    /* The HUD's rows, those Mario has (the partner's with one out, the Star Power gauge once he has a Crystal
       Star's), spread down the box: none of it left empty. Each row's banner centred in its share. */
    rows[n++] = ROW_HP;
    if (v->party > 0) {
        rows[n++] = ROW_PARTNER;
    }
    rows[n++] = ROW_FP;
    if (pouchGetPtr()->starPowersObtained) {
        rows[n++] = ROW_SP;
    }
    rows[n++] = ROW_COINS;
    pitch = (STATS_H - 10.0f) / (float)n;
    for (k = 0; k < n; k++) {
        /* the banner's foot: the HUD's rows stand on oy - 40 (the partner's and the gauge's on oy - 76) */
        const float foot = top - 5.0f - pitch * (float)k - pitch / 2.0f - 15.0f;
        switch (rows[k]) {
        case ROW_HP: hudHp(left - 20.0f, foot + 40.0f, ICON_1A3, v->hp, v->maxHp, 0); break;
        case ROW_PARTNER: hudHp(left - 20.0f, foot + 76.0f, faceIcon(v->party), v->partyHp, v->partyMaxHp, 1); break;
        case ROW_FP: hudFp(left - 204.0f, foot + 40.0f, v->fp, v->maxFp); break;
        case ROW_SP: hudSp(left - 204.0f, foot + 76.0f, v->sp); break;
        default: hudCoins(left - 384.0f, foot + 40.0f, v->starPoints, v->coins); break;
        }
    }
    /* beside, in the game's font at the Mario page's size: Lvl. (its icon and word), BP worn of all (its BP icon),
       and its Star Points (its word, then its icon and the points of the 100 a level takes) */
    winIconInit();
    winIconSet(ICON_19E, (Vec){side + 12.0f, top - 26.0f, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, kWhite);
    snprintf(buf, sizeof(buf), "%s %d", msgSearch("msg_menu_mario_level"), v->level);
    textAt(side + 28.0f, top - 12.0f, 0.95f, kBlack, 66.0f, 0, buf);
    winIconInit();
    winIconSet(ICON_1A1, (Vec){side + 12.0f, top - 60.0f, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, kWhite);
    snprintf(buf, sizeof(buf), "%d/%d", v->bpUsed, v->bpMax);
    textAt(side + 28.0f, top - 46.0f, 0.95f, kBlack, 66.0f, 0, buf);
    textAt(side, top - 80.0f, 0.75f, kBlack, 94.0f, 0, msgSearch("msg_menu_mario_num_sp"));
    winIconInit();
    winIconSet(ICON_18C, (Vec){side + 12.0f, top - 118.0f, 0.0f}, (Vec){0.8f, 0.8f, 0.8f}, kWhite);
    snprintf(buf, sizeof(buf), "%d/100", v->starPoints);
    textAt(side + 28.0f, top - 104.0f, 0.95f, kBlack, 66.0f, 0, buf);
}

/* a plate as a button: the help box's title plate when chosen, the Party page's name plate when not (winNameGX) */
static void plate(float x, float y, float w, int chosen) {
    drew(x, y);
    winNameGX(&sWin, chosen ? 1 : 0, x, y, w, 32.0f);
}

/* --- the map panel --- */

static PortAreaView sArea;
static char sAreaMap[32];
static int sAreaOk;

/* the area's map, made again when the room changes (portAreaMapBuild: the rooms seen, Mario's) */
static void areaUpdate(void) {
    if (gp == NULL || strcmp(sAreaMap, gp->currentMapName) == 0) {
        return;
    }
    snprintf(sAreaMap, sizeof(sAreaMap), "%s", gp->currentMapName);
    sAreaOk = portAreaMapBuild(NULL, &sArea) && sArea.roomCount > 0;
}

/* a line of the Journal map's frame texture (0xBF, 8 x 8) from a to b, its thickness t */
static void line(float ax, float ay, float bx, float by, float t, GXColor color) {
    const float dx = bx - ax, dy = by - ay;
    const float len = sqrtf(dx * dx + dy * dy);
    if (len < 1.0f) {
        return;
    }
    winTexSetRot(0xBF, (Vec){(ax + bx) / 2.0f, (ay + by) / 2.0f, 0.0f}, (Vec){len / 8.0f, t / 8.0f, 1.0f}, color,
                 atan2f(dy, dx) * 57.29578f);
}

static void areaMapDisp(float x0, float y0, float w, float h) {
    int i, minX = 9999, minY = 9999, maxX = -9999, maxY = -9999;
    float cell, cx0, cy0, dot;
    float rx[PORT_AREA_VIEW_ROOMS], ry[PORT_AREA_VIEW_ROOMS];
    areaUpdate();
    if (!sAreaOk) {
        textMid(x0 + w / 2.0f, y0 - h / 2.0f + 10.0f, 0.7f, kBlack, w - 20.0f, 0,
                portTrGame("This place has no map."));
        return;
    }
    for (i = 0; i < sArea.roomCount; i++) {
        const PortAreaViewRoom* r = &sArea.rooms[i];
        minX = r->x < minX ? r->x : minX;
        maxX = r->x > maxX ? r->x : maxX;
        minY = r->y < minY ? r->y : minY;
        maxY = r->y > maxY ? r->y : maxY;
    }
    /* the grid as big as the panel takes it (the exits' arrows reach 0.45 of a cell past the rooms at the edges:
       0.9 of a cell kept round them), its cells square */
    cell = w / ((float)(maxX - minX + 1) + 0.9f);
    if (h / ((float)(maxY - minY + 1) + 0.9f) < cell) {
        cell = h / ((float)(maxY - minY + 1) + 0.9f);
    }
    cell = cell > 150.0f ? 150.0f : cell;
    cx0 = x0 + (w - cell * (float)(maxX - minX + 1)) / 2.0f + cell / 2.0f;
    cy0 = y0 - (h - cell * (float)(maxY - minY + 1)) / 2.0f - cell / 2.0f;
    for (i = 0; i < sArea.roomCount; i++) {
        rx[i] = cx0 + (float)(sArea.rooms[i].x - minX) * cell;
        ry[i] = cy0 - (float)(sArea.rooms[i].y - minY) * cell;
    }
    dot = cell / 34.0f;
    dot = dot > 2.4f ? 2.4f : dot < 0.5f ? 0.5f : dot;
    winTexInit(winTpl0());
    /* the ways between the rooms, then out of the area (an arrow the way it goes) */
    for (i = 0; i < sArea.linkCount; i++) {
        const PortAreaViewLink* l = &sArea.links[i];
        const GXColor c = l->taken ? kWhite : kDim;
        const float t = 2.0f + 2.0f * dot;
        if (l->a < 0 || l->a >= sArea.roomCount) {
            continue;
        }
        if (l->b >= 0 && l->b < sArea.roomCount) {
            line(rx[l->a], ry[l->a], rx[l->b], ry[l->b], t, c);
        } else {
            /* 1 north, clockwise to 8 north-west; 0 east */
            static const float kDx[9] = {1, 0, 0.7f, 1, 0.7f, 0, -0.7f, -1, -0.7f};
            static const float kDy[9] = {0, 1, 0.7f, 0, -0.7f, -1, -0.7f, 0, 0.7f};
            static const u32 kArrow[9] = {0xBC, 0xBD, 0xBD, 0xBC, 0xBE, 0xBE, 0xBE, 0xBB, 0xBD};
            const int d = l->dir >= 0 && l->dir <= 8 ? l->dir : 0;
            const float ex = rx[l->a] + kDx[d] * cell * 0.45f, ey = ry[l->a] + kDy[d] * cell * 0.45f;
            line(rx[l->a], ry[l->a], ex, ey, t, c);
            winTexSet(kArrow[d], (Vec){ex, ey, 0.0f}, (Vec){0.5f * dot, 0.5f * dot, 1.0f}, c);
        }
    }
    /* the rooms: the Journal map's big dots, dark where this file hasn't been */
    for (i = 0; i < sArea.roomCount; i++) {
        winTexSet(0xBA, (Vec){rx[i], ry[i], 0.0f}, (Vec){dot, dot, 1.0f}, sArea.rooms[i].visited ? kWhite : kDim);
    }
    /* each room's label beside its dot, as the Area map page labels them: the game names its areas, not their
       rooms (its map text is the area's name, over the panel), so a room is its number ("01"), "?" not yet seen */
    if (cell >= 44.0f) {
        const float s = cell >= 80.0f ? 0.75f : 0.6f;
        for (i = 0; i < sArea.roomCount; i++) {
            const PortAreaViewRoom* r = &sArea.rooms[i];
            const char* label = r->visited && strlen(r->map) > 4 ? r->map + 4 : "?";
            textAt(rx[i] + 9.0f * dot, ry[i] - 4.0f * dot, s, r->visited ? kBlack : kDim, cell * 0.4f, 0, label);
        }
    }
    /* Mario where he is: his face from the HUD */
    for (i = 0; i < sArea.roomCount; i++) {
        if (sArea.rooms[i].here) {
            const float bob = (float)fabs(3.0 * sin((double)gp->retraceCount / 10.0));
            const float face = 0.5f + 0.35f * dot;
            winIconInit();
            winIconSet(ICON_1A3, (Vec){rx[i], ry[i] + 10.0f * dot + bob, 0.0f}, (Vec){face, face, face}, kWhite);
        }
    }
}

/* the chapter's goal icon for the story now (winLogDisp's map: none between chapters) */
static int goalIcon(void) {
    const int sw = swByteGet(GSW_STORY_PROGRESS);
    if (sw >= 0x13 && sw < 0x37) return ICON_197;
    if (sw >= 0x41 && sw < 0x70) return ICON_198;
    if (sw >= 0x79 && sw < 0xA4) return ICON_19A;
    if (sw >= 0xAF && sw < 0xD5) return ICON_19C;
    if (sw >= 0xDE && sw < 0x105) return ICON_19D;
    if (sw >= 0x110 && sw < 0x152) return ICON_199;
    if (sw >= 0x15C && sw < 0x175) return ICON_19B;
    return -1;
}

/* a texture of a palette, centred at (x, y), its size times s, filtered (the world map, made small) */
static void texLinear(TEXPalette* tpl, u32 id, float x, float y, float s) {
    GXTexObj obj;
    Mtx t, sc, m;
    winTexInit(tpl);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    TEXGetGXTexObjFromPalette(tpl, &obj, id);
    GXInitTexObjLOD(&obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&obj, GX_TEXMAP0);
    GXSetTevColor(GX_TEVREG0, kWhite);
    PSMTXTrans(t, x, y, 0.0f);
    PSMTXScale(sc, s * GXGetTexObjWidth(&obj), s * GXGetTexObjHeight(&obj), 1.0f);
    PSMTXConcat(t, sc, m);
    PSMTXConcat(camGetPtr(CAMERA_2D)->view, m, m);
    GXLoadPosMtxImm(m, 0);
    GXSetCurrentMtx(0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-0.5f, -0.5f, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(0.5f, -0.5f, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(0.5f, 0.5f, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(-0.5f, 0.5f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXEnd();
}

static void worldMapDisp(float x0, float y0, float w, float h) {
    TEXPalette* tpl = worldTpl();
    GXTexObj obj;
    float s, cx, cy, dx, dy;
    const char* area;
    const char* name;
    int goal;
    if (tpl == NULL) {
        return;
    }
    TEXGetGXTexObjFromPalette(tpl, &obj, 0);
    s = w / (float)GXGetTexObjWidth(&obj);
    if (h / (float)GXGetTexObjHeight(&obj) < s) {
        s = h / (float)GXGetTexObjHeight(&obj);
    }
    cx = x0 + w / 2.0f;
    cy = y0 - h / 2.0f;
    texLinear(tpl, 0, cx, cy, s);
    /* the story's next place: the chapter's goal icon at its dot (the Journal's own pin icon there) */
    goal = goalIcon();
    if (portJournalNextStep(&area, &name) && portLogAreaDot(area, &dx, &dy)) {
        winIconInit();
        winIconSet(goal >= 0 ? goal : ICON_197, (Vec){cx + dx * s, cy + dy * s + 14.0f, 0.0f},
                   (Vec){0.7f, 0.7f, 0.7f}, kWhite);
    }
    /* Mario at his area's dot */
    if (portLogAreaDot(gp->currentAreaName, &dx, &dy)) {
        const float bob = (float)fabs(3.0 * sin((double)gp->retraceCount / 10.0));
        winIconInit();
        winIconSet(ICON_1A3, (Vec){cx + dx * s, cy + dy * s + 10.0f + bob, 0.0f}, (Vec){0.7f, 0.7f, 0.7f}, kWhite);
    }
}

static void mapPanel(float x, float top, float w, float h) {
    char tag[48];
    box(x, top, w, h);
    snprintf(tag, sizeof(tag), "menu_monosiri_%s", gp->currentAreaName);
    textMid(x + w / 2.0f, top - 8.0f, 0.75f, kBlack, w - 24.0f, 0, msgSearch(tag));
    if (sMapWorld) {
        worldMapDisp(x + 8.0f, top - 32.0f, w - 16.0f, h - 40.0f);
    } else {
        areaMapDisp(x + 8.0f, top - 32.0f, w - 16.0f, h - 40.0f);
    }
}

/* --- the tabs --- */

/* A tab's grid: as big as its count lets it be in the tab's box over the chosen one's lines (GRID_H down), its
 * cells square, from 84 across (168 of the Thor's pixels) down to 40 (80 of them: the 20 items a bag holds), the
 * grid centred across. Its columns are the hand's too (press). */
#define GRID_H 126.0f
#define CELL_MOST 84.0f
#define CELL_BASE 41.0f /* (the size the icons' scales were set for) */

static int sFocusRow; /* the hand: 0 in the tab, 1 on the bottom row (sBottom: which) */
static int sBottom;
static int sCols = 7; /* the grid's columns, as last drawn */
static float sCell = CELL_BASE, sGridX;

static void gridFit(float x, float w, int n) {
    const float across = w - 14.0f;
    int c;
    sCols = 7;
    sCell = 0.0f;
    for (c = 1; c <= 7; c++) {
        const int rows = n <= 0 ? 1 : (n + c - 1) / c;
        float cell = across / (float)c;
        if (GRID_H / (float)rows < cell) {
            cell = GRID_H / (float)rows;
        }
        if (cell > CELL_MOST) {
            cell = CELL_MOST;
        }
        if (cell > sCell + 0.5f) {
            sCell = cell;
            sCols = c;
        }
    }
    if (n > 0 && sCols > n) {
        sCols = n;
    }
    sGridX = x + 7.0f + (across - sCell * (float)sCols) / 2.0f;
}

static void grid(float top, int i, float* cx, float* cy) {
    *cx = sGridX + sCell / 2.0f + (float)(i % sCols) * sCell;
    *cy = top - 6.0f - sCell / 2.0f - (float)(i / sCols) * sCell;
}

/* an icon's scale for the grid's cell (s at the base cell's size) */
static float cellScale(float s) {
    return s * sCell / CELL_BASE;
}

static void partyTab(float x, float top, float w) {
    Member list[MEMBERS];
    const int n = members(list), out = memberOut();
    int i, hp = 0, maxHp = 0;
    char buf[96];
    if (n == 0) {
        textMid(x + w / 2.0f, top - 60.0f, 0.7f, kBlack, w - 20.0f, 0, portTrGame("No partners yet."));
        return;
    }
    sCursor = sCursor >= n ? n - 1 : sCursor;
    gridFit(x, w, n);
    for (i = 0; i < n; i++) {
        float cx, cy;
        const float sc = cellScale(list[i].m == out ? 1.1f : 0.9f);
        grid(top, i, &cx, &cy);
        memberFace(list[i].m, cx, cy, sc, portMemberAvailable(list[i].m) ? kWhite : kDim);
        hit(cx - sCell / 2.0f, cy + sCell / 2.0f, sCell, sCell, HIT_PARTNER, i);
        if (sFocusRow == 0 && i == sCursor) {
            hand(cx - sCell * 0.44f, cy);
        }
    }
    portMemberHp(list[sCursor].m, &hp, &maxHp);
    snprintf(buf, sizeof(buf), "%s  %d/%d", portMemberGameName(list[sCursor].m), hp, maxHp);
    textAt(x + 14.0f, top - 136.0f, 0.85f, kBlack, w - 28.0f, 0, buf);
    textAt(x + 14.0f, top - 168.0f, 0.72f, kBlack, w - 28.0f, 0,
           portTrGame(list[sCursor].m == out       ? "With Mario now."
                      : list[sCursor].wheel == 0 ? "Switch to them on the Partner wheel."
                                                 : "{A} Switch partner"));
}

static void itemsTab(float x, float top, float w) {
    int ids[21];
    const int n = items(ids);
    int i;
    if (n == 0) {
        textMid(x + w / 2.0f, top - 60.0f, 0.7f, kBlack, w - 20.0f, 0, portTrGame("No items."));
        return;
    }
    sCursor = sCursor >= n ? n - 1 : sCursor;
    gridFit(x, w, n);
    for (i = 0; i < n; i++) {
        float cx, cy;
        const float sc = cellScale(0.8f);
        grid(top, i, &cx, &cy);
        drew(cx, cy);
        if (usable(ids[i])) {
            winIconInit();
        } else {
            winIconGrayInit();
        }
        winIconSet(itemDataTable[ids[i]].icon_id, (Vec){cx, cy, 0.0f}, (Vec){sc, sc, sc}, kWhite);
        hit(cx - sCell / 2.0f, cy + sCell / 2.0f, sCell, sCell, HIT_ITEM, i);
        if (sFocusRow == 0 && i == sCursor && sItemPick < 0) {
            hand(cx - sCell * 0.4f, cy);
        }
    }
    textAt(x + 14.0f, top - 136.0f, 0.85f, kBlack, w - 28.0f, 0, msgSearch(itemDataTable[ids[sCursor]].name));
    if (sItemPick >= 0) {
        /* whom for: Mario, the partner out (their HUD faces) */
        const int out = partnerOut();
        const int count = out > 0 && out < 8 ? 2 : 1;
        int t;
        textAt(x + 14.0f, top - 166.0f, 0.72f, kBlack, 100.0f, 0, portTrGame("Use on:"));
        for (t = 0; t < count; t++) {
            const float cx = x + 130.0f + (float)t * 64.0f, cy = top - 176.0f;
            winIconInit();
            winIconSet(t == 0 ? ICON_1A3 : faceIcon(out), (Vec){cx, cy, 0.0f}, (Vec){0.9f, 0.9f, 1.0f}, kWhite);
            hit(cx - 26.0f, cy + 22.0f, 52.0f, 44.0f, HIT_TARGET, t == 0 ? 0 : portMemberWorn(out));
            if (t == sTargetCursor) {
                hand(cx - 18.0f, cy);
            }
        }
    } else if (usable(ids[sCursor])) {
        textAt(x + 14.0f, top - 168.0f, 0.72f, kBlack, w - 28.0f, 0, portTrGame("{A} Use"));
    }
}

static void wornTab(float x, float top, float w) {
    int ids[21], counts[21];
    const int n = worn(ids, counts);
    int i;
    char buf[96];
    if (n == 0) {
        textMid(x + w / 2.0f, top - 60.0f, 0.7f, kBlack, w - 20.0f, 0, portTrGame("No badges worn."));
        return;
    }
    sCursor = sCursor >= n ? n - 1 : sCursor;
    gridFit(x, w, n);
    for (i = 0; i < n; i++) {
        float cx, cy;
        const float sc = cellScale(0.8f);
        grid(top, i, &cx, &cy);
        drew(cx, cy);
        winIconInit();
        winIconSet(itemDataTable[ids[i]].icon_id, (Vec){cx, cy, 0.0f}, (Vec){sc, sc, sc}, kWhite);
        if (counts[i] > 1) {
            snprintf(buf, sizeof(buf), "%d", counts[i]);
            textAt(cx + sCell * 0.2f, cy - sCell * 0.1f, cellScale(0.55f), kWhite, sCell * 0.5f, 1, buf);
        }
        hit(cx - sCell / 2.0f, cy + sCell / 2.0f, sCell, sCell, HIT_BADGE, i);
        if (sFocusRow == 0 && i == sCursor) {
            hand(cx - sCell * 0.4f, cy);
        }
    }
    snprintf(buf, sizeof(buf), "%s  %d BP", msgSearch(itemDataTable[ids[sCursor]].name), itemDataTable[ids[sCursor]].bp_cost);
    textAt(x + 14.0f, top - 136.0f, 0.85f, kBlack, w - 28.0f, 0, buf);
    textAt(x + 14.0f, top - 168.0f, 0.72f, kBlack, w - 28.0f, 0, portTrGame("{A} Take off"));
}

/* Badge loadouts (the setting "badge_loadouts", port/gameplus.h): the file's loadouts, a row each (its name, its
 * badges' icons, how many), A or a tap on the chosen one wears it: the Settings tab's Badge loadouts form's Wear
 * row, sent as the Start menu's copy sends it (PORT_COMPANION_TAP_FORM: the form, the row, A) */
static int loadoutsOn(void) {
    return portGameplus("badge_loadouts") && portLoadoutGet(0, NULL, 0) >= 0;
}

/* the form's place in the forms' list (its tap names it), -1 none */
static int loadoutForm(void) {
    int f;
    for (f = 0; f < gPortPauseFormCount; f++) {
        if (gPortPauseForms[f] != NULL && gPortPauseForms[f]->section != NULL &&
            strcmp(gPortPauseForms[f]->section, "Badge loadouts") == 0) {
            return f;
        }
    }
    return -1;
}

#define LOADOUT_ROW 40.0f

/* a loadout's line as the Start menu's Badges page shows it: its number and name (as typed, in the game's
 * encoding), its badges and BP; "1. (empty)" when it has none */
static void loadoutLine(int i, char* out, int size) {
    char raw[PORT_LOADOUT_NAME], name[64], num[8];
    int found = 0;
    const int count = portLoadoutGet(i, raw, sizeof(raw));
    size_t nameLen, numLen;
    if (count <= 0) {
        snprintf(out, size, portTrGame("%d. (empty)"), i + 1);
        return;
    }
    portTextForGame(raw[0] != '\0' ? raw : "-", name, sizeof(name));
    snprintf(num, sizeof(num), "%d", i + 1);
    nameLen = strlen(name);
    numLen = strlen(num);
    if (nameLen > numLen && strcmp(name + nameLen - numLen, num) == 0) {
        /* (a name that ends in its number, "Loadout 1": no "1." before it) */
        snprintf(out, size, portTrGame("%s: %d badges, %d BP"), name, count, portLoadoutCost(i, &found));
    } else {
        snprintf(out, size, portTrGame("%d. %s: %d badges, %d BP"), i + 1, name, count, portLoadoutCost(i, &found));
    }
}

static void loadoutsTab(float x, float top, float w) {
    char lines[2][DASH_LINE_MAX];
    int i, n, k;
    sCursor = sCursor >= PORT_LOADOUT_COUNT ? PORT_LOADOUT_COUNT - 1 : sCursor;
    for (i = 0; i < PORT_LOADOUT_COUNT; i++) {
        char buf[128];
        short ids[8];
        const float ry = top - 6.0f - (float)i * LOADOUT_ROW;
        const int count = portLoadoutGet(i, NULL, 0);
        const int shown = portLoadoutBadges(i, ids, 3);
        loadoutLine(i, buf, sizeof(buf));
        /* its line, then its first three badges' icons at the right */
        textAt(x + 34.0f, ry - 10.0f, 0.75f, count > 0 ? kBlack : kDim, w - 34.0f - (shown > 0 ? 92.0f : 12.0f), 0,
               buf);
        for (k = 0; k < shown && k < 3; k++) {
            drew(x + w - 70.0f + (float)k * 26.0f, ry - LOADOUT_ROW / 2.0f);
            winIconInit();
            winIconSet(itemDataTable[ids[k]].icon_id,
                       (Vec){x + w - 70.0f + (float)k * 26.0f, ry - LOADOUT_ROW / 2.0f, 0.0f}, (Vec){0.6f, 0.6f, 0.6f},
                       kWhite);
        }
        hit(x, ry, w, LOADOUT_ROW, HIT_LOADOUT, i);
        if (sFocusRow == 0 && i == sCursor) {
            hand(x + 28.0f, ry - LOADOUT_ROW / 2.0f);
        }
    }
    /* what A does on the chosen one: wear it, or (empty) how it fills, on two lines if it takes them */
    n = wrapText(portTrGame(portLoadoutGet(sCursor, NULL, 0) > 0 ? "{A} Wear" : "This loadout is empty: Store worn fills it."),
                 0.68f, w - 28.0f, lines, 2);
    for (k = 0; k < n; k++) {
        textAt(x + 14.0f, top - 6.0f - 4.0f * LOADOUT_ROW - 4.0f - (float)k * 18.0f, 0.68f, kBlack, w - 28.0f, 0,
               lines[k]);
    }
}

static void badgesTab(float x, float top, float w) {
    if (loadoutsOn()) {
        loadoutsTab(x, top, w);
    } else {
        wornTab(x, top, w);
    }
}

/* the three tabs over the tab's box: the D-pad hints' word labels on plates, {L} and {R} beside */
static void tabs(float x, float top, float w) {
    int i;
    const float tw = (w - 48.0f) / 3.0f;
    textAt(x + 2.0f, top - 6.0f, 0.75f, kWhite, 22.0f, 1, "{L}");
    textAt(x + w - 20.0f, top - 6.0f, 0.75f, kWhite, 22.0f, 1, "{R}");
    for (i = 0; i < 3; i++) {
        const float px = x + 24.0f + (float)i * tw;
        plate(px, top, tw - 4.0f, i == sTab);
        hudIcon(px + (tw - 4.0f) / 2.0f, top - 30.0f, labelIcon(i), 0.8f);
        hit(px, top + 4.0f, tw - 4.0f, 40.0f, HIT_TAB, i);
    }
}

/* The bottom row: the Start menu's pages. Each with its button's glyph: Journal {Y}, Menu {X}; Tattle log and
 * Settings the HUD's own control pad (its D-pad menu hints' cross: the hand goes down to the row from the tab with
 * the D-pad, {A} there), and {A} on the one the hand is on. (The game's font has no D-pad icon: {DPAD} there is the
 * word.) */
enum { BOTTOM_JOURNAL, BOTTOM_TATTLE, BOTTOM_SETTINGS, BOTTOM_MENU, BOTTOMS };
static const int kBottomHit[BOTTOMS] = {HIT_JOURNAL, HIT_TATTLE, HIT_SETTINGS, HIT_MENU};

static void bottomRow(float x, float top, float w, float h) {
    static const char* const kLabel[BOTTOMS] = {"{Y}", "Tattle log", "Settings", "{X} Menu"};
    const float bw = (w - 3.0f * 8.0f) / (float)BOTTOMS;
    int i;
    for (i = 0; i < BOTTOMS; i++) {
        const float bx = x + (float)i * (bw + 8.0f);
        const int chosen = sFocusRow == 1 && sBottom == i;
        box(bx, top, bw, h);
        if (i == BOTTOM_JOURNAL) {
            /* the HUD's Journal word, its glyph before it */
            const char* g = chosen ? "{A}" : kLabel[i];
            textAt(bx + bw / 2.0f - 36.0f - textWidth(g, 0.8f), top - h / 2.0f + 10.0f, 0.8f, kBlack, 40.0f, 0, g);
            hudIcon(bx + bw / 2.0f + 8.0f, top - h + 12.0f, labelIcon(3), 0.85f);
        } else if (i == BOTTOM_MENU) {
            textMid(bx + bw / 2.0f, top - h / 2.0f + 10.0f, 0.8f, kBlack, bw - 14.0f, 0, portTrGame(kLabel[i]));
        } else {
            /* the control pad's cross (the HUD's menu hints', 0.5 of its size), or {A} with the hand on it; the
               word after it */
            const char* word = portTrGame(kLabel[i]);
            const float ww = textWidth(word, 0.8f) > bw - 54.0f ? bw - 54.0f : textWidth(word, 0.8f);
            const float gx = bx + (bw - ww - 34.0f) / 2.0f; /* (the glyph's 28 across, 6 between) */
            if (chosen) {
                textAt(gx + 14.0f - textWidth("{A}", 0.8f) / 2.0f, top - h / 2.0f + 10.0f, 0.8f, kBlack, 30.0f, 0,
                       "{A}");
            } else {
                hudIcon(gx + 14.0f, top - h / 2.0f - 14.0f, ICON_212, 0.5f);
            }
            textAt(gx + 34.0f, top - h / 2.0f + 10.0f, 0.8f, kBlack, bw - 54.0f, 0, word);
        }
        if (chosen) {
            hand(bx + 6.0f, top - h / 2.0f);
        }
        hit(bx, top, bw, h, kBottomHit[i], 0);
    }
}

/* the story's next step (the Journal's hint, port/include/port/journal_hint.h) on one line */
static void objective(float x, float top, float w) {
    char line1[256];
    const char* hint = portJournalHintMsg("pc_menu_hint");
    int i;
    snprintf(line1, sizeof(line1), "%s", hint != NULL ? hint : "");
    for (i = 0; line1[i] != '\0'; i++) {
        if (line1[i] == '\n') {
            line1[i] = ' ';
        }
    }
    plate(x, top, w, 1);
    textAt(x + 14.0f, top - 5.0f, 0.8f, kWhite, w - 36.0f, 1, line1);
}

/* --- the pages: its canvas (port/companion_dash.h), 620 x 540 units, a unit two of the Thor's pixels --- */

#define LEFT (-304.0f)
#define RIGHT (4.0f)
#define COLW 300.0f
#define FULLW 608.0f
#define TOP 266.0f      /* the objective's plate */
#define MAIN_TOP 228.0f /* the map and the values */
#define TAB_TOP 46.0f
#define CONTENT_TOP 8.0f
#define CONTENT_H 206.0f
#define BOTTOM_TOP (-206.0f)
#define BOTTOM_H 58.0f

static void fieldDisp(void) {
    Values v;
    values(&v, 0);
    objective(LEFT, TOP, FULLW);
    /* left: the map, its two views under it ({Z} turns it) */
    mapPanel(LEFT, MAIN_TOP, COLW, 380.0f);
    plate(LEFT, -160.0f, COLW / 2.0f - 4.0f, !sMapWorld);
    textMid(LEFT + COLW / 4.0f, -164.0f, 0.8f, sMapWorld ? kBlack : kWhite, COLW / 2.0f - 16.0f, !sMapWorld,
            portTrGame(sMapWorld ? "{Z} This area" : "This area"));
    hit(LEFT, -154.0f, COLW / 2.0f - 4.0f, 46.0f, HIT_MAP, 0);
    plate(LEFT + COLW / 2.0f + 4.0f, -160.0f, COLW / 2.0f - 4.0f, sMapWorld);
    textMid(LEFT + COLW * 0.75f, -164.0f, 0.8f, sMapWorld ? kWhite : kBlack, COLW / 2.0f - 16.0f, sMapWorld,
            portTrGame(sMapWorld ? "World" : "{Z} World"));
    hit(LEFT + COLW / 2.0f + 4.0f, -154.0f, COLW / 2.0f - 4.0f, 46.0f, HIT_MAP, 1);
    /* right: the values, the tabs */
    statsPanel(RIGHT, MAIN_TOP, COLW, &v);
    tabs(RIGHT, TAB_TOP, COLW);
    box(RIGHT, CONTENT_TOP, COLW, CONTENT_H);
    switch (sTab) {
    case 0: partyTab(RIGHT, CONTENT_TOP, COLW); break;
    case 1: itemsTab(RIGHT, CONTENT_TOP, COLW); break;
    default: badgesTab(RIGHT, CONTENT_TOP, COLW); break;
    }
    /* bottom: the Start menu's pages */
    bottomRow(LEFT, BOTTOM_TOP, FULLW, BOTTOM_H);
}

/* The Tattle Log's text as one string in out: its tags out, a page a line break; its own line breaks (the log's
 * width) as spaces where the language puts spaces between its words, so wrapText breaks it for the card's width
 * (JP's kept: no spaces to break at) */
static void plainText(const char* src, char* out, int size) {
    int k = 0;
    out[0] = '\0';
    if (src == NULL) {
        return;
    }
    while (*src != '\0' && k < size - 1) {
        if (*src == '<') {
            const int page = src[1] == 'p' && src[2] == '>';
            while (*src != '\0' && *src != '>') {
                src++;
            }
            if (*src == '>') {
                src++;
            }
            if (page && k > 0) {
                out[k++] = '\n';
            }
            continue;
        }
        if (*src == '\n') {
#if VERSION == VERSION_JP
            out[k++] = '\n';
#else
            out[k++] = gp != NULL && gp->language == 0 ? '\n' : ' ';
#endif
            src++;
            continue;
        }
        out[k++] = *src++;
    }
    out[k] = '\0';
}

/* the battle's HP bar (BattleDrawEnemyHPBar's frame and fill), at (x, y) its left middle, s times its size */
static void hpBar(float x, float y, float s, int hp, int maxHp) {
    const float r = maxHp > 0 ? (float)(hp < 0 ? 0 : hp > maxHp ? maxHp : hp) / (float)maxHp : 0.0f;
    drew(x, y);
    btlDispGXInit2DRasta();
    GXLoadPosMtxImm(camGetPtr(CAMERA_2D)->view, 0);
    btlDispTexPlane(VERSION_PICK(10, 17), kWhite, 0, x + 20.0f * s, y, 0.0f, s, s);
    btlDispTexPlane(VERSION_PICK(11, 18), kWhite, 0, x + 20.0f * s - 20.0f * s * (1.0f - r), y, 0.0f, r * s, s);
}

/* --- the enemies' pictures: the Tattle Log's (win_log.c's card): the unit kind's own model (its TattleEntry's,
 * or a Super Paper Mario enemy's own) standing in its card's pose, in the second screen's own poses (its frame's
 * AnimationWork, companion_menu_aurora.c: never the battle's), drawn on the card. A Paper Mario 64 enemy's card
 * has its ROM sprite, not a model: none here (its host's model would be a stand-in). Let go once the battle is. --- */
static struct {
    int kind;  /* -1 none */
    s32 pose;  /* -1 not made yet (its files still coming) */
    int used;  /* drawn this frame */
} sPic[ENEMIES];
static int sPicSet;

static void picsRelease(void) {
    int i;
    for (i = 0; i < ENEMIES; i++) {
        if (sPicSet && sPic[i].pose >= 0) {
            animPoseRelease(sPic[i].pose);
        }
        sPic[i].kind = -1;
        sPic[i].pose = -1;
        sPic[i].used = 0;
    }
    sPicSet = 1;
}

void portCompanionDashPicturesFree(void) {
    int i, any = 0;
    for (i = 0; i < ENEMIES && sPicSet; i++) {
        any |= sPic[i].pose >= 0;
    }
    if (any) {
        picsRelease();
    }
}

/* what became of a card's picture (said once per card with $TTYD_COMPANION_DUMP) */
enum { PIC_DRAWN, PIC_NO_SLOT, PIC_PM64, PIC_NO_TABLE, PIC_NO_MODEL, PIC_LOADING, PIC_NO_POSE, PIC_NO_BOUNDS, PIC_SMALL };
static const char* const kPicSaid[] = {"drawn", "no slot free", "a Paper Mario 64 enemy (its card has no model)",
                                       "no model table in its work", "no model named", "its files still loading",
                                       "no pose free", "its model has no bounds", "no room on the card"};

static s32 enemyPose(const Enemy* e, int* why) {
    const int kind = e->unit->currentKind;
    const char* model = e->tattle->modelName;
    const char* anim = e->tattle->poseName;
    int i, at = -1;
    if (!sPicSet) {
        picsRelease();
    }
    for (i = 0; i < ENEMIES; i++) {
        if (sPic[i].kind == kind) {
            at = i;
            break;
        }
    }
    if (at < 0) {
        /* a free one, else one no card drew this frame */
        for (i = 0; i < ENEMIES && at < 0; i++) {
            if (sPic[i].kind < 0) {
                at = i;
            }
        }
        for (i = 0; i < ENEMIES && at < 0; i++) {
            if (!sPic[i].used) {
                at = i;
            }
        }
        if (at < 0) {
            *why = PIC_NO_SLOT;
            return -1;
        }
        if (sPic[at].pose >= 0) {
            animPoseRelease(sPic[at].pose);
        }
        sPic[at].kind = kind;
        sPic[at].pose = -1;
    }
    sPic[at].used = 1;
    if (sPic[at].pose < 0) {
        if (portPm64TattleCardIs(kind)) {
            *why = PIC_PM64;
            return -1;
        }
        {
            const char* spmModel;
            const char* spmAnim;
            if (portSpmFoesTattleModel(kind, &spmModel, &spmAnim)) {
                model = spmModel;
                anim = spmAnim;
            }
        }
        if (animGetPtr() == NULL || animGetPtr()->mp_ag2tg == NULL || animGetPtr()->mp_ag2tg->data == NULL) {
            *why = PIC_NO_TABLE; /* (no model-to-texture table in this work: animGroupBaseAsync would read through it) */
            return -1;
        }
        if (model == NULL || model[0] == '\0') {
            *why = PIC_NO_MODEL;
            return -1;
        }
        if (!animGroupBaseAsync(model, 1, NULL)) {
            *why = PIC_LOADING; /* (next frame) */
            return -1;
        }
        sPic[at].pose = animPoseEntry(model, 1);
        if (sPic[at].pose < 0) {
            *why = PIC_NO_POSE;
            return -1;
        }
        if (anim != NULL) {
            animPoseSetAnim(sPic[at].pose, anim, 1);
        }
    }
    return sPic[at].pose;
}

/* the enemy's picture standing in the box (x, top, w, h): its model's bounds fitted to it, its feet on the bottom */
/* (The poses are battle ones, type 1, as the Tattle Log's in a battle: the driver steps and draws a battle pose only
 * while its work is in a battle (_animPoseDrawMtx returns at once for a type 1 pose otherwise), and the frame's own
 * work never is: so it is, for these poses' step and draw alone. It drew nothing before.) */
static int enemyPicture(const Enemy* e, float x, float top, float w, float h) {
    int why = PIC_DRAWN;
    const s32 pose = enemyPose(e, &why);
    AnimationWork* aw = animGetPtr();
    AnimData* data;
    float bw, bh, s;
    BOOL was;
    Mtx m;
    if (pose < 0) {
        return why;
    }
    was = aw->inBattle;
    aw->inBattle = TRUE;
    animPoseMain(pose);
    data = animPoseGetAnimDataPtr(pose);
    if (data == NULL || data->bboxMax.x - data->bboxMin.x < 1.0f || data->bboxMax.y - data->bboxMin.y < 1.0f) {
        aw->inBattle = was;
        return PIC_NO_BOUNDS;
    }
    bw = data->bboxMax.x - data->bboxMin.x;
    bh = data->bboxMax.y - data->bboxMin.y;
    s = w / bw < h / bh ? w / bw : h / bh;
    drew(x + w / 2.0f, top - h / 2.0f);
    PSMTXTrans(m, x + w / 2.0f - s * (data->bboxMax.x + data->bboxMin.x) / 2.0f, top - h - s * data->bboxMin.y, 0.0f);
    animPoseDrawMtx(pose, m, 1, 0.0f, s);
    animPoseDrawMtx(pose, m, 2, 0.0f, s);
    animPoseDrawMtx(pose, m, 3, 0.0f, s);
    aw->inBattle = was;
    return PIC_DRAWN;
}

/* The enemies' cards down the left column, as big as their count lets them be: one across for up to three (the
 * picture at the left, the name and HP bar beside it), two across for more (the picture over them). */
#define BATTLE_H 494.0f
static int sEnemyCols = 2;
static int sPicSaid[ENEMIES] = {-1, -1, -1, -1, -1, -1, -1, -1}, sPicSaidKind[ENEMIES];

static void enemyCard(const Enemy* e, int i, float x, float top, float w, float h) {
    BattleUnit* u = e->unit;
    const int wide = w > 200.0f;
    const float pic = wide ? (h - 20.0f < 110.0f ? h - 20.0f : 110.0f) : (h - 70.0f < 96.0f ? h - 70.0f : 96.0f);
    const float tx = wide ? x + pic + 24.0f : x + 12.0f;
    const float tw = x + w - 12.0f - tx;
    const float nameY = wide ? top - h / 2.0f + 34.0f : top - h + 62.0f;
    char buf[32];
    int why = PIC_SMALL;
    box(x, top, w, h);
    if (pic >= 24.0f) {
        if (wide) {
            why = enemyPicture(e, x + 12.0f, top - (h - pic) / 2.0f, pic, pic);
        } else {
            why = enemyPicture(e, x + (w - pic) / 2.0f, top - 8.0f, pic, pic);
        }
    }
    if (dump() && i < ENEMIES && (sPicSaidKind[i] != u->currentKind || sPicSaid[i] != why)) {
        sPicSaidKind[i] = u->currentKind;
        sPicSaid[i] = why;
        printf("[companion] dash picture: card %d (unit kind %d, %s): %s\n", i, u->currentKind,
               e->tattle->modelName != NULL ? e->tattle->modelName : "-", kPicSaid[why]);
        fflush(stdout);
    }
    textAt(tx, nameY, wide ? 0.95f : 0.8f, e->acting ? kRed : kBlack, tw, 0, msgSearch(e->tattle->enemyTag));
    if (e->hpShown) {
        const float bs = wide ? 2.6f : 1.8f;
        hpBar(tx, nameY - 38.0f, bs, u->currentHp, u->maxHp);
        snprintf(buf, sizeof(buf), "%d/%d", u->currentHp, u->maxHp);
        textAt(tx + 40.0f * bs + 8.0f, nameY - 28.0f, 0.8f, kBlack, tw - 40.0f * bs - 8.0f, 0, buf);
    } else {
        textAt(tx, nameY - 28.0f, 0.8f, kBlack, tw, 0, "HP ?");
    }
    if (e->acting && wide) {
        textAt(tx, nameY - 60.0f, 0.72f, kRed, tw, 0, portTrGame("Acting now"));
    }
    hit(x, top, w, h, HIT_ENEMY, i);
    if (i == sEnemy) {
        hand(x + 36.0f, top - h / 2.0f); /* (the hand inside the card, over its left edge) */
    }
}

static void battleDisp(void) {
    Values v;
    Enemy e[ENEMIES];
    const int n = enemies(e);
    BattleWork* wp = _battleWorkPointer;
    char buf[256];
    int i;
    values(&v, 1);
    /* top: the turn, and who acts in it, in order */
    {
        int k = 0;
        buf[0] = '\0';
        /* (nothing until the order is real: turn 1 on; only Mario's side and the enemies, not the battle's System
           unit or stage objects; the names comma-separated: the game's font has no '>') */
        if (seqGetSeq() == SEQ_BATTLE && wp != NULL && wp->turnCount >= 1) {
            const int head = snprintf(buf, sizeof(buf), "%s %d:", portTrGame("Turn"), wp->turnCount);
            int listed = 0;
            k = head;
            for (i = 0; i < BATTLE_UNIT_MAX && k < (int)sizeof(buf) - 40; i++) {
                const int id = wp->movePriorityQueue[i];
                BattleUnit* unit = id != -1 ? BattleGetUnitPtr(wp, id) : NULL;
                if (unit == NULL || unit->kindParams == NULL || unit->kindParams->name == NULL ||
                    unit->currentKind == UNIT_SYSTEM || (unit->alliance != 0 && unit->alliance != 1) ||
                    (unit->attributeFlags & UNIT_ATTR_HIDDEN)) {
                    continue;
                }
                k += snprintf(buf + k, sizeof(buf) - k, "%s%s", listed > 0 ? ", " : " ", msgSearch(unit->kindParams->name));
                listed++;
            }
            if (listed == 0) {
                buf[0] = '\0';
            }
        }
        plate(LEFT, TOP, FULLW, 1);
        textAt(LEFT + 14.0f, TOP - 5.0f, 0.75f, kWhite, FULLW - 36.0f, 1, buf);
    }
    /* left: the enemies' cards, filling the column */
    sEnemy = n == 0 ? 0 : sEnemy >= n ? n - 1 : sEnemy;
    for (i = 0; i < ENEMIES; i++) {
        sPic[i].used = 0;
    }
    if (n > 0) {
        const int cols = n <= 3 ? 1 : 2;
        const int rows = (n + cols - 1) / cols;
        const float cw = cols == 1 ? COLW : (COLW - 8.0f) / 2.0f;
        float ch = (BATTLE_H - 8.0f * (float)(rows - 1)) / (float)rows;
        ch = ch > 180.0f ? 180.0f : ch;
        sEnemyCols = cols;
        for (i = 0; i < n; i++) {
            enemyCard(&e[i], i, LEFT + (float)(i % cols) * (cw + 8.0f), MAIN_TOP - (float)(i / cols) * (ch + 8.0f), cw,
                      ch);
        }
    }
    /* right: the values; under them the chosen enemy's Tattle Log text (once tattled), down to the page's foot */
    statsPanel(RIGHT, MAIN_TOP, COLW, &v);
    box(RIGHT, TAB_TOP, COLW, TAB_TOP + 266.0f);
    if (n > 0) {
        static char sText[1024], sLines[16][DASH_LINE_MAX];
        static const char* sSrc;
        static int sCount;
        const char* src = NULL;
        int k;
        textAt(RIGHT + 14.0f, TAB_TOP - 10.0f, 0.95f, kBlack, COLW - 28.0f, 0, msgSearch(e[sEnemy].tattle->enemyTag));
        if (e[sEnemy].known) {
            src = msgSearch(e[sEnemy].tattle->tattleLogTag != NULL ? e[sEnemy].tattle->tattleLogTag
                                                                  : e[sEnemy].tattle->tattleBtlTag);
        }
        if (src != sSrc) { /* (broken into lines once per card chosen, not each frame) */
            sSrc = src;
            plainText(src, sText, sizeof(sText));
            sCount = wrapText(sText, 0.76f, COLW - 28.0f, sLines, 11);
        }
        if (sCount == 0) {
            textAt(RIGHT + 14.0f, TAB_TOP - 48.0f, 0.8f, kBlack, COLW - 28.0f, 0, portTrGame("Not tattled yet."));
        }
        for (k = 0; k < sCount; k++) {
            textAt(RIGHT + 14.0f, TAB_TOP - 46.0f - (float)k * 23.0f, 0.76f, kBlack, COLW - 28.0f, 0, sLines[k]);
        }
    }
}

/* Its canvas on its part of the frame buffer (port/companion_dash.h): the frame buffer's top left
 * PORT_COMPANION_DASH_PX x _PY, the 2D camera's projection made PORT_COMPANION_DASH_UNITS_W x _H across it (its view,
 * which the game's draws all take, as it is). draw() sets the camera's own again after.
 * The 2D camera is a perspective one (camdrv.c's "2d": 25 degrees, 240 / tan 12.5 from the page), not an
 * orthographic box: its page (z 0) is d / p[1][1] units from the middle to the top (240), d its distance. So the
 * canvas's half-width and half-height come from d (an orthographic camera's from 2 / size). (The first version wrote
 * an orthographic box's 2 / 620 into the perspective terms: every draw shrank to a point at the middle, the picture
 * the background alone.) */
static void canvas(void) {
    CameraEntry* cam = camGetPtr(CAMERA_2D);
    Mtx44 p;
    memcpy(p, cam->projection, sizeof(p));
    if (cam->projType == GX_PERSPECTIVE) {
        float d = cam->cameraPos.z - cam->cameraAt.z;
        if (d <= 0.0f) {
            d = 240.0f * p[1][1]; /* (its page 240 units up: camInit's) */
        }
        p[0][0] = d / (PORT_COMPANION_DASH_UNITS_W / 2.0f);
        p[1][1] = d / (PORT_COMPANION_DASH_UNITS_H / 2.0f);
    } else {
        p[0][0] = 2.0f / PORT_COMPANION_DASH_UNITS_W;
        p[1][1] = 2.0f / PORT_COMPANION_DASH_UNITS_H;
    }
    GXSetViewport(0.0f, 0.0f, (f32)PORT_COMPANION_DASH_PX, (f32)PORT_COMPANION_DASH_PY, cam->viewport[4],
                  cam->viewport[5]);
    GXSetScissor(0, 0, PORT_COMPANION_DASH_PX, PORT_COMPANION_DASH_PY);
    GXSetProjection(p, cam->projType);
}

/* What it drew this frame (tests: a page drawn to nowhere showed the background alone and passed on its taps): its
 * boxes, plates, text, icons and faces, and how many of those were on the canvas */
static int sDrawn, sDrawnOn;

static void drew(float x, float y) {
    sDrawn++;
    if (x >= -PORT_COMPANION_DASH_UNITS_W / 2.0f && x <= PORT_COMPANION_DASH_UNITS_W / 2.0f &&
        y >= -PORT_COMPANION_DASH_UNITS_H / 2.0f && y <= PORT_COMPANION_DASH_UNITS_H / 2.0f) {
        sDrawnOn++;
    }
}

static void drawnSay(int battle) {
    static int sLast = -1, sEmpty = -1, sFrames;
    const int empty = sDrawnOn == 0;
    if (!dump()) {
        return;
    }
    /* (said as a page starts, when it turns empty or back, and every 600 frames) */
    if (battle == sLast && empty == sEmpty && ++sFrames < 600) {
        return;
    }
    sLast = battle;
    sEmpty = empty;
    sFrames = 0;
    printf("[companion] dash drew %d (%d on the canvas): the %s page\n", sDrawn, sDrawnOn, battle ? "battle" : "field");
    fflush(stdout);
}

void portCompanionDashDisp(int battle) {
    sHitCount = 0;
    if (gp == NULL || pouchGetPtr() == NULL || !resReady()) {
        return;
    }
    canvas();
    envOnce();
    sDrawn = sDrawnOn = 0;
    if (scene(battle)) {
        battleDisp();
    } else {
        portCompanionDashPicturesFree(); /* (the battle's over) */
        fieldDisp();
    }
    drawnSay(scene(battle));
}

/* --- input --- */

static void act(const Hit* h, int battle) {
    int ids[21], counts[21], n, idx;
    switch (h->what) {
    case HIT_TAB:
        sTab = h->arg;
        sFocusRow = 0;
        sCursor = 0;
        sItemPick = -1;
        break;
    case HIT_MAP:
        sMapWorld = h->arg;
        break;
    case HIT_PARTNER: {
        Member list[MEMBERS];
        n = members(list);
        if (h->arg >= n) {
            break;
        }
        sCursor = h->arg;
        if (list[h->arg].m != memberOut() && list[h->arg].wheel > 0) {
            portCompanionTap(PORT_COMPANION_TAP_PARTNER, list[h->arg].wheel, 0);
            if (dump()) {
                printf("[companion] dash: partner %d (member %d) asked for\n", list[h->arg].wheel, list[h->arg].m);
                fflush(stdout);
            }
        }
        break;
    }
    case HIT_ITEM:
        sCursor = h->arg;
        n = items(ids);
        sItemPick = h->arg < n && usable(ids[h->arg]) ? h->arg : -1;
        sTargetCursor = 0;
        break;
    case HIT_TARGET:
        if (sItemPick >= 0) {
            portCompanionTap(PORT_COMPANION_TAP_ITEM_ON, sItemPick, h->arg);
            if (dump()) {
                printf("[companion] dash: item %d used on member %d\n", sItemPick, h->arg);
                fflush(stdout);
            }
        }
        sItemPick = -1;
        break;
    case HIT_BADGE:
        if (sCursor != h->arg) {
            sCursor = h->arg; /* (the first tap chooses it, the next takes it off) */
            break;
        }
        n = worn(ids, counts);
        if (h->arg >= n) {
            break;
        }
        /* its place in the badge list (the one worn): what the badge list's A would take off */
        for (idx = 0; idx < pouchGetHaveBadgeCnt(); idx++) {
            if (pouchHaveBadge(idx) == ids[h->arg] && pouchEquipCheckBadgeIndex(idx)) {
                portCompanionTap(PORT_COMPANION_TAP_BADGE, idx, 0);
                if (dump()) {
                    printf("[companion] dash: badge %d (slot %d) taken off\n", ids[h->arg], idx);
                    fflush(stdout);
                }
                break;
            }
        }
        break;
    case HIT_JOURNAL:
        portCompanionDashSetView(0, 4);
        break;
    case HIT_TATTLE:
        portCompanionDashSetView(0, PORT_COMPANION_DASH_PAGE_TATTLE);
        break;
    case HIT_SETTINGS:
        portCompanionDashSetView(0, PORT_PAUSE_SETTINGS_TAB);
        break;
    case HIT_MENU:
        portCompanionDashSetView(0, -1);
        break;
    case HIT_ENEMY:
        sEnemy = h->arg;
        break;
    case HIT_LOADOUT: {
        const int f = loadoutForm();
        if (sCursor != h->arg && !sFocusRow) {
            sCursor = h->arg; /* (the first tap chooses it, the next wears it) */
            break;
        }
        sCursor = h->arg;
        if (f < 0 || portLoadoutGet(h->arg, NULL, 0) <= 0) {
            break;
        }
        /* the form's Wear row (gameplus2.cpp's loadoutAct: loadout i's rows are i * 3 + 0 Wear, 1 Store, 2 Rename),
           A, as the Start menu's copy sends it (pause_settings_aurora.c's portPauseSecondScreenAct) */
        portCompanionTapValue(PORT_COMPANION_TAP_FORM, ((unsigned)f << 18) | (1u << 16) | (unsigned)(h->arg * 3));
        if (dump()) {
            printf("[companion] dash: loadout %d worn (form %d)\n", h->arg, f);
            fflush(stdout);
        }
        break;
    }
    default:
        break;
    }
    (void)battle;
}

/* the hand's grid in the tab: how many */
static int tabCount(void) {
    int ids[21], counts[21];
    switch (sTab) {
    case 0: {
        Member list[MEMBERS];
        (void)ids;
        return members(list);
    }
    case 1: return items(ids);
    default: return loadoutsOn() ? PORT_LOADOUT_COUNT : worn(ids, counts);
    }
}

/* the presenter's buttons (and keys): the same as touch */
static void press(int button, int battle) {
    Hit h;
    memset(&h, 0, sizeof(h));
    if (battle) {
        Enemy e[ENEMIES];
        const int n = enemies(e);
        switch (button) {
        case PORT_COMPANION_BUTTON_LEFT: sEnemy -= sEnemy > 0; break;
        case PORT_COMPANION_BUTTON_RIGHT: sEnemy += sEnemy + 1 < n; break;
        case PORT_COMPANION_BUTTON_UP: sEnemy -= sEnemy >= sEnemyCols ? sEnemyCols : 0; break; /* (as drawn) */
        case PORT_COMPANION_BUTTON_DOWN: sEnemy += sEnemy + sEnemyCols < n ? sEnemyCols : 0; break;
        default: break;
        }
        return;
    }
    switch (button) {
    case PORT_COMPANION_BUTTON_L:
    case PORT_COMPANION_BUTTON_R:
        h.what = HIT_TAB;
        h.arg = (sTab + (button == PORT_COMPANION_BUTTON_R ? 1 : 2)) % 3;
        act(&h, battle);
        return;
    case PORT_COMPANION_BUTTON_Z:
        sMapWorld = !sMapWorld;
        return;
    case PORT_COMPANION_BUTTON_X:
        h.what = HIT_MENU;
        act(&h, battle);
        return;
    case PORT_COMPANION_BUTTON_Y:
        h.what = HIT_JOURNAL;
        act(&h, battle);
        return;
    case PORT_COMPANION_BUTTON_B:
        sItemPick = -1;
        return;
    default:
        break;
    }
    if (sItemPick >= 0) { /* whom the item is for: left and right, A */
        const int out = partnerOut();
        if (button == PORT_COMPANION_BUTTON_LEFT || button == PORT_COMPANION_BUTTON_RIGHT) {
            sTargetCursor = out > 0 && out < 8 ? !sTargetCursor : 0;
        } else if (button == PORT_COMPANION_BUTTON_A) {
            h.what = HIT_TARGET;
            h.arg = sTargetCursor == 0 ? 0 : portMemberWorn(out);
            act(&h, battle);
        }
        return;
    }
    if (sFocusRow == 1) { /* the bottom row: left and right along it, up back to the tab, A */
        switch (button) {
        case PORT_COMPANION_BUTTON_LEFT: sBottom -= sBottom > 0; break;
        case PORT_COMPANION_BUTTON_RIGHT: sBottom += sBottom + 1 < BOTTOMS; break;
        case PORT_COMPANION_BUTTON_UP: sFocusRow = 0; break;
        case PORT_COMPANION_BUTTON_A:
            h.what = kBottomHit[sBottom];
            act(&h, battle);
            break;
        default: break;
        }
        return;
    }
    {
        const int n = tabCount();
        const int cols = sTab == 2 && loadoutsOn() ? 1 : sCols; /* (the loadouts: a row each; the grid: as drawn) */
        switch (button) {
        case PORT_COMPANION_BUTTON_LEFT: sCursor -= sCursor > 0; break;
        case PORT_COMPANION_BUTTON_RIGHT: sCursor += sCursor + 1 < n; break;
        case PORT_COMPANION_BUTTON_UP: sCursor -= sCursor >= cols ? cols : 0; break;
        case PORT_COMPANION_BUTTON_DOWN:
            if (sCursor + cols < n) {
                sCursor += cols;
            } else {
                sFocusRow = 1; /* (past the last row: the bottom row) */
            }
            break;
        case PORT_COMPANION_BUTTON_A:
            if (n > 0) {
                int ids[21];
                h.what = sTab == 0 ? HIT_PARTNER : sTab == 1 ? HIT_ITEM : loadoutsOn() ? HIT_LOADOUT : HIT_BADGE;
                h.arg = sCursor;
                (void)ids;
                act(&h, battle);
            }
            break;
        default:
            break;
        }
    }
}

void portCompanionDashMain(int battle, int tap, float gx, float gy, int button) {
    static int sWas = -1;
    int i;
    envOnce();
    battle = scene(battle);
    if (battle != sWas) {
        sWas = battle;
        sItemPick = -1;
        if (dump()) {
            printf("[companion] dash: the %s page\n", battle ? "battle" : "field");
            fflush(stdout);
        }
    }
    if (tap) {
        for (i = sHitCount - 1; i >= 0; i--) {
            const Hit* h = &sHits[i];
            if (gx >= h->x0 && gx < h->x1 && gy <= h->y0 && gy > h->y1) {
                if (dump()) {
                    printf("[companion] dash tap at %.0f, %.0f: %d (%d)\n", gx, gy, h->what, h->arg);
                    fflush(stdout);
                }
                sFocusRow = 0; /* (a tap: the hand goes where it was, the bottom row's own act at once) */
                act(h, battle);
                break;
            }
        }
    }
    if (button > 0) {
        press(button, battle);
    }
}

/* --- the Start menu's way back --- */

#define BACK_X (-300.0f)
#define BACK_Y 238.0f
#define BACK_W 150.0f

void portCompanionDashBackDisp(void) {
    if (!resReady()) {
        return;
    }
    plate(BACK_X, BACK_Y, BACK_W, 0);
    textAt(BACK_X + 12.0f, BACK_Y - 6.0f, 0.7f, kWhite, BACK_W - 28.0f, 1, portTrGame("{B} Dashboard"));
}

int portCompanionDashBackAt(float gx, float gy) {
    return gx >= BACK_X && gx < BACK_X + BACK_W && gy <= BACK_Y + 2.0f && gy > BACK_Y - 36.0f;
}
