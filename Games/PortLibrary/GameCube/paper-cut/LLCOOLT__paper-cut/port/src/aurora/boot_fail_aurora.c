/* The message when the game dies before its first frame (port/include/port/boot_fail.h): the system's own box, no
 * GPU needed, shown by this program started again as a helper (or, with no graphics device at all, in the game's
 * own process). About 12 players saw "nothing happens" (#33, #45, #46, #108, #39, #83, Discord, Recompa). */
#include "port/boot_fail.h"
#include "port/build_id.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/gpu_start.h" /* PORT_EXIT_BOOT_FAIL */
#include "port/offscreen.h"
#include "port/platform.h"
#include "port/restart.h"
#include "port/settings.h"
#include "port/tr.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include <SDL3/SDL.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <signal.h>
#include <unistd.h>
#endif
#if defined(__APPLE__)
#include <mach-o/dyld.h>
#endif

static const char kDiscord[] = "discord.gg/qkSQuRPzcQ";
static const char kGitHub[] = "github.com/LLCOOLT/paper-cut/issues";

static char sUser[1024];
static int sLast; /* the last start died before its first frame */

/* the user folder as the game finds it: $TTYD_USER_DIR (portable mode sets it too), else Aurora's default */
static const char* userDir(const char* given) {
    const char* dir = given != NULL && given[0] != '\0' ? given : getenv("TTYD_USER_DIR");
    char* pref = NULL;
    size_t n;
    if (dir == NULL || dir[0] == '\0') {
        pref = SDL_GetPrefPath(NULL, "ttyd"); /* Aurora's default (its appName) */
        dir = pref;
    }
    snprintf(sUser, sizeof(sUser), "%s", dir != NULL ? dir : ".");
    SDL_free(pref);
    n = strlen(sUser);
    while (n > 1 && (sUser[n - 1] == '/' || sUser[n - 1] == '\\')) {
        sUser[--n] = '\0';
    }
    return sUser;
}

static void userFile(char* out, size_t size, const char* name) {
    snprintf(out, size, "%s/%s", sUser, name);
}

/* --- the next start --- */

void portBootFailStart(const char* userPath) {
    char now[1100], last[1100];
    userDir(userPath);
    userFile(now, sizeof(now), "boot_fail.txt");
    userFile(last, sizeof(last), "boot_fail_last.txt");
    if (SDL_GetPathInfo(now, NULL)) {
        SDL_RemovePath(last);
        if (SDL_RenamePath(now, last)) {
            sLast = 1;
        }
    }
    if (!sLast && portCrashReportFound() && portCrashReportLast() != NULL) {
        /* (a phone's or tablet's, which has no helper: its report says it) */
        char* text = (char*)SDL_LoadFile(portCrashReportLast(), NULL);
        if (text != NULL) {
            sLast = strstr(text, "\nwhen: starting, before the first frame") != NULL;
            SDL_free(text);
        }
    }
    if (sLast) {
        printf("[boot-fail] the last start ended before its first frame: Safe graphics is offered\n");
        fflush(stdout);
    }
}

int portBootFailedLast(void) {
    return sLast;
}

/* --- the box --- */

/* a line of the last crash report (crash_report.txt, this start's: the helper runs before the next start keeps it
 * as last_crash.txt) after its prefix, up to suffix or the line's end */
static int reportLine(const char* prefix, const char* suffix, char* out, size_t size) {
    char path[1100];
    char* text;
    const char* at;
    int found = 0;
    out[0] = '\0';
    userFile(path, sizeof(path), "crash_report.txt");
    text = (char*)SDL_LoadFile(path, NULL);
    if (text == NULL) {
        return 0;
    }
    at = strstr(text, prefix);
    if (at != NULL) {
        size_t n;
        const char* end;
        at += strlen(prefix);
        n = strcspn(at, "\r\n");
        end = suffix != NULL ? strstr(at, suffix) : NULL;
        if (end != NULL && (size_t)(end - at) < n) {
            n = (size_t)(end - at);
        }
        snprintf(out, size, "%.*s", (int)n, at);
        found = out[0] != '\0';
    }
    SDL_free(text);
    return found;
}

typedef struct {
    const char* kind;
    char api[64];
    char detail[420];
    int safeOn;
    int stallSecs;
} Failure;

