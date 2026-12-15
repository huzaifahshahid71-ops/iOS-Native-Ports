#import <AudioToolbox/AudioToolbox.h>
#import <GameController/GameController.h>
#import <MetalFX/MetalFX.h>
#import <MetalKit/MetalKit.h>
#import <QuartzCore/QuartzCore.h>
#import <UIKit/UIKit.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>

#include "ios_host.h"
#include "texture_filter.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <mutex>
#include <pthread.h>
#include <string>
#include <vector>

namespace
{
    // DualShock 2 button masks (active-high in our internal state; inverted when packed for PS2)
    constexpr uint16_t PAD_SELECT   = 0x0001u;
    constexpr uint16_t PAD_L3       = 0x0002u;
    constexpr uint16_t PAD_R3       = 0x0004u;
    constexpr uint16_t PAD_START    = 0x0008u;
    constexpr uint16_t PAD_UP       = 0x0010u;
    constexpr uint16_t PAD_RIGHT    = 0x0020u;
    constexpr uint16_t PAD_DOWN     = 0x0040u;
    constexpr uint16_t PAD_LEFT     = 0x0080u;
    constexpr uint16_t PAD_L2       = 0x0100u;
    constexpr uint16_t PAD_R2       = 0x0200u;
    constexpr uint16_t PAD_L1       = 0x0400u;
    constexpr uint16_t PAD_R1       = 0x0800u;
    constexpr uint16_t PAD_TRIANGLE = 0x1000u;
    constexpr uint16_t PAD_CIRCLE   = 0x2000u;
    constexpr uint16_t PAD_CROSS    = 0x4000u;
    constexpr uint16_t PAD_SQUARE   = 0x8000u;

    struct FrameStaging
    {
        std::mutex mutex;
        std::vector<uint8_t> rgba;
        id<MTLTexture> gpuTex = nil;
        id<MTLTexture> latchedGpuTex = nil;
        uint32_t latchedWidth = 0;
        uint32_t latchedHeight = 0;
        uint64_t latchedSignalValue = 0;
        uint64_t signalValue = 0;
        uint32_t width = 0;
        uint32_t height = 0;
        float aspect = 4.0f / 3.0f;
        uint64_t sequence = 0;
        bool isGpuTex = false;
        struct InFlightEntry
        {
            id<MTLTexture> tex = nil;
            id<MTLCommandBuffer> cmd = nil;
        };
        std::array<InFlightEntry, 4> inFlight{};
    };

    FrameStaging g_frame;
    id<MTLDevice> g_mtlDevice = nil;
    id<MTLSharedEvent> g_mtlSharedEvent = nil;
    std::atomic<bool> g_appActive{true};
    std::atomic<bool> g_menuOpen{false};
    std::atomic<bool> g_modalOpen{false};
    std::atomic<bool> g_filterEnabled{false};
    std::atomic<IosTextureFilter> g_textureFilter{IosTextureFilter::GameDefault};
    std::atomic<bool> g_filterAvailable{false};
    std::atomic<uint32_t> g_internalScale{1};
    std::atomic<uint32_t> g_hiresMaxScale{1};
    std::atomic<bool> g_scaleRequiresRelaunch{false};
    std::atomic<bool> g_hapticsEnabled{true};
    std::atomic<bool> g_softwarePresent{false};
    std::atomic<bool> g_vu1Interpreter{false};
    std::atomic<bool> g_shouldClose{false};
    std::atomic<bool> g_saveRequested{false};
    std::atomic<bool> g_loadRequested{false};

    std::mutex g_fpsMutex;
    std::string g_fpsText;
    std::mutex g_perfMutex;
    std::FILE *g_perfLog = nullptr;
    unsigned g_perfLines = 0;

    void bootLog(const char *msg)
    {
        NSURL *docs = [NSFileManager.defaultManager URLsForDirectory:NSDocumentDirectory inDomains:NSUserDomainMask].firstObject;
        if (!docs) return;
        std::error_code ec;
        std::filesystem::create_directories(std::filesystem::path(docs.fileSystemRepresentation) / "saves", ec);
        const auto logPath = std::filesystem::path(docs.fileSystemRepresentation) / "boot.log";
        if (FILE *f = std::fopen(logPath.c_str(), "a"))
        {
            std::fprintf(f, "%s\n", msg ? msg : "");
            std::fclose(f);
        }
    }

    // Virtual touch pad state (port 0)
    struct TouchPadState
    {
        std::atomic<uint16_t> buttons{0};
        std::atomic<float> leftX{0.0f};
        std::atomic<float> leftY{0.0f};
        std::atomic<float> rightX{0.0f};
        std::atomic<float> rightY{0.0f};
    };

    TouchPadState g_touchPad;

    // AudioQueue state
    constexpr int kAudioBuffers = 3;
    constexpr unsigned int kAudioFramesPerBuffer = 1024u;
    AudioQueueRef g_audioQueue = nullptr;
    AudioQueueBufferRef g_audioBufs[kAudioBuffers]{};
    void (*g_audioFill)(int16_t *out, unsigned int frames) = nullptr;
    std::mutex g_audioMutex;

    void audioQueueCallback(void *, AudioQueueRef inAQ, AudioQueueBufferRef inBuffer)
    {
        const bool paused = !g_appActive.load(std::memory_order_acquire) ||
                            g_menuOpen.load(std::memory_order_acquire) ||
                            g_modalOpen.load(std::memory_order_acquire);
        if (g_audioFill && !paused)
        {
            g_audioFill(static_cast<int16_t *>(inBuffer->mAudioData), kAudioFramesPerBuffer);
        }
        else
        {
            std::memset(inBuffer->mAudioData, 0, inBuffer->mAudioDataBytesCapacity);
        }
        inBuffer->mAudioDataByteSize = kAudioFramesPerBuffer * 4u;
        AudioQueueEnqueueBuffer(inAQ, inBuffer, 0, nullptr);
    }

    void syncAudioPauseLocked(bool shouldPause)
    {
        if (!g_audioQueue) return;
        if (shouldPause)
            AudioQueuePause(g_audioQueue);
        else
            AudioQueueStart(g_audioQueue, nullptr);
    }

    uint8_t axisToByte(float v)
    {
        const float clamped = std::clamp(v, -1.0f, 1.0f);
        return static_cast<uint8_t>(std::clamp(std::lround(128.0f + clamped * 127.0f), 0L, 255L));
    }
}

extern "C" int32_t __isPlatformVersionAtLeast(int32_t platform, int32_t major, int32_t minor, int32_t subminor)
{
    if (platform != 2) return 0; // PLATFORM_IOS
    NSOperatingSystemVersion ver{major, minor, subminor};
    return [NSProcessInfo.processInfo isOperatingSystemAtLeastVersion:ver] ? 1 : 0;
}

extern "C" bool ps2_ios_anisotropy_enabled() { return g_filterEnabled.load(std::memory_order_relaxed); }
extern "C" IosTextureFilter ps2_ios_texture_filter() { return g_textureFilter.load(std::memory_order_relaxed); }
extern "C" bool ps2_ios_software_present() { return g_softwarePresent.load(std::memory_order_relaxed); }
extern "C" bool ps2_ios_vu1_interpreter() { return g_vu1Interpreter.load(std::memory_order_relaxed); }
extern "C" void ps2_ios_set_anisotropy_available(bool value) { g_filterAvailable.store(value, std::memory_order_relaxed); }
extern "C" uint32_t ps2_ios_internal_scale() { return g_internalScale.load(std::memory_order_relaxed); }
extern "C" void ps2_ios_set_hires_max_scale(uint32_t maxScale) { g_hiresMaxScale.store(std::max<uint32_t>(1u, maxScale), std::memory_order_relaxed); }
extern "C" void ps2_ios_set_texture_renderer_scale_limit(uint32_t maxScale) {
    g_scaleRequiresRelaunch.store(true, std::memory_order_relaxed);
    ps2_ios_set_hires_max_scale(maxScale);
}
extern "C" void *ps2_ios_metal_device() { return (__bridge void *)g_mtlDevice; }
extern "C" void *ps2_ios_metal_shared_event() { return (__bridge void *)g_mtlSharedEvent; }
extern "C" bool ps2_ios_is_active() { return g_appActive.load(std::memory_order_acquire); }
extern "C" bool ps2_ios_is_paused() {
    return !g_appActive.load(std::memory_order_acquire) ||
           g_menuOpen.load(std::memory_order_acquire) ||
           g_modalOpen.load(std::memory_order_acquire);
}

extern "C" void ps2_ios_perf_log(const char *format, ...)
{
    if (!format) return;
    std::lock_guard<std::mutex> lock(g_perfMutex);
    if (!g_perfLog || g_perfLines >= 512u) return;
    va_list args;
    va_start(args, format);
    std::vfprintf(g_perfLog, format, args);
    va_end(args);
    ++g_perfLines;
    std::fflush(g_perfLog);
}

