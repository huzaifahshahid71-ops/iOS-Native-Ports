#include "engine/drawing/old/zoldviewbase.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "engine/drawing/old/_ps2/zoldviewps2.h"
#include "engine/drawing/old/_ps2/spherechecks.h"
#include "engine/drawing/old/zoldviewentry.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zcameraspace.h"
#include "openblood/crt.h"

enum {
    VISIBLE = 0,
    SPHERE_OUTSIDE = 3,
    BOX_OUTSIDE = 2,
    RESULT_WORDS = 64
};

static const uint32 SENTINEL = 0xa5a5a5a5u;

static int g_iChecks = 0;
static int g_iFailures = 0;

static void CheckValue(uint32 lValue, uint32 lExpected, const char *pName) {
    g_iChecks++;
    if (lValue != lExpected) {
        g_iFailures++;
        printf("FAIL %s: %u, expected %u\n", pName, lValue, lExpected);
    }
}

static void CheckFloat(float fValue, double fExpected, const char *pName) {
    g_iChecks++;
    if (fValue != fExpected) {
        g_iFailures++;
        printf("FAIL %s: %.9g, expected %.9g\n", pName, fValue, fExpected);
    }
}

static void SetIdentity(float *m) {
    for (int i = 0; i < 9; i++) {
        m[i] = 0.0f;
    }
    m[2] = 1.0f;
    m[4] = 1.0f;
    m[6] = 1.0f;
}

static void SetPlane(float *pPlane, float x, float y, float z, float w) {
    pPlane[0] = x;
    pPlane[1] = y;
    pPlane[2] = z;
    pPlane[3] = w;
}

static void SetCube(float *pPlanes, float fHalf) {
    SetPlane(&pPlanes[0], 1.0f, 0.0f, 0.0f, -fHalf);
    SetPlane(&pPlanes[4], -1.0f, 0.0f, 0.0f, -fHalf);
    SetPlane(&pPlanes[8], 0.0f, 1.0f, 0.0f, -fHalf);
    SetPlane(&pPlanes[12], 0.0f, -1.0f, 0.0f, -fHalf);
    SetPlane(&pPlanes[16], 0.0f, 0.0f, 1.0f, -fHalf);
    SetPlane(&pPlanes[20], 0.0f, 0.0f, -1.0f, -fHalf);
}

static ZBoundElement Bound(float x, float y, float z, float fRadius, float sx, float sy, float sz) {
    ZBoundElement Element;
    Element.vCenter[0] = x;
    Element.vCenter[1] = y;
    Element.vCenter[2] = z;
    Element.fRadius = fRadius;
    SetIdentity(Element.mMatrix);
    Element.vSize[0] = sx;
    Element.vSize[1] = sy;
    Element.vSize[2] = sz;
    return Element;
}

static void SetExit(ZExitViewEntry *pExit, const float *pPlanes) {
    pExit->m_Exit.pl1 = Vec3(pPlanes[0], pPlanes[1], pPlanes[2]);
    pExit->m_Exit.pl2 = Vec3(pPlanes[3], pPlanes[4], pPlanes[5]);
    pExit->m_Exit.pl3 = Vec3(pPlanes[6], pPlanes[7], pPlanes[8]);
    pExit->m_Exit.pl4 = Vec3(pPlanes[9], pPlanes[10], pPlanes[11]);
    pExit->m_pNext = 0;
}

static void LinkExits(ZExitViewEntry *pExits, int iCount) {
    for (int i = 0; i + 1 < iCount; i++) {
        pExits[i].m_pNext = &pExits[i + 1];
    }
    pExits[iCount - 1].m_pNext = 0;
}

static const float s_NegativeOctant[12] = { 1, 0, 0, 0, 1, 0, 0, 0, 1, 0.6f, 0.8f, 0 };
static const float s_PositiveOctant[12] = { -1, 0, 0, 0, -1, 0, 0, 0, -1, -0.6f, -0.8f, 0 };
static const float s_Slab[12] = { 1, 0, 0, -1, 0, 0, 0, 1, 0, 0, -1, 0 };

