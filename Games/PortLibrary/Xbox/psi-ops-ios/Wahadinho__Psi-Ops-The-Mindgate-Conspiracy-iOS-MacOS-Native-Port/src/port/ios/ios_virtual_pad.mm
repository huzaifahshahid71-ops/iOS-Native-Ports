#include <cstdarg>
#include <string>
#include <SDL3/SDL_vulkan.h>
extern "C" void ctrl_log(const char *fmt, ...);
#include <TargetConditionals.h>
#if TARGET_OS_IOS
#import <UIKit/UIKit.h>
#import <QuartzCore/QuartzCore.h>
#include <SDL3/SDL.h>
extern "C" void pmenu_toggle(void);
extern "C" void mkb_add_touch_look(long dx, long dy);
extern "C" int pmenu_is_open(void);
#include <atomic>
#include <cstring>
#include <cmath>

static std::atomic<uint16_t> g_buttons{0};
static std::atomic<uint8_t> g_lt{0}, g_rt{0};
static std::atomic<int16_t> g_lx{0}, g_ly{0}, g_rx{0}, g_ry{0};
static std::atomic<uint32_t> g_packet{1};
static std::atomic<bool> g_active{true};

static float g_sensitivity = 1.0f;
static float g_buttonScale = 1.0f;
static NSInteger g_layoutMode = 0; // 0 = Twin-Stick, 1 = Touch-Drag
static BOOL g_editMode = NO;

@class LiquidGlassButton;
static void (^g_onSelectControl)(UIView *ctrl) = nil;

@interface LiquidGlassButton : UIView
@property (nonatomic, copy) NSString *ctrlId;
@property (nonatomic, assign) uint16_t buttonMask;
@property (nonatomic, assign) BOOL isLT, isRT;
@property (nonatomic, copy) void (^onTap)(void);
@property (nonatomic, strong) UIVisualEffectView *blurView;
@property (nonatomic, strong) UILabel *titleLabel;
@property (nonatomic, strong) UITouch *activeTouch;
@property (nonatomic, assign) CGPoint dragStartCenter;
@property (nonatomic, assign) CGPoint dragStartTouch;
- (instancetype)initWithFrame:(CGRect)frame ctrlId:(NSString *)cid title:(NSString *)title accent:(UIColor *)accent cornerRadius:(CGFloat)radius;
@end

@implementation LiquidGlassButton
- (instancetype)initWithFrame:(CGRect)frame ctrlId:(NSString *)cid title:(NSString *)title accent:(UIColor *)accent cornerRadius:(CGFloat)radius {
    if ((self = [super initWithFrame:frame])) {
        _ctrlId = cid;
        self.backgroundColor = [UIColor clearColor];
        self.userInteractionEnabled = YES;
        self.multipleTouchEnabled = YES;
        _blurView = [[UIVisualEffectView alloc] initWithEffect:[UIBlurEffect effectWithStyle:UIBlurEffectStyleSystemUltraThinMaterialDark]];
        _blurView.frame = self.bounds;
        _blurView.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
        _blurView.layer.cornerRadius = radius;
        _blurView.clipsToBounds = YES;
        _blurView.userInteractionEnabled = NO;
        _blurView.layer.borderWidth = 1.25;
        _blurView.layer.borderColor = [UIColor colorWithWhite:1.0 alpha:0.35].CGColor;
        _blurView.userInteractionEnabled = NO;
        [self addSubview:_blurView];

        UIView *tint = [[UIView alloc] initWithFrame:self.bounds];
        tint.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
        tint.backgroundColor = [UIColor colorWithWhite:1.0 alpha:0.07];
        tint.userInteractionEnabled = NO;
        [_blurView.contentView addSubview:tint];

        _titleLabel = [[UILabel alloc] initWithFrame:self.bounds];
        _titleLabel.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
        _titleLabel.text = title;
        _titleLabel.textAlignment = NSTextAlignmentCenter;
        _titleLabel.font = [UIFont systemFontOfSize:(radius > 18 ? 17 : 13) weight:UIFontWeightBold];
        _titleLabel.textColor = accent ? accent : [UIColor colorWithWhite:1.0 alpha:0.94];
        [self addSubview:_titleLabel];
    }
    return self;
}
static void ios_vpad_sync_keys(uint16_t btns, uint8_t lt, uint8_t rt, int16_t lx, int16_t ly);
- (void)setPressed:(BOOL)pressed {
    [UIView animateWithDuration:0.08 animations:^{
        self.transform = pressed ? CGAffineTransformMakeScale(0.91, 0.91) : CGAffineTransformIdentity;
        self.blurView.layer.borderColor = [UIColor colorWithWhite:1.0 alpha:(pressed ? 0.8 : 0.35)].CGColor;
        self.alpha = pressed ? 1.0 : 0.88;
    }];
    if (pressed) {
        @try { UIImpactFeedbackGenerator *gen = [[UIImpactFeedbackGenerator alloc] initWithStyle:UIImpactFeedbackStyleLight]; [gen prepare]; [gen impactOccurred]; } @catch (id e) {}
        if (_onTap) _onTap();
    }
    if (_isLT) g_lt.store(pressed ? 255 : 0);
    else if (_isRT) g_rt.store(pressed ? 255 : 0);
    else if (_buttonMask) {
        uint16_t mask = _buttonMask;
        if (pressed) {
            ctrl_log("[TOUCH] pressed mask=0x%04X\n", mask);
            fflush(stderr);
            uint16_t nb = (uint16_t)(g_buttons.fetch_or(mask) | mask); ios_vpad_sync_keys(nb, g_lt.load(), g_rt.load(), g_lx.load(), g_ly.load());
        } else {
            dispatch_after(dispatch_time(DISPATCH_TIME_NOW, (int64_t)(0.09 * NSEC_PER_SEC)), dispatch_get_main_queue(), ^{
                uint16_t nb = (uint16_t)(g_buttons.fetch_and((uint16_t)~mask) & ~mask); ios_vpad_sync_keys(nb, g_lt.load(), g_rt.load(), g_lx.load(), g_ly.load());
                g_packet.fetch_add(1);
            });
        }
    }
    g_packet.fetch_add(1);
}
- (void)touchesBegan:(NSSet<UITouch *> *)t withEvent:(UIEvent *)e {
    if (g_editMode && _ctrlId) {
        UITouch *touch = [t anyObject];
        self.dragStartCenter = self.center;
        self.dragStartTouch = [touch locationInView:self.superview];
        if (g_onSelectControl) g_onSelectControl(self);
        return;
    }
    if (!self.activeTouch) { self.activeTouch = [t anyObject]; [self setPressed:YES]; }
}
- (void)touchesMoved:(NSSet<UITouch *> *)t withEvent:(UIEvent *)e {
    if (g_editMode && _ctrlId) {
        UITouch *touch = [t anyObject];
        CGPoint pt = [touch locationInView:self.superview];
        self.center = CGPointMake(self.dragStartCenter.x + (pt.x - self.dragStartTouch.x), self.dragStartCenter.y + (pt.y - self.dragStartTouch.y));
        return;
    }
}
- (void)touchesEnded:(NSSet<UITouch *> *)t withEvent:(UIEvent *)e {
    if (g_editMode && _ctrlId) return;
    if (self.activeTouch && [t containsObject:self.activeTouch]) { self.activeTouch = nil; [self setPressed:NO]; }
}
- (void)touchesCancelled:(NSSet<UITouch *> *)t withEvent:(UIEvent *)e {
    if (g_editMode && _ctrlId) return;
    if (self.activeTouch && [t containsObject:self.activeTouch]) { self.activeTouch = nil; [self setPressed:NO]; }
}
@end
@interface LiquidGlassThumbstick : UIView
@property (nonatomic, copy) NSString *ctrlId;
@property (nonatomic, assign) BOOL isRightStick;
@property (nonatomic, assign) BOOL isFloating;
@property (nonatomic, assign) float stickNormX;
@property (nonatomic, assign) float stickNormY;
@property (nonatomic, strong) NSTimer *lookTimer;
@property (nonatomic, strong) UIVisualEffectView *baseView, *knobView;
@property (nonatomic, strong) UITouch *activeTouch;
@property (nonatomic, assign) CGPoint defaultCenter;
@property (nonatomic, strong) NSTimer *sprintTimer;
@property (nonatomic, assign) BOOL sprintLocked;
@property (nonatomic, assign) CGPoint dragStartCenter, dragStartTouch;
@end