extern "C" void ps2_ios_present_rgba(const uint8_t *rgba, uint32_t width, uint32_t height, uint32_t rowPixels, float aspect)
{
    if (!rgba || width == 0u || height == 0u || rowPixels < width) return;
    const size_t rowBytes = static_cast<size_t>(width) * 4u;
    const size_t sourceRowBytes = static_cast<size_t>(rowPixels) * 4u;
    std::lock_guard<std::mutex> lock(g_frame.mutex);
    g_frame.rgba.resize(rowBytes * height);
    for (uint32_t y = 0; y < height; ++y) {
        std::memcpy(g_frame.rgba.data() + y * rowBytes, rgba + y * sourceRowBytes, rowBytes);
    }
    g_frame.isGpuTex = false;
    g_frame.gpuTex = nil;
    g_frame.width = width;
    g_frame.height = height;
    g_frame.aspect = aspect > 0.1f ? aspect : (4.0f / 3.0f);
    ++g_frame.sequence;
}

extern "C" void ps2_ios_present_gpu_latch(void *mtlTexture, uint32_t width, uint32_t height, uint64_t signalValue)
{
    if (!mtlTexture || width == 0u || height == 0u) return;
    std::lock_guard<std::mutex> lock(g_frame.mutex);
    g_frame.latchedGpuTex = (__bridge id<MTLTexture>)mtlTexture;
    g_frame.latchedWidth = width;
    g_frame.latchedHeight = height;
    g_frame.latchedSignalValue = signalValue;
}

extern "C" void ps2_ios_present_gpu_commit(uint32_t width, uint32_t height, float aspect)
{
    std::lock_guard<std::mutex> lock(g_frame.mutex);
    if (!g_frame.latchedGpuTex || g_frame.latchedWidth == 0u || g_frame.latchedHeight == 0u) return;
    g_frame.gpuTex = g_frame.latchedGpuTex;
    g_frame.isGpuTex = true;
    g_frame.signalValue = g_frame.latchedSignalValue;
    g_frame.width = width > 0u ? width : g_frame.latchedWidth;
    g_frame.height = height > 0u ? height : g_frame.latchedHeight;
    g_frame.aspect = aspect > 0.1f ? aspect : (4.0f / 3.0f);
    ++g_frame.sequence;
}

extern "C" void ps2_ios_wait_texture_in_flight(void *mtlTexture)
{
    if (!mtlTexture) return;
    id<MTLCommandBuffer> waitTarget = nil;
    {
        std::lock_guard<std::mutex> lock(g_frame.mutex);
        id<MTLTexture> target = (__bridge id<MTLTexture>)mtlTexture;
        for (auto &entry : g_frame.inFlight)
        {
            if (entry.tex == target && entry.cmd)
            {
                waitTarget = entry.cmd;
                entry.cmd = nil;
                break;
            }
        }
    }
    if (waitTarget) [waitTarget waitUntilCompleted];
}

extern "C" bool ps2_ios_should_close() { return g_shouldClose.load(std::memory_order_acquire); }
extern "C" void ps2_ios_request_close() { g_shouldClose.store(true, std::memory_order_release); }
extern "C" bool ps2_ios_consume_save_state_request() { return g_saveRequested.exchange(false, std::memory_order_acq_rel); }
extern "C" bool ps2_ios_consume_load_state_request() { return g_loadRequested.exchange(false, std::memory_order_acq_rel); }
extern "C" void ps2_ios_set_fps_text(const char *text)
{
    std::lock_guard<std::mutex> lock(g_fpsMutex);
    g_fpsText = text ? text : "";
}

extern "C" void ps2_ios_read_pad(int port, uint16_t *buttonsOut, uint8_t *lxOut, uint8_t *lyOut,
                                 uint8_t *rxOut, uint8_t *ryOut, uint8_t pressureOut[12])
{
    uint16_t btns = 0;
    uint8_t lx = 128, ly = 128, rx = 128, ry = 128;
    float l2Val = 0.0f, r2Val = 0.0f;

    NSArray<GCController *> *controllers = [GCController controllers];
    if (port >= 0 && static_cast<NSUInteger>(port) < controllers.count)
    {
        GCExtendedGamepad *gp = controllers[port].extendedGamepad;
        if (gp)
        {
            if (gp.buttonA.pressed) btns |= PAD_CROSS;
            if (gp.buttonB.pressed) btns |= PAD_CIRCLE;
            if (gp.buttonX.pressed) btns |= PAD_SQUARE;
            if (gp.buttonY.pressed) btns |= PAD_TRIANGLE;
            if (gp.leftShoulder.pressed) btns |= PAD_L1;
            if (gp.rightShoulder.pressed) btns |= PAD_R1;
            l2Val = gp.leftTrigger.value;
            r2Val = gp.rightTrigger.value;
            if (l2Val > 0.25f || gp.leftTrigger.pressed) btns |= PAD_L2;
            if (r2Val > 0.25f || gp.rightTrigger.pressed) btns |= PAD_R2;
            if (gp.dpad.up.pressed) btns |= PAD_UP;
            if (gp.dpad.down.pressed) btns |= PAD_DOWN;
            if (gp.dpad.left.pressed) btns |= PAD_LEFT;
            if (gp.dpad.right.pressed) btns |= PAD_RIGHT;
            if (gp.buttonMenu.pressed) btns |= PAD_START;
            if (@available(iOS 13.0, *))
                if (gp.buttonOptions && gp.buttonOptions.pressed) btns |= PAD_SELECT;
            if (@available(iOS 12.1, *))
            {
                if (gp.leftThumbstickButton && gp.leftThumbstickButton.pressed) btns |= PAD_L3;
                if (gp.rightThumbstickButton && gp.rightThumbstickButton.pressed) btns |= PAD_R3;
            }
            lx = axisToByte(gp.leftThumbstick.xAxis.value);
            ly = axisToByte(-gp.leftThumbstick.yAxis.value);
            rx = axisToByte(gp.rightThumbstick.xAxis.value);
            ry = axisToByte(-gp.rightThumbstick.yAxis.value);
        }
    }

    if (port == 0)
    {
        const uint16_t touchBtns = g_touchPad.buttons.load(std::memory_order_relaxed);
        btns |= touchBtns;
        const float tx = g_touchPad.leftX.load(std::memory_order_relaxed);
        const float ty = g_touchPad.leftY.load(std::memory_order_relaxed);
        if (std::fabs(tx) > 0.05f || std::fabs(ty) > 0.05f)
        {
            lx = axisToByte(tx);
            ly = axisToByte(ty);
        }
        const float rxT = g_touchPad.rightX.load(std::memory_order_relaxed);
        const float ryT = g_touchPad.rightY.load(std::memory_order_relaxed);
        if (std::fabs(rxT) > 0.05f || std::fabs(ryT) > 0.05f)
        {
            rx = axisToByte(rxT);
            ry = axisToByte(ryT);
        }
    }

    if (buttonsOut) *buttonsOut = btns;
    if (lxOut) *lxOut = lx;
    if (lyOut) *lyOut = ly;
    if (rxOut) *rxOut = rx;
    if (ryOut) *ryOut = ry;
    if (pressureOut)
    {
        static constexpr uint16_t kOrder[12] = {
            PAD_RIGHT, PAD_LEFT, PAD_UP, PAD_DOWN,
            PAD_TRIANGLE, PAD_CIRCLE, PAD_CROSS, PAD_SQUARE,
            PAD_L1, PAD_R1, PAD_L2, PAD_R2
        };
        for (int i = 0; i < 12; ++i)
            pressureOut[i] = (btns & kOrder[i]) ? 0xFFu : 0x00u;
        if (l2Val > 0.05f)
            pressureOut[10] = std::max(pressureOut[10], static_cast<uint8_t>(std::clamp(std::lround(l2Val * 255.0f), 0L, 255L)));
        if (r2Val > 0.05f)
            pressureOut[11] = std::max(pressureOut[11], static_cast<uint8_t>(std::clamp(std::lround(r2Val * 255.0f), 0L, 255L)));
    }
}

extern "C" void ps2_ios_set_rumble(bool /*smallMotor*/, uint8_t /*largeMotor*/)
{
}

extern "C" void ps2_ios_start_audio(void (*fillCallback)(int16_t *out, unsigned int frames))
{
    std::lock_guard<std::mutex> lock(g_audioMutex);
    g_audioFill = fillCallback;
    if (g_audioQueue) return;

    AudioStreamBasicDescription fmt{};
    fmt.mSampleRate = 48000.0;
    fmt.mFormatID = kAudioFormatLinearPCM;
    fmt.mFormatFlags = kLinearPCMFormatFlagIsSignedInteger | kLinearPCMFormatFlagIsPacked;
    fmt.mBytesPerPacket = 4;
    fmt.mFramesPerPacket = 1;
    fmt.mBytesPerFrame = 4;
    fmt.mChannelsPerFrame = 2;
    fmt.mBitsPerChannel = 16;

    if (AudioQueueNewOutput(&fmt, audioQueueCallback, nullptr, nullptr, nullptr, 0, &g_audioQueue) != noErr || !g_audioQueue)
        return;

    const UInt32 bytes = kAudioFramesPerBuffer * 4u;
    for (int i = 0; i < kAudioBuffers; ++i)
    {
        if (AudioQueueAllocateBuffer(g_audioQueue, bytes, &g_audioBufs[i]) == noErr && g_audioBufs[i])
        {
            std::memset(g_audioBufs[i]->mAudioData, 0, bytes);
            g_audioBufs[i]->mAudioDataByteSize = bytes;
            AudioQueueEnqueueBuffer(g_audioQueue, g_audioBufs[i], 0, nullptr);
        }
    }
    const bool shouldPause = ps2_ios_is_paused();
    ps2_ios_set_paused(shouldPause);
    if (shouldPause)
        AudioQueuePause(g_audioQueue);
    else
        AudioQueueStart(g_audioQueue, nullptr);
}

