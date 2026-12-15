// (remake_3d.cpp, after passFogFill) the remake look's post chain's values in the remake room's own units
// (port/include/port/room_light.h post*, port/settings/features/room_post.cpp): the view to the room, the remake
// camera's eye there, the screen fog's rows from the room's keys and the live block's, the depth of field's row 0,
// the bloom's bright-pass switches and the remake's own threshold and blend factor (the live block's bloomCfg).
// Included inside remake_3d.cpp's anonymous namespace.

void postFill(Mtx camView, PortRoomLight& in) {
  const rprm::Room& r = rprm::room();
  const rprm::Block& b = rprm::live();
  in.postOk = 0;
  in.postFogBits = 0;
  in.brightness = 1.0f; // (the GameCube game has no brightness setting: the remake's level 0)
  in.bloomOn = !r.ok || r.bloomOn ? 1 : 0;
  in.bloomBinarize = r.ok && r.bloomBinarize ? 1 : 0;
  const float k = roomScale();
  in.postScale = k > 0.0f ? k : 1.0f;
  // the depth of field's row 0 (its distances radial from the eye, remake units)
  float r0[4], r1[4];
  rpost::dofRows(r.dofNear[0], r.dofNear[1], r.dofFar[0], r.dofFar[1], r.dofBlur, 0.0f, 0.0f, r0, r1);
  std::copy(r0, r0 + 4, in.postDof);
  in.postDofBlur = r.dofBlur;
  Mtx inv;
  if (!r.ok || k <= 0.0f || PSMTXInverse(camView, inv) == 0) {
    return;
  }
  // the view to the room: the room's transform's inverse after the view's (without one: the view's own axes)
  Mtx toRoom;
  if (sToRemakeOk) {
    PSMTXConcat(sToRemake, inv, toRoom);
  } else {
    for (int i = 0; i < 3; i++) {
      for (int j = 0; j < 4; j++) {
        toRoom[i][j] = i == j ? 1.0f / k : 0.0f;
      }
    }
  }
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 4; j++) {
      in.postToRoom[i * 4 + j] = toRoom[i][j];
    }
  }
  float eye[3];
  if (!fogEyeView(&camView[0][0], eye)) {
    eye[0] = eye[1] = eye[2] = 0.0f;
  }
  Vec ev = {eye[0], eye[1], eye[2]}, er;
  PSMTXMultVec(toRoom, &ev, &er);
  in.postEye[0] = er.x, in.postEye[1] = er.y, in.postEye[2] = er.z;
  in.postOk = 1;
  // the bloom's threshold and blend factor: the live block's bloomCfg x and z, as each category apply copies them
  if (in.bloom) {
    in.bloomCut = b.bloom[0];
    in.bloomBlend = std::max(b.bloom[2], 0.0f);
  }
  // the screen fog: shown by the room's /expfog/visible (and the live block's), its two switches the room's
  if (!passFog() || !r.fogVisible || !b.fogVisible || envOn("TTYD_REMAKE_NOFOG")) {
    return;
  }
  rpost::FogParams p;
  p.distOn = r.fogDistOn;
  p.heightOn = r.fogHeightOn;
  p.distStart = b.fogDistStart, p.distEnd = b.fogDistEnd, p.distExp = b.fogDistExp;
  p.heightStartType = r.fogHeightType;
  p.heightStart = b.fogHStart, p.heightEnd = b.fogHEnd, p.heightExp = b.fogHExp;
  p.farZClip = r.fogHeightFarZ, p.azimuth = r.fogHeightAz, p.altitude = r.fogHeightAlt;
  for (int c = 0; c < 3; c++) {
    p.color[c] = b.fogRgb[c];
  }
  p.intensity = b.fogIntensity;
  p.blend = r.fogMode;
  in.postFogBits = rpost::fogBits(p);
  in.postFogBlend = p.blend;
  const rpost::FogRows f = rpost::fogRows(p, in.postEye);
  std::memcpy(in.postFog, f.r, sizeof(in.postFog));
}
