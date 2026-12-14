#include "engine/system/debugbreak.h"
#include "engine/system/zassert.h"
#include "engine/audio/soundengine/_ps2/soundps2.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/_ps2/ps2registers.h"
#include "engine/system/_ps2/cdread.h"
#include "engine/system/sysinterface.h"

sceSifCmdHdr CommandHeader;
char g_CmdFrameBuffer[SYNTH_CMD_FRAME_SIZE];
sceSifCmdSRData srd;
SSynthReplyBuffer g_SynthCmdArray;
extern "C" int sceSifSetSreg(int reg, unsigned int value);
extern "C" int sceSifGetSreg(int nSreg);
extern "C" void FlushCache(int mode);
extern "C" int sceSifInitCmd(void);
extern "C" int sceSifSendCmd(unsigned int command, void *packet, unsigned int packetSize,
    void *src, void *dest, unsigned int headerSize);
extern "C" void SyncDCache(void *start, void *end);
extern "C" int sceSifDmaStat(int id);
extern "C" int sceSifSetDma(sceSifDmaTransfer *transfer, int count);
void *memcpy(void *, const void *, unsigned int);
bool LoadModule(char *pszFile, int argc, const char *argv);

enum {
    SIF_CMD_SETSREG = 0x80000001,
    SIF_SREG_WAVES_READY = 8,
    SIF_SREG_FRAME_READY = 9,
    SIF_SREG_SYNTH_REQUEST = 0xa,
    SIF_SREG_ENGINE_READY = 0xb,
    SIF_SREG_STREAM_CTRL = 0xc,
    SIF_SREG_SYNTH_REPLY = SIF_SREG_STREAM_CTRL,
    SIF_SREG_SYNTH_READY = 0xd,
    SIF_SREG_CD_STATUS = 0xe,
    SIF_CD_STATUS_ACK = 0x8000,
    SIF_CD_STATUS_LOCAL = 0x80000000,
    SIF_CD_STATUS_CODE_MASK = 0x7fffffff,
    SYNTH_MODULE_PROTOCOL_VERSION = 0x10c,
    SYNTH_REQUEST_ADDRESS = 1,
    MEM_STREAM_DMA_ALIGNMENT = 0x40,
    MEM_STREAM_RING_BYTES = 0x30000,
    MEM_STREAM_PREROLL_BYTES = MEM_STREAM_RING_BYTES / 2,
    STREAM_CMD_START = 0x12344321,
    STREAM_CMD_STOP = 0x43211234
};

// The IOP-side addresses the synthesizer module reported when it was loaded,
// kept here so a later install can reuse them instead of reloading the modules.
static int32 g_lTargetSideAddress = 0;
static int32 g_lMemStreamDataAddr = 0;

// 0x002b68e8: ConvCDMsg (84 bytes)
// The IOP reports a raw CD status code; each known code maps to one message.
// Code 1 (ZCDE_NoError) is reported as-is with no mapped message, so the
// recovered local keeps the reference's uninitialised return.
GLOBALMESSAGE ConvCDMsg(int32 lCode) {
    GLOBALMESSAGE lErrorCode;
    switch (lCode) {
    case 0:
        lErrorCode = NONE;
        break;
    case ZCDE_NoError:
        break;
    case ZCDE_TrayOpen:
    case ZCDE_NoDisc:
    case ZCDE_InvalidDisc:
        lErrorCode = INSERTDISC;
        break;
    case ZCDE_Retrying:
    case ZCDE_DiscUnreadable:
        lErrorCode = READRETRY;
        break;
    case ZCDE_WaitingForDrive:
        lErrorCode = WAITSTABLE;
        break;
    default:
        ZDebugBreak();
        break;
    }
    return lErrorCode;
}

