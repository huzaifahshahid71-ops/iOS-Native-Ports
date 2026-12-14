#pragma once

// Called on iOS at launch and on thermal notifications (0 nominal .. 3 critical).
// Other platforms leave this disabled. Settings and the selected frame rate stay unchanged.
void mobile_power_set_thermal_state(int state);
double mobile_power_render_lines(double now);
