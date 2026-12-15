#ifndef OPENBLOOD_INCLUDE_ENGINE_FYSIX_PLANT_H
#define OPENBLOOD_INCLUDE_ENGINE_FYSIX_PLANT_H
#include "openblood/engine_types.h"

#include "engine/fysix/cloth.h"
#include "engine/serializerlib/ext_zmsg.h"

struct PlantTensionConstraint {
    uint16 m_ix1;  // 0x00
    uint16 m_ix2;  // 0x02
    uint16 m_ix3;  // 0x04
    float m_c1;    // 0x08
    float m_c2;    // 0x0c
};

typedef char check_planttensionconstraint_size[(sizeof(PlantTensionConstraint) == 0x10) ? 1 : -1];

// The prim data block holds a count followed by that many constraints.
struct PlantTensionConstraintBlock {
    uint32 m_lCount;                        // 0x00
    PlantTensionConstraint m_aConstraints[1];
};

class ZPlant : public ZCloth {
    friend struct cProperties;
public:
    void GetTensionConstraints(uint32 &tension);
    ZPlant(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZPlant();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void ClassInit();
    virtual int32 ClassCommand(ZMSG Msg, void *pData);
    virtual void HandleTensions(float *pPositions);
    void HandleTension(const PlantTensionConstraint *pTension, endian_float *pPositions);
    void SetTensionConstraints(const uint32 &tension);

    static ZGEOMCLASSINFO &m_OldClassInfo;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZPropertyInfo Info;
    static ZMessageResolver m_msgChangeCurvature;

private:
    PlantTensionConstraint *m_pPlantTensionContraints;  // 0xac
    int m_lNrTensionContraints;                         // 0xb0
    float m_fCurvature;                                 // 0xb4
};

typedef char check_zplant_size[(sizeof(void *) != 4 || (sizeof(ZPlant) == 0xb8)) ? 1 : -1];

#endif
