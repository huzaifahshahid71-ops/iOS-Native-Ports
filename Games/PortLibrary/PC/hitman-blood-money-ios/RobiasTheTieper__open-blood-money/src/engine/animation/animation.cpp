#include "engine/animation/animation.h"
#include "engine/system/sqrt.h"
#include "engine/system/debugbreak.h"
#include "engine/system/abs.h"
#include "engine/system/_ps2/prefetch.h"
#include "engine/system/poolallocreftab.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/_ps2/ps2_optimize.h"
#include "engine/system/_ps2/mmi.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/drawing/zbonemodifybase.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/chunk.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"

extern "C" void Animation_vnorm(float *vector, bool flip);
extern "C" void Animation_Transform(ZBone *pBone, const ZBone *pParentBone);
extern "C" void CosSin2_Asm(float *afResult, float v0, float v1);
extern "C" void CosSin4_Asm(float *afResult, float v0, float v1, float v2, float v3);
void Animation_vmmul(float *vres, const float *v0, const float *m0);

typedef struct {
    Q4 q;
    V3 v;
} QuatPos;

template <class Dest, class Source>
inline void vcpy(Dest *dest, const Source *source) {
    const Dest x = source[0];
    const Dest y = source[1];
    const Dest z = source[2];
    dest[0] = x;
    dest[1] = y;
    dest[2] = z;
}

static inline float AcosClamped(const float fValue) {
    float fResult = 0.0f;
    if (fValue > 1.0f)
        return fResult;
    if (fValue < -1.0f)
        return 3.1415927f;
    fResult = fast_acos(fValue);
    return fResult;
}

static inline void vswap(float *v0, float *v1) {
    V3 vtemp;
    vcpy(vtemp, v1);
    vcpy(v1, v0);
    vcpy(v0, vtemp);
}

static inline void AimSinCos(float *afResult, float v) {
    v *= 0.5f;
    CosSin2_Asm(afResult, v, v);
}

static inline void CosSin(float v, float &c, float &s) {
    float afResult[4];
    CosSin2_Asm(afResult, v, v);
    c = afResult[0];
    s = afResult[1];
}

static inline void CosSin2(float v0, float v1, float &c0, float &s0, float &c1, float &s1) {
    float afResult[4];
    CosSin2_Asm(afResult, v0, v1);
    c0 = afResult[0];
    s0 = afResult[1];
    c1 = afResult[2];
    s1 = afResult[3];
}

static inline void CosSin3(float v0, float v1, float v2, float &c0, float &s0, float &c1, float &s1, float &c2, float &s2) {
    float afResult[8];
    CosSin4_Asm(afResult, v0, v1, v2, v0);
    c0 = afResult[0];
    s0 = afResult[1];
    c1 = afResult[2];
    s1 = afResult[3];
    c2 = afResult[4];
    s2 = afResult[5];
}

inline float AnimationFloor(float value) {
    int whole = static_cast<int>(value);
    return value == whole ? value : value < 0 ? whole - 1
                                              : whole;
}

Animation::Manager *Animation::manager;
int g_AimBasePelvis = 1;
int g_UseNewAim = 1;
float g_AimIkFac = 0.5f;
float g_AimArmFac = 1.0f;

DataInfo ZHumanState::m_DataInfo[74];
int ZHumanState::m_QuatCount[9];
int ZHumanState::m_QuatStart[9];
char *ZHumanState::m_StateName[9];
int ZHumanState::m_FloatCount[9];
int ZHumanState::m_FloatStart[9];
int16 ZHumanState::m_StateId2Pos[74];
char *ZHumanState::m_Names[74];
int ZHumanState::firstRun = 1;
int Animation::Model::m_EyePoseId[2][4];
int Animation::Model::m_EyePoseIdOk = 0;
int g_AnimNoBlend = 0;
float g_YCEN = 20.0f;

#if defined(OPENBLOOD_TARGET_PS2)
char Animation::ActiveAnimation::s_AnimationCallbackBuffer[0x2200 * sizeof(uintptr)];
#else
char __attribute__((aligned(16))) Animation::ActiveAnimation::s_AnimationCallbackBuffer[0x2200 * sizeof(uintptr) * 4];
#endif
ZPoolAllocator Animation::ActiveAnimation::s_AnimationCallbackAllocator(s_AnimationCallbackBuffer, sizeof(s_AnimationCallbackBuffer), "Animation::ActiveAnimation::s_AnimationCallbackAllocator", false);

typedef unsigned int DWORD;

static const DWORD BIGNUMDW = 0x4b400000;
static const float BIGNUM = *reinterpret_cast<const float *>(&BIGNUMDW);
static const DWORD MAXFLOATDW = 0x7f800000;
static const float MAXFLOAT = *reinterpret_cast<const float *>(&MAXFLOATDW);

// 0x0022e790: RestrictToEllipse (140 bytes)
void RestrictToEllipse(float &x, float &y, float radiusX, float radiusY) {
    x /= radiusX;
    y /= radiusY;
    float lengthSquared = x * x + y * y;
    if (1.0f < lengthSquared) {
        float scale = 1.0f / ZSqrt(lengthSquared);
        x *= scale;
        y *= scale;
    }
    x *= radiusX;
    y *= radiusY;
}

// 0x0022e81c: minTransformQuat (92 bytes)
static void minTransformQuat(float *q, const float *dir) {
    const float res_sqrt_2 = 0.70710677f;
    float d0 = dir[0] + 1.0f;
    float d2 = -dir[2];
    float d1 = dir[1];
    d0 = ZSqrt(d0);
    float s = res_sqrt_2 / d0;
    q[0] = 0;
    q[1] = d2 * s;
    q[2] = d1 * s;
    q[3] = d0 * res_sqrt_2;
}

// 0x0022e878: Animation::ToIndex (36 bytes)
int Animation::ToIndex(const Header *anim) {
    return manager->ToIndex(anim);
}

// 0x0022e89c: Animation::FromIndex (40 bytes)
Animation::Header *Animation::FromIndex(int id) {
    return manager->FromIndex(id);
}

// 0x0022e8c4: Animation::ZNameList::GetId (176 bytes)
int Animation::ZNameList::GetId(const char *name, int none) {
    int index = 0;
    const char *entry = m_Names;
    if (!entry)
        return none;
    while (entry < m_Names + m_Size) {
        if (!strcasecmp(name, entry))
            return index;
        while (*entry)
            entry++;
        entry++;
        index++;
    }
    return none;
}

// 0x0022e974: Animation::Manager::Manager (132 bytes)
Animation::Manager::Manager() {
    manager = this;
    m_AnimNames.m_Names = 0;
    m_PoseNames.m_Names = 0;
    m_PlayUncompressed = false;
    m_Cache = 0;
    m_Animcount = 0;
    m_Headers = 0;
    m_iCrowdAnimCount = 0;
    m_pCrowdHeaders = 0;
    m_Data = 0;
    m_Pos = 0;
    m_OwnsBuffers = 0;
    m_SizeUncompressed = 0;
    m_StateSize = 0;
    m_HumanQuatSize = 0;
    m_QuatSize = 0;
    m_PoseSize = 0;
    ZHumanState::InitStaticData();
}

// 0x0022e9f8: Animation::Manager::LoadDataBlock (660 bytes)
int Animation::Manager::LoadDataBlock(void *data, int size) {
    CHUNKFILE *pChunkFile;
    GetInt32(data, m_Animcount);
    GetInt32(data, m_Pos);
    GetInt32(data, m_BoneNames.m_Size);
    GetInt32(data, m_AnimNames.m_Size);
    GetInt32(data, m_PoseNames.m_Size);
    GetInt32(data, m_BoneNames.m_Count);
    GetInt32(data, m_AnimNames.m_Count);
    GetInt32(data, m_PoseNames.m_Count);
    GetInt32(data, m_SizeUncompressed);
    GetInt32(data, m_StateSize);
    GetInt32(data, m_HumanQuatSize);
    GetInt32(data, m_QuatSize);
    GetInt32(data, m_PoseSize);
#if defined(OPENBLOOD_TARGET_PS2)
    m_Headers = GetArray<Header>(data, m_Animcount);
#else
    const HeaderFileRecord *pFileHeaders = GetArray<HeaderFileRecord>(data, m_Animcount);
    m_Headers = new Header[m_Animcount ? m_Animcount : 1];
    for (int i = 0; i < m_Animcount; i++)
        memcpy(&m_Headers[i], pFileHeaders[i].m_Fields, sizeof(pFileHeaders[i].m_Fields));
#endif
    m_Data = GetArray<unsigned char>(data, m_Pos);
    m_BoneNames.m_Names = GetArray<char>(data, m_BoneNames.m_Size);
    m_AnimNames.m_Names = GetArray<char>(data, m_AnimNames.m_Size);
    m_PoseNames.m_Names = GetArray<char>(data, m_PoseNames.m_Size);
    m_OwnsBuffers = 0;
    if (m_Animcount) {
        m_Headers[0].m_Name = m_AnimNames.m_Names;
        for (int i = 1; i < m_Animcount; i++) {
            char *name = m_Headers[i - 1].m_Name;
            while (*name)
                name++;
            m_Headers[i].m_Name = name + 1;
        }
    }
    pChunkFile = g_pEngineData->m_pPackedAnims;
    if (!pChunkFile) {
        m_pMetaKeyData = 0;
        m_pMetaKeyDataStrings = 0;
    } else {
        m_pMetaKeyData = static_cast<char *>(pChunkFile->FindChild(ANIMCHUNK_META_KEYS)->Data());
        m_pMetaKeyDataStrings = static_cast<char *>(pChunkFile->FindChild(ANIMCHUNK_META_KEY_STRINGS)->Data());
    }
    m_Cache = 0;
    return 0;
}

// 0x0022ec8c: Animation::Header::RefToPtr (40 bytes)
Animation::Header *Animation::Header::RefToPtr(int id) {
    return manager->FromIndex(id - 1);
}

// 0x0022ecb4: Animation::Header::GetRef (36 bytes)
int Animation::Header::GetRef() const {
    return manager->ToIndex(this) + 1;
}

// 0x0022ecd8: Animation::Header::GetGround (552 bytes)
void Animation::Header::GetGround(Manager *manager, float frame, float *q, float *v, bool bMirror) {
    unsigned char *data;
    int16 pBoneIdToPosLookup[60];
    float bone[12];
    if (m_Mask & HEADERMASK_HasUncompressed) {
        int *bids = reinterpret_cast<int *>(manager->m_Data + m_StateOffset);
        int bones = *bids++;
        for (int c = 0; c < bones; c++) {
            if (bids[c] != Ground)
                continue;
            float *qdata = reinterpret_cast<float *>(manager->m_Data + m_QuatOffset);
            int o1 = static_cast<int>(FFloor(frame));
            int o2 = o1 + 1;
            float blend = frame - o1;
            if (o1 == m_Frames - 1) {
                o2 = o1;
                blend = 0.0f;
            }
            float *q1 = qdata + (c * m_Frames + o1) * 7;
            float *q2 = qdata + (c * m_Frames + o2) * 7;
            qpul(q, q1, q2, blend);
            vpul(v, q1 + 4, q2 + 4, blend);
            if (bMirror) {
                q[2] = -q[2];
                q[3] = -q[3];
                v[0] = -v[0];
            }
            return;
        }
        vset4(q, 0.0f, 0.0f, 0.0f, 1.0f);
        vreset(v);
        return;
    }
    if (m_GroundOffset == -1) {
        vset4(q, 0.0f, 0.0f, 0.0f, 1.0f);
        vreset(v);
        return;
    }
    data = manager->m_Data + m_GroundOffset;
    pBoneIdToPosLookup[Ground] = 0;
    StreamPacker::DePackVector(data, m_Frames, frame, pBoneIdToPosLookup, bone, 65535);
    v4copy(q, bone);
    v3copy(v, bone + 9);
    if (bMirror) {
        q[2] = -q[2];
        q[3] = -q[3];
        v[0] = -v[0];
    }
}

// 0x0022ef00: Animation::Header::HasBone (260 bytes)
bool Animation::Header::HasBone(Manager *manager, EBoneID boneId) {
    if (m_Mask & HEADERMASK_HasUncompressed) {
        const int32 *boneIds = reinterpret_cast<const int32 *>(manager->m_Data + m_StateOffset);
        int32 count = *boneIds++;
        for (int32 index = 0; index < count; ++index) {
            if (*boneIds++ == boneId)
                return true;
        }
        return false;
    }
    if (boneId == Ground)
        return m_GroundOffset != -1;
    if (boneId < Ground && (m_Mask & HEADERMASK_HasState))
        return true;
    if (m_QuatOffset == -1)
        return false;
    if (m_Mask & HEADERMASK_HasQuats) {
        int count;
        const uint8 *boneIds = reinterpret_cast<const uint8 *>(StreamPacker::GetVectorIds(manager->m_Data + m_QuatOffset, count));
        for (int index = 0; index < count; ++index) {
            uint16 id = boneIds[1] << 8 | boneIds[0];
            boneIds += 2;
            if (id == boneId)
                return true;
        }
    }
    return false;
}

// 0x0022f004: Animation::Header::DePackQuats (224 bytes)
void Animation::Header::DePackQuats(int16 *pBoneIdToPosLookup, ZBoneQuat *pBones, float frame, Manager *manager) {
    if (!(m_Mask & HEADERMASK_HasQuats))
        return;
    if (m_Mask & HEADERMASK_DiscreteFrames)
        frame = AnimationFloor(frame * m_RealFPS * 0.04f);
    if (frame < 0 || frame > m_Frames - 1)
        return;
    StreamPacker::DePackVector(manager->m_Data + m_QuatOffset, m_Frames, frame, pBoneIdToPosLookup, pBones[0].m_vQuat, 65535);
}

// 0x0022f0e4: Animation::Header::DePackState (532 bytes)
void Animation::Header::DePackState(ZHumanState *state, float frame, Manager *manager, int bailAt) {
    int animNr;
    int block;
    StateCacheEntry *entry;
    if (!(m_Mask & HEADERMASK_HasState))
        return;
    if (m_Mask & HEADERMASK_DiscreteFrames) {
        float sample = frame * m_RealFPS * 0.04f;
        int whole = static_cast<int>(sample);
        sample = sample == whole ? sample : sample < 0 ? whole - 1
                                                       : whole;
        frame = sample;
    }
    if (frame < 0)
        return;
    if (frame > m_Frames - 1)
        return;
    animNr = ToIndex(this);
    block = StreamPacker::GetBlock(m_Frames, frame);
    if (manager->m_Cache) {
        entry = manager->m_Cache->FindEntry(animNr, block);
        if (!entry) {
            entry = manager->m_Cache->AllocEntry(animNr, block);
            if (entry)
                StreamPacker::DePackBlock(manager->m_Data + m_StateOffset, m_Frames, block, &entry->m_Entry);
        }
        if (entry == 0) {
            StreamPacker::DePackVector(manager->m_Data + m_StateOffset, m_Frames, frame, ZHumanState::m_StateId2Pos, &state->m_Quats[0][0], bailAt);
            return;
        }
        StreamPacker::DePackBlockVector(&entry->m_Entry, m_Frames, frame, ZHumanState::m_StateId2Pos, &state->m_Quats[0][0], bailAt);
        return;
    }
    StreamPacker::DePackVector(manager->m_Data + m_StateOffset, m_Frames, frame, ZHumanState::m_StateId2Pos, &state->m_Quats[0][0], bailAt);
}

// 0x0022f2f8: Animation::Header::DePackPose (88 bytes)
void Animation::Header::DePackPose(int16 *pPoseToPosLookup, float *poseBuf, float frame, Manager *manager) {
    if ((m_Mask & HEADERMASK_HasPose) && m_PoseDataOffset != -1)
        StreamPacker::DePackVector(manager->m_Data + m_PoseDataOffset, m_Frames, frame, pPoseToPosLookup, poseBuf, 65535);
}

// 0x0022f350: Animation::Header::DePackUncompressed (416 bytes)
void Animation::Header::DePackUncompressed(BoneIndex *pBoneIdToIndexLookup, ZBoneQuat *pBones, float frame, Manager *manager) {
    const BoneIndex invalidBoneIndex = 0xff;
    int *bids = reinterpret_cast<int *>(manager->m_Data + m_StateOffset);
    int bones = *bids++;
    const QuatPos *qdata = reinterpret_cast<const QuatPos *>(manager->m_Data + m_QuatOffset);
    int c;
    float sample = frame;
    int whole = static_cast<int>(sample);
    if (sample != whole)
        sample = sample < 0 ? whole - 1 : whole;
    int o1 = static_cast<int>(sample);
    int o2 = o1 + 1;
    float blend = frame - o1;
    if (o1 == m_Frames - 1) {
        o2 = o1;
        blend = 0.0f;
    }
    for (c = 0; c < bones; c++) {
        int id = bids[c];
        BoneIndex index = pBoneIdToIndexLookup[id];
        ZBoneQuat *bone = &pBones[index];
        if (id == Ground || index == invalidBoneIndex)
            continue;
        const QuatPos &q1 = qdata[c * m_Frames + o1];
        const QuatPos &q2 = qdata[c * m_Frames + o2];
        qpul(bone->m_vQuat, q1.q, q2.q, blend);
        vpul(bone->m_vPosition, q1.v, q2.v, blend);
    }
}

