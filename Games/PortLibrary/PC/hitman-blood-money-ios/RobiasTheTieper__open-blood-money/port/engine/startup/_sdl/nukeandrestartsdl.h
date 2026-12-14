#ifndef OPENBLOOD_PORT_ENGINE_STARTUP__SDL_NUKEANDRESTARTSDL_H
#define OPENBLOOD_PORT_ENGINE_STARTUP__SDL_NUKEANDRESTARTSDL_H

#include <setjmp.h>

extern jmp_buf g_NukeRestart;
void ResetGameStringPool();

#endif
