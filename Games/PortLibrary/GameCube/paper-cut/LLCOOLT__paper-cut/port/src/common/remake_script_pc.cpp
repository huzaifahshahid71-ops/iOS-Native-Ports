/* The remake's AngelScript room scripts at run time (port/remake_script.h): a reader for the compiled modules
 * (stock AngelScript 2.35.0 asCWriter stream, as_restore.cpp), a symbolic reader that gives every statement the
 * guard it runs under, and the per-room walk of what runs when a room loads. A port of the game-data tools asread.py,
 * the offline decoders of the remake's room scripts: same rules, same output, row for row. */
#include "port/remake_script.h"
#include "port/remake_elf.h"
#include "port/remake_names.h"
#include "port/file_pc.h" // (portCloseWritten)

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iterator>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace rtsdetail {

/* ---- AngelScript's instruction set (stock 2.35.0, as_bytecode / angelscript.h asBCInfo; 64-bit pointers) ---- */
enum Op {
    OP_PopPtr, OP_PshGPtr, OP_PshC4, OP_PshV4, OP_PSF, OP_SwapPtr,
    OP_NOT, OP_PshG4, OP_LdGRdR4, OP_CALL, OP_RET, OP_JMP,
    OP_JZ, OP_JNZ, OP_JS, OP_JNS, OP_JP, OP_JNP,
    OP_TZ, OP_TNZ, OP_TS, OP_TNS, OP_TP, OP_TNP,
    OP_NEGi, OP_NEGf, OP_NEGd, OP_INCi16, OP_INCi8, OP_DECi16,
    OP_DECi8, OP_INCi, OP_DECi, OP_INCf, OP_DECf, OP_INCd,
    OP_DECd, OP_IncVi, OP_DecVi, OP_BNOT, OP_BAND, OP_BOR,
    OP_BXOR, OP_BSLL, OP_BSRL, OP_BSRA, OP_COPY, OP_PshC8,
    OP_PshVPtr, OP_RDSPtr, OP_CMPd, OP_CMPu, OP_CMPf, OP_CMPi,
    OP_CMPIi, OP_CMPIf, OP_CMPIu, OP_JMPP, OP_PopRPtr, OP_PshRPtr,
    OP_STR, OP_CALLSYS, OP_CALLBND, OP_SUSPEND, OP_ALLOC, OP_FREE,
    OP_LOADOBJ, OP_STOREOBJ, OP_GETOBJ, OP_REFCPY, OP_CHKREF, OP_GETOBJREF,
    OP_GETREF, OP_PshNull, OP_ClrVPtr, OP_OBJTYPE, OP_TYPEID, OP_SetV4,
    OP_SetV8, OP_ADDSi, OP_CpyVtoV4, OP_CpyVtoV8, OP_CpyVtoR4, OP_CpyVtoR8,
    OP_CpyVtoG4, OP_CpyRtoV4, OP_CpyRtoV8, OP_CpyGtoV4, OP_WRTV1, OP_WRTV2,
    OP_WRTV4, OP_WRTV8, OP_RDR1, OP_RDR2, OP_RDR4, OP_RDR8,
    OP_LDG, OP_LDV, OP_PGA, OP_CmpPtr, OP_VAR, OP_iTOf,
    OP_fTOi, OP_uTOf, OP_fTOu, OP_sbTOi, OP_swTOi, OP_ubTOi,
    OP_uwTOi, OP_dTOi, OP_dTOu, OP_dTOf, OP_iTOd, OP_uTOd,
    OP_fTOd, OP_ADDi, OP_SUBi, OP_MULi, OP_DIVi, OP_MODi,
    OP_ADDf, OP_SUBf, OP_MULf, OP_DIVf, OP_MODf, OP_ADDd,
    OP_SUBd, OP_MULd, OP_DIVd, OP_MODd, OP_ADDIi, OP_SUBIi,
    OP_MULIi, OP_ADDIf, OP_SUBIf, OP_MULIf, OP_SetG4, OP_ChkRefS,
    OP_ChkNullV, OP_CALLINTF, OP_iTOb, OP_iTOw, OP_SetV1, OP_SetV2,
    OP_Cast, OP_i64TOi, OP_uTOi64, OP_iTOi64, OP_fTOi64, OP_dTOi64,
    OP_fTOu64, OP_dTOu64, OP_i64TOf, OP_u64TOf, OP_i64TOd, OP_u64TOd,
    OP_NEGi64, OP_INCi64, OP_DECi64, OP_BNOT64, OP_ADDi64, OP_SUBi64,
    OP_MULi64, OP_DIVi64, OP_MODi64, OP_BAND64, OP_BOR64, OP_BXOR64,
    OP_BSLL64, OP_BSRL64, OP_BSRA64, OP_CMPi64, OP_CMPu64, OP_ChkNullS,
    OP_ClrHi, OP_JitEntry, OP_CallPtr, OP_FuncPtr, OP_LoadThisR, OP_PshV8,
    OP_DIVu, OP_MODu, OP_DIVu64, OP_MODu64, OP_LoadRObjR, OP_LoadVObjR,
    OP_RefCpyV, OP_JLowZ, OP_JLowNZ, OP_AllocMem, OP_SetListSize, OP_PshListElmnt,
    OP_SetListType, OP_POWi, OP_POWu, OP_POWf, OP_POWd, OP_POWdi,
    OP_POWi64, OP_POWu64, OP_Thiscall1, OP_BC_201, OP_BC_202, OP_BC_203,
    OP_BC_204, OP_BC_205, OP_BC_206, OP_BC_207, OP_BC_208, OP_BC_209,
    OP_BC_210, OP_BC_211, OP_BC_212, OP_BC_213, OP_BC_214, OP_BC_215,
    OP_BC_216, OP_BC_217, OP_BC_218, OP_BC_219, OP_BC_220, OP_BC_221,
    OP_BC_222, OP_BC_223, OP_BC_224, OP_BC_225, OP_BC_226, OP_BC_227,
    OP_BC_228, OP_BC_229, OP_BC_230, OP_BC_231, OP_BC_232, OP_BC_233,
    OP_BC_234, OP_BC_235, OP_BC_236, OP_BC_237, OP_BC_238, OP_BC_239,
    OP_BC_240, OP_BC_241, OP_BC_242, OP_BC_243, OP_BC_244, OP_BC_245,
    OP_BC_246, OP_BC_247, OP_BC_248, OP_BC_249, OP_TryBlock, OP_VarDecl,
    OP_Block, OP_ObjInfo, OP_LINE, OP_LABEL,
};

enum { RS_RW = 1, RS_WW = 2 };
struct BcInfo {
    const char* name;
    int nargs; /* -1: not an instruction */
    int flags;
};
const BcInfo kBc[256] = {
    {"PopPtr", 0, 0}, {"PshGPtr", 1, 0}, {"PshC4", 1, 0}, {"PshV4", 1, RS_RW},
    {"PSF", 1, RS_RW}, {"SwapPtr", 0, 0}, {"NOT", 1, RS_RW}, {"PshG4", 1, 0},
    {"LdGRdR4", 2, RS_WW}, {"CALL", 1, 0}, {"RET", 1, 0}, {"JMP", 1, 0},
    {"JZ", 1, 0}, {"JNZ", 1, 0}, {"JS", 1, 0}, {"JNS", 1, 0},
    {"JP", 1, 0}, {"JNP", 1, 0}, {"TZ", 0, 0}, {"TNZ", 0, 0},
    {"TS", 0, 0}, {"TNS", 0, 0}, {"TP", 0, 0}, {"TNP", 0, 0},
    {"NEGi", 1, RS_RW}, {"NEGf", 1, RS_RW}, {"NEGd", 1, RS_RW}, {"INCi16", 0, 0},
    {"INCi8", 0, 0}, {"DECi16", 0, 0}, {"DECi8", 0, 0}, {"INCi", 0, 0},
    {"DECi", 0, 0}, {"INCf", 0, 0}, {"DECf", 0, 0}, {"INCd", 0, 0},
    {"DECd", 0, 0}, {"IncVi", 1, RS_RW}, {"DecVi", 1, RS_RW}, {"BNOT", 1, RS_RW},
    {"BAND", 3, RS_WW}, {"BOR", 3, RS_WW}, {"BXOR", 3, RS_WW}, {"BSLL", 3, RS_WW},
    {"BSRL", 3, RS_WW}, {"BSRA", 3, RS_WW}, {"COPY", 2, 0}, {"PshC8", 1, 0},
    {"PshVPtr", 1, RS_RW}, {"RDSPtr", 0, 0}, {"CMPd", 2, RS_RW}, {"CMPu", 2, RS_RW},
    {"CMPf", 2, RS_RW}, {"CMPi", 2, RS_RW}, {"CMPIi", 2, RS_RW}, {"CMPIf", 2, RS_RW},
    {"CMPIu", 2, RS_RW}, {"JMPP", 1, RS_RW}, {"PopRPtr", 0, 0}, {"PshRPtr", 0, 0},
    {"STR", 1, 0}, {"CALLSYS", 1, 0}, {"CALLBND", 1, 0}, {"SUSPEND", 0, 0},
    {"ALLOC", 2, 0}, {"FREE", 2, RS_WW}, {"LOADOBJ", 1, RS_RW}, {"STOREOBJ", 1, RS_WW},
    {"GETOBJ", 1, 0}, {"REFCPY", 1, 0}, {"CHKREF", 0, 0}, {"GETOBJREF", 1, 0},
    {"GETREF", 1, 0}, {"PshNull", 0, 0}, {"ClrVPtr", 1, RS_WW}, {"OBJTYPE", 1, 0},
    {"TYPEID", 1, 0}, {"SetV4", 2, RS_WW}, {"SetV8", 2, RS_WW}, {"ADDSi", 2, 0},
    {"CpyVtoV4", 2, RS_WW}, {"CpyVtoV8", 2, RS_WW}, {"CpyVtoR4", 1, RS_RW}, {"CpyVtoR8", 1, RS_RW},
    {"CpyVtoG4", 2, RS_RW}, {"CpyRtoV4", 1, RS_WW}, {"CpyRtoV8", 1, RS_WW}, {"CpyGtoV4", 2, RS_WW},
    {"WRTV1", 1, RS_RW}, {"WRTV2", 1, RS_RW}, {"WRTV4", 1, RS_RW}, {"WRTV8", 1, RS_RW},
    {"RDR1", 1, RS_WW}, {"RDR2", 1, RS_WW}, {"RDR4", 1, RS_WW}, {"RDR8", 1, RS_WW},
    {"LDG", 1, 0}, {"LDV", 1, RS_RW}, {"PGA", 1, 0}, {"CmpPtr", 2, RS_RW},
    {"VAR", 1, RS_RW}, {"iTOf", 1, RS_RW}, {"fTOi", 1, RS_RW}, {"uTOf", 1, RS_RW},
    {"fTOu", 1, RS_RW}, {"sbTOi", 1, RS_RW}, {"swTOi", 1, RS_RW}, {"ubTOi", 1, RS_RW},
    {"uwTOi", 1, RS_RW}, {"dTOi", 2, RS_WW}, {"dTOu", 2, RS_WW}, {"dTOf", 2, RS_WW},
    {"iTOd", 2, RS_WW}, {"uTOd", 2, RS_WW}, {"fTOd", 2, RS_WW}, {"ADDi", 3, RS_WW},
    {"SUBi", 3, RS_WW}, {"MULi", 3, RS_WW}, {"DIVi", 3, RS_WW}, {"MODi", 3, RS_WW},
    {"ADDf", 3, RS_WW}, {"SUBf", 3, RS_WW}, {"MULf", 3, RS_WW}, {"DIVf", 3, RS_WW},
    {"MODf", 3, RS_WW}, {"ADDd", 3, RS_WW}, {"SUBd", 3, RS_WW}, {"MULd", 3, RS_WW},
    {"DIVd", 3, RS_WW}, {"MODd", 3, RS_WW}, {"ADDIi", 3, RS_WW}, {"SUBIi", 3, RS_WW},
    {"MULIi", 3, RS_WW}, {"ADDIf", 3, RS_WW}, {"SUBIf", 3, RS_WW}, {"MULIf", 3, RS_WW},
    {"SetG4", 2, 0}, {"ChkRefS", 0, 0}, {"ChkNullV", 1, RS_RW}, {"CALLINTF", 1, 0},
    {"iTOb", 1, RS_RW}, {"iTOw", 1, RS_RW}, {"SetV1", 2, RS_WW}, {"SetV2", 2, RS_WW},
    {"Cast", 1, 0}, {"i64TOi", 2, RS_WW}, {"uTOi64", 2, RS_WW}, {"iTOi64", 2, RS_WW},
    {"fTOi64", 2, RS_WW}, {"dTOi64", 1, RS_RW}, {"fTOu64", 2, RS_WW}, {"dTOu64", 1, RS_RW},
    {"i64TOf", 2, RS_WW}, {"u64TOf", 2, RS_WW}, {"i64TOd", 1, RS_RW}, {"u64TOd", 1, RS_RW},
    {"NEGi64", 1, RS_RW}, {"INCi64", 0, 0}, {"DECi64", 0, 0}, {"BNOT64", 1, RS_RW},
    {"ADDi64", 3, RS_WW}, {"SUBi64", 3, RS_WW}, {"MULi64", 3, RS_WW}, {"DIVi64", 3, RS_WW},
    {"MODi64", 3, RS_WW}, {"BAND64", 3, RS_WW}, {"BOR64", 3, RS_WW}, {"BXOR64", 3, RS_WW},
    {"BSLL64", 3, RS_WW}, {"BSRL64", 3, RS_WW}, {"BSRA64", 3, RS_WW}, {"CMPi64", 2, RS_RW},
    {"CMPu64", 2, RS_RW}, {"ChkNullS", 1, 0}, {"ClrHi", 0, 0}, {"JitEntry", 1, 0},
    {"CallPtr", 1, RS_RW}, {"FuncPtr", 1, 0}, {"LoadThisR", 2, 0}, {"PshV8", 1, RS_RW},
    {"DIVu", 3, RS_WW}, {"MODu", 3, RS_WW}, {"DIVu64", 3, RS_WW}, {"MODu64", 3, RS_WW},
    {"LoadRObjR", 3, RS_RW}, {"LoadVObjR", 3, RS_RW}, {"RefCpyV", 2, RS_WW}, {"JLowZ", 1, 0},
    {"JLowNZ", 1, 0}, {"AllocMem", 2, RS_WW}, {"SetListSize", 3, RS_RW}, {"PshListElmnt", 2, RS_RW},
    {"SetListType", 3, RS_RW}, {"POWi", 3, RS_WW}, {"POWu", 3, RS_WW}, {"POWf", 3, RS_WW},
    {"POWd", 3, RS_WW}, {"POWdi", 3, RS_WW}, {"POWi64", 3, RS_WW}, {"POWu64", 3, RS_WW},
    {"Thiscall1", 1, 0}, {"BC_201", -1, 0}, {"BC_202", -1, 0}, {"BC_203", -1, 0},
    {"BC_204", -1, 0}, {"BC_205", -1, 0}, {"BC_206", -1, 0}, {"BC_207", -1, 0},
    {"BC_208", -1, 0}, {"BC_209", -1, 0}, {"BC_210", -1, 0}, {"BC_211", -1, 0},
    {"BC_212", -1, 0}, {"BC_213", -1, 0}, {"BC_214", -1, 0}, {"BC_215", -1, 0},
    {"BC_216", -1, 0}, {"BC_217", -1, 0}, {"BC_218", -1, 0}, {"BC_219", -1, 0},
    {"BC_220", -1, 0}, {"BC_221", -1, 0}, {"BC_222", -1, 0}, {"BC_223", -1, 0},
    {"BC_224", -1, 0}, {"BC_225", -1, 0}, {"BC_226", -1, 0}, {"BC_227", -1, 0},
    {"BC_228", -1, 0}, {"BC_229", -1, 0}, {"BC_230", -1, 0}, {"BC_231", -1, 0},
    {"BC_232", -1, 0}, {"BC_233", -1, 0}, {"BC_234", -1, 0}, {"BC_235", -1, 0},
    {"BC_236", -1, 0}, {"BC_237", -1, 0}, {"BC_238", -1, 0}, {"BC_239", -1, 0},
    {"BC_240", -1, 0}, {"BC_241", -1, 0}, {"BC_242", -1, 0}, {"BC_243", -1, 0},
    {"BC_244", -1, 0}, {"BC_245", -1, 0}, {"BC_246", -1, 0}, {"BC_247", -1, 0},
    {"BC_248", -1, 0}, {"BC_249", -1, 0}, {"TryBlock", 1, 0}, {"VarDecl", 1, 0},
    {"Block", -1, 0}, {"ObjInfo", 2, RS_RW}, {"LINE", -1, 0}, {"LABEL", -1, 0},
};
/* eTokenType (as_tokendef.h), the primitive ones by their script names */
const char* const kTok[] = {
    "ttUnrecognizedToken", "ttEnd", "ttWhiteSpace", "ttOnelineComment", "ttMultilineComment", "ttIdentifier", "ttIntConstant", "ttFloatConstant",
    "ttDoubleConstant", "ttStringConstant", "ttMultilineStringConstant", "ttHeredocStringConstant", "ttNonTerminatedStringConstant", "ttBitsConstant", "ttPlus", "ttMinus",
    "ttStar", "ttSlash", "ttPercent", "ttStarStar", "ttHandle", "ttAddAssign", "ttSubAssign", "ttMulAssign",
    "ttDivAssign", "ttModAssign", "ttPowAssign", "ttOrAssign", "ttAndAssign", "ttXorAssign", "ttShiftLeftAssign", "ttShiftRightLAssign",
    "ttShiftRightAAssign", "ttInc", "ttDec", "ttDot", "ttScope", "ttAssignment", "ttEndStatement", "ttListSeparator",
    "ttStartStatementBlock", "ttEndStatementBlock", "ttOpenParanthesis", "ttCloseParanthesis", "ttOpenBracket", "ttCloseBracket", "ttAmp", "ttBitOr",
    "ttBitNot", "ttBitXor", "ttBitShiftLeft", "ttBitShiftRight", "ttBitShiftRightArith", "ttEqual", "ttNotEqual", "ttLessThan",
    "ttGreaterThan", "ttLessThanOrEqual", "ttGreaterThanOrEqual", "?", "ttColon", "ttIf", "ttElse", "ttFor",
    "ttWhile", "bool", "ttFuncDef", "ttImport", "int", "int8", "int16", "int64",
    "ttInterface", "ttIs", "ttNotIs", "uint", "uint8", "uint16", "uint64", "float",
    "void", "ttTrue", "ttFalse", "ttReturn", "ttNot", "ttAnd", "ttOr", "ttXor",
    "ttBreak", "ttContinue", "ttConst", "ttDo", "double", "ttSwitch", "ttCase", "ttDefault",
    "ttIn", "ttOut", "ttInOut", "ttNull", "ttClass", "ttTypedef", "ttEnum", "ttCast",
    "ttPrivate", "ttProtected", "ttNamespace", "ttMixin", "ttAuto", "ttDefine", "ttIfdef", "ttIfndef",
    "ttExported", "ttConvert", "ttPublic", "ttSurvey", "ttGlobal", "ttUsing", "ttTry", "ttCatch",
};
const int kTokCount = (int)(sizeof(kTok) / sizeof(kTok[0]));

const uint32_t OBJ_SCRIPT_OBJECT = 1u << 21;
const uint32_t OBJ_SHARED = 1u << 22;
const uint32_t OBJ_FUNCDEF = 1u << 24;
const uint32_t OBJ_ENUM = 1u << 26;
const uint32_t OBJ_TYPEDEF = 1u << 28;
const int FUNC_SCRIPT = 1, FUNC_INTERFACE = 2, FUNC_VIRTUAL = 3, FUNC_FUNCDEF = 4;

struct ReadErr {};
struct PyErr {};          /* where the Python tools raise (the function's statements are dropped, as they do) */
struct IdxErr : PyErr {}; /* an empty stack */
struct Complex {};        /* a condition grew past MAXTERMS */

const char* tokName(int64_t t) {
    if (t < 0 || t >= kTokCount) {
        throw PyErr();
    }
    return kTok[t];
}

/* ---- the module's types and functions ---- */
struct DataType;
struct TypeInfo;
struct TSub {
    bool isDt = false;
    DataType* dt = nullptr;
    std::string tok;
};
struct TypeInfo {
    char kind = 0; /* 'a' template, 'l' list, 's' sub type, 'o' object, 'c' child funcdef */
    std::string name, ns;
    std::vector<TSub> subs;
    TypeInfo* listOf = nullptr;
    TypeInfo* parent = nullptr;
};
struct DataType {
    int64_t tok = 0;
    TypeInfo* ti = nullptr;
    int bits = 0;
};
struct Ins {
    int op;
    int64_t a[3];
};
struct Func {
    std::string name;
    DataType* ret = nullptr;
    bool retNone = true;
    std::vector<DataType*> params;
    int64_t ftype = 0;
    TypeInfo* objtype = nullptr;
    std::string ns;
    bool hasBc = false;
    std::vector<Ins> bc;
    char kind = 0;
    std::string qual;
};
struct TypeRec {
    std::string name, ns;
    uint32_t flags = 0;
    int64_t size = 0;
    bool ext = false;
    std::vector<Func*> methods;
    std::vector<Func*> ctors; /* (pairs, flattened) */
};
struct GlobalDecl {
    std::string ns, name;
    DataType* dt;
    Func* init;
};

std::string tiStr(const TypeInfo* t);
std::string dtStr(const DataType* d) {
    if (d == nullptr) {
        return "None";
    }
    std::string s = d->ti != nullptr ? tiStr(d->ti) : std::string(tokName(d->tok));
    if (d->bits & 8) {
        s = "const " + s;
    }
    if (d->bits & 1) {
        s += "@";
    }
    if (d->bits & 4) {
        s += "&";
    }
    return s;
}
std::string tiStr(const TypeInfo* t) {
    if (t == nullptr) {
        return "None";
    }
    std::string n = (t->ns.empty() ? std::string() : t->ns + "::") + t->name;
    if (t->kind == 'a') {
        n += "<";
        for (size_t i = 0; i < t->subs.size(); i++) {
            if (i) {
                n += ",";
            }
            n += t->subs[i].isDt ? dtStr(t->subs[i].dt) : t->subs[i].tok;
        }
        n += ">";
    } else if (t->kind == 'l') {
        n = "list<" + tiStr(t->listOf) + ">";
    } else if (t->kind == 'c') {
        n = tiStr(t->parent) + "::" + t->name;
    }
    return n;
}

struct Reader {
    const uint8_t* d = nullptr;
    size_t n = 0, p = 0;
    int64_t nodebug = 0;
    std::vector<std::string> strings;
    std::vector<DataType*> dtypes;
    std::vector<Func*> saved;
    std::unordered_set<std::string> external;
    std::deque<TypeInfo> tiPool;
    std::deque<DataType> dtPool;
    std::deque<Func> fnPool;
    std::deque<TypeRec> recPool;
    std::map<std::string, TypeRec*> types;
    std::vector<TypeRec*> classes;
    std::vector<GlobalDecl> globals;
    std::vector<Func*> functions;
    std::vector<std::pair<Func*, std::string>> binds;
    std::vector<TypeInfo*> usedTypes;
    std::vector<DataType*> usedTypeIds;
    std::vector<Func*> usedFuncs;
    std::vector<GlobalDecl> usedGlobals;
    std::vector<std::string> usedStrings;

    uint8_t u8() {
        if (p >= n) {
            throw ReadErr();
        }
        return d[p++];
    }
    uint32_t u32be() {
        uint32_t v = 0;
        for (int i = 0; i < 4; i++) {
            v = (v << 8) | u8();
        }
        return v;
    }
    int64_t enc() {
        uint8_t b = u8();
        const bool neg = (b & 0x80) != 0;
        uint64_t i;
        int more;
        b &= 0x7F;
        if (b == 0x7F) {
            i = 0;
            more = 8;
        } else if ((b & 0x7E) == 0x7E) {
            i = b & 1;
            more = 6;
        } else if ((b & 0x7C) == 0x7C) {
            i = b & 3;
            more = 5;
        } else if ((b & 0x78) == 0x78) {
            i = b & 7;
            more = 4;
        } else if ((b & 0x70) == 0x70) {
            i = b & 0xF;
            more = 3;
        } else if ((b & 0x60) == 0x60) {
            i = b & 0x1F;
            more = 2;
        } else if ((b & 0x40) == 0x40) {
            i = b & 0x3F;
            more = 1;
        } else {
            i = b;
            more = 0;
        }
        while (more-- > 0) {
            i = (i << 8) | u8();
        }
        return neg ? -(int64_t)i : (int64_t)i;
    }
    size_t count() {
        const int64_t c = enc();
        if (c < 0 || c > (int64_t)n) {
            throw ReadErr();
        }
        return (size_t)c;
    }
    std::string str() {
        int64_t k = enc();
        if (k & 1) {
            const int64_t i = k >> 1;
            if (i < 0 || i >= (int64_t)strings.size()) {
                throw ReadErr();
            }
            return strings[(size_t)i];
        }
        k >>= 1;
        if (k < 0 || p + (size_t)k > n) {
            throw ReadErr();
        }
        std::string s((const char*)d + p, (size_t)k);
        p += (size_t)k;
        if (k) {
            strings.push_back(s);
            rtNameSeen(s.data(), s.size()); /* (the module's names answer the committed keys: port/remake_names.h) */
        }
        return s;
    }
    TypeInfo* typeinfo() {
        const char ch = (char)u8();
        if (ch == 0) {
            return nullptr;
        }
        tiPool.emplace_back();
        TypeInfo* t = &tiPool.back();
        t->kind = ch;
        if (ch == 'a') {
            t->name = str();
            t->ns = str();
            const size_t c = count();
            for (size_t i = 0; i < c; i++) {
                const char sc = (char)u8();
                TSub sub;
                if (sc == 's') {
                    sub.isDt = true;
                    sub.dt = datatype();
                } else if (sc == 't') {
                    sub.tok = tokName(enc());
                } else {
                    throw ReadErr();
                }
                t->subs.push_back(sub);
            }
        } else if (ch == 'l') {
            t->name = "list";
            t->listOf = typeinfo();
        } else if (ch == 's') {
            t->name = str();
        } else if (ch == 'o') {
            t->name = str();
            t->ns = str();
        } else if (ch == 'c') {
            t->name = str();
            t->parent = typeinfo();
        } else {
            throw ReadErr();
        }
        return t;
    }
    DataType* datatype() {
        const int64_t idx = enc();
        if (idx) {
            if (idx < 1 || idx > (int64_t)dtypes.size()) {
                throw ReadErr();
            }
            return dtypes[(size_t)idx - 1];
        }
        const int64_t tok = enc();
        const size_t slot = dtypes.size();
        dtypes.push_back(nullptr);
        dtPool.emplace_back();
        DataType* dt = &dtPool.back();
        dt->tok = tok;
        dt->ti = strcmp(tokName(tok), "ttIdentifier") == 0 ? typeinfo() : nullptr;
        dt->bits = u8();
        dtypes[slot] = dt;
        return dt;
    }
    void signature(Func* f) {
        f->name = str();
        if (f->name == "$dlgte") {
            return;
        }
        f->ret = datatype();
        f->retNone = false;
        const size_t np = count();
        for (size_t i = 0; i < np; i++) {
            f->params.push_back(datatype());
        }
        if (np) {
            const size_t c = count();
            for (size_t i = 0; i < c; i++) {
                enc();
            }
        }
        f->ftype = enc();
        if (np) {
            const size_t c = count();
            for (size_t i = 0; i < c; i++) {
                str();
            }
        }
        f->objtype = typeinfo();
        if (f->objtype != nullptr) {
            u8();
        } else if (f->ftype == FUNC_FUNCDEF) {
            const char b = (char)u8();
            if (b == 'n') {
                f->ns = str();
            } else if (b == 'o') {
                typeinfo();
            } else {
                throw ReadErr();
            }
        } else {
            f->ns = str();
        }
    }
    void bytecode(Func* f) {
        const size_t c = count();
        f->bc.reserve(c);
        for (size_t i = 0; i < c; i++) {
            Ins in;
            in.op = u8();
            in.a[0] = in.a[1] = in.a[2] = 0;
            const int na = kBc[in.op].nargs;
            if (na < 0) {
                throw ReadErr();
            }
            for (int k = 0; k < na; k++) {
                in.a[k] = enc();
            }
            f->bc.push_back(in);
        }
        f->hasBc = true;
    }
    Func* function() {
        const char c = (char)u8();
        if (c == 0) {
            return nullptr;
        }
        if (c == 'r') {
            const int64_t i = enc();
            if (i < 0 || i >= (int64_t)saved.size()) {
                throw ReadErr();
            }
            return saved[(size_t)i];
        }
        if (c != 'f') {
            throw ReadErr();
        }
        fnPool.emplace_back();
        Func* f = &fnPool.back();
        saved.push_back(f);
        signature(f);
        if (f->ftype == FUNC_SCRIPT) {
            if (f->objtype != nullptr && external.count(f->objtype->name)) {
                return f;
            }
            const int bits = u8();
            if (bits & 4) {
                return f;
            }
            bytecode(f);
            enc(); /* variable space */
            if (bits & 8) {
                const size_t cnt = count();
                for (size_t i = 0; i < cnt; i++) {
                    typeinfo();
                    enc();
                }
                if (cnt) {
                    enc();
                }
                const size_t k = count();
                for (size_t i = 0; i < k; i++) {
                    enc();
                    enc();
                    enc();
                }
            }
            if (bits & 16) {
                const size_t k = count();
                for (size_t i = 0; i < k; i++) {
                    enc();
                    enc();
                }
            }
            if (!nodebug) {
                size_t k = count();
                for (size_t i = 0; i < k; i++) {
                    enc();
                }
                k = count();
                for (size_t i = 0; i < k; i++) {
                    if ((i & 1) == 0) {
                        enc();
                    } else {
                        str();
                    }
                }
                k = count();
                for (size_t i = 0; i < k; i++) {
                    enc();
                    enc();
                    str();
                    datatype();
                }
                str();
                enc();
                k = count();
                for (size_t i = 0; i < k; i++) {
                    str();
                }
            }
        } else if (f->ftype == FUNC_VIRTUAL || f->ftype == FUNC_INTERFACE) {
            enc();
        } else if (f->ftype == FUNC_FUNCDEF) {
            u8();
        }
        return f;
    }
    TypeRec* declare() {
        recPool.emplace_back();
        TypeRec* r = &recPool.back();
        r->name = str();
        r->flags = u32be();
        r->size = enc();
        r->ns = str();
        if (r->flags & OBJ_SHARED) {
            r->ext = (char)u8() == 'e';
        }
        if (r->ext) {
            external.insert(r->name);
        }
        types[r->name] = r;
        return r;
    }
    static bool isIface(const TypeRec* r) { return (r->flags & OBJ_SCRIPT_OBJECT) && r->size == 0; }
    void define(TypeRec* r) {
        if (r->ext) {
            return;
        }
        if (r->flags & OBJ_ENUM) {
            const size_t c = count();
            for (size_t i = 0; i < c; i++) {
                str();
                u32be();
            }
        } else if (r->flags & OBJ_TYPEDEF) {
            enc();
        } else {
            const bool iface = isIface(r);
            typeinfo();
            size_t c = count();
            for (size_t i = 0; i < c; i++) {
                typeinfo();
                if (!iface) {
                    enc();
                }
            }
            if (!iface) {
                function(); /* destructor */
                c = count();
                for (size_t i = 0; i < c; i++) {
                    r->ctors.push_back(function());
                    r->ctors.push_back(function());
                }
            }
            c = count();
            for (size_t i = 0; i < c; i++) {
                r->methods.push_back(function());
            }
            c = count();
            for (size_t i = 0; i < c; i++) {
                function();
            }
        }
    }
    void props(TypeRec* r) {
        if (r->ext) {
            return;
        }
        const size_t c = count();
        for (size_t i = 0; i < c; i++) {
            str();
            datatype();
            enc();
        }
    }
    void read() {
        nodebug = enc();
        size_t c = count();
        for (size_t i = 0; i < c; i++) {
            define(declare());
        }
        c = count();
        for (size_t i = 0; i < c; i++) {
            classes.push_back(declare());
        }
        c = count();
        for (size_t i = 0; i < c; i++) {
            function();
        }
        for (TypeRec* r : classes) {
            if (isIface(r)) {
                define(r);
            }
        }
        for (TypeRec* r : classes) {
            if (!isIface(r)) {
                define(r);
            }
        }
        for (TypeRec* r : classes) {
            if (!isIface(r)) {
                props(r);
            }
        }
        c = count();
        for (size_t i = 0; i < c; i++) {
            define(declare());
        }
        c = count();
        for (size_t i = 0; i < c; i++) {
            GlobalDecl g;
            g.name = str();
            g.ns = str();
            g.dt = datatype();
            g.init = function();
            globals.push_back(g);
        }
        c = count();
        for (size_t i = 0; i < c; i++) {
            functions.push_back(function());
        }
        c = count();
        for (size_t i = 0; i < c; i++) {
            function();
        }
        c = count();
        for (size_t i = 0; i < c; i++) {
            Func* f = function();
            binds.push_back(std::make_pair(f, str()));
        }
        c = count();
        for (size_t i = 0; i < c; i++) {
            usedTypes.push_back(typeinfo());
        }
        c = count();
        for (size_t i = 0; i < c; i++) {
            usedTypeIds.push_back(datatype());
        }
        c = count();
        for (size_t i = 0; i < c; i++) {
            const char k = (char)u8();
            if (k == 'n') {
                usedFuncs.push_back(nullptr);
                continue;
            }
            fnPool.emplace_back();
            Func* f = &fnPool.back();
            f->kind = k;
            signature(f);
            usedFuncs.push_back(f);
        }
        c = count();
        for (size_t i = 0; i < c; i++) {
            GlobalDecl g;
            g.name = str();
            g.ns = str();
            g.dt = datatype();
            g.init = nullptr;
            u8();
            usedGlobals.push_back(g);
        }
        c = count();
        for (size_t i = 0; i < c; i++) {
            usedStrings.push_back(str());
        }
        c = count();
        for (size_t i = 0; i < c; i++) {
            typeinfo();
            str();
        }
    }
};

/* ---- conditions: DNF over interned literals (atom << 1 | positive) ---- */
const size_t MAXTERMS = 48;
std::vector<std::string> gAtoms;
std::unordered_map<std::string, int> gAtomIdx;

int atomOf(const std::string& s) {
    auto it = gAtomIdx.find(s);
    if (it != gAtomIdx.end()) {
        return it->second;
    }
    const int i = (int)gAtoms.size();
    gAtoms.push_back(s);
    gAtomIdx.emplace(s, i);
    return i;
}

typedef std::vector<int> Term; /* sorted literals */
typedef std::vector<Term> Dnf; /* sorted, unique terms; {} = never, {{}} = always */

const Dnf& dTrue() {
    static const Dnf t(1);
    return t;
}
const Dnf& dFalse() {
    static const Dnf f;
    return f;
}

bool contradicts(const Term& t) {
    for (size_t i = 1; i < t.size(); i++) {
        if ((t[i] >> 1) == (t[i - 1] >> 1)) {
            return true;
        }
    }
    return false;
}

bool subsetOf(const Term& k, const Term& t) { return std::includes(t.begin(), t.end(), k.begin(), k.end()); }

Dnf simplify(const std::vector<Term>& in) {
    std::set<Term> terms(in.begin(), in.end());
    bool changed = true;
    while (changed) {
        changed = false;
        for (auto it = terms.begin(); it != terms.end();) {
            it = contradicts(*it) ? terms.erase(it) : std::next(it);
        }
        std::vector<Term> tl(terms.begin(), terms.end());
        std::stable_sort(tl.begin(), tl.end(), [](const Term& a, const Term& b) { return a.size() < b.size(); });
        std::vector<Term> keep;
        for (const Term& t : tl) {
            bool absorbed = false;
            for (const Term& k : keep) {
                if (subsetOf(k, t)) {
                    absorbed = true;
                    break;
                }
            }
            if (!absorbed) {
                keep.push_back(t);
            }
        }
        if (keep.size() != terms.size()) {
            changed = true;
        }
        terms = std::set<Term>(keep.begin(), keep.end());
        /* x&A | !x&A -> A */
        tl.assign(terms.begin(), terms.end());
        bool done = false;
        for (size_t i = 0; i < tl.size() && !done; i++) {
            for (size_t j = i + 1; j < tl.size(); j++) {
                const Term &a = tl[i], &b = tl[j];
                if (a.size() != b.size()) {
                    continue;
                }
                Term onlyA, onlyB;
                std::set_difference(a.begin(), a.end(), b.begin(), b.end(), std::back_inserter(onlyA));
                if (onlyA.size() != 1) {
                    continue;
                }
                std::set_difference(b.begin(), b.end(), a.begin(), a.end(), std::back_inserter(onlyB));
                if (onlyB.size() == 1 && (onlyA[0] >> 1) == (onlyB[0] >> 1) && onlyA[0] != onlyB[0]) {
                    Term both;
                    std::set_intersection(a.begin(), a.end(), b.begin(), b.end(), std::back_inserter(both));
                    const Term ac = a, bc = b;
                    terms.erase(ac);
                    terms.erase(bc);
                    terms.insert(both);
                    changed = done = true;
                    break;
                }
            }
        }
        if (!done) {
            /* x | !x&A -> x | A */
            tl.assign(terms.begin(), terms.end());
            for (const Term& a : tl) {
                if (a.size() != 1) {
                    continue;
                }
                const int neg = a[0] ^ 1;
                for (const Term& b : tl) {
                    if (std::binary_search(b.begin(), b.end(), neg) && terms.count(b)) {
                        terms.erase(b);
                        Term r;
                        for (int l : b) {
                            if (l != neg) {
                                r.push_back(l);
                            }
                        }
                        terms.insert(r);
                        changed = true;
                    }
                }
            }
        }
    }
    if (terms.size() > MAXTERMS) {
        throw Complex();
    }
    return Dnf(terms.begin(), terms.end());
}

Dnf bOr(const Dnf& a, const Dnf& b) {
    std::vector<Term> v(a);
    v.insert(v.end(), b.begin(), b.end());
    return simplify(v);
}

Dnf bAnd(const Dnf& a, const Dnf& b) {
    std::set<Term> out;
    for (const Term& x : a) {
        for (const Term& y : b) {
            Term u;
            std::set_union(x.begin(), x.end(), y.begin(), y.end(), std::back_inserter(u));
            u.erase(std::unique(u.begin(), u.end()), u.end());
            out.insert(u);
            if (out.size() > MAXTERMS * 4) {
                throw Complex();
            }
        }
    }
    return simplify(std::vector<Term>(out.begin(), out.end()));
}

Dnf bNot(const Dnf& a) {
    Dnf res = dTrue();
    for (const Term& t : a) {
        Dnf clause;
        for (int l : t) {
            clause.push_back(Term(1, l ^ 1));
        }
        std::sort(clause.begin(), clause.end());
        res = bAnd(res, clause);
    }
    return res;
}

/* sw::ConvertNo("X"[, -1]) -> X */
std::string convertNo(const std::string& s) {
    static const char kPre[] = "sw::ConvertNo(";
    const size_t pl = sizeof(kPre) - 1;
    std::string out;
    size_t i = 0;
    while (i < s.size()) {
        if (s.compare(i, pl, kPre) == 0) {
            size_t p = i + pl;
            if (p < s.size() && s[p] == '"') {
                p++;
            }
            const size_t g0 = p;
            while (p < s.size() && s[p] != '"' && s[p] != ',' && s[p] != '(' && s[p] != ')') {
                p++;
            }
            const size_t g1 = p;
            if (p < s.size() && s[p] == '"') {
                p++;
            }
            /* the optional second argument is an OFFSET added to the step's number (the remake's lookup +
               "int offset"), kept as "X+n" / "X-n" for seqTerms; it never means "not found" */
            size_t endp = std::string::npos;
            long off = 0;
            if (s.compare(p, 2, ", ") == 0) {
                size_t q = p + 2;
                const bool neg = q < s.size() && s[q] == '-';
                if (neg) {
                    q++;
                }
                const size_t d0 = q;
                while (q < s.size() && s[q] >= '0' && s[q] <= '9') {
                    off = off * 10 + (s[q] - '0');
                    q++;
                }
                if (q > d0 && q < s.size() && s[q] == ')') {
                    endp = q + 1;
                    off = neg ? -off : off;
                }
            } else if (p < s.size() && s[p] == ')') {
                endp = p + 1;
            }
            if (endp != std::string::npos) {
                out.append(s, g0, g1 - g0);
                if (off != 0) {
                    out += (off > 0 ? "+" : "-") + std::to_string(off > 0 ? off : -off);
                }
                i = endp;
                continue;
            }
        }
        out += s[i++];
    }
    return out;
}

bool endsWith(const std::string& s, const char* e) {
    const size_t n = strlen(e);
    return s.size() >= n && s.compare(s.size() - n, n, e) == 0;
}
bool startsWith(const std::string& s, const char* e) { return s.compare(0, strlen(e), e) == 0; }
/* s is the name committed stands for: committed a plain name, a key, or a plain prefix and a key ("chr::" + key);
 * the remake's names are kept as keys (port/remake_names.h) */
bool nameIs(const std::string& s, const char* committed) {
    const char* k = strstr(committed, "#h");
    if (k == nullptr) {
        return s == committed;
    }
    const size_t pre = (size_t)(k - committed);
    if (strlen(k) == 18 && s.size() >= pre && s.compare(0, pre, committed, pre) == 0) {
        return rtNameEq(k, s.c_str() + pre) != 0;
    }
    return rtNameEq(committed, s.c_str()) != 0;
}

/* a module read by rtScriptLoadFolded (its reader's thread, while one function is read into statements): a local that holds a
 * different whole number on each way in (a "phi") keeps each number with that way's condition, so a test of it
 * ("phi_v100 == 3") becomes those conditions; and a value assigned onto an object the function made (a Vec3 local
 * passed on) stays that value */
struct FoldCtx {
    std::map<std::string, std::vector<std::pair<Dnf, int64_t>>> phis;
    int n = 0;
};
thread_local FoldCtx* tFold = nullptr;
/* (rtScriptLoadProps) an object's members by their place: a read is "this.prop@<n>", a write onto one a store to
 * "prop@<n>", so a value handed to an event's argument object can be followed to where the event reads it */
thread_local bool tProps = false;

/* "<folded phi> <op> <whole number>": the conditions under which it holds; false: not one */
bool foldedTest(const std::string& s, Dnf& out) {
    const size_t sp = s.find(' ');
    if (tFold == nullptr || sp == std::string::npos) {
        return false;
    }
    const auto it = tFold->phis.find(s.substr(0, sp));
    const size_t sp2 = s.find(' ', sp + 1);
    if (it == tFold->phis.end() || sp2 == std::string::npos) {
        return false;
    }
    const std::string op = s.substr(sp + 1, sp2 - sp - 1);
    char* end = nullptr;
    const long long k = strtoll(s.c_str() + sp2 + 1, &end, 10);
    if (end == s.c_str() + sp2 + 1 || *end != '\0') {
        return false;
    }
    Dnf r = dFalse();
    for (const auto& item : it->second) {
        const int64_t v = item.second;
        const bool holds = op == "==" ? v == k : op == "!=" ? v != k : op == "<" ? v < k : op == "<=" ? v <= k :
                           op == ">" ? v > k : op == ">=" ? v >= k : false;
        if (op != "==" && op != "!=" && op != "<" && op != "<=" && op != ">" && op != ">=") {
            return false;
        }
        if (holds) {
            r = bOr(r, item.first);
        }
    }
    out = r;
    return true;
}

Dnf bAtom(const std::string& s0) {
    const std::string s = convertNo(s0);
    if (s.find(std::string(rtNameOf("#h6e2b9c6fa133570f")) + "()") != std::string::npos) {
        /* the debug code check: always "" (a release build) */
        if (s.find(" == ") != std::string::npos) {
            return endsWith(s, "== \"\"") ? dTrue() : dFalse();
        }
        if (s.find(" != ") != std::string::npos) {
            return endsWith(s, "!= \"\"") ? dFalse() : dTrue();
        }
    }
    if (Dnf folded; foldedTest(s, folded)) {
        return folded;
    }
    return Dnf(1, Term(1, (atomOf(s) << 1) | 1));
}

std::string litText(int lit) {
    const std::string& x = gAtoms[(size_t)(lit >> 1)];
    if (lit & 1) {
        return x;
    }
    static const char* const kOps[] = {" == ", " != ", " >= ", " <= ", " < ", " > "};
    static const char* const kNeg[] = {"!=", "==", "<", ">", ">=", "<="};
    for (int k = 0; k < 6; k++) {
        const size_t at = x.find(kOps[k]);
        if (at != std::string::npos) {
            return x.substr(0, at) + " " + kNeg[k] + " " + x.substr(at + strlen(kOps[k]));
        }
    }
    return "!" + x;
}

std::string bText(const Dnf& f) {
    if (f == dTrue()) {
        return "always";
    }
    if (f.empty()) {
        return "never";
    }
    std::vector<std::vector<std::string>> terms;
    for (const Term& t : f) {
        std::vector<std::string> v;
        for (int l : t) {
            v.push_back(litText(l));
        }
        std::sort(v.begin(), v.end());
        terms.push_back(v);
    }
    std::sort(terms.begin(), terms.end());
    std::string out;
    for (size_t i = 0; i < terms.size(); i++) {
        std::string j;
        for (size_t k = 0; k < terms[i].size(); k++) {
            j += (k ? " && " : "") + terms[i][k];
        }
        if (f.size() > 1 && terms[i].size() > 1) {
            j = "(" + j + ")";
        }
        out += (i ? " || " : "") + j;
    }
    return out;
}

/* ---- Python's number text ---- */
std::string pyRepr(double x) {
    if (std::isnan(x)) {
        return "nan";
    }
    if (std::isinf(x)) {
        return x < 0 ? "-inf" : "inf";
    }
    char buf[64];
    int prec = 1;
    for (; prec <= 17; prec++) {
        snprintf(buf, sizeof(buf), "%.*e", prec - 1, x);
        if (strtod(buf, nullptr) == x) {
            break;
        }
    }
    /* buf: [-]d.ddde[+-]X */
    std::string b(buf), digits;
    bool neg = false;
    size_t i = 0;
    if (b[i] == '-') {
        neg = true;
        i++;
    }
    const size_t e = b.find('e');
    for (; i < e; i++) {
        if (b[i] != '.') {
            digits += b[i];
        }
    }
    const int exp10 = atoi(b.c_str() + e + 1);
    while (digits.size() > 1 && digits.back() == '0') {
        digits.pop_back();
    }
    std::string out = neg ? "-" : "";
    if (x == 0) {
        return out + "0.0";
    }
    const int decpt = exp10 + 1;
    if (decpt <= -4 || decpt > 16) {
        out += digits.substr(0, 1);
        if (digits.size() > 1) {
            out += "." + digits.substr(1);
        }
        char eb[16];
        snprintf(eb, sizeof(eb), "e%c%02d", exp10 < 0 ? '-' : '+', exp10 < 0 ? -exp10 : exp10);
        return out + eb;
    }
    if (decpt <= 0) {
        return out + "0." + std::string((size_t)-decpt, '0') + digits;
    }
    if ((size_t)decpt >= digits.size()) {
        return out + digits + std::string((size_t)decpt - digits.size(), '0') + ".0";
    }
    return out + digits.substr(0, (size_t)decpt) + "." + digits.substr((size_t)decpt);
}

double f32(int64_t v) {
    const uint32_t u = (uint32_t)((uint64_t)v & 0xFFFFFFFFu);
    float f;
    memcpy(&f, &u, 4);
    return (double)f;
}

std::string i2s(int64_t v) {
    char b[32];
    snprintf(b, sizeof(b), "%lld", (long long)v);
    return b;
}

size_t cpLen(const std::string& s) {
    size_t n = 0;
    for (unsigned char c : s) {
        if ((c & 0xC0) != 0x80) {
            n++;
        }
    }
    return n;
}

/* ---- symbolic values ---- */
enum VK { K_CONST, K_STR, K_GLOB, K_EXPR, K_BOOL, K_REF, K_MARK, K_CMP, K_FN, K_NULL, K_LIST, K_ELEM };
struct Val;
typedef std::shared_ptr<const Val> VP;
struct Val {
    VK k;
    bool isF = false;
    int64_t i = 0;
    double d = 0;
    std::string s;
    Dnf b;
    int64_t var = 0, idx = 0;
    VP a, c;
    std::string op;
    Func* fn = nullptr;
    std::map<int64_t, VP> list;
};

VP mk(VK k) {
    auto v = std::make_shared<Val>();
    v->k = k;
    return v;
}
VP vInt(int64_t i) {
    auto v = std::make_shared<Val>();
    v->k = K_CONST;
    v->i = i;
    return v;
}
VP vFloat(double d) {
    auto v = std::make_shared<Val>();
    v->k = K_CONST;
    v->isF = true;
    v->d = d;
    return v;
}
VP vText(VK k, const std::string& s) {
    auto v = std::make_shared<Val>();
    v->k = k;
    v->s = s;
    return v;
}
VP vBool(const Dnf& b) {
    auto v = std::make_shared<Val>();
    v->k = K_BOOL;
    v->b = b;
    return v;
}
VP vVar(VK k, int64_t var) {
    auto v = std::make_shared<Val>();
    v->k = k;
    v->var = var;
    return v;
}
VP vElem(int64_t var, int64_t idx) {
    auto v = std::make_shared<Val>();
    v->k = K_ELEM;
    v->var = var;
    v->idx = idx;
    return v;
}
VP vFn(Func* f) {
    auto v = std::make_shared<Val>();
    v->k = K_FN;
    v->fn = f;
    return v;
}
VP vCmp(const VP& a, const VP& b, const char* op) {
    auto v = std::make_shared<Val>();
    v->k = K_CMP;
    v->a = a;
    v->c = b;
    v->op = op;
    return v;
}
VP vExpr(const std::string& s) { return vText(K_EXPR, s); }
VP vExprVar(int64_t k) { return vExpr("v" + i2s(k)); }

bool numEq(const Val& a, const Val& b) {
    if (!a.isF && !b.isF) {
        return a.i == b.i;
    }
    const double x = a.isF ? a.d : (double)a.i, y = b.isF ? b.d : (double)b.i;
    return x == y;
}
bool numIs(const Val& a, int v) { return a.isF ? a.d == (double)v : a.i == v; }

bool veq(const VP& x, const VP& y);
bool veq(const VP& x, const VP& y) {
    if (!x || !y) {
        return !x && !y;
    }
    if (x == y) {
        return true;
    }
    if (x->k != y->k) {
        return false;
    }
    switch (x->k) {
    case K_CONST:
        return numEq(*x, *y);
    case K_STR:
    case K_GLOB:
    case K_EXPR:
        return x->s == y->s;
    case K_BOOL:
        return x->b == y->b;
    case K_REF:
    case K_MARK:
        return x->var == y->var;
    case K_CMP:
        return veq(x->a, y->a) && veq(x->c, y->c) && x->op == y->op;
    case K_FN:
        return x->fn == y->fn;
    case K_NULL:
        return true;
    case K_LIST: {
        if (x->list.size() != y->list.size()) {
            return false;
        }
        for (auto it = x->list.begin(), jt = y->list.begin(); it != x->list.end(); ++it, ++jt) {
            if (it->first != jt->first || !veq(it->second, jt->second)) {
                return false;
            }
        }
        return true;
    }
    case K_ELEM:
        return x->var == y->var && x->idx == y->idx;
    }
    return false;
}

typedef std::map<int64_t, VP> Vars; /* (a present key may hold nothing: Python's None) */
VP vget(const Vars& v, int64_t k) {
    auto it = v.find(k);
    return it == v.end() ? VP() : it->second;
}
VP vgetd(const Vars& v, int64_t k, const VP& dflt) {
    auto it = v.find(k);
    return it == v.end() ? dflt : it->second;
}
const Val& must(const VP& v) {
    if (!v) {
        throw PyErr();
    }
    return *v;
}

struct State {
    Vars vars;
    std::vector<std::pair<VP, int>> stack;
    VP reg;
};

struct Stmt {
    bool call; /* else a store */
    Dnf guard;
    bool extra;
    std::string text;      /* stores */
    std::string name, val; /* stores' extra */
    Func* fn = nullptr;    /* calls' extra */
    std::vector<std::string> args;
};

struct Cond {
    int type = 0; /* 0 none, 1 condition, 2 switch */
    Dnf d;
    std::string sw;
    int64_t base = 0;
};

const int EK_NONE = -1, EK_T = -2, EK_F = -3; /* else a switch case index */

bool isJump(int op) {
    return op == OP_JMP || op == OP_JZ || op == OP_JNZ || op == OP_JS || op == OP_JNS || op == OP_JP || op == OP_JNP ||
           op == OP_JLowZ || op == OP_JLowNZ;
}

bool pure(const std::string& name) {
    static const char* const kPre[] = {"Get", "Is", "Check", "Compare", "get_", "op", "Has", "Find", "Calc", "Search",
                                       "Count", "Exist", "Convert"};
    for (const char* p : kPre) {
        if (startsWith(name, p)) {
            return true;
        }
    }
    return false;
}

std::string replaceAll(std::string s, const std::string& from, const std::string& to) {
    size_t p = 0;
    while ((p = s.find(from, p)) != std::string::npos) {
        s.replace(p, from.size(), to);
        p += to.size();
    }
    return s;
}
std::string rstripAmp(std::string s) {
    while (!s.empty() && s.back() == '&') {
        s.pop_back();
    }
    return s;
}
bool isDigits(const std::string& s, size_t from, size_t to) {
    if (from >= to) {
        return false;
    }
    for (size_t i = from; i < to; i++) {
        if (s[i] < '0' || s[i] > '9') {
            return false;
        }
    }
    return true;
}
/* ^-?\d+$ */
bool isInt(const std::string& s) { return isDigits(s, !s.empty() && s[0] == '-' ? 1 : 0, s.size()); }
/* ^-?\d+(\.\d+)?$ */
bool isNum(const std::string& s) {
    const size_t st = !s.empty() && s[0] == '-' ? 1 : 0;
    const size_t dot = s.find('.', st);
    if (dot == std::string::npos) {
        return isDigits(s, st, s.size());
    }
    return isDigits(s, st, dot) && isDigits(s, dot + 1, s.size());
}

struct Module;

struct Decomp {
    Reader* r;
    std::map<std::string, std::string> consts;
    std::set<std::string> refClass;

    explicit Decomp(Reader* rd) : r(rd) {
        for (TypeRec* c : r->classes) {
            refClass.insert(c->name);
        }
        /* constant globals: const int/float, and string globals set to a story step */
        for (const GlobalDecl& g : r->globals) {
            const std::string ts = dtStr(g.dt);
            if (g.init == nullptr || (ts != "const int" && ts != "const float" && ts != "string" &&
                                      ts != "const string" && ts != "const uint")) {
                continue;
            }
            std::vector<Stmt> st;
            try {
                st = run(g.init);
            } catch (...) {
                continue;
            }
            for (const Stmt& s : st) {
                if (s.call || !startsWith(s.text, (g.name + " = ").c_str())) {
                    continue;
                }
                const std::string val = s.text.substr(g.name.size() + 3);
                bool m = false;
                std::string grp;
                if (startsWith(val, "string(") && endsWith(val, ")") && val.size() >= 8) {
                    std::string in = val.substr(7, val.size() - 8);
                    if (!in.empty() && in[0] == '"') {
                        in = in.substr(1);
                    }
                    if (!in.empty() && in.back() == '"') {
                        in.pop_back();
                    }
                    if (in.find('"') == std::string::npos) {
                        m = true;
                        grp = in;
                    }
                }
                if (!m && val.size() >= 2 && val[0] == '"' && val.back() == '"' &&
                    val.find('\n') == std::string::npos) {
                    m = true;
                    grp = val.substr(1, val.size() - 2);
                }
                const bool isStr = ts.find("string") != std::string::npos;
                if (m && isStr) {
                    if (grp.size() >= 4 && startsWith(grp, "STG") && grp[3] >= '0' && grp[3] <= '9') {
                        consts[g.name] = grp;
                    }
                } else if (ts == "const float" && isInt(val)) {
                    consts[g.name] = pyRepr(f32(strtoll(val.c_str(), nullptr, 10)));
                } else if (isNum(val) && !isStr) {
                    consts[g.name] = val;
                }
            }
        }
    }

    /* ---- rendering ---- */
    std::string text(const VP& v, const Vars& vars) const {
        if (!v) {
            return "?";
        }
        switch (v->k) {
        case K_CONST:
            return v->isF ? pyRepr(v->d) : i2s(v->i);
        case K_STR:
            return "\"" + v->s + "\"";
        case K_GLOB: {
            auto it = consts.find(v->s);
            return it != consts.end() ? it->second : v->s;
        }
        case K_EXPR:
            return v->s;
        case K_BOOL:
            return bText(v->b);
        case K_REF:
        case K_MARK: {
            const VP inner = vget(vars, v->var);
            if (inner && inner->k != K_REF && inner->k != K_MARK) {
                return text(inner, vars);
            }
            return "v" + i2s(v->var);
        }
        case K_CMP:
            return "cmp(" + text(v->a, vars) + "," + text(v->c, vars) + ")";
        case K_FN:
            return "@" + v->fn->qual;
        case K_LIST: {
            std::string s = "[";
            bool first = true;
            for (const auto& kv : v->list) {
                s += (first ? "" : ", ") + text(kv.second, vars);
                first = false;
            }
            return s + "]";
        }
        case K_ELEM:
            return "v" + i2s(v->var) + "[" + i2s(v->idx) + "]";
        case K_NULL:
            return "null";
        }
        return "?";
    }

    Dnf toBool(const VP& v, const Vars& vars) const {
        if (!v) {
            return bAtom("?");
        }
        if (v->k == K_BOOL) {
            return v->b;
        }
        if (v->k == K_CONST) {
            const bool t = v->isF ? v->d != 0 : v->i != 0;
            return t ? dTrue() : dFalse();
        }
        if (v->k == K_REF || v->k == K_MARK) {
            const VP inner = vget(vars, v->var);
            if (inner && inner->k != K_REF && inner->k != K_MARK) {
                return toBool(inner, vars);
            }
        }
        return bAtom(text(v, vars));
    }

    Dnf cmpCond(const VP& c, const char* op, const Vars& vars) const {
        if (c && c->k == K_CMP) {
            const Val& a = must(c->a);
            const Val& b = must(c->c);
            const bool ab = a.k == K_BOOL || (a.k == K_CONST && (numIs(a, 0) || numIs(a, 1)));
            const bool bb = b.k == K_BOOL || (b.k == K_CONST && (numIs(b, 0) || numIs(b, 1)));
            if ((strcmp(op, "==") == 0 || strcmp(op, "!=") == 0) && ab && bb && (a.k == K_BOOL || b.k == K_BOOL)) {
                const Dnf A = toBool(c->a, vars), B = toBool(c->c, vars);
                const Dnf eq = bOr(bAnd(A, B), bAnd(bNot(A), bNot(B)));
                return strcmp(op, "==") == 0 ? eq : bNot(eq);
            }
            return bAtom(text(c->a, vars) + " " + op + " " + text(c->c, vars));
        }
        const Dnf B = toBool(c, vars);
        if (strcmp(op, "==") == 0) {
            return bNot(B);
        }
        if (strcmp(op, "!=") == 0) {
            return B;
        }
        return bAtom(text(c, vars) + " " + op + " 0");
    }

    /* ---- function helpers ---- */
    bool isValueType(const TypeInfo* ti) const {
        if (ti == nullptr) {
            return false;
        }
        if (ti->kind == 'a' || ti->kind == 'l') {
            return false;
        }
        static const char* const kRef[] = {"array", "any", "dictionary", "grid", "ref", "weakref", "list"};
        for (const char* n : kRef) {
            if (ti->name == n) {
                return false;
            }
        }
        if (refClass.count(ti->name) || ti->kind == 'c') {
            return false;
        }
        auto it = r->types.find(ti->name);
        if (it != r->types.end() && (it->second->flags & (OBJ_FUNCDEF | OBJ_ENUM | OBJ_TYPEDEF))) {
            return false;
        }
        return true;
    }
    bool hiddenRet(const Func* f) const {
        const DataType* rt = f->ret;
        return rt != nullptr && rt->ti != nullptr && !(rt->bits & 1) && !(rt->bits & 4) && isValueType(rt->ti);
    }
    static int psize(const DataType* dt) {
        if (dt == nullptr) {
            throw PyErr();
        }
        if (dt->ti == nullptr && !(dt->bits & 4)) {
            const char* n = tokName(dt->tok);
            if (strcmp(n, "int64") == 0 || strcmp(n, "uint64") == 0 || strcmp(n, "double") == 0) {
                return 2;
            }
        }
        if (dt->ti == nullptr && strcmp(tokName(dt->tok), "?") == 0) {
            return 2;
        }
        return 1;
    }
    static int paramsSize(const Func* f) {
        int n = 0;
        for (const DataType* p : f->params) {
            n += psize(p);
        }
        return n;
    }
    static bool retIs(const Func* f, const char* tok) { return f->ret != nullptr && strcmp(tokName(f->ret->tok), tok) == 0; }

    /* ---- the statement reader ---- */
    struct EdgeInfo {
        Dnf eg;
        std::shared_ptr<State> st;
    };

    Dnf edgeCond(const Cond* cond, int kind) const {
        if (cond == nullptr || cond->type == 0) {
            return kind == EK_T ? bAtom("<?>") : bNot(bAtom("<?>"));
        }
        if (kind >= 0) {
            if (cond->type != 2) {
                throw PyErr();
            }
            return bAtom(cond->sw + " == " + i2s(cond->base + kind));
        }
        if (cond->type != 1) {
            throw PyErr();
        }
        return kind == EK_T ? cond->d : bNot(cond->d);
    }

    std::vector<Stmt> run(Func* f) {
        if (f == nullptr || !f->hasBc) {
            throw PyErr();
        }
        const std::vector<Ins>& bc = f->bc;
        const int n = (int)bc.size();
        std::set<int64_t> lead;
        lead.insert(0);
        std::map<int, std::vector<int>> jmppTab;
        for (int i = 0; i < n; i++) {
            const int op = bc[(size_t)i].op;
            if (isJump(op)) {
                lead.insert(i + 1 + bc[(size_t)i].a[0]);
                lead.insert(i + 1);
            } else if (op == OP_RET) {
                lead.insert(i + 1);
            } else if (op == OP_JMPP) {
                int k = i + 1;
                std::vector<int> tab;
                while (k < n && bc[(size_t)k].op == OP_JMP) {
                    tab.push_back(k);
                    lead.insert(k);
                    k++;
                }
                jmppTab[i] = tab;
                lead.insert(i + 1);
            }
        }
        std::vector<int> leaders;
        for (int64_t x : lead) {
            if (x < n) {
                if (x < 0) {
                    throw PyErr();
                }
                leaders.push_back((int)x);
            }
        }
        std::map<int, int> blocks;
        for (size_t bi = 0; bi < leaders.size(); bi++) {
            blocks[leaders[bi]] = bi + 1 < leaders.size() ? leaders[bi + 1] : n;
        }
        struct Edge {
            int64_t t;
            int kind;
        };
        std::map<int, std::vector<Edge>> succ;
        for (const auto& be : blocks) {
            const int e = be.second;
            const Ins& last = bc[(size_t)e - 1];
            std::vector<Edge>& out = succ[be.first];
            if (last.op == OP_JMP) {
                out.push_back({e + last.a[0], EK_NONE});
            } else if (isJump(last.op)) {
                out.push_back({e + last.a[0], EK_T});
                out.push_back({e, EK_F});
            } else if (last.op == OP_RET) {
            } else if (last.op == OP_JMPP) {
                const std::vector<int>& tab = jmppTab[e - 1];
                for (size_t k = 0; k < tab.size(); k++) {
                    out.push_back({tab[k], (int)k});
                }
            } else if (e < n) {
                out.push_back({e, EK_NONE});
            }
        }
        auto succOf = [&](int64_t b) -> const std::vector<Edge>& {
            auto it = succ.find((int)b);
            if (b < 0 || b > n || it == succ.end()) {
                throw PyErr();
            }
            return it->second;
        };
        /* reverse postorder from 0, back edges */
        std::vector<int> order;
        std::set<int> seen, onstack;
        std::set<std::pair<int, int>> back;
        {
            std::vector<std::pair<int, size_t>> stack;
            succOf(0);
            stack.push_back(std::make_pair(0, (size_t)0));
            seen.insert(0);
            onstack.insert(0);
            while (!stack.empty()) {
                const int node = stack.back().first;
                const std::vector<Edge>& sv = succOf(node);
                if (stack.back().second >= sv.size()) {
                    stack.pop_back();
                    onstack.erase(node);
                    order.push_back(node);
                    continue;
                }
                const int64_t v = sv[stack.back().second++].t;
                if (v >= 0 && v <= n && onstack.count((int)v)) {
                    back.insert(std::make_pair(node, (int)v));
                } else if (v < 0 || v > n || !seen.count((int)v)) {
                    succOf(v); /* (KeyError: not a block) */
                    seen.insert((int)v);
                    onstack.insert((int)v);
                    stack.push_back(std::make_pair((int)v, (size_t)0));
                }
            }
        }
        std::vector<int> rpo(order.rbegin(), order.rend());
        std::vector<int> reach(rpo.begin(), rpo.end());
        std::sort(reach.begin(), reach.end());
        std::map<int, std::vector<int>> preds;
        std::map<int, std::vector<std::pair<int, int>>> allpreds;
        for (int s : reach) {
            for (const Edge& ed : succ[s]) {
                allpreds[(int)ed.t].push_back(std::make_pair(s, ed.kind));
                if (!back.count(std::make_pair(s, (int)ed.t))) {
                    preds[(int)ed.t].push_back(s);
                }
            }
        }
        /* loops: variables written in a natural loop become opaque at its header */
        std::map<int, std::set<int64_t>> loopVars;
        for (const auto& be : back) {
            const int tail = be.first, head = be.second;
            std::set<int> body;
            body.insert(head);
            std::vector<int> work(1, tail);
            while (!work.empty()) {
                const int x = work.back();
                work.pop_back();
                if (body.count(x)) {
                    continue;
                }
                body.insert(x);
                for (const auto& pk : allpreds[x]) {
                    work.push_back(pk.first);
                }
            }
            std::set<int64_t>& vs = loopVars[head];
            for (int b : body) {
                for (int i = b; i < blocks[b]; i++) {
                    const Ins& in = bc[(size_t)i];
                    const int fl = kBc[in.op].flags;
                    if ((fl & RS_WW) || in.op == OP_IncVi || in.op == OP_DecVi || in.op == OP_NOT ||
                        ((fl & RS_RW) && (in.op == OP_NEGi || in.op == OP_NEGf || in.op == OP_iTOf || in.op == OP_fTOi))) {
                        vs.insert(in.a[0]);
                    }
                }
            }
        }
        /* post-dominators over the reached blocks (bitsets), virtual exit = B */
        const int B = (int)reach.size();
        std::map<int, int> ix;
        for (int k = 0; k < B; k++) {
            ix[reach[(size_t)k]] = k;
        }
        const int EXIT = B;
        const size_t W = (size_t)(B + 1 + 63) / 64;
        std::vector<std::vector<int>> psucc((size_t)B);
        std::vector<std::vector<int>> rev((size_t)B + 1);
        for (int k = 0; k < B; k++) {
            for (const Edge& ed : succ[reach[(size_t)k]]) {
                const int t = ix.at((int)ed.t);
                psucc[(size_t)k].push_back(t);
                rev[(size_t)t].push_back(k);
            }
        }
        std::vector<char> canexit((size_t)B, 0);
        {
            std::vector<int> work;
            for (int k = 0; k < B; k++) {
                if (psucc[(size_t)k].empty()) {
                    work.push_back(k);
                }
            }
            while (!work.empty()) {
                const int x = work.back();
                work.pop_back();
                if (canexit[(size_t)x]) {
                    continue;
                }
                canexit[(size_t)x] = 1;
                for (int p : rev[(size_t)x]) {
                    work.push_back(p);
                }
            }
        }
        for (int k = 0; k < B; k++) {
            if (psucc[(size_t)k].empty() || !canexit[(size_t)k]) {
                psucc[(size_t)k].push_back(EXIT);
            }
        }
        std::vector<std::vector<uint64_t>> pdom((size_t)B + 1, std::vector<uint64_t>(W, ~0ull));
        auto bset = [](std::vector<uint64_t>& v, int i) { v[(size_t)i >> 6] |= 1ull << (i & 63); };
        auto bhas = [](const std::vector<uint64_t>& v, int i) { return (v[(size_t)i >> 6] >> (i & 63)) & 1; };
        std::fill(pdom[(size_t)EXIT].begin(), pdom[(size_t)EXIT].end(), 0ull);
        bset(pdom[(size_t)EXIT], EXIT);
        for (int k = 0; k <= B; k++) { /* (only bits 0..B are meaningful) */
            if ((B + 1) & 63) {
                pdom[(size_t)k][W - 1] &= (1ull << ((B + 1) & 63)) - 1;
            }
        }
        for (bool changed = true; changed;) {
            changed = false;
            for (int s0 : order) {
                const int s = ix[s0];
                std::vector<uint64_t> inter(W, ~0ull);
                for (int t : psucc[(size_t)s]) {
                    for (size_t w = 0; w < W; w++) {
                        inter[w] &= pdom[(size_t)t][w];
                    }
                }
                bset(inter, s);
                if (inter != pdom[(size_t)s]) {
                    pdom[(size_t)s] = inter;
                    changed = true;
                }
            }
        }
        std::vector<int> ip((size_t)B, EXIT);
        for (int s = 0; s < B; s++) {
            std::vector<int> cands;
            for (int c = 0; c <= B; c++) {
                if (c != s && bhas(pdom[(size_t)s], c)) {
                    cands.push_back(c);
                }
            }
            for (int c : cands) {
                bool ok = true;
                for (int d : cands) {
                    if (c != d && !bhas(pdom[(size_t)c], d)) {
                        ok = false;
                        break;
                    }
                }
                if (ok) {
                    ip[(size_t)s] = c;
                    break;
                }
            }
        }
        std::vector<std::vector<std::pair<int, int>>> cdeps((size_t)B);
        for (int a = 0; a < B; a++) {
            for (const Edge& ed : succ[reach[(size_t)a]]) {
                if (ed.kind == EK_NONE) {
                    continue;
                }
                int x = ix.at((int)ed.t);
                const int stop = ip[(size_t)a];
                int guard = 0;
                while (x != stop && x != EXIT && guard < 10000) {
                    cdeps[(size_t)x].push_back(std::make_pair(reach[(size_t)a], ed.kind));
                    x = ip[(size_t)x];
                    guard++;
                }
            }
        }
        std::map<std::pair<int, int>, EdgeInfo> edgeInfo;
        std::map<int, Dnf> guardOf;
        std::map<int, Cond> conds;
        std::vector<Stmt> stmts;
        std::map<int, int> rpoPos;
        for (size_t k = 0; k < rpo.size(); k++) {
            rpoPos[rpo[k]] = (int)k;
        }
        for (int s : rpo) {
            std::vector<const EdgeInfo*> ins;
            for (int p : preds[s]) {
                auto it = edgeInfo.find(std::make_pair(p, s));
                if (it != edgeInfo.end() && !it->second.eg.empty()) {
                    ins.push_back(&it->second);
                }
            }
            State st;
            if (s == 0) {
            } else if (ins.empty()) {
                continue;
            } else {
                st = merge(ins);
            }
            auto lv = loopVars.find(s);
            if (lv != loopVars.end()) {
                for (int64_t v : lv->second) {
                    st.vars[v] = vExpr("loop_v" + i2s(v));
                }
            }
            Dnf g;
            try {
                g = dFalse();
                int used = 0;
                for (const auto& ak : cdeps[(size_t)ix[s]]) {
                    auto gi = guardOf.find(ak.first);
                    if (gi == guardOf.end() || rpoPos[ak.first] >= rpoPos[s]) {
                        continue;
                    }
                    used++;
                    auto ci = conds.find(ak.first);
                    g = bOr(g, bAnd(gi->second, edgeCond(ci == conds.end() ? nullptr : &ci->second, ak.second)));
                }
                if (!used) {
                    g = dTrue();
                }
            } catch (const Complex&) {
                g = bAtom("<complex>");
            }
            guardOf[s] = g;
            Cond cond;
            try {
                State out = st;
                execBlock(f, bc, s, blocks[s], out, g, stmts, cond);
                st = std::move(out);
            } catch (const Complex&) {
                cond = Cond();
            }
            conds[s] = cond;
            auto stp = std::make_shared<State>(std::move(st));
            for (const Edge& ed : succ[s]) {
                if (back.count(std::make_pair(s, (int)ed.t))) {
                    continue;
                }
                Dnf eg;
                try {
                    eg = ed.kind != EK_NONE ? bAnd(g, edgeCond(&conds[s], ed.kind)) : g;
                } catch (const Complex&) {
                    eg = bAtom("<complex>");
                }
                EdgeInfo& ei = edgeInfo[std::make_pair(s, (int)ed.t)];
                ei.eg = eg;
                ei.st = stp;
            }
        }
        return stmts;
    }

    struct PhiItem {
        const Dnf* g;
        VP v;
        const Vars* vs;
    };
    VP phi(const std::vector<PhiItem>& items, const std::string& name) const {
        try {
            bool allOk = true, anyBool = false, has0 = false, has1 = false;
            for (const PhiItem& it : items) {
                if (!it.v || !(it.v->k == K_BOOL || (it.v->k == K_CONST && (numIs(*it.v, 0) || numIs(*it.v, 1))))) {
                    allOk = false;
                    break;
                }
                if (it.v->k == K_BOOL) {
                    anyBool = true;
                } else if (numIs(*it.v, 0)) {
                    has0 = true;
                } else {
                    has1 = true;
                }
            }
            if (allOk && (anyBool || (has0 && has1))) {
                Dnf res = dFalse();
                for (const PhiItem& it : items) {
                    res = bOr(res, bAnd(*it.g, toBool(it.v, *it.vs)));
                }
                return vBool(res);
            }
        } catch (const Complex&) {
        }
        if (tFold != nullptr) {
            /* (rtScriptLoadFolded) whole numbers, or folded phis, on every way in: each number with its condition */
            std::vector<std::pair<Dnf, int64_t>> got;
            bool ok = true;
            try {
                for (const PhiItem& it : items) {
                    if (it.v && it.v->k == K_CONST && !it.v->isF) {
                        got.emplace_back(*it.g, it.v->i);
                        continue;
                    }
                    const auto f = it.v && it.v->k == K_EXPR ? tFold->phis.find(it.v->s) : tFold->phis.end();
                    if (f == tFold->phis.end()) {
                        ok = false;
                        break;
                    }
                    for (const auto& sub : f->second) {
                        got.emplace_back(bAnd(*it.g, sub.first), sub.second);
                    }
                }
            } catch (const Complex&) {
                ok = false;
            }
            if (ok && !got.empty()) {
                const std::string nm = name + "~" + i2s(++tFold->n);
                tFold->phis[nm] = std::move(got);
                return vExpr(nm);
            }
        }
        std::set<std::string> txt;
        for (const PhiItem& it : items) {
            txt.insert(text(it.v, *it.vs));
        }
        bool small = txt.size() <= 3;
        for (const std::string& t : txt) {
            if (cpLen(t) >= 40 || t.find("phi") != std::string::npos) {
                small = false;
            }
        }
        if (small) {
            std::string s = "phi(";
            bool first = true;
            for (const std::string& t : txt) {
                s += (first ? "" : " | ") + t;
                first = false;
            }
            return vExpr(s + ")");
        }
        return vExpr(name);
    }

    State merge(const std::vector<const EdgeInfo*>& ins) const {
        if (ins.size() == 1) {
            return *ins[0]->st;
        }
        State out;
        std::set<int64_t> allv;
        for (const EdgeInfo* e : ins) {
            for (const auto& kv : e->st->vars) {
                allv.insert(kv.first);
            }
        }
        for (int64_t k : allv) {
            const VP v0 = vget(ins[0]->st->vars, k);
            bool same = true;
            for (const EdgeInfo* e : ins) {
                if (!veq(vget(e->st->vars, k), v0)) {
                    same = false;
                    break;
                }
            }
            if (same) {
                out.vars[k] = v0;
            } else {
                std::vector<PhiItem> items;
                for (const EdgeInfo* e : ins) {
                    items.push_back({&e->eg, vget(e->st->vars, k), &e->st->vars});
                }
                out.vars[k] = phi(items, "phi_v" + i2s(k));
            }
        }
        size_t depth = SIZE_MAX;
        for (const EdgeInfo* e : ins) {
            depth = std::min(depth, e->st->stack.size());
        }
        for (size_t i = 0; i < depth; i++) {
            const auto& v0 = ins[0]->st->stack[i];
            bool same = true;
            for (const EdgeInfo* e : ins) {
                const auto& vi = e->st->stack[i];
                if (!veq(vi.first, v0.first) || vi.second != v0.second) {
                    same = false;
                    break;
                }
            }
            if (same) {
                out.stack.push_back(v0);
            } else {
                std::vector<PhiItem> items;
                for (const EdgeInfo* e : ins) {
                    items.push_back({&e->eg, e->st->stack[i].first, &e->st->vars});
                }
                out.stack.push_back(std::make_pair(phi(items, "phi"), v0.second));
            }
        }
        bool same = true;
        for (const EdgeInfo* e : ins) {
            if (!veq(e->st->reg, ins[0]->st->reg)) {
                same = false;
                break;
            }
        }
        if (same) {
            out.reg = ins[0]->st->reg;
        } else {
            std::vector<PhiItem> items;
            for (const EdgeInfo* e : ins) {
                items.push_back({&e->eg, e->st->reg, &e->st->vars});
            }
            out.reg = phi(items, "phi");
        }
        return out;
    }

    static VP pop(State& st) {
        if (st.stack.empty()) {
            throw IdxErr();
        }
        VP v = st.stack.back().first;
        st.stack.pop_back();
        return v;
    }
    static std::vector<VP> popN(State& st, int n) {
        std::vector<VP> out;
        int got = 0;
        while (got < n) {
            if (st.stack.empty()) {
                throw IdxErr();
            }
            out.push_back(st.stack.back().first);
            got += st.stack.back().second;
            st.stack.pop_back();
        }
        return out;
    }
    static long findAt(const State& st, int64_t off) {
        int64_t pos = 0;
        for (long idx = (long)st.stack.size() - 1; idx >= 0; idx--) {
            if (pos == off) {
                return idx;
            }
            pos += st.stack[(size_t)idx].second;
        }
        return -1;
    }
    const GlobalDecl* usedGlobal(int64_t ptr) const {
        if (!(ptr & 1)) {
            return nullptr;
        }
        const int64_t i = ptr >> 1;
        if (i < 0 || i >= (int64_t)r->usedGlobals.size()) {
            throw PyErr();
        }
        return &r->usedGlobals[(size_t)i];
    }
    template <class T> static const T& at(const std::vector<T>& v, int64_t i) {
        if (i < 0 || i >= (int64_t)v.size()) {
            throw PyErr();
        }
        return v[(size_t)i];
    }
    static bool fltBits(int64_t v) {
        const uint32_t u = (uint32_t)((uint64_t)v & 0xFFFFFFFFu);
        return (0x3a000000u < u && u < 0x50000000u) || (0xba000000u < u && u < 0xd0000000u);
    }
    static void listSet(Vars& vars, int64_t var, int64_t idx, const VP& val) {
        const VP lv = vget(vars, var);
        if (lv && lv->k == K_LIST) {
            auto nl = std::make_shared<Val>(*lv);
            nl->list[idx] = val ? val : vExpr("?");
            vars[var] = nl;
        }
    }

    void execBlock(Func* f, const std::vector<Ins>& bc, int s, int e, State& st, const Dnf& g, std::vector<Stmt>& stmts,
                   Cond& cond) const {
        (void)f;
        Vars& vars = st.vars;
        auto T = [&](const VP& v) { return text(v, vars); };
        auto store = [&](const std::string& name, const std::string& val) {
            Stmt x;
            x.call = false;
            x.guard = g;
            x.extra = true;
            x.text = name + " = " + val;
            x.name = name;
            x.val = val;
            stmts.push_back(x);
        };
        auto push = [&](const VP& v, int size) { st.stack.push_back(std::make_pair(v, size)); };
        for (int i = s; i < e; i++) {
            const Ins& in = bc[(size_t)i];
            const int64_t* a = in.a;
            const int op = in.op;
            switch (op) {
            case OP_SUSPEND:
            case OP_CHKREF:
            case OP_ChkRefS:
            case OP_ChkNullV:
            case OP_ChkNullS:
            case OP_JitEntry:
            case OP_ClrHi:
            case OP_RDSPtr:
            case OP_JMP:
            case OP_FREE:
            case OP_SetListSize:
            case OP_SetListType:
                break;
            case OP_PSF:
                push(vVar(K_REF, a[0]), 1);
                break;
            case OP_PshV4:
            case OP_PshVPtr:
                push(vgetd(vars, a[0], vExprVar(a[0])), 1);
                break;
            case OP_PshV8:
                push(vgetd(vars, a[0], vExprVar(a[0])), 2);
                break;
            case OP_PshC4:
                push(fltBits(a[0]) ? vFloat(f32(a[0])) : vInt((int32_t)(uint32_t)((uint64_t)a[0] & 0xFFFFFFFFu)), 1);
                break;
            case OP_PshC8:
                push(vInt(a[0]), 2);
                break;
            case OP_PGA:
            case OP_PshGPtr:
            case OP_PshG4: {
                const GlobalDecl* gl = usedGlobal(a[0]);
                push(gl != nullptr ? vText(K_GLOB, gl->name) : vText(K_STR, at(r->usedStrings, a[0] >> 1)), 1);
                break;
            }
            case OP_PshNull:
                push(mk(K_NULL), 1);
                break;
            case OP_VAR:
                push(vVar(K_MARK, a[0]), 1);
                break;
            case OP_GETOBJ:
            case OP_GETOBJREF:
            case OP_GETREF: {
                const long idx = findAt(st, a[0]);
                if (idx >= 0) {
                    const Val& v = must(st.stack[(size_t)idx].first);
                    if (v.k == K_MARK) {
                        const int64_t vn = v.var;
                        st.stack[(size_t)idx] =
                            std::make_pair(op == OP_GETREF ? vVar(K_REF, vn) : vgetd(vars, vn, vExprVar(vn)), 1);
                    }
                }
                break;
            }
            case OP_PopPtr:
                pop(st);
                break;
            case OP_PshRPtr:
                push(st.reg ? st.reg : vExpr("reg"), 1);
                break;
            case OP_PopRPtr:
                st.reg = pop(st);
                break;
            case OP_SwapPtr: {
                VP x = pop(st), y = pop(st);
                push(x, 1);
                push(y, 1);
                break;
            }
            case OP_SetV1:
            case OP_SetV2:
            case OP_SetV4:
                vars[a[0]] = op == OP_SetV4 && fltBits(a[1]) ? vFloat(f32(a[1])) : vInt(a[1]);
                break;
            case OP_SetV8:
                vars[a[0]] = vInt(a[1]);
                break;
            case OP_CpyVtoV4:
            case OP_CpyVtoV8:
                vars[a[0]] = vgetd(vars, a[1], vExprVar(a[1]));
                break;
            case OP_CpyRtoV4:
            case OP_CpyRtoV8:
                vars[a[0]] = st.reg ? st.reg : vExpr("reg");
                break;
            case OP_CpyVtoR4:
            case OP_CpyVtoR8:
                st.reg = vgetd(vars, a[0], vExprVar(a[0]));
                break;
            case OP_CpyGtoV4:
            case OP_LdGRdR4: {
                const GlobalDecl* gl = usedGlobal(a[1]);
                vars[a[0]] = vText(K_GLOB, gl ? gl->name : "?");
                break;
            }
            case OP_CpyVtoG4: {
                const GlobalDecl* gl = usedGlobal(a[1]);
                store(gl ? gl->name : "?", T(vget(vars, a[0])));
                break;
            }
            case OP_SetG4: {
                const GlobalDecl* gl = usedGlobal(a[0]);
                store(gl ? gl->name : "?", i2s(a[1]));
                break;
            }
            case OP_LDG: {
                const GlobalDecl* gl = usedGlobal(a[0]);
                st.reg = vText(K_GLOB, gl ? gl->name : "?");
                break;
            }
            case OP_LDV:
                st.reg = vVar(K_REF, a[0]);
                break;
            case OP_RDR1:
            case OP_RDR2:
            case OP_RDR4:
            case OP_RDR8:
                vars[a[0]] = st.reg ? st.reg : vExpr("*reg");
                break;
            case OP_WRTV1:
            case OP_WRTV2:
            case OP_WRTV4:
            case OP_WRTV8:
                if (tProps && st.reg && st.reg->k == K_EXPR && st.reg->s.compare(0, 10, "this.prop@") == 0) {
                    store(st.reg->s.substr(5), T(vget(vars, a[0])));
                } else if (st.reg && st.reg->k == K_GLOB) {
                    store(st.reg->s, T(vget(vars, a[0])));
                } else if (st.reg && st.reg->k == K_REF) {
                    const VP v = vget(vars, a[0]);
                    vars[st.reg->var] = v;
                } else if (st.reg && st.reg->k == K_ELEM) {
                    listSet(vars, st.reg->var, st.reg->idx, vget(vars, a[0]));
                }
                break;
            case OP_NOT:
                vars[a[0]] = vBool(bNot(toBool(vget(vars, a[0]), vars)));
                break;
            case OP_CMPi:
            case OP_CMPu:
            case OP_CMPf:
            case OP_CMPd:
            case OP_CMPi64:
            case OP_CMPu64:
            case OP_CmpPtr:
                st.reg = vCmp(vgetd(vars, a[0], vExprVar(a[0])), vgetd(vars, a[1], vExprVar(a[1])), kBc[op].name);
                break;
            case OP_CMPIi:
            case OP_CMPIu:
                st.reg = vCmp(vgetd(vars, a[0], vExprVar(a[0])), vInt(a[1]), kBc[op].name);
                break;
            case OP_CMPIf:
                st.reg = vCmp(vgetd(vars, a[0], vExprVar(a[0])), vFloat(f32(a[1])), kBc[op].name);
                break;
            case OP_TZ:
            case OP_TNZ:
            case OP_TS:
            case OP_TNS:
            case OP_TP:
            case OP_TNP: {
                const char* o = op == OP_TZ ? "==" : op == OP_TNZ ? "!=" : op == OP_TS ? "<" : op == OP_TNS ? ">=" :
                                op == OP_TP ? ">" : "<=";
                st.reg = vBool(cmpCond(st.reg, o, vars));
                break;
            }
            case OP_JZ:
            case OP_JNZ:
            case OP_JS:
            case OP_JNS:
            case OP_JP:
            case OP_JNP:
            case OP_JLowZ:
            case OP_JLowNZ:
                cond.type = 1;
                if (op == OP_JLowZ) {
                    cond.d = bNot(toBool(st.reg, vars));
                } else if (op == OP_JLowNZ) {
                    cond.d = toBool(st.reg, vars);
                } else {
                    const char* o = op == OP_JZ ? "==" : op == OP_JNZ ? "!=" : op == OP_JS ? "<" : op == OP_JNS ? ">=" :
                                    op == OP_JP ? ">" : "<=";
                    cond.d = cmpCond(st.reg, o, vars);
                }
                break;
            case OP_JMPP: {
                const std::string t = T(vget(vars, a[0]));
                cond = Cond();
                cond.type = 2;
                cond.sw = t;
                /* ^\((.*) - (-?\d+)\)$ */
                if (t.size() >= 2 && t[0] == '(' && t.back() == ')') {
                    const std::string inner = t.substr(1, t.size() - 2);
                    const size_t at2 = inner.rfind(" - ");
                    if (at2 != std::string::npos && isInt(inner.substr(at2 + 3)) &&
                        inner.find('\n') == std::string::npos) {
                        cond.sw = inner.substr(0, at2);
                        cond.base = strtoll(inner.c_str() + at2 + 3, nullptr, 10);
                    }
                }
                break;
            }
            case OP_RET:
                break;
            case OP_ADDi: case OP_SUBi: case OP_MULi: case OP_DIVi: case OP_MODi: case OP_ADDf: case OP_SUBf:
            case OP_MULf: case OP_DIVf: case OP_MODf: case OP_BAND: case OP_BOR: case OP_BXOR: case OP_BSLL:
            case OP_BSRL: case OP_BSRA: case OP_ADDd: case OP_SUBd: case OP_MULd: case OP_DIVd: case OP_DIVu:
            case OP_MODu: case OP_ADDi64: case OP_SUBi64: case OP_MULi64: case OP_DIVi64: case OP_MODi64:
            case OP_DIVu64: case OP_MODu64: case OP_BAND64: case OP_BOR64: case OP_BXOR64: case OP_BSLL64:
            case OP_BSRL64: case OP_BSRA64: case OP_POWi: case OP_POWf: case OP_POWd: case OP_POWu: {
                if (kBc[op].nargs < 3) {
                    throw PyErr();
                }
                std::string key = kBc[op].name;
                if (key[0] != 'B') {
                    while (!key.empty() && strchr("ifdu64", key.back()) != nullptr) {
                        key.pop_back();
                    }
                }
                static const char* const kSym[][2] = {{"ADD", "+"}, {"SUB", "-"}, {"MUL", "*"}, {"DIV", "/"},
                                                      {"MOD", "%"}, {"BAND", "&"}, {"BOR", "|"}, {"BXOR", "^"},
                                                      {"BSLL", "<<"}, {"BSRL", ">>"}, {"BSRA", ">>"}};
                std::string sym = kBc[op].name;
                for (const auto& p : kSym) {
                    if (key == p[0]) {
                        sym = p[1];
                    }
                }
                vars[a[0]] = vExpr("(" + T(vget(vars, a[1])) + " " + sym + " " + T(vget(vars, a[2])) + ")");
                break;
            }
            case OP_ADDIi:
            case OP_SUBIi:
            case OP_MULIi:
            case OP_ADDIf:
            case OP_SUBIf:
            case OP_MULIf: {
                const char* nm = kBc[op].name;
                const std::string c = nm[strlen(nm) - 1] == 'f' ? pyRepr(f32(a[2])) : i2s(a[2]);
                const char* sym = nm[0] == 'A' ? "+" : nm[0] == 'S' ? "-" : "*";
                vars[a[0]] = vExpr("(" + T(vget(vars, a[1])) + " " + sym + " " + c + ")");
                break;
            }
            case OP_INCi: case OP_DECi: case OP_INCi16: case OP_DECi16: case OP_INCi8: case OP_DECi8: case OP_INCf:
            case OP_DECf: case OP_INCd: case OP_DECd: case OP_INCi64: case OP_DECi64: {
                const char* sign = kBc[op].name[0] == 'I' ? "+" : "-";
                if (st.reg && st.reg->k == K_GLOB) {
                    Stmt x;
                    x.call = false;
                    x.guard = g;
                    x.extra = true;
                    x.text = st.reg->s + " = " + st.reg->s + " " + sign + " 1";
                    x.name = st.reg->s;
                    x.val = st.reg->s + " " + sign + " 1";
                    stmts.push_back(x);
                } else if (st.reg && st.reg->k == K_REF) {
                    const int64_t var = st.reg->var;
                    vars[var] = vExpr("(" + T(vget(vars, var)) + " " + sign + " 1)");
                }
                break;
            }
            case OP_IncVi:
            case OP_DecVi:
                vars[a[0]] = vExpr("(" + T(vget(vars, a[0])) + (op == OP_IncVi ? " + 1)" : " - 1)"));
                break;
            case OP_NEGi:
            case OP_NEGf:
            case OP_NEGd:
            case OP_BNOT:
            case OP_NEGi64:
                vars[a[0]] = vExpr("-" + T(vget(vars, a[0])));
                break;
            case OP_iTOf: case OP_fTOi: case OP_uTOf: case OP_fTOu: case OP_sbTOi: case OP_swTOi: case OP_ubTOi:
            case OP_uwTOi: case OP_iTOb: case OP_iTOw: case OP_dTOi64: case OP_dTOu64: case OP_i64TOd:
            case OP_u64TOd: {
                const VP v = vget(vars, a[0]);
                vars[a[0]] = v;
                break;
            }
            case OP_dTOi: case OP_dTOu: case OP_dTOf: case OP_iTOd: case OP_uTOd: case OP_fTOd: case OP_i64TOi:
            case OP_uTOi64: case OP_iTOi64: case OP_fTOi64: case OP_fTOu64: case OP_i64TOf: case OP_u64TOf: {
                const VP v = vget(vars, a[1]);
                vars[a[0]] = v;
                break;
            }
            case OP_ClrVPtr:
                vars[a[0]] = mk(K_NULL);
                break;
            case OP_LOADOBJ:
                st.reg = vget(vars, a[0]);
                break;
            case OP_STOREOBJ:
                vars[a[0]] = st.reg ? st.reg : vExpr("objreg");
                break;
            case OP_REFCPY: {
                const VP dst = pop(st);
                const VP src = st.stack.empty() ? VP() : st.stack.back().first;
                const Val& d = must(dst);
                if (d.k == K_REF) {
                    vars[d.var] = src;
                } else if (d.k == K_ELEM) {
                    listSet(vars, d.var, d.idx, src);
                } else if (d.k == K_GLOB) {
                    store(d.s, T(src));
                }
                break;
            }
            case OP_RefCpyV:
                vars[a[0]] = st.stack.empty() ? VP() : st.stack.back().first;
                break;
            case OP_COPY: {
                const VP dst = pop(st);
                const VP src = pop(st);
                const Val& d = must(dst);
                if (d.k == K_REF) {
                    vars[d.var] = must(src).k != K_REF ? src : vgetd(vars, src->var, src);
                } else if (d.k == K_GLOB) {
                    store(d.s, T(src));
                }
                push(dst, 1);
                break;
            }
            case OP_TYPEID:
                push(vExpr("typeid(" + dtStr(at(r->usedTypeIds, a[0])) + ")"), 1);
                break;
            case OP_Cast:
                st.reg = pop(st);
                break;
            case OP_OBJTYPE:
                push(vExpr("type(" + tiStr(at(r->usedTypes, a[0])) + ")"), 1);
                break;
            case OP_FuncPtr: {
                Func* fn = at(r->usedFuncs, a[0]);
                push(fn ? vFn(fn) : mk(K_NULL), 1);
                break;
            }
            case OP_ADDSi: {
                const VP x = pop(st);
                push(vExpr(T(x) + ".prop"), 1);
                break;
            }
            case OP_LoadThisR:
            case OP_LoadRObjR:
            case OP_LoadVObjR:
                st.reg = vExpr(tProps ? "this.prop@" + i2s(op == OP_LoadThisR ? a[0] : a[1]) : std::string("this.prop"));
                break;
            case OP_ALLOC: {
                Func* fn = a[1] ? at(r->usedFuncs, a[1] - 1) : nullptr;
                const std::vector<VP> args = fn ? popN(st, paramsSize(fn)) : std::vector<VP>();
                const VP dst = st.stack.empty() ? VP() : pop(st);
                const std::string tyname = tiStr(at(r->usedTypes, a[0]));
                std::string argt;
                for (size_t k = 0; k < args.size(); k++) {
                    argt += (k ? ", " : "") + T(args[k]);
                }
                if (dst && dst->k == K_REF) {
                    if (fn && fn->params.size() == 1 && rstripAmp(replaceAll(dtStr(fn->params[0]), "const ", "")) == tyname) {
                        vars[dst->var] = must(args[0]).k != K_REF ? args[0] : vgetd(vars, args[0]->var, args[0]);
                    } else {
                        vars[dst->var] = vExpr(tyname + "(" + argt + ")");
                    }
                } else if (dst && dst->k == K_GLOB) {
                    Stmt x;
                    x.call = false;
                    x.guard = g;
                    x.extra = false;
                    x.text = dst->s + " = " + tyname + "(" + argt + ")";
                    stmts.push_back(x);
                }
                break;
            }
            case OP_CALLSYS:
            case OP_CALL:
            case OP_CALLINTF:
            case OP_Thiscall1:
            case OP_CALLBND: {
                Func* fn = op == OP_CALLBND ? at(r->binds, a[0]).first : at(r->usedFuncs, a[0]);
                st.reg = doCall(fn, st, g, stmts);
                break;
            }
            case OP_CallPtr: {
                const VP fv = vget(vars, a[0]);
                st.reg = vExpr("callptr(" + T(fv) + ")");
                break;
            }
            case OP_AllocMem:
                vars[a[0]] = mk(K_LIST);
                break;
            case OP_PshListElmnt:
                push(vElem(a[0], a[1]), 1);
                break;
            default:
                break; /* (not modelled: no effect) */
            }
        }
    }

    VP doCall(Func* fn, State& st, const Dnf& g, std::vector<Stmt>& stmts) const {
        Vars& vars = st.vars;
        auto T = [&](const VP& v) { return text(v, vars); };
        if (fn == nullptr) {
            return vExpr("null()");
        }
        VP self;
        bool hasSelf = false;
        const bool isMethod = fn->objtype != nullptr;
        const bool hidden = hiddenRet(fn);
        std::vector<VP> args;
        VP retSlot;
        bool hasRetSlot = false;
        try {
            if (isMethod) {
                self = pop(st);
                hasSelf = true;
            }
            if (hidden) {
                retSlot = pop(st);
                hasRetSlot = true;
            }
            args = popN(st, paramsSize(fn));
        } catch (const IdxErr&) {
            args.clear();
            retSlot = VP();
            hasRetSlot = false;
        }
        (void)hasSelf;
        auto emitCall = [&](const std::vector<std::string>& argt) {
            Stmt x;
            x.call = true;
            x.guard = g;
            x.extra = true;
            x.fn = fn;
            x.args = argt;
            stmts.push_back(x);
        };
        auto storeStmt = [&](const std::string& name, const std::string& val) {
            Stmt x;
            x.call = false;
            x.guard = g;
            x.extra = true;
            x.text = name + " = " + val;
            x.name = name;
            x.val = val;
            stmts.push_back(x);
        };
        const std::string& name = fn->name;
        if (name == "$list" && !args.empty()) {
            const Val& a0 = must(args[0]);
            if (a0.k == K_REF || a0.k == K_MARK || a0.k == K_LIST || a0.k == K_EXPR) {
                const VP lv = a0.k == K_LIST ? args[0] : (a0.k == K_REF || a0.k == K_MARK) ? vget(vars, a0.var) : VP();
                if (lv && lv->k == K_LIST) {
                    return vExpr(T(lv));
                }
            }
        }
        std::vector<std::string> argt;
        for (const VP& x : args) {
            argt.push_back(T(x));
        }
        VP res;
        if (self) {
            const std::string tt = T(self);
            const std::string& base = fn->objtype->name;
            if (name == "$beh0" || name == "$beh1" || name == "$beh3") {
                if (self->k == K_REF) {
                    if (args.size() == 1 && rstripAmp(replaceAll(dtStr(at(fn->params, 0)), "const ", "")) ==
                                                tiStr(fn->objtype)) {
                        vars[self->var] = must(args[0]).k != K_REF ? args[0] : vgetd(vars, args[0]->var, args[0]);
                    } else {
                        std::string j;
                        for (size_t k = 0; k < argt.size(); k++) {
                            j += (k ? ", " : "") + argt[k];
                        }
                        vars[self->var] = vExpr(base + "(" + j + ")");
                    }
                }
                return st.reg;
            }
            if (startsWith(name, "$beh")) {
                return st.reg;
            }
            if (self->k == K_ELEM) {
                if (name == "opAssign" && !args.empty()) {
                    listSet(vars, self->var, self->idx, must(args[0]).k != K_REF ? args[0] : vget(vars, args[0]->var));
                }
                return st.reg;
            }
            if (name == "opAssign") {
                if (self->k == K_REF) {
                    VP v;
                    if (!args.empty() && must(args[0]).k != K_REF) {
                        v = args[0];
                    } else {
                        v = !args.empty() ? vget(vars, args[0]->var) : VP();
                    }
                    vars[self->var] = v;
                } else if (self->k == K_GLOB) {
                    storeStmt(self->s, !argt.empty() ? argt[0] : "?");
                } else if (tFold != nullptr && !args.empty()) {
                    /* (rtScriptLoadFolded) onto an object this function made (ALLOC into a local): that local */
                    const VP v = must(args[0]).k != K_REF ? args[0] : vget(vars, args[0]->var);
                    for (auto& kv : vars) {
                        if (kv.second == self && v) {
                            kv.second = v;
                        }
                    }
                }
                return self;
            }
            if (nameIs(name, "#hf5c3809a427cbfca") && (base == "gswf" || base == "lswf")) {
                res = vBool(bAtom(tt));
            } else if (nameIs(name, "#hf5c3809a427cbfca") && (base == "gsw" || base == "lsw")) {
                res = vExpr(tt);
            } else if (nameIs(name, "#hefc0503070045da6") && (base == "gswf" || base == "lswf" || base == "gsw" || base == "lsw")) {
                storeStmt(tt, at(argt, 0));
                return st.reg;
            } else if (nameIs(base, "#h4c01a185387f2930") && startsWith(name, "Compare")) {
                const std::string kind = name.substr(7);
                std::string a0;
                if (!args.empty() && must(args[0]).k == K_STR) {
                    a0 = args[0]->s;
                } else {
                    a0 = !argt.empty() ? argt[0] : "?";
                }
                if (kind == "BW") {
                    const std::string a1 = must(at(args, 1)).k == K_STR ? args[1]->s : at(argt, 1);
                    res = vBool(bAnd(bAtom("seq >= " + a0), bAtom("seq <= " + a1)));
                } else {
                    const char* o = kind == "E" ? "==" : kind == "NE" ? "!=" : kind == "L" ? ">" : kind == "S" ? "<" :
                                    kind == "LE" ? ">=" : kind == "SE" ? "<=" : nullptr;
                    if (o == nullptr) {
                        throw PyErr();
                    }
                    res = vBool(bAtom(std::string("seq ") + o + " " + a0));
                }
                if (hasRetSlot && retSlot && (retSlot->k == K_REF || retSlot->k == K_MARK)) {
                    vars[retSlot->var] = res;
                }
                return res;
            } else if (nameIs(base, "#h4c01a185387f2930") && (nameIs(name, "#h180e2b1efa106d17") || nameIs(name, "#hf5c3809a427cbfca"))) {
                res = vExpr("seq");
            } else if (nameIs(base, "#h4c01a185387f2930") &&
                       (nameIs(name, "#hefc0503070045da6") || name == "set_no" || nameIs(name, "#h19db929b11bb4cda") ||
                        nameIs(name, "#h74c13d9ca2e7269d"))) {
                storeStmt("seq", at(argt, 0));
                return st.reg;
            } else if (name == "opImplConv" || name == "opConv") {
                if (self->k != K_REF) {
                    res = vExpr(tt);
                } else {
                    const VP v = vget(vars, self->var);
                    res = v ? v : vExpr(tt);
                }
            } else if (name == "opEquals") {
                res = vBool(bAtom(tt + " == " + (!argt.empty() ? argt[0] : "?")));
            } else {
                std::string j;
                for (size_t k = 0; k < argt.size(); k++) {
                    j += (k ? ", " : "") + argt[k];
                }
                res = vExpr(tt + "." + name + "(" + j + ")");
                if (fn->ret == nullptr) {
                    throw PyErr();
                }
                if (retIs(fn, "void") || !pure(name)) {
                    std::vector<std::string> all(1, tt);
                    all.insert(all.end(), argt.begin(), argt.end());
                    emitCall(all);
                }
            }
        } else {
            std::string j;
            for (size_t k = 0; k < argt.size(); k++) {
                j += (k ? ", " : "") + argt[k];
            }
            res = vExpr(fn->qual + "(" + j + ")");
            if (fn->ret != nullptr && retIs(fn, "bool")) {
                res = vBool(bAtom(res->s));
            }
            if (fn->ret == nullptr || retIs(fn, "void") || !pure(fn->name) || fn->kind == 'm' || fn->kind == 's') {
                emitCall(argt);
            }
        }
        if (hasRetSlot && retSlot && retSlot->k == K_REF) {
            vars[retSlot->var] = res;
            return st.reg;
        }
        return res;
    }
};

} // namespace rtsdetail
using namespace rtsdetail;

