# Paper Mario 64 extras

With your own Paper Mario (N64) ROM linked (Settings > Games and mods > Paper Mario 64 > Link Paper Mario 64), Paper
Cut can use more of it. Everything here is read from your ROM's cache in your user folder while you play;
nothing from the ROM is part of Paper Cut, and without a linked ROM none of it appears.

## The soundtrack

Settings > Audio > Soundtrack > **Soundtrack** has two more choices:

- **Paper Mario 64's**: each place, battle and many scenes play a fitting Paper Mario song.
- **Paper Mario 64's and the game's, by area**: about half the areas (the same ones every time) play Paper
  Mario's songs, the rest keep the game's.

The songs are played by Paper Cut's own player for the N64 game's music (its sequences and instrument banks),
on the game's music channel, so the game's fades, pauses and music volume apply. Tracks with no match
keep the game's music, and a file of yours in the music folder still wins over both. Only you hear it.

The muffled copies the game plays behind doors use the same songs.

## Enemies

Settings > Games and mods > PM64: foes and more > **Paper Mario 64 enemies** at **In the modes** (off at first): Paper Mario's own
enemies come into every battle mode (below), drawn as their sprites from your ROM, with their names and Tattles
from your ROM's text. Each one with a Thousand-Year Door cousin takes its place and fights with its cousin's moves (a
Paper Mario Koopa Troopa fights as a Koopa Troopa); the ones with no cousin (Shy Guys, Clubbas, Duplighosts...) join
with their own Paper Mario moves, as in the story. Not online, and not in replays.

They are enemy variants, so the **Enemy maker** (Tools > Editors) can make one too: *New Paper Mario 64 enemy*, then
change its numbers like any other; its code (`g=` in the code) works for anyone with a ROM linked. Its HP and
attack follow where it's met, as the story's do (below: Paper Mario's scaled to the chapter, or to a mode's depth),
with your changes on top.

### In the modes

**Enemies in the modes: how many** (shown with it on): a quarter of a mode's fights, half (the
default), three quarters or every fight. In a picked fight every enemy with a cousin is that cousin, and one in two
such fights (every one with no cousin in it) has a Paper Mario enemy with no cousin too, beside the others or in
the last one's place. Their numbers are Paper Mario's scaled to the mode's **depth**, counted as a story chapter
with the story's rule (below):

