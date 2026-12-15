// A film of ours in place of one of the game's (film_video.hpp).
//
// The film is decoded on the host, not by the console: see the header for why it cannot be the
// other way round. What is decoded is handed to the present pass, which draws it over the game's
// picture, so nothing here touches the graphics memory the game is using.

#include "ps2/film_video.hpp"

#include "ipu/ipu.hpp"
#include "iop/cdvdfsv.hpp"
#include "ps2/os.hpp"
#include "ps2/system.hpp"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <utility>
#include <vector>

#define PL_MPEG_IMPLEMENTATION
#include "pl_mpeg.h"

namespace ps2::video {
namespace {

// The video decoder counts every IDEC/BDEC/VDEC/FDEC/CSC it is given (ipu::decode_commands). A film
// keeps it busy every refresh; a game drawing still pictures does not. So a run of quiet refreshes
// means the game's film has stopped. Longer than the gap between two pictures of a 24 a second film,
// and the same reason pace.hpp's kFilmRefreshes exists.
constexpr std::uint64_t kQuietRefreshes = 20;

// The guest's picture rate, which the pace runs at (pace.hpp: 60 refreshes a second).
constexpr double kRefreshesPerSecond = 60.0;

std::string g_path;              // PS2_FILM_VIDEO, "" when off
bool g_capturing = false;        // capture=<dir>: write each film the game plays to its own file
plm_t *g_plm = nullptr;          // our film while it plays
double g_start = 0.0;            // the guest frame our film's first picture lands on
bool g_playing = false;
std::uint64_t g_last_busy = 0;   // the last guest frame the video decoder was busy on
std::uint64_t g_last_total = 0;  // the decoder's count at the last frame, to see it move
std::uint64_t g_took = 0;        // pictures taken out of our film so far

// Watching the game's own films: when one began, and whether its end has been reported. Its length is
// reported whichever film it was, because the lengths are what tell a game's films apart.
std::uint64_t g_film_start = 0;
bool g_film_ended = true;

// Which film is which. The game streams films from the disc, and where a stream starts is the film's
// own sector: exact and unchanging, unlike a hash of bytes that shift with where playback began.
// PS2_FILM_MATCH (or match= in film.ini) names the sector this file replaces; every other film is
// left entirely alone, so a title film and a cutscene can never get each other's pictures.
std::uint32_t g_wanted = 0;
bool g_have_wanted = false;
std::uint64_t g_last_starts = 0;   // the stream's start count at the last frame
std::uint64_t g_last_reads = 0;    // the read count at the last frame
std::uint32_t g_film_sector = 0;   // the sector the film being played started at
std::vector<std::pair<std::uint32_t, bool>> g_known;  // sector -> whether it was ours

// The picture handed to the present pass, and the stamp the caller keeps. Filled on the guest
// thread, read on the presenting one: both go through g_lock.
std::mutex g_lock;
std::vector<std::uint32_t> g_rgba;
std::uint32_t g_w = 0, g_h = 0;
std::uint64_t g_stamp = 0;

void stop(const char *why) {
    if (g_plm) plm_destroy(g_plm);
    g_plm = nullptr;
    g_playing = false;
    std::lock_guard<std::mutex> held(g_lock);
    g_rgba.clear();
    g_w = g_h = 0;
    ++g_stamp;
    std::fprintf(stderr, "[film] stopped: %s\n", why);
}

void begin(std::uint64_t frame) {
    g_plm = plm_create_with_filename(g_path.c_str());
    if (!g_plm) {
        std::fprintf(stderr, "[film] cannot open %s\n", g_path.c_str());
        g_playing = false;
        return;
    }
    plm_set_audio_enabled(g_plm, 0);  // the game's own player still runs its sound
    plm_set_video_enabled(g_plm, 1);
    if (!plm_has_headers(g_plm)) {
        stop("not an MPEG video");
        return;
    }
    const int w = plm_get_width(g_plm), h = plm_get_height(g_plm);
    if (w <= 0 || h <= 0) {
        stop("the film has no size");
        return;
    }
    g_start = static_cast<double>(frame);
    g_took = 0;
    g_playing = true;
    std::fprintf(stderr, "[film] %s playing: %d x %d, %.2f fps, %.2f s\n", g_path.c_str(), w, h,
                 plm_get_framerate(g_plm), plm_get_duration(g_plm));
}

// Decodes our film up to `t` seconds and keeps the last picture, which is the one to draw.
void advance_to(double t) {
    const double fps = std::max(0.001, plm_get_framerate(g_plm));
    plm_frame_t *shown = nullptr;
    // Count the pictures ourselves instead of asking the decoder for its clock: the count is what
    // decides whether the next picture is due, so no picture is taken early or left behind.
    while ((static_cast<double>(g_took) / fps) <= t) {
        plm_frame_t *f = plm_decode_video(g_plm);
        if (!f) break;  // the film ended, or the data ran out
        shown = f;
        ++g_took;
    }
    if (!shown) return;

    const std::uint32_t w = static_cast<std::uint32_t>(plm_get_width(g_plm));
    const std::uint32_t h = static_cast<std::uint32_t>(plm_get_height(g_plm));
    if (!w || !h) return;
    const std::size_t n = static_cast<std::size_t>(w) * h;

    // plm_frame_to_rgb writes red, green, blue in that order, three bytes a pixel.
    static std::vector<std::uint8_t> rgb;
    rgb.resize(n * 3);
    plm_frame_to_rgb(shown, rgb.data(), static_cast<int>(w) * 3);

    std::lock_guard<std::mutex> held(g_lock);
    g_rgba.resize(n);
    for (std::size_t i = 0; i < n; ++i) {
        const std::uint8_t *p = rgb.data() + i * 3;
        // straight alpha, red in the low byte: what the overlay's shader unpacks
        g_rgba[i] = 0xFF000000u | (static_cast<std::uint32_t>(p[2]) << 16) |
                    (static_cast<std::uint32_t>(p[1]) << 8) | static_cast<std::uint32_t>(p[0]);
    }
    g_w = w;
    g_h = h;
    ++g_stamp;
}

}  // namespace

void init() {
    // PS2_FILM_VIDEO=file, or a film.ini in the game's folder: the launcher sets no environment for
    // this, so reading the file is what lets a run started from the launcher take part.
    std::string asked = os::env("PS2_FILM_VIDEO");
    std::string match = os::env("PS2_FILM_MATCH");
    std::string capture = os::env("PS2_DUMP_IPU_FILMS");
    if (asked.empty() || asked == "0") {
        const std::string ini = g_options.game_dir + "/film.ini";
        if (std::FILE *f = os::open(ini.c_str(), "rb")) {
            char line[512];
            while (std::fgets(line, sizeof line, f)) {
                std::string text(line);
                const std::size_t eq = text.find('=');
                if (eq == std::string::npos) continue;
                std::string key = text.substr(0, eq), value = text.substr(eq + 1);
                while (!key.empty() && (key.back() == ' ' || key.back() == '\t')) key.pop_back();
                while (!value.empty() && (value.back() == '\r' || value.back() == '\n' || value.back() == ' '))
                    value.pop_back();
                const std::size_t at = key.find_first_not_of(" \t");
                if (at) key.erase(0, at);
                if (key == "video") asked = value;
                else if (key == "match") match = value;
                else if (key == "capture") capture = value;
            }
            std::fclose(f);
            std::fprintf(stderr, "[film] read %s\n", ini.c_str());
        }
    }
    // capture=<dir> writes each film the game plays to its own file, so every film can be upscaled
    // from its own footage. It may be set with no video at all, which makes a naming run possible.
    if (!capture.empty() && capture != "0") {
        os::set_env("PS2_DUMP_IPU_FILMS", capture);
        g_capturing = true;
        std::fprintf(stderr, "[film] capturing each film to %s\n", capture.c_str());
    }
    if (asked.empty() || asked == "0") return;
    g_path = asked;
    g_last_total = ipu::decode_commands();
    // match=<fingerprint in hex> names the game's film this one replaces. Without it nothing is
    // replaced, so a wrong guess cannot paint one film over another.
    if (!match.empty() && match != "0") {
        g_wanted = static_cast<std::uint32_t>(std::strtoul(match.c_str(), nullptr, 10));
        g_have_wanted = true;
        std::fprintf(stderr, "[film] replacing the film at disc sector %u\n", g_wanted);
    } else {
        std::fprintf(stderr, "[film] no match set: naming the game's films, replacing none\n");
    }
    std::fprintf(stderr, "[film] ready: %s\n", g_path.c_str());
}

bool enabled() { return !g_path.empty() || g_capturing; }

void frame(std::uint64_t frame) {
    if (g_path.empty() && !g_capturing) return;

    static bool said = false;
    if (!said) {
        said = true;
        std::fprintf(stderr, "[film] watching the video decoder from frame %llu (count %llu)\n",
                     static_cast<unsigned long long>(frame),
                     static_cast<unsigned long long>(ipu::decode_commands()));
    }

    const std::uint64_t total = ipu::decode_commands();
    const bool busy = total != g_last_total;
    g_last_total = total;

    // A film starts when the decoder goes from quiet to busy.
    const bool started = busy && frame > g_last_busy + kQuietRefreshes;
    if (busy) g_last_busy = frame;

    // Where the film's stream is reading from: the game starts each film at its own sector.
    std::uint32_t sector = 0;
    bool streaming = false;
    iop::cdvdfsv::stream_position(sector, streaming);
    std::uint64_t starts = iop::cdvdfsv::stream_starts();
    std::uint32_t read_sector = 0;
    std::uint64_t reads = 0;
    iop::cdvdfsv::last_read(read_sector, reads);
    if (starts != g_last_starts || reads != g_last_reads) {
        if (sector) g_film_sector = sector;
        else if (read_sector) g_film_sector = read_sector;
    }
    g_last_starts = starts;
    g_last_reads = reads;

    // A film that has gone quiet has ended: report it by sector and length, whichever film it was.
    if (!busy && !g_film_ended && frame > g_last_busy + kQuietRefreshes) {
        g_film_ended = true;
        std::fprintf(stderr, "[film] a film ran %.2f s (disc sector %u)%s\n",
                     static_cast<double>(frame - g_film_start) / kRefreshesPerSecond, g_film_sector,
                     g_playing ? " (ours was over it)" : "");
        ipu::film_end();
        if (g_playing) stop("the game's film stopped");
    }

    if (started) {
        ipu::film_begin();
        g_film_start = frame;
        g_film_ended = false;
        g_last_busy = frame;  // the quiet test above counts from here
        if (g_playing) stop("the next film began");
    }

    if (!g_playing && busy) {
        if (!g_film_sector) return;
        for (const auto &known : g_known) {
            if (known.first == g_film_sector) {
                if (known.second) begin(frame);
                return;
            }
        }
        const bool ours = g_have_wanted && g_film_sector == g_wanted;
        g_known.emplace_back(g_film_sector, ours);
        std::fprintf(stderr, "[film] a film began at disc sector %u: %s\n", g_film_sector,
                     ours ? "this is the one replaced" : "not the one replaced, left alone");
        if (ours) begin(frame);
        return;
    }

    if (!g_playing) return;

    // How far into its own film the game is, from how many refreshes have gone by since ours began.
    advance_to((static_cast<double>(frame) - g_start) / kRefreshesPerSecond);
    // Ending is not a reason to start over: the game may go on showing its own film, which ours is
    // only covering while it lasts. A replay is answered by the fingerprint, above.
    if (plm_has_ended(g_plm)) stop("our film ended, so the game's own is shown again");
}

bool take_frame(std::vector<std::uint32_t> &out, std::uint32_t &width, std::uint32_t &height,
                std::uint64_t &seen) {
    std::lock_guard<std::mutex> held(g_lock);
    if (g_rgba.empty() || g_stamp == seen) return false;
    seen = g_stamp;
    out = g_rgba;
    width = g_w;
    height = g_h;
    return true;
}

}  // namespace ps2::video