extern "C" void ps2_ios_stop_audio()
{
    std::lock_guard<std::mutex> lock(g_audioMutex);
    if (!g_audioQueue) return;
    AudioQueueStop(g_audioQueue, true);
    AudioQueueDispose(g_audioQueue, true);
    g_audioQueue = nullptr;
    g_audioFill = nullptr;
}

@interface VirtualStickView : UIView
@property (nonatomic, copy) void (^onMove)(float x, float y);
@end

@implementation VirtualStickView {
    UIView *_knob;
    UITouch *_activeTouch;
}

- (instancetype)initWithFrame:(CGRect)frame {
    if ((self = [super initWithFrame:frame])) {
        self.backgroundColor = [UIColor colorWithWhite:1.0 alpha:0.10];
        self.layer.cornerRadius = frame.size.width * 0.5;
        self.layer.borderWidth = 1.5;
        self.layer.borderColor = [UIColor colorWithWhite:1.0 alpha:0.28].CGColor;
        _knob = [[UIView alloc] initWithFrame:CGRectMake(0, 0, frame.size.width * 0.42, frame.size.height * 0.42)];
        _knob.center = CGPointMake(frame.size.width * 0.5, frame.size.height * 0.5);
        _knob.backgroundColor = [UIColor colorWithWhite:1.0 alpha:0.35];
        _knob.layer.cornerRadius = _knob.bounds.size.width * 0.5;
        _knob.userInteractionEnabled = NO;
        [self addSubview:_knob];
    }
    return self;
}

- (void)updateTouch:(UITouch *)touch {
    const CGPoint center = CGPointMake(self.bounds.size.width * 0.5, self.bounds.size.height * 0.5);
    const CGFloat radius = self.bounds.size.width * 0.42;
    if (!touch) {
        _knob.center = center;
        if (self.onMove) self.onMove(0.0f, 0.0f);
        return;
    }
    const CGPoint p = [touch locationInView:self];
    CGFloat dx = p.x - center.x;
    CGFloat dy = p.y - center.y;
    const CGFloat dist = hypot(dx, dy);
    if (dist > radius && dist > 0.001) {
        dx = dx * radius / dist;
        dy = dy * radius / dist;
    }
    _knob.center = CGPointMake(center.x + dx, center.y + dy);
    if (self.onMove) self.onMove(static_cast<float>(dx / radius), static_cast<float>(dy / radius));
}

- (void)touchesBegan:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {
    if (!_activeTouch) {
        _activeTouch = touches.anyObject;
        [self updateTouch:_activeTouch];
    }
}

- (void)touchesMoved:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {
    if (_activeTouch && [touches containsObject:_activeTouch]) [self updateTouch:_activeTouch];
}

- (void)touchesEnded:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {
    if (_activeTouch && [touches containsObject:_activeTouch]) {
        _activeTouch = nil;
        [self updateTouch:nil];
    }
}

- (void)touchesCancelled:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {
    [self touchesEnded:touches withEvent:event];
}
@end

static UIImpactFeedbackGenerator *s_buttonHaptic = nil;

enum GowRenderMode : NSInteger {
    GowRenderModeBilinear = 0,
    GowRenderModeCrisp = 1,
    GowRenderModeCAS = 2,
    GowRenderModeFXAA = 3,
    GowRenderModeCRT = 4,
    GowRenderModeMetalFX = 5,
    GowRenderModeCubic = 6,
};

enum GowAspectMode : NSInteger {
    GowAspectModeOriginal4_3 = 0,
    GowAspectModeWidescreen16_9 = 1,
    GowAspectModeStretchFill = 2
};

@interface TouchPadButton : UIButton
@property (nonatomic, assign) uint16_t mask;
@end

@implementation TouchPadButton
+ (instancetype)buttonWithTitle:(NSString *)title mask:(uint16_t)mask color:(UIColor *)color {
    TouchPadButton *btn = [TouchPadButton buttonWithType:UIButtonTypeCustom];
    btn.mask = mask;
    [btn setTitle:title forState:UIControlStateNormal];
    btn.titleLabel.font = [UIFont systemFontOfSize:17 weight:UIFontWeightBold];
    [btn setTitleColor:[UIColor colorWithWhite:1.0 alpha:0.95] forState:UIControlStateNormal];
    btn.backgroundColor = [color colorWithAlphaComponent:0.28];
    btn.layer.borderWidth = 1.4;
    btn.layer.borderColor = [color colorWithAlphaComponent:0.60].CGColor;
    [btn addTarget:btn action:@selector(pressDown) forControlEvents:UIControlEventTouchDown];
    [btn addTarget:btn action:@selector(pressUp)
        forControlEvents:UIControlEventTouchUpInside | UIControlEventTouchUpOutside | UIControlEventTouchCancel];
    return btn;
}

- (void)layoutSubviews {
    [super layoutSubviews];
    self.layer.cornerRadius = MIN(self.bounds.size.width, self.bounds.size.height) * 0.5;
}

- (void)pressDown {
    g_touchPad.buttons.fetch_or(self.mask, std::memory_order_relaxed);
    self.alpha = 0.5;
    if (g_hapticsEnabled.load(std::memory_order_relaxed)) {
        if (!s_buttonHaptic) {
            s_buttonHaptic = [[UIImpactFeedbackGenerator alloc] initWithStyle:UIImpactFeedbackStyleLight];
            [s_buttonHaptic prepare];
        }
        [s_buttonHaptic impactOccurred];
    }
}

- (void)pressUp {
    g_touchPad.buttons.fetch_and(static_cast<uint16_t>(~self.mask), std::memory_order_relaxed);
    self.alpha = 1.0;
}
@end

@interface GowMenuButton : UIButton
@property (nonatomic, copy) void (^onMenuStateChange)(BOOL open);
@end

@implementation GowMenuButton
- (void)contextMenuInteraction:(UIContextMenuInteraction *)interaction
willDisplayMenuForConfiguration:(UIContextMenuConfiguration *)configuration
                      animator:(id<UIContextMenuInteractionAnimating>)animator {
    [super contextMenuInteraction:interaction willDisplayMenuForConfiguration:configuration animator:animator];
    g_menuOpen.store(true, std::memory_order_release);
    if (self.onMenuStateChange) self.onMenuStateChange(YES);
}
- (void)contextMenuInteraction:(UIContextMenuInteraction *)interaction
       willEndForConfiguration:(UIContextMenuConfiguration *)configuration
                      animator:(id<UIContextMenuInteractionAnimating>)animator {
    [super contextMenuInteraction:interaction willEndForConfiguration:configuration animator:animator];
    g_menuOpen.store(false, std::memory_order_release);
    if (self.onMenuStateChange) self.onMenuStateChange(NO);
}
@end

@interface GowDisplayLinkProxy : NSObject
@property (nonatomic, weak) id target;
@property (nonatomic, assign) SEL selector;
- (void)handleTick:(CADisplayLink *)link;
@end

@implementation GowDisplayLinkProxy
- (void)handleTick:(CADisplayLink *)link {
    id t = self.target;
    if (t && self.selector && [t respondsToSelector:self.selector]) {
        ((void (*)(id, SEL, CADisplayLink *))[t methodForSelector:self.selector])(t, self.selector, link);
    }
}
@end

@interface GowViewController : UIViewController <MTKViewDelegate, UIDocumentPickerDelegate>
- (void)gameFailedToStart:(int)status;
- (void)setAppActive:(BOOL)active;
- (void)syncPauseState;
@end

@implementation GowViewController {
    MTKView *_surface;
    CADisplayLink *_displayLink;
    id<MTLCommandQueue> _queue;
    id<MTLRenderPipelineState> _pipeline, _crispPipeline, _casPipeline, _fxaaPipeline, _crtPipeline, _cubicPipeline;
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunguarded-availability-new"
    id<MTLFXSpatialScaler> _fxScaler;
#pragma clang diagnostic pop
    id<MTLTexture> _fxOutputTex;
    bool _metalFxSupported;
    id<MTLTexture> _frameTex;
    uint32_t _texWidth, _texHeight;
    float _frameAspect;
    uint64_t _uploadedSeq;
    uint64_t _frameSignalValue;
    std::vector<uint8_t> _uploadScratch;

    UIStackView *_setupStack;
    UILabel *_statusLabel;
    UIButton *_chooseButton;
    UIActivityIndicatorView *_spinner;
    UIView *_controlsOverlay;
    GowMenuButton *_menuButton;
    UILabel *_fpsLabel;
    std::string _displayedFps;
    GowRenderMode _renderMode;
    GowAspectMode _aspectMode;
    BOOL _controlsVisible;
    BOOL _needsPresent;
    BOOL _gameStarted;
    BOOL _hasGameThread;
    pthread_t _gameThread;
}

- (BOOL)prefersStatusBarHidden { return YES; }
- (BOOL)prefersHomeIndicatorAutoHidden { return YES; }
- (UIInterfaceOrientationMask)supportedInterfaceOrientations { return UIInterfaceOrientationMaskLandscape; }

