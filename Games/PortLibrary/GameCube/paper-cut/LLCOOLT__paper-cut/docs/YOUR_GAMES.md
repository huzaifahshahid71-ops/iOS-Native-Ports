# Your games

Settings > Games and mods > Your games brings together every other game you can link to Paper
Cut: your **Paper Mario** ROM, your **Super Paper Mario** and the folder you extracted from your own copy of the
**Switch remake**. Each has a card that shows:

- whether it's linked, and what was found (the release, the number of music tracks, the folders);
- what it unlocks, each with its state now (on, off, or what it still needs), and a button to turn it on or off;
- the buttons to pick it, the same pickers as on each game's own page;
- the places Paper Cut looks by itself, and anything ready to link there;
- help when what you picked can't be used.

Each game is read on this device only. Nothing from it is uploaded or shared, and nothing is ever decrypted (Paper
Mario 64 keeps a cache made from your ROM in your user folder; the others are read where they are). Paper Cut ships
nothing from these games and never downloads anything from them.

The page works with a controller, the keyboard, the mouse and touch. In the game, the Start menu's Settings tab has
the same under Games and mods > Your games, in the game's own windows.

## Paper Mario 64

Pick your own Paper Mario ROM (`.z64`, `.n64` or `.v64`; US, Japan, Europe or iQue). Paper Cut checks it and keeps
what it needs in a cache in your user folder; the ROM itself isn't kept. A ROM in Paper Cut's user folder, its
`pm64` folder or your Downloads folder is listed with a **Link** button, so you don't need the file picker.

It unlocks the Paper Mario partners, its music, its enemies and bosses in the story, Rowf's badges, Tayce T.'s
recipes, its sounds, the Star Spirits and Paper Mario's own Spin Dash spin. **Turn them all on** turns on the whole set at once.

More: [ROM_LINK.md](ROM_LINK.md).

## Super Paper Mario

Pick either:

- **a folder** Dolphin extracted from your own disc (it has `files` and `sys` in it), or
- **an RVZ or WIA file** of your own disc.

An RVZ or WIA file in Paper Cut's user folder or your Downloads folder, or a folder there named `spm_disc`, is
listed with a **Link** button.

On Android, the launcher's **Link...** opens both pickers: **Choose a folder...** uses Android's own folder picker,
which can pick the extracted folder; **Choose an RVZ or WIA file...** picks a file. The launcher's **A folder...**
beside **Add a game...** takes the extracted folder too.

It unlocks its music, a Pixl that follows Mario, a Pixl in battle, and the Pixls in the
partners' places (each Pixl then has abilities of its own; its moves are set under Pixl moves).

### Its enemies in the modes

With **Super Paper Mario foes** on (Games and mods > Super Paper Mario; on by default), its enemies join
half of the modes' fights: the Pit of 100 Trials and the Pit of 1000, Master Quest, the boss rush and refights, the
endless Glitz Pit, the Paper Tower, the raid and the roguelike. The dojo and versus battles keep their own.

- **Cousins**: an enemy both games have (Goombas, Koopas, Buzzy Beetles, Spinies, Dull Bones, Hammer Bros.,
  Magikoopas, Boos, Fuzzies, Clefts, Dayzees, Chain Chomps...) fights as the Thousand-Year Door's does, drawn with
  your disc's model and animations.
- **Its own**: an enemy only Super Paper Mario has takes the place of one of ours whose turn-based moves suit it:
  a Squiglet a Goomba's, a Sproing-Oing a Paragoomba's (its landing dizzies), a Cherbil a Dark Puff's (its puff puts
  you to sleep), a Tileoid a Bristle's, a Ninjoe an X-Naut's, a Skellobit a Red Bones's, a Koopa Striker a KP
  Koopa's, a Jellien a Swooper's (its sting shocks).

Each has its name and Tippi's Tattle from your disc's text, with the numbers it fights with. The card players' decks
have them too, and a card of each is yours once you've met it in a fight. Nothing changes without your disc linked,
online or in a replay; your disc's files are read where they are and never copied.

### "That's a plain disc image"

