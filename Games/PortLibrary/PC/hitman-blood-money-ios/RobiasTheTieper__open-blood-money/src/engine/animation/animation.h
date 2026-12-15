#ifndef OPENBLOOD_INCLUDE_ENGINE_ANIMATION_ANIMATION_H
#define OPENBLOOD_INCLUDE_ENGINE_ANIMATION_ANIMATION_H

#include "openblood/engine_types.h"
#include "engine/system/scratchpad.h"
#include "engine/animation/streampacker.h"
#include "engine/fysix/fysix_vector.h"
#include "openblood/crt.h"

class ZLNKOBJ;
class ZGEOM;
class ISerializerStream;
class ZPoolAllocator;
class ZPoolAllocLinkSortRefTab;
struct ZBoneQuat {
    float m_vQuat[4];
    float m_vPosition[3];
    union {
        float m_Blend;
        int32 m_lBlend;
    };
    int32 m_MagicNr;
    float m_Align[3];
} __attribute__((aligned(16)));

typedef char check_bonequat_size[(sizeof(ZBoneQuat) == 0x30) ? 1 : -1];
typedef float Q4[4];

#if defined(OPENBLOOD_TARGET_PS2)
enum EAnimationScratchpad {
    SPR_ANIM_STATE = 0x70003a50,
    SPR_ANIM_STATE_SECOND = 0x70003bf0,
    SPR_ANIM_STATE_BLENDING = 0x70003d90
};
#else
unsigned char *const SPR_ANIM_STATE = g_Scratchpad + 0x3a50;
unsigned char *const SPR_ANIM_STATE_SECOND = g_Scratchpad + 0x3bf0;
unsigned char *const SPR_ANIM_STATE_BLENDING = g_Scratchpad + 0x3d90;
#endif

enum EStates {
    eTorsoState = 0,
    eSpineState = 1,
    eHeadState = 2,
    eLeftLeg = 3,
    eRightLeg = 4,
    eLeftArm = 5,
    eRightArm = 6,
    eLeftHand = 7,
    eRightHand = 8,
    eStates = 9
};

enum EStateMask {
    eTorsoMask = 1,
    eSpineMask = 2,
    eHeadMask = 4,
    eLeftLegMask = 8,
    eRightLegMask = 16,
    eLeftArmMask = 32,
    eRightArmMask = 64,
    eLeftHandMask = 128,
    eRightHandMask = 256,
    eAllStates = 511
};

enum EQuatIds {
    ePelvisQuat = 0,
    eSpineQuat = 1,
    eNeckQuat = 2,
    eHeadQuat = 3,
    eLeftFootQuat = 4,
    eRightFootQuat = 5,
    eLeftHandQuat = 6,
    eLeftClavicleQuat = 7,
    eRightHandQuat = 8,
    eRightClavicleQuat = 9,
    eQuats = 10
};

enum DataType {
    eAngle = 0,
    eFloat = 1,
    eGenericFloat = 2,
    eQuat = 3,
    eBone = 4
};

struct DataInfo {
    DataType m_Type;
    float m_Prec;

    void Set(DataType type, float precision) {
        m_Type = type;
        m_Prec = precision;
    }
};

namespace Animation {
enum EPoseID {
    MaxPoseIDs = 126,
    ePoseIdNA = 127
};
struct ZStateBlending;
}
struct ZHumanState;

struct ZHumanState {
    static int BoneIds(int statenr, uint16 *ids);
    ZHumanState() {
        if (firstRun) {
            InitStaticData();
            firstRun = 0;
        }
        Reset();
    }
    void Reset();
    static void InitStaticData();
    static void NukeStaticData() { firstRun = 1; }
    static void SetCompressionRatio(float scale);
    void Blend(ZHumanState *newstate, float blend, int statemask);
    void Blend(int statemask, ZHumanState *newstate, Animation::ZStateBlending *curblend, Animation::ZStateBlending *newblend, float deltat);
    int Mirror(int statemask);
    static int firstRun;
    static int16 m_StateId2Pos[74];
    static DataInfo m_DataInfo[74];
    static int m_FloatCount[9];
    static int m_FloatStart[9];
    static int m_QuatCount[9];
    static int m_QuatStart[9];
    static char *m_StateName[9];
    static char *m_Names[74];

