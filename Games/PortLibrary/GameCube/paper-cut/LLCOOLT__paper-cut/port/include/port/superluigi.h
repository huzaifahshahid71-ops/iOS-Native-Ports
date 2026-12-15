#ifndef PORT_SUPERLUIGI_H
#define PORT_SUPERLUIGI_H

/* Luigi's partners from Super Luigi (Blooey, Jerry, Torque, Hayzee, Screamy, and Patty, the disc's unused sixth):
 * members of their own (port/members.h 29..34) on their hosts' engines (1 Goombella, 3 Bobbery, 2 Koops, 5 Flurrie,
 * 6 Vivian, 4 Yoshi), with their own models, animations, portraits/icons, field abilities and battle movesets.
 * Common code (port/src/common/luigi_*_pc.c): it runs headless. */

#ifdef __cplusplus
extern "C" {
#endif

struct PartyEntry;
struct BattleUnitKind;
struct BattleWeapon;
struct NpcEntry;

/* Luigi's friends */
enum {
    PORT_SL_FRIEND_NONE,
    PORT_SL_FRIEND_BLOOEY,
    PORT_SL_FRIEND_JERRY,
    PORT_SL_FRIEND_TORQUE,
    PORT_SL_FRIEND_HAYZEE,
    PORT_SL_FRIEND_SCREAMY,
    PORT_SL_FRIEND_PATTY, /* c_lp_hannya, the unused sixth */
    PORT_SL_FRIENDS
};
/* the retired GSW LUIGI_PARTNERS bitmask's bit (read once by the members migration, members_pc.c) */
#define PORT_SL_BIT(friendId) (1 << (friendId))

/* Luigi's partners as members (port/members.h 29..34). Engine (the host whose
 * field job he does): Blooey 1, Jerry 3, Torque 2, Hayzee 5, Screamy 6, Patty 4
 * (portMemberEngine(portMemberOfLuigi(f))). Worn code on the engine: PORT_SL_WORN_CODE(f) = 21 + f (22..27). Look code (look_hp.h, player_menu.h, co-op seats):
 * PORT_LOOK_LUIGI + f, past PORT_LOOK_PIXL (100). */
#define PORT_LOOK_LUIGI 200
#define PORT_SL_WORN_CODE(friendId) (21 + (friendId))

/* save words (members_pc.c; GSWF LUIGI_PARTNERS): joined bit, his not-yet line heard, the ready notice told */
int portLuigiJoined(int friendId);
int portLuigiOffered(int friendId);   /* his not-yet line heard (the ready notice fires once his host has joined) */
void portLuigiSetOffered(int friendId);
int portLuigiReadyTold(void);         /* the once-per-file ready notice (discover) */
void portLuigiSetReadyTold(void);
/* setting on, not held (portPm64JoinHeld), not a replay, not an online guest, not locked by the Archipelago slot, not joined; his
   host needn't have joined (join regardless: luigi_join.h portLuigiHostJobAllowed keeps the gates) */
int portLuigiCanJoin(int friendId);
/* the one join path (M3's body; luigi_partners_pc.c): joined bit, fanfare + notice, put out, log.
   how: "talk", "start", "ap", "editor" */
void portLuigiJoin(int friendId, const char* how);
/* the luigi_partners value (0 off, 1 Selectable, 2 Luigi & his partners) the file was played with, before 0.7.0's
   alias (the settings load records it with portLuigiPartnersLegacySet before aliasing; unset: the raw setting) */
int portLuigiPartnersLegacy(void);
void portLuigiPartnersLegacySet(int value);
/* his party description as a message tag (pc_lp_party_help<id>, his text set under it): for winMsgEntry and the
   battle Change Partner list, which take tags; NULL: none */
const char* portLuigiPartyHelpFor(int friendId);
/* moves of member m (29..34) at rank, portMemberRegisterMoves's callback shape */
int portLuigiMemberMoves(int m, int rank, struct BattleWeapon** out, const char** names, int max);
/* relook (members_pc.c relookSlot): the old look drawn on party slot until it has gone. friendId: 0 the hold ends,
   -1 the slot's look is not a Luigi's partner, 1..6 him (as portPm64SlotLook / portSpmPixlSlotLook) */
void portLuigiSlotLook(int slot, int friendId);
/* one of them drawn on another's pose (a co-op companion's ghost wearing him: statesync_ghost_pc.c), his model, the
   animation he has for the host pose playing on poseId; 1 drawn */
int portLuigiDrawPoseAs(int poseId, float (*mtx)[4], int xluMode, float rotY, float scale, int friendId);
/* a friend worn on engine and available: the engine comes out though its host hasn't joined (mario_party.c; sec. 1.3a) */
int portLuigiEngineCarried(int engine);

/* Partner wheel ID base for Luigi's partners (past PORT_ALONE_WHEEL_ID = 31) */
#define LUIGI_WHEEL_BASE 32

typedef struct PortSlFriend {
    int id;                                      /* PORT_SL_FRIEND_* */
    int partyId;                                 /* TTYD partner slot: 1 Goombella, 2 Koops, 3 Bobbery, 5 Flurrie, 6 Vivian */
    const char* name;                            /* "Blooey": slot name while active */
    const char* model;                           /* field and party-menu model */
    const char* menuText;                        /* party menu description */
    char* const* fieldPoses;                     /* 15 pose names, partyPoseTbl's columns */
    void (*fieldUse)(struct PartyEntry*);        /* field ability */
    void (*fieldPost)(struct PartyEntry*);       /* optional post function */
    const char* menuPose;                        /* party menu pose ("S_1") */
    struct BattleUnitKind* (*battleUnit)(void);  /* battle unit, made when swapped in */
    struct BattleWeapon** menuMoves;             /* party menu move list */
    const char* iconMenu;                        /* asset path of menu/battle portrait (PNG) */
    const char* iconHud;                         /* asset path of HUD portrait (NULL: iconMenu) */
    short hp, rank;                              /* default HP and rank */
    const char* const* text;                     /* tag, text, ..., NULL */
    void (*swapped)(int on);                     /* optional: after swapped in (1) or out (0) */
    struct BattleWeapon* firstStrike;            /* optional: his own move opening a battle his field move started */
    /* optional: the rank (0 Normal, 1 Super, 2 Ultra) each menuMoves entry unlocks at, menuMoves in rank order (the
       party menu lists those the slot's rank has, to the first NULL; NULL: entry n at max(0, n - 1)). His battle
       menu offers the same moves at the same ranks */
    const signed char* menuRanks;
    /* 1: he walks where his host flies (Hayzee on Flurrie's engine; his swapped() puts the walkers' field code on
       it): the follow moves him on the ground (moveKind 0), never with her lift or bob (portSlFriendWalks) */
    signed char walks;
    /* optional: 1 while his use on party is his host's field job run through the host's own code (host_jobs.h
       portFieldHostJobRunning); NULL or 0: his own move, so the host's getters answer neutral for it */
    int (*hostJob)(const struct PartyEntry* party);
} PortSlFriend;

const PortSlFriend* portSlFriendBlooey(void);
const PortSlFriend* portSlFriendJerry(void);
const PortSlFriend* portSlFriendTorque(void);
const PortSlFriend* portSlFriendHayzee(void);
const PortSlFriend* portSlFriendScreamy(void);
const PortSlFriend* portSlFriendPatty(void); /* luigi_patty_pc.c */
void portSlHayzeeRegister(void); /* luigi_hayzee_pc.c: his dancers' frame and first strike */
/* Patty's poses (luigi_patty_pc.c): his for a pose name asked of c_lp_hannya (Yoshi's PYS_ ones: his own of that
   name, made by his recipe), and his for one of Yoshi's ride poses (NULL: not one) */
const char* portSlPattyPoseAlias(const char* name);
const char* portSlPattyHostPose(const char* hostPose);
/* luigi_model_pc.c: 1 once Patty's model was made from the disc at startup (else he stays out) */
int portLuigiPattyModel(void);
const PortSlFriend* portSlGetFriend(int friendId);
const PortSlFriend* portSlFriendInSlot(int partyId);
/* 1 while the friend worn on engine partyId walks where the engine's own partner flies (PortSlFriend.walks): the
   PM64 follow's host kind (pm64_follow_pc.c) asks, so it never sets the flier's moveKind back on him */
int portSlFriendWalks(int partyId);
const char* portSlFriendName(int friendId);

/* Field ability points (unused in main game unless a map places them, kept for ability scripts) */
enum {
    PORT_SL_ABILITY_SWIM,
    PORT_SL_ABILITY_BLAST,
    PORT_SL_ABILITY_TUNE,
    PORT_SL_ABILITY_SING,
    PORT_SL_ABILITY_FLOAT,
    PORT_SL_ABILITY_LOOK,
    PORT_SL_ABILITIES
};
#define PORT_SL_POINTS 8

typedef struct PortSlPoint {
    int on;
    float x, y, z;
    float x2, y2, z2;
    float radius;
    long long value;
    void* script;
    int used;
} PortSlPoint;

PortSlPoint* portSlPointNear(int ability, float x, float z, int* end);
PortSlPoint* portSlPointGet(int ability, int id);
void* portSlPointRun(int ability, PortSlPoint* point);
void portSlFieldUse(struct PartyEntry* party, void* script);
/* A friend who joined before his host: before the host-only part of his field job (a bomb wall, a shell
   switch or far item, a gust spot, a hide spot, a ride or flutter gap), portSlHostJobGo(f, entry): 1 go on; 0 it is
   held (logged by luigi_join.h's portLuigiHostJobHeld) and fails quietly: portSlFieldHeld(entry) each frame of the
   use instead (the game's "can't" sound, a beat, no text). A script's use is never held */
int portSlHostJobGo(int friendId, struct PartyEntry* party);
void portSlFieldHeld(struct PartyEntry* party);
void portSlPrompt(const char* tag, int ms);

/* Main game integration (luigi_partners_pc.c, both builds) */
void portLuigiPartnerRegister(void);
int portLuigiPartnersSetting(void);           /* 1 on, 0 off (an older build's 2 is On) */
int portLuigiPartnerAvailable(int friendId);  /* portMemberAvailable of his member, his code and model here */
int portLuigiPartnerWorn(int partyId);        /* the friend worn on that engine (portMemberWorn), else 0 */
void portLuigiPartnerWear(int partyId, int on); /* on: his friend on it; off: the engine itself (host joined) */
int portLuigiPartnerWheelChoice(int arg, int current);
const char* portSlPartnerMsg(const char* tag);

/* party_bomhei.c: a bomb rock (MOBJ_BombRock or a CASE_COND_BOBBERY wall) within reach of x, y, z */
int portBomheiRockNear(float x, float y, float z, float reach);
/* A friend's field move reached a foe: the next field check opens the battle with his firstStrike */
int portSlFirstStrike(struct NpcEntry* npc, struct BattleWeapon* w);
struct NpcEntry* portSlStrikeFind(float x, float y, float z, float reach); /* the nearest foe a strike can open on */
struct NpcEntry* portSlFieldTouch(struct NpcEntry* npc, unsigned* kind); /* npcdrv.c's fbatEncountCheck */
struct BattleWeapon* portSlFirstAttackWeapon(int type);                   /* battle_seq.c: NULL the game's own */

/* luigi_model_pc.c: 1 if this release's c_lp_* files are the ones the friends' animations fit (else the feature is
 * off and its setting greyed); portLuigiFriendsModels merges them in, once, when the setting is first on */
int portLuigiFriendsFit(void);
void portLuigiFriendsModels(void);
/* a friend's pose drawn with one of its groups grown (animdrv's draw, as the big-heads toggle): none now, always 0
   (Screamy's O_2 eye grow retired for an authored clip). data: the AnimationPoseData drawn, posNow its pose's
   vertices now, animId its animation; 1, *scale and the pivot (the group's own middle) when it is one */
int portLuigiGroupScale(const void* data, const void* posNow, int animId, int groupId, float* scale, float pivot[3]);

/* Icon overrides (luigi_faces_aurora.c) */
void portSlFriendIconForce(int friendId);
int portSlFriendIconOverride(unsigned int iconId, void* texObj);

/* Pose alias for friend models (animdrv.c / sl_models) */
const char* portSlPoseAlias(const char* file, const char* name);
/* the friend's own pose for a host pose the host's field code asks for (Koops's PNK_K_2 -> Torque's F_3), or its
   stand-in until his model has it (A_1A); NULL: not in the table (portSlPoseAlias uses it for every c_lp_ model) */
const char* portSlHostPose(int friendId, const char* hostPose);
/* want if poseId's model has it, else fallback (a new pose coded before its animation is in the pack) */
const char* portSlPoseOr(int poseId, const char* want, const char* fallback);

#ifdef __cplusplus
}
#endif

#endif
