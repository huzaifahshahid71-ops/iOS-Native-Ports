/*
 * ps3ios_shell.m -- the iOS app around a ps3recomp program.
 *
 * The program (the game's main.cpp, or ps3recomp's host harness) keeps its
 * own main(); CMake compiles that file with -Dmain=ps3_ios_entry, and this
 * shell owns the real one:
 *
 *   main thread    UIApplicationMain (scene lifecycle, required on iOS 27):
 *                  the window, a full-screen view backed by
 *                  a CAMetalLayer (ps3_ios_metal_layer() hands it to the Metal
 *                  backend), touch controls, lifecycle.
 *   "ps3-entry"    ps3_ios_entry(argc, argv) on a 64 MB stack, started once
 *                  the view exists. When it returns, the app exits with its
 *                  status.
 *
 * Files (all in the app's Documents folder, visible in the Files app):
 *   args.txt   one argument per line, appended after the built-in ones
 *              (Info.plist PS3Args); lines starting with # are skipped
 *   env.txt    KEY=VALUE per line, set before the program starts (a value
 *              already in the environment wins only if env.txt lacks it)
 *   logs/      stdout + stderr of every run, logs/run-<date>-<time>.log
 *              (logs/latest.log links the newest)
 * The working directory is Documents, so relative paths land there.
 *
 * Touch controls: Apple's GCVirtualController (a DualShock-like layout drawn
 * by the system). It shows up as an ordinary game controller, so SDL3 --
 * and through it cellPad.c -- reads it like a physical pad. It hides itself
 * while a real controller is connected and comes back when that one goes.
 */
#import <UIKit/UIKit.h>
#import <QuartzCore/CAMetalLayer.h>
#import <GameController/GameController.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/stat.h>

extern int ps3_ios_entry(int argc, char** argv);
extern void ps3_ios_sdl_prepare(void);                 /* ps3ios_touch.m */
extern int  ps3_ios_touch_install(UIView* host);       /* ps3ios_touch.m */

/* ---- the Metal layer, for rsx_metal_backend.m -------------------------------- */

static CAMetalLayer*        s_layer;
static dispatch_semaphore_t s_layer_ready;

void* ps3_ios_metal_layer(void)
{
    dispatch_semaphore_wait(s_layer_ready, DISPATCH_TIME_FOREVER);
    dispatch_semaphore_signal(s_layer_ready);          /* later callers too */
    return (__bridge void*)s_layer;
}

@interface PS3MetalView : UIView
@end
@implementation PS3MetalView
+ (Class)layerClass { return [CAMetalLayer class]; }
@end

/* ---- touch controls ----------------------------------------------------------- */

static GCVirtualController* s_virtual API_AVAILABLE(ios(15.0));

static int physical_controller_connected(void)
{
    for (GCController* c in [GCController controllers]) {
        if (@available(iOS 15.0, *)) {
            if (s_virtual && c == s_virtual.controller) continue;
        }
        if (c.extendedGamepad) return 1;
    }
    return 0;
}

static void touch_controls_update(void)
{
    if (@available(iOS 15.0, *)) {
        /* Apple's virtual controller only with PS3_IOS_TOUCH=apple; the default
         * overlay is ps3ios_touch.m. */
        const char* tm = getenv("PS3_IOS_TOUCH");
        if (!tm || strcmp(tm, "apple") != 0) return;
        if (!s_virtual) {
            GCVirtualControllerConfiguration* cfg = [GCVirtualControllerConfiguration new];
            NSMutableSet<NSString*>* el = [NSMutableSet setWithArray:@[
                GCInputLeftThumbstick, GCInputRightThumbstick,
                GCInputButtonA, GCInputButtonB, GCInputButtonX, GCInputButtonY,
                GCInputLeftShoulder, GCInputRightShoulder,
                GCInputLeftTrigger, GCInputRightTrigger,
                GCInputDirectionPad, GCInputButtonMenu, GCInputButtonOptions]];
            cfg.elements = el;
            s_virtual = [[GCVirtualController alloc] initWithConfiguration:cfg];
        }
        const int want = !physical_controller_connected();
        const int shown = s_virtual.controller != nil;
        if (want && !shown) {
            [s_virtual connectWithReplyHandler:^(NSError* err) {
                if (err) fprintf(stderr, "[ios] touch controls: %s\n", err.localizedDescription.UTF8String);
                else     fprintf(stderr, "[ios] touch controls on\n");
            }];
        } else if (!want && shown) {
            [s_virtual disconnect];
            fprintf(stderr, "[ios] controller connected: touch controls off\n");
        }
    }
}

/* ---- suspend: no GPU work while the app is not active ------------------------------ */

/* The program's frame loop calls ps3_ios_frame_gate() once per pass (the game's
 * main.cpp, under PS3RECOMP_IOS). While the app is inactive it parks there:
 * no vblank ticks, no FIFO drains, no presents -- iOS refuses command buffers
 * from a background app -- and the guest's threads block on the frame like a
 * paused console. A program without the call never parks (the host harness). */
static pthread_mutex_t s_gate_mu = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t  s_gate_cv = PTHREAD_COND_INITIALIZER;
static volatile int    s_gate_closed, s_gate_parked, s_gate_seen;

void ps3_ios_frame_gate(void)
{
    s_gate_seen = 1;
    if (!__atomic_load_n(&s_gate_closed, __ATOMIC_ACQUIRE)) return;
    pthread_mutex_lock(&s_gate_mu);
    s_gate_parked = 1;
    pthread_cond_broadcast(&s_gate_cv);
    fprintf(stderr, "[ios] frame loop parked\n");
    while (s_gate_closed) pthread_cond_wait(&s_gate_cv, &s_gate_mu);
    s_gate_parked = 0;
    pthread_mutex_unlock(&s_gate_mu);
    fprintf(stderr, "[ios] frame loop resumed\n");
}

static void gate_close(void)
{
    pthread_mutex_lock(&s_gate_mu);
    __atomic_store_n(&s_gate_closed, 1, __ATOMIC_RELEASE);
    pthread_mutex_unlock(&s_gate_mu);
}

/* Wait (bounded) for the loop to park, so the GPU work it started has been
 * committed before iOS takes the GPU away; then a short grace for it to run. */
