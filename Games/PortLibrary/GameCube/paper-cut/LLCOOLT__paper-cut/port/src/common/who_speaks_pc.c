/* Who's speaking (port/include/port/who_speaks.h): the speaker's name tag on a speech balloon. Plain C, every build.
 * The names are the game's own where it has one (a battle unit's, the partners', its enemies' Tattle names for the
 * story's people of that kind), else Paper Cut's few (Peach, Luigi, Pianta, Puni), translated. */
#include "port/who_speaks.h"
#include "port/discover.h"
#include "port/members.h"
#include "port/platform.h"
#include "port/settings.h"
#include "port/spm.h"
#include "port/superluigi.h"
#include "port/text_language.h"
#include "port/tr.h"
#include "port/translations.h"
#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "driver/animdrv.h"
#include "driver/msgdrv.h"
#include "driver/npcdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "driver/windowdrv.h"
#include "manager/fontmgr.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"
#include "version.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char* msgSearch(const char* tag);

/* a model's name prefix (its first animation group) and the speaker's name: the game's message tag for it, else
 * English (portTrGame); the longer prefix of two alike first */
static const struct {
    const char* prefix;
    const char* tag;
    const char* english;
} kNames[] = {
    {"c_kinopiko", NULL, "Toad"}, /* Toads (the battle actors' tags have no text in the field) */
    {"c_kinopio", NULL, "Toad"},
    {"c_gshop_", NULL, "Toad"}, /* the shop and inn clerks (Rogueport's innkeeper) */
    {"c_kuribo", "btl_un_kuriboo", NULL},  /* Goombas */
    {"c_nokonoko", "btl_un_nokonoko", NULL}, /* Koopas */
    {"c_pkr", "btl_un_christine", NULL},   /* Goombella */
    {"c_pnk", "btl_un_nokotarou", NULL},   /* Koops */
    {"c_windy", "btl_un_clauda", NULL},    /* Flurrie */
    {"c_vivian", "btl_un_vivian", NULL},
    {"c_bom_n", "btl_un_bomhei", NULL},    /* Bob-ombs */
    {"c_teresa", "btl_un_teresa", NULL},   /* Boos */
    {"c_b_peach", NULL, NULL},             /* (the Shadow Queen's Peach: the scene names her itself) */
    {"c_peach", NULL, "Peach"},
    {"c_koopa", "btl_un_koopa", NULL},     /* Bowser */
    {"c_luigi", NULL, "Luigi"},
    {"c_frankli", "btl_un_frankli", NULL}, /* Professor Frankly (his battle model) */
    {"c_kuri_h", "btl_un_frankli", NULL},  /* (his field model: Rogueport, the Palace) */
    {"c_marco", NULL, "Flavio"},           /* (storyName: the game text's name for him) */
    {"c_pguide", NULL, "Punio"},           /* (not c_psister, his sister) */
    {"c_kanbu", "btl_un_kanbu1", NULL},    /* Lord Crump */
    {"c_majyorin", "btl_un_majolyne1", NULL},
    {"c_maririn", "btl_un_marilyn1", NULL},
    {"c_kamek_bb", "btl_un_kamec_obaba", NULL}, /* Kammy Koopa */
    {"c_kamek_be", "btl_un_kamec_obaba", NULL}, /* (her Bowser-interlude model) */
    {"c_kamek", "btl_un_kamec", NULL},
    {"c_gonbaba_b", "btl_un_bunbaba", NULL}, /* Gloomtail (not his sister's name: her model's prefix is his) */
    {"c_gonbaba_z", "btl_un_zonbaba", NULL}, /* Bonetail */
    {"c_gonbaba", "btl_un_gonbaba", NULL}, /* Hooktail */
    {"c_ranpel", "btl_un_rampell", NULL},  /* Doopliss */
    {"c_korutesu", "btl_un_cortez", NULL},
    {"c_gesso", "btl_un_gesso", NULL},     /* Blooper */
    {"c_puni", NULL, "Puni"},
    {"c_jugem", "btl_un_jyugem", NULL},    /* Lakitus */
    {"c_wanwan", "btl_un_wanwan", NULL},
    {"c_karon", "btl_un_karon", NULL},
    {"c_sanbo", "btl_un_sambo", NULL},
    {"c_togedaruma", "btl_un_togedaruma", NULL},
    {"c_basabasa", "btl_un_basabasa", NULL},
    {"c_pakflwr", "btl_un_pakkun_flower", NULL},
    {"c_borodo", "btl_un_borodo", NULL},   /* Bandits */
    {"c_zako", "btl_un_gundan_zako", NULL}, /* X-Nauts */
    {"c_babyyoshi", NULL, NULL},           /* (Yoshi: the name he was given, below) */
    {"c_yoshi", "btl_un_yoshi", NULL},
    {"c_mario", "btl_un_mario", NULL},
    {"c_m_", NULL, "Pianta"},
};

