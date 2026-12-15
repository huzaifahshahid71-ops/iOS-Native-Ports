/*
 * ps3ios_touch.m -- on-screen DualShock controls for the iOS app.
 *
 * The controls feed an SDL3 virtual gamepad that reports itself as a
 * DualShock 4 (Sony's vendor/product id), so cellPad.c reads it exactly like a
 * real pad -- through the SDL2 shim, on the same port -- and the game keeps its
 * PlayStation button prompts. While a physical controller is connected the
 * virtual pad is detached (the real one becomes port 1) and the overlay
 * hides; it comes back when the last one goes. The game's rumble plays on the
 * phone's haptics.
 *
 * Default layout (landscape; sizes from the view's height, so it scales):
 *   L2 L1 (top left)        SELECT START (top centre)        R2 R1 (top right)
 *                           layout button (below them)
 *   D-pad (left, middle)                                     triangle/circle/cross/square
 *   left stick: floating, wherever the thumb lands in the     right stick: floating, anywhere
 *   lower left (its base is drawn at rest)                   free on the right half (camera)
 *   L3 beside the left stick, R3 beside the face buttons; L3+R3 opens the
 *   port's in-game menu, as on a controller.
 *
 * Layout editor (the slider button under SELECT/START): drag a control to
 * move it; tap one and the Size slider sizes just that one, tap empty space
 * and it sizes all of them; Opacity is for all. "Reset" puts back the
 * selected control (or everything), "Done" saves. The layout is kept in the
 * app's preferences (NSUserDefaults "PS3TouchLayout"): it survives updates,
 * not a delete of the app. The game keeps running while the editor is open
 * and gets no input from the overlay: pause it (START) first.
 *
 * PS3_IOS_TOUCH=0 turns the overlay off, =apple uses Apple's GCVirtualController
 * instead (ps3ios_shell.m); PS3_IOS_TOUCH_ALPHA=0.1..1 sets the opacity used
 * until one is saved in the editor (0.35).
 */
#import <UIKit/UIKit.h>
#import <GameController/GameController.h>
#define SDL_DISABLE_OLD_NAMES 1
#include <SDL3/SDL.h>
#define SDL_MAIN_HANDLED 1          /* the shell owns main(); only SDL_SetMainReady from here */
#include <SDL3/SDL_main.h>
#include <math.h>
#include <strings.h>
#include <stdio.h>
#include <stdlib.h>

/* ---- the virtual pad ------------------------------------------------------- */

static SDL_JoystickID s_vid;
static SDL_Joystick*  s_vjoy;
static Uint64         s_haptic_last;

/* The gamepad buttons the pad has. SDL numbers a virtual gamepad's joystick
 * buttons by packing this mask: the n-th set bit is joystick button n. Without
 * GUIDE (no PS button here) every button from START up sat one index lower
 * than its SDL_GamepadButton, and passing the enum as the index pressed the
 * next button along -- START was L3, L1 was R1, R1 was d-pad up, d-pad right
 * nothing (build 8). vpad_button maps through the mask instead. */
static const Uint32 kVpadButtons =
    (1u << SDL_GAMEPAD_BUTTON_SOUTH) | (1u << SDL_GAMEPAD_BUTTON_EAST) |
    (1u << SDL_GAMEPAD_BUTTON_WEST)  | (1u << SDL_GAMEPAD_BUTTON_NORTH) |
    (1u << SDL_GAMEPAD_BUTTON_BACK)  | (1u << SDL_GAMEPAD_BUTTON_START) |
    (1u << SDL_GAMEPAD_BUTTON_LEFT_STICK) | (1u << SDL_GAMEPAD_BUTTON_RIGHT_STICK) |
    (1u << SDL_GAMEPAD_BUTTON_LEFT_SHOULDER) | (1u << SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER) |
    (1u << SDL_GAMEPAD_BUTTON_DPAD_UP) | (1u << SDL_GAMEPAD_BUTTON_DPAD_DOWN) |
    (1u << SDL_GAMEPAD_BUTTON_DPAD_LEFT) | (1u << SDL_GAMEPAD_BUTTON_DPAD_RIGHT);

static int vpad_index(int b)          /* SDL_GamepadButton -> joystick button, -1 if absent */
{
    if (b < 0 || b >= 32 || !(kVpadButtons & (1u << b))) return -1;
    return __builtin_popcount(kVpadButtons & ((1u << b) - 1u));
}

static bool SDLCALL vpad_rumble(void* ud, Uint16 lo, Uint16 hi)
{
    (void)ud;
    const float k = (float)(lo > hi ? lo : hi) / 65535.0f;
    if (k < 0.08f) return true;
    const Uint64 now = SDL_GetTicks();
    if (now - s_haptic_last < 70) return true;           /* a tap every 70 ms at most */
    s_haptic_last = now;
    dispatch_async(dispatch_get_main_queue(), ^{
        static UIImpactFeedbackGenerator* g;
        if (!g) g = [[UIImpactFeedbackGenerator alloc] initWithStyle:UIImpactFeedbackStyleHeavy];
        [g impactOccurredWithIntensity:(CGFloat)fminf(1.0f, 0.3f + k)];
    });
    return true;
}

static void vpad_attach(void)
{
    if (s_vjoy) return;
    SDL_VirtualJoystickDesc d;
    SDL_INIT_INTERFACE(&d);
    d.type       = SDL_JOYSTICK_TYPE_GAMEPAD;
    d.vendor_id  = 0x054C;            /* Sony */
    d.product_id = 0x09CC;            /* DualShock 4 (v2): PlayStation glyphs */
    d.naxes      = SDL_GAMEPAD_AXIS_COUNT;
    d.nbuttons   = SDL_GAMEPAD_BUTTON_COUNT;
    d.axis_mask  = (1u << SDL_GAMEPAD_AXIS_COUNT) - 1u;
    d.button_mask = kVpadButtons;
    d.name   = "Touch controls";
    d.Rumble = vpad_rumble;
    s_vid = SDL_AttachVirtualJoystick(&d);
    if (!s_vid) { fprintf(stderr, "[ios] touch pad: %s\n", SDL_GetError()); return; }
    s_vjoy = SDL_OpenJoystick(s_vid);
    fprintf(stderr, "[ios] touch pad attached (instance %u)\n", (unsigned)s_vid);
}

static void vpad_detach(void)
{
    if (!s_vjoy) return;
    SDL_CloseJoystick(s_vjoy);
    SDL_DetachVirtualJoystick(s_vid);
    s_vjoy = NULL; s_vid = 0;
    fprintf(stderr, "[ios] touch pad detached\n");
}

static void vpad_button(int b, bool down)
{
    const int i = vpad_index(b);
    if (s_vjoy && i >= 0) SDL_SetJoystickVirtualButton(s_vjoy, i, down);
}
/* Sticks take -1..1. Triggers take 0..1 over the joystick axis's FULL range:
 * SDL maps -32768 to an unpressed trigger and 0 to half pressed (build 8 let
 * go of L2/R2 at 0, so both stayed half held). */
