#include "musyx/platform.h"

#if MUSY_TARGET == MUSY_TARGET_PC
/*
 * MusyX hardware layer for the PC port.
 *
 * The GameCube runs MusyX from the AI DMA interrupt every 5 ms (160 stereo
 * frames at 32 kHz): build the DSP command list for the next buffer, run the
 * aux effects, then advance the sequencer/synth by 5 x 1 ms. Here the host
 * audio callback pulls frames and runs the same interrupt handler per 160-frame
 * quantum; the DSP command list is executed synchronously by the software mixer
 * (hw_pcmixer.c) into the quantum's output buffer.
 *
 * Output: an SDL3 audio stream (S16 stereo 32 kHz) on the Aurora backend. The
 * headless backend has no device: salPcHeadlessPump (called once per video
 * frame) renders the frames due in real time into a null sink, optionally
 * written to a WAV file named by $TTYD_AUDIO_WAV.
 *
 * "Interrupts" (hwDisableIrq/hwEnableIrq, hwIRQEnter/LeaveCritical) are one
 * recursive mutex shared by the game thread and the audio thread.
 */
#include "musyx/assert.h"
#include "musyx/hardware.h"
#include "musyx/hw_pcmixer.h"
#include "musyx/sal.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/** Base address of the audio output buffers in memory. */
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
static CRITICAL_SECTION globalMutex;
static void mutexInit(void) { InitializeCriticalSection(&globalMutex); }
static void mutexLock(void) { EnterCriticalSection(&globalMutex); }
static void mutexUnlock(void) { LeaveCriticalSection(&globalMutex); }
#else
#include <pthread.h>
static pthread_mutex_t globalMutex;
static void mutexInit(void) {
  pthread_mutexattr_t attr;
  pthread_mutexattr_init(&attr);
  pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);
  pthread_mutex_init(&globalMutex, &attr);
  pthread_mutexattr_destroy(&attr);
}
static void mutexLock(void) { pthread_mutex_lock(&globalMutex); }
static void mutexUnlock(void) { pthread_mutex_unlock(&globalMutex); }
#endif

#ifdef TTYD_BACKEND_AURORA
#include <SDL3/SDL.h>
#include "port/ai_pc.h"
#include "port/settings.h"
/* SDL pulls in <stdbool.h>, whose bool macro (_Bool) would shadow MusyX's
 * 4-byte bool typedef that sal.h's prototypes were declared with. */
#undef bool
static SDL_AudioStream* sStream;
/* online co-op's lockstep (port/include/port/platform.h): the device's stream
 * fed by salPcAuroraPump, rendered per frame on the game's thread, so the
 * sequencer keeps to the game's frames on both computers (the game waits on
 * sounds), instead of the device pulling it in wall time */
static int sPush;
static int sPaused; /* salPcSetPaused's: kept, so a device opened again stays paused */
static void salPcOutputFrame(void); /* Speakers / Output rate changed while playing */
int portLockstep(void);
/* port/include/port/video_export.h: a replay's export listening to the mix (NULL: nobody) */
void (*portVideoAudioTap)(const short* stereo, unsigned frames);
/* port/include/port/clip.h: Clip that keeping the sound as the device gets it (NULL: nobody) */
void (*portClipAudioTap)(const short* pcm, unsigned frames, int channels, int rate);
#endif

#define QUANTUM_FRAMES 160
u32 salGetStartDelay(void);
#define OUTPUT_RATE 32000

static volatile int sMutexReady;
static volatile int sStarted;
static SND_SOME_CALLBACK userCallback = NULL;

static s16 sDest[QUANTUM_FRAMES * 2];  /* DSP OUTPUT target (salAiGetDest) */
static s16 sQuantum[QUANTUM_FRAMES * 2]; /* last rendered quantum */
static u32 sQuantumPos = QUANTUM_FRAMES; /* frames of sQuantum already consumed */

/* The Speakers setting (port/settings/features/speakers.cpp): 2, 6 (5.1) or 8
 * (7.1) channels to the device, in SDL's order (front left and right, centre,
 * LFE, back left and right, then for 7.1 side left and right). The front pair
 * is the stereo mix; the rear the surround bus and Pro Logic II's rear pair
 * (hw_pcmixer.c), each to both back speakers (7.1: the back and side pairs);
 * the centre is left silent (the game mixes for two speakers: its centre is
 * the front pair's phantom one); the LFE a low pass (120 Hz) of the front. */
static int sSpeakers = 2;
/* Headphones (3D): the same surround mix, made binaural for two channels
 * (port/src/common/hrtf_pc.c) */
static int sHeadphones;
void portHrtfProcess(short* stereo, const int* s, const int* rl, const int* rr, unsigned frames);
static s16 sMulti[QUANTUM_FRAMES * 8];
static float sLfe;

int salPcSpeakers(void) { return sSpeakers; }

static inline s16 clampS16(s32 v) { return v > 32767 ? 32767 : v < -32768 ? -32768 : (s16)v; }

