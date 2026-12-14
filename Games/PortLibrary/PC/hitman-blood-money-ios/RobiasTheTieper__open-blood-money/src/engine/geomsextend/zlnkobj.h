#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZLNKOBJ_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZLNKOBJ_H

class CHUNK;
class ZBaseGeom;
class ZCastLnkObj;
class ZGEOM;
class ZGEOMCLASSINFO;
class ZLNKOBJ;
namespace Locomotion { class ZFullBody; }
class GameEntity;
struct SBoneDefinition;

#include "openblood/engine_types.h"
#include "engine/animation/animation.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/drawing/zbonemodifybase.h"
#include "engine/zstdlib/zrtstring.h"
#include "engine/zstdlib/zanimfile.h"

class ISerializerStream;

struct SPoseKey {
    uint16 Frame;                                 // 0x0
    uint8 Strength;                               // 0x2

    void Exchange(ISerializerStream &stream);
};

struct ZPoseModel {
    ZPoseModel();
    ~ZPoseModel();
    void ResetIndex();
    float GetWeight(float fTime);
    void DeleteKeys();
    void Exchange(ISerializerStream &stream);
    void SetName(char cName) { m_cName = cName; }
    void SetActive(bool bActive) { m_bActive = bActive; }
    void SetKeys(SPoseKey *pPoseKeys) { m_pPoseKeys = pPoseKeys; }
    SPoseKey *GetKeys() const { return m_pPoseKeys; }
    void SetSize(uint16 dwSize) { m_dwSize = dwSize; }
    bool IsLoaded() const { return m_bLoaded; }

    unsigned char m_cName;                        // 0x0
    SPoseKey *m_pPoseKeys;                        // 0x4
    uint16 m_dwIndex;                             // 0x8
    uint16 m_dwSize;                              // 0xa
    bool m_bActive;                               // 0xc
    bool m_bLoaded;                               // 0xd
};

struct ZPoseAnim {
    ZPoseAnim(uint32 rHost);
    ~ZPoseAnim();
    bool Create(char *pPoseData);
    bool UpdateData(char *pPoseData);
    bool UpdateFrame();
    int8 GetExpressionID();
    float GetPoseWeight(int32 nPose, float fTime);
    uint8 GetPoseName(int32 nPose);
    void Exchange(ISerializerStream &stream);
    uint8 Count() const { return m_lCount; }
    void SetID(uint32 dwID) { m_dwID = dwID; }
    void SetCount(int32 lCount) { m_lCount = lCount; }
    void SetStartCount(int32 lStartCount) { m_lStartCount = lStartCount; }
    void SetActivePoses(uint8 lActivePoses) { m_lActivePoses = lActivePoses; }
    void SetPoseSize(uint32 lPoseSize) { m_lPoseSize = lPoseSize; }
    void SetFrameTime(float fFrameTime) { m_fFrameTime = fFrameTime; }
    void SetEmotionID(uint16 lEmotionID) { m_lEmotionID = lEmotionID; }
    ZPoseModel &GetPose(int32 nPose) { return m_pPoseList[nPose]; }

    uint32 m_rHost;                               // 0x00
    uint32 m_dwID;                                // 0x04
    uint8 m_lCount;                               // 0x08
    uint8 m_lStartCount;                          // 0x09
    uint8 m_lActivePoses;                         // 0x0a
    float m_fStartTime;                           // 0x0c
    float m_fTimeMultiplier;                      // 0x10
    float m_fEndTime;                             // 0x14
    uint32 m_lPoseSize;                           // 0x18
    union {
        float m_fFrameTime;                       // 0x1c
        uint32 m_dwFrameTime;
    };
    float m_fFrameStartTime;                      // 0x20
    uint8 m_iUpdate;                              // 0x24
    uint16 m_lEmotionID;                          // 0x26
    ZPoseModel *m_pPoseList;                      // 0x28
};

