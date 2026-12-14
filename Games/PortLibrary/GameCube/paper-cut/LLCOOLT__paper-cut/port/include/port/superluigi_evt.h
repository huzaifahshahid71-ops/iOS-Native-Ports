#ifndef PORT_SUPERLUIGI_EVT_H
#define PORT_SUPERLUIGI_EVT_H

/* Script functions used by Luigi's partners' field abilities. */
typedef struct PartyEntry PartyEntry;
#include "party.h"
#include "evt/evt_cmd.h"
#include "evt/evt_bero.h"
#include "evt/evt_case.h"
#include "driver/casedrv.h"
#include "evt/evt_cam.h"
#include "evt/evt_eff.h"
#include "evt/evt_fade.h"
#include "evt/evt_item.h"
#include "evt/evt_map.h"
#include "evt/evt_mario.h"
#include "evt/evt_mobj.h"
#include "evt/evt_msg.h"
#include "evt/evt_npc.h"
#include "evt/evt_party.h"
#include "evt/evt_pouch.h"
#include "evt/evt_seq.h"
#include "evt/evt_snd.h"
#include "evt/evt_story.h"
#include "evt/evt_sub.h"
#include "driver/npcdrv.h"
#include "driver/animdrv.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "party/party_move.h"
#include "party/party_hit.h"
#include "pmario_sound.h"

USER_FUNC(evt_sl_ability_done);
USER_FUNC(evt_sl_point_off);
USER_FUNC(evt_sl_where);
USER_FUNC(evt_sl_prompt);
USER_FUNC(evt_sl_swim_point);
USER_FUNC(evt_sl_swim_clear);

/* A friend's run at a troublemaker in the audience: every friend's battle unit data tag 6 (luigi_partners_pc.c) */
extern EvtWord portSlFriendAudienceAttack[];
/* A friend's turn toward x = LW(0) before a trip, and his run home turned toward it (luigi_partners_pc.c); both
   CALL_CHILD, both overwrite LW(15) */
extern EvtWord portSlFriendFaceTo[];
extern EvtWord portSlFriendGoHome[];

#endif
