#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZLIGHT_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZLIGHT_H

#include "engine/geomsbase/zgeom.h"
#include "engine/zstdlib/reftab.h"
#include "openblood/eglobaltreetype.h"
#include "openblood/engine_types.h"

class ISerializerStream;

// Reference table passed to the exclude-list accessors; its full layout is
// recovered separately, so only the name is needed here.
struct REFTAB32;

// m_lLightCon bit 2 records whether the light follows its parent's bounds;
// SetParentBound sets it and GetParentBound reads it back.
enum ZLIGHT_CONTROL_MASK {
    LIGHT_DISABLED = 0x1,
    LIGHT_SCATTER = 0x2,
    LIGHT_PARENT_BOUND = 0x4,
    LIGHT_ATTRIBUTE_CHANGED = 0x8,
    LIGHT_PARENT_BOUND_BIT = 2
};

enum ZLIGHT_BASEGEOM_CONTROL {
    BASEGEOM_LIGHT_OFF = BASEGEOM_NoDraw
};

enum {
    GEOMCLASS_OmniLight = 0x800024
};

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

class ZLIGHT : public ZGEOM {
    friend struct cProperties;
public:
    ZLIGHT(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZLIGHT();
    virtual void Activate(bool bActive);
    virtual void ClassInit();
    virtual void CopyData(const ZGEOM *Source);
    virtual void Enable();
    virtual void Disable();
    virtual void SetMultiplier(const float fMultiplier);
    virtual void SetDiffuseColor(uint32 dwColor);
    virtual void MakeLightUnique();
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    void CalcCenSize();
    void ActivateStaticShadows(bool bActive);
    static ZPropertyInfo Info;
    eGlobalTreeType GetBoundTreeType();

    bool DisableParentBoundAdjust();

    bool IsGeomExcluded(REF rGeom) const;
    REF GetMasterLight() { return m_rMasterLight; }
    uint32 LightCon() const { return m_lLightCon; }
    bool LightAttributeChanged() const {
        if (m_lLightCon & LIGHT_ATTRIBUTE_CHANGED) {
            return true;
        }
        return false;
    }
    void SetLightAttributeChanged(bool bChanged) {
        if (bChanged) {
            m_lLightCon |= LIGHT_ATTRIBUTE_CHANGED;
        } else {
            m_lLightCon &= ~LIGHT_ATTRIBUTE_CHANGED;
        }
    }

    unsigned int m_lLightCon;                      // 0x10
    unsigned int *m_pExcludeList;                  // 0x14
    REF m_rMasterLight;                            // 0x18
    unsigned int *m_pStaticShadowList;             // 0x1c

private:
    // Vtable slot 5 in the original class; the lifecycle hook updates the
    // geometry this light wraps and reports success. Ordinary member for the
    // same reason as the other overrides above.
    bool PostLoad(ISerializerStream &stream);
    void GetParentBound(bool &parent_bound);
    void GetExcludeList(REFTAB32 &rtExcludeList);
    void SetExcludeList(const REFTAB32 &rtExcludeList);
    void SetStaticShadowList(const REFTAB32 &rtStaticShadowList);
    void GetStaticShadowList(REFTAB32 &rtStaticShadowList);
    void SetParentBound(const bool &parent_bound);
    friend struct ZLIGHTLayoutCheck;
};

int binarySearch(const uint32 *sortedArray, int first, int last, REF key);

int CmpUint32(const void *p1, const void *p2);

// The light subclasses below add no code-visible state except where noted.
// Their sizes and member offsets come from the debug type records; the class
// identity accessors are the per-class forms of the ZLIGHT ones above.
class ZSPOTLIGHT : public ZLIGHT {
public:
    ZSPOTLIGHT(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZSPOTLIGHT();
    virtual void CalcCenSize();
    virtual void CopyData(const ZGEOM *Source);
    virtual void SetMultiplier(const float fMultiplier);
    virtual void SetDiffuseColor(uint32 dwColor);
    virtual float GetHotSpotAngle() const;
    virtual float GetFallOffAngle() const;
    virtual float GetNearRange() const;
    virtual float GetFarRange() const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
};

class ZSPOTLIGHTSQUARE : public ZLIGHT {
public:
    ZSPOTLIGHTSQUARE(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZSPOTLIGHTSQUARE();
    virtual void CalcCenSize();
    virtual void CopyData(const ZGEOM *Source);
    virtual void SetMultiplier(const float fMultiplier);
    virtual void SetDiffuseColor(uint32 dwColor);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
};

class ZOMNILIGHT : public ZLIGHT {
public:
    ZOMNILIGHT(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZOMNILIGHT();
    virtual void SetMultiplier(const float fMultiplier);
    virtual void SetDiffuseColor(uint32 dwColor);
    virtual void SetNearRange(const float fNearRange);
    virtual void SetFarRange(const float fFarRange);
    virtual float GetNearRange() const;
    virtual float GetFarRange() const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
};

class ZUSERLIGHT : public ZLIGHT {
public:
    ZUSERLIGHT(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZUSERLIGHT();
    virtual void CalcCenSize();
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;

    uint32 m_lLightType;                           // 0x20
    uint32 m_lDiffuseColor1;                       // 0x24
    uint32 m_lDiffuseColor2;                       // 0x28
    float m_fMultiplier;                           // 0x2c
    float m_fNearRange;                            // 0x30
    float m_fFarRange;                             // 0x34
    float m_fHotSpotAngle;                         // 0x38
    float m_fFallOffAngle;                         // 0x3c
    float m_fAspect;                               // 0x40
};

// Gate lights append EType m_lType (0x20), REFTAB m_RoomsFilter (0x24),
// EFilterType m_lFilterType (0x40) and REFTAB m_Slaves (0x44); the omni gate
// light also has REFTAB m_Gates (0x60).
class ZGateLightOmni : public ZOMNILIGHT {
    friend struct cProperties;
public:
    enum EType {
        CLONES = 0,
        AIMATGATES = 1
    };

