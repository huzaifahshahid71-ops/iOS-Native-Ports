/* Portable mode (docs/PORTABLE.md): with a file named portable.txt beside the
 * program, its settings, saves, mods and caches live beside it too, in User
 * and Cache, instead of the system's folder for app data. Read once at the
 * start, before anything else: the user folder is $TTYD_USER_DIR from there
 * on (the port reads that everywhere), set only when it isn't set already.
 * "Beside the program": the folder of the .exe on Windows, of the AppImage
 * (or the binary) on Linux, of the .app on macOS. Phones have no such place. */
#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_iostream.h>
#include <SDL3/SDL_stdinc.h>
#include "port/file_pc.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h> /* MultiByteToWideChar: the log's UTF-8 path */
#else
#include <unistd.h> /* dup2 */
#endif
#ifdef __APPLE__
#include <TargetConditionals.h>
#endif

#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE) || defined(__EMSCRIPTEN__)
#define PORTABLE_NONE 1
#endif

static char sDir[1024]; /* the folder beside the program, with a trailing slash ("" when none) */
static int sActive;

/* path's folder (its last separator kept), in place */
static void cutToFolder(char* path) {
    char* slash = strrchr(path, '/');
    char* back = strrchr(path, '\\');
    if (back != NULL && (slash == NULL || back > slash)) {
        slash = back;
    }
    if (slash != NULL) {
        slash[1] = '\0';
    }
}

static void findDir(void) {
#ifndef PORTABLE_NONE
    const char* appImage = getenv("APPIMAGE");
    const char* test = getenv("TTYD_PORTABLE_BASE");
    const char* base;
    if (test != NULL && test[0] != '\0') {
        /* tests: this folder stands for the program's (testpass's "portable" scenarios, which can't put
         * a portable.txt beside a shared build) */
        size_t n;
        snprintf(sDir, sizeof(sDir) - 1, "%s", test);
        n = strlen(sDir);
        if (sDir[n - 1] != '/' && sDir[n - 1] != '\\') {
            sDir[n] = '/';
            sDir[n + 1] = '\0';
        }
        return;
    }
    if (appImage != NULL && appImage[0] != '\0') {
        snprintf(sDir, sizeof(sDir), "%s", appImage);
        cutToFolder(sDir);
        return;
    }
    base = SDL_GetBasePath();
    if (base == NULL) {
        return;
    }
    snprintf(sDir, sizeof(sDir), "%s", base);
#if defined(__APPLE__)
    {
        /* .../Paper Cut.app/Contents/Resources/: the .app's folder */
        char* app = strstr(sDir, ".app/");
        if (app != NULL) {
            app[4] = '\0';
            cutToFolder(sDir);
        }
    }
#endif
#endif
}

const char* portPortableDir(void) { return sDir; }
int portPortableActive(void) { return sActive; }

/* a UTF-8 path (SDL_GetBasePath's) for getenv, the OS environment a restarted or updated copy inherits
 * (the wide value on Windows: port/file_pc.h), and SDL's own copy (SDL_getenv, which SDL_CreateProcess
 * passes on) in case SDL took it already */
static void setEnv(const char* name, const char* value) {
    portSetEnvUtf8(name, value);
    SDL_SetEnvironmentVariable(SDL_GetEnvironment(), name, value, true);
}

/* RecompLauncher's one folder for what the game writes ($RECOMPLAUNCHER_DATA, its {data}: recomplauncher.json),
 * which it moves, backs up and keeps through its updates: the user folder (User) and the caches (cache) in it,
 * as portable mode's beside the program. It wins over portable.txt (under it on Linux, the program's folder is
 * the unpacked AppImage's usr/bin, replaced by each update): portable mode isn't offered then. 1 when set. */
static int launcherData(void) {
#ifdef PORTABLE_NONE
    return 0;
#else
    const char* data = getenv("RECOMPLAUNCHER_DATA");
    const char* env;
    const char* sep;
    char path[1100];
    size_t n;
    if (data == NULL || data[0] == '\0') {
        return 0;
    }
    n = strlen(data);
    sep = data[n - 1] == '/' || data[n - 1] == '\\' ? "" : "/";
    env = getenv("TTYD_USER_DIR");
    if (env == NULL || env[0] == '\0') {
        snprintf(path, sizeof(path), "%s%sUser", data, sep);
        SDL_CreateDirectory(path);
        setEnv("TTYD_USER_DIR", path);
    }
    env = getenv("TTYD_CACHE_DIR");
    if (env == NULL || env[0] == '\0') {
        snprintf(path, sizeof(path), "%s%scache", data, sep);
        SDL_CreateDirectory(path);
        setEnv("TTYD_CACHE_DIR", path);
    }
    return 1;
#endif
}