/* Music past the 32 kHz mixer (port/include/port/music.h portMusicMix48): when the output is 48 kHz, the music
 * files that play in place of the game's streams (the remake's soundtrack, the player's own) are mixed at 48 kHz
 * straight into the device's frames, after the MusyX mix is resampled, instead of into the 32 kHz mix (which keeps
 * nothing above 16 kHz). The hook is music_pc.c's (NULL: no music files in this program, the tests' mixer).
 * sAt48: the quantum being made takes them at 48 kHz, so portMusicMix (32 kHz) leaves them out. */
void (*salPcMix48Hook)(s16* out, u32 frames, int channels);
static int sAt48;
int salPcAt48(void) { return sAt48; }
/* MusyX's output mode is mono (the game's Sound option: synthFlags bit 0, snd_synthapi.c sndOutputMode) */
extern u32 synthFlags;
int salPcMono(void) { return (synthFlags & 1) != 0; }

/* The game's Mono, the whole mix: left and right made one after the port's extra buses are added (portAudioMixExtra:
 * the disc stream, music files, PM64, the remake, sound packs, SPM, movies) and again after the headphones' 3D. MusyX
 * centres its own voices in mono, but a stereo wave, a stereo reverb or a pan a bus works out for itself would still
 * reach one ear more than the other; with this nothing does. */
static void monoFold(s16* stereo, u32 frames) {
  u32 i;
  for (i = 0; i < frames; i++) {
    const s32 m = ((s32)stereo[2 * i] + (s32)stereo[2 * i + 1]) / 2;
    stereo[2 * i] = stereo[2 * i + 1] = (s16)m;
  }
}

/* Tests ($TTYD_BUS_BALANCE, port/include/port/audio_mix.h): the whole mix's left/right balance logged as each bus's
 * is (audio_mix_pc.c sets it; NULL: off, or the tests' mixer with no port code): frames of channels (the front pair
 * first) at rate. The mix as heard: the 32 kHz quantum, or the device's 48 kHz frames once the music files that take
 * the 48 kHz path (sAt48) are in them. */
void (*salPcBalanceHook)(const char* bus, const short* before, const short* after, unsigned frames, int channels,
                         int rate);

static void buildMulti(void) {
  const s32* s = salPcRear(0);
  const s32* rl = salPcRear(1);
  const s32* rr = salPcRear(2);
  const float a = 0.0235f; /* one-pole low pass: 1 - exp(-2 pi 120 / 32000) */
  const int mono = salPcMono();
  u32 i;
  for (i = 0; i < QUANTUM_FRAMES; i++) {
    const s32 l = sQuantum[2 * i], r = sQuantum[2 * i + 1];
    const s32 sur = s != NULL ? s[i] : 0;
    s32 backL = sur + (rl != NULL ? rl[i] : 0), backR = sur + (rr != NULL ? rr[i] : 0);
    s16* o = sMulti + i * sSpeakers;
    if (mono) { /* (the game's Mono: the back pair one as well, as the front) */
      backL = backR = (backL + backR) / 2;
    }
    sLfe += a * ((float)(l + r) * 0.5f - sLfe);
    o[0] = (s16)l;
    o[1] = (s16)r;
    o[2] = 0;
    o[3] = clampS16((s32)sLfe);
    if (sSpeakers == 8) {
      /* the rear spread over the back and side pairs, about -3 dB each */
      o[4] = clampS16(backL * 7 / 10);
      o[5] = clampS16(backR * 7 / 10);
      o[6] = clampS16(backL * 7 / 10);
      o[7] = clampS16(backR * 7 / 10);
    } else {
      o[4] = clampS16(backL);
      o[5] = clampS16(backR);
    }
  }
}
/** PC build version of the frame callback runner (interrupt control compiled out). */
  // OSEnableInterrupts();
  // OSDisableInterrupts();
/** PC build: advances the output buffer index and runs or defers the frame callback; AI DMA calls are commented out. */
  // AIInitDMA(OSCachedToPhysical(salAIBufferBase) + (salAIBufferIndex * DMA_BUFFER_LEN),
  //           DMA_BUFFER_LEN);
static void ensureMutex(void) {
  if (!sMutexReady) {
    mutexInit();
    sMutexReady = 1;
  }
}

/** PC build: marks the (nonexistent) DSP as booted. */
/* One 5 ms "AI interrupt": MusyX renders sDest and advances its logic. */
static void runQuantum(void) {
  portAudioMixUpdate();
  salPcQuantumTick();
  if (sStarted && userCallback != NULL) {
    userCallback();
    memcpy(sQuantum, sDest, sizeof(sQuantum));
  } else {
    memset(sQuantum, 0, sizeof(sQuantum));
  }
  portAudioMixExtra(sQuantum, QUANTUM_FRAMES);
  {
    static int sMonoWas;
    const int mono = salPcMono();
    if (mono != sMonoWas) {
      sMonoWas = mono;
      printf("[audio] mono %s\n", mono ? "on: left and right the same" : "off");
      fflush(stdout);
    }
    if (mono) {
      monoFold(sQuantum, QUANTUM_FRAMES);
    }
  }
#ifdef TTYD_BACKEND_AURORA
  /* a replay saved as a video (port/include/port/video_export.h): the stereo mix, before the headphones' 3D
   * and the speakers' channels */
  if (portVideoAudioTap != NULL) {
    portVideoAudioTap(sQuantum, QUANTUM_FRAMES);
  }
#endif
  if (sHeadphones) {
    portHrtfProcess(sQuantum, salPcRear(0), salPcRear(1), salPcRear(2), QUANTUM_FRAMES);
    if (salPcMono()) {
      monoFold(sQuantum, QUANTUM_FRAMES); /* (its rear pair may differ: one again) */
    }
  }
  if (salPcBalanceHook != NULL && !sAt48) {
    salPcBalanceHook("mix", NULL, sQuantum, QUANTUM_FRAMES, 2, OUTPUT_RATE); /* (sAt48: after the music, below) */
  }
  if (sSpeakers > 2) {
    buildMulti();
  }
  sQuantumPos = 0;
#ifdef TTYD_BACKEND_AURORA
  /* As the AI DMA interrupt: the game's DMA callback (sound.c) sees each block. */
  portAISetDMABuffer(sQuantum, sizeof(sQuantum));
  portAIRunDMACallback();
#endif
}