@implementation LiquidGlassThumbstick
- (instancetype)initWithFrame:(CGRect)frame ctrlId:(NSString *)cid isRight:(BOOL)isRight floating:(BOOL)floating {
    if ((self = [super initWithFrame:frame])) {
        _ctrlId = cid; _isRightStick = isRight; _isFloating = floating;
        _defaultCenter = self.center;
        self.backgroundColor = [UIColor clearColor];
        self.multipleTouchEnabled = YES;
        if (floating) self.alpha = 0.0;
        CGFloat size = frame.size.width;
        _baseView = [[UIVisualEffectView alloc] initWithEffect:[UIBlurEffect effectWithStyle:UIBlurEffectStyleSystemUltraThinMaterialDark]];
        _baseView.frame = self.bounds;
        _baseView.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
        _baseView.layer.cornerRadius = size * 0.5;
        _baseView.clipsToBounds = YES;
        _baseView.layer.borderWidth = 1.25;
        _baseView.layer.borderColor = [UIColor colorWithWhite:1.0 alpha:0.25].CGColor;
        _baseView.userInteractionEnabled = NO;
        [self addSubview:_baseView];

        CGFloat ks = size * 0.44;
        _knobView = [[UIVisualEffectView alloc] initWithEffect:[UIBlurEffect effectWithStyle:UIBlurEffectStyleSystemThinMaterialLight]];
        _knobView.frame = CGRectMake((size - ks) * 0.5, (size - ks) * 0.5, ks, ks);
        _knobView.layer.cornerRadius = ks * 0.5;
        _knobView.clipsToBounds = YES;
        _knobView.layer.borderWidth = 1.5;
        _knobView.layer.borderColor = [UIColor colorWithWhite:1.0 alpha:0.70].CGColor;
        _knobView.userInteractionEnabled = NO;
        [self addSubview:_knobView];
    }
    return self;
}
- (void)layoutSubviews {
    [super layoutSubviews];
    CGFloat size = self.bounds.size.width;
    _baseView.layer.cornerRadius = size * 0.5;
    CGFloat ks = size * 0.44;
    if (!self.activeTouch) _knobView.frame = CGRectMake((size - ks) * 0.5, (size - ks) * 0.5, ks, ks);
    _knobView.layer.cornerRadius = ks * 0.5;
}
- (void)setSprintActive:(BOOL)active {
    if (_sprintLocked == active) return;
    _sprintLocked = active;
    uint16_t cur = g_buttons.load();
    g_buttons.store(active ? (cur | 0x0040) : (cur & ~0x0040));
    g_packet.fetch_add(1);
    _knobView.layer.borderColor = active ? [UIColor colorWithRed:0.3 green:0.9 blue:0.4 alpha:0.95].CGColor : [UIColor colorWithWhite:1.0 alpha:0.70].CGColor;
    if (active) [[[UIImpactFeedbackGenerator alloc] initWithStyle:UIImpactFeedbackStyleMedium] impactOccurred];
}
- (void)updateStickWithPoint:(CGPoint)pt {
    CGFloat r = self.bounds.size.width * 0.5, maxD = r * 0.72;
    CGFloat dx = pt.x - r, dy = pt.y - r, dist = hypot(dx, dy);
    if (dist > maxD) { dx = (dx / dist) * maxD; dy = (dy / dist) * maxD; }
    _knobView.center = CGPointMake(r + dx, r + dy);
    float nx = (float)(dx / maxD), ny = (float)(-dy / maxD);
    if (_isRightStick) {
        g_rx.store(0); g_ry.store(0);
        self.stickNormX = nx;
        self.stickNormY = ny;
        if (!self.lookTimer) {
            __weak typeof(self) weakSelf = self;
            self.lookTimer = [NSTimer scheduledTimerWithTimeInterval:(1.0 / 60.0) repeats:YES block:^(NSTimer * _Nonnull timer) {
                __strong typeof(weakSelf) s = weakSelf;
                if (!s || !s.activeTouch) return;
                long rdx = (long)lround((double)s.stickNormX * 14.0 * (double)g_sensitivity);
                long rdy = (long)lround((double)(-s.stickNormY) * 14.0 * (double)g_sensitivity);
                if (rdx != 0 || rdy != 0) mkb_add_touch_look(rdx, rdy);
            }];
        }
    } else {
        if (fabsf(nx) < 0.08f) nx = 0.0f;
        if (fabsf(ny) < 0.08f) ny = 0.0f;
        g_lx.store((int16_t)(nx * 32767.0f)); g_ly.store((int16_t)(ny * 32767.0f));
        // Auto-sprint: kada se drzi do ivice (>88%) duze od 1.0s
        if (dist >= maxD * 0.88f) {
            if (!self.sprintTimer && !self.sprintLocked) {
                __weak typeof(self) weakSelf = self;
                self.sprintTimer = [NSTimer scheduledTimerWithTimeInterval:1.0 repeats:NO block:^(NSTimer * _Nonnull timer) {
                    [weakSelf setSprintActive:YES];
                }];
            }
        } else {
            [self.sprintTimer invalidate]; self.sprintTimer = nil;
    [self.lookTimer invalidate]; self.lookTimer = nil;
    self.stickNormX = 0.0f; self.stickNormY = 0.0f;
    [self.lookTimer invalidate]; self.lookTimer = nil;
    self.stickNormX = 0.0f; self.stickNormY = 0.0f;
            if (self.sprintLocked) [self setSprintActive:NO];
        }
    }
    g_packet.fetch_add(1);
}
- (void)resetStick {
    [self.sprintTimer invalidate]; self.sprintTimer = nil;
    if (self.sprintLocked) [self setSprintActive:NO];
    CGFloat r = self.bounds.size.width * 0.5;
    [UIView animateWithDuration:0.12 animations:^{
        self.knobView.center = CGPointMake(r, r);
        if (self.isFloating && !g_editMode) { self.alpha = 0.0; self.center = self.defaultCenter; }
    }];
    if (_isRightStick) { g_rx.store(0); g_ry.store(0); } else { g_lx.store(0); g_ly.store(0); }
    g_packet.fetch_add(1);
}
- (void)touchesBegan:(NSSet<UITouch *> *)t withEvent:(UIEvent *)e {
    if (g_editMode) {
        UITouch *touch = [t anyObject];
        self.dragStartCenter = self.center;
        self.dragStartTouch = [touch locationInView:self.superview];
        if (g_onSelectControl) g_onSelectControl(self);
        return;
    }
    if (!self.activeTouch) { self.activeTouch = [t anyObject]; [self updateStickWithPoint:[self.activeTouch locationInView:self]]; }
}
- (void)touchesMoved:(NSSet<UITouch *> *)t withEvent:(UIEvent *)e {
    if (g_editMode) {
        UITouch *touch = [t anyObject];
        CGPoint pt = [touch locationInView:self.superview];
        self.center = CGPointMake(self.dragStartCenter.x + (pt.x - self.dragStartTouch.x), self.dragStartCenter.y + (pt.y - self.dragStartTouch.y));
        self.defaultCenter = self.center;
        return;
    }
    if (self.activeTouch && [t containsObject:self.activeTouch]) [self updateStickWithPoint:[self.activeTouch locationInView:self]];
}
- (void)touchesEnded:(NSSet<UITouch *> *)t withEvent:(UIEvent *)e { if (!g_editMode && self.activeTouch && [t containsObject:self.activeTouch]) { self.activeTouch = nil; [self resetStick]; } }
- (void)touchesCancelled:(NSSet<UITouch *> *)t withEvent:(UIEvent *)e { if (!g_editMode && self.activeTouch && [t containsObject:self.activeTouch]) { self.activeTouch = nil; [self resetStick]; } }
@end

