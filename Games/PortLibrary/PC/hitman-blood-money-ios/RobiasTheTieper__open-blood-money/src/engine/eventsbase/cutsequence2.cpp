#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/cutsequence2.h"
#include "engine/geomsbase/zlist.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/drawing/old/zdrawbuffer.h"
#include "engine/zstdlib/chunk.h"
#include "engine/geomsbase/zroom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/ccom.h"
#include "engine/eventsbase/postfilter.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/system/actions_new.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/gui/osd.h"
#include "hitman3/camera/hm3camera.h"
#include "engine/drawing/renderbase.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zmath.h"

int g_lNoCutSeqCamera = 0;
TypeID ZFadeFullScreen::m_Id = 0;
TypeID ZFadeFullScreen::m_Mask = 0;

static const char *CutSequenceActionMap2 =
    "CutSequence2={DropCutSequence11=|tap(gc,cross) tap(gc, a);"
    "DropCutSequence22=|tap(kb,esc) tap(gc,start);};";
static Action::ZHandle a_DropCutSequence1("DropCutSequence11");
static Action::ZHandle a_DropCutSequence2("DropCutSequence22");
static Action::ZStaticBinds CutSequenceActionMap2_binding(CutSequenceActionMap2);

enum { GEOMCLASS_FadeFullScreen = 0x200114 };

ZFactoryProducer<ZFadeFullScreen> ZFadeFullScreen_Producer(GEOMCLASS_FadeFullScreen,
    ZGEOMCLASSINFO("ZFadeFullScreen", sizeof(ZFadeFullScreen), 0, GEOMCLASS_FadeFullScreen, 0, "ZSTDOBJ",
        ZGeomValidator<ZFadeFullScreen>::SetTypeIDAndMask, &ZFadeFullScreen::m_Id, &ZFadeFullScreen::m_Mask));
ZGEOMCLASSINFO &ZFadeFullScreen::m_OldClassInfo = ZFadeFullScreen_Producer.m_Data;
ZROUTCLASSINFO ZCAMERA_CutSequenceCamera_ClassInfo("ZCAMERA_CutSequenceCamera", sizeof(ZCutSequenceCamera), 0,
    "CutSequenceCamera", "ZCAMERA", 0, 0x30, 0);
ZFactoryProducer<ZCutSequenceCamera> ZCutSequenceCamera_Producer("ZCAMERA_CutSequenceCamera", ZCAMERA_CutSequenceCamera_ClassInfo);
ZFactoryProducer<ZCutSequenceCamera> ZCutSequenceCamera_Producer2("CutSequenceCamera", ZCAMERA_CutSequenceCamera_ClassInfo);
ZROUTCLASSINFO ZLIST_CutSequencePlayer_ClassInfo("ZLIST_CutSequencePlayer", sizeof(ZCutSequencePlayer), 0,
    "CutSequencePlayer", "ZLIST", 0, 0x30, 0);
ZFactoryProducer<ZCutSequencePlayer> ZCutSequencePlayer_Producer("ZLIST_CutSequencePlayer", ZLIST_CutSequencePlayer_ClassInfo);
ZFactoryProducer<ZCutSequencePlayer> ZCutSequencePlayer_Producer2("CutSequencePlayer", ZLIST_CutSequencePlayer_ClassInfo);

// 0x001f2134: ZFadeFullScreen::ClassInit (296 bytes)
void ZFadeFullScreen::ClassInit() {
    CCom *pCom = g_pEngineData->GetSceneCom();
    pCom->SetVal("rFadeFullScreen", GetRef(), CCOM_TYPE_REF);

    m_sCut.iKeyFrameNum = 0;
    m_pPrims = g_pRenderDll->m_pPrimControl->AllocPrimList(1);
    m_pPrims[0] = g_pRenderDll->m_pPrimControl->CreateSpriteArray(
        0, PRIMDRAWMODE_FORCE_NO_ZWRITE | PRIMDRAWMODE_NO_ZTEST | PRIMDRAWMODE_TRANSPARENT, SPRITETYPE_ARRAY, false);

    m_pSpriteArrays = g_pRenderDll->m_pPrimControl->AllocSpriteArrays(1);
    m_pSprites = g_pRenderDll->m_pPrimControl->AllocSpriteArray(1);
    m_pSprites[0].p[0] = -2.0f;
    m_pSprites[0].p[1] = -2.0f;
    m_pSprites[0].fScale = 400.0f;
    m_pSprites[0].p[2] = 200.0f;

    m_pSpriteArrays[0].lDrawMask = 0;
    m_pSpriteArrays[0].pSprites = m_pSprites;
    m_pSpriteArrays[0].lNumSprites = 1;
}