    Q4 m_Quats[10];                               // 0x000
    float m_Floats[64];                           // 0x0a0
};
class ZBone;

struct ZBoneConstraint {
    uint8 m_lType;                                // 0x0
    uint8 m_lStructSize;                          // 0x1
    uint8 m_lBoneIndex;                           // 0x2
    uint8 m_Pad;                                  // 0x3

    const ZBoneConstraint *Next() const { return (const ZBoneConstraint *)((const uint8 *)this + m_lStructSize); }
};

struct ZBoneConstraintLookAt : ZBoneConstraint {
    uint8 m_lNrTargets;                           // 0x04
    uint8 m_lLookAtAxis;                          // 0x05
    uint8 m_lUpBoneAlignmentAxis;                 // 0x06
    uint8 m_lLookAtFlip;                          // 0x07
    uint8 m_lUpFlip;                              // 0x08
    uint8 m_UpnodeControl;                        // 0x09
    uint8 m_AlignedToUpnodeAxis;                  // 0x0a
    uint8 m_UpNodeParentIdx;                      // 0x0b
    uint8 m_TargetParentIdx[2];                   // 0x0c
    uint8 _align[2];                              // 0x0e
    float m_lBoneTargetsWeights[2];               // 0x10
    float m_TargetPos[2][3];                      // 0x18
    float m_UpPos[3];                             // 0x30
};

struct ZPoseBoneHeader {
    uint32 m_PoseData;
    uint32 m_PoseIndexToOffsetLookup;
    int32 m_PoseBones;
    uint32 m_PoseIdToPosLookup;
    int32 m_PoseCount;
};

enum EBoneIndex {
    eBoneIndexNA = 255
};

namespace Animation {

struct Manager;
struct ZAngelBone;
struct ZStateBlending;
struct ZBlendBone;

typedef uint16 BoneID;
typedef uint8 BoneIndex;

enum EBoneID {
    Pelvis = 0,
    Spine0 = 1,
    Spine1 = 2,
    Spine2 = 3,
    Neck = 4,
    Head = 5,
    LULeg = 6,
    LLLeg = 7,
    LAnkle = 8,
    LToe = 9,
    RULeg = 10,
    RLLeg = 11,
    RAnkle = 12,
    RToe = 13,
    LClavicle = 14,
    LUArm = 15,
    LLArm = 16,
    LHand = 17,
    LForeTwist0 = 18,
    LForeTwist1 = 19,
    RClavicle = 20,
    RUArm = 21,
    RLArm = 22,
    RHand = 23,
    RForeTwist0 = 24,
    RForeTwist1 = 25,
    Lod0 = 26,
    LFinger10 = 26,
    LFinger11 = 27,
    LFinger12 = 28,
    LFinger20 = 29,
    LFinger21 = 30,
    LFinger22 = 31,
    LFinger30 = 32,
    LFinger31 = 33,
    LFinger32 = 34,
    LFinger40 = 35,
    LFinger41 = 36,
    LFinger42 = 37,
    LThumb0 = 38,
    LThumb1 = 39,
    LThumb2 = 40,
    RFinger10 = 41,
    RFinger11 = 42,
    RFinger12 = 43,
    RFinger20 = 44,
    RFinger21 = 45,
    RFinger22 = 46,
    RFinger30 = 47,
    RFinger31 = 48,
    RFinger32 = 49,
    RFinger40 = 50,
    RFinger41 = 51,
    RFinger42 = 52,
    RThumb0 = 53,
    RThumb1 = 54,
    RThumb2 = 55,
    eStateBoneCount = 56,
    Ground = 56,
    eCamera = 57,
    eLHandAttacher = 58,
    eRHandAttacher = 59,
    eStaticBoneCount = 60,
    MaxBoneIDs = 1022,
    eBoneIdNA = 1023
};

enum EHeaderMask {
    HEADERMASK_HasQuats = 0x2,
    HEADERMASK_HasState = 0x4,
    HEADERMASK_UpperBody = 0x8,
    HEADERMASK_HasUncompressed = 0x10,
    HEADERMASK_HasPose = 0x20,
    HEADERMASK_GroundAnimated = 0x40,
    HEADERMASK_DiscreteFrames = 0x04000000
};

enum EOldControl {
    OLDCONTROL_UpperBody = 0x10
};

enum EActiveAnimModes {
    eStopped = 0,
    eLoop = 1,
    eFrame = 2,
    eOnce = 3,
    ePlayMode = 7,
    eDualFrame = 8,
    eLeftHandTarget = 16,
    eRightHandTarget = 32,
    eLeftAnkleTarget = 64,
    eRightAnkleTarget = 128,
    eMirror = 256,
    eAnimDest = 512,
    eMoveGround = 1024,
    eAimTarget = 2048,
    eIsControled = 4096,
    eFromLocomotionSystem = 8192,
    eNeverUsed = 16384,
    eFullBody = 32768,
    ePaused = 1048576,
    eManualBlending = 2097152,
    eDisablePostAnim = 4194304,
    eAimNoLeftArmCor = 8388608,
    eAimNoRightArmCor = 16777216,
    eAimNoCamCorection = 33554432,
    eNoInterpolation = 67108864,
    eNotifyMovment = 134217728,
    ePriority = 458752,
    ePrio0 = 0,
    ePrio1 = 65536,
    ePrio2 = 131072,
    ePrio3 = 196608
};

struct Header {
    int16 m_States;                               // 0x00
    int16 m_OrgStartFrame;                        // 0x02
    int16 m_Frames;                               // 0x04
    int16 m_RealFPS;                              // 0x06
    int32 m_Mask;                                 // 0x08
    int32 m_Size;                                 // 0x0c
    int32 m_StateOffset;                          // 0x10
    int32 m_QuatOffset;                           // 0x14
    int32 m_GroundOffset;                         // 0x18
    int32 m_MetaDataOffset;                       // 0x1c
    int32 m_PoseDataOffset;                       // 0x20
    float m_BlendFrames;                          // 0x24
    float m_CycleDist[3];                         // 0x28
    int32 m_OldControl;                           // 0x34
    int32 m_SoundIndex;                           // 0x38
    char *m_Name;                                 // 0x3c

