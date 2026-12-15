#pragma once
#include <filesystem>
#include <functional>
namespace ios_import {
void Start(const std::filesystem::path& game, std::function<void(std::filesystem::path)> ready);
}