struct SCheck {
    float CameraPlanes[24];
    float m0[9];
    float p0[3];
    uint32 Results[RESULT_WORDS];
};

static void ResetCheck(SCheck *pCheck) {
    SetCube(pCheck->CameraPlanes, 10.0f);
    SetIdentity(pCheck->m0);
    pCheck->p0[0] = 0.0f;
    pCheck->p0[1] = 0.0f;
    pCheck->p0[2] = 0.0f;
    for (int i = 0; i < RESULT_WORDS; i++) {
        pCheck->Results[i] = SENTINEL;
    }
}

static void Run(SCheck *pCheck, ZBoundElement *pBounds, int iCount, ZExitViewEntry *pExits, int iNrExits) {
    doSpeedCheck(pBounds, iCount, pCheck->CameraPlanes, pExits, iNrExits, pCheck->Results, pCheck->m0, pCheck->p0, "test");
}

static uint32 Visibility(const SCheck *pCheck, int iIndex) {
    return (pCheck->Results[iIndex / 16] >> ((iIndex % 16) * 2)) & 3;
}

static uint32 CheckOne(ZBoundElement Element, ZExitViewEntry *pExits, int iNrExits) {
    SCheck Check;
    ResetCheck(&Check);
    Run(&Check, &Element, 1, pExits, iNrExits);
    return Visibility(&Check, 0);
}

static void TestCameraPlanes() {
    CheckValue(CheckOne(Bound(0, 0, 0, 1, 0.5f, 0.5f, 0.5f), 0, 0), VISIBLE, "inside all six planes");
    CheckValue(CheckOne(Bound(20, 0, 0, 1, 0.5f, 0.5f, 0.5f), 0, 0), SPHERE_OUTSIDE, "outside +x");
    CheckValue(CheckOne(Bound(0, 0, -20, 1, 0.5f, 0.5f, 0.5f), 0, 0), SPHERE_OUTSIDE, "outside -z");
    CheckValue(CheckOne(Bound(11.2f, 0, 0, 1.8f, 1, 1, 1), 0, 0), BOX_OUTSIDE, "sphere straddles, box outside");
    CheckValue(CheckOne(Bound(10, 0, 0, 1.8f, 1, 1, 1), 0, 0), VISIBLE, "box straddles");
    CheckValue(CheckOne(Bound(0, -11.2f, 0, 1.8f, 1, 1, 1), 0, 0), BOX_OUTSIDE, "box outside -y");
    CheckValue(CheckOne(Bound(11, 0, 0, 1, 1, 0.5f, 0.5f), 0, 0), VISIBLE, "sphere and box touch the plane with margins +0");
    CheckValue(CheckOne(Bound(11, 0, 0, 1, 0.5f, 0.5f, 0.5f), 0, 0), BOX_OUTSIDE, "sphere touches the plane, box short of it");

    ZBoundElement Long = Bound(11.5f, 0, 0, 2.12f, 2, 0.5f, 0.5f);
    CheckValue(CheckOne(Long, 0, 0), VISIBLE, "long x axis reaches plane");
    ZBoundElement Turned = Long;
    for (int i = 0; i < 9; i++) {
        Turned.mMatrix[i] = 0.0f;
    }
    Turned.mMatrix[2] = 1.0f;
    Turned.mMatrix[3] = 1.0f;
    Turned.mMatrix[7] = 1.0f;
    CheckValue(CheckOne(Turned, 0, 0), BOX_OUTSIDE, "long axis turned to y");

    ZBoundElement Diagonal = Bound(10.8f, 0, 0, 1.01f, 1, 0.1f, 0.1f);
    CheckValue(CheckOne(Diagonal, 0, 0), VISIBLE, "axis-aligned box reaches plane");
    for (int i = 0; i < 9; i++) {
        Diagonal.mMatrix[i] = 0.0f;
    }
    Diagonal.mMatrix[6] = 0.70710678f;
    Diagonal.mMatrix[7] = 0.70710678f;
    Diagonal.mMatrix[3] = -0.70710678f;
    Diagonal.mMatrix[4] = 0.70710678f;
    Diagonal.mMatrix[2] = 1.0f;
    CheckValue(CheckOne(Diagonal, 0, 0), BOX_OUTSIDE, "box turned 45 degrees no longer reaches plane");
}

