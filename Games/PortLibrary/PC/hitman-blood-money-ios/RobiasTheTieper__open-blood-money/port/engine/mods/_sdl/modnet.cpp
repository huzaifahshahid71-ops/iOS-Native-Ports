#include "engine/mods/_sdl/modnet.h"
#include "engine/mods/_sdl/modmanager.h"
#include "engine/system/_sdl/settingssdl.h"
#include <SDL3/SDL.h>

#if defined(_WIN32)
#include <winsock2.h>
#include <ws2tcpip.h>
#include <mstcpip.h>
typedef SOCKET mod_socket_t;
static const mod_socket_t MOD_INVALID_SOCKET = INVALID_SOCKET;
#if !defined(SIO_UDP_CONNRESET)
#define SIO_UDP_CONNRESET _WSAIOW(IOC_VENDOR, 12)
#endif
#else
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
typedef int mod_socket_t;
static const mod_socket_t MOD_INVALID_SOCKET = -1;
#endif

enum {
    // Datagrams dropped per ModNetRecv call (from a disallowed source, longer
    // than MOD_NET_MAX_PACKET, or empty) before it gives up for this frame.
    MOD_NET_MAX_DROPS_PER_RECV = 32
};

struct SModNetSocket {
    char szModId[64];
    mod_socket_t Sock;
    uint16 lPort;
};

static SModNetSocket s_aSockets[MOD_NET_MAX_SOCKETS];
static bool s_bTableInit = false;
#if defined(_WIN32)
static bool s_bWsaInit = false;
#endif

static void InitTable()
{
    if (s_bTableInit)
        return;
    for (int32 i = 0; i < MOD_NET_MAX_SOCKETS; i++) {
        s_aSockets[i].szModId[0] = 0;
        s_aSockets[i].Sock = MOD_INVALID_SOCKET;
        s_aSockets[i].lPort = 0;
    }
    s_bTableInit = true;
}

static void CloseSocket(mod_socket_t Sock)
{
#if defined(_WIN32)
    closesocket(Sock);
#else
    close(Sock);
#endif
}

static SModNetSocket *FindSocket(const char *pszModId)
{
    InitTable();
    if (!pszModId || !pszModId[0])
        return 0;
    for (int32 i = 0; i < MOD_NET_MAX_SOCKETS; i++) {
        if (s_aSockets[i].Sock != MOD_INVALID_SOCKET && SDL_strcmp(s_aSockets[i].szModId, pszModId) == 0)
            return &s_aSockets[i];
    }
    return 0;
}

// Loopback, private (RFC 1918) and link-local IPv4 addresses, in host order.
static bool IsLocalNetworkAddress(uint32 lAddr)
{
    const uint32 lA = lAddr >> 24;
    const uint32 lB = (lAddr >> 16) & 0xff;
    return lA == 127 || lA == 10 || (lA == 172 && lB >= 16 && lB <= 31) || (lA == 192 && lB == 168) ||
        (lA == 169 && lB == 254);
}

// A numeric IPv4 address or "localhost", never a DNS lookup.
static bool ResolveLocalHost(const char *pszHost, in_addr *pOut)
{
    if (!pszHost || !pszHost[0])
        return false;
    if (SDL_strcasecmp(pszHost, "localhost") == 0) {
        pOut->s_addr = htonl(INADDR_LOOPBACK);
        return true;
    }
    addrinfo Hints;
    SDL_zero(Hints);
    Hints.ai_family = AF_INET;
    Hints.ai_socktype = SOCK_DGRAM;
    Hints.ai_flags = AI_NUMERICHOST;
    addrinfo *pRes = 0;
    if (getaddrinfo(pszHost, 0, &Hints, &pRes) != 0 || !pRes)
        return false;
    bool bOk = false;
    if (pRes->ai_family == AF_INET && pRes->ai_addr) {
        *pOut = reinterpret_cast<const sockaddr_in *>(pRes->ai_addr)->sin_addr;
        bOk = IsLocalNetworkAddress(ntohl(pOut->s_addr));
    }
    freeaddrinfo(pRes);
    return bOk;
}

