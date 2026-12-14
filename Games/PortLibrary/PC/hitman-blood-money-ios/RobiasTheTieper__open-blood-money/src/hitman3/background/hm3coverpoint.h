#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_HM3COVERPOINT_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_HM3COVERPOINT_H

#include "openblood/engine_types.h"
#include "engine/ScriptInterfaces/v3.h"

class ZGEOM;
#include "hitman3/interfaces/direction.h"

enum {
    MSG_CoverCompromised = 0x94b,
    MSG_CoverFlanking = 0x94c,
    MSG_CoverUpdatePos = 0x94d
};

struct _sCover {
    v3 position;                // 0x00
    v3 facing;                  // 0x0c
    eDirection movedirection;   // 0x18
    float distance;             // 0x1c
    int indx;                   // 0x20
};

typedef _sCover sCover;

enum eCoverType {
    eCOVERBOX = 0,
    eCOVERBOXLOW = 1,
    eCOVERCYLINDER = 2,
    eCOVERCORNER = 3
};

class ZHM3CoverPoint {
public:
    ZHM3CoverPoint();
    void Init(float *_pos, float *_n1, float *_n2);
    bool InPositiveHalfPlane(float *point, float *planePoint, float *normal);
    bool IsCoverBetween(float *me, float *threat);
    bool IsCoverAwayFromThreat(float *me, float *threat);
    bool IsCoverFlankingThreat(float *me, float *threat, ZGEOM *pThreat);
    void ReleaseCover() {
        m_pOwner = 0;
        m_pThreat = 0;
    }
    void OccupyCover(ZGEOM *pOwner, ZGEOM *pThreat) {
        m_pOwner = pOwner;
        m_pThreat = pThreat;
    }
    ZGEOM *GetOwner() const { return m_pOwner; }
    eCoverType GetCoverType() const { return m_eCovertype; }
    friend class ZHM3CoverList;
    virtual bool IsCover(float *TargetPos);
    virtual float GetQuality(float *targetPos);
    virtual void CheckCover();
    virtual void GetPissPosDir(REF rPisser, sCover &cover);
    virtual void GetCoverPosDir(sCover &cover, const float *_pos);
    virtual void GetShootPosDir(sCover &cover, const float *_pos, bool bDefensive);
    virtual void GetIntermediatePos(float *myPos, float *targetPos, float stepLength, float *intermediatePos);

protected:
    V3 m_vPos;              // 0x04
    V3 m_vN1;               // 0x10
    V3 m_vN2;               // 0x1c
    ZGEOM *m_pOwner;        // 0x28
    ZGEOM *m_pThreat;       // 0x2c
    eCoverType m_eCovertype; // 0x30
};

class ZHM3LowCover : public ZHM3CoverPoint {
public:
    ZHM3LowCover();
    virtual void GetShootPosDir(sCover &cover, const float *pos, bool bDefensive);
};

class ZHM3CoverCorner : public ZHM3CoverPoint {
public:
    enum eCornerType {
        CORNER = 0,
        N1 = 1,
        N2 = 2,
        INVALID = 3
    };

    ZHM3CoverCorner();
    void Init(float *_pos, float *_n1, float *_n2, eCornerType type);
    virtual bool IsCover(float *TargetPos);
    virtual float GetQuality(float *targetPos);
    virtual void CheckCover();
    virtual void GetPissPosDir(REF rPisser, sCover &cover);
    virtual void GetCoverPosDir(sCover &cover, const float *_pos);
    virtual void GetShootPosDir(sCover &cover, const float *_pos, bool bDefensive);
    virtual void GetIntermediatePos(float *myPos, float *targetPos, float stepLength, float *intermediatePos);

    static const float m_sfCornerDist;

private:
    eCornerType m_eCornerType; // 0x34
};

class ZHM3CylindricalCover : public ZHM3CoverPoint {
public:
    ZHM3CylindricalCover();
    void Init(float *pos, float radius);
    bool ShootIntoGround(float *pos);
    void GetCoverPlanes(float *pos, V3 *planePoint, V3 *planeNormal);
    virtual bool IsCover(float *ThreatPos);
    virtual float GetQuality(float *ThreatPos);
    virtual void CheckCover();
    virtual void GetPissPosDir(REF rPisser, sCover &cover);
    virtual void GetCoverPosDir(sCover &cover, const float *_pos);
    virtual void GetShootPosDir(sCover &cover, const float *_pos, bool bDefensive);
    virtual void GetIntermediatePos(float *myPos, float *targetPos, float stepLength, float *intermediatePos);

    static const float m_sfCylCoverDist;

private:
    float radius; // 0x34
};

typedef char check_zhm3coverpoint_size[(sizeof(void *) != 4 || (sizeof(ZHM3CoverPoint) == 0x34)) ? 1 : -1];
typedef char check_zhm3covercorner_size[(sizeof(void *) != 4 || (sizeof(ZHM3CoverCorner) == 0x38)) ? 1 : -1];
typedef char check_zhm3cylindricalcover_size[(sizeof(void *) != 4 || (sizeof(ZHM3CylindricalCover) == 0x38)) ? 1 : -1];

#endif
