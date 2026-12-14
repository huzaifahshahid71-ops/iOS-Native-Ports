#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCMENUS_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCMENUS_H

// The PC installation's menu XML for the PS2 menu code.
//
// The PC files keep the PS2 layout in <Platform PS2="True"> blocks, which
// ZGUIXMLReader2 reads (the port's reader always uses the PS2 platform), but
// IOI also changed some shared parts for the PC in ways the PS2 element
// factory cannot build. Read with the PS2 platform, the PC files differ from
// the disc's in these places (docs/development/port/pc-data.md, "Menus"):
//
// - frontend.xml and ingame.xml (every mission's): the Show Blood,
//   Subtitles and Pip Cam options are CheckBox elements (Template
//   "CheckBoxTemplate"), a PC element type the PS2 factory does not know, so
//   the Graphics menus lost them. They become the disc's elements again:
//   HM3ToggleOption with the ToggleOption template in the front end,
//   ToggleTextSimple at LeftPosX in game, each with No and Yes.
// - frontend.xml: the "Default" colour set is commented out, which is
//   restored as the disc has it. The Sound menu's PC-only EAX toggle (Option
//   "UseEAX") stays: the port's options answer it with the room reverb
//   (defaultoptionsoverridesdl.cpp).
// - frontend.xml: the profile menu's PC block opens a confirmation window
//   (QuitGameMenu) for Exit Game; the disc's quits (Type "QuitGame"), and
//   only that form is one the port takes from the PC blocks
//   (pcmenublockssdl.cpp), so without the change the entry is missing.
//
// What is left differs only in windows the PS2 view never opens (the PC's
// RenderOptionMenu and QuitGameMenu), in online.xml (the PS2 online service
// windows) and in one AnimateAlpha attribute of briefing.xml.
//
// No globals, no SDL; deterministic.

#include "openblood/engine_types.h"
#include <stddef.h>

struct SPcMenusReport {
    uint32 lCheckBoxes;         // CheckBox elements turned into toggles
    uint32 lRestored;           // definitions and entries given the disc's form again
};

// Returns a malloc'd copy of the XML member with the changes above (an
// unchanged copy when none applies). pReport may be 0.
bool PcConvertMenuXml(const uint8 *pData, size_t lSize, uint8 **ppOut, size_t *plOut, SPcMenusReport *pReport);

#endif
