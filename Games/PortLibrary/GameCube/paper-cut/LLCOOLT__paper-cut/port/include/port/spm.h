#ifndef PORT_SPM_H
#define PORT_SPM_H

/* Link your Super Paper Mario (Enhancements > Super Paper Mario; port/src/common/spm_pc.c,
 * port/settings/features/spm_link.cpp; a Lab, "spm_link"). The player picks what their own tools made of their
 * own disc: a Dolphin-extracted folder, or an RVZ or WIA file (port/include/port/wii_disc.h). A plain .iso or
 * .wbfs is refused: its data is encrypted, and Paper Cut never decrypts, holds or asks for a key.
 *
 * As with Paper Mario 64's link: identified by its game ID (R8PE01 US, R8PP01 Europe, R8PJ01 Japan, R8PK01
 * Korea) or, for a folder without its sys, by a file every release has (rel/relF.bin); read where it is, on this
 * device only. What Paper Cut keeps is under <user>/spm/: source.txt (where it is) and tracks.txt (which of its
 * tracks plays for which of the game's, the player's to change). Nothing from the disc is copied there, uploaded
 * or shipped; unlinking deletes source.txt. Every feature reads through here and is off without a link.
 *
 * Its music: Settings > Audio > Soundtrack "Super Paper Mario's" ("spm_music" 1) plays its BRSTM streams
 * (port/include/port/brstm.h) in place of the game's field and battle tracks; scenes, jingles and fanfares stay
 * the game's, but for a chapter's start (its level-start fanfare). Some places play their own match (spm_pc.c
 * kPins): Petal Meadows the Bitlands, Glitzville Sammer's Kingdom and the Glitz Pit's arena a Sammer Guy duel,
 * the Moon Outer Space, the X-Naut Fortress the Whoa Zone, the Palace of Shadow Castle Bleck (its depths In the
 * Darkness); Bowser's fights its Bowser Battle. */

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The link (portSpmLinkPath's outcome) */
enum {
    PORT_SPM_LINKED,
    PORT_SPM_NOT_SPM = 100, /* a Wii game's, but not Super Paper Mario (beside wii_disc.h's WII_DISC_*) */
    PORT_SPM_ONLINE,        /* not while playing online */
};

/* Linked now: 1. Its release ("US", "Europe", "Japan", "Korea", "" unknown: a folder without its sys) */
int portSpmLinked(void);
const char* portSpmRegion(void);
const char* portSpmGameId(void);
/* "Dolphin folder", "RVZ", "WIA" (English) */
const char* portSpmKindName(void);
/* What the player picked ("" none) */
const char* portSpmSource(void);
/* Link path (a folder, an RVZ or WIA file, a content:// URI): its outcome above or a WII_DISC_* code; why gets
 * the English words for it (portTr them). Linking again replaces the link. */
int portSpmLinkPath(const char* path, char* why, size_t whySize);
/* 1 if path would link as Super Paper Mario (its game ID, R8P*; a folder without one: rel/relF.bin): what the
 * Start menu lists as found, never another game's disc. Opens it, so not every frame. */
int portSpmIsCandidate(const char* path);
/* Unlinked: source.txt deleted. tracks.txt stays (the player's own choices). */
void portSpmUnlink(void);
/* Linked at start from $TTYD_SPM_SOURCE (tests: a path, or "unlink"), else from source.txt */
void portSpmInit(void);

/* What is in it */
int portSpmFileCount(void);
int portSpmModelCount(void); /* files under /a/ */
/* Its files' paths ("/a/x"), i < portSpmFileCount() */
const char* portSpmFilePath(int i);

/* Its music: the BRSTM streams found, by name (the file's, without .brstm), and the game's track each plays
 * for (a BGM id, 0 none) */
int portSpmTrackCount(void);
const char* portSpmTrackName(int i);
int portSpmTrackBgm(int i);
/* "spm_music" on and linked */
int portSpmMusicOn(void);
/* music_pc.c: the stream for BGM id in room map (gp->currentMapName: tracks.txt's "@place" lines) when Super Paper
 * Mario's soundtrack is on, else 0: its path ("spm:<path>", what portSpmMusicOpen takes and a save state keeps)
 * into path and its name into name */
int portSpmMusicFor(int id, const char* map, char* path, size_t pathSize, char* name, size_t nameSize);
/* 1 if path is one of these ("spm:...") */
int portSpmIsMusicPath(const char* path);
/* The player's own file names for stream (a stream's name, as portSpmTrackName gives it; docs/SOUND.md): named, the
 * stream's own name if it has one (a boss's theme, SPM_FRACKTAIL_BATTLE; a place's, SPM_THE_BITLANDS), else "";
 * plain, SPM_ and the stream's name in capitals (SPM_MAP_STG6_44K_LP). A file of either name in the music folder
 * plays in place of the stream. Any thread (a fixed table). 0 for no stream. */
int portSpmMusicFileNames(const char* stream, char* named, size_t namedSize, char* plain, size_t plainSize);
/* the named ones: how many, and the i-th's file name (*stream: its stream's name, or the start of it for a boss) */
int portSpmMusicFileNameCount(void);
const char* portSpmMusicFileNameAt(int i, const char** stream);

/* A file of it read whole, malloc'd (free it), LZ77-compressed ones decompressed; NULL if it isn't there, can't
 * be read or is past max. path as the game names it ("a/e_mario", "/sound/x.brstm"). Any thread. */
void* portSpmLoad(const char* path, size_t max, size_t* size);
/* n bytes of path at off (the music's reads; not decompressed). Any thread. */
size_t portSpmReadAt(const char* path, unsigned long long off, void* buf, size_t n);

/* Its own text: key's value in its msg/<language>/global.txt (the game's language: gp->language, 0 Japanese ..
 * 5 Italian; else the first language the disc has), as the disc has it (its encoding); NULL none. Main thread. */
const char* portSpmText(const char* key, int language);

/* Its models (port/src/common/spm_models_pc.c): a/<spmName> and its texture handed to the game as a/spm_<spmName>
 * (as gets that name), checked first; 1 done (or done already this run), else 0 and why. "<model>@<map>/<texture>":
 * a bare rig (OFF_door*) dressed with TTYD's own picture m/<map>/t <texture>, read from the disc at run time, given as
 * a/spm_<model>_<texture> */
int portSpmModelInstall(const char* spmName, char* as, size_t asSize, char* why, size_t whySize);
/* a/<spmName>'s animation names as the file has them (its table at 0x1AC, in order), into names (max of nameSize
 * bytes each), and its bounding box (min xyz, max xyz; NULL skips it): how many, -1 not there. Reads the disc. */
int portSpmModelAnims(const char* spmName, char* names, int max, int nameSize, float bbox[6]);
/* An SPM model's gear (m, size bytes, in place) that its own game shows and hides from code only, visible in the
 * file (the heroes' space helmet "Sp_boushi|all" and sprout "Kinome|all"): hidden by default, as nothing of ours
 * would ever hide it. How many groups were hidden. */
int portSpmModelHideGear(unsigned char* m, size_t size);
/* a/<spmName> was handed to the game with animations of ours (spm_models_pc.c's packs: Mr. L's, Play as Luigi's
 * hammer swings on a/e_dark_luigi); 0 before it is or if its pack didn't fit the player's disc */
int portSpmModelPacked(const char* spmName);
/* Each frame (system.c): $TTYD_SPM_MODEL's model beside Mario */
void portSpmModelsFrame(void);

/* Its Pixls beside Mario (port/src/common/spm_pixls_pc.c, a Lab "spm_pixls"): the one picked ("spm_pixl": 0
 * none, 1 Tippi .. PORT_SPM_PIXLS) follows Mario in the field, drawn from the linked disc's model by the game's
 * own animation driver; hidden in battle, in long scenes and with the Lab off. Each frame (from
 * portSpmModelsFrame). Tattle: the field Tattle's target (party_kuribo.c), xyz its position: Tippi floats over
 * to it while Goombella speaks. Names: pixl i (1..), English. */
#define PORT_SPM_PIXLS 13
void portSpmPixlsFrame(void);
void portSpmPixlTattle(const float* xyz);
const char* portSpmPixlName(int i);

/* Its Pixls as battle partners (port/src/common/spm_pixl_party_pc.c, a Lab "spm_pixl_partners"): the one picked
 * ("spm_pixl_partner": 0 none, 1 Tippi .. 13 Tiptron) fights in the place of a TTYD partner
 * (portSpmPixlHost: party.h's id, 0 none), with that partner's moves, drawn as the Pixl. portSpmPixlPartner: the
 * one out now (Lab on, linked, not a replay), else 0. Its moves are a table per Pixl and per move slot: the
 * partner's own today; portSpmPixlMoves (battle_seq_command.c, after the partner's list is made from index from)
 * puts a Pixl's own in its slot's place, and portSpmPixlMovesCustom is 1 while any of the one out is its own (it
 * changes play). portSpmPixlPartyStandIn (luigi_pc.c, drawing): the Pixl's pose to draw for the partner's pose, or
 * -1; its scale (1: its own Super Paper Mario size beside Mario, as the field's Pixl) and how high it floats (model
 * units, up the unit's own axis: its middle at the partner's, so the cursor, numbers and commands placed by the
 * partner's height stay by it). Each frame: portSpmPixlPartyFrame (from portSpmModelsFrame). */
#define PORT_SPM_PIXL_MOVE_SLOTS 4
struct BattleCommand;
int portSpmPixlPartner(void);
int portSpmPixlHost(int i);
const char* portSpmPixlHostName(int i); /* the partner's name, the game's own text */
const char* portSpmPixlDiscName(int i); /* the Pixl's name in the linked disc's text, NULL none */
void portSpmPixlMoves(struct BattleCommand* cmd, int from, int* num, int unitKind);
int portSpmPixlMovesCustom(void);
/* The Pixl party (0.6.0, a Lab "spm_pixl_party", Experimental): a Pixl in every partner's place, in the field and in
 * battle ("spm_pixl_on_<host>", host 1 Goombella .. 7 Ms. Mowz, party.h's ids: 0 the partner itself, k its k-th
 * Pixl: portSpmPixlNthOn; 1, its first, by default). The partner's own field code runs unchanged, drawn as the
 * Pixl, so every gate stays passable. portSpmPixlPartyOn: the Lab on, linked, not a replay. portSpmPixlOnHost: the
 * Pixl (1..) in host's place in the party now, 0 none (a Paper Mario 64 partner worn there wins). With the Lab off,
 * "spm_pixl_partners" works as before (battle only, one Pixl). portSpmPixlMenuName: the name the menus show for
 * host's place (the party menu, the partner wheel, the battle's Change Partner list), NULL: the partner's own.
 * portSpmPixlPartyTattle (from portSpmPixlTattle): Goombella's field Tattle with her Pixl out, which floats over to
 * the one tattled; 1 if so.
 * portSpmPixlPartyStandIn (luigi_pc.c, drawing): the Pixl's pose to draw for the partner's pose, -1 (the partner as
 * itself) or PORT_SPM_PIXL_HIDDEN (nothing: its stand-in is made next frame); its scale (1: its own Super Paper
 * Mario size beside Mario), how high it floats (model units, up the pose's own axis: its middle at the partner's, so
 * the cursor, numbers and commands placed by the partner's height stay by it), a move in the world's units (the
 * Tattle), and field 1 for the field partner (also drawn in the third stage, as the game's field models are). Each
 * frame: portSpmPixlPartyFrame (from portSpmModelsFrame), never while drawing. */
#define PORT_SPM_PIXL_HIDDEN (-2)
int portSpmPixlPartyOn(void);
int portSpmPixlOnHost(int host);
/* A party slot's own Pixl (src/party.c's partyPtrTbl, 0 .. PORT_PARTY_SLOTS - 1; second_player_pc.c each field frame,
 * as pm64.h's portPm64SlotLook): a co-op player's companion drawn as Pixl which (a copy: on its partner's model only,
 * draw only, never the party's choice), -1 none (the partner as itself, whatever its place wears), 0 as before (the
 * partner out with Mario wears its place's; any other entry none) */
void portSpmPixlSlotLook(int slot, int which);
/* An online co-op guest's ghost of the host's follower or companion (statesync_ghost_pc.c), the host's word naming
 * it Pixl which: the Pixl's stand-in pose to draw for the ghost's pose, PORT_SPM_PIXL_HIDDEN (made next frame: draw
 * nothing) or -1 (the partner as itself); its scale and lift as portSpmPixlPartyStandIn's. Asked each frame drawn. */
int portSpmPixlGhostStandIn(int poseId, int which, float* scale, float* lift, float move[3]);
/* the Pixl fighting in host's place in a battle: the party's (spm_pixl_party), else the one battle-only Pixl
 * (spm_pixl_partner); 0 none. pixl_battle_pc.c's guards read this, not the party's alone */
int portSpmPixlInBattle(int host);
int portSpmPixlCountOn(int host);
int portSpmPixlNthOn(int host, int k);
/* the Pixls' settings (spm_pixl, spm_pixl_partner, spm_pixl_on_<host>) declared, once: by the Link Super Paper Mario
   form and on first use, so they are there headless too */
void portSpmPixlDeclare(void);
/* settings.txt read: a file from before the Pixls' spread (Thudley to Bobbery, Cudge to Vivian) has its Koops pick
   moved, once (both backends' settings loads) */
void portSpmPixlSpreadCarryOver(void);
/* evt_pouch_party_join: host (party id) just joined; it is itself, never its Pixl, until Mario leaves the room (and
   through its primer's story span: spm_pixl_party_pc.c) */
void portSpmPixlJustJoined(int host);
const char* portSpmPixlMenuName(int host);
/* the Party tab's move in slot k for host's place: a Pixls v2 Pixl's own, else hostMove */
struct BattleWeapon* portSpmPixlMenuWeapon(int host, int k, struct BattleWeapon* hostMove);
/* A menu line about host's place (Merlon's and Chet Rippo's rank help) with the Pixl in it named where the line
 * names the partner (each whole word of the partner's name, the game's text); text itself when no Pixl is there or
 * the line doesn't name it. The Pixl's rank is its place's: the partner's own party data, so Merlon's Shine Sprites
 * raise it, saves keep it and online sends it as before. Valid until the next call. */
const char* portSpmPixlMenuText(int host, const char* text);
const char* portSpmPartnerName(int host); /* the partner's own name, the game's text (Yoshi's, the one given) */
int portSpmPixlPartyTattle(const float* xyz);
int portSpmPixlPartyStandIn(int poseId, float* scale, float* lift, float move[3], int* field);
void portSpmPixlPartyFrame(void);
/* Pixls v2 (pixl.h): the transform on top of the Pixl drawn for poseId (luigi_pc.c, after its lift), 0 none */
int portSpmPixlPartyFx(int poseId, float mtx[3][4]);
/* Tippi and Tiptron (Super Paper Mario's 3D butterflies, not paper): the turn about Y on top of mtx (the place's world
 * matrix; rotY the place's draw turn) that shows their wings to the camera, turned the way the partner faces;
 * 1 then, and the stand-in is drawn with no paper turn of its own (its turn still stepped: animPoseGetPeraEnd) */
int portSpmPixlPartyTurn(int poseId, float (*mtx)[4], float rotY, float out[3][4]);
/* A Pixl's own icon for a partner's (portIconTexOverride): the HUD's partner face (ICON_1A4 ..: with its HP heart) or
 * the partner lists' picture (ICON_155 ..) of the partner whose place a Pixl wears, made from the linked disc's
 * wicon.tpl, a *w x *h GX RGBA8 texture; NULL: the game's own. */
const void* portSpmPixlIcon(unsigned iconId, int* w, int* h);
/* A list's row drawn as one Pixl's picture (the wheel's Pixl set, the battle's Change Partner rows): which (1..)
 * while set; otherwise a list picture (ICON_155 ..) is its partner's own whatever is worn (0.7.0 playtest 3: a plain
 * list showed the Pixl worn in a place on its partner's row). The HUD's face shows the one worn, except at -1 (a
 * named partner's own face, PORT_ICON_OWN_FACE). portSpmPixlIconForced: the one set now. */
void portSpmPixlIconForce(int which);
int portSpmPixlIconForced(void);

/* The looks a partner's place cycles through, as the Paper Mario 64 partners cycle (the Party tab's Y, the Partner
 * wheel, the battle's Change Partner): 0 the partner itself, 1..8 a PM64 partner on it (port/pm64.h), PORT_LOOK_PIXL
 * + i Pixl i. A Pixl is there (portSpmPixlAvailable) once its partner has joined, with the Pixls switch on and Super
 * Paper Mario linked, and (by default) its boss beaten: below. portPartnerLookNext: the look after the one worn now (-1 no other);
 * portPartnerLookWear puts one on (a PM64 partner's in the save's GSW as before, a Pixl's in spm_pixl_on_<host>).
 * portSpmPixlWear(host, which): Pixl which on host, 0 none. The wheel's Pixls are PORT_PIXL_WHEEL_BASE + i
 * (after the PM64 partners' PM64_WHEEL_BASE + p; under the second screen's 32), portSpmPixlWheelChoice takes one
 * (portQuickSwapPoll). */
#define PORT_LOOK_PIXL 100
#define PORT_PIXL_WHEEL_BASE 17
int portSpmPixlAvailable(int which);
/* How the Pixls join (won from their bosses is the main way), as the Paper Mario 64 partners do
 * (pm64.h portPm64JoinByBoss): "spm_pixl_join" 1 (the default) each Pixl once its partner has joined AND its Super
 * Paper Mario boss in Star Haven is beaten (spm_bosses.h: that boss's first win, GSW SPM_BOSSES), 0 with its partner;
 * "spm_pixl_met_all" 1 over it: with its partner, without the notices. One that has joined (GSWF PIXL_JOINED: in the
 * other mode, or a save from before this) stays. With the bosses off ("spm_bosses") they join with their partners.
 * portSpmPixlJoinByBoss: 1 while that rule holds; portSpmPixlBoss: Pixl which's boss (spm_bosses.h's PORT_SPMB_*);
 * portSpmPixlMet: joined on this file; portSpmBossPixls: the Pixls a boss's win frees (1 or 2, kBossOf's order);
 * portSpmBossBrings: those of them still waiting on it now (their partner joined or not: the badge over its head);
 * portSpmPixlFileLoaded: a save loaded (the file select, a save warp), for its first look (portPracticeFileLoaded).
 * Each joining is told once Mario is free ("<Pixl> joined too!", portSpmPixlsNoticeFrame), unless from the start. */
int portSpmPixlJoinByBoss(void);
int portSpmPixlBoss(int which);
int portSpmPixlMet(int which);
int portSpmBossPixls(int boss, int out[2]);
int portSpmBossBrings(int boss, int out[2]);
void portSpmPixlFileLoaded(void);
/* a Pixl standing in an unrecruited partner's slot joined (members_pc.c): marked, logged and told once */
void portSpmPixlStandInJoin(int which);
/* Pixl which's picture (the partner lists' one, from the disc's wicon.tpl), a *size x *size GX RGBA8 texture; NULL
 * none */
const void* portSpmPixlFace(int which, int* size);
void portSpmPixlWear(int host, int which);
int portPartnerLookNow(int host);
int portPartnerLookNext(int host);
/* every look host's place has now, in the cycle's order (looks[0] the partner itself): their count (0: no place) */
#define PORT_LOOKS_MAX 24
int portPartnerLooks(int host, int* looks, int max);
/* The Party tab's looks row (win_party.c) as drawn last: look k's name's middle (k from 0, on the page shown; -1
 * the row's label, -2 its next page's arrow) in the 2D units, for a test's click or tap (flows_pc.c's
 * "hint:look:N"); 0 when the row or that one isn't up */
int portPartyLookAt(int k, float* gx, float* gy);
/* The Pixls with the player now (portSpmPixlAvailable's count; -1 with no save in play, nothing linked or the
 * Pixls off): Your games' "Pixls: N with you" line */
int portSpmPixlsWithYou(void);
/* the field's "The Pixls are here" notice, once ever, then once per partner as its Pixls get ready (portSpmPixlPartyFrame calls it) */
void portSpmPixlsNoticeFrame(void);
void portPartnerLookWear(int host, int look);
const char* portPartnerLookName(int host, int look);
int portSpmPixlWheelChoice(int arg, int current);
/* The Start menu's Party tab (win_party.c): portSpmPixlMenuOpen when the menu makes a partner's model (host: party.h's
 * id) makes the Pixl's in its place, portSpmPixlMenuClose frees it with the partner's, and portSpmPixlMenuDraw draws
 * the Pixl in place of the partner's model (mtx the model's, on the menu's camera; walking while selected); 1 if it
 * was. */
void portSpmPixlMenuOpen(int poseId, int host);
void portSpmPixlMenuOpenFor(int poseId, int which);
void portSpmPixlMenuClose(int poseId);
int portSpmPixlMenuDraw(int poseId, float (*mtx)[4], int selected);
/* The second screen's menu (port/companion_menu.h): Party tab slots of its own in own (portSpmPixlMenuSlotsSize
 * bytes), swapped in around its frames (in 1: in, 0: out, -1: own emptied); portSpmPixlMenuSlotsFree: those slots'
 * Pixls released (its menu closed or opened again), as luigi.h's portLuigiCompanionSlots. */
unsigned long portSpmPixlMenuSlotsSize(void);
void portSpmPixlMenuSlots(void* own, int in);
void portSpmPixlMenuSlotsFree(void);
/* Pixl which's own model file (an animPoseEntry name), made from the linked disc as the field's are; NULL when it can't
 * be (the partner wheel's preview, port/include/port/wheel_preview.h) */
const char* portSpmPixlModelFile(int which);
/* Pixl which's icon from the linked disc (wicon.tpl; Tiptron's Tippi's in grey) as a sticker for the remake's partner
 * ring (pm64.h portStickerFromPicture): size x size straight RGBA8. 1 made */
int portSpmPixlSticker(int which, int size, unsigned char* rgba);
/* The Pixls' animation speed (spm_pixl_party_pc.c): their stand and move loops (S_, W_, R_, N_, T_) at
 * PORT_SPM_PIXL_LOOP_RATE of Super Paper Mario's own speed, slower again where a beat would still be over in fewer
 * than PORT_SPM_PIXL_BEAT drawn frames; everything else (moves, once-played) at SPM's own.
 * portSpmPixlLoopSlowed: whether an animation of that name is slowed (loops: it loops); portSpmPixlLoopRate: the rate
 * animation anim (its index) of a model's file plays at (1: not slowed). portSpmPixlSetAnim plays anim
 * on a Pixl's game pose (animPoseSetAnim), at its rate for the partner's hostRate, a loop following another going on
 * from the same point of its own; portSpmPixlRate keeps the rate each frame (hostRate changed: the frame it's at
 * kept). plain 0: a script's override, never slowed nor carried. */
#define PORT_SPM_PIXL_LOOP_RATE 0.5f
#define PORT_SPM_PIXL_BEAT 18.0f
struct AnimationPoseData;
int portSpmPixlLoopSlowed(const char* name, int loops);
float portSpmPixlLoopRate(const struct AnimationPoseData* d, int anim);
void portSpmPixlSetAnim(int pose, const char* anim, float hostRate, int plain);
void portSpmPixlRate(int pose, float hostRate, int plain);
/* the Following Pixl's (spm_pixls_pc.c, which 1..): its loops measured as the stand-ins' are, "follow" (the rate
   rows, pixlrate_follow_*); after its animPoseMain each frame */
void portSpmPixlFollowRateWatch(int pose, int which);
/* the Party tab's help for host's place with a Pixl in it: what it does there (its partner's field ability), a
 * message tag; NULL: the partner's own */
const char* portSpmPixlPartyHelp(int host);
/* the same for a Pixl by its own number (1..PORT_SPM_PIXLS), the one on the Party tab's page whoever is worn */
const char* portSpmPixlPartyHelpFor(int which);
/* the battle Change Partner list's help for it: the first sentence of what it is (the list's box has two lines) */
const char* portSpmPixlBattleHelpFor(int which);

/* Standalone members (pixl_units_pc.c, members.h) */
void portPixlUnitsInit(void);
int portSpmPixlMemberMoves(int which, int rank, struct BattleWeapon** out, const char** names, int max);
const char* portSpmPixlMenuNameByIndex(int which);

#ifdef __cplusplus
}
#endif

#endif
