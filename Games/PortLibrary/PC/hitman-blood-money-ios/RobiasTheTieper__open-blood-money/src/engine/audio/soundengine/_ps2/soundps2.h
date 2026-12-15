#ifndef OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDENGINE__PS2_SOUNDPS2_H
#define OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDENGINE__PS2_SOUNDPS2_H

#include "openblood/engine_types.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/audio/soundengine/soundgraph.h"
#include "engine/drawing/renderbase.h"

// SIF command packet and its status-reply form, as used by the drive commands.
// The two header fields share a 64-bit allocation unit: the original updates
// dsize with a 64-bit read-modify-write, which a 32-bit unit would not produce.
typedef struct {
    unsigned long long psize : 8;
    unsigned long long dsize : 24;
    unsigned int daddr;
    unsigned int fcode;
    unsigned int opt;
} sceSifCmdHdr;

typedef struct {
    sceSifCmdHdr chdr;
    int rno;
    unsigned int value;
} sceSifCmdSRData;

extern sceSifCmdSRData srd;

// SIF callback that turns a CD status word into a global message.
GLOBALMESSAGE ConvCDMsg(int32 lCode);
GLOBALMESSAGE MsgCallBack(void *pData);

// DMA transfer descriptor the SIF library consumes.
typedef struct {
    void *src;
    void *dest;
    int size;
    int attr;
} sceSifDmaTransfer;

// Command buffer shared with the IOP synthesizer, and the DMA packet that
// describes its transfer.
extern char g_CmdFrameBuffer[0x4000];
extern sceSifCmdHdr CommandHeader;

// Header of an SPU memory stream, followed by its body record.
typedef struct {
    char id[4];
    int size;
    int type;
    int rate;
    int ch;
    int interSize;
    int loopStart;
    int loopEnd;
} SpuStreamHeader;

typedef struct {
    char id[4];
    int size;
} SpuStreamBody;

// Types of the synthesizer replies the IOP writes back through the frame buffer.
enum {
    SYNTH_REPLY_DVD_READY = 0x1110,
    SYNTH_REPLY_TIME_INFO = 0x2001
};

// Command types the adapter writes into the frame command buffer. The IOP
// parses the buffer in order and stops at SYNTH_CMD_END_MARKER.
enum ESynthCommandType {
    SYNTH_CMD_START_SOUND = 0x01,
    SYNTH_CMD_SETUP_PATH = 0x30,
    SYNTH_CMD_FILTER_CHAINS_END = 0x31,
    SYNTH_CMD_CHAIN_END = 0x40,
    SYNTH_CMD_CHAIN_BEGIN = 0x41,
    SYNTH_CMD_OCCLUSION = 0x42,
    SYNTH_CMD_DVD_UNLOCK = 0x1111,
    SYNTH_CMD_FRAME_INFO = 0x2002
};

struct SSynthFilterBase : SSynthCmdBase {
    int32 m_lNextFilter; // 0x08
};

// Start of the filter-chain block, one per path of the sound graph.
struct SCmdSetupPath : SSynthCmdBase {
};

// One path of the sound graph. m_bCreate asks the synthesizer to build the
// chain, m_lRemapIdx names the chain.
struct SCmdChainBegin : SSynthCmdBase {
    int32 m_bCreate;   // 0x08
    int32 m_lRemapIdx; // 0x0c
};

struct SCmdChainEnd : SSynthCmdBase {
};

struct SCmdFilterChainsEnd : SSynthCmdBase {
};

// Occlusion amount of one connection, as a fraction of 16384.
struct SCmdOcclusionBase : SSynthFilterBase {
    int32 lOcclusion; // 0x0c
};

// The PS2 memory stream double-buffers one full and one half buffer.
enum {
    MEM_STREAM_BUFFER_SIZE = 0x6000,
    MEM_STREAM_HALF_SIZE = 0x3000
};

// Reply carrying the IOP load figures and the fraction of the frame the
// synthesizer used.
struct SSynthCmdTimeInfo : SSynthCmdBase {
    int32 m_lTimeNumerator;   // 0x08
    int32 m_lTimeDenominator; // 0x0c
    int32 m_lNumStreams;      // 0x10
    int32 m_lNumEffects;      // 0x14
};

// The PS2 memory stream derives from ZMemStream, which already holds the ring
// buffer pointer and sizes; the adapter only re-sizes them in its constructor.
class ZMemStreamPS2 : public ZMemStream {
public:
    ZMemStreamPS2();
    int32 ProcessHeader(char *pSource, int32 lDataLength);
};

// The PS2 adapter derives from ZDllSound; the tail below 0x90bc is its own
// state. Every recovered method other than SignalSynthFrameReady overrides a
// ZDllSound slot, so the class declaration adds exactly one new virtual and the
// emitted vtable matches the reference slot for slot.
class ZDllSoundPS2 : public ZDllSound {
    friend struct ZDllSoundPS2LayoutCheck;

public:
    virtual void SignalSynthFrameReady();

    virtual ~ZDllSoundPS2();
    ZDllSoundPS2();

    int32 IsDVDReady();
    void SendDVDReadyRequest();
    void SendDVDUnlockRequest();
    void Initialize();
    void InstallWavesWait();
    bool InstallWaves(int32 lSize, const char *pszFilename);
    bool RenderFrame();
    int32 GetMemStreamPlayCursor();
    void TransferMemStreamData(char *pSource, int32 lWriteCursor);
    void InitAudioStream();
    void StartAudioStream();
    void StopAudioStream();
    bool RunAudioStream();
    bool SendCmdFrameBuffer();
    bool MemStreamCreate(char *pStreamSource);
    int32 MemStreamBufferSize();
    void MuteAllWaves(float fFadeTime);
    void AddFilterChainCommands();
    void AddSourceCommand(ZSoundObject *pSndObj, SStartSoundBase *pCmd);
    void AddListenerCommands();
    void FreeSynth();
    char *GetSynthCmdArray();
    bool ProcessSynthCmd(const char *pCmd);
    bool SynthModuleReady();
    void ResetSynthReady();
    void SignalSoundEngineReady();
    bool FrameReady();
    bool InstallSynthesizer();

private:
    uint32 m_lTargetSideAddress;                   // 0x90bc
    int32 m_lTransferId;                           // 0x90c0
    int32 m_lBufferHalf;                           // 0x90c4

protected:
    float m_fIOPTime;                              // 0x90c8
    int32 m_lIOPNumStreams;                        // 0x90cc
    int32 m_lIOPNumEffects;                        // 0x90d0

public:
    bool m_bSendDriveReadyRequest;                 // 0x90d4
    bool m_bSendDriveUnlockRequest;                // 0x90d5
    bool m_bIsDVDReady;                            // 0x90d6
};

// The memory-stream cursor is inherited from ZDllSound at 0x5080.
struct ZDllSoundPS2LayoutCheck {
    typedef char check_memstream_cursor_offset[((unsigned int)&(((ZDllSoundPS2 *)0)->m_lMemStreamCursor) == 0x5080) ? 1 : -1];
};

typedef char check_zdllsoundps2_size[(sizeof(ZDllSoundPS2) == 0x90d8) ? 1 : -1];
typedef char check_zdllsoundps2_align[(__alignof__(ZDllSoundPS2) == 4) ? 1 : -1];

#endif