static bool vpad_is_trigger(int a) { return a == SDL_GAMEPAD_AXIS_LEFT_TRIGGER || a == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER; }
static void vpad_axis(int a, float v)
{
    if (!s_vjoy) return;
    if (vpad_is_trigger(a)) {
        v = fmaxf(0.0f, fminf(1.0f, v));
        SDL_SetJoystickVirtualAxis(s_vjoy, a, (Sint16)lrintf(-32768.0f + v * 65535.0f));
        return;
    }
    v = fmaxf(-1.0f, fminf(1.0f, v));
    SDL_SetJoystickVirtualAxis(s_vjoy, a, (Sint16)lrintf(v * 32767.0f));
}

/* Everything up and centred: the overlay is rebuilt or the editor opens while
 * fingers may be down, and their touches no longer map to a control. */
static void vpad_release_all(void)
{
    if (!s_vjoy) return;
    for (int b = 0; b < SDL_GAMEPAD_BUTTON_COUNT; b++) vpad_button(b, false);
    for (int a = 0; a < SDL_GAMEPAD_AXIS_COUNT; a++)   vpad_axis(a, 0.0f);
}

/* ---- the layout: groups of controls, each placed from a screen corner --------- */

enum { G_L2, G_L1, G_R2, G_R1, G_SELECT, G_START, G_FACE, G_R3, G_L3, G_DPAD, G_LSTICK, G_COUNT };

/* Where each group sits by default: anchored to the left / centre / right edge
 * (ax 0/1/2) and the top / bottom (ay 0/2), its centre (cx, cy) away from that
 * point in units of 1% of the view's height. A group's size scales that
 * distance too, so a bigger control grows away from its corner, not off the
 * screen. The editor adds an offset (same units) and a size per group. */
static const struct { const char* key; const char* name; int ax, ay; CGFloat cx, cy; } kGroup[G_COUNT] = {
    [G_L2]     = { "L2",     "L2",           0, 0,   9.5,   7.5 },
    [G_L1]     = { "L1",     "L1",           0, 0,   9.5,  18.5 },
    [G_R2]     = { "R2",     "R2",           2, 0,  -9.5,   7.5 },
    [G_R1]     = { "R1",     "R1",           2, 0,  -9.5,  18.5 },
    [G_SELECT] = { "SELECT", "SELECT",       1, 0, -13.0,   6.5 },
    [G_START]  = { "START",  "START",        1, 0,  13.0,   6.5 },
    [G_FACE]   = { "FACE",   "face buttons", 2, 2, -17.0, -33.0 },
    [G_R3]     = { "R3",     "R3",           2, 2, -39.5,  -8.0 },
    [G_L3]     = { "L3",     "L3",           0, 2,  35.0,  -8.0 },
    [G_DPAD]   = { "DPAD",   "d-pad",        0, 0,  13.0,  44.0 },
    [G_LSTICK] = { "LSTICK", "left stick",   0, 2,  20.0, -24.0 },
};

static NSString* const kLayoutKey = @"PS3TouchLayout";
static CGFloat s_opacity, s_size;                      /* all controls */
static CGFloat s_gdx[G_COUNT], s_gdy[G_COUNT], s_gsz[G_COUNT];   /* per group */

static CGFloat clampf_(CGFloat v, CGFloat lo, CGFloat hi) { return v < lo ? lo : v > hi ? hi : v; }

static void layout_reset(void)
{
    const char* a = getenv("PS3_IOS_TOUCH_ALPHA");
    s_opacity = a ? clampf_(atof(a), 0.1, 1.0) : 0.35;
    s_size = 1.0;
    for (int g = 0; g < G_COUNT; g++) { s_gdx[g] = s_gdy[g] = 0; s_gsz[g] = 1.0; }
}

static void layout_load(void)
{
    layout_reset();
    NSDictionary* d = [[NSUserDefaults standardUserDefaults] dictionaryForKey:kLayoutKey];
    if (!d) return;
    if ([d[@"opacity"] isKindOfClass:[NSNumber class]]) s_opacity = clampf_([d[@"opacity"] doubleValue], 0.1, 1.0);
    if ([d[@"size"] isKindOfClass:[NSNumber class]])    s_size = clampf_([d[@"size"] doubleValue], 0.5, 2.0);
    NSDictionary* gs = d[@"groups"];
    if ([gs isKindOfClass:[NSDictionary class]])
        for (int g = 0; g < G_COUNT; g++) {
            NSArray* v = gs[@(kGroup[g].key)];
            if (![v isKindOfClass:[NSArray class]] || v.count != 3) continue;
            if (![v[0] isKindOfClass:[NSNumber class]] || ![v[1] isKindOfClass:[NSNumber class]] ||
                ![v[2] isKindOfClass:[NSNumber class]]) continue;
            s_gdx[g] = clampf_([v[0] doubleValue], -300, 300);
            s_gdy[g] = clampf_([v[1] doubleValue], -150, 150);
            s_gsz[g] = clampf_([v[2] doubleValue], 0.5, 2.0);
        }
    fprintf(stderr, "[ios] touch layout loaded (size %.2f, opacity %.2f)\n", s_size, s_opacity);
}

static void layout_save(void)
{
    NSMutableDictionary* gs = [NSMutableDictionary dictionary];
    for (int g = 0; g < G_COUNT; g++)
        gs[@(kGroup[g].key)] = @[@(s_gdx[g]), @(s_gdy[g]), @(s_gsz[g])];
    [[NSUserDefaults standardUserDefaults] setObject:@{ @"opacity": @(s_opacity), @"size": @(s_size), @"groups": gs }
                                              forKey:kLayoutKey];
    fprintf(stderr, "[ios] touch layout saved (size %.2f, opacity %.2f)\n", s_size, s_opacity);
}

/* ---- display settings, from the toolkit (weak: the host test links without
 * the game's settings) ---------------------------------------------------- */
extern void  ps3_overlay_setting_get(const char* var, char* out, size_t n) __attribute__((weak_import));
extern int   ps3_overlay_setting_set(const char* var, const char* value) __attribute__((weak_import));
extern int   ps3_overlay_setting_forced(const char* var) __attribute__((weak_import));
extern float rsx_metal_res_scale(void) __attribute__((weak_import));
extern float rsx_metal_aspect(void) __attribute__((weak_import));
extern int   ps3_toggle_set_live(const char* name, const char* text) __attribute__((weak_import));
extern void  rsx_metal_gfx_set_upscale(int on) __attribute__((weak_import));
extern int   ps3_ftrace_start_now(double delay_s, double secs, const char* path) __attribute__((weak_import));

/* ---- the overlay ----------------------------------------------------------- */

typedef enum { C_BUTTON, C_DPAD, C_LSTICK, C_RSTICK } CtlKind;

@interface PS3Control : NSObject
@property CtlKind kind;
@property int button;             /* C_BUTTON: SDL_GamepadButton, or -1 / -2 for L2 / R2 */
@property int group;              /* G_*, -1 for the right stick (not placeable) */
@property CGRect frame;           /* hit area (buttons, d-pad) or rest base (sticks) */
@property (strong) CAShapeLayer* shape;
@property (strong) CATextLayer* label;
@property (strong) CAShapeLayer* knob;
@property CGPoint origin;         /* sticks: where the current touch began */
@property int dpad;               /* bit 0..3 = up, down, left, right */
@end
@implementation PS3Control
@end