- (void)viewDidLoad {
    [super viewDidLoad];
    bootLog("[boot] GowViewController viewDidLoad start");
    self.view.backgroundColor = UIColor.blackColor;

    id<MTLDevice> device = MTLCreateSystemDefaultDevice();
    g_mtlDevice = device;
    if (@available(iOS 12.0, *)) {
        g_mtlSharedEvent = [device newSharedEvent];
    }
    _queue = [device newCommandQueue];
    _surface = [[MTKView alloc] initWithFrame:self.view.bounds device:device];
    _surface.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
    _surface.delegate = self;
    _surface.colorPixelFormat = MTLPixelFormatBGRA8Unorm;
    _surface.enableSetNeedsDisplay = NO;
    _surface.paused = YES;
    if ([_surface.layer isKindOfClass:[CAMetalLayer class]]) {
        CAMetalLayer *metalLayer = (CAMetalLayer *)_surface.layer;
        metalLayer.maximumDrawableCount = 3;
        if (@available(iOS 15.0, *)) {
            metalLayer.presentsWithTransaction = NO;
        }
    }
    [self.view addSubview:_surface];

    GowDisplayLinkProxy *dlProxy = [GowDisplayLinkProxy new];
    dlProxy.target = self;
    dlProxy.selector = @selector(onDisplayLink:);
    _displayLink = [CADisplayLink displayLinkWithTarget:dlProxy selector:@selector(handleTick:)];
    if (@available(iOS 15.0, *)) {
        _displayLink.preferredFrameRateRange = CAFrameRateRangeMake(60.0f, 60.0f, 60.0f);
    } else {
        _displayLink.preferredFramesPerSecond = 60;
    }
    [_displayLink addToRunLoop:NSRunLoop.mainRunLoop forMode:NSRunLoopCommonModes];

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunguarded-availability-new"
    Class fxDescClass = NSClassFromString(@"MTLFXSpatialScalerDescriptor");
    if (fxDescClass && [NSProcessInfo.processInfo isOperatingSystemAtLeastVersion:(NSOperatingSystemVersion){16, 0, 0}]) {
        _metalFxSupported = (device != nil) && [fxDescClass supportsDevice:device];
    } else {
        _metalFxSupported = NO;
    }
#pragma clang diagnostic pop

    id<MTLLibrary> library = [device newDefaultLibrary];
    bootLog(library ? "[boot] default.metallib loaded" : "[boot] ERROR: default.metallib nil");
    MTLRenderPipelineDescriptor *desc = [MTLRenderPipelineDescriptor new];
    desc.vertexFunction = [library newFunctionWithName:@"presentVertex"];
    desc.colorAttachments[0].pixelFormat = _surface.colorPixelFormat;
    NSError *err = nil;

    desc.fragmentFunction = [library newFunctionWithName:@"presentFragment"];
    _pipeline = [device newRenderPipelineStateWithDescriptor:desc error:&err];
    desc.fragmentFunction = [library newFunctionWithName:@"crispFragment"];
    _crispPipeline = [device newRenderPipelineStateWithDescriptor:desc error:&err];
    desc.fragmentFunction = [library newFunctionWithName:@"casFragment"];
    _casPipeline = [device newRenderPipelineStateWithDescriptor:desc error:&err];
    desc.fragmentFunction = [library newFunctionWithName:@"fxaaFragment"];
    _fxaaPipeline = [device newRenderPipelineStateWithDescriptor:desc error:&err];
    desc.fragmentFunction = [library newFunctionWithName:@"crtFragment"];
    _crtPipeline = [device newRenderPipelineStateWithDescriptor:desc error:&err];
    desc.fragmentFunction = [library newFunctionWithName:@"cubicFragment"];
    _cubicPipeline = [device newRenderPipelineStateWithDescriptor:desc error:&err];

    NSUserDefaults *defaults = NSUserDefaults.standardUserDefaults;
    _renderMode = _metalFxSupported ? GowRenderModeMetalFX : GowRenderModeCAS;
    if ([defaults objectForKey:@"RenderMode"] != nil) {
        _renderMode = static_cast<GowRenderMode>([defaults integerForKey:@"RenderMode"]);
    }
    if (_renderMode == GowRenderModeMetalFX && !_metalFxSupported) _renderMode = GowRenderModeCAS;
    _aspectMode = ([defaults objectForKey:@"AspectMode"] != nil)
        ? static_cast<GowAspectMode>([defaults integerForKey:@"AspectMode"])
        : GowAspectModeWidescreen16_9;
    NSInteger savedScale = [defaults integerForKey:@"InternalScale"];
    g_internalScale.store((savedScale >= 1 && savedScale <= 3) ? static_cast<uint32_t>(savedScale) : 1u);
    g_filterEnabled.store([defaults boolForKey:@"Anisotropic2x"]);
    const NSInteger textureMode = [defaults integerForKey:@"TextureFilterMode"];
    if (textureMode >= 0 && textureMode <= static_cast<NSInteger>(IosTextureFilter::BilinearExceptSprites))
        g_textureFilter.store(static_cast<IosTextureFilter>(textureMode), std::memory_order_relaxed);
    g_hapticsEnabled.store([defaults objectForKey:@"HapticsEnabled"] ? [defaults boolForKey:@"HapticsEnabled"] : true);
    _frameAspect = 16.0f / 9.0f;

    [self setupOverlayControls];
    [self setupInitialPrompt];
    bootLog("[boot] GowViewController setupInitialPrompt done");

    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(controllersChanged) name:GCControllerDidConnectNotification object:nil];
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(controllersChanged) name:GCControllerDidDisconnectNotification object:nil];
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(appDidBecomeActive:) name:UIApplicationDidBecomeActiveNotification object:nil];
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(appWillResignActive:) name:UIApplicationWillResignActiveNotification object:nil];
    [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(appWillResignActive:) name:UIApplicationDidEnterBackgroundNotification object:nil];

    [self tryAutoBootFromDocuments];
}

- (void)setupInitialPrompt {
    UILabel *title = [UILabel new];
    title.text = @"GOD OF WAR";
    title.textColor = UIColor.whiteColor;
    title.textAlignment = NSTextAlignmentCenter;
    title.font = [UIFont systemFontOfSize:30 weight:UIFontWeightBlack];

    UILabel *badgeSub = [UILabel new];
    badgeSub.text = @"NATIVE ARM64 • METAL ACCELERATED";
    badgeSub.textColor = [UIColor colorWithRed:0.95 green:0.30 blue:0.20 alpha:0.95];
    badgeSub.textAlignment = NSTextAlignmentCenter;
    badgeSub.font = [UIFont systemFontOfSize:11 weight:UIFontWeightBold];

    _spinner = [[UIActivityIndicatorView alloc] initWithActivityIndicatorStyle:UIActivityIndicatorViewStyleMedium];
    _spinner.color = UIColor.systemRedColor;
    _spinner.hidden = YES;

    _statusLabel = [UILabel new];
    _statusLabel.numberOfLines = 0;
    _statusLabel.textAlignment = NSTextAlignmentCenter;
    _statusLabel.textColor = [UIColor colorWithWhite:0.85 alpha:1.0];
    _statusLabel.font = [UIFont systemFontOfSize:15 weight:UIFontWeightMedium];
    _statusLabel.text = @"Select your God of War (USA) ISO to launch.";

    _chooseButton = [UIButton buttonWithType:UIButtonTypeSystem];
    UIButtonConfiguration *choose = [UIButtonConfiguration filledButtonConfiguration];
    choose.title = @"Choose Disc Image (.iso)";
    choose.image = [UIImage systemImageNamed:@"opticaldisc"];
    choose.imagePadding = 8;
    choose.cornerStyle = UIButtonConfigurationCornerStyleCapsule;
    choose.baseBackgroundColor = UIColor.systemRedColor;
    choose.baseForegroundColor = UIColor.whiteColor;
    _chooseButton.configuration = choose;
    [_chooseButton addTarget:self action:@selector(chooseDisc) forControlEvents:UIControlEventTouchUpInside];

    _setupStack = [[UIStackView alloc] initWithArrangedSubviews:@[title, badgeSub, _statusLabel, _spinner, _chooseButton]];
    _setupStack.alignment = UIStackViewAlignmentCenter;
    _setupStack.layoutMarginsRelativeArrangement = YES;
    _setupStack.directionalLayoutMargins = NSDirectionalEdgeInsetsMake(24, 30, 24, 30);
    _setupStack.backgroundColor = [UIColor colorWithRed:0.07 green:0.07 blue:0.09 alpha:0.94];
    _setupStack.layer.cornerRadius = 24;
    _setupStack.layer.cornerCurve = kCACornerCurveContinuous;
    _setupStack.layer.borderWidth = 1.2;
    _setupStack.layer.borderColor = [UIColor colorWithWhite:1.0 alpha:0.12].CGColor;
    _setupStack.axis = UILayoutConstraintAxisVertical;
    _setupStack.spacing = 10;
    _setupStack.translatesAutoresizingMaskIntoConstraints = NO;
    [self.view addSubview:_setupStack];
    [NSLayoutConstraint activateConstraints:@[
        [_setupStack.centerYAnchor constraintEqualToAnchor:self.view.safeAreaLayoutGuide.centerYAnchor],
        [_setupStack.centerXAnchor constraintEqualToAnchor:self.view.safeAreaLayoutGuide.centerXAnchor],
        [_setupStack.widthAnchor constraintLessThanOrEqualToAnchor:self.view.safeAreaLayoutGuide.widthAnchor constant:-40],
    ]];
}

