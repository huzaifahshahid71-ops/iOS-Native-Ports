#ifndef PORT_DUO_TEAM_H
#define PORT_DUO_TEAM_H

/* The duo moves' choreography (duo_team_pc.c): each partner's file (duo_team_<partner>_pc.c) gives its two moves'
 * scripts and the partner's poses by role (team_beats.h's PortTeamPoses). */
#include "team_beats.h"
/* (what the choreography scripts use: the battle's units and commands, the camera, effects and sounds) */
#include "battle/battle.h"
#include "battle/battle_camera.h"
#include "battle/battle_event_cmd.h"
#include "battle/battle_event_default.h"
#include "battle/battle_sub.h"
#include "battle/battle_unit.h"
#include "evt/evt_audience.h"
#include "evt/evt_cmd.h"
#include "evt/evt_eff.h"
#include "evt/evt_snd.h"
#include "manager/evtmgr_cmd.h"

#ifdef __cplusplus
extern "C" {
#endif

/* duo_team_goombella_pc.c */
extern const PortTeamPoses gDuoPosesGoombella;
extern EvtWord duo_twin_bonk[];
extern EvtWord duo_bonk_barrage[];
/* duo_team_koops_pc.c */
extern const PortTeamPoses gDuoPosesKoops;
extern EvtWord duo_shell_stomp[];
extern EvtWord duo_shell_quake[];
/* duo_team_yoshi_pc.c */
extern const PortTeamPoses gDuoPosesYoshi;
extern EvtWord duo_flutter_drop[];
extern EvtWord duo_yoshi_rush[];
/* duo_team_flurrie_pc.c */
extern const PortTeamPoses gDuoPosesFlurrie;
extern EvtWord duo_cloud_crush[];
extern EvtWord duo_gale_crush[];
/* duo_team_vivian_pc.c */
extern const PortTeamPoses gDuoPosesVivian;
extern EvtWord duo_shade_smash[];
extern EvtWord duo_inferno_smash[];
/* duo_team_bobbery_pc.c */
extern const PortTeamPoses gDuoPosesBobbery;
extern EvtWord duo_blast_bounce[];
extern EvtWord duo_mega_blast[];
/* duo_team_mowz_pc.c */
extern const PortTeamPoses gDuoPosesMowz;
extern EvtWord duo_slap_smash[];
extern EvtWord duo_dizzy_smash[];

/* duo_team_pc.c: a plain stand-in (Mario's stomp, then the partner's leap onto the foe, a beat each) for a move
 * whose own choreography isn't written yet */
extern EvtWord duo_team_generic[];

#ifdef __cplusplus
}
#endif

#endif
