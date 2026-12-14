#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_INTERFACE_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_INTERFACE_H

#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zlist.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/zrtstring.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/zwindows/winevents.h"

class ISerializerStream;
struct SSpriteArray;
struct SSpriteArrayElementUV;
class ZWINDOWS;
class ZFONT;
class ZCAMERA;

enum EWinAlignFlag {
    ALIGNFLAG_LEFT = 0x01,
    ALIGNFLAG_RIGHT = 0x02,
    ALIGNFLAG_CENTER = 0x04,
    ALIGNFLAG_HORIZONTAL = 0x0f,
    ALIGNFLAG_TOP = 0x10,
    ALIGNFLAG_BOTTOM = 0x20,
    ALIGNFLAG_MIDDLE = 0x40,
    ALIGNFLAG_VERTICAL = 0xf0,
    ALIGNFLAG_BORDER = 0x100
};

// Result of the window-system mouse collision query: the geometry the mouse is
// over, its screen position and the camera the query was resolved against.
struct SMouseColi {
    REF rGeom;
    V3 vColi;
    ZCAMERA *pCamera;
};

struct ZWINOBJLayoutProbe;

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"

class ZWINOBJ : public ZSTDOBJ {
    friend struct cProperties;
    friend struct ZWINOBJLayoutProbe;

public:
    uint32 m_dwFaceColor;                  // 0x10
    uint32 m_dwDrawMode;                   // 0x14
    V2 m_v2Scale;                          // 0x18
    SSpriteArrayElementUV *m_pSprites;     // 0x20
    unsigned short m_iNumSprites;          // 0x24
    unsigned short m_iNumSpriteArrays;     // 0x26
    endian_uint32 *m_pPrims;               // 0x28
    SSpriteArray *m_pSpriteArrays;         // 0x2c
    V2 m_vAlignmentOffset;                 // 0x30
    V3 m_vLastCamPos;                      // 0x38
    M33 m_mCache;                          // 0x44
    V3 m_vCache;                           // 0x68
    V3 m_vCacheScale;                      // 0x74
    unsigned char m_dwAlignment;           // 0x80
    unsigned char m_dwType;                // 0x81
    unsigned char m_dwAmount;              // 0x82
    unsigned char m_iPriority;             // 0x83
    bool m_bModified : 1;                  // 0x84 bit 0
    bool m_bStaticSprites : 1;             // 0x84 bit 1
    bool m_bAnimateAlpha : 1;              // 0x84 bit 2
    bool m_bScalePS2_512_448 : 1;          // 0x84 bit 3

public:
    ZWINOBJ(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZWINOBJ();
    virtual void LoadSave(ISerializerStream &stream, const bool saving);
    virtual void CalcCenSize();
    virtual void SetMat(const float *m0);
    virtual void SetPos(const float *p0);
    virtual bool DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace);
    virtual void ClassInit();
    virtual void CopyData(const ZGEOM *pSource);
    virtual uint32 CreateSpriteArray(uint32 lTextureId, uint32 lDrawMode, SPRITETYPE lSpriteType);
    virtual void FreeSpriteArray(uint32 iPrimId);
    virtual void DrawRaw(ZDrawBuffer *pDrawBuffer, const float *m, const float *p, const float *c, float r);
    virtual void Draw(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace, const float *m0, const float *p0, uint8 lPriority);
    virtual void Draw(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace, const float *m0, const float *p0);
    virtual void RecalcMaxMin();
    virtual void GetMouseColi(SMouseColi *pColi, float *p0, float *m0);
    virtual void RemoveGeometry();
    virtual void LoadSaveGeometry(ISerializerStream &stream, const bool saving);
    virtual void SetDrawMode(uint32 mode, int32 pctval);
    virtual uint32 CalcDrawMode(int32 dwDrawMode, int32 dwAmount) const;
    virtual void SetDrawing();
    virtual void SetColor(const float *v3Color);
    virtual void SetColor(uint32 lColor, bool bUseAlpha);
    virtual void SetColor(uint32 lColor);
    virtual void SetAlpha(uint8 lAlpha);
    virtual void SetScale(float *v2Scale, bool bMakeUnique);
    virtual void SetAlignment(uint8 dwAlignment);
    virtual uint8 GetAlignment() const;
    virtual void SetPos(float x, float y, float z);
    virtual void SetType(uint8 dwType);
    virtual uint32 GetDrawMode() const;
    virtual void SetPriority(uint8 iPriority);
    enum EType {
        TYPE_Normal = 0,
        TYPE_Pushed = 1,
        TYPE_Hover = 2,
        TYPE_Focused = 3,
        TYPE_Checked = 4,
        TYPE_Disabled = 5,
        TYPE_Invisible = 6,
        TYPE_Background = 7
    };