// 0x0022f4f0: ZHumanState::Reset (396 bytes)
void ZHumanState::Reset() {
    float *pFloat = m_Floats;
    for (int i = 63; i >= 0; i--) {
        *pFloat = 0.0f;
        pFloat++;
    }
    Q4 *pQuat = m_Quats;
    for (int i = 9; i >= 0; i--) {
        (*pQuat)[0] = 0.0f;
        (*pQuat)[1] = 0.0f;
        (*pQuat)[2] = 0.0f;
        (*pQuat)[3] = 1.0f;
        pQuat++;
    }
    m_Floats[1] = 1.0f;
    m_Floats[4] = 0.0f;
    m_Floats[5] = 0.0f;
    m_Floats[16] = -0.2f;
    m_Floats[18] = 0.3f;
    m_Floats[20] = -0.2f;
    m_Floats[22] = -0.3f;
    m_Floats[3] = 30.0f;
    m_Quats[ePelvisQuat][0] = 1.0f / ZSqrt(2.0f);
    m_Quats[ePelvisQuat][1] = 1.0f / ZSqrt(2.0f);
    m_Quats[ePelvisQuat][2] = 0.0f;
    m_Quats[ePelvisQuat][3] = 0.0f;
    m_Quats[eLeftHandQuat][0] = 0.0f;
    m_Quats[eLeftHandQuat][1] = 1.0f;
    m_Quats[eLeftHandQuat][2] = 0.0f;
    m_Quats[eLeftHandQuat][3] = 0.0f;
    m_Quats[eRightHandQuat][0] = 0.0f;
    m_Quats[eRightHandQuat][1] = 1.0f;
    m_Quats[eRightHandQuat][2] = 0.0f;
    m_Quats[eRightHandQuat][3] = 0.0f;
    m_Quats[eLeftFootQuat][0] = 1.0f / ZSqrt(2.0f);
    m_Quats[eLeftFootQuat][1] = -1.0f / ZSqrt(2.0f);
    m_Quats[eLeftFootQuat][2] = 0.0f;
    m_Quats[eLeftFootQuat][3] = 0.0f;
    m_Quats[eRightFootQuat][0] = 1.0f / ZSqrt(2.0f);
    m_Quats[eRightFootQuat][1] = -1.0f / ZSqrt(2.0f);
    m_Quats[eRightFootQuat][2] = 0.0f;
    m_Quats[eRightFootQuat][3] = 0.0f;
}

// 0x0022f67c: ZHumanState::BoneIds (340 bytes)
int ZHumanState::BoneIds(int statenr, uint16 *ids) {
    using namespace Animation;
    switch (statenr) {
    case eTorsoState:
        ids[0] = Pelvis;
        return 1;
    case eSpineState:
        ids[0] = Spine0;
        ids[1] = Spine1;
        ids[2] = Spine2;
        return 3;
    case eHeadState:
        ids[0] = Head;
        ids[1] = Neck;
        return 2;
    case eLeftLeg:
        ids[0] = LULeg;
        ids[1] = LLLeg;
        ids[2] = LAnkle;
        ids[3] = LToe;
        return 4;
    case eRightLeg:
        ids[0] = RULeg;
        ids[1] = RLLeg;
        ids[2] = RAnkle;
        ids[3] = RToe;
        return 4;
    case eLeftArm:
        ids[0] = LClavicle;
        ids[1] = LUArm;
        ids[2] = LLArm;
        ids[3] = LHand;
        return 4;
    case eRightArm:
        ids[0] = RClavicle;
        ids[1] = RUArm;
        ids[2] = RLArm;
        ids[3] = RHand;
        return 4;
    case ::eLeftHand:
        for (BoneID id = LFinger10; id <= LThumb2; id++)
            *ids++ = id;
        return 15;
    case ::eRightHand:
        for (BoneID id = RFinger10; id <= RThumb2; id++)
            *ids++ = id;
        return 15;
    default:
        return 0;
    }
}

// 0x0022f7d0: ZHumanState::SetCompressionRatio (552 bytes)
void ZHumanState::SetCompressionRatio(float scale) {
    if (firstRun) {
        firstRun = 0;
        InitStaticData();
    }
    scale = 1.0f / scale;
    float channelPrec = scale * 0.005f;
    for (int iChannel = 0; iChannel < 64; iChannel++) {
        m_DataInfo[iChannel + 10].Set(eAngle, channelPrec);
        m_StateId2Pos[iChannel + 10] = iChannel + 40;
    }
    for (int iQuat = 0; iQuat < 10; iQuat++) {
        m_DataInfo[iQuat].Set(eQuat, 10.0f);
        m_StateId2Pos[iQuat] = iQuat * 4;
    }
    m_DataInfo[0].Set(eQuat, 14.0f);
    m_DataInfo[7].Set(eQuat, 14.0f);
    m_DataInfo[9].Set(eQuat, 14.0f);
    m_DataInfo[10].Set(eGenericFloat, scale * 0.0005f);
    m_DataInfo[11].Set(eGenericFloat, scale * 0.0005f);
    m_DataInfo[12].Set(eGenericFloat, scale * 0.0005f);
    m_DataInfo[13].Set(eGenericFloat, scale * 0.0005f);
    m_DataInfo[14].Set(eGenericFloat, scale * 0.0005f);
    m_DataInfo[15].Set(eGenericFloat, scale * 0.0005f);
    m_DataInfo[16].Set(eGenericFloat, scale * 0.05f);
    m_DataInfo[17].Set(eGenericFloat, scale * 0.05f);
    m_DataInfo[18].Set(eGenericFloat, scale * 0.05f);
    m_DataInfo[21].Set(eGenericFloat, scale * 0.05f);
    m_DataInfo[22].Set(eGenericFloat, scale * 0.05f);
    m_DataInfo[23].Set(eGenericFloat, scale * 0.05f);
    m_DataInfo[26].Set(eGenericFloat, scale * 0.0001f);
    m_DataInfo[27].Set(eGenericFloat, scale * 0.0001f);
    m_DataInfo[28].Set(eGenericFloat, scale * 0.0001f);
    m_DataInfo[30].Set(eGenericFloat, scale * 0.0001f);
    m_DataInfo[31].Set(eGenericFloat, scale * 0.0001f);
    m_DataInfo[32].Set(eGenericFloat, scale * 0.0001f);
}

// 0x0022f9f8: ZHumanState::InitStaticData (1180 bytes)
void ZHumanState::InitStaticData() {
    m_StateName[eTorsoState] = "Torso";
    m_StateName[eSpineState] = "Spine";
    m_StateName[eHeadState] = "Head";
    m_StateName[eLeftLeg] = "Left Leg";
    m_StateName[eRightLeg] = "Right Leg";
    m_StateName[eLeftArm] = "Left Arm";
    m_StateName[eRightArm] = "Right Arm";
    m_StateName[eLeftHand] = "Left Hand";
    m_StateName[eRightHand] = "Right Hand";
    for (int i = 0; i < 64; i++)
        m_Names[i] = "";
    m_Names[0] = "Pelvis x";
    m_Names[1] = "Pelvis y";
    m_Names[2] = "Pelvis z";
    m_Names[6] = "Left Foot x";
    m_Names[7] = "Left Foot y";
    m_Names[8] = "Left Foot z";
    m_Names[9] = "Left Leg Turn";
    m_Names[10] = "Left Toe";
    m_Names[16] = "Left Hand x";
    m_Names[17] = "Left Hand y";
    m_Names[18] = "Left Hand z";
    m_Names[19] = "Left Arm Turn";
    m_Names[11] = "Right Foot x";
    m_Names[12] = "Right Foot y";
    m_Names[13] = "Right Foot z";
    m_Names[14] = "Right Leg Turn";
    m_Names[15] = "Right Toe";
    m_Names[20] = "Right Hand x";
    m_Names[21] = "Right Hand y";
    m_Names[22] = "Right Hand z";
    m_Names[23] = "Right Arm Turn";
    m_Names[24] = "Left F00";
    m_Names[25] = "Left F01";
    m_Names[26] = "Left F02";
    m_Names[27] = "Left F0C";
    m_Names[28] = "Left F10";
    m_Names[29] = "Left F11";
    m_Names[30] = "Left F12";
    m_Names[31] = "Left F1C";
    m_Names[32] = "Left F20";
    m_Names[33] = "Left F21";
    m_Names[34] = "Left F22";
    m_Names[35] = "Left F2C";
    m_Names[36] = "Left F30";
    m_Names[37] = "Left F31";
    m_Names[38] = "Left F32";
    m_Names[39] = "Left F3C";
    m_Names[40] = "Left F40";
    m_Names[41] = "Left F41";
    m_Names[42] = "Left F42";
    m_Names[43] = "Left F4C";
    m_Names[44] = "Right F00";
    m_Names[45] = "Right F01";
    m_Names[46] = "Right F02";
    m_Names[47] = "Right F0C";
    m_Names[48] = "Right F10";
    m_Names[49] = "Right F11";
    m_Names[50] = "Right F12";
    m_Names[51] = "Right F1C";
    m_Names[52] = "Right F20";
    m_Names[53] = "Right F21";
    m_Names[54] = "Right F22";
    m_Names[55] = "Right F2C";
    m_Names[56] = "Right F30";
    m_Names[57] = "Right F31";
    m_Names[58] = "Right F32";
    m_Names[59] = "Right F3C";
    m_Names[60] = "Right F40";
    m_Names[61] = "Right F41";
    m_Names[62] = "Right F42";
    m_Names[63] = "Right F4C";
    m_FloatCount[eTorsoState] = 3;
    m_FloatCount[eSpineState] = 3;
    m_FloatCount[eHeadState] = 0;
    m_FloatCount[eLeftLeg] = 5;
    m_FloatCount[eRightLeg] = 5;
    m_FloatCount[eLeftArm] = 4;
    m_FloatCount[eRightArm] = 4;
    m_FloatCount[eLeftHand] = 20;
    m_FloatCount[eRightHand] = 20;
    memset(m_QuatCount, 0, sizeof(m_QuatCount));
    m_FloatStart[eTorsoState] = 0;
    m_QuatCount[eTorsoState] = 1;
    m_QuatCount[eSpineState] = 1;
    m_QuatCount[eHeadState] = 2;
    m_QuatCount[eLeftArm] = 2;
    m_QuatCount[eLeftLeg] = 1;
    m_QuatCount[eRightArm] = 2;
    m_QuatCount[eRightLeg] = 1;
    m_QuatStart[eTorsoState] = 0;
    for (int i = 1; i < eStates; i++) {
        m_FloatStart[i] = m_FloatStart[i - 1] + m_FloatCount[i - 1];
        m_QuatStart[i] = m_QuatStart[i - 1] + m_QuatCount[i - 1];
    }
    SetCompressionRatio(1.0f);
}

// 0x0022fe94: ZHumanState::Blend (1028 bytes)
void ZHumanState::Blend(int statemask, ZHumanState *newstate, Animation::ZStateBlending *curblend,
    Animation::ZStateBlending *newblend, float deltat) {
    float *float_source = newstate->m_Floats;
    float *float_dest = m_Floats;
    Q4 *quat_source = newstate->m_Quats;
    Q4 *quat_dest = m_Quats;
    int iState;
    int c;
    for (iState = 0; iState < eStates; iState++) {
        int iChannels = m_FloatCount[iState];
        int iQuats = m_QuatCount[iState];
        if (!((statemask >> iState) & 1)) {
            float_source += iChannels;
            float_dest += iChannels;
            quat_source += iQuats;
            quat_dest += iQuats;
            continue;
        }
        if (curblend[iState].m_MagicNumber != newblend[iState].m_MagicNumber) {
            if (curblend[iState].m_MagicNumber != -1)
                curblend[iState].m_BlendTime = newblend[iState].m_BlendTime;
            else
                curblend[iState].m_BlendTime = 0.0f;
        }
        curblend[iState].m_MagicNumber = newblend[iState].m_MagicNumber;
        float startBlendTime = curblend[iState].m_BlendTime;
        curblend[iState].m_BlendTime = startBlendTime - deltat * 25.0f;
        if (curblend[iState].m_BlendTime < 0.0f)
            curblend[iState].m_BlendTime = 0.0f;
        if (!g_AnimNoBlend && 0.0f < curblend[iState].m_BlendTime && newblend[iState].m_MagicNumber != -1 && 0.0f < newblend[iState].m_BlendTime) {
            float b2 = (startBlendTime - curblend[iState].m_BlendTime) / startBlendTime;
            float b1 = 1.0f - b2;
            if (iState == eLeftArm || iState == eRightArm) {
                float *r = float_dest;
                float l_dest = vlen(float_dest);
                float l_source = vlen(float_source);
                float armlength = l_dest * b1 + l_source * b2;
                for (c = 2; c >= 0; c--) {
                    float_dest[0] = float_dest[0] * b1 + float_source[0] * b2;
                    float_dest++;
                    float_source++;
                }
                vsetlen(r, armlength);
                iChannels -= 3;
            }
            for (c = 0; c < iChannels; c++) {
                int iFloat = float_dest - m_Floats;
                if (m_DataInfo[10 + iFloat].m_Type == eAngle) {
                    if (ZAbs(float_source[0] - float_dest[0]) > 3.1415927f) {
                        float s1 = float_dest[0];
                        float s2 = *float_source++;
                        float a;
                        if (s1 < 0.0f)
                            s1 += 6.2831855f;
                        else
                            s2 += 6.2831855f;
                        a = s1 * b1 + s2 * b2;
                        if (a > 3.1415927f)
                            a -= 6.2831855f;
                        float_dest[0] = a;
                        float_dest++;
                        continue;
                    }
                }
                float_dest[0] = float_dest[0] * b1 + float_source[0] * b2;
                float_dest++;
                float_source++;
            }
            for (c = 0; c < iQuats; c++) {
                Q4 tmp;
                v4copy(tmp, *quat_dest);
                qpul(*quat_dest, tmp, *quat_source, b2);
                qnorm(*quat_dest);
                quat_source++;
                quat_dest++;
            }
        } else {
            for (c = 0; c < iChannels; c++) {
                float_dest[0] = float_source[0];
                float_dest++;
                float_source++;
            }
            for (c = 0; c < iQuats; c++) {
                v4copy(*quat_dest, *quat_source);
                qnorm(*quat_dest);
                quat_source++;
                quat_dest++;
            }
        }
    }
}

// 0x00230298: ZHumanState::Blend (708 bytes)
void ZHumanState::Blend(ZHumanState *newstate, float blend, int statemask) {
    float b2 = 1.0f - blend;
    float *float_source = newstate->m_Floats;
    float *float_dest = m_Floats;
    Q4 *quat_source = newstate->m_Quats;
    Q4 *quat_dest = m_Quats;
    int iState;
    int c;
    for (iState = 0; iState < eStates; iState++) {
        int iChannels = m_FloatCount[iState];
        int iQuats = m_QuatCount[iState];
        if (!((statemask >> iState) & 1)) {
            float_source += iChannels;
            float_dest += iChannels;
            quat_source += iQuats;
            quat_dest += iQuats;
            continue;
        }
        if (iState == eLeftArm || iState == eRightArm) {
            float *r = float_dest;
            float l_dest = vlen(float_dest);
            float l_source = vlen(float_source);
            float armlength = l_dest * blend + l_source * b2;
            for (c = 2; c >= 0; c--) {
                float_dest[0] = float_dest[0] * blend + float_source[0] * b2;
                float_dest++;
                float_source++;
            }
            vsetlen(r, armlength);
            iChannels -= 3;
        }
        for (c = 0; c < iChannels; c++) {
            int iFloat = float_dest - m_Floats;
            if (m_DataInfo[10 + iFloat].m_Type == eAngle) {
                if (ZAbs(float_source[0] - float_dest[0]) > 3.1415927f) {
                    float s1 = float_dest[0];
                    float s2 = *float_source++;
                    float a;
                    if (s1 < 0.0f)
                        s1 += 6.2831855f;
                    else
                        s2 += 6.2831855f;
                    a = s1 * blend + s2 * b2;
                    if (a > 3.1415927f)
                        a -= 6.2831855f;
                    float_dest[0] = a;
                    float_dest++;
                    continue;
                }
            }
            float_dest[0] = float_dest[0] * blend + float_source[0] * b2;
            float_dest++;
            float_source++;
        }
        for (c = 0; c < iQuats; c++) {
            Q4 tmp;
            v4copy(tmp, *quat_dest);
            qpul(*quat_dest, tmp, *quat_source, b2);
            quat_dest++;
            quat_source++;
        }
    }
}

static inline void swapFloats(float &a, float &b) {
    float t = a;
    a = b;
    b = t;
}

static inline void swapFloatsNegated(float &a, float &b) {
    float t = a;
    a = -b;
    b = -t;
}

