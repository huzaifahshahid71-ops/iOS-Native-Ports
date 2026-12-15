#if defined(_WIN32)
#include <winsock2.h>
#include <ws2tcpip.h>
typedef SOCKET debug_socket_t;
static const debug_socket_t DEBUG_INVALID_SOCKET = INVALID_SOCKET;
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
typedef int debug_socket_t;
static const debug_socket_t DEBUG_INVALID_SOCKET = -1;
#endif

#include "engine/debug/_sdl/debugserversdl.h"
#include "engine/debug/_sdl/debugmcpsdl.h"
#include "engine/debug/_sdl/debugstate.h"
#include "engine/debug/_sdl/debugstats.h"
#include "engine/debug/_sdl/debugui.h"
#include "engine/debug/_sdl/logcapturesdl.h"
#include "engine/debug/_sdl/tracesdl.h"
#include "engine/drawing/old/_sdl/rendersdl.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/scene.h"
#include "engine/mods/_sdl/modjson.h"
#include "engine/mods/_sdl/modlua.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/sysinputsdl.h"
#include "engine/system/_sdl/userfiles.h"
#include <SDL3/SDL.h>

#if defined(MSG_NOSIGNAL)
static const int DEBUG_SEND_FLAGS = MSG_NOSIGNAL;
#else
static const int DEBUG_SEND_FLAGS = 0;
#endif

enum {
    DEBUG_SERVER_MAX_HEADER = 16384,
    DEBUG_SERVER_MAX_BODY = 8 << 20,
    DEBUG_SERVER_MAX_CONNECTIONS = 32,
    DEBUG_SERVER_DEFAULT_TIMEOUT_S = 60,
    DEBUG_SERVER_RECEIVE_TIMEOUT_MS = 10000,
    DEBUG_SERVER_LOG_LIMIT = 1000,
    DEBUG_SERVER_STATS_FRAMES = 60
};

enum EDebugRequestState {
    DEBUG_REQUEST_QUEUED = 0,
    DEBUG_REQUEST_TAKEN,
    DEBUG_REQUEST_DONE
};

enum EDebugWait {
    DEBUG_WAIT_NONE = 0,
    DEBUG_WAIT_FRAMES,
    DEBUG_WAIT_CONDITION,
    DEBUG_WAIT_TASK
};

struct SDebugRequest {
    char szMethod[8];
    char szPath[128];
    char szQuery[2048];
    char *pBody;
    size_t lBodySize;
    int32 lStatus;
    const char *pszContentType;
    char *pResponse;
    size_t lResponseSize;
    int32 eState;
    int32 eWait;
    uint32 lUntilFrame;
    uint32 lTaskId;
    uint64 lDeadlineMs;
};

static debug_socket_t s_ListenSocket = DEBUG_INVALID_SOCKET;
static SDL_Thread *s_pAcceptThread;
static SDL_AtomicInt s_Running;
static SDL_AtomicInt s_Connections;
static SDL_Mutex *s_pLock;
static SDL_Condition *s_pDone;
static SDebugRequest *s_apQueue[DEBUG_SERVER_MAX_CONNECTIONS];
static int32 s_lQueueCount;
static SDebugRequest *s_apWaiting[DEBUG_SERVER_MAX_CONNECTIONS];
static int32 s_lWaitingCount;
static bool s_bPaused;
static uint32 s_lStepFrames;
static uint32 s_lFrame;
static bool s_bFrameReleased;
static bool s_bFreezeAi;

static const char s_szHelp[] =
    "Open Blood Money debug server. Every endpoint takes GET or POST; query values\n"
    "are URL-encoded and bodies are plain text. Replies are JSON unless noted.\n"
    "\n"
    "Any time:\n"
    "  /                      this text\n"
    "  /status                context (launcher|game), frame, pause, scene, fps\n"
    "  /log                   captured log lines: since=<seq> tail=<n> limit=<n>\n"
    "                         contains=<text>; reply has next=<seq> for paging\n"
    "  /config                the effective obm.config.json\n"
    "  /memory                Lua heap by mod, the engine heap and its pools\n"
    "  /trace                 the OPENBLOOD_TRACE_* logs that switch at runtime;\n"
    "                         name=<trace> value=<level|off> switches one\n"
    "  /quit                  quit the game\n"
    "  /mcp                   Model Context Protocol (Streamable HTTP): POST\n"
    "                         JSON-RPC; its tools match these endpoints\n"
    "\n"
    "In game (409 while the launcher is open):\n"
    "  /lua                   body: Lua run in the F12 console's environment, as an\n"
    "                         expression when it is one; replies with its results.\n"
    "                         It runs as a task: obm.dev.wait(n) waits n frames and\n"
    "                         the reply comes when the code ends. obm.dev holds\n"
    "                         every endpoint here as a Lua function\n"
    "  /screenshot            PNG of the last frame; path=<file> saves it and\n"
    "                         replies with JSON instead\n"
    "  /input                 body: input script lines, frames counted from now:\n"
    "                         <from> <to> <name> [value period pulse]; clear=1\n"
    "                         drops lines still queued\n"
    "  /pause                 hold the game before its next frame\n"
    "  /resume                run freely again\n"
    "  /step                  frames=<n> (1): run n frames, then hold; replies\n"
    "                         when they have run\n"
    "  /wait                  frames=<n>, or body: Lua expression checked every\n"
    "                         frame until it is truthy\n"
    "  /stats                 frame timings over frames=<n> (60) and the last\n"
    "                         frame's draw counts\n"
    "  /states                debug save states\n"
    "  /state/save            name=<state>\n"
    "  /state/load            name=<state>\n"
    "  /state/delete          name=<state>\n"
    "  /scene/load            name=<scene>, for example M01/M01_Main\n"
    "\n"
    "Requests that run in the game wait for the start of its next frame, at most\n"
    "timeout=<seconds> (60).\n";

static void CloseSocket(debug_socket_t Sock)
{
#if defined(_WIN32)
    closesocket(Sock);
#else
    close(Sock);
#endif
}

static void PrepareSocket(debug_socket_t Sock)
{
#if defined(_WIN32)
    DWORD lTimeout = DEBUG_SERVER_RECEIVE_TIMEOUT_MS;
    setsockopt(Sock, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char *>(&lTimeout), sizeof(lTimeout));
#else
    timeval Timeout;
    Timeout.tv_sec = DEBUG_SERVER_RECEIVE_TIMEOUT_MS / 1000;
    Timeout.tv_usec = 0;
    setsockopt(Sock, SOL_SOCKET, SO_RCVTIMEO, &Timeout, sizeof(Timeout));
#endif
#if defined(SO_NOSIGPIPE)
    int lOn = 1;
    setsockopt(Sock, SOL_SOCKET, SO_NOSIGPIPE, &lOn, sizeof(lOn));
#endif
}

