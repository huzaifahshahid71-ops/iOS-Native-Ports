Sunset Riders Arcade and Sunset Riders Most Wanted Edition for Anbernic's H700 handhelds
====================================================================

Konami's Sunset Riders (1991), the arcade game for four players, as a native game: decompiled to C and checked
frame by frame against MAME, github.com/cheviman/sunset-port. Sunset Riders Arcade is the arcade game as it
is; Sunset Riders Most Wanted Edition, the console version (menus of its own, no coins, MULTIPLAYER over the
local network). This is the package for the stock firmware of Anbernic's H700 handhelds (RG35XX Plus, RG40XX H
and V, RG CubeXX and their kin): the games without their assets, ready for the card, and the tool that makes
your PORTS of them on your computer. Nothing of the game comes in this package: the games take their graphics
and sounds out of your own ROM set.

What you need
-------------
- ssriders.zip, MAME's ROM set of Sunset Riders (4 Players ver EAC), as MAME has it.

Straight to the card
--------------------
The folder anbernic is the card's Roms/PORTS as it is: copy what is in it into Roms/PORTS/ (Sunset Riders Most
Wanted Edition.sh, Sunset Riders Arcade.sh and the folder ssriders; the other ports there stay as they are)
and put ssriders.zip in Roms/PORTS/ssriders/. Sunset Riders Most Wanted Edition and Sunset Riders Arcade are
then in the firmware's PORTS. The first start takes the assets out of ssriders.zip into
Roms/PORTS/ssriders/ssriders.assets (some seconds, the screen black); both games use that file from then on.
Without ssriders.zip the game says where to put it (and writes it in its log, in Roms/PORTS/ssriders/).

With the tool
-------------
Start the tool for your computer, with a double click:

  Windows   Sunset Riders Anbernic.exe
  macOS     Sunset Riders Anbernic (macOS)    (the first time: right click, Open)
  Linux     Sunset Riders Anbernic (Linux)

Leave it where it is, beside the folder anbernic and font.bmp. Drop ssriders.zip on its window (or put it
beside the tool): it writes the folder PORTS with the assets in it, beside the tool, or straight into your
card's Roms folder if you choose that as the output folder.

What either way makes from your ROM set is yours alone: never share it.

Playing
-------
  d-pad or left stick   move
  A                     shoot
  B                     jump
  START                 START (and pauses Most Wanted)
  SELECT                a coin, on Sunset Riders Arcade
  MENU                  leaves the game
  volume keys           the volume, in Most Wanted

The games keep their settings and their logs (ssriders.log, ssriders-arcade.log) in Roms/PORTS/ssriders/.

Licenses
--------
LICENSE.txt is the project's (BSD-3-Clause). licenses/ holds MAME's and ymfm's (the board's video and sound
follow their behavior and tables), arcade-lan's (BSD-3-Clause: MULTIPLAYER), SDL's and SDL_GameControllerDB's
(zlib; the handheld's games take the firmware's SDL2) and Kenney's (CC0: the letters, the controls' pictures).

Sunset Riders is a trademark of its owner, and the arcade game is Konami's. This project is not affiliated
with or endorsed by them, nor by Anbernic.
