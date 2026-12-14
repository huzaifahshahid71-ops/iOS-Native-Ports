/* Tiptron, a full partner of her own (Pixls v2: the framework in
 * port/include/port/pixl.h). Owned by her Pixl writer: only this file,
 * port/assets/lang/<code>/pixl-tiptron.txt and her rows change for her.
 *
 * In Super Paper Mario she is Francis's "1:1-scale replica of Tippi" (Chapter 3-4): she looks and talks just like
 * Tippi. So her words are Tippi's (pixlTippiSays, pixl_tippi_pc.c) and her method is a machine's:
 * - Field (the partner button): Scan Pulse. She rises over Mario, spins up (EFF_Scan, the disc's scanning lamp) and
 *   a ring sweeps out 240 units around him: TTYD's hidden blocks it passes are marked (they spark till hit), her own
 *   gates (PIXL_GATE_HINT) are solved, foes in range blip. Then she reads out the person Mario faces. Mario keeps
 *   his control: a scan, not a pointer. Tippi reaches anywhere, one thing at a time; Tiptron sees all that's near.
 * - Battle (Goombella's place): Scan (signal lock-on; a perfect lock jams its attack), Static Flutter (an electric
 *   wing hit: her one attack, a machine's), Data Sweep (all foes: scan, jam), Recharge (Mario's FP).
 *
 * Animations (FRY_info2, US disc): N_1, O_1 325 once, O_2 12 fast flutter, O_3 8 once flinch, R_1 36, S_1 140,
 * S_2 60, T_1 / T_2 60, W_1 48, Z_1, Z_2. No pointing set (O_4) and no S_3/S_4: her motion leans on stiff, exact fx
 * (fast spins, flashes, a forward tilt) where Tippi's is soft. */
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
#include "driver/mobjdrv.h"
#include "driver/npcdrv.h"
#include "eff/eff_spark.h"
#include "evt/evt_audience.h"
#include "evt/evt_eff.h"
#include "evt/evt_msg.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"
#include "system.h"
#include "port/qol.h"

MapObjectWork* portMobjGetWork(void);        /* mobjdrv.c */
extern EvtWord christine_dictionary_event[]; /* unit_party_christine.c: the game's tattle card */
const char* pixlTippiFieldWords(NpcEntry* n, int machine); /* pixl_tippi_pc.c: her words for the field */
USER_FUNC(pixlTiptronSays);                  /* pixl_tippi_pc.c: Tippi's words after her data header */
USER_FUNC(pixlTippiTattled);                 /* pixl_tippi_pc.c: the game's Tattle bookkeeping */
static USER_FUNC(tiptronSpark);              /* below: the game's spark at a point */

#define ME PIXL_TIPTRON

/* ================================================================ the field: Scan Pulse */

#define TT_RING 240.0f   /* the ring's reach */
#define TT_FRAMES 40     /* frames the ring takes */
#define TT_RISE 30.0f    /* how far over Mario's head she rises */
#define TT_READ 80.0f    /* the person she reads out: within this of Mario */

enum { TT_UP, TT_PULSE, TT_READOUT, TT_BACK };

#define TT_MARKS 16
static struct {
    char map[16];
    MapObjectEntry* m[TT_MARKS];
} sMarks;
static int sTalkId = -1;
static int sCool; /* frames till she can scan again */
/* a co-op companion's next scan: not before this frame (gp->retraceCount; her passive, which counts sCool down, is
   the partner's only) */
static unsigned sCompanionReady;

static const char* curMap(void) {
    return gp != NULL ? gp->currentMapName : "";
}

static void marksForRoom(void) {
    if (strcmp(sMarks.map, curMap()) != 0) {
        memset(&sMarks, 0, sizeof(sMarks));
        snprintf(sMarks.map, sizeof(sMarks.map), "%s", curMap());
    }
}

static int markBlock(MapObjectEntry* m) {
    int k, free = -1;
    marksForRoom();
    for (k = 0; k < TT_MARKS; k++) {
        if (sMarks.m[k] == m) {
            return 0;
        }
        if (sMarks.m[k] == NULL && free < 0) {
            free = k;
        }
    }
    if (free < 0) {
        return 0;
    }
    sMarks.m[free] = m;
    portSparkOnceEntry(1, m->position.x, m->position.y + 12.0f, m->position.z);
    {
        const float at[3] = {m->position.x, m->position.y + 12.0f, m->position.z};
        pixlSfxAt("SFX_F_SEARCH_DESIDE1", "SFX_AC_CURSOR_MOVE1", at); /* (SPM's found one) */
    }
    pixlLog(ME, "scan: a hidden block at %.0f %.0f %.0f (%s), marked till hit", m->position.x, m->position.y,
            m->position.z, m->animName);
    return 1;
}

