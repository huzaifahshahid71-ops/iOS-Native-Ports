#include "engine/zwindows/zsimplehtml.h"
#include "engine/zwindows/zttfont.h"
#include "engine/system/debugbreak.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/zstdlib/zstring.h"
#include "engine/zwindows/zwindowspack.h"
#include "engine/zstdlib/zmath.h"
#include "openblood/crt.h"

TypeID ZSIMPLEHTML::m_Id = 0;
TypeID ZSIMPLEHTML::m_Mask = 0;
ZFactoryProducer<ZSIMPLEHTML> ZSIMPLEHTML_Producer(0x20004a,
    ZGEOMCLASSINFO("ZSIMPLEHTML", sizeof(ZSIMPLEHTML), 0, 0x20004a, 0, "ZCHAROBJ",
        ZGeomValidator<ZSIMPLEHTML>::SetTypeIDAndMask, &ZSIMPLEHTML::m_Id, &ZSIMPLEHTML::m_Mask));
ZGEOMCLASSINFO &ZSIMPLEHTML::m_OldClassInfo = ZSIMPLEHTML_Producer.m_Data;

extern "C" long strtol(const char *str, char **endptr, int base);

enum {
    UNICODE_BYTE_ORDER_MARK = 0xfeff
};

enum EJustification {
    JUSTIFY_Left = 0x1,
    JUSTIFY_Right = 0x2,
    JUSTIFY_Center = 0x4,
    JUSTIFY_Fill = 0x800
};

static inline void Push(ZSafeStackArray<16, uint32> &stack, uint32 value) {
    stack.Add(value);
}

static inline void Push(ZSafeStackArray<128, ZSIMPLEHTML::STempWord> &stack, ZSIMPLEHTML::STempWord value) {
    stack.Add(value);
}

static inline int32 MaxHeight(int32 iHeight, int32 iOther) {
    return iHeight < iOther ? iOther : iHeight;
}

static inline void PopSafe(ZSafeStackArray<16, uint32> &stack) {
    if (stack.Count() > 1) {
        stack.Pop();
    }
}

enum EPicAlign {
    Left = 0,
    Right = 1,
    Column = 2
};

// 0x0020dbf0: ZSIMPLEHTML::ZSIMPLEHTML (60 bytes)
ZSIMPLEHTML::ZSIMPLEHTML(const char *Name, ZBaseGeom *pBaseGeom) : ZCHAROBJ(Name, pBaseGeom) {
    memset(m_aFonts, 0, sizeof(m_aFonts));
}

// 0x0020dc2c: ZSIMPLEHTML::~ZSIMPLEHTML (36 bytes)
ZSIMPLEHTML::~ZSIMPLEHTML() {}

// 0x0020dc50: ZSIMPLEHTML::~ZSIMPLEHTML (52 bytes)

// 0x0020dc84: ZSIMPLEHTML::SetTextRaw (952 bytes)
void ZSIMPLEHTML::SetTextRaw(const char *szText) {
    if (!szText)
        return;
    const char *szCurrent = m_szTextPtr;
    if (szCurrent) {
        if (!strcasecmp(szCurrent, szText))
            return;
        m_szTextPtr = 0;
    }
    if (!szText || !*szText) {
        RemoveGeometry();
        m_szStringId = 0;
        return;
    }
    m_szTextPtr = szText;
    m_szStringId = 0;
    ZCHAROBJ::CreateGeometry();
}

// 0x0020e03c: ZSIMPLEHTML::SetFonts (296 bytes)
void ZSIMPLEHTML::SetFonts(const REFTAB32 &rtFonts) {
    m_iNumFonts = 0;
    if (static_cast<uint32>(rtFonts.Count()) > 6) {
        Error("Too many fonts. Can only handle %d", 6);
    }
    RefRun RRun;
    rtFonts.RunInitNxtRef(&RRun);
    REF rFont = rtFonts.RunNxtRef(&RRun);
    while (RRun._RunPtr) {
        ZFONT *pFont = static_cast<ZFONT *>(ZGEOM::RefToPtr(rFont));
        if (pFont) {
            if (!IsGeomType<ZFONT>(pFont)) {
                Error("Font no. %d is not a ZFONT", m_iNumFonts + 1);
            }
            m_aFonts[m_iNumFonts++] = pFont;
        }
        rFont = rtFonts.RunNxtRef(&RRun);
    }
}

// 0x0020e164: ZSIMPLEHTML::GetFonts (12 bytes)
void ZSIMPLEHTML::GetFonts(REFTAB32 &rtFonts) {
    ZDebugBreak();
}