static const char* T(const char* english, int local) {
    return local ? portTr(english) : english;
}

/* the message, in the menu language (local) or in English (the log) */
static void compose(const Failure* f, int local, char* out, size_t size) {
    char what[600], buf[600];
    size_t n = 0;
#define ADD(...)                                                                                                      \
    do {                                                                                                              \
        const int w_ = snprintf(out + n, n < size ? size - n : 0, __VA_ARGS__);                                       \
        n += w_ > 0 ? (size_t)w_ : 0;                                                                                 \
        if (n >= size) {                                                                                              \
            n = size - 1;                                                                                             \
        }                                                                                                             \
    } while (0)
    out[0] = '\0';
    if (strcmp(f->kind, "gpu-all") == 0) {
        snprintf(what, sizeof(what), "%s",
                 T("The graphics driver closed Paper Cut each time it started its graphics (Direct3D 12, Vulkan and "
                   "Direct3D 11).",
                   local));
    } else if (strcmp(f->kind, "stall") == 0) {
        snprintf(what, sizeof(what), T("Paper Cut's window hasn't opened: its graphics have been starting for over %d "
                                        "seconds.",
                                        local),
                 f->stallSecs);
    } else if (strcmp(f->kind, "nodevice") == 0) {
        snprintf(what, sizeof(what), "%s", T("Paper Cut found no graphics device it can draw with.", local));
    } else if (f->api[0] != '\0') {
        snprintf(what, sizeof(what), T("The graphics driver closed Paper Cut while it started %s.", local), f->api);
    } else if (f->detail[0] != '\0') {
        snprintf(what, sizeof(what), "%s", T("Paper Cut's graphics stopped while it started.", local));
    } else {
        snprintf(what, sizeof(what), "%s", T("Paper Cut closed while it started, before its window opened.", local));
    }
    ADD("%s\n", what);
    if (f->detail[0] != '\0') {
        ADD("(%s)\n", f->detail);
    }
    ADD("\n%s\n",
        f->safeOn ? T("Safe graphics is already on. Update the graphics driver (from the maker of your graphics card "
                      "or PC), then start Paper Cut again.",
                      local)
                  : T("Try Safe graphics: the least the graphics card is asked for. Updating the graphics driver (from "
                      "the maker of your graphics card or PC) can help too.",
                      local));
#if defined(__linux__) && !defined(__ANDROID__)
    if (strcmp(f->kind, "nodevice") == 0) {
        ADD("%s\n", T("On Linux without a GPU, install Mesa's software Vulkan (lavapipe) and libEGL.", local));
    }
#endif
    ADD("\nPaper Cut %s\n", portBuildVersion());
    snprintf(buf, sizeof(buf), T("The crash report and the log are in: %s", local), sUser);
    ADD("%s\n\n", buf);
    ADD("%s %s\n", T("Help on Discord:", local), kDiscord);
    ADD("%s %s", T("Report it on GitHub:", local), kGitHub);
#undef ADD
}

/* lines broken at about width columns (Windows' box doesn't wrap: a long line ran off the screen): at the line's
 * last space, or between any two letters in a line with none (Japanese, Chinese: their letters count twice) */
static void wrapText(const char* in, char* out, size_t size, int width) {
    size_t o = 0, lastSpace = (size_t)-1;
    int col = 0;
    for (; *in != '\0' && o + 2 < size; in++) {
        const unsigned char c = (unsigned char)*in;
        if (c == '\n') {
            out[o++] = '\n';
            lastSpace = (size_t)-1;
            col = 0;
            continue;
        }
        if ((c & 0xC0) != 0x80) { /* a letter's first byte */
            if (col >= width) {
                if (lastSpace != (size_t)-1 && c < 0xE3) { /* (before a CJK letter: there, not at an earlier space) */
                    size_t i;
                    out[lastSpace] = '\n';
                    col = 0;
                    for (i = lastSpace + 1; i < o; i++) {
                        const unsigned char b = (unsigned char)out[i];
                        col += (b & 0xC0) == 0x80 ? 0 : b >= 0xE3 ? 2 : 1;
                    }
                    lastSpace = (size_t)-1;
                } else {
                    out[o++] = '\n';
                    col = 0;
                }
            }
            col += c >= 0xE3 ? 2 : 1;
        }
        if (c == ' ') {
            lastSpace = o;
        }
        out[o++] = (char)c;
    }
    out[o] = '\0';
}

