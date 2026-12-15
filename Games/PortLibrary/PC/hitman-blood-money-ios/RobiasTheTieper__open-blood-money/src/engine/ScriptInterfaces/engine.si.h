#ifndef OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_ENGINE_SI_H
#define OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_ENGINE_SI_H

#include "openblood/engine_types.h"
#include "engine/ScriptInterfaces/v3.h"

void Print(const char *str, ...);
void Error(const char *str, ...);
void Warning(const char *str, ...);
void Zscassert(unsigned char bCond);
float Engine__Random();
int Engine__Randomrange(int a, int b);
float Engine__Gettime();
REF Engine__Getsceneval(const char *name);
void Engine__Setsceneval(const char *name, REF rValue);
unsigned char Engine__Isvalidvector(v3 v);

#endif
