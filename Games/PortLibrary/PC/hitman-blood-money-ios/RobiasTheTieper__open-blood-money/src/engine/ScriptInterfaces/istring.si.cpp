#include "engine/geomsbase/zgeom.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zstring.h"
#include "openblood/crt.h"

// 0x0026dc50: Istring__Isnameequal (88 bytes)
unsigned char Istring__Isnameequal(REF rObject, const char *sString) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rObject);
    return pGeom != 0 && strcasecmp(sString, pGeom->m_pBaseGeom->Name()) == 0;
}

// 0x0026dca8: Istring__Isnamecontains (88 bytes)
unsigned char Istring__Isnamecontains(REF rObject, const char *sSubString) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(rObject);
    return pGeom != 0 && stristr(sSubString, pGeom->m_pBaseGeom->Name()) != 0;
}

// 0x0026dd00: Istring__Isempty (60 bytes)
unsigned char Istring__Isempty(const char *a) {
    bool empty = false;
    if (a == 0 || strlen(a) == 0)
        empty = true;
    return empty;
}