/* a button's text in the menu language */
static const char* buttonLabel(char* out, size_t size, const char* english) {
    snprintf(out, size, "%s", portTr(english));
    return out;
}

/* Windows: the Common Controls 6 the program's manifest doesn't ask for, made active here (the manifest Windows'
 * shell32 carries, resource 124), so SDL's box is the system's task dialog (buttons as wide as their text, the text
 * wrapped) rather than its own fallback, whose buttons are 88 pixels wide whatever their text ("pen the log fold") */
static void commonControls6(void) {
#ifdef _WIN32
    static int sDone;
    wchar_t dir[MAX_PATH];
    ACTCTXW ctx;
    HANDLE h;
    ULONG_PTR cookie;
    if (sDone) {
        return;
    }
    sDone = 1;
    if (GetSystemDirectoryW(dir, MAX_PATH) == 0) {
        return;
    }
    ZeroMemory(&ctx, sizeof(ctx));
    ctx.cbSize = sizeof(ctx);
    ctx.dwFlags = ACTCTX_FLAG_RESOURCE_NAME_VALID | ACTCTX_FLAG_ASSEMBLY_DIRECTORY_VALID;
    ctx.lpSource = L"shell32.dll";
    ctx.lpAssemblyDirectory = dir;
    ctx.lpResourceName = MAKEINTRESOURCEW(124);
    h = CreateActCtxW(&ctx);
    if (h != INVALID_HANDLE_VALUE) {
        ActivateActCtx(h, &cookie);
    }
#endif
}

/* settings.txt's safe_graphics=1 (its line replaced, or added): from the next start (safe_graphics.h) */
static int turnOnSafeGraphics(void) {
    char path[1100];
    size_t size = 0;
    char* text;
    FILE* f;
    const char* line;
    userFile(path, sizeof(path), "settings.txt");
    text = (char*)SDL_LoadFile(path, &size);
    f = portFileWriteOpen(path, "wb"); /* (to settings.txt.tmp, renamed over it once whole: a full disk keeps it) */
    if (f == NULL) {
        SDL_free(text);
        return 0;
    }
    for (line = text; line != NULL && *line != '\0';) {
        const size_t len = strcspn(line, "\n");
        const int nl = line[len] == '\n';
        if (strncmp(line, "safe_graphics=", 14) != 0) {
            fwrite(line, 1, len, f);
            fputc('\n', f);
        }
        line += len + (size_t)nl;
    }
    fputs("safe_graphics=1\n", f);
    SDL_free(text);
    return portFileWriteClose(f, path);
}

/* this program (an AppImage: the AppImage itself, a mount of its own) */
static int selfPath(char* out, size_t size) {
#ifdef _WIN32
    wchar_t wide[2048];
    const DWORD len = GetModuleFileNameW(NULL, wide, (DWORD)(sizeof(wide) / sizeof(wide[0])));
    if (len == 0 || len >= sizeof(wide) / sizeof(wide[0])) {
        return 0;
    }
    return WideCharToMultiByte(CP_UTF8, 0, wide, (int)len + 1, out, (int)size, NULL, NULL) > 0;
#elif defined(__APPLE__)
    uint32_t n = (uint32_t)size;
    return _NSGetExecutablePath(out, &n) == 0;
#elif defined(__linux__) && !defined(__ANDROID__)
    const char* appimage = getenv("APPIMAGE");
    ssize_t n;
    if (appimage != NULL && appimage[0] != '\0') {
        snprintf(out, size, "%s", appimage);
        return 1;
    }
    n = readlink("/proc/self/exe", out, size - 1);
    if (n <= 0) {
        return 0;
    }
    out[n] = '\0';
    return 1;
#else
    (void)out, (void)size;
    return 0;
#endif
}