bool ModNetAllowed()
{
    const char *pszEnv = SDL_getenv("OPENBLOOD_ALLOW_NET");
    if (pszEnv && pszEnv[0] && SDL_strcmp(pszEnv, "0") != 0)
        return true;
    return Settings().bAllowModNetworking;
}

bool ModNetOpen(const char *pszModId, uint16 lBindPort)
{
    if (!ModNetAllowed()) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "mod net: blocked (enable 'Allow Mod Networking' in Launcher MODS to allow UDP)");
        return false;
    }
    if (!ModIdIsValid(pszModId))
        return false;
    ModNetClose(pszModId);
    SModNetSocket *pSlot = 0;
    for (int32 i = 0; i < MOD_NET_MAX_SOCKETS; i++) {
        if (s_aSockets[i].Sock == MOD_INVALID_SOCKET) {
            if (!pSlot)
                pSlot = &s_aSockets[i];
        } else if (lBindPort && s_aSockets[i].lPort == lBindPort) {
            SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "mod net: %s cannot open UDP port %u, %s holds it", pszModId,
                static_cast<unsigned>(lBindPort), s_aSockets[i].szModId);
            return false;
        }
    }
    if (!pSlot) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "mod net: %s cannot open a socket, %d are already open", pszModId,
            static_cast<int>(MOD_NET_MAX_SOCKETS));
        return false;
    }
#if defined(_WIN32)
    if (!s_bWsaInit) {
        WSADATA Wsa;
        if (WSAStartup(MAKEWORD(2, 2), &Wsa) != 0)
            return false;
        s_bWsaInit = true;
    }
#endif
    mod_socket_t Sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (Sock == MOD_INVALID_SOCKET)
        return false;
    // No SO_REUSEADDR: with it a second socket (another mod, or another
    // program) could bind the same port and take this one's datagrams.
#if defined(_WIN32)
    int lExclusive = 1;
    setsockopt(Sock, SOL_SOCKET, SO_EXCLUSIVEADDRUSE, reinterpret_cast<const char *>(&lExclusive), sizeof(lExclusive));
    u_long lNonBlock = 1;
    ioctlsocket(Sock, FIONBIO, &lNonBlock);
    // Without this, a datagram sent to a peer that has gone (an ICMP port
    // unreachable) makes the next recvfrom fail with WSAECONNRESET. A mod that
    // sends to every peer each frame and polls until nil would then never
    // read the live peers' datagrams while one peer is gone.
    BOOL bReportReset = FALSE;
    DWORD lReturned = 0;
    WSAIoctl(Sock, SIO_UDP_CONNRESET, &bReportReset, sizeof(bReportReset), 0, 0, &lReturned, 0, 0);
#else
    int lFlags = fcntl(Sock, F_GETFL, 0);
    if (lFlags >= 0)
        fcntl(Sock, F_SETFL, lFlags | O_NONBLOCK);
#endif
    sockaddr_in Addr;
    SDL_zero(Addr);
    Addr.sin_family = AF_INET;
    // INADDR_ANY, not loopback: LAN co-op and ghost races need peers on other
    // machines to reach the socket. What it accepts is limited instead:
    // ModNetRecv drops datagrams whose source is not loopback, private or
    // link-local, and ModNetSend only sends to such addresses.
    Addr.sin_addr.s_addr = htonl(INADDR_ANY);
    Addr.sin_port = htons(lBindPort);
    if (bind(Sock, reinterpret_cast<const sockaddr *>(&Addr), sizeof(Addr)) != 0) {
        CloseSocket(Sock);
        return false;
    }
    sockaddr_in Bound;
    SDL_zero(Bound);
#if defined(_WIN32)
    int lBoundLen = sizeof(Bound);
#else
    socklen_t lBoundLen = sizeof(Bound);
