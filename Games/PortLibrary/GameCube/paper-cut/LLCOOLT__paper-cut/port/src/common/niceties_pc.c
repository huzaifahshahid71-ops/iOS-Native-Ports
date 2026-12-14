/* Small comforts, each its own setting, off by default (port/include/port/niceties.h): See enemy HP, Longer
 * timers, Music carries on, Music on the map, Warp home's setting and Partner voices. Plain C, every build. */
#include "port/niceties.h"
#include "port/audio_mix.h"
#include "port/discover.h"
#include "port/fast_travel.h"
#include "port/music.h"
#include "port/gameplus.h"
#include "port/platform.h"
#include "port/practice.h"
#include "port/replay.h"
#include "port/rules.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "driver/seqdrv.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"
#include "pmario_sound.h"
#include <dolphin/vi.h>

#include <stdio.h>
#include <string.h>

static int setting(const char* key, int max) {
    int* v = portSettingsDeclare(key, 0, 0, max);
    return v != NULL ? *v : 0;
}

/* --- See enemy HP ----------------------------------------------------------------------------------------- */

int portSeeEnemyHp(struct BattleUnit* unit) {
    int on;
    if (unit == NULL || unit->alliance != 1) {
        return 0;
    }
    on = setting("see_enemy_hp", 1) != 0;
    portRuleTrace("see_enemy_hp", on, on ? "enemy 0x%x's HP shown, not tattled" : "enemy 0x%x's HP hidden until tattled",
                  (unsigned)unit->currentKind);
    return on;
}

/* --- Longer timers ---------------------------------------------------------------------------------------- */

unsigned portCountdownTime(unsigned ms) {
    const int on = setting("countdown_more_time", 1) != 0;
    /* (gon_07's countdown is its falling ceiling's animation, as long as the animation: kept) */
    const int ceiling = gp != NULL && strcmp(gp->currentMapName, "gon_07") == 0;
    const unsigned to = on && !ceiling && ms <= 0x7FFFFFFFu ? ms * 2u : ms;
    portRuleTrace("countdown_more_time", on && !ceiling, "a countdown of %u ms runs %u ms", ms, to);
    if (to != ms) {
        printf("[timers] countdown %u ms -> %u ms\n", ms, to);
        fflush(stdout);
    }
    return to;
}

/* --- Music carries on: the stopped field tracks and where each stopped ------------------------------------- */

#define CARRY_MAX 4
#define CARRY_FRAMES (60u * 60u * 5u) /* five minutes */
#define CARRY_PREFIX "sound/stream/stg_" /* (the areas' field tracks; not stgk_, Bowser's stages, nor events') */

static struct {
    char name[64];
    char map[16];
    unsigned pos;
    unsigned at;
} sCarry[CARRY_MAX];
static char sCarryForce[64]; /* the next start of this track carries on whatever the setting (the map's music back) */

/* a save file loaded: the stopped tracks were another file's (or the title's), so none carries on */
static void carryFileSync(void) {
    static int sLoads = -1;
    if (portPracticeFileLoads() != sLoads) {
        sLoads = portPracticeFileLoads();
        memset(sCarry, 0, sizeof(sCarry));
        sCarryForce[0] = 0;
    }
}

void portMusicCarryStopped(const char* name, unsigned pos) {
    int i, slot = 0;
    carryFileSync();
    if (name == NULL || strncmp(name, CARRY_PREFIX, sizeof(CARRY_PREFIX) - 1) != 0 || gp == NULL) {
        return;
    }
    for (i = 0; i < CARRY_MAX; i++) {
        if (strcmp(sCarry[i].name, name) == 0) {
            slot = i;
            break;
        }
        if (sCarry[i].at < sCarry[slot].at || sCarry[i].name[0] == '\0') {
            slot = i; /* (else the oldest) */
        }
    }
    snprintf(sCarry[slot].name, sizeof(sCarry[slot].name), "%s", name);
    snprintf(sCarry[slot].map, sizeof(sCarry[slot].map), "%s", gp->currentMapName);
    sCarry[slot].pos = pos;
    sCarry[slot].at = VIGetRetraceCount() | 1u; /* (0: an empty slot) */
}

