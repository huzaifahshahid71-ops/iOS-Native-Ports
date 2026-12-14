// SPDX-License-Identifier: Apache-2.0
// Shares the reader's navigation, imported theme and command queue.
@interface WA2Dock : UIView
@property(nonatomic, strong) NSArray<UIButton *> *arrangedSubviews;
- (instancetype)initWithArrangedSubviews:(NSArray<UIButton *> *)buttons;
@end
@implementation WA2Dock
- (instancetype)initWithArrangedSubviews:(NSArray<UIButton *> *)buttons {
    if (!(self=[super initWithFrame:CGRectZero])) return nil;
    self.arrangedSubviews=buttons; for (UIView *button in buttons) [self addSubview:button]; return self;
}
- (void)layoutSubviews {
    [super layoutSubviews]; BOOL twoRows=self.bounds.size.height>70;
    CGFloat width=self.bounds.size.width, height=self.bounds.size.height/(twoRows ? 2 : 1);
    NSInteger columns=twoRows ? 5 : self.arrangedSubviews.count;
    for (NSInteger n=0;n<self.arrangedSubviews.count;n++) {
        NSInteger row=twoRows ? n/columns : 0;
        NSInteger count=MIN(columns,(NSInteger)self.arrangedSubviews.count-row*columns);
        CGFloat item=width/columns, x=(width-count*item)/2+(n%columns)*item;
        self.arrangedSubviews[n].frame=CGRectMake(x,row*height,item,height);
    }
}
@end