void portPortableInit(void) {
    char path[1100];
    SDL_PathInfo info;
    const char* env;
    if (launcherData()) {
        return; /* (no folder beside the program: Saves > Portable mode only says where the saves are) */
    }
    findDir();
    if (sDir[0] == '\0') {
        return;
    }
    snprintf(path, sizeof(path), "%sportable.txt", sDir);
    if (!SDL_GetPathInfo(path, &info) || info.type != SDL_PATHTYPE_FILE) {
        return;
    }
    sActive = 1;
    env = getenv("TTYD_USER_DIR"); /* (read once: two calls can differ) */
    if (env == NULL || env[0] == '\0') {
        snprintf(path, sizeof(path), "%sUser", sDir);
        SDL_CreateDirectory(path);
        setEnv("TTYD_USER_DIR", path);
    }
    env = getenv("TTYD_CACHE_DIR");
    if (env == NULL || env[0] == '\0') {
        snprintf(path, sizeof(path), "%sCache", sDir);
        SDL_CreateDirectory(path);
        setEnv("TTYD_CACHE_DIR", path);
    }
}

#ifndef PORTABLE_NONE
static int byName(const void* a, const void* b) {
    return strcmp(*(char* const*)a, *(char* const*)b);
}
#endif

/* Under RecompLauncher ($RECOMPLAUNCHER=1 with $RECOMPLAUNCHER_DATA): this run's output (stdout and stderr, every
 * line the game logs) into logs/papercut-<date>_<time>.log in the launcher's data folder, the last
 * PORT_LAUNCHER_LOGS runs kept. The launcher shows the newest .log there and sends it with a crash report
 * (recomplauncher.json's "logs" folder). Started otherwise, nothing changes: the output stays where it was. */
#define PORT_LAUNCHER_LOGS 5
static char sLauncherLog[1200]; /* this run's log file, "" none (portLauncherLogPath: a report file's log) */
const char* portLauncherLogPath(void) {
    return sLauncherLog;
}
void portLauncherLogsStart(void) {
#ifndef PORTABLE_NONE
    const char* launcher = getenv("RECOMPLAUNCHER");
    const char* data = getenv("RECOMPLAUNCHER_DATA");
    char dir[1100], path[1200], stamp[32];
    char** names;
    int count = 0, i, n;
    size_t len;
    time_t now = time(NULL);
    struct tm when;
    if (launcher == NULL || strcmp(launcher, "1") != 0 || data == NULL || data[0] == '\0') {
        return;
    }
    len = strlen(data);
    snprintf(dir, sizeof(dir), "%s%slogs", data, data[len - 1] == '/' || data[len - 1] == '\\' ? "" : "/");
    SDL_CreateDirectory(dir);
    /* the oldest gone, room for this run's (the names sort by their time) */
    names = SDL_GlobDirectory(dir, "papercut-*.log", 0, &count);
    if (names != NULL) {
        qsort(names, (size_t)count, sizeof(char*), byName);
        for (i = 0; i < count - (PORT_LAUNCHER_LOGS - 1); i++) {
            snprintf(path, sizeof(path), "%s/%s", dir, names[i]);
            portRemove(path);
        }
        SDL_free(names);
    }
#ifdef _WIN32
    localtime_s(&when, &now);
#else
    localtime_r(&now, &when);
#endif
    strftime(stamp, sizeof(stamp), "%Y-%m-%d_%H-%M-%S", &when);
    snprintf(path, sizeof(path), "%s/papercut-%s.log", dir, stamp);
    for (n = 2; portPathKind(path) != 0 && n < 100; n++) {
        /* (a restart within the same second: its own file, after the first by name) */
        snprintf(path, sizeof(path), "%s/papercut-%s_%02d.log", dir, stamp, n);
    }
    fflush(stdout);
    fflush(stderr);
#ifdef _WIN32
    {
        wchar_t wide[1200];
        if (MultiByteToWideChar(CP_UTF8, 0, path, -1, wide, (int)(sizeof(wide) / sizeof(wide[0]))) == 0 ||
            _wfreopen(wide, L"a", stdout) == NULL) {
            return;
        }
        _wfreopen(wide, L"a", stderr); /* (both appending: each write at the file's end, the lines in order) */
    }
#else
    if (freopen(path, "a", stdout) == NULL) {
        return;
    }
    dup2(fileno(stdout), fileno(stderr));
#endif
    snprintf(sLauncherLog, sizeof(sLauncherLog), "%s", path);
    printf("[log] Paper Cut's output for RecompLauncher: %s\n", path);
    fflush(stdout);
#endif
}
