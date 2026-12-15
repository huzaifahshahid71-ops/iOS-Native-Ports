// Algorithmic room reverb for the SDL mixer.
//
// The structure follows the EAX 3 / I3DL2 listener model the PC release
// configures per room: the wet bus is low-passed by RoomHF, delayed by
// ReflectionsDelay into a tapped line of early reflections, and delayed a
// further ReverbDelay into a diffused eight-line feedback delay network for the
// late reverb. Every line of the network loses DecayTime's 60 dB per second,
// and a one-pole low-pass in each line makes the high frequencies (at
// HFReference) decay DecayHFRatio times as long. Room, Reflections and Reverb
// set the levels. Echo, modulation, the LF settings and the air absorption
// are left out: the PC data leaves echo and modulation at zero depth and the
// LF settings neutral.
#include "engine/audio/soundengine/_sdl/reverbsdl.h"
#include <SDL3/SDL.h>
#include <math.h>

namespace {

enum {
    REVERB_RATE = 48000,
    FDN_LINES = 8,
    // Delay buffers are powers of two so a position wraps with a mask.
    FDN_LINE_BUFFER = 4096,
    PREDELAY_BUFFER = 32768,
    DIFFUSER_COUNT = 4,
    DIFFUSER_BUFFER = 512,
    EARLY_TAPS = 8,
    // Parameters glide once per block of this many frames.
    PARAMETER_BLOCK = 32
};

// Mutually prime, geometrically spaced line lengths between 21 and 68 ms:
// avoids the uniform-spacing comb pitch while staying dense for short decays.
const uint32 s_aLineLengths[FDN_LINES] = { 997, 1181, 1399, 1657, 1973, 2333, 2767, 3271 };
// Schroeder's input diffuser lengths, scaled to 48 kHz.
const uint32 s_aDiffuserLengths[DIFFUSER_COUNT] = { 156, 117, 413, 302 };
// Early reflection times in seconds for a 7.5 m room (the size the PC data
// uses most); EnvironmentSize scales them. Non-uniform spacing avoids periodic
// flutter in large rooms (e.g. M11's 28 m garage), and alternating signs
// prevent coherent low-frequency comb buildup across the eight taps.
const float s_afEarlyTapTimes[EARLY_TAPS] = { 0.0f, 0.0021f, 0.0047f, 0.0079f, 0.0113f, 0.0151f, 0.0197f, 0.0249f };
const float s_afEarlyTapGains[EARLY_TAPS] = { 1.0f, 0.85f, 0.75f, 0.66f, 0.57f, 0.49f, 0.42f, 0.36f };
const float s_afEarlyTapSigns[EARLY_TAPS] = { 1.0f, -1.0f, -1.0f, 1.0f, 1.0f, -1.0f, -1.0f, 1.0f };
const float EARLY_REFERENCE_SIZE = 7.5f;
// Each tap leans to one side, alternately, so the reflections spread.
const float EARLY_FAR_SIDE = 0.45f;
const float GLIDE_SECONDS = 0.15f;
// The delay times may move by at most this many samples per sample (a pitch
// shift of the wet signal of up to 20 %): moving a tap faster, or in steps,
// tears the signal it reads.
const float MAX_DELAY_SLEW = 0.2f;
const float MAX_REFLECTIONS_DELAY = 0.3f;
const float MAX_REVERB_DELAY = 0.1f;
// Below this a feedback state is flushed to zero: a decaying tail would
// otherwise reach denormal floats, which are slow on x86.
const float DENORMAL_LIMIT = 1e-20f;
const float IDLE_GAIN = 1e-5f;
// Metres per second, for EAX's automatic room attenuation (ReverbSendGain).
const float SPEED_OF_SOUND = 343.3f;

// The reverb in signal-processing terms; ReverbSetTarget converts the EAX
// settings once, and the processing glides from one set to the next.
struct SReverbParameters {
    float fRoomGain;
    float fInputPole;
    float fReflectionsGain;
    float fReflectionsDelay;
    float fEarlyScale;
    float fLateGain;
    float fLateDelay;
    float fDiffusion;
    float afLineGain[FDN_LINES];
    float afLineInput[FDN_LINES];
    float afLinePole[FDN_LINES];
    // How the send of a source falls off with its distance (ReverbSendGain):
    // the room rolloff factor, and the distance in metres over which the
    // decay loses 60 dB.
    float fRoomRolloff;
    float fDecayDistance;
};

SReverbParameters s_Current;
SReverbParameters s_Target;
bool s_bIdle = true;

float s_afPreDelay[PREDELAY_BUFFER];
uint32 s_lPreDelayWrite;
float s_fInputState;
float s_aafDiffuser[DIFFUSER_COUNT][DIFFUSER_BUFFER];
uint32 s_alDiffuserPos[DIFFUSER_COUNT];
float s_aafLines[FDN_LINES][FDN_LINE_BUFFER];
uint32 s_lLineWrite;
float s_afLineState[FDN_LINES];
float s_afEarlyLeft[EARLY_TAPS];
float s_afEarlyRight[EARLY_TAPS];
bool s_bEarlyGainsReady;

const SRoomEffectSDL s_DefaultIndoorRoom = {
    2,      // environment: room
    7.5f,   // size
    1.0f,   // diffusion
    -1000,  // room
    -454,   // room HF
    0,      // room LF
    0.8f,   // decay time
    0.83f,  // decay HF ratio
    1.0f,   // decay LF ratio
    -300,   // reflections
    0.012f, // reflections delay
    -380,   // reverb
    0.02f,  // reverb delay
    0.25f, 0.0f, 0.25f, 0.0f, // echo and modulation: off
    -5.0f,  // air absorption HF
    5000.0f, 250.0f,
    1.0f,   // room rolloff, as 528 of the PC's 564 room effects have it
    0x3f
};

float Clamp(float fValue, float fMin, float fMax)
{
    if (!(fValue >= fMin))
        return fMin;
    if (fValue > fMax)
        return fMax;
    return fValue;
}

float MillibelsToGain(int32 lMillibels, int32 lMin, int32 lMax)
{
    if (lMillibels <= lMin)
        return lMin <= -10000 ? 0.0f : powf(10.0f, static_cast<float>(lMin) / 2000.0f);
    if (lMillibels > lMax)
        lMillibels = lMax;
    return powf(10.0f, static_cast<float>(lMillibels) / 2000.0f);
}

// The pole of y = (1 - a) x + a y[-1], unity at DC, whose gain at the angular
// frequency with cosine fCos is fGain (at most 1).
float OnePolePole(float fGain, float fCos)
{
    if (fGain >= 0.9999f)
        return 0.0f;
    if (fGain < 0.0001f)
        fGain = 0.0001f;
    const float fSquared = fGain * fGain;
    const float fA = 1.0f - fSquared;
    const float fB = 1.0f - fSquared * fCos;
    const float fDiscriminant = fB * fB - fA * fA;
    const float fPole = (fB - sqrtf(fDiscriminant > 0.0f ? fDiscriminant : 0.0f)) / fA;
    return Clamp(fPole, 0.0f, 0.999f);
}

void ToParameters(const SRoomEffectSDL &Room, SReverbParameters *pOut)
{
    const float fDecay = Clamp(Room.fDecayTime, 0.1f, 20.0f);
    const float fHfRatio = Clamp(Room.fDecayHFRatio, 0.1f, 2.0f);
    const float fHfReference = Clamp(Room.fHFReference > 0.0f ? Room.fHFReference : 5000.0f, 1000.0f, 20000.0f);
    const float fCos = cosf(2.0f * 3.14159265f * fHfReference / REVERB_RATE);
    pOut->fRoomGain = MillibelsToGain(Room.lRoom, -10000, 0);
    pOut->fInputPole = OnePolePole(MillibelsToGain(Room.lRoomHF, -10000, 0), fCos);
    pOut->fReflectionsGain = MillibelsToGain(Room.lReflections, -10000, 1000);
    pOut->fLateGain = MillibelsToGain(Room.lReverb, -10000, 2000);
    pOut->fReflectionsDelay = Clamp(Room.fReflectionsDelay, 0.0f, MAX_REFLECTIONS_DELAY) * REVERB_RATE;
    pOut->fLateDelay = pOut->fReflectionsDelay + Clamp(Room.fReverbDelay, 0.0f, MAX_REVERB_DELAY) * REVERB_RATE;
    pOut->fEarlyScale = Clamp(Room.fEnvironmentSize / EARLY_REFERENCE_SIZE, 0.3f, 3.0f);
    pOut->fDiffusion = 0.15f + 0.55f * Clamp(Room.fEnvironmentDiffusion, 0.0f, 1.0f);
    for (uint32 i = 0; i != FDN_LINES; i++) {
        // 60 dB over the decay time: -3 decades of amplitude.
        const float fSeconds = static_cast<float>(s_aLineLengths[i]) / REVERB_RATE;
        const float fGain = powf(10.0f, -3.0f * fSeconds / fDecay);
        const float fHfGain = powf(10.0f, -3.0f * fSeconds / (fDecay * fHfRatio));
        pOut->afLineGain[i] = fGain;
        // Scale each line's input by sqrt(1 - g^2) / sqrt(FDN_LINES) so the
        // FDN's integrated/steady-state energy stays unity (0 dB) regardless
        // of DecayTime, matching I3DL2/EAX 3 (otherwise long-decay rooms like
        // M11's 2.6 s garage build up ~8 dB of extra late-reverb energy).
        pOut->afLineInput[i] = 0.35355339f * sqrtf(Clamp(1.0f - fGain * fGain, 0.01f, 1.0f));
        pOut->afLinePole[i] = OnePolePole(fHfGain / fGain, fCos);
    }
    pOut->fRoomRolloff = Clamp(Room.fRoomRolloffFactor, 0.0f, 10.0f);
    pOut->fDecayDistance = fDecay * SPEED_OF_SOUND;
}

void Blend(const SReverbParameters &A, const SReverbParameters &B, float fFactor, SReverbParameters *pOut)
{
    const float *pA = &A.fRoomGain;
    const float *pB = &B.fRoomGain;
    float *pResult = &pOut->fRoomGain;
    for (uint32 i = 0; i != sizeof(SReverbParameters) / sizeof(float); i++)
        pResult[i] = pA[i] + (pB[i] - pA[i]) * fFactor;
}

void PrepareEarlyGains()
{
    float fEnergy = 0.0f;
    for (uint32 i = 0; i != EARLY_TAPS; i++)
        fEnergy += s_afEarlyTapGains[i] * s_afEarlyTapGains[i] * (1.0f + EARLY_FAR_SIDE * EARLY_FAR_SIDE);
    // Unit energy for the two channels together, like the late reverb.
    const float fNormal = 1.0f / sqrtf(fEnergy * 0.5f);
    for (uint32 i = 0; i != EARLY_TAPS; i++) {
        const float fGain = s_afEarlyTapSigns[i] * s_afEarlyTapGains[i] * fNormal;
        s_afEarlyLeft[i] = (i & 1) ? fGain * EARLY_FAR_SIDE : fGain;
        s_afEarlyRight[i] = (i & 1) ? fGain : fGain * EARLY_FAR_SIDE;
    }
    s_bEarlyGainsReady = true;
}

void ClearState()
{
    SDL_memset(s_afPreDelay, 0, sizeof(s_afPreDelay));
    SDL_memset(s_aafDiffuser, 0, sizeof(s_aafDiffuser));
    SDL_memset(s_aafLines, 0, sizeof(s_aafLines));
    SDL_memset(s_afLineState, 0, sizeof(s_afLineState));
    s_fInputState = 0.0f;
}

float ReadDelayed(const float *pBuffer, uint32 lMask, uint32 lWrite, float fDelay)
{
    const uint32 lWhole = static_cast<uint32>(fDelay);
    const float fFraction = fDelay - static_cast<float>(lWhole);
    const float fNear = pBuffer[(lWrite - lWhole) & lMask];
    const float fFar = pBuffer[(lWrite - lWhole - 1) & lMask];
    return fNear + (fFar - fNear) * fFraction;
}

float FlushDenormal(float fValue)
{
    return (fValue < DENORMAL_LIMIT && fValue > -DENORMAL_LIMIT) ? 0.0f : fValue;
}

// One lossless 8 x 8 Hadamard mix, scaled to keep the energy.
void Hadamard(float *pValues)
{
    for (uint32 lSpan = 1; lSpan != FDN_LINES; lSpan <<= 1) {
        for (uint32 i = 0; i != FDN_LINES; i += lSpan << 1) {
            for (uint32 j = i; j != i + lSpan; j++) {
                const float fA = pValues[j];
                const float fB = pValues[j + lSpan];
                pValues[j] = fA + fB;
                pValues[j + lSpan] = fA - fB;
            }
        }
    }
    const float fScale = 0.35355339f; // 1 / sqrt(8)
    for (uint32 i = 0; i != FDN_LINES; i++)
        pValues[i] *= fScale;
}

// The levels and delay times ramp from From to P across the block, sample by
// sample; the network's own settings change once per block, by little.
void ProcessBlock(const SReverbParameters &From, const float *pWet, int32 *pMix, uint32 lFrames)
{
    const SReverbParameters &P = s_Current;
    const float fStep = 1.0f / static_cast<float>(lFrames);
    // Each line's input carries afLineInput[i] = sqrt(1 - g^2) / sqrt(8), so
    // the circulating energy integrates to unity; the outputs tap the lines
    // with two different sign patterns for a decorrelated stereo pair.
    static const float s_afLeftSigns[FDN_LINES] = { 1, -1, 1, -1, 1, -1, 1, -1 };
    static const float s_afRightSigns[FDN_LINES] = { 1, 1, -1, -1, 1, 1, -1, -1 };
    static const float s_afInputSigns[FDN_LINES] = { 1, 1, 1, 1, -1, -1, -1, -1 };
    for (uint32 n = 0; n != lFrames; n++) {
        const float fRamp = static_cast<float>(n + 1) * fStep;
        const float fRoomGain = From.fRoomGain + (P.fRoomGain - From.fRoomGain) * fRamp;
        const float fReflectionsGain = From.fReflectionsGain + (P.fReflectionsGain - From.fReflectionsGain) * fRamp;
        const float fLateGain = From.fLateGain + (P.fLateGain - From.fLateGain) * fRamp;
        const float fReflectionsDelay = From.fReflectionsDelay + (P.fReflectionsDelay - From.fReflectionsDelay) * fRamp;
        const float fLateDelay = From.fLateDelay + (P.fLateDelay - From.fLateDelay) * fRamp;
        const float fEarlyScale = From.fEarlyScale + (P.fEarlyScale - From.fEarlyScale) * fRamp;
        const float fInput = 0.5f * (pWet[n * 2] + pWet[n * 2 + 1]);
        s_fInputState = FlushDenormal((1.0f - P.fInputPole) * fInput + P.fInputPole * s_fInputState);
        s_lPreDelayWrite = (s_lPreDelayWrite + 1) & (PREDELAY_BUFFER - 1);
        s_afPreDelay[s_lPreDelayWrite] = s_fInputState;

        float fEarlyLeft = 0.0f;
        float fEarlyRight = 0.0f;
        for (uint32 t = 0; t != EARLY_TAPS; t++) {
            const float fDelay = fReflectionsDelay + s_afEarlyTapTimes[t] * fEarlyScale * REVERB_RATE;
            const float fTap = ReadDelayed(s_afPreDelay, PREDELAY_BUFFER - 1, s_lPreDelayWrite, fDelay);
            fEarlyLeft += fTap * s_afEarlyLeft[t];
            fEarlyRight += fTap * s_afEarlyRight[t];
        }

        float fLate = ReadDelayed(s_afPreDelay, PREDELAY_BUFFER - 1, s_lPreDelayWrite, fLateDelay);
        for (uint32 d = 0; d != DIFFUSER_COUNT; d++) {
            float *pBuffer = s_aafDiffuser[d];
            const uint32 lRead = (s_alDiffuserPos[d] - s_aDiffuserLengths[d]) & (DIFFUSER_BUFFER - 1);
            const float fOut = pBuffer[lRead] - P.fDiffusion * fLate;
            pBuffer[s_alDiffuserPos[d]] = FlushDenormal(fLate + P.fDiffusion * fOut);
            s_alDiffuserPos[d] = (s_alDiffuserPos[d] + 1) & (DIFFUSER_BUFFER - 1);
            fLate = fOut;
        }

        float afLine[FDN_LINES];
        float fLateLeft = 0.0f;
        float fLateRight = 0.0f;
        for (uint32 i = 0; i != FDN_LINES; i++) {
            const float fOut = s_aafLines[i][(s_lLineWrite - s_aLineLengths[i]) & (FDN_LINE_BUFFER - 1)];
            fLateLeft += fOut * s_afLeftSigns[i];
            fLateRight += fOut * s_afRightSigns[i];
            s_afLineState[i] = FlushDenormal((1.0f - P.afLinePole[i]) * fOut + P.afLinePole[i] * s_afLineState[i]);
            afLine[i] = s_afLineState[i] * P.afLineGain[i];
        }
        Hadamard(afLine);
        for (uint32 i = 0; i != FDN_LINES; i++)
            s_aafLines[i][s_lLineWrite] = afLine[i] + fLate * P.afLineInput[i] * s_afInputSigns[i];
        s_lLineWrite = (s_lLineWrite + 1) & (FDN_LINE_BUFFER - 1);

        const float fLeft = fRoomGain * (fReflectionsGain * fEarlyLeft + fLateGain * fLateLeft);
        const float fRight = fRoomGain * (fReflectionsGain * fEarlyRight + fLateGain * fLateRight);
        // The dry mix is clamped once, after this; a non-finite value would
        // turn into full scale there.
        if (fLeft == fLeft && fRight == fRight) {
            pMix[n * 2] += static_cast<int32>(Clamp(fLeft, -65536.0f, 65536.0f));
            pMix[n * 2 + 1] += static_cast<int32>(Clamp(fRight, -65536.0f, 65536.0f));
        }
    }
}

} // namespace

