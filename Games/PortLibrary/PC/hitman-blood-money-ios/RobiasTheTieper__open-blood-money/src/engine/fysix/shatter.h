#ifndef OPENBLOOD_INCLUDE_ENGINE_FYSIX_SHATTER_H
#define OPENBLOOD_INCLUDE_ENGINE_FYSIX_SHATTER_H

#include "openblood/engine_types.h"

class REFTAB32;
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/fysix/rigidbodypool.h"
#include "engine/zstdlib/reftab.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "engine/geomsbase/zsndobj.h"
#include "engine/enginedata/materialdescriptiondb.h"

class ZGEOM;
class ZROOM;
class ISerializerStream;
struct SHitInfo;
struct COLI;
struct SExplosion;
struct SRigidBodyVelocity;

enum EShatterStatus {
    SHATTER_Frozen = 0x1,
    SHATTER_ProjectileHit = 0x2,
    SHATTER_AlignPivot = 0x4,
    SHATTER_Vital = 0x8
};

class ZShatter : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZShatter();
    void GetVital(bool &bVital);
    void GetFrozen(bool &bFrozen);
    void GetProjectileHit(bool &bProjectileHit);
    void GetAlignPivot(bool &bAlignPivot);
    void GetRemains(REFTAB32 &rtRemains);
    void GetRemovals(REFTAB32 &rtRemovals);
    virtual ~ZShatter();
    bool PostLoad(ISerializerStream &stream);
    void Init();
    void Init2();
    void End();
    int32 Command(ZMSG Msg, void *pData);
    uint32 Setup();
    void RegisterShatterObjectWithRoom(bool bRemoveObject);
    const ZPropertyInfo &GetProperties() const;
    void CopyData(ZEventBase *pSource);
    static void NukeIt();
    void SetAlignPivot(const bool &align);
    void SetProjectileHit(const bool &shot);
    void SetFrozen(const bool &frozen);
    void SetVital(const bool &vital);

    static ZPropertyInfo Info;

private:
    void HandleActivation();
    void SetRemovals(const REFTAB32 &removals);
    void SetRemains(const REFTAB32 &remains);
    void HandleHit(const SHitInfo *pData);
    void HandleCollision(const COLI *pData);
    void HandleExplosion(const SExplosion *pData);
    bool PrepareShards(ZGROUP *&pShardsGroup, uint32 lMinShards, Shards *leftovers);
    void ActivateShards(ZGROUP *pShardsGroup, SRigidBodyVelocity *pRBVel, SExplosion *pExplo,
        float fSpin, Shards *leftovers);

    uint8 m_Status;                 // 0x30 EShatterStatus bits
    unsigned char unknown_031[3];
    uint32 m_lShards;               // 0x34
    REF *m_pRemovals;               // 0x38
    REF *m_pRemains;                // 0x3c
    REF m_rShardsGroup;             // 0x40
    AUDIOREF m_rSound;              // 0x44
    AUDIOREF m_rMaterial;           // 0x48
    AUDIOREF m_rShardMaterial;      // 0x4c
    float m_fEnergy;                // 0x50

    static uint32 m_lAllShards;
    static uint32 m_lMaxShards;
    static uint32 m_lNumShatter;
    static ZRigidBodyPool *m_pShardPool;

public:
    static ZMessageResolver m_msgProjectileHit;
    static ZMessageResolver m_msgCanPenetrate;
    static ZMessageResolver m_msgCollision;
    static ZMessageResolver m_msgExplodeBomb;
    static ZMessageResolver m_msgActivate;
    static ZMessageResolver m_msgSetMaterial;
    static ZMessageResolver m_msgSetVelocity;
    static ZMessageResolver m_msgFreeze;
    static ZMessageResolver m_msgThaw;
    static ZMessageResolver m_msgRemove;

    static TAudioPropertyID m_SoundMaterial;
};

class ZRoomShatterList : public CBaseEvent<ZROOM> {
public:
    friend class ZShatter;
    ZRoomShatterList();
    virtual ~ZRoomShatterList();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual int32 Command(ZMSG Msg, void *pData);

    static ZPropertyInfo Info;
    static ZMessageResolver m_msgGetList;

private:
    void AddObjectToList(ZGEOM *pGeom);
    void RemoveObjectFromList(ZGEOM *pGeom);

    REFTAB m_List;  // 0x30
};

typedef char check_zroomshatterlist_size[(sizeof(void *) != 4 || (sizeof(ZRoomShatterList) == 0x4c)) ? 1 : -1];
typedef char check_zshatter_size[(sizeof(void *) != 4 || (sizeof(ZShatter) == 0x54)) ? 1 : -1];

#endif