/* ---- modules ---- */
struct RtScript {
    std::vector<uint8_t> data;
    Reader rd;
    std::vector<std::string> deps;
    std::vector<Func*> funcs; /* module functions, then class methods, then virtual bodies */
    std::string path;
    std::unique_ptr<Decomp> dec;
    std::vector<int> done; /* 0 not yet, 1 read */
    std::vector<std::vector<Stmt>> stmts;
    std::vector<void*> api; /* rtScriptFuncStmts' rows per function (RoomOut*), made on the first ask */
    size_t nWalk = 0;       /* funcs[0..nWalk) are the ones the room walk indexes */
    bool fold = false;      /* rtScriptLoadFolded: whole-number locals and made objects followed (FoldCtx) */
    bool props = false;     /* rtScriptLoadProps: members by their place (tProps) */
    ~RtScript();
};

namespace rtsdetail {

void qualify(Func* f) {
    if (f->objtype != nullptr) {
        f->qual = tiStr(f->objtype) + "::" + f->name;
    } else {
        f->qual = f->ns.empty() ? f->name : f->ns + "::" + f->name;
    }
}

RtScript* loadModule(const std::string& rel) {
    size_t size = 0;
    uint8_t* raw = (uint8_t*)rtRemakeReadFile((rel + ".zst").c_str(), &size);
    if (raw == nullptr) {
        raw = (uint8_t*)rtRemakeReadFile(rel.c_str(), &size);
    }
    if (raw == nullptr) {
        return nullptr;
    }
    std::unique_ptr<RtScript> m(new RtScript());
    m->data.assign(raw, raw + size);
    free(raw);
    m->path = rel;
    const std::vector<uint8_t>& d = m->data;
    if (d.size() < 0x10 || d[0] != 'A' || d[1] != 'S' || d[2] != 'F') {
        return nullptr;
    }
    auto le32 = [&](size_t o) { return (uint32_t)d[o] | (uint32_t)d[o + 1] << 8 | (uint32_t)d[o + 2] << 16 | (uint32_t)d[o + 3] << 24; };
    const uint32_t off = le32(4), sz = le32(8), ndeps = le32(12);
    if ((uint64_t)off + sz > d.size() || 0x10 + (uint64_t)ndeps * 0x80 > d.size()) {
        return nullptr;
    }
    for (uint32_t i = 0; i < ndeps; i++) {
        const char* p = (const char*)&d[0x10 + i * 0x80];
        m->deps.push_back(std::string(p, strnlen(p, 0x80)));
    }
    m->rd.d = d.data() + off;
    m->rd.n = sz;
    try {
        m->rd.read();
    } catch (...) {
        return nullptr;
    }
    if (m->rd.p != m->rd.n) {
        return nullptr;
    }
    for (Func& f : m->rd.fnPool) {
        qualify(&f);
    }
    std::unordered_set<Func*> seen;
    for (Func* f : m->rd.functions) {
        if (f != nullptr && f->hasBc && seen.insert(f).second) {
            m->funcs.push_back(f);
        }
    }
    for (TypeRec* c : m->rd.classes) {
        std::vector<Func*> all(c->methods);
        all.insert(all.end(), c->ctors.begin(), c->ctors.end());
        for (Func* f : all) {
            if (f != nullptr && f->hasBc && seen.insert(f).second) {
                m->funcs.push_back(f);
            }
        }
    }
    m->nWalk = m->funcs.size();
    /* the bodies of virtual methods (a class's methods list holds their virtual stubs): after the walk's set */
    for (Func* f : m->rd.saved) {
        if (f != nullptr && f->hasBc && seen.insert(f).second) {
            m->funcs.push_back(f);
        }
    }
    m->dec.reset(new Decomp(&m->rd));
    m->done.assign(m->funcs.size(), 0);
    m->stmts.resize(m->funcs.size());
    return m.release();
}

const std::vector<Stmt>& funcStmts(RtScript* m, size_t i) {
    if (!m->done[i]) {
        m->done[i] = 1;
        FoldCtx fold;
        tFold = m->fold ? &fold : nullptr;
        tProps = m->props;
        try {
            m->stmts[i] = m->dec->run(m->funcs[i]);
        } catch (...) {
            m->stmts[i].clear();
        }
        tFold = nullptr;
        tProps = false;
    }
    return m->stmts[i];
}

/* ---- story steps ---- */
struct Seq {
    bool loaded = false;
    std::vector<std::string> names;
    std::unordered_map<std::string, int> idx;
    int max = -1;
};
Seq gSeq;
std::string gRoot, gUserDir;
bool gSetup = false;

void applyRoot() { rtRemakeSetRoot(gRoot.empty() ? nullptr : gRoot.c_str()); }

bool loadSeq() {
    if (gSeq.loaded) {
        return !gSeq.names.empty();
    }
    gSeq.loaded = true;
    applyRoot();
    RtElf* e = rtElfLoad("data/event/EventFlg.elf.zst");
    if (e == nullptr) {
        return false;
    }
    const RtSym* s = rtElfSymSuffix(e, "4data6s_dataE");
    const long num = rtElfCheckTable("data/event/EventFlg.elf.zst", s, 8, rtElfNum(e, "4kNumE")) ? rtElfNum(e, "4kNumE") : 0;
    for (long i = 0; s != nullptr && i < num && (uint64_t)(i + 1) * 8 <= s->size; i++) {
        const char* n = rtElfStr(e, s, (uint64_t)i * 8);
        gSeq.names.push_back(n != nullptr ? n : "");
    }
    rtElfFree(e);
    for (size_t i = 0; i < gSeq.names.size(); i++) {
        gSeq.idx[gSeq.names[i]] = (int)i;
    }
    gSeq.max = (int)gSeq.names.size() - 1;
    return !gSeq.names.empty();
}
/* the remake's story index to the GameCube's GSW 0: the remake numbers its 406 steps from 0 with no gaps, the same
 * as ours through STG4_04 (185); ours has a value 186 with no step of its own (STG4_04_01 is 187), so from there the
 * GameCube's is one more */
int seqGc(int i) { return i + (i >= 186 ? 1 : 0); }

/* ---- conditions folded to story windows (roomcond.py seq_terms) ---- */
struct FTerm {
    std::vector<std::string> other; /* sorted */
    int lo, hi;
    std::vector<int> excl;
};

std::vector<FTerm> seqTerms(const Dnf& g) {
    std::vector<FTerm> out;
    if (g == dTrue()) {
        out.push_back(FTerm{{}, 0, gSeq.max, {}});
        return out;
    }
    for (const Term& t : g) {
        int lo = 0, hi = gSeq.max;
        std::vector<std::string> other;
        std::vector<int> excl;
        for (int l : t) {
            const std::string lt = litText(l);
            /* ^seq (==|!=|<|<=|>|>=) (STG\w+)$ */
            bool m = false;
            std::string op, name;
            int seqOff = 0;
            if (startsWith(lt, "seq ")) {
                const size_t sp = lt.find(' ', 4);
                if (sp != std::string::npos) {
                    op = lt.substr(4, sp - 4);
                    name = lt.substr(sp + 1);
                    /* "STGx_y+n" / "STGx_y-n" from sw::ConvertNo(name, n): an offset on the step's number */
                    const size_t pm = name.find_last_of("+-");
                    if (pm != std::string::npos && pm + 1 < name.size() &&
                        name.find_first_not_of("0123456789", pm + 1) == std::string::npos) {
                        seqOff = atoi(name.c_str() + pm + 1) * (name[pm] == '-' ? -1 : 1);
                        name.resize(pm);
                    }
                    bool word = name.size() > 3 && startsWith(name, "STG");
                    for (size_t k = 3; word && k < name.size(); k++) {
                        const char c = name[k];
                        word = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_' ||
                               (unsigned char)c >= 0x80;
                    }
                    m = word && (op == "==" || op == "!=" || op == "<" || op == "<=" || op == ">" || op == ">=");
                }
            }
            auto it = m ? gSeq.idx.find(name) : gSeq.idx.end();
            if (!m || it == gSeq.idx.end()) {
                other.push_back(lt);
                continue;
            }
            const int i = it->second + seqOff;
            if (op == "<") {
                hi = std::min(hi, i - 1);
            } else if (op == "<=") {
                hi = std::min(hi, i);
            } else if (op == ">") {
                lo = std::max(lo, i + 1);
            } else if (op == ">=") {
                lo = std::max(lo, i);
            } else if (op == "==") {
                lo = std::max(lo, i);
                hi = std::min(hi, i);
            } else {
                excl.push_back(i);
            }
        }
        if (lo > hi) {
            continue;
        }
        std::set<int> es;
        for (int x : excl) {
            if (lo <= x && x <= hi) {
                es.insert(x);
            }
        }
        std::sort(other.begin(), other.end());
        out.push_back(FTerm{other, lo, hi, std::vector<int>(es.begin(), es.end())});
    }
    /* merge touching windows with the same other literals and exclusions (groups in first-seen order) */
    std::vector<std::pair<std::pair<std::vector<std::string>, std::vector<int>>, std::vector<std::pair<int, int>>>> groups;
    for (const FTerm& t : out) {
        auto key = std::make_pair(t.other, t.excl);
        size_t k = 0;
        for (; k < groups.size() && groups[k].first != key; k++) {
        }
        if (k == groups.size()) {
            groups.push_back(std::make_pair(key, std::vector<std::pair<int, int>>()));
        }
        groups[k].second.push_back(std::make_pair(t.lo, t.hi));
    }
    std::vector<FTerm> res;
    for (auto& gr : groups) {
        std::vector<std::pair<int, int>>& iv = gr.second;
        std::sort(iv.begin(), iv.end());
        std::pair<int, int> cur = iv[0];
        for (size_t k = 1; k < iv.size(); k++) {
            if (iv[k].first <= cur.second + 1) {
                cur.second = std::max(cur.second, iv[k].second);
            } else {
                res.push_back(FTerm{gr.first.first, cur.first, cur.second, gr.first.second});
                cur = iv[k];
            }
        }
        res.push_back(FTerm{gr.first.first, cur.first, cur.second, gr.first.second});
    }
    std::stable_sort(res.begin(), res.end(), [](const FTerm& a, const FTerm& b) {
        if (a.lo != b.lo) {
            return a.lo < b.lo;
        }
        return a.other < b.other;
    });
    return res;
}

std::vector<std::string> seqLit(int lo, int hi, const std::vector<int>& ex) {
    std::vector<std::string> parts;
    const std::vector<std::string>& N = gSeq.names;
    if (lo == hi) {
        parts.push_back("seq == " + N[(size_t)lo]);
    } else if (lo == 0 && hi == gSeq.max) {
    } else if (lo == 0) {
        parts.push_back("seq <= " + N[(size_t)hi]);
    } else if (hi == gSeq.max) {
        parts.push_back("seq >= " + N[(size_t)lo]);
    } else {
        parts.push_back("seq " + N[(size_t)lo] + ".." + N[(size_t)hi]);
    }
    for (int e : ex) {
        parts.push_back("seq != " + N[(size_t)e]);
    }
    return parts;
}

std::string dnfText(const std::vector<std::vector<std::string>>& terms) {
    if (terms.empty()) {
        return "never";
    }
    if (terms.size() == 1 && terms[0].empty()) {
        return "always";
    }
    std::string out;
    for (size_t i = 0; i < terms.size(); i++) {
        std::string t;
        for (size_t k = 0; k < terms[i].size(); k++) {
            t += (k ? " && " : "") + terms[i][k];
        }
        if (terms[i].empty()) {
            t = "always";
        }
        if (terms.size() > 1 && t.find(" && ") != std::string::npos) {
            t = "(" + t + ")";
        }
        out += (i ? " || " : "") + t;
    }
    return out;
}

/* ---- rooms ---- */
struct RoomRec {
    std::string map, script;
};
struct Row {
    std::string target, action;
    std::vector<std::string> args;
    std::vector<FTerm> terms;
    std::string condition, gcSeq, func, entry, module;
};

const char* const kStateActions[] = {
    "chr::ChangeAnime", "chr::#h96408ce9c36d0c52", "chr::#h31c6cdc00dd69098", "chr::Hide", "chr::#haf7a0ed80366c13e",
    "chr::#h302e97caca956e37", "chr::#hd5a064a882cea648", "chr::#h04b2c814c7cd656c", "chr::SetPos", "chr::#h6b02b27a10f68df1", "chr::#h6b02b17a10f68c3e",
    "chr::#h6b02b07a10f68a8b", "chr::Show", "chr::#h7d54e8e433e2817c", "chr::#h54a103ba7fce9ff5", "eft::#h4d4862fc64548a94", "eft::#h4ffec0a77ba7aa27",
    "eft::#hfba9a6ed9f09430f", "gmap::ChangeAnime", "gmap::#h6a1af9e41c9f4f26", "gmap::#h64902953f28ae9c9",
    "gmap::#hb014e2b272dd10d5", "gmap::#h80e67245f20d40b8", "item::Delete", "item::Display", "npc::Show"};

bool isStateAction(const std::string& a) {
    for (const char* s : kStateActions) {
        if (nameIs(a, s)) {
            return true;
        }
    }
    return false;
}

std::map<std::string, RtScript*> gModules; /* path -> module (NULL: missing) */
std::vector<RoomRec> gRooms;
bool gRoomsLoaded = false;

RtScript* moduleAt(const std::string& path) {
    auto it = gModules.find(path);
    if (it != gModules.end()) {
        return it->second;
    }
    applyRoot();
    RtScript* m = loadModule(path);
    gModules[path] = m;
    return m;
}

bool loadRooms() {
    if (gRoomsLoaded) {
        return !gRooms.empty();
    }
    gRoomsLoaded = true;
    applyRoot();
    RtElf* e = rtElfLoad("data/map/MapId.elf.zst");
    if (e == nullptr) {
        return false;
    }
    const RtSym* s = rtElfSymSuffix(e, "4data6s_dataE");
    const long num = rtElfCheckTable("data/map/MapId.elf.zst", s, 152, rtElfNum(e, "4kNumE")) ? rtElfNum(e, "4kNumE") : 0;
    for (long i = 0; s != nullptr && i < num && (uint64_t)(i + 1) * 152 <= s->size; i++) {
        const char* map = rtElfStr(e, s, (uint64_t)i * 152);
        const char* script = rtElfStr(e, s, (uint64_t)i * 152 + 0x48);
        gRooms.push_back(RoomRec{map != nullptr ? map : "", script != nullptr ? script : ""});
    }
    rtElfFree(e);
    return !gRooms.empty();
}

/* one object record that runs a function at load: (kind, name, function, which) */
struct InitRec {
    std::string kind, name, fn, ev;
};

std::vector<InitRec> roomInits(const std::string& room) {
    std::vector<InitRec> out;
    struct K {
        const char* kind;
        const char* file;
        const char* sym;
        const char* num;
        uint64_t stride;
        uint64_t init, init2; /* 0 none */
    };
    static const K kinds[] = {
        {"mobj", "data_Mobj", "s_disposMobjE", "disposMobj_numE", 344, 0x118, 0x130},
        {"aobj", "#hd3b50e7344683362", "s_disposMobjE", "disposMobj_numE", 344, 0x118, 0x130},
        {"npc", "#h0c66a7c19822db89", "s_disposNpcE", "disposNpc_numE", 384, 0x128, 0},
    };
    applyRoot();
    for (const K& k : kinds) {
        const std::string rel = "data/map/" + room + "/" + rtNameOf(k.file) + ".elf.zst";
        RtElf* e = rtElfLoad(rel.c_str());
        if (e == nullptr) {
            continue;
        }
        const RtSym* s = rtElfSymSuffix(e, k.sym);
        const long num = rtElfCheckTable(rel.c_str(), s, k.stride, rtElfNum(e, k.num)) ? rtElfNum(e, k.num) : 0;
        for (long i = 0; s != nullptr && i < num && (uint64_t)(i + 1) * k.stride <= s->size; i++) {
            const uint64_t base = (uint64_t)i * k.stride;
            const char* name = rtElfStr(e, s, base + 8);
            const uint64_t offs[2] = {k.init, k.init2};
            static const char* const evs[2] = {"evt_init", "evt_init2"};
            for (int w = 0; w < 2; w++) {
                if (offs[w] == 0) {
                    continue;
                }
                const char* fn = rtElfStr(e, s, base + offs[w]);
                if (fn != nullptr && fn[0] != '\0') {
                    out.push_back(InitRec{k.kind, name != nullptr ? name : "None", fn, evs[w]});
                }
            }
        }
        rtElfFree(e);
    }
    return out;
}

/* ---- call-site arguments (roomcond.py's var_tokens / subst_text / arg_dnf / subst_guard / param_bind) ---- */
typedef std::map<std::string, std::string> Bind; /* a callee's parameter name (v0, v-1, ...) -> the call's argument */

bool varCh(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_'; }

/* the reader's variable names in text (outside string literals): (start, end) */
std::vector<std::pair<size_t, size_t>> varTokens(const std::string& t) {
    std::vector<std::pair<size_t, size_t>> out;
    bool q = false;
    size_t i = 0;
    const size_t n = t.size();
    while (i < n) {
        const char c = t[i];
        if (c == '"') {
            q = !q;
        } else if (!q && c == 'v' && (i == 0 || (!varCh(t[i - 1]) && t[i - 1] != '.' && t[i - 1] != ':'))) {
            size_t j = i + 1;
            if (j < n && t[j] == '-') {
                j++;
            }
            size_t k = j;
            while (k < n && t[k] >= '0' && t[k] <= '9') {
                k++;
            }
            if (k > j && (k == n || (!varCh(t[k]) && t[k] != '('))) {
                out.push_back({i, k});
                i = k;
                continue;
            }
        }
        i++;
    }
    return out;
}

bool namesBound(const std::string& t, const Bind& bind) {
    for (const auto& v : varTokens(t)) {
        if (bind.count(t.substr(v.first, v.second - v.first))) {
            return true;
        }
    }
    return false;
}

/* the bound parameters in text replaced by the caller's arguments (parenthesised when they hold a space) */
std::string substText(std::string t, const Bind& bind) {
    const std::vector<std::pair<size_t, size_t>> toks = varTokens(t);
    for (size_t i = toks.size(); i-- > 0;) {
        auto it = bind.find(t.substr(toks[i].first, toks[i].second - toks[i].first));
        if (it == bind.end()) {
            continue;
        }
        const std::string& v = it->second;
        t = t.substr(0, toks[i].first) + (v.find(' ') == std::string::npos ? v : "(" + v + ")") + t.substr(toks[i].second);
    }
    return t;
}

/* an argument's text as a condition: 0/1 and false/true are never/always, "!x" is x negated */
Dnf argDnf(const std::string& v) {
    if (v == "0" || v == "false") {
        return dFalse();
    }
    if (v == "1" || v == "true") {
        return dTrue();
    }
    if (!v.empty() && v[0] == '!' && v.find(" && ") == std::string::npos && v.find(" || ") == std::string::npos) {
        return bNot(bAtom(v.substr(1)));
    }
    return bAtom(v);
}

/* a callee's statement guard with its bound parameters replaced by the caller's arguments */
Dnf substGuard(const Dnf& g, const Bind& bind) {
    if (bind.empty() || g == dTrue() || g.empty()) {
        return g;
    }
    bool any = false;
    for (const Term& term : g) {
        for (int l : term) {
            any = any || namesBound(gAtoms[(size_t)(l >> 1)], bind);
        }
    }
    if (!any) {
        return g;
    }
    Dnf res = dFalse();
    for (const Term& term : g) {
        Dnf d = dTrue();
        for (int l : term) {
            const std::string x = gAtoms[(size_t)(l >> 1)];
            Dnf lit;
            auto it = bind.find(x);
            if (it != bind.end()) {
                lit = argDnf(it->second);
            } else if (namesBound(x, bind)) {
                lit = bAtom(substText(x, bind));
            } else {
                lit = Dnf(1, Term(1, l | 1));
            }
            d = bAnd(d, (l & 1) ? lit : bNot(lit));
        }
        res = bOr(res, d);
    }
    return res;
}

/* the callee's parameter names -> the call's arguments; none for methods, functions returning an object by value
   (their hidden slots) or arguments still naming the caller's own variables */
Bind paramBind(const Func* fn, const std::vector<std::string>& args) {
    Bind out;
    if (fn->objtype != nullptr ||
        (fn->ret != nullptr && fn->ret->ti != nullptr && !(fn->ret->bits & 1) && !(fn->ret->bits & 4))) {
        return out;
    }
    if (args.size() != fn->params.size()) {
        return out;
    }
    int off = 0;
    for (size_t i = 0; i < args.size(); i++) {
        if (varTokens(args[i]).empty()) {
            out["v" + std::to_string(off)] = args[i];
        }
        off -= Decomp::psize(fn->params[i]);
    }
    return out;
}

struct WRow {
    std::string entry, func, module, target, action;
    std::vector<std::string> args;
    Dnf guard;
};

struct Walker {
    std::map<std::string, std::pair<RtScript*, size_t>> index;
    std::vector<WRow> rows;
    std::map<std::pair<std::string, std::string>, Dnf> expanded;

    void walk(const std::string& qual, const Dnf& guard, const std::pair<std::string, std::string>* me,
              const std::string& entry, int depth, std::vector<std::string>& stack, const Bind& bind = Bind()) {
        auto ii = index.find(qual);
        if (ii == index.end() || depth > 8 || std::find(stack.begin(), stack.end(), qual) != stack.end()) {
            return;
        }
        std::string bk;
        for (const auto& b : bind) {
            bk += "\x1e" + b.first + "\x1d" + b.second;
        }
        const std::pair<std::string, std::string> key(qual, (me != nullptr ? me->first + "\x1f" + me->second : "") + bk);
        auto pi = expanded.find(key);
        if (pi != expanded.end()) {
            try {
                const Dnf merged = bOr(pi->second, guard);
                if (merged == pi->second) {
                    return;
                }
                pi->second = merged;
            } catch (const Complex&) {
                return;
            }
        } else {
            expanded[key] = guard;
        }
        RtScript* m = ii->second.first;
        const size_t fi = ii->second.second;
        const std::vector<Stmt>& stmts = funcStmts(m, fi);
        for (size_t si = 0; si < stmts.size(); si++) {
            const Stmt& s = m->stmts[fi][si];
            Dnf g;
            try {
                g = bAnd(guard, substGuard(s.guard, bind));
            } catch (const Complex&) {
                g = bAtom("<complex>");
            }
            if (g.empty()) {
                continue;
            }
            if (!s.call) {
                WRow r;
                r.entry = entry;
                r.func = qual;
                r.module = m->path;
                r.target = s.extra ? s.name : "?";
                r.action = "=";
                r.args.push_back(s.extra ? (!bind.empty() && s.val != "?" ? substText(s.val, bind) : s.val) : "?");
                r.guard = g;
                rows.push_back(r);
                continue;
            }
            if (!s.extra) {
                continue;
            }
            const Func* fn = s.fn;
            const std::string& fq = fn->qual;
            std::vector<std::string> args = s.args;
            if (!bind.empty()) {
                for (std::string& a : args) {
                    a = substText(a, bind);
                }
            }
            if (index.count(fq) && (fn->kind == 'm' || fn->kind == 's' || fn->kind == 0) && fq != "prepare" &&
                fq != "start" && fq != "exit") {
                stack.push_back(qual);
                walk(fq, g, me, entry, depth + 1, stack, paramBind(fn, args));
                stack.pop_back();
                continue;
            }
            if ((fn->name == "run" || nameIs(fn->name, "#h3faf76efd818cebb")) && !args.empty() && startsWith(args[0], "\"")) {
                std::string tgt = args[0];
                size_t b = 0, e = tgt.size();
                while (b < e && tgt[b] == '"') {
                    b++;
                }
                while (e > b && tgt[e - 1] == '"') {
                    e--;
                }
                tgt = tgt.substr(b, e - b);
                if (index.count(tgt)) {
                    stack.push_back(qual);
                    walk(tgt, g, me, entry, depth + 1, stack);
                    stack.pop_back();
                }
                continue;
            }
            static const char* const kSkip[] = {"chr::#h3ab9d5112b6ee70b", "chr::#h854e98ddbe6fc3e5", "chr::#h32f2f86ddfbdf9cf", "chr::util::#hfece2383ab8f5414",
                                                "npc::#h5d4a34f25e8dbbca", "npc::#h9b901a9d82a52826", "chr::util::#heba4097b715dd50a"};
            static const char* const kPrefix[] = {"chr::", "npc::", "mobj::", "item::", "gmap::", "eft::", "cases::Entry",
                                                  "cases::Enable", "cases::Disable", "bero::", "house::", "gfx::", "env::",
                                                  "light::", "shadow::", "party::"};
            bool skip = false;
            for (const char* k : kSkip) {
                skip = skip || nameIs(fq, k);
            }
            bool pre = false;
            for (const char* k : kPrefix) {
                pre = pre || startsWith(fq, k);
            }
            if (skip || !pre) {
                continue;
            }
            /* ^(mobj|npc|item|party|eft|gmap|aobj)::GetHandle\("([^"]*)"\)$ */
            bool hasTgt = false;
            std::string tk, tn;
            if (!args.empty()) {
                const std::string& a0 = args[0];
                static const char* const kKinds[] = {"mobj", "npc", "item", "party", "eft", "gmap", "aobj"};
                for (const char* kk : kKinds) {
                    const std::string pfx = std::string(kk) + "::GetHandle(\"";
                    if (startsWith(a0, pfx.c_str()) && endsWith(a0, "\")") && a0.size() >= pfx.size() + 2) {
                        const std::string nm = a0.substr(pfx.size(), a0.size() - pfx.size() - 2);
                        if (nm.find('"') == std::string::npos && nm.find('\n') == std::string::npos) {
                            hasTgt = true;
                            tk = kk;
                            tn = nm;
                        }
                        break;
                    }
                }
            }
            if (hasTgt && tn == "me" && me != nullptr) {
                tk = me->first;
                tn = me->second;
            }
            if (startsWith(fq, "chr::") && !hasTgt && !args.empty() &&
                (args[0].find("player::") != std::string::npos || args[0].find("party::") != std::string::npos)) {
                continue;
            }
            WRow r;
            r.entry = entry;
            r.func = qual;
            r.module = m->path;
            r.target = hasTgt ? tk + ":" + tn : "";
            r.action = fq;
            r.args.assign(args.begin() + (hasTgt ? 1 : 0), args.end());
            r.guard = g;
            rows.push_back(r);
        }
    }
};

std::vector<std::string> roomModules(const std::string& script) {
    const std::string base = "script/wld/fld/map/" + script + ".bin";
    std::vector<std::string> mods(1, base);
    RtScript* m = moduleAt(base);
    if (m != nullptr) {
        for (const std::string& d : m->deps) {
            if (d.find("/fld/map/") != std::string::npos) {
                mods.push_back(d);
            }
        }
    }
    return mods;
}

Row toRow(const WRow& x, const std::vector<FTerm>& ft) {
    Row r;
    r.target = x.target;
    r.action = x.action;
    r.args = x.args;
    r.terms = ft;
    std::vector<std::vector<std::string>> tl;
    std::string gc;
    for (const FTerm& t : ft) {
        std::vector<std::string> v(t.other);
        const std::vector<std::string> sl = seqLit(t.lo, t.hi, t.excl);
        v.insert(v.end(), sl.begin(), sl.end());
        tl.push_back(v);
        gc += (gc.empty() ? "" : " ") + i2s(seqGc(t.lo)) + "-" + i2s(seqGc(t.hi));
    }
    r.condition = dnfText(tl);
    r.gcSeq = gc;
    r.func = x.func;
    r.entry = x.entry;
    const size_t sl = x.module.rfind('/');
    r.module = sl == std::string::npos ? x.module : x.module.substr(sl + 1);
    return r;
}

std::vector<Row> buildRoom(const RoomRec& rec) {
    std::vector<Row> out;
    if (rec.script.empty()) {
        return out;
    }
    Walker w;
    for (const std::string& p : roomModules(rec.script)) {
        RtScript* m = moduleAt(p);
        if (m == nullptr) {
            continue;
        }
        for (size_t i = 0; i < m->nWalk; i++) { /* (the game-data walk's index: functions + class methods only) */
            if (!w.index.count(m->funcs[i]->qual)) {
                w.index[m->funcs[i]->qual] = std::make_pair(m, i);
            }
        }
    }
    std::vector<std::string> stack;
    w.walk("prepare", dTrue(), nullptr, "prepare", 0, stack);
    w.walk("start", dTrue(), nullptr, "start", 0, stack);
    for (const InitRec& o : roomInits(rec.map)) {
        const std::pair<std::string, std::string> me(o.kind, o.name);
        w.walk(o.fn, dTrue(), &me, o.kind + ":" + o.name + "." + o.ev, 0, stack);
    }
    /* (Python groups the walk by kind: every mobj, then aobj, then npc; roomInits reads them in that order) */
    std::set<std::string> seen;
    for (const WRow& x : w.rows) {
        const std::vector<FTerm> ft = seqTerms(x.guard);
        if (ft.empty()) {
            continue;
        }
        Row r = toRow(x, ft);
        std::string key = r.target + "\x1e" + r.action + "\x1e" + r.condition + "\x1e" + r.gcSeq + "\x1e" + r.func +
                          "\x1e" + r.entry + "\x1e" + r.module;
        for (const std::string& a : r.args) {
            key += "\x1d" + a;
        }
        if (seen.insert(key).second) {
            out.push_back(std::move(r));
        }
    }
    return out;
}

/* ---- the C API's storage ---- */
struct RoomOut {
    bool built = false;
    std::deque<std::string> strs;
    std::deque<std::vector<const char*>> ptrs;
    std::deque<std::vector<int>> ints;
    std::vector<std::vector<RtTerm>> terms;
    std::vector<RtStmt> rows;
};
std::map<std::string, RoomOut> gOut;

const char* keep(RoomOut& o, const std::string& s) {
    o.strs.push_back(s);
    return o.strs.back().c_str();
}

void publish(RoomOut& o, const std::vector<Row>& rows) {
    o.rows.clear();
    o.terms.clear();
    o.terms.resize(rows.size());
    for (size_t i = 0; i < rows.size(); i++) {
        const Row& r = rows[i];
        for (const FTerm& t : r.terms) {
            RtTerm rt;
            rt.seqLo = t.lo;
            rt.seqHi = t.hi;
            rt.gcLo = seqGc(t.lo);
            rt.gcHi = seqGc(t.hi);
            o.ints.push_back(t.excl);
            rt.nExcl = (int)t.excl.size();
            rt.excl = o.ints.back().data();
            o.ptrs.emplace_back();
            for (const std::string& l : t.other) {
                o.ptrs.back().push_back(keep(o, l));
            }
            rt.nLits = (int)t.other.size();
            rt.lits = o.ptrs.back().data();
            o.terms[i].push_back(rt);
        }
    }
    for (size_t i = 0; i < rows.size(); i++) {
        const Row& r = rows[i];
        RtStmt s;
        s.target = keep(o, r.target);
        s.action = keep(o, r.action);
        o.ptrs.emplace_back();
        for (const std::string& a : r.args) {
            o.ptrs.back().push_back(keep(o, a));
        }
        s.nArgs = (int)r.args.size();
        s.args = o.ptrs.back().data();
        s.nTerms = (int)o.terms[i].size();
        s.terms = o.terms[i].data();
        s.condition = keep(o, r.condition);
        s.gcSeq = keep(o, r.gcSeq);
        s.func = keep(o, r.func);
        s.entry = keep(o, r.entry);
        s.module = keep(o, r.module);
        s.isState = isStateAction(r.action) ? 1 : 0;
        o.rows.push_back(s);
    }
    o.built = true;
}

int gGeneration = 0; /* (bumped on every reset: the camera shots' storage follows it) */

void resetAll() {
    gGeneration++;
    for (auto& kv : gModules) {
        delete kv.second;
    }
    gModules.clear();
    gOut.clear();
    gRooms.clear();
    gRoomsLoaded = false;
    gSeq = Seq();
}

/* ---- the cache: <userDir>/remake_script_rooms.tsv, keyed by the sizes of every file the rows come from ---- */
const char kCacheName[] = "remake_script_rooms.tsv";
const char kCacheVersion[] = "remake_script_rooms 1";

std::string filesKey() {
    std::vector<std::string> rels;
    rels.push_back("data/map/MapId.elf.zst");
    rels.push_back("data/event/EventFlg.elf.zst");
    for (const RoomRec& rec : gRooms) {
        if (!rec.script.empty()) {
            rels.push_back("script/wld/fld/map/" + rec.script + ".bin.zst");
        }
        rels.push_back("data/map/" + rec.map + "/data_Mobj.elf.zst");
        rels.push_back("data/map/" + rec.map + "/" + rtNameOf("#hd3b50e7344683362") + ".elf.zst");
        rels.push_back("data/map/" + rec.map + "/" + rtNameOf("#h0c66a7c19822db89") + ".elf.zst");
    }
    std::vector<const char*> ptrs;
    for (const std::string& r : rels) {
        ptrs.push_back(r.c_str());
    }
    char out[64];
    applyRoot();
    rtRemakeFilesKey(ptrs.data(), (int)ptrs.size(), out, sizeof(out));
    return out;
}

/* text fields: backslash escapes for the separators (tab, newline, CR, backslash, 0x1d-0x1f) */
std::string esc(const std::string& s) {
    std::string o;
    for (char c : s) {
        switch (c) {
        case '\\': o += "\\\\"; break;
        case '\t': o += "\\t"; break;
        case '\n': o += "\\n"; break;
        case '\r': o += "\\r"; break;
        case '\x1d': o += "\\x"; break;
        case '\x1e': o += "\\y"; break;
        case '\x1f': o += "\\z"; break;
        default: o += c; break;
        }
    }
    return o;
}
std::string unesc(const std::string& s) {
    std::string o;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] != '\\' || i + 1 >= s.size()) {
            o += s[i];
            continue;
        }
        const char c = s[++i];
        o += c == 't' ? '\t' : c == 'n' ? '\n' : c == 'r' ? '\r' : c == 'x' ? '\x1d' : c == 'y' ? '\x1e' :
             c == 'z' ? '\x1f' : c;
    }
    return o;
}
std::vector<std::string> split(const std::string& s, char sep) {
    std::vector<std::string> v;
    size_t a = 0;
    for (;;) {
        const size_t b = s.find(sep, a);
        v.push_back(s.substr(a, b == std::string::npos ? std::string::npos : b - a));
        if (b == std::string::npos) {
            return v;
        }
        a = b + 1;
    }
}

