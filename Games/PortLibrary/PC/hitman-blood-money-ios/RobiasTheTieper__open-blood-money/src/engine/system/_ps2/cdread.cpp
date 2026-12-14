#include "engine/system/_ps2/cdread.h"
#include "openblood/crt.h"

// Sector staging buffer for reads that are not aligned to a sector boundary.
char buf[2048];

typedef void (*ZCDErrorCallback)(int32 lError);

ZCDErrorCallback ZCDErrorCallBack = 0;
bool g_bWaitForDriveReady = false;
int32 g_RetryCnt = 0;
bool g_bErrorChecking = false;
int32 g_lZCDErrorState = 0;
bool g_bOpenDuringRetry = false;
bool g_bNewReadAttempt = false;
bool g_bBadDisc = false;
int32 g_lErrorRetry_State = 0;
uint32 g_lErrorRetry_SectorNr = 0;
uint32 g_lErrorRetry_NumSectors = 0;
char g_szErrorRetryFilename[256];
void *g_pErrorRetry_pBuffer = 0;
sceCdlFILE *g_pErrorRetry_pFileInfo = 0;
uint32 g_lASStartSector = 0;
uint32 g_lASCurrentOffset = 0;

extern "C" {
int sceCdGetDiskType(void);
int sceCdSync(int mode);
int sceCdStatus(void);
int sceCdGetError(void);
int sceCdSearchFile(sceCdlFILE *pFile, const char *pszName);
int sceCdRead(uint32 lSector, uint32 lNumSectors, void *pBuffer, sceCdRMode *pMode);
}
void SetLoadPercent(uint32 lCurrentSize, uint32 lTotalSize);
extern bool g_bPartialLoadEnabled;

// 0x002b869c: EmulatorConvert (68 bytes)
void EmulatorConvert(char *pName) {
    if (!pName)
        return;

    while (*pName) {
        if (*pName == '-')
            *pName = '_';
        pName++;
    }
}

// 0x002b86e0: ZCDWaitDVDReady (8 bytes)
void ZCDWaitDVDReady() {}

// 0x002b86e8: ZCDEnableErrorChecking (16 bytes)
void ZCDEnableErrorChecking(bool bEnable) {
    g_bErrorChecking = bEnable;
}

// The recovered SDK headers do not carry a prototype for the disk-ready
// service yet, so state its original C interface and result codes here.
extern "C" int sceCdDiskReady(int nMode);

enum ECdDiskReady {
    CD_DISK_READY_COMPLETE = 0,
    CD_DISK_READY_IN_PROGRESS = 1,
    CD_DISK_READY_NOT_READY = 2
};

// 0x002b86f8: ZCDDriveStable (36 bytes)
bool ZCDDriveStable(int32 lBlock) {
    return sceCdDiskReady(1) == CD_DISK_READY_NOT_READY;
}

// 0x002b871c: ZCDDiscType (20 bytes)
int ZCDDiscType() {
    return sceCdGetDiskType();
}

enum ECdStatus {
    CD_STATUS_STOP = 0,
    CD_STATUS_SHELL_OPEN = 1
};

// 0x002b8730: ZCDCheckStatus (104 bytes)
void ZCDCheckStatus() {
    if (!g_bErrorChecking)
        return;

    if (sceCdStatus() != CD_STATUS_SHELL_OPEN)
        return;

    g_lZCDErrorState = 0;

    if (ZCDErrorCallBack)
        ZCDErrorCallBack(ZCDE_TrayOpen);
    else
        printf("CDError %d \n", ZCDE_TrayOpen);
}

enum ECdReadError {
    CD_ERROR_NONE = 0,
    CD_ERROR_RETRYABLE = 0x31
};

