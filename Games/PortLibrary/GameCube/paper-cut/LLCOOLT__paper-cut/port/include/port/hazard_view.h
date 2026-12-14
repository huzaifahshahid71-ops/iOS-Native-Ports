#ifndef PORT_HAZARD_VIEW_H
#define PORT_HAZARD_VIEW_H

#ifdef __cplusplus
extern "C" {
#endif

/* High-contrast hazards (Accessibility > Finding your way, "Hazard outlines": port/src/aurora/hazard_view_aurora.c).
 * Most of what hurts Mario is found from the game's own data: collision with the spike, harmful-liquid or deep-water
 * attributes, and the field's Bullet Bills by their model. A hazard a room's own code moves and checks by hand (the
 * Palace of Shadow's fire bars, las_04) says where it is each frame it is drawn: a spot at x, y, z (its base), radius
 * and height wide, ringed this frame. Drawn only; a no-op where the setting is off and on the headless build. */
void portHazardSpot(float x, float y, float z, float radius, float height);

#ifdef __cplusplus
}
#endif

#endif