typedef char check_zposemodel_size[(sizeof(void *) != 4 || (sizeof(ZPoseModel) == 0x10)) ? 1 : -1];
typedef char check_zposeanim_size[(sizeof(void *) != 4 || (sizeof(ZPoseAnim) == 0x2c)) ? 1 : -1];

struct ActBoneMotion2 {
    union {
        int8 _DefaultLocalQuat[4];
        uint32 m_PackedQuat;
    };
};

// Bit flags passed in AnimCon / lControl to ZLNKOBJ::ActivateAnim,
// ActivateAnimSegment, and SetBoneFrameBlend.
enum EAnimControl {
    ANIMCON_StopMatching = 0x1,
    ANIMCON_NoBlend = 0x2,
    ANIMCON_Loop = 0x4,
    ANIMCON_Controlled = 0x20,
    ANIMCON_Locomotion = 0x80,
    ANIMCON_Priority2 = 0x100,
    ANIMCON_NotifyMovement = 0x1000,
    ANIMCON_CustomBlend = 0x4000,
    ANIMCON_Mirror = 0x8000
};

enum EHitBodyPart {
    HITBODYPART_Torso0 = 0,
    HITBODYPART_Torso1 = 1,
    HITBODYPART_Head = 2,
    HITBODYPART_Face = 3,
    HITBODYPART_LeftHand = 4,
    HITBODYPART_LeftShoulder = 5,
    HITBODYPART_LeftLeg = 6,
    HITBODYPART_RightHand = 7,
    HITBODYPART_RightShoulder = 8,
    HITBODYPART_RightLeg = 9
};

struct ZLNKOBJLayoutCheck;

class ZLNKOBJ : public ZSTDOBJ {
    friend struct cProperties;
    friend struct ZLNKOBJLayoutCheck;
    friend class ZIKLNKOBJ;
    friend class ZActor;
    friend class ZSpeedTestLnkObj;

public:
    struct SAnimSound {
        SAnimSound() : m_rAnimationSound(0), m_lSequenceID(0) {}
        void Exchange(ISerializerStream &stream);
        uint32 GetSound() const { return m_rAnimationSound; }
        uint32 m_rAnimationSound;                 // 0x0
        int32 m_lSequenceID;                      // 0x4
    };

