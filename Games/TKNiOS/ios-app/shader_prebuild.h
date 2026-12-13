#pragma once

#import <UIKit/UIKit.h>

// Copies the shader store bundled with the app (ShaderStore/<TITLEID>.xsh and .metal.xpso) into
// the renderer's cache, unless the cache already holds at least as much. Call before the title
// launches.
void SeedShaderStore();

// Covers the window with a progress screen and asks the Metal driver to build every stored shader
// and pipeline before the title starts. Returns the screen, or nil when the Metal driver is not in
// use. Call after the app is initialised and before LaunchTitle.
UIView* BeginShaderPrebuild(UIWindow* window);

// Removes the progress screen once LaunchTitle has returned.
void EndShaderPrebuild(UIView* screen);
