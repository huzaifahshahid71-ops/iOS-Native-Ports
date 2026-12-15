#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_PPART_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_VEHICLES_PPART_H

#include "openblood/engine_types.h"

struct ZBone;
struct ZBoneQuat;
struct SBoneDefinition;

template <class T, class IndexT>
class vector_if {
public:
    IndexT size() const { return m_iSize; }
    T *begin() { return m_pDataStart; }
    const T *begin() const { return m_pDataStart; }
    T *end() { return m_pDataStart + m_iSize; }
    const T *end() const { return m_pDataStart + m_iSize; }
    IndexT to_index(const T *pElement) const {
        IndexT iIndex = static_cast<IndexT>(pElement - m_pDataStart);
        return iIndex;
    }
    T &operator[](IndexT index) { return m_pDataStart[index]; }
    const T &operator[](IndexT index) const { return m_pDataStart[index]; }
    void set_data_start(T *pDataStart) { m_pDataStart = pDataStart; }
    void set_size(IndexT iSize) { m_iSize = iSize; }

private:
    T *m_pDataStart;                              // 0x0
    IndexT m_iSize;                               // 0x4
};

class PPart {
public:
    PPart() {}
    void SetNumberOfBones(uint16 iNumBones);
    virtual void SetBonePtr(ZBoneQuat *pBonesL) { BonesL.set_data_start(pBonesL); }
    virtual void SetBonePtr(ZBone *pBonesG) { BonesG.set_data_start(pBonesG); }
    virtual void SetBoneDefsPtr(SBoneDefinition *pBoneDefs) { BoneDefs.set_data_start(pBoneDefs); }
    virtual void SetOriginalBonePtr(const ZBone *pOriginalBonesG) { OriginalBonesG.set_data_start(const_cast<ZBone *>(pOriginalBonesG)); }
    const vector_if<SBoneDefinition, uint16> &BoneDefinitions() const { return BoneDefs; }
    const vector_if<ZBone, uint16> &OriginalBones() const { return OriginalBonesG; }
    vector_if<ZBoneQuat, uint16> &LocalBones() { return BonesL; }

protected:
    union {
        vector_if<ZBoneQuat, uint16> BonesL;      // 0x04
        vector_if<ZBone, uint16> BonesG;          // 0x04
    };
    vector_if<SBoneDefinition, uint16> BoneDefs;  // 0x0c
    vector_if<ZBone, uint16> OriginalBonesG;      // 0x14
};

#endif