static void TestNegativeZero() {
    SCheck Check;
    ResetCheck(&Check);
    SetPlane(&Check.CameraPlanes[0], 1.0f, 0.0f, 0.0f, 0.0f);
    ZBoundElement Element = Bound(0, 0, 0, -0.0f, 0, 0, 0);
    Run(&Check, &Element, 1, 0, 0);
    CheckValue(Visibility(&Check, 0), SPHERE_OUTSIDE, "sphere margin -0.0 counts as outside");

    ResetCheck(&Check);
    SetPlane(&Check.CameraPlanes[0], 1.0f, 0.0f, 0.0f, 0.0f);
    Element = Bound(0, 0, 0, 0.0f, 0, 0, 0);
    Run(&Check, &Element, 1, 0, 0);
    CheckValue(Visibility(&Check, 0), VISIBLE, "sphere margin +0.0 counts as inside");

    ResetCheck(&Check);
    SetPlane(&Check.CameraPlanes[0], 1.0f, 1.0f, 1.0f, -0.0f);
    Check.p0[0] = -0.0f;
    Check.p0[1] = -0.0f;
    Check.p0[2] = -0.0f;
    Element = Bound(0, 0, 0, -0.0f, 0, 0, 0);
    Run(&Check, &Element, 1, 0, 0);
    CheckValue(Visibility(&Check, 0), SPHERE_OUTSIDE, "plane w accumulates from +0.0");
}

static void TestTransfer() {
    SCheck Check;
    ResetCheck(&Check);
    for (int i = 0; i < 6; i++) {
        SetPlane(&Check.CameraPlanes[i * 4], 0.0f, 0.0f, 0.0f, -1000.0f);
    }
    SetPlane(&Check.CameraPlanes[0], 1.0f, 0.0f, 0.0f, -10.0f);
    for (int i = 0; i < 9; i++) {
        Check.m0[i] = 0.0f;
    }
    Check.m0[7] = 1.0f;
    Check.m0[3] = -1.0f;
    Check.m0[2] = 1.0f;
    Check.p0[0] = 3.0f;
    ZBoundElement Bounds[4] = {
        Bound(0, -8, 0, 0.5f, 0, 0, 0),
        Bound(0, -6, 0, 0.5f, 0, 0, 0),
        Bound(8, 0, 0, 0.5f, 0, 0, 0),
        Bound(0, -7.25f, 0, 0.5f, 0.5f, 0.5f, 0.5f)
    };
    Run(&Check, Bounds, 4, 0, 0);
    CheckValue(Visibility(&Check, 0), SPHERE_OUTSIDE, "turned plane culls y < -7.5");
    CheckValue(Visibility(&Check, 1), VISIBLE, "turned plane keeps y = -6");
    CheckValue(Visibility(&Check, 2), VISIBLE, "turned plane ignores x");
    CheckValue(Visibility(&Check, 3), VISIBLE, "turned plane box reaches y = -7");

    ZExitViewEntry Exit;
    SetExit(&Exit, s_NegativeOctant);
    ResetCheck(&Check);
    Check.p0[0] = -5.0f;
    ZBoundElement Shifted[2] = { Bound(3, -1, -1, 0.5f, 0, 0, 0), Bound(6, -1, -1, 0.5f, 0, 0, 0) };
    Run(&Check, Shifted, 2, &Exit, 1);
    CheckValue(Visibility(&Check, 0), VISIBLE, "exit plane moved by p0 keeps x = 3");
    CheckValue(Visibility(&Check, 1), SPHERE_OUTSIDE, "exit plane moved by p0 culls x = 6");
}