    static Header *RefToPtr(int id);
    int GetRef() const;
    int32 GetSoundIndex() const { return m_SoundIndex; }
    bool IsUpperBody() const { return (m_Mask & HEADERMASK_UpperBody) != 0; }
    bool IsFullBody() const { return !IsUpperBody(); }
    int Length() { return m_Frames - 1; }
    void DePackState(ZHumanState *state, float frame, Manager *manager, int bailAt);
    void DePackQuats(int16 *pBoneIdToPosLookup, ZBoneQuat *pBones, float frame, Manager *manager);
    void DePackPose(int16 *pPoseToPosLookup, float *poseBuf, float frame, Manager *manager);
    void DePackUncompressed(BoneIndex *pBoneIdToIndexLookup, ZBoneQuat *pBones, float frame, Manager *manager);
    void GetGround(Manager *manager, float frame, float *q, float *v, bool bMirror);
    bool HasBone(Manager *manager, EBoneID boneId);
};

#if !defined(OPENBLOOD_TARGET_PS2)
struct HeaderFileRecord {
    char m_Fields[0x3c];
    uint32 m_Name;
};
#endif

struct ZMetaKey {
    uint32 lFrame;                                // 0x0
    uint32 lValue;                                // 0x4
    uint32 length;                                // 0x8
    uint32 lStringOffset;                         // 0xc

    const char *GetString();
};

struct ZNameList {
    ZNameList() : m_Names(0), m_Size(0), m_Count(0) {}
    char *m_Names;                                // 0x0
    int32 m_Size;                                 // 0x4
    int32 m_Count;                                // 0x8

    int GetId(const char *name, int none);
};

struct CrowdHeader {
    char m_szName[32];                            // 0x00
    int32 m_iOffset;                              // 0x20
    int32 m_iFrames;                              // 0x24
};

struct ActiveAnimation {
    enum ECallType {
        CALL_ONCE = 0,
        CALL_ALWAYS = 1,
        CALL_LOOP = 2,
        CALL_LOOP_ALWAYS = 3
    };

