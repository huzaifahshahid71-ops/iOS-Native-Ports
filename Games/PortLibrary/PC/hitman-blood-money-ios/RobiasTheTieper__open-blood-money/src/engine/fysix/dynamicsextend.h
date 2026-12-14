#ifndef OPENBLOOD_INCLUDE_ENGINE_FYSIX_DYNAMICSEXTEND_H
#define OPENBLOOD_INCLUDE_ENGINE_FYSIX_DYNAMICSEXTEND_H

#include "openblood/engine_types.h"
#include "engine/fysix/constraintsystem.h"
#include "engine/serializerlib/ext_zmsg.h"

class ZGEOM;
struct REFTAB;

namespace Fysix {
struct PP_;
}

struct SGenericMapper {
    virtual ~SGenericMapper() {}
};

struct SBodyProperty {
    SBodyProperty()
        : active(false), visible(false), syncFrame(0.0f), sleepFrame(0) {}

    bool active;        // 0x00
    bool visible;       // 0x01
    float syncFrame;    // 0x04
    uint16 sleepFrame;  // 0x08
};

typedef char check_sbodyproperty_size[(sizeof(SBodyProperty) == 0xc) ? 1 : -1];

struct SBodyLoadSave {
    Fysix::SLoadSave info;  // 0x00
    bool active;            // 0x1c
};

class ZDynamicsExtend {
public:
    ZDynamicsExtend();
    virtual ~ZDynamicsExtend();
    virtual bool Create(const Fysix::PP_ *pp, const SGenericMapper *mpr, uint16 mappings);
    virtual bool Init(uint16 body, const ZGEOM *geom);
    virtual bool Move(uint16 body, ZGEOM *geom, const float &dt);
    virtual bool Update(uint16 wBody, ZGEOM *pGeom) const = 0;
    bool Visible(uint16 wBody) const { return m_pProps[wBody].visible; }
    void SetActive(uint16 wBody, bool bActive) { m_pProps[wBody].active = bActive; }
    bool IsActive(uint16 wBody) const { return m_pProps[wBody].active; }
    void SetVisible(uint16 wBody, bool bVisible) { m_pProps[wBody].visible = bVisible; }
    void WakeUp(uint16 body);
    void SetSleepEnergy(const float &fEnergy) { m_fSleepEnergy = fEnergy; }
    bool Stabilize(uint16 body, uint16 iterations);
    void Save(uint16 body, SBodyLoadSave &info) const;
    void Load(uint16 body, const SBodyLoadSave &info);

protected:
    virtual bool CreateMapper(const SGenericMapper *pMapper, uint16 wMappings) = 0;
    virtual void DestroyMapper() = 0;
    virtual const REFTAB *GetCollisionFaces(uint16 wBody, ZGEOM *pGeom) = 0;
    virtual bool Collision(uint16 wBody, ZGEOM *pGeom) = 0;
    virtual bool Fracture(uint16 wBody, ZGEOM *pGeom) = 0;

    SGenericMapper *m_pMapper;             // 0x04
    SBodyProperty *m_pProps;               // 0x08
    uint16 m_wMappings;                    // 0x0c
    Fysix::ZConstraintSystem m_kConSys;    // 0x10
    float m_fSleepEnergy;                  // 0x54

    static ZMessageResolver m_msgCollision;
    static ZMessageResolver m_msgFracture;

    static const uint16 m_wMaxFrames = 10;
    static const float m_fSyncPhysics = 1.0f / 60.0f;
    static const float m_fMaxSteps = 0.084999986f;
};

typedef char check_zdynamicsextend_size[(sizeof(void *) != 4 || (sizeof(ZDynamicsExtend) == 0x58)) ? 1 : -1];

#endif
