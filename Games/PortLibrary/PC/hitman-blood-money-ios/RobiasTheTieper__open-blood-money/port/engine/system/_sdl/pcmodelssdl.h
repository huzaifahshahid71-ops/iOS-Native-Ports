#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCMODELSSDL_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCMODELSSDL_H

// pc_models in a disc run: the scene's .PRM with the PC installation's finer
// LOD 0 character meshes merged in (pcdata/pcmodels.h,
// docs/development/port/pc-assets.md "Character and prop meshes").
//
// ZSysFileSDL::GetSize and Load ask for every archive member here before the
// archive itself. For a .PRM, with pc_models on, a PC installation chosen and
// a disc (not PC data) being played, the PS2 member is read from pZip, the
// same scene's .PRM and .MAT from the PC installation's scene zip, and the
// merged buffer is returned; anything that fails returns 0, so the PS2 member
// is used. The result is kept until the whole member has been loaded
// (PcModelsReleaseMember) or the next scene's .PRM is asked for.

#include "openblood/engine_types.h"
#include <stddef.h>

class IOLegacyFilesystem_t;

const uint8 *PcModelsMember(IOLegacyFilesystem_t *pZip, const char *pszPath, size_t *plSize);
void PcModelsReleaseMember(IOLegacyFilesystem_t *pZip, const char *pszPath);

#endif
