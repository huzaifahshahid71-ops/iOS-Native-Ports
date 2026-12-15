#include "engine/zstdlib/zrunparamanim.h"
#include "engine/zstdlib/chunk.h"
#include "engine/enginedata/exchange_templates.h"

// 0x0012487c: ZRunParamAnim::~ZRunParamAnim (140 bytes)
ZRunParamAnim::~ZRunParamAnim() {
    if (&m_rtParamTab) {
        RefRun run;
        static_cast<REFTAB *>(&m_rtParamTab)->RunInitNxtRef(&run);
        SParamAnim *anim = reinterpret_cast<SParamAnim *>(static_cast<REFTAB *>(&m_rtParamTab)->RunNxtRef(&run));
        while (run._RunPtr) {
            operator delete(anim);
            anim = reinterpret_cast<SParamAnim *>(static_cast<REFTAB *>(&m_rtParamTab)->RunNxtRef(&run));
        }
    }
}

// 0x00124908: ZRunParamAnim::~ZRunParamAnim (148 bytes)

// 0x0012499c: ZRunParamAnim::Create (52 bytes)
bool ZRunParamAnim::Create(CHUNKFILE *pChunkFile, bool bLoop, V1 fFps) {
    m_bLoop = bLoop;
    m_fFps = fFps;
    CreateAnims(pChunkFile);
    return true;
}

// 0x001249d0: ZRunParamAnim::CreateAnims (240 bytes)
void ZRunParamAnim::CreateAnims(CHUNKFILE *pChunkFile) {
    int32 *pData = static_cast<int32 *>(pChunkFile->Data());
    m_lStartFrameNo = pData[0];
    m_lEndFrameNo = pData[1];
    CreateAnim(pChunkFile, PARAM_CAMERA_FOV);
    CreateAnim(pChunkFile, PARAM_LIGHT_MULTIPLIER);
}

// 0x00124ac0: ZRunParamAnim::CreateAnim (704 bytes)
void ZRunParamAnim::CreateAnim(CHUNKFILE *pChunkFile, uint32 lChunkId) {
    CHUNKFILE *pFile = pChunkFile->FindChild(lChunkId);
    if (!pFile)
        return;
    int32 NrEles = pFile->CountData();
    SKey *pKeys = static_cast<SKey *>(pFile->Data());
    SParamAnim *pAnim = 0;
    if (lChunkId == PARAM_CAMERA_FOV || lChunkId == PARAM_LIGHT_MULTIPLIER) {
        pAnim = new SParamAnimFloat;
        pAnim->m_lKeySize = sizeof(SFloatKey);
    }
    if (!pAnim)
        return;
    pAnim->m_lId = lChunkId;
    pAnim->m_pFirstKey = pKeys;
    pAnim->m_pLastKey = reinterpret_cast<SKey *>(reinterpret_cast<char *>(pKeys) + (NrEles - 1) * pAnim->m_lKeySize);
    pAnim->m_pZero = pKeys;
    pAnim->m_pOne = reinterpret_cast<SKey *>(reinterpret_cast<char *>(pKeys) + pAnim->m_lKeySize);
    m_rtParamTab.Add(reinterpret_cast<REF>(pAnim));
}