/* Names the player hasn't heard yet: until the game names someone, the tag is the game's own "?????" (btl_un_hatena,
 * the name its Tattle Log and first Doopliss fight give the unnamed, in each language). Named once the story is at
 * storyFrom (set after the naming scene, so a loaded save knows) or, inside that scene, once the line that names
 * them (revealTag, or one of its variants: "_kur"...) has shown. From the scripts (rels/), in every language:
 *   Doopliss: the story's own test (win_log.c, win_root.c: his Tattle Log name), the name guessed in gra_00;
 *   Goombella: "My name's Goombella" (gor_01); her lines in the prologue's alley and her first party lines before it;
 *   Lord Crump: an X-Naut's "As you command, Lord Crump!" (gor_00), after his first two lines;
 *   Prof. Frankly: Goombella's "Professor Frankly!" (gor_02);
 *   Koops: "M-My name's... Koops." (nok_01), after his first line;
 *   the Shadow Sirens: Grodus's "Still your tongue, Beldam." and Beldam's "Marilyn! Vivian! Come!" (aji_10,
 *     Peach's first interlude, their first scene);
 *   Gloomtail: "For I am Gloomtail!" (las_26), after the three lines where he's taken for Hooktail. */
static const struct {
    const char* prefix;
    int storyFrom;
    const char* revealTag;
} kReveals[] = {
    {"c_ranpel", STORY_STG4_14_NAME_GUESSING, NULL},
    {"c_pkr", STORY_STG0_07_GOOMBELLA_JOINS, "mac_0_035"},
    {"c_kanbu", STORY_STG0_04_GOOMBELLA_ASSAULTED, "mac_0_020"},
    {"c_frankli", STORY_STG0_09_PROF_FRANKLY, "mac_0_066"},
    {"c_kuri_h", STORY_STG0_09_PROF_FRANKLY, "mac_0_066"},
    {"c_pnk", STORY_STG1_03_PETALBURG_GATEKEEPER, "stg1_nok_30"},
    {"c_majyorin", STORY_STG1_18_PEACH_CAUGHT, "peach_aji_27"},
    {"c_maririn", STORY_STG1_18_PEACH_CAUGHT, "peach_aji_31"},
    {"c_vivian", STORY_STG1_18_PEACH_CAUGHT, "peach_aji_31"},
    {"c_gonbaba_b", STORY_STG8_04_GLOOMTAIL, "stg8_las_48"},
};
#define REVEAL_COUNT ((int)(sizeof(kReveals) / sizeof(kReveals[0])))
static unsigned sRevealSeen; /* (bit i: kReveals[i]'s naming line has shown this play) */
static int sRevealStory;

static int storyNow(void) {
    return swStoryPeek(); /* (GSW(0) read without swByteGet's side effects) */
}

