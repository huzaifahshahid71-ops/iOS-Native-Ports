/* Online play's relay link (port/include/port/online_link.h): one WebSocket
 * to a room on the relay (port/relay, docs/ONLINE_RELAY.md), ws:// for tests
 * on this computer, wss:// otherwise, with Mbed TLS and the roots in
 * online_roots.inc. A thread of its own connects (the address, TLS, the
 * HTTP upgrade), then sends what's queued and reads what comes, every couple
 * of milliseconds; the game's thread only queues and takes, under a mutex.
 * Binary messages are the connection's byte stream, in order; text ones are
 * the relay's own news. */
#include "port/online_link.h"

#if defined(__EMSCRIPTEN__) && defined(PORT_WEB_ONLINE) && defined(TTYD_BACKEND_AURORA)

/* The browser: the page's own WebSocket (the browser does the TLS and the
 * upgrade). Its events queue what comes in on the JavaScript side
 * (Module.papercutWs); the game's thread takes it from there, as it takes
 * from the desktop's relay thread. */
#include <emscripten.h>
#include <stdio.h>
#include <string.h>

/* 1 when the socket was made (it opens or fails later) */
EM_JS(int, webWsOpen, (const char* url), {
    const old = Module.papercutWs;
    if (old && old.sock) { try { old.sock.close(); } catch (e) {} }
    const ws = { sock: null, state: 1, error: "", bin: [], binAt: 0, text: [] };
    Module.papercutWs = ws;
    try {
        ws.sock = new WebSocket(UTF8ToString(url));
    } catch (e) {
        ws.state = 3;
        ws.error = "The relay couldn't be reached (" + e.message + ").";
        return 0;
    }
    ws.sock.binaryType = "arraybuffer";
    ws.sock.onopen = () => { if (Module.papercutWs === ws) ws.state = 2; };
    ws.sock.onmessage = (ev) => {
        if (typeof ev.data === "string") ws.text.push(ev.data);
        else ws.bin.push(new Uint8Array(ev.data));
    };
    ws.sock.onerror = () => { if (!ws.error) ws.error = "The relay couldn't be reached."; };
    ws.sock.onclose = (ev) => {
        ws.state = 3;
        if (!ws.error || ev.reason) ws.error = ev.reason || (ev.code === 1000 ? "" : "The relay's connection closed.");
        /* (a restart, a deploy, the 6-hour cut: back at once, PORT_WS_RESTARTED's words) */
        if ([1001, 1009, 1011, 1012, 1013].includes(ev.code)) ws.error = "The relay restarted the connection.";
    };
    return 1;
});

EM_JS(int, webWsState, (void), {
    const ws = Module.papercutWs;
    return ws ? ws.state : 0;
});

/* the error into out (UTF-8, at most cap - 1 bytes) */
EM_JS(void, webWsError, (char* out, int cap), {
    const ws = Module.papercutWs;
    stringToUTF8(ws ? ws.error : "", out, cap);
});

EM_JS(void, webWsSend, (const void* data, int len, int text), {
    const ws = Module.papercutWs;
    if (!ws || ws.state !== 2) return;
    try {
        if (text) ws.sock.send(UTF8ToString(data));
        else ws.sock.send(HEAPU8.slice(data, data + len));
    } catch (e) {}
});

/* the binary messages' bytes, in order, into out: how many */
EM_JS(int, webWsRead, (void* out, int cap), {
    const ws = Module.papercutWs;
    let n = 0;
    while (ws && ws.bin.length && n < cap) {
        const m = ws.bin[0];
        const take = Math.min(cap - n, m.length - ws.binAt);
        HEAPU8.set(m.subarray(ws.binAt, ws.binAt + take), out + n);
        n += take;
        ws.binAt += take;
        if (ws.binAt >= m.length) { ws.bin.shift(); ws.binAt = 0; }
    }
    return n;
});

EM_JS(int, webWsText, (char* out, int cap), {
    const ws = Module.papercutWs;
    if (!ws || !ws.text.length) return 0;
    stringToUTF8(ws.text.shift(), out, cap);
    return 1;
});

EM_JS(void, webWsClose, (void), {
    const ws = Module.papercutWs;
    if (ws && ws.sock) { try { ws.sock.close(1000); } catch (e) {} }
    if (ws) ws.state = 3;
});

EM_JS(int, webWsBacklog, (void), {
    const ws = Module.papercutWs;
    return ws && ws.sock ? Math.min(ws.sock.bufferedAmount, 0x7fffffff) : 0;
});

static char sError[256];

int portWsOpen(const char* url) {
    sError[0] = '\0';
    return webWsOpen(url);
}
int portWsState(void) {
    return webWsState();
}
const char* portWsError(void) {
    webWsError(sError, sizeof(sError));
    return sError;
}
void portWsSend(const void* data, size_t len) {
    webWsSend(data, (int)len, 0);
}
void portWsSendText(const char* text) {
    webWsSend(text, 0, 1);
}
size_t portWsBacklog(void) {
    return (size_t)webWsBacklog();
}
size_t portWsRead(void* out, size_t cap) {
    return (size_t)webWsRead(out, cap > 0x7fffffff ? 0x7fffffff : (int)cap);
}
int portWsText(char* out, size_t cap) {
    return webWsText(out, (int)cap);
}
void portWsClose(void) {
    webWsClose();
}