| Mode | Depth | Paper Mario's enemies |
| --- | --- | --- |
| Pit of 100 Trials | floors 1 to 100: chapter 1 to 8 | cousins; newcomers beside them |
| Paper Tower | floors 1 to 30: chapter 1 to 8 | as the Pit (its battles are the Pit's) |
| Master Quest | the area's chapter | cousins; newcomers beside them |
| Boss rush (and Boss refights) | the step, in story order: chapter 1 to 8 | a boss's summons with a cousin (Gold Fuzzy's horde as Paper Mario's Fuzzies); a lone boss has an **escort**, which runs off once its boss falls, so the boss's end is still the fight's |
| Endless Glitz Pit | from chapter 3, deeper every three rounds | cousins (Bandits, Pokeys, Spinies, Hammer Bros...; the Glitz Pit's Goombas as Shy Guys); newcomers beside them |
| Raid | chapter 8 | an escort beside the week's boss |
| Dojo | Mario's level (about 3 a chapter) | the dummy as its Paper Mario cousin (the Goomba, Spiny, Pokey, Bandit, Fuzzies, Hyper Cleft or Hammer Bro), still never falling |
| Versus | the higher side's level | one with no cousin on Luigi's side, acting in the enemies' phase |
| Card duel | the card player's stars (the rookie's cheap cards, the champion's best) | that share of a card player's deck, and of the two-player draft's twelve, are Paper Mario cards |
| Dungeon master | the story's chapter | with **Paper Mario 64 enemies** at **In the modes**, this setting's share of the story's fights, as the story's rule picks them; the dungeon master picks the moves of the ones with no cousin too (Jump attack, Rush attack, Shot, Attack on everyone, Heal, Gather strength) |

Bosses themselves, and fights that can't be won or end by the story's script (the Shadow Queen's first form,
Doopliss unbeaten), keep their own units. The roguelike's Paper Mario 64 floors are its own.

| Paper Mario enemy | fights as |
| --- | --- |
| Goomba, Spiked Goomba, Paragoomba, Hyper Goomba, Hyper Paragoomba | Goomba, Spiky Goomba, Paragoomba, Hyper Goomba, Hyper Paragoomba |
| Gloomba, Paragloomba, Spiked Gloomba | Gloomba, Paragloomba, Spiky Gloomba |
| Koopa Troopa, Paratroopa, Dark Koopa, Dark Paratroopa | Koopa Troopa, Paratroopa, Dark Koopa, Dark Paratroopa |
| Fuzzy, Forest Fuzzy, Jungle Fuzzy | Fuzzy, Green Fuzzy, Flower Fuzzy |
| Bob-omb, Bullet Bill, Bill Blaster | Bob-omb, Bullet Bill, Bill Blaster |
| Cleft, Hyper Cleft, Pokey, Pokey Mummy | Cleft, Hyper Cleft, Pokey, Poison Pokey |
| Bandit, Monty Mole, Shy Guy | Bandit, Big Bandit, Goomba (Glitzville) |
| Buzzy Beetle, Spike Top, Bony Beetle, Swooper, Stone Chomp | Buzzy Beetle, Spike Top, Red Spiky Buzzy, Swooper, Red Chomp |
| Lakitu, Spiny, Crazee Dayzee, Amazy Dayzee, Ruff Puff | Lakitu, Spiny, Crazee Dayzee, Amazy Dayzee, Ruff Puff |
| Putrid Piranha, Frost Piranha, Lava Bubble, Ember | Putrid Piranha, Frost Piranha, Lava Bubble, Ember |
| Dry Bones, Magikoopa, Koopatrol, Hammer Bro | Dry Bones, Magikoopa, Koopatrol, Hammer Bro |

Settings > Games and mods > PM64: foes and more > **Tattle Log: Paper Mario 64** lists the ones you have met in battle (kept in
`pm64_tattles.txt` in the user folder) with your ROM's Tattle for each.

The Journal has a **Paper Mario** entry too (after Records): a book page for each of the enemies above, with
its sprite from your ROM, its HP, the enemy it fights as and its Tattle; the ones not met yet are a dark
outline.

**Tattle cards**: each Paper Mario enemy is a card as well, marked "(64)": its cousin's Attack and Defense
with Paper Mario's HP. Yours once you've met it in battle; the card players use them too. In an online duel
they're only in the draft when both players have a ROM linked.

### In the story

Settings > Games and mods > PM64: foes and more > **Paper Mario 64 enemies** at **In the modes and every area they fit** (off at first;
**In the modes and Bowser's places** keeps them to Bowser's places): the story's own fights can have Paper Mario's enemies, the ones that fit each area: Goombas, Paragoombas and
Spiked Goombas in Petal Meadows, Koopa Troopas and Fuzzies by the hills, Clefts in Boggly Woods, Hyper
Goombas and Dayzees on Twilight Trail, Embers and Lava Bubbles in Pirate's Grotto, Ruff Puffs and Pokeys by
Riverside Station, Frost Piranhas at Fahr Outpost, Dry Bones in the Palace of Shadow. Each takes the place of its Thousand-Year Door cousin from the table above.

Paper Mario's enemies with no cousin here join a fight beside its enemies, with their own Paper Mario moves:
Forest Fuzzies and Hyper Goombas in Boggly Woods, Hyper Paragoombas on Twilight Trail, Clubbas and
Duplighosts in Creepy Steeple, Spy Guys and Spear Guys on Keelhaul Key, Pyro Guys in Pirate's Grotto, Shy
Guys, Groove Guys and Spy Guys by Riverside Station, Clubbas at Fahr Outpost, Shy Guys and Medi Guys in the
X-Naut Fortress, Duplighosts in the Palace of Shadow.

- **How many**: two fights in five (the same ones every time: they're picked by the room and the enemy). It
  applies from the next room.
- **In the field** the enemy whose fight is picked wanders as its Paper Mario sprite, with the game's own
  field behaviour (chasing, first strikes, stomps and hammer hits before the battle). Only enemies: the
  townsfolk (Toads, sailors, shopkeepers) always look like themselves, and each enemy becomes its own kind
  (a Koopa a Koopa, an Ember an Ember; Monty Mole and Shy Guy stand in only in the Pit and Master Quest).
- **In battle** each enemy of the fight with a Paper Mario cousin is that cousin: its sprite and its
  animations from your ROM (standing, walking, running, jumping, attacking, hurt, burnt, dizzy, asleep, in
  its shell), its name and Tattle from your ROM (the Tattle's HP and Attack are the ones it has here), and
  its cousin's moves (most are the same attacks in both games).
- **Its numbers**: Paper Mario's HP and attack, scaled to the Thousand-Year Door's chapter by chapter:
  HP = Paper Mario's HP x (a typical enemy's HP in this chapter / in its own Paper Mario chapter), rounded,
  and the same for the attack. A Goomba in Petal Meadows keeps 2 HP and 1 attack; a Dry Bones in the Palace
  of Shadow has 10 HP and 4 attack. Defence, statuses, coins, Star Points and items are the cousin's, so
  the area's rewards are the game's.
- **Left alone**: bosses, the story's scripted fights, the Glitz Pit's matches, the Pit of 100 Trials and the
  play modes' own fights (they have the setting above).
- **Online and replays**: the host's setting applies, and only when every player has a ROM linked; the
  picks are the same in every game. A replay plays back the same where a ROM is linked.

## Bosses

Settings > Games and mods > PM64: foes and more > **Paper Mario 64 bosses** (off at first; any choice but Off): the boss rush ends with ten of Paper Mario's
bosses, and once the story is over each can be fought again from the Modes tab's **Boss refights**:
Jr. Troopa, the Koopa Bros., Tutankoopa, Tubba Blubba, General Guy, Lava Piranha, Huff N. Puff, the Crystal
King, Kammy Koopa and Bowser. Each is drawn as its sprite from your ROM, with its name and Tattle from your
ROM (Kammy, whom Paper Mario never fights, has a Tattle of Paper Cut's own), and fights with its own moves
made for Paper Cut from what each does in Paper Mario: jumps, rushes, shots, blows at the whole party,
quakes, heals and charges, some only once it's below half its HP.

In the story (**Paper Mario 64 bosses** at **In Rogueport**), each boss
waits in Rogueport once its Paper Mario partner's TTYD counterpart has joined (Jr. Troopa after Goombella, the Koopa Bros. after
Koops, their rematch after Bobbery, General Guy once chapter 4 is over; the Crystal King, Kammy Koopa and
Bowser near the end) and stays until it's beaten. With **Paper Mario 64 partners** at **Won from their
bosses**, beating a boss there or from **Paper Mario 64 bosses: list** is how its partner joins you
([ROM_LINK.md](ROM_LINK.md#the-partners)); at **Join with their partner**, the partners join with their TTYD
counterparts.

Walking into a boss in Rogueport (or talking to it) is an ordinary story battle, right there: Mario as he is, with
his own partners and items. It's optional, so Run Away works as in any ordinary battle: you drop some coins and
the boss is still there for another go. The boss list and the board's fights can be fled too (back where you
started); the boss rush can't. Losing a Rogueport fight is a Game Over, as with any of the game's own bosses. Jr.
Troopa, met in the prologue, fights as in his first Paper Mario fight (plain Jr. Troopa, a few HP); the boss list
and the board ask whether you want his first fight or his last one (his last, with all three forms, unless you say
otherwise).

### In their own chapters

Settings > Games and mods > PM64: foes and more > **Paper Mario 64 bosses**: **In Rogueport** or **In
their chapters** (the default once your ROM is linked; one place or the other, never both). In their chapters, each boss waits as an optional fight in a room of the
Thousand-Year Door chapter that matches its own Paper Mario chapter, paired as the soundtrack pairs the places
(above):

| Paper Mario boss (its chapter) | Waits in | From |
| --- | --- | --- |
| Jr. Troopa (prologue, Goomba Village) | Petal Meadows, the low meadow by the pipe from Rogueport | the end of chapter 1, with Goombella |
| Koopa Bros. (1, their fortress) | Petal Meadows, the raised meadow by the pipe | the end of chapter 1, with Koops |
| Huff N. Puff (6, Flower Fields' sky) | Boggly Woods' first glade, its back edge | the end of chapter 2, with Flurrie |
| Tubba Blubba (3, Boo's Mansion) | Creepy Steeple's hall, its west end | leaving Twilight Town (chapter 4), with Vivian |
| General Guy (4, Shy Guy's Toy Box) | Glitzville's plaza, south-east | after chapter 4, as in Rogueport |
| Tutankoopa (2, Dry Dry Ruins) | Keelhaul Key's jungle, the west nook | the end of chapter 5, with Yoshi |
| Lava Piranha (5, Mt. Lavalava) | Keelhaul Key's jungle, the clearing | the end of chapter 5, with Vivian |
| Koopa Bros.' rematch | Glitzville's plaza, south-west (a rematch in the Glitz Pit's town) | the end of chapter 5, with Bobbery |
| Crystal King (7, Crystal Palace) | Fahr Outpost, the south yard | after chapter 7, as in Rogueport |
| Kammy Koopa (8) | the Palace of Shadow's entrance hall, north-east | reaching the Palace of Shadow |
| Bowser (8, his castle) | the Palace of Shadow's entrance hall, south-west | after the credits |

- **Story-safe.** A boss comes to its chapter's room only once that chapter's story is over there (Hooktail
  Castle's rooms and the Great Tree's are bridges, stairs and story scenes, so the bosses wait in the open rooms
  beside them), and only while Mario is the one playing: Peach's and Bowser's turns pass through some of these
  rooms (Bowser's in Petal Meadows) and never meet them. Nothing of the story depends on them: they are optional.
- **Reachable.** Each spot is open floor from the room's own collision, off the way Mario walks through, away from
  its doors and NPCs. The placement check of Rogueport's spots (`TTYD_PM64_PLACEMENT`) checks these too; a spot with
  no floor under it (a changed map) keeps its boss away rather than in the air.
- **The fight.** Walk into it or talk to it: the same ordinary story battle as in Rogueport, on the room's own
  battle stage (the stage of the room's own enemies), scaled to Mario's level, no running away.
- **The reward.** What a win in Rogueport gives (its star, its achievement, and with *Paper Mario 64 partners* won
  from their bosses its partner), and in its own chapter a **Shine Sprite** as well, for Merlon.
- **Star Haven is the refight hall.** A boss beaten on this file waits there as a memory (once Star Haven is open),
  to fight again any time: no Shine Sprite, star or partner a second time (as in Boss refights), and a loss is no
  Game Over. It shows in every setting but Off, **Boss rush and refights only** included: a boss beaten in the boss
  rush counts, one you have not beaten is not there.

How strong: a boss in Rogueport scales to Mario's level against its chapter in Paper Mario, from half of Paper
Mario's HP and attack for a low level up to exactly Paper Mario's numbers at that level or past it, never more.
From the boss list, the board or Boss refights it scales the same way; in the boss rush they're as strong as the game's post-game: HP 2.5 times
Paper Mario's, each hit 2 more than Paper Mario's. Not online or in a replay.

### The dojo

Settings > Games and mods > PM64: foes and more > **PM64 dojo** (on): The Master and his
students Chan and Lee stand in Star Haven's front-west corner, drawn as their sprites from your ROM. Talk to any of
them and The Master offers the next fight, in Paper Mario's order: **Chan**, **Lee**, then **The Master** three
times. Their HP, attacks and lines are Paper Mario's: Chan's Shell Toss (a jump flips him onto his back for a turn),
Lee taking your partner's shape (the Paper Mario partner it stands for) for a turn before his Flying Tackle, and The
Master's three rounds of growing strength (50, 75 and 99 HP; his Strike, then Strike Twice, then Strike Thrice). They
scale to Mario's level as the boss list's do. The fights are in a ring; a loss is no Game Over. Each first win gives a
rank, as Paper Mario's dojo did: the First to Fourth Degree, then The Master's **Diploma**, which comes with a
**Power Rush** badge. The First Degree and the Diploma are achievements. After the Diploma, The Master stays for
training bouts, no reward again.

## Badges

Settings > Games and mods > PM64: foes and more > **Paper Mario 64 badges**: Rowf comes from Toad Town to the Star Haven corner of
Rogueport's plaza (at the end of the partners' back row) and sells Paper Mario badges the Thousand-Year Door hasn't got, for
coins. Their names, descriptions, BP and icons are your ROM's; Rowf is drawn as his sprite from it.

| Badge | What it does here |
| --- | --- |
| Attack FX A, B, C, D, E | the sound of Mario's attacks changes (TTYD's Attack FX R, G, B, Y, P) |
| Dizzy Stomp | a Jump that makes the enemy dizzy (it takes Sleepy Stomp's place in the menu while no Sleepy Stomp is worn) |
| Mega Jump, Mega Smash | Power Jump, Power Smash with one more power level (two of TTYD's badges in one) |
| Power Quake, Mega Quake | Quake Hammer with one or two more power levels |
| Triple Dip | three items in a turn (two Double Dips in one) |
| Damage Dodge | Mario's Defense goes up by 1 |
| Peekaboo | every enemy's HP shows, tattled or not |
| Pay-Off | after a battle won, a coin for each point of damage Mario took |
| Speedy Spin | the Spin Dash goes faster and further (with Spin Dash on) |
| Spin Attack | a Spin Dash into an enemy is a first strike: the spin hammer's, with its banner (with Spin Dash on) |
| Dizzy Attack | a Spin Dash into an enemy leaves the front enemy dizzy for 3 turns (with Spin Dash on) |

Online, they're only there when every player has a ROM linked. Without a ROM the badges you bought stay in
your bag with the game's look, and do nothing.

## Spin Dash

Settings > Adventure > Style and hero > **Spin Dash** (off by default, off in Console-accurate mode; no ROM needed):
Mario dashes forward spinning, as Z does in Paper Mario, from standing, walking or running on the ground. The
stick bends it a little; a wall, a jump, the hammer, the partner's move or a fall ends it at once. It meets walls,
slopes and exits as a run does, and once it is over Mario walks or runs on as the stick asks.

Without a ROM linked, or with its sounds off, it is TTYD's own spin, built from what the game left unused: the turn
and the pose of an unused spin motion of Mario's (`mot_kaze`, which no code enters: it speeds up to 60 degrees a
frame, then slows to a stop facing left or right) and the whirlwind sound of Tornado Jump. With your Paper Mario
ROM linked and its sounds on, it is Paper Mario's: its turn, its pose and its spin sounds. The dash itself is the
same either way.

- **Controls**: Z on the keyboard (Spin Dash in Controls > Controllers > Bindings, where a controller button can be given
  too), or a tap of the game's L, which Mario doesn't use in the field: a controller's left trigger, the touch
  controls' L. With the paper notes on, L is theirs too, so a spin takes a tap of it where no note is near (a
  hold is the notes' quick wheel). With "Read paper notes with A" on (Settings: Multiplayer), a note opens with A
  instead ([PAPER_NOTES.md](PAPER_NOTES.md)) and a tap of L always spins, a note nearby or not. On a touch screen,
  the swirl button just left of Y (shown while the Spin Dash is on; move it in the layout editor): steer with the
  left thumb and tap it with the right.
- **Brothers mode**: Luigi spins too, by his player's L or binding. Online, a guest's Luigi spins in its own
  game at once, and what he hits is the host's game's, as with his hammer.
- **Badges**: with Paper Mario 64 badges on, Rowf sells Speedy Spin, Spin Attack and Dizzy Attack (above).
  Without either of the last two, a spin into an enemy is a plain touch, as in Paper Mario.
- **Online**: the host's setting; no ROM needed for the spin itself (the badges are Rowf's, as above).

## Tayce T.'s recipes

Settings > Games and mods > PM64: foes and more > **Tayce T.'s recipes**: Zess T. cooks Paper Mario's dishes too, from Paper Mario's
own recipes (one ingredient, two ingredients with the Cookbook, and Tayce T.'s dishes cooked with something
else). Their names, descriptions, icons and what they restore are your ROM's. Rowf, at the Star Haven corner of
Rogueport's plaza, comes for them as well and sells the Paper Mario ingredients the game hasn't got.

| Dish | Restores | Notes |
| --- | --- | --- |
| Fried Shroom, Hot Shroom, Sweet Shroom | 6 HP 2 FP, 15 HP 5 FP, 30 HP 20 FP | |
| Bland Meal, Yummy Meal, Deluxe Feast | 10/10, 20/20, 40/40 | |
| Boiled Egg, Yoshi Cookie | 8/8, 15/15 | |
| Frozen Fries, Potato Salad | 15 HP, 10 HP | |
| Nutty Cake, Big Cookie, Special Shake, Healthy Juice | 10, 20, 20, 40 FP | |
| Lime Candy, Lemon Candy, Apple Pie | 20 FP, 5 HP 15 FP, 5 HP 15 FP | |
| Super Soda | 5 FP | cures as a Tasty Tonic does |
| Kooky Cookie | 15 FP | in battle electrifies, hides or puts to sleep, as a Love Pudding |
| Strange Cake | | the Kooky Cookie's effect; battle only |
| Egg Missile | | thrown as an Egg Bomb |

Rowf's ingredients: Iced Potato, Goomnut, Melon, Lime, Lemon, Apple, Strange Leaf and Stinky Herb (each is food
too, as in Paper Mario). Paper Mario's Koopa Leaf, Dried Pasta and Egg are the game's Turtley Leaf, Fresh Pasta
and Mystic Egg; its dishes the game already has (Koopa Tea, Spaghetti, Electro Pop, Fire Pop, the Honey, Maple
and Jelly Shrooms ...) are the game's own.

- A pair the game has its own recipe for stays the game's, except four, so that four dishes can be made at all:
  Mushroom + Dried Shroom (Fried Shroom), Super Shroom + Dried Shroom (Hot Shroom), Life Shroom + Cake Mix (Sweet
  Shroom), Fire Flower + Mystic Egg (Egg Missile). The game's dishes for those pairs have other recipes.
- Left out: the recipes that need a berry or Dried Fruit (what they make has other recipes), and the Coco Pop
  and the Jelly Pop, whose recipes are the game's Coco Candy's and Jelly Candy's.
- The Start menu's recipe book lists the dishes after the game's, with a hint for the ones not cooked yet. What
  each save file has cooked is kept beside it in your user folder (`Recipes/<game id>/file<n>.txt`, as the area
  maps are), so a new game starts a book of its own and the save itself stays the GameCube's.

Online, only when every player has a ROM linked. Without a ROM the dishes in your bag stay food, with the
game's look and their English names. As with Paper Cut's other items, a copy for Dolphin or a GameCube has them
sold (docs/SAVE_FILES.md).

## The partners in a paper look

Settings > Games and mods > PM64: foes and more > **TTYD look** (off at first; GitHub #58): the Paper Mario
partners drawn as Thousand-Year Door paper models, in the field, in battle, on the Party tab and around the world.
Each is the Thousand-Year Door's own paper model of that partner (from your disc), posed part by part as their
Paper Mario sprite moves, frame for frame, with the sprite's own face and features from your ROM. Tucked into his
shell (his shell moves, field and battle), Kooper is the Thousand-Year Door's own Koopa shell in his blue.

Where a model can't be made (a disc file missing), that partner is their sprite as a paper cut-out instead:

- **The paper edge.** Each piece of the sprite gets the white paper edge the game's characters have round them:
  every clear pixel within two of the sprite's own is the paper's warm white, with a soft rim past that.
- **Smooth, not pixel-sharp.** The sprites are filtered as the game's paper is, not drawn as hard pixels.
- **Shaded.** The room's lights fall on them as on a sheet of paper that curls a little (the top turned up, the
  bottom down), so they shade with the room as the game's characters do.
- **Thickness.** A copy of the cut-out a little behind, in the paper edge's grey: hidden face on, it shows as the
  edge of the paper while they turn (the game's paper turn), and in battle as they spin.
- **The paper looks.** With Settings' **Paper shadows** on they cast the game's paper shadow too, shaped like
  their cut-out; the paper physics and the smooth edges apply as to the game's characters.

Draw only: nothing about play changes, and online each player sees their own choice. Watt's sparks stay light,
not paper.

## Star Haven

A room of Paper Cut's own, reached by the signboard in the Star Haven corner of Rogueport's plaza (from Petal
Meadows on): a plaza of starred cream tiles floating on clouds under a twilight sky, a round dais at its back with a
great gold star turning over it, a colonnade and a balustrade round its back half, and a walkway with star lamps out
of each side, both back to the plaza. Its shape is Paper Cut's own; its textures are made on your device from your
own Thousand-Year Door disc (tiles, gold, marble and clouds from Poshley Heights, the Palace of Shadow and other
rooms, recoloured), so neither game's files are in Paper Cut's.

- With your ROM linked and **Paper Mario 64 at home in the story** on, the Paper Mario partners you have met wait on
  an arc before the dais: talk to one and they come along. Rowf's badge shop and the boss list's board stand on
  either side, and the bosses you have beaten wait at the back as memories (above). The first visit opens with a
  short scene. With either Paper Mario 64 **Soundtrack** choice, the room plays Paper Mario's own Star Haven theme
  from your ROM; otherwise the Thousand-Year Door chamber's theme.
- With your Super Paper Mario disc linked and **Super Paper Mario bosses** on, its bosses wait there to be fought
  again. That needs no Paper Mario ROM: the room opens for either.

## The partners around the world

**Partners around the world** (with Games and mods > Paper Mario 64 > **Paper Mario 64 partners** on;
GitHub #82): each Paper Mario partner who has joined but isn't in your party now (not your pick for their TTYD
partner's place) waits in a place of the Thousand-Year Door that suits them, drawn as themselves and idling on
their own animations. Talk to one for a word and to bring them along; the one they replace goes to their own
place. Someone in your party never stands about as well.

| Partner | Where | From |
|---|---|---|
| Goombario | Petal Meadows, the low meadow | after chapter 1 |
| Kooper | Petalburg, south of the inn | after chapter 1 |
| Bombette | Fahr Outpost, the south yard | late in chapter 7 |
| Parakarry | Rogueport's east side, below Merlon's | after chapter 3 |
| Watt | Twilight Town, by the inn | after chapter 4 |
| Sushie | Keelhaul Key, the beach camp | after chapter 5 |
| Lakilester | Glitzville's plaza | after chapter 4 |
| Bow | Creepy Steeple's hall | after chapter 4 |

Each stands on open floor away from the room's paths, doors and story scenes, and only once that room's story is
over. Goombella's Tattle of one is Paper Mario's own description of them from your ROM, where it has the game's
language. Not in replays; online, with everyone's ROM linked, as the partners themselves.

## Japanese and iQue text

A Japanese or iQue ROM links as the US and European ones do (by its SHA-1), and its text is read as that release
writes it:

- **Japanese.** Its three character sets (kana, full-width letters and the kanji, chosen by codes in the text) and
  its button marks are read as the Japanese release's letters. On the Japanese release of the game, Paper Mario's
  text then stands in for the game's where the US ROM's English does on the US release: the partners' move names
  and descriptions in battle, their Party tab descriptions, Goombario's Tattles, the bosses' and enemies' names,
  Tattles and lines, the badges' and Tayce T.'s dishes' names and descriptions. It is drawn in the game's own font:
  a message with a letter that font hasn't got (a handful of kanji: 根, 汽, 野, 陽, 谷) keeps the game's own text, or
  Paper Cut's English name, instead. Paper Mario's own line breaks are kept (its lines fit the game's boxes).
- **On the US or European release**, a Japanese ROM's text isn't the game's language: the names are Paper Cut's
  English ones and the moves the game's own, as with a US ROM on a language Paper Mario never had.
- **iQue.** Its Chinese is read too, but the game has no font with those letters, so the game shows the English
  names and its own texts with an iQue ROM (as before); the text is there for a Chinese font to come.
- The Japanese release numbers its messages differently: Paper Cut asks for each by the US number and finds the
  Japanese one by the message's name in the PM64 decomp (as `tools/port/gen_pm64_text_tables.py` writes them out:
  numbers and character codes only, nothing of the ROM). A Japanese ROM linked with an earlier Paper Cut needs
  linking once more, so its move table is found.

## Small touches

- **Star Spirits** (Settings > Games and mods > Paper Mario 64 > Paper Mario 64 Star Spirits, on): while Mario does a Special move,
  one of the seven Star Spirits looks on from the top of the screen, each Special its own.
- **Paper Mario 64 look** (the Start menu's Wardrobe, under Mario, with a ROM linked): Mario drawn as his Paper
  Mario sprite, in the field and in battle, as tall as TTYD's Mario (the Paper Mario 64 partners and enemies keep
  their Paper Mario sizes beside him); his hammer swings are Paper Mario's own, the hammer in his hands, step by
  step at Paper Mario's timing: in battle the hammer set down, pulled back, held over his head (shaking once the
  command's gauge is full) and swung down; Hammer Throw throws Paper Mario's hammer; the Spin Hammer (in the field
  and in battle) is Paper Mario's Spin Smash; Fire Drive and the other hammer badges TTYD has and Paper Mario
  hasn't swing as the Hammer does. In his paper forms (plane, boat, tube, paper-thin, the Spring Jump) he is TTYD's Mario.

These read one more part of the ROM, the item icons, and the player's sprites (in the sprite section). Tayce T.'s
recipes read the item table too. A ROM linked with an earlier Paper Cut needs linking once more for them.
