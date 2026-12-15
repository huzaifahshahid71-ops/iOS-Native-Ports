// Minecraft: Story Mode - The Complete Adventure (010059C002AC2000): the host side of the modules this port doesn't
// load. The game ships main + sdk + three subsdks; main imports only these from them:
//   subsdk0 (libcurl: Telltale's online features): offline - every transfer fails to connect
//   subsdk1 (the NVIDIA driver: nvnBootstrapLoader, nv::*): runtime/hle/nvn_boot.c, vi.c, and SetGraphicsDevtoolsAllocator
//   subsdk2 (nn::vi on hosbinder): the calls vi.c doesn't have yet
// plus glslc* (NVIDIA's online GLSL compiler: no module defines it - the retail game ships its shaders compiled; if it
// is ever called it fails, logged) and the touch screen (nn::hid::GetTouchScreenStates, from the host's touches:
// the game's own touch controls - the port draws no controller of its own).
#include <math.h>
#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>

#include "../hle.h"
#include "../kernel.h"

// ------------------------------------------------------------------ nn::vi (subsdk2)
HLE_FUNC("_ZN2nn2vi11CreateLayerEPPNS0_5LayerEPNS0_7DisplayEiiNS0_11PixelFormatE", vi_create_layer_fmt) {
    LOG("[vi] CreateLayer %dx%d format %d\n", (int)c->x[2], (int)c->x[3], (int)c->x[4]);
    *(uint64_t *)(uintptr_t)c->x[0] = (uint64_t)hle_alloc(0x100);
    c->x[0] = 0;
}
// The display the game is told about: 720 lines (handheld) at the screen's own shape - Telltale's engine renders and
// lays out its UI for the size it gets, so a phone's 19.5:9 screen is filled with a wider picture, not a stretched one.
// MCSM_ASPECT=<w/h> overrides (the Mac: 16:9 by default). The width: a multiple of 16, 1280 (16:9) to 1664 (2.31:1).
int mcsm_display_width(void) {
    static int w;
    if (w) return w;
    double a = 16.0 / 9.0;
#if TARGET_OS_IPHONE
    extern double ios_screen_aspect(void);
    a = ios_screen_aspect();
#endif
    if (getenv("MCSM_ASPECT")) a = atof(getenv("MCSM_ASPECT"));
    int v = (int)lround(720.0 * a / 16.0) * 16;
    w = v < 1280 ? 1280 : v > 1664 ? 1664 : v;
    LOG("[vi] display %dx720 (screen aspect %.3f)\n", w, a);
    return w;
}

HLE_FUNC("_ZN2nn2vi20GetDisplayResolutionEPiS1_PKNS0_7DisplayE", vi_get_display_resolution) {
    if (c->x[0]) *(int32_t *)(uintptr_t)c->x[0] = mcsm_display_width();
    if (c->x[1]) *(int32_t *)(uintptr_t)c->x[1] = 720;
    c->x[0] = 0;
}
HLE_FUNC("_ZN2nn2vi18SetLayerVisibilityEPNS0_5LayerEb", vi_set_layer_visibility) { c->x[0] = 0; }
HLE_FUNC("_ZN2nn2vi19SetLayerScalingModeEPNS0_5LayerENS0_11ScalingModeE", vi_set_layer_scaling) { c->x[0] = 0; }

// ------------------------------------------------------------------ nv:: (subsdk1)
HLE_FUNC("_ZN2nv28SetGraphicsDevtoolsAllocatorEPFPvmmS0_EPFvS0_S0_EPFS0_S0_mS0_ES0_", nv_set_devtools_allocator) { (void)c; }

// ------------------------------------------------------------------ glslc (no module: never expected to run)
static void glslc_called(Cpu *c, const char *name) {
    static int n;
    if (n++ < 20) LOG("[glslc] %s called (lr %llx): no online shader compiler, failing\n", name, (unsigned long long)c->x[30]);
    c->x[0] = 0;
}
HLE_FUNC("glslcInitialize", glslc_initialize) { glslc_called(c, "glslcInitialize"); }
HLE_FUNC("glslcFinalize", glslc_finalize) { glslc_called(c, "glslcFinalize"); }
HLE_FUNC("glslcCompile", glslc_compile) { glslc_called(c, "glslcCompile"); }
HLE_FUNC("glslcCompileSpecialized", glslc_compile_specialized) { glslc_called(c, "glslcCompileSpecialized"); }
HLE_FUNC("glslcCompilePreSpecialized", glslc_compile_prespecialized) { glslc_called(c, "glslcCompilePreSpecialized"); }
HLE_FUNC("glslcSetAllocator", glslc_set_allocator) { glslc_called(c, "glslcSetAllocator"); }
HLE_FUNC("glslcGetVersion", glslc_get_version) { glslc_called(c, "glslcGetVersion"); c->x[1] = 0; }
// (returns GLSLCoptions by value - through x8 - left as the caller's: only logged)
HLE_FUNC("glslcGetDefaultOptions", glslc_get_default_options) { glslc_called(c, "glslcGetDefaultOptions"); }