@interface PS3TouchView : UIView <UIGestureRecognizerDelegate>
- (void)finishEditing;
@end

@implementation PS3TouchView {
    NSMutableArray<PS3Control*>* _ctl;
    NSMapTable<UITouch*, PS3Control*>* _owner;
    PS3Control *_ls, *_rs, *_dpad;
    CALayer* _canvas;                 /* the controls' layers, below the subviews */
    CGFloat _u, _W, _H, _xl, _xr;
    CGSize _laid;
    CGRect _gbox[G_COUNT];            /* each group's bounds, for the editor */
    /* the editor */
    UIButton* _gear;
    UIView* _panel;
    UILabel *_sizeLabel, *_opLabel;
    UISlider *_sizeSlider, *_opSlider;
    UIButton* _resetButton;
    UIButton* _traceButton;
    UISegmentedControl* _resSeg;      /* internal resolution for the next start */
    UISwitch* _fxSwitch;              /* MetalFX upscaling */
    UISwitch* _wideSwitch;            /* PS3_ASPECT: the screen's own shape, hor+ */
    UISegmentedControl* _rateSeg;     /* frame rate: generated 30 / real up to 30 / real steady 20 (live) */
    UILabel* _resNote;
    BOOL _editing;
    int _sel;                         /* selected group, -1 = all */
    UITouch* _dragTouch;
    CGPoint _drag0, _dragC0;
}

- (instancetype)initWithFrame:(CGRect)f
{
    if (!(self = [super initWithFrame:f])) return nil;
    self.multipleTouchEnabled = YES;
    self.backgroundColor = UIColor.clearColor;
    self.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
    _owner = [NSMapTable weakToStrongObjectsMapTable];
    _ctl = [NSMutableArray array];
    _sel = -1;
    layout_load();
    _canvas = [CALayer layer];
    [self.layer addSublayer:_canvas];
    [self makeGear];
    [self makePanel];
    return self;
}

/* ---- placement ---- */

- (CGFloat)scaleOf:(int)g { return s_size * s_gsz[g]; }

- (CGPoint)baseCenter:(int)g
{
    const CGFloat ax = kGroup[g].ax == 0 ? _xl : kGroup[g].ax == 1 ? _W / 2 : _xr;
    const CGFloat ay = kGroup[g].ay == 0 ? 0 : _H;
    const CGFloat k = _u * [self scaleOf:g];
    return CGPointMake(ax + kGroup[g].cx * k, ay + kGroup[g].cy * k);
}

- (CGPoint)center:(int)g
{
    const CGPoint b = [self baseCenter:g];
    return CGPointMake(b.x + s_gdx[g] * _u, b.y + s_gdy[g] * _u);
}

/* A rect of group g given in its own units, relative to its centre. */
- (CGRect)rect:(int)g x:(CGFloat)x y:(CGFloat)y w:(CGFloat)w h:(CGFloat)h
{
    const CGPoint c = [self center:g];
    const CGFloat k = _u * [self scaleOf:g];
    return CGRectMake(c.x + x * k, c.y + y * k, w * k, h * k);
}

/* ---- drawing ---- */

static CAShapeLayer* make_shape(UIBezierPath* p, CGFloat alpha)
{
    CAShapeLayer* s = [CAShapeLayer layer];
    s.path = p.CGPath;
    s.fillColor = [UIColor colorWithWhite:1 alpha:alpha * 0.35].CGColor;
    s.strokeColor = [UIColor colorWithWhite:1 alpha:fmin(1.0, alpha)].CGColor;
    s.lineWidth = 1.5;
    return s;
}

- (PS3Control*)addButton:(int)b text:(NSString*)t frame:(CGRect)r round:(BOOL)round group:(int)g
{
    PS3Control* c = [PS3Control new];
    c.kind = C_BUTTON; c.button = b; c.group = g; c.frame = r;
    UIBezierPath* p = round ? [UIBezierPath bezierPathWithOvalInRect:r]
                            : [UIBezierPath bezierPathWithRoundedRect:r cornerRadius:r.size.height * 0.35];
    c.shape = make_shape(p, s_opacity);
    [_canvas addSublayer:c.shape];
    CATextLayer* l = [CATextLayer layer];
    l.string = t;
    l.fontSize = r.size.height * (round ? 0.48 : 0.5);
    l.alignmentMode = kCAAlignmentCenter;
    l.foregroundColor = [UIColor colorWithWhite:1 alpha:fmin(1.0, s_opacity * 2.2)].CGColor;
    l.contentsScale = UIScreen.mainScreen.scale;
    l.frame = CGRectMake(r.origin.x, r.origin.y + (r.size.height - l.fontSize * 1.2) / 2, r.size.width, l.fontSize * 1.25);
    [_canvas addSublayer:l];
    c.label = l;
    [_ctl addObject:c];
    return c;
}

- (PS3Control*)addStick:(CtlKind)k frame:(CGRect)f showBase:(BOOL)show
{
    PS3Control* c = [PS3Control new];
    c.kind = k; c.button = -1; c.group = -1; c.frame = f;
    const CGFloat rad = f.size.width / 2;
    c.shape = make_shape([UIBezierPath bezierPathWithOvalInRect:f], s_opacity);
    c.knob = make_shape([UIBezierPath bezierPathWithOvalInRect:CGRectMake(-rad * 0.42, -rad * 0.42, rad * 0.84, rad * 0.84)],
                        s_opacity * 1.4);
    c.knob.position = CGPointMake(CGRectGetMidX(f), CGRectGetMidY(f));
    c.shape.hidden = !show; c.knob.hidden = !show;
    [_canvas addSublayer:c.shape];
    [_canvas addSublayer:c.knob];
    return c;
}

