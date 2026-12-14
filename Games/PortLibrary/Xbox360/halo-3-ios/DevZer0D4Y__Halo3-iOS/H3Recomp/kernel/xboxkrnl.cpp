// xboxkrnl.exe exports. Each PPC_FUNC(__imp__Name) defined here overrides the
// generated weak stub of the same name. Xenia's src/xenia/kernel/xboxkrnl/ is
// the reference for what each export is expected to do.
//
// Arguments arrive in r3..r10 and the result goes in r3.

#include <ppc_recomp_shared.h>

#include "imports.h"
#include "config/env.h"
#include "module.h"
#include "../memory.h"

#include <algorithm>
#include <cctype>
#include <string>
#include <utility>

#ifdef __APPLE__
#include <CoreFoundation/CoreFoundation.h>
#endif
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <thread>

using namespace h3;
using namespace h3::kernel;

// void DbgPrint(const char* format, ...)
// Prints the raw format string only; enough to see what the game is saying.
PPC_FUNC(__imp__DbgPrint)
{
    fprintf(stderr, "[guest] %s", GuestPtr<const char>(ctx.r3.u32));
    ctx.r3.u64 = 0;
}

// void HalReturnToFirmware(FIRMWARE_REENTRY routine)
// How a title exits. The CRT also lands here on fatal startup errors.
PPC_FUNC(__imp__HalReturnToFirmware)
{
    GuestFatal("HalReturnToFirmware", ctx);
}

// void KeBugCheck(ULONG code)
PPC_FUNC(__imp__KeBugCheck)
{
    GuestFatal("KeBugCheck", ctx);
}

// void KeBugCheckEx(ULONG code, ULONG_PTR p1, ULONG_PTR p2, ULONG_PTR p3, ULONG_PTR p4)
PPC_FUNC(__imp__KeBugCheckEx)
{
    GuestFatal("KeBugCheckEx", ctx);
}

// ULONG KeGetCurrentProcessType()
PPC_FUNC(__imp__KeGetCurrentProcessType)
{
    constexpr uint32_t kProcessTypeUser = 1;
    ctx.r3.u64 = kProcessTypeUser;
}

// BOOL XexCheckExecutablePrivilege(ULONG privilege)
// The privilege is a bit index into the XEX system flags.
PPC_FUNC(__imp__XexCheckExecutablePrivilege)
{
    uint32_t privilege = ctx.r3.u32;
    ctx.r3.u64 = privilege < 32 ? (g_module.systemFlags >> privilege) & 1 : 0;
}

// void KeQuerySystemTime(PLARGE_INTEGER time)
// FILETIME: 100 ns intervals since 1601-01-01.
PPC_FUNC(__imp__KeQuerySystemTime)
{
    constexpr uint64_t kUnixEpochAsFileTime = 116444736000000000ull;
    auto now = std::chrono::system_clock::now().time_since_epoch();
    uint64_t fileTime = kUnixEpochAsFileTime + std::chrono::duration_cast<std::chrono::nanoseconds>(now).count() / 100;
    if (ctx.r3.u32 != 0)
        GuestRef<uint64_t>(ctx.r3.u32) = fileTime;
}

// LONGLONG KeQueryPerformanceFrequency()
// XenonRecomp compiles mftb to the host's __rdtsc(), so the frequency the
// game divides by has to be the host TSC's, not the 360's 50 MHz time base.
PPC_FUNC(__imp__KeQueryPerformanceFrequency)
{
    static const uint64_t frequency = []
    {
        auto start = std::chrono::steady_clock::now();
        uint64_t ticks = __rdtsc();
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        uint64_t elapsedTicks = __rdtsc() - ticks;
        double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
        return uint64_t(elapsedTicks / seconds);
    }();
    ctx.r3.u64 = frequency;
}

namespace
{
    // XC_LANGUAGE_* of a language code ("it", "it-IT", "zh-Hant-TW"), for
    // the languages Halo 3 has text for; 0 for the rest.
    uint32_t XboxLanguage(std::string code)
    {
        for (char& c : code)
            c = char(std::tolower((unsigned char)c));
        std::string base = code.substr(0, code.find_first_of("-_"));
        static const std::pair<const char*, uint32_t> kLanguages[] = {
            { "en", 1 }, { "ja", 2 }, { "de", 3 }, { "fr", 4 }, { "es", 5 }, { "it", 6 }, { "ko", 7 },
        };
        for (const auto& [name, id] : kLanguages)
            if (base == name)
                return id;
        // Traditional Chinese only (Taiwan, Hong Kong, Macau scripts).
        if (base == "zh" && (code.find("hant") != std::string::npos || code.find("tw") != std::string::npos ||
                                code.find("hk") != std::string::npos || code.find("mo") != std::string::npos))
            return 8;
        return 0;
    }

}

