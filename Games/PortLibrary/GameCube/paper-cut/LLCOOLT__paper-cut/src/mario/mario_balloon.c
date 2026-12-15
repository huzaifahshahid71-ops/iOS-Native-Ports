// The speech/action balloon over Mario's head ("!" and "?"): which NPC, item box or object it points at.
#include "port_hook.h"
#ifdef TARGET_PC
#include "port/field_remake.h"
#endif
#include "mario/mario.h"
#include "driver/casedrv.h"
#include "driver/effdrv.h"
#include "driver/hitdrv.h"
#include "driver/mobjdrv.h"
#include "driver/npcdrv.h"
#include <string.h>
#include "mario/mario_hit.h"
#include "eff/eff_mario_balloon.h"
#ifdef PORT_MODS
#include "port/hooks/src_mario_mario_balloon.h"
#endif
#ifdef TARGET_PC
#include "port/qol.h"
#include "port/prompt_check.h"
#ifdef TTYD_BACKEND_AURORA
#include "port/notes.h"
#endif
/* Prompts over things you can check (port/include/port/qol.h): every A spot, not only the ones the map flags, and
 * only while what it acts on is there now and A would fire it now (port/include/port/prompt_check.h) */
#include "port/rules.h"
static int portBalloonCase(HitEntry* hit, CaseEntry* entry) {
    if (entry->flags & CASE_ENTRY_FLAG_BALLOON) {
        return 1;
    }
    if (!portQol("talk_prompts") && !portRuleTracing()) {
        return 0;
    }
    if (portPromptMissing(hit, entry) != NULL || portPromptCaseByA(hit, entry) != NULL) {
        return 0;
    }
    /* (tests, $TTYD_RULE_TRACE: the spot the setting decides) */
    portRuleTrace("talk_prompts", portQol("talk_prompts"), "a check spot the game left unmarked ('%s'): %s",
                  entry->hitObjName, portQol("talk_prompts") ? "a prompt" : "no prompt");
    return portQol("talk_prompts");
}
#define BALLOON_CASE(hit, entry) (portBalloonCase((hit), (entry)))
#else
#define BALLOON_CASE(hit, entry) ((entry)->flags & CASE_ENTRY_FLAG_BALLOON)
#endif

/** Clears the balloon effect pointer; run from marioInit and marioReInit (the "Baloon" spelling is the original's). */
void PORT_HOOKABLE(marioBaloonInit)(void) {
    marioGetPtr()->balloonEffect = NULL;
}

/**
 * Spawns the balloon effect of the given type over Mario's head unless one is already showing.
 * Called each frame by marioBalloonMain and by the evt_mario balloon script commands (type 0 "!", type 1 the
 * "..." balloon).
 */
void PORT_HOOKABLE(marioBalloonOn)(s32 type) {
    MarioWork* mario = marioGetPtr();

    if (!(mario->dispFlags & MARIO_DISP_FLAG_BALLOON_ON)) {
        mario->dispFlags |= MARIO_DISP_FLAG_BALLOON_ON;
        mario->balloonEffect = effMarioBalloonEntry(type, NULL);
    }
}

/**
 * Like marioBalloonOn, but anchors the balloon effect to the NPC Mario can talk to and remembers it in
 * mario->balloonNpc.
 */
static inline void marioBalloonOnNpc(s32 type, NpcEntry* npc) {
    MarioWork* mario = marioGetPtr();

    if (!(mario->dispFlags & MARIO_DISP_FLAG_BALLOON_ON)) {
        mario->dispFlags |= MARIO_DISP_FLAG_BALLOON_ON;
        mario->balloonEffect = effMarioBalloonEntry(type, npc);
        mario->balloonNpc = npc;
    }
}

/** Removes the balloon over Mario's head, if any, and forgets the NPC it pointed at. */
void PORT_HOOKABLE(marioBalloonOff)(void) {
    MarioWork* mario = marioGetPtr();

    if (mario->dispFlags & MARIO_DISP_FLAG_BALLOON_ON) {
        mario->dispFlags &= ~MARIO_DISP_FLAG_BALLOON_ON;
        effDelete(mario->balloonEffect);
        mario->balloonEffect = NULL;
        mario->balloonNpc = NULL;
    }
}

/**
 * TRUE when the surface in front of Mario (hitobjFrontA) is something A can act on:
 * a map object whose hint is 1 or a case-event hit flagged for the balloon with the "front + A" condition.
 * Hits with attribute 0x800000 never count.
 */