// 0x0020e170: ZSIMPLEHTML::GetTagType (632 bytes)
ETagType ZSIMPLEHTML::GetTagType(const char *szTagName) const {
    uint32 tagPrefix = 0;
    for (uint32 i = 0; i < 4; i++) {
        char character = szTagName[i];
        if (!character) {
            break;
        }
        tagPrefix <<= 8;
        tagPrefix |= character;
    }
    switch (tagPrefix) {
    case ('C' << 24) | ('O' << 16) | ('L' << 8) | 'O':
        return Color;
    case ('/' << 24) | ('C' << 16) | ('O' << 8) | 'L':
        return nColor;
    case ('A' << 24) | ('U' << 16) | ('T' << 8) | 'O':
        return AutoColumn;
    case ('/' << 24) | ('A' << 16) | ('U' << 8) | 'T':
        return nAutoColumn;
    case ('W' << 24) | ('I' << 16) | ('D' << 8) | 'T':
        return Width;
    case ('/' << 24) | ('W' << 16) | ('I' << 8) | 'D':
        return nWidth;
    case ('I' << 24) | ('N' << 16) | ('D' << 8) | 'E':
        return Indent;
    case ('/' << 24) | ('I' << 16) | ('N' << 8) | 'D':
        return nIndent;
    case ('F' << 24) | ('O' << 16) | ('N' << 8) | 'T':
        return Font;
    case ('/' << 24) | ('F' << 16) | ('O' << 8) | 'N':
        return nFont;
    case ('L' << 24) | ('I' << 16) | ('N' << 8) | 'E':
        return LineSpacing;
    case ('/' << 24) | ('L' << 16) | ('I' << 8) | 'N':
        return nLineSpacing;
    case ('K' << 24) | ('E' << 16) | ('R' << 8) | 'N':
        return Kerning;
    case ('/' << 24) | ('K' << 16) | ('E' << 8) | 'R':
        return nKerning;
    case ('J' << 24) | ('U' << 16) | ('S' << 8) | 'T':
        return Justify;
    case ('/' << 24) | ('J' << 16) | ('U' << 8) | 'S':
        return nJustify;
    case ('G' << 24) | ('U' << 16) | ('T' << 8) | 'T':
        return Gutter;
    case ('/' << 24) | ('G' << 16) | ('U' << 8) | 'T':
        return nGutter;
    case ('!' << 16) | ('-' << 8) | '-':
        return Comment;
    case ('C' << 24) | ('A' << 16) | ('P' << 8) | 'S':
        return Caps;
    case ('/' << 24) | ('C' << 16) | ('A' << 8) | 'P':
        return nCaps;
    case ('T' << 24) | ('A' << 16) | ('B' << 8) | 'S':
        return TabSize;
    case ('/' << 24) | ('T' << 16) | ('A' << 8) | 'B':
        return nTabSize;
    case ('B' << 24) | ('E' << 16) | ('F' << 8) | 'O':
        return BeforeLine;
    case ('/' << 24) | ('B' << 16) | ('E' << 8) | 'F':
        return nBeforeLine;
    case ('T' << 16) | ('A' << 8) | 'B':
        return Tab;
    case ('I' << 16) | ('M' << 8) | 'G':
        return Img;
    case ('B' << 8) | 'R':
        return Br;
    case ('L' << 8) | 'T':
        return Lt;
    case ('G' << 8) | 'T':
        return Gt;
    default:
        return Invalid;
    }
}

// 0x0020e3e8: ZSIMPLEHTML::IsNonWord (92 bytes)
bool ZSIMPLEHTML::IsNonWord(UTC4CHAR uChar) {
    return IsWhiteSpace(uChar) || uChar == '=' || uChar == '>' || uChar == 0;
}

// 0x0020e444: ZSIMPLEHTML::IsWhiteSpace (52 bytes)
bool ZSIMPLEHTML::IsWhiteSpace(UTC4CHAR uChar) {
    return uChar == ' ' || uChar == '\t' || uChar == '\n' || uChar == '\r';
}

// 0x0020e478: ZSIMPLEHTML::IsPunctuation (76 bytes)
bool ZSIMPLEHTML::IsPunctuation(UTC4CHAR uChar) {
    return uChar == '.' || uChar == ',' || uChar == ':' || uChar == ';' || uChar == '-' || uChar == '"' || uChar == '\'';
}

// 0x0020e4c4: ZSIMPLEHTML::ReadWord (248 bytes)
uint32 ZSIMPLEHTML::ReadWord(const char *szStart, MYSTR *pDest) const {
    const char *p = szStart;
    char quote = *p;
    if (quote == '"') {
        p++;
        char *pEndQuote = const_cast<char *>(strchr(p, '"'));
        if (pEndQuote) {
            *pEndQuote = 0;
            *pDest = p;
            p = pEndQuote + 1;
            *pEndQuote = quote;
        } else {
            return 0;
        }
    } else {
        char szDebugText[128];
        char sTmp[2];
        sTmp[1] = 0;
        while (!IsNonWord(*p)) {
            sTmp[0] = *p++;
            *pDest += sTmp;
        }
    }
    return p - szStart;
}

// 0x0020e5bc: ZSIMPLEHTML::ReadAttribute (336 bytes)
bool ZSIMPLEHTML::ReadAttribute(const char *szStart, const char *szName, MYSTR *pDest) const {
    char *pEnd = const_cast<char *>(strchr(szStart, '>'));
    if (!pEnd) {
        return false;
    }
    *pEnd = 0;
    const char *p = szStart;
    const char *pName;
    do {
        pName = stristr(p, szName);
        if (!pName) {
            break;
        }
        strlen(szName);
        if ((pName == szStart || IsNonWord(pName[-1])) && IsNonWord(pName[strlen(szName)])) {
            pName += strlen(szName);
            while (*pName && (IsWhiteSpace(*pName) || *pName == '=')) {
                pName++;
            }
        } else {
            p = pName + strlen(szName);
            pName = 0;
        }
        if (pName) {
            break;
        }
    } while (*p);
    bool bSuccess = pName && ReadWord(pName, pDest);
    *pEnd = '>';
    return bSuccess;
}

