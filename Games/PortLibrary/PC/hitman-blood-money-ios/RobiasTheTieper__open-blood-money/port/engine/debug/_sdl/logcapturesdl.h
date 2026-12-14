#ifndef OPENBLOOD_PORT_ENGINE_DEBUG__SDL_LOGCAPTURESDL_H
#define OPENBLOOD_PORT_ENGINE_DEBUG__SDL_LOGCAPTURESDL_H

#include "openblood/engine_types.h"
#include <SDL3/SDL.h>

// Every SDL_Log line goes through the port's log output: it keeps the last
// LOG_CAPTURE_LINES lines for the debug overlay's Log tab and writes the line
// where the platform writes logs. On Windows the executable is a GUI program,
// so that is the file or pipe its output was redirected to, the console it was
// started with, or (with --console) the terminal it was started from or a new
// console window; with none of those the lines are only kept. Elsewhere SDL's
// own output writes them, as before.
enum {
    LOG_CAPTURE_LINES = 4096,
    LOG_CAPTURE_TEXT = 400
};

struct SLogCaptureLine {
    uint64 lTicksMs;
    SDL_LogPriority ePriority;
    int lCategory;
    char szText[LOG_CAPTURE_TEXT];
};

// Installs the log output. Call first thing in main, before anything logs.
void LogCaptureInstall();

// Decides where log lines and stdout/stderr go on Windows (no-op elsewhere).
// bConsole asks for a console when the output is not already redirected.
void LogConsoleSetup(bool bConsole);

// True when argv has --console or OPENBLOOD_CONSOLE is set, read before the
// command line is parsed so that the first log lines can reach the console.
bool LogConsoleRequested(int argc, char **argv);

// The kept lines: lock, read LogCaptureCount() lines oldest first with
// LogCaptureLine(i), unlock. LogCaptureDropped() counts the lines the ring has
// overwritten since the last LogCaptureClear().
void LogCaptureLock();
void LogCaptureUnlock();
uint32 LogCaptureCount();
const SLogCaptureLine &LogCaptureLine(uint32 lIndex);
uint64 LogCaptureDropped();
void LogCaptureClear();

#endif
