#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_ZSIMPLEHTML_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_ZSIMPLEHTML_H
#include "openblood/engine_types.h"

#include "engine/zwindows/interface.h"
#include "engine/zstdlib/zstackarray.h"

enum ETagType {
    Invalid = -1,
    Color = 0,
    nColor = 1,
    AutoColumn = 2,
    nAutoColumn = 3,
    Width = 4,
    nWidth = 5,
    Indent = 6,
    nIndent = 7,
    Font = 8,
    nFont = 9,
    LineSpacing = 10,
    nLineSpacing = 11,
    Kerning = 12,
    nKerning = 13,
    Justify = 14,
    nJustify = 15,
    Gutter = 16,
    nGutter = 17,
    Comment = 18,
    nComment = 19,
    Caps = 20,
    nCaps = 21,
    TabSize = 22,
    nTabSize = 23,
    BeforeLine = 24,
    nBeforeLine = 25,
    Tab = 26,
    Img = 27,
    Br = 28,
    Lt = 29,
    Gt = 30
};

struct MYSTR;
struct SGlyph;

class ZSIMPLEHTML : public ZCHAROBJ {
public:
    ZSIMPLEHTML(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZSIMPLEHTML();
    virtual bool CreateGeometry();
    bool CreateGeometryInternal();
    ETagType GetTagType(const char *szTagName) const;
    uint32 ReadWord(const char *szStart, MYSTR *pDest) const;
    bool ReadAttribute(const char *szStart, const char *szName, MYSTR *pDest) const;
    void GetFonts(REFTAB32 &rtFonts);
    void SetFonts(const REFTAB32 &rtFonts);
    void SetTextRaw(const char *szText);
    void Error(const char *szFormat, ...) const;
    enum ECapsMode {
        CM_NONE = 0,
        CM_ALL = 1,
        CM_LINE = 2,
        CM_WORD = 3,
        CM_NEXT = 4,
        CM_NEXTPOP = 5
    };

    struct STempGlyph {
        uint32 lColor;
        const SGlyph *pGlyph;
        V2 vPos;
    };

    struct STempWord {
        STempGlyph *pBegin;
        uint32 lHeight;
        bool bSoftBroken;
    };

    struct SOffLimits {
        int32 iTop;
        int32 iBottom;
        int32 iLeft;
        int32 iWidth;
        bool bFullWidth;
    };

    struct SHtmlState {
        ZSafeStackArray<16, uint32> ColorStack;
        ZSafeStackArray<16, uint32> WidthStack;
        ZSafeStackArray<16, uint32> IndentStack;
        ZSafeStackArray<16, uint32> JustifyStack;
        ZSafeStackArray<16, uint32> ColumnHeightStack;
        ZSafeStackArray<16, uint32> ColumnTopStack;
        ZSafeStackArray<16, uint32> FontStack;
        ZSafeStackArray<16, uint32> LinespaceStack;
        ZSafeStackArray<16, uint32> KerningStack;
        ZSafeStackArray<16, uint32> GutterStack;
        ZSafeStackArray<16, uint32> CapsStack;
        ZSafeStackArray<16, uint32> TabSizeStack;
        SOffLimits OffLimits;
        float vPen[2];
        uint32 iColumnLeft;
        uint32 iCurrentLine;
        int32 iBlockSkip;
        ZFONT **m_pFonts;

        SHtmlState(ZFONT **pFonts);
        void SetDefault();
        uint32 Color() const;
        uint32 Width(int32 iLineOffset) const;
        uint32 Indent(int32 iLineOffset) const;
        uint32 FontHeight() const;
        ZFONT *Font() const;
        int32 LineSpacing() const;
        int32 Kerning() const;
        uint32 ColumnHeight() const;
        uint32 ColumnTop() const;
        uint32 Gutter() const;
        uint32 Alignment() const;
        ECapsMode Caps() const;
        int32 TabSize() const;
    };

    const ZPropertyInfo &GetProperties() const;
    TypeID GetObjectId() const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;

    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;

protected:
    static ZPropertyInfo Info;
    static bool IsWhiteSpace(UTC4CHAR uChar);
    static bool IsPunctuation(UTC4CHAR uChar);
    static bool IsNonWord(UTC4CHAR uChar);
    void ParseImgTag(const char *szText, SHtmlState *pState) const;
    UTC4CHAR ParseHtmlTag(const char **szText, SHtmlState *pState) const;
    void AlignFaces(int32 lWidth, int32 lNumChars, STempGlyph *pEnd, uint32 iAlignment);
    void CenterJustify(SHtmlState *pState, STempGlyph *pFirstGlyph, STempGlyph *pLastGlyph);
    void FillJustify(ZSafeStackArray<128, STempWord> *pWords, SHtmlState *pState, uint32 lLineLength, STempGlyph *pFirstGlyph);
    void RightJustify(SHtmlState *pState, STempGlyph *pFirstGlyph, STempGlyph *pLastGlyph);

private:
    ZFONT *m_aFonts[6];
    uint32 m_iNumFonts;
    char *m_szError;
};

typedef char check_zsimplehtml_size[(sizeof(void *) != 4 || (sizeof(ZSIMPLEHTML) == 0xbc)) ? 1 : -1];
typedef char check_zsimplehtml_state_size[(sizeof(void *) != 4 || (sizeof(ZSIMPLEHTML::SHtmlState) == 0x35c)) ? 1 : -1];

#endif