@interface FloatingStickZone : UIView
@property (nonatomic, weak) LiquidGlassThumbstick *stick;
@end
@implementation FloatingStickZone
- (instancetype)initWithFrame:(CGRect)f { if (self = [super initWithFrame:f]) { self.multipleTouchEnabled = YES; } return self; }
- (void)touchesBegan:(NSSet<UITouch *> *)t withEvent:(UIEvent *)e {
    if (g_editMode || !self.stick || self.stick.activeTouch) return;
    UITouch *touch = [t anyObject];
    CGPoint pt = [touch locationInView:self.superview];
    self.stick.center = pt;
    self.stick.alpha = 1.0;
    [self.stick touchesBegan:t withEvent:e];
}
- (void)touchesMoved:(NSSet<UITouch *> *)t withEvent:(UIEvent *)e { if (!g_editMode) [self.stick touchesMoved:t withEvent:e]; }
- (void)touchesEnded:(NSSet<UITouch *> *)t withEvent:(UIEvent *)e { if (!g_editMode) [self.stick touchesEnded:t withEvent:e]; }
- (void)touchesCancelled:(NSSet<UITouch *> *)t withEvent:(UIEvent *)e { if (!g_editMode) [self.stick touchesCancelled:t withEvent:e]; }
@end

@interface TouchDragCameraZone : UIView
@property (nonatomic, strong) UITouch *dragTouch;
@property (nonatomic, assign) CGPoint lastPt;
@property (nonatomic, assign) double remX;
@property (nonatomic, assign) double remY;
@property (nonatomic, strong) NSTimer *decayTimer;
@end
@implementation TouchDragCameraZone
- (instancetype)initWithFrame:(CGRect)f { if (self = [super initWithFrame:f]) { self.multipleTouchEnabled = YES; } return self; }
- (void)touchesBegan:(NSSet<UITouch *> *)t withEvent:(UIEvent *)e { if (!g_editMode && !self.dragTouch) { self.dragTouch = [t anyObject]; self.lastPt = [self.dragTouch locationInView:self]; self.remX = 0.0; self.remY = 0.0; } }
- (void)touchesMoved:(NSSet<UITouch *> *)t withEvent:(UIEvent *)e {
    if (!g_editMode && self.dragTouch && [t containsObject:self.dragTouch]) {
        CGPoint pt = [self.dragTouch locationInView:self];
        double rawX = (double)(pt.x - self.lastPt.x) * ((double)g_sensitivity * 5.0) + self.remX;
        double rawY = (double)(pt.y - self.lastPt.y) * ((double)g_sensitivity * 5.0) + self.remY;
        self.lastPt = pt;
        long ldx = (long)trunc(rawX);
        long ldy = (long)trunc(rawY);
        self.remX = rawX - (double)ldx;
        self.remY = rawY - (double)ldy;
        if (ldx != 0 || ldy != 0) mkb_add_touch_look(ldx, ldy);
    }
}
- (void)touchesEnded:(NSSet<UITouch *> *)t withEvent:(UIEvent *)e { if (self.dragTouch && [t containsObject:self.dragTouch]) { self.dragTouch = nil; [self.decayTimer invalidate]; g_rx.store(0); g_ry.store(0); g_packet.fetch_add(1); } }
- (void)touchesCancelled:(NSSet<UITouch *> *)t withEvent:(UIEvent *)e { if (self.dragTouch && [t containsObject:self.dragTouch]) { self.dragTouch = nil; [self.decayTimer invalidate]; g_rx.store(0); g_ry.store(0); g_packet.fetch_add(1); } }
@end
@interface PassthroughContainer : UIView
@end
@implementation PassthroughContainer
- (instancetype)initWithFrame:(CGRect)f { if (self = [super initWithFrame:f]) { self.multipleTouchEnabled = YES; } return self; }
- (UIView *)hitTest:(CGPoint)point withEvent:(UIEvent *)event {
    if (pmenu_is_open()) {
        UIView *hit = [super hitTest:point withEvent:event];
        return [hit isKindOfClass:[UIButton class]] ? hit : nil;
    }
    UIView *hit = [super hitTest:point withEvent:event];
    return (hit == self) ? nil : hit;
}
@end

@interface VirtualPadController : NSObject
@property (nonatomic, weak) UIView *rootView;
@property (nonatomic, strong) UIView *overlay;
@property (nonatomic, strong) UIView *controlsContainer;
@property (nonatomic, strong) UIVisualEffectView *settingsPanel;
@property (nonatomic, strong) UIVisualEffectView *editBanner;
@property (nonatomic, weak) UIView *selectedControl;
@property (nonatomic, strong) UISlider *itemScaleSlider;
@property (nonatomic, strong) LiquidGlassButton *hideBtn;
@property (nonatomic, assign) BOOL controlsHidden;
- (void)rebuildControls;
@end

@implementation VirtualPadController
- (void)loadPrefs {
    NSUserDefaults *ud = [NSUserDefaults standardUserDefaults];
    if ([ud objectForKey:@"vpad_mode"]) g_layoutMode = [ud integerForKey:@"vpad_mode"];
    if ([ud objectForKey:@"vpad_sens"]) g_sensitivity = [ud floatForKey:@"vpad_sens"];
}

- (void)saveCustomLayout {
    NSUserDefaults *ud = [NSUserDefaults standardUserDefaults];
    for (UIView *v in self.controlsContainer.subviews) {
        NSString *cid = nil;
        if ([v isKindOfClass:[LiquidGlassButton class]]) cid = ((LiquidGlassButton *)v).ctrlId;
        else if ([v isKindOfClass:[LiquidGlassThumbstick class]]) cid = ((LiquidGlassThumbstick *)v).ctrlId;
        if (cid) {
            [ud setObject:NSStringFromCGRect(v.frame) forKey:[@"vpad_frame_" stringByAppendingString:cid]];
        }
    }
}

- (CGRect)frameForId:(NSString *)cid defaultFrame:(CGRect)def {
    NSString *s = [[NSUserDefaults standardUserDefaults] stringForKey:[@"vpad_frame_" stringByAppendingString:cid]];
    return s ? CGRectFromString(s) : def;
}

- (void)resetCustomLayout {
    NSUserDefaults *ud = [NSUserDefaults standardUserDefaults];
    for (NSString *k in [[ud dictionaryRepresentation] allKeys]) {
        if ([k hasPrefix:@"vpad_frame_"]) [ud removeObjectForKey:k];
    }
    [self rebuildControls];
}

- (void)enterEditMode {
    g_editMode = YES;
    self.settingsPanel.hidden = YES;
    self.editBanner.hidden = NO;
    [self.overlay bringSubviewToFront:self.editBanner];
    for (UIView *v in self.controlsContainer.subviews) {
        if ([v isKindOfClass:[LiquidGlassButton class]] || [v isKindOfClass:[LiquidGlassThumbstick class]]) {
            v.layer.borderWidth = 1.5;
            v.layer.borderColor = [UIColor systemYellowColor].CGColor;
            v.alpha = 1.0;
        }
    }
}

- (void)exitEditMode {
    g_editMode = NO;
    self.editBanner.hidden = YES;
    self.selectedControl = nil;
    for (UIView *v in self.controlsContainer.subviews) { v.layer.borderWidth = 0; if ([v isKindOfClass:[LiquidGlassThumbstick class]] && ((LiquidGlassThumbstick *)v).isFloating) v.alpha = 0.0; }
    [self saveCustomLayout];
}

