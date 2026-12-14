#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HM3ACTORMOVESETS_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HM3ACTORMOVESETS_H

#include "openblood/engine_types.h"
#include "engine/geomsextend/zactor.h"

class ZHM3Actor;

// Reply payload of the "GetUserInFrontOfMe" door message.
struct SDoorUserInfo {
    ZGEOM *user;                                 // 0x00
    V3 userPos;                                  // 0x04
    float userToDoorDist;                        // 0x10
    uint32 direction : 1;                        // 0x14
    bool keepDoorOpen : 1;
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_sdooruserinfo_size[(sizeof(SDoorUserInfo) == 0x18) ? 1 : -1];
typedef char check_sdooruserinfo_dist_offset[((unsigned int)&(((SDoorUserInfo *)0)->userToDoorDist) == 0x10) ? 1 : -1];
#endif

struct scellrequest {
    V3 pos;                                      // 0x00
    int idx;                                     // 0x0c
};

typedef char check_scellrequest_size[(sizeof(scellrequest) == 0x10) ? 1 : -1];

struct sFloorDefRequest {
    V3 vPos;                                     // 0x00
    REF rTarget;                                 // 0x0c
};

typedef char check_sfloordefrequest_size[(sizeof(void *) != 4 || (sizeof(sFloorDefRequest) == 0x10)) ? 1 : -1];

struct sActorElevatorRequest {
    REF rTarget;                                 // 0x00
    REF rRequester;                              // 0x04
};

typedef char check_sactorelevatorrequest_size[(sizeof(void *) != 4 || (sizeof(sActorElevatorRequest) == 0x8)) ? 1 : -1];

class ZHM3ActorMovesets {
public:
    ZHM3ActorMovesets();

private:
    void Initialize();

    Locomotion::ZSet *m_pMoveSets[15];           // 0x00
};

typedef char check_hm3actormovesets_size[(sizeof(void *) != 4 || (sizeof(ZHM3ActorMovesets) == 0x3c)) ? 1 : -1];

namespace Locomotion {

enum EExtendedStates {
    eUseDoor = 6,
    eEnterElevator = 7,
    eExitElevator = 8,
    eTravelInElevator = 9
};

class ZExitElevator : public ZState {
public:
    bool TakeControl(ZActor *pEngineActor, bool bForce);
    void UpdatePosition(ZActor *pEngineActor, float fDeltaTime);
    bool ReleaseControl(ZActor *pEngineActor, bool bForce);
    bool Interruptable(ZActor *pEngineActor);
    bool Breakable(ZActor *pEngineActor);

private:
    void MoveActorOutElevator(ZActor *pEngineActor, float fDeltaTime);
    void StandActorStill(ZActor *pEngineActor, float fDeltaTime);
};

class ZEnterElevator : public ZState {
public:
    static ZMessageResolver m_msgRequestFloorDef;
    static ZMessageResolver m_msgActorRequestElevator;
    static ZMessageResolver m_msgGetHatchGeom;
    void UpdatePosition(ZActor *pEngineActor, float fDeltaTime);
    bool TakeControl(ZActor *pEngineActor, bool bForce);
    bool ReleaseControl(ZActor *pEngineActor, bool bForce);
    bool Interruptable(ZActor *pEngineActor);
    bool Breakable(ZActor *pEngineActor);

private:
    void StandActorStill(ZActor *pEngineActor, float fDeltaTime);
    void MoveActorIntoElevator(ZActor *pEngineActor, float fDeltaTime);
    void UnreserveCellInElevator(REF rElevator, ZHM3Actor *pActor);
};

}

void PrintActorState(ZHM3Actor *pActor);
bool CanActorActionInterruptLocoPrg(ZHM3Actor *pActor);

#endif
