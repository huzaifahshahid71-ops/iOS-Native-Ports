/* Piccolo, a full partner of her own (Pixls v2: the framework in
 * port/include/port/pixl.h). Owned by her Pixl writer: only this file,
 * port/assets/lang/<code>/pixl-piccolo.txt and her rows change for her.
 *
 * In Super Paper Mario (the disc's text): the musical Pixl hidden in a house in Flopside. Pressed, she plays
 * strange music and changes the sounds around Mario ("Your footsteps sang to me!"); she lifts curses; in the
 * Underchomp battle her "mysterious song" puts a foe into a deep sleep; and a song can be silenced (Bounding Star's
 * fanfare). So:
 * - Field (the partner button, a toggle as in SPM): Piccolo's Song. She plays by Mario's head while he walks on:
 *   his steps ring, the room's music softens under hers, and every 2 s a pulse (110 around him) puts field foes to
 *   sleep (touch one: the battle starts with it asleep, her first strike) and lifts the curses that are her gates
 *   (PIXL_GATE_SONG: a Cursya bound to a spot). SPM's song length (290 frames for Mario) ends it. Each pulse also
 *   does Flurrie's field job, her gust (pixlEmitBreath: paper walls and covers in reach blown away).
 * - Battle (Flurrie's place): Fortissimo (a swelling note that pierces defence), Lullaby (all: sleep), Hush (all:
 *   their power-ups fade), Fight Song (lifts every curse from Mario and her, Mario's attack up).
 *
 * Animations (FRY_pkyrn, US disc; frames): S_1 60 stand, W_1 56 fly, R_1 28 fast, N_1 56 asleep, T_1 28 talk,
 * A_1 50 once (starts playing), A_2 40 (playing), A_3 20 once (finishes), O_1 325 once, O_2 12 fast flutter, Z_1. */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "evt/evt_cmd.h"
#include "port/pixl.h"
#include "battle/battle.h"
#include "battle/battle_attack_audience.h"
#include "battle/battle_camera.h"
#include "battle/battle_damage.h"
#include "battle/battle_database_common.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_event_default.h"
#include "battle/battle_status_effect.h"
#include "battle/battle_sub.h"
#include "battle/battle_unit.h"
#include "battle/battle_weapon_power.h"
#include "driver/npcdrv.h"
#include "eff/eff_sleep.h"
#include "eff/n64/eff_onpu_n64.h"
#include "evt/evt_audience.h"
#include "evt/evt_eff.h"
#include "evt/evt_mario.h"
#include "evt/evt_msg.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"
#include "pmario_sound.h"
#include "system.h"
#include "port/luigi.h"     /* portPlayAs: who plays her (her song is theirs) */
#include "port/spm_sound.h" /* her song from the linked disc */
#include <dolphin/pad.h>


#define ME PIXL_PICCOLO

/* ================================================================ the field: Piccolo's Song */

#define PC_PULSE 120      /* frames between her pulses */
#define PC_REACH 110.0f   /* a pulse's reach */
#define PC_SLEEP 480      /* frames a foe sleeps (8 s) */
#define PC_WIND_DOWN 60   /* after the song: SPM's wind-down */
#define PC_STEP 34.0f     /* units of Mario's walk per ringing step */
#define PC_WAVE_RINGS 4   /* her note wave: rings of notes out to PC_REACH, one every PC_WAVE_GAP frames */
#define PC_WAVE_GAP 4
#define PC_WAVE_NOTES 8   /* notes on a ring */

/* Her music is notes (the game's own music-note effect, Paper Mario 64's: each rises, fades and is gone in 64
 * frames), never TTYD's electric spark: that one is a status ring that repeats until it is deleted, so every pulse
 * and step left its sparks on the floor for the rest of the room (a report). */
static void note(int type, float x, float y, float z) {
    effOnpuN64Entry(type, x, y, z);
}

/* her wave, once a song (SPM: one wave of notes out from her as she starts): ring k of PC_WAVE_RINGS on frame
 * k * PC_WAVE_GAP, each PC_WAVE_NOTES notes rising, out to her reach; nothing after its last ring */
static void wave(const float c[3], int frame) {
    int k, a;
    if (frame < 0 || frame % PC_WAVE_GAP != 0 || (k = frame / PC_WAVE_GAP) >= PC_WAVE_RINGS) {
        return;
    }
    for (a = 0; a < PC_WAVE_NOTES; a++) {
        const float r = PC_REACH * (float)(k + 1) / (float)PC_WAVE_RINGS;
        const float ang = 6.2831853f * ((float)a + 0.5f * (float)(k & 1)) / (float)PC_WAVE_NOTES;
        note(0, c[0] + r * cosf(ang), c[1] + 8.0f, c[2] + r * sinf(ang));
    }
}

/* Her song as SPM plays it: the length of SFX_F_PIKKYORON_<who>1, by who plays it, and then
 * it stops by itself (no press ends it: SPM_NUMBERS.md lists none). Frames from the press. */
static int songFrames(void) {
    switch (portPlayAs()) {
    case PORT_PLAY_AS_BOWSER:
        return 400;
    case PORT_PLAY_AS_LUIGI:
        return 310;
    default:
        return 290; /* (Mario, Peach, and whoever Mario stands in for) */
    }
}

static const char* songLabel(void) {
    switch (portPlayAs()) {
    case PORT_PLAY_AS_BOWSER:
        return "SFX_F_PIKKYORON_KUPPA1";
    case PORT_PLAY_AS_LUIGI:
        return "SFX_F_PIKKYORON_LUIGI1";
    case PORT_PLAY_AS_PEACH:
        return "SFX_F_PIKKYORON_PEACH1";
    default:
        return "SFX_F_PIKKYORON_MARIO1";
    }
}

