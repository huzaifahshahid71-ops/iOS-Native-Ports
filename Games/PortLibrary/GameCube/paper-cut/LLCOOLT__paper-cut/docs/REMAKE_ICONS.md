# Remake icons

Settings > Graphics > Remake look and HD > **Remake menus** draws the game's item
and badge icons as the 2024 Switch remake draws them, using the remake you own, with the status bar's and battle's
icons and the Tattle pictures. They have no rows of their own: they follow that row.

## How it works

1. Extract the RomFS of your own copy of the remake to a folder (the same folder the remake's soundtrack uses:
   Settings > Audio > Soundtrack > **Remake music**). Paper Cut needs `ui/icon/icon.bntx.zst` inside it. Make sure
   you extract the **full base game** (or the merged base game + 1.0.1 update), **not** the 1.0.1 update alone —
   an update-only dump only contains the changed files and is missing most assets.
2. Link that folder ([Your games](YOUR_GAMES.md), Settings > Games and mods > Remake > **Link the remake**) and
   turn on Remake menus.
3. Play. There is nothing to prepare: the icons, the Tattle pictures and the menus and windows are made by
   themselves in the background, in the launcher or while you play (about a minute on a phone). Until they are
   ready the game shows its own; then they switch in place, and a small line in the corner says how far it is.

Paper Cut reads the remake's icon set on your device, fits each icon to the game's own (same centre and size), and
writes them into `<user folder>/textures/_remake/` as an ordinary texture pack. Your own texture packs and mods
still win over it; it wins over HD textures. A new Paper Cut whose tables changed makes them again by itself and
removes the old ones. **Rebuild remake art**, under the Remake menus row, is there for troubleshooting only.

Nothing is decrypted, downloaded, uploaded or shared. Packed game files (NSP, XCI, NCA) are never opened, and no
remake art ships with Paper Cut: only a table of names saying which remake icon stands in for which of the game's.

## What is covered

About 300 of the game's item and badge pictures, on the US, European and Japanese releases (the Japanese release
lacks the US badge letters for other languages). A few have no counterpart in the remake's set and stay the game's
own: unused pictures, the badge letter C, the curse chests' pictures, the mail receiver, the temple key and the
fang item.

- Status bar: the heart, flower, BP, coin and Star Points pictures, the Star Power orbs, the crystal stars, the
  partners' HP faces.
- Battle: the command menu's icons (boots, hammers, items, specials, tactics, defend, charge, appeal, run), the
  partners' pictures, the status bubbles (the remake's bubble with its icon), the action command star, the
  audience's bingo reels.
