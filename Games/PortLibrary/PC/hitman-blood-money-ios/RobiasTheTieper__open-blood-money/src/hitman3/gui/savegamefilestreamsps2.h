#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_SAVEGAMEFILESTREAMSPS2_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_SAVEGAMEFILESTREAMSPS2_H

#include "openblood/engine_types.h"
#include "engine/serializerlib/_ps2/filestreamps2.h"

// Verification result of a save game CRC block.
enum EStatus {
    ECRC_MATCH = 0,
    ECRC_MISSMATCH = 1,
    ELOAD_ERROR = 2
};

// Output stream that appends a CRC32 of every byte written plus a padded
// trailer holding the CRC itself.
class ZMCOutputStreamPadCRC : public ZMCOutputStream {
public:
    ZMCOutputStreamPadCRC(int iPort, int iSlot, const char *pszFileName);
    virtual ~ZMCOutputStreamPadCRC();
    virtual void Write(const void *address, const size_t size);
    void Pad(int iTotalSize);

private:
    uint32 m_iFileCRC; // 0x10
};

// Input stream that verifies a save game against the CRC block written by
// ZMCOutputStreamPadCRC.
class ZMCCheckFileCRC : public ZMCInputStream {
public:
    ZMCCheckFileCRC(int iPort, int iSlot, const char *pszFileName);
    virtual ~ZMCCheckFileCRC();
    EStatus IsValid();

private:
    virtual size_t Read(void *address, const size_t size);

    uint32 m_iFileCRC; // 0x10
    int32 m_iFileSize; // 0x14
};

#endif