static int sSong; /* the SPM song playing (portSpmSfxPlay's handle), 0 none */

enum { PC_START, PC_PLAY, PC_STOP };

/* the foes she lulled in this room */
#define PC_SLEEPERS 16
static struct {
    char map[16];
    NpcEntry* npc[PC_SLEEPERS];
    int left[PC_SLEEPERS];
    int flags[PC_SLEEPERS];   /* its NpcEntry.flags bits we set (given back on waking) */
    unsigned jump[PC_SLEEPERS];
} sSleep;
static int sSoftened;   /* we set the soft music mix */
static float sStepAcc;  /* Mario's walk since the last ringing step */
static Vec sLastMario;
static int sNote;       /* the step notes' run (a rising run of four) */
static BattleWeapon sLullStrike; /* her first strike: no damage, asleep 2 turns */

static const char* curMap(void) {
    return gp != NULL ? gp->currentMapName : "";
}

static void sleepersForRoom(void) {
    if (strcmp(sSleep.map, curMap()) != 0) {
        memset(&sSleep, 0, sizeof(sSleep));
        snprintf(sSleep.map, sizeof(sSleep.map), "%s", curMap());
    }
}

static void wake(int k) {
    NpcEntry* n = sSleep.npc[k];
    if (n != NULL && (n->flags & NPC_FLAG_USED)) {
        n->flags &= ~sSleep.flags[k];
        n->jumpFlags &= ~sSleep.jump[k];
    }
    sSleep.npc[k] = NULL;
}

/* lull the field foes within r of c (not already asleep) */
static int lull(const float c[3], float r) {
    NpcWork* wp = npcGetWorkPtr();
    int i, k, n = 0;
    sleepersForRoom();
    if (wp == NULL || wp->entries == NULL) {
        return 0;
    }
    for (i = 0; i < wp->total; i++) {
        NpcEntry* e = &wp->entries[i];
        float dx, dz;
        int free = -1, already = 0;
        if ((e->flags & (NPC_FLAG_USED | NPC_FLAG_ACTIVE | NPC_FLAG_ENEMY)) !=
                (NPC_FLAG_USED | NPC_FLAG_ACTIVE | NPC_FLAG_ENEMY) ||
            (e->flags & NPC_FLAG_HIDDEN)) {
            continue;
        }
        dx = e->position.x - c[0];
        dz = e->position.z - c[2];
        if (dx * dx + dz * dz > r * r || fabsf(e->position.y - c[1]) > 120.0f) {
            continue;
        }
        for (k = 0; k < PC_SLEEPERS; k++) {
            if (sSleep.npc[k] == e) {
                sSleep.left[k] = PC_SLEEP; /* the song keeps it under */
                already = 1;
                break;
            }
            if (sSleep.npc[k] == NULL && free < 0) {
                free = k;
            }
        }
        if (already || free < 0) {
            continue;
        }
        /* it stops (its clock frozen), sees nothing, and the game's own touch passes it by: hers is the touch */
        sSleep.npc[free] = e;
        sSleep.left[free] = PC_SLEEP;
        sSleep.flags[free] = (NPC_FLAG_NO_FIND_EVENTS | NPC_FLAG_INTANGIBLE) & ~e->flags;
        sSleep.jump[free] = NPC_STATUS_FROZEN & ~e->jumpFlags;
        e->flags |= NPC_FLAG_NO_FIND_EVENTS | NPC_FLAG_INTANGIBLE;
        e->jumpFlags |= NPC_STATUS_FROZEN;
        effSleepEntry(0, PC_SLEEP, e->position.x, e->position.y + e->height, e->position.z, 1.0f, 45.0f);
        pixlLog(ME, "lulls %s to sleep", e->description);
        n++;
    }
    return n;
}

/* every field frame: the sleepers' time, and Mario's touch on one (her first strike) */
static void sleepers(const MarioWork* mario) {
    int k;
    sleepersForRoom();
    for (k = 0; k < PC_SLEEPERS; k++) {
        NpcEntry* e = sSleep.npc[k];
        float dx, dz, reach;
        if (e == NULL) {
            continue;
        }
        if (!(e->flags & NPC_FLAG_USED) || !(e->flags & NPC_FLAG_ACTIVE) || --sSleep.left[k] <= 0) {
            if (e->flags & NPC_FLAG_USED) {
                pixlLog(ME, "%s wakes", e->description);
            }
            wake(k);
            continue;
        }
        if (mario == NULL || (gp != NULL && gp->inBattle)) {
            continue;
        }
        dx = e->position.x - mario->position.x;
        dz = e->position.z - mario->position.z;
        reach = e->width * 0.5f + 14.0f;
        if (dx * dx + dz * dz < reach * reach && fabsf(e->position.y - mario->position.y) < e->height + 20.0f) {
            NpcEntry* hit = e;
            wake(k); /* (as the battle starts: back to the game's own) */
            if (pixlFirstStrike(hit, &sLullStrike)) {
                pixlLog(ME, "first strike on a sleeping %s: it starts asleep", hit->description);
            }
        }
    }
}

