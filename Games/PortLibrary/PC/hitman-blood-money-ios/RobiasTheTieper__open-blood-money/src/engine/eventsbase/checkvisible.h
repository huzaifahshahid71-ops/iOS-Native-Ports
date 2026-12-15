#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_CHECKVISIBLE_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_CHECKVISIBLE_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/cbaseevent.h"
class ZLIST;
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
class ZGEOM;
class ZLNKWHANDS;
class ZItem;
class COLI;

extern int g_lInvisible;
extern int g_iBlind;

typedef uint8 SeeableID;
typedef uint16 SeeableType;

enum SeerFlags {
    SEERFLAG_CtrlLnkObj = 0x1,
    SEERFLAG_Actor = 0x2,
    SEERFLAG_Player = 0x4
};

enum SeeableTypeFlags {
    SEEABLE_Item = 0x1,
    SEEABLE_Actor = 0x4,
    SEEABLE_Player = 0x8,
    SEEABLE_GroundDecal = 0x10,
    SEEABLE_WallDecal = 0x20,
    SEEABLE_DecalMask = 0x30
};

inline int8 ZClampCell(const int8 v, const int8 vMin, const int8 vMax) {
    return v < vMin ? vMin : (v > vMax ? vMax : v);
}

struct ZCellCoordinate {
    static const int8 XSEGMENTS = 16;
    static const int8 YSEGMENTS = 1;
    static const int8 ZSEGMENTS = 16;
    int8 m_X;
    int8 m_Y;
    int8 m_Z;

    ZCellCoordinate() {}
    ZCellCoordinate(int8 x, int8 y, int8 z) : m_X(x), m_Y(y), m_Z(z) {}
    ZCellCoordinate(const ZCellCoordinate &other) : m_X(other.m_X), m_Y(other.m_Y), m_Z(other.m_Z) {}
    bool IsValid() const {
        return static_cast<uint8>(m_X) < XSEGMENTS && m_Y >= 0 && m_Y < YSEGMENTS
            && m_Z >= 0 && m_Z < ZSEGMENTS;
    }
    ZCellCoordinate Shift(const int8 dx, const int8 dy, const int8 dz) const {
        return ZCellCoordinate(ZClampCell(m_X + dx, 0, XSEGMENTS - 1),
            ZClampCell(m_Y + dy, 0, YSEGMENTS - 1),
            ZClampCell(m_Z + dz, 0, ZSEGMENTS - 1));
    }
    bool operator==(const ZCellCoordinate &other) const {
        return m_X == other.m_X && m_Y == other.m_Y && m_Z == other.m_Z;
    }
    bool IsWithin(const ZCellCoordinate &low, const ZCellCoordinate &high) const {
        return m_X >= low.m_X && m_Y >= low.m_Y && m_Z >= low.m_Z
            && m_X <= high.m_X && m_Y <= high.m_Y && m_Z <= high.m_Z;
    }
};

typedef char check_zcellcoordinate_size[(sizeof(ZCellCoordinate) == 3) ? 1 : -1];

enum eInvalidLocator {
    INVALID = 0
};

struct Locator : ZCellCoordinate {
    uint8 m_Index;

    static const Locator Invalid;

    Locator() {}
    Locator(const ZCellCoordinate &cell, uint8 index) {
        m_X = cell.m_X;
        m_Y = cell.m_Y;
        m_Z = cell.m_Z;
        m_Index = index;
    }
    void DecrementCellIndex() { m_Index--; }
    uint8 GetCellIndex() const { return m_Index; }
    bool IsValid() const;

private:
    Locator(eInvalidLocator) : ZCellCoordinate(XSEGMENTS, YSEGMENTS, ZSEGMENTS), m_Index(0xff) {}
};

typedef char check_locator_size[(sizeof(Locator) == 4) ? 1 : -1];

struct ZSeeable {
    union {
        ZGEOM *pSeeable;
        struct {
            int16 wTime;
            uint16 wDecalType;
        };
    };
    Locator locator;
    V3 pos;
    SeeableType type;
    unsigned char unknown_016[2];

