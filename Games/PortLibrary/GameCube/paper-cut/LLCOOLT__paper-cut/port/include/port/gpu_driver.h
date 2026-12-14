#ifndef PORT_GPU_DRIVER_H
#define PORT_GPU_DRIVER_H

/* A GPU driver of the player's own (Android, Adreno GPUs; GitHub #107; the Experimental switch lab_gpu_driver),
 * a driver package (a .zip with meta.json and the driver's .so, the usual Adreno driver package format, such as
 * Mesa's Turnip) the player downloaded themselves and picked through Android's file
 * picker, or one they tapped in Get drivers... (a public driver project's release file on GitHub, downloaded only
 * then), copied into the app's private folder (<internal storage>/gpu_drivers/<id>/), and loaded at start through
 * libadrenotools: Dawn's dlopen("libvulkan.so") is handed that driver's Vulkan loader
 * (port/android/native/gpu_driver_android.c). Nothing is downloaded unless the player taps it.
 *
 * Settings > Graphics > GPU driver (port/settings/features/gpu_driver.cpp): the system driver (the default) and
 * each added package, Import..., Get drivers... and Remove.
 *
 * Safety: <internal storage>/gpu_drivers/state.txt holds the pick and, while a custom driver starts, a
 * "starting=" line written before the driver is called and dropped once it has drawn PORT_GPU_DRIVER_OK_FRAMES
 * frames (or the game is closed on purpose). A start that finds the line (the driver crashed or hung) marks that
 * driver failed and uses the system driver; so does one whose driver could not make a Vulkan device (Aurora fell
 * back to OpenGL ES, or libadrenotools could not load it). The player is told in plain words, and a failed driver
 * is not loaded again until they pick it again. Used only with Vulkan, on an Adreno GPU, with Safe graphics off.
 *
 * This part is plain C (no SDL, no Android): the package's meta.json, the state file and the start's decision,
 * unit-tested by tests/port/gpu_driver_test.c. */

#include <stddef.h>

/* 1 where custom drivers can be loaded: Android on arm64 (libadrenotools is arm64 only; CMakeLists.txt links it
 * there), with Aurora. Elsewhere the feature is not built: no row, no switch. */
#if defined(__ANDROID__) && defined(__aarch64__) && !defined(PORT_GPU_DRIVERS)
#define PORT_GPU_DRIVERS 1
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* presented frames a custom driver draws before its start counts as good */
#define PORT_GPU_DRIVER_OK_FRAMES 120
/* the most packages remembered as failed */
#define PORT_GPU_DRIVER_MAX_FAILED 16

typedef struct PortGpuDriverMeta {
    char name[64];         /* "Turnip" */
    char version[64];      /* driverVersion ("Vulkan 1.3.284"), else packageVersion */
    char vendor[64];       /* "Mesa" */
    char author[64];
    char description[256];
    char library[128];     /* libraryName: the driver's .so in the package ("vulkan.ad07XX.so") */
    int minApi;            /* the oldest Android API level it runs on (0: not said) */
} PortGpuDriverMeta;

/* A package's meta.json: 1 with *out filled; 0 with why (English, for portTr) when it is no driver package (no
 * name or libraryName, or a libraryName that is not a plain .so file name). */
int portGpuDriverParseMeta(const char* json, size_t len, PortGpuDriverMeta* out, char* why, size_t whySize);
/* 1: name is a plain file name ending in .so (no folder, no "..", no control characters) */
int portGpuDriverLibraryNameOk(const char* name);
/* The package's folder name under gpu_drivers/: its name and version, lowercase letters, digits and '-' only,
 * never empty, at most size-1 characters. */
void portGpuDriverSlug(const PortGpuDriverMeta* meta, char* out, size_t size);
/* "Turnip (Vulkan 1.3.284)", or the name alone */
void portGpuDriverLabel(const PortGpuDriverMeta* meta, char* out, size_t size);

typedef struct PortGpuDriverState {
    char selected[96];  /* the picked package's id; "" the system driver */
    char starting[96];  /* a custom driver starting now (or the run that crashed with it) */
    char failed[PORT_GPU_DRIVER_MAX_FAILED][96];
    int failedCount;
} PortGpuDriverState;

void portGpuDriverStateInit(PortGpuDriverState* st);
/* state.txt's text (lines selected=, starting=, failed=; '#' comments) into *st */
void portGpuDriverStateParse(const char* text, PortGpuDriverState* st);
/* *st as state.txt's text into out: the length, or 0 if it doesn't fit */
size_t portGpuDriverStateWrite(const PortGpuDriverState* st, char* out, size_t size);
int portGpuDriverStateFailed(const PortGpuDriverState* st, const char* id);
void portGpuDriverStateMarkFailed(PortGpuDriverState* st, const char* id);
/* The player picked id ("" the system driver): selected, and tried again even if it failed before. */
void portGpuDriverStateSelect(PortGpuDriverState* st, const char* id);
/* A package removed: no longer selected or remembered. */
void portGpuDriverStateForget(PortGpuDriverState* st, const char* id);

