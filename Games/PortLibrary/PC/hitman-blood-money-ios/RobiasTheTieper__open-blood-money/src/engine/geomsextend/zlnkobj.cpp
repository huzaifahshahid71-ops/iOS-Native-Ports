#include "engine/system/debugbreak.h"
#include "engine/system/abs.h"
#include "engine/eventsbase/checkvisible.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsextend/zactor.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/geomsbase/zlight.h"
#include "engine/drawing/zbonemodifybase.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zroom.h"
#include "hitman3/characters/hm3items.h"
#include "engine/system/sysinterface.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/enginegeomcontrol.h"
#include "engine/zstdlib/chunk.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/zstdlib/zmath.h"
#include "engine/zstdlib/extpolymath.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/system/actions_new.h"
#include "engine/serializerlib/serializerstream.h"
#include "external/j/jamout_hitman3/scriptc/headers/messages/lnkanimend.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"
TypeID ZLNKOBJ::m_Id = 0;
ZGEOM *ZSpeedTestLnkObj::m_pMainMan = 0;

uint8 ZCastLnkObj::m_lDisplayLOD = 0;

TypeID ZLNKOBJ::m_Mask = 0;
ZFactoryProducer<ZLNKOBJ> ZLNKOBJ_Producer(0x200006,
    ZGEOMCLASSINFO("ZLNKOBJ", sizeof(ZLNKOBJ), 0, 0x200006, 0, "ZSTDOBJ",
        ZGeomValidator<ZLNKOBJ>::SetTypeIDAndMask, &ZLNKOBJ::m_Id, &ZLNKOBJ::m_Mask));
ZGEOMCLASSINFO &ZLNKOBJ::m_OldClassInfo = ZLNKOBJ_Producer.m_Data;
static const char *SpeedTestActions =
    "DebugAlways={"
    "spawn=tap(gc,triangle);"
    "variant_up=tap(gc,up);"
    "variant_down=tap(gc,down);"
    "};";
Action::ZStaticBinds foo(SpeedTestActions);
static Action::ZHandle a_Spawn("spawn");
static Action::ZHandle a_VariantUp("variant_up");
static Action::ZHandle a_VariantDown("variant_down");
TypeID ZSpeedTestLnkObj::m_Id = 0;
TypeID ZSpeedTestLnkObj::m_Mask = 0;
uint32 ZSpeedTestLnkObj::m_lCopyCount = 1;
ZFactoryProducer<ZSpeedTestLnkObj> ZSpeedTestLnkObj_Producer(0x200028,
    ZGEOMCLASSINFO("ZSpeedTestLnkObj", sizeof(ZSpeedTestLnkObj), 0, 0x200028, 0, "ZLNKOBJ",
        ZGeomValidator<ZSpeedTestLnkObj>::SetTypeIDAndMask, &ZSpeedTestLnkObj::m_Id, &ZSpeedTestLnkObj::m_Mask));
ZGEOMCLASSINFO &ZSpeedTestLnkObj::m_OldClassInfo = ZSpeedTestLnkObj_Producer.m_Data;
TypeID ZCastLnkObj::m_Id = 0;
TypeID ZCastLnkObj::m_Mask = 0;
ZFactoryProducer<ZCastLnkObj> ZCastLnkObj_Producer(0x200029,
    ZGEOMCLASSINFO("ZCastLnkObj", sizeof(ZCastLnkObj), 0, 0x200029, 0, "ZSpeedTestLnkObj",
        ZGeomValidator<ZCastLnkObj>::SetTypeIDAndMask, &ZCastLnkObj::m_Id, &ZCastLnkObj::m_Mask));
ZGEOMCLASSINFO &ZCastLnkObj::m_OldClassInfo = ZCastLnkObj_Producer.m_Data;

namespace std {
inline char *strchr(char *pString, int iChar) {
    return ::strchr(pString, iChar);
}
}

enum {
    METAKEY_String = 0x400,
    // Four character chunk id "NAME", read as the big-endian word the chunk
    // header stores.
    CHUNKID_Name = 0x4e414d45
};

template <> void ISerializerStream::Exchange<uint8>(ZToken token, uint8 &data);
template <> void ISerializerStream::ExchangeArray<uint8>(const char *name, uint8 *address, uint32 amount);
template <> void ISerializerStream::ExchangeArray<uint8>(ZToken token, uint8 *address, uint32 amount);

// 0x001b6c9c: QTransform (248 bytes)
static void QTransform(ZDeltaBone &t2, const ZDeltaBone &t1, const ZDeltaBone &move) {
    ZDeltaBone result = t2;
    qmul(result.m_OffsetQuat, t1.m_OffsetQuat, move.m_OffsetQuat);
    qtran(result.m_OffsetPos, t1.m_OffsetQuat, move.m_OffsetPos);
    vadd(result.m_OffsetPos, result.m_OffsetPos, t1.m_OffsetPos);
    t2 = result;
}

// 0x001b6d98: QGetTransform (208 bytes)
static void QGetTransform(ZDeltaBone &move, const ZDeltaBone &t1, const ZDeltaBone &t2) {
    float qInverse[4];
    ZDeltaBone result;
    qneg(qInverse, t1.m_OffsetQuat);
    qmul(result.m_OffsetQuat, qInverse, t2.m_OffsetQuat);
    vsub(result.m_OffsetPos, t2.m_OffsetPos, t1.m_OffsetPos);
    qtran(result.m_OffsetPos, qInverse, result.m_OffsetPos);
    move = result;
}

// 0x001b6e68: ZLNKOBJ::PostLoad (32 bytes)
// The template name table indexes the loaded animation buffer, so it is
// rebuilt after loading; the link object needs no other post-load work.
bool ZLNKOBJ::PostLoad(ISerializerStream &stream) {
    m_TemplateNames.Init();
    return true;
}

// 0x001b6e88: ZLNKOBJ::LoadSave (1344 bytes)
void ZLNKOBJ::LoadSave(ISerializerStream &stream, const bool saving) {
    ZGEOM::LoadSave(stream, saving);
    stream.Exchange<int16>("LastUpperBody", m_Model->m_LastUpperBody.m_Mask);
    stream.Exchange<int16>("LastFullBody", m_Model->m_LastFullBody.m_Mask);
    stream.Exchange<bool>("Animated", m_Model->m_Animated);
    if (saving && GetBoneModifier()->GetBones(this)
        && GetBoneModifier()->GetBones(this) != reinterpret_cast<const ZBone *>(g_pRenderDll->m_pPrimControl->GetGlobalPrimBones(m_pBaseGeom->GetPrimHandle())))
        SetDefaultBones(GetBoneModifier()->GetBones(this), GetBoneDefinitions());
    bool isNull = m_pMotions2 == 0;
    stream.Exchange<bool>("isNull", isNull);
    if (saving) {
        uint32 n_bones = g_pRenderDll->m_pPrimControl->GetNrBones(m_pBaseGeom->GetPrimHandle());
        stream.Exchange<uint32>("NumberOfBones", n_bones);
    } else {
        uint32 n_bones;
        stream.Exchange<uint32>("NumberOfBones", n_bones);
        if (n_bones != g_pRenderDll->m_pPrimControl->GetNrBones(m_pBaseGeom->GetPrimHandle())) {
            printf("Number of bones were different when this object was saved\n");
            printf(" Number of bones was %d\n", n_bones);
            printf(" Now it's %d\n", g_pRenderDll->m_pPrimControl->GetNrBones(m_pBaseGeom->GetPrimHandle()));
            printf(" The name of the object is %s/%s\n", Parent()->Name(), Name());
            ZDebugBreak();
        }
    }
    if (!saving && !isNull) {
        if (m_pMotions2)
            delete[] m_pMotions2;
        m_pMotions2 = reinterpret_cast<ActBoneMotion2 *>(new char[g_pRenderDll->m_pPrimControl->GetNrBones(m_pBaseGeom->GetPrimHandle()) * 4]);
    }
    if (!isNull)
        stream.ExchangeArray<uint8>("Bones", reinterpret_cast<uint8 *>(m_pMotions2), g_pRenderDll->m_pPrimControl->GetNrBones(m_pBaseGeom->GetPrimHandle()) * 4);
    g_pRenderDll->m_pPrimControl->GetPrimPropertyBones(m_pBaseGeom->GetPrimHandle());
    if (!IsGeomType<ZActor>(this))
        LoadSaveAnimations(stream, saving);
    stream.Exchange<uint8>("m_iAnimVariationFlags", m_iAnimVariationFlags);
    m_QGroundAnimDestOld.LoadSave(stream, saving);
    m_QGroundAnimDest.LoadSave(stream, saving);
    m_QGroundAnimCurrent.LoadSave(stream, saving);
    stream.Exchange<float>("m_GroundAnimDestStartFrame", m_GroundAnimDestStartFrame);
    stream.Exchange<float>("m_GroundAnimDestEndFrame", m_GroundAnimDestEndFrame);
    stream.Exchange<float>("m_fPelvisBoneOffset", m_fPelvisBoneOffset);
    stream.Exchange<uint8>("m_LODMask", m_LODMask);
    stream.Exchange<bool>("m_bUseLODMASK", m_bUseLODMASK);
    stream.Exchange<bool>("m_FramesReset", m_FramesReset);
    stream.Exchange<bool>("m_bMetaKeyCallBacks", m_bMetaKeyCallBacks);
    isNull = m_pBoneModify == 0;
    stream.Exchange<bool>("isNull", isNull);
    if (!isNull)
        m_pBoneModify->LoadSave(stream, saving);
    if (stream.IsSaving()) {
        bool bPoseAnimRunning = false;
        if (m_pPoseAnim) {
            ZSoundObject *pSnd = g_pEngineData->SRefToPtr(m_pPoseAnim->m_rHost);
            if (pSnd && (pSnd->SoundCon & SOUNDCON_ResumeOnLoad))
                bPoseAnimRunning = true;
        }
        stream.Exchange<bool>("bPoseAnimRunning", bPoseAnimRunning);
        if (bPoseAnimRunning)
            m_pPoseAnim->Exchange(stream);
    } else if (stream.IsLoading()) {
        bool bPoseAnimRunning;
        stream.Exchange<bool>("bPoseAnimRunning", bPoseAnimRunning);
        if (bPoseAnimRunning) {
            m_pPoseAnim = new ZPoseAnim(0);
            m_pPoseAnim->Exchange(stream);
        }
    }
    for (uint32 i = 0; i < 2; i++)
        m_AnimSound[i].Exchange(stream);
}

// 0x001b73c8: ZLNKOBJ::LoadSaveAnimations (120 bytes)
void ZLNKOBJ::LoadSaveAnimations(ISerializerStream &stream, bool saving) {
    for (int i = 0; i < 4; i++)
        m_Model->m_ActiveAnims[i].LoadSave(stream, saving);
}

// 0x001b7440: ZLNKOBJ::GetAnimCollectionProperty (12 bytes)
void ZLNKOBJ::GetAnimCollectionProperty(ZRTString &anim_collection_name) {
    ZDebugBreak();
}

// 0x001b744c: ZLNKOBJ::SetAnimCollectionProperty (280 bytes)
void ZLNKOBJ::SetAnimCollectionProperty(const ZRTString &anim_collection_name) {
    animCollectionName = anim_collection_name;
    const char *pName = anim_collection_name;
    if (!pName || !*pName)
        return;

    const char *pBuffer = LoadAnimVariationsBuffer(pName);
    m_AnimVariations.SetBuffer(pBuffer);
}

// 0x001b7564: ZLNKOBJ::ZLNKOBJ (412 bytes)
ZLNKOBJ::ZLNKOBJ(const char *Name, ZBaseGeom *pBaseGeom)
    : ZSTDOBJ(Name, pBaseGeom), m_pAttachedTo(0) {
    m_FramesReset = false;
    m_pPoseAnim = 0;
    m_Model = 0;
    m_bCutSequence = false;
    m_bHideInThisView = false;
    m_pGameEntity = 0;
    m_lVariantId = 0;
    m_bUseLODMASK = false;
    m_LODMask = 0;
    m_iAnimVariationFlags = 0;
    m_fPelvisBoneOffset = 0.0f;
    m_iVisionID = ZCheckVisible::NOID;
    m_Model = new Animation::Model();
    for (int c = 0; c < 4; c++)
        m_Model->m_ActiveAnims[c].Create(this);
    m_QGroundAnimDestOld.m_OffsetQuat[0] = 0.0f;
    m_QGroundAnimDestOld.m_OffsetQuat[1] = 0.0f;
    m_QGroundAnimDestOld.m_OffsetQuat[2] = 0.0f;
    m_QGroundAnimDestOld.m_OffsetQuat[3] = 1.0f;
    vreset(m_QGroundAnimDestOld.m_OffsetPos);
    m_QGroundAnimDest.m_OffsetQuat[0] = 0.0f;
    m_QGroundAnimDest.m_OffsetQuat[1] = 0.0f;
    m_QGroundAnimDest.m_OffsetQuat[2] = 0.0f;
    m_QGroundAnimDest.m_OffsetQuat[3] = 1.0f;
    vreset(m_QGroundAnimDest.m_OffsetPos);
    m_QGroundAnimCurrent.m_OffsetQuat[0] = 0.0f;
    m_QGroundAnimCurrent.m_OffsetQuat[1] = 0.0f;
    m_QGroundAnimCurrent.m_OffsetQuat[2] = 0.0f;
    m_QGroundAnimCurrent.m_OffsetQuat[3] = 1.0f;
    vreset(m_QGroundAnimCurrent.m_OffsetPos);
    m_GroundAnimDestStartFrame = -1.0f;
    m_GroundAnimDestEndFrame = -1.0f;
    mreset(m_Ground._Mat);
    vreset(m_Ground._Pos);
    m_pMotions2BoneCount = 0;
    m_pBoneModify = 0;
}

// 0x001b789c: ZLNKOBJ::~ZLNKOBJ (192 bytes)
ZLNKOBJ::~ZLNKOBJ() {
    CloseObjMatBone();
    if (m_Model) {
        delete m_Model;
    }
    if (m_pPoseAnim) {
        delete m_pPoseAnim;
        m_pPoseAnim = 0;
    }
}

// 0x001b795c: ZLNKOBJ::~ZLNKOBJ (192 bytes)

// 0x001b7a1c: ZLNKOBJ::~ZLNKOBJ (196 bytes)

// 0x001b7ae0: ZLNKOBJ::CalcCenSize (128 bytes)
void ZLNKOBJ::CalcCenSize() {
    ZSTDOBJ::CalcCenSize();
    V3 vSize;
    GetSize(vSize);
    float fMaxSize = ZMAX(vSize[0], vSize[1]);
    fMaxSize = ZMAX(fMaxSize, vSize[2]);
    vSize[2] = vSize[1] = vSize[0] = fMaxSize;
    SetRadius(vlen(vSize) + 1.0f);
    SetSize(vSize);
}

// 0x001b7b60: ZLNKOBJ::CalcTightCenSize (64 bytes)
void ZLNKOBJ::CalcTightCenSize(float *vCenter, float *vSize) const {
    const ZBaseGeom *pBaseGeom = m_pBaseGeom;
    const float *cen = pBaseGeom->m_vCen;
    float cenX = cen[0];
    float cenY = cen[1];
    float cenZ = cen[2];
    zmath::vset(vCenter, cenX, cenY, cenZ);
    const float *size = pBaseGeom->m_vSize;
    float sizeX = size[0];
    float sizeY = size[1];
    float sizeZ = size[2];
    zmath::vset(vSize, sizeX, sizeY, sizeZ);
}

