#include "audiolib/audiocontrollertypes/audiocontrollertype_distancetolistener.h"
#include "audiolib/audiotypes/audiotype_set.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/zstdlib/zmath.h"

// 0x00239cc4: ZAudioControllerType<(ZAudioControllerTypes::EType)4>::ZUpdater::Init (356 bytes)
void ZAudioControllerType<ZAudioControllerTypes::DistanceToListener>::ZUpdater::Init() {
    float fFarDistance = GetPacked().m_fFarDistance;
    fFarDistance *= 100.0f;
    fFarDistance *= fFarDistance;
    SSoundSet &set = *static_cast<SSoundSet *>(m_Values.m_pPacked);
    V3 listenerPosition;
    M33 listenerRotation;
    g_pSysInterface->m_pSoundDll->GetListenerLocation(listenerPosition, listenerRotation);
    V3 soundPosition;
    v3copy(soundPosition, GetSoundObject().GetPosition());
    uint8 iEntryIndex;
    if ((listenerPosition[0] != 0.0f || listenerPosition[1] != 0.0f || listenerPosition[2] != 0.0f) && (soundPosition[0] != 0.0f || soundPosition[1] != 0.0f || soundPosition[2] != 0.0f)) {
        float distance = vdist2(soundPosition, listenerPosition);
        if (fFarDistance < distance) {
            iEntryIndex = GetPacked().m_iSoundIndex;
        } else {
            uint16 iCount = set.GetEntries().GetCount();
            iEntryIndex = iCount < 2 ? 1 : (GetPacked().m_iSoundIndex + 1) % iCount;
        }
        ZAudioTypeBase::ZPackedBase *pNewObject = set.GetEntries().GetEntry(iEntryIndex);
        if (pNewObject) {
            GetSoundObject().ChangeSoundIndex(pNewObject->AsIndex());
        } else {
            GetSoundObject().ChangeSoundIndex(0);
        }
    } else {
        GetSoundObject().ChangeSoundIndex(0);
    }
}

// 0x00450d24: ZAudioControllerType<(ZAudioControllerTypes::EType)4>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::DistanceToListener>::ZUpdater::~ZUpdater() {}
