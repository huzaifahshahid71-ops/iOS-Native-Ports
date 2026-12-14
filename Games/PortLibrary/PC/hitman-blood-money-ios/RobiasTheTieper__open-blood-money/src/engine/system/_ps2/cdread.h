#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM__PS2_CDREAD_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM__PS2_CDREAD_H

#include "openblood/engine_types.h"

// File record filled in by the CD-ROM search service.
typedef struct {
    uint32 lsn;
    uint32 size;
    char name[16];
    uint8 date[8];
    uint32 flag;
} sceCdlFILE;

// Read mode passed to the sector read service.
typedef struct {
    uint8 trycount;
    uint8 spindlctrl;
    uint8 datapattern;
    uint8 pad;
} sceCdRMode;

int32 ZCDBusy(int32 lBlocking);
bool ZCDASStatus();
bool ZCDDriveStable(int32 lBlock);

void EmulatorConvert(char *pName);
void ZCDWaitDVDReady();
void ZCDEnableErrorChecking(bool bEnable);
enum ECdDiscType {
    CD_DISC_TYPE_NONE = 0x00,
    CD_DISC_TYPE_PS2_DVD = 0x14
};

int32 ZCDDiscType();
void ZCDCheckStatus();
void ZCDCheckError();
enum EZCDCallBackCodes {
    ZCDE_NoError = 1,
    ZCDE_TrayOpen = 2,
    ZCDE_NoDisc = 3,
    ZCDE_InvalidDisc = 4,
    ZCDE_Retrying = 5,
    ZCDE_DiscUnreadable = 6,
    ZCDE_WaitingForDrive = 7
};

static const int32 CD_RECOVER_UNKNOWN = 0xbc614e;

int32 ZCDRecover();
void ZCDStripPrefix(const char *pszFilename, char *pNew);
bool ZCDGetFileInfo(const char *pszFilename, sceCdlFILE *pInfo);
bool ZCDGetFileSize(const char *pszFilename, uint32 *size);
bool ZCDGetSector(const char *pszFilename, uint32 *lsn);
int32 ZCDReadFile(const char *pszFilename, void *pBuffer, uint32 lSize, uint32 lOffset);
int32 ZCDReadSectors(uint32 lSector, uint32 lNumSectors, void *pBuffer, bool bBlock);
int32 ZCDASOpen(char *pszFilename);
int32 ZCDASRead(char *pDest, uint32 lSize);

#endif