#elif defined(__EMSCRIPTEN__) || !defined(PORT_ONLINE_WS)

int portWsOpen(const char* url) {
    (void)url;
    return 0;
}
int portWsState(void) {
    return PORT_WS_CLOSED;
}
const char* portWsError(void) {
    return "Not in this build";
}
void portWsSend(const void* data, size_t len) {
    (void)data;
    (void)len;
}
void portWsSendText(const char* text) {
    (void)text;
}
size_t portWsBacklog(void) {
    return 0;
}
size_t portWsRead(void* out, size_t cap) {
    (void)out;
    (void)cap;
    return 0;
}
int portWsText(char* out, size_t cap) {
    (void)out;
    (void)cap;
    return 0;
}
void portWsClose(void) {}

#else

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#undef select /* port_prefix.h's rename for the game (tik_05.c): this is the host's */
#include "port/online_fail.h"
#include "port/online_sock.h"
/* (the thread's alternate signal stack: port/platform.h's, declared alone, as that header brings the
   game's types) */
void portCrashThreadInit(void);
#include "port/net_sdl.h" /* (SDL's; headless: the system's threads) */
#include <mbedtls/base64.h>
#include <mbedtls/ctr_drbg.h>
#include <mbedtls/entropy.h>
#include <mbedtls/error.h>
#include <mbedtls/net_sockets.h>
#include <mbedtls/sha1.h>
#include <mbedtls/ssl.h>
#include <mbedtls/x509_crt.h>
#include <psa/crypto.h>

#include "online_roots.inc"

#define MAX_FRAME (2u << 20) /* the relay passes up to 1 MB */
#define MAX_IN_BACKLOG (8u << 20)
#define TEXTS 64 /* the relay's words not yet read (a host's welcome alone is up to ten) */

typedef struct {
    unsigned char* p;
    size_t len, cap;
} Buf;

static int bufAdd(Buf* b, const void* data, size_t len) {
    if (len == 0) {
        return 1;
    }
    if (b->len + len > b->cap) {
        const size_t nextCap = (b->len + len) * 2 + 4096;
        unsigned char* next = (unsigned char*)realloc(b->p, nextCap);
        if (next == NULL) {
            return 0;
        }
        b->p = next;
        b->cap = nextCap;
    }
    memcpy(b->p + b->len, data, len);
    b->len += len;
    return 1;
}

static void bufTake(Buf* b, size_t n) {
    memmove(b->p, b->p + n, b->len - n);
    b->len -= n;
}

#define CONNECT_MS 15000 /* an address that never answers: given up after this */
#define SEND_MS 10000    /* a send that can't go out: given up after this (the link is lost) */
/* The link's heartbeat: nothing at all from the relay for RX_PING_MS, a ping (one out at a time). Once the relay
   has answered one on this connection (its pong), one left unanswered for RX_DEAD_MS - RX_PING_MS (nothing at all
   for RX_DEAD_MS) is a dead link: said and closed, never left half-open with the others still shown as there. A
   relay that never answers pings never arms it (as before). RX_DEAD_MS is past statesync_net_pc.c's QUIET_MS, which
   finds a dead link first while anyone else is in the room; this one is for a link with no one else's messages on
   it (a host waiting alone, a player stepped away) */
#define RX_PING_MS 4000
#define RX_DEAD_MS 12000

/* One connection's state, shared by the game's thread and that connection's own, under sLock (one
 * for every link, made once and never freed). The game never waits for the thread: a close marks
 * the link stopped and lets go of it, and the thread, which may be stuck for a while yet in a name's
 * lookup, a connect or a send to a network that dropped (tens of seconds, or minutes, by the OS's
 * timeouts), lets go of it too when it ends. Whichever lets go last frees it; a new connection is a
 * new link, so an old thread still finishing never touches the new one's. */
typedef struct {
    int refs;           /* the game's (until it closes) and the thread's (until it ends) */
    int state, stop;
    char error[160];
    Buf out;            /* whole frames, ready to go */
    size_t writing;     /* the bytes the thread took from out and is still writing */
    Buf in;             /* the binary messages' bytes */
    char texts[TEXTS][96];
    int textHead, textCount;
    unsigned sent;      /* binary messages sent (what the relay counts), logged at the end */
} Link;

static SDL_Mutex* sLock;
/* One link's thread at a time does TLS (under sLock): this build's Mbed TLS has no MBEDTLS_THREADING_C,
 * and TLS 1.3 keeps its keys in PSA's global key slots and draws from PSA's global RNG, from the handshake
 * to mbedtls_ssl_free; two threads in there at once can be given the same slot (a key freed twice) or
 * corrupt the RNG. Since a close no longer waits for the old link's thread, a new link's thread waits
 * here, in its own thread (the game's never does), until the old one is through. The old one is quick
 * about it once stopped: its handshake's reads give up on the stop and its sends time out (SEND_MS).
 * (Chosen over building Mbed TLS with MBEDTLS_THREADING_C: that needs its own mutex glue on every target,
 * the browser's included, for one link that's never wanted twice.) */
static int sTlsBusy;
static Link* sLink;      /* the game's: the connection now, NULL when closed */
static char sError[160]; /* the game's copy of its error (kept after a close, as it was) */