/* a balloon's message tag: a naming line marks who it names as named */
static void noteRevealLine(const char* tag) {
    int i;
    const int story = storyNow();
    if (story < sRevealStory) {
        sRevealSeen = 0; /* (an earlier save loaded: what was heard after it is unheard) */
    }
    sRevealStory = story;
    if (tag == NULL) {
        return;
    }
    for (i = 0; i < REVEAL_COUNT; i++) {
        const char* r = kReveals[i].revealTag;
        const size_t n = r != NULL ? strlen(r) : 0;
        if (n != 0 && strncmp(tag, r, n) == 0 && (tag[n] == '\0' || tag[n] == '_')) {
            sRevealSeen |= 1u << i;
        }
    }
}

/* the name for a model (prefix match, kReveals) as the player knows it now: name, or the game's "?????" */
static const char* asKnown(const char* model, const char* name) {
    int i;
    if (model == NULL || name == NULL) {
        return name;
    }
    for (i = 0; i < REVEAL_COUNT; i++) {
        const size_t n = strlen(kReveals[i].prefix);
        if (strncmp(model, kReveals[i].prefix, n) != 0) {
            continue;
        }
        if (storyNow() >= kReveals[i].storyFrom || (sRevealSeen & (1u << i))) {
            return name;
        }
        return msgSearch("btl_un_hatena");
    }
    return name;
}

/* the game's text for tag, or NULL where the release has none (msgSearch's "No messages": what it gives NULL) */
static const char* msgOrNull(const char* tag) {
    const char* s = msgSearch(tag);
    return s != NULL && s != msgSearch(NULL) ? s : NULL;
}

/* the member (party.h's PartyMember) in a party slot (marioGetPartyId's, marioGetExtraPartyId's: a slot of
 * partyPtrTbl, never a member), 0 none. (The slot read as the member named every follower in slot 1 Goombella,
 * name_party0: Flavio, Punio, Frankly... and the partner, in slot 0, no one.) */
static int memberInSlot(int slot) {
    const PartyEntry* party = partyGetPtr(slot);
    return party != NULL ? (int)party->currentMemberId : 0;
}

/* the language of the game's text (not the menus'): 0 English, 1 German, 2 French, 3 Spanish, 4 Italian, 5 Japanese;
 * -1 the player's own translation (port/include/port/translations.h) or another. The JP release's Japanese; the
 * European release's chosen one (gp->language: 0 Japanese, 1 English .. 5 Italian); the US release's English, or the
 * European disc's language it shows (port/include/port/text_language.h) */
static int gameTextLang(void) {
    if (portTranslationActive() != NULL) {
        return -1;
    }
#if VERSION < VERSION_US
    return 5;
#elif VERSION >= VERSION_DEMO_EU
    {
        static const int kLang[6] = {5, 0, 1, 2, 3, 4};
        return gp != NULL && gp->language >= 0 && gp->language < 6 ? kLang[gp->language] : 0;
    }
#else
    {
        const char* dir = portTextLanguageDir();
        if (dir == NULL) {
            return 0;
        }
        return !strcmp(dir, "DE") ? 1 : !strcmp(dir, "FR") ? 2 : !strcmp(dir, "SP") ? 3 : !strcmp(dir, "IT") ? 4 : -1;
    }
#endif
}

/* names the game's text gives people its tables don't name (no battle unit: Flavio's, btl_un_marco, has no text on
 * any disc), as its messages call them in each of its languages (the European disc's msg/<lang>; Japanese the
 * model's name, マルコ, and プニオ); for another language Paper Cut's own (portTrGame) */
static const char* storyName(const char* english) {
    static const struct {
        const char* english;
        const char* names[6]; /* en, de, fr, es, it (Latin-1 as the discs'), ja (UTF-8: made Shift-JIS) */
    } kStory[] = {
        {"Flavio", {"Flavio", "Korsario", "Marco", "Marco", "Marco", "\xE3\x83\x9E\xE3\x83\xAB\xE3\x82\xB3"}},
        {"Punio", {"Punio", "Bubulio", "Pounio", "Puniel", "Fufo", "\xE3\x83\x97\xE3\x83\x8B\xE3\x82\xAA"}},
    };
    static char sJa[2][16];
    const int lang = gameTextLang();
    size_t i;
    for (i = 0; i < sizeof(kStory) / sizeof(kStory[0]); i++) {
        if (strcmp(kStory[i].english, english) != 0) {
            continue;
        }
        if (lang == 5) {
            portTextSjis(kStory[i].names[5], sJa[i], sizeof(sJa[i]));
            return sJa[i][0] != '\0' ? sJa[i] : portTrGame(english);
        }
        return lang >= 0 ? kStory[i].names[lang] : portTrGame(english);
    }
    return portTrGame(english);
}

