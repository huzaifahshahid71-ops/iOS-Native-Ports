#include "hitman3/characters/hm3weapons.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/system/debugbreak.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/drawing/renderbase.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/zstdlib/ccom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsextend/zlnkobj.h"
#include "engine/drawing/zbonemodifybase.h"
#include "engine/zstdlib/zmath.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/zstdlib/zcameraspace.h"
#include "engine/eventsbase/coli.h"
#include "hitman3/background/humanflow.h"
#include "engine/drawing/old/zdrawbuffer.h"
#include "engine/geomsbase/ztreegroup.h"
#include "engine/geomsbase/zroom.h"
#include "engine/globals/globals.h"
#include "openblood/replaceable.h"

ZMessageResolver ZFiberWire::m_msgActivatePianoWire("MSG_ACTIVATEPIANOWIRE");
ZMessageResolver ZFiberWire::m_msgDeactivatePianoWire("MSG_DEACTIVATEPIANOWIRE");
TypeID ZFiberWire::m_Id = 0;
TypeID ZFiberWire::m_Mask = 0;
ZFactoryProducer<ZFiberWire> ZFiberWire_Producer(0x20041d,
    ZGEOMCLASSINFO("ZFiberWire", sizeof(ZFiberWire), 0, 0x20041d, 0, "ZSTDOBJ",
        ZGeomValidator<ZFiberWire>::SetTypeIDAndMask, &ZFiberWire::m_Id, &ZFiberWire::m_Mask));
ZGEOMCLASSINFO &ZFiberWire::m_OldClassInfo = ZFiberWire_Producer.m_Data;
TypeID ZLaserAim::m_Id = 0;
TypeID ZLaserAim::m_Mask = 0;
ZFactoryProducer<ZLaserAim> ZLaserAim_Producer(0x100462,
    ZGEOMCLASSINFO("ZLaserAim", sizeof(ZLaserAim), 0, 0x100462, 0, "ZSTDOBJ",
        ZGeomValidator<ZLaserAim>::SetTypeIDAndMask, &ZLaserAim::m_Id, &ZLaserAim::m_Mask));
ZGEOMCLASSINFO &ZLaserAim::m_OldClassInfo = ZLaserAim_Producer.m_Data;

// 0x003911f8: ZFiberWire::ZFiberWire (52 bytes)
ZFiberWire::ZFiberWire(const char *pName, ZBaseGeom *pBaseGeom) : ZSTDOBJ(pName, pBaseGeom) {
    m_bActive = false;
}

// 0x0039122c: ZFiberWire::ClassInit (52 bytes)
void ZFiberWire::ClassInit() {
    EnableClassCall(ZEventBase::ROUTCASE_Command);
    ZSTDOBJ::ClassInit();
}

// 0x00391260: ZFiberWire::ClassInit2 (40 bytes)
void ZFiberWire::ClassInit2() {
    SetInactive();
    ZSTDOBJ::ClassInit2();
}

// 0x00391288: ZFiberWire::CopyData (36 bytes)
void ZFiberWire::CopyData(const ZGEOM *pZSourceGeom) {
    const ZFiberWire *pSource = static_cast<const ZFiberWire *>(pZSourceGeom);
    m_bActive = pSource->m_bActive;
    m_iType = pSource->m_iType;
    ZSTDOBJ::CopyData(pZSourceGeom);
}

// 0x003912ac: ZFiberWire::CorrectOwnerDrawPartMatrix (636 bytes)
void ZFiberWire::CorrectOwnerDrawPartMatrix(ZMatrix *pMatrix, ZBaseGeom *pOwnerBaseGeom, ZBone *pBones) const {
    M33 mr;
    M33 ml;
    V3 vr;
    V3 vl;
    V3 v0;
    float fLength;
    if (!m_bActive) {
        return;
    }
    ZLNKOBJ *pOwner = static_cast<ZLNKOBJ *>(pOwnerBaseGeom->m_pExtraGeom);
    pOwner->GetBoneMatPos(mr, vr, RIGHT_HAND_ATTACHER, pBones);
    vaddscalar(vr, mr, -1.0f);
    vaddscalar(vr, &mr[3], 7.0f);
    vaddscalar(vr, &mr[6], 8.0f);
    pOwner->GetRootMatPos(mr, vr);
    pOwner->GetBoneMatPos(ml, vl, LEFT_HAND_ATTACHER, pBones);
    vaddscalar(vl, ml, -1.0f);
    vaddscalar(vl, &ml[3], 7.0f);
    vaddscalar(vl, &ml[6], 8.0f);
    pOwner->GetRootMatPos(ml, vl);
    if (m_iType == FW_HANDLE_LEFT) {
        mcpy(pMatrix->m0[0], ml);
        vcopy(pMatrix->p0, vl);
    } else if (m_iType == FW_HANDLE_RIGHT) {
        mcpy(pMatrix->m0[0], mr);
        vcopy(pMatrix->p0, vr);
    } else if (m_iType == FW_WIRE) {
        fLength = vdist(vr, vl);
        vsub(v0, vr, vl);
        createmat(ml, v0, 0);
        vpul(v0, vr, vl, 0.5f);
        vscalar(ml, fLength / 22.0f);
        mcpy(pMatrix->m0[0], ml);
        vcopy(pMatrix->p0, v0);
    }
}