/* the thread's own */
typedef struct {
    char host[256], path[512], url[1024];
    int port, tls;
    Socket sock;
    mbedtls_ssl_context ssl;
    mbedtls_ssl_config conf;
    mbedtls_x509_crt ca;
    mbedtls_entropy_context entropy;
    mbedtls_ctr_drbg_context drbg;
    Buf rx;
    unsigned maskSeed;
    int tlsHeld; /* this thread holds sTlsBusy */
    int ponged;  /* the relay answered a ping on this connection: its silence can be timed (RX_DEAD_MS) */
    int fragOp;
    char textFrag[96];
    size_t textFragLen;
    Link* link;
} Conn;

/* one side lets go (under sLock): the last frees the link */
static void linkRelease(Link* L) {
    if (--L->refs == 0) {
        free(L->out.p);
        free(L->in.p);
        free(L);
    }
}

static int stopped(Conn* c) {
    int stop;
    SDL_LockMutex(sLock);
    stop = c->link->stop;
    SDL_UnlockMutex(sLock);
    return stop;
}

static void setErrorOf(Link* L, const char* why) {
    SDL_LockMutex(sLock);
    if (L->error[0] == '\0') {
        snprintf(L->error, sizeof(L->error), "%s", why);
    }
    L->state = PORT_WS_CLOSED;
    SDL_UnlockMutex(sLock);
}
#define setError(why) setErrorOf(c->link, (why))

static int parseUrl(Conn* c, const char* url) {
    const char* p;
    const char* slash;
    const char* colon;
    size_t hostLen;
    if (strncmp(url, "wss://", 6) == 0) {
        c->tls = 1;
        c->port = 443;
        p = url + 6;
    } else if (strncmp(url, "ws://", 5) == 0) {
        c->tls = 0;
        c->port = 80;
        p = url + 5;
    } else {
        return 0;
    }
    slash = strchr(p, '/');
    if (slash == NULL) {
        slash = p + strlen(p);
    }
    colon = memchr(p, ':', (size_t)(slash - p));
    hostLen = (size_t)((colon != NULL ? colon : slash) - p);
    if (hostLen == 0 || hostLen >= sizeof(c->host)) {
        return 0;
    }
    memcpy(c->host, p, hostLen);
    c->host[hostLen] = '\0';
    if (colon != NULL) {
        c->port = atoi(colon + 1);
    }
    snprintf(c->path, sizeof(c->path), "%s", *slash != '\0' ? slash : "/");
    return c->port > 0;
}

/* --- the bytes, through TLS or not --- */

/* something to read within ms; a long wait looked at every 100 ms and given up on a stop (a stopped
   link's handshake or upgrade ends at once, so a newer link's thread waiting on sTlsBusy isn't kept) */
static int readable(Conn* c, int ms) {
    int waited;
    if (ms <= 100) {
        return onlineReadable(c->sock, ms);
    }
    for (waited = 0; !onlineReadable(c->sock, 100); waited += 100) {
        if (waited + 100 >= ms || stopped(c)) {
            return 0;
        }
    }
    return 1;
}

static int bioSend(void* ctx, const unsigned char* buf, size_t len) {
    Conn* c = (Conn*)ctx;
    const int n = (int)send(c->sock, (const char*)buf, (int)len, SEND_FLAGS);
    return n >= 0 ? n : MBEDTLS_ERR_NET_SEND_FAILED;
}

static int bioRecv(void* ctx, unsigned char* buf, size_t len) {
    Conn* c = (Conn*)ctx;
    int n;
    if (!readable(c, 10000)) {
        return MBEDTLS_ERR_SSL_TIMEOUT;
    }
    n = (int)recv(c->sock, (char*)buf, (int)len, 0);
    return n > 0 ? n : n == 0 ? MBEDTLS_ERR_NET_CONN_RESET : MBEDTLS_ERR_NET_RECV_FAILED;
}

static int writeAll(Conn* c, const unsigned char* p, size_t len) {
    while (len > 0) {
        int n;
        if (c->tls) {
            n = mbedtls_ssl_write(&c->ssl, p, len);
            if (n == MBEDTLS_ERR_SSL_WANT_WRITE || n == MBEDTLS_ERR_SSL_WANT_READ) {
                continue;
            }
        } else {
            n = (int)send(c->sock, (const char*)p, (int)len, SEND_FLAGS);
        }
        if (n <= 0) {
            return 0;
        }
        p += n;
        len -= (size_t)n;
    }
    return 1;
}

/* what's there now (or within ms), into rx; -1 when the connection closed */
static int readSome(Conn* c, int ms) {
    unsigned char tmp[16384];
    int n;
    if (c->tls) {
        if (mbedtls_ssl_get_bytes_avail(&c->ssl) == 0 && !readable(c, ms)) {
            return 0;
        }
        n = mbedtls_ssl_read(&c->ssl, tmp, sizeof(tmp));
        if (n == MBEDTLS_ERR_SSL_WANT_READ || n == MBEDTLS_ERR_SSL_WANT_WRITE ||
            n == MBEDTLS_ERR_SSL_RECEIVED_NEW_SESSION_TICKET) {
            return 0;
        }
    } else {
        if (!readable(c, ms)) {
            return 0;
        }
        n = (int)recv(c->sock, (char*)tmp, sizeof(tmp), 0);
    }
    if (n <= 0) {
        return -1;
    }
    if (!bufAdd(&c->rx, tmp, (size_t)n)) {
        return -1;
    }
    return n;
}

/* --- connecting --- */