static void marksSpark(int frame) {
    int k;
    marksForRoom();
    for (k = 0; k < TT_MARKS; k++) {
        MapObjectEntry* m = sMarks.m[k];
        if (m == NULL) {
            continue;
        }
        if (!(m->flags & MOBJ_FLAG_USED) || !(m->flags & MOBJ_FLAG_HIDDEN)) {
            sMarks.m[k] = NULL;
            continue;
        }
        if ((frame + k * 5) % 40 == 0) {
            portSparkOnceEntry(0, m->position.x, m->position.y + 12.0f, m->position.z);
        }
    }
}

/* the ring between r0 and r1 from c: hidden blocks it passes are marked; foes it passes blip; gates solved */
static void sweep(const float c[3], float r0, float r1) {
    MapObjectWork* mw = portMobjGetWork();
    NpcWork* nw = npcGetWorkPtr();
    int i;
    if (mw != NULL && mw->entries != NULL) {
        for (i = 0; i < mw->count; i++) {
            MapObjectEntry* m = &mw->entries[i];
            float dx, dz, d;
            if (!(m->flags & MOBJ_FLAG_USED) || !(m->flags & MOBJ_FLAG_HIDDEN) || fabsf(m->position.y - c[1]) > 200.0f) {
                continue;
            }
            dx = m->position.x - c[0];
            dz = m->position.z - c[2];
            d = sqrtf(dx * dx + dz * dz);
            if (d >= r0 && d < r1) {
                markBlock(m);
            }
        }
    }
    if (nw != NULL && nw->entries != NULL) {
        for (i = 0; i < nw->total; i++) {
            NpcEntry* n = &nw->entries[i];
            float dx, dz, d;
            if ((n->flags & (NPC_FLAG_USED | NPC_FLAG_ACTIVE | NPC_FLAG_ENEMY)) !=
                    (NPC_FLAG_USED | NPC_FLAG_ACTIVE | NPC_FLAG_ENEMY) ||
                (n->flags & NPC_FLAG_HIDDEN)) {
                continue;
            }
            dx = n->position.x - c[0];
            dz = n->position.z - c[2];
            d = sqrtf(dx * dx + dz * dz);
            if (d >= r0 && d < r1) {
                portSparkOnceEntry(0, n->position.x, n->position.y + n->height + 10.0f, n->position.z);
                pixlLog(ME, "scan: a foe on her radar (%s)", n->description);
            }
        }
    }
    pixlGateHit(PIXL_GATE_HINT, c, r1);
}

static EVT_BEGIN(sReadoutEvt)
    CALL(evt_msg_print, 0, LW(0), 0, STRING("party"))
    RETURN
EVT_END()

static int sHum; /* the search hum's sound (pixlSfx), 0 none */

static int tiptronStart(PixlField* f) {
    const int cooling = f->actor == 0 ? sCool > 0 : (int)(sCompanionReady - (unsigned)gp->retraceCount) > 0;
    if (f->mario == NULL || f->party == NULL || cooling) {
        return 0;
    }
    f->step = TT_UP;
    f->pos[0] = f->party->position.x;
    f->pos[1] = f->party->position.y;
    f->pos[2] = f->party->position.z;
    pixlFieldAnim(f, "W_1", 1);
    /* (SPM's search hum, a loop: off at the pulse's end) */
    sHum = pixlSfx("SFX_F_SEARCH_START1", "SFX_AC_CURSOR_MOVE1");
    pixlLog(ME, "scan pulse");
    return 1;
}

/* her body over Mario's head (rising t 0..1); a co-op companion's: over its own spot */
static void overMario(PixlField* f, float t) {
    float at[3];
    pixlFieldAnchor(f, at);
    f->pos[0] += (at[0] - f->pos[0]) * 0.3f;
    f->pos[2] += (at[2] - 2.0f - f->pos[2]) * 0.3f;
    f->pos[1] = at[1] + 40.0f + TT_RISE * t;
    f->party->position.x = f->pos[0];
    f->party->position.y = f->pos[1];
    f->party->position.z = f->pos[2];
}