/* a row: room, target, action, args (0x1f), terms (0x1e; each "lo,hi,e;e" then 0x1d + literal ...), condition,
 * gcSeq, func, entry, module; every text escaped */
void writeCache(const std::string& key, const std::map<std::string, std::vector<Row>>& all) {
    const std::string path = gUserDir + "/" + kCacheName;
    const std::string tmp = path + ".tmp";
    FILE* f = fopen(tmp.c_str(), "wb");
    if (f == nullptr) {
        return;
    }
    fprintf(f, "%s\t%s\n", kCacheVersion, key.c_str());
    for (const RoomRec& rec : gRooms) {
        auto it = all.find(rec.map);
        if (it == all.end()) {
            continue;
        }
        for (const Row& r : it->second) {
            std::string args, terms;
            for (size_t i = 0; i < r.args.size(); i++) {
                args += (i ? "\x1f" : "") + esc(r.args[i]);
            }
            for (size_t i = 0; i < r.terms.size(); i++) {
                const FTerm& t = r.terms[i];
                std::string ex;
                for (size_t k = 0; k < t.excl.size(); k++) {
                    ex += (k ? ";" : "") + i2s(t.excl[k]);
                }
                terms += (i ? "\x1e" : "") + i2s(t.lo) + "," + i2s(t.hi) + "," + ex;
                for (const std::string& l : t.other) {
                    terms += "\x1d" + esc(l);
                }
            }
            const std::string line = esc(rec.map) + "\t" + esc(r.target) + "\t" + esc(r.action) + "\t" +
                                     (r.args.empty() ? std::string("\x1c") : args) + "\t" + terms + "\t" +
                                     esc(r.condition) + "\t" + esc(r.gcSeq) + "\t" + esc(r.func) + "\t" +
                                     esc(r.entry) + "\t" + esc(r.module) + "\n";
            fwrite(line.data(), 1, line.size(), f);
        }
    }
    if (!portCloseWritten(f)) { // (the error flag too: a write the close didn't see failing)
        remove(tmp.c_str()); // (a full disk: the cache written before stays)
        return;
    }
    remove(path.c_str());
    if (rename(tmp.c_str(), path.c_str()) != 0) {
        remove(tmp.c_str());
    }
}