/* Mario's steps ring while she plays: a rising run of four notes, one every PC_STEP units he walks on the ground */
static void steps(const MarioWork* mario) {
    static const char* const kNote[4] = {"SFX_STG6_TRAIN_CHIME1", "SFX_STG6_TRAIN_CHIME1", "SFX_STG4_TEMPLE_BELL1",
                                         "SFX_STG6_TRAIN_CHIME1"};
    const float dx = mario->position.x - sLastMario.x, dz = mario->position.z - sLastMario.z;
    const float d = sqrtf(dx * dx + dz * dz);
    sLastMario = mario->position;
    if (d > 40.0f || (mario->currMotionId != MARIO_MOTION_WALK && mario->currMotionId != MARIO_MOTION_DASH)) {
        return; /* (a warp, a jump: no step) */
    }
    sStepAcc += d;
    if (sStepAcc >= PC_STEP) {
        const float at[3] = {mario->position.x, mario->position.y, mario->position.z};
        sStepAcc = 0.0f;
        pixlSfxAt(NULL, kNote[sNote & 3], at);
        note(0, at[0], at[1] + 4.0f, at[2]);
        if (sNote == 0) {
            pixlLog(ME, "Mario's footsteps ring");
        }
        sNote++;
    }
}

/* (no gust hint: her pulse blows Flurrie's covers away, pixlEmitBreath below) */
#ifdef PORT_MODS
#include "port/mod_host.h"
#include "port/spm.h"
#include "port/tr.h"
#endif

static int piccoloStart(PixlField* f) {
    if (f->mario == NULL || f->party == NULL) {
        return 0;
    }
    f->step = PC_START;
    f->iwork[0] = 0; /* frames playing */
    sStepAcc = 0.0f;
    sNote = 0;
    sLastMario = f->mario->position;
    if (!(psndGetFlag() & PSND_FLAG_IDLE_MIX)) {
        psndSetFlag(PSND_FLAG_IDLE_MIX); /* the room's music at 65% under hers */
        sSoftened = 1;
    }
    pixlFieldAnim(f, "A_1", 0);
    {
        const char* song = songLabel();
        f->iwork[1] = songFrames(); /* the song's length */
        f->iwork[2] = 0;            /* frames of the wind-down */
        f->iwork[3] = -1;           /* her wave's frame (-1: none drawing) */
        sSong = portSpmSfxPlay(song, 127, 64, 1.0f);
        if (sSong == 0) {
            pixlSfx(song, "SFX_STG6_TRAIN_CHIME1"); /* (no linked disc, or it can't play: TTYD's, logged) */
        }
        pixlLog(ME, "song on");
        pixlLog(ME, "her song %s, %d frames%s", song, f->iwork[1], sSong != 0 ? "" : " (TTYD's sound)");
    }
    return 1;
}

/* by Mario's head, on the side away from the way he faces */
static void byHead(PixlField* f) {
    const float side = f->mario->displayDirection > 180.0f ? 18.0f : -18.0f;
    const float tx = f->mario->position.x + side, ty = f->mario->position.y + 52.0f, tz = f->mario->position.z - 4.0f;
    f->party->position.x += (tx - f->party->position.x) * 0.25f;
    f->party->position.y += (ty + 3.0f * sinf((float)f->frame * 0.08f) - f->party->position.y) * 0.25f;
    f->party->position.z += (tz - f->party->position.z) * 0.25f;
    f->party->displayDirection = f->mario->displayDirection;
}

static int piccoloFrame(PixlField* f) {
    /* Flurrie's place: the game holds Mario still while her use runs (marioChkKey refuses while Flurrie, Vivian or
       Ms. Mowz is PARTY_FLAG_IS_BEING_USED; pv2_r2: no step rang, control 0). Piccolo's song is played on the walk,
       so the flag goes each frame of hers (partyMain sets it again just before the next; run mode 3 still keeps a
       second press from starting another use) */
    f->party->flags &= ~PARTY_FLAG_IS_BEING_USED;
    byHead(f);
    sleepers(f->mario);
    switch (f->step) {
        case PC_START:
            if (pixlFieldAnimDone(f) || f->frame > 60) {
                pixlFieldAnim(f, "A_2", 1);
                f->step = PC_PLAY;
            }
            return PIXL_RUN;
        case PC_PLAY:
            f->iwork[0]++;
            steps(f->mario);
            if (f->iwork[3] >= 0) {
                const float wc[3] = {f->mario->position.x, f->mario->position.y, f->mario->position.z};
                wave(wc, f->iwork[3]);
                if (++f->iwork[3] >= PC_WAVE_RINGS * PC_WAVE_GAP) {
                    f->iwork[3] = -1;
                }
            }
            if (f->iwork[0] % PC_PULSE == 1) {
                const float c[3] = {f->mario->position.x, f->mario->position.y, f->mario->position.z};
                int n;
                if (f->iwork[0] == 1) {
                    f->iwork[3] = 0; /* (her wave starts: wave() draws its rings over the next frames) */
                } else {
                    /* the later pulses: two notes from her, drifting apart (the wave was the song's one) */
                    note(1, f->party->position.x, f->party->position.y + 10.0f, f->party->position.z);
                    note(2, f->party->position.x, f->party->position.y + 10.0f, f->party->position.z);
                }
                n = lull(c, PC_REACH);
                if (pixlGateHit(PIXL_GATE_SONG, c, PC_REACH) > 0) {
                    pixlSfx("SFX_F_PIKKYORON_SHINE1", "SFX_ITEM_RECOVERY_SHINE1");
                    pixlLog(ME, "a curse is lifted in %s", curMap());
                }
                if (n > 0) {
                    pixlSfx(NULL, "SFX_ITEM_SLEEP1");
                }
                /* the host contract: Flurrie's gust (her place's field job: paper walls and covers blown away);
                   the pulse's swell carries it, so no hiding spot is lost with Piccolo on */
                if (pixlEmitBreath(c, 0.0f)) {
                    pixlLog(ME, "the pulse blew away what Flurrie's gust would");
                }
            }
            /* SPM: the song's length, then it ends by itself (a press doesn't stop it) */
            if (f->frame >= f->iwork[1]) {
                f->step = PC_STOP;
                pixlFieldAnim(f, "A_3", 0);
                pixlLog(ME, "song off (the song ends after %d frames)", f->frame);
            }
            return PIXL_RUN;
        case PC_STOP:
        default:
            /* SPM's 60-frame wind-down (A_3 plays in it) */
            return ++f->iwork[2] >= PC_WIND_DOWN ? PIXL_DONE : PIXL_RUN;
    }
}