static int tiptronFrame(PixlField* f) {
    marksSpark(f->frame);
    switch (f->step) {
        case TT_UP:
            overMario(f, (float)f->frame / 16.0f > 1.0f ? 1.0f : (float)f->frame / 16.0f);
            if (f->frame >= 16) {
                const float at[3] = {f->pos[0], f->pos[1], f->pos[2]};
                pixlFieldAnim(f, "S_2", 1);
                pixlFieldFx(f, PIXL_FX_SPIN_FAST);
                pixlFxModel("EFF_Scan", "Z_1", at, 1.0f, 0.0f);
                pixlSfx(NULL, "SFX_BTL_LVUP_CURSOR1");
                f->iwork[0] = f->frame; /* the pulse's start */
                f->work[0] = 0.0f;      /* the ring's last radius */
                f->step = TT_PULSE;
            }
            return PIXL_RUN;
        case TT_PULSE: {
            const float t = (float)(f->frame - f->iwork[0]) / (float)TT_FRAMES;
            const float r = TT_RING * (t > 1.0f ? 1.0f : t);
            float c[3];
            int a;
            pixlFieldAnchor(f, c); /* (the ring round Mario; a companion's round its own spot) */
            overMario(f, 1.0f);
            sweep(c, f->work[0], r + 0.01f);
            f->work[0] = r;
            if ((f->frame - f->iwork[0]) % 6 == 0) {
                /* the ring: the game's sparks at twelve points on it */
                for (a = 0; a < 12; a++) {
                    const float ang = (float)a * 0.5235988f;
                    portSparkOnceEntry(0, c[0] + r * cosf(ang), c[1] + 10.0f, c[2] + r * sinf(ang));
                }
            }
            if (t >= 1.0f) {
                /* (the readout is of the one Mario faces, in his text box: never a co-op companion's) */
                NpcEntry* who = f->actor == 0 ? fbatNpcTalkCheck() : NULL;
                pixlSfxStop(sHum);
                sHum = 0;
                pixlSfx("SFX_F_SEARCH_END1", NULL);
                pixlFieldFx(f, PIXL_FX_NONE);
                if (who != NULL && who->description[0] != '\0') {
                    const float dx = who->position.x - c[0], dz = who->position.z - c[2];
                    if (dx * dx + dz * dz < TT_READ * TT_READ) {
                        EventEntry* e = evtEntryType(sReadoutEvt, 0, 0, 26);
                        portTattleHeard(who->description, 1);
                        if (e != NULL) {
                            e->lwData[0] = (EvtWord)pixlTippiFieldWords(who, 1);
                            sTalkId = e->eventId;
                            marioKeyOff();
                            pixlFieldAnim(f, "T_2", 1);
                            pixlLog(ME, "readout: %s", who->description);
                            f->step = TT_READOUT;
                            return PIXL_RUN;
                        }
                    }
                }
                f->step = TT_BACK;
                f->iwork[1] = f->frame;
                pixlFieldAnim(f, "W_1", 1);
            }
            return PIXL_RUN;
        }
        case TT_READOUT:
            overMario(f, 1.0f);
            if (sTalkId < 0 || !evtCheckID(sTalkId)) {
                sTalkId = -1;
                marioKeyOn();
                f->step = TT_BACK;
                f->iwork[1] = f->frame;
                pixlFieldAnim(f, "W_1", 1);
            }
            return PIXL_RUN;
        case TT_BACK:
        default: {
            const float t = 1.0f - (float)(f->frame - f->iwork[1]) / 16.0f;
            overMario(f, t < 0.0f ? 0.0f : t);
            return f->frame - f->iwork[1] >= 16 ? PIXL_DONE : PIXL_RUN;
        }
    }
}

static void tiptronEnd(PixlField* f) {
    if (sTalkId >= 0) {
        if (evtCheckID(sTalkId)) {
            evtDeleteID(sTalkId);
        }
        marioKeyOn();
    }
    sTalkId = -1;
    if (f->actor == 0) {
        sCool = 60;
    } else {
        sCompanionReady = gp->retraceCount + 60u;
    }
    pixlFieldFx(f, PIXL_FX_NONE);
    pixlFieldAnim(f, NULL, 0);
}

static void tiptronPassive(PixlField* f) {
    if (sCool > 0) {
        sCool--;
    }
    marksSpark(f->frame);
}

/* ================================================================ her gates: hidden tech only a scan finds
 * (machine places; guesses from each room's anchors, tiptron.md; a placement row fixes them) */

#define TT_GATE(map, bit, x, y, z, reward)                                                                    \
    {map, bit, PIXL_GATE_HINT, 0, 0, x, y, z, 30.0f, 40.0f, 0.0f, 0.0f, "MOBJ_hidden_hatena_block", "S_1",    \
     "A_1", 1, reward, -1, -1, NULL}
static const PixlGate kGates[] = {
    TT_GATE("eki_03", 0, 100.0f, 300.0f, -100.0f, ITEM_THUNDER_BOLT),
    TT_GATE("aji_02", 1, 0.0f, 60.0f, -10.0f, ITEM_THUNDER_RAGE),
    TT_GATE("aji_05", 2, -100.0f, 60.0f, -10.0f, ITEM_VOLT_SHROOM),
    TT_GATE("aji_12", 3, -200.0f, 60.0f, -10.0f, -30),
};

/* ================================================================ battle */

static BattleWeapon sWScan, sWStatic, sWSweep, sWCharge;
static BattleWeapon sJam, sStaticHit, sSweepJam;