#endif
    uint16 lPort = lBindPort;
    if (getsockname(Sock, reinterpret_cast<sockaddr *>(&Bound), &lBoundLen) == 0)
        lPort = ntohs(Bound.sin_port);
    SDL_strlcpy(pSlot->szModId, pszModId, sizeof(pSlot->szModId));
    pSlot->Sock = Sock;
    pSlot->lPort = lPort;
    SDL_Log("mod net: %s opened UDP socket on port %u", pszModId, static_cast<unsigned>(lPort));
    return true;
}

void ModNetClose(const char *pszModId)
{
    InitTable();
    for (int32 i = 0; i < MOD_NET_MAX_SOCKETS; i++) {
        SModNetSocket &S = s_aSockets[i];
        if (S.Sock == MOD_INVALID_SOCKET)
            continue;
        if (pszModId && SDL_strcmp(S.szModId, pszModId) != 0)
            continue;
        CloseSocket(S.Sock);
        S.Sock = MOD_INVALID_SOCKET;
        S.szModId[0] = 0;
        S.lPort = 0;
    }
}

bool ModNetSend(const char *pszModId, const char *pszHost, uint16 lPort, const void *pData, size_t lLen)
{
    if (!ModNetAllowed() || !pData || !lLen || lLen > MOD_NET_MAX_PACKET || !lPort)
        return false;
    SModNetSocket *pSocket = FindSocket(pszModId);
    if (!pSocket)
        return false;
    sockaddr_in Dest;
    SDL_zero(Dest);
    Dest.sin_family = AF_INET;
    Dest.sin_port = htons(lPort);
    if (!ResolveLocalHost(pszHost, &Dest.sin_addr)) {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "mod net: %s: refused destination '%.64s' (numeric LAN or loopback IPv4 only)",
            pszModId, pszHost ? pszHost : "");
        return false;
    }
    int lSent = sendto(pSocket->Sock, static_cast<const char *>(pData), static_cast<int>(lLen), 0,
        reinterpret_cast<const sockaddr *>(&Dest), sizeof(Dest));
    return lSent == static_cast<int>(lLen);
}

int32 ModNetRecv(const char *pszModId, char *pszFromHost, size_t lHostSize, uint16 *plFromPort, void *pBuffer, size_t lBufferSize)
{
    if (!ModNetAllowed() || !pBuffer || !lBufferSize)
        return 0;
    SModNetSocket *pSocket = FindSocket(pszModId);
    if (!pSocket)
        return 0;
    // One byte more than the largest datagram, so a longer one shows as too
    // long (POSIX truncates it to the buffer) and is dropped, not delivered cut.
    const size_t lCapacity = lBufferSize < MOD_NET_MAX_PACKET + 1 ? lBufferSize : MOD_NET_MAX_PACKET + 1;
    for (int32 lTry = 0; lTry < MOD_NET_MAX_DROPS_PER_RECV; lTry++) {
        sockaddr_in From;
        SDL_zero(From);
#if defined(_WIN32)
        int lFromLen = sizeof(From);
#else
        socklen_t lFromLen = sizeof(From);
#endif
        int lGot = recvfrom(pSocket->Sock, static_cast<char *>(pBuffer), static_cast<int>(lCapacity), 0,
            reinterpret_cast<sockaddr *>(&From), &lFromLen);
        if (lGot < 0) {
#if defined(_WIN32)
            // Windows reports a datagram longer than the buffer as an error
            // (and drops it); the next one may still be good.
            const int lError = WSAGetLastError();
            if (lError == WSAEMSGSIZE || lError == WSAECONNRESET)
                continue;
#endif
            return 0;
        }
        if (lGot == 0 || static_cast<size_t>(lGot) > MOD_NET_MAX_PACKET)
            continue;
        if (From.sin_family != AF_INET || !IsLocalNetworkAddress(ntohl(From.sin_addr.s_addr)))
            continue;
        if (pszFromHost && lHostSize) {
            pszFromHost[0] = 0;
            inet_ntop(AF_INET, &From.sin_addr, pszFromHost, static_cast<socklen_t>(lHostSize));
        }
        if (plFromPort)
            *plFromPort = ntohs(From.sin_port);
        return static_cast<int32>(lGot);
    }
    return 0;
}
