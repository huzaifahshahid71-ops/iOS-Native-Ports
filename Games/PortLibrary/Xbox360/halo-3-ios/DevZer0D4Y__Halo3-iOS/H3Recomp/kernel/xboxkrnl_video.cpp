// xboxkrnl Vd* (video driver) exports, plus the XGet* video queries.
// Reference: Xenia's xboxkrnl_video.cc and xam_video.cc.
//
// The display is fixed at 1280x720, 60 Hz, widescreen, HD. The command
// stream goes to the stand-in command processor (gpu/command_processor.h).

#include <ppc_recomp_shared.h>

#include "imports.h"
#include "../gpu/command_processor.h"
#include "../memory.h"
#include "config/env.h"

#include <bit>
#include <cstdio>
#include <cstdlib>
#include <string>

#ifdef __APPLE__
#include <CoreFoundation/CoreFoundation.h>
#endif
#include <cstring>

using namespace h3;
using namespace h3::kernel;

namespace
{
    constexpr uint32_t kDisplayWidth = 1280;
    constexpr uint32_t kDisplayHeight = 720;
    constexpr float kRefreshRate = 60.0f;

    // Stores a float into guest memory (big-endian).
    void StoreFloat(uint32_t address, float value)
    {
        GuestRef<uint32_t>(address) = std::bit_cast<uint32_t>(value);
    }

    // X_VIDEO_MODE (0x30 bytes): width, height, interlaced, widescreen,
    // HD, refresh rate (float), video standard (1 = NTSC), two constants
    // the system uses (0x4A, 0x01), reserved.
    void WriteVideoMode(uint32_t mode)
    {
        memset(GuestPtr<uint8_t>(mode), 0, 0x30);
        GuestRef<uint32_t>(mode + 0x00) = kDisplayWidth;
        GuestRef<uint32_t>(mode + 0x04) = kDisplayHeight;
        GuestRef<uint32_t>(mode + 0x08) = 0;
        GuestRef<uint32_t>(mode + 0x0C) = 1;
        GuestRef<uint32_t>(mode + 0x10) = 1;
        StoreFloat(mode + 0x14, kRefreshRate);
        GuestRef<uint32_t>(mode + 0x18) = 1;
        GuestRef<uint32_t>(mode + 0x1C) = 0x4A;
        GuestRef<uint32_t>(mode + 0x20) = 0x01;
    }
}

// --- Display queries -------------------------------------------------------

// void VdQueryVideoMode(X_VIDEO_MODE* mode)
PPC_FUNC(__imp__VdQueryVideoMode)
{
    WriteVideoMode(ctx.r3.u32);
}

// void XGetVideoMode(X_VIDEO_MODE* mode)
PPC_FUNC(__imp__XGetVideoMode)
{
    WriteVideoMode(ctx.r3.u32);
}

// DWORD VdQueryVideoFlags(): 1 widescreen, 2 at least 1024 wide, 4 at least 1920 wide.
PPC_FUNC(__imp__VdQueryVideoFlags)
{
    ctx.r3.u64 = 1 | 2;
}

// DWORD XGetAVPack(): 8 is HDMI, as Xenia reports by default.
PPC_FUNC(__imp__XGetAVPack)
{
    ctx.r3.u64 = 8;
}

namespace
{
    // The XC_GAME_REGION_* a console sold in a country reports (ISO 3166
    // code, "IT"); 0xFFFF (all) for countries not listed.
    uint32_t RegionOfCountry(const std::string& country)
    {
        static const char* const kEurope[] = { "AD", "AL", "AT", "BA", "BE", "BG", "CH", "CY", "CZ", "DE", "DK", "EE",
            "ES", "FI", "FO", "FR", "GB", "GR", "HR", "HU", "IE", "IL", "IS", "IT", "LI", "LT", "LU", "LV", "MC", "ME",
            "MK", "MT", "NL", "NO", "PL", "PT", "RO", "RS", "RU", "SE", "SI", "SK", "SM", "TR", "UA", "VA", "ZA" };
        static const char* const kAmericas[] = { "AR", "BO", "BR", "CA", "CL", "CO", "CR", "DO", "EC", "GT", "HN",
            "MX", "NI", "PA", "PE", "PR", "PY", "SV", "US", "UY", "VE" };
        for (const char* code : kEurope)
            if (country == code)
                return 0x02FE;  // Europe (rest)
        for (const char* code : kAmericas)
            if (country == code)
                return 0x00FF;  // North America (all)
        if (country == "AU" || country == "NZ")
            return 0x0201;  // Australia / New Zealand
        if (country == "JP")
            return 0x0101;
        if (country == "CN")
            return 0x0102;
        if (country == "KR" || country == "TW" || country == "HK" || country == "SG" || country == "MO")
            return 0x01FC;  // Asia (rest)
        return 0xFFFF;
    }
}