/** PC build: marks the DSP done and runs a deferred frame callback. */
void salPcRender(s16* out, u32 frames) {
  while (frames != 0) {
    u32 n;
    if (sQuantumPos == QUANTUM_FRAMES) {
      runQuantum();
    }
    n = QUANTUM_FRAMES - sQuantumPos;
    if (n > frames) {
      n = frames;
    }
    memcpy(out, sQuantum + sQuantumPos * 2, n * 2 * sizeof(s16));
    sQuantumPos += n;
    out += n * 2;
    frames -= n;
  }
}

/* 48 kHz output (Audio > Output rate, port/settings/features/speakers.cpp):
 * the mix stays MusyX's 32 kHz (and the same sound everywhere it is compared)
 * and each quantum is resampled here, by exactly 3/2, instead of by the
 * system's mixer or SDL: a polyphase windowed-sinc filter (64 taps a phase,
 * Kaiser window, beta 9; cut-off 15.2 kHz), 32 input frames of delay: flat to
 * 14 kHz, -0.6 dB at 14.5, images above 16 kHz 93 dB down. (16 taps were
 * -2.8 dB at 14 kHz and left the highs' mirror images only 19 dB down at
 * 17 kHz: a dull top with a hash above it.) 160 frames in are always 240
 * out, so each quantum starts on the same phase. */
#define RS_TAPS 64
#define RS_HIST RS_TAPS
#define DEVICE_FRAMES_MAX (QUANTUM_FRAMES * 3 / 2)
static int sDeviceRate = OUTPUT_RATE;
static float sRsCoef[3][RS_TAPS]; /* each output's fraction (0, 1/3, 2/3) */
static float sRsIn[(RS_HIST + QUANTUM_FRAMES) * 8];

static double besselI0(double x) {
  double sum = 1.0, term = 1.0;
  int k;
  for (k = 1; k < 30; k++) {
    term *= (x / (2.0 * k)) * (x / (2.0 * k));
    sum += term;
  }
  return sum;
}

static void resampleInit(void) {
  const double fc = 15200.0 / OUTPUT_RATE, beta = 9.0, half = RS_TAPS / 2;
  int p, j;
  for (p = 0; p < 3; p++) {
    const double frac = p / 3.0;
    double sum = 0.0;
    for (j = 0; j < RS_TAPS; j++) {
      const double d = (j - (RS_TAPS / 2 - 1)) - frac; /* the tap's distance from the output, in input frames */
      const double x = 3.14159265358979 * 2.0 * fc * d;
      const double w = d / half, kaiser = (w <= -1.0 || w >= 1.0) ? 0.0 : besselI0(beta * sqrt(1.0 - w * w)) / besselI0(beta);
      const double h = (d == 0.0 ? 1.0 : sin(x) / x) * kaiser;
      sRsCoef[p][j] = (float)h;
      sum += h;
    }
    for (j = 0; j < RS_TAPS; j++) {
      sRsCoef[p][j] = (float)(sRsCoef[p][j] / sum); /* unity gain at DC in each phase */
    }
  }
  memset(sRsIn, 0, sizeof(sRsIn));
}

/* in: QUANTUM_FRAMES frames of sSpeakers channels at 32 kHz; out: 240 at 48 kHz */
static int resample48(const s16* in, s16* out) {
  const int ch = sSpeakers;
  int i, m, c, j;
  for (i = 0; i < QUANTUM_FRAMES * ch; i++) {
    sRsIn[RS_HIST * ch + i] = in[i];
  }
  for (m = 0; m < DEVICE_FRAMES_MAX; m++) {
    const int twice = m * 2; /* the output's place in input frames, times 3 */
    const int i0 = RS_HIST - RS_TAPS / 2 + twice / 3, p = twice % 3;
    const float* k = sRsCoef[p];
    for (c = 0; c < ch; c++) {
      float acc = 0.0f;
      const float* x = sRsIn + (i0 - (RS_TAPS / 2 - 1)) * ch + c;
      for (j = 0; j < RS_TAPS; j++) {
        acc += x[j * ch] * k[j];
      }
      out[m * ch + c] = clampS16((s32)lrintf(acc));
    }
  }
  memmove(sRsIn, sRsIn + QUANTUM_FRAMES * ch, RS_HIST * ch * sizeof(float));
  return (int)(DEVICE_FRAMES_MAX * ch * sizeof(s16));
}