// 0x001b7ba0: ZLNKOBJ::CalcShadowProjectPlane (28 bytes)
void ZLNKOBJ::CalcShadowProjectPlane(float *vTans, const float *mObjectToLight, const float *pObjectToLight) const {
    vTans[0] = 1e38f;
    vTans[1] = 1e38f;
    vTans[2] = 1e38f;
    vTans[3] = 1e38f;
}

// 0x001b7bbc: ZLNKOBJ::CheckLineCollision (52 bytes)
uint32 ZLNKOBJ::CheckLineCollision(float *pTime, const float *vLineStart, const float *vLineDirection) const {
    float vExtendSize[3];
    vreset(vExtendSize);
    return CheckLineCollision(pTime, vLineStart, vLineDirection, vExtendSize);
}

static inline bool HasZeroSize(const SBoneDefinition *pDefinition) {
    return pDefinition->Size[0] == 0.0f && pDefinition->Size[1] == 0.0f && pDefinition->Size[2] == 0.0f;
}

// 0x001b7bf0: ZLNKOBJ::CheckLineCollision (624 bytes)
uint32 ZLNKOBJ::CheckLineCollision(float *pTime, const float *vLineStart, const float *vLineDirection, float *vExtendSize) const {
    const ZBone *pGlobalBones;
    const SBoneDefinition *pBoneDefinition;
    uint32 lBestBoneId;
    V3 v0;
    V3 v1;
    V3 s0;
    lBestBoneId = 0;
    pGlobalBones = m_pBoneModify->GetBones(this);
    pBoneDefinition = GetBoneDefinitions() + 1;
    uint32 a = 1;
    while (a != NumActiveBones()) {
        if (!HasZeroSize(pBoneDefinition)) {
            vmmul(v0, pBoneDefinition->Center, pGlobalBones[a]._Mat);
            vadd(v0, v0, pGlobalBones[a]._Pos);
            vsub(v0, vLineStart, v0);
            if (!vIsZero(&pGlobalBones[a]._Mat[6])) {
                vmtmul(v0, pGlobalBones[a]._Mat);
                vmtmul(v1, vLineDirection, pGlobalBones[a]._Mat);
                s0[0] = vExtendSize[0] + pBoneDefinition->Size[0];
                s0[1] = vExtendSize[1] + pBoneDefinition->Size[1];
                s0[2] = vExtendSize[2] + pBoneDefinition->Size[2];
                float t;
                if (LineVS_AABB(s0, v0, v1, &t) && t < *pTime) {
                    lBestBoneId = pBoneDefinition->Id;
                    *pTime = t;
                }
            }
        }
        a++;
        pBoneDefinition++;
    }
    return lBestBoneId;
}

// 0x001b7e60: ZLNKOBJ::CheckBoxCollision (344 bytes)
uint32 ZLNKOBJ::CheckBoxCollision(const float *mMat, const float *vPos, const float *vBoxSize) const {
    const ZBone *pGlobalBones = m_pBoneModify->GetBones(this);
    const SBoneDefinition *pBoneDefinition = GetBoneDefinitions() + 1;
    uint32 iMostImportantBodyPart = 1000;
    bool bColiHappened = false;

    uint32 a = 1;
    while (a != NumActiveBones()) {
        V3 vLocalBox;
        V3 vBoneSize;
        M33 mLocalBox;

        zmath::vset(vBoneSize, pBoneDefinition->Size[0], pBoneDefinition->Size[1], pBoneDefinition->Size[2]);
        v3copy(vLocalBox, vPos);
        mcpy(mLocalBox, mMat);
        GetLocalMatPos(mLocalBox, vLocalBox);

        if (rectBoxColi2(mLocalBox, vLocalBox, vBoxSize, pGlobalBones[a]._Mat, pGlobalBones[a]._Pos, vBoneSize)) {
            bColiHappened = true;
            if (pBoneDefinition->BodyPart < iMostImportantBodyPart)
                iMostImportantBodyPart = pBoneDefinition->BodyPart;
        }
        pBoneDefinition++;
        a++;
    }

    return bColiHappened ? iMostImportantBodyPart : 0;
}

// 0x001b7fb8: ZLNKOBJ::CopyData (284 bytes)
void ZLNKOBJ::CopyData(const ZGEOM *Source) {
    ZGEOM::CopyData(Source);
    if ((Source->GetObjectId() & m_Mask) != m_Id)
        return;

    const ZLNKOBJ *pSource = static_cast<const ZLNKOBJ *>(Source);
    m_lVariantId = pSource->m_lVariantId;
    m_TemplateNames.Init();
    m_AnimVariations.SetBuffer(pSource->m_AnimVariations.GetBuffer());
    animCollectionName = pSource->animCollectionName;
}

// 0x001b80d4: ZLNKOBJ::PushState (64 bytes)
void ZLNKOBJ::PushState() {
    SetCutSequence(true);
    ResetAllAnimBones();
}

// 0x001b8114: ZLNKOBJ::PopState (64 bytes)
void ZLNKOBJ::PopState() {
    SetCutSequence(false);
    ResetAllAnimBones();
}

// 0x001b8154: ZLNKOBJ::GetAnim (8 bytes)
Animation::Header *ZLNKOBJ::GetAnim(const char *pName) const {
    return 0;
}

// 0x001b815c: ZLNKOBJ::GetAnimVariationHandle (40 bytes)
// A missing template name has no variation; otherwise the name table resolves
// the handle and its boolean result becomes this overload's int result.
int ZLNKOBJ::GetAnimVariationHandle(ZAnimVariationHandle &anim, const char *pName) const {
    if (!pName)
        return 0;

    return m_TemplateNames.FindAnimVariationHandle(anim, pName);
}

// 0x001b8184: ZLNKOBJ::GetAnimVariationHandle (48 bytes)
ZAnimVariationHandle ZLNKOBJ::GetAnimVariationHandle(const char *pName) const {
    ZAnimVariationHandle anim;
    anim.iIndex = -1;
    m_TemplateNames.FindAnimVariationHandle(anim, pName);
    return anim;
}

// 0x001b81b4: ZLNKOBJ::LoadAnimVariationsBuffer (716 bytes)
const char *ZLNKOBJ::LoadAnimVariationsBuffer(const char *pFileName) {
#if defined(OPENBLOOD_TARGET_PS2)
    pFileName = g_pSysInterface->ConvertFileName(pFileName);
#else
    MYSTR ConvertedName = g_pSysInterface->ConvertFileName(pFileName);
    pFileName = ConvertedName;
#endif
    CHUNKFILE *pChunkFile = g_pEngineData->m_pPackedAnims;
    if (!pChunkFile)
        return 0;
    int32 lCount = pChunkFile->ChildCount();
    for (pChunkFile = pChunkFile->FirstChild(); lCount; lCount--) {
        if (pChunkFile->GetName() == ANIMCHUNK_VARIATIONS) {
            char *pData = static_cast<char *>(pChunkFile->Data());
            for (char *p = strchr(const_cast<char *>(pFileName), '\\'); p; p = std::strchr(p, '\\'))
                *p = '/';
            if (stricmpend(pFileName, pData) == 0) {
                int iNameSize = strlen(pData) + 1;
                while (iNameSize & 3)
                    iNameSize++;
                return pData + iNameSize;
            }
        }
        pChunkFile = pChunkFile->Next();
    }
    return 0;
}

// 0x001b8480: ZLNKOBJ::ClassInit (348 bytes)
void ZLNKOBJ::ClassInit() {
    bool b;
    if (!m_pBaseGeom->GetPrimHandle()) {
        ZGEOM::Delete();
        return;
    }
    if (!ResolvePrim(m_pBaseGeom->GetPrimHandle())) {
        ZGEOM::Delete();
        return;
    }
    const TypeID &lObjectId = GetObjectId();
    if (lObjectId != m_Id && !(Parent()->BaseGeom()->m_lControl & BASEGEOM_AutoRoomAssign) && (Parent()->BaseGeom()->m_lControl & BASEGEOM_Dynamic))
        Parent()->SetAutoRoomAssign(true);

    EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
    InitObjMatBone();

    b = EngineGeomControl.GetChangeDetection();
    EngineGeomControl.SetChangeDetection(true);
    EngineGeomControl.GeomMoved(Parent()->BaseGeom());
    EngineGeomControl.SetChangeDetection(b);

    InitAnimSound();
    if (!m_AnimVariations.GetBuffer())
        SetAnimCollectionProperty(animCollectionName);
}

// 0x001b85dc: ZLNKOBJ::PostClassInit (20 bytes)
void ZLNKOBJ::PostClassInit() {
    ZGEOM::PostClassInit();
}

// 0x001b85f0: ZLNKOBJ::HideBone (48 bytes)
bool ZLNKOBJ::HideBone(uint8 lBoneId, bool bHide) {
    ZBaseGeom *pBaseGeom = m_pBaseGeom;
    return m_pBoneModify->HideBone(pBaseGeom, lBoneId, bHide);
}

// 0x001b8620: ZLNKOBJ::ChangeMesh (288 bytes)
bool ZLNKOBJ::ChangeMesh(ZGROUP *pNewMeshGroup) {
    if (pNewMeshGroup && IsGeomType<ZGROUP>(pNewMeshGroup)) {
        ZBaseGeom *pSource = 0;
        for (ZBaseGeom *pGeom = pNewMeshGroup->m_pGroupLast; ForNotGroupsCheck(pGeom); pGeom = pGeom->GetPrev()) {
            if (pGeom && !strncasecmp(pGeom->Name(), "ground", 6)) {
                pSource = pGeom;
                break;
            }
        }
        if (pSource) {
            CopyGeometryFrom(pSource->m_pExtraGeom);
            IsGeomType<ZLNKOBJ>(pSource);
            m_pBaseGeom->CalcMaxMin();
        }
        return true;
    }
    return false;
}

// 0x001b8740: ZLNKOBJ::GetFocusMatPos (20 bytes)
void ZLNKOBJ::GetFocusMatPos(float *m0, float *p0) const {
    ZGEOM::GetMatPos(m0, p0);
}

// 0x001b8754: ZLNKOBJ::GetRootFocusMatPos (80 bytes)
void ZLNKOBJ::GetRootFocusMatPos(float *m0, float *p0) {
    GetFocusMatPos(m0, p0);
    ZGEOM::GetRootMatPos(m0, p0);
}

// 0x001b87a4: ZLNKOBJ::PrintAllBoneNames (8 bytes)
void ZLNKOBJ::PrintAllBoneNames() const {}

// 0x001b87ac: ZLNKOBJ::DisplayBone (8 bytes)
bool ZLNKOBJ::DisplayBone(uint32 lBoneNr, bool bDisplay) { return false; }

// 0x001b87b4: ZLNKOBJ::DisplayAllBones (8 bytes)
void ZLNKOBJ::DisplayAllBones(bool bDisplay) {}

// 0x001b87bc: ZLNKOBJ::GetBoneFromPoint (500 bytes)
int32 ZLNKOBJ::GetBoneFromPoint(const float *p0) const {
    const ZBone *pGlobalBones = m_pBoneModify->GetBones(this);
    const SBoneDefinition *pBoneDefinition = GetBoneDefinitions();
    int32 lBestBone = 0;
    const uint32 lNrBones = NumActiveBones();
    V1 fDist = 1e38f;
    for (uint32 a = 1; a != lNrBones; a++) {
        V3 v0;
        V3 v1;
        V3 s0;
        V3 c0;
        v3copy(c0, pBoneDefinition[a].Center);
        v3copy(s0, pBoneDefinition[a].Size);
        vmmul(v0, c0, pGlobalBones[a]._Mat);
        vadd(v0, v0, pGlobalBones[a]._Pos);
        vsub(v1, p0, v0);
        vmtmul(v1, pGlobalBones[a]._Mat);
        if (ZAbs(v1[0]) < s0[0] && ZAbs(v1[1]) < s0[1] && ZAbs(v1[2]) < s0[2]) {
            fDist = 0.0f;
            lBestBone = a;
        }
        V1 fNewDist = vlen2(v1);
        if (fNewDist <= fDist) {
            fDist = fNewDist;
            lBestBone = a;
        }
    }
    return lBestBone;
}

// 0x001b89b0: ZLNKOBJ::GetBoneNrFromId (96 bytes)
int32 ZLNKOBJ::GetBoneNrFromId(uint8 lBoneId) const {
    if (!lBoneId) {
        return -1;
    }
    const uint8 *pBoneIdToIndex = g_pRenderDll->m_pPrimControl->GetBoneIdToIndexLookup(PrimHandle());
    uint8 lIndex = pBoneIdToIndex[lBoneId];
    return lIndex == eBoneIndexNA ? -1 : lIndex;
}

// 0x001b8a10: ZLNKOBJ::GetBoneNrFromName (164 bytes)
#if !defined(OPENBLOOD_HOST_TEST)
int32 ZLNKOBJ::GetBoneNrFromName(const char *pName) const {
    int32 lBoneNr = 1;
    const SBoneDefinition *pBoneDefinition = GetBoneDefinitions() + 1;
    int32 lNrBones = g_pRenderDll->m_pPrimControl->GetNrBones(PrimHandle());
    while (lBoneNr < lNrBones) {
        if (strcasecmp(pBoneDefinition->Name, pName) == 0) {
            return lBoneNr;
        }
        pBoneDefinition++;
        lBoneNr++;
    }
    return 0;
}
#endif

// 0x001b8ab4: ZLNKOBJ::GetBoneName (68 bytes)
const char *ZLNKOBJ::GetBoneName(int32 lBoneNr) const {
    if (lBoneNr < 0)
        return 0;
    return GetBoneDefinitions()[lBoneNr].Name;
}

// 0x001b8af8: ZLNKOBJ::GetBoneControl (76 bytes)
int32 ZLNKOBJ::GetBoneControl(int32 lBoneNr) const {
    if (!GetGroundAnimation())
        return 0;
    return (GetGroundAnimation()->mode & Animation::eIsControled) ? ANIMCON_Controlled : 0;
}

// 0x001b8b4c: ZLNKOBJ::GetGroundBoneAnimMatPos (76 bytes)
void ZLNKOBJ::GetGroundBoneAnimMatPos(M33 &m0, V3 &p0, Animation::Header *pAnim, float fFrame, bool bMirror) {
    float qGround[4];
    pAnim->GetGround(g_pEngineData->m_AnimationManager, fFrame, qGround, p0, bMirror);
    quattomat(m0, qGround);
}

// 0x001b8b98: ZLNKOBJ::GetGroundBoneDeltaMatPos (604 bytes)
void ZLNKOBJ::GetGroundBoneDeltaMatPos(M33 &mDelta, V3 &vDelta, Animation::Header *pAnim, float fFrameFrom, float fFrameTo) {
    Q4 q0;
    Q4 q1;
    M33 m0;
    M33 m1;
    M33 m10;
    M33 m11;
    V3 p0;
    V3 p1;
    Animation::Manager *manager = g_pEngineData->m_AnimationManager;
    pAnim->GetGround(manager, fFrameFrom, q0, p0, false);
    quattomat(m0, q0);
    tmat(m10, m0);
    pAnim->GetGround(manager, fFrameTo, q1, p1, false);
    quattomat(m1, q1);
    tmat(m11, m1);
    ZMatrixTransform<6>(mDelta, vDelta, m11, p1, m10, p0);
}

