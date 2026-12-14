#ifndef PORT_LINUX_START_H
#define PORT_LINUX_START_H

/* What a start on Linux found (port/src/aurora/linux_start_aurora.c): the package (Flatpak, AppImage, plain),
 * the session (X11, Wayland, gamescope, Steam's Game Mode), the display sockets the program can reach, the
 * GPU's device nodes and the Vulkan drivers it can see, then the video driver SDL picked, the window, the
 * graphics adapter and the first frame. A Steam Deck player's "it won't start in Game Mode" told nothing of
 * which of these failed.
 *
 * Each goes to the log ("[linux] ..." lines), the flight recorder (a summary) and <user>/start_linux.txt,
 * written through as the start goes, so a start that never shows a window still leaves it. The one before is
 * kept as start_linux_last.txt: a start in Game Mode that failed, then one in Desktop Mode, leaves both.
 * Settings > General > Report a problem includes them. Nothing on other platforms. */

#ifdef __cplusplus
extern "C" {
#endif

#if defined(__linux__) && !defined(__ANDROID__)
/* main_aurora.c, before Aurora starts (userPath NULL: Aurora's default folder) */
void portLinuxStartBegin(const char* userPath);
/* main_aurora.c's log callback: Aurora's adapter lines and its warnings and errors while starting */
void portLinuxStartAuroraLog(int level, const char* message, unsigned int len);
/* main_aurora.c, once Aurora is up: the video driver and the window */
void portLinuxStartVideo(void);
/* the first frame drawn (gpu_start_aurora.c): the file is complete */
void portLinuxStartFirstFrame(const char* api);
#else
#define portLinuxStartBegin(userPath) ((void)0)
#define portLinuxStartAuroraLog(level, message, len) ((void)0)
#define portLinuxStartVideo() ((void)0)
#define portLinuxStartFirstFrame(api) ((void)0)
#endif

#ifdef __cplusplus
}
#endif

#endif
