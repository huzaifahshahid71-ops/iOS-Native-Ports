// Tests for the mod system's parsers: JSON (modjson), zip packages (modzip),
// binary glTF meshes (modglbparse), mod ids and the mod manager's activation
// rules (modmanager).
//
// usage: openblood_mod_parsers_test [scratch folder]
//
// The scratch folder (default: mod_parsers_test next to the executable)
// receives the test archives and mod folders. The manager part scans it
// through OPENBLOOD_MODS_DIR and only enables mods whose ids start with
// "obmtest"; it never saves obm.config.json.
#include "engine/mods/_sdl/modglbparse.h"
#include "engine/mods/_sdl/modjson.h"
#include "engine/mods/_sdl/modmanager.h"
#include "engine/mods/_sdl/modzip.h"
#include "engine/system/_sdl/disc.h"
#include "engine/system/_sdl/pczip.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/userfiles.h"
#include "hitman3/levelcontrol/levellinking.h"
#include <SDL3/SDL.h>
#include <zlib.h>

// The game's level table (levellinking.cpp), which the manager reads to find a
// level's campaign slot from its base scene. Only the mission folders matter here.
const char *ZLevelLinking::s_asLevelname[13][8] = {
    { "M00", "", "", "", "", "", "", "" }, { "M01", "", "", "", "", "", "", "" }, { "M03", "", "", "", "", "", "", "" },
    { "M04", "", "", "", "", "", "", "" }, { "M05", "", "", "", "", "", "", "" }, { "M06", "", "", "", "", "", "", "" },
    { "M02", "", "", "", "", "", "", "" }, { "M08", "", "", "", "", "", "", "" }, { "M09", "", "", "", "", "", "", "" },
    { "M10", "", "", "", "", "", "", "" }, { "M11", "", "", "", "", "", "", "" }, { "M12", "", "", "", "", "", "", "" },
    { "M13", "", "", "", "", "", "", "" }
};

static int32 s_lChecks = 0;
static int32 s_lFailures = 0;

