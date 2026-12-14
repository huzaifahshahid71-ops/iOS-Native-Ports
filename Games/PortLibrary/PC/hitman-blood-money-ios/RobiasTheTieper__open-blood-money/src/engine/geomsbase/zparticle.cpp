#include "engine/system/_ps2/addscaled.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/geomsbase/zparticle.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/system/sysinterface.h"
#include "engine/system/debugbreak.h"
#include "engine/zstdlib/ccom.h"
#include "engine/enginedata/gamedata.h"
#include "engine/globals/globals.h"
#include "engine/drawing/old/zdrawbuffer.h"
#include "engine/zstdlib/zcameraspace.h"
#include "engine/system/sysfile.h"
#include "engine/drawing/renderbase.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/_ps2/prefetch.h"
#include "openblood/crt.h"

bool DisableSoftConversions(bool bStatus);

float EEXP(float x);
#include "engine/fysix/fysix_vector.h"
#include "engine/system/minmaxoperator.h"

int g_lParticleCollision;
int g_lDisableParticles = 0;
int32 g_seed = 305407339;

TypeID ZParticleTemplate::m_Id = 0;
TypeID ZParticleTemplate::m_Mask = 0;
ZFactoryProducer<ZParticleTemplate> ZParticleTemplate_Producer(0x2000e5,
    ZGEOMCLASSINFO("ZParticleTemplate", sizeof(ZParticleTemplate), 0, 0x2000e5, 0, "ZSTDOBJ",
        ZGeomValidator<ZParticleTemplate>::SetTypeIDAndMask, &ZParticleTemplate::m_Id, &ZParticleTemplate::m_Mask));
ZGEOMCLASSINFO &ZParticleTemplate::m_OldClassInfo = ZParticleTemplate_Producer.m_Data;
TypeID ZParticleController::m_Id = 0;
TypeID ZParticleController::m_Mask = 0;
ZFactoryProducer<ZParticleController> ZParticleController_Producer(0x2000e4,
    ZGEOMCLASSINFO("ZParticleController", sizeof(ZParticleController), 0, 0x2000e4, 0, "ZSTDOBJ",
        ZGeomValidator<ZParticleController>::SetTypeIDAndMask, &ZParticleController::m_Id, &ZParticleController::m_Mask));
ZGEOMCLASSINFO &ZParticleController::m_OldClassInfo = ZParticleController_Producer.m_Data;

union FloatBits {
    uint32 lPattern;
    float fValue;
};

static inline void LerpColorKey(float *pResult, const float *fColor1, const float *fColor2, const float t) {
    pResult[0] = ((fColor2[0] - fColor1[0]) * t + fColor1[0]) / 255.0f;
    pResult[1] = ((fColor2[1] - fColor1[1]) * t + fColor1[1]) / 255.0f;
    pResult[2] = ((fColor2[2] - fColor1[2]) * t + fColor1[2]) / 255.0f;
    pResult[3] = ((fColor2[3] - fColor1[3]) * t + fColor1[3]) / 255.0f;
}

// 0x0018782c: EEXP (160 bytes)
float EEXP(float x) {
    FloatBits E1;
    FloatBits E2;
    FloatBits E3;
    FloatBits E4;
    FloatBits E5;
    FloatBits E6;
    E1.lPattern = 0x353961AC;
    E2.lPattern = 0x36B63510;
    E3.lPattern = 0x3933E553;
    E4.lPattern = 0x3B29D3FF;
    E5.lPattern = 0x3D0007F4;
    E6.lPattern = 0x3E7FFFA8;
    float tmp = ((((((E1.fValue * x + E2.fValue) * x + E3.fValue) * x + E4.fValue) * x + E5.fValue) * x + E6.fValue) * x + 1.0f);
    tmp = tmp * tmp;
    return 1.0f / (tmp * tmp);
}

// 0x001878cc: ZParticleTemplate::ZParticleTemplate (432 bytes)
ZParticleTemplate::ZParticleTemplate(const char *Name, ZBaseGeom *pBaseGeom)
    : ZSTDOBJ(Name, pBaseGeom), m_pColorTable(0) {
    m_pszFileName = 0;
    m_lControllerIndex = 0;
    m_szNextTemplateName = 0;
    g_pGameData->m_pParticleTemplates->Add(GetRef());
}

