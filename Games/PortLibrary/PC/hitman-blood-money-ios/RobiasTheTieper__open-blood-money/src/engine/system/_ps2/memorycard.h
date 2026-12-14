#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM__PS2_MEMORYCARD_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM__PS2_MEMORYCARD_H

#include "openblood/engine_types.h"

enum MemoryCardType {
    MEMORY_CARD_NONE = 0,
    MEMORY_CARD_PS1 = 1,
    MEMORY_CARD_PS2 = 2,
    MEMORY_CARD_POCKET = 3
};

enum MemoryCardDirectoryMode {
    MC_DIRECTORY_FIRST = 0,
    MC_DIRECTORY_NEXT = 1
};

enum {
    SCE_RDONLY = 0x0001,
    SCE_WRONLY = 0x0002,
    SCE_CREAT = 0x0200,
    MEMORY_CARD_DIRECTORY_ALIGNMENT = 0x40,
    MEMORY_CARD_BLOCK_SHIFT = 10,
    MEMORY_CARD_BLOCK_BYTES = 1 << MEMORY_CARD_BLOCK_SHIFT
};

struct sceMcStDateTime {
    uint8 Resv2;
    uint8 Sec;
    uint8 Min;
    uint8 Hour;
    uint8 Day;
    uint8 Month;
    uint16 Year;
};

struct sceMcTblGetDir {
    sceMcStDateTime Modify;  // 0x00
    sceMcStDateTime Create;  // 0x08
    uint32 FileSizeByte;     // 0x10
    uint16 AttrFile;         // 0x14
    uint16 Reserve1;         // 0x16
    sceMcStDateTime Private; // 0x18
    char Name[32];           // 0x20
};

typedef char check_scemctblgetdir_size[(sizeof(sceMcTblGetDir) == 0x40) ? 1 : -1];

// sceMcGetDir needs a 64-byte aligned entry. The game advances to the next
// boundary even when the buffer is already aligned.
struct MemoryCardDirectoryBuffer {
    char storage[sizeof(sceMcTblGetDir) + MEMORY_CARD_DIRECTORY_ALIGNMENT];

    sceMcTblGetDir *Entry() {
        uintptr start = reinterpret_cast<uintptr>(storage);
        return reinterpret_cast<sceMcTblGetDir *>((start & ~(MEMORY_CARD_DIRECTORY_ALIGNMENT - 1)) + MEMORY_CARD_DIRECTORY_ALIGNMENT);
    }
};

extern "C" {
int sceMcInit();
int sceMcGetSlotMax(int port);
int sceMcSync(int mode, int *cmd, int *result);
int sceMcGetInfo(int port, int slot, int *type, int *freeBlocks, int *format);
int sceMcFormat(int port, int slot);
int sceMcUnformat(int port, int slot);
int sceMcDelete(int port, int slot, const char *name);
int sceMcMkdir(int port, int slot, const char *name);
int sceMcChdir(int port, int slot, const char *name, int *copyBuffer);
int sceMcGetDir(int port, int slot, const char *name, unsigned int flags, unsigned int maxent, sceMcTblGetDir *table);
int sceMcOpen(int port, int slot, const char *name, int mode);
int sceMcClose(int fd);
int sceMcWrite(int fd, const void *buffer, int size);
int sceMcRead(int fd, void *buffer, int size);
int sceMcSeek(int fd, int offset, int whence);
}

typedef float V4[4];

// The debug type information shows an empty generic base; the PS2 title
// description below carries the recovered 0xd0-byte layout.
struct STitleInfo {
};

struct STitleInfoPS2 : STitleInfo {
    const char *szTitleName;   // 0x00
    const char *szDirName;     // 0x04
    const char *szProductCode; // 0x08
    uint32 iLineBreak;         // 0x0c
    const char *szIconList;    // 0x10
    const char *szIconCopy;    // 0x14
    const char *szIconDele;    // 0x18
    V4 avLightDir[3];          // 0x1c
    V4 avLightCol[3];          // 0x4c
    V4 vAmbient;               // 0x7c
    uint32 vBgColor[4][4];     // 0x8c
    uint32 lTransparency;      // 0xcc
};

typedef char check_stitleinfops2_size[(sizeof(void *) != 4 || (sizeof(STitleInfoPS2) == 0xd0)) ? 1 : -1];
typedef char check_stitleinfops2_align[(sizeof(void *) != 4 || (__alignof__(STitleInfoPS2) == 4)) ? 1 : -1];

int CheckData(const STitleInfoPS2 *pInfo);

void strtosjis(char *dest, const char *string);

struct McSavefilePS2;
struct sceMcIconSys;

int GetSaveDir(int mcport, int mcslot, const STitleInfoPS2 *pInfo, bool New, uint32 iSaveNum);
int OpenData(const STitleInfoPS2 *pInfo, McSavefilePS2 *pUserdata, uint32 iSaveNum, bool bReadData);
int SaveData(const STitleInfoPS2 *pInfo, const McSavefilePS2 *pUserdata, bool New, int32 iSaveNum);
void MakeIconSys(sceMcIconSys *pIconSys, const STitleInfoPS2 *pInfo);

class CMemoryCard {
public:
    CMemoryCard() { m_HasJustChangedContents = true; }

private:
    bool m_ErrorsExist;            // 0x00
    bool m_HasChanged;             // 0x01
    bool m_NextSaveGameExists;     // 0x02
    bool m_HasJustChangedContents; // 0x03
    int m_Status;                  // 0x04
    uint32 m_MaxSaveGameId;        // 0x08
    uint32 m_NextSaveGameId;       // 0x0c
    uint32 m_CurrentGameId;        // 0x10
    uint32 m_FileCount;            // 0x14
    int32 m_PaddingFileSize;       // 0x18
    char m_ProductCode[32];        // 0x1c
};

typedef char check_cmemorycard_size[(sizeof(void *) != 4 || (sizeof(CMemoryCard) == 0x3c)) ? 1 : -1];

extern CMemoryCard g_MemoryCard;

#endif
