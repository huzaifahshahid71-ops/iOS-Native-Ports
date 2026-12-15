// Get drivers... (port/include/port/gpu_driver.h): the release lists of the GPU driver projects on GitHub
// (portGpuDriverRepo) read into the files that may be offered, newest first. Plain C++ (no SDL, no network):
// port/settings/features/gpu_driver_feed.cpp, tested by tests/port/gpu_driver_test.c.
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace port_gpu_feed {

// One release file the player may tap to download
struct Offer {
  std::string repo;    // "K11MCH1/AdrenoToolsDrivers"
  std::string release; // the release's name, else its tag ("v26.0.0 - Revision 8")
  std::string date;    // when it was published, "2026-01-08" ("" not said)
  std::string stamp;   // the same in full, for the order ("2026-01-08T01:03:08Z")
  std::string asset;   // the file's name ("Turnip_v26.0.0_R8.zip")
  std::string url;     // its browser_download_url
  uint64_t size = 0;
};

// the most offers kept from all the projects together (the newest)
constexpr size_t kMaxOffers = 24;
// the most a project's release list may be
constexpr uint64_t kMaxList = 4u << 20;

// GitHub's releases API for repo (its newest releases)
std::string releasesUrl(const std::string& repo);

// A project's release list (GitHub's JSON array of releases) into out, added to what is there: each release file
// portGpuDriverOfferOk takes (or, with local, a test's file on this computer: "file:" or http://127.0.0.1/ and
// http://localhost/ addresses, still a .zip with "turnip" in its name). Drafts are left out. false and why when
// body isn't a release list.
bool parseReleases(const std::string& repo, const std::string& body, bool local, std::vector<Offer>& out,
                   std::string& why);

// Newest first (by when they were published), at most kMaxOffers
void sortNewest(std::vector<Offer>& offers);

// A failed fetch's reason (port/include/port/http.h's) as one of these
enum class Failure {
  Offline,     // no answer (no network, the name not found, a timeout)
  RateLimited, // GitHub answered 403 or 429: too many asks from this network for now
  TooBig,      // more than PORT_GPU_DRIVER_MAX_DOWNLOAD
  Server,      // another answer (404, 500...), or the transfer broke off
};
Failure classify(const std::string& why);

// 1.234 MB as "1.2 MB" (at least 0.1)
std::string sizeText(uint64_t bytes);

} // namespace port_gpu_feed
