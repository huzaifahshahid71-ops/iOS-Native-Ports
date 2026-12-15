#include "engine/zwindows/zlineobj.h"
#include "engine/zwindows/zttfont.h"
#include "engine/zwindows/winsys.h"
#include "engine/zstdlib/zstring.h"
#include "engine/zstdlib/ccom.h"
#include "engine/enginedata/enginedatabase.h"
#include "common/zstl/zstlstring.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "openblood/crt.h"

// 0x0020b0e8: GetCharWidth (60 bytes)
int32 GetCharWidth(const char *&pChar, ZFONT *pFont) {
    return pFont->GetCharInfo(GetNextUTC4Char(pChar))->vAdvance[0];
}

TypeID ZLINEOBJ::m_Id = 0;
TypeID ZLINEOBJ::m_Mask = 0;
ZFactoryProducer<ZLINEOBJ> ZLINEOBJ_Producer(0x200038,
    ZGEOMCLASSINFO("ZLINEOBJ", sizeof(ZLINEOBJ), 0, 0x200038, 0, "ZCHAROBJ",
        ZGeomValidator<ZLINEOBJ>::SetTypeIDAndMask, &ZLINEOBJ::m_Id, &ZLINEOBJ::m_Mask));
ZGEOMCLASSINFO &ZLINEOBJ::m_OldClassInfo = ZLINEOBJ_Producer.m_Data;

// 0x0020b124: GetStringWidth (112 bytes)
int32 GetStringWidth(const char *pszString, int32 iNumChars, ZFONT *pFont) {
    int32 iWidth = 0;
    const char *pszCurrent = pszString;
    while (*pszCurrent && iNumChars-- != 0) {
        iWidth += GetCharWidth(pszCurrent, pFont);
    }
    return iWidth;
}

// 0x0020b194: FormatText (888 bytes)
bool FormatText(zstring &sFormattedText, const char *pszInputText, int &iNumOfLines, ZFONT *pFont, int iWidth) {
    if (iWidth != 0 && pszInputText != 0) {
        const char *pText = pszInputText;
        sFormattedText.clean();
        iNumOfLines = 1;
        ZWINDOWS *pSystem = static_cast<ZWINDOWS *>(
            ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "rWindows")));
        float fScale = 1.0f;
        if (pSystem != 0) {
            fScale = pSystem->GetBgScale();
        }
        int32 lMaxWidth = iWidth;
        lMaxWidth *= fScale;
        while (pText != 0 && strlen(pText) != 0) {
            int32 iWidth = lMaxWidth;
            int32 iIndex = -1;
            const char *pText2 = pText;
            const char *pEndLetter;
            uint32 iByteSize;
            const char *p;
            UTC4CHAR c;
            bool bForceInsertLine;
            while (iWidth >= 0) {
                pEndLetter = pText2;
                if (!*pEndLetter) {
                    break;
                }
                UTC4CHAR cchar = GetNextUTC4Char(pText2);
                iIndex++;
                if (cchar == '\n' || cchar == '\r') {
                    iNumOfLines++;
                    pEndLetter = pText2;
                    break;
                }
                const SGlyph *CIPtr = pFont->GetCharInfo(cchar);
                iWidth -= CIPtr->vAdvance[0];
            }
            p = pEndLetter;
            c = GetNextUTC4Char(p);
            iByteSize = pEndLetter - pText;
            if (iIndex < 0 && c != '\n' && c != '\r') {
                return false;
            }
            bForceInsertLine = false;
            if (lMaxWidth < GetStringWidth(pText, iIndex + 1, pFont)) {
                iNumOfLines++;
                int32 iLeftScan = 0;
                const char *szEndOfLine = reinterpret_cast<const char *>(
                    FindPrevUTF8Char(reinterpret_cast<const unsigned char *>(pText2) - 1, 5));
                while (iLeftScan < 26 && iLeftScan < iIndex) {
                    const char *pCurrentChar = reinterpret_cast<const char *>(
                        FindPrevUTF8Char(reinterpret_cast<const unsigned char *>(szEndOfLine) - 1, 5));
                    szEndOfLine = pCurrentChar;
                    UTC4CHAR cchar = GetNextUTC4Char(pCurrentChar);
                    if (cchar == 0 || cchar == '\n' || cchar == '\t' || cchar == ' ') {
                        break;
                    }
                    iLeftScan++;
                }
                if (iLeftScan >= 26 || iLeftScan >= iIndex) {
                    bForceInsertLine = true;
                } else {
                    iByteSize = szEndOfLine - pText;
                }
            }
            char *szLine = new char[iByteSize + 1];
            memcpy(szLine, pText, iByteSize);
            szLine[iByteSize] = 0;
            sFormattedText += szLine;
            delete[] szLine;
            char cchar = pText[iByteSize];
            if (cchar == '\n' || cchar == '\r' || cchar == '\t' || cchar == ' ') {
                sFormattedText += "\n";
                if (pText[iByteSize + 1] == '\n') {
                    pText += iByteSize + 2;
                } else {
                    pText += iByteSize + 1;
                }
            } else if (cchar != 0) {
                if (bForceInsertLine) {
                    sFormattedText += "\n";
                }
                pText += iByteSize;
            } else {
                pText += iByteSize;
            }
        }
    }
    return true;
}