#ifdef TTYD_BACKEND_AURORA
/* $TTYD_SURROUND_WAV (tests, with $TTYD_FAST: no device): the device's
 * frames, 5.1 or 7.1, written to a WAV file as they're made */
static FILE* sSurroundWav;
static u32 sSurroundFrames;

static void surroundWav(const s16* frames, u32 count) {
  u8 h[44];
  const u32 bytes = sSurroundFrames * (u32)sSpeakers * 2, rate = OUTPUT_RATE;
  const u32 avg = rate * (u32)sSpeakers * 2;
  if (sSurroundWav == NULL) {
    return;
  }
  if (sSurroundFrames == 0) {
    /* the game frame its first sample belongs to: a review clip's sound is cut from here (testpass.py) */
    extern u32 VIGetRetraceCount(void);
    printf("[audio] wav from frame %u, %u Hz, %d channels\n", (unsigned)VIGetRetraceCount(), (unsigned)rate,
           sSpeakers);
    fflush(stdout);
  }
  fseek(sSurroundWav, 0, SEEK_END);
  fwrite(frames, sizeof(s16), count * (u32)sSpeakers, sSurroundWav); /* (little-endian hosts) */
  sSurroundFrames += count;
  memcpy(h, "RIFF\0\0\0\0WAVEfmt \x10\0\0\0\x01\0", 22);
  h[22] = (u8)sSpeakers;
  h[23] = 0;
  memcpy(h + 24, &rate, 4);
  memcpy(h + 28, &avg, 4);
  h[32] = (u8)(sSpeakers * 2);
  h[33] = 0;
  h[34] = 16;
  h[35] = 0;
  memcpy(h + 36, "data", 4);
  {
    const u32 data = bytes + count * (u32)sSpeakers * 2, riff = data + 36;
    memcpy(h + 40, &data, 4);
    memcpy(h + 4, &riff, 4);
  }
  fseek(sSurroundWav, 0, SEEK_SET);
  fwrite(h, 1, sizeof(h), sSurroundWav);
}

/* One quantum for the device: the stereo frames, or the 5.1 / 7.1 ones (buf
 * holds QUANTUM_FRAMES * sSpeakers); its size in bytes. */
static int renderDevice(s16* buf) {
  salPcRender(buf, QUANTUM_FRAMES); /* (a whole quantum: sMulti is the one just made) */
  if (sSpeakers > 2) {
    memcpy(buf, sMulti, QUANTUM_FRAMES * sSpeakers * sizeof(s16));
  }
  surroundWav(buf, QUANTUM_FRAMES);
  return (int)(QUANTUM_FRAMES * sSpeakers * sizeof(s16));
}

/* One quantum as the device takes it (at its rate); its size in bytes. */
static int renderOut(s16* out) {
  s16 buf[QUANTUM_FRAMES * 8];
  int bytes;
  if (sDeviceRate == OUTPUT_RATE) {
    sAt48 = 0;
    bytes = renderDevice(out);
    if (portClipAudioTap != NULL) {
      portClipAudioTap(out, QUANTUM_FRAMES, sSpeakers, OUTPUT_RATE); /* (Clip that: port/clip.h) */
    }
    return bytes;
  }
  /* the music at 48 kHz, unless something takes the 32 kHz mix as the sound itself: the headphones' 3D (made on the
     32 kHz stereo), a replay's video export (its tap) or the surround WAV (a review clip's sound) */
  sAt48 = salPcMix48Hook != NULL && !sHeadphones && portVideoAudioTap == NULL && sSurroundWav == NULL;
  renderDevice(buf);
  bytes = resample48(buf, out);
  if (sAt48) {
    salPcMix48Hook(out, DEVICE_FRAMES_MAX, sSpeakers);
    if (salPcBalanceHook != NULL) {
      salPcBalanceHook("mix", NULL, out, DEVICE_FRAMES_MAX, sSpeakers, sDeviceRate);
    }
  }
  if (portClipAudioTap != NULL) {
    portClipAudioTap(out, DEVICE_FRAMES_MAX, sSpeakers, sDeviceRate); /* (Clip that: port/clip.h) */
  }
  return bytes;
}
#endif

/** PC build: allocates the four output buffers and reports 32000 Hz, without registering an AI DMA callback. */
    // DCFlushRange(salAIBufferBase, DMA_BUFFER_LEN * 4);
    // AIRegisterDMACallback(salCallback);
    // AIInitDMA(OSCachedToPhysical(salAIBufferBase) + (salAIBufferIndex * 0x280), 0x280);
#ifdef TTYD_BACKEND_AURORA
/* The mix held without blocking the device (salPcMixHold, the second screen's menu each frame): the
 * callback renders under sRunLock, taken by trying, and while it is held it gives nothing new; the
 * device plays what is queued meanwhile. Once a hold has been asked for, the callback keeps that much
 * queued ahead (sReserve, about 30 ms) so the device never runs dry through one. Holding the stream's
 * own lock instead (salPcLock) blocked the device thread inside SDL for the whole window: with the
 * second screen open, a crackle each frame. */