// 0x001b8df4: ZLNKOBJ::GetBoneCenSize (36 bytes)
void ZLNKOBJ::GetBoneCenSize(float *vCenter, float *vSize, uint32 lBoneIndex) const {
    m_pBoneModify->GetBoneCenSize(vCenter, vSize, this, lBoneIndex);
}

// 0x001b8e18: ZLNKOBJ::GetBonesCenSize (28 bytes)
void ZLNKOBJ::GetBonesCenSize(float *vCenter, float *vSize) const {
    m_pBoneModify->GetBonesCenSize(vCenter, vSize, this);
}

// 0x001b8e34: ZLNKOBJ::AnimCallBackToId (116 bytes)
int ZLNKOBJ::AnimCallBackToId(ActiveAnimCB cb) {
    if (cb == static_cast<ActiveAnimCB>(&ZLNKOBJ::MetaKeyCallBack))
        return 4;
    if (cb == static_cast<ActiveAnimCB>(&ZLNKOBJ::AnimSoundCallback))
        return 3;
    return ZGEOM::AnimCallBackToId(cb);
}

// 0x001b8ea8: ZLNKOBJ::AnimCallBackFromId (104 bytes)
ZGEOM::ActiveAnimCB ZLNKOBJ::AnimCallBackFromId(int id) {
    switch (id) {
    case 3:
        return static_cast<ActiveAnimCB>(&ZLNKOBJ::AnimSoundCallback);
    case 4:
        return static_cast<ActiveAnimCB>(&ZLNKOBJ::MetaKeyCallBack);
    }
    return ZGEOM::AnimCallBackFromId(id);
}

// 0x001b8f10: ZLNKOBJ::AddMetaKeyCallBacks (216 bytes)
void ZLNKOBJ::AddMetaKeyCallBacks(Animation::ActiveAnimation *pBoneAnim) {
    Animation::ZMetaKey *pMetaData = Animation::manager->GetMetaKeyData(pBoneAnim->header->m_MetaDataOffset);
    uint32 length = Animation::manager->GetMetaKeyDataLength(pBoneAnim->header->m_MetaDataOffset);

    for (uint32 i = 0; i < length; i++) {
        Animation::ZMetaKey &meta = pMetaData[i];
        // MetaKeyCallBack resolves the callback payload from the byte offset of
        // the key inside the meta data block.
        pBoneAnim->AddCallBack(static_cast<float>(meta.lFrame),
            static_cast<ActiveAnimCB>(&ZLNKOBJ::MetaKeyCallBack),
            static_cast<REF>(reinterpret_cast<char *>(&pMetaData[i]) - reinterpret_cast<char *>(pMetaData)), 0, 0);
    }
}

// 0x001b8fe8: ZLNKOBJ::OnMetaKey (8 bytes)
void ZLNKOBJ::OnMetaKey(Animation::ActiveAnimation *pBoneAnim, Animation::ZMetaKey *MetaData, const char *pszMetaDataString) {}

// 0x001b8ff0: ZLNKOBJ::MetaKeyCallBack (148 bytes)
bool ZLNKOBJ::MetaKeyCallBack(Animation::ActiveAnimation *pBoneAnim, float fCallBackStartFrame, float fFrame, REF rGeomRef) {
    char *pMetaKeys = reinterpret_cast<char *>(Animation::manager->GetMetaKeyData(pBoneAnim->header->m_MetaDataOffset));
    Animation::ZMetaKey *pMetaKey = reinterpret_cast<Animation::ZMetaKey *>(pMetaKeys + rGeomRef);
    const char *pMetaString = pMetaKey->lValue == METAKEY_String ? pMetaKey->GetString() : "";
    OnMetaKey(pBoneAnim, pMetaKey, pMetaString);
    return true;
}

// 0x001b9084: ZLNKOBJ::UpdatePoseAnimation (112 bytes)
bool ZLNKOBJ::UpdatePoseAnimation() {
    if (!m_pPoseAnim)
        return false;

    if (m_pPoseAnim->UpdateFrame())
        return true;

    delete m_pPoseAnim;
    m_pPoseAnim = 0;
    return false;
}

// 0x001b90f4: ZLNKOBJ::ResetFrameAnims (60 bytes)
void ZLNKOBJ::ResetFrameAnims() {
    m_Model->PostAnim(g_pSysInterface->DeltaFrameTime);
    m_FramesReset = true;
}

// 0x001b9130: ZLNKOBJ::UpdateAnimationsAndGroundLink (1460 bytes)
bool ZLNKOBJ::UpdateAnimationsAndGroundLink(float deltaFrameTime) {
    bool bAnimated = true;
    if (deltaFrameTime < 0.0f)
        deltaFrameTime = g_pSysInterface->DeltaFrameTime;
    Animation::Manager *manager = g_pEngineData->m_AnimationManager;
    Animation::ActiveAnimation *groundAnim = 0;
    if (m_Model) {
        if (!m_FramesReset)
            m_Model->PostAnim(deltaFrameTime);
        m_FramesReset = false;
        for (int32 c = 0; c < 4; c++) {
            int32 pmode = m_Model->m_ActiveAnims[c].mode & Animation::ePlayMode;
            if (pmode == Animation::eStopped || pmode == Animation::eFrame)
                continue;
            if (m_Model->m_ActiveAnims[c].mode & Animation::ePaused)
                continue;
            if (m_Model->m_ActiveAnims[c].frame < m_Model->m_ActiveAnims[c].endFrame) {
                float frame = m_Model->m_ActiveAnims[c].frame
                    + m_Model->m_ActiveAnims[c].deltaframe * deltaFrameTime;
                m_Model->m_ActiveAnims[c].frame = frame;
                if (frame > m_Model->m_ActiveAnims[c].endFrame)
                    m_Model->m_ActiveAnims[c].frame = m_Model->m_ActiveAnims[c].endFrame;
            } else {
                m_Model->m_ActiveAnims[c].frame = m_Model->m_ActiveAnims[c].frame
                    + m_Model->m_ActiveAnims[c].deltaframe * deltaFrameTime;
            }
            m_Model->m_ActiveAnims[c].UpdateCallBacks();
            if (m_Model->m_ActiveAnims[c].frame > m_Model->m_ActiveAnims[c].endFrame) {
                bool bUpperBody = m_Model->m_ActiveAnims[c].header->m_Mask & Animation::HEADERMASK_UpperBody;
                StopAnimSound(!bUpperBody, m_Model->m_ActiveAnims[c].sequenceId, false);
                if (pmode == Animation::eOnce) {
                    int32 mode = m_Model->m_ActiveAnims[c].mode;
                    m_Model->m_ActiveAnims[c].mode = mode & ~Animation::eOnce;
                    int32 lGroundMode = mode & (Animation::eFullBody | Animation::eMoveGround);
                    bool bSendMessage = m_Status == STATUS_OK;
                    if (lGroundMode == (Animation::eFullBody | Animation::eMoveGround))
                        groundAnim = &m_Model->m_ActiveAnims[c];
                    if (bSendMessage) {
                        zmsg_lnkanimend message;
                        message.id = m_Model->m_ActiveAnims[c].sequenceId;
                        SendCommand(ZMSG_LnkAnimEnd, &message, 0);
                    }
                    AnimEnd(&m_Model->m_ActiveAnims[c], Control());
                    m_Model->m_ActiveAnims[c].Destroy(false);
                } else if (pmode == Animation::eLoop) {
                    bool bUpperBody = m_Model->m_ActiveAnims[c].header->m_Mask & Animation::HEADERMASK_UpperBody;
                    StartAnimSound(m_Model->m_ActiveAnims[c].header->m_SoundIndex, !bUpperBody,
                        &m_Model->m_ActiveAnims[c], 0.0f, false,
                        m_Model->m_ActiveAnims[c].sequenceId);
                    m_Model->m_ActiveAnims[c].frame = m_Model->m_ActiveAnims[c].startFrame
                        + fast_mod(m_Model->m_ActiveAnims[c].frame - m_Model->m_ActiveAnims[c].startFrame,
                            m_Model->m_ActiveAnims[c].endFrame - m_Model->m_ActiveAnims[c].startFrame);
                    m_QGroundAnimCurrent.m_OffsetQuat[0] = 0.0f;
                    m_QGroundAnimCurrent.m_OffsetQuat[1] = 0.0f;
                    m_QGroundAnimCurrent.m_OffsetQuat[2] = 0.0f;
                    m_QGroundAnimCurrent.m_OffsetQuat[3] = 1.0f;
                    vreset(m_QGroundAnimCurrent.m_OffsetPos);
                } else {
                    ZDebugBreak();
                }
            }
        }
    }
    UpdatePoseAnimation();
    Animation::ActiveAnimation *pBoneAnim = GetGroundAnimation();
    if (!pBoneAnim)
        pBoneAnim = groundAnim;
    if (!pBoneAnim || !(pBoneAnim->mode & (Animation::eAnimDest | Animation::eMoveGround))) {
        vreset(m_Ground._Pos);
        mreset(m_Ground._Mat);
        bAnimated = false;
    } else {
        bool bMirror = (pBoneAnim->mode & Animation::eMirror) != 0;
        float frame = pBoneAnim->frame;
        frame = frame < pBoneAnim->endFrame ? frame : pBoneAnim->endFrame;
        ZDeltaBone groundmove;
        ZDeltaBone ground;
        pBoneAnim->header->GetGround(manager, frame, ground.m_OffsetQuat, ground.m_OffsetPos, bMirror);
        if (pBoneAnim->mode & Animation::eAnimDest) {
            float t;
            if (m_GroundAnimDestEndFrame <= frame) {
                m_GroundAnimDestStartFrame = m_GroundAnimDestEndFrame;
                m_GroundAnimDestEndFrame = pBoneAnim->endFrame;
                t = 1.0f;
            } else {
                t = (frame - m_GroundAnimDestStartFrame)
                    / (m_GroundAnimDestEndFrame - m_GroundAnimDestStartFrame);
            }
            ZDeltaBone Dj;
            Q4 unitq;
            vset4(unitq, 0.0f, 0.0f, 0.0f, 1.0f);
            ZDeltaBone oldt;
            ZDeltaBone newt;
            qpul(Dj.m_OffsetQuat, unitq, m_QGroundAnimDest.m_OffsetQuat, t);
            vscalar(Dj.m_OffsetPos, m_QGroundAnimDest.m_OffsetPos, t);
            QTransform(oldt, m_QGroundAnimCurrent, m_QGroundAnimDestOld);
            QTransform(newt, ground, Dj);
            QGetTransform(groundmove, oldt, newt);
            m_QGroundAnimDestOld = Dj;
            m_QGroundAnimCurrent = ground;
            if (t == 1.0f) {
                m_QGroundAnimDest.m_OffsetQuat[0] = 0.0f;
                m_QGroundAnimDest.m_OffsetQuat[1] = 0.0f;
                m_QGroundAnimDest.m_OffsetQuat[2] = 0.0f;
                m_QGroundAnimDest.m_OffsetQuat[3] = 1.0f;
                vreset(m_QGroundAnimDest.m_OffsetPos);
                m_QGroundAnimDestOld = m_QGroundAnimDest;
            }
        } else {
            QGetTransform(groundmove, m_QGroundAnimCurrent, ground);
            m_QGroundAnimCurrent = ground;
        }
        quattomat(m_Ground._Mat, groundmove.m_OffsetQuat);
        v3copy(m_Ground._Pos, groundmove.m_OffsetPos);
    }
    m_pBoneModify->Update(this, m_Ground._Mat, m_Ground._Pos);
    return bAnimated;
}

// 0x001b96e4: ZLNKOBJ::SetBoneFrameBlend (844 bytes)
Animation::ActiveAnimation *ZLNKOBJ::SetBoneFrameBlend(Animation::Header *pAnimHeader, V1 fFrameTime, V1 fBlendPrc, bool bRealFrame, uint32 lControl) {
    if (!pAnimHeader)
        return 0;

    if (!bRealFrame) {
        if (fFrameTime != 1.0f)
            fFrameTime = fast_mod(fFrameTime, 1.0f);
        fFrameTime *= static_cast<float>(pAnimHeader->m_Frames - 1);
    }

    if (pAnimHeader->m_RealFPS != 25) {
        fFrameTime *= 25.0f / static_cast<float>(pAnimHeader->m_RealFPS);
        fFrameTime = fFrameTime < static_cast<float>(pAnimHeader->m_Frames - 1) ? fFrameTime : static_cast<float>(pAnimHeader->m_Frames - 1);
    }

    m_Model->m_Animated = true;

    fFrameTime = fFrameTime >= 0.0f ? (static_cast<float>(pAnimHeader->m_Frames - 1) < fFrameTime ? static_cast<float>(pAnimHeader->m_Frames - 1) : fFrameTime) : 0.0f;

    if (m_Model) {

        int slot = 0;
        m_Model->m_Animated = true;

        for (; slot < 4; slot++) {
            int32 lPlayMode = m_Model->m_ActiveAnims[slot].mode & Animation::ePlayMode;
            if (!lPlayMode)
                break;
            if (lPlayMode != Animation::eFrame)
                continue;
            if (m_Model->m_ActiveAnims[slot].header == pAnimHeader)
                break;
        }
        if (slot == 4)
            return 0;

        int prio = (lControl & ANIMCON_Priority2) ? Animation::ePrio2 : Animation::ePrio0;
        m_Model->m_ActiveAnims[slot].header = pAnimHeader;
        m_Model->m_ActiveAnims[slot].frame = fFrameTime;
        m_Model->m_ActiveAnims[slot].deltaframe = 25.0f;
        m_Model->m_ActiveAnims[slot].mode = prio | Animation::eFrame;
        if (!(pAnimHeader->m_OldControl & Animation::OLDCONTROL_UpperBody)) {
            m_Model->m_ActiveAnims[slot].mode = prio | Animation::eFullBody | Animation::eFrame;
            m_Model->m_LastFullBody.m_Id = Animation::ToIndex(pAnimHeader);
            m_Model->m_LastFullBody.m_Mirrored = (lControl & ANIMCON_Mirror) != 0;
            m_Model->m_LastUpperBody.m_Id = -1;
        } else {
            m_Model->m_LastUpperBody.m_Id = Animation::ToIndex(pAnimHeader);
            m_Model->m_LastUpperBody.m_Mirrored = (lControl & ANIMCON_Mirror) != 0;
        }
        if (lControl & ANIMCON_Mirror)
            m_Model->m_ActiveAnims[slot].mode |= Animation::eMirror;
        if (lControl & ANIMCON_Locomotion)
            m_Model->m_ActiveAnims[slot].mode |= Animation::eFromLocomotionSystem;

        m_Model->m_ActiveAnims[slot].blend = fBlendPrc * 25.0f;
        m_Model->m_ActiveAnims[slot].startFrame = 0.0f;
        m_Model->m_ActiveAnims[slot].endFrame = static_cast<float>(pAnimHeader->m_Frames - 1);
        m_Model->m_ActiveAnims[slot].sequenceId = -1;

        if (!(lControl & ANIMCON_CustomBlend)) {
            float blend;
            if (lControl & ANIMCON_Locomotion) {
                blend = pAnimHeader->m_BlendFrames;
            } else {
                blend = pAnimHeader->m_BlendFrames > 8.0f ? pAnimHeader->m_BlendFrames : 8.0f;
            }
            m_Model->m_ActiveAnims[slot].blend = blend;
        }
        if (lControl & ANIMCON_NoBlend)
            m_Model->m_ActiveAnims[slot].blend = 0.0f;
        return &m_Model->m_ActiveAnims[slot];
    }
    return 0;
}

