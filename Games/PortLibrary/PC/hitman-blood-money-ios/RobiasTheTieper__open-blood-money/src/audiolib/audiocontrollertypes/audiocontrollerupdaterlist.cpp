#include "audiolib/audiocontrollertypes/audiocontrollerupdaterlist.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/globals/globals.h"

// 0x0023c7a4: ZAudioControllerUpdaterList::Exchange (880 bytes)
void ZAudioControllerUpdaterList::Exchange(ISerializerStream &stream) {
    int iCount = m_Entries.size();
    stream.Exchange(ZToken::Void, iCount);
    if (iCount) {
        if (stream.IsLoading()) {
            uint32 count = m_Entries.size();
            for (uint32 i = 0; i < count;) {
                delete m_Entries[i++];
            }
            m_Entries.clear();
        }
        for (uint32 i = 0; i < iCount; i++) {
            IAudioControllerType::ZUpdater *pController = 0;
            if (stream.IsSaving())
                pController = m_Entries[i];
            uint8 controllerType = 0;
            if (stream.IsSaving())
                controllerType = pController->GetType();
            stream.Exchange(ZToken::Void, controllerType);
            IAudioControllerType *pControllerType =
                ZComponentSingleton<ZAudioControllerManager, ZStandardComponentBase>::Instance().Types[controllerType];
            if (!pControllerType)
                continue;
            if (stream.IsSaving()) {
                int32 iSoundObject = g_pEngineData->SPtrToRef(pController->m_Values.m_pSoundObject);
                stream.Exchange(ZToken::Void, iSoundObject);
                int32 iPackedType = static_cast<ZAudioTypeBase::ZPackedBase *>(pController->m_Values.m_pPacked)->AsIndex();
                stream.Exchange(ZToken::Void, iPackedType);
                int32 iPackedControllerType = pController->m_Values.m_pPackedController->AsIndex();
                stream.Exchange(ZToken::Void, iPackedControllerType);
            }
            ZSoundObject *pSoundObject = 0;
            ZAudioTypeBase::ZPackedBase *pPackedType = 0;
            IAudioControllerType::ZPacked *pPackedControllerType = 0;
            if (stream.IsLoading()) {
                int32 iSoundObject = 0;
                stream.Exchange(ZToken::Void, iSoundObject);
                pSoundObject = g_pEngineData->SRefToPtr(iSoundObject);
                int32 iPackedType = 0;
                stream.Exchange(ZToken::Void, iPackedType);
                pPackedType = g_pSysInterface->m_pSoundDll->GetPackedObject(iPackedType);
                int32 iPackedControllerType = 0;
                stream.Exchange(ZToken::Void, iPackedControllerType);
                pPackedControllerType = reinterpret_cast<IAudioControllerType::ZPacked *>(
                    g_pSysInterface->m_pSoundDll->GetPackedController(iPackedControllerType));
            }
            if (stream.IsLoading()) {
                IAudioControllerType::ZUpdater::ZValues values;
                values.m_pPacked = pPackedType;
                values.m_pPackedController = pPackedControllerType;
                values.m_pSoundObject = pSoundObject;
                pControllerType->SetUpdaterValues(values);
                pController = pControllerType->GetNewUpdater();
                Add(pController);
            }
            if (controllerType == ZAudioControllerTypes::RoomControlled)
                continue;
            int iTypeSize = pControllerType->GetUpdaterSize();
            int iDataSize = iTypeSize - sizeof(IAudioControllerType::ZUpdater);
            void *pDataLocation = reinterpret_cast<uint8 *>(pController) + sizeof(IAudioControllerType::ZUpdater);
            stream.ExchangeRaw(ZToken::Void, pDataLocation, iDataSize);
        }
    }
}

