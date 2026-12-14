#import <UIKit/UIKit.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
#include "import_ui.h"
#include "iso_reader.h"
#include "mobile_ui.h"
#include "title_update.h"
#import <CommonCrypto/CommonDigest.h>
#include <fstream>
#include <memory>
#include <cstdlib>
namespace fs=std::filesystem;
using Ready=std::function<void(fs::path)>;
static bool Exists(const fs::path& p) { std::error_code ec; return fs::is_regular_file(p,ec); }
static bool HashMatches(const fs::path& p,const char* expected) {
 NSData* data=[NSData dataWithContentsOfFile:[NSString stringWithUTF8String:p.c_str()] options:NSDataReadingMappedIfSafe error:nil];
 if(!data || data.length>16*1024*1024)return false;
 unsigned char hash[CC_SHA256_DIGEST_LENGTH];
 CC_SHA256(data.bytes,(CC_LONG)data.length,hash);
 char hex[65]{};for(int i=0;i<32;i++)snprintf(hex+2*i,3,"%02x",hash[i]);
 return std::string(hex)==expected;
}
static fs::path FirstFile(const fs::path& root,const char* first,const char* second) {
 return Exists(root/first)?root/first:root/second;
}
static bool Complete(const fs::path& p) {
 return Exists(FirstFile(p,"Data/main.pkz","data/main.pkz")) && Exists(FirstFile(p,"Data/common.pkz","data/common.pkz"))
  && HashMatches(FirstFile(p,"Default.xex","default.xex"),"dd95da823f100c083629d410f276b2799d8847acb0137c7baaff1d8b176bc3c9")
  && HashMatches(FirstFile(p,"Data/GameLogic.dll","data/gamelogic.dll"),"c93f64a58b91ac4f2ea64f3f79a7e84135241d7d4846f14569928e0a89a7d63b");
}
static fs::path BundledTU1() { return fs::path(NSBundle.mainBundle.bundlePath.fileSystemRepresentation)/"tu"; }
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
@interface EOTImporter : NSObject<UIDocumentPickerDelegate> {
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
static EOTImporter* activeImporter;
@implementation EOTImporter
-(void)show {
 UIViewController* c=Presenter();
 if(!c) { dispatch_after(dispatch_time(DISPATCH_TIME_NOW,200*NSEC_PER_MSEC),dispatch_get_main_queue(),^{[self show];});return; }
 fs::path existing=game;
 BOOL installed=Complete(existing);
 auto selected=existing;
 UIView* root=c.view;
 [launcher removeFromSuperview];
 launcher=[[UIView alloc]initWithFrame:root.bounds];
 launcher.accessibilityIdentifier=@"eot.launcher";
 launcher.autoresizingMask=UIViewAutoresizingFlexibleWidth|UIViewAutoresizingFlexibleHeight;
 launcher.backgroundColor=[UIColor colorWithRed:.06 green:.07 blue:.09 alpha:1];
 launcher.overrideUserInterfaceStyle=UIUserInterfaceStyleDark;
 UIScrollView* scroll=[UIScrollView new];scroll.translatesAutoresizingMaskIntoConstraints=NO;[launcher addSubview:scroll];
 auto safe=launcher.safeAreaLayoutGuide;
 [NSLayoutConstraint activateConstraints:@[[scroll.leadingAnchor constraintEqualToAnchor:safe.leadingAnchor constant:16],[scroll.trailingAnchor constraintEqualToAnchor:safe.trailingAnchor constant:-16],[scroll.topAnchor constraintEqualToAnchor:safe.topAnchor],[scroll.bottomAnchor constraintEqualToAnchor:safe.bottomAnchor]]];
 UIStackView* stack=[UIStackView new];stack.axis=UILayoutConstraintAxisVertical;stack.spacing=9;stack.translatesAutoresizingMaskIntoConstraints=NO;[scroll addSubview:stack];
 [NSLayoutConstraint activateConstraints:@[[stack.topAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.topAnchor constant:12],[stack.bottomAnchor constraintEqualToAnchor:scroll.contentLayoutGuide.bottomAnchor constant:-12],[stack.centerXAnchor constraintEqualToAnchor:scroll.frameLayoutGuide.centerXAnchor],[stack.widthAnchor constraintLessThanOrEqualToAnchor:scroll.frameLayoutGuide.widthAnchor],[stack.widthAnchor constraintEqualToConstant:380]]];
 auto label=^(NSString* title,CGFloat size,UIColor* color){UILabel* l=[UILabel new];l.text=title;l.font=[UIFont systemFontOfSize:size weight:UIFontWeightSemibold];l.textColor=color;l.textAlignment=NSTextAlignmentCenter;l.numberOfLines=0;[stack addArrangedSubview:l];};
 label(@"SPIDER-MAN: EDGE OF TIME",30,UIColor.whiteColor);
 label(@"Native iOS · Development build",13,UIColor.lightGrayColor);
 label(installed?@"Game ready · TU1 included":@"No game imported",14,installed?[UIColor colorWithRed:.40 green:.85 blue:.60 alpha:1]:UIColor.lightGrayColor);
 auto button=^(NSString* title,NSString* symbol,NSString* identifier,BOOL primary,BOOL enabled,void(^action)(void)){
  UIButton* btn=[UIButton buttonWithType:UIButtonTypeSystem];auto cfg=primary?[UIButtonConfiguration filledButtonConfiguration]:[UIButtonConfiguration tintedButtonConfiguration];cfg.title=title;cfg.image=[UIImage systemImageNamed:symbol];cfg.imagePadding=10;cfg.baseBackgroundColor=primary?[UIColor colorWithRed:.12 green:.43 blue:.83 alpha:1]:[UIColor colorWithWhite:.25 alpha:1];cfg.baseForegroundColor=UIColor.whiteColor;btn.configuration=cfg;btn.accessibilityIdentifier=identifier;btn.enabled=enabled;
  [btn.heightAnchor constraintGreaterThanOrEqualToConstant:46].active=YES;
  [btn addAction:[UIAction actionWithHandler:^(__kindof UIAction* a){action();}] forControlEvents:UIControlEventTouchUpInside];[stack addArrangedSubview:btn];
 };
 __weak EOTImporter* weakSelf=self;
 button(@"Play",@"play.fill",@"eot.play",YES,installed,^{[weakSelf finish:selected];});
 if(!installed) button(@"Import ISO",@"folder",@"eot.import",NO,YES,^{[weakSelf pick];});
 button(@"Settings",@"gearshape",@"eot.launcher.settings",NO,YES,^{ios_mobile::ShowSettings(false,[]{});});
 button(@"Controllers",@"gamecontroller",@"eot.launcher.controllers",NO,YES,^{ios_mobile::ShowControllers(false,[]{});});
 label(installed?@"Configure graphics before Play. In-game saves are kept on this device.":@"Import your own Xbox 360 ISO to begin.",12,UIColor.lightGrayColor);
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
 pending=docs/("game-importing-"+std::string(NSUUID.UUID.UUIDString.UTF8String));
 auto dest=pending;
 dispatch_after(dispatch_time(DISPATCH_TIME_NOW,350*NSEC_PER_MSEC),dispatch_get_main_queue(),^{
  auto alert=[UIAlertController alertControllerWithTitle:@"Importing ISO" message:@"Preparing game files…\n\n" preferredStyle:UIAlertControllerStyleAlert];
  auto bar=[[UIProgressView alloc] initWithProgressViewStyle:UIProgressViewStyleDefault];bar.translatesAutoresizingMaskIntoConstraints=NO;
  [alert.view addSubview:bar];[NSLayoutConstraint activateConstraints:@[[bar.leadingAnchor constraintEqualToAnchor:alert.view.leadingAnchor constant:22],[bar.trailingAnchor constraintEqualToAnchor:alert.view.trailingAnchor constant:-22],[bar.bottomAnchor constraintEqualToAnchor:alert.view.bottomAnchor constant:-22]]];
  [Presenter() presentViewController:alert animated:YES completion:^{
   dispatch_async(dispatch_get_global_queue(QOS_CLASS_USER_INITIATED,0),^{
    std::string error;bool ok=ios_import::ExtractISO(input,dest,[bar,alert](double p){dispatch_async(dispatch_get_main_queue(),^{bar.progress=p;alert.message=[NSString stringWithFormat:@"Extracting game files… %.0f%%\n\n",p*100];});},error);
    if(scope)[url stopAccessingSecurityScopedResource];
    if(ok && !Complete(dest)){ok=false;error="This disc does not match the supported USA/Europe build.";}
    if(ok) {
      // The upstream installer writes port packages under Data/. Normalize
      // directory and module case so iOS case-sensitive filesystems do not
      // create two separate game data directories.
      try {
        if(!fs::exists(dest/"Data"))fs::rename(dest/"data",dest/"Data");
        if(!fs::exists(dest/"Default.xex"))fs::rename(dest/"default.xex",dest/"Default.xex");
        if(!fs::exists(dest/"Data/GameLogic.dll"))fs::rename(dest/"Data/gamelogic.dll",dest/"Data/GameLogic.dll");
      }catch(const std::exception& e){ok=false;error=e.what();}
    }
    if(ok)ok=ios_tu::Stage(BundledTU1(),dest,error);
    if(ok){
      std::error_code ec;
      fs::rename(dest,self->game,ec);
      if(ec){ok=false;error="Cannot finish import without replacing existing data: "+ec.message();}
    }
    if(!ok) {std::error_code ec;fs::remove_all(dest,ec);}
    NSString* msg=[NSString stringWithUTF8String:error.c_str()];
    dispatch_async(dispatch_get_main_queue(),^{[alert dismissViewControllerAnimated:YES completion:^{
     if(!ok){[self fail:msg?:@"ISO extraction failed."];return;}
     // Keep the launcher open after import; Play is an explicit action.
     self->pending.clear();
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
 std::string error;
 if(!ios_tu::Stage(BundledTU1(),path,error)){[self fail:[NSString stringWithUTF8String:error.c_str()]];return;}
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
 std::error_code ec;fs::create_directories(game.parent_path(),ec);
 activeImporter=[EOTImporter new];activeImporter->game=game;activeImporter->docs=game.parent_path();activeImporter->ready=std::move(ready);
 dispatch_async(dispatch_get_main_queue(),^{[activeImporter show];});
}
}
