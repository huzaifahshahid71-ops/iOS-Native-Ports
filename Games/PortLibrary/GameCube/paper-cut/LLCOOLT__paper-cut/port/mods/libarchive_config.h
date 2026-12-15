/* libarchive's configuration for Paper Cut's RAR reading (port/settings/features/mods_archive.cpp), given as
 * PLATFORM_CONFIG_H: only its reader core and the RAR/RAR5 formats are built (CMakeLists.txt, TTYD_RAR), on every
 * target, with no compression libraries, crypto, ACLs, xattrs or iconv. Standard C plus the few POSIX calls
 * every target's C library has; libarchive's own configure isn't run (it would probe each platform). */
#ifndef PAPERCUT_LIBARCHIVE_CONFIG_H
#define PAPERCUT_LIBARCHIVE_CONFIG_H

#define HAVE_ERRNO_H 1
#define HAVE_INTTYPES_H 1
#define HAVE_LIMITS_H 1
#define HAVE_STDINT_H 1
#define HAVE_STDLIB_H 1
#define HAVE_STRING_H 1
#define HAVE_SYS_STAT_H 1
#define HAVE_SYS_TYPES_H 1
#define HAVE_WCHAR_H 1
#define HAVE_FCNTL_H 1
#define HAVE_CTYPE_H 1
#define HAVE_TIME_H 1

#define HAVE_DECL_INT32_MAX 1
#define HAVE_DECL_INT32_MIN 1
#define HAVE_DECL_INT64_MAX 1
#define HAVE_DECL_INT64_MIN 1
#define HAVE_DECL_INTMAX_MAX 1
#define HAVE_DECL_INTMAX_MIN 1
#define HAVE_DECL_SIZE_MAX 1
#define HAVE_DECL_UINT32_MAX 1
#define HAVE_DECL_UINT64_MAX 1
#define HAVE_DECL_UINTMAX_MAX 1

#define HAVE_EILSEQ 1
#define HAVE_WCSCPY 1
#define HAVE_WCSLEN 1
#define HAVE_WMEMCMP 1
#define HAVE_WMEMCPY 1
#define HAVE_WMEMMOVE 1
#define HAVE_WCTOMB 1
#define HAVE_WCRTOMB 1
#define HAVE_MBRTOWC 1

#if defined(_WIN32)
#define HAVE_LOCALTIME_S 1
#define HAVE_DECL_SSIZE_MAX 0
#define HAVE_BCRYPT_H 1
/* (the POSIX types Windows lacks, as libarchive's own CMake defines them there) */
#define gid_t short
#define id_t short
#define mode_t unsigned short
#define uid_t short
#define pid_t int
#if defined(_WIN64)
#define ssize_t int64_t
#else
#define ssize_t long
#endif
#else
#define HAVE_UNISTD_H 1
#define HAVE_DECL_SSIZE_MAX 1
#define HAVE_LOCALTIME_R 1
#define HAVE_MKSTEMP 1
#define HAVE_DIRENT_H 1
#define HAVE_SYS_TIME_H 1
#endif

/* (the reader's own 64-bit types; every target has them) */
#define HAVE_INTMAX_T 1
#define HAVE_UINTMAX_T 1
#define HAVE_INT16_T 1
#define HAVE_INT32_T 1
#define HAVE_INT64_T 1
#define HAVE_UINT8_T 1
#define HAVE_UINT16_T 1
#define HAVE_UINT32_T 1
#define HAVE_UINT64_T 1

#endif