// 0x0023055c: ZHumanState::Mirror (888 bytes)
int ZHumanState::Mirror(int statemask) {
    if (statemask & eTorsoMask) {
        m_Floats[0] = -m_Floats[0];
        m_Quats[ePelvisQuat][0] = -m_Quats[ePelvisQuat][0];
        m_Quats[ePelvisQuat][3] = -m_Quats[ePelvisQuat][3];
        V3 axis = { 0.0f, 0.0f, 1.0f };
        Q4 q;
        Q4 qtmp;
        qrotaxis(q, axis, 3.1415927f);
        v4copy(qtmp, m_Quats[ePelvisQuat]);
        qmul(m_Quats[ePelvisQuat], qtmp, q);
    }
    if (statemask & eSpineMask) {
        m_Floats[4] = -m_Floats[4];
        m_Quats[eSpineQuat][0] = -m_Quats[eSpineQuat][0];
        m_Quats[eSpineQuat][2] = -m_Quats[eSpineQuat][2];
    }
    if (statemask & eHeadMask) {
        m_Quats[eNeckQuat][0] = -m_Quats[eNeckQuat][0];
        m_Quats[eNeckQuat][2] = -m_Quats[eNeckQuat][2];
        m_Quats[eHeadQuat][0] = -m_Quats[eHeadQuat][0];
        m_Quats[eHeadQuat][2] = -m_Quats[eHeadQuat][2];
    }
    if (statemask & (eLeftLegMask | eRightLegMask)) {
        swapFloatsNegated(m_Floats[6], m_Floats[11]);
        swapFloats(m_Floats[7], m_Floats[12]);
        swapFloats(m_Floats[8], m_Floats[13]);
        swapFloatsNegated(m_Floats[9], m_Floats[14]);
        swapFloats(m_Floats[10], m_Floats[15]);
        swapFloats(m_Quats[eLeftFootQuat][0], m_Quats[eRightFootQuat][0]);
        swapFloats(m_Quats[eLeftFootQuat][1], m_Quats[eRightFootQuat][1]);
        swapFloats(m_Quats[eLeftFootQuat][2], m_Quats[eRightFootQuat][2]);
        swapFloats(m_Quats[eLeftFootQuat][3], m_Quats[eRightFootQuat][3]);
        m_Quats[eLeftFootQuat][1] = -m_Quats[eLeftFootQuat][1];
        m_Quats[eLeftFootQuat][3] = -m_Quats[eLeftFootQuat][3];
        m_Quats[eRightFootQuat][1] = -m_Quats[eRightFootQuat][1];
        m_Quats[eRightFootQuat][3] = -m_Quats[eRightFootQuat][3];
    }
    if (statemask & (eLeftArmMask | eRightArmMask)) {
        swapFloats(m_Floats[16], m_Floats[20]);
        swapFloats(m_Floats[17], m_Floats[21]);
        swapFloatsNegated(m_Floats[18], m_Floats[22]);
        swapFloats(m_Floats[19], m_Floats[23]);
        swapFloats(m_Quats[eLeftClavicleQuat][0], m_Quats[eRightClavicleQuat][0]);
        swapFloats(m_Quats[eLeftClavicleQuat][1], m_Quats[eRightClavicleQuat][1]);
        swapFloats(m_Quats[eLeftClavicleQuat][2], m_Quats[eRightClavicleQuat][2]);
        swapFloats(m_Quats[eLeftClavicleQuat][3], m_Quats[eRightClavicleQuat][3]);
        m_Quats[eLeftClavicleQuat][1] = -m_Quats[eLeftClavicleQuat][1];
        m_Quats[eLeftClavicleQuat][3] = -m_Quats[eLeftClavicleQuat][3];
        m_Quats[eRightClavicleQuat][1] = -m_Quats[eRightClavicleQuat][1];
        m_Quats[eRightClavicleQuat][3] = -m_Quats[eRightClavicleQuat][3];
        swapFloats(m_Quats[eLeftHandQuat][0], m_Quats[eRightHandQuat][0]);
        swapFloats(m_Quats[eLeftHandQuat][1], m_Quats[eRightHandQuat][1]);
        swapFloats(m_Quats[eLeftHandQuat][2], m_Quats[eRightHandQuat][2]);
        swapFloats(m_Quats[eLeftHandQuat][3], m_Quats[eRightHandQuat][3]);
        m_Quats[eLeftHandQuat][1] = -m_Quats[eLeftHandQuat][1];
        m_Quats[eLeftHandQuat][3] = -m_Quats[eLeftHandQuat][3];
        m_Quats[eRightHandQuat][1] = -m_Quats[eRightHandQuat][1];
        m_Quats[eRightHandQuat][3] = -m_Quats[eRightHandQuat][3];
    }
    if (statemask & (eLeftHandMask | eRightHandMask)) {
        for (int c = 0; c < 20; c++) {
            if (c & 1)
                swapFloats(m_Floats[24 + c], m_Floats[44 + c]);
            else
                swapFloatsNegated(m_Floats[24 + c], m_Floats[44 + c]);
        }
    }
    int mask = statemask & ~(eLeftLegMask | eRightLegMask | eLeftArmMask | eRightArmMask | eLeftHandMask | eRightHandMask);
    mask |= (statemask & eLeftLegMask) ? eRightLegMask : 0;
    mask |= (statemask & eRightLegMask) ? eLeftLegMask : 0;
    mask |= (statemask & eLeftArmMask) ? eRightArmMask : 0;
    mask |= (statemask & eRightArmMask) ? eLeftArmMask : 0;
    mask |= (statemask & eLeftHandMask) ? eRightHandMask : 0;
    mask |= (statemask & eRightHandMask) ? eLeftHandMask : 0;
    return mask;
}

// 0x002308d4: Animation::Model::Model (280 bytes)
Animation::Model::Model() {
    m_LastFullBody.m_Id = -1;
    m_LastUpperBody.m_Id = -1;
    m_Banking[0] = 0.0f;
    m_Banking[1] = 0.0f;
    m_Animated = false;
    m_Valid = false;
    m_BlendBones = 0;
    m_BoneIdToIndexLookup = 0;
    m_PoseWeights = 0;
    m_PoseIdToPosLookup = 0;
    m_BlendAnim.header = 0;
    m_LastAnim.header = 0;
    m_StateStore = 0;
    m_BoneIdToPosLookup = 0;
    m_State = 0;
    m_StateBlending = 0;
}

// 0x002309ec: Animation::Model::DynamicSize (192 bytes)
int Animation::Model::DynamicSize(ZLNKOBJ *pLnkObj, uint32 poseIdx, uint32 id2IndexIdx, uint32 index2IdIdx, uint32 id2PosIdx, uint32 parentIdx, bool stateModel, int boneCount) {
    int size = 0;
    m_Poses.m_PoseIdx = poseIdx;
    m_BoneIndexToIdLookup = static_cast<BoneID *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(index2IdIdx)));
    if (m_Poses.m_PoseIdx && m_Poses.poseCount())
        size = m_Poses.poseCount() * sizeof(float);
    if (m_BoneIndexToIdLookup && stateModel) {
        size += 64 + sizeof(ZHumanState);
        size += 64 + sizeof(ZStateBlending) * eStates;
    }
    size += sizeof(ZBlendBone) * boneCount + 2 * sizeof(ZBlendBone);
    return size;
}

// 0x00230aac: Animation::Model::Init (2036 bytes)
void Animation::Model::Init(ZLNKOBJ *pLnkObj, ::ZBone *pBones, uint32 poseIdx, uint32 id2IndexIdx, uint32 index2IdIdx, uint32 id2PosIdx, uint32 parentIdx, bool stateModel, char *buffer, int boneCount) {
    uint32 lPrim = pLnkObj->m_pBaseGeom->GetPrimHandle();
    char *blendbuffer;
    int c;

    m_Valid = true;
    m_AimDir[0] = -2.0f;
    m_PelvisPlacement.m_Quat[1] = 0.0f;
    m_PelvisPlacement.m_Quat[2] = 0.0f;
    m_PelvisPlacement.m_Quat[3] = 1.0f;
    m_PelvisPlacement.m_Quat[0] = -2.0f;
    m_PelvisPlacement.m_Pos[0] = -2.0f;
    m_PelvisPlacementWeight = 0.0f;
    m_Poses.m_PoseIdx = poseIdx;
    m_Bones = pBones;
    m_AngelPose = reinterpret_cast<ZAngelBone *>(const_cast<float *>(g_pRenderDll->m_pPrimControl->GetLocalPrimBonesQuats(lPrim)));
    m_BoneIdToIndexLookup = static_cast<BoneIndex *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(id2IndexIdx)));
    m_BoneIndexToIdLookup = static_cast<BoneID *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(index2IdIdx)));
    m_BoneCount = boneCount;
    m_Parent = static_cast<BoneIndex *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(parentIdx)));
    m_BoneIdToPosLookup = static_cast<int16 *>(const_cast<void *>(g_pRenderDll->m_pPrimControl->GetPrimData(id2PosIdx)));

    m_State = 0;
    blendbuffer = buffer;
    if (reinterpret_cast<uintptr>(blendbuffer) & 0x3f)
        blendbuffer = blendbuffer - (reinterpret_cast<uintptr>(blendbuffer) & 0x3f) + 64;
    m_BlendBones = reinterpret_cast<ZBlendBone *>(blendbuffer);
    buffer = buffer + m_BoneCount * sizeof(ZBlendBone) + 2 * sizeof(ZBlendBone);
    for (c = 0; c < m_BoneCount; c++) {
        v3copy(m_BlendBones[c].m_Pos, m_AngelPose[c].m_Pos);
        v4copy(m_BlendBones[c].m_Quat, m_AngelPose[c].m_Quat);
        m_BlendBones[c].m_MagicNr = -1;
        m_BlendBones[c].m_lBlend = 0;
    }

    if (m_Poses.m_PoseIdx && m_Poses.poseCount()) {
        m_PoseWeights = reinterpret_cast<float *>(buffer);
        buffer += m_Poses.poseCount() * sizeof(float);
        memset(m_PoseWeights, 0, m_Poses.poseCount() * sizeof(float));
    } else {
        m_PoseWeights = 0;
    }

    if (m_BoneIndexToIdLookup) {
        if (stateModel) {
            {
                char *buf = buffer;
                if (reinterpret_cast<uintptr>(buf) & 0x3f)
                    buf = buf - (reinterpret_cast<uintptr>(buf) & 0x3f) + 64;
                m_State = znew_placement<ZHumanState>(buf);
            }
            buffer += 0x220;
            m_StateBlending = reinterpret_cast<ZStateBlending *>(buffer);
            buffer += sizeof(ZStateBlending) * eStates;
            for (c = 0; c < eStates; c++)
                m_StateBlending[c].m_MagicNumber = -1;

            m_ScaleInfo.m_ArmScale = vlen(m_AngelPose[m_BoneIdToIndexLookup[LClavicle]].m_Pos);
            m_ScaleInfo.m_ArmScale += vlen(m_AngelPose[m_BoneIdToIndexLookup[LUArm]].m_Pos);
            m_ScaleInfo.m_ArmScale += vlen(m_AngelPose[m_BoneIdToIndexLookup[LLArm]].m_Pos);
            m_ScaleInfo.m_ArmScale += vlen(m_AngelPose[m_BoneIdToIndexLookup[LHand]].m_Pos);
            m_ScaleInfo.m_ArmScale += vlen(m_AngelPose[m_BoneIdToIndexLookup[RClavicle]].m_Pos);
            m_ScaleInfo.m_ArmScale += vlen(m_AngelPose[m_BoneIdToIndexLookup[RUArm]].m_Pos);
            m_ScaleInfo.m_ArmScale += vlen(m_AngelPose[m_BoneIdToIndexLookup[RLArm]].m_Pos);
            m_ScaleInfo.m_ArmScale += vlen(m_AngelPose[m_BoneIdToIndexLookup[RHand]].m_Pos);
            m_ScaleInfo.m_ArmScale *= 0.5f;
            m_ScaleInfo.m_HipScale = vlen(m_AngelPose[m_BoneIdToIndexLookup[LLLeg]].m_Pos);
            m_ScaleInfo.m_HipScale += vlen(m_AngelPose[m_BoneIdToIndexLookup[LAnkle]].m_Pos);
            m_ScaleInfo.m_HipScale += vlen(m_AngelPose[m_BoneIdToIndexLookup[RLLeg]].m_Pos);
            m_ScaleInfo.m_HipScale += vlen(m_AngelPose[m_BoneIdToIndexLookup[RAnkle]].m_Pos);
            m_ScaleInfo.m_HipScale *= 0.5f;

            int c;
            for (c = 0; c < 4; c++) {
                if (m_ActiveAnims[c].mode & ePlayMode) {
                    if (m_ActiveAnims[c].mode & eFullBody)
                        break;
                }
            }
            if (c != 4)
                return;

            int bailAt = 0x4a;
            if (m_BoneCount < 0x1e)
                bailAt = 0x22;
            if (m_LastFullBody.m_Id != -1) {
                Header *anim = FromIndex(m_LastFullBody.m_Id);
                anim->DePackState(m_State, anim->m_Frames - 1, manager, bailAt);
                if (m_LastFullBody.m_Mirrored)
                    m_State->Mirror(anim->m_States);
            }
            if (m_LastUpperBody.m_Id != -1) {
                Header *anim = FromIndex(m_LastUpperBody.m_Id);
                anim->DePackState(m_State, anim->m_Frames - 1, manager, bailAt);
                if (m_LastUpperBody.m_Mirrored)
                    m_State->Mirror(anim->m_States);
            }
        } else {
            int c;
            m_State = 0;
            m_StateBlending = 0;
            m_Animated = true;

            for (c = 0; c < 4; c++) {
                if (m_ActiveAnims[c].mode & ePlayMode) {
                    if (m_ActiveAnims[c].mode & eFullBody)
                        break;
                }
            }
            if (c != 4)
                return;

            m_Animated = false;
            if (m_LastFullBody.m_Id != -1) {
                Header *anim = FromIndex(m_LastFullBody.m_Id);
                mreset(m_Bones->_Mat);
                vreset(m_Bones[0]._Pos);
                for (c = 1; c < m_BoneCount; c++) {
                    ZBoneQuat *bonequat = reinterpret_cast<ZBoneQuat *>(&m_Bones[c]);
                    v3copy(bonequat->m_vPosition, m_AngelPose[c].m_Pos);
                    v4copy(bonequat->m_vQuat, m_AngelPose[c].m_Quat);
                }
                anim->DePackQuats(m_BoneIdToPosLookup, reinterpret_cast<ZBoneQuat *>(m_Bones), anim->m_Frames - 1, manager);
                unsigned char *data = manager->m_Data + anim->m_QuatOffset;
                int size;
                int ci;
                uint16 *ids = StreamPacker::GetVectorIds(data, size);
                if (size > 0) {
                    for (ci = size; ci != 0; ci--) {
                        const uint8 *pId = reinterpret_cast<const uint8 *>(ids);
                        int id = pId[1] << 8 | pId[0];
                        ids++;
                        int idx = m_BoneIdToIndexLookup[id];
                        if (idx != eBoneIndexNA && idx < boneCount) {
                            ZBoneQuat *bonequat = reinterpret_cast<ZBoneQuat *>(&m_Bones[idx]);
                            v4copy(m_BlendBones[idx].m_Quat, bonequat->m_vQuat);
                            v3copy(m_BlendBones[idx].m_Pos, bonequat->m_vPosition);
                        }
                    }
                }
                ModelSpaceBones();
            }
        }
    } else {
        m_State = 0;
        m_StateBlending = 0;
    }
}

// 0x002312a0: Animation::Model::PostAnim (76 bytes)
void Animation::Model::PostAnim(float deltat) {
    for (int i = 0; i < 4; i++) {
        int32 mode = m_ActiveAnims[i].mode;
        int32 playMode = mode & ePlayMode;
        if (!(mode & eDisablePostAnim) && playMode == eFrame)
            m_ActiveAnims[i].mode = mode ^ eFrame;
    }
}

// 0x002312ec: Animation::Model::DepackOrder (248 bytes)
int Animation::Model::DepackOrder(uint8 *order) {
    int c;
    int prio[4];
    int count = 0;
    for (c = 0; c < 4; c++) {
        if (m_ActiveAnims[c].mode & ePlayMode) {
            order[count] = c;
            prio[count] = (m_ActiveAnims[c].mode & eFullBody) ? 0 : 4;
            prio[count] += m_ActiveAnims[c].mode & ePriority;
            count++;
            if (m_ActiveAnims[c].mode & eDualFrame)
                c++;
        }
    }
    int rem = count;
    bool done;
    do {
        done = true;
        rem--;
        for (int i = 0; i < rem; i++) {
            if (prio[i] > prio[i + 1]) {
                int t = prio[i];
                prio[i] = prio[i + 1];
                prio[i + 1] = t;
                t = order[i];
                order[i] = order[i + 1];
                order[i + 1] = t;
                done = false;
            }
        }
    } while (!done);
    return count;
}

// 0x002313e4: Animation::Model::PrepareAnim (44 bytes)
void Animation::Model::PrepareAnim() {
    m_OrderSize = DepackOrder(m_DepackOrder);
}

// 0x00231410: Animation::Model::GetAimFrames (504 bytes)
void Animation::Model::GetAimFrames(float &fCircle1Prc, float &fCircle2Prc, float &fBlendPrc, float fAngleHorz, float fAngleVert) {
    if (fAngleHorz < 0.0f)
        fAngleHorz = 0.0f;
    else
        fAngleHorz = ZMIN(fAngleHorz, 6.2831854820251465f);
    if (fAngleVert < 0.0f)
        fAngleVert = 0.0f;
    else
        fAngleVert = ZMIN(fAngleVert, 3.1415927410125732f);
    fAngleHorz *= 10.18591594696045f;
    fCircle1Prc = fAngleHorz;
    fCircle2Prc = fAngleHorz;
    if (fAngleVert <= 0.785398006439209f) {
        fAngleVert = ZMAX(fAngleVert, 0.2617993652820587f);
        fCircle1Prc += 130.0f;
        fCircle2Prc += 195.0f;
        fBlendPrc = (fAngleVert - 0.2617993652820587f) * 1.9098594188690186f;
    } else if (fAngleVert <= 1.570796012878418f) {
        fCircle2Prc = fAngleHorz + 130.0f;
        fBlendPrc = (fAngleVert - 0.785398006439209f) * 1.2732397317886353f;
    } else if (fAngleVert <= 2.356194019317627f) {
        fCircle2Prc = fAngleHorz + 65.0f;
        fBlendPrc = 1.0f - (fAngleVert - 1.570796012878418f) * 1.2732397317886353f;
    } else {
        fAngleVert = ZMIN(fAngleVert, 2.8797929286956787f);
        fCircle1Prc += 65.0f;
        fCircle2Prc += 260.0f;
        fBlendPrc = 1.0f - (fAngleVert - 2.356194019317627f) * 1.9098594188690186f;
    }
    if (fBlendPrc < 0.0f)
        fBlendPrc = 0.0f;
    else if (fBlendPrc > 1.0f)
        fBlendPrc = 1.0f;
}

