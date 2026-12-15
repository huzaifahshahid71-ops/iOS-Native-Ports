// "Send to another device" (not original; docs/wifi-receive.md "Send to another device", ROADMAP 0.0.6, owner 2026-12-06):
// the data page's Send page. The camera (SDL3 camera API) reads the QR code another OpenD2K shows on its "Receive files
// over Wi-Fi" page, or the player types the address shown there; platform/wifi_send.hpp checks it is an OpenD2K receive
// address on the local network and sends this device's game data folder, cutscenes and saves to it.
//
// Steps: Scan (camera preview + address field) -> Confirm (where, what: three switches, sizes) -> Sending (progress,
// Cancel) -> Result (done / the error, the refused files). Phones and tablets open the camera with the page; desktops
// only on "Use camera" (the camera light should not come on just by opening a page).

#include "platform/data_dir.hpp"
#include "platform/menu.hpp"
#include "platform/platform_info.hpp"
#include "platform/pointer.hpp"
#include "platform/qr_scan.hpp"
#include "platform/safe_fs.hpp"
#include "platform/saves.hpp"
#include "platform/settings.hpp"
#include "platform/ui.hpp"
#include "platform/wifi_send.hpp"
#include "render/ui_text.hpp"

#include <SDL3/SDL.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>

namespace d2k::platform {

using render::tr;
using render::trf;

namespace {

const Colour kGood{150, 220, 120, 255};

std::string trs1(const char* english, const std::string& arg) {
    const std::string pat = tr(english);
    const auto at = pat.find("%s");
    return at == std::string::npos ? pat + " " + arg : pat.substr(0, at) + arg + pat.substr(at + 2);
}

std::string megabytes(std::uint64_t b) {
    char buf[32];
    if (b >= 1000ull * 1000 * 1000) std::snprintf(buf, sizeof buf, "%.1f GB", double(b) / 1e9);
    else std::snprintf(buf, sizeof buf, "%.0f MB", std::max(1.0, double(b) / 1e6));
    return buf;
}

}  // namespace

struct Menu::WifiSendState {
    enum Step { Scan, Confirm, Sending, Result };
    Step step = Scan;
    int preview = 0;  // screenshots: 1 scan, 2 confirm, 3 sending, 4 done, 5 error
    // Camera.
    bool cameraSystem = false;  // SDL_INIT_CAMERA is up
    SDL_Camera* camera = nullptr;
    bool front = false;
    float rotation = 0;
    SDL_Texture* tex = nullptr;
    int texW = 0, texH = 0;
    std::string cameraNote;  // English: why there is no preview
    QrScanner scanner;
    std::vector<std::uint8_t> gray;
    Uint64 frames = 0;
    std::string refused;  // the last code that was not an OpenD2K address
    // Address and plan.
    std::string address, addressError;
    wifi::ReceiveTarget target;
    wifi::SendPlan plan;
    bool sendData = true, sendMovies = true, sendSaves = true;
    wifi::Sender sender;
    wifi::SendProgress shown;  // Result: the final progress