// 0x002b8798: ZCDCheckError (424 bytes)
void ZCDCheckError() {
    int32 lErr;

    if (!g_bErrorChecking)
        return;

    g_bNewReadAttempt = false;
    lErr = sceCdGetError();
    if (!lErr)
        return;

    if (lErr == CD_ERROR_RETRYABLE) {
        g_bWaitForDriveReady = true;
        do {
            if (ZCDErrorCallBack)
                ZCDErrorCallBack(ZCDE_TrayOpen);
            else
                printf("CDError %d \n", ZCDE_TrayOpen);
        } while (g_bWaitForDriveReady);

        g_RetryCnt = 0;
        do {
            g_bOpenDuringRetry = false;
            if (ZCDErrorCallBack)
                ZCDErrorCallBack(ZCDE_Retrying);
            else
                printf("CDError %d \n", ZCDE_Retrying);
            if (g_bNewReadAttempt)
                g_lZCDErrorState = 10;
        } while (g_bOpenDuringRetry || g_bNewReadAttempt);
    } else {
        g_bWaitForDriveReady = true;
        g_RetryCnt = 0;
        do {
            if (ZCDErrorCallBack)
                ZCDErrorCallBack(ZCDE_Retrying);
            else
                printf("CDError %d \n", ZCDE_Retrying);
        } while (g_bWaitForDriveReady);

        do {
            g_bOpenDuringRetry = false;
            if (ZCDErrorCallBack)
                ZCDErrorCallBack(ZCDE_Retrying);
            else
                printf("CDError %d \n", ZCDE_Retrying);
            if (g_bNewReadAttempt)
                g_lZCDErrorState = 10;
        } while (g_bOpenDuringRetry || g_bNewReadAttempt);
    }
}

// 0x002b8940: ZCDRecover (740 bytes)

int32 ZCDRecover() {
    int32 lZCDError = CD_RECOVER_UNKNOWN;
    int32 lStat = sceCdStatus();

    if (g_bBadDisc) {
        if (lStat == CD_STATUS_SHELL_OPEN)
            g_bBadDisc = false;
        lZCDError = ZCDE_TrayOpen;
    } else if (lStat == CD_STATUS_STOP) {
        lZCDError = ZCDE_TrayOpen;
    } else {
        switch (g_lZCDErrorState) {
        case 0:
            if (lStat == CD_STATUS_SHELL_OPEN)
                lZCDError = ZCDE_TrayOpen;
            else
                lZCDError = ZCDE_WaitingForDrive;
            g_lZCDErrorState++;
            break;

        case 1:
            if (lStat == CD_STATUS_SHELL_OPEN) {
                g_lZCDErrorState = 0;
                lZCDError = ZCDE_TrayOpen;
            } else {
                g_lZCDErrorState++;
                lZCDError = ZCDE_WaitingForDrive;
            }
            break;

        case 2:
            if (lStat == CD_STATUS_SHELL_OPEN) {
                g_lZCDErrorState = 0;
                lZCDError = ZCDE_TrayOpen;
            } else if (ZCDDriveStable(1)) {
                g_lZCDErrorState++;
                lZCDError = ZCDE_WaitingForDrive;
            } else {
                lZCDError = ZCDE_WaitingForDrive;
            }
            break;

        case 3:
            if (lStat == CD_STATUS_SHELL_OPEN) {
                g_lZCDErrorState = 0;
                lZCDError = ZCDE_TrayOpen;
            } else {
                int32 lCode = ZCDDiscType();
                switch (lCode) {
                case CD_DISC_TYPE_PS2_DVD:
                    g_lZCDErrorState = 4;
                    lZCDError = ZCDE_NoError;
                    break;
                case CD_DISC_TYPE_NONE:
                default:
                    lZCDError = ZCDE_TrayOpen;
                    g_lZCDErrorState = 0;
                    g_bBadDisc = true;
                    break;
                }
            }
            break;

        case 4:
            if (lStat == CD_STATUS_SHELL_OPEN) {
                lZCDError = ZCDE_TrayOpen;
                g_lZCDErrorState = 0;
            } else {
                lZCDError = ZCDE_NoError;
                g_lZCDErrorState = 0;
            }
            if (g_bWaitForDriveReady) {
                g_bWaitForDriveReady = false;
                g_lZCDErrorState = 10;
            }
            break;

        case 10:
            if (lStat == CD_STATUS_SHELL_OPEN) {
                g_lZCDErrorState = 0;
                lZCDError = ZCDE_TrayOpen;
            } else {
                if (g_lErrorRetry_State == 2) {
                    sceCdSearchFile(g_pErrorRetry_pFileInfo, g_szErrorRetryFilename);
                } else {
                    sceCdRMode mode;

                    sceCdSync(0);
                    memset(&mode, 0, sizeof(mode));
                    mode.trycount = 0xff;
                    mode.spindlctrl = 1;
                    mode.datapattern = 0;
                    sceCdRead(g_lErrorRetry_SectorNr, g_lErrorRetry_NumSectors, g_pErrorRetry_pBuffer, &mode);
                }
                g_lZCDErrorState++;
                lZCDError = ZCDE_Retrying;
            }
            break;

        case 11: {
            int32 lError;
            bool bFailure;

            sceCdSync(0);
            lError = sceCdGetError();
            bFailure = true;
            switch (lError) {
            case CD_ERROR_NONE:
                bFailure = false;
                break;
            case CD_ERROR_RETRYABLE:
                g_lZCDErrorState = 0;
                g_bOpenDuringRetry = true;
                g_bNewReadAttempt = true;
                return ZCDE_TrayOpen;
            }
            if (!bFailure) {
                lZCDError = ZCDE_NoError;
                g_lZCDErrorState = 0;
                g_bNewReadAttempt = false;
            } else {
                if (g_RetryCnt == 20) {
                    g_lZCDErrorState = 15;
                    lZCDError = ZCDE_DiscUnreadable;
                } else {
                    g_lZCDErrorState = 10;
                    lZCDError = ZCDE_Retrying;
                }
                g_RetryCnt++;
            }
            break;
        }

        case 15:
            if (lStat == CD_STATUS_SHELL_OPEN) {
                g_lZCDErrorState = 0;
                lZCDError = ZCDE_TrayOpen;
                g_RetryCnt = 0;
                g_bOpenDuringRetry = true;
                g_bNewReadAttempt = true;
            } else {
                lZCDError = ZCDE_DiscUnreadable;
            }
            break;
        }
    }
    return lZCDError;
}