- (void)rebuild
{
    const CGSize sz = self.bounds.size;
    if (sz.width < 10) return;
    [CATransaction begin];
    [CATransaction setDisableActions:YES];
    for (CALayer* l in [_canvas.sublayers copy]) [l removeFromSuperlayer];
    _canvas.frame = self.bounds;
    [_ctl removeAllObjects];
    [_owner removeAllObjects];
    vpad_release_all();

    _W = sz.width; _H = sz.height; _u = _H / 100.0;
    const UIEdgeInsets in = self.safeAreaInsets;
    _xl = fmax(in.left, 2 * _u); _xr = _W - fmax(in.right, 2 * _u);
    const CGFloat u = _u;

    if (_editing) {                   /* dim the game so the outlines read */
        CALayer* dim = [CALayer layer];
        dim.frame = self.bounds;
        dim.backgroundColor = [UIColor colorWithWhite:0 alpha:0.35].CGColor;
        [_canvas addSublayer:dim];
    }

    /* shoulders, select / start */
    [self addButton:-1 text:@"L2" frame:[self rect:G_L2 x:-9.5 y:-4.5 w:19 h:9] round:NO group:G_L2];
    [self addButton:SDL_GAMEPAD_BUTTON_LEFT_SHOULDER text:@"L1" frame:[self rect:G_L1 x:-9.5 y:-4.5 w:19 h:9] round:NO group:G_L1];
    [self addButton:-2 text:@"R2" frame:[self rect:G_R2 x:-9.5 y:-4.5 w:19 h:9] round:NO group:G_R2];
    [self addButton:SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER text:@"R1" frame:[self rect:G_R1 x:-9.5 y:-4.5 w:19 h:9] round:NO group:G_R1];
    [self addButton:SDL_GAMEPAD_BUTTON_BACK text:@"SELECT" frame:[self rect:G_SELECT x:-10 y:-3.5 w:20 h:7] round:NO group:G_SELECT];
    [self addButton:SDL_GAMEPAD_BUTTON_START text:@"START" frame:[self rect:G_START x:-10 y:-3.5 w:20 h:7] round:NO group:G_START];
    /* face buttons: radius 7.5, 12.5 from the cluster's centre */
    struct { int b; NSString* t; CGFloat dx, dy; } face[] = {
        { SDL_GAMEPAD_BUTTON_NORTH, @"△", 0, -1 }, { SDL_GAMEPAD_BUTTON_EAST, @"○", 1, 0 },
        { SDL_GAMEPAD_BUTTON_SOUTH, @"✕", 0, 1 },  { SDL_GAMEPAD_BUTTON_WEST, @"□", -1, 0 } };
    for (int i = 0; i < 4; i++)
        [self addButton:face[i].b text:face[i].t
                  frame:[self rect:G_FACE x:face[i].dx * 12.5 - 7.5 y:face[i].dy * 12.5 - 7.5 w:15 h:15]
                  round:YES group:G_FACE];
    /* stick clicks */
    [self addButton:SDL_GAMEPAD_BUTTON_RIGHT_STICK text:@"R3" frame:[self rect:G_R3 x:-5 y:-5 w:10 h:10] round:YES group:G_R3];
    [self addButton:SDL_GAMEPAD_BUTTON_LEFT_STICK text:@"L3" frame:[self rect:G_L3 x:-5 y:-5 w:10 h:10] round:YES group:G_L3];
    /* d-pad */
    const CGRect dpf = [self rect:G_DPAD x:-11 y:-11 w:22 h:22];
    const CGPoint dc = CGPointMake(CGRectGetMidX(dpf), CGRectGetMidY(dpf));
    const CGFloat dr = dpf.size.width / 2, a = dr * 0.36;
    _dpad = [PS3Control new];
    _dpad.kind = C_DPAD; _dpad.button = -1; _dpad.group = G_DPAD; _dpad.frame = dpf;
    UIBezierPath* cross = [UIBezierPath bezierPath];
    [cross appendPath:[UIBezierPath bezierPathWithRoundedRect:CGRectMake(dc.x - a, dc.y - dr, a * 2, dr * 2) cornerRadius:a * 0.5]];
    [cross appendPath:[UIBezierPath bezierPathWithRoundedRect:CGRectMake(dc.x - dr, dc.y - a, dr * 2, a * 2) cornerRadius:a * 0.5]];
    _dpad.shape = make_shape(cross, s_opacity);
    _dpad.shape.fillRule = kCAFillRuleNonZero;
    [_canvas addSublayer:_dpad.shape];
    [_ctl addObject:_dpad];
    /* sticks: the left one's base is drawn at rest; both float to the thumb */
    _ls = [self addStick:C_LSTICK frame:[self rect:G_LSTICK x:-13 y:-13 w:26 h:26] showBase:YES];
    _ls.group = G_LSTICK;
    const CGFloat rr = 13 * u * s_size;
    _rs = [self addStick:C_RSTICK frame:CGRectMake(_W * 0.66 - rr, _H - 24 * u - rr, rr * 2, rr * 2) showBase:NO];

    for (int g = 0; g < G_COUNT; g++) _gbox[g] = CGRectNull;
    for (PS3Control* c in _ctl) _gbox[c.group] = CGRectUnion(_gbox[c.group], c.frame);
    _gbox[G_LSTICK] = _ls.frame;
    if (_editing)
        for (int g = 0; g < G_COUNT; g++) {
            const BOOL sel = g == _sel;
            UIColor* accent = [UIColor colorWithRed:1 green:0.8 blue:0.2 alpha:1];
            CAShapeLayer* o = [CAShapeLayer layer];
            o.path = [UIBezierPath bezierPathWithRoundedRect:CGRectInset(_gbox[g], -u, -u) cornerRadius:u * 1.5].CGPath;
            o.fillColor = (sel ? [accent colorWithAlphaComponent:0.18] : UIColor.clearColor).CGColor;
            o.strokeColor = (sel ? accent : [UIColor colorWithWhite:1 alpha:0.75]).CGColor;
            o.lineWidth = sel ? 2.5 : 1.5;
            if (!sel) o.lineDashPattern = @[@6, @4];
            [_canvas addSublayer:o];
        }
    [CATransaction commit];

    /* the editor's button, under SELECT / START at their default place */
    const CGFloat gd = fmax(30, 8 * u);
    _gear.frame = CGRectMake(_W / 2 - gd / 2, (10 * s_size + 2) * u, gd, gd);
    _gear.layer.cornerRadius = gd / 2;
    _gear.alpha = fmax(0.3, s_opacity);
    _gear.hidden = _editing;
    if (!_panel.hidden && !CGRectContainsRect(self.bounds, _panel.frame))
        _panel.center = CGPointMake(_W / 2, _H / 2);
    [self updatePanelLabels];
}

- (void)layoutSubviews
{
    [super layoutSubviews];
    const CGSize sz = self.bounds.size;
    if (CGSizeEqualToSize(sz, _laid) || sz.width < 10) return;
    _laid = sz;
    [self rebuild];
}

- (void)safeAreaInsetsDidChange
{
    [super safeAreaInsetsDidChange];
    _laid = CGSizeZero;               /* the side controls follow the notch */
    [self setNeedsLayout];
}

/* ---- the editor ---- */

- (void)makeGear
{
    _gear = [UIButton buttonWithType:UIButtonTypeCustom];
    UIImageSymbolConfiguration* cfg = [UIImageSymbolConfiguration configurationWithPointSize:14
                                                                                     weight:UIImageSymbolWeightSemibold];
    UIImage* img = [[UIImage systemImageNamed:@"slider.horizontal.3" withConfiguration:cfg]
                    imageWithRenderingMode:UIImageRenderingModeAlwaysTemplate];
    [_gear setImage:img forState:UIControlStateNormal];
    _gear.tintColor = UIColor.whiteColor;
    _gear.backgroundColor = [UIColor colorWithWhite:1 alpha:0.12];
    _gear.layer.borderColor = UIColor.whiteColor.CGColor;
    _gear.layer.borderWidth = 1.5;
    _gear.accessibilityLabel = @"Edit touch controls";
    [_gear addTarget:self action:@selector(beginLayoutEditing) forControlEvents:UIControlEventTouchUpInside];
    [self addSubview:_gear];
}

- (UILabel*)panelLabel:(CGRect)r size:(CGFloat)pt bold:(BOOL)bold
{
    UILabel* l = [[UILabel alloc] initWithFrame:r];
    l.font = bold ? [UIFont boldSystemFontOfSize:pt] : [UIFont systemFontOfSize:pt];
    l.textColor = UIColor.whiteColor;
    l.adjustsFontSizeToFitWidth = YES;
    l.minimumScaleFactor = 0.7;
    [_panel addSubview:l];
    return l;
}

