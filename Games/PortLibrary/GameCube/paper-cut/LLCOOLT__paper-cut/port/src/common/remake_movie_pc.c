/* The remake's movies' event commands (port/include/port/remake_movie.h), for the game's scripts on both backends;
 * the player itself is Aurora's (port/src/aurora/remake_movie_aurora.c). Headless has no player: every movie
 * reads as not available there, so the GameCube scenes play. */
#include "port/remake_movie.h"

#include "evt/evt_cmd.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"

#ifndef TTYD_BACKEND_AURORA
int portRemakeMovieAvailable(const char* name) {
    (void)name;
    return 0;
}
int portRemakeMovieStart(const char* name, int flags) {
    (void)name;
    (void)flags;
    return 0;
}
int portRemakeMoviePlaying(void) {
    return 0;
}
int portRemakeMovieTimeMs(void) {
    return -1;
}
void portRemakeMovieStop(void) {
}
void portRemakeMovieFrame(void) {
}
int portRemakeMovieCoversFrame(void) {
    return 0;
}
void portRemakeMovieMix(short* out, unsigned frames) {
    (void)out;
    (void)frames;
}
#endif

/* CALL(evt_port_movie_start, STRING(name), flags, LW(n)) */
USER_FUNC(evt_port_movie_start) {
    EvtWord* args = event->args;
    const char* name = (const char*)evtGetValue(event, args[0]);
    const int flags = (int)evtGetValue(event, args[1]);
    (void)isFirstCall;
    evtSetValue(event, args[2], portRemakeMovieStart(name, flags));
    return EVT_RETURN_DONE;
}

/* CALL(evt_port_movie_wait): blocks while a movie plays */
USER_FUNC(evt_port_movie_wait) {
    (void)event;
    (void)isFirstCall;
    return portRemakeMoviePlaying() ? EVT_RETURN_BLOCK : EVT_RETURN_DONE;
}

/* CALL(evt_port_movie_wait_ms, ms): blocks until the movie is ms in, or none plays */
USER_FUNC(evt_port_movie_wait_ms) {
    EvtWord* args = event->args;
    const int ms = (int)evtGetValue(event, args[0]);
    (void)isFirstCall;
    if (!portRemakeMoviePlaying()) {
        return EVT_RETURN_DONE;
    }
    return portRemakeMovieTimeMs() >= ms ? EVT_RETURN_DONE : EVT_RETURN_BLOCK;
}

/* CALL(evt_port_movie_stop) */
USER_FUNC(evt_port_movie_stop) {
    (void)event;
    (void)isFirstCall;
    portRemakeMovieStop();
    return EVT_RETURN_DONE;
}
