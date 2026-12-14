// remake_3d.cpp's C entry points, one feature per file (hot files split, 0.6.0): every *.inc here is #included,
// by file name, at the end of remake_3d.cpp's last extern "C" block (CMakeLists.txt ttyd_fragment_list writes the
// list), so each file sees all of remake_3d.cpp's state (sRoom, sRoomModel, kRemakeRooms ...) as if written there.
//
// A new entry point: a file <feature>.inc here with its definitions, its declarations in a header of its own
// (port/settings/hd/remake_3d_api/<feature>.h, included by the files that call it, not remake_3d_internal.h) and,
// when the headless build needs it, its stubs in port/src/headless/platform/remake_3d_stubs/<feature>.c (compiled
// on its own: port/src/headless is globbed), never appended to remake_3d_headless.c. A new file needs a reconfigure
// (the build does it: the folders are globbed with CONFIGURE_DEPENDS).