// 0x00391528: ZFiberWire::SetActive (56 bytes)
void ZFiberWire::SetActive() {
    m_pBaseGeom->SetControl(0, FIBERWIRE_ControlActiveBit);
    m_bActive = true;
}

// 0x00391560: ZFiberWire::SetInactive (52 bytes)
void ZFiberWire::SetInactive() {
    m_pBaseGeom->SetControl(FIBERWIRE_ControlActiveBit, 0);
    m_bActive = false;
}

// 0x00391594: ZFiberWire::ClassCommand (88 bytes)
int32 ZFiberWire::ClassCommand(ZMSG Msg, void *pData) {
    if (Msg == m_msgActivatePianoWire) {
        SetActive();
    } else if (Msg == m_msgDeactivatePianoWire) {
        SetInactive();
    } else {
        return ZSTDOBJ::ClassCommand(Msg, pData);
    }
    return 0;
}

// 0x003915ec: ZLaserAim::ZLaserAim (120 bytes)
ZLaserAim::ZLaserAim(const char *pName, ZBaseGeom *pBaseGeom) : ZSTDOBJ(pName, pBaseGeom) {
    m_Aims.m_lNrEntries = 0;
    m_pSpriteArrays = 0;
    m_lAimPrim = 0;
    for (int i = 0; i < MAX_AIMS; i++) {
        float *pAimPos = m_vAimPos[i];
        zmath::vset(pAimPos, 1.0e38f, 1.0e38f, 1.0e38f);
    }
    bNoLaser = false;
    m_rCrowd = 0;
}

// 0x00391664: ZLaserAim::~ZLaserAim (120 bytes)
ZLaserAim::~ZLaserAim() {
    if (m_pSpriteArrays) {
        g_pRenderDll->m_pPrimControl->FreeSpriteArrayRaw(m_pSprites, m_pSpriteArrays->lNumSprites);
        g_pRenderDll->m_pPrimControl->FreeSpriteArrays(m_pSpriteArrays, 1);
        m_pSpriteArrays = 0;
        m_pSprites = 0;
    }
}

// 0x003916dc: ZLaserAim::~ZLaserAim (124 bytes)

// 0x00391758: ZLaserAim::ClassInit (448 bytes)
void ZLaserAim::ClassInit() {
    V3 v;
    zmath::vset(v, 1000000.0f, 1000000.0f, 1000000.0f);
    SetWorldPosition(v);
    SPrims *pPrim = const_cast<SPrims *>(
        static_cast<const SPrims *>(g_pRenderDll->m_pPrimControl->GetPrimData(m_pBaseGeom->GetPrimHandle())));
    uint32 lTextureId = pPrim->lTextureId;
    m_pSpriteArrays = g_pRenderDll->m_pPrimControl->AllocSpriteArrays(1);
    if (!m_pSpriteArrays) {
        return;
    }
    m_pSprites = g_pRenderDll->m_pPrimControl->AllocSpriteArrayRaw(MAX_AIMS);
    if (!m_pSprites) {
        return;
    }
    m_lAimPrim = g_pRenderDll->m_pPrimControl->CreateSpriteArray(
        lTextureId, PRIMDRAWMODE_FORCE_NO_ZWRITE | 0x10 | PRIMDRAWMODE_ADDITIVE, SPRITETYPE_ARRAY_RAW, false);
    m_pSpriteArrays->pSpritesRaw = m_pSprites;
    m_pSpriteArrays->lNumSprites = MAX_AIMS;
    SSpriteArrayElementRaw *pSprites = m_pSprites;
    for (uint32 a = 0; a != MAX_AIMS; a++) {
        memset(pSprites, 0, sizeof(SSpriteArrayElementRaw));
        pSprites->ResetVerticies();
        pSprites->ResetTextureCoordinates();
        vsetzero(pSprites->p);
        pSprites->lColor[0] = 0xffffffff;
        pSprites->lColor[1] = 0xffffffff;
        pSprites->lColor[2] = 0xffffffff;
        pSprites->lColor[3] = 0xffffffff;
        pSprites->fScale[0] = 1.0f;
        pSprites->fScale[1] = 1.0f;
        pSprites->uv[0] = 0.0f;
        pSprites->uv[1] = 1.0f;
        pSprites->uv[2] = 0.25f;
        pSprites->uv[3] = 1.0f;
        pSprites->uv[4] = 0.25f;
        pSprites->uv[5] = 0.0f;
        pSprites->uv[6] = 0.0f;
        pSprites->uv[7] = 0.0f;
        pSprites++;
    }
    g_pEngineData->GetSceneCom()->SetVal("rLaserAim", GetRef(), CCOM_TYPE_GEOMREF);
}

