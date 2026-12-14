# Frame rate

The port starts at **Match display** on a computer and at 60 fps on a phone or tablet. Choose a fixed limit (30, 60, 120, 144, or 240 fps) on the Display tab.

Higher limits make camera movement smoother and use more CPU and GPU time. The port adjusts input, animation and physics for elapsed time. Ragdolls and cloth can update less often than the picture. Full mission playthroughs at high frame rates have limited test coverage.

## Presentation

With vertical sync on, the display's refresh caps the rate: 144 fps on a 60 Hz display runs at 60, and a late frame waits a whole refresh. At a rate equal to the refresh rate or above it, the display alone paces the frames, so each refresh shows one new frame. Below it, a timer paces them. Turning vertical sync off lets a rate above the refresh rate run, with tearing. A limit at the refresh rate without vertical sync drifts against the refresh, so now and then a frame is shown twice and the next one dropped.

Phones and tablets start with vertical sync on: their screens never tear, so presenting without it only drops frames. On Android the game also tells the system its frame rate, so a 90 or 120 Hz screen can switch to a refresh rate the frames divide evenly. On Android 13 and later it reports each frame's work to the system's performance hints, so that the processor is not clocked down between frames and then too slow for the next busy one. Ragdolls and cloth are simulated in steps (up to 40 a second each, 50 for cloth with PC physics), so above those rates their motion is shown in steps.

The game prepares its graphics pipelines when it starts, before a mission loads, rather than the first time each is needed in play, so a new effect does not stall a frame. The first start after a graphics driver update can take a moment longer while the driver compiles them.

At a 60 fps limit on a 144 Hz display each frame stays on screen for two or three refreshes, which looks less smooth than 60 fps on a 60 or 120 Hz display. Variable refresh (G-Sync or FreeSync) or a 120 or 240 Hz display mode avoids it.

[Frame timing](../development/port/frame-timing.md) explains the simulation steps, the measurements at 30 and 144 fps, and what made frames miss a locked 60.
