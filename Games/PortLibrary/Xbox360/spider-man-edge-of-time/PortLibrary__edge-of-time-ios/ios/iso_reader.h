#pragma once
#include <filesystem>
#include <functional>
#include <string>
namespace ios_import {
using Progress = std::function<void(double)>;
bool ExtractISO(const std::filesystem::path& iso, const std::filesystem::path& dest, Progress progress, std::string& error);
}
