// SPDX-License-Identifier: Apache-2.0
// Runtime theme assets belong to the user's installation, not the application.
#import <UIKit/UIKit.h>
#import <QuartzCore/QuartzCore.h>
#import <objc/runtime.h>
#include <math.h>

static BOOL WA2MotionEnabled(void);

static void WA2FadeScrollInk(CALayer *layer, BOOL used) {
    if (!layer) return;
    BOOL motion = WA2MotionEnabled();
    CAKeyframeAnimation *fade = [CAKeyframeAnimation animationWithKeyPath:@"opacity"];
    NSArray<NSNumber *> *times;
    if (used && motion) {
        fade.values = @[@1, @1, @0.68, @0.68, @0.32, @0.32, @0];
        times = @[@0, @0.18, @0.36, @0.91, @1.06, @1.71, @2.09];
    } else if (used) {
        fade.values = @[@1, @0.68, @0.32, @0];
        times = @[@0, @0.18, @0.73, @1.38];
    } else if (motion) {
        fade.values = @[@0.32, @0.32, @0];
        times = @[@0, @1.35, @1.73];
    } else {
        fade.values = @[@0.32, @0];
        times = @[@0, @1.35];
    }
    fade.duration = times.lastObject.doubleValue;
    NSMutableArray<NSNumber *> *fractions = [NSMutableArray arrayWithCapacity:times.count];
    for (NSNumber *time in times) [fractions addObject:@(time.doubleValue / fade.duration)];
    fade.keyTimes = fractions;
    fade.calculationMode = motion ? kCAAnimationLinear : kCAAnimationDiscrete;
    [CATransaction begin];
    [CATransaction setDisableActions:YES];
    layer.opacity = 0;
    [layer addAnimation:fade forKey:@"WA2ScrollVisibility"];
    [CATransaction commit];
}

@interface WA2NativeScrollInk : CALayer
@property(nonatomic) BOOL enabled;
@property(nonatomic) BOOL showingRange;
@property(nonatomic) CGFloat lastOffset;
@end
@implementation WA2NativeScrollInk
@end

static char WA2NativeScrollInkKey;
static void WA2LayoutNativeScrollInk(UIScrollView *scroll) {
    WA2NativeScrollInk *ink = objc_getAssociatedObject(scroll, &WA2NativeScrollInkKey);
    if (!ink) return;
    UIEdgeInsets content = scroll.adjustedContentInset;
    CGFloat extent = scroll.contentSize.height + content.top + content.bottom - scroll.bounds.size.height;
    BOOL visible = ink.enabled && scroll.window != nil && scroll.scrollEnabled && extent > 0.5;
    for (UIView *view = scroll; visible && view; view = view.superview) visible = !view.hidden;
    ink.hidden = !visible;
    if (!visible) { ink.showingRange = NO; return; }
    UIEdgeInsets inset = scroll.verticalScrollIndicatorInsets;
    CGFloat track = MAX(1, scroll.bounds.size.height - inset.top - inset.bottom - 4);
    CGFloat height = MIN(track, MAX(18, track * scroll.bounds.size.height / (extent + scroll.bounds.size.height)));
    CGFloat offset = scroll.contentOffset.y;
    CGFloat fraction = MIN(1, MAX(0, (offset + content.top) / extent));
    [CATransaction begin];
    [CATransaction setDisableActions:YES];
    ink.frame = CGRectMake(CGRectGetMaxX(scroll.bounds) - inset.right - 5,
        CGRectGetMinY(scroll.bounds) + inset.top + 2 + (track - height) * fraction, 3, height);
    [CATransaction commit];
    if (!ink.showingRange) WA2FadeScrollInk(ink, NO);
    else if (fabs(ink.lastOffset - offset) > 0.01) WA2FadeScrollInk(ink, YES);
    ink.lastOffset = offset;
    ink.showingRange = YES;
}

static void WA2UseNativeScrollInk(UIScrollView *scroll, BOOL enabled) {
    WA2NativeScrollInk *ink = objc_getAssociatedObject(scroll, &WA2NativeScrollInkKey);
    if (!ink && enabled) {
        ink = [WA2NativeScrollInk layer];
        ink.backgroundColor = UIColor.whiteColor.CGColor;
        ink.cornerRadius = 1.5;
        ink.zPosition = 10;
        [scroll.layer addSublayer:ink];
        objc_setAssociatedObject(scroll, &WA2NativeScrollInkKey, ink, OBJC_ASSOCIATION_RETAIN_NONATOMIC);
        scroll.showsVerticalScrollIndicator = NO;
    }
    ink.enabled = enabled;
    WA2LayoutNativeScrollInk(scroll);
}

