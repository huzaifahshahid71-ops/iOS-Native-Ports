#ifndef OPENBLOOD_INCLUDE_HITMAN3_HITMAN3__PS2_STARTUP_H
#define OPENBLOOD_INCLUDE_HITMAN3_HITMAN3__PS2_STARTUP_H

#include "openblood/engine_types.h"

typedef unsigned char uint8;
typedef unsigned short uint16;

extern void *g_pBeforeGlobalConstructors;
extern "C" void __cxa_pure_virtual();
extern "C" void abort();
extern "C" void PreGlobalConstructors();

// Platform descriptors used while starting up the game. Their field offsets
// and 0x14/0x30/0x18-byte sizes come from the reference debug record; the SDK
// headers that own them are outside this unit.
struct sceDmaEnv {
    uint8 sts;                  // 0x00
    uint8 std;                  // 0x01
    uint8 mfd;                  // 0x02
    uint8 rcycle;               // 0x03
    uint16 express;             // 0x04
    uint16 notify;              // 0x06
    uint16 sqwc;                // 0x08
    uint16 tqwc;                // 0x0a
    void *rbadr;                // 0x0c
    uint32 rbmsk;               // 0x10
};

struct ThreadParam {
    int status;                 // 0x00
    void (*entry)(void *);      // 0x04
    void *stack;                // 0x08
    int stackSize;              // 0x0c
    void *gpReg;                // 0x10
    int initPriority;           // 0x14
    int currentPriority;        // 0x18
    uint32 attr;                // 0x1c
    uint32 option;              // 0x20
    int waitType;               // 0x24
    int waitId;                 // 0x28
    int wakeupCount;            // 0x2c
};

struct SemaParam {
    int currentCount;           // 0x00
    int maxCount;               // 0x04
    int initCount;              // 0x08
    int numWaitThreads;         // 0x0c
    uint32 attr;                // 0x10
    uint32 option;              // 0x14
};

#include "engine/drawing/renderbase.h"
#include "engine/globals/globals.h"
#include "engine/system/sysfile.h"
#include "engine/zstdlib/ccom.h"
#include "hitman3/gui/saveps2.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
GLOBALMESSAGE CDStatusCallBack(void *pData);

extern ZSysFile *g_pSysFile;

// The concrete factory registers itself with the engine data layer while the
// unit's globals are constructed; the engine only ever calls it through the
// base interface.
class ZGameDataFactory : public ZGameDataFactoryBase {
public:
    ZGameDataFactory() { g_pGameDataFactory = this; }
    virtual void CreateGameData();
    virtual void DestroyGameData();
};

extern ZGameDataFactory GameDataFactory;
extern unsigned char g_GlobalComBuffer[26624];
extern CGlobalCom g_GlobalCom;

extern uint16 demo_playmode;
extern char PowerOffStack[1024];
extern short g_dVideoMode;
extern bool g_bVideoModeSet;
extern bool g_bUseModeSelectMenu;
extern bool g_bSLUSBuild;
extern uint32 *pMemoryEnd;

void ReadPS2SystemFile();
void Run();

extern uint32 g_lSystemSize;
extern uint32 g_lStackSize;
extern uint32 g_lScriptsSize;
extern uint32 g_lCodeSize;
extern uint32 g_lReservedSize;
extern void *g_pCodeStart;
extern void *g_pCodeEnd;
extern void *g_pStackStart;
extern void *g_pSystemStart;
extern bool g_dummy0;

// Defined by engine/system/_ps2/cdread.cpp; the drive status callback uses it.
int32 ZCDRecover();

// ZTexturePS2 is recovered from HITMAN3.ELF STABS. ZPFORMAT and ZTextureBase
// live in engine/drawing/old/ztexturebase.h.
#include "engine/drawing/old/ztexturebase.h"

struct ZTexturePS2 : public ZTextureBase {
    struct {
        uint32 m_lNrColors : 13;    // 0x44:0
        uint32 m_bIsNormalMap : 1;  // 0x45:5
        uint32 m_L : 2;             // 0x45:6
        uint32 m_K : 12;            // 0x46:0
        uint32 m_MMag : 1;          // 0x47:4
        uint32 m_MMin : 3;          // 0x47:5
    };
    uint32 m_lOffsetPaletteData;    // 0x48
    uint32 m_lOffsetTextureData;    // 0x4c
    uint32 m_lMaterialDescription;  // 0x50
    uint8 m_lMipLevels;             // 0x54
    uint8 m_lPad[3];                // 0x55
    uint32 m_lPad2[2];              // 0x58

    uint8 GetMipLevels() const { return m_lMipLevels; }
};

extern ZTexturePS2 *g_pGlobalTexture;

ZTexturePS2 *GetGlobalTexture();

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_ztexturebase_size[(sizeof(ZTextureBase) == 0x44) ? 1 : -1];
typedef char check_ztexturebase_align[(__alignof__(ZTextureBase) == 4) ? 1 : -1];
typedef char check_ztextureps2_size[(sizeof(ZTexturePS2) == 0x60) ? 1 : -1];
typedef char check_ztextureps2_align[(__alignof__(ZTexturePS2) == 4) ? 1 : -1];
typedef char check_ztextureps2_tail[((sizeof(ZTexturePS2) - sizeof(ZTextureBase)) == 0x1c) ? 1 : -1];
#endif

#endif