static void SetResponse(SDebugRequest *pReq, int32 lStatus, const char *pszContentType, char *pData, size_t lSize)
{
    SDL_free(pReq->pResponse);
    pReq->lStatus = lStatus;
    pReq->pszContentType = pszContentType;
    pReq->pResponse = pData;
    pReq->lResponseSize = lSize;
}

static void RespondJson(SDebugRequest *pReq, int32 lStatus, SModJson *pJson)
{
    char *pszText = ModJsonSerialize(pJson, true);
    ModJsonFree(pJson);
    SetResponse(pReq, lStatus, "application/json", pszText, pszText ? SDL_strlen(pszText) : 0);
}

static SModJson *OkObject()
{
    SModJson *pOut = ModJsonNewObject();
    ModJsonObjectSet(pOut, "ok", ModJsonNewBool(true));
    return pOut;
}

static void RespondError(SDebugRequest *pReq, int32 lStatus, const char *pszMessage)
{
    SModJson *pOut = ModJsonNewObject();
    ModJsonObjectSet(pOut, "ok", ModJsonNewBool(false));
    ModJsonObjectSet(pOut, "error", ModJsonNewString(pszMessage));
    RespondJson(pReq, lStatus, pOut);
}

static int HexValue(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    return -1;
}

static void DecodeQueryValue(const char *pValue, const char *pEnd, char *pszOut, size_t lSize)
{
    size_t lOut = 0;
    while (pValue < pEnd && lOut + 1 < lSize) {
        if (*pValue == '+') {
            pszOut[lOut++] = ' ';
            pValue++;
        } else if (*pValue == '%' && pEnd - pValue >= 3 && HexValue(pValue[1]) >= 0 && HexValue(pValue[2]) >= 0) {
            pszOut[lOut++] = static_cast<char>(HexValue(pValue[1]) * 16 + HexValue(pValue[2]));
            pValue += 3;
        } else {
            pszOut[lOut++] = *pValue++;
        }
    }
    pszOut[lOut] = 0;
}

static bool QueryValue(const char *pszQuery, const char *pszKey, char *pszOut, size_t lSize)
{
    const size_t lKeyLength = SDL_strlen(pszKey);
    const char *pField = pszQuery;
    while (*pField) {
        const char *pEnd = SDL_strchr(pField, '&');
        if (!pEnd)
            pEnd = pField + SDL_strlen(pField);
        if (SDL_strncmp(pField, pszKey, lKeyLength) == 0 && (pField + lKeyLength == pEnd || pField[lKeyLength] == '=')) {
            const char *pValue = pField + lKeyLength == pEnd ? pEnd : pField + lKeyLength + 1;
            DecodeQueryValue(pValue, pEnd, pszOut, lSize);
            return true;
        }
        pField = *pEnd ? pEnd + 1 : pEnd;
    }
    return false;
}

static int64 QueryNumber(const char *pszQuery, const char *pszKey, int64 lDefault)
{
    char szValue[32];
    if (!QueryValue(pszQuery, pszKey, szValue, sizeof(szValue)) || !szValue[0])
        return lDefault;
    return SDL_strtoll(szValue, 0, 10);
}

static bool HeaderValue(const char *pszHeaders, const char *pszName, char *pszOut, size_t lSize)
{
    const size_t lNameLength = SDL_strlen(pszName);
    const char *pLine = SDL_strstr(pszHeaders, "\r\n");
    while (pLine && pLine[2]) {
        pLine += 2;
        if (SDL_strncasecmp(pLine, pszName, lNameLength) == 0 && pLine[lNameLength] == ':') {
            const char *pValue = pLine + lNameLength + 1;
            while (*pValue == ' ' || *pValue == '\t')
                pValue++;
            const char *pEnd = SDL_strstr(pValue, "\r\n");
            const size_t lLength = pEnd ? static_cast<size_t>(pEnd - pValue) : SDL_strlen(pValue);
            SDL_strlcpy(pszOut, pValue, SDL_min(lSize, lLength + 1));
            return true;
        }
        pLine = SDL_strstr(pLine, "\r\n");
    }
    return false;
}

static bool HostIs(const char *pszHost, const char *pszName)
{
    const size_t lLength = SDL_strlen(pszName);
    return SDL_strncasecmp(pszHost, pszName, lLength) == 0 && (pszHost[lLength] == 0 || pszHost[lLength] == ':');
}

static bool LocalRequest(const char *pszHeaders)
{
    char szValue[256];
    if (HeaderValue(pszHeaders, "Origin", szValue, sizeof(szValue)))
        return false;
    if (!HeaderValue(pszHeaders, "Host", szValue, sizeof(szValue)))
        return true;
    return HostIs(szValue, "127.0.0.1") || HostIs(szValue, "localhost") || HostIs(szValue, "[::1]");
}

static int32 ReceiveSome(debug_socket_t Sock, char *pBuffer, size_t lSize)
{
    return static_cast<int32>(recv(Sock, pBuffer, static_cast<int>(lSize), 0));
}