// 0x00231608: Animation::Model::PoseRotationAndTranslation (424 bytes)
void Animation::Model::PoseRotationAndTranslation() {
    int32 *index2offset = m_Poses.indexToOffsetLookup();
    float *weight = m_PoseWeights;
    float *lastweight = weight + m_Poses.poseCount();
    ZPoseBone *posebase = m_Poses.poseData();
    for (; weight != lastweight; weight++, index2offset++) {
        if (*weight == 0.0f)
            continue;
        ZPrefetch(weight + 16);
        int offset = index2offset[0];
        int size = index2offset[1] - offset;
        ZPoseBone *poseBone = posebase + offset;
        ZPoseBone *poseEnd = poseBone + size;
        float blend = *weight + *weight;
        for (; poseBone < poseEnd; poseBone++) {
            int index = poseBone->m_BoneIndex;
            if (index < m_BoneCount) {
                vaddscalar(m_Bones[index]._Pos, poseBone->m_Pos, blend);
                ZPrefetch(poseBone->m_Quat + 32);
                Q4 rotation;
                float angle = poseBone->m_Quat[3];
                if (angle != 0.0f) {
                    angle *= blend;
                    float axisX, axisY, axisZ;
                    float afResult[4];
                    CosSin2_Asm(afResult, angle, angle);
                    axisX = poseBone->m_Quat[0] * afResult[1];
                    axisY = poseBone->m_Quat[1] * afResult[1];
                    axisZ = poseBone->m_Quat[2] * afResult[1];
                    rotation[0] = axisX;
                    rotation[1] = axisY;
                    rotation[2] = axisZ;
                    rotation[3] = afResult[0];
                    qmul(m_Bones[index]._Mat, m_Bones[index]._Mat, rotation);
                }
            }
        }
    }
}

namespace Animation {
static inline int GetSequenceNumber(const ActiveAnimation &anim) {
    if ((anim.mode & ePlayMode) == eFrame) {
        int animnr = ToIndex(anim.header) & 0x7fff;
        if ((anim.mode >> 8) & 1)
            animnr |= 0x8000;
        return animnr;
    }
    return anim.sequenceId << 16;
}
}

// 0x002317b0: Animation::Model::AnimateState (3652 bytes)
void Animation::Model::AnimateState(Manager *manager, float deltat) {
    if (manager->m_PlayUncompressed)
        return;
    int c;
    int blendmask = 0;
    if (!m_State)
        return;
    ZHumanState *ikstate = reinterpret_cast<ZHumanState *>(SPR_ANIM_STATE);
    ZStateBlending *blendinfo = reinterpret_cast<ZStateBlending *>(SPR_ANIM_STATE_BLENDING);
    ZCopyQuadWords(ikstate, m_State, sizeof(ZHumanState));
    float frame;
    bool aiming = false;
    int oc;
    m_FaceAnimated = false;
    ZHumanState blendstate;
    int bailAt = 0x4a;
    if (m_BoneCount < 50)
        bailAt = 0x22;
    for (oc = 0; oc < m_OrderSize; oc++) {
        c = m_DepackOrder[oc];
        if (!(m_ActiveAnims[c].mode & ePlayMode))
            continue;
        m_Animated = true;
        Header *ikanim = m_ActiveAnims[c].header;
        frame = m_ActiveAnims[c].frame;
        if (!ikanim || !(ikanim->m_Mask & HEADERMASK_HasState))
            continue;
        if (m_ActiveAnims[c].mode & (eLeftHandTarget | eRightHandTarget | eLeftAnkleTarget | eRightAnkleTarget)) {
            if (m_ActiveAnims[c].mode & eLeftHandTarget)
                m_Targets[eLeftHand].m_Weight = m_ActiveAnims[c].frame < 1.0f ? m_ActiveAnims[c].frame : 1.0f;
            if (m_ActiveAnims[c].mode & eRightHandTarget)
                m_Targets[eRightHand].m_Weight = m_ActiveAnims[c].frame < 1.0f ? m_ActiveAnims[c].frame : 1.0f;
            if (m_ActiveAnims[c].mode & eLeftAnkleTarget)
                m_Targets[eLeftAnkle].m_Weight = m_ActiveAnims[c].frame < 1.0f ? m_ActiveAnims[c].frame : 1.0f;
            if (m_ActiveAnims[c].mode & eRightAnkleTarget)
                m_Targets[eRightAnkle].m_Weight = m_ActiveAnims[c].frame < 1.0f ? m_ActiveAnims[c].frame : 1.0f;
        }
        if (m_ActiveAnims[c].mode & eAimTarget) {
            V1 fAngleHorz;
            V1 fAngleVert;
            float aimu;
            float aimv;
            float length;
            V3 v0;
            V3 target;
            aiming = true;
            int groundIndex = m_BoneIdToIndexLookup[Ground];
            blendmask |= ikanim->m_States;
            Q4 basePelvis;
            vset4(basePelvis, 0.0f, 0.0f, 0.0f, 1.0f);
            if (m_Targets[eAim].m_Aim.m_Mode == eAim1st) {
                aimu = 3.1415927f;
                aimv = 1.5707964f;
                if (ikanim->m_Frames > 50) {
                    float fCircle1Prc;
                    float fCircle2Prc;
                    float fBlendPrc;
                    GetAimFrames(fCircle1Prc, fCircle2Prc, fBlendPrc, aimu, aimv);
                    ikanim->DePackState(ikstate, fCircle1Prc, manager, bailAt);
                    ikanim->DePackState(reinterpret_cast<ZHumanState *>(SPR_ANIM_STATE_SECOND), fCircle2Prc, manager, bailAt);
                    ikstate->Blend(reinterpret_cast<ZHumanState *>(SPR_ANIM_STATE_SECOND), fBlendPrc, ikanim->m_States);
                } else
                    ikanim->DePackState(ikstate, m_ActiveAnims[c].frame, manager, bailAt);
            } else {
                M33 pelvismat;
                V3 pelvispos;
                vsub(target, m_Targets[eAim].m_Pos, m_Bones[groundIndex]._Pos);
                vmtmul(target, m_Bones[groundIndex]._Mat);
                if (ikanim->m_Mask & HEADERMASK_UpperBody) {
                    Q4 pelvisQuat;
                    if (blendmask & eTorsoMask) {
                        blendmask &= ~eTorsoMask;
                        m_State->Blend(eTorsoMask, ikstate, m_StateBlending, blendinfo, deltat);
                    }
                    v4copy(pelvisQuat, m_State->m_Quats[ePelvisQuat]);
                    V3 pelvisUp = { 0.0f, 1.0f, 0.0f };
                    qneg(pelvisQuat);
                    qtran(pelvisUp, pelvisQuat, pelvisUp);
                    qneg(pelvisQuat);
                    if (g_AimBasePelvis)
                        minTransformQuat(basePelvis, pelvisUp);
                    {
                        Q4 qt;
                        v4copy(qt, pelvisQuat);
                        qmul(pelvisQuat, qt, basePelvis);
                    }
                    quattomat(pelvismat, pelvisQuat);
                    v3copy(pelvispos, m_State->m_Floats);
                    vscalar(pelvispos, m_ScaleInfo.m_HipScale);
                    V3 v1;
                    if (m_AimDir[0] != -2.0f) {
                        v1[0] = -m_AimDir[0];
                        v1[1] = -m_AimDir[1];
                        v1[2] = -m_AimDir[2];
                        vmtmul(v1, m_Bones[groundIndex]._Mat);
                        vmtmul(v1, pelvismat);
                        length = 1.0f;
                    } else {
                        vsub(v0, target, pelvispos);
                        v0[1] -= 60.0f;
                        vmtmul(v0, pelvismat);
                        length = vnorm(v1, v0);
                    }
                    aimu = GetAngle(-v1[2], -v1[1]);
                    aimv = safe_acos(v1[0]);
                } else {
                    zmath::vset(v0, -target[2], -target[0], target[1] - 180.0f);
                    length = vnorm(v0);
                    aimu = GetAngle(-v0[0], v0[1]);
                    aimv = safe_acos(v0[2]);
                }
                if (m_Targets[eAim].m_Weight == 0.0f) {
                    m_Targets[eAim].m_Aim.m_Blend[0] = aimu;
                    m_Targets[eAim].m_Aim.m_Blend[1] = aimv;
                    m_Targets[eAim].m_Aim.m_Blend[2] = length;
                } else {
                    float bf = deltat * 400.0f;
                    PullToValue(m_Targets[eAim].m_Aim.m_Blend[0], aimu, bf);
                    PullToValue(m_Targets[eAim].m_Aim.m_Blend[1], aimv, bf);
                    PullToValue(m_Targets[eAim].m_Aim.m_Blend[2], length, deltat * 5000.1f);
                    aimu = m_Targets[eAim].m_Aim.m_Blend[0];
                    aimv = m_Targets[eAim].m_Aim.m_Blend[1];
                }
                m_Targets[eAim].m_Weight = 1.0f;
                fAngleVert = aimv + m_Targets[eAim].m_Aim.m_RecoilVert;
                fAngleHorz = aimu + m_Targets[eAim].m_Aim.m_RecoilHorz;
                fAngleVert = fclamp(fAngleVert, 0.0f, 3.1415927f);
                fAngleHorz = fclamp(fAngleHorz, 0.0f, 6.2831855f);
                if (g_UseNewAim) {
                    Q4 qt;
                    Q4 qt0;
                    Q4 qt1;
                    Q4 orgSpine;
                    Q4 qr;
                    length = fclamp(fAngleVert, 0.62831855f, 2.8274333f);
                    if (fAngleHorz < 1.5707964f || fAngleHorz > 4.712389f)
                        continue;
                    if (ikanim->m_Frames > 50) {
                        float fCircle1Prc;
                        float fCircle2Prc;
                        float fBlendPrc;
                        GetAimFrames(fCircle1Prc, fCircle2Prc, fBlendPrc, 3.1415927f, 1.5707964f);
                        ikanim->DePackState(ikstate, fCircle1Prc, manager, bailAt);
                        ikanim->DePackState(reinterpret_cast<ZHumanState *>(SPR_ANIM_STATE_SECOND), fCircle2Prc, manager, bailAt);
                        ikstate->Blend(reinterpret_cast<ZHumanState *>(SPR_ANIM_STATE_SECOND), fBlendPrc, ikanim->m_States);
                    } else
                        ikanim->DePackState(ikstate, m_ActiveAnims[c].frame, manager, bailAt);
                    float v0 = (length - 1.5707964f) * (1.0f - g_AimIkFac);
                    float v1 = (length - 1.5707964f) * g_AimIkFac;
                    AimSinCos(qr, fAngleHorz - 3.1415927f);
                    qt0[0] = -qr[1];
                    qt0[1] = 0.0f;
                    qt0[2] = 0.0f;
                    qt0[3] = qr[0];
                    AimSinCos(qr, v0);
                    qt1[0] = 0.0f;
                    qt1[1] = -qr[1];
                    qt1[2] = 0.0f;
                    qt1[3] = qr[0];
                    qmul(qt, qt0, qt1);
                    v4copy(orgSpine, ikstate->m_Quats[eSpineQuat]);
                    qmul(ikstate->m_Quats[eSpineQuat], qt, orgSpine);
                    v4copy(qr, ikstate->m_Quats[eSpineQuat]);
                    qmul(ikstate->m_Quats[eSpineQuat], basePelvis, qr);
                    AimSinCos(qr, v1);
                    qt1[0] = 0.0f;
                    qt1[1] = -qr[1];
                    qt1[2] = 0.0f;
                    qt1[3] = qr[0];
                    V3 cen = { 0.2f, -0.2f, 0.05f };
                    qneg(qr, orgSpine);
                    qmul(qr, qt1);
                    qmul(qr, orgSpine);
                    int cor[2];
                    static const int armBase[2] = { 16, 20 };
                    cor[0] = !(m_ActiveAnims[c].mode & eAimNoLeftArmCor) && (ikanim->m_States & (1 << eLeftArm));
                    cor[1] = !(m_ActiveAnims[c].mode & eAimNoRightArmCor) && (ikanim->m_States & (1 << eRightArm));
                    for (int arm = 0; arm < 2; arm++) {
                        if (cor[arm]) {
                            float *armState = &ikstate->m_Floats[armBase[arm]];
                            V3 rightarm;
                            rightarm[0] = armState[0];
                            rightarm[1] = armState[2];
                            rightarm[2] = armState[1];
                            vsub(rightarm, cen);
                            qtran(rightarm, qr, rightarm);
                            vadd(rightarm, cen);
                            armState[0] = rightarm[0];
                            armState[1] = rightarm[2];
                            armState[2] = rightarm[1];
                            ikstate->m_Floats[armBase[arm] + 3] -= v1 * g_AimArmFac;
                        }
                    }
                } else {
                    float fCircle1Prc;
                    float fCircle2Prc;
                    float fBlendPrc;
                    float fFrameScale = 1.0f;
                    GetAimFrames(fCircle1Prc, fCircle2Prc, fBlendPrc, fAngleHorz, fAngleVert);
                    fCircle1Prc *= fFrameScale;
                    fCircle2Prc *= fFrameScale;
                    ikanim->DePackState(ikstate, fCircle1Prc, manager, bailAt);
                    ikanim->DePackState(reinterpret_cast<ZHumanState *>(SPR_ANIM_STATE_SECOND), fCircle2Prc, manager, bailAt);
                    ikstate->Blend(reinterpret_cast<ZHumanState *>(SPR_ANIM_STATE_SECOND), fBlendPrc, ikanim->m_States);
                }
            }
            int animnr = GetSequenceNumber(m_ActiveAnims[c]);
            for (int statenr = 0; statenr < eStates; statenr++) {
                if ((ikanim->m_States >> statenr) & 1) {
                    blendinfo[statenr].m_MagicNumber = animnr;
                    blendinfo[statenr].m_BlendTime = m_ActiveAnims[c].blend;
                }
            }
        } else {
            int states;
            float blendin;
            ikanim->DePackState(ikstate, frame, manager, bailAt);
            if (bailAt != 0x22 && ikanim->m_PoseDataOffset != -1 && m_Poses.m_PoseIdx) {
                m_FaceAnimated = true;
                ikanim->DePackPose(m_Poses.idToPosLookup(), m_PoseWeights, frame, manager);
            }
            states = ikanim->m_States;
            if (m_ActiveAnims[c].mode & eMirror)
                states = ikstate->Mirror(states);
            blendmask |= states;
            blendin = m_ActiveAnims[c].blend;
            uint32 seqNumber = GetSequenceNumber(m_ActiveAnims[c]);
            for (int statenr = 0; statenr < eStates; statenr++) {
                if ((states >> statenr) & 1) {
                    blendinfo[statenr].m_MagicNumber = seqNumber;
                    blendinfo[statenr].m_BlendTime = blendin;
                }
            }
        }
        if (m_ActiveAnims[c].mode & eDualFrame) {
            ikanim->DePackState(ikstate, frame, manager, bailAt);
            ikanim = m_ActiveAnims[c + 1].header;
            frame = m_ActiveAnims[c + 1].frame;
            ikanim->DePackState(reinterpret_cast<ZHumanState *>(SPR_ANIM_STATE_SECOND), frame, manager, bailAt);
            ikstate->Blend(reinterpret_cast<ZHumanState *>(SPR_ANIM_STATE_SECOND), 1.0f - m_ActiveAnims[c + 1].blend, ikanim->m_States);
            blendmask |= ikanim->m_States;
            for (int statenr = 0; statenr < eStates; statenr++) {
                if ((ikanim->m_States >> statenr) & 1)
                    blendinfo[statenr].m_MagicNumber += ToIndex(ikanim) * 4999;
            }
        }
    }
    if (!aiming)
        m_Targets[eAim].m_Weight = 0.0f;
    m_State->Blend(blendmask, ikstate, m_StateBlending, blendinfo, deltat);
}

// 0x002325f4: ProjectionOnPerpPlane (268 bytes)
void ProjectionOnPerpPlane(float *vres, float *Vector_ProjectionOf, float *Vector_OnPlanePerpTo, bool bFlip) {
    V3 perpendicular;
    V3 cross;
    vcross(perpendicular, Vector_OnPlanePerpTo, Vector_ProjectionOf);
    if (vlen2(perpendicular) < 1.4901161193847656e-8f) {
        int axis = 0;
        if (Vector_OnPlanePerpTo[0] > Vector_OnPlanePerpTo[1])
            axis = 1;
        if (Vector_OnPlanePerpTo[2] < Vector_OnPlanePerpTo[axis])
            axis = 2;
        perpendicular[0] = 0;
        perpendicular[1] = 0;
        perpendicular[2] = 0;
        perpendicular[axis] = 1;
        vcross(cross, perpendicular, Vector_OnPlanePerpTo);
        vcross(perpendicular, Vector_OnPlanePerpTo, cross);
        vnorm(perpendicular);
    }
    vcross(vres, perpendicular, Vector_OnPlanePerpTo);
    Animation_vnorm(vres, bFlip);
}