static int connectTcp(Conn* c) {
    struct addrinfo hints, *found = NULL, *a;
    char service[16];
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    snprintf(service, sizeof(service), "%d", c->port);
    /* (a lookup can't be cut short: a close meanwhile only lets go of it, and this thread ends after) */
    if (getaddrinfo(c->host, service, &hints, &found) != 0 || found == NULL) {
        setError("The relay wasn't found (no internet?).");
        return 0;
    }
    c->sock = BAD_SOCKET;
    /* try IPv4 before IPv6 and cap each address at 2500 ms so a stalled AAAA doesn't burn the 6 s budget */
    for (int pass = 0; pass < 2 && c->sock == BAD_SOCKET && !stopped(c); pass++) {
        for (a = found; a != NULL && c->sock == BAD_SOCKET && !stopped(c); a = a->ai_next) {
            if ((pass == 0 && a->ai_family != AF_INET) || (pass == 1 && a->ai_family == AF_INET)) {
                continue;
            }
            const Uint64 attemptMs = a->ai_next != NULL || pass == 0 ? 2500 : CONNECT_MS;
            const Uint64 until = SDL_GetTicks() + attemptMs;
            int done = 0;
            c->sock = socket(a->ai_family, a->ai_socktype, a->ai_protocol);
            if (c->sock == BAD_SOCKET) {
                continue;
            }
            onlineNonBlocking(c->sock, 1);
            if (connect(c->sock, a->ai_addr, (int)a->ai_addrlen) == 0) {
                done = 1;
            } else if (WOULD_BLOCK()) {
                while (done == 0 && SDL_GetTicks() < until && !stopped(c)) {
#ifdef _WIN32
                    fd_set w, e;
                    struct timeval wait = {0, 100000};
                    FD_ZERO(&w);
                    FD_ZERO(&e);
                    FD_SET(c->sock, &w);
                    FD_SET(c->sock, &e);
                    if (select((int)c->sock + 1, NULL, &w, &e, &wait) > 0) {
                        int soError = 0;
                        socklen_t len = sizeof(soError);
                        done = !FD_ISSET(c->sock, &e) &&
                                       getsockopt(c->sock, SOL_SOCKET, SO_ERROR, (char*)&soError, &len) == 0 &&
                                       soError == 0
                                   ? 1
                                   : -1;
                    }
#else
                    struct pollfd pfd;
                    pfd.fd = c->sock;
                    pfd.events = POLLOUT;
                    pfd.revents = 0;
                    if (poll(&pfd, 1, 100) > 0) {
                        int soError = 0;
                        socklen_t len = sizeof(soError);
                        done = !(pfd.revents & (POLLERR | POLLHUP | POLLNVAL)) &&
                                       getsockopt(c->sock, SOL_SOCKET, SO_ERROR, (char*)&soError, &len) == 0 &&
                                       soError == 0
                                   ? 1
                                   : -1;
                    }
#endif
                }
            }
            if (done != 1) {
                closeSocket(c->sock);
                c->sock = BAD_SOCKET;
            }
        }
    }
    freeaddrinfo(found);
    if (c->sock == BAD_SOCKET) {
        setError(stopped(c) ? "The connection to the relay was closed."
                            : "The relay couldn't be reached (no internet?).");
        return 0;
    }
    {
        int one = 1; /* each batch at once */
        setsockopt(c->sock, IPPROTO_TCP, TCP_NODELAY, (const char*)&one, sizeof(one));
    }
    {
        /* a send stuck on a dead network (the OS's buffer full) fails after SEND_MS, not the OS's minutes:
           a stopped link's thread still writing its queue and close frame is through by then (sTlsBusy) */
#ifdef _WIN32
        const DWORD ms = SEND_MS;
        setsockopt(c->sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&ms, sizeof(ms));
#else
        const struct timeval tv = {SEND_MS / 1000, 0};
        setsockopt(c->sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&tv, sizeof(tv));
#endif
    }
    onlineNonBlocking(c->sock, 0);
    return 1;
}

/* this thread's turn at TLS (sTlsBusy): 1 once it has it, 0 when its link was closed meanwhile */
static int tlsTurn(Conn* c) {
    int logged = 0;
    for (;;) {
        int stop;
        SDL_LockMutex(sLock);
        stop = c->link->stop;
        if (!stop && !sTlsBusy) {
            sTlsBusy = 1;
            c->tlsHeld = 1;
        }
        SDL_UnlockMutex(sLock);
        if (c->tlsHeld) {
            return 1;
        }
        if (stop) {
            return 0;
        }
        if (!logged) {
            logged = 1;
            SDL_Log("online: relay: waiting for the last connection's thread to finish its TLS");
        }
        SDL_Delay(20);
    }
}