/* tiptronWeapon(kind, a, OUT): 0 Scan's jam (ATK -1 1 turn; Super 2 turns; Ultra -2), 1 Static Flutter (a: the
 * command good: +1 damage and a 30% Stop for 1 turn), 2 Data Sweep's jam (a: the command good: 2 turns) */
static USER_FUNC(tiptronWeapon) {
    const int kind = evtGetValue(event, event->args[0]);
    const int a = evtGetValue(event, event->args[1]);
    const int rank = pixlRank(ME);
    BattleWeapon* w;
    if (kind == 0) {
        w = &sJam;
        *w = sWScan;
        w->atkChangeChance = 100;
        w->atkChangeTime = (s8)(rank >= 1 ? 2 : 1);
        w->atkChangeStrength = (s8)(rank >= 2 ? -2 : -1);
    } else if (kind == 1) {
        w = &sStaticHit;
        *w = sWStatic;
        if (a) {
            w->hpDamageWork[0] = 2; /* (by rank: normal, Super, Ultra; +1 for the good command) */
            w->hpDamageWork[1] = 2;
            w->hpDamageWork[2] = 3;
            w->hpDamageWork[3] = 3;
            w->hpDamageWork[4] = 4;
            w->hpDamageWork[5] = 4;
            w->stopChance = 30;
            w->stopTime = 1;
        }
    } else {
        w = &sSweepJam;
        *w = sWSweep;
        w->atkChangeChance = 100;
        w->atkChangeTime = (s8)(a ? 2 : 1);
        w->atkChangeStrength = -1;
    }
    evtSetValue(event, event->args[2], (EvtWord)w);
    return EVT_RETURN_DONE;
}

/* tiptronCharge(OUT fp, fill 0..100): Recharge's FP by the gauge (3 / 5 / 7 / 10) */
static USER_FUNC(tiptronCharge) {
    const int fill = evtGetValue(event, event->args[1]);
    evtSetValue(event, event->args[0], fill > 99 ? 10 : fill >= 66 ? 7 : fill >= 33 ? 5 : 3);
    return EVT_RETURN_DONE;
}

#define TT_BEGIN(declare)                                                                                     \
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))                                                              \
    IF_INT_EQUAL(LW(3), -1)                                                                                   \
        GOTO(99)                                                                                              \
    END_IF                                                                                                    \
    CALL(btlevtcmd_CommandGetWeaponAddress, BTL_UNIT_SELF, LW(12))                                            \
    CALL(btlevtcmd_WeaponAftereffect, LW(12))                                                                 \
    declare                                                                                                   \
    CALL(btlevtcmd_CommandPayWeaponCost, BTL_UNIT_SELF)                                                       \
    CALL(btlevtcmd_RunDataEventChild, BTL_UNIT_SELF, 7)                                                       \
    CALL(btlevtcmd_AnimeChangePose, BTL_UNIT_SELF, 1, STRING("PKR_S_1")) /* (the host's pose: never drawn) */
#define TT_DECLARE_ONE                                                                                        \
    CALL(btlevtcmd_AttackDeclare, BTL_UNIT_SELF, LW(3), LW(4))                                                \
    CALL(btlevtcmd_WaitGuardMove)
#define TT_DECLARE_ALL                                                                                        \
    CALL(btlevtcmd_AttackDeclareAll, BTL_UNIT_SELF)                                                           \
    CALL(btlevtcmd_WaitGuardMove)

#define TT_HOME_END                                                                                           \
    CALL(evt_audience_ap_recovery)                                                                            \
    CALL(btlevtcmd_InviteApInfoReport)                                                                        \
    CALL(evt_btl_camera_set_mode, 0, 0)                                                                       \
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)                                                                \
    CALL(evt_btl_camera_off_posoffset_manual, 0)                                                              \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("W_1"), 1)                                                           \
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(7.0f))                                                  \
    CALL(btlevtcmd_GetHomePos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))                                            \
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)                                \
    LABEL(99)                                                                                                 \
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)                                                              \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, 0, 0)                                                                    \
    CALL(btlevtcmd_ResetFaceDirection, BTL_UNIT_SELF)                                                         \
    CALL_CHILD(btldefaultevt_SuitoruBadgeEffect)                                                              \
    CALL(btlevtcmd_StartWaitEvent, BTL_UNIT_SELF)                                                             \
    RETURN

#define TT_FLY_TO_FOE(anim, speed, back)                                                                      \
    CALL(btlevtcmd_CalculateFaceDirection, BTL_UNIT_SELF, -1, LW(3), LW(4), 16, LW(15))                       \
    CALL(btlevtcmd_ChangeFaceDirection, BTL_UNIT_SELF, LW(15))                                                \
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))                                              \
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), back)                                              \
    ADD(LW(1), 20)                                                                                            \
    ADD(LW(2), 8)                                                                                             \
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR(anim), 1)                                                            \
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(speed))                                                 \
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)