- (void)itemScaleChanged:(UISlider *)sl {
    if (!self.selectedControl) return;
    CGPoint c = self.selectedControl.center;
    CGFloat base = 54.0;
    if ([self.selectedControl isKindOfClass:[LiquidGlassThumbstick class]]) base = 135.0;
    else if (self.selectedControl.bounds.size.width > self.selectedControl.bounds.size.height + 10) {
        CGFloat w = 66.0 * sl.value, h = 36.0 * sl.value;
        self.selectedControl.bounds = CGRectMake(0, 0, w, h);
        self.selectedControl.center = c;
        return;
    }
    CGFloat sz = base * sl.value;
    self.selectedControl.bounds = CGRectMake(0, 0, sz, sz);
    self.selectedControl.center = c;
    if ([self.selectedControl isKindOfClass:[LiquidGlassButton class]]) {
        ((LiquidGlassButton *)self.selectedControl).blurView.layer.cornerRadius = sz * 0.5;
    }
}

- (void)modeChanged:(UISegmentedControl *)seg {
    g_layoutMode = seg.selectedSegmentIndex;
    [[NSUserDefaults standardUserDefaults] setInteger:g_layoutMode forKey:@"vpad_mode"];
    [self rebuildControls];
}

- (void)sensChanged:(UISlider *)sl {
    g_sensitivity = sl.value;
    [[NSUserDefaults standardUserDefaults] setFloat:g_sensitivity forKey:@"vpad_sens"];
    UILabel *lbl = (UILabel *)[self.settingsPanel viewWithTag:903];
    if (lbl) lbl.text = [NSString stringWithFormat:@"Camera Sensitivity: %.2fx", g_sensitivity];
}

- (void)toggleSettings {
    if (g_editMode) [self exitEditMode];
    self.settingsPanel.hidden = !self.settingsPanel.hidden;
    if (!self.settingsPanel.hidden) [self.overlay bringSubviewToFront:self.settingsPanel];
}