static int startTls(Conn* c) {
    int ret, psa;
    if (!tlsTurn(c)) {
        setError("The connection to the relay was closed.");
        return 0;
    }
    psa = portOnlinePsaInit(); /* TLS 1.3's keys come from PSA */
    mbedtls_ssl_init(&c->ssl);
    mbedtls_ssl_config_init(&c->conf);
    mbedtls_x509_crt_init(&c->ca);
    mbedtls_entropy_init(&c->entropy);
    mbedtls_ctr_drbg_init(&c->drbg);
    if (!psa || mbedtls_ctr_drbg_seed(&c->drbg, mbedtls_entropy_func, &c->entropy, (const unsigned char*)"pc", 2) ||
        mbedtls_x509_crt_parse(&c->ca, (const unsigned char*)kOnlineRoots, sizeof(kOnlineRoots)) < 0 ||
        mbedtls_ssl_config_defaults(&c->conf, MBEDTLS_SSL_IS_CLIENT, MBEDTLS_SSL_TRANSPORT_STREAM,
                                    MBEDTLS_SSL_PRESET_DEFAULT) != 0) {
        setError("A secure connection couldn't be set up.");
        return 0;
    }
    mbedtls_ssl_conf_authmode(&c->conf, MBEDTLS_SSL_VERIFY_REQUIRED);
    mbedtls_ssl_conf_ca_chain(&c->conf, &c->ca, NULL);
    mbedtls_ssl_conf_rng(&c->conf, mbedtls_ctr_drbg_random, &c->drbg);
    if (mbedtls_ssl_setup(&c->ssl, &c->conf) != 0 || mbedtls_ssl_set_hostname(&c->ssl, c->host) != 0) {
        setError("A secure connection couldn't be set up.");
        return 0;
    }
    mbedtls_ssl_set_bio(&c->ssl, c, bioSend, bioRecv, NULL);
    while ((ret = mbedtls_ssl_handshake(&c->ssl)) != 0) {
        if (ret != MBEDTLS_ERR_SSL_WANT_READ && ret != MBEDTLS_ERR_SSL_WANT_WRITE && stopped(c)) {
            setError("The connection to the relay was closed."); /* (its reads gave up on the close) */
            return 0;
        }
        if (ret != MBEDTLS_ERR_SSL_WANT_READ && ret != MBEDTLS_ERR_SSL_WANT_WRITE) {
            char why[100];
            mbedtls_strerror(ret, why, sizeof(why));
            SDL_Log("online: relay TLS: %s", why);
            setError(ret == MBEDTLS_ERR_X509_CERT_VERIFY_FAILED
                         ? "The relay's certificate wasn't recognised: is the computer's clock right?"
                         : "A secure connection to the relay failed.");
            return 0;
        }
    }
    return 1;
}

/* the HTTP upgrade: 101 and the key's answer, or the relay's reason */
static int upgrade(Conn* c) {
    unsigned char nonce[16], expected[64], digest[20];
    char key[32], request[1600], concat[96];
    size_t keyLen = 0, expLen = 0;
    const char* end;
    int i, status;
    for (i = 0; i < 16; i++) {
        nonce[i] = (unsigned char)(SDL_rand(256));
    }
    mbedtls_base64_encode((unsigned char*)key, sizeof(key), &keyLen, nonce, sizeof(nonce));
    key[keyLen] = '\0';
    snprintf(request, sizeof(request),
             "GET %s HTTP/1.1\r\nHost: %s\r\nUpgrade: websocket\r\nConnection: Upgrade\r\n"
             "Sec-WebSocket-Key: %s\r\nSec-WebSocket-Version: 13\r\nUser-Agent: PaperCut\r\n\r\n",
             c->path, c->host, key);
    if (!writeAll(c, (const unsigned char*)request, strlen(request))) {
        setError("The relay couldn't be reached.");
        return 0;
    }
    {
        const Uint64 until = SDL_GetTicks() + 10000;
        for (;;) {
            int got;
            if (!bufAdd(&c->rx, "", 1)) { /* a terminator, taken off below */
                setError("The relay didn't answer.");
                return 0;
            }
            c->rx.len--;
            end = strstr((const char*)c->rx.p, "\r\n\r\n");
            if (end != NULL) {
                break;
            }
            if (c->rx.len > 16384 || stopped(c) || SDL_GetTicks() >= until) {
                setError("The relay didn't answer.");
                return 0;
            }
            got = readSome(c, 500);
            if (got < 0) {
                setError("The relay didn't answer.");
                return 0;
            }
        }
    }
    status = c->rx.len > 12 ? atoi((const char*)c->rx.p + 9) : 0;
    if (status != 101) {
        /* the relay's own reasons are a line of English in the body */
        const char* body = end + 4;
        char line[120];
        size_t n = 0;
        readSome(c, 300);
        bufAdd(&c->rx, "", 1);
        body = strstr((const char*)c->rx.p, "\r\n\r\n") + 4;
        while (body[n] != '\0' && body[n] != '\n' && n < sizeof(line) - 1) {
            line[n] = body[n];
            n++;
        }
        line[n] = '\0';
        {
            /* (its kind and the note this game keeps for it: online_fail_pc.c's one table of the relay's answers,
               by its X-Papercut-Refused reason, else by the status and the body's words) */
            char text[200];
            const char* note;
            portOnlineRelayText((const char*)c->rx.p, line, text, sizeof(text));
            SDL_Log("online: relay answered %d: %s", status, text);
            note = portOnlineRelayAnswer(status, text, NULL);
            setError(note != NULL ? note : "The relay refused the connection.");
        }
        return 0;
    }
    snprintf(concat, sizeof(concat), "%s258EAFA5-E914-47DA-95CA-C5AB0DC85B11", key);
    mbedtls_sha1((const unsigned char*)concat, strlen(concat), digest);
    mbedtls_base64_encode(expected, sizeof(expected), &expLen, digest, sizeof(digest));
    expected[expLen] = '\0';
    if (strstr((const char*)c->rx.p, (const char*)expected) == NULL) {
        setError("That isn't Paper Cut's relay.");
        return 0;
    }
    bufTake(&c->rx, (size_t)(end + 4 - (const char*)c->rx.p));
    return 1;
}

