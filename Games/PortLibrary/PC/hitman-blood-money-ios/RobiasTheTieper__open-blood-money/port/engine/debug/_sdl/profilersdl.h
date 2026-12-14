#ifndef OPENBLOOD_PORT_ENGINE_DEBUG__SDL_PROFILERSDL_H
#define OPENBLOOD_PORT_ENGINE_DEBUG__SDL_PROFILERSDL_H

// OPENBLOOD_PROFILE=FILE samples the calling thread's stack (Windows only) and
// writes the symbolized samples to FILE. OPENBLOOD_PROFILE_DELAY (seconds,
// default 20) skips start-up and loading, OPENBLOOD_PROFILE_SECONDS (default
// 30) is how long it samples and OPENBLOOD_PROFILE_HZ (default 1000) how often.
void ProfilerStart();

#endif