int portMusicCarryFrom(const char* name, unsigned* pos) {
    int i;
    int forced;
    *pos = 0;
    carryFileSync();
    if (name == NULL || gp == NULL) {
        return 0;
    }
    forced = sCarryForce[0] != '\0' && strcmp(sCarryForce, name) == 0;
    if (forced) {
        sCarryForce[0] = '\0';
    }
    for (i = 0; i < CARRY_MAX; i++) {
        if (sCarry[i].name[0] == '\0' || strcmp(sCarry[i].name, name) != 0) {
            continue;
        }
        if (!forced) {
            /* the setting, another room than the one it stopped in (a scene starting it again in its own room keeps
               the game's way), and not long ago */
            if (setting("music_carry_on", 1) == 0 || gp->inBattle || strcmp(sCarry[i].map, gp->currentMapName) == 0 ||
                VIGetRetraceCount() - sCarry[i].at > CARRY_FRAMES) {
                return 0;
            }
        }
        *pos = sCarry[i].pos;
        sCarry[i].name[0] = '\0';
        printf("[music] carries on: %s at %u%s\n", name, *pos, forced ? " (back from the map)" : "");
        fflush(stdout);
        return *pos != 0;
    }
    return 0;
}

/* --- Music on the map --------------------------------------------------------------------------------------- */

/* each place of the Journal's map (its big dots) and its field track; the two not here have none of their own */
static const struct {
    const char* area;
    const char* bgm;
} kAreaMusic[] = {
    {"gor", "BGM_STG0_GOR1"}, {"tik", "BGM_STG0_TIK1"}, {"hei", "BGM_STG1_HEI1"}, {"nok", "BGM_STG1_NOK1"},
    {"gon", "BGM_STG1_GON1"}, {"win", "BGM_STG2_WIN1"}, {"mri", "BGM_STG2_MRI1"}, {"tou", "BGM_STG3_TOU1"},
    {"usu", "BGM_STG4_USU1"}, {"gra", "BGM_STG4_GRA1"}, {"jin", "BGM_STG4_JIN1"}, {"muj", "BGM_STG5_MUJ1"},
    {"dou", "BGM_STG5_DOU1"}, {"eki", "BGM_STG6_HOM1"}, {"pik", "BGM_STG6_PIK1"}, {"bom", "BGM_STG7_BOM1"},
    {"moo", "BGM_STG7_MON1"}, {"aji", "BGM_STG7_DUN2"}, {"las", "BGM_STG8_LST1"},
};
#define MAP_REST 24        /* frames the glove rests on a place before its music */
#define MAP_HUSH 45        /* its volume, in % of the track's own */

static unsigned sMapAt;    /* the retrace of the map's last frame */
static const char* sWant;  /* the track of the place under the glove */
static int sWantFrames;
static const char* sHeard; /* the track the map plays now, NULL none */
static char sBack[48];     /* the room's own track, to bring back */
static char sBackStream[64];
static int sReplaced;      /* a place's track replaced the room's (else the room's plays on untouched) */
static u8 sHushFrom;       /* the place's track's own volume, before MAP_HUSH */

static const char* areaTrack(const char* area) {
    int i;
    for (i = 0; area != NULL && i < (int)(sizeof(kAreaMusic) / sizeof(kAreaMusic[0])); i++) {
        if (strncmp(area, kAreaMusic[i].area, 3) == 0) {
            return kAreaMusic[i].bgm;
        }
    }
    return NULL;
}

static int mapMusicLet(void) {
    return setting("music_map_preview", 1) != 0 && gp != NULL && !gp->inBattle && !portStateSyncOn() &&
           !portReplayActive() && portJukeboxPlaying() < 0 && !portGameplus("music_shuffle");
}

