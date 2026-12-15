#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_GUITOOL_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_GUITOOL_H

#include "openblood/engine_types.h"

class ZCAMERA;
class ZGEOM;

class ZGUITool {
public:
    static void FitInFrustum(float *v3Pos, const float *v3ObjectSize, ZCAMERA *pCamera, const float *v2ViewPortSize, float fMultiply, bool bUseLargestSide);
    static void GetCenSize(ZGEOM *pGeom, float *v3Cen, float *v3Size);
    static void CenterGeom(ZGEOM *pGeom);
};

#endif
