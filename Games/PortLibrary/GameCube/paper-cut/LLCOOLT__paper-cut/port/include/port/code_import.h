#ifndef PORT_CODE_IMPORT_H
#define PORT_CODE_IMPORT_H

/* A code mod's import (port/mods/code_import.cpp; docs/MODDING.md, "Code mods"): a modded main.dol or REL, a
 * Riivolution XML's <memory> patches or Gecko writes, compared with the player's own disc and mapped onto the
 * decomp's symbols. Paper Cut never runs the GameCube's code: the data it changes comes across as patches onto
 * Paper Cut's own copies of those tables, a few known instruction tweaks as settings of the C code (code knobs),
 * and everything else is listed, by function, as not applied.
 *
 * The maps: generated/codemod_syms_gen.c (tools/port/gen_codemod_syms.py at build time, from config/<version>/). */

#include "port/code_knobs.h"

#ifdef __cplusplus
extern "C" {
#endif

/* a source file's range in one section */
typedef struct PortCmRange {
    unsigned char section; /* 1-based, the module's section list's order (a REL's section index) */
    unsigned start, end;   /* an address in main.dol; an offset in the section in a REL */
    unsigned short tu;
} PortCmRange;

enum { PORT_CM_FUNCTION = 1, PORT_CM_DATA = 2 };

typedef struct PortCmSym {
    const char* name;
    const char* type; /* data: the type its PC source gives it ("BattleUnitKind", "EvtWord", "char*"), or NULL */
    unsigned start, size;
    unsigned short tu;
    unsigned char section;
    unsigned char kind;     /* PORT_CM_* */
    unsigned char isStatic; /* data: a file static (named by its file) */
} PortCmSym;

typedef struct PortCmModule {
    const char* name; /* "dol", or a REL's area ("hei") */
    const char* const* sections; /* ".text", ".data"... */
    int sectionCount;
    unsigned codeSections; /* bit (1 << index) for each code section */
    const char* const* tus;
    int tuCount;
    const PortCmRange* ranges; /* sorted by section, start */
    int rangeCount;
    const PortCmSym* syms; /* sorted by section, start */
    int symCount;
} PortCmModule;

extern const PortCmModule portCmModules[];
extern const int portCmModuleCount;

#ifdef __cplusplus
}

#include <cstdint>
#include <string>
#include <vector>

/* What one import made of a modded file set. */
struct PortCodeImport {
    std::string patches;                   /* patches/ text: the data it changes ("" when none) */
    std::string knobs;                     /* code_knobs.txt text: "name = value" lines ("" when none) */
    int data = 0;                          /* data fields imported (patch lines) */
    int tweaks = 0;                        /* code knobs set */
    int left = 0;                          /* changes not applied (each function, each data field or table) */
    std::vector<std::string> notApplied;   /* in plain words, by function or table, for not_imported.txt */
    std::vector<std::string> log;          /* "[mods] code import: ..." lines (English, for the log) */
};

/* The inputs: the release's files (read from the player's disc) and the mod's. */
struct PortCodeImportInput {
    std::vector<uint8_t> dol, moddedDol;   /* main.dol: release, modded (empty: the mod doesn't change it) */
    struct Rel {
        std::string area;                  /* "hei" */
        std::vector<uint8_t> release, modded;
    };
    std::vector<Rel> rels;
    struct Write {
        uint32_t address;
        std::vector<uint8_t> bytes;
        std::string from; /* "Riivolution", "Gecko" */
    };
    std::vector<Write> writes; /* patches by address (Riivolution <memory>, Gecko writes), onto main.dol */
    int otherCodes = 0;        /* Gecko lines that aren't writes (conditions, inserted code) */
};

PortCodeImport portCodeImport(const PortCodeImportInput& in);

/* A Riivolution XML's <memory> patches (offset, value) */
std::vector<PortCodeImportInput::Write> portCodeImportRiivolution(const std::string& xml);
/* A Gecko code list's plain writes (00/02/04 at 0x80...); *other: its other lines (conditions, inserted code) */
std::vector<PortCodeImportInput::Write> portCodeImportGecko(const std::string& text, int* other);

/* The code knobs as a patch target ("portCodeKnobs.hpPlusHp = 7": a code mod's tweaks are patch lines), for the
 * patches' reflection (port/mods/mods.cpp) */
struct PortReflSymbol;
const PortReflSymbol* portCodeKnobsSymbol();

/* A REL's or main.dol's data symbol by a code import's name for it ("hei/unit_kuriboo::weapon_kuriboo_attack",
 * "battle_seq_end::name", a main.dol global's own name): its address in Paper Cut and its type, as a reflection
 * symbol (*out, its name pointing into storage kept for the run). false (why) when the decomp has no such data,
 * its type isn't described or Paper Cut's build has no such variable. */
bool portCodeImportSymbol(const std::string& name, PortReflSymbol* out, std::string& why);
#endif

#endif
