// HD textures' Prepare seen from another page (Settings Plan 2, G5; port/include/port/hd_prepare.h): included at
// the end of hd_textures.cpp, so it sees the job. The pace of a run is kept (hd_pace_ms: milliseconds a texture,
// hd_pace_total: how many it had) for the next estimate.
namespace {

int* sPaceMs;
int* sPaceTotal;

void paceDeclare() {
  if (sPaceMs == nullptr) {
    sPaceMs = portSettingsDeclare("hd_pace_ms", 0, 0, 600000);
    sPaceTotal = portSettingsDeclare("hd_pace_total", 0, 0, 1000000);
  }
}

// a run's pace noted while it runs (from 32 textures on, then every 64): the next estimate's
void paceNote() {
  paceDeclare();
  const int made = sJob.done + sJob.skipped + sJob.failed;
  static int sNotedAt = 0;
  if (sJob.phase != kRun || made < 32 || made - sNotedAt < 64 || sJob.total <= 0) {
    return;
  }
  sNotedAt = made;
  const uint64_t spent = nowMs() - sJob.startMs;
  *sPaceMs = static_cast<int>(std::min<uint64_t>(600000, spent / static_cast<uint64_t>(made)));
  *sPaceTotal = sJob.total;
  portSettingsSave();
}

} // namespace

extern "C" int portHdPrepareState(int* made, int* total, int* minutesLeft) {
  const int choice = sChoice != nullptr ? *sChoice : 0;
  if (made != nullptr) {
    *made = 0;
  }
  if (total != nullptr) {
    *total = 0;
  }
  if (minutesLeft != nullptr) {
    *minutesLeft = -1;
  }
  if (choice <= 0 || !portLabOn(kLab)) {
    return PORT_HD_PREP_OFF;
  }
  if (sJob.phase == kCollect || sJob.phase == kRun) {
    paceNote();
    if (made != nullptr) {
      *made = sJob.phase == kRun ? sJob.done + sJob.skipped + sJob.failed : 0;
    }
    if (total != nullptr) {
      *total = sJob.phase == kRun ? sJob.total : 0;
    }
    if (minutesLeft != nullptr && sJob.phase == kRun) {
      *minutesLeft = remainingMinutes();
    }
    return PORT_HD_PREP_RUNNING;
  }
  const std::string dir = setDir(choice);
  if (folderHasFiles(dir)) {
    if (made != nullptr) {
      // (the manifest read again at most every 2 s: a page asks every frame)
      static int sMade = 0, sMadeChoice = -1;
      static uint64_t sMadeAt = 0;
      if (sMadeChoice != choice || nowMs() - sMadeAt > 2000) {
        sMade = countDone(dir);
        sMadeChoice = choice;
        sMadeAt = nowMs();
      }
      *made = sMade;
    }
    return PORT_HD_PREP_READY;
  }
  return PORT_HD_PREP_NOT_MADE;
}

extern "C" int portHdPrepareEstimate(void) {
  paceDeclare();
  const int choice = sChoice != nullptr ? *sChoice : 0;
  if (*sPaceMs > 0 && *sPaceTotal > 0) {
    return std::max(1, static_cast<int>(static_cast<double>(*sPaceMs) * *sPaceTotal / 60000.0 + 0.5));
  }
  // (no run yet on this device: a first guess; the network's sets take much longer than the smooth scaler's, and
  // a phone longer than a desktop)
  const int guess = neuralOf(choice) ? 40 : 10;
  return kPhone ? guess * 2 : guess;
}

extern "C" void portHdPrepareStart(void) {
  if (portLabOn(kLab)) {
    startJob(!gPortLauncherShown); // (in the game: its own disc, each texture shown as it is made)
  }
}