    ActiveAnimation() {
        mode = eNeverUsed;
        Create(0);
    }

#if defined(OPENBLOOD_TARGET_PS2)
    static char s_AnimationCallbackBuffer[0x2200 * sizeof(uintptr)];
#else
    static char s_AnimationCallbackBuffer[0x2200 * sizeof(uintptr) * 4];
#endif
    static ZPoolAllocator s_AnimationCallbackAllocator;

    Header *header;                               // 0x00
    float frame;                                  // 0x04
    float startFrame;                             // 0x08
    float endFrame;                               // 0x0c
    float blend;                                  // 0x10
    float deltaframe;                             // 0x14
    int32 mode;                                   // 0x18
    int32 sequenceId;                             // 0x1c
    V1 m_fRemCallBackFrame;                       // 0x20
    ZLNKOBJ *m_pLnkObj;                           // 0x24
    ZPoolAllocLinkSortRefTab *m_prtCallBacks;     // 0x28

    typedef bool (ZGEOM::*ActiveAnimCB)(ActiveAnimation *, float, float, REF);

    void LoadSave(ISerializerStream &stream, bool saving);
    void Create(ZLNKOBJ *pLnkObj);
    void Destroy(bool bUpdateAlways);
    void UpdateCallBacks();
    void AddCallBack(float fFrameNr, ActiveAnimCB CallBack, REF rGeomRef, long lType, REF rCallReference);
    void AddCallBackAlways(float fFrameNr, ActiveAnimCB CallBack, REF rGeomRef);
    void AddCallBackLoop(float fFrameNr, ActiveAnimCB CallBack, REF rGeomRef);
    void AddMetaKeyCallBack(uint32 lValue, ActiveAnimCB CallBack, REF rGeomRef, long lType, REF rCallReference);
    void AddMetaKeyCallBack(const char *pszMetaString, ActiveAnimCB CallBack, REF rGeomRef, long lType);
};

struct SBACallBack {
    REF rGeomRef;
    REF rCallReference;
    int16 lType;
    ActiveAnimation::ActiveAnimCB CallBack;
};

struct StateCacheEntry {
    StreamPacker::BlockCache m_Entry;             // 0x000
    int32 m_Used;                                 // 0x010
    StateCacheEntry *m_Next;                      // 0x014
    float m_Data[936];                            // 0x018
};

struct StateCache {
private:
    StateCacheEntry **m_CacheEntry;               // 0x00
    StateCacheEntry *m_Data;                      // 0x04
    int32 m_CacheLines;                           // 0x08
    StateCacheEntry **m_AllocStack;               // 0x0c
    int32 m_AllocPos;                             // 0x10
    int32 m_AnimCount;                            // 0x14
    int32 m_Hits;                                 // 0x18
    int32 m_Misses;                               // 0x1c

public:
    ~StateCache();
    StateCacheEntry *FindEntry(int animNr, int block);
    StateCacheEntry *AllocEntry(int animNr, int block);
    void Update();
};

struct Manager {
    Manager();
    int Clear();
private:
    Header *m_Headers;                            // 0x00
public:
    int32 m_Animcount;                            // 0x04
    CrowdHeader *m_pCrowdHeaders;                 // 0x08
    int32 m_iCrowdAnimCount;                      // 0x0c
    unsigned char *m_Data;                        // 0x10
    int32 m_Pos;                                  // 0x14
    int32 m_MaxPos;                               // 0x18
    int m_OwnsBuffers;                            // 0x1c
    int m_StateSize;                              // 0x20
    int m_HumanQuatSize;                          // 0x24
    int m_QuatSize;                               // 0x28
    int m_PoseSize;                               // 0x2c
    bool m_PlayUncompressed;                      // 0x30
    ZNameList m_BoneNames;                        // 0x34
    ZNameList m_AnimNames;                        // 0x40
    ZNameList m_PoseNames;                        // 0x4c
    StateCache *m_Cache;                          // 0x58
    int m_SizeUncompressed;                       // 0x5c
    char *m_pMetaKeyData;                         // 0x60
    char *m_pMetaKeyDataStrings;                  // 0x64