const SRoomEffectSDL &ReverbDefaultIndoorRoom()
{
    return s_DefaultIndoorRoom;
}

void ReverbReset()
{
    // An idle reverb's lines are already clear: going idle clears them, and
    // so does leaving idle.
    if (!s_bIdle)
        ClearState();
    SDL_zero(s_Current);
    SDL_zero(s_Target);
    s_bIdle = true;
}

void ReverbSetTarget(const SRoomEffectSDL *pRoom, const SRoomEffectSDL *pNeighbour, float fMorph)
{
    if (!pRoom && !pNeighbour) {
        s_Target.fRoomGain = 0.0f;
        return;
    }
    // A dry side keeps the other side's character and only loses level, so
    // walking out of a room fades its reverb instead of changing its decay.
    SReverbParameters Room;
    SReverbParameters Neighbour;
    ToParameters(pRoom ? *pRoom : *pNeighbour, &Room);
    ToParameters(pNeighbour ? *pNeighbour : *pRoom, &Neighbour);
    if (!pRoom)
        Room.fRoomGain = 0.0f;
    if (!pNeighbour)
        Neighbour.fRoomGain = 0.0f;
    Blend(Room, Neighbour, Clamp(fMorph, 0.0f, 1.0f), &s_Target);
    if (s_Target.fRoomGain > 0.0f && s_bIdle) {
        // Starting from silence: take the new room's character at once and
        // only fade its level in.
        s_Current = s_Target;
        s_Current.fRoomGain = 0.0f;
        ClearState();
        s_bIdle = false;
    }
}