static void WA2ShowNativeScrollHint(UIScrollView *scroll) {
    WA2NativeScrollInk *ink = objc_getAssociatedObject(scroll, &WA2NativeScrollInkKey);
    ink.showingRange = NO;
    WA2LayoutNativeScrollInk(scroll);
}

@interface WA2ScrollTextView : UITextView
@end
@implementation WA2ScrollTextView
- (void)layoutSubviews { [super layoutSubviews]; WA2LayoutNativeScrollInk(self); }
@end

@interface WA2ScrollView : UIScrollView
@end
@implementation WA2ScrollView
- (void)layoutSubviews { [super layoutSubviews]; WA2LayoutNativeScrollInk(self); }
@end

static NSDictionary *WA2ThemePaths;
static NSDictionary *WA2GlyphMap;
static NSMutableDictionary<NSString *, UIImage *> *WA2ThemeImages;
static NSCache<NSString *, UIImage *> *WA2GlyphImages;
static NSCache<NSString *, UIImage *> *WA2PanelImages;
static UIImage *WA2ThemeImage(NSString *name) {
    UIImage *image = WA2ThemeImages[name];
    if (!image && [WA2ThemePaths[name] length]) {
        image = [UIImage imageWithContentsOfFile:WA2ThemePaths[name]];
        if (image) WA2ThemeImages[name] = image;
    }
    return image;
}
static UIImage *WA2Crop(NSString *name, CGRect rect) {
    UIImage *atlas = WA2ThemeImage(name);
    if (!atlas) return nil;
    CGImageRef crop = CGImageCreateWithImageInRect(atlas.CGImage, rect);
    if (!crop) return nil;
    UIImage *result = [UIImage imageWithCGImage:crop];
    CGImageRelease(crop);
    return result;
}
static BOOL WA2LoadTheme(NSDictionary *paths) {
    if (!paths.count || [paths isEqual:WA2ThemePaths]) return NO;
    WA2ThemePaths = paths;
    WA2ThemeImages = [NSMutableDictionary dictionary];
    [WA2PanelImages removeAllObjects];
    WA2GlyphImages = [[NSCache alloc] init]; WA2GlyphImages.countLimit = 512;
    NSData *mapping = [NSData dataWithContentsOfFile:paths[@"glyphs"]];
    WA2GlyphMap = mapping ? [NSJSONSerialization JSONObjectWithData:mapping options:0 error:nil] : nil;
    return YES;
}
// TextKit retains wrapping, scrolling and accessibility. Only glyph drawing is
// replaced by the exact English-patch atlas and its shadow, with 40px cells.
@interface WA2GlyphLayout : NSLayoutManager
@end
@implementation WA2GlyphLayout
- (void)drawGlyphsForGlyphRange:(NSRange)range atPoint:(CGPoint)origin {
    if (!WA2GlyphMap || !WA2ThemeImage(@"本体80")) {
        [super drawGlyphsForGlyphRange:range atPoint:origin]; return;
    }
    NSString *text = self.textStorage.string;
    for (NSUInteger g = range.location; g < NSMaxRange(range); g++) {
        // TextKit may give the renderer the hidden glyphs of a shortened line.
        // Their positions collapse onto the truncation point: draw one ellipsis,
        // never the entire hidden passage on top of that point.
        NSRange truncated = [self truncatedGlyphRangeInLineFragmentForGlyphAtIndex:g];
        BOOL truncationToken = truncated.location != NSNotFound && g == truncated.location;
        if (truncated.location != NSNotFound && NSLocationInRange(g, truncated) && !truncationToken) continue;
        if (!truncationToken && [self notShownAttributeForGlyphAtIndex:g]) continue;
        NSUInteger c = [self characterIndexForGlyphAtIndex:g];
        if (c >= text.length) continue;
        CGContextRef drawing=UIGraphicsGetCurrentContext(); CGContextSaveGState(drawing);
        NSNumber *opacity=[self.textStorage attribute:@"WA2GlyphOpacity" atIndex:c effectiveRange:nil];
        if (opacity) CGContextSetAlpha(drawing,opacity.doubleValue);
        NSString *character = truncationToken ? @"…" : [text substringWithRange:NSMakeRange(c, 1)];
        if ([character isEqual:@"\n"] || [character isEqual:@"\r"]) { CGContextRestoreGState(drawing); continue; }
        NSNumber *index = WA2GlyphMap[character];
        if (!index || index.integerValue < 0) {
            [super drawGlyphsForGlyphRange:NSMakeRange(g, 1) atPoint:origin]; CGContextRestoreGState(drawing); continue;
        }
        UIFont *font = [self.textStorage attribute:NSFontAttributeName atIndex:c effectiveRange:nil];
        CGFloat scale = font.pointSize / 32.0;
        CGRect line = [self lineFragmentRectForGlyphAtIndex:g effectiveRange:nil];
        CGPoint location = [self locationForGlyphAtIndex:g];
        CGRect dest = CGRectMake(origin.x + line.origin.x + location.x - 4 * scale,
            origin.y + line.origin.y + (line.size.height - font.pointSize) / 2 - 4 * scale, 40 * scale, 40 * scale);
        for (NSString *atlas in @[@"袋影80", @"本体80"]) {
            NSString *key = [NSString stringWithFormat:@"%@:%@", atlas, index];
            UIImage *image = [WA2GlyphImages objectForKey:key];
            if (!image) {
                image = WA2Crop(atlas, CGRectMake(index.integerValue % 80 * 40, index.integerValue / 80 * 40, 40, 40));
                if ([atlas isEqual:@"袋影80"]) image = [image imageWithTintColor:[UIColor colorWithWhite:0.15 alpha:1] renderingMode:UIImageRenderingModeAlwaysOriginal];
                if (image) [WA2GlyphImages setObject:image forKey:key];
            }
            UIColor *tint=[self.textStorage attribute:NSForegroundColorAttributeName atIndex:c effectiveRange:nil];
            if ([atlas isEqual:@"本体80"] && tint && ![tint isEqual:UIColor.whiteColor]) {
                NSString *tintedKey=[key stringByAppendingString:tint.description];
                UIImage *colored=[WA2GlyphImages objectForKey:tintedKey];
                if (!colored) { colored=[image imageWithTintColor:tint renderingMode:UIImageRenderingModeAlwaysOriginal]; if (colored) [WA2GlyphImages setObject:colored forKey:tintedKey]; }
                image=colored;
            }
            [image drawInRect:dest];
        }
        CGContextRestoreGState(drawing);
    }
}
@end
static UITextView *WA2TextView(void) {
    NSTextStorage *storage = [[NSTextStorage alloc] init];
    WA2GlyphLayout *layout = [[WA2GlyphLayout alloc] init];
    [storage addLayoutManager:layout];
    NSTextContainer *container = [[NSTextContainer alloc] initWithSize:CGSizeMake(0, CGFLOAT_MAX)];
    container.widthTracksTextView = YES;
    [layout addTextContainer:container];
    return [[WA2ScrollTextView alloc] initWithFrame:CGRectZero textContainer:container];
}
static void WA2StyleText(UITextView *view) {
    if (!view.text.length || !view.font) return;
    UIFont *font = [UIFont monospacedSystemFontOfSize:view.font.pointSize weight:UIFontWeightRegular];
    NSMutableParagraphStyle *paragraph = [[NSMutableParagraphStyle alloc] init];
    paragraph.minimumLineHeight = font.pointSize * 1.35;
    paragraph.maximumLineHeight = font.pointSize * 1.35;
    paragraph.lineBreakMode = NSLineBreakByWordWrapping;
    paragraph.alignment = view.textAlignment;
    [view.textStorage addAttributes:@{NSFontAttributeName:font, NSForegroundColorAttributeName:UIColor.whiteColor,
        NSKernAttributeName:@0, NSLigatureAttributeName:@0, NSParagraphStyleAttributeName:paragraph}
        range:NSMakeRange(0, view.textStorage.length)];
    if (WA2GlyphMap) for (NSUInteger n = 0; n < view.textStorage.length; n++) {
        unichar c = [view.textStorage.string characterAtIndex:n];
        NSString *unit = [view.textStorage.string substringWithRange:NSMakeRange(n, 1)];
        if (!WA2GlyphMap[unit] || c == '\n' || c == '\r') continue;
        // Match Wa2EnglishText.Advance: ellipsis/dashes and other full-width
        // glyphs need an entire cell, not the ASCII half-cell advance.
        CGFloat advance = font.pointSize * ((c <= 0x7f || (c >= 0xff61 && c <= 0xff9f)) ? 0.5 : 1);
        CGFloat width = [unit sizeWithAttributes:@{NSFontAttributeName:font, NSLigatureAttributeName:@0}].width;
        [view.textStorage addAttribute:NSKernAttributeName value:@(advance - width) range:NSMakeRange(n, 1)];
    }
}
static void WA2TintCaption(UITextView *view, BOOL selected) {
    if (!view.text.length) return;
    UIColor *color=selected ? [UIColor colorWithRed:1 green:0.87 blue:0.48 alpha:1] : UIColor.whiteColor;
    [view.textStorage addAttribute:NSForegroundColorAttributeName value:color range:NSMakeRange(0,view.textStorage.length)];
}