// ------------------------------------------------------------------ libcurl (subsdk0): offline
#define CURLE_OK 0
#define CURLE_COULDNT_CONNECT 7
static void curl_log(Cpu *c, const char *what) {
    static int n;
    if (n++ < 30) LOG("[curl] %s (lr %llx)\n", what, (unsigned long long)c->x[30]);
}
HLE_FUNC("curl_global_init", curl_global_init_) { curl_log(c, "global_init"); c->x[0] = CURLE_OK; }
HLE_FUNC("curl_global_cleanup", curl_global_cleanup_) { (void)c; }
HLE_FUNC("curl_easy_init", curl_easy_init_) {  // a handle the other calls accept and ignore
    curl_log(c, "easy_init");
    c->x[0] = (uint64_t)hle_alloc(64);
}
HLE_FUNC("curl_easy_cleanup", curl_easy_cleanup_) { (void)c; }
HLE_FUNC("curl_easy_reset", curl_easy_reset_) { (void)c; }
HLE_FUNC("curl_easy_setopt", curl_easy_setopt_) { c->x[0] = CURLE_OK; }
HLE_FUNC("curl_easy_perform", curl_easy_perform_) { curl_log(c, "easy_perform: offline"); c->x[0] = CURLE_COULDNT_CONNECT; }
HLE_FUNC("curl_easy_getinfo", curl_easy_getinfo_) {  // (response code, sizes, times: 0)
    if (c->x[2]) *(uint64_t *)(uintptr_t)c->x[2] = 0;
    c->x[0] = CURLE_OK;
}
HLE_FUNC("curl_slist_append", curl_slist_append_) {  // {char *data; curl_slist *next}: the list grows, never read
    uint64_t *node = hle_alloc(16);
    node[0] = c->x[1], node[1] = c->x[0];
    c->x[0] = (uint64_t)node;
}
HLE_FUNC("curl_slist_free_all", curl_slist_free_all_) { (void)c; }

// ------------------------------------------------------------------ touch screen
// The host's fingers (runtime/hle/input.c touch_screen_event: SDL fingers on iOS, the left mouse button on a Mac),
// in the game's screen space (mcsm_display_width() x 720), mapped through the presented image's rectangle (nvn/metal.m).
#define MAX_TOUCH 16
typedef struct { bool down; int64_t id; float x, y; uint64_t since_ns; } Finger;
static Finger fingers[MAX_TOUCH];
static pthread_mutex_t touch_lock = PTHREAD_MUTEX_INITIALIZER;
static _Atomic float view_x, view_y, view_w = 1, view_h = 1;  // the game image within the window, 0..1
static _Atomic int64_t touch_sampling;

void touch_set_view(double x, double y, double w, double h) {
    if (w <= 0 || h <= 0) return;
    view_x = (float)x, view_y = (float)y, view_w = (float)w, view_h = (float)h;
}

// A finger down / moved / up at (nx, ny), window-relative 0..1
void touch_screen_set(int64_t id, bool down, float nx, float ny) {
    float gw = (float)mcsm_display_width();
    float gx = (nx - view_x) / view_w * gw, gy = (ny - view_y) / view_h * 720.0f;
    gx = gx < 0 ? 0 : gx > gw - 1 ? gw - 1 : gx;
    gy = gy < 0 ? 0 : gy > 719 ? 719 : gy;
    pthread_mutex_lock(&touch_lock);
    int slot = -1, free_slot = -1;
    for (int i = 0; i < MAX_TOUCH; i++) {
        if (fingers[i].down && fingers[i].id == id) slot = i;
        else if (!fingers[i].down && free_slot < 0) free_slot = i;
    }
    if (down) {
        if (slot < 0 && free_slot >= 0) {
            slot = free_slot;
            fingers[slot] = (Finger){true, id, gx, gy, plat_now_ns()};
        } else if (slot >= 0) {
            fingers[slot].x = gx, fingers[slot].y = gy;
        }
    } else if (slot >= 0) {
        fingers[slot].down = false;
    }
    pthread_mutex_unlock(&touch_lock);
}

