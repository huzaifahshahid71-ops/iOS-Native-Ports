#ifndef OPENBLOOD_PORT_HITMAN3_GUI__SDL_PCLAYOUTSDL_H
#define OPENBLOOD_PORT_HITMAN3_GUI__SDL_PCLAYOUTSDL_H

// The PC version's HUD and menu layout (pc_layout; docs/guide/enhancements.md#pc-hud-and-menu-layout,
// docs/development/pc-differences/gui-and-input.md). The game functions that place
// the weapon display, the health and disguise bars, the container menu, the briefing
// screens and the inventory description are replaced in port/ (hudlayoutoverridesdl.cpp,
// menulayoutoverridesdl.cpp, slideroverridesdl.cpp); each uses the PC's numbers
// while this is true and the PS2's otherwise.
bool PortPcLayout();
// The disguise and health bars' width: 8 with the PC layout, 6 on the PS2
// (hudlayoutoverridesdl.cpp).
float PortOsdBarWidth();

#endif
