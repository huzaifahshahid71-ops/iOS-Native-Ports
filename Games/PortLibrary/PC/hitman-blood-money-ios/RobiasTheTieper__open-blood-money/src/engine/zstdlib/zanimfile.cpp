#include "engine/zstdlib/zanimfile.h"
#include "engine/zstdlib/chunk.h"
#include "engine/enginedata/enginedatabase.h"
#include "openblood/crt.h"

// 0x0011a81c: ZAnimVariation::AnimWeight (92 bytes)
float ZAnimVariation::AnimWeight(uint32 iStateFlags) const {
    float fWeight = 1.0f;
    if (iStateFlags & ANIMVAR_RANDOM10)
        fWeight = 0.1f;
    if (iStateFlags & ANIMVAR_RANDOM33)
        fWeight *= 0.33f;
    if (iStateFlags & ANIMVAR_RANDOM50)
        fWeight *= 0.5f;
    return fWeight;
}

// 0x0011a878: ZAnimVariation::GetAnimOffset (372 bytes)
uint32 ZAnimVariation::GetAnimOffset(uint32 iStateFlags, float fRand) const {
    enum { MAX_VARIATION_MATCHES = 10 };
    uint32 aMatchedAnimOffsets[MAX_VARIATION_MATCHES];
    float aCumulativeWeights[MAX_VARIATION_MATCHES];
    float fTotalWeight = 0.0f;
    const SFlagOffsetPair *pPairs = GetPairs();
    uint32 iBestFit = 0;
    int iMatchesFound = 0;
    if (!pPairs)
        return 0;
    for (;;) {
        uint32 lAnimFlags = pPairs->iFlags;
        uint32 lRequiredFlags = lAnimFlags & ANIMVAR_NON_RANDOM_BITS;
        uint32 lWeightFlags = lAnimFlags & ANIMVAR_RANDOM_BITS;
        if ((lRequiredFlags & iStateFlags) == lRequiredFlags
            && (iMatchesFound == 0 || iBestFit == lRequiredFlags)) {
            float fWeight = AnimWeight(lWeightFlags);
            fTotalWeight += fWeight;
            iBestFit = lRequiredFlags;
            aMatchedAnimOffsets[iMatchesFound] = pPairs->AnimOffset();
            aCumulativeWeights[iMatchesFound] = fTotalWeight;
            iMatchesFound++;
        }
        if (!lAnimFlags)
            break;
        pPairs++;
    }
    if (iMatchesFound == 0)
        return 0;
    if (iMatchesFound == 1)
        return aMatchedAnimOffsets[0];
    float fSelect = fRand * fTotalWeight;
    for (int i = 0; i < iMatchesFound; i++) {
        if (fSelect <= aCumulativeWeights[i])
            return aMatchedAnimOffsets[i];
    }
    return 0;
}

// 0x0011a9ec: ZAnimVariationBuffer::FindAnimListStart (148 bytes)
void ZAnimVariationBuffer::FindAnimListStart() {
    if (!m_pBuffer) {
        m_pAnimList = 0;
        return;
    }
    const SAnimVariationTable *pTable = reinterpret_cast<const SAnimVariationTable *>(m_pBuffer);
    int32 iNumLists = pTable->iListCount;
    const SFlagOffsetPair *pPairs = pTable->aPairs;
    for (int32 i = 0; i < iNumLists; i++) {
        while (pPairs->iFlags != 0) {
            pPairs++;
        }
        pPairs++;
    }
    const SAnimVariationDirectory *pDirectory = reinterpret_cast<const SAnimVariationDirectory *>(pPairs);
    m_pAnimList = &pDirectory->Offsets;
}

// 0x0011aa80: ZAnimVariationBuffer::SetBuffer (24 bytes)
void ZAnimVariationBuffer::SetBuffer(const char *pBuffer) {
    m_pBuffer = pBuffer;
    FindAnimListStart();
}

// 0x0011aa98: ZAnimVariationBuffer::GetAnimVariation (80 bytes)
bool ZAnimVariationBuffer::GetAnimVariation(ZAnimVariation &anim, ZAnimVariationHandle &handle) const {
    if (m_pBuffer) {
        const SAnimVariationOffsets *pAnimList = m_pAnimList;
        int32 iCount = pAnimList->iCount;
        if (handle.iIndex >= 0 && handle.iIndex < iCount) {
            int32 iAnimVarOffset = pAnimList->aOffsets[handle.iIndex];
            if (iAnimVarOffset == -1)
                return false;
            anim.SetData(m_pBuffer + iAnimVarOffset);
            return true;
        }
        return false;
    }
    return false;
}

// 0x0011aae8: ZAnimTemplatesNames::FindAnimVariationHandle (228 bytes)
bool ZAnimTemplatesNames::FindAnimVariationHandle(ZAnimVariationHandle &anim, const char *pName) const {
    if (!m_pBuffer)
        return false;
    int32 iSize = GetAnimCount();
    const SAnimTemplateNameEntry *pEntries = m_pBuffer->aEntries;
    const char *pNames = reinterpret_cast<const char *>(m_pBuffer) + sizeof(*m_pBuffer) + iSize * sizeof(*pEntries);
    int iFirst = 0;
    int iEnd = iSize;
    if (iSize <= 0)
        return false;
    while (iFirst < iEnd) {
        int iMiddle = (iEnd + iFirst) / 2;
        int iTemplateId = pEntries[iMiddle].iTemplateId;
        const char *pTemplateName = pNames + pEntries[iMiddle].iNameOffset;
        int iCompare = strcmp(pName, pTemplateName);
        if (iCompare > 0) {
            iFirst = iMiddle + 1;
        } else if (iCompare < 0) {
            iEnd = iMiddle;
        } else {
            anim.iIndex = iTemplateId;
            return true;
        }
    }
    return false;
}

// 0x0011abcc: ZAnimTemplatesNames::GetAnim (56 bytes)
bool ZAnimTemplatesNames::GetAnim(int32 iAnimNr, ZAnimVariationHandle &anim) const {
    if (iAnimNr >= 0 && iAnimNr < GetAnimCount()) {
        const SAnimTemplateNameEntry *pEntries = m_pBuffer->aEntries;
        int iTemplateId = pEntries[iAnimNr].iTemplateId;
        anim.iIndex = iTemplateId;
        return true;
    }
    return false;
}

// 0x0011ac04: ZAnimTemplatesNames::Init (528 bytes)
bool ZAnimTemplatesNames::Init() {
    CHUNKFILE *pChunkFile = g_pEngineData->m_pPackedAnims;
    bool bFoundTemplates = false;
    if (pChunkFile) {
        int32 lCount = pChunkFile->ChildCount();
        for (pChunkFile = pChunkFile->FirstChild(); lCount; lCount--) {
            if (pChunkFile->GetName() == ANIMCHUNK_TEMPLATES) {
                SetBuffer(static_cast<const char *>(pChunkFile->Data()));
                bFoundTemplates = true;
                break;
            }
            pChunkFile = pChunkFile->Next();
        }
    }
    return bFoundTemplates;
}

