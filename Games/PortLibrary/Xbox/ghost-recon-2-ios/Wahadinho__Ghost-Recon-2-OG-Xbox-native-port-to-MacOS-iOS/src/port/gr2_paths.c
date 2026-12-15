#include <dirent.h>
/**
 * Ghost Recon 2 port - where things live, and running without a launcher.
 *
 * The exe runs on its own (double click, a shortcut): what the .bat
 * launchers used to set are now defaults here, and the working directory
 * is the exe's, so the game data is found in <exe dir>\game whatever
 * started it. A variable already set (by a launcher, a test script) wins.
 *
 * Everything the port writes goes to the title's own folder,
 * %LOCALAPPDATA%\GhostRecon2 -- one per title, so Summit Strike gets its
 * own:
 *   SaveData\      the console's hard disk: saves (UDATA), caches, images
 *   shadercache\   SPIR-V and pipeline caches (vk_glsl.c, vk_backend.c)
 *   gr2.ini        the options menu's settings (port_settings.c)
 *   logs\          ghostrecon2.log (when no console or redirect catches
 *                  stderr; the previous one as .old) and xbox_kernel.log
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include <shlobj.h>

static char s_data[MAX_PATH];

/* %LOCALAPPDATA%\GhostRecon2, created on first use. */
const char *gr2_data_dir(void)
{
    if (!s_data[0]) {
        char base[MAX_PATH];
        if (SUCCEEDED(SHGetFolderPathA(NULL, CSIDL_LOCAL_APPDATA, NULL, 0, base)))
            snprintf(s_data, sizeof s_data, "%s/GhostRecon2", base);
        else
            snprintf(s_data, sizeof s_data, "GhostRecon2");
        SHCreateDirectoryExA(NULL, s_data, NULL);
    }
    return s_data;
}

static void set_default(const char *name, const char *value)
{
    if (!getenv(name))
        _putenv_s(name, value);
}

/* stderr goes nowhere when the exe is started without a console or a
 * redirect (it is a GUI program): then to logs\ghostrecon2.log. */
static void open_log(const char *logs)
{
    HANDLE h = GetStdHandle(STD_ERROR_HANDLE);
    char path[MAX_PATH], old[MAX_PATH];

    if (h && h != INVALID_HANDLE_VALUE && GetFileType(h) != FILE_TYPE_UNKNOWN)
        return;
    snprintf(path, sizeof path, "%s/ghostrecon2.log", logs);
    snprintf(old, sizeof old, "%s/ghostrecon2.old.log", logs);
    MoveFileExA(path, old, MOVEFILE_REPLACE_EXISTING);
    if (freopen(path, "w", stderr))
        setvbuf(stderr, NULL, _IONBF, 0);
    if (freopen(path, "a", stdout))
        setvbuf(stdout, NULL, _IONBF, 0);
}

/* The console's disk, per title. Builds before this kept it in
 * %LOCALAPPDATA%\xboxrecomp, shared by every title the toolkit runs; a
 * player's saves there move here once. */
static void save_dir(char *out, size_t n)
{
    char base[MAX_PATH], shared[MAX_PATH];

    snprintf(out, n, "%s/SaveData", gr2_data_dir());
    if (GetFileAttributesA(out) != INVALID_FILE_ATTRIBUTES)
        return;
    if (SUCCEEDED(SHGetFolderPathA(NULL, CSIDL_LOCAL_APPDATA, NULL, 0, base))) {
        snprintf(shared, sizeof shared, "%s/xboxrecomp", base);
        if (GetFileAttributesA(shared) != INVALID_FILE_ATTRIBUTES) {
            if (MoveFileExA(shared, out, 0))
                fprintf(stderr, "[PORT] saves moved from %s to %s\n", shared, out);
            else
                fprintf(stderr, "[PORT] could not move %s to %s (error %lu); new saves go to the latter\n",
                        shared, out, GetLastError());
        }
    }
}

static char s_save[MAX_PATH];

/* The save dir for xbox_path_init (after gr2_startup). */
const char *gr2_save_dir(void)
{
    return s_save;
}

#include <signal.h>
#include <execinfo.h>
static FILE *s_btrace = NULL;
void gr2_btrace(const char *msg) {
    if (!s_btrace) {
        const char *h = getenv("HOME");
        char p[512];
        if (h) snprintf(p, sizeof p, "%s/Documents/boot_trace.log", h);
        else snprintf(p, sizeof p, "boot_trace.log");
        s_btrace = fopen(p, "w");
    }
    if (s_btrace) { fprintf(s_btrace, "%s\n", msg); fflush(s_btrace); }
}
static void gr2_crash_sig(int sig) {
    gr2_btrace(sig == SIGSEGV ? "CRASH: SIGSEGV" : sig == SIGABRT ? "CRASH: SIGABRT" : "CRASH: SIGBUS");
    void *bt[32];
    int n = backtrace(bt, 32);
    if (s_btrace) { backtrace_symbols_fd(bt, n, fileno(s_btrace)); fflush(s_btrace); }
    _exit(128 + sig);
}


