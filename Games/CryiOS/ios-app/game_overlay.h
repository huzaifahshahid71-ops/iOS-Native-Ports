#pragma once

#import <UIKit/UIKit.h>

namespace rex::gpu {
class IGraphicsSystem;
}

@interface CrysisGameOverlay : UIView
- (instancetype)initWithGraphics:(rex::gpu::IGraphicsSystem&)graphics;
- (void)refresh;
- (void)disconnect;
@end
