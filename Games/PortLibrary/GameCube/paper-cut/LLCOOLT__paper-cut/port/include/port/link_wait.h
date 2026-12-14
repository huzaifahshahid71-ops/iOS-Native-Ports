#pragma once
/* Linking a game or a folder (the remake's files, Super Paper Mario, Sticker Star, a folder Android's picker gave)
 * without a frozen or black window (port/src/common/link_wait_pc.c). The work runs on a thread of its own while
 * the window shows its stage, in the "Preparing graphics" look (port/settings/features/warmup.cpp): what is being
 * linked, a count and a bar where the work gives one (portLinkProgress), a spinner otherwise, and Cancel where
 * cancelling is safe. Nothing is shown for work done within a quarter of a second.
 *
 * The stage can only be presented between frames, on the frame's thread (a page's button is inside its window):
 * so a page or a menu row asks with portLinkLater, and the work runs at the start of the next frame
 * (portLinkFrame). Without a window (the headless build), or asked where no frame can be presented, the work
 * runs where it was asked, as before.
 *
 * The log: "[link] <what>: started", "[link] <what>: shown after N ms" (the stage up), "[link] <what>: done in
 * N ms (n files)" or "... cancelled ...". */
#ifdef __cplusplus
extern "C" {
#endif

/* work(user) now, behind the stage headed what (English: translated as it is drawn). 1 done, 0 cancelled. Inside
 * another link's work: run at once, as part of it. */
int portLinkRun(const char* what, void (*work)(void* user), void* user, int cancellable);
/* work(user) behind the stage at the start of the next frame, then done(user, 1 done / 0 cancelled) there
 * (either may be NULL). From any code on the frame's thread; with no window, both run now. */
void portLinkLater(const char* what, void (*work)(void* user), void (*done)(void* user, int ok), void* user,
                   int cancellable);
/* a link under way or waiting for the next frame */
int portLinkBusy(void);

/* The work's own (its thread): how far it is (total <= 0: a count alone), whether Cancel is safe from now, and
 * whether it was asked (the work stops as soon as it can). No link under way: nothing. */
void portLinkProgress(int done, int total);
void portLinkSetCancellable(int on);
int portLinkCancelled(void);
/* the heading from now (a folder found to be the remake's: "Linking the remake's files"); a string that lasts */
void portLinkSetWhat(const char* what);
/* Work that isn't files read (the game's sounds measured at the first start, sfx_levels_pc.c): the count's line as a
 * format of done and total ("Preparing: %d of %d"; NULL the files' count), the note under it (NULL the files'), and
 * whether any button, key, click or tap stops it (cancellable, with no Cancel button of its own). English, translated
 * as drawn; strings that last. Each link starts with the files' look. */
void portLinkSetLook(const char* countFormat, const char* note, int anyPressStops);

/* The stage's: what it says (1 while a link runs) */
typedef struct PortLinkState {
    const char* what;
    int done, total; /* portLinkProgress's (total <= 0: none) */
    int listed;      /* files a folder's listing has found so far (Android's picker), 0 none */
    int cancellable, cancelled;
    const char* countFormat; /* portLinkSetLook's (NULL: the files' look) */
    const char* note;
    int anyPressStops;
} PortLinkState;
int portLinkState(PortLinkState* out);
void portLinkCancel(void);

/* The window's (warmup.cpp, registered at start): runs work(user) on a thread of its own and presents the stage
 * until it is done; 0 when no frame can be presented here (work not run: it runs inline). */
typedef int (*PortLinkPresenter)(void (*work)(void* user), void* user);
void portLinkSetPresenter(PortLinkPresenter presenter);
/* Each frame's start, between frames (vi_aurora.c portAuroraBeginFrame, through warmup.cpp's portLinkUiFrame):
 * the links asked for run. */
void portLinkFrame(void);
void portLinkUiFrame(void);

#ifdef __cplusplus
}
#endif