// 0x00232700: GetTargetPosition (344 bytes)
void GetTargetPosition(float *vTarget, const ZBone *pBones, const ZBoneConstraintLookAt *pBoneConstraintLookAt) {
    vsetzero(vTarget);
    float total_lookat_target_weight = 0.0f;
    for (int i = 0; i != pBoneConstraintLookAt->m_lNrTargets; i++) {
        float targetWt = pBoneConstraintLookAt->m_lBoneTargetsWeights[i];
        V3 lookat_target_position;
        total_lookat_target_weight += targetWt;
        Animation_vmmul(lookat_target_position, pBoneConstraintLookAt->m_TargetPos[i], pBones[pBoneConstraintLookAt->m_TargetParentIdx[i]]._Mat);
        vadd(lookat_target_position, pBones[pBoneConstraintLookAt->m_TargetParentIdx[i]]._Pos);
        vaddscalar(vTarget, lookat_target_position, targetWt);
    }
    if (total_lookat_target_weight >= 0.0f)
        vscalar(vTarget, 1.0f / total_lookat_target_weight);
}

// 0x00232858: CalculateLookAtMatrix (1196 bytes)
void CalculateLookAtMatrix(float *m0, const ZBone *pBones, const ZBoneConstraintLookAt *pBoneConstraintLookAt) {
    V3 source_pos;
    V3 target_pos;
    V3 source_target_unit_vector;
    V3 source_to_upnode_vector;
    float *xdir = m0 + 6;
    float *ydir = m0 + 3;
    V3 upPos;
    uint32 lUpAxis;
    uint32 lLookAtAxis;
    int upnodeControl;
    V3 upDir;

    vcpy(source_pos, pBones[pBoneConstraintLookAt->m_lBoneIndex]._Pos);
    GetTargetPosition(target_pos, pBones, pBoneConstraintLookAt);
    vsub(source_target_unit_vector, target_pos, source_pos);
    vnorm(source_target_unit_vector);
    if (pBoneConstraintLookAt->m_lLookAtFlip)
        Animation_vneg(source_target_unit_vector);
    Animation_vmmul(upPos, pBoneConstraintLookAt->m_UpPos, pBones[pBoneConstraintLookAt->m_UpNodeParentIdx]._Mat);
    vadd(upPos, pBones[pBoneConstraintLookAt->m_UpNodeParentIdx]._Pos);
    lUpAxis = pBoneConstraintLookAt->m_lUpBoneAlignmentAxis;
    vsub(source_to_upnode_vector, upPos, source_pos);
    if (vIsZero(source_to_upnode_vector))
        zmath::vset(source_to_upnode_vector, 1.0f, 0.0f, 0.0f);
    vnorm(source_to_upnode_vector);
    upnodeControl = pBoneConstraintLookAt->m_UpnodeControl;
    lLookAtAxis = pBoneConstraintLookAt->m_lLookAtAxis;
    if (upnodeControl)
        Animation_vmmul(upDir, pBoneConstraintLookAt->m_UpPos, pBones[pBoneConstraintLookAt->m_UpNodeParentIdx]._Mat);
    switch (lLookAtAxis) {
    case 0:
        vcpy(m0, source_target_unit_vector);
        if (lUpAxis == 6) {
            if (upnodeControl == 1)
                ProjectionOnPerpPlane(xdir, upDir, m0, false);
            else
                ProjectionOnPerpPlane(xdir, source_to_upnode_vector, m0, pBoneConstraintLookAt->m_lUpFlip);
            Animation_vneg(m0);
            vcross(ydir, m0, xdir);
            vnorm(ydir);
        } else if (lUpAxis == 3) {
            if (upnodeControl == 1)
                ProjectionOnPerpPlane(ydir, upDir, m0, false);
            else
                ProjectionOnPerpPlane(ydir, source_to_upnode_vector, m0, pBoneConstraintLookAt->m_lUpFlip);
            vcross(xdir, ydir, m0);
            vnorm(xdir);
            Animation_vneg(m0);
            Animation_vneg(xdir);
        }
        break;
    case 3:
        vcpy(ydir, source_target_unit_vector);
        if (lUpAxis == 6) {
            if (upnodeControl == 1)
                ProjectionOnPerpPlane(xdir, upDir, ydir, false);
            else
                ProjectionOnPerpPlane(xdir, source_to_upnode_vector, ydir, pBoneConstraintLookAt->m_lUpFlip);
            vcross(m0, xdir, ydir);
            vnorm(m0);
        } else if (lUpAxis == 0) {
            if (upnodeControl == 1)
                ProjectionOnPerpPlane(m0, upDir, ydir, true);
            else
                ProjectionOnPerpPlane(m0, source_to_upnode_vector, ydir, !pBoneConstraintLookAt->m_lUpFlip);
            vcross(xdir, ydir, m0);
            vnorm(xdir);
        }
        break;
    case 6:
        vcpy(xdir, source_target_unit_vector);
        if (lUpAxis == 3) {
            if (upnodeControl == 1)
                ProjectionOnPerpPlane(ydir, upDir, xdir, false);
            else
                ProjectionOnPerpPlane(ydir, source_to_upnode_vector, xdir, pBoneConstraintLookAt->m_lUpFlip);
            vcross(m0, xdir, ydir);
            vnorm(m0);
        } else if (lUpAxis == 0) {
            if (upnodeControl == 1)
                ProjectionOnPerpPlane(m0, upDir, xdir, true);
            else
                ProjectionOnPerpPlane(m0, source_to_upnode_vector, xdir, !pBoneConstraintLookAt->m_lUpFlip);
            vcross(ydir, m0, xdir);
            vnorm(ydir);
        }
        break;
    }
    vswap(m0, ydir);
    Animation_vneg(ydir);
}

// 0x00232d04: PositionJointQuat (692 bytes)
void PositionJointQuat(ZBoneQuat *bone1, ZBoneQuat *bone2, float angle, float *joint0, float *length,
    float *sqrlength) {
    const float l0inv = 1.0f / length[0];
    Q4 bend1;

    if (length[1] + length[2] < length[0]) {
        vset4(bend1, 0.0f, 0.0f, 0.0f, 1.0f);
        vset4(bone2->m_vQuat, 0.0f, 0.0f, 0.0f, 1.0f);
    } else {
        float lmax = length[2] < length[1] ? length[1] : length[2];
        if (length[0] > lmax)
            lmax = length[0];
        if (length[0] + length[1] + length[2] < lmax + lmax) {
            vset4(bend1, 0.0f, 0.0f, 0.0f, 1.0f);
            bone2->m_vQuat[0] = 0.0f;
            bone2->m_vQuat[1] = 1.0f;
            bone2->m_vQuat[2] = 0.0f;
            bone2->m_vQuat[3] = 0.0f;
        } else {
            float s = (sqrlength[0] + sqrlength[1] - sqrlength[2]) * l0inv * 0.5f;
            float ssqr = s * s;
            float ysqr = sqrlength[1] - ssqr;
            if (ysqr < 0.0f) {
                vset4(bend1, 0.0f, 0.0f, 0.0f, 1.0f);
                bone2->m_vQuat[0] = 0.0f;
                bone2->m_vQuat[1] = 1.0f;
                bone2->m_vQuat[2] = 0.0f;
                bone2->m_vQuat[3] = 0.0f;
            } else {
                float y = ZSqrt(ysqr) * 0.70710677f;
                float s2 = length[0] - s;
                float y2 = -y;
                float l1inv = 1.0f / length[1];
                float l2inv = 1.0f / length[2];
                float s1 = s * l1inv;
                float y1 = y * l1inv;
                s2 *= l2inv;
                y2 *= l2inv;
                s1 = ZSqrt(s1 + 1.0f);
                s2 = ZSqrt(s2 + 1.0f);
                Q4 tmp;
                bend1[1] = y1 / s1;
                bend1[3] = s1 * 0.70710677f;
                tmp[1] = y2 / s2;
                tmp[3] = s2 * 0.70710677f;
                bone2->m_vQuat[0] = 0.0f;
                bone2->m_vQuat[1] = tmp[3] * bend1[1] - tmp[1] * bend1[3];
                bone2->m_vQuat[2] = 0.0f;
                bone2->m_vQuat[3] = tmp[3] * bend1[3] + tmp[1] * bend1[1];
            }
        }
    }

    Q4 mint;
    Q4 gtrans;
    Q4 qtmp;
    float s = ZSqrt(joint0[0] * l0inv + 1.0f);
    float t = l0inv * 0.5f / (s * 0.70710677f);
    mint[1] = -t * joint0[2];
    mint[2] = t * joint0[1];
    mint[3] = s * 0.70710677f;
    float v = angle * 0.5f;
    CosSin2_Asm(qtmp, v, v);
    gtrans[0] = qtmp[1] * bend1[3];
    gtrans[1] = -qtmp[0] * bend1[1];
    gtrans[2] = -qtmp[1] * bend1[1];
    gtrans[3] = qtmp[0] * bend1[3];
    bone1->m_vQuat[0] = mint[3] * gtrans[0] + mint[1] * gtrans[2] - mint[2] * gtrans[1];
    bone1->m_vQuat[1] = mint[3] * gtrans[1] + mint[1] * gtrans[3] + mint[2] * gtrans[0];
    bone1->m_vQuat[2] = mint[3] * gtrans[2] - mint[1] * gtrans[0] + mint[2] * gtrans[3];
    bone1->m_vQuat[3] = mint[3] * gtrans[3] - mint[1] * gtrans[1] - mint[2] * gtrans[2];
}

// 0x00232fb8: GetQuatFromAngles021 (172 bytes)
void GetQuatFromAngles021(const float *angles, float *qt) {
    float c1, s1, c2, s2, c3, s3;
    CosSin3(angles[2] * -0.5f, angles[1] * -0.5f, angles[0] * -0.5f, c1, s1, c2, s2, c3, s3);
    float c1c2 = c1 * c2;
    float s1s2 = s1 * s2;
    qt[0] = c1c2 * s3 + s1s2 * c3;
    qt[1] = c1 * s2 * c3 - s1 * c2 * s3;
    qt[2] = s1 * c2 * c3 + c1 * s2 * s3;
    qt[3] = c1c2 * c3 - s1s2 * s3;
}

// 0x00233064: Animation::Model::BlendOutPoseWeights (168 bytes)
void Animation::Model::BlendOutPoseWeights() {
    float *weight = m_PoseWeights;
    float *lastweight = weight + m_Poses.poseCount();
    float fac = g_pSysInterface->DeltaFrameTime * 5.0f;
    for (; weight != lastweight; weight++) {
        if (*weight == 0.0f)
            continue;
        if (*weight > 0.0f) {
            *weight -= fac;
            if (*weight < 0.0f)
                *weight = 0.0f;
        } else if (*weight < 0.0f) {
            float zero = 0.0f;
            *weight = ZMIN(zero, *weight + fac);
        }
    }
}

