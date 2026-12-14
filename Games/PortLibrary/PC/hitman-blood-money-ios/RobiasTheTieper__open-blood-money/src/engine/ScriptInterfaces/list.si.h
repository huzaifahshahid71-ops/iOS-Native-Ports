#ifndef OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_LIST_SI_H
#define OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_LIST_SI_H

#include "openblood/engine_types.h"
#include "engine/ScriptInterfaces/zscevent.h"

class ZLIST;

ZLIST *GetZLIST(REF Ref);
REF Zlist__Getrndref(REF Ref);
int Zlist__Getcount(REF Ref);
REF Zlist__Getref(REF Ref, int iNr);
void Zlist__Add(REF Ref, REF rGeom);
void Zlist__Remove(REF Ref, REF rGeom);
void Zlist__Clear(REF Ref);
void Zlist__Sendeventtolist(REF Ref, ZSC_EVENT ev);

// Returns the list slot holding rRef, or -1 when the list does not contain it.
int Zlist__Getindex(REF Ref, REF rRef);
unsigned char Zlist__Contains(REF Ref, REF rRef);

#endif
