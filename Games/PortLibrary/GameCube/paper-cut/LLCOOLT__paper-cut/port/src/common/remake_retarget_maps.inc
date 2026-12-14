/* Remake retarget (port/settings/hd/remake_retarget.h): per character, which GameCube part drives which remake bone,
 * which GameCube drawing picks which remake drawing, and which of our animations play this way. Names and our own
 * numbers only (the remake's bone, material, clip and texture names as keys, as the alias .inc files carry them:
 * port/remake_names.h).
 * Included once, by remake_retarget.cpp. Peach (c_peach_pc -> PCH) and Bowser (c_koopa_pc -> KPA) add their own
 * three tables and a row in kRetargetChars below. */

/* --- Play as Luigi: c_luigi_pc (tools/port/luigi_motions.py names its parts) -> the remake's LUG.
 * Both face -x at rest (the GameCube's "x is Luigi's back"; LUG's eyes sit at -x of its face pivot) and both turn
 * their parts about z, so a part's change from rest carries straight over. LUG's L side is the one toward the
 * camera (its left arm z +0.03, right arm -0.05; left foot +0.02, right foot -0.02): his front arm, hand and foot. */
static const rtgt::PartRow kRetargetPartsLuigi[] = {
    /* the body (overalls) glued to the GameCube's: hips, squash and the whole-body mover come with it */
    {"pPlane17", "#hd6e2a11069eef442", nullptr, 0.0f, 0.0f, 0.0f, 0.0f},
    /* the head (LUG's face pivot: cap, eyes, face, ear and their drawings hang from it), on the remake's neck */
    {"pPlane14", "#h74bb2cf92de2fd47", "#hd6e2a11069eef442", 0.0f, 0.0f, 0.0f, 0.0f},
    {"pPlane4", "#h13bbce90d37caf16", "#h74bb2cf92de2fd47", 0.0f, 0.0f, 0.0f, 0.0f},
    /* the eyes group (squashed for blinks and effort) */
    {"group1", "#h0038080a38835971", "#h74bb2cf92de2fd47", 0.0f, 0.0f, 0.0f, 0.0f},
    {"group1", "#h0038120a38836a6f", "#h74bb2cf92de2fd47", 0.0f, 0.0f, 0.0f, 0.0f},
    /* the arms on the remake's shoulders; the gloves glued to the GameCube's (r63_retarget2: carried by LUG's short
       arm, a 180-degree raise put his hands over his face, not up behind his head with the hammer) */
    {"pPlane16", "#hfeff2d2903e64754", "#hd6e2a11069eef442", 0.0f, 0.0f, 0.0f, 0.0f},
    {"pPlane3", "#h4f54e1da5a8166cd", nullptr, 0.0f, 0.0f, 0.0f, 0.0f},
    {"pPlane15", "#hfeff132903e61b26", "#hd6e2a11069eef442", 0.0f, 0.0f, 0.0f, 0.0f},
    {"pPlane2", "#h4f54c3da5a8133d3", nullptr, 0.0f, 0.0f, 0.0f, 0.0f},
    /* the shoes glued to the GameCube's (the legs' steps and tucks) */
    {"pPlane19", "#he98aaee1d1a520a6", nullptr, 0.0f, 0.0f, 0.0f, 0.0f},
    {"pPlane18", "#he98ac8e1d1a54cd4", nullptr, 0.0f, 0.0f, 0.0f, 0.0f},
};

static const rtgt::DrawRow kRetargetDrawsLuigi[] = {
    /* his open mouth (pPlane12, hidden at rest): LUG's open-mouthed face, the one its jumps and hurts use
       (N_JumpA1/A2, the hurt's middle). A GUESS by clip, not seen side by side yet */
    {"pPlane12", -1, 1, "#h73b232fb79c017e8", "Face.003"},
    /* both gloves fists while the hammer shows (the GameCube's glove is one fist drawing; Hammer_pc's handle end
       sits in it). The hammer base clip's frame 0 has his gloves' .002 pictures, LUG's OPEN palms (remake_tool dump: .001 are its
       fists, .003 a letter's grip, .004/.006 open), so r65 swung the hammer with two big flat hands, nothing held */
    {"Hammer_pc", -1, 1, "#hdb1770ba14b695b0", "#h41742acfa263f2e4.001"},
    {"Hammer_pc", -1, 1, "#hdb176eba14b6924a", "#h417430cfa263fd16.001"},
};

