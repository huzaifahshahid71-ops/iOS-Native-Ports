#ifndef OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB__PS2_FILESTREAMPS2_H
#define OPENBLOOD_INCLUDE_ENGINE_SERIALIZERLIB__PS2_FILESTREAMPS2_H

#include "engine/serializerlib/streambase.h"
#include "openblood/crt.h"

class ZMCOutputStream : public IOutputStream {
public:
    ZMCOutputStream(int iPort, int iSlot, const char *pszFileName);
    virtual ~ZMCOutputStream();
    virtual void Write(const void *address, const size_t size);

    bool ErrorsExist() const { return m_bErrors; }
    int GetBytesWritten() const { return m_iBytesWritten; }

    static int m_lTotalWritten;

private:
    int m_iFileDescriptor;
    int m_iBytesWritten;
    bool m_bErrors;
};

class ZMCInputStream : public IInputStream {
public:
    ZMCInputStream(int iPort, int iSlot, const char *pszFileName);
    virtual ~ZMCInputStream();
    virtual size_t Read(void *address, const size_t size);

    bool ErrorsExist() const { return m_bErrors; }
    int GetReadErrorCode() const { return m_iReadErrorCode; }

    static int m_lTotalRead;

private:
    int m_iFileDescriptor;
    bool m_bErrors;
    int m_iReadErrorCode;
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char ZMCOutputStream_size_check[sizeof(ZMCOutputStream) == 0x10 ? 1 : -1];
typedef char ZMCInputStream_size_check[sizeof(ZMCInputStream) == 0x10 ? 1 : -1];
#endif

#endif