    ZLNKOBJ(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZLNKOBJ();
    virtual bool PostLoad(ISerializerStream &stream);
    virtual void LoadSave(ISerializerStream &stream, const bool saving);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void CalcCenSize();
    virtual int AnimCallBackToId(ActiveAnimCB cb);
    virtual ActiveAnimCB AnimCallBackFromId(int id);
    virtual bool WantViewPrimHideUnhideRequest() const;
    virtual bool WantViewPrimHide(uint8 lLODControl, bool bFirstPersonCamera) const;
    virtual bool WantViewPrimHideMirrors(uint8 lLODControl) const;
    virtual uint8 GetLODMaskOverride() const;
    virtual void ClassInit();
    virtual void PostClassInit();
    virtual void ClassFrameUpdate();
    virtual void PushState();
    virtual void PopState();
    virtual void CopyData(const ZGEOM *Source);
    virtual const bool IsAttached() const;
    virtual void SetAttachedTo(ZLNKOBJ *pAttachedTo);
    virtual ZLNKOBJ *GetAttachedTo() const;
    virtual void InitObjMatBone();
    virtual void CloseObjMatBone();
    virtual Animation::Header *GetAnim(const char *pName) const;
    virtual void StopAllAnims(bool bOnlyFullBody);
    virtual void StopUBAnims();
    virtual void StopAnim(Animation::ActiveAnimation *anim);
    virtual Animation::ActiveAnimation *ActivateAnimSegment(Animation::Header *pAnimHeader, int32 AnimCon, V1 fStartFrame, V1 fEndFrame, float fAnimSpeed);
    virtual Animation::ActiveAnimation *ActivateAnimSegment(ZAnimVariationHandle animVariationHandle, int32 AnimCon, V1 fStartFrame, V1 fEndFrame, float fAnimSpeed);
    virtual Animation::ActiveAnimation *ActivateAnim(Animation::Header *pAnimHeader, int32 AnimCon);
    virtual bool SetActiveAnimDestination(const float *m0, const float *p0, float fFrameNr);
    virtual bool CheckActiveAnim(Animation::Header *pAnimHeader, int32 lBoneNr);
    virtual Animation::ActiveAnimation *SetBoneFrameBlend(Animation::Header *pAnimHeader, V1 fFrameTime, V1 fBlendPrc, bool bRealFrame, uint32 lControl);
    virtual void SetDualFrame(Animation::Header *pAnimHeader1, V1 fFramePrc1, Animation::Header *pAnimHeader2, V1 fFramePrc2, V1 fFrame12BlendPrc, float fBlendPrc);
    virtual bool GroundAnimated() const;
    void GetAnimCollectionProperty(ZRTString &anim_collection_name);
    void SetAnimCollectionProperty(const ZRTString &anim_collection_name);
    const char *LoadAnimVariationsBuffer(const char *pFileName);
    virtual void OnMetaKey(Animation::ActiveAnimation *pBoneAnim, Animation::ZMetaKey *MetaData, const char *pszMetaDataString);
    virtual ZPoseAnim *ActivatePoseAnim(char *pPoseData, float fDuration, uint32 rHost, float fTimeMultiplier);
    virtual bool StopPoseAnim(uint32 rHost, bool bForceStop);
    virtual void StopAudio();
    virtual void StopAnimSound(bool fullBody, int32 lSequenceID, bool bForced);
    virtual void StopAllAnimSounds();
    virtual uint32 CheckLineCollision(float *pTime, const float *vLineStart, const float *vLineDirection) const;
    virtual uint32 CheckLineCollision(float *pTime, const float *vLineStart, const float *vLineDirection, float *vExtendSize) const;
    virtual uint32 CheckBoxCollision(const float *mMat, const float *vPos, const float *vBoxSize) const;
    virtual bool Use2Skeletons();
    virtual void LocalStateIK();
    virtual void GetDefaultBones(ZBone *pBones, uint32 lFirstBoneNum) const;
    virtual void SetDefaultBones(const ZBone *pBones, const SBoneDefinition *pBoneDefinition);
    virtual ZDeltaBone *GetAnimDeltaBones(Animation::Header *pAnimHeader);
    virtual void GetBoneMatPos(float *m0, float *p0, uint32 lBoneId) const;
    virtual bool AttachBaseGeomToBone(const ZBaseGeom *pBaseGeom, uint32 lBoneId, const float *mOffset, const float *vOffset);
    virtual void DetachBaseGeomFromBone(const ZBaseGeom *pBaseGeom, uint32 lBoneId);
    virtual uint32 GetAttachedBaseGeomBoneId(const ZBaseGeom *pBaseGeom);
    virtual void GetGroundBoneAnimMatPos(M33 &m0, V3 &p0, Animation::Header *pAnim, float fFrame, bool bMirror);
    virtual void GetGroundBoneDeltaMatPos(M33 &mDelta, V3 &vDelta, Animation::Header *pAnim, float fFrameFrom, float fFrameTo);
    virtual bool GetAttachedGeomMatPos(const ZBaseGeom *pBaseGeom, float *m0, float *p0) const;
    virtual bool DisplayBone(uint32 lBoneNr, bool bDisplay);
    virtual void GetFocusMatPos(float *m0, float *p0) const;
    virtual void DisplayAllBones(bool bDisplay);
    virtual void GetRootFocusMatPos(float *m0, float *p0);
    virtual int32 GetBoneNrFromId(uint8 lBoneId) const;
    virtual int32 GetBoneFromPoint(const float *p0) const;
    virtual int32 GetBoneNrFromName(const char *pName) const;
    virtual const char *GetBoneName(int32 lBoneNr) const;
    virtual const ZBone *GetOrigLocalBones() const;
    virtual const SBoneDefinition *GetBoneDefinitions() const;
    virtual void CopyGeometryFrom(ZGEOM *pZGeom);
    virtual void CopyGeometryFrom(uint32 lNewPrim);
    virtual void CopyPoseFrom(ZLNKOBJ *pSource);
    virtual bool ChangeMesh(ZGROUP *pNewMeshGroup);
    virtual void PrintAllBoneNames() const;
    virtual void SetCutSequence(bool bCutSequence);
    virtual void MoveToMatPos(const float *pOrientation, const float *pPos);
    virtual void SetRootTMParent(float *m0, float *p0);
    virtual bool EventCallBack(Animation::ActiveAnimation *pZBoneAnim, float fCallBackStartFrame, float fFrame, void *pData);
    virtual void OnMoving();
    virtual void OnMoved();
    virtual void CalcTightCenSize(float *vCenter, float *vSize) const;
    virtual void CalcShadowProjectPlane(float *vTans, const float *mObjectToLight, const float *vObjectToLight) const;
    virtual int32 GetBoneControl(int32 lBoneNr) const;
    virtual void UpdateGeometry(bool bUpdateAnims);
    virtual void ResetAllAnimBones();
    virtual void ResetInactiveBones();
    virtual void ExecuteCallBack(const char *pAnimName);
    virtual float GetBoneVolume(int lBoneNr);
    virtual void GetBoneSize(int32 iBoneNr, float *vSize);
    virtual void GetBoneCenter(int32 iBoneNr, float *vCenter);
    virtual void AnimEnd(Animation::ActiveAnimation *pBoneAnim, int32 lControl);
    virtual bool UpdateAnimationsAndGroundLink(float deltaFrameTime);
    virtual bool UpdatePoseAnimation();
    virtual bool StartAnim(Animation::ActiveAnimation *pBoneAnim, int32 Control);
    virtual REF IsInElevator() const;
    virtual float GetElevatorDeltaY() const;
    virtual bool WantBloodOnHit() const;
    virtual void LoadSaveAnimations(ISerializerStream &stream, const bool saving);
    int GetAnimVariationHandle(ZAnimVariationHandle &anim, const char *pName) const;
    ZAnimVariationHandle GetAnimVariationHandle(const char *pName) const;
    bool HasRunningUBAnim();
    void AddMetaKeyCallBacks(Animation::ActiveAnimation *pBoneAnim);
    bool MetaKeyCallBack(Animation::ActiveAnimation *pBoneAnim, float fCallBackStartFrame, float fFrame, REF rGeomRef);
    void StartAnimSound(int32 soundIndex, bool fullBody, Animation::ActiveAnimation *pBoneAnim, float fStartOffsetFrames, bool bReversed, int32 lSequenceID);
    bool AnimSoundCallback(Animation::ActiveAnimation *pZBoneAnim, float fCallBackStartFrame, float fFrame, REF rGeomRef);
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;
    Animation::Header *GetAnimHeaderFromVariation(ZAnimVariationHandle animVariationHandle) const;
    Animation::Header *GetAnimHeaderFromVariation(ZAnimVariationHandle animVariationHandle, int iAnimVarFlags, float fRand) const;
    bool GetActiveAnimDestination(float *m, float *v);
    Animation::Header *GetAnimHeaderFromHandleName(const char *szAnimName) const;
    const ZBone *GetGlobalPrimBones() const;
    int32 PlayAnimSegment(int32 iAnimIndex, uint32 dwMode, float fFrom, float fTo, float fSpeed);
    int32 PlayAnimSegment(Animation::Header *pAnimHeader, uint32 dwMode, float fFrom, float fTo, float fSpeed);
    bool IsAnimationRunning(int animId);
    Animation::Model *GetAnimationModel() const { return m_Model; }
    ZPoseAnim *GetPoseAnim() const { return m_pPoseAnim; }
    Animation::ActiveAnimation *GetActiveAnimation(int animId);
    Animation::ActiveAnimation *GetActiveAnimation(Animation::Header *pAnim);
    Animation::ActiveAnimation *GetGroundAnimation() const;
    bool HasRunningAnim();
    void InitAnimSound();
    bool HideBone(uint8 lBoneId, bool bHide);
    void GetBoneCenSize(float *vCenter, float *vSize, uint32 lBoneIndex) const;
    void GetBonesCenSize(float *vCenter, float *vSize) const;
    void GetBoneMatPos(float *m0, float *p0, uint32 lBoneId, ZBone *pBones) const {
        ZBoneModifyBase *pBoneModify = m_pBoneModify;
        pBoneModify->GetBoneMatPos(m0, p0, lBoneId, this, pBones);
    }
    uint32 NumActiveBones() const;
    void ResetFrameAnims();
    bool IsInCutSequence() const { return m_bCutSequence; }
    bool GetHideInThisView() const { return m_bHideInThisView; }
    ZBoneModifyBase *GetBoneModifier() { return m_pBoneModify; }
    uint32 GetVariantId() const { return m_lVariantId; }
    void SetVariantId(uint32 variantId) { m_lVariantId = variantId; }
    void SetSoundMappingMaterial(uint32 soundMappingMaterial) { m_SoundMappingMaterial = soundMappingMaterial; }
    uint32 GetSoundMappingMaterial() const { return m_SoundMappingMaterial; }
    const ZBone &GetGround() const { return m_Ground; }

private:
    friend class ZHM3DialogControl;
    friend class Locomotion::ZFullBody;
    ZPoseAnim *m_pPoseAnim;                       // 0x010
    ActBoneMotion2 *m_pMotions2;                  // 0x014
    int32 m_pMotions2BoneCount;                   // 0x018
    ZBone m_Ground;                               // 0x01c
    uint32 m_lVariantId;                          // 0x04c
    GameEntity *m_pGameEntity;                    // 0x050
    SAnimSound m_AnimSound[2];                    // 0x054
    uint32 m_SoundMappingMaterial;                // 0x064

public:
    uint8 m_iVisionID;                            // 0x068
    uint8 GetVisionID() const { return m_iVisionID; }
    void SetVisionID(uint8 id) { m_iVisionID = id; }
    void SetPelvisBoneOffset(float fOffset) { m_fPelvisBoneOffset = fOffset; }
    unsigned char unknown_069[0x6c - 0x69];

private:
    Animation::Model *m_Model;                    // 0x06c
    ZRTString animCollectionName;
    ZAnimVariationBuffer m_AnimVariations;        // 0x074
    ZAnimTemplatesNames m_TemplateNames;          // 0x07c
    uint8 m_iAnimVariationFlags;                  // 0x080
    unsigned char unknown_081[0x3];

public:
    ZBoneModifyBase *m_pBoneModify;               // 0x084

private:
    bool m_bCutSequence;                          // 0x088
    bool m_bHideInThisView;                       // 0x089
    unsigned char unknown_08a[0x2];
    ZDeltaBone m_QGroundAnimDestOld;              // 0x08c
    ZDeltaBone m_QGroundAnimDest;                 // 0x0a8
    ZDeltaBone m_QGroundAnimCurrent;              // 0x0c4
    float m_GroundAnimDestStartFrame;             // 0x0e0
    float m_GroundAnimDestEndFrame;               // 0x0e4
    float m_fPelvisBoneOffset;                    // 0x0e8
    ZLNKOBJ *m_pAttachedTo; // 0xec
    uint8 m_LODMask;                              // 0x0f0
    bool m_bUseLODMASK;                           // 0x0f1
    bool m_FramesReset;                           // 0x0f2
    bool m_bMetaKeyCallBacks;                     // 0x0f3
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zlnkobj_size[(sizeof(ZLNKOBJ) == 0xf4) ? 1 : -1];
typedef char check_zlnkobj_align[(__alignof__(ZLNKOBJ) == 4) ? 1 : -1];

// The pinned EE toolchain ships no <stddef.h>, so member offsets are checked
// with the standard null-object address idiom in compile-time array bounds.
#define OPENBLOOD_MEMBER_OFFSET(type, member) ((unsigned int)&(((type *)0)->member))
struct ZLNKOBJLayoutCheck {
    typedef char check_zlnkobj_templatenames_offset[(OPENBLOOD_MEMBER_OFFSET(ZLNKOBJ, m_TemplateNames) == 0x7c) ? 1 : -1];
    typedef char check_zlnkobj_visionid_offset[(OPENBLOOD_MEMBER_OFFSET(ZLNKOBJ, m_iVisionID) == 0x68) ? 1 : -1];
    typedef char check_zlnkobj_model_offset[(OPENBLOOD_MEMBER_OFFSET(ZLNKOBJ, m_Model) == 0x6c) ? 1 : -1];
    typedef char check_zlnkobj_boneModify_offset[(OPENBLOOD_MEMBER_OFFSET(ZLNKOBJ, m_pBoneModify) == 0x84) ? 1 : -1];
    typedef char check_zlnkobj_pelvisbone_offset[(OPENBLOOD_MEMBER_OFFSET(ZLNKOBJ, m_fPelvisBoneOffset) == 0xe8) ? 1 : -1];
    typedef char check_zlnkobj_attachedto_offset[(OPENBLOOD_MEMBER_OFFSET(ZLNKOBJ, m_pAttachedTo) == 0xec) ? 1 : -1];
    typedef char check_zlnkobj_posedanim_offset[(OPENBLOOD_MEMBER_OFFSET(ZLNKOBJ, m_pPoseAnim) == 0x10) ? 1 : -1];
    typedef char check_zlnkobj_animsound_offset[(OPENBLOOD_MEMBER_OFFSET(ZLNKOBJ, m_AnimSound) == 0x54) ? 1 : -1];
};
#undef OPENBLOOD_MEMBER_OFFSET
#endif

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

class ZSpeedTestLnkObj : public ZLNKOBJ {
public:
    ZSpeedTestLnkObj(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZSpeedTestLnkObj();
    virtual void ClassFrameUpdate();
    ZSpeedTestLnkObj *SpawnCopy(uint32 lVariantId, bool bStartAnim);
    void CreateOmni(const float *p0, uint32 lDiffuseColor);
    static ZGEOM *m_pMainMan;
    static uint32 m_lCopyCount;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void ClassInit();
    void SpawnFrameUpdate();
    void AddCopy(ZSpeedTestLnkObj *pCopy);
protected:
    ZSpeedTestLnkObj **m_pCopies;                 // 0x0f4
    uint32 m_lNumCopies;                          // 0x0f8
    uint32 m_lMaxNumCopies;                       // 0x0fc
};

class ZCastLnkObj : public ZSpeedTestLnkObj {
public:
    ZCastLnkObj(const char *Name, ZBaseGeom *pBaseGeom);
    virtual ~ZCastLnkObj();
    virtual void ClassFrameUpdate();
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    uint8 GetLODMaskOverride() const;
    static uint8 m_lDisplayLOD;
private:
    uint32 m_lTextId;                             // 0x100
    bool m_bCreateAllVariants;                    // 0x104
};

typedef char check_zspeedtestlnkobj_size[(sizeof(void *) != 4 || (sizeof(ZSpeedTestLnkObj) == 0x100)) ? 1 : -1];
typedef char check_zcastlnkobj_size[(sizeof(void *) != 4 || (sizeof(ZCastLnkObj) == 0x108)) ? 1 : -1];

#endif
