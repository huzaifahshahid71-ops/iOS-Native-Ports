#include "hitman3/background/trailcontrol.h"
#include "engine/eventsbase/checkvisible.h"
#include "openblood/crt.h"

// 0x00301078: ZTrailControl::ZTrailControl (132 bytes)
ZTrailControl::ZTrailControl() {
    m_currentElement = 0;
    m_currentReadTrail = 0;
    m_currentReadElement = 0;
    m_NumElements = 0;
    m_currentTrail = -1;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            m_bActiveElements[i][j] = false;
            m_bDecalIndex[i][j] = 0;
            m_pTrails[i][j] = 0;
        }
        m_bActiveTrails[i] = false;
    }
}

// 0x003010fc: ZTrailControl::RegisterItem (112 bytes)
void ZTrailControl::RegisterItem(ZBloodTrail *pElement) {
    uint8 count = m_NumElements;
    char trail = static_cast<char>(count) / 5;
    char element = static_cast<char>(count) % 5;
    if (element < 5 && trail < 5) {
        m_NumElements = count + 1;
        m_pTrails[trail][element] = pElement;
    }
}

// 0x0030116c: ZTrailControl::NextTrail (124 bytes)
void ZTrailControl::NextTrail() {
    m_currentTrail++;
    if (m_currentTrail >= 5) {
        m_currentTrail = 0;
    }
    m_currentElement = 0;
    V3 pos;
    memset(pos, 0, sizeof(pos));
    for (int element = 0; element < 5; element++) {
        DeactivateElement(m_currentTrail, element);
    }
}

// 0x003011e8: ZTrailControl::OnDecalRemoval (120 bytes)
void ZTrailControl::OnDecalRemoval(uint32 index) {
    int trail;
    int element;
    bool found = false;
    for (trail = 0; trail < 5; trail++) {
        for (element = 0; element < 5; element++) {
            if (m_bDecalIndex[trail][element] == index) {
                found = true;
                break;
            }
        }
    }
    if (found) {
        DeactivateElement(trail, element);
    }
}

// 0x00301260: ZTrailControl::GetElementByPointer (116 bytes)
int ZTrailControl::GetElementByPointer(ZBloodTrail *pObject) {
    bool found = false;
    for (int trail = 0; trail < 5; trail++) {
        for (int element = 0; element < 5; element++) {
            if (m_pTrails[trail][element] == pObject) {
                m_currentReadTrail = trail;
                found = true;
                m_currentReadElement = element;
                trail = 5;
                break;
            }
        }
    }
    if (found) {
        return m_currentReadElement;
    }
    return -1;
}

// 0x003012d4: ZTrailControl::GetTrailByPointer (92 bytes)
int ZTrailControl::GetTrailByPointer(ZBloodTrail *pObject) {
    int found = -1;
    for (int trail = 0; trail < 5; trail++) {
        for (int element = 0; element < 5; element++) {
            if (m_pTrails[trail][element] == pObject) {
                found = trail;
                break;
            }
        }
    }
    return found;
}

// 0x00301330: ZTrailControl::GetNextElementInTrail (72 bytes)
ZBloodTrail *ZTrailControl::GetNextElementInTrail() {
    int element = m_currentReadElement + 1;
    m_currentReadElement = element;
    if (element < 5) {
        if (m_bActiveElements[m_currentReadTrail][element]) {
            return m_pTrails[m_currentReadTrail][element];
        }
    }
    return 0;
}

// 0x00301378: ZTrailControl::NextElement (36 bytes)
bool ZTrailControl::NextElement() {
    bool advanced = false;
    if (m_currentElement < 5) {
        m_currentElement++;
        advanced = true;
    }
    return advanced;
}

// 0x0030139c: ZTrailControl::SetCurrentElementPos (32 bytes)
void ZTrailControl::SetCurrentElementPos(float *pos) {
    SetItemPos(m_currentTrail, m_currentElement, pos);
}

// 0x003013bc: ZTrailControl::SetCurrentElementDecalIndex (36 bytes)
void ZTrailControl::SetCurrentElementDecalIndex(uint32 index) {
    m_bDecalIndex[m_currentTrail][m_currentElement] = index;
}

// 0x003013e0: ZTrailControl::SetItemPos (176 bytes)
void ZTrailControl::SetItemPos(int32 TrailNr, int32 ElementNr, float *Pos) {
    ZBloodTrail *pTrail = m_pTrails[TrailNr][ElementNr];
    if (pTrail == 0) {
        return;
    }
    M33 m;
    mreset(m);
    pTrail->MakeActive();
    pTrail->SetRootTM(m, Pos);
    ZCheckVisible *pCheckVisible = ZCheckVisible::m_pCheckVisible;
    m_bActiveElements[TrailNr][ElementNr] = true;
    pCheckVisible->AddSeeable(pTrail, Pos, SEEABLE_Item);
}

// 0x00301490: ZTrailControl::DeactivateElement (124 bytes)
void ZTrailControl::DeactivateElement(int32 TrailNr, int32 ElementNr) {
    ZBloodTrail *pTrail = m_pTrails[TrailNr][ElementNr];
    m_bActiveElements[TrailNr][ElementNr] = false;
    ZCheckVisible *pCheckVisible = ZCheckVisible::m_pCheckVisible;
    SeeableID id = pCheckVisible->FindSeeableID(pTrail);
    if (id != ZCheckVisible::NOID) {
        ZCheckVisible::m_pCheckVisible->RemoveSeeable(id);
    }
    pTrail->MakeInactive();
}

// 0x0030150c: ZTrailControl::DeactivateTrail (68 bytes)
void ZTrailControl::DeactivateTrail(ZBloodTrail *pObject) {
    int trail = GetTrailByPointer(pObject);
    if (trail != -1) {
        DeactivateTrail(trail);
    }
}

// 0x00301550: ZTrailControl::DeactivateTrail (96 bytes)
void ZTrailControl::DeactivateTrail(int32 TrailIndex) {
    bool *active = &m_bActiveTrails[TrailIndex];
    *active = false;
    for (int element = 0; element < 5; element++) {
        DeactivateElement(TrailIndex, element);
    }
}

// 0x003015b0: ZTrailControl::LoadSave (464 bytes)
void ZTrailControl::LoadSave(ISerializerStream &stream, bool isSaving) {
    for (int trailID = 0; trailID < 5; trailID++) {
        stream.Exchange("m_bActiveTrails[]", m_bActiveTrails[trailID]);
        for (int elmID = 0; elmID < 5; elmID++) {
            stream.Exchange("m_bActiveElements[][]", m_bActiveElements[trailID][elmID]);
            stream.Exchange("m_bDecalIndex[][]", m_bDecalIndex[trailID][elmID]);
            ZGEOM *pGeom = m_pTrails[trailID][elmID];
            stream.Exchange("m_pTrails[][]", pGeom);
            m_pTrails[trailID][elmID] = static_cast<ZBloodTrail *>(pGeom);
            if (!isSaving && pGeom != 0) {
                if (m_bActiveElements[trailID][elmID]) {
                    pGeom->MakeActive();
                } else {
                    pGeom->MakeInactive();
                }
            }
        }
    }
    stream.Exchange("m_NumElements", m_NumElements);
    stream.Exchange("m_currentTrail", m_currentTrail);
    stream.Exchange("m_currentElement", m_currentElement);
    stream.Exchange("m_currentReadTrail", m_currentReadTrail);
    stream.Exchange("m_currentReadElement", m_currentReadElement);
}