static void gate_wait_parked(double max_s)
{
    if (!s_gate_seen) return;
    struct timespec ts; clock_gettime(CLOCK_REALTIME, &ts);
    ts.tv_sec += (time_t)max_s; ts.tv_nsec += (long)((max_s - (double)(time_t)max_s) * 1e9);
    if (ts.tv_nsec >= 1000000000L) { ts.tv_sec++; ts.tv_nsec -= 1000000000L; }
    pthread_mutex_lock(&s_gate_mu);
    while (s_gate_closed && !s_gate_parked)
        if (pthread_cond_timedwait(&s_gate_cv, &s_gate_mu, &ts) != 0) break;
    const int parked = s_gate_parked;
    pthread_mutex_unlock(&s_gate_mu);
    if (parked) usleep(100 * 1000);
    else fprintf(stderr, "[ios] the frame loop did not park within %.1f s\n", max_s);
}

static void gate_open(void)
{
    pthread_mutex_lock(&s_gate_mu);
    __atomic_store_n(&s_gate_closed, 0, __ATOMIC_RELEASE);
    pthread_cond_broadcast(&s_gate_cv);
    pthread_mutex_unlock(&s_gate_mu);
}

/* ---- [perf]: frame rate and CPU per thread kind, every 10 s of play -------------- */

/* The game's count of presented guest frames (infamous2-lle/main.cpp); weak so
 * the host harness, which has none, links too. */
extern unsigned ppu_boot_frames_presented(void) __attribute__((weak_import));
/* rsx_metal_backend.m: GPU time of the frames' command buffers so far. */
extern void rsx_metal_gpu_stats(unsigned long long* ns, unsigned* cbs) __attribute__((weak_import));
/* rsx_metal_backend.m: generated pictures shown so far (PS3_FRAMEGEN). */
extern unsigned rsx_metal_framegen_count(void) __attribute__((weak_import));
/* ps3_toggles.c: the frame trace the settings panel starts (ps3_ftrace.h). */
extern int ps3_ftrace_status(double* left) __attribute__((weak_import));
/* rsx_metal_backend.m: write the pipeline archive now (the app may be ended in the background). */
extern void rsx_metal_pipeline_archive_flush(void) __attribute__((weak_import));
static unsigned fg_count(void) { return rsx_metal_framegen_count ? rsx_metal_framegen_count() : 0u; }

#include <mach/mach.h>

enum { PERF_SPU, PERF_PPU_MAIN, PERF_PPU, PERF_RSX, PERF_SHADERS, PERF_OTHER, PERF_KINDS };
static const char* const kPerfKind[PERF_KINDS] = { "spu", "ppu-main", "ppu", "rsx", "shaders", "other" };

static int perf_kind(const char* name)
{
    if (!strncmp(name, "spu", 3))               return PERF_SPU;
    if (!strcmp(name, "ppu-main"))              return PERF_PPU_MAIN;   /* the guest main thread (main.cpp) */
    if (!strncmp(name, "ppu:", 4))              return PERF_PPU;
    if (!strcmp(name, "rsx"))                   return PERF_RSX;
    if (!strncmp(name, "ps3recomp.shaders", 17)) return PERF_SHADERS;
    return PERF_OTHER;
}

typedef struct { uint64_t id, ns; char name[64]; } perf_thread_t;

/* CPU time of every thread of the process, by mach thread id. */
static int perf_threads(perf_thread_t* out, int max)
{
    thread_act_array_t list; mach_msg_type_number_t n = 0;
    if (task_threads(mach_task_self(), &list, &n) != KERN_SUCCESS) return 0;
    int k = 0;
    for (mach_msg_type_number_t i = 0; i < n; i++) {
        thread_extended_info_data_t ex; mach_msg_type_number_t c = THREAD_EXTENDED_INFO_COUNT;
        thread_identifier_info_data_t idi; mach_msg_type_number_t c2 = THREAD_IDENTIFIER_INFO_COUNT;
        if (k < max &&
            thread_info(list[i], THREAD_EXTENDED_INFO, (thread_info_t)&ex, &c) == KERN_SUCCESS &&
            thread_info(list[i], THREAD_IDENTIFIER_INFO, (thread_info_t)&idi, &c2) == KERN_SUCCESS) {
            out[k].id = idi.thread_id;
            out[k].ns = ex.pth_user_time + ex.pth_system_time;
            snprintf(out[k].name, sizeof out[k].name, "%s", ex.pth_name);
            k++;
        }
        mach_port_deallocate(mach_task_self(), list[i]);
    }
    vm_deallocate(mach_task_self(), (vm_address_t)list, n * sizeof(thread_act_t));
    return k;
}

static volatile unsigned s_fps_x10;          /* the last second's fps x 10, for the label */
static volatile unsigned s_dfps_x10;         /* ...and what the screen showed (with generated frames) */