// 0x0020b50c: ZLINEOBJ::ZLINEOBJ (56 bytes)
ZLINEOBJ::ZLINEOBJ(const char *Name, ZBaseGeom *pBaseGeom) : ZExtCharObj(Name, pBaseGeom), m_szText(0), m_iWidth(0) {}

// 0x0020b544: ZLINEOBJ::~ZLINEOBJ (84 bytes)
ZLINEOBJ::~ZLINEOBJ() {
    if (m_szText) {
        delete m_szText;
    }
}

// 0x0020b598: ZLINEOBJ::~ZLINEOBJ (88 bytes)

// 0x0020b5f0: ZLINEOBJ::SetText (136 bytes)
bool ZLINEOBJ::SetText(const char *pszText) {
    if (m_szText) {
        delete m_szText;
    }
    int32 length = strlen(pszText);
    m_szText = new char[length + 1];
    strcpy(m_szText, pszText);
    m_szText[length] = 0;
    return Wrap();
}

// 0x0020b678: ZLINEOBJ::SetWidth (52 bytes)
void ZLINEOBJ::SetWidth(int32 iWidth) {
    m_iWidth = iWidth;
    if (m_szText) {
        Wrap();
    }
}

// 0x0020b6ac: ZLINEOBJ::Wrap (144 bytes)
bool ZLINEOBJ::Wrap() {
    zstring sFormattedText;
    m_iNumberOfLines = 0;
    int iNumOfLines = 0;
    if (FormatText(sFormattedText, m_szText, iNumOfLines, m_pFont, m_iWidth)) {
        m_iNumberOfLines = iNumOfLines;
        return ZCHAROBJ::SetText(sFormattedText.c_str());
    }
    m_iNumberOfLines = 0;
    return ZCHAROBJ::SetText("");
}

// 0x0020b73c: ZLINEOBJ::GetCharWidth (64 bytes)
int32 ZLINEOBJ::GetCharWidth(const char *&pChar) {
    ZFONT *pFont = m_pFont;
    return pFont->GetCharInfo(GetNextUTC4Char(pChar))->vAdvance[0];
}

// 0x0020b77c: ZLINEOBJ::GetStringWidth (120 bytes)
int32 ZLINEOBJ::GetStringWidth(const char *pszString, int32 iNumChars) {
    int32 iWidth = 0;
    const char *pszCurrent = pszString;
    while (*pszCurrent && iNumChars-- != 0) {
        iWidth += GetCharWidth(pszCurrent);
    }
    return iWidth;
}

// 0x0020b7f4: ZLINEOBJ::ClassInit (20 bytes)
void ZLINEOBJ::ClassInit() {
    ZWINOBJ::ClassInit();
}

// 0x0020b808: ZLINEOBJ::Clear (60 bytes)
void ZLINEOBJ::Clear() {
    ZCHAROBJ::Clear();
    if (m_szText) {
        delete m_szText;
        m_szText = 0;
    }
}

// 0x0020b844: ZLINEOBJ::GetLineHeight (112 bytes)
int8 ZLINEOBJ::GetLineHeight() {
    return static_cast<int8>(m_pFont->GetCharInfo(' ')->vAdvance[1] * 1.5f + m_iLineSpacing);
}

// 0x0020b8b4: __static_initialization_and_destruction_0 (340 bytes)

// 0x0020ba08: global constructors keyed to GetCharWidth(char const*&, ZFONT*) (28 bytes)

// 0x0020ba24: global destructors keyed to GetCharWidth(char const*&, ZFONT*) (28 bytes)

// 0x0044cd20: ZLINEOBJ::GetProperties (12 bytes)
const ZPropertyInfo &ZLINEOBJ::GetProperties() const {
    return Info;
}

// 0x0044cd2c: ZLINEOBJ::GetObjectId (12 bytes)
TypeID ZLINEOBJ::GetObjectId() const {
    return m_Id;
}

// 0x0044cd38: ZLINEOBJ::GetObjectIdAndMask (28 bytes)
void ZLINEOBJ::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044cd54: ZLINEOBJ::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZLINEOBJ::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044cd60: ZLINEOBJ::GetWidth (12 bytes)
float ZLINEOBJ::GetWidth() const {
    return m_iWidth;
}

// 0x0044cd6c: ZGeomValidator<ZLINEOBJ>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZLINEOBJ>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0044cd80: ZFactoryProducer<ZLINEOBJ>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZLINEOBJ>::Create(ZGEOMCLASSINFO &);

// 0x0044cdc8: znew_placement<ZLINEOBJ, char const*, ZBaseGeom*> (48 bytes)
template ZLINEOBJ *znew_placement<ZLINEOBJ, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