namespace h3::kernel
{
    // The console language: H3_LANGUAGE (an XC_LANGUAGE number or a code
    // like "it"), else the device's first preferred language Halo 3 has,
    // else English.
    uint32_t ConsoleLanguage()
    {
        static const uint32_t language = []
        {
            if (const char* value = EnvString("H3_LANGUAGE"))
            {
                uint32_t id = std::isdigit((unsigned char)value[0]) ? uint32_t(std::strtoul(value, nullptr, 0)) : XboxLanguage(value);
                if (id >= 1 && id <= 12)
                {
                    fprintf(stderr, "[kernel] language %u (H3_LANGUAGE)\n", id);
                    return id;
                }
            }
#ifdef __APPLE__
            if (CFArrayRef preferred = CFLocaleCopyPreferredLanguages())
            {
                uint32_t found = 0;
                for (CFIndex i = 0; i < CFArrayGetCount(preferred) && !found; i++)
                {
                    char code[64];
                    auto name = (CFStringRef)CFArrayGetValueAtIndex(preferred, i);
                    if (CFStringGetCString(name, code, sizeof(code), kCFStringEncodingUTF8) && (found = XboxLanguage(code)))
                        fprintf(stderr, "[kernel] language %u (device language %s)\n", found, code);
                }
                CFRelease(preferred);
                if (found)
                    return found;
            }
#endif
            fprintf(stderr, "[kernel] language 1 (English)\n");
            return 1u;
        }();
        return language;
    }
}

namespace h3::kernel
{
    // The console's country (XCONFIG setting 14, an XONLINE_COUNTRY code):
    // H3_COUNTRY (a number), else the device's region, else the United
    // States. Halo 3 turns it into its locale (XGetLocale); the codes below
    // are the ones its own country -> locale table lists (decoded from
    // sub_8259F110), so every one of them maps to a real locale.
    uint32_t ConsoleCountry()
    {
        static const uint32_t country = []
        {
            if (const char* value = EnvString("H3_COUNTRY"))
                return uint32_t(std::strtoul(value, nullptr, 0));
            static const std::pair<const char*, uint32_t> kCountries[] = {
                { "AT", 5 }, { "AU", 6 }, { "BE", 8 }, { "BR", 13 }, { "CA", 16 }, { "CH", 18 }, { "CL", 19 },
                { "CN", 20 }, { "CO", 21 }, { "CZ", 23 }, { "DE", 24 }, { "DK", 25 }, { "ES", 31 }, { "FI", 32 },
                { "FR", 34 }, { "GB", 35 }, { "GR", 37 }, { "HK", 39 }, { "HU", 42 }, { "IE", 44 }, { "IN", 46 },
                { "IT", 50 }, { "JP", 53 }, { "KR", 56 }, { "MX", 71 }, { "NL", 74 }, { "NO", 75 }, { "NZ", 76 },
                { "PL", 82 }, { "PT", 84 }, { "RU", 88 }, { "SE", 90 }, { "SG", 91 }, { "SK", 93 }, { "TW", 101 },
                { "US", 103 }, { "ZA", 109 },
            };
            std::string code;
#ifdef __APPLE__
            if (CFLocaleRef locale = CFLocaleCopyCurrent())
            {
                if (auto name = (CFStringRef)CFLocaleGetValue(locale, kCFLocaleCountryCode))
                {
                    char text[16];
                    if (CFStringGetCString(name, text, sizeof(text), kCFStringEncodingUTF8))
                        code = text;
                }
                CFRelease(locale);
            }
#endif
            for (const auto& [iso, id] : kCountries)
                if (code == iso)
                {
                    fprintf(stderr, "[kernel] country %u (device region %s)\n", id, iso);
                    return id;
                }
            fprintf(stderr, "[kernel] country 103 (United States; device region %s)\n", code.empty() ? "unknown" : code.c_str());
            return 103u;
        }();
        return country;
    }
}

// DWORD XGetLanguage(): what Halo 3 asks for its text and voice language.
PPC_FUNC(__imp__XGetLanguage)
{
    ctx.r3.u64 = ConsoleLanguage();
}

// NTSTATUS ExGetXConfigSetting(WORD category, WORD setting, PVOID buffer, WORD bufferSize, PWORD requiredSize)
// Console settings: the device's language and country (ConsoleLanguage,
// ConsoleCountry), no parental limits. Anything else reads as zeros of the
// requested size.
PPC_FUNC(__imp__ExGetXConfigSetting)
{
    uint32_t category = ctx.r3.u32 & 0xFFFF, setting = ctx.r4.u32 & 0xFFFF;
    uint32_t buffer = ctx.r5.u32, bufferSize = ctx.r6.u32 & 0xFFFF, requiredSize = ctx.r7.u32;
    static const bool log = EnvFlag("H3_LOG_XCONFIG");
    uint32_t value = 0, size = 4;
    if (category == 3)  // XCONFIG_USER_CATEGORY
    {
        switch (setting)
        {
        case 0x09: value = ConsoleLanguage(); break;  // language
        case 0x0A: value = 0x00040000; break; // video flags: widescreen
        case 0x0C: value = 0x40; break;       // retail flags (as Xenia)
        case 0x0E: value = ConsoleCountry(), size = 1; break;  // country
        default: break;
        }
    }
    if (log)
        fprintf(stderr, "[kernel] ExGetXConfigSetting category %u setting %u (%u bytes)\n", category, setting, bufferSize);
    if (requiredSize != 0)
        GuestRef<uint16_t>(requiredSize) = uint16_t(bufferSize ? std::min(bufferSize, size) : size);
    if (buffer != 0 && bufferSize != 0)
    {
        memset(GuestPtr<uint8_t>(buffer), 0, bufferSize);
        if (size == 1)
            *GuestPtr<uint8_t>(buffer) = uint8_t(value);
        else if (bufferSize >= 4)
            GuestRef<uint32_t>(buffer) = value;
    }
    ctx.r3.u64 = kStatusSuccess;
}
