#include "engine/enginedata/load_game_info_base.h"
#include "openblood/crt.h"

ZLoadGameInfoBase *ZLoadGameInfoBase::m_Instance = 0;

// 0x0014f498: ZLoadGameInfoBase::ZLoadGameInfoBase (32 bytes)
ZLoadGameInfoBase::ZLoadGameInfoBase() {
    m_Instance = this;
    m_ControlStreamFilename[0] = 0;
    m_DataStreamFilename[0] = 0;
}

// 0x0014f4b8: ZLoadGameInfoBase::~ZLoadGameInfoBase (24 bytes)
ZLoadGameInfoBase::~ZLoadGameInfoBase() {
    m_Instance = 0;
}

// 0x0014f4d0: ZLoadGameInfoBase::~ZLoadGameInfoBase (24 bytes)

// 0x0014f4e8: ZLoadGameInfoBase::~ZLoadGameInfoBase (40 bytes)

// 0x0014f510: ZLoadGameInfoBase::SetFilenames (64 bytes)
void ZLoadGameInfoBase::SetFilenames(const char *control_stream_filename, const char *data_stream_filename) {
    strcpy(m_ControlStreamFilename, control_stream_filename);
    strcpy(m_DataStreamFilename, data_stream_filename);
}