// 0x002b8c24: ZCDStripPrefix (104 bytes)
void ZCDStripPrefix(const char *pszFilename, char *pNew) {
    char *pName;
    char *s;

    pName = strchr(pszFilename, ':');
    pName = pName ? pName + 1 : const_cast<char *>(pszFilename);
    strcpy(pNew, pName);

    s = pNew;
    while ((s = strchr(s, '/')) != 0)
        *s = '\\';
}

// 0x002b8c8c: ZCDBusy (20 bytes)
int32 ZCDBusy(int32 lBlocking) {
    return sceCdSync(lBlocking);
}

// 0x002b8ca0: ZCDGetFileInfo (212 bytes)
bool ZCDGetFileInfo(const char *pszFilename, sceCdlFILE *pInfo) {
    char szTemp[256];

    ZCDWaitDVDReady();
    if (!pszFilename)
        return false;

    ZCDCheckStatus();
    ZCDStripPrefix(pszFilename, szTemp);
    g_lErrorRetry_State = 2;
    g_pErrorRetry_pFileInfo = pInfo;
    strcpy(g_szErrorRetryFilename, pszFilename);
    sceCdDiskReady(0);

    if (!sceCdSearchFile(pInfo, szTemp)) {
        EmulatorConvert(szTemp);
        strcpy(g_szErrorRetryFilename, szTemp);

        if (!sceCdSearchFile(pInfo, szTemp)) {
            ZCDCheckError();
            return false;
        }
    }
    return true;
}

// 0x002b8d74: ZCDGetFileSize (92 bytes)
bool ZCDGetFileSize(const char *pszFilename, uint32 *size) {
    sceCdlFILE i;

    ZCDWaitDVDReady();
    if (ZCDGetFileInfo(pszFilename, &i)) {
        *size = i.size;
        return true;
    }
    *size = 0;
    return false;
}

// 0x002b8dd0: ZCDGetSector (72 bytes)
bool ZCDGetSector(const char *pszFilename, uint32 *lsn) {
    sceCdlFILE i;

    if (ZCDGetFileInfo(pszFilename, &i)) {
        *lsn = i.lsn;
        return true;
    }
    *lsn = 0;
    return false;
}