static bool ReadRequest(debug_socket_t Sock, SDebugRequest *pReq)
{
    char *pszHeaders = static_cast<char *>(SDL_malloc(DEBUG_SERVER_MAX_HEADER + 1));
    size_t lRead = 0;
    char *pHeaderEnd = 0;
    while (!pHeaderEnd && lRead < DEBUG_SERVER_MAX_HEADER) {
        const int32 lGot = ReceiveSome(Sock, pszHeaders + lRead, DEBUG_SERVER_MAX_HEADER - lRead);
        if (lGot <= 0)
            break;
        lRead += static_cast<size_t>(lGot);
        pszHeaders[lRead] = 0;
        pHeaderEnd = SDL_strstr(pszHeaders, "\r\n\r\n");
    }
    if (!pHeaderEnd) {
        SDL_free(pszHeaders);
        RespondError(pReq, 400, "incomplete or oversized request header");
        return false;
    }
    const size_t lBodyStart = static_cast<size_t>(pHeaderEnd - pszHeaders) + 4;
    const size_t lBodyRead = lRead - lBodyStart;
    char *pBodyStart = pszHeaders + lBodyStart;
    pHeaderEnd[2] = 0;
    char szTarget[sizeof(pReq->szPath) + sizeof(pReq->szQuery)];
    char szFormat[32];
    SDL_snprintf(szFormat, sizeof(szFormat), "%%%ds %%%ds", static_cast<int>(sizeof(pReq->szMethod) - 1), static_cast<int>(sizeof(szTarget) - 1));
    if (SDL_sscanf(pszHeaders, szFormat, pReq->szMethod, szTarget) != 2) {
        SDL_free(pszHeaders);
        RespondError(pReq, 400, "malformed request line");
        return false;
    }
    if (!LocalRequest(pszHeaders)) {
        SDL_free(pszHeaders);
        RespondError(pReq, 403, "the debug server only answers local tools, not web pages or other hosts");
        return false;
    }
    char *pQuery = SDL_strchr(szTarget, '?');
    if (pQuery) {
        *pQuery++ = 0;
        SDL_strlcpy(pReq->szQuery, pQuery, sizeof(pReq->szQuery));
    }
    SDL_strlcpy(pReq->szPath, szTarget, sizeof(pReq->szPath));
    char szLength[32];
    const int64 lLength = HeaderValue(pszHeaders, "Content-Length", szLength, sizeof(szLength)) ? SDL_strtoll(szLength, 0, 10) : 0;
    if (lLength < 0 || lLength > DEBUG_SERVER_MAX_BODY) {
        SDL_free(pszHeaders);
        RespondError(pReq, 413, "request body too large");
        return false;
    }
    pReq->lBodySize = static_cast<size_t>(lLength);
    pReq->pBody = static_cast<char *>(SDL_malloc(pReq->lBodySize + 1));
    const size_t lCopied = SDL_min(lBodyRead, pReq->lBodySize);
    SDL_memcpy(pReq->pBody, pBodyStart, lCopied);
    SDL_free(pszHeaders);
    size_t lHave = lCopied;
    while (lHave < pReq->lBodySize) {
        const int32 lGot = ReceiveSome(Sock, pReq->pBody + lHave, pReq->lBodySize - lHave);
        if (lGot <= 0)
            break;
        lHave += static_cast<size_t>(lGot);
    }
    pReq->pBody[lHave] = 0;
    if (lHave < pReq->lBodySize) {
        RespondError(pReq, 400, "incomplete request body");
        return false;
    }
    return true;
}

static const char *StatusText(int32 lStatus)
{
    switch (lStatus) {
    case 200:
        return "OK";
    case 202:
        return "Accepted";
    case 400:
        return "Bad Request";
    case 403:
        return "Forbidden";
    case 404:
        return "Not Found";
    case 405:
        return "Method Not Allowed";
    case 409:
        return "Conflict";
    case 413:
        return "Payload Too Large";
    case 503:
        return "Service Unavailable";
    case 504:
        return "Gateway Timeout";
    default:
        return "Internal Server Error";
    }
}

static void SendAll(debug_socket_t Sock, const char *pData, size_t lSize)
{
    while (lSize) {
        const int lChunk = static_cast<int>(SDL_min(lSize, static_cast<size_t>(1 << 20)));
        const int lSent = static_cast<int>(send(Sock, pData, lChunk, DEBUG_SEND_FLAGS));
        if (lSent <= 0)
            return;
        pData += lSent;
        lSize -= static_cast<size_t>(lSent);
    }
}

static void WriteResponse(debug_socket_t Sock, const SDebugRequest *pReq)
{
    char szHeader[512];
    const int32 lStatus = pReq->lStatus ? pReq->lStatus : 500;
    const int lHeaderSize = SDL_snprintf(szHeader, sizeof(szHeader),
        "HTTP/1.1 %d %s\r\nContent-Type: %s\r\nContent-Length: %u\r\nCache-Control: no-store\r\nConnection: close\r\n\r\n",
        static_cast<int>(lStatus), StatusText(lStatus), pReq->pszContentType ? pReq->pszContentType : "text/plain",
        static_cast<unsigned>(pReq->lResponseSize));
    SendAll(Sock, szHeader, static_cast<size_t>(lHeaderSize));
    if (pReq->pResponse)
        SendAll(Sock, pReq->pResponse, pReq->lResponseSize);
}

static const char *LogLevelName(SDL_LogPriority ePriority)
{
    switch (ePriority) {
    case SDL_LOG_PRIORITY_VERBOSE:
    case SDL_LOG_PRIORITY_TRACE:
        return "verbose";
    case SDL_LOG_PRIORITY_DEBUG:
        return "debug";
    case SDL_LOG_PRIORITY_WARN:
        return "warn";
    case SDL_LOG_PRIORITY_ERROR:
        return "error";
    case SDL_LOG_PRIORITY_CRITICAL:
        return "critical";
    default:
        return "info";
    }
}

static bool LogLineMatches(const SLogCaptureLine &Line, const char *pszContains)
{
    return !pszContains[0] || SDL_strcasestr(Line.szText, pszContains) != 0;
}

SModJson *DebugServerLogJson(int64 lSince, int64 lTail, int64 lLimit, const char *pszContains)
{
    const char *pszFilter = pszContains ? pszContains : "";
    lSince = SDL_max(lSince, static_cast<int64>(0));
    lLimit = SDL_clamp(lLimit, static_cast<int64>(1), static_cast<int64>(LOG_CAPTURE_LINES));
    SModJson *pLines = ModJsonNewArray();
    LogCaptureLock();
    const uint64 lFirst = LogCaptureDropped();
    const uint32 lCount = LogCaptureCount();
    uint32 lStart = static_cast<uint64>(lSince) > lFirst ? static_cast<uint32>(SDL_min(static_cast<uint64>(lSince) - lFirst, static_cast<uint64>(lCount))) : 0;
    int64 lSkip = 0;
    if (lTail > 0) {
        int64 lMatches = 0;
        for (uint32 i = lStart; i < lCount; i++)
            lMatches += LogLineMatches(LogCaptureLine(i), pszFilter) ? 1 : 0;
        lSkip = SDL_max(lMatches - lTail, static_cast<int64>(0));
    }
    int64 lSent = 0;
    uint64 lNext = lFirst + lCount;
    for (uint32 i = lStart; i < lCount; i++) {
        const SLogCaptureLine &Line = LogCaptureLine(i);
        if (!LogLineMatches(Line, pszFilter))
            continue;
        if (lSkip > 0) {
            lSkip--;
            continue;
        }
        if (lSent == lLimit) {
            lNext = lFirst + i;
            break;
        }
        SModJson *pLine = ModJsonNewObject();
        ModJsonObjectSet(pLine, "seq", ModJsonNewNumber(static_cast<double>(lFirst + i)));
        ModJsonObjectSet(pLine, "ms", ModJsonNewNumber(static_cast<double>(Line.lTicksMs)));
        ModJsonObjectSet(pLine, "level", ModJsonNewString(LogLevelName(Line.ePriority)));
        ModJsonObjectSet(pLine, "text", ModJsonNewString(Line.szText));
        ModJsonArrayPush(pLines, pLine);
        lSent++;
    }
    LogCaptureUnlock();
    SModJson *pOut = OkObject();
    ModJsonObjectSet(pOut, "next", ModJsonNewNumber(static_cast<double>(lNext)));
    ModJsonObjectSet(pOut, "lines", pLines);
    return pOut;
}

