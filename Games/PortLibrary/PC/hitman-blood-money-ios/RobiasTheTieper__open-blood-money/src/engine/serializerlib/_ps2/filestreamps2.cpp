#include "engine/serializerlib/_ps2/filestreamps2.h"
#include "engine/system/_ps2/memorycard.h"

enum { MC_WRITE_BLOCK_SIZE = 0x4000 };

int ZMCOutputStream::m_lTotalWritten = 0;
int ZMCInputStream::m_lTotalRead = 0;

// Drain the previous request before using the descriptor, then wait for the close.
static inline void CloseCardFile(const int &iFileDescriptor) {
    sceMcSync(0, 0, 0);
    sceMcClose(iFileDescriptor);
    sceMcSync(0, 0, 0);
}

// 0x0016aff4: ZMCOutputStream::ZMCOutputStream (164 bytes)
ZMCOutputStream::ZMCOutputStream(int iPort, int iSlot, const char *pszFileName) {
    m_iBytesWritten = 0;
    sceMcSync(0, 0, 0);
    m_bErrors = sceMcOpen(iPort, iSlot, pszFileName, SCE_CREAT) < 0;
    if (!m_bErrors) {
        sceMcSync(0, 0, &m_iFileDescriptor);
        m_bErrors = m_iFileDescriptor < 0;
    }
}

// 0x0016b098: ZMCOutputStream::Write (220 bytes)
void ZMCOutputStream::Write(const void *address, const size_t size) {
    if (m_bErrors) {
        return;
    }
    int iRemaining = size;
    const unsigned char *pData = static_cast<const unsigned char *>(address);
    while (iRemaining > 0 && !m_bErrors) {
        int iCurrentBlockSize = iRemaining <= MC_WRITE_BLOCK_SIZE ? iRemaining : MC_WRITE_BLOCK_SIZE;
        sceMcSync(0, 0, 0);
        m_bErrors = sceMcWrite(m_iFileDescriptor, pData, iCurrentBlockSize) != 0;
        int iBytesWritten;
        sceMcSync(0, 0, &iBytesWritten);
        // The stream counts only complete transfers, using the result from sceMcSync.
        m_bErrors = iBytesWritten != iCurrentBlockSize;
        if (!m_bErrors) {
            m_iBytesWritten += iBytesWritten;
            pData += iCurrentBlockSize;
            iRemaining -= iCurrentBlockSize;
            m_lTotalWritten += iBytesWritten;
        }
    }
}

// 0x0016b174: ZMCOutputStream::~ZMCOutputStream (96 bytes)
ZMCOutputStream::~ZMCOutputStream() {
    CloseCardFile(m_iFileDescriptor);
}

// 0x0016b298: ZMCInputStream::ZMCInputStream (164 bytes)
ZMCInputStream::ZMCInputStream(int iPort, int iSlot, const char *pszFileName) {
    sceMcSync(0, 0, 0);
    m_bErrors = sceMcOpen(iPort, iSlot, pszFileName, SCE_RDONLY) < 0;
    if (!m_bErrors) {
        sceMcSync(0, 0, &m_iFileDescriptor);
        m_bErrors = m_iFileDescriptor < 0;
    }
    m_iReadErrorCode = 0;
}

// 0x0016b3e0: ZMCInputStream::Read (200 bytes)
size_t ZMCInputStream::Read(void *address, const size_t size) {
    if (m_bErrors) {
        return 0;
    }
    sceMcSync(0, 0, 0);
    m_bErrors = sceMcRead(m_iFileDescriptor, address, size) < 0;
    if (!m_bErrors) {
        int iBytesRead;
        sceMcSync(0, 0, &iBytesRead);
        if (iBytesRead < 0) {
            m_iReadErrorCode = iBytesRead;
        }
        m_bErrors = size != static_cast<size_t>(iBytesRead);
        if (m_bErrors) {
            return 0;
        }
        m_lTotalRead += iBytesRead;
        return iBytesRead;
    }
    return 0;
}

// 0x0016b4a8: ZMCInputStream::~ZMCInputStream (96 bytes)
ZMCInputStream::~ZMCInputStream() {
    CloseCardFile(m_iFileDescriptor);
}