static void* perf_thread(void* arg)
{
    (void)arg;
    pthread_setname_np("ps3ios.perf");
    enum { MAXT = 512 };
    static perf_thread_t a[MAXT], b[MAXT];
    int na = 0;
    unsigned f0 = 0, fs = 0, gs = 0, gen0 = 0;
    unsigned long long g0 = 0;
    struct timespec t0, ts;
    int sec = 0, primed = 0;
    for (;;) {
        sleep(1);
        if (!ppu_boot_frames_presented) continue;
        const unsigned f = ppu_boot_frames_presented();
        if (__atomic_load_n(&s_gate_closed, __ATOMIC_ACQUIRE)) { primed = 0; s_fps_x10 = 0; continue; }
        const unsigned gen = fg_count();
        s_fps_x10 = primed ? (f - fs) * 10u : 0u;
        s_dfps_x10 = primed ? (f - fs + gen - gs) * 10u : 0u;   /* on screen: rendered + generated */
        fs = f; gs = gen;
        if (!primed) {
            na = perf_threads(a, MAXT); f0 = f; gen0 = gen; clock_gettime(CLOCK_MONOTONIC, &t0);
            if (rsx_metal_gpu_stats) rsx_metal_gpu_stats(&g0, NULL);
            primed = 1; sec = 0; continue;
        }
        if (++sec < 10) continue;
        clock_gettime(CLOCK_MONOTONIC, &ts);
        const double dt = (double)(ts.tv_sec - t0.tv_sec) + (ts.tv_nsec - t0.tv_nsec) / 1e9;
        const int nb = perf_threads(b, MAXT);
        double kind[PERF_KINDS] = {0};
        int kn[PERF_KINDS] = {0};
        int top[4] = {-1, -1, -1, -1};
        double topv[4] = {0};
        static double busy[MAXT];
        for (int i = 0; i < nb; i++) {
            uint64_t prev = 0;
            for (int j = 0; j < na; j++) if (a[j].id == b[i].id) { prev = a[j].ns; break; }
            busy[i] = b[i].ns > prev ? (double)(b[i].ns - prev) / 1e9 / dt : 0.0;
            const int k = perf_kind(b[i].name);
            kind[k] += busy[i]; kn[k]++;
            for (int s = 0; s < 4; s++)
                if (busy[i] > topv[s]) {
                    for (int m = 3; m > s; m--) { top[m] = top[m - 1]; topv[m] = topv[m - 1]; }
                    top[s] = i; topv[s] = busy[i]; break;
                }
        }
        char line[1024];
        unsigned long long g1 = g0;
        if (rsx_metal_gpu_stats) rsx_metal_gpu_stats(&g1, NULL);
        int o = snprintf(line, sizeof line, "[perf] %.1f fps (%.1f on screen) over %.0f s | gpu %.1f ms/frame | cores:",
                         (f - f0) / dt, (f - f0 + gen - gen0) / dt, dt, f > f0 ? (double)(g1 - g0) / 1e6 / (f - f0) : 0.0);
        double total = 0;
        for (int k = 0; k < PERF_KINDS; k++) {
            total += kind[k];
            if (kn[k]) o += snprintf(line + o, sizeof line - o, " %s %.2f (%d)", kPerfKind[k], kind[k], kn[k]);
        }
        o += snprintf(line + o, sizeof line - o, " = %.2f | busiest:", total);
        for (int s = 0; s < 4 && top[s] >= 0; s++)
            o += snprintf(line + o, sizeof line - o, " %s %.0f%%", b[top[s]].name[0] ? b[top[s]].name : "?", 100 * topv[s]);
        static const char* const th[] = { "nominal", "fair", "serious", "critical" };
        const long t = (long)[NSProcessInfo processInfo].thermalState;
        snprintf(line + o, sizeof line - o, " | thermal %s", (t >= 0 && t < 4) ? th[t] : "?");
        fprintf(stderr, "%s\n", line);
        memcpy(a, b, sizeof(perf_thread_t) * (size_t)nb); na = nb; f0 = f; gen0 = gen; t0 = ts; g0 = g1; sec = 0;
    }
    return NULL;
}

/* ---- [prof]: where each busy thread spends its time (PS3_IOS_PROF=<Hz>) ----------
 *
 * Instruments needs the phone on a cable; this samples from inside the app.
 * Each tick, every thread that is running (not blocked) is suspended for a
 * few microseconds: its pc, and the return addresses up its frame-pointer
 * chain, are counted, and it resumes. Nothing that takes a lock runs while a
 * thread is suspended (a suspended thread may hold malloc's). Every 10 s the
 * busiest threads are printed with their hottest functions -- "self" (the pc)
 * and "incl" (anywhere on the stack) -- by exported symbol (dladdr), plus the
 * top raw pcs as exe+offset for atos against the build's binary. */
#include <dlfcn.h>
#include <ctype.h>
#include <libgen.h>

enum { PROF_SLOTS = 96, PROF_HASH = 1 << 15, PROF_DEPTH = 14, PROF_MAXTH = 512 };
typedef struct { uint64_t pc; uint32_t n; uint16_t slot; uint8_t kind, used; } prof_ent_t;  /* kind 0 self, 1 incl */
typedef struct { uint64_t tid; char name[64]; uint32_t run, ticks; uintptr_t lo, hi; } prof_slot_t;
static prof_ent_t  s_ph[PROF_HASH];
static unsigned    s_ph_lost;
static prof_slot_t s_ps[PROF_SLOTS];
static int         s_nps;
static thread_act_array_t     s_th;
static mach_msg_type_number_t s_nth;
static int         s_slot_of[PROF_MAXTH];

static void prof_add(int slot, uint64_t pc, int kind)
{
    const uint64_t h = (pc * 0x9E3779B97F4A7C15ull) ^ (((uint64_t)slot << 1 | (uint64_t)kind) * 0xC2B2AE3D27D4EB4Full);
    for (unsigned i = 0; i < 64; i++) {
        prof_ent_t* e = &s_ph[(h + i) & (PROF_HASH - 1)];
        if (!e->used) { e->used = 1; e->pc = pc; e->slot = (uint16_t)slot; e->kind = (uint8_t)kind; e->n = 1; return; }
        if (e->pc == pc && e->slot == slot && e->kind == kind) { e->n++; return; }
    }
    s_ph_lost++;
}

/* Return addresses saved by arm64e system code carry a signature: XPACLRI
 * (a hint, so a no-op where there is none) strips it. */
static inline uint64_t prof_strip(uint64_t p)
{
    uint64_t r;
    __asm__("mov x30, %1\n\thint #7\n\tmov %0, x30" : "=r"(r) : "r"(p) : "x30");
    return r;
}

static void prof_refresh(void)
{
    if (s_th) {
        for (mach_msg_type_number_t i = 0; i < s_nth; i++) mach_port_deallocate(mach_task_self(), s_th[i]);
        vm_deallocate(mach_task_self(), (vm_address_t)s_th, s_nth * sizeof(thread_act_t));
        s_th = NULL; s_nth = 0;
    }
    if (task_threads(mach_task_self(), &s_th, &s_nth) != KERN_SUCCESS) { s_th = NULL; s_nth = 0; return; }
    for (mach_msg_type_number_t i = 0; i < s_nth && i < PROF_MAXTH; i++) {
        s_slot_of[i] = -1;
        thread_identifier_info_data_t idi; mach_msg_type_number_t c = THREAD_IDENTIFIER_INFO_COUNT;
        if (thread_info(s_th[i], THREAD_IDENTIFIER_INFO, (thread_info_t)&idi, &c) != KERN_SUCCESS) continue;
        int k = 0;
        while (k < s_nps && s_ps[k].tid != idi.thread_id) k++;
        if (k == s_nps) {
            if (s_nps == PROF_SLOTS) continue;
            memset(&s_ps[k], 0, sizeof s_ps[k]);
            s_ps[k].tid = idi.thread_id;
            s_nps++;
            pthread_t p = pthread_from_mach_thread_np(s_th[i]);
            if (p) {
                s_ps[k].hi = (uintptr_t)pthread_get_stackaddr_np(p);
                s_ps[k].lo = s_ps[k].hi - pthread_get_stacksize_np(p);
            }
        }
        thread_extended_info_data_t ex; mach_msg_type_number_t c2 = THREAD_EXTENDED_INFO_COUNT;
        if (thread_info(s_th[i], THREAD_EXTENDED_INFO, (thread_info_t)&ex, &c2) == KERN_SUCCESS)
            snprintf(s_ps[k].name, sizeof s_ps[k].name, "%s", ex.pth_name[0] ? ex.pth_name : "?");
        s_slot_of[i] = k;
    }
}