// 0x0020e70c: ZSIMPLEHTML::ParseImgTag (1440 bytes)
void ZSIMPLEHTML::ParseImgTag(const char *szText, SHtmlState *pState) const {
    MYSTR sSrc;
    if (!ReadAttribute(szText, "SRC", &sSrc))
        return;
    ZGEOM *pImage = Parent()->FindGeom(sSrc, 0);
    if (!pImage)
        return;
    if (!pImage->Active())
        pImage->Activate(true);
    MYSTR sAlign;
    EPicAlign eAlign = Right;
    if (ReadAttribute(szText, "ALIGN", &sAlign)) {
        if (!strcasecmp(sAlign, "Left"))
            eAlign = Left;
        else if (!strcasecmp(sAlign, "Right"))
            eAlign = Right;
        else if (!strcasecmp(sAlign, "Column"))
            eAlign = Column;
    }
    int32 iBorderLeft;
    int32 iBorderRight;
    int32 iBorderTop;
    int32 iBorderBottom;
    MYSTR sBorder;
    if (ReadAttribute(szText, "BORDER", &sBorder)) {
        int32 iRead = sscanf(sBorder, "%d,%d,%d,%d", &iBorderLeft, &iBorderRight, &iBorderTop, &iBorderBottom);
        switch (iRead) {
        case 0:
            iBorderLeft = 8;
        case 1:
            iBorderRight = iBorderLeft;
        case 2:
            iBorderTop = iBorderRight;
        case 3:
            iBorderBottom = iBorderTop;
        case 4:
            break;
        }
    } else {
        iBorderLeft = iBorderRight = iBorderTop = iBorderBottom = 0;
    }
    V3 vImgSize;
    V3 vImgCen;
    V3 vImgRightBottom;
    V3 vImgPos;
    pImage->GetSize(vImgSize);
    pImage->GetCen(vImgCen);
    vadd(vImgRightBottom, vImgCen, vImgSize);
    int32 iLeftEdge = pState->Indent(0);
    int32 iRightEdge = pState->Width(0) + pState->Indent(0);
    int32 iTopEdge = pState->vPen[1] - pState->FontHeight();
    switch (eAlign) {
    case Left:
        zmath::vset(vImgPos, pState->Indent(0) + iBorderLeft, iTopEdge + iBorderTop, 0.0f);
        iLeftEdge += vImgRightBottom[0] + iBorderLeft + iBorderRight;
        break;
    case Right:
        zmath::vset(vImgPos, pState->Width(0) - vImgRightBottom[0] - iBorderRight, iTopEdge + iBorderTop, 0.0f);
        iRightEdge -= vImgRightBottom[0] + iBorderLeft + iBorderRight;
        break;
    case Column:
        zmath::vset(vImgPos, (pState->Indent(0) + pState->Width(0) - vImgRightBottom[0]) * 0.5f, iTopEdge + iBorderTop, 0.0f);
        iRightEdge = iLeftEdge;
        break;
    }
    pState->OffLimits.iLeft = iLeftEdge;
    pState->OffLimits.iWidth = iRightEdge;
    pState->OffLimits.iTop = vImgPos[1] - iBorderTop;
    pState->OffLimits.iBottom = vImgPos[1] + vImgRightBottom[1] + iBorderBottom;
    vadd(vImgPos, m_pBaseGeom->m_vPos);
    Parent()->GetRootPoint(vImgPos);
    pImage->Parent()->GetLocalPoint(vImgPos);
    pImage->SetPos(vImgPos);
    pImage->Hide(false);
    if (iRightEdge < iLeftEdge + 30)
        pState->OffLimits.bFullWidth = true;
}

