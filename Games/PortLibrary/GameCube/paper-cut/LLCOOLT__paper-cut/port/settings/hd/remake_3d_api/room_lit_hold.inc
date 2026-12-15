// The fade into a remake room held until the room is lit (remake_3d_api/room_lit_hold.h; room_deferred.cpp litHold)

int portRemakeRoomLitHold(void) {
  // (only while the light pass will light the room: with Lighting Off it never does, and the fade stayed closed its
  // whole 90-frame wait, a black screen on entry: rmlight_gor_01_lightoff)
  // and then while the room still loads (coverHold: its maps, models, textures and pipelines done behind the cover, not
  // in the first seconds shown, 12-04), with the light's pass or without it
  if (!mapsOn() || sRoom == nullptr) {
    return 0;
  }
  const bool lit = deferredLive() && rdef::litHold();
  return coverHold(lit) ? 1 : 0;
}