// 0x001f225c: ZFadeFullScreen::DrawBufferViewUpdate (724 bytes)
bool ZFadeFullScreen::DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace) {
    if (m_sCut.iKeyFrameNum == 0)
        return false;

    float fFrame = static_cast<float>(g_pSysInterface->FrameTime) * 25.0f - m_fStartFrame;
    unsigned long lColor;
    if (m_sCut.iInLength != 0 && fFrame >= 0.0f && fFrame <= static_cast<float>(m_sCut.iInLength)) {
        int32 iAlpha = static_cast<int32>(
            255.0f - (fFrame * 255.0f) / static_cast<float>(m_sCut.iInLength));
        lColor = (iAlpha << 24) | (m_sCut.iInColor & 0xffffff);
    } else if (m_sCut.iOutLength != 0 && fFrame >= static_cast<float>(m_sCut.iKeyFrameNum - m_sCut.iOutLength) && fFrame <= static_cast<float>(m_sCut.iKeyFrameNum)) {
        int32 iAlpha = static_cast<int32>(
            (fFrame - static_cast<float>(m_sCut.iKeyFrameNum - m_sCut.iOutLength)) * 256.0f / static_cast<float>(m_sCut.iOutLength));
        lColor = (iAlpha << 24) | (m_sCut.iOutColor & 0xffffff);
    } else {
        if (fFrame > static_cast<float>(m_sCut.iKeyFrameNum)) {
            m_sCut.iKeyFrameNum = 0;
        } else if (!m_sCut.iInLength && !m_sCut.iOutLength) {
            m_sCut.iKeyFrameNum = 0;
        }
        return false;
    }

    M33 m0;
    V3 p0;
    m_pSprites[0].lColor = lColor;
    mreset(m0);
    vreset(p0);
    pDrawBuffer->DrawSpriteArray(m_pPrims[0], m_pSpriteArrays, m0, p0, 0xb, true, 0);
    return false;
}

// 0x001f2530: ZCutSequenceCamera::ZCutSequenceCamera (72 bytes)
ZCutSequenceCamera::ZCutSequenceCamera() : m_rtDeactivatedCameras(4, 0), m_iInputState(0), m_pPlayerListener(0) {
#if !defined(OPENBLOOD_TARGET_PS2)
    m_pOwnedCuts = 0;
#endif
}

