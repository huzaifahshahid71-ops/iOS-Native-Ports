/* Remake maps: the rooms the remake's mesh stands in for (remake_3d.cpp), names and numbers only, one file per area
 * (remake_3d_rooms_<area>.inc, read when it exists: a room packet adds its area's file and touches nothing shared).
 * Each area file is read twice: with REMAKE_PASS 1 its definitions (keep lists, swaps), with REMAKE_PASS 2 its rows:
 *
 *   #if REMAKE_PASS == 1
 *   static const char* const kKeepHei00[] = {"isi_0", ..., nullptr};
 *   static const Swap kSwapHei00[] = {{"dokan", "mobj/common/<record key>", "", 0.1f, 0.0f, 0.0f}, {}};
 *   #else
 *       {"hei_00", "hei_00", 9.9f, -306.0f, 74.0f, 0.0f, 0.0f, kKeepHei00, kSwapHei00},
 *   #endif
 *
 * A row: the GameCube room, the remake's file (map/field/<name>.bfres.zst), the transform from its units to the
 * GameCube room's (scale, then a move and a turn about y; fitted with TTYD_REMAKE_MAP_BOTH=1, TTYD_REMAKE_MAP_FIT and
 * TTYD_REMAKE_MAP_LOG), the GameCube objects the room's scripts move, turn, hide or recolour (rels/<area>/src/
 * <room>.c's evt_mapobj_* calls; they stay the GameCube's), and the GameCube objects drawn as the remake's own
 * object models at their place (nullptr: none; a swap's scale is 0.1 at the room's size, as the part's own matrix
 * carries the map's 10x draw). The remake's names are kept as keys (port/remake_names.h). */