static const rtgt::MoveRow kRetargetMovesLuigi[] = {
    /* the field hammer (mot_hammer.c: wooden 1, Super 4, Ultra 7; 2/5/8 a wall hit; R from behind, as LUG has no
       back view: the front model, as his NPC row draws it). Base: a clip with face and eyes plain; its open
       hands become fists by the draw rows above while the hammer shows */
    {"M_H_1", "#h256c8d1b225b6aa3", rtgt::kField | rtgt::kHammer},
    {"M_H_1R", "#h256c8d1b225b6aa3", rtgt::kField | rtgt::kHammer},
    {"M_H_2", "#h256c8d1b225b6aa3", rtgt::kField | rtgt::kHammer},
    {"M_H_2R", "#h256c8d1b225b6aa3", rtgt::kField | rtgt::kHammer},
    {"M_H_4", "#h256c8d1b225b6aa3", rtgt::kField | rtgt::kHammer},
    {"M_H_4R", "#h256c8d1b225b6aa3", rtgt::kField | rtgt::kHammer},
    {"M_H_5", "#h256c8d1b225b6aa3", rtgt::kField | rtgt::kHammer},
    {"M_H_5R", "#h256c8d1b225b6aa3", rtgt::kField | rtgt::kHammer},
    {"M_H_7", "#h256c8d1b225b6aa3", rtgt::kField | rtgt::kHammer},
    {"M_H_7R", "#h256c8d1b225b6aa3", rtgt::kField | rtgt::kHammer},
    {"M_H_8", "#h256c8d1b225b6aa3", rtgt::kField | rtgt::kHammer},
    {"M_H_8R", "#h256c8d1b225b6aa3", rtgt::kField | rtgt::kHammer},
    /* the blow and its hold after the wind-up (mot_hammer.c: M_H_3 after M_H_1, 3A/3B the held charge; 6 and 9 the
       Super and Ultra ones). r63_retarget2: without them he stood up mid-swing */
    {"M_H_3", "#h256c8d1b225b6aa3", rtgt::kField | rtgt::kHammer},
    {"M_H_3A", "#h256c8d1b225b6aa3", rtgt::kField | rtgt::kHammer},
    {"M_H_3B", "#h256c8d1b225b6aa3", rtgt::kField | rtgt::kHammer},
    {"M_H_6", "#h256c8d1b225b6aa3", rtgt::kField | rtgt::kHammer},
    {"M_H_6A", "#h256c8d1b225b6aa3", rtgt::kField | rtgt::kHammer},
    {"M_H_6B", "#h256c8d1b225b6aa3", rtgt::kField | rtgt::kHammer},
    {"M_H_9", "#h256c8d1b225b6aa3", rtgt::kField | rtgt::kHammer},
    {"M_H_9A", "#h256c8d1b225b6aa3", rtgt::kField | rtgt::kHammer},
    {"M_H_9B", "#h256c8d1b225b6aa3", rtgt::kField | rtgt::kHammer},
    /* the battle hammers (the "@b" pack: Hammer, Super/Ultra, Quake, Piercing Blow ... ; M_H_12 is never drawn) */
    {"M_H_1A", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_1B", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_1C", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_2", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_2A", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_2B", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_3", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_4", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_5A", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_5B", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_5C", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_6", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_6A", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_6B", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_7", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_8", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_9A", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_9B", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_9C", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_10", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_10A", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_10B", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_11", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_13", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_14", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_15", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_16", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_17A", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_17B", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_17C", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_18A", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_18B", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_18C", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_19A", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_19B", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    {"M_H_19C", "#h256c8d1b225b6aa3", rtgt::kBattle | rtgt::kHammer},
    /* the spin jump's tuck and landing (mot_hip.c): a jump clip for the jump face (Face.003) and its cap (Cap.002) */
    {"M_A_1A", "#hdabaf5b2c1d8c991", rtgt::kField},
    {"M_A_1B", "#hdabaf5b2c1d8c991", rtgt::kField},
    /* battle: fists together, ready at his turn's start (M_C_3@b), and the guard itself (M_B_1: A in time,
       r62_retarget1's "[ac] guard" lines); his plain standing drawings */
    {"M_C_3", "N_WaitA1", rtgt::kBattle},
    /* the rest of the names LUG has no clip for (anim_parity.py remake --char LUG: "kind"; r63_remakemodes2 versus:
       79 with the retarget off). Bases GUESSES by clip: his jump face for the jumps (M_J_1A the take-off, M_J_5A
       and M_A_2C the rod's and the wind's hops), the hurt for the knocked-back guard (M_B_3), the sit for M_N_11,
       the nod for M_N_5A/B, his plain stand for the rest (guards, the stands M_S_4/5, the gaze M_I_Y, the battle
       appeals M_C_2A..C, M_N_B/C) */
    {"M_B_1", "N_WaitA1", rtgt::kField | rtgt::kBattle},
    {"M_B_2", "N_WaitA1", rtgt::kField | rtgt::kBattle},
    {"M_B_3", "#h4beebfd0860d9b79", rtgt::kField | rtgt::kBattle},
    {"M_J_1A", "N_JumpA1", rtgt::kField},
    {"M_J_5A", "N_JumpA1", rtgt::kField},
    {"M_A_2C", "N_JumpA1", rtgt::kField},
    {"M_S_4", "N_WaitA1", rtgt::kField},
    {"M_S_5", "N_WaitA1", rtgt::kField},
    {"M_I_Y", "N_WaitA1", rtgt::kField | rtgt::kBattle},
    {"M_N_11", "#hf53842ec80b2ff38", rtgt::kField},
    {"M_N_5A", "#h7bffb49cf9be6499", rtgt::kField},
    {"M_N_5B", "#h7bffb49cf9be6499", rtgt::kField},
    {"M_N_B", "N_WaitA1", rtgt::kField},
    {"M_N_C", "N_WaitA1", rtgt::kField | rtgt::kBattle},
    {"M_C_2A", "N_WaitA1", rtgt::kBattle},
    {"M_C_2B", "N_WaitA1", rtgt::kBattle},
    {"M_C_2C", "N_WaitA1", rtgt::kBattle},
};

/* the hammer: our own GameCube hammer plane (Hammer_pc), drawn by the game over LUG where our swing has it (model
   nullptr: remake_3d_pc.c keepPartDraw), its rank's drawing and its turn ours. r63_retarget2: the remake's spinning
   hammer sheet isn't a hammer alone but Mario's whole swing card (a little Mario showed at his chest), and the remake
   has no hammer of Luigi's */
static const rtgt::AttachRow kRetargetHammerLuigi = {
    "Hammer_pc", nullptr, "#h4f54e1da5a8166cd", nullptr, {1, 2, 2, 3}, 0.0f,
};

/* --- Play as Peach: c_peach_pc (tools/port/peach_motions.py names its parts) -> the remake's PCH, and her back file
 * c_peach_r_pc -> the remake's back model (rowModel draws the _r file from behind throughout; its bones carry names
 * of their own, so it has tables of its own). Both face -x at rest. PCH's bones all hang from Base, its hands before its shoulders in
 * the list (solve poses an anchor first wherever it sits). PCH's L side is toward the camera (left shoulder z +0.045,
 * left hand +0.06; right shoulder -0.02, right hand +0.03), as LUG's: her front arm. The moves are the 30 of Mario's that PCH has
 * no clip for (anim_parity.py remake --char PCH: "kind"); with them all here rowCovered keeps her on the remake. */
static const rtgt::PartRow kRetargetPartsPeach[] = {
    /* the whole body (locator2, pivot at her feet) on PCH's Base: the bones no row names (feet, lace) come with it,
       and the hop, the squash and the spin jump's turn */
    {"locator2", "Base", nullptr, 0.0f, 0.0f, 0.0f, 0.0f},
    /* the torso (locator4, pivot at the waist) and the skirt (group1, the waist) glued to the GameCube's */
    {"locator4", "#hd6e2a11069eef442", nullptr, 0.0f, 0.0f, 0.0f, 0.0f},
    {"group1", "#ha8fa2dba12928f11", nullptr, 0.0f, 0.0f, 0.0f, 0.0f},
    /* the head (locator3, the neck) on PCH's face pivot, carried by the torso: hair, eyes, mouth and earrings hang
       from it as the base clip has them */
    {"locator3", "#hab53a9677cd62d64", "#hd6e2a11069eef442", 0.0f, 0.0f, 0.0f, 0.0f},
    /* the front arm: the puffed sleeve (pPlane21, the shoulder) on the torso, the glove (pPlane25: forearm and hand
       drawn as one, as PCH's hand is) glued to the GameCube's (where our swing puts it, with the parasol); the back
       arm pPlane22 > pPlane19 the same. Her back file's gloves glued the same way */
    {"pPlane21", "#hc8da41016e5f3db2", "#hd6e2a11069eef442", 0.0f, 0.0f, 0.0f, 0.0f},
    {"pPlane25", "#h4f54e1da5a8166cd", nullptr, 0.0f, 0.0f, 0.0f, 0.0f},
    {"pPlane22", "#hc8da53016e5f5c48", "#hd6e2a11069eef442", 0.0f, 0.0f, 0.0f, 0.0f},
    {"pPlane19", "#h4f54c3da5a8133d3", nullptr, 0.0f, 0.0f, 0.0f, 0.0f},
};

static const rtgt::DrawRow kRetargetDrawsPeach[] = {
    /* eyes (pPlane14, pPlane13: 0 open, 3 shut, 5 wide): shut = the middle of PCH's own blink in N_WaitA1
       (.001 .002 .004 .003 .001). Wide has no plain counterpart: her open eyes. GUESSES by clip */
    {"pPlane14", 3, 1, "#h12f0e5e3e0a4b616", "EyeL.004"},
    {"pPlane13", 3, 1, "#h12f0dfe3e0a4abe4", "#h1a1e9f6c943d9a38.004"},
    /* mouth (pPlane15: 0 small, 1 smile, 2 open wide, 4 "o", 5 open round): her smile clip's .002, two other clips'
       open .006, her talk's .005. GUESSES by clip */
    {"pPlane15", 1, 1, "#h8bf7476307e456c0", "#hc9c371f95c92bc7c.002"},
    {"pPlane15", 2, 1, "#h8bf7476307e456c0", "#hc9c371f95c92bc7c.006"},
    {"pPlane15", 4, 1, "#h8bf7476307e456c0", "#hc9c371f95c92bc7c.005"},
    {"pPlane15", 5, 1, "#h8bf7476307e456c0", "#hc9c371f95c92bc7c.006"},
    /* gloves (pPlane25 front, pPlane19 back: 0 rest, 1 hand open, 8 a fist): a clip's open hands .002, her battle
       clip's hands for the fist. GUESSES by clip */
    {"pPlane25", 1, 1, "#hdb1770ba14b695b0", "#h41742acfa263f2e4.002"},
    {"pPlane25", 8, 1, "#hdb1770ba14b695b0", "#h41742acfa263f2e4.012"},
    {"pPlane19", 1, 1, "#hdb176eba14b6924a", "#h417430cfa263fd16.002"},
    {"pPlane19", 8, 1, "#hdb176eba14b6924a", "#h417430cfa263fd16.014"},
};

/* the moves (both files: rowCovered asks each for all of Mario's names). Base clips: N_WaitA1, the walks' walk clip,
   the guard's clip (her battle-ready hands and mouth; the remake's model has none, so its N_WaitA1). The "@b" names are
   battle only: M_J_1D, M_Z_10 and M_Z_11 have clips of hers in the field */
static const rtgt::MoveRow kRetargetMovesPeach[] = {
    {"M_B_1", "#hd6d357f7d9f53013", rtgt::kField | rtgt::kBattle},
    {"M_B_2", "#hd6d357f7d9f53013", rtgt::kField | rtgt::kBattle},
    {"M_A_1A", "N_WaitA1", rtgt::kField | rtgt::kBattle},
    {"M_A_1B", "N_WaitA1", rtgt::kField | rtgt::kBattle},
    {"M_Y_1", "N_WaitA1", rtgt::kField},
    {"M_Y_2", "N_WaitA1", rtgt::kField},
    {"M_Y_3", "N_WaitA1", rtgt::kField},
    {"M_J_5A", "N_WaitA1", rtgt::kField},
    {"M_J_5B", "N_WaitA1", rtgt::kField},
    {"M_S_4", "N_WaitA1", rtgt::kField},
    {"M_S_5", "N_WaitA1", rtgt::kField},
    /* (the R hammers play in her back file; here only so the front row counts them) */
    {"M_H_1R", "N_WaitA1", rtgt::kField},
    {"M_H_2R", "N_WaitA1", rtgt::kField},
    {"M_H_4R", "N_WaitA1", rtgt::kField},
    {"M_H_5R", "N_WaitA1", rtgt::kField},
    {"M_H_7R", "N_WaitA1", rtgt::kField},
    {"M_H_8R", "N_WaitA1", rtgt::kField},
    {"M_C_1R", "N_WaitA1", rtgt::kField | rtgt::kBattle},
    {"M_W_4A", "#h83f8958fca94a795", rtgt::kField},
    {"M_W_4B", "#h83f8958fca94a795", rtgt::kField},
    {"M_W_4C", "#h83f8958fca94a795", rtgt::kField},
    {"M_N_5A", "N_WaitA1", rtgt::kField},
    {"M_N_H", "N_WaitA1", rtgt::kField},
    {"M_J_1D", "N_WaitA1", rtgt::kBattle},
    {"M_Z_10", "N_WaitA1", rtgt::kBattle},
    {"M_Z_11", "N_WaitA1", rtgt::kBattle},
    /* the jump (take-off, rise, fall; the battle Jump's too): PCH has no jump clip, and the table's stand-ins
       (her stands ...) showed her standing idle in the air while ours raises the front arm (animation audit, r65
       r3d_retarget_peach_battle frames 997-1037): our motion, posed */
    {"M_J_1A", "N_WaitA1", rtgt::kField | rtgt::kBattle},
    {"M_J_1B", "N_WaitA1", rtgt::kField | rtgt::kBattle},
    {"M_J_1C", "N_WaitA1", rtgt::kField | rtgt::kBattle},
    /* the parasol swing from the front, field and battle (mot_hammer.c's names, as Luigi's): PCH's table played
       a stand-in (a guess) with no parasol, so r65 r3d_cover_peach hammer_a showed her standing with empty hands at
       the GameCube's blow. Our motion posed, her own GameCube parasol kept in the front glove (kRetargetHammerPeach) */
    {"M_H_1", "N_WaitA1", rtgt::kField | rtgt::kHammer},
    {"M_H_2", "N_WaitA1", rtgt::kField | rtgt::kHammer},
    {"M_H_3", "N_WaitA1", rtgt::kField | rtgt::kHammer},
    {"M_H_3A", "N_WaitA1", rtgt::kField | rtgt::kHammer},
    {"M_H_3B", "N_WaitA1", rtgt::kField | rtgt::kHammer},
    {"M_H_4", "N_WaitA1", rtgt::kField | rtgt::kHammer},
    {"M_H_5", "N_WaitA1", rtgt::kField | rtgt::kHammer},
    {"M_H_6", "N_WaitA1", rtgt::kField | rtgt::kHammer},
    {"M_H_6A", "N_WaitA1", rtgt::kField | rtgt::kHammer},
    {"M_H_6B", "N_WaitA1", rtgt::kField | rtgt::kHammer},
    {"M_H_7", "N_WaitA1", rtgt::kField | rtgt::kHammer},
    {"M_H_8", "N_WaitA1", rtgt::kField | rtgt::kHammer},
    {"M_H_9", "N_WaitA1", rtgt::kField | rtgt::kHammer},
    {"M_H_9A", "N_WaitA1", rtgt::kField | rtgt::kHammer},
    {"M_H_9B", "N_WaitA1", rtgt::kField | rtgt::kHammer},
    {"M_H_1A", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_1B", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_1C", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_2", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_2A", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_2B", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_3", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_4", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_5A", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_5B", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_5C", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_6", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_6A", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_6B", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_7", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_8", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_9A", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_9B", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_9C", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_10", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_10A", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_10B", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_11", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_13", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_14", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_15", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_16", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_17A", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_17B", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_17C", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_18A", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_18B", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_18C", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_19A", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_19B", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
    {"M_H_19C", "N_WaitA1", rtgt::kBattle | rtgt::kHammer},
};

/* the parasol from the front: her own GameCube parasol (Hammer_pc, a child of the front glove pPlane25), drawn by the
   game at the depth of PCH's front hand (remake_3d_pc.c keepPartDraw), as the back file's below */
static const rtgt::AttachRow kRetargetHammerPeach = {
    "Hammer_pc", nullptr, "#h4f54e1da5a8166cd", nullptr, {1, 2, 2, 3}, 0.0f,
};

/* her back file's rig (peach_motions.py: locator3 head, locator4 torso, left arm pPlane16 > pPlane18 > pPlane20 (the
   glove, the hammer's), right arm pPlane15 > pPlane17 > pPlane19, group1 skirt) on the remake's back model: shoulder, arm and hand
   bones of its own on each side; L at x < 0 as the GameCube's left (its left arm at x -0.62) */
static const rtgt::PartRow kRetargetPartsPeachBack[] = {
    {"locator2", "Base", nullptr, 0.0f, 0.0f, 0.0f, 0.0f},
    {"locator4", "#hab5d30bf4f9484b0", nullptr, 0.0f, 0.0f, 0.0f, 0.0f},
    {"group1", "#ha906a0a9759caad9", nullptr, 0.0f, 0.0f, 0.0f, 0.0f},
    {"locator3", "#he9ce14e857d19ffa", "#hab5d30bf4f9484b0", 0.0f, 0.0f, 0.0f, 0.0f},
    {"pPlane16", "#h318d19c83311fe20", "#hab5d30bf4f9484b0", 0.0f, 0.0f, 0.0f, 0.0f},
    {"pPlane18", "#hd5eb1a2c85eeb11e", "#h318d19c83311fe20", 0.0f, 0.0f, 0.0f, 0.0f},
    {"pPlane20", "#h281f55e8098877e5", nullptr, 0.0f, 0.0f, 0.0f, 0.0f},
    {"pPlane15", "#hd9771b9168bac7d2", "#hab5d30bf4f9484b0", 0.0f, 0.0f, 0.0f, 0.0f},
    {"pPlane17", "#hfb700ec5d0b7d4b4", "#hd9771b9168bac7d2", 0.0f, 0.0f, 0.0f, 0.0f},
    {"pPlane19", "#h60c171e9bd53bc2f", nullptr, 0.0f, 0.0f, 0.0f, 0.0f},
};

/* the same moves from behind; the field hammers with the remake's hammer in her left glove, as ours is */
static const rtgt::MoveRow kRetargetMovesPeachBack[] = {
    {"M_B_1", "N_WaitA1", rtgt::kField | rtgt::kBattle},
    {"M_B_2", "N_WaitA1", rtgt::kField | rtgt::kBattle},
    {"M_A_1A", "N_WaitA1", rtgt::kField | rtgt::kBattle},
    {"M_A_1B", "N_WaitA1", rtgt::kField | rtgt::kBattle},
    {"M_Y_1", "N_WaitA1", rtgt::kField},
    {"M_Y_2", "N_WaitA1", rtgt::kField},
    {"M_Y_3", "N_WaitA1", rtgt::kField},
    {"M_J_5A", "N_WaitA1", rtgt::kField},
    {"M_J_5B", "N_WaitA1", rtgt::kField},
    {"M_S_4", "N_WaitA1", rtgt::kField},
    {"M_S_5", "N_WaitA1", rtgt::kField},
    {"M_H_1R", "N_WaitA1", rtgt::kField | rtgt::kHammer},
    {"M_H_2R", "N_WaitA1", rtgt::kField | rtgt::kHammer},
    {"M_H_4R", "N_WaitA1", rtgt::kField | rtgt::kHammer},
    {"M_H_5R", "N_WaitA1", rtgt::kField | rtgt::kHammer},
    {"M_H_7R", "N_WaitA1", rtgt::kField | rtgt::kHammer},
    {"M_H_8R", "N_WaitA1", rtgt::kField | rtgt::kHammer},
    {"M_C_1R", "N_WaitA1", rtgt::kField | rtgt::kBattle},
    {"M_W_4A", "#h83f8958fca94a795", rtgt::kField},
    {"M_W_4B", "#h83f8958fca94a795", rtgt::kField},
    {"M_W_4C", "#h83f8958fca94a795", rtgt::kField},
    {"M_N_5A", "N_WaitA1", rtgt::kField},
    {"M_N_H", "N_WaitA1", rtgt::kField},
    {"M_J_1D", "N_WaitA1", rtgt::kBattle},
    {"M_Z_10", "N_WaitA1", rtgt::kBattle},
    {"M_Z_11", "N_WaitA1", rtgt::kBattle},
    /* the jump from behind (the table had a stand-in for M_J_1CR): our motion, as the front's */
    {"M_J_1AR", "N_WaitA1", rtgt::kField},
    {"M_J_1BR", "N_WaitA1", rtgt::kField},
    {"M_J_1CR", "N_WaitA1", rtgt::kField},
};

/* the hammer from behind: her own GameCube parasol (Hammer_pc, its rank's colours), drawn by the game over the remake's back model
   where our swing has it (r63_retarget2: the remake has no parasol; its hammer sheet showed a little Mario) */
static const rtgt::AttachRow kRetargetHammerPeachBack = {
    "Hammer_pc", nullptr, "#h281f55e8098877e5", nullptr, {1, 2, 2, 3}, 0.0f,
};

/* --- Play as Bowser: c_koopa_pc and his back file c_koopa_r_pc (tools/port/bowser_motions.py names its parts; the
 * back file is the same rig placed as seen from behind) -> the remake's KPA for both (no back model in his row).
 * Both face -x at rest. KPA's L side is toward the camera (his left arm's locator z +0.11, right arm -0.03; left foot +0.01,
 * right -0.01), as the GameCube's L_udewa / L_foot (his front shoulder and foot). The moves are the 26 of Mario's that KPA
 * has no clip for (anim_parity.py remake --char KPA: "kind"). No hammer among them, and his fire breath (M_A_2B,
 * M_A_3A/B@b) is the game's effect: nothing attached. */
static const rtgt::PartRow kRetargetPartsBowser[] = {
    /* the whole body (locator2) on KPA's Base: the bones no row names (his hands, the face's locators) come with it */
    {"locator2", "Base", nullptr, 0.0f, 0.0f, 0.0f, 0.0f},
    /* belly and all above (body, pivot at the hips) with the shell (koura1/2 hang from it) glued to the GameCube's */
    {"body", "#hd6e2a11069eef442", nullptr, 0.0f, 0.0f, 0.0f, 0.0f},
    {"body", "#h1187d3d2d21d7900", nullptr, 0.0f, 0.0f, 0.0f, 0.0f},
    /* the feet glued to the GameCube's (the stomps and steps) */
    {"L_foot", "#he98aaee1d1a520a6", nullptr, 0.0f, 0.0f, 0.0f, 0.0f},
    {"R_foot", "#he98ac8e1d1a54cd4", nullptr, 0.0f, 0.0f, 0.0f, 0.0f},
    /* the head (the neck) on KPA's face pivot, carried by the body: eyes, brows, hair hang from it */
    {"head", "#hc7f16f0b775a55a0", "#hd6e2a11069eef442", 0.0f, 0.0f, 0.0f, 0.0f},
    /* the front arm: the spiked band (L_udewa, the shoulder) on KPA's arm pivot, carried by the body; the arm (arme)
       on it; the hand (L_hand) carried by the arm. The back arm R_udewa > arme1 > R_hand the same */
    {"L_udewa", "#hdf8fe8d03cc769ef", "#hd6e2a11069eef442", 0.0f, 0.0f, 0.0f, 0.0f},
    {"arme", "#hfeff2d2903e64754", "#hdf8fe8d03cc769ef", 0.0f, 0.0f, 0.0f, 0.0f},
    {"L_hand", "#h7f25e93c09d14cbc", "#hfeff2d2903e64754", 0.0f, 0.0f, 0.0f, 0.0f},
    {"R_udewa", "#hdf8fded03cc758f1", "#hd6e2a11069eef442", 0.0f, 0.0f, 0.0f, 0.0f},
    {"arme1", "#hfeff132903e61b26", "#hdf8fded03cc758f1", 0.0f, 0.0f, 0.0f, 0.0f},
    {"R_hand", "#h7b203b3b767dfc12", "#hfeff132903e61b26", 0.0f, 0.0f, 0.0f, 0.0f},
};

static const rtgt::DrawRow kRetargetDrawsBowser[] = {
    /* eyes (eye: 0 glaring, 1 a happy arc, 2 angry, 3 wide, 4 shut): shut = KPA's own blink in N_WaitA1,
       wide = his surprise clip's picture. The others: his plain glare. GUESSES by clip; his jaw turns, KPA's mouth is a
       drawing, so the jaw isn't carried over */
    {"eye", 3, 1, "#hd3d33136b7b0bcb6", "#h9f992a7fe4a4ceba.005"},
    {"eye", 4, 1, "#hd3d33136b7b0bcb6", "#h9f992a7fe4a4ceba.006"},
};

/* base clips: N_WaitA1, the jumps' N_JumpA1, the hurt's hurt clip, the walks' walk clip. The "@b"-only ones are battle
   only (M_A_3A/B, M_A_4, M_A_6); M_A_2B only in the field */
static const rtgt::MoveRow kRetargetMovesBowser[] = {
    {"M_J_1A", "N_JumpA1", rtgt::kField},
    /* the spin jump: KPA's table plays its own jump clip upright (r63_retarget2 spin_10); ours turns him over */
    {"M_A_1A", "N_JumpA1", rtgt::kField | rtgt::kBattle},
    {"M_A_1B", "N_JumpA1", rtgt::kField | rtgt::kBattle},
    {"M_B_1", "N_WaitA1", rtgt::kField | rtgt::kBattle},
    {"M_B_2", "N_WaitA1", rtgt::kField | rtgt::kBattle},
    {"M_B_3", "N_WaitA1", rtgt::kField | rtgt::kBattle},
    {"M_D_2", "#h4beebfd0860d9b79", rtgt::kField | rtgt::kBattle},
    {"M_I_S", "N_WaitA1", rtgt::kField | rtgt::kBattle},
    {"M_I_Y", "N_WaitA1", rtgt::kField | rtgt::kBattle},
    {"M_A_2B", "N_WaitA1", rtgt::kField},
    {"M_J_5A", "N_JumpA1", rtgt::kField},
    {"M_J_5B", "N_JumpA1", rtgt::kField},
    {"M_S_4", "N_WaitA1", rtgt::kField},
    {"M_S_5", "N_WaitA1", rtgt::kField},
    {"M_W_6", "#h83f8958fca94a795", rtgt::kField},
    {"M_W_4B", "#h83f8958fca94a795", rtgt::kField},
    {"M_W_4C", "#h83f8958fca94a795", rtgt::kField},
    {"M_N_H", "N_WaitA1", rtgt::kField},
    {"M_A_3A", "N_WaitA1", rtgt::kBattle},
    {"M_A_3B", "N_WaitA1", rtgt::kBattle},
    {"M_A_4", "N_WaitA1", rtgt::kBattle},
    {"M_A_6", "N_WaitA1", rtgt::kBattle},
};

#define RETARGET_MAP(gc, parts, draws, moves, attach)                                                                 \
    {gc, parts, sizeof(parts) / sizeof(parts[0]), draws, sizeof(draws) / sizeof(draws[0]), moves,                     \
     sizeof(moves) / sizeof(moves[0]), attach}

static const rtgt::CharMap kRetargetChars[] = {
    RETARGET_MAP("c_luigi_pc", kRetargetPartsLuigi, kRetargetDrawsLuigi, kRetargetMovesLuigi, &kRetargetHammerLuigi),
    RETARGET_MAP("c_peach_pc", kRetargetPartsPeach, kRetargetDrawsPeach, kRetargetMovesPeach, &kRetargetHammerPeach),
    /* (from behind: no draw rows, the back model's clips change only hair, skirt and hands: its base clip's drawings) */
    {"c_peach_r_pc", kRetargetPartsPeachBack, sizeof(kRetargetPartsPeachBack) / sizeof(kRetargetPartsPeachBack[0]), nullptr,
     0, kRetargetMovesPeachBack, sizeof(kRetargetMovesPeachBack) / sizeof(kRetargetMovesPeachBack[0]),
     &kRetargetHammerPeachBack},
    RETARGET_MAP("c_koopa_pc", kRetargetPartsBowser, kRetargetDrawsBowser, kRetargetMovesBowser, nullptr),
    RETARGET_MAP("c_koopa_r_pc", kRetargetPartsBowser, kRetargetDrawsBowser, kRetargetMovesBowser, nullptr),
};

#undef RETARGET_MAP