// 0x00187a7c: ZParticleTemplate::~ZParticleTemplate (364 bytes)
ZParticleTemplate::~ZParticleTemplate() {
    delete m_pColorTable;
    REF particleTemplates = CComRead(g_pEngineData->GetSceneCom(), "ParticleTemplates");
    if (particleTemplates) {
        delete ZEventBuffer::Instance().ConvEventRefToPtr(particleTemplates);
        g_pEngineData->GetSceneCom()->SetVal("ParticleTemplates", uint32(0), CCOM_TYPE_GEOMREF);
    }
}

// 0x00187be8: ZParticleTemplate::~ZParticleTemplate (372 bytes)

// 0x00187d5c: ZParticleTemplate::DuplicateInit (8 bytes)
ZGEOM *ZParticleTemplate::DuplicateInit(ZGROUP *DestGroup, const float *m0, const float *p0, const char *DupName, bool Recursive) {
    return 0;
}

// 0x00187d64: ZParticleTemplate::FindTemplate (192 bytes)
REF ZParticleTemplate::FindTemplate(const char *templateName) {
    if (!g_pGameData)
        return 0;
    REFTAB *pList = g_pGameData->m_pParticleTemplates;
    if (!pList)
        return 0;
    RefRun RRun;
    pList->RunInitNxtRef(&RRun);
    REF rTemplate = pList->RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(rTemplate);
        if (pGeom && strcmp(templateName, pGeom->Name()) == 0)
            return rTemplate;
        rTemplate = pList->RunNxtRef(&RRun);
    }
    return 0;
}

// 0x00187e24: ZParticleTemplate::CopyData (684 bytes)
void ZParticleTemplate::CopyData(const ZGEOM *pZSourceGeom) {
    ZGEOM::CopyData(pZSourceGeom);
    if ((pZSourceGeom->GetObjectId() & m_Mask) == m_Id) {
        const ZParticleTemplate *source = static_cast<const ZParticleTemplate *>(pZSourceGeom);
        vcopy(m_vGravity, source->m_vGravity);
        m_fFriction = source->m_fFriction;
        m_fMaxAge = source->m_fMaxAge;
        m_fScale = source->m_fScale;
        m_fScaleVariation = source->m_fScaleVariation;
        m_fScaleVel = source->m_fScaleVel;
        m_fScaleAcc = source->m_fScaleAcc;
        m_fAngleSpeed = source->m_fAngleSpeed;
        m_fAngleSpeedVel = source->m_fAngleSpeedVel;
        m_fAngleSpeedAcc = source->m_fAngleSpeedAcc;
        m_bRandomStartAngle = source->m_bRandomStartAngle;
        m_bAlignWithEmitterDir = source->m_bAlignWithEmitterDir;
        m_bAlignWithParticleDir = source->m_bAlignWithParticleDir;
        m_fAngleStart = source->m_fAngleStart;
        m_fMotionStretch = source->m_fMotionStretch;
        vcopy(m_vWindSpeed, source->m_vWindSpeed);
        m_fWindForce = source->m_fWindForce;
        m_fCollisionRate = source->m_fCollisionRate;
        m_fRestitutionFactor = source->m_fRestitutionFactor;
        m_lColorRepeat = source->m_lColorRepeat;
        m_pszFileName = source->m_pszFileName;
        m_szNextTemplateName = source->m_szNextTemplateName;
        m_rNextTemplate = source->m_rNextTemplate;
        m_lPrimsTable = source->m_lPrimsTable;
        m_fChanceTransfer = source->m_fChanceTransfer;
        memcpy(m_vColorKeys, source->m_vColorKeys, sizeof(m_vColorKeys));
    }
}