// 0x001b9a30: ZLNKOBJ::SetDualFrame (348 bytes)
void ZLNKOBJ::SetDualFrame(Animation::Header *pAnimHeader1, V1 fFramePrc1, Animation::Header *pAnimHeader2, V1 fFramePrc2, V1 fFrame12BlendPrc, float fBlendPrc) {
    fFramePrc1 *= static_cast<float>(pAnimHeader1->m_Frames - 1);
    fFramePrc2 *= static_cast<float>(pAnimHeader2->m_Frames - 1);

    if (m_Model) {
        m_Model->m_Animated = true;

        int slot = 0;
        for (; slot < 3; slot++)
            if (!(m_Model->m_ActiveAnims[slot].mode & Animation::ePlayMode) && !(m_Model->m_ActiveAnims[slot + 1].mode & Animation::ePlayMode))
                break;
        if (slot >= 3)
            return;

        m_Model->m_ActiveAnims[slot].header = pAnimHeader1;
        m_Model->m_ActiveAnims[slot].frame = fFramePrc1;
        m_Model->m_ActiveAnims[slot].deltaframe = 25.0f;
        m_Model->m_ActiveAnims[slot].mode = Animation::ePrio2 | Animation::eDualFrame | Animation::eFrame;
        if (!(pAnimHeader1->m_OldControl & Animation::OLDCONTROL_UpperBody))
            m_Model->m_ActiveAnims[slot].mode = Animation::ePrio2 | Animation::eFullBody | Animation::eDualFrame | Animation::eFrame;
        m_Model->m_ActiveAnims[slot].blend = fBlendPrc;
        m_Model->m_ActiveAnims[slot].startFrame = 0.0f;
        m_Model->m_ActiveAnims[slot].endFrame = static_cast<float>(pAnimHeader1->m_Frames - 1);
        m_Model->m_ActiveAnims[slot].sequenceId = -1;

        slot++;
        Animation::Header *const &pSecondHeader = pAnimHeader2;
        m_Model->m_ActiveAnims[slot].header = pSecondHeader;
        m_Model->m_ActiveAnims[slot].frame = fFramePrc2;
        m_Model->m_ActiveAnims[slot].deltaframe = 25.0f;
        m_Model->m_ActiveAnims[slot].mode = Animation::ePrio2 | Animation::eFrame;
        if (!(pAnimHeader1->m_OldControl & Animation::OLDCONTROL_UpperBody))
            m_Model->m_ActiveAnims[slot].mode = Animation::ePrio2 | Animation::eFullBody | Animation::eFrame;
        m_Model->m_ActiveAnims[slot].blend = fFrame12BlendPrc;
        m_Model->m_ActiveAnims[slot].startFrame = 0.0f;
        m_Model->m_ActiveAnims[slot].endFrame = static_cast<float>(pSecondHeader->m_Frames - 1);
        m_Model->m_ActiveAnims[slot].sequenceId = -1;
    }
}

// 0x001b9b8c: ZLNKOBJ::AnimEnd (8 bytes)
void ZLNKOBJ::AnimEnd(Animation::ActiveAnimation *pBoneAnim, int32 lControl) {}

// 0x001b9b94: ZLNKOBJ::GetActiveAnimDestination (452 bytes)
bool ZLNKOBJ::GetActiveAnimDestination(float *m, float *v) {
    ZDeltaBone groundmove;
    ZDeltaBone ground;
    ZDeltaBone Dj;
    ZDeltaBone oldt;
    ZDeltaBone newt;
    ZBone m_Ground;
    V3 vCurPos;

    if (m_GroundAnimDestStartFrame == -1.0f)
        return false;

    Animation::ActiveAnimation *pBoneAnim = GetGroundAnimation();
    if (!pBoneAnim || !(pBoneAnim->mode & (Animation::eAnimDest | Animation::eMoveGround)))
        return false;
    float frame = m_GroundAnimDestEndFrame;
    Animation::Manager *manager = g_pEngineData->m_AnimationManager;
    pBoneAnim->header->GetGround(manager, frame, ground.m_OffsetQuat, ground.m_OffsetPos,
        (pBoneAnim->mode & Animation::eMirror) != 0);
    v4copy(Dj.m_OffsetQuat, m_QGroundAnimDest.m_OffsetQuat);
    v3copy(Dj.m_OffsetPos, m_QGroundAnimDest.m_OffsetPos);
    QTransform(oldt, m_QGroundAnimCurrent, m_QGroundAnimDestOld);
    QTransform(newt, ground, Dj);
    QGetTransform(groundmove, oldt, newt);
    quattomat(m_Ground._Mat, groundmove.m_OffsetQuat);
    v3copy(m_Ground._Pos, groundmove.m_OffsetPos);
    GetRootTM(m, vCurPos);
    vmmul(v, m_Ground._Pos, m);
    vadd(v, v, vCurPos);
    mmmul(m, m_Ground._Mat);
    return true;
}

// 0x001b9d58: ZLNKOBJ::SetActiveAnimDestination (404 bytes)
bool ZLNKOBJ::SetActiveAnimDestination(const float *m0, const float *p0, float fFrameNr) {
    M33 m;
    ZDeltaBone ground2;
    ZDeltaBone destposition;
    ZDeltaBone position;
    ZDeltaBone groundmove;
    ZDeltaBone destmove;

    Animation::ActiveAnimation *pBoneAnim = GetGroundAnimation();
    if (!pBoneAnim)
        return false;
    Animation::Manager *manager = g_pEngineData->m_AnimationManager;
    float frame = pBoneAnim->frame;
    m_GroundAnimDestStartFrame = frame;
    m_GroundAnimDestEndFrame = frame + fFrameNr;
    if (pBoneAnim->endFrame < m_GroundAnimDestEndFrame)
        m_GroundAnimDestEndFrame = pBoneAnim->endFrame;
    bool bMirror = (pBoneAnim->mode & Animation::eMirror) != 0;
    pBoneAnim->header->GetGround(manager, m_GroundAnimDestEndFrame, ground2.m_OffsetQuat,
        ground2.m_OffsetPos, bMirror);
    mattoquat(destposition.m_OffsetQuat, m0);
    v3copy(destposition.m_OffsetPos, p0);
    GetRootTM(m, position.m_OffsetPos);
    mattoquat(position.m_OffsetQuat, m);
    QGetTransform(groundmove, m_QGroundAnimCurrent, ground2);
    QGetTransform(destmove, position, destposition);
    QGetTransform(m_QGroundAnimDest, groundmove, destmove);
    m_QGroundAnimDestOld.m_OffsetQuat[0] = 0.0f;
    m_QGroundAnimDestOld.m_OffsetQuat[1] = 0.0f;
    m_QGroundAnimDestOld.m_OffsetQuat[2] = 0.0f;
    m_QGroundAnimDestOld.m_OffsetQuat[3] = 1.0f;
    vreset(m_QGroundAnimDestOld.m_OffsetPos);
    pBoneAnim->mode |= Animation::eAnimDest;
    return true;
}

// 0x001b9eec: ZLNKOBJ::AttachBaseGeomToBone (28 bytes)
bool ZLNKOBJ::AttachBaseGeomToBone(const ZBaseGeom *pBaseGeom, uint32 lBoneId, const float *mOffset, const float *vOffset) {
    return m_pBoneModify->AttachBaseGeomToBone(pBaseGeom, lBoneId, mOffset, vOffset);
}

// 0x001b9f08: ZLNKOBJ::DetachBaseGeomFromBone (24 bytes)
void ZLNKOBJ::DetachBaseGeomFromBone(const ZBaseGeom *pBaseGeom, uint32 lBoneId) {
    m_pBoneModify->DetachBaseGeomFromBone(pBaseGeom, lBoneId);
}

// 0x001b9f20: ZLNKOBJ::GetAttachedBaseGeomBoneId (24 bytes)
uint32 ZLNKOBJ::GetAttachedBaseGeomBoneId(const ZBaseGeom *pBaseGeom) {
    return m_pBoneModify->GetAttachedBaseGeomBoneId(pBaseGeom);
}

// 0x001b9f38: ZLNKOBJ::GetAttachedGeomMatPos (48 bytes)
bool ZLNKOBJ::GetAttachedGeomMatPos(const ZBaseGeom *pBaseGeom, float *m0, float *p0) const {
    return m_pBoneModify->FindAttachedGeomMatPos(m0, p0, pBaseGeom, this);
}

// 0x001b9f68: ZLNKOBJ::UpdateGeometry (8 bytes)
void ZLNKOBJ::UpdateGeometry(bool bUpdateAnims) {}

// 0x001b9f70: ZLNKOBJ::ResetInactiveBones (8 bytes)
void ZLNKOBJ::ResetInactiveBones() {}

// 0x001b9f78: ZLNKOBJ::ResetAllAnimBones (8 bytes)
void ZLNKOBJ::ResetAllAnimBones() {}

// 0x001b9f80: ZLNKOBJ::ExecuteCallBack (12 bytes)
void ZLNKOBJ::ExecuteCallBack(const char *pAnimName) {
    ZDebugBreak();
}

// 0x001b9f8c: ZLNKOBJ::GetBoneDefinitions (52 bytes)
const SBoneDefinition *ZLNKOBJ::GetBoneDefinitions() const {
    return g_pRenderDll->m_pPrimControl->GetBoneDefinitions(PrimHandle());
}

// 0x001b9fc0: ZLNKOBJ::GetGlobalPrimBones (52 bytes)
const ZBone *ZLNKOBJ::GetGlobalPrimBones() const {
    return reinterpret_cast<const ZBone *>(g_pRenderDll->m_pPrimControl->GetGlobalPrimBones(PrimHandle()));
}

// 0x001b9ff4: ZLNKOBJ::GetOrigLocalBones (52 bytes)
const ZBone *ZLNKOBJ::GetOrigLocalBones() const {
    return reinterpret_cast<const ZBone *>(g_pRenderDll->m_pPrimControl->GetLocalPrimBones(PrimHandle()));
}

// 0x001ba028: ZLNKOBJ::NumActiveBones (12 bytes)
uint32 ZLNKOBJ::NumActiveBones() const {
    return m_pBoneModify->NumActiveBones();
}

// 0x001ba034: ZLNKOBJ::InitObjMatBone (196 bytes)
void ZLNKOBJ::InitObjMatBone() {
    uint32 lNrBones = g_pRenderDll->m_pPrimControl->GetNrBones(PrimHandle());
    m_pBoneModify = g_pRenderDll->CreateBoneModifier(lNrBones);
    m_pMotions2 = new ActBoneMotion2[lNrBones];
    memset(m_pMotions2, 0, lNrBones * sizeof(ActBoneMotion2));
    const ZBone *pBones = m_pBoneModify->GetBones(this);
    SetDefaultBones(pBones, GetBoneDefinitions());
}

// 0x001ba0f8: ZLNKOBJ::GetDefaultBones (1024 bytes)
void ZLNKOBJ::GetDefaultBones(ZBone *pBones, uint32 lFirstBoneNum) const {
    ZBone *pCurrentBone;
    const SBoneDefinition *pBoneDefinition = GetBoneDefinitions();
    const ZBone *pFigureBones = GetOrigLocalBones();
    if (lFirstBoneNum == 0) {
        lFirstBoneNum = 1;
        mreset(pBones->_Mat);
        vsetzero(pBones->_Pos);
    }
    pBoneDefinition += lFirstBoneNum;
    pCurrentBone = pBones + lFirstBoneNum;
    pFigureBones += lFirstBoneNum;
    int32 mxb = NumActiveBones() < m_pMotions2BoneCount ? NumActiveBones() : m_pMotions2BoneCount;
    for (uint32 a = lFirstBoneNum; a < mxb; a++) {
        Q4 q0;
        if (!m_pMotions2[a].m_PackedQuat) {
            mreset(pCurrentBone->_Mat);
        } else {
            q0[0] = m_pMotions2[a]._DefaultLocalQuat[0] / 112.0f;
            q0[1] = m_pMotions2[a]._DefaultLocalQuat[1] / 112.0f;
            q0[2] = m_pMotions2[a]._DefaultLocalQuat[2] / 112.0f;
            q0[3] = m_pMotions2[a]._DefaultLocalQuat[3] / 112.0f;
            qnorm(q0);
            quattomat(pCurrentBone->_Mat, q0);
        }
        if (m_Model->m_BlendBones) {
            static uint32 xtra = *reinterpret_cast<const uint32 *>("xtra");
            if (*reinterpret_cast<const uint32 *>(pBoneDefinition->Name) != xtra
                && ((pBoneDefinition->Name[0] | 0x20) != 'f'
                    || (pBoneDefinition->Name[1] | 0x20) != 'a'
                    || pBoneDefinition->Name[2] != '_'))
                vset4(m_Model->m_BlendBones[a].m_Quat, q0[0], q0[1], q0[2], q0[3]);
        }
        const ZBone *pParentBone = &pBones[pBoneDefinition->lPrevBoneNr];
        if (pBoneDefinition->lPrevBoneNr) {
            mmmul(pCurrentBone->_Mat, pParentBone->_Mat);
            v3copy(pCurrentBone->_Pos, pFigureBones->_Pos);
            vmmul(pCurrentBone->_Pos, pParentBone->_Mat);
            vadd(pCurrentBone->_Pos, pParentBone->_Pos);
        } else {
            v3copy(pCurrentBone->_Pos, pFigureBones->_Pos);
        }
        pCurrentBone++;
        pBoneDefinition++;
        pFigureBones++;
    }
    Animation::ZAngelBone *angel = reinterpret_cast<Animation::ZAngelBone *>(const_cast<float *>(
        g_pRenderDll->m_pPrimControl->GetLocalPrimBonesQuats(PrimHandle())));
    const SBoneDefinition *pBoneDefinition2 = GetBoneDefinitions();
    int32 c = lFirstBoneNum < static_cast<uint32>(mxb) ? mxb : lFirstBoneNum;
    for (; c < NumActiveBones(); c++) {
        quattomat(pBones[c]._Mat, angel[c].m_Quat);
        v3copy(pBones[c]._Pos, angel[c].m_Pos);
        const ZBone *pParentBone = &pBones[pBoneDefinition2[c].lPrevBoneNr];
        mmmul(pBones[c]._Mat, pParentBone->_Mat);
        vmmul(pBones[c]._Pos, pParentBone->_Mat);
        vadd(pBones[c]._Pos, pParentBone->_Pos);
    }
}

// 0x001ba4f8: ZLNKOBJ::SetDefaultBones (364 bytes)
void ZLNKOBJ::SetDefaultBones(const ZBone *pBones, const SBoneDefinition *pBoneDefinition) {
    M33 mLocal;
    Q4 q0;
    char szDebugText[128];
    const ZBone *pCurrentBone = pBones;

    for (uint32 a = 1; a < NumActiveBones(); a++) {
        pBones++;
        pBoneDefinition++;
        const ZBone *pParentBone = pCurrentBone + pBoneDefinition->lPrevBoneNr;
        if (pBoneDefinition->lPrevBoneNr) {
            mcpy(mLocal, pBones->_Mat);
            mmtmul(mLocal, pParentBone->_Mat);
        } else {
            mcpy(mLocal, pBones->_Mat);
        }
        mattoquat(q0, mLocal);
        m_pMotions2[a]._DefaultLocalQuat[0] = static_cast<int8>(q0[0] * 112.0f);
        m_pMotions2[a]._DefaultLocalQuat[1] = static_cast<int8>(q0[1] * 112.0f);
        m_pMotions2[a]._DefaultLocalQuat[2] = static_cast<int8>(q0[2] * 112.0f);
        m_pMotions2[a]._DefaultLocalQuat[3] = static_cast<int8>(q0[3] * 112.0f);
        if (!m_pMotions2[a].m_PackedQuat)
            m_pMotions2[a]._DefaultLocalQuat[3] = 0x70;
    }

    m_pMotions2BoneCount = NumActiveBones();
}

