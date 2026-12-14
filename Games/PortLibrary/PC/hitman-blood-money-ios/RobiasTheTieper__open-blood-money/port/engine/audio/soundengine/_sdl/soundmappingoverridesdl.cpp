// Port replacement of ZDllSound::GetMapping
// (src/engine/audio/soundengine/sound.cpp, 0x0015c4ac).
//
// The impact sound of two materials comes from a matrix indexed by both
// materials' numbers less one. An object without a material (a packed record
// that is no object or surface property, number 0) gives index 0xffffffff.
// The game computes the element in 32 bits, so on the PS2 and the 32-bit PC the
// address wraps to just before the matrix and a stray word is read; on 64 bits
// it lies 16 GB past the matrix. In A Vintage Year (M01) the cello falling from
// Don Fernando Delgado's hands when he is garrotted crashed the game there. A
// material outside the matrix gives no mapping (0), as a missing matrix does.
#include "engine/audio/soundengine/sound.h"
#include "engine/audio/soundengine/packeddata.h"
#include "engine/system/sysinterface.h"

uint32 ZDllSound::GetMapping(uint32 lResourceIdx1, uint32 lResourceIdx2)
{
    if (!m_PackedData.m_pData)
        return 0;
    SSoundDataInfo *pInfo = GetPackedInfo();
    if (!pInfo)
        return 0;
    if (!pInfo->m_lMappingMatrix)
        return 0;
    {
        uint32 *pMatrix = reinterpret_cast<uint32 *>(m_PackedData.m_pData + pInfo->m_lMappingMatrix);
        ZPackedBase *pObj1 = GetPackedObject(lResourceIdx1);
        ZPackedBase *pObj2 = GetPackedObject(lResourceIdx2);
        if (!pObj1 || !pObj2)
            return 0;
        uint32 lMappingIdx;
        {
            uint32 lIndex1 = 0;
            uint32 lIndex2 = 0;
            if (pObj1->GetType() == ZAudioTypes::ObjectProperty || pObj1->GetType() == ZAudioTypes::SurfaceProperty)
                lIndex1 = static_cast<SObjectProperty *>(pObj1)->m_lMaterialId;
            if (pObj2->GetType() == ZAudioTypes::ObjectProperty || pObj2->GetType() == ZAudioTypes::SurfaceProperty)
                lIndex2 = static_cast<SObjectProperty *>(pObj2)->m_lMaterialId;
            lIndex1--;
            lIndex2--;
            uint32 lNumMaterials = GetPackedMaterialCount();
            // Port: a material outside the matrix (none, 0) has no mapping.
            if (lIndex1 >= lNumMaterials || lIndex2 >= lNumMaterials)
                return 0;
            if (lIndex1 < lIndex2)
                lMappingIdx = pMatrix[lIndex1 * lNumMaterials + lIndex2];
            else
                lMappingIdx = pMatrix[lIndex2 * lNumMaterials + lIndex1];
        }
        if (g_pSysInterface->GetOption("PrintSoundMapping", 0))
            GetPackedObject(lMappingIdx);
        return lMappingIdx;
    }
}