// (tests: input.c TOUCH_<x>_<y>) a scripted finger, in game coordinates
void touch_script_set(bool down, int x, int y) {
    float vx = view_x, vy = view_y, vw = view_w, vh = view_h;
    touch_screen_set(-2, down, vx + (x + 0.5f) / (float)mcsm_display_width() * vw, vy + (y + 0.5f) / 720.0f * vh);
}

int touch_screen_count(void) {
    int n = 0;
    for (int i = 0; i < MAX_TOUCH; i++) n += fingers[i].down;
    return n;
}

HLE_FUNC("_ZN2nn3hid21InitializeTouchScreenEv", hid_init_touch) { LOG("[hid] touch screen initialized\n"); (void)c; }

// int GetTouchScreenStates<16>(TouchScreenState<16> *out, int count): newest first; one state - the current one.
// TouchScreenState<16> (0x290): {int64 samplingNumber; int32 count; int32 reserved; TouchState touches[16]}
// TouchState (0x28): {int64 deltaTime (ns); u32 attributes; int32 fingerId; int32 x, y, diameterX, diameterY,
// rotationAngle; int32 reserved}. The finger id is the slot (stable while the finger is down, as on the console).
HLE_FUNC("_ZN2nn3hid20GetTouchScreenStatesILm16EEEiPNS0_16TouchScreenStateIXT_EEEi", hid_touch_states) {
    uint8_t *out = (uint8_t *)(uintptr_t)c->x[0];
    int count = (int)c->x[1];
    if (!out || count <= 0) { c->x[0] = 0; return; }
    memset(out, 0, 0x290);
    *(int64_t *)out = ++touch_sampling;
    uint64_t now = plat_now_ns();
    int n = 0;
    pthread_mutex_lock(&touch_lock);
    for (int i = 0; i < MAX_TOUCH; i++) {
        if (!fingers[i].down) continue;
        uint8_t *t = out + 0x10 + n * 0x28;
        *(int64_t *)(t + 0x00) = (int64_t)(now - fingers[i].since_ns);
        *(uint32_t *)(t + 0x08) = 0;
        *(int32_t *)(t + 0x0C) = i;
        *(int32_t *)(t + 0x10) = (int32_t)fingers[i].x;
        *(int32_t *)(t + 0x14) = (int32_t)fingers[i].y;
        *(int32_t *)(t + 0x18) = 15;
        *(int32_t *)(t + 0x1C) = 15;
        n++;
    }
    pthread_mutex_unlock(&touch_lock);
    *(int32_t *)(out + 8) = n;
    static int last_n = -1;
    if (n != last_n && getenv("MCSM_LOG_TOUCH")) {
        last_n = n;
        LOG("[touch] %d down%s\n", n, n ? "" : " (all up)");
        if (n) LOG("[touch] first at %d,%d\n", *(int32_t *)(out + 0x20), *(int32_t *)(out + 0x24));
    }
    c->x[0] = 1;
}

RT_ON_RESET(touch_reset) {
    pthread_mutex_lock(&touch_lock);
    memset(fingers, 0, sizeof fingers);
    pthread_mutex_unlock(&touch_lock);
    touch_sampling = 0;
}

// ------------------------------------------------------------------ the network: offline, as a console without one
// (nifm:u / bsd:u / ldn have no services here: the SDK's own client code would wait on objects that never come)
#define NET_FAIL MAKE_RESULT(110, 1000)  // (nifm-style failure: "network not available")
HLE_FUNC("_ZN2nn4nifm10InitializeEv", nifm_initialize) { c->x[0] = 0; }
HLE_FUNC("_ZN2nn4nifm18IsNetworkAvailableEv", nifm_is_available) { c->x[0] = 0; }
HLE_FUNC("_ZN2nn4nifm27SubmitNetworkRequestAndWaitEv", nifm_submit_wait) { (void)c; }
HLE_FUNC("_ZN2nn4nifm20CancelNetworkRequestEv", nifm_cancel) { (void)c; }

HLE_FUNC("_ZN2nn3ldn10InitializeEv", ldn_initialize) { c->x[0] = MAKE_RESULT(203, 32); }  // (ldn: wireless off)
HLE_FUNC("_ZN2nn3ldn8FinalizeEv", ldn_finalize) { (void)c; }
HLE_FUNC("_ZN2nn3ldn15OpenAccessPointEv", ldn_open_ap) { c->x[0] = MAKE_RESULT(203, 32); }
HLE_FUNC("_ZN2nn3ldn16CloseAccessPointEv", ldn_close_ap) { c->x[0] = 0; }
HLE_FUNC("_ZN2nn3ldn13CreateNetworkERKNS0_13NetworkConfigERKNS0_14SecurityConfigERKNS0_10UserConfigE", ldn_create) { c->x[0] = MAKE_RESULT(203, 32); }
HLE_FUNC("_ZN2nn3ldn14DestroyNetworkEv", ldn_destroy) { c->x[0] = 0; }
HLE_FUNC("_ZN2nn3ldn14GetNetworkInfoEPNS0_11NetworkInfoE", ldn_get_info) { c->x[0] = MAKE_RESULT(203, 32); }