// 0x001ba664: ZLNKOBJ::GetBoneMatPos (32 bytes)
void ZLNKOBJ::GetBoneMatPos(float *m0, float *p0, uint32 lBoneId) const {
    m_pBoneModify->GetBoneMatPos(m0, p0, lBoneId, this, 0);
}

// 0x001ba684: ZLNKOBJ::CloseObjMatBone (84 bytes)
void ZLNKOBJ::CloseObjMatBone() {
    delete m_pMotions2;
    m_pMotions2 = 0;
    delete m_pBoneModify;
    m_pBoneModify = 0;
}

// 0x001ba6d8: ZLNKOBJ::CopyGeometryFrom (564 bytes)
void ZLNKOBJ::CopyGeometryFrom(uint32 lNewPrim) {
    const uint8 *pOldBoneIdToIndexLookup;
    ActBoneMotion2 *pOldMotions2;
    uint32 lNrBones;
    const uint8 *pNewBoneIdToIndexLookup;
    const SBoneDefinition *pNewBoneDefinition;
    const ZBone *pGlobalBones;

    if (m_pBaseGeom->m_lDrawId) {
        SetDefaultBones(m_pBoneModify->GetBones(this), GetBoneDefinitions());
    }
    pOldBoneIdToIndexLookup = g_pRenderDll->m_pPrimControl->GetBoneIdToIndexLookup(PrimHandle());
    pOldMotions2 = m_pMotions2;
    NumActiveBones();
    lNrBones = g_pRenderDll->m_pPrimControl->GetNrBones(lNewPrim);
    m_pBoneModify->SetNumActiveBones(lNrBones);
    pNewBoneIdToIndexLookup = g_pRenderDll->m_pPrimControl->GetBoneIdToIndexLookup(lNewPrim);
    pNewBoneDefinition = g_pRenderDll->m_pPrimControl->GetBoneDefinitions(lNewPrim);
    pGlobalBones = reinterpret_cast<const ZBone *>(g_pRenderDll->m_pPrimControl->GetGlobalPrimBones(lNewPrim));
    m_pMotions2 = new ActBoneMotion2[lNrBones];
    memset(m_pMotions2, 0, lNrBones * sizeof(ActBoneMotion2));
    SetDefaultBones(pGlobalBones, g_pRenderDll->m_pPrimControl->GetBoneDefinitions(lNewPrim));
    for (uint32 i = 0; i != lNrBones; i++) {
        uint8 lBoneId = pNewBoneDefinition[i].Id;
        uint8 lOldIndex = pOldBoneIdToIndexLookup[lBoneId];
        uint8 lNewIndex = pNewBoneIdToIndexLookup[lBoneId];
        if (lOldIndex != eBoneIndexNA)
            m_pMotions2[lNewIndex].m_PackedQuat = pOldMotions2[lOldIndex].m_PackedQuat;
    }
    m_pBaseGeom->SetPrim(lNewPrim);
    m_pBoneModify->PrimChanged(lNewPrim);
    m_Model->m_Valid = false;
    m_Model->m_Bones = 0;
    m_Model->m_PoseWeights = 0;
    m_Model->m_StateBlending = 0;
    m_Model->m_BlendBones = 0;
    m_Model->m_State = 0;
    delete pOldMotions2;
}

// 0x001ba90c: ZLNKOBJ::CopyGeometryFrom (40 bytes)
void ZLNKOBJ::CopyGeometryFrom(ZGEOM *pZGeom) {
    CopyGeometryFrom(pZGeom->PrimHandle());
}

// 0x001ba934: ZLNKOBJ::IsAnimationRunning (32 bytes)
bool ZLNKOBJ::IsAnimationRunning(int animId) {
    return GetActiveAnimation(animId) != 0;
}

// 0x001ba954: ZLNKOBJ::GetActiveAnimation (84 bytes)
Animation::ActiveAnimation *ZLNKOBJ::GetActiveAnimation(int animId) {
    for (int i = 0; i < 4; i++) {
        int playMode = m_Model->m_ActiveAnims[i].mode & Animation::ePlayMode;
        if (playMode != Animation::eStopped && playMode != Animation::eFrame && m_Model->m_ActiveAnims[i].sequenceId == animId)
            return &m_Model->m_ActiveAnims[i];
    }
    return 0;
}

// 0x001ba9a8: ZLNKOBJ::GetActiveAnimation (88 bytes)
Animation::ActiveAnimation *ZLNKOBJ::GetActiveAnimation(Animation::Header *pAnim) {
    for (int i = 0; i < 4; i++) {
        int playMode = m_Model->m_ActiveAnims[i].mode & Animation::ePlayMode;
        if (playMode != Animation::eStopped && playMode != Animation::eFrame && m_Model->m_ActiveAnims[i].header == pAnim)
            return &m_Model->m_ActiveAnims[i];
    }
    return 0;
}

// 0x001baa00: ZLNKOBJ::GetGroundAnimation (116 bytes)
Animation::ActiveAnimation *ZLNKOBJ::GetGroundAnimation() const {
    if (!m_Model)
        return 0;

    for (int i = 0; i < 4; i++) {
        int mode = m_Model->m_ActiveAnims[i].mode;
        int playMode = mode & Animation::ePlayMode;
        int moveGround = mode & Animation::eFullBody;
        if ((playMode == Animation::eLoop || playMode == Animation::eOnce) && moveGround) {
            if (m_Model->m_ActiveAnims[i].header->m_Mask & Animation::HEADERMASK_GroundAnimated)
                return &m_Model->m_ActiveAnims[i];
        }
    }
    return 0;
}

// 0x001baa74: ZLNKOBJ::GroundAnimated (112 bytes)
bool ZLNKOBJ::GroundAnimated() const {
    Animation::ActiveAnimation *pBoneAnim = GetGroundAnimation();
    Animation::Manager *manager = g_pEngineData->m_AnimationManager;
    if (!pBoneAnim)
        return false;

    if (pBoneAnim->mode & Animation::eAnimDest)
        return true;

    if (!(pBoneAnim->header->m_Mask & Animation::HEADERMASK_UpperBody)
        && pBoneAnim->header->HasBone(manager, Animation::Ground))
        return true;

    return false;
}

// 0x001baae4: ZLNKOBJ::CheckActiveAnim (88 bytes)
bool ZLNKOBJ::CheckActiveAnim(Animation::Header *pAnimHeader, int32 lBoneNr) {
    if (!m_Model)
        return false;

    for (int i = 0; i < 4; i++) {
        if ((m_Model->m_ActiveAnims[i].mode & Animation::ePlayMode) != Animation::eStopped && m_Model->m_ActiveAnims[i].header == pAnimHeader)
            return true;
    }
    return false;
}

// 0x001bab3c: ZLNKOBJ::StopAllAnims (316 bytes)
void ZLNKOBJ::StopAllAnims(bool bOnlyFullBody) {
    if (!m_Model)
        return;

    for (int32 c = 0; c < 4; c++) {
        int32 mode = m_Model->m_ActiveAnims[c].mode;
        if ((mode & Animation::ePlayMode) == Animation::eOnce || (mode & Animation::ePlayMode) == Animation::eLoop) {
            if ((mode & Animation::eFullBody) || !bOnlyFullBody) {
                int32 lControl = m_pBaseGeom->m_lControl;
                AnimEnd(&m_Model->m_ActiveAnims[c], lControl);
                zmsg_lnkanimend message;
                bool bSendMessage = m_Status == STATUS_OK;
                if (bSendMessage) {
                    message.id = m_Model->m_ActiveAnims[c].sequenceId;
                    SendCommand(ZMSG_LnkAnimEnd, &message, 0);
                }
                m_Model->m_ActiveAnims[c].Destroy(true);
                m_Model->m_ActiveAnims[c].mode = 0;
                bool bMirrored = (m_Model->m_ActiveAnims[c].header->m_Mask & Animation::HEADERMASK_UpperBody) != 0;
                StopAnimSound(!bMirrored, 0, 0);
            }
        }
    }
}

// 0x001bac78: ZLNKOBJ::StopUBAnims (200 bytes)
void ZLNKOBJ::StopUBAnims() {
    if (m_Model) {
        for (int i = 0; i < 4; ++i) {
            int mode = m_Model->m_ActiveAnims[i].mode;
            int playMode = mode & Animation::ePlayMode;
            int moveGround = mode & Animation::eFullBody;
            if ((playMode == Animation::eOnce || playMode == Animation::eLoop) && !moveGround) {
                m_Model->m_ActiveAnims[i].Destroy(true);
                m_Model->m_ActiveAnims[i].mode = Animation::eStopped;
                bool upperBody = m_Model->m_ActiveAnims[i].header->m_Mask & Animation::HEADERMASK_UpperBody;
                StopAnimSound(!upperBody, 0, false);
            }
        }
    }
}

// 0x001bad40: ZLNKOBJ::StopAnim (124 bytes)
void ZLNKOBJ::StopAnim(Animation::ActiveAnimation *anim) {
    if (anim) {
        int playMode = anim->mode & Animation::ePlayMode;
        if (playMode == Animation::eOnce || playMode == Animation::eLoop) {
            bool upperBody = anim->header->m_Mask & Animation::HEADERMASK_UpperBody;
            StopAnimSound(!upperBody, 0, false);
            anim->Destroy(true);
            anim->mode = Animation::eStopped;
        }
    }
}

// 0x001badbc: ZLNKOBJ::HasRunningUBAnim (128 bytes)
bool ZLNKOBJ::HasRunningUBAnim() {
    if (!m_Model)
        return false;

    for (int i = 0; i < 4; i++) {
        int playMode = m_Model->m_ActiveAnims[i].mode & Animation::ePlayMode;
        if (playMode == Animation::eOnce || playMode == Animation::eLoop || playMode == Animation::eFrame) {
            if (!(m_Model->m_ActiveAnims[i].mode & Animation::eFullBody))
                return true;
        }
    }
    return false;
}

// 0x001bae3c: ZLNKOBJ::HasRunningAnim (76 bytes)
bool ZLNKOBJ::HasRunningAnim() {
    if (!m_Model)
        return false;

    for (int i = 0; i < 4; i++) {
        if (m_Model->m_ActiveAnims[i].mode & Animation::ePlayMode)
            return true;
    }
    return false;
}

// 0x001bae88: ZLNKOBJ::GetAnimDeltaBones (12 bytes)
ZDeltaBone *ZLNKOBJ::GetAnimDeltaBones(Animation::Header *pAnimHeader) {
    ZDebugBreak();
    return 0;
}

// 0x001bae94: ZLNKOBJ::PlayAnimSegment (112 bytes)
int32 ZLNKOBJ::PlayAnimSegment(int32 iAnimIndex, uint32 dwMode, float fFrom, float fTo, float fSpeed) {
    return PlayAnimSegment(Animation::FromIndex(iAnimIndex), dwMode, fFrom, fTo, fSpeed);
}

// 0x001baf04: ZLNKOBJ::PlayAnimSegment (84 bytes)
int32 ZLNKOBJ::PlayAnimSegment(Animation::Header *pAnimHeader, uint32 dwMode, float fFrom, float fTo, float fSpeed) {
    char szDebugText[128];
    if (pAnimHeader) {
        Animation::ActiveAnimation *pBoneAnim = ActivateAnimSegment(pAnimHeader, dwMode, fFrom, fTo, fSpeed);
        if (pBoneAnim)
            return pBoneAnim->sequenceId;
    } else {
        zmsg_lnkanimend message;
        message.id = 0;
        SendCommand(ZMSG_LnkAnimEnd, &message, 0);
    }
    return 0;
}

// 0x001baf58: ZLNKOBJ::ActivateAnimSegment (1340 bytes)
Animation::ActiveAnimation *ZLNKOBJ::ActivateAnimSegment(Animation::Header *pAnimHeader, int32 AnimCon, V1 fStartFrame, V1 fEndFrame, float fAnimSpeed) {
    if (!pAnimHeader)
        return 0;

    if (IsGeomType<ZItem>(Parent()))
        EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);

    Animation::Manager *manager = g_pEngineData->m_AnimationManager;
    if (fEndFrame == -1.0f)
        fEndFrame = pAnimHeader->m_Frames - 1;
    if (fEndFrame < fStartFrame || fStartFrame < 0.0f || pAnimHeader->m_Frames - 1 < fEndFrame)
        return 0;

    int slot = 0;
    bool fullBody = !(pAnimHeader->m_OldControl & Animation::OLDCONTROL_UpperBody);
    if (AnimCon & ANIMCON_StopMatching) {
        for (slot = 0; slot < 4; slot++) {
            int mode = m_Model->m_ActiveAnims[slot].mode;
            int pmode = mode & Animation::ePlayMode;
            bool fb = (mode & Animation::eFullBody) != 0;
            if ((pmode == Animation::eOnce || pmode == Animation::eLoop) && fb == fullBody) {
                bool bSendMessage = m_Status == STATUS_OK;
                if (bSendMessage) {
                    zmsg_lnkanimend message;
                    message.id = m_Model->m_ActiveAnims[slot].sequenceId;
                    SendCommand(ZMSG_LnkAnimEnd, &message, 0);
                }
                m_Model->m_ActiveAnims[slot].Destroy(true);
                m_Model->m_ActiveAnims[slot].mode = Animation::eStopped;
                int32 lControl = m_pBaseGeom->m_lControl;
                AnimEnd(&m_Model->m_ActiveAnims[slot], lControl);
            }
        }
    }
    for (slot = 0; slot < 4; slot++)
        if (!(m_Model->m_ActiveAnims[slot].mode & Animation::ePlayMode))
            break;
    if (slot == 4)
        return 0;

    if (fullBody) {
        pAnimHeader->GetGround(manager, fStartFrame, m_QGroundAnimCurrent.m_OffsetQuat, m_QGroundAnimCurrent.m_OffsetPos, (AnimCon & ANIMCON_Mirror) != 0);
        m_GroundAnimDestStartFrame = -1.0f;
        m_GroundAnimDestEndFrame = -1.0f;
        m_Model->m_LastFullBody.m_Id = Animation::ToIndex(pAnimHeader);
        m_Model->m_LastFullBody.m_Mirrored = (AnimCon & ANIMCON_Mirror) != 0;
        m_Model->m_LastUpperBody.m_Id = -1;
    } else {
        m_Model->m_LastUpperBody.m_Id = Animation::ToIndex(pAnimHeader);
        m_Model->m_LastUpperBody.m_Mirrored = (AnimCon & ANIMCON_Mirror) != 0;
    }
    if (m_bMetaKeyCallBacks)
        AddMetaKeyCallBacks(&m_Model->m_ActiveAnims[slot]);
    m_Model->m_Animated = true;
    float blend;
    if (AnimCon & ANIMCON_Locomotion)
        blend = pAnimHeader->m_BlendFrames;
    else
        blend = pAnimHeader->m_BlendFrames > 8.0f ? pAnimHeader->m_BlendFrames : 8.0f;
    m_Model->m_ActiveAnims[slot].header = pAnimHeader;
    m_Model->m_ActiveAnims[slot].frame = fStartFrame;
    m_Model->m_ActiveAnims[slot].startFrame = fStartFrame;
    m_Model->m_ActiveAnims[slot].endFrame = fEndFrame;
    m_Model->m_ActiveAnims[slot].deltaframe = fAnimSpeed * 25.0f;
    m_Model->m_ActiveAnims[slot].blend = fEndFrame - fStartFrame < blend ? fEndFrame - fStartFrame : blend;
    m_Model->m_ActiveAnims[slot].sequenceId = g_pEngineData->GetNextAnimId();
    if (AnimCon & ANIMCON_NoBlend)
        m_Model->m_ActiveAnims[slot].blend = 0.0f;
    if (AnimCon & ANIMCON_Loop)
        m_Model->m_ActiveAnims[slot].mode = Animation::eLoop;
    else
        m_Model->m_ActiveAnims[slot].mode = Animation::eOnce;
    if (AnimCon & ANIMCON_NotifyMovement)
        m_Model->m_ActiveAnims[slot].mode |= Animation::eNotifyMovment;
    if (AnimCon & ANIMCON_Controlled)
        m_Model->m_ActiveAnims[slot].mode |= Animation::eIsControled;
    if (AnimCon & ANIMCON_Mirror)
        m_Model->m_ActiveAnims[slot].mode |= Animation::eMirror;
    if (AnimCon & ANIMCON_Locomotion)
        m_Model->m_ActiveAnims[slot].mode |= Animation::eFromLocomotionSystem;
    int32 lPriority = (AnimCon & ANIMCON_Priority2) ? Animation::ePrio2 : Animation::ePrio0;
    m_Model->m_ActiveAnims[slot].mode |= lPriority;
    if (!(pAnimHeader->m_OldControl & Animation::OLDCONTROL_UpperBody))
        m_Model->m_ActiveAnims[slot].mode |= Animation::eFullBody;
    if (pAnimHeader->HasBone(manager, Animation::Ground))
        m_Model->m_ActiveAnims[slot].mode |= Animation::eMoveGround;
    bool bUpperBody = m_Model->m_ActiveAnims[slot].header->m_Mask & Animation::HEADERMASK_UpperBody;
    StartAnimSound(m_Model->m_ActiveAnims[slot].header->m_SoundIndex, !bUpperBody, &m_Model->m_ActiveAnims[slot], fStartFrame, false, m_Model->m_ActiveAnims[slot].sequenceId);
    return &m_Model->m_ActiveAnims[slot];
}

