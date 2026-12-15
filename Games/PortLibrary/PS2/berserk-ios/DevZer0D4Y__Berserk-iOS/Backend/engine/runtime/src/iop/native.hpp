#pragma once

// The IOP's game modules as compiled code (recomp/iop_recomp.py): no interpreter runs a guest instruction when PS2_IOP_NATIVE is
// on. The desktop probe interprets and captures each module it links (PS2_IOP_CAPTURE); the build translates the captures; the
// device registers them and runs them by address. Words that are host calls (the HLE opcode) run their host function directly.

#include "iop.hpp"
#include "kernel.hpp"

#include <cstdint>
#include <string>

namespace ps2::iop::native {

using UnitFn = void (*)(Cpu &, std::int64_t &budget);

struct Unit {
    std::uint32_t base;
    std::uint32_t size;
    UnitFn function;
};

struct Module {
    const char *name;
    std::uint32_t base;
    std::uint32_t size;
    std::uint32_t text;
    std::uint64_t hash;
    const Unit *units;
    std::uint32_t count;
};

void register_modules(const Module *const *modules, std::uint32_t count);
// kernel.cpp, link_module: a module now lies at base. Maps its compiled code, or (no code for it) records the module so that the
// first call into it stops the game with its name. The probe writes the image to PS2_IOP_CAPTURE.
void module_linked(const std::string &name, std::uint32_t base, std::uint32_t size, std::uint32_t text);
void reset();
bool active();
// The hash the translator gives a module image (import stubs left out): recomp/iop_recomp.py, module_hash.
std::uint64_t image_hash(std::uint32_t base, std::uint32_t size);

// Called by the generated code.
void native_bad(Cpu &c, std::uint32_t pc, std::uint32_t word);
void native_stub_fault(Cpu &c, std::uint32_t pc, std::uint32_t word);

}

namespace ps2::iop::native::gen {
using ps2::iop::native::Module;
using ps2::iop::native::Unit;
using ps2::iop::native::native_bad;
using ps2::iop::native::native_stub_fault;
}
