#ifndef OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_DEBUGFUNCTIONS_SI_H
#define OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_DEBUGFUNCTIONS_SI_H

#include "openblood/engine_types.h"
#include "engine/ScriptInterfaces/v3.h"

void Addlinedecay(v3 p1, v3 p2, int icolor, float secsToLive);
void Addvectordecay(v3 p, v3 dir, float scale, int icolor, float secsToLive);
void Debugfunctions__Displayscriptline(REF rStart, REF rEnd, int color);
void Debugfunctions__Displayscriptlinefrompos(v3 vStartPos, v3 vEndPos, int color);
int Debugfunctions__Displaypermanentscriptline(REF rStart, REF rEnd, int color);
int Debugfunctions__Displaypermanentscriptlinefrompos(v3 vStartPos, v3 vEndPos, int color);
unsigned char Debugfunctions__Modifypermanentscriptline(int lineID, REF rStart, REF rEnd, int color);
int Debugfunctions__Addpermanentscripttext(REF rPos, int fYoffset, int color, const char *text, ...);

#endif
