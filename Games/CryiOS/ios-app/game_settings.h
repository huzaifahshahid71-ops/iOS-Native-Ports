#pragma once

#import <UIKit/UIKit.h>

#include <string>
#include <vector>

void AppendGraphicsPreferences(std::vector<std::string>& arguments);
UIView* CreateCrysisSettingsPanel(BOOL showHUD, void (^setHUDVisible)(BOOL), void (^close)(void));
