// Engine commands for the macOS build only; the iOS app does not contain them.
//
// "cmd <text>" in the input script (input_script.cpp) queues a command here, which the main thread
// runs when it next reads the controllers, once per frame:
//
//   trace on|off                print each message the engine sends, the first few times it is seen
//   where                       print the level being played and the story's nodes
//   node <n>                    go to a story node, as when the mission before it ends
//   level <hash>                go to a level (hexadecimal hash of its name)
//   dump <path> <start> <end>   write guest memory to a file (hexadecimal addresses)
//
// Addresses belong to default.xex 0.0.0.2 (title 41560905, media 65642734).

#include "tasm2_pch.h"

#include <atomic>
#include <cstdio>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace {
std::mutex g_lock;
std::vector<std::string> g_commands;

std::atomic<bool> g_trace = false;
std::unordered_map<uint64_t, int> g_seen;

bool Readable(uint32_t address) {
  return (address >= 0x40000000 && address < 0x80000000) ||
         (address >= 0x82000000 && address < 0x84000000) ||
         (address >= 0xA0000000 && address < 0xC0000000) || address >= 0xE0000000;
}

void Trace(const char* how, PPCContext& ctx, uint8_t* base) {
  if (!g_trace) return;
  std::lock_guard lock(g_lock);
  int& count = g_seen[(uint64_t{static_cast<uint8_t>(how[0])} << 40) ^ ctx.r5.u32 ^
                      (uint64_t{how[0] == '0' ? 0 : ctx.r4.u32} << 8)];
  if (++count > 3) return;
  std::fprintf(stderr, "message %s lr %08X: %08X %08X %08X %08X %08X", how,
               static_cast<uint32_t>(ctx.lr), ctx.r3.u32, ctx.r4.u32, ctx.r5.u32, ctx.r6.u32,
               ctx.r7.u32);
  for (const uint32_t at : {ctx.r5.u32, ctx.r6.u32}) {
    if (Readable(at) && at % 4 == 0 && (how[0] != '0' || at == ctx.r6.u32)) {
      std::fprintf(stderr, " [%08X %08X %08X %08X]", REX_LOAD_U32(at), REX_LOAD_U32(at + 4),
                   REX_LOAD_U32(at + 8), REX_LOAD_U32(at + 12));
    }
  }
  std::fprintf(stderr, "\n");
}

void Dump(uint8_t* base, const char* path, uint32_t start, uint32_t end) {
  std::FILE* file = std::fopen(path, "wb");
  if (!file) return;
  // The host maps guest addresses from 0xE0000000 one page further on.
  std::fwrite(base + start + (start >= 0xE0000000 ? 0x1000 : 0), 1, end - start, file);
  std::fclose(file);
  std::fprintf(stderr, "test command: %08X to %08X saved\n", start, end);
}
}  // namespace

void RunEngineCommand(const std::string& text) {
  std::lock_guard lock(g_lock);
  if (text == "trace on" || text == "trace off") {
    g_seen.clear();
    g_trace = text == "trace on";
    return;
  }
  g_commands.push_back(text);
}

REX_EXTERN(sub_8220B7D0);  // asks the level manager for a level: (level, -1, 1, -1)
REX_EXTERN(sub_8245E950);  // moves the story to a node, returns its level: (flow, node hash)

// The FlowManager object keeps the story's position at +32.
uint32_t g_flow_manager = 0;
REX_EXTERN(__imp__sub_826C0668);
REX_HOOK_RAW(sub_826C0668) {
  g_flow_manager = ctx.r3.u32;
  __imp__sub_826C0668(ctx, base);
}

uint32_t CurrentLevel(uint8_t* base) {
  const uint32_t manager = REX_LOAD_U32(0x82E81380);
  return manager ? REX_LOAD_U32(manager + 32) : 0;
}

