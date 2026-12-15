#include "engine/debug/_sdl/debugmcpsdl.h"
#include "engine/mods/_sdl/modjson.h"
#include <SDL3/SDL.h>

#ifndef OPENBLOOD_VERSION
#define OPENBLOOD_VERSION "v0.1.0"
#endif

struct SDebugMcpTool {
    const char *pszName;
    const char *pszPath;
    const char *pszBodyArg;
    const char *pszDescription;
    const char *pszSchema;
};

static const char *const s_apProtocolVersions[] = { "2025-11-25", "2025-06-18", "2025-03-26" };

static const char s_szInstructions[] =
    "Tools for the running Open Blood Money game. Start with status: context is \"launcher\" until a game runs, and the "
    "in-game tools answer only in a game. The lua tool does nearly everything: it runs Lua with the whole obm API "
    "(docs/modding/api.md in the repository), and obm.dev.wait(n) inside it lets n frames pass, so one call can act, "
    "wait and check. The other tools are shortcuts for the debug server's endpoints.";

static const SDebugMcpTool s_aTools[] = {
    { "lua", "/lua", "code",
        "Runs Lua in the game, in the F12 console's environment with the obm API, and replies with what it returns as "
        "JSON ({ ok, results }). An expression is returned as it is; statements return with return. The code runs as a "
        "task, so obm.dev.wait(n) waits n frames and obm.dev.wait_until(fn) waits for a condition; the reply comes when "
        "the code ends. Globals persist between calls.",
        "{\"type\":\"object\",\"properties\":{\"code\":{\"type\":\"string\",\"description\":\"Lua source\"},"
        "\"timeout\":{\"type\":\"integer\",\"description\":\"Seconds before the task is cancelled (60)\"}},"
        "\"required\":[\"code\"]}" },
    { "screenshot", "/screenshot", 0,
        "The last presented frame as a PNG image. With path, saves it there instead and replies with the path.",
        "{\"type\":\"object\",\"properties\":{\"path\":{\"type\":\"string\",\"description\":\"File to save, relative to "
        "the game's working directory\"}}}" },
    { "status", "/status", 0, "Whether the launcher or a game runs, the frame, pause state, scene and frame rate.",
        "{\"type\":\"object\",\"properties\":{}}" },
    { "log", "/log", 0,
        "Captured log lines, oldest first, each { seq, ms, level, text }. The reply's next is the since value for the "
        "lines after these.",
        "{\"type\":\"object\",\"properties\":{\"since\":{\"type\":\"integer\",\"description\":\"First sequence number\"},"
        "\"tail\":{\"type\":\"integer\",\"description\":\"Only the last n matching lines\"},"
        "\"limit\":{\"type\":\"integer\",\"description\":\"At most n lines (1000)\"},"
        "\"contains\":{\"type\":\"string\",\"description\":\"Only lines containing this text, ignoring case\"}}}" },
    { "input", "/input", "lines",
        "Queues input script lines that hold buttons, keys and sticks: \"<from> <to> <name> [value [period pulse]]\" "
        "per line, ticks counted from now (about one per frame), for example \"0 30 lefty -1\" or \"0 2 cross\".",
        "{\"type\":\"object\",\"properties\":{\"lines\":{\"type\":\"string\",\"description\":\"Input script lines\"},"
        "\"clear\":{\"type\":\"boolean\",\"description\":\"Drop the lines still queued first\"}}}" },
    { "pause", "/pause", 0, "Holds the game before its next frame.", "{\"type\":\"object\",\"properties\":{}}" },
    { "resume", "/resume", 0, "Lets the game run freely again.", "{\"type\":\"object\",\"properties\":{}}" },
    { "step", "/step", 0, "Runs that many frames and holds the game again; replies once they have run.",
        "{\"type\":\"object\",\"properties\":{\"frames\":{\"type\":\"integer\",\"description\":\"Frames to run (1)\"},"
        "\"timeout\":{\"type\":\"integer\",\"description\":\"Seconds to wait at most (60)\"}}}" },
    { "wait", "/wait", "condition",
        "Waits for that many frames, or until a Lua expression checked at the start of each frame is truthy, and "
        "replies with the status (and the expression's results).",
        "{\"type\":\"object\",\"properties\":{\"frames\":{\"type\":\"integer\",\"description\":\"Frames to wait (1)\"},"
        "\"condition\":{\"type\":\"string\",\"description\":\"Lua expression, such as obm.scene.is_gameplay()\"},"
        "\"timeout\":{\"type\":\"integer\",\"description\":\"Seconds to wait at most (60)\"}}}" },
    { "stats", "/stats", 0, "Frame-time average and worst, and the last frame's timings and draw counts.",
        "{\"type\":\"object\",\"properties\":{\"frames\":{\"type\":\"integer\",\"description\":\"Frames to average (60)\"}}}" },
    { "states", "/states", 0, "The debug save states.", "{\"type\":\"object\",\"properties\":{}}" },
    { "state_save", "/state/save", 0, "Saves a debug save state at the start of the next frame.",
        "{\"type\":\"object\",\"properties\":{\"name\":{\"type\":\"string\"}},\"required\":[\"name\"]}" },
    { "state_load", "/state/load", 0, "Loads a debug save state at the start of the next frame.",
        "{\"type\":\"object\",\"properties\":{\"name\":{\"type\":\"string\"}},\"required\":[\"name\"]}" },
    { "state_delete", "/state/delete", 0, "Deletes a debug save state.",
        "{\"type\":\"object\",\"properties\":{\"name\":{\"type\":\"string\"}},\"required\":[\"name\"]}" },
    { "scene_load", "/scene/load", 0, "Loads a scene at the start of the next frame.",
        "{\"type\":\"object\",\"properties\":{\"name\":{\"type\":\"string\",\"description\":\"Scene, for example "
        "M01/M01_Main\"}},\"required\":[\"name\"]}" },
    { "trace", "/trace", 0, "Lists the OPENBLOOD_TRACE_* logs that switch at runtime, or switches one.",
        "{\"type\":\"object\",\"properties\":{\"name\":{\"type\":\"string\",\"description\":\"Trace to switch\"},"
        "\"value\":{\"type\":\"string\",\"description\":\"A level, or off (1)\"}}}" },
    { "config", "/config", 0, "The effective obm.config.json.", "{\"type\":\"object\",\"properties\":{}}" },
    { "memory", "/memory", 0, "The Lua heap by mod, the engine heap and its pools.", "{\"type\":\"object\",\"properties\":{}}" },
    { "quit", "/quit", 0, "Quits the game.", "{\"type\":\"object\",\"properties\":{}}" },
};

