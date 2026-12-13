// Hooks compiled into the tier0_360.dll module library (disc version 0.0.0.3; see
// disc-manifest.json).

#include "l4d2_tier0_pch.h"

#include "fpu_setup.h"

// lis r11,0x82C0; addi r10,r11,0xDB0
L4D2_FPU_SETUP_HOOK(sub_82C19750, 0x82C00DB0u)
