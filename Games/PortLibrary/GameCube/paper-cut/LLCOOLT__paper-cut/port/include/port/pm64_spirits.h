#ifndef PORT_PM64_SPIRITS_H
#define PORT_PM64_SPIRITS_H

/* The Star Spirits' powers as Specials (port/src/common/pm64_spirits_pc.c; ballot 2, #77): with the player's own
 * Paper Mario 64 ROM linked and the setting "pm64_spirit_moves" on (the default), the seven Star Spirits lend Mario
 * their Paper Mario powers as extra Special moves, paid with TTYD's Star Power. Each is learned with a Crystal Star:
 * the Diamond Star brings Eldstar's Refresh, the Emerald Star Mamar's Lullaby, the Gold Star Skolar's Star Storm, the
 * Ruby Star Muskular's Chill Out, the Sapphire Star Misstar's Smooch, the Garnet Star Klevar's Time Out and the Crystal
 * Star Kalmar's Up & Away. They sit at the end of the battle's Special list, each with its Spirit's face (a sticker
 * of its battle sprite, from the ROM) as its icon.
 *
 * Each plays as PM64's Star Spirit powers do, in TTYD's slower, eased motion: the Specials' opening (the camera,
 * Mario stepping up, the crowd, stardust), then the Spirit flies in on its own animated battle sprite from the ROM
 * (in TTYD's paper look), hovers by Mario, casts, and its power's show plays over the stage
 * (pm64_spirit_show_aurora.c: stars raining on every enemy, a glow on the healed, a wash over the stage, the enemies
 * sent spinning up and away) with the effect of the TTYD item closest to it under it (Shooting Star's stars, Sleepy
 * Sheep's flock, Stopwatch's clock, Ice Storm's wind, the heal's hearts); then the Spirit leaves. With the sound
 * effects linked too (pm64_sfx), the Spirit's own sounds play over them. Nothing of the ROM is in Paper Cut: the
 * faces, sprites and sounds are read from the player's ROM on the device; the show's glows, stars and notes are
 * drawn in code.
 *
 * Off online (state sync knows only the game's own menus) and in versus fights. No save words: what is learned
 * follows the Crystal Stars the file has. */

