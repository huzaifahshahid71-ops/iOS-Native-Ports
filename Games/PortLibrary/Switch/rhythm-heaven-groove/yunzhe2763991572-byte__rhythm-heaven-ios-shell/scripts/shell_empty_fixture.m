// Simulator-only fixture. It is added after the public device IPA is assembled.
#import <UIKit/UIKit.h>
extern int front_ios_boot_ok(void);
extern NSString *front_ios_boot_message(void);

static void collect_labels(UIView *view, NSMutableArray<NSString *> *out) {
    if ([view isKindOfClass:UILabel.class]) {
        NSString *text=((UILabel *)view).text;
        if (text) [out addObject:text];
    }
    for (UIView *child in view.subviews) collect_labels(child,out);
}

@interface ShellEmptyFixture : NSObject
@end
@implementation ShellEmptyFixture
+ (void)load {
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW,5*NSEC_PER_SEC),dispatch_get_main_queue(),^{
        UIWindow *window=nil;
        for (UIScene *scene in UIApplication.sharedApplication.connectedScenes)
            if ([scene isKindOfClass:UIWindowScene.class])
                for (UIWindow *candidate in ((UIWindowScene *)scene).windows)
                    if (candidate.isKeyWindow) window=candidate;
        NSMutableArray<NSString *> *labels=[NSMutableArray new];
        if (window) collect_labels(window,labels);
        NSString *joined=[labels componentsJoinedByString:@"\n"];
        NSString *resource=NSBundle.mainBundle.resourcePath;
        NSFileManager *fm=NSFileManager.defaultManager;
        BOOL guest=[fm fileExistsAtPath:[resource stringByAppendingPathComponent:@"Frameworks/Guest.framework/Guest"]];
        BOOL romfs=[fm fileExistsAtPath:[resource stringByAppendingPathComponent:@"romfs"]];
        BOOL passed=window && front_ios_boot_ok()==0 && !guest && !romfs && [joined containsString:@"纯空壳"];
        NSDictionary *report=@{@"passed":@(passed),@"host_preload_enabled":@(front_ios_boot_ok()!=0),
            @"guest_present":@(guest),@"romfs_present":@(romfs),@"missing_content_ui_visible":@([joined containsString:@"纯空壳"]),
            @"physical_device_tested":@NO,@"game_executed":@NO,
            @"test_scope":@"actual main.m and front_ios.m, abort-on-call backend fixture",
            @"metal_backend_tested":@NO};
        NSString *doc=NSSearchPathForDirectoriesInDomains(NSDocumentDirectory,NSUserDomainMask,YES).firstObject;
        [[NSJSONSerialization dataWithJSONObject:report options:NSJSONWritingPrettyPrinted error:nil]
            writeToFile:[doc stringByAppendingPathComponent:@"shell-empty-test.json"] atomically:YES];
        if (window) {
            UIGraphicsImageRenderer *renderer=[[UIGraphicsImageRenderer alloc] initWithSize:window.bounds.size];
            UIImage *image=[renderer imageWithActions:^(UIGraphicsImageRendererContext *context){
                (void)context;[window drawViewHierarchyInRect:window.bounds afterScreenUpdates:YES];
            }];
            [UIImagePNGRepresentation(image) writeToFile:[doc stringByAppendingPathComponent:@"empty-shell-preview.png"] atomically:YES];
        }
    });
}
@end
