// SDLActivity loads libmain.so and calls SDL_main. GameActivity hands the disc
// and settings over through nativeLaunch (JNI); the process environment is only
// a fallback (Java's Os.setenv did not reach the SDL thread on Android 15).
#include <android/log.h>
#include <jni.h>

#include <atomic>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>

extern int ps2_host_main(int argc, char **argv);

namespace {

struct Launch {
    std::string disc, data, memcard, shader;
    std::string look, aspect, scale, touch, tap, deinterlace, dedither, title, controller_db, textures, dump;
    // 0.4 subtitle/dialogue styling, packed by the launcher as one ';'-separated string:
    // dir;outline;color;outline_color;style;dcolor;doutline_color;doutline
    std::string subtitles;
};

// The launcher hands the eight subtitle values over as one ';'-separated string:
// dir;outline;color;outline_color;style;dcolor;doutline_color;doutline
void apply_subtitles(const std::string &packed) {
    std::string field[8];
    int n = 0;
    for (char c : packed) {
        if (c == ';') { if (n < 7) ++n; continue; }
        if (n < 8) field[n].push_back(c);
    }
    if (!field[0].empty()) setenv("PS2_SUBTITLE_PACK", field[0].c_str(), 1);
    setenv("PS2_SUBTITLE_OUTLINE",
           (field[1] == "thin" || field[1] == "strong") ? field[1].c_str() : "small", 1);
    setenv("PS2_SUBTITLE_COLOR", field[2].empty() ? "FFFFFF" : field[2].c_str(), 1);
    setenv("PS2_SUBTITLE_OUTLINE_COLOR", field[3].empty() ? "000000" : field[3].c_str(), 1);
    setenv("PS2_DIALOGUE_STYLE", field[4] == "custom" ? "custom" : "original", 1);
    setenv("PS2_DIALOGUE_COLOR", field[5].empty() ? "000000" : field[5].c_str(), 1);
    setenv("PS2_DIALOGUE_OUTLINE_COLOR", field[6].empty() ? "FFF4DC" : field[6].c_str(), 1);
    setenv("PS2_DIALOGUE_OUTLINE",
           (field[7] == "small" || field[7] == "strong") ? field[7].c_str() : "thin", 1);
}

std::atomic<Launch *> g_launch{nullptr};

std::string text(JNIEnv *env, jstring value) {
    if (!value) return {};
    const char *chars = env->GetStringUTFChars(value, nullptr);
    std::string result = chars ? chars : "";
    if (chars) env->ReleaseStringUTFChars(value, chars);
    return result;
}

const char *env_or(const char *name, const std::string &fallback) {
    if (!fallback.empty()) return fallback.c_str();
    const char *value = std::getenv(name);
    return value ? value : "";
}

}  // namespace

extern "C" JNIEXPORT void JNICALL
Java_com_rebloom_sakurawarsv_GameActivity_nativeLaunch(JNIEnv *env, jclass, jstring disc, jstring data,
                                                       jstring memcard, jstring shader, jstring look,
                                                       jstring aspect, jstring scale, jstring touch,
                                                       jstring tap, jstring deinterlace, jstring dedither,
                                                       jstring title, jstring controller_db, jstring textures,
                                                       jstring dump, jstring subtitles) {
    Launch *launch = new Launch;
    launch->disc = text(env, disc);
    launch->data = text(env, data);
    launch->memcard = text(env, memcard);
    launch->shader = text(env, shader);
    launch->look = text(env, look);
    launch->aspect = text(env, aspect);
    launch->scale = text(env, scale);
    launch->touch = text(env, touch);
    launch->tap = text(env, tap);
    launch->deinterlace = text(env, deinterlace);
    launch->dedither = text(env, dedither);
    launch->title = text(env, title);
    launch->controller_db = text(env, controller_db);
    launch->textures = text(env, textures);
    launch->dump = text(env, dump);
    launch->subtitles = text(env, subtitles);
    Launch *old = g_launch.exchange(launch, std::memory_order_acq_rel);
    delete old;
    __android_log_print(ANDROID_LOG_INFO, "Rebloom", "nativeLaunch disc=%s data=%s", launch->disc.c_str(),
                        launch->data.c_str());
}