    enum { TYPEMASK_Background = 1 << TYPE_Background };

    enum EDrawMode {
        DRAWMODE_NORMAL = 0,
        DRAWMODE_ADD = 1,
        DRAWMODE_SUB = 2,
        DRAWMODE_TRANS = 3,
        DRAWMODE_MUL = 4,
        DRAWMODE_OPACITY = 5,
        DRAWMODE_HARDOPACITY = 6
    };

    enum EAlignment {
        ALIGNMENT_Top_Left = 0,
        ALIGNMENT_Top_Right = 1,
        ALIGNMENT_Top_Center = 2,
        ALIGNMENT_Bottom_Left = 3,
        ALIGNMENT_Bottom_Right = 4,
        ALIGNMENT_Bottom_Center = 5,
        ALIGNMENT_Middle_Left = 6,
        ALIGNMENT_Middle_Right = 7,
        ALIGNMENT_Middle_Center = 8,
        ALIGNMENT_Left = 9,
        ALIGNMENT_Right = 10,
        ALIGNMENT_Center = 11,
        ALIGNMENT_Top = 12,
        ALIGNMENT_Bottom = 13,
        ALIGNMENT_Middle = 14,
        ALIGNMENT_None = 15
    };

    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    bool WantDrawBufferControl();
    bool PostLoad(ISerializerStream &stream);
    void SetAnimateAlpha(bool bAnimateAlpha) { m_bAnimateAlpha = bAnimateAlpha; }
    void ClearScalePS2_512_448() { m_bScalePS2_512_448 = false; }
    uint8 GetType() const { return m_dwType; }
    uint8 GetAlpha() const { return m_dwFaceColor >> 24; }
    bool GetAnimateAlpha() const { return m_bAnimateAlpha; }
    void SetModified() { m_bModified = true; }
    void SetModified(bool bModified) { m_bModified = bModified; }
    void Hide(bool bHide);

    void SetPrim(uint32 iPrim);
    void LoadInit();
    uint32 GetTexture(uint32 iTexIdx);

private:
    void CalcPosScale(ZCameraSpace *pCameraSpace, const float *m0, const float *p0,
        V3 &vPos, V3 &vScale, M33 &mMat, ZDrawBuffer *pDrawBuffer);
    void _GetType(EType &p);
    void _GetAlignment(EAlignment &p);
    void _SetAlignment(const EAlignment &p);
    void _SetType(const EType &p);
    void _GetDrawMode(EDrawMode &p);
    void _SetDrawMode(const EDrawMode &p);
};

// Compile-time layout checks for the protected recovered fields. The null
// object address is never evaluated; it only appears in an unevaluated
// expression, following the layout checks used by the base headers.
#if defined(OPENBLOOD_TARGET_PS2)
struct ZWINOBJLayoutProbe {
    typedef char check_size[(sizeof(ZWINOBJ) == 0x88) ? 1 : -1];
    typedef char check_align[(__alignof__(ZWINOBJ) == 4) ? 1 : -1];
    typedef char check_priority_offset[((unsigned int)&((ZWINOBJ *)0)->m_iPriority == 0x83) ? 1 : -1];
};
#endif

inline bool IsWinObj(ZBaseGeom *pBase) {
    return IsGeomType<ZWINOBJ>(pBase);
}

