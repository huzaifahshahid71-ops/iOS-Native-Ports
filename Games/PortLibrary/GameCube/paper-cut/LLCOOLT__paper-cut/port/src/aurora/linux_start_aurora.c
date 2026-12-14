/* What a start on Linux found: the package, the session, the display sockets, the GPU and its Vulkan drivers,
 * then the video driver, the window, the adapter and the first frame (port/include/port/linux_start.h). */
#include "port/linux_start.h"

#if defined(__linux__) && !defined(__ANDROID__)
#include "port/build_id.h"
#include "port/file_pc.h"
#include "port/flight.h"

#include <dirent.h>
#include <dlfcn.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include <SDL3/SDL.h>
#include <aurora/aurora.h>

static FILE* sFile;
static int sAuroraLines; /* Aurora's lines written to the file (a bound: a broken start can repeat one) */

/* one "[linux] ..." line: to the log and the file, written through */
static void say(const char* format, ...) {
    char text[1024];
    va_list ap;
    va_start(ap, format);
    vsnprintf(text, sizeof(text), format, ap);
    va_end(ap);
    printf("[linux] %s\n", text);
    fflush(stdout);
    if (sFile != NULL) {
        fprintf(sFile, "%s\n", text);
        fflush(sFile);
    }
}

static const char* env(const char* name) {
    const char* v = getenv(name);
    return v != NULL ? v : "(unset)";
}

static int exists(const char* path) {
    struct stat st;
    return stat(path, &st) == 0;
}

/* a key's value in /.flatpak-info (the sandbox's own description), "" when it isn't there */
static void flatpakInfo(const char* key, char* out, size_t size) {
    char line[512];
    const size_t n = strlen(key);
    FILE* f = fopen("/.flatpak-info", "r");
    out[0] = '\0';
    if (f == NULL) {
        return;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        if (strncmp(line, key, n) == 0 && line[n] == '=') {
            line[strcspn(line, "\r\n")] = '\0';
            snprintf(out, size, "%s", line + n + 1);
            break;
        }
    }
    fclose(f);
}

/* the Vulkan drivers' manifests (ICDs) the loader would find: $VK_DRIVER_FILES / $VK_ICD_FILENAMES, else
 * <each of XDG_CONFIG_DIRS, /etc, XDG_DATA_DIRS (a Flatpak's GL extension adds its own)>/vulkan/icd.d */
static void vulkanDrivers(char* out, size_t size) {
    const char* forced = getenv("VK_DRIVER_FILES") != NULL ? getenv("VK_DRIVER_FILES") : getenv("VK_ICD_FILENAMES");
    char dirs[2048];
    char* save = NULL;
    char* dir;
    size_t used = 0;
    out[0] = '\0';
    if (forced != NULL) {
        snprintf(out, size, "set by the environment: %s", forced);
        return;
    }
    snprintf(dirs, sizeof(dirs), "%s:/etc/xdg:/etc:%s:/usr/local/share:/usr/share",
             getenv("XDG_CONFIG_DIRS") != NULL ? getenv("XDG_CONFIG_DIRS") : "",
             getenv("XDG_DATA_DIRS") != NULL ? getenv("XDG_DATA_DIRS") : "");
    for (dir = strtok_r(dirs, ":", &save); dir != NULL; dir = strtok_r(NULL, ":", &save)) {
        char path[1100];
        char** names;
        int count = 0, i;
        if (dir[0] == '\0') {
            continue;
        }
        snprintf(path, sizeof(path), "%s/vulkan/icd.d", dir);
        names = SDL_GlobDirectory(path, "*.json", 0, &count);
        for (i = 0; names != NULL && i < count && used + 2 < size; i++) {
            /* (the same folder can come twice: each name once) */
            if (strstr(out, names[i]) == NULL) {
                const int w = snprintf(out + used, size - used, "%s%s", used > 0 ? ", " : "", names[i]);
                used = w < 0 ? used : (used + (size_t)w >= size ? size - 1 : used + (size_t)w);
            }
        }
        SDL_free(names);
    }
    if (used == 0) {
        snprintf(out, size, "none found (no Vulkan driver: Vulkan can't start)");
    }
}

/* A handheld (PortMaster's script sets TTYD_HANDHELD): video started once and stopped before Aurora's start;
 * when no driver starts, each of SDL's drivers alone with its error, the libraries they load and the display
 * devices. Aurora's own failure says only "No available video device" (#108: every driver failed, which one
 * why unknown). */
