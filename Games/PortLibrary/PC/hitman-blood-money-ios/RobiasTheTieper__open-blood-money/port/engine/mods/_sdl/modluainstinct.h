#ifndef OPENBLOOD_PORT_ENGINE_MODS__SDL_MODLUAINSTINCT_H
#define OPENBLOOD_PORT_ENGINE_MODS__SDL_MODLUAINSTINCT_H

// Reprisal's Instinct tracker and gaze interaction for the built-in instinct
// and interaction mods (docs/development/reprisal-differences/
// instinct-and-highlights.md): obm.instinct and obm.gaze.

struct lua_State;

void ModLuaRegisterInstinct(lua_State *L);

// From ZGui::ClassFrameUpdate, before the menus read the action control: with
// the interaction mod's gaze option on, the action 47 is offered is the gazed
// object's highest-priority action, as Reprisal chooses it, instead of
// ZHitman3::GetNearestActionObject's nearest one in front.
void PortGazeUpdateActionControl();

// Use the same gaze result as the displayed action, without another scene query.
bool PortGazeAllowsTapPickup();

#endif