/* the stalled game (stall: still running) ended */
static void endGame(unsigned long pid) {
    if (pid == 0) {
        return;
    }
#ifdef _WIN32
    {
        HANDLE h = OpenProcess(PROCESS_TERMINATE, FALSE, (DWORD)pid);
        if (h != NULL) {
            TerminateProcess(h, 1);
            WaitForSingleObject(h, 5000);
            CloseHandle(h);
        }
    }
#else
    kill((pid_t)pid, SIGKILL);
#endif
    printf("[boot-fail] the stalled start (process %lu) ended\n", pid);
    fflush(stdout);
}

static int inFlatpak(void) {
#if defined(__linux__) && !defined(__ANDROID__)
    return access("/.flatpak-info", F_OK) == 0;
#else
    return 0;
#endif
}

/* Safe graphics on, the game started again (a phone's or tablet's never runs this) */
static int restartSafe(const Failure* f, unsigned long pid) {
    char exe[2048];
    SDL_Environment* env = SDL_GetEnvironment();
    SDL_Process* process;
    const char* args[2];
    if (!turnOnSafeGraphics()) {
        printf("[boot-fail] settings.txt couldn't be written: Safe graphics for this start only\n");
        SDL_SetEnvironmentVariable(env, "TTYD_SAFE_GRAPHICS", "1", true);
    } else {
        printf("[boot-fail] Safe graphics on (settings.txt)\n");
    }
    fflush(stdout);
    /* (a test's crash or press was for the start that had it) */
    SDL_UnsetEnvironmentVariable(env, "TTYD_CRASH_TEST");
    SDL_UnsetEnvironmentVariable(env, "TTYD_BOOT_FAIL_PRESS");
    SDL_SetEnvironmentVariable(env, "TTYD_BOOT_FAIL_RESTARTED", f->kind, true);
    if (strcmp(f->kind, "stall") == 0 && inFlatpak()) {
        /* (the sandbox ends with the stalled game, this helper and anything it starts with it: the player starts
           it again) */
        if (!portOffscreen()) {
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Paper Cut",
                                     portTr("Safe graphics is on. Start Paper Cut again."), NULL);
        }
        endGame(pid);
        return 0;
    }
    if (strcmp(f->kind, "stall") == 0) {
        endGame(pid);
    }
    if (!selfPath(exe, sizeof(exe))) {
        printf("[boot-fail] this program's path is unknown: not started again\n");
        fflush(stdout);
        return PORT_EXIT_BOOT_FAIL;
    }
    args[0] = exe;
    args[1] = NULL;
    process = SDL_CreateProcess(args, false);
    if (process == NULL) {
        printf("[boot-fail] could not start %s: %s\n", exe, SDL_GetError());
        fflush(stdout);
        return PORT_EXIT_BOOT_FAIL;
    }
    printf("[boot-fail] started again with Safe graphics: %s\n", exe);
    portEndForStarted(process); /* (an AppImage's or a Flatpak's: a waiter holds its mount; never returns) */
    return 0;
}