// 0x001bb494: ZLNKOBJ::ActivateAnimSegment (140 bytes)
Animation::ActiveAnimation *ZLNKOBJ::ActivateAnimSegment(ZAnimVariationHandle animVariationHandle, int32 AnimCon, V1 fStartFrame, V1 fEndFrame, float fAnimSpeed) {
    Animation::Header *pAnimHeader = GetAnimHeaderFromVariation(animVariationHandle);
    Animation::ActiveAnimation *pActiveAnim = 0;
    if (pAnimHeader)
        pActiveAnim = ActivateAnimSegment(pAnimHeader, AnimCon, fStartFrame, fEndFrame, fAnimSpeed);
    return pActiveAnim;
}

// 0x001bb520: ZLNKOBJ::GetAnimHeaderFromVariation (92 bytes)
// The handle is copied into a local before it is forwarded, which keeps the
// frame alive across the call instead of tail-jumping to the second overload.
Animation::Header *ZLNKOBJ::GetAnimHeaderFromVariation(ZAnimVariationHandle animVariationHandle) const {
    ZAnimVariationHandle handle;
    handle = animVariationHandle;
    return GetAnimHeaderFromVariation(handle, m_iAnimVariationFlags, g_pSysInterface->FRand(0, 0));
}

// 0x001bb57c: ZLNKOBJ::GetAnimHeaderFromVariation (156 bytes)
Animation::Header *ZLNKOBJ::GetAnimHeaderFromVariation(ZAnimVariationHandle animVariationHandle, int iAnimVarFlags, float fRand) const {
    if (!animVariationHandle.IsValid())
        return 0;

    ZAnimVariation anim;
    if (!m_AnimVariations.GetAnimVariation(anim, animVariationHandle))
        return 0;

    int32 iAnimOffset = anim.GetAnimOffset(iAnimVarFlags, fRand);
    if (iAnimOffset == -1)
        return 0;

    return Animation::FromIndex(iAnimOffset);
}

// 0x001bb61c: ZLNKOBJ::GetAnimHeaderFromHandleName (48 bytes)
Animation::Header *ZLNKOBJ::GetAnimHeaderFromHandleName(const char *szAnimName) const {
    ZAnimVariationHandle animVariationHandle;
    animVariationHandle = GetAnimVariationHandle(szAnimName);
    return GetAnimHeaderFromVariation(animVariationHandle);
}

// 0x001bb64c: ZLNKOBJ::ActivateAnim (60 bytes)
Animation::ActiveAnimation *ZLNKOBJ::ActivateAnim(Animation::Header *pAnimHeader, int32 AnimCon) {
    return ActivateAnimSegment(pAnimHeader, AnimCon, 0.0f, -1.0f, 1.0f);
}

// 0x001bb688: ZLNKOBJ::StartAnim (8 bytes)
bool ZLNKOBJ::StartAnim(Animation::ActiveAnimation *pBoneAnim, int32 Control) {
    return false;
}

// 0x001bb690: ZLNKOBJ::CopyPoseFrom (8 bytes)
void ZLNKOBJ::CopyPoseFrom(ZLNKOBJ *pSource) {}

// 0x001bb698: ZLNKOBJ::ClassFrameUpdate (804 bytes)
void ZLNKOBJ::ClassFrameUpdate() {
    if (IsGeomType<ZItem>(Parent()) && !HasRunningAnim())
        DisableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
    if (!UpdateAnimationsAndGroundLink(-1.0f))
        return;
    M33 m0;
    M33 m1;
    V3 p0;
    V3 p1;
    Parent()->GetMatPos(m0, p0);
    ZMatrixTransformMul(m1, p1, m0, p0, m_Ground._Mat, m_Ground._Pos);
    vcross(&m1[3], &m1[0], &m1[6]);
    vcross(&m1[0], &m1[6], &m1[3]);
    vnorm(&m1[6]);
    vnorm(&m1[3]);
    vnorm(&m1[0]);
    if (!IsGeomType<ZActor>(this)) {
        Parent()->SetMatPos(m1, p1);
    } else {
        Parent()->Parent()->GetRootMatPos(m1, p1);
        Parent()->SetRootTM(m1, p1);
    }
}

// 0x001bb9bc: ZLNKOBJ::SetRootTMParent (76 bytes)
void ZLNKOBJ::SetRootTMParent(float *m0, float *p0) {
    m_pBaseGeom->ParentGroup()->SetRootTM(m0, p0);
}

// 0x001bba08: ZLNKOBJ::MoveToMatPos (36 bytes)
void ZLNKOBJ::MoveToMatPos(const float *pOrientation, const float *pPos) {
    SetRootTM(pOrientation, pPos);
}

// 0x001bba2c: ZLNKOBJ::SetCutSequence (196 bytes)
void ZLNKOBJ::SetCutSequence(bool bCutSequence) {
    m_bCutSequence = bCutSequence;
    if (bCutSequence)
        return;

    ZMSG msg = g_pEngineData->RegisterZMsg("MSG_LNKOBJOUTOFCUTSEQ", 0, 0, 0);
    CComRead camRead(g_pEngineData->GetSceneCom(), "MainCamera");
    REF rCamera = camRead;
    SendCommand(rCamera, msg, reinterpret_cast<void *>(GetRef()));
}

// 0x001bbaf0: ZLNKOBJ::EventCallBack (120 bytes)
bool ZLNKOBJ::EventCallBack(Animation::ActiveAnimation *pZBoneAnim, float fCallBackStartFrame, float fFrame, void *pData) {
    const char *pszMsg = static_cast<const char *>(static_cast<CHUNKFILE *>(pData)->GetData(CHUNKID_Name, 0));
    SendCommand(g_pEngineData->RegisterZMsg(pszMsg, 0, 0, 0), 0, 0);
    return false;
}

// 0x001bbb68: ZLNKOBJ::GetBoneVolume (104 bytes)
float ZLNKOBJ::GetBoneVolume(int lBoneNr) {
    m_pBoneModify->GetBones(this);
    const float *size = GetBoneDefinitions()[lBoneNr].Size;
    return size[0] * size[1] * size[2];
}

// 0x001bbbd0: ZLNKOBJ::GetBoneSize (92 bytes)
void ZLNKOBJ::GetBoneSize(int32 iBoneNr, float *vSize) {
    const float *size = GetBoneDefinitions()[iBoneNr].Size;
    float x = size[0];
    float y = size[1];
    float z = size[2];
    vSize[0] = x;
    vSize[1] = y;
    vSize[2] = z;
}

// 0x001bbc2c: ZLNKOBJ::GetBoneCenter (88 bytes)
void ZLNKOBJ::GetBoneCenter(int32 iBoneNr, float *vCenter) {
    const SBoneDefinition &bone = GetBoneDefinitions()[iBoneNr];
    float x = bone.Center[0];
    float y = bone.Center[1];
    float z = bone.Center[2];
    vCenter[0] = x;
    vCenter[1] = y;
    vCenter[2] = z;
}

// 0x001bbc84: ZLNKOBJ::StopAudio (36 bytes)
void ZLNKOBJ::StopAudio() {
    StopAllAnimSounds();
}

// 0x001bbca8: ZLNKOBJ::InitAnimSound (60 bytes)
void ZLNKOBJ::InitAnimSound() {
    for (uint8 i = 0; i < 2; i++) {
        SAnimSound *slot = &m_AnimSound[i];
        *slot = SAnimSound();
    }
}

// 0x001bbce4: ZLNKOBJ::StartAnimSound (464 bytes)
void ZLNKOBJ::StartAnimSound(int32 soundIndex, bool fullBody, Animation::ActiveAnimation *pBoneAnim, float fStartOffsetFrames, bool bReversed, int32 lSequenceID) {
    if (g_pSysInterface->m_pSoundDll && g_pSysInterface->m_pSoundDll->IsPaused())
        return;
    SAnimSound &animSound = fullBody ? m_AnimSound[1] : m_AnimSound[0];
    StopAnimSound(fullBody, lSequenceID, true);
    if (!soundIndex || !g_pSysInterface->m_pSoundDll)
        return;
    M33 mDir;
    V3 vPos;
    GetMatPos(mDir, vPos);
    SREF rSound = g_pSysInterface->m_pSoundDll->AddSound3d(this, soundIndex, mDir, vPos);
    ZSoundObject *pSound = g_pEngineData->SRefToPtr(rSound);
    if (!pSound)
        return;
    pSound->ChangeCon(0, SOUNDCON_Looping);
    if (fStartOffsetFrames != 0.0f)
        pSound->m_fStartOffset = fStartOffsetFrames / 25.0f;
    animSound.m_lSequenceID = lSequenceID;
    animSound.m_rAnimationSound = rSound;
    if (bReversed)
        pSound->SoundCon |= SOUNDCON_Reversed;
    ZPackedBase *pBase = g_pSysInterface->m_pSoundDll->GetPackedObject(pSound->m_rSound);
    if (!pBase || !pBoneAnim || pBase->m_Type != ZAudioTypes::Seq)
        return;
    pBoneAnim->AddMetaKeyCallBack(500, static_cast<ActiveAnimCB>(&ZLNKOBJ::AnimSoundCallback), rSound, 0, 0);
}

// 0x001bbeb4: ZLNKOBJ::AnimSoundCallback (64 bytes)
bool ZLNKOBJ::AnimSoundCallback(Animation::ActiveAnimation *pZBoneAnim, float fCallBackStartFrame, float fFrame, REF rGeomRef) {
    ZSoundObject *pSound = g_pEngineData->SRefToPtr(rGeomRef);
    if (pSound) {
        pSound->SoundCon |= SOUNDCON_EventTriggered;
    }
    return true;
}

// 0x001bbef4: ZLNKOBJ::StopAnimSound (188 bytes)
void ZLNKOBJ::StopAnimSound(bool fullBody, int32 lSequenceID, bool bForced) {
    SAnimSound *pSlot = fullBody ? &m_AnimSound[1] : &m_AnimSound[0];
    if (!bForced && pSlot->m_lSequenceID != lSequenceID)
        return;

    ZSoundObject *pSound = g_pEngineData->SRefToPtr(pSlot->m_rAnimationSound);
    if (pSound) {
        pSound->SoundCon |= SOUNDCON_AutoDelete;
        if (pSound->SoundCon & SOUNDCON_Sequence)
            delete pSound;
        else
            pSound->SetFadeOut(0.2f, 0.0f, 0.0f);
    }
    *pSlot = SAnimSound();
}

// 0x001bbfb0: ZLNKOBJ::StopAllAnimSounds (204 bytes)
void ZLNKOBJ::StopAllAnimSounds() {
    for (uint8 i = 0; i < 2; i++) {
        ZSoundObject *pSound = g_pEngineData->SRefToPtr(m_AnimSound[i].GetSound());
        if (pSound) {
            pSound->SoundCon |= SOUNDCON_AutoDelete;
            if (pSound->SoundCon & SOUNDCON_Sequence)
                delete pSound;
            else
                pSound->SetFadeOut(0.2f, 0.0f, 0.0f);
        }
        SAnimSound sound;
        m_AnimSound[i] = sound;
    }
}

// 0x001bc07c: ZLNKOBJ::ActivatePoseAnim (272 bytes)
ZPoseAnim *ZLNKOBJ::ActivatePoseAnim(char *pPoseData, float fDuration, uint32 rHost, float fTimeMultiplier) {
    if (!pPoseData)
        return 0;

    StopPoseAnim(rHost, true);
    m_pPoseAnim = new ZPoseAnim(rHost);
    if (m_pPoseAnim->Create(pPoseData)) {
        TIMETYPE now = g_pSysInterface->m_fRealTime;
        m_pPoseAnim->m_fTimeMultiplier = fTimeMultiplier;
        m_pPoseAnim->m_fStartTime = now;
        m_pPoseAnim->m_fFrameStartTime = now;
        m_pPoseAnim->m_fEndTime = static_cast<float>(now) + fDuration * fTimeMultiplier;
    } else {
        delete m_pPoseAnim;
        m_pPoseAnim = 0;
    }
    return m_pPoseAnim;
}

// 0x001bc18c: ZLNKOBJ::StopPoseAnim (100 bytes)
bool ZLNKOBJ::StopPoseAnim(uint32 rHost, bool bForceStop) {
    ZPoseAnim *pPoseAnim = m_pPoseAnim;
    if (!pPoseAnim)
        return true;

    if (pPoseAnim->m_rHost != rHost && !bForceStop)
        return false;

    delete pPoseAnim;
    m_pPoseAnim = 0;
    return true;
}

// 0x001bc1f0: ZLNKOBJ::SAnimSound::Exchange (96 bytes)
void ZLNKOBJ::SAnimSound::Exchange(ISerializerStream &stream) {
    stream.Exchange(ZToken::Void, m_rAnimationSound);
    ZToken token;
    token = ZToken::Void;
    stream.Exchange(token, m_lSequenceID);
}

// 0x001bc254: ZPoseAnim::ZPoseAnim (36 bytes)
ZPoseAnim::ZPoseAnim(uint32 rHost) {
    m_rHost = rHost;
    m_fTimeMultiplier = 1.0f;
    m_pPoseList = 0;
    m_iUpdate = 0;
    m_lEmotionID = 0;
}