// Original BackLog.tscn scrollbar regions, retaining a 44-point input strip.
// The texture is independent of the hit target and never sits over the text.
@interface WA2BacklogScroll : UIControl
@property(nonatomic, weak) UIScrollView *scrollView;
@property(nonatomic, strong) UIImageView *track;
@property(nonatomic, strong) UIImageView *thumb;
@property(nonatomic, strong) UIButton *up;
@property(nonatomic, strong) UIButton *down;
@property(nonatomic) BOOL showingRange;
@property(nonatomic) CGFloat lastOffset;
- (void)updatePosition;
- (void)showIdleIndicator;
- (void)fadeInkAfterUse:(BOOL)used;
@end
@implementation WA2BacklogScroll
- (instancetype)init {
    if (!(self=[super initWithFrame:CGRectZero])) return nil;
    UIImage *track=WA2Crop(@"sys_00030",CGRectMake(0,48,32,544));
    // Preserve the authored corners instead of stretching their height along
    // the entire portrait screen. The original atlas has four-pixel end caps.
    self.track=[[UIImageView alloc] initWithImage:[track resizableImageWithCapInsets:UIEdgeInsetsMake(4,4,4,4) resizingMode:UIImageResizingModeStretch]];
    self.thumb=[[UIImageView alloc] initWithImage:WA2Crop(@"sys_00030",CGRectMake(64,48,16,88))];
    [self addSubview:self.track]; [self addSubview:self.thumb];
    self.up=[UIButton buttonWithType:UIButtonTypeCustom]; self.down=[UIButton buttonWithType:UIButtonTypeCustom];
    for (UIButton *button in @[self.up,self.down]) {
        BOOL down=button==self.down;
        UIImage *normal=WA2Crop(@"sys_00030",CGRectMake(0,down ? 592 : 0,32,48));
        UIImage *pressed=WA2Crop(@"sys_00030",CGRectMake(64,down ? 592 : 0,32,48));
        [button setImage:normal ? [UIImage imageWithCGImage:normal.CGImage scale:1.5 orientation:UIImageOrientationUp] : nil forState:UIControlStateNormal];
        [button setImage:pressed ? [UIImage imageWithCGImage:pressed.CGImage scale:1.5 orientation:UIImageOrientationUp] : nil forState:UIControlStateHighlighted];
        button.accessibilityLabel=down ? @"Later dialogue" : @"Earlier dialogue";
        __weak WA2BacklogScroll *weakSelf=self;
        [button addAction:[UIAction actionWithHandler:^(__kindof UIAction *action) {
            WA2BacklogScroll *bar=weakSelf; UIScrollView *scroll=bar.scrollView;
            CGFloat top=-scroll.adjustedContentInset.top;
            CGFloat last=MAX(top,scroll.contentSize.height-scroll.bounds.size.height+scroll.adjustedContentInset.bottom);
            [scroll setContentOffset:CGPointMake(0,MAX(top,MIN(last,scroll.contentOffset.y+(down ? 1 : -1)*scroll.bounds.size.height*0.8))) animated:WA2MotionEnabled()];
        }] forControlEvents:UIControlEventPrimaryActionTriggered];
        [self addSubview:button];
    }
    self.isAccessibilityElement=NO; return self;
}
- (void)layoutSubviews {
    [super layoutSubviews]; CGFloat w=self.bounds.size.width,h=self.bounds.size.height;
    self.up.frame=CGRectMake(0,0,w,44); self.down.frame=CGRectMake(0,h-44,w,44);
    // The 32-point arrow art is centered in a 44-point touch target. Join the
    // track at the artwork edge, not at the larger invisible hitbox edge.
    self.track.frame=CGRectMake((w-64.0/3)/2,38,64.0/3,MAX(1,h-76)); [self updatePosition];
}
- (void)updatePosition {
    UIScrollView *scroll=self.scrollView; if (!scroll) return;
    CGFloat top=-scroll.adjustedContentInset.top;
    CGFloat extent=MAX(0,scroll.contentSize.height-scroll.bounds.size.height+scroll.adjustedContentInset.top+scroll.adjustedContentInset.bottom);
    BOOL visible = !self.hidden && self.window != nil && extent > 0.5;
    self.track.hidden = self.thumb.hidden = self.up.hidden = self.down.hidden = !visible;
    if (!visible) { self.showingRange = NO; return; }
    CGFloat ratio=extent ? MAX(0,MIN(1,(scroll.contentOffset.y-top)/extent)) : 1;
    CGFloat inset=4.0/1.5,travel=MAX(0,self.track.bounds.size.height-2*inset);
    CGFloat height=MIN(88.0/1.5,travel);
    self.thumb.frame=CGRectMake((self.bounds.size.width-16.0/1.5)/2,CGRectGetMinY(self.track.frame)+inset+(travel-height)*ratio,16.0/1.5,height);
    self.up.enabled=extent>0 && ratio>0; self.down.enabled=extent>0 && ratio<1;
    self.up.alpha=self.up.enabled ? 1 : 0.55; self.down.alpha=self.down.enabled ? 1 : 0.55;
    CGFloat offset = scroll.contentOffset.y;
    if (!self.showingRange) [self fadeInkAfterUse:NO];
    else if (fabs(self.lastOffset - offset) > 0.01) [self fadeInkAfterUse:YES];
    self.lastOffset = offset;
    self.showingRange = YES;
}
- (void)fadeInkAfterUse:(BOOL)used {
    WA2FadeScrollInk(self.track.layer, used);
    WA2FadeScrollInk(self.thumb.layer, used);
    WA2FadeScrollInk(self.up.imageView.layer, used);
    WA2FadeScrollInk(self.down.imageView.layer, used);
}
- (void)showIdleIndicator {
    self.showingRange = NO;
    [self updatePosition];
}
- (void)seek:(UITouch *)touch {
    CGFloat y=[touch locationInView:self].y;
    CGFloat ratio=MAX(0,MIN(1,(y-CGRectGetMinY(self.track.frame))/MAX(1,self.track.bounds.size.height)));
    UIScrollView *scroll=self.scrollView; CGFloat top=-scroll.adjustedContentInset.top;
    CGFloat extent=MAX(0,scroll.contentSize.height-scroll.bounds.size.height+scroll.adjustedContentInset.top+scroll.adjustedContentInset.bottom);
    if (extent <= 0.5) return;
    [self fadeInkAfterUse:YES];
    [scroll setContentOffset:CGPointMake(0,top+ratio*extent) animated:NO];
}
- (BOOL)beginTracking:(UITouch *)touch withEvent:(UIEvent *)event { if (!self.showingRange) return NO; [self seek:touch]; return YES; }
- (BOOL)continueTracking:(UITouch *)touch withEvent:(UIEvent *)event { [self seek:touch]; return YES; }
@end

