#include "hitman3/hitman3/_ps2/startup.h"
#include "engine/system/debugbreak.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/drawing/old/_ps2/renderps2.h"
#include "engine/drawing/renderdrawbase.h"
#include "engine/startup/_ps2/zerrormessages.h"
#include "engine/system/_ps2/newsysinputps2.h"
#include "engine/system/_ps2/sysfileps2.h"
#include "engine/system/_ps2/sysinterfaceps2.h"
#include "engine/system/_ps2/sysmemps2.h"
#include "engine/system/sync.h"
#include "engine/system/_ps2/stackpointer.h"
#include "common/basic/zcomponentgloballist.h"
#include "openblood/crt.h"
#include "engine/system/_ps2/ps2registers.h"
#include "engine/system/_ps2/cdread.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zstring.h"

extern void *g_pGlobalCom;
extern void (*ZCDErrorCallBack)(uint32 lError);
bool LoadModule(char *pszFile, int argc, const char *argv);

extern "C" void MathLink();
extern "C" int EnableIntc(int iCause);
extern "C" int EnableDmac(int iChannel);
extern "C" int sceSifInitRpc(int iMode);
extern "C" int sceSifInitIopHeap();
extern "C" int sceSifLoadFileReset();
extern "C" int sceSifRebootIop(const char *pszImage);
extern "C" int sceSifSyncIop();
extern "C" int sceCdInit(int iMode);
extern "C" int sceCdGetDiskType();
extern "C" int sceCdMmode(int iMode);
extern "C" int sceFsReset();

extern "C" int WaitSema(int semaphoreId);
extern "C" int iSignalSema(int semaphoreId);
extern "C" int sceCdPowerOff(int *result);

extern "C" int FlushCache(int operation);

typedef uint32 MIPSInstruction;

extern "C" MIPSInstruction fptosi[];
extern "C" MIPSInstruction fptoui[];
extern "C" MIPSInstruction fptodp[];
extern "C" MIPSInstruction litodp[];
extern "C" MIPSInstruction __fixsfdi[];
extern "C" MIPSInstruction __fixunssfdi[];
extern "C" MIPSInstruction __floatdisf[];
static const MIPSInstruction BREAK_INSTRUCTION = 0x0000000D;
static const int SOFT_CONVERSION_PATCH_INDEX = 4;
static const int WRITEBACK_DATA_CACHE = 0;

extern int remfptosi;
extern int remfptoui;
extern int remfptodp;
extern int remlitodp;
extern int rem__fixsfdi;
extern int rem__fixunssfdi;
extern int rem__floatdisf;
extern volatile bool g_bRemSoftConversionsStatus;

extern "C" int sceDmaReset(int mode);
extern "C" int sceDmaGetEnv(sceDmaEnv *env);
extern "C" int sceDmaPutEnv(sceDmaEnv *env);
extern "C" int sceGsResetPath();

extern "C" int CreateSema(SemaParam *param);
extern "C" int CreateThread(ThreadParam *param);
extern "C" int StartThread(int threadId, void *arg);
extern "C" int sceCdPOffCallback(void (*callback)(void *), void *arg);

// The global pointer that the platform ABI keeps in $28.
extern "C" char _gp;

// Load address of the executable's code segment.
static const uint32 CODE_START = 0x00100000;

uint16 demo_playmode = 0;
extern const int32 _stack = 0x1fc1800;
extern const int32 _stack_size = 256000;
bool g_dummy0 = false;
uint32 g_lCodeSize = 0;
uint32 g_lStackSize = 256000;
uint32 g_lSystemSize = 102400;
void *g_pBeforeGlobalConstructors = 0;
void *g_pCodeEnd = 0;
void *g_pCodeStart = 0;
void *g_pStackStart = 0;
void *g_pSystemStart = 0;

