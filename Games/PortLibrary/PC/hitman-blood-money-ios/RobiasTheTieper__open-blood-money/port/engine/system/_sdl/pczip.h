#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCZIP_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCZIP_H

#include "engine/system/_sdl/disc.h"
#include <stddef.h>

bool PcZipSource(const char *pszPath);
// Indexes the archive and returns its cache root, or "" for an invalid archive.
const char *PcZipRoot(const char *pszSource);
bool PcZipList(const char *pszFolder, DiscDirectoryCallback pCallback, void *pUserData);
// Finds a path (including virtual directories) under the active archive.
// File paths returned to a caller have been materialized and CRC-checked.
bool PcInstallFind(const char *pszFolder, const char *pszPattern, char *pszPath, size_t lPathSize);
void PcZipClose();

// The port's own zip reader, for the archives it opens by path: mod packages
// (modzip.h), the scene zips of a PC installation (a folder, or the files
// PcInstallFind extracts from an installation zip) and the disc's scene
// archives. The installation zip itself can be Zip64 and goes through minizip
// above.
enum {
    // Largest entry an archive hands out, unpacked.
    ZIP_ARCHIVE_MAX_ENTRY_SIZE = 256 << 20,
    // Deflate cannot expand data more than 1032 to 1; an entry declaring a
    // larger ratio is lying about its size.
    ZIP_ARCHIVE_MAX_RATIO = 1032
};

struct SZipArchive;

// Indexes the archive at pszPath, or returns 0 when it is missing, is not a
// zip or is a Zip64 archive. Directory entries are left out, and so are
// entries whose names are not plain relative paths (ModPackageNormalizePath),
// that use Zip64 or encryption, that declare sizes past
// ZIP_ARCHIVE_MAX_ENTRY_SIZE or past the archive, or that use a method other
// than stored or deflate. The file is opened again for each read.
SZipArchive *ZipArchiveOpen(const char *pszPath);
void ZipArchiveClose(SZipArchive *pZip);
uint32 ZipArchiveCount(const SZipArchive *pZip);
// An entry's name, normalised to '/' separators, and its unpacked size.
const char *ZipArchiveName(const SZipArchive *pZip, uint32 lIndex);
uint32 ZipArchiveSize(const SZipArchive *pZip, uint32 lIndex);
// The first entry named pszName, ignoring case, or -1.
int32 ZipArchiveFind(const SZipArchive *pZip, const char *pszName);
// The first entry whose name ends in pszSuffix (".TEX"), ignoring case, or -1.
int32 ZipArchiveFindSuffix(const SZipArchive *pZip, const char *pszSuffix);
// Reads an entry into a newly SDL_malloc'd buffer with a trailing NUL byte (not
// included in *plSize); free it with SDL_free. Fails, rather than returning
// partial data, when the entry inflates to any other size than it declares.
void *ZipArchiveRead(const SZipArchive *pZip, uint32 lIndex, size_t *plSize);
// Opens pszPath, reads its first entry whose name ends in pszSuffix and closes
// it again: the entry's data as ZipArchiveRead returns it, or 0.
uint8 *ZipReadMember(const char *pszPath, const char *pszSuffix, uint32 *plSize);

#endif