// 0x0023310c: Animation::Model::StateFit (4852 bytes)
void Animation::Model::StateFit(ZAngelBone *spine) {
    ZBone *bones2;
    ZAngelBone *pose;
    BoneIndex *boneIdToIndex;
    ScaleInfo *scaleinfo;
    IKTarget *iktargets;
    float *stateptr;
    int groundIndex;
    int iPelvisIdx;
    int spine0Idx;
    int spine1Idx;
    int spine2Idx;
    Q4 spinequat;
    V3 spinepos;

    if (!m_State)
        return;
    ZHumanState *state = m_State;
    bones2 = m_Bones;
    pose = m_AngelPose;
    boneIdToIndex = m_BoneIdToIndexLookup;
    scaleinfo = &m_ScaleInfo;
    iktargets = m_Targets;
    stateptr = state->m_Floats;
    groundIndex = boneIdToIndex[Ground];
    iPelvisIdx = boneIdToIndex[Pelvis];
    spine0Idx = boneIdToIndex[Spine0];
    spine1Idx = boneIdToIndex[Spine1];
    spine2Idx = boneIdToIndex[Spine2];
    if (spine2Idx == eBoneIndexNA)
        return;

    ZBoneQuat *bonequat = reinterpret_cast<ZBoneQuat *>(bones2);
    v4copy(bonequat[iPelvisIdx].m_vQuat, state->m_Quats[ePelvisQuat]);
    vscalar(bonequat[iPelvisIdx].m_vPosition, stateptr, scaleinfo->m_HipScale);
    stateptr += 3;

    if (0.0f < m_PelvisPlacementWeight) {
        qneg(bonequat[iPelvisIdx].m_vQuat);
        if (m_PelvisPlacement.m_Quat[0] != -2.0f) {
            Q4 q;
            qmul(q, bonequat[iPelvisIdx].m_vQuat, m_PelvisPlacement.m_Quat);
            qpul(bonequat[spine2Idx].m_vQuat, state->m_Quats[eSpineQuat], q, m_PelvisPlacementWeight);
        } else {
            v4copy(bonequat[spine2Idx].m_vQuat, state->m_Quats[eSpineQuat]);
        }
        if (m_PelvisPlacement.m_Pos[0] != -2.0f) {
            V3 p;
            vsub(p, m_PelvisPlacement.m_Pos, bonequat[iPelvisIdx].m_vPosition);
            qtran(p, bonequat[iPelvisIdx].m_vQuat, p);
            vpul(bonequat[spine2Idx].m_vPosition, stateptr, p, m_PelvisPlacementWeight);
        } else {
            v3copy(bonequat[spine2Idx].m_vPosition, stateptr);
        }
        qneg(bonequat[iPelvisIdx].m_vQuat);
    } else {
        v4copy(bonequat[spine2Idx].m_vQuat, state->m_Quats[eSpineQuat]);
        v3copy(bonequat[spine2Idx].m_vPosition, stateptr);
    }

    {
        V3 d1;
        V3 p1;
        float spinelenght0 = vlen(pose[spine0Idx].m_Pos);
        float spinelenght1 = vlen(pose[spine1Idx].m_Pos);
        float spinelenght2 = vlen(pose[spine2Idx].m_Pos);
        float spinelenght = spinelenght0 + spinelenght1 + spinelenght2;
        float t0 = spinelenght0 / spinelenght;
        float t1 = (spinelenght0 + spinelenght1) / spinelenght;
        v3copy(p1, bonequat[spine2Idx].m_vPosition);
        zmath::vset(d1, spinelenght, 0.0f, 0.0f);
        qtran(d1, bonequat[spine2Idx].m_vQuat, d1);
        vscalar(d1, 0.3f);
        vaddscalar(bonequat[spine0Idx].m_vPosition, p1, d1, t0 - 1.0f);
        bonequat[spine0Idx].m_vPosition[0] += spinelenght * (1.0f - t0) * 0.3f;
        vscalar(bonequat[spine0Idx].m_vPosition, t0);
        vaddscalar(bonequat[spine1Idx].m_vPosition, p1, d1, t1 - 1.0f);
        bonequat[spine1Idx].m_vPosition[0] += spinelenght * (1.0f - t1) * 0.3f;
        vscalar(bonequat[spine1Idx].m_vPosition, t1);
        v3copy(bonequat[spine2Idx].m_vPosition, p1);
    }

    {
        Q4 quat;
        float v0;
        float v1;
        v4copy(quat, bonequat[spine2Idx].m_vQuat);
        {
            float f;
            quat[3] = fast_acos(quat[3]);
            f = fast_sin(quat[3]);
            if (f != 0.0f)
                vscalar(quat, 1.0f / f);
        }
        v3copy(bonequat[spine0Idx].m_vQuat, quat);
        v3copy(bonequat[spine1Idx].m_vQuat, quat);
        v0 = quat[3] / 3.0f;
        v1 = quat[3] / 1.5f;
        float c0, s0, c1, s1;
        CosSin2(v0, v1, c0, s0, c1, s1);
        vscalar(bonequat[spine0Idx].m_vQuat, s0);
        vscalar(bonequat[spine1Idx].m_vQuat, s1);
        bonequat[spine0Idx].m_vQuat[3] = c0;
        bonequat[spine1Idx].m_vQuat[3] = c1;
    }

    qtran(spinepos, bonequat[iPelvisIdx].m_vQuat, bonequat[spine2Idx].m_vPosition);
    vadd(spinepos, bonequat[iPelvisIdx].m_vPosition);
    qmul(spinequat, bonequat[iPelvisIdx].m_vQuat, bonequat[spine2Idx].m_vQuat);
    v4copy(spine->m_Quat, spinequat);
    v3copy(spine->m_Pos, spinepos);

    {
        Q4 spinebase;
        vsub(bonequat[spine2Idx].m_vPosition, bonequat[spine1Idx].m_vPosition);
        vsub(bonequat[spine1Idx].m_vPosition, bonequat[spine0Idx].m_vPosition);
        qneg(spinebase, bonequat[spine0Idx].m_vQuat);
        qtran(bonequat[spine1Idx].m_vPosition, spinebase, bonequat[spine1Idx].m_vPosition);
        qneg(spinebase, bonequat[spine1Idx].m_vQuat);
        qtran(bonequat[spine2Idx].m_vPosition, spinebase, bonequat[spine2Idx].m_vPosition);
    }
    {
        Q4 tmp;
        qneg(tmp, bonequat[spine1Idx].m_vQuat);
        qmul(bonequat[spine2Idx].m_vQuat, tmp);
        qneg(tmp, bonequat[spine0Idx].m_vQuat);
        qmul(bonequat[spine1Idx].m_vQuat, tmp);
    }
    stateptr += 3;

    v4copy(bonequat[boneIdToIndex[Neck]].m_vQuat, state->m_Quats[eNeckQuat]);
    v4copy(bonequat[boneIdToIndex[Head]].m_vQuat, state->m_Quats[eHeadQuat]);

    {
        int leg;
        int baseid;
        for (leg = 0, baseid = 0; leg < 2; leg++) {
            int iULegIdx = boneIdToIndex[baseid + LULeg];
            int iLLegIdx = boneIdToIndex[baseid + LLLeg];
            int iAnkleIdx = boneIdToIndex[baseid + LAnkle];
            int iToeIdx = boneIdToIndex[baseid + LToe];
            V3 ulpos;
            V3 ankle;
            V3 joint0;
            V3 sqrlength;
            V3 length;
            Q4 qbase;
            Q4 rot;
            Q4 qtmp;
            qtran(ulpos, bonequat[iPelvisIdx].m_vQuat, bonequat[iULegIdx].m_vPosition);
            vadd(ulpos, bonequat[iPelvisIdx].m_vPosition);
            zmath::vset(ankle, stateptr[0], stateptr[2], stateptr[1]);
            vsub(joint0, ankle, ulpos);
            sqrlength[0] = vlen2(joint0);
            sqrlength[1] = vlen2(bonequat[iLLegIdx].m_vPosition);
            sqrlength[2] = vlen2(bonequat[iAnkleIdx].m_vPosition);
            length[0] = ZSqrt(sqrlength[0]);
            length[1] = ZSqrt(sqrlength[1]);
            length[2] = ZSqrt(sqrlength[2]);
            rot[0] = 0.0f;
            rot[1] = 0.0f;
            rot[2] = 1.0f;
            rot[3] = 0.0f;
            qmul(qbase, bonequat[iPelvisIdx].m_vQuat, rot);
            qneg(qbase);
            qtran(joint0, qbase, joint0);
            PositionJointQuat(&bonequat[iULegIdx], &bonequat[iLLegIdx], stateptr[3], joint0, length, sqrlength);
            v4copy(qtmp, bonequat[iULegIdx].m_vQuat);
            qmul(bonequat[iULegIdx].m_vQuat, rot, qtmp);
            {
                float v;
                float c, s;
                v4copy(bonequat[iAnkleIdx].m_vQuat, state->m_Quats[eLeftFootQuat + leg]);
                v = stateptr[4] * -0.5f - 0.7853982f;
                CosSin(v, c, s);
                bonequat[iToeIdx].m_vQuat[0] = 0.0f;
                bonequat[iToeIdx].m_vQuat[1] = s;
                bonequat[iToeIdx].m_vQuat[2] = 0.0f;
                bonequat[iToeIdx].m_vQuat[3] = c;
            }
            stateptr += 5;
            baseid += 4;
        }
    }

    {
        int arm;
        static const int clavicleId[2] = { LClavicle, RClavicle };
        static const int handId[2] = { LHand, RHand };
        static const int uarmId[2] = { LUArm, RUArm };
        static const int larmId[2] = { LLArm, RLArm };
        Q4 rightHandAbs;
        stateptr += 4;
        for (arm = 1; arm >= 0; arm--) {
            int iClavicleIdx = boneIdToIndex[clavicleId[arm]];
            int iHandIdx = boneIdToIndex[handId[arm]];
            int iUArmIdx = boneIdToIndex[uarmId[arm]];
            int iLArmIdx = boneIdToIndex[larmId[arm]];
            V3 hand;
            Q4 clavicleQuat;
            V3 claviclePos;
            int targetid;
            zmath::vset(hand, stateptr[0], stateptr[2], stateptr[1]);
            vscalar(hand, 100.0f);
            qtran(hand, spinequat, hand);
            vadd(hand, spinepos);
            v4copy(clavicleQuat, state->m_Quats[eLeftClavicleQuat + arm * 2]);
            qtran(claviclePos, spinequat, bonequat[iClavicleIdx].m_vPosition);
            vadd(claviclePos, spinepos);
            targetid = arm + eLeftHand;
            if (iktargets && 0.0f < iktargets[targetid].m_Weight && groundIndex != eBoneIndexNA) {
                V3 target;
                V3 hd;
                Q4 q;
                Q4 qtmp;
                static Q4 neutraldir[2] = {
                    { 0.5265172f, 0.8501638f, 0.00063424103f, -0.00086112146f },
                    { -0.5265172f, 0.8501638f, 0.00063424103f, 0.00086112146f }
                };
                vsub(target, iktargets[targetid].m_Pos, m_Bones[groundIndex]._Pos);
                vmtmul(target, bones2[groundIndex]._Mat);
                vscalar(hand, 1.0f - iktargets[targetid].m_Weight);
                vaddscalar(hand, target, iktargets[targetid].m_Weight);
                vsub(hd, hand, claviclePos);
                v4copy(q, spinequat);
                qmul(q, neutraldir[arm]);
                qneg(q);
                qtran(hd, q, hd);
                if (arm == 0) {
                    if (hd[1] < 0.0f)
                        hd[1] = 0.0f;
                } else {
                    if (0.0f < hd[1])
                        hd[1] = 0.0f;
                }
                vnorm(hd);
                minTransformQuat(q, hd);
                v4copy(qtmp, clavicleQuat);
                qpul(clavicleQuat, qtmp, q, iktargets[targetid].m_Weight * 0.5f);
                qnorm(clavicleQuat);
            }
            V3 length;
            V3 sqrlength;
            V3 joint0;
            V3 uarmpos;
            qmul(bonequat[iClavicleIdx].m_vQuat, pose[iClavicleIdx].m_Quat, clavicleQuat);
            qmul(clavicleQuat, spinequat, bonequat[iClavicleIdx].m_vQuat);
            qtran(uarmpos, clavicleQuat, pose[iUArmIdx].m_Pos);
            vadd(uarmpos, claviclePos);
            sqrlength[0] = vdist2(uarmpos, hand);
            sqrlength[1] = vlen2(pose[iLArmIdx].m_Pos);
            sqrlength[2] = vlen2(pose[iHandIdx].m_Pos);
            length[0] = ZSqrt(sqrlength[0]);
            length[1] = ZSqrt(sqrlength[1]);
            length[2] = ZSqrt(sqrlength[2]);
            vsub(joint0, hand, uarmpos);
            {
                float v = stateptr[3] + 1.5707964f;
                if (arm == 1)
                    v = -v;
                if (v < -3.1415927f)
                    v += 6.2831855f;
                else if (3.1415927f < v)
                    v -= 6.2831855f;
                qneg(clavicleQuat);
                qtran(joint0, clavicleQuat, joint0);
                qneg(clavicleQuat);
                PositionJointQuat(&bonequat[iUArmIdx], &bonequat[iLArmIdx], v, joint0, length, sqrlength);
            }
            v4copy(bonequat[iHandIdx].m_vQuat, state->m_Quats[eLeftHandQuat + arm * 2]);
            {
                int iTwist0Idx = boneIdToIndex[arm == 0 ? LForeTwist0 : RForeTwist0];
                int iTwist1Idx = boneIdToIndex[arm == 0 ? LForeTwist1 : RForeTwist1];
                Q4 base;
                Q4 tmp;
                Q4 base2;
                Q4 hand;
                base[0] = 0.70710677f;
                base[1] = 0.0f;
                base[2] = 0.0f;
                base[3] = 0.70710677f;
                if (arm == 1)
                    base[0] = -0.70710677f;
                qneg(base);
                v4copy(hand, bonequat[iHandIdx].m_vQuat);
                V3 dir = { 1.0f, 0.0f, 0.0f };
                qtran(dir, hand, dir);
                if (-1.0f < dir[0]) {
                    minTransformQuat(base2, dir);
                } else {
                    vset4(base2, 0.0f, 0.0f, 0.0f, 1.0f);
                }
                qneg(base2);
                qmul(tmp, base2, hand);
                v4copy(base2, tmp);
                qmul(tmp, base2, base);
                V3 dir2 = { 0.0f, 1.0f, 0.0f };
                qtran(dir2, tmp, dir2);
                float v = GetAngle(dir2[1], dir2[2]);
                if (3.1415927f < v)
                    v -= 6.2831855f;
                float c, s;
                v *= -0.16f;
                CosSin(v, c, s);
                if (iTwist0Idx < m_BoneCount) {
                    bonequat[iTwist0Idx].m_vQuat[0] = -s;
                    bonequat[iTwist0Idx].m_vQuat[1] = 0.0f;
                    bonequat[iTwist0Idx].m_vQuat[2] = 0.0f;
                    bonequat[iTwist0Idx].m_vQuat[3] = c;
                    if (iTwist1Idx < m_BoneCount)
                        v4copy(bonequat[iTwist1Idx].m_vQuat, bonequat[iTwist0Idx].m_vQuat);
                    Q4 q;
                    v4copy(q, bonequat[iTwist0Idx].m_vQuat);
                    qmul(bonequat[iTwist0Idx].m_vQuat, bonequat[iLArmIdx].m_vQuat, q);
                }
            }
            stateptr -= 4;
        }
    }

    stateptr += 12;
    if (m_BoneCount < boneIdToIndex[LFinger10])
        return;
    {
        int arm;
        float cosv2;
        float sinv2;
        for (arm = 0; arm < 2; arm++) {
            int iHandIdx = boneIdToIndex[arm == 0 ? LHand : RHand];
            int bonenr = arm == 0 ? LFinger10 : RFinger10;
            if (iHandIdx == eBoneIndexNA)
                return;
            int fnr;
            for (fnr = 0; fnr < 4; fnr++) {
                ZBoneQuat *bone0 = &bonequat[boneIdToIndex[bonenr++]];
                ZBoneQuat *bone1 = &bonequat[boneIdToIndex[bonenr++]];
                ZBoneQuat *bone2 = &bonequat[boneIdToIndex[bonenr++]];
                GetQuatFromAngles021(stateptr, bone0->m_vQuat);
                stateptr += 3;
                float v = *stateptr++;
                CosSin(v * 0.5f, cosv2, sinv2);
                bone1->m_vQuat[0] = 0.0f;
                bone1->m_vQuat[1] = -sinv2;
                bone1->m_vQuat[2] = 0.0f;
                bone1->m_vQuat[3] = cosv2;
                v4copy(bone2->m_vQuat, bone1->m_vQuat);
            }
            ZBoneQuat *bone0 = &bonequat[boneIdToIndex[bonenr++]];
            ZBoneQuat *bone1 = &bonequat[boneIdToIndex[bonenr++]];
            ZBoneQuat *bone2 = &bonequat[boneIdToIndex[bonenr++]];
            GetQuatFromAngles021(stateptr, bone0->m_vQuat);
            stateptr += 3;
            CosSin(*stateptr++ * 0.5f, cosv2, sinv2);
            bone1->m_vQuat[0] = 0.0f;
            bone1->m_vQuat[1] = -sinv2;
            bone1->m_vQuat[2] = 0.0f;
            bone1->m_vQuat[3] = cosv2;
            v4copy(bone2->m_vQuat, bone1->m_vQuat);
        }
    }
}

// 0x00234400: Animation::Model::AnimateQuats (1620 bytes)
void Animation::Model::AnimateQuats(Manager *manager) {
    int c;
    ZBoneQuat *bonequat = reinterpret_cast<ZBoneQuat *>(m_Bones);
    int attachersAnimated = 0;
    int oc;
    for (oc = 0; oc < m_OrderSize; oc++) {
        c = m_DepackOrder[oc];
        if (m_ActiveAnims[c].mode & ePlayMode) {
            m_Animated = true;
            Header *ikanim = manager->PlayHeader(m_ActiveAnims[c].header);
            float frame = m_ActiveAnims[c].frame;
            int32 mask = ikanim->m_Mask;
            if (mask & HEADERMASK_HasQuats) {
                int seqNumber = GetSequenceNumber(m_ActiveAnims[c]);
                if (m_ActiveAnims[c].mode & eMirror) {
                    ZBoneQuat *quats = reinterpret_cast<ZBoneQuat *>(m_Bones);
                    int idx0 = m_BoneIdToIndexLookup[eLHandAttacher];
                    int idx1 = m_BoneIdToIndexLookup[eRHandAttacher];
                    if (idx0 != 0xff && idx1 != 0xff) {
                        ZBone tmp = m_Bones[idx0];
                        m_Bones[idx0] = m_Bones[idx1];
                        m_Bones[idx1] = tmp;
                        quats[idx0].m_vQuat[1] = -quats[idx0].m_vQuat[1];
                        quats[idx0].m_vQuat[3] = -quats[idx0].m_vQuat[3];
                        quats[idx0].m_vPosition[1] = -quats[idx0].m_vPosition[1];
                        quats[idx1].m_vQuat[1] = -quats[idx1].m_vQuat[1];
                        quats[idx1].m_vQuat[3] = -quats[idx1].m_vQuat[3];
                        quats[idx1].m_vPosition[1] = -quats[idx1].m_vPosition[1];
                        Q4 tran = { 1.0f, 0.0f, 0.0f, 0.0f };
                        qmul(quats[idx0].m_vQuat, tran);
                        qmul(quats[idx1].m_vQuat, tran);
                    }
                }
                ikanim->DePackQuats(m_BoneIdToPosLookup, reinterpret_cast<ZBoneQuat *>(m_Bones), frame, manager);
                if (m_ActiveAnims[c].mode & eMirror) {
                    ZBoneQuat *quats = reinterpret_cast<ZBoneQuat *>(m_Bones);
                    int idx0 = m_BoneIdToIndexLookup[eLHandAttacher];
                    int idx1 = m_BoneIdToIndexLookup[eRHandAttacher];
                    if (idx0 != 0xff && idx1 != 0xff) {
                        ZBone tmp = m_Bones[idx0];
                        m_Bones[idx0] = m_Bones[idx1];
                        m_Bones[idx1] = tmp;
                        quats[idx0].m_vQuat[1] = -quats[idx0].m_vQuat[1];
                        quats[idx0].m_vQuat[3] = -quats[idx0].m_vQuat[3];
                        quats[idx0].m_vPosition[1] = -quats[idx0].m_vPosition[1];
                        quats[idx1].m_vQuat[1] = -quats[idx1].m_vQuat[1];
                        quats[idx1].m_vQuat[3] = -quats[idx1].m_vQuat[3];
                        quats[idx1].m_vPosition[1] = -quats[idx1].m_vPosition[1];
                        Q4 tran = { 1.0f, 0.0f, 0.0f, 0.0f };
                        qmul(quats[idx0].m_vQuat, tran);
                        qmul(quats[idx1].m_vQuat, tran);
                    }
                }
                int size;
                uint8 *ids = reinterpret_cast<uint8 *>(StreamPacker::GetVectorIds(manager->m_Data + ikanim->m_QuatOffset, size));
                for (int ci = 0; ci < size; ci++) {
                    int id = ids[1] << 8 | ids[0];
                    if (m_ActiveAnims[c].mode & eMirror) {
                        if (id == eLHandAttacher)
                            id = eRHandAttacher;
                        else if (id == eRHandAttacher)
                            id = eLHandAttacher;
                    }
                    int idx = m_BoneIdToIndexLookup[id];
                    if (idx != eBoneIndexNA) {
                        if (id == eLHandAttacher)
                            attachersAnimated |= 1;
                        if (id == eRHandAttacher)
                            attachersAnimated |= 2;
                        bonequat[idx].m_Blend = m_ActiveAnims[c].blend;
                        bonequat[idx].m_MagicNr = seqNumber;
                    }
                    ids += 2;
                }
            } else if (ikanim && (mask & HEADERMASK_HasUncompressed)) {
                ikanim->DePackUncompressed(m_BoneIdToIndexLookup, reinterpret_cast<ZBoneQuat *>(m_Bones), frame, manager);
            }
        }
    }
    if (m_OrderSize && m_State) {
        if (!(attachersAnimated & 1) && m_BoneIdToIndexLookup[eLHandAttacher] != 0xff) {
            int idx = m_BoneIdToIndexLookup[eLHandAttacher];
            v3copy(bonequat[idx].m_vPosition, m_AngelPose[idx].m_Pos);
            v4copy(bonequat[idx].m_vQuat, m_AngelPose[idx].m_Quat);
        }
        if (!(attachersAnimated & 2) && m_BoneIdToIndexLookup[eRHandAttacher] != 0xff) {
            int idx = m_BoneIdToIndexLookup[eRHandAttacher];
            v3copy(bonequat[idx].m_vPosition, m_AngelPose[idx].m_Pos);
            v4copy(bonequat[idx].m_vQuat, m_AngelPose[idx].m_Quat);
        }
    }
}