// 0x0020ecac: ZSIMPLEHTML::ParseHtmlTag (2124 bytes)
UTC4CHAR ZSIMPLEHTML::ParseHtmlTag(const char **szText, SHtmlState *pState) const {
    const char *pText = *szText;
    UTC4CHAR uCurrentChar;
    char szTagName[128];
    char *pTagName = szTagName;
    ETagType eType;
    uint32 iValue;
    char *pTagEnd;
    if (!strncmp(pText, "!--", 3)) {
        *szText = strstr(pText, "-->");
        if (!*szText) {
            *szText = "Non-terminated <lt>!--";
        } else {
            *szText += 3;
        }
        return 0;
    }
    while ((uCurrentChar = GetNextUTC4Char(pText)) != 0) {
        if (pTagName - szTagName >= sizeof(szTagName) - 1) {
            Error("Internal error in ParseHtmlTag[1] (please report to hst)");
        }
        if ((uCurrentChar >= 'A' && uCurrentChar <= 'Z') || uCurrentChar == '/' || uCurrentChar == '!' || uCurrentChar == '-') {
            *pTagName++ = uCurrentChar;
        } else if (uCurrentChar >= 'a' && uCurrentChar <= 'z') {
            *pTagName++ = uCurrentChar - ('a' - 'A');
        } else {
            *pTagName = 0;
            break;
        }
        if (pTagName == szTagName + sizeof(szTagName) - 1) {
            *pTagName = 0;
            break;
        }
    }
    eType = GetTagType(szTagName);
    pTagEnd = const_cast<char *>(strchr(pText - 1, '>'));
    if (!pTagEnd) {
        return -1;
    }
    *szText = pTagEnd + 1;
    switch (eType) {
    case Color: {
        char *pEnd;
        iValue = strtoul(pText, &pEnd, 16);
        if (pEnd - pText < 7) {
            iValue |= 0xff000000;
        }
        pText = pEnd;
        Push(pState->ColorStack, iValue);
        return 0;
    }
    case nColor:
        PopSafe(pState->ColorStack);
        return 0;
    case AutoColumn:
        iValue = strtoul(pText, const_cast<char **>(&pText), 10);
        if (!iValue) {
            iValue = 200;
        }
        Push(pState->ColumnHeightStack, iValue);
        Push(pState->ColumnTopStack, pState->vPen[1]);
        pState->iColumnLeft = pState->Indent(pState->vPen[1]);
        return 0;
    case nAutoColumn:
        pState->vPen[1] = pState->ColumnTop() + pState->ColumnHeight();
        pState->vPen[0] = pState->Indent(0);
        PopSafe(pState->ColumnHeightStack);
        PopSafe(pState->ColumnTopStack);
        pState->iColumnLeft = 0;
        return 0;
    case Width:
        iValue = strtoul(pText, const_cast<char **>(&pText), 10);
        Push(pState->WidthStack, iValue);
        return 0;
    case nWidth:
        PopSafe(pState->WidthStack);
        return 0;
    case Indent:
        iValue = strtoul(pText, const_cast<char **>(&pText), 10);
        Push(pState->IndentStack, iValue);
        return 0;
    case nIndent:
        PopSafe(pState->IndentStack);
        return 0;
    case Font:
        iValue = strtoul(pText, const_cast<char **>(&pText), 10) - 1;
        if (iValue >= 6 || !m_aFonts[iValue]) {
            Error("Trying to use font no. %d, which doesn't exist", iValue + 1);
        }
        Push(pState->FontStack, iValue);
        return 0;
    case nFont:
        PopSafe(pState->FontStack);
        return 0;
    case LineSpacing:
        iValue = strtol(pText, const_cast<char **>(&pText), 10);
        Push(pState->LinespaceStack, iValue);
        return 0;
    case nLineSpacing:
        PopSafe(pState->LinespaceStack);
        return 0;
    case Kerning:
        iValue = strtol(pText, const_cast<char **>(&pText), 10);
        Push(pState->KerningStack, iValue);
        return 0;
    case nKerning:
        PopSafe(pState->LinespaceStack);
        return 0;
    case Justify: {
        const char *p = pText;
        while (IsNonWord(*p)) {
            p++;
        }
        MYSTR sJust;
        ReadWord(p, &sJust);
        if (!strcasecmp(sJust, "left")) {
            iValue = JUSTIFY_Left;
        } else if (!strcasecmp(sJust, "right")) {
            iValue = JUSTIFY_Right;
        } else if (!strcasecmp(sJust, "center")) {
            iValue = JUSTIFY_Center;
        } else if (!strcasecmp(sJust, "fill")) {
            iValue = JUSTIFY_Fill;
        } else {
            return 0;
        }
        Push(pState->JustifyStack, iValue);
        return 0;
    }
    case nJustify:
        PopSafe(pState->JustifyStack);
        return 0;
    case Gutter:
        iValue = strtol(pText, const_cast<char **>(&pText), 10);
        Push(pState->GutterStack, iValue);
        return 0;
    case nGutter:
        PopSafe(pState->GutterStack);
        return 0;
    case Comment:
        ZDebugBreak();
    case Caps: {
        const char *p = pText;
        MYSTR sMode;
        ReadWord(p, &sMode);
        if (!strcasecmp(sMode, "all")) {
            iValue = CM_ALL;
        } else if (!strcasecmp(sMode, "line")) {
            iValue = CM_LINE;
        } else if (!strcasecmp(sMode, "word")) {
            iValue = CM_WORD;
        } else if (!strcasecmp(sMode, "next")) {
            iValue = CM_NEXT;
        } else {
            return 0;
        }
        Push(pState->CapsStack, iValue);
        return 0;
    }
    case nCaps:
        PopSafe(pState->CapsStack);
        return 0;
    case TabSize:
        iValue = strtol(pText, const_cast<char **>(&pText), 10);
        Push(pState->TabSizeStack, iValue);
        return 0;
    case nTabSize:
        PopSafe(pState->TabSizeStack);
        return 0;
    case BeforeLine:
        iValue = strtol(pText, const_cast<char **>(&pText), 10);
        if (iValue < pState->iCurrentLine) {
            pState->iBlockSkip++;
        }
        return 0;
    case nBeforeLine:
        pState->iBlockSkip--;
        if (pState->iBlockSkip < 0) {
            pState->iBlockSkip = 0;
        }
        return 0;
    case Tab:
        return '\t';
    case Img:
        ParseImgTag(pText, pState);
        return 0;
    case Br:
        return '\n';
    case Lt:
        return '<';
    case Gt:
        return '>';
    case Invalid:
    default:
        return -1;
    }
}

// 0x0020f4f8: ZSIMPLEHTML::SHtmlState::SHtmlState (72 bytes)
ZSIMPLEHTML::SHtmlState::SHtmlState(ZFONT **pFonts) {
    m_pFonts = pFonts;
    WidthStack.m_lNrEntries = 0;
    IndentStack.m_lNrEntries = 0;
    JustifyStack.m_lNrEntries = 0;
    ColumnHeightStack.m_lNrEntries = 0;
    ColumnTopStack.m_lNrEntries = 0;
    FontStack.m_lNrEntries = 0;
    LinespaceStack.m_lNrEntries = 0;
    KerningStack.m_lNrEntries = 0;
    GutterStack.m_lNrEntries = 0;
    CapsStack.m_lNrEntries = 0;
    TabSizeStack.m_lNrEntries = 0;
    ColorStack.m_lNrEntries = 0;
    SetDefault();
}

// 0x0020f540: ZSIMPLEHTML::SHtmlState::SetDefault (224 bytes)
void ZSIMPLEHTML::SHtmlState::SetDefault() {
    ColorStack.Clear();
    WidthStack.Clear();
    IndentStack.Clear();
    JustifyStack.Clear();
    FontStack.Clear();
    LinespaceStack.Clear();
    KerningStack.Clear();
    ColumnHeightStack.Clear();
    ColumnTopStack.Clear();
    GutterStack.Clear();
    OffLimits.iTop = 0;
    OffLimits.iBottom = 0;
    OffLimits.bFullWidth = false;
    ColorStack.Add(0xff000000);
    WidthStack.Add(450);
    IndentStack.Add(0);
    JustifyStack.Add(1);
    FontStack.Add(0);
    LinespaceStack.Add(-10);
    KerningStack.Add(0);
    ColumnHeightStack.Add(0);
    ColumnTopStack.Add(0);
    GutterStack.Add(10);
    CapsStack.Add(CM_NONE);
    TabSizeStack.Add(50);
    iColumnLeft = 0;
    iCurrentLine = 1;
    iBlockSkip = 0;
}

// 0x0020f620: ZSIMPLEHTML::SHtmlState::Color (24 bytes)
uint32 ZSIMPLEHTML::SHtmlState::Color() const {
    return ColorStack.Top();
}

