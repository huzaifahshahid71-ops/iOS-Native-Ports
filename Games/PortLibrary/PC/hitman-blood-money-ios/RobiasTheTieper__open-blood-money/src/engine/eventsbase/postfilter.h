#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_POSTFILTER_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_POSTFILTER_H

#include "openblood/engine_types.h"
#include "engine/system/scratchpad.h"
#include "engine/camera/basecamera.h"
#include "engine/geomsbase/cbaseevent.h"
class ZCAMERA;
class ZGEOM;
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/zrtstring.h"
#include "engine/zstdlib/zstackarray.h"

class ISerializerStream;
class ZPostFilter;

enum ZPostFilterPriority {
    SCENE = 0,
    SCENEEFFECT = 1,
    CAMERA = 2,
    CAMERAEFFECT = 3
};

#if defined(OPENBLOOD_TARGET_PS2)
enum ZPostFilterScratchpad {
    SPR_POSTFILTER_PALETTES = 0x70000000,
    SPR_POSTFILTER_DEPTH_PALETTE = 0x70000100,
    SPR_POSTFILTER_PALETTE_0 = 0x70000900,
    SPR_POSTFILTER_PALETTE_1 = 0x70001200,
    SPR_POSTFILTER_PALETTE_2 = 0x70001b00,
    SPR_POSTFILTER_PALETTE_3 = 0x70002400
};
#else
unsigned char *const SPR_POSTFILTER_PALETTES = g_Scratchpad;
unsigned char *const SPR_POSTFILTER_DEPTH_PALETTE = g_Scratchpad + 0x0100;
unsigned char *const SPR_POSTFILTER_PALETTE_0 = g_Scratchpad + 0x0900;
unsigned char *const SPR_POSTFILTER_PALETTE_1 = g_Scratchpad + 0x1200;
unsigned char *const SPR_POSTFILTER_PALETTE_2 = g_Scratchpad + 0x1b00;
unsigned char *const SPR_POSTFILTER_PALETTE_3 = g_Scratchpad + 0x2400;
#endif

enum {
    POSTFILTER_PALETTES_PER_STAGE = 9,
    POSTFILTER_BUFFER_1_STAGE = 0,
    POSTFILTER_BUFFER_2_STAGE = 1,
    POSTFILTER_LAST_BUFFER_STAGE = 2,
    POSTFILTER_FINISH_STAGE = 3,
    POSTFILTER_COLOR_STAGE_COUNT = 4,
    POSTFILTER_DEPTH_PALETTE = POSTFILTER_COLOR_STAGE_COUNT * POSTFILTER_PALETTES_PER_STAGE,
    POSTFILTER_PALETTE_COUNT = POSTFILTER_DEPTH_PALETTE + 1,
    POSTFILTER_NO_PALETTE = 0xffff
};

struct ZPostFilterData {
    float m_fLastBlendAmountLastBuffer;
    float m_fLastBlendAmountFrameBuffer;
    float m_fLastBlurriness;
    float m_fDepthBlurriness;
    float m_fLastBlendAngleX;
    float m_fLastBlendAngleY;
    float m_fLastBlendZoomX;
    float m_fLastBlendZoomY;
    float m_fFinishBlendAmount;
    float m_fFinishBlurriness;
    float m_fFinishSelectAmount;
    V2 m_fColorOffsets[3];
    float m_fNoiseScale;
    float m_fNoiseMin;
    float m_fNoiseMax;
    V3 m_fNoiseColor;
    float m_fBloomAmount;
    float m_fBloomBlurriness;
    uint16 m_PalettesUsed[POSTFILTER_PALETTE_COUNT];
    uint16 __Align32;
};

typedef char check_zpostfilterdata_size[(sizeof(ZPostFilterData) == 0xb0) ? 1 : -1];

struct ZPostFilterInfo {
    void SetBlend(const float fValue) {
        m_fBuf1Blend = fValue;
        m_fBuf2Blend = fValue;
        m_fLastBlend = fValue;
        m_fFinishBlend = fValue;
        m_fDepthBlend = fValue;
        m_fColorOffsetsBlend = fValue;
        m_fNoiseBlend = fValue;
        m_fBloomBlend = fValue;
    }

    float m_fValue;
    float m_fBuf1Blend;
    float m_fBuf2Blend;
    float m_fLastBlend;
    float m_fFinishBlend;
    float m_fDepthBlend;
    float m_fColorOffsetsBlend;
    float m_fNoiseBlend;
    float m_fBloomBlend;
    ZPostFilterPriority m_Priority;
    ZPostFilterData *m_pData;
};

typedef char check_zpostfilterinfo_size[(sizeof(void *) != 4 || (sizeof(ZPostFilterInfo) == 0x2c)) ? 1 : -1];