- (void)toggleHide {
    if (g_editMode) [self exitEditMode];
    self.controlsHidden = !self.controlsHidden;
    self.controlsContainer.hidden = self.controlsHidden;
    self.settingsPanel.hidden = YES;
    self.hideBtn.titleLabel.text = self.controlsHidden ? @"Show" : @"Hide";
    self.hideBtn.alpha = self.controlsHidden ? 0.45 : 0.88;
}
- (void)setupInRoot:(UIView *)root {
    self.rootView = root;
    [self loadPrefs];
    CGFloat w = MAX(root.bounds.size.width, root.bounds.size.height);
    CGFloat h = MIN(root.bounds.size.width, root.bounds.size.height);

    self.overlay = [[PassthroughContainer alloc] initWithFrame:CGRectMake(0, 0, w, h)];
    self.overlay.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
    self.overlay.multipleTouchEnabled = YES;

    self.controlsContainer = [[PassthroughContainer alloc] initWithFrame:self.overlay.bounds];
    self.controlsContainer.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
    self.controlsContainer.multipleTouchEnabled = YES;
    [self.overlay addSubview:self.controlsContainer];

    __weak typeof(self) weakSelf = self;
    g_onSelectControl = ^(UIView *ctrl) {
        weakSelf.selectedControl = ctrl;
        weakSelf.itemScaleSlider.value = 1.0f;
    };

    LiquidGlassButton *touchBtn = [[LiquidGlassButton alloc] initWithFrame:CGRectMake(w/2 - 74, 14, 66, 30) ctrlId:nil title:@"Touch" accent:nil cornerRadius:12];
    touchBtn.onTap = ^{ [weakSelf toggleSettings]; };
    [self.overlay addSubview:touchBtn];

    self.hideBtn = [[LiquidGlassButton alloc] initWithFrame:CGRectMake(w/2 + 8, 14, 66, 30) ctrlId:nil title:@"Hide" accent:nil cornerRadius:12];
    self.hideBtn.onTap = ^{ [weakSelf toggleHide]; };
    [self.overlay addSubview:self.hideBtn];

    CGFloat ew = 340, eh = 92;
    self.editBanner = [[UIVisualEffectView alloc] initWithEffect:[UIBlurEffect effectWithStyle:UIBlurEffectStyleSystemMaterialDark]];
    self.editBanner.frame = CGRectMake((w - ew)/2, 52, ew, eh);
    self.editBanner.layer.cornerRadius = 18; self.editBanner.clipsToBounds = YES;
    self.editBanner.layer.borderWidth = 1.2; self.editBanner.layer.borderColor = [UIColor systemYellowColor].CGColor;
    self.editBanner.hidden = YES;

    UILabel *el = [[UILabel alloc] initWithFrame:CGRectMake(14, 8, ew - 28, 18)];
    el.text = @"Drag any button • Tap & slide to resize"; el.textColor = [UIColor whiteColor]; el.font = [UIFont boldSystemFontOfSize:12];
    [self.editBanner.contentView addSubview:el];

    self.itemScaleSlider = [[UISlider alloc] initWithFrame:CGRectMake(14, 30, ew - 160, 26)];
    self.itemScaleSlider.minimumValue = 0.65f; self.itemScaleSlider.maximumValue = 1.60f; self.itemScaleSlider.value = 1.0f;
    [self.itemScaleSlider addTarget:self action:@selector(itemScaleChanged:) forControlEvents:UIControlEventValueChanged];
    [self.editBanner.contentView addSubview:self.itemScaleSlider];

    UIButton *resetBtn = [UIButton buttonWithType:UIButtonTypeSystem];
    resetBtn.frame = CGRectMake(ew - 138, 28, 60, 30);
    [resetBtn setTitle:@"Reset" forState:UIControlStateNormal];
    [resetBtn setTitleColor:[UIColor systemRedColor] forState:UIControlStateNormal];
    [resetBtn addTarget:self action:@selector(resetCustomLayout) forControlEvents:UIControlEventTouchUpInside];
    [self.editBanner.contentView addSubview:resetBtn];

    UIButton *doneBtn = [UIButton buttonWithType:UIButtonTypeSystem];
    doneBtn.frame = CGRectMake(ew - 72, 28, 60, 30);
    [doneBtn setTitle:@"OK" forState:UIControlStateNormal];
    doneBtn.titleLabel.font = [UIFont boldSystemFontOfSize:15];
    [doneBtn setTitleColor:[UIColor systemGreenColor] forState:UIControlStateNormal];
    [doneBtn addTarget:self action:@selector(exitEditMode) forControlEvents:UIControlEventTouchUpInside];
    [self.editBanner.contentView addSubview:doneBtn];
    [self.overlay addSubview:self.editBanner];

    CGFloat pw = 310, ph = 205;
    self.settingsPanel = [[UIVisualEffectView alloc] initWithEffect:[UIBlurEffect effectWithStyle:UIBlurEffectStyleSystemMaterialDark]];
    self.settingsPanel.frame = CGRectMake((w - pw)/2, 54, pw, ph);
    self.settingsPanel.layer.cornerRadius = 20; self.settingsPanel.clipsToBounds = YES;
    self.settingsPanel.layer.borderWidth = 1.2; self.settingsPanel.layer.borderColor = [UIColor colorWithWhite:1.0 alpha:0.35].CGColor;
    self.settingsPanel.hidden = YES;

    UIView *cv = self.settingsPanel.contentView;
    UILabel *l1 = [[UILabel alloc] initWithFrame:CGRectMake(16, 12, pw - 32, 18)];
    l1.text = @"Control Layout"; l1.textColor = [UIColor whiteColor]; l1.font = [UIFont boldSystemFontOfSize:13];
    [cv addSubview:l1];

    UISegmentedControl *seg = [[UISegmentedControl alloc] initWithItems:@[@"Twin-Stick", @"Touch-Drag"]];
    seg.frame = CGRectMake(16, 34, pw - 32, 30); seg.selectedSegmentIndex = g_layoutMode;
    [seg addTarget:self action:@selector(modeChanged:) forControlEvents:UIControlEventValueChanged];
    [cv addSubview:seg];

    UILabel *l3 = [[UILabel alloc] initWithFrame:CGRectMake(16, 76, pw - 32, 18)];
    l3.tag = 903;
    l3.text = [NSString stringWithFormat:@"Camera Sensitivity: %.2fx", g_sensitivity]; l3.textColor = [UIColor whiteColor]; l3.font = [UIFont boldSystemFontOfSize:13];
    [cv addSubview:l3];

    UISlider *sens = [[UISlider alloc] initWithFrame:CGRectMake(16, 98, pw - 32, 28)];
    sens.minimumValue = 0.25f; sens.maximumValue = 15.0f; sens.value = fminf(15.0f, fmaxf(0.25f, g_sensitivity));
    [sens addTarget:self action:@selector(sensChanged:) forControlEvents:UIControlEventValueChanged];
    [cv addSubview:sens];

    UIButton *editBtn = [UIButton buttonWithType:UIButtonTypeSystem];
    editBtn.frame = CGRectMake(16, 144, pw - 32, 38);
    editBtn.backgroundColor = [UIColor colorWithWhite:1.0 alpha:0.15];
    editBtn.layer.cornerRadius = 12;
    [editBtn setTitle:@"Customize Layout (Drag & Resize)" forState:UIControlStateNormal];
    [editBtn setTitleColor:[UIColor whiteColor] forState:UIControlStateNormal];
    editBtn.titleLabel.font = [UIFont boldSystemFontOfSize:14];
    [editBtn addTarget:self action:@selector(enterEditMode) forControlEvents:UIControlEventTouchUpInside];
    [cv addSubview:editBtn];

    [self.overlay addSubview:self.settingsPanel];
    [self rebuildControls];
    [root addSubview:self.overlay];
    [root bringSubviewToFront:self.overlay];
}
- (void)rebuildControls {
    for (UIView *sub in [self.controlsContainer.subviews copy]) [sub removeFromSuperview];
    CGFloat w = self.controlsContainer.bounds.size.width;
    CGFloat h = self.controlsContainer.bounds.size.height;

    if (g_layoutMode == 1) {
        TouchDragCameraZone *dragZone = [[TouchDragCameraZone alloc] initWithFrame:CGRectMake(w * 0.45, 50, w * 0.55, h - 50)];
        [self.controlsContainer addSubview:dragZone];
    }

    CGFloat m = 26.0, ss = (h > 600) ? 146.0 : 120.0, bs = (h > 600) ? 54.0 : 46.0;

    CGRect lsFrame = [self frameForId:@"ls" defaultFrame:CGRectMake(m + 14, h - ss - m, ss, ss)];
    LiquidGlassThumbstick *leftStick = [[LiquidGlassThumbstick alloc] initWithFrame:lsFrame ctrlId:@"ls" isRight:NO floating:YES];
    FloatingStickZone *floatZone = [[FloatingStickZone alloc] initWithFrame:CGRectMake(0, 95, w * 0.42, h - 95)];
    floatZone.stick = leftStick;
    [self.controlsContainer addSubview:floatZone];
    [self.controlsContainer addSubview:leftStick];

    if (g_layoutMode == 0) {
        UIView *rightBlocker = [[UIView alloc] initWithFrame:CGRectMake(w * 0.45, 50, w * 0.55, h - 50)];
        rightBlocker.backgroundColor = [UIColor clearColor];
        rightBlocker.multipleTouchEnabled = YES;
        [self.controlsContainer addSubview:rightBlocker];
        CGFloat rs = ss * 0.92;
        CGRect rsFrame = [self frameForId:@"rs" defaultFrame:CGRectMake(w - rs - m - 96, h - rs - m - 24, rs, rs)];
        LiquidGlassThumbstick *rightStick = [[LiquidGlassThumbstick alloc] initWithFrame:rsFrame ctrlId:@"rs" isRight:YES floating:NO];
        [self.controlsContainer addSubview:rightStick];    }

    CGFloat ds = 36.0, dx = m + ss + 64.0, dy = h - m - ds * 1.55;
    LiquidGlassButton *dUp = [[LiquidGlassButton alloc] initWithFrame:[self frameForId:@"dup" defaultFrame:CGRectMake(dx, dy - ds, ds, ds)] ctrlId:@"dup" title:@"▲" accent:nil cornerRadius:10]; dUp.buttonMask = 0x0001; [self.controlsContainer addSubview:dUp];
    LiquidGlassButton *dDn = [[LiquidGlassButton alloc] initWithFrame:[self frameForId:@"ddn" defaultFrame:CGRectMake(dx, dy + ds, ds, ds)] ctrlId:@"ddn" title:@"▼" accent:nil cornerRadius:10]; dDn.buttonMask = 0x0002; [self.controlsContainer addSubview:dDn];
    LiquidGlassButton *dLt = [[LiquidGlassButton alloc] initWithFrame:[self frameForId:@"dlt" defaultFrame:CGRectMake(dx - ds, dy, ds, ds)] ctrlId:@"dlt" title:@"◀" accent:nil cornerRadius:10]; dLt.buttonMask = 0x0004; [self.controlsContainer addSubview:dLt];
    LiquidGlassButton *dRt = [[LiquidGlassButton alloc] initWithFrame:[self frameForId:@"drt" defaultFrame:CGRectMake(dx + ds, dy, ds, ds)] ctrlId:@"drt" title:@"▶" accent:nil cornerRadius:10]; dRt.buttonMask = 0x0008; [self.controlsContainer addSubview:dRt];

    CGFloat cx = w - m - bs * 1.45, cy = (g_layoutMode == 0) ? (h - m - ss * 0.92 - bs * 0.75) : (h - m - bs * 1.65), sp = bs * 0.92;
    LiquidGlassButton *bY = [[LiquidGlassButton alloc] initWithFrame:[self frameForId:@"by" defaultFrame:CGRectMake(cx - bs/2, cy - sp - bs/2, bs, bs)] ctrlId:@"by" title:@"Y" accent:[UIColor colorWithRed:1.0 green:0.84 blue:0.2 alpha:1.0] cornerRadius:bs/2]; bY.buttonMask = 0x8000; [self.controlsContainer addSubview:bY];
    LiquidGlassButton *bA = [[LiquidGlassButton alloc] initWithFrame:[self frameForId:@"ba" defaultFrame:CGRectMake(cx - bs/2, cy + sp - bs/2, bs, bs)] ctrlId:@"ba" title:@"A" accent:[UIColor colorWithRed:0.3 green:0.9 blue:0.4 alpha:1.0] cornerRadius:bs/2]; bA.buttonMask = 0x1000; [self.controlsContainer addSubview:bA];
    LiquidGlassButton *bX = [[LiquidGlassButton alloc] initWithFrame:[self frameForId:@"bx" defaultFrame:CGRectMake(cx - sp - bs/2, cy - bs/2, bs, bs)] ctrlId:@"bx" title:@"X" accent:[UIColor colorWithRed:0.35 green:0.7 blue:1.0 alpha:1.0] cornerRadius:bs/2]; bX.buttonMask = 0x4000; [self.controlsContainer addSubview:bX];
    LiquidGlassButton *bB = [[LiquidGlassButton alloc] initWithFrame:[self frameForId:@"bb" defaultFrame:CGRectMake(cx + sp - bs/2, cy - bs/2, bs, bs)] ctrlId:@"bb" title:@"B" accent:[UIColor colorWithRed:1.0 green:0.35 blue:0.35 alpha:1.0] cornerRadius:bs/2]; bB.buttonMask = 0x2000; [self.controlsContainer addSubview:bB];

    CGFloat pw = 66.0, ph = 36.0;
    LiquidGlassButton *bLT = [[LiquidGlassButton alloc] initWithFrame:[self frameForId:@"blt" defaultFrame:CGRectMake(m + 14, m, pw, ph)] ctrlId:@"blt" title:@"LT" accent:nil cornerRadius:13]; bLT.isLT = YES; [self.controlsContainer addSubview:bLT];
    LiquidGlassButton *bLB = [[LiquidGlassButton alloc] initWithFrame:[self frameForId:@"blb" defaultFrame:CGRectMake(m + 14, m + ph + 8, pw, ph)] ctrlId:@"blb" title:@"LB" accent:nil cornerRadius:13]; bLB.buttonMask = 0x0100; [self.controlsContainer addSubview:bLB];
    LiquidGlassButton *bRT = [[LiquidGlassButton alloc] initWithFrame:[self frameForId:@"brt" defaultFrame:CGRectMake(w - m - pw, m, pw, ph)] ctrlId:@"brt" title:@"RT" accent:nil cornerRadius:13]; bRT.isRT = YES; [self.controlsContainer addSubview:bRT];
    LiquidGlassButton *bRB = [[LiquidGlassButton alloc] initWithFrame:[self frameForId:@"brb" defaultFrame:CGRectMake(w - m - pw, m + ph + 8, pw, ph)] ctrlId:@"brb" title:@"RB" accent:nil cornerRadius:13]; bRB.buttonMask = 0x0200; [self.controlsContainer addSubview:bRB];
    LiquidGlassButton *bL3 = [[LiquidGlassButton alloc] initWithFrame:[self frameForId:@"bl3" defaultFrame:CGRectMake(m + 14, m + (ph + 8) * 2, pw, ph)] ctrlId:@"bl3" title:@"LS" accent:nil cornerRadius:13]; bL3.buttonMask = 0x0040; [self.controlsContainer addSubview:bL3];
    LiquidGlassButton *bR3 = [[LiquidGlassButton alloc] initWithFrame:[self frameForId:@"br3" defaultFrame:CGRectMake(w - m - pw, m + (ph + 8) * 2, pw, ph)] ctrlId:@"br3" title:@"RS" accent:nil cornerRadius:13]; bR3.buttonMask = 0x0080; [self.controlsContainer addSubview:bR3];

    LiquidGlassButton *bV = [[LiquidGlassButton alloc] initWithFrame:[self frameForId:@"bv" defaultFrame:CGRectMake(w/2 - 134, 14, 48, 30)] ctrlId:@"bv" title:@"⧉" accent:nil cornerRadius:11]; bV.buttonMask = 0x0020; [self.controlsContainer addSubview:bV];
    LiquidGlassButton *bM = [[LiquidGlassButton alloc] initWithFrame:[self frameForId:@"bm" defaultFrame:CGRectMake(w/2 + 86, 14, 48, 30)] ctrlId:@"bm" title:@"☰" accent:nil cornerRadius:11]; bM.buttonMask = 0x0010; [self.controlsContainer addSubview:bM];
    UIButton *optBtn = [UIButton buttonWithType:UIButtonTypeSystem];
    optBtn.frame = CGRectMake(w/2 + 142, 14, 52, 30);
    optBtn.backgroundColor = [UIColor colorWithWhite:1.0 alpha:0.16];
    optBtn.layer.cornerRadius = 11;
    optBtn.layer.borderWidth = 1.0;
    optBtn.layer.borderColor = [UIColor colorWithWhite:1.0 alpha:0.35].CGColor;
    [optBtn setTitle:@"OPT" forState:UIControlStateNormal];
    [optBtn setTitleColor:[UIColor whiteColor] forState:UIControlStateNormal];
    optBtn.titleLabel.font = [UIFont systemFontOfSize:12 weight:UIFontWeightBold];
    [optBtn addTarget:self action:@selector(togglePortOptionsMenu) forControlEvents:UIControlEventTouchUpInside];
    [self.overlay addSubview:optBtn];
}
- (void)togglePortOptionsMenu { pmenu_toggle(); }
@end