char PowerOffStack[1024];
ZTexturePS2 *g_pGlobalTexture = 0;
short g_dVideoMode = 2;
bool g_bVideoModeSet = false;
bool g_bUseModeSelectMenu = false;
bool g_bSLUSBuild = false;
// Top of the 32 MB main memory the startup code hands out.
static const uint32 EE_MAIN_RAM_END = 0x02000000;
uint32 *pMemoryEnd = reinterpret_cast<uint32 *>(EE_MAIN_RAM_END);
ZGameDataFactory GameDataFactory;

// 0x00100280: __cxa_pure_virtual (12 bytes)
void __cxa_pure_virtual() {
    ZDebugBreak();
}

// 0x0010028c: abort (12 bytes)
void abort() {
    ZDebugBreak();
}

// 0x00100298: GetGlobalTexture (12 bytes)
ZTexturePS2 *GetGlobalTexture() {
    return g_pGlobalTexture;
}

// 0x001002a4: DevInit (60 bytes)
void DevInit() {
    sceDmaReset(1);
    sceDmaEnv denv;
    sceDmaGetEnv(&denv);
    denv.notify = 0x100;
    sceDmaPutEnv(&denv);
    sceGsResetPath();
}

// The allocator entry points are trampolines ending in a jump to the reentrant
// implementation; that jump is the word the debug build replaces.
static const int MEMORY_PATCH_INDEX = 6;

int remmalloc = ((const MIPSInstruction *)malloc)[MEMORY_PATCH_INDEX];
int remfree = ((const MIPSInstruction *)free)[MEMORY_PATCH_INDEX];

// 0x001002e0: SetBackGroundColor (52 bytes)
uint32 SetBackGroundColor(uint32 lColor) {
    static uint32 lRemColor;
    uint32 lRetColor = lRemColor;
    lRemColor = lColor;
    *reinterpret_cast<volatile uint64 *>(GS_BGCOLOR_ADDRESS) = static_cast<uint64>(lColor & 0x00ffffff);
    return lRetColor;
}

// Original words of the software float conversion helpers that
// DisableSoftConversions replaces and restores.
int remfptosi = fptosi[SOFT_CONVERSION_PATCH_INDEX];
int remfptoui = fptoui[SOFT_CONVERSION_PATCH_INDEX];
int remfptodp = fptodp[SOFT_CONVERSION_PATCH_INDEX];
int remlitodp = litodp[SOFT_CONVERSION_PATCH_INDEX];
int rem__fixsfdi = __fixsfdi[SOFT_CONVERSION_PATCH_INDEX];
int rem__fixunssfdi = __fixunssfdi[SOFT_CONVERSION_PATCH_INDEX];
int rem__floatdisf = __floatdisf[SOFT_CONVERSION_PATCH_INDEX];
volatile bool g_bRemSoftConversionsStatus = false;

// 0x00100314: DisableSoftConversions (256 bytes)
bool DisableSoftConversions(bool bStatus) {
    volatile bool bRet;
    if (g_bRemSoftConversionsStatus == bStatus) {
        return bStatus;
    }
    bRet = g_bRemSoftConversionsStatus;
    g_bRemSoftConversionsStatus = bStatus;
    if (bStatus) {
        fptoui[SOFT_CONVERSION_PATCH_INDEX] = BREAK_INSTRUCTION;
        fptodp[SOFT_CONVERSION_PATCH_INDEX] = BREAK_INSTRUCTION;
        litodp[SOFT_CONVERSION_PATCH_INDEX] = BREAK_INSTRUCTION;
        fptosi[SOFT_CONVERSION_PATCH_INDEX] = BREAK_INSTRUCTION;
        __fixsfdi[SOFT_CONVERSION_PATCH_INDEX] = BREAK_INSTRUCTION;
        __fixunssfdi[SOFT_CONVERSION_PATCH_INDEX] = BREAK_INSTRUCTION;
        __floatdisf[SOFT_CONVERSION_PATCH_INDEX] = BREAK_INSTRUCTION;
    } else {
        fptoui[SOFT_CONVERSION_PATCH_INDEX] = remfptoui;
        fptodp[SOFT_CONVERSION_PATCH_INDEX] = remfptodp;
        litodp[SOFT_CONVERSION_PATCH_INDEX] = remlitodp;
        fptosi[SOFT_CONVERSION_PATCH_INDEX] = remfptosi;
        __fixsfdi[SOFT_CONVERSION_PATCH_INDEX] = rem__fixsfdi;
        __fixunssfdi[SOFT_CONVERSION_PATCH_INDEX] = rem__fixunssfdi;
        __floatdisf[SOFT_CONVERSION_PATCH_INDEX] = rem__floatdisf;
    }
    FlushCache(WRITEBACK_DATA_CACHE);
    return bRet;
}