#define TT_AUDIENCE                                                                                           \
    IF_BITS_SET(LW(6), 2)                                                                                     \
        CALL(btlevtcmd_GetResultPrizeLv, BTL_UNIT_SYSTEM, 0, LW(7))                                           \
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), LW(7))                                                \
    ELSE                                                                                                      \
        CALL(btlevtcmd_AudienceDeclareACResult, LW(12), -1)                                                   \
    END_IF

/* -- 1. Scan: she flies before the foe, leans in (S_2, a forward tilt) and locks on when the signal lights
 * (SignalTiming: Shade Fist's kind); the lock: the disc's scanning lamp (EFF_Scan) on it and a beep; a good lock
 * jams it (ATK down); then the game's card and Tippi's words (T_2). */
static EVT_BEGIN(sScanEvt)
    TT_BEGIN()
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Scan: lock on"))
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_set_zoom, 0, 260)
    TT_FLY_TO_FOE("W_1", 6.0f, 46)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("S_2"), 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_TILT_FWD)
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcSetParamAll, 1, 1, 40, 1, 2, 0, 3, 0)
    CALL(btlevtcmd_AcSetFlag, 23)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 18, 1, 0)
    WAIT_FRAMES(20)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_StopAC)
    CALL(btlevtcmd_GetResultAC, LW(6))
    TT_AUDIENCE
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    CALL(pixlBtlFxModel, BTL_UNIT_SELF, PTR("EFF_Scan"), PTR("Z_1"), LW(0), LW(1), LW(2), FLOAT(0.8f))
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_BTL_LVUP_CURSOR1"))
    IF_BITS_SET(LW(6), 2)
        CALL(btlevtcmd_ACSuccessEffect, LW(7), LW(0), LW(1), LW(2))
        CALL(tiptronWeapon, 0, 0, LW(13))
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(13), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_FLASH)
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Scan: jammed (ATK down)"))
    ELSE
        CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("O_3"), 0)
        CALL(pixlBtlAnimWait, BTL_UNIT_SELF)
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Scan: a loose lock"))
    END_IF
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("S_2"), 1)
    CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, 0, 0)
    SPAWN_EVENT(christine_dictionary_event)
    CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, 0, 1)
    CALL(evt_btl_camera_set_mode, 0, 0)
    LABEL(10)
    CALL(btlevtcmd_GetUnitWork, BTL_UNIT_SELF, 0, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 3)
        WAIT_FRAMES(1)
        GOTO(10)
    END_IF
    CALL(pixlTiptronSays, LW(3), LW(0))
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("T_2"), 1)
    CALL(evt_msg_print, 2, LW(0), 0, BTL_UNIT_SELF)
    CALL(pixlTippiTattled, LW(3))
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Scan: read out"))
    CALL(btlevtcmd_SetUnitWork, BTL_UNIT_SELF, 0, 4)
    LABEL(20)
    CALL(btlevtcmd_GetUnitWork, BTL_UNIT_SELF, 0, LW(0))
    IF_INT_NOT_EQUAL(LW(0), 0)
        WAIT_FRAMES(1)
        GOTO(20)
    END_IF
    TT_HOME_END
EVT_END()

/* -- 2. Static Flutter: she dashes in (R_1), spins her charged wings into it (fast spin), a timed press as she hits
 * (TimingA); electric damage {1,1,2,2,3,3} by rank, +1 and a 30% Stop with a good press; she bounces back (O_3). */
static EVT_BEGIN(sStaticEvt)
    TT_BEGIN(TT_DECLARE_ONE)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Static Flutter: in"))
    CALL(evt_btl_camera_set_mode, 0, 11)
    CALL(evt_btl_camera_set_homing_unitparts, 0, BTL_UNIT_SELF, 1, LW(3), LW(4))
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(evt_btl_camera_set_zoom, 0, 240)
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 1, 1, 0)
    TT_FLY_TO_FOE("R_1", 6.0f, 60)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_CommandPreCheckDamage, BTL_UNIT_SELF, LW(3), LW(4), DAMAGE_FLAG_LAST_HIT, LW(5))
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SPIN_FAST)
    CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
    ADD(LW(2), 5)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(10.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)
    CALL(pixlBtlAcPress, BTL_UNIT_SELF)
    CALL(btlevtcmd_ResultAC)
    CALL(btlevtcmd_StopAC)
    CALL(btlevtcmd_GetResultAC, LW(6))
    TT_AUDIENCE
    IF_INT_EQUAL(LW(5), 1)
        SET_VALUE(LW(9), 0)
        IF_BITS_SET(LW(6), 2)
            SET_VALUE(LW(9), 1)
        END_IF
        CALL(tiptronWeapon, 1, LW(9), LW(13))
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_BTL_DAMAGE_BIRIBIRI1"))
        CALL(tiptronSpark, LW(0), LW(1), LW(2))
        IF_INT_EQUAL(LW(9), 1)
            CALL(btlevtcmd_ACSuccessEffect, LW(7), LW(0), LW(1), LW(2))
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(13), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        ELSE
            CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(13), DAMAGE_FLAG_LAST_HIT, LW(5))
        END_IF
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Static Flutter: hit"))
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
        CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Static Flutter: dodged"))
    END_IF
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("O_3"), 0)
    CALL(btlevtcmd_GetPos, BTL_UNIT_SELF, LW(0), LW(1), LW(2))
    CALL(btlevtcmd_FaceDirectionSub, BTL_UNIT_SELF, LW(0), 40)
    ADD(LW(1), 10)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(5.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)
    TT_HOME_END