// 0x0020f638: ZSIMPLEHTML::SHtmlState::Width (248 bytes)
uint32 ZSIMPLEHTML::SHtmlState::Width(int32 iLineOffset) const {
    int32 iRightIndent = 0;
    if (ColumnHeight()) {
        iRightIndent = Gutter();
    }
    int32 lIndex = WidthStack.m_lNrEntries - 1;
    uint32 iWidth = WidthStack.m_Array[lIndex] - iRightIndent;
    if (vPen[1] + iLineOffset - FontHeight() < OffLimits.iBottom && OffLimits.iTop < vPen[1] + iLineOffset) {
        if (static_cast<uint32>(OffLimits.iWidth) < iWidth) {
            return OffLimits.iWidth;
        }
    }
    return iWidth;
}

// 0x0020f730: ZSIMPLEHTML::SHtmlState::FontHeight (52 bytes)
uint32 ZSIMPLEHTML::SHtmlState::FontHeight() const {
    return Font()->GetCharInfo('W')->vSize[1];
}

// 0x0020f764: ZSIMPLEHTML::SHtmlState::Indent (84 bytes)
uint32 ZSIMPLEHTML::SHtmlState::Indent(int32 iLineOffset) const {
    float fLine = vPen[1] + iLineOffset;
    if (fLine < OffLimits.iBottom && OffLimits.iTop < fLine) {
        return OffLimits.iLeft;
    }
    int32 lIndex = IndentStack.m_lNrEntries - 1;
    return IndentStack.m_Array[lIndex];
}

// 0x0020f7b8: ZSIMPLEHTML::SHtmlState::Font (40 bytes)
ZFONT *ZSIMPLEHTML::SHtmlState::Font() const {
    int32 lIndex = FontStack.m_lNrEntries - 1;
    return m_pFonts[FontStack.m_Array[lIndex]];
}

// 0x0020f7e0: ZSIMPLEHTML::SHtmlState::LineSpacing (24 bytes)
int32 ZSIMPLEHTML::SHtmlState::LineSpacing() const {
    int32 lIndex = LinespaceStack.m_lNrEntries - 1;
    return LinespaceStack.m_Array[lIndex];
}

// 0x0020f7f8: ZSIMPLEHTML::SHtmlState::Kerning (24 bytes)
int32 ZSIMPLEHTML::SHtmlState::Kerning() const {
    int32 lIndex = KerningStack.m_lNrEntries - 1;
    return KerningStack.m_Array[lIndex];
}

// 0x0020f810: ZSIMPLEHTML::SHtmlState::ColumnHeight (24 bytes)
uint32 ZSIMPLEHTML::SHtmlState::ColumnHeight() const {
    int32 lIndex = ColumnHeightStack.m_lNrEntries - 1;
    return ColumnHeightStack.m_Array[lIndex];
}

// 0x0020f828: ZSIMPLEHTML::SHtmlState::ColumnTop (24 bytes)
uint32 ZSIMPLEHTML::SHtmlState::ColumnTop() const {
    int32 lIndex = ColumnTopStack.m_lNrEntries - 1;
    return ColumnTopStack.m_Array[lIndex];
}

// 0x0020f840: ZSIMPLEHTML::SHtmlState::Gutter (24 bytes)
uint32 ZSIMPLEHTML::SHtmlState::Gutter() const {
    int32 lIndex = GutterStack.m_lNrEntries - 1;
    return GutterStack.m_Array[lIndex];
}

// 0x0020f858: ZSIMPLEHTML::SHtmlState::Alignment (24 bytes)
uint32 ZSIMPLEHTML::SHtmlState::Alignment() const {
    int32 lIndex = JustifyStack.m_lNrEntries - 1;
    return JustifyStack.m_Array[lIndex];
}

// 0x0020f870: ZSIMPLEHTML::SHtmlState::Caps (24 bytes)
ZSIMPLEHTML::ECapsMode ZSIMPLEHTML::SHtmlState::Caps() const {
    int32 lIndex = CapsStack.m_lNrEntries - 1;
    return static_cast<ECapsMode>(CapsStack.m_Array[lIndex]);
}

// 0x0020f888: ZSIMPLEHTML::SHtmlState::TabSize (24 bytes)
int32 ZSIMPLEHTML::SHtmlState::TabSize() const {
    int32 lIndex = TabSizeStack.m_lNrEntries - 1;
    return TabSizeStack.m_Array[lIndex];
}

// 0x0020f8a0: ZSIMPLEHTML::AlignFaces (88 bytes)
void ZSIMPLEHTML::AlignFaces(int32 lWidth, int32 lNumChars, STempGlyph *pEnd, uint32 iAlignment) {
    if ((iAlignment & ALIGNFLAG_HORIZONTAL) == 0 || (iAlignment & ALIGNFLAG_LEFT) != 0) {
        return;
    }
    int32 lHalfWidth = lWidth >> 1;
    if ((iAlignment & ALIGNFLAG_CENTER) != 0) {
        lWidth = lHalfWidth;
    }
    for (int32 lIndex = -lNumChars; lIndex != 0; lIndex++) {
        pEnd[lIndex].vPos[0] -= lWidth;
    }
}

// 0x0020f8f8: ZSIMPLEHTML::CreateGeometry (80 bytes)
bool ZSIMPLEHTML::CreateGeometry() {
    setlocale(0, "danish");
    bool bResult = CreateGeometryInternal();
    setlocale(0, "C");
    return bResult;
}

