#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZCTRLIKLNKOBJ_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZCTRLIKLNKOBJ_H

class ZBaseGeom;
struct ZCTRLIKLNKOBJ;
class ZGEOMCLASSINFO;

#include "openblood/engine_types.h"
#include "engine/geomsextend/ziklnkobj.h"

struct CExplodeMolotov;

struct ZCTRLIKLNKOBJLayoutCheck;

class ZAction;
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

struct ZCTRLIKLNKOBJ : public ZIKLNKOBJ {
    friend struct ZCTRLIKLNKOBJLayoutCheck;

public:
    ZCTRLIKLNKOBJ(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZCTRLIKLNKOBJ();
    enum CONTROLLER {
        CONTROLLER_HUMAN = 0,
        CONTROLLER_COMPUTER = 1,
        CONTROLLER_FORCE32 = 2147483647
    };

#if !defined(OPENBLOOD_HOST_TEST)
    virtual void LoadSave(ISerializerStream &stream, const bool saving);
#endif
    virtual void SetController(const CONTROLLER eController);
    virtual CONTROLLER GetController() const;
    virtual void SetContactGeom(const REF rContactGeom);
    virtual REF GetContactGeom() const;
    virtual bool CanOperateObject(ZAction *pAction, M33 *pM, V3 *pV, bool bUseValues);
    virtual void OperateObject(ZAction *pAction);
    virtual bool IsRunning() const;
    virtual bool IsSneaking() const;
    virtual bool IsDead() const;
    virtual void SetLightReceived(float fLightReceived);
    virtual float LightReceived() const;
    virtual bool ReducedSight(REF rObject);
    virtual void GetSeerPosDir(float *vPos, float *vDir);
    virtual void GetVisionPos(float *vPos) const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;

protected:
    CONTROLLER m_eController;                    // 0x17c
    REF m_rContactGeom;                          // 0x180
    float m_fLightReceived;                      // 0x184
    CExplodeMolotov *m_pMolotovFireController;   // 0x188
};

// Size, alignment and member offsets depend on the 32-bit EE pointer layout,
// so they are enforced only in the target build. Native tests compile this
// header on a 64-bit host, where a pointer member cannot satisfy them.
typedef char check_zctrliklnkobj_size[(sizeof(void *) != 4 || (sizeof(ZCTRLIKLNKOBJ) == 0x18c)) ? 1 : -1];
typedef char check_zctrliklnkobj_align[(sizeof(void *) != 4 || (__alignof__(ZCTRLIKLNKOBJ) == 4)) ? 1 : -1];
typedef char check_controller_size[(sizeof(ZCTRLIKLNKOBJ::CONTROLLER) == 4) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
// The pinned EE toolchain ships no <stddef.h>, so member offsets are checked
// with the standard null-object address idiom in compile-time array bounds.
#define OPENBLOOD_MEMBER_OFFSET(type, member) ((unsigned int)&(((type *)0)->member))
struct ZCTRLIKLNKOBJLayoutCheck {
    typedef char check_zctrliklnkobj_controller_offset[(OPENBLOOD_MEMBER_OFFSET(ZCTRLIKLNKOBJ, m_eController) == 0x17c) ? 1 : -1];
    typedef char check_zctrliklnkobj_contact_geom_offset[(OPENBLOOD_MEMBER_OFFSET(ZCTRLIKLNKOBJ, m_rContactGeom) == 0x180) ? 1 : -1];
    typedef char check_zctrliklnkobj_light_received_offset[(OPENBLOOD_MEMBER_OFFSET(ZCTRLIKLNKOBJ, m_fLightReceived) == 0x184) ? 1 : -1];
    typedef char check_zctrliklnkobj_molotov_offset[(OPENBLOOD_MEMBER_OFFSET(ZCTRLIKLNKOBJ, m_pMolotovFireController) == 0x188) ? 1 : -1];
};
#undef OPENBLOOD_MEMBER_OFFSET
#endif

#endif
