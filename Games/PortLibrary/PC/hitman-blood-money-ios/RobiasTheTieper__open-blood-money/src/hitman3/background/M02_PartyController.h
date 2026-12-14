#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_M02_PARTYCONTROLLER_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_M02_PARTYCONTROLLER_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/zarray.h"

class ZGEOM;

struct zmsg_evm02_partycontroller_init {
    bool bVip;
    REF rThis;
};

struct zmsg_evm02_walktoparty {
    REF rElevatorPier;
    REF rElevatorUpstairs;
};

struct zmsg_evm02_partydrink {
    bool bOnPier;
    REF rDrinkPos;
    REF rGlass;
    REF rBartender;
};

struct zmsg_evm02_party_talk {
    REF rPartner;
    bool bFemalePartner;
};

enum EPartyEntityType {
    eParty_Guest = 1,
    eParty_VIPGuest = 2,
    eParty_Girl = 4,
    eParty_Hitman = 8
};

enum EPartyAction {
    eParty_WAITFORCOMMAND = 1,
    ePreParty_Wait = 2,
    ePreParty_Drink = 4,
    eMoveToParty = 8,
    eParty_Idle_Stand = 16,
    eParty_Idle_VIPStand = 32,
    eParty_Idle_Sit = 64,
    eParty_Idle_VIPSit = 128,
    eParty_Idle_Smoke = 256,
    eParty_Idle_SlapGirl = 512,
    eParty_Drink = 1024,
    eParty_Toilet = 2048,
    eParty_VIPToilet = 4096,
    eParty_Talk = 8192,
    eParty_TalkToHitman = 16384,
    eParty_Lapdance = 32768,
    eParty_Fight = 65536
};

struct SPartyEntity : ZStructureBase {
    REF rMyRef;
    EPartyEntityType eEntity;
    EPartyAction eAction;
    SPartyEntity *pActionPartner;
    float fNeed_Drink;
    float fNeed_Smoke;
    float fNeed_Piss;
    float fNeed_Horny;
    float fNeed_Agression;
    float fNeed_Talk;
    int iNum_DrinksToConsume;
    int iID;

    SPartyEntity() : pActionPartner(0), iID(-1) {}
    static ZPropertyInfo Info;
};

struct SPartyWaypoint : ZStructureBase {
    REF rMyRef;
    EPartyAction eWPType;
    SPartyEntity *pUsedBy;
    static ZPropertyInfo Info;

    SPartyWaypoint() : pUsedBy(0) {}
};

enum EPartyNeed {
    eNeed_Nothing = 0,
    eNeed_Drink = 1,
    eNeed_Piss = 2,
    eNeed_Smoke = 3,
    eNeed_Sex = 4,
    eNeed_Fight = 5,
    eNeed_Talk = 6,
    eNeed_Idle = 7,
    eNeed_WalkToParty = 8
};

class ZM02_PartyController : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZM02_PartyController();
    virtual ~ZM02_PartyController();
    const ZPropertyInfo &GetProperties() const;
    bool PostLoad(ISerializerStream &stream);
    void Init();
    void Init2();
    void End();
    int32 Command(ZMSG Msg, void *pData);
    void FrameUpdate();
    void CopyData(ZEventBase *pSource);
    void LoadSave(ISerializerStream &stream, const bool isSaving);
    void UpdateEntityNeeds();
    void CheckEntityDistances();
    void ControlGuests();
    void RemoveDeadEntities();
    SPartyEntity *GetEntityByRef(REF rActor);
    SPartyWaypoint *GetWaypointByRef(REF rWaypoint);
    SPartyWaypoint *GetWaypointByUser(SPartyEntity *pEntity);
    SPartyEntity *GetEntityByAction(int bfActionTypes);
    SPartyWaypoint *GetCustomWaypoint(int bfWPTypes, SPartyEntity *pClosest, int bfEntityType, bool bScramble);
    EPartyNeed GetEntityNeed(SPartyEntity *pEntity, bool bCheckAvailable);
    bool IsGuestOnPier(SPartyEntity *pEntity);
    bool IsEntityDead(SPartyEntity *pEntity);
    void SetEntityCommand(SPartyEntity *pEntity, EPartyAction eAction);
    void LockWaypointForEntity(SPartyWaypoint *pWaypoint, SPartyEntity *pEntity);
    void LockWaypointForEntityCouple(SPartyWaypoint *pWaypoint, SPartyEntity *pEntityMaster, SPartyEntity *pEntityPartner);
    void UnlockWaypoint(SPartyWaypoint *pWaypoint);
    void UnlockCurrentEntityWaypoint(SPartyEntity *pEntity);
    void EntityCommandFinished(SPartyEntity *pEntity);

    static ZPropertyInfo Info;

private:
    REFTAB m_rtPartyGirls;
    REFTAB m_rtSmokePoses;
    REFTAB m_rtSlapPoses;
    REFTAB m_rtGuests;
    REFTAB m_rtGuestsAtParty;
    REFTAB m_rtChairs;
    REFTAB m_rtToilets;
    REFTAB m_rtIdleStandPoses;
    REFTAB m_rtVIPGuests;
    REFTAB m_rtVIPGuestsAtParty;
    REFTAB m_rtVIPChairs;
    REFTAB m_rtVIPToilets;
    REFTAB m_rtIdleVIPStandPoses;
    REFTAB m_rtLapdancePoses;
    REF m_rBarPos;
    REF m_rBartender;
    REF m_rPierDrinkPos;
    REF m_rPierDrinkGlass;
    REF m_rElevatorPos_1;
    REF m_rElevatorPos_2;
    float m_fTimer_Needs;
    float m_fTimer_Distance;
    float m_fTimer_Control;
    float m_fTimer_RemoveDead;
    float m_fTimer_Init;
    ZMSG msg_evM02_PartyController_Init;
    ZMSG msg_evM02_WalkToParty;
    ZMSG msg_evM02_PartyDrink;
    ZMSG msg_evM02_Party_IdleStand;
    ZMSG msg_evM02_Party_IdleSit;
    ZMSG msg_evM02_Party_IdleSmoke;
    ZMSG msg_evM02_Party_Toilet;
    ZMSG msg_evM02_Party_Lapdance;
    ZMSG msg_evM02_Party_Talk;
    ZMSG msg_evM02_Party_TalkIdle;
    ZMSG msg_evM02_Party_TalkToHitman;
    ZMSG msg_evM02_Party_SlapGirl;
    ZMSG msg_evM02_Party_Fight;
    ZMSG msg_evM02_Party_ChangeToDrunken;
    ZMSG msg_evM02_ActionFinished;
    ZArray<SPartyEntity> m_PartyEntities;
    ZArray<SPartyWaypoint> m_PartyWaypoints;
};

typedef char check_zm02_partycontroller_size[(sizeof(void *) != 4 || (sizeof(ZM02_PartyController) == 0x23c)) ? 1 : -1];

#endif
