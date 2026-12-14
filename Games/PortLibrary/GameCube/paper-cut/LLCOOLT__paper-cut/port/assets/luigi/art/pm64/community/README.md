# Community-made art for the Paper Mario 64 partners' TTYD look

All eight Paper Mario 64 partners' animations in the TTYD look (the setting "TTYD look" with a linked Paper Mario 64
ROM) are community-made, and so are the new faces and parts they switch to. Used with the artists' permission.

- `drawn/<model>_<n>.png`: community-made drawings, image `n` of the model's textures where the disc has nothing
  to make it from.
- `lines/<model>_<n>.png`: community-made lines laid over an image the game makes from the player's own disc
  (`art/recipes/pm64_faces.recipe` or the model's own disc texture): only the texels where the community-made image
  differs from the disc's. A texel of alpha 255 is theirs; alpha 1 to 254 clears the texel; alpha 0 leaves it.

Every other new face is made on the player's device from their own disc by the recipe; nothing from the disc is in
this folder. The game puts them together in `port/src/common/pm64_models_pc.c` (`facesTpl`), and
`tools/port/pm64_community_anims.py` takes the animations' and added parts' numbers.
