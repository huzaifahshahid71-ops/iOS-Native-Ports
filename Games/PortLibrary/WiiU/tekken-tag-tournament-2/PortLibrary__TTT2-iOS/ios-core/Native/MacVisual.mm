#import <AppKit/AppKit.h>
#import <QuartzCore/CAMetalLayer.h>
#import <Metal/Metal.h>
#include "EngineBridge.h"
#include "cafe/input.h"
#include <cstdio>
#include <string>
#include <cstdlib>
@interface GameView : NSView
@end
@implementation GameView { uint32_t bits; }
-(BOOL)acceptsFirstResponder{return YES;}
-(void)updateSurface {CAMetalLayer* m=(CAMetalLayer*)self.layer; if(!m)return; CGFloat scale=self.window.backingScaleFactor ?: 1; m.contentsScale=scale; m.drawableSize=CGSizeMake(self.bounds.size.width*scale,self.bounds.size.height*scale); TTT2SetMetalLayer((__bridge void*)m,(uint32_t)m.drawableSize.width,(uint32_t)m.drawableSize.height,60);}
-(void)setFrameSize:(NSSize)s{[super setFrameSize:s];[self updateSurface];}
-(uint32_t)button:(NSEvent*)e {using namespace cafe::os::vpad; switch(e.keyCode){case 123:return kLeft;case 124:return kRight;case 125:return kDown;case 126:return kUp;case 0:return kY;case 1:return kB;case 2:return kA;case 13:return kX;case 36:return kPlus;case 49:return kA;case 53:return kMinus;case 12:return kL;case 14:return kR;default:return 0;}}
-(void)keyDown:(NSEvent*)e{bits|=[self button:e];TTT2SetPad(bits,0,0,0,0);}
-(void)keyUp:(NSEvent*)e{bits&=~[self button:e];TTT2SetPad(bits,0,0,0,0);}
-(BOOL)resignFirstResponder{bits=0;TTT2SetPad(0,0,0,0,0);return [super resignFirstResponder];}
@end
@interface Delegate : NSObject<NSApplicationDelegate,NSWindowDelegate>
@property(strong) NSWindow* window;
@property(copy) NSString* game;
@property(copy) NSString* save;
@end
@implementation Delegate
-(void)applicationDidFinishLaunching:(NSNotification*)n{
 self.window=[[NSWindow alloc]initWithContentRect:NSMakeRect(0,0,1280,720) styleMask:NSWindowStyleMaskTitled|NSWindowStyleMaskClosable|NSWindowStyleMaskResizable|NSWindowStyleMaskMiniaturizable backing:NSBackingStoreBuffered defer:NO];self.window.title=@"TTT2 | Experimental Metal Preview";self.window.delegate=self;
 GameView* view=[[GameView alloc]initWithFrame:NSMakeRect(0,0,1280,720)];view.wantsLayer=YES;CAMetalLayer* metal=[CAMetalLayer layer];metal.device=MTLCreateSystemDefaultDevice();metal.pixelFormat=MTLPixelFormatBGRA8Unorm;view.layer=metal;self.window.contentView=view;[self.window center];[self.window makeKeyAndOrderFront:nil];[self.window makeFirstResponder:view];[view updateSurface];[NSApp activateIgnoringOtherApps:YES];
 int rc=TTT2StartEngine(self.game.fileSystemRepresentation,self.save.fileSystemRepresentation,0);fprintf(stderr,"Mac visual start=%d\n",rc);
 [NSTimer scheduledTimerWithTimeInterval:0.5 repeats:YES block:^(NSTimer* t){int s=TTT2EngineStatus(); if(s<0||s==3){self.window.title=[NSString stringWithFormat:@"TTT2 | engine ended %d",s];[t invalidate];}}];
}
-(BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication*)s{return YES;}
-(void)applicationWillTerminate:(NSNotification*)n{fflush(stderr);std::_Exit(0);}
@end
int main(int argc,char**argv){if(argc!=3)return 2;@autoreleasepool{NSApplication* app=[NSApplication sharedApplication];[app setActivationPolicy:NSApplicationActivationPolicyRegular];Delegate* d=[Delegate new];d.game=[NSString stringWithUTF8String:argv[1]];d.save=[NSString stringWithUTF8String:argv[2]];app.delegate=d;[app run];}return 0;}
