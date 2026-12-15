/* Super Blocks and the Ultra Stone in the world (Aurora).
 *
 * A Super Block is the game's own block: a map object (mobjdrv) made from the disc's power-up block
 * (MOBJ_PowerUpBlock, the Shine Sprite block's model, PM64's Super Block's TTYD kin), its colours running through
 * the rainbow as PM64's Super Block's do, floating where the game floats its Shine Sprite blocks (60 over the
 * floor). It has the game's collision and is hit as the game's blocks are: the hammer, Mario's head from below, a
 * partner's action (MOBJ_HIT_*), with the block's own bump (A_1) and sound.
 *
 * The upgrade goes as PM64's Super Block's does, in the game's own windows (the way Merlon's goes):
 *   1. Mario lands; PM64's line in the game's system window ("This is a Super Block..." the first time on a
 *      file, "With this, you can upgrade..." after; "You have no member you can upgrade now." when nobody can);
 *   2. the game's partner list, Merlon's (winmgr.c's select type 6), with the PM64 partners in it
 *      (rank_blocks_pc.c's pick): their faces, rank stars, PM64's own prompt ("Select a member to upgrade!") and
 *      PM64's line for each under it ("He'll master Charge..."; "That one's already Super-ranked." greyed); B: no;
 *   3. the one picked comes out (as Merlon calls a partner out) and PM64's "Do you want to upgrade this member?",
 *      Yes or No (No: the list again);
 *   4. the upgrade: the field's music held, PM64's Item Upgrade jingle (its song from the linked ROM, on the
 *      game's fanfare track); the partner steps beside Mario under the block, the block glows, the partner rises
 *      and spins in its light (eased, slower than the N64's) with sparkles and the charge glow; the block shrinks
 *      away in a flash (used: gone for good, as PM64's); the partner settles back down, glad;
 *   5. PM64's "<name> is upgraded to Super-rank!" (Ultra-rank), and the field's music back.
 * The texts are PM64's own from the linked ROM where it has the game's language, else ours in the same words.
 *
 * The Ultra Stone is the game's own Ultra Stone item, floating at its spot in muj_01 until Mario walks to it: the
 * game's item-get ("You got the Ultra Stone!", into the key items), then a line saying what it opens. A Super
 * partner greyed in the list for want of it says so ("Needs an Ultra Stone..."), and so does the PM64 Party page.
 *
 * Tests: "[member] Super Block ..." lines (tests/port/testpass/rankup_block_*.json). */
#include "port/rank_blocks.h"
#include "port/hook_list.h"
#include "port/members.h"
#include "port/mod_host.h"
#include "port/pm64.h"
#include "port/hud.h"
#include "port/pm64_music.h"
#include "port/postgame_extra.h"
#include "port/tr.h"

#include <dolphin/gx.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "driver/animdrv.h"
#include "driver/effdrv.h"
#include "driver/hitdrv.h"
#include "driver/itemdrv.h"
#include "driver/mobjdrv.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "eff/n64/eff_lensflare_n64.h"
#include "eff/n64/eff_pokopi_pcharge_n64.h"
#include "eff/n64/eff_release_n64.h"
#include "eff/n64/eff_stardust_n64.h"
#include "evt/evt_cmd.h"
#include "evt/evt_item.h"
#include "evt/evt_mario.h"
#include "evt/evt_msg.h"
#include "evt/evt_party.h"
#include "evt/evt_snd.h"
#include "evt/evt_window.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mario_sbr.h"
#include "mario/mariost.h"
#include "party.h"
#include "pmario_sound.h"

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

#define BLOCK_NAME "pc_superblk"
#define BLOCK_ANIM "MOBJ_PowerUpBlock"
#define BLOCK_HEIGHT 60.0f /* over the floor: the game's Shine Sprite blocks' (tik_02, gor_02: y 60 on a floor at 0) */
#define STONE_NAME "pc_ultrastone"
/* the stone's spot in muj_01: the camp's open sand, west of its Super Block (140 0 100). (Was 160 120: under the
   block, so jumping into it picked the stone up first, and its item-get now stops Mario.) */
#define STONE_X 30.0f
#define STONE_Z 170.0f
#define SONG_ITEM_UPGRADE 0x42 /* PM64's Item Upgrade jingle (the decomp's SONG_ITEM_UPGRADE) */

/* PM64's own texts (the decomp's message ids, section 0x1D: its menus) */
#define MSG_SB_FIRST PM64_MSG(0x1D, 0xDA)
#define MSG_SB_AGAIN PM64_MSG(0x1D, 0xDB)
#define MSG_SB_NONE PM64_MSG(0x1D, 0xDC)
#define MSG_SB_CONFIRM PM64_MSG(0x1D, 0xDF)
#define MSG_SB_PROMPT PM64_MSG(0x1D, 0x6A)
#define MSG_SB_MASTER PM64_MSG(0x1D, 0xE0) /* + order * 2 + rank: "He'll master Charge..." */
#define MSG_SB_ALREADY PM64_MSG(0x1D, 0xF0) /* + 0 Super, 1 Ultra: "That one's already Super-ranked." */

