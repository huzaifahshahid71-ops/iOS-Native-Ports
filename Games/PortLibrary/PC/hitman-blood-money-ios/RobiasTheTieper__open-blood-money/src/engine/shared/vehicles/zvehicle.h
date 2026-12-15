#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_ZVEHICLE_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_ZVEHICLE_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zstdobj.h"

class ISerializerStream;
class BaseMover;
struct SBoneDefinition;
struct SHitInfo;
class ZSHAPE;
class BaseMoveModel;
class PathFinderIF;

#include "engine/geomsextend/zlnkobj.h"
#include "engine/audio/sounddefowner.h"

typedef char check_zlnkobj_size[(sizeof(void *) != 4 || (sizeof(ZLNKOBJ) == 0xf4)) ? 1 : -1];
typedef char check_zlnkobj_align[(sizeof(void *) != 4 || (__alignof__(ZLNKOBJ) == 4)) ? 1 : -1];

// ZLinkBase adds the PPart bone storage after the link object.
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/shared/vehicles/ppart.h"

namespace RTP { struct ZPropertyInfo; }
class ZGEOM;
#include "engine/geomsbase/zgeomvalidator.h"

class ZLinkBase : public ZLNKOBJ, public PPart {
public:
    ZLinkBase(const char *szName, ZBaseGeom *pBaseGeom);
    const bool AttachGeomToBone(ZGEOM *pGeom, uint32 iBoneIndex, const M33 &mOffset, const V3 &vOffset);
    const bool AttachGeomToBone(ZGEOM *pGeom, uint32 iBoneIndex);
    void DetachGeomFromBone(ZGEOM *pGeom, uint32 iBoneIndex);
    virtual ~ZLinkBase() {}
    virtual void ClassInit();
    virtual void InitBoneIndexes();
    virtual void OnCameraLeave();
    virtual void OnDamage();
    virtual void LocalBoneUpdate();
    virtual void GlobalBoneUpdate();
    virtual void SetBonePtr(ZBoneQuat *pBonesL);
    virtual void SetBonePtr(ZBone *pBonesG);
    virtual void SetBoneDefsPtr(SBoneDefinition *pBoneDefs);
    virtual void SetOriginalBonePtr(const ZBone *pOriginalBonesG);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    bool IsLinkBaseObj() const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    void CopyData(const ZGEOM *pSrcGeom);
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void OnCameraEnter();
};

typedef char check_zlinkbase_size[(sizeof(void *) != 4 || (sizeof(ZLinkBase) == 0x110)) ? 1 : -1];
typedef char check_zlinkbase_align[(sizeof(void *) != 4 || (__alignof__(ZLinkBase) == 4)) ? 1 : -1];

struct ZVehicleLayoutCheck;

class ZVehicle : public ZLinkBase {
    friend struct cProperties;
    friend struct ZVehicleLayoutCheck;

public:
    ZVehicle(const char *szName, ZBaseGeom *pBaseGeom);
    virtual ~ZVehicle();
    virtual void LoadSave(ISerializerStream &stream, const bool bSaving);
    virtual void ClassInit();
    virtual void ClassFrameUpdate();
    virtual int32 ClassCommand(ZMSG Msg, void *pData);
    virtual void OnCameraEnter();
    virtual uint32 CheckLineCollision(float *pTime, const float *vLineStart, const float *vLineDirection, float *vExtendSize) const;
    virtual void OnCameraLeave();
    virtual void LocalBoneUpdate();
    virtual void GlobalBoneUpdate();
    virtual void Init();
    virtual void OnProjectileHit(SHitInfo *pHitInfo);
    virtual void OnPathFinished();
    virtual void SetSpline(ZSHAPE *pSpline);
    virtual void InitRootMatPos(const float (&m0)[9], const float (&p0)[3]);
    virtual void SetRootMatPos(const float (&m0)[9], const float (&p0)[3]);
    virtual void GetRootMatPos(M33 &m0, V3 &p0) const;
    virtual const float Mass() const;
    virtual int32 NumSeats();
    virtual void InitSeatIndices();
    virtual uint16 *SeatIndices();
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void CopyData(const ZGEOM *pSrcGeom);
    void PostSave(ISerializerStream &stream);
    BaseMoveModel *MoveModel() const { return m_pMoveModel; }
    BaseMover *Mover() const { return m_pMover; }
    const M33 &RootMat() const { return m_mRootMat; }
    const V3 &RootPos() const { return m_vRootPos; }
    void InitPathFinder(ZGEOM *pPathFinderGeom);
    // Original vtable slot 5 override; the base object performs the common
    // post-load work.
    bool PostLoad(ISerializerStream &stream);

