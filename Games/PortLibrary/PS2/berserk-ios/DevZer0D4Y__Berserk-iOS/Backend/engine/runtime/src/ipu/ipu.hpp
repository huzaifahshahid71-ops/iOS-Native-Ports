#pragma once

#include <atomic>
#include <cstdint>

namespace ps2::state {
class Stream;
}

namespace ps2::ipu {

void state(ps2::state::Stream &s);

void reset();
std::uint32_t read32(std::uint32_t a);
void write32(std::uint32_t a, std::uint32_t v);
void write_fifo(const std::uint8_t *qword);
void read_fifo(std::uint8_t *qword);
void dma_started(int channel);
void stats();
// frame_count() + 1 of the last picture command, 0 before the first (films; gpu.cpp shows them 4:3 in a widescreen game)
extern std::atomic<std::uint64_t> g_picture_frame;

}