    enum EFilterType {
        EXCLUDE = 0,
        INCLUDE = 1
    };

    ZGateLightOmni(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZGateLightOmni();
    virtual void Activate(bool bActive);
    virtual void SetMat(const float *m0);
    virtual void SetPos(const float *p0);
    virtual void SetMatPos(const float *m0, const float *p0);
    virtual void Display(bool OnOff);
    virtual void ClassInit2();
    virtual void CopyData(const ZGEOM *pZSourceGeom);
    virtual void Enable();
    virtual void Disable();
    virtual void SetMultiplier(const float fMultiplier);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;

    REFTAB *GetRoomsFilter() { return &m_RoomsFilter; }
    REFTAB *GetSlaves() { return &m_Slaves; }
    REFTAB *GetGates() { return &m_Gates; }

private:
    EType m_lType;                             // 0x20
    REFTAB m_RoomsFilter;                      // 0x24
    EFilterType m_lFilterType;                 // 0x40
    REFTAB m_Slaves;                           // 0x44
    REFTAB m_Gates;                            // 0x60
};

class ZGateLightSpot : public ZSPOTLIGHT {
    friend struct cProperties;
public:
    enum EType {
        CLONES = 0
    };

    enum EFilterType {
        EXCLUDE = 0,
        INCLUDE = 1
    };

    ZGateLightSpot(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZGateLightSpot();
    virtual void Activate(bool bActive);
    virtual void SetMat(const float *m0);
    virtual void SetPos(const float *p0);
    virtual void SetMatPos(const float *m0, const float *p0);
    virtual void ClassInit2();
    virtual void CopyData(const ZGEOM *pZSourceGeom);
    virtual void Enable();
    virtual void Disable();
    virtual void SetMultiplier(const float fMultiplier);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;

    REFTAB *GetRoomsFilter() { return &m_RoomsFilter; }
    REFTAB *GetSlaves() { return &m_Slaves; }

private:
    EType m_lType;                             // 0x20
    REFTAB m_RoomsFilter;                      // 0x24
    EFilterType m_lFilterType;                 // 0x40
    REFTAB m_Slaves;                           // 0x44
};

class ZGateLightSpotSquare : public ZSPOTLIGHTSQUARE {
    friend struct cProperties;
public:
    enum EType {
        CLONES = 0
    };

    enum EFilterType {
        EXCLUDE = 0,
        INCLUDE = 1
    };