// 0x001f2578: ZCutSequenceCamera::Init (736 bytes)
void ZCutSequenceCamera::Init() {
    m_msgActivate = g_pEngineData->RegisterZMsg("Activate", 0, 0, 0);
    m_msgDeactivate = g_pEngineData->RegisterZMsg("Deactivate", 0, 0, 0);
    m_msgStartScene = g_pEngineData->RegisterZMsg("CutSequence_StartScene", 0, 0, 0);
    m_msgCutEnd = g_pEngineData->RegisterZMsg("CutEnd", 0, 0, 0);
    m_iCutNum = 0;
    m_bActive = false;

    CHUNKFILE *pChunkFile = GetBaseGeom()->GetChunkData('CUTS');
    if (pChunkFile) {
        void *pData = pChunkFile->Data();
        if (pData) {
            uint32 *pInt32 = static_cast<uint32 *>(pData);
            uint32 lCutVersion = *pInt32++;
            if (lCutVersion == 2) {
                m_iCutNum = *pInt32++;
#if defined(OPENBLOOD_TARGET_PS2)
                SCut *pCuts = reinterpret_cast<SCut *>(pInt32);
                pInt32 = reinterpret_cast<uint32 *>(pCuts + m_iCutNum);
                m_pCuts = pCuts;
                SKeyFrame *pKeyFrame = reinterpret_cast<SKeyFrame *>(pInt32);
                for (uint32 i = 0; i < m_iCutNum; ++i) {
                    m_pCuts[i].pKeyFrame = pKeyFrame;
                    pKeyFrame += m_pCuts[i].iKeyFrameNum;
                }
#else
                // The records on the disc are PS2-sized (0x34); the native SCut
                // is 0x38, so the array is copied with the right stride and the
                // keyframe block that follows it.
                struct SCutDiskRecord {
                    endian_uint32 iKeyFrameNum;
                    endian_uint32 iInLength;
                    endian_uint32 iOutLength;
                    endian_uint32 iInColor;
                    endian_uint32 iOutColor;
                    endian_uint32 iBackColor;
                    endian_uint32 iAspectRatio;
                    float fClipNear;
                    float fClipFar;
                    float fFogNear;
                    float fFogFar;
                    uint8 bFogEnabled;
                    uint8 bDisableGates;
                    uint8 bRenderShadows;
                    uint8 pad;
                    uint32 pKeyFrameDisk;
                };
                typedef char check_scut_disk_record_size[(sizeof(SCutDiskRecord) == 0x34) ? 1 : -1];
                const SCutDiskRecord *pRecords = reinterpret_cast<const SCutDiskRecord *>(pInt32);
                SKeyFrame *pKeyFrame = reinterpret_cast<SKeyFrame *>(const_cast<SCutDiskRecord *>(pRecords + m_iCutNum));
                m_pOwnedCuts = new SCut[m_iCutNum];
                for (uint32 i = 0; i < m_iCutNum; ++i) {
                    const SCutDiskRecord &Record = pRecords[i];
                    SCut &Cut = m_pOwnedCuts[i];
                    Cut.iKeyFrameNum = Record.iKeyFrameNum;
                    Cut.iInLength = Record.iInLength;
                    Cut.iOutLength = Record.iOutLength;
                    Cut.iInColor = Record.iInColor;
                    Cut.iOutColor = Record.iOutColor;
                    Cut.iBackColor = Record.iBackColor;
                    Cut.iAspectRatio = Record.iAspectRatio;
                    Cut.fClipNear = Record.fClipNear;
                    Cut.fClipFar = Record.fClipFar;
                    Cut.fFogNear = Record.fFogNear;
                    Cut.fFogFar = Record.fFogFar;
                    Cut.bFogEnabled = Record.bFogEnabled != 0;
                    Cut.bDisableGates = Record.bDisableGates != 0;
                    Cut.bRenderShadows = Record.bRenderShadows != 0;
                    Cut.pKeyFrame = pKeyFrame;
                    pKeyFrame += Cut.iKeyFrameNum;
                }
                m_pCuts = m_pOwnedCuts;
#endif
            }
        }
    }

    if (m_iCutNum == 0) {
        DeactivateFrameUpdate();
        return;
    }

    GetBaseGeom()->GetRootTM(m_mOffset, m_vOffset);
    GetBaseGeom()->Parent()->GetLocalMatPos(m_mOffset, m_vOffset);
    mmtmul(m_mOffset, m_pCuts[0].pKeyFrame->mOrientation);

    REF rFade = CComRead(g_pEngineData->GetSceneCom(), "rFadeFullScreen");
    m_pFadeFullScreen = static_cast<ZFadeFullScreen *>(ZGEOM::RefToPtr(rFade));
    if (!m_pFadeFullScreen) {
        m_pFadeFullScreen = static_cast<ZFadeFullScreen *>(
            g_pEngineData->m_pRoot->CreateGeom("FadeFullScreen", GEOMCLASS_FadeFullScreen, true));
        m_pFadeFullScreen->DoInit();
    }
}

// 0x001f2858: ZCutSequenceCamera::Command (308 bytes)
int32 ZCutSequenceCamera::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgStartScene || Msg == m_msgActivate) {
        if (m_msgStartScene) {
            m_pActivateGeom = static_cast<ZGEOM *>(pData);
        }
        m_iCurrentCut = 0;
        m_iNextKeyFrame = 1;
        m_iCurrentKeyFrame = 0;
        m_fStartFrame = static_cast<float>(g_pSysInterface->FrameTime) * 25.0f - static_cast<float>(m_pCuts[0].pKeyFrame->iFrame);
        StartFade(m_pCuts[m_iCurrentCut]);
        SetCutProperties();
        ActivateCamera();
        m_bActive = true;
        return 0;
    }
    if (Msg == m_msgDeactivate) {
        StopFade();
        DeactivateCamera();
        m_bActive = false;
        if (m_pActivateGeom) {
            m_pBaseGeom->SendCommand(m_pActivateGeom, m_msgCutEnd, 0);
        }
    }
    return 0;
}

