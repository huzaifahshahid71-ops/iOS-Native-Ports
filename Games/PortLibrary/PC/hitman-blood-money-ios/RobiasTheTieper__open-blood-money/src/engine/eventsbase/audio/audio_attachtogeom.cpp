#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/audio/audio_attachtogeom.h"
#include "engine/system/sysinterface.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zmath.h"

ZROUTCLASSINFO ZGEOM_Audio_AttachToGeom_ClassInfo("ZGEOM_Audio_AttachToGeom", sizeof(ZAudio_AttachToGeom), 0, "Audio_AttachToGeom", "ZGEOM", 0, 0, 0);
ZFactoryProducer<ZAudio_AttachToGeom> ZAudio_AttachToGeom_Producer("ZGEOM_Audio_AttachToGeom",
    ZGEOM_Audio_AttachToGeom_ClassInfo);
ZFactoryProducer<ZAudio_AttachToGeom> ZAudio_AttachToGeom_Producer2("Audio_AttachToGeom",
    ZGEOM_Audio_AttachToGeom_ClassInfo);

// 0x001f9fac: ZAudio_AttachToGeom::ZAudio_AttachToGeom (52 bytes)
ZAudio_AttachToGeom::ZAudio_AttachToGeom() : m_iAudioPointer(0) {}

// 0x001f9fe0: ZAudio_AttachToGeom::~ZAudio_AttachToGeom (36 bytes)
ZAudio_AttachToGeom::~ZAudio_AttachToGeom() {}

// 0x001fa004: ZAudio_AttachToGeom::~ZAudio_AttachToGeom (64 bytes)

// 0x001fa044: ZAudio_AttachToGeom::Init (172 bytes)
void ZAudio_AttachToGeom::Init() {
    M33 mOrientation;
    V3 vPosition;
    if (g_pSysInterface->m_pSoundDll) {
        if (m_iAudioPointer) {
            ZROOM *pRoom = m_pBaseGeom->m_pBaseGeom->ParentGroup()->m_pBaseGeom->GetOwnerRoom();
            mreset(mOrientation);
            vreset(vPosition);
            m_pBaseGeom->GetRootMatPos(mOrientation, vPosition);
            pRoom->AddSound3d(mOrientation, vPosition, m_iAudioPointer, 0, 0, 0);
        }
    }
}

// 0x001fa0f0: ZAudio_AttachToGeom::CopyData (12 bytes)
void ZAudio_AttachToGeom::CopyData(ZEventBase *pSource) {
    m_iAudioPointer = static_cast<ZAudio_AttachToGeom *>(pSource)->m_iAudioPointer;
}

// 0x0044a694: ZAudio_AttachToGeom::GetProperties (12 bytes)
const ZPropertyInfo &ZAudio_AttachToGeom::GetProperties() const {
    return Info;
}

// 0x0044a6a0: ZFactoryProducer<ZAudio_AttachToGeom>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZAudio_AttachToGeom>::Create(ZROUTCLASSINFO &);