// 0x00391918: ZLaserAim::ClassInit2 (200 bytes)
void ZLaserAim::ClassInit2() {
    ZHM3GameData *pGameData = GetHM3GameData();
    ZHitman3 *pHitman = pGameData->GetHitman();
    if (pHitman) {
        ZHM3Camera *pCamera = pHitman->CameraControl();
        if (pCamera) {
            ZCAMERA *pCameraGeom = pCamera->GetCameraGeom();
            if (pCameraGeom) {
                pCameraGeom->AddAlwaysDrawGeom(m_pBaseGeom);
            }
        }
    }
    for (int i = 0; i < MAX_AIMS; i++) {
        float *pAimPos = m_vAimPos[i];
        zmath::vset(pAimPos, 1.0e38f, 1.0e38f, 1.0e38f);
    }
    m_rCrowd = CComRead(g_pEngineData->GetSceneCom(), "rCrowd");
}

// 0x003919e0: ZLaserAim::AddAim (160 bytes)
void ZLaserAim::AddAim(const float *from, const float *to) {
    if (m_Aims.m_lNrEntries < MAX_AIMS) {
        ZAim aim;
        v3copy(aim.m_vFrom, from);
        v3copy(aim.m_vTo, to);
        m_Aims.Add(aim);
    }
}

// 0x00391a80: ZLaserAim::DrawBufferViewUpdate (1240 bytes)
OBM_FN bool ZLaserAim::DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace) {
    if (!m_lAimPrim || !m_Aims.TotalNrEntries()) {
        return true;
    }
    if (bNoLaser) {
        m_Aims.Clear();
        return true;
    }
    for (int i = 0; i < MAX_AIMS; i++) {
        zmath::vset(m_vAimPos[i], 1.0e38f, 1.0e38f, 1.0e38f);
    }
    M33 m0;
    M33 m1;
    V3 p0;
    V3 p1;
    V2 v2d;
    V2 v2d1;
    uint32 a;
    SSpriteArrayElementRaw *pSprites = m_pSprites;
    uint32 lNumberSprites = 0;
    mreset(m1);
    mreset(m0);
    v2d[1] = 0.5f / static_cast<float>(g_pSysInterface->m_lResolution[1]);
    v2d[0] = 0.5f / static_cast<float>(g_pSysInterface->m_lResolution[0]);
    int32 lFrame = g_pSysInterface->FrameTime.secs;
    float fuvx1 = static_cast<float>((lFrame >> 5) & 3) * 0.25f;
    float fuvx2 = fuvx1 + 0.25f;
    vreset(p0);
    vreset(p1);
    v2scalar(v2d, 2.0f);
    for (a = 0; a != m_Aims.TotalNrEntries(); a++) {
        ZAim &aim = m_Aims[a];
        COLI Coli;
        Coli.t = 1.0f;
        vcopy(Coli.lp, aim.m_vFrom);
        vsub(Coli.ln, aim.m_vTo, aim.m_vFrom);
        Coli.m_bBothSides = true;
        if (!GetHM3GameData()->GetHitman()->IsFirstPersonCamera()) {
            GetHM3GameData()->GetHitman()->m_pBaseGeom->SetControl(0, COLIMASK_Background);
        }
        bool bColi = false;
        ZHFlow *pCrowd = static_cast<ZHFlow *>(ZGEOM::RefToPtr(m_rCrowd));
        if (pCrowd) {
            bColi = pCrowd->ChkLineColiNoStateChange(&Coli);
        }
        if (g_pEngineData->m_pRoot->ChkLineColi(&Coli, GT_StdObjs, COLIMASK_Background | COLIMASK_Shot, -1, true, true) || bColi) {
            vcopy(p0, Coli.cp);
            vcopy(p1, Coli.cp);
            vcopy(m_vAimPos[a], Coli.cp);
            pCameraSpace->GetLocalMatPos(m1, p1);
            V3 v0;
            float fPercent = p1[2] / 2000.0f;
            if (fPercent > 1.0f) {
                fPercent = 1.0f;
            }
            float fSize = fPercent * -3.2f + 4.5f;
            v0[2] = p1[2];
            v2scalar(v2d1, v2d, fSize);
            pCameraSpace->Proj3D(v0, v2d1);
            zmath::vset(pSprites->vertex[0], v0[0], v0[1], -2.0f);
            zmath::vset(pSprites->vertex[1], v0[0], -v0[1], -2.0f);
            zmath::vset(pSprites->vertex[2], -v0[0], -v0[1], -2.0f);
            zmath::vset(pSprites->vertex[3], -v0[0], v0[1], -2.0f);
            vcopy(pSprites->p, p1);
            pSprites->uv[0] = fuvx1;
            pSprites->uv[1] = 1.0f;
            pSprites->uv[2] = fuvx2;
            pSprites->uv[3] = 1.0f;
            pSprites->uv[4] = fuvx2;
            pSprites->uv[5] = 0.0f;
            pSprites->uv[6] = fuvx1;
            pSprites->uv[7] = 0.0f;
            pSprites++;
            lNumberSprites++;
        }
        if (!GetHM3GameData()->GetHitman()->IsFirstPersonCamera()) {
            GetHM3GameData()->GetHitman()->m_pBaseGeom->SetControl(COLIMASK_Background, 0);
        }
    }
    m_pSpriteArrays->lNumSprites = lNumberSprites;
    vreset(p0);
    pDrawBuffer->DrawSpriteArray(m_lAimPrim, m_pSpriteArrays, m0, p0, 8, true, 0);
    m_Aims.Clear();
    return false;
}