static void prof_tick(void)
{
    thread_t self = mach_thread_self();
    for (mach_msg_type_number_t i = 0; i < s_nth && i < PROF_MAXTH; i++) {
        const int slot = s_slot_of[i];
        if (slot < 0 || s_th[i] == self) continue;
        thread_basic_info_data_t bi; mach_msg_type_number_t c = THREAD_BASIC_INFO_COUNT;
        if (thread_info(s_th[i], THREAD_BASIC_INFO, (thread_info_t)&bi, &c) != KERN_SUCCESS) continue;
        s_ps[slot].ticks++;
        if (bi.run_state != TH_STATE_RUNNING || (bi.flags & TH_FLAGS_IDLE)) continue;
        uint64_t pcs[PROF_DEPTH]; int np = 0;
        if (thread_suspend(s_th[i]) != KERN_SUCCESS) continue;
        arm_thread_state64_t st; mach_msg_type_number_t sc = ARM_THREAD_STATE64_COUNT;
        if (thread_get_state(s_th[i], ARM_THREAD_STATE64, (thread_state_t)&st, &sc) == KERN_SUCCESS) {
            pcs[np++] = prof_strip((uint64_t)arm_thread_state64_get_pc(st));
            uint64_t fp = prof_strip((uint64_t)arm_thread_state64_get_fp(st));
            const uintptr_t lo = s_ps[slot].lo, hi = s_ps[slot].hi;
            while (np < PROF_DEPTH && fp && !(fp & 7) && fp >= lo && fp + 16 <= hi) {
                const uint64_t* f = (const uint64_t*)(uintptr_t)fp;
                const uint64_t nfp = f[0], ret = prof_strip(f[1]);
                if (!ret) break;
                pcs[np++] = ret - 4;                  /* the call, not the instruction after it */
                if (nfp <= fp) break;
                fp = nfp;
            }
        }
        thread_resume(s_th[i]);
        if (!np) continue;
        s_ps[slot].run++;
        prof_add(slot, pcs[0], 0);
        for (int j = 0; j < np; j++) prof_add(slot, pcs[j], 1);
    }
    mach_port_deallocate(mach_task_self(), self);
}

/* Function names. The executable keeps its symbol table (LC_SYMTAB, local
 * symbols too), mapped with __LINKEDIT: sorted once, a pc is a binary search.
 * dladdr does the same by walking ~75k symbols per call -- seconds per report.
 * Other images (system libraries) go through dladdr, cached per pc. */
#include <mach-o/dyld.h>
#include <mach-o/loader.h>
#include <mach-o/nlist.h>

typedef struct { uint64_t addr; const char* name; } prof_sym_t;
static prof_sym_t* s_syms;
static size_t      s_nsyms;
static uint64_t    s_exe_lo, s_exe_hi, s_text_end;

static int prof_sym_cmp(const void* a, const void* b)
{
    const uint64_t x = ((const prof_sym_t*)a)->addr, y = ((const prof_sym_t*)b)->addr;
    return x < y ? -1 : x > y;
}

static void prof_load_symbols(void)
{
    const struct mach_header_64* mh = (const struct mach_header_64*)_dyld_get_image_header(0);
    const intptr_t slide = _dyld_get_image_vmaddr_slide(0);
    if (!mh || mh->magic != MH_MAGIC_64) return;
    const struct symtab_command* st = NULL;
    const struct segment_command_64 *le = NULL, *text = NULL;
    const struct load_command* lc = (const struct load_command*)(mh + 1);
    for (uint32_t i = 0; i < mh->ncmds; i++) {
        if (lc->cmd == LC_SYMTAB) st = (const struct symtab_command*)lc;
        else if (lc->cmd == LC_SEGMENT_64) {
            const struct segment_command_64* sg = (const struct segment_command_64*)lc;
            if (!strcmp(sg->segname, "__LINKEDIT")) le = sg;
            else if (!strcmp(sg->segname, "__TEXT")) text = sg;
        }
        lc = (const struct load_command*)((const char*)lc + lc->cmdsize);
    }
    if (!st || !le || !text || !st->nsyms) return;
    const uintptr_t base = (uintptr_t)slide + (uintptr_t)le->vmaddr - (uintptr_t)le->fileoff;
    const struct nlist_64* nl = (const struct nlist_64*)(base + st->symoff);
    const char* strs = (const char*)(base + st->stroff);
    s_syms = malloc(st->nsyms * sizeof *s_syms);
    if (!s_syms) return;
    size_t n = 0;
    for (uint32_t i = 0; i < st->nsyms; i++) {
        if ((nl[i].n_type & N_STAB) || (nl[i].n_type & N_TYPE) != N_SECT || !nl[i].n_value) continue;
        if (nl[i].n_un.n_strx >= st->strsize) continue;
        s_syms[n].addr = nl[i].n_value + (uint64_t)slide;
        s_syms[n].name = strs + nl[i].n_un.n_strx;
        n++;
    }
    qsort(s_syms, n, sizeof *s_syms, prof_sym_cmp);
    s_nsyms = n;
    s_exe_lo = text->vmaddr + (uint64_t)slide;
    s_exe_hi = s_text_end = s_exe_lo + text->vmsize;
    const struct section_64* sec = (const struct section_64*)(text + 1);
    for (uint32_t i = 0; i < text->nsects; i++)       /* just __text: the stubs after it are not the last function */
        if (!strcmp(sec[i].sectname, "__text")) { s_exe_hi = sec[i].addr + sec[i].size + (uint64_t)slide; break; }
    fprintf(stderr, "[ios] profiler: %zu symbols\n", n);
}

/* "_Z13func_00314BD4P11ppu_context" -> "func_00314BD4": enough C++ to read. */
static void prof_pretty(const char* s, int macho, char* out, size_t n)
{
    if (macho && s[0] == '_') s++;                    /* the symbol table's C prefix (dladdr drops it) */
    if (s[0] == '_' && s[1] == 'Z' && isdigit((unsigned char)s[2])) {
        char* e; const long l = strtol(s + 2, &e, 10);
        snprintf(out, n, "%.*s", (int)l, e);
    } else snprintf(out, n, "%.60s", s);
}