- (void)setupOverlayControls {
    _controlsOverlay = [[UIView alloc] initWithFrame:self.view.bounds];
    _controlsOverlay.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
    _controlsOverlay.hidden = YES;
    [self.view addSubview:_controlsOverlay];

    _fpsLabel = [UILabel new];
    _fpsLabel.hidden = [NSUserDefaults.standardUserDefaults boolForKey:@"HideFPS"];
    _fpsLabel.translatesAutoresizingMaskIntoConstraints = NO;
    _fpsLabel.font = [UIFont monospacedSystemFontOfSize:11 weight:UIFontWeightMedium];
    _fpsLabel.textColor = [UIColor colorWithWhite:1.0 alpha:0.75];
    [self.view addSubview:_fpsLabel];
    [NSLayoutConstraint activateConstraints:@[
        [_fpsLabel.topAnchor constraintEqualToAnchor:self.view.safeAreaLayoutGuide.topAnchor constant:6],
        [_fpsLabel.leadingAnchor constraintEqualToAnchor:self.view.safeAreaLayoutGuide.leadingAnchor constant:12],
    ]];

    _menuButton = [GowMenuButton buttonWithType:UIButtonTypeSystem];
    _menuButton.translatesAutoresizingMaskIntoConstraints = NO;
    [_menuButton setTitle:@"Menu" forState:UIControlStateNormal];
    _menuButton.titleLabel.font = [UIFont boldSystemFontOfSize:13];
    [_menuButton setTitleColor:UIColor.whiteColor forState:UIControlStateNormal];
    _menuButton.backgroundColor = [UIColor colorWithWhite:0.1 alpha:0.55];
    _menuButton.layer.cornerRadius = 12;
    [_menuButton.widthAnchor constraintGreaterThanOrEqualToConstant:64].active = YES;
    [_menuButton.heightAnchor constraintEqualToConstant:28].active = YES;
    [_menuButton setImage:[UIImage systemImageNamed:@"slider.horizontal.3"] forState:UIControlStateNormal];
    _menuButton.tintColor = UIColor.whiteColor;
    _menuButton.showsMenuAsPrimaryAction = YES;
    __weak GowViewController *owner = self;
    _menuButton.onMenuStateChange = ^(BOOL) {
        [owner syncPauseState];
    };
    _menuButton.menu = [UIMenu menuWithChildren:@[[UIDeferredMenuElement elementWithUncachedProvider:^(void (^completion)(NSArray<UIMenuElement *> *)) {
        completion([owner gameMenuItems] ?: @[]);
    }]]];
    _menuButton.hidden = YES;
    [self.view addSubview:_menuButton];
    [NSLayoutConstraint activateConstraints:@[
        [_menuButton.topAnchor constraintEqualToAnchor:self.view.safeAreaLayoutGuide.topAnchor constant:8],
        [_menuButton.trailingAnchor constraintEqualToAnchor:self.view.safeAreaLayoutGuide.trailingAnchor constant:-12],
    ]];

    VirtualStickView *stick = [[VirtualStickView alloc] initWithFrame:CGRectMake(26, 0, 128, 128)];
    stick.translatesAutoresizingMaskIntoConstraints = NO;
    stick.onMove = ^(float x, float y) {
        g_touchPad.leftX.store(x, std::memory_order_relaxed);
        g_touchPad.leftY.store(y, std::memory_order_relaxed);
    };
    [_controlsOverlay addSubview:stick];
    [NSLayoutConstraint activateConstraints:@[
        [stick.widthAnchor constraintEqualToConstant:128],
        [stick.heightAnchor constraintEqualToConstant:128],
        [stick.leadingAnchor constraintEqualToAnchor:_controlsOverlay.safeAreaLayoutGuide.leadingAnchor constant:24],
        [stick.bottomAnchor constraintEqualToAnchor:_controlsOverlay.safeAreaLayoutGuide.bottomAnchor constant:-22],
    ]];

    auto addBtn = ^(NSString *title, uint16_t mask, UIColor *color, CGFloat size) {
        TouchPadButton *b = [TouchPadButton buttonWithTitle:title mask:mask color:color];
        b.translatesAutoresizingMaskIntoConstraints = NO;
        [self->_controlsOverlay addSubview:b];
        [NSLayoutConstraint activateConstraints:@[
            [b.widthAnchor constraintEqualToConstant:size],
            [b.heightAnchor constraintEqualToConstant:size],
        ]];
        return b;
    };

    TouchPadButton *l2 = addBtn(@"L2", PAD_L2, UIColor.systemGrayColor, 46);
    TouchPadButton *l1 = addBtn(@"L1", PAD_L1, UIColor.systemGrayColor, 46);
    [NSLayoutConstraint activateConstraints:@[
        [l2.leadingAnchor constraintEqualToAnchor:_controlsOverlay.safeAreaLayoutGuide.leadingAnchor constant:22],
        [l2.topAnchor constraintEqualToAnchor:_controlsOverlay.safeAreaLayoutGuide.topAnchor constant:44],
        [l1.leadingAnchor constraintEqualToAnchor:l2.trailingAnchor constant:12],
        [l1.topAnchor constraintEqualToAnchor:l2.topAnchor],
    ]];

    TouchPadButton *r1 = addBtn(@"R1", PAD_R1, UIColor.systemGrayColor, 46);
    TouchPadButton *r2 = addBtn(@"R2", PAD_R2, UIColor.systemGrayColor, 46);
    [NSLayoutConstraint activateConstraints:@[
        [r2.trailingAnchor constraintEqualToAnchor:_controlsOverlay.safeAreaLayoutGuide.trailingAnchor constant:-22],
        [r2.topAnchor constraintEqualToAnchor:_controlsOverlay.safeAreaLayoutGuide.topAnchor constant:44],
        [r1.trailingAnchor constraintEqualToAnchor:r2.leadingAnchor constant:-12],
        [r1.topAnchor constraintEqualToAnchor:r2.topAnchor],
    ]];

    TouchPadButton *btnX = addBtn(@"✕", PAD_CROSS, UIColor.systemBlueColor, 54);
    TouchPadButton *btnO = addBtn(@"○", PAD_CIRCLE, UIColor.systemRedColor, 54);
    TouchPadButton *btnSq = addBtn(@"□", PAD_SQUARE, UIColor.systemPinkColor, 54);
    TouchPadButton *btnTri = addBtn(@"△", PAD_TRIANGLE, UIColor.systemGreenColor, 54);
    [NSLayoutConstraint activateConstraints:@[
        [btnO.trailingAnchor constraintEqualToAnchor:_controlsOverlay.safeAreaLayoutGuide.trailingAnchor constant:-20],
        [btnO.bottomAnchor constraintEqualToAnchor:_controlsOverlay.safeAreaLayoutGuide.bottomAnchor constant:-72],
        [btnX.trailingAnchor constraintEqualToAnchor:btnO.leadingAnchor constant:-14],
        [btnX.topAnchor constraintEqualToAnchor:btnO.bottomAnchor constant:-12],
        [btnTri.centerXAnchor constraintEqualToAnchor:btnX.centerXAnchor],
        [btnTri.bottomAnchor constraintEqualToAnchor:btnO.topAnchor constant:12],
        [btnSq.trailingAnchor constraintEqualToAnchor:btnX.leadingAnchor constant:-14],
        [btnSq.centerYAnchor constraintEqualToAnchor:btnO.centerYAnchor],
    ]];

    TouchPadButton *selectBtn = addBtn(@"SEL", PAD_SELECT, UIColor.systemGrayColor, 40);
    TouchPadButton *startBtn = addBtn(@"STA", PAD_START, UIColor.systemGrayColor, 40);
    [NSLayoutConstraint activateConstraints:@[
        [selectBtn.centerXAnchor constraintEqualToAnchor:_controlsOverlay.centerXAnchor constant:-36],
        [selectBtn.bottomAnchor constraintEqualToAnchor:_controlsOverlay.safeAreaLayoutGuide.bottomAnchor constant:-16],
        [startBtn.centerXAnchor constraintEqualToAnchor:_controlsOverlay.centerXAnchor constant:36],
        [startBtn.bottomAnchor constraintEqualToAnchor:selectBtn.bottomAnchor],
    ]];

    _controlsVisible = ([GCController controllers].count == 0);
}

- (void)controllersChanged {
    if (!_gameStarted) return;
    _controlsVisible = ([GCController controllers].count == 0);
    _controlsOverlay.hidden = !_controlsVisible;
}