extern "C" int SDL_main(int argc, char **argv) {
    (void)argc;
    (void)argv;
    Launch *launch = g_launch.load(std::memory_order_acquire);
    const std::string disc = launch ? launch->disc : (std::getenv("REBLOOM_DISC") ? std::getenv("REBLOOM_DISC") : "");
    const std::string data = launch ? launch->data : (std::getenv("REBLOOM_DATA") ? std::getenv("REBLOOM_DATA") : "");
    const std::string memcard = launch ? launch->memcard : (std::getenv("REBLOOM_MEMCARD") ? std::getenv("REBLOOM_MEMCARD") : "");
    const std::string shader = launch ? launch->shader : "";
    const std::string look = launch ? launch->look : "1";
    const std::string aspect = launch ? launch->aspect : "16:9";
    const std::string scale = launch ? launch->scale : "3";
    const std::string touch = launch ? launch->touch : "1";
    const std::string tap = launch ? launch->tap : "1";
    const std::string deinterlace = launch ? launch->deinterlace : "off";
    const std::string dedither = launch ? launch->dedither : "0";
    const std::string title = launch ? launch->title : "Sakura Wars V: So Long, My Love - Rebloom";
    const std::string controller_db = launch ? launch->controller_db : "";
    const std::string textures = launch ? launch->textures : "";
    const std::string dump = launch ? launch->dump : "";
    const std::string subtitles = launch ? launch->subtitles : "";

    __android_log_print(ANDROID_LOG_INFO, "Rebloom", "SDL_main disc=%s data=%s touch=%s",
                        disc.c_str(), data.c_str(), touch.c_str());
    if (disc.empty()) return 2;

    setenv("PS2_LOOK", look.empty() ? "1" : look.c_str(), 1);
    setenv("PS2_ASPECT", aspect.empty() ? "16:9" : aspect.c_str(), 1);
    setenv("PS2_SCALE", scale.empty() ? "3" : scale.c_str(), 1);
    setenv("PS2_PRESENT_MODE", "fifo", 1);
    setenv("PS2_WINDOW_TITLE", title.c_str(), 1);
    setenv("REBLOOM_TOUCH", touch.c_str(), 1);
    setenv("REBLOOM_TAP", tap.c_str(), 1);
    if (deinterlace == "off") setenv("PS2_NO_DEINTERLACE", "1", 1);
    // The launcher picks the shader file: the temporal one when de-dither is on, the gentle
    // subtitle one otherwise (the desktop default). Both ship beside the game.
    if (!shader.empty()) setenv("PS2_BLIT_SHADER", shader.c_str(), 1);
    apply_subtitles(subtitles);
    if (!controller_db.empty()) setenv("SDL_GAMECONTROLLERCONFIG_FILE", controller_db.c_str(), 1);
    if (!textures.empty()) {
        // Two kinds of pack arrive through the same extra: a folder of PCSX2 .dds files (the runtime
        // reads it directly) and a manifest pack of PNGs (the override path). Telling them apart here
        // keeps one intent contract, and stops a .dds pack from being handed to the PNG path, where it
        // would match nothing and look like "the pack loaded but nothing changed".
        bool dds = false;
        {
            std::error_code ec;
            std::filesystem::directory_iterator it{std::filesystem::path(textures), ec}, end;
            for (; !ec && it != end; it.increment(ec)) {
                if (!it->is_regular_file(ec)) continue;
                std::string name = it->path().filename().string();
                if (name.size() > 4) {
                    std::string tail = name.substr(name.size() - 4);
                    for (char &c : tail) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
                    if (tail == ".dds") { dds = true; break; }
                }
            }
        }
        if (dds) {
            setenv("PS2_TEX_PACK", textures.c_str(), 1);
        } else {
            setenv("PS2_TEX_OVERRIDE_DIR", textures.c_str(), 1);
            // The pack was installed by the launcher, so every manifest entry applies even when the zip kept
            // the author's file timestamps.
            setenv("PS2_TEX_OVERRIDE_ALL", "1", 1);
        }
    }
    if (!dump.empty()) setenv("PS2_DUMP_TEXTURES", dump.c_str(), 1);

    char *args[] = {
        const_cast<char *>("SakuraWarsV"),
        const_cast<char *>("--disc"), const_cast<char *>(disc.c_str()),
        const_cast<char *>("--game-dir"), const_cast<char *>(data.empty() ? "." : data.c_str()),
        const_cast<char *>("--memcard"), const_cast<char *>(memcard.empty() ? "play-english.ps2" : memcard.c_str()),
        const_cast<char *>("--window"), nullptr,
    };
    return ps2_host_main(8, args);
}
