#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HM3WEAPONS_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HM3WEAPONS_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "engine/zstdlib/zstackarray.h"

class ZGEOMCLASSINFO;
class ZBaseGeom;
struct ZMatrix;
struct ZBone;

enum FIBERWIRETYPE {
    FW_HANDLE_RIGHT = 0,
    FW_HANDLE_LEFT = 1,
    FW_WIRE = 2
};

enum {
    FIBERWIRE_ControlActiveBit = 0x2000
};

struct ZFiberWireLayoutCheck;

class ZFiberWire : public ZSTDOBJ {
    friend struct cProperties;
    friend struct ZFiberWireLayoutCheck;

public:
    ZFiberWire(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZFiberWire();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void CorrectOwnerDrawPartMatrix(ZMatrix *pMatrix, ZBaseGeom *pOwnerBaseGeom, ZBone *pBones) const;
    virtual void ClassInit();
    virtual void ClassInit2();
    virtual int32 ClassCommand(ZMSG Msg, void *pData);
    virtual void CopyData(const ZGEOM *pZSourceGeom);
    static ZPropertyInfo Info;
    static ZMessageResolver m_msgActivatePianoWire;
    static ZMessageResolver m_msgDeactivatePianoWire;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    void SetActive();
    void SetInactive();

private:
    bool m_bActive;   // 0x0f
    FIBERWIRETYPE m_iType;  // 0x10
};

typedef char check_zfiberwire_size[(sizeof(void *) != 4 || (sizeof(ZFiberWire) == 0x14)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZFiberWireLayoutCheck {
    typedef char check_zfiberwire_active_offset[((unsigned int)&(((ZFiberWire *)0)->m_bActive) == 0xf) ? 1 : -1];
    typedef char check_zfiberwire_type_offset[((unsigned int)&(((ZFiberWire *)0)->m_iType) == 0x10) ? 1 : -1];
};
#endif

struct SSpriteArray;
struct SSpriteArrayElementRaw;
class ZDrawBuffer;
class ZCameraSpace;

struct ZLaserAimLayoutCheck;

class ZLaserAim : public ZSTDOBJ {
    friend struct ZLaserAimLayoutCheck;
    friend struct ZHM3WeaponsControl;

public:
    struct ZAim {
        V3 m_vFrom;
        V3 m_vTo;
    };

    enum {
        MAX_AIMS = 4
    };

    ZLaserAim(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZLaserAim();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual bool WantDrawBufferControl();
    virtual bool DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace);
    virtual void ClassInit();
    virtual void ClassInit2();
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZPropertyInfo Info;
    void AddAim(const float *from, const float *to);
    bool GetAimPos(float *pos, int idx);

private:
    bool bNoLaser;   // 0x0f
    uint32 m_lAimPrim;   // 0x10
    SSpriteArray *m_pSpriteArrays;  // 0x14
    SSpriteArrayElementRaw *m_pSprites; // 0x18
    V3 m_vAimPos[MAX_AIMS];   // 0x1c
    REF m_rCrowd;    // 0x4c
    ZStackArray<MAX_AIMS, ZAim> m_Aims; // 0x50
};

typedef char check_zlaseraim_size[(sizeof(void *) != 4 || (sizeof(ZLaserAim) == 0xb4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZLaserAimLayoutCheck {
    typedef char check_zlaseraim_nolaser_offset[((unsigned int)&(((ZLaserAim *)0)->bNoLaser) == 0xf) ? 1 : -1];
    typedef char check_zlaseraim_aimprim_offset[((unsigned int)&(((ZLaserAim *)0)->m_lAimPrim) == 0x10) ? 1 : -1];
    typedef char check_zlaseraim_spritearrays_offset[((unsigned int)&(((ZLaserAim *)0)->m_pSpriteArrays) == 0x14) ? 1 : -1];
    typedef char check_zlaseraim_sprites_offset[((unsigned int)&(((ZLaserAim *)0)->m_pSprites) == 0x18) ? 1 : -1];
    typedef char check_zlaseraim_aimpos_offset[((unsigned int)&(((ZLaserAim *)0)->m_vAimPos) == 0x1c) ? 1 : -1];
    typedef char check_zlaseraim_crowd_offset[((unsigned int)&(((ZLaserAim *)0)->m_rCrowd) == 0x4c) ? 1 : -1];
    typedef char check_zlaseraim_aims_offset[((unsigned int)&(((ZLaserAim *)0)->m_Aims) == 0x50) ? 1 : -1];
};
#endif

#endif
