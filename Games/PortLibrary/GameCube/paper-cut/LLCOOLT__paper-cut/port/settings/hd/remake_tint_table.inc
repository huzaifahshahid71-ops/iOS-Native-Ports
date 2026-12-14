// Remake Wardrobe tint (remake_tint.cpp): which part of each remake model is which Wardrobe slot. Names and numbers
// only, measured over the player's own dump on this machine (scratch tint/: the parts' colours as HSL, each rule's
// mask on contact sheets of the model's textures). A model's back model takes its front model's rules.
//
// REGION(model, slot, hue, half, soft, satMin, lMin, lMax, ref h, s, l, only, never, differs, satMax)
//   the texels of hue within half (fading out over soft more), at least satMin saturated, as light as lMin to lMax
//   (cosmetics.cpp's Region); ref the part's usual colour (its shading moves with it). only / never: texture-name
//   prefixes, ';'-separated ("" none). differs: the remake's own alternate texture set the part changes in
//   ("<model>.<differs>.bntx.zst"), "" none: a texel is the part only where that set's texture differs from the
//   model's own (Mario's cap and shirt change in his L emblem set, his overalls in his W set: no hammer band, no
//   tongue, no shoe is ever taken for them).
// INK(model, slot, lMax, band, step, never, seeds)
//   the outline: from every opaque texel at the silhouette darker than lMax (HSL lightness), inward over texels
//   within step (RGB distance) of the colour it started at, at most band x the texture's larger side deep; never:
//   texture-name prefixes without one (eyes, the Tattle book, tears), or boxes of a texture without one (a face's
//   eye openings). seeds: the model's own ink colours
//   ("r,g,b;..."), a line starting only within 24 of one ("" any dark: Mario's lists his, so the hammer's
//   wood-brown line in his pose pictures keeps its colour). A list entry "Prefix@x0,y0,x1,y1" is a box of the
//   texture (0..1 across and down). GREY(model, slot, lMin, lMax, satMax, ref l, only, never): a colourless part.

// Mario (MAR and its back model; textures MAR.M): cap and shirt red, its dark rim and highlights (L set); overalls blue (W
// set); ink (60,46,26), his gloves' (75,77,85), up to ~4% of a texture deep (Face.010: 21 of 522)
REGION("MAR", PORT_COSMETIC_CAP, 8.f, 22.f, 8.f, 0.2f, 0.06f, 0.66f, 10.f, 0.84f, 0.52f, "", "#hb120c59e2bf5a27e", "L", 1.f)
REGION("MAR", PORT_COSMETIC_OVERALLS, 230.f, 25.f, 10.f, 0.25f, 0.08f, 0.8f, 234.f, 0.84f, 0.57f, "", "#hb120c59e2bf5a27e", "W", 1.f)
INK("MAR", PORT_COSMETIC_MARIO_OUTLINE, 0.36f, 0.07f, 18.f, "Eye;#h158cb63ad1081eb9;#hb120c59e2bf5a27e",
    "60,46,26;66,30,30;75,77,85;24,30,54;36,18,24")

// Luigi (LUG): cap, shirt and sleeves green with their dark rim; overalls blue (Body); nothing else is either
REGION("LUG", PORT_COSMETIC_LUIGI_CAP, 118.f, 28.f, 10.f, 0.25f, 0.06f, 0.8f, 115.f, 0.55f, 0.45f, "", "", "", 1.f)
REGION("LUG", PORT_COSMETIC_LUIGI_OVERALLS, 228.f, 20.f, 10.f, 0.4f, 0.08f, 0.8f, 234.f, 0.96f, 0.59f, "", "", "", 1.f)
INK("LUG", PORT_COSMETIC_LUIGI_OUTLINE, 0.36f, 0.07f, 18.f, "Eye", "")

// Goombella: hair gold (Hair and her whole pictures, Pose; not the Tattle book's label or her brows); helmet khaki
// (two of her hat's pictures, the khaki oval Body, and the pictures; not the lamp's grey ring, the hat's third)
REGION("#h783f58df611585da", PORT_COSMETIC_PARTNER, 45.f, 10.f, 6.f, 0.55f, 0.3f, 0.8f, 45.f, 0.89f, 0.48f, "Hair;Pose", "", "", 1.f)
REGION("#h783f58df611585da", PORT_COSMETIC_GOOMBELLA_HELMET, 68.f, 22.f, 8.f, 0.08f, 0.3f, 0.9f, 69.f, 0.34f, 0.56f,
       "#h98e905cfd429b692;#h98e904cfd429b4df;Body;Pose", "", "", 1.f)
INK("#h783f58df611585da", PORT_COSMETIC_GOOMBELLA_OUTLINE, 0.36f, 0.07f, 18.f, "Eye;Book;#hc9c371f95c92bc7c", "")