static inline BOOL chkBalloonStand(HitEntry* hit) {
    BOOL ret = FALSE;
    CaseEntry* entry;
    s32 attr;

    if (hit != NULL) {
        attr = hitGetAttr(hit);
        if (attr & HIT_ATTR_PARTY_PASS) {
            ret = FALSE;
        } else if (attr & HIT_ATTR_MOBJ) {
            if (mobjGetHint(mobjHitObjPtrToPtr(hit)) == 1) {
                ret = TRUE;
            }
        } else {
            entry = caseCheckHitObj(hit);
            if (entry != NULL && BALLOON_CASE(hit, entry) && entry->conditionId == CASE_COND_FRONT_A) {
                ret = TRUE;
            }
        }
    }
    return ret;
}

/**
 * TRUE when the hit directly in front of Mario is a hinted map object or a balloon case event triggered by A
 * while facing or pushing it. Hits Mario passes through (marioChkBero) never count.
 */
static inline BOOL chkBalloonJump(HitEntry* hit) {
    BOOL ret = FALSE;
    CaseEntry* entry;

    if (hit != NULL) {
        if (hitGetAttr(hit) & HIT_ATTR_MOBJ) {
            if (mobjGetHint(mobjHitObjPtrToPtr(hit)) == 1) {
                ret = TRUE;
            }
        } else {
            entry = caseCheckHitObj(hit);
            if (entry != NULL) {
                if BALLOON_CASE(hit, entry) {
                    if (entry->conditionId == CASE_COND_FRONT_A || entry->conditionId == CASE_COND_PUSH_A) {
                        ret = TRUE;
                    }
                }
            } else {
                ret = FALSE;
            }
        }
        if (marioChkBero(hit)) {
            ret = FALSE;
        }
    }
    return ret;
}

/**
 * TRUE when the floor Mario stands on is a hinted map object or a balloon case event triggered by A
 * while pushing or standing on it. Attribute 0x800000 hits and pass-through hits (marioChkBero) never count.
 */
static inline BOOL chkBalloonPush(HitEntry* hit) {
    BOOL ret = FALSE;
    CaseEntry* entry;
    s32 attr;

    if (hit != NULL) {
        attr = hitGetAttr(hit);
        if (attr & HIT_ATTR_PARTY_PASS) {
            ret = FALSE;
        } else {
            if (attr & HIT_ATTR_MOBJ) {
                if (mobjGetHint(mobjHitObjPtrToPtr(hit)) == 1) {
                    ret = TRUE;
                }
            } else {
                entry = caseCheckHitObj(hit);
                if (entry != NULL) {
                    if BALLOON_CASE(hit, entry) {
                        if (entry->conditionId == CASE_COND_PUSH_A || entry->conditionId == CASE_COND_STAND_ON_A) {
                            ret = TRUE;
                        }
                    }
                } else {
                    ret = FALSE;
                }
            }
            if (marioChkBero(hit)) {
                ret = FALSE;
            }
        }
    }
    return ret;
}

/**
 * Checks whether the hit is a treasure chest (MOBJ_TreasureBox or MOBJ_BigTreasureBox):
 * -1 if it is not one, 1 if it is still closed, 0 once opened.
 * marioBalloonMain uses it so the "!" shows only over unopened chests.
 */
static inline s32 chkItemBox(HitEntry* hit) {
    MapObjectEntry* mobj;
    s32 ret = -1;

    marioGetPtr();
    if (!(hitGetAttr(hit) & HIT_ATTR_MOBJ)) {
        ret = -1;
    } else {
        mobj = mobjHitObjPtrToPtr(hit);
        if (strcmp(mobj->animName, "MOBJ_TreasureBox") == 0 ||
            strcmp(mobj->animName, "MOBJ_BigTreasureBox") == 0) {
            ret = 1;
            if (mobjCheckItemboxOpen(mobj) != 1) {
                ret = 0;
            }
        }
    }
    return ret;
}

/**
 * Per-frame update of the "!" / talk balloon over Mario,
 * run from marioMain's motion branches and Bowser's main loop (koopa.c).
 * Shows it when A would do something (case events, hinted objects, unopened chests) or an NPC can be talked to,
 * and hides it while airborne, in a paper form, slit sideways, not standing, walking or dashing,
 * or without control. Skipped entirely while a script holds the balloon (MARIO_DISP_FLAG_BALLOON_EVT).
 */
