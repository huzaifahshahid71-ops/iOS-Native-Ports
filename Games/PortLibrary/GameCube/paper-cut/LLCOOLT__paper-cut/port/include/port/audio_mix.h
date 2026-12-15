#ifndef PORT_AUDIO_MIX_H
#define PORT_AUDIO_MIX_H

#ifdef __cplusplus
extern "C" {
#endif

/* The settings page's music, sound effect and ambience volumes: the game
 * names the category of each sound as it starts it (pmario_sound.c, and
 * sound.c for streams, which start later); each of the sound's voices is
 * scaled by that category's volume in the software mixer
 * (libs/musyx/src/musyx/runtime/hw_pcmixer.c). Anything else is a sound
 * effect. PORT_MIX_SILENT: a music stream the player's own file plays in
 * place of (port/include/port/music.h), always at 0. */
enum { PORT_MIX_MUSIC, PORT_MIX_SFX, PORT_MIX_AMBIENCE, PORT_MIX_SILENT };

/* Sets the current category (cat >= 0; -1 only reads it) and returns the one before. */
int salPcCategory(int cat);
/* The sound effect slot (1..63, 0 none) the voices starting now belong to; returns the one before (-1 reads it).
 * salPcTagPeakTake: the loudest that slot's voices have been on the main mix since the last take (0..32767, before
 * the category's gain: the game's own sound, heard or not), and starts it again (hw_pcmixer.c). */
int salPcTag(int tag);
int salPcTagPeakTake(int tag);
/* the same slot's loudness: an RMS level (0..32767) over the first 250 ms after it is first heard */
int salPcTagRmsTake(int tag);
int salPcTagRmsPeek(int tag); /* (the same so far, kept) */
int salPcTagPeakPeek(int tag); /* (the loudest so far, kept) */
/* The level scan (sfx_levels_pc.c): the mix held (salPcScanBegin/End, the game thread), one MusyX quantum made and
 * heard by no one (salPcScanQuantum), the scan's tag's voices' sums of squares per 32-frame sub-frame of it (5;
 * salPcScanTake), salPcScanTag(tag) on, (0) off */
/* MusyX's volume curve (v 0..1: a voice's volume over 127) and its stereo pan's gains each side (pan 0..127, 64 the
 * middle, about 0.71 each there) (hw_volconv.c): a sound playing in the game's place follows the game's */
float salPcVolCurve(float v);
void salPcPanGains(int pan, float* left, float* right);
void salPcClearDepop(void); /* (hw_dspctrl.c: the de-pop sums cleared, the scan's voices' DC gone) */
void salPcScanBegin(void);
void salPcScanQuantum(void);
void salPcScanEnd(void);
void salPcScanTag(int tag);
void salPcScanTake(double* sub);
/* gain: 0-1 */
void salPcSetCategoryGain(int cat, float gain);
/* Music past the 32 kHz mixer (libs/musyx/src/musyx/runtime/hw_pc.c): with a 48 kHz output, each quantum's frames
 * go to salPcMix48Hook (music_pc.c's) after the MusyX mix is resampled to 48 kHz, ch channels a frame, the front pair
 * first. salPcAt48: the quantum being made does (portMusicMix leaves those files out). salPcMono: MusyX mixes mono
 * (the game's Sound option). */
extern void (*salPcMix48Hook)(short* out, unsigned frames, int channels);
int salPcAt48(void);
int salPcMono(void);
/* Tests ($TTYD_BUS_BALANCE=1, audio_mix_pc.c): each extra bus's own part of the mix (what it added to out, the
 * frames before against after) and the whole mix's (hw_pc.c, "mix", after the game's Mono) logged as heard, a line
 * a sound (or each second of one that goes on): "[bus-balance] NAME#n: left/right +0.0 dB (N ms)". The audio oracle
 * rows read them; nothing changes in the mix. portBusBalanceRun: mix(out, frames), measured when on. */
void portBusBalanceRun(const char* bus, void (*mix)(short* out, unsigned frames), short* out, unsigned frames);
void portBusBalanceAdd(const char* bus, const short* before, const short* after, unsigned frames);
/* the same for frames of channels (the front pair first) at rate (the music files' 48 kHz path, music_pc.c);
 * portBusBalanceOn: the tests asked for the lines */
void portBusBalanceAddAt(const char* bus, const short* before, const short* after, unsigned frames, int channels,
                         int rate);
int portBusBalanceOn(void);
/* Music dips under voices (Audio > Volume, "Music dips", music_duck, on by default): while Read text aloud speaks
 * or a partner voice plays, the music (the game's, the player's own files) eases down to about a third and comes
 * back when the voice stops. portMusicDuckHold: the game thread asks for the dip for at least ms from now (asked
 * again each frame while a voice speaks); portMusicDuckGain: the dip now, 1 none (the audio thread's, read by the
 * mixers of music that isn't the game's: music_pc.c). Sound only: nothing the game reads changes. */
void portMusicDuckHold(int ms);
float portMusicDuckGain(void);
/* A volume slider's 0-100 as a gain, on an audio taper (squared): 50% sounds
 * about half as loud, where a straight line barely changes until the bottom
 * of the slider (audio_mix_pc.c). 100% is 1, the game's own level. */
float portVolumeGain(int percent);

/* Rate conversion to the mixer's 32 kHz (audio_mix_pc.c) for sources at another rate: the remake's 48 kHz sound
 * effects, music and movies, and the player's own music files. A straight line between two source frames (what
 * every one of them had) folds a faster source's highs back down as tones that aren't in the sound, and its images
 * of the mids with them: a harsh, garbled ring on bright hits, chimes, voices and crowds. This is a windowed sinc
 * instead, cut just under the lower rate's limit. speed: source frames per mixer frame (rate x pitch / 32000). */
#define PORT_RS_HALF 64
typedef struct PortResampler {
    const void* design; /* NULL: the same rate (a straight line between prev and cur, as before) */
    int at;
    short prev[2], cur[2];
    float ring[2][4 * PORT_RS_HALF];
} PortResampler;
void portResamplerInit(PortResampler* r, double speed);
/* A stream: push each source frame as the old way read "next"; out is the sound frac of the way between the last
 * two pushed (late by the filter's half: about 1.3 ms at 48 kHz). */
void portResamplerPush(PortResampler* r, const short* frame);
void portResamplerOut(const PortResampler* r, double frac, short* out);
/* A whole wave (interleaved stereo) at the mixer's rate: a new buffer (malloc) of *outFrames frames, its loop
 * (loopEnd 0: none) at *outLoopStart..*outLoopEnd and still seamless; NULL when there's nothing to do (speed 1).
 * *linearDb (may be NULL): how far the straight line would have been from it, dB below the sound, for the logs. */
short* portResampleWave(const short* pcm, unsigned frames, unsigned loopStart, unsigned loopEnd, double speed,
                        unsigned* outFrames, unsigned* outLoopStart, unsigned* outLoopEnd, float* linearDb);

#ifdef __cplusplus
}
#endif

#endif
