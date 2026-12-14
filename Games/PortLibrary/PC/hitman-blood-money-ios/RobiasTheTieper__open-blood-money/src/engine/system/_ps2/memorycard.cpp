#include "engine/system/_ps2/memorycard.h"
#include "engine/system/_ps2/sysfileps2.h"
#include "engine/system/sysinterface.h"
#include "openblood/crt.h"
#include "engine/system/sysfile.h"

extern "C" void *memalign(unsigned int alignment, unsigned int size);
extern "C" void exit(int status) __attribute__((noreturn));

// Full-width Shift JIS start code and first ASCII character for each contiguous range.
struct SJISRange {
    uint16 firstSJIS;
    uint16 firstASCII;
};

static SJISRange ascii_table[] = {
    { 0x824f, '0' },
    { 0x8260, 'A' },
    { 0x8281, 'a' },
};

// Punctuation in ASCII order, with the three alphanumeric ranges omitted.
static uint16 ascii_k_table[] = {
    0x8140,
    0x8149,
    0x8168,
    0x8194,
    0x8190,
    0x8193,
    0x8195,
    0x8166,
    0x8169,
    0x816a,
    0x8196,
    0x817b,
    0x8143,
    0x817c,
    0x8144,
    0x815e,
    0x8146,
    0x8147,
    0x8171,
    0x8181,
    0x8172,
    0x8148,
    0x8197,
    0x816d,
    0x818f,
    0x816e,
    0x814f,
    0x8151,
    0x8165,
    0x816f,
    0x8162,
    0x8170,
    0x8150,
};

// 0x002b926c: strtosjis (336 bytes)
void strtosjis(char *dest, const char *string) {
    char *pClear = dest;
    for (int i = 31; i >= 0; i--) {
        *pClear++ = 0;
        *pClear++ = 0;
    }
    // The initial value comes from the original build. Each alphanumeric
    // branch selects its table row before the value is used as an index.
    uint32 range = '0';
    while (*string) {
        uint32 ascii = *string++;
        // Zero selects an alphanumeric range. For punctuation, count the skipped
        // digits and letters plus one so that the first group has a nonzero bias.
        uint32 symbolBias = 0;
        if ((ascii - ' ') < 16) {
            symbolBias = 1;
        } else if ((ascii - '0') < 10) {
            range = 0;
        } else if ((ascii - ':') < 7) {
            symbolBias = 1 + 10;
        } else if ((ascii - 'A') < 26) {
            range = 1;
        } else if ((ascii - '[') < 6) {
            symbolBias = 1 + 10 + 26;
        } else if ((ascii - 'a') < 26) {
            range = 2;
        } else if ((ascii - '{') < 4) {
            symbolBias = 1 + 10 + 26 + 26;
        } else {
            exit(1);
        }
        uint32 sjis;
        if (symbolBias) {
            sjis = ascii_k_table[ascii - symbolBias - (' ' - 1)];
        } else {
            sjis = ascii_table[range].firstSJIS + ascii - ascii_table[range].firstASCII;
        }
        *dest++ = sjis >> 8;
        *dest++ = sjis;
    }
}

// 0x002b93bc: mcEnable (108 bytes)
int mcEnable() {
    int port = 0;
    int slot;
    int ret = -1;

    if (!sceMcInit()) {
        for (; port < 2; port++) {
            // The slot count is queried on each iteration, including the final test.
            for (slot = 0; slot < sceMcGetSlotMax(port); slot++) {
            }
        }
        ret = 1;
    }
    return ret;
}

// 0x002b9428: readFile (172 bytes)
int readFile(int mcport, int mcslot, char *fileName, void *data, int size) {
    int ret = 0;
    int fd = 0;

    sceMcOpen(mcport, mcslot, fileName, SCE_RDONLY);
    sceMcSync(0, 0, &fd);
    if (fd < 0) {
        return fd;
    }
    sceMcRead(fd, data, size);
    sceMcSync(0, 0, &ret);
    // The original checks the descriptor again after the read completes.
    if (fd < 0) {
        return ret;
    }
    sceMcClose(fd);
    sceMcSync(0, 0, &ret);
    return fd;
}