static void TestExits() {
    ZExitViewEntry Exits[30];
    SetExit(&Exits[0], s_NegativeOctant);
    CheckValue(CheckOne(Bound(-5, -5, -5, 1, 0.5f, 0.5f, 0.5f), Exits, 1), VISIBLE, "inside exit");
    CheckValue(CheckOne(Bound(5, 5, 5, 1, 0.5f, 0.5f, 0.5f), Exits, 1), SPHERE_OUTSIDE, "outside exit");
    CheckValue(CheckOne(Bound(1.2f, -5, -5, 1.8f, 1, 1, 1), Exits, 1), BOX_OUTSIDE, "exit sphere passes, box outside");
    CheckValue(CheckOne(Bound(11.2f, 5, 5, 1.8f, 1, 1, 1), Exits, 1), SPHERE_OUTSIDE, "camera box out, exit sphere out");
    CheckValue(CheckOne(Bound(20, -5, -5, 1, 0.5f, 0.5f, 0.5f), Exits, 1), SPHERE_OUTSIDE, "camera sphere out stays out");

    SetExit(&Exits[0], s_PositiveOctant);
    CheckValue(CheckOne(Bound(11.2f, 5, 5, 1.8f, 1, 1, 1), Exits, 1), BOX_OUTSIDE, "camera box out, exit sphere passes");

    SetExit(&Exits[0], s_NegativeOctant);
    SetExit(&Exits[1], s_PositiveOctant);
    LinkExits(Exits, 2);
    CheckValue(CheckOne(Bound(5, 5, 5, 1, 0.5f, 0.5f, 0.5f), Exits, 2), VISIBLE, "second exit sees it");
    CheckValue(CheckOne(Bound(1.2f, -5, -5, 1.8f, 1, 1, 1), Exits, 2), BOX_OUTSIDE, "box out then sphere out");
    CheckValue(CheckOne(Bound(5, 5, 5, 1, 0.5f, 0.5f, 0.5f), Exits, 1), SPHERE_OUTSIDE, "count limits the walk");

    SetExit(&Exits[0], s_PositiveOctant);
    SetExit(&Exits[1], s_NegativeOctant);
    LinkExits(Exits, 2);
    CheckValue(CheckOne(Bound(1.2f, -5, -5, 1.8f, 1, 1, 1), Exits, 2), BOX_OUTSIDE, "sphere out then box out");
    CheckValue(CheckOne(Bound(-5, -5, -5, 1, 0.5f, 0.5f, 0.5f), Exits, 2), VISIBLE, "first exit out, second in");

    for (int i = 0; i < 30; i++) {
        SetExit(&Exits[i], s_Slab);
    }
    SetExit(&Exits[23], s_NegativeOctant);
    LinkExits(Exits, 30);
    CheckValue(CheckOne(Bound(-5, -5, -5, 1, 0.5f, 0.5f, 0.5f), Exits, 30), VISIBLE, "24th exit is used");
    SetExit(&Exits[23], s_Slab);
    SetExit(&Exits[24], s_NegativeOctant);
    LinkExits(Exits, 30);
    CheckValue(CheckOne(Bound(-5, -5, -5, 1, 0.5f, 0.5f, 0.5f), Exits, 30), SPHERE_OUTSIDE, "25th exit is ignored");
}

static ZBoundElement PatternBound(int i) {
    switch (i % 3) {
    case 0:
        return Bound(0, 0, 0, 1, 0.5f, 0.5f, 0.5f);
    case 1:
        return Bound(20, 0, 0, 1, 0.5f, 0.5f, 0.5f);
    default:
        return Bound(11.2f, 0, 0, 1.8f, 1, 1, 1);
    }
}

static uint32 PatternVisibility(int i) {
    static const uint32 Expected[3] = { VISIBLE, SPHERE_OUTSIDE, BOX_OUTSIDE };
    return Expected[i % 3];
}