static void RespondLog(SDebugRequest *pReq)
{
    char szContains[256] = "";
    QueryValue(pReq->szQuery, "contains", szContains, sizeof(szContains));
    RespondJson(pReq, 200,
        DebugServerLogJson(QueryNumber(pReq->szQuery, "since", 0), QueryNumber(pReq->szQuery, "tail", 0),
            QueryNumber(pReq->szQuery, "limit", DEBUG_SERVER_LOG_LIMIT), szContains));
}

static bool PathIs(const SDebugRequest *pReq, const char *pszPath)
{
    return SDL_strcmp(pReq->szPath, pszPath) == 0;
}

static bool ServeOffThread(SDebugRequest *pReq)
{
    if (PathIs(pReq, "/") || PathIs(pReq, "/help")) {
        SetResponse(pReq, 200, "text/plain; charset=utf-8", SDL_strdup(s_szHelp), sizeof(s_szHelp) - 1);
        return true;
    }
    if (PathIs(pReq, "/log")) {
        RespondLog(pReq);
        return true;
    }
    if (PathIs(pReq, "/quit")) {
        SDL_Event Event;
        SDL_zero(Event);
        Event.type = SDL_EVENT_QUIT;
        SDL_PushEvent(&Event);
        RespondJson(pReq, 200, OkObject());
        return true;
    }
    return false;
}

static void RemoveQueued(SDebugRequest *pReq)
{
    int32 lKept = 0;
    for (int32 i = 0; i < s_lQueueCount; i++) {
        if (s_apQueue[i] != pReq)
            s_apQueue[lKept++] = s_apQueue[i];
    }
    s_lQueueCount = lKept;
}

static void RunOnMainThread(SDebugRequest *pReq)
{
    const int64 lTimeout = SDL_max(QueryNumber(pReq->szQuery, "timeout", DEBUG_SERVER_DEFAULT_TIMEOUT_S), static_cast<int64>(1));
    pReq->lDeadlineMs = SDL_GetTicks() + static_cast<uint64>(lTimeout) * 1000;
    SDL_LockMutex(s_pLock);
    if (!SDL_GetAtomicInt(&s_Running) || s_lQueueCount >= DEBUG_SERVER_MAX_CONNECTIONS) {
        SDL_UnlockMutex(s_pLock);
        RespondError(pReq, 503, "the debug server is shutting down");
        return;
    }
    pReq->eState = DEBUG_REQUEST_QUEUED;
    s_apQueue[s_lQueueCount++] = pReq;
    while (pReq->eState != DEBUG_REQUEST_DONE) {
        SDL_WaitConditionTimeout(s_pDone, s_pLock, 250);
        if (pReq->eState == DEBUG_REQUEST_QUEUED && SDL_GetTicks() > pReq->lDeadlineMs) {
            RemoveQueued(pReq);
            pReq->eState = DEBUG_REQUEST_DONE;
            RespondError(pReq, 504, "the game loop did not take the request before the timeout");
        }
    }
    SDL_UnlockMutex(s_pLock);
}

static void RespondRpc(SDebugRequest *pReq, const SModJson *pId, const char *pszKey, SModJson *pValue)
{
    SModJson *pOut = ModJsonNewObject();
    ModJsonObjectSet(pOut, "jsonrpc", ModJsonNewString("2.0"));
    ModJsonObjectSet(pOut, "id", pId ? ModJsonClone(pId) : ModJsonNewNull());
    ModJsonObjectSet(pOut, pszKey, pValue);
    RespondJson(pReq, 200, pOut);
}

static void RespondRpcError(SDebugRequest *pReq, const SModJson *pId, int32 lCode, const char *pszMessage)
{
    SModJson *pError = ModJsonNewObject();
    ModJsonObjectSet(pError, "code", ModJsonNewNumber(lCode));
    ModJsonObjectSet(pError, "message", ModJsonNewString(pszMessage));
    RespondRpc(pReq, pId, "error", pError);
}

static void CallMcpTool(SDebugRequest *pReq, const SModJson *pId, const SModJson *pParams)
{
    SDebugRequest Call;
    SDL_zero(Call);
    SDL_strlcpy(Call.szMethod, "POST", sizeof(Call.szMethod));
    const char *pszError = DebugMcpBuildCall(pParams, Call.szPath, sizeof(Call.szPath), Call.szQuery, sizeof(Call.szQuery), &Call.pBody);
    if (pszError) {
        RespondRpcError(pReq, pId, -32602, pszError);
        return;
    }
    Call.lBodySize = Call.pBody ? SDL_strlen(Call.pBody) : 0;
    if (!ServeOffThread(&Call))
        RunOnMainThread(&Call);
    RespondRpc(pReq, pId, "result", DebugMcpCallResult(Call.lStatus, Call.pszContentType, Call.pResponse, Call.lResponseSize));
    SDL_free(Call.pBody);
    SDL_free(Call.pResponse);
}

static void ServeMcp(SDebugRequest *pReq)
{
    if (SDL_strcmp(pReq->szMethod, "POST") != 0) {
        RespondError(pReq, 405, "POST JSON-RPC messages to /mcp; the server sends no event stream");
        return;
    }
    SModJson *pMessage = ModJsonParse(pReq->pBody, pReq->lBodySize);
    if (!pMessage || pMessage->eType != MOD_JSON_OBJECT) {
        RespondRpcError(pReq, 0, -32700, "send one JSON-RPC message as a JSON object");
        ModJsonFree(pMessage);
        return;
    }
    const SModJson *pId = ModJsonGet(pMessage, "id");
    const char *pszMethod = ModJsonString(pMessage, "method", "");
    const SModJson *pParams = ModJsonGet(pMessage, "params");
    if (!pId || !pszMethod[0])
        SetResponse(pReq, 202, "text/plain", 0, 0);
    else if (SDL_strcmp(pszMethod, "initialize") == 0)
        RespondRpc(pReq, pId, "result", DebugMcpInitializeResult(pParams));
    else if (SDL_strcmp(pszMethod, "ping") == 0)
        RespondRpc(pReq, pId, "result", ModJsonNewObject());
    else if (SDL_strcmp(pszMethod, "tools/list") == 0)
        RespondRpc(pReq, pId, "result", DebugMcpToolsResult());
    else if (SDL_strcmp(pszMethod, "tools/call") == 0)
        CallMcpTool(pReq, pId, pParams);
    else
        RespondRpcError(pReq, pId, -32601, "method not found");
    ModJsonFree(pMessage);
}

