#include "engine/ScriptInterfaces/debugfunctions.si.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/zstdlib/zmath.h"

void IOIformat(char *sOut, char *buffer, __builtin_va_list varList);

// 0x0026e56c: Addlinedecay (12 bytes)
void Addlinedecay(v3 p1, v3 p2, int icolor, float secsToLive) {
}

// 0x0026e578: Addvectordecay (12 bytes)
void Addvectordecay(v3 p, v3 dir, float scale, int icolor, float secsToLive) {
}

// 0x0026e584: Debugfunctions__Displayscriptline (112 bytes)
void Debugfunctions__Displayscriptline(REF rStart, REF rEnd, int color) {
    ZGEOM *pStart = ZGEOM::RefToPtr(rStart);
    ZGEOM *pEnd = ZGEOM::RefToPtr(rEnd);
    V3 vStart, vEnd;
    vreset(vStart);
    vreset(vEnd);
    pStart->GetRootPoint(vStart);
    pEnd->GetRootPoint(vEnd);
}

// 0x0026e5f4: Debugfunctions__Displayscriptlinefrompos (12 bytes)
void Debugfunctions__Displayscriptlinefrompos(v3 vStartPos, v3 vEndPos, int color) {
}

// 0x0026e600: Debugfunctions__Displaypermanentscriptline (116 bytes)
int Debugfunctions__Displaypermanentscriptline(REF rStart, REF rEnd, int color) {
    ZGEOM *pStart = ZGEOM::RefToPtr(rStart);
    ZGEOM *pEnd = ZGEOM::RefToPtr(rEnd);
    V3 vStart, vEnd;
    vreset(vStart);
    vreset(vEnd);
    pStart->GetRootPoint(vStart);
    pEnd->GetRootPoint(vEnd);
    return 0;
}

// 0x0026e674: Debugfunctions__Displaypermanentscriptlinefrompos (16 bytes)
int Debugfunctions__Displaypermanentscriptlinefrompos(v3 vStartPos, v3 vEndPos, int color) {
    return 0;
}

// 0x0026e684: Debugfunctions__Modifypermanentscriptline (140 bytes)
unsigned char Debugfunctions__Modifypermanentscriptline(int lineID, REF rStart, REF rEnd, int color) {
    if (lineID == -1)
        return 0;
    ZGEOM *pStart = ZGEOM::RefToPtr(rStart);
    ZGEOM *pEnd = ZGEOM::RefToPtr(rEnd);
    V3 vStart, vEnd;
    vreset(vStart);
    vreset(vEnd);
    pStart->GetRootPoint(vStart);
    pEnd->GetRootPoint(vEnd);
    return 1;
}

// 0x0026e710: Debugfunctions__Addpermanentscripttext (116 bytes)
int Debugfunctions__Addpermanentscripttext(REF rPos, int fYoffset, int color, const char *text, ...) {
    char buffer[1024];
    __builtin_va_list arguments;
    __builtin_stdarg_start(arguments, text);
    IOIformat(buffer, const_cast<char *>(text), arguments);
    ZGEOM *pGeom = ZGEOM::RefToPtr(rPos);
    V3 vPos;
    vreset(vPos);
    pGeom->GetRootPoint(vPos);
    return color;
}

