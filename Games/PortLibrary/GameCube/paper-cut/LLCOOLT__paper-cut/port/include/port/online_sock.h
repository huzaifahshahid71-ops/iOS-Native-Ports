/* Online play's sockets, the same on Windows and elsewhere: the connections
 * (statesync_net_pc.c), the relay's WebSocket (online_ws_pc.c) and the LAN
 * pages (lan_http.cpp). The host's headers, no game ones. */
#ifndef PORT_ONLINE_SOCK_H
#define PORT_ONLINE_SOCK_H

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
typedef SOCKET Socket;
#define BAD_SOCKET INVALID_SOCKET
#define closeSocket closesocket
#define WOULD_BLOCK() (WSAGetLastError() == WSAEWOULDBLOCK)
#else
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>
/* the host's select() here and in every file that includes this (onlineReadable): port_prefix.h renames it for
   the game's tik_05.c, so a C file including this without its own #undef (hub_pc.c) called ttyd_select, undeclared
   (Android, Linux and Apple builds) */
#undef select
typedef int Socket;
#define BAD_SOCKET (-1)
#define closeSocket close
#define WOULD_BLOCK() (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINPROGRESS)
#endif

/* every send's flags: a send to a peer that reset its end must give EPIPE, not
 * SIGPIPE, whose default ends the game. Apple has no MSG_NOSIGNAL: SO_NOSIGPIPE
 * is set in onlineNonBlocking there, and portCrashInit ignores SIGPIPE anyway */
#if !defined(_WIN32) && defined(MSG_NOSIGNAL)
#define SEND_FLAGS MSG_NOSIGNAL
#else
#define SEND_FLAGS 0
#endif

/* Winsock started once (elsewhere nothing to do); 0 when there's no network */
static inline int onlineNetStart(void) {
#ifdef _WIN32
    static int sStarted;
    if (!sStarted) {
        WSADATA wsa;
        if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
            return 0;
        }
        sStarted = 1;
    }
#endif
    return 1;
}

static inline void onlineNonBlocking(Socket s, int on) {
#ifdef _WIN32
    u_long v = (u_long)on;
    ioctlsocket(s, FIONBIO, &v);
#else
    const int flags = fcntl(s, F_GETFL, 0);
    fcntl(s, F_SETFL, on ? flags | O_NONBLOCK : flags & ~O_NONBLOCK);
#ifdef SO_NOSIGPIPE
    {
        int one = 1;
        setsockopt(s, SOL_SOCKET, SO_NOSIGPIPE, &one, sizeof(one));
    }
#endif
#endif
}

#ifndef _WIN32
#include <poll.h>
#endif

/* a socket readable within ms milliseconds */
static inline int onlineReadable(Socket s, int ms) {
#ifdef _WIN32
    fd_set r;
    struct timeval wait;
    wait.tv_sec = ms / 1000;
    wait.tv_usec = (ms % 1000) * 1000;
    FD_ZERO(&r);
    FD_SET(s, &r);
    return select((int)s + 1, &r, NULL, NULL, &wait) > 0;
#else
    struct pollfd pfd;
    pfd.fd = s;
    pfd.events = POLLIN;
    pfd.revents = 0;
    return poll(&pfd, 1, ms) > 0 && (pfd.revents & (POLLIN | POLLERR | POLLHUP)) != 0;
#endif
}

#endif