static void piccoloEnd(PixlField* f) {
    if (sSong != 0) {
        if (portSpmSfxPlaying(sSong)) {
            portSpmSfxStop(sSong); /* (cut early: a battle, a room change) */
        }
        sSong = 0;
    }
    if (sSoftened) {
        psndClearFlag(PSND_FLAG_IDLE_MIX);
        sSoftened = 0;
    }
    pixlFieldAnim(f, NULL, 0);
}

/* asleep foes keep their time (and Mario's touch) with the song off too */
static void piccoloPassive(PixlField* f) {
    sleepers(f->mario);
}

/* ================================================================ her gates: curses (a Cursya bound to a spot)
 * (guesses from each room's anchors, piccolo.md; a placement row fixes them; story bounds: from Flurrie's
 * chapter, GSW(0) numbers to fill) */

#define PC_GATE(map, bit, block, x, y, z, reward)                                                             \
    {map, bit, PIXL_GATE_SONG, block, 0, x, y, z, 26.0f, 50.0f, 0.0f, 0.0f, "e_noroi", "S_1A", "D_1A", 0,      \
     reward, -1, -1, NULL}
static const PixlGate kGates[] = {
    PC_GATE("usu_00", 0, 0, 0.0f, 0.0f, 455.0f, ITEM_LIFE_SHROOM),
    PC_GATE("gra_02", 1, 0, 120.0f, 0.0f, -110.0f, ITEM_SLOW_SHROOM),
    PC_GATE("jin_00", 2, 1, -450.0f, 200.0f, 190.0f, ITEM_BOOS_SHEET),
    PC_GATE("dou_02", 3, 0, 0.0f, 25.0f, 100.0f, -30), /* (plain floor: 100 25 100 was off it) */
    PC_GATE("las_01", 4, 0, -600.0f, 448.0f, -175.0f, ITEM_JAMMIN_JELLY),
};

/* ================================================================ battle */

static BattleWeapon sWFort, sWLull, sWHush, sWFight;
static BattleWeapon sLullHit;

/* piccoloWeapon(beats, OUT): Lullaby's sleep by beats hit (0..4: 0 / 40 / 60 / 80 / 100%), 2 turns (Super: 3) */
static USER_FUNC(piccoloWeapon) {
    static const u8 kChance[5] = {0, 40, 60, 80, 100};
    int beats = evtGetValue(event, event->args[0]);
    beats = beats < 0 ? 0 : beats > 4 ? 4 : beats;
    sLullHit = sWLull;
    sLullHit.sleepChance = kChance[beats];
    sLullHit.sleepTime = (s8)(pixlRank(ME) >= 1 ? 3 : 2);
    evtSetValue(event, event->args[1], (EvtWord)&sLullHit);
    return EVT_RETURN_DONE;
}

/* piccoloHush(unit, all): its songs silenced: ATK up, DEF up, Charge off (all: also Dodgy, Invisible, Fast,
 * Electric, Payback, Hold Fast, HP/FP regen, Huge) */
static USER_FUNC(piccoloHush) {
    BattleUnit* unit = BattleGetUnitPtr(_battleWorkPointer, BattleTransID(event, evtGetValue(event, event->args[0])));
    const int all = evtGetValue(event, event->args[1]);
    if (unit == NULL) {
        return EVT_RETURN_DONE;
    }
    BtlUnit_SetStatus(unit, STATUS_ATTACK_UP, 0, 0);
    BtlUnit_SetStatus(unit, STATUS_DEFENSE_UP, 0, 0);
    unit->chargeStrength = 0;
    if (all) {
        static const StatusEffectType kBuffs[] = {STATUS_DODGY, STATUS_INVISIBLE, STATUS_FAST, STATUS_ELECTRIC,
                                                  STATUS_PAYBACK, STATUS_HOLD_FAST, STATUS_HP_REGEN,
                                                  STATUS_FP_REGEN};
        size_t k;
        for (k = 0; k < sizeof(kBuffs) / sizeof(kBuffs[0]); k++) {
            BtlUnit_SetStatus(unit, kBuffs[k], 0, 0);
        }
        BtlUnit_SetStatus(unit, STATUS_HUGE, 0, 0);
    }
    return EVT_RETURN_DONE;
}

