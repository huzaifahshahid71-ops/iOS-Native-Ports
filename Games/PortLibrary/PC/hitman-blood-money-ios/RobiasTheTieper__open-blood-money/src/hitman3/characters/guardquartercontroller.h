#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_GUARDQUARTERCONTROLLER_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_GUARDQUARTERCONTROLLER_H

#include "openblood/engine_types.h"
#include "hitman3/characters/hm3itemtype.h"
#include "engine/zstdlib/reftab.h"
#include "engine/geomsbase/cbaseevent.h"
class ZBoxPrimitive;
class ZGEOM;
#include "engine/geomsbase/zpropertyinfo.h"

class ZHM3ItemWeapon;
class ZHM3ItemTemplateWeapon;

enum eGQCTaskType {
    eGQCTaskType_None = 0,
    eGQCTaskType_PickUpWeapon = 1,
    eGQCTaskType_PickUpDeadBody = 2,
    eGQCTaskType_PickUpSuitcase = 3
};

struct _sGQCTask {
    eGQCTaskType type;
    REF rtarget;
};

typedef _sGQCTask sGQCTask;

class ISerializerStream;
class ZLevelLinking;

class ZWeaponStorage : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    enum {
        MAX_WEAPONS_IN_BOX = 28,
        MAX_RIFLES_IN_BOX = 14,
        MAX_PISTOLS_IN_BOX = 14
    };

    ZWeaponStorage();
    virtual ~ZWeaponStorage();
    virtual bool PostLoad(ISerializerStream &stream);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void Init();
    static ZPropertyInfo Info;
    void InitializeStorageWithWeapon(ZHM3ItemTemplateWeapon *pTemplate, int iMaxWeaponsOfType);
    void PlaceWeaponInStorage(ZHM3ItemWeapon *pWeapon);
    void RemoveWeaponFromStorage(ZHM3ItemWeapon *pWeapon);
    bool CanAddWeaponToStorage(ZHM3ItemWeapon *pWeapon);
    int NrOfWeaponInStorage(EHM3ItemType eWeaponType);
    bool IsWeaponInStorage(EHM3ItemType eWeaponType);
    REF GetWeaponRefFromStorage(EHM3ItemType eWeaponType);
    void GetStoragePosDir(float *pos, float *dir);
private:
    void UpdateStorage();
    void RepositionWeapons();
    bool IsRifle(ZHM3ItemWeapon *pWeapon);
    bool AddWeapon(ZHM3ItemWeapon *pWeapon);
    bool RemoveWeapon(ZHM3ItemWeapon *pWeapon);

    M33 m_mMat; // 0x30
    V3 m_vPos; // 0x54
    V3 m_vSize; // 0x60
    int m_iNrOfRiflesInBox; // 0x6c
    int m_iNrOfPistolsInBox; // 0x70
    ZHM3ItemWeapon *m_aWeapons[28]; // 0x74
    REF m_rUsePos; // 0xe4
};

enum eBoxType {
    NORMAL = 0,
    SMUGGLE = 1
};

class ZHitmanWeaponStorage : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
    friend class ZHitman3;
public:
    ZHitmanWeaponStorage();
    virtual ~ZHitmanWeaponStorage();
    virtual bool PostLoad(ISerializerStream &stream);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void Init();
    virtual void Init2();
    static ZPropertyInfo Info;
    struct sStorageGrid {
        sStorageGrid();
        void ResetStorage();
        void InitializeSlotSize(float *vContainerSize);
        void CalculateLocalSlotCenterPosition(float *vCenterPos, int iLayer, int iIndx, int iSlots);
        void FindConsecutiveFreeSlots(int iSlots, int &iLayer, int &iIndx);
        void OccupySlots(int iLayer, int iIndx, int iSlots);

        int32 m_aLayers[2]; // 0x00
        V3 m_vSlotSize; // 0x08
    };

    bool IsNormalStorage() { return m_eType == NORMAL; }
    void PlaceWeaponInStorage(ZHM3ItemWeapon *pWeapon);
    bool CanAddWeaponToStorage(ZHM3ItemWeapon *pWeapon);
    bool IsRifle(ZHM3ItemWeapon *pWeapon);
    bool AddWeapon(ZHM3ItemWeapon *pWeapon);
    bool RemoveWeapon(ZHM3ItemWeapon *pWeapon);
    int NrOfCustomWeaponsInStorage();
    void EmptyStorage(ZLevelLinking *pLevelLinking);

private:
    void UpdateStorage();
    void RepositionWeapons();

    sStorageGrid m_Storage; // 0x30
    eBoxType m_eType;
    M33 m_mMat; // 0x48
    V3 m_vPos; // 0x6c
    V3 m_vSize; // 0x78
    int m_iNrOfRiflesInBox; // 0x84
    int m_iNrOfPistolsInBox; // 0x88
    ZHM3ItemWeapon *m_aWeapons[28]; // 0x8c
    float m_fAllowUpdateStorageTime; // 0xfc
};

class ZGuardQuarterController : public CBaseEvent<ZBoxPrimitive> {
    friend struct cProperties;
public:
    ZGuardQuarterController();
    virtual ~ZGuardQuarterController();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void Init();
    virtual void CopyData(ZEventBase *pSource);
    static ZPropertyInfo Info;
    void InitializeWeaponStorage(REF rWeaponTemplate);
    void RegisterActor(REF rActor);
    void DelegateTask(sGQCTask task);
    void AcceptTask(sGQCTask task);
    void TaskDone(REF rGuard);
    void ActorNotAvailable(REF rGuard);
    bool CanAddWeaponToStorage(REF rWeapon);
    void PlaceWeaponInStorage(REF rWeapon);
    void RemoveWeaponFromStorage(REF rWeapon);
    void GetStoragePosDirRef(float *pos, float *dir, REF &rBox);
    bool IsWeaponInStorage(REF rWeaponTemplate);
    REF GetWeaponRefFromStorage(REF rWeaponTemplate);
    REF GetClosestBodyBagBox(ZGEOM *pActor);
    void DecreaseBodyBagBoxCapacity(REF rBox);
private:
    REFTAB32 m_rGuards; // 0x30
    int8 m_iAvailableGuards; // 0xdc
    int8 m_iNrOfGuards; // 0xdd
    bool m_bTaskAccepted; // 0xde
    unsigned char unknown_0df[0x1];
    REF m_rWeaponStorage; // 0xe0
    ZWeaponStorage *m_pWeaponStorage; // 0xe4
};

#endif
