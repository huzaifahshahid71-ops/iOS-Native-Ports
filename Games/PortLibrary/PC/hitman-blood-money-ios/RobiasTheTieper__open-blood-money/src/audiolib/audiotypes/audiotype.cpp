#include "audiolib/audiotypes/audiotype.h"
#include "audiolib/common/audiointerface.h"

// 0x0023743c: ZAudioTypeBase::ZPackedBase::AsIndex (32 bytes)
int32 ZAudioTypeBase::ZPackedBase::AsIndex() {
    return ZComponentSingleton<IAudioInterface, ZStandardComponentBase>::m_pInstance->GetPackedAsIndex(*this);
}

// 0x002373fc: ZAudioTypeBase::ZPackedBase::GetResourceName (64 bytes)
const char *ZAudioTypeBase::ZPackedBase::GetResourceName() const {
    if (this == 0 || m_ResourceNameOffset == 0) {
        return "N/A";
    }
    return static_cast<const char *>(
        ZComponentSingleton<IAudioInterface, ZStandardComponentBase>::m_pInstance->GetPackedData(
            m_ResourceNameOffset));
}

// 0x0023745c: ZAudioTypeBase::ZPackedBase::GetControllerAtIndex (100 bytes)
void *ZAudioTypeBase::ZPackedBase::GetControllerAtIndex(uint8 _iIndex) {
    uint32 *pOffsets = static_cast<uint32 *>(
        ZComponentSingleton<IAudioInterface, ZStandardComponentBase>::m_pInstance->GetPackedData(
            GetControllerOffset()));
    if (pOffsets == 0) {
        return 0;
    }
    return ZComponentSingleton<IAudioInterface, ZStandardComponentBase>::m_pInstance->GetPackedData(
        pOffsets[_iIndex]);
}