// 0x001f298c: ZCutSequenceCamera::FrameUpdate (1284 bytes)
void ZCutSequenceCamera::FrameUpdate() {
    if (!m_bActive)
        return;

    if (!m_bMustFinish) {
        bool bTerminateCutSequence = a_DropCutSequence1.Digital() || a_DropCutSequence2.Digital();
        switch (m_iInputState) {
        case 0:
            if (bTerminateCutSequence)
                m_iInputState = 1;
            break;
        case 1:
            if (!bTerminateCutSequence) {
                m_pBaseGeom->SendCommand(m_msgDeactivate, 0, 0);
                m_iInputState = 0;
            }
            break;
        }
    }

    float fCurrentFrame = static_cast<float>(g_pSysInterface->FrameTime) * 25.0f;
    float fFrame = fCurrentFrame - m_fStartFrame;
    uint32 iFrame = static_cast<int32>(fFrame);

    while (iFrame >= m_pCuts[m_iCurrentCut].pKeyFrame[m_iNextKeyFrame].iFrame) {
        m_iCurrentKeyFrame++;
        if (m_iCurrentKeyFrame >= m_pCuts[m_iCurrentCut].iKeyFrameNum - 1) {
            m_iCurrentKeyFrame = 0;
            m_iCurrentCut++;
            if (m_iCurrentCut >= m_iCutNum) {
                m_pBaseGeom->SendCommand(m_pBaseGeom, m_msgDeactivate, 0);
                if (g_pSysInterface->GetOption("CutsceneEndStopsEngine", 0))
                    g_pSysInterface->CloseDown();
                return;
            }
            StartFade(m_pCuts[m_iCurrentCut]);
            SetCutProperties();
        }
        m_iNextKeyFrame = m_iCurrentKeyFrame < m_pCuts[m_iCurrentCut].iKeyFrameNum - 1
            ? m_iCurrentKeyFrame + 1
            : m_pCuts[m_iCurrentCut].iKeyFrameNum - 1;
    }

    SCut sCurrentCut = m_pCuts[m_iCurrentCut];
    float fNextFrameKey = static_cast<float>(sCurrentCut.pKeyFrame[m_iNextKeyFrame].iFrame - sCurrentCut.pKeyFrame[m_iCurrentKeyFrame].iFrame);
    float fWeight = 1.0f;
    if (fNextFrameKey > 0.0f) {
        fWeight = (fFrame - static_cast<float>(sCurrentCut.pKeyFrame[m_iCurrentKeyFrame].iFrame)) / static_cast<float>(sCurrentCut.pKeyFrame[m_iNextKeyFrame].iFrame - sCurrentCut.pKeyFrame[m_iCurrentKeyFrame].iFrame);
        if (fWeight > 1.0f)
            fWeight = 1.0f;
    }

    M33 mRot;
    M33 mRot1;
    M33 mRot2;
    V3 vPos;
    V3 vPos1;
    V3 vPos2;
    vcopy(vPos1, sCurrentCut.pKeyFrame[m_iCurrentKeyFrame].vPosition);
    vcopy(vPos2, sCurrentCut.pKeyFrame[m_iNextKeyFrame].vPosition);
    vpul(vPos, vPos1, vPos2, fWeight);
    mcpy(mRot, sCurrentCut.pKeyFrame[m_iCurrentKeyFrame].mOrientation);
    mcpy(mRot1, sCurrentCut.pKeyFrame[m_iNextKeyFrame].mOrientation);
    mpul(mRot2, mRot, mRot1, fWeight);
    mcpy(mRot, m_mOffset);
    mmmul(mRot, mRot2);
    m_pBaseGeom->SetMatPos(mRot, vPos);

    V1 fFov = sCurrentCut.pKeyFrame[m_iCurrentKeyFrame].fFov + (sCurrentCut.pKeyFrame[m_iNextKeyFrame].fFov - sCurrentCut.pKeyFrame[m_iCurrentKeyFrame].fFov) * fWeight;
    static_cast<ZCAMERA *>(m_pBaseGeom)->SetFOV(fFov * 57.29578f);
}