// 0x002b693c: MsgCallBack (232 bytes)
// SIF completion callback of the drive commands. pData points at the status
// word the drive request filled in.
GLOBALMESSAGE MsgCallBack(void *pData) {
    GLOBALMESSAGE lErrorCode;
    int32 *pStatus = static_cast<int32 *>(pData);
    if (*pStatus < 0) {
        *pStatus &= SIF_CD_STATUS_CODE_MASK;
    } else {
        if (sceSifGetSreg(SIF_SREG_CD_STATUS) == SIF_CD_STATUS_ACK) {
            return ConvCDMsg(*pStatus);
        }
        int32 lNew = sceSifGetSreg(SIF_SREG_CD_STATUS) & SIF_CD_STATUS_CODE_MASK;
        if (lNew != ZCDE_NoError) {
            *pStatus = lNew;
        }
    }
    lErrorCode = ConvCDMsg(*pStatus);
    if (!lErrorCode) {
        return NONE;
    }
    sceSifSetSreg(SIF_SREG_CD_STATUS, SIF_CD_STATUS_ACK);
    srd.rno = SIF_SREG_CD_STATUS;
    srd.value = SIF_CD_STATUS_ACK;
    sceSifSendCmd(SIF_CMD_SETSREG, &srd, sizeof(srd), 0, 0, 0);
    return lErrorCode;
}

// 0x002b6a24: ZDllSoundPS2::IsDVDReady (16 bytes)
int32 ZDllSoundPS2::IsDVDReady() {
    return m_bIsDVDReady;
}

// 0x002b6a34: ZDllSoundPS2::SendDVDReadyRequest (24 bytes)
void ZDllSoundPS2::SendDVDReadyRequest() {
    m_bSendDriveReadyRequest = true;
    m_bIsDVDReady = false;
}

// 0x002b6a4c: ZDllSoundPS2::SendDVDUnlockRequest (24 bytes)
void ZDllSoundPS2::SendDVDUnlockRequest() {
    m_bSendDriveUnlockRequest = true;
    m_bIsDVDReady = false;
}

// 0x002b6a64: ZDllSoundPS2::ZDllSoundPS2 (112 bytes)
ZDllSoundPS2::ZDllSoundPS2() {
    m_bIsDVDReady = true;
    m_lTargetSideAddress = 0;
    m_lCmdFrameSize = SYNTH_CMD_FRAME_SIZE;
    m_bSendDriveReadyRequest = false;
    m_bSendDriveUnlockRequest = false;
    m_lTransferId = 0;
    m_pCmdFrameBuffer = g_CmdFrameBuffer;
    m_bMemStream = false;
}

// 0x002b6ad4: ZDllSoundPS2::~ZDllSoundPS2 (44 bytes)
ZDllSoundPS2::~ZDllSoundPS2() {}

// 0x002b6b00: ZDllSoundPS2::~ZDllSoundPS2 (60 bytes)
// The deleting destructor is generated from the same out-of-line definition.

// 0x002b6b3c: ZDllSoundPS2::FreeSynth (8 bytes)
void ZDllSoundPS2::FreeSynth() {
}

// 0x002b6b44: ZDllSoundPS2::GetSynthCmdArray (12 bytes)
char *ZDllSoundPS2::GetSynthCmdArray() {
    return reinterpret_cast<char *>(&g_SynthCmdArray);
}