void portMapMusicPlace(const char* area) {
    const char* bgm;
    sMapAt = VIGetRetraceCount();
    if (!mapMusicLet() || (bgm = areaTrack(area)) == NULL) {
        return; /* (the glove off a place: what plays goes on) */
    }
    if (bgm != sWant) {
        sWant = bgm;
        sWantFrames = 0;
        return;
    }
    if (++sWantFrames < MAP_REST || bgm == sHeard) {
        return;
    }
    if (sHeard == NULL) {
        const u32 id = psbgm[0].listId;
        if (id == 0xFFFFFFFFu || (int)id <= 0 || (int)id >= portBgmCount()) {
            return; /* a quiet room stays quiet */
        }
        /* the room's own track, kept to bring back even when the glove rests first on the room's own place (the map
           opens on it): the next place's music replaces it then */
        snprintf(sBack, sizeof(sBack), "%s", portBgmName((int)id));
        snprintf(sBackStream, sizeof(sBackStream), "%s", portBgmStream((int)id));
        sReplaced = 0;
        if (strcmp(sBack, bgm) == 0) {
            sHeard = bgm; /* (the room's own: it plays on as it is) */
            return;
        }
    }
    printf("[map music] %.3s: %s\n", area, bgm);
    fflush(stdout);
    if (!sReplaced || strcmp(sHeard, sBack) == 0) {
        portMusicPark(); /* (the room's file, if a file plays it: kept where it stops, for its way back) */
    }
    if (strcmp(bgm, sBack) == 0) {
        /* the glove back on the room's own place: its track where it was, as when the map closes */
        snprintf(sCarryForce, sizeof(sCarryForce), "%s", sBackStream);
        portMusicParkTake(1);
    }
    psndBGMOn(PSND_FADE_RESTART, (char*)bgm);
    sHushFrom = psbgm[0].volume;
    psbgm[0].volume = (u8)(psbgm[0].volume * MAP_HUSH / 100);
    sHeard = bgm;
    sReplaced = 1;
}

/* the map is gone: the room's own track back, where it was */
static void mapMusicBack(void) {
    if (sHeard == NULL) {
        return;
    }
    if (sBack[0] == '\0' || !sReplaced) {
        printf("[map music] left on the room's own track: it plays on\n");
        fflush(stdout);
    } else if (gp != NULL && !gp->inBattle && portTravelPending()) {
        /* the map closed for a trip: the place's track up to its own level and on into it (the room travelled to
           keeps it when it is the same track, else fades it for its own), never the room's brought back over it
           for the moment before the trip leaves */
        const u32 id = psbgm[0].listId;
        printf("[map music] a trip: %s plays on into it\n", sHeard);
        fflush(stdout);
        if (id != 0xFFFFFFFFu && (int)id > 0 && (int)id < portBgmCount() && strcmp(portBgmName((int)id), sHeard) == 0) {
            psbgm[0].volume = sHushFrom;
        }
        portMusicParkTake(0);
    } else if (gp != NULL && !gp->inBattle) {
        printf("[map music] back to %s\n", sBack);
        fflush(stdout);
        snprintf(sCarryForce, sizeof(sCarryForce), "%s", sBackStream);
        portMusicParkTake(1); /* (a file where it was, as the game's own stream carries on) */
        psndBGMOn(PSND_FADE_RESTART, sBack);
    } else {
        portMusicParkTake(0);
    }
    sHeard = NULL;
    sWant = NULL;
    sBack[0] = '\0';
    sReplaced = 0;
}

static void mapMusicFrame(void) {
    if (sHeard != NULL && VIGetRetraceCount() - sMapAt > 3u) {
        mapMusicBack();
    }
}

void portMapMusicLeave(void) {
    sWant = NULL; /* (and a rest under way starts over next time) */
    mapMusicBack();
}

/* --- Partner voices ----------------------------------------------------------------------------------------- */

/* a sound of each partner's own on the disc, by party member (1 Goombella .. 7 Ms. Mowz): Rally Wink's cheer,
   Koops's shell spin, Bobbery's fuse, Yoshi's cry, Flurrie's kiss, Infatuate's charm, Ms. Mowz's kiss */
