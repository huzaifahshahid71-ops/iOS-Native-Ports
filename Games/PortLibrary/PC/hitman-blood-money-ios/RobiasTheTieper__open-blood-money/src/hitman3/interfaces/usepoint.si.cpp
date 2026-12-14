#include "hitman3/background/usepoint.h"
#include "engine/geomsbase/zgeom.h"

// 0x00410c2c: Zusepoint__Lock (96 bytes)
void Zusepoint__Lock(REF Ref) {
    ZGEOM *pObject = ZGEOM::RefToPtr(Ref);
    if (IsGeomType<ZUsePoint>(pObject))
        static_cast<ZUsePoint *>(pObject)->SetLocked(true);
}

// 0x00410c8c: Zusepoint__Unlock (88 bytes)
void Zusepoint__Unlock(REF Ref) {
    ZGEOM *pObject = ZGEOM::RefToPtr(Ref);
    if (IsGeomType<ZUsePoint>(pObject))
        static_cast<ZUsePoint *>(pObject)->SetLocked(false);
}

// 0x00410ce4: Zusepoint__Changeprobability (96 bytes)
void Zusepoint__Changeprobability(REF Ref, float fProb) {
    ZGEOM *pObject = ZGEOM::RefToPtr(Ref);
    if (IsGeomType<ZUsePoint>(pObject))
        static_cast<ZUsePoint *>(pObject)->SetProbability(fProb);
}

// 0x00410d44: Zusepoint__Relocate (104 bytes)
void Zusepoint__Relocate(REF Ref) {
    ZGEOM *pObject = ZGEOM::RefToPtr(Ref);
    if (IsGeomType<ZUsePoint>(pObject))
        static_cast<ZUsePoint *>(pObject)->Relocate();
}

// 0x00410dac: Zusepoint__Islocked (96 bytes)
unsigned char Zusepoint__Islocked(REF Ref) {
    ZGEOM *pObject = ZGEOM::RefToPtr(Ref);
    if (IsGeomType<ZUsePoint>(pObject))
        return static_cast<ZUsePoint *>(pObject)->IsLocked();
    return 0;
}