// 0x002b6b50: ZDllSoundPS2::InstallSynthesizer (568 bytes)
// When the IOP reported the side addresses earlier, installation is just the
// handshake. Otherwise the three audio modules are loaded and their reported
// version and buffer address are stored.
bool ZDllSoundPS2::InstallSynthesizer() {
    int32 lSynthVersion;
    if (g_lTargetSideAddress) {
        m_lTargetSideAddress = g_lTargetSideAddress;
        m_lMemStreamDataAddr = g_lMemStreamDataAddr;
        return true;
    }
    if (!LoadModule(const_cast<char *>("iop/libsd.irx"), 0, 0))
        return false;
    if (!LoadModule(const_cast<char *>("iop/scrtchpd.irx"), 0, 0))
        return false;
    sceSifSetSreg(SIF_SREG_SYNTH_REPLY, 0);
    sceSifSetSreg(SIF_SREG_SYNTH_REQUEST, 0);
    if (!LoadModule(const_cast<char *>("iop/synthcd.irx"), 0, 0))
        return false;
    do {
        lSynthVersion = sceSifGetSreg(SIF_SREG_SYNTH_REPLY);
    } while (!lSynthVersion);
    if (lSynthVersion != SYNTH_MODULE_PROTOCOL_VERSION) {
        *reinterpret_cast<volatile uint64 *>(GS_BGCOLOR_ADDRESS) = 0xff00;
        ZDebugBreak();
    }
    sceSifSetSreg(SIF_SREG_SYNTH_REPLY, 0);
    srd.rno = SIF_SREG_SYNTH_REQUEST;
    srd.value = SYNTH_REQUEST_ADDRESS;
    sceSifSendCmd(SIF_CMD_SETSREG, &srd, sizeof(srd), 0, 0, 0);
    m_lMemStreamDataAddr = 0;
    while (!(m_lMemStreamDataAddr = sceSifGetSreg(SIF_SREG_SYNTH_REPLY))) {
    }
    g_lMemStreamDataAddr = m_lMemStreamDataAddr;
    sceSifSetSreg(SIF_SREG_SYNTH_REQUEST, 0);
    sceSifSetSreg(SIF_SREG_SYNTH_REPLY, 0);
    srd.rno = SIF_SREG_SYNTH_REQUEST;
    srd.value = SYNTH_REQUEST_ADDRESS;
    sceSifSendCmd(SIF_CMD_SETSREG, &srd, sizeof(srd), 0, 0, 0);
    if (!m_lTargetSideAddress) {
        while (!(m_lTargetSideAddress = sceSifGetSreg(SIF_SREG_SYNTH_REPLY))) {
        }
    }
    g_lTargetSideAddress = m_lTargetSideAddress;
    sceSifSetSreg(SIF_SREG_SYNTH_REPLY, 0);
    srd.rno = SIF_SREG_SYNTH_REQUEST;
    srd.value = reinterpret_cast<uint32>(GetSynthCmdArray());
    sceSifSendCmd(SIF_CMD_SETSREG, &srd, sizeof(srd), 0, 0, 0);
    while (!sceSifGetSreg(SIF_SREG_SYNTH_REPLY)) {
    }
    return true;
}

// 0x002b6d88: ZDllSoundPS2::Initialize (84 bytes)
void ZDllSoundPS2::Initialize() {
    sceSifSetSreg(SIF_SREG_SYNTH_READY, 1);
    sceSifSetSreg(SIF_SREG_FRAME_READY, 0);
    SignalSoundEngineReady();
    sceSifInitCmd();
    ZDllSound::Initialize();
}

// 0x002b6ddc: ZDllSoundPS2::RenderFrame (180 bytes)
bool ZDllSoundPS2::RenderFrame() {
    uint32 lStatus = sceSifGetSreg(SIF_SREG_CD_STATUS);
    if (lStatus) {
        lStatus |= SIF_CD_STATUS_LOCAL;
        if (m_bEnableDiscWarning) {
            g_pRenderDll->SetGlobalMessage(MsgCallBack, &lStatus);
        }
        sceSifSetSreg(SIF_SREG_CD_STATUS, 0);
        srd.rno = SIF_SREG_CD_STATUS;
        srd.value = SIF_CD_STATUS_ACK;
        sceSifSendCmd(SIF_CMD_SETSREG, &srd, sizeof(srd), 0, 0, 0);
    }
    ZDllSound::RenderFrame();
    return true;
}

// 0x002b6e90: ZDllSoundPS2::InstallWavesWait (176 bytes)
void ZDllSoundPS2::InstallWavesWait() {
    while (sceSifGetSreg(SIF_SREG_WAVES_READY) == 0) {
        uint32 lStatus = sceSifGetSreg(SIF_SREG_CD_STATUS);
        if (lStatus) {
            lStatus |= SIF_CD_STATUS_LOCAL;
            g_pRenderDll->SetGlobalMessage(MsgCallBack, &lStatus);
            sceSifSetSreg(SIF_SREG_CD_STATUS, 0);
            srd.rno = SIF_SREG_CD_STATUS;
            srd.value = SIF_CD_STATUS_ACK;
            sceSifSendCmd(SIF_CMD_SETSREG, &srd, sizeof(srd), 0, 0, 0);
        }
    }
}

