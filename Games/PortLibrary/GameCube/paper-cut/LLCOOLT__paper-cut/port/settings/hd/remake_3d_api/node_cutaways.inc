// Per-frame node cutaways: room-model bones we hide or show every frame by the camera or the player (not load-time
// states, so the states tables leave them out). The inputs are the GameCube's: where the GameCube runs the same cutaway
// on its own parts, the bone follows that part's hide flag (exact by construction); else the GameCube camera, put
// through the room fit into the room model's space.
//  - aji_08: the ceiling and room bones follow the GameCube's heya_tenura_onoff parts S_tenura / S_heya.
//  - gor_01: the front wall hides (and the back wall shows) as the GameCube's gate_disp hides S_gai_kabe_k (Mario in
//    front of the gate, z > -100).
//  - gor_02: the front wall follows the GameCube's S_gai_kabe_mae (front_wall_keshi); with the front up, the back wall
//    shows below 135 degrees of camera direction and the left wall from it, else both show.
//  - gor_03: rotY > -45 hides the front wall and shows the left wall, else the reverse.
//  - las_10: eye z > 80 hides both covers; else the camera target's height picks one: 19 <= y < 21 the first,
//    39 <= y < 41 the second, otherwise neither (the room model's units). The target is the GameCube's cameraAt
//    (GUESS). Its walls and pillars: the camside rule (remake_3d.cpp).
//  - tik_13: the leaning cardboard bone leaves out while Mario stands within 4 units of it (he drew behind it).
//  - rsh_02: the corridor and cabin outer-wall bones hide while the GameCube's corridor part "rouka" is hidden (Mario
//    in a cabin), show otherwise.
//  - tou_04: the three outer-wall bones hide while Mario stands in front of their doors' records (GUESS: the record's
//    +z side, within 60 units): off unless $TTYD_REMAKE_CUTAWAYS_DOOR=1.
// The camera direction is the GameCube's viewYaw put in [0, 360) (las_10's octant formula is the GameCube's temae_kesu
// one); rotY is that value negated, put in (-180, 180] (GUESS: that range). $TTYD_REMAKE_CUTAWAYS=0: none of them.

namespace {
bool cutawayEnvOn(const char* k) {
  const char* v = std::getenv(k);
  return v != nullptr && v[0] != '\0' && v[0] != '0';
}
// a GameCube map part is up (its MAPOBJ_FLAG_HIDE clear); a room without it: -1
int cutawayGcShown(const char* part) {
  const void* obj = mapGetMapObj(part);
  return obj == nullptr ? -1 : (*static_cast<const uint32_t*>(obj) & 0x1u) == 0 ? 1 : 0;
}
} // namespace

extern "C" int portRemakeCamAt3d(float out[3]); // (port/src/common/remake_camat_pc.c)
extern "C" int portRemakeCamYaw3d(float* out);

