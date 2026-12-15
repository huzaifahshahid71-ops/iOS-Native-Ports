#include "mobile_power.h"
#include <stdatomic.h>

static atomic_int thermal_state = -1;

void mobile_power_set_thermal_state(int state) {
    if (state < 0) state = 0;
    if (state > 3) state = 3;
    atomic_store_explicit(&thermal_state, state, memory_order_relaxed);
}

double mobile_power_render_lines(double now) {
    static const double limits[] = {900, 810, 720, 540};
    static double lines, recover_at;
    static int previous = -1;
    int state = atomic_load_explicit(&thermal_state, memory_order_relaxed);
    if (state < 0) return 0;
    double target = limits[state];
    if (!lines || target < lines) lines = target;
    // Reduce immediately when hot; wait for 30 seconds of a stable cooler state before
    // recovering, then raise by at most 90 lines per ten seconds to avoid heat oscillation.
    if (state != previous) recover_at = now + 30;
    if (target > lines && now >= recover_at) {
        lines += 90;
        if (lines > target) lines = target;
        recover_at = now + 10;
    }
    previous = state;
    return lines;
}