// ZWINGROUP adds the owning window system pointer to ZGROUP's 0x4c bytes.
class ZWINGROUP : public ZGROUP {
public:
    ZWINGROUP(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual void CopyData(const ZGEOM *Source);
    virtual void SetPos(const float *p0);
    // ZWINGROUP's SetPos(const float *) hides ZWINOBJ's overloads, so the
    // three-float convenience form is redeclared here. The debug information
    // records it inlined from this header, which means it is not virtual (the
    // reference has no ZWINGROUP::SetPos(float, float, float) vtable slot).
    void SetPos(float x, float y, float z) {
        float p0[3];
        p0[0] = x;
        p0[1] = y;
        p0[2] = z;
        SetPos(p0);
    }
    virtual int32 ClassCommand(ZMSG Msg, void *pData);
    virtual ZWINDOWS *GetSystem();
    virtual bool WndMessage(ZWMEVENT *pMsg);
    virtual void GetMouseColi(SMouseColi *pColi, float *p0, float *m0);
    virtual void RecalcMaxMin();
    virtual void CalcRealCenSize(float *vCen, float *vSize) const;
    virtual void SetText(const char *pszText);
    virtual void SetAlpha(int32 iAlpha);
    virtual void SetLineSpacing(int32 iLineSpace);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void ClassInit();

private:
    ZWINDOWS *m_pSystem;                          // 0x4c
};

typedef char check_zwingroup_size[(sizeof(void *) != 4 || (sizeof(ZWINGROUP) == 0x50)) ? 1 : -1];

// ZWINOBJSPRITEHOLDER adds a REFTAB32 (0xac bytes) of free sprite arrays to ZLIST.
class ZWINOBJSPRITEHOLDER : public ZLIST {
public:
    ZWINOBJSPRITEHOLDER(const char *pName = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZWINOBJSPRITEHOLDER();
    static REFTAB *GetFreeSpriteArraysList();
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;

private:
    REFTAB32 m_rtFreeSpriteArrays;                // 0x14
};

typedef char check_zwinobjspriteholder_size[(sizeof(void *) != 4 || (sizeof(ZWINOBJSPRITEHOLDER) == 0xc0)) ? 1 : -1];

struct SGlyph;

class ZFONT : public ZWINOBJ {
public:
    ZFONT(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZFONT() {}
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual uint32 GetNumTextures() = 0;
    virtual const SGlyph *GetCharInfo(uint32 lChar) const = 0;
    virtual int32 GetMaxHeight() = 0;
    virtual bool ContainsChar(uint32 lChar) const = 0;
    virtual int32 GetKerning(uint32 lLeft, uint32 lRight) = 0;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;
};

// ZCHAROBJ starts at 0x85 in the original (m_iLineSpacing sits in the tail
// padding of the polymorphic ZWINOBJ). The partial ZWINOBJ here is a POD, so
// the derived members begin at 0x88 and every later field keeps its offset.
// m_szTextPtr and m_szStringId are ZRTString (one pointer each).
class ZCHAROBJ : public ZWINOBJ {
    friend struct cProperties;
    friend class ZGUIBase;
public:
    ZCHAROBJ(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZCHAROBJ();
    virtual void PostClassInit();
    virtual void SetColor(uint32 lColor);
    virtual void SetAlpha(uint8 lAlpha);
    virtual bool CreateGeometry();
    virtual void SetFont(ZFONT *pFont);
    virtual bool SetText(const char *pText);
    virtual bool SetText(const char *pText, uint32 dwLength);
    virtual bool SetTextId(const char *szStringTable, const char *szTextId);
    virtual void Clear();
    virtual int32 GetCharPosition(int32 lIdx);
    const char *GetText() const { return m_szTextPtr.GetString(); }
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    bool IsTexturedChar(int32 lChar) const;
    void SetLineSpacing(char LineSpacing) { m_iLineSpacing = LineSpacing; }
    void AlignFaces(int32 lWidth, int32 lNumChars, SSpriteArrayElementUV *pEnd);
    void SetSpacingAdd(int8 iSpacingAdd) { m_iSpacingAdd = iSpacingAdd; }
    void _GetFont(REF &p);
    void _SetFont(const REF &p);
    void _GetColor(float (&p)[3]);
    void _SetColor(const float (&p)[3]);

protected:
    int8 m_iLineSpacing;                          // 0x85
    uint32 m_iIconPrim;                           // 0x88
    ZRTString m_szTextPtr;                        // 0x8c
    ZRTString m_szStringId;                       // 0x90
    ZFONT *m_pFont;                               // 0x94
    int8 m_iTabSize;                              // 0x98
    int8 m_iMonoSpaceSize;                        // 0x99
    int8 m_iSpacingAdd;                           // 0x9a
};

typedef char check_zcharobj_size[(sizeof(void *) != 4 || (sizeof(ZCHAROBJ) == 0x9c)) ? 1 : -1];

#endif