- (NSArray<UIMenuElement *> *)gameMenuItems {
    __weak GowViewController *weakSelf = self;
    uint32_t maxScale = std::max<uint32_t>(1u, g_hiresMaxScale.load(std::memory_order_relaxed));
    uint32_t curScale = std::min<uint32_t>(g_internalScale.load(std::memory_order_relaxed), maxScale);
    const bool requiresRelaunch = g_scaleRequiresRelaunch.load(std::memory_order_relaxed);
    const NSInteger savedScale = [NSUserDefaults.standardUserDefaults integerForKey:@"InternalScale"];
    const uint32_t selectedScale = requiresRelaunch && savedScale >= 1 && savedScale <= maxScale
        ? static_cast<uint32_t>(savedScale) : curScale;
    auto makeScaleAction = [weakSelf, selectedScale, curScale, maxScale, requiresRelaunch](NSString *title, uint32_t scaleVal) -> UIAction * {
        UIAction *act = [UIAction actionWithTitle:title image:nil identifier:nil handler:^(UIAction *) {
            [NSUserDefaults.standardUserDefaults setInteger:static_cast<NSInteger>(scaleVal) forKey:@"InternalScale"];
            if (!requiresRelaunch) {
                g_internalScale.store(scaleVal, std::memory_order_relaxed);
            } else if (scaleVal != curScale) {
                g_modalOpen.store(true, std::memory_order_release);
                [weakSelf syncPauseState];
                NSString *message = [NSString stringWithFormat:@"Save your progress, then close and reopen the app to use %u× internal resolution.", scaleVal];
                UIAlertController *alert = [UIAlertController alertControllerWithTitle:@"Resolution saved"
                    message:message preferredStyle:UIAlertControllerStyleAlert];
                [alert addAction:[UIAlertAction actionWithTitle:@"OK" style:UIAlertActionStyleDefault handler:^(UIAlertAction *) {
                    g_modalOpen.store(false, std::memory_order_release);
                    [weakSelf syncPauseState];
                }]];
                [weakSelf presentViewController:alert animated:YES completion:nil];
            }
        }];
        act.state = (selectedScale == scaleVal) ? UIMenuElementStateOn : UIMenuElementStateOff;
        if (scaleVal > maxScale) act.attributes = UIMenuElementAttributesDisabled;
        return act;
    };
    UIMenu *resMenu = [UIMenu menuWithTitle:@"Internal Resolution" image:[UIImage systemImageNamed:@"square.resize.up"] identifier:nil options:0 children:@[
        makeScaleAction(@"1× Native", 1u),
        makeScaleAction(@"2× HD", 2u),
        makeScaleAction(@"3× Full HD", 3u),
    ]];

    auto makeModeAction = [weakSelf](NSString *title, GowRenderMode modeVal) -> UIAction * {
        GowViewController *strongSelf = weakSelf;
        UIAction *act = [UIAction actionWithTitle:title image:nil identifier:nil handler:^(UIAction *) {
            GowViewController *s = weakSelf;
            if (!s) return;
            s->_renderMode = modeVal;
            [NSUserDefaults.standardUserDefaults setInteger:modeVal forKey:@"RenderMode"];
        }];
        act.state = (strongSelf && strongSelf->_renderMode == modeVal) ? UIMenuElementStateOn : UIMenuElementStateOff;
        return act;
    };
    NSMutableArray<UIAction *> *upscaleChildren = [NSMutableArray array];
    if (_metalFxSupported) [upscaleChildren addObject:makeModeAction(@"MetalFX Spatial", GowRenderModeMetalFX)];
    if (_cubicPipeline) [upscaleChildren addObject:makeModeAction(@"Smooth Bicubic", GowRenderModeCubic)];
    [upscaleChildren addObjectsFromArray:@[
        makeModeAction(@"Sharp (CAS)", GowRenderModeCAS),
        makeModeAction(@"Crisp Nearest", GowRenderModeCrisp),
        makeModeAction(@"FXAA", GowRenderModeFXAA),
        makeModeAction(@"CRT Scanlines", GowRenderModeCRT),
        makeModeAction(@"Smooth Bilinear", GowRenderModeBilinear),
    ]];
    UIMenu *upscaleMenu = [UIMenu menuWithTitle:@"Display Filter" image:[UIImage systemImageNamed:@"sparkles"] identifier:nil options:0 children:upscaleChildren];

    auto makeAspectAction = [weakSelf](NSString *title, GowAspectMode aspectVal) -> UIAction * {
        GowViewController *strongSelf = weakSelf;
        UIAction *act = [UIAction actionWithTitle:title image:nil identifier:nil handler:^(UIAction *) {
            GowViewController *s = weakSelf;
            if (!s) return;
            s->_aspectMode = aspectVal;
            [NSUserDefaults.standardUserDefaults setInteger:aspectVal forKey:@"AspectMode"];
        }];
        act.state = (strongSelf && strongSelf->_aspectMode == aspectVal) ? UIMenuElementStateOn : UIMenuElementStateOff;
        return act;
    };
    UIMenu *aspectMenu = [UIMenu menuWithTitle:@"Aspect Ratio" image:[UIImage systemImageNamed:@"aspectratio"] identifier:nil options:0 children:@[
        makeAspectAction(@"Original (4:3)", GowAspectModeOriginal4_3),
        makeAspectAction(@"Widescreen (16:9)", GowAspectModeWidescreen16_9),
        makeAspectAction(@"Stretch Full Screen", GowAspectModeStretchFill),
    ]];

    UIAction *touch = [UIAction actionWithTitle:@"Touch Controls" image:[UIImage systemImageNamed:@"gamecontroller"] identifier:nil handler:^(UIAction *) {
        GowViewController *strongSelf = weakSelf;
        if (!strongSelf) return;
        strongSelf->_controlsVisible = !strongSelf->_controlsVisible;
        strongSelf->_controlsOverlay.hidden = !strongSelf->_controlsVisible;
    }];
    touch.state = _controlsVisible ? UIMenuElementStateOn : UIMenuElementStateOff;

    UIAction *fps = [UIAction actionWithTitle:@"Show FPS" image:[UIImage systemImageNamed:@"speedometer"] identifier:nil handler:^(UIAction *) {
        GowViewController *strongSelf = weakSelf;
        if (!strongSelf) return;
        strongSelf->_fpsLabel.hidden = !strongSelf->_fpsLabel.hidden;
        [NSUserDefaults.standardUserDefaults setBool:strongSelf->_fpsLabel.hidden forKey:@"HideFPS"];
    }];
    fps.state = _fpsLabel.hidden ? UIMenuElementStateOff : UIMenuElementStateOn;

    auto makeTextureMode = [](NSString *title, IosTextureFilter mode) -> UIAction * {
        UIAction *action = [UIAction actionWithTitle:title image:nil identifier:nil handler:^(UIAction *) {
            g_textureFilter.store(mode, std::memory_order_relaxed);
            [NSUserDefaults.standardUserDefaults setInteger:static_cast<NSInteger>(mode) forKey:@"TextureFilterMode"];
        }];
        action.state = ps2_ios_texture_filter() == mode ? UIMenuElementStateOn : UIMenuElementStateOff;
        return action;
    };
    UIAction *textureFilter = [UIAction actionWithTitle:@"Anisotropic Filtering (1×)"
        image:nil identifier:nil handler:^(UIAction *) {
            const bool enabled = !g_filterEnabled.load(std::memory_order_relaxed);
            g_filterEnabled.store(enabled, std::memory_order_relaxed);
            [NSUserDefaults.standardUserDefaults setBool:enabled forKey:@"Anisotropic2x"];
            ps2_ios_perf_log("[ios] 1x anisotropic texture filtering: %s\n", enabled ? "on" : "off");
        }];
    textureFilter.state = g_filterEnabled.load(std::memory_order_relaxed)
        ? UIMenuElementStateOn : UIMenuElementStateOff;
    if (!g_filterAvailable.load(std::memory_order_relaxed) ||
        g_internalScale.load(std::memory_order_relaxed) != 1u ||
        g_softwarePresent.load(std::memory_order_relaxed)) {
        textureFilter.attributes = UIMenuElementAttributesDisabled;
    }

    UIAction *swPresent = [UIAction actionWithTitle:@"Full CPU GS (Reference)" image:[UIImage systemImageNamed:@"cpu"] identifier:nil handler:^(UIAction *) {
        g_softwarePresent.store(!g_softwarePresent.load(std::memory_order_relaxed), std::memory_order_relaxed);
    }];
    swPresent.state = g_softwarePresent.load(std::memory_order_relaxed) ? UIMenuElementStateOn : UIMenuElementStateOff;

    UIAction *vuInterp = [UIAction actionWithTitle:@"VU1 Exact Interpreter" image:[UIImage systemImageNamed:@"ladybug"] identifier:nil handler:^(UIAction *) {
        g_vu1Interpreter.store(!g_vu1Interpreter.load(std::memory_order_relaxed), std::memory_order_relaxed);
    }];
    vuInterp.state = g_vu1Interpreter.load(std::memory_order_relaxed) ? UIMenuElementStateOn : UIMenuElementStateOff;

    UIMenu *texturesMenu = [UIMenu menuWithTitle:@"Texture Filtering" image:nil identifier:nil options:0 children:@[
        makeTextureMode(@"Game Default", IosTextureFilter::GameDefault),
        makeTextureMode(@"Nearest", IosTextureFilter::Nearest),
        makeTextureMode(@"Bilinear", IosTextureFilter::Bilinear),
        makeTextureMode(@"Bilinear Except Sprites", IosTextureFilter::BilinearExceptSprites),
        textureFilter,
    ]];
    UIMenu *controlsMenu = [UIMenu menuWithTitle:@"Controls & Display" image:[UIImage systemImageNamed:@"gearshape"] identifier:nil options:0 children:@[touch, fps, swPresent, vuInterp]];
    return @[resMenu, texturesMenu, upscaleMenu, aspectMenu, controlsMenu];
}