void GoToLevel(PPCContext& ctx, uint8_t* base, uint32_t level) {
  const PPCContext saved = ctx;
  ctx.r1.u64 -= 512;
  ctx.r3.u64 = level;
  ctx.r4.s64 = -1;
  ctx.r5.u64 = 1;
  ctx.r6.s64 = -1;
  sub_8220B7D0(ctx, base);
  ctx = saved;
  std::fprintf(stderr, "test command: level %08X, from %08X\n", level, CurrentLevel(base));
}

// The story is a list of nodes (count at +32 of the flow, pointers at +36), each with its hash at
// +0 and its state at +12; the node being played is at +296. `choice` is a node's hash.
void GoToNode(PPCContext& ctx, uint8_t* base, uint32_t wanted) {
  const uint32_t flow = g_flow_manager + 32;
  if (!g_flow_manager || !REX_LOAD_U8(flow) || wanted >= REX_LOAD_U32(flow + 32)) {
    std::fprintf(stderr, "test command: no such story node\n");
    return;
  }
  const PPCContext saved = ctx;
  ctx.r1.u64 -= 512;
  ctx.r3.u64 = flow;
  ctx.r4.u64 = REX_LOAD_U32(REX_LOAD_U32(REX_LOAD_U32(flow + 36) + 4 * wanted));
  sub_8245E950(ctx, base);
  const uint32_t level = ctx.r3.u32;
  ctx = saved;
  std::fprintf(stderr, "test command: story node %u\n", wanted);
  if (level != 0xFFFFFFFF) GoToLevel(ctx, base, level);
}

void Where(uint8_t* base) {
  const uint32_t flow = g_flow_manager + 32;
  std::fprintf(stderr, "test command: in level %08X\n", CurrentLevel(base));
  if (!g_flow_manager || !REX_LOAD_U8(flow)) return;
  const uint32_t nodes = REX_LOAD_U32(flow + 36);
  for (uint32_t i = 0; i < REX_LOAD_U32(flow + 32); ++i) {
    const uint32_t node = REX_LOAD_U32(nodes + 4 * i);
    std::fprintf(stderr, "story node %u%s:", i, node == REX_LOAD_U32(flow + 296) ? " (now)" : "");
    for (uint32_t at = 0; at < 48; at += 4) std::fprintf(stderr, " %08X", REX_LOAD_U32(node + at));
    std::fprintf(stderr, "\n");
  }
}

// Reads one controller (its number is in r3) on the main thread, once per frame.
REX_EXTERN(__imp__sub_829F02F0);
REX_HOOK_RAW(sub_829F02F0) {
  std::vector<std::string> commands;
  {
    std::lock_guard lock(g_lock);
    commands.swap(g_commands);
  }
  for (const std::string& command : commands) {
    char path[512];
    unsigned start = 0, end = 0;
    if (std::sscanf(command.c_str(), "dump %511s %x %x", path, &start, &end) == 3) {
      Dump(base, path, start, end);
    } else if (std::sscanf(command.c_str(), "level %x", &start) == 1) {
      GoToLevel(ctx, base, start);
    } else if (std::sscanf(command.c_str(), "node %u", &start) == 1) {
      GoToNode(ctx, base, start);
    } else if (command == "where") {
      Where(base);
    } else {
      std::fprintf(stderr, "test command not known: %s\n", command.c_str());
    }
  }
  __imp__sub_829F02F0(ctx, base);
}

// The message interface at 0x82CE395C. The first entry sends to one object: (object, sender, hash,
// data). The others send to groups of objects, or later.
#define TRACED(address, how)                \
  REX_EXTERN(__imp__sub_##address);         \
  REX_HOOK_RAW(sub_##address) {             \
    Trace(how, ctx, base);                  \
    __imp__sub_##address(ctx, base);        \
  }
TRACED(8297B5B8, "0 to-one")
TRACED(8297AE18, "1")
TRACED(8297AB68, "2")
TRACED(8297AAD8, "3")
TRACED(8297B1E0, "4")
TRACED(8297A8F8, "5")
TRACED(8297A7B8, "6")
TRACED(8297A720, "7")
TRACED(8297A9E0, "8")
TRACED(8297B010, "9")