/* The function a pc is in: a key (its start) and, when asked, its name. */
static uint64_t prof_func(uint64_t pc, char* name, size_t n)
{
    if (s_nsyms && pc >= s_exe_lo && pc < s_exe_hi) {
        size_t lo = 0, hi = s_nsyms;
        while (hi - lo > 1) { const size_t mid = (lo + hi) / 2; if (s_syms[mid].addr <= pc) lo = mid; else hi = mid; }
        if (s_syms[lo].addr <= pc) {
            if (name) prof_pretty(s_syms[lo].name, 1, name, n);
            return s_syms[lo].addr;
        }
    }
    if (s_nsyms && pc >= s_exe_hi && pc < s_text_end) {      /* calls through the stubs */
        if (name) snprintf(name, n, "(stubs)");
        return s_exe_hi;
    }
    static struct { uint64_t pc, key; char name[72]; } cache[2048];
    const unsigned h = (unsigned)((pc >> 2) * 2654435761u) & 2047u;
    if (cache[h].pc != pc) {
        Dl_info di; memset(&di, 0, sizeof di);
        cache[h].pc = pc;
        cache[h].key = pc;
        if (dladdr((void*)(uintptr_t)pc, &di) && di.dli_sname) {
            cache[h].key = (uint64_t)(uintptr_t)di.dli_saddr;
            prof_pretty(di.dli_sname, 0, cache[h].name, sizeof cache[h].name);
        } else if (di.dli_fname)
            snprintf(cache[h].name, sizeof cache[h].name, "%s+0x%llx", basename((char*)di.dli_fname),
                     (unsigned long long)(pc - (uint64_t)(uintptr_t)di.dli_fbase));
        else snprintf(cache[h].name, sizeof cache[h].name, "0x%llx", (unsigned long long)pc);
    }
    if (name) snprintf(name, n, "%s", cache[h].name);
    return cache[h].key;
}

typedef struct { uint64_t key; uint32_t n; char name[72]; } prof_agg_t;
enum { PROF_AGG = 4096 };

static int prof_agg_cmp(const void* a, const void* b)
{
    const uint32_t x = ((const prof_agg_t*)a)->n, y = ((const prof_agg_t*)b)->n;
    return x < y ? 1 : x > y ? -1 : 0;
}

static void prof_report(double secs)
{
    static prof_agg_t agg[PROF_AGG];
    int order[PROF_SLOTS], no = 0;
    for (int k = 0; k < s_nps; k++) if (s_ps[k].run) order[no++] = k;
    for (int a = 0; a < no; a++)                      /* busiest first */
        for (int b = a + 1; b < no; b++)
            if (s_ps[order[b]].run > s_ps[order[a]].run) { const int t = order[a]; order[a] = order[b]; order[b] = t; }
    fprintf(stderr, "[prof] %.0f s, hottest threads (%% of the thread's busy samples; lost %u)\n", secs, s_ph_lost);
    for (int oi = 0; oi < no && oi < 10; oi++) {
        const int k = order[oi];
        const prof_slot_t* ps = &s_ps[k];
        if (ps->run * 20 < ps->ticks) break;          /* under 5% busy */
        for (int kind = 0; kind < 2; kind++) {
            memset(agg, 0, sizeof agg);
            uint64_t top_pc[4] = {0}; uint32_t top_n[4] = {0};
            for (int h = 0; h < PROF_HASH; h++) {
                const prof_ent_t* e = &s_ph[h];
                if (!e->used || e->slot != k || e->kind != kind) continue;
                if (kind == 0)
                    for (int s = 0; s < 4; s++)
                        if (e->n > top_n[s]) {
                            for (int m = 3; m > s; m--) { top_n[m] = top_n[m - 1]; top_pc[m] = top_pc[m - 1]; }
                            top_n[s] = e->n; top_pc[s] = e->pc; break;
                        }
                const uint64_t key = prof_func(e->pc, NULL, 0);
                unsigned j = (unsigned)((key >> 2) * 2654435761u) & (PROF_AGG - 1);
                for (int probe = 0; probe < PROF_AGG; probe++, j = (j + 1) & (PROF_AGG - 1)) {
                    if (agg[j].key == key) break;
                    if (!agg[j].key) { agg[j].key = key; prof_func(e->pc, agg[j].name, sizeof agg[j].name); break; }
                }
                if (agg[j].key == key) agg[j].n += e->n;
            }
            int na = 0;                               /* compact, then sort */
            for (int j = 0; j < PROF_AGG; j++) if (agg[j].key) agg[na++] = agg[j];
            qsort(agg, (size_t)na, sizeof agg[0], prof_agg_cmp);
            char line[1400];
            int o = kind == 0
                ? snprintf(line, sizeof line, "[prof]  %s busy %.0f%% | self:", ps->name, 100.0 * ps->run / (ps->ticks ? ps->ticks : 1))
                : snprintf(line, sizeof line, "[prof]  %s | incl:", ps->name);
            int shown = 0;
            for (int a = 0; a < na && shown < 12 && o < (int)sizeof line - 100; a++) {
                const double pct = 100.0 * agg[a].n / ps->run;
                if (kind == 1 && pct > 99.5) continue;    /* thread entry frames */
                if (pct < 1.0) break;
                o += snprintf(line + o, sizeof line - o, " %s %.0f%%,", agg[a].name, pct);
                shown++;
            }
            if (kind == 0 && s_nsyms) {
                o += snprintf(line + o, sizeof line - o, " | pcs:");
                for (int s = 0; s < 4 && top_n[s]; s++)
                    if (top_pc[s] >= s_exe_lo && top_pc[s] < s_exe_hi)
                        o += snprintf(line + o, sizeof line - o, " exe+0x%llx %u",
                                      (unsigned long long)(top_pc[s] - s_exe_lo), top_n[s]);
            }
            fprintf(stderr, "%s\n", line);
        }
    }
    memset(s_ph, 0, sizeof s_ph);
    s_ph_lost = 0;
    s_nps = 0;                                        /* slots are rebuilt from the live threads */
}

