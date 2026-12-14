# TheftPad FAQ

[Back to TheftPad](../README.md)

## Game data

<details>
<summary>Which copy of GTA2 do I need?</summary>

GTA2 for PC: the Steam release, the original 1999 CD, or the 2004 Rockstar
Classics installer. TheftPad needs the three cities' maps, styles and scripts,
the sound banks and at least one language; the music and radio (the 22
`GTAudio` tracks) and the intro movie are imported when your copy has them.
The Steam release has all of it, with English and Spanish text.

</details>

<details>
<summary>What can I import?</summary>

A GTA2 folder or its `data` folder, a `.zip` or `.7z` of an installed game,
the CD or its `.iso`, or the Rockstar Classics installer. TheftPad reads them
with reG2's own installer, on the device; nothing is run and nothing is
uploaded. Other installers (NSIS, Inno Setup) are not read: install the game
on a computer and import its folder.

</details>

<details>
<summary>What happens if an import fails?</summary>

The import copies into a staging folder and checks the essential files before
it replaces anything, so the data you had stays. Saves and settings are never
touched by an import or a removal.

</details>

## Install and signing

<details>
<summary>Can I download an IPA?</summary>

No. The decompiled game code inside every compiled build has no licence, so
TheftPad publishes its source and PadMint build recipe rather than prebuilt
IPAs. Build your personal copy on an Apple Silicon Mac with
[PadMint](https://github.com/chrissotraidis/padmint) or from source, and keep it
for your own devices.

</details>

<details>
<summary>How do I put it on my iPhone or iPad?</summary>

Build a signed copy with your team identifier and install it with
`xcrun devicectl` (README, Get TheftPad), or package the unsigned IPA and
re-sign it, with everything in `Frameworks`, using the tool you already use
([`INSTALL_IPA.md`](INSTALL_IPA.md)).

</details>

<details>
<summary>Does it work offline?</summary>

Yes. Nothing is downloaded or uploaded; reG2's update check is off on iOS.

</details>

## Controls

<details>
<summary>Where is the aim stick?</summary>

Off by default, because GTA2's original controls turn the player rather than
aim apart from walking. **••• › Controls › Aim Stick** shows it; choosing TWIN
STICK in the game's **OPTIONS › CONTROLS** shows it on foot and in vehicles
with a roof gun.

</details>

<details>
<summary>How do I drive?</summary>

Walk to a car and press the car button (light grey). The accelerator slider and
purple brake appear; steer with the move stick. Touch the slider further right
for more throttle. The red button becomes the handbrake and the car button
becomes a walking figure to get you out.

</details>

<details>
<summary>Can I move or resize the controls?</summary>

Yes: **••• › Controls › Touch Control Settings… › Move controls**. Drag a
control, tap it to resize it, then **Done**. iPhone and iPad layouts are
separate; **Reset This Device Layout** restores the defaults.

</details>

<details>
<summary>Do controllers work?</summary>

TheftPad reads iOS extended gamepads, including compatible Xbox Wireless
Controllers, through SDL. By default, connecting a controller hides the touch
controls and keeps **•••** available. Disconnecting restores the touch
controls. The game's **OPTIONS › CONTROLS** changes bindings.

</details>

## Saves

<details>
<summary>How do I save?</summary>

At a church, as in the original. With **OPTIONS › GAME › AUTOSAVE** on, the
game also saves after each job and when you choose **SAVE AND QUIT** from the
pause menu. **LOAD GAME** in the start menu shows each city's saves.

</details>

<details>
<summary>Do saves survive an update?</summary>

An in-place install keeps them. Deleting the app or changing its signing team
removes or separates them, so use **••• › Game Data & Saves › Back Up Saves to
Files** first.

</details>

## Compatibility

<details>
<summary>Which devices are supported?</summary>

iPhone and iPad with iOS or iPadOS 16 or later. Downtown and touch controls
have run on a physical 12.9-inch iPad Pro (M2) with iPadOS 27.2.1 ([`TESTING.md`](TESTING.md)).

</details>

<details>
<summary>Is multiplayer supported?</summary>

No. reG2's network game is compiled in but untested on iOS.

</details>

## Legal

<details>
<summary>Is this legal?</summary>

TheftPad contains no game data; you import your own copy. The decompiled game
code it builds on has no licence, which is why TheftPad publishes only its
source and PadMint recipe and does not distribute compiled builds. Details are
in [`LEGAL_AND_PROVENANCE.md`](LEGAL_AND_PROVENANCE.md).

</details>