// 0x001bc278: ZPoseAnim::~ZPoseAnim (104 bytes)
ZPoseAnim::~ZPoseAnim() {
    if (m_pPoseList) {
        delete[] m_pPoseList;
        m_pPoseList = 0;
    }
}

// 0x001bc2e0: ZPoseAnim::Create (352 bytes)
bool ZPoseAnim::Create(char *pPoseData) {
    char *pDataPtr = pPoseData;
    SetID(static_cast<uint8>(pDataPtr[3]) << 24 | (static_cast<uint8>(pDataPtr[1]) << 8 | static_cast<uint8>(pDataPtr[2]) << 16) | static_cast<uint8>(pDataPtr[0]));
    pDataPtr += 4;
    uint32 dwChunkSize = static_cast<uint8>(pDataPtr[3]) << 24 | (static_cast<uint8>(pDataPtr[1]) << 8 | static_cast<uint8>(pDataPtr[2]) << 16) | static_cast<uint8>(pDataPtr[0]);
    pDataPtr += 4;
    uint16 lPoses = static_cast<uint8>(pDataPtr[1]) << 8 | static_cast<uint8>(pDataPtr[0]);
    pDataPtr += 2;
    union {
        uint32 uBits;
        float fValue;
    } frameTime;
    frameTime.uBits = static_cast<uint8>(pDataPtr[3]) << 24 | (static_cast<uint8>(pDataPtr[1]) << 8 | static_cast<uint8>(pDataPtr[2]) << 16) | static_cast<uint8>(pDataPtr[0]);
    pDataPtr += 4;
    uint16 lEmotionID = static_cast<uint8>(pDataPtr[1]) << 8 | static_cast<uint8>(pDataPtr[0]);
    pDataPtr += 2;
    SetActivePoses(lPoses);
    SetFrameTime(frameTime.fValue);
    SetEmotionID(lEmotionID);
    SetPoseSize(dwChunkSize + 0x10);
    SetStartCount(0);
    SetCount(lPoses);
    m_pPoseList = new ZPoseModel[lPoses];
    return UpdateData(pDataPtr) != 0;
}

// 0x001bc440: ZPoseAnim::UpdateData (344 bytes)
bool ZPoseAnim::UpdateData(char *pPoseData) {
    if (!pPoseData)
        return false;

    uintptr lPoseData = reinterpret_cast<uintptr>(pPoseData);
    if (lPoseData < lStartMetaData)
        return false;
    if (lPoseData >= lEndMetaData)
        return false;

    char *pDataPtr;
    for (int32 nPose = 0; nPose < Count(); nPose++) {
#if !defined(OPENBLOOD_TARGET_PS2)
        if (lEndMetaData - reinterpret_cast<uintptr>(pPoseData) < 4)
            return false;
#endif
        char dwPoseID = *pPoseData;
        uint16 dwPoseDataSize = static_cast<uint16>((static_cast<uint8>(pPoseData[3]) << 8) | static_cast<uint8>(pPoseData[2]));
        pDataPtr = pPoseData + 4;

        if (m_pPoseList) {
            if (GetPose(nPose).IsLoaded())
                GetPose(nPose).DeleteKeys();
            GetPose(nPose).SetName(dwPoseID);
            if (dwPoseDataSize != 0 && dwPoseID > 0 && dwPoseID < 60) {
                GetPose(nPose).ResetIndex();
                GetPose(nPose).SetSize(dwPoseDataSize);
                GetPose(nPose).SetKeys(reinterpret_cast<SPoseKey *>(pDataPtr));
            } else {
                GetPose(nPose).SetSize(0);
                GetPose(nPose).SetKeys(0);
                GetPose(nPose).SetActive(false);
            }
        }

        pPoseData = pDataPtr + dwPoseDataSize * 3;
        if (reinterpret_cast<uintptr>(pPoseData) < lStartMetaData)
            return false;
#if defined(OPENBLOOD_TARGET_PS2)
        if (reinterpret_cast<uintptr>(pPoseData) >= lEndMetaData)
#else
        if (reinterpret_cast<uintptr>(pPoseData) > lEndMetaData)
#endif
            return false;
    }
    return true;
}

// 0x001bc598: ZPoseAnim::UpdateFrame (240 bytes)
bool ZPoseAnim::UpdateFrame() {
    if (m_fFrameTime != 0.0f) {
        TIMETYPE now = g_pSysInterface->RealTime();
        bool bTimeReached = now >= TIMETYPE(m_fFrameStartTime + m_fFrameTime * m_fTimeMultiplier);
        if (bTimeReached) {
            ZSoundObject *pSound = g_pEngineData->SRefToPtr(m_rHost);
            if (pSound) {
                char *pPoseData = pSound->m_pPoseData;
                if (pPoseData) {
#if !defined(OPENBLOOD_TARGET_PS2)
                    if (!SoundAdvanceSpeechPose(m_rHost, static_cast<uint32>(m_iUpdate) + 1, Count(), pPoseData)) {
                        m_fFrameTime = 0.0f;
                        return true;
                    }
#endif
                    if (!UpdateData(pPoseData))
                        return false;
                    m_fFrameStartTime = g_pSysInterface->RealTime();
                    m_iUpdate++;
                }
            }
        }
    }
    return true;
}

// 0x001bc688: ZPoseAnim::GetExpressionID (40 bytes)
int8 ZPoseAnim::GetExpressionID() {
    if (m_lEmotionID) {
        return static_cast<int8>(static_cast<uint8>(m_lEmotionID) - 100);
    }
    return -1;
}

// 0x001bc6b0: ZPoseAnim::GetPoseWeight (100 bytes)
float ZPoseAnim::GetPoseWeight(int32 nPose, float fTime) {
    if (fTime < m_fStartTime)
        return 0.0f;

    float fPoseTime = (fTime - m_fStartTime) / m_fTimeMultiplier;
    ZPoseModel *pose = &m_pPoseList[nPose];
    if (pose->m_bActive)
        return pose->GetWeight(fPoseTime);
    return 0.0f;
}

// 0x001bc714: ZPoseAnim::GetPoseName (44 bytes)
uint8 ZPoseAnim::GetPoseName(int32 nPose) {
    if (m_pPoseList) {
        ZPoseModel *pose = &m_pPoseList[nPose];
        if (pose->m_pPoseKeys)
            return pose->m_cName;
    }
    return 0;
}

// 0x001bc740: ZPoseAnim::Exchange (432 bytes)
void ZPoseAnim::Exchange(ISerializerStream &stream) {
    stream.Exchange(ZToken::Void, m_rHost);
    stream.Exchange(ZToken::Void, m_dwID);
    stream.Exchange(ZToken::Void, m_lCount);
    stream.Exchange(ZToken::Void, m_lStartCount);
    stream.Exchange(ZToken::Void, m_lActivePoses);
    stream.Exchange(ZToken::Void, m_fStartTime);
    stream.Exchange(ZToken::Void, m_fTimeMultiplier);
    stream.Exchange(ZToken::Void, m_fEndTime);
    stream.Exchange(ZToken::Void, m_lPoseSize);
    stream.Exchange(ZToken::Void, m_fFrameTime);
    stream.Exchange(ZToken::Void, m_fFrameStartTime);
    stream.Exchange(ZToken::Void, m_iUpdate);
    stream.Exchange(ZToken::Void, m_lEmotionID);

    bool bLoading = !stream.IsSaving();
    if (bLoading) {
        if (m_lCount)
            m_pPoseList = new ZPoseModel[m_lCount];
    }
    for (uint32 i = 0; i < m_lCount; i++)
        m_pPoseList[i].Exchange(stream);
}

// 0x001bc8f0: ZPoseModel::ZPoseModel (24 bytes)
ZPoseModel::ZPoseModel() {
    m_bLoaded = false;
    ResetIndex();
}

// 0x001bc90c: ZPoseModel::~ZPoseModel (52 bytes)
ZPoseModel::~ZPoseModel() {
    if (m_bLoaded) {
#if defined(OPENBLOOD_TARGET_PS2)
        delete m_pPoseKeys;
#else
        delete[] m_pPoseKeys;
#endif
        m_pPoseKeys = 0;
    }
}

// 0x001bc940: ZPoseModel::ResetIndex (16 bytes)
void ZPoseModel::ResetIndex() {
    m_dwIndex = 0;
    m_bActive = true;
}

