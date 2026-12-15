// (tests) the term dump's frame constants (port/include/port/remake_termdump.h), from the room light's inputs:
// included in remake_3d.cpp's namespace just before lightPass, which calls it once a frame
void termDumpFrame(const PortRoomLight& in, Mtx camView) {
  if (std::getenv("TTYD_REMAKE_TERMDUMP") == nullptr || sRoom == nullptr) {
    return;
  }
  float view[12], toRoom[12];
  for (int r = 0; r < 3; r++) {
    for (int c = 0; c < 4; c++) {
      view[r * 4 + c] = camView[r][c];
      toRoom[r * 4 + c] = sToRemake[r][c];
    }
  }
  float lut[rtd::kLutN];
  for (int i = 0; i < rtd::kLutN; i++) {
    lut[i] = rset::shownGx(rtd::lutLevel(i));
  }
  rtd::frame(in, view, sToRemakeOk ? toRoom : nullptr, sRoomName.c_str(), sStatFrame - sLightFrame0,
             rset::headroom(), rset::probeGain(sLook), lut);
}