// Preserve the game's snowflake end caps and border. Only a text-free strip
// between them stretches; no desktop label is pasted underneath new text.
static UIImage *WA2ButtonFrame(BOOL selected) {
    NSString *key = selected ? @"button-selected" : @"button-normal";
    if (WA2ThemeImages[key]) return WA2ThemeImages[key];
    NSString *source = selected && WA2ThemeImage(@"sys_03221") ? @"sys_03221" : @"sys_03102";
    if (!WA2ThemeImage(source)) return nil;
    UIGraphicsImageRendererFormat *format = [UIGraphicsImageRendererFormat defaultFormat]; format.scale = 1;
    UIGraphicsImageRenderer *renderer = [[UIGraphicsImageRenderer alloc] initWithSize:CGSizeMake(161, 36) format:format];
    UIImage *image = [renderer imageWithActions:^(UIGraphicsImageRendererContext *context) {
        [WA2Crop(source, CGRectMake(458, 14, 80, 36)) drawInRect:CGRectMake(0, 0, 80, 36)];
        [WA2Crop(source, CGRectMake(538, 14, 1, 36)) drawInRect:CGRectMake(80, 0, 1, 36)];
        [WA2Crop(source, CGRectMake(630, 14, 80, 36)) drawInRect:CGRectMake(81, 0, 80, 36)];
    }];
    image = [image resizableImageWithCapInsets:UIEdgeInsetsMake(12, 64, 12, 64) resizingMode:UIImageResizingModeStretch];
    WA2ThemeImages[key] = image;
    return image;
}