static int SDLCALL ConnectionThread(void *pData)
{
    const debug_socket_t Sock = static_cast<debug_socket_t>(reinterpret_cast<uintptr_t>(pData));
    SDebugRequest Req;
    SDL_zero(Req);
    const bool bRead = ReadRequest(Sock, &Req);
    if (bRead && PathIs(&Req, "/mcp"))
        ServeMcp(&Req);
    else if (bRead && !ServeOffThread(&Req))
        RunOnMainThread(&Req);
    WriteResponse(Sock, &Req);
    CloseSocket(Sock);
    SDL_free(Req.pBody);
    SDL_free(Req.pResponse);
    SDL_AddAtomicInt(&s_Connections, -1);
    return 0;
}

static int SDLCALL AcceptThread(void *)
{
    while (SDL_GetAtomicInt(&s_Running)) {
        fd_set Readable;
        FD_ZERO(&Readable);
        FD_SET(s_ListenSocket, &Readable);
        timeval Wait;
        Wait.tv_sec = 0;
        Wait.tv_usec = 250000;
        if (select(static_cast<int>(s_ListenSocket) + 1, &Readable, 0, 0, &Wait) <= 0)
            continue;
        const debug_socket_t Sock = accept(s_ListenSocket, 0, 0);
        if (Sock == DEBUG_INVALID_SOCKET)
            continue;
        if (SDL_AddAtomicInt(&s_Connections, 1) >= DEBUG_SERVER_MAX_CONNECTIONS) {
            SDL_AddAtomicInt(&s_Connections, -1);
            CloseSocket(Sock);
            continue;
        }
        PrepareSocket(Sock);
        SDL_Thread *pThread = SDL_CreateThread(ConnectionThread, "debugserver", reinterpret_cast<void *>(static_cast<uintptr_t>(Sock)));
        if (!pThread) {
            SDL_AddAtomicInt(&s_Connections, -1);
            CloseSocket(Sock);
            continue;
        }
        SDL_DetachThread(pThread);
    }
    return 0;
}

SModJson *DebugServerStatusJson(bool bGame)
{
    SModJson *pOut = OkObject();
    ModJsonObjectSet(pOut, "context", ModJsonNewString(bGame ? "game" : "launcher"));
    if (!bGame)
        return pOut;
    const char *pszScene = g_pEngineData ? g_pEngineData->GetSceneName() : "";
    const bool bLoaded = g_pEngineData && g_pEngineData->m_pScene && g_pEngineData->m_pScene->m_Loaded;
    const float fFrameMs = DebugStatsAverageFrameMs(DEBUG_SERVER_STATS_FRAMES);
    ModJsonObjectSet(pOut, "frame", ModJsonNewNumber(s_lFrame));
    ModJsonObjectSet(pOut, "paused", ModJsonNewBool(s_bPaused));
    ModJsonObjectSet(pOut, "step_frames_left", ModJsonNewNumber(s_lStepFrames));
    ModJsonObjectSet(pOut, "scene", ModJsonNewString(pszScene ? pszScene : ""));
    ModJsonObjectSet(pOut, "scene_loaded", ModJsonNewBool(bLoaded));
    ModJsonObjectSet(pOut, "gameplay", ModJsonNewBool(bLoaded && IsGameplayScene(pszScene)));
    ModJsonObjectSet(pOut, "engine_paused", ModJsonNewBool(g_pEngineData && g_pEngineData->IsPaused()));
    ModJsonObjectSet(pOut, "input_tick", ModJsonNewNumber(InputScriptTick()));
    ModJsonObjectSet(pOut, "fps", ModJsonNewNumber(fFrameMs > 0.0f ? 1000.0 / fFrameMs : 0.0));
    return pOut;
}

static void RespondConfig(SDebugRequest *pReq)
{
    char *pszConfig = SettingsSerializeJson(true);
    if (!pszConfig) {
        RespondError(pReq, 500, "the configuration could not be serialized");
        return;
    }
    SetResponse(pReq, 200, "application/json", pszConfig, SDL_strlen(pszConfig));
}

SModJson *DebugServerTracesJson()
{
    SModJson *pTraces = ModJsonNewArray();
    for (int32 i = 0; i < TRACE_COUNT; i++) {
        const char *pszEnv = TraceEnvNameSDL(i);
        const char *pszValue = SDL_getenv(pszEnv);
        SModJson *pTrace = ModJsonNewObject();
        ModJsonObjectSet(pTrace, "name", ModJsonNewString(pszEnv + SDL_strlen("OPENBLOOD_TRACE_")));
        ModJsonObjectSet(pTrace, "env", ModJsonNewString(pszEnv));
        if (pszValue)
            ModJsonObjectSet(pTrace, "value", ModJsonNewString(pszValue));
        ModJsonArrayPush(pTraces, pTrace);
    }
    SModJson *pOut = OkObject();
    ModJsonObjectSet(pOut, "traces", pTraces);
    return pOut;
}

static void RespondTrace(SDebugRequest *pReq)
{
    char szName[64];
    char szValue[64];
    if (QueryValue(pReq->szQuery, "name", szName, sizeof(szName)) && szName[0]) {
        const int32 lTrace = TraceFindSDL(szName);
        if (lTrace < 0) {
            RespondError(pReq, 400, "no trace by that name switches at runtime; /trace lists them");
            return;
        }
        if (!QueryValue(pReq->szQuery, "value", szValue, sizeof(szValue)) || !szValue[0])
            SDL_strlcpy(szValue, "1", sizeof(szValue));
        TraceSetSDL(lTrace, szValue);
    }
    RespondJson(pReq, 200, DebugServerTracesJson());
}

static void RespondLua(SDebugRequest *pReq)
{
    if (!pReq->lBodySize) {
        RespondError(pReq, 400, "send the Lua code as the request body");
        return;
    }
    SModJson *pResult = ModRuntimeEval(pReq->pBody, pReq->lBodySize);
    if (ModJsonBool(pResult, "pending", false)) {
        pReq->eWait = DEBUG_WAIT_TASK;
        pReq->lTaskId = static_cast<uint32>(ModJsonNumber(pResult, "task", 0));
        ModJsonFree(pResult);
        return;
    }
    RespondJson(pReq, ModJsonBool(pResult, "ok", false) ? 200 : 400, pResult);
}

