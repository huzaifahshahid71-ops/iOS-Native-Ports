// gpu_driver_test's C++ half: Get drivers...'s release lists (port/include/port/gpu_driver_feed.h) read from saved
// copies of the projects' GitHub release lists (tests/port/gpu_driver_fixture/, as GitHub's releases API sent them,
// trimmed to the fields read) and from lists made up here. No network.
#include "port/gpu_driver.h"
#include "port/gpu_driver_feed.h"

#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace {

int sFailures;

#define FCHECK(cond)                                                                                                   \
  do {                                                                                                                 \
    if (!(cond)) {                                                                                                     \
      std::printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);                                                     \
      sFailures++;                                                                                                     \
    }                                                                                                                  \
  } while (0)

std::string readText(const std::string& path) {
  std::ifstream f(path, std::ios::binary);
  std::stringstream s;
  s << f.rdbuf();
  return s.str();
}

using port_gpu_feed::Offer;

void testFixtures(const std::string& dir) {
  std::vector<Offer> offers;
  std::string why;
  const std::string k11 = readText(dir + "/releases_K11MCH1_AdrenoToolsDrivers.json");
  const std::string purple = readText(dir + "/releases_MrPurple666_purple-turnip.json");
  FCHECK(!k11.empty() && !purple.empty());
  FCHECK(port_gpu_feed::parseReleases("K11MCH1/AdrenoToolsDrivers", k11, false, offers, why));
  // two Qualcomm releases (left out) and two Turnip ones with 4 and 3 files
  FCHECK(offers.size() == 7);
  if (!offers.empty()) {
    FCHECK(offers[0].asset == "turnip_a8xx.zip");
    FCHECK(offers[0].release == "v26.0.0 - Revision 8 + super beta 8xx support");
    FCHECK(offers[0].date == "2026-01-08" && offers[0].stamp == "2026-01-08T01:03:08Z");
    FCHECK(offers[0].size == 2477437 && offers[0].repo == "K11MCH1/AdrenoToolsDrivers");
    FCHECK(offers[0].url ==
           "https://github.com/K11MCH1/AdrenoToolsDrivers/releases/download/v26.0.0-rc08/turnip_a8xx.zip");
  }
  for (const Offer& o : offers) {
    FCHECK(o.asset.find("Qualcomm") == std::string::npos);
  }
  FCHECK(port_gpu_feed::parseReleases("MrPurple666/purple-turnip", purple, false, offers, why));
  FCHECK(offers.size() == 11);
  port_gpu_feed::sortNewest(offers);
  if (offers.size() == 11) {
    FCHECK(offers[0].repo == "MrPurple666/purple-turnip" && offers[0].date == "2026-08-17");
    FCHECK(offers[10].release == "v26.0.0 - Revision 7");
    for (size_t i = 1; i < offers.size(); i++) {
      FCHECK(offers[i - 1].stamp >= offers[i].stamp);
    }
  }
  // a project's list read as another's: its files aren't that project's, so none is offered
  std::vector<Offer> crossed;
  FCHECK(port_gpu_feed::parseReleases("MrPurple666/purple-turnip", k11, false, crossed, why) && crossed.empty());
}

