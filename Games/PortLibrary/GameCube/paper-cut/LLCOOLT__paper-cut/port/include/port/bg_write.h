/* Small files written off the game thread (port/src/common/bg_write_pc.cpp): notes and records the game keeps
 * as it plays (the remake rooms' warm lists, the memory guard's record), appended or replaced by one writer thread in
 * the order asked. A file's open and close cost the game thread whole frames where a scanner reads each file as it
 * closes (a PC: up to seconds per open at a room change, 12-05), and nothing waits for these. Paths are UTF-8. */
#pragma once

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* data appended to path (made when missing, and its folder) */
void portBgAppend(const char* path, const char* data, size_t n);
/* path's whole contents replaced with data (written to path.new, then renamed over it: never half a file) */
void portBgReplace(const char* path, const char* data, size_t n);
/* every write asked so far done (before a write the game does itself to the same file, or an exit) */
void portBgFlush(void);
/* The log's lines out to its file at most every 50 ms, and at each frame's end (portLogFlushFrame): the remake's log
 * macros flushed stdout after every line, and a room change's hundreds of lines (the sweep's "house covers" ones)
 * were a write each, 3.8 s of gor_01's game thread on a PC whose scanner reads the log as it grows (12-05) */
void portLogFlushSoon(void);
void portLogFlushFrame(void);
/* Windows, the log a file on disk (a test's, RecompLauncher's logs folder): stdout made a pipe that a thread of its own
 * empties into that file (12-05: a room's first seconds shown held a 5.7 s frame, the game thread in one fflush's
 * WriteFile while the PC's disk was busy and the process otherwise idle; 2,600 places flush the log). A write then
 * waits only when 4 MB are still unwritten. STD_OUTPUT_HANDLE stays the file (processes this one starts write there).
 * Elsewhere, or $TTYD_LOGPIPE=0: nothing changes */
void portLogPipeStart(void);
/* (a crash's report, an exit) what the pipe still holds written to the file, waiting at most ms */
void portLogPipeDrain(unsigned ms);
/* the same without stdio (a crash's filter, a watch thread while another may hold stdout's lock, before
 * TerminateProcess): the pipe's bytes in the file, waiting at most ms. exit, _Exit and ExitProcess need neither: a TLS
 * callback writes what stdout's buffer and the pipe still hold as the process ends */
void portLogPipeSettle(unsigned ms);

#ifdef __cplusplus
}
#endif