// the rules of the room now: bones (sRoomModel's) and whether each shows, up to `max`; 0: none for this room
int portRemakeNodeCutaways(const float (*view)[4], const float (*place)[4], int* bones, unsigned char* shown, int max) {
  static const bool off = envOff("TTYD_REMAKE_CUTAWAYS");
  static const bool doorOn = cutawayEnvOn("TTYD_REMAKE_CUTAWAYS_DOOR");
  if (off || sRoom == nullptr || !sRoomModel || max <= 0) {
    return 0;
  }
  const std::string room = std::string(sRoom->map).substr(0, 6);
  if (room != "aji_08" && room != "gor_01" && room != "gor_02" && room != "gor_03" && room != "las_10" &&
      room != "tou_04" && room != "rsh_02" && room != "tik_13") {
    return 0;
  }
  int n = 0;
  std::string state, why; // (the log line: each bone's choice, the inputs that made it)
  auto put = [&](const char* bone, bool show) {
    const int b = boneIndex(*sRoomModel, bone);
    state += std::string(" ") + bone + (b < 0 ? "=NO BONE" : show ? "=shown" : "=hidden");
    if (b >= 0 && n < max) {
      bones[n] = b;
      shown[n] = show ? 1 : 0;
      n++;
    }
  };
  // one line per change of the choice (the test pass reads it); a room's first frames always print one
  struct LogOnExit {
    const std::string& room;
    const std::string& state;
    const std::string& why;
    ~LogOnExit() {
      static std::string last;
      static int left = 0;
      static std::string lastRoom;
      if (room != lastRoom) {
        lastRoom = room;
        left = 60;
        last.clear();
      }
      const std::string line = state.empty() ? std::string(" (no rule ran)") : state;
      if (left > 0 && line + why != last) {
        left--;
        last = line + why;
        RLOG("cutaways %s:%s |%s", room.c_str(), line.c_str(), why.c_str());
      }
    }
  } logOnExit{room, state, why};
  auto note = [&](const char* fmt, double a, double b = 0.0) {
    char buf[96];
    std::snprintf(buf, sizeof(buf), fmt, a, b);
    why += buf;
  };
  float yaw = 0.0f;
  const bool yawOk = portRemakeCamYaw3d(&yaw) != 0;
  float dir = std::fmod(yaw, 360.0f); // (the camera direction in [0, 360))
  dir = dir < 0.0f ? dir + 360.0f : dir;
  const float rotY = dir > 180.0f ? 360.0f - dir : -dir; // (-dir, in (-180, 180])
  if (yawOk) {
    note(" dir %.0f rotY %.0f", dir, rotY);
  } else {
    why += " (no camera yaw)";
  }
  if (room == "aji_08") {
    const int c = cutawayGcShown("S_tenura"), r = cutawayGcShown("S_heya");
    note(" GC S_tenura %.0f S_heya %.0f (1 up, 0 hidden, -1 no part)", c, r);
    if (c >= 0) {
      put("#h9cdf1525e987b4dc", c == 1);
    }
    if (r >= 0) {
      put("#h3bfb1f4887b672f0", r == 1);
    }
  } else if (room == "gor_01") {
    const int k = cutawayGcShown("S_gai_kabe_k");
    note(" GC S_gai_kabe_k %.0f (1 up, 0 hidden, -1 no part)", k);
    if (k >= 0) {
      put("#h1b6d23dbc3395348", k == 1);
      put("#h1b6d27dbc3395a14", k != 1);
    }
  } else if (room == "gor_02") {
    const int f = cutawayGcShown("S_gai_kabe_mae");
    note(" GC S_gai_kabe_mae %.0f (1 up, 0 hidden, -1 no part)", f);
    if (f >= 0) {
      put("#h1b6d23dbc3395348", f == 1);
      put("#h1b6d27dbc3395a14", f != 1 || !yawOk || dir < 135.0f);
      put("#h1b6d1ddbc3394916", f != 1 || !yawOk || dir >= 135.0f);
    }
  } else if (room == "tik_13" && sMarioOk) {
    // tik_13's leaning cardboard (the shapes of its cardboard material) stands where the GameCube walks Mario, beside the
    // left crate stack (about (-57, 0, -90)): the GameCube's collision lets him stand there, and he drew behind it
    // (sweep corner1: only his head showed). While he is within 4 units of its box (the
    // room model's units, in xz) the bone leaves out; a bone that also carries other materials is left alone (logged)
    struct CardBox {
      std::string bone;
      float lo[2], hi[2];
      bool shared;
    };
    static const Model* sCardFor = nullptr;
    static std::vector<CardBox> sCards;
    if (sCardFor != sRoomModel.get()) {
      sCardFor = sRoomModel.get();
      sCards.clear();
      for (const Shape& s : sRoomModel->shapes) {
        if (s.mat < 0 || size_t(s.mat) >= sRoomModel->mats.size() || s.bone < 0 ||
            size_t(s.bone) >= sRoomModel->bones.size() || !rtNameEq("#hf3f4e98eab694319", sRoomModel->mats[size_t(s.mat)].name.c_str())) {
          continue;
        }
        const std::string& bn = sRoomModel->bones[size_t(s.bone)].name;
        // (the shapes' positions are bone-local: the bone's place in the room model is its parents' translations added)
        float off[2] = {0.0f, 0.0f};
        for (int up = s.bone; up >= 0; up = sRoomModel->bones[size_t(up)].parent) {
          off[0] += sRoomModel->bones[size_t(up)].t[0];
          off[1] += sRoomModel->bones[size_t(up)].t[2];
        }
        CardBox* cb = nullptr;
        for (CardBox& c : sCards) {
          if (c.bone == bn) {
            cb = &c;
          }
        }
        if (cb == nullptr) {
          sCards.push_back({bn, {1e9f, 1e9f}, {-1e9f, -1e9f}, false});
          cb = &sCards.back();
        }
        for (size_t v = 0; v + 2 < s.pos.size(); v += 3) {
          cb->lo[0] = std::min(cb->lo[0], s.pos[v] + off[0]);
          cb->hi[0] = std::max(cb->hi[0], s.pos[v] + off[0]);
          cb->lo[1] = std::min(cb->lo[1], s.pos[v + 2] + off[1]);
          cb->hi[1] = std::max(cb->hi[1], s.pos[v + 2] + off[1]);
        }
      }
      for (CardBox& c : sCards) {
        for (const Shape& s : sRoomModel->shapes) {
          if (s.bone >= 0 && size_t(s.bone) < sRoomModel->bones.size() && sRoomModel->bones[size_t(s.bone)].name == c.bone &&
              s.mat >= 0 && size_t(s.mat) < sRoomModel->mats.size() && !rtNameEq("#hf3f4e98eab694319", sRoomModel->mats[size_t(s.mat)].name.c_str())) {
            c.shared = true;
          }
        }
        RLOG("cutaways tik_13: cardboard bone %s box x %.1f..%.1f z %.1f..%.1f%s", c.bone.c_str(), c.lo[0], c.hi[0],
             c.lo[1], c.hi[1], c.shared ? " (shared with other materials: left alone)" : "");
      }
    }
    Mtx inv, pl;
    std::memcpy(pl, place, sizeof(Mtx));
    if (!PSMTXInverse(pl, inv)) {
      return n;
    }
    const Vec mw = {sMarioAt[0], sMarioAt[1], sMarioAt[2]};
    Vec m;
    PSMTXMultVec(inv, &mw, &m);
    note(" Mario at %.1f %.1f (room model units, xz)", m.x, m.z);
    for (const CardBox& c : sCards) {
      if (c.shared) {
        continue;
      }
      const bool hit = m.x > c.lo[0] - 4.0f && m.x < c.hi[0] + 4.0f && m.z > c.lo[1] - 4.0f && m.z < c.hi[1] + 4.0f;
      put(c.bone.c_str(), !hit);
    }
  } else if (room == "rsh_02") {
    // the Excess Express (rsh_02_a/b/c, also the cabin hom_11/12's cutscene changes to, "nidome"): the corridor's
    // wall and the cabins' outer wall follow the GameCube's corridor part ("rouka"), hidden while Mario is in a
    // cabin (rsh_02.c: heya_N/haikei_N shown, rouka and tobira hidden)
    const int rouka = cutawayGcShown("rouka");
    note(" GC rouka %.0f (1 up, 0 hidden, -1 no part)", rouka);
    if (rouka >= 0) {
      put("Outside", rouka == 1);
      put("#hd03f56ed3ff77969", rouka == 1);
    }
  } else if (room == "gor_03" && yawOk) {
    put("#h1b6d23dbc3395348", !(rotY > -45.0f));
    put("#h1b6d1ddbc3394916", rotY > -45.0f);
  } else if (room == "las_10" || room == "tou_04") {
    // the room model's space: the eye (from the view), the look-at point and Mario (GameCube world, through the fit)
    Mtx inv, pl;
    std::memcpy(pl, place, sizeof(Mtx));
    if (!PSMTXInverse(pl, inv)) {
      return n;
    }
    if (room == "las_10") {
      float atW[3];
      if (portRemakeCamAt3d(atW) == 0) {
        return n;
      }
      const Vec eyeW = {-(view[0][0] * view[0][3] + view[1][0] * view[1][3] + view[2][0] * view[2][3]),
                        -(view[0][1] * view[0][3] + view[1][1] * view[1][3] + view[2][1] * view[2][3]),
                        -(view[0][2] * view[0][3] + view[1][2] * view[1][3] + view[2][2] * view[2][3])};
      const Vec atV = {atW[0], atW[1], atW[2]};
      Vec eye, at;
      PSMTXMultVec(inv, &eyeW, &eye);
      PSMTXMultVec(inv, &atV, &at);
      const bool far = eye.z > 80.0f;
      note(" eye z %.1f target y %.1f (room model units)", eye.z, at.y);
      put("#h88f709782e18f4ed", !far && at.y >= 19.0f && at.y < 21.0f);
      put("#h88f706782e18efd4", !far && at.y >= 39.0f && at.y < 41.0f);
    } else if (doorOn && sMarioOk) {
      const Vec mw = {sMarioAt[0], sMarioAt[1], sMarioAt[2]};
      Vec m;
      PSMTXMultVec(inv, &mw, &m);
      auto inFront = [&](const char* rec) {
        for (const Dispos& d : sDispos) {
          if (rtNameEq(rec, d.record.c_str())) {
            const float ry = d.rot[1] * 3.14159265f / 180.0f;
            const float fx = std::sin(ry), fz = std::cos(ry);
            const float dx = m.x - d.pos[0], dz = m.z - d.pos[2];
            const float ahead = dx * fx + dz * fz, side = std::fabs(dx * fz - dz * fx);
            return ahead > 0.0f && ahead < 60.0f && side < 60.0f;
          }
        }
        return false;
      };
      put("#hbe8af603e2d76406", !inFront("#hf1fdaec9271f683e"));
      put("#hbe8b0a03e2d78602", !inFront("#hd0bd7c07b0a98bc1"));
      put("#hbe8b1003e2d79034", !inFront("#hf1fdafc9271f69f1"));
    }
  }
  return n;
}
