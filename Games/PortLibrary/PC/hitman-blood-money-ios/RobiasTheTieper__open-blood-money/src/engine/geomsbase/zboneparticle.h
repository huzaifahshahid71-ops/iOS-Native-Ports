#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZBONEPARTICLE_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZBONEPARTICLE_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/drawing/zprimcontrolbase.h"

namespace RTP { struct ZPropertyInfo; }
class ZGEOMCLASSINFO;
class ZRender;

// Per-sprite state of one blood particle copy.
struct BloodParticleData {
    int frames;                         // 0x00
    float value;                        // 0x04
    float ss;                           // 0x08
    V3 speed;                           // 0x0c
    V3 position;                        // 0x18
    V3 m_LastPos;                       // 0x24
};

typedef char check_bloodparticledata_size[(sizeof(BloodParticleData) == 0x30) ? 1 : -1];

class ZBoneParticle : public ZSTDOBJ {
public:
    struct Particle {
        Particle() : m_fStartTime(0), m_fFirstTime(0) {}
        TIMETYPE m_fStartTime;              // 0x00
        TIMETYPE m_fFirstTime;              // 0x04
        uint32 m_iAddParticles;             // 0x08
        uint32 m_iBoneId;                   // 0x0c
        REF m_rOwner;                       // 0x10
        BloodParticleData *m_pData;         // 0x14
        SSpriteArray m_pSprites;            // 0x18
    };

    ZBoneParticle(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZBoneParticle();
    virtual void CorrectOwnerDrawMatrix(float *m0, float *p0, ZBaseGeom *pOwnerBaseGeom, uint32 lBoneId);
    virtual bool WantDrawBufferControl();
    virtual bool DrawBufferViewUpdate(ZDrawBuffer *pDrawBuffer, ZBaseGeom *pOwnerBaseGeom, uint32 lBoneId);
    virtual void ClassInit();
    virtual void RenderParticleGroup(uint32, ZBaseGeom *, ZRender *, ZCAMERA *, const float *, const float *) = 0;
    int FindParticles(ZBaseGeom *pOwner, uint32 BoneId);
    uint32 m_Prim;                      // 0x10
    uint32 m_iNumParticles;             // 0x14
    Particle **m_pParticles;            // 0x18
};

typedef char check_particle_size[(sizeof(void *) != 4 || (sizeof(ZBoneParticle::Particle) == 0x24)) ? 1 : -1];
typedef char check_zboneparticle_size[(sizeof(void *) != 4 || (sizeof(ZBoneParticle) == 0x1c)) ? 1 : -1];

class ZBloodSpray : public ZBoneParticle {
public:
    ZBloodSpray(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZBloodSpray();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &, TypeID &) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void ClassInit();
    virtual void RenderParticleGroup(uint32 ID, ZBaseGeom *pOwner, ZRender *pDrawBuffer, ZCAMERA *pCamera, const float *m0, const float *p0);
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;
    TIMETYPE m_fAccumTime;              // 0x1c
    Particle *m_pBloodSprayers[4];      // 0x20
    Particle m_bloodSprayers[4];        // 0x30
    V3 m_directionVectors[4][2];        // 0xc0
    SSpriteArrayElement SpriteElements[4][12]; // 0x120
    BloodParticleData data[4][12];      // 0x5a0
    float BoneVolume[4];                // 0xea0
    bool m_bNoMoreBlood[4];             // 0xeb0
};

typedef char check_zbloodspray_size[(sizeof(void *) != 4 || (sizeof(ZBloodSpray) == 0xeb4)) ? 1 : -1];

class ZMotionBlur : public ZSTDOBJ {
public:
    enum { MAX_OBJECTS = 16,
        MAX_BLUR_STEPS = 16 };

    ZMotionBlur(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZMotionBlur();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &, TypeID &) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void ClassInit();
    virtual void Draw(ZRender *pDrawBuffer, ZCAMERA *pCamera, const float *m0, const float *p0);
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;
    struct Data {
        Data() : fFrameTime(0) {}
        ZBaseGeom *pOwner;              // 0x00
        uint32 BoneId;                  // 0x04
        int m_NrActive;                 // 0x08
        V3 pos;                         // 0x0c
        M33 mat;                        // 0x18
        TIMETYPE fFrameTime;            // 0x3c
        bool m_bFirstTime;              // 0x40
    };

    TIMETYPE m_fAccumTime;              // 0x10
    Data *m_pObjectQueue[MAX_OBJECTS];           // 0x14
    Data m_ObjectQueue[MAX_OBJECTS];             // 0x54
    uint32 m_lNrObjectsActive;          // 0x494
    uint32 m_pPrims[16];                // 0x498
    Data *GetObject(ZBaseGeom *pOwner, uint32 BoneId);
};

typedef char check_zmotionblur_size[(sizeof(void *) != 4 || (sizeof(ZMotionBlur) == 0x4d8)) ? 1 : -1];

#endif