// 0x00234a54: Animation::Model::BlendQuats (364 bytes)
void Animation::Model::BlendQuats() {
    ZBoneQuat *bonequat = reinterpret_cast<ZBoneQuat *>(m_Bones);
    float frametime = g_pSysInterface->DeltaFrameTime * 25.0f;
    int32 lFrametime = *reinterpret_cast<int32 *>(&frametime);
    ZBlendBone *pBlendBone = m_BlendBones;
    for (int c = 1; c < m_BoneCount; c++) {
        pBlendBone++;
        bonequat++;
        uint32 m1 = pBlendBone->m_MagicNr;
        uint32 m2 = bonequat->m_MagicNr;
        if (m1 != m2) {
            int tmp = bonequat->m_lBlend;
            if (m1 == 0xffffffff)
                tmp = 0;
            pBlendBone->m_lBlend = tmp;
            pBlendBone->m_MagicNr = bonequat->m_MagicNr;
        }
        if (lFrametime < pBlendBone->m_lBlend) {
            float blend = frametime / pBlendBone->m_Blend;
            QuatPos tmp;
            qpul(tmp.q, pBlendBone->m_Quat, bonequat->m_vQuat, blend);
            vpul(tmp.v, pBlendBone->m_Pos, bonequat->m_vPosition, blend);
            qnorm(tmp.q);
            *reinterpret_cast<uint128 *>(bonequat->m_vQuat) = *reinterpret_cast<const uint128 *>(tmp.q);
            *reinterpret_cast<uint64 *>(&bonequat->m_vPosition[0]) = *reinterpret_cast<const uint64 *>(&tmp.v[0]);
            *reinterpret_cast<uint32 *>(&bonequat->m_vPosition[2]) = *reinterpret_cast<const uint32 *>(&tmp.v[2]);
            float remaining = pBlendBone->m_Blend - frametime;
            pBlendBone->m_Blend = remaining > 0.0f ? remaining : 0.0f;
        }
        *reinterpret_cast<uint128 *>(pBlendBone->m_Quat) = *reinterpret_cast<const uint128 *>(bonequat->m_vQuat);
        *reinterpret_cast<uint64 *>(&pBlendBone->m_Pos[0]) = *reinterpret_cast<const uint64 *>(&bonequat->m_vPosition[0]);
        *reinterpret_cast<uint32 *>(&pBlendBone->m_Pos[2]) = *reinterpret_cast<const uint32 *>(&bonequat->m_vPosition[2]);
    }
}

// 0x00234bc0: Animation::Model::ModelSpaceBones (208 bytes)
void Animation::Model::ModelSpaceBones() {
    for (int b = 1; b < 2; b++)
        quattomat(m_Bones[b]._Mat, reinterpret_cast<ZBoneQuat *>(&m_Bones[b])->m_vQuat);
    for (int b = 2; b < m_BoneCount; b++) {
        ZBone *pBone = &m_Bones[b];
        ZBone *pParentBone = &m_Bones[m_Parent[b]];
        vcopy(pBone->_Pos, reinterpret_cast<ZBoneQuat *>(pBone)->m_vPosition);
        quattomat(pBone->_Mat, reinterpret_cast<ZBoneQuat *>(pBone)->m_vQuat);
        Animation_Transform(pBone, pParentBone);
    }
}

// 0x00234c90: Animation::Model::ResetBones (136 bytes)
void Animation::Model::ResetBones() {
    ZBoneQuat *bonequat = reinterpret_cast<ZBoneQuat *>(m_Bones);
    for (int b = 1; b < m_BoneCount; b++) {
        vcopy(bonequat[b].m_vPosition, m_BlendBones[b].m_Pos);
        v4copy(bonequat[b].m_vQuat, m_BlendBones[b].m_Quat);
    }
}

// 0x00234d18: Animation::Model::Bank (1308 bytes)
void Animation::Model::Bank(float deltaTime) {
    V3 bnk;
    float f;
    Q4 tmp;
    ZDeltaBone bank;
    float v;
    float s1;
    Q4 qrot;
    float *pelvispos;
    float hipscale;
    float *ankle1;
    float *ankle2;

    if (m_Banking[0] == 0.0f && m_Banking[1] == 0.0f)
        return;
    bnk[0] = m_Banking[0];
    bnk[1] = 0.0f;
    bnk[2] = m_Banking[1];
    vmtmul(bnk, m_Bones->_Mat);
    bnk[1] = 0.0f;
    f = vlen(bnk);
    if (f < 0.1f)
        return;
    if (f > 30.0f) {
        f = 30.0f;
        vsetlen(bnk, f);
    }
    hipscale = 1.0f;
    vreset(bank.m_OffsetPos);
    vset4(bank.m_OffsetQuat, 0.0f, 0.0f, 0.0f, hipscale);
    v = f * 0.004f;
    s1 = fast_sin(v) / f;
    bank.m_OffsetQuat[0] = bnk[2] * s1;
    bank.m_OffsetQuat[1] = 0.0f;
    bank.m_OffsetQuat[2] = -bnk[0] * s1;
    bank.m_OffsetQuat[3] = fast_cos(v);
    bank.m_OffsetPos[0] = -bnk[0];
    bank.m_OffsetPos[1] = 0.0f;
    bank.m_OffsetPos[2] = -bnk[2];
    qrot[0] = 0.0f;
    qrot[1] = fast_sin(0.0f);
    qrot[2] = 0.0f;
    qrot[3] = fast_cos(0.0f);
    v4copy(tmp, bank.m_OffsetQuat);
    qmul(bank.m_OffsetQuat, tmp, qrot);
    pelvispos = m_State->m_Floats;
    v4copy(tmp, m_State->m_Quats[ePelvisQuat]);
    qmul(m_State->m_Quats[ePelvisQuat], bank.m_OffsetQuat, tmp);
    hipscale /= m_ScaleInfo.m_HipScale;
    pelvispos[1] -= f * 0.0003f;
    qtran(pelvispos, bank.m_OffsetQuat, pelvispos);
    vaddscalar(pelvispos, bank.m_OffsetPos, hipscale);
    ankle1 = &m_State->m_Floats[6];
    ankle2 = &m_State->m_Floats[11];
    if (bnk[0] != 0.0f) {
        float ycen;
        Q4 q;
        Q4 tmp;
        float fv;
        float f0;
        float f1;

        if (bnk[0] < 0.0f)
            f = 1000.0f / (bnk[0] - 2.0f);
        else
            f = 1000.0f / (bnk[0] + 2.0f);
        ycen = g_YCEN;
        f0 = f;
        f1 = f;
        if (f < 0.0f)
            f0 = f - 20.0f;
        else
            f1 = f + 20.0f;
        v = (ankle1[1] - ycen) / ZAbs(f);
        fv = (ankle1[1] - ycen) / f;
        if (ankle1[1] < ycen) {
            ankle1[0] += f0 - f0 * fast_cos(v);
            ankle1[1] = ycen + ZAbs(f0) * fast_sin(v);
            q[0] = fast_sin(-fv * 0.5f);
            q[1] = 0.0f;
            q[2] = 0.0f;
            q[3] = fast_cos(-fv * 0.5f);
            v4copy(tmp, m_State->m_Quats[eLeftFootQuat]);
        }
        v = (ankle2[1] - ycen) / ZAbs(f);
        fv = (ankle2[1] - ycen) / f;
        if (ankle2[1] < ycen) {
            ankle2[0] += f1 - f1 * fast_cos(v);
            ankle2[1] = ycen + ZAbs(f1) * fast_sin(v);
            q[0] = fast_sin(-fv * 0.5f);
            q[1] = 0.0f;
            q[2] = 0.0f;
            q[3] = fast_cos(-fv * 0.5f);
            v4copy(tmp, m_State->m_Quats[eRightFootQuat]);
        }
    }
    float centery = 70.0f;
    float f1 = (1.0f - ankle1[2] / centery) * 1.5f;
    ankle1[0] += bank.m_OffsetPos[0] * f1;
    ankle1[1] += bank.m_OffsetPos[2] * f1;
    float f2 = (1.0f - ankle2[2] / centery) * 1.5f;
    ankle2[0] += bank.m_OffsetPos[0] * f2;
    ankle2[1] += bank.m_OffsetPos[2] * f2;
}

// 0x00235234: Animation::Model::ResolveStaticResourceRefs (380 bytes)
void Animation::Model::ResolveStaticResourceRefs() {
    m_EyePoseId[0][0] = static_cast<uint8>(manager->m_PoseNames.GetId("E_AimL_Left", ePoseIdNA));
    m_EyePoseId[0][1] = static_cast<uint8>(manager->m_PoseNames.GetId("E_AimL_Right", ePoseIdNA));
    m_EyePoseId[0][2] = static_cast<uint8>(manager->m_PoseNames.GetId("E_AimL_Down", ePoseIdNA));
    m_EyePoseId[0][3] = static_cast<uint8>(manager->m_PoseNames.GetId("E_AimL_Up", ePoseIdNA));
    m_EyePoseId[1][0] = static_cast<uint8>(manager->m_PoseNames.GetId("E_AimR_Left", ePoseIdNA));
    m_EyePoseId[1][1] = static_cast<uint8>(manager->m_PoseNames.GetId("E_AimR_Right", ePoseIdNA));
    m_EyePoseId[1][2] = static_cast<uint8>(manager->m_PoseNames.GetId("E_AimR_Down", ePoseIdNA));
    m_EyePoseId[1][3] = static_cast<uint8>(manager->m_PoseNames.GetId("E_AimR_Up", ePoseIdNA));
    m_EyePoseIdOk = 1;
    for (int index = 0; index < 8; ++index) {
        if (m_EyePoseId[index / 4][index % 4] == ePoseIdNA)
            m_EyePoseIdOk = 0;
    }
}

// 0x002353b0: Animation::Model::LookAt (2488 bytes)
void Animation::Model::LookAt(ZAngelBone *spine, Manager *manager, float deltaTime) {
    BoneIndex iSpine2Idx = m_BoneIdToIndexLookup[Spine2];
    V3 target;
    float dv0;
    float dv1;

    if (iSpine2Idx == eBoneIndexNA)
        return;
    if (m_Targets[eLookAt].m_Weight == 0.0f) {
        m_Targets[eLookAt].m_LookAt.m_Blend[0] = 0.0f;
        m_Targets[eLookAt].m_LookAt.m_Blend[1] = 0.0f;
        return;
    }
    if (m_Targets[eLookAt].m_LookAt.m_Mode & eLookAtAngles) {
        dv0 = m_Targets[eLookAt].m_Pos[0] * m_Targets[eLookAt].m_Pos[2];
        dv1 = m_Targets[eLookAt].m_Pos[1] * m_Targets[eLookAt].m_Pos[2];
    } else {
        BoneIndex groundIndex = m_BoneIdToIndexLookup[Ground];
        if (!(m_Targets[eLookAt].m_LookAt.m_Mode & eLookAtLocal)) {
            vsub(target, m_Targets[eLookAt].m_Pos, m_Bones[groundIndex]._Pos);
            vmtmul(target, m_Bones[groundIndex]._Mat);
        } else {
            v3copy(target, m_Targets[eLookAt].m_Pos);
        }
        if (m_Targets[eLookAt].m_LookAt.m_Mode & eLookAtExact) {
            ZBoneQuat *bones = reinterpret_cast<ZBoneQuat *>(m_Bones);
            int iPelvisIdx = m_BoneIdToIndexLookup[Pelvis];
            int iHeadIdx = m_BoneIdToIndexLookup[Head];
            int iNeckIdx = m_BoneIdToIndexLookup[Neck];
            Q4 headquat;
            V3 headpos;
            V3 tmp;
            Q4 spinequat;

            v4copy(bones[iPelvisIdx].m_vQuat, m_State->m_Quats[ePelvisQuat]);
            v3copy(bones[iPelvisIdx].m_vPosition, m_State->m_Floats);
            vscalar(bones[iPelvisIdx].m_vPosition, m_State->m_Floats, m_ScaleInfo.m_HipScale);
            v4copy(bones[iSpine2Idx].m_vQuat, m_State->m_Quats[eSpineQuat]);
            v3copy(bones[iSpine2Idx].m_vPosition, &m_State->m_Floats[3]);
            v4copy(bones[iHeadIdx].m_vQuat, m_State->m_Quats[eHeadQuat]);
            v4copy(bones[iNeckIdx].m_vQuat, m_State->m_Quats[eHeadQuat]);
            qtran(headpos, bones[iPelvisIdx].m_vQuat, bones[iSpine2Idx].m_vPosition);
            vadd(headpos, bones[iPelvisIdx].m_vPosition);
            qmul(headquat, bones[iPelvisIdx].m_vQuat, bones[iSpine2Idx].m_vQuat);
            v4copy(spinequat, headquat);
            qtran(tmp, headquat, bones[iNeckIdx].m_vPosition);
            vadd(headpos, tmp);
            qmul(headquat, bones[iNeckIdx].m_vQuat);
            qtran(tmp, headquat, bones[iHeadIdx].m_vPosition);
            vadd(headpos, tmp);
            qmul(headquat, bones[iHeadIdx].m_vQuat);
            if (!(m_Targets[eLookAt].m_LookAt.m_Mode & eLookAtGround))
                vsub(target, headpos);
            v3copy(bones[iHeadIdx].m_vPosition, m_AngelPose[iHeadIdx].m_Pos);
            qneg(spinequat);
            qtran(target, spinequat, target);
            vnorm(target);
            dv0 = GetAngle(-target[2], -target[1]) - 3.1415927f;
            dv1 = 1.5707964f - AcosClamped(target[0]);
        } else {
            if (!(m_Targets[eLookAt].m_LookAt.m_Mode & eLookAtGround))
                vaddscalar(target, m_State->m_Floats, m_ScaleInfo.m_HipScale * -1.7f);
            vnorm(target);
            dv0 = 3.1415927f - GetAngle(target[2], target[0]);
            dv1 = 1.5707964f - AcosClamped(target[1]);
        }
    }
    switch (m_Targets[eLookAt].m_LookAt.m_Mode & eLookAtMode) {
    case eLookAtTorso:
    case eLookAtSpine:
        RestrictToEllipse(dv0, dv1, 2.1816611f, 0.8726645f);
        break;
    case eLookAtHead:
        RestrictToEllipse(dv0, dv1, 1.4835297f, 0.6108651f);
        break;
    }
    float speed = m_Targets[eLookAt].m_LookAt.m_Speed * deltaTime;
    PullToValue(m_Targets[eLookAt].m_LookAt.m_Blend[0], dv0, speed);
    PullToValue(m_Targets[eLookAt].m_LookAt.m_Blend[1], dv1, speed);
    dv0 = m_Targets[eLookAt].m_LookAt.m_Blend[0];
    dv1 = m_Targets[eLookAt].m_LookAt.m_Blend[1];
    if (!(m_Targets[eLookAt].m_LookAt.m_Mode & eLookAtExact)) {
        dv0 *= m_Targets[eLookAt].m_Weight;
        dv1 *= m_Targets[eLookAt].m_Weight;
    }
    if (dv0 < -3.1415927f)
        dv0 = -3.1415927f;
    else if (3.1415927f < dv0)
        dv0 = 3.1415927f;
    V3 pd;
    vset(pd, 0.0f, 0.0f, 0.0f);
    switch (m_Targets[eLookAt].m_LookAt.m_Mode & eLookAtMode) {
    case eLookAtTorso:
    case eLookAtSpine: {
        float vH = dv0 * 0.5f;
        float vV = dv1 * 0.5f;
        Q4 q;
        Q4 qH;
        Q4 qV;
        Q4 tmp;
        float v;
        float extra;

        extra = vH * 0.13599998f;
        PullToValue(vH, vH, 0.0f, ZAbs(extra));
        extra = vV * 0.13999999f;
        PullToValue(vV, vV, 0.0f, ZAbs(extra));
        PullToValue(v, 0.0f, vH, 0.29670593f);
        PullToValue(vH, vH, 0.0f, 0.29670593f);
        extra = vH * 0.27199996f;
        v += extra;
        PullToValue(vH, vH, 0.0f, ZAbs(extra));
        qH[0] = -fast_sin(v);
        qH[1] = 0.0f;
        qH[2] = 0.0f;
        qH[3] = fast_cos(v);
        PullToValue(v, 0.0f, vV, 0.29670593f);
        PullToValue(vV, vV, 0.0f, 0.29670593f);
        extra = vV * 0.27999997f;
        v += extra;
        PullToValue(vV, vV, 0.0f, ZAbs(extra));
        qV[0] = 0.0f;
        qV[1] = fast_sin(v);
        qV[2] = 0.0f;
        qV[3] = fast_cos(v);
        qmul(q, qH, qV);
        v4copy(tmp, m_State->m_Quats[eHeadQuat]);
        qpul(m_State->m_Quats[eHeadQuat], tmp, q, m_Targets[eLookAt].m_Weight);
        v = vH;
        qH[0] = -fast_sin(v);
        qH[1] = 0.0f;
        qH[2] = 0.0f;
        qH[3] = fast_cos(v);
        v = vV;
        qV[0] = 0.0f;
        qV[1] = fast_sin(v);
        qV[2] = 0.0f;
        qV[3] = fast_cos(v);
        qmul(q, qH, qV);
        v4copy(tmp, m_State->m_Quats[eSpineQuat]);
        qpul(m_State->m_Quats[eSpineQuat], tmp, q, m_Targets[eLookAt].m_Weight);
        break;
    }
    case eLookAtHead: {
        Q4 q;
        Q4 tmp;
        float fLen = ZSqrt(dv0 * dv0 + dv1 * dv1);

        if (1e-4f < fLen) {
            float v = fLen * 0.2f;
            float vinv = 1.0f / fLen;
            q[0] = -dv0 * vinv * fast_sin(v);
            q[1] = dv1 * vinv * fast_sin(v);
            q[2] = 0.0f;
            q[3] = fast_cos(v);
            v4copy(tmp, m_State->m_Quats[eHeadQuat]);
            qpul(m_State->m_Quats[eHeadQuat], tmp, q, m_Targets[eLookAt].m_Weight);
            v4copy(tmp, m_State->m_Quats[eNeckQuat]);
            qpul(m_State->m_Quats[eNeckQuat], tmp, q, m_Targets[eLookAt].m_Weight);
        }
        break;
    }
    }
    m_Targets[eLookAt].m_LookAt.m_Blend[0] = dv0;
    m_Targets[eLookAt].m_LookAt.m_Blend[1] = dv1;
}