bool DebugServerSaveScreenshot(const char *pszPath, char *pszWritten, size_t lWrittenSize)
{
    char szPath[USER_FILE_MAX_PATH];
    if (pszPath && pszPath[0])
        SDL_strlcpy(szPath, pszPath, sizeof(szPath));
    else
        UserFilePath("debugserver/screenshot.png", szPath);
    UserFileMakeParent(szPath);
    SDL_strlcpy(pszWritten, szPath, lWrittenSize);
    return RenderSavePictureSDL(szPath);
}

static void RespondScreenshot(SDebugRequest *pReq)
{
    char szRequested[USER_FILE_MAX_PATH] = "";
    const bool bToFile = QueryValue(pReq->szQuery, "path", szRequested, sizeof(szRequested)) && szRequested[0];
    char szPath[USER_FILE_MAX_PATH];
    if (!DebugServerSaveScreenshot(szRequested, szPath, sizeof(szPath))) {
        RespondError(pReq, 500, "no picture to capture");
        return;
    }
    if (bToFile) {
        SModJson *pOut = OkObject();
        ModJsonObjectSet(pOut, "path", ModJsonNewString(szPath));
        RespondJson(pReq, 200, pOut);
        return;
    }
    size_t lSize = 0;
    char *pPng = static_cast<char *>(SDL_LoadFile(szPath, &lSize));
    if (!pPng) {
        RespondError(pReq, 500, SDL_GetError());
        return;
    }
    SetResponse(pReq, 200, "image/png", pPng, lSize);
}

static void RespondInput(SDebugRequest *pReq)
{
    if (QueryNumber(pReq->szQuery, "clear", 0))
        InputScriptClear();
    const int32 lAdded = pReq->lBodySize ? InputScriptAdd(pReq->pBody) : 0;
    if (lAdded < 0) {
        RespondError(pReq, 409, "the input script is full; wait for queued lines to finish or send clear=1");
        return;
    }
    if (!lAdded && pReq->lBodySize) {
        RespondError(pReq, 400, "no valid input script lines (<from> <to> <name> [value period pulse])");
        return;
    }
    SModJson *pOut = OkObject();
    ModJsonObjectSet(pOut, "added", ModJsonNewNumber(lAdded));
    ModJsonObjectSet(pOut, "tick", ModJsonNewNumber(InputScriptTick()));
    RespondJson(pReq, 200, pOut);
}

SModJson *DebugServerStatsJson(int64 lFrameCount)
{
    const uint32 lFrames = static_cast<uint32>(SDL_clamp(lFrameCount, static_cast<int64>(1), static_cast<int64>(DEBUG_STATS_SAMPLES)));
    SModJson *pOut = OkObject();
    ModJsonObjectSet(pOut, "samples", ModJsonNewNumber(DebugStatsCount()));
    ModJsonObjectSet(pOut, "average_frame_ms", ModJsonNewNumber(DebugStatsAverageFrameMs(lFrames)));
    ModJsonObjectSet(pOut, "slowest_frame_ms", ModJsonNewNumber(DebugStatsSlowestFrameMs(lFrames)));
    if (DebugStatsCount()) {
        const SDebugFrameStats &Last = DebugStatsAt(0);
        SModJson *pLast = ModJsonNewObject();
        ModJsonObjectSet(pLast, "frame_ms", ModJsonNewNumber(Last.fFrameMs));
        ModJsonObjectSet(pLast, "main_loop_ms", ModJsonNewNumber(Last.fMainLoopMs));
        ModJsonObjectSet(pLast, "update_ms", ModJsonNewNumber(Last.fBetweenMs));
        ModJsonObjectSet(pLast, "render_ms", ModJsonNewNumber(Last.fRenderMs));
        ModJsonObjectSet(pLast, "wait_ms", ModJsonNewNumber(Last.fWaitMs));
        ModJsonObjectSet(pLast, "swapchain_ms", ModJsonNewNumber(Last.fSwapchainMs));
        ModJsonObjectSet(pLast, "overlay_ms", ModJsonNewNumber(Last.fOverlayMs));
        ModJsonObjectSet(pLast, "draw_calls", ModJsonNewNumber(Last.lDrawCalls));
        ModJsonObjectSet(pLast, "vertices", ModJsonNewNumber(Last.lVertices));
        ModJsonObjectSet(pLast, "passes", ModJsonNewNumber(Last.lPasses));
        ModJsonObjectSet(pLast, "textures", ModJsonNewNumber(Last.lTextures));
        ModJsonObjectSet(pLast, "meshes", ModJsonNewNumber(Last.lMeshes));
        ModJsonObjectSet(pLast, "script_calls", ModJsonNewNumber(Last.lScriptCalls));
        ModJsonObjectSet(pLast, "heap_free", ModJsonNewNumber(Last.lHeapFree));
        ModJsonObjectSet(pLast, "heap_total", ModJsonNewNumber(Last.lHeapTotal));
        ModJsonObjectSet(pOut, "last", pLast);
    }
    return pOut;
}

SModJson *DebugServerStatesJson()
{
    static SDebugSaveState s_aStates[DEBUG_STATE_MAX];
    const uint32 lCount = DebugStateEnumerate(s_aStates, DEBUG_STATE_MAX);
    SModJson *pStates = ModJsonNewArray();
    for (uint32 i = 0; i < lCount; i++) {
        SModJson *pState = ModJsonNewObject();
        ModJsonObjectSet(pState, "name", ModJsonNewString(s_aStates[i].szName));
        ModJsonObjectSet(pState, "label", ModJsonNewString(s_aStates[i].szLabel));
        ModJsonObjectSet(pState, "scene", ModJsonNewString(s_aStates[i].szScene));
        ModJsonObjectSet(pState, "frame", ModJsonNewNumber(s_aStates[i].lFrame));
        ModJsonArrayPush(pStates, pState);
    }
    SModJson *pOut = OkObject();
    ModJsonObjectSet(pOut, "states", pStates);
    return pOut;
}

