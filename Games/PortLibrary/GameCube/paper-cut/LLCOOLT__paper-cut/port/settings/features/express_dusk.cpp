// Modes > After the story > Dusk rides on the Excess Express (port/include/port/express_dusk.h,
// port/src/common/express_dusk_pc.c; GitHub #95): its own setting, off by default, tagged Experimental
// (settings_layout.cpp's express_dusk). Not online or in a replay (the game side's check).
#include "port/express_dusk.h"
#include "port/settings.h"

namespace {

struct Register {
  Register() {
    portSettingsDeclare("pg_express_dusk", 0, 0, 1);
  }
} sRegister;

} // namespace
