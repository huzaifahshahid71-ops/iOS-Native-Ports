// The info display's port behaviour, kept out of the game source
// (port/overrides.json, docs/development/port/overrides.md): its hint and objective text stays
// centred under the widescreen HUD anchoring, and tutorial hints name keys when
// the player uses the keyboard (the disc keeps the PC version's texts).
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/system/_sdl/inputportsdl.h"
#include "engine/zwindows/winevent.h"
#include "hitman3/gui/infodisplay.h"
#include "engine/system/debugbreak.h"
#include "engine/zwindows/interface.h"
#include "engine/zwindows/zwinpic.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/weaponupgradeutils.h"
#include "hitman3/characters/hm3items.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/locale.h"
#include "engine/drawing/old/zdrawbuffer.h"
#include "engine/system/sysinput.h"
#include "engine/zstdlib/ccom.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/wingfx.h"
#include "engine/fysix/fysix_vector.h"
#include "hitman3/gui/osd.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/audio/sounddefowner.h"
#include "engine/system/sysinterface.h"
#include "openblood/crt.h"
#include "engine/enginedata/enginedatabase.h"
#include "hitman3/gui/_sdl/hudanchorsdl.h"

// Port copy of ZInfoDisplay::Draw (src/hitman3/gui/infodisplay.cpp, 0x003b3e6c).
void ZInfoDisplay::Draw(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace, const float *m0, const float *p0, char iParts)
{
    if (m_bIsShowingText && iParts != 2) {
        // The hint and objective text stays centred under widescreen HUD
        // anchoring; the symbols below move with the health panel.
        float fHudShift = g_fPortSpriteShiftX;
        g_fPortSpriteShiftX = 0.0f;
        ZSimpleDisplay::Draw(pDrawBuffer, pCameraSpace, m0, p0);
        g_fPortSpriteShiftX = fHudShift;
    }
    if (iParts == 1) {
        return;
    }
    float fYOffset = 25.0f;
    V3 p1;
    bool bOneVisible = true;
    if (m_fExclamationVisibility != 0.0f) {
        bOneVisible = false;
    }
    if (m_fTickOffVisibility == 0.0f) {
        bOneVisible = !bOneVisible;
    }
    if (bOneVisible) {
        vset(p1, p0[0], p0[1] + fYOffset, p0[2]);
    } else {
        vset(p1, p0[0] - 15.0f, p0[1] + fYOffset, p0[2]);
    }
    if (m_pSymbol) {
        if (m_fExclamationVisibility != 0.0f) {
            if (GetHM3GameData()->GetOSD()->IsM00AndConsole()) {
                p1[0] -= 33.0f;
                p1[1] -= 32.0f;
            }
            m_pSymbol->Draw(pDrawBuffer, pCameraSpace, m0, p1);
        }
    }
    if (m_pTickoffMark) {
        if (m_fTickOffVisibility != 0.0f) {
            if (m_fExclamationVisibility != 0.0f) {
                vset(p1, p0[0] + 15.0f, p0[1] + fYOffset, p0[2]);
            }
            m_pTickoffMark->Draw(pDrawBuffer, pCameraSpace, m0, p1);
        }
    }
}

// Port copy of ZInfoDisplay::Add (src/hitman3/gui/infodisplay.cpp, 0x003b43e0).
void ZInfoDisplay::Add(const char *pPreText, const char *pText, float fTime, eInfoType eType, OSD_ELEMENT eOsdElement, bool bShowExclamationMark, const char *pLocaleKey)
{
    const char *locText = pText;
    if (pText) {
        if (g_pEngineData->m_pLocaleResources->HasResource(pText)) {
            locText = g_pEngineData->m_pLocaleResources->GetResourceText(pText, "");
        }
    }
    if (m_bAddToQueue) {
        if (bShowExclamationMark) {
            if (GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName() &&
                strcmp(GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName(), "M00") == 0) {
                ShowExclamationMark(true, 0.0f, false);
            } else {
                ShowExclamationMark(true, 10.0f, false);
            }
        }
        sInfoStruct infoStruct;
        int8 i = 0;
        for (ZStackArray<30, sInfoStruct>::iterator it = m_InfoHistory.begin(); it != m_InfoHistory.end(); it++) {
            infoStruct = *it;
            if (strcmp(infoStruct.pText, locText) == 0) {
                m_InfoHistory.Remove(i);
                break;
            }
            i++;
        }
        if (m_InfoHistory.Count() == 30) {
            m_InfoHistory.Remove(29);
        }
        infoStruct.eType = eType;
        infoStruct.eActiveOsdElement = eOsdElement;
        // Port: bounded; a mod's text (obm.mission.show_info) may be longer
        // than the entry's 512 bytes.
        strncpy(infoStruct.pText, locText, sizeof(infoStruct.pText) - 1);
        infoStruct.pText[sizeof(infoStruct.pText) - 1] = 0;
        infoStruct.iSRef = 0;
        if (pLocaleKey) {
            const char *szPlatform = InputKeyboardPrompts() ? "_PC" : "_PS2";
            zstring szTotalKey = "m00/Tutorials/";
            szTotalKey += pLocaleKey;
            if (strcmp(g_pEngineData->m_pLocaleResources->GetResourceText(szTotalKey.c_str(), ""), "") == 0) {
                szTotalKey += szPlatform;
            }
            if (g_pEngineData->m_pLocaleResources->HasResource(szTotalKey.c_str())) {
                Resource Res;
                g_pEngineData->m_pLocaleResources->GetResource(szTotalKey.c_str(), &Res);
                infoStruct.iSRef = Res.GetSoundResourceId();
            }
        }
        infoStruct.timeAdded = g_pSysInterface->m_fActualTime;
        m_InfoHistory.Add(infoStruct, g_pSysInterface->m_fActualTime);
    } else {
        zstring szTmp;
        int32 iColor;
        switch (eType) {
        case IT_Info:
            iColor = 0xb8ff;
            szTmp = m_sInfoStr;
            szTmp += " ";
            break;
        case IT_Hint:
            iColor = 0xececec;
            if (m_bAddToQueue) {
                szTmp = m_sHintStr;
                szTmp += " ";
            }
            break;
        default:
            iColor = 0xdc2300;
            szTmp = m_sWarningStr;
            szTmp += " ";
            break;
        }
        szTmp += locText;
        m_sTotalString = szTmp;
        if (m_pCurrentTextFront->GetText()) {
            ZSimpleDisplay::ChangeText(szTmp, iColor, fTime);
        } else {
            m_szTargetText.clean();
            SetColor(iColor);
            SetText(szTmp.c_str(), fTime);
        }
    }
}
