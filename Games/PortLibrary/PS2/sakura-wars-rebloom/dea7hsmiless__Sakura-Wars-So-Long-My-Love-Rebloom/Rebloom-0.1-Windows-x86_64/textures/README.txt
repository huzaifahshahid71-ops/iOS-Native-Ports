Texture packs go here.

Two kinds of pack work, and you do not need to convert either one:

1. A PCSX2 texture pack - the kind you find on the PCSX2 forums and pack sites. It is a
   folder of .dds files, usually under a "replacements" folder, with names like
   e69d015ff7498709-21e1fed969c03d03-00006693.dds. Copy the .dds files in as they are.
   There is NO textures_index.tsv and you do NOT need one: Rebloom reads the file names
   itself. If you were told a pack needs a .tsv, that is wrong.

2. A pack Rebloom made itself, with Settings -> Graphics -> "Make a pack...". That one has
   PNGs and a textures_index.tsv. It already works; nothing to do.

The easy way, either kind: open Rebloom Launcher, go to Settings -> Graphics, and use
"Install .zip..." (a .zip, .7z or .rar is fine) or "Add folder...". The launcher copies
the pack in, checks it, and switches it on. Pointing it at the "replacements" folder
itself also works.

The file format and the current limits are documented in HD-TEXTURES.md.

No pack ships with Rebloom; the game's own art is used until you add one.
