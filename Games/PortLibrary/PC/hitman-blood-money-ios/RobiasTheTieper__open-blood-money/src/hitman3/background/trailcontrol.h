#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_TRAILCONTROL_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_TRAILCONTROL_H

#include "engine/serializerlib/serializerstream.h"
#include "hitman3/background/zbloodtrail.h"

class ZTrailControl {
public:
    ZTrailControl();
    virtual void LoadSave(ISerializerStream &stream, bool isSaving);
    void RegisterItem(ZBloodTrail *pElement);
    void NextTrail();
    void OnDecalRemoval(uint32 index);
    int GetElementByPointer(ZBloodTrail *pObject);
    int GetTrailByPointer(ZBloodTrail *pObject);
    ZBloodTrail *GetNextElementInTrail();
    bool NextElement();
    void SetCurrentElementPos(float *pos);
    void SetCurrentElementDecalIndex(uint32 index);
    void SetItemPos(int32 TrailNr, int32 ElementNr, float *Pos);
    void DeactivateElement(int32 TrailNr, int32 ElementNr);
    void DeactivateTrail(ZBloodTrail *pObject);
    void DeactivateTrail(int32 TrailIndex);

private:
    ZBloodTrail *m_pTrails[5][5];
    bool m_bActiveElements[5][5];
    int m_bDecalIndex[5][5];
    bool m_bActiveTrails[5];
    char m_NumElements;
    int m_currentTrail;
    int m_currentElement;
    int m_currentReadTrail;
    int m_currentReadElement;
};

typedef char check_ztrailcontrol_size[(sizeof(void *) != 4 || (sizeof(ZTrailControl) == 0x100)) ? 1 : -1];

#endif