void ReverbProcess(const float *pWet, int32 *pMix, uint32 lFrames)
{
    if (s_bIdle)
        return;
    if (!s_bEarlyGainsReady)
        PrepareEarlyGains();
    const float fGlide = 1.0f - expf(-static_cast<float>(PARAMETER_BLOCK) / (GLIDE_SECONDS * REVERB_RATE));
    for (uint32 lDone = 0; lDone < lFrames; lDone += PARAMETER_BLOCK) {
        uint32 lBlock = lFrames - lDone;
        if (lBlock > PARAMETER_BLOCK)
            lBlock = PARAMETER_BLOCK;
        const SReverbParameters From = s_Current;
        Blend(s_Current, s_Target, fGlide, &s_Current);
        const float fMaxMove = MAX_DELAY_SLEW * static_cast<float>(lBlock);
        s_Current.fReflectionsDelay = Clamp(s_Current.fReflectionsDelay, From.fReflectionsDelay - fMaxMove,
            From.fReflectionsDelay + fMaxMove);
        s_Current.fLateDelay = Clamp(s_Current.fLateDelay, From.fLateDelay - fMaxMove, From.fLateDelay + fMaxMove);
        // The early taps spread over 24.9 ms times the scale.
        const float fMaxScale = fMaxMove / (s_afEarlyTapTimes[EARLY_TAPS - 1] * REVERB_RATE);
        s_Current.fEarlyScale = Clamp(s_Current.fEarlyScale, From.fEarlyScale - fMaxScale, From.fEarlyScale + fMaxScale);
        ProcessBlock(From, pWet + lDone * 2, pMix + lDone * 2, lBlock);
    }
    if (s_Target.fRoomGain <= 0.0f && s_Current.fRoomGain < IDLE_GAIN) {
        ClearState();
        s_bIdle = true;
    }
}

float ReverbSendGain(float fDistance, float fMinDistance)
{
    if (!(fDistance > fMinDistance) || !(fMinDistance > 0.0f))
        return 1.0f;
    const float fBeyond = fDistance - fMinDistance;
    // DirectSound 3D's inverse distance law with the room rolloff factor in
    // place of the listener's rolloff.
    float fGain = fMinDistance / (fMinDistance + s_Current.fRoomRolloff * fBeyond);
    // EAXBUFFERFLAGS_ROOMAUTO: the reverb has decayed for as long as the sound
    // took to arrive, 60 dB per decay time (OpenAL Soft's EAX model).
    if (s_Current.fDecayDistance > 0.0f)
        fGain *= powf(0.001f, fBeyond / s_Current.fDecayDistance);
    return fGain;
}

bool ReverbIsIdle()
{
    return s_bIdle;
}