static SDL_Mutex* sRunLock;
static SDL_AtomicInt sReserveOn;
static int sMixHeldBy; /* (game thread) 1: sRunLock, 2: the stream's lock (no sRunLock) */

static void SDLCALL audioCallback(void* user, SDL_AudioStream* stream, int additional, int total) {
  s16 buf[DEVICE_FRAMES_MAX * 8];
  int need = additional;
  (void)user;
  if (sRunLock != NULL && !SDL_TryLockMutex(sRunLock)) {
    return; /* held (salPcMixHold): the reserve already queued plays */
  }
  if (SDL_GetAtomicInt(&sReserveOn)) {
    const int reserve = sDeviceRate * sSpeakers * (int)sizeof(s16) * 30 / 1000;
    const int left = total + reserve - SDL_GetAudioStreamQueued(stream);
    if (left > need) {
      need = left;
    }
  }
  while (need > 0) {
    const int bytes = renderOut(buf);
    SDL_PutAudioStreamData(stream, buf, bytes);
    need -= bytes;
  }
  if (sRunLock != NULL) {
    SDL_UnlockMutex(sRunLock);
  }
}

/** PC build: does nothing (the GameCube version starts AI DMA). */
/* No audio device: called once per video frame (vi_aurora.c), renders the
 * frames due into a null sink as the headless backend does, so MusyX and the
 * game's waits on sound still advance. */
static double sPumpDue; /* the 32 kHz frames due, not yet rendered (salPcPumpDue) */

void salPcAuroraPump(double seconds) {
  static int sPrimed;
  s16 buf[DEVICE_FRAMES_MAX * 8];
  int quantumBytes;
  salPcOutputFrame(); /* (first: the stream and its channels as the settings have them now) */
  quantumBytes = (int)((size_t)QUANTUM_FRAMES * (size_t)sDeviceRate / OUTPUT_RATE * (size_t)sSpeakers * sizeof(s16));
  if ((sStream != NULL && !sPush) || !sStarted) {
    return;
  }
  if (sPush && !sPrimed) {
    /* a little silence first (about 60 ms), so the device has some in hand
     * while the frames' audio follows at the game's pace */
    memset(buf, 0, sizeof(buf));
    for (sPrimed = 0; sPrimed < OUTPUT_RATE * 6 / 100 / QUANTUM_FRAMES; sPrimed++) {
      SDL_PutAudioStreamData(sStream, buf, quantumBytes);
    }
    sPrimed = 1;
  }
  sPumpDue += seconds * OUTPUT_RATE;
  if (sPumpDue > OUTPUT_RATE / 4) {
    sPumpDue = OUTPUT_RATE / 4; /* don't try to catch up after a stall */
  }
  while (sPumpDue >= QUANTUM_FRAMES) {
    renderOut(buf); /* (with no device too: the music's 48 kHz path runs, as a player's would) */
    sPumpDue -= QUANTUM_FRAMES;
    /* to the device unless it already has plenty (the game ran ahead of
     * the wall clock): the rendering is the game's either way */
    if (sPush && SDL_GetAudioStreamQueued(sStream) <
                     (int)((size_t)sDeviceRate * 4 / 5 * sizeof(s16) * (size_t)sSpeakers / 4)) {
      SDL_PutAudioStreamData(sStream, buf, quantumBytes);
    }
  }
}
#else
/* Headless null sink. */
static FILE* sWav;
static u32 sWavFrames;
static double sPumpDue;
/* $TTYD_AUDIO_RATE=48000: audio.wav at 48 kHz, made as Aurora's 48 kHz output is (the mix resampled, the music past
   the mixer at 48 kHz); else the 32 kHz mix as it is */

/** PC build: frees the output buffers. */
static void wavHeader(FILE* f, u32 frames) {
  u8 h[44];
  u32 data = frames * 4;
  static const u8 tmpl[44] = {'R', 'I', 'F', 'F', 0, 0, 0, 0, 'W', 'A', 'V', 'E', 'f', 'm', 't',
                              ' ', 16, 0, 0, 0, 1, 0, 2, 0, 0x00, 0x7D, 0, 0, 0x00, 0xF4, 1, 0,
                              4, 0, 16, 0, 'd', 'a', 't', 'a', 0, 0, 0, 0};
  const u32 rate = (u32)sDeviceRate, avg = rate * 4;
  memcpy(h, tmpl, sizeof(h));
  memcpy(h + 24, &rate, 4); /* (little-endian hosts) */
  memcpy(h + 28, &avg, 4);
  h[4] = (u8)(data + 36);
  h[5] = (u8)((data + 36) >> 8);
  h[6] = (u8)((data + 36) >> 16);
  h[7] = (u8)((data + 36) >> 24);
  h[40] = (u8)data;
  h[41] = (u8)(data >> 8);
  h[42] = (u8)(data >> 16);
  h[43] = (u8)(data >> 24);
  fseek(f, 0, SEEK_SET);
  fwrite(h, 1, sizeof(h), f);
  fseek(f, 0, SEEK_END);
}

