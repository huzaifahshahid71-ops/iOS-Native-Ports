#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_WEBFILESDL_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_WEBFILESDL_H

#include <SDL3/SDL.h>

#if defined(SDL_PLATFORM_EMSCRIPTEN)
// The browser's file picker. The picked file is read through SDL_IOFromFile at
// the /web path pDone is given. The game ZIP is kept for later visits where the
// browser allows it (WebRestoreGameFile); other files last only for the page.
void WebShowOpenGameDialog(SDL_DialogFileCallback pDone);
// pszAccept is an <input accept> list, or "" for any file.
void WebShowOpenFileDialog(SDL_DialogFileCallback pDone, const char *pszAccept);
// Opens the game ZIP picked on an earlier visit when pszPath is its /web path,
// first asking for access with a click if the browser wants one.
bool WebRestoreGameFile(const char *pszPath);
// Whether pszPath is a picked file that is open in this page.
bool WebFileKnown(const char *pszPath);
#endif

#endif
