#ifndef OPENBLOOD_INCLUDE_ENGINE_COLLISION_OLD__PS2_ZCOLLISIONPS2_H
#define OPENBLOOD_INCLUDE_ENGINE_COLLISION_OLD__PS2_ZCOLLISIONPS2_H

#include "engine/collision/old/zcollisionbaseold.h"

// GetVerticesFromId unpacks one strip into this many floats (24 vertices).
// The line checks reject a strip whose vertex count (triangle count + 2)
// reaches STRIP_MAX_NR_VERTICES before they walk the unpacked vertices.
static const uint32 VERTEXUNPACK_NR_FLOATS = 72;
static const uint32 STRIP_MAX_NR_VERTICES = 18;

class ZCollisionPS2 : public ZCollisionBase {
public:
    ZCollisionPS2(bool bPackEnabled);
    virtual ~ZCollisionPS2();
    virtual bool CalcLineColi(SExtendedImpactInfo *pImpact, eGlobalTreeType eGTT, float *vPos, float *vVect, bool bBothSides, uint32 GeomConMask, bool bCheckStatic, bool bCheckDynamic) const;
    virtual bool CheckSphereCollision(uint32 lPrim, uint8 lColiMask, const float *vSpherePosition, const float *vSphereMatrix, const float *vSphereDimensions) const;
    virtual bool CalcLineCollision(SExtendedImpactInfo *pImpact, const STempStripsUniqueId *pStripId, const float *vLineStart, const float *vLineDirection, bool bTwoSided, uint32 lColiMask) const;
    virtual bool CalcLineCollision(SExtendedImpactInfo *pImpact, uint32 lPrim, const float *vLineStart, const float *vLineDirection, bool bTwoSided, uint32 lColiMask) const;
    virtual void CreateSubStripId(STempStripsUniqueId *pDest, const STempStripsUniqueId *pSource, uint32 lSubStrip) const;
    virtual STempStrips *GetStripsFromPrim(uint32 lPrimId);
    virtual uint32 GetPrimFromStripUniqueId(const STempStripsUniqueId *pStrips) const;
    virtual uint32 GetColiBits(const STempStripsUniqueId *pId) const;
    virtual char *GetStripVerticesFromId(ZRawStrip *pRawStrips, const STempStripsUniqueId *pId, uint32 lColiMask, const float *m0, const float *p0, const float *s0) const;
    virtual bool CheckLineCollision(const STempStripsUniqueId *pStripId, const float *vLineStart, const float *vLineDirection, bool bTwoSided, uint32 lColiMask) const;

protected:
    void GetVerticesFromId(float *pUnpackBuffer, const STempStripsUniqueId *pId, uint32 *pNrEntries, bool *pDirection) const;
    bool CalcSubStripLineCollision(SExtendedImpactInfo *pImpact, float *pVertices, uint32 lTriangles, bool bDirection, const float *vLineStart, const float *vLineDirection, bool bTwoSided) const;
    bool CheckSubStripLineCollision(float *pVertices, uint32 lNrEntries, bool bDirection, const float *vLineStart, const float *vLineDirection, bool bTwoSided) const;
};

typedef char check_zcollisionps2_size[(sizeof(void *) != 4 || (sizeof(ZCollisionPS2) == 0x20b4)) ? 1 : -1];

#endif