// 0x00391f58: ZLaserAim::GetAimPos (88 bytes)
bool ZLaserAim::GetAimPos(float *pos, int idx) {
    const float *pAimPos = m_vAimPos[idx];
    float fX = pAimPos[0];
    float fY = pAimPos[1];
    float fZ = pAimPos[2];
    zmath::vset(pos, fX, fY, fZ);
    if (fX == 1.0e38f && fY == 1.0e38f && fZ == 1.0e38f) {
        return false;
    }
    return true;
}

// 0x00391fb0: __static_initialization_and_destruction_0 (768 bytes)

// 0x003922b0: global constructors keyed to ZFiberWire::m_msgActivatePianoWire (28 bytes)

// 0x003922cc: global destructors keyed to ZFiberWire::m_msgActivatePianoWire (28 bytes)

// 0x00466c8c: ZFiberWire::~ZFiberWire (36 bytes)
ZFiberWire::~ZFiberWire() {
}

// 0x00466cb0: ZFiberWire::~ZFiberWire (52 bytes)

// 0x00466ce4: ZFiberWire::GetProperties (12 bytes)
const ZPropertyInfo &ZFiberWire::GetProperties() const {
    return Info;
}

// 0x00466cf0: ZFiberWire::GetObjectId (12 bytes)
TypeID ZFiberWire::GetObjectId() const {
    return m_Id;
}

// 0x00466cfc: ZFiberWire::GetObjectIdAndMask (28 bytes)
void ZFiberWire::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00466d18: ZFiberWire::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZFiberWire::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00466d24: ZLaserAim::GetProperties (12 bytes)
const ZPropertyInfo &ZLaserAim::GetProperties() const {
    return Info;
}

// 0x00466d30: ZLaserAim::GetObjectId (12 bytes)
TypeID ZLaserAim::GetObjectId() const {
    return m_Id;
}

// 0x00466d3c: ZLaserAim::GetObjectIdAndMask (28 bytes)
void ZLaserAim::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00466d58: ZLaserAim::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZLaserAim::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00466d64: ZLaserAim::WantDrawBufferControl (8 bytes)
bool ZLaserAim::WantDrawBufferControl() { return true; }

// 0x00466d6c: ZGeomValidator<ZFiberWire>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZFiberWire>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00466d80: ZGeomValidator<ZLaserAim>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZLaserAim>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00466d94: ZFactoryProducer<ZFiberWire>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZFiberWire>::Create(ZGEOMCLASSINFO &);

// 0x00466ddc: ZFactoryProducer<ZLaserAim>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZLaserAim>::Create(ZGEOMCLASSINFO &);

// 0x00466e24: znew_placement<ZFiberWire, char const*, ZBaseGeom*> (48 bytes)
template ZFiberWire *znew_placement<ZFiberWire, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00466e54: znew_placement<ZLaserAim, char const*, ZBaseGeom*> (48 bytes)
template ZLaserAim *znew_placement<ZLaserAim, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

