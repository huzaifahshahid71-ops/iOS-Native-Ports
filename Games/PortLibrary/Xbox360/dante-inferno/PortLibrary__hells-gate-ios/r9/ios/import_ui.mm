#import <UIKit/UIKit.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
#include "import_ui.h"
#include "iso_reader.h"
#include "mobile_ui.h"
#include <fstream>
#include <memory>
namespace fs=std::filesystem;
using Ready=std::function<void(fs::path)>;
static bool Exists(const fs::path& p) { std::error_code ec; return fs::is_regular_file(p,ec); }
static bool Complete(const fs::path& p) { return Exists(p/"default.xex") && Exists(p/"bigfile0.viv") && Exists(p/"bigfile1.viv"); }
static fs::path BundledTU2() { return fs::path(NSBundle.mainBundle.bundlePath.fileSystemRepresentation)/"tu"/"default.xexp"; }
static UIViewController* Presenter() {
 for(UIScene* scene in UIApplication.sharedApplication.connectedScenes) {
  if(![scene isKindOfClass:UIWindowScene.class]) continue;
  for(UIWindow* w in ((UIWindowScene*)scene).windows) {
   if(!w.isKeyWindow) continue;
   UIViewController* c=w.rootViewController; while(c.presentedViewController) c=c.presentedViewController; return c;
  }
 }
 return nil;
}
@interface HGImporter : NSObject<UIDocumentPickerDelegate> {
 @public fs::path game, docs, pending;
 Ready ready;
 UIView* launcher;
 BOOL launching;
}
-(void)show;
-(void)pick;
-(void)fail:(NSString*)message;
-(void)finish:(const fs::path&)path;
@end
static HGImporter* activeImporter;
@implementation HGImporter
-(void)show {
 UIViewController* c=Presenter();
 if(!c) { dispatch_after(dispatch_time(DISPATCH_TIME_NOW,200*NSEC_PER_MSEC),dispatch_get_main_queue(),^{[self show];});return; }
 fs::path existing=game;
 std::ifstream marker(docs/".imported-game");
 std::string name;std::getline(marker,name);
 if(name.starts_with("Imported-") && fs::path(name).filename()==name && Complete(docs/name)) existing=docs/name;
 // Recover an ISO imported by build 4 even if the user stopped at Select TU2.
 if(!Complete(existing)) {
  std::error_code ec;
  fs::file_time_type latest=fs::file_time_type::min();
  for(fs::directory_iterator it(docs,ec),end;!ec && it!=end;it.increment(ec)) {
   auto candidate=it->path();
   if(!candidate.filename().string().starts_with("Imported-") || !Complete(candidate)) continue;
   std::error_code time_ec;
   auto time=fs::last_write_time(candidate,time_ec);
   if(!time_ec && time>latest){latest=time;existing=candidate;}
  }
 }

 if(!pending.empty() && Complete(pending)) existing=pending;
 BOOL installed=Complete(existing);
 auto selected=existing;
 UIView* root=c.view;
 [launcher removeFromSuperview];
 launcher=[[UIView alloc]initWithFrame:root.bounds];
 launcher.accessibilityIdentifier=@"hg.launcher";
 launcher.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
 launcher.backgroundColor=[UIColor colorWithRed:.06 green:.07 blue:.09 alpha:1];
 launcher.overrideUserInterfaceStyle=UIUserInterfaceStyleDark;
 UIScrollView* scroll=[UIScrollView new];scroll.translatesAutoresizingMaskIntoConstraints=NO;[launcher addSubview:scroll];
 auto safe=launcher.safeAreaLayoutGuide;
 [NSLayoutConstraint activateConstraints:@[[scroll.leadingAnchor constraintEqualToAnchor:safe.leadingAnchor constant:16],[scroll.trailingAnchor constraintEqualToAnchor:safe.trailingAnchor constant:-16],[scroll.topAnchor constraintEqualToAnchor:safe.topAnchor],[scroll.bottomAnchor constraintEqualToAnchor:safe.bottomAnchor]]];
 UIStackView* stack=[UIStackView new];stack.axis=UILayoutConstraintAxisVertical;stack.spacing=9;stack.translatesAutoresizingMaskIntoConstraints=NO;[scroll addSubview:stack];
 [NSLayoutConstraint activateConstraints:@[[stack.topAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.topAnchor constant:12],[stack.bottomAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.bottomAnchor constant:-12],[stack.centerXAnchor constraintEqualToAnchor:scroll.frameLayoutGuide.centerXAnchor],[stack.widthAnchor constraintLessThanOrEqualToAnchor:scroll.frameLayoutGuide.widthAnchor],[stack.widthAnchor constraintEqualToConstant:380]]];
 auto label=^(NSString* title,CGFloat size,UIColor* color){UILabel* l=[UILabel new];l.text=title;l.font=[UIFont systemFontOfSize:size weight:UIFontWeightSemibold];l.textColor=color;l.textAlignment=NSTextAlignmentCenter;l.numberOfLines=0;[stack addArrangedSubview:l];};
 label(@"HELL’S GATE",30,UIColor.whiteColor);
 label(@"Native iOS · 0.8.8",13,UIColor.lightGrayColor);
 label(installed?@"Game ready · TU2 included":@"No game imported",14,installed?[UIColor colorWithRed:.40 green:.85 blue:.60 alpha:1]:UIColor.lightGrayColor);
 auto button=^(NSString* title,NSString* symbol,NSString* identifier,BOOL primary,BOOL enabled,void(^action)(void)){
  UIButton* btn=[UIButton buttonWithType:UIButtonTypeSystem];auto cfg=primary?[UIButtonConfiguration filledButtonConfiguration]:[UIButtonConfiguration tintedButtonConfiguration];cfg.title=title;cfg.image=[UIImage systemImageNamed:symbol];cfg.imagePadding=10;cfg.baseBackgroundColor=primary?[UIColor colorWithRed:.12 green:.43 blue:.83 alpha:1]:[UIColor colorWithWhite:.25 alpha:1];cfg.baseForegroundColor=UIColor.whiteColor;btn.configuration=cfg;btn.accessibilityIdentifier=identifier;btn.enabled=enabled;
  [btn.heightAnchor constraintGreaterThanOrEqualToConstant:46].active=YES;
  [btn addAction:[UIAction actionWithHandler:^(__kindof UIAction* a){action();}] forControlEvents:UIControlEventTouchUpInside];[stack addArrangedSubview:btn];
 };
 __weak HGImporter* weakSelf=self;
 button(@"Play",@"play.fill",@"hg.play",YES,installed,^{[weakSelf finish:selected];});
 button(installed?@"Import another ISO":@"Import ISO",@"folder",@"hg.import",NO,YES,^{[weakSelf pick];});
 button(@"Settings",@"gearshape",@"hg.launcher.settings",NO,YES,^{ios_mobile::ShowSettings(false,[]{});});
 button(@"Controllers",@"gamecontroller",@"hg.launcher.controllers",NO,YES,^{ios_mobile::ShowControllers(false,[]{});});
 label(@"Import your own Xbox 360 ISO. Configure graphics before Play.",12,UIColor.lightGrayColor);
 [root addSubview:launcher];[root bringSubviewToFront:launcher];

}
-(void)pick {
 dispatch_after(dispatch_time(DISPATCH_TIME_NOW,350*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
  auto type=[UTType typeWithFilenameExtension:@"iso"];
  auto picker=[[UIDocumentPickerViewController alloc] initForOpeningContentTypes:@[type?:UTTypeData,UTTypeData] asCopy:NO];
  picker.delegate=self;picker.allowsMultipleSelection=NO;
  [Presenter() presentViewController:picker animated:YES completion:nil];
 });
}
-(void)documentPickerWasCancelled:(UIDocumentPickerViewController*)controller {
 dispatch_after(dispatch_time(DISPATCH_TIME_NOW,350*NSEC_PER_MSEC),dispatch_get_main_queue(),^{[self show];});
}
-(void)documentPicker:(UIDocumentPickerViewController*)controller didPickDocumentsAtURLs:(NSArray<NSURL*>*)urls {
 NSURL* url=urls.firstObject; if(!url)return;
 BOOL scope=[url startAccessingSecurityScopedResource];
 fs::path input(url.fileSystemRepresentation);
 if(![[url.pathExtension lowercaseString] isEqualToString:@"iso"]) { if(scope)[url stopAccessingSecurityScopedResource];[self fail:@"Choose an Xbox 360 .iso file."];return; }
 pending=docs/("Imported-"+std::string(NSUUID.UUID.UUIDString.UTF8String));
 auto dest=pending;
 dispatch_after(dispatch_time(DISPATCH_TIME_NOW,350*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
  auto alert=[UIAlertController alertControllerWithTitle:@"Importing ISO" message:@"Preparing game files…\n\n" preferredStyle:UIAlertControllerStyleAlert];
  auto bar=[[UIProgressView alloc] initWithProgressViewStyle:UIProgressViewStyleDefault];bar.translatesAutoresizingMaskIntoConstraints=NO;
  [alert.view addSubview:bar];[NSLayoutConstraint activateConstraints:@[[bar.leadingAnchor constraintEqualToAnchor:alert.view.leadingAnchor constant:22],[bar.trailingAnchor constraintEqualToAnchor:alert.view.trailingAnchor constant:-22],[bar.bottomAnchor constraintEqualToAnchor:alert.view.bottomAnchor constant:-22]]];
  [Presenter() presentViewController:alert animated:YES completion:^{
   dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED,0),^{
    std::string error;bool ok=ios_import::ExtractISO(input,dest,[bar,alert](double p){dispatch_async(dispatch_get_main_queue(),^{bar.progress=p;alert.message=[NSString stringWithFormat:@"Extracting game files… %.0f%%\n\n",p*100];});},error);
    if(scope)[url stopAccessingSecurityScopedResource];
    if(!ok) {std::error_code ec;fs::remove_all(dest,ec);}
    NSString* msg=[NSString stringWithUTF8String:error.c_str()];
    dispatch_async(dispatch_get_main_queue(),^{[alert dismissViewControllerAnimated:YES completion:^{
     if(!ok){[self fail:msg?:@"ISO extraction failed."];return;}
     // Keep the launcher open after import; Play is an explicit action.
     std::ofstream marker(self->docs/".imported-game");marker<<dest.filename().string();
     [self show];
    }];});
   });
  }];
 });
}
-(void)fail:(NSString*)message {
 dispatch_after(dispatch_time(DISPATCH_TIME_NOW,400*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
  auto a=[UIAlertController alertControllerWithTitle:@"Import" message:message preferredStyle:UIAlertControllerStyleAlert];
  [a addAction:[UIAlertAction actionWithTitle:@"Back" style:UIAlertActionStyleCancel handler:^(UIAlertAction* x){dispatch_after(dispatch_time(DISPATCH_TIME_NOW,350*NSEC_PER_MSEC),dispatch_get_main_queue(),^{[self show];});}]];
  [Presenter() presentViewController:a animated:YES completion:nil];
 });
}
-(void)finish:(const fs::path&)path {
 if(launching)return;
 if(!Complete(path)){[self fail:@"Missing required game data."];return;}
 if(!Exists(BundledTU2())){[self fail:@"The bundled Title Update 2 is missing. Reinstall the app."];return;}
 // Use the exact update packaged with this recompiled executable.
 std::error_code ec;
 if(!Exists(path/"default.xexp") || !fs::equivalent(BundledTU2(),path/"default.xexp",ec)) {
  ec.clear();
  fs::copy_file(BundledTU2(),path/"default.xexp",fs::copy_options::overwrite_existing,ec);
  if(ec){[self fail:@"Unable to prepare the bundled Title Update."];return;}
 }
 if(path.parent_path()==docs && path.filename().string().starts_with("Imported-")) {std::ofstream marker(docs/".imported-game");marker<<path.filename().string();}
 launching=YES;
 [launcher removeFromSuperview];launcher=nil;
 ios_mobile::ApplySettings();
 ios_mobile::LockLandscape();
 auto chosen=path;
 dispatch_after(dispatch_time(DISPATCH_TIME_NOW,400*NSEC_PER_MSEC),dispatch_get_main_queue(),^{if(ready){ios_mobile::LockLandscape();auto cb=std::move(ready);cb(chosen);}});
}
@end
namespace ios_import {
void Start(const fs::path& game,Ready ready) {
 activeImporter=[HGImporter new];activeImporter->game=game;activeImporter->docs=game.parent_path();activeImporter->ready=std::move(ready);
 dispatch_async(dispatch_get_main_queue(),^{[activeImporter show];});
}
}
