/* Remake models: Mario's paper forms that the remake has a model of (packet C2), names and numbers only.
 *
 * A paper form is the GameCube's paper overlay (p_* files, attached by marioPaperOn or a battle script) textured
 * with the character captured offscreen. With Remake models on, every overlay wears the remake's character
 * (portRemakePaperCapture); where the remake has its own model of the form, that model is drawn in the overlay's
 * place instead (remake_3d_pc.c portRemakeModelDraw), keyed here by the overlay's GameCube file, playing the
 * overlay's animation (by these tables) at the overlay's frame. The character's own pose, collision and timing stay
 * the game's; the size is Mario's (sizeOf "a_mario", so the form is in the remake Mario's units).
 * A GameCube animation missing here: the overlay (the GameCube's paper, wearing the remake's Mario) for it.
 *
 * Pairs by the remake's clip lengths against the GameCube's (GameCube frames; the remake's lengths are read from the
 * player's files, compared on a dev machine, not written here): the plane's and the boat's fold and flight, the
 * tube's roll up, rolling (loop) and unroll (shorter: it holds its last frame for the GameCube's last ones), the
 * spring's three jumps, their loops and its falls. GUESS (no length to pair): PM_J_1C/1D (held, 0) and PM_J_1E (the
 * battle wind-up, 16).
 * Not here (the overlay wearing the remake's Mario): p_slit (side-step / lying in bed), p_dokan_x/y (pipes: the
 * remake's pipe clips run several times the GameCube's 18-20, and the GameCube's timing is kept), p_b_st, and
 * Mario's p_bibi.
 * p_bibi (sinking into a shadow and rising out of it: Vivian's Shade Fist, Veil and field move, Marilyn's and Beldam's
 * comings and goings) -> the remake's shadow strip, a model of its own whose clips hold each character's picture
 * (remake_3d_pc.c shadowPaperAnim names the overlay's animation by the character: "c_vivian:PM_B_1" the sink,
 * PM_B_2 the rise). It is drawn at the characters' shared size. Left as the overlay, Vivian rose as a flat card
 * instead of stretching up out of her shadow as in the remake.
 * The remake's second tube and its transform model are unused.
 * The tube and the spring have one GameCube file for every Emblem: they wear MAR.M's (the plain colours) then; a
 * row per colour would need the Emblem known here (GUESS that the remake's tube/bellows sheets differ by Emblem).
 *
 * p_kaiten_h (Spin Hammer) -> the remake's own spinning hammer sheet: three pictures drawn into it per hammer level
 * (its pictures 001-003 wooden, 004-006 Super, 007-009 Ultra: stand, wind-up, spin) on a 5-joint strip that bends,
 * with a wind-up, a hold and a spin clip per hammer level N and charge c (in battle, b_mario M_H_2A-C, 6A-C, 10A-C,
 * the charge-1 three). The GameCube overlay has one of each: P_H_1A (12, scrubbed through the charge levels
 * in the field), P_H_1B (12 loop: full charge, or the battle's hold), P_H_1C (10, the spin). remake_3d_pc.c
 * spinPaperAnim names the overlay's animation "kaiten_L<N>C<c>_<1 wind-up | 2 hold | 3 spin>" with the frame to
 * play, and these rows take it to the remake's clip. Unused: the M_ clips (pictures 010-018; GUESS a mirrored
 * set), the "swing stop" A4/B4/C4 and "hit" K1/L1/M1 (no GameCube animation of their own). */