    int ToIndex(const Header *anim) const {
        if (!anim)
            return -1;
        return anim - m_Headers;
    }
    Header *FromIndex(int id) const {
        if (id == -1)
            return 0;
        return m_Headers + id;
    }
    Header *PlayHeader(Header *anim) const {
        if (m_PlayUncompressed)
            anim++;
        return anim;
    }
    void GetInt32(void *&p, int32 &value) {
        value = *reinterpret_cast<int32 *>(p);
        p = reinterpret_cast<char *>(p) + sizeof(int32);
    }
    template <class T>
    T *GetArray(void *&p, int32 &count) {
        int s = count * sizeof(T);
        void *tmp = s ? p : 0;
        p = reinterpret_cast<char *>(p) + s;
        return static_cast<T *>(tmp);
    }
    uint32 GetMetaKeyDataLength(int metaDataOffset);
    ZMetaKey *GetMetaKeyData(int metaDataOffset);
    int32 GetFrameFromMetaValue(int metaDataOffset, unsigned int lValue, int32 *pEntryID);
    int32 GetFrameFromMetaString(int metaDataOffset, const char *pszMetaString, unsigned int iStartFrame);
    int LoadDataBlock(void *data, int size);
};

struct ZAngelBone {
    float m_Quat[4];
    float m_Pos[3];
};

struct IKTarget {
    IKTarget() {
        vset(m_Pos, 0.0f, 0.0f, 0.0f);
        memset(m_Data, 0, sizeof(m_Data));
        m_Weight = 0.0f;
    }

    V3 m_Pos;
    float m_Weight;
    union {
        float m_Data[6];
        struct {
            float m_Blend[2];
            int32 m_Mode;
            float m_Speed;
        } m_LookAt;
        struct {
            float m_Blend[3];
            int32 m_Mode;
            float m_RecoilVert;
            float m_RecoilHorz;
        } m_Aim;
        struct {
            float m_Quat[4];
            int32 m_Mode;
        } m_Target;
        struct {
            float m_Quat[4];
        } m_SpineLock;
    };
};

enum ETargets {
    eLookAt = 0,
    eAim = 1,
    eSpineLock = 2,
    eLeftHand = 3,
    eRightHand = 4,
    eLeftAnkle = 5,
    eRightAnkle = 6,
    eTargets = 7
};

enum ELookAtModes {
    eLookAtTorso = 0,
    eLookAtSpine = 1,
    eLookAtHead = 2,
    eLookAtMode = 3,
    eLookAtGround = 4,
    eLookAtLocal = 8,
    eLockHands = 16,
    eLookAtExact = 32,
    eNoEyeLookAt = 64,
    eLookAtAngles = 128
};

enum EAimModes {
    eAimNormal = 0,
    eAimTorso = 1,
    eAim1st = 2,
    eAimLocal = 8
};

enum ETargetModes {
    eTargetNone = 0,
    eTargetAimCorection = 1
};

struct ZPoseBone {
    float m_Quat[4];
    float m_Pos[3];
    float m_Scale[3];
    int32 m_BoneIndex;
};

struct ZPoseCollection {
    ZPoseCollection() : m_PoseIdx(0) {}
    uint32 m_PoseIdx;
    ZPoseBone *poseData();
    int32 *indexToOffsetLookup();
    int16 *idToPosLookup();
    int32 poseCount();
};

struct ZBlendBone {
    float m_Quat[4];
    float m_Pos[3];
    union {
        float m_Blend;
        int32 m_lBlend;
    };
    int32 m_MagicNr;
    int32 m_Align[3];
} __attribute__((aligned(16)));

struct ZStateBlending {
    uint32 m_MagicNumber;
    float m_BlendTime;
};

struct ScaleInfo {
    float m_ArmScale;
    float m_HipScale;
};

union ZAnimHistory {
    int16 m_Mask;
    struct {
        int m_Id : 15;
        int m_Mirrored : 1;
    };
};

struct Model {
    Model();

