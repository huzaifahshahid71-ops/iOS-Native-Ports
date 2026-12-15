/* A GPU driver of the player's own at start (port/include/port/gpu_driver.h, GitHub #107): Android on arm64.
 *
 * The hook: Dawn (a static library in libmain.so) opens the system's Vulkan loader with dlopen("libvulkan.so")
 * (DynamicLib.cpp) and takes vkGetInstanceProcAddr from it. libmain.so is linked with --wrap=dlopen and
 * --wrap=dlclose (CMakeLists.txt), so every dlopen in it comes here first: with a custom driver chosen for this
 * start, "libvulkan.so" gets libadrenotools' handle instead, a second copy of the system's loader in a linker
 * namespace of its own whose driver load is redirected to the package's .so (libadrenotools' custom-driver mode).
 * Everything else, and every start without one, goes to the real dlopen untouched. Nothing in Dawn or Aurora is
 * changed. */
#include "port/gpu_driver.h"

#if PORT_GPU_DRIVERS

#include "port/labs.h"
#include "port/offscreen.h"
#include "port/safe_graphics.h"
#include "port/settings.h"
#include "port/tr.h"

#include <adrenotools/driver.h>
#include <android/api-level.h>
#include <dlfcn.h>
#include <errno.h>
#include <jni.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include <SDL3/SDL.h>
#include <aurora/aurora.h>

void* __real_dlopen(const char* name, int flags);
int __real_dlclose(void* handle);

static char sDir[512];          /* <internal storage>/gpu_drivers/ */
static PortGpuDriverState sState;
static int sStateRead;
static void* sHandle;           /* libadrenotools' Vulkan loader, handed to Dawn */
static int sIntercepted;        /* times Dawn (or anyone) asked for libvulkan.so and got it */
static char sUsing[96];         /* the custom driver started this run */
static char sUsingLabel[160];
static int sWhy = PORT_GPU_DRIVER_WHY_PICKED;
static int sBlamed;             /* the last run ended while a custom driver started */
static int sFrames;
static int sWatching;           /* a custom driver is starting: its frames counted */
static int sNoticeShown;
static char sNotice[1024];
static int sCrashTest;          /* $TTYD_CRASH_TEST=gpu_driver: a crash at frame 10 while it starts */

/* --- the folder and the state file --- */

const char* portGpuDriverDir(void) {
    if (sDir[0] == '\0') {
        const char* base = SDL_GetAndroidInternalStoragePath(); /* (the app's private files: dlopen works there) */
        if (base != NULL && base[0] != '\0') {
            const size_t n = strlen(base);
            snprintf(sDir, sizeof(sDir), "%s%sgpu_drivers/", base, base[n - 1] == '/' ? "" : "/");
            mkdir(sDir, 0700);
        }
    }
    return sDir;
}

static void statePath(char* out, size_t size) {
    snprintf(out, size, "%sstate.txt", portGpuDriverDir());
}

static void readState(void) {
    char path[600];
    char text[8192];
    FILE* f;
    size_t n = 0;
    sStateRead = 1;
    portGpuDriverStateInit(&sState);
    if (portGpuDriverDir()[0] == '\0') {
        return;
    }
    statePath(path, sizeof(path));
    f = fopen(path, "rb");
    if (f == NULL) {
        return;
    }
    n = fread(text, 1, sizeof(text) - 1, f);
    fclose(f);
    text[n] = '\0';
    portGpuDriverStateParse(text, &sState);
}

/* written through to storage before the driver is called: a crash inside it leaves the "starting" line */
static void writeState(void) {
    char path[600], part[620];
    char text[8192];
    const size_t n = portGpuDriverStateWrite(&sState, text, sizeof(text));
    FILE* f;
    if (n == 0 || portGpuDriverDir()[0] == '\0') {
        return;
    }
    statePath(path, sizeof(path));
    snprintf(part, sizeof(part), "%s.part", path);
    f = fopen(part, "wb");
    if (f == NULL) {
        printf("[gpu driver] can't write %s: %s\n", part, strerror(errno));
        return;
    }
    {
        /* (each step checked: on a full disk the write or the close fails, and the rename then put an empty file
           over the pick, the driver forgotten, 12-13) */
        int ok = fwrite(text, 1, n, f) == n;
        ok = fflush(f) == 0 && ok;
        fsync(fileno(f));
        ok = fclose(f) == 0 && ok;
        if (!ok) {
            printf("[gpu driver] can't write %s (the disk full?): the pick stays as it was\n", part);
            remove(part);
            return;
        }
    }
    rename(part, path);
}