EVT_END()

/* -- 3. Data Sweep (Super): she rises over the stage, her antenna winding up (S_2, a spin growing faster) while the
 * stick is held left (StickKeepLeft: the hammer's kind of command); then the lamp (EFF_Scan) on each foe in turn:
 * tattled, and jammed (ATK -1 for 1 turn, 2 with a good command). */
static EVT_BEGIN(sSweepEvt)
    TT_BEGIN(TT_DECLARE_ALL)
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Data Sweep: up"))
    CALL(evt_btl_camera_set_mode, 0, 3)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("W_1"), 1)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(5.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, 0, 90, 10, 0, -1, 0)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("S_2"), 1)
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcSetParamAll, 4, 30, 0, 0, 0, EVT_NULLPTR, EVT_NULLPTR, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetFlag, 0)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 3, 1, 0)
    BEGIN_SIBLING_EVENT_GET_ID(LW(11))
        CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SPIN)
        WAIT_FRAMES(40)
        CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SPIN_FAST)
    END_SIBLING_EVENT
    WAIT_FRAMES(22)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    DELETE_EVENT(LW(11))
    CALL(btlevtcmd_StopAC)
    CALL(btlevtcmd_GetResultAC, LW(6))
    TT_AUDIENCE
    SET_VALUE(LW(9), 0)
    IF_BITS_SET(LW(6), 2)
        SET_VALUE(LW(9), 1)
    END_IF
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    CALL(tiptronWeapon, 2, LW(9), LW(13))
    CALL(btlevtcmd_GetEnemyBelong, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_SamplingEnemy, BTL_UNIT_SELF, LW(0), LW(12))
    CALL(btlevtcmd_GetSelectEnemy, LW(3), LW(4))
    LABEL(30)
    IF_INT_NOT_EQUAL(LW(3), -1)
        CALL(btlevtcmd_GetHitPos, LW(3), LW(4), LW(0), LW(1), LW(2))
        CALL(pixlBtlFxModel, BTL_UNIT_SELF, PTR("EFF_Scan"), PTR("Z_1"), LW(0), LW(1), LW(2), FLOAT(0.8f))
        CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_BTL_LVUP_CURSOR1"))
        CALL(pixlTippiTattled, LW(3))
        CALL(btlevtcmd_CheckDamage, BTL_UNIT_SELF, LW(3), LW(4), LW(13), DAMAGE_FLAG_LAST_HIT | DAMAGE_FLAG_AC_SUCCESS, LW(5))
        WAIT_FRAMES(8)
        CALL(btlevtcmd_GetSelectNextEnemy, LW(3), LW(4))
        GOTO(30)
    END_IF
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Data Sweep: every foe scanned and jammed"))
    TT_HOME_END
EVT_END()

/* -- 4. Recharge (Ultra): she docks over Mario's head (W_1), and while A is mashed (RepeatedlyLv) she charges (T_1,
 * a flash every 8 frames, a shiver); the gauge gives 3 / 5 / 7 / 10 FP. Tippi heals HP; Tiptron refills the battery. */
