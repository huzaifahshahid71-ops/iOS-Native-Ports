#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/system/debugbreak.h"
#include "engine/system/abs.h"
#include "hitman3/camera/hm3overlaycameraclass.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/zwindows/zwinpic.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zmath.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/camera/hm3camera.h"
#include "hitman3/characters/zhitman3.h"
#include "engine/zstdlib/ccom.h"
#include "engine/drawing/old/zdrawbuffer.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/renderviewbase.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "hitman3/characters/hm3itemtype.h"
#include "hitman3/camera/hm3camera1stperson.h"
#include "engine/fysix/fysix_vector.h"
#include "openblood/crt.h"

float g_fPIPBorderPrcSize = 0.05f;

TypeID ZHM3OverlayCameraClass::m_Id = 0;
TypeID ZHM3OverlayCameraClass::m_Mask = 0;
ZFactoryProducer<ZHM3OverlayCameraClass> ZHM3OverlayCameraClass_Producer(0x40041b,
    ZGEOMCLASSINFO("ZHM3OverlayCameraClass", sizeof(ZHM3OverlayCameraClass), 0, 0x40041b, 0, "ZCAMERA",
        ZGeomValidator<ZHM3OverlayCameraClass>::SetTypeIDAndMask, &ZHM3OverlayCameraClass::m_Id,
        &ZHM3OverlayCameraClass::m_Mask));
ZGEOMCLASSINFO &ZHM3OverlayCameraClass::m_OldClassInfo = ZHM3OverlayCameraClass_Producer.m_Data;
TypeID ZHM3ScopeNumberDisplay::m_Id = 0;
TypeID ZHM3ScopeNumberDisplay::m_Mask = 0;
ZFactoryProducer<ZHM3ScopeNumberDisplay> ZHM3ScopeNumberDisplay_Producer(0x100461,
    ZGEOMCLASSINFO("ZHM3ScopeNumberDisplay", sizeof(ZHM3ScopeNumberDisplay), 0, 0x100461, 0, "ZGROUP",
        ZGeomValidator<ZHM3ScopeNumberDisplay>::SetTypeIDAndMask, &ZHM3ScopeNumberDisplay::m_Id,
        &ZHM3ScopeNumberDisplay::m_Mask));
ZGEOMCLASSINFO &ZHM3ScopeNumberDisplay::m_OldClassInfo = ZHM3ScopeNumberDisplay_Producer.m_Data;

// 0x00308648: ZHM3OverlayCameraClass::GetSniper (12 bytes)
void ZHM3OverlayCameraClass::GetSniper(REF &ref) {
    ZDebugBreak();
}

// 0x00308654: ZHM3OverlayCameraClass::GetBinoculars (12 bytes)
void ZHM3OverlayCameraClass::GetBinoculars(REF &ref) {
    ZDebugBreak();
}

// 0x00308660: ZHM3OverlayCameraClass::GetKeyhole (12 bytes)
void ZHM3OverlayCameraClass::GetKeyhole(REF &ref) {
    ZDebugBreak();
}

// 0x0030866c: ZHM3OverlayCameraClass::GetEventCameraOverlay (12 bytes)
void ZHM3OverlayCameraClass::GetEventCameraOverlay(REF &rRef) {
    ZDebugBreak();
}

// 0x00308678: ZHM3OverlayCameraClass::GetCloset (12 bytes)
void ZHM3OverlayCameraClass::GetCloset(REF &rRef) {
    ZDebugBreak();
}

// 0x00308684: ZHM3OverlayCameraClass::SetSniper (52 bytes)
void ZHM3OverlayCameraClass::SetSniper(const REF &ref) {
    m_pSniperOverlay = static_cast<ZGROUP *>(g_pEngineData->GeomRefToPtr(ref));
}

// 0x003086b8: ZHM3OverlayCameraClass::SetBinoculars (52 bytes)
void ZHM3OverlayCameraClass::SetBinoculars(const REF &ref) {
    m_pBinocularOverlay = static_cast<ZGROUP *>(g_pEngineData->GeomRefToPtr(ref));
}