/* piccoloFight(unit, power): the curses lifted (every bad status off); power > 0: ATK +power for 3 turns */
static USER_FUNC(piccoloFight) {
    static const StatusEffectType kBad[] = {STATUS_SLEEP, STATUS_STOP, STATUS_DIZZY, STATUS_POISON,
                                            STATUS_CONFUSE, STATUS_BURN, STATUS_FREEZE, STATUS_SLOW,
                                            STATUS_TINY, STATUS_ATTACK_DOWN, STATUS_DEFENSE_DOWN};
    BattleUnit* unit = BattleGetUnitPtr(_battleWorkPointer, BattleTransID(event, evtGetValue(event, event->args[0])));
    const int power = evtGetValue(event, event->args[1]);
    size_t k;
    if (unit == NULL) {
        return EVT_RETURN_DONE;
    }
    for (k = 0; k < sizeof(kBad) / sizeof(kBad[0]); k++) {
        BtlUnit_SetStatus(unit, kBad[k], 0, 0);
    }
    if (power > 0) {
        BtlUnit_SetStatus(unit, STATUS_ATTACK_UP, 3, (s8)power);
    }
    return EVT_RETURN_DONE;
}

/* piccoloNotes(x0, y0, z0, x1, y1, z1): a line of notes from one point to another (her music travelling) */
static USER_FUNC(piccoloNotes) {
    float a[3], b[3];
    int i;
    for (i = 0; i < 3; i++) {
        a[i] = (float)evtGetValue(event, event->args[i]);
        b[i] = (float)evtGetValue(event, event->args[3 + i]);
    }
    for (i = 1; i <= 6; i++) {
        const float t = (float)i / 6.0f;
        note(0, a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t + 8.0f * sinf(t * 6.2831853f),
             a[2] + (b[2] - a[2]) * t);
    }
    return EVT_RETURN_DONE;
}

#define PC_BEGIN(declare)                                                                                     \
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))                                                              \
    IF_INT_EQUAL(LW(3), -1)                                                                                   \
        GOTO(99)                                                                                              \
    END_IF                                                                                                    \
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))                                            \
    CALL(btlevtcmd_WeaponAftereffect, LW(12))                                                                 \
    declare                                                                                                   \
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)                                                       \
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)                                                       \
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("PWD_S_1")) /* (the host's pose: never drawn) */
#define PC_DECLARE_ONE                                                                                        \
    CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))                                                \
    CALL(btlevtcmd_WaitGuardMove)
#define PC_DECLARE_ALL                                                                                        \
    CALL(btlevtcmd_AttackDeclareAll, BTL_UNIT_SELF)                                                           \
    CALL(btlevtcmd_WaitGuardMove)

#define PC_HOME_END                                                                                           \
    CALL(evt_audience_ap_recovery)                                                                            \
    CALL(btlevtcmd_InviteApInfoReport)                                                                        \
    CALL(evt_btl_camera_set_mode, 0, 0)                                                                       \
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)                                                                \
    CALL(evt_btl_camera_off_posoffset_manual, 0)                                                              \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("W_1"), 1)                                                           \
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(5.0f))                                                  \
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))                                            \
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)                                \
    LABEL(99)                                                                                                 \
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)                                                              \
    CALL(pixlBtlFxSet, BTL_UNIT_SELF, 0, 0, 0, FLOAT(1.0f), FLOAT(1.0f), FLOAT(1.0f), 0, 0, 0)                \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, 0, 0)                                                                    \
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)                                                         \
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)                                                              \
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)                                                             \
    RETURN

#define PC_AUDIENCE                                                                                           \
    IF_BITS_SET(LW(6), 2)                                                                                     \
        CALL(btlevtcmd_GetResultPrizeLv, BTL_UNIT_SYSTEM, 0, LW(7))                                           \
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(7))                                                \
    ELSE                                                                                                      \
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)                                                   \
    END_IF

/* -- 1. Fortissimo: from her place she gathers a note (A_1), swells it while A is held (A_2 and a shiver: the
 * PowerGauge, Bobbery's Bomb's kind: let go when the light comes on), and lets it go (A_3, a stretch): a line of
 * notes to the foe; sound: damage {1,2 / 2,3 / 3,4} (normal / good release, by rank), piercing defence, no contact. */
static EVT_BEGIN(sFortEvt)
    PC_BEGIN(PC_DECLARE_ONE)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Fortissimo: gathers"))
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_set_zoom, 0, 300)
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0)
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcGetDifficulty, LW(0))
    SUBTRACT(LW(0), 3)
    SWITCH(LW(0))
        CASE_LESS_OR_EQUAL(-3)
        SET_VALUE(LW(1), 60)
        CASE_EQUAL(-2)
        SET_VALUE(LW(1), 45)
        CASE_EQUAL(-1)
        SET_VALUE(LW(1), 30)
        CASE_EQUAL(0)
        SET_VALUE(LW(1), 25)
        CASE_EQUAL(1)
        SET_VALUE(LW(1), 20)
        CASE_EQUAL(2)
        SET_VALUE(LW(1), 12)
        CASE_DEFAULT
        SET_VALUE(LW(1), 6)
    END_SWITCH
    CALL(btlevtcmd_AcSetParamAll, 2, 120, LW(1), 0, 100, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetFlag, 15)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 15, 1, 0)
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_2"), 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SHAKE)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_StopAC)
    CALL(btlevtcmd_GetResultAC, LW(6))
    PC_AUDIENCE
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_STRETCH)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_3"), 0)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, PTR("SE_PICCOLO_FORTE"), PTR("SFX_STG4_TEMPLE_BELL1"))
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(8), LW(9), LW(10))
    CALL(piccoloNotes, LW(0), LW(1), LW(2), LW(8), LW(9), LW(10))
    WAIT_FRAMES(10)
    CALL(btlevtcmd_CommandPreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
    IF_INT_EQUAL(LW(5), 1)
        IF_BITS_SET(LW(6), 2)
            CALL(btlevtcmd_ACSuccessEffect, LW(7), LW(8), LW(9), LW(10))
            CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        ELSE
            CALL(btlevtcmd_CommandCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
        END_IF
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Fortissimo: hit"))
    ELSE
        IF_INT_EQUAL(LW(5), 3)
            CALL(btlevtcmd_StartAvoid, LW(3), 38)
        END_IF
        IF_INT_EQUAL(LW(5), 6)
            CALL(btlevtcmd_StartAvoid, LW(3), 39)
        END_IF
        IF_INT_EQUAL(LW(5), 2)
            CALL(btlevtcmd_StartAvoid, LW(3), 40)
        END_IF
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Fortissimo: dodged"))
    END_IF
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    LABEL(99)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, 0, 0)
    CALL(evt_audience_ap_recovery)
    CALL(btlevtcmd_InviteApInfoReport)
    CALL(evt_btl_camera_set_mode, 0, 0)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)
    RETURN