struct PostFilterAnim_Data {
    uint32 m_lFrames;
};

struct PostFilterAnim_BufferData : PostFilterAnim_Data {
    void CopyToPostFilter(ZPostFilterData *pPostFilter, const uint32 lOffset);

    uint16 m_PalettesUsed[POSTFILTER_PALETTES_PER_STAGE];
    uint16 m_Dummy;
};

struct PostFilterAnim_DepthData : PostFilterAnim_Data {
    void CopyToPostFilter(ZPostFilterData *pPostFilter, const uint32 lOffset);

    float m_fDepthBlurriness;
    uint16 m_PaletteUsed;
    uint16 m_Dummy;
};

struct PostFilterAnim_LastData : PostFilterAnim_Data {
    void CopyToPostFilter(ZPostFilterData *pPostFilter, const uint32 lOffset);

    float m_fLastBlendAmountLastBuffer;
    float m_fLastBlendAmountFrameBuffer;
    float m_fLastBlurriness;
    float m_fLastBlendAngleX;
    float m_fLastBlendAngleY;
    float m_fLastBlendZoomX;
    float m_fLastBlendZoomY;
    uint16 m_PalettesUsed[POSTFILTER_PALETTES_PER_STAGE];
    uint16 m_Dummy;
};

struct PostFilterAnim_FinishData : PostFilterAnim_Data {
    void CopyToPostFilter(ZPostFilterData *pPostFilter, const uint32 lOffset);

    float m_fFinishBlendAmount;
    float m_fFinishBlurriness;
    float m_fFinishSelectAmount;
    uint16 m_PalettesUsed[POSTFILTER_PALETTES_PER_STAGE];
    uint16 m_Dummy;
};

struct PostFilterAnim_ColorOffsetData : PostFilterAnim_Data {
    void CopyToPostFilter(ZPostFilterData *pPostFilter, const uint32 lOffset);

    V2 m_fColorOffsets[3];
};

struct PostFilterAnim_NoiseData : PostFilterAnim_Data {
    void CopyToPostFilter(ZPostFilterData *pPostFilter, const uint32 lOffset);

    float m_fNoiseScale;
    float m_fNoiseMin;
    float m_fNoiseMax;
    V3 m_fNoiseColor;
};

struct PostFilterAnim_BloomData : PostFilterAnim_Data {
    void CopyToPostFilter(ZPostFilterData *pPostFilter, const uint32 lOffset);

    float m_fBloomAmount;
    float m_fBloomBlurriness;
};

struct PostFilterAnim_FilterFrames {
    uint32 lPrimBuffer1;
    uint32 lPrimBuffer2;
    uint32 lPrimDepth;
    uint32 lPrimLast;
    uint32 lPrimFinish;
    uint32 lPrimColorOffsets;
    uint32 lPrimNoise;
    uint32 lPrimBloom;
};

struct FilterFrames {
    PostFilterAnim_BufferData *pBuffer1;
    PostFilterAnim_BufferData *pBuffer2;
    PostFilterAnim_DepthData *pDepth;
    PostFilterAnim_LastData *pLast;
    PostFilterAnim_FinishData *pFinish;
    PostFilterAnim_ColorOffsetData *pColorOffsets;
    PostFilterAnim_NoiseData *pNoise;
    PostFilterAnim_BloomData *pBloom;
};

struct ZPostFilterCollectionData {
    int32 m_lNrIndices;
    endian_REF m_Indices[1];
};

class ZPostFilterEvent : public CBaseEvent<ZCAMERA> {
public:
    ZPostFilterEvent();
    virtual ~ZPostFilterEvent();
    const ZPropertyInfo &GetProperties() const;
    EEventPriority GetEventPriority() const;
    void Init();
    void End();
    int32 Command(ZMSG Msg, void *pData);
    void FrameUpdate();
    void GetiPrim(uint32 &default_palette);
    void SetiPrim(const uint32 &default_palette);
    bool PostLoad(ISerializerStream &stream);
    static ZPropertyInfo Info;
protected:
    void UnpackPalette(uint32 no, uint8 *pPalette);
    void MixPalettes();
    const float BlendPalettes(ZPostFilterPriority prio, uint32 lStart, uint8 *pBlendPalettes, uint32 lBlendWeightOffset);
    const float BlendZPalette(ZPostFilterPriority prio, uint8 *TmpPalette, float &fPrioBlend);
    uint16 GetCachePalette(uint32 no);

    ZPostFilter *m_pPostFilter;                       // 0x30
    ZPostFilterData *m_pPostFilterData;               // 0x34
    ZStackArray<32, ZPostFilterInfo *> m_PostFiltersToMix; // 0x38
public:
    static uint16 *m_pPostFilterPalettes;
    static uint16 m_lLowestPriority;
    static uint8 *m_pRevLookup;
};