// 0x001f2e90: ZCutSequenceCamera::SetCutProperties (364 bytes)
void ZCutSequenceCamera::SetCutProperties() {
    static_cast<ZCAMERA *>(m_pBaseGeom)->CameraCon |= CAMERA_HM3_MAIN_CLASS | CAMERA_HM3_CLASS;
    static_cast<ZCAMERA *>(m_pBaseGeom)->BackCol = m_pCuts[m_iCurrentCut].iBackColor;

    if (!m_pCuts[m_iCurrentCut].bFogEnabled)
        static_cast<ZCAMERA *>(m_pBaseGeom)->CameraCon |= CAMERA_FOG_DISABLED;
    else
        static_cast<ZCAMERA *>(m_pBaseGeom)->CameraCon &= ~CAMERA_FOG_DISABLED;

    if (m_pCuts[m_iCurrentCut].bDisableGates)
        static_cast<ZCAMERA *>(m_pBaseGeom)->CameraCon |= CAMERA_DISABLE_GATES;
    else
        static_cast<ZCAMERA *>(m_pBaseGeom)->CameraCon &= ~CAMERA_DISABLE_GATES;

    static_cast<ZCAMERA *>(m_pBaseGeom)->m_fFogNear = m_pCuts[m_iCurrentCut].fFogNear;
    static_cast<ZCAMERA *>(m_pBaseGeom)->m_fFogFar = m_pCuts[m_iCurrentCut].fFogFar;
    static_cast<ZCAMERA *>(m_pBaseGeom)->Near = m_pCuts[m_iCurrentCut].fClipNear;
    static_cast<ZCAMERA *>(m_pBaseGeom)->Far = m_pCuts[m_iCurrentCut].fClipFar;

    ZPostFilterEvent *pPostFilter =
        static_cast<ZPostFilterEvent *>(m_pBaseGeom->FindEvent("PostFilter"));
    ZCutSequencePostFilterCollectionEvent *pCollection =
        static_cast<ZCutSequencePostFilterCollectionEvent *>(
            m_pBaseGeom->FindEvent("CutSequencePostFilterCollection"));
    if (pPostFilter && pCollection) {
        uint32 iPrim = pCollection->GetPostfilterIndex(m_iCurrentCut);
        pPostFilter->SetiPrim(iPrim);
        pPostFilter->FrameUpdate();
    }
}

// 0x001f2ffc: ZCutSequenceCamera::ActivateCamera (764 bytes)
void ZCutSequenceCamera::ActivateCamera() {
    if (g_lNoCutSeqCamera == 0) {
        REFTAB *pCameraList =
            static_cast<REFTAB *>(g_pSysInterface->WindowFirst->GetCameraList());
        if (pCameraList) {
            RefRun RRun;
            pCameraList->RunInitNxtRef(&RRun);
            REF rCam = pCameraList->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZCAMERA *pCamera = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(rCam));
                if (pCamera && (pCamera->CameraCon & CAMERA_ACTIVE)) {
                    if (strcmp(pCamera->m_pBaseGeom->Name(), "OsdCamera") != 0) {
                        pCamera->DeactivateCam();
                        m_rtDeactivatedCameras.Add(rCam);
                    }
                }
                rCam = pCameraList->RunNxtRef(&RRun);
            }
        }

        g_pSysInterface->WindowFirst->AddCamera(static_cast<ZCAMERA *>(m_pBaseGeom), 0, 0.0f);
        g_pSysInterface->WindowFirst->InitCamera(static_cast<ZCAMERA *>(m_pBaseGeom));
        static_cast<ZCAMERA *>(m_pBaseGeom)->ActivateCam();
        m_bPushedCameraMode = false;
        ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
        if (pHitman) {
            ZHM3Camera *pCamera = pHitman->m_pCameraControl;
            if (pCamera->GetCurrentCameraMode() != ZHM3Camera::eClosetCamera) {
                pCamera->PushCameraMode(ZHM3Camera::e3rdPersonCamera);
                m_bPushedCameraMode = true;
            }
        }
        g_pSysInterface->WindowFirst->m_lInCutSequence++;

        const ZBaseGeom *pBaseGeom = m_pBaseGeom->m_pBaseGeom->ParentGroup()->m_pBaseGeom;
        while (pBaseGeom) {
            if (!IsGeomType<ZCAMERA>(pBaseGeom)) {
                ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
                if (pGeom->FindEvent("MatPosAnim")) {
                    pGeom->SendCommand(m_msgActivate, 0, 0);
                }
            }
            m_pBaseGeom->m_pBaseGeom->ParentGroup()->RecurGetNext(&pBaseGeom);
        }

        if (g_pSysInterface->m_pSoundDll) {
            m_pPlayerListener = g_pSysInterface->m_pSoundDll->GetPlayerListener();
            g_pSysInterface->m_pSoundDll->SetPlayerListener(*static_cast<ZGEOM *>(0));
            g_pSysInterface->m_pSoundDll->SetCameraListener(*m_pBaseGeom);
        }
    }
}