/* --- frames --- */

static int frame(Buf* out, int opcode, const void* data, size_t len, unsigned* seed) {
    unsigned char head[14], mask[4];
    size_t n = 0, i;
    head[n++] = (unsigned char)(0x80 | opcode);
    if (len < 126) {
        head[n++] = (unsigned char)(0x80 | len);
    } else if (len < 65536) {
        head[n++] = 0x80 | 126;
        head[n++] = (unsigned char)(len >> 8);
        head[n++] = (unsigned char)len;
    } else {
        head[n++] = 0x80 | 127;
        for (i = 0; i < 8; i++) {
            head[n++] = (unsigned char)((unsigned long long)len >> (56 - 8 * i));
        }
    }
    *seed = *seed * 1664525u + 1013904223u; /* a client's mask: any four bytes */
    for (i = 0; i < 4; i++) {
        mask[i] = (unsigned char)(*seed >> (8 * i));
    }
    if (!bufAdd(out, head, n) || !bufAdd(out, mask, 4)) {
        return 0;
    }
    if (out->len + len > out->cap) {
        const size_t nextCap = (out->len + len) * 2;
        unsigned char* next = (unsigned char*)realloc(out->p, nextCap);
        if (next == NULL) {
            return 0;
        }
        out->p = next;
        out->cap = nextCap;
    }
    for (i = 0; i < len; i++) {
        out->p[out->len + i] = ((const unsigned char*)data)[i] ^ mask[i & 3];
    }
    out->len += len;
    return 1;
}

static int pushText(Conn* c, const char* text, size_t len) {
    Link* L = c->link;
    int full;
    SDL_LockMutex(sLock);
    full = L->textCount >= TEXTS;
    if (!full) {
        const size_t m = len < sizeof(L->texts[0]) - 1 ? len : sizeof(L->texts[0]) - 1;
        char* t = L->texts[(L->textHead + L->textCount) % TEXTS];
        memcpy(t, text, m);
        t[m] = '\0';
        L->textCount++;
    }
    SDL_UnlockMutex(sLock);
    if (full) {
        /* (a word with no room: never let go of quietly, as up to 0.5.0 (a host's welcome with
           players 3 and 4 there, "busy" and a watcher filled the eight there were, and the guest's
           "peer" was lost). The connection again instead: the relay's welcome says it all anew) */
        SDL_Log("online: relay: too many words unread: connecting again");
        setError("The connection to the relay was lost.");
        return 0;
    }
    return 1;
}

/* the whole frames in rx, handled; 0 when the relay closed */
static int handleFrames(Conn* c) {
    for (;;) {
        const unsigned char* p = c->rx.p;
        size_t n = 2, len, i;
        uint64_t len64;
        int opcode, fin, effOp;
        if (c->rx.len < 2) {
            return 1;
        }
        if ((p[1] & 0x80) != 0) {
            setError("The relay sent something that isn't Paper Cut's.");
            return 0;
        }
        fin = (p[0] & 0x80) != 0;
        opcode = p[0] & 0x0F;
        len64 = p[1] & 0x7F;
        if (len64 == 126) {
            if (c->rx.len < 4) {
                return 1;
            }
            len64 = ((uint64_t)p[2] << 8) | p[3];
            n = 4;
        } else if (len64 == 127) {
            if (c->rx.len < 10) {
                return 1;
            }
            len64 = 0;
            for (i = 0; i < 8; i++) {
                len64 = (len64 << 8) | p[2 + i];
            }
            n = 10;
        }
        if (len64 > MAX_FRAME) {
            setError("The relay sent something that isn't Paper Cut's.");
            return 0;
        }
        len = (size_t)len64;
        if (c->rx.len < n + len) {
            return 1;
        }
        p += n;
        if (opcode == 0) {
            if (c->fragOp == 0) {
                setError("The relay sent something that isn't Paper Cut's.");
                return 0;
            }
            effOp = c->fragOp;
        } else {
            effOp = opcode;
        }
        if (opcode == 1 || opcode == 2) {
            c->fragOp = fin ? 0 : opcode;
            if (!fin && opcode == 1) {
                c->textFragLen = 0;
            }
        } else if (opcode == 0 && fin) {
            c->fragOp = 0;
        }
        if (effOp == 2) { /* binary (and its continuations) */
            int ok;
            SDL_LockMutex(sLock);
            ok = c->link->in.len + len <= MAX_IN_BACKLOG && bufAdd(&c->link->in, p, len);
            SDL_UnlockMutex(sLock);
            if (!ok) {
                setError("The connection to the relay was lost.");
                return 0;
            }
        } else if (effOp == 1) {
            if (opcode == 1 && fin) {
                if (!pushText(c, (const char*)p, len)) {
                    return 0;
                }
            } else {
                const size_t avail = sizeof(c->textFrag) - 1 - c->textFragLen;
                const size_t take = len < avail ? len : avail;
                if (take > 0) {
                    memcpy(c->textFrag + c->textFragLen, p, take);
                    c->textFragLen += take;
                }
                if (fin) {
                    const size_t total = c->textFragLen;
                    c->textFragLen = 0;
                    if (!pushText(c, c->textFrag, total)) {
                        return 0;
                    }
                }
            }
        } else if (opcode == 9) {
            Buf pong = {0};
            if (frame(&pong, 10, p, len, &c->maskSeed)) {
                writeAll(c, pong.p, pong.len);
            }
            free(pong.p);
        } else if (opcode == 10) {
            c->ponged = 1;
        } else if (opcode == 8) {
            /* its code: a restart, a deploy, the old relay's 6-hour cut or its own error is "come back now"
               (PORT_WS_RESTARTED: the game connects again at once, no loss); 0.5.1's relay takes a game out for
               its host with 4001 (no more tries) and closes a connection that sends far too much with 1008 (an
               error); anything else the room closed */
            const int code = len >= 2 ? ((int)p[0] << 8) | p[1] : 1005;
            char why[124];
            const size_t whyLen = len > 2 && len - 2 < sizeof(why) ? (size_t)len - 2 : 0;
            const char* note;
            memcpy(why, p + 2, whyLen);
            why[whyLen] = '\0';
            bufTake(&c->rx, n + len);
            /* (its kind and note: online_fail_pc.c's one table of the relay's answers) */
            note = portOnlineRelayAnswer(code, why, NULL);
            if (note != NULL && strcmp(note, PORT_WS_RESTARTED) == 0) {
                SDL_Log("online: relay: closed with %d: connecting again", code);
            } else if (note == NULL) {
                SDL_Log("online: relay: closed with %d (%s)", code, why);
            }
            setError(note != NULL ? note : "The relay closed the room.");
            return 0;
        }
        bufTake(&c->rx, n + len);
    }
}

