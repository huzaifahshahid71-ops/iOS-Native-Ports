#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/camera/hm3camera.h"
#include "engine/globals/globals.h"
#include "hitman3/characters/hm3dialogcontrol.h"
#include "engine/geomsextend/zlnkwhands.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/ScriptInterfaces/zscevent.h"
#include "engine/ScriptInterfaces/v3.h"
#include "hitman3/characters/hm3actor.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "engine/system/sysinterface.h"
#include "engine/audio/soundengine/sound.h"
#include "openblood/crt.h"

// 0x00410700: Dialog__Startdialog (164 bytes)
void Dialog__Startdialog(REF rActor1, REF rActor2, const char *szPrefix, const char *szActor1, const char *szActor2) {
    ZHM3DialogControl *pDialogControl = GetHM3GameData()->GetDialogControl();
    ZLNKWHANDS *pActor1 = static_cast<ZLNKWHANDS *>(ZGEOM::RefToPtr(rActor1));
    ZLNKWHANDS *pActor2 = static_cast<ZLNKWHANDS *>(ZGEOM::RefToPtr(rActor2));
    pDialogControl->StartDialog(pActor1, pActor2, szPrefix, szActor1, szActor2, 1, true, true, true, true);
}

// 0x004107a4: Dialog__Startonelinerdialog (144 bytes)
void Dialog__Startonelinerdialog(REF rActor1, REF rActor2, const char *szPrefix) {
    ZHM3DialogControl *pDialogControl = GetHM3GameData()->GetDialogControl();
    ZLNKWHANDS *pActor1 = static_cast<ZLNKWHANDS *>(ZGEOM::RefToPtr(rActor1));
    ZLNKWHANDS *pActor2 = static_cast<ZLNKWHANDS *>(ZGEOM::RefToPtr(rActor2));
    pDialogControl->StartDialog(pActor1, pActor2, szPrefix, "", "", -1, true, true, true, true);
}

// 0x00410834: Dialog__Startonelinerdialognoturn (144 bytes)
void Dialog__Startonelinerdialognoturn(REF rActor1, REF rActor2, const char *szPrefix) {
    ZHM3DialogControl *pDialogControl = GetHM3GameData()->GetDialogControl();
    ZLNKWHANDS *pActor1 = static_cast<ZLNKWHANDS *>(ZGEOM::RefToPtr(rActor1));
    ZLNKWHANDS *pActor2 = static_cast<ZLNKWHANDS *>(ZGEOM::RefToPtr(rActor2));
    pDialogControl->StartDialog(pActor1, pActor2, szPrefix, "", "", -1, false, false, true, true);
}

// 0x004108c4: Dialog__Pushdialogcamera (72 bytes)
void Dialog__Pushdialogcamera(REF rActor1, REF rActor2) {
    GetHM3GameData()->GetHitman()->m_pCameraControl->SetupDialogCam(rActor1, rActor2);
    GetHM3GameData()->GetHitman()->m_pCameraControl->PushCameraMode(ZHM3Camera::eDialogCamera);
}

// 0x0041090c: Dialog__Popdialogcamera (40 bytes)
void Dialog__Popdialogcamera() {
    GetHM3GameData()->GetHitman()->m_pCameraControl->PopCameraMode(ZHM3Camera::eNoCamera);
}

// 0x00410934: Dialog__Startdialogex (224 bytes)
void Dialog__Startdialogex(REF rActor1, REF rActor2, const char *szPrefix, const char *szActor1, const char *szActor2, int start, unsigned char bTurnA, unsigned char bTurnB, unsigned char bPlayActorAnimA, unsigned char bPlayActorAnimB) {
    ZHM3DialogControl *pDialogControl = GetHM3GameData()->GetDialogControl();
    ZLNKWHANDS *pActor1 = static_cast<ZLNKWHANDS *>(ZGEOM::RefToPtr(rActor1));
    ZLNKWHANDS *pActor2 = static_cast<ZLNKWHANDS *>(ZGEOM::RefToPtr(rActor2));
    pDialogControl->StartDialog(pActor1, pActor2, szPrefix, szActor1, szActor2, start, bTurnA, bTurnB, bPlayActorAnimA, bPlayActorAnimB);
}

// 0x00410a14: Dialog__Isplaying (24 bytes)
unsigned char Dialog__Isplaying() {
    return GetHM3GameData()->GetDialogControl()->IsPlaying();
}

// 0x00410a2c: Dialog__Setnotifytarget (40 bytes)
void Dialog__Setnotifytarget(REF rTarget, ZSC_EVENT msgMessage) {
    GetHM3GameData()->GetDialogControl()->NotifyOnEnd(rTarget, msgMessage.zmsg);
}

// 0x00410a54: Dialog__Stopdialog (52 bytes)
void Dialog__Stopdialog() {
    ZHM3DialogControl *pDialogControl = GetHM3GameData()->GetDialogControl();
    if (pDialogControl->IsPlaying())
        pDialogControl->StopDialog();
}

// 0x00410a88: Dialog__Actorplaynextdialog (280 bytes)
unsigned char Dialog__Actorplaynextdialog(REF rActor, const char *sPrefix, int iNumber, const char *sPostfix) {
    char szFullString[256];
    ZHM3Actor *pActor = static_cast<ZHM3Actor *>(ZGEOM::RefToPtr(rActor));
    sprintf(szFullString, "%s%.2d%s", sPrefix, iNumber, sPostfix);
    if (g_pEngineData->m_pLocaleResources->HasResource(szFullString)) {
        if (g_pSysInterface->m_pSoundDll) {
            Resource Res;
            g_pEngineData->m_pLocaleResources->GetResource(szFullString, &Res);
            uint32 lResourceIdentifier = Res.GetSoundResourceId();
            if (pActor && lResourceIdentifier) {
                SREF rSource = pActor->PlaySpeechResource(lResourceIdentifier, 0);
                if (rSource) {
                    ZSoundObject *pSource = g_pEngineData->SRefToPtr(rSource);
                    if (pSource)
                        pSource->AddNotifyTarget(rActor);
                }
            }
        }
        return true;
    }
    return false;
}

// 0x00410ba0: Dialog__Setdialogskipable (40 bytes)
void Dialog__Setdialogskipable(unsigned char bValue) {
    GetHM3GameData()->GetDialogControl()->SetDialogSkipable(bValue);
}

// 0x00410bc8: Dialog__Sethmposbeforedialog (100 bytes)
void Dialog__Sethmposbeforedialog(v3 Pos) {
    V3 v = { Pos.x, Pos.y, Pos.z };
    GetHM3GameData()->GetDialogControl()->SetHMPositionBeforeDialog(v);
}