/* the partners' names (party.h's ids 1-7): the game's party list's */
static const char* partnerName(int id) {
    static const char* const kTag[8] = {NULL,           "name_party0", "name_party1", "name_party2",
                                        NULL,           "name_party4", "name_party5", "name_party6"};
    if (id == PARTY_MEMBER_YOSHI || id == PARTY_MEMBER_YOSHI_FOLLOWER) {
        return pouchGetYoshiName();
    }
    if (id >= PARTY_MEMBER_GOOMBELLA_FOLLOWER && id <= PARTY_MEMBER_MS_MOWZ_FOLLOWER) {
        id -= PARTY_MEMBER_GOOMBELLA_FOLLOWER - PARTY_MEMBER_GOOMBELLA;
    }
    if (id == PARTY_MEMBER_FRANKLY) {
        return msgSearch("btl_un_frankli");
    }
    return id >= 1 && id <= 7 && kTag[id] != NULL ? msgSearch(kTag[id]) : NULL;
}

/* the one in the party's place now as the tag names it: a Paper Mario 64 partner, a Pixl or one of Luigi's partners
 * worn there (the Partner wheel's pick: the host's model is never what shows), else the partner itself */
static const char* partyName(int id, const char** from) {
    const int look = id >= 1 && id <= 7 ? portPartnerLookNow(id) : 0;
    int m = 0;
    if (look > PORT_LOOK_LUIGI && look - PORT_LOOK_LUIGI < PORT_SL_FRIENDS) {
        m = portMemberOfLuigi(look - PORT_LOOK_LUIGI);
    } else if (look > PORT_LOOK_PIXL && look - PORT_LOOK_PIXL <= PORT_SPM_PIXLS) {
        m = portMemberOfPixl(look - PORT_LOOK_PIXL);
    } else if (look > 0 && look < PORT_LOOK_PIXL) {
        m = portMemberOfPm64(look);
    }
    if (m > 7) {
        *from = "party (worn)";
        return portMemberGameName(m);
    }
    return partnerName(id);
}

/* the story's follower (a member in the follower's slot, "extparty") as the tag names it: a partner walking along
 * before joining (Goombella, Koops, Bobbery, Vivian, Ms. Mowz: as the player knows them), Flavio, Punio (storyName),
 * Professor Frankly, Gus (the Craw); the Yoshi egg none */
static const char* followerName(int id, const char** from) {
    static const char* const kModel[8] = {NULL, "c_pkr", "c_pnk", NULL, NULL, NULL, "c_vivian", NULL};
    static char sFrom[24];
    const int partner = id >= PARTY_MEMBER_GOOMBELLA_FOLLOWER && id <= PARTY_MEMBER_MS_MOWZ_FOLLOWER
                            ? id - (PARTY_MEMBER_GOOMBELLA_FOLLOWER - PARTY_MEMBER_GOOMBELLA)
                            : id;
    snprintf(sFrom, sizeof(sFrom), "follower %d", id);
    *from = sFrom;
    if (partner >= PARTY_MEMBER_GOOMBELLA && partner <= PARTY_MEMBER_MS_MOWZ) {
        return asKnown(kModel[partner], partnerName(partner));
    }
    switch (id) {
        case PARTY_MEMBER_FLAVIO:
            return storyName("Flavio");
        case PARTY_MEMBER_PUNIO:
            return storyName("Punio");
        case PARTY_MEMBER_FRANKLY:
            return asKnown("c_frankli", msgOrNull("btl_un_frankli"));
        case PARTY_MEMBER_CRAW:
            return msgOrNull("btl_un_monban");
        default:
            return NULL; /* (the Yoshi egg, and none) */
    }
}