// BasePage's original ribbons. Adjacent source rectangles tile the output;
// never paste a label/logo (which contains opaque ribbon pixels) over another
// stretched background. That caused the visible rectangular seams in build 45.
@interface WA2MenuRibbon : UIView
@property(nonatomic, strong) UIImageView *span;
@property(nonatomic, strong) UIImageView *label;
@property(nonatomic, strong) UIImageView *brand;
@property(nonatomic, strong) NSMutableArray<UIImageView *> *pieces;
@property(nonatomic) BOOL footer;
@property(nonatomic) CGFloat artScale;
@property(nonatomic) UIEdgeInsets contentSafeArea;
@property(nonatomic, copy) NSString *asset;
- (void)useAsset:(NSString *)name;
@end
@implementation WA2MenuRibbon
- (instancetype)init {
    if (!(self=[super initWithFrame:CGRectZero])) return nil;
    self.userInteractionEnabled=NO; self.clipsToBounds=YES;
    self.artScale=1; self.pieces=[NSMutableArray array];
    return self;
}
- (void)useAsset:(NSString *)name {
    if ([self.asset isEqual:name] && self.span.image) return;
    self.asset=name;
    for (UIView *piece in self.pieces) [piece removeFromSuperview];
    [self.pieces removeAllObjects]; self.label=nil; self.brand=nil;
    if (self.footer) {
        const CGFloat x[]={0,608,672,1280}, y[]={0,14,22,46,56};
        for (NSInteger row=0;row<4;row++) for (NSInteger col=0;col<3;col++) {
            UIImageView *piece=[[UIImageView alloc] initWithImage:WA2Crop(name,CGRectMake(x[col],y[row],x[col+1]-x[col],y[row+1]-y[row]))];
            [self.pieces addObject:piece]; [self addSubview:piece];
        }
        self.brand=self.pieces[7];
    } else {
        const CGFloat x[]={0,32,320,928,1248,1280};
        for (NSInteger col=0;col<5;col++) {
            UIImageView *piece=[[UIImageView alloc] initWithImage:WA2Crop(name,CGRectMake(x[col],0,x[col+1]-x[col],36))];
            [self.pieces addObject:piece]; [self addSubview:piece];
        }
        self.label=self.pieces[1]; self.brand=self.pieces[3];
    }
    self.span=self.pieces.firstObject;
    [self setNeedsLayout];
}
- (void)layoutSubviews {
    [super layoutSubviews]; CGFloat w=self.bounds.size.width,h=self.bounds.size.height;
    if (!self.pieces.count) return;
    CGFloat s=self.artScale;
    if (self.footer) {
        const CGFloat x[]={0,(w-64*s)/2,(w+64*s)/2,w};
        const CGFloat y[]={0,14*s,h-34*s,h-10*s,h};
        for (NSInteger row=0;row<4;row++) for (NSInteger col=0;col<3;col++)
            self.pieces[row*3+col].frame=CGRectMake(x[col],y[row],x[col+1]-x[col],y[row+1]-y[row]);
    } else {
        const CGFloat x[]={0,self.contentSafeArea.left+32*s,self.contentSafeArea.left+320*s,
            w-self.contentSafeArea.right-352*s,w-self.contentSafeArea.right-32*s,w};
        for (NSInteger col=0;col<5;col++)
            self.pieces[col].frame=CGRectMake(x[col],0,x[col+1]-x[col],h);
    }
}
@end

