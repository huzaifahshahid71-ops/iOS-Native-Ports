/* Remake maps: the credits (end), remake_3d_rooms.inc's format. The GameCube's end_00 is one hidden 10-unit plane
 * (the init script hides pPlane1) under a fixed camera at (0, 0, 545) looking at the origin (fovy 25) on black; the
 * credits are 2D. The remake's end_00 is a curtained stage: the proscenium (relief, frame, arch) stands at its
 * z 9-10, the opening about x -26..26, y 0..28 within the frame's -30..30, -5..38; the stage floor (y 0) runs back to
 * z -31, the hall's floor (y -5) forward to z 60, with the black side drapes round it. Not a fit (nothing of
 * the GameCube's to fit to): placed for the GameCube's camera, scale 10 as every room, the frame's middle (y 16.5) on
 * the camera's line and the proscenium 1050 in front of the camera (the frame -5..38 fills about nine tenths of the
 * picture's height; 16:9 shows the walls to about x +-41). The placed props: the front
 * curtain (z 7: played by port/src/common/remake_end_pc.c: Wait, Open at the roll's start, Close on the last
 * picture), the screen at the back (z -25), a spotlight (no mesh; hidden
 * at rest, so listed in "shows"); the soap bubbles, seats, TEC and illumination records
 * have no model in the dump. */
#if REMAKE_PASS == 1
static const char* const kShowEnd00[] = {"#h3e25b8c1ad102df2", nullptr};
#else
    // end_00: placed for the GameCube's fixed camera (10, 0 -165 -605, no turn): the proscenium fills the picture
    {"end_00", "end_00", 10.0f, 0.0f, -165.0f, -605.0f, 0.0f, nullptr, nullptr, nullptr, nullptr, nullptr, kShowEnd00},
#endif
