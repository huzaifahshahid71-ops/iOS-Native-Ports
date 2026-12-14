#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZPICOBJ_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZPICOBJ_H

#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"

namespace RTP { struct ZPropertyInfo; }
class ZGEOMCLASSINFO;

#include "engine/zstdlib/reftab.h"

class ZPICOBJ : public ZSTDOBJ {
public:
    ZPICOBJ(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZPICOBJ();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &, TypeID &) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual int32 ReadPixel(const float *, int32 *);
    virtual int32 ReadGlobalPixel(const float *, int32 *);
    virtual void SetDrawScale(const float *);
    virtual uint32 InterpolateColor32(uint32, uint32, float);
    virtual int32 GetSysMemPixInterpolated(const float *p0, int32 lTextureNr, int32 *pColors);
    virtual void ReadIndex4(unsigned char *pPic, int32 lx, int32 ly, int32 sx, unsigned char *pIndex1, unsigned char *pIndex2, unsigned char *pIndex3, unsigned char *pIndex4);
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;
    static int Default_PicSize[2];
    static int Default_PicSplits[2];
    static float Default_OverrideSize[2];

    V3 m_vScale;                        // 0x10
    float m_fOverrideSize[2];           // 0x1c
    bool m_bKeepInRam;                  // 0x24
    bool m_bCreateTexture;              // 0x25
    bool m_bNibbleEnabled;              // 0x26
    int32 m_lNrColors;                  // 0x28
    REFTAB *m_prtMemPic;                // 0x2c
};

typedef char check_zpicobj_size[(sizeof(void *) != 4 || (sizeof(ZPICOBJ) == 0x30)) ? 1 : -1];

#endif
