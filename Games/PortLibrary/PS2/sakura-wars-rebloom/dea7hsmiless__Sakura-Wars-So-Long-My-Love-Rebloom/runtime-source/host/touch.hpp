// On-screen controls for the mobile builds. The overlay calls these setters;
// the window merges the state into the first controller port, beside the
// keyboard and any real controller, so a Bluetooth pad keeps working too.
#pragma once

#include <cstdint>

namespace touch {

enum Button {
    Cross = 0,
    Circle,
    Square,
    Triangle,
    L1,
    R1,
    L2,
    R2,
    L3,
    R3,
    Start,
    Select,
    Up,
    Down,
    Left,
    Right,
    ButtonCount
};

struct State {
    unsigned buttons = 0;
    int lx = 128, ly = 128;
    int rx = 128, ry = 128;
    int l2 = 0, r2 = 0;
    bool tapped = false;
};

// Reads REBLOOM_TOUCH (1/on). Called when the window opens.
void configure();
bool enabled();

void button(int button, bool down);
void stick(int which, int x, int y);   // which: 0 left, 1 right; x/y 0..255, 128 center
void trigger(int which, int value);    // which: 0 L2, 1 R2; value 0..255
void tap();
void reset();

State read();

}  // namespace touch