// 0x002b6f40: ZDllSoundPS2::InstallWaves (112 bytes)
bool ZDllSoundPS2::InstallWaves(int32 lSize, const char *pszFilename) {
    sceSifSetSreg(SIF_SREG_WAVES_READY, 0);
    sceSifSetSreg(SIF_SREG_CD_STATUS, 0);
    if (m_bSynthInstalled) {
        return ZDllSound::InstallWaves(lSize, pszFilename);
    }
    return true;
}

// 0x002b6fb0: ZDllSoundPS2::SynthModuleReady (32 bytes)
bool ZDllSoundPS2::SynthModuleReady() {
    return sceSifGetSreg(SIF_SREG_SYNTH_READY) != 0;
}

// 0x002b6fd0: ZDllSoundPS2::ResetSynthReady (28 bytes)
void ZDllSoundPS2::ResetSynthReady() {
    sceSifSetSreg(SIF_SREG_SYNTH_READY, 0);
}

// 0x002b6fec: ZDllSoundPS2::GetMemStreamPlayCursor (8 bytes)
int32 ZDllSoundPS2::GetMemStreamPlayCursor() {
    return m_lMemStreamCursor;
}

// 0x002b6ff4: ZDllSoundPS2::TransferMemStreamData (168 bytes)
void ZDllSoundPS2::TransferMemStreamData(char *pSource, int32 lWriteCursor) {
    if (!m_lMemStreamDataSize)
        return;
    SyncDCache(pSource, pSource + m_lMemStreamDataSize);
    sceSifDmaTransfer dma;
    dma.src = pSource;
    dma.dest = reinterpret_cast<char *>(m_lMemStreamDataAddr) + lWriteCursor;
    dma.size = m_lMemStreamDataSize;
    dma.attr = 0;
    while (sceSifDmaStat(m_lTransferId) >= 0) {
    }
    m_lTransferId = sceSifSetDma(&dma, 1);
    while (sceSifDmaStat(m_lTransferId) >= 0) {
    }
}

// 0x002b709c: ZDllSoundPS2::InitAudioStream (24 bytes)
void ZDllSoundPS2::InitAudioStream() {
    m_bMemStreamFirst = true;
    m_lBufferHalf = 0;
}

// 0x002b70b4: ZDllSoundPS2::StartAudioStream (72 bytes)
void ZDllSoundPS2::StartAudioStream() {
    srd.rno = SIF_SREG_STREAM_CTRL;
    srd.value = STREAM_CMD_START;
    sceSifSendCmd(SIF_CMD_SETSREG, &srd, sizeof(srd), 0, 0, 0);
}

// 0x002b70fc: ZDllSoundPS2::StopAudioStream (72 bytes)
void ZDllSoundPS2::StopAudioStream() {
    srd.rno = SIF_SREG_STREAM_CTRL;
    srd.value = STREAM_CMD_STOP;
    sceSifSendCmd(SIF_CMD_SETSREG, &srd, sizeof(srd), 0, 0, 0);
}