bool readCache(const std::string& key, std::map<std::string, std::vector<Row>>& all) {
    const std::string path = gUserDir + "/" + kCacheName;
    FILE* f = fopen(path.c_str(), "rb");
    if (f == nullptr) {
        return false;
    }
    std::string data;
    char buf[65536];
    size_t got;
    while ((got = fread(buf, 1, sizeof(buf), f)) > 0) {
        data.append(buf, got);
    }
    fclose(f);
    const std::vector<std::string> lines = split(data, '\n');
    if (lines.empty() || lines[0] != std::string(kCacheVersion) + "\t" + key) {
        return false;
    }
    for (size_t li = 1; li < lines.size(); li++) {
        if (lines[li].empty()) {
            continue;
        }
        const std::vector<std::string> c = split(lines[li], '\t');
        if (c.size() != 10) {
            return false;
        }
        Row r;
        r.target = unesc(c[1]);
        r.action = unesc(c[2]);
        if (c[3] != "\x1c") { /* (0x1c: no arguments; "" is one empty argument) */
            for (const std::string& a : split(c[3], '\x1f')) {
                r.args.push_back(unesc(a));
            }
        }
        for (const std::string& ts : split(c[4], '\x1e')) {
            const std::vector<std::string> parts = split(ts, '\x1d');
            const std::vector<std::string> nums = split(parts[0], ',');
            if (nums.size() != 3) {
                return false;
            }
            FTerm t;
            t.lo = atoi(nums[0].c_str());
            t.hi = atoi(nums[1].c_str());
            if (!nums[2].empty()) {
                for (const std::string& e : split(nums[2], ';')) {
                    t.excl.push_back(atoi(e.c_str()));
                }
            }
            for (size_t k = 1; k < parts.size(); k++) {
                t.other.push_back(unesc(parts[k]));
            }
            if (t.lo < 0 || t.hi > gSeq.max || t.lo > t.hi) {
                return false;
            }
            r.terms.push_back(t);
        }
        r.condition = unesc(c[5]);
        r.gcSeq = unesc(c[6]);
        r.func = unesc(c[7]);
        r.entry = unesc(c[8]);
        r.module = unesc(c[9]);
        all[unesc(c[0])].push_back(std::move(r));
    }
    return true;
}

} // namespace rtsdetail
using namespace rtsdetail;

