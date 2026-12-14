#ifndef OPENBLOOD_INCLUDE_OPENBLOOD_SCRIPTLEVEL_H
#define OPENBLOOD_INCLUDE_OPENBLOOD_SCRIPTLEVEL_H

#include "openblood/engine_types.h"

struct _SCRIPTCREATOR;

struct ScriptLevel {
    char *m_pImage;
    uint32 m_lImageSize;
    _SCRIPTCREATOR **m_ppCreators;
};

bool ScriptLevelAttach(const char *pName, ScriptLevel *pLevel);
void ScriptLevelDetach();
uint32 ScriptRunningObject();
const char *ScriptRunningName();
const void *ScriptRunningVariables(uint32 *pSize);
void ScriptTraceRun(float fResult);
void ScriptTraceRun();

#endif
