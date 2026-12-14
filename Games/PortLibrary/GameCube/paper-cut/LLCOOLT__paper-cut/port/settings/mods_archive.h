// Mod archives other than zip (port/settings/features/mods_archive.cpp): .7z, read by a reader of our own over the
// LZMA decoder the disc patches use (port/src/common/patch_apply_pc.c), and .rar. Listed without unpacking (what
// the mod is), and unpacked into a folder, which is then installed as a dropped folder is. Only the player's own
// files, read on their device: nothing is downloaded.
#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <utility>
#include <vector>

namespace modarc {

// A .7z or .rar by its name (rar: only when this build reads RAR).
bool archiveName(const std::string& name);

// The files in it (paths with '/', sizes); false with why (English, through portTr).
bool list(const std::string& path, std::vector<std::pair<std::string, uint64_t>>& files, std::string& why);

// One file in it (name as list gives it) read whole; only the part of the archive holding it is unpacked.
bool readFile(const std::string& path, const std::string& name, std::vector<uint8_t>& out, std::string& why);

// Every file in it unpacked under out (made); step(bytes so far) false stops. false with why.
bool extract(const std::string& path, const std::string& out, const std::function<bool(uint64_t)>& step,
             std::string& why);

} // namespace modarc
