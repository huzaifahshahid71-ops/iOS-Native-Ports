#import <UIKit/UIKit.h>
#import <GameController/GameController.h>
#include <SDL3/SDL.h>
#include <rex/cvar.h>
#include <rex/logging.h>
#include "mobile_ui.h"
#include <algorithm>
#include <atomic>
#include <cmath>
#include <string>
#include <functional>

namespace {
NSUserDefaults* Prefs() { return NSUserDefaults.standardUserDefaults; }
void Defaults() {
 [Prefs() registerDefaults:@{@"eot.scale":@1,@"eot.af":@4,@"eot.vsync":@YES,@"eot.fit":@YES,@"eot.rate":@30,@"eot.touch":@YES,@"eot.opacity":@0.62,@"eot.fps":@YES}];
}
UIWindow* GameWindow() {
 for(UIScene* scene in UIApplication.sharedApplication.connectedScenes)
  if([scene isKindOfClass:UIWindowScene.class])
   for(UIWindow* w in ((UIWindowScene*)scene).windows)
    if(w.isKeyWindow && w.rootViewController) return w;
 return nil;
}
UIViewController* Presenter() { auto c=GameWindow().rootViewController; while(c.presentedViewController)c=c.presentedViewController;return c; }
void ApplyFlag(const char* n,const std::string& requested) {
 const bool ok=rex::cvar::SetFlagByName(n,requested);
 const auto actual=rex::cvar::GetFlagByName(n);
 if(ok) REXLOG_INFO("iOS graphics setting: {} requested={} registry={}",n,requested,actual);
 else REXLOG_WARN("iOS graphics setting rejected: {} requested={} registry={}",n,requested,actual);
}
void Flag(const char* n, NSInteger v) { ApplyFlag(n,std::to_string(v)); }
void BoolFlag(const char* n, BOOL v) { ApplyFlag(n,v?"true":"false"); }
void Later(std::function<void()> f) { dispatch_after(dispatch_time(DISPATCH_TIME_NOW,350*NSEC_PER_MSEC),dispatch_get_main_queue(),^{f();}); }
SDL_Joystick* pad=nullptr;
SDL_JoystickID padID=0;
void Axis(int a,Sint16 v){ if(pad && !SDL_SetJoystickVirtualAxis(pad,a,v)) REXLOG_WARN("Touch axis {}: {}",a,SDL_GetError()); }
void Button(int b,bool v){if(pad) SDL_SetJoystickVirtualButton(pad,b,v);}
void ClearPad(){
 if(!pad)return;
 for(int b=0;b<15;b++)Button(b,false);
 for(int a=0;a<6;a++)Axis(a,a>=4?SDL_JOYSTICK_AXIS_MIN:0);
 SDL_UpdateJoysticks();
}
bool EnsurePad() {
 if(pad)return true;
 SDL_VirtualJoystickDesc d{}; SDL_INIT_INTERFACE(&d);
 d.type=SDL_JOYSTICK_TYPE_GAMEPAD;d.naxes=6;d.nbuttons=15;d.axis_mask=0x3f;d.button_mask=0x7fff;d.name="Edge of Time Touch Controller";
 padID=SDL_AttachVirtualJoystick(&d);
 if(!padID){REXLOG_ERROR("iOS virtual controller attach: {}",SDL_GetError());return false;}
 pad=SDL_OpenJoystick(padID);
 if(!pad){SDL_DetachVirtualJoystick(padID);padID=0;REXLOG_ERROR("iOS virtual controller open: {}",SDL_GetError());return false;}
 ClearPad();SDL_UpdateJoysticks();
 REXLOG_INFO("iOS virtual controller attached: {}",padID);
 return true;
}
}
static void TouchActivity(UIView* control, bool held);
@interface EOTStick : UIControl
@property(nonatomic) int axis;
@property(nonatomic,strong) UIView* knob;
@end
@implementation EOTStick
-(instancetype)initWithAxis:(int)axis {
 if((self=[super initWithFrame:CGRectZero])){
  self.axis=axis;self.backgroundColor=[UIColor colorWithWhite:0.08 alpha:0.45];self.layer.borderColor=[UIColor colorWithWhite:1 alpha:0.65].CGColor;self.layer.borderWidth=1.5;
  self.knob=[UIView new];self.knob.userInteractionEnabled=NO;self.knob.backgroundColor=[UIColor colorWithWhite:0.8 alpha:0.7];[self addSubview:self.knob];
  self.accessibilityLabel=axis==0?@"Left analog stick":@"Right analog stick";
 }return self;
}
-(void)layoutSubviews{[super layoutSubviews];CGFloat d=MIN(self.bounds.size.width,self.bounds.size.height);self.layer.cornerRadius=d/2;self.knob.bounds=CGRectMake(0,0,d*.44,d*.44);self.knob.layer.cornerRadius=d*.22;self.knob.center=CGPointMake(d/2,d/2);}
-(void)move:(UITouch*)t {
 if(!EnsurePad())return;
 CGPoint q=[t locationInView:self];CGFloat r=MAX(1,self.bounds.size.width*.40);double x=(q.x-CGRectGetMidX(self.bounds))/r,y=(q.y-CGRectGetMidY(self.bounds))/r;double l=std::hypot(x,y);if(l>1){x/=l;y/=l;}
 self.knob.center=CGPointMake(CGRectGetMidX(self.bounds)+x*r,CGRectGetMidY(self.bounds)+y*r);
 Axis(self.axis,Sint16(x*32767));Axis(self.axis+1,Sint16(y*32767));SDL_UpdateJoysticks();
}
-(void)touchesBegan:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event{TouchActivity(self,true);[self move:touches.anyObject];}
-(void)touchesMoved:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event{TouchActivity(self,true);[self move:touches.anyObject];}
-(void)touchesEnded:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event{[self reset];TouchActivity(self,false);}
-(void)touchesCancelled:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event{[self reset];TouchActivity(self,false);}
-(void)reset{Axis(self.axis,0);Axis(self.axis+1,0);SDL_UpdateJoysticks();self.knob.center=CGPointMake(CGRectGetMidX(self.bounds),CGRectGetMidY(self.bounds));}
-(void)endTracking:(UITouch*)touch withEvent:(UIEvent*)event{[self reset];TouchActivity(self,false);}
-(void)cancelTrackingWithEvent:(UIEvent*)event{[self reset];}
@end
@interface EOTOverlay : UIView
@property(nonatomic,strong) NSMutableArray<UIView*>* controls;
@property(nonatomic,strong) UIButton* gear;
@property(nonatomic,strong) NSTimer* idleTimer;
@property(nonatomic,strong) NSTimer* fpsTimer;
@property(nonatomic,strong) NSMutableSet<UIView*>* heldControls;
@property(nonatomic) BOOL controlsHidden;
@property(nonatomic) uint64_t lastFrame;
@property(nonatomic) CFTimeInterval lastSample;
-(void)activity:(UIView*)control held:(BOOL)held;
-(void)idleExpired;
-(void)stopTimers;
-(void)updateFPS;
@property(nonatomic,strong) UILabel* status;
-(void)refresh;
@end
static EOTOverlay* overlay;
static std::function<uint64_t()> frameCounter;
static void TouchActivity(UIView* control,bool held){[overlay activity:control held:held];}
static void Refresh(){[overlay refresh];}
@interface EOTSettings : UIView
@property(nonatomic) BOOL running;
@property(nonatomic,strong) UIStackView* stack;
@property(nonatomic,strong) UILabel* controllerStatus;
@property(nonatomic,strong) UIScrollView* scroll;
@property(nonatomic,strong) UILabel* controllerHeading;
-(void)scrollToControllers;
-(instancetype)initWithFrame:(CGRect)frame running:(BOOL)running done:(std::function<void()>)done;
@end
static EOTSettings* settingsPanel;
static UILabel* Label(NSString* text,CGFloat size,BOOL bold){
 UILabel* l=[UILabel new];l.text=text;l.textColor=UIColor.whiteColor;l.font=[UIFont systemFontOfSize:size weight:bold?UIFontWeightSemibold:UIFontWeightRegular];l.numberOfLines=0;return l;
}
@implementation EOTSettings {
 std::function<void()> completion;
}
-(void)section:(NSString*)title {
 UILabel* l=Label(title,13,YES);l.textColor=[UIColor colorWithRed:.43 green:.75 blue:1 alpha:1];[self.stack addArrangedSubview:l];
}
-(UIStackView*)row:(NSString*)title {
 UIStackView* r=[UIStackView new];r.axis=UILayoutConstraintAxisHorizontal;r.alignment=UIStackViewAlignmentCenter;r.spacing=12;
 UILabel* l=Label(title,15,YES);[l setContentHuggingPriority:UILayoutPriorityDefaultLow forAxis:UILayoutConstraintAxisHorizontal];[r addArrangedSubview:l];[self.stack addArrangedSubview:r];[r.heightAnchor constraintGreaterThanOrEqualToConstant:42].active=YES;return r;
}
-(void)choice:(NSString*)title key:(NSString*)key labels:(NSArray*)labels values:(NSArray*)values {
 UISegmentedControl* control=[[UISegmentedControl alloc]initWithItems:labels];control.accessibilityIdentifier=key;control.selectedSegmentIndex=[values indexOfObject:[Prefs() objectForKey:key]];if(control.selectedSegmentIndex<0 || control.selectedSegmentIndex>=labels.count)control.selectedSegmentIndex=0;
 [control setContentHuggingPriority:UILayoutPriorityRequired forAxis:UILayoutConstraintAxisHorizontal];[control.widthAnchor constraintGreaterThanOrEqualToConstant:170].active=YES;
 __weak UISegmentedControl* weakControl=control;
 [control addAction:[UIAction actionWithHandler:^(__kindof UIAction* a){auto c=weakControl;if(c && c.selectedSegmentIndex>=0){[Prefs() setObject:values[c.selectedSegmentIndex] forKey:key];Refresh();}}] forControlEvents:UIControlEventValueChanged];
 [[self row:title] addArrangedSubview:control];
}
-(void)toggle:(NSString*)title key:(NSString*)key {
 UISwitch* c=[UISwitch new];c.accessibilityIdentifier=key;c.on=[Prefs() boolForKey:key];
 __weak UISwitch* weakSwitch=c;
 [c addAction:[UIAction actionWithHandler:^(__kindof UIAction* a){[Prefs() setBool:weakSwitch.on forKey:key];Refresh();}] forControlEvents:UIControlEventValueChanged];[[self row:title] addArrangedSubview:c];
}
-(UIButton*)action:(NSString*)title handler:(void(^)(void))handler {
 UIButton* b=[UIButton buttonWithType:UIButtonTypeSystem];UIButtonConfiguration* cfg=[UIButtonConfiguration tintedButtonConfiguration];cfg.title=title;cfg.baseForegroundColor=UIColor.whiteColor;cfg.baseBackgroundColor=[UIColor colorWithRed:.13 green:.45 blue:.85 alpha:1];b.configuration=cfg;
 [b addAction:[UIAction actionWithHandler:^(__kindof UIAction* a){handler();}] forControlEvents:UIControlEventTouchUpInside];[b.heightAnchor constraintGreaterThanOrEqualToConstant:42].active=YES;return b;
}
-(void)refreshControllers {
 NSMutableArray* names=[NSMutableArray array];for(GCController* c in GCController.controllers)[names addObject:c.vendorName?:@"Game controller"];
 self.controllerStatus.text=names.count?[NSString stringWithFormat:@"Connected: %@",[names componentsJoinedByString:@", "]]:@"No physical controller connected. Pair it in iOS Settings › Bluetooth, then return here.";
}
-(instancetype)initWithFrame:(CGRect)frame running:(BOOL)running done:(std::function<void()>)done {
 if((self=[super initWithFrame:frame])){
  self.running=running;completion=std::move(done);self.accessibilityIdentifier=@"eot.settings";self.backgroundColor=[UIColor colorWithWhite:.02 alpha:.96];self.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;self.overrideUserInterfaceStyle=UIUserInterfaceStyleDark;
  UIView* card=[UIView new];card.translatesAutoresizingMaskIntoConstraints=NO;[self addSubview:card];
  auto safe=self.safeAreaLayoutGuide;[NSLayoutConstraint activateConstraints:@[[card.leadingAnchor constraintEqualToAnchor:safe.leadingAnchor constant:18],[card.trailingAnchor constraintEqualToAnchor:safe.trailingAnchor constant:-18],[card.topAnchor constraintEqualToAnchor:safe.topAnchor constant:8],[card.bottomAnchor constraintEqualToAnchor:safe.bottomAnchor constant:-8]]];
  UIStackView* header=[UIStackView new];header.axis=UILayoutConstraintAxisHorizontal;header.alignment=UIStackViewAlignmentCenter;header.spacing=12;header.translatesAutoresizingMaskIntoConstraints=NO;[card addSubview:header];
  [header addArrangedSubview:Label(@"Settings",24,YES)];
  __weak EOTSettings* weakSelf=self;
  UIButton* doneButton=[self action:@"Done" handler:^{[weakSelf closePanel];}];doneButton.accessibilityIdentifier=@"eot.done";[doneButton.widthAnchor constraintEqualToConstant:100].active=YES;[header addArrangedSubview:doneButton];
  UIScrollView* scroll=[UIScrollView new];self.scroll=scroll;scroll.translatesAutoresizingMaskIntoConstraints=NO;scroll.alwaysBounceVertical=YES;scroll.delaysContentTouches=NO;[card addSubview:scroll];
  [NSLayoutConstraint activateConstraints:@[[header.topAnchor constraintEqualToAnchor:card.topAnchor],[header.leadingAnchor constraintEqualToAnchor:card.leadingAnchor],[header.trailingAnchor constraintEqualToAnchor:card.trailingAnchor],[scroll.topAnchor constraintEqualToAnchor:header.bottomAnchor constant:8],[scroll.leadingAnchor constraintEqualToAnchor:card.leadingAnchor],[scroll.trailingAnchor constraintEqualToAnchor:card.trailingAnchor],[scroll.bottomAnchor constraintEqualToAnchor:card.bottomAnchor]]];
  self.stack=[UIStackView new];self.stack.axis=UILayoutConstraintAxisVertical;self.stack.spacing=7;self.stack.translatesAutoresizingMaskIntoConstraints=NO;[scroll addSubview:self.stack];
  [NSLayoutConstraint activateConstraints:@[[self.stack.topAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.topAnchor],[self.stack.bottomAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.bottomAnchor],[self.stack.leadingAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.leadingAnchor],[self.stack.trailingAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.trailingAnchor],[self.stack.widthAnchor constraintEqualToAnchor:scroll.frameLayoutGuide.widthAnchor]]];
  [self section:@"GRAPHICS"];
  UILabel* note=Label(@"Graphics changes made during gameplay require relaunch. Before Play, settings are applied at game startup. Native and 720p are recommended for testing; FPS is a cap, not a guarantee.",12,NO);note.textColor=UIColor.lightGrayColor;[self.stack addArrangedSubview:note];
  [self choice:@"Resolution" key:@"eot.scale" labels:@[@"Native",@"720p"] values:@[@1,@2]];
  [self choice:@"Frame rate target" key:@"eot.rate" labels:@[@"30",@"60"] values:@[@30,@60]];
  [self choice:@"Texture filtering" key:@"eot.af" labels:@[@"Off",@"2×",@"4×",@"8×",@"16×"] values:@[@1,@2,@4,@8,@16]];
  [self toggle:@"VSync" key:@"eot.vsync"];
  [self toggle:@"Show FPS" key:@"eot.fps"];
  [self choice:@"Display" key:@"eot.fit" labels:@[@"16:9",@"Auto"] values:@[@YES,@NO]];
  [self section:@"TOUCH CONTROLLER"];
  [self toggle:@"Show virtual controls" key:@"eot.touch"];
  [self choice:@"Opacity" key:@"eot.opacity" labels:@[@"35%",@"62%",@"90%"] values:@[@.35,@.62,@.9]];
  [self section:@"EXTERNAL CONTROLLERS"];self.controllerHeading=(UILabel*)self.stack.arrangedSubviews.lastObject;
  self.controllerStatus=Label(@"",14,NO);[self.stack addArrangedSubview:self.controllerStatus];[self refreshControllers];
  [self.stack addArrangedSubview:[self action:@"Scan / refresh controllers" handler:^{[weakSelf refreshControllers];[GCController startWirelessControllerDiscoveryWithCompletionHandler:^{dispatch_async(dispatch_get_main_queue(),^{[weakSelf refreshControllers];});}];}]];
  [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(refreshControllers) name:GCControllerDidConnectNotification object:nil];
  [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(refreshControllers) name:GCControllerDidDisconnectNotification object:nil];
  [self.stack addArrangedSubview:[self action:@"Reset defaults" handler:^{EOTSettings* old=weakSelf;if(!old)return;for(NSString* key in @[@"eot.scale",@"eot.rate",@"eot.af",@"eot.vsync",@"eot.fit",@"eot.touch",@"eot.opacity",@"eot.fps"])[Prefs() removeObjectForKey:key];Defaults();Refresh();UIView* root=old.superview;auto next=[[EOTSettings alloc]initWithFrame:root.bounds running:old.running done:old->completion];[old removeFromSuperview];settingsPanel=next;[root addSubview:next];}]];
 }return self;
}
-(void)scrollToControllers {
 [self layoutIfNeeded];CGRect r=[self.controllerHeading convertRect:self.controllerHeading.bounds toView:self.scroll];[self.scroll scrollRectToVisible:CGRectMake(r.origin.x,r.origin.y,r.size.width,MIN(self.scroll.bounds.size.height,self.scroll.contentSize.height-r.origin.y)) animated:NO];
}
-(void)closePanel {
 [GCController stopWirelessControllerDiscovery];auto done=std::move(completion);[self removeFromSuperview];settingsPanel=nil;Refresh();if(done)done();
}
@end
static void ShowMenu(bool running,std::function<void()> done){
 Defaults();ClearPad();auto root=GameWindow().rootViewController.view;
 if(!root || settingsPanel)return;
 settingsPanel=[[EOTSettings alloc]initWithFrame:root.bounds running:running done:std::move(done)];[root addSubview:settingsPanel];[root bringSubviewToFront:settingsPanel];
}
@implementation EOTOverlay
-(instancetype)initWithFrame:(CGRect)frame {
 if((self=[super initWithFrame:frame])){
  self.backgroundColor=UIColor.clearColor;self.multipleTouchEnabled=YES;self.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;self.controls=[NSMutableArray array];self.heldControls=[NSMutableSet set];
  NSArray* titles=@[@"LB",@"LT",@"RB",@"RT",@"↑",@"↓",@"←",@"→",@"Y",@"A",@"X",@"B",@"VIEW",@"MENU",@"L3",@"R3"];
  const int tags[]={9,104,10,105,11,12,13,14,3,0,2,1,4,6,7,8};
  for(NSUInteger i=0;i<titles.count;i++){
   UIButton* b=[UIButton buttonWithType:UIButtonTypeCustom];b.tag=tags[i];[b setTitle:titles[i] forState:UIControlStateNormal];b.titleLabel.font=[UIFont systemFontOfSize:15 weight:UIFontWeightBold];b.backgroundColor=[UIColor colorWithWhite:0.08 alpha:0.68];b.layer.borderWidth=1;b.layer.borderColor=[UIColor colorWithWhite:1 alpha:0.55].CGColor;
   [b addTarget:self action:@selector(down:) forControlEvents:UIControlEventTouchDown|UIControlEventTouchDragEnter];
   [b addTarget:self action:@selector(up:) forControlEvents:UIControlEventTouchUpInside|UIControlEventTouchUpOutside|UIControlEventTouchCancel|UIControlEventTouchDragExit];
   [self.controls addObject:b];[self addSubview:b];
  }
  for(int a:{0,2}){auto stick=[[EOTStick alloc]initWithAxis:a];[self.controls addObject:stick];[self addSubview:stick];}
  self.gear=[UIButton buttonWithType:UIButtonTypeSystem];[self.gear setImage:[UIImage systemImageNamed:@"gearshape.fill"] forState:UIControlStateNormal];self.gear.tintColor=UIColor.whiteColor;self.gear.backgroundColor=UIColor.clearColor;self.gear.alpha=.48;self.gear.accessibilityLabel=@"Settings";self.gear.accessibilityIdentifier=@"eot.gear";
  [self.gear addTarget:self action:@selector(settings) forControlEvents:UIControlEventTouchUpInside];[self addSubview:self.gear];
  self.status=[UILabel new];self.status.accessibilityIdentifier=@"eot.fps.label";self.status.text=@"— FPS";self.status.textAlignment=NSTextAlignmentCenter;self.status.font=[UIFont monospacedDigitSystemFontOfSize:14 weight:UIFontWeightSemibold];self.status.textColor=UIColor.whiteColor;self.status.backgroundColor=[UIColor colorWithWhite:0 alpha:.38];self.status.layer.cornerRadius=7;self.status.clipsToBounds=YES;self.status.userInteractionEnabled=NO;[self addSubview:self.status];
  self.fpsTimer=[NSTimer timerWithTimeInterval:.5 target:self selector:@selector(updateFPS) userInfo:nil repeats:YES];[NSRunLoop.mainRunLoop addTimer:self.fpsTimer forMode:NSRunLoopCommonModes];
  [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(inactive) name:UIApplicationWillResignActiveNotification object:nil];
  [self refresh];
 }return self;
}
-(void)down:(UIButton*)b{[self activity:b held:YES];if(!EnsurePad())return;if(b.tag>=100)Axis(int(b.tag-100),SDL_JOYSTICK_AXIS_MAX);else Button(int(b.tag),true);SDL_UpdateJoysticks();b.backgroundColor=[UIColor colorWithWhite:0.65 alpha:0.8];}
-(void)up:(UIButton*)b{[self activity:b held:NO];if(b.tag>=100)Axis(int(b.tag-100),SDL_JOYSTICK_AXIS_MIN);else Button(int(b.tag),false);SDL_UpdateJoysticks();b.backgroundColor=[UIColor colorWithWhite:0.08 alpha:0.68];}
-(void)inactive{ClearPad();[self.heldControls removeAllObjects];for(UIView* v in self.controls)if([v isKindOfClass:EOTStick.class])[(EOTStick*)v reset];[self armIdle];}
-(void)settings{[self inactive];[self.idleTimer invalidate];self.idleTimer=nil;ShowMenu(true,[]{});}
-(void)armIdle{
 [self.idleTimer invalidate];self.idleTimer=nil;
 if(![Prefs() boolForKey:@"eot.touch"] || self.heldControls.count)return;
 self.idleTimer=[NSTimer timerWithTimeInterval:5.0 target:self selector:@selector(idleExpired) userInfo:nil repeats:NO];
 [NSRunLoop.mainRunLoop addTimer:self.idleTimer forMode:NSRunLoopCommonModes];
}
-(void)idleExpired{
 self.idleTimer=nil;if(self.heldControls.count)return;
 ClearPad();self.controlsHidden=YES;for(UIView* v in self.controls)v.hidden=YES;
}
-(void)activity:(UIView*)control held:(BOOL)held{
 if(![Prefs() boolForKey:@"eot.touch"])return;
 if(control){if(held)[self.heldControls addObject:control];else [self.heldControls removeObject:control];}
 self.controlsHidden=NO;for(UIView* v in self.controls)v.hidden=NO;
 [self armIdle];
}
-(void)refresh{
 Defaults();BOOL show=[Prefs() boolForKey:@"eot.touch"];
 if(show)EnsurePad();else {ClearPad();[self.heldControls removeAllObjects];}
 self.controlsHidden=!show;
 CGFloat alpha=[Prefs() doubleForKey:@"eot.opacity"];for(UIView* v in self.controls){v.hidden=!show;v.alpha=alpha;}
 self.status.hidden=![Prefs() boolForKey:@"eot.fps"];[self armIdle];
}
-(void)updateFPS{
 if(!frameCounter){self.status.text=@"— FPS";return;}
 uint64_t now=frameCounter();CFTimeInterval t=NSProcessInfo.processInfo.systemUptime;
 if(self.lastSample>0 && t>self.lastSample && now>=self.lastFrame){
  double fps=double(now-self.lastFrame)/(t-self.lastSample);self.status.text=[NSString stringWithFormat:@"%.0f FPS",fps];
 }
 self.lastFrame=now;self.lastSample=t;
}
-(void)stopTimers{[self.idleTimer invalidate];[self.fpsTimer invalidate];self.idleTimer=nil;self.fpsTimer=nil;ClearPad();}
-(UIView*)hitTest:(CGPoint)p withEvent:(UIEvent*)event{
 UIView* hit=[super hitTest:p withEvent:event];
 if(hit==self && ![Prefs() boolForKey:@"eot.touch"])return nil;
 return hit;
}
-(void)touchesBegan:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event{[self activity:self held:YES];}
-(void)touchesEnded:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event{[self activity:self held:NO];}
-(void)touchesCancelled:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event{[self activity:self held:NO];}
-(void)layoutSubviews {
 [super layoutSubviews];CGRect b=UIEdgeInsetsInsetRect(self.bounds,self.safeAreaInsets);CGFloat w=b.size.width,h=b.size.height,x=b.origin.x,y=b.origin.y;
 CGFloat d=std::clamp(h*.112,32.,48.),s=std::clamp(h*.225,72.,102.),m=8;
 auto put=^(int i,CGFloat cx,CGFloat cy,CGFloat ww,CGFloat hh){UIView* v=self.controls[i];v.frame=CGRectMake(cx-ww/2,cy-hh/2,ww,hh);v.layer.cornerRadius=MIN(ww,hh)/2;};
 CGFloat lx=x+m+d*1.5,rx=x+w-m-d*1.5,cy=y+h*.34;
 put(0,x+m+d*.7,y+m+d*.5,d*1.35,d*.78);put(1,x+m+d*2.15,y+m+d*.5,d*1.35,d*.78);
 put(2,x+w-m-48-d*.7,y+m+d*.5,d*1.35,d*.78);put(3,x+w-m-48-d*2.15,y+m+d*.5,d*1.35,d*.78);
 put(4,lx,cy-d,d,d);put(5,lx,cy+d,d,d);put(6,lx-d,cy,d,d);put(7,lx+d,cy,d,d);
 put(8,rx,cy-d,d,d);put(9,rx,cy+d,d,d);put(10,rx-d,cy,d,d);put(11,rx+d,cy,d,d);
 put(12,x+w/2-d,y+h-m-d*.45,d*1.65,d*.72);put(13,x+w/2+d,y+h-m-d*.45,d*1.65,d*.72);
 put(14,x+m+d*.55,y+h-m-d*.5,d,d*.78);put(15,x+w-m-d*.55,y+h-m-d*.5,d,d*.78);
 put(16,x+m+d+s*.5,y+h-m-s*.5,s,s);put(17,x+w-m-d-s*.5,y+h-m-s*.5,s,s);
 self.gear.frame=CGRectMake(x+w-44,y+m,44,44);
 self.status.frame=CGRectMake(x+w/2-42,y+m,84,26);
}
@end
namespace ios_mobile {
static std::atomic<uint64_t> presentedFrames{0};
void CountPresentedFrame(){presentedFrames.fetch_add(1,std::memory_order_relaxed);}
uint64_t ReadPresentedFrames(){return presentedFrames.load(std::memory_order_relaxed);}
void ApplySettings(){
 Defaults();
 ApplyFlag("eot_resolution",[Prefs() integerForKey:@"eot.scale"]==2?"720p":"native");
 Flag("eot_fps_limit",[Prefs() integerForKey:@"eot.rate"]);
 Flag("eot_anisotropy",[Prefs() integerForKey:@"eot.af"]);
 BoolFlag("eot_vsync",[Prefs() boolForKey:@"eot.vsync"]);
 ApplyFlag("eot_aspect_ratio",[Prefs() boolForKey:@"eot.fit"]?"16:9":"auto");
 BoolFlag("fullscreen",YES);BoolFlag("mnk_mode",NO);BoolFlag("mnk_mouse",NO);
}
void LockLandscape(){
 SDL_SetHint(SDL_HINT_ORIENTATIONS,"LandscapeLeft LandscapeRight");
 auto w=GameWindow();auto c=w.rootViewController;if(!c)return;
 [c setNeedsUpdateOfSupportedInterfaceOrientations];
 if(w.windowScene && UIInterfaceOrientationIsPortrait(w.windowScene.interfaceOrientation)){
  auto prefs=[[UIWindowSceneGeometryPreferencesIOS alloc]initWithInterfaceOrientations:UIInterfaceOrientationMaskLandscape];
  [w.windowScene requestGeometryUpdateWithPreferences:prefs errorHandler:^(NSError* e){REXLOG_WARN("iOS landscape request: {}",e.localizedDescription.UTF8String);}];
 }
}
void ShowSettings(bool running,std::function<void()> done){ShowMenu(running,std::move(done));}
void ShowControllers(bool running,std::function<void()> done){ShowMenu(running,std::move(done));[settingsPanel scrollToControllers];}
void SetFrameCounter(std::function<uint64_t()> counter){frameCounter=std::move(counter);}
void StopControls(){frameCounter={};[overlay stopTimers];[overlay removeFromSuperview];overlay=nil;}
void InstallControls(){
 dispatch_async(dispatch_get_main_queue(),^{
  LockLandscape();auto root=GameWindow().rootViewController.view;
  if(!root){REXLOG_WARN("iOS controls: no root view");return;}
  if(!overlay){overlay=[[EOTOverlay alloc]initWithFrame:root.bounds];[root addSubview:overlay];}
  [root bringSubviewToFront:overlay];[overlay refresh];
 });
}
}
