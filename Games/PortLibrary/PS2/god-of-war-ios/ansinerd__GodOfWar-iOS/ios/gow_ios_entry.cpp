#include "ios_host.h"
#include "ps2_runtime.h"
#include "runtime/ps2_pad.h"
#include "ps2x/iop/disc_source.h"

#include <cctype>
#include <csignal>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <execinfo.h>
#include <fcntl.h>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <unistd.h>
#include <vector>

namespace
{
    std::string g_perfLogPath;

    bool endsWithPs2CaseInsensitive(const std::string &name)
    {
        if (name.size() < 4) return false;
        const size_t n = name.size();
        return name[n - 4] == '.' &&
               (name[n - 3] == 'p' || name[n - 3] == 'P') &&
               (name[n - 2] == 's' || name[n - 2] == 'S') &&
               name[n - 1] == '2';
    }

    bool equalsIgnoreCase(const std::string &a, const char *b)
    {
        const size_t len = std::strlen(b);
        if (a.size() != len) return false;
        for (size_t i = 0; i < len; ++i)
        {
            if (std::tolower(static_cast<unsigned char>(a[i])) !=
                std::tolower(static_cast<unsigned char>(b[i])))
                return false;
        }
        return true;
    }

    bool isNonEmptyFile(const std::filesystem::path &p)
    {
        std::error_code ec;
        return std::filesystem::is_regular_file(p, ec) &&
               std::filesystem::file_size(p, ec) > 0;
    }

    std::filesystem::path findFirstPs2InDir(const std::filesystem::path &dir, const char *excludeName)
    {
        std::error_code ec;
        if (!std::filesystem::is_directory(dir, ec)) return {};
        for (const auto &entry : std::filesystem::directory_iterator(dir, ec))
        {
            if (!entry.is_regular_file(ec)) continue;
            const std::string name = entry.path().filename().string();
            if (excludeName && equalsIgnoreCase(name, excludeName)) continue;
            if (endsWithPs2CaseInsensitive(name) && entry.file_size(ec) > 0)
                return entry.path();
        }
        return {};
    }

    std::filesystem::path resolveMemoryCardSlot(const std::filesystem::path &user,
                                                const std::filesystem::path &cache,
                                                const char *cardName,
                                                bool createDefaultInDocuments)
    {
        std::error_code ec;
        const std::filesystem::path docCard = user / cardName;
        if (isNonEmptyFile(docCard))
            return docCard;

        const std::filesystem::path mc0Card = user / "mc0" / cardName;
        if (isNonEmptyFile(mc0Card))
            return mc0Card;

        const std::filesystem::path legacyCacheCard = cache / cardName;
        if (isNonEmptyFile(legacyCacheCard))
        {
            std::filesystem::rename(legacyCacheCard, docCard, ec);
            if (!ec && isNonEmptyFile(docCard))
            {
                ps2_ios_perf_log("[ios] migrated memory card %s -> %s\n",
                                 legacyCacheCard.c_str(), docCard.c_str());
                return docCard;
            }
            ec.clear();
            std::filesystem::copy_file(legacyCacheCard, docCard,
                                       std::filesystem::copy_options::overwrite_existing, ec);
            if (!ec && isNonEmptyFile(docCard))
            {
                ps2_ios_perf_log("[ios] copied memory card %s -> %s\n",
                                 legacyCacheCard.c_str(), docCard.c_str());
                return docCard;
            }
            return legacyCacheCard;
        }

        if (createDefaultInDocuments)
        {
            if (auto found = findFirstPs2InDir(user / "mc0", "Mcd002.ps2"); !found.empty())
                return found;
            if (auto found = findFirstPs2InDir(user, "Mcd002.ps2"); !found.empty())
                return found;

            // Warn in Performance.log if user copied a PCSX2 Folder Memory Card directory instead of .ps2 image.
            if (std::filesystem::is_directory(user / "mc0", ec))
            {
                for (const auto &entry : std::filesystem::directory_iterator(user / "mc0", ec))
                {
                    if (entry.is_directory(ec))
                    {
                        ps2_ios_perf_log("[ios] warning: ignoring folder '%s' in mc0/; only raw PCSX2 .ps2 memory card files (e.g. Mcd001.ps2) are supported\n",
                                         entry.path().filename().string().c_str());
                        break;
                    }
                }
            }
            return docCard;
        }
        return {};
    }