RtScript::~RtScript() {
    for (void* p : api) {
        delete (RoomOut*)p;
    }
}

extern "C" {

void rtScriptSetup(const char* remakeRoot, const char* userDir) {
    resetAll();
    gRoot = remakeRoot != nullptr ? remakeRoot : "";
    gUserDir = userDir != nullptr ? userDir : "";
    gSetup = true;
}

void rtScriptReset(void) { resetAll(); }

int rtScriptSeqCount(void) { return loadSeq() ? (int)gSeq.names.size() : 0; }
const char* rtScriptSeqName(int i) {
    return loadSeq() && i >= 0 && i < (int)gSeq.names.size() ? gSeq.names[(size_t)i].c_str() : nullptr;
}
int rtScriptSeqFind(const char* name) {
    if (!loadSeq() || name == nullptr) {
        return -1;
    }
    auto it = gSeq.idx.find(name);
    return it == gSeq.idx.end() ? -1 : it->second;
}
int rtScriptSeqToGc(int i) { return seqGc(i); }

int rtScriptRoomCount(void) { return loadRooms() ? (int)gRooms.size() : 0; }
const char* rtScriptRoomName(int i) {
    return loadRooms() && i >= 0 && i < (int)gRooms.size() ? gRooms[(size_t)i].map.c_str() : nullptr;
}

int rtScriptRoom(const char* room, const RtStmt** out) {
    if (out != nullptr) {
        *out = nullptr;
    }
    if (room == nullptr || !loadSeq() || !loadRooms()) {
        return -1;
    }
    RoomOut& o = gOut[room];
    if (!o.built) {
        std::vector<Row> rows;
        for (const RoomRec& rec : gRooms) {
            if (rec.map == room) {
                rows = buildRoom(rec);
                break;
            }
        }
        publish(o, rows);
    }
    if (out != nullptr) {
        *out = o.rows.empty() ? nullptr : o.rows.data();
    }
    return (int)o.rows.size();
}

int rtScriptLoadAll(void) {
    if (!loadSeq() || !loadRooms()) {
        return -1;
    }
    const std::string key = gUserDir.empty() ? std::string() : filesKey();
    std::map<std::string, std::vector<Row>> all;
    if (!gUserDir.empty() && readCache(key, all)) {
        for (const RoomRec& rec : gRooms) {
            RoomOut& o = gOut[rec.map];
            if (!o.built) {
                publish(o, all[rec.map]);
            }
        }
    } else {
        rtMark("remake tables: every room's script rows being made (%zu rooms)", gRooms.size());
        for (const RoomRec& rec : gRooms) {
            RoomOut& o = gOut[rec.map];
            if (!o.built) {
                publish(o, buildRoom(rec));
            }
            /* (the rows again from what was published, for the cache) */
            std::vector<Row>& rows = all[rec.map];
            for (const RtStmt& s : o.rows) {
                Row r;
                r.target = s.target;
                r.action = s.action;
                r.args.assign(s.args, s.args + s.nArgs);
                for (int t = 0; t < s.nTerms; t++) {
                    const RtTerm& rt = s.terms[t];
                    FTerm ft;
                    ft.lo = rt.seqLo;
                    ft.hi = rt.seqHi;
                    ft.excl.assign(rt.excl, rt.excl + rt.nExcl);
                    ft.other.assign(rt.lits, rt.lits + rt.nLits);
                    r.terms.push_back(ft);
                }
                r.condition = s.condition;
                r.gcSeq = s.gcSeq;
                r.func = s.func;
                r.entry = s.entry;
                r.module = s.module;
                rows.push_back(std::move(r));
            }
        }
        if (!gUserDir.empty()) {
            writeCache(key, all);
        }
        /* the modules read into statements are not needed once every room's rows are made */
        rtMark("remake tables: every room's script rows made (%zu modules read)", gModules.size());
        for (auto& kv : gModules) {
            delete kv.second;
        }
        gModules.clear();
    }
    int n = 0;
    for (const RoomRec& rec : gRooms) {
        n += (int)gOut[rec.map].rows.size();
    }
    return n;
}

RtScript* rtScriptLoad(const char* rel) {
    if (rel == nullptr) {
        return nullptr;
    }
    applyRoot();
    return loadModule(rel);
}
RtScript* rtScriptLoadFolded(const char* rel) {
    RtScript* s = rtScriptLoad(rel);
    if (s != nullptr) {
        s->fold = true;
    }
    return s;
}
RtScript* rtScriptLoadProps(const char* rel) {
    RtScript* s = rtScriptLoad(rel);
    if (s != nullptr) {
        s->props = true;
    }
    return s;
}
void rtScriptFree(RtScript* s) { delete s; }
int rtScriptDepCount(const RtScript* s) { return s != nullptr ? (int)s->deps.size() : 0; }
const char* rtScriptDep(const RtScript* s, int i) {
    return s != nullptr && i >= 0 && i < (int)s->deps.size() ? s->deps[(size_t)i].c_str() : nullptr;
}
int rtScriptFuncCount(const RtScript* s) { return s != nullptr ? (int)s->funcs.size() : 0; }
const char* rtScriptFuncName(const RtScript* s, int i) {
    return s != nullptr && i >= 0 && i < (int)s->funcs.size() ? s->funcs[(size_t)i]->name.c_str() : nullptr;
}
const char* rtScriptFuncNamespace(const RtScript* s, int i) {
    return s != nullptr && i >= 0 && i < (int)s->funcs.size() ? s->funcs[(size_t)i]->ns.c_str() : nullptr;
}
const char* rtScriptFuncQualName(const RtScript* s, int i) {
    return s != nullptr && i >= 0 && i < (int)s->funcs.size() ? s->funcs[(size_t)i]->qual.c_str() : nullptr;
}
int rtScriptFuncFind(const RtScript* s, const char* qualName) {
    for (int i = 0; s != nullptr && qualName != nullptr && i < (int)s->funcs.size(); i++) {
        if (s->funcs[(size_t)i]->qual == qualName) {
            return i;
        }
    }
    return -1;
}
int rtScriptDeclGlobals(const RtScript* s, const char* type, const char** names, int max) {
    if (s == nullptr || type == nullptr) {
        return 0;
    }
    int n = 0;
    for (const GlobalDecl& g : s->rd.globals) {
        if (dtStr(g.dt) != type) {
            continue;
        }
        if (names != nullptr && n < max) {
            names[n] = g.name.c_str();
        }
        n++;
    }
    return n;
}
int rtScriptGlobalNames(const RtScript* s, const char* prefix, const char** names, int max) {
    if (s == nullptr) {
        return 0;
    }
    const size_t pl = prefix != nullptr ? std::strlen(prefix) : 0;
    int n = 0;
    for (int k = 0; k < 2; k++) {
        for (const GlobalDecl& g : k == 0 ? s->rd.globals : s->rd.usedGlobals) {
            if (pl != 0 && g.name.compare(0, pl, prefix) != 0) {
                continue;
            }
            if (names != nullptr && n < max) {
                names[n] = g.name.c_str();
            }
            n++;
        }
    }
    return n;
}
int rtScriptFuncGlobals(const RtScript* s, int i, const char* type, const char** names, int max) {
    if (s == nullptr || i < 0 || i >= (int)s->funcs.size() || type == nullptr) {
        return 0;
    }
    std::vector<const char*> got;
    for (const Ins& in : s->funcs[(size_t)i]->bc) {
        if ((in.op != OP_PGA && in.op != OP_PshGPtr) || !(in.a[0] & 1)) {
            continue;
        }
        const int64_t gi = in.a[0] >> 1;
        if (gi < 0 || gi >= (int64_t)s->rd.usedGlobals.size()) {
            continue;
        }
        const GlobalDecl& g = s->rd.usedGlobals[(size_t)gi];
        if (dtStr(g.dt) != type) {
            continue;
        }
        bool dup = false;
        for (const char* x : got) {
            dup = dup || g.name == x;
        }
        if (!dup) {
            got.push_back(g.name.c_str());
        }
    }
    for (int k = 0; names != nullptr && k < max && k < (int)got.size(); k++) {
        names[k] = got[(size_t)k];
    }
    return (int)got.size();
}
int rtScriptFuncStmts(RtScript* s, int i, const RtStmt** out) {
    if (out != nullptr) {
        *out = nullptr;
    }
    if (s == nullptr || i < 0 || i >= (int)s->funcs.size()) {
        return 0;
    }
    loadSeq();
    if (s->api.empty()) {
        s->api.assign(s->funcs.size(), nullptr);
    }
    const size_t fi = (size_t)i;
    if (s->api[fi] == nullptr) {
        const std::vector<Stmt>& st = funcStmts(s, fi);
        std::vector<Row> rows;
        for (const Stmt& x : st) {
            WRow w;
            w.func = s->funcs[fi]->qual;
            w.module = s->path;
            w.guard = x.guard;
            if (x.call) {
                w.action = x.extra ? x.fn->qual : "";
                w.args = x.args;
            } else {
                w.target = x.extra ? x.name : "?";
                w.action = "=";
                w.args.push_back(x.extra ? x.val : "?");
            }
            const std::vector<FTerm> ft = seqTerms(x.guard);
            rows.push_back(toRow(w, ft));
        }
        RoomOut* o = new RoomOut();
        publish(*o, rows);
        s->api[fi] = o;
    }
    const RoomOut* o = (const RoomOut*)s->api[fi];
    if (out != nullptr) {
        *out = o->rows.empty() ? nullptr : o->rows.data();
    }
    return (int)o->rows.size();
}

} /* extern "C" */


