#include "engine/ScriptInterfaces/engine.si.h"
#include "engine/system/sysinterface.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"

// 0x0026922c: Print (40 bytes)
void Print(const char *str, ...) {
}

// 0x00269254: Error (40 bytes)
void Error(const char *str, ...) {
}

// 0x0026927c: Warning (40 bytes)
void Warning(const char *str, ...) {
}

// 0x002692a4: Zscassert (8 bytes)
void Zscassert(unsigned char bCond) {
}

// 0x002692ac: Engine__Random (48 bytes)
float Engine__Random() {
    return g_pSysInterface->FRand(0, 0);
}

// 0x002692dc: Engine__Randomrange (116 bytes)
int Engine__Randomrange(int a, int b) {
    return static_cast<int>(a + g_pSysInterface->FRand(0, 0) * (b - a));
}

// 0x00269350: Engine__Gettime (36 bytes)
float Engine__Gettime() {
    return g_pSysInterface->FrameTime;
}

// 0x00269374: Engine__Getsceneval (84 bytes)
REF Engine__Getsceneval(const char *name) {
    CComRead value(g_pEngineData->GetSceneCom(), name);
    return value;
}

// 0x002693c8: Engine__Setsceneval (84 bytes)
void Engine__Setsceneval(const char *name, REF rValue) {
    g_pEngineData->GetSceneCom()->SetVal(name, rValue, CCOM_TYPE_REF);
}

// 0x0026941c: Engine__Localeexists (40 bytes)
unsigned char Engine__Localeexists(const char *sString) {
    return g_pEngineData->m_pLocaleResources->HasResource(sString);
}

// 0x00269444: Engine__Isvalidvector (16 bytes)
unsigned char Engine__Isvalidvector(v3 v) {
    return 1;
}

