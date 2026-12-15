#ifndef OPENBLOOD_PORT_MOBILE_FILEPICKER_H
#define OPENBLOOD_PORT_MOBILE_FILEPICKER_H

#include <SDL3/SDL.h>

#ifdef __cplusplus
extern "C" {
#endif
#if defined(SDL_PLATFORM_IOS)
#define IOS_SHARED_FOLDER_PREFIX "@files/"
void ShowIosSaveFolder(SDL_Window *window, SDL_DialogFileCallback callback);
bool IosSharedPath(const char *path);
void IosSaveFolderLabel(const char *token, char *label, size_t capacity);
char *IosReadProfile(const char *path, size_t limit, size_t *size, bool *missing, bool forUpdate);
bool IosWriteProfile(const char *path, const char *data, size_t size, bool backup);
bool IosDeleteProfile(const char *path);
void IosListProfiles(const char *path, SDL_EnumerateDirectoryCallback callback, void *context);
#endif
void ShowIosGameFile(SDL_Window *pWindow, SDL_DialogFileCallback pCallback);
#ifdef __cplusplus
}
#endif

#endif