typedef char check_zpostfilterevent_size[(sizeof(void *) != 4 || (sizeof(ZPostFilterEvent) == 0xbc)) ? 1 : -1];

class ZPostFilterSetEvent : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZPostFilterSetEvent();
    virtual ~ZPostFilterSetEvent();
    const ZPropertyInfo &GetProperties() const;
    EEventPriority GetEventPriority() const;
    void Init();
    void End();
    int32 Command(ZMSG Msg, void *pData);
    void GetiPrim(int &p);
    void SetiPrim(const int &p);
    void GetPriority(ZPostFilterPriority &p);
    void SetPriority(const ZPostFilterPriority &p);
    void GetfBlend(float &p);
    void SetfBlend(const float &p);
    void GetfPriorityBlend(float &p);
    void SetfPriorityBlend(const float &p);
    bool PostLoad(ISerializerStream &stream);
    void PostSave(ISerializerStream &stream);
    static ZPropertyInfo Info;
private:
    int m_iPrim;                       // 0x30
    ZPostFilterInfo m_PostFilterInfo;  // 0x34
    REF m_rPostFilter;                 // 0x60
};

typedef char check_zpostfiltersetevent_size[(sizeof(void *) != 4 || (sizeof(ZPostFilterSetEvent) == 0x64)) ? 1 : -1];

struct ZPostFilterBoxEntry {
    REF m_rPostFilter;
    REF m_rReference;
    REF m_rGeom;
    V3 m_vSize;
    V3 m_vInnerSize;
    V3 m_vOuterSize;
    REF m_rPrim;
    ZPostFilterData *m_pData;
    uint8 m_Priority;
    uint8 m_bEndMarker;
    uint8 m_bActive;
    uint8 m_bDeleted;
    V3 m_vOldReference;
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zpostfilterboxentry_size[(sizeof(ZPostFilterBoxEntry) == 0x48) ? 1 : -1];
#else
struct SPostFilterBoxFileRecord {
    endian_REF m_rPostFilter;
    endian_REF m_rReference;
    endian_REF m_rGeom;
    V3 m_vSize;
    V3 m_vInnerSize;
    V3 m_vOuterSize;
    endian_REF m_rPrim;
    uint32 m_lData;
    uint8 m_Priority;
    uint8 m_bEndMarker;
    uint8 m_bActive;
    uint8 m_bDeleted;
    V3 m_vOldReference;
};
#endif

class ZPostFilterBoxEvent : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    enum EPriority {
        SCENE = 0,
        SCENEEFFECT = 1,
        CAMERA = 2,
        CAMERAEFFECT = 3
    };

    ZPostFilterBoxEvent();
    virtual ~ZPostFilterBoxEvent();
    const ZPropertyInfo &GetProperties() const;
    EEventPriority GetEventPriority() const;
    void Init();
    void CopyData(ZEventBase *pSource);
    void End();
    bool PostLoad(ISerializerStream &stream);
    void PostSave(ISerializerStream &stream);
    void SaveLoadBoxes(ISerializerStream &stream);
    void FrameUpdate();
    void Reset();
    static ZPropertyInfo Info;
private:
    bool RunBox(ZGEOM *pGeom, uint32 lIdx, V3 &vPos, ZPostFilterBoxEntry *pBox);
    void FixBoxes();

    ZPostFilterBoxEntry *m_pPostFilterBoxes;   // 0x030
    ZPostFilterBoxEntry *m_pActiveBoxes[4];    // 0x034
    ZPostFilterInfo m_PostFilterInfo[4];       // 0x044
    REF m_rCutSeqReference;                    // 0x0f4
    REF m_rPostFilter;                         // 0x0f8
    REF m_rReferenceObject;                    // 0x0fc
    V3 m_vOuterSize;                           // 0x100
    ZRTString m_rPostfilterName;               // 0x10c
    EPriority m_ePriority;                     // 0x110
    bool m_bBuf1Enabled;                       // 0x114
    bool m_bBuf2Enabled;                       // 0x115
    bool m_bZEnabled;                          // 0x116
    bool m_bLastEnabled;                       // 0x117
    bool m_bFinishEnabled;                     // 0x118
    bool m_bOffsetEnabled;                     // 0x119
    bool m_bNoiseEnabled;                      // 0x11a
    bool m_bBloomEnabled;                      // 0x11b
    int32 m_lDefaultPalette;                   // 0x11c
};

typedef char check_zpostfilterboxevent_size[(sizeof(void *) != 4 || (sizeof(ZPostFilterBoxEvent) == 0x120)) ? 1 : -1];

class ZHitman3;

class ZPostFilterAnimEvent : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
    friend class ZHitman3;

