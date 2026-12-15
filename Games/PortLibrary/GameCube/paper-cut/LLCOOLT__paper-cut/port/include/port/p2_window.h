#ifndef PORT_P2_WINDOW_H
#define PORT_P2_WINDOW_H

/* Multiplayer > Player 2 in their own window (GitHub #52): renders players 2-4's camera view into a second
 * SDL window while keeping player 1's view full-screen in the main window. Off by default; off online. */

#ifdef __cplusplus
extern "C" {
#endif

int portP2WindowSetting(void);
int portP2WindowActive(void);
int portP2WindowShift(float viewShift[3]);

/* Aurora side (p2_window_aurora.c): captures P2's scene into an EFB copy before P1's draw */
void portP2WindowCapture(void);

/* Window side (p2_window.cpp; stubs in headless.c) */
void portP2WindowPresentFrame(const void* rgba, int w, int h);
void portP2WindowDraw(void);
int portP2WindowEvent(const void* sdlEvent);
void portP2WindowShutdown(void);

#ifdef __cplusplus
}
#endif

#endif