void salPcHeadlessWrite(const s16* frames, u32 count) {
  u32 i;
  if (sWav == NULL) {
    return;
  }
  if (sWavFrames == 0) {
    /* the retrace its first sample belongs to (tools/port/audio_oracle.py: the log's frames in the WAV) */
    extern u32 VIGetRetraceCount(void);
    printf("[audio] wav from frame %u, %u Hz, 2 channels\n", (unsigned)VIGetRetraceCount(), (unsigned)sDeviceRate);
    fflush(stdout);
  }
  for (i = 0; i < count * 2; i++) {
    u8 b[2] = {(u8)frames[i], (u8)((u16)frames[i] >> 8)};
    fwrite(b, 1, 2, sWav);
  }
  sWavFrames += count;
  wavHeader(sWav, sWavFrames);
}

/* Call once per video frame (VIWaitForRetrace): renders the 32 kHz frames due
 * for `seconds` of elapsed time. */
void salPcHeadlessPump(double seconds) {
  s16 buf[QUANTUM_FRAMES * 2];
  s16 out[DEVICE_FRAMES_MAX * 2];
  if (!sStarted) {
    return;
  }
  sPumpDue += seconds * OUTPUT_RATE;
  if (sPumpDue > OUTPUT_RATE / 4) {
    sPumpDue = OUTPUT_RATE / 4; /* don't try to catch up after a stall */
  }
  while (sPumpDue >= QUANTUM_FRAMES) {
    sAt48 = sDeviceRate != OUTPUT_RATE && salPcMix48Hook != NULL;
    salPcRender(buf, QUANTUM_FRAMES);
    if (sDeviceRate != OUTPUT_RATE) {
      resample48(buf, out);
      if (sAt48) {
        salPcMix48Hook(out, DEVICE_FRAMES_MAX, 2);
        if (salPcBalanceHook != NULL) {
          salPcBalanceHook("mix", NULL, out, DEVICE_FRAMES_MAX, 2, sDeviceRate);
        }
      }
      salPcHeadlessWrite(out, DEVICE_FRAMES_MAX);
    } else {
      salPcHeadlessWrite(buf, QUANTUM_FRAMES);
    }
    sPumpDue -= QUANTUM_FRAMES;
  }
}
#endif

/* portPause (pause_pc.c): the device stops pulling, so MusyX's sequencer and
 * voices stop where they are. Headless audio is rendered per video frame and
 * stops with the frames. */
/* The settings page's volume (port/src/aurora/settings_aurora.c): the
 * device stream's gain, so the mix itself (and its golden hashes) is the
 * same at any volume. */
#ifdef TTYD_BACKEND_AURORA
static float sGain = 1.0f;
static int sMuted; /* rewind (port/src/aurora/rewind_aurora.c): silent while it steps back */

void salPcSetVolume(float gain) {
  sGain = gain;
  if (sStream != NULL) {
    SDL_SetAudioStreamGain(sStream, sMuted ? 0.0f : gain);
  }
}

void salPcSetMuted(int muted) {
  sMuted = muted;
  salPcSetVolume(sGain);
}

/* the gain the device plays at now: the master volume, its mutes and rewind's (dualsense_speaker.cpp) */
float salPcOutputGain(void) {
  return sMuted ? 0.0f : sGain;
}
#else
void salPcSetVolume(float gain) {
  (void)gain;
}

void salPcSetMuted(int muted) {
  (void)muted;
}

float salPcOutputGain(void) {
  return 1.0f;
}
#endif

/* Save states (port/src/aurora/savestate_aurora.c): where the frame-paced
 * rendering is in its 5 ms quanta. MusyX's voices and sequencer step once a
 * quantum, so a state put back with another phase steps them on other frames
 * than the first time, and the game's waits on its sounds come out otherwise. */
double salPcPumpDue(void) {
  return sPumpDue;
}

void salPcSetPumpDue(double due) {
  sPumpDue = due;
}

/* Save states (port/src/aurora/savestate_aurora.c): no audio callback runs
 * between salPcLock and salPcUnlock (SDL calls it with the stream locked). */
void salPcLock(void) {
#ifdef TTYD_BACKEND_AURORA
  if (sStream != NULL) {
    SDL_LockAudioStream(sStream);
  }
#endif
}

void salPcUnlock(void) {
#ifdef TTYD_BACKEND_AURORA
  if (sStream != NULL) {
    SDL_UnlockAudioStream(sStream);
  }
#endif
}

/* The second screen's menu (companion_menu_aurora.c): no mixing runs between these, but the device
 * isn't blocked (see sRunLock). The game thread only; not nested. */
void salPcMixHold(void) {
#ifdef TTYD_BACKEND_AURORA
  sMixHeldBy = 0;
  if (sStream == NULL || sPush) {
    return; /* (fed by the game thread itself: nothing mixes meanwhile) */
  }
  if (sRunLock != NULL) {
    SDL_SetAtomicInt(&sReserveOn, 1);
    SDL_LockMutex(sRunLock); /* (at most a render in flight to wait for) */
    sMixHeldBy = 1;
  } else {
    SDL_LockAudioStream(sStream); /* (no mutex made: as before) */
    sMixHeldBy = 2;
  }
#endif
}

void salPcMixRelease(void) {
#ifdef TTYD_BACKEND_AURORA
  if (sMixHeldBy == 1) {
    SDL_UnlockMutex(sRunLock);
  } else if (sMixHeldBy == 2) {
    SDL_UnlockAudioStream(sStream);
  }
  sMixHeldBy = 0;
#endif
}

