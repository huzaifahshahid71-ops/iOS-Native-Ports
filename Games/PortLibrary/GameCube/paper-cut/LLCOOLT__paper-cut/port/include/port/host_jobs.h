/* The host partners' field jobs, done by whoever wears the host's slot (port/src/common/host_jobs_pc.c).
 *
 * A slot is "worn" when the partner out with Mario has the host's party id but is not the host: a Super Paper Mario
 * Pixl (port/include/port/pixl.h) or one of Luigi's partners (port/include/port/superluigi.h): portMemberWorn(slot)
 * is a Pixl or a Luigi member (port/members.h 16..34). The story's checks
 * (bomb walls, shell switches, gusts, Vivian's hide, Tattle) only ever read the partner entry, so each job here runs
 * the game's own code on the wearer's entry: the story can be finished with the hosts off the party. The Pixl
 * emitters (pixlEmit*) are thin callers of the same gating, so a Pixl and a friend open the same gates. */
#ifndef PORT_HOST_JOBS_H
#define PORT_HOST_JOBS_H

#ifdef __cplusplus
extern "C" {
#endif

struct PartyEntry;

/* the partner entry out with Mario when its slot (1 Goombella .. 7 Ms. Mowz) is worn by a Pixl or a Luigi friend,
   else NULL (the host itself out, another slot out, a battle) */
struct PartyEntry* portHostWornEntry(int slot);

/* Bobbery: a blast at the entry's place. The game's own check (party_bomhei.c check_front), then the room's
   CASE_COND_BOBBERY walls within 90 across and 80 up or down (the Pixls' reach), a bomb rock map object or wall
   case given way as Bobbery's blast gives it, and the field's foes in it (fbatSandersBombTriggerOn: a first strike).
   playGameEffect 1: Bobbery's sound, effect and quake too; 0: the caller draws its own (the long quake still plays
   when something gave way). 1 if a wall or rock gave way */
int portHostBlast(struct PartyEntry* p, int playGameEffect);

/* Koops: the host's own nokonoko_use on the wearer's entry, one frame of it (shell physics, holding a switch down,
   items fetched, switches and blocks struck, foes): call it as the use_func each frame the move runs. The host's
   poses come through portSlHostPose's table. portHostShellPost is the host's post function, for the wearer's */
void portHostShellUse(struct PartyEntry* p);
void portHostShellPost(struct PartyEntry* p);

/* Flurrie: one frame of the real gust (party_cloud.c portCloudBlowFrame) from p facing dir (a display angle, as
   PartyEntry.displayDirection); blowing 0 ends it (sound, effect and work freed). While it blows, the game's gust
   getters (cloudGetHitBreathout, cloudGetBreathPower, cloudGetBreathDir, cloudGetBreathDist) answer from it, so
   evt_cloud.c peels and blows its pieces as Flurrie's gust does and npcdrv.c's gust moves the field's foes. A gust
   not fed for two frames ends by itself */
void portHostGustFrame(struct PartyEntry* p, float dir, int blowing);

/* Vivian: the host's own vivian_use on the wearer's entry, one frame of it (Mario sinks, vivianGetStatus answers 2:
   fire bars, NPCs' sight, the bom/las/moo/usu checks). Vivian's shadow tail is not drawn for a wearer */
void portHostHideUse(struct PartyEntry* p);

/* Goombella: the field Tattle of the NPC Mario faces (fbatNpcTalkCheck, then the nearest faced NPC), else the map
   object he is at, else the room (kuribo's own pre_kurio_use: the game's messages, the Tattle Log's "heard"), in the
   party's speech balloon; Mario held while it reads. 1 if it began (a wearer in Goombella's slot out, the field
   free). portHostTattleBusy: 1 while its text is up. pixlEmitTattle is this */
int portHostTattle(void);
int portHostTattleBusy(void);
/* the same Tattle by any Goombella-slot entry p: Mario's partner out (as portHostTattle, worn or not), or a co-op
   companion's entry (players 3 and 4: its own Tattle, coop_abilities.h portCoopHelperTattle). 1 if it began */
int portHostTattleAs(struct PartyEntry* p);
/* where that Tattle's NPC stands (its middle, as drawn), the one portHostTattle reads: 1 if there is one */
int portHostTattleSpot(float at[3]);
/* the wearer's own words for a field Tattle: voice(tag, npc) gives the message tag to print instead of the game's
   tag (npc: the NPC tattled, else NULL: a map object's or the room's), or tag itself; NULL: the game's words */
struct NpcEntry;
void portHostTattleVoiceSet(const char* (*voice)(const char* tag, struct NpcEntry* npc));
const char* portHostTattleVoice(const char* tag, struct NpcEntry* npc);
/* the same from a script, blocking it until the text is closed: CALL(evt_host_tattle, LW(n)) (LW(n): 1 if one
   ran). A C use_func that must wait polls portHostTattleBusy() each frame instead (the game can't wait inside a
   frame) */
struct EventEntry;
int evt_host_tattle(struct EventEntry* event, int isFirstCall);

/* Yoshi: the host's own yoshi_use on the wearer's entry, one frame of it (the mount, the ride's speed, the flutter
   held on A over a gap, the dismount: party_yoshi.c's own code); call it as the use_func each frame the ride runs.
   The host's poses (PYS_*) come through the wearer's pose alias (Patty: portSlPattyPoseAlias). Mario's partner
   entry only: a co-op companion's carry is coop_abilities' (1 ran, 0 not this entry) */
int portHostRideUse(struct PartyEntry* p);

/* a host's target within r of xyz that the host's field job would act on now; host = party id:
     1 Goombella: an NPC or foe Mario faces (within 60 degrees)
     2 Koops:     a switch, block (a map object a partner's action hits) or item along Mario's facing, before a wall
     3 Bobbery:   a bomb wall or bomb rock
     4 Yoshi:     a flutter gap along Mario's facing: the floor drops away (no floor within 60 below) for wider than a
                  jump (64) and comes back at about his height (up to 30 lower, 20 higher) before r; at[]: its middle
     5 Flurrie:   a blow-away piece still waiting for its gust
     6 Vivian:    a room whose story reads her hide (fire bars, sight gates: bom, las_04/05, moo_00, usu)
   1 with its spot in at[3] (may be NULL), else 0 */
int portHostTargetNear(int host, const float xyz[3], float r, float at[3]);

/* the X button's glyph over Mario (the player's own controller, keyboard or touch picture: ui_kit's {X}) while the
   partner out is in slot and hasTarget() answers nonzero: 1 "X", 2 "Hold X". One per slot (a later call replaces
   it; NULL removes it). Shown only while Mario is free to press it (field, standing or walking, no script) */
void portHostPromptRegister(int slot, int (*hasTarget)(void));

/* ---- Who is really out. A friend on a host's engine keeps the host's party id, so the game's own
 * "is Flurrie out / is her gust blowing" code took Hayzee for Flurrie (the Boggly Woods crash, 520193917). The
 * game's checks ask these instead of the entry's id or use motion:
 *   identity ("is the real Flurrie out": an NPC's line for her, a story beat credited to her): RealId / IsHost /
 *     TalkId; a Luigi friend is never his host there
 *   ability state ("is a gust blowing, a shell held, Mario hidden, Yoshi ridden, a blast going off"): the host's
 *     getters (vivianGetStatus, nokonokoGetStatus, yoshiGetStatus, bomheiGetStatus, cloudGet*, christineGetStatus,
 *     nokonoko_holdItem) answer neutral while HostStateMasked: a friend's own move (song, Look, Tune-up, Hop, Ink
 *     Squirt) or a held job never reads as the host's ability; the host's job he does (allowed once his host has
 *     joined: luigi_join.h portLuigiHostJobAllowed; always for a script's use) runs the host's own code and answers
 *     as the host's.
 * Pixls and Paper Mario 64 partners on an engine stand in for the host by design (members.h): unchanged here. */

/* the member really on entry (port/members.h ids): Mario's field partner's worn member (29..34 one of Luigi's
   partners, 8..28 a PM64 partner or a Pixl), else the entry's own party id (a co-op companion, a battle); 0 NULL */
int portFieldPartnerRealId(const struct PartyEntry* entry);
/* 1 when entry is its host partner itself (Flurrie, not Hayzee on her engine) */
int portFieldPartnerIsHost(const struct PartyEntry* entry);
/* 1 when one of Luigi's partners is on entry (Mario's field partner wearing a Luigi member) */
int portFieldPartnerIsLuigi(const struct PartyEntry* entry);
/* 1 while entry's use runs its host's field job through the host's own code (a script's use; Torque's shell,
   Hayzee's belt, Screamy's Shade, Patty's ride, Jerry's blast: PortSlFriend.hostJob), or entry isn't a friend's */
int portFieldHostJobRunning(const struct PartyEntry* entry);
/* 1 when the host's ability-state getters answer neutral for entry: a Luigi friend in use on his own move or a held
   job, not the host's job */
int portFieldHostStateMasked(const struct PartyEntry* entry);
/* scripts' identity checks (evt_mario_get_party_talk): Mario's partner's party id, or the friend's member id (29..34)
   while one of Luigi's partners is out (no partner's case matches him); 0 none */
int portFieldPartnerTalkId(void);

/* the hooks (cloud getters, the frame), once; portLuigiPartnerRegister calls it */
void portHostJobsRegister(void);

#ifdef __cplusplus
}
#endif

#endif