// 0x002b7144: ZDllSoundPS2::RunAudioStream (324 bytes)
// Pulls the next half of the streamed wave out of the ring buffer, copies it
// into a cache-line aligned transfer buffer and hands it to the IOP.
bool ZDllSoundPS2::RunAudioStream() {
    char transferStorage[MEM_STREAM_BUFFER_SIZE + MEM_STREAM_DMA_ALIGNMENT];
    char *pContiguous;
    int32 lContiguousBytes;
    char *pWrapped;
    int32 lWrappedBytes;
    int32 lWriteCursor;

    if (!m_pMemStream)
        return false;
    if (m_bMemStreamFirst) {
        lWriteCursor = 0;
        m_lBufferHalf = 0;
        m_lMemStreamDataSize = MEM_STREAM_BUFFER_SIZE;
    } else {
        int32 lPlayingHalf = sceSifGetSreg(SIF_SREG_STREAM_CTRL) / MEM_STREAM_HALF_SIZE;
        if (lPlayingHalf == m_lBufferHalf)
            return false;
        m_lBufferHalf = lPlayingHalf;
        m_lMemStreamDataSize = MEM_STREAM_HALF_SIZE;
        lWriteCursor = (1 - m_lBufferHalf) * MEM_STREAM_HALF_SIZE;
    }
    if (!m_pMemStream->GetData(m_lMemStreamDataSize, &pContiguous, &lContiguousBytes, &pWrapped, &lWrappedBytes))
        return false;
    char *pTransferBuffer =
        reinterpret_cast<char *>((reinterpret_cast<uint32>(transferStorage) + MEM_STREAM_DMA_ALIGNMENT - 1) & ~(MEM_STREAM_DMA_ALIGNMENT - 1));
    if (lContiguousBytes)
        memcpy(pTransferBuffer, pContiguous, lContiguousBytes);
    if (lWrappedBytes)
        memcpy(pTransferBuffer + lContiguousBytes, pWrapped, lWrappedBytes);
    TransferMemStreamData(pTransferBuffer, lWriteCursor);
    if (m_bMemStreamFirst) {
        StartAudioStream();
        m_bMemStreamFirst = false;
    }
    return true;
}

// 0x002b7288: ZDllSoundPS2::SendCmdFrameBuffer (228 bytes)
// Queues the command frame buffer for a DMA transfer to the IOP-side address
// the synthesizer reported. The reference has no return statement on the
// success path: it falls off the end after queueing the transfer, so the
// returned bool is whatever the return register happened to hold. The caller
// ignores it.
bool ZDllSoundPS2::SendCmdFrameBuffer() {
    if (!m_lTargetSideAddress)
        return false;
    if (!ZDllSound::SendCmdFrameBuffer())
        return false;
    CommandHeader.psize = sizeof(CommandHeader);
    CommandHeader.dsize = sizeof(g_CmdFrameBuffer);
    CommandHeader.opt = 0;
    char *pBuffer = GetCmdFrameBuffer();
    CommandHeader.daddr = reinterpret_cast<uint32>(pBuffer);
    CommandHeader.fcode = 0;
    SyncDCache(pBuffer, pBuffer + sizeof(g_CmdFrameBuffer));
    while (sceSifDmaStat(m_lTransferId) >= 0) {
    }
    m_lTransferId = sceSifSendCmd(0, &CommandHeader, sizeof(CommandHeader),
        GetCmdFrameBuffer(),
        reinterpret_cast<void *>(m_lTargetSideAddress),
        sizeof(g_CmdFrameBuffer));
}

// 0x002b736c: ZDllSoundPS2::FrameReady (68 bytes)
bool ZDllSoundPS2::FrameReady() {
    if (sceSifGetSreg(SIF_SREG_FRAME_READY)) {
        sceSifSetSreg(SIF_SREG_FRAME_READY, 0);
        FlushCache(0);
        return true;
    }
    return false;
}

// 0x002b73b0: ZDllSoundPS2::SignalSoundEngineReady (68 bytes)
void ZDllSoundPS2::SignalSoundEngineReady() {
    srd.rno = SIF_SREG_ENGINE_READY;
    srd.value = 1;
    sceSifSendCmd(SIF_CMD_SETSREG, &srd, sizeof(srd), 0, 0, 0);
}