// 0x001880d0: ZParticleTemplate::CreateColorTable (764 bytes)
void ZParticleTemplate::CreateColorTable() {
    bool bRemStatus = DisableSoftConversions(false);
    if (m_pszFileName[0]) {
        MYSTR sFileName = g_pSysInterface->ProjectPath();
        sFileName += static_cast<const char *>(m_pszFileName);
        int32 lSize = g_pSysFile->GetSize(sFileName, false);
        if (lSize != -1) {
            char *pszBuf = new char[lSize + 1];
            if (lSize == g_pSysFile->Load(sFileName, pszBuf, lSize, 0, false)) {
                pszBuf[lSize] = 0;
                int32 lRead = 0;
                int32 lLine = 0;
                while (lRead < lSize) {
                    V4 &Color = m_vColorKeys[lLine];
                    sscanf(&pszBuf[lRead], "%f,%f,%f,%f", &Color[0], &Color[1], &Color[2], &Color[3]);
                    while (lRead < lSize && pszBuf[lRead] != '\n')
                        lRead++;
                    lRead++;
                    lLine++;
                    if (lLine == 8)
                        break;
                }
            }
            delete pszBuf;
        }
    }
    float (*pColorKey)[4] = m_vColorKeys;
    m_pColorTable = new uint32[128];
    for (int i = 0; i < 128; i++) {
        const float fPercent = i / 127.0f;
        float fColorIndex = fPercent * 7.0f;
        int32 lColorIndex1 = static_cast<int32>(fColorIndex);
        int32 lColorIndex2 = lColorIndex1 < 7 ? lColorIndex1 + 1 : lColorIndex1;
        const float *fColor1 = pColorKey[lColorIndex1];
        const float *fColor2 = pColorKey[lColorIndex2];
        float fColor[4];
        LerpColorKey(fColor, fColor1, fColor2, fColorIndex - lColorIndex1);
        g_pRenderDll->m_pPrimControl->ColorFVTOIU(&m_pColorTable[i], fColor);
    }
    DisableSoftConversions(bRemStatus);
}

// 0x001883cc: ZParticleTemplate::ClassInit (400 bytes)
void ZParticleTemplate::ClassInit() {
    char szDebugText[128];
    ZSTDOBJ::ClassInit();
    const float radiansPerDegree = 0.01745329052209854f;
    m_fAngleSpeed *= radiansPerDegree;
    m_fAngleSpeedVel *= radiansPerDegree;
    m_fScaleAcc *= radiansPerDegree;
    m_fAngleSpeedAcc *= radiansPerDegree;
    m_fCollisionRate = 0.0f <= m_fCollisionRate ? ZMIN(m_fCollisionRate, 1.0f) : 0.0f;
    m_fRestitutionFactor = 0.0f <= m_fRestitutionFactor ? ZMIN(m_fRestitutionFactor, 1.0f) : 0.0f;
    float (*color)[4] = m_vColorKeys;
    for (int i = 0; i != 8; ++i, ++color) {
        vscalar(*color, 0.5f);
        (*color)[3] *= 0.25f;
    }
    CreateColorTable();
    if (m_fFriction <= 0.01f)
        m_fFriction = 0.01f;
    vscalar(m_vScaledGravity, m_vGravity, 1.0f / m_fFriction);
    if (!m_rNextTemplate && m_szNextTemplateName) {
        if (m_szNextTemplateName.GetStringData()[0])
            m_rNextTemplate = FindTemplate(m_szNextTemplateName);
    }
}

// 0x0018855c: ZParticleTemplate::ClassInit2 (52 bytes)
void ZParticleTemplate::ClassInit2() {
    ZGEOM::ClassInit2();
    REF rController;
    GetController(&rController, &m_lControllerIndex);
}

// 0x00188590: ZParticleTemplate::GetController (156 bytes)
void ZParticleTemplate::GetController(REF *prController, uint32 *pTableIndex) {
    if (m_lControllerIndex == 0) {
        ZParticleController *pParticleController = static_cast<ZParticleController *>(RefToPtr(g_pEngineData->m_rParticleControllerGeom));
        if (pParticleController)
            m_lControllerIndex = pParticleController->RegisterParticleTemplate(GetRef());
    }
    *pTableIndex = m_lControllerIndex;
    *prController = g_pEngineData->m_rParticleControllerGeom;
}

