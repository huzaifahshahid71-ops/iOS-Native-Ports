#pragma once
#include <filesystem>
#include <functional>
void SstImportISO(std::function<void(std::filesystem::path)> ready);
