#include "hitman3/interfaces/pathfollower.si.h"
#include "hitman3/characters/pathfollower.h"
#include "engine/enginedata/eventbuffer.h"

static inline ZPathFollower *GetPathFollower(REF Ref) {
    ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(Ref);
    if (pEvent)
        return static_cast<ZPathFollower *>(pEvent);
    return 0;
}

// 0x0040ec44: Pathfollower__Ispathfollowervalid (52 bytes)
unsigned char Pathfollower__Ispathfollowervalid(REF Ref) {
    ZPathFollower *pFollower = GetPathFollower(Ref);
    if (pFollower)
        return pFollower->IsPathFollowerValid();
    return 0;
}

// 0x0040ec78: Pathfollower__Numwaypointlists (56 bytes)
int Pathfollower__Numwaypointlists(REF Ref) {
    ZPathFollower *pFollower = GetPathFollower(Ref);
    if (pFollower)
        return pFollower->NumWayPointLists();
    return 0;
}

// 0x0040ecb0: Pathfollower__Setwaypointindex (80 bytes)
void Pathfollower__Setwaypointindex(REF Ref, int index) {
    ZPathFollower *pFollower = GetPathFollower(Ref);
    if (pFollower)
        pFollower->SetWaypointIndex(index);
}

// 0x0040ed00: Pathfollower__Useclosestonstart (64 bytes)
void Pathfollower__Useclosestonstart(REF Ref, unsigned char b) {
    ZPathFollower *pFollower = GetPathFollower(Ref);
    if (pFollower)
        pFollower->UseClosestOnStart(b);
}

// 0x0040ed40: Pathfollower__Getnextwaypoint (56 bytes)
REF Pathfollower__Getnextwaypoint(REF Ref) {
    ZPathFollower *pFollower = GetPathFollower(Ref);
    if (pFollower)
        return pFollower->GetNextWaypoint();
    return 0;
}

// 0x0040ed78: Pathfollower__Setwaypointlist (80 bytes)
void Pathfollower__Setwaypointlist(REF Ref, int indx) {
    ZPathFollower *pFollower = GetPathFollower(Ref);
    if (pFollower)
        pFollower->SetWaypointList(indx);
}

// 0x0040edc8: Pathfollower__Getcurrentwaypointlist (56 bytes)
REF Pathfollower__Getcurrentwaypointlist(REF Ref) {
    ZPathFollower *pFollower = GetPathFollower(Ref);
    if (pFollower)
        return pFollower->GetCurrentWaypointList();
    return 0;
}

// 0x0040ee00: Pathfollower__Setexternalwaypointlist (80 bytes)
void Pathfollower__Setexternalwaypointlist(REF Ref, REF rList) {
    ZPathFollower *pFollower = GetPathFollower(Ref);
    if (pFollower)
        pFollower->SetExternalWaypointList(rList);
}

// 0x0040ee50: Pathfollower__Setpathtype (60 bytes)
void Pathfollower__Setpathtype(REF Ref, eScriptPathType type) {
    ZPathFollower *pFollower = GetPathFollower(Ref);
    if (pFollower)
        pFollower->SetPathType(static_cast<ePathType>(type));
}

// 0x0040ee8c: Pathfollower__Getpathtype (52 bytes)
eScriptPathType Pathfollower__Getpathtype(REF Ref) {
    ZPathFollower *pFollower = GetPathFollower(Ref);
    if (pFollower)
        return static_cast<eScriptPathType>(pFollower->GetPathType());
    return eScriptPathType_ERROR;
}

// 0x0040eec0: Pathfollower__Getusewalk (52 bytes)
unsigned char Pathfollower__Getusewalk(REF Ref) {
    ZPathFollower *pFollower = GetPathFollower(Ref);
    if (pFollower)
        return pFollower->GetUseWalk();
    return 1;
}

// 0x0040eef4: Pathfollower__Getplayanimswhilewalking (52 bytes)
unsigned char Pathfollower__Getplayanimswhilewalking(REF Ref) {
    ZPathFollower *pFollower = GetPathFollower(Ref);
    if (pFollower)
        return pFollower->GetPlayAnimsWhileWalking();
    return 1;
}

