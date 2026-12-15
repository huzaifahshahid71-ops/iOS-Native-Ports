#!/usr/bin/env python3
import os, sys, shutil

repo = os.path.abspath(sys.argv)
deps = os.path.abspath(sys.argv) if len(sys.argv) > 2 else os.path.expanduser("~/XboxRecompProject/deps-ios")
port_root = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))

shutil.copy2(os.path.join(port_root, "ios/host_ios.m"), os.path.join(repo, "src/host_ios.m"))
os.makedirs(os.path.join(repo, "cmake/ios"), exist_ok=True)
shutil.copy2(os.path.join(port_root, "ios/Info.plist"), os.path.join(repo, "cmake/ios/Info.plist"))

with open(os.path.join(port_root, "patches/CMakeLists.ios.txt"), "r") as f:
    cm = f.read().replace("/Users/wahad/XboxRecompProject/deps-ios", deps)
with open(os.path.join(repo, "CMakeLists.txt"), "w") as f:
    f.write(cm)

hp_path = os.path.join(repo, "src/host_posix.c")
with open(hp_path, "r") as f:
    hp = f.read()
if "host_ios_setup_env" not in hp:
    hp = hp.replace("int host_posix_run(int (*game_main)(void))\n{", "int host_posix_run(int (*game_main)(void))\n{\n#if defined(__APPLE__) && TARGET_OS_IPHONE\n    extern void host_ios_setup_env(void);\n    host_ios_setup_env();\n#endif")
old_win = "    s_window = SDL_CreateWindow(r->title, r->w, r->h,\n                                SDL_WINDOW_VULKAN | SDL_WINDOW_RESIZABLE\n                                | SDL_WINDOW_HIGH_PIXEL_DENSITY);"
new_win = "#if defined(__APPLE__) && TARGET_OS_IPHONE\n    s_window = SDL_CreateWindow(r->title, r->w, r->h,\n                                SDL_WINDOW_VULKAN | SDL_WINDOW_FULLSCREEN\n                                | SDL_WINDOW_HIGH_PIXEL_DENSITY);\n#else\n    s_window = SDL_CreateWindow(r->title, r->w, r->h,\n                                SDL_WINDOW_VULKAN | SDL_WINDOW_RESIZABLE\n                                | SDL_WINDOW_HIGH_PIXEL_DENSITY);\n#endif"
if old_win in hp:
    hp = hp.replace(old_win, new_win, 1)
if "host_ios_attach_to_sdl_window" not in hp:
    hp = hp.replace("    r->ok = SDL_Vulkan_CreateSurface(s_window, (VkInstance)r->instance, NULL,\n                                     (VkSurfaceKHR *)r->surface);", "    r->ok = SDL_Vulkan_CreateSurface(s_window, (VkInstance)r->instance, NULL,\n                                     (VkSurfaceKHR *)r->surface);\n#if defined(__APPLE__) && TARGET_OS_IPHONE\n    extern void host_ios_attach_to_sdl_window(SDL_Window *win);\n    host_ios_attach_to_sdl_window(s_window);\n#endif")
with open(hp_path, "w") as f:
    f.write(hp)

vk_path = os.path.join(repo, "tools/xboxrecomp/src/d3d/d3d8_vk.c")
with open(vk_path, "r") as f:
    vk = f.read()
old_min = "    ci.minImageCount = caps.minImageCount < 2 ? 2 : caps.minImageCount;"
new_min = "#if defined(__APPLE__)\n#include <TargetConditionals.h>\n#endif\n#if defined(__APPLE__) && TARGET_OS_IPHONE\n    ci.minImageCount = 3;\n#else\n    ci.minImageCount = caps.minImageCount < 2 ? 2 : caps.minImageCount;\n#endif"
if old_min in vk:
    vk = vk.replace(old_min, new_min, 1)
with open(vk_path, "w") as f:
    f.write(vk)

