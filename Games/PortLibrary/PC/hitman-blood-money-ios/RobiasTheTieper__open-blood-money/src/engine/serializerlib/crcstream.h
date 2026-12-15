#ifndef OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_CRCSTREAM_H
#define OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB_CRCSTREAM_H

#include "openblood/engine_types.h"
#include "engine/serializerlib/streambase.h"

struct SCRCBlock {
    static const int CRC_DATA_SIZE = 16384;
    uint32 iCRC;                                 // 0x0
    uint32 iSize;                                // 0x4
    uint8 aData[CRC_DATA_SIZE];                           // 0x8
};

class ZCRCInputStream : public IInputStream {
public:
    ZCRCInputStream(IInputStream &stream);
    virtual ~ZCRCInputStream() {}
    virtual size_t Read(void *address, const size_t size);

private:
    IInputStream &m_InputStream;                 // 0x4
    uint32 m_iReadOffset;                              // 0x8
    SCRCBlock m_sCRCBlock;                       // 0xc
    bool m_bFinalBlock;                          // 0x4014
    bool m_bDone;                                // 0x4015
};

class ZCRCOutputStream : public IOutputStream {
public:
    ZCRCOutputStream(IOutputStream &stream);
    virtual ~ZCRCOutputStream();
    virtual void Write(const void *address, const size_t size);
    uint32 GetNumOfBytesWritten() const { return m_iBytesWritten; }

private:
    IOutputStream &m_OutputStream;               // 0x4
    uint32 m_iBufferedBytes;                              // 0x8
    uint32 m_iBytesWritten;                      // 0xc
    SCRCBlock m_sCRCBlock;                       // 0x10
};

typedef char check_zcrcinputstream_size[(sizeof(void *) != 4 || (sizeof(ZCRCInputStream) == 0x4018)) ? 1 : -1];
typedef char check_zcrcoutputstream_size[(sizeof(void *) != 4 || (sizeof(ZCRCOutputStream) == 0x4018)) ? 1 : -1];

#endif