/* Paper Cut's own NPCs drawn as someone their model isn't: each spawner's namer (who_speaks.h) */
static PortWhoSpeaksNamer sNamers[16];
static int sNamerCount;

void portWhoSpeaksAddNamer(PortWhoSpeaksNamer namer) {
    int i;
    for (i = 0; i < sNamerCount; i++) {
        if (sNamers[i] == namer) {
            return;
        }
    }
    if (namer != NULL && sNamerCount < (int)(sizeof(sNamers) / sizeof(sNamers[0]))) {
        sNamers[sNamerCount++] = namer;
    }
}

/* the NPC named npcName by its spawner: its name (game encoding), "" for no tag; NULL: not one of Paper Cut's stand-ins
 * (its model names it). The other games' people on a Toad's model (pc_pm64_ Paper Mario 64's, pc_spmb_ Super Paper
 * Mario's bosses, pc_ssb_ Sticker Star's) no namer knows get no tag: never the Toad underneath. */
static const char* ownName(const char* npcName) {
    int i;
    if (npcName == NULL || strncmp(npcName, "pc_", 3) != 0) {
        return NULL;
    }
    for (i = 0; i < sNamerCount; i++) {
        const char* name = sNamers[i](npcName);
        if (name != NULL) {
            return name;
        }
    }
    if (strncmp(npcName, "pc_pm64_", 8) == 0 || strncmp(npcName, "pc_spmb_", 8) == 0 ||
        strncmp(npcName, "pc_ssb_", 7) == 0) {
        return "";
    }
    return NULL;
}

/* the names an NPC's model goes by, in the order tried: its model file's ("c_kinopio"), its tribe's, its first
 * animation group's (Rogueport's innkeeper's is "pPlane9", her file c_gshop_w); NULL where it has none */
static void npcModels(NpcEntry* npc, const char* out[3]) {
    out[0] = out[1] = out[2] = NULL;
    if (npc == NULL) {
        return;
    }
    if (npc->poseId >= 0) {
        const AnimationPoseData* data = animPoseGetAnimBaseDataPtr(npc->poseId);
        out[0] = data != NULL ? data->fileName : NULL;
        out[2] = animPoseGetGroupName(npc->poseId, 0);
    }
    if (npc->tribe != NULL) {
        out[1] = npc->tribe->modelName;
    }
}

/* who says the window's text: the name (game encoding), and what it came from (for the log); NULL: no one known */
static const char* npcNameOf(NpcEntry* npc, const char** from, int quiet);