mods_path = os.path.join(repo, "src/hooks/pc_mods.cpp")
with open(mods_path, "r") as f: ms = f.read()
old_rt = "if (manifest[\"manifest\"][\"runtime\"] != runtime_version()) { why = \"the game was updated\"; return false; }"
new_rt = "#if !(defined(__APPLE__) && TARGET_OS_IPHONE)\n    if (manifest[\"manifest\"][\"runtime\"] != runtime_version()) { why = \"the game was updated\"; return false; }\n#endif"
if old_rt in ms:
    ms = ms.replace(old_rt, new_rt, 1)
    with open(mods_path, "w") as f: f.write(ms)


old_mt = "|| std::to_string(mtime) != value.substr(first + 1, second - first - 1))"
new_mt = "\n#if !(defined(__APPLE__) && TARGET_OS_IPHONE)\n            || std::to_string(mtime) != value.substr(first + 1, second - first - 1)\n#endif\n            )"
if old_mt in ms:
    ms = ms.replace(old_mt, new_mt, 1)
    with open(mods_path, "w") as f: f.write(ms)

print("Applied iOS port patches successfully!")

_mp = os.path.join(repo, "src/hooks/pc_mods.cpp")
_mt = open(_mp).read()
if "TargetConditionals.h" not in _mt: open(_mp, "w").write("#include <TargetConditionals.h>\n" + _mt)

_mp2 = os.path.join(repo, "src/hooks/pc_mods.cpp")
_mt2 = open(_mp2).read()
_o2 = "|| fs::weakly_canonical(folder,error)!=folder || error"
_n2 = "\n#if !(defined(__APPLE__) && TARGET_OS_IPHONE)\n        || fs::weakly_canonical(folder,error)!=folder\n#endif\n        || error"
if _o2 in _mt2: open(_mp2, "w").write(_mt2.replace(_o2, _n2, 1))

_mp3 = os.path.join(repo, "src/hooks/pc_mods.cpp")
_mt3 = open(_mp3).read()
_o3 = "auto manifest = projection(root() / \"fighter-manifest.ini\");"
_n3 = _o3 + "\n#if defined(__APPLE__) && TARGET_OS_IPHONE\n    { std::string droot = folder_path(Folder::Data) + \"/\"; for (auto &sec : manifest) for (auto &kv : sec.second) { size_t pos = 0; while ((pos = kv.second.find(\"__IOS_DATA__/\", pos)) != std::string::npos) { kv.second.replace(pos, 13, droot); pos += droot.size(); } } }\n#endif"
if _o3 in _mt3: open(_mp3, "w").write(_mt3.replace(_o3, _n3, 1))

_mp4 = os.path.join(repo, "src/hooks/pc_mods.cpp")
_mt4 = open(_mp4).read()
_o4 = "pos += droot.size();\n                }"
_n4 = _o4 + "\n                for (const char *sub : {\"/game/\", \"/mod-manager/\", \"/mods/\"}) { size_t sp = kv.second.find(sub); size_t pipe = kv.second.rfind(\"|\", sp); size_t start = (pipe != std::string::npos) ? pipe + 1 : 0; if (sp != std::string::npos && kv.second.compare(start, droot.size(), droot) != 0) kv.second.replace(start, sp + 1 - start, droot); }"
if _o4 in _mt4: open(_mp4, "w").write(_mt4.replace(_o4, _n4, 1))

_act = os.path.join(repo, "src/hooks/pc_ui_actions.cpp")
_at = open(_act).read()
if "TargetConditionals.h" not in _at: _at = "#include <TargetConditionals.h>\n" + _at
_om = "#elif defined(__APPLE__)\n    ok = spawn_detached(\"/usr/bin/open\", reveal ? std::vector<std::string>{\"open\", \"-R\", path}\n                                                : std::vector<std::string>{\"open\", path});"
_nm = "#elif defined(__APPLE__)\n#if TARGET_OS_IPHONE\n    ok = host_ios_open_target(path.c_str()) != 0;\n#else\n    ok = spawn_detached(\"/usr/bin/open\", reveal ? std::vector<std::string>{\"open\", \"-R\", path}\n                                                : std::vector<std::string>{\"open\", path});\n#endif"
if _om in _at: open(_act, "w").write(_at.replace(_om, _nm, 1))

