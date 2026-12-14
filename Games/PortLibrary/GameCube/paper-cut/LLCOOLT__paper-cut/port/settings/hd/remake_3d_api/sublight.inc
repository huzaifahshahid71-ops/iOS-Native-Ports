// The remake look's light moving to a sub-params slot during play (port/include/port/remake_subparams.h): the blend
// from the light as it is to the slot's, the slot a room holds through its reloads, the switches due later, a battle
// stage's timed switches and the camera-height blend. What to switch to and when comes from the callers and the
// switch table (the player's own remake scripts); this file only blends, as the remake blends its categories
// (room_params.h): straight over its time in game frames at 60 a second, an on/off value on from the first frame
// and off only at the end, names at the middle.

} // extern "C" (C++ helpers below; reopened before the entry points)

extern "C" void portShotRequest(const char* name); // (port/platform.h: a capture of the next frame)

namespace subp {

constexpr float kFrameMs = 1000.0f / 60.0f; // (the GameCube's frame: blends and waits keep step with the game)

float nowMs() { return float(sStatFrame) * kFrameMs; }

float mixf(float a, float b, float t) { return a + (b - a) * t; }
float mixAngle(float a, float b, float t) {
  float d = std::fmod(b - a, 360.0f);
  d = d > 180.0f ? d - 360.0f : d < -180.0f ? d + 360.0f : d;
  return a + d * t;
}
void mix3(float* o, const float* a, const float* b, float t) {
  for (int i = 0; i < 3; i++) {
    o[i] = mixf(a[i], b[i], t);
  }
}

// an on/off value t of the way: on wherever the blend of 0 and 1 is not exactly 0
bool mixOn(bool a, bool b, float t) { return mixf(a ? 1.0f : 0.0f, b ? 1.0f : 0.0f, t) != 0.0f; }

// b's set, its numbers taken t of the way from a's (on/off values by mixOn; names and files: b's past halfway)
rset::Set mixLook(const rset::Set& a, const rset::Set& b, float t) {
  if (t >= 1.0f) {
    return b;
  }
  rset::Set o = t < 0.5f ? a : b;
  o.shadow = mixOn(a.shadow, b.shadow, t);
  o.bloom = mixOn(a.bloom, b.bloom, t);
  o.vignette = mixOn(a.vignette, b.vignette, t);
  o.paper = mixOn(a.paper, b.paper, t);
  o.sunUp = mixAngle(a.sunUp, b.sunUp, t);
  o.sunTurn = mixAngle(a.sunTurn, b.sunTurn, t);
  mix3(o.sunRgb, a.sunRgb, b.sunRgb, t);
  // fog: a side without it fades from (or to) the other's at no colour
  {
    rset::Set fa = a, fb = b;
    if (!fa.fog && fb.fog) {
      fa.fogNear = fb.fogNear, fa.fogFar = fb.fogFar;
      std::fill(fa.fogRgb, fa.fogRgb + 3, 0.0f);
    } else if (fa.fog && !fb.fog) {
      fb.fogNear = fa.fogNear, fb.fogFar = fa.fogFar;
      std::fill(fb.fogRgb, fb.fogRgb + 3, 0.0f);
    }
    o.fog = a.fog || b.fog;
    o.fogNear = mixf(fa.fogNear, fb.fogNear, t);
    o.fogFar = mixf(fa.fogFar, fb.fogFar, t);
    mix3(o.fogRgb, fa.fogRgb, fb.fogRgb, t);
  }
  o.bloomCut = mixf(a.bloomCut, b.bloomCut, t), o.bloomGain = mixf(a.bloomGain, b.bloomGain, t);
  mix3(o.skyRgb, a.skyRgb, b.skyRgb, t);
  mix3(o.cubeRgb, a.cubeRgb, b.cubeRgb, t);
  mix3(o.flat, a.flat, b.flat, t);
  o.bounce = mixf(a.bounce, b.bounce, t), o.stops = mixf(a.stops, b.stops, t);
  o.vigSize = mixf(a.vigSize, b.vigSize, t), o.vigSoft = mixf(a.vigSoft, b.vigSoft, t);
  o.chIndirect = mixf(a.chIndirect, b.chIndirect, t), o.chDirect = mixf(a.chDirect, b.chDirect, t);
  o.chLit = mixf(a.chLit, b.chLit, t), o.chFloor = mixf(a.chFloor, b.chFloor, t), o.chWrap = mixf(a.chWrap, b.chWrap, t);
  mix3(o.chAdd, a.chAdd, b.chAdd, t);
  o.shadowDark = mixf(a.shadowDark, b.shadowDark, t);
  return o;
}

struct Blend {
  bool on = false;
  bool battle = false;
  rset::Set from, to;
  float t0 = 0, ms = 0;
  std::string slot;
};
// $TTYD_REMAKE_SUBPARAMS_SHOTS=1 (rows): a capture as each blend starts and as it ends, "sub_<slot>_before/_after"
bool shotsOn() {
  static const bool on = envOn("TTYD_REMAKE_SUBPARAMS_SHOTS");
  return on;
}
void shot(const std::string& slot, const char* when) {
  if (shotsOn()) {
    portShotRequest(("sub_" + slot + "_" + when).c_str());
  }
}
Blend sBlend;
std::string sNow = "default", sPrev = "default";
std::string sHeldRoom, sHeldSlot; // the slot the field room holds ("" none; "default" the set itself)
struct Later {
  std::string room, slot;
  float ms, due;
};
std::vector<Later> sLater;
// the battle stage's timed switches (portRemakeSubSwitchStage), from when its set loaded
std::string sStageFor;
std::vector<PortSubSwitch> sStage;
size_t sStageNext = 0;
float sStage0 = 0;
// the camera-height blend (portRemakeSubEyeRule) of the room it was asked for
const Room* sEyeRoom = nullptr;
int sEyeRule = -1;
std::string sEyeSlot;
float sEyeBase = 0, sEyeSpan = 1, sEyeT = -1;
rset::Set sEyeLo, sEyeHi;
float sEyeSet[2] = {0, 0}; // (what the last apply left: a reload of the room's light puts the set back)
// the camera-height blend takes the render params' live block along with the set (the light pass's fog, exposure
// and the probes' strength read it): reading the slot left them on the slot's whole while the set showed the rest.
// $TTYD_REMAKE_EYEPARAMS=0: the set alone, as before
bool eyeParamsOn() {
  static const bool on = !envOff("TTYD_REMAKE_EYEPARAMS");
  return on;
}

// sLight again from look(), as the room's light keeps it (the bake's turned sun, the sky's share)
void relight(bool battle) {
  if (battle || sRoom == nullptr) {
    lookLight(0.0f);
    return;
  }
  const float sky = sLight.skyScale;
  lookLight(sRoom->rotY + (sSunTurned ? 180.0f : 0.0f));
  for (float& v : sLight.sky) {
    v *= sky;
  }
  sLight.skyScale = sky;
}

// the field room's light loaded again with the held slot (lookLoad asks fieldSlot), as a set change does
void fieldReload() {
  lookLoad(sLightSet, sRoom->rotY, sRoom->remake, sLightState);
  roomLightFit(sRoom->rotY);
  lampsAttach();
}

void blendTo(const std::string& slotIn, float ms) {
  const std::string slot = slotIn.empty() ? "default" : slotIn;
  if (!mapsOn() || root().empty()) {
    return;
  }
  const bool battle = sInBattleStage;
  if (!battle && (sRoom == nullptr || !sRoomModel)) {
    return;
  }
  const rset::Set from = rset::now();
  sPrev = sNow;
  sNow = slot;
  if (battle) {
    const std::string set = from.name;
    if (set.empty() || !rset::read(root(), set)) {
      return;
    }
    if (slot != "default") {
      rset::slot(root(), slot);
    }
  } else {
    sHeldRoom = sRoom->remake;
    sHeldSlot = slot;
    fieldReload();
  }
  RLOG("sub params: %s over %.0f ms (%s, before %s)", slot.c_str(), ms, battle ? "battle" : "field", sPrev.c_str());
  std::printf("[subparams] blend %s over %.0f ms starts at frame %u\n", slot.c_str(), double(ms), sStatFrame);
  if (ms <= 0.0f) {
    sBlend.on = false;
    if (battle) {
      relight(true);
    }
    return;
  }
  sBlend.on = true;
  sBlend.slot = slot;
  shot(slot, "before");
  sBlend.battle = battle;
  sBlend.from = from;
  sBlend.to = rset::now();
  sBlend.t0 = nowMs();
  sBlend.ms = ms;
  rset::put(from);
  relight(battle);
}

void blendTick() {
  if (!sBlend.on) {
    return;
  }
  if (sBlend.battle != sInBattleStage) { // (the battle began or ended under it: its end state stands)
    sBlend.on = false;
    return;
  }
  const float u = std::clamp((nowMs() - sBlend.t0) / sBlend.ms, 0.0f, 1.0f);
  const float t = u; // (the remake's ease 0: straight)
  rset::put(mixLook(sBlend.from, sBlend.to, t));
  relight(sBlend.battle);
  if (u >= 1.0f) {
    sBlend.on = false;
    std::printf("[subparams] blend %s done after %.0f ms (frame %u)\n", sBlend.slot.c_str(),
                double(nowMs() - sBlend.t0), sStatFrame);
    shot(sBlend.slot, "after");
    if (!sBlend.battle && sRoom != nullptr) {
      roomLightFit(sRoom->rotY);
    }
  }
}

// a placed record's fade clip in ms by the remake's frame (the clip whose name marks it as the fade), -1 none
float recordFadeMs(const char* record) {
  const float frameMs = portRemakeSubFrameMs();
  if (record == nullptr || frameMs <= 0.0f) {
    return -1.0f;
  }
  for (const Dispos& d : sDispos) {
    if (d.record != record) {
      continue;
    }
    Model* m = modelFor(d.model, "", true);
    if (m == nullptr) {
      return -1.0f;
    }
    for (const auto& kv : m->animByName) {
      if (kv.first.find(portRemakeSubName(PORT_SUBNAME_FADE_CLIP)) != std::string::npos &&
          m->anims[size_t(kv.second)].frames > 0.0f) {
        return m->anims[size_t(kv.second)].frames * frameMs;
      }
    }
  }
  return -1.0f;
}

void stageTick() {
  if (!sInBattleStage || sSubStage.empty()) {
    sStageFor.clear();
    sStage.clear();
    return;
  }
  if (sSubStageNew || sStageFor != sSubStage) {
    if (!portRemakeSubSwitchReady()) {
      return; // (asked again next frame: the stage's set already loaded, its switches start once they are read)
    }
    sSubStageNew = false;
    sStageFor = sSubStage;
    PortSubSwitch buf[32];
    const int n = portRemakeSubSwitchStage(sSubStage.c_str(), buf, 32);
    sStage.assign(buf, buf + n);
    sStageNext = 0;
    sStage0 = nowMs();
    RLOG("sub params: battle stage %s, %d timed switch(es) from the player's scripts", sSubStage.c_str(), n);
  }
  while (sStageNext < sStage.size()) {
    const PortSubSwitch& s = sStage[sStageNext];
    const float at = s.atMs >= 0.0f ? s.atMs : PORT_SUBPARAMS_DEFAULT_DELAY_MS;
    if (nowMs() - sStage0 < at) {
      break;
    }
    sStageNext++;
    if (std::strcmp(s.slot, "?") != 0) {
      blendTo(s.slot, s.ms >= 0.0f ? s.ms : PORT_SUBPARAMS_DEFAULT_MS);
    }
  }
}

void laterTick() {
  const float now = nowMs();
  for (size_t i = 0; i < sLater.size();) {
    if (sRoom == nullptr || sLater[i].room != sRoom->remake) {
      sLater.erase(sLater.begin() + long(i)); // (Mario left the room)
    } else if (now >= sLater[i].due) {
      const Later l = sLater[i];
      sLater.erase(sLater.begin() + long(i));
      if (l.slot != sHeldSlot || sHeldRoom != sRoom->remake) {
        blendTo(l.slot, l.ms);
      }
    } else {
      i++;
    }
  }
}

std::string fieldSlot(const std::string& room) {
  return !sHeldRoom.empty() && room == sHeldRoom ? sHeldSlot : std::string();
}

} // namespace subp

