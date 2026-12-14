#include "hitman3/gui/savegamefilestreamsps2.h"
#include "engine/system/_ps2/memorycard.h"
#include "openblood/crt.h"

extern "C" unsigned long crc32(unsigned long crc, const unsigned char *buf, unsigned int len);

enum {
    SAVE_CRC_BLOCK_SIZE = 4096,
    SAVE_FILE_SIZE_UNKNOWN = -1
};

// 0x003bc58c: ZMCOutputStreamPadCRC::ZMCOutputStreamPadCRC (76 bytes)
ZMCOutputStreamPadCRC::ZMCOutputStreamPadCRC(int iPort, int iSlot, const char *pszFileName)
    : ZMCOutputStream(iPort, iSlot, pszFileName) {
    m_iFileCRC = crc32(0, 0, 0);
}

// 0x003bc5d8: ZMCOutputStreamPadCRC::Write (88 bytes)
void ZMCOutputStreamPadCRC::Write(const void *address, const size_t size) {
    ZMCOutputStream::Write(address, size);
    m_iFileCRC = crc32(m_iFileCRC, static_cast<const unsigned char *>(address), size);
}

// 0x003bc630: ZMCOutputStreamPadCRC::Pad (160 bytes)
void ZMCOutputStreamPadCRC::Pad(int iTotalSize) {
    char acPadBlock[SAVE_CRC_BLOCK_SIZE];
    int iBytesToPad = iTotalSize - GetBytesWritten() - static_cast<int>(sizeof(m_iFileCRC));

    memset(acPadBlock, 0, sizeof(acPadBlock));
    while (iBytesToPad >= static_cast<int>(sizeof(acPadBlock))) {
        Write(acPadBlock, sizeof(acPadBlock));
        iBytesToPad -= sizeof(acPadBlock);
    }
    if (iBytesToPad > 0) {
        Write(acPadBlock, iBytesToPad);
    }
    // Include the padding in the CRC, then write the checksum through the base stream.
    ZMCOutputStream::Write(&m_iFileCRC, sizeof(m_iFileCRC));
}

// 0x003bc6d0: ZMCCheckFileCRC::ZMCCheckFileCRC (208 bytes)
ZMCCheckFileCRC::ZMCCheckFileCRC(int iPort, int iSlot, const char *pszFileName)
    : ZMCInputStream(iPort, iSlot, pszFileName) {
    m_iFileSize = SAVE_FILE_SIZE_UNKNOWN;
    if (!ErrorsExist()) {
        MemoryCardDirectoryBuffer fileInfoBuffer;
        sceMcTblGetDir *fileInfo = fileInfoBuffer.Entry();
        int result;

        sceMcGetDir(iPort, iSlot, pszFileName, 0, 1, fileInfo);
        sceMcSync(0, 0, &result);
        if (result > 0) {
            m_iFileSize = fileInfo->FileSizeByte;
        }
    }
    m_iFileCRC = crc32(0, 0, 0);
}

// 0x003bc7a0: ZMCCheckFileCRC::IsValid (260 bytes)
EStatus ZMCCheckFileCRC::IsValid() {
    if (!ErrorsExist() && m_iFileSize != SAVE_FILE_SIZE_UNKNOWN) {
        if (m_iFileSize == 0) {
            return ECRC_MISSMATCH;
        }

        char acBlock[SAVE_CRC_BLOCK_SIZE];
        int iCRCDataSize = m_iFileSize - static_cast<int>(sizeof(m_iFileCRC));
        while (iCRCDataSize >= static_cast<int>(sizeof(acBlock)) && !ErrorsExist()) {
            Read(acBlock, sizeof(acBlock));
            iCRCDataSize -= sizeof(acBlock);
        }
        if (iCRCDataSize > 0 && !ErrorsExist()) {
            Read(acBlock, iCRCDataSize);
        }
        if (!ErrorsExist()) {
            // Read the stored checksum without feeding it back into the running CRC.
            uint32 iFileCRC = 0;
            ZMCInputStream::Read(&iFileCRC, sizeof(iFileCRC));
            if (!ErrorsExist()) {
                return iFileCRC == m_iFileCRC ? ECRC_MATCH : ECRC_MISSMATCH;
            }
        }
    }

    // The game treats read error -3 as a bad checksum. Other read failures are load errors.
    if (ErrorsExist() && GetReadErrorCode() == -3) {
        return ECRC_MISSMATCH;
    }
    return ELOAD_ERROR;
}

// 0x003bc8a4: ZMCCheckFileCRC::Read (112 bytes)
size_t ZMCCheckFileCRC::Read(void *address, const size_t size) {
    size_t lBytesRead = ZMCInputStream::Read(address, size);

    if (!ErrorsExist()) {
        m_iFileCRC = crc32(m_iFileCRC, static_cast<const unsigned char *>(address), size);
    }
    return lBytesRead;
}

// 0x0046b560: ZMCOutputStreamPadCRC::~ZMCOutputStreamPadCRC (36 bytes)
// The deleting destructor at 0x0046b584 (52 bytes) comes from the same definition.
ZMCOutputStreamPadCRC::~ZMCOutputStreamPadCRC() {}

// 0x0046b5b8: ZMCCheckFileCRC::~ZMCCheckFileCRC (36 bytes)
// The deleting destructor at 0x0046b5dc (52 bytes) comes from the same definition.
ZMCCheckFileCRC::~ZMCCheckFileCRC() {}
