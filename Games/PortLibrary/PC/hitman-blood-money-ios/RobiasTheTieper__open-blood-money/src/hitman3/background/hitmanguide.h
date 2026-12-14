#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_HITMANGUIDE_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_HITMANGUIDE_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/zstdlib/zstackarray.h"

class ZGEOMCLASSINFO;

struct ZHM3HitmanMovementGuideLayoutCheck;

class ZHM3HitmanMovementGuide : public ZSTDOBJ {
public:
    ZHM3HitmanMovementGuide(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3HitmanMovementGuide();
    virtual bool PostLoad(ISerializerStream &stream);
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void ClassInit();
    enum EHM3GuideType {
        eClimbWall = 0,
        eLedge = 1,
        eClimbBox = 2,
        ePassObstacle = 3,
        eWindow = 4,
        eScaleWall = 5,
        eLadder = 6,
        eDrainPipe = 7,
        eJumpBalcony = 8,
        eNoGuide = 32768,
        eAnyGuide = 32769
    };

    enum EHM3GuideMountDismountType {
        eDismountRight = 0,
        eDismountLeft = 1,
        eDismountTop = 2,
        eDismountBottom = 3,
        eMountTop = 4,
        eMountBottom = 5,
        eMountRight = 6,
        eMountLeft = 7,
        eDismountLeftHalfway = 8,
        eDismountRightHalfway = 9
    };

    const ZPropertyInfo &GetProperties() const;
    TypeID GetObjectId() const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    void ClassInit2();
    void CopyData(const ZGEOM *pSource);
    void Initialize();
    void InitializeMountDismountPoints();
    void InitializeVerticalPlane();
    void InitializeClimbWindowGuide();
    void InitializeJumpBalconyGuide();
    void InitializeMountDismountPointsLedge();
    void InitializeMountDismountPointsDrainPipe();
    void SetupGuideMoveLimits();
    void GetRootNormal(float *n0);
    void InitializeHorizontalUpperPlane();
    void InitializeCenterPosFromVerticalPlane();
    void WorldToGuidePos(V3 &v0);
    void GuideToWorldPos(V3 &v0);
    void GuideToWorldVect(V3 &v0);
    bool CheckColi(V3 &vFrom, V3 &v0);
    void GetNearestMountPos(V3 &p0, bool bAddAttachDist);
    bool IsXZGuide();
    bool IsLocalGuidePosValid(V3 &p0, float fDeltaVal);
    float GetAttachDist();
    const float *GuideMin() { return m_vGuideMin; }
    const float *GuideMax() { return m_vGuideMax; }
    bool CheckMountDismountMask(int iBit) { return (m_iMountDismountMask >> iBit) & 1; }
    const float *GetXAxis() const { return &m_mGuide[0]; }
    const float *GetYAxis() const { return &m_mGuide[3]; }
    const float *GetZAxis() const { return &m_mGuide[6]; }
    const float *GetOrigo() const { return m_vGuideOrigo; }
    const float *GetSize() const { return m_vGuideSize; }
    const float *GetMax() const { return m_vGuideMax; }
    const float *GetMoveMin() const { return m_vGuideMoveMin; }
    const float *GetMoveMax() const { return m_vGuideMoveMax; }
    const float *GetStartPosA() const { return m_vGuideStartPosA; }
    const float *GetStartPosB() const { return m_vGuideStartPosB; }

    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static const float m_fUpperLimitDeltaHitmanHeight;
    static const float m_fLowerLimitDeltaHitmanHeight;
    static const float m_fSideLimitDeltaLength;
    static const float Default_Vertices[12];

    M33 m_mGuide;                    // 0x10
    V3 m_vGuideOrigo;                // 0x34
    V3 m_vGuideSize;                 // 0x40
    V2 m_vGuideMin;                  // 0x4c
    V2 m_vGuideMax;                  // 0x54
    V2 m_vGuideMoveMin;              // 0x5c
    V2 m_vGuideMoveMax;              // 0x64
    V3 m_vGuideStartPosA;            // 0x6c
    V3 m_vGuideStartPosB;            // 0x78
    int32 m_iMountDismountMask;      // 0x84
    EHM3GuideType m_eGuideType;      // 0x88
    float m_Vertices[12];            // 0x8c

protected:
    static ZPropertyInfo Info;
};

typedef char check_zhm3hitmanmovementguide_size[(sizeof(void *) != 4 || (sizeof(ZHM3HitmanMovementGuide) == 0xbc)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZHM3HitmanMovementGuideLayoutCheck {
    typedef char check_mguide_offset[((unsigned int)&(((ZHM3HitmanMovementGuide *)0)->m_mGuide) == 0x10) ? 1 : -1];
    typedef char check_guidemovemin_offset[((unsigned int)&(((ZHM3HitmanMovementGuide *)0)->m_vGuideMoveMin) == 0x5c) ? 1 : -1];
    typedef char check_mountdismountmask_offset[((unsigned int)&(((ZHM3HitmanMovementGuide *)0)->m_iMountDismountMask) == 0x84) ? 1 : -1];
    typedef char check_guidetype_offset[((unsigned int)&(((ZHM3HitmanMovementGuide *)0)->m_eGuideType) == 0x88) ? 1 : -1];
    typedef char check_vertices_offset[((unsigned int)&(((ZHM3HitmanMovementGuide *)0)->m_Vertices) == 0x8c) ? 1 : -1];
};
#endif

struct SGuideData {
    ZHM3HitmanMovementGuide *m_pGuide;
    float m_fDistance;
    float m_fAngle;
    V3 m_vGuideHitman;
    V3 m_vClosestPoint;
};

typedef char check_sguidedata_size[(sizeof(void *) != 4 || (sizeof(SGuideData) == 0x24)) ? 1 : -1];

typedef ZStackArrayInsert<8, SGuideData, float> ZStackArrayGuideList;

class ZLIST;

class ZHM3MovementGuideList {
public:
    ZHM3MovementGuideList();
    void Init2();
    void Update();
    ZHM3HitmanMovementGuide *GetNearbyGuide(V3 &vPosition, ZHM3HitmanMovementGuide::EHM3GuideType eType, float fMaxDistance, float fMaxAngle, V3 &p0, ZHM3HitmanMovementGuide *pNotCurrentGuide);
private:
    ZStackArrayGuideList m_GuideList; // 0x00
    ZLIST *m_pGuideZList;             // 0x144
};

typedef char check_zhm3movementguidelist_size[(sizeof(void *) != 4 || (sizeof(ZHM3MovementGuideList) == 0x148)) ? 1 : -1];

#endif
