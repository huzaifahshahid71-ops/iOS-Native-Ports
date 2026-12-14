Practice states and the developer view
======================================

Two of the Tools tab's tools (Settings, F1 > Tools > **Practice states** and **Streaming**) for learning tricks and looking at rooms.

## Practice states

Named states, one per trick, kept in folders, that last from one run of the game to the next and can be sent to
someone else as a file.

- **Save here**: type a folder (or pick one with the arrow) and a name, then **Save here**, in the field or a
  battle. A state of that name in that folder is replaced.
- **Load**: each folder lists its states with where they were made. Loading closes the page and puts the game back.
- **Export...** writes one state as a `.ttydstate` file; **Import a state file...** puts one in the folder typed
  above (or the folder it came from). **Open the folder** shows them on disk:
  `<user folder>/practice_states/<game id>/<folder>/<name>.ttydstate`.

How exact a load is depends on where the state comes from:

| The list says | Loads |
|---|---|
| **Exact (this run)** | exactly as saved, like a save state, mid-battle and all: this run keeps the newest four exactly |
| **From its save** | its save (the story, the items and badges, the party, the room) with Mario where he stood: another run of the game, an imported file, or an older state of this run |
| **Gone (battle or scene)** | nothing: it was made in a battle or a scene, which only its own run could put back |

A state's save is made as a Save Block makes one, only in the field with Mario free to move (not inside a house
or shop, not during a mode). It loads as the card's file 4, never over your files 1 to 3. The file holds the
release it was made with: a US state doesn't load in the Japanese or European release.

Like save states, practice states are never made or loaded online (or in a co-op guest's copy of the host's
world), never in a replay, and never loaded on a hardcore file. A load counts as practice: no achievements until
a file is loaded again.

## Developer view

**Developer view** (a toggle) draws the room's insides over the field, through every wall:

| Colour | What |
|---|---|
| light blue | collision: walls and floors |
| red | collision that hurts: spikes, lava, deep water |
| blue | shallow water |
| yellow | blocks, switches and other objects |
| grey | what Mario walks through |
| green | triggers: what starts a scene or an event when stood on, faced, hit or pushed |
| pink | loading zones: the room's exits |
| white, red, orange cylinders | hitboxes: Mario's, enemies', other characters' |

**Developer tools** picks which of these are drawn, lists the room's exits (with the room and entrance they lead
to) and triggers (with what sets them off), and has **Noclip**: Mario flies through the room, the stick moving
him across it from the camera's view, A up, B down, R three times as fast. Exits and triggers don't fire while
flying; a scene that takes the controls over still moves him its own way. Noclip ends with Noclip: off.

The developer view counts as a rule change (Console-accurate mode turns it off), is off online, and noclip
counts as practice (no achievements until a file is loaded again) and isn't in replays.