static int SDLCALL run(void* data) {
    Conn* c = (Conn*)data;
    Link* L = c->link;
    int ok;
    Uint64 lastOut = 0; /* when something last went to the relay (the keep-alive ping below) */
    Uint64 lastIn = 0;  /* when something last came from it (the heartbeat: RX_PING_MS, RX_DEAD_MS) */
    Uint64 lastPing = 0;
    portCrashThreadInit(); /* (a stack overflow here reported too) */
    ok = connectTcp(c) && !stopped(c) && (!c->tls || startTls(c)) && !stopped(c) && upgrade(c) &&
         handleFrames(c);
    if (ok) {
        SDL_LockMutex(sLock);
        if (L->state == PORT_WS_OPENING) {
            L->state = PORT_WS_OPEN;
        }
        SDL_UnlockMutex(sLock);
    }
    while (ok) {
        Buf out = {0};
        int stop;
        SDL_LockMutex(sLock);
        stop = L->stop;
        out = L->out;
        memset(&L->out, 0, sizeof(L->out));
        L->writing = out.len;
        SDL_UnlockMutex(sLock);
        if (out.len > 0 && !writeAll(c, out.p, out.len)) {
            setError("The connection to the relay was lost.");
            ok = 0;
        }
        {
            /* nothing written for 20 s (the room's games play direct, port/online_ice.h): a WebSocket
               ping, which the relay's runtime answers without waking the room (no request of its day),
               keeps the connection and the networks' mappings on the way alive, and finds a dead one */
            const Uint64 t = SDL_GetTicks();
            if (lastIn == 0) {
                lastIn = t;
            }
            if (out.len > 0 || lastOut == 0) {
                lastOut = t;
            }
            if (ok && !stop && (t - lastOut > 20000 || (t - lastIn > RX_PING_MS && lastPing <= lastIn))) {
                /* (or nothing come in for RX_PING_MS: the heartbeat asks the relay for a word) */
                Buf ping = {0};
                lastOut = t;
                lastPing = t;
                frame(&ping, 9, "pc", 2, &c->maskSeed);
                if (!writeAll(c, ping.p, ping.len)) {
                    setError("The connection to the relay was lost.");
                    ok = 0;
                }
                free(ping.p);
            }
        }
        SDL_LockMutex(sLock);
        L->writing = 0;
        SDL_UnlockMutex(sLock);
        free(out.p);
        if (stop) {
            if (ok) {
                Buf bye = {0};
                if (frame(&bye, 8, "\x03\xE8", 2, &c->maskSeed)) { /* 1000: normal */
                    writeAll(c, bye.p, bye.len);
                }
                free(bye.p);
            }
            break;
        }
        if (ok) {
            const int got = readSome(c, 2);
            const Uint64 t = SDL_GetTicks();
            if (got < 0) {
                setError("The connection to the relay was lost.");
                ok = 0;
            } else if (got > 0) {
                lastIn = t;
                ok = handleFrames(c);
            } else if (c->ponged && lastPing > lastIn && t - lastPing > RX_DEAD_MS - RX_PING_MS) {
                /* a link gone silent both ways and never reset (a network that dropped it, a relay that hung):
                   the game told, and in again with its ticket, never left showing the others as there */
                SDL_Log("online: relay: nothing came for %u ms (its pings unanswered): the connection is lost",
                        (unsigned)(t - lastIn));
                setError("The connection to the relay was lost.");
                ok = 0;
            }
        }
    }
    if (c->tlsHeld) { /* (TLS set up only with the turn: freed, then the turn handed on) */
        mbedtls_ssl_free(&c->ssl);
        mbedtls_ssl_config_free(&c->conf);
        mbedtls_x509_crt_free(&c->ca);
        mbedtls_ctr_drbg_free(&c->drbg);
        mbedtls_entropy_free(&c->entropy);
        SDL_LockMutex(sLock);
        sTlsBusy = 0;
        SDL_UnlockMutex(sLock);
    }
    if (c->sock != BAD_SOCKET) {
        closeSocket(c->sock);
    }
    free(c->rx.p);
    free(c);
    SDL_LockMutex(sLock);
    linkRelease(L);
    SDL_UnlockMutex(sLock);
    return 0;
}