    void closeCamera() {
        if (camera) SDL_CloseCamera(camera);
        camera = nullptr;
        if (tex) SDL_DestroyTexture(tex);
        tex = nullptr;
        texW = texH = 0;
    }
    ~WifiSendState() {
        closeCamera();
        if (cameraSystem) SDL_QuitSubSystem(SDL_INIT_CAMERA);
    }
};

void Menu::WifiSendDeleter::operator()(WifiSendState* p) const { delete p; }

bool Menu::wifiSendAvailable() const { return !kTVOS && !SDL_IsTV(); }

namespace {

// The camera format closest to 1280x720 (at least 640 wide): enough for a code across the room, cheap to convert.
bool pickCameraSpec(SDL_CameraID id, SDL_CameraSpec& out) {
    int n = 0;
    SDL_CameraSpec** specs = SDL_GetCameraSupportedFormats(id, &n);
    if (!specs) return false;
    long best = -1;
    for (int i = 0; i < n; ++i) {
        const SDL_CameraSpec* s = specs[i];
        if (s->width < 640) continue;
        const long d = std::labs(long(s->width) * s->height - 1280L * 720);
        if (best < 0 || d < best) {
            best = d;
            out = *s;
        }
    }
    SDL_free(specs);
    return best >= 0;
}

}  // namespace

void Menu::startWifiSend() {
    if (!wifiSend_) wifiSend_.reset(new WifiSendState);
    WifiSendState& st = *wifiSend_;
    if (st.step == WifiSendState::Sending) return;
    st.step = WifiSendState::Scan;
    st.addressError.clear();
    st.refused.clear();
    if constexpr (kTouchPlatform) {
        // Phones / tablets: the camera is the way in, opened with the page.
        if (!st.preview && !st.camera) {
            if (!st.cameraSystem) st.cameraSystem = SDL_InitSubSystem(SDL_INIT_CAMERA);
            int n = 0;
            SDL_CameraID* ids = st.cameraSystem ? SDL_GetCameras(&n) : nullptr;
            SDL_CameraID pick = 0;
            for (int i = 0; i < n; ++i)
                if (!pick || SDL_GetCameraPosition(ids[i]) == SDL_CAMERA_POSITION_BACK_FACING) pick = ids[i];
            if (ids) SDL_free(ids);
            if (!pick) {
                st.cameraNote = "No camera found";
            } else {
                SDL_CameraSpec spec{};
                st.camera = SDL_OpenCamera(pick, pickCameraSpec(pick, spec) ? &spec : nullptr);
                st.front = SDL_GetCameraPosition(pick) == SDL_CAMERA_POSITION_FRONT_FACING;
                if (!st.camera) {
                    SDL_Log("Send to another device: camera: %s", SDL_GetError());
                    st.cameraNote = "The camera could not be opened";
                } else {
                    SDL_Log("Send to another device: camera \"%s\"", SDL_GetCameraName(pick));
                    st.cameraNote.clear();
                }
            }
        }
    }
}

void Menu::stopWifiSend() {
    if (!wifiSend_) return;
    stopTextInput();
    wifiSend_.reset();  // cancels a send (joins), closes the camera
}

bool Menu::openWifiSendPreview(const std::string& name) {
    static const char* const kNames[] = {"wifi-send", "wifi-send-confirm", "wifi-send-sending", "wifi-send-done", "wifi-send-error"};
    for (int i = 0; i < 5; ++i)
        if (name == kNames[i]) {
            wifiSend_.reset(new WifiSendState);
            wifiSend_->preview = i + 1;
            open(MenuPage::WifiSend);
            WifiSendState& st = *wifiSend_;
            st.cameraNote = kTouchPlatform ? "No camera found" : "";
            if (i >= 1) {
                std::string why;
                wifi::parseReceiveUrl("http://192.168.1.23:8080/t/k7m2p9qx4d/", st.target, why);
                st.plan.dataFiles = 8655, st.plan.dataBytes = 436ull * 1000 * 1000;
                st.plan.movies = 43, st.plan.movieBytes = 612ull * 1000 * 1000;
                st.plan.saves = 3, st.plan.saveBytes = 3ull * 180 * 1000;
                st.step = i == 1 ? WifiSendState::Confirm : i == 2 ? WifiSendState::Sending : WifiSendState::Result;
            }
            if (i == 3) {
                st.shown.state = wifi::SendProgress::Done;
                st.shown.sent = 8700;
                st.shown.dataInstalled = true;
                st.shown.problems = {"SAVE7.SAV: All save slots are in use: delete a saved game first"};
            } else if (i == 4) {
                st.shown.state = wifi::SendProgress::Failed;
                st.shown.message = "This code has expired: open the Wi-Fi page on the other device again";
            }
            return true;
        }
    return false;
}

MenuResult Menu::pageWifiSend() {
    MenuResult res;
    if (!wifiSend_) startWifiSend();
    WifiSendState& st = *wifiSend_;
    int w = 0, h = 0;
    d2k::platform::currentRenderOutputSize(r_, &w, &h);
    backdrop(render::Texture{}, 0);
    float s = std::max(1.0f, std::floor(std::min(w / 640.0f, h / 400.0f)));
    if (phoneUi()) s = std::max(s, std::round(13 * dp() / 12.5f * 2) / 2);
    ui_.textScale = s;
    const bool phone = phoneUi();
    const float cx = w / 2.0f;
    float bw = 220 * s, bh = 18 * s + 8;
    if (phone) {
        bh = std::max(bh, std::round(48 * dp()));
        bw = std::min(float(w) * 0.6f, std::max(bw, std::round(320 * dp())));
    }
    const float bottom = h - bh - 18 * s;
    const float lineGap = 6 * s;
    const float colW = std::min(w - 48.f * s, 560.f * s), colX = std::round(cx - colW / 2);

    float y = std::round(h * 0.05f);
    const float titleS = phone ? 2.0f * s : 3 * s;
    ui_.text(tr("Send to another device"), cx, y, theme::kTitle, titleS, Align::Centre);
    y += ui_.textHeight(titleS) + (phone ? 10 : 14) * s;
    auto para = [&](const std::string& text, Colour c, float scale) {
        y += ui_.wrapped(text, {colX, y, colW, std::max(0.f, bottom - y)}, c, scale) + lineGap;
    };
    auto goConfirm = [&](const wifi::ReceiveTarget& t) {
        st.target = t;
        st.closeCamera();
        stopTextInput();
        std::vector<std::string> saves;
        for (const SaveSlot& slot : listSaveSlots(false))
            if (slot.used && slot.index < kSaveSlots) saves.push_back(slotPath(slot.index));
        std::vector<std::string> movieDirs{appMoviesDir(gameDataRoot)};
        for (const std::string& d : documentsMovieDirs()) movieDirs.push_back(d);
        st.plan = wifi::planSend(dataDir_, movieDirs, saves);
        st.sendData = st.plan.dataFiles > 0;
        st.sendMovies = st.plan.movies > 0;
        st.sendSaves = st.plan.saves > 0;
        SDL_Log("Send to another device: %s, %d data files (%d skipped), %d cutscenes, %d saves", t.display().c_str(), st.plan.dataFiles,
                st.plan.skipped, st.plan.movies, st.plan.saves);
        st.step = WifiSendState::Confirm;
    };

    // ---------------------------------------------------------------- Scan
    if (st.step == WifiSendState::Scan) {
        // The camera's frames: the preview texture, and every other frame a look for a code.
        if (st.camera) {
            const SDL_CameraPermissionState perm = SDL_GetCameraPermissionState(st.camera);
            if (perm == SDL_CAMERA_PERMISSION_STATE_DENIED) {
                st.closeCamera();
                st.cameraNote = "Camera access was denied. Allow it in the system settings, or type the address.";
            } else if (perm == SDL_CAMERA_PERMISSION_STATE_APPROVED) {
                Uint64 ts = 0;
                if (SDL_Surface* frame = SDL_AcquireCameraFrame(st.camera, &ts)) {
                    st.rotation = SDL_GetFloatProperty(SDL_GetSurfaceProperties(frame), SDL_PROP_SURFACE_ROTATION_FLOAT, 0.f);
                    SDL_Surface* rgba = SDL_ConvertSurface(frame, SDL_PIXELFORMAT_RGBA32);
                    SDL_ReleaseCameraFrame(st.camera, frame);
                    if (rgba) {
                        if (!st.tex || st.texW != rgba->w || st.texH != rgba->h) {
                            if (st.tex) SDL_DestroyTexture(st.tex);
                            st.tex = SDL_CreateTexture(r_, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STREAMING, rgba->w, rgba->h);
                            st.texW = rgba->w;
                            st.texH = rgba->h;
                        }
                        if (st.tex) SDL_UpdateTexture(st.tex, nullptr, rgba->pixels, rgba->pitch);
                        if ((st.frames++ & 1) == 0) {
                            const int gw = rgba->w, gh = rgba->h;
                            st.gray.resize(std::size_t(gw) * std::size_t(gh));
                            for (int row = 0; row < gh; ++row)
                                rgbaToGray(static_cast<const std::uint8_t*>(rgba->pixels) + std::size_t(row) * std::size_t(rgba->pitch), gw, 0, 1, 2,
                                           st.gray.data() + std::size_t(row) * std::size_t(gw));
                            for (const std::string& code : st.scanner.scan(st.gray.data(), gw, gh, gw)) {
                                wifi::ReceiveTarget t;
                                std::string why;
                                if (wifi::parseReceiveUrl(code, t, why)) {
                                    SDL_Log("Send to another device: code read: %s", t.url().c_str());
                                    goConfirm(t);
                                    break;
                                }
                                if (code != st.refused) SDL_Log("Send to another device: refused code (%s)", why.c_str());
                                st.refused = code;
                            }
                        }
                        SDL_DestroySurface(rgba);
                    }
                }
            }
        }
    }
    if (st.step == WifiSendState::Scan) {
        // The preview square (or why there is none).
        const float avail = bottom - y - (bh * 2 + ui_.textHeight(s) * 4 + 40 * s);
        const float q = std::max(80.f, std::min(colW, avail));
        const SDL_FRect box{std::round(cx - q / 2), y, q, q};
        if (st.tex && st.texW > 0) {
            // Fill the square (cropped), turned upright (SDL_PROP_SURFACE_ROTATION_FLOAT), mirrored for a front camera.
            const bool sideways = std::fmod(std::fabs(st.rotation), 180.f) > 45.f;
            const float iw = sideways ? float(st.texH) : float(st.texW), ih = sideways ? float(st.texW) : float(st.texH);
            const float k = std::max(q / iw, q / ih);
            const float dw = (sideways ? ih : iw) * k, dh = (sideways ? iw : ih) * k;
            const SDL_FRect dst{cx - dw / 2, box.y + q / 2 - dh / 2, dw, dh};
            const SDL_Rect clip{int(box.x), int(box.y), int(box.w), int(box.h)};
            SDL_SetRenderClipRect(r_, &clip);
            SDL_RenderTextureRotated(r_, st.tex, nullptr, &dst, st.rotation, nullptr, st.front ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
            SDL_SetRenderClipRect(r_, nullptr);
            // Corner marks.
            const float m = q * 0.18f, t = std::max(2.f, 2 * s), in = q * 0.12f;
            for (int c = 0; c < 4; ++c) {
                const float x0 = (c & 1) ? box.x + q - in - m : box.x + in, y0 = (c & 2) ? box.y + q - in - t : box.y + in;
                ui_.fill({x0, y0, m, t}, theme::kAccent);
                const float vx = (c & 1) ? box.x + q - in - t : box.x + in, vy = (c & 2) ? box.y + q - in - m : box.y + in;
                ui_.fill({vx, vy, t, m}, theme::kAccent);
            }
            y += q + 10 * s;
            para(tr("Point the camera at the code on the other device's \"Receive files over Wi-Fi\" page."), theme::kText, s);
            if (!st.refused.empty()) para(tr("That code is not an OpenD2K receive address."), theme::kBad, s);
        } else {
            const bool desktop = !kTouchPlatform;
            if (st.camera) {
                ui_.panel(box);
                ui_.wrapped(tr("Starting the camera..."), {box.x + 10 * s, box.y + q / 2 - 10 * s, q - 20 * s, q / 2}, theme::kDim, s);
                y += q + 10 * s;
            } else if (desktop && st.cameraNote.empty()) {
                para(tr("On the other device (a TV, tablet or computer), open \"Receive files over Wi-Fi\" on the data page."), theme::kText, s);
                if (ui_.button({cx - bw / 2, y, bw, bh}, tr("Use camera"))) {
                    if (!st.cameraSystem) st.cameraSystem = SDL_InitSubSystem(SDL_INIT_CAMERA);
                    int n = 0;
                    SDL_CameraID* ids = st.cameraSystem ? SDL_GetCameras(&n) : nullptr;
                    const SDL_CameraID pick = n > 0 ? ids[0] : 0;
                    if (ids) SDL_free(ids);
                    SDL_CameraSpec spec{};
                    st.camera = pick ? SDL_OpenCamera(pick, pickCameraSpec(pick, spec) ? &spec : nullptr) : nullptr;
                    st.front = pick && SDL_GetCameraPosition(pick) != SDL_CAMERA_POSITION_BACK_FACING;
                    if (!st.camera) st.cameraNote = pick ? "The camera could not be opened" : "No camera found";
                }
                y += bh + 12 * s;
            } else {
                ui_.panel({colX, y, colW, ui_.textHeight(s) * 3 + 16 * s});
                ui_.wrapped(tr(st.cameraNote.c_str()), {colX + 8 * s, y + 8 * s, colW - 16 * s, ui_.textHeight(s) * 3}, theme::kAccent, s);
                y += ui_.textHeight(s) * 3 + 26 * s;
            }
        }
        // The typed address.
        para(tr("Or type the address shown on the other device:"), theme::kDim, s);
        const float fieldH = std::max(bh, ui_.textHeight(s) + 12 * s);
        const float connectW = std::min(colW * 0.35f, 140.f * s);
        const bool enter = textField({colX, y, colW - connectW - 8 * s, fieldH}, "http://192.168.1.23:8080/t/...", st.address, 901, 120, true);
        const bool connect = ui_.button({colX + colW - connectW, y, connectW, fieldH}, tr("Connect"), ButtonStyle::Primary, !st.address.empty());
        y += fieldH + lineGap;
        if (enter || connect) {
            wifi::ReceiveTarget t;
            std::string why;
            if (wifi::parseReceiveUrl(st.address, t, why)) {
                st.addressError.clear();
                goConfirm(t);
            } else {
                SDL_Log("Send to another device: refused address (%s)", why.c_str());
                st.addressError = "Not an OpenD2K receive address on your local network (it looks like http://192.168.1.23:8080/t/abcd2345/)";
            }
        }
        if (!st.addressError.empty()) para(tr(st.addressError.c_str()), theme::kBad, s);
        para(tr("Both devices must be on the same Wi-Fi. Only addresses of your local network are used."), theme::kDim, s);
        if (ui_.button({cx - bw / 2, bottom, bw, bh}, tr("Back")) || ui_.takeBack()) open(MenuPage::DataDir);
        return res;
    }

    // ---------------------------------------------------------------- Confirm
    if (st.step == WifiSendState::Confirm) {
        para(trs1("Send to %s", st.target.display()), theme::kAccent, std::max(s, std::floor(1.5f * s)));
        para(tr("The other device replaces its game data with this device's copy. Saved games go into its free save slots; existing ones are never overwritten."),
             theme::kDim, s);
        const float rowH = std::max(ui_.textHeight(s) + 14 * s, phone ? std::round(40 * dp()) : 0.f);
        auto row = [&](const std::string& label, bool& value, bool available) {
            if (!available) {
                value = false;
                ui_.text(label, colX, y + (rowH - ui_.textHeight(s)) / 2, theme::kDim, s);
            } else {
                ui_.toggle({colX, y, colW, rowH}, label, value);
            }
            y += rowH + 4 * s;
        };
        row(trf("Game data: %d files", st.plan.dataFiles) + ", " + megabytes(st.plan.dataBytes), st.sendData, st.plan.dataFiles > 0);
        row(trf("Cutscenes: %d", st.plan.movies) + (st.plan.movies ? ", " + megabytes(st.plan.movieBytes) : std::string()), st.sendMovies,
            st.plan.movies > 0);
        row(trf("Saved games: %d", st.plan.saves), st.sendSaves, st.plan.saves > 0);
        if (st.plan.dataFiles == 0) para(tr("This device has no game data folder to send."), theme::kDim, s);
        y += 6 * s;
        const bool any = st.sendData || st.sendMovies || st.sendSaves;
        const float gap = 16 * s, half = (std::min(colW, 2 * bw + gap) - gap) / 2;
        if (ui_.button({cx - half - gap / 2, bottom, half, bh}, tr("Back")) || ui_.takeBack()) {
            open(MenuPage::WifiSend);  // back to scanning (the camera opens again on phones)
            return res;
        }
        if (ui_.button({cx + gap / 2, bottom, half, bh}, tr("Send"), ButtonStyle::Primary, any) && !st.preview) {
            wifi::Sender::Options opt;
            opt.data = st.sendData;
            opt.movies = st.sendMovies;
            opt.saves = st.sendSaves;
            opt.log = [](const std::string& m) { SDL_Log("%s", m.c_str()); };
            st.sender.start(st.target, st.plan, opt);
            st.step = WifiSendState::Sending;
        }
        return res;
    }

    // ---------------------------------------------------------------- Sending / Result
    wifi::SendProgress p = st.preview ? st.shown : st.sender.progress();
    if (st.preview == 3) {
        p.state = wifi::SendProgress::Sending;
        p.index = 3120, p.count = 8701;
        p.bytesDone = 512ull * 1000 * 1000, p.bytesTotal = 1048ull * 1000 * 1000;
        p.current = "GAMESFX/S06V1-07.AUD";
    }
    if (st.step == WifiSendState::Sending && !st.preview && st.sender.finished()) {
        st.shown = p;
        st.step = WifiSendState::Result;
    }
    para(trs1("Send to %s", st.target.display()), theme::kAccent, s);
    const float ss = std::max(s, std::floor(1.25f * s));
    if (st.step == WifiSendState::Sending) {
        const float frac = p.bytesTotal ? float(double(p.bytesDone) / double(p.bytesTotal)) : 0.f;
        if (p.state == wifi::SendProgress::Connecting) para(tr("Connecting..."), theme::kText, ss);
        else if (p.state == wifi::SendProgress::WaitingDevice) para(tr("Waiting for the other device..."), theme::kText, ss);
        else para(trf("Sending %d of %d", p.index + 1, std::max(1, p.count)) + "  " + std::to_string(int(frac * 100)) + "%", theme::kText, ss);
        const float barW = std::min(colW, 420.f * s);
        const SDL_FRect bar{cx - barW / 2, y, barW, 12 * s};
        ui_.fill(bar, Colour{0, 0, 0, 160});
        ui_.fill({bar.x, bar.y, bar.w * std::clamp(frac, 0.f, 1.f), bar.h}, theme::kAccent);
        ui_.outline(bar, theme::kEdge);
        y += bar.h + lineGap;
        ui_.text(megabytes(p.bytesDone) + " / " + megabytes(p.bytesTotal), cx, y, theme::kDim, s, Align::Centre);
        y += ui_.textHeight(s) + lineGap;
        if (!p.current.empty()) ui_.text(ui_.ellipsize(p.current, colW, s), cx, y, theme::kDim, s, Align::Centre);
        y += ui_.textHeight(s) + 2 * lineGap;
        para(tr("Keep both devices on this page until the transfer is done."), theme::kDim, s);
        if (ui_.button({cx - bw / 2, bottom, bw, bh}, tr("Cancel")) || ui_.takeBack()) {
            st.sender.cancel();
            if (st.preview) open(MenuPage::DataDir);
        }
        return res;
    }
    // Result.
    if (p.state == wifi::SendProgress::Done) {
        para(p.dataInstalled ? tr("Done: the other device now uses this game data.") : trf("Done: %d files sent.", p.sent), kGood, ss);
    } else if (p.state == wifi::SendProgress::Cancelled) {
        para(tr("Cancelled"), theme::kDim, ss);
    } else {
        para(tr(p.message.c_str()) + (p.detail.empty() ? std::string() : ": " + p.detail), theme::kBad, ss);
    }
    if (!p.problems.empty()) {
        para(tr("Not accepted by the other device:"), theme::kText, s);
        for (std::size_t i = 0; i < p.problems.size() && y < bottom - 3 * ui_.textHeight(s); ++i) para(p.problems[i], theme::kDim, s);
    }
    const float gap = 16 * s, half = (std::min(colW, 2 * bw + gap) - gap) / 2;
    if (ui_.button({cx - half - gap / 2, bottom, half, bh}, tr("Back")) || ui_.takeBack()) {
        open(MenuPage::DataDir);
        return res;
    }
    if (ui_.button({cx + gap / 2, bottom, half, bh}, tr("Scan again"))) open(MenuPage::WifiSend);
    return res;
}

}  // namespace d2k::platform
