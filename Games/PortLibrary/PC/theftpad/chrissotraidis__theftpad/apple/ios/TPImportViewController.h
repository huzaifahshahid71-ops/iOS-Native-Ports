#pragma once

#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

/* The first-launch screen: TheftPad needs the owner's GTA2 data before the
 * game can load. It runs inside SDL_main, before reg2.framework is loaded. */
@interface TPImportViewController : UIViewController

/* Shows the screen over SDL's launch window and returns once the game data
 * is installed. */
+ (void)runUntilGameDataInstalled;

@end

/* The document picker and progress alert the three-dot menu's import uses
 * while the game is running. */
@interface TPImportPresenter : NSObject <UIDocumentPickerDelegate>

/* Picks a folder or file in Files (or takes source when given), imports it,
 * then calls completion with nil or the error. */
- (void)importFrom:(nullable NSURL *)source
       presentedBy:(UIViewController *)presenter
        completion:(void (^)(NSString *_Nullable error))completion;

@end

NS_ASSUME_NONNULL_END