EVT_END()

/* -- 2. Lullaby (the Underchomp song): she floats up at the stage's front (W_1), starts (A_1), and plays four beats
 * (A_2 swaying left and right; a timed press on each, TimingA, on while they're good), a note drifting to the foes
 * each beat; then every foe rolls its sleep by the beats hit (40 / 60 / 80 / 100%), 2 turns (Super: 3). */
static EVT_BEGIN(sLullEvt)
    PC_BEGIN(PC_DECLARE_ALL)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Lullaby: she starts"))
    CALL(evt_btl_camera_set_mode, 0, 3)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    /* (set up as she rises: those frames are the setup's, not 22 more before the first note, playtest1) */
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 1, 1, 0)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("W_1"), 1)
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    ADD(LW(1), 40)
    ADD(LW(2), 20)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(4.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0)
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    CALL(btlevtcmd_StartAC, 1)
    SET_VALUE(LW(10), 0)
    LABEL(10)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_2"), 1)
    /* the sway: a tilt one way, then the other, beat by beat */
    SET_VALUE(LW(0), LW(10))
    MODULO(LW(0), 2)
    IF_INT_EQUAL(LW(0), 0)
        CALL(pixlBtlFxSet, BTL_UNIT_SELF, 0, 0, FLOAT(12.0f), FLOAT(1.0f), FLOAT(1.0f), FLOAT(1.0f), 0, 0, 0)
    ELSE
        CALL(pixlBtlFxSet, BTL_UNIT_SELF, 0, 0, FLOAT(-12.0f), FLOAT(1.0f), FLOAT(1.0f), FLOAT(1.0f), 0, 0, 0)
    END_IF
    CALL(pixlBtlAcPress, BTL_UNIT_SELF)
    CALL(btlevtcmd_ResultAC)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, PTR("SE_PICCOLO_LULLABY"), PTR("SFX_ITEM_SLEEP1"))
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(piccoloNotes, LW(0), LW(1), LW(2), 120, 40, 0)
    CALL(btlevtcmd_GetResultAC, LW(6))
    IF_BITS_SET(LW(6), 2)
        ADD(LW(10), 1)
        IF_INT_LESS(LW(10), 4)
            WAIT_FRAMES(8)
            GOTO(10)
        END_IF
    END_IF
    CALL(btlevtcmd_StopAC)
    CALL(pixlBtlFxSet, BTL_UNIT_SELF, 0, 0, 0, FLOAT(1.0f), FLOAT(1.0f), FLOAT(1.0f), 0, 0, 0)
    IF_INT_GREATER(LW(10), 0)
        CALL(btlevtcmd_GetResultPrizeLv, BTL_UNIT_SYSTEM, 0, LW(7))
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(7))
    ELSE
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)
    END_IF
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_3"), 0)
    CALL(piccoloWeapon, LW(10), LW(13))
    CALL(btlevtcmd_GetEnemyBelong, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SamplingEnemy, BTL_UNIT_SELF, LW(0), LW(13))
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    LABEL(30)
    IF_INT_NOT_EQUAL(LW(3), -1)
        CALL(btlevtcmd_PreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(13), DAMAGE_FLAG_LAST_HIT, LW(5))
        IF_INT_EQUAL(LW(5), 1)
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(13), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        END_IF
        WAIT_FRAMES(8)
        CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
        GOTO(30)
    END_IF
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Lullaby: sung (the sleep rolls)"))
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    PC_HOME_END
EVT_END()

/* her first strike on a foe the field's lullaby put to sleep (sLullStrike: asleep 2 turns, no damage): a few bars at
   home, no command (it had no script: pixlFirstStrike refused it, so a sleeping foe never started a battle) */
static EVT_BEGIN(sLullStrikeEvt)
    PC_BEGIN(PC_DECLARE_ONE)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("first strike"))
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0)
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_2"), 1)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, PTR("SE_PICCOLO_LULLABY"), PTR("SFX_ITEM_SLEEP1"))
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(piccoloNotes, LW(0), LW(1), LW(2), 120, 40, 0)
    WAIT_FRAMES(30)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_3"), 0)
    CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(12), DAMAGE_FLAG_LAST_HIT, LW(5))
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    PC_HOME_END
EVT_END()

/* -- 3. Hush (Super): she starts (A_1) and holds a silent rest, frozen mid-note (Z_1 and a small shiver) while the
 * stick is held left (StickKeepLeft); on the release a glint (EFF_light) over each foe as its power-ups fade (a good
 * hold: all of them; a missed one: ATK/DEF up and Charge only). */