// 0x00124d80: ZRunParamAnim::Run (412 bytes)
V1 ZRunParamAnim::Run(TIMETYPE lTime) {
    int32 fps = static_cast<int32>(m_fFps * 1024.0f);
    int64 frame = static_cast<int64>(lTime.secs) * fps;
    if (!m_lEndFrameNo)
        return -1.0f;
    if (!m_bLoop && (frame >> 20) > m_lEndFrameNo)
        return -1.0f;
    int32 frameNr = static_cast<int32>((frame % (m_lEndFrameNo << 20)) >> 10);
    m_fFrameNr = frameNr / 1024.0f;
    if (&m_rtParamTab) {
        RefRun run;
        static_cast<REFTAB *>(&m_rtParamTab)->RunInitNxtRef(&run);
        SParamAnim *anim = reinterpret_cast<SParamAnim *>(static_cast<REFTAB *>(&m_rtParamTab)->RunNxtRef(&run));
        while (run._RunPtr) {
            GetKeys(anim);
            float frameDelta = static_cast<float>(anim->m_pOne->lFrameNo) - static_cast<float>(anim->m_pZero->lFrameNo);
            float fraction = (m_fFrameNr - static_cast<float>(anim->m_pZero->lFrameNo)) / frameDelta;
            switch (anim->m_lId) {
            case PARAM_CAMERA_FOV:
            case PARAM_LIGHT_MULTIPLIER: {
                float startValue = static_cast<SFloatKey *>(anim->m_pZero)->fVal;
                float endValue = static_cast<SFloatKey *>(anim->m_pOne)->fVal;
                static_cast<SParamAnimFloat *>(anim)->fValue = (endValue - startValue) * fraction + startValue;
                break;
            }
            }
            anim = reinterpret_cast<SParamAnim *>(static_cast<REFTAB *>(&m_rtParamTab)->RunNxtRef(&run));
        }
    }
    return m_fFrameNr;
}

// 0x00124f1c: ZRunParamAnim::Key (160 bytes)
bool ZRunParamAnim::Key(int32 lId, float &Value) {
    if (&m_rtParamTab) {
        RefRun run;
        static_cast<REFTAB *>(&m_rtParamTab)->RunInitNxtRef(&run);
        SParamAnimFloat *anim = reinterpret_cast<SParamAnimFloat *>(static_cast<REFTAB *>(&m_rtParamTab)->RunNxtRef(&run));
        while (run._RunPtr) {
            if (lId == anim->m_lId) {
                Value = anim->fValue;
                return true;
            }
            anim = reinterpret_cast<SParamAnimFloat *>(static_cast<REFTAB *>(&m_rtParamTab)->RunNxtRef(&run));
        }
    }
    return false;
}

// 0x00124fbc: ZRunParamAnim::GetKeys (80 bytes)
void ZRunParamAnim::GetKeys(SParamAnim *pAnim) {
    pAnim->m_pOne = pAnim->m_pFirstKey;
    while (pAnim->m_pOne->lFrameNo < m_fFrameNr) {
        pAnim->m_pOne = reinterpret_cast<SKey *>(reinterpret_cast<char *>(pAnim->m_pOne) + pAnim->m_lKeySize);
        if (pAnim->m_pOne == pAnim->m_pLastKey)
            break;
    }
    pAnim->m_pZero = reinterpret_cast<SKey *>(reinterpret_cast<char *>(pAnim->m_pOne) - pAnim->m_lKeySize);
}

// 0x0012500c: ZRunParamAnim::LoadSave (200 bytes)
void ZRunParamAnim::LoadSave(ISerializerStream &stream, bool isSaving, CHUNKFILE *pChunkFile) {
    stream.Exchange("m_lStartFrameNo", m_lStartFrameNo);
    stream.Exchange("m_lEndFrameNo", m_lEndFrameNo);
    stream.Exchange("m_fFps", m_fFps);
    stream.Exchange("m_bLoop", m_bLoop);
    stream.Exchange("m_fFrameNr", m_fFrameNr);
    if (!isSaving)
        CreateAnims(pChunkFile);
}

// 0x0043a378: CHUNKFILE::FindChild (344 bytes)
CHUNKFILE *CHUNKFILE::FindChild(int32 Name) {
    CHUNKFILE *ChildPtr = FirstChild();
    if (ChildPtr) {
        for (int32 I = ChildCount(); I > 0; I--) {
            if (ChildPtr->GetName() == Name)
                return ChildPtr;
            ChildPtr = ChildPtr->Next();
        }
    }
    return 0;
}

