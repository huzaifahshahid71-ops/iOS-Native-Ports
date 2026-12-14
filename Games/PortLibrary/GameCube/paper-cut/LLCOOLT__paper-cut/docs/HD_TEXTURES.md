# HD textures from your disc

Two rows on Settings > Graphics > Remake look and HD:

- **HD textures**: Off, Sharper as they load 2x or 4x, Smooth 2x, Smooth 4x, HD 2x, HD 4x. Sharper as they load
  filters each texture as it loads (more video memory). Smooth uses the classic scalers; HD an upscaling
  network. Smooth and HD change nothing until a set is prepared. A linked Paper Mario 64's sprites
  ([ROM_LINK.md](ROM_LINK.md)) follow the choice: pixel art with Smooth, AI with HD.
- **Prepare HD textures**: makes the chosen set, with progress, Pause and Cancel, and deletes it.

## What happens

Preparing runs in the launcher, or in the game (Prepare pressed while playing), on the player's own device, from
the player's own disc (in the launcher the one last chosen in the Library; in the game the disc being played). Nothing is downloaded, uploaded or shared, and there is no export:
Paper Cut ships the scalers' code and the network's weights only, never a texture.

1. **Reading the disc.** Every TPL file's images, a little each frame. Each image is keyed exactly as texture packs
   are ([MODDING.md](MODDING.md)): `tex1_{w}x{h}_{xxh64 of the base level}_{format}`, so the game finds the
   results as it finds a pack's. The same texture in several files is made once.
2. **Sorting.** Left to the game's own texture (and Texture upscaling's filter, if on): textures 16 px or smaller,
   strips and ramps (a side under 8 px, or 8:1), intensity formats (effects, masks), window and menu art with text,
   the title logo, fades and environment maps. Pixel art (16 colours or fewer) takes the classic pixel-art scaler.
3. **Making.** Transparent texels get the colour of their opaque neighbours first (no dark halo round a cut-out).
   - **HD**: the realesr-animevideov3 network (Real-ESRGAN's SRVGGNetCompact, BSD 3-Clause weights) runs as
     WGSL compute on the game's own WebGPU device: Direct3D 12, Vulkan, Metal and OpenGL ES alike. Each texture
     is padded by its wrap mode (repeat, mirror or clamp) so tiling textures stay seamless; small textures are
     packed together into tiles. 2x is the 4x result halved (bicubic), as the network's own 2x export does.
   - **Smooth**: MMPX (written from McGuire and Gagiu's paper) for pixel art; Paper Cut's edge-following filter
     for painted art. Also the fallback when the device can't run the network.
   - **Alpha** is scaled on its own path: bicubic, then, for the cut-outs' 1-bit alpha, thresholded at half, so
     paper edges stay crisp with smooth curves.
4. **Checking.** Each result is shrunk back to its source's size and compared: premultiplied colour (PSNR at least
   26 dB), the cut-out's shape (IoU at least 0.95, no new opaque islands) and its dark outlines (IoU at least 0.8).
   A result that fails is made again by the classic scaler. The set's `manifest.txt` logs every result's numbers
   and every texture left alone and why.
5. **Writing.** Computers: BC7 DDS with mips (one byte a texel; about 1.5 GB for HD 4x, 0.4 GB for 2x). Phones,
   tablets and GPUs without BC: PNG (no ASTC encoder is built in; PNG is larger on disk, 2x keeps it to about
   0.6 GB, and loads more slowly). Each file is written whole, then renamed into place.

The set goes to `<user>/textures/_hd/<scaler>-<2x|4x>-r<rules>/` (and the PM64 sprites' to `_hd/pm64-...`) with
`manifest.json` (the scaler, the weights' checksum, the scale, the rules' version and the format) and
`manifest.txt`. Preparing again goes on where it stopped; a cancelled set is used as it is, and Texture upscaling's
filter covers what it lacks. A change of scaler, scale or rules makes a new folder; the old one stays until it is
deleted. The space needed is checked before starting.

The GPU's share runs on the main thread, a tile at a time, resting after each tile so the network takes about half
the GPU in the launcher and a fifth in the game (a tenth on phones); phones use smaller tiles in shorter steps. The
rest (decoding, the checks, encoding) runs on worker threads. A run started in the launcher goes on into the game
when the game uses the set being made (what is made is kept either way).

## In the game

At start the chosen set (HD textures at Smooth or HD) is loaded as a texture pack **below** the player's own
packs (`<user>/textures`, whose walk leaves `_hd` alone) and mods: theirs win. A Wardrobe recolour of a texture the
set has is applied to the HD texture (the same colour shift, texel by texel), so both show.

Everything applies at once, with no restart:

- **Prepare** in the game reads the game's own disc a couple of milliseconds a frame, then makes the set between the
  game's frames, the area being played first (and the next area first as Mario moves on). Each texture shows as
  soon as it is made.
- Turning HD textures on or off, another set or scale, or the PM64 sprites' way: the set is registered again and
  the game's texture cache cleared, so the next frame draws the new choice (the game's own textures when Off).
- **Delete this set**: its textures are taken out of the game first, then its files removed.
- **Sharper as they load** (Texture upscaling's filter) applies to each texture loaded from then on; ones already
  on screen keep their look until the game loads them again (a new room).

## Tests

`tests/port/hd_tool` (`ninja -C build-pc-us-aurora hd_tool`) runs the same code without a window or a game:
`keys` lists the disc's textures and what the rules make of them, `build` makes a set, `parity` runs the network
alone, packed and on the CPU. `tests/port/hd_check.py` checks the keys against its own XXH64, a game's texture
dumps against them (`--dumps`), a built set's files (names, sizes, decoding, quality), and the WGSL network
against the ncnn reference program (`--ncnn`, a local comparison only). The testpass scenarios
`hd_textures_gor_01`, `hd_textures_wardrobe` and `hd_textures_network` make a set at test time and play with it.