// 0x003086ec: ZHM3OverlayCameraClass::SetKeyhole (52 bytes)
void ZHM3OverlayCameraClass::SetKeyhole(const REF &ref) {
    m_pKeyholeOverlay = static_cast<ZGROUP *>(g_pEngineData->GeomRefToPtr(ref));
}

// 0x00308720: ZHM3OverlayCameraClass::SetEventCameraOverlay (52 bytes)
void ZHM3OverlayCameraClass::SetEventCameraOverlay(const REF &rRef) {
    m_pEventCameraOverlay = static_cast<ZGROUP *>(g_pEngineData->GeomRefToPtr(rRef));
}

// 0x00308754: ZHM3OverlayCameraClass::SetCloset (52 bytes)
void ZHM3OverlayCameraClass::SetCloset(const REF &rRef) {
    m_pClosetOverlay = static_cast<ZGROUP *>(g_pEngineData->GeomRefToPtr(rRef));
}

// 0x00308788: ZHM3OverlayCameraClass::PostLoad (120 bytes)
bool ZHM3OverlayCameraClass::PostLoad(ISerializerStream &stream) {
    ZCAMERA::PostLoad(stream);
    float vViewport[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
    SetViewport(vViewport);
    CameraType = 5;
    m_lGeomControl |= GEOMCTRL_Display | GEOMCTRL_DispBound;
    return true;
}

// 0x00308800: ZHM3OverlayCameraClass::ZHM3OverlayCameraClass (284 bytes)
ZHM3OverlayCameraClass::ZHM3OverlayCameraClass(const char *Name, ZBaseGeom *pBaseGeom) : ZCAMERA(Name, pBaseGeom) {
    m_pSniperOverlay = 0;
    m_pKeyholeOverlay = 0;
    m_pBinocularOverlay = 0;
    m_pClosetOverlay = 0;
    m_pSniperShutter = 0;
    m_bZoomShutterActive = false;
    m_fOverlayDistance = -495.0f;
    m_iChangeFOVStatus = 0;
    m_fOverlayBumpDistance = 0.0f;
    m_fOverlayEaseInDistance = 0.0f;
    m_bUseEaseIn = false;
    m_pBorderSeperator = 0;
    m_pBorderBottomRight = 0;
    m_pBorderTopLeft = 0;
    m_eBorderType = eTop;
    memset(m_ViewSize, 0, sizeof(m_ViewSize));
    m_msgGetFrameNr = g_pEngineData->RegisterZMsg("MSG_GetMatPosFrameNr", 0, 0, 0);
    m_msgActivate = g_pEngineData->RegisterZMsg("Activate", 0, 0, 0);
    float vViewport[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
    ZCAMERA::SetViewport(vViewport);
    m_eCurrentOverLayType = eNone;
}

// 0x0030891c: ZHM3OverlayCameraClass::ClassInit (64 bytes)
void ZHM3OverlayCameraClass::ClassInit() {
    EnableClassCall(ZEventBase::ROUTCASE_FrameUpdate);
    CameraCon |= CAMERA_DISABLE_GATES | CAMERA_FOG_DISABLED | CAMERA_OVERLAY;
}

// 0x0030895c: ZHM3OverlayCameraClass::CopyData (96 bytes)
void ZHM3OverlayCameraClass::CopyData(const ZGEOM *pZSourceGeom) {
    ZCAMERA::CopyData(pZSourceGeom);
    const ZHM3OverlayCameraClass *pSource = static_cast<const ZHM3OverlayCameraClass *>(pZSourceGeom);
    m_pSniperOverlay = pSource->m_pSniperOverlay;
    m_pKeyholeOverlay = pSource->m_pKeyholeOverlay;
    m_pBinocularOverlay = pSource->m_pBinocularOverlay;
    m_pClosetOverlay = pSource->m_pClosetOverlay;
    m_pEventCameraOverlay = pSource->m_pEventCameraOverlay;
    m_pShutter = pSource->m_pShutter;
}

// 0x003089bc: ZHM3OverlayCameraClass::ActivateOverlay (1084 bytes)
void ZHM3OverlayCameraClass::ActivateOverlay(EOverlayType eType, IView *pView) {
    m_fOverlayDistance = -495.0f;
    m_fOverlayBumpDistance = 0.0f;
    m_fOverlayEaseInDistance = 0.0f;
    m_eCurrentOverLayType = eType;
    switch (eType) {
    case eSniper:
        if (!m_pActiveOverlay) {
            m_pActiveOverlay = m_pSniperOverlay;
        }
        if (static_cast<int32>(CComRead(g_pEngineData->GetSceneCom(), "USECENTER")) == 0) {
            m_bUseEaseIn = true;
        } else {
            m_bUseEaseIn = false;
            m_fOverlayEaseInDistance = 25.0f;
        }
        break;
    case eBinoculars:
        m_pActiveOverlay = m_pBinocularOverlay;
        m_bUseEaseIn = false;
        break;
    case eKeyhole:
        m_pActiveOverlay = m_pKeyholeOverlay;
        m_bUseEaseIn = false;
        break;
    case eCloset:
        m_pActiveOverlay = m_pClosetOverlay;
        m_bUseEaseIn = false;
        break;
    case eEventCameraOverlay:
        m_pActiveOverlay = m_pEventCameraOverlay;
        m_bUseEaseIn = false;
        break;
    default:
        m_pActiveOverlay = m_pSniperOverlay;
        m_bUseEaseIn = false;
        break;
    }
    SetCameraRoot(m_pActiveOverlay->GetRef());
    if (m_pActiveOverlay) {
        m_pShutter = static_cast<ZGROUP *>(m_pActiveOverlay->FindGeom("shutter", 0));
        if (!m_pShutter) {
            m_pShutter = static_cast<ZGROUP *>(m_pActiveOverlay->FindGeom("frame_shutter", 0));
        }
        ZGEOM *pGeom = m_pActiveOverlay->FindGeom("DISTANCE", 0);
        if (pGeom && IsGeomType<ZHM3ScopeNumberDisplay>(pGeom)) {
            ZBaseGeom *pBaseGeom = pGeom->m_pBaseGeom;
            m_pDistanceDigitsGroup = static_cast<ZHM3ScopeNumberDisplay *>(pGeom);
            AddAlwaysDrawGeom(pBaseGeom);
        }
        pGeom = m_pActiveOverlay->FindGeom("ZOOM", 0);
        if (pGeom && IsGeomType<ZHM3ScopeNumberDisplay>(pGeom) && eType == eBinoculars) {
            sSuitcaseItem suitcaseItem;
            if (GetHM3GameData()->GetLevelLinking()->GetSuitcaseItem(eHM3Binoculars, suitcaseItem)) {
                if (suitcaseItem.lUpgradeMask & (1 << IU_IMPROVED_BINOCULAR_OPTICS)) {
                    pGeom->MakeActive();
                    ZBaseGeom *pBaseGeom = pGeom->m_pBaseGeom;
                    m_pZoomDigitsGroup = static_cast<ZHM3ScopeNumberDisplay *>(pGeom);
                    AddAlwaysDrawGeom(pBaseGeom);
                } else {
                    pGeom->MakeInactive();
                    m_pZoomDigitsGroup = 0;
                }
            }
        }
        m_pRotateGroup = static_cast<ZGROUP *>(m_pActiveOverlay->FindGeom("Hilights_01", 0));
        m_pBorderSeperator = static_cast<ZWINPIC *>(m_pActiveOverlay->FindGeom("Border_Seperator", 0));
        m_pBorderTopLeft = static_cast<ZWINPIC *>(m_pActiveOverlay->FindGeom("Border_TopLeft", 0));
        m_pBorderBottomRight = static_cast<ZWINPIC *>(m_pActiveOverlay->FindGeom("Border_BottomRight", 0));
        if (m_pBorderTopLeft) {
            m_pBorderTopLeft->Hide(true);
        }
        if (m_pBorderBottomRight) {
            m_pBorderBottomRight->Hide(true);
        }
    } else {
        m_pShutter = 0;
        m_pDistanceDigitsGroup = 0;
        m_pZoomDigitsGroup = 0;
        m_pRotateGroup = 0;
        m_pBorderSeperator = 0;
    }
    if (!pView) {
        int32 lUseCenter = static_cast<int32>(CComRead(g_pEngineData->GetSceneCom(), "USECENTER"));
        if (m_eCurrentOverLayType == eSniper && lUseCenter) {
            IView *p = g_pSysInterface->WindowFirst->FindView(50);
            p->AddCamera(this);
        } else {
            g_pSysInterface->WindowFirst->AddCamera(this, 0, 1200.0f);
        }
    }
}

// 0x00308df8: ZHM3OverlayCameraClass::SetViewSize (68 bytes)
void ZHM3OverlayCameraClass::SetViewSize(float fXMin, float fYMin, float fXMax, float fYMax) {
    m_ViewSize[0] = static_cast<int32>(fXMin);
    m_ViewSize[1] = static_cast<int32>(fYMin);
    m_ViewSize[2] = static_cast<int32>(fXMax);
    m_ViewSize[3] = static_cast<int32>(fYMax);
    UpdateBorder();
}

// 0x00308e3c: ZHM3OverlayCameraClass::UpdateBorder (496 bytes)
void ZHM3OverlayCameraClass::UpdateBorder() {
    if (!m_pBorderSeperator) {
        return;
    }
    float fWidth = m_ViewSize[2] - m_ViewSize[0];
    float fHeight = m_ViewSize[3] - m_ViewSize[1];
    V2 vScale;
    switch (m_eBorderType) {
    case eTop:
        vScale[0] = fWidth / m_pBorderSeperator->GetOriginalSizeX();
        vScale[1] = fHeight / m_pBorderSeperator->GetOriginalSizeY() * g_fPIPBorderPrcSize;
        break;
    case eLeft:
        vScale[0] = fWidth / m_pBorderSeperator->GetOriginalSizeX() * g_fPIPBorderPrcSize;
        vScale[1] = fHeight / m_pBorderSeperator->GetOriginalSizeY();
        break;
    }
    m_pBorderSeperator->SetScale(vScale, false);
    m_pBorderSeperator->SetPos(0.0f, 0.0f, 0.0f);
    m_pBorderSeperator->SetModified();
}

// 0x0030902c: ZHM3OverlayCameraClass::SetupTopLeftBorder (12 bytes)
void ZHM3OverlayCameraClass::SetupTopLeftBorder(float fWidth, float fHeight) {
    char szDebugText[0x10];
}

// 0x00309038: ZHM3OverlayCameraClass::HideTopLeftBorder (72 bytes)
void ZHM3OverlayCameraClass::HideTopLeftBorder(bool bHide) {
    if (m_pBorderTopLeft) {
        bool bHidden = (m_pBorderTopLeft->m_pBaseGeom->m_lControl & BASEGEOM_Hidden) != 0;
        if (bHidden != bHide) {
            m_pBorderTopLeft->Hide(bHide);
        }
    }
}

// 0x00309080: ZHM3OverlayCameraClass::DeactivateOverlay (280 bytes)
void ZHM3OverlayCameraClass::DeactivateOverlay(IView *pView) {
    if (m_pDistanceDigitsGroup) {
        RemoveAlwaysDrawGeom(m_pDistanceDigitsGroup->m_pBaseGeom);
        m_pDistanceDigitsGroup = 0;
    }
    if (m_pZoomDigitsGroup) {
        RemoveAlwaysDrawGeom(m_pZoomDigitsGroup->m_pBaseGeom);
        m_pZoomDigitsGroup = 0;
    }
    m_pActiveOverlay = 0;
    if (!pView) {
        int32 lValue = CComRead(g_pEngineData->GetSceneCom(), "USECENTER");
        if (m_eCurrentOverLayType == eSniper && lValue) {
            g_pSysInterface->WindowFirst->FindView(0x32)->RemoveCamera(this);
        } else {
            g_pSysInterface->WindowFirst->RemoveCamera(this, 0);
        }
    }
    m_eCurrentOverLayType = eNone;
}

// 0x00309198: ZHM3OverlayCameraClass::ClassFrameUpdate (364 bytes)
void ZHM3OverlayCameraClass::ClassFrameUpdate() {
    if (m_pActiveOverlay) {
        UpdateOverlayEaseIn();
        UpdateOverlayBumpDistance();
        switch (m_eCurrentOverLayType) {
        case eSniper:
        case eBinoculars:
        case eKeyhole:
        case eCloset:
            GetHM3GameData()->SetHeartBeatAmplitudeMultiplier(1.0f);
        }
        M33 cameraMatrix;
        V3 cameraPosition;
        if ((m_pActiveOverlay && m_pActiveOverlay == m_pKeyholeOverlay) || m_pActiveOverlay == m_pClosetOverlay) {
            UpdateViewPosition(cameraMatrix, cameraPosition);
        } else {
            V3 direction;
            zmath::vset(direction, 0.0f, 0.0f, 1.0f);
            createmat(cameraMatrix, direction, 0);
            cameraPosition[0] = 0.0f;
            cameraPosition[1] = 0.0f;
            cameraPosition[2] = m_fOverlayDistance + m_fOverlayBumpDistance + m_fOverlayEaseInDistance;
        }
        SetRootTM(cameraMatrix, cameraPosition);
        if (m_pActiveOverlay) {
            V3 direction;
            zmath::vset(direction, 0.0f, 0.0f, 1.0f);
            M33 overlayMatrix;
            createmat(overlayMatrix, direction, 0);
            V3 overlayPosition;
            vsetzero(overlayPosition);
            m_pActiveOverlay->SetMatPos(overlayMatrix, overlayPosition);
        }
        UpdateShutter();
        UpdateRotateGroup();
        UpdateDigits();
    }
}

// 0x00309304: ZHM3OverlayCameraClass::UpdateViewPosition (260 bytes)
void ZHM3OverlayCameraClass::UpdateViewPosition(float *m0, float *p0) {
    float fDistance = ZAbs(m_fOverlayDistance);
    ZHM3CameraBase *pCamera = GetHM3GameData()->GetHitman()->CameraControl()->GetCurrentCamera();
    float fYaw = pCamera->GetYaw();
    float fPitch = pCamera->GetPitch();
    if (fYaw < 0.0f) {
        fPitch = -fPitch;
    }
    p0[0] = fDistance * fast_cos(fPitch) * fast_sin(fYaw);
    p0[1] = fDistance * fast_sin(fYaw) * fast_sin(fPitch);
    p0[2] = fDistance * fast_cos(fYaw);
    p0[2] = -ZAbs(p0[2]);
    V3 v0;
    vsetzero(v0);
    vsub(v0, p0);
    vnorm(v0);
    createmat(m0, v0, 0);
}

// 0x00309408: ZHM3OverlayCameraClass::Save (8 bytes)
bool ZHM3OverlayCameraClass::Save(ZSaveGame *pSaveGame) {
    return true;
}

// 0x00309410: ZHM3OverlayCameraClass::Load (8 bytes)
bool ZHM3OverlayCameraClass::Load(ZLoadGame *pLoadGame) {
    return true;
}

// 0x00309418: ZHM3OverlayCameraClass::StartZoomShutter (76 bytes)
void ZHM3OverlayCameraClass::StartZoomShutter() {
    if (m_pShutter) {
        SendCommand(m_pShutter, m_msgActivate, 0);
        m_iChangeFOVStatus = 0;
        m_bZoomShutterActive = true;
    }
}

// 0x00309464: ZHM3OverlayCameraClass::EndZoomShutter (8 bytes)
void ZHM3OverlayCameraClass::EndZoomShutter() {
    m_bZoomShutterActive = false;
}

// 0x0030946c: ZHM3OverlayCameraClass::UpdateShutter (148 bytes)
void ZHM3OverlayCameraClass::UpdateShutter() {
    if (m_bZoomShutterActive) {
        float fFrame;
        SendCommandRecursive(m_pShutter->GetRef(), m_msgGetFrameNr, &fFrame);
        if (5.0f <= fFrame) {
            if (m_iChangeFOVStatus < 2) {
                m_iChangeFOVStatus++;
            }
        }
        if (fFrame < 0.0f) {
            EndZoomShutter();
        }
    }
}

// 0x00309500: ZHM3OverlayCameraClass::UpdateOverlayEaseIn (108 bytes)
void ZHM3OverlayCameraClass::UpdateOverlayEaseIn() {
    if (m_bUseEaseIn) {
        if (25.0001220703125f <= m_fOverlayEaseInDistance) {
            m_bUseEaseIn = false;
            return;
        }
        m_fOverlayEaseInDistance += g_pSysInterface->DeltaFrameTime * 100.0f;
        if (25.0f < m_fOverlayEaseInDistance) {
            m_fOverlayEaseInDistance = 25.0f;
        }
    }
}

// 0x0030956c: ZHM3OverlayCameraClass::UpdateOverlayBumpDistance (72 bytes)
void ZHM3OverlayCameraClass::UpdateOverlayBumpDistance() {
    if (m_fOverlayBumpDistance < 0.0001220703125f) {
        m_fOverlayBumpDistance = 0.0f;
        return;
    }
    m_fOverlayBumpDistance -= g_pSysInterface->DeltaFrameTime * 1600.0f;
}

// 0x003095b4: ZHM3OverlayCameraClass::BumpDistanceToOverlay (48 bytes)
void ZHM3OverlayCameraClass::BumpDistanceToOverlay(float fDistance) {
    if (fDistance < 0.0001220703125f) {
        m_fOverlayBumpDistance = 200.0f;
    } else {
        m_fOverlayBumpDistance = fDistance;
    }
}

// 0x003095e4: ZHM3OverlayCameraClass::UpdateRotateGroup (264 bytes)
void ZHM3OverlayCameraClass::UpdateRotateGroup() {
    if (m_pRotateGroup) {
        M33 rootMatrix;
        mreset(rootMatrix);
        ZGROUP *parent = m_pRotateGroup->m_pBaseGeom->ParentGroup();
        GetHM3GameData()->GetHitman()->m_pCameraControl->GetCameraGeom()->GetRootMat(rootMatrix);
        parent->GetRootMat(rootMatrix);
        M33 rotationMatrix;
        V3 direction;
        V3 up;
        direction[0] = -rootMatrix[6] * rootMatrix[4];
        direction[1] = rootMatrix[8] / rootMatrix[4];
        zmath::vset(up, 0.0f, 0.0f, 1.0f);
        direction[2] = 0.0f;
        createmat(rotationMatrix, direction, up);
        parent->GetLocalMat(rotationMatrix);
        m_pRotateGroup->SetMat(rotationMatrix);
        m_pRotateGroup->SetMoving(true);
    }
}

// 0x003096ec: ZHM3OverlayCameraClass::UpdateDigits (376 bytes)
void ZHM3OverlayCameraClass::UpdateDigits() {
    if (m_pDistanceDigitsGroup) {
        float fDist = 999.9f;
        SScreenSelect Select;
        ZCAMERA *pCameraGeom = GetHM3GameData()->GetHitman()->CameraControl()->GetCameraGeom();
        GetHM3GameData()->GetHitman()->m_pBaseGeom->SetControl(0, COLIMASK_Background);
        if (pCameraGeom && pCameraGeom->GetScreenSelect(&Select, false, COLIMASK_Background | COLIMASK_NoWalk, 25.0f)) {
            V3 pos;
            vreset(pos);
            pCameraGeom->GetRootPoint(pos);
            vsub(Select.p0, Select.p0, pos);
            fDist = vlen(Select.p0) / 100.0f;
        }
        GetHM3GameData()->GetHitman()->m_pBaseGeom->SetControl(COLIMASK_Background, 0);
        m_pDistanceDigitsGroup->SetNumber(fDist);
    }
    if (m_pZoomDigitsGroup) {
        ZHM3Camera1stPerson *pCurrentCamera =
            static_cast<ZHM3Camera1stPerson *>(GetHM3GameData()->GetHitman()->CameraControl()->GetCurrentCamera());
        if (pCurrentCamera) {
            m_pZoomDigitsGroup->SetNumber(pCurrentCamera->GetZoomFactor() * 10.0f);
        }
    }
}

// 0x00309864: ZHM3ScopeNumberDisplay::ClassInit (908 bytes)
void ZHM3ScopeNumberDisplay::ClassInit() {
    ZBaseGeom *pDigits[10];
    ZBaseGeom *pBaseGeom;
    int32 iSprite;
    m_iNumDigits = 0;
    memset(pDigits, 0, sizeof(pDigits));
    for (pBaseGeom = m_pGroupLast; ForNotGroupsCheck(pBaseGeom); pBaseGeom = pBaseGeom->GetPrev()) {
        if (strstr(pBaseGeom->Name(), "Counter_")) {
            pBaseGeom->MakeInactive();
            int32 iDigit = strlen(strstr(pBaseGeom->Name(), "1")) - 1;
            pDigits[iDigit] = pBaseGeom;
            m_iNumDigits++;
        }
    }
    m_pPrims = g_pRenderDll->m_pPrimControl->AllocPrimList(1);
    const SPrims *pPrim =
        static_cast<const SPrims *>(g_pRenderDll->m_pPrimControl->GetPrimData(pDigits[0]->GetPrimHandle()));
    uint32 lTextureId = pPrim->lTextureId;
    m_pPrims[0] = g_pRenderDll->m_pPrimControl->CreateSpriteArray(
        lTextureId, PRIMDRAWMODE_FORCE_NO_ZWRITE | PRIMDRAWMODE_NO_ZTEST | 0x10 | PRIMDRAWMODE_ADDITIVE,
        SPRITETYPE_ARRAY_RAW, false);
    m_pSpriteArrays = g_pRenderDll->m_pPrimControl->AllocSpriteArrays(1);
    m_pSprites = g_pRenderDll->m_pPrimControl->AllocSpriteArrayRaw(m_iNumDigits);
    const float aVertices[12] = { 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
        1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f };
    const float aUv[8] = { 0.0f, 0.98f, 1.0f, 0.98f, 1.0f, 0.02f, 0.0f, 0.02f };
    for (int32 i = 0; i < m_iNumDigits; i++) {
        for (int32 v = 0; v < 12; v++) {
            m_pSprites[i].vertex[0][v] = aVertices[v];
        }
        for (int32 v = 0; v < 8; v++) {
            m_pSprites[i].uv[v] = aUv[v];
        }
        for (int32 v = 0; v < 4; v++) {
            m_pSprites[i].lColor[v] = 0xffffffff;
        }
    }
    for (int i = 0; i < m_iNumDigits; i = iSprite) {
        pBaseGeom = pDigits[i];
        V3 vPos;
        V3 s0;
        pBaseGeom->GetCen(vPos);
        pBaseGeom->GetRootPoint(vPos);
        v3copy(m_pSprites[i].p, vPos);
        pBaseGeom->GetSize(s0);
        m_pSprites[i].fScale[0] = s0[0] * 2.0f;
        m_pSprites[i].fScale[1] = s0[2] * 2.0f;
        m_pSprites[i].p[0] -= s0[0];
        m_pSprites[i].p[1] -= s0[2];
        iSprite = i + 1;
        if (iSprite >= m_iNumDigits)
            break;
    }
    m_pSpriteArrays->pSpritesRaw = m_pSprites;
    m_pSpriteArrays->lNumSprites = m_iNumDigits;
}

// 0x00309bf0: ZHM3ScopeNumberDisplay::DrawBufferViewUpdate (120 bytes)
bool ZHM3ScopeNumberDisplay::DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace) {
    M33 m0;
    mreset(m0);
    V3 p0;
    vreset(p0);
    pDrawBuffer->DrawSpriteArray(*m_pPrims, m_pSpriteArrays, m0, p0, 8, false, 0);
    return true;
}

// 0x00309c68: ZHM3ScopeNumberDisplay::SetNumber (216 bytes)
void ZHM3ScopeNumberDisplay::SetNumber(float fValue) {
    int32 iValue = fValue;
    for (uint32 i = 0; i < m_iNumDigits; i++) {
        int iDigitValue;
        if (i == 0) {
            iDigitValue = static_cast<int32>((fValue - static_cast<float>(static_cast<int32>(fValue))) * 10.0f) % 10;
        } else {
            iDigitValue = iValue % 10;
            iValue /= 10;
        }
        float fU0 = iDigitValue / 10.0f;
        float fU1 = (iDigitValue + 1) / 10.0f;
        m_pSprites[i].uv[0] = m_pSprites[i].uv[6] = fU0;
        m_pSprites[i].uv[2] = m_pSprites[i].uv[4] = fU1;
    }
}

// 0x00309d40: __static_initialization_and_destruction_0 (608 bytes)

// 0x00309fa0: global constructors keyed to g_fPIPBorderPrcSize (28 bytes)

// 0x00309fbc: global destructors keyed to g_fPIPBorderPrcSize (28 bytes)

// 0x00461988: ZHM3OverlayCameraClass::~ZHM3OverlayCameraClass (36 bytes)
ZHM3OverlayCameraClass::~ZHM3OverlayCameraClass() {}

// 0x004619ac: ZHM3OverlayCameraClass::~ZHM3OverlayCameraClass (52 bytes)

// 0x004619e0: ZHM3ScopeNumberDisplay::~ZHM3ScopeNumberDisplay (36 bytes)

// 0x00461a04: ZHM3ScopeNumberDisplay::~ZHM3ScopeNumberDisplay (52 bytes)

// 0x00461a38: ZHM3OverlayCameraClass::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3OverlayCameraClass::GetProperties() const {
    return Info;
}

