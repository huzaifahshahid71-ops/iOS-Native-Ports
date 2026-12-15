#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_KEYCARDREADER_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_KEYCARDREADER_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/zrtstring.h"
#include "hitman3/background/elevator.h"

class ZAction;
class ZGEOM;
class ZItem;
class ZHM3Item;
class ZBaseGeom;
struct sQueryLnkObjLocation;

enum eControlledObjecttype {
    eDoor = 0,
    eElevator = 1
};

struct sQueryLnkObjLocation {
    REF rLnkObj;    // 0x00
    bool bSameside; // 0x04
};

struct sQueryElevatorState {
    EELEVATORSTATE ElevatorState; // 0x00
    bool bDoorsClosed;            // 0x04
    bool bThisLevel;              // 0x05
    REF rElevatorHouse;           // 0x08
    REFTAB *rElevatorDoors;       // 0x0c
    EElevatorType ElevatorType;   // 0x10
};

class CKeycardReader : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    CKeycardReader();
    virtual ~CKeycardReader();
    const ZPropertyInfo &GetProperties() const;
    void CopyData(ZEventBase *pSource);
    void Init();
    void Init2();
    void PostInit2();
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    bool PostLoad(ISerializerStream &stream);

    void DetermineLnkObjLocation(sQueryLnkObjLocation *pQuery);
    REF GetKeyCard(REF rOperator, bool &bIsValid);
    bool IsKeyCardValid(ZHM3Item *pItem);
    void PerformValidOperations(REF rOperator);
    void PerformInValidOperations(REF rOperator);
    void ValidateKeyKard(REF rKeycard);
    void InvalidateKeykard(REF rKeycard);
    void MapKeycardTemplateNamesToGeoms();
    void MapKeycardInstancesToGeoms();
    REF GetItemTemplateFromName(char *szName);
    REF ParseItem(ZItem *pItem);
    void LookForNearestDoor();
    ZBaseGeom *GetNearestDoor(uint32 iBufferSize, ZBaseGeom **pGeomBuffer);

    static ZPropertyInfo Info;

private:
    static ZMessageResolver m_msgUseKeycard;
    static ZMessageResolver m_msgRegisterKeycardReader;
    static ZMessageResolver m_msgRequestDoorInfo;
    static ZMessageResolver m_msgDetermineLnkObjLocation;
    static ZMessageResolver m_msgDoorClosed;
    static ZMessageResolver m_msgRequestElevatorInfo;
    static ZMessageResolver m_msgElevatorStarted;
    static ZMessageResolver m_msgElevatorStopped;
    static ZMessageResolver m_msgInvalidKeyCardUsed;
    static ZMessageResolver m_msgValidKeyCardUsed;
    static ZMessageResolver m_msgValidateKeycard;
    static ZMessageResolver m_msgInvalidateKeycard;

    ZAction *m_pAction;
    REF m_rControlledObject;
    ZRTString m_szKeyCardTemplates;
    ZRTString m_szKeyCard;
    ZMSG m_msgObjectActivator;
    AUDIOREF m_sValidCardSound;
    AUDIOREF m_sInvalidCardSound;
    REFTAB m_rValidKeyCardTemplates;
    REFTAB m_rValidKeycardItems;
    bool m_bElevRequested;
    bool m_bUseLnkAction;
    eControlledObjecttype m_eObjectType;
};

typedef char check_ckeycardreader_size[(sizeof(void *) != 4 || (sizeof(CKeycardReader) == 0x8c)) ? 1 : -1];

#endif