static void videoProbe(void) {
    static const char* const kLibs[] = {"libdrm.so.2",  "libgbm.so.1",            "libEGL.so.1",       "libGLESv2.so.2",
                                        "libudev.so.1", "libwayland-client.so.0", "libxkbcommon.so.0", "libX11.so.6"};
    char text[512] = "";
    size_t i;
    int n;
    SDL_LogPriority videoLog;
    DIR* dri;
    if (SDL_InitSubSystem(SDL_INIT_VIDEO)) {
        say("video: %s starts (SDL_VIDEO_DRIVER=%s)", SDL_GetCurrentVideoDriver(), env("SDL_VIDEO_DRIVER"));
        SDL_QuitSubSystem(SDL_INIT_VIDEO);
        return;
    }
    say("video: NO driver starts (SDL_VIDEO_DRIVER=%s): %s", env("SDL_VIDEO_DRIVER"), SDL_GetError());
    /* (a driver that fails says only "<name> not available": SDL's own video messages, which name the device or
     * library, go to the output and log.txt with it while each is tried) */
    videoLog = SDL_GetLogPriority(SDL_LOG_CATEGORY_VIDEO);
    SDL_SetLogPriority(SDL_LOG_CATEGORY_VIDEO, SDL_LOG_PRIORITY_DEBUG);
    for (n = 0; n < SDL_GetNumVideoDrivers(); n++) {
        const char* name = SDL_GetVideoDriver(n);
        if (name == NULL || strcmp(name, "dummy") == 0 || strcmp(name, "offscreen") == 0) {
            continue;
        }
        SDL_SetHintWithPriority(SDL_HINT_VIDEO_DRIVER, name, SDL_HINT_OVERRIDE);
        if (SDL_InitSubSystem(SDL_INIT_VIDEO)) {
            say("  video driver %s: starts alone", name);
            SDL_QuitSubSystem(SDL_INIT_VIDEO);
        } else {
            say("  video driver %s: %s", name, SDL_GetError());
        }
    }
    SDL_SetLogPriority(SDL_LOG_CATEGORY_VIDEO, videoLog);
    SDL_ResetHint(SDL_HINT_VIDEO_DRIVER); /* (back to the environment's) */
    for (i = 0; i < sizeof(kLibs) / sizeof(kLibs[0]); i++) {
        void* h = dlopen(kLibs[i], RTLD_LAZY | RTLD_LOCAL);
        const char* why = h == NULL ? dlerror() : NULL;
        say("  %s: %s", kLibs[i], h != NULL ? "found" : why != NULL ? why : "not found");
        if (h != NULL) {
            dlclose(h);
        }
    }
    dri = opendir("/dev/dri");
    if (dri != NULL) {
        struct dirent* e;
        while ((e = readdir(dri)) != NULL) {
            char node[300];
            const size_t at = strlen(text);
            if (e->d_name[0] == '.') {
                continue;
            }
            snprintf(node, sizeof(node), "/dev/dri/%s", e->d_name);
            snprintf(text + at, sizeof(text) - at, "%s%s%s", at > 0 ? ", " : "", e->d_name,
                     access(node, R_OK | W_OK) == 0 ? "" : " (no access)");
        }
        closedir(dri);
    }
    say("  /dev/dri: %s", dri != NULL ? (text[0] ? text : "empty") : "none");
}

