#ifndef OPENBLOOD_PORT_ENGINE_MODS__SDL_MODNET_H
#define OPENBLOOD_PORT_ENGINE_MODS__SDL_MODNET_H

#include "openblood/engine_types.h"
#include <stddef.h>

enum {
    // Sockets open at once, one per mod.
    MOD_NET_MAX_SOCKETS = 8,
    // Largest datagram sent or accepted.
    MOD_NET_MAX_PACKET = 1400
};

// Opt-in non-blocking UDP networking for multiplayer / Ghost Mode mods (#8).
// Disabled by default unless the user enables "Allow Mod Networking" or sets
// OPENBLOOD_ALLOW_NET=1.
//
// Each mod has its own socket, named by its mod id. Peers are limited to the
// local machine and the local network: a destination must be a numeric IPv4
// address (no DNS lookups) or "localhost" in 127.0.0.0/8, 10.0.0.0/8,
// 172.16.0.0/12, 192.168.0.0/16 or 169.254.0.0/16, and datagrams from any
// other source are dropped unread.
bool ModNetAllowed();
// Opens (or reopens) the mod's socket on lBindPort (0 picks a free port).
// Fails when networking is not allowed, the id is invalid, all
// MOD_NET_MAX_SOCKETS sockets are taken or another mod holds the port.
bool ModNetOpen(const char *pszModId, uint16 lBindPort);
// Closes the mod's socket; 0 closes every socket.
void ModNetClose(const char *pszModId);
bool ModNetSend(const char *pszModId, const char *pszHost, uint16 lPort, const void *pData, size_t lLen);
// Returns the size of the next datagram from an allowed source (copied into
// pBuffer), or 0 when there is none.
int32 ModNetRecv(const char *pszModId, char *pszFromHost, size_t lHostSize, uint16 *plFromPort, void *pBuffer, size_t lBufferSize);

#endif