// Koops: shell green (and its cracks); hoodie and sleeves pale blue (not his shorts' deep blue, Pants, or the tear's
// cyan)
REGION("#h50f4bdc63574d615", PORT_COSMETIC_KOOPS_SHELL, 122.f, 25.f, 10.f, 0.3f, 0.06f, 0.85f, 128.f, 0.76f, 0.35f, "", "Tear", "", 1.f)
REGION("#h50f4bdc63574d615", PORT_COSMETIC_KOOPS_HOODIE, 212.f, 14.f, 6.f, 0.12f, 0.45f, 0.9f, 213.f, 0.24f, 0.69f, "", "Pants;Tear",
       "", 0.6f)
INK("#h50f4bdc63574d615", PORT_COSMETIC_KOOPS_OUTLINE, 0.36f, 0.07f, 18.f, "Eye;Tear", "")

// Flurrie: hair the deeper lavender of her Face textures (her face's skin is paler and greyer); dress her cloud's
// lavender, Body, and her bust's two pieces, as the GameCube's dress (her arms and hands share it: left); jewelry
// the gold of her necklace and bracelets (Hand*: the hands' lavender
// is far from it) with its dark brown rim, and her earring's green (Face: nothing else on it is green)
REGION("#h2892019c81a59161", PORT_COSMETIC_FLURRIE_HAIR, 252.f, 10.f, 5.f, 0.42f, 0.4f, 0.8f, 252.f, 0.5f, 0.68f, "Face", "", "", 1.f)
REGION("#h2892019c81a59161", PORT_COSMETIC_FLURRIE_DRESS, 243.f, 16.f, 6.f, 0.15f, 0.45f, 1.f, 243.f, 0.3f, 0.8f, "Body;Chest", "",
       "", 1.f)
REGION("#h2892019c81a59161", PORT_COSMETIC_FLURRIE_JEWELRY, 47.f, 12.f, 6.f, 0.3f, 0.1f, 1.f, 50.f, 0.85f, 0.6f, "#h180f872a88570719;Hand",
       "", "", 1.f)
REGION("#h2892019c81a59161", PORT_COSMETIC_FLURRIE_JEWELRY, 152.f, 25.f, 8.f, 0.25f, 0.05f, 1.f, 155.f, 0.5f, 0.45f, "Face", "", "",
       1.f)
// (not the lines round her eye openings in her Face card, where her eyes show through: a face's detail, not her
// outline, as the GameCube's leaves them)
INK("#h2892019c81a59161", PORT_COSMETIC_FLURRIE_OUTLINE, 0.36f, 0.07f, 18.f, "Eye;#hc9c371f95c92bc7c;Title;Face@0.17,0.42,0.49,0.64", "")

// Vivian (VVA): body purple everywhere but her hair and hat; hat deep pink (its white stripes stay), Hat and her
// pose pictures; hair pale pink, Hair and the pose pictures
REGION("VVA", PORT_COSMETIC_VIVIAN, 290.f, 22.f, 8.f, 0.25f, 0.17f, 0.75f, 290.f, 0.5f, 0.3f, "", "Hair;Hat;#hc9c371f95c92bc7c", "",
       1.f)
REGION("VVA", PORT_COSMETIC_VIVIAN_HAT, 338.f, 12.f, 5.f, 0.45f, 0.22f, 0.72f, 340.f, 0.7f, 0.5f, "Hat;#h8e8a1139ee06b64a", "", "",
       1.f)
REGION("VVA", PORT_COSMETIC_VIVIAN_HAIR, 2.f, 14.f, 6.f, 0.35f, 0.55f, 1.f, 2.f, 0.7f, 0.78f, "Hair;#h8e8a1139ee06b64a", "", "", 1.f)
INK("VVA", PORT_COSMETIC_VIVIAN_OUTLINE, 0.27f, 0.07f, 18.f, "Eye;#hc9c371f95c92bc7c;Title", "")

// Bobbery (BOMB): body the bomb's brown, Body.001 and Bomb.001 (.002: the red-hot bomb, left); fuse its gold
REGION("BOMB", PORT_COSMETIC_BOBBERY_BODY, 30.f, 12.f, 6.f, 0.2f, 0.2f, 0.5f, 30.f, 0.33f, 0.3f, "Body.001;Bomb.001", "",
       "", 1.f)
REGION("BOMB", PORT_COSMETIC_BOBBERY_FUSE, 42.f, 10.f, 5.f, 0.4f, 0.25f, 1.f, 42.f, 0.65f, 0.5f, "Fuse", "", "", 1.f)
INK("BOMB", PORT_COSMETIC_BOBBERY_OUTLINE, 0.25f, 0.07f, 18.f, "Eye;Spark;Title;#hccf39af0fba4b16b;#h7e57e734deaa156f", "")

// Ms. Mowz: mask red on her Body pictures (its trailing ends too, not her ears' and nose's pink); cape the long red
// pieces, her two foot pieces (while the cape is the game's own it takes the mask's colour: cosmetics.cpp)
REGION("#hbc7bd5fae0060bc9", PORT_COSMETIC_MOWZ_MASK, 5.f, 12.f, 5.f, 0.6f, 0.25f, 0.62f, 5.f, 0.8f, 0.45f, "Body", "", "", 1.f)
REGION("#hbc7bd5fae0060bc9", PORT_COSMETIC_MOWZ_CAPE, 5.f, 12.f, 5.f, 0.6f, 0.25f, 0.62f, 5.f, 0.8f, 0.45f, "#h8a437e1614df388f;#h8a43741614df2791", "", "",
       1.f)
