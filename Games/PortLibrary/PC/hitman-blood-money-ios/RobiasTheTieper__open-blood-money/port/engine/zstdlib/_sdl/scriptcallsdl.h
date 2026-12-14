#ifndef OPENBLOOD_PORT_ENGINE_ZSTDLIB_SDL_SCRIPTCALLSDL_H
#define OPENBLOOD_PORT_ENGINE_ZSTDLIB_SDL_SCRIPTCALLSDL_H

#include "openblood/engine_types.h"

enum {
    SCRIPT_CALL_INTEGERS = 16,
    SCRIPT_CALL_FLOATS = 8,
    SCRIPT_TEXT_SIZE = 1024,
    SCRIPT_PAYLOAD_WORDS = 32
};

struct SScriptMessageLayout;

struct ScriptPayload {
    void *m_pScript;
    const SScriptMessageLayout *m_pLayout;
    uint64 m_aWords[SCRIPT_PAYLOAD_WORDS];
};

enum ScriptArgumentType {
    SCRIPT_TYPE_WORD,
    SCRIPT_TYPE_WIDE,
    SCRIPT_TYPE_FLOAT,
    SCRIPT_TYPE_POINTER
};

struct ScriptCall {
    uint64 m_aIntegers[SCRIPT_CALL_INTEGERS];
    void *m_apData[SCRIPT_CALL_INTEGERS];
    float m_aFloats[SCRIPT_CALL_FLOATS];
    uint64 m_lResult;
    float m_fResult;
};

struct ScriptInterface {
    const char *m_pszName;
    void (*m_pCall)(ScriptCall *pCall);
    void *m_pAdapter;
    const uint8 *m_pTypes;
    uint8 m_lParameters;
    uint8 m_lResults;
    // For the Lua mod runtime: the return as one letter, then one letter per
    // script parameter (a memory result's hidden pointer is not listed):
    //   v  void (return) or variadic arguments (parameter)
    //   w  an integer, enum or REF
    //   f  a float
    //   s  a const char * string
    //   p  anything else passed by address or in a pair (a vector, a
    //      reference, an event, a task)
    //   m  a struct result written through a hidden first pointer (return)
    const char *m_pszSignature;
};

typedef bool (*ScriptCallHook)(const ScriptInterface *pInterface, ScriptCall *pCall);

extern ScriptCallHook g_pScriptCallHook;
extern const ScriptInterface g_aScriptInterfaces[];
extern const int g_lScriptInterfaces;

void ScriptDispatch(const ScriptInterface *pInterface, ScriptCall *pCall);
const ScriptInterface *ScriptFindInterface(const char *pszName);
void ScriptTraceService(const char *pszName, uint32 lFirst, uint32 lSecond);
// Native-script checks: a script's Imports read as many bytes as its data block
// holds, and a function runs in a frame at least as large as it needs.
void ScriptCheckImports(const char *pszScript, intptr lRead, intptr lSize);
void ScriptCheckFrame(const void *pFrame, uint32 lInputSize, const void *pMessageMemory);
// SF.Input: the game's, and the port's, which also copies what a loading script
// reads (eventsbase/_sdl/scriptcoverridesdl.cpp).
void SF_Input(void *pData, unsigned int length);
void PortScriptInput(void *pData, unsigned int length);
bool ScriptTracingCalls();
void *ScriptPayloadFromScript(ZMSG msg, void *pData, ScriptPayload *pPayload);
void ScriptPayloadBackToScript(const ScriptPayload *pPayload);

inline void *ScriptCallPointer(const ScriptCall *pCall, int lSlot)
{
    return reinterpret_cast<void *>(static_cast<uintptr>(pCall->m_aIntegers[lSlot]));
}

inline void ScriptCallWord(ScriptCall *pCall, int lSlot, int32 lValue)
{
    pCall->m_aIntegers[lSlot] = static_cast<uint64>(static_cast<int64>(lValue));
}

inline void ScriptCallAddress(ScriptCall *pCall, int lSlot, const void *pValue)
{
    pCall->m_aIntegers[lSlot] = reinterpret_cast<uintptr>(pValue);
}

#endif