- Tattle pictures: the Tattle Log's and Goombella's card shows the remake's picture of about 120 enemy kinds,
  framed as the game frames its own model (Tattle pictures are ASTC; the decoder is Paper Cut's own).

Left the game's own: the controller's buttons, stick and D-pad (the remake draws the Switch's), Mario's HP face
(Play as swaps it), the Star Power gauge's fill steps, digits, the hand cursor, pictures with words in them, the spinning Star
Point, and the enemies whose remake picture doesn't tell variants apart clearly (the Clefts, the Puffs). The
remake's characters, maps and windows are not used here.

## For developers

- Reader: `port/settings/hd/remake_tex.*` (Zstandard, BNTX, Tegra X1 block-linear layout, BC1-BC7, ASTC). The icon set is
  one BNTX of BC7 textures, 140 x 140 for items and badges.
- Table, fit and writer: `port/settings/hd/remake_icons.*`, `remake_icons_table.inc` (keyed by the game picture's
  texture-pack name, so it works on every release that has that picture; each row names its part and the remake
  file it is in), `remake_tattle_table.inc` (the remake's Tattle picture for each enemy kind).
- `remake_tool make DISCDIR ROMFS OUT` and `remake_tool tattle ROMFS OUT` make the set as the launcher does.
- Proposing the table: `tools/port/remake_icons_match.py` with `remake_tool` (`tests/port/remake_tool.cpp`, target
  `remake_tool`), run on your own files; pictures it writes stay on your computer.

## Menus and windows

Remake menus (Settings > Graphics > Remake look and HD) also rebuilds the game's speech
balloons and its menu and list frame from the remake's own, from the same folder. They are made by themselves
with the icons, in `<user folder>/textures/_remake/` beside them, and show once ready.

The remake draws each frame as one whole picture; the game builds its frames from pieces its own code places (a
balloon's two ends, a top stretched down over the middle and a bottom; a frame's thirds). So each piece is rebuilt
on your device by a recipe: the remake's frame is fitted to the outline of the game's piece and cut where the game
cuts, with the inside made one even colour where the game stretches it. The text stays exactly where the game puts
it.

Covered: the speech balloon and its outline and tail, the boss balloon, the announcement window, the Shadow Sirens'
balloon and tail, the small balloon, and the frame of choices, shops and item lists; the status bar's HP, FP, Star
Power and coin plates (the remake's bars, their own icon and slash painted out, as the game draws its own over
them); the Start menu's tabs, the Gear and Badges pages' buttons, the Journal's buttons and the sort buttons (the
remake's blank tabs, cut to the same shape, their shadows too). The game's tabs had their words painted in; over
the remake's, Paper Cut writes them in the game's font, in your language (the name of whoever you play as on the
first tab). Paper Cut's own Settings, Wardrobe and Multiplayer tabs and its Settings buttons are made from the
remake's Journal tab and button the same way, in their own colours, their words as the other tabs'. Signs and
plates take the remake's wooden sign (its paper made even where the game stretches it); TEC's window the remake's
(its colours down the rows kept, as the game draws its window from one strip); the diary page the remake's paper,
its rules moved under the game's three rows of text; the system window the remake's pattern (one repeat of it,
scrolling as the game's does) in the remake's silver frame at the game's thickness (the remake's corner stripes
left out: they would run along the edges). The Start menu's pages are the remake's page (its cloth, pattern, gloss
and darker foot), each in its tab's own colours, a Wardrobe menu theme's too; what the game draws on a page (boxes,
lists, buttons) stays where it is. The boxes on the pages (the lists, the stats, the Badges page's BP box, and
the same boxes on Paper Cut's own pages) keep the game's shapes and take the remake's inset panel's soft inner
shadow and dots, in a pale shade of the page they are on (the remake's panels are dark under white words; the
game's words are dark, so the box stays pale). Mario's rank ribbon on his page and the Party page's swap arrows are the remake's (the arrows without their
painted shadow: the game draws one arrow mirrored for both sides). The panel behind a moves list (Mario's special moves, a partner's
moves on the Party page) is the remake's moves window, its header and foot bands and cut corners, in the page's own
colour. The sort window (Z on the Items, Badges and Journal pages) is the remake's, its glow, foot band,
rounded side and shadow. The sky behind the Crystal Stars in the Journal is the remake's, its curtains at the sides too. The name plate over the
Journal's help box (places, Crystal Stars, badges, recipes) is the remake's pale name pill, the name on it written
plain in the remake's own colour for it (read from the remake's files) instead of the game's white. The title's logo is the remake's, in your language (English, German, French,
Spanish, Italian), its shape kept; the file select's and name entry's backgrounds are the remake's cloth and pattern
in the game's colours, and the file select's buttons (Erase Data, Copy Data, Back, the sound and rumble settings)
and the name entry's Back and Done are the remake's tabs in their colours, their words in the game's font (on the
US release; the Japanese name entry's kana buttons stay the game's). Left the game's own: the status bar's digits and the pages' slash, times sign and colon (the remake writes its numbers in a font, with no picture to take);
the battle menu's ring (the game draws it from
plain white shapes it colours itself; the remake's battle menu is a row of round buttons, with nothing that stands
in for a piece); the title's picture behind the logo (the remake's title is a 3D scene, with no picture to take);
US release; the Japanese name entry's kana buttons stay the game's). The four save files sit on the remake's slot
cards (blue, red, green, yellow), their level, play time, name and Crystal Stars where the remake's cards place
them. In battle, the command ring's discs and the
chosen command's balloon are the remake's round buttons and command balloon, drawn in their own light; the enemy's
HP bar is the remake's gauge, and an action command's OK ring and miss cross are the remake's marks. The screen
wipes (Mario's head, the circle) take the remake's shapes, and the boot logos (Nintendo, Intelligent Systems) are
the remake's. Behind the title's logo is the remake's own title scene, its sky, hills and swaying striped
pillars, filling the screen at any width (read from your remake folder as the models are). The banner that names
an area as you first enter it is the remake's place scroll; the pictures in your letters are the remake's photos of
the same scenes, and Peach's letter in the prologue is the remake's. The Great Tree's Puni counter sits on the
remake's counter scroll, drawn solid as the remake's is, and the Pianta Parlor's token is the remake's token badge.
The Parlor's games count on the remake's timer screen in its own seven-segment digits, and their results and top
fives come up on the remake's result and ranking sheets, the title on the sheet's own tab. The Glitz Pit's ranking
board is the remake's arena window, and a fight's bonus condition shows on the remake's arena banner. The Bowser
levels' status bar labels are written in the remake's lettering like the digits beside them. The action command
gauge is the remake's meter: its frame and navy back, its fill in the remake's coloured stripes band by band, the
bands' edges marked as the remake marks them. The game's own words
that are pictures are written again in the remake's lettering (its fonts, read from your remake folder's `font`
folder at Prepare; nothing from them is shipped): the status bar's digits, times sign and slash in the game's white
and dark; Danger! and Peril! on the remake's caution plate and burst; Press Start in the remake's title colours; and
the action command ratings (Nice, Good, Great, Wonderful, Excellent) and Lucky, each letter in the remake's lettering
and the rating's own colours, solid like the remake's, still moving letter by letter as the game moves them (every
language the game has). Left the game's own: the pages' slash, times sign and colon (drawn by the menus' own text);
Stylish (its letters come from the game's shared effect pictures, not yet matched);
the Journal's world map (the remake re-drew the world: towns moved);
the name plates' rounded ends, the soft glow, the label
ovals and the paper behind Mario's hammer and boots (plain shapes the game colours itself, with no remake piece
that stands in for one).

The Journal's world map is the remake's: its wider map (the sepia drawing, each chapter's colours once its Crystal Star is Mario's, the dotted roads to each place shown, the oval discs, red and glowing under the cursor, the Crystal Stars Mario has and the Thousand-Year Door once it is open) its scroll arrows and the map sheet's rim round the view; the few places only the remake's map has (the hills before Shhwonk Fortress, the fortress, the Glitz Pit's arena, the Excess Express, the snowfield by Fahr Outpost) show their name and a line of Paper Cut's own when the cursor is on them; each of the game's places sits where the remake's map has it, with its name, help, fast travel and pins as before (pins made on either map show on both). A set made before this, or a remake folder without the remake's world map layout, keeps the game's map.

For developers: `port/settings/hd/remake_ui.*` (recipes and writer), `remake_ui_table.inc` (pieces by texture-pack
name), `remake_ui_words.inc` and `remake_font.*` (the lettering: the game's words by texture-pack name, and a reader
for the remake's FFNT fonts: their sheets are one BNTX texture array, a layer per sheet, each upside down), `remake_tool ui DISCDIR ROMFS OUTDIR` (the same set from extracted files).