// 0x00235d68: Animation::ActiveAnimation::Create (32 bytes)
void Animation::ActiveAnimation::Create(ZLNKOBJ *pLnkObj) {
    sequenceId = 0;
    m_pLnkObj = pLnkObj;
    m_prtCallBacks = 0;
    m_fRemCallBackFrame = -1.0f;
}

// 0x00235d88: Animation::ActiveAnimation::LoadSave (1088 bytes)
void Animation::ActiveAnimation::LoadSave(ISerializerStream &stream, const bool saving) {
    int h;
    int gref;
    stream.Exchange<int32>("Mode", mode);
    if (mode & ePlayMode) {
        if (saving)
            h = Animation::ToIndex(header);
        stream.Exchange<int32>("Id", h);
        if (!saving)
            header = Animation::FromIndex(h);
        stream.Exchange<float>("Frame", frame);
        stream.Exchange<float>("StartFrame", startFrame);
        stream.Exchange<float>("EndFrame", endFrame);
        stream.Exchange<float>("Blend", blend);
        stream.Exchange<float>("DFrame", deltaframe);
        stream.Exchange<int32>("SequenceId", sequenceId);
        if (saving)
            gref = g_pEngineData->GeomPtrToRef(m_pLnkObj);
        stream.Exchange<int32>("lnk ref", gref);
        if (!saving)
            m_pLnkObj = static_cast<ZLNKOBJ *>(g_pEngineData->GeomRefToPtr(gref));
        stream.Exchange<float>("m_fRemCallBackFrame", m_fRemCallBackFrame);
        if (saving) {
            uint32 lNrCallBacks = 0;
            if (m_prtCallBacks) {
                lNrCallBacks = m_prtCallBacks->Count();
                stream.Exchange<uint32>("lNrCallBacks", lNrCallBacks);
                if (m_prtCallBacks) {
                    REF *pRef;
                    RefRun RRun;
                    m_prtCallBacks->RunInitNxtRef(&RRun);
                    for (pRef = m_prtCallBacks->RunNxtRefPtr(&RRun); pRef; pRef = m_prtCallBacks->RunNxtRefPtr(&RRun)) {
                        SBACallBack *pCallBack = reinterpret_cast<SBACallBack *>(pRef);
                        float fSortValue = m_prtCallBacks->GetSort(pRef);
                        stream.Exchange<float>("fSortValue", fSortValue);
                        stream.Exchange<int16>("lType", pCallBack->lType);
                        stream.Exchange<REF>("rGeomRef", pCallBack->rGeomRef);
                        stream.Exchange<REF>("rCallReference", pCallBack->rCallReference);
                        ZGEOM *pCallObj = m_pLnkObj;
                        if (pCallBack->rCallReference) {
                            pCallObj = ZGEOM::RefToPtr(pCallBack->rCallReference);
                            if (!pCallObj)
                                pCallObj = m_pLnkObj;
                        }
                        int32 lCallBackId = 0;
                        if (pCallBack->CallBack)
                            lCallBackId = pCallObj->AnimCallBackToId(pCallBack->CallBack);
                        stream.Exchange<int32>("lCallBackId", lCallBackId);
                    }
                }
            } else {
                stream.Exchange<uint32>("lNrCallBacks", lNrCallBacks);
            }
        } else {
            uint32 lNrCallBacks;
            stream.Exchange<uint32>("lNrCallBacks", lNrCallBacks);
            if (lNrCallBacks) {
                if (!m_prtCallBacks)
                    m_prtCallBacks = new (s_AnimationCallbackAllocator.Alloc(sizeof(ZPoolAllocLinkSortRefTab))) ZPoolAllocLinkSortRefTab(&s_AnimationCallbackAllocator, 32, 5);
                for (uint32 a = 0; a != lNrCallBacks; a++) {
                    float fSortValue;
                    stream.Exchange<float>("fSortValue", fSortValue);
                    SBACallBack *pSBACallBack = reinterpret_cast<SBACallBack *>(m_prtCallBacks->AddSort(0, fSortValue, 0) - 1);
                    stream.Exchange<int16>("lType", pSBACallBack->lType);
                    stream.Exchange<REF>("rGeomRef", pSBACallBack->rGeomRef);
                    stream.Exchange<REF>("rCallReference", pSBACallBack->rCallReference);
                    ZGEOM *pCallObj = m_pLnkObj;
                    if (pSBACallBack->rCallReference) {
                        pCallObj = ZGEOM::RefToPtr(pSBACallBack->rCallReference);
                        if (!pCallObj)
                            pCallObj = m_pLnkObj;
                    }
                    int32 lCallBackId;
                    stream.Exchange<int32>("lCallBackId", lCallBackId);
                    if (lCallBackId >= 0)
                        pSBACallBack->CallBack = pCallObj->AnimCallBackFromId(lCallBackId);
                    else
                        memset(&pSBACallBack->CallBack, 0, sizeof(pSBACallBack->CallBack));
                }
            } else {
                m_prtCallBacks = 0;
            }
        }
    }
}

// 0x002361c8: Animation::ActiveAnimation::AddCallBack (232 bytes)
void Animation::ActiveAnimation::AddCallBack(float fFrameNr, ActiveAnimCB CallBack, REF rGeomRef, long lType, REF rCallReference) {
    if (!m_prtCallBacks)
        m_prtCallBacks = new (s_AnimationCallbackAllocator.Alloc(sizeof(ZPoolAllocLinkSortRefTab))) ZPoolAllocLinkSortRefTab(&s_AnimationCallbackAllocator, 32, 5);
    SBACallBack *callback = reinterpret_cast<SBACallBack *>(m_prtCallBacks->AddSort(0, fFrameNr, 0) - 1);
    callback->rGeomRef = rGeomRef;
    callback->lType = lType;
    callback->CallBack = CallBack;
    callback->rCallReference = rCallReference;
}

// 0x002362b0: Animation::ActiveAnimation::AddMetaKeyCallBack (256 bytes)
void Animation::ActiveAnimation::AddMetaKeyCallBack(uint32 lValue, ActiveAnimCB CallBack, REF rGeomRef, long lType, REF rCallReference) {
    uint32 count = manager->GetMetaKeyDataLength(header->m_MetaDataOffset);
    ZMetaKey *metaKeys = manager->GetMetaKeyData(header->m_MetaDataOffset);
    for (uint32 index = 0; index < count; index++) {
        ZMetaKey *metaKey = &metaKeys[index];
        if (metaKey->lValue == lValue)
            AddCallBack(metaKey->lFrame, CallBack, rGeomRef, lType, rCallReference);
    }
}

// 0x002363b0: Animation::ActiveAnimation::AddMetaKeyCallBack (260 bytes)
void Animation::ActiveAnimation::AddMetaKeyCallBack(const char *pszMetaString, ActiveAnimCB CallBack, REF rGeomRef, long lType) {
    uint32 count = manager->GetMetaKeyDataLength(header->m_MetaDataOffset);
    ZMetaKey *metaKeys = manager->GetMetaKeyData(header->m_MetaDataOffset);
    for (uint32 index = 0; index < count; index++) {
        ZMetaKey *metaKey = &metaKeys[index];
        if (!strcmp(metaKey->GetString(), pszMetaString))
            AddCallBack(metaKey->lFrame, CallBack, rGeomRef, lType, 0);
    }
}

// 0x002364b4: Animation::ActiveAnimation::AddCallBackAlways (40 bytes)
void Animation::ActiveAnimation::AddCallBackAlways(float fFrameNr, ActiveAnimCB CallBack, REF rGeomRef) {
    AddCallBack(fFrameNr, CallBack, rGeomRef, CALL_ALWAYS, 0);
}

// 0x002364dc: Animation::ActiveAnimation::Destroy (340 bytes)
void Animation::ActiveAnimation::Destroy(bool bUpdateAlways) {
    if (!m_prtCallBacks)
        return;
    if (bUpdateAlways) {
        RefRun RRun;
        REF *pRef;
        m_prtCallBacks->RunInitNxtRef(&RRun);
        for (pRef = m_prtCallBacks->RunNxtRefPtr(&RRun); pRef; pRef = m_prtCallBacks->RunNxtRefPtr(&RRun)) {
            float fCallBackFrame = m_prtCallBacks->GetSort(pRef);
            SBACallBack *pCallBack = reinterpret_cast<SBACallBack *>(pRef);
            if (pCallBack->lType & CALL_ALWAYS) {
                ZGEOM *pCallObj = m_pLnkObj;
                if (pCallBack->rCallReference) {
                    pCallObj = ZGEOM::RefToPtr(pCallBack->rCallReference);
                    if (!pCallObj)
                        pCallObj = m_pLnkObj;
                }
                (pCallObj->*pCallBack->CallBack)(this, fCallBackFrame, -1.0f, 0);
            }
        }
    }
    m_prtCallBacks->Clear();
    s_AnimationCallbackAllocator.Free(m_prtCallBacks);
    m_prtCallBacks = 0;
}

// 0x00236630: Animation::ActiveAnimation::UpdateCallBacks (564 bytes)
void Animation::ActiveAnimation::UpdateCallBacks() {
    REF *pRef;
    if (!m_prtCallBacks || m_fRemCallBackFrame == frame)
        return;
    m_fRemCallBackFrame = frame;
    while (m_prtCallBacks->Count()) {
        if (m_prtCallBacks) {
            RefRun RRun;
            m_prtCallBacks->RunInitNxtRef(&RRun);
            for (pRef = m_prtCallBacks->RunNxtRefPtr(&RRun); pRef; pRef = m_prtCallBacks->RunNxtRefPtr(&RRun)) {
                float fCallBackFrame = m_prtCallBacks->GetSort(pRef);
                if (fCallBackFrame > frame)
                    return;
                SBACallBack *pCallBack = reinterpret_cast<SBACallBack *>(pRef);
                if (pCallBack->lType & CALL_LOOP) {
                    REF *__pNewRef = m_prtCallBacks->AddSort(*pRef, frame + header->m_Frames - 1.0f, 0) - 1;
                    memcpy(__pNewRef, pRef, (m_prtCallBacks->GetEleSize() - 4) << 2);
                }
                m_prtCallBacks->RunDelRef(&RRun);
                ZGEOM *pCallObj = m_pLnkObj;
                if (pCallBack->rCallReference) {
                    pCallObj = ZGEOM::RefToPtr(pCallBack->rCallReference);
                    if (!pCallObj)
                        pCallObj = m_pLnkObj;
                }
                if (!(pCallObj->*pCallBack->CallBack)(this, fCallBackFrame, frame, pCallBack->rGeomRef)) {
                    ZDebugBreak();
                    break;
                }
                if (!m_prtCallBacks)
                    return;
            }
        }
    }
    if (!m_prtCallBacks->Count()) {
        m_prtCallBacks->Clear();
        s_AnimationCallbackAllocator.Free(m_prtCallBacks);
        m_prtCallBacks = 0;
    }
}

// 0x00236864: Animation::ZPoseCollection::poseData (88 bytes)
Animation::ZPoseBone *Animation::ZPoseCollection::poseData() {
    const ZPoseBoneHeader *header = static_cast<const ZPoseBoneHeader *>(g_pRenderDll->m_pPrimControl->GetPrimData(m_PoseIdx));
    return const_cast<ZPoseBone *>(static_cast<const ZPoseBone *>(g_pRenderDll->m_pPrimControl->GetPrimData(header->m_PoseData)));
}

// 0x002368bc: Animation::ZPoseCollection::indexToOffsetLookup (88 bytes)
int32 *Animation::ZPoseCollection::indexToOffsetLookup() {
    const ZPoseBoneHeader *header = static_cast<const ZPoseBoneHeader *>(g_pRenderDll->m_pPrimControl->GetPrimData(m_PoseIdx));
    return const_cast<int32 *>(static_cast<const int32 *>(g_pRenderDll->m_pPrimControl->GetPrimData(header->m_PoseIndexToOffsetLookup)));
}

// 0x00236914: Animation::ZPoseCollection::idToPosLookup (88 bytes)
int16 *Animation::ZPoseCollection::idToPosLookup() {
    const ZPoseBoneHeader *header = static_cast<const ZPoseBoneHeader *>(g_pRenderDll->m_pPrimControl->GetPrimData(m_PoseIdx));
    return const_cast<int16 *>(static_cast<const int16 *>(g_pRenderDll->m_pPrimControl->GetPrimData(header->m_PoseIdToPosLookup)));
}

// 0x0023696c: Animation::ZPoseCollection::poseCount (68 bytes)
int32 Animation::ZPoseCollection::poseCount() {
    const ZPoseBoneHeader *header = static_cast<const ZPoseBoneHeader *>(g_pRenderDll->m_pPrimControl->GetPrimData(m_PoseIdx));
    return header ? header->m_PoseCount : 0;
}

// 0x002369b0: Animation_vneg (40 bytes)
void Animation_vneg(float *v0) {
    v0[0] = -v0[0];
    v0[1] = -v0[1];
    v0[2] = -v0[2];
}

// 0x002369d8: Animation::ZMetaKey::GetString (44 bytes)
const char *Animation::ZMetaKey::GetString() {
    if (lValue == 0x400)
        return manager->m_pMetaKeyDataStrings + lStringOffset;
    return 0;
}

// 0x00236a04: Animation::Manager::GetMetaKeyDataLength (16 bytes)
uint32 Animation::Manager::GetMetaKeyDataLength(int metaDataOffset) {
    return reinterpret_cast<ZMetaKey *>(m_pMetaKeyData + metaDataOffset)->lFrame;
}

// 0x00236a14: Animation::Manager::GetMetaKeyData (16 bytes)
Animation::ZMetaKey *Animation::Manager::GetMetaKeyData(int metaDataOffset) {
    return reinterpret_cast<ZMetaKey *>(m_pMetaKeyData + metaDataOffset) + 1;
}

// 0x00236a24: Animation::Manager::GetFrameFromMetaValue (184 bytes)
int32 Animation::Manager::GetFrameFromMetaValue(int metaDataOffset, unsigned int lValue, int32 *pEntryID) {
    uint32 keyCount = GetMetaKeyDataLength(metaDataOffset);
    ZMetaKey *key = GetMetaKeyData(metaDataOffset);
    uint32 entry = pEntryID ? *pEntryID : 0;
    while (entry < keyCount) {
        if (key[entry].lValue == lValue) {
            if (pEntryID)
                *pEntryID = entry + 1;
            return key[entry].lFrame;
        }
        entry++;
    }
    if (pEntryID)
        *pEntryID = -1;
    return -1;
}

// 0x00236adc: Animation::Manager::GetFrameFromMetaString (168 bytes)
int32 Animation::Manager::GetFrameFromMetaString(int metaDataOffset, const char *pszMetaString, unsigned int iStartFrame) {
    uint32 length = GetMetaKeyDataLength(metaDataOffset);
    ZMetaKey *pMeta = GetMetaKeyData(metaDataOffset);
    for (uint32 i = 0; i < length; i++) {
        const char *pCurrentMetaString = pMeta[i].GetString();
        if (pCurrentMetaString && !strcmp(pCurrentMetaString, pszMetaString))
            return pMeta[i].lFrame;
    }
    return -1;
}

// 0x00236b84: Animation::StateCache::~StateCache (100 bytes)
Animation::StateCache::~StateCache() {
    if (m_CacheEntry) {
        delete[] m_CacheEntry;
    }
    if (m_Data) {
        delete[] m_Data;
    }
    if (m_AllocStack) {
        delete[] m_AllocStack;
    }
}

// 0x00236be8: Animation::StateCache::FindEntry (84 bytes)
Animation::StateCacheEntry *Animation::StateCache::FindEntry(int animNr, int block) {
    for (StateCacheEntry *entry = m_CacheEntry[animNr]; entry; entry = entry->m_Next) {
        if (entry->m_Entry.m_Block == block) {
            entry->m_Used++;
            m_Hits++;
            return entry;
        }
    }
    m_Misses++;
    return 0;
}

// 0x00236c3c: Animation::StateCache::AllocEntry (92 bytes)
Animation::StateCacheEntry *Animation::StateCache::AllocEntry(int animNr, int block) {
    if (m_AllocPos >= m_CacheLines)
        return 0;
    StateCacheEntry *res = m_AllocStack[m_AllocPos++];
    res->m_Next = m_CacheEntry[animNr];
    res->m_Used = 1;
    res->m_Entry.m_Block = block;
    m_CacheEntry[animNr] = res;
    return res;
}

// 0x00236c98: Animation::StateCache::Update (144 bytes)
void Animation::StateCache::Update() {
    for (int i = 0; i < m_AnimCount; i++) {
        StateCacheEntry *pEntry = m_CacheEntry[i];
        StateCacheEntry **ppLink = &m_CacheEntry[i];
        while (pEntry) {
            if (!pEntry->m_Used) {
                *ppLink = pEntry->m_Next;
                m_AllocStack[--m_AllocPos] = pEntry;
            } else {
                pEntry->m_Used = 0;
                ppLink = &pEntry->m_Next;
            }
            pEntry = pEntry->m_Next;
        }
    }
    m_Misses = 0;
    m_Hits = 0;
}

template ZHumanState *znew_placement<ZHumanState>(void *);

