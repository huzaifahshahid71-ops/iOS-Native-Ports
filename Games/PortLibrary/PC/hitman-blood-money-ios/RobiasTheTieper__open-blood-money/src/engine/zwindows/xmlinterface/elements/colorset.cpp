#include "engine/zwindows/xmlinterface/elements/colorset.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"
#include "openblood/crt.h"

bool ReadUIntHex(uint32 &, const char **, const char *);

// 0x00215708: ZColorSet::ZColorSet (88 bytes)
ZColorSet::ZColorSet() {
    for (int32 i = 0; i < eNUM_OF_COLORS; i++) {
        m_aiColors[i] = 0xffffffff;
    }
}

// 0x00215760: ZColorSet::GetColor (16 bytes)
uint32 ZColorSet::GetColor(EColorIndex eIndex) {
    return m_aiColors[eIndex];
}

// 0x00215770: ZColorSet::readParams (288 bytes)
void ZColorSet::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZGUIBase::readParams(atts, pMenuElements);
    const char *aColorNames[] = { "NormalColor", "FocusColor", "DisableColor" };
    for (int32 i = 0; i < eNUM_OF_COLORS; i++) {
        const char *pszAttr = GetAttr(atts, aColorNames[i], false);
        if (pszAttr) {
            unsigned long r, g, b, a;
            int iRet = sscanf(pszAttr, "%d,%d,%d,%d", &r, &g, &b, &a);
            if (iRet == 4) {
                m_aiColors[i] = (a << 24) | (r << 16) | (g << 8) | b;
            } else {
                ReadUIntHex(m_aiColors[i], atts, aColorNames[i]);
            }
        }
    }
}