@interface WA2SettingsHeader : UIView
@property(nonatomic, strong) UIStackView *tabs;
@property(nonatomic, strong) UIImageView *logo;
- (instancetype)initWithTabs:(UIStackView *)tabs;
@end
@implementation WA2SettingsHeader
- (instancetype)initWithTabs:(UIStackView *)tabs {
    if (!(self=[super initWithFrame:CGRectZero])) return nil;
    self.tabs=tabs; self.tabs.tag=925;
    self.logo=[[UIImageView alloc] initWithImage:WA2ThemeImage(@"sys_04010")];
    self.logo.contentMode=UIViewContentModeScaleAspectFit;
    [self addSubview:self.logo]; [self addSubview:tabs]; return self;
}
- (void)layoutSubviews {
    [super layoutSubviews]; CGFloat width=self.bounds.size.width;
    if (width>700) { self.logo.frame=CGRectMake(16,0,150,72); self.tabs.frame=CGRectMake(184,16,width-200,48); }
    else { self.logo.frame=CGRectMake(16,0,152,84); self.tabs.frame=CGRectMake(12,80,width-24,48); }
}
@end

@interface WA2MusicView : UIView
@property(nonatomic, strong) UIImageView *titleArt;
@property(nonatomic, strong) UIImageView *meter;
@property(nonatomic, strong) UIView *meterClip;
@property(nonatomic, strong) UITextView *fallback;
@property(nonatomic) NSInteger track;
@property(nonatomic) CGFloat level;
- (void)updateMusic:(NSDictionary *)music;
@end
@implementation WA2MusicView
- (instancetype)init {
    if (!(self=[super initWithFrame:CGRectZero])) return nil;
    self.track=-2; self.userInteractionEnabled=NO;
    self.backgroundColor=UIColor.clearColor;
    self.titleArt=[[UIImageView alloc] init]; self.titleArt.contentMode=UIViewContentModeScaleAspectFit;
    self.meterClip=[[UIView alloc] init]; self.meterClip.clipsToBounds=YES;
    self.meter=[[UIImageView alloc] init]; [self.meterClip addSubview:self.meter];
    self.fallback=WA2Caption(@"",13,NSTextAlignmentLeft);
    [self addSubview:self.titleArt]; [self addSubview:self.meterClip]; [self addSubview:self.fallback];
    self.isAccessibilityElement=YES; return self;
}
- (void)updateMusic:(NSDictionary *)music {
    NSInteger index=music[@"index"] ? [music[@"index"] integerValue] : -1;
    BOOL hasTrack=index>=0;
    self.hidden=!hasTrack;
    if (index!=self.track || !self.titleArt.image) {
        self.track=index;
        self.titleArt.image=index>=0 ? WA2Crop(@"sys_00300",CGRectMake(0,index*16,264,16)) : nil;
        self.meter.image=WA2ThemeImage(@"sys_00301");
        self.fallback.text=hasTrack ? [NSString stringWithFormat:@"Music · track %02ld",(long)index+1] : @"";
        WA2StyleText(self.fallback); self.fallback.hidden=self.titleArt.image!=nil;
        self.accessibilityLabel=self.fallback.text;
    }
    self.level=WA2MotionEnabled() ? MAX(0,MIN(1,[music[@"level"] doubleValue])) : 0;
    [self setNeedsLayout];
}
- (void)layoutSubviews {
    [super layoutSubviews]; CGFloat width=MIN(220,self.bounds.size.width),scale=width/264;
    self.titleArt.frame=CGRectMake(0,24,width,16*scale); self.fallback.frame=CGRectMake(0,20,width,24);
    self.meter.frame=CGRectMake(0,0,192*scale,8*scale);
    CGRect clip=CGRectMake(0,12,192*scale*self.level,8*scale);
    if (WA2MotionEnabled()) [UIView animateWithDuration:0.08 delay:0 options:UIViewAnimationOptionBeginFromCurrentState|UIViewAnimationOptionCurveLinear animations:^{ self.meterClip.frame=clip; } completion:nil];
    else { [self.meterClip.layer removeAllAnimations]; self.meterClip.frame=clip; }
}
@end