static void gr2_ns_exception_handler(NSException *exception) {
    fprintf(stderr, "[OBJC-EXCEPTION] %s: %s\n%s\n",
            exception.name.UTF8String,
            exception.reason.UTF8String,
            exception.callStackSymbols.description.UTF8String);
    fflush(stderr);
}

static VirtualPadController *g_padCtrl = nil;
static UIWindowScene *g_activeWindowScene = nil;
static __weak UIWindow *g_sdlUIWindow = nil;

@interface GR2SceneDelegate : UIResponder <UIWindowSceneDelegate>
@property (strong, nonatomic) UIWindow *window;
@end

@implementation GR2SceneDelegate
- (void)scene:(UIScene *)scene willConnectToSession:(UISceneSession *)session options:(UISceneConnectionOptions *)connectionOptions {
    if ([scene isKindOfClass:[UIWindowScene class]]) {
        g_activeWindowScene = (UIWindowScene *)scene;
        if (g_sdlUIWindow) {
            g_sdlUIWindow.windowScene = g_activeWindowScene;
            g_sdlUIWindow.frame = g_activeWindowScene.coordinateSpace.bounds;
            g_sdlUIWindow.hidden = NO;
            [g_sdlUIWindow makeKeyAndVisible];
        }
    }
}
- (void)sceneDidBecomeActive:(UIScene *)scene {
    if ([scene isKindOfClass:[UIWindowScene class]]) {
        g_activeWindowScene = (UIWindowScene *)scene;
        if (g_sdlUIWindow) {
            g_sdlUIWindow.windowScene = g_activeWindowScene;
            g_sdlUIWindow.frame = g_activeWindowScene.coordinateSpace.bounds;
            g_sdlUIWindow.hidden = NO;
            [g_sdlUIWindow makeKeyAndVisible];
        }
    }
}
@end

extern "C" void mkb_set_vk(int vk, int down);
extern "C" void ctrl_log(const char *fmt, ...);
static void ios_vpad_sync_keys(uint16_t btns, uint8_t lt, uint8_t rt, int16_t lx, int16_t ly) {
    mkb_set_vk(0x26, (btns & 0x0001) != 0); /* DPAD_UP -> VK_UP */
    mkb_set_vk(0x28, (btns & 0x0002) != 0); /* DPAD_DOWN -> VK_DOWN */
    mkb_set_vk(0x25, (btns & 0x0004) != 0); /* DPAD_LEFT -> VK_LEFT */
    mkb_set_vk(0x27, (btns & 0x0008) != 0); /* DPAD_RIGHT -> VK_RIGHT */
    mkb_set_vk(0x0D, ((btns & 0x0010) || (btns & 0x1000)) ? 1 : 0); /* START or A -> VK_RETURN */
    mkb_set_vk(0x1B, ((btns & 0x0020) || (btns & 0x2000)) ? 1 : 0); /* BACK or B -> VK_ESCAPE */
    mkb_set_vk(0x52, (btns & 0x1000) != 0); /* A -> R */
    mkb_set_vk(0x46, (btns & 0x4000) != 0); /* X -> F */
    mkb_set_vk(0x56, (btns & 0x8000) != 0); /* Y -> V */
    mkb_set_vk(0x45, (btns & 0x0100) != 0); /* RB/Black -> E */
    mkb_set_vk(0x51, (btns & 0x0200) != 0); /* LB/White -> Q */
    mkb_set_vk(0x4D, lt > 64);             /* LT -> M */
    mkb_set_vk(0x20, rt > 64);             /* RT -> VK_SPACE */
    mkb_set_vk(0x57, ly > 10000);          /* LY+ -> W */
    mkb_set_vk(0x53, ly < -10000);         /* LY- -> S */
    mkb_set_vk(0x41, lx < -10000);         /* LX- -> A */
    mkb_set_vk(0x44, lx > 10000);          /* LX+ -> D */
}
extern "C" int ios_vpad_active(void) { return 1; }

