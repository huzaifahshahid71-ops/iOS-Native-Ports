#include "engine/zwindows/xmlinterface/elements/guiedit.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"
#include "engine/zwindows/zcontrol.h"
#include "engine/zstdlib/zstring.h"
#include "engine/zwindows/zlineobj.h"
#include "engine/zwindows/zwinpic.h"
#include "openblood/crt.h"

enum { MAX_NAME_LENGTH = 63 };

// 0x0021ce80: ZGUIBase::ZGUIBase (80 bytes)
ZGUIBase::ZGUIBase() {
    SetStr(m_szName, "Not_Initialized");
    m_v2Pos[0] = -5000.0f;
    m_v2Pos[1] = -5000.0f;
}

// 0x0021ced0: ZGUIBase::readParams (108 bytes)
void ZGUIBase::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ReadText(m_szName, "Name", atts);
    stristr(m_szName, "Xbox");
    ReadV2(m_v2Pos, atts, 0);
}

// 0x0021cf3c: ZGUIBase::GetSize (720 bytes)
void ZGUIBase::GetSize(ZWINGROUP *pWinGroup, float *v2Size) const {
    v2Size[0] = 0.0f;
    v2Size[1] = 0.0f;
    if (pWinGroup) {
        for (ZBaseGeom *pChild = pWinGroup->m_pGroupFirst; pChild; pChild = pChild->Next()) {
            ZGEOM *pGeom = pChild->m_pExtraGeom;
            if (IsGeomType<ZWINOBJ>(pGeom)) {
                ZWINOBJ *pWinObj = static_cast<ZWINOBJ *>(pGeom);
                V3 vSize;
                pWinObj->GetSize(vSize);
                V2 v2ChildSize;
                v2ChildSize[0] = vSize[0] * 2.0f;
                v2ChildSize[1] = vSize[1] * 2.0f;
                V3 vPos;
                pWinObj->GetPos(vPos);
                if (IsGeomType<ZWINPIC>(pWinObj)) {
                    ZWINPIC *pPic = static_cast<ZWINPIC *>(pWinObj);
                    v2ChildSize[0] = pPic->m_iOriginalSizeX;
                    v2ChildSize[1] = pPic->m_iOriginalSizeY;
                }
                if (IsGeomType<ZLINEOBJ>(pWinObj)) {
                    ZLINEOBJ *pLine = static_cast<ZLINEOBJ *>(pWinObj);
                    ZFONT *pFont = pLine->m_pFont;
                    if (pLine->m_iNumberOfLines > 1) {
                        v2ChildSize[1] = pLine->GetLineHeight() * pLine->m_iNumberOfLines;
                    } else {
                        v2ChildSize[1] = pFont->GetMaxHeight();
                    }
                }
                if (pWinObj->GetAlignment() & ALIGNFLAG_LEFT) {
                    v2ChildSize[0] += vPos[0];
                } else if (pWinObj->GetAlignment() & ALIGNFLAG_RIGHT) {
                    v2ChildSize[0] = vPos[0];
                } else if (pWinObj->GetAlignment() & ALIGNFLAG_CENTER) {
                    v2ChildSize[0] = vPos[0] + v2ChildSize[0] * 0.5f;
                }
                if (pWinObj->GetAlignment() & ALIGNFLAG_BOTTOM) {
                    v2ChildSize[1] = vPos[1];
                } else if (pWinObj->GetAlignment() & ALIGNFLAG_MIDDLE) {
                    v2ChildSize[1] = v2ChildSize[1] * 0.5f + vPos[1];
                } else {
                    v2ChildSize[1] += vPos[1];
                }
                for (int32 i = 0; i < 2; i++) {
                    if (v2Size[i] < v2ChildSize[i]) {
                        v2Size[i] = v2ChildSize[i];
                    }
                }
            }
        }
    }
}