    int16 *m_PoseIdToPosLookup;                   // 0x000
    ZAngelBone *m_AngelPose;                      // 0x004
    BoneID *m_BoneIndexToIdLookup;                // 0x008
    BoneIndex *m_BoneIdToIndexLookup;             // 0x00c
    BoneIndex *m_Parent;                          // 0x010
    ScaleInfo m_ScaleInfo;                        // 0x014
    ZPoseCollection m_Poses;                      // 0x01c
    int16 *m_BoneIdToPosLookup;                   // 0x020
    ActiveAnimation m_ActiveAnims[4];             // 0x024
    uint8 m_DepackOrder[4];                       // 0x0d4
    uint8 m_OrderSize;                            // 0x0d8
    bool m_Animated;                              // 0x0d9
    bool m_FaceAnimated;                          // 0x0da
    bool m_Valid;                                 // 0x0db
    ZAnimHistory m_LastFullBody;                  // 0x0dc
    ZAnimHistory m_LastUpperBody;                 // 0x0e0
    IKTarget m_Targets[eTargets];                 // 0x0e4
    int m_BoneCount;                              // 0x1fc
    ActiveAnimation m_BlendAnim;                  // 0x200
    ActiveAnimation m_LastAnim;                   // 0x22c
    V2 m_Banking;                                 // 0x258
    ZAngelBone m_PelvisPlacement;                 // 0x260
    float m_PelvisPlacementWeight;                // 0x27c
    V3 m_AimDir;                                  // 0x280
    float *m_PoseWeights;                         // 0x28c
    ZStateBlending *m_StateBlending;              // 0x290
    ::ZBone *m_Bones;                             // 0x294
    ::ZHumanState *m_State;                       // 0x298
    char *m_StateStore;                           // 0x29c
    ZBlendBone *m_BlendBones;                     // 0x2a0

    static int m_EyePoseId[2][4];
    static int m_EyePoseIdOk;
    static void ResolveStaticResourceRefs();
    int DynamicSize(ZLNKOBJ *pLnkObj, uint32 poseIdx, uint32 id2IndexIdx, uint32 index2IdIdx, uint32 id2PosIdx, uint32 parentIdx, bool stateModel, int boneCount);
    void Init(ZLNKOBJ *pLnkObj, ::ZBone *pBones, uint32 poseIdx, uint32 id2IndexIdx, uint32 index2IdIdx, uint32 id2PosIdx, uint32 parentIdx, bool stateModel, char *buffer, int boneCount);
    static void GetAimFrames(float &fCircle1Prc, float &fCircle2Prc, float &fBlendPrc, float fAngleHorz, float fAngleVert);
    int DepackOrder(uint8 *order);
    void PrepareAnim();
    void PoseRotationAndTranslation();
    void AnimateState(Manager *manager, float deltat);
    void StateFit(ZAngelBone *spine);
    void BlendOutPoseWeights();
    void LookAt(ZAngelBone *spine, Manager *manager, float deltaTime);
    void Bank(float deltaTime);
    void ResetBones();
    void AnimateQuats(Manager *manager);
    void BlendQuats();
    void ModelSpaceBones();
    void PostAnim(float deltat);
};

extern Manager *manager;

int ToIndex(const Header *anim);
Header *FromIndex(int id);

}

