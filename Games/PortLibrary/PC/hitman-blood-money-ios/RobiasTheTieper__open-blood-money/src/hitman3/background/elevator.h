#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_ELEVATOR_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_ELEVATOR_H

#include "openblood/engine_types.h"
#include "engine/serializerlib/rtp.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/zrtstring.h"
class ZGEOM;
struct ZROOM;
class ZAction;
#include "engine/zstdlib/zstackarray.h"
#include "engine/camera/basecamera.h"
#include "engine/geomsbase/zpropertyinfo.h"
class ZLIST;
class CElevatorHouse;

enum EELEVATORSTATE {
    ES_STOPPED = 0,
    ES_MOVING_UP = 1,
    ES_MOVING_DOWN = 2,
    ES_WAITING = 3,
    ES_PAUSED = 4,
    ES_ARRIVED = 5,
    ES_NOTINIT = 6,
    ES_INITFOOD = 7
};

struct sElevCell : ZStructureBase {
    V3 vCenter; // 0x0
    bool bReserved; // 0xc
    bool bOccupied; // 0xd
    unsigned char unknown_00e[0x2];
    static ZPropertyInfo Info;

    sElevCell() : bReserved(false) {
        vCenter[0] = vCenter[1] = vCenter[2] = 0.0f;
        bOccupied = false;
    }

    bool IsPointInside(float *vLocPoint);
};

struct sRequest : ZStructureBase {
    REF rRequester;
    REF rTargetFloor;
    int nDirection;
    static ZPropertyInfo Info;
};

// Payload of the GETACTIONFORFLOOR message: the queried floor goes in, the
// action attached to that floor comes back. The debug record names the type
// `s` and records both members at 0x0 and 0x4.
struct sGetActionForFloor {
    REF rFloor;   // 0x0
    REF rAction;  // 0x4
};

class CRequestElevatorManager : public RTP::cBase {
    friend struct cProperties;
public:
    CRequestElevatorManager();
    virtual ~CRequestElevatorManager();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void RemoveHitmanRequest();
    void PlaceActorRequest(REF rActor, REF rFloor);
    void PlaceHitmanRequest(REF rFloor);
    void SetElevatorHouse(REF rElevatorHouse);
    bool IsHitmanRequestPresent();
    bool IsActorRequestPresent();
    bool GetNextActorRequest(sRequest &Request);
    bool GetHitmanRequest(sRequest &Request);
    int DecideDirection(REF rActor);
private:
    ZStackArray<50, sRequest> m_RequestArray;
    sRequest m_sHitmanRequest; // 0x260
    REF m_rElevatorHouse; // 0x26c
};

class CElevatorPanel : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    CElevatorPanel();
    virtual ~CElevatorPanel();
    virtual int32 Command(ZMSG Msg, void *pData);
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void Init();
    void Init2();
    void End();
    void PostInit2();
    void GetTargets(REF &targets);
    void SetTargets(const REF &targets);
    bool IsActionExist(ZMSG msg, char *szName);

    static ZMessageResolver m_msgOpenElevatorDoor;
    static ZMessageResolver m_msgRegisterPanel;
    static ZMessageResolver m_msgGetActionForFloor;

private:
    friend class CElevatorHouse;

    void InitTargets(ZLIST *pTargets);
    AUDIOREF m_rClickSound;
    ZLIST *m_pTargetsTemp;
    LINKSORTREFTAB m_TargetsTab;
    REF m_rElevatorHouse;
    ZMSG m_msgCallElevator;
};

typedef char check_celevatorpanel_size[(sizeof(void *) != 4 || (sizeof(CElevatorPanel) == 0x6c)) ? 1 : -1];

enum EElevatorType {
    E_NORMAL = 0,
    E_FOODELEVATOR = 1
};

class ZELEVATORBOUND;

class CElevatorHouse : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    CElevatorHouse();
    virtual ~CElevatorHouse();
    virtual void Init();
    virtual void Init2();
    virtual void FrameUpdate();
    virtual int32 Command(ZMSG Msg, void *pData);
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    static ZMessageResolver m_msgSetIgnoreBlockingProperty;
    static ZMessageResolver m_msgElevatorStarted;
    static ZMessageResolver m_msgAddObserver;
    static ZMessageResolver m_msgRemoveObserver;
    static ZMessageResolver m_msgElevatorLocation;
    static ZMessageResolver m_msgElevatorMoving;
    static ZMessageResolver m_msgCanMove;
    static ZMessageResolver m_msgActive;
    static ZMessageResolver m_msgRegisterElevator;
    static ZMessageResolver m_msgRequestElevatorInfo;
    static ZMessageResolver m_msgElevatorStoped;
    static ZMessageResolver m_msgActorRequestElevator;
    static ZMessageResolver m_msgRequestFloorDef;
    static ZMessageResolver m_msgRequestDeltaY;
    static ZMessageResolver m_msgGetHatchCameraGeom;
    static ZMessageResolver m_msgGetBodyPosGeom;
    static ZMessageResolver m_msgPauseElevator;
    static ZMessageResolver m_msgUnpauseElevator;
    static ZMessageResolver m_msgGetHatchGeom;
    static ZMessageResolver m_msgRegisterPanel;
    static ZMessageResolver m_msgGetActionForFloor;
    static ZMessageResolver m_msgReqCell;
    static ZMessageResolver m_msgUnReserveCell;
    static ZMessageResolver m_msgGetFloorPivotDelta;
    static ZMessageResolver m_msgGetElevBound;
    EEventPriority GetEventPriority() const;
    void End();
    void PostInit2();
    void OnReqStop(void *Parm1);
    void ResetCellsOccupiedFlag();
