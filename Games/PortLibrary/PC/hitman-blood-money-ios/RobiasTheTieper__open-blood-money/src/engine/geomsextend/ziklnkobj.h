#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZIKLNKOBJ_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZIKLNKOBJ_H

#include "openblood/engine_types.h"
class ZBoneModifyBase;
class ZGEOM;
#include "engine/animation/animation.h"
#if !defined(OPENBLOOD_HOST_TEST)
#include "engine/geomsextend/zlnkobj.h"
#else
#include "engine/zstdlib/zanimtemplatenames.h"

class ZLNKOBJ {
public:
    ZAnimVariationHandle GetAnimVariationHandle(const char *pSearchName) const;
    Animation::Header *GetAnimHeaderFromVariation(ZAnimVariationHandle hAnimVariation) const;
    void PushState();
    void PopState();
    void ClassFrameUpdate();
    void CopyGeometryFrom(ZGEOM *pZGeom);
    void CalcShadowProjectPlane(float *vTans, const float *mObjectToLight, const float *vObjectToLight) const;
    void AnimEnd(Animation::ActiveAnimation *pBoneAnim, int32 lControl);

    uint8 m_iVisionID;
    ZBoneModifyBase *m_pBoneModify;
    unsigned char unknown_000[0xf4];
};
#endif
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"

class ZBone;
class ZBaseGeom;
class ZLnkAction;
struct ZActionDispatcher;
struct SBoneDefinition;
class ZGEOMCLASSINFO;

class ZIKLNKOBJ;
class ISerializerStream;
typedef void (ZIKLNKOBJ::*ZIKCALLBACK)();

struct ZTargetLayoutCheck;

class ZTARGET {
    friend struct ZTargetLayoutCheck;

public:
    enum { NO_TARGET_POSITION = 0x7fffffff };

    ZTARGET();
    virtual void LoadSave(ZIKLNKOBJ *pIkLnkObj, ISerializerStream &stream, bool saving);

    int32 BoneId() const;
    REF Geom() const;
    void SetBoneId(int32 lBoneId);
    void SetGeom(REF rGeom);
    bool IsEnabled() const;
    void Clear();
    void Update(ZIKLNKOBJ *pIkLnkObj);
    void SetMatPos(const float *m0, const float *p0);
    void SetMatPosGeom(const float *m0, const float *p0, REF rGeom);
    void SetCallBack(ZIKLNKOBJ *pIkLnkObj, ZIKCALLBACK CallBack);
    ZIKCALLBACK GetCallBack() const;
    V1 StartTime() const;
    bool Removing() const;
    void CallBackIfTime(ZIKLNKOBJ *pDest);
    void CallBackAndRemove(ZIKLNKOBJ *pDest);
    void Remove(ZIKLNKOBJ *pIkLnkObj, V1 fTime, ZIKCALLBACK CallBack);
    void SetTime(V1 fTime, bool bRemove);
    V1 GetTimePrc() const;
    const float *Pos();
    bool GetPos(float *v0) const;
    bool Enable(bool bEnable);

private:
    bool m_bEnabled;                             // 0x04
    M33 m_mTarget;                               // 0x08
    V3 m_vTarget;                                // 0x2c
    V1 m_fTime;                                  // 0x38
    V1 m_fStartTime;                             // 0x3c
    REF m_rGeom;                                 // 0x40
    int32 m_lBoneId;                             // 0x44
    ZIKCALLBACK m_CallBack;                      // 0x48
};

#if !defined(OPENBLOOD_HOST_TEST)
typedef char check_ztarget_size[(sizeof(void *) != 4 || (sizeof(ZTARGET) == 0x50)) ? 1 : -1];
typedef char check_ztarget_align[(sizeof(void *) != 4 || (__alignof__(ZTARGET) == 4)) ? 1 : -1];