// 0x0018862c: ZParticleController::ZParticleController (216 bytes)
ZParticleController::ZParticleController(const char *Name, ZBaseGeom *pBaseGeom)
    : ZSTDOBJ(Name, pBaseGeom) {
    m_msgActivate = g_pEngineData->RegisterZMsg("Activate", 0, 0, 0);
    memset(&m_ParticleManager, 0, sizeof(m_ParticleManager));
    m_lMemoryUsage = 0;
    SParticleBlockPool *pPool = new SParticleBlockPool;
    for (uint32 i = 0; i < 64; i++)
        pPool->m_iFreeElementsOffset[i] = &pPool->m_Elements[i] - pPool->m_Elements;
    pPool->m_lFreeElementCount = 64;
    m_pParticleBlocks = pPool;
}

// 0x00188704: ZParticleController::~ZParticleController (60 bytes)
ZParticleController::~ZParticleController() {
    delete m_pParticleBlocks;
}

// 0x00188780: ZParticleController::ClassInit (184 bytes)
void ZParticleController::ClassInit() {
    ZSTDOBJ::ClassInit();
    ZGROUP *pParent = m_pBaseGeom->ParentGroup();
    float vSize[3];
    pParent->GetSize(vSize);
    SetRadius(vlen(vSize) + 1.0f);
    SetSize(vSize);
    float vCen[3];
    pParent->GetCen(vCen);
    SetCen(vCen);
    MakeDynamic(true);
    g_pEngineData->m_rParticleControllerGeom = GetRef();
}

// 0x00188838: ZParticleController::CopyData (52 bytes)
void ZParticleController::CopyData(const ZGEOM *pZSourceGeom) {
    ZGEOM::CopyData(pZSourceGeom);
    pZSourceGeom->GetObjectId();
}

// 0x0018886c: ZParticleController::ClassCommand (120 bytes)
int32 ZParticleController::ClassCommand(ZMSG Msg, void *pData) {
    if (m_msgActivate == Msg) {
        SParticleCreateMessage *pMessage = static_cast<SParticleCreateMessage *>(pData);
        V3 vDir;
        vreset(vDir);
        if (pMessage->m_lMagic != PARTICLE_CREATE_MESSAGE_MAGIC)
            ZDebugBreak();
        CreateParticle(pMessage->m_lParticleTemplateIndex, pMessage->m_vPos, vDir, g_pSysInterface->FrameTime);
    }
    return 0;
}

// 0x001888e4: ZParticleController::RegisterParticleTemplate (56 bytes)
uint32 ZParticleController::RegisterParticleTemplate(REF rParticleTemplate) {
    for (uint32 lIndex = 0; lIndex < 196; lIndex++) {
        REF rRegistered = m_ParticleManager[lIndex].rParticleTemplate;
        if (rRegistered == 0) {
            m_ParticleManager[lIndex].rParticleTemplate = rParticleTemplate;
            return lIndex + 1;
        }
        if (rRegistered == rParticleTemplate)
            return lIndex + 1;
    }
    return 0;
}

