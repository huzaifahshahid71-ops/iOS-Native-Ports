#ifndef OPENBLOOD_INCLUDE_ENGINE_FYSIX_BONEEXTEND_H
#define OPENBLOOD_INCLUDE_ENGINE_FYSIX_BONEEXTEND_H

#include "openblood/engine_types.h"
#include "engine/fysix/dynamicsextend.h"
#include "engine/fysix/particle.h"
#include "engine/fysix/fysix_geometry.h"

class ZBone;
class ZLNKOBJ;

struct SLinkDeformation {
    float deformation; // 0x00
    uint16 bone;       // 0x04
};

struct SBoneMapper : SGenericMapper {
    SBoneMapper() : bone(0), id(0), parent(0), count(0), children(0) {}
    virtual ~SBoneMapper();
    uint16 bone;        // 0x04
    uint16 id;          // 0x06
    uint16 parent;      // 0x08
    uint16 count;       // 0x0a
    uint16 *children;   // 0x0c
};

typedef char check_sbonemapper_size[(sizeof(void *) != 4 || (sizeof(SBoneMapper) == 0x10)) ? 1 : -1];

struct SRegions {
    SRegions() : changed(false), enabled(true) {
        vzero(center);
        vzero(size);
    }
    V3 center;      // 0x00
    V3 size;        // 0x0c
    bool changed;   // 0x18
    bool enabled;   // 0x19
};

struct SBoneCollision {
    SBoneCollision(uint16 bodies) : regions(bodies ? new SRegions[bodies] : 0), coliBox(0), last(-1) {}
    SRegions *regions;      // 0x00
    ZFastBoxColi *coliBox;  // 0x04
    uint16 last;            // 0x08
};

// Payload of ZDynamicsExtend::m_msgCollision. The debug record declares it
// without members (size 1; SBodyResult places frac_data at 0x0c after it).
struct SBodyCollision {};

// Payload of ZDynamicsExtend::m_msgFracture.
struct SBodyFracture {
    REF frac_obj;   // 0x00
    uint16 frac_bone; // 0x04
    V3 frac_vel;    // 0x08
};

class ZBoneExtend : public ZDynamicsExtend {
public:
    ZBoneExtend();
    virtual ~ZBoneExtend();
    virtual bool Create(const Fysix::PP_ *pp, const SGenericMapper *mpr, uint16 mappings);
    virtual bool Update(uint16 body, ZGEOM *geom) const;
    void RemoveCollisionRegion(uint16 body);
    uint16 GetLinks() const;
    bool Release(uint16 body, const float (&target)[3], const float &radius);
    bool Release(uint16 body, uint16 par);
    uint16 FindBone(uint16 par) const;
    uint16 FindPar(uint16 bone) const;
    void SetCollisionRegion(uint16 body, const float (&center)[3], const float (&size)[3]);
    bool LinkDeformations(uint16 body, SLinkDeformation *deformations) const;
    bool ObstacleCollision(uint16 body, const ZGEOM *obstacle, const float (&radii)[3]);
    bool Hit(uint16 body, const float (&cp)[3], const float (&force)[3]);
    bool Push(uint16 body, const float (&force)[3]);
    bool Grab(uint16 body, uint16 &grabpar, const float (&target)[3], const float &radius);
    bool Grab(uint16 body, const float (&target)[3], uint16 grabpar);
    bool Linkage(uint16 body, uint16 bone, const ZBoneExtend *target, uint16 tbody, uint16 tbone);
    bool ReleaseSystem(uint16 body);
    float Strain(uint16 body, uint16 *strainBone) const;
    uint16 FindNearestParticle(uint16 body, const float (&p)[3], const float &r) const;
    bool UpdateBones(uint16 body, const ZLNKOBJ *linkObj, ZBone *bones) const;
    bool FindCollisionRegion(uint16 body);

protected:
    virtual bool CreateMapper(const SGenericMapper *mpr, uint16 mappings);
    virtual void DestroyMapper();
    virtual const REFTAB *GetCollisionFaces(uint16 body, ZGEOM *geom);
    virtual bool Collision(uint16 body, ZGEOM *geom);
    virtual bool Fracture(uint16 body, ZGEOM *geom);

private:
    SBoneCollision *m_pCollision;  // 0x58
};

typedef char check_zboneextend_size[(sizeof(void *) != 4 || (sizeof(ZBoneExtend) == 0x5c)) ? 1 : -1];

#endif
