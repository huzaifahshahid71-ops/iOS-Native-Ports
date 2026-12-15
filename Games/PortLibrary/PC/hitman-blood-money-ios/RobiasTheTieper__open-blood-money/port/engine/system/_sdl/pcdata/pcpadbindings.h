#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCPADBINDINGS_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCPADBINDINGS_H

// The PS2 controller layout for PC-data mode.
//
// On the PS2 the pad bindings are not in the executable: MAIN.INI names a
// configuration file (ConfigFile=hm3gpad.cfg) that ZActionManager::LoadBindings
// reads, with three blocks: the menu keys (ZWINDOWSKEYS_1), play (HMControl)
// and the death sequence (DeathSequenceInput). The PC installation has no
// such file; its executable builds its keyboard bindings in. PC-data mode
// serves HM3GPAD.CFG from memory, made by PcPadBindingsText from the table in
// pcpadbindings.cpp, which describes the PS2 controls action by action
// (docs/development/port/pc-data.md has the table). The port's keyboard
// layout is added on top as it is with the disc (settingssdl.cpp).

#include <stddef.h>

// The configuration text in the action map syntax ZActionManager::ParseExp
// reads. The returned string is static; *plSize is its length.
const char *PcPadBindingsText(size_t *plSize);

#endif