// 0x0018891c: ZParticleController::CreateParticle (1156 bytes)
void ZParticleController::CreateParticle(uint32 lTableIndex, const float *vPos, const float *vSpeed, const TIMETYPE fStartTime) {
    SParticleManager &Manager = m_ParticleManager[lTableIndex - 1];
    ZParticleTemplate *pTemplate = static_cast<ZParticleTemplate *>(ZGEOM::RefToPtr(Manager.rParticleTemplate));
    SParticleBlock *pBlock = m_pParticleBlocks->Element(Manager.lBlocks);
    if (!pBlock || pBlock->lCount == 64) {
        if (m_pParticleBlocks->FreeCount() == 0)
            return;
        pBlock = m_pParticleBlocks->Alloc();
        pBlock->lCount = 0;
        pBlock->lNext = Manager.lBlocks;
        Manager.lBlocks = m_pParticleBlocks->Index(pBlock);
        pBlock->SpriteArray.lNumSprites = 0;
        pBlock->SpriteArray.pSpritesParticle = pBlock->SpriteElements;
        SSpriteArrayParticle *pArray = &pBlock->SpriteArray;
        pArray->fMaxAge = pTemplate->GetMaxAge();
        pArray->fScale = pTemplate->GetScale() * (1.0f - g_pSysInterface->FRand(0, 0) * pTemplate->GetScaleVariation());
        pArray->fScaleVel = pTemplate->GetScaleVel();
        pArray->fScaleAcc = pTemplate->GetScaleAcc();
        pArray->fAngleSpeed = pTemplate->GetAngleSpeed();
        pArray->fAngleSpeedVel = pTemplate->GetAngleSpeedVel();
        pArray->fAngleSpeedAcc = pTemplate->GetAngleSpeedAcc();
        pArray->fFriction = pTemplate->GetFriction();
        pArray->fMotionStretch = pTemplate->GetMotionStretch();
        pArray->bAlignWithDir = pTemplate->GetAlignWithParticleDir();
        pArray->lColorRepeat = pTemplate->GetColorRepeat();
        pArray->pfColorTable = pTemplate->GetColorKeys();
        vcopy(pArray->vScaledGravity, pTemplate->GetScaledGravity());
    }
    SSpriteArrayElementParticle &Particle = pBlock->SpriteElements[pBlock->lCount++];
    pBlock->fNextCheckTime = 0.0f;
    const float fFriction = pTemplate->GetFriction();
    const float *vScaledGravity = pTemplate->GetScaledGravity();
    const float fMaxAge = pTemplate->GetMaxAge();
    const float fAgeVariation = pTemplate->GetAgeVariation();
    float fLifeSpan = fMaxAge * (1.0f - g_pSysInterface->FRand(0, 0) * fAgeVariation);
    float fStartScale = pTemplate->GetScale() * (1.0f - g_pSysInterface->FRand(0, 0) * pTemplate->GetScaleVariation());
    TIMETYPE fEndTime = TIMETYPE(fStartTime + TIMETYPE(fLifeSpan));
    Particle.fStartScale = fStartScale;
    float fInvDrag = 1.0f / fFriction;
    vsub(Particle.vC2, vScaledGravity, vSpeed);
    vscalar(Particle.vC2, fInvDrag);
    vsub(Particle.vC1, vPos, Particle.vC2);
    float fStartAngle;
    if (pTemplate->GetRandomStartAngle()) {
        fStartAngle = g_pSysInterface->FRand(0, 0) * 2.0f * 3.14159265f;
    } else if (pTemplate->GetAlignWithEmitterDir()) {
        float fSpeed = vlen(vSpeed);
        if (fSpeed != 0.0f) {
            float fMag = 1.0f / fSpeed;
            V3 s_dir;
            s_dir[0] = vSpeed[0] * fMag;
            s_dir[1] = vSpeed[1] * fMag;
            s_dir[2] = vSpeed[2] * fMag;
            fStartAngle = fast_acos(s_dir[1]);
            if (s_dir[0] <= 0.0f)
                fStartAngle = -fStartAngle;
        } else {
            fStartAngle = 0.0f;
        }
    } else {
        fStartAngle = pTemplate->GetAngleStart();
    }
    Particle.fStartTime = fStartTime;
    Particle.fEndTime = fEndTime;
    Particle.fStartAngle = fStartAngle;
    Particle.u8Flags = 0;
    Particle.u8Phase = rand() % 180;
    if (pTemplate->GetRandomTrajectoryEnvelope())
        Particle.u8Flags |= PARTICLE_RANDOMTRAJECTORYENVELOPE;
    if (pTemplate->GetFake3dRotation())
        Particle.u8Flags |= PARTICLE_FAKE3DROTATION;
}

static inline float RandomSignedUnit() {
    int tmp = g_seed = g_seed * 69069 + 1;
    return (static_cast<float>((tmp >> 8) & 0x7fff) - 16384.0f) / 16384.0f;
}

static inline void RandomDirection(float *v) {
    float vrnd[3];
    vrnd[0] = RandomSignedUnit();
    vrnd[1] = RandomSignedUnit();
    vrnd[2] = RandomSignedUnit();
    if (vnorm(v, vrnd) < 1.0f / 8192.0f) {
        zmath::vset(v, 1.0f, 0.0f, 0.0f);
    }
}

