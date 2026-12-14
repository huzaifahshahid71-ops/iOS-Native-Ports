// The post chain's shader-equals-spec gate ($TTYD_REMAKE_DEFERRED_CHECK=1, as room_deferred.cpp's checkTap): at a
// few frames, a 17 x 17 block of texels around each of 16 points on a 4 x 4 grid is copied out of every target the
// post chain reads or writes (the screen fog, the depth of field, the bloom's sizes, the tone map with the vignette,
// the pre-HUD filter, FXAA), and every pass's output at the 16 points is recomputed on the CPU from its copied
// inputs with port/include/port/remake_post_math.h; one log line a term: "[rmdeferred] check: <term> N values,
// worst E, PASS|FAIL". Nothing runs, and nothing is allocated, without the variable.
#pragma once

#include <aurora/gfx.hpp>
#include <webgpu/webgpu_cpp.h>

#include <cstdint>

// the room light's uniform values the post chain's passes read (room_light.cpp's Uniforms, copied out)
struct RoomPostCheckU {
  float invProj[16]; // rows
  float viewport[4];
  float target[4];
  float misc[4];
  float hdrP[4];
  float toneA[4];
  float toneB[4];
  float bloomC[4];
  float bloomQ[4];
  float vig[4];
  float vigD[4];
  float post[20][4];
};

// the copied targets
enum RoomPostTap : int {
  kTapFogIn = 0, // the HDR frame before the screen fog
  kTapFogDepth,  // the depth the fog read
  kTapFogOut,    // the HDR frame after it
  kTapDofIn,     // the HDR frame before the depth of field
  kTapDofDepth,  // the depth it read
  kTapCoc,       // its coc pass
  kTapDofWork,   // its first blur (the work copy)
  kTapHdr,       // the HDR frame into the bloom and the tone map (after the depth of field)
  kTapMask,      // the bloom's no-bloom mask
  kTapDown0,     // the bloom's sizes 1/2 .. 1/16 before their blur (bright pass, then the sizes down)
  kTapBlur0 = kTapDown0 + 4, // the same sizes after their blur (each with the smaller combined)
  kTapSil = kTapBlur0 + 4,   // the silhouette fill the tone map lays
  kTapLin,                   // the tone map's frame
  kTapEnc,                   // the pre-HUD filter's frame
  kTapFxaa,                  // FXAA's output (its check pass: the same function into a float target)
  kTapSlots
};

// (any thread) the variable is set
bool roomPostCheckOn();
// (main thread, room_light.cpp's compose) this frame's values; the number the HDR task's payload carries (1..31,
// above its kPost* flags; 0: none)
uint8_t roomPostCheckNote(const RoomPostCheckU& u);
constexpr uint8_t kRoomPostFlagBits = 7; // (the payload byte's kPost* flags under the note)
// (render worker) the HDR task's start (the number its payload carries) and end; between them, roomPostCheckTap
// copies a target while this task is the one tapped
void roomPostCheckBegin(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd, uint8_t note);
bool roomPostCheckTapping();
void roomPostCheckTap(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd, int slot,
                      const wgpu::TextureView& src);
// (render worker) the passes this task drew: the fog (laid over or added), the depth of field, the bloom's first
// size and its count of sizes, FXAA on
void roomPostCheckFog(bool laid);
void roomPostCheckDof();
void roomPostCheckBloom(int first, int levels);
void roomPostCheckFxaa(bool on);
void roomPostCheckEnd(const wgpu::CommandEncoder& cmd);