// 0x002b73f4: ZDllSoundPS2::AddFilterChainCommands (540 bytes)
// Appends the path and occlusion commands of the sound graph to the frame
// command buffer, preceded by the pending drive requests.
void ZDllSoundPS2::AddFilterChainCommands() {
    if (m_lFrameCount == 5) {
        SSynthCmdBase *pCmd = reinterpret_cast<SSynthCmdBase *>(m_pCmdDat);
        pCmd->m_lType = SYNTH_CMD_FRAME_INFO;
        m_pCmdDat = reinterpret_cast<char *>(pCmd + 1);
        pCmd->m_lSize = sizeof(SSynthCmdBase);
    }
    if (m_bSendDriveReadyRequest) {
        SSynthCmdBase *pCmd = reinterpret_cast<SSynthCmdBase *>(m_pCmdDat);
        m_bSendDriveReadyRequest = false;
        pCmd->m_lType = SYNTH_REPLY_DVD_READY;
        m_pCmdDat = reinterpret_cast<char *>(pCmd + 1);
        pCmd->m_lSize = sizeof(SSynthCmdBase);
    }
    if (m_bSendDriveUnlockRequest) {
        SSynthCmdBase *pCmd = reinterpret_cast<SSynthCmdBase *>(m_pCmdDat);
        m_bSendDriveUnlockRequest = false;
        pCmd->m_lType = SYNTH_CMD_DVD_UNLOCK;
        m_pCmdDat = reinterpret_cast<char *>(pCmd + 1);
        pCmd->m_lSize = sizeof(SSynthCmdBase);
    }
    if (m_pSoundGraph) {
        SCmdSetupPath *pCmd = reinterpret_cast<SCmdSetupPath *>(m_pCmdDat);
        SPath *pPathes = m_pSoundGraph->m_Pathes;
        pCmd->m_lType = SYNTH_CMD_SETUP_PATH;
        m_pCmdDat = reinterpret_cast<char *>(pCmd + 1);
        pCmd->m_lSize = sizeof(SCmdSetupPath);
        for (int32 a = 0; a < m_pSoundGraph->m_lNumPathes; a++) {
            SCmdChainBegin *pCmdBegin = reinterpret_cast<SCmdChainBegin *>(m_pCmdDat);
            pCmdBegin->m_lType = SYNTH_CMD_CHAIN_BEGIN;
            pCmdBegin->m_lSize = sizeof(SCmdChainBegin);
            m_pCmdDat = reinterpret_cast<char *>(pCmdBegin + 1);
            pCmdBegin->m_bCreate = pPathes[a].m_bNew;
            pCmdBegin->m_lRemapIdx = pPathes[a].m_lRemapIdx;
            for (int32 i = 0; i < pPathes[a].m_lNumConnections; i++) {
                // Only an occlusion filter of a known, non-reverb kind produces a
                // command. The reference tests the type at each level here, and
                // keeping the guards separate reproduces its branch layout.
                if (pPathes[a].m_Filters[i].m_lType < FILTER_TYPE_PS2_END) {
                    if (pPathes[a].m_Filters[i].m_lType < FILTER_TYPE_REVERB) {
                        if (pPathes[a].m_Filters[i].m_lType == FILTER_TYPE_OCCLUSION) {
                            SExit *pExit = &m_pSoundGraph->m_pExits[pPathes[a].m_Filters[i].m_lIdx];
                            SCmdOcclusionBase *pCmd = reinterpret_cast<SCmdOcclusionBase *>(m_pCmdDat);
                            pCmd->m_lSize = sizeof(SCmdOcclusionBase);
                            pCmd->m_lType = SYNTH_CMD_OCCLUSION;
                            float fOccl = (1.0f - pExit->m_fOpenness) * (1.0f - pExit->m_fOpenness);
                            pCmd->lOcclusion = static_cast<int32>(fOccl * 16384.0f);
                            m_pCmdDat = reinterpret_cast<char *>(pCmd + 1);
                        }
                    }
                }
            }
            SCmdChainEnd *pCmdEnd = reinterpret_cast<SCmdChainEnd *>(m_pCmdDat);
            pCmdEnd->m_lType = SYNTH_CMD_CHAIN_END;
            pCmdEnd->m_lSize = sizeof(SCmdChainEnd);
            m_pCmdDat = reinterpret_cast<char *>(pCmdEnd + 1);
        }
        SCmdFilterChainsEnd *pCmdEnd = reinterpret_cast<SCmdFilterChainsEnd *>(m_pCmdDat);
        pCmdEnd->m_lType = SYNTH_CMD_FILTER_CHAINS_END;
        m_pCmdDat = reinterpret_cast<char *>(pCmdEnd + 1);
        pCmdEnd->m_lSize = sizeof(SCmdFilterChainsEnd);
    }
}