static void ensureState(void) {
    if (!sStateRead) {
        readState();
    }
}

/* a package's label from its meta.json ("Turnip (Vulkan 1.3.284)"), else its id */
static void packageLabel(const char* id, char* out, size_t size, PortGpuDriverMeta* metaOut) {
    char path[700];
    char text[16384];
    FILE* f;
    PortGpuDriverMeta meta;
    snprintf(out, size, "%s", id);
    if (metaOut != NULL) {
        memset(metaOut, 0, sizeof(*metaOut));
    }
    snprintf(path, sizeof(path), "%s%s/meta.json", portGpuDriverDir(), id);
    f = fopen(path, "rb");
    if (f != NULL) {
        const size_t n = fread(text, 1, sizeof(text), f);
        fclose(f);
        if (portGpuDriverParseMeta(text, n, &meta, NULL, 0)) {
            portGpuDriverLabel(&meta, out, size);
            if (metaOut != NULL) {
                *metaOut = meta;
            }
        }
    }
}

int portGpuDriverAdreno(void) {
    /* Qualcomm's kernel graphics driver: every Adreno phone has it, no other GPU does. $TTYD_GPU_DRIVER_ADRENO=1
     * (tests: an emulator) takes any GPU for one, so the row, Import, Remove and a package's failed start can be
     * tried there */
    const char* test = getenv("TTYD_GPU_DRIVER_ADRENO");
    if (test != NULL && test[0] == '1') {
        return 1;
    }
    return access("/dev/kgsl-3d0", F_OK) == 0;
}

/* --- the hook libraries (TtydActivity.gpuDriverHooks): copied out of the APK, or the extracted libraries --- */

static int hookDir(char* out, size_t size) {
    JNIEnv* env = (JNIEnv*)SDL_GetAndroidJNIEnv();
    jobject activity = (jobject)SDL_GetAndroidActivity();
    jclass cls;
    jmethodID method;
    jstring dest, result = NULL;
    char want[600];
    int ok = 0;
    out[0] = '\0';
    if (env == NULL || activity == NULL) {
        return 0;
    }
    snprintf(want, sizeof(want), "%s.hooks", portGpuDriverDir());
    cls = (*env)->GetObjectClass(env, activity);
    method = (*env)->GetStaticMethodID(env, cls, "gpuDriverHooks", "(Ljava/lang/String;)Ljava/lang/String;");
    if (method != NULL && !(*env)->ExceptionCheck(env)) {
        dest = (*env)->NewStringUTF(env, want);
        if (dest != NULL) {
            result = (jstring)(*env)->CallStaticObjectMethod(env, cls, method, dest);
            (*env)->DeleteLocalRef(env, dest);
        }
    }
    if ((*env)->ExceptionCheck(env)) {
        (*env)->ExceptionClear(env);
        result = NULL;
    }
    if (result != NULL) {
        const char* text = (*env)->GetStringUTFChars(env, result, NULL);
        if (text != NULL) {
            const size_t n = strlen(text);
            snprintf(out, size, "%s%s", text, n > 0 && text[n - 1] == '/' ? "" : "/");
            ok = n > 0;
            (*env)->ReleaseStringUTFChars(env, result, text);
        }
        (*env)->DeleteLocalRef(env, result);
    }
    (*env)->DeleteLocalRef(env, cls);
    (*env)->DeleteLocalRef(env, activity);
    return ok;
}