// 0x0020f948: ZSIMPLEHTML::CreateGeometryInternal (3772 bytes)
bool ZSIMPLEHTML::CreateGeometryInternal() {
    if (!m_pFont)
        return false;
    uint32 iMaxNumSprites = strlen(m_szTextPtr);
    ZSafeStackArray<128, STempWord> Words;
    uint32 lLineLength = 0;
    bool bWhiteSpace = true;
    bool bFirst = true;
    bool bFirstWord = true;
    bool bSoftBreak = false;
    bool bSoftBreakStart = false;
    UTC4CHAR uLastChar = 0;
    RemoveGeometry();
    SHtmlState State(m_aFonts);
    m_dwDrawMode = m_pFont->GetDrawMode();
    State.vPen[0] = 0.0f;
    State.vPen[1] = 0.0f;
    STempGlyph *aTempGlyphs = new STempGlyph[iMaxNumSprites];
    STempGlyph *pTempGlyph = aTempGlyphs;
    STempWord sCurrentLine;
    sCurrentLine.lHeight = 0;
    sCurrentLine.pBegin = aTempGlyphs;
    sCurrentLine.bSoftBroken = false;
    const char *pText = m_szTextPtr;
    const SGlyph *pSpaceGlyph = State.Font()->GetCharInfo(' ');
    uint32 lLineHeight = static_cast<int32>(pSpaceGlyph->vAdvance[1] * 1.5f);
    if (*reinterpret_cast<const uint16 *>(pText) == UNICODE_BYTE_ORDER_MARK) {
        Error("Text is unicode (must be UTF-8)");
    }
    UTC4CHAR uCurrentChar;
    while ((uCurrentChar = GetNextUTC4Char(pText)) != 0) {
        if (bFirst && uCurrentChar == UNICODE_BYTE_ORDER_MARK)
            continue;
        bFirst = false;
        switch (uCurrentChar) {
        case '\t':
        case '\n':
        case '\r':
        case ' ':
            if (bWhiteSpace)
                continue;
            bWhiteSpace = true;
            uCurrentChar = ' ';
            break;
        case '<':
            uCurrentChar = ParseHtmlTag(&pText, &State);
            pSpaceGlyph = State.Font()->GetCharInfo(' ');
            lLineHeight = static_cast<int32>(pSpaceGlyph->vAdvance[1] * 1.5f);
            if (!uCurrentChar)
                continue;
            break;
        }
        if (State.iBlockSkip)
            continue;
        switch (uCurrentChar) {
        case '\n': {
            if (State.OffLimits.bFullWidth) {
                State.OffLimits.bFullWidth = false;
                State.vPen[1] = State.OffLimits.iBottom;
            }
            int32 iHeight;
            float fYOffset = iHeight = (sCurrentLine.lHeight ? sCurrentLine.lHeight : lLineHeight) + State.LineSpacing();
            State.vPen[0] = State.iColumnLeft + State.Indent(State.vPen[1]);
            if (State.Alignment() & JUSTIFY_Center) {
                CenterJustify(&State, pTempGlyph - lLineLength, pTempGlyph - 1);
            }
            if (State.Alignment() & JUSTIFY_Right) {
                RightJustify(&State, pTempGlyph - lLineLength, pTempGlyph - 1);
            }
            if (State.ColumnHeight()) {
                if (State.vPen[1] + fYOffset - State.ColumnTop() > State.ColumnHeight() - iHeight) {
                    State.iColumnLeft += State.Width(0) + State.Gutter();
                    if (State.OffLimits.iBottom) {
                        fYOffset = State.OffLimits.iBottom - State.vPen[1] + iHeight;
                        fYOffset -= fast_mod(fYOffset, iHeight);
                    } else {
                        fYOffset = State.ColumnTop() - State.vPen[1];
                    }
                    State.vPen[0] = State.iColumnLeft + State.Indent(State.vPen[1]);
                }
            }
            State.vPen[1] += fYOffset;
            State.iCurrentLine++;
            sCurrentLine.lHeight = 0;
            sCurrentLine.pBegin = pTempGlyph;
            uLastChar = 0;
            lLineLength = 0;
            Words.Clear();
            bWhiteSpace = true;
            if (State.Caps() == CM_LINE) {
                Push(State.CapsStack, CM_NEXTPOP);
            }
            break;
        }
        case '\r':
            bWhiteSpace = true;
            uLastChar = 0;
            break;
        case ' ':
            State.vPen[0] += pSpaceGlyph->vAdvance[0];
            uLastChar = 0;
            bWhiteSpace = true;
            break;
        case '\t':
            uLastChar = 0;
            bWhiteSpace = true;
            State.vPen[0] += State.TabSize() - fast_mod(State.vPen[0], State.TabSize());
            break;
        case ',':
        case '.':
            if (!Words.Count()) {
                State.vPen[0] = State.iColumnLeft + State.Indent(State.vPen[1]);
            } else {
                bWhiteSpace = false;
                uLastChar = pTempGlyph[-1].pGlyph->uChar;
                State.vPen[0] = pTempGlyph[-1].vPos[0] + pTempGlyph[-1].pGlyph->vAdvance[0];
            }
        case '-':
            bSoftBreakStart = true;
        default:
            if (State.Caps() == CM_ALL) {
                uCurrentChar = toupper(uCurrentChar);
            } else if (State.Caps() == CM_NEXT || State.Caps() == CM_NEXTPOP) {
                uCurrentChar = toupper(uCurrentChar);
                PopSafe(State.CapsStack);
                if (State.Caps() == CM_NEXT) {
                    Push(State.CapsStack, CM_NONE);
                }
            }
            sCurrentLine.lHeight = static_cast<int32>(pSpaceGlyph->vAdvance[1] * 1.5f) < static_cast<int32>(sCurrentLine.lHeight) ? sCurrentLine.lHeight : static_cast<int32>(pSpaceGlyph->vAdvance[1] * 1.5f);
            if (bWhiteSpace | bFirstWord | bSoftBreak) {
                STempWord sTemp;
                sTemp.pBegin = pTempGlyph;
                sTemp.lHeight = 0;
                sTemp.bSoftBroken = !(bWhiteSpace | bFirstWord);
                Push(Words, sTemp);
                if ((bWhiteSpace | bFirstWord) && State.Caps() == CM_WORD) {
                    uCurrentChar = toupper(uCurrentChar);
                }
                bFirstWord = false;
                bWhiteSpace = false;
            }
            Words[Words.Count() - 1].lHeight = MaxHeight(pSpaceGlyph->vAdvance[1] * 1.5f, Words[Words.Count() - 1].lHeight);
            lLineLength++;
            if (uLastChar) {
                State.vPen[0] -= m_pFont->GetKerning(uLastChar, uCurrentChar);
                State.vPen[0] += State.Kerning() / 10.0f;
            }
            uLastChar = uCurrentChar;
            pTempGlyph->lColor = State.Color();
            pTempGlyph->pGlyph = State.Font()->GetCharInfo(uLastChar);
            v2copy(pTempGlyph->vPos, State.vPen);
            State.vPen[0] += pTempGlyph->pGlyph->vAdvance[0];
            pTempGlyph++;
            if (State.Width(0) + State.iColumnLeft < State.vPen[0]) {
                STempWord w = Words[Words.Count() - 1];
                int32 iLineHeight = w.lHeight + State.LineSpacing();
                V2 vOffset;
                vOffset[1] = iLineHeight;
                if (State.Width(vOffset[1]) < 30) {
                    vOffset[1] += State.OffLimits.iBottom - State.vPen[1];
                }
                vOffset[0] = State.Indent(vOffset[1]) - w.pBegin->vPos[0];
                STempGlyph *pLastGlyph = Words.Count() > 1 ? Words[Words.Count() - 1].pBegin - 1 : pTempGlyph - 1;
                if (State.Alignment() & JUSTIFY_Fill) {
                    FillJustify(&Words, &State, lLineLength, pTempGlyph - lLineLength);
                }
                if (State.Alignment() & JUSTIFY_Center) {
                    CenterJustify(&State, pTempGlyph - lLineLength, pLastGlyph);
                }
                if (State.Alignment() & JUSTIFY_Right) {
                    RightJustify(&State, pTempGlyph - lLineLength, pLastGlyph);
                }
                lLineLength = pTempGlyph - w.pBegin;
                if (State.ColumnHeight()) {
                    if (State.vPen[1] - State.ColumnTop() + vOffset[1] > State.ColumnHeight() - iLineHeight) {
                        State.iColumnLeft += State.Width(0) + State.Gutter();
                        if (State.OffLimits.iBottom) {
                            vOffset[1] = State.OffLimits.iBottom - static_cast<int32>(State.vPen[1]) + (iLineHeight >> 1);
                            vOffset[1] -= fast_mod(vOffset[1], iLineHeight);
                        } else {
                            vOffset[1] = static_cast<int32>(State.ColumnTop() - static_cast<int32>(State.vPen[1]) + State.OffLimits.iBottom);
                        }
                    }
                }
                vOffset[0] += State.iColumnLeft;
                for (STempGlyph *pWGlyph = w.pBegin; pWGlyph < pTempGlyph; pWGlyph++) {
                    v2add(pWGlyph->vPos, vOffset);
                }
                State.vPen[1] += vOffset[1];
                State.vPen[0] += vOffset[0];
                State.iCurrentLine++;
                Words.Clear();
                sCurrentLine.lHeight = w.lHeight;
                w.bSoftBroken = false;
                Push(Words, w);
            }
            break;
        }
        bSoftBreak = bSoftBreakStart;
        bSoftBreakStart = false;
    }
    AlignFaces(State.vPen[0], lLineLength, pTempGlyph, State.Alignment());
    uint32 lNumGlyphs = pTempGlyph - aTempGlyphs;
    m_pSprites = g_pRenderDll->m_pPrimControl->AllocSpriteArrayUV(lNumGlyphs);
    if (lNumGlyphs && !m_pSprites)
        return false;
    STextureRef *pTexRefs = new STextureRef[iMaxNumSprites];
    STextureRef *pCurrentTexRef = pTexRefs;
    SSpriteArrayElementUV *pFace = m_pSprites;
    for (uint32 iGlyph = 0; iGlyph < lNumGlyphs; iGlyph++) {
        const SGlyph *pGlyph = aTempGlyphs[iGlyph].pGlyph;
        pCurrentTexRef->rTexture = pGlyph->rTexture;
        pCurrentTexRef->iSprite = pFace - m_pSprites;
        pCurrentTexRef++;
        pFace->fScale[0] = pGlyph->vSize[0];
        pFace->fScale[1] = pGlyph->vSize[1];
        pFace->p[0] = aTempGlyphs[iGlyph].vPos[0] + pGlyph->vStart[0] + pFace->fScale[0] * 0.5f;
        pFace->p[1] = -(aTempGlyphs[iGlyph].vPos[1] + pGlyph->vStart[1] + pFace->fScale[1] * 0.5f);
        pFace->p[2] = 0.0f;
        pFace->u[0] = pGlyph->vUV1[0] / 128.0f;
        pFace->v[0] = pGlyph->vUV2[1] / 128.0f;
        pFace->u[1] = pGlyph->vUV2[0] / 128.0f;
        pFace->v[1] = pGlyph->vUV1[1] / 128.0f;
        g_pRenderDll->m_pPrimControl->ColorUTOIU(&pFace->lColor, &aTempGlyphs[iGlyph].lColor);
        pFace++;
    }
    m_iNumSprites = lNumGlyphs;
    m_iNumSpriteArrays = CreateWinFaces(pTexRefs, m_pSprites, m_pPrims, m_pSpriteArrays, m_iNumSprites, m_dwDrawMode, this, 0);
    RecalcMaxMin();
    m_bModified = true;
    delete[] aTempGlyphs;
    delete[] pTexRefs;
    return true;
}