void gr2_startup(void)
{
    gr2_btrace("1. gr2_startup entered");
#if TARGET_OS_IOS
#endif
#if TARGET_OS_IOS
#endif
    char exe[MAX_PATH], logs[MAX_PATH], klog[MAX_PATH], *slash;

    /* <exe dir> as the working directory: game\ and relative paths resolve
     * there however the exe was started. */
    if (GetModuleFileNameA(NULL, exe, MAX_PATH) && (slash = (strrchr(exe, '/') ? strrchr(exe, '/') : strrchr(exe, '\\')))) {
        *slash = '\0';
        SetCurrentDirectoryA(exe);
    }
#include <TargetConditionals.h>
#if TARGET_OS_IOS
    if (GetFileAttributesA("game/default.xbe") == INVALID_FILE_ATTRIBUTES) {
        const char *home = getenv("HOME");
        if (home) {
            char docs[MAX_PATH];
            snprintf(docs, sizeof docs, "%s/Documents", home);
            SetCurrentDirectoryA(docs);
        }
    }
#endif

#if TARGET_OS_IOS
    {
        const char *_files[] = {
            "game/sound/music.xwb",
            "game/media/Sound.xsb",
            "game/media/sound.xsb",
            "game/shell/art/UI_STARTBkgd_US.xpr",
            "game/shell/art/STARTscreen.xpr",
            "game/cubicmaps/envmap_BK.xpr",
            "game/video/shellmovie.xmv",
            NULL
        };
        for (int _i = 0; _files[_i]; _i++) {
            FILE *_tf = fopen(_files[_i], "rb");
            char _msg[256];
            if (_tf) {
                fseek(_tf, 0, SEEK_END);
                long _sz = ftell(_tf);
                fclose(_tf);
                snprintf(_msg, sizeof _msg, "[CHECK-ASSETS] OK %s (%ld bytes)", _files[_i], _sz);
            } else {
                snprintf(_msg, sizeof _msg, "[CHECK-ASSETS] MISSING %s", _files[_i]);
            }
            gr2_btrace(_msg);
        }
    }
#endif
    snprintf(logs, sizeof logs, "%s/logs", gr2_data_dir());
    SHCreateDirectoryExA(NULL, logs, NULL);
    open_log(logs);
    snprintf(klog, sizeof klog, "%s/xbox_kernel.log", logs);
    set_default("XBOX_KERNEL_LOG", klog);

    /* What run_gr2_sinlimite.bat set: the Vulkan renderer in the SDL
     * window, the emulated APU, USB pads (and keyboard + mouse), the 60 Hz
     * vblank the movies and the frame pacing run on, two executor threads
     * and the kickoff answered at once. The frame limit, volume and the
     * rest come from gr2.ini. */
    set_default("RECOMP_PB_EXEC", "1");
    set_default("RECOMP_WINDOW", "sdl");
    set_default("RECOMP_RENDERER", "vk");
    set_default("RECOMP_AC97_READY", "1");
    set_default("RECOMP_KEYBOARD", "1");
    set_default("RECOMP_MKB", "1");
    set_default("RECOMP_TITLE_KEVENTS", "1");
#ifdef __APPLE__
    set_default("VK_ICD_FILENAMES", "/opt/homebrew/etc/vulkan/icd.d/MoltenVK_icd.json");
    set_default("VK_DRIVER_FILES", "/opt/homebrew/etc/vulkan/icd.d/MoltenVK_icd.json");
    set_default("SDL_VULKAN_LIBRARY", "/opt/homebrew/lib/libvulkan.dylib");
#endif
    /* The mouse reaches the stick's full throw at 4 counts a frame (the
     * toolkit's 8 turned the camera barely at all at desk speeds). */
    set_default("RECOMP_MKB_FULL", "4");
    set_default("RECOMP_USB", "1");
    set_default("RECOMP_VBLANK", "1");
    set_default("RECOMP_VK_NOCULL", "1");
    set_default("RECOMP_TRACE_BUDGET", "0");
    set_default("RECOMP_NV2A_KICK_SPIN", "1");
        set_default("RECOMP_PB_THREADS", "2");
    set_default("RECOMP_GR2_FRAME_MS", "16.667");
        set_default("RECOMP_AUDIO_VOLUME", "100");
    set_default("RECOMP_AUDIO_MIXDOWN", "1");
    set_default("SDL_AUDIO_SAMPLES", "2048");

    save_dir(s_save, sizeof s_save);
}
