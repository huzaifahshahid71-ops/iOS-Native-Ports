#ifndef OPENBLOOD_PORT_HITMAN3_GUI__SDL_SAVESTREAMSDL_H
#define OPENBLOOD_PORT_HITMAN3_GUI__SDL_SAVESTREAMSDL_H

// The engine's saved-game streams as the port's writers handle them: the
// sizes a save must fit to load back, padding for the memory-card style
// files, and a growable memory stream for ZEngineDataBase::SaveGame. Shared
// by the pause-menu save, quick save, the save test and debug save states.

#include "engine/serializerlib/streambase.h"
#include "engine/serializerlib/_ps2/filestreamps2.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>

enum {
    // ZEngineDataBase::AllocSequence reads at most this much of a saved game's
    // control and data streams, the sizes of the PS2 memory-card files. The
    // streams are whole 16 KB CRC blocks, so one that fits is read back whole.
    SAVE_STREAM_CONTROL_SIZE = 0x6400,
    SAVE_STREAM_DATA_SIZE = 0xa8400,
    SAVE_STREAM_PAD_CHUNK = 0x400
};

// Whether streams of these sizes, as ZEngineDataBase::SaveGame wrote them,
// load back whole; a larger save would load truncated.
inline bool SaveStreamsFitLoadBuffers(size_t lControlSize, size_t lDataSize)
{
    return lControlSize <= static_cast<size_t>(SAVE_STREAM_CONTROL_SIZE) && lDataSize <= static_cast<size_t>(SAVE_STREAM_DATA_SIZE);
}

// Pads a stream with zeros to lSize bytes, as the PS2 pads its save files.
inline bool SaveStreamPad(ZMCOutputStream &Stream, int lSize)
{
    static const char s_aZeros[SAVE_STREAM_PAD_CHUNK] = { 0 };
    while (!Stream.ErrorsExist() && Stream.GetBytesWritten() < lSize) {
        int lCount = lSize - Stream.GetBytesWritten();
        Stream.Write(s_aZeros, lCount < SAVE_STREAM_PAD_CHUNK ? lCount : SAVE_STREAM_PAD_CHUNK);
    }
    return !Stream.ErrorsExist() && Stream.GetBytesWritten() == lSize;
}

// Collects a saved-game stream in memory.
class ZMemOutputStream : public IOutputStream {
public:
    ZMemOutputStream()
        : m_pData(0), m_lSize(0), m_lCap(0), m_bError(false)
    {
    }
    virtual ~ZMemOutputStream()
    {
        SDL_free(m_pData);
    }
    virtual void Write(const void *pData, const size_t lSize)
    {
        if (m_bError || !lSize)
            return;
        if (m_lSize + lSize > m_lCap) {
            size_t lNext = m_lCap ? m_lCap * 2 : 32768;
            while (lNext < m_lSize + lSize)
                lNext *= 2;
            uint8 *pNew = static_cast<uint8 *>(SDL_realloc(m_pData, lNext));
            if (!pNew) {
                m_bError = true;
                return;
            }
            m_pData = pNew;
            m_lCap = lNext;
        }
        SDL_memcpy(m_pData + m_lSize, pData, lSize);
        m_lSize += lSize;
    }
    const uint8 *Data() const { return m_pData; }
    size_t Size() const { return m_lSize; }
    bool Error() const { return m_bError; }

private:
    uint8 *m_pData;
    size_t m_lSize;
    size_t m_lCap;
    bool m_bError;
};

#endif