static void QueueDebugAction(SDebugRequest *pReq, EDebugActionType eType)
{
    char szName[256];
    if (!QueryValue(pReq->szQuery, "name", szName, sizeof(szName)) || !szName[0]) {
        RespondError(pReq, 400, "name=<...> is required");
        return;
    }
    DebugUiQueueAction(eType, szName);
    SModJson *pOut = OkObject();
    ModJsonObjectSet(pOut, "queued", ModJsonNewString(szName));
    ModJsonObjectSet(pOut, "applies", ModJsonNewString("at the start of the next frame; see /log"));
    RespondJson(pReq, 200, pOut);
}

static bool Holding()
{
    return s_bPaused && !s_lStepFrames;
}

static void StartWait(SDebugRequest *pReq)
{
    if (Holding()) {
        RespondError(pReq, 409, "the game is paused; use /step or /resume");
        return;
    }
    if (pReq->lBodySize) {
        pReq->eWait = DEBUG_WAIT_CONDITION;
        return;
    }
    pReq->eWait = DEBUG_WAIT_FRAMES;
    pReq->lUntilFrame = s_lFrame + static_cast<uint32>(SDL_max(QueryNumber(pReq->szQuery, "frames", 1), static_cast<int64>(0)));
}

static void StartStep(SDebugRequest *pReq)
{
    pReq->eWait = DEBUG_WAIT_FRAMES;
    pReq->lUntilFrame = DebugServerStep(static_cast<uint32>(SDL_max(QueryNumber(pReq->szQuery, "frames", 1), static_cast<int64>(1))));
}

static void Handle(SDebugRequest *pReq, bool bGame)
{
    if (PathIs(pReq, "/status")) {
        RespondJson(pReq, 200, DebugServerStatusJson(bGame));
        return;
    }
    if (PathIs(pReq, "/config")) {
        RespondConfig(pReq);
        return;
    }
    if (PathIs(pReq, "/memory")) {
        RespondJson(pReq, 200, ModRuntimeMemoryJson());
        return;
    }
    if (PathIs(pReq, "/trace")) {
        RespondTrace(pReq);
        return;
    }
    const bool bKnown = PathIs(pReq, "/lua") || PathIs(pReq, "/screenshot") || PathIs(pReq, "/input") || PathIs(pReq, "/pause") ||
        PathIs(pReq, "/resume") || PathIs(pReq, "/step") || PathIs(pReq, "/wait") || PathIs(pReq, "/stats") || PathIs(pReq, "/states") ||
        PathIs(pReq, "/state/save") || PathIs(pReq, "/state/load") || PathIs(pReq, "/state/delete") || PathIs(pReq, "/scene/load");
    if (!bKnown) {
        RespondError(pReq, 404, "unknown endpoint; GET / lists them");
        return;
    }
    if (!bGame) {
        RespondError(pReq, 409, "the game is not running (the launcher is open)");
        return;
    }
    if (PathIs(pReq, "/lua"))
        RespondLua(pReq);
    else if (PathIs(pReq, "/screenshot"))
        RespondScreenshot(pReq);
    else if (PathIs(pReq, "/input"))
        RespondInput(pReq);
    else if (PathIs(pReq, "/stats"))
        RespondJson(pReq, 200, DebugServerStatsJson(QueryNumber(pReq->szQuery, "frames", DEBUG_SERVER_STATS_FRAMES)));
    else if (PathIs(pReq, "/states"))
        RespondJson(pReq, 200, DebugServerStatesJson());
    else if (PathIs(pReq, "/state/save"))
        QueueDebugAction(pReq, DEBUG_ACTION_SAVE_STATE);
    else if (PathIs(pReq, "/state/load"))
        QueueDebugAction(pReq, DEBUG_ACTION_LOAD_STATE);
    else if (PathIs(pReq, "/state/delete"))
        QueueDebugAction(pReq, DEBUG_ACTION_DELETE_STATE);
    else if (PathIs(pReq, "/scene/load"))
        QueueDebugAction(pReq, DEBUG_ACTION_LOAD_SCENE);
    else if (PathIs(pReq, "/wait"))
        StartWait(pReq);
    else if (PathIs(pReq, "/step"))
        StartStep(pReq);
    else {
        DebugServerSetPaused(PathIs(pReq, "/pause"));
        RespondJson(pReq, 200, DebugServerStatusJson(true));
    }
}

static bool ConditionMet(SDebugRequest *pReq)
{
    SModJson *pResult = ModRuntimeEval(pReq->pBody, pReq->lBodySize);
    if (ModJsonBool(pResult, "pending", false)) {
        ModRuntimeTaskCancel(static_cast<uint32>(ModJsonNumber(pResult, "task", 0)));
        ModJsonFree(pResult);
        RespondError(pReq, 400, "a /wait condition cannot wait; send the script to /lua instead");
        return true;
    }
    if (!ModJsonBool(pResult, "ok", false)) {
        RespondJson(pReq, 400, pResult);
        return true;
    }
    const SModJson *pResults = ModJsonGet(pResult, "results");
    const SModJson *pFirst = pResults && pResults->lCount ? pResults->ppItems[0] : 0;
    const bool bMet = pFirst && pFirst->eType != MOD_JSON_NULL && !(pFirst->eType == MOD_JSON_BOOL && !pFirst->bValue);
    if (!bMet) {
        ModJsonFree(pResult);
        return false;
    }
    SModJson *pOut = DebugServerStatusJson(true);
    ModJsonObjectSet(pOut, "results", ModJsonClone(pResults));
    ModJsonFree(pResult);
    RespondJson(pReq, 200, pOut);
    return true;
}

static bool TaskFinished(SDebugRequest *pReq)
{
    SModJson *pResult = ModRuntimeTaskResult(pReq->lTaskId);
    if (!pResult)
        return false;
    RespondJson(pReq, ModJsonBool(pResult, "ok", false) ? 200 : 400, pResult);
    return true;
}

static bool WaitFinished(SDebugRequest *pReq, bool bGame)
{
    if (!bGame) {
        if (pReq->eWait == DEBUG_WAIT_TASK)
            ModRuntimeTaskCancel(pReq->lTaskId);
        RespondError(pReq, 409, "the game ended before the wait finished");
        return true;
    }
    if (pReq->eWait == DEBUG_WAIT_TASK && TaskFinished(pReq))
        return true;
    if (pReq->eWait == DEBUG_WAIT_CONDITION && ConditionMet(pReq))
        return true;
    if (pReq->eWait == DEBUG_WAIT_FRAMES && s_lFrame >= pReq->lUntilFrame) {
        RespondJson(pReq, 200, DebugServerStatusJson(true));
        return true;
    }
    if (SDL_GetTicks() > pReq->lDeadlineMs) {
        if (pReq->eWait == DEBUG_WAIT_TASK)
            ModRuntimeTaskCancel(pReq->lTaskId);
        RespondError(pReq, 504, pReq->eWait == DEBUG_WAIT_TASK ? "timed out; the task was cancelled" : "timed out");
        return true;
    }
    return false;
}

