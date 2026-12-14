#ifndef PORT_REMAKE_STATES_H
#define PORT_REMAKE_STATES_H
/* Remake maps: the placed records' and the room model's load-time states (show / hide / resting clip; the room
 * model's bones hidden or shown), made at run time from the remake's own room scripts (port/remake_script.h, on the
 * prep thread: port/remake_script_prep.h) and the records' own flags (data_Mobj / data_Aobj +0x38, port/remake_elf.h),
 * never committed. The remake's flag names -> GameCube numbers come from the bridge table made on the player's
 * machine (port/remake_bridge.h portRemakeBridgeFlagPairs); committed: only our hand rules (remake_3d_staterules.inc,
 * tools/port/gen_remake_states.py). The rules are gen_remake_states.py's, row for row
 * (a condition's top-level "||" parts are rows of their own; a record with any row the port can't test keeps none),
 * plus the story steps a term leaves out of its window ("seq != STG3_31": exclGc), and the generator's helper tables
 * (story-window calls, phi splits, call words: remake_3d_staterules.inc). C++ only. */
#ifdef __cplusplus
#include <memory>
#include <string>
#include <vector>

struct PortRemakeStateRow {
    std::string room;   // the remake room (MapId)
    std::string record; // data_Mobj/Aobj record; for nodes the room model's bone, or "@map" (its resting clip)
    char act = 'S';     // 'S' show, 'H' hide, 'C' resting clip
    std::string clip;
    int layer = 0;      // the clip's layer (chr::ChangeAnime's 3rd argument): each layer keeps its own last clip
    int lo = 0, hi = 0; // the GameCube story window
    struct {
        int flag; // GSWF (-1 none) and its wanted value
        int want;
    } flags[4] = {{-1, 1}, {-1, 1}, {-1, 1}, {-1, 1}};
    struct {
        int word; // GSW (-1 none): (word + add) % mod (mod 0: none) op (== != > >= < <=) value
        int add, mod, op, val;
    } words[12] = {{-1, 0, 0, 0, 0}, {-1, 0, 0, 0, 0}, {-1, 0, 0, 0, 0}, {-1, 0, 0, 0, 0},
                   {-1, 0, 0, 0, 0}, {-1, 0, 0, 0, 0}, {-1, 0, 0, 0, 0}, {-1, 0, 0, 0, 0},
                   {-1, 0, 0, 0, 0}, {-1, 0, 0, 0, 0}, {-1, 0, 0, 0, 0}, {-1, 0, 0, 0, 0}};
    int peach = -1, koopa = -1; // the player is Peach / Bowser: -1 any, 0 not, 1 yes
    std::string bero[4];        // "=name" / "!name" ("" none): the entrance Mario came by
    std::string map[4];         // the same for the GameCube room
    struct {
        int item; // GameCube item (-1 none): carried (item::CheckPouch) 1 / not 0
        int want;
    } items[2] = {{-1, 1}, {-1, 1}};
    std::vector<int> exclGc;    // GameCube story steps inside lo..hi the row leaves out
};

struct PortRemakeStates {
    std::vector<PortRemakeStateRow> records, nodes; // sorted by (room, record), script order within one
    int recordsKept = 0, recordsSkipped = 0, nodesKept = 0, nodesSkipped = 0;
};

/* builds the tables from what the script reader holds; call with the script lock held (the prep hook does) */
PortRemakeStates portRemakeStatesBuild();
/* the tables made on the prep thread (nullptr until then, or without remake files); starts the prep (cheap) */
std::shared_ptr<const PortRemakeStates> portRemakeStatesGet();
/* one row as the old remake_3d_*.inc line (offline compare) */
std::string portRemakeStateRowText(const PortRemakeStateRow& r);
#endif
#endif