    void DecrementLocatorIndex() { locator.DecrementCellIndex(); }
    bool IsDecal() const { return (type & SEEABLE_DecalMask) != 0; }
    void LoadSave(ISerializerStream &stream, const bool bLoading);
};

typedef char check_zseeable_size[(sizeof(void *) != 4 || (sizeof(ZSeeable) == 0x18)) ? 1 : -1];

struct ZCellBitmap {
    ZCellBitmap() { Clear(); }
    ZCellBitmap(const ZCellBitmap &rhs) { *this = rhs; }

    ZCellBitmap &operator=(const ZCellBitmap &other) {
        for (uint32 i = 0; i < 8; i++) {
            m_SeerCells[i] = other.m_SeerCells[i];
        }
        return *this;
    }

    void Clear() {
        for (uint32 i = 0; i < 8; i++) {
            m_SeerCells[i] = 0;
        }
    }

    void GetIndexAndBit(uint8 &index, uint8 &bit, const ZCellCoordinate &c) const {
        const uint32 product = ((c.m_Y << 4) + c.m_Z << 4) + c.m_X;
        bit = product & 0x1f;
        index = product >> 5;
    }

    bool IsSet(const ZCellCoordinate &c) const {
        uint8 index;
        uint8 bit;
        GetIndexAndBit(index, bit, c);
        return (m_SeerCells[index] & (1 << bit)) != 0;
    }

    void Set(const ZCellCoordinate &c) {
        uint8 index;
        uint8 bit;
        GetIndexAndBit(index, bit, c);
        m_SeerCells[index] |= 1 << bit;
    }

    void Clear(const ZCellCoordinate &c) {
        uint8 index;
        uint8 bit;
        GetIndexAndBit(index, bit, c);
        m_SeerCells[index] &= ~(1 << bit);
    }

private:
    uint32 m_SeerCells[8];
};

struct ZSpaceCell {
    static const uint8 SEEABLES_PER_CELL = 63;
    static const uint8 ILLEGAL_INDEX = 255;
    uint8 m_iNumSeeables;
    SeeableID m_Seeables[63];

    ZSpaceCell() : m_iNumSeeables(0) {}
    uint8 AddSeeable(SeeableID id, bool bIsPlayer);
    void RemoveSeeable(uint8 index);
    SeeableID GetSeeableID(uint8 index) const { return m_Seeables[index]; }
    uint8 GetNumSeeables() const { return m_iNumSeeables; }
};

typedef char check_zspacecell_size[(sizeof(ZSpaceCell) == 0x40) ? 1 : -1];

inline bool Locator::IsValid() const {
    return m_Index < ZSpaceCell::SEEABLES_PER_CELL && ZCellCoordinate::IsValid();
}

struct ZVisibilitySpace {
    V3 m_vCellSize;
    V3 m_vCellSizeInv;
    V3 m_vLow;
    V3 m_vHigh;
    ZSpaceCell m_Sections[16][1][16];

    ZVisibilitySpace();
    ZSpaceCell &GetCell(const ZCellCoordinate &c) { return m_Sections[c.m_X][c.m_Y][c.m_Z]; }
    ZCellCoordinate FindCell(const float *pos) const {
        return ZCellCoordinate(static_cast<int8>((pos[0] - m_vLow[0]) * m_vCellSizeInv[0]),
            static_cast<int8>((pos[1] - m_vLow[1]) * m_vCellSizeInv[1]),
            static_cast<int8>((pos[2] - m_vLow[2]) * m_vCellSizeInv[2]));
    }
    V3 &GetCellSize() { return m_vCellSize; }
    void Initialize();
    Locator AddSeeable(const float *pos, SeeableID id, bool bIsPlayer = false);
    Locator UpdateSeeable(const SeeableID id, const Locator locator, float *pos, bool bIsPlayer);
    void RemoveSeeable(Locator locator);
};

typedef char check_zvisibilityspace_size[(sizeof(ZVisibilitySpace) == 0x4030) ? 1 : -1];