- (NSURL *)documentsDirectory {
    return [NSFileManager.defaultManager URLsForDirectory:NSDocumentDirectory inDomains:NSUserDomainMask].firstObject;
}

- (NSURL *)cachesDirectory {
    return [NSFileManager.defaultManager URLsForDirectory:NSCachesDirectory inDomains:NSUserDomainMask].firstObject;
}

- (void)tryAutoBootFromDocuments {
    NSURL *docs = [self documentsDirectory];
    NSURL *imported = [docs URLByAppendingPathComponent:@"GodOfWar.iso"];
    if ([imported checkResourceIsReachableAndReturnError:nil]) {
        [self launchGameWithIsoURL:imported];
        return;
    }
    NSArray<NSURL *> *items = [NSFileManager.defaultManager contentsOfDirectoryAtURL:docs
                                                          includingPropertiesForKeys:nil
                                                                             options:NSDirectoryEnumerationSkipsHiddenFiles
                                                                               error:nil];
    for (NSURL *item in items) {
        if ([[item.pathExtension lowercaseString] isEqualToString:@"iso"]) {
            [self launchGameWithIsoURL:item];
            return;
        }
    }
}

- (void)chooseDisc {
    UIDocumentPickerViewController *picker = [[UIDocumentPickerViewController alloc]
        initForOpeningContentTypes:@[UTTypeData] asCopy:NO];
    picker.delegate = self;
    [self presentViewController:picker animated:YES completion:nil];
}

- (void)documentPicker:(UIDocumentPickerViewController *)picker didPickDocumentsAtURLs:(NSArray<NSURL *> *)urls {
    NSURL *url = urls.firstObject;
    if (!url) return;
    _chooseButton.enabled = NO;
    _statusLabel.text = @"Importing God of War ISO…";

    dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0), ^{
        BOOL scoped = [url startAccessingSecurityScopedResource];
        NSURL *docs = [self documentsDirectory];
        NSURL *dest = [docs URLByAppendingPathComponent:@"GodOfWar.iso"];
        __block NSString *errorMsg = nil;
        NSError *coordErr = nil;
        NSFileCoordinator *coord = [[NSFileCoordinator alloc] initWithFilePresenter:nil];
        [coord coordinateReadingItemAtURL:url options:0 error:&coordErr byAccessor:^(NSURL *localURL) {
            if ([localURL.URLByResolvingSymlinksInPath.path isEqualToString:dest.URLByResolvingSymlinksInPath.path]) return;
            NSURL *temp = [docs URLByAppendingPathComponent:[NSUUID.UUID.UUIDString stringByAppendingString:@".tmp"]];
            NSError *copyErr = nil;
            if (![NSFileManager.defaultManager copyItemAtURL:localURL toURL:temp error:&copyErr]) {
                errorMsg = copyErr.localizedDescription ?: @"Could not copy ISO into app Documents.";
            } else if (std::rename(temp.fileSystemRepresentation, dest.fileSystemRepresentation) != 0) {
                errorMsg = @"Could not finish importing the disc image.";
            }
            if (errorMsg) [NSFileManager.defaultManager removeItemAtURL:temp error:nil];
        }];
        if (scoped) [url stopAccessingSecurityScopedResource];

        dispatch_async(dispatch_get_main_queue(), ^{
            self->_chooseButton.enabled = YES;
            if (errorMsg || coordErr) {
                self->_statusLabel.text = errorMsg ?: coordErr.localizedDescription;
            } else {
                [self launchGameWithIsoURL:dest];
            }
        });
    });
}

struct LaunchArgs {
    std::string isoPath;
    std::string userDir;
    std::string cacheDir;
    __weak GowViewController *controller;
};

static void *gameThreadEntry(void *arg) {
    auto *args = static_cast<LaunchArgs *>(arg);
    {
        std::lock_guard<std::mutex> lock(g_perfMutex);
        const auto path = std::filesystem::path(args->userDir) / "Performance.log";
        g_perfLog = std::fopen(path.c_str(), "w");
        g_perfLines = 0;
    }
    NSString *ver = [NSBundle.mainBundle objectForInfoDictionaryKey:@"CFBundleShortVersionString"] ?: @"?";
    NSString *bld = [NSBundle.mainBundle objectForInfoDictionaryKey:@"CFBundleVersion"] ?: @"?";
    ps2_ios_perf_log("God of War iOS v%s (build %s)\n", ver.UTF8String, bld.UTF8String);
    int status = gow_ios_main(args->isoPath.c_str(), args->userDir.c_str(), args->cacheDir.c_str());
    if (status) {
        ps2_ios_perf_log("[ios] Startup failed (code %d)\n", status);
        __weak GowViewController *controller = args->controller;
        dispatch_async(dispatch_get_main_queue(), ^{ [controller gameFailedToStart:status]; });
    }
    {
        std::lock_guard<std::mutex> lock(g_perfMutex);
        if (g_perfLog) std::fclose(g_perfLog);
        g_perfLog = nullptr;
    }
    delete args;
    return nullptr;
}

- (void)gameFailedToStart:(int)status {
    if (_hasGameThread) pthread_join(_gameThread, nullptr);
    _hasGameThread = NO;
    _gameStarted = NO;
    [_spinner stopAnimating];
    _setupStack.hidden = NO;
    _chooseButton.hidden = NO;
    _menuButton.hidden = YES;
    _controlsOverlay.hidden = YES;
    _statusLabel.text = status == 1
        ? @"Could not read the boot files. Choose the God of War (USA) ISO and check available storage."
        : @"The game could not start. See Performance.log in the God of War folder.";
}

- (void)launchGameWithIsoURL:(NSURL *)isoURL {
    if (_gameStarted) return;
    _gameStarted = YES;
    _statusLabel.text = @"Starting God of War...";
    _chooseButton.hidden = YES;
    [_spinner startAnimating];
    _controlsVisible = ([GCController controllers].count == 0);
    _controlsOverlay.hidden = YES;

    auto *args = new LaunchArgs{
        isoURL.fileSystemRepresentation,
        [self documentsDirectory].fileSystemRepresentation,
        [self cachesDirectory].fileSystemRepresentation,
        self,
    };

    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 16u * 1024u * 1024u);
    int error = pthread_create(&_gameThread, &attr, gameThreadEntry, args);
    pthread_attr_destroy(&attr);
    if (error) {
        delete args;
        _gameStarted = NO;
        [_spinner stopAnimating];
        _chooseButton.hidden = NO;
        _statusLabel.text = @"Could not start the game. Choose the disc to retry.";
        return;
    }
    _hasGameThread = YES;
}