// 0x002b8e18: ZCDReadFile (544 bytes)
int32 ZCDReadFile(const char *pszFilename, void *pBuffer, uint32 lSize, uint32 lOffset) {
    uint32 lStartSector;
    uint32 lFileSize;

    ZCDWaitDVDReady();
    if (!ZCDGetSector(pszFilename, &lStartSector))
        return -1;

    lFileSize = 0;
    if (lSize != 0)
        lFileSize = lSize;
    else {
        if (!ZCDGetFileSize(pszFilename, &lFileSize))
            return -1;
        lSize = lFileSize;
    }

    if (lOffset) {
        uint32 lByteOffset;

        lStartSector += lOffset >> 11;
        lByteOffset = lOffset & 0x7ff;
        if (lByteOffset) {
            if (!ZCDReadSectors(lStartSector, 1, buf, true))
                return -1;

            memcpy(pBuffer, buf + lByteOffset, 0x800 - lByteOffset);
            pBuffer = static_cast<char *>(pBuffer) + 0x800 - lByteOffset;
            lFileSize -= 0x800 - lByteOffset;
            lStartSector++;
        }
    }

    uint32 lNumSectors = lFileSize >> 11;
    if (lNumSectors) {
        if (g_bPartialLoadEnabled) {
            uint32 lCurrentSector;
            uint32 lEndSector;
            uint32 lLoadNrSectors;
            char *pCurrentBuffer;

            lCurrentSector = lStartSector;
            lEndSector = lCurrentSector + lNumSectors;
            pCurrentBuffer = static_cast<char *>(pBuffer);

            while (lCurrentSector != lEndSector) {
                lLoadNrSectors = 0x40;
                if (lEndSector < lCurrentSector + 0x40)
                    lLoadNrSectors = lEndSector - lCurrentSector;

                if (!ZCDReadSectors(lCurrentSector, lLoadNrSectors, pCurrentBuffer, false))
                    return -1;

                lCurrentSector += lLoadNrSectors;
                sceCdSync(0);
                ZCDCheckError();
                pCurrentBuffer += lLoadNrSectors * 2048;
                SetLoadPercent(pCurrentBuffer - static_cast<char *>(pBuffer), lNumSectors * 2048);
            }
        } else {
            if (!ZCDReadSectors(lStartSector, lNumSectors, pBuffer, true))
                return -1;
        }
    }

    lFileSize -= lNumSectors * 2048;
    if (lFileSize) {
        lStartSector += lNumSectors;
        pBuffer = static_cast<char *>(pBuffer) + lNumSectors * 2048;

        if (!ZCDReadSectors(lStartSector, 1, buf, true))
            return -1;

        memcpy(pBuffer, buf, lFileSize);
    }
    return lSize;
}

// 0x002b9038: ZCDReadSectors (324 bytes)
int32 ZCDReadSectors(uint32 lSector, uint32 lNumSectors, void *pBuffer, bool bBlock) {
    sceCdRMode mode;

    ZCDCheckStatus();
    g_lErrorRetry_State = 1;
    g_lErrorRetry_SectorNr = lSector;
    g_lErrorRetry_NumSectors = lNumSectors;
    g_pErrorRetry_pBuffer = pBuffer;

    memset(&mode, 0, sizeof(mode));
    mode.trycount = 0xff;
    mode.spindlctrl = 1;
    mode.datapattern = 0;

    if (!sceCdRead(lSector, lNumSectors, pBuffer, &mode)) {
        if (!g_bErrorChecking)
            return -1;

        g_bWaitForDriveReady = true;
        do {
            if (ZCDErrorCallBack)
                ZCDErrorCallBack(2);
            else
                printf("CDError %d \n", 2);
        } while (g_bWaitForDriveReady);

        if (ZCDErrorCallBack)
            ZCDErrorCallBack(5);
        else
            printf("CDError %d \n", 5);
    }

    if (bBlock) {
        sceCdSync(0);
        ZCDCheckError();
    }
    return lNumSectors;
}

// 0x002b917c: ZCDASOpen (80 bytes)
int32 ZCDASOpen(char *pszFilename) {
    ZCDEnableErrorChecking(true);
    if (!ZCDGetSector(pszFilename, &g_lASStartSector))
        return -1;
    g_lASCurrentOffset = 0;
    return 1;
}

// 0x002b91cc: ZCDASClose (24 bytes)
int32 ZCDASClose(int32 lHandle) {
    ZCDEnableErrorChecking(false);
}

// 0x002b91e4: ZCDASStatus (32 bytes)
bool ZCDASStatus() {
    return ZCDBusy(1) != 0;
}

// 0x002b9204: ZCDASRead (104 bytes)
int32 ZCDASRead(char *pDest, uint32 lSize) {
    uint32 lSectorOffset = g_lASCurrentOffset >> 11;
    uint32 lNumSectors = lSize >> 11;

    ZCDReadSectors(g_lASStartSector + lSectorOffset, lNumSectors, pDest, false);
    g_lASCurrentOffset += lNumSectors << 11;
    return lNumSectors << 11;
}

