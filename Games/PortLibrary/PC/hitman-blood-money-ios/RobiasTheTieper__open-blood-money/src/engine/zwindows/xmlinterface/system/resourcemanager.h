#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_SYSTEM_RESOURCEMANAGER_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_SYSTEM_RESOURCEMANAGER_H

#include "openblood/engine_types.h"
#include "common/zstl/vectorS"
#include "engine/zwindows/xmlinterface/system/menu3dcam.h"

class zstring;
class ZWINGROUP;
class ZGROUP;
class ZWINOBJ;
class ZTTFONT;
class ZFONT;
class ZFRAME;
class ZBUTTON;
class ZLINEOBJ;
class ZSlider;
class ZColorSet;
class ZButtonGraphic;

typedef std::vectorS<ZLINEOBJ *, 8> VecLineObjs;

// Layout from the debug record (0x2dc bytes).
class ZResourceManager {
public:
    ZResourceManager();
    void SetupResourceGroups(ZWINGROUP *pWinGroupResources, ZGROUP *pGroupFonts);
    void CreateMenu3DViews(int iViewId);
    ZMenu3DCam *GetMenu3DCam();
    ZWINOBJ *GetButtonGraphic(const zstring &sName, bool bFrame);
    enum EFontType {
        FT_HEADER = 0,
        FT_MENU = 1,
        FT_TEXT = 2,
        NUM_OF_FONTS = 3
    };
    enum ECheckStatus {
        ECHECKED = 0,
        EUNCHECKED = 1,
        NONE = 2
    };
    enum EAlignment {
        ERIGHT = 0,
        ELEFT = 1,
        ECENTER = 2
    };
    int NumberOfFreeLineObjects();
    ZFRAME *GetFrame(float *v2Pos, ZColorSet *pColorSet, ZWINGROUP *pParent, float *v2Size, const char *pszName, EAlignment eAlignment);
    void ReleaseFrame(ZFRAME *pFrame);
    ZLINEOBJ *GetLineObj(float *v2Pos, ZColorSet *pColorSet, uint32 iType, EFontType eFontType, EAlignment eAlignment, bool bDisableAnimateAlpha);
    void ReleaseLineObj(ZLINEOBJ *pLineObj);
    void ReleaseButton(ZBUTTON *pButton);
    void ReleaseTextGroup(ZWINGROUP *pWinGroup);
    ZWINGROUP *GetGraphic(float *v2Pos, ZColorSet *pColorSet, ZWINGROUP *pParent, const char *pszName, EAlignment eAlignment, int iPriority);
    ZWINGROUP *GetTextGroup(float *v2Pos, ZColorSet *pColorSet, ZWINGROUP *pParent, uint32 iType, EFontType eFontType, bool bShadow, EAlignment eAlignment);
    void ReleaseSlider(ZSlider *pSlider);
    void ReleaseGraphic(ZWINGROUP *pWinGroup);
    void ReleaseWinGroup(ZWINGROUP *pWinGroup);
    void ReleaseButtonGraphic(ZWINGROUP *pParent);
    void AddButtonGraphic(ZBUTTON *pParent, ZButtonGraphic *pButtonGraphic, ZColorSet *pColorSet, EAlignment eAlignment, std::vectorS<ZWINOBJ *, 8> *pChecked, std::vectorS<ZWINOBJ *, 8> *pUnchecked);
    void AddAdditionalLineObjs(VecLineObjs *pLineObjs, float *v2Pos, ZColorSet *pColorSet, ZWINGROUP *pParent, EAlignment eAlignment, uint32 iType, EFontType eFontType, bool bShadow);

private:
    enum {
        NUM_OF_MENU_3D_CAMS = 4
    };
    void AddButtonGraphic(ZWINGROUP *pParent, ZButtonGraphic *pButtonGraphic, ZColorSet *pColorSet, EAlignment eAlignment, std::vectorS<ZWINOBJ *, 8> *pChecked, std::vectorS<ZWINOBJ *, 8> *pUnchecked, float *v2Offset);

public:
    ZWINGROUP *GetWingroup(ZWINGROUP *pParent);
    ZWINGROUP *GetBackgroundWinGroup() { return m_pWinGroupBackground; }
    void SetBackgroundGroup(ZWINGROUP *pWinGroup) { m_pWinGroupBackground = pWinGroup; }
    // The debug record types the array elements ZTTFONT*, a class this tree
    // only forward-declares; ZTTFONT is a ZFONT, so expose the base pointer.
    ZFONT *GetFont(EFontType eFontType) { return reinterpret_cast<ZFONT *>(m_pFonts[eFontType]); }
    ZBUTTON *GetButton(float *v2Pos, ZColorSet *pColorSet, ZWINGROUP *pParent, int32 iId,
        std::vectorS<ZWINOBJ *, 8> *pChecked, std::vectorS<ZWINOBJ *, 8> *pUnchecked,
        EAlignment eAlignment, ZButtonGraphic *pButtonGraphic, uint32 iType,
        EFontType eFontType, bool bShadow, bool bDisableAnimateAlpha);
    ZSlider *GetSlider(float *v2Pos, ZColorSet *pColorSet, ZWINGROUP *pParent, int32 iId,
        int32 iLowerBound, int32 iUpperBound, int32 iStep, ZButtonGraphic *pButtonGraphic,
        uint32 iType, EFontType eFontType, bool bShadow, EAlignment eAlignment,
        float fSliderSize, float fSliderOffset);
    void AddLineObj(float *v2Pos, ZColorSet *pColorSet, uint32 iType, ZWINGROUP *pParent, EFontType eFontType, EAlignment eAlignment, std::vectorS<ZLINEOBJ *, 8> *pLineObjs, bool bDisableAnimateAlpha, bool bAddShadow);
    void ReleaseLineObjects(ZWINGROUP *pParent);
    void SetAlignment(ZWINOBJ *pWinObj, EAlignment eAlignment);
    void SetColor(uint32 iType, ZWINOBJ *pWinObj, ZColorSet *pColorSet);

    ZWINGROUP *m_pWinGroupLineObjs;        // 0x000
    ZWINGROUP *m_pWinGroupButtons;         // 0x004
    ZWINGROUP *m_pWinGroupSlider;          // 0x008
    ZWINGROUP *m_pWinGroupGroups;          // 0x00c
    ZWINGROUP *m_pWinGroupGraphic;         // 0x010
    ZWINGROUP *m_pWinGroupButtonGraphic;   // 0x014
    ZWINGROUP *m_pWinGroupFrames;          // 0x018
    ZWINGROUP *m_pWinGroupBackground;      // 0x01c
    ZTTFONT *m_pFonts[3];                  // 0x020
    ZMenu3DCam m_aMenu3DCam[NUM_OF_MENU_3D_CAMS]; // 0x02c
};

typedef char check_zresourcemanager_size[(sizeof(void *) != 4 || (sizeof(ZResourceManager) == 0x2dc)) ? 1 : -1];

#endif