static EVT_BEGIN(sHushEvt)
    PC_BEGIN(PC_DECLARE_ALL)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Hush: the rest"))
    CALL(evt_btl_camera_set_mode, 0, 3)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    /* (set up while she plays A_1: its frames are the setup's, not 22 more after it, playtest1) */
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcSetParamAll, 4, 30, 0, 0, 0, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetFlag, 0)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 3, 1, 0)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0)
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("Z_1"), 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SHAKE)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_StopAC)
    CALL(btlevtcmd_GetResultAC, LW(6))
    PC_AUDIENCE
    SET_VALUE(LW(9), 0)
    IF_BITS_SET(LW(6), 2)
        SET_VALUE(LW(9), 1)
    END_IF
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_3"), 0)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, PTR("SE_PICCOLO_HUSH"), PTR("SFX_BTL_POWER_DOWN1"))
    CALL(btlevtcmd_GetEnemyBelong, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SamplingEnemy, BTL_UNIT_SELF, LW(0), LW(12))
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    LABEL(30)
    IF_INT_NOT_EQUAL(LW(3), -1)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(pixlBtlFxModel, BTL_UNIT_SELF, PTR("EFF_light"), PTR("A_1"), LW(0), LW(1), LW(2), FLOAT(1.0f))
        CALL(piccoloHush, LW(3), LW(9))
        WAIT_FRAMES(8)
        CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
        GOTO(30)
    END_IF
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Hush: their songs fade"))
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    PC_HOME_END
EVT_END()

/* -- 4. Fight Song (Ultra): she flies to Mario (R_1), starts (A_1), and plays five notes as the buttons are pressed
 * as shown (ButtonDown, Fiery Jinx's / Veil's kind), a spin and a note each; the curses lift from Mario and her (every
 * bad status off), and Mario's attack rises +1 for 3 turns (+2 with every note right). */
static EVT_BEGIN(sFightEvt)
    PC_BEGIN()
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Fight Song: to Mario"))
    CALL(evt_btl_camera_set_mode, 0, 3)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHeight, LW(3), LW(5))
    ADD(LW(1), LW(5))
    ADD(LW(0), 22)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("R_1"), 1)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(6.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_1"), 0)
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcGetDifficulty, LW(0))
    SUBTRACT(LW(0), 3)
    SWITCH(LW(0))
        CASE_LESS_OR_EQUAL(-3)
        SET_VALUE(LW(0), 420)
        CASE_EQUAL(-2)
        SET_VALUE(LW(0), 330)
        CASE_EQUAL(-1)
        SET_VALUE(LW(0), 270)
        CASE_EQUAL(0)
        SET_VALUE(LW(0), 240)
        CASE_EQUAL(1)
        SET_VALUE(LW(0), 200)
        CASE_EQUAL(2)
        SET_VALUE(LW(0), 160)
        CASE_DEFAULT
        SET_VALUE(LW(0), 120)
    END_SWITCH
    CALL(btlevtcmd_AcSetParamAll, LW(0), 1, 5, -2, 5, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetFlag, 0)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 10, 1, 0)
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_2"), 1)
    BEGIN_SIBLING_EVENT_GET_ID(LW(11))
        LOOP(0)
            CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SPIN)
            CALL(pixlBtlSfx, BTL_UNIT_SELF, PTR("SE_PICCOLO_FIGHT"), PTR("SFX_STG6_TRAIN_CHIME1"))
            WAIT_FRAMES(24)
        END_LOOP
    END_SIBLING_EVENT
    /* (set up before her A_1: its frames were the setup's; never 22 more on top, playtest1) */
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    DELETE_EVENT(LW(11))
    CALL(btlevtcmd_StopAC)
    CALL(btlevtcmd_GetResultAC, LW(6))
    PC_AUDIENCE
    SET_VALUE(LW(9), 1)
    IF_BITS_SET(LW(6), 2)
        SET_VALUE(LW(9), 2)
    END_IF
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("A_3"), 0)
    CALL(piccoloFight, LW(3), LW(9))
    CALL(piccoloFight, BTL_UNIT_SELF, 0)
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHeight, LW(3), LW(5))
    ADD(LW(1), LW(5))
    CALL(evt_eff, 0, STRING("recovery"), 0, LW(0), LW(1), LW(2), 0, 0, 0, 0, 0, 0, 0, 0)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, PTR("SE_PICCOLO_CURSE"), PTR("SFX_BTL_POWER_UP1"))
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Fight Song: curses lifted, Mario's attack up"))
    CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
    PC_HOME_END
EVT_END()

#define PC_FOE_ONE                                                                                            \
    (TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE |            \
     TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_SINGLE)
#define PC_FOE_ALL                                                                                            \
    (TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE |            \
     TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS)
#define PC_ALLY                                                                                               \
    (TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OPPOSING_ALLIANCE |       \
     TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_SINGLE)

static void weapon(BattleWeapon* w, const char* tag, const char* desc, int fp, unsigned cls, unsigned prop,
                   const char* help, unsigned special, EvtWord* script) {
    memset(w, 0, sizeof(*w));
    w->name = tag;
    w->description = desc;
    w->baseAccuracy = 100;
    w->baseFpCost = (s8)fp;
    w->reserved_14 = 1.0f;
    w->stylishCommandMultiplier = 1;
    w->reserved_19 = 5;
    w->bingoSlotChance = 100;
    w->reserved_1B = 50;
    w->targetClassFlags = cls;
    w->targetPropertyFlags = prop;
    w->element = ELEMENT_NORMAL;
    w->acLevel = 3;
    w->reserved_6F = 2;
    w->acHelpMsg = help;
    w->special = (BattleWeaponSpecialFlags)special;
    w->counterResistFlags = COUNTER_RESIST_ALL; /* (sound and song: no contact) */
    w->targetWeightFlags = TARGET_WEIGHT_UNUSED_2000 | TARGET_WEIGHT_RANDOM;
    w->attackEvtScript = script;
    w->stageEffectRates[3] = 100;
}