// 0x00210804: ZSIMPLEHTML::FillJustify (708 bytes)
void ZSIMPLEHTML::FillJustify(ZSafeStackArray<128, STempWord> *pWords, SHtmlState *pState, uint32 lLineLength, STempGlyph *pFirstGlyph) {
    const STempWord &LastWord = (*pWords)[pWords->Count() - 1];
    float fSpaceWeight = 0.8f;
    float fRight = LastWord.pBegin[-1].vPos[0] + LastWord.pBegin[-1].pGlyph->vSize[0] - pFirstGlyph->vPos[0];
    float fLeftOffset = pFirstGlyph->vPos[0] - float(pState->Indent(0) + pState->iColumnLeft);
    uint32 lWidth = pState->Width(0);
    float fWidth = float(lWidth - pState->Indent(0)) - fLeftOffset;
    const SGlyph *pLastGlyph = LastWord.pBegin[-1].pGlyph;
    if (IsPunctuation(pLastGlyph->uChar)) {
        fWidth += pLastGlyph->vSize[0] * 0.4f;
    }
    int32 iNumSpaces = -1;
    int32 iWord;
    for (iWord = 0; iWord < pWords->Count() - 1; iWord++) {
        if (!(*pWords)[iWord].bSoftBroken) {
            iNumSpaces++;
        }
    }
    if (iNumSpaces <= 0) {
        fSpaceWeight = 0.0f;
    }
    float fDistance = fWidth - fRight;
    float fLetterWeight = 1.0f - fSpaceWeight;
    float fSpaceSpace = fDistance * fSpaceWeight / iNumSpaces;
    float fLetterScale = fLetterWeight * (fWidth / fRight - 1.0f) + 1.0f;
    float fSpaceOffset = 0.0f;
    float fLeftEdge = float(pState->Indent(0) + pState->iColumnLeft);
    for (iWord = 0; iWord < pWords->Count() - 1; iWord++) {
        const STempWord &Word = (*pWords)[iWord];
        const STempWord &NextWord = (*pWords)[iWord + 1];
        if (Word.bSoftBroken) {
            fSpaceOffset -= fSpaceSpace;
        }
        for (STempGlyph *pGlyph = Word.pBegin; pGlyph != NextWord.pBegin; pGlyph++) {
            float fLeft = pGlyph->vPos[0] - fLeftEdge;
            pGlyph->vPos[0] = fLeft * fLetterScale + fSpaceOffset + fLeftEdge;
        }
        fSpaceOffset += fSpaceSpace;
    }
}