// 0x00100414: ReadPS2SystemFile (360 bytes)
void ReadPS2SystemFile() {
    const char *systemName = "cdrom0:\\SYSTEM.CNF";
    char pBuffer[512];
    int32 size = g_pSysFile->GetSize(systemName, false);
    char *p;
    char result[20];
    if (size) {
        g_pSysFile->Load(systemName, pBuffer, size, 0, false);
        pBuffer[size] = 0;
    }
    if (!g_bVideoModeSet) {
        char *pSerial = strstr(pBuffer, "_509.92");
        g_bUseModeSelectMenu = pSerial != 0;
        p = strstr(pBuffer, "VMODE");
        if (p) {
            p = strchr(p, '=');
            if (p) {
                p++;
                while (*p == ' ') {
                    p++;
                }
                if (strncmp(p, "PAL", 3) == 0) {
                    g_dVideoMode = 1;
                }
            }
        }
    }
    ZHM3SavePS2::ReadProductCode(pBuffer);
    p = strstr(pBuffer, "BOOT2");
    if (p) {
        p = strchr(p, '\\');
        if (p) {
            if (strncmp(p + 1, "SLUS", 4) == 0) {
                g_bSLUSBuild = 1;
            }
        }
    }
}

// Scene value store: the game keeps its global variables in this arena.
unsigned char g_GlobalComBuffer[26624];
CGlobalCom g_GlobalCom(g_GlobalComBuffer, sizeof(g_GlobalComBuffer));

// 0x0010057c: Run (320 bytes)
void Run() {
    memset(g_pStackStart, 0x5d, g_lStackSize);
    ZSetStackPointer(pMemoryEnd);
    ZComponentGlobalList::Instance().CreateComponents(1);
    new ZSysFilePS2();
    new ZSysInterfacePS2(0);
    ZComponentGlobalList::Instance().CreateComponents(0);
    ZSyncMemory();
    SysInput::Initialize();
    ZSyncMemory();
    EnableIntc(4);
    EnableIntc(5);
    EnableDmac(0);
    EnableDmac(1);
    ReadPS2SystemFile();
    g_pSysInterface->Init();
    g_pSysInterface->SetProgressBarRect(0.1f, 0.221f, 0.8f, 0.004f);
    LoadAlwaysGFX();
    g_pSysInterface->RunMain("@host0:main.ini");
}

// 0x001006bc: CDStatusCallBack (152 bytes)
GLOBALMESSAGE CDStatusCallBack(void *pData) {
    GLOBALMESSAGE lErrorCode = NONE;
    int32 lZCDError = *static_cast<int32 *>(pData);
    if (lZCDError < 0) {
        lZCDError &= 0x7fffffff;
        *static_cast<int32 *>(pData) = lZCDError;
    } else {
        lZCDError = ZCDRecover();
    }
    switch (lZCDError) {
    case ZCDE_NoError:
        lErrorCode = NONE;
        break;
    case ZCDE_TrayOpen:
    case ZCDE_NoDisc:
    case ZCDE_InvalidDisc:
        lErrorCode = INSERTDISC;
        break;
    case ZCDE_Retrying:
        lErrorCode = READRETRY;
        break;
    case ZCDE_DiscUnreadable:
        lErrorCode = READERROR;
        break;
    case ZCDE_WaitingForDrive:
        lErrorCode = WAITSTABLE;
        break;
    }
    return lErrorCode;
}

