// Letters from friends (port/include/port/letters.h): the relay's web side for them, a POST on a thread of its
// own so the game never waits on the network. Everything else (the box, the letters, the rooms' addresses) is
// port/src/common/letters_pc.c's.
#include "port/detach.h"
#include "port/http.h"
#include "port/letters.h"
#include "../relay_util.h"

#include <cstdio>
#include <string>
#include <vector>

namespace {

void post(std::string url, std::string body, int request) {
  std::vector<uint8_t> out;
  std::string error;
  int status = 0;
  if (!port_http::post(url, body, "text/plain", out, status, 8192, error)) {
    std::printf("[letters] the relay: %s\n", error.c_str());
    std::fflush(stdout);
    portLettersAnswer(request, 0, "");
    return;
  }
  const std::string text(out.begin(), out.end());
  portLettersAnswer(request, status, text.c_str());
}

void ask(const char* path, const char* body, int request) {
  const std::string relay = portrelay::relayBase();
  if (relay.empty()) {
    portLettersAnswer(request, 404, "");
    return;
  }
  portDetach(post, relay + path, std::string(body), request);
}

struct Register {
  Register() { portLettersSetPost(ask); }
} sRegister;

} // namespace