static const AnimAlias kAnims_p_kaiten_h[] = {
    {"kaiten_L1C1_1", "#h49bcd61e5ca43a8a"}, {"kaiten_L1C1_2", "#h49bcd51e5ca438d7"}, {"kaiten_L1C1_3", "#h49bcd41e5ca43724"},
    {"kaiten_L1C2_1", "#h49af3e1e5c98ade6"}, {"kaiten_L1C2_2", "#h49af3d1e5c98ac33"}, {"kaiten_L1C2_3", "#h49af3c1e5c98aa80"},
    {"kaiten_L1C3_1", "#h49b2c61e5c9bcad5"}, {"kaiten_L1C3_2", "#h49b2c31e5c9bc5bc"}, {"kaiten_L1C3_3", "#h49b2c41e5c9bc76f"},
    {"kaiten_L2C1_1", "#h49c03e1e5ca72119"}, {"kaiten_L2C1_2", "#h49c03b1e5ca71c00"}, {"kaiten_L2C1_3", "#h49c03c1e5ca71db3"},
    {"kaiten_L2C2_1", "#h49b64a1e5c9ee0f8"}, {"kaiten_L2C2_2", "#h49b64d1e5c9ee611"}, {"kaiten_L2C2_3", "#h49b64c1e5c9ee45e"},
    {"kaiten_L2C3_1", "#h49d4c21e5cb8aa6f"}, {"kaiten_L2C3_2", "#h49d4c31e5cb8ac22"}, {"kaiten_L2C3_3", "#h49d4c41e5cb8add5"},
    {"kaiten_L3C1_1", "#h49c3c21e5caa373c"}, {"kaiten_L3C1_2", "#h49c3c51e5caa3c55"}, {"kaiten_L3C1_3", "#h49c3c41e5caa3aa2"},
    {"kaiten_L3C2_1", "#h49d8461e5cbbc092"}, {"kaiten_L3C2_2", "#h49d8451e5cbbbedf"}, {"kaiten_L3C2_3", "#h49d8441e5cbbbd2c"},
    {"kaiten_L3C3_1", "#h49dbce1e5cbedd81"}, {"kaiten_L3C3_2", "#h49dbcb1e5cbed868"}, {"kaiten_L3C3_3", "#h49dbcc1e5cbeda1b"},
};
static const AnimAlias kAnims_p_bibi[] = {
    {"c_vivian:PM_B_1", "#h51a35fc1199f7ceb"},   {"c_vivian:PM_B_2", "#hdee7122751cb4660"},
    {"c_maririn:PM_B_1", "#hb3039d2038a9de6b"},  {"c_maririn:PM_B_2", "#h5fd0dac9106ef2e0"},
    {"c_majyorin:PM_B_1", "#h2a6f824b6b9eea53"}, {"c_majyorin:PM_B_2", "#hc3748bb25da05508"},
};
static const AnimAlias kAnims_p_hikohki[] = {
    {"PM_P_1A", "#h95746f3e6411df12"},
    {"PM_P_1B", "#h95746e3e6411dd5f"},
};
static const AnimAlias kAnims_p_hune[] = {
    {"PM_H_1A", "#h95746f3e6411df12"},
    {"PM_H_1B", "#h95746e3e6411dd5f"},
};
static const AnimAlias kAnims_p_roll[] = {
    {"PM_R_1A", "#h38cde32236d7ea07"},
    {"PM_R_1B", "#h38cde42236d7ebba"},
    {"PM_R_1C", "#h38cde52236d7ed6d"},
};
static const AnimAlias kAnims_p_jyabara[] = {
    {"PM_J_1A", "N_JumpA1"},
    {"PM_J_1B", "#hdabaf5b2c1d8c991"},
    {"PM_J_2A", "#hdabaf4b2c1d8c7de"},
    {"PM_J_2B", "#hdabaf7b2c1d8ccf7"},
    {"PM_J_3A", "#hdabaf6b2c1d8cb44"},
    {"PM_J_3B", "#hdabaf9b2c1d8d05d"},
    {"PM_J_1C", "#heb970e35d8871924"}, /* GUESS */
    {"PM_J_1D", "#heb970e35d8871924"}, /* GUESS */
    {"PM_J_1E", "#ha4fe89d88a0a7871"},   /* GUESS */
    {"PM_J_1F", "#ha4fe89d88a0a7871"},
    {"PM_J_1G", "#ha4fe86d88a0a7358"},
    {"PM_J_1H", "#ha4fe87d88a0a750b"},
};

/* inside kRemakeChars: gc (the overlay's file), model, back, size from, GameCube height, fit, flags, aliases, also,
   prefix, texture set (MAR.M holds the forms' pictures; MAR.L / MAR.W / MAR.WL the Emblem colours, packet C1: the
   overlays' _g / _y / _v files follow marioGetColor 1 L, 2 W, 3 both) */
#define REMAKE_PAPER_ROW(gc, code, anims, set) \
    {gc, REMAKE_PC(code), nullptr, "a_mario", 23.5f, 1.3f, kPaper, REMAKE_ANIMS(anims), nullptr, nullptr, set}
#define REMAKE_ROWS_PAPER \
    REMAKE_PAPER_ROW("p_hikohki", "#hb120c59e2bf5a27e", kAnims_p_hikohki, "MAR.M"), \
    REMAKE_PAPER_ROW("p_hikohki_g", "#hb120c59e2bf5a27e", kAnims_p_hikohki, "MAR.L"), \
    REMAKE_PAPER_ROW("p_hikohki_y", "#hb120c59e2bf5a27e", kAnims_p_hikohki, "MAR.W"), \
    REMAKE_PAPER_ROW("p_hikohki_v", "#hb120c59e2bf5a27e", kAnims_p_hikohki, "MAR.WL"), \
    REMAKE_PAPER_ROW("p_hune", "#hf7e7bd9e24986086", kAnims_p_hune, "MAR.M"), \
    REMAKE_PAPER_ROW("p_hune_g", "#hf7e7bd9e24986086", kAnims_p_hune, "MAR.L"), \
    REMAKE_PAPER_ROW("p_hune_y", "#hf7e7bd9e24986086", kAnims_p_hune, "MAR.W"), \
    REMAKE_PAPER_ROW("p_hune_v", "#hf7e7bd9e24986086", kAnims_p_hune, "MAR.WL"), \
    REMAKE_PAPER_ROW("p_roll", "#hf1e91c922e5966df", kAnims_p_roll, "MAR.M"), \
    REMAKE_PAPER_ROW("p_jyabara", "#hdf21bb0cd5e5b090", kAnims_p_jyabara, "MAR.M"), \
    REMAKE_PAPER_ROW("p_kaiten_h", "#h67ebc5b7cd478f30", kAnims_p_kaiten_h, nullptr), \
    {"p_bibi", REMAKE_PC("#h9033b0ad42be6f19"), nullptr, nullptr, 0.0f, 1.0f, kPaper, REMAKE_ANIMS(kAnims_p_bibi), nullptr},