@interface WA2ArtworkView : UIView <UIScrollViewDelegate>
@property(nonatomic, strong) UIScrollView *zoom;
@property(nonatomic, strong) UIImageView *image;
@property(nonatomic, strong) UIStackView *controls;
@property(nonatomic, strong) UITextView *caption;
@property(nonatomic) CGSize lastSize;
- (instancetype)initWithModel:(NSDictionary *)model;
@end
@implementation WA2ArtworkView
- (instancetype)initWithModel:(NSDictionary *)model {
    if (!(self=[super initWithFrame:CGRectZero])) return nil;
    self.zoom=[[UIScrollView alloc] init]; self.zoom.delegate=self;
    self.zoom.minimumZoomScale=1; self.zoom.maximumZoomScale=4; self.zoom.bouncesZoom=YES;
    self.zoom.contentInsetAdjustmentBehavior=UIScrollViewContentInsetAdjustmentNever;
    self.zoom.showsHorizontalScrollIndicator=NO; self.zoom.showsVerticalScrollIndicator=NO;
    self.image=[[UIImageView alloc] initWithImage:[UIImage imageWithContentsOfFile:model[@"image"] ?: @""]];
    self.image.contentMode=UIViewContentModeScaleAspectFit;
    self.image.isAccessibilityElement=YES; self.image.accessibilityLabel=model[@"title"];
    [self.zoom addSubview:self.image]; [self addSubview:self.zoom];
    UITapGestureRecognizer *reset=[[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(resetZoom)];
    reset.numberOfTapsRequired=2; [self.zoom addGestureRecognizer:reset];
    self.controls=[[UIStackView alloc] init]; self.controls.axis=UILayoutConstraintAxisHorizontal;
    self.controls.distribution=UIStackViewDistributionFillEqually; self.controls.spacing=12;
    for (NSDictionary *row in model[@"rows"]) {
        UIButton *button=WA2Button(row[@"title"],nil,row[@"action"]); button.enabled=[row[@"enabled"] boolValue];
        [self.controls addArrangedSubview:button];
    }
    self.caption=WA2Caption(@"",17,NSTextAlignmentCenter);
    self.caption.backgroundColor=[UIColor.blackColor colorWithAlphaComponent:0.75];
    self.caption.textContainerInset=UIEdgeInsetsMake(6,8,6,8);
    [self addSubview:self.caption]; [self addSubview:self.controls]; return self;
}
- (UIView *)viewForZoomingInScrollView:(UIScrollView *)scroll { return self.image; }
- (void)resetZoom { [self.zoom setZoomScale:1 animated:WA2MotionEnabled()]; }
- (void)layoutSubviews {
    [super layoutSubviews]; CGFloat width=self.bounds.size.width, height=self.bounds.size.height;
    self.controls.frame=CGRectMake(16,height-56,width-32,44);
    self.zoom.frame=CGRectMake(0,0,width,MAX(1,height-68));
    if (!CGSizeEqualToSize(self.lastSize,self.zoom.bounds.size)) {
        self.lastSize=self.zoom.bounds.size; self.zoom.zoomScale=1;
        self.image.frame=(CGRect){CGPointZero,self.zoom.bounds.size}; self.zoom.contentSize=self.zoom.bounds.size;
    }
    CGFloat captionHeight=MIN(MAX(44,[self.caption sizeThatFits:CGSizeMake(width-32,CGFLOAT_MAX)].height),self.zoom.bounds.size.height*0.45);
    self.caption.frame=CGRectMake(16,CGRectGetMaxY(self.zoom.frame)-captionHeight-8,width-32,captionHeight);
    self.caption.hidden=!self.caption.text.length;
}
@end
