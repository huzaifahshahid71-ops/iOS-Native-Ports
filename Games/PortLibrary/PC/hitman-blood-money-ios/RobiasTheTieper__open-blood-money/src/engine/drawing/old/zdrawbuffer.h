#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD_ZDRAWBUFFER_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD_ZDRAWBUFFER_H

class ZRender;
#include "openblood/engine_types.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/zstdlib/zcameraspace.h"
class ZCAMERA;
class ZOldViewBase;
struct ZRoomViewEntry;
struct ZGeomViewEntry;
struct ZPrimInstViewEntry;
struct ZMatrix;

enum {
    BONE_DIRECT_LIGHT_COUNT = 3,
    BONE_LIGHTS_NEED_UPDATE = -1
};

struct SBoneDirectionalLight {
    V3 vDirection;
    int32 lUpdateMarker;
    V3 vColor;
    float fColorPadding;
};

struct SLightInfo {
    SBoneDirectionalLight aLights[BONE_DIRECT_LIGHT_COUNT];
    float vAmbient[4];
};

struct SBonesArray : SDrawArray {
    struct SInstance {
        ZMatrix ObjectToWorldMatrix;    // 0x00
        const float *pBones;            // 0x30
        const SLightInfo *pLightInfo;   // 0x34
        uint32 Pad[2];                  // 0x38
    };
    uint32 lNumInstances;   // 0x0
    SInstance *pInstances;  // 0x4
};

typedef char check_slightinfo_size[(sizeof(SLightInfo) == 0x70) ? 1 : -1];
typedef char check_sinstance_size[(sizeof(void *) != 4 || (sizeof(SBonesArray::SInstance) == 0x40)) ? 1 : -1];
typedef char check_sbonesarray_size[(sizeof(void *) != 4 || (sizeof(SBonesArray) == 0x8)) ? 1 : -1];

class ZDrawBuffer {
    friend class ZOldViewBase;
public:
    ZDrawBuffer();

    virtual int32 GetSizeX() const;
    virtual int32 GetSizeY() const;
    virtual float PixelAspectXY() const;
    virtual float ViewAspectXY() const;
    virtual ZRender *GetRender();
    virtual ZOldViewBase *GetViewBase() const;
    virtual void BeginCamera(const ZCAMERA *pCamera, const uint32 lFlushFlags);
    virtual void EndCamera();
    virtual ZPrimInstViewEntry *DrawBonesArray(uint32 lPrim, const SBonesArray *pBonesArray);
    virtual ZPrimInstViewEntry *DrawSpriteArray(uint32 lPrim, SSpriteArray *pSpriteArray, const float *m0, const float *p0, uint8 lPriority, bool bLocal, uint32 lDrawMask);
    virtual ZMatrix *GetObjectToRootMatrix();

protected:
    ZRoomViewEntry *m_pRoomViewEntry; // 0x4
    ZGeomViewEntry *m_pGeomViewEntry; // 0x8
    ZOldViewBase *m_pViewBase; // 0xc
    ZRender *m_pRender; // 0x10
    uint8 m_lIdListIndex; // 0x14
    uint8 m_Pad[3];
};

#endif