// 0x00210ac8: ZSIMPLEHTML::CenterJustify (360 bytes)
void ZSIMPLEHTML::CenterJustify(SHtmlState *pState, STempGlyph *pFirstGlyph, STempGlyph *pLastGlyph) {
    float fLeftOffset = pFirstGlyph->vPos[0] - float(pState->Indent(0) + pState->iColumnLeft);
    float fWidth = pLastGlyph->vPos[0] + pLastGlyph->pGlyph->vSize[0] - pFirstGlyph->vPos[0];
    uint32 lWidth = pState->Width(0);
    float fOffset = float(lWidth - pState->Indent(0)) - fWidth - fLeftOffset;
    if (IsPunctuation(pLastGlyph->pGlyph->uChar)) {
        fOffset += pLastGlyph->pGlyph->vSize[0] * 0.4f;
    }
    fOffset *= 0.5f;
    for (STempGlyph *pGlyph = pFirstGlyph; pGlyph <= pLastGlyph; pGlyph++) {
        pGlyph->vPos[0] += fOffset;
    }
}

// 0x00210c30: ZSIMPLEHTML::RightJustify (264 bytes)
void ZSIMPLEHTML::RightJustify(SHtmlState *pState, STempGlyph *pFirstGlyph, STempGlyph *pLastGlyph) {
    float fWidth = pLastGlyph->vPos[0] + pLastGlyph->pGlyph->vSize[0] - pFirstGlyph->vPos[0];
    uint32 lWidth = pState->Width(0);
    float fOffset = float(lWidth - pState->Indent(0)) - fWidth;
    if (IsPunctuation(pLastGlyph->pGlyph->uChar)) {
        fOffset += pLastGlyph->pGlyph->vSize[0] * 0.4f;
    }
    for (STempGlyph *pGlyph = pFirstGlyph; pGlyph <= pLastGlyph; pGlyph++) {
        pGlyph->vPos[0] += fOffset;
    }
}

// 0x00210d38: ZSIMPLEHTML::Error (40 bytes)
void ZSIMPLEHTML::Error(const char *szFormat, ...) const {
    ZDebugBreak();
}

// 0x00210d60: __static_initialization_and_destruction_0 (340 bytes)

// 0x00210eb4: __tcf_1 (28 bytes)

// 0x00210ed0: global constructors keyed to ZSIMPLEHTML::m_Id (28 bytes)

// 0x00210eec: global destructors keyed to ZSIMPLEHTML::m_Id (28 bytes)

// 0x0044d2a8: ZSIMPLEHTML::GetProperties (12 bytes)
const ZPropertyInfo &ZSIMPLEHTML::GetProperties() const {
    return Info;
}

// 0x0044d2b4: ZSIMPLEHTML::GetObjectId (12 bytes)
TypeID ZSIMPLEHTML::GetObjectId() const {
    return m_Id;
}

// 0x0044d2c0: ZSIMPLEHTML::GetObjectIdAndMask (28 bytes)
void ZSIMPLEHTML::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x0044d2dc: ZSIMPLEHTML::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZSIMPLEHTML::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x0044d2e8: ZGeomValidator<ZSIMPLEHTML>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZSIMPLEHTML>::SetTypeIDAndMask(TypeID, TypeID);

// 0x0044d2fc: ZFactoryProducer<ZSIMPLEHTML>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZSIMPLEHTML>::Create(ZGEOMCLASSINFO &);

// 0x0044d344: znew_placement<ZSIMPLEHTML, char const*, ZBaseGeom*> (48 bytes)
template ZSIMPLEHTML *znew_placement<ZSIMPLEHTML, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