class ZCheckVisible : public CBaseEvent<ZLIST> {
    friend struct cProperties;
    friend struct ZSpaceCell;
    friend struct ZVisibilitySpace;
public:
    struct SSeerObject {
        uint8 lValue;

        bool GetVisible() const { return lValue >> 7; }
        void SetVisible(bool bVisible) {
            lValue &= 0x7f;
            if (bVisible) {
                lValue |= 0x80;
            }
        }
        int32 GetDeltaTime() const { return lValue & 0x7f; }
        void SetDeltaTime(int32 iDeltaTime) { lValue = (lValue & 0x80) | (iDeltaTime & 0x7f); }
    };

    struct SSeer {
        SSeer() : ttLastTimeChecked(0) {}

        ZGEOM *pSeer; // 0x000
        bool bDisabled; // 0x004
        uint32 lVisibleTypes; // 0x008
        float fVisionRange; // 0x00c
        float fVisionCone; // 0x010
        float fVerticalVisionCone; // 0x014
        float fLightMultiplier; // 0x018
        float fSixthSenseRange; // 0x01c
        V3 vOffset; // 0x020
        uint32 lFlag; // 0x02c
        TIMETYPE ttLastTimeChecked; // 0x030
        float fLastTimeFraction; // 0x034
        SSeerObject Objects[200]; // 0x038
        ZCellCoordinate m_cLowCell; // 0x100
        ZCellCoordinate m_cHighCell; // 0x103
        unsigned char unknown_106[2];
        ZCellBitmap VisibleCells; // 0x108

        int32 CalculateTimeElapsed(const TIMETYPE &ttNow) {
            float fFrames = static_cast<float>(ttNow - ttLastTimeChecked) * 60.0f;
            int32 iFrames = static_cast<int32>(fFrames);
            fLastTimeFraction += fFrames - static_cast<float>(iFrames);
            if (fLastTimeFraction > 1.0f) {
                fLastTimeFraction -= 1.0f;
                iFrames++;
            }
            if (iFrames >= 128) {
                iFrames = 127;
            }
            return iFrames;
        }

        void LoadSave(ISerializerStream &stream, const bool bLoading);
    };

