// Mario's riding-Yoshi motion: clears his motion state when he gets on Yoshi (party_yoshi.c moves them both).
#include "port_hook.h"
#include "motion/mot_yoshi.h"
#include "evt/evt_bero.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "party.h"
#include "pmario_sound.h"
#ifdef PORT_MODS
#include "port/hooks/src_motion_mot_yoshi.h"
#endif

/**
 * Motion while Mario rides Yoshi: on entry clears his jump flags, speed and every collision hit,
 * and sets the front pose without a shadow; party_yoshi.c then moves and animates both of them.
 */
void PORT_HOOKABLE(mot_yoshi)(void) {
    MarioWork* mario = marioGetPtr();

    if (mario->trigFlags & MARIO_TRIG_FLAG_IS_STARTING_NEW_MOTION) {
        mario->trigFlags &= ~MARIO_TRIG_FLAG_IS_STARTING_NEW_MOTION;
        mario->flags &= ~(MARIO_FLAG_IS_JUMPING | MARIO_FLAG_IS_FALLING | MARIO_FLAG_IS_STEPPING | MARIO_FLAG_HAS_INPUT_JUMP);
        mario->dispFlags |= MARIO_DISP_FLAG_FRONT_POSE;
        mario->dispFlags |= MARIO_DISP_FLAG_NO_SHADOW;
        mario->multiTimer = 0;
        mario->airTimer = 0;
        mario->currSubMotionId = 0;
        mario->baseSpeed = 0.0f;
        mario->hitobjFrontA = 0;
        mario->hitobjFront = 0;
        mario->hitobjStandOn = NULL;
        mario->hitobjPush = NULL;
        mario->hitobjWall = 0;
        mario->hitobjHead = 0;
        mario->hitobjUnder = 0;
    }
}

/**
 * Cleanup when Mario gets off Yoshi: stops Yoshi's running sound,
 * clears the door (bero) offsets and restores Mario's pose, shadow and draw offsets.
 */
void PORT_HOOKABLE(mot_yoshi_post)(void) {
    PartyEntry* party;
    MarioWork* mario;

    party = partyGetPtr(marioGetPartyId());
    mario = marioGetPtr();
#ifdef TARGET_PC
    if (party != NULL && party->yoshiPsndSFXId != -1) { /* (Yoshi may be gone already) */
        psndSFXOff(party->yoshiPsndSFXId);
        party->yoshiPsndSFXId = -1;
    }
#else
    if (party->yoshiPsndSFXId != -1) {
        psndSFXOff(party->yoshiPsndSFXId);
        party->yoshiPsndSFXId = -1;
    }
#endif
    bero_clear_Offset();
    mario->dispFlags &= ~MARIO_DISP_FLAG_FRONT_POSE;
    mario->dispFlags &= ~MARIO_DISP_FLAG_NO_SHADOW;
    mario->dispOfs = (Vec){0.0f, 0.0f, 0.0f};
    mario->dispOfs2 = (Vec){0.0f, 0.0f, 0.0f};
}

#ifdef PORT_MODS
#include "port/hooks/src_motion_mot_yoshi.inc"
#endif