/* ---- camera shots and the expression evaluator ---- */
namespace rtsdetail {

/* a room's script globals (from every module of the room): name -> (the value its initialiser stores, its type) */
struct RoomCtx {
    std::map<std::string, std::pair<std::string, std::string>> glob;
    /* the room's point getters: script functions with no arguments whose whole body returns one literal
     * Vec3 (-> Vec3(4.5, 8.0, -22.0)); the reader shows only "return v0" */
    std::map<std::string, std::vector<double>> getters;
    std::string room; /* the GameCube room (= the remake's MapId room) these shots are read for */
};

struct CamOut {
    int generation = -1;
    RoomCtx ctx;
    std::deque<std::string> strs;
    std::vector<RtCamShot> shots;
};
std::map<std::string, CamOut> gCam;

/* "Vec3(1.0, 2, -3.5)<tail>" or "math::Vec3(...)<tail>": the three numbers and what follows; 0 when not literal */
int parseVec3(const std::string& s, float v[3], std::string& tail) {
    const float nan = std::nanf("");
    v[0] = v[1] = v[2] = nan;
    tail = s;
    size_t p = 0;
    if (startsWith(s, "math::Vec3(")) {
        p = 11;
    } else if (startsWith(s, "Vec3(")) {
        p = 5;
    } else {
        return 0;
    }
    const size_t close = s.find(')', p);
    if (close == std::string::npos) {
        return 0;
    }
    const std::vector<std::string> parts = split(s.substr(p, close - p), ',');
    if (parts.size() != 3) {
        return 0;
    }
    float t[3];
    for (int k = 0; k < 3; k++) {
        const char* b = parts[(size_t)k].c_str();
        char* e = nullptr;
        t[k] = (float)strtod(b, &e);
        while (e != nullptr && *e == ' ') {
            e++;
        }
        if (e == b || e == nullptr || *e != '\0') {
            return 0;
        }
    }
    v[0] = t[0];
    v[1] = t[1];
    v[2] = t[2];
    tail = s.substr(close + 1);
    return 1;
}

float parseNum(const std::string& s) {
    const char* b = s.c_str();
    char* e = nullptr;
    const double d = strtod(b, &e);
    return e != b && e != nullptr && *e == '\0' ? (float)d : std::nanf("");
}

/* exactly ".opMul(<the scale>)" or ".opMul(<the scale>).opAdd(OFFSET_<room>)": the literal is a whole GameCube point
 * (the scale global's name a key, port/remake_names.h) */
bool gcTail(const std::string& t) {
    const std::string kMul = std::string(".opMul(") + rtNameOf("#ha6373dacc76e7be2") + ")";
    static const char kAdd[] = ".opAdd(OFFSET_";
    if (!startsWith(t, kMul.c_str())) {
        return false;
    }
    const std::string rest = t.substr(kMul.size());
    if (rest.empty()) {
        return true;
    }
    if (!startsWith(rest, kAdd) || rest.back() != ')') {
        return false;
    }
    const std::string room = rest.substr(sizeof(kAdd) - 1, rest.size() - sizeof(kAdd));
    for (char c : room) {
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_')) {
            return false;
        }
    }
    return !room.empty();
}

