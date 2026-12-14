#pragma once

#import <UIKit/UIKit.h>

NS_ASSUME_NONNULL_BEGIN

@class TPGameOverlay;

@protocol TPGameOverlayDelegate <NSObject>
/* Pick a GTA2 folder or file in Files and import it (restarts TheftPad). */
- (void)gameOverlayRequestsGameDataImport:(TPGameOverlay *)overlay;
/* Import what the user put in Files › TheftPad › Import. */
- (void)gameOverlayRequestsGameDataFolderImport:(TPGameOverlay *)overlay;
/* Remove the imported game data; saves and settings stay. */
- (void)gameOverlayRequestsGameDataRemoval:(TPGameOverlay *)overlay;
/* Copy the saves into the Files-visible TheftPad folder. */
- (void)gameOverlayRequestsSaveBackup:(TPGameOverlay *)overlay;
/* Share the current and previous session logs. */
- (void)gameOverlayRequestsDiagnosticLog:(TPGameOverlay *)overlay;
/* Version, upstream revision and credits. */
- (void)gameOverlayRequestsAbout:(TPGameOverlay *)overlay;
@end

/* UIKit overlay above the game: SunPad's three-dot menu, touch-control
 * settings and layout editor, with GTA2's controls (movement and aiming
 * sticks, FIRE, JUMP, ENTER, HORN, weapon cycling, GAS, BRAKE and PAUSE).
 * The controls drive TPVirtualPad, reG2's gamepad input. */
@interface TPGameOverlay : UIView

@property(nonatomic, weak, nullable) id<TPGameOverlayDelegate> delegate;
/* reG2's reg2_GameState, read when pausing and resuming. */
@property(nonatomic, assign, nullable) int (*gameStateReader)(void);

- (instancetype)initWithFrame:(CGRect)frame NS_DESIGNATED_INITIALIZER;
- (instancetype)initWithCoder:(NSCoder *)coder NS_UNAVAILABLE;

/* reG2's REG2_STATE_* flags: which controls show and what they say. */
- (void)updateForGameState:(int)state;

/* Opens or closes reG2's pause menu in a game in progress, pressing Start
 * until the game shows the change. */
- (void)setGamePaused:(BOOL)paused;

/* Every touch control released (interruptions, background). */
- (void)clearTouchInput;

/* Re-evaluates the connected controllers after a foreground resume. */
- (void)refreshControllerVisibility;

@end

NS_ASSUME_NONNULL_END
