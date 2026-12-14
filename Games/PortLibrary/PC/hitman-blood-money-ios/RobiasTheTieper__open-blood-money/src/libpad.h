#ifndef OPENBLOOD_INCLUDE_LIBPAD_H
#define OPENBLOOD_INCLUDE_LIBPAD_H

// PS2 libpad entry points used by the platform input adapters. Signatures
// follow the SDK prototypes; the debug record keeps no parameter lists.
#ifdef __cplusplus
extern "C" {
#endif

// Request states returned by scePadGetReqState.
enum EScePadReqState {
    scePadReqStateCompleted = 0,
    scePadReqStateFailed = 1,
    scePadReqStatePending = 2
};

int scePadInit(int mode);
int scePadEnd(void);
int scePadPortOpen(int port, int slot, void *addr);
int scePadPortClose(int port, int slot);
int scePadGetState(int port, int slot);
int scePadGetReqState(int port, int slot);
int scePadSetMainMode(int port, int slot, int offs, int lock);
int scePadEnterPressMode(int port, int slot);
int scePadSetActAlign(int port, int slot, unsigned char *data);
int scePadSetActDirect(int port, int slot, unsigned char *data);

#ifdef __cplusplus
}
#endif

#endif
