#ifndef OPENBLOOD_INCLUDE_ENGINE_FYSIX_PHYSICSLINKAGE_H
#define OPENBLOOD_INCLUDE_ENGINE_FYSIX_PHYSICSLINKAGE_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "engine/zstdlib/zrtstring.h"

class ZGEOM;
class ZLNKOBJ;
class ZBone;
struct SHitInfo;
struct SBodyFracture;
struct SRB {
    M33 m_LastMat[2];
    V3 m_LastPos[2];
};

class ZPhysicsLinkage : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    enum EStatus {
        STATUS_Active = 0x01,
        STATUS_AnimatedLink = 0x02,
        STATUS_ReleaseOnFracture = 0x04,
        STATUS_Cloth = 0x08,
        STATUS_Connected = 0x10,
        STATUS_LinkVerified = 0x80
    };

    ZPhysicsLinkage();
    virtual ~ZPhysicsLinkage();
    void Init2();
    void End();
    void CopyData(ZEventBase *pSource);
    bool PostLoad(ISerializerStream &stream);
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    const ZPropertyInfo &GetProperties() const;
    void Update(const ZBone *pBones);

    static ZPropertyInfo Info;
    static const char *NAME;

private:
    bool ProjectileHit(const SHitInfo &data);
    bool ReleaseLinkage(const SBodyFracture &data);
    bool ReleaseLinkage();
    void RemoveLinkage();
    void DisconnectLinkage();
    bool VerifyLinkObject(ZLNKOBJ **pLinkObject);

    static ZMessageResolver m_msgProjectileHit;
    static ZMessageResolver m_msgReleaseLinkage;
    static ZMessageResolver m_msgFracture;
    static ZMessageResolver m_msgFreeze;
    static ZMessageResolver m_msgThaw;
    static ZMessageResolver m_msgSetVelocity;
    static ZMessageResolver m_msgActivate;

    int16 m_nBoneLink;                            // 0x30
    unsigned char unknown_032[0x2];
    M33 m_Rot;                                    // 0x34
    V3 m_Pos;                                     // 0x58
    SRB *m_pRB;                                   // 0x64
    uint8 m_Status;                               // 0x68
    unsigned char unknown_069[0x3];
    REF m_verify;                                 // 0x6c
    ZRTString m_sName;                            // 0x70
};

typedef char check_zphysicslinkage_size[(sizeof(void *) != 4 || (sizeof(ZPhysicsLinkage) == 0x74)) ? 1 : -1];
typedef char check_zphysicslinkage_align[(sizeof(void *) != 4 || (__alignof__(ZPhysicsLinkage) == 4)) ? 1 : -1];

#endif