private:
    REF LookForNamedGeom(const char *pName);
    void OnReqMoveTo(ZGEOM *pWhere);
    void SetDoorsIgnoreBlockingObject();
    void NotifyObservers(ZMSG obsMsg);
    void NotifyButtons(ZMSG Msg);
    void CloseDoors();
    void OpenDoors();
    void StartSparks();
    void StopSparks();
    bool DoorsClosed();
    bool DoorsOpen();
    void CreateLinkDoors();
    void ClearDoorWay();
    void CreateClimbHatchAction();
    void InitCells();
    void InitShaftController();
    void CalcPivotDelta();
    void InitElevBound();
    bool ActorsEnteringExitingElevator();
    SREF AddSound(uint32 lIdx);
    REF ReqFloorDefFromPos(float *vTargetPos);
    void ElevatorStoppedAtFloor(REF rFloor);
    sElevCell *GetFreeCell(int &idx);

    float m_fSpeed;
    int32 m_iShortDistance;
    REFTAB m_Doors;
    REFTAB m_Buttons;
    ZMSG m_dwMoveToMsg;
    ZMSG m_dwStopMsg;
    AUDIOREF m_iStartSound;
    AUDIOREF m_iMovingSound;
    AUDIOREF m_iStopSound;
    REF m_rSoundEmitter;
    EElevatorType m_eElevatorType;
    float m_fWaitTime;
    REF m_rMovingSound;
    REFTAB m_rtObservers;
    REF m_rPanel;
    REF m_rHiddenPanelAction;
    REF m_rMoveToLocation;
    V3 m_vDestination;
    ZAction *m_pAction;
    CRequestElevatorManager m_ReqManager;
    sRequest m_CurrentRequest;
    TIMETYPE m_tWaitStart;
    ZStackArray<64, sElevCell> m_sCells;
    int m_nHatchCellIdx;
    float m_fPivotFloorDelta;
    bool m_bSlowDownBump;
    ZELEVATORBOUND *m_pElevatorBound;
public:
    REF rActorRequester;
    REF rRequestedFloor;
    float m_fDeltaY;
    REF m_rMainDoor;
    EELEVATORSTATE m_eState;
    EELEVATORSTATE m_eTmpState;
    bool m_bActive;
};

typedef char check_celevatorhouse_size[(sizeof(void *) != 4 || (sizeof(CElevatorHouse) == 0x778)) ? 1 : -1];

class CElevatorButton : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    CElevatorButton();
    virtual ~CElevatorButton();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void Init2();
    void PostInit2();
    int32 Command(ZMSG Msg, void *pData);

    static ZPropertyInfo Info;
    static ZMessageResolver m_msgActionMessage;
    static ZMessageResolver m_msgRegisterElevator;
    static ZMessageResolver m_msgRegisterKeyCardReader;
    static ZMessageResolver m_msgRequestElevatorInfo;

private:
    ZMSG m_dwCallMsg;
    AUDIOREF m_rClickSound;
    REF m_rTarget;
    REF m_rElevatorHouse;
    const char *m_szOptionString;
    REF m_rKeyCardReader;
    ZAction *m_pDefaultAction;
};

typedef char check_celevatorbutton_size[(sizeof(void *) != 4 || (sizeof(CElevatorButton) == 0x4c)) ? 1 : -1];

class CElevatorTarget : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    CElevatorTarget() { m_szName.m_StringObject = 0; }
    virtual ~CElevatorTarget();
    const ZPropertyInfo &GetProperties() const;
    EEventPriority GetEventPriority() const;
    void Init();
    void End();
    int32 Command(ZMSG Msg, void *pData);

    static ZPropertyInfo Info;

private:
    ZRTString m_szName;
    ZMSG m_msgGetName;
};

typedef char check_celevatortarget_size[(sizeof(void *) != 4 || (sizeof(CElevatorTarget) == 0x38)) ? 1 : -1];

class CElevatorShaft : public CBaseEvent<ZROOM> {
public:
    CElevatorShaft() : m_rElevatorHouse(0) {}
    virtual ~CElevatorShaft();
    const ZPropertyInfo &GetProperties() const;
    int32 Command(ZMSG Msg, void *pData);

    static ZPropertyInfo Info;
    static ZMessageResolver m_msgGetElevHouse;

    REF m_rElevatorHouse;
};

typedef char check_celevatorshaft_size[(sizeof(void *) != 4 || (sizeof(CElevatorShaft) == 0x34)) ? 1 : -1];

#endif