void PORT_HOOKABLE(marioBalloonMain)(void) {
    MarioWork* mario;
    NpcEntry* npc;
    s32 type;
    BOOL show;
#ifdef TARGET_PC
    int promptKind = PORT_PROMPT_NONE; /* what put the prompt up, for the log (port/prompt_check.h) */
    HitEntry* promptHit = NULL;
#define PROMPT_FROM(kind, hit) (promptKind = (kind), promptHit = (hit))
#else
#define PROMPT_FROM(kind, hit)
#endif

    mario = marioGetPtr();
    if (mario->dispFlags & MARIO_DISP_FLAG_BALLOON_EVT) {
        return;
    }
    show = FALSE;
    switch (!marioChkKey()) {
        case 0:
            break;
        default:
            marioBalloonOff();
            return;
    }

    if (chkBalloonStand(mario->hitobjFrontA)) {
        type = 0;
        show = TRUE;
        PROMPT_FROM(PORT_PROMPT_FRONT, mario->hitobjFrontA);
    }
    if (chkBalloonJump(mario->hitobjFront)) {
        type = 0;
        show = TRUE;
        PROMPT_FROM(PORT_PROMPT_FRONT, mario->hitobjFront);
    }
    if (chkBalloonPush(mario->hitobjStandOn)) {
        type = 0;
        show = TRUE;
        PROMPT_FROM(PORT_PROMPT_PUSH, mario->hitobjStandOn);
    }
#ifdef TARGET_PC
    if (portPipeByA() && portPipeUnder(mario->hitobjStandOn)) { /* remake: A goes down this pipe */
        type = 0;
        show = TRUE;
        PROMPT_FROM(PORT_PROMPT_PIPE, mario->hitobjStandOn);
    }
#endif
    if (mario->hitobjFront != NULL) {
        if (chkItemBox(mario->hitobjFront) >= 0) {
            show = chkItemBox(mario->hitobjFront);
            PROMPT_FROM(PORT_PROMPT_CHEST, mario->hitobjFront);
        }
    }

    npc = fbatNpcTalkCheck();
    if (npc != NULL) {
        if (!(npc->flags & 0x80000000)) {
            type = npc->balloonType;
            show = TRUE;
            PROMPT_FROM(PORT_PROMPT_NPC, NULL);
        }
        if (mario->balloonNpc != npc) {
            marioBalloonOff();
        }
    }

    if (mario->airTimer != 0 || (mario->flags & MARIO_FLAG_PAPER_MODE) || (mario->dispFlags & MARIO_DISP_FLAG_SLIT) ||
        (mario->currMotionId != MARIO_MOTION_STAY && (u16)(mario->currMotionId - 1) > 1)) {
        show = FALSE;
    }

#ifdef TTYD_BACKEND_AURORA
    if (show && portNoteTakesA()) {
        show = FALSE; /* a paper note nearer than the NPC takes A: the "!" is over it (notes_aurora.c) */
    }
#endif
    if (show) {
        if (type == 1) {
            marioBalloonOnNpc(type, npc);
        } else {
            marioBalloonOn(type);
            if (npc != NULL) {
                mario->balloonNpc = npc;
            }
        }
    } else {
        marioBalloonOff();
    }
#ifdef TARGET_PC
    portPromptFrame(show, promptKind, promptHit); /* $TTYD_PROMPT_LOG */
#endif
}

/**
 * TRUE when the hit is something the A button acts on:
 * a map object with hint 1 or a balloon-flagged case event with any of the A conditions (front, jump from, push,
 * stand on). Pass-through hits never count. Used by Bowser's collision code (koopa_hit.c).
 */
BOOL PORT_HOOKABLE(chkBalloon)(HitEntry* hit) {
    BOOL ret = FALSE;
    CaseEntry* entry;

    if (hit != NULL) {
        if (hitGetAttr(hit) & HIT_ATTR_MOBJ) {
            if (mobjGetHint(mobjHitObjPtrToPtr(hit)) == 1) {
                ret = TRUE;
            }
        } else {
            entry = caseCheckHitObj(hit);
            if (entry != NULL) {
                if (entry->flags & CASE_ENTRY_FLAG_BALLOON) {
                    if (entry->conditionId == CASE_COND_FRONT_A || entry->conditionId == CASE_COND_JUMP_FROM_A || entry->conditionId == CASE_COND_PUSH_A || entry->conditionId == CASE_COND_STAND_ON_A) {
                        ret = TRUE;
                    }
                }
            } else {
                ret = FALSE;
            }
        }
        if (marioChkBero(hit)) {
            ret = FALSE;
        }
    }
    return ret;
}

#ifdef PORT_MODS
#include "port/hooks/src_mario_mario_balloon.inc"
#endif