/* The level scan (port/src/common/sfx_levels_pc.c, at the start, before anything plays): the mix held as the
 * second screen's menu holds it, a slice of sounds at a time, and MusyX's quanta made one at a time by the scan,
 * heard by no one (the port's buses and the output left out). The scan runs on the link stage's thread while the
 * game's thread waits in the stage (port/include/port/link_wait.h), or on the game's thread without a window: one
 * thread at a time, each hold begun and ended on the same one. */
void salPcScanBegin(void) {
  salPcMixHold();
}

void salPcScanQuantum(void) {
  salPcQuantumTick();
  if (sStarted && userCallback != NULL) {
    userCallback();
  }
}

void salPcScanEnd(void) {
  salPcMixRelease();
}

/* The game thread, each frame of the second screen's menu (companion_menu_aurora.c): on while the second
 * screen is there, a few frames before its first hold, so that hold plays from a reserve already queued;
 * off when it goes, so the mix no longer runs 30 ms ahead of the device for the rest of the run. Only
 * the atomic changes: the callback reads it under sRunLock, after its try-lock, so it never waits on
 * this. A hold sets it too (salPcMixHold). */
void salPcMixReserve(int on) {
#ifdef TTYD_BACKEND_AURORA
  SDL_SetAtomicInt(&sReserveOn, on != 0);
#else
  (void)on;
#endif
}

void salPcSetPaused(int paused) {
#ifdef TTYD_BACKEND_AURORA
  sPaused = paused;
  if (sStream != NULL && sStarted) {
    if (paused) {
      SDL_PauseAudioStreamDevice(sStream);
    } else {
      SDL_ResumeAudioStreamDevice(sStream);
    }
  }
#else
  (void)paused;
#endif
}

#ifdef TTYD_BACKEND_AURORA
static int sSpeakersChoice = -1, sRate48 = -1; /* the settings the output was made for */

/* the Speakers setting (0 stereo, 1 5.1, 2 7.1, 3 headphones) into the mix's channels */
static void setSpeakers(int choice) {
  sSpeakersChoice = choice;
  sSpeakers = choice == 2 ? 8 : choice == 1 ? 6 : 2;
  sHeadphones = choice == 3;
  sLfe = 0.0f;
  memset(sMulti, 0, sizeof(sMulti));
  salPcSetDiscreteRear(sSpeakers > 2 || sHeadphones);
  printf("[audio] speakers: %d channels%s\n", sSpeakers, sHeadphones ? " (headphones 3D)" : "");
  fflush(stdout);
}

static void setDeviceRate(int rate48) {
  sRate48 = rate48;
  sDeviceRate = rate48 ? 48000 : OUTPUT_RATE;
  if (sDeviceRate != OUTPUT_RATE) {
    resampleInit(); /* (its history cleared too: no old channels' frames in the new stream) */
  }
}

/* the device's stream for the speakers and rate set now */
static void openOutput(void) {
  SDL_AudioSpec spec;
  spec.format = SDL_AUDIO_S16;
  spec.channels = sSpeakers;
  spec.freq = sDeviceRate;
  if (!SDL_WasInit(SDL_INIT_AUDIO) && !SDL_InitSubSystem(SDL_INIT_AUDIO)) {
    fprintf(stderr, "MusyX: SDL audio init failed: %s\n", SDL_GetError());
    return;
  }
  sPush = portLockstep(); /* online: fed per frame, no callback */
  if (sRunLock == NULL) {
    sRunLock = SDL_CreateMutex(); /* (before the callback can run) */
  }
  sStream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, sPush ? NULL : audioCallback, NULL);
  if (sStream == NULL) {
    fprintf(stderr, "MusyX: no audio device: %s\n", SDL_GetError());
  } else {
    SDL_SetAudioStreamGain(sStream, sMuted ? 0.0f : sGain);
  }
}

/* Each video frame (the game's thread, salPcAuroraPump): Speakers or Output rate changed in the settings: the
 * device's stream made again for them at once, the game's sound going on where it was. The old stream is
 * destroyed first (SDL waits for a callback still running), so the device thread never reads the channels or the
 * rate while they change. */
static void salPcOutputFrame(void) {
  static int* sSpeakersSetting;
  static int* sRateSetting;
  int speakers, rate48, reopen;
  if (sSpeakersSetting == NULL) {
    sSpeakersSetting = portSettingsDeclare("speakers", 0, 0, 3);
    sRateSetting = portSettingsDeclare("audio_48k", 1, 0, 1);
  }
  speakers = *sSpeakersSetting;
  rate48 = *sRateSetting;
  if (sSpeakersChoice < 0 || (speakers == sSpeakersChoice && rate48 == sRate48)) {
    return; /* (before salInitAi, or nothing changed) */
  }
  reopen = sStream != NULL;
  if (reopen) {
    SDL_DestroyAudioStream(sStream);
    sStream = NULL;
  }
  if (speakers != sSpeakersChoice) {
    setSpeakers(speakers);
  }
  if (rate48 != sRate48) {
    setDeviceRate(rate48);
  }
  printf("[audio] output now %d channels at %d Hz (%s)\n", sSpeakers, sDeviceRate,
         reopen ? "the device opened again" : "no device");
  fflush(stdout);
  if (reopen) {
    openOutput();
    if (sStream != NULL && sStarted && !sPaused) {
      SDL_ResumeAudioStreamDevice(sStream);
    }
  }
}
#endif