- (UIButton*)panelButton:(NSString*)title frame:(CGRect)r action:(SEL)sel strong:(BOOL)strong
{
    UIButton* b = [UIButton buttonWithType:UIButtonTypeSystem];
    b.frame = r;
    [b setTitle:title forState:UIControlStateNormal];
    b.titleLabel.font = [UIFont systemFontOfSize:15 weight:strong ? UIFontWeightSemibold : UIFontWeightRegular];
    b.tintColor = strong ? UIColor.blackColor : UIColor.whiteColor;
    b.backgroundColor = strong ? [UIColor colorWithRed:1 green:0.8 blue:0.2 alpha:1] : [UIColor colorWithWhite:1 alpha:0.15];
    b.layer.cornerRadius = 9;
    [b addTarget:self action:sel forControlEvents:UIControlEventTouchUpInside];
    [_panel addSubview:b];
    return b;
}

- (void)makePanel
{
    const CGFloat w = 340, h = 462;
    _panel = [[UIView alloc] initWithFrame:CGRectMake(0, 0, w, h)];
    _panel.backgroundColor = [UIColor colorWithWhite:0.08 alpha:0.88];
    _panel.layer.cornerRadius = 14;
    _panel.layer.borderColor = [UIColor colorWithWhite:1 alpha:0.25].CGColor;
    _panel.layer.borderWidth = 1;
    _panel.hidden = YES;
    [self panelLabel:CGRectMake(14, 10, w - 28, 20) size:15 bold:YES].text = @"Controls & display";
    UILabel* hint = [self panelLabel:CGRectMake(14, 32, w - 28, 44) size:11 bold:NO];
    hint.numberOfLines = 3;
    hint.adjustsFontSizeToFitWidth = NO;
    hint.textColor = [UIColor colorWithWhite:1 alpha:0.7];
    hint.text = @"Drag a control to move it. Tap a control to resize just that one, or empty space "
                @"to resize them all. Drag this panel to move it out of the way.";
    _sizeLabel = [self panelLabel:CGRectMake(14, 80, 140, 30) size:13 bold:NO];
    _sizeSlider = [[UISlider alloc] initWithFrame:CGRectMake(160, 80, w - 174, 30)];
    _sizeSlider.minimumValue = 0.5; _sizeSlider.maximumValue = 2.0;
    [_sizeSlider addTarget:self action:@selector(sizeChanged:) forControlEvents:UIControlEventValueChanged];
    [_panel addSubview:_sizeSlider];
    _opLabel = [self panelLabel:CGRectMake(14, 116, 140, 30) size:13 bold:NO];
    _opSlider = [[UISlider alloc] initWithFrame:CGRectMake(160, 116, w - 174, 30)];
    _opSlider.minimumValue = 0.1; _opSlider.maximumValue = 1.0;
    [_opSlider addTarget:self action:@selector(opacityChanged:) forControlEvents:UIControlEventValueChanged];
    [_panel addSubview:_opSlider];
    /* Display: the internal resolution and the upscaler, saved in the in-game
     * menu's settings file (the same setting as its Internal resolution). */
    UIView* rule = [[UIView alloc] initWithFrame:CGRectMake(14, 154, w - 28, 1)];
    rule.backgroundColor = [UIColor colorWithWhite:1 alpha:0.2];
    [_panel addSubview:rule];
    [self panelLabel:CGRectMake(14, 162, w - 28, 20) size:13 bold:YES].text = @"Resolution";
    _resSeg = [[UISegmentedControl alloc] initWithItems:@[@"50%", @"63%", @"75%", @"88%", @"100%"]];
    _resSeg.frame = CGRectMake(14, 186, w - 28, 30);
    _resSeg.selectedSegmentTintColor = [UIColor colorWithRed:1 green:0.8 blue:0.2 alpha:1];
    [_resSeg setTitleTextAttributes:@{ NSForegroundColorAttributeName: UIColor.whiteColor } forState:UIControlStateNormal];
    [_resSeg setTitleTextAttributes:@{ NSForegroundColorAttributeName: UIColor.blackColor } forState:UIControlStateSelected];
    [_resSeg addTarget:self action:@selector(resolutionChanged:) forControlEvents:UIControlEventValueChanged];
    [_panel addSubview:_resSeg];
    [self panelLabel:CGRectMake(14, 222, 220, 30) size:13 bold:NO].text = @"Sharp upscaling (MetalFX)";
    _fxSwitch = [[UISwitch alloc] init];
    _fxSwitch.frame = CGRectMake(w - 14 - _fxSwitch.frame.size.width, 222, _fxSwitch.frame.size.width, _fxSwitch.frame.size.height);
    _fxSwitch.onTintColor = [UIColor colorWithRed:1 green:0.8 blue:0.2 alpha:1];
    [_fxSwitch addTarget:self action:@selector(upscalingChanged:) forControlEvents:UIControlEventValueChanged];
    [_panel addSubview:_fxSwitch];
    /* PS3_ASPECT at the screen's shape: the game's cameras see wider (hor+,
     * game_patches.cpp), the HUD stays 16:9 in the middle, no black bars. */
    [self panelLabel:CGRectMake(14, 256, 240, 30) size:13 bold:NO].text = @"Fill the screen (wider view)";
    _wideSwitch = [[UISwitch alloc] init];
    _wideSwitch.frame = CGRectMake(w - 14 - _wideSwitch.frame.size.width, 256, _wideSwitch.frame.size.width, _wideSwitch.frame.size.height);
    _wideSwitch.onTintColor = [UIColor colorWithRed:1 green:0.8 blue:0.2 alpha:1];
    [_wideSwitch addTarget:self action:@selector(wideChanged:) forControlEvents:UIControlEventValueChanged];
    [_panel addSubview:_wideSwitch];
    /* Frame rate, live and kept for the next start (NSUserDefaults
     * PS3FrameRate: 1 or 2, read by the shell before the program starts):
     *   Up to 30   real frames, as many as the phone makes, at most 30
     *   Steady 20  real frames, exactly 20 (PS3_FPS_LOCK=20): even, and holds
     *              when the phone is warm
     * Frame generation is not offered (build 18: it flickered on effects and
     * edges at the phone's 15 a second; PS3_FRAMEGEN=1 in env.txt still runs it). */
    [self panelLabel:CGRectMake(14, 290, w - 28, 20) size:13 bold:YES].text = @"Frame rate";
    _rateSeg = [[UISegmentedControl alloc] initWithItems:@[@"Up to 30", @"Steady 20"]];
    _rateSeg.frame = CGRectMake(14, 314, w - 28, 30);
    _rateSeg.selectedSegmentTintColor = [UIColor colorWithRed:1 green:0.8 blue:0.2 alpha:1];
    [_rateSeg setTitleTextAttributes:@{ NSForegroundColorAttributeName: UIColor.whiteColor } forState:UIControlStateNormal];
    [_rateSeg setTitleTextAttributes:@{ NSForegroundColorAttributeName: UIColor.blackColor } forState:UIControlStateSelected];
    [_rateSeg addTarget:self action:@selector(rateChanged:) forControlEvents:UIControlEventValueChanged];
    [_panel addSubview:_rateSeg];
    _resNote = [self panelLabel:CGRectMake(14, 350, w - 28, 26) size:11 bold:NO];
    _resNote.numberOfLines = 2;
    _resNote.adjustsFontSizeToFitWidth = NO;
    _resNote.textColor = [UIColor colorWithWhite:1 alpha:0.7];
    /* A 20 s performance trace (ps3_ftrace.h), for a slow scene: the panel
     * closes, recording starts 3 s later, the fps counter shows REC. */
    _traceButton = [self panelButton:@"Record a performance trace (20 s)" frame:CGRectMake(14, 380, w - 28, 32)
                              action:@selector(traceTapped) strong:NO];
    _traceButton.enabled = ps3_ftrace_start_now != NULL;
    const CGFloat bw = (w - 40) / 2;
    _resetButton = [self panelButton:@"Reset all" frame:CGRectMake(14, 420, bw, 32) action:@selector(resetTapped) strong:NO];
    [self panelButton:@"Done" frame:CGRectMake(26 + bw, 420, bw, 32) action:@selector(finishEditing) strong:YES];
    UIPanGestureRecognizer* pan = [[UIPanGestureRecognizer alloc] initWithTarget:self action:@selector(panelPan:)];
    pan.delegate = self;
    [_panel addGestureRecognizer:pan];
    [self addSubview:_panel];
}