/* the block's states (mobj->state) */
enum { BLOCK_IDLE, BLOCK_ASKING, BLOCK_SPENT };

static int sAskOpen; /* the upgrade's event running */
static s32 sAskEvt;  /* its id */
static int sSelectBlockIdx;

static float floorY(float x, float y, float z) {
    f32 hx, hy, hz, nx, ny, nz, dist = 120.0f;
    if (hitCheckFilter(NULL, &hx, &hy, &hz, &dist, &nx, &ny, &nz, x, y + 60.0f, z, 0.0f, -1.0f, 0.0f) != NULL) {
        return hy;
    }
    return y;
}

/* --- texts: UTF-8 for portModsSetMessage, the JP release's own as it is (as pm64_board_aurora.c) --- */

static int jp(void) {
    return PORT_GAME_ID[3] == 'J';
}

static const char* tx(const char* english) {
    return jp() ? portTrGameNoPlayAs(english) : portTrNoPlayAs(english);
}

/* PM64's message id in the game's language from the linked ROM, as one text (its own line breaks made spaces: the
 * game's window lays it out again; a Japanese ROM's Shift-JIS keeps its lines); 0 if it has none in it */
static int romText(uint32_t id, char* out, size_t size) {
    char raw[768];
    const int lang = portPm64TextLanguage();
    const int sjis = portPm64TextSjis();
    int n, i;
    size_t o = 0;
    if (lang < 0 || (n = portPm64MessageText(id, lang, raw, sizeof(raw))) <= 0) {
        return 0;
    }
    for (i = 0; i < n && o + 2 < size; i++) {
        if (raw[i] == '\n' && !sjis) {
            if (o > 0 && out[o - 1] != ' ' && out[o - 1] != '-') {
                out[o++] = ' ';
            }
        } else if (o > 0 || raw[i] != ' ') {
            out[o++] = raw[i];
        }
    }
    while (o > 0 && (out[o - 1] == ' ' || out[o - 1] == '\n')) {
        o--;
    }
    out[o] = '\0';
    return o > 0;
}

/* PM64's text where the ROM has the game's language, else ours (the same words) */
static const char* pm64Text(uint32_t id, const char* english, char* buf, size_t size) {
    return romText(id, buf, size) ? buf : tx(english);
}

/* A partner's pronouns in PM64's own text. Its US text calls Watt "He'll" in both her lines (Turbo Charge, Mega Shock;
 * Bombette, Bow and Sushie it gets right); the partner's gender (portPm64PartnerFemale) is what the line says, so a
 * she's line that reads as a he's is turned: word by word, in the text's language (portPm64TextLanguage: 0 English,
 * 1 German, 2 French, 3 Spanish; the Japanese text has no pronoun). The other way (a he's line that reads as a she's)
 * does not happen in the game's text and is left alone. */
typedef struct {
    const char* he;
    const char* she;
} PronounPair;

static const PronounPair kPronounsEn[] = {{"He'll", "She'll"}, {"He's", "She's"}, {"He", "She"}, {"he", "she"},
                                          {"His", "Her"},       {"his", "her"},     {"him", "her"}, {NULL, NULL}};
static const PronounPair kPronounsDe[] = {{"Er", "Sie"},       {"er", "sie"},       {"Seine", "Ihre"}, {"seine", "ihre"},
                                          {"Seinen", "Ihren"}, {"seinen", "ihren"}, {"Seiner", "Ihrer"}, {"seiner", "ihrer"},
                                          {"Seinem", "Ihrem"}, {"seinem", "ihrem"}, {"ihn", "sie"},    {NULL, NULL}};
static const PronounPair kPronounsFr[] = {{"Il", "Elle"}, {"il", "elle"}, {NULL, NULL}};
static const PronounPair kPronounsEs[] = {{"\xC3\x89l", "Ella"}, {"\xC3\xA9l", "ella"}, {NULL, NULL}};

static int isLetterByte(unsigned char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c >= 0x80;
}

/* text (UTF-8, size bytes of room) with each he-word of the language's table made its she-word, whole words only */
static void sheText(char* text, size_t size) {
    const PronounPair* pairs;
    char out[1024];
    size_t o = 0, i = 0;
    switch (portPm64TextLanguage()) {
    case 0: pairs = kPronounsEn; break;
    case 1: pairs = kPronounsDe; break;
    case 2: pairs = kPronounsFr; break;
    case 3: pairs = kPronounsEs; break;
    default: return;
    }
    while (text[i] != '\0' && o + 16 < sizeof(out)) {
        const PronounPair* q;
        int done = 0;
        if (i == 0 || !isLetterByte((unsigned char)text[i - 1])) {
            for (q = pairs; q->he != NULL && !done; q++) {
                const size_t n = strlen(q->he);
                if (strncmp(text + i, q->he, n) == 0 && !isLetterByte((unsigned char)text[i + n])) {
                    const size_t k = strlen(q->she);
                    memcpy(out + o, q->she, k);
                    o += k;
                    i += n;
                    done = 1;
                }
            }
        }
        if (!done) {
            out[o++] = text[i++];
        }
    }
    out[o] = '\0';
    if (text[i] == '\0' && o < size) {
        memcpy(text, out, o + 1);
    }
}