static void* prof_thread(void* arg)
{
    const int hz = (int)(intptr_t)arg;
    pthread_setname_np("ps3ios.prof");
    const long period_ns = 1000000000L / hz;
    struct timespec t0, now;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    int ticks = 0;
    prof_load_symbols();
    prof_refresh();
    for (;;) {
        struct timespec d = { 0, period_ns };
        nanosleep(&d, NULL);
        if (__atomic_load_n(&s_gate_closed, __ATOMIC_ACQUIRE)) {   /* paused: start over */
            memset(s_ph, 0, sizeof s_ph); s_nps = 0; prof_refresh(); clock_gettime(CLOCK_MONOTONIC, &t0); ticks = 0;
            continue;
        }
        if (++ticks % hz == 0) prof_refresh();        /* threads come and go */
        prof_tick();
        clock_gettime(CLOCK_MONOTONIC, &now);
        const double dt = (double)(now.tv_sec - t0.tv_sec) + (now.tv_nsec - t0.tv_nsec) / 1e9;
        if (dt >= 10.0) { prof_report(dt); prof_refresh(); t0 = now; }
    }
    return NULL;
}

static void perf_start(void)
{
    pthread_t t;
    if (pthread_create(&t, NULL, perf_thread, NULL) == 0) pthread_detach(t);
    const char* e = getenv("PS3_IOS_PROF");
    const int hz = e ? atoi(e) : 0;
    if (hz > 0) {
        pthread_attr_t attr;
        pthread_attr_init(&attr);
        pthread_attr_set_qos_class_np(&attr, QOS_CLASS_USER_INTERACTIVE, 0);
        if (pthread_create(&t, &attr, prof_thread, (void*)(intptr_t)(hz > 1000 ? 1000 : hz)) == 0) {
            pthread_detach(t);
            fprintf(stderr, "[ios] sampling profiler at %d Hz\n", hz > 1000 ? 1000 : hz);
        }
        pthread_attr_destroy(&attr);
    }
}

/* PS3_IOS_FPS=1: the frame rate in a corner of the screen. */
static void fps_label_install(UIView* host)
{
    const char* e = getenv("PS3_IOS_FPS");
    if (!e || atoi(e) == 0) return;
    UILabel* l = [[UILabel alloc] initWithFrame:CGRectMake(8, 8, 150, 20)];
    l.font = [UIFont monospacedDigitSystemFontOfSize:13 weight:UIFontWeightSemibold];
    l.textColor = [UIColor colorWithRed:1 green:1 blue:0.4 alpha:1];
    l.backgroundColor = [UIColor colorWithWhite:0 alpha:0.45];
    l.textAlignment = NSTextAlignmentCenter;
    l.layer.cornerRadius = 4; l.layer.masksToBounds = YES;
    l.userInteractionEnabled = NO;
    l.text = @"-- fps";
    [host addSubview:l];
    [NSTimer scheduledTimerWithTimeInterval:1.0 repeats:YES block:^(NSTimer* tm) {
        (void)tm;
        const unsigned v = s_fps_x10, d = s_dfps_x10;
        NSString* t = !v ? @"-- fps" : d > v + 5 ? [NSString stringWithFormat:@"%u fps (%u)", d / 10, v / 10]
                                                 : [NSString stringWithFormat:@"%u fps", v / 10];
        /* The settings panel's performance trace: armed, recording, written. */
        static int last_st; static int saved_shown;
        double left = 0;
        const int st = ps3_ftrace_status ? ps3_ftrace_status(&left) : 0;
        if (st == 3 && last_st == 2) saved_shown = 6;
        last_st = st;
        if (st == 1) t = [NSString stringWithFormat:@"%@  REC in %.0f", t, ceil(left)];
        else if (st == 2) t = [NSString stringWithFormat:@"%@  REC %.0f", t, ceil(left)];
        else if (saved_shown > 0) { saved_shown--; t = [NSString stringWithFormat:@"%@  saved", t]; }
        l.textColor = (st == 1 || st == 2) ? [UIColor colorWithRed:1 green:0.35 blue:0.35 alpha:1]
                                           : [UIColor colorWithRed:1 green:1 blue:0.4 alpha:1];
        l.text = t;
        [l.superview bringSubviewToFront:l];
    }];
}

/* ---- the program thread --------------------------------------------------------- */

static char** s_argv;
static int    s_argc;

static void* entry_thread(void* arg)
{
    (void)arg;
    pthread_setname_np("ps3-entry");
    fprintf(stderr, "[ios] program thread QoS 0x%x\n", (unsigned)qos_class_self());
    fprintf(stderr, "[ios] starting the program:");
    for (int i = 0; i < s_argc; i++) fprintf(stderr, " %s", s_argv[i]);
    fprintf(stderr, "\n");
    const int rc = ps3_ios_entry(s_argc, s_argv);
    fprintf(stderr, "[ios] the program returned %d\n", rc);
    fflush(stdout); fflush(stderr);
    exit(rc);
    return NULL;
}

static NSString* documents_dir(void)
{
    return NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES).firstObject;
}

static void redirect_logs(NSString* docs)
{
    if (getenv("PS3_IOS_NO_LOGFILE")) return;
    NSString* dir = [docs stringByAppendingPathComponent:@"logs"];
    [[NSFileManager defaultManager] createDirectoryAtPath:dir withIntermediateDirectories:YES
                                               attributes:nil error:nil];
    char stamp[32];
    const time_t now = time(NULL);
    strftime(stamp, sizeof stamp, "%Y%m%d-%H%M%S", localtime(&now));
    NSString* path = [dir stringByAppendingPathComponent:
                      [NSString stringWithFormat:@"run-%s.log", stamp]];
    if (freopen(path.fileSystemRepresentation, "a", stderr)) {
        dup2(fileno(stderr), fileno(stdout));
        setvbuf(stderr, NULL, _IONBF, 0);
        setvbuf(stdout, NULL, _IOLBF, 0);
        NSString* latest = [dir stringByAppendingPathComponent:@"latest.log"];
        unlink(latest.fileSystemRepresentation);
        symlink(path.lastPathComponent.fileSystemRepresentation, latest.fileSystemRepresentation);
    }
}

static NSArray<NSString*>* read_lines(NSString* path)
{
    NSString* text = [NSString stringWithContentsOfFile:path encoding:NSUTF8StringEncoding error:nil];
    if (!text) return @[];
    NSMutableArray* out = [NSMutableArray array];
    for (NSString* raw in [text componentsSeparatedByCharactersInSet:[NSCharacterSet newlineCharacterSet]]) {
        NSString* l = [raw stringByTrimmingCharactersInSet:[NSCharacterSet whitespaceCharacterSet]];
        if (l.length && ![l hasPrefix:@"#"]) [out addObject:l];
    }
    return out;
}

/* $DOCS -> Documents, $LIBRARY -> Library (where caches belong: not shown in
 * the Files app, not backed up as user files). */
