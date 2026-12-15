// UIKit implementation of Plume's existing Apple window wrapper.
// Retain the upstream Plume MIT notice; mobile adaptation for PortLibrary.
#include "plume_apple.h"
#import <UIKit/UIKit.h>
#include <cmath>
#include <algorithm>
namespace plume {
struct UIKitWindowState {
    __weak UIWindow* window = nil;
    std::mutex mutex;
    CocoaWindowAttributes attrs{0,0,1,1};
    int refresh=60;
    std::atomic<bool> scheduled{false};
};
static void Update(const std::shared_ptr<UIKitWindowState>& s) {
    UIWindow* w=s->window;
    if(!w)return;
    CGRect b=w.bounds;
    UIScreen* screen=w.windowScene.screen;
    CGFloat scale=screen?screen.scale:w.contentScaleFactor;
    std::lock_guard<std::mutex> lock(s->mutex);
    s->attrs={(int)std::lround(b.origin.x),(int)std::lround(b.origin.y),
        std::max(1,(int)std::lround(b.size.width*scale)),std::max(1,(int)std::lround(b.size.height*scale))};
    if(screen)s->refresh=(int)screen.maximumFramesPerSecond;
}
static void Refresh(const std::shared_ptr<UIKitWindowState>& s,bool sync) {
    if([NSThread isMainThread]){Update(s);return;}
    if(sync){dispatch_sync(dispatch_get_main_queue(),^{Update(s);});return;}
    if(s->scheduled.exchange(true))return;
    dispatch_async(dispatch_get_main_queue(),^{Update(s);s->scheduled.store(false);});
}
RenderDeviceVendor getRenderDeviceVendor(uint64_t) { return RenderDeviceVendor::APPLE; }
CocoaWindow::CocoaWindow(void* w):state(std::make_shared<UIKitWindowState>()) {
    state->window=(__bridge UIWindow*)w;
    Refresh(state,true);
}
CocoaWindow::~CocoaWindow()=default;
void CocoaWindow::updateWindowAttributesInternal(bool sync){Refresh(state,sync);}
void CocoaWindow::updateRefreshRateInternal(bool sync){Refresh(state,sync);}
void CocoaWindow::getWindowAttributes(CocoaWindowAttributes* a) const {
    Refresh(state,false);std::lock_guard<std::mutex> lock(state->mutex);*a=state->attrs;
}
int CocoaWindow::getRefreshRate() const {
    Refresh(state,false);std::lock_guard<std::mutex> lock(state->mutex);return state->refresh;
}
void CocoaWindow::toggleFullscreen(){} // iOS uses the scene's full-screen layout.
}
