#ifndef OPENBLOOD_INCLUDE_ENGINE_FYSIX_PHYSICSBASEDANIMATED_H
#define OPENBLOOD_INCLUDE_ENGINE_FYSIX_PHYSICSBASEDANIMATED_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/audio/sounddefowner.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "engine/zstdlib/zmath.h"

class ZLNKOBJ;
class ISerializerStream;
struct SHitInfo;
struct SBodyFracture;

enum EPhysicsBasedAnimatedStatus {
    PBA_Activated = 0x01,
    PBA_Awake = 0x02,
    PBA_HeroCollision = 0x04,
    PBA_ProjectileHit = 0x08,
    PBA_SoundEffects = 0x10,
    PBA_System = 0x80
};

class ZBoneExtend;

// Payload of the Grab and Release messages.
struct SBodyGMR {
    SBodyGMR() : radius(0.0f), grabbing(false), par(0), strained(0.0f) {
        vreset(dir);
        vreset(target);
    }

    V3 dir;          // 0x00
    V3 target;       // 0x0c
    float radius;    // 0x18
    bool grabbing;   // 0x1c
    uint16 par;      // 0x1e
    float strained;  // 0x20
};

// A looping stretch sound with the strain the body had when it started.
struct SStretchSound {
    SStretchSound() : fLastStrain(0.0f), rStrainSnd(0) {}

    float fLastStrain;   // 0x00
    SREF rStrainSnd;     // 0x04
};

class ZPhysicsBasedAnimated : public CBaseEvent<ZLNKOBJ> {
    friend struct cProperties;
public:
    // One sound per deforming link of the bone chain.
    struct SSoundEffects {
        struct SDeformSound {
            SDeformSound(uint16 links, uint16 maxsnd);

            uint16 nLinks;          // 0x00
            uint16 nMaxDeformSnd;   // 0x02
            bool *pIsDeformed;      // 0x04
            SREF *pDeformSnd;       // 0x08
        };

        enum ESoundEffect {
            SOUNDEFFECT_Deform = 0x01,
            SOUNDEFFECT_Stretch = 0x02,
            SOUNDEFFECT_Collision = 0x04
        };

        uint8 Status;             // 0x00
        SStretchSound *pStretch;  // 0x04
        SDeformSound *pDeform;    // 0x08
    };

    enum ESoundType {
        eDeform = 0,
        eStretch = 1,
        eFracture = 2,
        eSwing = 3
    };

    ZPhysicsBasedAnimated();
    void GetHeroCollision(bool &bHeroCollision);
    void GetProjectileHit(bool &bProjectileHit);
    void GetAwake(bool &bAwake);
    virtual ~ZPhysicsBasedAnimated();
    void LoadSave(ISerializerStream &stream, const bool isSaving);
    void Init();
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void End();
    const ZPropertyInfo &GetProperties() const;
    void CopyData(ZEventBase *pSource);

    ZBoneExtend *BoneExtend(uint32 &body) const;
    bool HasSystem() const { return m_Status >> 7; }
    bool Activated() const { return HasSystem() && (m_Status & PBA_Activated); }
    bool Linkage(const ZPhysicsBasedAnimated *target, int16 boneLink);

    static ZPropertyInfo Info;
    static const char *NAME;

private:
    void SetAwake(const bool &bDefaultAwake);
    void SetProjectileHit(const bool &bProjectileHit);
    void SetHeroCollision(const bool &bHeroCollision);

    bool ProjectileHit(const SHitInfo &data);
    bool Fracture(const SBodyFracture &data);
    bool Grab(SBodyGMR &data);
    bool Release(SBodyGMR &data);
    bool Release();
    void SoundEffects();
    SREF PlaySound(int32 Sound, uint32 BoneNr, bool isIndex);
    void Collision();

    V3 m_LastPos;                  // 0x30
    int16 m_nBoneAttach;           // 0x3c
    unsigned char unknown_03e[2];
    SSoundEffects *m_pSoundEffects; // 0x40
    uint8 m_Status;                // 0x44 EPhysicsBasedAnimatedStatus bits
    unsigned char unknown_045[3];
    ZSDOwner m_SoundDef;           // 0x48
    uint16 m_wSystem;              // 0x58
    uint16 m_wBody;                // 0x5a

public:
    static ZMessageResolver m_msgProjectileHit;
    static ZMessageResolver m_msgFracture;
    static ZMessageResolver m_msgCollision;
    static ZMessageResolver m_msgGrab;
    static ZMessageResolver m_msgRelease;
    static ZMessageResolver m_msgActivate;
    static ZMessageResolver m_msgDeactivate;
};

typedef char check_zphysicsbasedanimated_size[(sizeof(void *) != 4 || (sizeof(ZPhysicsBasedAnimated) == 0x5c)) ? 1 : -1];
typedef char check_sdeformsound_size[(sizeof(void *) != 4 || (sizeof(ZPhysicsBasedAnimated::SSoundEffects::SDeformSound) == 0xc)) ? 1 : -1];
typedef char check_ssoundeffects_size[(sizeof(void *) != 4 || (sizeof(ZPhysicsBasedAnimated::SSoundEffects) == 0xc)) ? 1 : -1];

#endif
