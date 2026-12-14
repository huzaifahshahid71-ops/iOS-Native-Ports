#include "engine/zwindows/xmlinterface/elements/textblock.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"
#include "engine/zwindows/xmlinterface/system/resourcemanager.h"
#include "engine/zwindows/interface.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/locale.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/zstdlib/ccom.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zsndobj.h"
#include "engine/geomsbase/zroom.h"

// 0x00219208: ZTextBlock::ZTextBlock (72 bytes)
ZTextBlock::ZTextBlock() : m_pWinGroupText(0), m_iLineSpace(0), m_iWidth(400) {}

// 0x00219250: ZTextBlock::ZTextBlock (72 bytes)

// 0x00219298: ZTextBlock::Setup (268 bytes)
ZGUIElementLink ZTextBlock::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    m_pWinGroupText = pResourceManager->GetTextGroup(v2Pos, m_pColorSet, pParent, 1 << ZWINOBJ::TYPE_Background, m_eFontType, m_bShadow, m_eAlignment);
    SetLineSpace(m_pWinGroupText, m_iLineSpace);
    SetLineWidth(m_pWinGroupText, m_iWidth);
    SetText();
    float v2Size[2];
    GetSize(m_pWinGroupText, v2Size);
    ZGUIElementLink link(v2Size[0], v2Size[1]);
    return link;
}

// 0x002193a4: ZTextBlock::ReleaseResources (48 bytes)
void ZTextBlock::ReleaseResources(ZResourceManager *pResourceManager) {
    pResourceManager->ReleaseTextGroup(m_pWinGroupText);
    m_pWinGroupText = 0;
}

// 0x002193d4: ZTextBlock::SetText (172 bytes)
void ZTextBlock::SetText() {
    zstring sText;
    const char *pszText = m_sText.c_str();
    if (*pszText != '%') {
        pszText = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", pszText);
    } else {
        pszText++;
    }
    g_pGameData->InsertIconsInText(sText, pszText, false);
    m_pWinGroupText->SetText(sText.c_str());
}

// 0x00219480: ZTextBlock::readParams (108 bytes)
void ZTextBlock::readParams(const char **atts, ZMenuElements *pMenuElements) {
    IGUIElement::readParams(atts, pMenuElements);
    ReadText(m_sText, "Text", atts);
    ReadInt(m_iLineSpace, atts, "LineSpace");
    ReadInt(m_iWidth, atts, "Width");
}

// 0x002194ec: ZTextBlockSpeech::ZTextBlockSpeech (64 bytes)
ZTextBlockSpeech::ZTextBlockSpeech() : m_iSoundIdLocale(0), m_iSoundRef(0) {
    m_bShowText = true;
}

// 0x0021952c: ZTextBlockSpeech::Setup (476 bytes)
ZGUIElementLink ZTextBlockSpeech::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    if (!m_iSoundIdLocale) {
        zstring sResource("AllLevels/Interface/");
        sResource += m_sText;
        if (g_pEngineData->m_pLocaleResources->HasResource(sResource.c_str())) {
            Resource Res;
            g_pEngineData->m_pLocaleResources->GetResource(sResource.c_str(), &Res);
            m_iSoundIdLocale = Res.GetSoundResourceId();
        }
    }
    ZSoundObject *pSource;
    if (m_iSoundIdLocale) {
        ZSNDOBJ *pSndObj = static_cast<ZSNDOBJ *>(ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "TitleMusic")));
        if (pSndObj) {
            ZSoundObject *pMusic = pSndObj->GetSoundObject();
            if (pMusic) {
                pMusic->SetVolumeAttenuation(0.125f, 0);
            }
        }
        m_iSoundRef = g_pEngineData->m_pRoot->AddSound2d(m_iSoundIdLocale);
        pSource = g_pEngineData->SRefToPtr(m_iSoundRef);
        if (pSource) {
            pSource->m_dwPriority = 8;
        }
    }
    return ZTextBlock::Setup(v2Pos, pResourceManager, pParent);
}

// 0x00219708: ZTextBlockSpeech::ReleaseResources (120 bytes)
void ZTextBlockSpeech::ReleaseResources(ZResourceManager *pResourceManager) {
    if (m_iSoundRef) {
        ZSoundObject *pSound = g_pEngineData->SRefToPtr(m_iSoundRef);
        if (pSound) {
            pSound->Stop();
            delete pSound;
        }
    }
    ZTextBlock::ReleaseResources(pResourceManager);
}

// 0x00219780: ZTextBlockSpeech::SetText (36 bytes)
void ZTextBlockSpeech::SetText() {
    if (m_bShowText) {
        ZTextBlock::SetText();
    }
}

// 0x002197a4: ZTextBlockSpeech::readParams (72 bytes)
void ZTextBlockSpeech::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZTextBlock::readParams(atts, pMenuElements);
    ReadBool(m_bShowText, atts, "ShowText", false);
}