static const char* speakerOf(const MsgWinData* d, const char** from) {
    *from = "";
    if (d->flags & MSG_WIN_FLAG_BATTLE_UNIT) {
        BattleUnit* unit = _battleWorkPointer != NULL ? BattleGetUnitPtr(_battleWorkPointer, d->unitId) : NULL;
        BattleUnitPart* part = unit != NULL ? BtlUnit_GetPartsPtr(unit, 1) : NULL;
        *from = "battle unit";
        if (unit == NULL || part == NULL || part->partName == NULL) {
            return NULL;
        }
        if (unit->currentKind == UNIT_DOOPLISS_CHAPTER4_INVINCIBLE || unit->currentKind == UNIT_DOOPLISS_CHAPTER4_FIGHT2) {
            /* Doopliss in Mario's body (Twilight Trail, and the steeple's second fight): the one he's passing as, as
               the field's fake Mario is (the game's own names, "?????" and Doopliss, would give him away) */
            *from = "battle unit (Doopliss as Mario)";
            return msgSearch("btl_un_mario");
        }
        if (unit->currentKind >= UNIT_GOOMBELLA && unit->currentKind <= UNIT_MS_MOWZ) {
            /* (a Pixl fights on its host's unit, the host's name on it: the member it is) */
            const int m = portMemberOfUnit(BattleTransPartyId(unit->currentKind), unit->kindParams);
            if (m > 7) {
                *from = "battle unit (worn)";
                return portMemberGameName(m);
            }
        }
        return unit->currentKind == UNIT_YOSHI ? pouchGetYoshiName() : msgSearch(part->partName);
    }
    if (d->speakerName[0] == '\0') {
        return NULL;
    }
    if (strcmp(d->speakerName, "mario") == 0) {
        /* the one played now: Peach's and Bowser's turns are theirs (their scripts call them "mario" too); their
           names go through the Play as swap as the game's text does (with Peach the pick, Mario stands in for her
           in her interludes and the text calls her Mario) */
        const MarioWork* mario = marioGetPtr();
        if (mario != NULL && mario->characterId == 1) {
            *from = "mario (Peach's turn)";
            return portTrGame("Peach");
        }
        if (mario != NULL && mario->characterId == 2) {
            *from = "mario (Bowser's turn)";
            return msgSearch("btl_un_koopa");
        }
        *from = "mario";
        return msgSearch("btl_un_mario"); /* (the one played as, as the game's text names Mario) */
    }
    if (strcmp(d->speakerName, "party") == 0 || strcmp(d->speakerName, "(^x^)party") == 0) {
        /* (Goombella speaks from the party's place before she gives her name) */
        static const char* const kModel[8] = {NULL, "c_pkr", "c_pnk", NULL, NULL, NULL, "c_vivian", NULL};
        const int id = memberInSlot(marioGetPartyId());
        const char* name;
        *from = "party";
        name = partyName(id, from);
        return id >= 1 && id <= 7 && strcmp(*from, "party") == 0 ? asKnown(kModel[id], name) : name;
    }
    if (strcmp(d->speakerName, "extparty") == 0) {
        *from = "follower";
        return followerName(memberInSlot(marioGetExtraPartyId()), from);
    }
    {
        const char* own = ownName(d->speakerName);
        if (own != NULL) {
            *from = d->speakerName;
            return own[0] != '\0' ? own : NULL;
        }
    }
    return npcNameOf(npcNameToPtr_NoAssert(d->speakerName), from, 0);
}

/* the NPC's name by its model (game encoding), what it came from in from; NULL: none known (quiet: not logged) */
static const char* npcNameOf(NpcEntry* npc, const char** from, int quiet) {
    size_t i;
    int k;
    const char* models[3];
    const char* model;
    npcModels(npc, models);
    model = NULL;
    for (k = 0; k < 3; k++) {
        if (models[k] == NULL || models[k][0] == '\0') {
            continue;
        }
        if (model == NULL) {
            model = models[k]; /* (the one the log names when none has a row) */
        }
        for (i = 0; i < sizeof(kNames) / sizeof(kNames[0]); i++) {
            if (strncmp(models[k], kNames[i].prefix, strlen(kNames[i].prefix)) != 0) {
                continue;
            }
            *from = models[k];
            if (strcmp(kNames[i].prefix, "c_babyyoshi") == 0) {
                return pouchGetYoshiName();
            }
            {
                const char* name = kNames[i].tag != NULL ? msgOrNull(kNames[i].tag) : NULL;
                if (name == NULL && kNames[i].english != NULL) {
                    name = storyName(kNames[i].english);
                }
                return asKnown(models[k], name);
            }
        }
    }
    if (model == NULL) {
        return NULL;
    }
    *from = model;
    if (!quiet) {
        /* (once a model: a speaker this table has no name for, so a test or a report says which) */
        static char sUnknown[32];
        if (strncmp(sUnknown, model, sizeof(sUnknown) - 1) != 0) {
            snprintf(sUnknown, sizeof(sUnknown), "%s", model);
            printf("[speaker] no name for model %s\n", model);
            fflush(stdout);
        }
    }
    return NULL;
}

