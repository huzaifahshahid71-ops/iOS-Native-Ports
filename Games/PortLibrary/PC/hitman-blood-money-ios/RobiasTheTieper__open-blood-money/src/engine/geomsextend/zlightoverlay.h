#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZLIGHTOVERLAY_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSEXTEND_ZLIGHTOVERLAY_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/zstdlib/zrtstring.h"

class ZGEOMCLASSINFO;
class ZDrawBuffer;
class ZCameraSpace;
struct ZBaseGeom;

#include "engine/drawing/zprimcontrolbase.h"

class ZLightOverlay : public ZSTDOBJ {
    friend struct cProperties;
public:
    struct ZFlare {
        uint32 m_lSprite;
        float m_fDepth;
        float m_fSize;
    };

    struct ZSetup {
        uint32 m_lFeedBackSprite;
        ZFlare m_Flares[6];
    };
    ZLightOverlay(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZLightOverlay();
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    bool WantDrawBufferControl();
    bool DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace);
    void CalcCenSize();
    void CopyData(const ZGEOM *pSource);
    void ClassInit();
    void InitSprites();
    void InitFeedBackSprite();
    uint32 CalcTrans(ZCameraSpace *pCameraSpace, const float *p0) const;
    uint32 Update(ZCameraSpace *pCameraSpace, const float *p0, uint32 lTrans, const float *vProj);
    SSpriteArray *InitFlare(ZFlare *pFlare);
private:
    ZSetup m_Setup;    // 0x10
    SSpriteArray *m_pSpriteArrayFlares[6]; // 0x5c
    SSpriteArray *m_pSpriteArray;  // 0x74
    float m_fFallOff;   // 0x78
    float m_fFlare0Depth;   // 0x7c
    float m_fFlare0Size;   // 0x80
    float m_fFlare1Depth;   // 0x84
    float m_fFlare1Size;   // 0x88
    float m_fFlare2Depth;   // 0x8c
    float m_fFlare2Size;   // 0x90
    float m_fFlare3Depth;   // 0x94
    float m_fFlare3Size;   // 0x98
    float m_fFlare4Depth;   // 0x9c
    float m_fFlare4Size;   // 0xa0
    float m_fFlare5Depth;   // 0xa4
    float m_fFlare5Size;   // 0xa8
    float m_fHotSpot;   // 0xac
    float m_fRadius;   // 0xb0
    int32 m_lNrCheckLines;   // 0xb4
    int32 m_pFlareInstances[21];  // 0xb8
    ZRTString m_FeedBack;   // 0x10c
    ZRTString m_Flare0;   // 0x110
    ZRTString m_Flare1;   // 0x114
    ZRTString m_Flare2;   // 0x118
    ZRTString m_Flare3;   // 0x11c
    ZRTString m_Flare4;   // 0x120
    ZRTString m_Flare5;   // 0x124
};

typedef char check_zlightoverlay_size[(sizeof(void *) != 4 || (sizeof(ZLightOverlay) == 0x128)) ? 1 : -1];

#endif
