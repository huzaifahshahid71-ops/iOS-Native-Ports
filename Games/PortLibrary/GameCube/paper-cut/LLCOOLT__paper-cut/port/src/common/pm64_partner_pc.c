/* The eight Paper Mario 64 partners (port/include/port/pm64.h, docs/ROM_LINK.md):
 * Goombario, Kooper, Bombette, Parakarry, Watt, Sushie, Lakilester and Bow, from
 * the player's own linked ROM. Each takes a TTYD partner's place, its host:
 * the host's party slot, field ability and battle unit run as ever (Tattle,
 * the shell, the blast, the flutter over gaps, the hidden things found, the
 * dive into the shadows, the ride), and the host's model is drawn as the PM64
 * partner's paper sprite instead, with the map's lights on it (the game's
 * shadow stays the host's). In battle the host's moves that match a PM64 move
 * take its name, description and FP cost from the ROM's move table.
 *
 * Which is out is game state, so a game played together or replayed plays the
 * same: GSW 2011 and 2019 (each one's joining told) and 2012..2018 (per host
 * 1..7, the PM64 partner wearing it, 0 none), changed only through the partner
 * wheel's input tap (portPm64WheelChoice). */
#include "port/ap_native.h"
#include "port/file_pc.h"
#include "port/labs.h"
#include "port/superluigi.h"
#include "port/platform.h"
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include "pmario_sound.h"
#include "system.h"
#include "port/achievements.h"
#include "port/badge_builder.h"
#include "port/discover.h"
#include "port/anim_pc.h"
#include "port/members.h"
#include "port/pm64.h"
#include "port/look_hp.h"
#include "port/pm64_media.h"
#include "port/spm.h" /* the battle's Pixl rows, the looks a place cycles through */
#ifdef PORT_MODS
#include "port/mod_host.h"
#include "port/postgame_extra.h"
#include "port/large_text.h" /* portHelpFirstSentence (the battle Change Partner help) */
#endif
#include "port/pm64_sfx.h"
#include "port/statesync.h"
#include "port/paper.h"
#include "port/players.h"
#include "port/settings.h"
#include "port/toggles.h"
#include "port/versions.h"
#include "battle/battle.h"
#include "battle/battle_acrobat.h"
#include "battle/battle_camera.h"
#include "battle/battle_damage.h"
#include "battle/battle_database_common.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_sub.h"
#include "battle/battle_unit.h"
#include "battle/battle_weapon_power.h"
#include "driver/msgdrv.h" /* (msgSearch: the moves check, $TTYD_PM64_MOVES_CHECK) */
#include "evt/evt_audience.h"
#include "evt/evt_cmd.h"
#include "evt/evt_snd.h"
#include "manager/evtmgr_cmd.h"
#include "battle/battle_event_default.h"
#include "battle/battle_pad.h" /* BattlePadCheckNow: Spiny Surge's lift (lakilesterStickLeft) */
#include "battle/battle_information.h" /* BattleInformationGetResult: a won battle's end (battleWonEnd) */
#include "driver/icondrv.h"
#include "driver/effdrv.h"
#include "eff/eff_charge.h"
#include "eff/eff_kemu_test.h"
#include "eff/eff_spark.h"
#include "eff/eff_splash.h"
#include "eff/n64/eff_akari_charge_n64.h"
#include "eff/n64/eff_bomb_n64.h"
#include "eff/n64/eff_akari_sflush_n64.h"
#include "eff/n64/eff_confetti_n64.h"
#include "eff/n64/eff_flame_n64.h"
#include "eff/n64/eff_guruguru_n64.h"
#include "eff/n64/eff_kumokumo_chip_n64.h"
#include "eff/n64/eff_kumokumo_n64.h"
#include "eff/n64/eff_lensflare_n64.h"
#include "eff/n64/eff_opuku_wcurtain_n64.h"
#include "eff/n64/eff_opuku_wgun_n64.h"
#include "eff/n64/eff_opuku_wprotect_n64.h"
#include "eff/n64/eff_pokopi_thunder_n64.h"
#include "eff/n64/eff_shock_n64.h"
#include "eff/n64/eff_stardust_n64.h"
#include "eff/n64/eff_thunder_n64.h"
#include "eff/n64/eff_water_damage_n64.h"
#include "eff/n64/eff_whirlwind_n64.h"
#include "mario/mario_party.h"
#include "driver/animdrv.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/mapdrv.h"
#include "driver/npcdrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "win/win_main.h"
#include "mario/mario.h"
#include "party.h"
#include "data/party_data.h" /* (partyPoseTbl: the follow's poses by column, fieldMoveOf) */
#include "icon_ids.h"
#include "manager/evtmgr.h"
#include "port/battlex.h"
#include "port/gameplus.h" /* (gPortPartnerWheelOpen: the gallery waits for the wheel to close) */
#ifdef TTYD_BACKEND_AURORA
#include <SDL3/SDL_timer.h>
#endif
#include "port/save_words.h"
#include "unit/party/unit_party_vivian.h"

s32 yoshiGetStatus(void);

/* GSW 2011..2019 (port/include/port/save_words.h: until 0.5.0's first builds 2040..2047, on the hardcore mark) */
#define PM64_GSW PORT_GSW_PM64_FIRST
#define PM64_GSW_MET PM64_GSW            /* bit p: partner p's joining told (bit 0: all) */
#define PM64_GSW_WORN (PM64_GSW + 1)     /* + host - 1: the PM64 partner on host */
#define PM64_GSW_MET2 (PM64_GSW + 8)     /* bit p - 8: partner p's (Bow's) joining told */
_Static_assert(PM64_GSW_MET2 <= PORT_GSW_PM64_LAST && PM64_GSW_WORN + 6 < PM64_GSW_MET2,
               "PM64's words: port/include/port/save_words.h");
/* GSW 2024..2025: bit f of the pair (2024's 0..7, 2025's 0..1): PM64 boss fight f beaten on this file */
#define PM64_GSW_BOSSES PORT_GSW_PM64_BOSSES_FIRST
_Static_assert(PORT_GSW_PM64_BOSSES_LAST - PORT_GSW_PM64_BOSSES_FIRST + 1 >= (PM64_BOSS_FIGHTS + 7) / 8,
               "PM64 bosses' words: port/include/port/save_words.h");

/* PM64's battles run at 30 frames a second, TTYD's at 60: a PM64 script's numbers, read off the decomp, are made
 * TTYD's with these, so the moves play at PM64's real speed (and move every TTYD frame, smoothly). Frames (waits,
 * move / jump / effect times, loop counts of a per-frame loop) twice; a distance or angle per frame half; an
 * acceleration (SetFallAccel: per frame per frame) a quarter. The shared building blocks (PM64_HOME, PM64_BOUNCE,
 * sHitAllEvt's LW(11), pm64Zoom, pm64Throw, pm64Beam, pm64Fx's lifetimes) take PM64's numbers and do it themselves.
 * An effect's duration from a PM64 script is a PM64 frame count too (PM64_FRAMES); only TTYD's own effects' and
 * commands' numbers, already TTYD frames, stay as they are. */
#define PM64_FRAMES(n) ((n) * 2)
#define PM64_SPEED(v) FLOAT((v) * 0.5f)
#define PM64_ACCEL(a) FLOAT((a) * 0.25f)
#define PM64_PER_FRAME(v) ((v) * 0.5f) /* (in C: a per-frame step) */

/* --- who's who */

/* their host (TTYD PartyId), the NPC sprite archive's field sprite (the battle
 * one is 8 on), their move set's place in the message and move tables (Bow
 * is 4 there), and the ROM's name of them */
static const struct {
    int host;
    int sprite;
    int order;
    const char* english;
} kWho[PM64_PARTNER_COUNT] = {
    {0, -1, -1, ""},
    {1, 0, 0, "Goombario"},  /* Goombella: Tattle */
    {2, 1, 1, "Kooper"},     /* Koops: the shell */
    {3, 2, 2, "Bombette"},   /* Bobbery: the blast */
    {4, 3, 3, "Parakarry"},  /* Yoshi: over gaps */
    {7, 5, 5, "Watt"},       /* Ms. Mowz: hidden things */
    {6, 6, 6, "Sushie"},     /* Vivian: under the surface */
    {5, 7, 7, "Lakilester"}, /* Flurrie: Gale Force (his ride over spikes and lava: pm64_field_pc.c) */
    {6, 4, 4, "Bow"},        /* Vivian: Mario hidden (Outta Sight for her Veil) */
};
/* the ROM's names: Menus_Party_<name>, read off the ROM's message table (section 0x1D: Goombario 0x07 to Lakilester
 * 0x0E, with Goompa at 0x0B and Bow after them at 0x0F) */
static const unsigned short kNameMsg[PM64_PARTNER_COUNT] = {0, 0x07, 0x08, 0x09, 0x0A, 0x0C, 0x0D, 0x0E, 0x0F};

int portPm64PartnerHost(int p) {
    return p > 0 && p < PM64_PARTNER_COUNT ? kWho[p].host : 0;
}

/* the Japanese release's names (マリオストーリー's, as Paper Cut's Japanese text names them: おプク, ポコピー,
 * レサレサ), Paper Cut's own text (a JP or iQue ROM's own text isn't decoded: pm64_pc.c); kSjis the same in
 * Shift-JIS */
static const char* const kJapanese[PM64_PARTNER_COUNT] = {
    "", "クリオ", "カメキ", "ピンキー", "パレッタ",
    "アカリン", "おプク", "ポコピー", "レサレサ",
};

static int japaneseGame(void) {
    const PortVersionInfo* v = portVersionSelf();
    return v != NULL && v->id != NULL && v->id[3] == 'J';
}

int portPm64GameLanguage(void) {
    /* the European release's text language (gp->language, as msgdrv.c's language_dir: 0 Japanese, 1 English,
       2 German, 3 French, 4 Spanish, 5 Italian; the US release's is 1) as a PAL ROM's (0 English, 1 German,
       2 French, 3 Spanish; Italian: English). (It was read as 0-based: a PAL ROM's German on the US release
       and in the European one's English.) */
    if (gp != NULL && gp->language >= 2 && gp->language <= 4) {
        return gp->language - 1;
    }
    return 0;
}

/* tests: TTYD_PM64_NAME_DUMP=1 logs the ROM's section 0x1D from 0x00 to 0x20 in each of its languages, once linked
 * (as UTF-8: a Japanese or iQue ROM's too). Asked by every name lookup and every field frame (portPm64JoinFrame):
 * a row with no partner's name on screen still gets it */
static void nameDump(void) {
    static int sDone, sWant = -1;
    char buf[64];
    int lang, i;
    if (sWant < 0) {
        sWant = getenv("TTYD_PM64_NAME_DUMP") != NULL;
    }
    if (sDone || !sWant || portPm64Linked() == PM64_NONE) {
        return;
    }
    sDone = 1;
    for (lang = 0; lang < 4; lang++) {
        for (i = 0; i <= 0x20; i++) {
            if (portPm64MessageUtf8(PM64_MSG(0x1D, i), lang, buf, sizeof(buf)) > 0) {
                printf("[pm64] msg 1D%04X lang %d: %s\n", i, lang, buf);
            }
        }
    }
    fflush(stdout);
}

/* Where the names begin in section 0x1D of language lang's messages (the US ROM's: 0x07). Not taken on trust: a
 * ROM whose section has more or fewer messages before them would name each partner after another (Bow as
 * Goompa, four before her). Found by the two names every language has as they are, Peach then Mario, the last of
 * the run (Goombario .. Bow, Goombaria, Twink, Peach, Mario: Mario 12 after Goombario); 0x07 if they aren't
 * there. */
static int nameBase(int lang) {
    static unsigned sGen[4];
    static int sBase[4];
    char a[32], b[32];
    const unsigned gen = portPm64Generation() + 1;
    int i;
    if (lang < 0 || lang > 3) {
        return 0x07;
    }
    if (sGen[lang] == gen) {
        return sBase[lang];
    }
    sGen[lang] = gen;
    sBase[lang] = 0x07;
    for (i = 12; i < 0x60; i++) {
        if (portPm64MessageText(PM64_MSG(0x1D, i), lang, a, sizeof(a)) > 0 && strcmp(a, "Mario") == 0 &&
            portPm64MessageText(PM64_MSG(0x1D, i - 1), lang, b, sizeof(b)) > 0 && strcmp(b, "Peach") == 0) {
            sBase[lang] = i - 12;
            break;
        }
    }
    if (sBase[lang] != 0x07 || i == 0x60) {
        printf("[pm64] partner names: section 1D from %02X in language %d%s\n", sBase[lang], lang,
               i == 0x60 ? " (Peach and Mario not found: as the US ROM)" : "");
        fflush(stdout);
    }
    return sBase[lang];
}

/* who is a she, by our partner id (Goombario, Kooper, Bombette, Parakarry, Watt, Sushie, Lakilester, Bow) */
int portPm64PartnerFemale(int p) {
    static const unsigned char kFemale[PM64_PARTNER_COUNT] = {0, 0, 0, 1, 0, 1, 1, 0, 1};
    return p > 0 && p < PM64_PARTNER_COUNT ? kFemale[p] : 0;
}

const char* portPm64PartnerName(int p) {
    static char sName[PM64_PARTNER_COUNT][32];
    static unsigned sGen[PM64_PARTNER_COUNT];
    unsigned gen;
    nameDump();
    if (p <= 0 || p >= PM64_PARTNER_COUNT) {
        return "";
    }
    if (japaneseGame()) {
        return kJapanese[p];
    }
    gen = (portPm64Generation() + 1) * 8u + (unsigned)portPm64GameLanguage();
    if (sGen[p] != gen) {
        const int at = nameBase(portPm64GameLanguage()) + kNameMsg[p] - 0x07;
        sGen[p] = gen;
        if (portPm64MessageText(PM64_MSG(0x1D, at), portPm64GameLanguage(), sName[p], sizeof(sName[p])) <= 0) {
            snprintf(sName[p], sizeof(sName[p]), "%s", kWho[p].english);
        }
    }
    return sName[p];
}

const char* portPm64PartnerNameGame(int p) {
    return portPm64PartnerName(p);
}

/* --- the state */

static int setting(const char* key) {
    int* v;
    static int sDeclared;
    if (!sDeclared) {
        /* (declared here too, as the Settings page does (pm64_link.cpp): headless has no page, and its tests set
           them) */
        sDeclared = 1;
        portSettingsDeclare("pm64_partners", 1, 0, 1);
        portSettingsDeclare("pm64_met_all", 0, 0, 1);
        portSettingsDeclare("pm64_join", 1, 0, 1);
    }
    v = portSettingsFind(key);
    return v != NULL ? *v : 0;
}

static int wanted(void) {
    return setting("pm64_partners") && portPm64Linked() != PM64_NONE;
}

/* Online (port/include/port/statesync.h), the hello's mods list says whether
 * this game has the partners (portPm64OnlineToken): every player needs the
 * same, or the session is refused. What it said holds while linked to another
 * game (a change of the setting or the link waits for the next session), so every
 * game of a session agrees on the partners, their abilities and their moves. A host
 * alone in its room (no player linked yet) still follows the setting. */
static int sOnlineSaid = -1;

const char* portPm64OnlineToken(void) {
    if (sOnlineSaid < 0 || !portStateSyncLinked()) {
        sOnlineSaid = wanted();
    }
    return sOnlineSaid ? "pm64" : "";
}

int portPm64PartnersActive(void) {
    if (gp == NULL) {
        return 0;
    }
    if (portStateSyncLinked() && sOnlineSaid >= 0) {
        return sOnlineSaid && portPm64Linked() != PM64_NONE;
    }
    return wanted();
}

int portPm64PartnerOn(int party) {
    int p;
    if (party < 1 || party > 7 || !portPm64PartnersActive() || portMemberOwnLooksOn()) {
        return 0; /* (the Party tab's Thousand-Year Door page: its partners as themselves, members.h) */
    }
    if (portStateSyncCoopHostWorn(party, &p)) {
        return p > 0 && p < PM64_PARTNER_COUNT && kWho[p].host == party ? p : 0;
    }
    return portMemberPm64(portMemberWorn(party));
}

/* --- one character's own look (a co-op player's pick: second_player_pc.c) ---
 * The look above is per host: every copy of that partner out at once. A party slot (src/party.c's partyPtrTbl)
 * may have its own instead, so one copy out draws as Goombario while another stays Goombella: a PM64 partner
 * (on its host's model only), -1 the TTYD partner's own look, 0 the party's (the host's above). The field's
 * party entries only: a battle's units, the Party tab and the HUD keep the party's (its moves are the party's). */
static signed char sSlotLook[PORT_PARTY_SLOTS];

void portPm64SlotLook(int slot, int p) {
    if (slot >= 0 && slot < PORT_PARTY_SLOTS) {
        sSlotLook[slot] = (signed char)(p < 0 ? -1 : p < PM64_PARTNER_COUNT ? p : 0);
    }
}

int portPm64SlotLookOn(int slot, int member) {
    int look;
    if (slot < 0 || slot >= PORT_PARTY_SLOTS || member < 1 || member > 7 || !portPm64PartnersActive()) {
        return 0;
    }
    look = sSlotLook[slot];
    if (look == 0) {
        return portPm64PartnerOn(member); /* (the party's: the host-wide pick) */
    }
    return look > 0 && kWho[look].host == member ? look : 0;
}

/* pose poseId's slot look (that of the party entry drawn with it), host its model's partner; 0 none */
static int slotLook(int poseId, int host) {
    int slot;
    for (slot = 0; slot < PORT_PARTY_SLOTS && portAnimGamePool(); slot++) { /* (the party's poses: the game's pool's) */
        const PartyEntry* party;
        const int look = sSlotLook[slot];
        if (look == 0 || (party = partyGetPtr(slot)) == NULL || party->paperAnimGroup != poseId) {
            continue;
        }
        if (look < 0) {
            return -1;
        }
        return kWho[look].host == host && portPm64PartnersActive() ? look : 0;
    }
    return 0;
}

/* pose poseId is the partner's (the partner slot's, Mario's own: its field abilities' rides and Bow's veil) */
static int partnerPose(int poseId) {
    const PartyEntry* party = partyGetPtr(marioGetPartyId());
    return party != NULL && party->paperAnimGroup == poseId && portAnimGamePool();
}

/* the Japanese release's names in its font's Shift-JIS (Paper Cut's own text) */
static const unsigned char kSjis[PM64_PARTNER_COUNT][12] = {
    {0},
    {0x83, 0x4E, 0x83, 0x8A, 0x83, 0x49},
    {0x83, 0x4A, 0x83, 0x81, 0x83, 0x4C},
    {0x83, 0x73, 0x83, 0x93, 0x83, 0x4C, 0x81, 0x5B},
    {0x83, 0x70, 0x83, 0x8C, 0x83, 0x62, 0x83, 0x5E},
    {0x83, 0x41, 0x83, 0x4A, 0x83, 0x8A, 0x83, 0x93},
    {0x82, 0xA8, 0x83, 0x76, 0x83, 0x4E},
    {0x83, 0x7C, 0x83, 0x52, 0x83, 0x73, 0x81, 0x5B},
    {0x83, 0x8C, 0x83, 0x54, 0x83, 0x8C, 0x83, 0x54},
};

/* partner p's name in the game's encoding (Latin-1, or the JP release's Shift-JIS) */
const char* portPm64PartnerGameName(int p) {
    static char sOut[PM64_PARTNER_COUNT][48];
    char* out;
    const size_t size = sizeof(sOut[0]);
    const unsigned char* u;
    size_t n = 0;
    if (p <= 0 || p >= PM64_PARTNER_COUNT) {
        return "";
    }
    if (japaneseGame()) {
        return (const char*)kSjis[p];
    }
    out = sOut[p];
    for (u = (const unsigned char*)portPm64PartnerName(p); *u && n + 1 < size; u++) {
        if (*u < 0x80) {
            out[n++] = (char)*u;
        } else if ((*u == 0xC2 || *u == 0xC3) && (u[1] & 0xC0) == 0x80) {
            out[n++] = (char)(((*u & 0x03) << 6) | (u[1] & 0x3F));
            u++;
        } else {
            while ((u[1] & 0xC0) == 0x80) {
                u++; /* (no Latin-1 for it: left out) */
            }
        }
    }
    out[n] = 0;
    return out;
}

/* --- the HUD's face (statuswindow.c's party_icon, through icondrv.c's portIconTexOverride) */

#define FACE_MAX 64
#define FACE_OUTLINE 6 /* the sticker edge's margin, texels */
static unsigned char sFace[PM64_PARTNER_COUNT][FACE_MAX * FACE_MAX * 4];
static unsigned sFaceGen[PM64_PARTNER_COUNT];
static int sFaceSize[PM64_PARTNER_COUNT];

static int buildFace(int p);
static int pm64Log(void);
static void heartUnder(float* out4);

/* the game's icon in RGBA (top row first), for its HP heart: GX's RGB5A3, RGBA8, IA8, I8 and CMPR (the formats
 * the HUD's icons come in); 0 for another */
static int decodeTexture(const uint8_t* src, int fmt, int w, int h, uint8_t* out, int most);
static int decodeGameIcon(const uint8_t* src, int fmt, int w, int h, uint8_t* out) {
    return decodeTexture(src, fmt, w, h, out, FACE_MAX * 2);
}

/* a GX texture (RGB5A3, IA8, RGBA8, I8, CMPR) as straight RGBA rows; most: its largest side taken */
static int decodeTexture(const uint8_t* src, int fmt, int w, int h, uint8_t* out, int most) {
    int bx, by, x, y;
    if (src == NULL || w <= 0 || h <= 0 || w > most || h > most) {
        return 0;
    }
    if (fmt == GX_TF_RGB5A3 || fmt == GX_TF_IA8) {
        for (by = 0; by < h; by += 4) {
            for (bx = 0; bx < w; bx += 4) {
                for (y = 0; y < 4; y++) {
                    for (x = 0; x < 4; x++, src += 2) {
                        const unsigned v = (unsigned)src[0] << 8 | src[1];
                        uint8_t* o = out + ((size_t)(by + y) * w + bx + x) * 4;
                        if (by + y >= h || bx + x >= w) {
                            continue;
                        }
                        if (fmt == GX_TF_IA8) {
                            o[0] = o[1] = o[2] = src[1];
                            o[3] = src[0];
                        } else if (v & 0x8000) {
                            o[0] = (uint8_t)(((v >> 10) & 31) * 255 / 31);
                            o[1] = (uint8_t)(((v >> 5) & 31) * 255 / 31);
                            o[2] = (uint8_t)((v & 31) * 255 / 31);
                            o[3] = 255;
                        } else {
                            o[0] = (uint8_t)(((v >> 8) & 15) * 17);
                            o[1] = (uint8_t)(((v >> 4) & 15) * 17);
                            o[2] = (uint8_t)((v & 15) * 17);
                            o[3] = (uint8_t)(((v >> 12) & 7) * 255 / 7);
                        }
                    }
                }
            }
        }
        return 1;
    }
    if (fmt == GX_TF_RGBA8) {
        for (by = 0; by < h; by += 4) {
            for (bx = 0; bx < w; bx += 4, src += 64) {
                for (y = 0; y < 4; y++) {
                    for (x = 0; x < 4; x++) {
                        const int k = y * 4 + x;
                        uint8_t* o = out + ((size_t)(by + y) * w + bx + x) * 4;
                        if (by + y < h && bx + x < w) {
                            o[3] = src[k * 2];
                            o[0] = src[k * 2 + 1];
                            o[1] = src[32 + k * 2];
                            o[2] = src[32 + k * 2 + 1];
                        }
                    }
                }
            }
        }
        return 1;
    }
    if (fmt == GX_TF_I8) {
        for (by = 0; by < h; by += 4) {
            for (bx = 0; bx < w; bx += 8) {
                for (y = 0; y < 4; y++) {
                    for (x = 0; x < 8; x++, src++) {
                        uint8_t* o = out + ((size_t)(by + y) * w + bx + x) * 4;
                        if (by + y < h && bx + x < w) {
                            o[0] = o[1] = o[2] = o[3] = *src;
                        }
                    }
                }
            }
        }
        return 1;
    }
    if (fmt == GX_TF_CMPR) {
        for (by = 0; by < h; by += 8) {
            for (bx = 0; bx < w; bx += 8) {
                int sub;
                for (sub = 0; sub < 4; sub++, src += 8) {
                    const unsigned c0 = (unsigned)src[0] << 8 | src[1], c1 = (unsigned)src[2] << 8 | src[3];
                    uint8_t pal[4][4];
                    int k;
                    for (k = 0; k < 2; k++) {
                        const unsigned c = k ? c1 : c0;
                        pal[k][0] = (uint8_t)(((c >> 11) & 31) * 255 / 31);
                        pal[k][1] = (uint8_t)(((c >> 5) & 63) * 255 / 63);
                        pal[k][2] = (uint8_t)((c & 31) * 255 / 31);
                        pal[k][3] = 255;
                    }
                    for (k = 0; k < 3; k++) {
                        if (c0 > c1) {
                            pal[2][k] = (uint8_t)((2 * pal[0][k] + pal[1][k]) / 3);
                            pal[3][k] = (uint8_t)((pal[0][k] + 2 * pal[1][k]) / 3);
                        } else {
                            pal[2][k] = (uint8_t)((pal[0][k] + pal[1][k]) / 2);
                            pal[3][k] = 0;
                        }
                    }
                    pal[2][3] = 255;
                    pal[3][3] = c0 > c1 ? 255 : 0;
                    for (y = 0; y < 4; y++) {
                        for (x = 0; x < 4; x++) {
                            const int px = bx + (sub & 1) * 4 + x, py = by + (sub >> 1) * 4 + y;
                            const int idx = (src[4 + y] >> (6 - 2 * x)) & 3;
                            if (px < w && py < h) {
                                memcpy(out + ((size_t)py * w + px) * 4, pal[idx], 4);
                            }
                        }
                    }
                }
            }
        }
        return 1;
    }
    return 0;
}

/* (the badge builder's combined badges' icons are cut from two game icons too: port/include/port/badge_builder.h) */
int portDecodeGameIcon(const void* src, int fmt, int w, int h, unsigned char* out) {
    return decodeGameIcon((const uint8_t*)src, fmt, w, h, out);
}

int portPm64DecodeTexture(const void* src, int fmt, int w, int h, unsigned char* out) {
    return decodeTexture((const uint8_t*)src, fmt, w, h, out, 1024);
}

/* The HP heart of the HUD's partner icon is painted into each TTYD partner's face texture, at its top right,
 * behind the face (statuswindow.c draws the one icon; there is no separate heart). A PM64 face replaces that
 * texture, so the heart is laid under the PM64 face, cut from Koops' icon (the one whose face covers none of
 * it; the hearts sit in the same place in every partner's icon): the heart's shape found from its pink (its
 * top rows give its width; it narrows to its tip below), its pinks, reds and the white and grey edge inside that. */
static int sHeartFetch;
static void heartUnder(float* out4) {
    static uint8_t icon[FACE_MAX * 2 * FACE_MAX * 2 * 4];
    static float heart[FACE_MAX * 2 * FACE_MAX * 2 * 4]; /* premultiplied, the icon's size */
    static int lo[FACE_MAX * 2], hi[FACE_MAX * 2];
    GXTexObj koops;
    int gw, gh, x, y, found = 0, ox, oy, y0 = -1, xl = 1 << 20, xr = -1;
    float hgt, half;
    sHeartFetch = 1;
    iconGetTexObj(&koops, ICON_1A5);
    sHeartFetch = 0;
    gw = GXGetTexObjWidth(&koops);
    gh = GXGetTexObjHeight(&koops);
    if (GXGetTexObjData(&koops) == NULL || gw <= 0 || gh <= 0 || gw > FACE_MAX * 2 || gh > FACE_MAX * 2 ||
        !decodeGameIcon((const uint8_t*)GXGetTexObjData(&koops), (int)GXGetTexObjFmt(&koops), gw, gh, icon)) {
        return;
    }
    /* each row's span of the heart's pink, in the icon's top right */
    for (y = 0; y < gh; y++) {
        lo[y] = gw;
        hi[y] = -1;
        for (x = gw * 3 / 8; x < gw && y < gh * 5 / 8; x++) {
            const uint8_t* c = icon + ((size_t)y * gw + x) * 4;
            if (c[3] > 128 && c[0] > 180 && c[0] > c[1] + 60 && c[2] < c[1] + 60) {
                lo[y] = x < lo[y] ? x : lo[y];
                hi[y] = x > hi[y] ? x : hi[y];
                found++;
                y0 = y0 < 0 ? y : y0;
            }
        }
    }
    if (pm64Log()) {
        printf("[pm64] HUD heart: %d pink texels in Koops' %dx%d icon\n", found, gw, gh);
        fflush(stdout);
    }
    if (found < 16) {
        return;
    }
    for (y = y0; y < y0 + 9 && y < gh; y++) {
        if (hi[y] >= 0) {
            xl = lo[y] < xl ? lo[y] : xl;
            xr = hi[y] > xr ? hi[y] : xr;
        }
    }
    hgt = (float)(xr - xl) * 0.92f;
    half = (float)(xr - xl) * 0.5f;
    for (y = 0; y < gh; y++) {
        /* the heart's sides: straight down to the middle, then in to its tip */
        const float t = ((float)y - ((float)y0 + hgt * 0.45f)) / (hgt * 0.55f);
        const float cut = half * (t > 0.0f ? t : 0.0f);
        const float l = (float)xl + cut - 2.5f, r = (float)xr - cut + 2.5f;
        const int rowIn = y >= y0 - 3 && (float)y <= (float)y0 + hgt + 2.0f;
        for (x = 0; x < gw; x++) {
            const uint8_t* c = icon + ((size_t)y * gw + x) * 4;
            float* h = heart + ((size_t)y * gw + x) * 4;
            const int mx = c[0] > c[1] ? c[0] : c[1], mn = c[0] < c[1] ? c[0] : c[1];
            const int mx3 = mx > c[2] ? mx : c[2], mn3 = mn < c[2] ? mn : c[2];
            const int red = c[0] > c[1] + 40 && c[2] < c[1] + 70, grey = mx3 - mn3 < 40;
            const float al = rowIn && (float)x >= l && (float)x <= r && (red || grey) ? (float)c[3] / 255.0f : 0.0f;
            h[0] = c[0] * al;
            h[1] = c[1] * al;
            h[2] = c[2] * al;
            h[3] = al;
        }
    }
    /* under the face, texel for texel. icondrv.c's iconGX sizes an icon's quad by its texture (icon.bin gives the
       HUD faces 0x0) about its bottom centre, so our FACE_MAX face is a bigger quad than the game's gw x gh one:
       the game's icon is its bottom-centre gw x gh. (Scaling the heart up to FACE_MAX put it above the face.) */
    for (oy = 0; oy < FACE_MAX; oy++) {
        for (ox = 0; ox < FACE_MAX; ox++) {
            const int sx = ox - (FACE_MAX - gw) / 2, sy = oy - (FACE_MAX - gh);
            float hp[4] = {0.0f, 0.0f, 0.0f, 0.0f};
            float* o = out4 + ((size_t)oy * FACE_MAX + ox) * 4;
            int c;
            if (sx >= 0 && sy >= 0 && sx < gw && sy < gh) {
                for (c = 0; c < 4; c++) {
                    hp[c] = heart[((size_t)sy * gw + sx) * 4 + c];
                }
            }
            {
                const float fa = o[3], al = fa + hp[3] * (1.0f - fa);
                for (c = 0; c < 3; c++) {
                    const float v = o[c] * fa + hp[c] * (1.0f - fa);
                    o[c] = al > 0.001f ? v / al : 0.0f;
                }
                o[3] = al;
            }
        }
    }
}

static int sIconFace; /* portPm64IconFace: p his face on a list picture; -1 own, the HUD's too (a named face) */

void portPm64IconFace(int p) {
    sIconFace = p < 0 ? -1 : p > 0 && p < PM64_PARTNER_COUNT ? p : 0;
}

int portPm64IconFaced(void) {
    return sIconFace;
}

const void* portPm64HudFace(unsigned iconId, const void* gameTex, int gameFmt, int gameW, int gameH, int* w, int* h) {
    int host = 0, p;
    if (sIconFace > 0 && iconId >= ICON_155 && iconId <= ICON_161) {
        /* (the battle's partner list: a Paper Mario 64 row's party menu icon, his face) */
        int size;
        const void* face = portPm64MenuFace(sIconFace, &size);
        if (face != NULL) {
            *w = *h = size;
            return face;
        }
    }
    if (iconId == ICON_1A4) {
        host = 1;
    } else if (iconId == ICON_1A5) {
        host = 2;
    } else if (iconId == ICON_1A6) {
        host = 3;
    } else if (iconId >= ICON_1A7 && iconId <= ICON_1AD) {
        host = 4; /* (Yoshi's, one per colour) */
    } else if (iconId == ICON_1AE) {
        host = 5;
    } else if (iconId == ICON_1AF) {
        host = 6;
    } else if (iconId == ICON_1B0) {
        host = 7;
    }
    if (host == 0 || gp == NULL || sHeartFetch || sIconFace < 0) {
        return NULL; /* (sHeartFetch: Koops' own icon, for the heart; sIconFace -1: a named partner's own face) */
    }
    p = portPm64PartnerOn(host);
    {
        /* tests (TTYD_PM64_LOG): each partner's icon's look, when it changes */
        static signed char sLogged[8] = {-1, -1, -1, -1, -1, -1, -1, -1};
        if (sLogged[host] != p && pm64Log()) {
            sLogged[host] = (signed char)p;
            printf("[pm64] partner %d's icon as %s\n", host, p > 0 ? kWho[p].english : "itself");
            fflush(stdout);
        }
    }
    if (p == 0) {
        return NULL;
    }
    {
        /* (rebuilt when the host's icon changes: Yoshi's, one per colour) */
        static const void* sFaceTex[PM64_PARTNER_COUNT];
        if (sFaceTex[p] != gameTex) {
            sFaceTex[p] = gameTex;
            sFaceGen[p] = 0;
        }
    }
    if (sFaceGen[p] != portPm64Generation() + 1) {
        sFaceSize[p] = buildFace(p);
        sFaceGen[p] = portPm64Generation() + 1;
    }
    if (sFaceSize[p] == 0) {
        return NULL;
    }
    *w = *h = sFaceSize[p];
    return sFace[p];
}

void portPm64PartnerWear(int party, int p) {
    if (gp == NULL || party < 1 || party > 7) {
        return;
    }
    if (p != 0 && (p >= PM64_PARTNER_COUNT || kWho[p].host != party)) {
        return;
    }
    if (p == 0 && portPm64SlotStandIn(party)) {
        return; /* (Watt's alone: Ms. Mowz isn't recruited) */
    }
    {
        /* (out in the field: it goes and comes back in the new look, port/members.h) */
        const int before = portMemberRelookBefore(party);
        gp->gsw[PM64_GSW_WORN + party - 1] = (u8)p;
        portMemberRelookAfter(party, before);
    }
}

int portPm64GswOwn(int i) {
    return i >= PM64_GSW_WORN && i < PM64_GSW_WORN + 7;
}

void portPm64WornGet(unsigned char out[8]) {
    portMemberWornGet(out);
}

void portPm64WornSet(const unsigned char in[8]) {
    portMemberWornSet(in);
}

/* GSW 2011: bit p (1..7) partner p's joining told (with its TTYD counterpart: portPm64JoinFrame), bit 0
 * all of them (0.5.0's first builds' one greeter); GSW 2019 bit p - 8: Bow */
int portPm64PartnerMet(int p) {
    if (gp == NULL || p < 0 || p >= PM64_PARTNER_COUNT) {
        return 0;
    }
    if (p == 0) {
        return (gp->gsw[PM64_GSW_MET] & 1) != 0;
    }
    return portMemberJoined(portMemberOfPm64(p)) ||
           (gp->gsw[PM64_GSW_MET] & 1) ||
           (p < 8 ? (gp->gsw[PM64_GSW_MET] >> p & 1) : (gp->gsw[PM64_GSW_MET2] >> (p - 8) & 1));
}

void portPm64PartnerSetMet(int p) {
    if (gp != NULL && p > 0 && p < PM64_PARTNER_COUNT) {
        portMemberSetJoined(portMemberOfPm64(p));
        if (p < 8) {
            gp->gsw[PM64_GSW_MET] |= (u8)(1 << p);
        } else {
            gp->gsw[PM64_GSW_MET2] |= (u8)(1 << (p - 8));
        }
    }
}

/* --- "Beat their boss": each partner's PM64 boss fight (modes_aurora.c's PM64 fights: Jr. Troopa 0 .. Bowser 9, the
 * Koopa Bros.' rematch 10) */
static const signed char kBossOf[PM64_PARTNER_COUNT] = {
    -1, 0,                             /* Goombario: Jr. Troopa */
    PM64_FIGHT_KOOPA_BROS,             /* Kooper: the Koopa Bros. */
    PM64_FIGHT_KOOPA_BROS_REMATCH,     /* Bombette: their rematch (once Bobbery has joined) */
    2,                                 /* Parakarry: Tutankoopa */
    4,                                 /* Watt: General Guy */
    5,                                 /* Sushie: Lava Piranha */
    6,                                 /* Lakilester: Huff N. Puff */
    3,                                 /* Bow: Tubba Blubba */
};

int portPm64FightBoss(int fight) {
    if (fight == PM64_FIGHT_KOOPA_BROS_REMATCH) {
        return PM64_FIGHT_KOOPA_BROS;
    }
    return fight >= 0 && fight < PM64_BOSS_RUSH_FIGHTS ? fight : -1;
}

int portPm64FightAt(int i) {
    if (i < 0 || i >= PM64_BOSS_FIGHTS) {
        return -1;
    }
    if (i <= PM64_FIGHT_KOOPA_BROS) {
        return i;
    }
    return i == PM64_FIGHT_KOOPA_BROS + 1 ? PM64_FIGHT_KOOPA_BROS_REMATCH : i - 1;
}

int portPm64JoinByBoss(void) {
    /* ("from the start" over it: every one there with the TTYD partner, quietly) */
    return setting("pm64_join") != 0 && setting("pm64_met_all") == 0;
}

int portPm64BossBeaten(int f) {
    if (gp == NULL || f < 0 || f >= PM64_BOSS_FIGHTS) {
        return 0;
    }
    return gp->gsw[PM64_GSW_BOSSES + f / 8] >> (f % 8) & 1;
}

void portPm64BossSetBeaten(int f) {
    if (gp != NULL && f >= 0 && f < PM64_BOSS_FIGHTS) {
        gp->gsw[PM64_GSW_BOSSES + f / 8] |= (u8)(1 << (f % 8));
        if (f < 10) {
            /* the boss's achievement however it was won (the story, the list, the board, a rush): bit = the
               registry's order, which fights 0-9 share; the rematch (10) has none of its own */
            portAchievementCounterBit("pm64_bosses", f);
        }
        printf("[pm64] boss %d beaten on this file\n", f);
        fflush(stdout);
    }
}

int portPm64BossPartners(int f, int out[2]) {
    int p, n = 0;
    for (p = 1; p < PM64_PARTNER_COUNT && n < 2; p++) {
        if (kBossOf[p] == f) {
            out[n++] = p;
        }
    }
    return n;
}

/* --- Watt without Ms. Mowz (port/include/port/pm64.h portPm64SlotStandIn)
 *
 * Watt's time is after chapter 4 by the story, Ms. Mowz or not (her quest can come much later, or never). She joins
 * into her party slot (7): the pouch's joined flag set for it, with GSW 2019 bit 7 saying the slot is hers alone;
 * the slot always wears Watt then, she isn't on the wheel, and the partner counts (achievements, bingo) and the open
 * world's checks leave her out (partyChkJoin(7) stays true: the game's switch and menus go by it, for her). Her quest is the game's own (its flags, not the pouch's), and her own
 * joining (partyJoin 7: the quest, the open world's item) clears the mark: from then on the slot is hers and Watt
 * is on it as on any host. While the PM64 partners are off (the setting, unlinked, online without them) the slot's
 * joined flag is taken away again, so she never stands there unrecruited; the mark stays, and he's back with them. */
#define PM64_GSW_STANDIN PM64_GSW_MET2
#define PM64_STANDIN_WATT 0x80 /* (bit 7: MET2's bits are p - 8, Bow's 0) */
#define WATT_HOST 7

int portPm64BossOf(int p) {
    return p > 0 && p < PM64_PARTNER_COUNT ? kBossOf[p] : -1;
}

static int standInMarked(void) {
    return gp != NULL && (gp->gsw[PM64_GSW_STANDIN] & PM64_STANDIN_WATT) != 0;
}

int portPm64SlotStandIn(int party) {
    return portMemberStandIn(party);
}

/* a lent loadout runs (every TTYD partner joined for a mode's run): nobody joins meanwhile */
static int sJoinHold;

void portPm64PartyJoined(int party) {
    /* (a lent loadout's partyJoin(7) isn't Ms. Mowz joining: its pouch is put back after the run, Watt's mark stays) */
    if (party == WATT_HOST && standInMarked() && !sJoinHold) {
        gp->gsw[PM64_GSW_STANDIN] &= (u8)~PM64_STANDIN_WATT;
        printf("[pm64] Ms. Mowz joined: her slot is hers, Watt on it as on any host\n");
        fflush(stdout);
    }
}

/* Watt's time: chapter 4 over, back in Rogueport (the story as menus read it: the open world's chapter tracks too):
 * from the story value his boss, General Guy, waits from (pm64_story_aurora.c's kBosses: Frankly's house after
 * chapter 4). (It was "Off to the Keys", 229: General Guy, beaten from 222 on, then brought no Watt until Mario
 * set sail; tests/port/full_run/pm64/95p_general_guy.txt) */
static int wattTime(void) {
    return gp != NULL && swStoryPeek() >= STORY_STG4_31_FRANKLYS_HOUSE;
}

/* the TTYD counterpart (the host) has joined, by the story, a save made since or the open world's item; Watt's:
 * Ms. Mowz, or chapter 4 over */
static int hostJoined(int p) {
    PouchData* pouch = pouchGetPtr();
    unsigned flags;
    if (pouch == NULL) {
        return 0;
    }
    flags = pouch->partyData[kWho[p].host].flags;
    if (p == PM64_PARTNER_WATT && !(flags & POUCH_PARTY_FLAG_AWAY) && wattTime()) {
        return 1;
    }
    return (flags & POUCH_PARTY_FLAG_JOINED) && !(flags & POUCH_PARTY_FLAG_AWAY);
}

void portPm64JoinHold(int on) {
    sJoinHold = on;
}

int portPm64JoinHeld(void) {
    return sJoinHold;
}

int portPm64PartnerAvailable(int p) {
    if (p <= 0 || p >= PM64_PARTNER_COUNT || !portPm64PartnersActive() || pouchGetPtr() == NULL || !hostJoined(p) ||
        portPcApLocked(PORT_PCAP_PM64, p)) { /* (a Paper Cut Archipelago slot's file: once the slot finds him) */
        return 0;
    }
    /* "Beat their boss": its PM64 boss beaten too; one whose joining was told before (in the other mode) stays */
    return !portPm64JoinByBoss() || portPm64PartnerMet(p) || portPm64BossBeaten(kBossOf[p]);
}

/* standInFrame moved to members_pc.c (portMemberFrame) */

/* an item of Paper Mario 64's (a badge, a dish or an ingredient: port/include/port/battlex.h) */
static int pm64Item(int id) {
    return (id >= PORT_PM64_BADGE_MIN && id < PORT_PM64_BADGE_MIN + PORT_PM64_BADGE_COUNT) ||
           (id >= PORT_PM64_BADGE2_MIN && id < PORT_PM64_BADGE2_MIN + PORT_PM64_BADGE2_COUNT) ||
           (id >= PORT_PM64_FOOD_MIN && id < PORT_PM64_FOOD_MIN + PORT_PM64_FOOD_COUNT);
}

/* this file really holds Paper Mario 64 content: a PM64 partner met (joined, or its joining told), one worn on its
 * host (1..8; the same bytes hold the Pixls' picks, 9.., which a file without PM64 gets from the members
 * migration's default Pixl per place), a PM64 boss beaten, or a PM64 item. The Mowz-slot stand-in mark (2019 bit 7)
 * isn't content of its own: Dottie holds it too; Watt there is met and worn as 5 only while PM64 is linked. */
static int fileHasPm64(void) {
    PouchData* pouch = pouchGetPtr();
    int i;
    for (i = 1; i < PM64_PARTNER_COUNT; i++) {
        if (portPm64PartnerMet(i)) {
            return 1;
        }
    }
    for (i = PM64_GSW_WORN; i < PM64_GSW_WORN + 7; i++) {
        if (gp->gsw[i] >= 1 && gp->gsw[i] < PM64_PARTNER_COUNT) {
            return 1;
        }
    }
    for (i = PORT_GSW_PM64_BOSSES_FIRST; i <= PORT_GSW_PM64_BOSSES_LAST; i++) {
        if (gp->gsw[i] != 0) {
            return 1;
        }
    }
    if (pouch == NULL) {
        return 0;
    }
    for (i = 0; i < MAX_HELD_ITEMS; i++) {
        if (pm64Item(pouch->heldItems[i])) {
            return 1;
        }
    }
    for (i = 0; i < MAX_STORED_ITEMS; i++) {
        if (pm64Item(pouch->storedItems[i])) {
            return 1;
        }
    }
    for (i = 0; i < MAX_BADGES; i++) {
        if (pm64Item(pouch->badges[i]) || pm64Item(pouch->equippedBadges[i])) {
            return 1;
        }
    }
    return 0;
}

int portPm64UnlinkedNotice(void) {
    static int sTold;
    if (sTold || gp == NULL || portPm64Linked() != PM64_NONE || seqGetSeq() != SEQ_GAME || gp->inBattle ||
        !marioChkCtrl() || !fileHasPm64()) {
        return 0;
    }
    sTold = 1;
    printf("[pm64] not linked: this file's Paper Mario 64 partners and items show as TTYD's\n");
    fflush(stdout);
    return 1;
}

int portPm64BossBrings(int f, int out[2]) {
    int all[2], i, n = 0;
    const int count = portPm64BossPartners(f, all);
    if (!portPm64JoinByBoss() || !portPm64PartnersActive() || sJoinHold) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        if (hostJoined(all[i]) && !portPm64PartnerAvailable(all[i])) {
            out[n++] = all[i];
        }
    }
    return n;
}

/* --- joining: each PM64 partner with its TTYD counterpart (kWho's host), told once ("Kooper joined too!") when
 * Mario is free again after the counterpart's own joining. A file where the counterpart joined before (an older
 * save, or the ROM linked mid-game) has them at once, told as it plays on. The told mark is GSW 2011's bit p
 * (Bow's, 2019's bit 0), written only while the partners are on (a file played without them stays the game's
 * own). "Paper Mario 64 partners from the start" marks them told quietly. */
#define NOTICES 9
static int sNoticeQ[NOTICES], sNoticeN;    /* to tell once Mario is free, in order */
static int sNoticeReady[NOTICES], sReadyN; /* for the overlay (portPm64JoinNotice) */
#define CALM_FRAMES 45  /* Mario free this long before a notice */
#define NOTICE_GAP 180  /* and this much more after the one before (the overlay shows each 3.5 s) */
static int sCalm;

void portPm64JoinFrame(void) {
    PouchData* pouch;
    int p, i;
    nameDump();
    {
        const int seq = seqGetSeq();
        if (seq == SEQ_TITLE || seq == SEQ_LOAD || seq == SEQ_GAME_OVER || seq == SEQ_LOGO) {
            /* (a file left: what it queued isn't for the next one) */
            sNoticeN = sReadyN = 0;
            sCalm = 0;
            return;
        }
    }
    portMemberFrame();
    if (gp == NULL || gp->inBattle || seqGetSeq() != SEQ_GAME || !portPm64PartnersActive() || sJoinHold ||
        (pouch = pouchGetPtr()) == NULL) {
        sCalm = sCalm > 0 ? 0 : sCalm; /* (a battle, a map change: calm again from its end) */
        return;
    }
    for (p = 1; p < PM64_PARTNER_COUNT; p++) {
        const int byBoss = portPm64JoinByBoss();
        if (portPm64PartnerMet(p) || !hostJoined(p) || (byBoss && !portPm64BossBeaten(kBossOf[p]))) {
            continue;
        }
        portPm64PartnerSetMet(p);
        printf("[pm64] %s joins with partner %d%s\n", kWho[p].english, kWho[p].host, byBoss ? ", its boss beaten" : "");
        fflush(stdout);
        /* (from the start: quietly, with the TTYD partner; a boss beaten for one is always told) */
        if ((byBoss || !setting("pm64_met_all")) && sNoticeN < NOTICES) {
            sNoticeQ[sNoticeN++] = p;
        }
    }
    /* told one by one at a calm moment: Mario free in the field for a moment (no scene, menu or text), and the
       one before gone by then (a late save with the partners just turned on can have several at once: each its own
       notice and sound, none added silently) */
    if (marioChkCtrl() && marioChkKey() && marioStGetSystemLevel() == 0 && !winCheck()) {
        if (sCalm < CALM_FRAMES) {
            sCalm++;
        }
        if (sNoticeN > 0 && sReadyN < NOTICES && sCalm >= CALM_FRAMES) {
            const int who = sNoticeQ[0];
            sCalm = -NOTICE_GAP; /* (the next after this one's few seconds) */
            portPm64SfxGreet(who); /* its own sound (port/include/port/pm64_sfx.h) */
            sNoticeReady[sReadyN++] = who;
            memmove(sNoticeQ, sNoticeQ + 1, sizeof(sNoticeQ[0]) * (size_t)(--sNoticeN));
            printf("[pm64] notice: %s joined too\n", kWho[who].english);
            fflush(stdout);
        }
    } else if (sCalm > 0) {
        sCalm = 0;
    }
}

int portPm64JoinNotice(void) {
    int p;
    if (sReadyN == 0) {
        return 0;
    }
    p = sNoticeReady[0];
    memmove(sNoticeReady, sNoticeReady + 1, sizeof(sNoticeReady[0]) * (size_t)(--sReadyN));
    return p;
}

int portPm64WheelChoice(int arg, int current) {
    const int p = arg - PM64_WHEEL_BASE;
    const PouchData* pouch = pouchGetPtr();
    int host;
    if (!portPm64PartnerAvailable(p) || pouch == NULL) {
        return -1;
    }
    host = kWho[p].host;
    if (!(pouch->partyData[host].flags & POUCH_PARTY_FLAG_JOINED)) {
        return -1; /* (Watt's time come, her slot not yet hers: never an unjoined partner out, nor its look changed) */
    }
    portLuigiPartnerWear(host, 0); /* (Luigi's partner in the place steps out for the PM64 partner) */
    portPm64PartnerWear(host, p);
    portLookHpSync(0); /* (his own HP in the pouch: port/look_hp.h) */
    printf("[pm64] %s in %d's place\n", kWho[p].english, host);
    fflush(stdout);
    return host != current ? host : -1;
}

/* the pair's look after host's current one: each PM64 partner met on it in turn, then the TTYD partner again */
int portPm64PairNext(int host) {
    int cur, p;
    if (host < 1 || host > 7 || !portPm64PartnersActive()) {
        return -1;
    }
    cur = portPm64PartnerOn(host);
    for (p = cur + 1; p < PM64_PARTNER_COUNT; p++) {
        if (kWho[p].host == host && portPm64PartnerAvailable(p)) {
            return p;
        }
    }
    if (cur != 0) {
        return 0;
    }
    return -1;
}

/* BattleChangeParty: the row's look put on its host (the wheel's path: the GSW the game keeps), the unit kind */
int portPm64BattleChangeKind(int partyKind) {
    const int look = PM64_BTL_LOOK_OF(partyKind), kind = PM64_BTL_KIND_OF(partyKind);
    const int friendId = PM64_BTL_LUIGI_OF(partyKind);
    int host;
    if (friendId > 0) {
        /* one of Luigi's partners' rows (port/superluigi.h): he is put on his place, as the wheel puts him out */
        const int m = friendId < PORT_SL_FRIENDS ? portMemberOfLuigi(friendId) : PORT_MEMBER_NONE;
        host = BattleTransPartyId((BattleUnitType)kind);
        if (m != PORT_MEMBER_NONE && portMemberEngine(m) == host && portMemberAvailable(m)) {
            portMemberWear(m);
            printf("[luigi] battle: %s in %d's place\n", portSlFriendName(friendId), host);
        } else {
            printf("[luigi] battle: friend %d can't go in %d's place\n", friendId, host);
        }
        fflush(stdout);
        return kind;
    }
    if (look == 0) {
        return kind;
    }
    host = BattleTransPartyId((BattleUnitType)kind);
    if (look == PM64_LOOK_TTYD) {
        portPartnerLookWear(host, 0); /* (no PM64 partner or Pixl in the place) */
        printf("[pm64] battle: partner %d themselves again\n", host);
    } else if (look > PM64_LOOK_PIXL && look < PM64_LOOK_TTYD &&
               portSpmPixlAvailable(portSpmPixlNthOn(host, look - PM64_LOOK_PIXL))) {
        /* a Super Paper Mario Pixl's row (port/spm.h): the partner's k-th Pixl in the place */
        const int which = portSpmPixlNthOn(host, look - PM64_LOOK_PIXL);
        portPartnerLookWear(host, PORT_LOOK_PIXL + which);
        printf("[pixl] battle: %s in %d's place\n", portSpmPixlName(which), host);
    } else if (look < PM64_PARTNER_COUNT && kWho[look].host == host && portPm64PartnerAvailable(look)) {
        portPm64PartnerWear(host, look);
        printf("[pm64] battle: %s in %d's place\n", kWho[look].english, host);
    }
    fflush(stdout);
    return kind;
}

/* --- the draw */

/* the partners' models (TTYD PartyId by file; Yoshi's colours are c_babyyoshi2 .. 7) */
static int hostOf(const char* file) {
    static const char* const kModel[8] = {NULL, "c_pkr", "c_pnk", "c_bomt_n", NULL, "c_windy", "c_vivian", "c_tyutyu"};
    int p;
    if (!strncmp(file, "c_babyyoshi", 11) && (file[11] == '\0' || (file[11] >= '2' && file[11] <= '7' && file[12] == '\0'))) {
        return 4;
    }
    for (p = 1; p < 8; p++) {
        if (kModel[p] != NULL && !strcmp(file, kModel[p])) {
            return p;
        }
    }
    return 0;
}

/* a TTYD animation's move (the letter after the model's prefix: PKR_W_1 -> W)
 * as the PM64 sprite's: per partner, field then battle, the animation for
 * standing, walking, running, jumping, falling, talking, hurt, glad and the
 * partner's own move */
enum { A_IDLE, A_WALK, A_RUN, A_JUMP, A_FALL, A_TALK, A_HURT, A_GLAD, A_MOVE, A_COUNT };
static const signed char kAnims[PM64_PARTNER_COUNT][2][A_COUNT] = {
    {{0}, {0}},
    {{1, 2, 3, 4, 5, 8, 7, 9, 6}, {1, 2, 3, 4, 5, 15, 10, 17, 6}},          /* Goombario: Headbonk */
    {{3, 4, 5, 6, 7, 13, 12, 16, 9}, {4, 5, 6, 7, 8, 20, 17, 22, 12}},      /* Kooper: the shell spinning */
    {{3, 5, 7, 9, 10, 14, 13, 15, 16}, {4, 6, 8, 10, 11, 23, 18, 25, 16}},  /* Bombette: about to blow, Body Slam */
    {{1, 2, 3, 8, 1, 6, 5, 7, 9}, {1, 2, 3, 20, 5, 18, 14, 19, 21}},        /* Parakarry: carrying */
    {{1, 2, 3, 3, 1, 4, 7, 6, 5}, {1, 2, 3, 3, 1, 4, 12, 8, 6}},            /* Watt: straining, charged (17 is the bolts alone) */
    {{1, 2, 3, 12, 11, 4, 8, 6, 10}, {1, 2, 3, 5, 6, 1, 13, 17, 10}},       /* Sushie: the ride, Squirt */
    {{1, 5, 7, 7, 7, 9, 4, 13, 6}, {1, 2, 3, 3, 3, 1, 10, 7, 18}},          /* Lakilester: straining, a spiny thrown */
    {{1, 2, 3, 1, 1, 4, 12, 11, 2}, {2, 2, 3, 3, 3, 4, 21, 17, 12}},        /* Bow: floating (Outta Sight: Walk, as PM64) */
};

static int moveOf(const char* anim) {
    const char* u = anim != NULL ? strchr(anim, '_') : NULL;
    /* (Bobbery's poses have no model prefix: "A_3", "R_2": the letter before the underscore) */
    const char c = u != NULL ? (u - anim == 1 ? anim[0] : u[1]) : anim != NULL ? anim[0] : 'S';
    switch (c) {
    case 'W':
        return A_WALK;
    case 'R':
        return A_RUN;
    case 'J':
        return A_JUMP;
    case 'F':
    case 'K':
        return A_FALL;
    case 'T':
        return A_TALK;
    case 'D':
        return A_HURT;
    case 'Y':
    case 'H':
        return A_GLAD;
    case 'A':
        return A_MOVE;
    default:
        return A_IDLE;
    }
}

/* A field pose of the host's own table (data/party_data.c's partyPoseTbl: the follow's poses) by its column, not its
 * letter: the low-HP stand D_2 (column 12) is standing, not hurt (PM64's partners have no HP in the field: as the
 * letter, every PM64 partner played its hurt row standing about while its host had 5 HP or less), and Ms. Mowz's
 * low-HP walk and run (R_2 in the walk's column, W_2 in the run's) are a walk and a run. Any other pose (a move's,
 * a scene's) by its letter. */
static int fieldMoveOf(int p, const char* anim) {
    static const signed char kColumn[15] = {A_IDLE, A_IDLE, A_WALK, A_RUN,  A_JUMP, A_FALL, A_IDLE, A_TALK,
                                            A_HURT, A_HURT, A_IDLE, A_IDLE, A_IDLE, A_WALK, A_RUN};
    const int host = p > 0 && p < PM64_PARTNER_COUNT ? kWho[p].host : 0;
    int c;
    if (anim != NULL && host > 0 && host < 8) {
        for (c = 0; c < 15; c++) {
            if (partyPoseTbl[host][c] != NULL && strcmp(partyPoseTbl[host][c], anim) == 0) {
                return kColumn[c];
            }
        }
    }
    return moveOf(anim);
}

int portPm64FieldAnim(int p, const char* anim, int* cls) {
    const int c = fieldMoveOf(p, anim);
    if (cls != NULL) {
        *cls = c;
    }
    return p > 0 && p < PM64_PARTNER_COUNT ? kAnims[p][0][c] : -1;
}

/* --- battle: each host pose as the PM64 battle sprite's own animation
 *
 * The letter class above can't tell apart what shares a letter (a host's D_2 low HP from D_1 hurt and D_3
 * knocked out, Koops' K_1 shell from a kiss, H_1 flipped from glad, Goombella's 2A_* Tattle), so in battle each
 * partner has its rows for every state (B_*), and the host poses its moves use are named one by one
 * (kBattlePose). Rows are the battle sprite's animations, as PM64's battle code plays them. */
enum {
    B_IDLE, B_WALK, B_RUN, B_JUMP, B_FALL, B_TALK, B_HURT, B_GLAD, B_MOVE, /* (A_* order) */
    B_LOW,      /* D_2: low HP, poison, an escape's end: PM64's partners have no HP, so standing */
    B_KO,       /* D_3 at 0 HP: knocked down */
    B_STILL,    /* D_4 / D_5: stopped, frozen: the still frame */
    B_SLEEP,    /* N_* */
    B_DIZZY,    /* X_* */
    B_GUARD,    /* G_*: bracing */
    B_APPEAL,   /* O_* */
    B_ITEM,     /* I_* */
    B_BURNHURT, /* a fire hit (the host's part blackened): the dark hurt row */
    B_BURNT,    /* after it: the dark standing row */
    B_VICTORY,  /* Y_* once the battle is won */
    B_COUNT
};
static const signed char kBattleRows[PM64_PARTNER_COUNT][B_COUNT] = {
    {0},
    /*        idl wlk run jmp fal tlk hrt gld mov low ko stl slp dzy grd apl itm bhr brn win */
    /* Goombario */ {2, 2, 3, 4, 5, 15, 10, 17, 6, 2, 20, 0, 19, 2, 14, 16, 17, 11, 12, 16},
    /* Kooper */ {5, 5, 6, 7, 8, 20, 17, 22, 12, 5, 28, 0, 27, 5, 16, 22, 22, 18, 19, 22},
    /* Bombette */ {6, 6, 8, 10, 11, 23, 18, 24, 16, 6, 30, 0, 29, 6, 22, 24, 25, 19, 20, 24},
    /* Parakarry */ {2, 2, 3, 20, 5, 18, 13, 19, 21, 2, 25, 0, 24, 2, 12, 19, 19, 15, 16, 19},
    /* Watt */ {2, 2, 3, 2, 2, 4, 12, 8, 6, 2, 15, 0, 10, 2, 19, 8, 8, 13, 14, 8},
    /* Sushie */ {2, 2, 3, 5, 6, 17, 13, 17, 10, 2, 16, 0, 19, 2, 20, 17, 17, 14, 15, 17},
    /* Lakilester */ {2, 2, 3, 2, 2, 2, 10, 7, 18, 2, 8, 0, 2, 2, 26, 7, 7, 12, 13, 7},
    /* Bow */ {2, 2, 3, 3, 3, 4, 21, 17, 12, 2, 26, 0, 19, 2, 27, 17, 17, 22, 23, 17},
};
/* (2026-11-14, checked against the PM64 decomp, src/battle/partner/<name>.c and the battle sprites' animation lists
 * (tools/splat_ext/npc_sprite_names.yaml): standing, low HP and dizzy are N(DefaultAnims)' STATUS_KEY_NORMAL, its
 * Walk (Idle is only what a script sets for a moment); KO is STATUS_KEY_KO's Injured; sleep STATUS_KEY_SLEEP's (Walk
 * for Lakilester, who has none); guard what EVS_HandleEvent's EVENT_BLOCK plays (Block; Kooper LowerShell,
 * Parakarry OrientShell); hurt its EVENT_HIT's (Parakarry HurtStill); burnt its BurnHurt / BurnStill; glad and
 * victory EVS_Celebrate's (Goombario's and Bombette's CelebrateLoop first); run ReturnHome's Run. Talk: the
 * sprite's Talk, else (Lakilester) standing.) */

/* the host poses of the moves (the name after the model's prefix; Bobbery's have none), per partner */
enum { K_NONE = -1, K_KOOPER_SHELL = -2, K_ASCEND = -3 };
static const struct {
    unsigned char p;
    const char* pose;
    signed char anim; /* or K_*: worked out as it plays */
} kBattlePose[] = {
    /* Goombario: the headbonk's crouch, the bonk at each strike (K_ASCEND: rising 4, coming down 6 onto the
       enemy, 5 dropping back), the spin of an avoided counter, Tattle's look and telling */
    {PM64_PARTNER_GOOMBARIO, "A_2B", 9},
    {PM64_PARTNER_GOOMBARIO, "J_1A", K_ASCEND},
    {PM64_PARTNER_GOOMBARIO, "J_1B", K_ASCEND},
    {PM64_PARTNER_GOOMBARIO, "A_1", 6},
    {PM64_PARTNER_GOOMBARIO, "2A_1", 18},
    {PM64_PARTNER_GOOMBARIO, "2A_2", 18},
    {PM64_PARTNER_GOOMBARIO, "2A_3", 18},
    {PM64_PARTNER_GOOMBARIO, "2A_4", 15},
    {PM64_PARTNER_GOOMBARIO, "2A_5", 15},
    /* Kooper: into the shell and out of it (which, by what was before), spinning, flipped, the stylish pops */
    {PM64_PARTNER_KOOPER, "A_1", 12},
    {PM64_PARTNER_KOOPER, "K_1", K_KOOPER_SHELL},
    {PM64_PARTNER_KOOPER, "K_2", K_KOOPER_SHELL},
    {PM64_PARTNER_KOOPER, "H_1", 25},
    {PM64_PARTNER_KOOPER, "N_2", 3},
    {PM64_PARTNER_KOOPER, "E_1", 15},
    {PM64_PARTNER_KOOPER, "E_2", 13},
    {PM64_PARTNER_KOOPER, "E_3", 21},
    /* Bombette: walking up with the fuse lit, the glow before the blast, thrown up by it, the heap after a
       fizzle, the throws */
    {PM64_PARTNER_BOMBETTE, "R_2", 7},
    {PM64_PARTNER_BOMBETTE, "A_3", 26},
    {PM64_PARTNER_BOMBETTE, "J_1A", 11},
    {PM64_PARTNER_BOMBETTE, "J_1B", 10},
    {PM64_PARTNER_BOMBETTE, "F_1", 30},
    {PM64_PARTNER_BOMBETTE, "A_4A", 14},
    {PM64_PARTNER_BOMBETTE, "A_4B", 16},
    {PM64_PARTNER_BOMBETTE, "R_3", 11},
    /* Parakarry on Yoshi: the climb, the dive, carrying, the shell */
    {PM64_PARTNER_PARAKARRY, "J_1A", 20},
    {PM64_PARTNER_PARAKARRY, "J_1B", 5},
    {PM64_PARTNER_PARAKARRY, "R_5", 4},
    {PM64_PARTNER_PARAKARRY, "A_1", 6},
    {PM64_PARTNER_PARAKARRY, "A_3", 4},
    {PM64_PARTNER_PARAKARRY, "A_2", 21},
    {PM64_PARTNER_PARAKARRY, "A_4", 4},
    {PM64_PARTNER_PARAKARRY, "A_5", 1},
    {PM64_PARTNER_PARAKARRY, "A_6", 22},
    {PM64_PARTNER_PARAKARRY, "A_7", 22},
    {PM64_PARTNER_PARAKARRY, "A_8", 7},
    {PM64_PARTNER_PARAKARRY, "A_12", 8},
    {PM64_PARTNER_PARAKARRY, "A_10", 4},
    {PM64_PARTNER_PARAKARRY, "A_11", 4},
    {PM64_PARTNER_PARAKARRY, "F_1", 1},
    /* Lakilester on Flurrie: his four moves are the port's scripts (they set his rows); her own move poses, should
       anything else play them: the throw for Body Slam and Lip Lock, the cloud blowing for Gale Force, the cloud
       hiding for Dodgy Fog */
    {PM64_PARTNER_LAKILESTER, "A1_1", 18},
    {PM64_PARTNER_LAKILESTER, "A1_2", 18},
    {PM64_PARTNER_LAKILESTER, "A2_1", 22},
    {PM64_PARTNER_LAKILESTER, "A2_2", 22},
    {PM64_PARTNER_LAKILESTER, "A2_3", 22},
    {PM64_PARTNER_LAKILESTER, "A3_1", 18},
    {PM64_PARTNER_LAKILESTER, "A3_2", 18},
    {PM64_PARTNER_LAKILESTER, "A3_3", 18},
    {PM64_PARTNER_LAKILESTER, "A4_2", 24},
    {PM64_PARTNER_LAKILESTER, "A4_3", 24},
    /* Watt on Ms. Mowz: charging, the burst, pleased, let down, the spins */
    {PM64_PARTNER_WATT, "A1_1", 6},
    {PM64_PARTNER_WATT, "A1_2", 7},
    {PM64_PARTNER_WATT, "A1_3", 8},
    {PM64_PARTNER_WATT, "A2_4", 12},
    {PM64_PARTNER_WATT, "I_1", 6},
    {PM64_PARTNER_WATT, "A4_1", 6},
    {PM64_PARTNER_WATT, "A3_1", 6},
    {PM64_PARTNER_WATT, "A3_2", 6},
    {PM64_PARTNER_WATT, "A3_3", 6},
    {PM64_PARTNER_WATT, "B_1", 1},
    {PM64_PARTNER_WATT, "K_1", 1},
    {PM64_PARTNER_WATT, "O_3", 8},
    /* Sushie on Vivian: the breath and the squirt, the call */
    {PM64_PARTNER_SUSHIE, "A1_1", 9},
    {PM64_PARTNER_SUSHIE, "A1_2", 10},
    {PM64_PARTNER_SUSHIE, "A2_1", 2},
    {PM64_PARTNER_SUSHIE, "A2_2", 12},
    {PM64_PARTNER_SUSHIE, "A2_3", 12},
    {PM64_PARTNER_SUSHIE, "A3_1", 12},
};

/* a won battle's end (btlseqEnd's result 1): a partner standing or cheering then plays its win row through the
 * results, not only while its host's short Y_1 reaction lasts (64 frames; none at all without Star Points) */
static int battleWonEnd(BattleWork* wp) {
    return wp != NULL && BattleGetSeq(wp, SEQ_END) != 0 && wp->fbatInfo != NULL &&
           BattleInformationGetResult(wp->fbatInfo) == 1;
}
static int winClass(BattleWork* wp, int cls) {
    if (cls == B_GLAD && wp != NULL && BattleGetSeq(wp, SEQ_END) != 0) {
        return B_VICTORY;
    }
    return (cls == B_IDLE || cls == B_LOW) && battleWonEnd(wp) ? B_VICTORY : cls;
}

/* a battle pose's state class by its letter (rest: the name after the prefix) */
static int battleRowClass(char c, const char* rest) {
    switch (c) {
    case 'W':
        return B_WALK;
    case 'R':
        return B_RUN;
    case 'J':
        return B_JUMP;
    case 'F':
    case 'K':
        return B_FALL;
    case 'T':
        return B_TALK;
    case 'D':
        return rest[1] == '_' && rest[2] == '2'                      ? B_LOW
               : rest[1] == '_' && rest[2] == '3'                    ? B_KO
               : rest[1] == '_' && (rest[2] == '4' || rest[2] == '5') ? B_STILL
                                                                      : B_HURT;
    case 'Y':
    case 'H':
        return B_GLAD;
    case 'A':
        return B_MOVE;
    case 'N':
        return B_SLEEP;
    case 'X':
        return B_DIZZY;
    case 'G':
        return B_GUARD;
    case 'O':
        return B_APPEAL;
    case 'I':
        return B_ITEM;
    default:
        return B_IDLE;
    }
}

/* a port script's own row for a unit (pm64SetAnim): the anim, and an overlay row drawn over it (-1 none) */
static struct {
    const BattleUnit* unit;
    signed char anim, overlay;
    float ox, oy, oz; /* the overlay's place from the unit's (a thrown thing in flight) */
    int owner;        /* the event the row belongs to (pm64Owner): it is dropped once that event is gone */
} sForced[4];

/* a pose drawn as a PM64 partner, each with its animation playing */
#define PLAYS 16 /* (the field partner, the Party tab's, the battle's) */
static struct {
    int pose1; /* the pose + 1 (its key, portAnimPoseKey: the second screen's menu's poses apart from the game's) */
    int sprite;
    int anim;
    unsigned gen;
    unsigned frame; /* gp->retraceCount it was stepped at */
    float clock;    /* the row's frames played since it began (the per-part poses' clock: whole frames) */
    int loopFrames; /* (the TTYD look: the looping row's length, playOfLoop's; 0 none) */
    float evAt;     /* (the poses' events: the clock they were logged to) */
    float rate;     /* sprite frames a retrace this frame (kTtydLoopRate: the TTYD look's loops; else 1) */
    Pm64Anim a;
    /* battle */
    char name[24];      /* the host pose it last drew */
    int restart;        /* a new host pose: one-shot rows start again */
    unsigned since;     /* gp->retraceCount the host pose began */
    float lastX, lastY; /* the unit's place last frame */
    float lastZ;
    unsigned movAt;     /* gp->retraceCount moving was found at (its first draw that frame) */
    int moving;         /* the unit moved since the frame before (strideRate: a walk or run row on the spot is not) */
    float lastRot;      /* its script's Y rotation last frame */
    unsigned rotStill;  /* frames that has stayed put */
    float faceSpin;     /* the facing that rotation gave while it stood still */
    int overlay;        /* the overlay row playing, -1 none */
    unsigned overFrame; /* gp->retraceCount the field's overlay (Watt's sparks) was stepped at */
    int sgTimer;        /* Superguard PB_SGUARD hold frames */
    unsigned sgFrame;   /* last gp->retraceCount sgTimer was stepped */
    int winSaid;        /* (tests) the partner + 1 whose win row was logged this battle end; 0 none */
    int koP;            /* the partner the knocked-down record below is of */
    int koWas;          /* it was down (D_3 at 0 HP, or revived still on D_3) at its last draw: 1 yes, 0 no, -1 not seen yet */
    int koAnim;         /* the community fall/get-up row playing: 0 none, 1 PB_FALL (or PB_DOWN), 2 PB_GETUP */
    unsigned koSince;   /* gp->retraceCount that row began */
    const char* lookRow; /* the TTYD-look PB_ row last told (ttydLookOverride), NULL none */
    Pm64Anim over;
    Pm64Face face; /* Cool Mode's glasses on it (portPm64AnimFace) */
} sPlay[PLAYS];

/* The sticker made of a picture on a canvas (straight RGBA8, cw wide; its rows 0..uh the part shown, its columns
 * hx0..hx1 the part framed): that part fitted box texels across its larger side in an n x n square (centred; hud:
 * low and to the left, as the HUD's faces sit, the HP heart over the top right), smoothly resampled (filtered, as
 * the game's own icons are, not the sprite's hard pixels), mirrored when mirror (as the field draws the PM64
 * sprites), with TTYD's sticker edge round it: a white band and a thin grey line outside that, both soft, over a soft
 * shadow down and to the right, their widths times k; the colours a touch lighter, as the game's printed-paper icons.
 * Into out4 (straight RGBA: colour 0..255, alpha 0..1, top row first). 0: no memory for it. */
static int stickerOf(const uint8_t* canvas, int cw, int uh, int hx0, int hx1, int mirror, int hud, int n, float box,
                     float k, float* out4) {
    enum { SUB = 4 };
    const int reach = (int)ceilf((float)FACE_OUTLINE * k), off = (int)(2.0f * k + 0.5f), blur = (int)(2.0f * k + 0.5f);
    const float scale = box / (float)(hx1 - hx0 > uh ? hx1 - hx0 : uh);
    const float left = ((float)n - (float)(hx1 - hx0) * scale) * 0.5f - (hud ? 4.0f : 0.0f) -
                       (mirror ? (float)(cw - hx1) : (float)hx0) * scale;
    const float top = ((float)n - (float)uh * scale) * 0.5f + (hud ? 5.0f : 0.0f);
    float* face = (float*)calloc((size_t)n * n * 4, sizeof(float)); /* premultiplied */
    float* edge = (float*)malloc((size_t)n * n * sizeof(float));
    float* shadow = (float*)malloc((size_t)n * n * sizeof(float));
    int ox, oy;
    if (face == NULL || edge == NULL || shadow == NULL) {
        free(face);
        free(edge);
        free(shadow);
        return 0;
    }
    for (oy = 0; oy < n; oy++) {
        for (ox = 0; ox < n; ox++) {
            float acc[4] = {0.0f, 0.0f, 0.0f, 0.0f};
            int sx, sy, c;
            for (sy = 0; sy < SUB; sy++) {
                for (sx = 0; sx < SUB; sx++) {
                    /* bilinear on the canvas at this sub-sample, premultiplied */
                    const float u = ((float)ox + ((float)sx + 0.5f) / SUB - left) / scale;
                    const float fx = mirror ? (float)cw - u - 0.5f : u - 0.5f;
                    const float fy = ((float)oy + ((float)sy + 0.5f) / SUB - top) / scale - 0.5f;
                    const int ix = (int)floorf(fx), iy = (int)floorf(fy);
                    const float tx = fx - (float)ix, ty = fy - (float)iy;
                    int dx, dy;
                    for (dy = 0; dy < 2; dy++) {
                        for (dx = 0; dx < 2; dx++) {
                            const int cx = ix + dx, cy = iy + dy;
                            const float wgt = (dx ? tx : 1.0f - tx) * (dy ? ty : 1.0f - ty);
                            const uint8_t* px;
                            float al;
                            if (cx < 0 || cy < 0 || cx >= cw || cy >= uh) {
                                continue;
                            }
                            px = canvas + ((size_t)cy * cw + cx) * 4;
                            al = (float)px[3] / 255.0f * wgt;
                            acc[0] += (float)px[0] * al;
                            acc[1] += (float)px[1] * al;
                            acc[2] += (float)px[2] * al;
                            acc[3] += al;
                        }
                    }
                }
            }
            for (c = 0; c < 4; c++) {
                face[((size_t)oy * n + ox) * 4 + c] = acc[c] / (float)(SUB * SUB);
            }
        }
    }
    for (oy = 0; oy < n; oy++) {
        for (ox = 0; ox < n; ox++) {
            float d2 = 1e9f;
            int dx, dy;
            for (dy = -reach; dy <= reach; dy++) {
                for (dx = -reach; dx <= reach; dx++) {
                    const int x = ox + dx, y = oy + dy;
                    if (x < 0 || y < 0 || x >= n || y >= n || face[((size_t)y * n + x) * 4 + 3] < 0.5f) {
                        continue;
                    }
                    if ((float)(dx * dx + dy * dy) < d2) {
                        d2 = (float)(dx * dx + dy * dy);
                    }
                }
            }
            edge[oy * n + ox] = sqrtf(d2);
        }
    }
    for (oy = 0; oy < n; oy++) {
        for (ox = 0; ox < n; ox++) {
            /* the shadow: the edged shape's coverage, blurred, off texels down and right */
            float sum = 0.0f;
            int dx, dy;
            for (dy = -blur; dy <= blur; dy++) {
                for (dx = -blur; dx <= blur; dx++) {
                    const int x = ox + dx - off, y = oy + dy - off;
                    if (x >= 0 && y >= 0 && x < n && y < n) {
                        const float d = edge[y * n + x];
                        sum += d <= 3.4f * k ? 1.0f : d >= 4.4f * k ? 0.0f : (4.4f * k - d) / k;
                    }
                }
            }
            shadow[oy * n + ox] = 0.30f * sum / (float)((2 * blur + 1) * (2 * blur + 1));
        }
    }
    for (oy = 0; oy < n; oy++) {
        for (ox = 0; ox < n; ox++) {
            const float* f = face + ((size_t)oy * n + ox) * 4;
            float* o = out4 + ((size_t)oy * n + ox) * 4;
            const float d = edge[oy * n + ox];
            /* the band: white to 2.2 texels, grey to 3.4, soft to 4.4 (times k) */
            const float white = d <= 2.2f * k ? 1.0f : d >= 2.8f * k ? 0.0f : (2.8f * k - d) / (0.6f * k);
            const float bandA = d <= 3.4f * k ? 1.0f : d >= 4.4f * k ? 0.0f : (4.4f * k - d) / k;
            const float band = 96.0f + 159.0f * white;
            const float sh = shadow[oy * n + ox];
            float r, g, b, al;
            /* the shadow, the band over it, the face over that (premultiplied "over") */
            r = 40.0f * sh;
            g = 30.0f * sh;
            b = 30.0f * sh;
            al = sh;
            r = band * bandA + r * (1.0f - bandA);
            g = band * bandA + g * (1.0f - bandA);
            b = band * bandA + b * (1.0f - bandA);
            al = bandA + al * (1.0f - bandA);
            r = (f[0] * 0.94f + 255.0f * 0.06f * f[3]) + r * (1.0f - f[3]);
            g = (f[1] * 0.94f + 255.0f * 0.06f * f[3]) + g * (1.0f - f[3]);
            b = (f[2] * 0.94f + 255.0f * 0.06f * f[3]) + b * (1.0f - f[3]);
            al = f[3] + al * (1.0f - f[3]);
            o[3] = al;
            o[0] = al > 0.001f ? r / al : 0.0f;
            o[1] = al > 0.001f ? g / al : 0.0f;
            o[2] = al > 0.001f ? b / al : 0.0f;
        }
    }
    free(face);
    free(edge);
    free(shadow);
    return 1;
}

/* p's face: the first frame of his sprite row `row` (its parts at their places, the later ones in front), the top
 * square of it (the whole of one wider than tall, centred), mirrored as the field draws the sprites, made a sticker
 * (stickerOf: n square, the head box texels across, the edge's widths times k) into out4. 0: none. */
/* (head: the idle row's first frame's height, when it is a tall one: another row of his (the glad one) framed as that one
   is, his head the same height from its top, so his smile is a face as his face is, not his whole leap; 0 his own) */
static int faceSticker(int p, int row, int hud, int n, float box, float k, float* out4, int head) {
    enum { CANVAS = 192 };
    static uint8_t canvas[CANVAS * CANVAS * 4], pixels[CANVAS * CANVAS * 4];
    static Pm64Anim a;
    const Pm64Sprite* s = portPm64NpcSprite(kWho[p].sprite);
    int i, x0 = 1 << 20, x1 = -(1 << 20), y0 = 1 << 20, y1 = -(1 << 20), cw, ch, uh, hx0, hx1;
    if (s == NULL || row < 0) {
        return 0;
    }
    portPm64AnimStart(&a, s, row);
    for (i = 0; i < a.count; i++) {
        int w, h, l, bottom;
        if (a.part[i].raster < 0 || !portPm64SpriteRaster(s, a.part[i].raster, &w, &h, NULL) || w <= 0 || h <= 0) {
            continue;
        }
        l = (int)floorf(a.part[i].x) - w / 2;
        bottom = (int)floorf(a.part[i].y);
        x0 = l < x0 ? l : x0;
        x1 = l + w > x1 ? l + w : x1;
        y0 = bottom < y0 ? bottom : y0;
        y1 = bottom + h > y1 ? bottom + h : y1;
    }
    cw = x1 - x0;
    ch = y1 - y0;
    if (cw <= 0 || ch <= 0 || cw > CANVAS || ch > CANVAS) {
        return 0;
    }
    memset(canvas, 0, (size_t)cw * ch * 4);
    for (i = 0; i < a.count; i++) {
        int w, h, l, t, x, y;
        if (a.part[i].raster < 0 || !portPm64SpriteRaster(s, a.part[i].raster, &w, &h, NULL) || w <= 0 || h <= 0 ||
            w * h > CANVAS * CANVAS || !portPm64SpriteRGBA(s, a.part[i].raster, a.part[i].palette, pixels)) {
            continue;
        }
        l = (int)floorf(a.part[i].x) - w / 2 - x0;
        t = y1 - ((int)floorf(a.part[i].y) + h); /* (the canvas top down; a raster's first row is its top) */
        for (y = 0; y < h; y++) {
            for (x = 0; x < w; x++) {
                const uint8_t* px = pixels + ((size_t)y * w + x) * 4;
                if (px[3] != 0) {
                    memcpy(canvas + ((size_t)(t + y) * cw + l + x) * 4, px, 4);
                }
            }
        }
    }
    /* The head, framed as TTYD's partner icons frame theirs: a round partner (Goombario, Bombette, Watt)
       whole, a tall one from the top down to a little past a square */
    uh = ch * 86 / 100; /* (a round one's feet below the icon's edge, as Goombella's chin) */
    hx0 = 0;
    hx1 = cw;
    if (ch > cw * 5 / 4 || head > 0) {
        /* a tall one (Kooper, Parakarry, Lakilester): his head, the top half, as wide as it is there */
        int x, y;
        uh = head > 0 ? (head / 2 < ch ? head / 2 : ch) : ch / 2;
        hx0 = cw;
        hx1 = 0;
        for (y = 0; y < uh; y++) {
            for (x = 0; x < cw; x++) {
                if (canvas[((size_t)y * cw + x) * 4 + 3] != 0) {
                    hx0 = x < hx0 ? x : hx0;
                    hx1 = x + 1 > hx1 ? x + 1 : hx1;
                }
            }
        }
        if (hx1 <= hx0) {
            hx0 = 0;
            hx1 = cw;
        }
    }
    return stickerOf(canvas, cw, uh, hx0, hx1, 1, hud, n, box, k, out4);
}

/* p's face (his idle frame as it starts) FACE_MAX square with TTYD's sticker edge, the head the size of Mario's head
 * beside it, into sFaceRGBA (straight RGBA, 0..255, top row first). hud: placed as the HUD's faces sit (low and to
 * the left, the HP heart over the top right), else centred. 0: none. */
static float sFaceRGBA[FACE_MAX * FACE_MAX * 4];
static int faceRGBA(int p, int hud) {
    enum { BOX = 40 /* the head's size in the icon: as TTYD's partners' (Koops' as Mario's) */ };
    if (!faceSticker(p, kAnims[p][0][A_IDLE], hud, FACE_MAX, (float)BOX, 1.0f, sFaceRGBA, 0)) {
        return 0;
    }
    if (hud) {
        heartUnder(sFaceRGBA); /* the HUD's only (the launcher's cast shows the face alone) */
    }
    return 1;
}

/* p's idle row's first frame's height in sprite pixels when it is a tall one (faceSticker's head), else 0 */
static int idleTall(int p) {
    static Pm64Anim a;
    const Pm64Sprite* s = portPm64NpcSprite(kWho[p].sprite);
    int i, x0 = 1 << 20, x1 = -(1 << 20), y0 = 1 << 20, y1 = -(1 << 20);
    if (s == NULL) {
        return 0;
    }
    portPm64AnimStart(&a, s, kAnims[p][0][A_IDLE]);
    for (i = 0; i < a.count; i++) {
        int w, h, l, bottom;
        if (a.part[i].raster < 0 || !portPm64SpriteRaster(s, a.part[i].raster, &w, &h, NULL) || w <= 0 || h <= 0) {
            continue;
        }
        l = (int)floorf(a.part[i].x) - w / 2;
        bottom = (int)floorf(a.part[i].y);
        x0 = l < x0 ? l : x0;
        x1 = l + w > x1 ? l + w : x1;
        y0 = bottom < y0 ? bottom : y0;
        y1 = bottom + h > y1 ? bottom + h : y1;
    }
    return x1 > x0 && y1 - y0 > (x1 - x0) * 5 / 4 ? y1 - y0 : 0;
}

/* a sticker (straight RGBA, alpha 0..1) as straight RGBA8 bytes */
static void stickerBytes(const float* f, int n, unsigned char* rgba) {
    size_t i;
    for (i = 0; i < (size_t)n * n * 4; i++) {
        const float v = (i & 3) == 3 ? f[i] * 255.0f : f[i];
        rgba[i] = (unsigned char)(v < 0.0f ? 0.0f : v > 255.0f ? 255.0f : v + 0.5f);
    }
}

/* the remake partner ring's stickers (port/include/port/pm64.h): a thicker edge (half again the HUD's, for the size)
   and the head about two thirds of the square, as the remake's own faces fill theirs */
#define STICKER_EDGE(size) ((float)(size) * 1.5f / 64.0f)
#define STICKER_BOX(size) ((float)(size) * 0.64f)

int portPm64StickerFace(int p, int glad, int size, unsigned char* rgba) {
    float* f;
    int ok;
    if (p <= 0 || p >= PM64_PARTNER_COUNT || size < 16 || size > 256 || rgba == NULL || gp == NULL ||
        portPm64Linked() == PM64_NONE) {
        return 0;
    }
    if ((f = (float*)malloc((size_t)size * size * 4 * sizeof(float))) == NULL) {
        return 0;
    }
    ok = faceSticker(p, kAnims[p][0][glad ? A_GLAD : A_IDLE], 0, size, STICKER_BOX(size), STICKER_EDGE(size), f,
                     glad ? idleTall(p) : 0);
    if (ok) {
        stickerBytes(f, size, rgba);
    }
    free(f);
    return ok;
}

int portStickerFromPicture(const unsigned char* src, int w, int h, int size, unsigned char* rgba) {
    float* f;
    int ok;
    if (src == NULL || rgba == NULL || w <= 0 || h <= 0 || w > 512 || h > 512 || size < 16 || size > 256 ||
        (f = (float*)malloc((size_t)size * size * 4 * sizeof(float))) == NULL) {
        return 0;
    }
    ok = stickerOf(src, w, h, 0, w, 0, 0, size, STICKER_BOX(size), STICKER_EDGE(size), f);
    if (ok) {
        stickerBytes(f, size, rgba);
    }
    free(f);
    return ok;
}

int portStickerFromPictureFill(const unsigned char* src, int w, int h, int size, float fill, unsigned char* rgba) {
    float* f;
    int ok;
    if (src == NULL || rgba == NULL || w <= 0 || h <= 0 || w > 512 || h > 512 || size < 16 || size > 256 ||
        fill <= 0.0f || fill > 1.0f || (f = (float*)malloc((size_t)size * size * 4 * sizeof(float))) == NULL) {
        return 0;
    }
    /* (the edge as thin as fill leaves room for: a band, a line and a shadow round the picture) */
    ok = stickerOf(src, w, h, 0, w, 0, 0, size, (float)size * fill,
                   (float)size * (1.0f - fill) * 0.5f / (float)(FACE_OUTLINE + 4), f);
    if (ok) {
        stickerBytes(f, size, rgba);
    }
    free(f);
    return ok;
}

/* p's face for the HUD (faceRGBA's, placed as the HUD's) as GX RGBA8: FACE_MAX, or 0: none */
/* sFaceRGBA as a GX RGBA8 texture (FACE_MAX square, 4x4 tiles: AR then GB) */
static void tileFace(uint8_t* out) {
    int ox, oy;
    memset(out, 0, (size_t)FACE_MAX * FACE_MAX * 4);
    for (oy = 0; oy < FACE_MAX; oy++) {
        for (ox = 0; ox < FACE_MAX; ox++) {
            const int k = (oy & 3) * 4 + (ox & 3);
            uint8_t* tile = out + ((size_t)(oy >> 2) * (FACE_MAX / 4) + (ox >> 2)) * 64;
            const float* px = sFaceRGBA + ((size_t)oy * FACE_MAX + ox) * 4;
            uint8_t v[4];
            int c;
            for (c = 0; c < 4; c++) {
                const float f = c == 3 ? px[3] * 255.0f : px[c];
                v[c] = (uint8_t)(f < 0.0f ? 0.0f : f > 255.0f ? 255.0f : f + 0.5f);
            }
            tile[k * 2] = v[3];
            tile[k * 2 + 1] = v[0];
            tile[32 + k * 2] = v[1];
            tile[32 + k * 2 + 1] = v[2];
        }
    }
}

static int buildFace(int p) {
    if (!faceRGBA(p, 1)) {
        return 0;
    }
    tileFace(sFace[p]);
    return FACE_MAX;
}

/* The players 2-4 cards' Character strip (player_menu_pc.c): p's face centred, without the HUD's heart */
static unsigned char sMenuFace[PM64_PARTNER_COUNT][FACE_MAX * FACE_MAX * 4];
static unsigned sMenuFaceGen[PM64_PARTNER_COUNT];
static int sMenuFaceOk[PM64_PARTNER_COUNT];

const void* portPm64MenuFace(int p, int* size) {
    if (p <= 0 || p >= PM64_PARTNER_COUNT || gp == NULL || portPm64Linked() == PM64_NONE) {
        return NULL;
    }
    if (sMenuFaceGen[p] != portPm64Generation() + 1) {
        sMenuFaceOk[p] = faceRGBA(p, 0);
        if (sMenuFaceOk[p]) {
            tileFace(sMenuFace[p]);
        }
        sMenuFaceGen[p] = portPm64Generation() + 1;
    }
    if (!sMenuFaceOk[p]) {
        return NULL;
    }
    *size = FACE_MAX;
    return sMenuFace[p];
}

/* Another game's ready-made icon (a Super Paper Mario Pixl's, from the linked disc's wicon.tpl: spm_pixl_party_pc.c)
 * as a partner face, placed as the PM64 faces are (FACE_MAX square, low and left with the HUD's heart over its top
 * right when hud); its own sticker edge kept (that game's icons are drawn with theirs). out: FACE_MAX * FACE_MAX * 4
 * bytes, GX RGBA8. 1 made. */
int portPartnerFaceFromIcon(const unsigned char* rgba, int w, int h, int hud, unsigned char* out) {
    enum { BOX = 40 };
    const float scale = (float)BOX / (float)(w > h ? w : h);
    const float left = ((float)FACE_MAX - (float)w * scale) * 0.5f - (hud ? 4.0f : 0.0f);
    const float top = ((float)FACE_MAX - (float)h * scale) * 0.5f + (hud ? 5.0f : 0.0f);
    int ox, oy;
    if (rgba == NULL || out == NULL || w <= 0 || h <= 0 || w > 256 || h > 256) {
        return 0;
    }
    for (oy = 0; oy < FACE_MAX; oy++) {
        for (ox = 0; ox < FACE_MAX; ox++) {
            /* bilinear, premultiplied, then straight again */
            const float fx = ((float)ox + 0.5f - left) / scale - 0.5f, fy = ((float)oy + 0.5f - top) / scale - 0.5f;
            const int ix = (int)floorf(fx), iy = (int)floorf(fy);
            const float tx = fx - (float)ix, ty = fy - (float)iy;
            float acc[4] = {0.0f, 0.0f, 0.0f, 0.0f};
            float* o = sFaceRGBA + ((size_t)oy * FACE_MAX + ox) * 4;
            int dx, dy;
            for (dy = 0; dy < 2; dy++) {
                for (dx = 0; dx < 2; dx++) {
                    const int cx = ix + dx, cy = iy + dy;
                    const float wgt = (dx ? tx : 1.0f - tx) * (dy ? ty : 1.0f - ty);
                    const unsigned char* px;
                    float al;
                    if (cx < 0 || cy < 0 || cx >= w || cy >= h) {
                        continue;
                    }
                    px = rgba + ((size_t)cy * w + cx) * 4;
                    al = (float)px[3] / 255.0f * wgt;
                    acc[0] += (float)px[0] * al;
                    acc[1] += (float)px[1] * al;
                    acc[2] += (float)px[2] * al;
                    acc[3] += al;
                }
            }
            o[3] = acc[3];
            o[0] = acc[3] > 0.001f ? acc[0] / acc[3] : 0.0f;
            o[1] = acc[3] > 0.001f ? acc[1] / acc[3] : 0.0f;
            o[2] = acc[3] > 0.001f ? acc[2] / acc[3] : 0.0f;
        }
    }
    if (hud) {
        heartUnder(sFaceRGBA);
    }
    tileFace(out);
    return 1;
}

/* The launcher's cast: every partner with a row in kWho, in their move sets' order (PM64's own) */
_Static_assert(FACE_MAX <= PM64_CAST_FACE_MAX, "the launcher's faces fit its buffer");
int portPm64CastCount(void) {
    return portPm64Linked() != PM64_NONE ? PM64_PARTNER_COUNT - 1 : 0;
}

static int castFace(int i, uint8_t* rgba, int* w, int* h);
int portPm64CastFace(int i, uint8_t* rgba, int* w, int* h) {
    const unsigned gen = portPm64Generation();
    int ok;
    if (!portPm64FaceEnter()) {
        return 0; /* (an unlink or a new link is forgetting the cache) */
    }
    ok = castFace(i, rgba, w, h) && gen == portPm64Generation();
    portPm64FaceLeave();
    return ok;
}

static int castFace(int i, uint8_t* rgba, int* w, int* h) {
    int order[PM64_PARTNER_COUNT], n = 0, p, k, x, y, x0 = FACE_MAX, x1 = 0, y0 = FACE_MAX, y1 = 0;
    if (i < 0 || portPm64Linked() == PM64_NONE) {
        return 0;
    }
    for (p = 1; p < PM64_PARTNER_COUNT; p++) {
        for (k = n; k > 0 && kWho[order[k - 1]].order > kWho[p].order; k--) {
            order[k] = order[k - 1];
        }
        order[k] = p;
        n++;
    }
    if (i >= n || !faceRGBA(order[i], 0)) {
        return 0;
    }
    /* cropped to the sticker (its shadow's faint fringe left out), as the game's own faces fill theirs */
    for (y = 0; y < FACE_MAX; y++) {
        for (x = 0; x < FACE_MAX; x++) {
            if (sFaceRGBA[((size_t)y * FACE_MAX + x) * 4 + 3] > 0.08f) {
                x0 = x < x0 ? x : x0;
                x1 = x + 1 > x1 ? x + 1 : x1;
                y0 = y < y0 ? y : y0;
                y1 = y + 1 > y1 ? y + 1 : y1;
            }
        }
    }
    if (x1 <= x0 || y1 <= y0) {
        return 0;
    }
    for (y = y0; y < y1; y++) {
        for (x = x0; x < x1; x++) {
            const float* px = sFaceRGBA + ((size_t)y * FACE_MAX + x) * 4;
            uint8_t* o = rgba + ((size_t)(y - y0) * (size_t)(x1 - x0) + (size_t)(x - x0)) * 4;
            int c;
            for (c = 0; c < 4; c++) {
                const float f = c == 3 ? px[3] * 255.0f : px[c];
                o[c] = (uint8_t)(f < 0.0f ? 0.0f : f > 255.0f ? 255.0f : f + 0.5f);
            }
        }
    }
    *w = x1 - x0;
    *h = y1 - y0;
    return 1;
}

static int slotOf(int poseId) {
    int i, free = -1, oldest = 0;
    for (i = 0; i < PLAYS; i++) {
        if (sPlay[i].pose1 == portAnimPoseKey(poseId) + 1) {
            return i;
        }
        if (sPlay[i].pose1 == 0 && free < 0) {
            free = i;
        }
        if (sPlay[i].frame < sPlay[oldest].frame) {
            oldest = i;
        }
    }
    i = free >= 0 ? free : oldest;
    sPlay[i].pose1 = portAnimPoseKey(poseId) + 1;
    sPlay[i].sprite = -1;
    sPlay[i].name[0] = '\0';
    sPlay[i].overlay = -1;
    sPlay[i].rotStill = 0;
    sPlay[i].faceSpin = 1.0f;
    memset(&sPlay[i].face, 0, sizeof(sPlay[i].face));
    return i;
}

/* the poses gallery waiting on a shot still being written (galleryShot): every clock held, so no frame goes unshot */
static int sGalHold;

/* The TTYD look's loops (idle, walk, run, flaps: a row that loops) play slower than PM64's sprite clock: the posed
 * model eases between the sprite's frames (in-betweens; pm64_poses.py natural motion), each loop about 1.7 times its
 * PM64 length, so it moves as the TTYD partners beside it do (PM64's own speed on a paper model read as
 * frantic). One-shot rows (moves, hurts) keep PM64's timing: the battle scripts time their hits; so do a
 * battle move's loops (loopRate). */
static const float kTtydLoopRate = 0.6f;
static Pm64Anim* playOfRate(int poseId, int sprite, int anim, float rate);
static Pm64Anim* playOf(int poseId, int sprite, int anim) {
    return playOfRate(poseId, sprite, anim, 1.0f);
}
static Pm64Anim* playOfRate(int poseId, int sprite, int anim, float rate) {
    const int i = slotOf(poseId);
    if (portInterpInBetween()) {
        return &sPlay[i].a;
    }
    sPlay[i].rate = rate;
    if (sPlay[i].sprite != sprite || sPlay[i].anim != anim || sPlay[i].gen != portPm64Generation() ||
        sPlay[i].restart) {
        sPlay[i].loopFrames = 0;
        sPlay[i].restart = 0;
        sPlay[i].sprite = sprite;
        sPlay[i].anim = anim;
        sPlay[i].gen = portPm64Generation();
        sPlay[i].frame = gp->retraceCount;
        sPlay[i].clock = 0.0f;
        sPlay[i].evAt = -1.0f;
        portPm64AnimStart(&sPlay[i].a, portPm64NpcSprite(sprite), anim);
    } else if (sPlay[i].frame != gp->retraceCount && sGalHold) {
        sPlay[i].frame = gp->retraceCount; /* (held: the gallery's shot of this frame not taken yet) */
    } else if (sPlay[i].frame != gp->retraceCount) {
        const float step = rate * (float)(gp->retraceCount - sPlay[i].frame > 4 ? 4 : gp->retraceCount - sPlay[i].frame);
        portPm64AnimStep(&sPlay[i].a, step);
        sPlay[i].clock += step;
        sPlay[i].frame = gp->retraceCount;
    }
    return &sPlay[i].a;
}

/* the TTYD look's posed rows (frames long, looping or not): as playOfRate, but a loop that follows another loop of
 * the same length goes on from the same point in it instead of from its start (Parakarry's Idle and Walk: one
 * 22-frame flap; the partner swaps them as Mario's speed changes, and each swap began his flap again, so his wings
 * beat up and out and never down) */
static int ownLoop(int p, int battle, int anim) {
    return p > 0 && p < PM64_PARTNER_COUNT &&
           (anim == kAnims[p][battle][A_IDLE] || anim == kAnims[p][battle][A_WALK] || anim == kAnims[p][battle][A_RUN]);
}
/* a loop's rate in the TTYD look: kTtydLoopRate for the field, the Party tab and a battle unit's standing loops
 * (idle, walk, run, talk, low, dizzy, asleep, knocked out, celebrating); a battle move's loop, its hurt and its guard
 * keep PM64's own clock (kooper.c's spins, Lakilester's throws, Bombette's charge: a battle script times its hits and
 * action commands to its rows' frames, and a slowed loop put the throw or the flash off them; the battle audit 11-24) */
static float loopRate(int p, int battle, int anim) {
    static const signed char kSlow[] = {B_IDLE, B_WALK, B_RUN, B_TALK, B_LOW, B_KO, B_STILL, B_SLEEP, B_DIZZY,
                                        B_GLAD, B_APPEAL, B_VICTORY};
    int c;
    if (!battle || ownLoop(p, battle, anim)) {
        return kTtydLoopRate;
    }
    if (p > 0 && p < PM64_PARTNER_COUNT) {
        for (c = 0; c < (int)sizeof(kSlow); c++) {
            if (kBattleRows[p][(int)kSlow[c]] == anim) {
                return kTtydLoopRate;
            }
        }
    }
    return 1.0f;
}
/* A partner's walk and run rows played faster where his steps fell behind the ground he covers (Goombario's walking
 * and running). Measured following Mario in gor_01 (TTYD_PFOLLOW_LOG: 1.00 a frame at a
 * walk, 2.25 at a run) against the clips' loops, each loop two steps: Goombella, the same size and TTYD's own,
 * covers 28 a loop walking (28 frames) and 76 running (34); his TTYD look took 33 and 51 frames (33 and 115 a
 * loop), so 33/28 and 51/34 bring his stride to hers. His sprite walks PM64's own (28 frames at 1.00, PM64's
 * walk speed: hers too) and runs at PM64's run speed, 2.00, so its run goes 2.25/2.00 faster. Then a quicker
 * trot, after the clips: the walks 1.45 and 1.25, Goombario's own pace over hers; the
 * runs raised to keep their loops shorter than the walks' (TTYD look: 30 frames at 0.6 x 2.4, 21 retraces, against
 * the walk's 20 at 0.6 x 1.45, 23; the sprite's two-step run, 24 frames at 1.3, 18, against the walk's 28 at
 * 1.25, 22). [look][walk, run], look 0 the sprite, 1 the TTYD look (on top of loopRate's); in battle only while he
 * moves (his battle Idle is his Walk row). 1: as it was. */
static const float kStrideRate[PM64_PARTNER_COUNT][2][2] = {
    {{1.0f, 1.0f}, {1.0f, 1.0f}},
    {{1.25f, 1.3f}, {1.45f, 2.4f}}, /* Goombario */
    {{1.0f, 1.0f}, {1.0f, 1.0f}}, {{1.0f, 1.0f}, {1.0f, 1.0f}}, {{1.0f, 1.0f}, {1.0f, 1.0f}},
    {{1.0f, 1.0f}, {1.0f, 1.0f}}, {{1.0f, 1.0f}, {1.0f, 1.0f}}, {{1.0f, 1.0f}, {1.0f, 1.0f}},
    {{1.0f, 1.0f}, {1.0f, 1.0f}},
};
static float strideRate(int p, int battle, int anim, int slot, int posed) {
    const float* r;
    if (p <= 0 || p >= PM64_PARTNER_COUNT) {
        return 1.0f;
    }
    r = kStrideRate[p][posed ? 1 : 0];
    if (battle) {
        if (slot < 0 || !sPlay[slot].moving) {
            return 1.0f;
        }
        return anim == kBattleRows[p][B_RUN] ? r[1] : anim == kBattleRows[p][B_WALK] ? r[0] : 1.0f;
    }
    return anim == kAnims[p][0][A_RUN] ? r[1] : anim == kAnims[p][0][A_WALK] ? r[0] : 1.0f;
}
static Pm64Anim* playOfLoop(int poseId, int p, int battle, int sprite, int anim, int loop, int frames, float stride) {
    const int i = slotOf(poseId);
    if (loop && sPlay[i].restart && sPlay[i].anim == anim && sPlay[i].sprite == sprite &&
        sPlay[i].gen == portPm64Generation()) {
        /* (a new host pose on the same looping row goes on with it: a loop never starts again mid-loop, as Kooper's
           walk did each time the battle swapped his standing pose for another that plays the same row) */
        sPlay[i].restart = 0;
    }
    /* (only between the partner's own idle, walk and run: a move's loop always starts from its start) */
    const int carry = loop && frames > 0 && sPlay[i].loopFrames == frames && sPlay[i].sprite == sprite &&
                      ownLoop(p, battle, anim) && ownLoop(p, battle, sPlay[i].anim) &&
                      sPlay[i].anim != anim && sPlay[i].gen == portPm64Generation() && !sPlay[i].restart;
    const float at = carry ? fmodf(sPlay[i].clock, (float)frames) : 0.0f;
    Pm64Anim* a = playOfRate(poseId, sprite, anim, loop ? loopRate(p, battle, anim) * stride : 1.0f);
    if (carry && sPlay[i].clock == 0.0f && at > 0.0f) {
        portPm64AnimStep(&sPlay[i].a, at); /* (the sprite's own parts, the eyes' frame, at the same point) */
        sPlay[i].clock = at;
    }
    sPlay[i].loopFrames = loop ? frames : 0;
    return a;
}

static float sSeeThrough = 1.0f; /* the draw's alpha besides the pose's (Bow over Mario in the field) */
static int sPlainSprite;          /* the next draws flat whatever the paper look (Watt's sparks: not paper) */

/* GitHub #58: the partners drawn in the Thousand-Year Door's paper look ("pm64_paper_look", Cosmetics) */
static int paperLook(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("pm64_paper_look", 0, 0, 1); /* (pm64_media.cpp's toggle; declared here for
                                                                   headless, which has no page) */
    }
    return sOn != NULL && *sOn && !sPlainSprite && portLabOn("pm64_paper_look");
}

/* the animation's parts as quads (GX set up by drawSpriteTint), dz further along the model's z (half units); paper:
 * the paper look's textures (an edge round each part), smooth, and the quads' normals bent up at the top and down at
 * the bottom, as a sheet of paper curls, so the room's light shades them */
static void drawParts(const Pm64Anim* a, int paper, float dz) {
    const int pad = paper ? PM64_PAPER_PAD : 0;
    int i;
    for (i = 0; i < a->count; i++) {
        const Pm64Part* p = &a->part[i];
        GXTexObj tex;
        const void* data;
        int w, h, tw, th;
        float x0, x1, y0, y1, z, u, v, u0 = 0.0f, v0 = 0.0f;
        Pm64DrawTex dt;
        int linear = paper;
        if (p->raster < 0 || !portPm64SpriteRaster(a->sprite, p->raster, &w, &h, NULL)) {
            continue;
        }
        if (paper) {
            data = portPm64RasterPaperTexture(a->sprite, p->raster, p->palette, &tw, &th);
        } else {
            /* (sharp pixels or smooth: "pm64_sprite_smooth", ballot #76) */
            data = portPm64RasterDrawTex(a->sprite, p->raster, p->palette, &dt) ? dt.data : NULL;
            tw = dt.texW;
            th = dt.texH;
            linear = dt.linear;
        }
        if (data == NULL) {
            continue;
        }
        GXInitTexObj(&tex, (void*)data, (u16)tw, (u16)th, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&tex, linear ? GX_LINEAR : GX_NEAR, linear ? GX_LINEAR : GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE,
                        GX_FALSE, GX_ANISO_1);
        GXLoadTexObj(&tex, GX_TEXMAP0);
        /* PM64's quad: -w/2..w/2 across, 0..h up, about the part's point, turned
           by the part's own rotation (degrees: x, then z, then y, as PM64's
           sprite draw); half units. In the paper look the texture is pad bigger on each side, and the quad too. */
        x0 = -(float)(w / 2 + pad) * p->sx;
        x1 = (float)(w - w / 2 + pad) * p->sx;
        y0 = -(float)pad * p->sy;
        y1 = (float)(h + pad) * p->sy;
        z = p->z * 0.1f + (float)i * 0.04f + dz; /* (the later parts in front; halved below) */
        u = (float)(w + 2 * pad) / (float)tw;
        v = (float)(h + 2 * pad) / (float)th;
        if (!paper) {
            u0 = dt.u0;
            v0 = dt.v0;
            u = dt.u1;
            v = dt.v1;
        }
        {
            const float cx[4] = {x0, x1, x1, x0}, cy[4] = {y1, y1, y0, y0};
            const float su[4] = {u0, u, u, u0}, sv[4] = {v0, v0, v, v};
            /* (the paper's curl: top normals tilted up, bottom ones down, a quarter each way) */
            const float ny[4] = {0.24f, 0.24f, -0.24f, -0.24f}, nz = paper ? 0.97f : 1.0f;
            const float ax = 0.017453292f * p->rx, ay = 0.017453292f * p->ry, az = 0.017453292f * p->rz;
            const float sa = sinf(ax), ca = cosf(ax), sb = sinf(ay), cb = cosf(ay), sc = sinf(az), cc = cosf(az);
            int k;
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            for (k = 0; k < 4; k++) {
                float px = cx[k], py = cy[k], pz = 0.0f, t;
                /* (PM64's order, spr_appendGfx_component's T * Ry * Rz * Rx * S: x first, then z, then y, as
                   pm64_enemy_pc.c turns them; y before z turned a part both tilted and turned off its place) */
                t = py * ca - pz * sa; /* about x */
                pz = py * sa + pz * ca;
                py = t;
                t = px * cc - py * sc; /* about z */
                py = px * sc + py * cc;
                px = t;
                t = px * cb + pz * sb; /* about y */
                pz = -px * sb + pz * cb;
                px = t;
                GXPosition3f32((p->x + px) * 0.5f, (p->y + py) * 0.5f, (pz + z) * 0.5f);
                GXNormal3f32(0.0f, paper ? ny[k] : 0.0f, nz);
                GXTexCoord2f32(su[k], sv[k]);
            }
            GXEnd();
        }
    }
}

/* m: the model matrix (half-size model units: a sprite pixel is half a unit); unblacken: the pose's colour
 * leaves out its blackening (a fire hit drawn with PM64's own dark rows) */
static void drawSpriteTint(const Pm64Anim* a, Mtx m, const AnimationPose* pose, int unblacken) {
    CameraEntry* cam = camGetCurPtr();
    Mtx mv, nrm;
    Vec at = {0.0f, 0.0f, 0.0f};
    GXColor tint = {0xFF, 0xFF, 0xFF, 0xFF};
    const int paper = paperLook();
    if (cam == NULL || a->sprite == NULL) {
        return;
    }
    if ((pose->materialFlag & ANIM_MATERIAL_FLAG_EVT_COLOR) &&
        !(unblacken && pose->materialColor.r == 0 && pose->materialColor.g == 0 && pose->materialColor.b == 0)) {
        tint = pose->materialColor;
    }
    if (pose->materialColor2.r != 0xFF) {
        tint.a = (u8)(tint.a * pose->materialColor2.r / 255); /* a fade */
    }
    if (sSeeThrough < 1.0f) {
        tint.a = (u8)((float)tint.a * sSeeThrough); /* (Bow's Outta Sight) */
    }
    /* the map's lights where it stands, as on the partners' own models */
    PSMTXMultVec(m, &at, &at);
    mapSetMaterialLight(pose->materialLightFlag | ANIM_MATERIAL_LIGHT_NO_VTX_COLOR, at);
    PSMTXConcat(cam->view, m, mv);
    GXLoadPosMtxImm(mv, GX_PNMTX0);
    /* lit as a sprite facing the camera, however it is turned: PM64 doesn't light its sprites by their facing (an
       edge-on frame of a paper turn went near black, the light at right angles to it) */
    PSMTXIdentity(nrm);
    GXLoadNrmMtxImm(nrm, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_NRM, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetNumIndStages(0);
    GXSetNumTevStages(2);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevKColor(GX_KCOLOR0, tint);
    GXSetTevKColorSel(GX_TEVSTAGE1, GX_TEV_KCSEL_K0);
    GXSetTevKAlphaSel(GX_TEVSTAGE1, GX_TEV_KASEL_K0_A);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_CPREV, GX_CC_KONST, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_APREV, GX_CA_KONST, GX_CA_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetAlphaCompare(GX_GREATER, 8, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_FALSE);
    GXSetZMode(GX_TRUE, GX_LEQUAL, tint.a == 0xFF ? GX_TRUE : GX_FALSE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetCullMode(GX_CULL_NONE);
    if (paper) {
        static int sTold; /* (the tests' record, once a launch: and once on a paper shadow) */
        const int bit = portPaperShadowPass() ? 2 : 1;
        if (!(sTold & bit)) {
            sTold |= bit;
            printf("[pm64] paper look: a partner drawn as a paper cut-out%s\n",
                   bit == 2 ? " (its paper shadow)" : "");
            fflush(stdout);
        }
    }
    if (paper && tint.a == 0xFF && !portPaperShadowPass()) {
        /* the paper's thickness: the same cut-out again a little behind (away from the camera, whichever way the
           sprite is turned), in the paper edge's grey; face on, the sprite hides it, and as it turns (the game's
           paper turn) the edge shows, as on the Thousand-Year Door's own characters */
        const GXColor edge = {(u8)(tint.r * 0xD2 / 0xFF), (u8)(tint.g * 0xCB / 0xFF), (u8)(tint.b * 0xBC / 0xFF),
                              0xFF};
        GXSetTevKColor(GX_KCOLOR0, edge);
        drawParts(a, 1, mv[2][2] > 0.0f ? -1.6f : 1.6f);
        GXSetTevKColor(GX_KCOLOR0, tint);
    }
    drawParts(a, paper, 0.0f);
}

/* Cool Mode (port/include/port/toggles.h): each partner's sunglasses on its sprite, as shares of the
 * frame's box (PM64's sprites face left, before the field's mirror): their middle across and up, and
 * their width. Set by eye from the captures. */
static const float kCoolAt[PM64_PARTNER_COUNT][3] = {
    {0.0f, 0.0f, 0.0f},
    {0.40f, 0.55f, 0.55f}, /* Goombario */
    {0.32f, 0.77f, 0.45f}, /* Kooper: on the eyes at the top of his face, not above them */
    {0.40f, 0.54f, 0.38f}, /* Bombette */
    {0.30f, 0.70f, 0.38f}, /* Parakarry: off the beak */
    {0.45f, 0.54f, 0.42f}, /* Watt */
    {0.25f, 0.62f, 0.35f}, /* Sushie */
    {0.35f, 0.66f, 0.40f}, /* Lakilester: off the forehead */
    {0.40f, 0.60f, 0.45f}, /* Bow */
};

/* the glasses on partner p's sprite as drawSprite drew it with m: put at kCoolAt on the frame's box the first
 * time, then held on the component (part) they sit on, so they follow the head as it animates (and the nearest
 * component to where they were on another animation: portPm64AnimFace) */
static void coolSprite(const Pm64Anim* a, Mtx m, const AnimationPose* pose, int p) {
    static Pm64Face sLoose; /* (a sprite not from a play: its own face) */
    GXColor tint = {0xFF, 0xFF, 0xFF, 0xFF};
    Pm64Face* face = &sLoose;
    float box[4], at[3];
    int i;
    if (p <= 0 || p >= PM64_PARTNER_COUNT || a->sprite == NULL || !portFunOn(PORT_FUN_COOL) || portPaperShadowPass()) {
        return;
    }
    for (i = 0; i < PLAYS; i++) {
        if (&sPlay[i].a == a) {
            face = &sPlay[i].face;
            break;
        }
    }
    if (!portPm64AnimFace(&a, 1, face, 0, kCoolAt[p], box, at, NULL)) {
        return;
    }
    if (pose->materialFlag & ANIM_MATERIAL_FLAG_EVT_COLOR) {
        tint = pose->materialColor;
    }
    if (pose->materialColor2.r != 0xFF) {
        tint.a = (u8)(tint.a * pose->materialColor2.r / 255);
    }
    tint.a = (u8)((float)tint.a * sSeeThrough); /* fading with Bow's Outta Sight */
    portFunCoolSprite(m, box[0], box[1], box[2], box[3], at, &tint);
}

static void drawSprite(const Pm64Anim* a, Mtx m, const AnimationPose* pose) {
    drawSpriteTint(a, m, pose, 0);
}

static int drawAs(int poseId, float (*mtx)[4], int xluMode, float rotY, float scale, int as);

/* The partners standing about the world as NPCs (pm64_npcs_aurora.c, GitHub #82): each one's NPC pose (-1 none)
 * and the move it plays (PM64_NPC_MOVE_*, -1 the pose's own: standing, talking) */
int gPortPm64NpcPose[PM64_PARTNER_COUNT] = {-1, -1, -1, -1, -1, -1, -1, -1, -1};
int gPortPm64NpcMove[PM64_PARTNER_COUNT] = {-1, -1, -1, -1, -1, -1, -1, -1, -1};
static int sAsMove = -1; /* (drawAs's: an NPC's move over its pose's own, -1 none) */

/* the Lab pm64_integration's partners drawn as their own TTYD models moved by the sprite's motion (driveModel):
   kept but off (the motions weren't close enough); real per-part poses come later. The
   partners stand on their models in Star Haven only (pm64_haven_aurora.c's NPCs). */
static const int kModelMotion = 0;

/* the battle's partner unit (Mario's side, not Mario) one of whose parts is poseId, and that part */
static const BattleUnit* partyUnitOfPose(int poseId, const BattleUnitPart** partOut) {
    BattleWork* wp = _battleWorkPointer;
    int i;
    if (wp == NULL || gp == NULL || !gp->inBattle || !portAnimGamePool()) {
        return NULL; /* (the units' poses are the game's pool's) */
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        const BattleUnit* unit = BattleGetUnitPtr(wp, i);
        const BattleUnitPart* part;
        if (unit == NULL || unit->alliance != 0 || unit->currentKind == UNIT_MARIO) {
            continue;
        }
        for (part = unit->parts; part != NULL; part = part->nextPart) {
            if (part->poseId == poseId) {
                *partOut = part;
                return unit;
            }
        }
    }
    return NULL;
}

_Static_assert(PM64_NPC_MOVE_TALK == A_TALK && PM64_NPC_MOVE_GLAD == A_GLAD, "the NPCs' moves are kAnims' columns");

int portPm64DrawPose(int poseId, float (*mtx)[4], int xluMode, float rotY, float scale) {
    int p;
    for (p = 1; poseId >= 0 && gp != NULL && !gp->inBattle && portAnimGamePool() && p < PM64_PARTNER_COUNT; p++) {
        if (gPortPm64NpcPose[p] == poseId) {
            /* a partner standing about the world: drawn as himself, or (the ROM gone) as nothing until his NPC is
               gone at the next frame's start, never as the Toad underneath */
            sAsMove = gPortPm64NpcMove[p];
            drawAs(poseId, mtx, xluMode, rotY, scale, p);
            sAsMove = -1;
            return 1;
        }
    }
    return drawAs(poseId, mtx, xluMode, rotY, scale, 0);
}

/* PM64's partner menu text (message section 0x28, 13 a partner in the move sets' order): line `index` of partner
 * p's in the game's text language, laid out as a game message and set as tag; NULL none (not in the ROM's
 * languages, no mods). $TTYD_PM64_NPC_MSGDUMP logs all 13 of each partner once (choosing the lines). */
const char* portPm64PartnerMenuLine(int p, int index, const char* tag) {
#ifdef PORT_MODS
    char raw[768], text[800];
    const int lang = portPm64TextLanguage();
    int i, n;
    size_t o = 0;
    static int sDumped;
    if (!sDumped && getenv("TTYD_PM64_NPC_MSGDUMP") != NULL && portPm64Linked() != PM64_NONE) {
        int q, k;
        sDumped = 1;
        for (q = 1; q < PM64_PARTNER_COUNT; q++) {
            for (k = 0; k < 13; k++) {
                if (portPm64MessageText(PM64_MSG(0x28, kWho[q].order * 13 + k), 0, raw, sizeof(raw)) > 0) {
                    printf("[pm64] menu text %s %d: %s\n", kWho[q].english, k, raw);
                }
            }
        }
        fflush(stdout);
    }
    /* (its "Press <C-Down> to ...": the field ability's button, here X, as the game's X icon. Kept a single \1
       through the layout, which counts it as one letter, and made the icon's tag after: the text left the
       button out, "Press  to") */
    if (p <= 0 || p >= PM64_PARTNER_COUNT || lang < 0 || tag == NULL ||
        (n = portPm64MessageTextButton(PM64_MSG(0x28, kWho[p].order * 13 + index), lang, raw, sizeof(raw),
                                       "\x01")) <= 0) {
        return NULL;
    }
    /* (PM64's line breaks are its own box's: joined, and laid out in the game's lines; a Japanese ROM's Shift-JIS
       keeps its own, a blank line (PM64's next page) a page with its key wait; msgdrv.c's page guard splits a page
       past three lines) */
    {
        const int sjis = portPm64TextSjis();
        for (i = 0; i < n && o + 10 < sizeof(text); i++) {
            if (sjis && raw[i] == '\n' && i + 1 < n && raw[i + 1] == '\n') {
                memcpy(text + o, "\n<k>\n<p>\n", 9);
                o += 9;
                while (i + 1 < n && raw[i + 1] == '\n') {
                    i++;
                }
            } else if (raw[i] == '\n' && !sjis) {
                if (o > 0 && text[o - 1] != ' ' && text[o - 1] != '-') {
                    text[o++] = ' ';
                }
            } else {
                text[o++] = raw[i];
            }
        }
        while (o > 0 && text[o - 1] == ' ') {
            o--;
        }
        /* its last page waits for A, as every Tattle's does (Goombario's and the bosses' end in a <k>): without it
           the window closed the moment the last page was typed, before it could be read */
        memcpy(text + o, "<k>", 4);
        {
            /* (a speech bubble's X, msgdrv.c's, as the game's own bubbles write it: "Press <icon PAD_X_ON 0.5 -20 35
               -10> to get information". The party menu's "0.45 0 3 2" is fontmgr.c's, whose icon hangs from the
               line's top: in a bubble it drew a line low and to the right, over the next line's words, and on a
               page's first line the one ending the page before showed through, "[X]She'll walk off") */
            static const char kIcon[] = "<icon PAD_X_ON 0.5 -20 35 -10>";
            static char sIcons[1200];
            const char* laid = sjis ? text : portGameLayout(text, 30, 3);
            const char* at;
            size_t w = 0;
            int pages = 1;
            for (at = laid; *at != '\0' && w + sizeof(kIcon) < sizeof(sIcons); at++) {
                if (*at == '\x01') {
                    memcpy(sIcons + w, kIcon, sizeof(kIcon) - 1);
                    w += sizeof(kIcon) - 1;
                } else {
                    sIcons[w++] = *at;
                }
            }
            sIcons[w] = '\0';
            laid = sIcons;
            at = laid;
            portModsSetMessage(tag, laid);
            while ((at = strstr(at, "<p>")) != NULL) {
                pages++;
                at += 3;
            }
            printf("[pm64] partner menu line %d of %s as %s: %d pages, the last waiting for A\n", index,
                   kWho[p].english, tag, pages);
            fflush(stdout);
        }
    }
    return tag;
#else
    (void)p;
    (void)index;
    (void)tag;
    return NULL;
#endif
}

int portPm64DrawPoseAs(int poseId, float (*mtx)[4], int xluMode, float rotY, float scale, int p) {
    return p > 0 && p < PM64_PARTNER_COUNT && drawAs(poseId, mtx, xluMode, rotY, scale, p);
}

/* the battle unit (any side) one of whose parts is poseId */
static const BattleUnit* unitOfPose(int poseId) {
    BattleWork* wp = _battleWorkPointer;
    int i;
    if (wp == NULL || gp == NULL || !gp->inBattle || !portAnimGamePool()) {
        return NULL;
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        const BattleUnit* unit = BattleGetUnitPtr(wp, i);
        const BattleUnitPart* part;
        for (part = unit != NULL ? unit->parts : NULL; part != NULL; part = part->nextPart) {
            if (part->poseId == poseId) {
                return unit;
            }
        }
    }
    return NULL;
}

static int sForcedOverlay;      /* (battleAnim's out: the forced overlay row, -1 none, */
static float sForcedOff[3];     /*  and where it is from the unit) */

/* The battle row for partner p's unit in host pose name (slot: its sPlay), and whether the host's fire
 * blackening is to be left off (the burnt rows are dark already). */
/* the last Superguard (portPm64Superguarded): its target and gp->retraceCount */
static const BattleUnit* sSgUnit;
static unsigned sSgAt;

void portPm64Superguarded(const BattleUnit* target) {
    sSgUnit = target;
    sSgAt = gp != NULL ? gp->retraceCount : 0;
}

static int battleAnim(int p, int slot, const BattleUnit* unit, const BattleUnitPart* part, const char* name,
                      int* unblacken) {
    const char* u = name != NULL ? strchr(name, '_') : NULL;
    const char* rest = name == NULL ? "S_1" : u != NULL && u - name > 1 ? u + 1 : name;
    const signed char* rows = kBattleRows[p];
    const float dy = unit->position.y - sPlay[slot].lastY, dx = unit->position.x - sPlay[slot].lastX;
    BattleWork* wp = _battleWorkPointer;
    int i, cls, anim = -1;
    *unblacken = 0;
    if (sPlay[slot].movAt != gp->retraceCount) {
        /* (at its first draw this frame: battleFace hasn't moved last frame's place on yet) */
        const float dz = unit->position.z - sPlay[slot].lastZ;
        sPlay[slot].movAt = gp->retraceCount;
        sPlay[slot].moving = dx * dx + dz * dz > 0.01f;
    }
    sForcedOverlay = -1;
    sForcedOff[0] = sForcedOff[1] = sForcedOff[2] = 0.0f;
    /* a new host pose: one-shot rows start again */
    if (strncmp(sPlay[slot].name, name != NULL ? name : "", sizeof(sPlay[slot].name) - 1) != 0) {
        snprintf(sPlay[slot].name, sizeof(sPlay[slot].name), "%s", name != NULL ? name : "");
        sPlay[slot].restart = 1;
        sPlay[slot].since = gp->retraceCount;
    }
    /* the Superguard's PB_SGUARD hold (ttydLookOverride): before any row of the partner's own, which return early */
    cls = battleRowClass(rest[0], rest);
    if (sPlay[slot].sgFrame != gp->retraceCount) {
        sPlay[slot].sgFrame = gp->retraceCount;
        if (sPlay[slot].sgTimer > 0) {
            sPlay[slot].sgTimer--;
        }
    }
    if (sSgUnit == unit && gp->retraceCount - sSgAt < 4) {
        sPlay[slot].sgTimer = 60; /* (BattleCheckDamage: this partner Superguarded a hit) */
        sSgUnit = NULL;
    } else if ((cls == B_GUARD || cls == B_APPEAL) && BattleActionCommandGetDefenceResult() == 5) {
        sPlay[slot].sgTimer = 60;
    } else if (cls == B_HURT && unit->currentHp > 0) {
        if (BattleActionCommandGetDefenceResult() == 5 && wp != NULL && wp->activeUnitId != unit->unitId) {
            sPlay[slot].sgTimer = 60;
        } else if (BattleActionCommandGetDefenceResult() != 5) {
            sPlay[slot].sgTimer = 0;
        }
    }
    for (i = 0; i < (int)(sizeof(sForced) / sizeof(sForced[0])); i++) {
        if (sForced[i].unit == unit && sForced[i].anim >= 0) {
            sForcedOverlay = sForced[i].overlay;
            sForcedOff[0] = sForced[i].ox;
            sForcedOff[1] = sForced[i].oy;
            sForcedOff[2] = sForced[i].oz;
            return sForced[i].anim;
        }
    }
    if (part->animFlags & PART_ANIM_BLACKEN) {
        /* a fire hit: the dark hurt row, then (after a third of a second) the dark one standing */
        *unblacken = 1;
        return gp->retraceCount - sPlay[slot].since < 20 ? rows[B_BURNHURT] : rows[B_BURNT];
    }
    for (i = 0; i < (int)(sizeof(kBattlePose) / sizeof(kBattlePose[0])); i++) {
        if (kBattlePose[i].p == p && !strcmp(kBattlePose[i].pose, rest)) {
            anim = kBattlePose[i].anim;
            break;
        }
    }
    if (anim == K_KOOPER_SHELL) {
        /* K_2 then K_1 going in, K_1 then K_2 coming out: in from standing, out from the shell */
        const int was = sPlay[slot].anim;
        if (was == 14 || was == 16 || was == 15) {
            sPlay[slot].restart = 0; /* (the second half of the same turn) */
            return was;
        }
        return was >= 9 && was <= 13 ? 15 : 14;
    }
    if (anim == K_ASCEND) {
        /* rising, then coming down: onto the enemy (towards where it faces, or straight down) the bonk */
        sPlay[slot].restart = 0;
        if (dy > 0.05f) {
            return rows[B_JUMP];
        }
        return dx * (float)unit->faceDirection >= -0.05f ? 6 : rows[B_FALL];
    }
    if (anim >= 0) {
        return anim;
    }
    cls = battleRowClass(rest[0], rest);
    if (cls == B_KO && unit->currentHp > 0) {
        cls = B_HURT; /* (D_3 out of a move, not knocked out) */
    }
    if (cls == B_HURT && (unit->statusFlags & STATUS_FLAG_FLIPPED) && p == PM64_PARTNER_KOOPER) {
        return 25;
    }
    if (cls == B_GLAD) {
        if (wp != NULL && BattleGetSeq(wp, SEQ_END) != 0) {
            cls = B_VICTORY;
        } else if (p == PM64_PARTNER_BOMBETTE && wp != NULL && wp->actionCommands.acUnit == unit &&
                   wp->actionCommands.acState > 0 && wp->actionCommands.acState < 1000) {
            return 14; /* charging up while the command runs (Power Bomb, Mega Bomb) */
        }
    }
    cls = winClass(wp, cls);
    if (cls == B_JUMP) {
        sPlay[slot].restart = 0;
        cls = dy < -0.05f ? B_FALL : B_JUMP;
    }
    return rows[cls];
}

/* How tall (pixels, feet to top, the opaque ones) animation anim of sprite s stands at its first frame; 0 if
 * it can't be read. Rows from the top: row r of a part lies at y p->y + h - 1 - r .. p->y + h - r. */
static float spriteHeight(const Pm64Sprite* s, int anim) {
    static Pm64Anim a;
    float top = -1e9f, bottom = 1e9f;
    int i;
    if (s == NULL || anim < 0 || anim >= portPm64SpriteAnimCount(s)) {
        return 0.0f;
    }
    portPm64AnimStart(&a, s, anim);
    for (i = 0; i < a.count; i++) {
        const Pm64Part* p = &a.part[i];
        uint8_t* px;
        int w, h, x, y, first = -1, last = -1;
        if (p->raster < 0 || !portPm64SpriteRaster(s, p->raster, &w, &h, NULL) || w <= 0 || h <= 0 ||
            w * h > 256 * 256 || (px = (uint8_t*)malloc((size_t)w * h * 4)) == NULL) {
            continue;
        }
        if (portPm64SpriteRGBA(s, p->raster, p->palette, px)) {
            for (y = 0; y < h; y++) {
                for (x = 0; x < w && px[((size_t)y * w + x) * 4 + 3] == 0; x++) {
                }
                if (x < w) {
                    if (first < 0) {
                        first = y;
                    }
                    last = y;
                }
            }
        }
        free(px);
        if (first >= 0) {
            const float t = p->y + (float)(h - first) * p->sy, b = p->y + (float)(h - 1 - last) * p->sy;
            top = t > top ? t : top;
            bottom = b < bottom ? b : bottom;
        }
    }
    return top > bottom ? top - bottom : 0.0f;
}

/* The scale on the partners' sprites (drawn at half a unit a pixel) that makes every PM64 partner stand beside
 * TTYD Mario as it stood beside PM64's Mario: TTYD Mario's height / PM64 Mario's drawn height. TTYD Mario: his
 * model a_mario stands 21.8 units over his feet (its bounding box: -1.66 .. 21.8, the bottom under the floor);
 * PM64's Mario: the player sprite Mario1's Idle, measured from the linked ROM (about 54 pixels; PM64 draws
 * players and NPCs alike, at 5/7 a unit a pixel, field and battle). One factor for all, so partner / Mario is
 * PM64's own ratio for each (the table, logged once a link: "[pm64] sizes"). Before the ROM's
 * Mario can be read: 0.81 (measured on screen beside him, 78 / 97 pixels). */
#define TTYD_MARIO_HEIGHT 21.8f
static float pm64Size(void) {
    static unsigned sGenSeen;
    static float sScale = 0.81f;
    if (sGenSeen != portPm64Generation() + 1) {
        const float mario = spriteHeight(portPm64PlayerSprite(0), portPm64MarioAnim("M_S_1"));
        int p;
        sGenSeen = portPm64Generation() + 1;
        if (mario < 20.0f) {
            sScale = 0.81f;
            return sScale;
        }
        sScale = TTYD_MARIO_HEIGHT / (0.5f * mario);
        if (sScale < 0.6f || sScale > 1.0f) {
            sScale = sScale < 0.6f ? 0.6f : 1.0f; /* (a ROM read wrong: never far from what was measured) */
        }
        printf("[pm64] sizes: Mario %.0f px, TTYD Mario %.1f units, scale %.3f\n", mario, TTYD_MARIO_HEIGHT, sScale);
        for (p = 1; p < PM64_PARTNER_COUNT; p++) {
            const float f = spriteHeight(portPm64NpcSprite(kWho[p].sprite), kAnims[p][0][A_IDLE]);
            const float b = spriteHeight(portPm64NpcSprite(kWho[p].sprite + 8), kAnims[p][1][A_IDLE]);
            printf("[pm64] sizes: %-10s field %3.0f px (%.2f of Mario, %.1f units)  battle %3.0f px (%.2f, %.1f units)\n",
                   kWho[p].english, f, f / mario, 0.5f * f * sScale, b, b / mario, 0.5f * b * sScale);
        }
        fflush(stdout);
    }
    return sScale;
}

float portPm64Size(void) {
    return pm64Size();
}

float portPm64NpcSpriteHeight(int sprite, int anim) {
    return spriteHeight(portPm64NpcSprite(sprite), anim);
}

float portPm64MarioHeightPx(void) {
    return spriteHeight(portPm64PlayerSprite(0), portPm64MarioAnim("M_S_1"));
}

/* as: the partner to draw it as (another player's ghost), 0 this game's own */
/* tests (TTYD_PM64_LOG): the partner out in the field drawn facing away from where it walks across the screen, logged
 * ("[pm64] field facing: ..."; pm64_field_facing): m, its sprite's (or posed model's) matrix (the front is its -x).
 * Only once it has faced away for 20 frames of walking in a row: the host's paper turn takes about that long after
 * a change of way (sprite and model alike, frame for frame), and a partner stuck facing one way still shows. */
static void facingCheck(int p, Mtx m) {
    static float sLastX;
    static int sRun, sLogged, sAway;
    CameraEntry* cam = camGetCurPtr();
    float x, front;
    if (cam == NULL) {
        return;
    }
    /* (its place along the camera's right: the camera follows Mario, so not its place on the screen) */
    x = cam->view[0][0] * m[0][3] + cam->view[0][1] * m[1][3] + cam->view[0][2] * m[2][3];
    front = -(cam->view[0][0] * m[0][0] + cam->view[0][1] * m[1][0] + cam->view[0][2] * m[2][0]);
    /* (walking: 10 frames in a row moving one way across the screen) */
    if (fabsf(x - sLastX) > 0.3f && fabsf(x - sLastX) < 20.0f) {
        const int way = x > sLastX ? 1 : -1;
        sRun = (sRun * way > 0) ? sRun + way : way;
        sAway = (sRun >= 10 || sRun <= -10) && front * (float)way < 0.0f ? sAway + 1 : 0;
        if (sAway >= 20 && sLogged < 4) {
            /* (out of Mario's control: a scene or the partner change's hop out of him, moved by the game's own
               scripts with the host's own turn, as a TTYD partner is; logged apart, as evidence, not as the fault.
               b1117's pm64_npcs rows: 4 lines each in the 120 frames after "Come along", Mario standing) */
            /* (in the air: the hop out of Mario as a partner changes, its host turned as a TTYD partner's is through
               the jump, Mario in control: logged apart too. gw10_b2's pm64_npcs_goombario: 4 lines just after he
               joined by the Partner wheel's tap) */
            const int ctrl = marioChkCtrl();
            const PartyEntry* party = partyGetPtr(marioGetPartyId());
            const int air = party != NULL && ((party->flags & (PARTY_FLAG_IS_JUMPING | PARTY_FLAG_IS_FALLING)) != 0 ||
                                              (party->flags & PARTY_FLAG_IS_GROUNDED) == 0);
            sLogged++;
            printf("[pm64] field facing%s: %s faces away from where it walks (%s), at %.0f, frame %u, motion %d, flags "
                   "0x%x\n",
                   !ctrl ? ", out of Mario's control" : air ? ", in the air" : "", kWho[p].english,
                   way > 0 ? "right" : "left", x, gp != NULL ? (unsigned)gp->retraceCount : 0u,
                   party != NULL ? (int)party->motionId : -1, party != NULL ? (unsigned)party->flags : 0u);
            fflush(stdout);
        }
    } else {
        sRun = 0;
        sAway = 0;
    }
    sLastX = x;
}

/* tests (TTYD_PM64_LOG): the look Mario's partner in the field is drawn with, each time it changes (p 0 its own) */
static void fieldPartnerLookLog(int poseId, int p) {
    static int sLast = -1;
    if (gp == NULL || gp->inBattle || !partnerPose(poseId) || p == sLast || !pm64Log()) {
        return;
    }
    sLast = p;
    printf("[pm64] the field partner drawn as %s\n", p > 0 && p < PM64_PARTNER_COUNT ? kWho[p].english : "itself");
    fflush(stdout);
}

/* --- the partners' own TTYD models (the Lab pm64_integration; pm64_models_pc.c, pm64_partner_motions.py)
 *
 * The models' animations are the same names for all eight: what the partner is doing, field (kAnims' A_*) or
 * battle (kBattleRows' B_*), as one of them. A battle row of a move's own (kBattlePose, a PM64 script's) is its
 * move, A_1. */
static const char* const kModelField[A_COUNT] = {"S_1", "W_1", "R_1", "J_1", "F_1", "T_1", "D_1", "Y_1", "A_1"};
static const char* const kModelBattle[B_COUNT] = {
    "S_1", "W_1", "R_1", "J_1", "F_1", "T_1", "D_1", "Y_1", "A_1", /* (A_* order) */
    "D_2", "D_3", "Z_2", "N_1", "X_1", "G_1", "Y_1", "Y_1",        /* low KO still sleep dizzy guard appeal item */
    "D_1", "S_1", "Y_1",                                           /* burnt hurt, burnt, victory */
};

static const char* modelAnimOf(int p, int battle, int row, const char* hostAnim, int ride) {
    int b;
    if (ride) {
        return "A_1";
    }
    if (!battle) {
        return kModelField[fieldMoveOf(p, hostAnim)];
    }
    for (b = 0; b < B_COUNT; b++) {
        if (kBattleRows[p][b] == row) {
            return kModelBattle[b];
        }
    }
    for (b = 0; b < A_COUNT; b++) {
        if (kAnims[p][1][b] == row) {
            return kModelField[b];
        }
    }
    return "A_1";
}

/* a posed model's host's paper turn (portAnimPoseStepTurn), stepped once a frame whichever of the model's passes
 * comes first (the model draws in more than one; the sprite only in its stage), the same turn for the rest */
static float hostTurn(int poseId, float rotY, float* flip) {
    static struct {
        int pose;
        unsigned frame;
        float turn, flip;
    } sTurn[16];
    int i, free = -1;
    if (portPaperShadowPass()) {
        return portAnimPoseStepTurn(poseId, rotY, flip); /* (not stepped there) */
    }
    for (i = 0; i < 16; i++) {
        if (sTurn[i].pose == portAnimPoseKey(poseId) + 1) {
            break;
        }
        if (free < 0 && (sTurn[i].pose == 0 || sTurn[i].frame + 2u < gp->retraceCount)) {
            free = i;
        }
    }
    if (i == 16) {
        i = free >= 0 ? free : 0;
        sTurn[i].pose = portAnimPoseKey(poseId) + 1;
        sTurn[i].frame = gp->retraceCount - 1u;
    }
    if (sTurn[i].frame != gp->retraceCount) {
        sTurn[i].frame = gp->retraceCount;
        sTurn[i].turn = portAnimPoseStepTurn(poseId, rotY, &sTurn[i].flip);
    }
    *flip = sTurn[i].flip;
    return sTurn[i].turn;
}

/* the model's place where the sprite's would be moved: under Mario on a ride, over him carrying him, a flier's
 * hover (pm64_follow_pc.c: its lift and Flurrie's bob), Bow closing on Mario for Outta Sight (as drawAs does for the
 * sprite; draw only) */
static void modelPlace(int poseId, int p, int own, int ride, Mtx m) {
    const MarioWork* mario = marioGetPtr();
    if (ride == 1 && mario != NULL) {
        m[0][3] = mario->position.x;
        m[1][3] = mario->position.y - (p == PM64_PARTNER_LAKILESTER ? 2.0f : 4.0f);
        m[2][3] = mario->position.z + (p == PM64_PARTNER_LAKILESTER ? -2.0f : 1.0f);
    } else if (ride == 2 && p == PM64_PARTNER_PARAKARRY) {
        m[1][3] += 30.0f;
    } else {
        m[1][3] += portPm64FollowHover(poseId, p);
    }
    if (ride == 0 && p == PM64_PARTNER_BOW && own && mario != NULL) {
        const float v = portPm64BowVeil();
        if (v > 0.0f) {
            m[0][3] += (mario->position.x - m[0][3]) * v;
            m[1][3] += (mario->position.y + 18.0f - m[1][3]) * v;
            m[2][3] += (mario->position.z + 4.0f - m[2][3]) * v;
        }
    }
}

/* tests: once a launch for each partner and place, "TTYD look" drawing a partner as a TTYD model (field, battle, world:
 * standing about as an NPC or a co-op player's, menu: the Party tab) */
static void ttydLookLog(int p, const char* where) {
    static unsigned sTold[4];
    const int w = where[0] == 'b' ? 1 : where[0] == 'w' ? 2 : where[0] == 'm' ? 3 : 0;
    if (p <= 0 || p >= PM64_PARTNER_COUNT || (sTold[w] & (1u << p))) {
        return;
    }
    sTold[w] |= 1u << p;
    printf("[pm64] TTYD look: %s drawn as a TTYD model (%s)\n", kWho[p].english, where);
    fflush(stdout);
}

/* tests (TTYD_PM64_LOG): the TTYD look's timing against PM64's own. PM64 steps its game every other retrace (30 a
 * second) and takes 2 off a sprite part's wait each step (sprite.c spr_set_anim_timescale: timeScale * 2), so a
 * row's waits are 60ths of a second; the posed model's clock is the sprite's, stepped once a TTYD retrace (60 a
 * second). spriteLoop: the sprite row's true loop in 60ths, played out step by step from the ROM's own commands
 * (past any lead-in: the first state that comes back); -1 none within 4000. */
#define RATE_LEAD 600
#define RATE_SPAN 1200
static int spriteLoop(int sprite, int row, unsigned skip) {
    /* what's drawn each 60th (every part's raster, palette, place, turn and size; not the parts in skip: those the
       model draws from the sprite as it is each frame), hashed; the loop: the shortest period those repeat with over
       RATE_SPAN 60ths past the lead-in (1: a still drawing) */
    static Pm64Anim a;
    static unsigned h[RATE_LEAD + 2 * RATE_SPAN + 1];
    int t, i, T;
    portPm64AnimStart(&a, portPm64NpcSprite(sprite), row);
    if (a.sprite == NULL || a.count <= 0) {
        return -1;
    }
    for (t = 0; t <= RATE_LEAD + 2 * RATE_SPAN; t++) {
        unsigned k = 2166136261u;
        for (i = 0; i < a.count; i++) {
            const Pm64Part* q = &a.part[i];
            const float v[9] = {q->x, q->y, q->z, q->rx, q->ry, q->rz, q->sx, q->sy, q->sz};
            int j;
            if (skip & (1u << i)) {
                continue;
            }
            k = (k ^ (unsigned)q->raster) * 16777619u;
            k = (k ^ (unsigned)q->palette) * 16777619u;
            for (j = 0; j < 9; j++) {
                k = (k ^ (unsigned)(int)lroundf(v[j] * 64.0f)) * 16777619u;
            }
        }
        h[t] = k;
        portPm64AnimStep(&a, 1.0f);
    }
    for (T = 1; T <= RATE_SPAN; T++) {
        for (t = RATE_LEAD; t < RATE_LEAD + RATE_SPAN && h[t] == h[t + T]; t++) {
        }
        if (t == RATE_LEAD + RATE_SPAN) {
            return T;
        }
    }
    return -1;
}

static unsigned followed(int p, int battle, int row) {
    unsigned m = 0;
    int c;
    for (c = 0; c < PM64_MAX_PARTS; c++) {
        if (portPm64PoseFollows(p, battle, row, c)) {
            m |= 1u << c;
        }
    }
    return m;
}

/* every looping posed row of every partner: its poses' loop against the sprite's (once, at the first rateLog) */
static void rateTable(void) {
    int p, i, battle, row, frames, loop, keep, n = 0, ok = 0;
    for (p = 1; p < PM64_PARTNER_COUNT; p++) {
        for (i = 0; portPm64PoseRowAt(p, i, &battle, &row); i++) {
            int t;
            const char* anim = portPm64PoseAnim(p, battle, row, &frames, &loop, &keep);
            if (anim == NULL || !loop || frames <= 0) {
                continue;
            }
            t = spriteLoop(kWho[p].sprite + (battle ? 8 : 0), row, followed(p, battle, row));
            n++;
            /* (a loop of the poses may hold whole loops of the sprite's: the same timing) */
            if (portPm64ModelHasAnim(p, anim) || (t > 0 && frames % t == 0)) {
                ok++;
            } else {
                printf("[pm64] rate: off: %s %c%d: PM64 loop %d/60 s, poses %d frames\n", kWho[p].english,
                       battle ? 'B' : 'F', row, t, frames);
            }
        }
    }
    printf("[pm64] rate: %d of %d looping rows on PM64's own timing\n", ok, n);
    fflush(stdout);
}

/* the row being played: its model's loop measured in retraces (from one wrap of the clock to the next) against the
 * sprite's; once a launch for each partner and row */
static void rateLog(int p, int battle, int row, int frames, int loop, int slot, float clock) {
    static int sTable;
    static struct {
        int key, first, base, last;
        unsigned at;
    } sRate[PLAYS];
    static unsigned sTold[PM64_PARTNER_COUNT][2][2]; /* (rows 0..63) */
    const int key = (p << 9) | (battle << 8) | (row & 0xFF) | 0x10000;
    int w;
    if (!sTable) {
        sTable = 1;
        rateTable();
    }
    if (!loop || frames <= 0 || slot < 0 || slot >= PLAYS || row < 0 || row >= 64 ||
        (sTold[p][battle][row >> 5] & (1u << (row & 31)))) {
        return;
    }
    w = (int)(clock / (float)frames);
    if (sRate[slot].key != key || w < sRate[slot].last) {
        /* (a new row, or the clock restarted: the count starts at the next wrap) */
        sRate[slot].key = key;
        sRate[slot].first = sRate[slot].last = w;
        sRate[slot].base = -1;
        return;
    }
    sRate[slot].last = w;
    if (w == sRate[slot].first) {
        return;
    }
    if (sRate[slot].base < 0 || w > sRate[slot].base + 1) {
        sRate[slot].base = w;
        sRate[slot].at = gp->retraceCount;
        return;
    }
    if (w == sRate[slot].base + 1) {
        /* (a loop plays at its rate, kTtydLoopRate times any strideRate: its frames over that many retraces, give or
           take the one it wrapped in) */
        const unsigned took = gp->retraceCount - sRate[slot].at;
        const float rate = sPlay[slot].rate > 0.0f ? sPlay[slot].rate : loopRate(p, battle, row);
        const float want = (float)frames / rate;
        sTold[p][battle][row >> 5] |= 1u << (row & 31);
        printf("[pm64] rate: %s %c%d played: model loop %u retraces (poses %d frames at %.2fx, %s), PM64 loop %d/60 s\n",
               kWho[p].english, battle ? 'B' : 'F', row, took, frames, rate,
               fabsf((float)took - want) <= 1.5f ? "on time" : "OFF",
               spriteLoop(kWho[p].sprite + (battle ? 8 : 0), row, followed(p, battle, row)));
        fflush(stdout);
    }
}

/* the Party tab (TTYD_PM64_LOG): a partner behind the one picked drawn still and greyed as the TTYD ones there */
static void menuBehindLog(int p, const AnimationPose* host) {
    static unsigned sTold;
    if ((sTold & (1u << p)) || !(host->materialFlag & ANIM_MATERIAL_FLAG_EVT_COLOR) || host->materialColor.r != 0x80) {
        return;
    }
    sTold |= 1u << p;
    printf("[pm64] Party tab: behind, still and dimmed: %s\n", kWho[p].english);
    fflush(stdout);
}

/* tests (TTYD_PM64_LOG): each animation Mario's partner's model plays, as it changes ("[pm64] model: ...") */
static void modelLog(int p, int battle, const char* want) {
    static int sLastP, sLogged;
    static char sLast[16];
    if (sLogged >= 200 || (p == sLastP && !strcmp(sLast, want))) {
        return;
    }
    sLastP = p;
    snprintf(sLast, sizeof(sLast), "%s", want);
    sLogged++;
    printf("[pm64] model: %s drawn as %s, %s (%s)\n", kWho[p].english, portPm64PartnerModel(p), want,
           battle ? "battle" : "field");
    fflush(stdout);
}

/* --- the models moved as the PM64 sprites move
 *
 * A partner's model mirrors his own Paper Mario 64 animation: the sprite's row plays as it would (playOf, PM64's
 * timing), and each frame its drawing is measured (where its pixels' weight sits, which way its shape leans, how
 * squashed or stretched it is, against the row he stands in) and the model's whole body is moved, leant and
 * squashed alike; the model's own animation (feet, a key, a cloud: pm64_partner_motions.py) takes one of the
 * sprite's loops. All measured on the player's own ROM as it plays: nothing of it is kept. */
typedef struct {
    float a, x, y, xx, yy, xy, bottom; /* alpha weight, its centre, second moments about it, the lowest drawn row */
} Shape;
#define SHAPE_SPRITES 16 /* (the eight's field and battle sprites) */
#define SHAPE_RASTERS 320
static struct {
    const Pm64Sprite* s;
    unsigned gen;
    unsigned char done[SHAPE_RASTERS];
    Shape r[SHAPE_RASTERS];
    signed char refDone;
    Shape ref;
    short period[64]; /* by row: 0 not known, -1 none (a row that doesn't loop), else frames */
} sShapes[SHAPE_SPRITES];

static int shapeSlot(const Pm64Sprite* s) {
    int i, free = -1;
    for (i = 0; i < SHAPE_SPRITES; i++) {
        if (sShapes[i].s == s && sShapes[i].gen == portPm64Generation()) {
            return i;
        }
        if (free < 0 && (sShapes[i].s == NULL || sShapes[i].gen != portPm64Generation())) {
            free = i;
        }
    }
    i = free >= 0 ? free : (int)(((uintptr_t)s >> 4) % SHAPE_SPRITES);
    memset(&sShapes[i], 0, sizeof(sShapes[i]));
    sShapes[i].s = s;
    sShapes[i].gen = portPm64Generation();
    return i;
}

/* a raster's shape, about the part's point (x across from its middle, y up from its foot), as drawParts lays it */
static const Shape* rasterShape(int slot, int i) {
    static uint8_t px[256 * 256 * 4];
    Shape* o;
    int w, h, x, y;
    if (i < 0 || i >= SHAPE_RASTERS) {
        return NULL;
    }
    o = &sShapes[slot].r[i];
    if (sShapes[slot].done[i]) {
        return o->a > 0.0f ? o : NULL;
    }
    sShapes[slot].done[i] = 1;
    memset(o, 0, sizeof(*o));
    if (!portPm64SpriteRaster(sShapes[slot].s, i, &w, &h, NULL) || w <= 0 || h <= 0 || w * h > 256 * 256 ||
        !portPm64SpriteRGBA(sShapes[slot].s, i, -1, px)) {
        return NULL;
    }
    o->bottom = (float)h;
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            const float al = (float)px[((size_t)y * w + x) * 4 + 3] / 255.0f;
            const float fx = (float)x + 0.5f - (float)(w / 2), fy = (float)(h - y) - 0.5f;
            if (al <= 0.0f) {
                continue;
            }
            o->a += al;
            o->x += al * fx;
            o->y += al * fy;
            o->xx += al * fx * fx;
            o->yy += al * fy * fy;
            o->xy += al * fx * fy;
            if (fy - 0.5f < o->bottom) {
                o->bottom = fy - 0.5f;
            }
        }
    }
    if (o->a > 0.0f) {
        o->x /= o->a;
        o->y /= o->a;
        o->xx = o->xx / o->a - o->x * o->x;
        o->yy = o->yy / o->a - o->y * o->y;
        o->xy = o->xy / o->a - o->x * o->y;
    }
    return o->a > 0.0f ? o : NULL;
}

/* the whole drawing's shape this frame (each part scaled, turned about z and placed as drawParts does) */
static int frameShape(int slot, const Pm64Anim* a, Shape* out) {
    double A = 0.0, X = 0.0, Y = 0.0, XX = 0.0, YY = 0.0, XY = 0.0;
    float bottom = 1e9f;
    int i;
    for (i = 0; i < a->count; i++) {
        const Pm64Part* p = &a->part[i];
        const Shape* r = p->raster >= 0 ? rasterShape(slot, p->raster) : NULL;
        float sx, sy, c, s, mx, my, cxx, cyy, cxy, wgt;
        if (r == NULL) {
            continue;
        }
        sx = p->sx * cosf(0.017453292f * p->ry);
        sy = p->sy * cosf(0.017453292f * p->rx);
        c = cosf(0.017453292f * p->rz);
        s = sinf(0.017453292f * p->rz);
        /* scaled, then turned: the centre, and the moments (R S C S R^T) */
        mx = c * (r->x * sx) - s * (r->y * sy) + p->x;
        my = s * (r->x * sx) + c * (r->y * sy) + p->y;
        {
            const float axx = r->xx * sx * sx, ayy = r->yy * sy * sy, axy = r->xy * sx * sy;
            cxx = c * c * axx - 2.0f * c * s * axy + s * s * ayy;
            cyy = s * s * axx + 2.0f * c * s * axy + c * c * ayy;
            cxy = c * s * (axx - ayy) + (c * c - s * s) * axy;
        }
        wgt = r->a * fabsf(sx * sy);
        if (wgt <= 0.0f) {
            continue;
        }
        A += wgt;
        X += wgt * mx;
        Y += wgt * my;
        XX += wgt * (cxx + mx * mx);
        YY += wgt * (cyy + my * my);
        XY += wgt * (cxy + mx * my);
        if (p->y + r->bottom * sy < bottom) {
            bottom = p->y + r->bottom * sy;
        }
    }
    if (A <= 0.0) {
        return 0;
    }
    out->a = (float)A;
    out->x = (float)(X / A);
    out->y = (float)(Y / A);
    out->xx = (float)(XX / A) - out->x * out->x;
    out->yy = (float)(YY / A) - out->y * out->y;
    out->xy = (float)(XY / A) - out->x * out->y;
    out->bottom = bottom;
    return 1;
}

/* a row's loop in frames, played through once on the side (PM64's own timing); -1 if it doesn't loop */
static int rowPeriod(int slot, int row) {
    enum { FRAMES = 300, FROM = 90 };
    static Pm64Anim a;
    static unsigned sig[FRAMES];
    int t, per, i;
    if (row < 0 || row >= 64) {
        return -1;
    }
    if (sShapes[slot].period[row] != 0) {
        return sShapes[slot].period[row];
    }
    portPm64AnimStart(&a, sShapes[slot].s, row);
    for (t = 0; t < FRAMES; t++) {
        unsigned hsh = 2166136261u;
        for (i = 0; i < a.count; i++) {
            const Pm64Part* p = &a.part[i];
            const int v[6] = {p->raster, p->palette, (int)floorf(p->x * 4.0f), (int)floorf(p->y * 4.0f),
                              (int)floorf(p->rz), (int)floorf(p->sy * 100.0f)};
            int k;
            for (k = 0; k < 6; k++) {
                hsh = (hsh ^ (unsigned)v[k]) * 16777619u;
            }
        }
        sig[t] = hsh;
        portPm64AnimStep(&a, 1.0f);
    }
    sShapes[slot].period[row] = -1;
    for (per = 2; per <= (FRAMES - FROM) / 2; per++) {
        for (t = FROM; t < FRAMES - per && sig[t] == sig[t + per]; t++) {
        }
        if (t >= FRAMES - per) {
            sShapes[slot].period[row] = (short)per;
            break;
        }
    }
    return sShapes[slot].period[row];
}

/* the shape of the row he stands in (its first frame): what the model's own shape is, unmoved */
static const Shape* refShape(int slot, int idleRow) {
    if (!sShapes[slot].refDone) {
        static Pm64Anim a;
        portPm64AnimStart(&a, sShapes[slot].s, idleRow);
        sShapes[slot].refDone = frameShape(slot, &a, &sShapes[slot].ref) ? 1 : -1;
    }
    return sShapes[slot].refDone > 0 ? &sShapes[slot].ref : NULL;
}

static float axisAngle(const Shape* s, float* aniso) {
    const float tr = s->xx + s->yy, d = sqrtf((s->xx - s->yy) * (s->xx - s->yy) + 4.0f * s->xy * s->xy);
    *aniso = tr > 0.0f ? d / tr : 0.0f;
    return 0.5f * atan2f(2.0f * s->xy, s->xx - s->yy) * 57.29578f;
}

/* the models' heights in their own units (pm64_partner_motions.py PARTNERS), by PM64 partner number */
static const float kModelHeight[PM64_PARTNER_COUNT] = {0, 13.0f, 20.0f, 15.0f, 23.0f, 15.0f, 16.0f, 25.0f, 14.0f};

static struct {
    int poseId1;
    float dx, dy, tilt, sx, sy;
} sDrive[PLAYS];

/* the sprite's move this frame, from its idle shape: the centre's move (sprite pixels), the lean (degrees), the
 * squash; then put on m (the model's matrix) about the model's middle. f: the sprite's x as the model's (-1 where
 * the sprite is drawn mirrored). k: model units a sprite pixel. Returns the row's loop for the model's timing. */
static float driveModel(int poseId, int sprite, int row, int idleRow, int still, float f, float k, float pivot,
                        Mtx m) {
    const Pm64Sprite* s = portPm64NpcSprite(sprite);
    const Pm64Anim* a;
    const Shape* ref;
    Shape cur;
    int slot, d, per;
    float tdx = 0.0f, tdy = 0.0f, tilt = 0.0f, sx = 1.0f, sy = 1.0f;
    Mtx t;
    if (s == NULL || row < 0) {
        return 0.0f;
    }
    slot = shapeSlot(s);
    a = playOf(poseId, sprite, row);
    per = rowPeriod(slot, row);
    ref = refShape(slot, idleRow);
    if (!still && ref != NULL && a->sprite != NULL && frameShape(slot, a, &cur)) {
        float anR, anC, c, sn, cxx, cyy;
        const float thR = axisAngle(ref, &anR), thC = axisAngle(&cur, &anC);
        if (anR > 0.12f && anC > 0.12f) {
            tilt = thC - thR;
            while (tilt > 90.0f) {
                tilt -= 180.0f;
            }
            while (tilt <= -90.0f) {
                tilt += 180.0f;
            }
            tilt = tilt > 60.0f ? 60.0f : tilt < -60.0f ? -60.0f : tilt;
        }
        /* the squash: the moments with the lean taken off */
        c = cosf(-0.017453292f * tilt);
        sn = sinf(-0.017453292f * tilt);
        cxx = c * c * cur.xx - 2.0f * c * sn * cur.xy + sn * sn * cur.yy;
        cyy = sn * sn * cur.xx + 2.0f * c * sn * cur.xy + c * c * cur.yy;
        sx = ref->xx > 0.0f ? sqrtf(cxx / ref->xx) : 1.0f;
        sy = ref->yy > 0.0f ? sqrtf(cyy / ref->yy) : 1.0f;
        sx = sx > 1.35f ? 1.35f : sx < 0.72f ? 0.72f : sx;
        sy = sy > 1.35f ? 1.35f : sy < 0.72f ? 0.72f : sy;
        tdx = cur.x - ref->x;
        tdy = cur.y - ref->y;
        tdx = tdx > 14.0f ? 14.0f : tdx < -14.0f ? -14.0f : tdx;
        tdy = tdy > 60.0f ? 60.0f : tdy < -8.0f ? -8.0f : tdy;
    }
    /* a little smoothing (a sprite's frames are drawn whole: a jump between two is a step, not a slide) */
    for (d = 0; d < PLAYS && sDrive[d].poseId1 != portAnimPoseKey(poseId) + 1; d++) {
    }
    if (d == PLAYS) {
        d = slotOf(poseId);
        sDrive[d].poseId1 = portAnimPoseKey(poseId) + 1;
        sDrive[d].dx = tdx;
        sDrive[d].dy = tdy;
        sDrive[d].tilt = tilt;
        sDrive[d].sx = sx;
        sDrive[d].sy = sy;
    } else {
        sDrive[d].dx += (tdx - sDrive[d].dx) * 0.6f;
        sDrive[d].dy += (tdy - sDrive[d].dy) * 0.6f;
        sDrive[d].tilt += (tilt - sDrive[d].tilt) * 0.6f;
        sDrive[d].sx += (sx - sDrive[d].sx) * 0.6f;
        sDrive[d].sy += (sy - sDrive[d].sy) * 0.6f;
    }
    PSMTXTrans(t, f * sDrive[d].dx * k, sDrive[d].dy * k + pivot, 0.0f);
    PSMTXConcat(m, t, m);
    PSMTXRotRad(t, 'z', f * 0.017453292f * sDrive[d].tilt);
    PSMTXConcat(m, t, m);
    PSMTXScale(t, sDrive[d].sx, sDrive[d].sy, 1.0f);
    PSMTXConcat(m, t, m);
    PSMTXTrans(t, 0.0f, -pivot, 0.0f);
    PSMTXConcat(m, t, m);
    return per > 0 ? (float)per : 0.0f;
}

/* tests and side-by-side sheets ($TTYD_PM64_GALLERY): Mario's partner shows every PM64 partner's rows in
 * turn, the model on Mario's left and the sprite on his right, both facing left (-x: the PM64 sprites' way, the model
 * unturned) at the same frame of the same clock; then the scenario's end. -1: not on, else the row (and *pOut the
 * partner, *stageOut 1 for a battle row).
 *   without $TTYD_PM64_POSES: the battle rows, 64 frames each, the model moved as the sprite (driveModel), shots
 *     gal_<p>_<row>_<n> at 3 moments (pm64int_model_gallery)
 *   with it ($TTYD_PM64_POSES=1): every field and battle row the partner plays and every posed one, each for its
 *     own loop (the poses' frames, else the sprite row's), a shot every $TTYD_PM64_GALLERY_EVERY frames (default
 *     every frame) gal_<p>_<F|B><row>_f<frame>, on the gallery's sheet (galleryBackdrop) for pm64_poses.py diff;
 *     $TTYD_PM64_GALLERY_P=<n>: that partner only. A row without a pose: the model in its still pose. */
#define GAL_ROWS 96
static struct {
    int on, poses, only, every;
    int p, i, t, n, dur, done;
    unsigned last, shot;
    signed char stage[GAL_ROWS];
    signed char row[GAL_ROWS];
} sGal = {-1};

static void galleryAdd(int stage, int row) {
    int k;
    const char* only = getenv("TTYD_PM64_GALLERY_ROWS"); /* "B10,B11,B12": those rows only (the hurt GIFs) */
    if (row < 0 || sGal.n >= GAL_ROWS) {
        return;
    }
    if (only != NULL && only[0] != '\0') {
        char want[8];
        const char* at = only;
        const size_t len = (size_t)snprintf(want, sizeof(want), "%c%d", stage ? 'B' : 'F', row);
        int hit = 0;
        while ((at = strstr(at, want)) != NULL && !hit) {
            hit = (at == only || at[-1] == ',') && (at[len] == '\0' || at[len] == ',');
            at += len;
        }
        if (!hit) {
            return;
        }
    }
    for (k = 0; k < sGal.n; k++) {
        if (sGal.stage[k] == stage && sGal.row[k] == row) {
            return; /* (each once, in order) */
        }
    }
    sGal.stage[sGal.n] = (signed char)stage;
    sGal.row[sGal.n] = (signed char)row;
    sGal.n++;
}

static void galleryList(int p) {
    int b, i, battle, row;
    sGal.n = 0;
    if (sGal.poses) {
        for (b = 0; b < A_COUNT; b++) {
            galleryAdd(0, kAnims[p][0][b]);
        }
    }
    for (b = 0; b < B_COUNT; b++) {
        galleryAdd(1, kBattleRows[p][b]);
    }
    for (i = 0; i < (int)(sizeof(kBattlePose) / sizeof(kBattlePose[0])); i++) {
        if (kBattlePose[i].p == p && kBattlePose[i].anim >= 0) {
            galleryAdd(1, kBattlePose[i].anim);
        }
    }
    if (sGal.poses) {
        for (b = 0; b < A_COUNT; b++) {
            galleryAdd(1, kAnims[p][1][b]);
        }
        for (i = 0; portPm64PoseRowAt(p, i, &battle, &row); i++) {
            galleryAdd(battle, row);
        }
    }
}

/* an entry's length: the pose's frames (and its last held, a one-shot), else the sprite row's loop */
static int galleryDur(int p, int stage, int row) {
    int frames = 0, loop = 1, per;
    const Pm64Sprite* s;
    if (!sGal.poses) {
        return 64;
    }
    if (portPm64PoseAnim(p, stage, row, &frames, &loop, NULL) != NULL && frames > 0) {
        per = frames + (loop ? 0 : 1);
        /* (a one- or two-frame row held a few frames more: a shot still on its way from the row before would
           otherwise leave it unshot, as Goombario's B10/B12 and Parakarry's B13/B16 were) */
        per = per < 8 ? 8 : per;
        return per > 600 ? 600 : per;
    }
    s = portPm64NpcSprite(kWho[p].sprite + (stage ? 8 : 0));
    per = s != NULL ? rowPeriod(shapeSlot(s), row) : -1;
    return per > 0 ? per : 60;
}

static void galleryStart(void) {
    const char* e;
    sGal.on = getenv("TTYD_PM64_GALLERY") != NULL && atoi(getenv("TTYD_PM64_GALLERY")) > 0;
    sGal.poses = portPm64PosesOn();
    e = getenv("TTYD_PM64_GALLERY_P");
    sGal.only = e != NULL && atoi(e) > 0 && atoi(e) < PM64_PARTNER_COUNT ? atoi(e) : 0;
    e = getenv("TTYD_PM64_GALLERY_EVERY");
    sGal.every = e != NULL && atoi(e) > 0 ? atoi(e) : 1;
    sGal.p = sGal.only ? sGal.only : 1;
    sGal.i = sGal.t = sGal.done = 0;
    sGal.dur = -1;
    galleryList(sGal.p);
}

static int galleryRow(int* pOut, int* stageOut) {
    if (sGal.on < 0) {
        galleryStart();
    }
    if (!sGal.on || sGal.done || gp == NULL) {
        return -1;
    }
    if (sGal.dur < 0) {
        sGal.dur = sGal.n > 0 ? galleryDur(sGal.p, sGal.stage[0], sGal.row[0]) : 1;
    }
    if (sGal.last != gp->retraceCount) {
        sGal.last = gp->retraceCount;
        if (!sGal.poses && sGal.n > 0 && (sGal.t == 12 || sGal.t == 32 || sGal.t == 52)) {
            char name[48];
            snprintf(name, sizeof(name), "gal_%d_%02d_%d", sGal.p, sGal.row[sGal.i], sGal.t / 20);
            portShotRequest(name);
        }
        if (sGalHold && sGal.n > 0) {
            /* (a shot of this frame waiting for the one before it: the row held at this frame) */
        } else if (++sGal.t >= sGal.dur || sGal.n == 0) {
            sGal.t = 0;
            if (++sGal.i >= sGal.n) {
                sGal.i = 0;
                if (sGal.only || ++sGal.p >= PM64_PARTNER_COUNT) {
                    sGal.done = 1;
                    printf("[pm64] gallery: done\n");
                    fflush(stdout);
                    return -1;
                }
                galleryList(sGal.p);
            }
            sGal.dur = sGal.n > 0 ? galleryDur(sGal.p, sGal.stage[sGal.i], sGal.row[sGal.i]) : 1;
            if (sGal.n > 0 && pm64Log()) {
                printf("[pm64] gallery: %s %s row %d, %d frames%s\n", kWho[sGal.p].english,
                       sGal.stage[sGal.i] ? "battle" : "field", sGal.row[sGal.i], sGal.dur,
                       portPm64PoseAnim(sGal.p, sGal.stage[sGal.i], sGal.row[sGal.i], NULL, NULL, NULL) != NULL
                           ? " (posed)"
                           : "");
                fflush(stdout);
            }
        }
    }
    if (sGal.n == 0) {
        return -1;
    }
    *pOut = sGal.p;
    *stageOut = sGal.stage[sGal.i];
    return sGal.row[sGal.i];
}

static unsigned sGalWheelGone; /* (the last frame the Partner wheel was up, or the gallery's first) */
static unsigned long long sGalWheelMs; /* (and the clock then) */

/* this machine's clock in ms (SDL's on Aurora; headless has no wheel) */
static unsigned long long galleryMs(void) {
#ifdef TTYD_BACKEND_AURORA
    return SDL_GetTicks();
#else
    return 0u;
#endif
}

/* the poses gallery's shot of this frame (clock: the row's frame both show), once a frame */
static void galleryShot(int p, int stage, int row, float clock) {
    char name[48];
    const int f = (int)(clock + 0.5f);
    if (!sGal.poses || gp == NULL || sGal.shot == gp->retraceCount + 1 || f >= sGal.dur || f % sGal.every != 0) {
        return;
    }
    if (sGalWheelGone == 0u || gPortPartnerWheelOpen) {
        sGalWheelGone = gp->retraceCount | 1u;
        sGalWheelMs = galleryMs();
    }
    if (portShotPending() || gp->retraceCount - sGalWheelGone < 30u || galleryMs() - sGalWheelMs < 1500u) {
        /* (one still on its way: a shot queued now would be taken frames later, of another frame, under this one's
           name; so the gallery holds here, its clocks and the row, until it can be taken. Likewise at its start and
           while the Partner wheel is up, then 30 frames and 1.5 s more: the scenarios' $TTYD_WHEEL_TEST, which
           brings the partner out, covered the first rows' shots, and its fade outlasts 30 frames under TTYD_FAST;
           the wheel opens the frame the gallery starts, after that frame's shot was asked for) */
        sGalHold = 1;
        return;
    }
    sGalHold = 0;
    sGal.shot = gp->retraceCount + 1;
    snprintf(name, sizeof(name), "gal_%d_%c%d_f%d", p, stage ? 'B' : 'F', row, f);
    portShotRequest(name);
}

/* the poses gallery's sheet: a flat magenta wall just behind the two (over the map, Mario and the floor round
 * their feet) and two cyan marks under each one's feet (3 and 7 units down; the model's at x - 36, the sprite's
 * at x + 32), so pm64_poses.py diff can key the silhouettes off it and anchor them; drawn once a frame, before
 * them (drawn over everything, its depth written: whatever is drawn after behind it stays hidden, and nothing drawn
 * before it (the plaza's people walking by) keeps a depth that cuts holes in the two. GX writes no depth with its
 * test off (GXSetZMode's update needs compare on), so the test is on and always passes: before, something drawn
 * earlier, hidden behind the sheet, cut the sprite's body away in r57_kooper's F11/F14/F15/F17 rows) */
#define GAL_MODEL_X (-36.0f)
#define GAL_SPRITE_X 32.0f
#define GAL_COL 17.0f  /* (the model's column of the wall: half its width, wings out) */
#define GAL_DEEP 16.0f /* (how far behind the model that column stands) */
#define GAL_Z 30.0f
static void galleryQuad(float x0, float y0, float z0, float x1, float y1, float z1, int flat, GXColor c) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x0, y0, z0);
    GXColor4u8(c.r, c.g, c.b, c.a);
    GXPosition3f32(x1, y0, flat ? z0 : z1);
    GXColor4u8(c.r, c.g, c.b, c.a);
    GXPosition3f32(x1, y1, z1);
    GXColor4u8(c.r, c.g, c.b, c.a);
    GXPosition3f32(x0, y1, flat ? z1 : z0);
    GXColor4u8(c.r, c.g, c.b, c.a);
    GXEnd();
}

/* the sheet's flat colour state (GX), in the camera's view */
static void galleryFlatState(CameraEntry* cam) {
    GXSetCullMode(GX_CULL_NONE);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumIndStages(0);
    GXLoadPosMtxImm(cam->view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
}

/* the two cyan marks under each one's feet, colour only */
static void galleryMarkQuads(float x, float y, float z) {
    const GXColor mark = {0x00, 0xFF, 0xFF, 0xFF};
    int k;
    for (k = 0; k < 2; k++) {
        const float mx = x + (k == 0 ? GAL_MODEL_X : GAL_SPRITE_X);
        galleryQuad(mx - 0.6f, y - 3.6f, z + GAL_Z, mx + 0.6f, y - 2.4f, z + GAL_Z, 0, mark);
        galleryQuad(mx - 0.6f, y - 7.6f, z + GAL_Z, mx + 0.6f, y - 6.4f, z + GAL_Z, 0, mark);
    }
}

/* the marks again over the two, after the sprite (each pass): a body drawn below its feet (Goombario's B7, B8)
   covered them, and pm64_poses.py diff found no anchor marks */
static void galleryMarks(void) {
    const MarioWork* mario = marioGetPtr();
    CameraEntry* cam = camGetCurPtr();
    if (!sGal.poses || mario == NULL || cam == NULL || portPaperShadowPass()) {
        return;
    }
    galleryFlatState(cam);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    galleryMarkQuads(mario->position.x, mario->position.y, mario->position.z);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
}

static void galleryBackdrop(void) {
    static unsigned sDrawn;
    const GXColor key = {0xFF, 0x00, 0xFF, 0xFF};
    const MarioWork* mario = marioGetPtr();
    CameraEntry* cam = camGetCurPtr();
    float x, y, z;
    if (!sGal.poses || mario == NULL || cam == NULL || gp == NULL || sDrawn == gp->retraceCount + 1 ||
        portPaperShadowPass()) {
        return;
    }
    sDrawn = gp->retraceCount + 1;
    x = mario->position.x;
    y = mario->position.y;
    z = mario->position.z;
    galleryFlatState(cam);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    /* the wall 6 units behind them, but GAL_DEEP behind the model's column: a part turned that far back (a wing
     * at the back of its flap) still draws, while the floor shadows beside them stay behind the near wall; the
     * floor round their feet a hair under it */
    galleryQuad(x + GAL_MODEL_X - GAL_COL - 6.0f, y - 30.0f, z + GAL_Z - GAL_DEEP, x + GAL_MODEL_X + GAL_COL + 6.0f,
                y + 90.0f, z + GAL_Z - GAL_DEEP, 0, key); /* (wider: the near parts drawn over it close the seams) */
    galleryQuad(x - 90.0f, y - 30.0f, z + GAL_Z - 6.0f, x + GAL_MODEL_X - GAL_COL, y + 90.0f, z + GAL_Z - 6.0f, 0, key);
    galleryQuad(x + GAL_MODEL_X + GAL_COL, y - 30.0f, z + GAL_Z - 6.0f, x + 90.0f, y + 90.0f, z + GAL_Z - 6.0f, 0, key);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE); /* (the floor and marks: colour only, as before; a sprite's feet
                                                  a unit under the floor stay drawn) */
    galleryQuad(x - 90.0f, y - 0.05f, z + GAL_Z - GAL_DEEP, x + 90.0f, y - 0.05f, z + GAL_Z + 20.0f, 1, key);
    galleryMarkQuads(x, y, z);
}

/* the gallery's matrix for one of the two: Mario's place moved by dx, unturned (facing -x) */
static void galleryMtx(Mtx m, float dx) {
    const MarioWork* mario = marioGetPtr();
    PSMTXIdentity(m);
    if (mario != NULL) {
        m[0][3] = mario->position.x + dx;
        m[1][3] = mario->position.y;
        m[2][3] = mario->position.z + GAL_Z;
    }
}

/* Watt's static: PM64 keeps an electric crackle on her whenever she's out (world_watt and battle_watt start
 * fx_static_status at her middle and move it with her: following Mario, held, standing about, in battle). Here it's
 * the game's own crackle, TTYD's Electrified sparks (eff_spark), on her middle while she's drawn (any look: her
 * sprite, her paper model, the remake's); a few frames after she isn't (another partner out, the room or the battle
 * over), soft-deleted (it fades). One per drawn Watt: Mario's partner, one standing about, a co-op or online
 * player's; field and battle ones apart (the driver runs only the current mode's effects). */
#define WATT_STATICS 4
#define WATT_STATIC_MID 12.0f  /* her middle over her drawn place (after the hover), at her size */
#define WATT_STATIC_SIZE 0.7f  /* the ring's size at hers (eff_spark's own: 0.9, round a unit) */
#define WATT_STATIC_FRONT 8.0f /* towards the camera, so the ring isn't lost behind her (BSE_Biribiri: 10) */
static struct {
    int pose1; /* the pose + 1, 0 free */
    int battle;
    unsigned seen; /* gp->retraceCount of her last draw */
} sWattStatic[WATT_STATICS];

static void wattStaticName(int i, int battle, char* out, size_t size) {
    snprintf(out, size, "pm64watt%c%d", battle ? 'b' : 'f', i);
}

/* each opaque-stage draw of Watt, on her place's matrix (mtx: the host's, before the hover) */
static void wattStatic(int poseId, int own, float (*mtx)[4], float scale) {
    const unsigned now = gp->retraceCount;
    const int battle = gp->inBattle != 0;
    char name[16];
    Mtx at;
    EffectEntry* e;
    int i, free = -1;
    for (i = 0; i < WATT_STATICS; i++) {
        if (sWattStatic[i].pose1 == portAnimPoseKey(poseId) + 1 && sWattStatic[i].battle == battle) {
            break;
        }
        if (sWattStatic[i].pose1 == 0 && free < 0) {
            free = i;
        }
    }
    if (i == WATT_STATICS) {
        if (free < 0) {
            return;
        }
        i = free;
        sWattStatic[i].pose1 = portAnimPoseKey(poseId) + 1;
        sWattStatic[i].battle = battle;
    } else if (sWattStatic[i].seen == now) {
        return; /* (once a frame: a second pass on another matrix, a reflection, leaves it) */
    }
    sWattStatic[i].seen = now;
    PSMTXCopy(mtx, at);
    modelPlace(poseId, PM64_PARTNER_WATT, own, 0, at); /* (her hover, as her sprite and model are drawn) */
    wattStaticName(i, battle, name, sizeof(name));
    e = effNameToPtr(name);
    if (e == NULL) {
        e = effSparkEntry(0, at[0][3], at[1][3] + WATT_STATIC_MID * scale, at[2][3] + WATT_STATIC_FRONT);
        if (e == NULL || e->callback == NULL) {
            return;
        }
        effSetName(e, name);
        printf("[pm64] Watt's static on (%s, pose %d) at %.0f %.0f %.0f\n", battle ? "battle" : "field", poseId,
               at[0][3], at[1][3] + WATT_STATIC_MID * scale, at[2][3]);
        fflush(stdout);
    }
    portSparkHold(e, at[0][3], at[1][3] + WATT_STATIC_MID * scale, at[2][3] + WATT_STATIC_FRONT, WATT_STATIC_SIZE * scale);
}

/* each frame (portPm64FieldFrame): the static of a Watt no longer drawn fades */
void portPm64WattStaticFrame(void) {
    const unsigned now = gp != NULL ? gp->retraceCount : 0;
    char name[16];
    int i;
    for (i = 0; i < WATT_STATICS; i++) {
        if (sWattStatic[i].pose1 != 0 && now - sWattStatic[i].seen > 2) {
            EffectEntry* e;
            wattStaticName(i, sWattStatic[i].battle, name, sizeof(name));
            if ((e = effNameToPtr(name)) != NULL) {
                effSoftDelete(e);
            }
            sWattStatic[i].pose1 = 0;
            printf("[pm64] Watt's static off (%s)\n", sWattStatic[i].battle ? "battle" : "field");
            fflush(stdout);
        }
    }
}

/* PM64's floaters in battle: Watt and Bow stand 20 up there (partner_dma.c's home y; their TTYD hosts stand on the
 * floor), Watt bobbing 3 either way (watt.c WattFXUpdate: 15 degrees a PM64 frame, 7.5 a TTYD one). Drawn only
 * (the unit's place stays the host's, which the moves fly from), full at home and gone 40 away from it, so a move
 * leaves the height smoothly; none while knocked out. */
static float battleLift(int p, const BattleUnit* unit) {
    float dx, dz, d, w, lift;
    if (unit == NULL || (p != PM64_PARTNER_WATT && p != PM64_PARTNER_BOW) || unit->currentHp <= 0) {
        return 0.0f;
    }
    dx = unit->position.x - unit->homePosition.x;
    dz = unit->position.z - unit->homePosition.z;
    d = sqrtf(dx * dx + dz * dz) + fabsf(unit->position.y - unit->homePosition.y);
    w = d >= 40.0f ? 0.0f : 1.0f - d / 40.0f;
    if (w <= 0.0f) {
        return 0.0f;
    }
    lift = 20.0f;
    if (p == PM64_PARTNER_WATT) {
        lift += 3.0f * sinf(0.017453292f * 7.5f * (float)(gp->retraceCount % 48));
    }
    return lift * w;
}

/* --- Lakilester's spinies in the TTYD look: TTYD's own curled Spiny, the spiked egg its Lakitus throw (the disc's
 * c_jugemu, the egg part's JGM_P_1: unit_jyugem.c), as PM64's are balls (SpinySpin), not walking Spinies; not
 * PM64's flat sprite. A pose of the battle's pool, marked as ours (freed with the battle's poses). */
#define TGZ_MAGIC 0x4A474D50u /* (JGMP) */
#define TGZ_FILE "c_jugemu"
#define TGZ_SCALE 1.6f /* (the egg as big as PM64's balls read: about 32 of 640 across, against 20 at 1) */
#define TGZ_MID 9.0f   /* (its middle, over its bottom: the spin's centre) */
static int sTgzPose1;
static unsigned sTgzStepped;
static int tgzPose(void) {
    unsigned magic;
    int id;
    if (sTgzPose1 != 0) {
        AnimationPose* p = animPoseGetAnimPosePtr(sTgzPose1 - 1);
        memcpy(&magic, p->pad_16C, sizeof(magic));
        if ((p->flags & ANIM_POSE_FLAG_USED) && magic == TGZ_MAGIC &&
            !strcmp(animPoseGetAnimBaseDataPtr(sTgzPose1 - 1)->fileName, TGZ_FILE)) {
            return sTgzPose1 - 1;
        }
        sTgzPose1 = 0;
    }
    id = animPoseEntry(TGZ_FILE, 1);
    if (id < 0) {
        return -1;
    }
    magic = TGZ_MAGIC;
    memcpy(animPoseGetAnimPosePtr(id)->pad_16C, &magic, sizeof(magic));
    animPoseSetAnim(id, "JGM_P_1", TRUE);
    sTgzPose1 = id + 1;
    return id;
}
/* one TTYD Spiny at world (x, y, z), its bottom there, turned spin degrees about z (rolling as it flies) */
static void tgzDraw(float x, float y, float z, float spin) {
    const int id = tgzPose();
    Mtx m, t;
    int xlu;
    if (id < 0) {
        return;
    }
    if (sTgzStepped != gp->retraceCount) {
        sTgzStepped = gp->retraceCount;
        animPoseMain(id);
    }
    PSMTXTrans(m, x, y + TGZ_MID * TGZ_SCALE, z);
    if (spin != 0.0f) {
        PSMTXRotRad(t, 'z', 0.017453292f * spin);
        PSMTXConcat(m, t, m);
    }
    PSMTXScale(t, TGZ_SCALE, TGZ_SCALE, TGZ_SCALE);
    PSMTXConcat(m, t, m);
    PSMTXTrans(t, 0.0f, -TGZ_MID, 0.0f);
    PSMTXConcat(m, t, m);
    for (xlu = 2; xlu >= 1; xlu--) {
        animPoseDrawMtx(id, m, xlu, 0.0f, 1.0f);
    }
}

/* Spiny Surge's spinies in flight, each on its own (PM64's fx_throw_spiny: a new one per throw, the earlier still
 * flying, so a quick hand throws a stream): launched by lakilesterSpinyToss, stepped and drawn with Lakilester */
#define LAKI_SPINIES 24
static struct {
    int on;
    float sx, sy, sz, tx, ty, tz, height;
    int frame, frames, animOn;
    Pm64Anim a;
} sLakiSpinies[LAKI_SPINIES];
static unsigned sLakiSpiniesAt;
static void lakiSpinyLaunch(float sx, float sy, float sz, float tx, float ty, float tz, int frames, float height) {
    int i;
    if (gp->retraceCount - sLakiSpiniesAt > 30) {
        memset(sLakiSpinies, 0, sizeof(sLakiSpinies)); /* (an earlier battle's, gone) */
        sLakiSpiniesAt = gp->retraceCount - 1;
    }
    for (i = 0; i < LAKI_SPINIES && sLakiSpinies[i].on; i++) {
    }
    if (i == LAKI_SPINIES) {
        return;
    }
    sLakiSpinies[i].on = 1;
    sLakiSpinies[i].sx = sx;
    sLakiSpinies[i].sy = sy;
    sLakiSpinies[i].sz = sz;
    sLakiSpinies[i].tx = tx;
    sLakiSpinies[i].ty = ty;
    sLakiSpinies[i].tz = tz;
    sLakiSpinies[i].height = height;
    sLakiSpinies[i].frame = 0;
    sLakiSpinies[i].frames = frames > 0 ? frames : 1;
    sLakiSpinies[i].animOn = 0;
}
/* the spinies in flight, stepped once a frame and drawn (m: Lakilester's sprite matrix, its place replaced by
 * each spiny's; ttyd: TTYD's Spiny model instead of PM64's SpinySpin row) */
static void lakiSpiniesDraw(int sprite, Mtx m, const AnimationPose* pose, int ttyd) {
    const int step = sLakiSpiniesAt != gp->retraceCount;
    int i;
    if (gp->retraceCount - sLakiSpiniesAt > 30) {
        memset(sLakiSpinies, 0, sizeof(sLakiSpinies)); /* (not drawn for a while: an earlier battle's, gone) */
    }
    sLakiSpiniesAt = gp->retraceCount;
    for (i = 0; i < LAKI_SPINIES; i++) {
        float t, x, y, z;
        if (!sLakiSpinies[i].on) {
            continue;
        }
        if (step && ++sLakiSpinies[i].frame > sLakiSpinies[i].frames) {
            sLakiSpinies[i].on = 0;
            continue;
        }
        t = (float)sLakiSpinies[i].frame / (float)sLakiSpinies[i].frames;
        x = sLakiSpinies[i].sx + (sLakiSpinies[i].tx - sLakiSpinies[i].sx) * t;
        y = sLakiSpinies[i].sy + (sLakiSpinies[i].ty - sLakiSpinies[i].sy) * t +
            4.0f * sLakiSpinies[i].height * t * (1.0f - t);
        z = sLakiSpinies[i].sz + (sLakiSpinies[i].tz - sLakiSpinies[i].sz) * t;
        if (ttyd) {
            tgzDraw(x, y, z, -12.0f * (float)sLakiSpinies[i].frame);
        } else {
            Mtx s;
            if (!sLakiSpinies[i].animOn) {
                portPm64AnimStart(&sLakiSpinies[i].a, portPm64NpcSprite(sprite), 21); /* (SpinySpin) */
                sLakiSpinies[i].animOn = 1;
            } else if (step) {
                portPm64AnimStep(&sLakiSpinies[i].a, 1.0f);
            }
            if (sLakiSpinies[i].a.sprite == NULL) {
                continue;
            }
            PSMTXCopy(m, s);
            s[0][3] = x;
            s[1][3] = y;
            s[2][3] = z + 0.5f;
            drawSpriteTint(&sLakiSpinies[i].a, s, pose, 0);
        }
    }
}

/* Watt's sparks over her while she's charged (the rows of bolts alone, played beside his), on m: the sprite's
 * matrix (scaled, facing as she does) */
static void wattSparks(int slot, int sprite, int p, int anim, Mtx m, const AnimationPose* pose) {
    Mtx t;
    int over = sForcedOverlay;
    if (over < 0 && p == PM64_PARTNER_WATT && anim == 7 && sprite == kWho[p].sprite + 8) { /* (battle row 7) */
        over = 16;
    }
    if (over != sPlay[slot].overlay) {
        sPlay[slot].overlay = over;
        if (over >= 0) {
            portPm64AnimStart(&sPlay[slot].over, portPm64NpcSprite(sprite), over);
        }
    } else if (over >= 0) {
        portPm64AnimStep(&sPlay[slot].over, 1.0f);
    }
    if (p == PM64_PARTNER_LAKILESTER) {
        Mtx c;
        PSMTXCopy(m, c);
        sPlainSprite = 1;
        lakiSpiniesDraw(sprite, c, pose, portPm64PosesOn() && portPm64PartnerModel(p) != NULL);
        sPlainSprite = 0;
    }
    if (over >= 0 && sPlay[slot].over.sprite != NULL) {
        /* (in front of him, or where it has flown to: world units on the matrix's place) */
        PSMTXTrans(t, 0.0f, 0.0f, 0.5f);
        PSMTXConcat(m, t, m);
        m[0][3] += sForcedOff[0];
        m[1][3] += sForcedOff[1];
        m[2][3] += sForcedOff[2];
        if (p == PM64_PARTNER_LAKILESTER && (over == 20 || over == 21) && portPm64PosesOn() &&
            portPm64PartnerModel(p) != NULL) {
            /* (the TTYD look: TTYD's own Spiny, held or thrown, its bottom where the sprite's was) */
            tgzDraw(m[0][3], m[1][3], m[2][3], over == 21 ? -12.0f * (float)(gp->retraceCount % 30) : 0.0f);
            return;
        }
        sPlainSprite = 1; /* (his sparks: light, not paper) */
        drawSpriteTint(&sPlay[slot].over, m, pose, 0);
        sPlainSprite = 0;
    }
}

/* Watt's sparks in the field (the sprite look): as PM64's, her world sprite's own rows of bolts alone (8; 9 is the
 * same, quicker), drawn over her on their own clock whenever she's out (following Mario, held, standing about, a
 * co-op or online player's), light, not paper; on m: her sprite's matrix (scaled, turned and mirrored as she is) */
#define WATT_FIELD_SPARKS 8
static void wattFieldSparks(int slot, int sprite, Mtx m, const AnimationPose* pose) {
    static int sLogged;
    const Pm64Sprite* spr = portPm64NpcSprite(sprite);
    Mtx s, t;
    if (spr == NULL) {
        return;
    }
    if (portInterpInBetween()) {
        /* (an in-between frame: as last drawn) */
    } else if (sPlay[slot].overlay != WATT_FIELD_SPARKS || sPlay[slot].over.sprite != spr) {
        sPlay[slot].overlay = WATT_FIELD_SPARKS;
        sPlay[slot].overFrame = gp->retraceCount;
        portPm64AnimStart(&sPlay[slot].over, spr, WATT_FIELD_SPARKS);
        if (!sLogged) {
            sLogged = 1;
            printf("[pm64] Watt's sparks in the field: her sprite's own (row %d)\n", WATT_FIELD_SPARKS);
            fflush(stdout);
        }
    } else if (sPlay[slot].overFrame != gp->retraceCount) {
        const unsigned d = gp->retraceCount - sPlay[slot].overFrame;
        portPm64AnimStep(&sPlay[slot].over, (float)(d > 4 ? 4 : d));
        sPlay[slot].overFrame = gp->retraceCount;
    }
    if (sPlay[slot].over.sprite == NULL) {
        return;
    }
    PSMTXCopy(m, s);
    PSMTXTrans(t, 0.0f, 0.0f, 0.5f); /* (in front of her) */
    PSMTXConcat(s, t, s);
    sPlainSprite = 1; /* (her sparks: light, not paper) */
    drawSpriteTint(&sPlay[slot].over, s, pose, 0);
    sPlainSprite = 0;
}

/* In battle a partner faces where its unit does: its faceDirection (+1 towards +x, the enemies), turned around by
 * the unit's own script rotation (a partner running home turned 180). The paper turn and the hosts' models' own
 * facing (their base rotations, some poses paper and some not) are left out: they differ by host, and turned some
 * partners away from the enemies (the sprite) or showed the models' backs (the posed models). A spinning unit
 * (Koops' shell, Mowz's twirls, a stylish turn) keeps the facing it had before the spin: it doesn't flip every half
 * turn (PM64's rows spin by themselves); a turn that stays counts once it has held for 4 frames. +1: the PM64 front
 * (the sprites' and the models' unturned -x) towards +x. step: once a frame (the opaque-stage draw), else read. */
static float battleFace(int slot, const BattleUnit* unit, const BattleUnitPart* part, int step) {
    const float face = unit->faceDirection >= 0 ? 1.0f : -1.0f;
    if (step) {
        const float rot = unit->rotation.y + part->rotation.y;
        if (fabsf(rot - sPlay[slot].lastRot) > 0.5f) {
            sPlay[slot].rotStill = 0;
        } else if (sPlay[slot].rotStill < 1000) {
            sPlay[slot].rotStill++;
        }
        if (sPlay[slot].rotStill >= 4) {
            sPlay[slot].faceSpin = cosf(0.017453292f * rot) < 0.0f ? -1.0f : 1.0f;
        }
        sPlay[slot].lastRot = rot;
        sPlay[slot].lastX = unit->position.x;
        sPlay[slot].lastY = unit->position.y;
        sPlay[slot].lastZ = unit->position.z;
    }
    return face * sPlay[slot].faceSpin;
}

/* TTYD-look overrides for new community-made PB_* rows & updated battle standing/menu/guard/win rows */
static void ttydLookOverride(int p, int battle, int slot, const BattleUnit* unit, const char* animName, int anim,
                             const char** posed, int* frames, int* loop, int* keep) {
    const char* ov = NULL;
    if (battle && unit != NULL) {
        BattleWork* wp = _battleWorkPointer;
        const char* u = animName != NULL ? strchr(animName, '_') : NULL;
        const char* rest = animName == NULL ? "S_1" : u != NULL && u - animName > 1 ? u + 1 : animName;
        int cls = battleRowClass(rest[0], rest);
        if (cls == B_KO && unit->currentHp > 0) {
            cls = B_HURT;
        }
        cls = winClass(wp, cls);
        if (wp == NULL || BattleGetSeq(wp, SEQ_END) == 0) {
            sPlay[slot].winSaid = 0;
        }
        if (unit->sleepTurns > 0 && unit->currentHp > 0 && (cls == B_IDLE || cls == B_LOW)) {
            cls = B_SLEEP; /* (asleep by its status while the game's row is still a standing one) */
        }
        /* Knocked out: the community fall once, PB_FALL (its last frame held while they lie there: it doesn't loop)
           or else PB_DOWN (then the knocked-down row as ever); back up at HP above 0 (a Life Shroom, or anything
           else): PB_GETUP once as they leave D_3, then as ever, unless they're hurt, dizzy or put to sleep first.
           Cosmetic only: the battle's own scripts never wait on it. A row's own clock (the sprite row's: playOfLoop
           restarts it with the pose's change) times it, so it follows the 60/120 fps steps. */
        {
            /* (down: knocked out, or revived but still on D_3; the get-up starts as they leave it) */
            const int d3 = battleRowClass(rest[0], rest) == B_KO;
            const int ko = d3 && unit->currentHp <= 0;
            const int down = ko || (sPlay[slot].koWas == 1 && d3);
            const char* fall = portPm64ModelHasAnim(p, "PB_FALL") ? "PB_FALL"
                               : portPm64ModelHasAnim(p, "PB_DOWN") ? "PB_DOWN"
                                                                    : NULL;
            int fr = 0, lp = 0;
            if (sPlay[slot].koP != p) {
                sPlay[slot].koP = p;
                sPlay[slot].koWas = -1;
                sPlay[slot].koAnim = 0;
            }
            if (ko && sPlay[slot].koWas == 0 && fall != NULL) {
                sPlay[slot].koAnim = 1;
                sPlay[slot].koSince = gp->retraceCount;
            } else if (!down && sPlay[slot].koWas == 1 && unit->currentHp > 0 && cls != B_HURT && cls != B_DIZZY &&
                       cls != B_SLEEP && portPm64ModelHasAnim(p, "PB_GETUP")) {
                sPlay[slot].koAnim = 2;
                sPlay[slot].koSince = gp->retraceCount;
            } else if (sPlay[slot].koAnim == 1 && !down) {
                sPlay[slot].koAnim = 0; /* (up before the fall was done, and no get-up row: as ever) */
            } else if (sPlay[slot].koAnim == 2 && (down || cls == B_HURT || cls == B_DIZZY || cls == B_SLEEP)) {
                sPlay[slot].koAnim = 0; /* (hurt, dizzy or asleep again before the get-up was done: theirs) */
            }
            sPlay[slot].koWas = down;
            if (sPlay[slot].koAnim == 1 && fall == NULL) {
                sPlay[slot].koAnim = 0;
            }
            if (sPlay[slot].koAnim != 0) {
                const char* row = sPlay[slot].koAnim == 1 ? fall : "PB_GETUP";
                /* (the entry frame's clock is the row before's: done is judged from the next frame on; PB_FALL is
                   never done while they're down: its last frame is held) */
                if (!portPm64CommAnimInfo(p, row, &fr, &lp) || fr <= 0 ||
                    (sPlay[slot].koSince != gp->retraceCount && sPlay[slot].clock >= (float)fr &&
                     !(sPlay[slot].koAnim == 1 && !strcmp(row, "PB_FALL")))) {
                    sPlay[slot].koAnim = 0;
                }
            }
            if (sPlay[slot].koAnim != 0) {
                ov = sPlay[slot].koAnim == 1 ? fall : "PB_GETUP";
            }
        }
        if (ov != NULL) {
            /* (the fall or the get-up: nothing below overrides it) */
        } else if (sPlay[slot].sgTimer > 0 && portPm64ModelHasAnim(p, "PB_SGUARD")) {
            ov = "PB_SGUARD";
        } else if (cls == B_VICTORY) {
            ov = p == PM64_PARTNER_BOMBETTE ? "PB24" : portPm64ModelHasAnim(p, "PB_WIN") ? "PB_WIN" : NULL;
            if (ov != NULL && pm64Log() && sPlay[slot].winSaid != p + 1) {
                sPlay[slot].winSaid = p + 1; /* (tests: the win row drawn, once a battle: pm64ac_win_*) */
                printf("[pm64] win row: %s plays %s\n", portPm64PartnerName(p), ov);
                fflush(stdout);
            }
        } else if (cls == B_GUARD && p == PM64_PARTNER_BOMBETTE) {
            ov = "PB17";
        } else if (cls == B_ITEM && p != PM64_PARTNER_WATT && portPm64ModelHasAnim(p, "PB_ITEM")) {
            ov = "PB_ITEM";
        } else if (cls == B_SLEEP && portPm64ModelHasAnim(p, "PB_SLEEP")) {
            ov = "PB_SLEEP";
        } else if (cls == B_DIZZY && portPm64ModelHasAnim(p, "PB_DIZZY")) {
            ov = "PB_DIZZY";
        } else if (cls == B_STILL && portPm64ModelHasAnim(p, "PB_STOP")) {
            ov = "PB_STOP";
        } else if (cls == B_LOW && portPm64ModelHasAnim(p, "PB_LOW")) {
            ov = "PB_LOW";
        } else if (anim == kBattleRows[p][B_IDLE] && cls == B_IDLE) {
            if (wp != NULL && (wp->dispFlags & BATTLE_DISP_FLAG_COMMAND_MENU) &&
                BattleGetUnitPtr(wp, wp->activeUnitId) == unit) {
                ov = p == PM64_PARTNER_GOOMBARIO ? "PB18"
                     : p == PM64_PARTNER_KOOPER  ? "PB26"
                     : p == PM64_PARTNER_BOMBETTE ? "PB28"
                     : p == PM64_PARTNER_PARAKARRY ? "PB23"
                                                   : NULL;
            }
            if (ov == NULL) {
                ov = (p == PM64_PARTNER_KOOPER || p == PM64_PARTNER_BOMBETTE) ? "PB04" : "PB01";
            }
        }
    } else if (!battle && slot >= 0 && slot < PLAYS) {
        sPlay[slot].koWas = -1; /* (a battle's first draw only notes it: a partner already down stays down) */
        sPlay[slot].koAnim = 0;
    }
    if (!battle && animName != NULL && strstr(animName, "D_2") != NULL &&
               portPm64ModelHasAnim(p, "PB_LOW")) {
        ov = "PB_LOW";
    }
    if (ov != NULL && portPm64CommAnimInfo(p, ov, frames, loop)) {
        *posed = ov;
        *keep = 0;
        if (!strcmp(ov, "PB_FALL") || !strcmp(ov, "PB_DOWN") || !strcmp(ov, "PB_GETUP")) {
            *loop = 0; /* (once: the fall's last frame is the knocked-down pose, held) */
        }
    } else {
        ov = NULL;
    }
    if (slot >= 0 && slot < PLAYS && ov != sPlay[slot].lookRow) {
        sPlay[slot].lookRow = ov; /* (the names are literals) */
        if (ov != NULL && !strncmp(ov, "PB_", 3)) {
            printf("[pm64] TTYD look: %s plays %s (%s)\n", kWho[p].english, ov, battle ? "battle" : "field");
            fflush(stdout);
        }
    }
}

static int drawAs(int poseId, float (*mtx)[4], int xluMode, float rotY, float scale, int as) {
    AnimationPose* pose;
    AnimationPoseData* data;
    const char* animName = NULL;
    int host, p, look, battle, sprite, anim, ride, slot, unblacken, own, gal, galRow = -1, galP = 0, galStage = 1;
    Mtx m, t;
    const Pm64Anim* a;
    const BattleUnit* unit;
    const BattleUnitPart* part = NULL;
    float turn, flip;
    const float modelScale = scale; /* (their own TTYD models: made at TTYD's sizes) */
    if (poseId < 0 || gp == NULL || portPm64Linked() == PM64_NONE) {
        return 0;
    }
    /* PM64's sizes beside Mario (pm64Size): each partner stands as tall beside TTYD Mario as it stood beside
       PM64's Mario. Mario's PM64 look is drawn at the same size (TTYD Mario's height: pm64_enemy_pc.c), so the
       partners keep it with the look on too. */
    scale *= pm64Size();
    pose = animPoseGetAnimPosePtr(poseId);
    if (pose == NULL || !(pose->flags & ANIM_POSE_FLAG_USED) || pose->typeFlags != 0 ||
        (data = animPoseGetAnimBaseDataPtr(poseId)) == NULL) {
        return 0;
    }
    look = 0;
    if (as > 0) {
        p = as;
    } else if ((host = hostOf(data->fileName)) == 0 || (look = slotLook(poseId, host)) < 0 ||
               (p = look > 0 ? look : portPm64PartnerOn(host)) == 0) {
        fieldPartnerLookLog(poseId, 0);
        return 0;
    }
    if (as == 0) {
        fieldPartnerLookLog(poseId, p);
    }
    /* a battle unit's (a paper pose of one, Goombella's and Bobbery's, has type 0 there: found by its unit) */
    unit = as == 0 ? partyUnitOfPose(poseId, &part) : NULL;
    if (as == 0 && unit == NULL && unitOfPose(poseId) != NULL) {
        return 0; /* an enemy on a host's model (Doopliss as a partner) keeps its own look */
    }
    battle = pose->type == 1 || unit != NULL;
    sprite = kWho[p].sprite + (battle ? 8 : 0);
    if (pose->animId >= 0 && pose->animId < data->animCount) {
        animName = data->anims[pose->animId].name;
    }
    slot = -1;
    unblacken = 0;
    if (unit != NULL) {
        slot = slotOf(poseId);
        anim = battleAnim(p, slot, unit, part, animName, &unblacken);
        {
            /* PM64's floaters at home (battleLift): drawn only, the unit's place stays the host's */
            const float lift = battleLift(p, unit);
            if (lift != 0.0f) {
                static Mtx sLifted;
                PSMTXCopy(mtx, sLifted);
                sLifted[1][3] += lift;
                mtx = sLifted;
            }
        }
    } else {
        anim = kAnims[p][battle][sAsMove >= 0 && sAsMove < A_COUNT ? sAsMove
                                 : battle                          ? moveOf(animName)
                                                                   : fieldMoveOf(p, animName)];
    }
    /* their own field abilities (pm64_field_pc.c): Sushie swimming with Mario
       on her back, Lakilester carrying Mario on his cloud, Parakarry ridden */
    ride = 0;
    own = as == 0 && !battle && partnerPose(poseId); /* (not a co-op player's companion: theirs aren't his) */
    if (own) {
        if (p == PM64_PARTNER_SUSHIE && portPm64Swimming()) {
            ride = 1;
        } else if (p == PM64_PARTNER_LAKILESTER && portPm64Carried()) {
            ride = 1;
        } else if (p == PM64_PARTNER_PARAKARRY && yoshiGetStatus() != 0) {
            ride = 2;
        }
        if (ride) {
            anim = kAnims[p][0][A_MOVE];
        }
    }
    /* $TTYD_PM64_GALLERY: every partner's rows in turn, sprite and model side by side */
    gal = own && (galRow = galleryRow(&galP, &galStage)) >= 0;
    if (gal) {
        p = galP;
        battle = galStage;
        sprite = kWho[p].sprite + (battle ? 8 : 0);
        anim = galRow;
        ride = 0;
        galleryBackdrop(); /* (once a frame, at its first pass: the model's body draws in the opaque one) */
    }
    if (p == PM64_PARTNER_WATT && !gal && battle &&
        !(portPm64PosesOn() && portPm64ModelHasAnim(PM64_PARTNER_WATT, "A_2")) &&
        xluMode == 1 && !portPaperShadowPass()) {
        wattStatic(poseId, own, mtx, scale); /* (her crackle in battle, whichever way she's drawn below; in the
                                                field her own sparks: wattFieldSparks, or the model's A_2) */
    }
    /* the per-part poses ($TTYD_PM64_POSES, the Lab pm64_integration; pm64_models_pc.c, tools/port/pm64_poses.py):
       a row with a pose is drawn as the partner's own TTYD model posed part by part, at the sprite row's own frame
       (its clock: playOf's), so model and sprite keep step; a row without one, or one listed to stay a
       sprite, the sprite (the gallery draws every row posed, and the model still where a row has none) */
    if (portPm64PosesOn() && portPm64PartnerModel(p) != NULL && !(gal && portPaperShadowPass())) {
        int frames = 0, loop = 1, keep = 0;
        const char* posed = portPm64PoseAnim(p, battle, anim, &frames, &loop, &keep);
        if (!gal) {
            ttydLookOverride(p, battle, slot, unit, animName, anim, &posed, &frames, &loop, &keep);
        }
        if (posed != NULL && frames > 0 && (gal || !keep)) {
            Mtx mm;
            float clock, frame, alpha = 1.0f;
            int sl;
            const Pm64Anim* now = playOfLoop(poseId, p, battle, sprite, anim, loop, frames,
                                             gal ? 1.0f : strideRate(p, battle, anim, slotOf(poseId), 1)); /* (the
                                                                       sprite's clock stepped, as its draw does) */
            sl = slotOf(poseId);
            clock = sPlay[sl].clock;
            frame = loop ? fmodf(clock, (float)frames) : (clock < (float)frames ? clock : (float)frames);
            if (gal) {
                galleryMtx(mm, GAL_MODEL_X);
            } else {
                PSMTXCopy(mtx, mm);
                modelPlace(poseId, p, own, ride, mm);
            }
            if (unit != NULL) {
                /* In battle as the sprite (battleFace): the model unturned (its front -x, as the sprites'), its
                   front mirrored round to where the unit faces, and its front kept towards the camera (+z): the
                   unit's matrix may carry a half turn or a mirror (either shows a model's back). The host's paper
                   turn would face each model as its host's own model faces, and showed Goombario's, Bombette's,
                   Watt's, Sushie's and Bow's backs. */
                const float axis = mm[0][0] < 0.0f ? -1.0f : 1.0f;
                const float front = mm[2][2] < 0.0f ? -1.0f : 1.0f;
                Mtx t2;
                const float f = -battleFace(sl, unit, part, xluMode == 1 && !portPaperShadowPass()) * axis;
                PSMTXScale(t2, f, 1.0f, front);
                PSMTXConcat(mm, t2, mm);
                if (xluMode == 1) {
                    float hostFlip;
                    portAnimPoseStepTurn(poseId, rotY, &hostFlip); /* (the host's turn, which the game waits on) */
                }
            } else if (!gal) {
                /* In the field as the sprite: the model unturned (its front -x, as the sprites' and the gallery's
                   poses), turned by the host's own paper turn and mirror as the sprite is below. Drawn with the
                   host's turn copied onto the model instead, the turn was never stepped (the host isn't drawn) and
                   Watt (on Ms. Mowz) faced left whichever way she walked. */
                Mtx t2;
                float flip;
                const float turn = hostTurn(poseId, rotY, &flip);
                if (turn != 0.0f) {
                    PSMTXRotRad(t2, 'y', 0.017453292f * turn);
                    PSMTXConcat(mm, t2, mm);
                }
                if (flip < 0.0f) {
                    PSMTXScale(t2, 1.0f, 1.0f, -1.0f);
                    PSMTXConcat(mm, t2, mm);
                }
                if (own && ride == 0 && pm64Log() && xluMode == 1 && !portPaperShadowPass()) {
                    facingCheck(p, mm);
                }
            }
            if (p == PM64_PARTNER_BOW && own && !gal && portPm64BowVeil() > 0.0f) {
                alpha = (float)portPm64BowVeilAlpha() / 255.0f; /* (Outta Sight: fading with Mario) */
            }
            if (unit != NULL && p == PM64_PARTNER_GOOMBARIO && (anim == 6 || anim == 7)) {
                /* (PreHeadbonk and Headbonk: PM64's scripts raise the actor 18 / 9 (SetActorDispOffset) because
                   those sprite rows are drawn low; the community model's rows are drawn about their own root, PB07
                   reaching 11.8 below it and PB06 6.9: lifted by the sprite's offset they floated, without any they
                   go into the floor. Raised just enough that their lowest point is on the floor.) */
                if (unit->displayOffset.y > 0.0f) {
                    mm[1][3] += (anim == 7 ? 11.8f : 6.9f) * modelScale - unit->displayOffset.y;
                }
            }
            if (portPm64ModelDrawAt(poseId, p, posed, mm, xluMode, 0.0f, modelScale, sPlay[sl].rate, frame, alpha,
                                    PM64_MODEL_FIXED, now)) {
                if (p == PM64_PARTNER_WATT && !gal && !portPaperShadowPass() &&
                    portPm64ModelHasAnim(PM64_PARTNER_WATT, "A_2")) {
                    /* her sparks, in the field as in battle (the model's A_2 on its own clock), in every stage her
                       model is: the bolts' parts are see-through, drawn in the translucent one */
                    portPm64ModelDrawWattSparks(poseId, mm, xluMode, modelScale, alpha);
                }
                if (xluMode == 1 && !portPaperShadowPass()) {
                    if (!gal) {
                        ttydLookLog(p, battle ? "battle" : as > 0 ? "world" : "field");
                    }
                    if ((own || unit != NULL) && pm64Log()) {
                        modelLog(p, battle, posed);
                        if (!gal) {
                            rateLog(p, battle, anim, frames, loop, sl, clock);
                        }
                    }
                    if (sPlay[sl].evAt != clock) {
                        /* (the row's events crossed since the last frame, as its clock wraps) */
                        const float was = sPlay[sl].evAt < 0.0f ? -1.0f
                                          : loop ? fmodf(sPlay[sl].evAt, (float)frames)
                                                 : sPlay[sl].evAt;
                        if (was > frame) {
                            portPm64PoseEvents(p, battle, anim, was, (float)frames);
                            portPm64PoseEvents(p, battle, anim, -1.0f, frame);
                        } else {
                            portPm64PoseEvents(p, battle, anim, was, frame);
                        }
                        sPlay[sl].evAt = clock;
                    }
                    if (gal) {
                        galleryShot(p, battle, anim, clock);
                    }
                    if (unit != NULL && !(p == PM64_PARTNER_WATT && !gal &&
                                          portPm64ModelHasAnim(PM64_PARTNER_WATT, "A_2"))) {
                        {
                            /* Watt's sparks over the model as over the sprite (mm: already facing as the unit) */
                            Mtx base, t2;
                            PSMTXCopy(mm, base);
                            PSMTXScale(t2, scale, scale, scale);
                            PSMTXConcat(base, t2, base);
                            wattSparks(slot, sprite, p, anim, base, pose);
                        }
                    }
                }
                if (!gal) {
                    return 1;
                }
            }
        } else if (gal && xluMode == 1) {
            playOf(poseId, sprite, anim);
            galleryShot(p, battle, anim, sPlay[slotOf(poseId)].clock);
        }
        if (gal && (posed == NULL || frames <= 0)) {
            /* (no pose for this row yet: the model in its still pose beside the sprite) */
            Mtx mm;
            galleryMtx(mm, GAL_MODEL_X);
            portPm64ModelDrawAt(poseId, p, "Z_1", mm, xluMode, 0.0f, modelScale, 0.0f, 0.0f, 1.0f, PM64_MODEL_FIXED,
                                NULL);
        }
    }
    /* the Lab pm64_integration: the partner's own TTYD model (pm64_models_pc.c), in both stages as the host's
       model would be, its paper shadow too, moved as his PM64 sprite moves (driveModel); Mario's partner, a co-op
       player's and an online player's ghost alike (each game draws the model it made itself). Off for now
       (kModelMotion): moving partners are their PM64 sprites with the paper look again; only the gallery uses it
       (without $TTYD_PM64_POSES) */
    if ((kModelMotion || gal) && !portPm64PosesOn() && portPm64PartnerModel(p) != NULL &&
        !(gal && portPaperShadowPass())) {
        Mtx mm, base;
        const char* want = gal ? modelAnimOf(p, 1, anim, NULL, 0) : modelAnimOf(p, battle, anim, animName, ride);
        const int idle = battle ? kBattleRows[p][B_IDLE] : kAnims[p][0][A_IDLE];
        const int still = !strcmp(want, "D_3") || !strcmp(want, "Z_2") ||
                          (p == PM64_PARTNER_KOOPER && !strcmp(want, "A_1")) ||
                          (p == PM64_PARTNER_WATT && !strcmp(want, "A_2"));
        float f = 1.0f, period, alpha = 1.0f;
        PSMTXCopy(mtx, mm);
        modelPlace(poseId, p, own, ride, mm);
        if (unit != NULL) {
            f = -(unit->faceDirection >= 0 ? 1.0f : -1.0f) * (mm[0][0] < 0.0f ? -1.0f : 1.0f);
        }
        if (gal) {
            galleryMtx(mm, GAL_MODEL_X); /* (Mario's left: the gallows' post hid his right) */
        }
        PSMTXCopy(mm, base);
        period = driveModel(poseId, sprite, anim, idle, still, f, 0.5f * scale,
                            0.5f * kModelHeight[p] * modelScale, mm);
        if (p == PM64_PARTNER_BOW && own && portPm64BowVeil() > 0.0f) {
            alpha = (float)portPm64BowVeilAlpha() / 255.0f; /* (Outta Sight: fading with Mario) */
        }
        if (portPm64ModelDrawAt(poseId, p, want, mm, xluMode, gal ? 0.0f : rotY, modelScale, period, -1.0f, alpha,
                                gal ? PM64_MODEL_FIXED : 0, NULL)) {
            if ((own || unit != NULL) && pm64Log() && xluMode == 1 && !portPaperShadowPass()) {
                modelLog(p, battle, want);
            }
            if (unit != NULL && xluMode == 1 && !portPaperShadowPass()) {
                /* Watt's sparks over the model as over the sprite */
                Mtx t2;
                PSMTXScale(t2, f * scale, scale, scale);
                PSMTXConcat(base, t2, base);
                wattSparks(slot, sprite, p, anim, base, pose);
            }
            if (!gal) {
                return 1;
            }
        }
    }

    /* the host isn't drawn (a pose drawn with disableDraw still draws its shapes, in the last material set:
       another model's textures on it); its paper turn steps once a frame (the game waits on it:
       animPoseGetPeraEnd), and the sprite is drawn in the opaque stage (a menu's stage 2, the Wardrobe's stage:
       portPm64LookStage); no paper shadow of it, but in the paper look (#58): there its cut-out casts the game's
       paper shadow too, drawn on the shadow pass's matrix */
    if (!portPm64LookStage(poseId, xluMode)) {
        return 1;
    }
    turn = portAnimPoseStepTurn(poseId, rotY, &flip);
    if (portPaperShadowPass() && !paperLook()) {
        return 1;
    }
    if (gal) {
        /* (the gallery: the sprite on Mario's right, unturned: facing left as the model beside it; no shadow) */
        if (portPaperShadowPass()) {
            return 1;
        }
        a = playOf(poseId, sprite, anim);
        galleryMtx(m, GAL_SPRITE_X);
        if (scale != 1.0f) {
            PSMTXScale(t, scale, scale, scale);
            PSMTXConcat(m, t, m);
        }
        drawSprite(a, m, pose);
        galleryMarks();
        return 1;
    }
    a = playOfRate(poseId, sprite, anim, strideRate(p, battle, anim, slotOf(poseId), 0));
    PSMTXCopy(mtx, m);
    if (unit != NULL) {
        /* In battle the sprite faces where the unit does: its faceDirection (+1 towards +x, the enemies),
           turned around by the unit's own script rotation (a partner running home turned 180). The paper
           turn and the hosts' models' own facing (their base rotations, some poses paper and some not)
           are left out: they differ by host, and turned some partners away from the enemies. PM64's
           sprites face left (-x): drawn with x scaled by sx, the front lies along -sx times the matrix's
           x axis. */
        /* A spinning unit (Koops' shell, Mowz's twirls, a stylish turn) keeps the facing it had before the
           spin: the sprite doesn't flip every half turn (PM64's rows spin by themselves); a turn that stays
           (running home turned around) counts once it has held for 4 frames. */
        const float axis = m[0][0] < 0.0f ? -1.0f : 1.0f;
        const float face = battleFace(slot, unit, part, 1);
        if (p == PM64_PARTNER_WATT) {
            m[1][3] += 10.0f + 3.0f * sinf(0.07f * (float)gp->retraceCount);
        }
        if (scale != 1.0f) {
            PSMTXScale(t, scale, scale, scale);
            PSMTXConcat(m, t, m);
        }
        PSMTXScale(t, -face * axis, 1.0f, 1.0f);
        PSMTXConcat(m, t, m);
        drawSpriteTint(a, m, pose, unblacken);
        coolSprite(a, m, pose, p);
        if (!portPaperShadowPass()) {
            wattSparks(slot, sprite, p, anim, m, pose);
        }
        return 1;
    }
    if (ride == 1 && p == PM64_PARTNER_LAKILESTER && marioGetPtr() != NULL) {
        /* under Mario on the cloud, a little behind him (his own place stays the game's: draw only) */
        const MarioWork* mario = marioGetPtr();
        m[0][3] = mario->position.x;
        m[1][3] = mario->position.y - 2.0f;
        m[2][3] = mario->position.z - 2.0f;
    } else if (ride == 1 && marioGetPtr() != NULL) {
        /* under Mario where he swims (her own place stays the game's: draw only) */
        const MarioWork* mario = marioGetPtr();
        m[0][3] = mario->position.x;
        m[1][3] = mario->position.y - 4.0f;
        m[2][3] = mario->position.z + 1.0f;
    } else if (ride == 2 && p == PM64_PARTNER_PARAKARRY) {
        m[1][3] += 30.0f; /* over Mario, holding him up */
    } else if (as == 0) {
        /* the fliers (Parakarry, Watt, Bow) float over their place, bobbing as Flurrie does (pm64_follow_pc.c; draw
           only: the place is the game's, Flurrie's own follow); held, Watt sits in Mario's hands (pm64_field_pc.c),
           eased in and out */
        m[1][3] += portPm64FollowHover(poseId, p);
    }
    if (ride == 0 && p == PM64_PARTNER_BOW && own) {
        /* Outta Sight (PM64 world_bow OUTTA_SIGHT_GATHER): she closes on Mario, at his middle and a little
           before him towards the camera, and fades with him (pm64_field_pc.c); draw only */
        const float v = portPm64BowVeil();
        const MarioWork* mario = marioGetPtr();
        if (v > 0.0f && mario != NULL) {
            m[0][3] += (mario->position.x - m[0][3]) * v;
            m[1][3] += (mario->position.y + 18.0f - m[1][3]) * v;
            m[2][3] += (mario->position.z + 4.0f - m[2][3]) * v;
            sSeeThrough = (float)portPm64BowVeilAlpha() / 255.0f;
        }
    }
    if (turn != 0.0f) {
        PSMTXRotRad(t, 'y', 0.017453292f * turn);
        PSMTXConcat(m, t, m);
    }
    if (flip < 0.0f) {
        PSMTXScale(t, 1.0f, 1.0f, -1.0f);
        PSMTXConcat(m, t, m);
    }
    if (scale != 1.0f) {
        PSMTXScale(t, scale, scale, scale);
        PSMTXConcat(m, t, m);
    }
    /* PM64's sprites face left, as the hosts' models do unturned: drawn as they are, the host's own turn
     * (partyDisp's matrix: displayDirection less the camera's, and its mirror) faces them where they go. (A
     * mirror here turned every PM64 partner, co-op companion and online ghost away from where it walked.) */
    drawSprite(a, m, pose);
    coolSprite(a, m, pose, p);
    if (p == PM64_PARTNER_WATT && !battle && !portPaperShadowPass()) {
        wattFieldSparks(slotOf(poseId), sprite, m, pose);
    }
    sSeeThrough = 1.0f;
    if (own && ride == 0 && pm64Log() && !portPaperShadowPass()) {
        facingCheck(p, m);
    }
    return 1;
}

static const float kPartyModelScale = 5.0f; /* (the TTYD partners' own models' scale there, win_party.c) */

/* The Start menu's Party tab (win_party.c): the host's menu model drawn as the PM64 partner in its place, standing
 * (walking while it's the one picked, as the TTYD models do), with the model's tint; 1 if it was. m is the
 * model's matrix there (on the menu's camera, mirrored to face it as the models are), scale the sprite's. */
int portPm64PartyMenuDraw(int poseId, int party, float (*mtx)[4], int selected, float scale) {
    const int p = portPm64PartnerOn(party);
    return p > 0 ? portPm64PartyMenuDrawMember(poseId, p, mtx, selected, scale) : 0;
}

int portPm64PartyMenuDrawMember(int poseId, int p, float (*mtx)[4], int selected, float scale) {
    AnimationPose* pose;
    const Pm64Anim* a;
    Mtx m, t;
    if (poseId < 0 || gp == NULL || p <= 0 || p >= PM64_PARTNER_COUNT ||
        (pose = animPoseGetAnimPosePtr(poseId)) == NULL) {
        return 0;
    }
    if (kModelMotion && portPm64PartnerModel(p) != NULL) {
        /* the Lab pm64_integration: his own model, as the TTYD partners' stand there (win_party.c's draw), moved
           as his sprite moves */
        const int row = kAnims[p][0][selected ? A_WALK : A_IDLE];
        Mtx mm;
        float period;
        PSMTXCopy(mtx, mm);
        period = driveModel(poseId, kWho[p].sprite, row, kAnims[p][0][A_IDLE], 0, 1.0f, 0.5f * scale,
                            0.5f * kModelHeight[p] * 5.0f, mm);
        if (portPm64ModelDraw(poseId, p, selected ? "W_1" : "S_1", mm, 2, 0.0f, 5.0f, period, 1.0f)) {
            return 1;
        }
    }
    if (!selected) {
        /* behind the one picked: still, at its row's first frame, as the TTYD partners there are (win_party.c holds
           their walk at time 0 and greys them 0x80: the host's material, which the model and the sprite take) */
        sPlay[slotOf(poseId)].restart = 1;
    }
    if (portPm64PosesOn() && portPm64PartnerModel(p) != NULL) {
        /* "TTYD look": his own TTYD model posed as his sprite's row, at its frame (as drawAs does), unturned as the
           sprite below is (its front -x, the menu's mirrored matrix facing it right as the TTYD partners stand):
           given its host's paper turn instead, a host turned round showed the model from behind, facing left, its
           far wing over its chest and its face from the back (Parakarry on Yoshi) */
        const int row = kAnims[p][0][selected ? A_WALK : A_IDLE];
        int frames = 0, loop = 1, keep = 0;
        const char* posed = portPm64PoseAnim(p, 0, row, &frames, &loop, &keep);
        if (posed != NULL && frames > 0 && !keep) {
            const Pm64Anim* now = playOfLoop(poseId, p, 0, kWho[p].sprite, row, loop, frames, 1.0f);
            const int sl = slotOf(poseId);
            const float clock = sPlay[sl].clock;
            const float frame = loop ? fmodf(clock, (float)frames) : (clock < (float)frames ? clock : (float)frames);
            Mtx mm;
            PSMTXCopy(mtx, mm);
            if (portPm64ModelDrawAt(poseId, p, posed, mm, 2, 0.0f, kPartyModelScale, sPlay[sl].rate, frame, 1.0f,
                                    PM64_MODEL_FIXED | PM64_MODEL_HOST_COLOR, now)) {
                ttydLookLog(p, "menu");
                if (pm64Log()) {
                    if (selected) {
                        rateLog(p, 0, row, frames, loop, sl, clock);
                    } else {
                        menuBehindLog(p, pose);
                    }
                }
                return 1;
            }
        }
    }
    a = playOf(poseId, kWho[p].sprite, kAnims[p][0][selected ? A_WALK : A_IDLE]);
    if (a->sprite == NULL) {
        return 0;
    }
    PSMTXCopy(mtx, m);
    PSMTXScale(t, scale, scale, scale); /* (the menu's matrix is mirrored already: PM64's left-facing sprite comes out facing right, as the TTYD partners stand there) */
    PSMTXConcat(m, t, m);
    drawSprite(a, m, pose);
    coolSprite(a, m, pose, p);
    return 1;
}

/* --- battle: the host's moves as the PM64 partner's */

extern BattleWeapon partyWeapon_ChristineNormalAttack, partyWeapon_ChristineMonosiri, partyWeapon_ChristineRenzokuAttack;
extern BattleWeapon partyWeapon_NokotarouKouraAttack, partyWeapon_NokotarouSyubibinKoura;
extern BattleWeapon partyWeapon_SandersNormalAttack, partyWeapon_SandersTimeBombSet, partyWeapon_SandersSuperBombAttack;
extern BattleWeapon partyWeapon_YoshiNormalAttack, partyWeapon_YoshiNomikomi_Shot, partyWeapon_YoshiEggAttack_Minimini,
    partyWeapon_YoshiCallGuard;
extern BattleWeapon partyWeapon_ChuchurinaNormalAttackLeft, partyWeapon_ChuchurinaNormalAttackRight,
    partyWeapon_ChuchurinaNormalAttackLeftLast, partyWeapon_ChuchurinaNormalAttackRightLast,
    partyWeapon_ChuchurinaMadowaseAttack;
extern BattleWeapon partyWeapon_VivianNormalAttack, partyWeapon_VivianShadowGuard, partyWeapon_VivianMagicalPowder;
extern BattleWeapon partyWeapon_ChristineKiss, partyWeapon_NokotarouKouraGuard, partyWeapon_NokotarouTsuranukiKoura,
    partyWeapon_SandersCounterSet, partyWeapon_SandersSuperBombAttack, partyWeapon_ChuchurinaItemSteal,
    partyWeapon_ChuchurinaKiss, partyWeapon_VivianCharmKissAttack, partyWeapon_ClaudaBreathAttack;
extern BattleWeapon partyWeapon_ClaudaPredationAttack;

/* a host's move and the PM64 move (0..3 of the partner's four) it stands for,
 * and what of PM64's it takes beyond the name, text and FP cost:
 *   dmg: PM64's damage by rank (Normal, Super, Ultra) without and with the
 *        action command done well, where the host's weapon goes by the same
 *        six numbers (weaponGetPowerFromPartyAttackLv); {0} keeps the host's.
 *        PM64's own numbers (its partners' battle scripts, the decomp).
 *   fx:  the move's other effects, mapped onto TTYD's (FX_*). */
enum {
    FX_NONE = 0,
    FX_SHOCK = 1,    /* electric, through defense (Electro Dash) */
    FX_WATER = 2,    /* water: no fire, no burn (TTYD has no water element: normal) */
    FX_PARALYZE = 4, /* paralysis as TTYD's stop, 3 turns, at the action command's chance (Mega Shock) */
    FX_SINGLE = 8,   /* one enemy, not all (Power Shock on Tease's script) */
    FX_FIRE = 16,    /* fire; PM64 has no burn (Fire Shell) */
    FX_DIZZY = 32,   /* no damage: dizzy, 2 turns (Dizzy Shell) */
    FX_GROUND = 64,  /* enemies on the ground only (Power Bomb) */
    FX_CONTACT = 128, /* a plain ram (Body Slam: PM64's damage type 0, ignoring a spiky top only): normal
                         element, so no blast look, no grounding or flipping; other hazards hurt her */
    FX_JUMP = 256,    /* PM64's DAMAGE_TYPE_JUMP (Headbonk, Multibonk, Belly Flop): flips a shelled enemy, grounds a
                         winged one, as a stomp */
    FX_BLAST = 512,   /* PM64's DAMAGE_TYPE_BLAST (Bombette's bombs): TTYD's explosion element, flips what a bomb flips */
    FX_NO_CONTACT = 1024, /* PM64's DAMAGE_TYPE_NO_CONTACT (a jet, a wave, a thrown spiny, a blast): no counter
                             hurts the partner, as TTYD's own ranged moves (Fiery Jinx, Mini-Egg, Gale Force:
                             COUNTER_RESIST_ALL), whatever the borrowed weapon's contact flags */
};

/* the moves that help rather than hit: the port's own script (sBuffEvt), the
 * status on the one it targets */
enum {
    BUFF_NONE,
    BUFF_CHARGE_SELF, /* Goombario's Charge: TTYD's Charge on himself, +2 (+3 at Ultra rank) */
    BUFF_ATK_MARIO,   /* Watt's Turbo Charge: Mario's attack +1 for 3 turns */
    BUFF_DODGY_MARIO, /* Lakilester's Cloud Nine: Mario dodgy (TTYD's 50% evasion) for 3 turns */
    BUFF_DEF_MARIO,   /* Sushie's Water Block: Mario's defense +1 for 3 turns */
};

/* a move row's targets over its weapon's (MoveMap.targets) */
enum {
    TARGETS_WEAPON,     /* as the weapon has them */
    TARGETS_ALL,        /* every enemy it can reach */
    TARGETS_ANY_ONE,    /* any one enemy: in the air or on the ceiling too */
    TARGETS_NO_CEILING, /* not one on the ceiling */
};

/* args[0] := the unit running the script's glad pose (its host model's Y_1: drawn as the PM64 sprite's glad
 * animation) */
static USER_FUNC(pm64GladPose) {
    /* (the hosts of the buff moves: Goombella, Yoshi, Flurrie, Ms. Mowz) */
    const BattleUnit* unit = BattleGetUnitPtr(_battleWorkPointer, BattleTransID(event, BTL_UNIT_SELF));
    const char* name = "PKR_Y_1";
    if (unit != NULL && unit->currentKind == UNIT_YOSHI) {
        name = "PYS_Y_1";
    } else if (unit != NULL && unit->currentKind == UNIT_FLURRIE) {
        name = "PWD_Y_1";
    } else if (unit != NULL && unit->currentKind == UNIT_MS_MOWZ) {
        name = "PCH_Y_1";
    }
    evtSetValue(event, event->args[0], (EvtWord)name);
    return EVT_RETURN_DONE;
}

/* The buff moves: the partner turns to the one it helps, cheers (the PM64
 * sprite's glad animation), and the status lands; then back to standing. */
static EVT_BEGIN(sBuffEvt)
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    IF_INT_EQUAL(LW(3), -1)
        GOTO(99)
    END_IF
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(btlevtcmd_WeaponAftereffect, LW(12))
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, BTL_UNIT_SELF, LW(3))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_set_zoom, 0, 250)
    CALL(btlevtcmd_GetUnitId, BTL_UNIT_SELF, LW(0))
    IF_INT_NOT_EQUAL(LW(0), LW(3))
        CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))
        CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    END_IF
    CALL(pm64GladPose, LW(0))
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, LW(0))
    WAIT_FRAMES(30)
    CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
    WAIT_FRAMES(45)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    LABEL(99)
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_STAY)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* --- the port's own battle scripts: PM64's choreography with TTYD's commands and damage */

static BattleUnit* evtUnit(EventEntry* event, EvtWord arg) {
    return BattleGetUnitPtr(_battleWorkPointer, BattleTransID(event, evtGetValue(event, arg)));
}

/* The event a move's leftovers (a forced row, a held effect, held damage) belong to: the unit's attack while
 * it runs (a move's children and siblings with it), else the event at the top of the caller's chain (Outta
 * Sight's rest). A counter, a superguard or a torn-down battle can end that event before the move's own
 * PM64_END undoes them: pm64MovesFrame then drops whatever is left of an event that is gone. */
static int pm64Owner(EventEntry* event, const BattleUnit* unit) {
    int n;
    if (unit != NULL && unit->attackEventId != 0 && evtCheckID(unit->attackEventId)) {
        return unit->attackEventId;
    }
    for (n = 0; event != NULL && n < 64; n++) {
        if (event->waitingEvent != NULL) {
            event = event->waitingEvent;
        } else if (event->brotherEvent != NULL) {
            event = event->brotherEvent;
        } else {
            break;
        }
    }
    return event != NULL ? event->eventId : 0;
}

static int forcedSlot(const BattleUnit* unit, int make) {
    int i, free = -1;
    if (unit == NULL) {
        return -1;
    }
    for (i = 0; i < (int)(sizeof(sForced) / sizeof(sForced[0])); i++) {
        if (sForced[i].unit == unit) {
            return i;
        }
        if (free < 0 && (sForced[i].unit == NULL || sForced[i].anim < 0)) {
            free = i;
        }
    }
    if (make && free >= 0) {
        sForced[free].unit = unit;
        sForced[free].ox = sForced[free].oy = sForced[free].oz = 0.0f;
    }
    return make ? free : -1;
}

/* pm64SetAnim(unit, anim, overlay): the unit's PM64 sprite plays battle row anim (-1: back to its host
 * pose's), with row overlay drawn over it (-1 none) */
static USER_FUNC(pm64SetAnim) {
    const BattleUnit* unit = evtUnit(event, event->args[0]);
    const int anim = evtGetValue(event, event->args[1]), over = evtGetValue(event, event->args[2]);
    const int i = forcedSlot(unit, anim >= 0);
    if (i >= 0) {
        sForced[i].anim = (signed char)anim;
        sForced[i].overlay = (signed char)over;
        sForced[i].ox = sForced[i].oy = sForced[i].oz = 0.0f;
        sForced[i].owner = pm64Owner(event, unit);
        if (anim < 0) {
            sForced[i].unit = NULL;
        }
    } else if (anim >= 0 && unit != NULL && pm64Log()) {
        printf("[pm64] no free slot: row %d not shown\n", anim); /* (tests: never, now that leftovers go) */
        fflush(stdout);
    }
    return EVT_RETURN_DONE;
}

static void forcedClear(int i) {
    sForced[i].unit = NULL;
    sForced[i].anim = sForced[i].overlay = -1;
    sForced[i].ox = sForced[i].oy = sForced[i].oz = 0.0f;
    sForced[i].owner = 0;
}

/* pm64Fx(kind, unit, height): an effect on the unit, height units up (the game's own PM64 effects, eff/n64):
 *   0 the held ones end            1 the charge sparkles          2 electricity (held)
 *   3 a cloud puff                 4 a splash                     5 Watt's charge glow (held)
 *   6 a shock flash                7 a lightning strike           8 a block of water (Water Block)
 *   9 a whirlwind                  10 a flame                     11 dizzy stars
 *   12 a curtain of water          13 water spray                 14 Watt's flash
 *   15, 16, 17 Bombette's blast (small, big, huge)                18 confetti (Fan Smack)
 *   19 a lens flare (PM64 EFFECT_LENS_FLARE: Air Raid)            20 energy gathering in (EFFECT_ENERGY_IN_OUT:
 *   Spook)                                                        21 a shockwave of light (Mega Shock's)
 *   22 sparkles (EFFECT_SPARKLES 1, 40 across: Air Raid's; PM64's fx_sparkles is eff/n64 stardust) */
enum { HELD_SPARK, HELD_GLOW, HELD_COUNT };

/* The TTYD stand-in under PM64's water sounds ("SOUND_X|" PM64_WATER_SFX: heard when no ROM's sounds play). Not
 * SFX_BTL_STAGE_FALL_WATER1: that one loops (eff_fall.c keeps it and stops it), and started on its own it never
 * stopped: Water Block's water played on through the battle (0.6.0 playtest). tools/port/pm64_sfx_lint.py checks
 * the moves for looping stand-ins left on. */
#define PM64_WATER_SFX "SFX_MARIO_FALL_WATER1"
static struct {
    EffectEntry* e;
    void* work;       /* (its userdata and type when made: a pool entry another effect has taken since is left be) */
    const char* type;
    u32 inBattle;     /* (and whether a battle's or the field's) */
    int owner;        /* (pm64Owner) */
} sHeld[HELD_COUNT];

/* still the effect made then (shockFrame's test) */
static int effStillOurs(EffectEntry* e, void* work, const char* type) {
    return e != NULL && e->flags != 0 && e->userdata == work && e->type != NULL && type != NULL &&
           strcmp(e->type, type) == 0;
}

/* held effect i is still the one made then, and not already asked to go */
static int heldOurs(int i) {
    return effStillOurs(sHeld[i].e, sHeld[i].work, sHeld[i].type) && sHeld[i].e->inBattle == sHeld[i].inBattle &&
           !(sHeld[i].e->flags & EFFECT_FLAG_DELETE_REQUESTED);
}

/* held effect i let go of without touching it (it ended, or its entry is another's) */
static void heldForget(int i) {
    sHeld[i].e = NULL;
    sHeld[i].work = NULL;
    sHeld[i].type = NULL;
    sHeld[i].inBattle = 0;
    sHeld[i].owner = 0;
}

static void heldEnd(int i) {
    if (sHeld[i].e != NULL && heldOurs(i)) {
        effSoftDelete(sHeld[i].e);
    }
    heldForget(i);
}

static void heldSet(int i, EffectEntry* e, EventEntry* event) {
    sHeld[i].e = e;
    sHeld[i].work = e != NULL ? e->userdata : NULL;
    sHeld[i].type = e != NULL ? e->type : NULL;
    sHeld[i].inBattle = e != NULL ? e->inBattle : 0;
    sHeld[i].owner = pm64Owner(event, evtUnit(event, BTL_UNIT_SELF));
}

/* PM64's flame (eff/n64 FlameN64) burns until it is asked to go (a torch's). One lit for a moment (Fire Shell's
 * flames on the spinning shell, every 2-4 frames; a fire foe's spit) is asked to go `frames` on (then its own
 * 16-frame fade-out). Lit and never let go, Fire Shell's piled up by the hundred where the shell spun and along
 * its run: a yellow haze over the stage, Kooper a yellow ghost inside it, the effect pool full (playtest 1). */
#define BRIEF_FLAMES 64
static struct {
    EffectEntry* e;
    void* work;
    int left;
} sBrief[BRIEF_FLAMES];

static void briefForget(int i) {
    sBrief[i].e = NULL;
    sBrief[i].work = NULL;
    sBrief[i].left = 0;
}

EffectEntry* portPm64FlameBrief(int type, float x, float y, float z, float scale, int frames) {
    EffectEntry* e = effFlameN64Entry(type, x, y, z, scale);
    int i, slot = -1;
    if (e == NULL || e->userdata == NULL) {
        return e;
    }
    for (i = 0; i < BRIEF_FLAMES; i++) {
        if (sBrief[i].e == NULL) {
            slot = i;
            break;
        }
        if (slot < 0 || sBrief[i].left < sBrief[slot].left) {
            slot = i;
        }
    }
    if (sBrief[slot].e != NULL) {
        /* (all taken: the one nearest its end goes now) */
        if (effStillOurs(sBrief[slot].e, sBrief[slot].work, "FlameN64")) {
            effSoftDelete(sBrief[slot].e);
        }
    }
    sBrief[slot].e = e;
    sBrief[slot].work = e->userdata;
    sBrief[slot].left = frames > 0 ? frames : 1;
    return e;
}

/* each frame: the brief flames whose time is up asked to go; out of battle (a battle's effects freed with it) or
 * at a battle's start, only forgotten */
static void briefFrame(int out) {
    static int sWasIn = -1;
    int i;
    if (!out != sWasIn) {
        sWasIn = !out;
        for (i = 0; i < BRIEF_FLAMES; i++) {
            briefForget(i);
        }
    }
    for (i = 0; i < BRIEF_FLAMES; i++) {
        if (sBrief[i].e == NULL) {
            continue;
        }
        if (out || !effStillOurs(sBrief[i].e, sBrief[i].work, "FlameN64") ||
            (sBrief[i].e->flags & EFFECT_FLAG_DELETE_REQUESTED)) {
            briefForget(i);
        } else if (--sBrief[i].left <= 0) {
            effSoftDelete(sBrief[i].e);
            briefForget(i);
        }
    }
}

static void shockSized(EffectEntry* e, float wide, float tall);

static USER_FUNC(pm64Fx) {
    const int kind = evtGetValue(event, event->args[0]);
    const BattleUnit* unit = evtUnit(event, event->args[1]);
    const float up = (float)evtGetValue(event, event->args[2]);
    float x, y, z, wide, tall;
    EffectEntry* e;
    if (kind == 0 || kind == 2 || kind == 5) {
        int i;
        for (i = 0; i < HELD_COUNT; i++) {
            if (kind == 0 || i == (kind == 2 ? HELD_SPARK : HELD_GLOW)) {
                heldEnd(i);
            }
        }
    }
    if (unit == NULL) {
        return EVT_RETURN_DONE;
    }
    x = unit->position.x;
    y = unit->position.y + up;
    z = unit->position.z + 5.0f;
    wide = (float)unit->width;
    tall = (float)unit->height;
    switch (kind) {
    case 1:
        effChargeEntry(1, 50, x, y, z, 1.0f);
        break;
    case 2:
        heldSet(HELD_SPARK, effSparkEntry(0, x, y, z), event);
        break;
    case 3:
        effKemuTestEntry(5, x, y, z, 1.0f);
        break;
    case 4:
        effSplashEntry(1, x, y, z, 0.8f);
        break;
    case 5:
        heldSet(HELD_GLOW, effAkariChargeN64Entry(0, 0, x, y, z, 1.0f), event);
        break;
    case 6:
        shockSized(effShockN64Entry(3, x, y, z, wide, tall), wide, tall); /* (sized to the target, as PM64's) */
        break;
    case 7:
        effThunderN64Entry(3, x, y, z, wide, tall);
        break;
    case 8:
        effOpukuWprotectN64Entry(0, PM64_FRAMES(60), x, y - up, z, 1.0f);
        break;
    case 9:
        e = effWhirlwindN64Entry(unit->faceDirection < 0, NULL, unit->sizeMultiplier, PM64_FRAMES(60));
        if (e == NULL || e->userdata == NULL) {
            break; /* (the effect pool full) */
        }
        ((EffWhirlwindN64Work*)e->userdata)->position.x = x;
        ((EffWhirlwindN64Work*)e->userdata)->position.y = y - up;
        ((EffWhirlwindN64Work*)e->userdata)->position.z = z;
        break;
    case 10:
        portPm64FlameBrief(0, x, y, z, 0.6f, PM64_FRAMES(8)); /* (lit for a moment, not a torch's) */
        break;
    case 11:
        effGuruguruN64Entry(0, 5, x, y, z, wide * 0.5f + 6.0f);
        break;
    case 12:
        effOpukuWcurtainN64Entry(0, PM64_FRAMES(40), x, y - up, z, 1.0f);
        break;
    case 13:
        effWaterDamageN64Entry(0, PM64_FRAMES(30), x, y, z, 1.0f);
        break;
    case 14:
        effAkariSflushN64Entry(0, PM64_FRAMES(20), x, y, z, 1.0f);
        break;
    case 15:
    case 16:
    case 17:
        /* Bombette's blast, small / big / huge (PM64's fx_explosion 0-2, 20 above her) */
        effBombN64Entry(kind - 15, x, y, z);
        break;
    case 18: /* (Bow's Fan Smack confetti) */
        effConfettiN64Entry(5, 40, x, y + tall * 0.5f, z, 1.0f);
        break;
    case 19: /* (parakarry.c FlyAround: EFFECT_LENS_FLARE, 10 frames) */
        effLensflareN64Entry(0, PM64_FRAMES(10), x, y, z, 1.0f);
        break;
    case 20: /* (bow.c spook: EFFECT_ENERGY_IN_OUT, 45 frames, at 1.8: the charge sparkles, longer and bigger) */
        effChargeEntry(1, PM64_FRAMES(45), x, y, z, 1.8f);
        break;
    case 21: /* (watt.c EVS_Attack_MegaShock: EFFECT_FLASHING_BOX_SHOCKWAVE, the flash of light outward) */
        effAkariSflushN64Entry(0, PM64_FRAMES(20), x, y, z, 2.5f);
        break;
    case 22:
        effStardustN64Entry(1, x, y, z, 40.0f);
        break;
    default:
        break;
    }
    return EVT_RETURN_DONE;
}

/* pm64Beam(kind, from, to, frames): from one unit to another: 1 a jet of water, 3 a big one (Squirt), 2 a bolt */
static USER_FUNC(pm64Beam) {
    const int kind = evtGetValue(event, event->args[0]);
    const BattleUnit* a = evtUnit(event, event->args[1]);
    const BattleUnit* b = evtUnit(event, event->args[2]);
    const int frames = PM64_FRAMES(evtGetValue(event, event->args[3])); /* (PM64's: doubled) */
    float ax, ay, bx, by;
    if (a == NULL || b == NULL) {
        return EVT_RETURN_DONE;
    }
    ax = a->position.x + (float)a->faceDirection * (float)a->width * 0.4f;
    ay = a->position.y + (float)a->height * 0.55f;
    bx = b->position.x;
    by = b->position.y + (float)b->height * 0.5f;
    if (kind == 1 || kind == 3) {
        effOpukuWgunN64Entry(0, frames, ax, ay, a->position.z + 5.0f, bx, by, b->position.z + 5.0f,
                             kind == 3 ? 2.0f : 1.0f); /* (3: Squirt's, PM64's full-charge size) */
    } else {
        effPokopiThunderN64Entry(0, frames, ax, ay, a->position.z + 5.0f, bx, by, b->position.z + 5.0f, 1.0f);
    }
    return EVT_RETURN_DONE;
}

/* PM64's backdrop dimming (its battle scripts' SetBackgroundAlpha: Watt darkens the background behind the stage
 * while he charges). TTYD's own stage darkness (evt_batstage_set_stg_dark) is a black sheet before the stage, so it
 * dims the units too; this one dims only what lies behind the hindmost unit: black sheets drawn depth-tested
 * at four depths from 25 behind it to 100 behind (each a share of the dark), so the floor darkens gradually
 * toward the back rather than at a line, and the units, in front of all four, keep their light. */
static struct {
    float cur, from, to;
    int time, max;
} sBackdrop;

/* pm64Backdrop(alpha, frames): the backdrop's dark to alpha (0-255) over frames (TTYD frames: PM64_FRAMES(n) for
 * a PM64 count), at once for 0 */
static USER_FUNC(pm64Backdrop) {
    const int to = evtGetValue(event, event->args[0]);
    const int frames = evtGetValue(event, event->args[1]);
    sBackdrop.from = sBackdrop.cur;
    sBackdrop.to = (float)(to < 0 ? 0 : to > 255 ? 255 : to);
    sBackdrop.time = sBackdrop.max = frames > 0 ? frames : 0;
    if (frames <= 0) {
        sBackdrop.cur = sBackdrop.to;
    }
    return EVT_RETURN_DONE;
}

static void backdropSheet(float z, u8 alpha) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-1200.0f, 900.0f, z);
    GXColor4u8(0, 0, 0, alpha);
    GXPosition3f32(1200.0f, 900.0f, z);
    GXColor4u8(0, 0, 0, alpha);
    GXPosition3f32(1200.0f, -300.0f, z);
    GXColor4u8(0, 0, 0, alpha);
    GXPosition3f32(-1200.0f, -300.0f, z);
    GXColor4u8(0, 0, 0, alpha);
    GXEnd();
}

static void backdropDisp(CameraId camId, void* param) {
    enum { SHEETS = 4 };
    CameraEntry* cam = camGetPtr(CAMERA_3D);
    BattleWork* wp = _battleWorkPointer;
    float back = 0.0f, share;
    int i;
    (void)camId;
    (void)param;
    if (cam == NULL || wp == NULL) {
        return;
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        const BattleUnit* unit = BattleGetUnitPtr(wp, i);
        if (unit != NULL && unit->position.z < back) {
            back = unit->position.z;
        }
    }
    /* each sheet's alpha so that all four over one another make the whole dark */
    share = 1.0f - powf(1.0f - sBackdrop.cur / 255.0f, 1.0f / (float)SHEETS);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_NOOP);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_CLAMP, GX_AF_NONE);
    GXSetNumTexGens(0);
    GXSetNumIndStages(0);
    GXLoadPosMtxImm(cam->view, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_RASC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_RASA);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetZMode(GX_TRUE, GX_LESS, GX_FALSE); /* (only where something lies behind the sheet) */
    for (i = 0; i < SHEETS; i++) {
        backdropSheet(back - 25.0f - 25.0f * (float)i, (u8)(255.0f * share + 0.5f));
    }
}

/* each frame (portPm64BattleCosts): the fade stepped, the sheets queued while there's any dark */
static void backdropFrame(void) {
    if (gp == NULL || !gp->inBattle || _battleWorkPointer == NULL) {
        sBackdrop.cur = sBackdrop.to = 0.0f;
        sBackdrop.time = 0;
        return;
    }
    if (sBackdrop.time > 0) {
        sBackdrop.time--;
        sBackdrop.cur = sBackdrop.to + (sBackdrop.from - sBackdrop.to) * (float)sBackdrop.time / (float)sBackdrop.max;
    }
    if (sBackdrop.cur >= 1.0f) {
        dispEntry(CAMERA_3D, 4990.0f, 2, backdropDisp, NULL);
    }
}

/* The shock flash (pm64Fx 6, TTYD's port of PM64's shock hit) grows to one size whatever it hits, far bigger
 * than an enemy; PM64's (apply_shock_effect: fx_flashing_box_shockwave) is sized by the target's box,
 * 1.25 x its width by its height - 2. Each one made here is kept to that: its scale, which eases toward 8 from 0
 * (8 x (1 - 0.95^age)), is set each frame (after the effects have stepped: the frame hook) to that curve times
 * the target's share, the mesh's dark rim (about 180 across at a 0.25 scale) round the box. */
static struct {
    EffectEntry* e;
    void* work;
    float f;
} sShock[8];

static void shockSized(EffectEntry* e, float wide, float tall) {
    const float box = wide * 1.25f > tall - 2.0f ? wide * 1.25f : tall - 2.0f;
    float f = (0.5f * box + 4.0f) / (180.0f * 0.25f * 8.0f);
    int i, at = 0;
    if (e == NULL) {
        return;
    }
    f = f < 0.03f ? 0.03f : f > 1.0f ? 1.0f : f;
    for (i = 0; i < (int)(sizeof(sShock) / sizeof(sShock[0])); i++) {
        if (sShock[i].e == NULL) {
            at = i;
            break;
        }
    }
    sShock[at].e = e;
    sShock[at].work = e->userdata;
    sShock[at].f = f;
    ((EffShockN64Work*)e->userdata)->scale = 0.0f;
}

static void shockFrame(void) {
    int i;
    for (i = 0; i < (int)(sizeof(sShock) / sizeof(sShock[0])); i++) {
        EffectEntry* e = sShock[i].e;
        if (e == NULL) {
            continue;
        }
        if (e->flags == 0 || e->userdata != sShock[i].work || e->type == NULL || strcmp(e->type, "ShockN64") != 0) {
            sShock[i].e = NULL;
            continue;
        }
        {
            EffShockN64Work* w = (EffShockN64Work*)e->userdata;
            w->scale = sShock[i].f * 8.0f * (1.0f - powf(0.95f, (float)w->age));
        }
    }
}

/* pm64Zoom(unit, kind): the unit flies about the stage at speed, bouncing off a box, then off the side it next
 * meets after the time is up, 5 frames more. Blocks. PM64's N(FlyAround) (parakarry.c, Air Raid: kind 1, 48 a
 * frame from 60 less up to 10 degrees, box x -190..190, y -30..160, 90 frames, a new drift at the left side) and
 * N(ProcessTidalWave) (sushie.c, Tidal Wave: kind 2, 32 a frame from 315, box x -160..160, y 0..130, 90 frames,
 * a new drift at every side, a splash each frame). Angles as PM64's: 0 up, 90 forward. */
static USER_FUNC(pm64Zoom) {
    static struct {
        float angle, drift;
        int time, tail;
    } z;
    BattleUnit* unit = evtUnit(event, event->args[0]);
    const int kind = evtGetValue(event, event->args[1]);
    const float speed = PM64_PER_FRAME(kind == 1 ? 48.0f : 32.0f);
    const float x0 = kind == 1 ? -190.0f : -160.0f, x1 = -x0, y0 = kind == 1 ? -30.0f : 0.0f;
    const float y1 = kind == 1 ? 160.0f : 130.0f;
    float x, y, dir;
    int hit = 0;
    if (unit == NULL) {
        return EVT_RETURN_DONE;
    }
    if (isFirstCall) {
        z.angle = kind == 1 ? (float)(60 - irand(10)) : 315.0f;
        z.drift = 0.0f;
        z.time = PM64_FRAMES(90);
        z.tail = -1;
    }
    dir = unit->faceDirection < 0 ? -1.0f : 1.0f;
    x = unit->position.x * dir;
    y = unit->position.y;
    x += speed * sinf(z.angle * 3.14159265f / 180.0f);
    y -= speed * cosf(z.angle * 3.14159265f / 180.0f);
    z.angle += PM64_PER_FRAME(z.drift * 0.5f);
    if (x < x0 || x > x1) {
        z.angle = 360.0f - z.angle;
        if (kind == 2 || x < x0) {
            z.drift = (float)(irand(5) - 2);
        }
        x = x < x0 ? x0 : x1;
        hit = 1;
    }
    if (y < y0 || y > y1) {
        z.angle = 180.0f - z.angle;
        if (kind == 2) {
            z.drift = (float)(irand(5) - 2);
        }
        y = y < y0 ? y0 : y1;
        hit = 1;
    }
    while (z.angle < 0.0f) {
        z.angle += 360.0f;
    }
    while (z.angle >= 360.0f) {
        z.angle -= 360.0f;
    }
    if (hit && z.tail < 0) {
        psndSFXOn(kind == 1 ? "SFX_PARTY_BATTLE_JUMP1" : PM64_WATER_SFX);
    }
    BtlUnit_SetPos(unit, x * dir, y, unit->position.z);
    if (kind == 2 && (z.time & 1) == 0) { /* (a splash each PM64 frame) */
        effSplashEntry(1, x * dir, y, unit->position.z + 5.0f, 0.6f);
    }
    if (z.time > 0) {
        z.time--;
    } else if (z.tail < 0 && hit) {
        z.tail = PM64_FRAMES(5);
    }
    if (z.tail >= 0 && z.tail-- == 0) {
        return EVT_RETURN_DONE;
    }
    return EVT_RETURN_BLOCK;
}

/* pm64StatusWeapon(weapon, kind, value): weapon := a copy of it (one per kind) with the action command's result
 * in it: 1 Power/Mega Shock's paralysis chance, 2 Hurricane's blow-away chance, 3 Spook's scare (flee) chance */
static USER_FUNC(pm64StatusWeapon) {
    static BattleWeapon sCopy[3];
    const BattleWeapon* src = (const BattleWeapon*)evtGetValue(event, event->args[0]);
    const int kind = evtGetValue(event, event->args[1]);
    const int value = evtGetValue(event, event->args[2]);
    const int v = value < 0 ? 0 : value > 100 ? 100 : value;
    BattleWeapon* w;
    if (src == NULL || kind < 1 || kind > 3) {
        return EVT_RETURN_DONE;
    }
    w = &sCopy[kind - 1];
    if (src != w) {
        memcpy(w, src, sizeof(*w));
    }
    if (kind == 1) {
        w->stopChance = (u8)v;
        w->stopTime = 3;
        w->dizzyChance = 0;
        w->dizzyTime = 0;
    } else if (kind == 2) {
        w->galeForceChance = (u8)v;
    } else {
        w->frightChance = (u8)v;
    }
    if (pm64Log()) {
        printf("[pm64] %s: chance %d\n",
               kind == 1 ? "shock paralysis" : kind == 2 ? "Hurricane blow-away" : "Spook scare", v);
        fflush(stdout);
    }
    evtSetValue(event, event->args[0], (EvtWord)w);
    return EVT_RETURN_DONE;
}

/* pm64Throw(unit, x, y, z, frames, height, row): row (a thrown thing: Lakilester's spiny) flies from over the
 * unit to (x, y, z) along an arc height units high, in frames; the script waits for it */
static USER_FUNC(pm64Throw) {
    const BattleUnit* unit = evtUnit(event, event->args[0]);
    const int frames = PM64_FRAMES(evtGetValue(event, event->args[4]));
    int i;
    if (unit == NULL || (i = forcedSlot(unit, 0)) < 0) {
        return EVT_RETURN_DONE;
    }
    if (isFirstCall) {
        event->userdata[0] = 0;
        sForced[i].overlay = (signed char)evtGetValue(event, event->args[6]);
    }
    event->userdata[0]++;
    {
        const float t = (float)event->userdata[0] / (float)(frames > 0 ? frames : 1);
        const float sx = 0.0f, sy = 30.0f; /* (from over his head) */
        const float tx = (float)evtGetValue(event, event->args[1]) - unit->position.x;
        const float ty = (float)evtGetValue(event, event->args[2]) - unit->position.y;
        const float tz = (float)evtGetValue(event, event->args[3]) - unit->position.z;
        const float h = (float)evtGetValue(event, event->args[5]);
        sForced[i].ox = sx + (tx - sx) * t;
        sForced[i].oy = sy + (ty - sy) * t + 4.0f * h * t * (1.0f - t);
        sForced[i].oz = tz * t + 2.0f;
    }
    if (event->userdata[0] >= frames) {
        sForced[i].overlay = -1;
        sForced[i].ox = sForced[i].oy = sForced[i].oz = 0.0f;
        return EVT_RETURN_DONE;
    }
    return EVT_RETURN_BLOCK;
}

/* --- the rest of the moves, each its own: PM64's choreography, TTYD's action commands (the host move's kind
 * of command where PM64's is the same kind), the damage rules TTYD's (PM64's numbers by rank: sMoves) */

/* the start of an attack: its target(s), the weapon (LW(12)), declared at one (declare: AttackDeclare) or all */
#define PM64_BEGIN(declare)                                                                                   \
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))                                                              \
    IF_INT_EQUAL(LW(3), -1)                                                                                   \
        GOTO(99)                                                                                              \
    END_IF                                                                                                    \
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))                                            \
    CALL(btlevtcmd_WeaponAftereffect, LW(12))                                                                 \
    declare CALL(btlevtcmd_WaitGuardMove)                                                                     \
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)                                                       \
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
#define PM64_ONE CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))
#define PM64_ALL CALL(btlevtcmd_AttackDeclareAll, BTL_UNIT_SELF)

/* the end: standing again, facing the way it does, the badges' after-attack effects, the wait */
static USER_FUNC(pm64ReleaseDamage);
#define PM64_END                                                                                              \
    LABEL(99)                                                                                                 \
    CALL(pm64ReleaseDamage)                                                                                   \
    CALL(pm64Fx, 0, BTL_UNIT_SELF, 0)                                                                         \
    CALL(pm64SetAnim, BTL_UNIT_SELF, -1, -1)                                                                  \
    CALL(btlevtcmd_AnimeChangePoseType, BTL_UNIT_SELF, 1, BTL_POSE_STAY)                                      \
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)                                                         \
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)                                                              \
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)                                                             \
    RETURN

/* The help texts the PM64 moves borrow from TTYD moves with the same command, by the game's own message tags
 * (so a row that changes a host weapon's text never changes these; every one in all the game's languages).
 * Each matches the command its moves set up and PM64's own tip for that move (its MSG_Menus_MoveTip_*), or,
 * where TTYD has no such command, the nearest one TTYD has and the text for what it really asks
 * (tools/port/ac_help_lint.py checks the rows against PM64's tips). */
static BattleWeapon sPm64HelpLights = {.acHelpMsg = "msg_ac_wonder_egg"}; /* Mini-Egg: "Press A when (light)
                                                                             lights up!" (three lights) */
static BattleWeapon sPm64HelpFill = {.acHelpMsg = "msg_ac_madowaseru"}; /* Tease: hold A to fill, don't overflow */
static BattleWeapon sPm64HelpMashLeft = {.acHelpMsg = "msg_ac_tsuranuki_koura"}; /* Shell Slam: tilt left again
                                                                                    and again */
static BattleWeapon sPm64HelpAB = {.acHelpMsg = "msg_ac_chuchurina_kiss"}; /* Smooch: A and B by turns */

/* The speed-up the player may choose ("Faster action commands", ac_fast_timing: off by default, so PM64's own
 * lengths are the default): a command's time, 3/4 of PM64's */
static int pm64AcFrames(int frames) {
    return portGameplus("ac_fast_timing") ? frames * 3 / 4 : frames;
}

/* pm64AcTime(i): the command's parameter i (its time) by the player's choice of speed (pm64AcFrames). Called the
 * same frame as SetupAC. */
static USER_FUNC(pm64AcTime) {
    BattleActions* ac = &_battleWorkPointer->actionCommands;
    const int i = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    ac->params[i] = pm64AcFrames(ac->params[i]);
    return EVT_RETURN_DONE;
}

/* pm64AcMeter(frames, tick): the mash gauge just set up (TTYD's kind 6, by PM64_AC_MASH, PM64_AC_MASH_LEFT,
 * BOW_AC_FLICK, WATT_AC_MASH or LAKI_AC_MASH) made PM64's meter: its time PM64's (frames, 30 fps), each press
 * adding PM64's tick (its METER_FILL_TICK, hundredths of a percent) scaled by PM64's difficulty table (130, 120,
 * 110, 100, 90, 80, 70% from the easiest to the hardest: TTYD's command level 3, no Simplifiers, is PM64's
 * Standard, 100%), and draining as PM64's does by how full it is (ac_repeatedly_lv.c's PM64 meter flag). An A-and-B
 * input (Smooch's, by turns) halves the tick: PM64 wants both at once, one tick for the pair. Before this the TTYD
 * gains (Bob-ombast's, Shell Slam's) stood in, which asked 1.3 to 2.7 times PM64's press rate (Bow's Smack could
 * hardly be filled). Called the same frame as SetupAC: the command reads its parameters on the next. */
static USER_FUNC(pm64AcMeter) {
    static const int kPct[7] = {130, 120, 110, 100, 90, 80, 70};
    BattleActions* ac = &_battleWorkPointer->actionCommands;
    const int frames = evtGetValue(event, event->args[0]);
    int tick = evtGetValue(event, event->args[1]);
    int level = BattleActionCommandGetDifficulty(_battleWorkPointer);
    (void)isFirstCall;
    level = level < 0 ? 0 : level > 6 ? 6 : level;
    if (ac->params[0] >= 11 && ac->params[0] <= 15) {
        tick /= 2;
    }
    ac->params[1] = pm64AcFrames(frames * 2);
    ac->params[3] = tick * kPct[level] / 100;
    ac->params[4] = 0;
    ac->acFlags |= 0x80; /* (REPEATEDLY_LV_PM64_METER) */
    printf("[pm64] meter: %d frames, %d.%02d%% a press (level %d)\n", (int)ac->params[1], (int)ac->params[3] / 100,
           (int)ac->params[3] % 100, level);
    return EVT_RETURN_DONE;
}

/* the action commands, set up (StartAC to run them): */
/* PM64's three-chances command (Water Block, Turbo Charge, Cloud Nine: battle/action_cmd/three_chances.c): three
 * lights come on one after another and A is pressed as each one does; a press just before a light loses that
 * one. TTYD's: Mini-Egg's three lights along a bar filling in PM64's frames (PM64_FRAMES of them), A as each comes
 * on. AcGetOutputParam 0 (after ResultAC): how many were caught (0-3). PM64's result is that plus one (its
 * actionProgress starts at 1): the turns the buff lasts, 1 to 4 */
#define PM64_AC_THREE_LIGHTS(frames)                                                                          \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                           \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                     \
    CALL(btlevtcmd_AcSetParamAll, 0, PM64_FRAMES(frames), 3, 0, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR) \
    CALL(btlevtcmd_AcSetFlag, 0)                                                                              \
    CALL(btlevtcmd_AcSetOutputParam, 1, 0)                                                                    \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 20, 1, 60)                                                         \
    CALL(pm64AcTime, 1)
/* a timed press as the move lands (Headbonk's) */
#define PM64_AC_TIMED                                                                                         \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                           \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                     \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 1, 1, 0)
/* (its window, once the move is there) */
#define PM64_AC_TIMED_WINDOW                                                                                  \
    CALL(btlevtcmd_ac_timing_flag_onoff, 1, 1)                                                                \
    CALL(btlevtcmd_ac_timing_get_success_frame, LW(0))                                                        \
    DIVIDE(LW(0), 2)                                                                                          \
    WAIT_FRAMES(LW(0))                                                                                        \
    CALL(btlevtcmd_ac_timing_flag_onoff, 0, 1)                                                                \
    CALL(btlevtcmd_ResultAC)
/* hold A, let go when the light comes on (Bobbery's Bomb's gauge in PM64's body_slam timing: held, it fills in 65
 * PM64 frames (154 a frame), then the light: let go within its difficulty table's frames + 2, {9 .. 3} + 2 at 30
 * fps, here doubled: 16 frames at the normal level, 12 at Expert) */
#define PM64_AC_HOLD_A                                                                                        \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                           \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                     \
    CALL(btlevtcmd_AcGetDifficulty, LW(0))                                                                    \
    SUBTRACT(LW(0), 3)                                                                                        \
    SWITCH(LW(0))                                                                                             \
        CASE_LESS_OR_EQUAL(-3)                                                                                \
        SET_VALUE(LW(1), 22)                                                                                  \
        CASE_EQUAL(-2)                                                                                        \
        SET_VALUE(LW(1), 20)                                                                                  \
        CASE_EQUAL(-1)                                                                                        \
        SET_VALUE(LW(1), 18)                                                                                  \
        CASE_EQUAL(0)                                                                                         \
        SET_VALUE(LW(1), 16)                                                                                  \
        CASE_EQUAL(1)                                                                                         \
        SET_VALUE(LW(1), 14)                                                                                  \
        CASE_EQUAL(2)                                                                                         \
        SET_VALUE(LW(1), 12)                                                                                  \
        CASE_DEFAULT                                                                                          \
        SET_VALUE(LW(1), 10)                                                                                  \
    END_SWITCH                                                                                                \
    CALL(btlevtcmd_AcSetParamAll, 2, PM64_FRAMES(65), LW(1), 0, 100, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)   \
    CALL(btlevtcmd_AcSetFlag, 15)                                                                             \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 15, 1, 0)                                                          \
    CALL(pm64AcTime, 1)
/* hold the stick left, let go when the light comes on (Shell Toss's gauge; its marker's speed set so the middle's
 * +-12 lasts PM64's hammer window: its table {11 .. 5} PM64 frames, doubled, 16 frames at the normal level and 12
 * at Expert; TTYD's own Shell Toss speeds had left 10 and 4) */
#define PM64_AC_HOLD_LEFT                                                                                     \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                           \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                     \
    CALL(btlevtcmd_AcGetDifficulty, LW(0))                                                                    \
    SUBTRACT(LW(0), 3)                                                                                        \
    SWITCH(LW(0))                                                                                             \
        CASE_LESS_OR_EQUAL(-3)                                                                                \
        SET_VALUE(LW(0), 360)                                                                                 \
        SET_VALUE(LW(1), 109)                                                                                 \
        CASE_EQUAL(-2)                                                                                        \
        SET_VALUE(LW(0), 280)                                                                                 \
        SET_VALUE(LW(1), 120)                                                                                 \
        CASE_EQUAL(-1)                                                                                        \
        SET_VALUE(LW(0), 240)                                                                                 \
        SET_VALUE(LW(1), 133)                                                                                 \
        CASE_EQUAL(0)                                                                                         \
        SET_VALUE(LW(0), 200)                                                                                 \
        SET_VALUE(LW(1), 150)                                                                                 \
        CASE_EQUAL(1)                                                                                         \
        SET_VALUE(LW(0), 200)                                                                                 \
        SET_VALUE(LW(1), 171)                                                                                 \
        CASE_EQUAL(2)                                                                                         \
        SET_VALUE(LW(0), 200)                                                                                 \
        SET_VALUE(LW(1), 200)                                                                                 \
        CASE_DEFAULT                                                                                          \
        SET_VALUE(LW(0), 200)                                                                                 \
        SET_VALUE(LW(1), 240)                                                                                 \
    END_SWITCH                                                                                                \
    CALL(btlevtcmd_AcSetParamAll, 2, LW(0), 0, 1, LW(1), EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)               \
    CALL(btlevtcmd_AcSetFlag, 3)                                                                              \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 19, 1, 60)
/* mash to fill the gauge (Bob-ombast's); AcGetOutputParam 1: how full. PM64_AC_MASH presses A (PM64's mash-A
 * meters: Dizzy Shell, Air Lift, Bombette's); PM64_AC_MASH_LEFT tilts the stick left and lets go, again and again
 * (input 7, Shell Slam's: PM64's push-left meters, Fire Shell and Air Raid) */
#define PM64_AC_MASH PM64_AC_MASH_IN(1)
#define PM64_AC_MASH_LEFT PM64_AC_MASH_IN(7)
#define PM64_AC_MASH_IN(input)                                                                                \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                           \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                     \
    CALL(btlevtcmd_AcGetDifficulty, LW(0))                                                                    \
    SUBTRACT(LW(0), 3)                                                                                        \
    SWITCH(LW(0))                                                                                             \
        CASE_LESS_OR_EQUAL(-3)                                                                                \
        SET_VALUE(LW(0), 300)                                                                                 \
        SET_VALUE(LW(1), 20)                                                                                  \
        SET_VALUE(LW(2), 20)                                                                                  \
        CASE_EQUAL(-2)                                                                                        \
        SET_VALUE(LW(0), 270)                                                                                 \
        SET_VALUE(LW(1), 18)                                                                                  \
        SET_VALUE(LW(2), 22)                                                                                  \
        CASE_EQUAL(-1)                                                                                        \
        SET_VALUE(LW(0), 255)                                                                                 \
        SET_VALUE(LW(1), 17)                                                                                  \
        SET_VALUE(LW(2), 23)                                                                                  \
        CASE_EQUAL(0)                                                                                         \
        SET_VALUE(LW(0), 225)                                                                                 \
        SET_VALUE(LW(1), 16)                                                                                  \
        SET_VALUE(LW(2), 24)                                                                                  \
        CASE_EQUAL(1)                                                                                         \
        SET_VALUE(LW(0), 210)                                                                                 \
        SET_VALUE(LW(1), 15)                                                                                  \
        SET_VALUE(LW(2), 26)                                                                                  \
        CASE_EQUAL(2)                                                                                         \
        SET_VALUE(LW(0), 180)                                                                                 \
        SET_VALUE(LW(1), 14)                                                                                  \
        SET_VALUE(LW(2), 28)                                                                                  \
        CASE_DEFAULT                                                                                          \
        SET_VALUE(LW(0), 150)                                                                                 \
        SET_VALUE(LW(1), 13)                                                                                  \
        SET_VALUE(LW(2), 28)                                                                                  \
    END_SWITCH                                                                                                \
    CALL(btlevtcmd_AcSetParamAll, input, LW(0), 178, LW(1), LW(2), 15, 46, EVT_NULLPTR)                       \
    CALL(btlevtcmd_AcSetGaugeParam, 45, 75, 100, 100)                                                         \
    CALL(btlevtcmd_AcSetFlag, 64)                                                                             \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 6, 1, 0)
/* hold A and let go in the gauge's top (Tease's); AcGetOutputParam 1: the chance it gives */
#define PM64_AC_GAUGE                                                                                         \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                           \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                     \
    CALL(btlevtcmd_AcSetFlag, 41)                                                                             \
    CALL(btlevtcmd_AcGetDifficulty, LW(0))                                                                    \
    SUBTRACT(LW(0), 3)                                                                                        \
    SWITCH(LW(0))                                                                                             \
        CASE_LESS_OR_EQUAL(-3)                                                                                \
        SET_VALUE(LW(0), 3)                                                                                   \
        SET_VALUE(LW(1), 50)                                                                                  \
        CASE_EQUAL(-2)                                                                                        \
        SET_VALUE(LW(0), 4)                                                                                   \
        SET_VALUE(LW(1), 80)                                                                                  \
        CASE_EQUAL(-1)                                                                                        \
        SET_VALUE(LW(0), 5)                                                                                   \
        SET_VALUE(LW(1), 100)                                                                                 \
        CASE_EQUAL(0)                                                                                         \
        SET_VALUE(LW(0), 7)                                                                                   \
        SET_VALUE(LW(1), 100)                                                                                 \
        CASE_EQUAL(1)                                                                                         \
        SET_VALUE(LW(0), 8)                                                                                   \
        SET_VALUE(LW(1), 110)                                                                                 \
        CALL(btlevtcmd_AcSetFlag, 49)                                                                         \
        CASE_EQUAL(2)                                                                                         \
        SET_VALUE(LW(0), 10)                                                                                  \
        SET_VALUE(LW(1), 120)                                                                                 \
        CALL(btlevtcmd_AcSetFlag, 49)                                                                         \
        CASE_DEFAULT                                                                                          \
        SET_VALUE(LW(0), 12)                                                                                  \
        SET_VALUE(LW(1), 130)                                                                                 \
        CALL(btlevtcmd_AcSetFlag, 49)                                                                         \
    END_SWITCH                                                                                                \
    CALL(btlevtcmd_AcSetParamAll, 1, 240, 178, LW(0), LW(1), 100, 1, EVT_NULLPTR)                             \
    CALL(btlevtcmd_AcSetGaugeParam, 34, 68, 100, 100)                                                         \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 6, 1, 0)

/* Stylish windows ("Stylish moves", pm64_stylish, pm64_link.cpp; on by default): TTYD's Stylish press in each of
 * the PM64 partners' attacks, once its hits are done, as the partner bounces back, lands or pauses. TTYD's own
 * check (BattleAcrobatStart/Main: A in the window, Timing Tutor's "!", Simplifier's press), its reward (the
 * weapon's Star Power multiplier, the crowd's cheer and "Nice" sign) and, online, its sync (ACRGetResult's). A good
 * press: a full turn about y. Off: no window, the move as before. */
static int pm64StylishOn(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("pm64_stylish", 1, 0, 1); /* (pm64_link.cpp's toggle; declared here too) */
    }
    return sOn != NULL && *sOn != 0;
}

/* the window this move armed: 0 none, 1 open, 2 decided; its arming event (gone: decided) */
static int sStylishState;
static int sStylishEvent;

/* pm64StylishArm(at, len): the window opens at frame at and stays len frames (at 0: a press in the 6 frames before
 * counts as too early); blocks until the press or its end (a sibling's, PM64_STYLISH_ARM, while the move goes on) */
static USER_FUNC(pm64StylishArm) {
    BattleWork* wp = _battleWorkPointer;
    if (isFirstCall) {
        const int at = evtGetValue(event, event->args[0]);
        const int len = evtGetValue(event, event->args[1]);
        sStylishState = 0;
        if (wp == NULL || !pm64StylishOn() || evtUnit(event, BTL_UNIT_SELF) == NULL) {
            return EVT_RETURN_DONE;
        }
        BattleAcrobatStart(wp, BattleTransID(event, BTL_UNIT_SELF), at, at + len, at + len, at > 0 ? 0 : 6);
        sStylishState = 1;
        sStylishEvent = event->eventId;
        portDiscoverReady("pm64_stylish");
        if (pm64Log()) {
            printf("[pm64] Stylish window: frames %d-%d\n", at, at + len);
            fflush(stdout);
        }
    }
    if (sStylishState != 1 || wp == NULL) {
        return EVT_RETURN_DONE;
    }
    {
        /* tests: TTYD_PM64_STYLISH_AUTO=1 every window pressed in time, as it opens (the debug Auto Command badge
           can't be given to a test's partner) */
        static int sAuto = -1;
        if (sAuto < 0) {
            const char* v = getenv("TTYD_PM64_STYLISH_AUTO");
            sAuto = v != NULL && v[0] != '\0' && v[0] != '0';
        }
        if (sAuto && wp->stylishCurFrame >= wp->stylishWindowStart) {
            wp->stylishResult = 2;
            sStylishState = 2;
            return EVT_RETURN_DONE;
        }
    }
    if (BattleAcrobatMain(wp) == EVT_RETURN_BLOCK) {
        return EVT_RETURN_BLOCK;
    }
    sStylishState = 2;
    return EVT_RETURN_DONE;
}

/* pm64StylishWait(out): out 1 when this move armed a window (waits for it to be decided first), else 0 */
static USER_FUNC(pm64StylishWait) {
    (void)isFirstCall;
    if (sStylishState == 1 && evtCheckID(sStylishEvent)) {
        return EVT_RETURN_BLOCK;
    }
    evtSetValue(event, event->args[0], sStylishState != 0);
    sStylishState = 0;
    return EVT_RETURN_DONE;
}

/* pm64StylishSpin(unit, frames): a full turn about y over frames (then the turn it had); a good press's, and its
 * mark (Things to try: used) */
static USER_FUNC(pm64StylishSpin) {
    static float sY;
    BattleUnit* unit = evtUnit(event, event->args[0]);
    const int frames = evtGetValue(event, event->args[1]);
    if (unit == NULL || frames <= 0) {
        return EVT_RETURN_DONE;
    }
    if (isFirstCall) {
        sY = unit->rotation.y;
        event->userdata[0] = 0;
        portDiscoverUsed("pm64_stylish");
        if (pm64Log()) {
            printf("[pm64] Stylish!\n");
            fflush(stdout);
        }
    }
    event->userdata[0]++;
    if (event->userdata[0] >= frames) {
        unit->rotation.y = sY;
        return EVT_RETURN_DONE;
    }
    unit->rotation.y = sY + 360.0f * (float)event->userdata[0] / (float)frames;
    return EVT_RETURN_BLOCK;
}

/* the window, armed as the move goes on (at, len: pm64StylishArm's) */
#define PM64_STYLISH_ARM(at, len)                                                                             \
    BEGIN_SIBLING_EVENT                                                                                       \
        CALL(pm64StylishArm, at, len)                                                                         \
    END_SIBLING_EVENT
/* its result, later in the move (after the window's end; nothing when none was armed): a good press the
 * Stylish's reward and the turn, else the crowd's no-try. Uses LW(0). */
#define PM64_STYLISH_GET                                                                                      \
    CALL(pm64StylishWait, LW(0))                                                                              \
    IF_INT_EQUAL(LW(0), 1)                                                                                    \
        CALL(btlevtcmd_ACRGetResult, LW(0), EVT_NULLPTR)                                                      \
        IF_INT_GREATER_OR_EQUAL(LW(0), 2)                                                                     \
            CALL(btlevtcmd_AudienceDeclareAcrobatResult, LW(12), 1, 0, 0, 0)                                  \
            CALL(pm64StylishSpin, BTL_UNIT_SELF, 16)                                                          \
        ELSE                                                                                                  \
            CALL(evt_audience_acrobat_notry)                                                                  \
        END_IF                                                                                                \
    END_IF
/* a window now, the move waiting on it (as the partner lands or arrives: a press as it does) */
#define PM64_STYLISH_NOW(len)                                                                                 \
    CALL(pm64StylishArm, 0, len)                                                                              \
    PM64_STYLISH_GET

/* tests (TTYD_PM64_LOG): pm64MissLog(unit, pre-check): a hit the pre-check turned away (dodged, intangible,
 * ...) logged, as portPm64HitLog logs the ones dealt */
static USER_FUNC(pm64MissLog) {
    const BattleUnit* unit = BattleGetUnitPtr(_battleWorkPointer, BattleTransID(event, evtGetValue(event, event->args[0])));
    if (pm64Log()) {
        printf("[pm64] hit on %s turned away: pre-check %d\n",
               unit != NULL && unit->kindParams != NULL && unit->kindParams->name != NULL ? unit->kindParams->name : "?",
               (int)evtGetValue(event, event->args[1]));
        fflush(stdout);
    }
    return EVT_RETURN_DONE;
}

/* tests (TTYD_PM64_LOG): pm64Trace(what, a, b, c): a move's command outcome logged ("[pm64] Shell Shot: ...") */
static USER_FUNC(pm64Trace) {
    (void)isFirstCall;
    if (pm64Log()) {
        printf("[pm64] %s: %d %d %d\n", (const char*)evtGetValue(event, event->args[0]),
               (int)evtGetValue(event, event->args[1]), (int)evtGetValue(event, event->args[2]),
               (int)evtGetValue(event, event->args[3]));
        fflush(stdout);
    }
    return EVT_RETURN_DONE;
}

/* pm64UnitHp(unit, out hp): the unit's HP, -1 when it is gone (btlevtcmd_GetHp without the NULL unit) */
static USER_FUNC(pm64UnitHp) {
    const BattleUnit* unit = evtUnit(event, event->args[0]);
    (void)isFirstCall;
    evtSetValue(event, event->args[1], unit != NULL ? unit->currentHp : -1);
    return EVT_RETURN_DONE;
}

/* pm64KoAt0(unit, part): a unit an earlier hit of the move (not its last) took to 0 HP is knocked out, with no
 * hit of its own: no damage, no pre-check, no counter on the attacker (BattleCheckDamage's own KO at 0 HP: a last
 * hit, through BattleDamageDirect, with nothing dealt). Nothing when it still has HP or is gone. */
static USER_FUNC(pm64KoAt0) {
    BattleUnit* self = evtUnit(event, BTL_UNIT_SELF);
    BattleUnit* unit = evtUnit(event, event->args[0]);
    (void)isFirstCall;
    if (unit == NULL || unit->currentHp > 0) {
        return EVT_RETURN_DONE;
    }
    if (pm64Log()) {
        printf("[pm64] a 0-HP target knocked out with no hit of its own\n");
        fflush(stdout);
    }
    BattleDamageDirect(self != NULL ? self->unitId : -5, unit, BtlUnit_GetPartsPtr(unit, evtGetValue(event, event->args[1])),
                       0, 0, DAMAGE_FLAG_LAST_HIT | DAMAGE_HIT_STATUS_ONLY, 0, 0);
    return EVT_RETURN_DONE;
}

/* One hit on LW(3)/LW(4) with weapon LW(12), the command's result in: a dodge (LW(5) -1), or the damage with
 * the Nice/Good rating when the command went well (LW(15) counts those). sHitEvt rolls the hit (a sweep's or
 * sHitAllEvt's next target); sHitCheckedEvt follows a move's own CommandPreCheckDamage that already came back 1,
 * so it does not roll the accuracy again (only an evasive, invisible or intangible target still turns it away). */
#define PM64_HIT_EVT(name, preflags)                                                                          \
    static EVT_BEGIN(name)                                                                                    \
        CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), preflags, LW(6))                  \
        IF_INT_NOT_EQUAL(LW(6), 1)                                                                            \
            CALL(pm64MissLog, LW(3), LW(6))                                                                   \
            IF_INT_EQUAL(LW(6), 3)                                                                            \
                CALL(btlevtcmd_StartAvoid, LW(3), 38)                                                         \
            END_IF                                                                                            \
            IF_INT_EQUAL(LW(6), 6)                                                                            \
                CALL(btlevtcmd_StartAvoid, LW(3), 39)                                                         \
            END_IF                                                                                            \
            IF_INT_EQUAL(LW(6), 2)                                                                            \
                CALL(btlevtcmd_StartAvoid, LW(3), 40)                                                         \
            END_IF                                                                                            \
            SET_VALUE(LW(5), -1)                                                                              \
            RETURN                                                                                            \
        END_IF                                                                                                \
        CALL_CHILD(sHitDealEvt)                                                                               \
        RETURN                                                                                                \
    EVT_END()

static EVT_BEGIN(sHitDealEvt)
    CALL(btlevtcmd_GetResultAC, LW(0))
    IF_BITS_SET(LW(0), 2)
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        CALL(btlevtcmd_GetResultPrizeLv, LW(3), 0, LW(6))
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        IF_INT_GREATER_OR_EQUAL(LW(6), 0)
            CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
            CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))
            ADD(LW(15), 1)
        END_IF
    ELSE
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
    END_IF
    RETURN
EVT_END()

PM64_HIT_EVT(sHitEvt, DAMAGE_FLAG_LAST_HIT)
PM64_HIT_EVT(sHitCheckedEvt, DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_ALWAYS_HIT)

/* Every target from LW(3)/LW(4) on, one after another LW(11) frames apart: effect LW(13) on it (pm64Fx; -1
 * none), a beam LW(14) to it from the partner (pm64Beam; 0 none), the hit; the rating once if none went well */
static EVT_BEGIN(sHitAllEvt)
    SET_VALUE(LW(15), 0)
    LABEL(10)
    CALL(pm64Fx, LW(13), LW(3), 12)
    IF_INT_NOT_EQUAL(LW(14), 0)
        CALL(pm64Beam, LW(14), BTL_UNIT_SELF, LW(3), 18)
    END_IF
    CALL_CHILD(sHitEvt)
    MULTIPLY(LW(11), 2) /* (PM64's frames apart: PM64_FRAMES) */
    WAIT_FRAMES(LW(11))
    DIVIDE(LW(11), 2)
    CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
    IF_INT_NOT_EQUAL(LW(3), -1)
        GOTO(10)
    END_IF
    IF_INT_EQUAL(LW(15), 0)
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    RETURN
EVT_END()

/* the camera on the partner, or following it to the target */
#define PM64_CAM_SELF                                                                                         \
    CALL(evt_btl_camera_set_mode, 0, 7)                                                                       \
    CALL(evt_btl_camera_set_homing_unit, 0, BTL_UNIT_SELF, BTL_UNIT_SELF)                                     \
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)                                                                \
    CALL(evt_btl_camera_set_zoom, 0, 250)
#define PM64_CAM_TARGET                                                                                       \
    CALL(evt_btl_camera_set_mode, 0, 11)                                                                      \
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))                              \
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)                                                                \
    CALL(evt_btl_camera_set_zoom, 0, 300)
#define PM64_CAM_STAGE                                                                                        \
    CALL(evt_btl_camera_set_mode, 0, 0)                                                                       \
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)                                                                \
    CALL(evt_btl_camera_set_posoffset, 0, 0, 0, 0)
#define PM64_FACE_TARGET                                                                                      \
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))                       \
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
/* a dodged hit's reaction (LW(5): CommandPreCheckDamage's result) */
#define PM64_AVOID                                                                                            \
    IF_INT_EQUAL(LW(5), 3)                                                                                    \
        CALL(btlevtcmd_StartAvoid, LW(3), 38)                                                                 \
    END_IF                                                                                                    \
    IF_INT_EQUAL(LW(5), 6)                                                                                    \
        CALL(btlevtcmd_StartAvoid, LW(3), 39)                                                                 \
    END_IF                                                                                                    \
    IF_INT_EQUAL(LW(5), 2)                                                                                    \
        CALL(btlevtcmd_StartAvoid, LW(3), 40)                                                                 \
    END_IF
/* a single hit's end: the rating if it didn't go well, the audience's Star Power */
#define PM64_ONE_DONE                                                                                         \
    IF_INT_EQUAL(LW(15), 0)                                                                                   \
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)                                                   \
    END_IF                                                                                                    \
    CALL(btlevtcmd_StopAC)                                                                                    \
    CALL(evt_audience_ap_recovery)                                                                            \
    CALL(btlevtcmd_InviteApInfoReport)
/* home again, as row anim (flying, floating, running), at speed */
#define PM64_HOME(anim, speed)                                                                                \
    PM64_CAM_STAGE                                                                                            \
    CALL(pm64SetAnim, BTL_UNIT_SELF, anim, -1)                                                                \
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, PM64_SPEED(speed))                                            \
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))                                            \
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)
/* bounced up and back off the target, as row anim */
#define PM64_BOUNCE(anim, back, frames)                                                                       \
    CALL(pm64SetAnim, BTL_UNIT_SELF, anim, -1)                                                                \
    CALL(btlevtcmd_SetFallAccel, BTL_UNIT_SELF, PM64_ACCEL(0.5f))                                             \
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))                                                \
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), back)                                              \
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, EVT_NULLPTR, LW(1), EVT_NULLPTR)                                \
    CALL(btlevtcmd_JumpPosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), PM64_FRAMES(frames), -1)

/* A move's damage set by its script this use (pm64GaugeDamage, pm64BombDamage): portPm64BattleCosts re-wears
 * the worn weapons every frame, so wear() lays this back on until PM64_END lets it go (hits frames apart, Mega
 * Bomb's, Air Raid's, keep it). */
static struct {
    const BattleWeapon* w;
    u32 v[6];
    int owner; /* (pm64Owner: let go once that event is gone, a move cut short by a counter included) */
} sHeldDmg;

static void pm64HoldDamage(EventEntry* event, const BattleWeapon* w) {
    int i;
    sHeldDmg.w = w;
    sHeldDmg.owner = pm64Owner(event, evtUnit(event, BTL_UNIT_SELF));
    for (i = 0; i < 6; i++) {
        sHeldDmg.v[i] = w->hpDamageWork[i];
    }
}

static USER_FUNC(pm64ReleaseDamage) {
    sHeldDmg.w = NULL;
    sHeldDmg.owner = 0;
    return EVT_RETURN_DONE;
}

/* Each frame (portPm64BattleCosts): what a move left that its PM64_END never undid (the move's event ended
 * early: a counter, a superguard, a battle torn down) let go. Out of battle all of it goes. */
static void bowBattleOver(void);
static void pm64MovesFrame(void) {
    const int out = gp == NULL || !gp->inBattle || _battleWorkPointer == NULL;
    int i;
    briefFrame(out);
    if (out) {
        bowBattleOver();
    }
    for (i = 0; i < (int)(sizeof(sForced) / sizeof(sForced[0])); i++) {
        if (sForced[i].unit != NULL) {
            if (out || sForced[i].owner == 0 || !evtCheckID(sForced[i].owner)) {
                if (sForced[i].anim >= 0 && pm64Log()) {
                    printf("[pm64] row %d left by an ended move cleared%s\n", sForced[i].anim, out ? " (battle over)" : "");
                    fflush(stdout);
                }
                forcedClear(i);
            }
        }
    }
    {
        /* (the frame a battle starts or ends: a battle's effects were all freed with it (effAutoRelease), so a
           held one is only forgotten, never deleted: its pool entry and userdata may be another effect's now) */
        static int sWasIn = -1;
        const int in = gp != NULL && gp->inBattle;
        if (in != sWasIn) {
            sWasIn = in;
            for (i = 0; i < HELD_COUNT; i++) {
                heldForget(i);
            }
        }
    }
    for (i = 0; i < HELD_COUNT; i++) {
        /* (one that ended on its own is forgotten at once, the first frame its entry is free or another's: a later
           effect of the same type that takes the entry and the same userdata is not mistaken for it) */
        if (sHeld[i].e != NULL && !heldOurs(i)) {
            heldForget(i);
        }
        if (sHeld[i].e != NULL && (out || sHeld[i].owner == 0 || !evtCheckID(sHeld[i].owner))) {
            heldEnd(i);
        }
    }
    if (sHeldDmg.w != NULL && (out || sHeldDmg.owner == 0 || !evtCheckID(sHeldDmg.owner))) {
        sHeldDmg.w = NULL;
        sHeldDmg.owner = 0;
    }
    if (out) {
        for (i = 0; i < (int)(sizeof(sShock) / sizeof(sShock[0])); i++) {
            sShock[i].e = NULL;
        }
    }
}

static int selectedMove(void);

/* the unit is a partner using a worn PM64 move: any side's (a versus fight's other side included), not only
 * the alliance-0 partner's */
static int pm64MoveUser(const BattleUnit* unit) {
    return unit->currentKind >= TYPE_PARTNER_MIN && unit->currentKind < TYPE_PARTNER_MAX && selectedMove() >= 0;
}

/* btlevtcmd_CheckDamage / CommandCheckDamage: the attacker's event was ended by the hit (a counter: spiky,
 * fiery, electric, poison, Payback, ...), so a PM64 move's PM64_END will not run. Its leftovers go now, before
 * the hurt the counter plays: the row (the hurt pose shows), the held effects and damage, and the move's
 * offset, turn, size and fade back to plain (TTYD's own partners are reset the same way by their hurt). */
void portPm64MoveCut(BattleUnit* attacker) {
    BattleUnitPart* part;
    int i;
    if (attacker == NULL || _battleWorkPointer == NULL || !pm64MoveUser(attacker)) {
        return;
    }
    if (pm64Log()) {
        printf("[pm64] move cut short by a counter: its leftovers cleared\n");
        fflush(stdout);
    }
    i = forcedSlot(attacker, 0);
    if (i >= 0) {
        forcedClear(i);
    }
    for (i = 0; i < HELD_COUNT; i++) {
        heldEnd(i);
    }
    sHeldDmg.w = NULL;
    sHeldDmg.owner = 0;
    BtlUnit_SetDispOffset(attacker, 0.0f, 0.0f, 0.0f);
    BtlUnit_SetRotate(attacker, 0.0f, 0.0f, 0.0f);
    BtlUnit_SetRotateOffset(attacker, 0.0f, 0.0f, 0.0f);
    BtlUnit_SetScale(attacker, 1.0f, 1.0f, 1.0f);
    part = BtlUnit_GetPartsPtr(attacker, 1);
    if (part != NULL) {
        part->color.a = 255;
    }
}

/* pm64GaugeDamage(weapon, fill 0-100, base, per): the weapon's damage this time, by how full the gauge got (PM64's
 * moves whose damage is the meter's, not the rank's): base + fill / per, on every rank and result */
static USER_FUNC(pm64GaugeDamage) {
    BattleWeapon* w = (BattleWeapon*)evtGetValue(event, event->args[0]);
    const int fill = evtGetValue(event, event->args[1]);
    const int base = evtGetValue(event, event->args[2]);
    const int per = evtGetValue(event, event->args[3]);
    int i;
    if (w != NULL && w->hpDamageFn == weaponGetPowerFromPartyAttackLv && per > 0) {
        for (i = 0; i < 6; i++) {
            w->hpDamageWork[i] = (u32)(base + (fill < 0 ? 0 : fill > 100 ? 100 : fill) / per);
        }
        pm64HoldDamage(event, w);
    }
    return EVT_RETURN_DONE;
}

static int weaponRank(const BattleWeapon* w);

/* pm64WeaponRank(weapon, out): the rank (0-2) of the PM64 partner using it */
static USER_FUNC(pm64WeaponRank) {
    evtSetValue(event, event->args[1], weaponRank((const BattleWeapon*)evtGetValue(event, event->args[0])));
    return EVT_RETURN_DONE;
}

/* --- each partner's own move scripts, one file each in pm64_moves/ */
#include "pm64_moves/goombario.inc"
#include "pm64_moves/kooper.inc"
#include "pm64_moves/bombette.inc"
#include "pm64_moves/parakarry.inc"
#include "pm64_moves/watt.inc"
#include "pm64_moves/sushie.inc"
#include "pm64_moves/lakilester.inc"

/* --- Bow (on Vivian): Smack and Fan Smack (Shade Fist, Infatuate), Outta Sight (Veil), Spook (Fiery Jinx).
 * Each follows PM64's own battle script for her (battle_partner_bow in the PM64 decompilation: smack, fanSmack,
 * outtaSight with hidePlayer, spook), re-made in TTYD's script commands. PM64's battles run 30 frames a second
 * and TTYD's 60, so every PM64 wait and flight here is twice as many frames, every per-frame step half. Her
 * battle sprite's animations (PM64's BattleBow list): */
#define BOW_STILL 0
#define BOW_IDLE 1
#define BOW_WALK 2 /* (her standing in battle: PM64's DefaultAnims) */
#define BOW_RUN 3  /* (flying) */
#define BOW_PRESLAP 5
#define BOW_SLAP_ONCE 7
#define BOW_SLAP_BACK 8
#define BOW_FAN_ONCE 10
#define BOW_FAN_BACK 11
#define BOW_CONCEAL 12
#define BOW_SPOOK_LOOP 14
#define BOW_CELEBRATE 17
#define BOW_CELEBRATE_FAST 18
#define BOW_INJURED 26

/* pm64BowSlaps(progress, rank, fan, out): the slaps PM64's Smack command earns (action_cmd/smack: the result
 * tier, how many of the rank's thresholds the meter passed; PM64's scripts slap tier + 1 times):
 * Normal 40/70/99, Super 35/60/80/99, Ultra 35/35/60/80/99 (Fan Smack at Ultra 35/60/80/99) */
static USER_FUNC(pm64BowSlaps) {
    static const signed char kNormal[] = {40, 70, 99, -1}, kSuper[] = {35, 60, 80, 99, -1};
    static const signed char kUltra[] = {35, 35, 60, 80, 99, -1};
    const int progress = evtGetValue(event, event->args[0]), rank = evtGetValue(event, event->args[1]);
    const int fan = evtGetValue(event, event->args[2]);
    const signed char* t = rank <= 0 ? kNormal : rank == 1 || fan ? kSuper : kUltra;
    int tier = 0;
    (void)isFirstCall;
    while (t[tier] >= 0 && progress >= t[tier]) {
        tier++;
    }
    if (pm64Log()) {
        printf("[pm64] Bow: %s, gauge %d, rank %d, %d slaps\n", fan ? "Fan Smack" : "Smack", progress, rank,
               tier + 1);
        fflush(stdout);
    }
    evtSetValue(event, event->args[3], tier + 1);
    return EVT_RETURN_DONE;
}

/* pm64Fly(unit, x, y, z, frames, arc, ease): PM64's FlyToGoal: the unit flies there in frames, arc units up at
 * the middle, eased in and out (ease 1, EASING_COS_IN_OUT) or not (0, EASING_LINEAR); the script waits */
static USER_FUNC(pm64Fly) {
    BattleUnit* unit = evtUnit(event, event->args[0]);
    const int frames = evtGetValue(event, event->args[4]);
    float t, k;
    if (unit == NULL) {
        return EVT_RETURN_DONE;
    }
    if (isFirstCall) {
        event->userdataf[0] = unit->position.x;
        event->userdataf[1] = unit->position.y;
        event->userdataf[2] = unit->position.z;
        event->userdata3 = 0;
    }
    event->userdata3++;
    t = frames > 0 ? (float)event->userdata3 / (float)frames : 1.0f;
    t = t > 1.0f ? 1.0f : t;
    k = evtGetValue(event, event->args[6]) ? 0.5f - 0.5f * cosf(3.14159265f * t) : t;
    {
        const float x = (float)evtGetValue(event, event->args[1]), y = (float)evtGetValue(event, event->args[2]);
        const float z = (float)evtGetValue(event, event->args[3]), arc = (float)evtGetValue(event, event->args[5]);
        BtlUnit_SetPos(unit, event->userdataf[0] + (x - event->userdataf[0]) * k,
                       event->userdataf[1] + (y - event->userdataf[1]) * k + arc * 4.0f * t * (1.0f - t),
                       event->userdataf[2] + (z - event->userdataf[2]) * k);
    }
    return t >= 1.0f ? EVT_RETURN_DONE : EVT_RETURN_BLOCK;
}

/* PM64's EVS_ReturnHome_Success / _Miss: she fades out (200 down by 10 a frame) as she flies home (Run, 30
 * frames, eased), then fades back in (55 up by 10 a frame), with the Boo sounds */
#define BOW_HOME                                                                                              \
    PM64_CAM_STAGE                                                                                            \
    CALL(evt_snd_sfxon, STRING("SOUND_BOO_VANISH_A|SFX_AUDIENCE_TELESA_INVISIBLE1"), 0)                                               \
    BEGIN_INLINE_EVENT                                                                                        \
        SET_VALUE(LW(0), 200)                                                                                 \
        LOOP(40)                                                                                              \
            SUBTRACT(LW(0), 5)                                                                                \
            CALL(btlevtcmd_SetAlpha, BTL_UNIT_SELF, 1, LW(0))                                                 \
            WAIT_FRAMES(1)                                                                                    \
        END_LOOP                                                                                              \
    END_INLINE_EVENT                                                                                          \
    WAIT_FRAMES(20)                                                                                           \
    CALL(pm64SetAnim, BTL_UNIT_SELF, BOW_RUN, -1)                                                             \
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))                                            \
    CALL(pm64Fly, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 60, 0, 1)                                               \
    CALL(pm64SetAnim, BTL_UNIT_SELF, BOW_WALK, -1)                                                            \
    CALL(evt_snd_sfxon, STRING("SOUND_BOO_APPEAR_A|SFX_STG4_TELESA_APPEAR1"), 0)                                                  \
    SET_VALUE(LW(0), 55)                                                                                      \
    LOOP(40)                                                                                                  \
        ADD(LW(0), 5)                                                                                         \
        CALL(btlevtcmd_SetAlpha, BTL_UNIT_SELF, 1, LW(0))                                                     \
        WAIT_FRAMES(1)                                                                                        \
    END_LOOP                                                                                                  \
    CALL(btlevtcmd_SetAlpha, BTL_UNIT_SELF, 1, 255)

/* PM64's smack command (action_cmd/smack): flick the stick left again and again to fill the meter (TTYD's
 * repeatedly-lv command on letting go of the stick held left, tuned as Koops' Shell Slam's, the TTYD move with
 * that command), for LW(9) frames; AcGetOutputParam 1: how full (%) */
#define BOW_AC_FLICK                                                                                          \
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))                                                           \
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))                                                     \
    CALL(btlevtcmd_AcGetDifficulty, LW(0))                                                                    \
    SUBTRACT(LW(0), 3)                                                                                        \
    SWITCH(LW(0))                                                                                             \
        CASE_LESS_OR_EQUAL(-3)                                                                                \
        SET_VALUE(LW(1), 25)                                                                                  \
        SET_VALUE(LW(2), 15)                                                                                  \
        CASE_EQUAL(-2)                                                                                        \
        SET_VALUE(LW(1), 24)                                                                                  \
        SET_VALUE(LW(2), 21)                                                                                  \
        CASE_EQUAL(-1)                                                                                        \
        SET_VALUE(LW(1), 22)                                                                                  \
        SET_VALUE(LW(2), 24)                                                                                  \
        CASE_EQUAL(0)                                                                                         \
        SET_VALUE(LW(1), 20)                                                                                  \
        SET_VALUE(LW(2), 25)                                                                                  \
        CASE_EQUAL(1)                                                                                         \
        SET_VALUE(LW(1), 17)                                                                                  \
        SET_VALUE(LW(2), 27)                                                                                  \
        CASE_EQUAL(2)                                                                                         \
        SET_VALUE(LW(1), 15)                                                                                  \
        SET_VALUE(LW(2), 30)                                                                                  \
        CASE_DEFAULT                                                                                          \
        SET_VALUE(LW(1), 12)                                                                                  \
        SET_VALUE(LW(2), 30)                                                                                  \
    END_SWITCH                                                                                                \
    CALL(btlevtcmd_AcSetParamAll, 7, LW(9), 178, LW(1), LW(2), 20, 100, EVT_NULLPTR)                          \
    CALL(btlevtcmd_AcSetGaugeParam, 35, 60, 80, 100)                                                          \
    CALL(btlevtcmd_AcSetFlag, 0)                                                                              \
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 6, 1, 0)

/* Smack and Fan Smack (PM64 battle_partner_bow smack, fanSmack): while the command runs she vanishes (55) and
 * flies to the enemy (Run, 15 PM64 frames, eased), reappears (by 40 a frame), winds up (PreSlap; Fan Smack:
 * Celebrate, then CelebrateFast) shivering on the spot (half a unit each way), then slaps tier + 1 times, back
 * and forth (SlapOnce/SlapBack, FanSmackOnce/Back with confetti), each slap swelling her to 1.4 for 2 frames,
 * shaking the camera, 1 damage (Fan Smack 2) a slap and a Nice when the meter was full; Fan Smack spins her
 * after each. Should a slap miss, she spins, sees stars, Injured, and goes home. LW(13): Fan Smack. */
static int pm64WeaponIs(const BattleWeapon* w, const BattleWeapon* host);
/* pm64WeaponOf(weapon, host, out): out := 1 when weapon is host's slot's PM64 move (its own copy, the standalone
 * PM64 weapon, or the host's) */
static USER_FUNC(pm64WeaponOf) {
    (void)isFirstCall;
    evtSetValue(event, event->args[2],
                pm64WeaponIs((const BattleWeapon*)evtGetValue(event, event->args[0]),
                             (const BattleWeapon*)evtGetValue(event, event->args[1])));
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(sSmackEvt)
    PM64_BEGIN(PM64_ONE)
    SET_VALUE(LW(13), 0)
    SET_VALUE(LW(9), 114) /* (PM64: 60 - 3 frames) */
    /* (Fan Smack: Infatuate's slot; the weapon is the move's own copy since the standalone PM64 weapons, so never
       the host's pointer: by the slot, or Fan Smack played as Smack) */
    CALL(pm64WeaponOf, LW(12), PTR(&partyWeapon_VivianCharmKissAttack), LW(0))
    IF_INT_EQUAL(LW(0), 1)
        SET_VALUE(LW(13), 1)
        SET_VALUE(LW(9), 174) /* (90 - 3) */
    END_IF
    BOW_AC_FLICK
    /* (PM64's meter: Smack's tick 1300, Fan Smack's 850, in PM64's time) */
    SET_VALUE(LW(0), 1300)
    IF_INT_EQUAL(LW(13), 1)
        SET_VALUE(LW(0), 850)
    END_IF
    SET_VALUE(LW(1), LW(9))
    DIVIDE(LW(1), 2)
    CALL(pm64AcMeter, LW(1), LW(0))
    WAIT_FRAMES(20)
    BEGIN_INLINE_EVENT
        WAIT_FRAMES(20)
        CALL(btlevtcmd_StartAC, 1)
    END_INLINE_EVENT
    CALL(evt_snd_sfxon, STRING("SOUND_BOO_VANISH_A|SFX_AUDIENCE_TELESA_INVISIBLE1"), 0)
    CALL(btlevtcmd_SetAlpha, BTL_UNIT_SELF, 1, 55)
    PM64_FACE_TARGET
    CALL(pm64SetAnim, BTL_UNIT_SELF, BOW_RUN, -1)
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetWidth, LW(3), LW(5))
    DIVIDE(LW(5), 2)
    IF_INT_EQUAL(LW(13), 1)
        ADD(LW(5), 25)
    ELSE
        ADD(LW(5), 15)
    END_IF
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), LW(5))
    ADD(LW(2), 5)
    BEGIN_INLINE_EVENT
        CALL(pm64Fly, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 30, 0, 1)
        IF_INT_EQUAL(LW(13), 0)
            CALL(pm64SetAnim, BTL_UNIT_SELF, BOW_IDLE, -1)
        END_IF
    END_INLINE_EVENT
    PM64_CAM_TARGET
    WAIT_FRAMES(30)
    CALL(evt_snd_sfxon, STRING("SOUND_BOO_APPEAR_A|SFX_STG4_TELESA_APPEAR1"), 0)
    SET_VALUE(LW(0), 55)
    LOOP(10)
        ADD(LW(0), 20)
        CALL(btlevtcmd_SetAlpha, BTL_UNIT_SELF, 1, LW(0))
        WAIT_FRAMES(1)
    END_LOOP
    CALL(btlevtcmd_SetAlpha, BTL_UNIT_SELF, 1, 255)
    CALL(evt_btl_camera_set_zoom, 0, 200)
    IF_INT_EQUAL(LW(13), 1)
        CALL(pm64SetAnim, BTL_UNIT_SELF, BOW_CELEBRATE, -1)
    ELSE
        CALL(pm64SetAnim, BTL_UNIT_SELF, BOW_PRESLAP, -1)
    END_IF
    WAIT_FRAMES(40)
    IF_INT_EQUAL(LW(13), 1)
        CALL(pm64SetAnim, BTL_UNIT_SELF, BOW_CELEBRATE_FAST, -1)
        SET_VALUE(LW(0), 60)
    ELSE
        SET_VALUE(LW(0), 30)
    END_IF
    LOOP(LW(0))
        CALL(btlevtcmd_SetDispOffset, BTL_UNIT_SELF, FLOAT(0.5f), 0, 0)
        WAIT_FRAMES(2)
        CALL(btlevtcmd_SetDispOffset, BTL_UNIT_SELF, FLOAT(-0.5f), 0, 0)
        WAIT_FRAMES(2)
    END_LOOP
    CALL(btlevtcmd_SetDispOffset, BTL_UNIT_SELF, 0, 0, 0)
    /* (the command is over by now: its meter decides the slaps) */
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_AcGetOutputParam, 1, LW(0))
    CALL(btlevtcmd_GetPartyTechLv, BTL_UNIT_SELF, LW(1))
    CALL(pm64BowSlaps, LW(0), LW(1), LW(13), LW(10))
    SET_VALUE(LW(7), 0)
    IF_INT_GREATER_OR_EQUAL(LW(0), 100)
        SET_VALUE(LW(7), DAMAGE_FLAG_AC_SUCCESS) /* (PM64: a Nice at a full meter) */
    END_IF
    CALL(btlevtcmd_StopAC)
    SET_VALUE(LW(11), 0)
    LABEL(10)
    /* (the accuracy is rolled once, for the first slap; the rest land unless the target can't be touched) */
    IF_INT_EQUAL(LW(11), 0)
        CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
    ELSE
        CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_ALWAYS_HIT, LW(5))
        IF_INT_NOT_EQUAL(LW(5), 1)
            CALL(pm64MissLog, LW(3), LW(5))
            GOTO(20) /* (a slap has landed: the rating, and home) */
        END_IF
    END_IF
    IF_INT_NOT_EQUAL(LW(5), 1)
        /* missed: she spins off, dazed */
        PM64_AVOID
        IF_INT_EQUAL(LW(13), 1)
            CALL(pm64SetAnim, BTL_UNIT_SELF, BOW_FAN_ONCE, -1)
        ELSE
            CALL(pm64SetAnim, BTL_UNIT_SELF, BOW_SLAP_ONCE, -1)
        END_IF
        SET_VALUE(LW(0), 0)
        LOOP(40)
            SUBTRACT(LW(0), 23)
            CALL(btlevtcmd_SetRotate, BTL_UNIT_SELF, 0, LW(0), 0)
            WAIT_FRAMES(1)
        END_LOOP
        CALL(btlevtcmd_SetRotate, BTL_UNIT_SELF, 0, 0, 0)
        CALL(pm64SetAnim, BTL_UNIT_SELF, BOW_INJURED, -1)
        CALL(pm64Fx, 11, BTL_UNIT_SELF, 30)
        WAIT_FRAMES(60)
        CALL(pm64SetAnim, BTL_UNIT_SELF, BOW_IDLE, -1)
        WAIT_FRAMES(20)
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
        CALL(evt_audience_ap_recovery)
        CALL(btlevtcmd_InviteApInfoReport)
        GOTO(95)
    END_IF
    ADD(LW(11), 1)
    /* the slap: swelling, back and forth */
    CALL(btlevtcmd_SetScale, BTL_UNIT_SELF, FLOAT(1.4f), FLOAT(1.4f), FLOAT(1.0f))
    SET_VALUE(LW(0), LW(11))
    MODULO(LW(0), 2)
    IF_INT_EQUAL(LW(13), 1)
        IF_INT_EQUAL(LW(0), 1)
            CALL(pm64SetAnim, BTL_UNIT_SELF, BOW_FAN_ONCE, -1)
        ELSE
            CALL(pm64SetAnim, BTL_UNIT_SELF, BOW_FAN_BACK, -1)
        END_IF
        CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
        CALL(pm64Fx, 18, LW(3), 0)
        CALL(evt_snd_sfxon, STRING("SOUND_BOW_FAN_SMACK|SFX_BTL_CHUCHURINA_ATTACK2"), 0)
    ELSE
        IF_INT_EQUAL(LW(0), 1)
            CALL(pm64SetAnim, BTL_UNIT_SELF, BOW_SLAP_ONCE, -1)
        ELSE
            CALL(pm64SetAnim, BTL_UNIT_SELF, BOW_SLAP_BACK, -1)
        END_IF
        CALL(evt_snd_sfxon, STRING("SOUND_BOW_SMACK|SFX_BTL_CHUCHURINA_ATTACK1"), 0)
    END_IF
    WAIT_FRAMES(4)
    CALL(btlevtcmd_SetScale, BTL_UNIT_SELF, FLOAT(1.0f), FLOAT(1.0f), FLOAT(1.0f))
    CALL(evt_btl_camera_shake_h, 0, 2, 0, 12, 13)
    /* (CheckDamage takes its flags as written, not a variable's value: one call for each. Every slap is a last
     * hit, so the one that takes the target to 0 knocks it out, and the slaps stop there) */
    IF_INT_EQUAL(LW(7), 0)
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
    ELSE
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
    END_IF
    CALL(pm64UnitHp, LW(3), LW(0))
    IF_INT_LESS_OR_EQUAL(LW(0), 0)
        SET_VALUE(LW(10), LW(11))
    END_IF
    IF_INT_EQUAL(LW(13), 1)
        /* Fan Smack: a whirl after each (8 PM64 frames, 144 degrees a frame; the last one twice) */
        SET_VALUE(LW(0), 0)
        LOOP(16)
            ADD(LW(0), 72)
            CALL(btlevtcmd_SetRotate, BTL_UNIT_SELF, 0, LW(0), 0)
            WAIT_FRAMES(1)
        END_LOOP
        IF_INT_GREATER_OR_EQUAL(LW(11), LW(10))
            LOOP(16)
                ADD(LW(0), 36)
                CALL(btlevtcmd_SetRotate, BTL_UNIT_SELF, 0, LW(0), 0)
                WAIT_FRAMES(1)
            END_LOOP
        END_IF
        CALL(btlevtcmd_SetRotate, BTL_UNIT_SELF, 0, 0, 0)
    ELSE
        WAIT_FRAMES(16)
    END_IF
    IF_INT_LESS(LW(11), LW(10))
        CALL(pm64SetAnim, BTL_UNIT_SELF, BOW_IDLE, -1)
        GOTO(10)
    END_IF
    LABEL(20)
    IF_INT_GREATER_OR_EQUAL(LW(7), 1)
        CALL(btlevtcmd_GetResultPrizeLv, LW(3), 0, LW(6))
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_ACSuccessEffect, LW(6), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(6))
    ELSE
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    /* (the Stylish: a press as the last slap's swing ends) */
    PM64_STYLISH_ARM(6, 12)
    WAIT_FRAMES(20)
    PM64_STYLISH_GET
    CALL(pm64SetAnim, BTL_UNIT_SELF, BOW_IDLE, -1)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    LABEL(95)
    BOW_HOME
    PM64_END
EVT_END()

/* Outta Sight (PM64 battle_partner_bow outtaSight; hidePlayer at the next turn's start). No command: she rises
 * a little turning round (10 frames), flies over to Mario in an arc (20, 30 up), turns back and fades to 105
 * on her way down over him (Mario + (-10, 20) by his size); Mario fades to 105 too. Then, through the enemies'
 * turn, every attack at him misses (TTYD's Invisible) and she can't be reached (veiled). As the next turn
 * starts, the two fade back in (by 5 a frame from 105) and she flies home; that turn is hers no more (PM64's
 * PARTNER_TURN_USED: Veil's skipped turn here). Used before Mario's own act, Mario can't act this turn either.
 * sBowRest*: the event that waits for the next turn (it outlives her move). */
static int sBowRestUnit = -1;
static int sBowRestEvtId = -1;
static int sBowRestTurn;
/* sBowHidden: Mario under her veil now; sBowOwnInvisible: his own Invisible turns from before (a Boo's Sheet), kept
 * when she lets him out; sBowHp: his HP as he went under (tests: nothing at him may land); sBowOutPending: Mario's
 * side waits for her to bring him out as the next turn starts (portPm64BowOutWait), PM64's hidePlayer first */
static int sBowHidden;
static int sBowOwnInvisible;
static int sBowHp;
static int sBowOutPending;
static int sBowOutWaited;

int portPm64DrawVeiled(const void* u) {
    const BattleUnit* unit = (const BattleUnit*)u;
    return unit != NULL && unit->currentKind == UNIT_VIVIAN && portPm64PartnerOn(6) == PM64_PARTNER_BOW;
}

/* pm64BowHide(on): Mario hidden (Invisible until the next turn starts) or out again; on 1 also ends Mario's
 * turn when he hasn't acted yet (PM64: playerCantMove while Outta Sight is up) */
static USER_FUNC(pm64BowHide) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* mario = wp != NULL ? BattleGetMarioPtr(wp) : NULL;
    const int on = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (mario == NULL) {
        return EVT_RETURN_DONE;
    }
    if (on) {
        if (!sBowHidden) {
            sBowOwnInvisible = BtlUnit_CheckStatus(mario, STATUS_INVISIBLE) ? mario->invisibleTurns : 0;
            sBowHp = mario->currentHp;
            {
                /* tests: TTYD_PM64_OUTTA_STATUS=<status>[,<status>...] those statuses (StatusEffectType numbers: 6
                   Electric, 16 Charge, 7 Dodgy...) put on Mario as he goes under, 3 turns each: Outta Sight with
                   other statuses on him */
                const char* v = getenv("TTYD_PM64_OUTTA_STATUS");
                while (v != NULL && *v != '\0') {
                    char* end;
                    const long st = strtol(v, &end, 10);
                    if (end == v) {
                        break;
                    }
                    if (st > 0 && st < STATUS_FRIGHT && st != STATUS_INVISIBLE && st != STATUS_FLIPPED) {
                        BtlUnit_SetStatus(mario, (StatusEffectType)st, 3, 3);
                        if (pm64Log()) {
                            printf("[pm64] Bow: test status %ld on Mario as he goes under\n", st);
                            fflush(stdout);
                        }
                    }
                    v = *end == ',' ? end + 1 : end;
                }
            }
        }
        sBowHidden = 1;
        sBowOutPending = 1;
        sBowOutWaited = 0;
        BtlUnit_SetStatus(mario, STATUS_INVISIBLE, 99, 0);
        if (mario->movesRemaining > 0) {
            mario->movesRemaining = 0;
            if (pm64Log()) {
                printf("[pm64] Bow: Outta Sight before Mario's act: his turn is over\n");
                fflush(stdout);
            }
        }
        sBowRestUnit = BattleTransID(event, BTL_UNIT_SELF);
        sBowRestTurn = wp->turnCount;
        if (pm64Log()) {
            printf("[pm64] Bow: Outta Sight on (turn %d: Mario invisible, Bow veiled)\n", (int)wp->turnCount);
            fflush(stdout);
        }
    } else if (sBowHidden) {
        /* out again: his own Invisible (a Boo's Sheet before she hid him) left as it was, else none */
        sBowHidden = 0;
        BtlUnit_SetStatus(mario, STATUS_INVISIBLE, sBowOwnInvisible, 0);
        if (pm64Log()) {
            printf("[pm64] Bow: Mario out of Outta Sight (HP %d -> %d while hidden%s)\n", sBowHp, (int)mario->currentHp,
                   sBowOwnInvisible > 0 ? ", his own Invisible kept" : "");
            fflush(stdout);
        }
    }
    return EVT_RETURN_DONE;
}

/* pm64BowOutDone: she is home; Mario's side may act (her turn stays used) */
static USER_FUNC(pm64BowOutDone) {
    (void)event;
    (void)isFirstCall;
    if (sBowOutPending && pm64Log()) {
        printf("[pm64] Bow: home again, Mario's side may act (%s)\n",
               sBowOutWaited ? "the menu waited for her" : "nothing was waiting");
        fflush(stdout);
    }
    sBowOutPending = 0;
    return EVT_RETURN_DONE;
}

/* pm64MarioCrouch(on): PM64's outtaSight puts Mario in ANIM_Mario1_Crouch under her (unless he can't move:
 * IsPlayerImmobile) and hidePlayer gives him his idle back once she is home. TTYD's closest pose is the crouch
 * before a spring (M_P_1, holding its crouched last frame: the field's Outta Sight uses it too); off: his stay pose
 * from the table again, only if it was put on here. */
static int sMarioCrouched;

/* out of battle (pm64MovesFrame): Outta Sight's record of Mario let go. A battle that ended with him under her veil
 * (the last foe gone on its own turn) left it set, and the next battle's Outta Sight then skipped noting his own
 * Invisible turns and gave him the stale count back as she let him out. */
static void bowBattleOver(void) {
    sBowHidden = 0;
    sBowOwnInvisible = 0;
    sBowOutPending = 0;
    sMarioCrouched = 0;
}

static USER_FUNC(pm64MarioCrouch) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* mario = wp != NULL ? BattleGetMarioPtr(wp) : NULL;
    BattleUnitPart* part;
    const int on = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (mario == NULL || (part = BtlUnit_GetPartsPtr(mario, BtlUnit_GetBodyPartsId(mario))) == NULL) {
        sMarioCrouched = 0;
        return EVT_RETURN_DONE;
    }
    if (on) {
        if (BtlUnit_CheckStatus(mario, STATUS_SLEEP) || BtlUnit_CheckStatus(mario, STATUS_STOP) ||
            BtlUnit_CheckStatus(mario, STATUS_FREEZE) || BtlUnit_CheckStatus(mario, STATUS_INSTANT_KILL) ||
            mario->currentHp <= 0) {
            return EVT_RETURN_DONE; /* (PM64: an immobile Mario keeps his own pose) */
        }
        if (part->color.a == 0xFF) {
            part->color.a = 0xFE; /* (a pose put on at full alpha draws solid through the fade that follows) */
        }
        BtlUnit_SetAnim(part, "M_P_1");
        sMarioCrouched = 1;
        if (pm64Log()) {
            printf("[pm64] Bow: Mario crouches under her (M_P_1, PM64's Crouch)\n");
            fflush(stdout);
        }
    } else if (sMarioCrouched) {
        sMarioCrouched = 0;
        BtlUnit_SetAnimType(part, BTL_POSE_STAY);
        if (pm64Log()) {
            printf("[pm64] Bow: Mario stands again\n");
            fflush(stdout);
        }
    }
    return EVT_RETURN_DONE;
}

int portPm64BowOutWait(int phase) {
    BattleWork* wp = _battleWorkPointer;
    static int sFrames;
    if (!sBowOutPending) {
        sFrames = 0;
        return 0;
    }
    if (gp == NULL || !gp->inBattle || wp == NULL || sBowRestEvtId < 0 || !evtCheckID(sBowRestEvtId)) {
        sBowOutPending = 0; /* (her watch is gone: nothing to wait for) */
        return 0;
    }
    if (wp->turnCount == sBowRestTurn || phase == BATTLE_PHASE_ENEMY || phase == BATTLE_PHASE_AFTER_ENEMY) {
        return 0; /* (the turn she hid him in: the enemies' turn goes on with him hidden) */
    }
    if (++sFrames > 600) {
        sBowOutPending = 0; /* (never hold a battle up: 10 s at most) */
        if (pm64Log()) {
            printf("[pm64] Bow: Outta Sight's wait gave up\n");
            fflush(stdout);
        }
        return 0;
    }
    if (!sBowOutWaited && pm64Log()) {
        printf("[pm64] Bow: Mario's side waits for Outta Sight to end (turn %d)\n", (int)wp->turnCount);
        fflush(stdout);
    }
    sBowOutWaited = 1;
    return 1;
}

/* pm64BowRestWait(stage, out ok, out unit): stage 0 blocks until the next turn starts, stage 1 until her
 * skipped turn has passed; ok 0 when the battle or she is gone first */
static USER_FUNC(pm64BowRestWait) {
    BattleWork* wp = _battleWorkPointer;
    const BattleUnit* unit;
    const int stage = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (gp == NULL || !gp->inBattle || wp == NULL || sBowRestUnit < 0 ||
        (unit = BattleGetUnitPtr(wp, sBowRestUnit)) == NULL || unit->currentKind != UNIT_VIVIAN ||
        !(unit->attributeFlags & UNIT_ATTR_VEILED)) {
        if (pm64Log()) {
            printf("[pm64] Bow: Outta Sight's rest ended early (battle over or she left)\n");
            fflush(stdout);
        }
        evtSetValue(event, event->args[1], 0);
        sBowRestEvtId = -1;
        sBowOutPending = 0;
        return EVT_RETURN_DONE;
    }
    if (stage == 0 ? wp->turnCount == sBowRestTurn : unit->work[UW_VIVIAN_VEIL_TURNS] >= 2) {
        return EVT_RETURN_BLOCK;
    }
    if (pm64Log()) {
        printf(stage == 0 ? "[pm64] Bow: Outta Sight over (turn %d starts): back out\n"
                          : "[pm64] Bow: her turn skipped (turn %d)\n",
               (int)wp->turnCount);
        fflush(stdout);
    }
    evtSetValue(event, event->args[1], 1);
    evtSetValue(event, event->args[2], sBowRestUnit);
    if (stage == 1) {
        sBowRestEvtId = -1;
    }
    return EVT_RETURN_DONE;
}

/* PM64's hidePlayer: wait 20, then both fade in from 105 (Mario 10 frames later) and she flies home (20) */
static EVT_BEGIN(sBowRestEvt)
    CALL(pm64BowRestWait, 0, LW(0), LW(10))
    IF_INT_EQUAL(LW(0), 0)
        CALL(pm64BowHide, 0)
        CALL(pm64MarioCrouch, 0)
        RETURN
    END_IF
    WAIT_FRAMES(40)
    CALL(evt_snd_sfxon, STRING("SOUND_BOW_APPEAR|SFX_STG4_TELESA_APPEAR1"), 0)
    BEGIN_INLINE_EVENT
        WAIT_FRAMES(20)
        CALL(pm64BowHide, 0)
        CALL(btlevtcmd_SetAlpha, -3, 1, 210) /* (Invisible's half: 105, where PM64's fade starts) */
        WAIT_FRAMES(1)
        CALL(btlevtcmd_SetAlpha, -3, 1, 105)
        SET_VALUE(LW(1), 105)
        LOOP(60)
            ADD(LW(1), 2)
            IF_INT_GREATER(LW(1), 255)
                SET_VALUE(LW(1), 255)
            END_IF
            CALL(btlevtcmd_SetAlpha, -3, 1, LW(1))
            WAIT_FRAMES(1)
        END_LOOP
        CALL(btlevtcmd_SetAlpha, -3, 1, 255)
        CALL(pm64MarioCrouch, 0) /* (PM64's RestorePlayerIdleAnimations; once he is solid again) */
    END_INLINE_EVENT
    BEGIN_INLINE_EVENT
        SET_VALUE(LW(1), 105)
        LOOP(60)
            ADD(LW(1), 2)
            IF_INT_GREATER(LW(1), 255)
                SET_VALUE(LW(1), 255)
            END_IF
            CALL(btlevtcmd_SetAlpha, LW(10), 1, LW(1))
            WAIT_FRAMES(1)
        END_LOOP
        CALL(btlevtcmd_SetAlpha, LW(10), 1, 255)
    END_INLINE_EVENT
    CALL(pm64SetAnim, LW(10), BOW_RUN, -1)
    CALL(btlevtcmd_GetHomePos, LW(10), LW(0), LW(1), LW(2))
    CALL(pm64Fly, LW(10), LW(0), LW(1), LW(2), 40, 0, 1)
    CALL(pm64SetAnim, LW(10), -1, -1)
    CALL(btlevtcmd_ResetFaceDirection, LW(10))
    WAIT_FRAMES(45) /* (he is solid and standing again first) */
    CALL(pm64BowOutDone)
    /* her turn this round is used: veiled until it comes, then plain again */
    CALL(pm64BowRestWait, 1, LW(0), LW(10))
    IF_INT_EQUAL(LW(0), 0)
        RETURN
    END_IF
    CALL(btlevtcmd_OffAttribute, LW(10), UNIT_ATTR_VEILED)
    CALL(btlevtcmd_SetUnitWork, LW(10), UW_VIVIAN_VEIL_TURNS, 0)
    CALL(btlevtcmd_SetAlpha, LW(10), 1, 255)
    RETURN
EVT_END()

/* pm64BowRestStart: the rest's watch, an event of its own (one at a time) */
static USER_FUNC(pm64BowRestStart) {
    EventEntry* e;
    int i;
    (void)isFirstCall;
    if (sBowRestEvtId < 0 || !evtCheckID(sBowRestEvtId)) {
        e = evtEntry(sBowRestEvt, 10, 0);
        sBowRestEvtId = e != NULL ? e->eventId : -1;
    }
    /* (her row over Mario, Walk, outlives the move: the rest's from now, dropped if it ends early) */
    i = forcedSlot(evtUnit(event, BTL_UNIT_SELF), 0);
    if (i >= 0 && sBowRestEvtId >= 0) {
        sForced[i].owner = sBowRestEvtId;
    }
    return EVT_RETURN_DONE;
}

static EVT_BEGIN(sOuttaSightEvt)
    SET_VALUE(LW(3), -3)
    CALL(btlevtcmd_GetBodyId, LW(3), LW(4))
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)
    CALL(evt_btl_camera_set_mode, 0, 7)
    CALL(evt_btl_camera_set_homing_unit, 0, BTL_UNIT_SELF, LW(3))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_set_zoom, 0, 260)
    /* up a little, turning round */
    CALL(pm64SetAnim, BTL_UNIT_SELF, BOW_RUN, -1)
    BEGIN_INLINE_EVENT
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        ADD(LW(1), 5)
        CALL(pm64Fly, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 20, 0, 1)
    END_INLINE_EVENT
    SET_VALUE(LW(0), 0)
    LOOP(20)
        ADD(LW(0), 9)
        CALL(btlevtcmd_SetRotate, BTL_UNIT_SELF, 0, LW(0), 0)
        WAIT_FRAMES(1)
    END_LOOP
    WAIT_FRAMES(20)
    /* over to Mario, in an arc */
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 30)
    ADD(LW(1), 30)
    CALL(pm64Fly, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 40, 30, 1)
    /* turning back and fading as she comes down over him */
    BEGIN_INLINE_EVENT
        SET_VALUE(LW(0), 180)
        LOOP(20)
            SUBTRACT(LW(0), 9)
            CALL(btlevtcmd_SetRotate, BTL_UNIT_SELF, 0, LW(0), 0)
            WAIT_FRAMES(1)
        END_LOOP
    END_INLINE_EVENT
    BEGIN_INLINE_EVENT
        SET_VALUE(LW(0), 255)
        LOOP(60)
            SUBTRACT(LW(0), 2)
            IF_INT_LESS(LW(0), 105)
                SET_VALUE(LW(0), 105)
            END_IF
            CALL(btlevtcmd_SetAlpha, BTL_UNIT_SELF, 1, LW(0))
            WAIT_FRAMES(1)
        END_LOOP
        CALL(btlevtcmd_SetAlpha, BTL_UNIT_SELF, 1, 105)
    END_INLINE_EVENT
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 10)
    ADD(LW(1), 20)
    ADD(LW(2), 5)
    CALL(pm64SetAnim, BTL_UNIT_SELF, BOW_WALK, -1)
    CALL(pm64Fly, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 40, 0, 0)
    CALL(btlevtcmd_SetRotate, BTL_UNIT_SELF, 0, 0, 0)
    /* Mario crouches and fades under her */
    CALL(pm64MarioCrouch, 1)
    CALL(evt_snd_sfxon, STRING("SOUND_BOW_VANISH|SFX_BTL_VIVIAN_SHADOW1_2"), 0)
    SET_VALUE(LW(0), 255)
    LOOP(30)
        SUBTRACT(LW(0), 5)
        CALL(btlevtcmd_SetAlpha, -3, 1, LW(0))
        WAIT_FRAMES(1)
    END_LOOP
    /* (TTYD's Invisible halves him: 210 at half is PM64's 105) */
    CALL(pm64BowHide, 1)
    CALL(pm64BowRestStart)
    CALL(btlevtcmd_SetAlpha, -3, 1, 210)
    CALL(btlevtcmd_OnAttribute, BTL_UNIT_SELF, UNIT_ATTR_VEILED)
    CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, UW_VIVIAN_VEIL_TURNS, 2)
    CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    WAIT_FRAMES(30)
    PM64_CAM_STAGE
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* Spook (PM64 battle_partner_bow spook): she floats forward and up (+40, +10; 20 PM64 frames) and, while the
 * stick is flicked left (the same meter, 87 frames, 100 at the top), conceals herself, shivering harder near
 * the end; then the scare: SpookLoop, fading to 105, swelling by 0.3 to 0.7 a frame for 5 frames by how full
 * the meter was, then throbbing; each enemy may flee (PM64's fear: the meter's % as the chance, through each
 * enemy's own resistance; a full meter a Nice); she shrinks back, opaque again, and flies home. */
static EVT_BEGIN(sSpookEvt)
    PM64_BEGIN(PM64_ALL)
    SET_VALUE(LW(9), 174)
    BOW_AC_FLICK
    CALL(pm64AcMeter, 87, 850) /* (PM64's spook meter) */
    WAIT_FRAMES(20)
    PM64_CAM_SELF
    CALL(evt_btl_camera_set_zoom, 0, 300)
    CALL(pm64SetAnim, BTL_UNIT_SELF, BOW_RUN, -1)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionAdd, BTL_UNIT_SELF, LW(0), 40)
    ADD(LW(1), 10)
    CALL(pm64Fly, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 40, 0, 1)
    WAIT_FRAMES(30)
    BEGIN_INLINE_EVENT
        WAIT_FRAMES(148)
        LOOP(8)
            CALL(btlevtcmd_SetDispOffset, BTL_UNIT_SELF, 1, 0, 0)
            WAIT_FRAMES(2)
            CALL(btlevtcmd_SetDispOffset, BTL_UNIT_SELF, -1, 0, 0)
            WAIT_FRAMES(2)
        END_LOOP
        LOOP(7)
            CALL(btlevtcmd_SetDispOffset, BTL_UNIT_SELF, 2, 0, 0)
            WAIT_FRAMES(2)
            CALL(btlevtcmd_SetDispOffset, BTL_UNIT_SELF, -2, 0, 0)
            WAIT_FRAMES(2)
        END_LOOP
        LOOP(8)
            CALL(btlevtcmd_SetDispOffset, BTL_UNIT_SELF, 3, 0, 0)
            WAIT_FRAMES(2)
            CALL(btlevtcmd_SetDispOffset, BTL_UNIT_SELF, -3, 0, 0)
            WAIT_FRAMES(2)
        END_LOOP
        CALL(btlevtcmd_SetDispOffset, BTL_UNIT_SELF, 0, 0, 0)
    END_INLINE_EVENT
    CALL(btlevtcmd_StartAC, 1)
    CALL(pm64SetAnim, BTL_UNIT_SELF, BOW_CONCEAL, -1)
    /* the camera closes in as she gathers herself (PM64: 20 nearer each tenth of the meter) */
    SET_VALUE(LW(9), 300)
    LOOP(9)
        WAIT_FRAMES(20)
        CALL(evt_btl_camera_set_zoom, 0, LW(9))
        SUBTRACT(LW(9), 15)
    END_LOOP
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_AcGetOutputParam, 1, LW(14))
    CALL(btlevtcmd_StopAC)
    CALL(btlevtcmd_SetDispOffset, BTL_UNIT_SELF, 0, 0, 0)
    /* the scare */
    CALL(pm64SetAnim, BTL_UNIT_SELF, BOW_SPOOK_LOOP, -1)
    CALL(evt_btl_camera_set_zoom, 0, 300)
    CALL(evt_btl_camera_shake_h, 0, 4, 0, 20, 13)
    BEGIN_INLINE_EVENT
        SET_VALUE(LW(0), 255)
        LOOP(30)
            SUBTRACT(LW(0), 5)
            CALL(btlevtcmd_SetAlpha, BTL_UNIT_SELF, 1, LW(0))
            WAIT_FRAMES(1)
        END_LOOP
    END_INLINE_EVENT
    CALL(btlevtcmd_snd_se, BTL_UNIT_SELF, STRING("SOUND_BOW_SPOOK|SFX_ITEM_HORROR1"), EVT_NULLPTR, 0, EVT_NULLPTR)
    /* swelling by how full the meter was: 1 + 5 x 0.3 .. 0.7 */
    SWITCH(LW(14))
        CASE_LESS_OR_EQUAL(20)
        SET_FLOAT_VALUE(LW(13), FLOAT(0.15f))
        CASE_LESS_OR_EQUAL(40)
        SET_FLOAT_VALUE(LW(13), FLOAT(0.2f))
        CASE_LESS_OR_EQUAL(60)
        SET_FLOAT_VALUE(LW(13), FLOAT(0.25f))
        CASE_LESS_OR_EQUAL(80)
        SET_FLOAT_VALUE(LW(13), FLOAT(0.3f))
        CASE_DEFAULT
        SET_FLOAT_VALUE(LW(13), FLOAT(0.35f))
    END_SWITCH
    SET_FLOAT_VALUE(LW(8), FLOAT(1.0f))
    LOOP(10)
        ADD_FLOAT(LW(8), LW(13))
        CALL(btlevtcmd_SetScale, BTL_UNIT_SELF, LW(8), LW(8), LW(8))
        WAIT_FRAMES(1)
    END_LOOP
    SET_FLOAT_VALUE(LW(11), LW(8))
    BEGIN_INLINE_EVENT
        LOOP(5)
            LOOP(6)
                SUBTRACT_FLOAT(LW(11), FLOAT(0.115f))
                CALL(btlevtcmd_SetScale, BTL_UNIT_SELF, LW(11), LW(11), LW(11))
                WAIT_FRAMES(1)
            END_LOOP
            LOOP(6)
                ADD_FLOAT(LW(11), FLOAT(0.115f))
                CALL(btlevtcmd_SetScale, BTL_UNIT_SELF, LW(11), LW(11), LW(11))
                WAIT_FRAMES(1)
            END_LOOP
        END_LOOP
    END_INLINE_EVENT
    /* (bow.c spook: EFFECT_ENERGY_IN_OUT twice on her, 32 up, as she swells) */
    CALL(pm64Fx, 20, BTL_UNIT_SELF, 32)
    WAIT_FRAMES(30)
    /* each enemy: the fear (PM64: the meter's % as the chance) */
    CALL(pm64StatusWeapon, LW(12), 3, LW(14))
    SET_VALUE(LW(15), 0)
    LABEL(10)
    CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
    IF_INT_EQUAL(LW(5), 1)
        IF_INT_GREATER_OR_EQUAL(LW(14), 100)
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
            ADD(LW(15), 1)
        ELSE
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
        END_IF
    ELSE
        PM64_AVOID
    END_IF
    WAIT_FRAMES(10)
    CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
    IF_INT_NOT_EQUAL(LW(3), -1)
        GOTO(10)
    END_IF
    IF_INT_GREATER(LW(15), 0)
        CALL(btlevtcmd_GetResultPrizeLv, BTL_UNIT_NONE, 0, LW(7))
        CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
        ADD(LW(1), 30)
        CALL(btlevtcmd_ACSuccessEffect, LW(7), LW(0), LW(1), LW(2))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(7))
    ELSE
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    PM64_CAM_STAGE
    /* (the Stylish: a press as the scare peaks) */
    PM64_STYLISH_ARM(20, 12)
    WAIT_FRAMES(60)
    PM64_STYLISH_GET
    BEGIN_INLINE_EVENT
        SET_VALUE(LW(0), 105)
        LOOP(30)
            ADD(LW(0), 5)
            CALL(btlevtcmd_SetAlpha, BTL_UNIT_SELF, 1, LW(0))
            WAIT_FRAMES(1)
        END_LOOP
        CALL(btlevtcmd_SetAlpha, BTL_UNIT_SELF, 1, 255)
    END_INLINE_EVENT
    LOOP(10)
        SUBTRACT_FLOAT(LW(8), LW(13))
        CALL(btlevtcmd_SetScale, BTL_UNIT_SELF, LW(8), LW(8), LW(8))
        WAIT_FRAMES(1)
    END_LOOP
    CALL(btlevtcmd_SetScale, BTL_UNIT_SELF, FLOAT(1.0f), FLOAT(1.0f), FLOAT(1.0f))
    CALL(pm64SetAnim, BTL_UNIT_SELF, BOW_RUN, -1)
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(pm64Fly, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 30, 0, 1)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    PM64_END
EVT_END()

/* tests: TTYD_PM64_LOG=1 (as pm64_field_pc.c's) */
static int pm64Log(void) {
    static int sOn = -1;
    if (sOn < 0) {
        const char* v = getenv("TTYD_PM64_LOG");
        sOn = v != NULL && v[0] != '\0' && v[0] != '0';
    }
    return sOn;
}

typedef struct {
    int p;
    BattleWeapon* weapon;
    int move;
    signed char dmg[6];
    unsigned short fx;
    BattleWeapon* base; /* another host move whose script, targets and damage it takes (NULL: its own) */
    unsigned char buff; /* BUFF_*: the port's helping script instead */
    const EvtWord* script; /* the port's own script for it (PM64's choreography), NULL the host's */
    const BattleWeapon* help; /* the TTYD move whose action-command help text fits the script's command */
    unsigned char targets;    /* TARGETS_*: the script's targets, over the weapon's */
    char kept;
    BattleWeapon own;       /* the host's weapon as the game has it */
    BattleWeapon baseOwn;   /* base's, as the game has it */
    BattleWeapon ownWeapon; /* standalone PM64 weapon (never writes host's) */
    char nameKey[24];
    char descKey[24];
} MoveMap;

static MoveMap sMoves[] = {
    /* Headbonk: Headbonk's weapon, the port's leap and bounce (PM64's 1 / 2 / 3 a hit by rank, two hits in time) */
    {PM64_PARTNER_GOOMBARIO, &partyWeapon_ChristineNormalAttack, 0, {1, 1, 2, 2, 3, 3}, FX_JUMP, NULL, BUFF_NONE, sHeadbonkEvt,
     &partyWeapon_ChristineNormalAttack, 0},
    /* Tattle: Tattle's weapon, the port's (PM64's: no action command) */
    {PM64_PARTNER_GOOMBARIO, &partyWeapon_ChristineMonosiri, 1, {0}, 0, NULL, BUFF_NONE, sTattleEvt, &sGoombarioNoHelp, 0},
    /* Multibonk: Multibonk's weapon, the port's bounces (PM64's 3 each) */
    {PM64_PARTNER_GOOMBARIO, &partyWeapon_ChristineRenzokuAttack, 3, {3, 3, 3, 3, 3, 3}, FX_JUMP, NULL, BUFF_NONE,
     sMultibonkEvt, &partyWeapon_ChristineRenzokuAttack, 0},
    {PM64_PARTNER_GOOMBARIO, &partyWeapon_ChristineKiss, 2, {0}, 0, NULL, BUFF_CHARGE_SELF}, /* Charge: Rally Wink */
    /* Shell Toss: Shell Toss's weapon and hold-left command, the port's toss (PM64's damage by rank) */
    {PM64_PARTNER_KOOPER, &partyWeapon_NokotarouKouraAttack, 0, {1, 2, 2, 3, 3, 5}, 0, NULL, BUFF_NONE, sShellTossEvt,
     &partyWeapon_NokotarouKouraAttack, 0},
    /* Power Shell: Power Shell's weapon (every enemy on the ground), Shell Toss's command (PM64's same hammer one) */
    {PM64_PARTNER_KOOPER, &partyWeapon_NokotarouSyubibinKoura, 1, {1, 2, 1, 3, 1, 4}, 0, NULL, BUFF_NONE,
     sPowerShellEvt, &partyWeapon_NokotarouKouraAttack, 0},
    /* Dizzy Shell: Shell Shield's slot on Shell Slam's targets (the enemies on the ground), no damage, the port's
       spin (the meter's dizzy chance: kooperDizzyWeapon) */
    {PM64_PARTNER_KOOPER, &partyWeapon_NokotarouKouraGuard, 2, {0}, FX_DIZZY, &partyWeapon_NokotarouTsuranukiKoura,
     BUFF_NONE, sDizzyShellEvt, &partyWeapon_SandersSuperBombAttack, 0},
    /* Fire Shell: Shell Slam's weapon, the port's (the meter's damage: kooperFireDamage); PM64's push-left meter,
       Shell Slam's tilt-left input and text */
    {PM64_PARTNER_KOOPER, &partyWeapon_NokotarouTsuranukiKoura, 3, {1, 6, 1, 6, 1, 6}, FX_FIRE, NULL, BUFF_NONE,
     sFireShellEvt, &sPm64HelpMashLeft, 0},
    /* (Bobbery's free Bomb as Bombette's free Body Slam, not her 3 FP Bomb: she had no free move) */
    /* Body Slam: Bomb's weapon, the port's ram (PM64's damage by rank) */
    {PM64_PARTNER_BOMBETTE, &partyWeapon_SandersNormalAttack, 0, {1, 2, 2, 3, 3, 5}, FX_CONTACT, NULL, BUFF_NONE, sBodySlamEvt},
    /* Bomb: Bomb Squad's slot on Bobbery's Bomb's targets (one enemy), the port's run and blast (the meter's
       damage: pm64BombDamage) */
    {PM64_PARTNER_BOMBETTE, &partyWeapon_SandersTimeBombSet, 1, {1, 5, 1, 6, 1, 7}, FX_BLAST | FX_NO_CONTACT, &partyWeapon_SandersNormalAttack,
     BUFF_NONE, sBombEvt, &partyWeapon_SandersSuperBombAttack, 0},
    /* Power Bomb: Hold Fast's slot on Bob-ombast's targets (the enemies on the ground), the port's */
    {PM64_PARTNER_BOMBETTE, &partyWeapon_SandersCounterSet, 2, {1, 6, 1, 6, 1, 7}, FX_GROUND | FX_BLAST | FX_NO_CONTACT,
     &partyWeapon_SandersSuperBombAttack, BUFF_NONE, sPowerBombEvt, &partyWeapon_SandersSuperBombAttack, 0},
    /* Mega Bomb: Bob-ombast's, the port's */
    {PM64_PARTNER_BOMBETTE, &partyWeapon_SandersSuperBombAttack, 3, {1, 7, 1, 7, 1, 7}, FX_BLAST | FX_NO_CONTACT, NULL, BUFF_NONE, sMegaBombEvt, &partyWeapon_SandersSuperBombAttack, 0},
    /* Sky Dive: Ground Pound's weapon, the port's swoop onto one enemy (PM64's damage by rank) */
    {PM64_PARTNER_PARAKARRY, &partyWeapon_YoshiNormalAttack, 0, {1, 2, 2, 3, 4, 5}, 0, NULL, BUFF_NONE, sSkyDiveEvt, &partyWeapon_ChristineNormalAttack, 0},
    /* Air Lift: Gulp's slot on Gale Force's weapon at one enemy (no damage; carried off), the port's lift */
    {PM64_PARTNER_PARAKARRY, &partyWeapon_YoshiNomikomi_Shot, 2, {0}, FX_SINGLE, &partyWeapon_ClaudaBreathAttack,
     BUFF_NONE, sAirLiftEvt, &partyWeapon_SandersSuperBombAttack, 0},
    /* Shell Shot: Mini-Egg's weapon, the port's winged shell into one enemy */
    {PM64_PARTNER_PARAKARRY, &partyWeapon_YoshiEggAttack_Minimini, 1, {0, 5, 0, 6, 0, 7}, 0, NULL, BUFF_NONE, sShellShotEvt, &partyWeapon_NokotarouKouraAttack, TARGETS_ANY_ONE},
    /* Air Raid: Stampede's weapon, the port's zoom over every enemy; PM64's push-left meter, Shell Slam's tilt-left
       input and text */
    {PM64_PARTNER_PARAKARRY, &partyWeapon_YoshiCallGuard, 3, {2, 6, 2, 6, 2, 6}, FX_NO_CONTACT, NULL, BUFF_NONE, sAirRaidEvt, &sPm64HelpMashLeft, TARGETS_ALL},
    /* Lakilester on Flurrie (her four slots, the ranks they open at as Yoshi's were: Body Slam and Gale Force
       first, Lip Lock at Super, Dodgy Fog at Ultra) */
    /* Spiny Flip: Body Slam's slot on Ground Pound's weapon (one enemy, a throw: no contact), the port's aimed throw
       from where he floats (PM64's damage by rank, only on a hit aim); Body Slam's sight */
    {PM64_PARTNER_LAKILESTER, &partyWeapon_ClaudaNormalAttack, 0, {0, 3, 0, 4, 0, 5}, FX_NO_CONTACT, &partyWeapon_YoshiNormalAttack,
     BUFF_NONE, sSpinyFlipEvt, &partyWeapon_ClaudaNormalAttack, TARGETS_NO_CEILING},
    /* Hurricane: Gale Force's weapon (no damage; blown away), the port's breath; Smooch's A-and-B gauge */
    {PM64_PARTNER_LAKILESTER, &partyWeapon_ClaudaBreathAttack, 3, {0}, FX_NO_CONTACT, NULL, BUFF_NONE, sHurricaneEvt,
     &partyWeapon_ChuchurinaKiss, 0},
    /* Spiny Surge: Lip Lock's slot on Mini-Egg's weapon (thrown: no contact, nothing drained), the port's tosses then
       every enemy (the meter's damage by rank: lakilesterSurgeDamage); Shell Slam's let-go-of-left gauge */
    {PM64_PARTNER_LAKILESTER, &partyWeapon_ClaudaPredationAttack, 1, {1, 2, 2, 3, 3, 4}, FX_NO_CONTACT,
     &partyWeapon_YoshiEggAttack_Minimini, BUFF_NONE, sSpinySurgeEvt, &partyWeapon_NokotarouTsuranukiKoura, TARGETS_ALL},
    /* Cloud Nine: Dodgy Fog's slot, Mario Dodgy for PM64's turns (1 plus the lights caught); the port's ride, PM64's
       three-chances command as Mini-Egg's three lights and text */
    {PM64_PARTNER_LAKILESTER, &partyWeapon_ClaudaKumogakureAttack, 2, {0}, 0, NULL, BUFF_DODGY_MARIO, sCloudNineEvt,
     &sPm64HelpLights, 0},
    /* Electro Dash: Love Slap's weapons, PM64's dash and charge on a hold-A command (one hit) */
    {PM64_PARTNER_WATT, &partyWeapon_ChuchurinaNormalAttackLeft, 0, {1, 3, 1, 4, 1, 5}, FX_SHOCK, NULL, BUFF_NONE, sElectroDashEvt, &sWattHelpHoldA, 0},
    {PM64_PARTNER_WATT, &partyWeapon_ChuchurinaNormalAttackRight, 0, {1, 3, 1, 4, 1, 5}, FX_SHOCK, NULL, BUFF_NONE, sElectroDashEvt, &sWattHelpHoldA, 0},
    {PM64_PARTNER_WATT, &partyWeapon_ChuchurinaNormalAttackLeftLast, 0, {1, 3, 1, 4, 1, 5}, FX_SHOCK, NULL, BUFF_NONE,
     sElectroDashEvt, &sWattHelpHoldA, 0},
    {PM64_PARTNER_WATT, &partyWeapon_ChuchurinaNormalAttackRightLast, 0, {1, 3, 1, 4, 1, 5}, FX_SHOCK, NULL, BUFF_NONE,
     sElectroDashEvt, &sWattHelpHoldA, 0},
    /* Power Shock: Kiss Thief on Tease's weapon, at one enemy; Mega Shock: Tease, at all; PM64's charge and
       discharge on a mash gauge, its fill the paralysis chance (Power Shock's mashes A, as PM64's; Mega Shock's
       A and B by turns, Smooch's, for PM64's A and B together) */
    {PM64_PARTNER_WATT, &partyWeapon_ChuchurinaItemSteal, 1, {0}, FX_SHOCK | FX_PARALYZE | FX_SINGLE | FX_NO_CONTACT,
     &partyWeapon_ChuchurinaMadowaseAttack, BUFF_NONE, sPowerShockEvt, &sWattHelpMash, 0},
    {PM64_PARTNER_WATT, &partyWeapon_ChuchurinaMadowaseAttack, 3, {0}, FX_SHOCK | FX_PARALYZE | FX_NO_CONTACT, NULL, BUFF_NONE, sMegaShockEvt,
     &sPm64HelpAB, 0},
    /* Turbo Charge: Smooch, at Mario; PM64's whirl round him on a three-lights command, attack +1 for PM64's turns (1
       plus the lights caught) */
    {PM64_PARTNER_WATT, &partyWeapon_ChuchurinaKiss, 2, {0}, 0, NULL, BUFF_ATK_MARIO, sTurboChargeEvt, &sPm64HelpLights, 0},
    /* Belly Flop: Shade Fist's weapon, the port's leap and flop */
    {PM64_PARTNER_SUSHIE, &partyWeapon_VivianNormalAttack, 0, {1, 3, 2, 4, 3, 5}, FX_JUMP, NULL, BUFF_NONE, sBellyFlopEvt, &partyWeapon_NokotarouKouraAttack, 0},
    /* Squirt: Infatuate's slot on Shade Fist's weapon (one enemy), the port's jet of water; PM64's hold-and-tap meter on
       Tease's gauge and text, its bands' damage (sushie.c N(GetSquirtDamage): 3 up to 5 / 6 / 7 by rank:
       sushieSquirtDamage) */
    {PM64_PARTNER_SUSHIE, &partyWeapon_VivianCharmKissAttack, 1, {3, 5, 3, 6, 3, 7}, FX_WATER | FX_NO_CONTACT, &partyWeapon_VivianNormalAttack, BUFF_NONE,
     sSquirtEvt, &sPm64HelpFill, 0},
    /* Water Block: Veil's slot, the defense-up buff on Mario for PM64's turns (1 plus the lights caught), the port's
       script; PM64's three-chances command as Mini-Egg's three lights and its text ("Press A when (light) lights
       up!"). Once Mario's jump's timed A on Hold Fast's text, which named a light that never showed (playtest) */
    {PM64_PARTNER_SUSHIE, &partyWeapon_VivianShadowGuard, 2, {0}, 0, NULL, BUFF_DEF_MARIO, sWaterBlockEvt,
     &sPm64HelpLights, 0},
    /* Tidal Wave: Fiery Jinx's weapon and command, the port's wave; damage the buttons pressed (the script's
       pm64GaugeDamage, PM64's N(EVS_Move_TidalWave) quality) */
    {PM64_PARTNER_SUSHIE, &partyWeapon_VivianMagicalPowder, 3, {1, 1, 1, 1, 1, 1}, FX_WATER | FX_NO_CONTACT, NULL, BUFF_NONE, sTidalWaveEvt},
    /* Bow's (wearBow): Smack on Shade Fist (1 a slap at every rank: PM64's Smack 1-3), Outta Sight on Veil,
       Spook on Fiery Jinx, Fan Smack on Infatuate, on Shade Fist's weapon (one enemy; 2 a slap) */
    {PM64_PARTNER_BOW, &partyWeapon_VivianNormalAttack, 0, {1, 1, 1, 1, 1, 1}, FX_CONTACT, NULL, BUFF_NONE, sSmackEvt},
    {PM64_PARTNER_BOW, &partyWeapon_VivianShadowGuard, 1, {0}, 0, NULL, BUFF_NONE, sOuttaSightEvt},
    {PM64_PARTNER_BOW, &partyWeapon_VivianMagicalPowder, 2, {0}, 0, NULL, BUFF_NONE, sSpookEvt},
    {PM64_PARTNER_BOW, &partyWeapon_VivianCharmKissAttack, 3, {2, 2, 2, 2, 2, 2}, 0, &partyWeapon_VivianNormalAttack,
     BUFF_NONE, sSmackEvt},
};
#define MOVES (int)(sizeof(sMoves) / sizeof(sMoves[0]))

/* whether w is the PM64 move in host weapon's slot: the host's weapon itself, or a move's own copy of it
 * (ownWeapon: a battle's weapon is the copy, never the host's) */
static int pm64WeaponIs(const BattleWeapon* w, const BattleWeapon* host) {
    int i;
    if (w == NULL || host == NULL) {
        return 0;
    }
    if (w == host) {
        return 1;
    }
    for (i = 0; i < MOVES; i++) {
        if (&sMoves[i].ownWeapon == w) {
            return sMoves[i].weapon == host;
        }
    }
    return 0;
}

/* the rank (0-2) of the PM64 partner whose move weapon w is now */
static int weaponRank(const BattleWeapon* w) {
    int i;
    for (i = 0; i < MOVES; i++) {
        if (&sMoves[i].ownWeapon == w ||
            (sMoves[i].weapon == w && portPm64PartnerOn(kWho[sMoves[i].p].host) == sMoves[i].p)) {
            return portMemberRank(portMemberOfPm64(sMoves[i].p));
        }
    }
    return 0;
}

/* PM64's message ids for move k of partner p: its name, its battle
 * description, and the full one the move table is found by */
static uint32_t moveName(int p, int k) {
    return PM64_MSG(0x2B, kWho[p].order * 4 + k);
}

static uint32_t moveShort(int p, int k) {
    return PM64_MSG(0x28, kWho[p].order * 13 + 2 + k);
}

static uint32_t moveFull(int p, int k) {
    return PM64_MSG(0x28, kWho[p].order * 13 + (k == 0 ? 7 : 9 + k));
}

int portPm64MoveText(int which, char* name, size_t nameSize, char* desc, size_t descSize) {
    const MoveMap* m;
    const int lang = portPm64TextLanguage();
    if (which < 0 || which >= MOVES || lang < 0) {
        return 0; /* (the ROM's text not in the game's language: the game's own names stay) */
    }
    m = &sMoves[which];
    if (name != NULL && portPm64MessageText(moveName(m->p, m->move), lang, name, nameSize) <= 0) {
        return 0;
    }
    if (desc != NULL && portPm64MessageText(moveShort(m->p, m->move), lang, desc, descSize) <= 0) {
        desc[0] = '\0';
    }
    return 1;
}

/* the Party tab's help for host: the PM64 partner out on it, his partner menu description
 * (PartnerDesc_<name>_Pause: the seventh of his move set's 13 messages), laid out as the game's help text */
const char* portPm64PartyHelp(int host) {
    return portPm64PartyHelpFor(portPm64PartnerOn(host));
}

#ifdef PORT_MODS
/* each partner's Party tab description as laid out last (UTF-8; the JP ROM's Shift-JIS), for the battle's own */
static char sPartyDesc[PM64_PARTNER_COUNT][800];
#endif

/* (the partner's own: the Party tab's page of a partner browsed, worn or not) */
const char* portPm64PartyHelpFor(int p) {
#ifdef PORT_MODS
    /* (one tag each: the help window takes a new text by its tag, and Yoshi's place has two of them) */
    static const char* const kTag[PM64_PARTNER_COUNT] = {
        "", "pc_pm64_party_help1", "pc_pm64_party_help2", "pc_pm64_party_help3", "pc_pm64_party_help4",
        "pc_pm64_party_help5", "pc_pm64_party_help6", "pc_pm64_party_help7", "pc_pm64_party_help8"};
    static unsigned sGen[PM64_PARTNER_COUNT];
    static char sHave[PM64_PARTNER_COUNT];
    char raw[768];
    char* const text = sPartyDesc[p > 0 && p < PM64_PARTNER_COUNT ? p : 0]; /* (kept: portPm64BattleHelpFor) */
    const int lang = portPm64TextLanguage();
    unsigned gen;
    int i, n;
    size_t o = 0;
    if (p <= 0 || p >= PM64_PARTNER_COUNT || lang < 0) {
        return NULL;
    }
    gen = (portPm64Generation() + 1) * 8u + (unsigned)lang;
    if (gen != sGen[p]) {
        sGen[p] = gen;
        sHave[p] = 0;
        text[0] = '\0';
        /* "Press <C-Down> to ...": PM64's field ability button as TTYD's, X ({X}: the game's icon, as the button
           prompts draw it). Read at its glyph: the gap it left ("Press  to") missed Bombette's "Press <C-Down>."
           and Parakarry's "press<line> <C-Down> again", which showed no button */
        n = portPm64MessageTextButton(PM64_MSG(0x28, kWho[p].order * 13 + 6), lang, raw, sizeof(raw), "{X}");
        if (n > 0) {
            const int sjis = portPm64TextSjis();
            /* (PM64's line breaks are its own box's: one text, laid out in the game's lines and pages; a word
               broken at its hyphen joined again. A Japanese ROM's Shift-JIS keeps its own lines: the layout
               reads UTF-8 letters) */
            for (i = 0; i < n && o + 6 < sizeof(sPartyDesc[0]); i++) {
                if (raw[i] == '\n' && sjis) {
                    text[o++] = '\n';
                } else if (raw[i] == '\n') {
                    if (o > 0 && text[o - 1] != ' ' && text[o - 1] != '-') {
                        text[o++] = ' ';
                    }
                } else {
                    text[o++] = raw[i];
                }
            }
            while (o > 0 && text[o - 1] == ' ') {
                o--;
            }
            text[o] = '\0';
            portModsSetMessage(kTag[p], sjis ? text : portGameLayout(text, 30, 0));
            sHave[p] = 1;
        }
        if (pm64Log()) {
            printf("[pm64] Party tab: %s's description: %s\n", kWho[p].english, sHave[p] ? text : "(none in the ROM)");
            fflush(stdout);
        }
    }
    return sHave[p] ? kTag[p] : NULL;
#else
    (void)p;
    return NULL;
#endif
}


/* the battle Change Partner list's help for a PM64 partner (its two-line box): the first sentence of its Party tab
 * description (the whole one ran a third line under the box), a message tag; NULL: none */
const char* portPm64BattleHelpFor(int p) {
#ifdef PORT_MODS
    static const char* const kTag[PM64_PARTNER_COUNT] = {
        "", "pc_pm64_battle_help1", "pc_pm64_battle_help2", "pc_pm64_battle_help3", "pc_pm64_battle_help4",
        "pc_pm64_battle_help5", "pc_pm64_battle_help6", "pc_pm64_battle_help7", "pc_pm64_battle_help8"};
    char one[400];
    if (p <= 0 || p >= PM64_PARTNER_COUNT || portPm64PartyHelpFor(p) == NULL) {
        return NULL;
    }
    portHelpFirstSentence(sPartyDesc[p], one, sizeof(one));
    portModsSetMessage(kTag[p], portPm64TextSjis() ? one : portGameLayout(one, 30, 0));
    return kTag[p];
#else
    (void)p;
    return NULL;
#endif
}
int portPm64MoveCountMapped(void) {
    return MOVES;
}

/* the move's weapon's message tags, and whether it's the PM64 partner's now */
const char* portPm64MoveTag(int which, int description) {
    if (which < 0 || which >= MOVES) {
        return NULL;
    }
    if (description) {
        return sMoves[which].descKey[0] != '\0' ? sMoves[which].descKey : sMoves[which].weapon->description;
    }
    return sMoves[which].nameKey[0] != '\0' ? sMoves[which].nameKey : sMoves[which].weapon->name;
}

int portPm64MoveWorn(int which) {
    return which >= 0 && which < MOVES && portPm64PartnerOn(kWho[sMoves[which].p].host) == sMoves[which].p;
}

/* Bow's moves beyond the script (wear, last): Smack's and Fan Smack's slaps plain (Shade Fist burns; PM64's
 * no contact for the fan), the stick-flick help text (Shell Slam's); Outta Sight at Mario, nothing
 * dealt (the script hides him); Spook a fright (the chance set from the meter), no damage */
static const char* helpOf(const BattleWeapon* h);
static void wearBow(const MoveMap* m, BattleWeapon* w) {
    if (m->p != PM64_PARTNER_BOW) {
        return;
    }
    if (m->script == sSmackEvt) {
        w->element = ELEMENT_NORMAL;
        w->burnChance = 0;
        w->burnTime = 0;
        w->acHelpMsg = helpOf(&partyWeapon_NokotarouTsuranukiKoura); /* (Shell Slam's stick flicks) */
        /* (the borrowed-weapon strip: PM64's Smack is a plain slap that a spiky top or front doesn't prick,
           a fiery one still burns; Fan Smack doesn't touch at all: nothing pricks or burns her) */
        w->counterResistFlags = m->weapon == &partyWeapon_VivianCharmKissAttack
                                    ? COUNTER_RESIST_TOP_SPIKY | COUNTER_RESIST_PREEMPTIVE_SPIKY |
                                          COUNTER_RESIST_FRONT_SPIKY | COUNTER_RESIST_FIERY | COUNTER_RESIST_ICY |
                                          COUNTER_RESIST_POISON | COUNTER_RESIST_EXPLOSIVE
                                    : COUNTER_RESIST_TOP_SPIKY | COUNTER_RESIST_FRONT_SPIKY;
        w->special &= ~(SPECIAL_SHATTERS_FREEZE | SPECIAL_FLIPS_BOMB_FLIPPABLE | SPECIAL_GROUNDS_WINGED |
                        SPECIAL_FLIPS_SHELLED);
    } else if (m->script == sOuttaSightEvt) {
        w->hpDamageFn = NULL;
        w->fpDamageFn = NULL;
        memset(&w->sleepChance, 0, (size_t)((char*)w->pad_AE - (char*)&w->sleepChance));
        w->special = SPECIAL_ALWAYS_HITS | SPECIAL_IGNORE_STATUS_VULNERABILITY | SPECIAL_UNGUARDABLE;
        w->counterResistFlags = COUNTER_RESIST_ALL;
        w->acHelpMsg = NULL;
    } else if (m->script == sSpookEvt) {
        w->hpDamageFn = NULL;
        w->fpDamageFn = NULL;
        memset(&w->sleepChance, 0, (size_t)((char*)w->pad_AE - (char*)&w->sleepChance));
        w->frightChance = 100;
        w->element = ELEMENT_NORMAL;
        w->damagePattern = 0;
        w->special = SPECIAL_USABLE_IF_CONFUSED | SPECIAL_UNGUARDABLE;
        w->counterResistFlags = COUNTER_RESIST_ALL;
        w->acHelpMsg = helpOf(&partyWeapon_NokotarouTsuranukiKoura); /* (Shell Slam's stick flicks) */
    }
}

/* the TTYD move h's action-command help text as the game has it (h may be a mapped weapon, worn now: its own) */
static const char* helpOf(const BattleWeapon* h) {
    int i;
    for (i = 0; i < MOVES; i++) {
        if (sMoves[i].weapon == h && sMoves[i].kept) {
            return sMoves[i].own.acHelpMsg;
        }
    }
    return h->acHelpMsg;
}

/* A PM64 move's own weapon: copied from the host's once, then given PM64's FP cost, damage and effects. */
static void wear(MoveMap* m) {
    BattleWeapon* w = &m->ownWeapon;
    const char* help = m->help != NULL ? helpOf(m->help) : NULL;
    Pm64Move pm;
    int i;
    *w = m->own;
    if (m->base != NULL) {
        const char* name = w->name;
        const char* desc = w->description;
        const u16 icon = w->icon;
        *w = m->baseOwn;
        w->name = name;
        w->description = desc;
        w->icon = icon;
    }
    if (m->nameKey[0] != '\0' && portPm64TextLanguage() >= 0) {
        w->name = m->nameKey;
        w->description = m->descKey;
    }
    {
        /* tests: TTYD_PM64_ACCURACY=<0-100> every PM64 attack that accurate (a fogged stage's or a dizzy
           partner's misses, on demand) */
        static int sAcc = -2;
        if (sAcc == -2) {
            const char* v = getenv("TTYD_PM64_ACCURACY");
            sAcc = v != NULL && v[0] != '\0' ? atoi(v) : -1;
        }
        if (sAcc >= 0 && m->buff == BUFF_NONE) {
            w->baseAccuracy = (u8)(sAcc > 100 ? 100 : sAcc);
        }
    }
    if (m->buff != BUFF_NONE) {
        const int rank = portMemberRank(portMemberOfPm64(m->p));
        w->attackEvtScript = m->buff == BUFF_CHARGE_SELF ? sChargeEvt
                             : m->buff == BUFF_ATK_MARIO ? sTurboChargeEvt
                             : m->buff == BUFF_DEF_MARIO ? sWaterBlockEvt
                                                         : sCloudNineEvt;
        w->hpDamageFn = NULL;
        w->fpDamageFn = NULL;
        memset(&w->sleepChance, 0, (size_t)((char*)w->pad_AE - (char*)&w->sleepChance));
        w->special = SPECIAL_ALWAYS_HITS | SPECIAL_IGNORE_STATUS_VULNERABILITY | SPECIAL_UNGUARDABLE;
        w->counterResistFlags = COUNTER_RESIST_ALL;
        w->targetPropertyFlags = TARGET_PROP_START_OWN_SIDE;
        w->targetWeightFlags = 0;
        w->acHelpMsg = NULL;
        w->targetClassFlags = TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT |
                              TARGET_CLASS_NO_OPPOSING_ALLIANCE | TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_SINGLE;
        if (m->buff == BUFF_CHARGE_SELF) {
            w->targetClassFlags |= TARGET_CLASS_ONLY_SELF;
            w->chargeStrength = rank >= 2 ? 3 : 2;
        } else {
            w->targetClassFlags |= TARGET_CLASS_ONLY_MARIO | TARGET_CLASS_NO_SELF;
            if (m->buff == BUFF_ATK_MARIO) {
                w->atkChangeChance = 100;
                w->atkChangeTime = 3;
                w->atkChangeStrength = 1;
            } else if (m->buff == BUFF_DEF_MARIO) {
                w->defChangeChance = 100;
                w->defChangeTime = 3;
                w->defChangeStrength = 1;
            } else {
                w->dodgyChance = 100;
                w->dodgyTime = 3;
            }
        }
    }
    if (m->script != NULL && m->buff == BUFF_NONE) {
        /* PM64's move has only what its row says (fx, damage, the script's own copies): nothing of the borrowed
           TTYD weapon's statuses (Mini-Egg's Tiny, Ground Pound's, Fiery Jinx's burn...), element, defense piercing,
           flipping, grounding, diminishing or always-hitting is kept; the fx flags below put back PM64's own */
        memset(&w->sleepChance, 0, (size_t)((char*)w->pad_AE - (char*)&w->sleepChance));
        w->element = ELEMENT_NORMAL;
        w->special &= SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE | SPECIAL_ATTACK_FX |
                      SPECIAL_USABLE_IF_CONFUSED | SPECIAL_UNGUARDABLE;
        /* nor Love Slap's slap reactions (Electro Dash's hosts): btldefaultevt_Damage returns from patterns 21 and
           22 before its KO check (Love Slap's own last slap, 23 / 24, knocks out), so a foe Electro Dash took to
           0 HP stayed standing (playtest 1: Dull Bones at 0 HP still attacking); PM64's is a plain hurt */
        if (w->damagePattern >= 21 && w->damagePattern <= 24) {
            w->damagePattern = 0;
        }
    }
    if (m->script != NULL) {
        /* the port's choreography; Shell Toss's hold-and-release command and its help text */
        w->attackEvtScript = (EvtWord*)m->script;
        /* the command's help text: the TTYD move whose command kind the script sets up (its row's help) */
        if (m->help != NULL) {
            w->acHelpMsg = help;
        }
        if (m->targets == TARGETS_ALL) {
            w->targetClassFlags = (w->targetClassFlags & ~TARGET_CLASS_SINGLE) | TARGET_CLASS_MULTIPLE;
        } else if (m->targets == TARGETS_ANY_ONE) {
            /* (any one enemy: in the air or on the ceiling too) */
            w->targetClassFlags = (w->targetClassFlags & ~TARGET_CLASS_MULTIPLE) | TARGET_CLASS_SINGLE;
            w->targetPropertyFlags &= ~(TARGET_PROP_NO_CEILING | TARGET_PROP_NO_FLOATING);
        } else if (m->targets == TARGETS_NO_CEILING) {
            w->targetPropertyFlags |= TARGET_PROP_NO_CEILING;
        }
        if (m->dmg[1] != 0) {
            w->hpDamageFn = weaponGetPowerFromPartyAttackLv;
        }
    }
    if (m->fx & FX_SINGLE) {
        w->targetClassFlags = (w->targetClassFlags & ~TARGET_CLASS_MULTIPLE) | TARGET_CLASS_SINGLE;
    }
    if (m->fx & FX_GROUND) {
        w->targetPropertyFlags |= TARGET_PROP_NO_FLOATING | TARGET_PROP_NO_CEILING;
    }
    if (m->fx & FX_FIRE) {
        w->element = ELEMENT_FIRE;
        w->burnChance = 0;
        w->burnTime = 0;
    }
    if (m->fx & FX_DIZZY) {
        w->hpDamageFn = NULL;
        w->fpDamageFn = NULL;
        w->dizzyChance = 100;
        w->dizzyTime = 2;
    }
    if (portPm64MoveByDesc(moveFull(m->p, m->move), &pm) >= 0) {
        w->baseFpCost = (s8)pm.costFP;
    }
    if (m->dmg[1] != 0 && w->hpDamageFn == weaponGetPowerFromPartyAttackLv) {
        for (i = 0; i < 6; i++) {
            w->hpDamageWork[i] = (u32)m->dmg[i];
        }
    }
    if (m->fx & FX_SHOCK) {
        w->element = ELEMENT_ELECTRIC;
        w->special |= SPECIAL_PIERCES_DEFENSE;
        /* PM64 (dmg_partner.c): a shock attack never takes an electrified target's contact shock */
        w->counterResistFlags |= COUNTER_RESIST_ELECTRIC;
        /* (Electro Dash: a spiky top or front doesn't prick Watt either: PM64's suppressed events) */
        w->counterResistFlags |= COUNTER_RESIST_TOP_SPIKY | COUNTER_RESIST_FRONT_SPIKY;
    }
    if (m->fx & FX_CONTACT) {
        w->element = ELEMENT_NORMAL;
        w->special &= ~(SPECIAL_SHATTERS_FREEZE | SPECIAL_FLIPS_BOMB_FLIPPABLE | SPECIAL_GROUNDS_WINGED);
        w->counterResistFlags = COUNTER_RESIST_TOP_SPIKY;
    }
    if (m->fx & FX_JUMP) {
        w->special |= SPECIAL_FLIPS_SHELLED | SPECIAL_GROUNDS_WINGED;
        /* PM64's jumps take a spiky top, not a spiky front (SUPPRESS_EVENT_SPIKY_FRONT): TTYD's own jumps'
           (Goombella's Headbonk); Belly Flop's borrowed Shade Fist had it the other way round */
        w->counterResistFlags = COUNTER_RESIST_PREEMPTIVE_SPIKY | COUNTER_RESIST_FRONT_SPIKY;
    }
    if (m->fx & FX_BLAST) {
        w->element = ELEMENT_EXPLOSION;
        w->special |= SPECIAL_FLIPS_BOMB_FLIPPABLE;
    }
    if (m->fx & FX_WATER) {
        w->element = ELEMENT_NORMAL;
        w->burnChance = 0;
        w->burnTime = 0;
    }
    if (m->fx & FX_NO_CONTACT) {
        w->counterResistFlags = COUNTER_RESIST_ALL;
    }
    if (m->fx & FX_PARALYZE) {
        w->stopChance = w->dizzyChance;
        w->stopTime = 3;
        w->dizzyChance = 0;
        w->dizzyTime = 0;
    }
    wearBow(m, w);
    if (sHeldDmg.w == w) {
        /* (the meter's damage this use, kept over the per-frame re-wear until the move ends) */
        for (i = 0; i < 6; i++) {
            w->hpDamageWork[i] = sHeldDmg.v[i];
        }
    }
}

/* Tests and the battle animation survey (TTYD_PM64_SPRITE_DUMP=<folder>): each partner's field and battle
 * sprite, every animation as a row of 10 pictures 6 frames apart, and Mario's own Mario1 (the look's: its spins,
 * the Spin Dash's) as rows of 20 pictures 2 frames apart, a frame of PM64's 30 a second each (parts at their
 * places, unrotated, facing left as PM64 draws them), written once the ROM is linked as
 * <folder>/<name>_<field|battle|player>.pam (PAM, RGBA; tools turn it into a PNG). Nothing of it is kept in the
 * game. */
static void sheetDump(const Pm64Sprite* s, const char* path, int cols, int step) {
    enum { CELL = 112 };
    static Pm64Anim a;
    static uint8_t pixels[192 * 192 * 4];
    const int anims = s != NULL ? portPm64SpriteAnimCount(s) : 0;
    const int w = CELL * cols, h = CELL * (anims > 0 ? anims : 1);
    uint8_t* sheet;
    FILE* f;
    int an, col, i;
    if (anims <= 0 || (sheet = (uint8_t*)calloc((size_t)w * h, 4)) == NULL) {
        return;
    }
    for (an = 0; an < anims; an++) {
        portPm64AnimStart(&a, s, an);
        for (col = 0; col < cols; col++) {
            for (i = 0; i < a.count; i++) {
                int rw, rh, x, y, left, top;
                if (a.part[i].raster < 0 || !portPm64SpriteRaster(s, a.part[i].raster, &rw, &rh, NULL) || rw <= 0 ||
                    rh <= 0 || rw * rh > 192 * 192 || !portPm64SpriteRGBA(s, a.part[i].raster, a.part[i].palette, pixels)) {
                    continue;
                }
                left = col * CELL + CELL / 2 + (int)floorf(a.part[i].x) - rw / 2;
                top = an * CELL + CELL - 8 - ((int)floorf(a.part[i].y) + rh);
                for (y = 0; y < rh; y++) {
                    for (x = 0; x < rw; x++) {
                        const uint8_t* px = pixels + ((size_t)y * rw + x) * 4;
                        if (px[3] != 0 && left + x >= col * CELL && left + x < (col + 1) * CELL && top + y >= an * CELL &&
                            top + y < (an + 1) * CELL) {
                            memcpy(sheet + ((size_t)(top + y) * w + left + x) * 4, px, 4);
                        }
                    }
                }
            }
            portPm64AnimStep(&a, (float)step);
        }
    }
    if ((f = portFopen(path, "wb")) != NULL) {
        fprintf(f, "P7\nWIDTH %d\nHEIGHT %d\nDEPTH 4\nMAXVAL 255\nTUPLTYPE RGB_ALPHA\nENDHDR\n", w, h);
        fwrite(sheet, 4, (size_t)w * h, f);
        fclose(f);
        printf("[pm64] sprite dump: %s, %d animations\n", path, anims);
    }
    free(sheet);
}

static void spriteDump(void) {
    static int sDone;
    const char* dir = getenv("TTYD_PM64_SPRITE_DUMP");
    char path[512];
    int p, battle;
    if (sDone || dir == NULL || dir[0] == '\0' || portPm64Linked() == PM64_NONE) {
        return;
    }
    sDone = 1;
    for (p = 1; p < PM64_PARTNER_COUNT; p++) {
        for (battle = 0; battle < 2; battle++) {
            snprintf(path, sizeof(path), "%s/%s_%s.pam", dir, kWho[p].english, battle ? "battle" : "field");
            sheetDump(portPm64NpcSprite(kWho[p].sprite + (battle ? 8 : 0)), path, 10, 6);
        }
    }
    snprintf(path, sizeof(path), "%s/Mario1_player.pam", dir);
    sheetDump(portPm64PlayerSprite(PM64_PLAYER_MARIO1), path, 20, 2);
    /* (the rest of Mario's player sprites the look draws from, rows of 10 pictures 6 frames apart: MarioB1 .. W3) */
    for (p = PM64_PLAYER_MARIO1 + 1; p <= PM64_PLAYER_MARIOW3; p++) {
        static const char* const kNames[] = {"Mario1_back", "MarioB1", "MarioB2", "MarioB3", "MarioW1", "MarioW1_back",
                                             "MarioW2", "MarioW3"};
        snprintf(path, sizeof(path), "%s/%s_player.pam", dir, kNames[p - PM64_PLAYER_MARIO1 - 1]);
        sheetDump(portPm64PlayerSprite(p), path, 10, 6);
    }
    fflush(stdout);
}

/* Kooper's Fire Shell and Dizzy Shell (PM64), drawn on the host's Shell Slam: flames on the shell while it
 * spins out, and the dizzy stars over each enemy it leaves dizzy. Looks only (the game's state untouched). */
static void shellFx(void) {
    static signed char sDizzy[BATTLE_UNIT_MAX];
    BattleWork* wp = _battleWorkPointer;
    const BattleWeapon* w = NULL;
    const BattleUnit* shell = NULL;
    int i, fire, dizzy;
    if (wp == NULL || gp == NULL || !gp->inBattle || portPm64PartnerOn(2) != PM64_PARTNER_KOOPER) {
        return;
    }
    /* Kooper spinning in his shell (his host's A_1): only then is the menu's weapon his move's (the menu's
       cursor isn't set before the first turn) */
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        const BattleUnit* u = wp->units[i];
        if (u != NULL && u->currentKind == UNIT_KOOPS && u->parts != NULL && strstr(u->parts->poseName, "A_1") != NULL) {
            shell = u;
        }
    }
    if (shell != NULL) {
        w = BattleGetSelectWeapon(wp);
    }
    fire = shell != NULL && pm64WeaponIs(w, &partyWeapon_NokotarouTsuranukiKoura); /* (the move's own copy) */
    dizzy = shell != NULL && pm64WeaponIs(w, &partyWeapon_NokotarouKouraGuard);
    if (fire && (gp->retraceCount & 3) == 0) {
        portPm64FlameBrief(0, shell->position.x, shell->position.y + 8.0f, shell->position.z + 6.0f, 0.5f,
                           PM64_FRAMES(8));
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        const BattleUnit* u = wp->units[i];
        if (u == NULL) {
            sDizzy[i] = 0;
            continue;
        }
        if (dizzy && u->alliance == 1 && u->dizzyTurns > 0 && sDizzy[i] <= 0) {
            effGuruguruN64Entry(0, 5, u->position.x, u->position.y + (float)u->height + 4.0f, u->position.z + 5.0f,
                                (float)u->width * 0.5f + 6.0f);
        }
        sDizzy[i] = u->dizzyTurns;
    }
}

/* The hosts' own battle rules that Paper Mario 64's partners don't have, each frame
 * in battle while the PM64 partner is worn, and put back when it isn't:
 * - Koops is shelled (PART_ATTR_SHELLED): a stomp flips him on his back for two turns, and he has 1 DEF. PM64's
 *   partners are never flipped and have no defense: Kooper takes a stomp as an ordinary hit, at 0 DEF.
 * - Vivian and Flurrie float (UNIT_ATTR_FLOATING): TTYD's ground-only attacks (quakes) miss them. PM64 has no such
 *   rule for a partner: Sushie (on the ground), Bow and Lakilester are reached as the others are.
 * Everything else of the hosts' is the same for all of them (no HP bar, guard cover) or belongs to their moves
 * (Shell Shield, Veil), which the PM64 moves replace. Draw-free; the battle's own state, from the partner
 * setting every game of a session shares (online too).
 * - The other way round, Watt has a trait Ms. Mowz lacks: PM64's DefenseTable gives her ELEMENT_SHOCK 99, so
 *   electric attacks (lightning, Thunder Rage) do her no damage: TTYD's immune defence attribute (2) for the
 *   electric element. (She is the only PM64 partner with any element entry; the rest are ELEMENT_NORMAL 0.) */
static void hostRules(void) {
    static BattleUnitDefense sNoDefense; /* (all 0) */
    static BattleUnitDefense* sKoopsDefense;
    static BattleUnitDefenseAttr sWattAttr = {{0, 0, 0, 0, 2}}; /* (ELEMENT_ELECTRIC immune) */
    BattleWork* wp = _battleWorkPointer;
    int i;
    if (wp == NULL || gp == NULL || !gp->inBattle) {
        return;
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* unit = BattleGetUnitPtr(wp, i);
        BattleUnitPart* part;
        if (unit == NULL || unit->alliance != 0) {
            continue;
        }
        if (unit->currentKind == UNIT_KOOPS) {
            const int pm64 = portPm64PartnerOn(2) == PM64_PARTNER_KOOPER;
            for (part = unit->parts; part != NULL; part = part->nextPart) {
                if (part->kindPartParams == NULL || !(part->kindPartParams->attributes & PART_ATTR_SHELLED)) {
                    continue; /* (only the part that is shelled of its own) */
                }
                if (pm64) {
                    part->attributes &= ~PART_ATTR_SHELLED;
                    if (part->defense != &sNoDefense) {
                        sKoopsDefense = part->defense;
                        part->defense = &sNoDefense;
                    }
                } else {
                    part->attributes |= PART_ATTR_SHELLED;
                    if (part->defense == &sNoDefense) {
                        part->defense = sKoopsDefense != NULL ? sKoopsDefense : part->kindPartParams->defense;
                    }
                }
            }
        } else if (unit->currentKind == UNIT_VIVIAN || unit->currentKind == UNIT_FLURRIE) {
            if (portPm64PartnerOn(unit->currentKind == UNIT_VIVIAN ? 6 : 5) != 0) {
                unit->attributeFlags &= ~UNIT_ATTR_FLOATING;
            } else if (unit->kindParams != NULL && (unit->kindParams->attributeFlags & UNIT_ATTR_FLOATING)) {
                unit->attributeFlags |= UNIT_ATTR_FLOATING;
            }
        } else if (unit->currentKind == UNIT_MS_MOWZ) {
            const int watt = portPm64PartnerOn(kWho[PM64_PARTNER_WATT].host) == PM64_PARTNER_WATT;
            for (part = unit->parts; part != NULL; part = part->nextPart) {
                if (part->kindPartParams == NULL) {
                    continue;
                }
                if (watt && part->defenseAttr == part->kindPartParams->defenseAttr) {
                    part->defenseAttr = &sWattAttr;
                } else if (!watt && part->defenseAttr == &sWattAttr) {
                    part->defenseAttr = part->kindPartParams->defenseAttr;
                }
            }
        }
    }
}

static void initOwnWeapons(void) {
    int i;
    for (i = 0; i < MOVES; i++) {
        MoveMap* m = &sMoves[i];
        if (!m->kept) {
            m->own = *m->weapon;
            if (m->base != NULL) {
                m->baseOwn = *m->base;
            }
            snprintf(m->nameKey, sizeof(m->nameKey), "pm64_mv_%d_%d", m->p, m->move);
            snprintf(m->descKey, sizeof(m->descKey), "pm64_desc_%d_%d", m->p, m->move);
            m->kept = 1;
        }
        wear(m);
    }
}

int portPm64MemberMoves(int p, int rank, struct BattleWeapon** out, const char** names, int max) {
    static char sNameBuf[PM64_PARTNER_COUNT][4][48];
    int slot, count = 0;
    const int limit = rank >= 2 ? 4 : rank >= 1 ? 3 : 2;
    if (p <= 0 || p >= PM64_PARTNER_COUNT) {
        return 0;
    }
    initOwnWeapons();
    for (slot = 0; slot < limit && count < max; slot++) {
        int i;
        for (i = 0; i < MOVES; i++) {
            if (sMoves[i].p == p && sMoves[i].move == slot) {
                out[count] = &sMoves[i].ownWeapon;
                if (names != NULL) {
                    if (portPm64MoveText(i, sNameBuf[p][slot], sizeof(sNameBuf[p][slot]), NULL, 0)) {
                        names[count] = sNameBuf[p][slot];
                    } else {
                        names[count] = sMoves[i].ownWeapon.name;
                    }
                }
                count++;
                break;
            }
        }
    }
    return count;
}

/* tests: $TTYD_PM64_MOVES_CHECK=1, once the ROM's text is read: each PM64 partner's battle moves as the battle's
 * menu and the auto battler's computer get them (portMemberMoves) at every rank, each checked to be one of that
 * partner's own rows' weapons, named with PM64's name for it, never the host's TTYD move or its name (Goombario's
 * Charge was named Rally Wink, the TTYD move whose slot it takes). One line a partner and rank, "own" or "NOT OWN" */
static void movesCheck(void) {
    static int sDone, sReady;
    char rom[48];
    int p, rank;
    if (sDone || getenv("TTYD_PM64_MOVES_CHECK") == NULL || !portPm64MoveText(0, rom, sizeof(rom), NULL, 0) ||
        ++sReady < 30) {
        return; /* (30 frames on: the frame hook has given the moves' tags their text, pm64_aurora.c moveTexts) */
    }
    sDone = 1;
    for (p = 1; p < PM64_PARTNER_COUNT; p++) {
        for (rank = 0; rank <= 2; rank++) {
            BattleWeapon* out[8];
            const char* names[8];
            char line[400], bad[200] = "";
            size_t o = 0;
            const int n = portMemberMoves(portMemberOfPm64(p), rank, out, names, 8);
            const int want = rank >= 2 ? 4 : rank >= 1 ? 3 : 2;
            int k, ok = n == want;
            if (!ok) {
                snprintf(bad, sizeof(bad), " (%d moves, not %d)", n, want);
            }
            for (k = 0; k < n; k++) {
                const char* shown = out[k]->name != NULL ? msgSearch(out[k]->name) : NULL;
                int i, row = -1, host = 0;
                for (i = 0; i < MOVES; i++) {
                    if (&sMoves[i].ownWeapon == out[k] && sMoves[i].p == p) {
                        row = i;
                    }
                    /* (a host weapon itself, or a name that is a host TTYD move's and not this move's PM64 one) */
                    if (sMoves[i].p == p && (out[k] == sMoves[i].weapon || out[k] == sMoves[i].base)) {
                        host = 1;
                    }
                }
                if (row < 0 || host) {
                    ok = 0;
                    snprintf(bad + strlen(bad), sizeof(bad) - strlen(bad), " %s: not this partner's own weapon",
                             shown != NULL ? shown : "?");
                } else if (!portPm64MoveText(row, rom, sizeof(rom), NULL, 0) || shown == NULL ||
                           strcmp(shown, rom) != 0 || (names[k] != NULL && strcmp(names[k], rom) != 0)) {
                    ok = 0;
                    snprintf(bad + strlen(bad), sizeof(bad) - strlen(bad), " %s/%s: not PM64's name %s",
                             shown != NULL ? shown : "?", names[k] != NULL ? names[k] : "?", rom);
                }
                o += (size_t)snprintf(line + o, o < sizeof(line) ? sizeof(line) - o : 0, "%s%s", k ? ", " : "",
                                      shown != NULL ? shown : "?");
                if (o >= sizeof(line)) {
                    o = sizeof(line) - 1;
                }
            }
            line[o] = '\0';
            printf("[pm64] moves check: %s rank %d: %s: %s%s\n", kWho[p].english, rank, line, ok ? "own" : "NOT OWN",
                   bad);
        }
    }
    fflush(stdout);
}

/* Each frame: keep each PM64 move's own weapon updated (host weapons are never touched). */
void portPm64BattleCosts(void) {
    static unsigned sSig;
    unsigned sig = 0;
    int i;
    spriteDump();
    shellFx();
    backdropFrame();
    pm64MovesFrame();
    shockFrame();
    hostRules();
    initOwnWeapons();
    movesCheck();
    for (i = 0; i < MOVES; i++) {
        sig = sig * 31u + (unsigned)portPm64MoveWorn(i);
    }
    /* tests (TTYD_PM64_LOG): each move worn as it changes, its FP and damage by rank */
    if (sig != sSig && pm64Log()) {
        sSig = sig;
        for (i = 0; i < MOVES; i++) {
            const BattleWeapon* w = &sMoves[i].ownWeapon;
            char dmg[48] = "";
            if (!portPm64MoveWorn(i) || (i > 0 && sMoves[i - 1].p == sMoves[i].p && sMoves[i - 1].move == sMoves[i].move)) {
                continue; /* (Love Slap's four weapons: one line) */
            }
            if (sMoves[i].dmg[1] != 0) {
                snprintf(dmg, sizeof(dmg), ", damage by rank %u/%u %u/%u %u/%u", w->hpDamageWork[0],
                         w->hpDamageWork[1], w->hpDamageWork[2], w->hpDamageWork[3], w->hpDamageWork[4],
                         w->hpDamageWork[5]);
            }
            printf("[pm64] %s's move %d: %d FP%s%s%s\n", kWho[sMoves[i].p].english, sMoves[i].move, w->baseFpCost, dmg,
                   w->element == ELEMENT_ELECTRIC ? ", electric" : "",
                   (w->special & SPECIAL_PIERCES_DEFENSE) ? ", through defense" : "");
            printf("[pm64]   %s%s%s%s%s%s%s\n", (w->targetClassFlags & TARGET_CLASS_SINGLE) ? "one target" : "all targets",
                   w->element == ELEMENT_FIRE ? ", fire" : "", w->stopTime > 0 ? ", paralysis" : "",
                   w->dizzyChance > 0 ? ", dizzy" : "", w->chargeStrength > 0 ? ", charge" : "",
                   w->atkChangeStrength > 0 ? ", attack up" : "", w->dodgyChance > 0 ? ", dodgy" : "");
            {
                /* every status the worn weapon carries, its element, special and counter-resist flags: what PM64's
                   move has and nothing the borrowed TTYD weapon brought (tests: the pm64_choreo runs' logs) */
                static const char* const kSt[] = {"sleep", "stop", "dizzy", "poison", "confuse", "electric", "dodgy",
                                                  "burn", "freeze", "size", "atk", "def", "allergic", "ohko",
                                                  "charge", "fast", "slow", "fright", "gale"};
                const unsigned char* b = (const unsigned char*)w;
                /* (offsetof: the PC layout, not the comments' GameCube offsets) */
                static const unsigned short kOff[] = {
                    offsetof(BattleWeapon, sleepChance),    offsetof(BattleWeapon, stopChance),
                    offsetof(BattleWeapon, dizzyChance),    offsetof(BattleWeapon, poisonChance),
                    offsetof(BattleWeapon, confuseChance),  offsetof(BattleWeapon, electricChance),
                    offsetof(BattleWeapon, dodgyChance),    offsetof(BattleWeapon, burnChance),
                    offsetof(BattleWeapon, freezeChance),   offsetof(BattleWeapon, sizeChangeChance),
                    offsetof(BattleWeapon, atkChangeChance), offsetof(BattleWeapon, defChangeChance),
                    offsetof(BattleWeapon, allergicChance), offsetof(BattleWeapon, ohkoChance),
                    offsetof(BattleWeapon, chargeStrength), offsetof(BattleWeapon, fastChance),
                    offsetof(BattleWeapon, slowChance),     offsetof(BattleWeapon, frightChance),
                    offsetof(BattleWeapon, galeForceChance)};
                char st[160] = "";
                size_t k, n = 0;
                for (k = 0; k < sizeof(kOff) / sizeof(kOff[0]); k++) {
                    if (b[kOff[k]] != 0 && n + 16 < sizeof(st)) {
                        n += (size_t)snprintf(st + n, sizeof(st) - n, " %s %d", kSt[k], (int)(signed char)b[kOff[k]]);
                    }
                }
                printf("[pm64]   weapon: element %d, special %05x, counter-resist %05x, statuses:%s\n", w->element,
                       (unsigned)w->special, (unsigned)w->counterResistFlags, n ? st : " none");
            }
        }
        fflush(stdout);
    }
}

/* tests (TTYD_PM64_LOG): a worn move's hit as the game dealt it (btlevtcmd_CheckDamage's), the damage it did (what
 * its total of damage taken grew by: past what HP was left), the HP and the statuses the target has after it */
/* the worn PM64 move (its sMoves row) the battle menu chose, -1 none */
static int selectedMove(void) {
    const BattleWeapon* sel = _battleWorkPointer != NULL ? BattleGetSelectWeapon(_battleWorkPointer) : NULL;
    int i;
    for (i = 0; sel != NULL && i < MOVES; i++) {
        if (&sMoves[i].ownWeapon == sel || (sMoves[i].weapon == sel && portPm64MoveWorn(i))) {
            return i;
        }
    }
    return -1;
}

/* PM64 (1A5830.c): an enemy that touches Watt (ACTOR_EVENT_FLAG_ELECTRIFIED) is shocked for 1 and its hit still
 * lands; not one with Static (TTYD's Electric status: BattleCheckCounter's own check) nor, here, one immune to
 * electricity. Contact only: a weapon that resists the electric counter (lightning, projectiles) passes. */
static BattleUnit* sShocked; /* (tests: the one shocked last and its HP then, for the hit log) */
static int sShockedHp;
int portPm64ShockingBody(BattleUnit* attacker, BattleUnit* target, const BattleWeapon* weapon) {
    const BattleUnitPart* main;
    int attr, shock;
    if (attacker == NULL || target == NULL || weapon == NULL || target->currentKind != UNIT_MS_MOWZ ||
        attacker->alliance != 1 || target->alliance != 0 || (weapon->counterResistFlags & COUNTER_RESIST_ELECTRIC) ||
        BtlUnit_CheckStatus(attacker, STATUS_ELECTRIC) ||
        portPm64PartnerOn(kWho[PM64_PARTNER_WATT].host) != PM64_PARTNER_WATT) {
        return 0; /* (Mario, the partners and anything on their side, confused or not, never) */
    }
    main = attacker->parts;
    attr = main != NULL && main->defenseAttr != NULL ? main->defenseAttr->defenseAttrs[ELEMENT_ELECTRIC] : 0;
    shock = attr != 2 && attr != 3 && attr != 4;
    sShocked = shock ? attacker : NULL;
    sShockedHp = attacker->currentHp;
    if (pm64Log()) {
        printf("[pm64] Watt's body: %s touches her: %s\n",
               attacker->kindParams != NULL && attacker->kindParams->name != NULL ? attacker->kindParams->name : "?",
               shock ? "shocked" : "immune to electricity, not shocked");
        fflush(stdout);
    }
    return shock;
}

void portPm64HitLog(BattleUnit* attacker, BattleUnit* target, int hpBefore, int totalBefore, int result,
                    int element) {
    static const char* const kSt[] = {"sleep", "stop", "dizzy", "poison", "confuse", "electric", "dodgy", "burn",
                                      "freeze", "atk",   "def",  "charge"};
    char st[96] = "";
    size_t n = 0;
    int i, k;
    if (pm64Log() && attacker != NULL && target != NULL && attacker->alliance == 1 && target->alliance == 0 &&
        target->currentKind == UNIT_MS_MOWZ &&
        portPm64PartnerOn(kWho[PM64_PARTNER_WATT].host) == PM64_PARTNER_WATT) {
        /* (tests: an enemy's hit on Watt, e.g. a Ruff Puff's lightning: none through her electric immunity) */
        printf("[pm64] Watt hit by %s (%s): %d damage, HP %d->%d (result %d)\n",
               attacker->kindParams != NULL && attacker->kindParams->name != NULL ? attacker->kindParams->name : "?",
               element == ELEMENT_ELECTRIC ? "electric" : "not electric", (int)target->totalHpDamageTaken - totalBefore,
               hpBefore, target->currentHp, result);
        if (sShocked == attacker) {
            printf("[pm64] Watt's body shocked %s: %d damage, HP %d->%d\n",
                   attacker->kindParams != NULL && attacker->kindParams->name != NULL ? attacker->kindParams->name : "?",
                   sShockedHp - (int)attacker->currentHp, sShockedHp, (int)attacker->currentHp);
        }
        sShocked = NULL;
        fflush(stdout);
        return;
    }
    if (!pm64Log() || attacker == NULL || target == NULL || _battleWorkPointer == NULL || !pm64MoveUser(attacker)) {
        return;
    }
    i = selectedMove();
    if (i < 0) {
        return;
    }
    {
        /* (turns, or the strength for attack, defense and charge) */
        const int v[] = {target->sleepTurns,   target->stopTurns,         target->dizzyTurns,
                         target->poisonTurns,  target->confusionTurns,    target->electricTurns,
                         target->dodgyTurns,   target->burnTurns,         target->freezeTurns,
                         target->atkChangeStrength, target->defChangeStrength, target->chargeStrength};
        for (k = 0; k < (int)(sizeof(v) / sizeof(v[0])); k++) {
            if (v[k] != 0 && n + 16 < sizeof(st)) {
                n += (size_t)snprintf(st + n, sizeof(st) - n, ", %s %d", kSt[k], v[k]);
            }
        }
    }
    printf("[pm64] %s's move %d hit %s: %d damage, HP %d->%d (result %d%s; code 0x%x, pattern %d)\n",
           kWho[sMoves[i].p].english, sMoves[i].move,
           target->kindParams != NULL && target->kindParams->name != NULL ? target->kindParams->name : "?",
           (int)target->totalHpDamageTaken - totalBefore, hpBefore, target->currentHp, result, st,
           (unsigned)target->damageCode, (int)target->damagePattern);
    fflush(stdout);
}

/* Tease's weapon is made as it's used (unit_party_chuchurina.c, its dizzy
 * chance the action command's), a copy of the move's weapon: Mega Shock's
 * (Tease) or Power Shock's (Kiss Thief on Tease's script) paralysis in its place. */
void portPm64MadowaseWeapon(BattleWeapon* w) {
    for (int i = 0; i < MOVES; i++) {
        if (sMoves[i].weapon == &partyWeapon_ChuchurinaMadowaseAttack && portPm64MoveWorn(i)) {
            const int one = (w->targetClassFlags & TARGET_CLASS_SINGLE) != 0;
            w->stopChance = w->dizzyChance;
            w->stopTime = 3;
            w->dizzyChance = 0;
            w->dizzyTime = 0;
            if (pm64Log()) {
                printf("[pm64] %s: stop chance %d, %d turns\n", one ? "Power Shock" : "Mega Shock", w->stopChance,
                       w->stopTime);
                fflush(stdout);
            }
            return;
        }
    }
}