void testMadeUp() {
  std::vector<Offer> offers;
  std::string why;
  const std::string repo = "K11MCH1/AdrenoToolsDrivers";
  // not a listed project, not JSON, not a list
  FCHECK(!port_gpu_feed::parseReleases("evil/repo", "[]", false, offers, why) && !why.empty());
  FCHECK(!port_gpu_feed::parseReleases(repo, "<html>rate limited</html>", false, offers, why));
  FCHECK(!port_gpu_feed::parseReleases(repo, R"({"message":"API rate limit exceeded"})", false, offers, why));
  FCHECK(port_gpu_feed::parseReleases(repo, "[]", false, offers, why) && offers.empty());
  // a draft left out; no name: the tag; no published date: the created one; odd entries skipped
  const std::string list = R"([
    {"name": "Draft", "draft": true, "published_at": "2026-02-01T00:00:00Z", "assets": [
      {"name": "Turnip_draft.zip", "size": 10,
       "browser_download_url": "https://github.com/K11MCH1/AdrenoToolsDrivers/releases/download/d/Turnip_draft.zip"}]},
    {"name": "", "tag_name": "v1", "created_at": "2026-01-02T00:00:00Z", "assets": [
      {"name": "Turnip_v1.zip", "size": 20,
       "browser_download_url": "https://github.com/K11MCH1/AdrenoToolsDrivers/releases/download/v1/Turnip_v1.zip"},
      {"name": "Turnip_v1.zip", "size": 20,
       "browser_download_url": "https://github.com/K11MCH1/AdrenoToolsDrivers/releases/download/v1/../x.zip"},
      {"name": "Turnip_big.zip", "size": 99999999999,
       "browser_download_url": "https://github.com/K11MCH1/AdrenoToolsDrivers/releases/download/v1/Turnip_big.zip"},
      {"name": "Turnip_nosize.zip",
       "browser_download_url": "https://github.com/K11MCH1/AdrenoToolsDrivers/releases/download/v1/Turnip_nosize.zip"},
      "junk", 3]},
    "junk", {"name": "no assets"}, {"name": "bad assets", "assets": {}},
    {"name": "Local", "published_at": "2026-03-01T00:00:00Z", "assets": [
      {"name": "turnip_test.zip", "size": 30, "browser_download_url": "http://127.0.0.1:8123/turnip_test.zip"},
      {"name": "turnip_test2.zip", "size": 30, "browser_download_url": "http://192.168.1.2:8123/turnip_test2.zip"},
      {"name": "notadriver.zip", "size": 30, "browser_download_url": "file:/tmp/notadriver.zip"}]}
  ])";
  FCHECK(port_gpu_feed::parseReleases(repo, list, false, offers, why));
  FCHECK(offers.size() == 1);
  if (offers.size() == 1) {
    FCHECK(offers[0].asset == "Turnip_v1.zip" && offers[0].release == "v1" && offers[0].date == "2026-01-02");
  }
  // a test's lists (local): files on this computer offered too, still a .zip with "turnip" in its name
  offers.clear();
  FCHECK(port_gpu_feed::parseReleases(repo, list, true, offers, why));
  FCHECK(offers.size() == 2);
  if (offers.size() == 2) {
    FCHECK(offers[1].url == "http://127.0.0.1:8123/turnip_test.zip");
  }
  // at most kMaxOffers kept, the newest
  std::vector<Offer> many(port_gpu_feed::kMaxOffers + 5);
  for (size_t i = 0; i < many.size(); i++) {
    char stamp[32];
    std::snprintf(stamp, sizeof(stamp), "2026-01-%02dT00:00:00Z", int(i % 28) + 1);
    many[i].stamp = stamp;
  }
  port_gpu_feed::sortNewest(many);
  FCHECK(many.size() == port_gpu_feed::kMaxOffers && many[0].stamp == "2026-01-28T00:00:00Z");
  // names cut to one printable line
  offers.clear();
  FCHECK(port_gpu_feed::parseReleases(
      repo,
      R"([{"name": "a\nb\tc", "published_at": "x", "assets": [{"name": "Turnip.zip", "size": 1,
          "browser_download_url": "https://github.com/K11MCH1/AdrenoToolsDrivers/releases/download/v/Turnip.zip"}]}])",
      false, offers, why));
  FCHECK(offers.size() == 1 && offers[0].release == "a b c" && offers[0].date.empty());
}

void testFailures() {
  using port_gpu_feed::Failure;
  using port_gpu_feed::classify;
  // as port/settings/http.cpp and Android's TtydActivity.httpGet word them
  FCHECK(classify("the server answered 403") == Failure::RateLimited);
  FCHECK(classify("the server answered 429") == Failure::RateLimited);
  FCHECK(classify("the server answered 404") == Failure::Server);
  FCHECK(classify("the server answered 500") == Failure::Server);
  FCHECK(classify("the server answered with an error (not found?)") == Failure::Server);
  FCHECK(classify("the transfer broke off (network error 12030)") == Failure::Server);
  FCHECK(classify("redirected away from https://") == Failure::Server);
  FCHECK(classify("larger than expected") == Failure::TooBig);
  FCHECK(classify("can't connect (network error 12007)") == Failure::Offline);
  FCHECK(classify("can't connect to the server") == Failure::Offline);
  FCHECK(classify("Unable to resolve host \"api.github.com\": No address associated with hostname") ==
         Failure::Offline);
  FCHECK(classify("timeout") == Failure::Offline);
  FCHECK(port_gpu_feed::sizeText(3478359) == "3.3 MB" && port_gpu_feed::sizeText(1) == "0.1 MB");
  FCHECK(port_gpu_feed::releasesUrl("K11MCH1/AdrenoToolsDrivers").rfind(
             "https://api.github.com/repos/K11MCH1/AdrenoToolsDrivers/releases", 0) == 0);
}

} // namespace

extern "C" int gpuDriverFeedTest(const char* fixtures) {
  testFixtures(fixtures);
  testMadeUp();
  testFailures();
  return sFailures;
}