void addGlobals(RtScript* m, RoomCtx& c) {
    for (const GlobalDecl& g : m->rd.globals) {
        if (g.init == nullptr || c.glob.count(g.name)) {
            continue;
        }
        std::vector<Stmt> st;
        try {
            st = m->dec->run(g.init);
        } catch (...) {
            continue;
        }
        for (const Stmt& s : st) {
            if (!s.call && startsWith(s.text, (g.name + " = ").c_str())) {
                c.glob[g.name] = std::make_pair(s.text.substr(g.name.size() + 3), dtStr(g.dt));
            }
        }
    }
}

/* RoomCtx::getters from one module: the exact AngelScript shape of "return Vec3(x, y, z);" in a function with no
 * arguments (return slot made, three float constants pushed last argument first, Vec3(float, float, float) into a
 * temporary, assigned to the return slot, the temporary freed). 65 such functions in the remake's room scripts, all
 * in this one shape (tou_03's Mario and fighter close-ups, dou_11, muj_00, bom_01, muj_20 ...). */
void addGetters(RtScript* m, RoomCtx& c) {
    static const int kShape[] = {OP_SUSPEND, OP_PshVPtr, OP_CALLSYS, OP_PshC4, OP_PshC4, OP_PshC4, OP_PSF,
                                 OP_CALLSYS, OP_PSF,     OP_PshVPtr, OP_CALLSYS, OP_PSF, OP_CALLSYS, OP_RET};
    const size_t n = sizeof(kShape) / sizeof(kShape[0]);
    for (const Func* f : m->funcs) {
        if (f == nullptr || !f->hasBc || f->objtype != nullptr || !f->params.empty() || f->bc.size() != n ||
            c.getters.count(f->qual)) {
            continue;
        }
        bool same = true;
        for (size_t i = 0; i < n && same; i++) {
            same = f->bc[i].op == kShape[i];
        }
        if (!same) {
            continue;
        }
        const int64_t ctor = f->bc[7].a[0];
        const Func* fn = ctor >= 0 && (size_t)ctor < m->rd.usedFuncs.size() ? m->rd.usedFuncs[(size_t)ctor] : nullptr;
        if (fn == nullptr || fn->params.size() != 3 || fn->objtype == nullptr || tiStr(fn->objtype) != "math::Vec3" ||
            fn->name != "$beh0") {
            continue;
        }
        c.getters[f->qual] = {f32(f->bc[5].a[0]), f32(f->bc[4].a[0]), f32(f->bc[3].a[0])};
    }
}