    ZCheckVisible();
    virtual ~ZCheckVisible();
    void PostSave(ISerializerStream &stream);
    bool PostLoad(ISerializerStream &stream);
    void Init();
    void CheckPointLoad(ZCheckPointBuffer &CheckPointBuffer);
    void FrameUpdate();
    bool IsCellInVisionCone(ZCellCoordinate &cell, float *vSeerPos, float *vSeerDir, float fVisionCone, float fVerticalVisionCone);
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    static const SeeableID NOID = 255;
    static const uint32 MAX_SEERS = 200;
    static const uint32 MAX_SEEABLES = 200;
    static void NukeIt();
    void Init2();
    SeeableID FindSeeableID(const ZGEOM *pObject);
    void RemoveSeeable(uint8 id);
    void UpdateSeeableItem(ZItem *pItem);
    void RemoveSeeableItem(ZItem *pItem);
    void RemoveSeeableActor(ZLNKWHANDS *pActor);
    void UpdateSeeable(uint8 id, float *pos);
    void UpdateSeeableActor(ZLNKWHANDS *pActor);
    SeeableID AddSeeable(ZGEOM *pObject, float *pos, SeeableType type);
    void AddSeeableItem(ZItem *pItem);
    void AddSeeableActor(ZLNKWHANDS *pActor, SeeableType type);
    void AddSeeablePlayer(ZLNKWHANDS *pActor) { AddSeeableActor(pActor, SEEABLE_Player); }
    uint32 GetCurrentSpectators(ZGEOM *pObject, ZGEOM **pSpectators, uint32 iSpectatorsLength);
    uint32 GetVisibleSeeables(ZLNKWHANDS *pSeer, ZGEOM **pSpectators, uint32 iSpectatorsLength, SeeableType types);
    bool IsObjectVisibleToSeer(const ZGEOM *pSeer, ZGEOM *pObject);
    uint32 AddSeer(const ZGEOM *pSeer, uint32 lVisibleTypes);
    void RemoveSeer(const ZGEOM *pSeer);
    uint32 SetVisibleTypes(ZGEOM *pSeer, uint32 lVisibleTypes);
    uint32 GetVisibleTypes(ZGEOM *pSeer);
    void SetVisionRange(ZGEOM *pSeer, float fRange);
    void SetSeerBlind(ZGEOM *pSeer, bool bBlind);
    void SetFOV(ZGEOM *pSeer, float fFov);
    void SetVerticalFOV(ZGEOM *pSeer, float fFov);
    void SendNotVisibleToSpectators(uint8 id);
    void NotifyObjectsNotInCheckedCells(SSeer &seer, ZCellBitmap &LastFramesVisibleCells);
    void AddSeeableDecalIfNecessary(const COLI *pColi, float fTimeout, uint8 type, float fMinDistance);
    static ZCheckVisible *m_pCheckVisible;
    static SeeableType m_CallbackWantedMask;
    static ZCheckVisible &Instance() { return *m_pCheckVisible; }
    ZSeeable &GetSeeable(SeeableID id) { return m_Seeables[id]; }
private:
    void GetSeerPosDir(float *vPos, float *vDir, ZGEOM *pSeer, const float *vOffset, bool bCtrlGeom);
    SeeableID GetFreeSeeableSlot();
    ZCellCoordinate GetDistanceInCells(const float fDist);
    void PruneSeeableDecals();
    void NotifySeersOfCellChange(SeeableID id, const ZCellCoordinate &new_cell);
    bool CellHasDecalWithinDistance(ZCellCoordinate &c, uint8 type, const float *pos, float fDistance);
    bool DecalWithinDistance(const COLI *pColi, uint8 type, float fMinDistance);
    void ExcludeCellsByDistance(const ZCellCoordinate &cSeerCell, const ZCellCoordinate &cCellVisionDistance, ZCellCoordinate &cHighCell, ZCellCoordinate &cLowCell);
    void ExcludeCellsByAngleToAxis(SSeer &seer, float *vSeerDir, float *vX, float *vZ, const ZCellCoordinate &cSeerCell, ZCellCoordinate &cLowCell, ZCellCoordinate &cHighCell);
    bool GetSeer(int32 *iSeer, const ZGEOM *pSeer) const;
    void UpdateVisible(uint32 iSeer, uint8 id, bool bVisible, bool bForceMessage);
    float m_fVisionDistMultiplier; // 0x30
    uint32 m_iCurrentSeer; // 0x34
    ZCellCoordinate m_cCurrentCell; // 0x38
    uint8 m_iCurrentIndex; // 0x3b
    uint8 m_bResumeSeer; // 0x3c
    unsigned char unknown_03d[3];
    uint32 m_iNumSeers; // 0x40
    uint32 m_iNumSeeables; // 0x44
    int16 m_iHighestSeeableDecalID; // 0x48
    unsigned char unknown_04a[2];
    float m_fDeltaTimeFraction; // 0x4c
    ZVisibilitySpace m_Space; // 0x50
    SSeer m_Seers[200]; // 0x4080
    ZSeeable m_Seeables[200]; // 0x127c0
    float m_fItemMaxDistance; // 0x13a80
    float m_fWallDecalMaxDistance; // 0x13a84
    float m_fGroundDecalMaxDistance; // 0x13a88
};

typedef char check_zcheckvisible_size[(sizeof(void *) != 4 || (sizeof(ZCheckVisible) == 0x13a8c)) ? 1 : -1];
typedef char check_sseer_size[(sizeof(void *) != 4 || (sizeof(ZCheckVisible::SSeer) == 0x128)) ? 1 : -1];
typedef char check_sseerobject_size[(sizeof(ZCheckVisible::SSeerObject) == 1) ? 1 : -1];

extern int g_iShowCellsForSeer;
extern ZCellBitmap g_DebugShowCells;

#endif
