#include "engine/serializerlib/_ps2/filestreamps2.h"
#include "engine/system/_sdl/memorycardsdl.h"

int ZMCOutputStream::m_lTotalWritten = 0;
int ZMCInputStream::m_lTotalRead = 0;

ZMCOutputStream::ZMCOutputStream(int iPort, int, const char *pszFileName)
{
    m_iBytesWritten = 0;
    m_iFileDescriptor = McOpen(iPort, pszFileName, true);
    m_bErrors = m_iFileDescriptor < 0;
}

void ZMCOutputStream::Write(const void *address, const size_t size)
{
    if (m_bErrors)
        return;
    int iWritten = McWrite(m_iFileDescriptor, address, static_cast<int>(size));
    m_bErrors = iWritten != static_cast<int>(size);
    if (m_bErrors)
        return;
    m_iBytesWritten += iWritten;
    m_lTotalWritten += iWritten;
}

ZMCOutputStream::~ZMCOutputStream()
{
    McClose(m_iFileDescriptor);
}

ZMCInputStream::ZMCInputStream(int iPort, int, const char *pszFileName)
{
    m_iFileDescriptor = McOpen(iPort, pszFileName, false);
    m_bErrors = m_iFileDescriptor < 0;
    m_iReadErrorCode = 0;
}

size_t ZMCInputStream::Read(void *address, const size_t size)
{
    if (m_bErrors)
        return 0;
    int iRead = McRead(m_iFileDescriptor, address, static_cast<int>(size));
    if (iRead < 0)
        m_iReadErrorCode = iRead;
    m_bErrors = iRead != static_cast<int>(size);
    if (m_bErrors)
        return 0;
    m_lTotalRead += iRead;
    return iRead;
}

ZMCInputStream::~ZMCInputStream()
{
    McClose(m_iFileDescriptor);
}
