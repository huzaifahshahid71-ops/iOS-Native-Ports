#import <XCTest/XCTest.h>
#import "../ios/TPGameOverlay.h"
#import "../ios/TPSettings.h"
#include "ios_host.h"

@interface TPStickTestTouch : UITouch
@property(nonatomic) CGPoint stickLocation;
@end

@implementation TPStickTestTouch
- (CGPoint)locationInView:(UIView *)view { return self.stickLocation; }
@end

@interface TPFloatingStickTests : XCTestCase
@end

@implementation TPFloatingStickTests
- (void)testFloatingPickupAndRelease {
    TPSettings *settings = TPSettings.sharedSettings;
    BOOL floating = settings.floatingMoveStick, mirrored = settings.leftHanded;
    [self addTeardownBlock:^{
        settings.floatingMoveStick = floating;
        settings.leftHanded = mirrored;
    }];
    settings.floatingMoveStick = YES;
    settings.leftHanded = NO;
    TPGameOverlay *overlay = [[TPGameOverlay alloc] initWithFrame:CGRectMake(0, 0, 1200, 900)];
    [overlay layoutIfNeeded];
    CGPoint pickup = CGPointMake(465, 565);
    XCTAssertNil([overlay hitTest:pickup withEvent:nil]); // Ordinary frontend taps pass through.
    [UIView performWithoutAnimation:^{ [overlay updateForGameState:REG2_STATE_IN_GAME]; }];
    [overlay updateForGameState:REG2_STATE_IN_GAME | REG2_STATE_PAUSED];
    XCTAssertNil([overlay hitTest:pickup withEvent:nil]);
    [overlay updateForGameState:REG2_STATE_IN_GAME];
    UIView *stick = [overlay hitTest:pickup withEvent:nil];
    XCTAssertEqualObjects(stick.accessibilityIdentifier, @"move");
    if (!stick) return;
    UIView *disc = stick.subviews.firstObject;
    XCTAssertTrue(disc.hidden);
    CGPoint origin = [stick convertPoint:pickup fromView:overlay];
    TPStickTestTouch *touch = [[TPStickTestTouch alloc] init];
    touch.stickLocation = origin;
    NSSet *finger = [NSSet setWithObject:touch];
    __block CGPoint axes;
    [stick setValue:[^(float x, float y) { axes = CGPointMake(x, y); } copy] forKey:@"valueChanged"];
    [stick touchesBegan:finger withEvent:nil];
    XCTAssertFalse(disc.hidden);
    XCTAssertTrue(CGPointEqualToPoint(disc.center, origin));
    XCTAssertTrue(CGPointEqualToPoint(axes, CGPointZero));
    touch.stickLocation = CGPointMake(origin.x + stick.bounds.size.width / 4, origin.y);
    [stick touchesMoved:finger withEvent:nil];
    [stick setNeedsLayout];
    [stick layoutIfNeeded];
    XCTAssertEqualWithAccuracy(axes.x, 0.5, 0.001);
    XCTAssertGreaterThan(disc.subviews.firstObject.center.x, CGRectGetMidX(disc.bounds));
    touch.stickLocation = CGPointMake(origin.x, origin.y - stick.bounds.size.height);
    [stick touchesMoved:finger withEvent:nil];
    XCTAssertEqualWithAccuracy(axes.y, -1, 0.001);
    [stick touchesEnded:finger withEvent:nil];
    XCTAssertTrue(disc.hidden);
    XCTAssertTrue(CGPointEqualToPoint(axes, CGPointZero));
    settings.leftHanded = YES;
    [overlay setNeedsLayout];
    [overlay layoutIfNeeded];
    XCTAssertNil([overlay hitTest:pickup withEvent:nil]);
    CGPoint mirroredPickup = CGPointMake(overlay.bounds.size.width - pickup.x, pickup.y);
    XCTAssertEqual([overlay hitTest:mirroredPickup withEvent:nil], stick);
    [stick touchesBegan:finger withEvent:nil];
    [stick touchesCancelled:finger withEvent:nil];
    XCTAssertTrue(disc.hidden);
    settings.floatingMoveStick = NO;
    [overlay setNeedsLayout];
    [overlay layoutIfNeeded];
    XCTAssertFalse(disc.hidden);
    XCTAssertNil([overlay hitTest:mirroredPickup withEvent:nil]);
}
@end
