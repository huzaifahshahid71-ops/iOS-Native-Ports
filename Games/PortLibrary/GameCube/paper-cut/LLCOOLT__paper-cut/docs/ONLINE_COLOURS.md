# Wardrobe colours online

Each player picks colours in the Wardrobe (docs/COSTUMES.md). Online, every player sees every character in the
colours of **the player who plays it**: your Mario's purple cap is purple on your friends' screens, and their
Goombella's blue hair is blue on yours.

## What you see

- **Playing together (co-op), or watching.** Each character has one player: Mario's is seat 1's, the partner's
  (or the other brother's, with Brothers mode on) seat 2's, a companion's seats 3 and 4's. That character wears
  its player's colours everywhere it is drawn: in the field, in battles, on the Party page, in scenes, and its
  face on the status bar. A partner nobody plays wears the colours of Mario's player.
- **Each in their own game**: another player's ghost wears their colours even beside your own character
  of the same kind, so two Marios can stand side by side in different colours.
- A change in the Wardrobe shows on the others' screens within a second or two. No room change is needed.
- The status bar's banners, the menus' colour and the theme are never shared: they stay each player's own.
- A player whose colours haven't arrived (the first moment after a join, or a game with no Wardrobe) is drawn in
  the game's own colours.

**Show other players' colours** (Settings > Multiplayer > Online; on by default; each player's own choice): off
draws the characters other players play in the game's own colours on your screen. Your own are not affected, and
nothing changes on the others' screens.

## Not carried

These show the colours of the player looking at them, as before:

- **Ghost races** and **race rooms'** recorded ghosts;
- **Paper echoes** (other players' walks as faint silhouettes);
- **Hub lobbies'** visitors.

One thing to know while playing together: in the Wardrobe, a row of a character **someone else plays** changes
nothing on your own screen while they play it (their colours show there). The page says so: "Played by" and the
player's name beside that character's name, and the row's help says whose colours show. Your choice is kept, and
shows when you play that character (after a swap of seats in Who's who, at once).

A watcher sees what the players see: the host tells a watcher's game which character each seat plays, as
it tells a guest's.

Local co-op on one computer needs nothing: there is one Wardrobe, and each player plays a different character
with rows of its own.

## How it works

`port/settings/features/cosmetics.cpp` ("other players' colours"), `port/include/port/cosmetics.h`.

**The message.** One reliable message of the party modes' range (`M_LOOK`,
`port/src/common/statesync_modes_pc.inc`), so the online protocol is unchanged and a game that doesn't know it
drops it:

    u8 player (1-4) | u8 version (1) | u8 count (0-64) | count x { u8 slot, u8 red, u8 green, u8 blue }

A slot is a `PORT_COSMETIC_*` number; one that isn't listed is the game's own colour, and one the receiving game
doesn't have is skipped (a later version's part). Bytes after the entries are skipped too, so a later version can
add to it. It is sent when the players in the room change, when the look changes (checked three times a second)
and every ten seconds; a guest's reaches the other guests through the host. A watcher sends none. A player's look
is forgotten when they leave or another game takes their number.

**What is refused.** A message shorter than 3 bytes or longer than 512, a player number that isn't the sender's
(only the host passes on others'), another version, a count over 64 or past the message's end: refused whole,
logged (`look: ... refused`), and the look that player had stays. Any red, green and blue is a colour. A player's
look is taken at most twice a second (the newest wins).

**Drawing.** The Wardrobe recolours a texture where the game has it in memory. In a shared world each slot
simply takes the colour of its character's player, so nothing more is loaded. For a ghost beside your own
character, the ghost's draw uses copies of the textures recoloured for that player
(`portCosmeticsWearBegin`/`End` around the draw in `statesync_ghost_pc.c`, `portCosmeticsWornTex` where
`src/driver/animdrv.c` sets a texture up): one set of copies for each character and set of colours (two players
in the same colours share it; a player in your colours needs none), let go two seconds after its last draw.
When memory is short (the memory guard's `portMemGuardLow`, or 48 MB of copies) no copies are made and the ghost
is drawn from the textures already loaded.

## Tests

`python tools/port/testpass.py run colour_sync --run NAME` (two games and the stand-in relay; docs/TESTING.md):

| Scenario | Shows |
| --- | --- |
| `mp_online_colours_coop` | co-op: each character in its player's colours on both screens, then a change by each player arriving |
| `mp_online_colours_join_late` | a guest that joins after the host changed colours sees the new ones |
| `mp_online_colours_off` | "Show other players' colours" off on one screen: the game's own there, the other screen unchanged |
| `mp_online_colours_bad` | messages that aren't a look are refused and nothing changes |
| `mp_online_colours_own` | each in their own game: two Marios in different colours in one picture |
| `mp_online_colours_own_lowmem` | the same on a device short of memory: no copies made, the log says so |
| `coop_colours_local_twin` | one computer, two players: each character in its own Wardrobe colours |
| `mp_online_colours_watch` | a watcher's screen: each character in its player's colours, none of the watcher's own |
| `mp_online_colours_3p`, `_4p` | three and four players: a guest's colours reach the other guests through the host |
| `mp_online_colours_swap` | seats swapped mid-session: each character changes to its new player's colours at once |
| `mp_online_colours_brothers` | Brothers mode: Mario in the host's colours, Luigi in the guest's |
| `mp_online_colours_peach`, `_bowser` | the host plays as Peach or Bowser: their colours on a guest whose own pick is Mario |
| `mp_online_colours_battle` | a shared battle on both screens |
| `mp_online_colours_wardrobe_*` | the Wardrobe's "Played by" note at five window sizes and in four languages |

The scripts of two games meet on what the other game has heard, never on frame counts: `wait_peer look=P,N` waits
until this game took player P's colours N times, so a script says "I'm done" by changing the colour of a partner
who isn't on screen, and both recordings of a clip start on the same change.

The captures are checked by counting pixels of a hue in a box (`hue_check`).
