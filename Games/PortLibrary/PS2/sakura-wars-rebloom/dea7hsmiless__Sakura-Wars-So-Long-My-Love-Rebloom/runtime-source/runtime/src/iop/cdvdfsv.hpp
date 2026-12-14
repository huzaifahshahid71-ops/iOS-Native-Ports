#pragma once

#include <cstdint>

namespace ps2::iop::cdvdfsv {

// The film the game is streaming, as the disc sectors it asked for: `sector` is where the stream was
// last started or moved (sceCdStStart/StSeek, command 1 and 4), and `streaming` says whether it is
// being read. A film is a file on the disc, so its starting sector names it exactly, every run, no
// matter what the player did before: a steadier identity than any hash of its contents.
//
// Both are 0/false before the game streams anything.
void stream_position(std::uint32_t &sector, bool &streaming);

// Counts the times the stream was started or moved: a film beginning is a change here.
std::uint64_t stream_starts();

// The sector of the latest read the game asked for, and a count that moves with every read. Films
// are read from their own place on the disc, so this names one without depending on the read call.
void last_read(std::uint32_t &sector, std::uint64_t &starts);

}  // namespace ps2::iop::cdvdfsv
