#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZENVIRONMENT_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZENVIRONMENT_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zlight.h"

enum ZLIGHT_CONTROL_BIT {
    LIGHT_AMBIENT_ENABLE_BIT = 12,
    LIGHT_FOG_ENABLE_BIT = 13,
    LIGHT_CHARACTER_LIGHT_BIT = 14,
    LIGHT_CHARACTER_SHADOW_BIT = 15
};

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

typedef unsigned int COLOR;

class ZGEOMCLASSINFO;
class ZENVIRONMENT : public ZLIGHT {
    friend struct cProperties;
public:
    ZENVIRONMENT(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZENVIRONMENT();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void CalcCenSize();
    virtual bool DisableParentBoundAdjust();
    virtual void ClassInit();
    virtual void CopyData(const ZGEOM *);
    virtual void SetMultiplier(const float fMultiplier);
    virtual void SetDiffuseColor(uint32 dwColor);
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;
    void GetAmbientEnable(bool &p);
    void SetAmbientEnable(const bool &enabled);
    void GetFogEnable(bool &p);
    void SetFogEnable(const bool &enabled);
    void _GetCharacterLight(bool &p);
    void _SetCharacterLight(const bool &characterLight);
    void _GetCharacterShadow(bool &p);
    void _SetCharacterShadow(const bool &characterShadow);
    void SetDiffuseColor(unsigned int dwOnColor, unsigned int dwOffColor);
    void ToggleColor(bool bOn);
    ZENVIRONMENT *GetCharacterLight() { return m_pCharacterLight; }
    ZENVIRONMENT *GetCharacterShadow() { return m_pCharacterShadow; }

    friend struct ZENVIRONMENTLayoutCheck;

private:
    ZENVIRONMENT *m_pCharacterLight;               // 0x20
    ZENVIRONMENT *m_pCharacterShadow;              // 0x24
    COLOR m_OnColor;                               // 0x28
    COLOR m_OnBackColor;                           // 0x2c
    COLOR m_OffColor;                              // 0x30
    COLOR m_OffBackColor;                          // 0x34
};

typedef char check_zenvironment_size[(sizeof(void *) != 4 || (sizeof(ZENVIRONMENT) == 0x38)) ? 1 : -1];
typedef char check_zenvironment_align[(sizeof(void *) != 4 || (__alignof__(ZENVIRONMENT) == 4)) ? 1 : -1];

// Access to the private control word is granted to a befriended probe; the
// check is compile-time only and emits no data or functions.
#if defined(OPENBLOOD_TARGET_PS2)
struct ZENVIRONMENTLayoutCheck {
    typedef char check_zenvironment_lightcon_offset[((unsigned int)&(((ZENVIRONMENT *)0)->m_lLightCon) == 0x10) ? 1 : -1];
};
#endif

typedef char check_zenvironment_character_light_bit[(LIGHT_CHARACTER_LIGHT_BIT == 14) ? 1 : -1];

typedef char check_zenvironment_character_shadow_bit[(LIGHT_CHARACTER_SHADOW_BIT == 15) ? 1 : -1];

#endif
