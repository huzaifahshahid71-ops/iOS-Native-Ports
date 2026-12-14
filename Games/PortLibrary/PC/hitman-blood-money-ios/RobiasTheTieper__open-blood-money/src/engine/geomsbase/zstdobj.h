#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZSTDOBJ_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZSTDOBJ_H

#include "engine/geomsbase/zgeom.h"

// Category of bound tree a scene object participates in. The enum is shared
// engine state; its original common header is not recoverable, so it is
// declared here for the object that overrides the query.
#include "openblood/eglobaltreetype.h"

// SetInvisible and GetInvisible are private and have no storage behind them;
// standard scene objects accept or ignore the request without saving state,
// so GetInvisible leaves the caller's result untouched.
struct ZSTDOBJSetInvisibleSignatureProbe;
struct ZSTDOBJGetInvisibleSignatureProbe;

#include "engine/geomsbase/zgeomvalidator.h"

inline void FillV3(V3 v, float value) {
    v[0] = v[1] = v[2] = value;
}

class ZSTDOBJ : public ZGEOM {
    friend struct cProperties;
    friend struct ZSTDOBJSetInvisibleSignatureProbe;
    friend struct ZSTDOBJGetInvisibleSignatureProbe;
public:
    ZSTDOBJ(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZSTDOBJ();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void Select(bool OnOff);
    virtual void DispBound(bool OnOff);
    virtual bool RequestCustomDraw();
    virtual bool ChkLineColi(COLI *pColi, bool bWantInvisible);
    virtual bool CheckPointInside(const float *p0, float fDotDist) const;
    virtual bool CheckBoxInside(const float *m0, const float *p0, const float *s0);
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZPropertyInfo Info;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    void ClassInit();
    eGlobalTreeType GetBoundTreeType();
    void CalcCenSize();

private:
    void SetInvisible(const bool &invisible);
    void GetInvisible(bool &invisible);
};

// The pinned EE toolchain ships no <stddef.h>, so member offsets are checked
// with the standard null-object address idiom in compile-time array bounds.
#define OPENBLOOD_MEMBER_OFFSET(type, member) ((unsigned int)&(((type *)0)->member))
typedef char check_zstdobj_size[(sizeof(void *) != 4 || (sizeof(ZSTDOBJ) == 0x10)) ? 1 : -1];
struct ZSTDOBJAlignmentProbe {
    unsigned char leading_byte;
    ZSTDOBJ value;
};
#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zstdobj_alignment[(OPENBLOOD_MEMBER_OFFSET(ZSTDOBJAlignmentProbe, value) == 4) ? 1 : -1];
#endif
#undef OPENBLOOD_MEMBER_OFFSET

// SetInvisible is private in the recovered class, so its signature check runs
// in a befriended probe. The operand is unevaluated and emits no data or code.
struct ZSTDOBJSetInvisibleSignatureProbe {
};

// GetInvisible is private too. Its mangled symbol is the non-const form taking
// a bool reference; as with SetInvisible and GetBoundTreeType, the const this
// in the debug export is not part of the mangled symbol.
struct ZSTDOBJGetInvisibleSignatureProbe {
};

#endif