// nn::socket: initialised, but every socket fails (ENETDOWN)
#define NET_ENETDOWN 50
HLE_FUNC("_ZN2nn6socket10InitializeERKNS0_6ConfigE", socket_initialize) { LOG("[net] socket initialize (offline)\n"); c->x[0] = 0; }
HLE_FUNC("_ZN2nn6socket8FinalizeEv", socket_finalize) { c->x[0] = 0; }
HLE_FUNC("_ZN2nn6socket12GetLastErrnoEv", socket_errno) { c->x[0] = NET_ENETDOWN; }
HLE_FUNC("_ZN2nn6socket6SocketEiii", socket_socket) { c->x[0] = (uint64_t)-1; }
HLE_FUNC("_ZN2nn6socket7ConnectEiPK8sockaddrj", socket_connect) { c->x[0] = (uint64_t)-1; }
HLE_FUNC("_ZN2nn6socket4BindEiPK8sockaddrj", socket_bind) { c->x[0] = (uint64_t)-1; }
HLE_FUNC("_ZN2nn6socket6ListenEii", socket_listen) { c->x[0] = (uint64_t)-1; }
HLE_FUNC("_ZN2nn6socket6AcceptEiP8sockaddrPj", socket_accept) { c->x[0] = (uint64_t)-1; }
HLE_FUNC("_ZN2nn6socket4SendEiPKvmi", socket_send) { c->x[0] = (uint64_t)-1; }
HLE_FUNC("_ZN2nn6socket4RecvEiPvmi", socket_recv) { c->x[0] = (uint64_t)-1; }
HLE_FUNC("_ZN2nn6socket5CloseEi", socket_close) { c->x[0] = 0; }
HLE_FUNC("_ZN2nn6socket8ShutdownEii", socket_shutdown) { c->x[0] = 0; }
HLE_FUNC("_ZN2nn6socket5FcntlEiiz", socket_fcntl) { c->x[0] = 0; }
HLE_FUNC("_ZN2nn6socket10SetSockOptEiiiPKvj", socket_setsockopt) { c->x[0] = 0; }
HLE_FUNC("_ZN2nn6socket10GetSockOptEiiiPvPj", socket_getsockopt) { c->x[0] = (uint64_t)-1; }
HLE_FUNC("_ZN2nn6socket6SelectEiP6fd_setS2_S2_P7timeval", socket_select) { c->x[0] = 0; }
HLE_FUNC("_ZN2nn6socket11GetAddrInfoEPKcS2_PK8addrinfoPPS3_", socket_getaddrinfo) {  // EAI_FAIL
    if (c->x[3]) *(uint64_t *)(uintptr_t)c->x[3] = 0;
    c->x[0] = 4;
}
HLE_FUNC("_ZN2nn6socket12FreeAddrInfoEP8addrinfo", socket_freeaddrinfo) { (void)c; }
HLE_FUNC("_ZN2nn3ssl7Context6CreateENS1_10SslVersionE", ssl_context_create) { c->x[0] = NET_FAIL; }

// nn::account's network service account (Nintendo Account online features): not available
HLE_FUNC("_ZN2nn7account36EnsureNetworkServiceAccountAvailableERKNS0_10UserHandleE", acc_ensure_nsa) { c->x[0] = MAKE_RESULT(124, 280); }
HLE_FUNC("_ZN2nn7account26GetNetworkServiceAccountIdEPNS0_23NetworkServiceAccountIdERKNS0_10UserHandleE", acc_nsa_id) { c->x[0] = MAKE_RESULT(124, 280); }
HLE_FUNC("_ZN2nn7account44EnsureNetworkServiceAccountIdTokenCacheAsyncEPNS0_12AsyncContextERKNS0_10UserHandleE", acc_token_async) { c->x[0] = MAKE_RESULT(124, 280); }
HLE_FUNC("_ZN2nn7account37LoadNetworkServiceAccountIdTokenCacheEPmPcmRKNS0_10UserHandleE", acc_token_load) { c->x[0] = MAKE_RESULT(124, 280); }