#define CHECK(expr) \
    do { \
        s_lChecks++; \
        if (!(expr)) { \
            s_lFailures++; \
            SDL_Log("FAIL %s:%d: %s", __FILE__, __LINE__, #expr); \
        } \
    } while (0)

static char s_szScratch[1024];

// A growable byte buffer.
struct SBytes {
    uint8 *pData;
    size_t lSize;
    size_t lCap;
};

static void BytesFree(SBytes *pBuf) {
    SDL_free(pBuf->pData);
    SDL_zero(*pBuf);
}

static void BytesAppend(SBytes *pBuf, const void *pData, size_t lSize) {
    if (pBuf->lSize + lSize > pBuf->lCap) {
        size_t lNext = pBuf->lCap ? pBuf->lCap * 2 : 256;
        while (lNext < pBuf->lSize + lSize)
            lNext *= 2;
        pBuf->pData = static_cast<uint8 *>(SDL_realloc(pBuf->pData, lNext));
        SDL_assert_always(pBuf->pData);
        pBuf->lCap = lNext;
    }
    if (lSize)
        SDL_memcpy(pBuf->pData + pBuf->lSize, pData, lSize);
    pBuf->lSize += lSize;
}

static void BytesU16(SBytes *pBuf, uint32 lValue) {
    const uint8 a[2] = { static_cast<uint8>(lValue), static_cast<uint8>(lValue >> 8) };
    BytesAppend(pBuf, a, 2);
}

static void BytesU32(SBytes *pBuf, uint32 lValue) {
    const uint8 a[4] = { static_cast<uint8>(lValue), static_cast<uint8>(lValue >> 8), static_cast<uint8>(lValue >> 16),
        static_cast<uint8>(lValue >> 24) };
    BytesAppend(pBuf, a, 4);
}

static void BytesU64(SBytes *pBuf, uint64 lValue) {
    BytesU32(pBuf, static_cast<uint32>(lValue));
    BytesU32(pBuf, static_cast<uint32>(lValue >> 32));
}

static void BytesText(SBytes *pBuf, const char *pszText) {
    BytesAppend(pBuf, pszText, SDL_strlen(pszText));
}

static void ScratchPath(const char *pszName, char *pszOut, size_t lSize) {
    SDL_snprintf(pszOut, lSize, "%s/%s", s_szScratch, pszName);
}

static bool WriteScratch(const char *pszName, const void *pData, size_t lSize) {
    char szPath[1024];
    ScratchPath(pszName, szPath, sizeof(szPath));
    char szParent[1024];
    SDL_strlcpy(szParent, szPath, sizeof(szParent));
    char *pszSlash = SDL_strrchr(szParent, '/');
    if (pszSlash) {
        *pszSlash = 0;
        SDL_CreateDirectory(szParent);
    }
    return SDL_SaveFile(szPath, pData, lSize);
}

static bool WriteScratchText(const char *pszName, const char *pszText) {
    return WriteScratch(pszName, pszText, SDL_strlen(pszText));
}

// --- JSON ---

static SModJson *ParseText(const char *pszText) {
    return ModJsonParse(pszText, SDL_strlen(pszText));
}

static bool ParsesTo(const char *pszText, const char *pszExpected) {
    SModJson *pRoot = ParseText(pszText);
    const bool bOk = pRoot && pRoot->eType == MOD_JSON_STRING && SDL_strcmp(pRoot->pszValue, pszExpected) == 0;
    ModJsonFree(pRoot);
    return bOk;
}

static bool Parses(const char *pszText) {
    SModJson *pRoot = ParseText(pszText);
    ModJsonFree(pRoot);
    return pRoot != 0;
}

static void TestJson() {
    SModJson *pRoot = ParseText("{\"id\": \"a\", \"n\": -1.5e2, \"b\": true, \"z\": null, \"arr\": [1, 2, {\"k\": \"v\"}], \"id\": \"b\"}");
    CHECK(pRoot && pRoot->eType == MOD_JSON_OBJECT);
    CHECK(SDL_strcmp(ModJsonString(pRoot, "id", ""), "b") == 0);
    CHECK(ModJsonNumber(pRoot, "n", 0.0) == -150.0);
    CHECK(ModJsonBool(pRoot, "b", false));
    const SModJson *pArr = ModJsonGet(pRoot, "arr");
    CHECK(pArr && pArr->eType == MOD_JSON_ARRAY && pArr->lCount == 3);
    ModJsonFree(pRoot);
    CHECK(Parses("\xef\xbb\xbf{\"a\": 1}"));
    CHECK(!Parses("{\"a\": 1,}"));
    CHECK(!Parses("[1, 2"));
    CHECK(!Parses("{} x"));

    // Depth.
    char szDeep[512];
    for (int32 i = 0; i < 200; i++)
        szDeep[i] = '[';
    for (int32 i = 0; i < 200; i++)
        szDeep[200 + i] = ']';
    szDeep[400] = 0;
    CHECK(!Parses(szDeep));
    SDL_memset(szDeep, 0, sizeof(szDeep));
    for (int32 i = 0; i < 32; i++)
        szDeep[i] = '[';
    for (int32 i = 0; i < 32; i++)
        szDeep[32 + i] = ']';
    CHECK(Parses(szDeep));

    // Surrogates and escapes.
    CHECK(ParsesTo("\"\\ud83d\\ude00\"", "\xf0\x9f\x98\x80"));
    CHECK(ParsesTo("\"\\ud83d\"", "\xef\xbf\xbd"));
    CHECK(ParsesTo("\"\\ude00x\"", "\xef\xbf\xbdx"));
    CHECK(ParsesTo("\"\\ud83d\\u0041\"", "\xef\xbf\xbd"
                                         "A"));
    CHECK(ParsesTo("\"\\u00e9\\n\\t\"", "\xc3\xa9\n\t"));
    CHECK(ParsesTo("\"\\u0001\"", "\x01"));
    CHECK(!Parses("\"\\u0000\""));
    CHECK(!Parses("\"a\x01"
                  "b\""));
    CHECK(!Parses("\"a\tb\""));
    CHECK(!Parses("\"a\nb\""));
    CHECK(!Parses("\"\\u12\""));
    CHECK(!Parses("\"\\x\""));

    // Member and node limits.
    SBytes Doc;
    SDL_zero(Doc);
    BytesText(&Doc, "{");
    for (int32 i = 0; i < MOD_JSON_MAX_MEMBERS; i++) {
        char szMember[32];
        SDL_snprintf(szMember, sizeof(szMember), "%s\"k%d\":%d", i ? "," : "", static_cast<int>(i), static_cast<int>(i));
        BytesText(&Doc, szMember);
    }
    BytesText(&Doc, "}");
    pRoot = ModJsonParse(reinterpret_cast<const char *>(Doc.pData), Doc.lSize);
    CHECK(pRoot && pRoot->lCount == MOD_JSON_MAX_MEMBERS);
    ModJsonFree(pRoot);
    Doc.lSize--;
    BytesText(&Doc, ",\"extra\":1}");
    CHECK(!ModJsonParse(reinterpret_cast<const char *>(Doc.pData), Doc.lSize));
    BytesFree(&Doc);
    BytesText(&Doc, "[");
    for (int32 i = 0; i < MOD_JSON_MAX_NODES + 10; i++)
        BytesText(&Doc, i ? ",0" : "0");
    BytesText(&Doc, "]");
    CHECK(!ModJsonParse(reinterpret_cast<const char *>(Doc.pData), Doc.lSize));
    BytesFree(&Doc);

    // Round trip of escapes through the serializer.
    SModJson *pObj = ModJsonNewObject();
    ModJsonObjectSet(pObj, "t", ModJsonNewString("q\"\\\x01\n"));
    char *pszJson = ModJsonSerialize(pObj, false);
    ModJsonFree(pObj);
    CHECK(pszJson && SDL_strcmp(pszJson, "{\"t\":\"q\\\"\\\\\\u0001\\n\"}") == 0);
    pRoot = pszJson ? ParseText(pszJson) : 0;
    CHECK(pRoot && SDL_strcmp(ModJsonString(pRoot, "t", ""), "q\"\\\x01\n") == 0);
    ModJsonFree(pRoot);
    SDL_free(pszJson);
}

// --- Zip ---

struct SZipSpec {
    const char *pszName;
    const char *pszData;
    bool bDeflate;
    // Overrides of what the central directory declares (0 = the true value).
    uint32 lDeclaredUncompressed;
    uint32 lDeclaredCompressed;
    uint32 lDeclaredOffset;
    // Added to the local header's extra-field length (pushes the data out).
    uint16 lLocalExtraLie;
};

static void Deflate(const char *pszData, SBytes *pOut) {
    z_stream Zs;
    SDL_zero(Zs);
    SDL_assert_always(deflateInit2(&Zs, Z_BEST_COMPRESSION, Z_DEFLATED, -MAX_WBITS, 8, Z_DEFAULT_STRATEGY) == Z_OK);
    const uLong lBound = deflateBound(&Zs, static_cast<uLong>(SDL_strlen(pszData)));
    uint8 *pTmp = static_cast<uint8 *>(SDL_malloc(lBound));
    Zs.next_in = reinterpret_cast<Bytef *>(const_cast<char *>(pszData));
    Zs.avail_in = static_cast<uInt>(SDL_strlen(pszData));
    Zs.next_out = pTmp;
    Zs.avail_out = static_cast<uInt>(lBound);
    SDL_assert_always(deflate(&Zs, Z_FINISH) == Z_STREAM_END);
    BytesAppend(pOut, pTmp, Zs.total_out);
    deflateEnd(&Zs);
    SDL_free(pTmp);
}

static void BuildZip(const SZipSpec *pSpecs, int32 lCount, SBytes *pZip, bool bZip64 = false) {
    SDL_zero(*pZip);
    SBytes Cd;
    SDL_zero(Cd);
    for (int32 i = 0; i < lCount; i++) {
        const SZipSpec &S = pSpecs[i];
        SBytes Data;
        SDL_zero(Data);
        const uint32 lRawSize = static_cast<uint32>(SDL_strlen(S.pszData));
        if (S.bDeflate)
            Deflate(S.pszData, &Data);
        else
            BytesAppend(&Data, S.pszData, lRawSize);
        const uint32 lCrc = static_cast<uint32>(crc32(0, reinterpret_cast<const Bytef *>(S.pszData), lRawSize));
        const uint32 lOffset = static_cast<uint32>(pZip->lSize);
        const uint32 lNameLen = static_cast<uint32>(SDL_strlen(S.pszName));
        const uint32 lComp = S.lDeclaredCompressed ? S.lDeclaredCompressed : static_cast<uint32>(Data.lSize);
        const uint32 lUncomp = S.lDeclaredUncompressed ? S.lDeclaredUncompressed : lRawSize;
        BytesU32(pZip, 0x04034b50u);
        BytesU16(pZip, 20);
        BytesU16(pZip, 0);
        BytesU16(pZip, S.bDeflate ? 8 : 0);
        BytesU16(pZip, 0);
        BytesU16(pZip, 0);
        BytesU32(pZip, lCrc);
        BytesU32(pZip, lComp);
        BytesU32(pZip, lUncomp);
        BytesU16(pZip, lNameLen);
        BytesU16(pZip, S.lLocalExtraLie);
        BytesText(pZip, S.pszName);
        BytesAppend(pZip, Data.pData, Data.lSize);
        BytesU32(&Cd, 0x02014b50u);
        BytesU16(&Cd, 20);
        BytesU16(&Cd, 20);
        BytesU16(&Cd, 0);
        BytesU16(&Cd, S.bDeflate ? 8 : 0);
        BytesU16(&Cd, 0);
        BytesU16(&Cd, 0);
        BytesU32(&Cd, lCrc);
        BytesU32(&Cd, lComp);
        BytesU32(&Cd, lUncomp);
        BytesU16(&Cd, lNameLen);
        BytesU16(&Cd, 0);
        BytesU16(&Cd, 0);
        BytesU16(&Cd, 0);
        BytesU16(&Cd, 0);
        BytesU32(&Cd, 0);
        BytesU32(&Cd, S.lDeclaredOffset ? S.lDeclaredOffset : lOffset);
        BytesText(&Cd, S.pszName);
        BytesFree(&Data);
    }
    const uint32 lCdOffset = static_cast<uint32>(pZip->lSize);
    BytesAppend(pZip, Cd.pData, Cd.lSize);
    if (bZip64) {
        const uint64 lEndOffset = pZip->lSize;
        BytesU32(pZip, 0x06064b50u);
        BytesU64(pZip, 44);
        BytesU16(pZip, 45);
        BytesU16(pZip, 45);
        BytesU32(pZip, 0);
        BytesU32(pZip, 0);
        BytesU64(pZip, lCount);
        BytesU64(pZip, lCount);
        BytesU64(pZip, Cd.lSize);
        BytesU64(pZip, lCdOffset);
        BytesU32(pZip, 0x07064b50u);
        BytesU32(pZip, 0);
        BytesU64(pZip, lEndOffset);
        BytesU32(pZip, 1);
    }
    BytesU32(pZip, 0x06054b50u);
    BytesU16(pZip, 0);
    BytesU16(pZip, 0);
    BytesU16(pZip, bZip64 ? 0xffff : lCount);
    BytesU16(pZip, bZip64 ? 0xffff : lCount);
    BytesU32(pZip, bZip64 ? 0xffffffffu : static_cast<uint32>(Cd.lSize));
    BytesU32(pZip, bZip64 ? 0xffffffffu : lCdOffset);
    BytesU16(pZip, 0);
    BytesFree(&Cd);
}

static SModPackage *OpenZip(const char *pszName, const SZipSpec *pSpecs, int32 lCount) {
    SBytes Zip;
    BuildZip(pSpecs, lCount, &Zip);
    WriteScratch(pszName, Zip.pData, Zip.lSize);
    BytesFree(&Zip);
    char szPath[1024];
    ScratchPath(pszName, szPath, sizeof(szPath));
    return ModPackageOpen(szPath);
}

static void CountPcScene(void *pUserData, const char *pszName, bool bDirectory) {
    if (bDirectory && SDL_strcasecmp(pszName, "HideOut") == 0)
        ++*static_cast<int *>(pUserData);
}

static void TestPcZip() {
    const SZipSpec aGame[] = {
        { "Hitman Blood Money/Scenes/HitmanBloodMoney.zip", "front end", true, 0, 0, 0, 0 },
        { "Hitman Blood Money/Scenes/HideOut/First.zip", "stored scene", false, 0, 0, 0, 0 },
        { "Hitman Blood Money/Scenes/HideOut/Second.zip", "other scene", true, 0, 0, 0, 0 },
        { "Hitman Blood Money/PC_ENG.STR", "compressed audio", true, 0, 0, 0, 0 },
        { "Hitman Blood Money/Scenes/HideOut/../escape.txt", "unsafe path", false, 0, 0, 0, 0 }
    };
    SBytes Zip;
    BuildZip(aGame, SDL_arraysize(aGame), &Zip, true);
    CHECK(WriteScratch("pc-game.zip", Zip.pData, Zip.lSize));
    BytesFree(&Zip);
    char szSource[USER_FILE_MAX_PATH];
    ScratchPath("pc-game.zip", szSource, sizeof(szSource));
    CHECK(DiscOpen(szSource) && DiscIsPcInstall());
    int lDirectories = 0;
    CHECK(DiscListDirectory("ScEnEs", CountPcScene, &lDirectories) && lDirectories == 1);
    SDiscFile File;
    char aSector[DISC_SECTOR_SIZE];
    CHECK(DiscFind("cdrom0:\\SCENES\\HitmanBloodMoney.ZIP;1", &File) && DiscReadSectors(File.lSector, 1, aSector) && SDL_strcmp(aSector, "front end") == 0);
    CHECK(DiscFind("scenes/hideout/first.zip", &File) && DiscReadSectors(File.lSector, 1, aSector) && SDL_strcmp(aSector, "stored scene") == 0);
    CHECK(!DiscFind("scenes/escape.txt", &File));
    char szAudio[USER_FILE_MAX_PATH];
    if (PcInstallFind(DiscDirectory(), "pc_eng.str", szAudio, sizeof(szAudio))) {
        char *pszAudio = static_cast<char *>(SDL_LoadFile(szAudio, nullptr));
        CHECK(pszAudio && SDL_strcmp(pszAudio, "compressed audio") == 0);
        SDL_free(pszAudio);
    } else {
        CHECK(false);
    }
    DiscClose();
    PcZipClose();
}

static bool ReadsAs(const SModPackage *pPackage, const char *pszPath, const char *pszExpected) {
    size_t lSize = 0;
    char *pData = static_cast<char *>(ModPackageReadFile(pPackage, pszPath, &lSize));
    const bool bOk = pData && lSize == SDL_strlen(pszExpected) && SDL_memcmp(pData, pszExpected, lSize) == 0 && pData[lSize] == 0;
    SDL_free(pData);
    return bOk;
}

static bool Normalizes(const char *pszIn, const char *pszExpected) {
    char szOut[256];
    const bool bOk = ModPackageNormalizePath(pszIn, szOut, sizeof(szOut));
    if (!pszExpected)
        return !bOk;
    return bOk && SDL_strcmp(szOut, pszExpected) == 0;
}

static void TestZip() {
    CHECK(Normalizes("a/b.txt", "a/b.txt"));
    CHECK(Normalizes("/a\\b//c", "a/b/c"));
    CHECK(Normalizes("../a", 0));
    CHECK(Normalizes("a/../b", 0));
    CHECK(Normalizes("a/./b", 0));
    CHECK(Normalizes("a/.. /b", 0));
    CHECK(Normalizes("a/..\\./b", 0));
    CHECK(Normalizes("a/x./b", 0));
    CHECK(Normalizes("a/x /b", 0));
    CHECK(Normalizes("c:/windows", 0));
    CHECK(Normalizes("a/b:stream", 0));
    CHECK(Normalizes("", 0));
    CHECK(Normalizes("//", 0));

    const char *pszText = "Hello, mod system. Hello, mod system. Hello, mod system. Hello, mod system.";
    const SZipSpec aGood[] = {
        { "mod.json", "{\"id\":\"obmtest.zip\",\"name\":\"Zip\"}", false, 0, 0, 0, 0 },
        { "scripts/main.lua", pszText, true, 0, 0, 0, 0 },
        { "raw/stored.bin", "stored bytes", false, 0, 0, 0, 0 },
        { "../evil.txt", "evil", false, 0, 0, 0, 0 },
        { "assets/../../evil2.txt", "evil", false, 0, 0, 0, 0 },
        { "/abs.txt", "evil", false, 0, 0, 0, 0 },
        { "c:/drive.txt", "evil", false, 0, 0, 0, 0 },
        { "trail./x.txt", "evil", false, 0, 0, 0, 0 },
        { "assets/textures/a.png", "png", false, 0, 0, 0, 0 }
    };
    SModPackage *pZip = OpenZip("good.zip", aGood, SDL_arraysize(aGood));
    CHECK(pZip != 0);
    CHECK(ModPackageIsArchive(pZip));
    CHECK(ReadsAs(pZip, "scripts/main.lua", pszText));
    CHECK(ReadsAs(pZip, "SCRIPTS\\MAIN.LUA", pszText));
    CHECK(ReadsAs(pZip, "raw/stored.bin", "stored bytes"));
    size_t lSize = 0;
    CHECK(ModPackageFileSize(pZip, "raw/stored.bin", &lSize) && lSize == 12);
    CHECK(!ModPackageHasFile(pZip, "../evil.txt"));
    CHECK(!ModPackageReadFile(pZip, "../evil.txt", &lSize));
    CHECK(!ModPackageHasFile(pZip, "evil.txt"));
    CHECK(!ModPackageHasFile(pZip, "evil2.txt"));
    CHECK(!ModPackageHasFile(pZip, "abs.txt"));
    CHECK(!ModPackageHasFile(pZip, "drive.txt"));
    CHECK(!ModPackageHasFile(pZip, "trail/x.txt"));
    CHECK(ModPackageHasPrefix(pZip, "assets/textures/"));
    CHECK(!ModPackageHasPrefix(pZip, "assets/sounds/"));
    CHECK(!ModPackageHasPrefix(pZip, "assets/tex"));
    ModPackageClose(pZip);

    // A single wrapper folder.
    const SZipSpec aWrapped[] = {
        { "mymod/mod.json", "{}", false, 0, 0, 0, 0 },
        { "mymod/raw/x.bin", "x", false, 0, 0, 0, 0 }
    };
    pZip = OpenZip("wrapped.zip", aWrapped, SDL_arraysize(aWrapped));
    CHECK(pZip && ReadsAs(pZip, "raw/x.bin", "x") && ModPackageHasFile(pZip, "mod.json"));
    ModPackageClose(pZip);

    // Hostile sizes: each entry is dropped from the index or fails to read.
    const SZipSpec aHostile[] = {
        { "zip64.bin", "abc", false, 0xffffffffu, 0, 0, 0 },
        { "zip64c.bin", "abc", true, 0, 0xffffffffu, 0, 0 },
        { "huge.bin", "abc", true, static_cast<uint32>(MOD_PACKAGE_MAX_FILE_SIZE) + 1, 0, 0, 0 },
        { "ratio.bin", "abc", true, 0x00100000u, 0, 0, 0 },
        { "stored_mismatch.bin", "abc", false, 100, 0, 0, 0 },
        { "short.bin", "abcabcabcabcabcabcabc", true, 40, 0, 0, 0 },
        { "long.bin", "abcabcabcabcabcabcabc", true, 10, 0, 0, 0 },
        { "past_end.bin", "abc", false, 0, 0, 0x7fffff00u, 0 },
        { "bad_local.bin", "abc", false, 0, 0, 0, 0xfff0 },
        { "ok.bin", "fine", false, 0, 0, 0, 0 }
    };
    pZip = OpenZip("hostile.zip", aHostile, SDL_arraysize(aHostile));
    CHECK(pZip != 0);
    CHECK(!ModPackageHasFile(pZip, "zip64.bin"));
    CHECK(!ModPackageReadFile(pZip, "zip64.bin", &lSize));
    CHECK(!ModPackageHasFile(pZip, "zip64c.bin"));
    CHECK(!ModPackageHasFile(pZip, "huge.bin"));
    CHECK(!ModPackageHasFile(pZip, "ratio.bin"));
    CHECK(!ModPackageHasFile(pZip, "stored_mismatch.bin"));
    CHECK(!ModPackageReadFile(pZip, "short.bin", &lSize));
    CHECK(!ModPackageReadFile(pZip, "long.bin", &lSize));
    CHECK(!ModPackageHasFile(pZip, "past_end.bin"));
    CHECK(!ModPackageReadFile(pZip, "bad_local.bin", &lSize));
    CHECK(ReadsAs(pZip, "ok.bin", "fine"));
    ModPackageClose(pZip);

    // Truncated archives do not open.
    SBytes Zip;
    BuildZip(aGood, SDL_arraysize(aGood), &Zip);
    WriteScratch("truncated.zip", Zip.pData, Zip.lSize / 2);
    char szPath[1024];
    ScratchPath("truncated.zip", szPath, sizeof(szPath));
    CHECK(ModPackageOpen(szPath) == 0);
    WriteScratch("tiny.zip", Zip.pData, 10);
    ScratchPath("tiny.zip", szPath, sizeof(szPath));
    CHECK(ModPackageOpen(szPath) == 0);
    BytesFree(&Zip);

    // Unpacked folders refuse traversal too.
    WriteScratchText("folder_pkg/raw/a.txt", "folder");
    WriteScratchText("outside.txt", "outside");
    ScratchPath("folder_pkg", szPath, sizeof(szPath));
    SModPackage *pDir = ModPackageOpen(szPath);
    CHECK(pDir && !ModPackageIsArchive(pDir));
    CHECK(ReadsAs(pDir, "raw/a.txt", "folder"));
    CHECK(!ModPackageReadFile(pDir, "../outside.txt", &lSize));
    CHECK(!ModPackageHasFile(pDir, "raw/../../outside.txt"));
    CHECK(ModPackageHasPrefix(pDir, "raw/"));
    CHECK(!ModPackageHasPrefix(pDir, "assets/textures/"));
    ModPackageClose(pDir);
}

// --- GLB ---

static const float s_aTriangle[9] = { 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f };

static void BuildGlb(const char *pszJson, const void *pBin, size_t lBinSize, SBytes *pOut) {
    SDL_zero(*pOut);
    const size_t lJsonLen = SDL_strlen(pszJson);
    const size_t lJsonPadded = (lJsonLen + 3) & ~static_cast<size_t>(3);
    const size_t lBinPadded = (lBinSize + 3) & ~static_cast<size_t>(3);
    BytesU32(pOut, 0x46546c67u);
    BytesU32(pOut, 2);
    BytesU32(pOut, static_cast<uint32>(12 + 8 + lJsonPadded + 8 + lBinPadded));
    BytesU32(pOut, static_cast<uint32>(lJsonPadded));
    BytesU32(pOut, 0x4e4f534au);
    BytesText(pOut, pszJson);
    for (size_t i = lJsonLen; i < lJsonPadded; i++)
        BytesText(pOut, " ");
    BytesU32(pOut, static_cast<uint32>(lBinPadded));
    BytesU32(pOut, 0x004e4942u);
    BytesAppend(pOut, pBin, lBinSize);
    const uint8 aZero[4] = { 0, 0, 0, 0 };
    BytesAppend(pOut, aZero, lBinPadded - lBinSize);
}

// The triangle with the given bufferView 0 / accessor 0 extras and indices.
static bool TriangleParses(const char *pszView0Extra, const char *pszAccessor0Extra, const uint16 *pIndices,
    SPrimDecodeMesh *pMesh = 0, int32 lCount = 3) {
    uint8 aBin[44];
    SDL_memcpy(aBin, s_aTriangle, 36);
    SDL_memcpy(aBin + 36, pIndices, 6);
    aBin[42] = 0;
    aBin[43] = 0;
    char szJson[2048];
    SDL_snprintf(szJson, sizeof(szJson),
        "{\"asset\":{\"version\":\"2.0\"},\"buffers\":[{\"byteLength\":44}],"
        "\"bufferViews\":[{\"buffer\":0,\"byteOffset\":0,\"byteLength\":36%s},{\"buffer\":0,\"byteOffset\":36,\"byteLength\":6}],"
        "\"accessors\":[{\"bufferView\":0,\"componentType\":5126,\"count\":%d,\"type\":\"VEC3\"%s},"
        "{\"bufferView\":1,\"componentType\":5123,\"count\":3,\"type\":\"SCALAR\"}],"
        "\"meshes\":[{\"primitives\":[{\"attributes\":{\"POSITION\":0},\"indices\":1}]}]}",
        pszView0Extra, static_cast<int>(lCount), pszAccessor0Extra);
    SBytes Glb;
    BuildGlb(szJson, aBin, sizeof(aBin), &Glb);
    SPrimDecodeMesh Mesh;
    const bool bOk = ModGlbParseMesh(Glb.pData, Glb.lSize, 0, &Mesh, 0, 0);
    BytesFree(&Glb);
    if (pMesh)
        *pMesh = Mesh;
    else
        ModGlbFreeMesh(&Mesh);
    return bOk;
}

static void TestGlb() {
    const uint16 aGood[3] = { 0, 1, 2 };
    const uint16 aBad[3] = { 0, 1, 3 };
    SPrimDecodeMesh Mesh;
    CHECK(TriangleParses("", "", aGood, &Mesh));
    CHECK(Mesh.Used.lNrVertices == 3 && Mesh.Used.lNrIndices == 3 && Mesh.Used.lNrSubMeshes == 1);
    CHECK(Mesh.pVertices && Mesh.pVertices[1].vPosition[0] == 1.0f && Mesh.pVertices[2].vPosition[1] == 1.0f);
    CHECK(Mesh.pIndices && Mesh.pIndices[2] == 2);
    ModGlbFreeMesh(&Mesh);
    CHECK(TriangleParses(",\"byteStride\":12", "", aGood));

    // Hostile variants.
    CHECK(!TriangleParses("", "", aBad));
    CHECK(!TriangleParses(",\"byteStride\":4", "", aGood));
    CHECK(!TriangleParses(",\"byteStride\":256", "", aGood));
    CHECK(!TriangleParses("", "", aGood, 0, 4));
    CHECK(!TriangleParses("", ",\"byteOffset\":4", aGood));
    CHECK(!TriangleParses("", ",\"byteOffset\":-4", aGood));
    CHECK(!TriangleParses("", ",\"byteOffset\":4294967296", aGood));
    CHECK(!TriangleParses("", ",\"byteOffset\":0.5", aGood));
    CHECK(!TriangleParses("", "", aGood, 0, -1));
    CHECK(!TriangleParses("", ",\"sparse\":{}", aGood));
    CHECK(!TriangleParses(",\"byteOffset\":1000", "", aGood));
    CHECK(!TriangleParses(",\"buffer\":1", "", aGood));

    // A count that would wrap a 32-bit size.
    {
        char szJson[1024];
        SDL_snprintf(szJson, sizeof(szJson),
            "{\"bufferViews\":[{\"buffer\":0,\"byteLength\":36}],"
            "\"accessors\":[{\"bufferView\":0,\"componentType\":5126,\"count\":4294967295,\"type\":\"VEC3\"}],"
            "\"meshes\":[{\"primitives\":[{\"attributes\":{\"POSITION\":0}}]}]}");
        SBytes Glb;
        BuildGlb(szJson, s_aTriangle, sizeof(s_aTriangle), &Glb);
        CHECK(!ModGlbParseMesh(Glb.pData, Glb.lSize, 0, &Mesh, 0, 0));
        BytesFree(&Glb);
    }
    // Primitives whose vertex totals pass MOD_GLB_MAX_VERTICES (a uint32 sum
    // of their counts used to wrap).
    {
        const uint32 lVerts = 40000;
        const size_t lBinSize = static_cast<size_t>(lVerts) * 12;
        float *pPositions = static_cast<float *>(SDL_calloc(lVerts, 12));
        char szJson[1024];
        SDL_snprintf(szJson, sizeof(szJson),
            "{\"bufferViews\":[{\"buffer\":0,\"byteLength\":%u}],"
            "\"accessors\":[{\"bufferView\":0,\"componentType\":5126,\"count\":%u,\"type\":\"VEC3\"}],"
            "\"meshes\":[{\"primitives\":[{\"attributes\":{\"POSITION\":0}},{\"attributes\":{\"POSITION\":0}}]}]}",
            static_cast<unsigned>(lBinSize), static_cast<unsigned>(lVerts));
        SBytes Glb;
        BuildGlb(szJson, pPositions, lBinSize, &Glb);
        CHECK(!ModGlbParseMesh(Glb.pData, Glb.lSize, 0, &Mesh, 0, 0));
        BytesFree(&Glb);
        // One primitive alone fits.
        SDL_snprintf(szJson, sizeof(szJson),
            "{\"bufferViews\":[{\"buffer\":0,\"byteLength\":%u}],"
            "\"accessors\":[{\"bufferView\":0,\"componentType\":5126,\"count\":%u,\"type\":\"VEC3\"}],"
            "\"meshes\":[{\"primitives\":[{\"attributes\":{\"POSITION\":0}}]}]}",
            static_cast<unsigned>(lBinSize), static_cast<unsigned>(lVerts));
        BuildGlb(szJson, pPositions, lBinSize, &Glb);
        CHECK(ModGlbParseMesh(Glb.pData, Glb.lSize, 0, &Mesh, 0, 0) && Mesh.Used.lNrIndices == lVerts);
        ModGlbFreeMesh(&Mesh);
        BytesFree(&Glb);
        SDL_free(pPositions);
    }
    // A chunk length past the file, and a bad header.
    {
        SBytes Glb;
        BuildGlb("{}", s_aTriangle, sizeof(s_aTriangle), &Glb);
        Glb.pData[12] = 0xff;
        Glb.pData[13] = 0xff;
        Glb.pData[14] = 0xff;
        Glb.pData[15] = 0x7f;
        const uint8 *pJson = 0;
        const uint8 *pBin = 0;
        uint32 lJson = 0;
        uint32 lBin = 0;
        CHECK(!ModGlbSplitChunks(Glb.pData, Glb.lSize, &pJson, &lJson, &pBin, &lBin));
        CHECK(!ModGlbSplitChunks(Glb.pData, 8, &pJson, &lJson, &pBin, &lBin));
        BytesFree(&Glb);
    }
    // Embedded images and the PNG size limit.
    {
        uint8 aPng[32];
        SDL_zeroa(aPng);
        const uint8 aHeader[16] = { 0x89, 'P', 'N', 'G', '\r', '\n', 0x1a, '\n', 0, 0, 0, 13, 'I', 'H', 'D', 'R' };
        SDL_memcpy(aPng, aHeader, sizeof(aHeader));
        aPng[18] = 0x10; // width 4096
        aPng[22] = 0x10; // height 4096
        uint32 lW = 0;
        uint32 lH = 0;
        CHECK(ModGlbPngSizeAllowed(aPng, sizeof(aPng), &lW, &lH) && lW == 4096 && lH == 4096);
        aPng[19] = 1; // width 4097
        CHECK(!ModGlbPngSizeAllowed(aPng, sizeof(aPng), &lW, &lH));
        aPng[16] = 0x7f; // width ~2^31
        CHECK(!ModGlbPngSizeAllowed(aPng, sizeof(aPng), &lW, &lH));
        aPng[16] = 0;
        aPng[18] = 0;
        aPng[19] = 0; // width 0
        CHECK(!ModGlbPngSizeAllowed(aPng, sizeof(aPng), &lW, &lH));
        CHECK(!ModGlbPngSizeAllowed(aPng, 20, &lW, &lH));

        SBytes Glb;
        BuildGlb("{\"bufferViews\":[{\"buffer\":0,\"byteLength\":32}],\"images\":[{\"bufferView\":0,\"mimeType\":\"image/png\"}]}", aPng,
            sizeof(aPng), &Glb);
        const uint8 *pImage = 0;
        size_t lImage = 0;
        CHECK(ModGlbFindEmbeddedImage(Glb.pData, Glb.lSize, &pImage, &lImage) && lImage == 32 && pImage && SDL_memcmp(pImage, aHeader, 8) == 0);
        BytesFree(&Glb);
        BuildGlb("{\"bufferViews\":[{\"buffer\":0,\"byteLength\":64}],\"images\":[{\"bufferView\":0}]}", aPng, sizeof(aPng), &Glb);
        CHECK(!ModGlbFindEmbeddedImage(Glb.pData, Glb.lSize, &pImage, &lImage));
        BytesFree(&Glb);
    }
}

// --- Mod ids and the manager ---

static void TestIds() {
    CHECK(ModIdIsValid("openblood.speedrun_hud"));
    CHECK(ModIdIsValid("a"));
    CHECK(ModIdIsValid("9lives-mod_2.0"));
    CHECK(ModIdIsValid("abcdefghijklmnopqrstuvwxyz0123456789abcdefghijklmnopqrstuvwxyz0"));
    CHECK(!ModIdIsValid("abcdefghijklmnopqrstuvwxyz0123456789abcdefghijklmnopqrstuvwxyz01"));
    CHECK(!ModIdIsValid(""));
    CHECK(!ModIdIsValid(0));
    CHECK(!ModIdIsValid(".."));
    CHECK(!ModIdIsValid("a..b"));
    CHECK(!ModIdIsValid(".hidden"));
    CHECK(!ModIdIsValid("_x"));
    CHECK(!ModIdIsValid("-x"));
    CHECK(!ModIdIsValid("Upper"));
    CHECK(!ModIdIsValid("a/b"));
    CHECK(!ModIdIsValid("a\\b"));
    CHECK(!ModIdIsValid("a b"));
    CHECK(!ModIdIsValid("a:b"));
    CHECK(!ModIdIsValid("caf\xc3\xa9"));
}

static const SModInfo *FindTestMod(const char *pszId, bool bErrorEntry) {
    for (int32 i = 0; i < ModManagerCount(); i++) {
        const SModInfo *pMod = ModManagerGet(i);
        if (pMod && pMod->bError == bErrorEntry && SDL_strcmp(pMod->szId, pszId) == 0)
            return pMod;
    }
    return 0;
}

static int32 ActivePosition(const char *pszId) {
    for (int32 i = 0; i < ModManagerActiveOrderCount(); i++) {
        if (SDL_strcmp(ModManagerActiveOrderGet(i)->szId, pszId) == 0)
            return i;
    }
    return -1;
}

// SDL_getenv reads SDL's copy of the environment, so tests change that one.
static void SetEnv(const char *pszName, const char *pszValue) {
    SDL_SetEnvironmentVariable(SDL_GetEnvironment(), pszName, pszValue, true);
}

static void UnsetEnv(const char *pszName) {
    SDL_UnsetEnvironmentVariable(SDL_GetEnvironment(), pszName);
}

static void WriteManifest(const char *pszFolder, const char *pszJson) {
    char szName[256];
    SDL_snprintf(szName, sizeof(szName), "mods/%s/mod.json", pszFolder);
    WriteScratchText(szName, pszJson);
}

static void TestManager() {
    // Folder names sort the child before its dependency, so the activation
    // order has to differ from the list order.
    WriteManifest("a_child", "{\"id\":\"obmtest.child\",\"name\":\"Child\",\"dependencies\":[\"obmtest.base\"],"
                             "\"category\":\"camera\",\"schema_version\":1}");
    WriteManifest("b_base", "{\"id\":\"obmtest.base\",\"name\":\"Base\",\"category\":\"multiplayer\","
                            "\"settings\":[{\"key\":\"peer\",\"type\":\"string\",\"default\":\"127.0.0.1\",\"max_length\":5}]}");
    WriteScratchText("mods/b_base/assets/textures/1.png", "png");
    WriteScratchText("mods/b_base/raw/stream.bin", "0123456789");
    WriteManifest("c_dup", "{\"id\":\"obmtest.base\",\"name\":\"Duplicate\"}");
    WriteManifest("d_orphan", "{\"id\":\"obmtest.orphan\",\"name\":\"Orphan\",\"dependencies\":[\"obmtest.missing\"]}");
    WriteManifest("e_cyc1", "{\"id\":\"obmtest.cyc1\",\"name\":\"Cycle 1\",\"dependencies\":[\"obmtest.cyc2\"]}");
    WriteManifest("f_cyc2", "{\"id\":\"obmtest.cyc2\",\"name\":\"Cycle 2\",\"dependencies\":[\"obmtest.cyc1\"]}");
    WriteManifest("g_conflict", "{\"id\":\"obmtest.conflict\",\"name\":\"Conflict\",\"conflicts\":[\"obmtest.base\"]}");
    WriteManifest("h_badid", "{\"id\":\"../escape\",\"name\":\"Bad id\"}");
    WriteManifest("i_future", "{\"id\":\"obmtest.future\",\"name\":\"Future\",\"schema_version\":7,\"category\":\"weird\"}");
    WriteManifest("j_mode", "{\"id\":\"obmtest.mode\",\"name\":\"Mode\",\"gamemode\":{\"id\":\"obmtest_mode\",\"separate_save\":true}}");
    WriteManifest("k_dependent_of_disabled", "{\"id\":\"obmtest.needs_off\",\"name\":\"Needs off\",\"dependencies\":[\"obmtest.off\"]}");
    WriteManifest("l_menu", "{\"id\":\"obmtest.menu\",\"name\":\"Menu\",\"gamemode\":{\"main_menu\":true},"
                            "\"entry\":{\"launcher\":\"menu.lua\",\"library\":\"obmtest.base\"}}");
    WriteManifest("l_off", "{\"id\":\"obmtest.off\",\"name\":\"Off\"}");

    char szMods[1024];
    ScratchPath("mods", szMods, sizeof(szMods));
    SetEnv("OPENBLOOD_MODS_DIR", szMods);
    SetEnv("OPENBLOOD_ENABLE_MOD",
        "obmtest.child,obmtest.base,obmtest.orphan,obmtest.cyc1,obmtest.cyc2,obmtest.conflict,obmtest.future,obmtest.needs_off,obmtest.menu");
    SetEnv("OPENBLOOD_GAMEMODE", "obmtest_mode");
    UnsetEnv("OPENBLOOD_NO_MODS");
    ModManagerInit(false);

    const SModInfo *pChild = FindTestMod("obmtest.child", false);
    const SModInfo *pBase = FindTestMod("obmtest.base", false);
    CHECK(pChild && pBase);
    CHECK(ModManagerIsModActive(pChild) && ModManagerIsModActive(pBase));
    CHECK(ActivePosition("obmtest.base") >= 0 && ActivePosition("obmtest.base") < ActivePosition("obmtest.child"));
    CHECK(pChild && pChild->eCategory == MOD_CATEGORY_CAMERA && !pChild->szWarning[0]);
    CHECK(pBase && pBase->eCategory == MOD_CATEGORY_MULTIPLAYER);
    CHECK(pBase && pBase->lSettingCount == 1 && pBase->aSettings[0].eType == MOD_SETTING_STRING && SDL_strcmp(pBase->aSettings[0].szValueStr, "127.0") == 0);

    const SModInfo *pDup = FindTestMod("obmtest.base", true);
    CHECK(pDup && !ModManagerIsModActive(pDup) && pDup->szWarning[0] && !pDup->pPackage);
    const SModInfo *pOrphan = FindTestMod("obmtest.orphan", false);
    CHECK(pOrphan && !ModManagerIsModActive(pOrphan) && SDL_strstr(pOrphan->szWarning, "obmtest.missing"));
    const SModInfo *pCyc1 = FindTestMod("obmtest.cyc1", false);
    const SModInfo *pCyc2 = FindTestMod("obmtest.cyc2", false);
    CHECK(pCyc1 && pCyc2 && !ModManagerIsModActive(pCyc1) && !ModManagerIsModActive(pCyc2));
    CHECK(pCyc1 && SDL_strstr(pCyc1->szWarning, "circular"));
    const SModInfo *pConflict = FindTestMod("obmtest.conflict", false);
    CHECK(pConflict && !ModManagerIsModActive(pConflict) && SDL_strstr(pConflict->szWarning, "Base"));
    const SModInfo *pNeedsOff = FindTestMod("obmtest.needs_off", false);
    CHECK(pNeedsOff && !ModManagerIsModActive(pNeedsOff) && SDL_strstr(pNeedsOff->szWarning, "disabled"));
    const SModInfo *pFuture = FindTestMod("obmtest.future", false);
    CHECK(pFuture && ModManagerIsModActive(pFuture) && pFuture->lSchemaVersion == 7 && SDL_strstr(pFuture->szWarning, "newer") && SDL_strstr(pFuture->szWarning, "weird") && pFuture->eCategory == MOD_CATEGORY_GAMEPLAY);
    const SModInfo *pBadId = FindTestMod("../escape", true);
    CHECK(pBadId && !ModManagerIsModActive(pBadId) && SDL_strstr(pBadId->szWarning, "Invalid id"));

    const SModInfo *pMode = FindTestMod("obmtest.mode", false);
    CHECK(pMode && ModManagerIsModActive(pMode) && pMode->bSeparateSave);
    CHECK(SDL_strcmp(ModManagerSaveFolder(), "mod_saves/obmtest_mode/") == 0);

    const SModInfo *pMenu = FindTestMod("obmtest.menu", false);
    CHECK(pMenu && !ModManagerIsModActive(pMenu));
    CHECK(pMenu && SDL_strcmp(pMenu->szLauncherEntry, "menu.lua") == 0 && SDL_strcmp(pMenu->szLuaLibrary, "obmtest.base") == 0);
    int32 lMenus = 0;
    for (int32 i = 0; i < ModManagerCount(); i++)
        lMenus += ModManagerLauncherMode(i) == pMenu;
    CHECK(lMenus == 1);
    ModManagerSetLaunchGamemode("obmtest.menu");
    CHECK(ModManagerIsModActive(pMenu) && !ModManagerIsModActive(pMode));
    ModManagerSetLaunchGamemode("");
    CHECK(!ModManagerIsModActive(pMenu) && ModManagerIsModActive(pMode));

    CHECK(ModVfsHasPrefix("assets/textures/"));
    CHECK(!ModVfsHasPrefix("assets/obmtest_nothing/"));
    char szRange[16];
    SDL_zeroa(szRange);
    CHECK(ModVfsReadRange("raw/stream.bin", 3, szRange, 4) == 4 && SDL_memcmp(szRange, "3456", 4) == 0);
    CHECK(ModVfsReadRange("raw/stream.bin", 8, szRange, 10) == 2 && SDL_memcmp(szRange, "89", 2) == 0);
    CHECK(ModVfsReadRange("raw/stream.bin", 20, szRange, 4) == 0);
    CHECK(ModVfsReadRange("raw/obmtest_none.bin", 0, szRange, 4) == -1);
    CHECK(ModVfsReadRange("raw/../raw/stream.bin", 0, szRange, 4) == -1);
    ModManagerShutdown();

    // Safe mode lists and opens nothing.
    SetEnv("OPENBLOOD_NO_MODS", "1");
    ModManagerInit(false);
    CHECK(ModManagerSafeMode() && ModManagerCount() == 0 && ModManagerActiveCount() == 0);
    CHECK(ModManagerSaveFolder()[0] == 0);
    ModManagerShutdown();
    UnsetEnv("OPENBLOOD_NO_MODS");
    UnsetEnv("OPENBLOOD_MODS_DIR");
    UnsetEnv("OPENBLOOD_ENABLE_MOD");
    UnsetEnv("OPENBLOOD_GAMEMODE");
}

static int32 ModIndex(const char *pszId) {
    for (int32 i = 0; i < ModManagerCount(); i++) {
        if (SDL_strcmp(ModManagerGet(i)->szId, pszId) == 0)
            return i;
    }
    return -1;
}

static int32 SettingIndex(int32 lMod, const char *pszKey) {
    for (int32 s = 0; s < ModManagerSettingCount(lMod); s++) {
        if (SDL_strcmp(ModManagerSettingGet(lMod, s)->szKey, pszKey) == 0)
            return s;
    }
    return -1;
}

static void TestBuiltins() {
    WriteScratchText("builtin/a_feature/mod.json",
        "{\"id\":\"obmtest.feature\",\"name\":\"Feature\",\"toggle\":\"enabled\","
        "\"settings\":[{\"key\":\"enabled\",\"type\":\"bool\",\"default\":true,\"tab\":\"gameplay\","
        "\"group\":\"PC VERSION\"},"
        "{\"key\":\"detail\",\"type\":\"bool\",\"default\":false,\"tab\":\"Controls\",\"requires\":\"enabled\"},"
        "{\"key\":\"stray\",\"type\":\"bool\",\"tab\":\"nowhere\"}],"
        "\"bindings\":[{\"id\":\"toggle\",\"label\":\"Toggle\",\"key\":\"F8\",\"pad\":\"touchpad\"},"
        "{\"id\":\"Bad Id\",\"key\":\"F9\"}]}");
    // Toggled by either of two settings, both off by default.
    WriteScratchText("builtin/b_pair/mod.json",
        "{\"id\":\"obmtest.pair\",\"name\":\"Pair\",\"toggle\":[\"one\",\"two\"],"
        "\"settings\":[{\"key\":\"one\",\"type\":\"bool\"},{\"key\":\"two\",\"type\":\"bool\",\"choices\":[\"Classic\",\"Modern\"]},"
        "{\"key\":\"extra\",\"type\":\"bool\",\"choices\":[\"A\",\"B\",\"C\"]}]}");
    // Built-in gamemode mod: available in the gamemode selector, active only when chosen.
    WriteScratchText("builtin/c_mode/mod.json",
        "{\"id\":\"obmtest.bmode\",\"name\":\"Builtin Mode\",\"category\":\"gamemode\","
        "\"gamemode\":{\"id\":\"bmode\",\"title\":\"BUILTIN MODE\",\"separate_save\":true},"
        "\"settings\":[{\"key\":\"preset\",\"type\":\"choice\",\"choices\":[\"A\",\"B\"],\"default\":\"A\"},"
        "{\"key\":\"only_b\",\"type\":\"int\",\"default\":2,\"requires\":\"preset=B\"}]}");
    // Choice-toggled built-in mod (index 0 = off, index > 0 = active).
    WriteScratchText("builtin/d_hud/mod.json",
        "{\"id\":\"obmtest.hud\",\"name\":\"HUD Style\",\"toggle\":\"style\","
        "\"settings\":[{\"key\":\"style\",\"type\":\"choice\",\"choices\":[\"Original\",\"Reprisal\",\"World of Assassination\"],\"default\":\"Original\",\"tab\":\"gameplay\"},"
        "{\"key\":\"woa_opt\",\"type\":\"bool\",\"default\":true,\"tab\":\"gameplay\",\"requires\":\"style=World of Assassination\"},"
        "{\"key\":\"pc_defaults\",\"type\":\"action\",\"tab\":\"gameplay\","
        "\"preset\":{\"obmtest.hud\":{\"style\":\"Original\"},\"obmtest.pair\":{\"one\":false}}},"
        "{\"key\":\"reprisal_defaults\",\"type\":\"action\",\"hidden\":true,"
        "\"preset\":{\"obmtest.hud\":{\"style\":\"Reprisal\"},\"obmtest.pair\":{\"one\":true,\"extra\":true},"
        "\"obmtest.bmode\":{\"preset\":\"B\",\"only_b\":5},\"obmtest.user\":{\"x\":true}}}]}");
    WriteManifest("a_user", "{\"id\":\"obmtest.user\",\"name\":\"User\","
                            "\"bindings\":[{\"id\":\"fire\",\"key\":\"F8\",\"key2\":\"G\"}]}");
    // Mods shipped with the port for the MODS page: one of its own, and a copy
    // of one the player installed, which the installed one replaces.
    WriteScratchText("bundled/m_stats/mod.json",
        "{\"id\":\"obmtest.bundled\",\"name\":\"Bundled\",\"settings\":[{\"key\":\"x\",\"type\":\"bool\",\"tab\":\"gameplay\"}]}");
    WriteScratchText("bundled/n_user/mod.json", "{\"id\":\"obmtest.user\",\"name\":\"Bundled copy\"}");
    // Start with a fresh obm.config.json holding mod settings and bindings.
    char szConfig[1024];
    ScratchPath("user/obm.config.json", szConfig, sizeof(szConfig));
    SDL_RemovePath(szConfig);
    WriteScratchText("user/obm.config.json",
        "{\"schema_version\":1,\"mods\":{\"active_gamemode\":\"\",\"order\":[],\"enabled\":[],"
        "\"configs\":{\"obmtest.feature\":{\"enabled\":false,\"_bindings\":{\"toggle\":{\"key\":\"K\",\"key2\":\"none\",\"pad\":\"touchpad\"}}}}}}");

    char szBuiltin[1024], szMods[1024], szBundled[1024];
    ScratchPath("builtin", szBuiltin, sizeof(szBuiltin));
    ScratchPath("mods", szMods, sizeof(szMods));
    ScratchPath("bundled", szBundled, sizeof(szBundled));
    SetEnv("OPENBLOOD_BUILTIN_MODS_DIR", szBuiltin);
    SetEnv("OPENBLOOD_BUNDLED_MODS_DIR", szBundled);
    SetEnv("OPENBLOOD_MODS_DIR", szMods);
    SetEnv("OPENBLOOD_ENABLE_MOD", "obmtest.user");
    CHECK(SettingsLoad());
    ModManagerInit(false);

    const int32 lFeature = ModIndex("obmtest.feature");
    const SModInfo *pFeature = lFeature >= 0 ? ModManagerGet(lFeature) : 0;
    CHECK(lFeature == 0 && pFeature && pFeature->bBuiltin);
    // A bool's "choices" name off and on, and only as a pair.
    const SModSettingDef *pNamedBool = ModManagerFindSetting("obmtest.pair", "two");
    CHECK(pNamedBool && pNamedBool->eType == MOD_SETTING_BOOL && pNamedBool->lChoiceCount == 2);
    CHECK(pNamedBool && SDL_strcmp(pNamedBool->aszChoices[0], "Classic") == 0 && SDL_strcmp(pNamedBool->aszChoices[1], "Modern") == 0);
    const SModSettingDef *pThreeNames = ModManagerFindSetting("obmtest.pair", "extra");
    CHECK(pThreeNames && pThreeNames->eType == MOD_SETTING_BOOL && pThreeNames->lChoiceCount == 0);
    CHECK(ModManagerUserCount() == ModManagerCount() - 4);
    // A bundled mod is an installed mod, off until enabled; the player's own
    // copy of one replaces it without an error entry.
    const int32 lBundled = ModIndex("obmtest.bundled");
    const SModInfo *pBundled = lBundled >= 0 ? ModManagerGet(lBundled) : 0;
    CHECK(pBundled && !pBundled->bBuiltin && pBundled->bBundled && !pBundled->bEnabled && !pBundled->bError);
    int32 lUserCopies = 0;
    for (int32 i = 0; i < ModManagerCount(); i++)
        lUserCopies += SDL_strcmp(ModManagerGet(i)->szId, "obmtest.user") == 0 ? 1 : 0;
    const int32 lUserMod = ModIndex("obmtest.user");
    CHECK(lUserCopies == 1 && lUserMod >= 0 && !ModManagerGet(lUserMod)->bBundled && SDL_strcmp(ModManagerGet(lUserMod)->szName, "User") == 0);
    const int32 lEnabled = SettingIndex(lFeature, "enabled");
    const int32 lDetail = SettingIndex(lFeature, "detail");
    CHECK(lEnabled >= 0 && !ModManagerSettingGet(lFeature, lEnabled)->bValueBool);
    CHECK(pFeature && !ModManagerIsModActive(pFeature));
    CHECK(lDetail >= 0 && SDL_strcmp(ModManagerSettingGet(lFeature, lDetail)->szTab, "controls") == 0);
    CHECK(lDetail >= 0 && !ModManagerSettingEnabled(lFeature, lDetail));
    CHECK(lEnabled >= 0 && SDL_strcmp(ModManagerSettingGet(lFeature, lEnabled)->szGroup, "PC VERSION") == 0);
    const int32 lStray = SettingIndex(lFeature, "stray");
    CHECK(lStray >= 0 && !ModManagerSettingGet(lFeature, lStray)->szTab[0] && SDL_strstr(pFeature->szWarning, "nowhere"));
    CHECK(pFeature && pFeature->lBindingCount == 1 && SDL_strstr(pFeature->szWarning, "Bad Id"));
    const SModBindingDef *pToggle = ModManagerFindBinding("obmtest.feature", "toggle");
    CHECK(pToggle && pToggle->aDefaultKeys[0] == SDL_SCANCODE_F8 && pToggle->aKeys[0] == SDL_SCANCODE_K);
    CHECK(pToggle && pToggle->lPad == pToggle->lDefaultPad && pToggle->lPad != GAMEPAD_BIND_NONE);

    // Either setting of a toggle list turns the mod on; the others grey out
    // while it is off.
    const int32 lPair = ModIndex("obmtest.pair");
    const SModInfo *pPair = lPair >= 0 ? ModManagerGet(lPair) : 0;
    CHECK(pPair && pPair->bBuiltin && pPair->lToggleCount == 2 && !ModManagerIsModActive(pPair));
    CHECK(lPair >= 0 && ModManagerSettingEnabled(lPair, SettingIndex(lPair, "two")));
    CHECK(lPair >= 0 && !ModManagerSettingEnabled(lPair, SettingIndex(lPair, "extra")));
    CHECK(lPair >= 0 && ModManagerSettingSetBool(lPair, SettingIndex(lPair, "two"), true));
    CHECK(pPair && ModManagerIsModActive(pPair) && ModManagerSettingEnabled(lPair, SettingIndex(lPair, "extra")));

    // Built-in gamemode mod: listed in the selector without being enabled,
    // inactive in Campaign, active with separate saves when selected.
    const int32 lMode = ModIndex("obmtest.bmode");
    const SModInfo *pMode = lMode >= 0 ? ModManagerGet(lMode) : 0;
    CHECK(pMode && pMode->bBuiltin && pMode->bHasGamemode && !ModManagerIsModActive(pMode));
    CHECK(ModManagerGamemodeChoiceCount() == 2);
    CHECK(SDL_strcmp(ModManagerGamemodeChoiceTitle(1), "BUILTIN MODE") == 0);
    CHECK(ModManagerActiveGamemodeChoice() == 0 && SDL_strcmp(ModManagerSaveFolder(), "") == 0);
    ModManagerSetActiveGamemodeChoice(1);
    CHECK(ModManagerIsModActive(pMode) && ModManagerActiveGamemodeChoice() == 1);
    CHECK(SDL_strcmp(ModManagerActiveGamemodeId(), "bmode") == 0);
    CHECK(ModManagerActiveGamemodeMod() == pMode);
    CHECK(SDL_strcmp(ModManagerSaveFolder(), "mod_saves/bmode/") == 0);
    CHECK(ModManagerSettingEnabled(lMode, 0) && ModManagerSettingVisible(lMode, 0));
    // Choice-gated "requires": "preset=B" is hidden and disabled until preset is B.
    CHECK(!ModManagerSettingEnabled(lMode, 1) && !ModManagerSettingVisible(lMode, 1));
    CHECK(ModManagerSettingSetChoice(lMode, 0, 1));
    CHECK(ModManagerSettingEnabled(lMode, 1) && ModManagerSettingVisible(lMode, 1));
    CHECK(ModManagerSettingSetChoice(lMode, 0, 0));

    // Choice-toggled built-in mod: inactive at index 0 ("Original"), active at > 0.
    const int32 lHud = ModIndex("obmtest.hud");
    const SModInfo *pHud = lHud >= 0 ? ModManagerGet(lHud) : 0;
    CHECK(pHud && pHud->bBuiltin && !ModManagerIsModActive(pHud));
    CHECK(ModManagerSettingEnabled(lHud, 0) && ModManagerSettingVisible(lHud, 0));
    CHECK(!ModManagerSettingVisible(lHud, 1));
    CHECK(ModManagerSettingSetChoice(lHud, 0, 2));
    CHECK(ModManagerIsModActive(pHud) && ModManagerSettingVisible(lHud, 1) && ModManagerSettingEnabled(lHud, 1));
    CHECK(ModManagerSettingSetChoice(lHud, 0, 0));
    CHECK(!ModManagerIsModActive(pHud) && !ModManagerSettingVisible(lHud, 1));

    // Picking a choice changes only that setting. An action's "preset" sets
    // built-in mods' settings (its own mod's too) when pressed, also while its
    // mod is off; the player's later changes stand, and user mods are left alone.
    const int32 lOne = SettingIndex(lPair, "one");
    const int32 lExtra = SettingIndex(lPair, "extra");
    const int32 lPcDefaults = SettingIndex(lHud, "pc_defaults");
    const int32 lReprisalDefaults = SettingIndex(lHud, "reprisal_defaults");
    CHECK(ModManagerSettingSetChoice(lHud, 0, 1));
    CHECK(!ModManagerSettingGet(lPair, lOne)->bValueBool && !ModManagerSettingGet(lPair, lExtra)->bValueBool);
    CHECK(ModManagerSettingSetChoice(lHud, 0, 0));
    CHECK(ModManagerSettingGet(lHud, lReprisalDefaults)->eType == MOD_SETTING_ACTION);
    CHECK(ModManagerSettingGet(lHud, lPcDefaults)->eType == MOD_SETTING_ACTION);
    CHECK(ModManagerSettingEnabled(lHud, lReprisalDefaults));
    // A hidden action is never shown, but can still be pressed.
    CHECK(!ModManagerSettingVisible(lHud, lReprisalDefaults) && ModManagerSettingVisible(lHud, lPcDefaults));
    CHECK(!ModManagerSettingActivate(lHud, 0));
    CHECK(ModManagerSettingActivate(lHud, lReprisalDefaults));
    CHECK(ModManagerSettingGet(lHud, 0)->lValueChoice == 1 && ModManagerIsModActive(pHud));
    CHECK(ModManagerSettingGet(lPair, lOne)->bValueBool && ModManagerSettingGet(lPair, lExtra)->bValueBool);
    CHECK(ModManagerSettingGet(lMode, 0)->lValueChoice == 1 && ModManagerSettingGet(lMode, 1)->dValueNum == 5.0);
    CHECK(ModManagerSettingSetBool(lPair, lExtra, false));
    CHECK(!ModManagerActivateByKey("obmtest.hud", "style"));
    CHECK(ModManagerActivateByKey("obmtest.hud", "pc_defaults"));
    CHECK(ModManagerSettingGet(lHud, 0)->lValueChoice == 0 && !ModManagerIsModActive(pHud));
    CHECK(!ModManagerSettingGet(lPair, lOne)->bValueBool && !ModManagerSettingGet(lPair, lExtra)->bValueBool);
    CHECK(ModManagerSettingSetChoice(lMode, 0, 0));

    // A built-in mod cannot be toggled, moved or disabled like a user mod.
    CHECK(!ModManagerToggle(lFeature));
    CHECK(lEnabled >= 0 && ModManagerSettingSetBool(lFeature, lEnabled, true));
    CHECK(pFeature && ModManagerIsModActive(pFeature) && ModManagerSettingEnabled(lFeature, lDetail));
    ModManagerDisableAll();
    CHECK(pFeature && ModManagerIsModActive(pFeature));
    CHECK(!ModManagerIsModActive(pMode) && ModManagerGamemodeChoiceCount() == 2);

    // Binding a key clears it from every other binding that used it.
    const SModBindingDef *pFire = ModManagerFindBinding("obmtest.user", "fire");
    CHECK(pFire && pFire->aKeys[0] == SDL_SCANCODE_F8 && pFire->aKeys[1] == SDL_SCANCODE_G);
    ModManagerBindingsClearKey(SDL_SCANCODE_G);
    CHECK(pFire && pFire->aKeys[1] == SDL_SCANCODE_UNKNOWN);
    ModManagerBindingSetKey(lFeature, 0, 1, SDL_SCANCODE_J);
    ModManagerShutdown();

    // The settings file now wins over the ini, and safe mode still loads the
    // built-in non-gamemode mods but no user mod and no gamemode.
    SetEnv("OPENBLOOD_NO_MODS", "1");
    ModManagerInit(false);
    pToggle = ModManagerFindBinding("obmtest.feature", "toggle");
    CHECK(pToggle && pToggle->aKeys[0] == SDL_SCANCODE_K && pToggle->aKeys[1] == SDL_SCANCODE_J);
    CHECK(ModManagerCount() == 4 && ModManagerUserCount() == 0 && ModManagerActiveCount() == 2);
    CHECK(SDL_strcmp(ModManagerActiveGamemodeId(), "") == 0);
    // What the Lua runtime loads and require() accepts: the load order and the
    // active test (both refused every mod in safe mode before 26 November 2026).
    CHECK(ModManagerActiveOrderGet(0) && ModManagerActiveOrderGet(1) && ModManagerIsModActive(ModManagerActiveOrderGet(0)) && ModManagerIsModActive(ModManagerActiveOrderGet(1)));
    ModManagerBindingsReset();
    CHECK(pToggle && pToggle->aKeys[0] == SDL_SCANCODE_F8 && pToggle->aKeys[1] == SDL_SCANCODE_UNKNOWN);
    ModManagerShutdown();
    UnsetEnv("OPENBLOOD_NO_MODS");
    UnsetEnv("OPENBLOOD_BUILTIN_MODS_DIR");
    UnsetEnv("OPENBLOOD_BUNDLED_MODS_DIR");
    UnsetEnv("OPENBLOOD_MODS_DIR");
    UnsetEnv("OPENBLOOD_ENABLE_MOD");
}

static void TestStorageLocations() {
    char szRoot[USER_FILE_MAX_PATH];
    ScratchPath("storage", szRoot, sizeof(szRoot));
    UserSetRoot(szRoot);
    SettingsResetAll();
    CHECK(SettingsSetByPath("game.save_directory", "profiles", false));
    CHECK(SettingsMoveConfig("prefs"));

    // Reset the cached user root and config location, as at process startup.
    UserSetRoot(szRoot);
    CHECK(SettingsLoad());
    CHECK(SDL_strcmp(UserConfigDirectory(), "prefs") == 0);
    char szActual[USER_FILE_MAX_PATH], szExpected[USER_FILE_MAX_PATH];
    UserSavePath("pc/save/game0_0.sav", szActual);
    ScratchPath("storage/profiles/pc/save/game0_0.sav", szExpected, sizeof(szExpected));
    CHECK(SDL_strcmp(szActual, szExpected) == 0);
    UserConfigPath(szActual);
    ScratchPath("storage/prefs/obm.config.json", szExpected, sizeof(szExpected));
    CHECK(SDL_strcmp(szActual, szExpected) == 0);
    CHECK(SettingsMoveConfig(""));
    UserSetRoot(szRoot);
    CHECK(SettingsLoad() && !UserConfigDirectory()[0]);
    UserSetRoot(nullptr);
}

static void TestPcInstallAutoDetect() {
    // 1. Folder named "Hitman Blood Money" beside the executable.
    WriteScratchText("detect_folder/Hitman Blood Money/Scenes/HitmanBloodMoney.zip", "front end");
    char szDir[USER_FILE_MAX_PATH];
    ScratchPath("detect_folder", szDir, sizeof(szDir));
    SettingsResetAll();
    CHECK(SettingsDetectPcInstallInDir(szDir));
    CHECK(SDL_strstr(Settings().szPcInstallPath, "detect_folder/Hitman Blood Money") != nullptr);
    CHECK(DiscOpen(Settings().szPcInstallPath) && DiscIsPcInstall());
    DiscClose();

    // 2. ZIP named "Hitman Blood Money.zip" beside the executable.
    const SZipSpec aGame[] = {
        { "Hitman Blood Money/Scenes/HitmanBloodMoney.zip", "front end", true, 0, 0, 0, 0 }
    };
    SBytes Zip;
    BuildZip(aGame, SDL_arraysize(aGame), &Zip, true);
    CHECK(WriteScratch("detect_zip/Hitman Blood Money.zip", Zip.pData, Zip.lSize));
    BytesFree(&Zip);
    ScratchPath("detect_zip", szDir, sizeof(szDir));
    SettingsResetAll();
    CHECK(SettingsDetectPcInstallInDir(szDir));
    CHECK(SDL_strstr(Settings().szPcInstallPath, "detect_zip/Hitman Blood Money.zip") != nullptr);
    CHECK(DiscOpen(Settings().szPcInstallPath) && DiscIsPcInstall());
    DiscClose();
    PcZipClose();

    // 3. Does not overwrite an already chosen installation.
    const char *pszExisting = Settings().szPcInstallPath;
    CHECK(pszExisting[0] != 0);
    ScratchPath("detect_folder", szDir, sizeof(szDir));
    CHECK(!SettingsDetectPcInstallInDir(szDir));
}

static void TestDefaultControls() {
    SSettingsSDL S;
    SettingsDefaults(&S);
    // PC default keyboard bindings.
    CHECK(S.lVersion == GAME_VERSION_PC && S.bWeaponHotkeys);
    CHECK(S.aKeys[INPUT_ACTION_MOVE_FORWARD][0] == SDL_SCANCODE_W);
    CHECK(S.aKeys[INPUT_ACTION_MOVE_BACK][0] == SDL_SCANCODE_S);
    CHECK(S.aKeys[INPUT_ACTION_MOVE_LEFT][0] == SDL_SCANCODE_A);
    CHECK(S.aKeys[INPUT_ACTION_MOVE_RIGHT][0] == SDL_SCANCODE_D);
    CHECK(S.aKeys[PAD_LEFT1][0] == SDL_SCANCODE_LCTRL);
    CHECK(S.aKeys[PAD_LEFT2][0] == SDL_SCANCODE_M);
    CHECK(S.aKeys[PAD_RIGHT2][0] == SDL_SCANCODE_R);
    CHECK(S.aKeys[PAD_CROSS][0] == SDL_SCANCODE_E && S.aKeys[PAD_CROSS][1] == SDL_SCANCODE_RETURN);
    CHECK(S.aKeys[PAD_CIRCLE][0] == SDL_SCANCODE_SPACE);
    CHECK(S.aKeys[PAD_TRIANGLE][0] == SDL_SCANCODE_G);
    CHECK(S.aKeys[PAD_SELECT][0] == SDL_SCANCODE_B);
    CHECK(S.aKeys[PAD_RIGHTSTICK][0] == SDL_SCANCODE_F1);
    // PS2 DualShock 2 controller equivalents.
    CHECK(S.aGamepad[PAD_LEFT1] == SDL_GAMEPAD_BUTTON_LEFT_SHOULDER);
    CHECK(S.aGamepad[PAD_RIGHT1] == SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER);
    CHECK(S.aGamepad[PAD_LEFT2] == GAMEPAD_BIND_LEFT_TRIGGER);
    CHECK(S.aGamepad[PAD_RIGHT2] == GAMEPAD_BIND_RIGHT_TRIGGER);
    CHECK(S.aGamepad[PAD_CROSS] == SDL_GAMEPAD_BUTTON_SOUTH);
    CHECK(S.aGamepad[PAD_CIRCLE] == SDL_GAMEPAD_BUTTON_EAST);
    CHECK(S.aGamepad[PAD_SQUARE] == SDL_GAMEPAD_BUTTON_WEST);
    CHECK(S.aGamepad[PAD_TRIANGLE] == SDL_GAMEPAD_BUTTON_NORTH);
    CHECK(S.aGamepad[PAD_LEFTSTICK] == SDL_GAMEPAD_BUTTON_LEFT_STICK);
    CHECK(S.aGamepad[PAD_RIGHTSTICK] == SDL_GAMEPAD_BUTTON_RIGHT_STICK);
    CHECK(S.aGamepad[PAD_SELECT] == SDL_GAMEPAD_BUTTON_BACK);
    CHECK(S.aGamepad[PAD_START] == SDL_GAMEPAD_BUTTON_START);
}

int main(int argc, char **argv) {
    if (argc > 1) {
        SDL_strlcpy(s_szScratch, argv[1], sizeof(s_szScratch));
    } else {
        const char *pszBase = SDL_GetBasePath();
        SDL_snprintf(s_szScratch, sizeof(s_szScratch), "%smod_parsers_test", pszBase ? pszBase : "./");
    }
    SDL_CreateDirectory(s_szScratch);
    // Settings and mod configs go to the scratch folder, never the player's.
    char szUser[1024];
    ScratchPath("user", szUser, sizeof(szUser));
    SetEnv("OPENBLOOD_USER_DIR", szUser);
    TestJson();
    TestZip();
    TestGlb();
    TestIds();
    TestManager();
    TestBuiltins();
    TestPcZip();
    TestPcInstallAutoDetect();
    TestDefaultControls();
    TestStorageLocations();
    SDL_Log("mod_parsers_test: %d checks, %d failures", static_cast<int>(s_lChecks), static_cast<int>(s_lFailures));
    return s_lFailures ? 1 : 0;
}