// 0x002b7610: ZDllSoundPS2::AddSourceCommand (1180 bytes)
void ZDllSoundPS2::AddSourceCommand(ZSoundObject *pSndObj, SStartSoundBase *pCmd) {
    V3 vCamDir;
    V3 vq;
    V3 vTop;
    float fVolume;
    float fVolL;
    float fVolR;
    float fVolRS;
    int32 lVolLS;
    int32 lFrequency;

    v3copy(vCamDir, &m_mListener[0]);
    v3copy(vq, &m_mListener[6]);
    v3copy(vTop, &m_mListener[3]);

    pCmd->m_lType = SYNTH_CMD_START_SOUND;
    pCmd->m_lSize = sizeof(SStartSoundBase);

    if (pSndObj->GetSourceType() == ZAudioTypes::Base || pSndObj->GetSourceType() == ZAudioTypes::LocationSounds) {
        ZGEOM *pPlayer = GetPlayerListener();
        if (!m_bMultiListener && pPlayer && pSndObj->GetSourceType() == ZAudioTypes::Base && pSndObj->m_fInnerConeAngle != 360.0f) {
            M33 mPlayerRot;
            V3 vPlayerPos;
            pPlayer->GetRootTM(mPlayerRot, vPlayerPos);
            vPlayerPos[1] += 180.0f;
            fVolume = GetSndVolume(vPlayerPos, pSndObj);
        } else {
            fVolume = GetSndVolume(m_vListener, pSndObj);
        }
    } else {
        fVolume = pSndObj->GetConeVolume();
    }

    fVolL = fVolume;
    fVolR = fVolume;
    fVolRS = fVolume;
    pCmd->m_lAngleH = 0;

    switch (pSndObj->GetSourceType()) {
    case ZAudioTypes::Base:
    case ZAudioTypes::LocationSounds: {
        V3 vS;
        V3 vDir;
        v3copy(vS, pSndObj->GetPosition());
        vsub(vDir, pSndObj->GetPosition(), m_vListener);
        V1 Dist = vlen(vDir);
        vnorm(vDir);
        if (Dist == 0.0f)
            Dist = 1.0f;
        if (pSndObj->GetMinDistance() < Dist) {
            float fHalfings = Dist / pSndObj->GetMinDistance();
            fVolume /= fHalfings;
        }
        fVolume *= 0.5f;
        V3 vs;
        vsub(vs, vS, m_vRealListenerPos);
        if (vs[0] == 0.0f && vs[1] == 0.0f && vs[2] == 0.0f)
            zmath::vset(vs, 0.0f, 0.0f, 1.0f);
        else
            vmtmul(vs, m_mListener);
        float fAngle = GetAngle(vs[2], vs[0]);
        pCmd->m_lAngleH = static_cast<int32>(RadToDeg(fAngle));
        break;
    }
    case ZAudioTypes::Sound:
    case ZAudioTypes::Set:
    case ZAudioTypes::Seq:
    case ZAudioTypes::Wave:
    case ZAudioTypes::Def:
    case ZAudioTypes::DefMaster:
    case ZAudioTypes::RoomEffect:
    case ZAudioTypes::LowPass:
    case ZAudioTypes::Ambience:
    case ZAudioTypes::LocationCues:
        fVolR = fVolume;
        fVolL = fVolume;
        break;
    default:
        ZDebugBreak();
        break;
    }
    float fVolumeScale = fVolume * SYNTH_VOLUME_FULL_SCALE / 100.0f;
    float fVolLScale = fVolL * SYNTH_VOLUME_FULL_SCALE / 100.0f;
    float fVolRScale = fVolR * SYNTH_VOLUME_FULL_SCALE / 100.0f;
    lVolLS = static_cast<int32>(fVolRS * SYNTH_VOLUME_FULL_SCALE / 100.0f);
    ZASSERT(fVolume <= 100.0f && fVolR <= 100.0f);

    pCmd->m_lVolume = static_cast<int32>(fVolumeScale);
    pCmd->m_lVolumeL = static_cast<int32>(fVolLScale);
    pCmd->m_lVolumeR = static_cast<int32>(fVolRScale);
    pCmd->m_lVolumeLS = lVolLS;
    pCmd->m_lVolumeRS = lVolLS;
    pCmd->m_lType = SYNTH_CMD_START_SOUND;
    pCmd->m_lSize = sizeof(SStartSoundBase);
    lFrequency = pSndObj->GetPitch();
    if (pSndObj->GetGroup())
        lFrequency = static_cast<int32>(lFrequency + pSndObj->GetGroup()->GetPitch());
    if (lFrequency < 0) {
        float fPitchMagnitude = -static_cast<float>(lFrequency);
        lFrequency = static_cast<int32>(4096.0f * (1.0f / (fPitchMagnitude / 1200.0f + 1.0f)));
    } else {
        lFrequency = static_cast<int32>(4096.0f * (1.0f + static_cast<float>(lFrequency) / 1200.0f));
    }
    pCmd->m_lPitch = lFrequency;
}

