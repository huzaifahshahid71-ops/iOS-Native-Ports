#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_FRISKBOX_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_FRISKBOX_H

class ZAction;
class ZBaseGeom;
class ZFriskBox;
class ZGEOMCLASSINFO;
class ZLIST;
class ZModifiableCloth;
namespace RTP { struct ZPropertyInfo; }
#include "openblood/engine_types.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/zstackarray.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"

// One suitcase recorded by the frisk box. The original derives from
// ZStructureBase, whose recovered layout adds no storage, so the first
// serialized member starts at offset zero.
struct sConfiscatedSuitcase : ZStructureBase {
    sConfiscatedSuitcase() {
        vSuitcaseSafePos[0] = vSuitcaseSafePos[1] = vSuitcaseSafePos[2] = 0.0f;
        rSuitcase = 0;
        bPlaced = false;
        fAddTime = g_pSysInterface->FrameTime;
    }
    sConfiscatedSuitcase(REF rItem);
    V3 vSuitcaseSafePos;                    // 0x00
    REF rSuitcase;                          // 0x0c
    bool bPlaced;                           // 0x10
    unsigned char unknown_011[3];
    float fAddTime;                         // 0x14
    static ZPropertyInfo Info;
};

typedef char check_sconfiscatedsuitcase_size[(sizeof(void *) != 4 || (sizeof(sConfiscatedSuitcase) == 0x18)) ? 1 : -1];
typedef char check_sconfiscatedsuitcase_align[(sizeof(void *) != 4 || (__alignof__(sConfiscatedSuitcase) == 4)) ? 1 : -1];

struct SFriskAccessInfo {
    int32 iDeniedCount;
    int32 bGranted;
};

struct SFriskAccessEntry {
    REF rSuit;
    SFriskAccessInfo info;
};

struct ZFriskBoxLayoutCheck;

#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/zstdlib/zmessage.h"

enum EFriskOp {
    eFriskOp_Attack = 0,
    eFriskOp_DefendAreaNormal = 1,
    eFriskOp_DefendAreaAggressive = 2,
    eFriskOp_TakeWeapons = 3
};