// 0x002b94d4: OpenData (520 bytes)
int OpenData(const STitleInfoPS2 *pInfo, McSavefilePS2 *pUserdata, uint32 iSaveNum, bool bReadData) {
    char dirName[21];
    char dirPattern[sizeof(dirName) + 2];
    int ret = 0;
    sceMcTblGetDir *nextFile = static_cast<sceMcTblGetDir *>(memalign(MEMORY_CARD_DIRECTORY_ALIGNMENT, sizeof(sceMcTblGetDir)));
    g_pSysInterface->BeforeFormat()->SPrintF(dirName, "/%s%s%02d", pInfo->szProductCode,
        pInfo->szDirName, iSaveNum);
    strcpy(dirPattern, dirName);
    strcat(dirPattern, "/*");
    sceMcChdir(pUserdata->iPort, pUserdata->iSlot, dirName, 0);
    sceMcSync(0, 0, &ret);
    if (ret < 0) {
        return ret;
    }
    ret = sceMcGetDir(pUserdata->iPort, pUserdata->iSlot, dirPattern, MC_DIRECTORY_FIRST, 1, nextFile);
    sceMcSync(0, 0, &ret);
    if (ret < 0) {
        return ret;
    }
    // File zero shares the directory's name. Other parts use two-digit filenames.
    do {
        if (strcmp(nextFile->Name, dirName + 1) == 0) {
            pUserdata->size[0] = nextFile->FileSizeByte;
            if (bReadData && pUserdata->data[0]) {
                ret = readFile(pUserdata->iPort, pUserdata->iSlot, nextFile->Name, pUserdata->data[0],
                    pUserdata->size[0]);
            } else {
                pUserdata->size[0] = nextFile->FileSizeByte;
            }
        } else {
            ret = atoi(nextFile->Name);
            if (ret > 0) {
                if (bReadData && pUserdata->data[ret]) {
                    ret = readFile(pUserdata->iPort, pUserdata->iSlot, nextFile->Name, pUserdata->data[ret],
                        pUserdata->size[ret]);
                } else {
                    pUserdata->size[ret] = nextFile->FileSizeByte;
                }
            }
        }
        sceMcGetDir(pUserdata->iPort, pUserdata->iSlot, dirPattern, MC_DIRECTORY_NEXT, 1, nextFile);
        sceMcSync(0, 0, &ret);
    } while (ret > 0);
    return 0;
}

// 0x002b96dc: GetSaveDir (472 bytes)
int GetSaveDir(int mcport, int mcslot, const STitleInfoPS2 *pInfo, bool New, uint32 iSaveNum) {
    char temp[13];
    char *point;
    sceMcTblGetDir *nextFile;
    int lowestSave = 0;
    int ret = 0;
    char *saveNum = "00";

    if (New) {
        nextFile = static_cast<sceMcTblGetDir *>(memalign(MEMORY_CARD_DIRECTORY_ALIGNMENT, sizeof(sceMcTblGetDir)));
        sceMcGetInfo(mcport, mcslot, 0, 0, 0);
        sceMcSync(0, 0, &ret);
        if (ret < 0) {
            return ret;
        }
        strcpy(temp, pInfo->szProductCode);
        ret = sceMcGetDir(mcport, mcslot, "/*", MC_DIRECTORY_FIRST, 1, nextFile);
        sceMcSync(0, 0, &ret);
        if (ret < 0) {
            return ret;
        }
        while (ret != 0) {
            point = strstr(nextFile->Name, temp);
            if (point) {
                strcpy(saveNum, point + 15);
                if (lowestSave == atoi(saveNum)) {
                    lowestSave++;
                    ret = sceMcGetDir(mcport, mcslot, "/*", MC_DIRECTORY_FIRST, 1, nextFile);
                    sceMcSync(0, 0, &ret);
                } else {
                    ret = sceMcGetDir(mcport, mcslot, "/*", MC_DIRECTORY_NEXT, 1, nextFile);
                    sceMcSync(0, 0, &ret);
                }
            } else {
                ret = sceMcGetDir(mcport, mcslot, "/*", MC_DIRECTORY_NEXT, 1, nextFile);
                sceMcSync(0, 0, &ret);
            }
            if (ret <= 0) {
                return lowestSave;
            }
        }
        return 0;
    }
    return iSaveNum;
}

// 0x002b98b4: writeFile (152 bytes)
int writeFile(int mcport, int mcslot, const char *fileName, void *data, int size) {
    int ret = 0;
    int fd = 0;

    sceMcOpen(mcport, mcslot, fileName, SCE_WRONLY | SCE_CREAT);
    sceMcSync(0, 0, &fd);
    if (fd < 0) {
        return fd;
    }
    sceMcWrite(fd, data, size);
    sceMcSync(0, 0, &ret);
    sceMcClose(fd);
    sceMcSync(0, 0, &ret);
    return ret;
}