    void configureIosMemoryCards(const std::filesystem::path &user, const std::filesystem::path &cache)
    {
        const std::filesystem::path mc0 = resolveMemoryCardSlot(user, cache, "Mcd001.ps2", true);
        if (!mc0.empty())
        {
            setenv("GOW_MC0", mc0.string().c_str(), 1);
            ps2_ios_perf_log("[ios] memory card slot 1 (GOW_MC0): %s (exists=%d)\n",
                             mc0.c_str(), isNonEmptyFile(mc0) ? 1 : 0);
        }

        const std::filesystem::path mc1 = resolveMemoryCardSlot(user, cache, "Mcd002.ps2", false);
        if (!mc1.empty())
        {
            setenv("GOW_MC1", mc1.string().c_str(), 1);
            ps2_ios_perf_log("[ios] memory card slot 2 (GOW_MC1): %s (exists=%d)\n",
                             mc1.c_str(), isNonEmptyFile(mc1) ? 1 : 0);
        }
    }

    void iosCrashHandler(int sig, siginfo_t *info, void *)
    {
        if (!g_perfLogPath.empty())
        {
            int fd = ::open(g_perfLogPath.c_str(), O_WRONLY | O_CREAT | O_APPEND, 0644);
            if (fd >= 0)
            {
                char msg[256];
                int n = std::snprintf(msg, sizeof(msg), "\n[CRASH] signal=%d addr=%p\n",
                                      sig, info ? info->si_addr : nullptr);
                if (n > 0) ::write(fd, msg, static_cast<size_t>(n));
                void *frames[48];
                int count = ::backtrace(frames, 48);
                ::backtrace_symbols_fd(frames, count, fd);
                ::fsync(fd);
                ::close(fd);
            }
        }
        // SA_RESETHAND restored the default action. Deliver the signal again so
        // iPadOS can capture the terminating thread and binary UUID in its report.
        ::raise(sig);
    }

    void installIosCrashHandlers(const std::filesystem::path &userDir)
    {
        g_perfLogPath = (userDir / "Performance.log").string();
        struct sigaction sa{};
        sa.sa_sigaction = iosCrashHandler;
        sigemptyset(&sa.sa_mask);
        sa.sa_flags = SA_SIGINFO | SA_RESETHAND;
        sigaction(SIGSEGV, &sa, nullptr);
        sigaction(SIGBUS, &sa, nullptr);
        sigaction(SIGABRT, &sa, nullptr);
        sigaction(SIGILL, &sa, nullptr);
        std::set_terminate([]() {
            ps2_ios_perf_log("\n[CRASH] std::terminate called\n");
            void *frames[48];
            int count = ::backtrace(frames, 48);
            int fd = ::open(g_perfLogPath.c_str(), O_WRONLY | O_CREAT | O_APPEND, 0644);
            if (fd >= 0)
            {
                ::backtrace_symbols_fd(frames, count, fd);
                ::fsync(fd);
                ::close(fd);
            }
            std::abort();
        });
    }

    bool extractDiscFile(ps2x::iop::DiscSource &disc, const char *guestPath, const std::filesystem::path &outPath)
    {
        auto file = disc.findFile(guestPath);
        if (!file || file->directory || !file->size)
            return false;
        std::error_code ec;
        std::filesystem::create_directories(outPath.parent_path(), ec);
        if (ec)
            return false;
        auto temp = outPath;
        temp += ".tmp";
        std::ofstream out(temp, std::ios::binary);
        if (!out)
            return false;
        constexpr uint32_t kChunk = 256u * 1024u;
        std::vector<uint8_t> buf(kChunk);
        uint32_t remaining = file->size;
        uint32_t lsn = file->lsn;
        while (remaining > 0u)
        {
            const uint32_t toRead = std::min(remaining, kChunk);
            const uint32_t sectors = (toRead + ps2x::iop::DiscSource::kSectorSize - 1u) / ps2x::iop::DiscSource::kSectorSize;
            if (!disc.readSectors(lsn, sectors, buf.data()) ||
                !out.write(reinterpret_cast<const char *>(buf.data()), toRead))
                break;
            remaining -= toRead;
            lsn += sectors;
        }
        out.close();
        if (remaining == 0 && out) {
            std::filesystem::rename(temp, outPath, ec);
            if (!ec) return true;
        }
        std::filesystem::remove(temp, ec);
        return false;
    }