// 0x00461a44: ZHM3OverlayCameraClass::GetObjectId (12 bytes)
TypeID ZHM3OverlayCameraClass::GetObjectId() const {
    return m_Id;
}

// 0x00461a50: ZHM3OverlayCameraClass::GetObjectIdAndMask (28 bytes)
void ZHM3OverlayCameraClass::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00461a6c: ZHM3OverlayCameraClass::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3OverlayCameraClass::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00461a78: ZHM3ScopeNumberDisplay::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3ScopeNumberDisplay::GetProperties() const {
    return Info;
}

// 0x00461a84: ZHM3ScopeNumberDisplay::GetObjectId (12 bytes)
TypeID ZHM3ScopeNumberDisplay::GetObjectId() const {
    return m_Id;
}

// 0x00461a90: ZHM3ScopeNumberDisplay::GetObjectIdAndMask (28 bytes)
void ZHM3ScopeNumberDisplay::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00461aac: ZHM3ScopeNumberDisplay::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3ScopeNumberDisplay::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00461ab8: ZHM3ScopeNumberDisplay::WantDrawBufferControl (8 bytes)
bool ZHM3ScopeNumberDisplay::WantDrawBufferControl() { return true; }

// 0x00461ac0: ZGeomValidator<ZHM3OverlayCameraClass>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3OverlayCameraClass>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00461ad4: ZGeomValidator<ZHM3ScopeNumberDisplay>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3ScopeNumberDisplay>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00461ae8: ZFactoryProducer<ZHM3OverlayCameraClass>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3OverlayCameraClass>::Create(ZGEOMCLASSINFO &);

// 0x00461b30: ZFactoryProducer<ZHM3ScopeNumberDisplay>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3ScopeNumberDisplay>::Create(ZGEOMCLASSINFO &);

// 0x00461b78: znew_placement<ZHM3OverlayCameraClass, char const*, ZBaseGeom*> (48 bytes)
template ZHM3OverlayCameraClass *znew_placement<ZHM3OverlayCameraClass, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00461ba8: znew_placement<ZHM3ScopeNumberDisplay, char const*, ZBaseGeom*> (68 bytes)
template ZHM3ScopeNumberDisplay *znew_placement<ZHM3ScopeNumberDisplay, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

