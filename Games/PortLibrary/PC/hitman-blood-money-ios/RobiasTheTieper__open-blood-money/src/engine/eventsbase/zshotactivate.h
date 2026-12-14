#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_ZSHOTACTIVATE_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_ZSHOTACTIVATE_H

#include "engine/zstdlib/reftab.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "openblood/engine_types.h"
#include "engine/geomsbase/cbaseevent.h"
class ZSTDOBJ;
class ZEventBase;
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
class ZItemTemplateWeapon;
class ZItemWeapon;
class ZProjectile;

struct SProjectilePenetrate {
    ZItemTemplateWeapon *pWeaponTemplate;
    ZProjectile *pProjectile;
    bool bPenetrate;
};

struct SHM3ProjectilePenetrate : SProjectilePenetrate {
    int32 nHitCount;
    ZItemWeapon *pWeapon;
};

class ZShotActivate : public CBaseEvent<ZSTDOBJ> {
    friend struct cProperties;
public:
    ZShotActivate();
    virtual ~ZShotActivate();
    void Init();
    void PostInit();
    void RegisterObjectWithRoom(bool bRemoveObject);
    void SetrtActivate(const REFTAB32 &reftab);
    void SetrtDelete(const REFTAB32 &reftab);
    void GetrtActivate(REFTAB32 &reftab);
    void GetrtDelete(REFTAB32 &reftab);
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void End();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    static ZMessageResolver s_msgProjectileHit;
    static ZMessageResolver s_msgCanPenetrate;
    static ZMessageResolver s_msgAdjustSoundGraph;
    static ZMessageResolver s_msgNotifyDuplicateGeom;
    static ZMessageResolver s_msgActivate;
    static ZMessageResolver s_msgExplosionSplash;
    static ZMessageResolver s_msgExplosionSplashDelayed;
    void CopyData(ZEventBase *pSource);
    virtual void OnActivate();
private:
    REF *m_pActivate; // 0x30
    REF *m_pDelete; // 0x34
    int32 m_iNumActivate; // 0x38
    int32 m_iNumDelete; // 0x3c
    bool m_bDoneOnce; // 0x40
    unsigned char unknown_041[0x3];
    REF m_rNotifyDuplicateGeom; // 0x44
    uint8 m_iExplosionSplashDelayed; // 0x48
    unsigned char unknown_049[0x3];
    float m_fHitpoints; // 0x4c
    float m_fDamageThreshold; // 0x50
};

class ZShotPenetrate : public CBaseEvent<ZSTDOBJ> {
public:
    ZShotPenetrate();
    static ZPropertyInfo Info;
    virtual ~ZShotPenetrate();
    const ZPropertyInfo &GetProperties() const;
    int32 Command(ZMSG Msg, void *pData);
    static ZMSG s_msgCanPenetrate;
private:
};

typedef char check_zshotpenetrate_size[(sizeof(void *) != 4 || (sizeof(ZShotPenetrate) == 0x30)) ? 1 : -1];

class ZROOM;

class ZRoomShotActivateList : public CBaseEvent<ZROOM> {
public:
    ZRoomShotActivateList();
    static ZPropertyInfo Info;
    virtual ~ZRoomShotActivateList();
    const ZPropertyInfo &GetProperties() const;
    int32 Command(ZMSG Msg, void *pData);
    void AddObjectToList(ZGEOM *pGeom);
    void RemoveObjectFromList(ZGEOM *pGeom);
    static ZMessageResolver m_msgGetList;
private:
    REFTAB m_List; // 0x30
};

typedef char check_zroomshotactivatelist_size[(sizeof(void *) != 4 || (sizeof(ZRoomShotActivateList) == 0x4c)) ? 1 : -1];

#endif