#define OPENBLOOD_ZTARGET_OFFSET(member) ((unsigned int)&(((ZTARGET *)0)->member))
#if defined(OPENBLOOD_TARGET_PS2)
struct ZTargetLayoutCheck {
    typedef char check_ztarget_enabled_offset[(OPENBLOOD_ZTARGET_OFFSET(m_bEnabled) == 0x04) ? 1 : -1];
    typedef char check_ztarget_target_offset[(OPENBLOOD_ZTARGET_OFFSET(m_mTarget) == 0x08) ? 1 : -1];
    typedef char check_ztarget_target_pos_offset[(OPENBLOOD_ZTARGET_OFFSET(m_vTarget) == 0x2c) ? 1 : -1];
    typedef char check_ztarget_time_offset[(OPENBLOOD_ZTARGET_OFFSET(m_fTime) == 0x38) ? 1 : -1];
    typedef char check_ztarget_start_time_offset[(OPENBLOOD_ZTARGET_OFFSET(m_fStartTime) == 0x3c) ? 1 : -1];
    typedef char check_ztarget_geom_offset[(OPENBLOOD_ZTARGET_OFFSET(m_rGeom) == 0x40) ? 1 : -1];
    typedef char check_ztarget_bone_id_offset[(OPENBLOOD_ZTARGET_OFFSET(m_lBoneId) == 0x44) ? 1 : -1];
    typedef char check_ztarget_callback_offset[(OPENBLOOD_ZTARGET_OFFSET(m_CallBack) == 0x48) ? 1 : -1];
};
#endif
#undef OPENBLOOD_ZTARGET_OFFSET
#endif

namespace Animation {
struct ActiveAnimation;
struct ZMetaKey;
}

struct ZActionDispatcher {
    ZActionDispatcher(ZIKLNKOBJ *pActor);
    virtual ~ZActionDispatcher();
    virtual bool Execute(ZLnkAction *pAction);
    virtual void Update();
    virtual void CallBack();
    virtual void OnMetaKey(Animation::ActiveAnimation *pBoneAnim, Animation::ZMetaKey *MetaData, const char *pszMetaDataString);
    virtual void DropAction();
    virtual void RemoveCurrentAction();
    virtual void AnimEnd(Animation::ActiveAnimation *pBoneAnim);
    virtual void LoadSave(ISerializerStream &stream, const bool saving);

    void LoadSaveLnkAction(ISerializerStream &stream, const bool saving, ZLnkAction **pActionOut);

    ZLnkAction *GetCurrentAction() const { return m_pCurrentAction; }

    ZLnkAction *m_pCurrentAction;                 // 0x004
    ZIKLNKOBJ *m_pActor;                          // 0x008
};

typedef char check_zactiondispatcher_size[(sizeof(void *) != 4 || (sizeof(ZActionDispatcher) == 0xc)) ? 1 : -1];

#include "engine/enginedata/materialdescriptiondb.h"

