// H3_BINK_WATCH=<physical address>[,...]: after every call into the Bink
// library (hooks in bink_watch_hooks.cpp), checks the 8 bytes at each
// address and logs the innermost function whose call turned them all into
// 16 (luma black) or back, with its arguments and the hooked call stack.
#include "debug/bink_watch.h"
#include "config/env.h"
#include "memory.h"

#include <ppc_recomp_shared.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

namespace h3::binkwatch
{
    void Check(const char* when, size_t index);
    inline namespace detail
    {
        struct Spot
        {
            uint32_t physical;
            bool bad;
        };
        std::vector<Spot> g_spots = [] {
            std::vector<Spot> spots;
            for (const char* p = EnvString("H3_BINK_WATCH"); p && *p;)
            {
                char* end;
                spots.push_back({ uint32_t(strtoul(p, &end, 16)), false });
                p = *end == ',' ? end + 1 : nullptr;
            }
            return spots;
        }();
        struct Frame
        {
            size_t index;
            uint32_t args[8];
            uint32_t lr;
        };
        thread_local std::vector<Frame> t_stack;
        int g_reports = 0;
        uint32_t g_r1 = 0;  // sub_82715670's stack pointer at an instrumented store
    }

    void Check(const char* when, size_t index);

    void Enter(size_t index, PPCContext& ctx)
    {
        if (g_spots.empty())
            return;
        t_stack.push_back({ index, { ctx.r3.u32, ctx.r4.u32, ctx.r5.u32, ctx.r6.u32, ctx.r7.u32, ctx.r8.u32, ctx.r9.u32, ctx.r10.u32 }, uint32_t(ctx.lr) });
        Check("in the caller, just before entering (top frame, its lr = call site + 4)", index);
    }

    void Leave(size_t index)
    {
        if (g_spots.empty())
            return;
        Check("after", index);
        t_stack.pop_back();
    }

    void Check(const char* when, size_t index)
    {
        for (Spot& spot : g_spots)
        {
            const uint8_t* bytes = GuestPtr<uint8_t>(PhysicalToGuest(spot.physical));
            bool bad = true;
            for (int i = 0; i < 8; i++)
                bad = bad && bytes[i] == 16;
            if (bad != spot.bad && g_reports < 200)
            {
                g_reports++;
                fprintf(stderr, "[bink] %08X became %s %s sub_%08X:", spot.physical, bad ? "16s" : "other", when, kFunctions[index]);
                for (size_t i = t_stack.size(); i-- > 0;)
                {
                    const Frame& f = t_stack[i];
                    fprintf(stderr, "\n[bink]    sub_%08X(r3 %08X r4 %08X r5 %08X r6 %08X r7 %08X r8 %08X r9 %08X r10 %08X) lr %08X", kFunctions[f.index],
                        f.args[0], f.args[1], f.args[2], f.args[3], f.args[4], f.args[5], f.args[6], f.args[7], f.lr);
                }
                if (!t_stack.empty())
                {
                    const uint32_t* words = GuestPtr<uint32_t>(t_stack.back().args[0]);
                    fprintf(stderr, "\n[bink]    *r3:");
                    for (int i = 0; i < 16; i++)
                        fprintf(stderr, " %08X", __builtin_bswap32(words[i]));
                }
                // The plane decoder's bitstream (sub_82715670 r8..r9) and
                // what precedes it: bink_stream_<n>.bin.
                for (const Frame& f : t_stack)
                {
                    if (kFunctions[f.index] != 0x82715670 || f.args[6] <= f.args[5] || f.args[6] - f.args[5] > 0x100000)
                        continue;
                    char path[48];
                    snprintf(path, sizeof(path), "bink_stream_%d_%08X.bin", g_reports, f.args[5] - 0x8000);
                    if (FILE* file = fopen(path, "wb"))
                    {
                        fwrite(GuestPtr<uint8_t>(f.args[5] - 0x8000), 1, f.args[6] - f.args[5] + 0x8100, file);
                        fclose(file);
                    }
                }
                if (g_r1)
                {
                    // sub_82715670's colour bundle: cur 128(r1), end 132(r1), data 176(r1).
                    auto word = [](uint32_t a) { return __builtin_bswap32(*GuestPtr<uint32_t>(a)); };
                    uint32_t cur = word(g_r1 + 128), end = word(g_r1 + 132), data = word(g_r1 + 176);
                    fprintf(stderr, "\n[bink]    colours cur %08X end %08X data %08X (cur-data %d, end-data %d); bundle words:", cur, end, data,
                        int(cur - data), int(end - data));
                    for (int i = 0; i < 16; i++)
                        fprintf(stderr, " %08X", word(g_r1 + 128 + i * 4));
                    fprintf(stderr, "\n[bink]    data[0..48]:");
                    for (uint32_t i = 0; i < 48 && data; i++)
                        fprintf(stderr, " %u", *GuestPtr<uint8_t>(data + i));
                    fprintf(stderr, "\n[bink]    around cur:");
                    for (int i = -8; i < 8 && cur; i++)
                        fprintf(stderr, " %u", *GuestPtr<uint8_t>(cur + i));
                }
                fprintf(stderr, "\n[bink]    bytes %u %u %u %u %u %u %u %u\n", bytes[0], bytes[1], bytes[2], bytes[3], bytes[4], bytes[5], bytes[6], bytes[7]);
            }
            spot.bad = bad;
        }
    }
}

// Called after every store of an instrumented generated function (temporary
// debugging edit of the generated code): names the store that changed a spot.
void BinkStoreCheck(unsigned int address, unsigned int r1)
{
    if (h3::binkwatch::g_spots.empty())
        return;
    h3::binkwatch::g_r1 = r1;
    char when[48];
    snprintf(when, sizeof(when), "at the store at %08X, inside", address);
    h3::binkwatch::Check(when, h3::binkwatch::t_stack.empty() ? 0 : h3::binkwatch::t_stack.back().index);
}
