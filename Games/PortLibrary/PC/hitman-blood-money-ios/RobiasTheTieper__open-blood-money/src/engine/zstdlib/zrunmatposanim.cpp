#include "engine/enginedata/exchange_templates.h"
#include "engine/zstdlib/zrunmatposanim.h"
#include "engine/zstdlib/chunk.h"
#include "engine/zstdlib/zkeyspack.h"
#include "engine/zstdlib/zmath.h"
#include "engine/enginedata/enginedatabase.h"

// 0x00124010: ZRunMatPosAnim::LoadObject (208 bytes)
void ZRunMatPosAnim::LoadObject(IInputSerializerStream &stream) {
    stream.Exchange("m_fStTime", m_fStTime.secs);
    stream.Exchange("m_fFPS", m_fFPS);
    stream.Exchange("m_bLoop", m_bLoop);
    stream.Exchange("m_fFrameStart", m_fFrameStart);
    stream.Exchange("m_fFrameEnd", m_fFrameEnd);
    if (m_pChunkFile) {
        SetFrameStart(static_cast<int32>(m_fFrameStart));
        SetFrameEnd(static_cast<int32>(m_fFrameEnd));
    }
}

// 0x001240e0: ZRunMatPosAnim::SaveObject (288 bytes)
void ZRunMatPosAnim::SaveObject(IOutputSerializerStream &stream) {
    int32 &startTime = m_fStTime.secs;
    float &fps = m_fFPS;
    float &frameStart = m_fFrameStart;
    stream.Exchange(stream.GetToken("m_fStTime"), startTime);
    bool &loop = m_bLoop;
    float &frameEnd = m_fFrameEnd;
    stream.Exchange(stream.GetToken("m_fFPS"), fps);
    stream.Exchange(stream.GetToken("m_bLoop"), loop);
    stream.Exchange(stream.GetToken("m_fFrameStart"), frameStart);
    ZToken endToken;
    endToken = stream.GetToken("m_fFrameEnd");
    stream.Exchange(endToken, frameEnd);
}

// 0x00124200: ZRunMatPosAnim::Create (84 bytes)
void ZRunMatPosAnim::Create(CHUNKFILE *pChunkFile, TIMETYPE fTime, bool bLoop, V1 fFPS) {
    m_pChunkFile = pChunkFile;
    m_fStTime = fTime;
    m_bLoop = bLoop;
    m_fFPS = fFPS;
    SetFrameStart(0);
    SetFrameEnd(-1);
}

// 0x00124254: ZRunMatPosAnim::SetChunkFile (8 bytes)
void ZRunMatPosAnim::SetChunkFile(CHUNKFILE *pChunkFile) {
    m_pChunkFile = pChunkFile;
}

// 0x0012425c: ZRunMatPosAnim::GetAnimEndTime (172 bytes)
V1 ZRunMatPosAnim::GetAnimEndTime() const {
    V1 fEndTime = 0.0f;
    if (m_pChunkFile) {
        SWFCKeys *header = static_cast<SWFCKeys *>(m_pChunkFile->Data());
        fEndTime = header->m_lEnd;
    }
    return fEndTime;
}