#define REMAKE_PASS 1
#if __has_include("remake_3d_rooms_aaa.inc")
#include "remake_3d_rooms_aaa.inc"
#endif
#if __has_include("remake_3d_rooms_aji.inc")
#include "remake_3d_rooms_aji.inc"
#endif
#if __has_include("remake_3d_rooms_bom.inc")
#include "remake_3d_rooms_bom.inc"
#endif
#if __has_include("remake_3d_rooms_dou.inc")
#include "remake_3d_rooms_dou.inc"
#endif
#if __has_include("remake_3d_rooms_eki.inc")
#include "remake_3d_rooms_eki.inc"
#endif
#if __has_include("remake_3d_rooms_end.inc")
#include "remake_3d_rooms_end.inc"
#endif
#if __has_include("remake_3d_rooms_gon.inc")
#include "remake_3d_rooms_gon.inc"
#endif
#if __has_include("remake_3d_rooms_gor.inc")
#include "remake_3d_rooms_gor.inc"
#endif
#if __has_include("remake_3d_rooms_gra.inc")
#include "remake_3d_rooms_gra.inc"
#endif
#if __has_include("remake_3d_rooms_hei.inc")
#include "remake_3d_rooms_hei.inc"
#endif
#if __has_include("remake_3d_rooms_hom.inc")
#include "remake_3d_rooms_hom.inc"
#endif
#if __has_include("remake_3d_rooms_jin.inc")
#include "remake_3d_rooms_jin.inc"
#endif
#if __has_include("remake_3d_rooms_jon.inc")
#include "remake_3d_rooms_jon.inc"
#endif
#if __has_include("remake_3d_rooms_kpa.inc")
#include "remake_3d_rooms_kpa.inc"
#endif
#if __has_include("remake_3d_rooms_las.inc")
#include "remake_3d_rooms_las.inc"
#endif
#if __has_include("remake_3d_rooms_moo.inc")
#include "remake_3d_rooms_moo.inc"
#endif
#if __has_include("remake_3d_rooms_mri.inc")
#include "remake_3d_rooms_mri.inc"
#endif
#if __has_include("remake_3d_rooms_muj.inc")
#include "remake_3d_rooms_muj.inc"
#endif
#if __has_include("remake_3d_rooms_nok.inc")
#include "remake_3d_rooms_nok.inc"
#endif
#if __has_include("remake_3d_rooms_pik.inc")
#include "remake_3d_rooms_pik.inc"
#endif
#if __has_include("remake_3d_rooms_rsh.inc")
#include "remake_3d_rooms_rsh.inc"
#endif
#if __has_include("remake_3d_rooms_tik.inc")
#include "remake_3d_rooms_tik.inc"
#endif
#if __has_include("remake_3d_rooms_tou.inc")
#include "remake_3d_rooms_tou.inc"
#endif
#if __has_include("remake_3d_rooms_usu.inc")
#include "remake_3d_rooms_usu.inc"
#endif
#if __has_include("remake_3d_rooms_win.inc")
#include "remake_3d_rooms_win.inc"
#endif
#if __has_include("remake_3d_rooms_yuu.inc")
#include "remake_3d_rooms_yuu.inc"
#endif
#undef REMAKE_PASS
#define REMAKE_PASS 2
static const Room kRemakeRooms[] = {
    {"", "", 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, nullptr, nullptr}, // (never matches; the table is never empty)
#if __has_include("remake_3d_rooms_aaa.inc")
#include "remake_3d_rooms_aaa.inc"
#endif
#if __has_include("remake_3d_rooms_aji.inc")
#include "remake_3d_rooms_aji.inc"
#endif
#if __has_include("remake_3d_rooms_bom.inc")
#include "remake_3d_rooms_bom.inc"
#endif
#if __has_include("remake_3d_rooms_dou.inc")
#include "remake_3d_rooms_dou.inc"
#endif
#if __has_include("remake_3d_rooms_eki.inc")
#include "remake_3d_rooms_eki.inc"
#endif
#if __has_include("remake_3d_rooms_end.inc")
#include "remake_3d_rooms_end.inc"
#endif
#if __has_include("remake_3d_rooms_gon.inc")
#include "remake_3d_rooms_gon.inc"
#endif
#if __has_include("remake_3d_rooms_gor.inc")
#include "remake_3d_rooms_gor.inc"
#endif
#if __has_include("remake_3d_rooms_gra.inc")
#include "remake_3d_rooms_gra.inc"
#endif
#if __has_include("remake_3d_rooms_hei.inc")
#include "remake_3d_rooms_hei.inc"
#endif
#if __has_include("remake_3d_rooms_hom.inc")
#include "remake_3d_rooms_hom.inc"
#endif
#if __has_include("remake_3d_rooms_jin.inc")
#include "remake_3d_rooms_jin.inc"
#endif
#if __has_include("remake_3d_rooms_jon.inc")
#include "remake_3d_rooms_jon.inc"
#endif
#if __has_include("remake_3d_rooms_kpa.inc")
#include "remake_3d_rooms_kpa.inc"
#endif
#if __has_include("remake_3d_rooms_las.inc")
#include "remake_3d_rooms_las.inc"
#endif
#if __has_include("remake_3d_rooms_moo.inc")
#include "remake_3d_rooms_moo.inc"
#endif
#if __has_include("remake_3d_rooms_mri.inc")
#include "remake_3d_rooms_mri.inc"
#endif
#if __has_include("remake_3d_rooms_muj.inc")
#include "remake_3d_rooms_muj.inc"
#endif
#if __has_include("remake_3d_rooms_nok.inc")
#include "remake_3d_rooms_nok.inc"
#endif
#if __has_include("remake_3d_rooms_pik.inc")
#include "remake_3d_rooms_pik.inc"
#endif
#if __has_include("remake_3d_rooms_rsh.inc")
#include "remake_3d_rooms_rsh.inc"
#endif
#if __has_include("remake_3d_rooms_tik.inc")
#include "remake_3d_rooms_tik.inc"
#endif
#if __has_include("remake_3d_rooms_tou.inc")
#include "remake_3d_rooms_tou.inc"
#endif
#if __has_include("remake_3d_rooms_usu.inc")
#include "remake_3d_rooms_usu.inc"
#endif
#if __has_include("remake_3d_rooms_win.inc")
#include "remake_3d_rooms_win.inc"
#endif
#if __has_include("remake_3d_rooms_yuu.inc")
#include "remake_3d_rooms_yuu.inc"
#endif
};
#undef REMAKE_PASS