static UITextView *WA2Caption(NSString *title, CGFloat size, NSTextAlignment alignment) {
    UITextView *caption = WA2TextView();
    caption.text = title; caption.font = [UIFont monospacedSystemFontOfSize:size weight:UIFontWeightRegular];
    caption.backgroundColor = UIColor.clearColor; caption.editable = NO; caption.selectable = NO;
    caption.scrollEnabled = NO; caption.userInteractionEnabled = NO;
    caption.textContainerInset = UIEdgeInsetsZero; caption.textContainer.lineFragmentPadding = 0;
    caption.textAlignment = alignment; WA2StyleText(caption);
    return caption;
}

static UIImage *WA2TitleLabel(NSInteger row, BOOL selected) {
    return WA2Crop(@"t0100", CGRectMake(selected ? 320 : 0, row * 40, 320, 40));
}

// Phone cards have different proportions from desktop atlas rows. Paint the
// structural border at device resolution and place imported decoration at a
// uniform scale. No nine-slice band crosses a snowflake or the game's lettering.
static UIImage *WA2PanelArt(CGSize size, BOOL selected, BOOL save) {
    CGFloat scale=UIScreen.mainScreen.scale;
    if (!isfinite(size.width) || !isfinite(size.height) || size.width < 1 || size.height < 1 ||
        size.width > 2048 || size.height > 2048 || size.width*size.height*scale*scale > 2097152) return nil;
    // The launcher precedes game/theme loading. Its generated frames need a
    // cache too: replacing a button configuration with a fresh image on every
    // layout invalidates layout again and can exhaust CoreGraphics at startup.
    if (!WA2PanelImages) {
        WA2PanelImages=[[NSCache alloc] init]; WA2PanelImages.countLimit=96;
        WA2PanelImages.totalCostLimit=24*1024*1024;
    }
    NSString *key = [NSString stringWithFormat:@"panel:%g:%g:%d:%d", size.width, size.height, selected, save];
    UIImage *cached=[WA2PanelImages objectForKey:key]; if (cached) return cached;
    UIGraphicsImageRenderer *renderer = [[UIGraphicsImageRenderer alloc] initWithSize:size];
    UIImage *image = [renderer imageWithActions:^(UIGraphicsImageRendererContext *context) {
        CGFloat w = size.width, h = size.height, bevel = MIN(8, h/5);
        UIBezierPath *edge = [UIBezierPath bezierPath];
        [edge moveToPoint:CGPointMake(bevel,1)]; [edge addLineToPoint:CGPointMake(w-1,1)];
        [edge addLineToPoint:CGPointMake(w-1,h-bevel)]; [edge addLineToPoint:CGPointMake(w-bevel,h-1)];
        [edge addLineToPoint:CGPointMake(1,h-1)]; [edge addLineToPoint:CGPointMake(1,bevel)]; [edge closePath];
        CGContextSaveGState(context.CGContext); [edge addClip];
        CGColorSpaceRef space = CGColorSpaceCreateDeviceRGB();
        CGFloat colors[] = {0.025,0.12,0.18,0.97, selected ? 0.10 : 0.035,selected ? 0.37 : 0.25,selected ? 0.56 : 0.31,0.97};
        CGGradientRef gradient = CGGradientCreateWithColorComponents(space,colors,NULL,2);
        CGContextDrawLinearGradient(context.CGContext,gradient,CGPointZero,CGPointMake(0,h),0);
        CGGradientRelease(gradient); CGColorSpaceRelease(space);
        if (save) {
            UIImage *art = WA2Crop(@"sys_01010",CGRectMake(632,0,632,96));
            CGFloat ah = w*96.0/632.0;
            [art drawInRect:CGRectMake(0,h-ah,w,ah) blendMode:kCGBlendModeNormal alpha:0.38];
        } else {
            UIImage *flake = WA2Crop(@"sys_00000",CGRectMake(984,16,112,112));
            CGFloat diameter = MIN(32,h-12);
            [flake drawInRect:CGRectMake(10,(h-diameter)/2,diameter,diameter) blendMode:kCGBlendModeNormal alpha:selected ? 0.32 : 0.16];
            if (w > 160) [flake drawInRect:CGRectMake(w-diameter-10,(h-diameter)/2,diameter,diameter) blendMode:kCGBlendModeNormal alpha:0.12];
        }
        CGContextRestoreGState(context.CGContext);
        [[UIColor colorWithRed:selected ? 0.93 : 0.44 green:selected ? 0.84 : 0.76 blue:selected ? 0.52 : 0.83 alpha:0.85] setStroke];
        edge.lineWidth = selected ? 1.25 : 0.75; [edge stroke];
    }];
    if (image) [WA2PanelImages setObject:image forKey:key cost:(NSUInteger)(size.width*size.height*scale*scale*4)];
    return image;
}