A plain `.iso` or `.wbfs` can't be used: its game data is encrypted, and Paper Cut never decrypts. Convert it once
with Dolphin, which keeps the data in a form Paper Cut can read:

1. In Dolphin's game list, right-click Super Paper Mario and choose **Convert File...**
2. Set **Format** to **RVZ** and press **Convert**.
3. In Your games, press **Choose an RVZ or WIA file...** and pick the `.rvz` file.

If Paper Cut finds a plain Super Paper Mario image where it looks, the card says so and shows these steps.

## The Switch remake

Pick the folder you extracted from **your own copy** of the 2024 Switch remake, extracted by you. The right folder
has `sound`, `ui`, `character` and `map` in it. This page gives no steps for dumping or extracting a game.

It unlocks:

| Feature | What it reads from the folder |
| --- | --- |
| Remake music | the music files under `sound` |
| Remake models | `character/pera` |
| Remake icons | `ui/icon` (made by itself) |
| Remake menus and windows | `ui/cmn` (made by itself) |

Settings > Graphics has the remake look in two rows, each on once the folder is linked:

- **Remake characters**: the remake's characters, enemies, items and effects in the game's own rooms. Off, Auto,
  On, On, lighter (smaller textures, less bloom) or Custom. A switch for each of the four, and the detail, is
  always shown under it: the level sets them all, and changing one yourself makes it Custom.
- **Remake menus**: the remake's menus, windows, icons, status bar, battle icons, Tattle pictures, title screen and
  place names. Off, On or Custom, with a switch for each piece shown the same way.

**Auto** picks On or On, lighter for your device from its graphics card, memory and processor, then measures the first
room: if it runs clearly under 60 frames a second it steps down once and says so once. The row shows what Auto chose, for example "Auto (lighter)". Pick a level yourself to keep it.

The 2D art is made by itself on your device, from the folder and your own GameCube disc, as soon as the folder is
linked: in the launcher, or in the background while you play. The game shows its own art until it is ready, then
switches in place; a small line in the corner says how far it is. Nothing needs pressing.

When the folder isn't the right one, the card says what it found:

- **This is the game's program folder (exefs)**: pick the `romfs` folder beside it.
- **This looks like the game's update folder**: it has only some of the game's files; pick the folder extracted from
  the full game.
- **This is a folder inside the remake's files**: pick the folder above it.
- **No sound folder found**: there's no music in it.
- **Not found here: ...**: the folders it lacks.
- **Packed game files**: Paper Cut never opens NSP, XCI or NCA files; pick the folder already extracted.

With no folder picked, a folder named `remake_music` in Paper Cut's user folder is used when it's there.

## When a linked folder moves

A folder you linked that is moved, deleted, emptied or can't be opened any more is left out at the start: its line
says **Not found** (or that none of the remake's files are in it), with **Pick again** and **Unlink**. Nothing else
changes; link it again whenever you like. A link is only ever left out because its files are really missing or wrong,
never because Paper Cut closed: a crash never unlinks or turns off a linked game. Your saves are never touched.

More: [REMAKE_MUSIC.md](REMAKE_MUSIC.md), [REMAKE_ICONS.md](REMAKE_ICONS.md).

## Phones and tablets

- **Android:** the folder pickers are Android's own; Paper Cut keeps read access to the folder you pick, and only
  that folder. A picked remake folder works as on a computer: its music, icons, menus, characters and rooms are all
  read from it where it is (nothing copied). Pick the romfs folder itself or the one with romfs in it: Android lets
  Paper Cut read nothing above the folder picked.
- **iPhone and iPad:** the document picker; Paper Cut keeps access to the folder you pick for the next launch.

## Each game's own page

Games and mods has a page for each game after Your games, each in the same order: its link first, then its partners,
its foes and bosses, then its looks and sounds. **Remake** (Link the remake, its sound effects, the Art gallery),
**Paper Mario 64** and **PM64: foes and more** (its bosses, foes, badges, recipes, looks and sounds), **Super Paper
Mario** (Link Super Paper Mario, Pixls, Flip to 3D, Flip secrets, its bosses and foes) and **Sticker Star**. Each
link row is the same link as its card here, with a button that opens Your games.