public:
    enum EPriority {
        SCENE = 0,
        SCENEEFFECT = 1,
        CAMERA = 2,
        CAMERAEFFECT = 3
    };

    struct FrameInfo : ZStructureBase {
        FrameInfo() {
            m_fCurFrame = 0.0f;
            m_iFrame = 0;
            m_iLastFrame = 0xffff;
        }

        void Seek(float fTime);
        TIMETYPE m_tStartFrame;
        uint16 m_iFrame;
        uint16 m_iLastFrame;
        float m_fCurFrame;
        bool m_bLooped;
        static ZPropertyInfo Info;
    };

    ZPostFilterAnimEvent();
    virtual ~ZPostFilterAnimEvent();
    const ZPropertyInfo &GetProperties() const;
    EEventPriority GetEventPriority() const;
    void Init();
    void End();
    int32 Command(ZMSG Msg, void *pData);
    void FrameUpdate();
    void Seek(float fTime);
    float GetPosition();
    void ActivatePostFilterAnim();
    void PausePostFilterAnim();
    void StopPostFilterAnim();
    void ForceUpdatePostFilter(ZMSG Msg);
    float FindLength();
    void SetFramesPerSecond(float fFramePerSecond);
    float GetFramesPerSecond() const;
    bool PostLoad(ISerializerStream &stream);
    void ActivateAnim();
    bool MoveForward(FrameInfo &Frame, const PostFilterAnim_Data *pData, uint32 lStride);
    float FindLength(const PostFilterAnim_Data *data, const uint32 lStepValue);
    static ZPropertyInfo Info;

private:
    ZPostFilterInfo m_PostFilterInfo[2];  // 0x030
    REF m_rPostFilter;                    // 0x088
    FilterFrames m_PostFilterFrames;      // 0x08c
    ZRTString m_szPostFilters;            // 0x0ac
    EPriority m_ePriorityEd;              // 0x0b0
    bool m_bAutoStart;                    // 0x0b4
    bool m_bLoop;                         // 0x0b5
    bool m_bDelete;                       // 0x0b6
    float m_fFPS;                         // 0x0b8
    ZMSG m_msgActivate;                   // 0x0bc
    int32 m_lFilterFrames;                // 0x0c0
    ZPostFilterPriority m_ePriority;      // 0x0c4
public:
    FrameInfo m_Buf1;                     // 0x0c8
    FrameInfo m_Buf2;                     // 0x0d8
    FrameInfo m_Last;                     // 0x0e8
    FrameInfo m_Finish;                   // 0x0f8
    FrameInfo m_Depth;                    // 0x108
    FrameInfo m_ColorOffsets;             // 0x118
    FrameInfo m_Noise;                    // 0x128
    FrameInfo m_Bloom;                    // 0x138
    ZPostFilterData m_PostFilterData[2];  // 0x148
};

typedef char check_zpostfilteranimevent_size[(sizeof(void *) != 4 || (sizeof(ZPostFilterAnimEvent) == 0x2a8)) ? 1 : -1];
typedef char check_zpostfilteranimevent_frameinfo_size[(sizeof(ZPostFilterAnimEvent::FrameInfo) == 0x10) ? 1 : -1];

class ZPostFilterCollectionEvent : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZPostFilterCollectionEvent() { m_szPostFilters.m_StringObject = 0; }
    virtual ~ZPostFilterCollectionEvent();
    const ZPropertyInfo &GetProperties() const;
    EEventPriority GetEventPriority() const;
    bool PostLoad(ISerializerStream &stream);
    uint32 GetPostfilterIndex(int index);
    static ZPropertyInfo Info;
private:
    REFTAB32 m_PostfilterIndices;  // 0x30
    REF m_rPostFilter;             // 0xdc
    ZRTString m_szPostFilters;     // 0xe0
    int32 m_PrimIndex;             // 0xe4
};

typedef char check_zpostfiltercollectionevent_size[(sizeof(void *) != 4 || (sizeof(ZPostFilterCollectionEvent) == 0xe8)) ? 1 : -1];

class ZCutSequencePostFilterCollectionEvent : public CBaseEvent<ZCAMERA> {
    friend struct cProperties;
public:
    virtual ~ZCutSequencePostFilterCollectionEvent();
    const ZPropertyInfo &GetProperties() const;
    bool PostLoad(ISerializerStream &stream);
    uint32 GetPostfilterIndex(int index);
    static ZPropertyInfo Info;
private:
    REFTAB32 m_PostfilterIndices;  // 0x30
    int32 m_PrimIndex;             // 0xdc
};

typedef char check_zcutsequencepostfiltercollectionevent_size[(sizeof(void *) != 4 || (sizeof(ZCutSequencePostFilterCollectionEvent) == 0xe0)) ? 1 : -1];

#endif