/* The panel's drag does not start on its sliders and buttons. */
- (BOOL)gestureRecognizer:(UIGestureRecognizer*)g shouldReceiveTouch:(UITouch*)t
{
    (void)g;
    return ![t.view isKindOfClass:[UIControl class]];
}

- (void)panelPan:(UIPanGestureRecognizer*)g
{
    const CGPoint d = [g translationInView:self];
    const CGSize ps = _panel.bounds.size;
    _panel.center = CGPointMake(clampf_(_panel.center.x + d.x, ps.width / 2, _W - ps.width / 2),
                                clampf_(_panel.center.y + d.y, ps.height / 2, _H - ps.height / 2));
    [g setTranslation:CGPointZero inView:self];
}

- (void)syncSliders
{
    _sizeSlider.value = (float)(_sel >= 0 ? s_gsz[_sel] : s_size);
    _opSlider.value = (float)s_opacity;
    [self updatePanelLabels];
}

/* ---- display settings (ps3_overlay.mm; weak: the host test has no game) ---- */

static const char* const kResValue[5] = { "0.5", "0.625", "0.75", "0.875", "1" };

static void res_px_of(double k, int* w, int* h) { *w = (int)floor(1280.0 * k + 0.5); *h = (int)floor(720.0 * k + 0.5); }

/* PS3_ASPECT's value as a ratio ("16:9", "2868:1320", "2.17"); 16:9 when unset. */
static double aspect_of(NSString* v)
{
    unsigned a = 0, b = 0;
    if (sscanf(v.UTF8String, "%u:%u", &a, &b) == 2 && a && b) return (double)a / (double)b;
    const double r = atof(v.UTF8String);
    return r > 0.5 ? r : 16.0 / 9.0;
}
static NSString* PS3_wide_setting(void)
{
    char v[48] = "";
    if (ps3_overlay_setting_get) ps3_overlay_setting_get("PS3_ASPECT", v, sizeof v);
    return @(v);
}
/* The screen's shape in landscape, as w:h in pixels (2868:1320 on a 16 Pro Max). */
static NSString* screen_aspect(void)
{
    const CGSize n = UIScreen.mainScreen.nativeBounds.size;
    const unsigned lw = (unsigned)lround(MAX(n.width, n.height)), lh = (unsigned)lround(MIN(n.width, n.height));
    return [NSString stringWithFormat:@"%u:%u", lw, lh];
}

- (void)syncDisplay
{
    char v[48] = "";
    if (ps3_overlay_setting_get) ps3_overlay_setting_get("PS3_RES_SCALE", v, sizeof v);
    const double want = v[0] ? atof(v) : 1.0;
    NSInteger idx = UISegmentedControlNoSegment;
    for (int i = 0; i < 5; i++) if (fabs(atof(kResValue[i]) - want) < 0.01) idx = i;
    _resSeg.selectedSegmentIndex = idx;
    char u[48] = "";
    if (ps3_overlay_setting_get) ps3_overlay_setting_get("PS3_UPSCALE", u, sizeof u);
    _fxSwitch.on = !strcasecmp(u, "metalfx");
    _wideSwitch.on = aspect_of(PS3_wide_setting()) > 16.0 / 9.0 + 0.01;
    const BOOL can = ps3_overlay_setting_set != NULL;
    _resSeg.enabled = can; _fxSwitch.enabled = can; _wideSwitch.enabled = can;
    { const char* f = getenv("PS3_FRAMEGEN"); const char* l = getenv("PS3_FPS_LOCK");
      _rateSeg.selectedSegmentIndex = (f && atoi(f) != 0) ? UISegmentedControlNoSegment : (l && atoi(l) == 20) ? 1 : 0;
      _rateSeg.enabled = ps3_toggle_set_live != NULL; }
    [_traceButton setTitle:@"Record a performance trace (20 s)" forState:UIControlStateNormal];
    [self updateDisplayNote];
}

- (void)updateDisplayNote
{
    char v[48] = "";
    if (ps3_overlay_setting_get) ps3_overlay_setting_get("PS3_RES_SCALE", v, sizeof v);
    const double next = v[0] ? atof(v) : 1.0;
    const double now = rsx_metal_res_scale ? rsx_metal_res_scale() : -1.0;
    int nw, nh, cw, ch;
    res_px_of(next, &nw, &nh);
    NSString* t;
    if (ps3_overlay_setting_forced && ps3_overlay_setting_forced("PS3_RES_SCALE"))
        t = @"PS3_RES_SCALE is set in env.txt, which wins: remove that line to use this.";
    else if (now > 0 && fabs(now - next) > 0.01) {
        res_px_of(now, &cw, &ch);
        t = [NSString stringWithFormat:@"Now %dx%d. %dx%d from the next start: close the app in the app switcher and open it again.",
             cw, ch, nw, nh];
    } else if (rsx_metal_aspect && rsx_metal_aspect() > 0 &&
               fabs((double)rsx_metal_aspect() - aspect_of(PS3_wide_setting()) / (16.0 / 9.0)) > 0.01)
        t = @"The screen shape changes at the next start: close the app in the app switcher and open it again.";
    else
        t = [NSString stringWithFormat:@"%dx%d, scaled to the screen. Lower is faster and softer. A change applies at the next start.",
             nw, nh];
    _resNote.text = t;
}

- (void)resolutionChanged:(UISegmentedControl*)c
{
    if (c.selectedSegmentIndex < 0 || c.selectedSegmentIndex >= 5 || !ps3_overlay_setting_set) return;
    const int ok = ps3_overlay_setting_set("PS3_RES_SCALE", kResValue[c.selectedSegmentIndex]);
    fprintf(stderr, "[ios] resolution %s for the next start%s\n", kResValue[c.selectedSegmentIndex],
            ok ? "" : " (NOT saved: no settings file)");
    [self updateDisplayNote];
}