static void TestPacking(int iCount) {
    static ZBoundElement Bounds[400];
    for (int i = 0; i < iCount; i++) {
        Bounds[i] = PatternBound(i);
    }
    SCheck Check;
    ResetCheck(&Check);
    Run(&Check, Bounds, iCount, 0, 0);
    char Name[64];
    for (int i = 0; i < iCount; i++) {
        sprintf(Name, "packing %d: volume %d", iCount, i);
        CheckValue(Visibility(&Check, i), PatternVisibility(i), Name);
    }
    int iWords = (iCount + 31) / 32 * 2;
    for (int i = iCount; i < iWords * 16; i++) {
        sprintf(Name, "packing %d: unused pair %d", iCount, i);
        CheckValue(Visibility(&Check, i), 0, Name);
    }
    for (int i = iWords; i < RESULT_WORDS; i++) {
        sprintf(Name, "packing %d: word %d untouched", iCount, i);
        CheckValue(Check.Results[i], SENTINEL, Name);
    }
}

static void TestWordLayout() {
    static ZBoundElement Bounds[70];
    for (int i = 0; i < 70; i++) {
        Bounds[i] = Bound(0, 0, 0, 1, 0.5f, 0.5f, 0.5f);
    }
    Bounds[31] = Bound(20, 0, 0, 1, 0.5f, 0.5f, 0.5f);
    Bounds[32] = Bound(11.2f, 0, 0, 1.8f, 1, 1, 1);
    Bounds[69] = Bound(20, 0, 0, 1, 0.5f, 0.5f, 0.5f);
    SCheck Check;
    ResetCheck(&Check);
    Run(&Check, Bounds, 70, 0, 0);
    CheckValue(Check.Results[0], 0, "layout word 0");
    CheckValue(Check.Results[1], 0xc0000000u, "layout word 1 holds volume 31 in its top pair");
    CheckValue(Check.Results[2], 0x2, "layout word 2 holds volume 32 in its bottom pair");
    CheckValue(Check.Results[3], 0, "layout word 3");
    CheckValue(Check.Results[4], 0xc00, "layout word 4 holds volume 69 at bits 10-11");
    CheckValue(Check.Results[5], 0, "layout word 5 is the top half of the last word");
    CheckValue(Check.Results[6], SENTINEL, "layout word 6 untouched");

    ResetCheck(&Check);
    Run(&Check, Bounds, 0, 0, 0);
    CheckValue(Check.Results[0], SENTINEL, "no volumes write nothing");
}

static void Unreverse(double *pRows, const float *m) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            pRows[i * 3 + j] = m[(2 - i) * 3 + j];
        }
    }
}

static void RowTimes(double *pOut, const double *pRow, const double *pRows) {
    for (int j = 0; j < 3; j++) {
        pOut[j] = pRow[0] * pRows[j] + pRow[1] * pRows[3 + j] + pRow[2] * pRows[6 + j];
    }
}

static void RowTimesTransposed(double *pOut, const double *pRow, const double *pRows) {
    for (int j = 0; j < 3; j++) {
        pOut[j] = pRow[0] * pRows[j * 3] + pRow[1] * pRows[j * 3 + 1] + pRow[2] * pRows[j * 3 + 2];
    }
}

static void ReferenceBound(double *pCenter, double *pStoredMatrix, const ZBaseGeom *pGeom, const ZMatrix *pRoom) {
    double Rows[9];
    double Position[3] = { pGeom->m_vPos[0], pGeom->m_vPos[1], pGeom->m_vPos[2] };
    Unreverse(Rows, pGeom->m_mMat);
    const ZBaseGeom *pNode = pGeom;
    while (!(pNode->m_lControl & BASEGEOM_Dynamic)) {
        pNode = pNode->m_pParent;
        double Parent[9];
        double Rotated[9];
        double Moved[3];
        Unreverse(Parent, pNode->m_mMat);
        for (int i = 0; i < 3; i++) {
            RowTimes(&Rotated[i * 3], &Rows[i * 3], Parent);
        }
        RowTimes(Moved, Position, Parent);
        for (int j = 0; j < 3; j++) {
            Position[j] = Moved[j] + pNode->m_vPos[j];
        }
        memcpy(Rows, Rotated, sizeof(Rows));
    }
    double Room[9];
    Unreverse(Room, pRoom->m0[0]);
    double RoomRows[9];
    for (int i = 0; i < 3; i++) {
        RowTimesTransposed(&RoomRows[i * 3], &Rows[i * 3], Room);
    }
    double Offset[3];
    double RoomPosition[3];
    for (int j = 0; j < 3; j++) {
        Offset[j] = Position[j] - pRoom->p0[j];
    }
    RowTimesTransposed(RoomPosition, Offset, Room);
    double Center[3] = { pGeom->m_vCen[0], pGeom->m_vCen[1], pGeom->m_vCen[2] };
    double Moved[3];
    RowTimes(Moved, Center, RoomRows);
    for (int j = 0; j < 3; j++) {
        pCenter[j] = Moved[j] + RoomPosition[j];
    }
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            pStoredMatrix[(2 - i) * 3 + j] = RoomRows[i * 3 + j];
        }
    }
}

