#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_ZHITMAN3AUTOAIM_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_ZHITMAN3AUTOAIM_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/zstackarray.h"

class ZBaseGeom;
class ZCAMERA;
class ZGEOM;
class ZLIST;

class ZHitman3AutoAim {
public:
    ZHitman3AutoAim();
    void Init();
    void Update();
    ZBaseGeom *GetAimTarget();
private:
    bool GetScreenCoord(ZGEOM *pGeom, float *vCoord);
    bool IsCoordInBounds(float *vCoord);
    void CheckSetAsTarget(ZBaseGeom *pBaseGeom, V3 &p0);
    bool CheckLOS(ZBaseGeom *pBaseGeom, V3 &p0);

    ZLIST *m_pAutoAimList;                        // 0x000
    ZCAMERA *m_pCamera;                           // 0x004
    ZBaseGeom *m_pAimTarget;                      // 0x008
    float m_fAimTargetValue;                      // 0x00c
    V3 m_vAimPos;                                 // 0x010
    ZStackArray<8, ZBaseGeom *> m_NotTargets;     // 0x01c
    ZStackArray<64, ZBaseGeom *> m_StaticTargets; // 0x040
};

typedef char check_zhitman3autoaim_size[(sizeof(void *) != 4 || (sizeof(ZHitman3AutoAim) == 0x144)) ? 1 : -1];

#endif