class ZFriskBox : public ZSTDOBJ {
    friend struct cProperties;
public:
    ZFriskBox(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZFriskBox();
    virtual void PostSave(ISerializerStream &stream);
    virtual bool PostLoad(ISerializerStream &stream);
    virtual void CalcCenSize();
    virtual void ClassFrameUpdate();
    virtual int32 ClassCommand(ZMSG Msg, void *pData);
    virtual bool CheckPointInside(const float *p0, float fDotDist) const;
    bool CheckGeomInsideEnterBox(const ZGEOM *pGeom, float fDotDist) const;
    bool CheckGeomInsideExitBox(const ZGEOM *pGeom, float fDotDist) const;
    bool CheckGeomInsideOuterBox(const ZGEOM *pGeom, float fDotDist) const;
    virtual void CopyData(const ZGEOM *Source);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    static ZMessageResolver m_msgOverrideBoxColor;
    static ZMessageResolver m_msgInitiateFrisk;
    static ZMessageResolver m_msgAccessDenied;
    static ZMessageResolver m_msgProtect;
    static ZMessageResolver m_msgUnProtect;
    static ZMessageResolver m_msgProtectedOpen;
    void ClassInit2();
    void ClassInit();
    void InitFriskBox();
    void PostClassInit2();
    void UpdateOuterBox();
    void UpdateWholeBox();
    void UpdateBiDirectionalBox();
    void UpdateSuitcaseStates();
    void GetscaleX(float &v);
    void SetscaleX(const float &v);
    void GetscaleY(float &v);
    void SetscaleY(const float &v);
    void GetscaleZ(float &v);
    void SetscaleZ(const float &v);
    void GetEnableSurrendWeapon(bool &b);
    void SetEnableSurrendWeapon(const bool &b);
    void GetEnablePickupWeaponsItems(bool &b);
    void SetEnablePickupWeaponsItems(const bool &b);
    bool IsValidModifiableCloth(REF rModifiableCloth);
    void InitiateFrisk(ZGEOM *pGeomToFrisk, int nActorIdx);
    REF GetClosestGuard(ZGEOM *pGeomToFrisk);
    void SendDirectIntrudedPerception(ZGEOM *pTargetActor);
    void AddGuardToFriskBox(REF rGuard);
    void RemoveGuardFromFriskBox(REF rGuardToRemove);
    ZAction *GetSurrendWeaponAction(ZGEOM *pActor);
    void SetHitmanIntrudedFriskBox();
    bool PlayFriskOKAnimMirrored(REF rFriskGuard);
    void AddSuitcase(REF rSuitcase);
    bool IsHitmanCarryingConfSuitcase();
    void SetEnabled(bool bEnabled) { m_bEnabled = bEnabled; }
    bool IsEnabled() const { return m_bEnabled; }
    bool IsSurrendWeaponEnabled() const { return m_bEnableSurrendWeapon; }
    bool CanPickupWeaponsItems() const { return m_bEnablePickupWeaponsItems; }
    void SetSuitcaseChecked(bool bChecked) { m_bSuitcaseChecked = bChecked; }
    void RemoveSuitcase(REF rSuitcase);
    void SetSuitcasePlaced(REF rSuitcase);
    bool IsIgnoredHMA(ZGEOM *pGeomToFrisk);
    bool IsIgnoredWeapon(REF rWeapon);
    bool IsForbiddenHMA(ZGEOM *pGeomToFrisk);
    REF IsHMHasModifiableCloth(ZGEOM *pGeomToFrisk);
    bool IsAccessGranted(ZGEOM *pGeomToFrisk);
    int AccesDenied(ZGEOM *pGeomToFrisk, bool bInc);
    void AccessGranted(ZGEOM *pGeomToFrisk);
    void ResetAccessGranted(ZGEOM *pGeomToFrisk);

private:
    friend struct ZFriskBoxLayoutCheck;
    float m_vXOOffset;                      // 0x10
    float m_vZOOffset;                      // 0x14
    float m_vX1OOffset;                     // 0x18
    REFTAB m_rGuards;                       // 0x1c
    REFTAB m_rPerfectHMAs;                  // 0x38
    REFTAB m_rForbiddenHMAs;                // 0x54
    REFTAB m_rModifiableHMAs;               // 0x70
    REFTAB m_rGuardPoints;                  // 0x8c
    REFTAB m_rIgnoredWeapons;               // 0xa8
    REF m_rProtectedDoor;                   // 0xc4
    ZStackArray<10, sConfiscatedSuitcase> m_AConfSuitCases; // 0xc8
    REFTAB m_rClothBundleTracker;           // 0x1bc
    union {                                 // 0x1d8
        struct {
            bool m_nActiveInside : 1;
            bool m_nInActiveInside : 1;
            bool m_nOuterBoxInside : 1;
            bool m_nWholeBoxInside : 1;
            bool m_nHandled : 1;
            bool m_nActorComingIn : 1;
            bool m_nActorGoingOut : 1;
            bool m_bEnabled : 1;
            bool m_bEnableSurrendWeapon : 1;
            bool m_bEnablePickupWeaponsItems : 1;
            bool m_bSuitcaseChecked : 1;
        };
        uint16 m_nVars;
    };
    unsigned char unknown_1da[2];
    V3 m_vScale;                            // 0x1dc
    eFriskOp m_eOperation;                  // 0x1e8
    V3 m_vOuterBoxSize;                     // 0x1ec
    V3 m_vBiSize;                           // 0x1f8
};

// The pinned EE toolchain ships no <stddef.h>, so member offsets are checked
// with the standard null-object address idiom in compile-time array bounds.
#define OPENBLOOD_MEMBER_OFFSET(type, member) ((unsigned int)&(((type *)0)->member))
typedef char check_zfriskbox_size[(sizeof(void *) != 4 || (sizeof(ZFriskBox) == 0x204)) ? 1 : -1];
typedef char check_zfriskbox_align[(sizeof(void *) != 4 || (__alignof__(ZFriskBox) == 4)) ? 1 : -1];

// The storage members are private in the recovered class, so their offsets
// are checked from a befriended probe. The operands are unevaluated.
#if defined(OPENBLOOD_TARGET_PS2)
struct ZFriskBoxLayoutCheck {
    typedef char check_zfriskbox_xo_offset[(OPENBLOOD_MEMBER_OFFSET(ZFriskBox, m_vXOOffset) == 0x10) ? 1 : -1];
    typedef char check_zfriskbox_guards_offset[(OPENBLOOD_MEMBER_OFFSET(ZFriskBox, m_rGuards) == 0x1c) ? 1 : -1];
    typedef char check_zfriskbox_protecteddoor_offset[(OPENBLOOD_MEMBER_OFFSET(ZFriskBox, m_rProtectedDoor) == 0xc4) ? 1 : -1];
    typedef char check_zfriskbox_suitcases_offset[(OPENBLOOD_MEMBER_OFFSET(ZFriskBox, m_AConfSuitCases) == 0xc8) ? 1 : -1];
    typedef char check_zfriskbox_clothtracker_offset[(OPENBLOOD_MEMBER_OFFSET(ZFriskBox, m_rClothBundleTracker) == 0x1bc) ? 1 : -1];
    typedef char check_zfriskbox_vars_offset[(OPENBLOOD_MEMBER_OFFSET(ZFriskBox, m_nVars) == 0x1d8) ? 1 : -1];
    typedef char check_zfriskbox_scale_offset[(OPENBLOOD_MEMBER_OFFSET(ZFriskBox, m_vScale) == 0x1dc) ? 1 : -1];
    typedef char check_zfriskbox_operation_offset[(OPENBLOOD_MEMBER_OFFSET(ZFriskBox, m_eOperation) == 0x1e8) ? 1 : -1];
    typedef char check_zfriskbox_outerboxsize_offset[(OPENBLOOD_MEMBER_OFFSET(ZFriskBox, m_vOuterBoxSize) == 0x1ec) ? 1 : -1];
    typedef char check_zfriskbox_bisize_offset[(OPENBLOOD_MEMBER_OFFSET(ZFriskBox, m_vBiSize) == 0x1f8) ? 1 : -1];
};
#endif
#undef OPENBLOOD_MEMBER_OFFSET

class ZModifiableCloth : public ZSTDOBJ {
    friend struct cProperties;
public:
    ZModifiableCloth(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZModifiableCloth();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void ClassInit();
    void CopyData(const ZGEOM *Source);
    bool IsClothModifiedToValidCloth();
    friend class ZFriskBox;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;

private:
    REF m_rHMAs;                            // 0x10
    REF m_rInventoryItem;                   // 0x14
    REF m_rHeadWear;                        // 0x18
    REF m_rAttachedBodyItem;                // 0x1c
    ZLIST *m_pAccessoryItemsList;            // 0x20
    REF m_rInvalidatingItem;                // 0x24
    bool m_bGetFrisked;                     // 0x28
    unsigned char unknown_029[3];
};

typedef char check_zmodifiablecloth_size[(sizeof(void *) != 4 || (sizeof(ZModifiableCloth) == 0x2c)) ? 1 : -1];
typedef char check_zmodifiablecloth_align[(sizeof(void *) != 4 || (__alignof__(ZModifiableCloth) == 4)) ? 1 : -1];

class CMetalDetectorAudioDef : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    CMetalDetectorAudioDef() {}
    virtual ~CMetalDetectorAudioDef();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void CopyData(ZEventBase *pSource);
    int32 Command(ZMSG Msg, void *pData);
    AUDIOREF GetScannerLoop() const { return m_iScannerLoop; }
    AUDIOREF GetWeaponFound() const { return m_iWeaponFound; }

    static ZPropertyInfo Info;

private:
    AUDIOREF m_iScannerLoop;
    AUDIOREF m_iWeaponFound;
};

typedef char check_cmetaldetectoraudiodef_size[(sizeof(void *) != 4 || (sizeof(CMetalDetectorAudioDef) == 0x38)) ? 1 : -1];

#endif
