// SPDX-License-Identifier: Apache-2.0
// Runs the production UIKit view and scene adapter in an iOS simulator.
// The story fixture is synthetic; no game files are uploaded to CI.
#include "../ios/WA2SceneDelegate.mm"
#include "../ios/WA2PhoneUI.mm"

@interface WA2PreviewController : UIViewController
@end
@implementation WA2PreviewController
- (UIInterfaceOrientationMask)supportedInterfaceOrientations { return UIInterfaceOrientationMaskAllButUpsideDown; }
- (BOOL)shouldAutorotate { return YES; }
@end

@interface GDTApplicationDelegate ()
@property(nonatomic, strong) NSMutableArray *checks;
@end

static UIWindow *WA2PreviewWindow;
static UIImage *WA2ReferenceRender(UIView *view, UIImage *source, CGSize size) {
    UIGraphicsImageRendererFormat *format=[UIGraphicsImageRendererFormat defaultFormat];
    format.scale=1; format.preferredRange=UIGraphicsImageRendererFormatRangeStandard;
    UIGraphicsImageRenderer *renderer=[[UIGraphicsImageRenderer alloc] initWithSize:size format:format];
    return [renderer imageWithActions:^(UIGraphicsImageRendererContext *context) {
        if (view) { [view layoutIfNeeded]; [view.layer renderInContext:context.CGContext]; }
        else [source drawInRect:CGRectMake(0,0,size.width,size.height)];
    }];
}
static double WA2PixelError(UIImage *a, UIImage *b) {
    NSData *left=CFBridgingRelease(CGDataProviderCopyData(CGImageGetDataProvider(a.CGImage)));
    NSData *right=CFBridgingRelease(CGDataProviderCopyData(CGImageGetDataProvider(b.CGImage)));
    if (left.length!=right.length || !left.length) return INFINITY;
    const uint8_t *x=(const uint8_t *)left.bytes,*y=(const uint8_t *)right.bytes;
    double difference=0; for (NSUInteger n=0;n<left.length;n++) difference+=abs((int)x[n]-(int)y[n]);
    return difference/left.length;
}
@implementation GDTApplicationDelegate
- (UIWindow *)window { return WA2PreviewWindow; }
- (void)setWindow:(UIWindow *)window { WA2PreviewWindow = window; }
- (BOOL)application:(UIApplication *)application didFinishLaunchingWithOptions:(NSDictionary *)options {
    self.checks = [[NSMutableArray alloc] init];
    self.window = [[UIWindow alloc] initWithFrame:UIScreen.mainScreen.bounds];
    self.window.rootViewController = [[WA2PreviewController alloc] init];
    self.window.rootViewController.view.backgroundColor = [UIColor colorWithRed:0.13 green:0.2 blue:0.3 alpha:1];
    [NSUserDefaults.standardUserDefaults setObject:@"portrait" forKey:@"WA2Orientation"];
    wa2_phone_start();
    wa2_phone_update("{\"mode\":\"launcher\",\"status\":\"Ready to play\"}");
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 2 * NSEC_PER_SEC), dispatch_get_main_queue(), ^{ [self stage:0]; });
    return YES;
}
- (void)applicationDidBecomeActive:(UIApplication *)application {}
- (void)applicationWillResignActive:(UIApplication *)application {}
- (void)applicationDidEnterBackground:(UIApplication *)application {}
- (void)applicationWillEnterForeground:(UIApplication *)application {}
- (NSString *)output:(NSString *)name {
    return [NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES).firstObject stringByAppendingPathComponent:name];
}
- (void)check:(BOOL)success name:(NSString *)name { [self.checks addObject:@{@"name":name, @"passed":@(success)}]; }
- (void)capture:(NSString *)name {
    [self.window layoutIfNeeded];
    UIGraphicsImageRenderer *renderer = [[UIGraphicsImageRenderer alloc] initWithBounds:self.window.bounds];
    UIImage *image = [renderer imageWithActions:^(UIGraphicsImageRendererContext *context) {
        [self.window drawViewHierarchyInRect:self.window.bounds afterScreenUpdates:YES];
    }];
    [UIImagePNGRepresentation(image) writeToFile:[self output:[name stringByAppendingString:@".png"]] atomically:YES];
}
- (void)stage:(NSInteger)index {
    [[NSJSONSerialization dataWithJSONObject:@{@"stage":@(index),@"checks":self.checks} options:NSJSONWritingPrettyPrinted error:nil]
        writeToFile:[self output:@"progress.json"] atomically:YES];
    if (index == 0) {
        [self.window layoutIfNeeded];
        for (NSValue *bounds in @[[NSValue valueWithCGRect:CGRectMake(0,0,390,844)],
                                  [NSValue valueWithCGRect:CGRectMake(0,0,844,390)]]) {
            WA2PhoneView *startup=[[WA2PhoneView alloc] initWithFrame:bounds.CGRectValue];
            [startup layoutIfNeeded];
            [self check:startup.imageButton.hidden && startup.reader.hidden && startup.readMark.hidden
                name:@"reading controls stay hidden before the first game state in either orientation"];
        }
        [self check:WA2Phone.homeStack.arrangedSubviews.count==5 && CGRectGetHeight(WA2Phone.homeStack.frame)<400
            name:@"cold launcher lays out before any game theme is loaded"];
        UIImage *unloaded=WA2PanelArt(CGSizeMake(180,52),NO,NO);
        [self check:unloaded != nil && unloaded == WA2PanelArt(CGSizeMake(180,52),NO,NO)
            name:@"pre-game panel rendering reuses its image without a layout loop"];
        [self check:WA2PanelArt(CGSizeMake(CGFLOAT_MAX,52),NO,NO)==nil && WA2PanelArt(CGSizeMake(180,INFINITY),NO,NO)==nil
            name:@"invalid layout dimensions cannot allocate unbounded panel images"];
        [self capture:@"cold-launcher"];
        // Exercise the bitmap path without redistributing any game glyphs.
        UIGraphicsImageRendererFormat *format = [UIGraphicsImageRendererFormat defaultFormat]; format.scale = 1;
        UIGraphicsImageRenderer *atlas = [[UIGraphicsImageRenderer alloc] initWithSize:CGSizeMake(3200, 80) format:format];
        NSMutableDictionary *mapping = [NSMutableDictionary dictionary];
        UIImage *font = [atlas imageWithActions:^(UIGraphicsImageRendererContext *context) {
            for (NSUInteger n = 32; n < 127; n++) {
                NSString *character = [NSString stringWithFormat:@"%C", (unichar)n];
                mapping[character] = @(n - 32);
                [character drawAtPoint:CGPointMake((n - 32) % 80 * 40 + 4, (n - 32) / 80 * 40 + 4)
                    withAttributes:@{NSFontAttributeName:[UIFont monospacedSystemFontOfSize:26 weight:UIFontWeightRegular], NSForegroundColorAttributeName:UIColor.whiteColor}];
            }
            mapping[@"…"] = @95; mapping[@"—"] = @96;
            [@"…" drawAtPoint:CGPointMake(15*40+4,44) withAttributes:@{NSFontAttributeName:[UIFont monospacedSystemFontOfSize:26 weight:UIFontWeightRegular],NSForegroundColorAttributeName:UIColor.whiteColor}];
            [@"—" drawAtPoint:CGPointMake(16*40+4,44) withAttributes:@{NSFontAttributeName:[UIFont monospacedSystemFontOfSize:26 weight:UIFontWeightRegular],NSForegroundColorAttributeName:UIColor.whiteColor}];
        }];
        NSString *fontPath = [self output:@"synthetic-font.png"], *mapPath = [self output:@"synthetic-glyphs.json"];
        // Plain fixture marks in the production atlas coordinates: no game art.
        UIGraphicsImageRenderer *meterRenderer = [[UIGraphicsImageRenderer alloc] initWithSize:CGSizeMake(1024,256) format:format];
        UIImage *meter = [meterRenderer imageWithActions:^(UIGraphicsImageRendererContext *context) {
            [[UIColor colorWithRed:0.5 green:0.85 blue:0.95 alpha:1] setFill];
            for (int x = 545; x < 879; x += 8) UIRectFill(CGRectMake(x,121,5,18));
            [@"−" drawAtPoint:CGPointMake(488,118) withAttributes:@{NSFontAttributeName:[UIFont systemFontOfSize:28],NSForegroundColorAttributeName:UIColor.whiteColor}];
            [@"+" drawAtPoint:CGPointMake(898,118) withAttributes:@{NSFontAttributeName:[UIFont systemFontOfSize:28],NSForegroundColorAttributeName:UIColor.whiteColor}];
        }];
        NSString *meterPath = [self output:@"synthetic-meter.png"];
        [UIImagePNGRepresentation(meter) writeToFile:meterPath atomically:YES];
        [UIImagePNGRepresentation(font) writeToFile:fontPath atomically:YES];
        UIGraphicsImageRenderer *titleAtlas = [[UIGraphicsImageRenderer alloc] initWithSize:CGSizeMake(640,640) format:format];
        UIImage *titleLabels = [titleAtlas imageWithActions:^(UIGraphicsImageRendererContext *context) {
            NSArray *titles = @[@"New Game",@"Continue",@"Options",@"Specials"];
            for (NSInteger row=0; row<titles.count; row++) for (NSInteger column=0; column<2; column++)
                [titles[row] drawAtPoint:CGPointMake(column*320+72,row*40+4) withAttributes:@{NSFontAttributeName:[UIFont systemFontOfSize:24],NSForegroundColorAttributeName:column ? UIColor.yellowColor : UIColor.whiteColor}];
        }];
        NSString *titlePath = [self output:@"synthetic-title-labels.png"];
        [UIImagePNGRepresentation(titleLabels) writeToFile:titlePath atomically:YES];
        UIGraphicsImageRenderer *logoRenderer = [[UIGraphicsImageRenderer alloc] initWithSize:CGSizeMake(752,448) format:format];
        UIImage *logo = [logoRenderer imageWithActions:^(UIGraphicsImageRendererContext *context) {
            [UIColor.cyanColor setStroke]; UIBezierPath *shape = [UIBezierPath bezierPathWithOvalInRect:CGRectMake(190,4,372,440)]; shape.lineWidth=4; [shape stroke];
            [@"TITLE ART FIXTURE" drawAtPoint:CGPointMake(65,190) withAttributes:@{NSFontAttributeName:[UIFont systemFontOfSize:60],NSForegroundColorAttributeName:UIColor.whiteColor}];
        }];
        NSString *logoPath=[self output:@"synthetic-title-logo.png"]; [UIImagePNGRepresentation(logo) writeToFile:logoPath atomically:YES];
        UIGraphicsImageRenderer *ribbonRenderer=[[UIGraphicsImageRenderer alloc] initWithSize:CGSizeMake(1280,72) format:format];
        UIImage *ribbon=[ribbonRenderer imageWithActions:^(UIGraphicsImageRendererContext *context) {
            // A two-axis gradient exposes pasted rectangles and mismatched
            // source coordinates that the previous flat fixture concealed.
            for (int y=0;y<72;y++) for (int x=0;x<1280;x++) {
                [[UIColor colorWithRed:0.1+0.6*x/1280.0 green:0.1+0.7*y/72.0 blue:0.3 alpha:1] setFill];
                UIRectFill(CGRectMake(x,y,1,1));
            }
            [UIColor.cyanColor setFill]; UIRectFill(CGRectMake(0,11,1280,3));
            [UIColor.greenColor setFill]; UIRectFill(CGRectMake(608,22,64,24));
        }];
        NSString *ribbonPath=[self output:@"synthetic-ribbon.png"]; [UIImagePNGRepresentation(ribbon) writeToFile:ribbonPath atomically:YES];
        UIGraphicsImageRenderer *scrollRenderer=[[UIGraphicsImageRenderer alloc] initWithSize:CGSizeMake(96,640) format:format];
        UIImage *scrollArt=[scrollRenderer imageWithActions:^(UIGraphicsImageRendererContext *context) {
            [UIColor.darkGrayColor setFill]; UIRectFill(CGRectMake(0,0,96,640));
            [UIColor.cyanColor setFill]; UIRectFill(CGRectMake(64,48,16,88));
        }];
        NSString *scrollPath=[self output:@"synthetic-scrollbar.png"]; [UIImagePNGRepresentation(scrollArt) writeToFile:scrollPath atomically:YES];
        [[NSJSONSerialization dataWithJSONObject:mapping options:0 error:nil] writeToFile:mapPath atomically:YES];
        wa2_phone_update("{\"mode\":\"story\",\"speaker\":\"Haruki\",\"text\":\"Snow drifted past the window. Somewhere down the hall, a piano was playing. I stopped to listen, letting the last notes linger before taking another step. This longer passage checks that the reader remains comfortable and scrollable, even when a line needs more space than the original dialogue box.\",\"visible\":true,\"choices\":[],\"caption\":\"\",\"auto\":false}");
        dispatch_async(dispatch_get_main_queue(), ^{
            NSMutableDictionary *state = [WA2Phone.state mutableCopy];
            state[@"theme"] = @{@"本体80":fontPath, @"glyphs":mapPath, @"sys_03101":meterPath, @"t0100":titlePath, @"t0011":logoPath,
                @"sys_09000":ribbonPath,@"sys_09100":ribbonPath,@"sys_03000":ribbonPath,@"sys_01000":ribbonPath,@"sys_02000":ribbonPath,@"sys_00032":ribbonPath,@"sys_03030":ribbonPath,
                @"sys_00033":ribbonPath,@"sys_00030":scrollPath,@"sys_00031":scrollPath};
            [WA2Phone updateState:state];
        });
    } else if (index == 1) {
        for (NSNumber *footer in @[@NO,@YES]) {
            WA2MenuRibbon *ribbon=[[WA2MenuRibbon alloc] init]; ribbon.footer=footer.boolValue;
            NSString *asset=footer.boolValue ? @"sys_09000" : @"sys_03000";
            CGFloat height=footer.boolValue ? 56 : 36;
            ribbon.frame=CGRectMake(0,0,1280,height); [ribbon useAsset:asset];
            UIImage *actual=WA2ReferenceRender(ribbon,nil,ribbon.bounds.size);
            UIImage *expected=WA2ReferenceRender(nil,WA2Crop(asset,ribbon.bounds),ribbon.bounds.size);
            [self check:WA2PixelError(actual,expected)<0.5 name:footer.boolValue ? @"footer reconstructs its source pixels at original resolution" : @"header reconstructs its source pixels at original resolution"];
        }
        [self capture:@"portrait-reader"];
        [self check:WA2GlyphMap.count == 97 && WA2ThemeImage(@"本体80") != nil name:@"bitmap font fixture loaded"];
        UITextView *punctuation = WA2Caption(@"…Well — aside", 20, NSTextAlignmentLeft);
        punctuation.frame = CGRectMake(0,0,300,80); [punctuation.layoutManager ensureLayoutForTextContainer:punctuation.textContainer];
        CGPoint firstGlyph = [punctuation.layoutManager locationForGlyphAtIndex:0];
        CGPoint nextGlyph = [punctuation.layoutManager locationForGlyphAtIndex:1];
        [self check:nextGlyph.x - firstGlyph.x >= 19.5 name:@"full-width ellipsis reserves its cell before following text"];
        [self check:[WA2Phone.dialogue.layoutManager isKindOfClass:WA2GlyphLayout.class] name:@"original-font drawing uses accessible TextKit layout"];
        [self check:self.window.bounds.size.height > self.window.bounds.size.width name:@"portrait orientation"];
        [self check:WA2Phone.reader.frame.origin.y > self.window.bounds.size.height * 0.45 && WA2Phone.reader.frame.origin.y < self.window.bounds.size.height * 0.75 name:@"portrait dialogue overlays the lower scene"];
        [self check:CGRectGetMaxY(WA2Phone.dock.frame) <= self.window.bounds.size.height - WA2Phone.safeAreaInsets.bottom name:@"dock respects home indicator"];
        [self check:CGRectGetMaxY(WA2Phone.dock.frame) <= self.window.bounds.size.height - WA2Phone.safeAreaInsets.bottom - 19 name:@"portrait HUD is raised clear of the bottom edge"];
        [self check:WA2Phone.panel.contentMode == UIViewContentModeScaleAspectFill && WA2Phone.panel.layer.mask == WA2Phone.panelFade name:@"dialogue panel preserves artwork proportions and soft edges"];
        [self check:WA2Phone.toolbar.arrangedSubviews.count == 9 name:@"complete original control set is available in the bottom dock"];
        [self check:WA2Phone.advanceButton.bounds.size.height >= 44 name:@"advance target is at least 44 points"];
        [self check:WA2Phone.dialogue.textContainerInset.right >= 40 && CGRectGetMaxX(WA2Phone.dialogue.frame) > WA2Phone.reader.bounds.size.width - 24 name:@"dialogue scrollbar has an outer gutter beyond the text measure"];
        [self check:!CGRectIntersectsRect(WA2Phone.readMark.frame,WA2Phone.dock.frame) && WA2Phone.readMark.frame.origin.x >= WA2Phone.safeAreaInsets.left + 12 name:@"portrait read marker is inset and separate from quick controls"];
        for (UIView *button in WA2Phone.toolbar.arrangedSubviews)
            [self check:button.bounds.size.width >= 44 && button.bounds.size.height >= 44 name:@"dock target is at least 44 points"];
        char *queued; while ((queued = wa2_phone_poll())) wa2_phone_free(queued);
        NSDictionary *original = WA2Phone.state;
        CGRect namedDialogue=WA2Phone.dialogue.frame, namedReader=WA2Phone.reader.frame;
        NSMutableDictionary *narration=[original mutableCopy]; narration[@"speaker"]=@"";
        [WA2Phone updateState:narration]; [WA2Phone layoutIfNeeded];
        [self check:CGRectEqualToRect(namedDialogue,WA2Phone.dialogue.frame) && CGRectEqualToRect(namedReader,WA2Phone.reader.frame)
            name:@"narration keeps the same dialogue baseline and panel as a named speaker"];
        [WA2Phone updateState:original]; [WA2Phone layoutIfNeeded];
        NSMutableDictionary *fitting = [original mutableCopy];
        fitting[@"text"] = @"First line.\nSecond line.\nThird line.\nFourth line.\nFifth line."; fitting[@"waiting"]=@YES;
        [WA2Phone updateState:fitting]; [WA2Phone layoutIfNeeded];
        [self check:!WA2Phone.dialogue.showsVerticalScrollIndicator && [WA2Phone dialogueOverflow] == 0 name:@"fully fitting five-line dialogue never creates a padding scrollbar"];
        [self check:fabs(CGRectGetMidY(WA2Phone.ornament.frame)-CGRectGetMidY(WA2Phone.dialogue.frame)) < 1 name:@"proportional oval is centered behind the dialogue area"];
        [WA2Phone.advanceButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered]; queued=wa2_phone_poll();
        [self check:queued && !strcmp(queued,"advance") name:@"fitting passage advances immediately without an empty scroll step"]; wa2_phone_free(queued);
        fitting[@"waiting"]=@NO; [WA2Phone updateState:fitting];
        [self check:WA2Phone.advanceButton.hidden name:@"next-page marker stays hidden while the engine reveals text"];
        fitting[@"waiting"]=@YES; [WA2Phone updateState:fitting];
        [self check:!WA2Phone.advanceButton.hidden name:@"next-page marker follows the engine wait state"];
        [WA2Phone updateState:original]; [WA2Phone layoutIfNeeded];
        WA2Phone.traitOverrides.preferredContentSizeCategory = UIContentSizeCategoryAccessibilityExtraExtraExtraLarge;
        [WA2Phone refreshFonts]; [WA2Phone layoutIfNeeded]; [WA2Phone.dialogue layoutIfNeeded];
        [self check:WA2Phone.dialogue.font.pointSize > 34 name:@"accessibility text sizes are not capped"];
        [self check:WA2Phone.dialogue.contentSize.height > WA2Phone.dialogue.bounds.size.height name:@"long large-type passage can scroll"];
        [self capture:@"portrait-large-text"];
        [WA2Phone.advanceButton sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
        queued = wa2_phone_poll();
        [self check:queued == NULL name:@"Continue pages unread text before advancing story"];
        wa2_phone_free(queued);
        WA2Phone.traitOverrides.preferredContentSizeCategory = UIContentSizeCategoryLarge;
        [WA2Phone refreshFonts];
        [NSUserDefaults.standardUserDefaults setObject:@"landscape" forKey:@"WA2Orientation"];
        [WA2Phone requestOrientation];
    } else if (index == 2) {
        [WA2Phone refreshFonts]; [WA2Phone layoutIfNeeded];
        [self check:WA2Phone.dialogue.font.pointSize < 24 name:@"default text size restored after accessibility size change"];
        [WA2Phone.dialogue setContentOffset:CGPointZero animated:NO];
        [self capture:@"landscape-reader"];
        [self check:self.window.bounds.size.width > self.window.bounds.size.height name:@"landscape rotation through scene adapter"];
        [self check:fabs(WA2Phone.artFrame.size.width / WA2Phone.artFrame.size.height - 16.0 / 9.0) < 0.01 name:@"artwork preserves aspect ratio"];
        [self check:WA2Phone.artFrame.size.height >= self.window.bounds.size.height * 0.95 name:@"landscape artwork uses full height"];
        [self check:WA2Phone.reader.bounds.size.height <= self.window.bounds.size.height * 0.31 name:@"landscape reader does not cover the cast"];
        [self check:WA2Phone.reader.frame.origin.y >= self.window.bounds.size.height * 0.48 name:@"landscape faces remain above dialogue"];
        [self check:CGRectGetMinX(WA2Phone.reader.frame) >= CGRectGetMinX(WA2Phone.artFrame) && CGRectGetMaxX(WA2Phone.reader.frame) <= CGRectGetMaxX(WA2Phone.artFrame) name:@"landscape dialogue stays out of side letterboxing"];
        NSMutableDictionary *composed = [WA2Phone.state mutableCopy]; composed[@"recomposed"] = @YES;
        [WA2Phone updateState:composed]; [WA2Phone layoutIfNeeded];
        [self check:CGRectGetMinX(WA2Phone.reader.frame) >= CGRectGetMinX(WA2Phone.artFrame) && CGRectGetMaxX(WA2Phone.dock.frame) <= CGRectGetMaxX(WA2Phone.artFrame) name:@"experimental landscape HUD also respects CG letterbox boundaries"];
        composed[@"recomposed"] = @NO; [WA2Phone updateState:composed]; [WA2Phone layoutIfNeeded];
        [self check:CGRectGetMinX(WA2Phone.imageButton.frame) >= CGRectGetMinX(WA2Phone.artFrame) && CGRectGetMaxX(WA2Phone.imageButton.frame) <= CGRectGetMaxX(WA2Phone.artFrame) name:@"scene control stays inside landscape artwork"];
        [self check:WA2Phone.imageButton.hidden name:@"Hide is available in the original dock without a duplicate top control"];
        [NSUserDefaults.standardUserDefaults setObject:@"portrait" forKey:@"WA2Orientation"];
        [WA2Phone requestOrientation];
        wa2_phone_present("{\"title\":\"Settings\",\"rows\":[{\"title\":\"Music\",\"action\":\"volume:1\",\"enabled\":true,\"kind\":\"slider\",\"value\":134},{\"title\":\"Text size\",\"detail\":\"Uses iPhone fonts and Dynamic Type\",\"action\":\"native_text_size\",\"enabled\":true},{\"title\":\"Orientation\",\"detail\":\"Automatic, portrait or landscape\",\"action\":\"native_orientation\",\"enabled\":true}]}");
    } else if (index == 3) {
        [self capture:@"native-settings"];
        [self check:[WA2Phone.menu.topViewController isKindOfClass:WA2MenuController.class] name:@"native sheet presented"];
        WA2MenuController *menu = (WA2MenuController *)WA2Phone.menu.topViewController;
        [self check:WA2Phone.reader.hidden && WA2Phone.dock.hidden name:@"menus suppress the underlying dialogue and toolbar"];
        [self check:menu.settingsHeader.tabs.arrangedSubviews.count == 4 name:@"reading audio voices and phone settings have distinct tabs"];
        [self check:menu.navigationController.navigationBarHidden && [menu.ribbon.asset isEqual:@"sys_03000"] && menu.ribbon.label.image!=nil
            name:@"Options uses its imported heading strip without a system navigation bar"];
        [self check:menu.ribbon.bounds.size.height<=27.1 && fabs(CGRectGetMinY(menu.ribbon.frame)-menu.view.safeAreaInsets.top)<0.5 &&
            fabs(menu.ribbon.label.frame.origin.y-menu.ribbon.brand.frame.origin.y)<0.5 &&
            fabs(menu.ribbon.label.bounds.size.width/288-menu.ribbon.label.bounds.size.height/36)<0.01
            name:@"header keeps its label and logo on one proportional strip outside the notch inset"];
        [self check:menu.tableView.clipsToBounds && CGRectGetMinY(menu.tableView.frame)>=CGRectGetMaxY(menu.settingsHeader.frame) &&
            CGRectGetMaxY(menu.tableView.frame)<=CGRectGetMinY(menu.footer.frame)
            name:@"scrolling options and their scrollbar are bounded between fixed tabs and footer"];
        [self check:fabs(CGRectGetMaxY(menu.footer.frame)-menu.view.bounds.size.height)<0.5 &&
            CGRectGetMaxY(menu.footer.brand.frame)>menu.footer.bounds.size.height-16
            name:@"footer artwork and Leaf reach the physical lower edge rather than the safe-area edge"];
        [self check:CGRectContainsRect(menu.footer.frame,menu.music.frame) && !CGRectIntersectsRect(menu.defaults.frame,menu.exitButton.frame)
            name:@"music stays inside the footer and Defaults has a separate Exit target"];
        UITableViewCell *settingCell = [menu.tableView cellForRowAtIndexPath:[NSIndexPath indexPathForRow:0 inSection:0]];
        BOOL contained = settingCell != nil;
        for (UIView *card in settingCell.contentView.subviews) for (UIView *view in card.subviews)
            if ([view isKindOfClass:UITextView.class]) contained &= CGRectGetMaxX(view.frame) <= card.bounds.size.width + 1;
        [self check:contained name:@"settings text stays inside the original-style row after rotation"];
        UITextView *rowTitle = [settingCell.contentView viewWithTag:910];
        UITextView *rowDetail = [settingCell.contentView viewWithTag:911];
        [self check:rowTitle.font.pointSize >= rowDetail.font.pointSize + 4 && rowDetail.text.length > 0 name:@"setting descriptions are distinctly smaller than their headings"];
        [self check:CGRectGetMaxY(rowTitle.frame) + 5 <= CGRectGetMinY(rowDetail.frame) name:@"setting heading and description have separate nonoverlapping lines"];
        NSDictionary *settingsBefore = menu.model;
        NSMutableArray *voices = [NSMutableArray array];
        for (int n = 0; n < 20; n++) [voices addObject:@{@"title":@"Character voice",@"detail":@"Voice playback",@"action":@"setting:char_voice0",@"page":@2,@"enabled":@YES}];
        menu.settingsPage = 2;
        [menu replaceModel:@{@"title":@"Settings",@"rows":voices}];
        [menu.tableView setContentOffset:CGPointMake(0,400) animated:NO];
        [menu replaceModel:menu.model];
        [self check:fabs(menu.tableView.contentOffset.y + menu.tableView.adjustedContentInset.top) < 1 name:@"Voices opens at the top after tall self-sizing rows"];
        NSMutableArray *groupedVoices = [NSMutableArray array];
        for (int n = 0; n < 10; n++) [groupedVoices addObject:@{@"title":@"Touma Kazusa",@"kind":@"voice",@"page":@2,@"enabled":@YES,
            @"action":[NSString stringWithFormat:@"setting:char_voice%d",n],@"voiceOn":@YES}];
        [menu replaceModel:@{@"title":@"Settings",@"rows":groupedVoices}];
        UITableViewCell *voiceCell = [menu.tableView cellForRowAtIndexPath:[NSIndexPath indexPathForRow:0 inSection:0]];
        UIButton *voiceToggle = [voiceCell.contentView viewWithTag:912];
        WA2LevelControl *level = nil;
        for (UIView *card in voiceCell.contentView.subviews) for (UIView *view in card.subviews)
            if ([view isKindOfClass:WA2LevelControl.class]) level = (WA2LevelControl *)view;
        [self check:voiceToggle && !level && voiceToggle.bounds.size.height >= 44 name:@"character voice card has only an accessible on/off switch"];
        char *voiceEvent; while ((voiceEvent=wa2_phone_poll())) wa2_phone_free(voiceEvent);
        [voiceToggle sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
        voiceEvent=wa2_phone_poll(); [self check:voiceEvent && !strcmp(voiceEvent,"setting:char_voice0:0") name:@"character switch uses the existing voice preference"]; wa2_phone_free(voiceEvent);
        [menu.tableView setContentOffset:CGPointMake(0,200) animated:NO];
        [WA2Phone showMenu:menu.model];
        [self check:fabs(menu.tableView.contentOffset.y - 200) < 1 name:@"changing a character setting does not jump to the top"];
        menu.settingsPage = 0; [menu replaceModel:settingsBefore];
        __block NSInteger chosen = -1;
        [menu options:@"Scene layout" choices:@[@"Original framing", @"Portrait composition"] handler:^(NSInteger n) { chosen = n; }];
        [menu tableView:menu.tableView didSelectRowAtIndexPath:[NSIndexPath indexPathForRow:1 inSection:0]];
        [self check:chosen == 1 && [menu.title isEqual:@"Settings"] && !menu.presentedViewController name:@"themed choices commit and return without a system alert"];
        [menu options:@"Orientation" choices:@[@"Automatic", @"Portrait"] handler:^(NSInteger n) { chosen = n; }];
        [menu done];
        [self check:chosen == 1 && !menu.optionHandler && [menu.title isEqual:@"Settings"] name:@"Return cancels an option without changing its value"];
        [(WA2MenuController *)WA2Phone.menu.topViewController done];
        BOOL found = NO; char *event;
        while ((event = wa2_phone_poll())) { if (!strcmp(event, "dismiss")) found = YES; wa2_phone_free(event); }
        [self check:found name:@"sheet Done reaches engine command queue"];
        wa2_phone_present("{\"dismiss\":true}");
        wa2_phone_update("{\"mode\":\"story\",\"speaker\":\"\",\"text\":\"\",\"visible\":false,\"choices\":[{\"title\":\"Stay and listen a little longer\",\"action\":\"choice:0\",\"enabled\":false},{\"title\":\"Head back to the classroom\",\"action\":\"choice:1\",\"enabled\":true}]}");
    } else if (index == 4) {
        [self capture:@"native-choices"];
        [self check:!((UIButton *)WA2Phone.choices.arrangedSubviews[0]).enabled name:@"locked route choice stays disabled in UIKit"];
        UIButton *button = (UIButton *)WA2Phone.choices.arrangedSubviews[1];
        [button sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
        char *event = wa2_phone_poll();
        [self check:event && !strcmp(event, "choice:1") name:@"native choice reaches engine command queue"];
        wa2_phone_free(event);
        wa2_phone_update("{\"mode\":\"title\",\"choices\":[],\"status\":\"\"}");
    } else if (index == 5) {
        NSMutableDictionary *state = [WA2Phone.state mutableCopy];
        state[@"mode"] = @"story"; state[@"novel"] = @YES; state[@"visible"] = @YES;
        state[@"text"] = @"The snow settled quietly outside.\n\nThis story-directed page keeps its text over the scene, regardless of the dialogue-panel preference.";
        state[@"choices"] = @[]; state[@"opacity"] = @1;
        [NSUserDefaults.standardUserDefaults setBool:NO forKey:@"WA2FullScreenText"];
        [WA2Phone updateState:state]; [WA2Phone layoutIfNeeded];
        [self check:WA2Phone.reader.frame.origin.y < WA2Phone.safeAreaInsets.top + 20 && WA2Phone.reader.bounds.size.height > self.window.bounds.size.height * 0.6 name:@"script novel mode overrides dialogue layout preference"];
        [self check:WA2Phone.panel.hidden && WA2Phone.ornament.hidden name:@"novel page hides the dialogue-panel artwork"];
        [self capture:@"novel-reading"];
        state[@"novel"] = @NO; [WA2Phone updateState:state]; [WA2Phone layoutIfNeeded];
        [self check:!WA2Phone.panel.hidden && WA2Phone.reader.frame.origin.y > self.window.bounds.size.height * 0.45 name:@"leaving novel mode restores bounded dialogue"];
        [NSUserDefaults.standardUserDefaults setBool:YES forKey:@"WA2FullScreenText"]; [WA2Phone setNeedsLayout]; [WA2Phone layoutIfNeeded];
        [self check:WA2Phone.panel.hidden name:@"reader can opt into full-screen text independently of script mode"];
        state[@"bookPrefix"] = @"Earlier speaker\nEarlier paragraph.\n\n"; state[@"speaker"] = @"Current speaker";
        state[@"text"] = @"Current paragraph."; [WA2Phone updateState:state]; [WA2Phone layoutIfNeeded];
        [self check:[WA2Phone.dialogue.text isEqual:@"Earlier speaker\nEarlier paragraph.\n\nCurrent speaker\nCurrent paragraph."] name:@"book reading appends current dialogue to the existing history"];
        BOOL visibleReadingTitle=NO;
        for(UIView *view in WA2Phone.subviews)
            if(!view.hidden && [view isKindOfClass:UITextView.class] && [((UITextView *)view).text isEqual:@"WHITE ALBUM 2"])
                visibleReadingTitle=YES;
        [self check:!visibleReadingTitle && WA2Phone.imageButton.hidden && WA2Phone.speaker.text.length == 0 name:@"full-screen reading has no overlapping title close icon or duplicate speaker"];
        [self capture:@"continuous-reading"];
        NSString *readingText=[WA2Phone.dialogue.text copy];
        state[@"readerSpacing"]=@2;[WA2Phone updateState:state];
        NSParagraphStyle *readingStyle=[WA2Phone.dialogue.textStorage attribute:NSParagraphStyleAttributeName atIndex:0 effectiveRange:NULL];
        [self check:fabs(readingStyle.minimumLineHeight-WA2Phone.dialogue.font.pointSize*1.55)<0.01 && [WA2Phone.dialogue.text isEqual:readingText] name:@"reading spacing changes without replacing the passage"];
        state[@"readerSpacing"]=@1;[WA2Phone updateState:state];
        state[@"novel"]=@YES; state[@"text"]=@"Authored page."; [WA2Phone updateState:state]; [WA2Phone layoutIfNeeded];
        [self check:[WA2Phone.dialogue.text isEqual:@"Authored page."] name:@"authored novel pages retain their own page boundaries"];
        state[@"novel"]=@NO;
        [NSUserDefaults.standardUserDefaults setBool:NO forKey:@"WA2FullScreenText"];
        UIGraphicsImageRenderer *preview = [[UIGraphicsImageRenderer alloc] initWithSize:CGSizeMake(256,144)];
        UIImage *shot = [preview imageWithActions:^(UIGraphicsImageRendererContext *context) {
            [UIColor.blueColor setFill]; UIRectFill(CGRectMake(0,0,128,144));
            [UIColor.yellowColor setFill]; UIRectFill(CGRectMake(128,0,128,144));
        }];
        NSString *path = [self output:@"synthetic-save.png"]; [UIImagePNGRepresentation(shot) writeToFile:path atomically:YES];
        UIGraphicsImageRendererFormat *cardFormat = [UIGraphicsImageRendererFormat defaultFormat]; cardFormat.scale = 1;
        UIGraphicsImageRenderer *cardArt = [[UIGraphicsImageRenderer alloc] initWithSize:CGSizeMake(1264,192) format:cardFormat];
        WA2ThemeImages[@"sys_01010"] = [cardArt imageWithActions:^(UIGraphicsImageRendererContext *context) {
            [[UIColor colorWithRed:0.05 green:0.3 blue:0.4 alpha:1] setFill]; UIRectFill(CGRectMake(0,0,1264,192));
            [[UIColor colorWithWhite:1 alpha:0.25] setFill];
            [[UIBezierPath bezierPathWithOvalInRect:CGRectMake(750,8,80,80)] fill];
        }];
        NSString *longSaveText = [@"A long saved passage with a complete preview available in Details. " stringByPaddingToLength:1500 withString:@"The snow kept falling outside. " startingAtIndex:0];
        [WA2Phone showMenu:@{@"title":@"Load game", @"rows":@[
            @{@"kind":@"save",@"title":@"Slot 01",@"detail":longSaveText,@"thumbnail":path,@"action":@"load:0",@"occupied":@YES,@"enabled":@YES},
            @{@"kind":@"save",@"title":@"Slot 02",@"detail":@"Empty slot",@"thumbnail":@"",@"action":@"load:1",@"enabled":@NO}]}];
    } else if (index == 6) {
        [self capture:@"save-preview-slots"];
        WA2MenuController *menu = (WA2MenuController *)WA2Phone.menu.topViewController;
        UIView *back = menu.exitButton;
        [self check:back.window != nil && back.bounds.size.width >= 44 && back.bounds.size.height >= 44 name:@"save menu always provides a visible touch-sized Return control"];
        UITableViewCell *cell = [menu.tableView cellForRowAtIndexPath:[NSIndexPath indexPathForRow:0 inSection:0]];
        __block BOOL found = NO;
        for (UIView *card in cell.contentView.subviews) for (UIView *view in card.subviews)
            if ([view isKindOfClass:UIImageView.class] && ((UIImageView *)view).image && view.bounds.size.width == 128 && view.bounds.size.height == 72) found = YES;
        [self check:found name:@"occupied save displays stored 16:9 thumbnail in a compact rectangle"];
        UIImageView *art = (UIImageView *)[cell viewWithTag:913];
        UITextView *summary = (UITextView *)[cell viewWithTag:911];
        UIButton *details = (UIButton *)[cell viewWithTag:914];
        [art layoutIfNeeded];
        [self check:art.image != nil && art.contentMode == UIViewContentModeScaleAspectFit && art.clipsToBounds && UIEdgeInsetsEqualToEdgeInsets(art.image.capInsets, UIEdgeInsetsZero) name:@"save decorations retain their aspect ratio without stretch caps"];
        [self check:art.image.scale >= self.window.screen.scale && fabs(art.image.size.width-art.bounds.size.width)<0.5 && fabs(art.image.size.height-art.bounds.size.height)<0.5 name:@"save border renders at device resolution instead of magnifying a desktop row"];
        CGRect backOnScreen=[back convertRect:back.bounds toView:self.window];
        NSLog(@"WA2_BACK_FRAME %@ SAFE %@ BAR %@",NSStringFromCGRect(backOnScreen),NSStringFromUIEdgeInsets(self.window.safeAreaInsets),NSStringFromCGRect([menu.navigationController.navigationBar convertRect:menu.navigationController.navigationBar.bounds toView:self.window]));
        NSDictionary *geometry=@{@"back":NSStringFromCGRect(backOnScreen),@"windowSafe":NSStringFromUIEdgeInsets(self.window.safeAreaInsets),@"bar":NSStringFromCGRect([menu.navigationController.navigationBar convertRect:menu.navigationController.navigationBar.bounds toView:self.window]),@"barSafe":NSStringFromUIEdgeInsets(menu.navigationController.navigationBar.safeAreaInsets),@"viewSafe":NSStringFromUIEdgeInsets(menu.navigationController.view.safeAreaInsets)};
        [[NSJSONSerialization dataWithJSONObject:geometry options:0 error:nil] writeToFile:[self output:@"navigation-geometry.json"] atomically:YES];
        [self check:backOnScreen.origin.x > self.window.bounds.size.width/2 && CGRectGetMaxY(backOnScreen)<=self.window.bounds.size.height-self.window.safeAreaInsets.bottom+1
            name:@"Exit follows the original footer position with a safe touch target"];
        [self check:[menu.ribbon.asset isEqual:@"sys_02000"] && menu.ribbon.label.image!=nil name:@"Load uses the original Load heading resource"];
        [self check:cell.bounds.size.height <= 200 && summary.textContainer.maximumNumberOfLines == 4 name:@"long save passage remains a bounded card summary"];
        [self check:details.bounds.size.height >= 44 name:@"save details has a touch-sized alternative to truncated text"];
        [details sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
        [self check:menu.document.text.length == 1500 && [menu.parentModel[@"title"] isEqual:@"Load game"] name:@"save details retains the complete passage and its parent menu"];
        [menu done];
        [self check:[menu.model[@"title"] isEqual:@"Load game"] && menu.parentModel == nil name:@"return from save details restores the slot list"];
        char *event; while ((event=wa2_phone_poll())) wa2_phone_free(event);
        [menu tableView:menu.tableView didSelectRowAtIndexPath:[NSIndexPath indexPathForRow:1 inSection:0]];
        event=wa2_phone_poll(); [self check:!event name:@"empty load slot cannot load"]; wa2_phone_free(event);
        wa2_phone_present("{\"dismiss\":true}");
        wa2_phone_update("{\"mode\":\"title\",\"choices\":[],\"status\":\"\"}");
    } else if (index == 7) {
        NSMutableArray *voices = [NSMutableArray array];
        NSArray *names = @[@"Kitahara Haruki",@"Ogiso Setsuna",@"Touma Kazusa",@"Sugiura Koharu",@"Izumi Chiaki",@"Kazaoka Mari",@"Iizuka Takeya",@"Mizusawa Io",@"Other males",@"Other females"];
        for (NSInteger n = 0; n < names.count; n++) [voices addObject:@{@"title":names[n],@"kind":@"voice",@"page":@2,@"enabled":@YES,
            @"action":[NSString stringWithFormat:@"setting:char_voice%ld",(long)n],@"voiceOn":@(n != 1)}];
        [WA2Phone showMenu:@{@"title":@"Settings",@"rows":voices}];
        WA2MenuController *menu = (WA2MenuController *)WA2Phone.menu.topViewController;
        menu.settingsPage = 2; [menu replaceModel:menu.model];
    } else if (index == 8) {
        [self capture:@"grouped-voices"];
        WA2MenuController *menu = (WA2MenuController *)WA2Phone.menu.topViewController;
        BOOL contained = YES;
        for (UITableViewCell *cell in menu.tableView.visibleCells) for (UIView *card in cell.contentView.subviews) {
            contained &= card.bounds.size.height >= 110;
            for (UIView *control in card.subviews) if ([control isKindOfClass:UIControl.class])
                contained &= CGRectGetMaxY(control.frame) <= card.bounds.size.height + 1 && CGRectGetMinY(control.frame) >= 0;
        }
        [self check:contained name:@"settled voice panels retain consistent height and contain every control"];
        [self check:menu.ribbon.label.window != nil && !menu.ribbon.label.hidden name:@"voice page retains the original Options heading"];
        [self check:!WA2Phone.home.hidden && WA2Phone.homeStack.hidden && WA2Phone.homeBrand.hidden && WA2Phone.movieTapArea.hidden name:@"settings keeps the opaque title backdrop while hiding both native and desktop controls"];
        wa2_phone_present("{\"dismiss\":true}");
    } else if (index == 9) {
        [self capture:@"native-title"];
        [self check:!WA2Phone.home.hidden && !WA2Phone.menu name:@"dismissing settings restores the title controls"];
        [self check:WA2Phone.homeStack.arrangedSubviews.count == 4 && WA2Phone.homeBrand != nil name:@"title uses Continue for loading without a duplicate Load command"];
        UIButton *newGame = (UIButton *)WA2Phone.homeStack.arrangedSubviews[0];
        [self check:newGame.configuration.image != nil && [newGame viewWithTag:901].hidden name:@"title uses imported label artwork instead of duplicate text"];
        UIImageView *logo=(UIImageView *)WA2Phone.homeBrand;
        [self check:logo.image.size.height == 448 && logo.contentMode == UIViewContentModeScaleAspectFit name:@"title preserves the complete snowflake and wordmark"];
        [self check:newGame.bounds.size.height == 44 && newGame.configuration.image.size.height == 32 name:@"title labels retain readable size without enlarged desktop headings"];
        [self check:WA2Phone.homeSnow.emitterSize.height == self.window.bounds.size.height name:@"snowfall seeds the full title height rather than only the top edge"];
        [self check:CGRectGetMaxY(WA2Phone.homeStack.frame) <= self.window.bounds.size.height - WA2Phone.safeAreaInsets.bottom name:@"title controls fit inside the safe area"];
        [NSUserDefaults.standardUserDefaults setBool:NO forKey:@"WA2MenuAnimations"];
        [WA2Phone updateState:WA2Phone.state];
        [self check:WA2Phone.homeSnow.hidden && WA2Phone.homeSnow.birthRate == 0 name:@"menu animation preference immediately hides existing and new title snow"];
        [WA2Phone showMenu:@{@"title":@"Settings",@"rows":@[]}];
        [WA2Phone showMenu:@{@"title":@"Save loaded",@"message":[@"Some older passages keep their saved wording. " stringByPaddingToLength:1300 withString:@"Your story position and route progress are preserved. " startingAtIndex:0],@"notice":@YES,@"warning":@"translation"}];
        [NSUserDefaults.standardUserDefaults setObject:@"landscape" forKey:@"WA2Orientation"]; [WA2Phone requestOrientation];
    } else if (index == 10) {
        [self capture:@"warning-popup-landscape"];
        WA2NoticeView *notice = (WA2NoticeView *)WA2Phone.notice;
        [notice layoutIfNeeded];
        CGRect safe = UIEdgeInsetsInsetRect(notice.bounds, notice.safeAreaInsets);
        [self check:self.window.bounds.size.width > self.window.bounds.size.height name:@"warning rotation actually reaches landscape"];
        [self check:notice.superview == WA2Phone.menu.view && notice.superview.subviews.lastObject == notice name:@"warning is above the presented menu rather than beneath its dimming view"];
        [self check:notice && CGRectContainsRect(safe,notice.card.frame) && CGRectGetMaxY(notice.suppress.frame) <= notice.card.bounds.size.height name:@"warning popup and both actions remain inside landscape safe areas"];
        [self check:notice.body.scrollEnabled && notice.body.contentSize.height > notice.body.bounds.size.height name:@"long warning remains scrollable without growing outside its card"];
        [self check:notice.accessibilityViewIsModal && WA2Phone.menu != nil name:@"notice isolates touch and accessibility while retaining its parent menu"];
        char *event; while ((event=wa2_phone_poll())) wa2_phone_free(event);
        [notice.suppress sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
        event=wa2_phone_poll(); [self check:event && !strcmp(event,"notice_suppress:translation") && WA2Phone.notice == nil name:@"informational notice can be dismissed by category"]; wa2_phone_free(event);
        [self check:[WA2Phone.menu.topViewController.title isEqual:@"Settings"] name:@"closing a notice retains the exact underlying settings context"];
        [WA2Phone showMenu:@{@"title":@"Save unavailable",@"message":@"This save could not be read. Your original save has been kept.",@"notice":@YES}];
        [NSUserDefaults.standardUserDefaults setObject:@"portrait" forKey:@"WA2Orientation"]; [WA2Phone requestOrientation];
    } else if (index == 11) {
        [self capture:@"warning-popup-portrait"];
        WA2NoticeView *notice = (WA2NoticeView *)WA2Phone.notice;
        [self check:notice.suppress == nil && notice.accept.bounds.size.height >= 44 name:@"failed actions cannot be permanently hidden"];
        [self check:CGRectContainsRect(UIEdgeInsetsInsetRect(notice.bounds,notice.safeAreaInsets),notice.card.frame) name:@"notice relayout respects portrait safe areas"];
        char *event; while ((event=wa2_phone_poll())) wa2_phone_free(event);
        [notice.accept sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
        event=wa2_phone_poll(); [self check:event && !strcmp(event,"notice_close") name:@"notice Return reaches the engine without dismissing a menu"]; wa2_phone_free(event);
        UIGraphicsImageRenderer *ornament = [[UIGraphicsImageRenderer alloc] initWithSize:CGSizeMake(1248,208)];
        WA2ThemeImages[@"sys_00000"] = [ornament imageWithActions:^(UIGraphicsImageRendererContext *context) { [UIColor.whiteColor setFill]; UIRectFill(CGRectMake(984,16,112,112)); }];
        [NSUserDefaults.standardUserDefaults setBool:YES forKey:@"WA2MenuAnimations"];
        [NSUserDefaults.standardUserDefaults setInteger:0 forKey:@"WA2TapFeedback"];
        [self check:!WA2ShowTap(self.window,CGPointMake(100,100)) name:@"tap feedback can be turned off"];
        [NSUserDefaults.standardUserDefaults setInteger:1 forKey:@"WA2TapFeedback"];
        [self check:WA2ShowTap(self.window,CGPointMake(100,100)) name:@"tap feedback uses an available imported ornament"];
        for (int n=0;n<8;n++) WA2ShowTap(self.window,CGPointMake(100+n*10,100));
        NSArray *effects = [self.window.subviews filteredArrayUsingPredicate:[NSPredicate predicateWithBlock:^BOOL(UIView *view, NSDictionary *bindings) { return view.tag == 922; }]];
        [self check:effects.count == 4 && [effects indexOfObjectPassingTest:^BOOL(UIView *view, NSUInteger idx, BOOL *stop) { return view.userInteractionEnabled; }] == NSNotFound name:@"rapid tap effects are bounded and cannot intercept input"];
        event=wa2_phone_poll(); [self check:event == NULL name:@"visual feedback never sends an extra story command"]; wa2_phone_free(event);
        [NSUserDefaults.standardUserDefaults setBool:NO forKey:@"WA2MenuAnimations"];
        [self check:!WA2ShowTap(self.window,CGPointMake(100,100)) name:@"global animation preference also disables touch effects"];
    } else if (index == 12) {
        [NSUserDefaults.standardUserDefaults setBool:YES forKey:@"WA2MenuAnimations"];
        NSMutableDictionary *state=[WA2Phone.state mutableCopy];
        state[@"music"]=@{@"index":@2,@"level":@0.75}; [WA2Phone updateState:state];
        [WA2Phone showMenu:@{@"title":@"CG gallery",@"layout":@"grid",@"back":@"specials",@"rows":@[
            @{@"title":@"Illustration 001",@"thumbnail":[self output:@"synthetic-save.png"],@"action":@"extras:cg:0:0",@"enabled":@YES},
            @{@"title":@"Locked",@"action":@"extras:cg:1:0",@"enabled":@NO}]}];
    } else if (index == 13) {
        [self capture:@"specials-gallery"];
        WA2MenuController *menu=(WA2MenuController *)WA2Phone.menu.topViewController;
        UITableViewCell *cell=[menu.tableView cellForRowAtIndexPath:[NSIndexPath indexPathForRow:0 inSection:0]];
        NSArray *tiles=cell.contentView.subviews;
        [self check:tiles.count==2 && [tiles[0] isKindOfClass:UIButton.class] && !((UIButton *)tiles[1]).enabled name:@"gallery uses touch cards and leaves locked illustrations unavailable"];
        [self check:((UIButton *)tiles[0]).bounds.size.height>=44 name:@"gallery cards have touch-sized targets"];
        [self check:!menu.music.hidden && menu.music.track==2 && menu.music.level==0.75 name:@"menu music reflects actual playback and level state"];
        [menu done]; char *event=wa2_phone_poll(); [self check:event && !strcmp(event,"specials") name:@"gallery Return stays within Specials"]; wa2_phone_free(event);
        [WA2Phone showMenu:@{@"title":@"Illustration 001",@"layout":@"artwork",@"image":[self output:@"synthetic-save.png"],@"back":@"extras:gallery:0",@"rows":@[
            @{@"title":@"Previous",@"action":@"extras:cg:0:0",@"enabled":@NO},@{@"title":@"Next",@"action":@"extras:cg:0:1",@"enabled":@YES}]}];
    } else if (index == 14) {
        [self capture:@"specials-illustration"];
        WA2MenuController *menu=(WA2MenuController *)WA2Phone.menu.topViewController;
        [self check:menu.artwork.image.image!=nil && menu.artwork.image.contentMode==UIViewContentModeScaleAspectFit name:@"gallery preserves the full illustration without stretching"];
        [self check:menu.artwork.zoom.maximumZoomScale==4 && [menu.artwork viewForZoomingInScrollView:menu.artwork.zoom]==menu.artwork.image name:@"gallery supports pinch-to-zoom on the actual artwork"];
        [menu.artwork.zoom setZoomScale:2 animated:NO]; [menu.artwork resetZoom];
        [self check:menu.artwork.zoom.minimumZoomScale==1 name:@"gallery offers a full-image reset"];
        NSMutableDictionary *state=[WA2Phone.state mutableCopy]; state[@"music"]=@{@"index":@(-1),@"level":@0}; [WA2Phone updateState:state];
        [self check:menu.music.hidden name:@"stopping music removes stale track information"];
        [WA2Phone showMenu:@{@"dismiss":@YES,@"deferState":@YES}];
        [self check:WA2Phone.home.hidden && WA2Phone.dock.hidden name:@"game launch cannot restore an old title frame while waiting for fresh engine state"];
        state[@"mode"]=@"movie"; state[@"opening"]=@NO; state[@"skippableVideo"]=@YES; [WA2Phone updateState:state]; [WA2Phone layoutIfNeeded];
        [self check:!WA2Phone.movieTapArea.hidden && CGRectEqualToRect(WA2Phone.movieTapArea.frame, WA2Phone.bounds) && [WA2Phone.movieTapArea.accessibilityLabel isEqual:@"Skip video"] name:@"new-game cinematics expose a full-screen tap target with a VoiceOver label"];
        [self check:WA2Phone.movieDoubleTap.numberOfTapsRequired==2 name:@"native cinematic surface requires two taps"];
        [NSUserDefaults.standardUserDefaults setBool:NO forKey:@"WA2MenuAnimations"];
    } else if (index == 15) {
        NSMutableArray *rows=[NSMutableArray array];
        for (NSInteger n=0;n<16;n++) [rows addObject:@{@"title":n%2 ? @"Haruki" : @"",@"detail":[NSString stringWithFormat:@"Passage %02ld. …Well, putting all of that aside, the snow kept falling outside. This history keeps its original order.",(long)n],@"action":[NSString stringWithFormat:@"voice:%ld",(long)n],@"enabled":@YES}];
        [WA2Phone showMenu:@{@"title":@"Backlog",@"rows":rows}];
        [NSUserDefaults.standardUserDefaults setObject:@"portrait" forKey:@"WA2Orientation"]; [WA2Phone requestOrientation];
    } else if (index == 16) {
        [self capture:@"original-backlog-portrait"];
        WA2MenuController *menu=(WA2MenuController *)WA2Phone.menu.topViewController;
        [self check:!menu.backlogBacking.hidden && menu.backlogBacking.image!=nil && !menu.backlogScroll.hidden && !menu.tableView.showsVerticalScrollIndicator
            name:@"backlog uses one imported backing and its original scrollbar"];
        [self check:CGRectGetMaxX(menu.tableView.frame)<=CGRectGetMinX(menu.backlogScroll.frame) && CGRectGetMaxY(menu.backlogScroll.frame)<=CGRectGetMinY(menu.footer.frame)
            name:@"backlog scrollbar has a separate gutter and cannot cross the footer"];
        [self check:CGRectContainsRect(menu.backlogScroll.track.frame,menu.backlogScroll.thumb.frame) &&
            menu.backlogScroll.track.image.capInsets.top==4 && menu.backlogScroll.track.image.capInsets.bottom==4
            name:@"backlog thumb stays inside the track and its corners are not stretched"];
        UITableViewCell *cell=menu.tableView.visibleCells.lastObject;
        UITextView *body=(UITextView *)[cell viewWithTag:911]; UIButton *voice=(UIButton *)[cell viewWithTag:912];
        [self check:[body.text hasPrefix:@"Passage 15."] && cell.layer.borderWidth==0 && [cell viewWithTag:915]==nil
            name:@"chronological backlog opens on the latest passage without entry cards"];
        [self check:voice.frame.origin.x==0 && CGRectGetMaxX(voice.frame)<=body.frame.origin.x && voice.bounds.size.height>=44
            name:@"original voice icon stays left of text with a separate touch target"];
        char *event; while ((event=wa2_phone_poll())) wa2_phone_free(event);
        [voice sendActionsForControlEvents:UIControlEventPrimaryActionTriggered]; event=wa2_phone_poll();
        [self check:event && !strcmp(event,"voice:15") name:@"backlog voice icon retains the engine history index"]; wa2_phone_free(event);
        CGFloat oldOffset=menu.tableView.contentOffset.y;
        [menu.backlogScroll.up sendActionsForControlEvents:UIControlEventPrimaryActionTriggered];
        [self check:menu.tableView.contentOffset.y<oldOffset name:@"original scroll arrow moves to earlier dialogue"];
        [NSUserDefaults.standardUserDefaults setObject:@"landscape" forKey:@"WA2Orientation"]; [WA2Phone requestOrientation];
    } else if (index == 17) {
        [self capture:@"original-backlog-landscape"];
        WA2MenuController *menu=(WA2MenuController *)WA2Phone.menu.topViewController;
        [self check:menu.tableView.bounds.size.width<menu.view.bounds.size.width*0.75 && CGRectGetMinX(menu.backlogBacking.frame)>menu.view.safeAreaInsets.left
            name:@"landscape backlog restores the original centered reading column"];
        [self check:fabs(CGRectGetMaxY(menu.footer.frame)-menu.view.bounds.size.height)<0.5 && CGRectGetMaxY(menu.tableView.frame)<=CGRectGetMinY(menu.footer.frame)
            name:@"landscape scrolling stays above the physical-edge footer"];
    } else {
        NSArray *effects = [self.window.subviews filteredArrayUsingPredicate:[NSPredicate predicateWithBlock:^BOOL(UIView *view, NSDictionary *bindings) { return view.tag == 922; }]];
        [self check:effects.count == 0 name:@"finished tap effects release their views"];
        NSData *data = [NSJSONSerialization dataWithJSONObject:self.checks options:NSJSONWritingPrettyPrinted error:nil];
        [data writeToFile:[self output:@"checks.json"] atomically:YES];
        return;
    }
    dispatch_after(dispatch_time(DISPATCH_TIME_NOW, 2 * NSEC_PER_SEC), dispatch_get_main_queue(), ^{ [self stage:index + 1]; });
}
@end

int main(int argc, char **argv) {
    @autoreleasepool { return UIApplicationMain(argc, argv, nil, NSStringFromClass(GDTApplicationDelegate.class)); }
}