/* libadrenotools' Vulkan loader for the package id (NULL: the system driver, through its hooks: the test's) */
static void* openDriver(const char* id, char* why, size_t whySize) {
    char hooks[600], tmp[600], driverDir[700], redirect[720];
    PortGpuDriverMeta meta;
    char label[160];
    void* handle;
    int flags = 0;
    if (!hookDir(hooks, sizeof(hooks))) {
        snprintf(why, whySize, "the hook libraries couldn't be copied out of the app");
        return NULL;
    }
    snprintf(tmp, sizeof(tmp), "%s.tmp/", portGpuDriverDir()); /* (Android 9: no memfd, patched libraries here) */
    mkdir(tmp, 0700);
    if (id != NULL) {
        packageLabel(id, label, sizeof(label), &meta);
        if (meta.library[0] == '\0') {
            snprintf(why, whySize, "its meta.json can't be read");
            return NULL;
        }
        snprintf(driverDir, sizeof(driverDir), "%s%s/", portGpuDriverDir(), id);
        snprintf(redirect, sizeof(redirect), "%sredirect/", driverDir); /* (files the driver writes) */
        mkdir(redirect, 0700);
        flags = ADRENOTOOLS_DRIVER_CUSTOM | ADRENOTOOLS_DRIVER_FILE_REDIRECT;
    }
    printf("[gpu driver] libadrenotools: hooks %s, %s\n", hooks, id != NULL ? driverDir : "the system driver (test)");
    fflush(stdout);
    {
        /* libadrenotools.so beside libmain.so (CMakeLists.txt: its own library, outside the dlopen hook), loaded
         * only now: a start without a custom driver never runs its linker tricks */
        typedef void* (*OpenFn)(int, int, const char*, const char*, const char*, const char*, const char*, void**);
        void* lib = __real_dlopen("libadrenotools.so", RTLD_NOW | RTLD_LOCAL);
        OpenFn open = lib != NULL ? (OpenFn)dlsym(lib, "adrenotools_open_libvulkan") : NULL;
        if (open == NULL) {
            snprintf(why, whySize, "libadrenotools.so can't be loaded (%s)", dlerror());
            return NULL;
        }
        handle = open(RTLD_NOW | RTLD_LOCAL, flags, android_get_device_api_level() < 29 ? tmp : NULL, hooks,
                      id != NULL ? driverDir : NULL, id != NULL ? meta.library : NULL, id != NULL ? redirect : NULL,
                      NULL);
    }
    if (handle == NULL) {
        snprintf(why, whySize, "libadrenotools couldn't load it");
        return NULL;
    }
    if (dlsym(handle, "vkGetInstanceProcAddr") == NULL) {
        snprintf(why, whySize, "it has no vkGetInstanceProcAddr");
        __real_dlclose(handle);
        return NULL;
    }
    return handle;
}

/* --- the dlopen hook (--wrap=dlopen, --wrap=dlclose: CMakeLists.txt) --- */

static int isVulkanLoader(const char* name) {
    const char* base;
    if (name == NULL) {
        return 0;
    }
    base = strrchr(name, '/');
    base = base != NULL ? base + 1 : name;
    return strcmp(base, "libvulkan.so") == 0 || strcmp(base, "libvulkan.so.1") == 0;
}

void* __wrap_dlopen(const char* name, int flags) {
    if (isVulkanLoader(name)) {
        if (sHandle != NULL) {
            sIntercepted++;
            printf("[gpu driver] dlopen(%s): %s's Vulkan loader\n", name, sUsingLabel);
            fflush(stdout);
            return sHandle;
        }
        printf("[gpu driver] dlopen(%s): the system's\n", name);
        fflush(stdout);
    }
    return __real_dlopen(name, flags);
}

int __wrap_dlclose(void* handle) {
    if (handle != NULL && handle == sHandle) {
        return 0; /* (handed out to every opener: kept for the run) */
    }
    return __real_dlclose(handle);
}

/* --- the start --- */

static int packagePresent(const char* id) {
    char path[800];
    PortGpuDriverMeta meta;
    char label[160];
    struct stat st;
    packageLabel(id, label, sizeof(label), &meta);
    if (meta.library[0] == '\0') {
        return 0;
    }
    snprintf(path, sizeof(path), "%s%s/%s", portGpuDriverDir(), id, meta.library);
    return stat(path, &st) == 0 && S_ISREG(st.st_mode);
}

