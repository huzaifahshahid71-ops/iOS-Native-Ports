#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZRUNPARAMANIM_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZRUNPARAMANIM_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/reftab.h"

class CHUNKFILE;
class ISerializerStream;

class ZRunParamAnim {
    friend struct ZRunParamAnimChecks;
protected:
    struct SKey {
        int32 lFrameNo;
    };
    struct SFloatKey : SKey {
        float fVal;
    };
    struct SParamAnim {
        int32 m_lKeySize;
        int32 m_lId;
        SKey *m_pFirstKey;
        SKey *m_pLastKey;
        SKey *m_pZero;
        SKey *m_pOne;
    };
    struct SParamAnimFloat : SParamAnim {
        float fValue;
    };

    int32 m_lStartFrameNo;
    int32 m_lEndFrameNo;
    REFTAB32 m_rtParamTab;
    V1 m_fFps;
    bool m_bLoop;
    float m_fFrameNr;

    void CreateAnim(CHUNKFILE *pChunkFile, uint32 lChunkId);
    void GetKeys(SParamAnim *pAnim);

public:
    enum EParamId {
        PARAM_CAMERA_FOV = 0x100001,
        PARAM_LIGHT_MULTIPLIER = 0x100002
    };

    virtual ~ZRunParamAnim();
    virtual bool Create(CHUNKFILE *pChunkFile, bool bLoop, V1 fFps);
    virtual void CreateAnims(CHUNKFILE *pChunkFile);
    virtual V1 Run(TIMETYPE lTime);
    virtual bool Key(int32 lId, float &Value);
    void LoadSave(ISerializerStream &stream, bool isSaving, CHUNKFILE *pChunkFile);

    // Length of the animation in seconds: the frame span divided by its
    // playback rate.
    V1 GetDuration() const { return static_cast<V1>(m_lEndFrameNo - m_lStartFrameNo) / m_fFps; }
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_runparamanim_size[sizeof(ZRunParamAnim) == 0xc4 ? 1 : -1];

struct ZRunParamAnimChecks {
    typedef char check_m_lStartFrameNo_offset[((char *)&((ZRunParamAnim *)0)->m_lStartFrameNo - (char *)0) == 0x4 ? 1 : -1];
    typedef char check_m_lEndFrameNo_offset[((char *)&((ZRunParamAnim *)0)->m_lEndFrameNo - (char *)0) == 0x8 ? 1 : -1];
    typedef char check_m_rtParamTab_offset[((char *)&((ZRunParamAnim *)0)->m_rtParamTab - (char *)0) == 0xc ? 1 : -1];
    typedef char check_m_fFps_offset[((char *)&((ZRunParamAnim *)0)->m_fFps - (char *)0) == 0xb8 ? 1 : -1];
    typedef char check_m_bLoop_offset[((char *)&((ZRunParamAnim *)0)->m_bLoop - (char *)0) == 0xbc ? 1 : -1];
    typedef char check_m_fFrameNr_offset[((char *)&((ZRunParamAnim *)0)->m_fFrameNr - (char *)0) == 0xc0 ? 1 : -1];
};
#endif

#endif