// 0x0021d20c: ZGUIBase::ReadElementAlignment (196 bytes)
bool ZGUIBase::ReadElementAlignment(ZResourceManager::EAlignment &eAlignment, const char **atts, const char *pszAttributeName) {
    const char *pszAttr = GetAttr(atts, pszAttributeName, false);
    if (pszAttr) {
        struct SAlignment {
            const char *name;
            ZResourceManager::EAlignment value;
        };
        SAlignment alignments[] = {
            { "Left", ZResourceManager::ELEFT },
            { "Right", ZResourceManager::ERIGHT },
            { "Center", ZResourceManager::ECENTER }
        };
        for (int32 i = 0; i < 3; i++) {
            if (!strcmp(alignments[i].name, pszAttr)) {
                eAlignment = alignments[i].value;
                return true;
            }
        }
    }
    return false;
}

// 0x0021d2d0: ZGUIBase::ReadType (228 bytes)
bool ZGUIBase::ReadType(uint32 &iType, const char **atts) {
    const char *pszAttr = GetAttr(atts, "Value", false);
    if (pszAttr) {
        struct SType {
            const char *name;
            uint32 mask;
        };
        SType types[] = {
            { "Focus", 1 << ZWINOBJ::TYPE_Focused },
            { "Normal", 1 << ZWINOBJ::TYPE_Normal },
            { "Pushed", 1 << ZWINOBJ::TYPE_Pushed },
            { "Background", 1 << ZWINOBJ::TYPE_Background },
            { "Disabled", 1 << ZWINOBJ::TYPE_Disabled }
        };
        for (int32 i = 0; i < 5; i++) {
            if (!strcmp(types[i].name, pszAttr)) {
                iType |= types[i].mask;
                return true;
            }
        }
    }
    return false;
}

// 0x0021d3b4: ZGUIBase::SetChecked (200 bytes)
void ZGUIBase::SetChecked(bool bChecked, std::vectorS<ZWINOBJ *, 8> *pChecked, std::vectorS<ZWINOBJ *, 8> *pUnchecked) {
    uint32 j;
    if (!bChecked) {
        std::vectorS<ZWINOBJ *, 8> *pTemp = pChecked;
        pChecked = pUnchecked;
        pUnchecked = pTemp;
    }
    for (j = 0; j < pChecked->m_iSize; j++) {
        pChecked->m_Data[j]->MakeActive();
    }
    for (j = 0; j < pUnchecked->m_iSize; j++) {
        pUnchecked->m_Data[j]->MakeInactive();
    }
}

// 0x0021d47c: ZGUIBase::SetStr (88 bytes)
void ZGUIBase::SetStr(char *pszDestination, const char *pszSource) {
    if (static_cast<int32>(strlen(pszSource)) < MAX_NAME_LENGTH) {
        strcpy(pszDestination, pszSource);
    }
}

// 0x0021d4d4: ZGUIBase::LinkVertical (100 bytes)
void ZGUIBase::LinkVertical(ZCONTROL *pControlUp, ZCONTROL *pControlDown) {
    if (pControlUp && pControlDown) {
        pControlUp->SetNextFocus(pControlDown, Down);
        pControlDown->SetNextFocus(pControlUp, Up);
    }
}

// 0x0021d538: ZGUIBase::ReadNavigation (184 bytes)
bool ZGUIBase::ReadNavigation(ENavigation &eNavigation, const char **atts) {
    const char *pszAttr = GetAttr(atts, "Navigation", false);
    if (pszAttr) {
        struct SNavigation {
            const char *name;
            ENavigation value;
        };
        SNavigation navigation[] = {
            { "Horizontal", EHORIZONTAL },
            { "Vertical", EVERTICAL }
        };
        for (int32 i = 0; i < 2; i++) {
            if (!strcmp(navigation[i].name, pszAttr)) {
                eNavigation = navigation[i].value;
                return true;
            }
        }
    }
    return false;
}

