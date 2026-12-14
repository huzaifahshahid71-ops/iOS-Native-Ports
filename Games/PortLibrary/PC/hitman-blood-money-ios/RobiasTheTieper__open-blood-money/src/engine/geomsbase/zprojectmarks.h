#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZPROJECTMARKS_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_ZPROJECTMARKS_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/enginedata/materialdescriptiondb.h"
class ZDecalCallBack;
class ZGEOMCLASSINFO;
class COLI;
class ZProjectMarks : public ZSTDOBJ {
    friend struct cProperties;
public:
    ZProjectMarks(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZProjectMarks();
    virtual void ClassInit();
    virtual void ClassFrameUpdate();
    virtual void SaveCleanup(bool bBeforeSave);
    virtual void CallBack(ZDecalCallBack *pDecalCallBack, uint32 lIndex);
    virtual void FadeMark(uint32 lIndex, float fPrc);
    virtual void RemoveMark(uint32 lIndex);
    virtual void RunMark(int lIndex);
    uint32 CreateMark(const COLI *pColi, uint32 lSourcePrim, float fRadius, float fExtraTextureSize, float fRotation);
    uint32 CreateMark(const COLI *pColi, uint32 lSourcePrim, float fRadiusX, float fRadiusY, const float *fExtraTextureSize, float fRotation);
    bool IsTimeForSeeableDecal();
protected:
    void UpdateActiveMarks();
    uint32 GetRemovePrimIndex();
    void RemoveActive(uint32 lIndex);
    uint32 AddActive();

    uint32 m_lMaxPersistentMarks; // 0x10
    uint32 m_lMaxNrMarks; // 0x14
    uint32 m_lMaxNrMarksTypes; // 0x18
    int32 m_lFrameCount; // 0x1c
    float m_fFade; // 0x20
    float m_fRemove; // 0x24
    bool m_bMakeVisible; // 0x28
    float m_fTimeBetweenVisibleMarks; // 0x2c
    float m_fMinDistBetweenSeeables; // 0x30
    uint32 m_lNrRemove; // 0x34
    uint32 m_lNrActive; // 0x38
    uint32 m_lWriteCount; // 0x3c
    uint32 m_lReadCount; // 0x40
    uintptr *m_pProjectMarksIds; // 0x44
    uint32 m_lArrayIndex; // 0x48
    uint32 *m_PrimsArray; // 0x4c
    uint8 *m_pActivePrims; // 0x50
    uint32 *m_pRemovePrims; // 0x54
    int32 *m_pStartFrame; // 0x58
    bool m_bStoreUV; // 0x5c
    TIMETYPE m_ttLastSeeableDecal; // 0x60
};

class ZBulletMarks : public ZProjectMarks {
    friend struct cProperties;
public:
    ZBulletMarks(const char *pName = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZBulletMarks();
    virtual void ClassInit();
    const ZPropertyInfo &GetProperties() const;
    TypeID GetObjectId() const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZPropertyInfo Info;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    void CreateBulletMark(const COLI *pColi, uint32 lSourcePrim, float fRadius, float fRotation);
protected:
    uintptr m_ProjectMarksIds[32]; // 0x064
    uint8 m_ActivePrims[32]; // 0x0e4
    uint32 m_RemovePrims[32]; // 0x104
    int32 m_StartFrame[32]; // 0x184
    uint32 m_PreCalcPrims[64]; // 0x204
};

class ZBloodSplatters : public ZProjectMarks {
    friend struct cProperties;
public:
    ZBloodSplatters(const char *pName = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZBloodSplatters();
    virtual void LoadSave(ISerializerStream &stream, const bool isSaving);
    virtual void ClassInit();
    virtual void CallBack(ZDecalCallBack *pDecalCallBack, uint32 lIndex);
    virtual void RunMark(int lIndex);
    struct SBloodSplatterData {
        V3 m_vStartPos; // 0x00
        V3 m_vDirAndLength; // 0x0c
        uint32 m_lSourcePrim; // 0x18
        float m_fSize; // 0x1c
        float m_fSlideCount; // 0x20
        bool m_bFadeDown : 1; // 0x24
        bool m_bSlide : 1;
        bool m_bOverrideVisibility : 1;

        SBloodSplatterData();
        SBloodSplatterData(const float *startPos, const float *dirAndLength, uint32 lSourcePrim, float fSize, float fSlideCount, bool fadeDown, bool bSlide, bool bOverrideVisibility);
        void Reset();
    };

    const ZPropertyInfo &GetProperties() const;
    TypeID GetObjectId() const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZPropertyInfo Info;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    void FadeMark(uint32 lIndex, float fPrc);
    void ClassFrameUpdate();
    void RemoveMark(uint32 lIndex);
    bool MakeBloodSplatterColiCheck(const float *startPos, const float *dirAndLength, COLI &coli) const;
    uint32 CreateBloodSplatter(const COLI *pColi, uint32 lSourcePrim, float fSize, bool fadeDown, bool bSlide, bool bOverrideVisibility);
protected:
    void RestoreLoadedMarks();
    float m_fRadius[16]; // 0x064
    float m_fSlideCount[16]; // 0x0a4
    uintptr m_ProjectMarksIds[16]; // 0x0e4
    uint8 m_ActivePrims[16]; // 0x124
    uint32 m_RemovePrims[16]; // 0x134
    int32 m_StartFrame[16]; // 0x174
    SBloodSplatterData m_BloodSplatterData[16]; // 0x1b4
    bool m_bLoadedDecalsRestored; // 0x434
    float m_fRunMarkMultiplier; // 0x438
    uint32 m_PreCalcPrims[32]; // 0x43c
};

class ZBloodStains : public ZProjectMarks {
    friend struct cProperties;
public:
    ZBloodStains(const char *pName = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZBloodStains();
    virtual void LoadSave(ISerializerStream &stream, const bool isSaving);
    virtual void ClassInit();
    virtual void CallBack(ZDecalCallBack *pDecalCallBack, uint32 lIndex);
    virtual void RunMark(int lIndex);
    struct SBloodStainData {
        V3 m_vPos; // 0x00
        uint32 m_lSourcePrim; // 0x0c
        float m_fSize; // 0x10
        float m_fRunFrameTime; // 0x14
        bool m_bOverrideVisibility : 1; // 0x18

        SBloodStainData();
        SBloodStainData(const float *pos, uint32 lSourcePrim, float fSize, float fRunFrameTime, bool bOverrideVisibility);
        void Reset();
    };

    const ZPropertyInfo &GetProperties() const;
    TypeID GetObjectId() const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZPropertyInfo Info;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    void ClassFrameUpdate();
    void RemoveMark(uint32 lIndex);
    bool MakeBloodStainColiCheck(const float *pos, COLI &coli) const;
    uint32 CreateBloodStain(const COLI *pColi, uint32 lSourcePrim, float fSize, bool bOverrideVisibility);
protected:
    void RestoreLoadedMarks();
    uintptr m_ProjectMarksIds[16]; // 0x064
    uint8 m_ActivePrims[16]; // 0x0a4
    uint32 m_RemovePrims[16]; // 0x0b4
    int32 m_StartFrame[16]; // 0x0f4
    float m_fRunFrameTime[16]; // 0x134
    SBloodStainData m_BloodStainData[16]; // 0x174
    bool m_bLoadedDecalsRestored; // 0x334
    float m_fRunMarkMultiplier; // 0x338
    uint32 m_PreCalcPrims[32]; // 0x33c
};

class ZBloodTrails : public ZProjectMarks {
    friend struct cProperties;
public:
    ZBloodTrails(const char *pName = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZBloodTrails();
    virtual void LoadSave(ISerializerStream &stream, const bool isSaving);
    virtual void ClassInit();
    virtual void RemoveMark(uint32 lIndex);
    const ZPropertyInfo &GetProperties() const;
    TypeID GetObjectId() const;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZPropertyInfo Info;
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    void ClassFrameUpdate();
    void RunMark(int lIndex);
    bool MakeBloodTrailColiCheck(const float *pos, COLI &coli) const;
    uint32 CreateBloodTrail(const COLI *pColi, float fSize, float fRot);
protected:
    void RestoreLoadedMarks();
    uintptr m_ProjectMarksIds[16]; // 0x064
    uint8 m_ActivePrims[16]; // 0x0a4
    uint32 m_RemovePrims[16]; // 0x0b4
    int32 m_StartFrame[16]; // 0x0f4
    float m_fRunFrameTime[16]; // 0x134
    V3 m_vTrailMarkPosition[16]; // 0x174
    float m_fTrailMarkAngle[16]; // 0x234
    float m_fTrailMarkSize[16]; // 0x274
    TScenePropertyID m_MaterialProperty_BloodTrails; // 0x2b4
    float m_fRunMarkMultiplier; // 0x2b8
    bool m_bLoadedDecalsRestored; // 0x2bc
    uint32 m_PreCalcPrims[32]; // 0x2c0
};

typedef char check_zprojectmarks_size[(sizeof(void *) != 4 || (sizeof(ZProjectMarks) == 0x64)) ? 1 : -1];
typedef char check_zbulletmarks_size[(sizeof(void *) != 4 || (sizeof(ZBulletMarks) == 0x304)) ? 1 : -1];
typedef char check_zbloodsplatters_size[(sizeof(void *) != 4 || (sizeof(ZBloodSplatters) == 0x4bc)) ? 1 : -1];
typedef char check_zbloodstains_size[(sizeof(void *) != 4 || (sizeof(ZBloodStains) == 0x3bc)) ? 1 : -1];
typedef char check_zbloodtrails_size[(sizeof(void *) != 4 || (sizeof(ZBloodTrails) == 0x340)) ? 1 : -1];

#endif