// 0x00188da0: ZParticleController::DrawBufferViewUpdate (332 bytes)
bool ZParticleController::DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace) {
    if (g_lDisableParticles)
        return false;
    if (pCameraSpace->IsMirror())
        return false;
    M33 m0;
    V3 p0;
    GetRootTM(m0, p0);
    for (uint32 lIndex = 0; lIndex < 196; lIndex++) {
        if (m_ParticleManager[lIndex].rParticleTemplate == 0)
            return false;
        SParticleBlock *pBlock = m_pParticleBlocks->Element(m_ParticleManager[lIndex].lBlocks);
        if (pBlock) {
            uint32 lParticlePrim = static_cast<ZParticleTemplate *>(
                ZGEOM::RefToPtr(m_ParticleManager[lIndex].rParticleTemplate))
                                       ->ParticlePrim();
            do {
                if (pBlock->lCount && pBlock->SpriteArray.lNumSprites)
                    pDrawBuffer->DrawSpriteArray(lParticlePrim, &pBlock->SpriteArray, m0, p0, 7, false, 0);
                pBlock = m_pParticleBlocks->Element(pBlock->lNext);
            } while (pBlock);
        }
    }
    return false;
}

// 0x00188eec: ZParticleController::DrawUpdate (1644 bytes)
void ZParticleController::DrawUpdate() {
    float fCurrentTime = g_pSysInterface->FrameTime;
    float fDeltaTime = g_pSysInterface->DeltaFrameTime;
    for (uint32 lIndex = 0; lIndex < 196; lIndex++) {
        if (m_ParticleManager[lIndex].rParticleTemplate == 0)
            return;
        SParticleBlock *pBlock = m_pParticleBlocks->Element(m_ParticleManager[lIndex].lBlocks);
        if (!pBlock)
            continue;
        SParticleBlock *pFirstBlock = pBlock;
        ZParticleTemplate *pTemplate = static_cast<ZParticleTemplate *>(ZGEOM::RefToPtr(m_ParticleManager[lIndex].rParticleTemplate));
        if (!pTemplate->ParticlePrim())
            continue;
        const float fChanceTransfer = pTemplate->GetChanceTransfer();
        const float (&vScaledGravity)[3] = pTemplate->GetScaledGravity();
        const float fDrag = pTemplate->GetFriction();
        const float (&vWindSpeed)[3] = pTemplate->GetWindSpeed();
        const float fWindForce = pTemplate->GetWindForce();
        while (pBlock) {
            for (uint32 i = 0; i < pBlock->lCount; i++) {
                SSpriteArrayElementParticle &Particle = pBlock->SpriteElements[i];
                ZPrefetch(&(&Particle)[1].fStartTime);
                V3 v;
                RandomDirection(v);
                ZAddScaled(v, vWindSpeed, v, fWindForce);
                ZAddScaled(Particle.vC1, Particle.vC1, v, fDeltaTime);
            }
            pBlock = m_pParticleBlocks->Element(pBlock->lNext);
        }
        ZParticleTemplate *pNextTemplate = static_cast<ZParticleTemplate *>(ZGEOM::RefToPtr(pTemplate->GetNextTemplate()));
        pBlock = pFirstBlock;
        SParticleBlock *pPrev = 0;
        while (pBlock) {
            float fNextCheckTime = pBlock->fNextCheckTime;
            if (fNextCheckTime < fCurrentTime) {
                fNextCheckTime = fCurrentTime + pBlock->SpriteArray.fMaxAge;
                for (uint32 i = 0; i < pBlock->lCount;) {
                    SSpriteArrayElementParticle &Particle = pBlock->SpriteElements[i];
                    float fAge = fCurrentTime - Particle.fStartTime;
                    if (Particle.fEndTime - Particle.fStartTime <= fAge) {
                        pBlock->lCount--;
                        if (i != pBlock->lCount)
                            Particle = pBlock->SpriteElements[pBlock->lCount];
                        if (pNextTemplate && g_pSysInterface->FRand(0, 0) < fChanceTransfer) {
                            V3 vPos;
                            V3 vVel;
                            float fTime = fCurrentTime - Particle.fStartTime;
                            if (0.001f <= fDrag) {
                                float fExp = EEXP(fDrag * fTime);
                                vaddscalar(vPos, Particle.vC1, Particle.vC2, fExp);
                                vaddscalar(vPos, vScaledGravity, fTime);
                                vaddscalar(vVel, vScaledGravity, Particle.vC2, -fDrag * fExp);
                            } else {
                                vaddscalar(vPos, Particle.vC1, Particle.vC2, fTime);
                                vaddscalar(vPos, vScaledGravity, fTime * fTime);
                                vaddscalar(vVel, Particle.vC2, vScaledGravity, fTime + fTime);
                            }
                            CreateParticle(pNextTemplate->ControllerIndex(), vPos, vVel, fCurrentTime);
                        }
                    } else {
                        if (Particle.fEndTime < fNextCheckTime)
                            fNextCheckTime = Particle.fEndTime;
                        i++;
                    }
                }
            }
            for (uint32 i = 0; i < pBlock->SpriteArray.lNumSprites; i++) {
                SSpriteArrayElementParticle *pSpriteParticles = pBlock->SpriteArray.pSpritesParticle;
                if (pSpriteParticles[i].fEndTime <= fCurrentTime) {
                    pBlock->SpriteArray.lNumSprites--;
                    if (i != pBlock->SpriteArray.lNumSprites) {
                        memcpy(&pSpriteParticles[i], &pSpriteParticles[pBlock->SpriteArray.lNumSprites], sizeof(SSpriteArrayElementParticle));
                        i--;
                    }
                }
            }
            if (pBlock->lCount) {
                pBlock->fNextCheckTime = fNextCheckTime;
                pBlock->SpriteArray.lNumSprites = pBlock->lCount;
                pPrev = pBlock;
                pBlock = m_pParticleBlocks->Element(pPrev->lNext);
            } else {
                SParticleBlock *pFree = pBlock;
                pBlock = m_pParticleBlocks->Element(pFree->lNext);
                if (pPrev)
                    pPrev->lNext = pFree->lNext;
                else
                    m_ParticleManager[lIndex].lBlocks = pFree->lNext;
                m_pParticleBlocks->Free(pFree);
            }
        }
    }
}

