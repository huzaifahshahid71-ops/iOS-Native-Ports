#include "common/zstl/zstlstring.h"
#include "engine/boids/boid.h"

namespace std {

template <class T>
inline T *fill_n(T *pFirst, unsigned int count, const T &value) {
    for (; count > 0; --count, ++pFirst)
        *pFirst = value;
    return pFirst;
}

template <class T>
inline T *__copy_trivial(const T *pFirst, const T *pLast, T *pResult) {
    if (pLast != pFirst) {
        return static_cast<T *>(memmove(pResult, pFirst, sizeof(T) * (pLast - pFirst))) + (pLast - pFirst);
    }
    return pResult;
}

template <>
class allocator<ZBoid *> {
public:
    static ZBoid **allocate(unsigned int count) {
        return count != 0 ? static_cast<ZBoid **>(::operator new(count * sizeof(ZBoid *))) : 0;
    }
    void deallocate(ZBoid **p, unsigned int count);
};

template <>
class vector<ZBoid *, allocator<ZBoid *> > {
public:
    vector() : m_pStart(0), m_pFinish(0), m_pEndOfStorage(0, allocator<ZBoid *>()) {}
    unsigned int size() const { return m_pFinish - m_pStart; }
    ZBoid *&operator[](unsigned int index) { return m_pStart[index]; }
    ZBoid *const &operator[](unsigned int index) const { return m_pStart[index]; }

    ZBoid **end() { return m_pFinish; }

    void push_back(ZBoid *const &boid) {
        if (m_pFinish != m_pEndOfStorage.m_pData) {
            if (m_pFinish)
                *m_pFinish = boid;
            ++m_pFinish;
        } else {
            _M_insert_overflow(end(), boid, 1, true);
        }
    }

private:
    void _M_insert_overflow(ZBoid **pPosition, ZBoid *const &boid, unsigned int fillLength, bool atEnd) {
        const unsigned int oldSize = size();
        const unsigned int length = oldSize + max(oldSize, fillLength);
        ZBoid **pNewStart = allocator<ZBoid *>::allocate(length);
        ZBoid **pNewFinish = __copy_trivial(m_pStart, pPosition, pNewStart);
        pNewFinish = fill_n(pNewFinish, fillLength, boid);
        if (!atEnd)
            pNewFinish = __copy_trivial(pPosition, m_pFinish, pNewFinish);
        m_pEndOfStorage.deallocate(m_pStart, m_pEndOfStorage.m_pData - m_pStart);
        _M_set(pNewStart, pNewFinish, pNewStart + length);
    }

    void _M_set(ZBoid **pStart, ZBoid **pFinish, ZBoid **pEndOfStorage) {
        m_pStart = pStart;
        m_pFinish = pFinish;
        m_pEndOfStorage.m_pData = pEndOfStorage;
    }

    ZBoid **m_pStart;
    ZBoid **m_pFinish;
    _AllocProxy<ZBoid *, allocator<ZBoid *> > m_pEndOfStorage;
};

}

#include "engine/boids/boidsystem/boidsystem.h"
#include "engine/system/sysinterface.h"
#include "openblood/replaceable.h"

// 0x00229acc: ZBoidSystem::ZBoidSystem (32 bytes)
ZBoidSystem::ZBoidSystem(PF4::ZInterface *pPathFinder) : m_Pathfinder(pPathFinder), m_NextBoidID(0) {
    char szDebugText[0x10]; // compiled-out debug-message buffer; keeps the original frame
}

// 0x00229aec: ZBoidSystem::AddBoid (284 bytes)
void ZBoidSystem::AddBoid(ZBoid *boid) {
    m_pkBoids.push_back(boid);
}

// 0x00229c08: ZBoidSystem::FrameUpdate (280 bytes)
OBM_FN void ZBoidSystem::FrameUpdate() {
    float timeStep = g_pSysInterface->DeltaFrameTime;
    if (timeStep != 0.0f) {
        int index;
        for (index = 0; index < static_cast<int>(m_pkBoids.size()); ++index)
            m_pkBoids[index]->FrameUpdate(m_pkBoids, timeStep);
        for (index = 0; index < static_cast<int>(m_pkBoids.size()); ++index)
            m_pkBoids[index]->Move(m_pkBoids, timeStep);
    }
}

