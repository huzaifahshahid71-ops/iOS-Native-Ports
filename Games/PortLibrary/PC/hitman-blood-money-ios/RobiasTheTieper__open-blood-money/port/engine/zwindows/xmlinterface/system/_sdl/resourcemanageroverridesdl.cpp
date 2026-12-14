// The menu resource manager's port behaviour: the PS2 scenes' pool of menu text
// objects is too small for the PC version's keyboard configuration window, which
// the port adds (pcmenublockssdl.cpp). Kept out of the game source
// (port/overrides.json, docs/development/port/overrides.md).
//
// Every menu text (a ZTextBlock, a button's label and its shadow) takes a ZLINEOBJ
// from the scene's "LineObjs" group (ZResourceManager::GetLineObj) and gives it
// back when its window closes; when the group is empty the text is not drawn.
// The keyboard configuration's 13 rows of two shadowed texts take 52, which left
// the disc's in-game scenes none for the press-new-button dialog over them (its
// PRESS NEW BUTTON text was missing). The PC scenes have more line objects in
// that group, so the port tops the disc's up to the PC's count.

#include "engine/zwindows/xmlinterface/system/resourcemanager.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/zttfont.h"
#include "engine/zwindows/zlineobj.h"
#include "engine/geomsbase/zgroup.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>

// The menu line objects of the PC scenes' resource group (116 in the scenes
// measured, in-game and front end, at ZXMLGUISystem::Init); the disc's have 96.
enum { PC_MENU_LINE_OBJECTS = 116 };

// Port copy of ZResourceManager::SetupResourceGroups (src/engine/zwindows/xmlinterface/system/resourcemanager.cpp, 0x0021e5c4).
void ZResourceManager::SetupResourceGroups(ZWINGROUP *pWinGroupResources, ZGROUP *pGroupFonts)
{
    m_pWinGroupLineObjs = static_cast<ZWINGROUP *>(pWinGroupResources->FindGeom("LineObjs", 0));
    m_pWinGroupButtons = static_cast<ZWINGROUP *>(pWinGroupResources->FindGeom("Buttons", 0));
    m_pWinGroupSlider = static_cast<ZWINGROUP *>(pWinGroupResources->FindGeom("Sliders", 0));
    m_pWinGroupGroups = static_cast<ZWINGROUP *>(pWinGroupResources->FindGeom("Groups", 0));
    m_pWinGroupGraphic = static_cast<ZWINGROUP *>(pWinGroupResources->FindGeom("Graphic", 0));
    m_pWinGroupButtonGraphic = static_cast<ZWINGROUP *>(pWinGroupResources->FindGeom("ButtonGraphic", 0));
    m_pWinGroupFrames = static_cast<ZWINGROUP *>(pWinGroupResources->FindGeom("Frames", 0));
    const char *pszFontNames[NUM_OF_FONTS] = { "Header", "Menu", "Text" };
    for (int i = 0; i < NUM_OF_FONTS; i++) {
        m_pFonts[i] = static_cast<ZTTFONT *>(pGroupFonts->FindGeom(pszFontNames[i], 0));
    }
    // Port: the PC scenes' count of menu line objects (above), as copies of
    // the first one; GetLineObj sets each one's font, colour and place.
    if (m_pWinGroupLineObjs && m_pWinGroupLineObjs->m_NrAttachGeom) {
        const int32 lBefore = static_cast<int32>(m_pWinGroupLineObjs->m_NrAttachGeom);
        ZGEOM *pModel = m_pWinGroupLineObjs->m_pGroupFirst->m_pExtraGeom;
        while (static_cast<int32>(m_pWinGroupLineObjs->m_NrAttachGeom) < PC_MENU_LINE_OBJECTS) {
            if (!pModel->DuplicateInit(m_pWinGroupLineObjs, 0, 0, 0, false))
                break;
        }
        if (static_cast<int32>(m_pWinGroupLineObjs->m_NrAttachGeom) != lBefore) {
            SDL_Log("menu: %d menu line objects, %d added as the PC scenes have", lBefore,
                static_cast<int32>(m_pWinGroupLineObjs->m_NrAttachGeom) - lBefore);
        }
    }
}