static EVT_BEGIN(sChargeEvt)
    TT_BEGIN()
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Recharge: docks"))
    CALL(evt_btl_camera_set_mode, 0, 3)
    CALL(evt_btl_camera_set_moveSpeedLv, 0, 1)
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHeight, LW(3), LW(5))
    ADD(LW(1), LW(5))
    ADD(LW(1), 10)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("W_1"), 1)
    CALL(btlevtcmd_SetMoveSpeed, BTL_UNIT_SELF, FLOAT(6.0f))
    CALL(btlevtcmd_MovePosition, BTL_UNIT_SELF, LW(0), LW(1), LW(2), 0, -1, 0)
    CALL(pixlBtlAnim, BTL_UNIT_SELF, PTR("T_1"), 1)
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_SHAKE)
    CALL(btlevtcmd_CommandGetWeaponActionLv, LW(0))
    CALL(btlevtcmd_AcSetDifficulty, BTL_UNIT_SELF, LW(0))
    CALL(btlevtcmd_AcGetDifficulty, LW(0))
    SUBTRACT(LW(0), 3)
    SWITCH(LW(0))
        CASE_LESS_OR_EQUAL(-2)
        SET_VALUE(LW(0), 270)
        SET_VALUE(LW(1), 18)
        SET_VALUE(LW(2), 22)
        CASE_EQUAL(-1)
        SET_VALUE(LW(0), 255)
        SET_VALUE(LW(1), 17)
        SET_VALUE(LW(2), 23)
        CASE_EQUAL(0)
        SET_VALUE(LW(0), 225)
        SET_VALUE(LW(1), 16)
        SET_VALUE(LW(2), 24)
        CASE_EQUAL(1)
        SET_VALUE(LW(0), 210)
        SET_VALUE(LW(1), 15)
        SET_VALUE(LW(2), 26)
        CASE_DEFAULT
        SET_VALUE(LW(0), 180)
        SET_VALUE(LW(1), 14)
        SET_VALUE(LW(2), 28)
    END_SWITCH
    CALL(btlevtcmd_AcSetParamAll, 1, LW(0), 178, LW(1), LW(2), 15, 46, EVT_NULLPTR)
    CALL(btlevtcmd_AcSetGaugeParam, 45, 75, 100, 100)
    CALL(btlevtcmd_AcSetFlag, 64)
    CALL(btlevtcmd_SetupAC, BTL_UNIT_SELF, 6, 1, 0)
    BEGIN_SIBLING_EVENT_GET_ID(LW(11))
        LOOP(0)
            CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_FLASH)
            WAIT_FRAMES(8)
        END_LOOP
    END_SIBLING_EVENT
    WAIT_FRAMES(22)
    CALL(btlevtcmd_StartAC, 1)
    CALL(btlevtcmd_ResultAC)
    DELETE_EVENT(LW(11))
    CALL(btlevtcmd_AcGetOutputParam, 1, LW(8))
    CALL(btlevtcmd_StopAC)
    CALL(btlevtcmd_GetResultAC, LW(6))
    TT_AUDIENCE
    CALL(pixlBtlFx, BTL_UNIT_SELF, PIXL_FX_NONE)
    CALL(tiptronCharge, LW(9), LW(8))
    CALL(btlevtcmd_RecoverFp, LW(3), LW(4), LW(9))
    CALL(btlevtcmd_GetPos, LW(3), LW(0), LW(1), LW(2))
    CALL(btlevtcmd_GetHeight, LW(3), LW(5))
    ADD(LW(1), LW(5))
    CALL(evt_eff, 0, STRING("recovery"), 1, LW(0), LW(1), LW(2), LW(9), 0, 0, 0, 0, 0, 0, 0)
    CALL(pixlBtlSfx, BTL_UNIT_SELF, 0, PTR("SFX_FP_RECOVER_SHINE3"))
    CALL(pixlBtlLog, BTL_UNIT_SELF, PTR("Recharge: Mario's FP refilled"))
    WAIT_FRAMES(30)
    TT_HOME_END
EVT_END()

/* tiptronSpark(x, y, z): the game's spark at a point (Static Flutter's crackle) */
static USER_FUNC(tiptronSpark) {
    portSparkOnceEntry(1, (float)evtGetValue(event, event->args[0]), (float)evtGetValue(event, event->args[1]),
                  (float)evtGetValue(event, event->args[2]));
    return EVT_RETURN_DONE;
}

#define TT_FOE_ONE                                                                                            \
    (TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE |            \
     TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_SINGLE)
#define TT_FOE_ALL                                                                                            \
    (TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OWN_ALLIANCE |            \
     TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS)
#define TT_ALLY                                                                                               \
    (TARGET_CLASS_NO_TREE_OR_SWITCH | TARGET_CLASS_NO_SYSTEM_UNIT | TARGET_CLASS_NO_OPPOSING_ALLIANCE |       \
     TARGET_CLASS_NO_SELF | TARGET_CLASS_MAIN_PARTS | TARGET_CLASS_SINGLE)

static void weapon(BattleWeapon* w, const char* tag, const char* desc, int fp, unsigned cls, unsigned prop,
                   const char* help, unsigned special, unsigned counter, EvtWord* script) {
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
    w->counterResistFlags = counter;
    w->targetWeightFlags = TARGET_WEIGHT_UNUSED_2000 | TARGET_WEIGHT_RANDOM;
    w->attackEvtScript = script;
    w->stageEffectRates[3] = 100;
}