static const SDebugMcpTool *FindTool(const char *pszName)
{
    for (size_t i = 0; i < SDL_arraysize(s_aTools); i++) {
        if (SDL_strcmp(s_aTools[i].pszName, pszName) == 0)
            return &s_aTools[i];
    }
    return 0;
}

SModJson *DebugMcpInitializeResult(const SModJson *pParams)
{
    const char *pszWanted = ModJsonString(pParams, "protocolVersion", "");
    const char *pszVersion = s_apProtocolVersions[1];
    for (size_t i = 0; i < SDL_arraysize(s_apProtocolVersions); i++) {
        if (SDL_strcmp(s_apProtocolVersions[i], pszWanted) == 0)
            pszVersion = s_apProtocolVersions[i];
    }
    SModJson *pCapabilities = ModJsonNewObject();
    ModJsonObjectSet(pCapabilities, "tools", ModJsonNewObject());
    SModJson *pInfo = ModJsonNewObject();
    ModJsonObjectSet(pInfo, "name", ModJsonNewString("open-blood-money"));
    ModJsonObjectSet(pInfo, "title", ModJsonNewString("Open Blood Money debug server"));
    ModJsonObjectSet(pInfo, "version", ModJsonNewString(OPENBLOOD_VERSION));
    SModJson *pOut = ModJsonNewObject();
    ModJsonObjectSet(pOut, "protocolVersion", ModJsonNewString(pszVersion));
    ModJsonObjectSet(pOut, "capabilities", pCapabilities);
    ModJsonObjectSet(pOut, "serverInfo", pInfo);
    ModJsonObjectSet(pOut, "instructions", ModJsonNewString(s_szInstructions));
    return pOut;
}

SModJson *DebugMcpToolsResult()
{
    SModJson *pTools = ModJsonNewArray();
    for (size_t i = 0; i < SDL_arraysize(s_aTools); i++) {
        const SDebugMcpTool &Tool = s_aTools[i];
        SModJson *pTool = ModJsonNewObject();
        ModJsonObjectSet(pTool, "name", ModJsonNewString(Tool.pszName));
        ModJsonObjectSet(pTool, "description", ModJsonNewString(Tool.pszDescription));
        ModJsonObjectSet(pTool, "inputSchema", ModJsonParse(Tool.pszSchema, SDL_strlen(Tool.pszSchema)));
        ModJsonArrayPush(pTools, pTool);
    }
    SModJson *pOut = ModJsonNewObject();
    ModJsonObjectSet(pOut, "tools", pTools);
    return pOut;
}

static void AppendQuery(char *pszQuery, size_t lQuerySize, const char *pszKey, const char *pszValue)
{
    size_t lLen = SDL_strlen(pszQuery);
    if (lLen && lLen + 1 < lQuerySize)
        pszQuery[lLen++] = '&';
    for (const char *p = pszKey; *p && lLen + 1 < lQuerySize; p++)
        pszQuery[lLen++] = *p;
    if (lLen + 1 < lQuerySize)
        pszQuery[lLen++] = '=';
    for (const unsigned char *p = reinterpret_cast<const unsigned char *>(pszValue); *p && lLen + 3 < lQuerySize; p++) {
        if (SDL_isalnum(*p) || *p == '-' || *p == '_' || *p == '.' || *p == '~') {
            pszQuery[lLen++] = static_cast<char>(*p);
            continue;
        }
        SDL_snprintf(pszQuery + lLen, 4, "%%%02X", *p);
        lLen += 3;
    }
    pszQuery[lLen] = 0;
}

