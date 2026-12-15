// Merluvlee's readings in an Archipelago file (port/include/port/side_jobs.h): she asks the server, as the
// Start menu's Archipelago page's "Ask for a hint" does (its !hint, the slot's hint points), and reads out the
// server's answer: the newest hint about the item since she asked.
#include "port/side_jobs.h"
#include "../../archipelago/ap_client.h"
#include "../../archipelago/ap_native_session.h"

#include <cstdio>
#include <string>
#include <vector>

namespace {

std::string sAsked;   // the item asked for (the apworld's English name)
size_t sHintsBefore;  // the hints the session had then
std::string sAnswer;

port_ap::Client* client() {
  port_ap::Client* c = port_ap_native::sessionClient();
  return c != nullptr && c->status() == port_ap::Status::Connected ? c : nullptr;
}

} // namespace

extern "C" int portApReadingConnected(void) { return client() != nullptr; }

extern "C" int portApReadingAsk(const char* item) {
  port_ap::Client* c = client();
  if (c == nullptr || item == nullptr || item[0] == '\0') {
    return 0;
  }
  sAsked = item;
  sAnswer.clear();
  sHintsBefore = port_ap_native::sessionHints().size();
  c->say("!hint " + sAsked);
  std::printf("[merluvlee] asked the server: !hint %s\n", item);
  std::fflush(stdout);
  return 1;
}

extern "C" const char* portApReadingAnswer(const char* item) {
  if (item == nullptr || sAsked != item) {
    return nullptr;
  }
  const std::vector<port_ap_native::HintLine> hints = port_ap_native::sessionHints();
  // (a hint the session already had comes again with the same text: the newest one naming the item, else none)
  for (size_t i = hints.size(); i-- > 0;) {
    if (hints[i].text.find(sAsked) != std::string::npos && (i >= sHintsBefore || hints.size() == sHintsBefore)) {
      sAnswer = hints[i].text;
      return sAnswer.c_str();
    }
  }
  return nullptr;
}