_act2 = os.path.join(repo, "src/hooks/pc_ui_actions.cpp")
_at2 = open(_act2).read()
if "host_ios_pick_file" not in _at2:
    _at2 = "extern \"C\" void host_ios_pick_file(void (*callback)(const char *path));\n" + _at2
    _oac = "    static const SDL_DialogFileFilter filters[] = {{\"Fighter packs (*.zip)\", \"zip\"}, {\"All files\", \"*\"}};\n    SDL_ShowOpenFileDialog(archive_dialog_done, nullptr, nullptr, filters, 2, nullptr, false);"
    _nac = "#if defined(__APPLE__) && TARGET_OS_IPHONE\n    host_ios_pick_file([](const char *p) { if (p && *p) archive_drop(p); });\n#else\n    static const SDL_DialogFileFilter filters[] = {{\"Fighter packs (*.zip)\", \"zip\"}, {\"All files\", \"*\"}};\n    SDL_ShowOpenFileDialog(archive_dialog_done, nullptr, nullptr, filters, 2, nullptr, false);\n#endif"
    _at2 = _at2.replace(_oac, _nac, 1)
    open(_act2, "w").write(_at2)

_act2 = os.path.join(repo, "src/hooks/pc_ui_actions.cpp")
_at2 = open(_act2).read()
if "host_ios_pick_file" not in _at2:
    _at2 = "extern \"C\" void host_ios_pick_file(void (*callback)(const char *path));\n" + _at2
    _oac = "    static const SDL_DialogFileFilter filters[] = {{\"Fighter packs (*.zip)\", \"zip\"}, {\"All files\", \"*\"}};\n    SDL_ShowOpenFileDialog(archive_dialog_done, nullptr, nullptr, filters, 2, nullptr, false);"
    _nac = "#if defined(__APPLE__) && TARGET_OS_IPHONE\n    host_ios_pick_file([](const char *p) { if (p && *p) archive_drop(p); });\n#else\n    static const SDL_DialogFileFilter filters[] = {{\"Fighter packs (*.zip)\", \"zip\"}, {\"All files\", \"*\"}};\n    SDL_ShowOpenFileDialog(archive_dialog_done, nullptr, nullptr, filters, 2, nullptr, false);\n#endif"
    open(_act2, "w").write(_at2.replace(_oac, _nac, 1))
_mp5 = os.path.join(repo, "src/hooks/pc_mods.cpp")
_mt5 = open(_mp5).read()
if "host_ios_refresh_catalogue" not in _mt5:
    _mt5 = "extern \"C\" int host_ios_refresh_catalogue(const char *data_dir);\nextern \"C\" int host_ios_install_local_zip(const char *data_dir, const char *zip_path, char *out_msg, int out_msg_len);\n" + _mt5
    _osj = "    if (!id.empty() && command != \"install-local\" && !pack_name(id)) return false;"
    _nsj = _osj + "\n#if defined(__APPLE__) && TARGET_OS_IPHONE\n    if (command == \"refresh\" || command == \"check-updates\") { std::string ddir = folder_path(Folder::Data); int ok = host_ios_refresh_catalogue(ddir.c_str()); if (ok) { read_view(); status = \"Catalogue updated from Thunderstore.\"; } else if (command == \"refresh\") { status = \"Could not reach Thunderstore catalogue.\"; } return ok != 0; }\n    if (command == \"install-local\") { std::string ddir = folder_path(Folder::Data); char msg[512] = {}; int ok = host_ios_install_local_zip(ddir.c_str(), id.c_str(), msg, sizeof(msg)); status = msg; if (ok) read_view(); return ok != 0; }\n#endif"
    open(_mp5, "w").write(_mt5.replace(_osj, _nsj, 1))
