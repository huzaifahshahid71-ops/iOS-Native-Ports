#include "engine/enginedata/enginegeomcontrol.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zlight.h"
#include "engine/zstdlib/zbasegeom.h"

ZEngineGeomControl EngineGeomControl;

// 0x00147b44: ZEngineGeomControl::ZEngineGeomControl (20 bytes)
ZEngineGeomControl::ZEngineGeomControl() {
    m_lNrMovedGeoms = 0;
}

// 0x00147b58: ZEngineGeomControl::UpdateChangedLights (108 bytes)
void ZEngineGeomControl::UpdateChangedLights(ZBaseGeom **pBaseGeomList, uint32 lNrLights) {
    if (g_pEngineData->m_pListUser) {
        for (uint32 i = 0; i != lNrLights; i++) {
            ZBaseGeom *pLightBaseGeom = pBaseGeomList[i];
            pLightBaseGeom->LightNotifyPotentialDetachment(true);
        }
    }
}

// 0x00147bc4: ZEngineGeomControl::Clear (8 bytes)
void ZEngineGeomControl::Clear() {
    m_lNrMovedGeoms = 0;
}

// 0x00147bcc: ZEngineGeomControl::GeomMoved (160 bytes)
void ZEngineGeomControl::GeomMoved(ZBaseGeom *pBaseGeom) {
    if (!GetChangeDetection())
        return;
    if (pBaseGeom->m_lControl & BASEGEOM_InMovedList)
        return;
    if (m_lNrMovedGeoms == 128)
        UpdateMovedGeoms();
    pBaseGeom->SetControl(BASEGEOM_LightDirty | BASEGEOM_UpdateLight | BASEGEOM_InMovedList, 0);
    m_MovedGeoms[m_lNrMovedGeoms++] = ZGeomBuffer::m_Instance->GeomPtrToRef(pBaseGeom);
}

// 0x00147c6c: ZEngineGeomControl::UpdateMovedGeoms (272 bytes)
void ZEngineGeomControl::UpdateMovedGeoms() {
    uint32 lNrMovedGeoms = 0;
    uint32 i = 0;
    for (; i != m_lNrMovedGeoms; i++) {
        ZBaseGeom *pBaseGeom = ZGeomBuffer::m_Instance->GeomRefToBasePtr(m_MovedGeoms[i]);
        if (!pBaseGeom)
            continue;
        pBaseGeom->SetControl(0, BASEGEOM_InMovedList);
        m_MovedGeoms[lNrMovedGeoms++] = (REF)pBaseGeom;
    }

    if (!GetChangeDetection()) {
        m_lNrMovedGeoms = 0;
        return;
    }
    m_lNrMovedGeoms = lNrMovedGeoms;
    for (i = 0; i != m_lNrMovedGeoms; i++)
        reinterpret_cast<ZBaseGeom *>(m_MovedGeoms[i])->UpdateMovedGeom();
    JonsLights();
    m_lNrMovedGeoms = 0;
}

// 0x00147d7c: ZEngineGeomControl::JonsLights (604 bytes)
void ZEngineGeomControl::JonsLights() {
    ZBaseGeom *Lights[128];
    uint32 lNrLights = 0;
    uint32 a = 0;
    for (; a != m_lNrMovedGeoms; a++) {
        ZBaseGeom *pBaseGeom = reinterpret_cast<ZBaseGeom *>(m_MovedGeoms[a]);
        if (pBaseGeom->m_lControl & (BASEGEOM_Inactive | BASEGEOM_Hidden))
            continue;
        if (IsGeomType<ZLIGHT>(pBaseGeom)) {
            if (!pBaseGeom->m_uListID)
                continue;
            Lights[lNrLights++] = pBaseGeom;
            continue;
        }
        if (!IsGeomType<ZGROUP>(pBaseGeom))
            continue;
        ZGROUP *pGroup = static_cast<ZGROUP *>(pBaseGeom->m_pExtraGeom);
        for (ZBaseGeom *pCurBaseGeom = pGroup->m_pBaseGeom; pCurBaseGeom;
            pGroup->RecurGetNextExclRoom(const_cast<const ZBaseGeom **>(&pCurBaseGeom))) {
            if (!pCurBaseGeom->m_uListID)
                continue;
            if (pCurBaseGeom->m_lControl & (BASEGEOM_Inactive | BASEGEOM_Hidden))
                continue;
            if ((pCurBaseGeom->m_lControl & (BASEGEOM_LightDirty | BASEGEOM_UpdateLight)) != (BASEGEOM_LightDirty | BASEGEOM_UpdateLight))
                pCurBaseGeom->SetControl(BASEGEOM_LightDirty | BASEGEOM_UpdateLight, 0);
            if (IsGeomType<ZLIGHT>(pCurBaseGeom))
                Lights[lNrLights++] = pCurBaseGeom;
        }
    }
    UpdateChangedLights(Lights, lNrLights);
}

// 0x00147fd8: __static_initialization_and_destruction_0 (56 bytes)

// 0x00148010: global constructors keyed to EngineGeomControl (28 bytes)