static ZBaseGeom *Geom(char *pStorage, const float *m, float x, float y, float z, uint32 lControl, ZBaseGeom *pParent) {
    memset(pStorage, 0, sizeof(ZBaseGeom));
    ZBaseGeom *pGeom = reinterpret_cast<ZBaseGeom *>(pStorage);
    memcpy(pGeom->m_mMat, m, sizeof(pGeom->m_mMat));
    pGeom->m_vPos[0] = x;
    pGeom->m_vPos[1] = y;
    pGeom->m_vPos[2] = z;
    pGeom->m_lControl = lControl;
    pGeom->m_pParent = pParent;
    return pGeom;
}

static void CheckBound(const ZBoundElement *pElement, const ZBaseGeom *pGeom, const ZMatrix *pRoom, const char *pName) {
    double Center[3];
    double Matrix[9];
    ReferenceBound(Center, Matrix, pGeom, pRoom);
    char Name[96];
    for (int j = 0; j < 3; j++) {
        sprintf(Name, "%s: center %d", pName, j);
        CheckFloat(pElement->vCenter[j], Center[j], Name);
        sprintf(Name, "%s: size %d", pName, j);
        CheckFloat(pElement->vSize[j], pGeom->m_vSize[j], Name);
    }
    for (int i = 0; i < 9; i++) {
        sprintf(Name, "%s: matrix %d", pName, i);
        CheckFloat(pElement->mMatrix[i], Matrix[i], Name);
    }
    sprintf(Name, "%s: radius", pName);
    CheckFloat(pElement->fRadius, pGeom->m_fRadius, Name);
}

