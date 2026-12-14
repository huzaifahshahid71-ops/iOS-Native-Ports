#ifndef OPENBLOOD_PORT_ENGINE_ZSTDLIB_SDL_SCRIPTMESSAGESSDL_H
#define OPENBLOOD_PORT_ENGINE_ZSTDLIB_SDL_SCRIPTMESSAGESSDL_H

#include "openblood/engine_types.h"

enum {
    SCRIPT_FIELD_BYTE,
    SCRIPT_FIELD_WORD,
    SCRIPT_FIELD_V3,
    SCRIPT_FIELD_REF,
    SCRIPT_FIELD_STRING,
    SCRIPT_FIELD_HANDLE,
    // A REF the sender leaves unset on some paths (M02_PartyController's SDrink
    // sets the glass or the bartender): the script gets its low half, as the PS2
    // script got whatever word the sender's stack held, instead of an abort.
    SCRIPT_FIELD_LOOSE_REF
};

struct SScriptMessageField {
    uint16 m_lKind;
    uint16 m_lScriptOffset;
    uint16 m_lNativeOffset;
};

struct SScriptMessageLayout {
    const char *m_pName;
    uint32 m_lMsg;
    uint16 m_lScriptSize;
    uint16 m_lNativeSize;
    uint16 m_lFieldCount;
    const SScriptMessageField *m_pFields;
};

extern const SScriptMessageLayout g_aScriptMessageLayouts[];
extern const int g_lScriptMessageLayoutCount;
// scriptmessagesrecovered.cpp: REF-bearing records whose host definitions are
// local to the units that send or receive them.
extern const SScriptMessageLayout g_aRecoveredScriptMessageLayouts[];
extern const int g_lRecoveredScriptMessageLayoutCount;

#endif