static const char* kTestId = "test-system-hooks"; /* $TTYD_GPU_DRIVER_TEST=hooks's package: none */

void portGpuDriverConfig(void* configPtr) {
    AuroraConfig* config = (AuroraConfig*)configPtr;
    const char* test = getenv("TTYD_GPU_DRIVER_TEST");
    const char* crash = getenv("TTYD_CRASH_TEST");
    const int testHooks = test != NULL && strcmp(test, "hooks") == 0;
    PortGpuDriverGates g;
    char crashed[96];
    char why[160];
    int use;
    ensureState();
    if (portGpuDriverDir()[0] == '\0') {
        return;
    }
    sCrashTest = crash != NULL && strcmp(crash, "gpu_driver") == 0;
    g.labOn = portLabOnAtStart("gpu_driver", config->userPath);
    g.adreno = portGpuDriverAdreno();
    g.vulkan = config->desiredBackend != BACKEND_OPENGLES;
    g.safe = portSafeGraphicsAtStart();
    if (testHooks) {
        /* tests (a device or emulator with no Adreno): the whole path (hooks, namespace, the dlopen hook, the
         * "starting" line and its frames) with the system driver loaded through libadrenotools */
        g.labOn = 1;
        g.adreno = 1;
        portGpuDriverStateSelect(&sState, kTestId);
        g.packagePresent = 1;
    } else {
        g.packagePresent = sState.selected[0] != '\0' && packagePresent(sState.selected);
    }
    use = portGpuDriverDecide(&sState, &g, crashed, sizeof(crashed), &sWhy);
    if (crashed[0] != '\0') {
        char label[160];
        sBlamed = 1;
        if (strcmp(crashed, kTestId) == 0) {
            snprintf(label, sizeof(label), "the test's");
        } else {
            packageLabel(crashed, label, sizeof(label), NULL);
        }
        printf("[gpu driver] the last start ended while the GPU driver %s was starting: the system driver from now "
               "on, until it is picked again\n", label);
        snprintf(sNotice, sizeof(sNotice), "%s",
                 portTrf("Last time, Paper Cut stopped while the GPU driver \"%s\" was starting. This time it uses "
                         "your device's own driver, and will from now on.\n\nTo try that driver again, pick it in "
                         "Settings > Graphics > GPU driver.",
                         label));
        if (testHooks) {
            /* (the test's crash run is over: the pseudo-package picked again, so the run after tries it) */
            writeState();
            fflush(stdout);
            return;
        }
    }
    if (use != PORT_GPU_DRIVER_USE_CUSTOM) {
        static const char* const kWhy[] = {"the system driver is picked", "the Experimental switch is off",
                                           "it stopped the game before", "this GPU is no Adreno",
                                           "the graphics API is OpenGL ES", "Safe graphics is on",
                                           "its files are gone"};
        if (sState.selected[0] != '\0') {
            printf("[gpu driver] %s is picked; the system driver this start: %s\n", sState.selected,
                   sWhy >= 0 && sWhy < (int)(sizeof(kWhy) / sizeof(kWhy[0])) ? kWhy[sWhy] : "?");
        }
        writeState();
        fflush(stdout);
        return;
    }
    snprintf(sUsing, sizeof(sUsing), "%s", sState.selected);
    if (testHooks) {
        snprintf(sUsingLabel, sizeof(sUsingLabel), "the system driver through libadrenotools (test)");
    } else {
        packageLabel(sUsing, sUsingLabel, sizeof(sUsingLabel), NULL);
    }
    writeState(); /* the "starting" line on storage before the driver is touched */
    printf("[gpu driver] starting %s\n", sUsingLabel);
    fflush(stdout);
    sHandle = openDriver(testHooks ? NULL : sUsing, why, sizeof(why));
    if (sHandle == NULL) {
        printf("[gpu driver] %s can't be used: %s; the system driver\n", sUsingLabel, why);
        snprintf(sNotice, sizeof(sNotice), "%s",
                 portTrf("The GPU driver \"%s\" couldn't be loaded, so Paper Cut uses your device's own driver. Pick "
                         "another one, or the system driver, in Settings > Graphics > GPU driver.",
                         sUsingLabel));
        portGpuDriverStartFailed(&sState);
        writeState();
        sUsing[0] = '\0';
        sUsingLabel[0] = '\0';
        fflush(stdout);
        return;
    }
    sWatching = 1;
    fflush(stdout);
}

