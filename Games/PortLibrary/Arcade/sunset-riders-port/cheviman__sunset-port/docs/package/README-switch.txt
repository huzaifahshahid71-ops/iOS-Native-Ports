Sunset Riders Arcade and Sunset Riders Most Wanted Edition for the Nintendo Switch
==============================================================

Konami's Sunset Riders (1991), the arcade game for four players, as a native game: decompiled to C and checked
frame by frame against MAME, github.com/cheviman/sunset-port. Sunset Riders Arcade is the arcade game as it
is; Sunset Riders Most Wanted Edition, the console version (menus of its own, no coins, MULTIPLAYER over the
local network). This is the Switch's package: the games without their assets, ready for the Homebrew Menu, and
the tool that makes your .nsp of them on your computer. Nothing of the game comes in this package: the games
take their graphics and sounds out of your own ROM set.

What you need
-------------
- ssriders.zip, MAME's ROM set of Sunset Riders (4 Players ver EAC), as MAME has it;
- a Switch with Atmosphere.

From the Homebrew Menu (the .nro)
---------------------------------
Copy what is in sd/ to the root of your SD card: switch/ssriders/Sunset Riders Most Wanted Edition.nro and
switch/ssriders/Sunset Riders Arcade.nro. Put ssriders.zip in switch/ssriders/ beside them, and start either
game from the Homebrew Menu. The first start takes the assets out of ssriders.zip into
switch/ssriders/ssriders.assets (some seconds, the screen black); both games use that file from then on.
Without ssriders.zip the game says where to put it.

On the HOME menu (the .nsp)
---------------------------
Start the tool for your computer, with a double click:

  Windows   Sunset Riders NSP.exe
  macOS     Sunset Riders NSP (macOS)    (the first time: right click, Open)
  Linux     Sunset Riders NSP (Linux)

Leave it where it is, beside the folder switch (the games' Switch build) and font.bmp. Drop ssriders.zip and
your console's prod.keys on its window (or put them beside the tool), and a 256 x 256 JPEG of yours if you
want your own HOME menu icon. It writes Sunset Riders Most Wanted Edition.nsp and Sunset Riders Arcade.nsp;
install them with an installer (DBI, Tinfoil, Goldleaf) on a console with Atmosphere and signature patches.

What either way makes from your ROM set is yours alone: never share it.

Playing
-------
Each controller is a player, up to four: the stick or the d-pad moves, B shoots, A jumps, + is START (and
pauses Sunset Riders Most Wanted Edition); on Sunset Riders Arcade, minus puts a coin in. HOME leaves the
game. Each game keeps its settings and its log on the SD card: switch/ssriders/ and switch/ssriders-arcade/.

Licenses
--------
LICENSE.txt is the project's (BSD-3-Clause). licenses/ holds MAME's and ymfm's (the board's video and sound
follow their behavior and tables), arcade-lan's (BSD-3-Clause: MULTIPLAYER), SDL's and SDL_GameControllerDB's
(zlib) and Kenney's (CC0: the letters, the controls' pictures).

Sunset Riders is a trademark of its owner, and the arcade game is Konami's; Nintendo Switch is a trademark of
Nintendo. This project is not affiliated with or endorsed by them.
