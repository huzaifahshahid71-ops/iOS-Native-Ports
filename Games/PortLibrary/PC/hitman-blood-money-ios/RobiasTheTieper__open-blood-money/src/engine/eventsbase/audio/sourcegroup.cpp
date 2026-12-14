#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/audio/sourcegroup.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zsndobj.h"
#include "engine/system/sysinterface.h"

ZROUTCLASSINFO ZSNDOBJ_Audio_GroupSources_ClassInfo("ZSNDOBJ_Audio_GroupSources", sizeof(ZAudioSourceGroup), 0, "Audio_GroupSources", "ZSNDOBJ", 0, 0, 0);
ZFactoryProducer<ZAudioSourceGroup> ZAudioSourceGroup_Producer("ZSNDOBJ_Audio_GroupSources",
    ZSNDOBJ_Audio_GroupSources_ClassInfo);
ZFactoryProducer<ZAudioSourceGroup> ZAudioSourceGroup_Producer2("Audio_GroupSources",
    ZSNDOBJ_Audio_GroupSources_ClassInfo);

// 0x001faef8: ZAudioSourceGroup::ZAudioSourceGroup (60 bytes)
ZAudioSourceGroup::ZAudioSourceGroup() : m_Sources(10, 0) {}

// 0x001faf34: ZAudioSourceGroup::~ZAudioSourceGroup (72 bytes)
ZAudioSourceGroup::~ZAudioSourceGroup() {}

// 0x001faf7c: ZAudioSourceGroup::~ZAudioSourceGroup (88 bytes)

// 0x001fafd4: ZAudioSourceGroup::CopyData (12 bytes)
void ZAudioSourceGroup::CopyData(ZEventBase *pSource) {
    m_bLinkSources = static_cast<ZAudioSourceGroup *>(pSource)->m_bLinkSources;
}

// 0x001fafe0: ZAudioSourceGroup::Init (220 bytes)
void ZAudioSourceGroup::Init() {
    if (g_pSysInterface->m_pSoundDll) {
        REFTAB32 rtSources;
        if (&m_Sources) {
            RefRun RRun;
            (&m_Sources)->RunInitNxtRef(&RRun);
            REF rSource = (&m_Sources)->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                ZSoundObject *pSource = static_cast<ZSNDOBJ *>(ZGEOM::RefToPtr(rSource))->GetSoundObject();
                SREF r = g_pEngineData->SPtrToRef(pSource);
                rtSources.Add(r);
                rSource = (&m_Sources)->RunNxtRef(&RRun);
            }
        }
        g_pSysInterface->m_pSoundDll->GroupSources(rtSources);
    }
}

// 0x0044a96c: ZAudioSourceGroup::GetProperties (12 bytes)
const ZPropertyInfo &ZAudioSourceGroup::GetProperties() const {
    return Info;
}

// 0x0044a978: ZFactoryProducer<ZAudioSourceGroup>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZAudioSourceGroup>::Create(ZROUTCLASSINFO &);

