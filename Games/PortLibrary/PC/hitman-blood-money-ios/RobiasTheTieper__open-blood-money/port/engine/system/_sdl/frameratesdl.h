#ifndef OPENBLOOD_PORT_FRAMERATESDL_H
#define OPENBLOOD_PORT_FRAMERATESDL_H

// The port can run faster than the PS2's 30 gameplay frames a second
// (docs/guide/frame-rate.md). Game code that changes something by a fixed
// amount each frame goes through these, so that it changes as much per second
// as on the PS2. Each one gives exactly the PS2's own value at 30 frames a
// second, so the port then runs that code exactly as the PS2 does. They use
// real time, not game time: the PS2 runs such code once per frame whatever the
// time multiplier is (sysinterfacesdl.cpp).

// Whether the port runs at the PS2's 30 frames a second, where the game's
// per-frame code needs no change.
bool PS2FrameRate();

// The part of a 1/30 s frame the current frame covers: 1 at 30 frames a
// second, about 0.21 at 144. A step made each frame is multiplied by it.
float PS2FrameFraction();

// The part of a 1/60 s field the current frame covers: 2 at 30 frames a second,
// 1 at 60. For code the PS2 ran at 60 frames a second (the in-game map).
float PS2FieldFraction();

// FACTOR raised to the frame fraction: a value multiplied by FACTOR each PS2
// frame is multiplied by this instead (FACTOR itself at 30 frames a second).
float PS2FrameDecay(float fFactor);

// The fraction of the way a value moves towards its target in this frame when
// the PS2 moves it FRACTION of the way each frame: 1 - (1 - FRACTION) ^ frame
// fraction (FRACTION itself at 30 frames a second).
float PS2FrameLerp(float fFraction);

// Whether this frame completes one more 1/30 s of real time. Always true at 30
// frames a second; at 144 about one frame in 4.8. A counter the PS2 steps once
// a frame steps only on these frames.
bool PS2FrameTick();

#endif
