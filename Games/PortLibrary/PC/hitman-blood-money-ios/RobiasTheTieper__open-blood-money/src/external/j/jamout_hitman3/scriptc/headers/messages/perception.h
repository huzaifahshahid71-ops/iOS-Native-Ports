#ifndef OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_PERCEPTION_H
#define OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_PERCEPTION_H

#include "openblood/engine_types.h"
#include "engine/ScriptInterfaces/v3.h"
#include "hitman3/gui/interestlevel.h"
#include "engine/geomsbase/zgeom.h"

void ScriptSendCommand(ZGEOM *pGeom, ZMSG msg, void *pData);

enum _ePerceptionInfo {
    ePerceptionInfo_NONE = 0,
    ePerceptionInfo_BODYNUDE = 1,
    ePerceptionInfo_HITMANNEARBODY = 2,
    ePerceptionInfo_PICKLOCK = 3,
    ePerceptionInfo_SNEAK = 4,
    ePerceptionInfo_TRESPASS = 5,
    ePerceptionInfo_RUNNING = 6,
    ePerceptionInfo_ATTACKING = 7,
    ePerceptionInfo_CHANGINGCLOTHES = 8,
    ePerceptionInfo_DRAGGINGMALEBODY = 9,
    ePerceptionInfo_DRAGGINGFEMALEBODY = 10,
    ePerceptionInfo_HASGUN = 11,
    ePerceptionInfo_HASNONGUN = 12,
    ePerceptionInfo_CLIMBLADDERWALLWINDOW = 13,
    ePerceptionInfo_HELPREQUEST = 14,
    ePerceptionInfo_HIDDINGINCLOSET = 15,
    ePerceptionInfo_FORCEDPERCEPTION = 16,
    ePerceptionInfo_BODYLYINGAROUND = 17,
    ePerceptionInfo_SUITCASELYINGAROUND = 18,
    ePerceptionInfo_HMLOKINGTHROUGHKEYHOLE = 19,
    ePerceptionInfo_NOTORIETY = 20,
    ePerceptionInfo_FIREARM = 21,
    ePerceptionInfo_INTRUDING = 22,
    ePerceptionInfo_BROKENCAMERA = 23,
    ePerceptionInfo_HMONELEVATORTOP = 24,
    ePerceptionInfo_DISGUISESUSPECTED = 25,
    ePerceptionInfo_HITMANTHROWING = 26
};

typedef _ePerceptionInfo ePerceptionInfo;

enum _ePerceptionType {
    ePerceptionType_HitmanHidingInCloset = 0,
    ePerceptionType_TargetVisible = 1,
    ePerceptionType_HitmanVisible = 2,
    ePerceptionType_HitmanHumanShield = 3,
    ePerceptionType_HitmanIntrudedFriskBox = 4,
    ePerceptionType_CoverBlown = 5,
    ePerceptionType_DenyHitmanAccess = 6,
    ePerceptionType_InvalidClothDeny = 7,
    ePerceptionType_FriskHitman = 8,
    ePerceptionType_HitmanTrespasing = 9,
    ePerceptionType_HitmanClimbing = 10,
    ePerceptionType_CorpseVisible = 11,
    ePerceptionType_BloodTrail = 12,
    ePerceptionType_BloodStain = 13,
    ePerceptionType_WeaponVisible = 14,
    ePerceptionType_ItemVisible = 15,
    ePerceptionType_SourceNotVisible = 16,
    ePerceptionType_FightController_RequestAssistance = 17,
    ePerceptionType_Sound_StartMarker = 18,
    ePerceptionType_Sound_Shot = 19,
    ePerceptionType_Sound_Pain = 20,
    ePerceptionType_Sound_Impact = 21,
    ePerceptionType_Sound_Explosion = 22,
    ePerceptionType_Sound_Die = 23,
    ePerceptionType_Sound_Strangulated = 24,
    ePerceptionType_Sound_SilentShot = 25,
    ePerceptionType_Sound_CutThroat = 26,
    ePerceptionType_Sound_Empty = 27,
    ePerceptionType_Sound_Moaning = 28,
    ePerceptionType_Sound_FootStep = 29,
    ePerceptionType_Sound_Distraction = 30,
    ePerceptionType_Sound_HelpRequest = 31,
    ePerceptionType_Sound_Door = 32,
    ePerceptionType_Sound_HitmanSuspicious = 33,
    ePerceptionType_Sound_HitmanThreatening = 34,
    ePerceptionType_Sound_EndMarker = 35,
    ePerceptionType_Radio_TargetLost = 36,
    ePerceptionType_Radio_DeadBodyFound = 37,
    ePerceptionType_Damage = 38,
    ePerceptionType_InterestPoint = 39,
    ePerceptionType_InterestPoint_Food = 40,
    ePerceptionType_InterestPoint_Drink = 41,
    ePerceptionType_InterestPoint_Toilet = 42,
    ePerceptionType_BeingPushed = 43,
    ePerceptionType_Uninitialized = 44
};

typedef _ePerceptionType ePerceptionType;

// The two REF slots are 32 bits on the PlayStation 2, and the script receives
// this payload verbatim (the perception message has no field-conversion layout).
// Typing them as REF would widen the struct natively and shift every field
// after the source into the wrong guest offset, so the script would read a REF
// where the interest level belongs and send commands to a bogus object.
struct _sPerception {
    ePerceptionType type;
    float distance;
    v3 pos;
    endian_REF source;
    eInterestlevel level;
    endian_REF dress;
    float time;
    ePerceptionInfo info;
};

typedef _sPerception sPerception;
typedef sPerception zmsg_perception;

enum {
    MSG_Perception = 0x91f
};

inline void SendPerceptionCommand(ZGEOM *pGeom, ePerceptionType type, float distance, v3 pos, REF source, eInterestlevel level, REF dress, float time, ePerceptionInfo info) {
    sPerception _xmit_data;
    _xmit_data.type = type;
    _xmit_data.distance = distance;
    _xmit_data.pos = pos;
    _xmit_data.source = source;
    _xmit_data.level = level;
    _xmit_data.dress = dress;
    _xmit_data.time = time;
    _xmit_data.info = info;
    pGeom->SendCommand(MSG_Perception, &_xmit_data, 0);
}

inline void SendPerception(ZGEOM *pGeom, ePerceptionType type, float distance, v3 pos, REF source, eInterestlevel level, REF dress, float time, ePerceptionInfo info) {
    sPerception _xmit_data;
    _xmit_data.type = type;
    _xmit_data.distance = distance;
    _xmit_data.pos = pos;
    _xmit_data.source = source;
    _xmit_data.level = level;
    _xmit_data.dress = dress;
    _xmit_data.time = time;
    _xmit_data.info = info;
    ScriptSendCommand(pGeom, MSG_Perception, &_xmit_data);
}

#endif