static NSString* expand(NSString* s, NSString* docs)
{
    NSString* lib = NSSearchPathForDirectoriesInDomains(NSLibraryDirectory, NSUserDomainMask, YES).firstObject;
    s = [s stringByReplacingOccurrencesOfString:@"$DOCS" withString:docs];
    return [s stringByReplacingOccurrencesOfString:@"$LIBRARY" withString:lib ?: docs];
}

static void build_args_and_env(NSString* docs)
{
    /* Info.plist PS3Env: the program's defaults (what run.sh sets on a Mac). */
    NSDictionary* env = [[NSBundle mainBundle] objectForInfoDictionaryKey:@"PS3Env"];
    NSMutableOrderedSet<NSString*>* defaults = [NSMutableOrderedSet orderedSet];
    if ([env isKindOfClass:[NSDictionary class]])
        for (NSString* k in env) {
            id v = env[k];
            if (![v isKindOfClass:[NSString class]]) continue;
            setenv(k.UTF8String, expand(v, docs).UTF8String, 1);
            [defaults addObject:k];
        }
    /* Documents/env.txt overrides them. */
    for (NSString* l in read_lines([docs stringByAppendingPathComponent:@"env.txt"])) {
        const NSRange eq = [l rangeOfString:@"="];
        if (eq.location == NSNotFound || eq.location == 0) continue;
        NSString* k = [l substringToIndex:eq.location];
        NSString* v = expand([l substringFromIndex:eq.location + 1], docs);
        setenv(k.UTF8String, v.UTF8String, 1);
        [defaults removeObject:k];
        fprintf(stderr, "[ios] env %s=%s\n", k.UTF8String, v.UTF8String);
    }
    /* The settings panel's frame rate (PS3FrameRate: 0 generated 30, 1 real
     * up to 30, 2 real steady 20; build 16's PS3FrameGen switch counts as 0
     * or 1), kept between starts; PS3_FRAMEGEN / PS3_FPS_LOCK lines in
     * env.txt win over it. */
    {
        NSUserDefaults* ud = [NSUserDefaults standardUserDefaults];
        NSInteger rate = -1;
        if ([ud objectForKey:@"PS3FrameRate"] != nil) rate = [ud integerForKey:@"PS3FrameRate"];
        else if ([ud objectForKey:@"PS3FrameGen"] != nil) rate = 1;
        /* Build 18 dropped the panel's frame generation choice: a saved 0
         * (build 17's "30 (gen.)") becomes real frames up to 30. */
        if (rate == 0) { rate = 1; [ud setInteger:1 forKey:@"PS3FrameRate"]; }
        if (rate >= 0 && rate <= 2) {
            if ([defaults containsObject:@"PS3_FRAMEGEN"]) setenv("PS3_FRAMEGEN", rate == 0 ? "1" : "0", 1);
            if ([defaults containsObject:@"PS3_FPS_LOCK"]) setenv("PS3_FPS_LOCK", rate == 2 ? "20" : "30", 1);
            fprintf(stderr, "[ios] frame rate: %s (settings panel)\n",
                    rate == 0 ? "30 with frame generation" : rate == 1 ? "real frames up to 30" : "real frames, steady 20");
        }
    }
    /* PS3_ASPECT=screen: the device's own shape in landscape, in pixels (the
     * toolkit and the game's hor+ patch take w:h). */
    { const char* a = getenv("PS3_ASPECT");
      if (a && !strcasecmp(a, "screen")) {
          const CGSize n = UIScreen.mainScreen.nativeBounds.size;
          char v[48];
          snprintf(v, sizeof v, "%ld:%ld", lround(MAX(n.width, n.height)), lround(MIN(n.width, n.height)));
          setenv("PS3_ASPECT", v, 1);
          fprintf(stderr, "[ios] PS3_ASPECT=screen -> %s\n", v);
      } }
    /* Which variables are only these defaults: the in-game menu's saved
     * settings (and the settings panel's, the same file) win over a default,
     * not over a line of env.txt (ps3_overlay.mm env_user_set). */
    setenv("PS3_ENV_DEFAULTS", [defaults.array componentsJoinedByString:@","].UTF8String, 1);
    NSMutableArray<NSString*>* args = [NSMutableArray arrayWithObject:
        [[NSBundle mainBundle] executablePath] ?: @"ps3"];
    NSArray* builtin = [[NSBundle mainBundle] objectForInfoDictionaryKey:@"PS3Args"];
    if ([builtin isKindOfClass:[NSArray class]])
        for (id a in builtin) if ([a isKindOfClass:[NSString class]]) [args addObject:expand(a, docs)];
    for (NSString* a in read_lines([docs stringByAppendingPathComponent:@"args.txt"]))
        [args addObject:expand(a, docs)];
    s_argc = (int)args.count;
    s_argv = calloc((size_t)s_argc + 1, sizeof(char*));
    for (int i = 0; i < s_argc; i++) s_argv[i] = strdup(args[i].UTF8String);
}

/* ---- UIKit ------------------------------------------------------------------------- */

@interface PS3ViewController : UIViewController
@end
@implementation PS3ViewController
- (void)loadView
{
    PS3MetalView* v = [[PS3MetalView alloc] initWithFrame:[UIScreen mainScreen].bounds];
    v.backgroundColor = [UIColor blackColor];
    v.multipleTouchEnabled = YES;
    self.view = v;
}
- (void)viewDidLayoutSubviews
{
    [super viewDidLayoutSubviews];
    CAMetalLayer* layer = (CAMetalLayer*)self.view.layer;
    layer.contentsScale = self.view.window.screen.nativeScale ?: [UIScreen mainScreen].nativeScale;
    if (!s_layer) {
        s_layer = layer;
        dispatch_semaphore_signal(s_layer_ready);
    }
}
- (BOOL)prefersStatusBarHidden { return YES; }
- (BOOL)prefersHomeIndicatorAutoHidden { return YES; }
- (UIRectEdge)preferredScreenEdgesDeferringSystemGestures { return UIRectEdgeAll; }
- (UIInterfaceOrientationMask)supportedInterfaceOrientations { return UIInterfaceOrientationMaskLandscape; }
@end

/* iOS 27 ends apps that do not adopt the scene lifecycle (UIKit traps in
 * _UIApplicationEvaluateRuntimeIssueForNoSceneLifecycleAdoption before
 * anything of ours runs), so the window and pause/resume live in a scene
 * delegate; the app delegate does the once-per-process setup. */

