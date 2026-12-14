#include "engine/ScriptInterfaces/list.si.h"
#include "engine/geomsbase/zlist.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/reftab.h"
#include "openblood/replaceable.h"

// 0x0026aef8: GetZLIST (100 bytes)
ZLIST *GetZLIST(REF Ref) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(Ref);
    if (pGeom == 0)
        return 0;
    if (!IsGeomType<ZLIST>(pGeom))
        pGeom = 0;
    return static_cast<ZLIST *>(pGeom);
}

// 0x0026af5c: Zlist__Getrndref (160 bytes)
REF Zlist__Getrndref(REF Ref) {
    ZLIST *pList = GetZLIST(Ref);
    if (!pList)
        return 0;
    int i = pList->m_pZList->Count();
    if (!i)
        return 0;
    return pList->m_pZList->GetRefNr(g_pSysInterface->Rand(0, 0) % i);
}

// 0x0026affc: Zlist__Getcount (68 bytes)
int Zlist__Getcount(REF Ref) {
    ZLIST *pList = GetZLIST(Ref);
    int count = 0;
    if (pList)
        count = pList->m_pZList->Count();
    return count;
}

// 0x0026b040: Zlist__Getref (100 bytes)
OBM_FN REF Zlist__Getref(REF Ref, int iNr) {
    ZLIST *pList = GetZLIST(Ref);
    if (!pList)
        return 0;
    pList->m_pZList->Count();
    return pList->m_pZList->GetRefNr(iNr);
}

// 0x0026b0a4: Zlist__Getindex (80 bytes)
int Zlist__Getindex(REF Ref, REF rRef) {
    ZLIST *pList = GetZLIST(Ref);
    int index = 0;
    if (pList)
        index = pList->m_pZList->GetIndex(rRef);
    return index;
}

// 0x0026b0f4: Zlist__Contains (36 bytes)
// Getindex reports a missed lookup as -1.
unsigned char Zlist__Contains(REF Ref, REF rRef) {
    return Zlist__Getindex(Ref, rRef) != -1;
}

// 0x0026b118: Zlist__Add (64 bytes)
void Zlist__Add(REF Ref, REF rGeom) {
    ZLIST *pList = GetZLIST(Ref);
    if (pList)
        pList->AddGeom(rGeom);
}

// 0x0026b158: Zlist__Remove (64 bytes)
void Zlist__Remove(REF Ref, REF rGeom) {
    ZLIST *pList = GetZLIST(Ref);
    if (pList)
        pList->RemoveGeom(rGeom);
}

// 0x0026b198: Zlist__Clear (56 bytes)
void Zlist__Clear(REF Ref) {
    ZLIST *pList = GetZLIST(Ref);
    if (pList)
        pList->m_pZList->Clear();
}

// 0x0026b1d0: Zlist__Sendeventtolist (56 bytes)
void Zlist__Sendeventtolist(REF Ref, ZSC_EVENT ev) {
    ZLIST *pList = GetZLIST(Ref);
    if (pList)
        pList->SendCommandToList(ev.zmsg, 0);
}

