// The room light (port/include/port/room_light.h): remake_3d.cpp's lightPass at the 3D scene's passes.

int portRemake3dLightPass(float (*view)[4]) {
  return lightPass(view);
}

int portRemake3dLightWanted(void) {
  return sRoomDrawFrame + 2 > sStatFrame && sRoomDrawFrame != ~0u && rperf::roomLight() <= 1 ? 1 : 0;
}