static void TestCreateBoundElement() {
    static char Storage[4][sizeof(ZBaseGeom)] __attribute__((aligned(16)));
    static char ViewStorage[sizeof(ZOldViewBase)] __attribute__((aligned(16)));
    ZOldViewBase *pView = reinterpret_cast<ZOldViewBase *>(ViewStorage);
    static const float Garbage[9] = { 1e30f, 1e30f, 1e30f, 1e30f, 1e30f, 1e30f, 1e30f, 1e30f, 1e30f };
    static const float Swap[9] = { 0, 0, 1, 1, 0, 0, 0, 1, 0 };
    static const float Local[9] = { 1, 2, 0, 0, 1, 3, 2, 0, 1 };
    float Identity[9];
    SetIdentity(Identity);
    ZBaseGeom *pRoot = Geom(Storage[3], Garbage, 1e30f, 1e30f, 1e30f, BASEGEOM_Dynamic, 0);
    ZBaseGeom *pDynamic = Geom(Storage[2], Swap, 100, 0, -100, BASEGEOM_Dynamic | BASEGEOM_Hidden, pRoot);
    ZBaseGeom *pParent = Geom(Storage[1], Identity, 10, 20, 30, BASEGEOM_Hidden, pDynamic);
    ZBaseGeom *pGeom = Geom(Storage[0], Local, 1, -2, 3, BASEGEOM_Inactive, pParent);
    pGeom->m_vCen[0] = 0.5f;
    pGeom->m_vCen[1] = 1.0f;
    pGeom->m_vCen[2] = -1.0f;
    pGeom->m_fRadius = 4.0f;
    pGeom->m_vSize[0] = 1.0f;
    pGeom->m_vSize[1] = 2.0f;
    pGeom->m_vSize[2] = 3.0f;

    ZMatrix Room;
    memset(&Room, 0, sizeof(Room));
    SetIdentity(Room.m0[0]);
    ZBoundElement Element;
    pView->CreateBoundElement(&Element, pGeom, &Room);
    CheckBound(&Element, pGeom, &Room, "chain to dynamic parent");
    CheckFloat(Element.vCenter[0], 117.0f, "chain center x by hand");
    CheckFloat(Element.vCenter[1], 11.0f, "chain center y by hand");
    CheckFloat(Element.vCenter[2], -63.5f, "chain center z by hand");

    Room.m0[0][0] = 1.0f;
    Room.m0[0][2] = 0.0f;
    Room.m0[2][0] = 0.0f;
    Room.m0[2][2] = 1.0f;
    Room.p0[0] = 5.0f;
    Room.p0[1] = 6.0f;
    Room.p0[2] = 7.0f;
    pView->CreateBoundElement(&Element, pGeom, &Room);
    CheckBound(&Element, pGeom, &Room, "chain into turned room");
    CheckFloat(Element.vCenter[0], -70.5f, "turned room center x by hand");
    CheckFloat(Element.vCenter[1], 5.0f, "turned room center y by hand");
    CheckFloat(Element.vCenter[2], 112.0f, "turned room center z by hand");

    pDynamic->m_vCen[0] = 2.0f;
    pDynamic->m_fRadius = 9.0f;
    pView->CreateBoundElement(&Element, pDynamic, &Room);
    CheckBound(&Element, pDynamic, &Room, "dynamic geom uses its own matrix only");

    pDynamic->m_pParent = 0;
    pView->CreateBoundElement(&Element, pDynamic, &Room);
    CheckBound(&Element, pDynamic, &Room, "dynamic geom never reads its parent");
}

static void TestPortalClipping() {
    ZROOM::ZExit exit = { { 0, 0, -2 }, { 1, 0, -2 }, { 1, 1, -2 }, { 0, 1, -2 } };
    float matrix[9];
    SetIdentity(matrix);
    float position[3] = {};
    float farCorners[12] = {};
    float plane[4] = { 8, 8, 8, 8 };
    float corners[12] = { 9 };
    CheckValue(TransformRenderExit(farCorners, plane, corners, matrix, position, &exit), false, "all far corners in front");
    CheckFloat(plane[3], 8, "rejected exit leaves plane intact");
    CheckFloat(corners[0], 9, "rejected exit leaves corners intact");
    farCorners[11] = -3;
    CheckValue(TransformRenderExit(farCorners, plane, corners, matrix, position, &exit), true, "fourth far corner crosses");
    CheckFloat(plane[3], 2, "exit plane offset");
    CheckFloat(corners[10], 1, "fourth transformed corner");

    SRenderExit incoming, result;
    incoming.pl1 = incoming.pl2 = incoming.pl3 = incoming.pl4 = Vec3(0, 0, 1);
    CheckValue(ClipRenderExit(&result, corners, incoming), true, "portal inside all four planes");
    incoming.pl2 = Vec3(1, 0, 0);
    CheckValue(ClipRenderExit(&result, corners, incoming), false, "positive zero on a plane sets outside bit");
    incoming.pl2 = Vec3(-1, 0, 0);
    CheckValue(ClipRenderExit(&result, corners, incoming), true, "one edge lies on a clipping plane");
    CheckFloat(result.pl4.x, -1, "edge inherits the incoming clipping plane");
}

int main() {
    TestPortalClipping();
    TestCameraPlanes();
    TestNegativeZero();
    TestTransfer();
    TestExits();
    TestPacking(1);
    TestPacking(32);
    TestPacking(64);
    TestPacking(65);
    TestPacking(83);
    TestPacking(84);
    TestPacking(100);
    TestPacking(166);
    TestPacking(400);
    TestWordLayout();
    TestCreateBoundElement();
    printf("%d checks, %d failures\n", g_iChecks, g_iFailures);
    return g_iFailures != 0;
}
