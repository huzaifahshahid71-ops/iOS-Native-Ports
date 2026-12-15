// The difficulty settings' port behaviour, kept out of the game source
// (port/overrides.json, docs/development/port/overrides.md): Lua mods may change the
// settings of a difficulty (obm.difficulty).
#include "hitman3/hitman3/hm3difficultysettings.h"
#include "engine/mods/_sdl/modhooks.h"

// Port copy of ZHM3DifficultySettings::GetDifficultySettings
// (src/hitman3/hitman3/hm3difficultysettings.cpp, 0x003db12c), which returns the
// settings by value; the Lua mods adjust the copy it returns.
sDifficultySettings ZHM3DifficultySettings::GetDifficultySettings(int level)
{
    const sDifficultySettings *settings = difficultySettings + level;
    sDifficultySettings modified = *settings;
    PortModApplyDifficulty(&modified);
    return modified;
}