- (void)rateChanged:(UISegmentedControl*)c
{
    const NSInteger i = c.selectedSegmentIndex + 1;   /* 1 up to 30, 2 steady 20 (PS3FrameRate) */
    if (!ps3_toggle_set_live || i < 1 || i > 2) return;
    const char* fg = "0";
    const char* lock = i == 2 ? "20" : "30";
    ps3_toggle_set_live("PS3_FPS_LOCK", lock);
    ps3_toggle_set_live("PS3_FRAMEGEN", fg);
    setenv("PS3_FRAMEGEN", fg, 1); setenv("PS3_FPS_LOCK", lock, 1);   /* what the panel shows next time */
    [[NSUserDefaults standardUserDefaults] setInteger:i forKey:@"PS3FrameRate"];
    fprintf(stderr, "[ios] frame rate: %s (live, kept for the next start)\n",
            i == 1 ? "real frames up to 30" : "real frames, steady 20");
}

- (void)wideChanged:(UISwitch*)sw
{
    if (!ps3_overlay_setting_set) return;
    NSString* v = sw.on ? screen_aspect() : @"16:9";
    const int ok = ps3_overlay_setting_set("PS3_ASPECT", v.UTF8String);
    fprintf(stderr, "[ios] screen shape %s for the next start%s\n", v.UTF8String, ok ? "" : " (NOT saved: no settings file)");
    [self updateDisplayNote];
}

- (void)traceTapped
{
    if (!ps3_ftrace_start_now) return;
    NSString* docs = NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES).firstObject;
    NSDateFormatter* f = [NSDateFormatter new];
    f.dateFormat = @"yyyyMMdd-HHmmss";
    NSString* path = [NSString stringWithFormat:@"%@/infamous2/trace-%@.txt", docs, [f stringFromDate:[NSDate date]]];
    const int rc = ps3_ftrace_start_now(3.0, 20.0, path.fileSystemRepresentation);
    fprintf(stderr, "[ios] performance trace %s: %s\n", rc == 0 ? "armed" : rc == -1 ? "busy" : "no memory",
            path.fileSystemRepresentation);
    if (rc == 0) [self finishEditing];          /* back to the game: it is the game that is traced */
    else [_traceButton setTitle:(rc == -1 ? @"A trace is already recording" : @"Not enough memory for a trace")
                       forState:UIControlStateNormal];
}

- (void)upscalingChanged:(UISwitch*)sw
{
    if (!ps3_overlay_setting_set) return;
    /* Live as far as it goes: the present uses MetalFX at once when the
     * drawable is already the screen's size; the drawable follows at the
     * next start. */
    if (rsx_metal_gfx_set_upscale) rsx_metal_gfx_set_upscale(sw.on);
    ps3_overlay_setting_set("PS3_UPSCALE", sw.on ? "metalfx" : "off");
    fprintf(stderr, "[ios] MetalFX upscaling %s\n", sw.on ? "on" : "off");
}

- (void)updatePanelLabels
{
    if (!_editing) return;
    const CGFloat v = _sel >= 0 ? s_gsz[_sel] : s_size;
    _sizeLabel.text = [NSString stringWithFormat:@"Size, %s: %d%%", _sel >= 0 ? kGroup[_sel].name : "all", (int)lround(v * 100)];
    _opLabel.text = [NSString stringWithFormat:@"Opacity: %d%%", (int)lround(s_opacity * 100)];
    [_resetButton setTitle:(_sel >= 0 ? @"Reset this one" : @"Reset all") forState:UIControlStateNormal];
}

- (void)sizeChanged:(UISlider*)s
{
    const CGFloat v = round(s.value * 20) / 20;          /* 5% steps */
    if (_sel >= 0) s_gsz[_sel] = v; else s_size = v;
    [self rebuild];
}

- (void)opacityChanged:(UISlider*)s
{
    s_opacity = round(s.value * 20) / 20;
    [self rebuild];
}

- (void)resetTapped
{
    if (_sel >= 0) { s_gdx[_sel] = s_gdy[_sel] = 0; s_gsz[_sel] = 1.0; }
    else layout_reset();
    [self syncSliders];
    [self rebuild];
}

- (void)beginLayoutEditing
{
    if (_editing) return;
    _editing = YES; _sel = -1; _dragTouch = nil;
    _panel.center = CGPointMake(_W / 2, _H / 2);
    _panel.hidden = NO;
    [self bringSubviewToFront:_panel];
    [self syncSliders];
    [self syncDisplay];
    [self rebuild];                   /* lets go of every input, draws the outlines */
    fprintf(stderr, "[ios] touch layout editor open\n");
}

- (void)finishEditing
{
    if (!_editing) return;
    _editing = NO; _sel = -1; _dragTouch = nil;
    _panel.hidden = YES;
    layout_save();
    [self rebuild];
}

- (int)groupAt:(CGPoint)p
{
    int best = -1;
    CGFloat area = INFINITY;
    for (int g = 0; g < G_COUNT; g++) {
        if (CGRectIsNull(_gbox[g])) continue;
        const CGRect r = CGRectInset(_gbox[g], -_u * 1.5, -_u * 1.5);
        if (!CGRectContainsPoint(r, p)) continue;
        const CGFloat a = r.size.width * r.size.height;   /* overlapping: the smaller one */
        if (a < area) { area = a; best = g; }
    }
    return best;
}

- (void)editBegan:(UITouch*)t at:(CGPoint)p
{
    if (_dragTouch) return;
    _sel = [self groupAt:p];
    if (_sel >= 0) { _dragTouch = t; _drag0 = p; _dragC0 = [self center:_sel]; }
    [self syncSliders];
    [self rebuild];
}

- (void)editMoved:(UITouch*)t at:(CGPoint)p
{
    if (t != _dragTouch || _sel < 0) return;
    const CGFloat m = 3 * _u;         /* the centre stays on the screen */
    const CGPoint c = CGPointMake(clampf_(_dragC0.x + p.x - _drag0.x, m, _W - m),
                                  clampf_(_dragC0.y + p.y - _drag0.y, m, _H - m));
    const CGPoint b = [self baseCenter:_sel];
    s_gdx[_sel] = (c.x - b.x) / _u;
    s_gdy[_sel] = (c.y - b.y) / _u;
    [self rebuild];
}

/* ---- play ---- */

- (PS3Control*)controlAt:(CGPoint)p
{
    const CGFloat pad = _u * 1.5;
    for (PS3Control* c in _ctl)
        if (CGRectContainsPoint(CGRectInset(c.frame, -pad, -pad), p)) return c;
    if (CGRectContainsPoint(CGRectInset(_ls.frame, -pad, -pad), p)) return _ls;
    const CGSize sz = self.bounds.size;
    if (p.x < sz.width * 0.45 && p.y > sz.height * 0.45) return _ls;
    if (p.x > sz.width * 0.45 && p.y > sz.height * 0.25) return _rs;
    return nil;
}

/* Held: a bright fill, visible even with the overlay nearly transparent. */
static void set_pressed(PS3Control* c, BOOL on)
{
    [CATransaction begin];
    [CATransaction setDisableActions:YES];
    c.shape.fillColor = [UIColor colorWithWhite:1 alpha:on ? fmax(s_opacity, 0.3) * 0.9 : s_opacity * 0.35].CGColor;
    [CATransaction commit];
}