static int sNoLinkState = PORT_WS_IDLE; /* with no link: idle after a close, closed after a failed open */

int portWsOpen(const char* url) {
    Conn* c;
    Link* L;
    SDL_Thread* t;
    portWsClose();
    if (sLock == NULL) {
        sLock = SDL_CreateMutex();
    }
    sError[0] = '\0';
    c = (Conn*)calloc(1, sizeof(Conn));
    L = (Link*)calloc(1, sizeof(Link));
    if (c == NULL || L == NULL) {
        free(c);
        free(L);
        sNoLinkState = PORT_WS_CLOSED;
        return 0;
    }
    c->sock = BAD_SOCKET;
    c->maskSeed = (unsigned)SDL_GetTicksNS();
    c->link = L;
    snprintf(c->url, sizeof(c->url), "%s", url);
    if (!onlineNetStart() || !parseUrl(c, url)) {
        free(c);
        free(L);
        sNoLinkState = PORT_WS_CLOSED;
        snprintf(sError, sizeof(sError), "%s", "The relay's address isn't right.");
        return 0;
    }
    L->refs = 2; /* the game's and the thread's */
    L->state = PORT_WS_OPENING;
    t = SDL_CreateThread(run, "online relay", c);
    if (t == NULL) {
        free(c);
        free(L);
        sNoLinkState = PORT_WS_CLOSED;
        return 0;
    }
    SDL_DetachThread(t); /* never waited for: see Link */
    sLink = L;
    return 1;
}

int portWsState(void) {
    int s;
    if (sLink == NULL) {
        return sNoLinkState;
    }
    SDL_LockMutex(sLock);
    s = sLink->state;
    SDL_UnlockMutex(sLock);
    return s;
}

const char* portWsError(void) {
    if (sLink != NULL) {
        SDL_LockMutex(sLock);
        snprintf(sError, sizeof(sError), "%s", sLink->error);
        SDL_UnlockMutex(sLock);
    }
    return sError;
}

void portWsSend(const void* data, size_t len) {
    static unsigned sSeed = 0x9E3779B9u;
    if (sLink == NULL || len == 0) {
        return;
    }
    SDL_LockMutex(sLock);
    if (sLink->state == PORT_WS_OPEN || sLink->state == PORT_WS_OPENING) {
        frame(&sLink->out, 2, data, len, &sSeed);
        sLink->sent++;
    }
    SDL_UnlockMutex(sLock);
}

void portWsSendText(const char* text) {
    static unsigned sSeed = 0x7F4A7C15u;
    if (sLink == NULL || text == NULL || text[0] == '\0') {
        return;
    }
    SDL_LockMutex(sLock);
    if (sLink->state == PORT_WS_OPEN) {
        frame(&sLink->out, 1, text, strlen(text), &sSeed);
        sLink->sent++;
    }
    SDL_UnlockMutex(sLock);
}

size_t portWsBacklog(void) {
    size_t n;
    if (sLink == NULL) {
        return 0;
    }
    SDL_LockMutex(sLock);
    n = sLink->out.len + sLink->writing;
    SDL_UnlockMutex(sLock);
    return n;
}

size_t portWsRead(void* out, size_t cap) {
    size_t n;
    if (sLink == NULL) {
        return 0;
    }
    SDL_LockMutex(sLock);
    n = sLink->in.len < cap ? sLink->in.len : cap;
    if (n > 0) {
        memcpy(out, sLink->in.p, n);
        bufTake(&sLink->in, n);
    }
    SDL_UnlockMutex(sLock);
    return n;
}

int portWsText(char* out, size_t cap) {
    int got = 0;
    if (sLink == NULL) {
        return 0;
    }
    SDL_LockMutex(sLock);
    if (sLink->textCount > 0) {
        snprintf(out, cap, "%s", sLink->texts[sLink->textHead]);
        sLink->textHead = (sLink->textHead + 1) % TEXTS;
        sLink->textCount--;
        got = 1;
    }
    SDL_UnlockMutex(sLock);
    return got;
}

/* Never waits: the thread is told to stop and left to end by itself (what's queued still goes out,
 * then the close frame, as before), the link freed by whichever side lets go last. */
void portWsClose(void) {
    Link* L = sLink;
    int state;
    unsigned sent;
    if (L == NULL) {
        sNoLinkState = PORT_WS_IDLE;
        return;
    }
    sLink = NULL;
    SDL_LockMutex(sLock);
    L->stop = 1;
    state = L->state;
    sent = L->sent;
    snprintf(sError, sizeof(sError), "%s", L->error);
    linkRelease(L);
    SDL_UnlockMutex(sLock);
    sNoLinkState = PORT_WS_IDLE;
    SDL_Log("online: relay: %u messages sent; closed%s without waiting for its thread", sent,
            state == PORT_WS_OPENING ? " while still connecting," : "");
}

#endif