// 0x001f32f8: ZCutSequenceCamera::DeactivateCamera (600 bytes)
void ZCutSequenceCamera::DeactivateCamera() {
    if (g_lNoCutSeqCamera == 0) {
        static_cast<ZCAMERA *>(m_pBaseGeom)->DeactivateCam();

        g_pSysInterface->WindowFirst->RemoveCamera(static_cast<ZCAMERA *>(m_pBaseGeom), 0);
        g_pSysInterface->WindowFirst->GetCameraList();

        if (&m_rtDeactivatedCameras) {
            RefRun RRun;
            (&m_rtDeactivatedCameras)->RunInitNxtRef(&RRun);
            REF Ref = (&m_rtDeactivatedCameras)->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZCAMERA *pCamera = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(Ref));
                if (pCamera) {
                    pCamera->ActivateCam();
                }
                Ref = (&m_rtDeactivatedCameras)->RunNxtRef(&RRun);
            }
        }

        g_pSysInterface->WindowFirst->m_lInCutSequence--;
        ZHitman3 *pHitman = GetHM3GameData()->GetHitman();
        if (pHitman && m_bPushedCameraMode) {
            pHitman->m_pCameraControl->PopCameraMode(ZHM3Camera::eNoCamera);
        }

        const ZBaseGeom *pBaseGeom = m_pBaseGeom->m_pBaseGeom->ParentGroup()->m_pBaseGeom;
        while (pBaseGeom) {
            if (!IsGeomType<ZCAMERA>(pBaseGeom)) {
                ZGEOM *pGeom = pBaseGeom->m_pExtraGeom;
                if (pGeom->FindEvent("MatPosAnim")) {
                    pGeom->SendCommand(m_msgDeactivate, 0, 0);
                }
            }
            m_pBaseGeom->m_pBaseGeom->ParentGroup()->RecurGetNext(&pBaseGeom);
        }

        if (g_pSysInterface->m_pSoundDll) {
            g_pSysInterface->m_pSoundDll->SetPlayerListener(*m_pPlayerListener);
            g_pSysInterface->m_pSoundDll->SetCameraListener(
                *ZGEOM::RefToPtr(g_pSysInterface->WindowFirst->GetCamera(0)));
        }
    }
}

// 0x001f3550: ZCutSequenceCamera::StartFade (164 bytes)
void ZCutSequenceCamera::StartFade(SCut &sCut) {
    if (m_pFadeFullScreen) {
        static_cast<ZCAMERA *>(m_pBaseGeom)->AddAlwaysDrawGeom(m_pFadeFullScreen->m_pBaseGeom);
        m_pFadeFullScreen->m_fStartFrame = static_cast<float>(g_pSysInterface->FrameTime) * 25.0f;
        memcpy(&m_pFadeFullScreen->m_sCut, &sCut, sizeof(SCut));
    }
}

// 0x001f35f4: ZCutSequenceCamera::StopFade (20 bytes)
void ZCutSequenceCamera::StopFade() {
    if (m_pFadeFullScreen) {
        m_pFadeFullScreen->StopFade();
    }
}

// 0x001f3608: ZCutSequencePlayer::ZCutSequencePlayer (120 bytes)
ZCutSequencePlayer::ZCutSequencePlayer()
    : m_rActivater(0), m_rReplyToWhenReady(0), m_rSound(0), m_bSoundStart(false) {
    m_msgStartScene = g_pEngineData->RegisterZMsg("CutSequence_StartScene", 0, 0, 0);
}

// 0x001f3680: ZCutSequencePlayer::Init (348 bytes)
void ZCutSequencePlayer::Init() {
    m_msgCutEnd = g_pEngineData->RegisterZMsg("CutEnd", 0, 0, 0);
    m_msgStart = g_pEngineData->RegisterZMsg("CutSequence_Start", 0, 0, 0);
    m_msgStartScene = g_pEngineData->RegisterZMsg("CutSequence_StartScene", 0, 0, 0);
    m_msgReplyWhenReady = g_pEngineData->RegisterZMsg("ReplyWhenReady", 0, 0, 0);
    m_EntryPosition = 0;
    if (static_cast<ZLIST *>(m_pBaseGeom)->m_pZList->Count()) {
        static_cast<ZLIST *>(m_pBaseGeom)->m_pZList->Count();
    }
    if (static_cast<ZLIST *>(m_pBaseGeom)->m_pZList) {
        RefRun objects;
        static_cast<ZLIST *>(m_pBaseGeom)->m_pZList->RunInitNxtRef(&objects);
        REF object = static_cast<ZLIST *>(m_pBaseGeom)->m_pZList->RunNxtRef(&objects);
        while (objects._RunPtr) {
            ZGEOM::RefToPtr(object);
            object = static_cast<ZLIST *>(m_pBaseGeom)->m_pZList->RunNxtRef(&objects);
        }
    }
    m_bIsCutSequencePlaying = false;
}