@interface WA2PanelView : UIImageView
@property(nonatomic) BOOL saveArtwork;
@end
@implementation WA2PanelView
- (void)layoutSubviews {
    [super layoutSubviews]; self.image = WA2PanelArt(self.bounds.size, self.highlighted, self.saveArtwork);
}
@end

@interface WA2ThemedButton : UIButton
@property(nonatomic, strong) UIImage *lastPanel;
@end
@implementation WA2ThemedButton
- (CGSize)intrinsicContentSize {
    // Generated decoration must not become a larger intrinsic background on
    // each pass. Layout constraints determine width; text determines height.
    if (self.lastPanel && self.configuration.background.image == self.lastPanel) {
        UITextView *caption=(UITextView *)[self viewWithTag:901];
        CGFloat width=self.bounds.size.width>44 ? self.bounds.size.width : 240;
        CGFloat height=caption ? [caption sizeThatFits:CGSizeMake(MAX(1,width-28),CGFLOAT_MAX)].height : 28;
        return CGSizeMake(180,MAX(52,ceil(height)+24));
    }
    return [super intrinsicContentSize];
}
- (void)layoutSubviews {
    [super layoutSubviews];
    UIImage *background = self.configuration.background.image;
    if (!background || (background != self.lastPanel && background != WA2ButtonFrame(NO) && background != WA2ButtonFrame(YES))) return;
    UIImage *panel = WA2PanelArt(self.bounds.size,self.selected,NO);
    if (panel && panel != self.lastPanel) {
        self.lastPanel = panel; UIButtonConfiguration *config = self.configuration;
        config.background.image = panel; self.configuration = config;
    }
}
@end