void portGpuDriverAfterInit(void) {
    if (sHandle == NULL) {
        return;
    }
    if (sIntercepted > 0 && aurora_get_backend() != BACKEND_VULKAN) {
        /* Dawn opened the driver but got no Vulkan device from it: Aurora went on to OpenGL ES */
        printf("[gpu driver] %s made no Vulkan device: OpenGL ES this run, the system driver from the next start\n",
               sUsingLabel);
        snprintf(sNotice, sizeof(sNotice), "%s",
                 portTrf("The GPU driver \"%s\" couldn't start the graphics, so Paper Cut is using OpenGL ES for now "
                         "and your device's own driver from the next start. To try it again, pick it in Settings > "
                         "Graphics > GPU driver.",
                         sUsingLabel));
        portGpuDriverStartFailed(&sState);
        writeState();
        sWatching = 0;
    } else if (sIntercepted == 0) {
        printf("[gpu driver] the graphics started without opening libvulkan.so (%s): not used\n",
               aurora_get_backend() == BACKEND_VULKAN ? "Vulkan" : "not Vulkan");
        portGpuDriverStartDone(&sState);
        writeState();
        sWatching = 0;
    } else {
        printf("[gpu driver] Vulkan started with %s\n", sUsingLabel);
    }
    fflush(stdout);
}

void portGpuDriverFrame(void) {
    if (!sNoticeShown && sNotice[0] != '\0') {
        sNoticeShown = 1;
        printf("[gpu driver] notice: %s\n", sNotice);
        fflush(stdout);
        if (!portOffscreen()) {
            SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Paper Cut", sNotice, aurora_get_window());
        }
    }
    if (!sWatching) {
        return;
    }
    sFrames++;
    if (sCrashTest && sFrames == 10) {
        printf("[crash test] gpu_driver, while %s starts (frame 10)\n", sUsingLabel);
        fflush(stdout);
        *(volatile int*)(uintptr_t)8 = 1;
    }
    if (sFrames >= PORT_GPU_DRIVER_OK_FRAMES) {
        sWatching = 0;
        portGpuDriverStartDone(&sState);
        writeState();
        printf("[gpu driver] %s drew %d frames: a good start\n", sUsingLabel, sFrames);
        fflush(stdout);
    }
}

void portGpuDriverQuit(void) {
    if (!sWatching) {
        return;
    }
    sWatching = 0;
    portGpuDriverStartDone(&sState);
    writeState();
    printf("[gpu driver] closed on purpose while %s started: not blamed\n", sUsingLabel);
    fflush(stdout);
}

int portGpuDriverTookBlame(void) {
    return sBlamed;
}

const char* portGpuDriverInUse(void) {
    return sHandle != NULL ? sUsing : "";
}

const char* portGpuDriverInUseLabel(void) {
    return sHandle != NULL ? sUsingLabel : "";
}

int portGpuDriverWhy(void) {
    return sWhy;
}

/* --- the settings page's (port/settings/features/gpu_driver.cpp) --- */

void portGpuDriverSelect(const char* id) {
    ensureState();
    portGpuDriverStateSelect(&sState, id != NULL ? id : "");
    writeState();
    printf("[gpu driver] picked: %s (from the next start)\n", id != NULL && id[0] != '\0' ? id : "the system driver");
    fflush(stdout);
}

const char* portGpuDriverSelected(void) {
    ensureState();
    return strcmp(sState.selected, kTestId) == 0 ? "" : sState.selected;
}

int portGpuDriverHasFailed(const char* id) {
    ensureState();
    return portGpuDriverStateFailed(&sState, id);
}

void portGpuDriverForget(const char* id) {
    ensureState();
    portGpuDriverStateForget(&sState, id);
    writeState();
}

#endif /* PORT_GPU_DRIVERS */