/* What a start knows before it decides */
typedef struct PortGpuDriverGates {
    int labOn;          /* the Experimental switch (lab_gpu_driver) */
    int adreno;         /* the GPU is an Adreno (/dev/kgsl-3d0) */
    int vulkan;         /* the graphics API can be Vulkan (not OpenGL ES chosen) */
    int safe;           /* Safe graphics on: the system driver */
    int packagePresent; /* the selected package's .so is in its folder */
} PortGpuDriverGates;

enum {
    PORT_GPU_DRIVER_USE_SYSTEM = 0,
    PORT_GPU_DRIVER_USE_CUSTOM = 1,
};
/* why the system driver is used (portGpuDriverDecide's *reason) */
enum {
    PORT_GPU_DRIVER_WHY_PICKED = 0,     /* the system driver is the pick (or the custom one is used) */
    PORT_GPU_DRIVER_WHY_LAB_OFF,
    PORT_GPU_DRIVER_WHY_FAILED_BEFORE,  /* the pick failed before (not tried until picked again) */
    PORT_GPU_DRIVER_WHY_NOT_ADRENO,
    PORT_GPU_DRIVER_WHY_NOT_VULKAN,
    PORT_GPU_DRIVER_WHY_SAFE,
    PORT_GPU_DRIVER_WHY_MISSING,        /* the package's files are gone */
};

/* The start's decision. A "starting" line left by the last run (it ended while the custom driver started or drew
 * its first frames) marks that driver failed and *crashed gets its id (else ""): tell the player. Using the custom
 * driver, the "starting" line is set to it (write the state before loading it). *reason: why not, or WHY_PICKED. */
int portGpuDriverDecide(PortGpuDriverState* st, const PortGpuDriverGates* g, char* crashed, size_t crashedSize,
                        int* reason);
/* The custom driver could not start the graphics this run: failed, "starting" dropped */
void portGpuDriverStartFailed(PortGpuDriverState* st);
/* It drew PORT_GPU_DRIVER_OK_FRAMES frames, or the game closed on purpose before: "starting" dropped */
void portGpuDriverStartDone(PortGpuDriverState* st);

/* --- Get drivers... (gpu_driver.cpp; the release lists: port/include/port/gpu_driver_feed.h) ---
 * The release lists of a few public Turnip driver projects on GitHub, read
 * through GitHub's releases API only when the player taps Get drivers..., and one of their .zip files downloaded
 * only when the player taps it, then checked and added the same way Import... adds one. */

/* the most a driver download may be (driver packages are a few MB) */
#define PORT_GPU_DRIVER_MAX_DOWNLOAD (50ull << 20)
/* the projects listed */
#define PORT_GPU_DRIVER_REPO_COUNT 2

/* the i-th project ("owner/repo"), NULL past the last */
const char* portGpuDriverRepo(int i);
/* 1: repo is one of them (exactly, as listed) */
int portGpuDriverRepoAllowed(const char* repo);
/* 1: a release file that may be offered and downloaded: from an allowed project's own release files
 * (https://github.com/<repo>/releases/download/...), a plain .zip name with "turnip" in it (Mesa's open driver;
 * copies of Qualcomm's own drivers that some projects also post are left out), and 0 < size <=
 * PORT_GPU_DRIVER_MAX_DOWNLOAD */
int portGpuDriverOfferOk(const char* repo, const char* assetName, const char* url, unsigned long long size);

/* --- the running game's (Aurora on Android: gpu_driver_android.c; elsewhere none of it is there) --- */
/* before Aurora starts (main_aurora.c, before portGpuStartConfig): the decision, the driver loaded */
void portGpuDriverConfig(void* auroraConfig);
/* after aurora_initialize: the graphics API it got (a custom driver with no Vulkan device: failed) */
void portGpuDriverAfterInit(void);
/* each presented frame (the launcher's and the game's): the good start counted, the notice shown */
void portGpuDriverFrame(void);
/* the game closing on purpose (quit_aurora.c): a driver still starting isn't blamed */
void portGpuDriverQuit(void);
/* 1: the last run ended while a custom driver started (gpu_start_aurora.c then doesn't pass over Vulkan) */
int portGpuDriverTookBlame(void);
/* the custom driver in use this run ("" the system driver's), and the label to show for it */
const char* portGpuDriverInUse(void);
const char* portGpuDriverInUseLabel(void);
/* <internal storage>/gpu_drivers/ (with its '/'), "" where there is none */
const char* portGpuDriverDir(void);
/* 1: this device's GPU is an Adreno (Qualcomm's /dev/kgsl-3d0) */
int portGpuDriverAdreno(void);
/* The settings page's: the pick ("" the system driver), from the next start, tried again if it failed; the
 * picked id now; whether id failed (not loaded until picked again); a removed package forgotten. state.txt
 * is written at once (the running start's own "starting" line kept). */
void portGpuDriverSelect(const char* id);
const char* portGpuDriverSelected(void);
int portGpuDriverHasFailed(const char* id);
void portGpuDriverForget(const char* id);
/* why this start uses the system driver though a package is picked (PORT_GPU_DRIVER_WHY_*) */
int portGpuDriverWhy(void);

#ifdef __cplusplus
}
#endif

#endif
