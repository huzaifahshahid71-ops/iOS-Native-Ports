#ifndef OPENBLOOD_PORT_ENGINE_MODS__SDL_MODJSON_H
#define OPENBLOOD_PORT_ENGINE_MODS__SDL_MODJSON_H

#include "openblood/engine_types.h"
#include <SDL3/SDL.h>

enum EModJsonType {
    MOD_JSON_NULL = 0,
    MOD_JSON_BOOL = 1,
    MOD_JSON_NUMBER = 2,
    MOD_JSON_STRING = 3,
    MOD_JSON_ARRAY = 4,
    MOD_JSON_OBJECT = 5
};

// Parser limits. A document past any of them fails to parse.
enum {
    // Nesting of arrays and objects.
    MOD_JSON_MAX_DEPTH = 64,
    // Members of one object, duplicates included (the duplicate-key check is
    // quadratic in this number).
    MOD_JSON_MAX_MEMBERS = 1024,
    // Values in one document.
    MOD_JSON_MAX_NODES = 131072,
    // mod.json, obm.config.json and contract files read from disk.
    MOD_JSON_MAX_FILE_SIZE = 1 << 20
};

struct SModJson;

struct SModJsonMember {
    char *pszKey;
    SModJson *pValue;
};

struct SModJson {
    EModJsonType eType;
    bool bValue;
    double fValue;
    char *pszValue;
    SModJson **ppItems;
    SModJsonMember *pMembers;
    uint32 lCount;
    uint32 lCapacity;
};

// Parses RFC 8259 JSON. Strings must not hold raw control characters or
// \u0000; a surrogate pair becomes one UTF-8 sequence and a lone surrogate
// becomes U+FFFD.
SModJson *ModJsonParse(const char *pszText, size_t lLength);
// Reads and parses a file of at most lMaxSize bytes; 0 when it is larger,
// missing or not valid JSON.
SModJson *ModJsonLoadFile(const char *pszPath, size_t lMaxSize);
void ModJsonFree(SModJson *pValue);

SModJson *ModJsonNewNull();
SModJson *ModJsonNewBool(bool bValue);
SModJson *ModJsonNewNumber(double fValue);
SModJson *ModJsonNewString(const char *pszValue);
SModJson *ModJsonNewArray();
SModJson *ModJsonNewObject();
SModJson *ModJsonClone(const SModJson *pValue);

bool ModJsonArrayPush(SModJson *pArray, SModJson *pItem);
bool ModJsonObjectSet(SModJson *pObject, const char *pszKey, SModJson *pValue);

const SModJson *ModJsonGet(const SModJson *pObject, const char *pszKey);
SModJson *ModJsonGetMut(SModJson *pObject, const char *pszKey);
const char *ModJsonString(const SModJson *pObject, const char *pszKey, const char *pszDefault);
double ModJsonNumber(const SModJson *pObject, const char *pszKey, double fDefault);
bool ModJsonBool(const SModJson *pObject, const char *pszKey, bool bDefault);

// Returns a newly SDL_malloc'd null-terminated UTF-8 JSON string (caller calls SDL_free).
char *ModJsonSerialize(const SModJson *pValue, bool bPretty);

#endif