// 0x00124308: ZRunMatPosAnim::Run (956 bytes)
V1 ZRunMatPosAnim::Run(TIMETYPE fTime, float *m0, float *p0, float fMaxKeyDist) const {
    if (!m_pChunkFile) {
        mreset(m0);
        vsetzero(p0);
        return p0[0];
    }
    bool bReverse = false;
    if (m_fFrameStart > m_fFrameEnd)
        bReverse = true;
    SWFCKeys *header = static_cast<SWFCKeys *>(m_pChunkFile->Data());
    uint32 lNrFrames = header->m_lNrFrames;
    bool bReachedEnd = false;
    TIMETYPE RunTime = fTime - m_fStTime;
    int32 lFps = static_cast<int32>(m_fFPS);
    int32 lFrameNr = 0;
    int32 lRunTime = RunTime.secs;
    if (lRunTime < 0)
        lRunTime = 0;
    lFrameNr = (bReverse ? -lRunTime : lRunTime) * lFps + static_cast<int32>(m_fFrameStart * 1024.0f);
    ZKeysDepack KeysDepack;
    const char *pStaticBuffer = g_pEngineData->GetStaticBuffer();
    const int16 *pKeysQ4 = reinterpret_cast<const int16 *>(pStaticBuffer + header->m_lKeysQ4);
    const char *pOffsetsQ4 = pStaticBuffer + header->m_lOffsetsQ4;
    const char *pTimesQ4 = pStaticBuffer + header->m_lTimesQ4;
    const float *pKeysV3 = reinterpret_cast<const float *>(pStaticBuffer + header->m_lKeysV3);
    const char *pOffsetsV3 = pStaticBuffer + header->m_lOffsetsV3;
    const char *pTimesV3 = pStaticBuffer + header->m_lTimesV3;
    float fFrameNr = 0.0f;
    float q0[4];
    if ((!m_bLoop && m_fFrameEnd * 1024.0f <= lFrameNr && !bReverse) || (!m_bLoop && lFrameNr <= m_fFrameEnd * 1024.0f && bReverse)) {
        fFrameNr = m_fFrameEnd;
        bReachedEnd = true;
    } else {
        if (m_fFrameEnd != m_fFrameStart) {
            int32 lFrames = static_cast<int32>(m_fFrameEnd - m_fFrameStart);
            int32 lFrameStart = static_cast<int32>(m_fFrameStart * 1024.0f);
            lFrameNr = (lFrameNr - lFrameStart) % (lFrames << 10);
            fFrameNr = static_cast<float>(lFrameNr) / 1024.0f;
        }
        fFrameNr += m_fFrameStart;
    }
    fFrameNr -= header->m_lStart;
    fFrameNr /= header->m_lStep;
    if (fFrameNr > static_cast<float>(lNrFrames - 1))
        fFrameNr = static_cast<float>(lNrFrames - 1);
    KeysDepack.DepackV3(p0, fFrameNr, lNrFrames, pOffsetsV3, pTimesV3, pKeysV3);
    KeysDepack.DepackQ4(q0, fFrameNr, lNrFrames, pOffsetsQ4, pTimesQ4, pKeysQ4);
    quattomat(m0, q0);
    if (bReachedEnd) {
        if (m_bLoop)
            return m_fFrameStart;
        return -1.0f;
    }
    return fFrameNr;
}

// 0x001246c4: ZRunMatPosAnim::SetStartTime (28 bytes)
void ZRunMatPosAnim::SetStartTime(TIMETYPE fStartTime) {
    m_fStTime = fStartTime;
}

// 0x001246e0: ZRunMatPosAnim::SetFrameStart (204 bytes)
void ZRunMatPosAnim::SetFrameStart(int32 lFrameStart) {
    if (m_pChunkFile) {
        SWFCKeys *header = static_cast<SWFCKeys *>(m_pChunkFile->Data());
        if (lFrameStart < header->m_lStart)
            lFrameStart = header->m_lStart;
        else if (lFrameStart > header->m_lEnd)
            lFrameStart = header->m_lEnd;
        m_fFrameStart = lFrameStart;
    }
}

// 0x001247ac: ZRunMatPosAnim::SetFrameEnd (208 bytes)
void ZRunMatPosAnim::SetFrameEnd(int32 lFrameEnd) {
    if (m_pChunkFile) {
        SWFCKeys *header = static_cast<SWFCKeys *>(m_pChunkFile->Data());
        if (lFrameEnd < header->m_lStart || lFrameEnd > header->m_lEnd)
            lFrameEnd = header->m_lEnd;
        m_fFrameEnd = lFrameEnd;
    }
}

// 0x0043a220: ISerializerStream::Exchange<int> (72 bytes)
template void ISerializerStream::Exchange<int>(const char *, int &);

// 0x0043a268: ISerializerStream::Exchange<bool> (72 bytes)
template void ISerializerStream::Exchange<bool>(const char *, bool &);

// 0x0043a2b0: ISerializerStream::Exchange<int> (100 bytes)
template void ISerializerStream::Exchange<int>(ZToken, int &);

// 0x0043a314: ISerializerStream::Exchange<bool> (100 bytes)
template void ISerializerStream::Exchange<bool>(ZToken, bool &);