// 0x001f37dc: ZCutSequencePlayer::FrameUpdate (136 bytes)
void ZCutSequencePlayer::FrameUpdate() {
    if (m_bSoundStart && m_rSound) {
        ZSoundObject *pSound = g_pEngineData->SRefToPtr(m_rSound);
        if (!pSound || pSound->m_fLatency != 0.0f) {
            PlayCutScene();
            m_bSoundStart = false;
        }
    }
    if (m_bAutoStart) {
        m_bAutoStart = false;
        PlayCutScene();
    }
}

// 0x001f3864: ZCutSequencePlayer::Command (580 bytes)
int32 ZCutSequencePlayer::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgCutEnd) {
        StopSound();
        ZOSD *pOSD = GetHM3GameData()->GetOSD();
        if (pOSD) {
            pOSD->ClearSubtitle();
        }
        m_bIsCutSequencePlaying = false;
        if (static_cast<ZLIST *>(m_pBaseGeom)->m_pZList->Count() - 2 < m_EntryPosition) {
            m_EntryPosition = 0;
            if (m_rActivater) {
                ZGEOM *owner = m_pBaseGeom;
                owner->SendCommand(m_rActivater, m_msgCutEnd,
                    reinterpret_cast<void *>(owner->GetRef()));
                m_rActivater = 0;
            }
            return 0;
        }
        PlayCutScene();
        return 0;
    }

    if (Msg == m_msgStartScene) {
        bool bExternalCutscene = false;
        if (GetHM3GameData()->GetHitman()) {
            bExternalCutscene = GetHM3GameData()->GetHitman()->m_bDeathSequenceActive;
        }

        int32 lWaitForQueue = 0;
        CComRead hitmanDisabledCom(g_pEngineData->GetSceneCom(), "HitmanDisabled");
        int32 lHitmanDisabled = hitmanDisabledCom;
        if (lHitmanDisabled || bExternalCutscene || g_pSysInterface->WindowFirst->m_lInCutSequence) {
            lWaitForQueue = 1;
        }

        if (static_cast<uint8>(lWaitForQueue)) {
            REF rThis = m_pBaseGeom->GetRef();

            CComRead queueCom(g_pEngineData->GetSceneCom(), "16_9_Queue");
#if defined(OPENBLOOD_TARGET_PS2)
            int32 lQueue = queueCom;
#else
            REF lQueue = queueCom;
#endif
            char szDebugText[128];
            LINKREFTAB *pQueue = reinterpret_cast<LINKREFTAB *>(lQueue);
            if (pQueue && !pQueue->Find(rThis)) {
                SCutSequenceQueueEntry *pEntry =
                    reinterpret_cast<SCutSequenceQueueEntry *>(pQueue->Add(rThis));
                pEntry->rActivater = m_rActivater;
                pEntry->lMsgStartScene = m_msgStartScene;
            }
            return 0;
        }

        m_rActivater = pData ? *static_cast<REF *>(pData) : 0;
        PlayCutScene();
        return 0;
    }

    if (Msg == m_msgReplyWhenReady) {
        if (pData) {
            REF *pActivater = static_cast<REF *>(pData);
            m_rReplyToWhenReady = *pActivater;
            *pActivater = 0;
        }
    }
    return 0;
}

// 0x001f3aa8: ZCutSequencePlayer::PlayCutScene (612 bytes)
void ZCutSequencePlayer::PlayCutScene() {
    if (g_pSysInterface->m_pSoundDll && m_rSoundIndex && !m_rSound) {
        m_rSound = GetBaseGeom()->m_pBaseGeom->ParentGroup()->AddSound2d(m_rSoundIndex);
        ZSoundObject *pSound = g_pEngineData->SRefToPtr(m_rSound);
        if (pSound) {
            pSound->m_dwPriority = 9;
            m_bSoundStart = true;
            return;
        }
    }

    if (g_pSysInterface->m_pSoundDll && m_rSound) {
        ZSoundObject *pSound = g_pEngineData->SRefToPtr(m_rSound);
        if (pSound) {
            pSound->m_lDeltaPitch = -20 - pSound->m_lPitch;
            pSound->m_lPitch = -20;
        }
    }

    if (m_rReplyToWhenReady) {
        GetBaseGeom()->SendCommand(m_rReplyToWhenReady,
            g_pEngineData->RegisterZMsg("Ready", 0, 0, 0), 0);
        m_rReplyToWhenReady = 0;
    }

    m_bIsCutSequencePlaying = true;
    if (static_cast<ZLIST *>(GetBaseGeom())->m_pZList->Count() - 2 < m_EntryPosition)
        return;

    ZGEOM *pGeomList =
        ZGEOM::RefToPtr(static_cast<ZLIST *>(GetBaseGeom())->m_pZList->GetRefNr(m_EntryPosition++));
    ZGEOM *pGeomCam =
        ZGEOM::RefToPtr(static_cast<ZLIST *>(GetBaseGeom())->m_pZList->GetRefNr(m_EntryPosition++));
    if (!pGeomList)
        return;
    if (!pGeomCam)
        return;
    if (!IsGeomType<ZLIST>(pGeomList))
        return;
    if (!IsGeomType<ZCAMERA>(pGeomCam))
        return;

    GetBaseGeom()->SendCommand(pGeomList, m_msgStart, GetBaseGeom());
    GetBaseGeom()->SendCommand(pGeomCam, m_msgStartScene, GetBaseGeom());
}