static void start_program_once(void)
{
    static int started;
    if (started) return;
    started = 1;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 64u << 20);
    /* The guest's main PPU thread runs here: the game's critical path (frame
     * logic, SPU job kicks and waits). On a Mac it is the process's main
     * thread, already top class; a plain pthread would start at
     * QOS_CLASS_DEFAULT, below the USER_INTERACTIVE SPU and RSX threads
     * (PS3_QOS), and lose the two performance cores to them. */
    pthread_attr_set_qos_class_np(&attr, QOS_CLASS_USER_INTERACTIVE, 0);
    pthread_t t;
    if (pthread_create(&t, &attr, entry_thread, NULL) != 0)
        fprintf(stderr, "[ios] cannot start the program thread\n");
    pthread_attr_destroy(&attr);
    perf_start();
}

@interface PS3SceneDelegate : UIResponder <UIWindowSceneDelegate>
@property (strong, nonatomic) UIWindow* window;
@end
@implementation PS3SceneDelegate
- (void)scene:(UIScene*)scene willConnectToSession:(UISceneSession*)session options:(UISceneConnectionOptions*)opts
{
    (void)session; (void)opts;
    if (![scene isKindOfClass:[UIWindowScene class]]) return;
    self.window = [[UIWindow alloc] initWithWindowScene:(UIWindowScene*)scene];
    self.window.rootViewController = [PS3ViewController new];
    [self.window makeKeyAndVisible];
    fprintf(stderr, "[ios] scene connected\n");
    if (ps3_ios_touch_install(self.window.rootViewController.view))
        fprintf(stderr, "[ios] touch controls: on-screen DualShock overlay\n");
    fps_label_install(self.window.rootViewController.view);
    touch_controls_update();
    start_program_once();
}
- (void)sceneWillResignActive:(UIScene*)scene
{
    (void)scene;
    fprintf(stderr, "[ios] will resign active: pausing\n");
    if (rsx_metal_pipeline_archive_flush) {
        /* A background task: iOS lets the write finish after the app leaves the screen. */
        __block UIBackgroundTaskIdentifier bt = UIBackgroundTaskInvalid;
        bt = [UIApplication.sharedApplication beginBackgroundTaskWithName:@"pipeline archive" expirationHandler:^{
            [UIApplication.sharedApplication endBackgroundTask:bt]; bt = UIBackgroundTaskInvalid; }];
        dispatch_async(dispatch_get_global_queue(QOS_CLASS_UTILITY, 0), ^{
            rsx_metal_pipeline_archive_flush();
            dispatch_async(dispatch_get_main_queue(), ^{
                if (bt != UIBackgroundTaskInvalid) { [UIApplication.sharedApplication endBackgroundTask:bt]; bt = UIBackgroundTaskInvalid; } });
        });
    }
    gate_close();
}
- (void)sceneDidEnterBackground:(UIScene*)scene
{
    (void)scene;
    fprintf(stderr, "[ios] entered background\n");
    gate_wait_parked(2.0);
}
- (void)sceneDidBecomeActive:(UIScene*)scene
{
    (void)scene;
    fprintf(stderr, "[ios] did become active: resuming\n");
    gate_open();
}
@end

@interface PS3AppDelegate : UIResponder <UIApplicationDelegate>
@end
@implementation PS3AppDelegate
- (BOOL)application:(UIApplication*)app didFinishLaunchingWithOptions:(NSDictionary*)opts
{
    (void)opts;
    NSString* docs = documents_dir();
    redirect_logs(docs);
    chdir(docs.fileSystemRepresentation);
    build_args_and_env(docs);
    UIDevice* d = [UIDevice currentDevice];
    NSDictionary* info = [[NSBundle mainBundle] infoDictionary];
    fprintf(stderr, "[ios] %s %s build %s, %s %s, Documents: %s\n",
            [info[@"CFBundleIdentifier"] UTF8String], [info[@"CFBundleShortVersionString"] UTF8String],
            [info[@"CFBundleVersion"] UTF8String], d.systemName.UTF8String,
            d.systemVersion.UTF8String, docs.fileSystemRepresentation);
    {
        NSDictionary* fs = [[NSFileManager defaultManager] attributesOfFileSystemForPath:docs error:nil];
        fprintf(stderr, "[ios] languages: %s; free space %.2f GB; thermal state %ld\n",
                [[[NSLocale preferredLanguages] componentsJoinedByString:@", "] UTF8String],
                [fs[NSFileSystemFreeSize] doubleValue] / 1e9,
                (long)[NSProcessInfo processInfo].thermalState);
        [[NSNotificationCenter defaultCenter] addObserverForName:NSProcessInfoThermalStateDidChangeNotification
            object:nil queue:nil usingBlock:^(NSNotification* n) {
                (void)n;
                static const char* const k[] = { "nominal", "fair", "serious", "critical" };
                const long t = (long)[NSProcessInfo processInfo].thermalState;
                fprintf(stderr, "[ios] thermal state: %s\n", (t >= 0 && t < 4) ? k[t] : "?");
            }];
    }

    app.idleTimerDisabled = YES;
    ps3_ios_sdl_prepare();

    [[NSNotificationCenter defaultCenter] addObserverForName:GCControllerDidConnectNotification
        object:nil queue:[NSOperationQueue mainQueue] usingBlock:^(NSNotification* n) {
            (void)n; touch_controls_update(); }];
    [[NSNotificationCenter defaultCenter] addObserverForName:GCControllerDidDisconnectNotification
        object:nil queue:[NSOperationQueue mainQueue] usingBlock:^(NSNotification* n) {
            (void)n; touch_controls_update(); }];
    return YES;
}
- (UISceneConfiguration*)application:(UIApplication*)app
    configurationForConnectingSceneSession:(UISceneSession*)session options:(UISceneConnectionOptions*)opts
{
    (void)app; (void)opts;
    UISceneConfiguration* c = [[UISceneConfiguration alloc] initWithName:@"Default Configuration"
                                                             sessionRole:session.role];
    c.delegateClass = [PS3SceneDelegate class];
    return c;
}
- (void)applicationDidReceiveMemoryWarning:(UIApplication*)app { (void)app; fprintf(stderr, "[ios] MEMORY WARNING\n"); }
@end

int main(int argc, char* argv[])
{
    s_layer_ready = dispatch_semaphore_create(0);
    @autoreleasepool {
        return UIApplicationMain(argc, argv, nil, NSStringFromClass([PS3AppDelegate class]));
    }
}