extern "C" void ios_vpad_fill_state(uint8_t state[16]) {
    uint32_t pkt = g_packet.load();
    uint16_t btns = g_buttons.load();
    uint8_t lt = g_lt.load(), rt = g_rt.load();
    int16_t lx = g_lx.load(), ly = g_ly.load(), rx = g_rx.load(), ry = g_ry.load();
    std::memcpy(state, &pkt, 4); std::memcpy(state + 4, &btns, 2);
    state[6] = lt; state[7] = rt;
    std::memcpy(state + 8, &lx, 2); std::memcpy(state + 10, &ly, 2);
    std::memcpy(state + 12, &rx, 2); std::memcpy(state + 14, &ry, 2);
}
extern "C" void ios_vpad_attach_to_window(SDL_Window *win) {
    UIWindow *sdlWin = nil;
    if (win) {
        void *ptr = SDL_GetPointerProperty(SDL_GetWindowProperties(win), SDL_PROP_WINDOW_UIKIT_WINDOW_POINTER, nullptr);
        if (ptr) sdlWin = (__bridge UIWindow *)ptr;
    }
    NSSetUncaughtExceptionHandler(&gr2_ns_exception_handler);
    fprintf(stderr, "[VPAD] Scheduling LiquidGlassGamepad on main queue (sdlWin=%p)...\n", (__bridge void *)sdlWin);
    fflush(stderr);
    dispatch_async(dispatch_get_main_queue(), ^{
        @try {
            UIWindow *uiWin = sdlWin;
            if (!uiWin) {
                for (UIScene *sc in [UIApplication sharedApplication].connectedScenes) {
                    if ([sc isKindOfClass:[UIWindowScene class]]) {
                        UIWindowScene *ws = (UIWindowScene *)sc;
                        for (UIWindow *w in ws.windows) {
                            if (w.isKeyWindow) { uiWin = w; break; }
                        }
                        if (!uiWin && ws.windows.count > 0) uiWin = ws.windows.lastObject;
                        if (uiWin) break;
                    }
                }
            }
            if (!uiWin) uiWin = [UIApplication sharedApplication].windows.lastObject;
            UIView *root = uiWin.rootViewController ? uiWin.rootViewController.view : uiWin;
            fprintf(stderr, "[VPAD] Main queue attaching to uiWin=%p root=%p\n", (__bridge void *)uiWin, (__bridge void *)root);
            fflush(stderr);
            if (!root) return;
            if (!g_padCtrl) { g_padCtrl = [[VirtualPadController alloc] init]; [g_padCtrl setupInRoot:root]; }
            else if (g_padCtrl.overlay.superview != root) { [root addSubview:g_padCtrl.overlay]; }
            g_padCtrl.overlay.frame = root.bounds;
            g_padCtrl.overlay.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
            [root bringSubviewToFront:g_padCtrl.overlay];
            [NSTimer scheduledTimerWithTimeInterval:0.016 repeats:YES block:^(NSTimer * _Nonnull t) {
                (void)t;
                if (!g_padCtrl || !g_padCtrl.overlay) return;
                UIView *r = g_padCtrl.overlay.superview;
                if (r) {
                    if (!CGRectEqualToRect(g_padCtrl.overlay.frame, r.bounds)) {
                        g_padCtrl.overlay.frame = r.bounds;
                        if (g_padCtrl.controlsContainer) {
                            g_padCtrl.controlsContainer.frame = r.bounds;
                        }
                    }
                    [r bringSubviewToFront:g_padCtrl.overlay];
                }
            }];
        } @catch (NSException *ex) {
            fprintf(stderr, "[VPAD-EX] %s: %s\n", ex.name.UTF8String, ex.reason.UTF8String);
            fflush(stderr);
        }
    });
}

extern "C" void *ios_create_sdl_window_on_main(int w, int h) {
    __block SDL_Window *win = NULL;
    void (^blk)(void) = ^{
        SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
        SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
        SDL_SetHint(SDL_HINT_MOUSE_TOUCH_EVENTS, "0");
        win = SDL_CreateWindow("Psi-Ops", w, h,
                               SDL_WINDOW_METAL | SDL_WINDOW_FULLSCREEN | SDL_WINDOW_HIGH_PIXEL_DENSITY);
        for (UIScene *scene in [UIApplication sharedApplication].connectedScenes) {
            if ([scene isKindOfClass:[UIWindowScene class]]) {
                UIWindowScene *ws = (UIWindowScene *)scene;
                for (UIWindow *uw in ws.windows) {
                    uw.backgroundColor = [UIColor clearColor];
                    [uw makeKeyAndVisible];
                }
            }
        }
    };
    if ([NSThread isMainThread]) blk();
    else dispatch_sync(dispatch_get_main_queue(), blk);
    return (void *)win;
}

extern "C" void *ios_create_metal_layer(SDL_Window *win) {
    __block void *layer = NULL;
    void (^blk)(void) = ^{
        SDL_MetalView mv = SDL_Metal_CreateView(win);
        layer = mv ? SDL_Metal_GetLayer(mv) : NULL;
        if (mv && layer) {
            UIView *mview = (__bridge UIView *)mv;
            CAMetalLayer *cl = (__bridge CAMetalLayer *)layer;
            UIWindow *ownWin = mview.window;
            if (ownWin) {
                g_sdlUIWindow = ownWin;
                if (!g_activeWindowScene) {
                    for (UIScene *sc in [UIApplication sharedApplication].connectedScenes) {
                        if ([sc isKindOfClass:[UIWindowScene class]]) {
                            g_activeWindowScene = (UIWindowScene *)sc;
                            break;
                        }
                    }
                }
                if (g_activeWindowScene && ownWin.windowScene != g_activeWindowScene) {
                    ownWin.windowScene = g_activeWindowScene;
                    ownWin.frame = g_activeWindowScene.coordinateSpace.bounds;
                }
                ownWin.hidden = NO;
                ownWin.alpha = 1.0;
                [ownWin makeKeyAndVisible];
                UIView *root = mview.superview ? mview.superview : (ownWin.rootViewController ? ownWin.rootViewController.view : ownWin);
                if (root) {
                    mview.frame = root.bounds;
                    mview.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
                    [root bringSubviewToFront:mview];
                    cl.frame = mview.bounds;
                    if (!g_padCtrl) {
                        g_padCtrl = [[VirtualPadController alloc] init];
                        [g_padCtrl setupInRoot:root];
                    } else if (g_padCtrl.overlay.superview != root) {
                        [root addSubview:g_padCtrl.overlay];
                    }
                    if (g_padCtrl && g_padCtrl.overlay) {
                        g_padCtrl.overlay.frame = root.bounds;
                        g_padCtrl.overlay.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
                        [root bringSubviewToFront:g_padCtrl.overlay];
                    }
                }
            }
        }
    };
    if ([NSThread isMainThread]) blk();
    else dispatch_sync(dispatch_get_main_queue(), blk);
    return layer;
}




static std::atomic<bool> g_ios_in_background{false};
static std::atomic<int> g_ios_trace_frames{10};
static bool g_ios_lifecycle_registered = false;

extern "C" void ios_trace_log(const char *fmt, ...) {
    const char *home = getenv("HOME");
    if (!home) return;
    std::string path = std::string(home) + "/Documents/psiops_render_trace.log";
    FILE *f = fopen(path.c_str(), "a");
    if (!f) return;
    va_list ap;
    va_start(ap, fmt);
    vfprintf(f, fmt, ap);
    va_end(ap);
    fflush(f);
    fclose(f);
}

extern "C" bool ios_is_in_background(void) {
    return g_ios_in_background.load(std::memory_order_acquire);
}

extern "C" bool ios_consume_swapchain_dirty(void) {
    return false;
}