typedef char check_humanstate_size[(sizeof(void *) != 4 || (sizeof(ZHumanState) == 0x1a0)) ? 1 : -1];
typedef char check_animation_header_size[(sizeof(void *) != 4 || (sizeof(Animation::Header) == 0x40)) ? 1 : -1];
typedef char check_animation_callback_size[(sizeof(void *) != 4 || (sizeof(Animation::SBACallBack) == 0x14)) ? 1 : -1];
typedef char check_animation_metakey_size[(sizeof(void *) != 4 || (sizeof(Animation::ZMetaKey) == 0x10)) ? 1 : -1];
typedef char check_animation_namelist_size[(sizeof(void *) != 4 || (sizeof(Animation::ZNameList) == 0xc)) ? 1 : -1];
typedef char check_animation_activeanimation_size[(sizeof(void *) != 4 || (sizeof(Animation::ActiveAnimation) == 0x2c)) ? 1 : -1];
typedef char check_animation_manager_size[(sizeof(void *) != 4 || (sizeof(Animation::Manager) == 0x68)) ? 1 : -1];
typedef char check_animation_iktarget_size[(sizeof(void *) != 4 || (sizeof(Animation::IKTarget) == 0x28)) ? 1 : -1];
typedef char check_animation_angelbone_size[(sizeof(void *) != 4 || (sizeof(Animation::ZAngelBone) == 0x1c)) ? 1 : -1];
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_animation_model_m_Valid_offset[((unsigned int)&((Animation::Model *)0)->m_Valid == 0xdb) ? 1 : -1];
typedef char check_animation_model_m_BoneCount_offset[((unsigned int)&((Animation::Model *)0)->m_BoneCount == 0x1fc) ? 1 : -1];
typedef char check_animation_model_m_Targets_offset[((unsigned int)&((Animation::Model *)0)->m_Targets == 0xe4) ? 1 : -1];
typedef char check_animation_model_m_Banking_offset[((unsigned int)&((Animation::Model *)0)->m_Banking == 0x258) ? 1 : -1];
typedef char check_animation_model_m_PelvisPlacement_offset[((unsigned int)&((Animation::Model *)0)->m_PelvisPlacement == 0x260) ? 1 : -1];
#endif
typedef char check_boneconstraintlookat_size[(sizeof(void *) != 4 || (sizeof(ZBoneConstraintLookAt) == 0x3c)) ? 1 : -1];
typedef char check_poseboneheader_size[(sizeof(void *) != 4 || (sizeof(ZPoseBoneHeader) == 0x14)) ? 1 : -1];
typedef char check_animation_posebone_size[(sizeof(void *) != 4 || (sizeof(Animation::ZPoseBone) == 0x2c)) ? 1 : -1];
typedef char check_animation_posecollection_size[(sizeof(void *) != 4 || (sizeof(Animation::ZPoseCollection) == 4)) ? 1 : -1];
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_animation_model_m_LastFullBody_offset[((unsigned int)&((Animation::Model *)0)->m_LastFullBody == 0xdc) ? 1 : -1];
typedef char check_animation_model_m_BlendAnim_offset[((unsigned int)&((Animation::Model *)0)->m_BlendAnim == 0x200) ? 1 : -1];
typedef char check_animation_model_m_AimDir_offset[((unsigned int)&((Animation::Model *)0)->m_AimDir == 0x280) ? 1 : -1];
#endif
typedef char check_animation_blendbone_size[(sizeof(void *) != 4 || (sizeof(Animation::ZBlendBone) == 0x30)) ? 1 : -1];
typedef char check_animation_animhistory_size[(sizeof(void *) != 4 || (sizeof(Animation::ZAnimHistory) == 4)) ? 1 : -1];
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_animation_model_m_PoseWeights_offset[((unsigned int)&((Animation::Model *)0)->m_PoseWeights == 0x28c) ? 1 : -1];
typedef char check_animation_model_m_StateBlending_offset[((unsigned int)&((Animation::Model *)0)->m_StateBlending == 0x290) ? 1 : -1];
typedef char check_animation_model_m_Bones_offset[((unsigned int)&((Animation::Model *)0)->m_Bones == 0x294) ? 1 : -1];
typedef char check_animation_model_m_State_offset[((unsigned int)&((Animation::Model *)0)->m_State == 0x298) ? 1 : -1];
typedef char check_animation_model_m_BlendBones_offset[((unsigned int)&((Animation::Model *)0)->m_BlendBones == 0x2a0) ? 1 : -1];
#endif
typedef char check_animation_model_size[(sizeof(void *) != 4 || (sizeof(Animation::Model) == 0x2a4)) ? 1 : -1];

void CalculateLookAtMatrix(float *m0, const ZBone *pBones, const ZBoneConstraintLookAt *pBoneConstraintLookAt);
void PositionJointQuat(ZBoneQuat *bone1, ZBoneQuat *bone2, float angle, float *joint0, float *length, float *sqrlength);
void Animation_vneg(float *v0);
extern float g_YCEN;
extern int g_UseNewAim;
extern float g_AimIkFac;
extern int g_AimBasePelvis;
extern float g_AimArmFac;

#endif