namespace h3::kernel
{
    // H3_GAME_REGION (hex), else the device's region, else all regions.
    uint32_t GameRegion()
    {
        static const uint32_t region = []
        {
            if (const char* value = EnvString("H3_GAME_REGION"))
                return uint32_t(std::strtoul(value, nullptr, 0));
            uint32_t found = 0xFFFF;
            std::string country;
#ifdef __APPLE__
            if (CFLocaleRef locale = CFLocaleCopyCurrent())
            {
                if (auto code = (CFStringRef)CFLocaleGetValue(locale, kCFLocaleCountryCode))
                {
                    char text[16];
                    if (CFStringGetCString(code, text, sizeof(text), kCFStringEncodingUTF8))
                        country = text;
                }
                CFRelease(locale);
            }
#endif
            found = RegionOfCountry(country);
            fprintf(stderr, "[kernel] game region 0x%04X (device region %s)\n", found, country.empty() ? "unknown" : country.c_str());
            return found;
        }();
        return region;
    }
}

// DWORD XGetGameRegion(): the region a console from the device's country
// reports (GameRegion). Halo 3 picks its voice language with it: with all
// regions (0xFFFF, what this returned before) a European multi-language
// disc played its French dub whatever the console language was.
PPC_FUNC(__imp__XGetGameRegion)
{
    ctx.r3.u64 = GameRegion();
}

// void VdGetCurrentDisplayGamma(PDWORD type, float* power)
PPC_FUNC(__imp__VdGetCurrentDisplayGamma)
{
    GuestRef<uint32_t>(ctx.r3.u32) = 2;
    StoreFloat(ctx.r4.u32, 2.22222233f);
}

// void VdGetCurrentDisplayInformation(X_DISPLAY_INFO* info)
// Layout after Xenia's X_DISPLAY_INFO: front buffer size and formats, scaler
// parameters (source rect, output size), overscan, display size, refresh
// rate, interlace flag, color format, actual display width.
PPC_FUNC(__imp__VdGetCurrentDisplayInformation)
{
    uint32_t info = ctx.r3.u32;
    memset(GuestPtr<uint8_t>(info), 0, 0x58);
    GuestRef<uint16_t>(info + 0x00) = kDisplayWidth;
    GuestRef<uint16_t>(info + 0x02) = kDisplayHeight;
    GuestRef<uint32_t>(info + 0x10) = kDisplayWidth;   // scaler source rect x2
    GuestRef<uint32_t>(info + 0x14) = kDisplayHeight;  // scaler source rect y2
    GuestRef<uint32_t>(info + 0x18) = kDisplayWidth;   // scaled output width
    GuestRef<uint32_t>(info + 0x1C) = kDisplayHeight;  // scaled output height
    GuestRef<uint16_t>(info + 0x40) = kDisplayWidth;
    GuestRef<uint16_t>(info + 0x42) = kDisplayHeight;
    StoreFloat(info + 0x44, kRefreshRate);
    GuestRef<uint16_t>(info + 0x4E) = kDisplayWidth;
}

// --- Engine and display setup ----------------------------------------------

// BOOL VdInitializeEngines(DWORD unknown, PVOID callback, PVOID context, PDWORD pfp, PDWORD me)
PPC_FUNC(__imp__VdInitializeEngines)
{
    ctx.r3.u64 = 1;
}

// void VdShutdownEngines()
PPC_FUNC(__imp__VdShutdownEngines)
{
}

// DWORD VdSetDisplayMode(DWORD mode)
PPC_FUNC(__imp__VdSetDisplayMode)
{
    ctx.r3.u64 = 0;
}

// DWORD VdEnableDisableClockGating(BOOL enable)
PPC_FUNC(__imp__VdEnableDisableClockGating)
{
    ctx.r3.u64 = 0;
}

// DWORD VdCallGraphicsNotificationRoutines(DWORD unknown, PVOID args)
PPC_FUNC(__imp__VdCallGraphicsNotificationRoutines)
{
    ctx.r3.u64 = 0;
}

