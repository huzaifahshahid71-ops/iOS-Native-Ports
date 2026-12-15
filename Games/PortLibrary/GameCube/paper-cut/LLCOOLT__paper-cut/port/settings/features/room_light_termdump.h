// (tests) the room light pass's side of the term dump (port/include/port/remake_termdump.h): its shader taps and the
// per-pixel readback, for room_light.cpp
#ifndef PORT_ROOM_LIGHT_TERMDUMP_H
#define PORT_ROOM_LIGHT_TERMDUMP_H

#include <webgpu/webgpu_cpp.h>

#include <cstdint>
#include <string>

// the WGSL appended to the light pass's shader: the taps' store (td(slot, value) in shade()) and the dump's entry
const char* portRoomLightTermWgsl();
// (render worker, the HDR frame's encoder task, right after its light pass) on the dump frame: the pass drawn again
// with the taps into float targets, read back and written (a few frames later) as the dump's files
void portRoomLightTermTap(const wgpu::Device& dev, const wgpu::CommandEncoder& cmd, const wgpu::BindGroup& group,
                          uint32_t width, uint32_t height);
// (room_light.cpp, main thread) the light pass's bind group layout and its shader's whole source
void portRoomLightTermShared(const wgpu::Device& dev, wgpu::BindGroupLayout* layout, std::string* wgsl);

#endif
