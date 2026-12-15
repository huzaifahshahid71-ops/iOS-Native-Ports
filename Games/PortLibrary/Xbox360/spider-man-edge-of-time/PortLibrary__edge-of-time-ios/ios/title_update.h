#pragma once
#include <filesystem>
#include <string>
namespace ios_tu {
// Stage the locally supplied title update next to its corresponding game modules.
// Never replace an unrelated existing patch silently.
bool Stage(const std::filesystem::path& bundled, const std::filesystem::path& game, std::string& error);
}