static void Complete(SDebugRequest *pReq)
{
    SDL_LockMutex(s_pLock);
    pReq->eState = DEBUG_REQUEST_DONE;
    SDL_BroadcastCondition(s_pDone);
    SDL_UnlockMutex(s_pLock);
}

static void RunRequests(bool bGame)
{
    SDebugRequest *apTaken[DEBUG_SERVER_MAX_CONNECTIONS];
    SDL_LockMutex(s_pLock);
    const int32 lTaken = s_lQueueCount;
    for (int32 i = 0; i < lTaken; i++) {
        apTaken[i] = s_apQueue[i];
        apTaken[i]->eState = DEBUG_REQUEST_TAKEN;
    }
    s_lQueueCount = 0;
    SDL_UnlockMutex(s_pLock);
    for (int32 i = 0; i < lTaken; i++) {
        Handle(apTaken[i], bGame);
        if (apTaken[i]->eWait == DEBUG_WAIT_NONE)
            Complete(apTaken[i]);
        else
            s_apWaiting[s_lWaitingCount++] = apTaken[i];
    }
    int32 lKept = 0;
    for (int32 i = 0; i < s_lWaitingCount; i++) {
        if (WaitFinished(s_apWaiting[i], bGame))
            Complete(s_apWaiting[i]);
        else
            s_apWaiting[lKept++] = s_apWaiting[i];
    }
    s_lWaitingCount = lKept;
}

bool DebugServerStart()
{
    const char *pszPort = SDL_getenv("OPENBLOOD_DEBUG_SERVER");
    if (!pszPort || !pszPort[0] || s_pAcceptThread)
        return false;
    char *pEnd = 0;
    const long lPort = SDL_strtol(pszPort, &pEnd, 10);
    if (*pEnd || lPort < 0 || lPort > 65535) {
        SDL_Log("debug server: \"%s\" is not a port number", pszPort);
        return false;
    }
#if defined(_WIN32)
    WSADATA Data;
    if (WSAStartup(MAKEWORD(2, 2), &Data) != 0) {
        SDL_Log("debug server: WSAStartup failed");
        return false;
    }
#endif
    s_ListenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (s_ListenSocket == DEBUG_INVALID_SOCKET) {
        SDL_Log("debug server: cannot create a socket");
        return false;
    }
#if !defined(_WIN32)
    int lReuse = 1;
    setsockopt(s_ListenSocket, SOL_SOCKET, SO_REUSEADDR, &lReuse, sizeof(lReuse));
#endif
    sockaddr_in Address;
    SDL_zero(Address);
    Address.sin_family = AF_INET;
    Address.sin_port = htons(static_cast<uint16>(lPort));
    Address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (bind(s_ListenSocket, reinterpret_cast<sockaddr *>(&Address), sizeof(Address)) != 0 || listen(s_ListenSocket, 16) != 0) {
        SDL_Log("debug server: cannot listen on 127.0.0.1:%ld (is another game using the port?)", lPort);
        CloseSocket(s_ListenSocket);
        s_ListenSocket = DEBUG_INVALID_SOCKET;
        return false;
    }
    socklen_t lAddressSize = sizeof(Address);
    getsockname(s_ListenSocket, reinterpret_cast<sockaddr *>(&Address), &lAddressSize);
    if (!s_pLock)
        s_pLock = SDL_CreateMutex();
    if (!s_pDone)
        s_pDone = SDL_CreateCondition();
    SDL_SetAtomicInt(&s_Running, 1);
    s_pAcceptThread = SDL_CreateThread(AcceptThread, "debugserver-accept", 0);
    if (!s_pAcceptThread) {
        SDL_SetAtomicInt(&s_Running, 0);
        CloseSocket(s_ListenSocket);
        s_ListenSocket = DEBUG_INVALID_SOCKET;
        return false;
    }
    SDL_Log("debug server: listening on http://127.0.0.1:%u/", static_cast<unsigned>(ntohs(Address.sin_port)));
    return true;
}

void DebugServerStop()
{
    if (!s_pAcceptThread)
        return;
    SDL_SetAtomicInt(&s_Running, 0);
    SDL_WaitThread(s_pAcceptThread, 0);
    s_pAcceptThread = 0;
    CloseSocket(s_ListenSocket);
    s_ListenSocket = DEBUG_INVALID_SOCKET;
    SDL_LockMutex(s_pLock);
    for (int32 i = 0; i < s_lQueueCount; i++) {
        RespondError(s_apQueue[i], 503, "the game is quitting");
        s_apQueue[i]->eState = DEBUG_REQUEST_DONE;
    }
    s_lQueueCount = 0;
    for (int32 i = 0; i < s_lWaitingCount; i++) {
        RespondError(s_apWaiting[i], 503, "the game is quitting");
        s_apWaiting[i]->eState = DEBUG_REQUEST_DONE;
    }
    s_lWaitingCount = 0;
    SDL_BroadcastCondition(s_pDone);
    SDL_UnlockMutex(s_pLock);
}

bool DebugServerHoldFrame()
{
    if (s_bFrameReleased) {
        s_lFrame++;
        s_bFrameReleased = false;
    }
    ModRuntimeTasksFrame();
    if (s_pAcceptThread)
        RunRequests(true);
    if (Holding()) {
        SDL_Delay(2);
        return true;
    }
    if (s_lStepFrames)
        s_lStepFrames--;
    s_bFrameReleased = true;
    return false;
}

bool DebugServerRunning()
{
    return s_pAcceptThread != 0;
}

uint32 DebugServerFrame()
{
    return s_lFrame;
}

bool DebugServerPaused()
{
    return s_bPaused;
}

bool DebugFreezeAi()
{
    return s_bFreezeAi;
}

void DebugSetFreezeAi(bool bFreeze)
{
    s_bFreezeAi = bFreeze;
}

void DebugServerSetPaused(bool bPaused)
{
    s_bPaused = bPaused && s_pAcceptThread;
    s_lStepFrames = 0;
}

uint32 DebugServerStep(uint32 lFrames)
{
    if (!s_pAcceptThread)
        return s_lFrame;
    s_bPaused = true;
    s_lStepFrames += lFrames;
    return s_lFrame + s_lStepFrames;
}

void DebugServerLauncherFrame()
{
    if (!s_pAcceptThread)
        return;
    s_bPaused = false;
    s_lStepFrames = 0;
    RunRequests(false);
}
