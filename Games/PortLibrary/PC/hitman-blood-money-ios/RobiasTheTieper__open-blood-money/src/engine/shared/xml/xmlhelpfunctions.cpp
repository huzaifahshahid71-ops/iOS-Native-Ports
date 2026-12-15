#include "engine/shared/xml/xmlhelpfunctions.h"
#include "common/zstl/zstlstring.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/zwindows/interface.h"
#include "engine/zwindows/userevents.h"
#include "openblood/crt.h"

// 0x002674d0: GetAttr (128 bytes)
const char *GetAttr(const char **atts, const char *name, bool bIgnoreCase) {
    if (*atts) {
        const char **att = atts;
        do {
            int diff = bIgnoreCase ? strcasecmp(*att, name) : strcmp(*att, name);
            if (diff == 0) {
                return att[1];
            }
            att += 2;
        } while (*att);
    }
    return 0;
}

// 0x00267550: ReadV2 (304 bytes)
bool ReadV2(V2 &v2, const char **atts, const char *pszAttributeName) {
    const char *pszAttributes[2] = { "X", "Y" };
    for (int i = 0; i < 2; i++) {
        zstring sAttribute;
        if (pszAttributeName)
            sAttribute.format("%s%s", pszAttributeName, pszAttributes[i]);
        else
            sAttribute = zstring(pszAttributes[i]);
        const char *value = GetAttr(atts, sAttribute.c_str(), false);
        if (value)
            v2[i] = static_cast<float>(atof(value));
    }
    return true;
}

// 0x00267680: ReadInt (80 bytes)
bool ReadInt(int32 &iInt, const char **atts, const char *pszAttributeName) {
    const char *value = GetAttr(atts, pszAttributeName, false);
    if (value) {
        iInt = atoi(value);
        return true;
    }
    return false;
}

// 0x002676d0: ReadFloat (88 bytes)
bool ReadFloat(float &fFloat, const char **atts, const char *pszAttributeName) {
    const char *value = GetAttr(atts, pszAttributeName, false);
    if (value) {
        fFloat = static_cast<float>(atof(value));
        return true;
    }
    return false;
}

// 0x00267728: ReadUIntHex (88 bytes)
bool ReadUIntHex(uint32 &iUInt, const char **atts, const char *pszAttributeName) {
    const char *value = GetAttr(atts, pszAttributeName, false);
    if (value) {
        sscanf(value, "%i", &iUInt);
        return true;
    }
    return false;
}

// 0x00267780: ReadBool (152 bytes)
bool ReadBool(bool &bBool, const char **atts, const char *pszAttributeName, bool bIgnoreCase) {
    const char *value = GetAttr(atts, pszAttributeName, bIgnoreCase);
    if (value) {
        if (!strcmp("True", value)) {
            bBool = true;
            return true;
        }
        if (!strcmp("False", value)) {
            bBool = false;
            return true;
        }
    }
    return false;
}

// 0x00267818: ReadText (76 bytes)
bool ReadText(char *pszString, const char *pszAttributeName, const char **atts) {
    const char *value = GetAttr(atts, pszAttributeName, false);
    if (value) {
        strcpy(pszString, value);
        return true;
    }
    return false;
}

// 0x00267864: ReadText (112 bytes)
bool ReadText(zstring &String, const char *pszAttributeName, const char **atts) {
    const char *value = GetAttr(atts, pszAttributeName, false);
    if (value) {
        String = value;
        return true;
    }
    return false;
}

// 0x002678d4: ReadAlignment (468 bytes)
bool ReadAlignment(uint32 &iAlignment, const char **atts) {
    const char *pszText = GetAttr(atts, "AlignH", false);
    uint32 iHorizontalAlignment = 0;
    if (pszText) {
        iHorizontalAlignment = ALIGNFLAG_LEFT;
        if (strcmp(pszText, "Left")) {
            iHorizontalAlignment = ALIGNFLAG_RIGHT;
            if (strcmp(pszText, "Right")) {
                if (strcmp(pszText, "Center"))
                    iHorizontalAlignment = 0;
                else
                    iHorizontalAlignment = ALIGNFLAG_CENTER;
            }
        }
        if (iHorizontalAlignment) {
            iAlignment &= ALIGNFLAG_VERTICAL;
            iAlignment |= iHorizontalAlignment;
        }
    }
    uint32 iVerticalAlignment = 0;
    pszText = GetAttr(atts, "AlignV", false);
    if (pszText) {
        iVerticalAlignment = ALIGNFLAG_TOP;
        if (strcmp(pszText, "Top")) {
            iVerticalAlignment = ALIGNFLAG_BOTTOM;
            if (strcmp(pszText, "Bottom")) {
                if (strcmp(pszText, "Center"))
                    iVerticalAlignment = 0;
                else
                    iVerticalAlignment = ALIGNFLAG_MIDDLE;
            }
        }
        if (iVerticalAlignment) {
            iAlignment &= ALIGNFLAG_HORIZONTAL;
            iAlignment |= iVerticalAlignment;
        }
    }
    pszText = GetAttr(atts, "AlignMode", false);
    bool bFoundMode = false;
    if (pszText) {
        if (!strcmp(pszText, "Border")) {
            iAlignment |= ALIGNFLAG_BORDER;
            bFoundMode = true;
        } else if (!strcmp(pszText, "Position")) {
            iAlignment &= ~ALIGNFLAG_BORDER;
            bFoundMode = true;
        }
    }
    return iHorizontalAlignment || iVerticalAlignment || bFoundMode;
}

struct SButtonName {
    int32 iButton;
    const char *pszName;
};

typedef char check_sbuttonname_size[(sizeof(void *) != 4 || (sizeof(SButtonName) == 0x8)) ? 1 : -1];

// 0x00267aa8: ReadActivateButton (220 bytes)
bool ReadActivateButton(int32 &iButton, const char **atts, const char *pszAttributeName) {
    const char *pszActivateButton = GetAttr(atts, pszAttributeName, false);
    if (pszActivateButton) {
        if (g_pSysInterface->m_bUseGameController) {
            const SButtonName aButtonName[10] = {
                { eZW_SELECT, "ZW_SELECT" },
                { eZW_SELECT2, "ZW_SELECT2" },
                { eZW_SELECT3, "ZW_SELECT3" },
                { eZW_SELECT4, "ZW_SELECT4" },
                { eZW_SELECT3, "ZW_CANCEL" },
                { eZW_SELECT, "Cross" },
                { eZW_SELECT2, "Circle" },
                { eZW_SELECT3, "Triangle" },
                { eZW_SELECT4, "Square" },
                { eZW_START, "Start" }
            };
            for (int i = 0; i < 10; i++) {
                if (!strcmp(aButtonName[i].pszName, pszActivateButton)) {
                    iButton = aButtonName[i].iButton;
                    return true;
                }
            }
        }
    }
    return false;
}

// 0x00267b84: ReadMoveButton (216 bytes)
bool ReadMoveButton(int32 &iButton, const char **atts, const char *pszAttributeName) {
    const char *pszMoveButton = GetAttr(atts, pszAttributeName, false);
    if (pszMoveButton) {
        const SButtonName aButtonName[4] = {
            { eZW_UP, "Up" },
            { eZW_DOWN, "Down" },
            { eZW_LEFT, "Left" },
            { eZW_RIGHT, "Right" }
        };
        for (int i = 0; i < 4; i++) {
            if (!strcmp(aButtonName[i].pszName, pszMoveButton)) {
                iButton = aButtonName[i].iButton;
                return true;
            }
        }
    }
    return false;
}

