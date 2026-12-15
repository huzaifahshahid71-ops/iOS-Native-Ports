#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_CRASHSDL_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_CRASHSDL_H

void InstallCrashHandler();
void CrashHandlerSetReportPath();

// The file the crash handler writes to (in the port's user directory); empty
// before CrashHandlerSetReportPath has run.
const char *CrashReportPath();

#endif
