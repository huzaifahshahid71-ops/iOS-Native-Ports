// Hooks compiled into the engine_360.dll module library (disc version 0.0.0.3; see
// disc-manifest.json).

#include "l4d2_engine_pch.h"

#include "fpu_setup.h"

// lis r11,0x86B2; addi r10,r11,-0x71D0
L4D2_FPU_SETUP_HOOK(sub_86C820B8, 0x86B18E30u)