/* the format's one %s with name (a language pack's text is no format: put in by hand) */
static void putName(char* out, size_t size, const char* format, const char* name) {
    const char* at = strstr(format, "%s");
    if (at == NULL) {
        snprintf(out, size, "%s", format);
    } else {
        snprintf(out, size, "%.*s%s%s", (int)(at - format), format, name, at + 2);
    }
}

static const char* memberName(int m) {
    const int p = portMemberPm64(m);
    if (p > 0 && p < PM64_PARTNER_COUNT) {
        return jp() ? portPm64PartnerGameName(p) : portPm64PartnerName(p);
    }
    return portMemberName(m);
}

/* a message of the game's system window (as its "It's locked!"): 30 columns, three lines a page (the JP text is
 * written broken); wait: the A press that closes it, else left open for a choice */
static void setLine(const char* tag, const char* text, int wait) {
    char out[1024];
    snprintf(out, sizeof(out), "<system>\n%s\n%s", jp() ? text : portGameLayout(text, 30, 3), wait ? "<k>" : "<o>");
    portModsSetMessage(tag, out);
}

/* PM64's partner order (its menus' and messages'): Goombario, Kooper, Bombette, Parakarry, Bow, Watt, Sushie,
 * Lakilester, by our PM64 partner id */
static int pm64Order(int p) {
    static const signed char kOrder[PM64_PARTNER_COUNT] = {-1, 0, 1, 2, 3, 5, 6, 7, 4};
    return p > 0 && p < PM64_PARTNER_COUNT ? kOrder[p] : -1;
}

/* --- the list (winmgr.c reads these while it is up) --- */

static const char* const kHelpTag[8] = {"pc_sb_help0", "pc_sb_help1", "pc_sb_help2", "pc_sb_help3",
                                        "pc_sb_help4", "pc_sb_help5", "pc_sb_help6", "pc_sb_help7"};

const char* portRankBlockPickText(int what, int row) {
    if (what == 0) {
        return msgSearch("pc_sb_prompt");
    }
    return row >= 0 && row < 8 && row < portRankBlockPickCount() ? msgSearch(kHelpTag[row]) : NULL;
}

/* the list's texts, set as the pick begins: the prompt, and each row's line under the list */
static void pickTexts(void) {
    char buf[512], text[600];
    const char* s;
    int row;
    s = pm64Text(MSG_SB_PROMPT, "Select a member to upgrade!", buf, sizeof(buf));
    portModsSetMessage("pc_sb_prompt", s);
    for (row = 0; row < portRankBlockPickCount() && row < 8; row++) {
        const int m = portRankBlockPickMember(row);
        const int rank = portMemberRank(m);
        const int order = pm64Order(portMemberPm64(m));
        if (!portRankBlockPickCan(row) && rank == 1) {
            /* (Super without an Ultra Stone yet: why he can't grow, not PM64's "already Super-ranked", which read
               as if Super were his last rank; playtest 12-05) */
            s = tx("Needs an Ultra Stone to reach Ultra rank.");
            printf("[member] Super Block %d: %s greyed: needs an Ultra Stone\n", sSelectBlockIdx, portMemberName(m));
            fflush(stdout);
        } else if (!portRankBlockPickCan(row)) {
            /* (Ultra: PM64's "already" line) */
            s = pm64Text(MSG_SB_ALREADY + 1, "That one's already Ultra-ranked.", buf, sizeof(buf));
        } else if (order >= 0 && romText(MSG_SB_MASTER + (uint32_t)(order * 2 + rank), buf, sizeof(buf))) {
            if (portPm64PartnerFemale(portMemberPm64(m))) {
                sheText(buf, sizeof(buf));
            }
            s = buf;
        } else {
            /* (no ROM text in the game's language: the rank and the move it brings, in the game's own words) */
            struct BattleWeapon* moves[4];
            const char* names[4] = {NULL, NULL, NULL, NULL};
            const int n = portMemberMoves(m, rank + 1, moves, names, 4);
            snprintf(text, sizeof(text), "%s: %s", tx(rank == 0 ? "Super Rank" : "Ultra Rank"),
                     n > 0 && names[n - 1] != NULL ? names[n - 1] : "");
            s = text;
        }
        portModsSetMessage(kHelpTag[row], jp() ? s : portGameLayout(s, 30, 0));
    }
}