bool salInitAi(SND_SOME_CALLBACK callback, u32 unk, u32* outFreq) {
  (void)unk;
  memset(sDest, 0, sizeof(sDest));
  sStarted = FALSE;
  userCallback = callback;
  synthInfo.numSamples = 0x20;
  *outFreq = OUTPUT_RATE;
  portAudioMixUpdate(); /* its settings declared here, before the audio thread reads them */
#ifdef TTYD_BACKEND_AURORA
  {
    /* the speakers: stereo, 5.1 or 7.1 (changed while playing: salPcOutputFrame opens the device again) */
    setSpeakers(*portSettingsDeclare("speakers", 0, 0, 3));
    if (sSurroundWav == NULL && getenv("TTYD_SURROUND_WAV") != NULL) {
      static const u8 kRoom[44] = {0}; /* the header's room, filled in as frames come */
      sSurroundWav = fopen(getenv("TTYD_SURROUND_WAV"), "wb");
      sSurroundFrames = 0;
      if (sSurroundWav != NULL) {
        fwrite(kRoom, 1, sizeof(kRoom), sSurroundWav);
      }
    }
  }
  /* $TTYD_FAST (test runs, frames back to back): no device; salPcAuroraPump
   * renders per frame, so the sequencer keeps to the game's frames, not the
   * wall clock, and runs repeat exactly. */
  /* 48 kHz (the default): resampled here (resample48); 32 kHz as the GameCube */
  setDeviceRate(*portSettingsDeclare("audio_48k", 1, 0, 1));
  if (sStream == NULL && getenv("TTYD_FAST") == NULL) {
    openOutput();
  }
#else
  if (sWav == NULL && getenv("TTYD_AUDIO_WAV") != NULL) {
    if (getenv("TTYD_AUDIO_RATE") != NULL && atoi(getenv("TTYD_AUDIO_RATE")) == 48000) {
      sDeviceRate = 48000;
      resampleInit();
    }
    sWav = fopen(getenv("TTYD_AUDIO_WAV"), "wb");
    if (sWav != NULL) {
      sWavFrames = 0;
      wavHeader(sWav, 0);
    }
  }
  /* Nothing heard or written: the null mix ($TTYD_FULL_MIX=1: every sample
   * made anyway, to compare) */
  salPcSetNullMix(sWav == NULL && getenv("TTYD_FULL_MIX") == NULL);
#endif
  MUSY_DEBUG("MusyX AI interface initialized.\n");
  /* Like the GameCube, sound works (silently) even without an output device. */
  return TRUE;
}

/** PC build: computes the destination index but returns NULL. */
bool salStartAi() {
  sStarted = TRUE;
#ifdef TTYD_BACKEND_AURORA
  if (sStream != NULL) {
    SDL_ResumeAudioStreamDevice(sStream);
  }
#endif
  return TRUE;
}

/** PC build: nothing to start, returns TRUE. */
bool salExitAi() {
#ifdef TTYD_BACKEND_AURORA
  if (sStream != NULL) {
    SDL_DestroyAudioStream(sStream);
    sStream = NULL;
  }
#else
  if (sWav != NULL) {
    fclose(sWav);
    sWav = NULL;
  }
#endif
  sStarted = FALSE;
  return TRUE;
}

/** PC build: empty. */
void* salAiGetDest() { return sDest; }

/** PC build: empty. */
bool salInitDsp(u32 flags) {
  (void)flags;
  return TRUE;
}

bool salExitDsp() { return TRUE; }

void salStartDsp(u16* cmdList) { salPcRunCommandList(cmdList); }

/** PC build: builds the command list but there is no DSP to send it to. */
void salCtrlDsp(s16* dest) {
  salBuildCommandList(dest, salGetStartDelay());
  salStartDsp(dspCmdList);
}

/** PC build: always 0. */
u32 salGetStartDelay(void) { return 0; }

/** PC build: sets the nesting level to 1 and creates the robust global mutex used as the "interrupt" lock. */
void hwInitIrq() {
  // oldState = OSDisableInterrupts();
  ensureMutex();
  /* As on the GameCube, initialisation runs with "interrupts" disabled until
   * hwInit's hwEnableIrq. */
  mutexLock();
}

/** PC build: empty. */
void hwExitIrq() {}

/** PC build: drops the nesting level (the interrupt restore is commented out). */
    // OSRestoreInterrupts(oldState);
void hwEnableIrq() { mutexUnlock(); }

/** PC build: raises the nesting level (the interrupt disable is commented out). */
void hwDisableIrq() {
    // oldState = OSDisableInterrupts();
  ensureMutex();
  mutexLock();
}

/** PC build: takes the global mutex. */
void hwIRQEnterCritical() {
  ensureMutex();
  mutexLock();
}

/** PC build: releases the global mutex. */
void hwIRQLeaveCritical() { mutexUnlock(); }
#endif