// 0x001bc950: ZPoseModel::GetWeight (840 bytes)
float ZPoseModel::GetWeight(const float fTime) {
    float fFrame = fTime * 25.0f;
    float fWeight = 0.0f;
    m_dwIndex = 0;
    uint8 *pPoseKeys = reinterpret_cast<uint8 *>(m_pPoseKeys);
    if (!pPoseKeys)
        return fWeight;

#if !defined(OPENBLOOD_TARGET_PS2)
    const unsigned stride = m_bLoaded ? sizeof(SPoseKey) : 3;
    if (m_dwSize == 0 || fFrame < (pPoseKeys[0] | (pPoseKeys[1] << 8)))
        return 0.0f;
    if (m_dwSize == 1)
        return pPoseKeys[2] / 256.0f;
    const uint8 *last = pPoseKeys + (m_dwSize - 1) * stride;
    if (fFrame >= (last[0] | (last[1] << 8)))
        return last[2] / 256.0f;
    while (m_dwIndex + 1 < m_dwSize) {
#else
    const unsigned stride = 3;
    while (m_dwIndex <= m_dwSize) {
        if (m_dwSize == 1) {
            uint8 *pKey = pPoseKeys + m_dwIndex * stride;
            fWeight = pKey[2];
            return fWeight / 256.0f;
        }

        if (m_dwIndex == m_dwSize) {
            uint8 *pKey = pPoseKeys + m_dwIndex * stride;
            fWeight = pKey[2];
            fWeight = fWeight / 256.0f;
            break;
        }

#endif
        int8 lModel;
        if (m_dwSize - m_dwIndex >= 4 && m_dwIndex)
            lModel = 2;
        else if (m_dwSize - m_dwIndex >= 3)
            lModel = 1;
        else
            lModel = 0;

        uint8 *pKey0 = pPoseKeys + m_dwIndex * stride;
        uint8 *pKey1 = pKey0 + stride;
        uint16 Frame0 = pKey0[0] | (pKey0[1] << 8);
        uint16 Frame1 = pKey1[0] | (pKey1[1] << 8);

        if (Frame0 <= fFrame && fFrame <= Frame1) {
            if (Frame1 == Frame0)
                return pKey1[2] / 256.0f;

            if (lModel == 2) {
                uint8 *pKeyZ = pKey0 - stride;
                uint8 *pKey2 = pKey0 + 2 * stride;
                float fDiff = Frame1 - Frame0;
                float fmu = fFrame - Frame0;
                if (fDiff != 0.0f)
                    fmu = fmu / fDiff;
                float fmu2 = fmu * fmu;
                float fmu3 = fmu2 * fmu;
                float P0 = pKeyZ[2];
                float P1 = pKey0[2];
                float P2 = pKey1[2];
                float P3 = pKey2[2];
                fWeight = (P1 * 2.0f + (P2 - P0) * fmu
                              + (P0 * 2.0f - P1 * 5.0f + P2 * 4.0f - P3) * fmu2
                              + (P1 * 3.0f - P0 - P2 * 3.0f + P3) * fmu3)
                    * 0.5f;
            } else if (lModel == 1) {
                uint8 *pKey2 = pKey0 + 2 * stride;
                uint16 Frame2 = pKey2[0] | (pKey2[1] << 8);
                float fDiff = Frame2 - Frame0;
                float fmu = fFrame - Frame0;
                if (fDiff != 0.0f)
                    fmu = fmu / fDiff;
                float fmu2 = fmu * fmu;
                float fmum1 = 1.0f - fmu;
                float fmum12 = fmum1 * fmum1;
                fWeight = pKey0[2] * fmum12 + pKey1[2] * 2.0f * fmum1 * fmu + pKey2[2] * fmu2;
            } else if (lModel == 0) {
                uint8 Str0 = pKey0[2];
                uint8 Str1 = pKey1[2];
                fWeight = Str0 + (Str1 - Str0) / (Frame1 - Frame0) * (fFrame - Frame0);
            }
            fWeight = fWeight / 256.0f;
            break;
        }

        m_dwIndex++;
    }

    if (m_dwIndex >= m_dwSize)
        SetActive(false);
    return fWeight;
}

// 0x001bcc98: ZPoseModel::DeleteKeys (60 bytes)
void ZPoseModel::DeleteKeys() {
    if (m_pPoseKeys) {
#if defined(OPENBLOOD_TARGET_PS2)
        delete m_pPoseKeys;
#else
        delete[] m_pPoseKeys;
#endif
        m_pPoseKeys = 0;
    }
    m_bLoaded = false;
}

// 0x001bccd4: ZPoseModel::Exchange (308 bytes)
void ZPoseModel::Exchange(ISerializerStream &stream) {
    stream.Exchange(ZToken::Void, m_cName);
    stream.Exchange(ZToken::Void, m_dwIndex);
    stream.Exchange(ZToken::Void, m_dwSize);
    stream.Exchange(ZToken::Void, m_bActive);

    bool bLoaded = false;
    if (stream.IsSaving() && m_pPoseKeys)
        bLoaded = true;
    stream.Exchange(ZToken::Void, bLoaded);

    bool bLoading = !stream.IsSaving();
    if (bLoading && bLoaded) {
        m_bLoaded = true;
        m_pPoseKeys = new SPoseKey[m_dwSize];
    }
    if (bLoaded) {
        for (uint32 i = 0; i < m_dwSize; i++) {
#if !defined(OPENBLOOD_TARGET_PS2)
            if (stream.IsSaving() && !m_bLoaded) {
                const uint8 *raw = reinterpret_cast<const uint8 *>(m_pPoseKeys) + i * 3;
                SPoseKey key = { static_cast<uint16>(raw[0] | (raw[1] << 8)), raw[2] };
                key.Exchange(stream);
                continue;
            }
#endif
            m_pPoseKeys[i].Exchange(stream);
        }
    }
}

// 0x001bce08: SPoseKey::Exchange (96 bytes)
void SPoseKey::Exchange(ISerializerStream &stream) {
    stream.Exchange(ZToken::Void, Frame);
    ZToken token;
    token = ZToken::Void;
    stream.Exchange(token, Strength);
}

// 0x001bce6c: ZCastLnkObj::ZCastLnkObj (60 bytes)
ZCastLnkObj::ZCastLnkObj(const char *Name, ZBaseGeom *pBaseGeom) : ZSpeedTestLnkObj(Name, pBaseGeom) {
    m_lTextId = 0;
    m_bCreateAllVariants = true;
}

// 0x001bceac: ZCastLnkObj::~ZCastLnkObj (36 bytes)
ZCastLnkObj::~ZCastLnkObj() {}

// 0x001bced0: ZCastLnkObj::~ZCastLnkObj (52 bytes)

// 0x001bcf04: ZCastLnkObj::GetLODMaskOverride (64 bytes)
uint8 ZCastLnkObj::GetLODMaskOverride() const {
    switch (m_lDisplayLOD) {
    case 1:
        return 1;
    case 2:
        return 0x40;
    case 3:
        return 0x80;
    }
    return 0;
}

// 0x001bcf44: ZCastLnkObj::ClassFrameUpdate (704 bytes)
// The cast object builds one variant copy of itself for every variant the
// primitive offers, places each copy on the shared root matrix at 100 units of
// height per variant index, and creates its two debug lights once.
void ZCastLnkObj::ClassFrameUpdate() {
    if (m_bCreateAllVariants) {
        m_bCreateAllVariants = false;
        SetVariantId(1);
        uint32 lNumVariants = g_pRenderDll->m_pPrimControl->GetNumVariants(m_pBaseGeom->GetPrimHandle());
        M33 m0;
        V3 p0;
        V3 p1;
        V3 s0;
        ZGROUP *pParentGroup;
        char szDebugText[512];

        zmath::vset(s0, 2.0f, 2.0f, 10.0f);
        m_pBaseGeom->ParentGroup()->GetRootTM(m0, p0);
        v3copy(p1, p0);

        if (lNumVariants >= 2) {
            for (uint32 i = 1; i < lNumVariants; i++) {
                p0[2] = static_cast<float>(i) * 100.0f;
                if (g_pRenderDll->m_pPrimControl->IsVariantAvailable(m_pBaseGeom->GetPrimHandle(), i + 1)) {
                    ZCastLnkObj *pCopy = static_cast<ZCastLnkObj *>(SpawnCopy(i + 1, true));
                    pCopy->m_pBaseGeom->ParentGroup()->SetRootTM(m0, p0);
                    pCopy->m_bCreateAllVariants = false;
                }
            }
        }

        uint32 lNumSubPrims = g_pRenderDll->m_pPrimControl->CountSubPrims(m_pBaseGeom->GetPrimHandle());
        pParentGroup = m_pBaseGeom->ParentGroup();
        sprintf(szDebugText, "%s %d %d", pParentGroup->Name(), m_lNumCopies, lNumSubPrims);
        m_lTextId = 0x808080;
        p1[1] = p1[1] - 10.0f;
    }

    if (m_pMainMan && m_pMainMan != this) {
        ZLNKOBJ::ClassFrameUpdate();
        return;
    }
    if (!m_pMainMan) {
        V3 p0 = { 0.0f, 200.0f, -500.0f };
        V3 p1 = { 0.0f, 200.0f, 500.0f };
        CreateOmni(p0, 0xffffff);
        CreateOmni(p1, 0xffffff);
    }
    m_pMainMan = this;

    ZLNKOBJ::ClassFrameUpdate();
}

// 0x001bd204: ZSpeedTestLnkObj::ZSpeedTestLnkObj (68 bytes)
ZSpeedTestLnkObj::ZSpeedTestLnkObj(const char *Name, ZBaseGeom *pBaseGeom) : ZLNKOBJ(Name, pBaseGeom) {
    m_lMaxNumCopies = 0;
    m_lNumCopies = 0;
    m_pCopies = 0;
    AddCopy(this);
}

// 0x001bd28c: ZSpeedTestLnkObj::~ZSpeedTestLnkObj (36 bytes)
ZSpeedTestLnkObj::~ZSpeedTestLnkObj() {}

// 0x001bd2b0: ZSpeedTestLnkObj::~ZSpeedTestLnkObj (36 bytes)

// 0x001bd2d4: ZSpeedTestLnkObj::~ZSpeedTestLnkObj (52 bytes)

// 0x001bd308: ZSpeedTestLnkObj::ClassInit (20 bytes)
void ZSpeedTestLnkObj::ClassInit() {
    ZLNKOBJ::ClassInit();
}

// 0x001bd31c: ZSpeedTestLnkObj::ClassFrameUpdate (112 bytes)
void ZSpeedTestLnkObj::ClassFrameUpdate() {
    static int32 iLastFrameNo;
    static int32 iNumLnkObjsDrawn;

    SetVariantId(1);
    SpawnFrameUpdate();

    if (iLastFrameNo != g_pSysInterface->m_lFrameCount) {
        iLastFrameNo = g_pSysInterface->m_lFrameCount;
        iNumLnkObjsDrawn = 0;
    }

    if (m_pBaseGeom->m_lControl & BASEGEOM_InDrawList)
        iNumLnkObjsDrawn++;

    ZLNKOBJ::ClassFrameUpdate();
}

// 0x001bd38c: ZSpeedTestLnkObj::CreateOmni (300 bytes)
void ZSpeedTestLnkObj::CreateOmni(const float *p0, uint32 lDiffuseColor) {
    ZGEOM *pGeom = g_pEngineData->m_pRoot->CreateGeom("Light", GEOMCLASS_OmniLight, true);

    M33 m0;
    mreset(m0);
    pGeom->SetRootTM(m0, p0);

    ZBaseGeom *pBaseGeom = pGeom->m_pBaseGeom;
    pBaseGeom->SetPrim(g_pRenderDll->m_pPrimControl->CreateUserLight(1));

    SPrimLightOmni Light;
    Light.lDiffuseColor = lDiffuseColor;
    Light.fMultiplier = 1.0f;
    Light.fNearRange = 3000.0f;
    Light.fFarRange = 3500.0f;
    g_pRenderDll->m_pPrimControl->ModifyOmniLight(pBaseGeom->GetPrimHandle(), &Light);

    pBaseGeom->CalcCenSize(false);
    pBaseGeom->SetControl(BASEGEOM_UpdateLight | BASEGEOM_DynamicLit | COLIMASK_Camera, 0);
    pGeom->MakeDynamic(true);
}

// 0x001bd4b8: ZSpeedTestLnkObj::AddCopy (196 bytes)
void ZSpeedTestLnkObj::AddCopy(ZSpeedTestLnkObj *pCopy) {
    if (m_lMaxNumCopies < m_lNumCopies + 1) {
        ZSpeedTestLnkObj **pOldCopies = m_pCopies;
        m_lMaxNumCopies = m_lMaxNumCopies * 2;
        if (m_lMaxNumCopies < 8)
            m_lMaxNumCopies = 8;

        m_pCopies = new ZSpeedTestLnkObj *[m_lMaxNumCopies];
        memset(m_pCopies, 0, m_lMaxNumCopies * sizeof(ZSpeedTestLnkObj *));
        if (pOldCopies) {
            memcpy(m_pCopies, pOldCopies, m_lNumCopies * sizeof(ZSpeedTestLnkObj *));
            delete pOldCopies;
        }
    }
    m_pCopies[m_lNumCopies++] = pCopy;
}

// 0x001bd57c: ZSpeedTestLnkObj::SpawnCopy (824 bytes)
ZSpeedTestLnkObj *ZSpeedTestLnkObj::SpawnCopy(uint32 lVariantId, bool bStartAnim) {
    ZGROUP *pCopy = static_cast<ZGROUP *>(Parent()->DuplicateInit(Parent()->Parent(), 0, 0, 0, true));
    M33 m0;
    V3 p0;
    V3 p1;
    Parent()->GetRootTM(m0, p0);
    float fScalarX = static_cast<float>(m_lCopyCount % 6) * 200.0f;
    float fScalarZ = static_cast<float>(m_lCopyCount / 6) * 200.0f;
    vaddscalar(p1, p0, &m0[6], fScalarX);
    vaddscalar(p1, m0, fScalarZ);
    pCopy->SetRootTM(m0, p1);
    ZSpeedTestLnkObj *pLnkObj = static_cast<ZSpeedTestLnkObj *>(pCopy->FindGeom(m_pBaseGeom->Name(), 0));
    pLnkObj->Parent()->MakeDynamic(true);
    pLnkObj->Parent()->SetAutoRoomAssign(true);
    m_lCopyCount++;
    AddCopy(pLnkObj);
    pLnkObj->SetVariantId(lVariantId);
    if (bStartAnim) {
        Animation::Header *pAnimHeader = GetAnimHeaderFromVariation(GetAnimVariationHandle("/Special_moves/Test"));
        if (!pAnimHeader) {
            ZAnimVariationHandle anim;
            uint32 lNrAnims = m_TemplateNames.GetAnimCount();
            for (;;) {
                float fRand = static_cast<float>(g_pSysInterface->Rand(0, 0)) / 32767.0f;
                int32 lAnimNr = static_cast<int32>(fRand * static_cast<float>(lNrAnims));
                if (!(lAnimNr < lNrAnims))
                    lAnimNr = lNrAnims - 1;
                if (!m_TemplateNames.GetAnim(lAnimNr, anim))
                    return pLnkObj;
                pAnimHeader = GetAnimHeaderFromVariation(anim);
                if (!pAnimHeader)
                    continue;
                if (!striwcmp(pAnimHeader->m_Name, "UB*"))
                    continue;
                if (vlen(pAnimHeader->m_CycleDist) < 10.0f)
                    break;
            }
        }
        pLnkObj->ActivateAnim(pAnimHeader, ANIMCON_StopMatching | ANIMCON_Loop);
    }
    return pLnkObj;
}

// 0x001bd8b4: ZSpeedTestLnkObj::SpawnFrameUpdate (8 bytes)
void ZSpeedTestLnkObj::SpawnFrameUpdate() {}

// 0x001bd8bc: ZLNKOBJ::LocalStateIK (24 bytes)
void ZLNKOBJ::LocalStateIK() {
    m_Model->m_PelvisPlacement.m_Quat[0] = -2.0f;
}

// 0x001bd8d4: ZLNKOBJ::GetLODMaskOverride (24 bytes)
uint8 ZLNKOBJ::GetLODMaskOverride() const {
    if (!m_bUseLODMASK)
        return 0;

    return m_LODMask;
}

// 0x001bd8ec: ZLNKOBJ::WantViewPrimHideUnhideRequest (176 bytes)
bool ZLNKOBJ::WantViewPrimHideUnhideRequest() const {
    if (m_pBaseGeom->ParentGroup() && IsGeomType<ZHM3ItemWeapon>(m_pBaseGeom->ParentGroup())) {
        ZItemTemplate *pTemplate = static_cast<ZHM3ItemWeapon *>(m_pBaseGeom->ParentGroup())->GetItemTemplate();
        if (pTemplate && pTemplate->FindEvent("ZHM3WeaponScope"))
            return true;
    }
    return false;
}

// 0x001bd99c: ZLNKOBJ::WantViewPrimHide (160 bytes)
bool ZLNKOBJ::WantViewPrimHide(uint8 lLODControl, bool bFirstPersonCamera) const {
    if (m_pBaseGeom->ParentGroup() && IsGeomType<ZHM3ItemWeapon>(m_pBaseGeom->ParentGroup())) {
        return static_cast<ZHM3ItemWeapon *>(m_pBaseGeom->ParentGroup())->WantViewPrimHide(lLODControl, bFirstPersonCamera);
    }
    return false;
}

// 0x001bda3c: __static_initialization_and_destruction_0 (1124 bytes)

// 0x001bdea0: global constructors keyed to ZLNKOBJ::m_Id (28 bytes)

// 0x001bdebc: global destructors keyed to ZLNKOBJ::m_Id (28 bytes)

// 0x00444684: ISerializerStream::ExchangeArray<unsigned char> (88 bytes)
template <>
void ISerializerStream::ExchangeArray<uint8>(const char *name, uint8 *data, uint32 amount) {
    ZToken token;
    token = GetToken(name);
    ExchangeArray(token, data, amount);
}

// 0x004446dc: ISerializerStream::ExchangeArray<unsigned char> (148 bytes)
template <>
void ISerializerStream::ExchangeArray<uint8>(ZToken token, uint8 *address, uint32 amount) {
    BeginArray(token, amount);
    for (uint32 index = 0; index < amount; index++) {
        Exchange(token, address[index]);
    }
    EndArray();
}

// 0x00444770: CHUNKFILE::GetData (624 bytes)
void *CHUNKFILE::GetData(int32 Name, int32 *NrDataPieces) {
    CHUNKFILE *ChildPtr = FirstChild();
    if (ChildPtr) {
        for (int32 I = ChildCount(); I > 0; I--) {
            if (ChildPtr->GetName() == Name) {
                if (NrDataPieces) {
                    int32 NrEles = 1;
                    switch (ChildPtr->GetTotalSize() & TypeMask) {
                    case DataPieces:
                        NrEles = ChildPtr->Type2.NrChunks.byte3 << 24 | (ChildPtr->Type2.NrChunks.byte1 << 8 | ChildPtr->Type2.NrChunks.byte2 << 16) | ChildPtr->Type2.NrChunks.byte0;
                        break;
                    case ChildChunksAndData:
                        NrEles = ChildPtr->Type3.NrDataPieces.byte3 << 24 | (ChildPtr->Type3.NrDataPieces.byte1 << 8 | ChildPtr->Type3.NrDataPieces.byte2 << 16) | ChildPtr->Type3.NrDataPieces.byte0;
                        break;
                    }
                    *NrDataPieces = NrEles;
                }
                return ChildPtr->Data();
            }
            ChildPtr = ChildPtr->Next();
        }
    }
    return 0;
}

// 0x004449e0: ZLNKOBJ::GetProperties (12 bytes)
const ZPropertyInfo &ZLNKOBJ::GetProperties() const {
    return Info;
}

// 0x004449ec: ZLNKOBJ::GetObjectId (12 bytes)
TypeID ZLNKOBJ::GetObjectId() const {
    return m_Id;
}

// 0x004449f8: ZLNKOBJ::GetObjectIdAndMask (28 bytes)
void ZLNKOBJ::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00444a14: ZLNKOBJ::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZLNKOBJ::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00444a20: ZSpeedTestLnkObj::GetProperties (12 bytes)
const ZPropertyInfo &ZSpeedTestLnkObj::GetProperties() const {
    return Info;
}

// 0x00444a2c: ZSpeedTestLnkObj::GetObjectId (12 bytes)
TypeID ZSpeedTestLnkObj::GetObjectId() const {
    return m_Id;
}

// 0x00444a38: ZSpeedTestLnkObj::GetObjectIdAndMask (28 bytes)
void ZSpeedTestLnkObj::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00444a54: ZSpeedTestLnkObj::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZSpeedTestLnkObj::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00444a60: ZCastLnkObj::GetProperties (12 bytes)
const ZPropertyInfo &ZCastLnkObj::GetProperties() const {
    return Info;
}

// 0x00444a6c: ZCastLnkObj::GetObjectId (12 bytes)
TypeID ZCastLnkObj::GetObjectId() const {
    return m_Id;
}

// 0x00444a78: ZCastLnkObj::GetObjectIdAndMask (28 bytes)
void ZCastLnkObj::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00444a94: ZCastLnkObj::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZCastLnkObj::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00444aa0: ZGeomValidator<ZLNKOBJ>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZLNKOBJ>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00444ab4: ZGeomValidator<ZSpeedTestLnkObj>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZSpeedTestLnkObj>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00444ac8: ZGeomValidator<ZCastLnkObj>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZCastLnkObj>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00444adc: ZFactoryProducer<ZLNKOBJ>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZLNKOBJ>::Create(ZGEOMCLASSINFO &);

// 0x00444b24: ZFactoryProducer<ZSpeedTestLnkObj>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZSpeedTestLnkObj>::Create(ZGEOMCLASSINFO &);

// 0x00444b6c: ZFactoryProducer<ZCastLnkObj>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZCastLnkObj>::Create(ZGEOMCLASSINFO &);

// 0x00444bb4: znew_placement<ZLNKOBJ, char const*, ZBaseGeom*> (48 bytes)
template ZLNKOBJ *znew_placement<ZLNKOBJ, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00444be4: znew_placement<ZSpeedTestLnkObj, char const*, ZBaseGeom*> (48 bytes)
template ZSpeedTestLnkObj *znew_placement<ZSpeedTestLnkObj, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00444c14: znew_placement<ZCastLnkObj, char const*, ZBaseGeom*> (48 bytes)
template ZCastLnkObj *znew_placement<ZCastLnkObj, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

