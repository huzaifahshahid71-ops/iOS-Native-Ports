#include "engine/serializerlib/crcstream.h"
#include "openblood/crt.h"

extern "C" unsigned long crc32(unsigned long crc, const unsigned char *buf, unsigned int len);

// 0x001658cc: ZCRCOutputStream::ZCRCOutputStream (28 bytes)
ZCRCOutputStream::ZCRCOutputStream(IOutputStream &stream) : m_OutputStream(stream) {
    m_iBufferedBytes = 0;
    m_iBytesWritten = 0;
}

// 0x001658e8: ZCRCOutputStream::~ZCRCOutputStream (248 bytes)
// 0x001659e0: ZCRCOutputStream::~ZCRCOutputStream (252 bytes)
ZCRCOutputStream::~ZCRCOutputStream() {
    memset(&m_sCRCBlock.aData[m_iBufferedBytes], SCRCBlock::CRC_DATA_SIZE - m_iBufferedBytes, 0);
    m_sCRCBlock.iSize = m_iBufferedBytes;

    m_sCRCBlock.iCRC = crc32(0, m_sCRCBlock.aData, SCRCBlock::CRC_DATA_SIZE);
    m_sCRCBlock.iCRC = crc32(m_sCRCBlock.iCRC, reinterpret_cast<const unsigned char *>(&m_sCRCBlock.iSize), sizeof(m_sCRCBlock.iSize));

    m_OutputStream.Write(&m_sCRCBlock.iCRC, sizeof(m_sCRCBlock.iCRC));
    m_OutputStream.Write(m_sCRCBlock.aData, SCRCBlock::CRC_DATA_SIZE);
    m_OutputStream.Write(&m_sCRCBlock.iSize, sizeof(m_sCRCBlock.iSize));
}

// 0x00165adc: ZCRCOutputStream::Write (320 bytes)
void ZCRCOutputStream::Write(const void *address, size_t size) {
    m_iBytesWritten += size;

    while (size != 0) {
        uint32 lBytesToCopy = size;
        if (m_iBufferedBytes + size > SCRCBlock::CRC_DATA_SIZE) {
            lBytesToCopy = SCRCBlock::CRC_DATA_SIZE - m_iBufferedBytes;
        }
        memcpy(&m_sCRCBlock.aData[m_iBufferedBytes], address, lBytesToCopy);
        m_iBufferedBytes += lBytesToCopy;
        address = static_cast<const char *>(address) + lBytesToCopy;
        size -= lBytesToCopy;
        if (m_iBufferedBytes == SCRCBlock::CRC_DATA_SIZE) {
            m_sCRCBlock.iSize = m_iBufferedBytes;
            m_sCRCBlock.iCRC = crc32(0, m_sCRCBlock.aData, SCRCBlock::CRC_DATA_SIZE);
            m_sCRCBlock.iCRC = crc32(m_sCRCBlock.iCRC, reinterpret_cast<const unsigned char *>(&m_sCRCBlock.iSize), sizeof(m_sCRCBlock.iSize));
            m_OutputStream.Write(&m_sCRCBlock.iCRC, sizeof(m_sCRCBlock.iCRC));
            m_OutputStream.Write(m_sCRCBlock.aData, SCRCBlock::CRC_DATA_SIZE);
            m_OutputStream.Write(&m_sCRCBlock.iSize, sizeof(m_sCRCBlock.iSize));
            m_iBufferedBytes = 0;
        }
    }
}

// 0x00165c1c: ZCRCInputStream::ZCRCInputStream (36 bytes)
ZCRCInputStream::ZCRCInputStream(IInputStream &stream) : m_InputStream(stream) {
    m_bDone = false;
    m_bFinalBlock = false;
    m_iReadOffset = SCRCBlock::CRC_DATA_SIZE;
}

// 0x00165c40: ZCRCInputStream::Read (460 bytes)
size_t ZCRCInputStream::Read(void *address, const size_t size) {
    char *pData = static_cast<char *>(address);
    uint32 lBytesRemaining = size;

    while (lBytesRemaining != 0 && !m_bDone) {
        if (m_iReadOffset == SCRCBlock::CRC_DATA_SIZE) {
            bool bError;
            uint32 iCRC;

            bError = m_InputStream.Read(&m_sCRCBlock.iCRC, sizeof(m_sCRCBlock.iCRC)) != sizeof(m_sCRCBlock.iCRC);
            bError = bError || m_InputStream.Read(m_sCRCBlock.aData, SCRCBlock::CRC_DATA_SIZE) != SCRCBlock::CRC_DATA_SIZE;
            bError = bError || m_InputStream.Read(&m_sCRCBlock.iSize, sizeof(m_sCRCBlock.iSize)) != sizeof(m_sCRCBlock.iSize);

            iCRC = crc32(0, m_sCRCBlock.aData, SCRCBlock::CRC_DATA_SIZE);
            iCRC = crc32(iCRC, reinterpret_cast<const unsigned char *>(&m_sCRCBlock.iSize), sizeof(m_sCRCBlock.iSize));

            bError = bError || m_sCRCBlock.iCRC != iCRC;

            if (bError) {
                return -1;
            }

            if (m_sCRCBlock.iSize != SCRCBlock::CRC_DATA_SIZE) {
                m_bFinalBlock = true;
            }

            m_iReadOffset = 0;
        }

        uint32 lBytesToRead = SCRCBlock::CRC_DATA_SIZE - m_iReadOffset < lBytesRemaining
            ? SCRCBlock::CRC_DATA_SIZE - m_iReadOffset
            : lBytesRemaining;

        if (m_bFinalBlock) {
            if (m_sCRCBlock.iSize - m_iReadOffset < lBytesToRead) {
                lBytesToRead = m_sCRCBlock.iSize - m_iReadOffset;
                m_bDone = true;
            }
        }

        memcpy(pData, &m_sCRCBlock.aData[m_iReadOffset], lBytesToRead);
        m_iReadOffset += lBytesToRead;
        lBytesRemaining -= lBytesToRead;
        pData += lBytesToRead;
    }

    return size - lBytesRemaining;
}

// 0x0043e6cc: ZCRCInputStream::~ZCRCInputStream (16 bytes)
// 0x0043e6dc: ZCRCInputStream::~ZCRCInputStream (32 bytes)
// Both are emitted by the compiler from the inline destructor in crcstream.h.

