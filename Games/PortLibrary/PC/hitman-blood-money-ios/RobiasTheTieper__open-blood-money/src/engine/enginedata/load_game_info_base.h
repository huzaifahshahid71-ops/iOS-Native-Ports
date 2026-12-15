#ifndef OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_LOAD_GAME_INFO_BASE_H
#define OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_LOAD_GAME_INFO_BASE_H

#include "openblood/engine_types.h"

class IInputStream;

class ZLoadGameInfoBase {
public:
    void SetFilenames(const char *control_stream_filename, const char *data_stream_filename);
    static IInputStream *CreateControlStream() {
        if (m_Instance)
            return m_Instance->CreateStream(m_Instance->m_ControlStreamFilename);
        return 0;
    }
    static IInputStream *CreateDataStream() {
        if (m_Instance)
            return m_Instance->CreateStream(m_Instance->m_DataStreamFilename);
        return 0;
    }
    static void Destroy() {
        if (m_Instance)
            m_Instance->~ZLoadGameInfoBase();
    }

protected:
    ZLoadGameInfoBase();
    virtual ~ZLoadGameInfoBase();

private:
    virtual IInputStream *CreateStream(const char *filename) = 0;

    char m_ControlStreamFilename[256];  // 0x004
    char m_DataStreamFilename[256];     // 0x104
    static ZLoadGameInfoBase *m_Instance;
};

typedef char check_zloadgameinfobase_size[(sizeof(void *) != 4 || (sizeof(ZLoadGameInfoBase) == 0x204)) ? 1 : -1];

#endif
