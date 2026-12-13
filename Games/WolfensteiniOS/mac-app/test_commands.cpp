// Console commands for the macOS build only; the iOS app does not contain them.
//
// The retail executable still has the engine's command system (map, god, give, ...), though
// it has no console to type into. "cmd <text>" in the input script (input_script.cpp) queues a line
// here, so every campaign map can be loaded, checked and have its shaders recorded without playing
// the story to its end.
//
// Addresses belong to default.xex 0.0.0.1 (title 415607DE, media 614BF7F6).

#include "wolfenstein_pch.h"

#include <cstdio>
#include <cstring>
#include <iterator>
#include <mutex>
#include <string>
#include <vector>

namespace {
std::mutex g_lock;
std::vector<std::string> g_commands;
thread_local bool g_teleporting = false;
thread_local bool g_echo = false;  // a queued command is running on this thread

uint32_t LoadWord(const uint8_t* base, uint32_t address) {
  uint32_t value;
  std::memcpy(&value, base + address, sizeof(value));
  return __builtin_bswap32(value);
}

// printf for guest arguments: r5 to r10 hold the first six, 64 bits each, doubles included.
std::string Format(const PPCContext& ctx, const uint8_t* base) {
  const uint64_t given[] = {ctx.r5.u64, ctx.r6.u64, ctx.r7.u64,
                            ctx.r8.u64, ctx.r9.u64, ctx.r10.u64};
  size_t next = 0;
  std::string out;
  const char* f = reinterpret_cast<const char*>(base + ctx.r4.u32);
  while (*f && out.size() < 2000) {
    if (*f != '%' || f[1] == '%') {
      out += *f;
      f += *f == '%' ? 2 : 1;
      continue;
    }
    std::string spec(1, *f++);
    while (*f && std::strchr("-+ #0123456789.", *f)) spec += *f++;
    while (*f == 'l' || *f == 'h' || *f == 'I') ++f;
    const char kind = *f ? *f++ : 0;
    if (next >= std::size(given)) {
      out += '?';
      continue;
    }
    const uint64_t value = given[next++];
    char text[512];
    if (kind == 's') {
      const uint32_t at = static_cast<uint32_t>(value);
      std::snprintf(text, sizeof(text), (spec + 's').c_str(),
                    at >= 0x1000 ? reinterpret_cast<const char*>(base + at) : "(null)");
    } else if (std::strchr("fgeEG", kind)) {
      double number;
      std::memcpy(&number, &value, sizeof(number));
      std::snprintf(text, sizeof(text), (spec + kind).c_str(), number);
    } else {
      std::snprintf(text, sizeof(text), (spec + (kind ? kind : 'd')).c_str(),
                    static_cast<int>(value));
    }
    out += text;
  }
  return out;
}
}  // namespace

// The retail engine's Printf is an empty function, which it shares with every other empty function.
// Calls on the idCommon object made while a queued command runs are that command's output.
REX_HOOK_RAW(sub_82915118) {
  if (g_echo && ctx.r3.u32 && ctx.r3.u32 == LoadWord(base, 0x82C841CC) && ctx.r4.u32 >= 0x82000000) {
    std::fprintf(stderr, "console: %s", Format(ctx, base).c_str());
  }
}

// idEntity::Bind(this, master, orientated). The teleport command ends by attaching the player to the
// destination, which would hold them there.
REX_EXTERN(__imp__sub_82755B00);
REX_HOOK_RAW(sub_82755B00) {
  if (!g_teleporting) __imp__sub_82755B00(ctx, base);
}

void RunConsoleCommand(const std::string& text) {
  std::lock_guard lock(g_lock);
  g_commands.push_back(text);
}

REX_EXTERN(sub_8281A7D0);  // teleport <entity>
REX_EXTERN(sub_82729DD8);  // idGameLocal::GetLocalPlayer(this)
REX_EXTERN(sub_827296C8);  // idEntityPtr::operator=(this, entity)
REX_EXTERN(sub_8222B500);  // idCmdSystem::BufferCommandText(this, when, text)

// idCmdSystem::ExecuteCommandBuffer, which the main loop calls every frame: queued lines go to the
// end of the engine's own buffer first, with the caller's registers put back afterwards.
REX_EXTERN(__imp__sub_8222B598);
REX_HOOK_RAW(sub_8222B598) {
  std::vector<std::string> commands;
  {
    std::lock_guard lock(g_lock);
    commands.swap(g_commands);
  }
  for (const std::string& command : commands) {
    const std::string line = command.substr(0, 900) + "\n";
    const PPCContext saved = ctx;
    ctx.r1.u64 -= 1280;
    const uint32_t text = ctx.r1.u32 + 256;
    std::memcpy(base + text, line.c_str(), line.size() + 1);
    // The executable has the code of this command, but the retail table leaves it out. It takes an
    // idCmdArgs: the number of words, then a pointer to each.
    if (command.rfind("teleport ", 0) == 0) {
      const uint32_t args = ctx.r1.u32 + 128;
      const uint32_t words[] = {__builtin_bswap32(2), __builtin_bswap32(text),
                                __builtin_bswap32(text + 9)};
      std::memcpy(base + args, words, sizeof(words));
      base[text + 8] = 0;
      base[text + line.size() - 1] = 0;
      ctx.r3.u64 = args;
      g_echo = true;
      g_teleporting = true;
      sub_8281A7D0(ctx, base);
      g_teleporting = false;
      // Clear the player's teleportEntity, as a teleporter's exit event would.
      ctx.r3.u64 = 0x82EF5B00;
      sub_82729DD8(ctx, base);
      if (ctx.r3.u32) {
        ctx.r3.u64 = ctx.r3.u32 + 8368;
        ctx.r4.u64 = 0;
        sub_827296C8(ctx, base);
      }
      ctx = saved;
      std::fprintf(stderr, "test command: %s\n", command.c_str());
      continue;
    }
    ctx.r4.u64 = 2;  // append
    ctx.r5.u64 = text;
    sub_8222B500(ctx, base);
    ctx = saved;
    std::fprintf(stderr, "test command: %s\n", command.c_str());
  }
  g_echo = !commands.empty();
  __imp__sub_8222B598(ctx, base);
  g_echo = false;
}
