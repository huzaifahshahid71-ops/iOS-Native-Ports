#include "engine/system/_sdl/crashcontext.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>
#include <stdarg.h>
#if defined(_WIN32)
#include <io.h>
#else
#include <unistd.h>
#endif

struct SCrashContext {
    char szScene[128];
    char szHeader[160];
    char aLines[CRASH_CONTEXT_LINES][CRASH_CONTEXT_LINE_SIZE];
    uint32 lLine;
    uint32 lCount;
    uint32 lFrame;
    bool bHeaderValid;
};

static SCrashContext s_Context;

// Writes all of the text, a part at a time if the descriptor takes less; stops
// at an error (there is nothing more a crash handler can do about it).
static void WriteText(int iFileDescriptor, const char *pszText)
{
    size_t lLeft = pszText ? strlen(pszText) : 0;
    while (lLeft) {
#if defined(_WIN32)
        const int lWritten = _write(iFileDescriptor, pszText, static_cast<unsigned>(lLeft));
#else
        const ssize_t lWritten = write(iFileDescriptor, pszText, lLeft);
#endif
        if (lWritten <= 0)
            return;
        pszText += lWritten;
        lLeft -= static_cast<size_t>(lWritten);
    }
}

void CrashContextSetScene(const char *pszScene)
{
    if (!pszScene)
        pszScene = "";
    if (SDL_strcmp(s_Context.szScene, pszScene) == 0)
        return;
    SDL_strlcpy(s_Context.szScene, pszScene, sizeof(s_Context.szScene));
    s_Context.bHeaderValid = false;
}

void CrashContextSetFrame(uint32 lFrame, float fTime)
{
    if (lFrame == s_Context.lFrame)
        return;
    s_Context.lFrame = lFrame;
    SDL_snprintf(s_Context.szHeader, sizeof(s_Context.szHeader), "context: scene \"%s\", frame %u, game time %.2f s\n",
        s_Context.szScene, lFrame, static_cast<double>(fTime));
    s_Context.bHeaderValid = true;
}

void CrashContextAdd(const char *pszFormat, ...)
{
    char szLine[CRASH_CONTEXT_LINE_SIZE];
    va_list Arguments;
    va_start(Arguments, pszFormat);
    SDL_vsnprintf(szLine, sizeof(szLine), pszFormat, Arguments);
    va_end(Arguments);
    SDL_strlcpy(s_Context.aLines[s_Context.lLine], szLine, CRASH_CONTEXT_LINE_SIZE);
    s_Context.lLine = (s_Context.lLine + 1) % CRASH_CONTEXT_LINES;
    if (s_Context.lCount < CRASH_CONTEXT_LINES)
        s_Context.lCount++;
}

void CrashContextWrite(int iFileDescriptor)
{
    if (s_Context.bHeaderValid) {
        WriteText(iFileDescriptor, s_Context.szHeader);
    } else {
        WriteText(iFileDescriptor, "context: scene \"");
        WriteText(iFileDescriptor, s_Context.szScene);
        WriteText(iFileDescriptor, "\"\n");
    }
    if (!s_Context.lCount)
        return;
    WriteText(iFileDescriptor, "recent actions (oldest first):\n");
    uint32 lStart = (s_Context.lLine + CRASH_CONTEXT_LINES - s_Context.lCount) % CRASH_CONTEXT_LINES;
    for (uint32 i = 0; i != s_Context.lCount; i++) {
        WriteText(iFileDescriptor, "  ");
        WriteText(iFileDescriptor, s_Context.aLines[(lStart + i) % CRASH_CONTEXT_LINES]);
        WriteText(iFileDescriptor, "\n");
    }
}