// DWORD VdPersistDisplay(DWORD unknown, PDWORD unknownOut)
PPC_FUNC(__imp__VdPersistDisplay)
{
    if (ctx.r4.u32 != 0)
        GuestRef<uint32_t>(ctx.r4.u32) = 0;
    ctx.r3.u64 = 1;
}

// EDRAM link training always succeeds.
PPC_FUNC(__imp__VdIsHSIOTrainingSucceeded)
{
    ctx.r3.u64 = 1;
}

PPC_FUNC(__imp__VdRetrainEDRAM)
{
    ctx.r3.u64 = 0;
}

PPC_FUNC(__imp__VdRetrainEDRAMWorker)
{
    ctx.r3.u64 = 0;
}

// void KiApcNormalRoutineNop(): passed around as an APC routine that does nothing.
PPC_FUNC(__imp__KiApcNormalRoutineNop)
{
}

// --- Command buffers --------------------------------------------------------

// void VdInitializeRingBuffer(PVOID physicalAddress, DWORD sizeLog2)
PPC_FUNC(__imp__VdInitializeRingBuffer)
{
    gpu::InitializeRingBuffer(ctx.r3.u32, ctx.r4.u32);
}

// void VdEnableRingBufferRPtrWriteBack(PVOID physicalAddress, DWORD blockSizeLog2)
PPC_FUNC(__imp__VdEnableRingBufferRPtrWriteBack)
{
    gpu::EnableReadPointerWriteBack(ctx.r3.u32, ctx.r4.u32);
}

// void VdSetGraphicsInterruptCallback(PVOID callback, PVOID userData)
PPC_FUNC(__imp__VdSetGraphicsInterruptCallback)
{
    gpu::SetInterruptCallback(ctx.r3.u32, ctx.r4.u32);
}

// void VdSetSystemCommandBufferGpuIdentifierAddress(PVOID address)
PPC_FUNC(__imp__VdSetSystemCommandBufferGpuIdentifierAddress)
{
}

// void VdGetSystemCommandBuffer(PVOID buffer, PDWORD unknown)
// The values are placeholders the game passes back to VdSwap, as in Xenia.
PPC_FUNC(__imp__VdGetSystemCommandBuffer)
{
    memset(GuestPtr<uint8_t>(ctx.r3.u32), 0, 0x94);
    GuestRef<uint32_t>(ctx.r3.u32) = 0xBEEF0000;
    GuestRef<uint32_t>(ctx.r4.u32) = 0xBEEF0001;
}

// DWORD VdInitializeScalerCommandBuffer(8 scaler parameters, PDWORD dest)
// Fills the scaler commands with NOPs; returns the dword count.
PPC_FUNC(__imp__VdInitializeScalerCommandBuffer)
{
    constexpr uint32_t kDwords = 0x1CC / 4;
    constexpr uint32_t kType2Nop = 0x80000000;
    uint32_t dest = StackArgument(ctx, 8);
    for (uint32_t i = 0; i < kDwords; i++)
        GuestRef<uint32_t>(dest + i * 4) = kType2Nop;
    ctx.r3.u64 = kDwords;
}

// DWORD VdSwap(PDWORD ringBufferSpace, PVOID fetchConstant, ... 8 more)
// The game reserves 64 dwords in the ring buffer for the swap commands.
// Like Xenia, fill them with one private packet the command processor
// recognizes as a swap.
//
// The second argument is the front buffer's texture fetch constant (6 dwords):
// base address in dword 1 bits 12-31, width - 1 and height - 1 in dword 2
// (13 bits each). The packet carries base, width and height (Xenia's VdSwap).
PPC_FUNC(__imp__VdSwap)
{
    uint32_t buffer = ctx.r3.u32;
    uint32_t fetch = ctx.r4.u32;
    memset(GuestPtr<uint8_t>(buffer), 0, gpu::kSwapPacketDwords * 4);
    GuestRef<uint32_t>(buffer) = gpu::MakePacketType3(gpu::kOpcodeHostSwap, gpu::kSwapPacketDwords - 1);
    if (fetch != 0)
    {
        uint32_t word1 = GuestRef<uint32_t>(fetch + 4);
        uint32_t word2 = GuestRef<uint32_t>(fetch + 8);
        GuestRef<uint32_t>(buffer + 4) = word1 & 0xFFFFF000;
        GuestRef<uint32_t>(buffer + 8) = (word2 & 0x1FFF) + 1;
        GuestRef<uint32_t>(buffer + 12) = ((word2 >> 13) & 0x1FFF) + 1;
    }
    ctx.r3.u64 = 0;
}
