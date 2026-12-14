// Simulator fixture only. Metal 4 is absent from the simulator SDK.
// Compile the real main.m/front_ios.m; fail if empty startup touches a backend.
// This file is never linked into the public device IPA.
#import <UIKit/UIKit.h>
#include <stdio.h>
#include <stdlib.h>

static void unexpected(const char *name) {
    fprintf(stderr,"EMPTY_SHELL_UNEXPECTED_BACKEND_CALL %s\n",name);
    abort();
}
int dm_main(int argc,char **argv) { (void)argc;(void)argv;unexpected("dm_main");return 1; }
void dm_host_preload_start(int argc,char **argv) { (void)argc;(void)argv;unexpected("preload"); }
UIView *dm_gamepad_view(CGRect frame) { (void)frame;unexpected("gamepad");return nil; }
void dm_gamepad_reset(void) { unexpected("gamepad_reset"); }
void guest_clock_freeze_for(int reason,int on) { (void)reason;(void)on;unexpected("clock"); }
void dm_focus_set(int state) { (void)state;unexpected("focus"); }
void dm_audio_suspend(int on) { (void)on;unexpected("audio"); }
void dm_gfx_suspend(int on) { (void)on;unexpected("graphics"); }
