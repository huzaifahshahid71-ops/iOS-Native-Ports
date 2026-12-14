#ifndef PORT_REMAKE_BRIDGE_ALIGN_H
#define PORT_REMAKE_BRIDGE_ALIGN_H
/* The remake bridge's story-flag alignment (P3; port/src/common/remake_bridge_align_pc.c), made on the player's
 * machine from the remake's own room scripts (port/remake_script.h) the way game data's
 * a dev-time script over the remake's tables does it:
 *  pass 1  function pairs: a remake script function and a GameCube EVT function with the same name in the same room
 *          file (remake namespace = GameCube file stem), weight 2, or sharing >= 2 message labels with Jaccard
 *          >= 0.5, weight 1. Each pair's ordered distinct flags are aligned (split at pairs already known; equal-length
 *          segments pair one to one), votes summed (x3 when a pair aligns one flag, +1 when both set it or both only
 *          test it), accepted at >= 2 votes (>= 1 from round 8) and >= 75% of the flag's votes; 14 rounds.
 *  pass 2  usage: a flag's message labels + story steps (of every function naming it) against the GameCube flags of
 *          the same area: best Jaccard >= 0.3 and twice the next, and the GameCube flag's best remake flag is it with
 *          1.5x margin; 3 rounds.
 * The remake side comes from the script modules under script/wld/fld/map/ (reached from MapId's rooms through the
 * modules' imports): rtScriptFuncGlobals for the flags; the function's statements (rtScriptFuncStmts) for message
 * labels, story steps (string literals, and a guard window's first step + the one after its last: gswfmap2 reads the
 * pushed strings themselves, so a few story features differ) and stores. The GameCube side is the committed "evtf"
 * joins (remake_bridge_keys.inc). Kept after the run for the story-flag rules (port/src/common/remake_flag_rules.inc):
 * the remake's declaration order of its story flags and words, and each function's flags, until
 * portRemakeBridgeAlignDone. */
#ifdef __cplusplus
extern "C" {
#endif

/* one aligned pair: gsw 0 story flag (GSWF), 1 story word (GSW); usage 0 pass 1 (s1 = the winning votes, s2 = all
 * votes for the remake flag), 1 pass 2 (s1 = the Jaccard, s2 = the shared features). Strings valid during the call */
typedef void (*PortRbAlignEmit)(void* user, int gsw, const char* remake, const char* gc, int usage, double s1,
                                double s2);

/* every story flag or word name ("GSWF_..."/"GSW_...") a read module declares or uses, as the modules are read (repeats
 * included; the string is valid during the call); may be NULL */
typedef void (*PortRbAlignName)(void* user, const char* name);

/* gcFuncs: the "evtf" joins' field strings (tab-separated: area, stem, evt name, by-name 0/1, GSWF list, GSW list,
 * stores, message labels, story steps; lists space-separated). rooms: MapId's room names. Takes the script reader's
 * lock (port/remake_script_prep.h; waits a while for the prep thread's load). Pairs are emitted per kind (GSWF then
 * GSW) in remake-name order. The number of remake script modules read; 0 none; -1 the reader's lock could not be
 * had (nothing emitted: the caller marks its table to be made again) */
int portRemakeBridgeAlign(const char* const* gcFuncs, int nGc, const char* const* rooms, int nRooms,
                          PortRbAlignEmit emit, PortRbAlignName names, void* user);

/* after a run that read modules, until portRemakeBridgeAlignDone (gsw 0 story flags, 1 story words):
 * the place of a remake name in the remake's declaration order (the read modules' declarations merged: the longest
 * module's list, then each name another module declares right after the one it follows there), -1 none; the name at a
 * place, NULL none */
int portRemakeBridgeAlignDeclIndex(int gsw, const char* name);
const char* portRemakeBridgeAlignDeclName(int gsw, int i);
/* the `which`-th remake function (walk order) of namespace `stem` named `name`: its distinct flags (or words) in
 * bytecode order, only those it stores when setOnly; the count (at most max written), -1 no such function */
int portRemakeBridgeAlignFuncFlags(const char* stem, const char* name, int which, int gsw, int setOnly,
                                   const char** out, int max);
void portRemakeBridgeAlignDone(void);

#ifdef __cplusplus
}
#endif
#endif