    ZSDOwner m_SoundDef;                          // 0x110

protected:
    unsigned short m_msgPathFinished;             // 0x120, ZMSG
    unsigned short m_msgProjectileHit;            // 0x122, ZMSG
    unsigned short m_msgDamageInfo;               // 0x124, ZMSG
    unsigned char unknown_126[2];                 // 0x126
    unsigned short *m_pSeatIndices;               // 0x128
    BaseMover *m_pMover;                          // 0x12c
    BaseMoveModel *m_pMoveModel;                  // 0x130
    M33 m_mRootMat;                               // 0x134
    V3 m_vRootPos;                                // 0x158
    M33 m_mPreRootMat;                            // 0x164
    V3 m_vPreRootPos;                             // 0x188
    M33 m_mInitialRootMat;                        // 0x194
    V3 m_vInitialRootPos;                         // 0x1b8
    REF m_rPFGeom;                                // 0x1c4
    PathFinderIF *m_pPFInstance;                  // 0x1c8
    REF m_rInputPathFinder;                       // 0x1cc
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zvehicle_size[(sizeof(ZVehicle) == 0x1d0) ? 1 : -1];
typedef char check_zvehicle_align[(__alignof__(ZVehicle) == 4) ? 1 : -1];

// The pinned EE toolchain ships no <stddef.h>, so member offsets are checked
// with the standard null-object address idiom in compile-time array bounds.
#define OPENBLOOD_MEMBER_OFFSET(type, member) ((unsigned int)&(((type *)0)->member))
struct ZVehicleLayoutCheck {
    typedef char check_zvehicle_sounddef_offset[(OPENBLOOD_MEMBER_OFFSET(ZVehicle, m_SoundDef) == 0x110) ? 1 : -1];
    typedef char check_zvehicle_pathfinished_offset[(OPENBLOOD_MEMBER_OFFSET(ZVehicle, m_msgPathFinished) == 0x120) ? 1 : -1];
    typedef char check_zvehicle_projectilehit_offset[(OPENBLOOD_MEMBER_OFFSET(ZVehicle, m_msgProjectileHit) == 0x122) ? 1 : -1];
    typedef char check_zvehicle_damageinfo_offset[(OPENBLOOD_MEMBER_OFFSET(ZVehicle, m_msgDamageInfo) == 0x124) ? 1 : -1];
    typedef char check_zvehicle_seatindices_offset[(OPENBLOOD_MEMBER_OFFSET(ZVehicle, m_pSeatIndices) == 0x128) ? 1 : -1];
    typedef char check_zvehicle_mover_offset[(OPENBLOOD_MEMBER_OFFSET(ZVehicle, m_pMover) == 0x12c) ? 1 : -1];
    typedef char check_zvehicle_movemodel_offset[(OPENBLOOD_MEMBER_OFFSET(ZVehicle, m_pMoveModel) == 0x130) ? 1 : -1];
    typedef char check_zvehicle_rootmat_offset[(OPENBLOOD_MEMBER_OFFSET(ZVehicle, m_mRootMat) == 0x134) ? 1 : -1];
    typedef char check_zvehicle_rootpos_offset[(OPENBLOOD_MEMBER_OFFSET(ZVehicle, m_vRootPos) == 0x158) ? 1 : -1];
    typedef char check_zvehicle_prerootmat_offset[(OPENBLOOD_MEMBER_OFFSET(ZVehicle, m_mPreRootMat) == 0x164) ? 1 : -1];
    typedef char check_zvehicle_prerootpos_offset[(OPENBLOOD_MEMBER_OFFSET(ZVehicle, m_vPreRootPos) == 0x188) ? 1 : -1];
    typedef char check_zvehicle_initialrootmat_offset[(OPENBLOOD_MEMBER_OFFSET(ZVehicle, m_mInitialRootMat) == 0x194) ? 1 : -1];
    typedef char check_zvehicle_initialrootpos_offset[(OPENBLOOD_MEMBER_OFFSET(ZVehicle, m_vInitialRootPos) == 0x1b8) ? 1 : -1];
    typedef char check_zvehicle_pfgeom_offset[(OPENBLOOD_MEMBER_OFFSET(ZVehicle, m_rPFGeom) == 0x1c4) ? 1 : -1];
    typedef char check_zvehicle_pfinstance_offset[(OPENBLOOD_MEMBER_OFFSET(ZVehicle, m_pPFInstance) == 0x1c8) ? 1 : -1];
    typedef char check_zvehicle_inputpathfinder_offset[(OPENBLOOD_MEMBER_OFFSET(ZVehicle, m_rInputPathFinder) == 0x1cc) ? 1 : -1];
};
#undef OPENBLOOD_MEMBER_OFFSET
#endif

#endif
