Sunset Riders Arcade and Sunset Riders Most Wanted Edition for Android
==================================================

Konami's Sunset Riders (1991), the arcade game for four players, as a native game: decompiled to C and checked
frame by frame against MAME, github.com/cheviman/sunset-port. Sunset Riders Arcade is the arcade game as it
is; Sunset Riders Most Wanted Edition, the console version (menus of its own, no coins, MULTIPLAYER over the
local network). Nothing of the game comes in this package: the games take their graphics and sounds out of
your own ROM set. This is Android's package:
{ready}the games without their assets, ready to install, and the tool that makes your own APKs of them on
{ready}your computer.
{no-ready}the tool that makes your own APKs of the games on your computer.

What you need
-------------
- ssriders.zip, MAME's ROM set of Sunset Riders (4 Players ver EAC), as MAME has it;
- a phone, a tablet or a TV with Android 7 or later.

{ready}The APKs in ready/
{ready}------------------
{ready}Install ready/Sunset Riders Most Wanted Edition.apk and ready/Sunset Riders Arcade.apk on the device (open
{ready}them there; Android asks once to allow apps from that source). Open a game once: it says it has no ROM set and
{ready}makes its folder on the device's storage, Android/data/io.github.cheviman.sunset_riders/files (Sunset Riders
{ready}Arcade's: Android/data/io.github.cheviman.sunset_riders_arcade/files). Copy ssriders.zip into that folder,
{ready}from a computer with the device on USB (file transfer: most phones' own file managers do not open
{ready}Android/data), and open the game again: the first start takes the assets out of ssriders.zip there (some
{ready}seconds). Each game needs its own copy. These APKs are signed with the project's key: a new release installs
{ready}over them, but not over an APK you made with the tool (another key: uninstall that one first).
{ready}
Your own APKs, with the tool
----------------------------
Start the tool for your computer, with a double click:

  Windows   Sunset Riders APK.exe
  macOS     Sunset Riders APK (macOS)    (the first time: right click, Open)
  Linux     Sunset Riders APK (Linux)

Leave it where it is, beside the folder android (the games' Android build) and font.bmp. Drop ssriders.zip on
its window (or put it beside the tool); a square picture of yours for the launcher's icon and a 16:9 one for a
TV's banner too, if you want them. It writes Sunset Riders Most Wanted Edition.apk and Sunset Riders
Arcade.apk with the assets in them, signed with a key of yours kept in your user folder (keep it: only an APK
with the same key installs over the last one). Copy them to the device and open them there.

{ready}What either way makes from your ROM set is yours alone: never share it.
{no-ready}What the tool makes from your ROM set is yours alone: never share it.

Playing
-------
The touch screen has a stick where your left thumb lands, SHOOT and JUMP at the right, and START (COIN on
Sunset Riders Arcade). A game controller hides them, and each controller is a player: the stick or the d-pad
moves, the bottom face button shoots, the right one jumps (A and B on an Xbox controller). In Sunset Riders
Most Wanted Edition, START brings a player in and pauses; in Sunset Riders Arcade, Back puts a coin in. On a
TV with Android TV or Google TV the games are in the TV's apps, and its remote is a player after the game
controllers. Each game writes its log, ssriders.log or ssriders-arcade.log, in its folder on the device's
storage (above, or Android/data/<the app>/files).

Licenses
--------
LICENSE.txt is the project's (BSD-3-Clause). licenses/ holds MAME's and ymfm's (the board's video and sound
follow their behavior and tables), arcade-lan's (BSD-3-Clause: MULTIPLAYER), SDL's and SDL_GameControllerDB's
(zlib) and Kenney's (CC0: the letters, the controls' pictures).

Sunset Riders is a trademark of its owner, and the arcade game is Konami's; Android is a trademark of Google.
This project is not affiliated with or endorsed by them.
