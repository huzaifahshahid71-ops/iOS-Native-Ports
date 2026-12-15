// remake maps: a GameCube room's point in remake units for music/bridge, and the room model's
// shape boxes for the hybrid collision (declared in port/remake_3d.h; moved out of remake_3d.cpp's tail)
// a GameCube room's point in its remake room's units: the inverse of the row's fit (roomDraw: gc = T + RotY(s * r)),
// whether or not the remake map is drawn (the music's volume zones, headless too). remakeName (optional) gets the
// remake file the row uses ("las_02" for las_06). 0 when the room has no row
int portRemakeRoomFromGc(const char* gcMap, const float gc[3], float remake[3], const char** remakeName) {
  if (gcMap == nullptr || gc == nullptr || remake == nullptr) {
    return 0;
  }
  const Room* row = nullptr;
  for (const Room& r : kRemakeRooms) {
    if (std::strcmp(r.map, gcMap) == 0) {
      row = &r;
    }
  }
  if (row == nullptr || row->scale == 0.0f) {
    return 0;
  }
  const float a = row->rotY * 3.14159265f / 180.0f, c = std::cos(a), s = std::sin(a);
  const float x = gc[0] - row->tx, y = gc[1] - row->ty, z = gc[2] - row->tz;
  remake[0] = (c * x - s * z) / row->scale;
  remake[1] = y / row->scale;
  remake[2] = (s * x + c * z) / row->scale;
  if (remakeName != nullptr) {
    *remakeName = row->remake;
  }
  return 1;
}

// the hybrid collision's bone -> region map (remake_collision_pc.c, collision #2): the room model's shape number
// index, its box in the room model's own units (the .csb's, before the row's fit; with the bone moves and stair bends
// the room is drawn with), its bone's name, and whether it is drawn as the room stands now. 0: not drawn and stays so
// (the row's hide list, the room script's load-time hides (nodeStatesApply), the model's rest, a material that is
// never drawn or belongs to another time of day; a hidden parent hides its subtree, as hideApply does); 1: drawn;
// 2: drawn or not as the game plays (a story gate, a GameCube part's link, a wall that gives way to the camera).
// Shadow-only shapes (cast, never drawn) are 0. -1: past the last, or no room
int portRemake3dRoomShapeBox(int index, float lo[3], float hi[3], const char** bone) {
  if (sRoom == nullptr || !sRoomModel || sInBattleStage || index < 0 || lo == nullptr || hi == nullptr) {
    return -1;
  }
  const Model& m = *sRoomModel;
  if (size_t(index) >= m.shapes.size()) {
    return -1;
  }
  const size_t nb = m.bones.size();
  // the load-time visibility (hideApply's base less the always-hidden bones, subtrees down) and the bones that play
  std::vector<bool> v = sRoomVisBase;
  v.resize(nb, true);
  std::vector<bool> live(nb, false);
  auto mark = [&](std::vector<bool>& set, int b, bool to) {
    if (b >= 0 && size_t(b) < nb) {
      set[size_t(b)] = to;
    }
  };
  for (int b : sHideAlways) {
    mark(v, b, false);
  }
  for (const StoryGate& g : sStoryGates) {
    mark(live, g.bone, true);
  }
  for (const auto& [part, b] : sHideLinks) {
    mark(live, b, true);
  }
  for (const auto& [part, b] : sHideLinksAfter) {
    mark(live, b, true);
  }
  for (const CamSideBone& g : sCamSide) {
    mark(live, g.bone, true);
  }
  for (size_t i = 0; i < nb; i++) {
    const int par = m.bones[i].parent;
    if (par >= 0 && size_t(par) < i) {
      v[i] = v[i] && v[size_t(par)];
      live[i] = live[i] || live[size_t(par)];
    }
  }
  const Shape& s = m.shapes[size_t(index)];
  const size_t b = s.bone >= 0 && size_t(s.bone) < nb ? size_t(s.bone) : 0;
  if (bone != nullptr) {
    *bone = nb > 0 ? m.bones[b].name.c_str() : "";
  }
  // the box's eight corners into model space (skinned shapes hold model-space positions already, as drawModel)
  const bool modelSpace = (!s.bi.empty() && !m.invBind.empty()) || b >= sRoomWorld.size();
  for (int i = 0; i < 3; i++) {
    lo[i] = 1e30f;
    hi[i] = -1e30f;
  }
  for (int c = 0; c < 8; c++) {
    const float p[3] = {(c & 1) ? s.hi[0] : s.lo[0], (c & 2) ? s.hi[1] : s.lo[1], (c & 4) ? s.hi[2] : s.lo[2]};
    float q[3] = {p[0], p[1], p[2]};
    if (!modelSpace) {
      const std::array<float, 12>& w = sRoomWorld[b];
      for (size_t r = 0; r < 3; r++) {
        q[r] = w[r * 4] * p[0] + w[r * 4 + 1] * p[1] + w[r * 4 + 2] * p[2] + w[r * 4 + 3];
      }
    }
    for (int i = 0; i < 3; i++) {
      lo[i] = std::fmin(lo[i], q[i]);
      hi[i] = std::fmax(hi[i], q[i]);
    }
  }
  const bool matOff = (s.mat >= 0 && size_t(s.mat) < m.mats.size() &&
                       (m.mats[size_t(s.mat)].noDraw || stateHidden(m.mats[size_t(s.mat)]))) ||
                      (nb > 0 && m.bones[b].decalShield);
  if (s.idx.empty() || matOff || !v[b]) {
    return live[b] && !s.idx.empty() && !matOff ? 2 : 0;
  }
  return live[b] ? 2 : 1;
}