void portLinuxStartBegin(const char* userPath) {
    char* pref = NULL;
    const char* dir = userPath;
    char path[1100], last[1100], text[512], exe[512];
    const char* display = getenv("DISPLAY");
    const char* wayland = getenv("WAYLAND_DISPLAY");
    const char* runtimeDir = getenv("XDG_RUNTIME_DIR");
    const char* desktop = getenv("XDG_CURRENT_DESKTOP");
    const int flatpak = access("/.flatpak-info", F_OK) == 0;
    const int gamescope = (desktop != NULL && SDL_strcasecmp(desktop, "gamescope") == 0) ||
                          getenv("GAMESCOPE_WAYLAND_DISPLAY") != NULL;
    const int gameMode = getenv("SteamGamepadUI") != NULL && atoi(getenv("SteamGamepadUI")) != 0;
    char gpus[160] = "";
    int n;
    ssize_t len;
    if (getenv("TTYD_WAIT_FOR_PID") != NULL) {
        return; /* (the waiter a restart leaves: not a start) */
    }
    if (dir == NULL) {
        pref = SDL_GetPrefPath(NULL, "ttyd"); /* Aurora's default (its appName) */
        dir = pref;
    }
    if (dir != NULL && dir[0] != '\0') {
        const size_t dl = strlen(dir);
        const char* sep = dir[dl - 1] == '/' ? "" : "/";
        snprintf(path, sizeof(path), "%s%sstart_linux.txt", dir, sep);
        snprintf(last, sizeof(last), "%s%sstart_linux_last.txt", dir, sep);
        SDL_CreateDirectory(dir);
        rename(path, last); /* (none the first time) */
        sFile = portFopen(path, "w");
    }
    SDL_free(pref);

    len = readlink("/proc/self/exe", exe, sizeof(exe) - 1);
    exe[len > 0 ? len : 0] = '\0';
    say("Paper Cut %s, %s (pid %d)", portBuildVersion(), exe, (int)getpid());
    if (flatpak) {
        char runtime[160], version[64];
        flatpakInfo("runtime", runtime, sizeof(runtime));
        flatpakInfo("flatpak-version", version, sizeof(version));
        say("package: Flatpak %s (%s), runtime %s", env("FLATPAK_ID"), version[0] ? version : "?",
            runtime[0] ? runtime : "?");
    } else if (getenv("APPIMAGE") != NULL) {
        say("package: AppImage %s", getenv("APPIMAGE"));
    } else {
        say("package: none (the zip, or built here)");
    }
    say("session: %s, desktop %s; DISPLAY=%s WAYLAND_DISPLAY=%s; SDL_VIDEO_DRIVER=%s SDL_VIDEODRIVER=%s",
        env("XDG_SESSION_TYPE"), env("XDG_CURRENT_DESKTOP"), env("DISPLAY"), env("WAYLAND_DISPLAY"),
        env("SDL_VIDEO_DRIVER"), env("SDL_VIDEODRIVER"));
    say("steam: %s%s; SteamAppId=%s SteamGameId=%s SteamDeck=%s; gamescope %s (GAMESCOPE_WAYLAND_DISPLAY=%s)",
        gameMode ? "Game Mode" : getenv("SteamGameId") != NULL ? "started by Steam" : "not started by Steam",
        flatpak && getenv("SteamGameId") == NULL && getenv("SteamAppId") == NULL
            ? " (a Flatpak sees Steam's variables only when Steam passes them on)"
            : "",
        env("SteamAppId"), env("SteamGameId"), env("SteamDeck"), gamescope ? "yes" : "no",
        env("GAMESCOPE_WAYLAND_DISPLAY"));
    /* the display sockets this program can reach (a sandbox without them has no window) */
    if (display != NULL && display[0] == ':') {
        snprintf(text, sizeof(text), "/tmp/.X11-unix/X%d", atoi(display + 1));
        say("X11: %s %s", text, exists(text) ? "reachable" : "MISSING (no X11 window possible)");
    } else {
        say("X11: no local DISPLAY");
    }
    if (runtimeDir != NULL) {
        snprintf(text, sizeof(text), "%s/%s", runtimeDir, wayland != NULL ? wayland : "wayland-0");
        say("Wayland: %s %s", text, exists(text) ? "reachable" : "not there");
    } else {
        say("Wayland: no XDG_RUNTIME_DIR");
    }
    /* the GPU's device nodes */
    for (n = 128; n < 136; n++) {
        snprintf(text, sizeof(text), "/dev/dri/renderD%d", n);
        if (exists(text)) {
            const size_t at = strlen(gpus);
            snprintf(gpus + at, sizeof(gpus) - at, "%srenderD%d%s", at > 0 ? ", " : "", n,
                     access(text, R_OK | W_OK) == 0 ? "" : " (no access)");
        }
    }
    say("GPU devices: %s", gpus[0] ? gpus : "none in /dev/dri (no GPU in reach: software drawing only)");
    {
        void* vk = dlopen("libvulkan.so.1", RTLD_NOW | RTLD_LOCAL);
        char drivers[700];
        vulkanDrivers(drivers, sizeof(drivers));
        say("Vulkan: loader %s; drivers: %s", vk != NULL ? "found" : "NOT FOUND (libvulkan.so.1)", drivers);
        if (vk != NULL) {
            dlclose(vk);
        }
    }
    portFlightMark("linux: %s, %s, %s, gpu %s", flatpak ? "Flatpak" : getenv("APPIMAGE") != NULL ? "AppImage" : "plain",
                   gameMode ? "Steam Game Mode" : gamescope ? "gamescope" : env("XDG_SESSION_TYPE"),
                   display != NULL ? "X11" : wayland != NULL ? "Wayland only" : "no display", gpus[0] ? gpus : "none");
    if (getenv("TTYD_HANDHELD") != NULL) {
        videoProbe();
    }
}

void portLinuxStartAuroraLog(int level, const char* message, unsigned int len) {
    static const char* const kNames[] = {"debug", "info", "warning", "error", "fatal"};
    /* while starting: the adapter Aurora asked for and got, and every warning or error */
    if (sFile == NULL || sAuroraLines >= 40 || level < 1 || level > 4) {
        return;
    }
    if (level >= 2 || (len >= 16 && (strncmp(message, "Graphics adapter", 16) == 0 ||
                                      strncmp(message, "Requesting adapter", 18) == 0))) {
        sAuroraLines++;
        fprintf(sFile, "aurora %s: %.*s\n", kNames[level], (int)len, message);
        fflush(sFile);
    }
}

void portLinuxStartVideo(void) {
    SDL_Window* w = aurora_get_window();
    int width = 0, height = 0;
    if (getenv("TTYD_WAIT_FOR_PID") != NULL) {
        return;
    }
    if (w != NULL) {
        SDL_GetWindowSizeInPixels(w, &width, &height);
    }
    say("video: SDL's %s driver; window %s (%dx%d)", SDL_GetCurrentVideoDriver() != NULL ? SDL_GetCurrentVideoDriver()
                                                                                          : "(none: video didn't start)",
        w != NULL ? "made" : "NOT made", width, height);
    portFlightMark("linux: video %s", SDL_GetCurrentVideoDriver() != NULL ? SDL_GetCurrentVideoDriver() : "none");
}

void portLinuxStartFirstFrame(const char* api) {
    if (sFile == NULL) {
        return;
    }
    say("first frame drawn with %s: started", api);
    fclose(sFile);
    sFile = NULL;
}
#else
typedef int portLinuxStartNone; /* (not Linux: nothing) */
#endif