class ZIKLNKOBJ : public ZLNKOBJ {
public:
    struct SIKBoneCollision {
        uint8 cBodyPart;
        bool bFront;
    };
    ZIKLNKOBJ(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZIKLNKOBJ();
#if !defined(OPENBLOOD_HOST_TEST)
    virtual int AnimCallBackToId(ActiveAnimCB cb);
    virtual ActiveAnimCB AnimCallBackFromId(int id);
#endif
    enum {
        ACTIVE_IK_ENABLED = 0x20000,
        ACTIVE_FACING_ENABLED = 0x200000,
        ACTIVE_AIM_FROZEN = 0x400000
    };

    static TScenePropertyID ContactDepris;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;

    const ZPropertyInfo &GetProperties() const;
    TypeID GetObjectId() const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;

    virtual bool ActivateRagdoll(bool bActive, bool bTimeOutActive, bool bDrag);
    virtual void CalcAnimRemapNames();
    virtual void EnableIK();
    virtual void DisableIK();
    virtual void DisableControls();
    virtual void EnableControls();
    virtual void ForceFacing(const float *p0);
    virtual void GetFocalPoint(float *p0);
    virtual void Reset();
    virtual void GetRootCenter(float *m0, float *p0) const;
    virtual SIKBoneCollision GetBoneCollision(const float *vPos, const float *vDir);
    virtual V1 GetOwnerMoveSpeed() const;
    virtual bool GetIKBoneMatPos(int32 lBoneIndex, float *m0, float *p0) const;
    virtual bool GetIKBoneMat(int32 lBoneIndex, float *m0) const;
    virtual bool GetIKBonePos(int32 lBoneIndex, float *p0) const;
    virtual void SetHeadTarget(const float *p0, float fSpeedScaleFactor);
    virtual void ResetHeadTarget();
    virtual int32 HeadBoneIndex() const;
    virtual int32 NeckBoneIndex() const;
    virtual int32 PelvisBoneIndex() const;
    virtual int32 LHandBoneIndex() const;
    virtual int32 RHandBoneIndex() const;
    virtual int32 LToeBoneIndex() const;
    virtual int32 RToeBoneIndex() const;
    virtual int IKCallBackToId(ZIKCALLBACK cb);
    virtual ZIKCALLBACK IKCallBackFromId(int id);
    virtual void SetFacingTarget(REF rGeom, V1 fTime, ZIKCALLBACK CallBack);
    virtual void RemoveFacingTarget(V1 fTime, ZIKCALLBACK CallBack);
    virtual void DisableFacing();
    virtual void EnableFacing();
    virtual void CreateActionDispatcher();
    virtual bool RunLnkAction(ZLnkAction *pAction);
    virtual void RemoveCurrentLnkAction();
    virtual void UpdateCurrentLnkAction();
    virtual void CallBackLnkActionTarget();
    virtual bool CallBackLnkActionBone(Animation::ActiveAnimation *pZBoneAnim, float fCallBackStartFrame, float fFrame, REF rGeomRef);
    virtual ZLnkAction *CreateLnkAction(uint32) { return 0; }
    virtual uint32 CurrentLnkActionId() const;
    virtual ZLnkAction *GetCurrentLnkAction();
    virtual bool DisplayGround(bool bDisplay);
    virtual void EmitFootDustParticle(float fStartTime, int32 boneindex);
    virtual void MakeFootPrint(bool bRight);
    virtual void UpdateHead();
    virtual void UpdateFacing();
    virtual void UpdateTargets();
    virtual void ResetTargets();
    virtual void RemoveTargets();

    bool InitRagdoll();
    void HitRagdoll(const float *p0, const float *vDir, const float fForce);
    void AnimEnd(Animation::ActiveAnimation *pBoneAnim, int32 lControl);
    void MoveToMatPos(const float *m0, const float *p0);
    void CalcShadowProjectPlane(float *vTans, const float *mObjectToLight, const float *pObjectToLight) const;
    void GetDefaultBones(ZBone *pBones, uint32 lFirstBoneNum) const;
    void SetDefaultBones(const ZBone *pBones, const SBoneDefinition *pBoneDefinition);
    void LoadSave(ISerializerStream &stream, const bool saving);
    void CopyGeometryFrom(ZGEOM *pZGeom);
    void PushState();
    void PopState();
    void ClassFrameUpdate();
    void ClassInit();
    void ClassInit2();
    bool CanPlayAnimSegment(Animation::Header *pAnimHeader, float fFrom, float fTo, const float *m0, const float *p0, bool bMirror, float fGroundCheckHeight, float fGroundCheckLength);
    bool CanPlayAnimSegment(Animation::Header *pAnimHeader, float fFrom, float fTo, bool bMirror);
    void SetSoundActive(bool bState);
    void SetFootDustTemplate(ZGEOM *pFootDustTemplate) { m_pFootDustTemplate = pFootDustTemplate; }

    int32 m_Active;                               // 0x0f4
    bool m_bRunning;                              // 0x0f8
    bool m_bFacingDisabled;                       // 0x0f9
    unsigned char unknown_0fa[2];                 // 0x0fa
    int32 m_lPushedActive;                        // 0x0fc
    ZGEOM *m_pFootDustTemplate;                   // 0x100
    ZGEOM *m_pFootPrints;                         // 0x104
    ZTARGET m_BodyFacingTarget;                   // 0x108
    V3 m_vHeadTarget;                             // 0x158
    float m_fHeadTargetPrc;                       // 0x164
    float m_fHeadHeight;                          // 0x168
    ZActionDispatcher *m_pActionDispatcher;       // 0x16c
    ZActionDispatcher m_StdActionDispatcher;      // 0x170
};

typedef char check_ziklnkobj_size[(sizeof(void *) != 4 || (sizeof(ZIKLNKOBJ) == 0x17c)) ? 1 : -1];
typedef char check_ziklnkobj_align[(sizeof(void *) != 4 || (__alignof__(ZIKLNKOBJ) == 4)) ? 1 : -1];

#endif
