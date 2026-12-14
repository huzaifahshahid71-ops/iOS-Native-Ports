#ifndef OPENBLOOD_PORT_HITMAN3_GUI__SDL_SAVEIMPORTSDL_H
#define OPENBLOOD_PORT_HITMAN3_GUI__SDL_SAVEIMPORTSDL_H

// Imports the campaign progress of the original game's saves (the launcher's
// Files > Import save): each Blood Money profile in the file chosen becomes a
// new profile (SaveProfileImport). Read are
//   - a PCSX2 memory card image (.ps2), every profile on it;
//   - a save exported as .psu (PCSX2, uLaunchELF, mymc);
//   - a PS2 profile file itself (BESLES-53028Hitman0 and the like, from a
//     PCSX2 folder memory card or a copied save folder), or any other file in
//     its folder;
//   - the PC version's Profile.pro, or any other file in its folder.
// The profile carries the completed missions and their ratings, money,
// notoriety, the weapons and their upgrades and the difficulty. Saved games in
// progress are not carried over, nor the original's options and buttons.

#include "openblood/engine_types.h"

struct SSaveImportReport {
    int32 lFound;    // Blood Money profiles found
    int32 lImported; // added as profiles
    char szMessage[256];
};

void SaveImportVanilla(const char *pszPath, SSaveImportReport *pReport);

#endif
