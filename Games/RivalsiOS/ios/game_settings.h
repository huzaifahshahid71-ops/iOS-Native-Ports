#pragma once

#import <UIKit/UIKit.h>

#include <string>
#include <vector>

void AppendGraphicsPreferences(std::vector<std::string>& arguments);
UIView* RivalsSettingsPanel(BOOL showHUD, void (^setHUDVisible)(BOOL), dispatch_block_t dismiss);