#ifdef __cplusplus
extern "C" {
#endif

struct BattleCommand;

#define PM64_SPIRITS 7
/* the Spirits' icons (icondrv.c draws Sweet Treat's frame, portIconTexOverride the Spirit's face) */
#define PORT_ICON_PM64_SPIRIT_BASE 0x7E40

/* the setting, a ROM linked, offline and no versus fight */
int portPm64SpiritsOn(void);
/* Spirit k (0 Eldstar .. 6 Kalmar) is learned now (on, and its Crystal Star had) */
int portPm64SpiritLearned(int k);
/* how many are learned now */
int portPm64SpiritsLearned(void);
/* the Spirit (0..6) whose move weapon (a BattleWeapon) is, -1 none */
int portPm64SpiritOf(const void* weapon);
/* Spirit k's move's weapon (built on first use), for tests ($TTYD_AUTO_PICK "spirit:k") */
void* portPm64SpiritWeapon(int k);
/* battle_seq_command.c: appends the learned Spirits' moves to the Special list (type 4) after the game's own */
void portPm64SpiritsAddAfter(struct BattleCommand* cmd, int type, int* num, int j); /* after Crystal Star j's row */
void portPm64SpiritsListDone(struct BattleCommand* cmd, int type, int num); /* logs + checks the finished list */
/* msgdrv.c msgSearch: the moves' names and help (pc_spirit_*), or NULL */
const char* portPm64SpiritsMsg(const char* tag);
/* icondrv.c / luigi_faces_aurora.c: the frame a Spirit icon draws with (iconId itself when it isn't one), and its
 * picture (a GX RGBA8 texture, *w x *h), NULL when it isn't one or can't be made */
unsigned portPm64SpiritIconBin(unsigned iconId);
const void* portPm64SpiritIcon(unsigned iconId, int* w, int* h);
/* English (portTr them): Spirit k's name ("Eldstar") and its move's ("Refresh") */
const char* portPm64SpiritEnglish(int k);
const char* portPm64SpiritMoveEnglish(int k);

/* The show the move's script runs (its spirit_show calls) and the Aurora build draws (pm64_spirit_show_aurora.c);
 * the headless build keeps it unseen. */
enum {
    PM64_SHOW_NONE,   /* nothing */
    PM64_SHOW_ARRIVE, /* the Spirit flies in to hover by Mario */
    PM64_SHOW_CAST,   /* its casting pose, a burst of light */
    PM64_SHOW_POWER,  /* its power's show over the stage */
    PM64_SHOW_LEAVE   /* it flies away; the show fades */
};
typedef struct PortSpiritShow {
    int spirit;            /* 0..6, -1 none */
    int phase;             /* PM64_SHOW_* */
    unsigned start;        /* the frame (gp->retraceCount) the phase began */
    unsigned powerStart;   /* the frame the power's show began (its fade out runs on through LEAVE) */
    float home[3];         /* Mario's home: the Spirit hovers by it */
    int target;            /* the unit the power is on (Smooch's choice), -1 every one */
    int serial;            /* + 1 each move (the draw's random seed) */
} PortSpiritShow;
const PortSpiritShow* portPm64SpiritShowState(void);
/* Aurora: each frame, the show drawn (pm64_touches_aurora.c's frame hook calls it) */
void portPm64SpiritShowFrame(void);

/* ---- The Star Beam (#playtest request, 0.7.0; pm64_spirits_pc.c) ----
 *
 * With the player's ROM linked and the setting "pm64_star_beam" on (the default), the seven Star Spirits together
 * give Mario Paper Mario's Star Beam, as they do before Bowser's castle: once the file has all seven Crystal Stars
 * (the Door's chapter 8), a Special after Kalmar's. As in Paper Mario (the ROM's gMoveTable: MOVE_STAR_BEAM costs 0
 * Star Power, targets every enemy, does no damage): the Spirits (Twink too for the Peach Beam) circle over Mario,
 * fly to the enemies and fire the beam down on them, and it ends every enemy's boosts (StarBeamSupport.inc.c,
 * dmg_item.c DAMAGE_TYPE_REMOVE_BUFFS: attack and defence boosts, static, transparency, the charge) — in TTYD:
 * Attack Up, Defense Up, Charge, Dodgy, Electric, Invisible, Fast, Huge, Payback, Hold Fast, HP and FP Regen.
 * Barriers: Sir Grodus's (his four Grodus X's) shatters and stays down until he calls new ones; the Shadow Queen
 * while she can't be hurt, as Bowser's Star Rod power in Paper Mario, is beyond it (the Spirits scatter). Paper
 * Mario's Bowser (pm64_bosses_aurora.c): the Star Beam fails on his Star Rod power (EVENT_INVUNERABLE_TAUNT),
 * his partner's line, the Spirits power it up (MSG_CH8_00A4) and for the rest of that fight it is the Peach Beam,
 * which breaks it (EVENT_PEACH_BEAM). Online in shared battles (found by what it is: statesync_battle_pc.c); not in
 * versus fights. The beam's texture, Twink and the Spirits are the ROM's own (EFFECT_PEACH_STAR_BEAM's graphics,
 * pm64.h PM64_SEG_FX_STAR_BEAM), its sounds Paper Mario's (pm64_sound_ids.h). */
enum { PM64_BEAM_NONE, PM64_BEAM_STAR, PM64_BEAM_PEACH };
#define PORT_ICON_PM64_STAR_BEAM (PORT_ICON_PM64_SPIRIT_BASE + PM64_SPIRITS)
#define PORT_ICON_PM64_PEACH_BEAM (PORT_ICON_PM64_SPIRIT_BASE + PM64_SPIRITS + 1)
/* the setting, a ROM linked, no versus fight (online is fine) */
int portPm64StarBeamOn(void);
/* on, and the file has all seven Crystal Stars */
int portPm64StarBeamLearned(void);
/* the beam (PM64_BEAM_*) weapon is, PM64_BEAM_NONE none */
int portPm64BeamOf(const void* weapon);
/* beam's weapon (built on first use) */
void* portPm64BeamWeapon(int beam);
/* this battle's Star Beam has become the Peach Beam */
int portPm64PeachBeamNow(void);
/* battle.c: a battle begins (the Peach Beam and Grodus's barrier forgotten) */
void portPm64StarBeamBattleStart(void);
/* unit_boss_batten_leader.c check_satellite: Grodus's barrier with all four Grodus X's out (full 1): held down,
   the Star Beam having broken it (1); full 0: some are gone (he must call new ones: it may go up again) */
int portPm64StarBeamBarrierDown(const void* grodus, int full);
/* the beam's show (the script's beam_show calls; pm64_spirit_show_aurora.c draws it) */
enum {
    PM64_BEAM_SHOW_NONE,
    PM64_BEAM_SHOW_APPEAR,  /* the Spirits come down in a ring over Mario */
    PM64_BEAM_SHOW_SHRINK,  /* the ring draws in */
    PM64_BEAM_SHOW_FLY,     /* one by one they fly over the enemies */
    PM64_BEAM_SHOW_FIRE,    /* the beam comes down */
    PM64_BEAM_SHOW_FADE,    /* it fades */
    PM64_BEAM_SHOW_LEAVE,   /* they fly up and away */
    PM64_BEAM_SHOW_SCATTER, /* it had no effect: they scatter */
};
typedef struct PortBeamShow {
    int phase;           /* PM64_BEAM_SHOW_* */
    int beam;            /* PM64_BEAM_STAR or PM64_BEAM_PEACH */
    unsigned start;      /* the frame (gp->retraceCount) the phase began */
    unsigned fireStart;  /* the frame the beam came down (it fades on through FADE) */
    float home[3];       /* Mario's: the ring forms over him */
    float target[3];     /* where it comes down: the one enemy's head, or the enemies' middle */
    float spread;        /* how far the enemies stand from that middle (the beam's half width, world units) */
    int serial;          /* + 1 each use */
} PortBeamShow;
const PortBeamShow* portPm64BeamShowState(void);
/* the effect's own pictures, straight RGBA (top row first): 0..6 the Spirits (64 x 64), 7 Twink (32 x 32), 8 the beam's
   texture (32 x 32, white, its alpha the IA4's intensity); 0 when the cache hasn't got them */
int portPm64StarBeamPicture(int which, unsigned char* rgba, int* w, int* h);
/* Aurora (pm64_bosses_aurora.c): unit is one of Paper Mario's bosses; its Star Rod barrier is up; Paper Mario's line
   (0..7 a partner's when the Star Beam fails: Goombario, Kooper, Bombette, Parakarry, Bow, Watt, Sushie, Lakilester;
   8 the Spirits' "Power up the Star Beam!!") as a message tag, NULL none */
int portPm64BossIs(const void* unit);
int portPm64BossBeamBarrier(const void* unit);
const char* portPm64BeamLine(int line);

#ifdef __cplusplus
}
#endif

#endif