/* a value: 0 none, 1 number, 3 vector, 4 a character handle, 5 a string */
struct EV {
    int k = 0;
    double v[3] = {0, 0, 0};
    std::string hk, hn;
};

struct Evaluator {
    const RoomCtx* ctx = nullptr;
    RtCamResolve res = nullptr;
    void* user = nullptr;
    std::set<std::string> busy; /* globals being evaluated (cycles) */
    std::set<std::pair<std::string, std::string>> chars; /* characters whose position was asked */
    bool height = false;
    const std::string* s = nullptr;
    size_t p = 0;
    int depth = 0;

    void ws() {
        while (p < s->size() && (*s)[p] == ' ') {
            p++;
        }
    }
    bool eat(char c) {
        ws();
        if (p < s->size() && (*s)[p] == c) {
            p++;
            return true;
        }
        return false;
    }
    static EV num(double x) {
        EV e;
        e.k = 1;
        e.v[0] = x;
        return e;
    }
    static EV vec(double x, double y, double z) {
        EV e;
        e.k = 3;
        e.v[0] = x;
        e.v[1] = y;
        e.v[2] = z;
        return e;
    }
    EV run(const std::string& text) {
        const std::string* os = s;
        const size_t op = p;
        s = &text;
        p = 0;
        EV e = expr();
        ws();
        if (p != text.size()) {
            e.k = 0;
        }
        s = os;
        p = op;
        return e;
    }
    EV expr() {
        if (++depth > 64) {
            depth--;
            return EV();
        }
        EV a = term();
        for (;;) {
            ws();
            if (p + 1 < s->size() && ((*s)[p] == '+' || (*s)[p] == '-') && (*s)[p + 1] == ' ') {
                const char o = (*s)[p++];
                EV b = term();
                a = arith(a, b, o);
            } else {
                break;
            }
        }
        depth--;
        return a;
    }
    EV term() {
        EV a = unary();
        for (;;) {
            ws();
            if (p + 1 < s->size() && ((*s)[p] == '*' || (*s)[p] == '/') && (*s)[p + 1] == ' ') {
                const char o = (*s)[p++];
                EV b = unary();
                a = arith(a, b, o);
            } else {
                break;
            }
        }
        return a;
    }
    static EV arith(const EV& a, const EV& b, char o) {
        if (a.k == 1 && b.k == 1) {
            const double x = a.v[0], y = b.v[0];
            return num(o == '+' ? x + y : o == '-' ? x - y : o == '*' ? x * y : x / y);
        }
        if (a.k == 3 && b.k == 3 && (o == '+' || o == '-')) {
            return o == '+' ? vec(a.v[0] + b.v[0], a.v[1] + b.v[1], a.v[2] + b.v[2])
                            : vec(a.v[0] - b.v[0], a.v[1] - b.v[1], a.v[2] - b.v[2]);
        }
        if (a.k == 3 && b.k == 1 && (o == '*' || o == '/')) {
            const double f = o == '*' ? b.v[0] : 1.0 / b.v[0];
            return vec(a.v[0] * f, a.v[1] * f, a.v[2] * f);
        }
        if (a.k == 1 && b.k == 3 && o == '*') {
            return vec(a.v[0] * b.v[0], a.v[0] * b.v[1], a.v[0] * b.v[2]);
        }
        return EV();
    }
    EV unary() {
        ws();
        if (p < s->size() && (*s)[p] == '-' && p + 1 < s->size() && !((*s)[p + 1] >= '0' && (*s)[p + 1] <= '9')) {
            p++;
            EV a = unary();
            if (a.k == 1) {
                a.v[0] = -a.v[0];
            } else if (a.k == 3) {
                a.v[0] = -a.v[0];
                a.v[1] = -a.v[1];
                a.v[2] = -a.v[2];
            } else {
                a.k = 0;
            }
            return a;
        }
        return postfix();
    }
    std::vector<EV> args() {
        std::vector<EV> out;
        if (eat(')')) {
            return out;
        }
        for (;;) {
            out.push_back(expr());
            if (eat(',')) {
                continue;
            }
            if (!eat(')')) {
                out.push_back(EV()); /* (malformed: makes the call fail) */
                out.back().k = -1;
            }
            return out;
        }
    }
    std::string ident() {
        ws();
        const size_t b = p;
        while (p < s->size()) {
            const char c = (*s)[p];
            if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_' ||
                (unsigned char)c >= 0x80) {
                p++;
            } else if (c == ':' && p + 2 < s->size() && (*s)[p + 1] == ':') {
                p += 2;
            } else {
                break;
            }
        }
        return s->substr(b, p - b);
    }
    EV postfix() {
        EV a = primary();
        for (;;) {
            ws();
            if (p >= s->size() || (*s)[p] != '.') {
                return a;
            }
            p++;
            const std::string m = ident();
            if (!eat('(')) {
                return EV(); /* (a property: unknown) */
            }
            const std::vector<EV> av = args();
            a = method(a, m, av);
        }
    }
    EV method(const EV& a, const std::string& m, const std::vector<EV>& av) {
        for (const EV& x : av) {
            if (x.k <= 0) {
                return EV();
            }
        }
        if (av.size() == 1 && (m == "opAdd" || m == "opSub" || m == "opMul" || m == "opDiv")) {
            const EV& b = av[0];
            if (m == "opMul" && a.k == 3 && b.k == 3) {
                return vec(a.v[0] * b.v[0], a.v[1] * b.v[1], a.v[2] * b.v[2]);
            }
            if (m == "opDiv" && a.k == 3 && b.k == 3) {
                return vec(a.v[0] / b.v[0], a.v[1] / b.v[1], a.v[2] / b.v[2]);
            }
            return arith(a, b, m == "opAdd" ? '+' : m == "opSub" ? '-' : m == "opMul" ? '*' : '/');
        }
        if (av.empty() && a.k == 3) {
            if (nameIs(m, "#hf5c3729a427ca800")) {
                return num(a.v[0]);
            }
            if (nameIs(m, "#hf5c3739a427ca9b3")) {
                return num(a.v[1]);
            }
            if (nameIs(m, "#hf5c3749a427cab66")) {
                return num(a.v[2]);
            }
            if (m == "opNeg") {
                return vec(-a.v[0], -a.v[1], -a.v[2]);
            }
            if (m == "length") {
                return num(std::sqrt(a.v[0] * a.v[0] + a.v[1] * a.v[1] + a.v[2] * a.v[2]));
            }
        }
        if (av.empty() && a.k == 1 && m == "opNeg") {
            return num(-a.v[0]);
        }
        return EV();
    }
    EV global(const std::string& name) {
        if (ctx == nullptr) {
            return EV();
        }
        auto it = ctx->glob.find(name);
        if (it == ctx->glob.end() || busy.count(name)) {
            return EV();
        }
        const std::string& text = it->second.first;
        const std::string& type = it->second.second;
        if (type.find("float") != std::string::npos && isInt(text)) {
            /* (SetG4 stores a float global's bits as an int) */
            return num(f32(strtoll(text.c_str(), nullptr, 10)));
        }
        busy.insert(name);
        EV e = run(text);
        busy.erase(name);
        return e;
    }
    EV primary() {
        ws();
        if (p >= s->size()) {
            return EV();
        }
        const char c = (*s)[p];
        if (c == '(') {
            p++;
            EV e = expr();
            return eat(')') ? e : EV();
        }
        if (c == '"') {
            const size_t e = s->find('"', p + 1);
            if (e == std::string::npos) {
                return EV();
            }
            EV r;
            r.k = 5;
            r.hn = s->substr(p + 1, e - p - 1);
            p = e + 1;
            return r;
        }
        if ((c >= '0' && c <= '9') || c == '-') {
            const char* b = s->c_str() + p;
            char* e = nullptr;
            const double d = strtod(b, &e);
            if (e == b) {
                return EV();
            }
            p += (size_t)(e - b);
            return num(d);
        }
        const std::string id = ident();
        if (id.empty()) {
            return EV();
        }
        if (!eat('(')) {
            if (id == "nan" || id == "inf") {
                return EV();
            }
            return global(id);
        }
        const std::vector<EV> av = args();
        for (const EV& x : av) {
            if (x.k <= 0) {
                return EV();
            }
        }
        return call(id, av);
    }
    EV call(const std::string& id, const std::vector<EV>& av) {
        if (av.empty() && ctx != nullptr) {
            auto g = ctx->getters.find(id);
            if (g != ctx->getters.end()) {
                return vec(g->second[0], g->second[1], g->second[2]);
            }
            if (nameIs(id, "tou::#hd584145b7d9d4582")) {
                /* the shared tou module's room offset: tou_10, tou_08 and tou_07 their OFFSET_ global, any other
                 * room Vec3(0, 0, 0) */
                const std::string& r = ctx->room;
                if (r == "tou_10" || r == "tou_08" || r == "tou_07") {
                    return global("OFFSET_" + r);
                }
                return vec(0, 0, 0);
            }
        }
        if (id == "Vec3" || id == "math::Vec3") {
            if (av.size() == 3 && av[0].k == 1 && av[1].k == 1 && av[2].k == 1) {
                return vec(av[0].v[0], av[1].v[0], av[2].v[0]);
            }
            if (av.size() == 1 && av[0].k == 3) {
                return av[0];
            }
            return EV(); /* (Vec3(): a local the script fills field by field, not followed) */
        }
        if (nameIs(id, "math::#h26024f7643480360::#h0b3817b50ce7bfed")) {
            return vec(1, 0, 0);
        }
        if (nameIs(id, "math::#h26024f7643480360::#h0b3816b50ce7be3a")) {
            return vec(0, 1, 0);
        }
        if (nameIs(id, "math::#h26024f7643480360::#h0b3815b50ce7bc87")) {
            return vec(0, 0, 1);
        }
        if (nameIs(id, "math::#h26024f7643480360::Zero")) {
            return vec(0, 0, 0);
        }
        const size_t gh = id.rfind("::GetHandle");
        if (gh != std::string::npos && gh + 11 == id.size()) {
            EV h;
            h.k = 4;
            h.hk = id.substr(0, gh);
            if (av.size() == 1 && av[0].k == 5) {
                h.hn = av[0].hn;
            } else if (!av.empty()) {
                return EV();
            }
            return h;
        }
        if (nameIs(id, "party::#h1aa224c96fffbe4c") && av.empty()) {
            EV h;
            h.k = 4;
            h.hk = "party";
            h.hn = "following";
            return h;
        }
        static const char* const kPos[] = {"chr::#hccacb13194bef917", "chr::#h886a663fc081a13d", "chr::#h886a653fc0819f8a", "chr::#h886a643fc0819dd7"};
        int comp = -2;
        for (int k = 0; k < 4; k++) {
            if (nameIs(id, kPos[k])) {
                comp = k - 1;
            }
        }
        const int what = comp >= -1                                ? 0
                         : nameIs(id, "chr::#hc4315eed5f97be74") ? 1
                         : nameIs(id, "chr::#hdc943c51710f2753") ? 2
                                                                   : -1;
        if (what >= 0 && av.size() == 1 && av[0].k == 4) {
            chars.insert(std::make_pair(av[0].hk, av[0].hn));
            height = height || what != 0;
            float out[3] = {0, 0, 0};
            if (res == nullptr || !res(user, av[0].hk.c_str(), av[0].hn.c_str(), what, out)) {
                return EV();
            }
            if (what != 0) {
                return num(out[0]);
            }
            return comp < 0 ? vec(out[0], out[1], out[2]) : num(out[comp]);
        }
        return EV();
    }
};

/* the probe resolver: every character at the same place */
struct Probe {
    float pos[3];
};
int probeResolve(void* user, const char* kind, const char* name, int what, float out[3]) {
    (void)kind;
    (void)name;
    const Probe* pr = (const Probe*)user;
    if (what != 0) {
        out[0] = 1.0f; /* (a height: the shot is still computable; no fixed offset is given for it) */
        return 1;
    }
    out[0] = pr->pos[0];
    out[1] = pr->pos[1];
    out[2] = pr->pos[2];
    return 1;
}

/* how one point works out: 'a'/'b' folded (out), 'c' relative (chr + ofs when one character), 'd' not */
char classifyPoint(const RoomCtx& ctx, const std::string& text, bool literal, float out[3], std::string& chr,
                   float ofs[3]) {
    const float nan = std::nanf("");
    for (int k = 0; k < 3; k++) {
        out[k] = ofs[k] = nan;
    }
    chr.clear();
    Evaluator e;
    e.ctx = &ctx;
    EV v = e.run(text);
    if (v.k == 3) {
        for (int k = 0; k < 3; k++) {
            out[k] = (float)v.v[k];
        }
        return literal ? 'a' : 'b';
    }
    if (e.chars.empty()) {
        return 'd';
    }
    Probe p0 = {{0, 0, 0}}, p1 = {{1000, 2000, 3000}};
    Evaluator e0, e1;
    e0.ctx = e1.ctx = &ctx;
    e0.res = e1.res = probeResolve;
    e0.user = &p0;
    e1.user = &p1;
    const EV v0 = e0.run(text), v1 = e1.run(text);
    if (v0.k != 3 || v1.k != 3) {
        return 'd';
    }
    if (e0.chars.size() == 1 && !e0.height) {
        bool affine = true;
        for (int k = 0; k < 3; k++) {
            affine = affine && std::fabs((v1.v[k] - v0.v[k]) - p1.pos[k]) < 1e-3 * std::fabs(p1.pos[k]);
        }
        if (affine) {
            chr = e0.chars.begin()->first + ":" + e0.chars.begin()->second;
            for (int k = 0; k < 3; k++) {
                ofs[k] = (float)v0.v[k];
            }
        }
    }
    return 'c';
}

void buildCam(const std::string& room, CamOut& co) {
    const RoomRec* rec = nullptr;
    for (const RoomRec& r : gRooms) {
        if (r.map == room) {
            rec = &r;
            break;
        }
    }
    if (rec == nullptr || rec->script.empty()) {
        return;
    }
    co.ctx.room = room;
    const std::vector<std::string> mods = roomModules(rec->script);
    for (const std::string& path : mods) {
        if (RtScript* m = moduleAt(path)) {
            addGlobals(m, co.ctx);
            addGetters(m, co.ctx);
        }
    }
    static const char* const kKinds[][2] = {
        {"cam::#h7c6455fcf81cbaee", "#h7c6455fcf81cbaee"},
        {"cam::#h6388814d2695bf09", "#h6388814d2695bf09"},
        {"cam::#h21fe50fdaafcdbfd", "#h21fe50fdaafcdbfd"},
        {"cam::#haad8e6ee7ce8f02a", "#haad8e6ee7ce8f02a"},
        {"cam::#hf3b512163c5cc1cb", "#hf3b512163c5cc1cb"},
        {"cam::#hb2fe2070c9551826", "#hb2fe2070c9551826"},
        {"cam::#h42fd28d68b555a02", "#h42fd28d68b555a02"},
        {"helper::Cam::Evt::#h7c6455fcf81cbaee", "Evt::#h7c6455fcf81cbaee"},
        {"cam::#hde7b668930f2c8bf", "#hde7b668930f2c8bf"},
        {"cam::#hdb7803d84c1223e3", "#hdb7803d84c1223e3"},
    };
    auto keepS = [&](const std::string& s) {
        co.strs.push_back(s);
        return co.strs.back().c_str();
    };
    const char* roomS = keepS(room);
    std::set<std::string> seenMods;
    for (const std::string& path : mods) {
        RtScript* m = moduleAt(path);
        if (m == nullptr || !seenMods.insert(path).second) {
            continue;
        }
        const size_t sl = path.rfind('/');
        const char* modS = keepS(sl == std::string::npos ? path : path.substr(sl + 1));
        for (int fi = 0; fi < (int)m->funcs.size(); fi++) {
            const RtStmt* rows;
            const int n = rtScriptFuncStmts(m, fi, &rows);
            int order = 0;
            for (int k = 0; k < n; k++) {
                const char* kind = nullptr;
                for (const auto& kk : kKinds) {
                    if (rows[k].action != nullptr && nameIs(rows[k].action, kk[0])) {
                        kind = rtNameOf(kk[1]); /* (the player's name: RtCamShot::kind) */
                    }
                }
                if (kind == nullptr) {
                    continue;
                }
                const float nan = std::nanf("");
                RtCamShot c;
                memset(&c, 0, sizeof(c));
                c.room = roomS;
                c.module = modS;
                c.func = keepS(rows[k].func);
                c.order = order++;
                c.kind = kind;
                for (int a = 0; a < 3; a++) {
                    c.eye[a] = c.at[a] = c.recast[a] = c.gcEye[a] = c.gcAt[a] = c.eyeOfs[a] = c.atOfs[a] = nan;
                }
                c.ms = nan;
                c.relative = nameIs(kind, "#h21fe50fdaafcdbfd");
                const std::vector<std::string> args(rows[k].args, rows[k].args + rows[k].nArgs);
                std::string eyeTail, atTail, all, move, eyeExpr, atExpr, eyeChr, atChr;
                for (size_t a = 0; a < args.size(); a++) {
                    all += (a ? " | " : "") + args[a];
                }
                const bool viewOne = strncmp(kind, "SetView", 7) == 0;
                const bool point = strstr(kind, rtNameOf("#h7c6455fcf81cbaee")) != nullptr || viewOne;
                if (point) {
                    const size_t base = c.relative ? 1 : 0;
                    if (viewOne && !args.empty()) {
                        (nameIs(kind, "#hde7b668930f2c8bf") ? eyeExpr : atExpr) = args[0];
                    } else if (args.size() > base + 1) {
                        eyeExpr = args[base];
                        atExpr = args[base + 1];
                        if (c.relative) {
                            const std::string getPos = std::string("chr::") + rtNameOf("#hccacb13194bef917") + "(";
                            eyeExpr = getPos + args[0] + ").opAdd(" + args[1] + ")";
                            atExpr = getPos + args[0] + ").opAdd(" + args[2 < args.size() ? 2 : 1] + ")";
                        }
                    }
                    float lit[3];
                    const bool eyeLit = !c.relative && !eyeExpr.empty() && parseVec3(eyeExpr, lit, eyeTail) &&
                                        (eyeTail.empty() || gcTail(eyeTail));
                    if (eyeLit && gcTail(eyeTail)) {
                        memcpy(c.gcEye, lit, sizeof(lit));
                    }
                    const bool atLit = !c.relative && !atExpr.empty() && parseVec3(atExpr, lit, atTail) &&
                                       (atTail.empty() || gcTail(atTail));
                    if (atLit && gcTail(atTail)) {
                        memcpy(c.gcAt, lit, sizeof(lit));
                    }
                    c.gcUnits = eyeLit && atLit && gcTail(eyeTail) && gcTail(atTail);
                    if (!c.gcUnits) {
                        for (int a = 0; a < 3; a++) {
                            c.gcEye[a] = c.gcAt[a] = nan;
                        }
                    }
                    /* the class of the worse point */
                    char ce = 'a', ca = 'a';
                    if (!eyeExpr.empty()) {
                        ce = classifyPoint(co.ctx, eyeExpr, eyeLit, c.eye, eyeChr, c.eyeOfs);
                    }
                    if (!atExpr.empty()) {
                        ca = classifyPoint(co.ctx, atExpr, atLit, c.at, atChr, c.atOfs);
                    }
                    c.evalClass = std::max(ce, ca);
                    if (nameIs(kind, "#h6388814d2695bf09") && args.size() > 2) {
                        std::string t, ch;
                        float o[3];
                        classifyPoint(co.ctx, args[2], false, c.recast, ch, o);
                    }
                    if (nameIs(kind, "Evt::#h7c6455fcf81cbaee") && args.size() > 3) {
                        c.ms = parseNum(args[2]);
                        move = args[3];
                    }
                } else if (!nameIs(kind, "#h42fd28d68b555a02") && !args.empty()) {
                    c.ms = parseNum(args[0]);
                    if (args.size() > 1) {
                        move = args[1];
                    }
                }
                c.eyeTail = keepS(eyeTail);
                c.atTail = keepS(atTail);
                c.eyeChr = keepS(eyeChr);
                c.atChr = keepS(atChr);
                c.moveType = keepS(move);
                c.condition = keepS(rows[k].condition);
                c.eyeExpr = keepS(eyeExpr);
                c.atExpr = keepS(atExpr);
                c.args = keepS(all);
                co.shots.push_back(c);
            }
        }
    }
}

CamOut* camFor(const char* room) {
    if (room == nullptr || !loadSeq() || !loadRooms()) {
        return nullptr;
    }
    CamOut& co = gCam[room];
    if (co.generation != gGeneration) {
        co = CamOut();
        co.generation = gGeneration;
        buildCam(room, co);
    }
    return &co;
}

} // namespace rtsdetail

extern "C" {

int rtScriptCamShots(const char* room, const RtCamShot** out) {
    if (out != nullptr) {
        *out = nullptr;
    }
    CamOut* co = camFor(room);
    if (co == nullptr) {
        return -1;
    }
    if (out != nullptr) {
        *out = co->shots.empty() ? nullptr : co->shots.data();
    }
    return (int)co->shots.size();
}

int rtScriptEvalExpr(const char* room, const char* text, RtCamResolve resolve, void* user, float out[3]) {
    CamOut* co = camFor(room);
    if (co == nullptr || text == nullptr) {
        return 0;
    }
    Evaluator e;
    e.ctx = &co->ctx;
    e.res = resolve;
    e.user = user;
    const std::string t(text);
    const EV v = e.run(t);
    if (v.k == 1) {
        out[0] = (float)v.v[0];
        return 1;
    }
    if (v.k == 3) {
        for (int k = 0; k < 3; k++) {
            out[k] = (float)v.v[k];
        }
        return 3;
    }
    return 0;
}

int rtScriptCamShotEval(const RtCamShot* shot, RtCamResolve resolve, void* user, float eye[3], float at[3]) {
    if (shot == nullptr || shot->evalClass == 0 || shot->evalClass == 'd') {
        return 0;
    }
    float e[3], a[3];
    if (shot->eyeExpr[0] != '\0' && rtScriptEvalExpr(shot->room, shot->eyeExpr, resolve, user, e) != 3) {
        return 0;
    }
    if (shot->atExpr[0] != '\0' && rtScriptEvalExpr(shot->room, shot->atExpr, resolve, user, a) != 3) {
        return 0;
    }
    if (eye != nullptr && shot->eyeExpr[0] != '\0') {
        memcpy(eye, e, sizeof(e));
    }
    if (at != nullptr && shot->atExpr[0] != '\0') {
        memcpy(at, a, sizeof(a));
    }
    return 1;
}

float rtScriptGcScale(const char* room) {
    float v[3];
    return rtScriptEvalExpr(room, rtNameOf("#ha6373dacc76e7be2"), nullptr, nullptr, v) == 1 ? v[0] : std::nanf("");
}

} /* extern "C" */
