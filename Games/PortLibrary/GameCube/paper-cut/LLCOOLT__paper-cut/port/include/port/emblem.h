#ifndef PORT_EMBLEM_H
#define PORT_EMBLEM_H

/* A letter that must read the right way round on a paper character that faces the other way ("Luigi
 * L is sometimes backwards"). The game turns a paper character round by drawing it mirrored (marioDisp's z scale
 * of -1) or from behind (the NPCs' paper turn, a half turn about y): the whole picture flips, which no one sees on
 * Mario's M but turns Luigi's L into a backwards J. His L is a texture of its own on his cap (c_luigi's l.tga, a
 * decal over the cap's white circle), so animdrv.c draws just that texture flipped back while the model shows
 * mirrored: its texture coordinates are mirrored about the letter's own middle, so it stays in its circle.
 *
 * The emblems: every texture of the disc's models whose name is a letter or a mark (a sweep of all 386: only
 * c_luigi's l.tga; Mario's M is in his cap's own drawing and reads the same either way). Play as Luigi's model
 * (c_luigi_pc) keeps c_luigi's textures and names, and Mr. L and the Wardrobe's colours recolour the same texture,
 * so all of them come out right. The remake look's Luigi (LUG) has his L drawn into his cap's picture instead:
 * remake_3d.cpp's emblemMirrored draws a copy with the cap's white circle mirrored in place while he shows
 * mirrored. */

#ifdef __cplusplus
extern "C" {
#endif

/* bindName: the texture's name in the model (AnimTexBind, e.g. "hara/c_luigi/tex/l.tga"); data, width, height,
 * format: the texture as it is loaded; modelView: view x model, the paper lying in the model's x-y plane.
 * The s coordinate to mirror about (0..1, the letter's middle), or -1: not an emblem, or seen the right way. */
float portEmblemFlipCenter(const char* bindName, const void* data, int width, int height, int format,
                           const float (*modelView)[4]);

#ifdef __cplusplus
}
#endif

#endif