// Original segmented meter and +/- artwork, with phone-sized hit targets and
// VoiceOver adjustment. No platform slider appearance leaks into the game.
@interface WA2LevelControl : UIControl
@property(nonatomic) float value;
@property(nonatomic) float maximum;
@property(nonatomic, weak) UIScrollView *lockedScrollView;
@end
@implementation WA2LevelControl
- (instancetype)initWithFrame:(CGRect)frame {
    if (!(self = [super initWithFrame:frame])) return nil;
    self.backgroundColor = UIColor.clearColor; self.isAccessibilityElement = YES;
    self.accessibilityTraits = UIAccessibilityTraitAdjustable;
    _maximum = 256;
    return self;
}
- (void)setValue:(float)value {
    _value = MAX(0, MIN(self.maximum, value));
    self.accessibilityValue = [NSString stringWithFormat:@"%d percent", (int)round(_value / self.maximum * 100)];
    [self setNeedsDisplay];
}
- (void)change:(float)value { self.value = value; [self sendActionsForControlEvents:UIControlEventValueChanged]; }
- (float)levelStep { return round(self.maximum * 0.05); }
- (void)accessibilityIncrement { [self change:self.value + [self levelStep]]; }
- (void)accessibilityDecrement { [self change:self.value - [self levelStep]]; }
- (void)track:(UITouch *)touch first:(BOOL)first {
    CGFloat x = [touch locationInView:self].x, width = self.bounds.size.width;
    if (x < 44) { if (first) [self change:self.value - [self levelStep]]; }
    else if (x > width - 44) { if (first) [self change:self.value + [self levelStep]]; }
    else [self change:(x - 48) / MAX(1, width - 96) * self.maximum];
}
- (void)touchesBegan:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event {
    for (UIView *parent = self.superview; parent; parent = parent.superview) {
        if (![parent isKindOfClass:UIScrollView.class]) continue;
        UIScrollView *scroll = (UIScrollView *)parent;
        if (scroll.scrollEnabled) {
            self.lockedScrollView = scroll;
            scroll.scrollEnabled = NO;
        }
        break;
    }
    [self track:touches.anyObject first:YES];
}
- (void)touchesMoved:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event { [self track:touches.anyObject first:NO]; }
- (void)releaseScrollLock {
    self.lockedScrollView.scrollEnabled = YES;
    self.lockedScrollView = nil;
}
- (void)touchesEnded:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event { [self releaseScrollLock]; }
- (void)touchesCancelled:(NSSet<UITouch *> *)touches withEvent:(UIEvent *)event { [self releaseScrollLock]; }
- (void)didMoveToWindow {
    [super didMoveToWindow];
    if (!self.window) [self releaseScrollLock];
}
- (void)drawRect:(CGRect)rect {
    CGFloat width = self.bounds.size.width;
    [WA2Crop(@"sys_03101", CGRectMake(482,118,52,36)) drawInRect:CGRectMake(0,7,44,30)];
    [WA2Crop(@"sys_03101", CGRectMake(890,118,52,36)) drawInRect:CGRectMake(width-44,7,44,30)];
    UIImage *bar = WA2Crop(@"sys_03101", CGRectMake(545,121,334,18));
    UIImage *activeBar = WA2Crop(@"sys_03211", CGRectMake(545,121,334,18)) ?: bar;
    CGRect track = CGRectMake(48,13,MAX(1,width-96),18);
    [bar drawInRect:track blendMode:kCGBlendModeNormal alpha:0.22];
    CGContextRef context = UIGraphicsGetCurrentContext(); CGContextSaveGState(context);
    CGContextClipToRect(context, CGRectMake(track.origin.x,track.origin.y,track.size.width*self.value/self.maximum,track.size.height));
    [activeBar drawInRect:track]; CGContextRestoreGState(context);
}
@end