// 0x001f3d0c: ZCutSequencePlayer::StopSound (24 bytes)
void ZCutSequencePlayer::StopSound() {
    Audio::StopSound(m_rSound);
}

// 0x001f3d24: __static_initialization_and_destruction_0 (1512 bytes)

// 0x001f430c: global constructors keyed to g_lNoCutSeqCamera (28 bytes)

// 0x001f4328: global destructors keyed to g_lNoCutSeqCamera (28 bytes)

// 0x004497a8: ZFadeFullScreen::~ZFadeFullScreen (36 bytes)
// 0x004497cc: ZFadeFullScreen::~ZFadeFullScreen (52 bytes)
ZFadeFullScreen::~ZFadeFullScreen() {}

// 0x00449800: ZCutSequenceCamera::~ZCutSequenceCamera (72 bytes)
ZCutSequenceCamera::~ZCutSequenceCamera() {
#if !defined(OPENBLOOD_TARGET_PS2)
    delete[] m_pOwnedCuts;
#endif
}

// 0x00449848: ZCutSequenceCamera::~ZCutSequenceCamera (88 bytes)

// 0x004498a0: ZCutSequencePlayer::~ZCutSequencePlayer (100 bytes)
// 0x00449904: ZCutSequencePlayer::~ZCutSequencePlayer (120 bytes)
ZCutSequencePlayer::~ZCutSequencePlayer() {
    return;
}

// 0x0044997c: ZFadeFullScreen::GetProperties (12 bytes)
const ZPropertyInfo &ZFadeFullScreen::GetProperties() const {
    return Info;
}

// 0x00449988: ZFadeFullScreen::GetObjectId (12 bytes)
TypeID ZFadeFullScreen::GetObjectId() const {
    return m_Id;
}

// 0x00449994: ZFadeFullScreen::GetObjectIdAndMask (28 bytes)
void ZFadeFullScreen::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004499b0: ZFadeFullScreen::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZFadeFullScreen::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004499bc: ZFadeFullScreen::WantDrawBufferControl (8 bytes)
bool ZFadeFullScreen::WantDrawBufferControl() { return true; }

// 0x004499c4: ZCutSequenceCamera::GetProperties (12 bytes)
const ZPropertyInfo &ZCutSequenceCamera::GetProperties() const {
    return Info;
}

// 0x004499d0: ZCutSequenceCamera::CopyData (8 bytes)
void ZCutSequenceCamera::CopyData(ZEventBase *pSource) {}

// 0x004499d8: ZCutSequencePlayer::GetProperties (12 bytes)
const ZPropertyInfo &ZCutSequencePlayer::GetProperties() const {
    return Info;
}

// 0x004499e4: ZCutSequencePlayer::CopyData (8 bytes)
void ZCutSequencePlayer::CopyData(ZEventBase *pSource) {}

// 0x004499ec: std::allocator<ZGEOM*>::deallocate (40 bytes)
void std::allocator<ZGEOM *>::deallocate(ZGEOM **__p, unsigned int __n) {
    if (__p) {
        ::operator delete(__p);
    }
}

// 0x00449a14: ZGeomValidator<ZFadeFullScreen>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZFadeFullScreen>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00449a28: ZFactoryProducer<ZFadeFullScreen>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZFadeFullScreen>::Create(ZGEOMCLASSINFO &);

// 0x00449a70: ZFactoryProducer<ZCutSequenceCamera>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZCutSequenceCamera>::Create(ZROUTCLASSINFO &);

// 0x00449acc: ZFactoryProducer<ZCutSequencePlayer>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZCutSequencePlayer>::Create(ZROUTCLASSINFO &);

// 0x00449b28: znew_placement<ZFadeFullScreen, char const*, ZBaseGeom*> (68 bytes)
template ZFadeFullScreen *znew_placement<ZFadeFullScreen, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