static void piccoloInit(void) {
    weapon(&sWFort, "pixl_piccolo_fortissimo", "pixl_piccolo_fortissimo_desc", 0, PC_FOE_ONE,
           TARGET_PROP_START_OPPOSING_SIDE, "pixl_ac_hold_a",
           SPECIAL_PIERCES_DEFENSE | SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE,
           sFortEvt);
    sWFort.hpDamageFn = weaponGetPowerFromPartyAttackLv;
    sWFort.hpDamageWork[0] = 1;
    sWFort.hpDamageWork[1] = 2;
    sWFort.hpDamageWork[2] = 2;
    sWFort.hpDamageWork[3] = 3;
    sWFort.hpDamageWork[4] = 3;
    sWFort.hpDamageWork[5] = 4;
    weapon(&sWLull, "pixl_piccolo_lullaby", "pixl_piccolo_lullaby_desc", 3, PC_FOE_ALL,
           TARGET_PROP_START_OPPOSING_SIDE, "pixl_ac_press", SPECIAL_UNGUARDABLE, sLullEvt);
    weapon(&sWHush, "pixl_piccolo_hush", "pixl_piccolo_hush_desc", 4, PC_FOE_ALL, TARGET_PROP_START_OPPOSING_SIDE,
           "pixl_ac_left_lights", SPECIAL_ALWAYS_HITS | SPECIAL_UNGUARDABLE, sHushEvt);
    weapon(&sWFight, "pixl_piccolo_fightsong", "pixl_piccolo_fightsong_desc", 5, PC_ALLY,
           TARGET_PROP_START_OWN_SIDE, "pixl_ac_buttons",
           SPECIAL_ALWAYS_HITS | SPECIAL_IGNORE_STATUS_VULNERABILITY | SPECIAL_UNGUARDABLE, sFightEvt);
    /* her first strike on a lulled field foe: no damage, it stays asleep 2 turns */
    weapon(&sLullStrike, "pixl_piccolo_lullaby", "pixl_piccolo_lullaby_desc", 0, PC_FOE_ONE,
           TARGET_PROP_START_OPPOSING_SIDE, NULL, SPECIAL_ALWAYS_HITS | SPECIAL_UNGUARDABLE, sLullStrikeEvt);
    sLullStrike.sleepChance = 100;
    sLullStrike.sleepTime = 2;
}

/* her look for the host's (Flurrie's) kinds */
static const PixlAnimMap kAnims[] = {
    {"S", "S_1", PIXL_FX_BOB},     {"Z", "Z_1", 0},             {"W", "W_1", 0},
    {"J", "W_1", PIXL_FX_STRETCH}, {"F", "W_1", 0},             {"R", "R_1", 0},
    {"T", "T_1", 0},               {"N", "N_1", PIXL_FX_SWAY},  {"D", "O_2", PIXL_FX_FLINCH},
    {"G", "S_1", 0},               {"C", "O_2", PIXL_FX_SHAKE}, {"I", "T_1", 0},
    {"O", "O_2", 0},               {"U", "A_2", 0},             {"X", "A_2", PIXL_FX_SPIN},
    {"Y", "A_2", PIXL_FX_SPIN},    {"A", "A_2", 0},             {"E", "S_1", 0},
    {"H", "S_1", 0},               {"K", "S_1", 0},             {"L", "S_1", 0},
    {"B", "S_1", 0},               {"M", "S_1", 0},
};

const PixlDef gPixl_piccolo = {
    .which = PIXL_PICCOLO,
    .name = "piccolo",
    .fieldMode = PIXL_FIELD_OWN,
    .fieldStart = piccoloStart,
    .fieldFrame = piccoloFrame,
    .fieldEnd = piccoloEnd,
    .fieldPassive = piccoloPassive,
    .stateWhileUsing = 0,
    .gates = kGates,
    .gateCount = sizeof(kGates) / sizeof(kGates[0]),
    .moves = {{"pixl_piccolo_fortissimo", "Fortissimo", "A swelling note that goes straight through defense.", &sWFort},
              {"pixl_piccolo_lullaby", "Lullaby", "A soft song that may put every enemy to sleep.", &sWLull},
              {"pixl_piccolo_hush", "Hush", "Silence the enemies' songs: their power-ups fade.", &sWHush},
              {"pixl_piccolo_fightsong", "Fight Song",
               "Lifts every curse from Mario and Piccolo and powers up Mario's attack.", &sWFight}},
    .anims = kAnims,
    .animCount = sizeof(kAnims) / sizeof(kAnims[0]),
    .helpEn = "Piccolo, the musical Pixl. Her songs lull foes and lift curses.",
    .fieldHelpEn = "Piccolo plays: Mario's steps ring, foes nearby fall asleep and curses lift. Again to stop.",
    .init = piccoloInit,
    /* players 3 and 4: her song goes with Mario's walk (his steps ring, the room's music under hers): from a
       companion, the buzzer */
    .companionOk = 0,
};
