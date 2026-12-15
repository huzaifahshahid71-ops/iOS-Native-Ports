// Get drivers...'s release lists (port/include/port/gpu_driver_feed.h): GitHub's JSON read into the files that may
// be offered. Plain C++, built everywhere (only Android on arm64 shows the list), tested by
// tests/port/gpu_driver_test.c.
#include "port/gpu_driver_feed.h"

#include "port/gpu_driver.h"
#include "port/json.h"

#include <algorithm>
#include <cctype>
#include <cstdio>

namespace port_gpu_feed {

std::string releasesUrl(const std::string& repo) {
  return "https://api.github.com/repos/" + repo + "/releases?per_page=12";
}

namespace {

bool localUrl(const std::string& url) {
  return url.rfind("file:", 0) == 0 || url.rfind("http://127.0.0.1:", 0) == 0 ||
         url.rfind("http://127.0.0.1/", 0) == 0 || url.rfind("http://localhost:", 0) == 0 ||
         url.rfind("http://localhost/", 0) == 0;
}

// a test's file: the name rules of a real one (portGpuDriverOfferOk on a made-up GitHub address)
bool localOk(const std::string& repo, const std::string& asset, const std::string& url, uint64_t size) {
  const std::string stand = "https://github.com/" + repo + "/releases/download/test/x.zip";
  return localUrl(url) && portGpuDriverOfferOk(repo.c_str(), asset.c_str(), stand.c_str(), size) != 0;
}

uint64_t number(const port_json::Json* v) {
  return v != nullptr && v->type == port_json::Json::Number && v->n > 0 && v->n < 1e15 ? uint64_t(v->n) : 0;
}

// printable, one line, at most max bytes (cut at a whole UTF-8 character)
std::string plain(std::string text, size_t max) {
  for (char& c : text) {
    if (static_cast<unsigned char>(c) < 0x20 || c == 0x7f) {
      c = ' ';
    }
  }
  if (text.size() > max) {
    size_t cut = max;
    while (cut > 0 && (static_cast<unsigned char>(text[cut]) & 0xC0) == 0x80) {
      cut--;
    }
    text.resize(cut);
  }
  while (!text.empty() && text.back() == ' ') {
    text.pop_back();
  }
  return text;
}

} // namespace

bool parseReleases(const std::string& repo, const std::string& body, bool local, std::vector<Offer>& out,
                   std::string& why) {
  if (!portGpuDriverRepoAllowed(repo.c_str())) {
    why = "not a listed project";
    return false;
  }
  port_json::Json list;
  if (!port_json::parseJson(std::vector<uint8_t>(body.begin(), body.end()), list, why)) {
    return false;
  }
  if (list.type != port_json::Json::Array) {
    why = "not a list of releases";
    return false;
  }
  for (const port_json::Json& r : list.items) {
    if (r.type != port_json::Json::Object) {
      continue;
    }
    if (const port_json::Json* draft = r.get("draft"); draft != nullptr && draft->type == port_json::Json::Bool &&
                                                       draft->b) {
      continue;
    }
    std::string release = plain(r.str("name"), 80);
    if (release.empty()) {
      release = plain(r.str("tag_name"), 80);
    }
    std::string stamp = r.str("published_at");
    if (stamp.empty()) {
      stamp = r.str("created_at");
    }
    stamp = plain(stamp, 32);
    const std::string date = stamp.size() >= 10 && stamp[4] == '-' && stamp[7] == '-' ? stamp.substr(0, 10) : "";
    const port_json::Json* assets = r.get("assets");
    if (assets == nullptr || assets->type != port_json::Json::Array) {
      continue;
    }
    for (const port_json::Json& a : assets->items) {
      if (a.type != port_json::Json::Object) {
        continue;
      }
      Offer o;
      o.repo = repo;
      o.release = release;
      o.date = date;
      o.stamp = stamp;
      o.asset = a.str("name");
      o.url = a.str("browser_download_url");
      o.size = number(a.get("size"));
      if (portGpuDriverOfferOk(repo.c_str(), o.asset.c_str(), o.url.c_str(), o.size) ||
          (local && localOk(repo, o.asset, o.url, o.size))) {
        out.push_back(std::move(o));
      }
    }
  }
  return true;
}

void sortNewest(std::vector<Offer>& offers) {
  std::stable_sort(offers.begin(), offers.end(), [](const Offer& a, const Offer& b) { return a.stamp > b.stamp; });
  if (offers.size() > kMaxOffers) {
    offers.resize(kMaxOffers);
  }
}

Failure classify(const std::string& why) {
  if (why.find("answered 403") != std::string::npos || why.find("answered 429") != std::string::npos) {
    return Failure::RateLimited;
  }
  if (why.find("larger than expected") != std::string::npos || why.find("too big") != std::string::npos) {
    return Failure::TooBig;
  }
  if (why.find("answered") != std::string::npos || why.find("broke off") != std::string::npos ||
      why.find("not an HTTP answer") != std::string::npos || why.find("redirected") != std::string::npos) {
    return Failure::Server;
  }
  return Failure::Offline;
}

std::string sizeText(uint64_t bytes) {
  char text[32];
  std::snprintf(text, sizeof(text), "%.1f MB", std::max(0.1, double(bytes) / (1024.0 * 1024.0)));
  return text;
}

} // namespace port_gpu_feed