- (void)pressButton:(PS3Control*)c down:(BOOL)down
{
    if (c.button == -1)      vpad_axis(SDL_GAMEPAD_AXIS_LEFT_TRIGGER, down ? 1.0f : 0.0f);
    else if (c.button == -2) vpad_axis(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, down ? 1.0f : 0.0f);
    else                     vpad_button(c.button, down);
    set_pressed(c, down);
}

- (void)dpadAt:(CGPoint)p down:(BOOL)down
{
    int bits = 0;
    if (down) {
        const CGFloat dx = p.x - CGRectGetMidX(_dpad.frame), dy = p.y - CGRectGetMidY(_dpad.frame);
        const CGFloat dead = _dpad.frame.size.width * 0.12;
        if (fabs(dx) > dead || fabs(dy) > dead) {
            const double ang = atan2(dy, dx);            /* 8 sectors: diagonals press two */
            const int s = (int)lround(ang / (M_PI / 4)) & 7;
            static const int map[8] = { 8, 8 | 2, 2, 2 | 4, 4, 4 | 1, 1, 1 | 8 };
            bits = map[s];
        }
    }
    const int was = _dpad.dpad;
    _dpad.dpad = bits;
    static const int btn[4] = { SDL_GAMEPAD_BUTTON_DPAD_UP, SDL_GAMEPAD_BUTTON_DPAD_DOWN,
                                SDL_GAMEPAD_BUTTON_DPAD_LEFT, SDL_GAMEPAD_BUTTON_DPAD_RIGHT };
    for (int i = 0; i < 4; i++)
        if (((was ^ bits) >> i) & 1) vpad_button(btn[i], (bits >> i) & 1);
    set_pressed(_dpad, bits != 0);
}

- (void)stick:(PS3Control*)c at:(CGPoint)p phase:(int)phase   /* 0 begin, 1 move, 2 end */
{
    const BOOL left = c.kind == C_LSTICK;
    const CGFloat rad = c.frame.size.width / 2;
    const CGPoint rest = CGPointMake(CGRectGetMidX(c.frame), CGRectGetMidY(c.frame));
    if (phase == 0) c.origin = p;
    CGFloat dx = 0, dy = 0;
    if (phase != 2) { dx = (p.x - c.origin.x) / rad; dy = (p.y - c.origin.y) / rad; }
    const CGFloat len = hypot(dx, dy);
    if (len > 1) { dx /= len; dy /= len; }
    vpad_axis(left ? SDL_GAMEPAD_AXIS_LEFTX : SDL_GAMEPAD_AXIS_RIGHTX, (float)dx);
    vpad_axis(left ? SDL_GAMEPAD_AXIS_LEFTY : SDL_GAMEPAD_AXIS_RIGHTY, (float)dy);
    [CATransaction begin];
    [CATransaction setDisableActions:YES];
    const CGPoint base = phase == 2 ? rest : c.origin;
    c.shape.position = CGPointMake(base.x - rest.x, base.y - rest.y);
    c.knob.position = CGPointMake(base.x + dx * rad, base.y + dy * rad);
    c.shape.hidden = c.knob.hidden = (!left && phase == 2);
    [CATransaction commit];
}

- (void)touchesBegan:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)e
{
    for (UITouch* t in touches) {
        if (t.view != self) continue;     /* the editor's panel and button */
        const CGPoint p = [t locationInView:self];
        if (_editing) { [self editBegan:t at:p]; continue; }
        PS3Control* c = [self controlAt:p];
        if (!c) continue;
        BOOL busy = NO;   /* one touch per stick / d-pad */
        for (UITouch* o in _owner) if ([_owner objectForKey:o] == c && c.kind != C_BUTTON) busy = YES;
        if (busy) continue;
        [_owner setObject:c forKey:t];
        if (c.kind == C_BUTTON)    [self pressButton:c down:YES];
        else if (c.kind == C_DPAD) [self dpadAt:p down:YES];
        else                       [self stick:c at:p phase:0];
    }
}

- (void)touchesMoved:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)e
{
    for (UITouch* t in touches) {
        const CGPoint p = [t locationInView:self];
        if (_editing) { [self editMoved:t at:p]; continue; }
        PS3Control* c = [_owner objectForKey:t];
        if (!c) continue;
        if (c.kind == C_DPAD) [self dpadAt:p down:YES];
        else if (c.kind == C_LSTICK || c.kind == C_RSTICK) [self stick:c at:p phase:1];
    }
}

- (void)touchesEnded:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)e
{
    for (UITouch* t in touches) {
        if (t == _dragTouch) { _dragTouch = nil; continue; }
        PS3Control* c = [_owner objectForKey:t];
        if (!c) continue;
        [_owner removeObjectForKey:t];
        BOOL still = NO;   /* the same button held by another finger */
        for (UITouch* o in _owner) if ([_owner objectForKey:o] == c) still = YES;
        if (still) continue;
        if (c.kind == C_BUTTON)    [self pressButton:c down:NO];
        else if (c.kind == C_DPAD) [self dpadAt:CGPointZero down:NO];
        else                       [self stick:c at:CGPointZero phase:2];
    }
}

- (void)touchesCancelled:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)e { [self touchesEnded:touches withEvent:e]; }
@end

/* ---- install / controller hand-over -------------------------------------------- */

static PS3TouchView* s_view;

static int physical_pad(void)
{
    for (GCController* c in GCController.controllers)
        if (c.extendedGamepad && !c.isSnapshot) {
            if (@available(iOS 15.0, *)) { if ([c.vendorName isEqualToString:@"Virtual Controller"]) continue; }
            return 1;
        }
    return 0;
}

static void touch_refresh(void)
{
    const int real = physical_pad();
    if (real) { [s_view finishEditing]; vpad_detach(); } else vpad_attach();
    s_view.hidden = real;
}

/* SDL settings that must be in place before cellPad / cellAudio start SDL. */
void ps3_ios_sdl_prepare(void)
{
    SDL_SetMainReady();
    const char* cat = getenv("PS3_IOS_AUDIO_CATEGORY");    /* playback: heard with the silent switch on */
    SDL_SetHint(SDL_HINT_AUDIO_CATEGORY, cat && *cat ? cat : "playback");
    SDL_SetHint(SDL_HINT_NO_SIGNAL_HANDLERS, "1");
}

int ps3_ios_touch_install(UIView* host)
{
    const char* e = getenv("PS3_IOS_TOUCH");
    if (e && (e[0] == '0' || !strcmp(e, "apple"))) return 0;
    if (!SDL_WasInit(SDL_INIT_GAMEPAD) && !SDL_InitSubSystem(SDL_INIT_GAMEPAD)) {
        fprintf(stderr, "[ios] touch pad: SDL gamepad init failed: %s\n", SDL_GetError());
        return 0;
    }
    s_view = [[PS3TouchView alloc] initWithFrame:host.bounds];
    [host addSubview:s_view];
    for (NSString* n in @[GCControllerDidConnectNotification, GCControllerDidDisconnectNotification])
        [[NSNotificationCenter defaultCenter] addObserverForName:n object:nil queue:NSOperationQueue.mainQueue
                                                      usingBlock:^(NSNotification* note) { (void)note; touch_refresh(); }];
    touch_refresh();
    return 1;
}