// 0x00189558: __static_initialization_and_destruction_0 (608 bytes)

// 0x001897b8: __tcf_1 (28 bytes)

// 0x001897d4: global constructors keyed to g_lParticleCollision (28 bytes)

// 0x001897f0: global destructors keyed to g_lParticleCollision (28 bytes)

// 0x00440fec: ZParticleTemplate::GetProperties (12 bytes)
const ZPropertyInfo &ZParticleTemplate::GetProperties() const {
    return Info;
}

// 0x00440ff8: ZParticleTemplate::GetObjectId (12 bytes)
TypeID ZParticleTemplate::GetObjectId() const {
    return m_Id;
}

// 0x00441004: ZParticleTemplate::GetObjectIdAndMask (28 bytes)
void ZParticleTemplate::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00441020: ZParticleTemplate::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZParticleTemplate::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044102c: ZParticleController::GetProperties (12 bytes)
const ZPropertyInfo &ZParticleController::GetProperties() const {
    return Info;
}

// 0x00441038: ZParticleController::GetObjectId (12 bytes)
TypeID ZParticleController::GetObjectId() const {
    return m_Id;
}

// 0x00441044: ZParticleController::GetObjectIdAndMask (28 bytes)
void ZParticleController::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00441060: ZParticleController::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZParticleController::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044106c: ZParticleController::WantDrawBufferControl (8 bytes)
bool ZParticleController::WantDrawBufferControl() { return true; }

// 0x00441074: ZGeomValidator<ZParticleTemplate>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZParticleTemplate>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00441088: ZGeomValidator<ZParticleController>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZParticleController>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0044109c: ZFactoryProducer<ZParticleTemplate>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZParticleTemplate>::Create(ZGEOMCLASSINFO &);

// 0x004410e4: ZFactoryProducer<ZParticleController>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZParticleController>::Create(ZGEOMCLASSINFO &);

// 0x0044112c: znew_placement<ZParticleTemplate, char const*, ZBaseGeom*> (48 bytes)
template ZParticleTemplate *znew_placement<ZParticleTemplate, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x0044115c: znew_placement<ZParticleController, char const*, ZBaseGeom*> (48 bytes)
template ZParticleController *znew_placement<ZParticleController, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