static const char* const kVoice[8] = {
    NULL,
    "SFX_BTL_KURI_CHEER_KISS1",
    "SFX_BTL_NOKO_SHUBIBIN1",
    "SFX_FLD_NPC_BOMB_MOVE1",
    "SFX_BTL_YOSHI_ATTACK1",
    "SFX_BTL_CLAUD_KISS1",
    "SFX_BTL_VIVIAN_MEROMERO1",
    "SFX_BTL_CHURINA_KISS1",
};
static const char* const kPartnerName[8] = {"", "Goombella", "Koops", "Bobbery", "Yoshi", "Flurrie", "Vivian",
                                            "Ms. Mowz"};
#define VOICE_GAP (60u * 10u) /* at most one every ten seconds */
/* how long a voice plays at most: some are loops in their own moves (Flurrie's kiss, Koops's shell spin: the move's
   script stops them by their handle), so nothing would ever stop them here; the voice keeps its handle and is
   stopped after this, or when the partner it is for is no longer out, the room changes or a fight starts or ends */
#define VOICE_LEN 72u /* (1.2 s: the music's dip under it) */

static unsigned sVoiceAt;
static s32 sVoiceSfx = -1;  /* the voice playing (psndSFXOnVol's id), -1 none */
static int sVoiceMember;    /* whose it is */
static int sVoiceInBattle;  /* played in a fight (1) or the field (0) */
static int sVoiceOut = -1;  /* the partner out as it began (-1: read on the next frame) */

/* the voice stopped if it still plays (its slot not taken by another sound since: psndSFXChk) */
static void voiceStop(const char* why) {
    if (sVoiceSfx != -1 && psndSFXChk(sVoiceSfx) == 0) {
        psndSFXOff(sVoiceSfx);
        printf("[voices] %s's voice stopped (%s)\n", kPartnerName[sVoiceMember], why);
        fflush(stdout);
    }
    sVoiceSfx = -1;
    sVoiceMember = 0;
    sVoiceOut = -1;
}

/* the battle unit's kind as a party member (UNIT_GOOMBELLA .. UNIT_MS_MOWZ: Goombella, Koops, Yoshi, Flurrie,
   Vivian, Bobbery, Ms. Mowz), 0 none */
static int memberOfKind(int kind) {
    static const int kMember[7] = {1, 2, 4, 5, 6, 3, 7};
    return kind >= UNIT_GOOMBELLA && kind <= UNIT_MS_MOWZ ? kMember[kind - UNIT_GOOMBELLA] : 0;
}

static void voice(int member, const char* why) {
    const int pct = setting("volume_partner_voices", 100);
    const unsigned now = VIGetRetraceCount();
    u32 seed;
    if (pct <= 0 || member < 1 || member > 7 || (sVoiceAt != 0 && now - sVoiceAt < VOICE_GAP)) {
        return;
    }
    sVoiceAt = now | 1u;
    printf("[voices] %s (%s)\n", kPartnerName[member], why);
    fflush(stdout);
    seed = portRandState(); /* (sound only: the game's random numbers as they were) */
    voiceStop("another voice");
    sVoiceSfx = psndSFXOnVol(kVoice[member], (u8)(127 * pct / 100));
    sVoiceMember = member;
    sVoiceInBattle = gp != NULL && gp->inBattle;
    sVoiceOut = -1;
    portRandSetState(seed);
    portMusicDuckHold(1200); /* (Music dips under voices: the sound's length, about) */
}

void portPartnerVoiceDuo(int kind) {
    voice(memberOfKind(kind), "a duo move landed");
}

static int sFieldLast, sBattleLast, sLevel = -1;
static unsigned sMapFrames;
static char sVoiceMap[16];
static BattleWork* sBattleWp;
static unsigned sBattleFrames;

