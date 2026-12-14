#ifndef PORT_REFLECT_H
#define PORT_REFLECT_H

/* The game data mods can patch by name (docs/MODDING.md, "patches/"): the
 * variables port/mods/reflect.spec lists, their types field by field, and the
 * enum constants. Generated: port/src/aurora/reflect_gen.c
 * (tools/port/gen_reflect.py); read by port/mods/mods.cpp. */

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum PortReflKind {
    PORT_REFL_UNSIGNED, /* integers, by size */
    PORT_REFL_SIGNED,
    PORT_REFL_FLOAT,    /* float or double, by size */
    PORT_REFL_STRING,   /* char*: a patch can point it at new text */
    PORT_REFL_POINTER,  /* any other pointer: not patchable */
    PORT_REFL_STRUCT,
    PORT_REFL_OPAQUE,   /* a union, function pointer or the like: not patchable */
} PortReflKind;

typedef struct PortReflStruct PortReflStruct;

/* gcOffset of a field the GameCube's struct hasn't (one Paper Cut added) */
#define PORT_REFL_NOT_ON_DISC 0xFFFFFFFFu

/* The gc* members are the GameCube's layout of the same (big-endian, 32-bit
 * pointers), for a modded disc's main.dol (port/mods/code_import.cpp). */
typedef struct PortReflField {
    const char* name;
    int kind;                    /* PortReflKind */
    size_t offset;
    size_t size;                 /* of one element */
    int count;                   /* 1, or the array's length (all dimensions) */
    const PortReflStruct* type;  /* PORT_REFL_STRUCT */
    unsigned gcOffset;           /* or PORT_REFL_NOT_ON_DISC */
    unsigned gcSize;             /* of one element */
} PortReflField;

struct PortReflStruct {
    const char* name;
    size_t size;
    int fieldCount;
    const PortReflField* fields;
    unsigned gcSize;             /* 0: not on the disc */
};

typedef struct PortReflSymbol {
    const char* name;
    void* address;
    int kind;                    /* of an element */
    size_t size;                 /* of an element */
    int count;                   /* elements */
    const PortReflStruct* type;  /* PORT_REFL_STRUCT */
    unsigned gcAddress;          /* in main.dol; 0: not known */
    unsigned gcSize;             /* of an element */
} PortReflSymbol;

/* main.dol's source files by address (the decomp's splits), sorted: what a
 * modded disc's change that patches can't name is part of. */
typedef struct PortReflDolFile {
    unsigned start, end;
    const char* file;            /* "battle/battle_unit.c" */
    int code;                    /* code (else data) */
} PortReflDolFile;

/* Every described struct by name (its tag, and each typedef of it): the type
 * a code mod's data symbol has in its source (port/mods/code_import.cpp). */
typedef struct PortReflType {
    const char* name;
    const PortReflStruct* type;
} PortReflType;

typedef struct PortReflEnum {
    const char* name;
    long long value;
} PortReflEnum;

extern const PortReflSymbol portReflSymbols[];
extern const int portReflSymbolCount;
extern const PortReflEnum portReflEnums[];
extern const int portReflEnumCount;
extern const PortReflType portReflTypes[];
extern const int portReflTypeCount;
extern const PortReflDolFile portReflDolFiles[];
extern const int portReflDolFileCount;

#ifdef __cplusplus
}
#endif

#endif