- (void)drawInMTKView:(MTKView *)view {
    if (!g_appActive.load(std::memory_order_acquire)) return;

    {
        std::lock_guard<std::mutex> lock(g_fpsMutex);
        if (_displayedFps != g_fpsText) {
            _displayedFps = g_fpsText;
            _fpsLabel.text = [NSString stringWithUTF8String:_displayedFps.c_str()];
        }
    }

    uint32_t w = 0, h = 0;
    bool dirty = false;
    bool isGpuTex = false;
    uint64_t waitEventVal = 0;
    id<MTLTexture> latchedGpuTex = nil;
    {
        std::lock_guard<std::mutex> lock(g_frame.mutex);
        if (g_frame.sequence != _uploadedSeq && g_frame.width > 0 && g_frame.height > 0) {
            w = g_frame.width;
            h = g_frame.height;
            _frameAspect = g_frame.aspect;
            _uploadedSeq = g_frame.sequence;
            isGpuTex = g_frame.isGpuTex && g_frame.gpuTex != nil;
            if (isGpuTex) {
                latchedGpuTex = g_frame.gpuTex;
                waitEventVal = g_frame.signalValue;
            } else {
                _uploadScratch.swap(g_frame.rgba);
            }
            dirty = true;
        }
    }
    if ((!dirty && !_needsPresent) || (!dirty && !_frameTex)) return;

    if (dirty) {
        if (isGpuTex) {
            _frameTex = latchedGpuTex;
            _frameSignalValue = waitEventVal;
            _texWidth = w;
            _texHeight = h;
        } else {
            _frameSignalValue = 0;
            if (!_frameTex || _frameTex.storageMode == MTLStorageModePrivate || _texWidth != w || _texHeight != h) {
                MTLTextureDescriptor *td = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm width:w height:h mipmapped:NO];
                td.usage = MTLTextureUsageShaderRead;
                _frameTex = [view.device newTextureWithDescriptor:td];
                _texWidth = w;
                _texHeight = h;
            }
            [_frameTex replaceRegion:MTLRegionMake2D(0, 0, w, h) mipmapLevel:0 withBytes:_uploadScratch.data() bytesPerRow:w * 4u];
        }
    }

    id<CAMetalDrawable> drawable = view.currentDrawable;
    MTLRenderPassDescriptor *pass = view.currentRenderPassDescriptor;
    if (!drawable || !pass) {
        _needsPresent = YES;
        return;
    }

    const CGSize sz = view.drawableSize;
    double dstW = sz.width, dstH = sz.height;
    if (_aspectMode != GowAspectModeStretchFill) {
        double targetAspect = (_aspectMode == GowAspectModeOriginal4_3) ? (4.0 / 3.0) : (16.0 / 9.0);
        if (sz.width / sz.height > targetAspect) {
            dstW = sz.height * targetAspect;
        } else {
            dstH = sz.width / targetAspect;
        }
    }

    id<MTLCommandBuffer> cmd = [_queue commandBuffer];
    if (g_mtlSharedEvent && _frameSignalValue > 0) {
        [cmd encodeWaitForEvent:g_mtlSharedEvent value:_frameSignalValue];
    }

    id<MTLTexture> presentTex = _frameTex;
    id<MTLRenderPipelineState> activePipeline = _pipeline;

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunguarded-availability-new"
    if (@available(iOS 16.0, *)) {
        // Only run MetalFX Spatial Scaler at 1x (< 720p); 2x/3x already render at HD and use single-pass CAS.
        if (_renderMode == GowRenderModeMetalFX && _metalFxSupported && _frameTex &&
            _frameTex.height < 720u && dstW > 0 && dstH > 0) {
            const NSUInteger inW = _frameTex.width;
            const NSUInteger inH = _frameTex.height;
            const NSUInteger wantW = static_cast<NSUInteger>(std::clamp(std::lround(dstW), 1L, 4096L));
            const NSUInteger wantH = static_cast<NSUInteger>(std::clamp(std::lround(dstH), 1L, 4096L));
            if (wantW > inW || wantH > inH) {
                if (!_fxScaler || _fxScaler.inputWidth != inW || _fxScaler.inputHeight != inH ||
                    _fxScaler.outputWidth != wantW || _fxScaler.outputHeight != wantH) {
                    MTLFXSpatialScalerDescriptor *fxDesc = [MTLFXSpatialScalerDescriptor new];
                    fxDesc.colorTextureFormat = _frameTex.pixelFormat;
                    fxDesc.outputTextureFormat = _frameTex.pixelFormat;
                    fxDesc.inputWidth = inW;
                    fxDesc.inputHeight = inH;
                    fxDesc.outputWidth = wantW;
                    fxDesc.outputHeight = wantH;
                    fxDesc.colorProcessingMode = MTLFXSpatialScalerColorProcessingModePerceptual;
                    _fxScaler = [fxDesc newSpatialScalerWithDevice:view.device];
                    if (_fxScaler) {
                        MTLTextureDescriptor *otd = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:_frameTex.pixelFormat width:wantW height:wantH mipmapped:NO];
                        otd.usage = MTLTextureUsageShaderRead | MTLTextureUsageRenderTarget | _fxScaler.outputTextureUsage;
                        otd.storageMode = MTLStorageModePrivate;
                        _fxOutputTex = [view.device newTextureWithDescriptor:otd];
                    }
                }
                if (_fxScaler && _fxOutputTex && (_frameTex.usage & _fxScaler.colorTextureUsage) == _fxScaler.colorTextureUsage) {
                    _fxScaler.colorTexture = _frameTex;
                    _fxScaler.inputContentWidth = inW;
                    _fxScaler.inputContentHeight = inH;
                    _fxScaler.outputTexture = _fxOutputTex;
                    [_fxScaler encodeToCommandBuffer:cmd];
                    presentTex = _fxOutputTex;
                    activePipeline = _pipeline;
                }
            }
        }
    }
#pragma clang diagnostic pop

    if (presentTex == _frameTex) {
        switch (_renderMode) {
            case GowRenderModeCrisp: if (_crispPipeline) activePipeline = _crispPipeline; break;
            case GowRenderModeCAS: if (_casPipeline) activePipeline = _casPipeline; break;
            case GowRenderModeMetalFX:
                if (_casPipeline && _frameTex.height < 1200u) activePipeline = _casPipeline;
                break;
            case GowRenderModeFXAA: if (_fxaaPipeline) activePipeline = _fxaaPipeline; break;
            case GowRenderModeCRT: if (_crtPipeline) activePipeline = _crtPipeline; break;
            case GowRenderModeCubic: if (_cubicPipeline) activePipeline = _cubicPipeline; break;
            default: activePipeline = _pipeline; break;
        }
    }

    id<MTLRenderCommandEncoder> enc = [cmd renderCommandEncoderWithDescriptor:pass];
    if (presentTex && activePipeline) {
        [enc setViewport:(MTLViewport){(sz.width - dstW) * 0.5, (sz.height - dstH) * 0.5, dstW, dstH, 0.0, 1.0}];
        [enc setRenderPipelineState:activePipeline];
        [enc setFragmentTexture:presentTex atIndex:0];
        [enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
    }
    [enc endEncoding];
    if (_frameTex.storageMode == MTLStorageModePrivate) {
        std::lock_guard<std::mutex> lock(g_frame.mutex);
        bool stored = false;
        for (auto &entry : g_frame.inFlight) {
            if (entry.tex == _frameTex) { entry.cmd = cmd; stored = true; break; }
        }
        if (!stored) {
            for (auto &entry : g_frame.inFlight) {
                if (!entry.tex || !entry.cmd || entry.cmd.status >= MTLCommandBufferStatusCompleted) {
                    entry.tex = _frameTex; entry.cmd = cmd; stored = true; break;
                }
            }
        }
        if (!stored) { g_frame.inFlight[0].tex = _frameTex; g_frame.inFlight[0].cmd = cmd; }
    }
    [cmd presentDrawable:drawable];
    [cmd commit];
    if (!_setupStack.hidden) {
        [_spinner stopAnimating];
        _setupStack.hidden = YES;
        _menuButton.hidden = NO;
        _controlsOverlay.hidden = !_controlsVisible;
    }
    _needsPresent = NO;
}

- (void)onDisplayLink:(CADisplayLink *)link {
    (void)link;
    if (!g_appActive.load(std::memory_order_acquire)) return;
    [_surface draw];
}

- (void)syncPauseState {
    const bool paused = ps2_ios_is_paused();
    ps2_ios_set_paused(paused);
    {
        std::lock_guard<std::mutex> lock(g_audioMutex);
        syncAudioPauseLocked(paused);
    }
    _displayLink.paused = !g_appActive.load(std::memory_order_acquire);
    if (!paused) _needsPresent = YES;
}

- (void)setAppActive:(BOOL)active {
    if (!active) {
        g_touchPad.buttons.store(0, std::memory_order_relaxed);
        g_touchPad.leftX.store(0.0f, std::memory_order_relaxed);
        g_touchPad.leftY.store(0.0f, std::memory_order_relaxed);
    }
    g_appActive.store(active ? true : false, std::memory_order_release);
    [self syncPauseState];
}

- (void)mtkView:(MTKView *)view drawableSizeWillChange:(CGSize)size { _needsPresent = YES; }
- (void)viewDidAppear:(BOOL)animated { [super viewDidAppear:animated]; _needsPresent = YES; }

- (void)appDidBecomeActive:(NSNotification *)notification {
    [self setAppActive:YES];
}

- (void)appWillResignActive:(NSNotification *)notification {
    [self setAppActive:NO];
}

- (void)dealloc {
    [_displayLink invalidate];
    _displayLink = nil;
    ps2_ios_set_paused(false);
    ps2_ios_request_close();
    if (_hasGameThread) pthread_join(_gameThread, nullptr);
}
@end

@interface GowScene : UIResponder <UIWindowSceneDelegate>
@property (strong, nonatomic) UIWindow *window;
@end

@implementation GowScene
- (void)scene:(UIScene *)scene willConnectToSession:(UISceneSession *)session options:(UISceneConnectionOptions *)connectionOptions {
    bootLog("[boot] GowScene willConnectToSession");
    if (![scene isKindOfClass:UIWindowScene.class]) return;
    self.window = [[UIWindow alloc] initWithWindowScene:(UIWindowScene *)scene];
    self.window.rootViewController = [GowViewController new];
    [self.window makeKeyAndVisible];
}
- (void)sceneDidBecomeActive:(UIScene *)scene {
    if ([self.window.rootViewController isKindOfClass:[GowViewController class]]) {
        [(GowViewController *)self.window.rootViewController setAppActive:YES];
    }
}
- (void)sceneWillResignActive:(UIScene *)scene {
    if ([self.window.rootViewController isKindOfClass:[GowViewController class]]) {
        [(GowViewController *)self.window.rootViewController setAppActive:NO];
    }
}
- (void)sceneDidEnterBackground:(UIScene *)scene {
    if ([self.window.rootViewController isKindOfClass:[GowViewController class]]) {
        [(GowViewController *)self.window.rootViewController setAppActive:NO];
    }
}
- (void)sceneDidDisconnect:(UIScene *)scene { ps2_ios_set_paused(false); ps2_ios_request_close(); }
@end

@interface GowApp : UIResponder <UIApplicationDelegate>
@end

@implementation GowApp
- (void)applicationWillTerminate:(UIApplication *)application { ps2_ios_set_paused(false); ps2_ios_request_close(); }
@end

int main(int argc, char **argv) {
    @autoreleasepool {
        bootLog("[boot] main() entered");
        return UIApplicationMain(argc, argv, nil, NSStringFromClass(GowApp.class));
    }
}