static void tiptronInit(void) {
    weapon(&sWScan, "pixl_tiptron_scan", "pixl_tiptron_scan_desc", 0, TT_FOE_ONE,
           TARGET_PROP_TATTLE | TARGET_PROP_START_OPPOSING_SIDE, "pixl_ac_signal",
           SPECIAL_ALWAYS_HITS | SPECIAL_UNGUARDABLE, COUNTER_RESIST_ALL, sScanEvt);
    /* her one attack: a contact hit (spikes and fire hurt her), electric */
    weapon(&sWStatic, "pixl_tiptron_static", "pixl_tiptron_static_desc", 2, TT_FOE_ONE,
           TARGET_PROP_START_OPPOSING_SIDE, "pixl_ac_press",
           SPECIAL_BADGE_BUFFABLE | SPECIAL_STATUS_BUFFABLE | SPECIAL_CHARGE_BUFFABLE, 0, sStaticEvt);
    sWStatic.element = ELEMENT_ELECTRIC;
    sWStatic.hpDamageFn = weaponGetPowerFromPartyAttackLv;
    sWStatic.hpDamageWork[0] = 1;
    sWStatic.hpDamageWork[1] = 1;
    sWStatic.hpDamageWork[2] = 2;
    sWStatic.hpDamageWork[3] = 2;
    sWStatic.hpDamageWork[4] = 3;
    sWStatic.hpDamageWork[5] = 3;
    weapon(&sWSweep, "pixl_tiptron_sweep", "pixl_tiptron_sweep_desc", 3, TT_FOE_ALL,
           TARGET_PROP_START_OPPOSING_SIDE, "pixl_ac_left_lights", SPECIAL_ALWAYS_HITS | SPECIAL_UNGUARDABLE,
           COUNTER_RESIST_ALL, sSweepEvt);
    weapon(&sWCharge, "pixl_tiptron_charge", "pixl_tiptron_charge_desc", 5, TT_ALLY, TARGET_PROP_START_OWN_SIDE,
           "pixl_ac_mash_a", SPECIAL_ALWAYS_HITS | SPECIAL_IGNORE_STATUS_VULNERABILITY | SPECIAL_UNGUARDABLE,
           COUNTER_RESIST_ALL, sChargeEvt);
}

/* her idle is S_2, as Super Paper Mario's guide.c plays it for her and Tippi (wings beating 66 degrees every 60
   frames); FRY_info2's S_1 and Z_1 are rest poses, her wings held still (pixl_tippi_pc.c's kAnims) */
static const PixlAnimMap kAnims[] = {
    {"S", "S_2", PIXL_FX_BOB},     {"Z", "S_2", 0},             {"W", "W_1", 0},
    {"J", "W_1", PIXL_FX_STRETCH}, {"F", "W_1", 0},             {"R", "R_1", 0},
    {"T", "T_2", 0},               {"N", "N_1", PIXL_FX_SWAY},  {"D", "O_3", PIXL_FX_FLINCH},
    {"G", "S_2", 0},               {"C", "O_2", PIXL_FX_SHAKE}, {"I", "T_1", 0},
    {"O", "O_2", 0},               {"U", "S_2", 0},             {"X", "S_2", PIXL_FX_SPIN_FAST},
    {"Y", "S_2", PIXL_FX_SPIN_FAST}, {"A", "S_2", PIXL_FX_TILT_FWD}, {"E", "S_2", 0},
    {"H", "S_2", 0},               {"K", "S_2", 0},             {"L", "S_2", 0},
    {"B", "S_2", 0},               {"M", "S_2", 0},
};

const PixlDef gPixl_tiptron = {
    .which = PIXL_TIPTRON,
    .name = "tiptron",
    .fieldMode = PIXL_FIELD_OWN,
    .fieldStart = tiptronStart,
    .fieldFrame = tiptronFrame,
    .fieldEnd = tiptronEnd,
    .fieldPassive = tiptronPassive,
    .stateWhileUsing = 0,
    .gates = kGates,
    .gateCount = sizeof(kGates) / sizeof(kGates[0]),
    .moves = {{"pixl_tiptron_scan", "Scan", "Scan an enemy for its data. A clean lock jams its attack.", &sWScan},
              {"pixl_tiptron_static", "Static Flutter", "A charged wing hits one enemy and may stop it.", &sWStatic},
              {"pixl_tiptron_sweep", "Data Sweep", "Scan every enemy and jam their attacks.", &sWSweep},
              {"pixl_tiptron_charge", "Recharge", "Tiptron refills Mario's FP.", &sWCharge}},
    .anims = kAnims,
    .animCount = sizeof(kAnims) / sizeof(kAnims[0]),
    .helpEn = "Tiptron, Francis's robot Tippi. She scans everything around Mario at once.",
    .fieldHelpEn = "Tiptron scans: a pulse that marks hidden blocks and reads out who Mario faces.",
    .init = tiptronInit,
    /* players 3 and 4: the pulse round the companion's own spot (hidden blocks marked, her gates, foes blip); the
       readout of the one Mario faces is the partner's alone */
    .companionOk = 1,
};
