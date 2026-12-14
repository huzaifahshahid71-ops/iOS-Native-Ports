#ifndef OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_ACTOR_SI_H
#define OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_ACTOR_SI_H

#include "openblood/engine_types.h"

class ZActor;

#include "engine/ScriptInterfaces/moveset.h"

ZActor *GetZActor(REF Ref);
void Zactor__Dontstop(REF Ref, unsigned char b);
void Zactor__Setupdateposition(REF Ref, unsigned char b);
void Zactor__Lockmovement(REF Ref);
void Zactor__Unlockmovement(REF Ref);
void Zactor__Ignorereservations(REF Ref);
void Zactor__Usereservations(REF Ref);
unsigned char Zactor__Isunconscious(REF Ref);
unsigned char Zactor__Isawake(REF Ref);
int Zactor__Getactorstate(REF Ref);
REF Zactor__Getlookat(REF Ref);
void Zactor__Enablelookat(REF Ref, unsigned char bValue);
unsigned char Zactor__Islookatenabled(REF Ref);
int Zactor__Getnumoftransitions(REF Ref, eMoveSet iSetNr);
void Zactor__Setnumoftransitions(REF Ref, eMoveSet iSetNr, int nNum);

template <> ZActor *ref_cast<ZActor>(REF ref);
template <> ZHM3Actor *ref_cast<ZHM3Actor>(REF ref);
template <> ZActor *geom_cast<ZActor>(ZGEOM *pObj);
template <> ZHM3Actor *geom_cast<ZHM3Actor>(ZGEOM *pObj);

#endif