// 0x00100754: CDErrorCallBack (76 bytes)
void CDErrorCallBack(uint32 lError) {
    if (g_pRenderDll) {
        uint32 lErrorStatus = lError | 0x80000000;
        g_pRenderDll->SetGlobalMessage(CDStatusCallBack, &lErrorStatus);
    }
}

// 0x001007a0: ParseCommandLineOptions (192 bytes)
void ParseCommandLineOptions(int argc, char **argv) {
    for (uint32 i = 1; i < argc; i++) {
        char *pArg = argv[i];
        if (!strcasecmp(pArg, "VPAL")) {
            g_dVideoMode = 1;
            g_bVideoModeSet = 1;
        } else if (!strcasecmp(pArg, "VNTSC")) {
            g_dVideoMode = 2;
            g_bVideoModeSet = true;
        }
    }
}

// 0x00100860: PreGlobalConstructors (40 bytes)
void PreGlobalConstructors() {
    g_pBeforeGlobalConstructors = malloc(1);
    free(g_pBeforeGlobalConstructors);
}

// 0x00100888: PowerOffThread (56 bytes)
void PowerOffThread(void *arg) {
    int powerOffSemaphore = reinterpret_cast<int>(arg);
    for (;;) {
        WaitSema(powerOffSemaphore);
        int result;
        while (!sceCdPowerOff(&result) || result) {
        }
    }
}

// 0x001008c0: PowerOffHandler (20 bytes)
void PowerOffHandler(void *arg) {
    iSignalSema(reinterpret_cast<int>(arg));
}

// 0x001008d4: SetupPowerOff (148 bytes)
void SetupPowerOff() {
    ThreadParam tparam;
    SemaParam sparam;
    sparam.initCount = 0;
    sparam.maxCount = 1;
    sparam.option = 0;
    int sid = CreateSema(&sparam);
    tparam.stackSize = sizeof(PowerOffStack);
    tparam.gpReg = &_gp;
    tparam.entry = PowerOffThread;
    tparam.stack = PowerOffStack;
    tparam.initPriority = 1;
    int tid = CreateThread(&tparam);
    StartThread(tid, reinterpret_cast<void *>(sid));
    sceCdPOffCallback(PowerOffHandler, reinterpret_cast<void *>(sid));
}

// 0x00100968: main (524 bytes)
int main(int argc, char **argv) {
    if (g_dummy0) {
        MathLink();
    }
    g_pSystemStart = malloc(g_lSystemSize);
    int32 lGlacierSize = reinterpret_cast<uint32>(pMemoryEnd) - reinterpret_cast<uint32>(g_pSystemStart) - g_lStackSize;
    lGlacierSize -= g_lSystemSize;
    lGlacierSize -= 0x3c00;
    g_lGlacierMemSize = lGlacierSize;
    g_pGlacierMem = static_cast<char *>(malloc(g_lGlacierMemSize));
    if (!g_pGlacierMem) {
        ZDebugBreak();
    }
    memset(g_pGlacierMem, 0x5a, g_lGlacierMemSize);
    free(g_pSystemStart);
    g_pCodeStart = reinterpret_cast<void *>(CODE_START);
    g_pCodeEnd = g_pSystemStart;
    g_pStackStart = reinterpret_cast<void *>(reinterpret_cast<uintptr>(pMemoryEnd) - g_lStackSize);
    g_pGlobalCom = &g_GlobalCom;
    g_lCodeSize = reinterpret_cast<uint32>(g_pCodeEnd) - reinterpret_cast<uint32>(g_pCodeStart);
    ZCDErrorCallBack = CDErrorCallBack;
    while (!sceSifRebootIop("cdrom0:\\IOP\\IOPRP310.IMG;1")) {
    }
    while (!sceSifSyncIop()) {
    }
    sceSifInitRpc(0);
    sceSifInitIopHeap();
    sceSifLoadFileReset();
    sceCdInit(0);
    int32 lDiscType = sceCdGetDiskType();
    if (lDiscType == CD_DISC_TYPE_PS2_DVD) {
        sceCdMmode(2);
    } else {
        sceCdMmode(1);
    }
    sceFsReset();
    DevInit();
    sceSifInitRpc(0);
    SetupPowerOff();
    if (!LoadModule("iop/SIO2MAN.IRX", 0, 0) || !LoadModule("iop/PADMAN.IRX", 0, 0)) {
        ZDebugBreak();
    }
    SysInput::StartUp();
    ParseCommandLineOptions(argc, argv);
    ZSyncMemory();
    Run();
    return 0;
}