int portBootFailRun(const char* kind, unsigned long pid, const char* detail) {
    Failure f;
    char english[2400], local[2400], path[1100], note[1300] = "";
    const char* press = getenv("TTYD_BOOT_FAIL_PRESS");
    const char* secs = getenv("TTYD_BOOT_STALL_SECS");
    FILE* log;
    memset(&f, 0, sizeof(f));
    f.kind = kind != NULL ? kind : "crash";
    userDir(NULL);
    /* the menu language as settings.txt has it (the tables are built in: nothing to load), else the computer's */
    portTrInit(sUser);
    (void)portTrLanguage(); /* (its setting declared) */
    {
        char value[16];
        snprintf(value, sizeof(value), "%d", portSettingsPeek(sUser, "menu_language", 0));
        portSettingsExtraSet("menu_language", value);
    }
    f.safeOn = getenv("TTYD_SAFE_GRAPHICS") != NULL ? atoi(getenv("TTYD_SAFE_GRAPHICS")) != 0
                                                     : portSettingsPeek(sUser, "safe_graphics", 0) != 0;
    f.stallSecs = secs != NULL && atoi(secs) > 0 ? atoi(secs) : 60;
    if (strcmp(f.kind, "crash") == 0) {
        reportLine("while starting the graphics API: ", " (the next", f.api, sizeof(f.api));
        reportLine("\nmessage: ", NULL, f.detail, sizeof(f.detail));
    } else if (detail != NULL) {
        snprintf(f.detail, sizeof(f.detail), "%s", detail);
    }
    compose(&f, 0, english, sizeof(english));
    compose(&f, 1, local, sizeof(local));
    /* the log: stdout and stderr (a handheld's PortMaster log, a terminal), and boot_fail.txt in the user folder */
    printf("[boot-fail] %s (menu language %d)\n%s\n", f.kind, portTrLanguage(), english);
    fflush(stdout);
    fprintf(stderr, "Paper Cut could not start:\n%s\n", english);
    userFile(path, sizeof(path), "boot_fail.txt");
    log = portFopen(path, "w");
    if (log != NULL) {
        fprintf(log, "Paper Cut could not start (%s, %ld)\n\n%s\n", f.kind, (long)time(NULL), english);
        fclose(log);
    }
    for (;;) {
        int button = 0;
        if (press != NULL && press[0] != '\0') {
            /* (tests: the box answered without showing it) */
            button = strcmp(press, "safe") == 0 ? 1 : strcmp(press, "folder") == 0 ? 2 : 3;
            printf("[boot-fail] pressed (test): %s\n", press);
            press = NULL;
        } else {
            char labels[3][160];
            const SDL_MessageBoxButtonData safeButtons[] = {
                {SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, 1, buttonLabel(labels[0], sizeof(labels[0]), "Try Safe graphics")},
                {0, 2, buttonLabel(labels[1], sizeof(labels[1]), "Open the log folder")},
                {SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, 3, buttonLabel(labels[2], sizeof(labels[2]), "Close")},
            };
            char joined[3800], text[4200];
            SDL_MessageBoxData box;
            snprintf(joined, sizeof(joined), "%s%s%s", local, note[0] != '\0' ? "\n\n" : "", note);
            wrapText(joined, text, sizeof(text), 72);
            commonControls6();
            memset(&box, 0, sizeof(box));
            box.flags = SDL_MESSAGEBOX_ERROR | SDL_MESSAGEBOX_BUTTONS_LEFT_TO_RIGHT;
            box.title = portTr("Paper Cut could not start");
            box.message = text;
            box.buttons = f.safeOn ? safeButtons + 1 : safeButtons;
            box.numbuttons = f.safeOn ? 2 : 3;
            if (!portShowMessageBox(&box, &button)) {
                /* (offscreen, or no way to show one: a handheld with no desktop) the log is all */
                printf("[boot-fail] no message box here: the text is in the log and boot_fail.txt\n");
                fflush(stdout);
                return PORT_EXIT_BOOT_FAIL;
            }
        }
        if (button == 1) {
            printf("[boot-fail] Try Safe graphics\n");
            fflush(stdout);
            return restartSafe(&f, pid);
        }
        if (button == 2) {
            char why[1200];
            printf("[boot-fail] Open the log folder: %s\n", sUser);
            fflush(stdout);
            snprintf(note, sizeof(note), "%s", portOpenFolder(sUser) ? "" : portOpenError(why, sizeof(why), sUser, true));
            continue; /* (the box again: Safe graphics is still to choose) */
        }
        printf("[boot-fail] closed\n");
        fflush(stdout);
        return PORT_EXIT_BOOT_FAIL; /* (its own status: what a launcher reading exit codes says, not a disc's) */
    }
}

/* Aurora's exit_without_graphics logs its text as an error before its own box: ours instead, then the same end */
int portBootFailAuroraLog(int level, const char* message, unsigned int len) {
    static const char kNoDevice[] = "found no graphics device it can draw with";
    char text[1200], detail[420] = "";
    const char* open;
    const char* close;
    if (level < 3 /* LOG_ERROR */ || message == NULL || !portCrashBooting()) {
        return 0;
    }
    snprintf(text, sizeof(text), "%.*s", (int)len, message);
    if (strstr(text, kNoDevice) == NULL) {
        return 0;
    }
    open = strrchr(text, '(');
    close = open != NULL ? strrchr(open, ')') : NULL;
    if (open != NULL && close != NULL) {
        snprintf(detail, sizeof(detail), "%.*s", (int)(close - open - 1), open + 1);
    }
    portCrashBootDone(); /* (nothing more to watch) */
    exit(portBootFailRun("nodevice", 0, detail));
}