/* --- the upgrade's event commands --- */

/* out: 1 the pick is set up (its line said first), 2 nobody can rank up (the line alone) */
static USER_FUNC(evt_sb_offer) {
    char buf[1024];
    const char* s;
    int elig[8];
    (void)isFirstCall;
    if (portRankBlockEligible(elig, 8) == 0) {
        setLine("pc_sb_line", pm64Text(MSG_SB_NONE, "You have no member you can upgrade now.", buf, sizeof(buf)), 1);
        evtSetValue(event, event->args[0], 2);
        printf("[member] Super Block %d: nobody can grow\n", sSelectBlockIdx);
        fflush(stdout);
        return EVT_RETURN_DONE;
    }
    {
        /* the first Super Block on this file: PM64's longer telling (its GF_Tutorial_SuperBlock's) */
        int i, first = 1;
        for (i = 0; i < portRankBlockCount(); i++) {
            if (portMemberSuperBlockUsed(i)) {
                first = 0;
                break;
            }
        }
        s = first ? pm64Text(MSG_SB_FIRST,
                             "This is a Super Block. With this, you can upgrade one of your party members. The member "
                             "you upgrade will gain attack power. The party member will also master a new ability. "
                             "Which party member do you want to upgrade?",
                             buf, sizeof(buf))
                  : pm64Text(MSG_SB_AGAIN,
                             "With this, you can upgrade one of your party members. Which party member do you want "
                             "to upgrade?",
                             buf, sizeof(buf));
        setLine("pc_sb_line", s, 1);
    }
    setLine("pc_sb_confirm", pm64Text(MSG_SB_CONFIRM, "Do you want to upgrade this member?", buf, sizeof(buf)), 0);
    snprintf(buf, sizeof(buf), "<select 0 1 0 40>\n%s\n%s", tx("Yes"), tx("No"));
    portModsSetMessage("pc_sb_yesno", buf);
    portRankBlockPickBegin();
    pickTexts();
    evtSetValue(event, event->args[0], 1);
    printf("[member] Super Block %d: %d partner(s) in the list\n", sSelectBlockIdx, portRankBlockPickCount());
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* in: the member picked; out args[1]: the partner to call out (party.h's id; 0: the one out already is his place,
 * now in his looks), args[2]: his place's id for his poses */
static USER_FUNC(evt_sb_wear) {
    const int m = evtGetValue(event, event->args[0]);
    const int p = portMemberPm64(m);
    const int host = portPm64PartnerHost(p);
    const PartyEntry* out = partyGetPtr(marioGetPartyId());
    const int current = out != NULL ? (int)out->currentMemberId : 0;
    int call;
    (void)isFirstCall;
    call = portPm64WheelChoice(PM64_WHEEL_BASE + p, current);
    if (call < 0 && host != current) {
        call = host; /* (no one out: he comes out) */
    }
    evtSetValue(event, event->args[1], call > 0 ? call : 0);
    evtSetValue(event, event->args[2], host);
    printf("[member] Super Block %d: %s picked (in %d's place, %s)\n", sSelectBlockIdx, portMemberName(m), host,
           call > 0 ? "called out" : "out already");
    fflush(stdout);
    return EVT_RETURN_DONE;
}

/* the partner's spot beside Mario under the block, and the block's: args x z (his), bx bz (the block's) */
static USER_FUNC(evt_sb_stage) {
    MapObjectEntry* mobj = mobjNameToPtrNoAssert(BLOCK_NAME);
    const MarioWork* mario = marioGetPtr();
    const PartyEntry* party = partyGetPtr(marioGetPartyId());
    float bx = mario->position.x, bz = mario->position.z, side;
    (void)isFirstCall;
    if (mobj != NULL) {
        bx = mobj->position.x;
        bz = mobj->position.z;
    }
    /* (the side he's on already, so he walks the least; in front of the block, toward the camera) */
    side = party != NULL && party->position.x < mario->position.x ? -1.0f : 1.0f;
    evtSetValue(event, event->args[0], (int)(mario->position.x + side * 38.0f));
    evtSetValue(event, event->args[1], (int)(bz + 12.0f));
    evtSetValue(event, event->args[2], (int)bx);
    evtSetValue(event, event->args[3], (int)bz);
    return EVT_RETURN_DONE;
}

/* the jingle: 1 PM64's Item Upgrade on the fanfare track while it plays, 0 let go */
static USER_FUNC(evt_sb_music) {
    (void)isFirstCall;
    portPm64MusicJingleHold(evtGetValue(event, event->args[0]) ? SONG_ITEM_UPGRADE : -1);
    return EVT_RETURN_DONE;
}

/* the upgrade itself, frame by frame (in: the member): the block's glow, the partner raised and spinning in it,
 * the block gone in a flash (the rank given then), the partner settled; out args[1]: 1 ranked up (the reply set).
 * All eased (smootherstep): slower than the N64's, as the TTYD look moves */
#define CER_LIFT 26.0f
#define CER_SPIN_FROM 50
#define CER_SPIN_TO 190
#define CER_TURNS 5
#define CER_GONE 160
#define CER_DOWN_FROM 190
#define CER_END 245

static struct {
    int f, member, ranked;
    float baseDir, bx, by, bz, px, py, pz;
    EffectEntry* flare;
    EffectEntry* charge;
} sCer;

static float smooth(float t) {
    if (t <= 0.0f) {
        return 0.0f;
    }
    if (t >= 1.0f) {
        return 1.0f;
    }
    return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
}

/* the block's colours (PM64's Super Block runs through the rainbow): a soft hue at time t (frames) */
static GXColor rainbow(int t) {
    const float h = (float)(t % 240) / 40.0f; /* (six hues, 4 s a turn) */
    const int i = (int)h;
    const float f = h - (float)i;
    float r, g, b;
    switch (i) {
        case 0: r = 1, g = f, b = 0; break;
        case 1: r = 1 - f, g = 1, b = 0; break;
        case 2: r = 0, g = 1, b = f; break;
        case 3: r = 0, g = 1 - f, b = 1; break;
        case 4: r = f, g = 0, b = 1; break;
        default: r = 1, g = 0, b = 1 - f; break;
    }
    /* (pastel: the block's own colours show through) */
    return (GXColor){(u8)(150 + 105 * r), (u8)(150 + 105 * g), (u8)(150 + 105 * b), 0xFF};
}

static void blockColor(MapObjectEntry* mobj, GXColor c) {
    animPoseSetMaterialEvtColor(mobj->poseId, c);
    animPoseSetMaterialFlagOn(mobj->poseId, ANIM_MATERIAL_FLAG_EVT_COLOR);
}

static USER_FUNC(evt_sb_ceremony) {
    PartyEntry* party = partyGetPtr(marioGetPartyId());
    MapObjectEntry* mobj = mobjNameToPtrNoAssert(BLOCK_NAME);
    int f;
    if (isFirstCall) {
        memset(&sCer, 0, sizeof(sCer));
        sCer.member = evtGetValue(event, event->args[0]);
        sCer.baseDir = party != NULL ? party->displayDirection : 0.0f;
        if (party != NULL) {
            sCer.px = party->position.x;
            sCer.py = party->position.y;
            sCer.pz = party->position.z;
        }
        if (mobj != NULL) {
            sCer.bx = mobj->position.x;
            sCer.by = mobj->position.y;
            sCer.bz = mobj->position.z;
            sCer.flare = effLensflareN64Entry(0, -1, sCer.bx, sCer.by + 10.0f, sCer.bz + 2.0f, 1.0f);
        }
        portPm64BowVeilSet(0); /* (Bow out of Outta Sight: the upgrade is hers to be seen) */
        evtSetValue(event, event->args[1], 0);
        printf("[member] Super Block %d: the upgrade starts (%s)\n", sSelectBlockIdx, portMemberName(sCer.member));
        fflush(stdout);
    }
    f = sCer.f++;

    /* the partner: raised into the block's light, spinning, then down again */
    if (party != NULL) {
        float lift = 0.0f, turn;
        if (f < 55) {
            lift = CER_LIFT * smooth((float)f / 55.0f);
        } else if (f < CER_DOWN_FROM) {
            lift = CER_LIFT + 3.0f * sinf((float)(f - 55) * 0.1f) * sinf(3.14159f * (float)(f - 55) / (float)(CER_DOWN_FROM - 55));
        } else {
            lift = CER_LIFT * (1.0f - smooth((float)(f - CER_DOWN_FROM) / (float)(CER_END - 20 - CER_DOWN_FROM)));
        }
        turn = 360.0f * CER_TURNS * smooth((float)(f - CER_SPIN_FROM) / (float)(CER_SPIN_TO - CER_SPIN_FROM));
        party->flags2 &= ~PARTY_DISP_FLAG_HIDDEN;
        party->flags2 |= PARTY_DISP_FLAG_DIR_LOCK;
        party->displayDirection = revise360(sCer.baseDir + turn);
        party->displayDirectionTarget = party->displayDirection;
        party->dispOfs.y = lift;
        if (f >= CER_SPIN_FROM && f < CER_SPIN_TO && (f - CER_SPIN_FROM) % 14 == 0) {
            const float a = (float)(f * 47 % 360) * 0.0174533f;
            effStardustN64Entry(2, party->position.x + 14.0f * cosf(a), party->position.y + lift + 22.0f,
                                party->position.z + 14.0f * sinf(a) + 2.0f, 20.0f);
        }
        if (f == CER_SPIN_FROM - 10) {
            sCer.charge = effPokopiPchargeN64Entry(2, -1, party->position.x, party->position.y + CER_LIFT + 18.0f,
                                                   party->position.z, 1.0f);
        }
        if (f == CER_SPIN_TO) {
            if (sCer.charge != NULL) {
                effSoftDelete(sCer.charge);
                sCer.charge = NULL;
            }
            effStardustN64Entry(0, party->position.x, party->position.y + lift + 20.0f, party->position.z + 2.0f, 40.0f);
        }
    }

    /* the block: its rainbow eases to a glow, it swells, then shrinks away in a flash */
    if (mobj != NULL) {
        if (f < 40) {
            const GXColor from = rainbow((int)gp->retraceCount);
            const float k = smooth((float)f / 40.0f);
            blockColor(mobj, (GXColor){(u8)(from.r + (255 - from.r) * k), (u8)(from.g + (255 - from.g) * k),
                                       (u8)(from.b + (255 - from.b) * k), 0xFF});
        }
        if (f < CER_GONE - 40) {
            const float s = 1.0f + 0.12f * smooth((float)f / 60.0f);
            mobj->scale = (Vec){s, s, s};
        } else if (f < CER_GONE) {
            const float k = smooth((float)(f - (CER_GONE - 40)) / 40.0f);
            const float s = 1.12f * (1.0f - k);
            mobj->scale = (Vec){s, s, s};
            mobj->rotation.y += 4.0f + 20.0f * k;
        }
        if (f == CER_GONE) {
            /* the block used: gone for good (the rank given now, so it doesn't come back with the room) */
            if (portRankBlockUse(sSelectBlockIdx, sCer.member)) {
                sCer.ranked = 1;
                /* (the HUD counts his HP up to the new max, steady after: no change blink over the line) */
                portStatusWinPartyQuiet(60 * 8);
            }
            effReleaseN64Entry(0xFF03, 200, sCer.bx, sCer.by, sCer.bz, 1.0f);
            effStardustN64Entry(0, sCer.bx, sCer.by, sCer.bz + 2.0f, 50.0f);
            psndSFXOn((const char*)0x20012);
            if (sCer.flare != NULL) {
                effSoftDelete(sCer.flare);
                sCer.flare = NULL;
            }
            mobjDelete(BLOCK_NAME);
            printf("[member] Super Block %d: the block is gone\n", sSelectBlockIdx);
            fflush(stdout);
        }
    }

    if (f < CER_END) {
        return EVT_RETURN_BLOCK;
    }
    if (party != NULL) {
        party->dispOfs.y = 0.0f;
        party->displayDirection = revise360(sCer.baseDir);
        party->displayDirectionTarget = party->displayDirection;
        party->flags2 &= ~PARTY_DISP_FLAG_DIR_LOCK;
    }
    if (sCer.charge != NULL) {
        effSoftDelete(sCer.charge);
        sCer.charge = NULL;
    }
    if (sCer.flare != NULL) {
        effSoftDelete(sCer.flare);
        sCer.flare = NULL;
    }
    if (sCer.ranked) {
        const int rank = portMemberRank(sCer.member);
        char text[256];
        putName(text, sizeof(text), tx(rank >= 2 ? "%s is upgraded to Ultra-rank!" : "%s is upgraded to Super-rank!"),
                memberName(sCer.member));
        setLine("pc_sb_reply", text, 1);
    }
    evtSetValue(event, event->args[1], sCer.ranked);
    return EVT_RETURN_DONE;
}

static USER_FUNC(evt_sb_done) {
    (void)event;
    (void)isFirstCall;
    portRankBlockPickEnd();
    sAskOpen = 0;
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(superblock_ask)
    CALL(evt_mario_key_onoff, 0)
    CALL(evt_mario_wait_landon)
    CALL(evt_party_stop, 0)
    CALL(evt_sb_offer, LW(0))
    CALL(evt_msg_print, 0, STRING("pc_sb_line"), 0, 0)
    SET_VALUE(LW(9), 0)
    IF_INT_EQUAL(LW(0), 1)
        /* the list; a pick comes out and is asked about; No: the list again */
        LOOP(0)
            CALL(evt_win_other_select, 6)
            IF_INT_EQUAL(LW(0), 0)
                BREAK_LOOP
            END_IF
            CALL(evt_sb_wear, LW(1), LW(2), LW(10))
            IF_INT_NOT_EQUAL(LW(2), 0)
                CALL(evt_mario_get_party, LW(8))
                IF_INT_NOT_EQUAL(LW(8), 0)
                    CALL(evt_mario_goodbye_party, 0)
                END_IF
                CALL(evt_mario_hello_party, 0, LW(2))
                CALL(evt_party_stop, 0)
            END_IF
            CALL(evt_msg_print, 0, STRING("pc_sb_confirm"), 0, 0)
            CALL(evt_msg_select, 0, STRING("pc_sb_yesno"))
            CALL(evt_msg_continue)
            IF_INT_EQUAL(LW(0), 0)
                SET_VALUE(LW(9), 1)
                BREAK_LOOP
            END_IF
        END_LOOP
    END_IF
    IF_INT_EQUAL(LW(9), 1)
        /* the upgrade: beside Mario under the block, facing it; the music held, PM64's jingle */
        CALL(evt_sb_stage, LW(3), LW(4), LW(5), LW(6))
        CALL(evt_party_move_pos2, 0, LW(3), LW(4), FLOAT(90.0f))
        CALL(evt_party_set_dir_pos, 0, LW(5), LW(6))
        CALL(evt_mario_set_dir_pos, LW(3), LW(4))
        CALL(evt_snd_bgmoff_f, PSND_FADE_HOLD, 600)
        WAIT_MS(600)
        CALL(evt_sb_music, 1)
        CALL(evt_snd_bgmon, PSND_CH(1), STRING(PM64_JINGLE_TRACK))
        CALL(evt_sb_ceremony, LW(1), LW(7))
        /* glad (each place's own glad pose, as Merlon's ceremony ends) */
        SWITCH(LW(10))
            CASE_EQUAL(1)
            CALL(evt_party_set_pose, 0, STRING("PKR_Y_1"))
            CASE_EQUAL(2)
            CALL(evt_party_set_pose, 0, STRING("PNK_Y_1"))
            CASE_EQUAL(3)
            CALL(evt_party_set_pose, 0, STRING("Y_1"))
            CASE_EQUAL(4)
            CALL(evt_party_set_pose, 0, STRING("PYS_Y_1"))
            CASE_EQUAL(5)
            CALL(evt_party_set_pose, 0, STRING("PWD_Y_1"))
            CASE_EQUAL(6)
            CALL(evt_party_set_pose, 0, STRING("PTR_Y_1"))
            CASE_EQUAL(7)
            CALL(evt_party_set_pose, 0, STRING("PCH_Y_1"))
        END_SWITCH
        IF_INT_EQUAL(LW(7), 1)
            CALL(evt_msg_print, 0, STRING("pc_sb_reply"), 0, 0)
        END_IF
        CALL(evt_party_set_breed_pose, 0, 1)
        CALL(evt_snd_bgmoff, PSND_FADE_OUT | PSND_CH(1))
        CALL(evt_sb_music, 0)
        CALL(evt_snd_bgmon, PSND_FADE_RESUME | PSND_FADE_IN, 0)
    END_IF
    CALL(evt_sb_done)
    CALL(evt_party_run, 0)
    CALL(evt_mario_key_onoff, 1)
    RETURN
EVT_END()

/* --- the block --- */

/* the block's main function (mobjMain, each frame): its rainbow; a hit bumps it and asks; asked, it waits for the
 * upgrade's event (which takes it away once used) */
static s32 blockMain(MapObjectEntry* mobj) {
    switch (mobj->state) {
        case BLOCK_IDLE:
            blockColor(mobj, rainbow((int)gp->retraceCount));
            if (!(mobj->flags & MOBJ_FLAG_HIT)) {
                break;
            }
            mobj->flags &= ~MOBJ_FLAG_HIT;
            if (sAskOpen || marioKeyOffChk() || marioCtrlOffChk() || seqCheckSeq()) {
                break;
            }
            psndSFXOn_3D((const char*)0x201c0, &mobj->position); /* (the Shine Sprite block's bump) */
            animPoseSetAnim(mobj->poseId, "A_1", 1);
            sSelectBlockIdx = mobj->typeData[0];
            sAskOpen = 1;
            mobj->state = BLOCK_ASKING;
            printf("[member] Super Block %d hit\n", sSelectBlockIdx);
            fflush(stdout);
            {
                EventEntry* e = evtEntry(superblock_ask, 0, 0);
                sAskEvt = e != NULL ? e->eventId : 0;
            }
            break;
        case BLOCK_ASKING:
            mobj->flags &= ~MOBJ_FLAG_HIT;
            if (sAskOpen) {
                break;
            }
            /* (not now: as it was) */
            animPoseSetAnim(mobj->poseId, "S_1", 1);
            mobj->scale = (Vec){1.0f, 1.0f, 1.0f};
            mobj->rotation.y = 0.0f;
            mobj->state = BLOCK_IDLE;
            break;
        case BLOCK_SPENT:
            mobjDelete(mobj->name);
            break;
        default:
            break;
    }
    return 0;
}

static void blockSpawn(int idx) {
    const PortRankBlockSpot* spot = portRankBlockSpot(idx);
    MapObjectEntry* mobj;
    float y;
    if (spot == NULL || !animGroupBaseAsync(BLOCK_ANIM, 0, NULL)) {
        return; /* (the model still loading: next frame) */
    }
    mobjEntry(BLOCK_NAME, BLOCK_ANIM);
    if ((mobj = mobjNameToPtrNoAssert(BLOCK_NAME)) == NULL) {
        return;
    }
    y = floorY((float)spot->x, (float)spot->y, (float)spot->z) + BLOCK_HEIGHT;
    mobjSetPosition(BLOCK_NAME, (float)spot->x, y, (float)spot->z);
    mobj->mainFunc = blockMain;
    mobj->flags |= MOBJ_FLAG_CALC_MTX;
    mobj->flags |= MOBJ_HIT_HAMMER | MOBJ_HIT_FROM_BELOW | MOBJ_HIT_PARTY_ACTION;
    mobj->state = BLOCK_IDLE;
    mobj->typeData[0] = idx;
    mobjCalcMtx(mobj);
    animPoseSetAnim(mobj->poseId, "S_1", 1);
    /* PM64's Super Block's running colours over the block's own (opaque: drawn with the other blocks) */
    blockColor(mobj, rainbow(0));
    printf("[member] Super Block %d placed in %s at %d %.0f %d\n", idx, spot->map, spot->x, y, spot->z);
    fflush(stdout);
}

/* --- the Ultra Stone --- */

static int sStoneOpen; /* the stone's item-get running */
static s32 sStoneEvt;

/* after the game's "You got the Ultra Stone!": what it is for, in the system window */
static USER_FUNC(evt_us_line) {
    (void)isFirstCall;
    setLine("pc_us_line", tx("With it, the Super Blocks can raise your Paper Mario 64 partners to Ultra rank."), 1);
    printf("[member] Ultra Stone: item-get shown, %d in the bag; its line next\n", (int)pouchCheckItem(ITEM_ULTRA_STONE));
    fflush(stdout);
    return EVT_RETURN_DONE;
}

static USER_FUNC(evt_us_done) {
    (void)event;
    (void)isFirstCall;
    sStoneOpen = 0;
    return EVT_RETURN_DONE;
}

/* the stone picked up as the game's items are (gon_13's chest: the item held up, "You got ...!", into the key
 * items), then its use told */
static EVT_BEGIN(ultrastone_get)
    CALL(evt_mario_key_onoff, 0)
    CALL(evt_item_get_item, STRING(STONE_NAME))
    CALL(evt_us_line)
    CALL(evt_msg_print, 0, STRING("pc_us_line"), 0, 0)
    CALL(evt_us_done)
    CALL(evt_mario_key_onoff, 1)
    RETURN
EVT_END()

static void stoneFrame(const MarioWork* mario) {
    ItemEntry* it = itemNameToPtr(STONE_NAME);
    const int shown = it != NULL && (it->flags & ITEM_FLAG_USED);
    if (sStoneOpen) {
        if (!evtCheckID(sStoneEvt)) {
            sStoneOpen = 0; /* (the room left with it going: its event went with the room) */
        }
        return;
    }
    if (!portUltraStoneActive()) {
        if (shown) {
            itemDelete(STONE_NAME);
        }
        return;
    }
    if (!shown) {
        const float y = floorY(STONE_X, mario->position.y, STONE_Z) + 12.0f;
        if (itemEntry(STONE_X, y, STONE_Z, STONE_NAME, ITEM_ULTRA_STONE, ITEM_ENTRY_FIXED_NO_TOUCH, -1, NULL) == NULL) {
            return; /* (the field's item table full: not shown, not taken) */
        }
    }
    {
        const float dx = mario->position.x - STONE_X;
        const float dz = mario->position.z - STONE_Z;
        if (dx * dx + dz * dz < 40.0f * 40.0f && !sAskOpen && !marioKeyOffChk() && !marioCtrlOffChk() &&
            portUltraStoneCollect()) {
            EventEntry* e = evtEntry(ultrastone_get, 0, 0);
            sStoneEvt = e != NULL ? e->eventId : 0;
            sStoneOpen = e != NULL;
            if (e == NULL) {
                itemDelete(STONE_NAME); /* (no event to run it: found all the same) */
            }
        }
    }
}

static void frameHook(void) {
    MarioWork* mario;
    MapObjectEntry* mobj;
    int idx;
    if (gp == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle || seqCheckSeq() || (mario = marioGetPtr()) == NULL) {
        return;
    }
    idx = portRankBlockInRoom();
    mobj = mobjNameToPtrNoAssert(BLOCK_NAME);
    if (sAskOpen && !evtCheckID(sAskEvt)) {
        portRankBlockPickEnd();
        sAskOpen = 0; /* (a room left with the upgrade going: its event went with the room) */
    }
    if (mobj != NULL && mobj->state == BLOCK_IDLE && (idx < 0 || mobj->typeData[0] != idx)) {
        mobjDelete(BLOCK_NAME); /* (no block here now: the partners switched off) */
        mobj = NULL;
    }
    if (idx >= 0 && mobj == NULL && !sAskOpen) {
        blockSpawn(idx);
    }
    stoneFrame(mario);
}

void portRankBlocksInit(void) {
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
}