// 0x002b994c: SaveData (724 bytes)
int SaveData(const STitleInfoPS2 *pInfo, const McSavefilePS2 *pUserdata, bool New, int32 iSaveNum) {
    int ret = 0;
    char dirName[21];
    char fileName[3]; // Two digits and the terminating null.
    sceMcIconSys sIconSys;
    const char *const *pIconName;
    uint32 i;
    int32 iFileSize;
    char *pIcon;
    uint32 loop;

    if (CheckData(pInfo)) {
        return 1;
    }
    if (iSaveNum < 0) {
        iSaveNum = GetSaveDir(pUserdata->iPort, pUserdata->iSlot, pInfo, New, iSaveNum);
        if (iSaveNum < 0) {
            return iSaveNum;
        }
    }
    MakeIconSys(&sIconSys, pInfo);
    g_pSysInterface->BeforeFormat()->SPrintF(dirName, "/%s%s%02d", pInfo->szProductCode,
        pInfo->szDirName, iSaveNum);
    sceMcMkdir(pUserdata->iPort, pUserdata->iSlot, dirName + 1);
    sceMcSync(0, 0, &ret);
    if (ret < 0 && ret != -4) {
        return ret;
    }
    sceMcChdir(pUserdata->iPort, pUserdata->iSlot, dirName, 0);
    sceMcSync(0, 0, &ret);
    if (ret < 0) {
        return ret;
    }
    if (pUserdata->size[0] != 0) {
        writeFile(pUserdata->iPort, pUserdata->iSlot, dirName + 1, pUserdata->data[0], pUserdata->size[0]);
        pIconName = &pInfo->szIconList;
        for (i = 0; i < 3; i++) {
            const char *szIconName = *pIconName;
            if (szIconName) {
                iFileSize = g_pSysFile->GetSize(szIconName, 0);
                if (iFileSize > 0) {
                    pIcon = new char[iFileSize];
                    if (g_pSysFile->Load(szIconName, pIcon, iFileSize, 0, 0) != iFileSize) {
                        return -1;
                    }
                    writeFile(pUserdata->iPort, pUserdata->iSlot, szIconName, pIcon, iFileSize);
                    delete pIcon;
                    pIconName++;
                }
            }
        }
        writeFile(pUserdata->iPort, pUserdata->iSlot, "icon.sys", &sIconSys, sizeof(sceMcIconSys));
    }
    for (loop = 1; loop < McSavefilePS2::FileCount; loop++) {
        if (pUserdata->size[loop] != 0) {
            sprintf(fileName, "%02d", loop);
            writeFile(pUserdata->iPort, pUserdata->iSlot, fileName, pUserdata->data[loop],
                pUserdata->size[loop]);
        }
    }
    sceMcChdir(pUserdata->iPort, pUserdata->iSlot, "/", 0);
    sceMcSync(0, 0, &ret);
    if (ret < 0) {
        return ret;
    }
    return iSaveNum;
}

// 0x002b9c20: CheckData (40 bytes)
// The reference compares the PS2 saved-data magic with itself, discards the
// result and reports success; pInfo is not read by this implementation.

int CheckData(const STitleInfoPS2 *pInfo) {
    strcmp("PS2D", "PS2D");
    return 0;
}

// 0x002b9c48: MakeIconSys (240 bytes)
void MakeIconSys(sceMcIconSys *pIconSys, const STitleInfoPS2 *pInfo) {
    memset(pIconSys, 0, sizeof(sceMcIconSys));
    strcpy(reinterpret_cast<char *>(pIconSys->Head), "PS2D");
    pIconSys->OffsLF = static_cast<uint16>(pInfo->iLineBreak) << 1;
    memcpy(pIconSys->BgColor, pInfo->vBgColor, sizeof(pIconSys->BgColor));
    memcpy(pIconSys->LightDir, pInfo->avLightDir, sizeof(pIconSys->LightDir));
    memcpy(pIconSys->LightColor, pInfo->avLightCol, sizeof(pIconSys->LightColor));
    memcpy(pIconSys->Ambient, pInfo->vAmbient, sizeof(pIconSys->Ambient));
    pIconSys->TransRate = pInfo->lTransparency;
    strtosjis(reinterpret_cast<char *>(pIconSys->TitleName), pInfo->szTitleName);
    strcpy(reinterpret_cast<char *>(pIconSys->FnameView), pInfo->szIconList);
    strcpy(reinterpret_cast<char *>(pIconSys->FnameCopy), pInfo->szIconCopy ? pInfo->szIconCopy : pInfo->szIconList);
    strcpy(reinterpret_cast<char *>(pIconSys->FnameDel), pInfo->szIconDele ? pInfo->szIconDele : pInfo->szIconList);
    memset(pIconSys->Reserve3, 0, sizeof(pIconSys->Reserve3));
}

CMemoryCard g_MemoryCard;

