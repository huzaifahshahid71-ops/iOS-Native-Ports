#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_LIGHTSWITCH_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_LIGHTSWITCH_H
#include "openblood/engine_types.h"

class ZGEOM;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "hitman3/characters/hm3actor.h"

enum {
    MSG_LevelCtrlLightSwitchChanged = 0x857,
    MSG_LightSwitchSubscribe = 0x85c
};

struct SActorSwitchDist {
    REF rActor;
    REF rSwitch;
    float fDist;
};

struct _zmsg_levelctrl_lightswitchchanged {
    REF ractor1;
    REF ractor2;
    REF ractor3;
    REF ractor4;
    REF ractor5;
    REF ractor6;
    REF ractor7;
    REF ractor8;
    REF rswitch1;
    REF rswitch2;
    REF rswitch3;
    REF rswitch4;
    REF rswitch5;
    REF rswitch6;
    REF rswitch7;
    REF rswitch8;
    int istate;
};

typedef _zmsg_levelctrl_lightswitchchanged zmsg_levelctrl_lightswitchchanged;

int QSortCompareFunc_ActorSwitchDist(const void *elem1, const void *elem2);

class ZLightSwitch : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZLightSwitch();
    virtual ~ZLightSwitch();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void Init2();
    void PostInit();
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    bool IsSubscribed(ZHM3Actor *pActor) const;
    bool GetState() const { return m_bState; }
    void SetParent(ZGEOM *pParentSwitch) { m_pParentSwitch = pParentSwitch; }
    void SetInitiallyOn(bool bInitiallyOn) { m_bInitiallyOn = bInitiallyOn; }
    void Toggle(bool bFirstOnly, bool bMainPowerJustSetOff);
    void AddAffectedRooms(REFTAB *pRooms);
    void AddOnGeoms(REFTAB *pGeoms);
    void AddOffGeoms(REFTAB *pGeoms);
    void CheckIfAllBroken();
    void RemoveBrokenLights();

    static ZPropertyInfo Info;
    static ZMessageResolver s_msgToggleOn;
    static ZMessageResolver s_msgToggleOff;
    static ZMessageResolver s_msgToggleOnAsFriends;
    static ZMessageResolver s_msgToggleOffAsFriends;
    static ZMessageResolver s_msgActionMessage;
    static ZMessageResolver s_msgActivateDelayed;
    static ZMessageResolver s_msgDeactivateDelayed;
    static ZMessageResolver s_msgMainPowerOn;
    static ZMessageResolver s_msgMainPowerOff;

private:
    void NotifyLevelControl(bool bLightJustBroke);
    void FindActors(SActorSwitchDist *pList, unsigned int iMaxActors);
    void PopulateOnOffLists();
    void PlaySwitchSound();
    void SendMessageToFriendSwitches(ZMSG Msg, bool bConvert);
    void SetLightStateInAffectedRooms(uint32 iState);

    AUDIOREF m_rSwitchSound;
    REFTAB m_AffectedRooms;
    bool m_bInitiallyOn;
    REFTAB m_OnGeoms;
    REFTAB m_OffGeoms;
    REFTAB m_FriendSwitches;
    ZGEOM *m_pParentSwitch;
    REFTAB m_List;
    bool m_bState;
    bool m_bAllBroken;
    bool m_bMainPower;
    REFTAB m_Subscribers;
    float m_fDelay;
};

typedef char check_zlightswitch_size[(sizeof(void *) != 4 || (sizeof(ZLightSwitch) == 0xec)) ? 1 : -1];

#endif