    ZGateLightSpotSquare(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZGateLightSpotSquare();
    virtual void Activate(bool bActive);
    virtual void SetMat(const float *m0);
    virtual void SetPos(const float *p0);
    virtual void SetMatPos(const float *m0, const float *p0);
    virtual void ClassInit2();
    virtual void CopyData(const ZGEOM *pZSourceGeom);
    virtual void Enable();
    virtual void Disable();
    virtual void SetMultiplier(const float fMultiplier);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;

    REFTAB *GetRoomsFilter() { return &m_RoomsFilter; }
    REFTAB *GetSlaves() { return &m_Slaves; }

private:
    EType m_lType;                             // 0x20
    REFTAB m_RoomsFilter;                      // 0x24
    EFilterType m_lFilterType;                 // 0x40
    REFTAB m_Slaves;                           // 0x44
};

// The pinned EE toolchain ships no <stddef.h>, so member offsets are checked
// with the standard null-object address idiom in compile-time array bounds.
#define OPENBLOOD_MEMBER_OFFSET(type, member) ((unsigned int)&(((type *)0)->member))
typedef char check_zlight_size[(sizeof(void *) != 4 || (sizeof(ZLIGHT) == 0x20)) ? 1 : -1];
typedef char check_zlight_align[(sizeof(void *) != 4 || (__alignof__(ZLIGHT) == 4)) ? 1 : -1];
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zlight_basegeom_offset[(OPENBLOOD_MEMBER_OFFSET(ZLIGHT, m_pBaseGeom) == 0x4) ? 1 : -1];
typedef char check_zlight_lightcon_offset[(OPENBLOOD_MEMBER_OFFSET(ZLIGHT, m_lLightCon) == 0x10) ? 1 : -1];
typedef char check_zlight_excludelist_offset[(OPENBLOOD_MEMBER_OFFSET(ZLIGHT, m_pExcludeList) == 0x14) ? 1 : -1];
typedef char check_zlight_masterlight_offset[(OPENBLOOD_MEMBER_OFFSET(ZLIGHT, m_rMasterLight) == 0x18) ? 1 : -1];
typedef char check_zlight_shadowlist_offset[(OPENBLOOD_MEMBER_OFFSET(ZLIGHT, m_pStaticShadowList) == 0x1c) ? 1 : -1];
#endif
struct ZLIGHTAlignmentProbe {
    unsigned char leading_byte;
    ZLIGHT value;
};
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zlight_alignment[(OPENBLOOD_MEMBER_OFFSET(ZLIGHTAlignmentProbe, value) == 4) ? 1 : -1];
#endif
#undef OPENBLOOD_MEMBER_OFFSET

typedef char check_zspotlight_size[(sizeof(void *) != 4 || (sizeof(ZSPOTLIGHT) == 0x20)) ? 1 : -1];
typedef char check_zspotlightsquare_size[(sizeof(void *) != 4 || (sizeof(ZSPOTLIGHTSQUARE) == 0x20)) ? 1 : -1];
typedef char check_zomnilight_size[(sizeof(void *) != 4 || (sizeof(ZOMNILIGHT) == 0x20)) ? 1 : -1];
typedef char check_zuserlight_size[(sizeof(void *) != 4 || (sizeof(ZUSERLIGHT) == 0x44)) ? 1 : -1];
typedef char check_zgatelightomni_size[(sizeof(void *) != 4 || (sizeof(ZGateLightOmni) == 0x7c)) ? 1 : -1];
typedef char check_zgatelightspot_size[(sizeof(void *) != 4 || (sizeof(ZGateLightSpot) == 0x60)) ? 1 : -1];
typedef char check_zgatelightspotsquare_size[(sizeof(void *) != 4 || (sizeof(ZGateLightSpotSquare) == 0x60)) ? 1 : -1];

typedef char check_zlight_parent_bound_flag[(LIGHT_PARENT_BOUND == 0x4) ? 1 : -1];

typedef char check_zlight_parent_bound_bit[(LIGHT_PARENT_BOUND_BIT == 2) ? 1 : -1];

// The accessors below are private in the recovered class; their signature
// checks run in a befriended probe and emit no data or functions.
struct ZLIGHTLayoutCheck {
};

#endif
