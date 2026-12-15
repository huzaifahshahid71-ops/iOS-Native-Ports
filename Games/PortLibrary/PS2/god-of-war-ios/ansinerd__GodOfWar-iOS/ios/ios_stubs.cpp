#include <cstdint>
#include <cstring>
#include <memory>
#include <string>
#include "runtime/gs/gs_threaded_backend.h"
#include "runtime/gs/gs_sw_backend.h"
#include "runtime/gow_mod_patches.h"

class PS2Runtime;

void gowVideoInstalar(PS2Runtime &runtime, const std::string &elfPath);
void gowCancelarInstalar(PS2Runtime &runtime, const std::string &elfPath);

std::unique_ptr<GSRasterBackend> GSThreadedBackend::MakeDefault()
{
    return std::make_unique<GSSwBackend>();
}

// Desktop Tobiichi/raylib integration hooks adapted for iOS
void gowVentanaAbrir(const char *) {}
int gowVentanaFps() { return 60; }

void gowIntegracionInstalar(PS2Runtime &runtime, const std::string &elfPath)
{
    gowVideoInstalar(runtime, elfPath);    // 480p progressive scan always active
    gowCancelarInstalar(runtime, elfPath); // responsive combat cancel wrapper
}

void gowIntegracionVBlank(uint8_t *rdram)
{
    if (!rdram)
        return;

    const auto read32 = [rdram](uint32_t address)
    {
        uint32_t value = 0u;
        std::memcpy(&value, rdram + address, sizeof(value));
        return value;
    };
    const auto write32 = [rdram](uint32_t address, uint32_t value)
    {
        std::memcpy(rdram + address, &value, sizeof(value));
    };
    const auto floatBits = [](float value)
    {
        uint32_t bits = 0u;
        std::memcpy(&bits, &value, sizeof(bits));
        return bits;
    };

    // Recompiled 3D projection (sub_00169238_0x169238) multiplies FOV by
    // *(float *)0x7F00 * *(float *)0x32F1B0, and video setup (sub_0021E410)
    // reads 0x7F04. Keep both synchronized every VBlank just like desktop.
    float factor = 0.75f;
    const uint32_t bits = read32(0x32F1B0u);
    float aspect = 0.0f;
    std::memcpy(&aspect, &bits, sizeof(aspect));
    if (bits == 0x3FE38E39u) // 16/9 widescreen mode set by gow_overrides.cpp
        factor = 0.5625f;
    else if (bits != 0x3FAAAAABu && aspect > 0.5f && aspect < 4.0f)
        factor = 1.0f / aspect;

    write32(0x7F04u, read32(0x29CC90u));
    write32(0x7F00u, floatBits(factor));

    gow::mods::dataPatchesVBlank(rdram);
}

void gowCuadroEntrada() {}

void gowTrucosMenu() {}
bool gowTrucosActivo() { return false; }

bool gowFijarObjetivoActivo() { return false; }
void gowFijarObjetivoActualizar() {}
