#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZPARTICLEBOX_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZPARTICLEBOX_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zcubegrid.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"

namespace RTP { struct ZPropertyInfo; }
class ZGEOMCLASSINFO;
struct ZParticleSubBox;

struct ZParticleSubBox {
    V3 m_vCenter;                       // 0x00
    float m_fRadius;                    // 0x0c
    int16 m_vCorners[24];               // 0x10
};

struct SSpriteBox {
    V3 vCornerBot0;                     // 0x00
    V3 vCornerBot1;                     // 0x0c
    V3 vCornerTop0;                     // 0x18
    V3 vCornerTop1;                     // 0x24
    V3 vDirectionBot0;                  // 0x30
    V3 vDirectionBot1;                  // 0x3c
    V3 vDirectionTop0;                  // 0x48
    V3 vDirectionTop1;                  // 0x54
    uint32 lMask;                       // 0x60
    uint32 Pad[3];                      // 0x64
};

struct ZParticle {
    V3 m_vSpeed;                        // 0x00
    uint32 m_lHistory;                  // 0x0c
};

struct SSpriteArrayElementBox {
    float p[3];                         // 0x00
    float fScale;                       // 0x0c
    float fULeft;                       // 0x10
    float fURight;                      // 0x14
    uint32 lMask1;                      // 0x18
    uint32 lMask2;                      // 0x1c
};

struct SSpriteArrayElementBoxDirection : SSpriteArrayElementBox {
    float vDirection[3];                // 0x20
    float lUnused;                      // 0x2c
};

struct SSpriteClipPlanes {
    uint32 lNrClipPlanes;               // 0x00
    float ClipPlanes[24];               // 0x04
};

struct SSpriteArrayBox : SSpriteArray {
    float fNear;                        // 0x0c
    float fFar;                         // 0x10
    SSpriteClipPlanes *pSpriteClipPlanes; // 0x14
    uint32 lColor;                      // 0x18
    float fDirectionScale;              // 0x1c
    uint32 lNrBoxes;                    // 0x20
    SSpriteBox *pBoxes[32];             // 0x24
};

extern "C" {
void ZParticleBox_UpdateParticlePositions(SSpriteArrayElementBox *pSprites, ZParticle *pParticles,
    uint32 lNrParticles, float fFramesPassed);
void ZParticleBox_UpdateParticlePositionsDirScale(SSpriteArrayElementBoxDirection *pSprites, ZParticle *pParticles,
    uint32 lNrParticles, float fFramesPassed, float fDirectionScale);
}

typedef char check_zparticlesubbox_size[(sizeof(ZParticleSubBox) == 0x40) ? 1 : -1];
typedef char check_ssspritebox_size[(sizeof(SSpriteBox) == 0x70) ? 1 : -1];
typedef char check_ssspritearrayelementbox_size[(sizeof(SSpriteArrayElementBox) == 0x20) ? 1 : -1];
typedef char check_ssspritearrayelementboxdirection_size[(sizeof(SSpriteArrayElementBoxDirection) == 0x30) ? 1 : -1];
typedef char check_ssspriteclipplanes_size[(sizeof(SSpriteClipPlanes) == 0x64) ? 1 : -1];
typedef char check_ssspritearraybox_size[(sizeof(void *) != 4 || (sizeof(SSpriteArrayBox) == 0xa4)) ? 1 : -1];
typedef char check_zparticle_size[(sizeof(ZParticle) == 0x10) ? 1 : -1];

class ZParticleBox : public ZSTDOBJ {
public:
    ZParticleBox(const char *pName = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZParticleBox();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void CalcCenSize();
    virtual bool WantDrawBufferControl();
    virtual void DrawUpdate();
    virtual bool DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace);
    virtual void ClassInit();
    virtual void CopyData(const ZGEOM *);
    virtual bool HasDrawUpdate();
    void Update();
    void UpdateParticlePositions(float fFramesPassed);
    SSpriteArrayBox *GetUnusedSpriteArrayBox();
    float GetRandom();
    enum EHistorySide {
        HISTORY_POSITIVE_X = 0,
        HISTORY_NEGATIVE_X = 1,
        HISTORY_POSITIVE_Y = 2,
        HISTORY_NEGATIVE_Y = 3,
        HISTORY_POSITIVE_Z = 4,
        HISTORY_NEGATIVE_Z = 5
    };
    uint32 CalcHistoryMask(uint32 lHistory) const;
    void CalcSpawnSpeed(float *vSpeed);
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;
    float m_fDirectionScale;            // 0x10
    uint32 m_lDrawCount;                // 0x14
    uint32 m_lRemFrameCount;            // 0x18
    uint32 m_lRemUpdateFrameCount;      // 0x1c
    V3 m_vSize;                         // 0x20
    uint32 m_lNrParticles;              // 0x2c
    float m_fParticleSize;              // 0x30
    float m_fParticleDepth;             // 0x34
    uint32 m_lParticlePrim;             // 0x38
    V3 m_vSpawnMul;                     // 0x3c
    V3 m_vSpawnAdd;                     // 0x48
    SSpriteBox m_Box;                   // 0x54
    SSpriteArrayElement *m_pSprites;    // 0xc4
    ZParticle *m_pParticles;            // 0xc8
    SSpriteArrayBox m_SpriteArrayBox[4]; // 0xcc
};

typedef char check_zparticlebox_size[(sizeof(void *) != 4 || (sizeof(ZParticleBox) == 0x35c)) ? 1 : -1];

class ZCubeGridParticles : public ZCubeGrid {
public:
    ZCubeGridParticles(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZCubeGridParticles();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual bool WantDrawBufferControl();
    virtual bool DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZCameraSpace *pCameraSpace);
    virtual void ClassInit();
    virtual bool HasDrawUpdate();
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;
    uint32 m_lColorAlpha;               // 0x3c
    uint32 m_lColor;                    // 0x40
    REF m_rParticleBox;                 // 0x44
    SSpriteBox *m_pSpriteBoxes;         // 0x48
    ZParticleSubBox *m_pActiveBoxes;    // 0x4c
    uint32 m_lNrActiveBoxes;            // 0x50
    SSpriteClipPlanes m_SpriteClipPlanes; // 0x54

protected:
    ZSubBox *GetSubBoxFromOffset(uint32 lSubBoxIndex, int32 x, int32 y, int32 z);
    uint32 CalcSubBoxHistoryMask(ZSubBox *pSubBox);
    void CreateSpriteArraysFromBoxes();
};

typedef char check_zcubegridparticles_size[(sizeof(void *) != 4 || (sizeof(ZCubeGridParticles) == 0xb8)) ? 1 : -1];

#endif