/* a speaker's own colour: soft, one of eight, by the name */
static GXColor colourOf(const char* name) {
    static const GXColor kColours[8] = {
        {0xFF, 0xD8, 0xD8, 0xF0}, {0xD8, 0xE8, 0xFF, 0xF0}, {0xD8, 0xFF, 0xDC, 0xF0}, {0xFF, 0xF0, 0xC8, 0xF0},
        {0xEC, 0xD8, 0xFF, 0xF0}, {0xC8, 0xF4, 0xF4, 0xF0}, {0xFF, 0xDC, 0xF0, 0xF0}, {0xE4, 0xEC, 0xD0, 0xF0},
    };
    unsigned h = 2166136261u;
    for (; *name != '\0'; name++) {
        h = (h ^ (unsigned char)*name) * 16777619u;
    }
    return kColours[h % 8u];
}

void portWhoSpeaksDraw(struct WindowEntry* window) {
    static char sLogged[96];
    char key[sizeof(sLogged)];
    int* mode = portSettingsDeclare("who_speaks", 0, 0, 2);
    const MsgWinData* d;
    const char* name;
    const char* from;
    GXColor plate = {0xFF, 0xFF, 0xFF, 0xE8};
    f32 w;
    u32 seed;
    if (mode == NULL || *mode == 0 || window == NULL || window->alpha != 255 || window->userdata == NULL ||
        window->userdata->address == NULL) {
        return;
    }
    d = (const MsgWinData*)window->userdata->address;
    noteRevealLine(d->tag); /* (any window's line can name someone) */
    /* the speech balloons: a talk, a boss's, the Shadow Sirens' (not signs, the TEC's screen or the system's) */
    if (window->type != WINDOW_TYPE_NORMAL && window->type != WINDOW_TYPE_BOSS && window->type != WINDOW_TYPE_MAJO) {
        return;
    }
    name = speakerOf(d, &from);
    if (name == NULL || name[0] == '\0') {
        return;
    }
    snprintf(key, sizeof(key), "%s|%s", name, from); /* (a new name, or the same name from someone else) */
    if (strcmp(sLogged, key) != 0) {
        snprintf(sLogged, sizeof(sLogged), "%s", key);
        printf("[speaker] %s (%s)\n", name, from); /* (tests read it) */
        fflush(stdout);
        portDiscoverUsed("who_speaks");
        {
            /* tests: $TTYD_SPEAKER_SHOT=1: the first tagged balloon's picture ("balloon"), ten frames into it (an
               input script's talk presses through the lines, so a shot step of its own comes after the balloon) */
            static int sShot;
            if (!sShot && getenv("TTYD_SPEAKER_SHOT") != NULL) {
                sShot = 1;
                portShotRequestIn("balloon", 10);
            }
        }
    }
    if (*mode == 2) {
        plate = colourOf(name);
    }
    seed = portRandState(); /* (the font's random numbers kept) */
    FontDrawScale(0.75f);
    w = FontGetMessageWidth(name) * 0.75f;
    /* on the balloon's top edge, in from its left corner: window->x, y is its top-left, height its width */
    windowDispGX_Waku_col(0, plate, window->x + 24.0f, window->y + 16.0f, w + 20.0f, 26.0f, 8.0f);
    FontDrawStart_alpha(0xFF);
    FontDrawScale(0.75f);
    FontDrawColor((GXColor){0x30, 0x30, 0x30, 0xFF});
    FontDrawString(window->x + 34.0f, window->y + 12.0f, name);
    FontDrawScale(1.0f);
    portRandSetState(seed);
}

const char* portWhoSpeaksNpcName(struct NpcEntry* npc) {
    const char* from;
    const char* own = npc != NULL ? ownName(npc->description) : NULL;
    if (own != NULL) {
        return own[0] != '\0' ? own : NULL;
    }
    return npc != NULL ? npcNameOf(npc, &from, 1) : NULL;
}