INK("#hbc7bd5fae0060bc9", PORT_COSMETIC_MOWZ_OUTLINE, 0.3f, 0.07f, 18.f, "Eye;Effect;Tail;Title", "31,31,71;77,36,26")

// Yoshi (YOSB and his six colours' models: the Wardrobe's Yoshi colour picks the model): his outline
// (not the line round his eye opening in his Face card: his eye's rim, not his outline)
INK("YOSB*", PORT_COSMETIC_YOSHI_OUTLINE, 0.3f, 0.07f, 18.f, "Eye;#hc9c371f95c92bc7c;Shadow;Title;Egg;Face@0.36,0.36,0.67,0.66",
    "")

// Peach (PCH): dress pink (Body, Shoulder, Skirt; its creases with it); crown the gold at the top middle of her
// front hair pictures, the rest of the gold her hair; gloves white (Hand); earrings blue; shoes the pink of her feet
REGION("PCH", PORT_COSMETIC_PEACH_DRESS, 326.f, 16.f, 6.f, 0.4f, 0.22f, 1.f, 326.f, 0.85f, 0.82f, "Body;#h37721a5be6ec2a5d;#hb752d4a376d67498",
       "", "", 1.f)
REGION("PCH", PORT_COSMETIC_PEACH_CROWN, 46.f, 12.f, 6.f, 0.55f, 0.3f, 0.85f, 47.f, 0.95f, 0.58f, "#h524a0fc5f5a85c29@0.3,0,0.7,0.37",
       "", "", 1.f)
REGION("PCH", PORT_COSMETIC_PEACH_HAIR, 46.f, 12.f, 6.f, 0.55f, 0.3f, 0.85f, 47.f, 0.95f, 0.58f, "Hair;Ponytail",
       "#h524a0fc5f5a85c29@0.3,0,0.7,0.37", "", 1.f)
GREY("PCH", PORT_COSMETIC_PEACH_GLOVES, 0.6f, 1.f, 0.15f, 0.9f, "Hand", "")
REGION("PCH", PORT_COSMETIC_PEACH_EARRINGS, 205.f, 20.f, 6.f, 0.4f, 0.25f, 0.85f, 205.f, 0.7f, 0.42f, "Earring", "", "",
       1.f)
REGION("PCH", PORT_COSMETIC_PEACH_SHOES, 325.f, 14.f, 6.f, 0.4f, 0.45f, 1.f, 325.f, 0.7f, 0.72f, "Foot", "", "", 1.f)
INK("PCH", PORT_COSMETIC_PEACH_OUTLINE, 0.3f, 0.07f, 18.f, "Eye;#hc9c371f95c92bc7c;Title", "")

// Bowser (KPA): shell all of his green (shell, head, eyelids: the GameCube's "all of his green"); hair the mane's
// red-orange (Hair, and the top of his whole front picture); skin his orange (not his paler snout and belly); horns
// and spikes their yellow; bracelets their grey (arms, hands, body: wrists and collar; not the white claws)
REGION("KPA", PORT_COSMETIC_BOWSER_SHELL, 135.f, 20.f, 8.f, 0.3f, 0.1f, 1.f, 133.f, 0.6f, 0.38f, "", "", "", 1.f)
REGION("KPA", PORT_COSMETIC_BOWSER_HAIR, 12.f, 14.f, 5.f, 0.45f, 0.3f, 0.8f, 12.f, 0.7f, 0.58f,
       "Hair;#h6265f5d6a14c1269@0.4,0.1,0.64,0.24", "", "", 1.f)
REGION("KPA", PORT_COSMETIC_BOWSER_SKIN, 30.f, 6.f, 4.f, 0.65f, 0.3f, 0.62f, 30.f, 0.85f, 0.48f, "", "Hair", "", 1.f)
REGION("KPA", PORT_COSMETIC_BOWSER_SPIKES, 48.f, 5.f, 3.f, 0.5f, 0.45f, 0.68f, 48.f, 0.75f, 0.62f, "", "", "", 1.f)
GREY("KPA", PORT_COSMETIC_BOWSER_BRACELETS, 0.3f, 0.65f, 0.12f, 0.5f, "Arm;Hand;Body", "")
INK("KPA", PORT_COSMETIC_BOWSER_OUTLINE, 0.3f, 0.07f, 18.f, "Eye;Title", "")

// Any other slot a model's textures carry (a character the table has no row for, or a new slot): the generic rule,
// remake_tint.cpp's generic(): its colour found on the remake's textures by the GameCube part's own colour
// (cosmetics.cpp's region for the slot), or an outline slot's ink; logged once, never the GameCube model.