static void voicesFrame(void) {
    const SequenceType seq = seqGetSeq();
    PouchData* pouch = pouchGetPtr();
    int now = 0;
    if (sVoiceSfx != -1) {
        if (VIGetRetraceCount() - sVoiceAt >= VOICE_LEN) {
            voiceStop("its length");
        } else if ((seq != SEQ_GAME && seq != SEQ_BATTLE) || gp == NULL || (gp->inBattle != 0) != sVoiceInBattle) {
            voiceStop("the scene changed");
        }
    }
    if ((seq != SEQ_GAME && seq != SEQ_BATTLE) || gp == NULL || pouch == NULL) {
        sFieldLast = sBattleLast = 0;
        sLevel = -1;
        sBattleWp = NULL;
        return;
    }
    if (gp->inBattle) {
        BattleWork* wp = _battleWorkPointer;
        BattleUnit* unit = wp != NULL ? BattleGetPartyPtr(wp) : NULL;
        const int member = unit != NULL ? memberOfKind(unit->currentKind) : 0;
        if (wp != sBattleWp) {
            sBattleWp = wp;
            sBattleLast = member;
            sBattleFrames = 0;
        }
        sBattleFrames++;
        if (sVoiceSfx != -1 && sVoiceOut < 0) {
            sVoiceOut = member;
        } else if (sVoiceSfx != -1 && member != sVoiceOut) {
            voiceStop("the partner out changed");
        }
        if (member != 0) {
            if (sBattleLast != 0 && member != sBattleLast && sBattleFrames > 30) {
                voice(member, "swapped in");
            }
            sBattleLast = member;
        }
        now = sBattleLast;
    } else {
        const s32 id = marioGetPartyId();
        PartyEntry* party = id >= 0 ? partyGetPtr(id) : NULL;
        sBattleWp = NULL;
        if (strcmp(sVoiceMap, gp->currentMapName) != 0) {
            snprintf(sVoiceMap, sizeof(sVoiceMap), "%s", gp->currentMapName);
            sMapFrames = 0;
            voiceStop("the room changed");
        }
        sMapFrames++;
        {
            const int out = party != NULL ? (int)party->currentMemberId : 0;
            if (sVoiceSfx != -1 && sVoiceOut < 0) {
                sVoiceOut = out;
            } else if (sVoiceSfx != -1 && out != sVoiceOut) {
                voiceStop("the partner out changed");
            }
        }
        if (party != NULL && !(party->flags & PARTY_FLAG_IS_EVT_USE)) {
            const int member = party->currentMemberId >= 1 && party->currentMemberId <= 7 ? party->currentMemberId : 0;
            if (member != 0) {
                if (sFieldLast != 0 && member != sFieldLast && sMapFrames > 60) {
                    voice(member, "swapped in");
                }
                sFieldLast = member;
            }
        }
        now = sFieldLast;
    }
    if (sLevel > 0 && pouch->level == sLevel + 1) {
        voice(now, "a level up");
    }
    sLevel = pouch->level;
}

/* --- Things to try: ready once Mario is in Rogueport (Warp home: with Fast travel on) ------------------------- */

static void discoverFrame(void) {
    static unsigned sAt;
    const unsigned now = VIGetRetraceCount();
    if (now - sAt < 120u || seqGetSeq() != SEQ_GAME || gp == NULL || strncmp(gp->currentMapName, "gor_", 4) != 0) {
        return;
    }
    sAt = now;
    portDiscoverReady("see_enemy_hp");
    portDiscoverReady("longer_timers");
    portDiscoverReady("music_carry_on");
    portDiscoverReady("music_map");
    portDiscoverReady("partner_voices");
    portDiscoverReady("auto_pages");     /* (idea ballot 2: auto_pages_pc.c) */
    portDiscoverReady("hazard_outline"); /* (hazard_view_aurora.c) */
    if (portGameplus("fast_travel")) {
        portDiscoverReady("warp_home");
    }
}

/* --- Warp home's setting (the key and the trip: port/src/aurora/warp_map_aurora.c) ----------------------------- */

int portTravelHomeOn(void) {
    const int on = setting("travel_home", 1) != 0;
    portRuleTrace("travel_home", on, on ? "the Journal's map offers Rogueport" : "no Rogueport key on the map");
    return on;
}

void portNicetiesFrame(void) {
    mapMusicFrame();
    voicesFrame();
    discoverFrame();
}