extern "C" bool ios_consume_trace_frame(void) {
    int n = g_ios_trace_frames.load(std::memory_order_relaxed);
    if (n <= 0) return false;
    g_ios_trace_frames.fetch_sub(1, std::memory_order_relaxed);
    return true;
}

static void ios_dump_hierarchy(UIView *v, int depth) {
    if (!v) return;
    CALayer *ly = v.layer;
    if ([ly isKindOfClass:[CAMetalLayer class]]) {
        CAMetalLayer *ml = (CAMetalLayer *)ly;
        ios_trace_log("  [METAL-LAYER d=%d] view=%s frame=(%.0f,%.0f %.0fx%.0f) bounds=(%.0f,%.0f %.0fx%.0f) pos=(%.0f,%.0f) scale=%.1f draw=%.0fx%.0f grav=%s\n",
                      depth, NSStringFromClass([v class]).UTF8String,
                      v.frame.origin.x, v.frame.origin.y, v.frame.size.width, v.frame.size.height,
                      v.bounds.origin.x, v.bounds.origin.y, v.bounds.size.width, v.bounds.size.height,
                      ml.position.x, ml.position.y,
                      ml.contentsScale, ml.drawableSize.width, ml.drawableSize.height,
                      ml.contentsGravity ? ml.contentsGravity.UTF8String : "null");
        CGRect sb = [UIScreen mainScreen].bounds;
        if (sb.size.width < sb.size.height) sb = CGRectMake(0, 0, sb.size.height, sb.size.width);
        v.frame = sb;
        ml.frame = sb;
        ml.contentsGravity = kCAGravityResize;
    } else {
        ios_trace_log("  [VIEW d=%d] class=%s frame=(%.0f,%.0f %.0fx%.0f) bounds=(%.0f,%.0f %.0fx%.0f)\n",
                      depth, NSStringFromClass([v class]).UTF8String,
                      v.frame.origin.x, v.frame.origin.y, v.frame.size.width, v.frame.size.height,
                      v.bounds.origin.x, v.bounds.origin.y, v.bounds.size.width, v.bounds.size.height);
    }
    for (UIView *sub in v.subviews) {
        if (g_padCtrl && sub == g_padCtrl.overlay) continue;
        ios_dump_hierarchy(sub, depth + 1);
    }
}

static void ios_dump_ui_state(const char *tag) {
    ios_trace_log("=== EVENT: %s (screen.bounds=%.0fx%.0f nativeBounds=%.0fx%.0f nativeScale=%.1f) ===\n",
                  tag,
                  [UIScreen mainScreen].bounds.size.width, [UIScreen mainScreen].bounds.size.height,
                  [UIScreen mainScreen].nativeBounds.size.width, [UIScreen mainScreen].nativeBounds.size.height,
                  [UIScreen mainScreen].nativeScale);
    UIWindow *targetWin = g_sdlUIWindow;
    if (!targetWin) {
        for (UIScene *sc in [UIApplication sharedApplication].connectedScenes) {
            if ([sc isKindOfClass:[UIWindowScene class]]) {
                UIWindowScene *ws = (UIWindowScene *)sc;
                for (UIWindow *w in ws.windows) {
                    if (w.isKeyWindow) { targetWin = w; break; }
                }
                if (!targetWin && ws.windows.count > 0) targetWin = ws.windows.firstObject;
                if (targetWin) break;
            }
        }
    }
    if (targetWin) {
        ios_dump_hierarchy(targetWin, 0);
    }
    g_ios_trace_frames.store(15, std::memory_order_release);
}


static void ios_enforce_landscape_metal_view(void) {
    UIWindow *win = g_sdlUIWindow;
    if (!win) {
        for (UIScene *sc in [UIApplication sharedApplication].connectedScenes) {
            if ([sc isKindOfClass:[UIWindowScene class]]) {
                UIWindowScene *ws = (UIWindowScene *)sc;
                for (UIWindow *w in ws.windows) {
                    if (w.isKeyWindow) { win = w; break; }
                }
                if (!win && ws.windows.count > 0) win = ws.windows.firstObject;
                if (win) break;
            }
        }
    }
    if (!win) return;
    CGRect sb = [UIScreen mainScreen].bounds;
    if (sb.size.width < sb.size.height) sb = CGRectMake(0, 0, sb.size.height, sb.size.width);
    CGFloat sc = [UIScreen mainScreen].nativeScale;
    if (sc < 1.0) sc = 2.0;

    // Rekurzivno pronadji SDL_uikitmetalview i zakljucaj ga na landscape sb
    NSMutableArray<UIView *> *stack = [NSMutableArray arrayWithObject:win];
    while (stack.count > 0) {
        UIView *cur = stack.lastObject;
        [stack removeLastObject];
        if ([cur.layer isKindOfClass:[CAMetalLayer class]]) {
            CAMetalLayer *ml = (CAMetalLayer *)cur.layer;
            if (!CGRectEqualToRect(cur.frame, sb) || ml.drawableSize.width < ml.drawableSize.height) {
                cur.frame = sb;
                cur.bounds = CGRectMake(0, 0, sb.size.width, sb.size.height);
                ml.frame = cur.bounds;
                ml.position = CGPointMake(sb.size.width * 0.5, sb.size.height * 0.5);
                ml.contentsScale = sc;
                ml.drawableSize = CGSizeMake(sb.size.width * sc, sb.size.height * sc);
                ml.contentsGravity = kCAGravityResize;
            }
        }
        for (UIView *sub in cur.subviews) {
            [stack addObject:sub];
        }
    }
}

static void ios_register_lifecycle_observers(void) {
    if (g_ios_lifecycle_registered) return;
    g_ios_lifecycle_registered = true;
    [NSTimer scheduledTimerWithTimeInterval:0.2 repeats:YES block:^(NSTimer * _Nonnull timer) {
        if (!g_ios_in_background.load(std::memory_order_acquire)) {
            ios_enforce_landscape_metal_view();
        }
    }];
    NSNotificationCenter *nc = [NSNotificationCenter defaultCenter];
    [nc addObserverForName:UIApplicationWillResignActiveNotification object:nil queue:[NSOperationQueue mainQueue] usingBlock:^(NSNotification * _Nonnull note) {
        ios_dump_ui_state("WillResignActive");
        g_buttons.store(0);
        g_lt.store(0); g_rt.store(0);
        g_lx.store(0); g_ly.store(0); g_rx.store(0); g_ry.store(0);
    }];
    [nc addObserverForName:UIApplicationDidEnterBackgroundNotification object:nil queue:[NSOperationQueue mainQueue] usingBlock:^(NSNotification * _Nonnull note) {
        ios_dump_ui_state("DidEnterBackground");
        g_ios_in_background.store(true, std::memory_order_release);
    }];
    [nc addObserverForName:UIApplicationDidBecomeActiveNotification object:nil queue:[NSOperationQueue mainQueue] usingBlock:^(NSNotification * _Nonnull note) {
        g_ios_in_background.store(false, std::memory_order_release);
        ios_dump_ui_state("DidBecomeActive");
    }];
    [nc addObserverForName:UIApplicationUserDidTakeScreenshotNotification object:nil queue:[NSOperationQueue mainQueue] usingBlock:^(NSNotification * _Nonnull note) {
        ios_dump_ui_state("UserDidTakeScreenshot");
    }];
}

extern "C" bool ios_create_vulkan_surface(void *win_ptr, void *inst_ptr, void *surf_ptr) {
    __block bool ok = false;
    void (^blk)(void) = ^{
        SDL_Window *win = (SDL_Window *)win_ptr;
        ok = SDL_Vulkan_CreateSurface(win, (VkInstance)inst_ptr, nullptr, (VkSurfaceKHR *)surf_ptr);
        if (ok) {
            ios_register_lifecycle_observers();
            ios_vpad_attach_to_window(win);
        }
    };
    if ([NSThread isMainThread]) blk();
    else dispatch_sync(dispatch_get_main_queue(), blk);
    return ok;
}

#endif
