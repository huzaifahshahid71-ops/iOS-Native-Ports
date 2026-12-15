Where texture packs go
======================

You do not have to put anything here by hand. Use Settings > Textures > Install pack...
or Add folder..., and the launcher copies the pack in for you.

The launcher keeps packs in this folder:

    <wherever Rebloom is installed>\game\data\textures\<pack name>\

and it only looks there. A pack left on your Desktop, in Downloads, or next to
the disc image is not used, and the game runs with no pack at all.


Two kinds of pack work
----------------------

1. PCSX2 replacement textures - a folder of .dds files with names like

       100050ae854cef6d-cd4328a311862c8e-r400000010000c0-00006213.dds

   Put the folder containing the .dds files here. If your archive unpacked to
   something like SLUS-21930\replacements\*.dds, choose the SLUS-21930 folder
   with Add folder... and the launcher will find the replacements inside it.

2. A pack with a textures_index.tsv file and the PNGs it lists.

   A folder of loose PNGs with no textures_index.tsv is not a pack and is ignored.


Checking that it worked
-----------------------

Settings > Textures tells you, in plain words, either

    "50461 PCSX2 replacement textures ready"

or

    "Selected, but not usable. Looked in ... and found no .dds files"

The second line means the game will run with no pack. Nothing is broken; the
pack is just not in a place the launcher reads.

Every play also writes one line to the launcher's log:

    texture pack: PCSX2 .dds, 50461 files, <path>
    texture pack: SELECTED BUT UNUSABLE: ...

If a pack loads but the picture looks the same, send the newest file from
game\data\logs\ - the game records how many textures it actually replaced.


A note on discs
---------------

A pack is authored against one disc. If a pack was made for Disc 2
(SLUS-21930, Japanese voices), many of its textures will not match Disc 1
(SLUS-21927, English voices), and those simply do not apply. That is expected.
