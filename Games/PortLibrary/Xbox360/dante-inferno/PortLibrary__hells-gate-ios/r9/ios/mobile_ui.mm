#import <UIKit/UIKit.h>
#import <GameController/GameController.h>
#include <SDL3/SDL.h>
#include <rex/cvar.h>
#include <rex/logging.h>
#include "mobile_ui.h"
#include <algorithm>
#include <cmath>
#include <string>
#include <functional>

namespace {
NSUserDefaults* Prefs() { return NSUserDefaults.standardUserDefaults; }
void Defaults() {
 [Prefs() registerDefaults:@{@"hg.scale":@1,@"hg.af":@3,@"hg.vsync":@YES,@"hg.fit":@YES,@"hg.rate":@60,@"hg.touch":@YES,@"hg.opacity":@0.62}];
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
 d.type=SDL_JOYSTICK_TYPE_GAMEPAD;d.naxes=6;d.nbuttons=15;d.axis_mask=0x3f;d.button_mask=0x7fff;d.name="Hell's Gate Touch Controller";
 padID=SDL_AttachVirtualJoystick(&d);
 if(!padID){REXLOG_ERROR("iOS virtual controller attach: {}",SDL_GetError());return false;}
 pad=SDL_OpenJoystick(padID);
 if(!pad){SDL_DetachVirtualJoystick(padID);padID=0;REXLOG_ERROR("iOS virtual controller open: {}",SDL_GetError());return false;}
 ClearPad();SDL_UpdateJoysticks();
 REXLOG_INFO("iOS virtual controller attached: {}",padID);
 return true;
}
}
@interface HGStick : UIControl
@property(nonatomic) int axis;
@property(nonatomic,strong) UIView* knob;
@end
@implementation HGStick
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
-(void)touchesBegan:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event{[self move:touches.anyObject];}
-(void)touchesMoved:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event{[self move:touches.anyObject];}
-(void)touchesEnded:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event{[self reset];}
-(void)touchesCancelled:(NSSet<UITouch*>*)touches withEvent:(UIEvent*)event{[self reset];}
-(void)reset{Axis(self.axis,0);Axis(self.axis+1,0);SDL_UpdateJoysticks();self.knob.center=CGPointMake(CGRectGetMidX(self.bounds),CGRectGetMidY(self.bounds));}
-(void)endTracking:(UITouch*)touch withEvent:(UIEvent*)event{[self reset];}
-(void)cancelTrackingWithEvent:(UIEvent*)event{[self reset];}
@end
@interface HGOverlay : UIView
@property(nonatomic,strong) NSMutableArray<UIView*>* controls;
@property(nonatomic,strong) UIButton* gear;
@property(nonatomic,strong) UIButton* hideButton;
@property(nonatomic,strong) UILabel* status;
-(void)refresh;
@end
static HGOverlay* overlay;
static void Refresh(){[overlay refresh];}
@interface HGSettings : UIView
@property(nonatomic) BOOL running;
@property(nonatomic,strong) UIStackView* stack;
@property(nonatomic,strong) UILabel* controllerStatus;
@property(nonatomic,strong) UIScrollView* scroll;
@property(nonatomic,strong) UILabel* controllerHeading;
-(void)scrollToControllers;
-(instancetype)initWithFrame:(CGRect)frame running:(BOOL)running done:(std::function<void()>)done;
@end
static HGSettings* settingsPanel;
static UILabel* Label(NSString* text,CGFloat size,BOOL bold){
 UILabel* l=[UILabel new];l.text=text;l.textColor=UIColor.whiteColor;l.font=[UIFont systemFontOfSize:size weight:bold?UIFontWeightSemibold:UIFontWeightRegular];l.numberOfLines=0;return l;
}
@implementation HGSettings {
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
  self.running=running;completion=std::move(done);self.accessibilityIdentifier=@"hg.settings";self.backgroundColor=[UIColor colorWithWhite:.02 alpha:.96];self.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;self.overrideUserInterfaceStyle=UIUserInterfaceStyleDark;
  UIView* card=[UIView new];card.translatesAutoresizingMaskIntoConstraints=NO;[self addSubview:card];
  auto safe=self.safeAreaLayoutGuide;[NSLayoutConstraint activateConstraints:@[[card.leadingAnchor constraintEqualToAnchor:safe.leadingAnchor constant:18],[card.trailingAnchor constraintEqualToAnchor:safe.trailingAnchor constant:-18],[card.topAnchor constraintEqualToAnchor:safe.topAnchor constant:8],[card.bottomAnchor constraintEqualToAnchor:safe.bottomAnchor constant:-8]]];
  UIStackView* header=[UIStackView new];header.axis=UILayoutConstraintAxisHorizontal;header.alignment=UIStackViewAlignmentCenter;header.spacing=12;header.translatesAutoresizingMaskIntoConstraints=NO;[card addSubview:header];
  [header addArrangedSubview:Label(@"Settings",24,YES)];
  __weak HGSettings* weakSelf=self;
  UIButton* doneButton=[self action:@"Done" handler:^{[weakSelf closePanel];}];doneButton.accessibilityIdentifier=@"hg.done";[doneButton.widthAnchor constraintEqualToConstant:100].active=YES;[header addArrangedSubview:doneButton];
  UIScrollView* scroll=[UIScrollView new];self.scroll=scroll;scroll.translatesAutoresizingMaskIntoConstraints=NO;scroll.alwaysBounceVertical=YES;scroll.delaysContentTouches=NO;[card addSubview:scroll];
  [NSLayoutConstraint activateConstraints:@[[header.topAnchor constraintEqualToAnchor:card.topAnchor],[header.leadingAnchor constraintEqualToAnchor:card.leadingAnchor],[header.trailingAnchor constraintEqualToAnchor:card.trailingAnchor],[scroll.topAnchor constraintEqualToAnchor:header.bottomAnchor constant:8],[scroll.leadingAnchor constraintEqualToAnchor:card.leadingAnchor],[scroll.trailingAnchor constraintEqualToAnchor:card.trailingAnchor],[scroll.bottomAnchor constraintEqualToAnchor:card.bottomAnchor]]];
  self.stack=[UIStackView new];self.stack.axis=UILayoutConstraintAxisVertical;self.stack.spacing=7;self.stack.translatesAutoresizingMaskIntoConstraints=NO;[scroll addSubview:self.stack];
  [NSLayoutConstraint activateConstraints:@[[self.stack.topAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.topAnchor],[self.stack.bottomAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.bottomAnchor],[self.stack.leadingAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.leadingAnchor],[self.stack.trailingAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.trailingAnchor],[self.stack.widthAnchor constraintEqualToAnchor:scroll.frameLayoutGuide.widthAnchor]]];
  [self section:@"GRAPHICS"];
  UILabel* note=Label(@"Graphics changes made during gameplay require relaunch. Before Play, settings are applied at game startup. 1440p scaling is experimental; FPS is a target, not a guarantee.",12,NO);note.textColor=UIColor.lightGrayColor;[self.stack addArrangedSubview:note];
  [self choice:@"Resolution" key:@"hg.scale" labels:@[@"720p",@"1440p*"] values:@[@1,@2]];
  [self choice:@"Frame rate target" key:@"hg.rate" labels:@[@"30",@"60"] values:@[@30,@60]];
  [self choice:@"Texture filtering" key:@"hg.af" labels:@[@"Off",@"2×",@"4×",@"8×",@"16×"] values:@[@0,@2,@3,@4,@5]];
  [self toggle:@"VSync" key:@"hg.vsync"];
  [self choice:@"Display" key:@"hg.fit" labels:@[@"Fit",@"Stretch"] values:@[@YES,@NO]];
  [self section:@"TOUCH CONTROLLER"];
  [self toggle:@"Show virtual controls" key:@"hg.touch"];
  [self choice:@"Opacity" key:@"hg.opacity" labels:@[@"35%",@"62%",@"90%"] values:@[@.35,@.62,@.9]];
  [self section:@"EXTERNAL CONTROLLERS"];self.controllerHeading=(UILabel*)self.stack.arrangedSubviews.lastObject;
  self.controllerStatus=Label(@"",14,NO);[self.stack addArrangedSubview:self.controllerStatus];[self refreshControllers];
  [self.stack addArrangedSubview:[self action:@"Scan / refresh controllers" handler:^{[weakSelf refreshControllers];[GCController startWirelessControllerDiscoveryWithCompletionHandler:^{dispatch_async(dispatch_get_main_queue(),^{[weakSelf refreshControllers];});}];}]];
  [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(refreshControllers) name:GCControllerDidConnectNotification object:nil];
  [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(refreshControllers) name:GCControllerDidDisconnectNotification object:nil];
  [self.stack addArrangedSubview:[self action:@"Reset defaults" handler:^{HGSettings* old=weakSelf;if(!old)return;for(NSString* key in @[@"hg.scale",@"hg.rate",@"hg.af",@"hg.vsync",@"hg.fit",@"hg.touch",@"hg.opacity"])[Prefs() removeObjectForKey:key];Defaults();Refresh();UIView* root=old.superview;auto next=[[HGSettings alloc]initWithFrame:root.bounds running:old.running done:old->completion];[old removeFromSuperview];settingsPanel=next;[root addSubview:next];}]];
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
 settingsPanel=[[HGSettings alloc]initWithFrame:root.bounds running:running done:std::move(done)];[root addSubview:settingsPanel];[root bringSubviewToFront:settingsPanel];
}
@implementation HGOverlay
-(instancetype)initWithFrame:(CGRect)frame {
 if((self=[super initWithFrame:frame])){
  self.backgroundColor=UIColor.clearColor;self.multipleTouchEnabled=YES;self.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;self.controls=[NSMutableArray array];
  NSArray* titles=@[@"LB",@"LT",@"RB",@"RT",@"↑",@"↓",@"←",@"→",@"Y",@"A",@"X",@"B",@"VIEW",@"MENU",@"L3",@"R3"];
  const int tags[]={9,104,10,105,11,12,13,14,3,0,2,1,4,6,7,8};
  for(NSUInteger i=0;i<titles.count;i++){
   UIButton* b=[UIButton buttonWithType:UIButtonTypeCustom];b.tag=tags[i];[b setTitle:titles[i] forState:UIControlStateNormal];b.titleLabel.font=[UIFont systemFontOfSize:15 weight:UIFontWeightBold];b.backgroundColor=[UIColor colorWithWhite:0.08 alpha:0.68];b.layer.borderWidth=1;b.layer.borderColor=[UIColor colorWithWhite:1 alpha:0.55].CGColor;
   [b addTarget:self action:@selector(down:) forControlEvents:UIControlEventTouchDown|UIControlEventTouchDragEnter];
   [b addTarget:self action:@selector(up:) forControlEvents:UIControlEventTouchUpInside|UIControlEventTouchUpOutside|UIControlEventTouchCancel|UIControlEventTouchDragExit];
   [self.controls addObject:b];[self addSubview:b];
  }
  for(int a:{0,2}){auto stick=[[HGStick alloc]initWithAxis:a];[self.controls addObject:stick];[self addSubview:stick];}
  self.gear=[UIButton buttonWithType:UIButtonTypeSystem];[self.gear setImage:[UIImage systemImageNamed:@"gearshape.fill"] forState:UIControlStateNormal];self.gear.tintColor=UIColor.whiteColor;self.gear.backgroundColor=[UIColor colorWithWhite:0.08 alpha:0.72];self.gear.layer.cornerRadius=18;
  [self.gear addTarget:self action:@selector(settings) forControlEvents:UIControlEventTouchUpInside];[self addSubview:self.gear];
  self.hideButton=[UIButton buttonWithType:UIButtonTypeSystem];self.hideButton.accessibilityIdentifier=@"hg.hide";self.hideButton.titleLabel.font=[UIFont systemFontOfSize:13 weight:UIFontWeightSemibold];self.hideButton.tintColor=UIColor.whiteColor;self.hideButton.backgroundColor=[UIColor colorWithWhite:.08 alpha:.85];self.hideButton.layer.cornerRadius=12;
  [self.hideButton addTarget:self action:@selector(toggleControls) forControlEvents:UIControlEventTouchUpInside];[self addSubview:self.hideButton];
  [NSNotificationCenter.defaultCenter addObserver:self selector:@selector(inactive) name:UIApplicationWillResignActiveNotification object:nil];
  [self refresh];
 }return self;
}
-(void)down:(UIButton*)b{if(!EnsurePad())return;if(b.tag>=100)Axis(int(b.tag-100),SDL_JOYSTICK_AXIS_MAX);else Button(int(b.tag),true);SDL_UpdateJoysticks();b.backgroundColor=[UIColor colorWithWhite:0.65 alpha:0.8];}
-(void)up:(UIButton*)b{if(b.tag>=100)Axis(int(b.tag-100),SDL_JOYSTICK_AXIS_MIN);else Button(int(b.tag),false);SDL_UpdateJoysticks();b.backgroundColor=[UIColor colorWithWhite:0.08 alpha:0.68];}
-(void)inactive{ClearPad();for(UIView* v in self.controls)if([v isKindOfClass:HGStick.class])[(HGStick*)v reset];}
-(void)settings{[self inactive];ShowMenu(true,[]{});}
-(void)toggleControls{[self inactive];[Prefs() setBool:![Prefs() boolForKey:@"hg.touch"] forKey:@"hg.touch"];[self refresh];}
-(void)refresh{
 Defaults();BOOL show=[Prefs() boolForKey:@"hg.touch"];if(show)EnsurePad();else ClearPad();
 CGFloat alpha=[Prefs() doubleForKey:@"hg.opacity"];for(UIView* v in self.controls){v.hidden=!show;v.alpha=alpha;}
 [self.hideButton setTitle:show?@"Hide controls":@"Show controls" forState:UIControlStateNormal];
}
-(UIView*)hitTest:(CGPoint)p withEvent:(UIEvent*)event{UIView* hit=[super hitTest:p withEvent:event];return hit==self?nil:hit;}
-(void)layoutSubviews {
 [super layoutSubviews];CGRect b=UIEdgeInsetsInsetRect(self.bounds,self.safeAreaInsets);CGFloat w=b.size.width,h=b.size.height,x=b.origin.x,y=b.origin.y;
 CGFloat d=std::clamp(h*.112,32.,48.),s=std::clamp(h*.225,72.,102.),m=8;
 auto put=^(int i,CGFloat cx,CGFloat cy,CGFloat ww,CGFloat hh){UIView* v=self.controls[i];v.frame=CGRectMake(cx-ww/2,cy-hh/2,ww,hh);v.layer.cornerRadius=MIN(ww,hh)/2;};
 CGFloat lx=x+m+d*1.5,rx=x+w-m-d*1.5,cy=y+h*.34;
 put(0,x+m+d*.7,y+m+d*.5,d*1.35,d*.78);put(1,x+m+d*2.15,y+m+d*.5,d*1.35,d*.78);
 put(2,x+w-m-d*.7,y+m+d*.5,d*1.35,d*.78);put(3,x+w-m-d*2.15,y+m+d*.5,d*1.35,d*.78);
 put(4,lx,cy-d,d,d);put(5,lx,cy+d,d,d);put(6,lx-d,cy,d,d);put(7,lx+d,cy,d,d);
 put(8,rx,cy-d,d,d);put(9,rx,cy+d,d,d);put(10,rx-d,cy,d,d);put(11,rx+d,cy,d,d);
 put(12,x+w/2-d,y+h-m-d*.45,d*1.65,d*.72);put(13,x+w/2+d,y+h-m-d*.45,d*1.65,d*.72);
 put(14,x+m+d*.55,y+h-m-d*.5,d,d*.78);put(15,x+w-m-d*.55,y+h-m-d*.5,d,d*.78);
 put(16,x+m+d+s*.5,y+h-m-s*.5,s,s);put(17,x+w-m-d-s*.5,y+h-m-s*.5,s,s);
 self.gear.frame=CGRectMake(x+w/2-65,y+m,44,44);
 self.hideButton.frame=CGRectMake(x+w/2-12,y+m,120,44);
}
@end
namespace ios_mobile {
void ApplySettings(){
 Defaults();Flag("resolution_scale",[Prefs() integerForKey:@"hg.scale"]);Flag("draw_resolution_scale_x",[Prefs() integerForKey:@"hg.scale"]);Flag("draw_resolution_scale_y",[Prefs() integerForKey:@"hg.scale"]);Flag("anisotropic_override",[Prefs() integerForKey:@"hg.af"]);Flag("video_mode_refresh_rate",[Prefs() integerForKey:@"hg.rate"]);BoolFlag("vsync",[Prefs() boolForKey:@"hg.vsync"]);BoolFlag("present_letterbox",[Prefs() boolForKey:@"hg.fit"]);Flag("present_safe_area_x",100);Flag("present_safe_area_y",100);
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
void InstallControls(){
 dispatch_async(dispatch_get_main_queue(),^{
  LockLandscape();auto root=GameWindow().rootViewController.view;
  if(!root){REXLOG_WARN("iOS controls: no root view");return;}
  if(!overlay){overlay=[[HGOverlay alloc]initWithFrame:root.bounds];[root addSubview:overlay];}
  [root bringSubviewToFront:overlay];[overlay refresh];
 });
}
}
