#ifndef OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLHIDEOUT_H
#define OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLHIDEOUT_H

#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
class ZHM3LevelControlHideout : public ZHM3LevelControl {
public:
    virtual ~ZHM3LevelControlHideout();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void Init2();
    void PostInit2();
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void End();
    void MusicInit();
    void CharacterKilled(REF rCharacter);
    void MissionCompleted();
    void InsertAddAmmoType(EHM3ItemType eAmmoType);
    bool IsAmmoTypeAvailable(EHM3ItemType eAmmoType);
    bool CheckItem(REF rItem);
    bool CheckCustomWeaponState(REF rItem);
    void ReplaceCustomPistolWithDualShit(ZHM3ItemWeapon *pOrigweapon, sSuitcaseItem &suitcaseitem);
    static ZPropertyInfo Info;
private:
    EHM3ItemType m_eAvailableAmmoType[15]; // 0x5d8
    int m_iNumberOfAmmoTypes; // 0x614
};

#endif