static bool ArgumentText(const SModJson *pValue, char *pszOut, size_t lSize)
{
    switch (pValue->eType) {
    case MOD_JSON_STRING:
        SDL_strlcpy(pszOut, pValue->pszValue, lSize);
        return true;
    case MOD_JSON_BOOL:
        SDL_strlcpy(pszOut, pValue->bValue ? "1" : "0", lSize);
        return true;
    case MOD_JSON_NUMBER:
        SDL_snprintf(pszOut, lSize, "%.17g", pValue->fValue);
        return true;
    default:
        return false;
    }
}

const char *DebugMcpBuildCall(const SModJson *pParams, char *pszPath, size_t lPathSize, char *pszQuery, size_t lQuerySize, char **ppBody)
{
    const SDebugMcpTool *pTool = FindTool(ModJsonString(pParams, "name", ""));
    if (!pTool)
        return "no tool by that name; tools/list lists them";
    SDL_strlcpy(pszPath, pTool->pszPath, lPathSize);
    pszQuery[0] = 0;
    *ppBody = 0;
    const SModJson *pArgs = ModJsonGet(pParams, "arguments");
    if (!pArgs || pArgs->eType != MOD_JSON_OBJECT)
        return 0;
    char szValue[1024];
    for (uint32 i = 0; i < pArgs->lCount; i++) {
        const SModJsonMember &Member = pArgs->pMembers[i];
        if (pTool->pszBodyArg && SDL_strcmp(Member.pszKey, pTool->pszBodyArg) == 0) {
            if (Member.pValue->eType != MOD_JSON_STRING)
                return "the body argument must be a string";
            SDL_free(*ppBody);
            *ppBody = SDL_strdup(Member.pValue->pszValue);
            continue;
        }
        if (!ArgumentText(Member.pValue, szValue, sizeof(szValue))) {
            SDL_free(*ppBody);
            *ppBody = 0;
            return "arguments must be strings, numbers or booleans";
        }
        AppendQuery(pszQuery, lQuerySize, Member.pszKey, szValue);
    }
    return 0;
}

static char *Base64Encode(const unsigned char *pData, size_t lSize)
{
    static const char s_szDigits[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    char *pOut = static_cast<char *>(SDL_malloc((lSize + 2) / 3 * 4 + 1));
    size_t o = 0;
    for (size_t i = 0; i < lSize; i += 3) {
        const uint32 lA = pData[i];
        const uint32 lB = i + 1 < lSize ? pData[i + 1] : 0;
        const uint32 lC = i + 2 < lSize ? pData[i + 2] : 0;
        const uint32 lTriple = (lA << 16) | (lB << 8) | lC;
        pOut[o++] = s_szDigits[(lTriple >> 18) & 63];
        pOut[o++] = s_szDigits[(lTriple >> 12) & 63];
        pOut[o++] = i + 1 < lSize ? s_szDigits[(lTriple >> 6) & 63] : '=';
        pOut[o++] = i + 2 < lSize ? s_szDigits[lTriple & 63] : '=';
    }
    pOut[o] = 0;
    return pOut;
}

static SModJson *ImageContent(const char *pData, size_t lSize)
{
    char *pszBase64 = Base64Encode(reinterpret_cast<const unsigned char *>(pData), lSize);
    SModJson *pContent = ModJsonNewObject();
    ModJsonObjectSet(pContent, "type", ModJsonNewString("image"));
    ModJsonObjectSet(pContent, "data", ModJsonNewString(pszBase64));
    ModJsonObjectSet(pContent, "mimeType", ModJsonNewString("image/png"));
    SDL_free(pszBase64);
    return pContent;
}

static SModJson *TextContent(const char *pData, size_t lSize)
{
    char *pszText = static_cast<char *>(SDL_malloc(lSize + 1));
    if (lSize)
        SDL_memcpy(pszText, pData, lSize);
    pszText[lSize] = 0;
    SModJson *pContent = ModJsonNewObject();
    ModJsonObjectSet(pContent, "type", ModJsonNewString("text"));
    ModJsonObjectSet(pContent, "text", ModJsonNewString(pszText));
    SDL_free(pszText);
    return pContent;
}

SModJson *DebugMcpCallResult(int32 lStatus, const char *pszContentType, const char *pData, size_t lSize)
{
    const bool bImage = pszContentType && SDL_strcmp(pszContentType, "image/png") == 0;
    SModJson *pContent = ModJsonNewArray();
    ModJsonArrayPush(pContent, bImage ? ImageContent(pData, lSize) : TextContent(pData, lSize));
    SModJson *pOut = ModJsonNewObject();
    ModJsonObjectSet(pOut, "content", pContent);
    ModJsonObjectSet(pOut, "isError", ModJsonNewBool(lStatus < 200 || lStatus >= 300));
    return pOut;
}