// 0x002b7aac: ZDllSoundPS2::MuteAllWaves (36 bytes)
// The IOP synthesizer mutes every voice itself; the fade time is not used.
void ZDllSoundPS2::MuteAllWaves(float) {
    SendSynthCmd(SYNTH_CMD_MUTE_ALL_WAVES);
}

// 0x002b7ad0: ZDllSoundPS2::ProcessSynthCmd (112 bytes)
bool ZDllSoundPS2::ProcessSynthCmd(const char *pCmd) {
    const SSynthCmdTimeInfo *pInfo = reinterpret_cast<const SSynthCmdTimeInfo *>(pCmd);
    switch (pInfo->m_lType) {
    case SYNTH_REPLY_TIME_INFO:
        m_fIOPTime = static_cast<float>(pInfo->m_lTimeNumerator) / static_cast<float>(pInfo->m_lTimeDenominator);
        m_lIOPNumStreams = pInfo->m_lNumStreams;
        m_lIOPNumEffects = pInfo->m_lNumEffects;
        break;
    case SYNTH_REPLY_DVD_READY:
        m_bIsDVDReady = true;
        break;
    default:
        return false;
    }
    return true;
}

// 0x002b7b40: ZDllSoundPS2::AddListenerCommands (8 bytes)
void ZDllSoundPS2::AddListenerCommands() {}

// 0x002b7b48: ZDllSoundPS2::MemStreamCreate (88 bytes)
// The PS2 stream is preloaded: the caller's buffer becomes the ring buffer.
bool ZDllSoundPS2::MemStreamCreate(char *pStreamSource) {
    ZDllSound::MemStreamCreate(pStreamSource);
    m_pMemStream = new ZMemStreamPS2;
    m_pMemStream->m_pBuffer = pStreamSource;
    return true;
}

// 0x002b7ba0: ZDllSoundPS2::MemStreamBufferSize (8 bytes)
int32 ZDllSoundPS2::MemStreamBufferSize() {
    return MEM_STREAM_RING_BYTES;
}

// 0x002b7ba8: ZMemStreamPS2::ZMemStreamPS2 (68 bytes)
ZMemStreamPS2::ZMemStreamPS2() {
    m_lDestBufferSize = MEM_STREAM_PREROLL_BYTES;
    m_lRingBufferSize = MEM_STREAM_RING_BYTES;
}

// 0x002b7bec: ZMemStreamPS2::ProcessHeader (68 bytes)
int32 ZMemStreamPS2::ProcessHeader(char *pSource, int32 lDataLength) {
    SpuStreamHeader sshd;
    SpuStreamBody ssbd;
    memcpy(&sshd, pSource, sizeof(sshd));
    memcpy(&ssbd, pSource + sizeof(sshd), sizeof(ssbd));
    return sizeof(sshd) + sizeof(ssbd);
}

// 0x0045c630: non-virtual thunk to ZDllSoundPS2::~ZDllSoundPS2() (24 bytes)
// Generated with the secondary ZSerializable vtable.

// 0x0045c648: non-virtual thunk to ZDllSoundPS2::~ZDllSoundPS2() (24 bytes)
// Generated with the secondary ZSerializable vtable.

// 0x0045c660: ZDllSoundPS2::SignalSynthFrameReady (8 bytes)
void ZDllSoundPS2::SignalSynthFrameReady() {}