extern "C" {

void portRemake3dSubParams(const char* slot, float ms) { subp::blendTo(slot != nullptr ? slot : "", ms); }

const char* portRemake3dSubParamsPrev(void) { return subp::sPrev.c_str(); }

const char* portRemake3dBattleStage(void) { return sInBattleStage ? sSubStage.c_str() : ""; }

void portRemakeSubParamsField(const char* slot, float ms, const char* record) {
  const std::string s = slot == nullptr || *slot == '\0' ? "default" : slot;
  if (sInBattleStage || sRoom == nullptr) {
    return;
  }
  if (subp::sHeldRoom == sRoom->remake && subp::sHeldSlot == s) {
    return; // (the same slot again)
  }
  const float clip = subp::recordFadeMs(record);
  subp::blendTo(s, clip >= 0.0f ? clip : ms);
}

void portRemakeSubParamsFieldLater(const char* slot, float ms, float delayMs) {
  if (sRoom == nullptr || sInBattleStage) {
    return;
  }
  subp::sLater.push_back(subp::Later{sRoom->remake, slot != nullptr && *slot != '\0' ? slot : "default", ms,
                                     subp::nowMs() + delayMs});
}

void portRemakeSubParamsRoomLoad(void) {
  subp::sHeldRoom.clear();
  subp::sHeldSlot.clear();
  subp::sLater.clear();
  subp::sBlend.on = false;
  subp::sNow = subp::sPrev = "default";
  subp::sEyeRoom = nullptr;
}

void portRemake3dSubParamsEye(const float* eye) {
  using namespace subp;
  if (eye == nullptr || sRoom == nullptr || !sRoomModel || sInBattleStage || !sToRemakeOk || sBlend.on ||
      !mapsOn()) {
    return;
  }
  if (sEyeRoom != sRoom || sEyeRule < 0) {
    char slot[16] = "";
    sEyeRule = portRemakeSubEyeRule(sRoom->remake, slot, int(sizeof(slot)), &sEyeBase, &sEyeSpan);
    sEyeRoom = sRoom;
    sEyeSlot = slot;
    sEyeT = -1.0f;
    if (sEyeRule != 1) {
      return;
    }
    sEyeLo = rset::now();
    const std::string rest = rprm::target();
    if (!rset::slot(root(), sEyeSlot)) {
      sEyeRule = 0;
      return;
    }
    sEyeHi = rset::now();
    rset::put(sEyeLo);
    if (eyeParamsOn()) {
      rprm::toCategory(rest, 0.0f, 0); // (the render params back on the rest category too: the slot's read moved them)
    }
    RLOG("sub params: %s by the camera's height (%.2f + %.2f) from the player's scripts", sEyeSlot.c_str(), sEyeBase,
         sEyeSpan);
  }
  if (sEyeRule != 1) {
    return;
  }
  const float y = sToRemake[1][0] * eye[0] + sToRemake[1][1] * eye[1] + sToRemake[1][2] * eye[2] + sToRemake[1][3];
  const float t = std::clamp((y - sEyeBase) / sEyeSpan, 0.0f, 1.0f);
  const rset::Set& k = rset::now();
  const bool reloaded = k.fogNear != sEyeSet[0] || k.sunUp != sEyeSet[1];
  if (!reloaded && sEyeT >= 0.0f && std::fabs(t - sEyeT) < 0.005f) {
    return;
  }
  sEyeT = t;
  rset::put(mixLook(sEyeLo, sEyeHi, t));
  if (eyeParamsOn()) {
    rprm::direct(sEyeSlot, t, false); // (the render params' live block the same share of the way)
  }
  relight(false);
  sEyeSet[0] = rset::now().fogNear;
  sEyeSet[1] = rset::now().sunUp;
}

void portRemake3dSubParamsTick(void) {
  subp::laterTick();
  subp::stageTick();
  subp::blendTick();
}
