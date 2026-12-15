// Checks the hash primitive the pack code uses, on data whose answer is known.
//
// If XXH3_64bits over a 256-byte block does not produce a full 64-bit value here, then the
// leading zeros in the probe output are a bug in how it is called, not a property of the data.
#define XXH_INLINE_ALL
#include "xxhash.h"

#include <cstdint>
#include <cstdio>
#include <vector>

int main() {
    // A buffer with varied content, 256 bytes.
    std::vector<std::uint8_t> block(256);
    for (std::size_t i = 0; i < block.size(); ++i) block[i] = static_cast<std::uint8_t>((i * 37 + 11) & 0xFF);

    const std::uint64_t one_shot = XXH3_64bits(block.data(), block.size());
    std::printf("one-shot       : %016llx\n", static_cast<unsigned long long>(one_shot));

    XXH3_state_t st;
    XXH3_64bits_reset(&st);
    XXH3_64bits_update(&st, block.data(), block.size());
    const std::uint64_t streamed = XXH3_64bits_digest(&st);
    std::printf("reset/update   : %016llx\n", static_cast<unsigned long long>(streamed));

    // The shape the pack code uses: many 256-byte blocks fed one after another.
    XXH3_state_t st2;
    XXH3_64bits_reset(&st2);
    for (int i = 0; i < 8; ++i) XXH3_64bits_update(&st2, block.data(), 256);
    const std::uint64_t many = XXH3_64bits_digest(&st2);
    std::printf("8 x 256 blocks : %016llx\n", static_cast<unsigned long long>(many));

    std::vector<std::uint8_t> joined;
    for (int i = 0; i < 8; ++i) joined.insert(joined.end(), block.begin(), block.end());
    std::printf("same, one-shot : %016llx\n",
                static_cast<unsigned long long>(XXH3_64bits(joined.data(), joined.size())));

    const bool ok = (one_shot == streamed) && (many == XXH3_64bits(joined.data(), joined.size()));
    const bool full = (one_shot >> 32) != 0;
    std::printf("\nstreaming matches one-shot: %s\n", ok ? "yes" : "NO");
    std::printf("value uses all 64 bits    : %s\n", full ? "yes" : "NO");
    return (ok && full) ? 0 : 1;
}
