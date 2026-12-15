#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZRUNMATPOSANIM_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_ZRUNMATPOSANIM_H

#include "openblood/engine_types.h"

class CHUNKFILE;
class IInputSerializerStream;
class IOutputSerializerStream;

class ZRunMatPosAnim {
    friend struct ZRunMatPosAnimChecks;
protected:
    TIMETYPE m_fStTime;
    V1 m_fFPS;
    bool m_bLoop;
    CHUNKFILE *m_pChunkFile;
    float m_fFrameStart;
    float m_fFrameEnd;

public:
    ZRunMatPosAnim() : m_fStTime(0) {}
    virtual void LoadObject(IInputSerializerStream &stream);
    virtual void SaveObject(IOutputSerializerStream &stream);
    void Create(CHUNKFILE *pChunkFile, TIMETYPE fTime, bool bLoop, V1 fFPS);
    void SetChunkFile(CHUNKFILE *pChunkFile);
    V1 GetAnimEndTime() const;
    V1 Run(TIMETYPE fTime, float *m0, float *p0, float fMaxKeyDist) const;
    void SetStartTime(TIMETYPE fStartTime);
    void SetFrameStart(int32 lFrameStart);
    void SetFrameEnd(int32 lFrameEnd);
    float GetFrameStart() const { return m_fFrameStart; }
    float GetFrameEnd() const { return m_fFrameEnd; }
    V1 GetFPS() const { return m_fFPS; }
    TIMETYPE GetStartTime() const { return m_fStTime; }
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_runmatposanim_size[sizeof(ZRunMatPosAnim) == 0x1c ? 1 : -1];

struct ZRunMatPosAnimChecks {
    typedef char check_m_fStTime_offset[((char *)&((ZRunMatPosAnim *)0)->m_fStTime - (char *)0) == 0x4 ? 1 : -1];
    typedef char check_m_fFPS_offset[((char *)&((ZRunMatPosAnim *)0)->m_fFPS - (char *)0) == 0x8 ? 1 : -1];
    typedef char check_m_bLoop_offset[((char *)&((ZRunMatPosAnim *)0)->m_bLoop - (char *)0) == 0xc ? 1 : -1];
    typedef char check_m_pChunkFile_offset[((char *)&((ZRunMatPosAnim *)0)->m_pChunkFile - (char *)0) == 0x10 ? 1 : -1];
    typedef char check_m_fFrameStart_offset[((char *)&((ZRunMatPosAnim *)0)->m_fFrameStart - (char *)0) == 0x14 ? 1 : -1];
    typedef char check_m_fFrameEnd_offset[((char *)&((ZRunMatPosAnim *)0)->m_fFrameEnd - (char *)0) == 0x18 ? 1 : -1];
};
#endif

#endif
