#ifndef OPENBLOOD_PORT_ENGINE_MODS__SDL_MODZIP_H
#define OPENBLOOD_PORT_ENGINE_MODS__SDL_MODZIP_H

#include "engine/system/_sdl/pczip.h"
#include "openblood/engine_types.h"
#include <SDL3/SDL.h>

struct SModPackage;

enum {
    // Largest file a package may hand out, unpacked (archive entries and files
    // of unpacked mod folders alike).
    MOD_PACKAGE_MAX_FILE_SIZE = ZIP_ARCHIVE_MAX_ENTRY_SIZE
};

// Opens a mod from either a .zip archive or an unpacked directory. Archives
// are read with ZipArchiveOpen (pczip.h): entries whose names are not plain
// relative paths, that use Zip64 or encryption, that declare sizes past
// MOD_PACKAGE_MAX_FILE_SIZE or past the archive, or that use a method other
// than stored or deflate are left out.
SModPackage *ModPackageOpen(const char *pszPath);
void ModPackageClose(SModPackage *pPackage);

bool ModPackageIsArchive(const SModPackage *pPackage);
const char *ModPackageRootPath(const SModPackage *pPackage);
bool ModPackageHasFile(const SModPackage *pPackage, const char *pszRelativePath);
bool ModPackageFileSize(const SModPackage *pPackage, const char *pszRelativePath, size_t *plSize);
// True when the package has at least one file under the folder pszPrefix
// (for example "assets/textures/").
bool ModPackageHasPrefix(const SModPackage *pPackage, const char *pszPrefix);

// Reads a file from the package into a newly SDL_malloc'd buffer with a trailing
// NUL byte (not included in *plSize). Caller frees with SDL_free. Fails, rather
// than returning partial data, when an entry inflates to any other size than
// it declares.
void *ModPackageReadFile(const SModPackage *pPackage, const char *pszRelativePath, size_t *plSize);

// Normalises a package-relative path: separators become '/', empty components
// are dropped, and a component that is empty after normalisation, holds a
// control character or ':', or ends in '.' or ' ' (which covers "." and ".."
// and the names Windows trims to them) makes the path invalid.
bool ModPackageNormalizePath(const char *pszIn, char *pszOut, size_t lOutSize);

#endif