// 0x00100b74: SetupMemoryBuffers (412 bytes)
void SetupMemoryBuffers(const char *pSceneName) {
    ZOldDrawBase *pDraw = static_cast<ZOldDrawBase *>(&IDraw::Instance());
    ZRenderPS2 *pRender = static_cast<ZRenderPS2 *>(g_pSysInterface->WindowFirst);
    if (stristr(pSceneName, "hideout_")) {
        pRender->SetChainSizes(0x16000, 0x10600, 0x4000);
        return;
    }
    const char *pLevelName = stristr(pSceneName, "_MAIN");
    if (pLevelName) {
        uint32 lLevel = atoi(pLevelName - 2);
        switch (lLevel) {
        case 5:
            pDraw->SetMemorySize(0x360000);
            break;
        case 6:
            pDraw->SetMemorySize(0x300000);
            pRender->SetChainSizes(0x8000, 0x600, 0x4000);
            break;
        case 9:
            pDraw->SetMemorySize(0x388000);
            break;
        case 10:
            pDraw->SetMemorySize(0x2e0000);
            break;
        case 11:
            pDraw->SetMemorySize(0x2f0000);
            break;
        case 12:
            pDraw->SetMemorySize(0x340000);
            break;
        }
    }
    const char *pNewsName = stristr(pSceneName, "_news");
    if (pNewsName) {
        pDraw->SetMemorySize(0x168000);
        pRender->SetChainSizes(0xE000, 0x600, 0x4000);
    }
}

// 0x00100d10: GetLevelScriptExtraSize (424 bytes)
int32 GetLevelScriptExtraSize(const char *pName) {
    if (stristr(pName, "Hideout.ps2")) {
        return 0x19000;
    }
    if (stristr(pName, "M00.ps2")) {
        return 0x1b800;
    }
    if (stristr(pName, "M01.ps2")) {
        return 0x1b800;
    }
    if (stristr(pName, "M02.ps2")) {
        return 0x25800;
    }
    if (stristr(pName, "M03.ps2")) {
        return 0x1f400;
    }
    if (stristr(pName, "M04.ps2")) {
        return 0x19000;
    }
    if (stristr(pName, "M05.ps2")) {
        return 0x14000;
    }
    if (stristr(pName, "M06.ps2")) {
        return 0x2d000;
    }
    if (stristr(pName, "M08.ps2")) {
        return 0x32000;
    }
    if (stristr(pName, "M09.ps2")) {
        return 0x23000;
    }
    if (stristr(pName, "M10.ps2")) {
        return 0x2f800;
    }
    if (stristr(pName, "M11.ps2")) {
        return 0x26800;
    }
    if (stristr(pName, "M12.ps2")) {
        return 0x1d800;
    }
    return stristr(pName, "M13.ps2") ? 0x32000 : 0;
}

// 0x00100eb8: __static_initialization_and_destruction_0 (540 bytes)
// Regenerated by GCC from the dynamically initialized globals above, in
// source order.

// 0x001010d4: global constructors keyed to demo_playmode (28 bytes)
// Regenerated by GCC; the key is the unit's first global.

// 0x001010f0: global destructors keyed to demo_playmode (28 bytes)
// Regenerated by GCC.

// 0x004381f8: ZGameDataFactory::CreateGameData (56 bytes)
void ZGameDataFactory::CreateGameData() {
    g_pGameData = new ZHM3GameData();
}

// 0x00438230: ZGameDataFactory::DestroyGameData (64 bytes)
void ZGameDataFactory::DestroyGameData() {
    if (g_pGameData) {
        delete g_pGameData;
        g_pGameData = 0;
    }
}