    bool extractBootFilesFromIso(const std::filesystem::path &isoPath, const std::filesystem::path &cacheDir)
    {
        const std::filesystem::path outElf = cacheDir / "SCUS_973.99";
        static constexpr const char *kIrxFiles[] = {
            "sio2man.irx", "dbcman.irx", "sio2d.irx", "mc2_d.irx",
            "ds2u_d.irx", "libsd.irx", "989nomid.irx", "smpd_iop.irx"
        };
        auto disc = ps2x::iop::DiscSource::openImage(isoPath);
        if (!disc)
        {
            ps2_ios_perf_log("[ios] Failed to open ISO: %s\n", isoPath.c_str());
            return false;
        }
        if (!extractDiscFile(*disc, "cdrom0:\\SCUS_973.99;1", outElf))
        {
            ps2_ios_perf_log("[ios] Could not extract SCUS_973.99 from %s\n", isoPath.c_str());
            return false;
        }
        for (const char *name : kIrxFiles)
        {
            const std::string rootGuest = std::string("cdrom0:\\") + name + ";1";
            const std::string subGuest = std::string("cdrom0:\\IOP_MOD\\") + name + ";1";
            const auto outSub = cacheDir / "IOP_MOD" / name;
            if (!extractDiscFile(*disc, rootGuest.c_str(), outSub) &&
                !extractDiscFile(*disc, subGuest.c_str(), outSub))
            {
                ps2_ios_perf_log("[ios] Failed to extract required module %s\n", name);
                return false;
            }
        }
        return true;
    }
}

bool PSPadBackend::readState(int port, int /*slot*/, uint8_t *data, size_t size)
{
    if (!data || size < 32u)
        return false;

    std::memset(data, 0, 32);
    data[0] = 0x01;
    data[1] = 0x73; // DualShock 2 analog

    uint16_t pressed = 0u;
    uint8_t lx = 128u, ly = 128u, rx = 128u, ry = 128u;
    uint8_t pressure[12]{};
    ps2_ios_read_pad(port, &pressed, &lx, &ly, &rx, &ry, pressure);

    const uint16_t btns = static_cast<uint16_t>(~pressed);
    data[2] = static_cast<uint8_t>(btns & 0xFFu);
    data[3] = static_cast<uint8_t>((btns >> 8u) & 0xFFu);
    data[4] = rx;
    data[5] = ry;
    data[6] = lx;
    data[7] = ly;
    std::memcpy(data + 8, pressure, 12);
    return true;
}

void PSPadBackend::setActuators(int /*port*/, bool small, uint8_t large)
{
    ps2_ios_set_rumble(small, large);
}

extern "C" int gow_ios_main(const char *isoPath, const char *userDir, const char *cacheDir)
{
    if (!isoPath || !userDir || !cacheDir)
        return 1;

    std::error_code ec;
    const std::filesystem::path iso(isoPath);
    const std::filesystem::path user(userDir);
    const std::filesystem::path cache(cacheDir);
    installIosCrashHandlers(user);
    const std::filesystem::path elfPath = cache / "SCUS_973.99";

    if (!extractBootFilesFromIso(iso, cache))
        return 1;

    std::filesystem::create_directories(user / "mc0", ec);
    configureIosMemoryCards(user, cache);

    setenv("PS2X_GS_WORKER", "1", 1);

    PS2Runtime runtime;
    if (!runtime.initialize("God of War"))
    {
        ps2_ios_perf_log("[ios] Failed to initialize PS2Runtime\n");
        return 2;
    }

    if (!runtime.loadELF(elfPath.string()))
    {
        ps2_ios_perf_log("[ios] Failed to loadELF: %s\n", elfPath.c_str());
        return 3;
    }

    PS2Runtime::IoPaths paths = PS2Runtime::getIoPaths();
    paths.cdImage = iso;
    paths.hostRoot = user;
    paths.mcRoot = user / "mc0";
    PS2Runtime::setIoPaths(paths);

    ps2_ios_perf_log("[ios] Booting God of War (SCUS_973.99) from %s\n", isoPath);
    runtime.run();
    return 0;
}
