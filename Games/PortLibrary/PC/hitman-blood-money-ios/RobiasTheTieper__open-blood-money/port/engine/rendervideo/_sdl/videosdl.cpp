// SDL movie player for the PlayStation 2 .pss streams.
//
// The disc stores each cutscene as an MPEG-2 program stream with the video in
// stream 0xE0 and Sony's PCM audio in private stream 0xBD. FFmpeg demuxes and
// decodes the video; the audio packets are plain 48 kHz stereo S16 after a
// four-byte frame header and a one-time "SShd"/"SSbd" chunk header, so they are
// decoded here and played through an SDL audio stream.
//
// With a PC install in the launcher's settings, a movie of the same name in
// its Movies folder (Bink, 800 x 600) plays instead, picture and sound both
// through FFmpeg; the PSS stays the fallback.
#include "engine/rendervideo/_ps2/ps2video.h"
#include "engine/system/_sdl/pczip.h"
#include "engine/system/_sdl/portbytes.h"
#include "engine/system/_sdl/portstring.h"
#include "engine/audio/soundengine/_sdl/soundsdl.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/userfiles.h"
#include "engine/mods/_sdl/modlua.h"
#include "engine/system/_sdl/sysinterfacesdl.h"
#include "engine/system/sysinterface.h"
#include "engine/system/sysfile.h"
#include "engine/drawing/old/_sdl/gpusdl.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>

#if defined(OPENBLOOD_HAVE_FFMPEG)
extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/imgutils.h>
#include <libswscale/swscale.h>
}
#endif

extern ZSysInterface *g_pSysInterface;
extern ZSysFile *g_pSysFile;

enum {
    MOVIE_READ_BLOCK = 32768,
    MOVIE_AUDIO_CHUNK = 65536,
    MOVIE_DEFAULT_RATE = 48000,
    MOVIE_DEFAULT_CHANNELS = 2,
    MOVIE_PATH_MAX = 1024,
    MOVIE_NAME_MAX = 256,
    // The PC install names its movies in 8.3 form: "M00_Star.bik".
    PC_MOVIE_NAME_LENGTH = 8
};

const double MOVIE_DEFAULT_FRAME_TIME = 1.0 / 25.0;

// The PS2 decoder object is only referenced through a pointer in ZPS2Video,
// so the port can own its own state there. The name keeps the recovered field
// unchanged while the port implementation lives in this unit.
struct ZPssDecoder {
    uint8 *pFileData;
    long lFileSize;
    long lReadOffset;

    int32 lAudioRate;
    int32 lAudioChannels;
    uint32 lAudioInterleave;
    uint8 *pAudioData;
    uint32 lAudioSize;
    SDL_AudioStream *pAudioStream;

    uint64 lStartTicks;
    bool bStarted;
    bool bHoldsGameAudio;
    bool bEndOfStream;
    bool bDrained;
    bool bHasFrame;

    double dFrameDuration;
    double dNextFrameTime;
    double dEndTime;

#if defined(OPENBLOOD_HAVE_FFMPEG)
    AVFormatContext *pFormat;
    AVCodecContext *pCodec;
    AVIOContext *pIo;
    int32 iVideoStream;
    AVPacket *pPacket;
    AVFrame *pFrame;
    SwsContext *pSws;
    uint8 *pRGBA;
    int32 lWidth;
    int32 lHeight;
    int32 lSwsWidth;
    int32 lSwsHeight;
    AVPixelFormat eSwsFormat;

    // PC (Bink) movies: a second demuxer on the same file reads only the
    // audio stream, so the sound can be decoded ahead of the picture.
    bool bPcMovie;
    AVFormatContext *pAudioFormat;
    AVCodecContext *pAudioCodec;
    int32 iAudioStream;
    AVPacket *pAudioPacket;
    AVFrame *pAudioFrame;
    float *pAudioSamples;
    uint32 lAudioSamplesSize;
    bool bAudioDrained;
    bool bAudioEnd;
#endif
};

namespace {

#if defined(OPENBLOOD_HAVE_FFMPEG)
int MovieRead(void *pOpaque, uint8_t *pBuffer, int iSize)
{
    ZPssDecoder *pMovie = static_cast<ZPssDecoder *>(pOpaque);
    if (pMovie->lReadOffset >= pMovie->lFileSize)
        return AVERROR_EOF;
    long lLeft = pMovie->lFileSize - pMovie->lReadOffset;
    if (iSize > lLeft)
        iSize = static_cast<int>(lLeft);
    memcpy(pBuffer, pMovie->pFileData + pMovie->lReadOffset, iSize);
    pMovie->lReadOffset += iSize;
    return iSize;
}

bool ParsePssAudio(ZPssDecoder *pMovie)
{
    const uint8 *pData = pMovie->pFileData;
    const long lSize = pMovie->lFileSize;
    long lPos = 0;
    pMovie->lAudioRate = MOVIE_DEFAULT_RATE;
    pMovie->lAudioChannels = MOVIE_DEFAULT_CHANNELS;
    pMovie->pAudioData = 0;
    pMovie->lAudioSize = 0;
    uint32 lCapacity = 0;

    for (;;) {
        long lStart = -1;
        for (long i = lPos; i + 3 < lSize; i++) {
            if (pData[i] == 0 && pData[i + 1] == 0 && pData[i + 2] == 1) {
                lStart = i;
                break;
            }
        }
        if (lStart < 0)
            break;
        const uint8 lStream = pData[lStart + 3];
        if (lStream == 0xB9)
            break;
        if (lStream == 0xBA) {
            // MPEG-2 pack header. The MPEG-1 form is shorter, but every PSS
            // in this game is MPEG-2.
            lPos = lStart + 14;
            continue;
        }
        if (lStart + 6 > lSize)
            break;
        const uint32 lPacket = (static_cast<uint32>(pData[lStart + 4]) << 8) | pData[lStart + 5];
        const long lPayload = lStart + 6;
        if (lPayload + lPacket > lSize)
            break;
        if (lStream == 0xBD && lPacket > 4) {
            const uint8 *pEs = pData + lPayload;
            long lEsSize = lPacket;
            uint32 lHeader = 0;
            if ((pEs[0] & 0xC0) == 0x80) {
                lHeader = 3u + pEs[2];
                if (lHeader > static_cast<uint32>(lEsSize)) {
                    lPos = lPayload + lPacket;
                    continue;
                }
                pEs += lHeader;
                lEsSize -= lHeader;
            }
            // Sony's audio frame header (0xFFA00000) precedes the samples.
            if (lEsSize >= 4 && pEs[0] == 0xFF && pEs[1] == 0xA0) {
                pEs += 4;
                lEsSize -= 4;
            }
            while (lEsSize >= 8 && (memcmp(pEs, "SShd", 4) == 0 || memcmp(pEs, "SSbd", 4) == 0)) {
                const uint32 lChunk = PortReadU32LE(pEs + 4);
                if (memcmp(pEs, "SShd", 4) == 0 && lChunk >= 16) {
                    pMovie->lAudioRate = static_cast<int32>(PortReadU32LE(pEs + 12));
                    pMovie->lAudioChannels = static_cast<int32>(PortReadU32LE(pEs + 16));
                    pMovie->lAudioInterleave = PortReadU32LE(pEs + 20);
                    if (pMovie->lAudioRate <= 0 || pMovie->lAudioRate > 192000)
                        pMovie->lAudioRate = MOVIE_DEFAULT_RATE;
                    if (pMovie->lAudioChannels <= 0 || pMovie->lAudioChannels > 8)
                        pMovie->lAudioChannels = MOVIE_DEFAULT_CHANNELS;
                }
                // "SShd" is a normal chunk: its size counts the fields that
                // follow. "SSbd" announces the sample stream and carries the
                // length of that entire stream, so only its 8-byte header
                // belongs here; treating the value as a chunk length would
                // leave the header in the PCM and shift every interleave
                // block by 8 bytes, which scrambles the stereo image.
                long lSkip = 8;
                if (memcmp(pEs, "SShd", 4) == 0)
                    lSkip += static_cast<long>(lChunk);
                if (lSkip > lEsSize)
                    break;
                pEs += lSkip;
                lEsSize -= lSkip;
            }
            if (lEsSize > 0) {
                if (pMovie->lAudioSize + static_cast<uint32>(lEsSize) > lCapacity) {
                    lCapacity = (pMovie->lAudioSize + static_cast<uint32>(lEsSize)) * 2;
                    uint8 *pGrown = static_cast<uint8 *>(SDL_realloc(pMovie->pAudioData, lCapacity));
                    if (!pGrown) {
                        // The movie plays silent: a failed realloc used to drop the
                        // buffer and keep its size, and Init queued from null.
                        SDL_free(pMovie->pAudioData);
                        pMovie->pAudioData = 0;
                        pMovie->lAudioSize = 0;
                        return false;
                    }
                    pMovie->pAudioData = pGrown;
                }
                memcpy(pMovie->pAudioData + pMovie->lAudioSize, pEs, lEsSize);
                pMovie->lAudioSize += static_cast<uint32>(lEsSize);
            }
        }
        lPos = lPayload + lPacket;
    }

    // The private stream stores the channels in blocks of lAudioInterleave
    // bytes (0x200 in these movies): L block, R block, L block, ...  Reorder
    // them into sample interleaving before SDL sees them.
    if (pMovie->lAudioChannels > 1 && pMovie->pAudioData) {
        const uint32 lChannels = pMovie->lAudioChannels;
        // 0x200 is the interleave used by every Blood Money stream; guard the
        // value so a malformed header falls back to it instead of scrambling.
        uint32 lBlock = pMovie->lAudioInterleave;
        if (lBlock < 2 || (lBlock & 1) || lBlock > 0x10000)
            lBlock = 0x200;
        const uint32 lBlockFrames = lBlock / 2;
        const uint32 lFrames = pMovie->lAudioSize / (2 * lChannels);
        uint8 *pInterleaved = static_cast<uint8 *>(SDL_malloc(static_cast<size_t>(lFrames) * lChannels * 2));
        if (pInterleaved) {
            for (uint32 f = 0; f != lFrames; f++) {
                const uint32 lChunk = f / lBlockFrames;
                const uint32 lWithin = f % lBlockFrames;
                for (uint32 c = 0; c != lChannels; c++) {
                    const size_t lSource = (static_cast<size_t>(lChunk) * lChannels + c) * lBlock + lWithin * 2;
                    uint8 *pDest = pInterleaved + (static_cast<size_t>(f) * lChannels + c) * 2;
                    if (lSource + 1 < pMovie->lAudioSize) {
                        pDest[0] = pMovie->pAudioData[lSource];
                        pDest[1] = pMovie->pAudioData[lSource + 1];
                    } else {
                        pDest[0] = pDest[1] = 0;
                    }
                }
            }
            SDL_free(pMovie->pAudioData);
            pMovie->pAudioData = pInterleaved;
            // The interleaved copy holds whole frames only; the size must say so,
            // or OPENBLOOD_MOVIE_DUMP wrote up to three bytes past it.
            pMovie->lAudioSize = lFrames * lChannels * 2;
        }
    }
    return pMovie->lAudioSize != 0;
}

bool OpenVideoDecoder(ZPssDecoder *pMovie);

bool OpenMovieStream(ZPssDecoder *pMovie)
{
    pMovie->pFormat = avformat_alloc_context();
    if (!pMovie->pFormat)
        return false;
    uint8 *pIoBuffer = static_cast<uint8 *>(av_malloc(MOVIE_READ_BLOCK));
    if (!pIoBuffer)
        return false;
    pMovie->pIo = avio_alloc_context(pIoBuffer, MOVIE_READ_BLOCK, 0, pMovie, MovieRead, 0, 0);
    if (!pMovie->pIo) {
        // Only an AVIOContext owns its buffer; CloseMovieStreams frees it there.
        av_free(pIoBuffer);
        return false;
    }
    pMovie->pFormat->pb = pMovie->pIo;
    if (avformat_open_input(&pMovie->pFormat, 0, 0, 0) < 0)
        return false;
    return OpenVideoDecoder(pMovie);
}

// Everything after the demuxer is open: the PSS (memory) and Bink (file)
// paths share it.
bool OpenVideoDecoder(ZPssDecoder *pMovie)
{
    if (avformat_find_stream_info(pMovie->pFormat, 0) < 0)
        return false;
    pMovie->iVideoStream = av_find_best_stream(pMovie->pFormat, AVMEDIA_TYPE_VIDEO, -1, -1, 0, 0);
    if (pMovie->iVideoStream < 0)
        return false;
    AVStream *pStream = pMovie->pFormat->streams[pMovie->iVideoStream];
    const AVCodec *pDecoder = avcodec_find_decoder(pStream->codecpar->codec_id);
    if (!pDecoder)
        return false;
    pMovie->pCodec = avcodec_alloc_context3(pDecoder);
    if (!pMovie->pCodec)
        return false;
    if (avcodec_parameters_to_context(pMovie->pCodec, pStream->codecpar) < 0)
        return false;
    if (avcodec_open2(pMovie->pCodec, pDecoder, 0) < 0)
        return false;
    pMovie->pPacket = av_packet_alloc();
    pMovie->pFrame = av_frame_alloc();
    if (!pMovie->pPacket || !pMovie->pFrame)
        return false;
    if (pStream->avg_frame_rate.num > 0 && pStream->avg_frame_rate.den > 0)
        pMovie->dFrameDuration = 1.0 / av_q2d(pStream->avg_frame_rate);
    else
        pMovie->dFrameDuration = MOVIE_DEFAULT_FRAME_TIME;
    return true;
}

bool DecodeNextFrame(ZPssDecoder *pMovie)
{
    if (!pMovie->pCodec)
        return false;
    for (;;) {
        int iResult = avcodec_receive_frame(pMovie->pCodec, pMovie->pFrame);
        if (iResult == 0) {
            pMovie->lWidth = pMovie->pFrame->width;
            pMovie->lHeight = pMovie->pFrame->height;
            // The scaler reads the frame's planes in the frame's own format; the
            // codec context's can differ from it, and a scaler made for another
            // layout reads past the planes it is given.
            const AVPixelFormat eFormat = static_cast<AVPixelFormat>(pMovie->pFrame->format);
            if (!pMovie->pSws || pMovie->lSwsWidth != pMovie->lWidth || pMovie->lSwsHeight != pMovie->lHeight ||
                pMovie->eSwsFormat != eFormat) {
                if (pMovie->pSws)
                    sws_freeContext(pMovie->pSws);
                pMovie->pSws = sws_getContext(pMovie->lWidth, pMovie->lHeight, eFormat,
                    pMovie->lWidth, pMovie->lHeight, AV_PIX_FMT_RGBA,
                    SWS_BILINEAR, 0, 0, 0);
                pMovie->lSwsWidth = pMovie->lWidth;
                pMovie->lSwsHeight = pMovie->lHeight;
                pMovie->eSwsFormat = eFormat;
                // The RGBA frame is sized with the scaler: a stream that
                // changes size mid-way would otherwise overrun it.
                av_free(pMovie->pRGBA);
                pMovie->pRGBA = static_cast<uint8 *>(av_malloc(static_cast<size_t>(pMovie->lWidth) * pMovie->lHeight * 4));
            }
            if (!pMovie->pSws || !pMovie->pRGBA)
                return false;
            uint8 *apDest[4] = { pMovie->pRGBA, 0, 0, 0 };
            int aiStride[4] = { pMovie->lWidth * 4, 0, 0, 0 };
            sws_scale(pMovie->pSws, pMovie->pFrame->data, pMovie->pFrame->linesize, 0, pMovie->lHeight,
                apDest, aiStride);

            AVStream *pStream = pMovie->pFormat->streams[pMovie->iVideoStream];
            int64_t lPts = pMovie->pFrame->best_effort_timestamp;
            if (lPts == AV_NOPTS_VALUE)
                lPts = pMovie->pFrame->pts;
            double dPts = pMovie->dNextFrameTime;
            if (lPts != AV_NOPTS_VALUE)
                dPts = static_cast<double>(lPts) * av_q2d(pStream->time_base);
            pMovie->dNextFrameTime = dPts + pMovie->dFrameDuration;
            pMovie->bHasFrame = true;
            return true;
        }
        if (iResult != AVERROR(EAGAIN) || pMovie->bDrained)
            return false;
        int iRead = av_read_frame(pMovie->pFormat, pMovie->pPacket);
        if (iRead < 0) {
            avcodec_send_packet(pMovie->pCodec, 0);
            pMovie->bDrained = true;
            continue;
        }
        if (pMovie->pPacket->stream_index == pMovie->iVideoStream)
            avcodec_send_packet(pMovie->pCodec, pMovie->pPacket);
        av_packet_unref(pMovie->pPacket);
    }
}

// Frees what the FFmpeg paths opened, leaving the file data. Init calls it
// when a PC movie fails half-way, before it tries the PSS.
void CloseMovieStreams(ZPssDecoder *pMovie)
{
    if (pMovie->pAudioStream) {
        SDL_DestroyAudioStream(pMovie->pAudioStream);
        pMovie->pAudioStream = 0;
    }
    if (pMovie->pSws) {
        sws_freeContext(pMovie->pSws);
        pMovie->pSws = 0;
    }
    av_freep(&pMovie->pRGBA);
    av_packet_free(&pMovie->pPacket);
    av_frame_free(&pMovie->pFrame);
    if (pMovie->pCodec)
        avcodec_free_context(&pMovie->pCodec);
    if (pMovie->pFormat)
        avformat_close_input(&pMovie->pFormat);
    if (pMovie->pIo) {
        av_freep(&pMovie->pIo->buffer);
        avio_context_free(&pMovie->pIo);
    }
    av_packet_free(&pMovie->pAudioPacket);
    av_frame_free(&pMovie->pAudioFrame);
    if (pMovie->pAudioCodec)
        avcodec_free_context(&pMovie->pAudioCodec);
    if (pMovie->pAudioFormat)
        avformat_close_input(&pMovie->pAudioFormat);
    SDL_free(pMovie->pAudioSamples);
    pMovie->pAudioSamples = 0;
    pMovie->lAudioSamplesSize = 0;
}

// The PS2 path is ".../Movies/PAL/M00_Star.pss" (SetFileName); the PC file
// for it is "<install>/Movies/M00_Star.bik". The PC keeps the first and second
// missions' movies in Movies/M00_M02P, and names every file in 8.3 form, so a
// longer name is also tried cut to eight characters. Both folders were listed
// on the Steam release: Movies holds Intro_bi, gfxlogo, M00_Star, M00_albi,
// M01_Esta, M01_esca, M03 to M13's Star/Inte/Esca/Esta/Hitm, Outro and Trailer;
// M00_M02P holds M00_intr, M01_Inte, M01_Star and M02_Esca/Inte/Star.
// Matching ignores case, as the PS2's ISO names and the PC's differ in it.
bool FindPcMovieIn(const char *pszFolder, const char *pszName, char *pszPath)
{
    char szPattern[MOVIE_NAME_MAX];
    SDL_snprintf(szPattern, sizeof(szPattern), "%s.bik", pszName);
    return PcInstallFind(pszFolder, szPattern, pszPath, MOVIE_PATH_MAX);
}

bool FindPcMovie(const char *pszPssPath, char *pszPath, bool replacement)
{
    const char *pszInstall = SettingsPcInstall();
    if (!replacement && !pszInstall[0])
        return false;
    // The movie's own name: after "Movies/<PAL|NTSC>/", up to ".pss".
    const char *pszName = PortBaseName(pszPssPath);
    char szName[MOVIE_NAME_MAX];
    SDL_strlcpy(szName, pszName, sizeof(szName));
    char *pszDot = SDL_strrchr(szName, '.');
    if (pszDot)
        *pszDot = 0;
    if (!szName[0])
        return false;
    // SDL_GlobDirectory treats these as wildcards; no movie name has them.
    if (SDL_strpbrk(szName, "*?"))
        return false;
    char szShort[MOVIE_NAME_MAX];
    SDL_strlcpy(szShort, szName, PC_MOVIE_NAME_LENGTH + 1);
    if (replacement) {
        char folder[USER_FILE_MAX_PATH];
        UserFilePath("Movies/4K", folder);
        const char *names[] = { szName, szShort };
        const char *extensions[] = { "bik", "mpg" };
        for (const char *name : names) {
            for (const char *extension : extensions) {
                char pattern[MOVIE_NAME_MAX];
                SDL_snprintf(pattern, sizeof(pattern), "%s.%s", name, extension);
                if (PcInstallFind(folder, pattern, pszPath, MOVIE_PATH_MAX))
                    return true;
            }
        }
        return false;
    }
    static const char *const s_aszFolders[] = { "Movies", "Movies/M00_M02P" };
    for (uint32 i = 0; i != SDL_arraysize(s_aszFolders); i++) {
        char szFolder[MOVIE_PATH_MAX];
        SDL_snprintf(szFolder, sizeof(szFolder), "%s/%s", pszInstall, s_aszFolders[i]);
        if (FindPcMovieIn(szFolder, szName, pszPath))
            return true;
        if (SDL_strcmp(szShort, szName) != 0 && FindPcMovieIn(szFolder, szShort, pszPath))
            return true;
    }
    SDL_Log("movie %s: no PC movie for \"%s\" under %s", pszPssPath, szName, pszInstall);
    return false;
}

bool OpenPcMovie(ZPssDecoder *pMovie, const char *pszPath)
{
    if (avformat_open_input(&pMovie->pFormat, pszPath, 0, 0) < 0)
        return false;
    return OpenVideoDecoder(pMovie);
}

// The audio decoder reads its own demuxer on the same file. A Bink file
// without sound plays silent.
bool OpenPcMovieAudio(ZPssDecoder *pMovie, const char *pszPath)
{
    if (avformat_open_input(&pMovie->pAudioFormat, pszPath, 0, 0) < 0)
        return false;
    if (avformat_find_stream_info(pMovie->pAudioFormat, 0) < 0)
        return false;
    pMovie->iAudioStream = av_find_best_stream(pMovie->pAudioFormat, AVMEDIA_TYPE_AUDIO, -1, -1, 0, 0);
    if (pMovie->iAudioStream < 0)
        return false;
    AVStream *pStream = pMovie->pAudioFormat->streams[pMovie->iAudioStream];
    const AVCodec *pDecoder = avcodec_find_decoder(pStream->codecpar->codec_id);
    if (!pDecoder)
        return false;
    pMovie->pAudioCodec = avcodec_alloc_context3(pDecoder);
    if (!pMovie->pAudioCodec)
        return false;
    if (avcodec_parameters_to_context(pMovie->pAudioCodec, pStream->codecpar) < 0)
        return false;
    if (avcodec_open2(pMovie->pAudioCodec, pDecoder, 0) < 0)
        return false;
    pMovie->pAudioPacket = av_packet_alloc();
    pMovie->pAudioFrame = av_frame_alloc();
    if (!pMovie->pAudioPacket || !pMovie->pAudioFrame)
        return false;
    pMovie->lAudioRate = pMovie->pAudioCodec->sample_rate;
    pMovie->lAudioChannels = pMovie->pAudioCodec->ch_layout.nb_channels;
    return pMovie->lAudioRate > 0 && pMovie->lAudioChannels > 0;
}

// Interleaves one decoded frame as 32-bit float, which the SDL stream was
// opened with; the Bink decoders produce planar float.
void PutPcAudioFrame(ZPssDecoder *pMovie)
{
    const AVFrame *pFrame = pMovie->pAudioFrame;
    const int32 lChannels = pMovie->lAudioChannels;
    const int32 lSamples = pFrame->nb_samples;
    if (lSamples <= 0 || pFrame->ch_layout.nb_channels != lChannels)
        return;
    const uint32 lSize = static_cast<uint32>(lSamples) * lChannels * sizeof(float);
    if (lSize > pMovie->lAudioSamplesSize) {
        SDL_free(pMovie->pAudioSamples);
        pMovie->pAudioSamples = static_cast<float *>(SDL_malloc(lSize));
        pMovie->lAudioSamplesSize = pMovie->pAudioSamples ? lSize : 0;
    }
    float *pOut = pMovie->pAudioSamples;
    if (!pOut)
        return;
    const AVSampleFormat Format = static_cast<AVSampleFormat>(pFrame->format);
    for (int32 s = 0; s != lSamples; s++) {
        for (int32 c = 0; c != lChannels; c++) {
            float fValue;
            switch (Format) {
            case AV_SAMPLE_FMT_FLTP:
                fValue = reinterpret_cast<const float *>(pFrame->extended_data[c])[s];
                break;
            case AV_SAMPLE_FMT_FLT:
                fValue = reinterpret_cast<const float *>(pFrame->extended_data[0])[s * lChannels + c];
                break;
            case AV_SAMPLE_FMT_S16P:
                fValue = reinterpret_cast<const int16_t *>(pFrame->extended_data[c])[s] / 32768.0f;
                break;
            case AV_SAMPLE_FMT_S16:
                fValue = reinterpret_cast<const int16_t *>(pFrame->extended_data[0])[s * lChannels + c] / 32768.0f;
                break;
            default:
                return;
            }
            *pOut++ = fValue;
        }
    }
    SDL_PutAudioStreamData(pMovie->pAudioStream, pMovie->pAudioSamples, static_cast<int>(lSize));
}

// A Bink movie's sound is decoded as the picture plays; this much stays
// queued ahead of the device, in seconds.
const double MOVIE_AUDIO_LEAD = 1.0;

// Keeps MOVIE_AUDIO_LEAD seconds of sound queued. Called when the movie opens
// (the device is still paused) and on every ShowNextFrame.
void FeedPcAudio(ZPssDecoder *pMovie)
{
    if (!pMovie->pAudioStream || !pMovie->pAudioCodec || pMovie->bAudioEnd)
        return;
    const int iLead = static_cast<int>(MOVIE_AUDIO_LEAD * pMovie->lAudioRate * pMovie->lAudioChannels * sizeof(float));
    while (SDL_GetAudioStreamQueued(pMovie->pAudioStream) < iLead) {
        int iResult = avcodec_receive_frame(pMovie->pAudioCodec, pMovie->pAudioFrame);
        if (iResult == 0) {
            PutPcAudioFrame(pMovie);
            continue;
        }
        if (iResult != AVERROR(EAGAIN) || pMovie->bAudioDrained) {
            pMovie->bAudioEnd = true;
            SDL_FlushAudioStream(pMovie->pAudioStream);
            return;
        }
        if (av_read_frame(pMovie->pAudioFormat, pMovie->pAudioPacket) < 0) {
            avcodec_send_packet(pMovie->pAudioCodec, 0);
            pMovie->bAudioDrained = true;
            continue;
        }
        if (pMovie->pAudioPacket->stream_index == pMovie->iAudioStream)
            avcodec_send_packet(pMovie->pAudioCodec, pMovie->pAudioPacket);
        av_packet_unref(pMovie->pAudioPacket);
    }
}
#endif // OPENBLOOD_HAVE_FFMPEG

// The movie volume when a player opens. The original reads Audio_Volume_Movie
// from the startup options (ZSysInterface::GetOption), which the Sound menu's
// slider never changes; the port takes the slider's setting
// (audio.movie_volume, the launcher's Audio tab).
float MovieVolume()
{
    return static_cast<float>(SDL_clamp(Settings().lMoviesVolume, 0, static_cast<int>(AUDIO_VOLUME_MAX))) / 100.0f;
}

#if defined(OPENBLOOD_HAVE_FFMPEG)
// Opens the PC movie for this PSS path, if the settings name an install that
// has one. On failure everything it opened is freed and the PSS is played.
bool InitPcMovie(ZPssDecoder *pMovie, const char *pszPssPath)
{
    char szPath[MOVIE_PATH_MAX];
    bool opened = false;
    // A replacement in Movies/4K first, then the PC version's own.
    for (int attempt = 0; attempt < 2; ++attempt) {
        if (!FindPcMovie(pszPssPath, szPath, attempt == 0))
            continue;
        if (OpenPcMovie(pMovie, szPath)) {
            opened = true;
            break;
        }
        SDL_Log("movie %s: cannot decode, trying the next source", szPath);
        CloseMovieStreams(pMovie);
        memset(pMovie, 0, sizeof(*pMovie));
    }
    if (!opened)
        return false;
    pMovie->bPcMovie = true;
    SDL_Log("movie %s: PC movie %s", pszPssPath, szPath);
    if (!OpenPcMovieAudio(pMovie, szPath)) {
        SDL_Log("movie %s: no decodable sound, playing silent", szPath);
        return true;
    }
    if (!SDL_WasInit(SDL_INIT_AUDIO))
        SDL_InitSubSystem(SDL_INIT_AUDIO);
    SDL_AudioSpec Spec;
    SDL_zero(Spec);
    Spec.format = SDL_AUDIO_F32;
    Spec.channels = pMovie->lAudioChannels;
    Spec.freq = pMovie->lAudioRate;
    pMovie->pAudioStream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &Spec, 0, 0);
    if (!pMovie->pAudioStream) {
        SDL_Log("movie audio: %s", SDL_GetError());
        return true;
    }
    SDL_SetAudioStreamGain(pMovie->pAudioStream, MovieVolume());
    // As with the PSS, the device stays paused until the first ShowNextFrame.
    FeedPcAudio(pMovie);
    SDL_Log("movie audio: %d Hz, %d channels", pMovie->lAudioRate, pMovie->lAudioChannels);
    return true;
}
#endif

} // namespace

ZPS2Video::ZPS2Video()
    : m_pDecoder(0), m_pRGB32(0), m_bFlipWasDisabled(false), m_bFirstFrame(true)
{
}

ZPS2Video::~ZPS2Video()
{
    PortModMovieEnd();
    if (m_bInitialized)
        SDL_Log("movie: player destroyed (eof=%d)", m_bEOF ? 1 : 0);
    GpuMovieStop();
    ZPssDecoder *pMovie = static_cast<ZPssDecoder *>(m_pDecoder);
    if (pMovie) {
        if (pMovie->bHoldsGameAudio)
            SoundMoviePause(false);
#if defined(OPENBLOOD_HAVE_FFMPEG)
        CloseMovieStreams(pMovie);
#else
        if (pMovie->pAudioStream)
            SDL_DestroyAudioStream(pMovie->pAudioStream);
#endif
        SDL_free(pMovie->pAudioData);
        SDL_free(pMovie->pFileData);
        delete pMovie;
        m_pDecoder = 0;
    }
}

static bool IsIntroMovie(const char *pszPath)
{
    const char *pszName = PortBaseName(pszPath);
    return SDL_strncasecmp(pszName, "Intro_bi.", 9) == 0 ||
        SDL_strncasecmp(pszName, "Trailer.", 8) == 0 ||
        SDL_strncasecmp(pszName, "gfxlogo.", 8) == 0;
}

// The cutscene that opens a mission: Mxx_Star.
static bool IsLevelIntroMovie(const char *pszPath)
{
    const char *pszName = PortBaseName(pszPath);
    return (pszName[0] == 'M' || pszName[0] == 'm') && SDL_isdigit(static_cast<unsigned char>(pszName[1])) &&
        SDL_isdigit(static_cast<unsigned char>(pszName[2])) && SDL_strncasecmp(pszName + 3, "_Star.", 6) == 0;
}

void ZPS2Video::SetFileName(const char *szFileName)
{
    // The level passes the project path plus a name such as
    // "host0:Movies/M00_Star". The disc keeps the movies under a PAL or NTSC
    // directory, so build the PAL path here; Init falls back to NTSC when the
    // PAL member is not on this disc.
    char szBuffer[512];
    const char *pFound = 0;
    for (const char *p = szFileName; *p; p++) {
        if ((p[0] == 'M' || p[0] == 'm') && (p[1] == 'o' || p[1] == 'O') && (p[2] == 'v' || p[2] == 'V') &&
            (p[3] == 'i' || p[3] == 'I') && (p[4] == 'e' || p[4] == 'E') && (p[5] == 's' || p[5] == 'S')) {
            pFound = p;
            break;
        }
    }
    if (pFound) {
        size_t lRoot = static_cast<size_t>(pFound - szFileName);
        const char *pName = pFound + 6;
        while (*pName == '/' || *pName == '\\')
            pName++;
        SDL_snprintf(szBuffer, sizeof(szBuffer), "%.*sMovies/PAL/%s.pss", static_cast<int>(lRoot), szFileName, pName);
    } else {
        SDL_snprintf(szBuffer, sizeof(szBuffer), "%s.pss", szFileName);
    }
    SetFileNameRaw(szBuffer);
}

void ZPS2Video::Init()
{
    ZBaseVideo::Init();
    m_bEOF = false;
    m_bFirstFrame = true;

    // Debug switch: skip cutscenes as the old stub did, so a test can reach
    // gameplay without waiting for the movie.
    if (SDL_getenv("OPENBLOOD_NO_MOVIES")) {
        m_bEOF = true;
        return;
    }
    // The launcher's "Skip game intro movies": the title intro and the
    // attract mode trailer end at once. "Skip level intros": the cutscene
    // that opens each mission does; the other cutscenes still play. Mods hear
    // of every movie (movie_start) and may skip it, or the intros.
    const bool bIntro = IsIntroMovie(GetFileName());
    const bool bLauncherSkips = bIntro ? Settings().bSkipIntros : Settings().bSkipLevelIntros && IsLevelIntroMovie(GetFileName());
    if (PortModMovieStart(GetFileName(), bIntro, bLauncherSkips)) {
        m_bEOF = true;
        return;
    }

    ZPssDecoder *pMovie = new ZPssDecoder;
    memset(pMovie, 0, sizeof(*pMovie));
    m_pDecoder = pMovie;

    MYSTR sName = GetFileName();
#if defined(OPENBLOOD_HAVE_FFMPEG)
    if (InitPcMovie(pMovie, sName.AsChar())) {
        m_bInitialized = true;
        m_tStart = 0;
        m_tCurrentTime = 0;
        return;
    }
#endif
    long lSize = g_pSysFile->GetSize(sName, false);
    if (lSize <= 0) {
        // The disc may be the NTSC pressing; retry the other movie directory.
        // NTSC is a letter longer than PAL, so the path is built anew.
        const char *pPal = strstr(sName, "PAL/");
        if (pPal) {
            char szNtsc[MOVIE_PATH_MAX];
            SDL_snprintf(szNtsc, sizeof(szNtsc), "%.*sNTSC%s", static_cast<int>(pPal - sName.AsChar()), sName.AsChar(), pPal + 3);
            sName = szNtsc;
            lSize = g_pSysFile->GetSize(sName, false);
        }
    }
    if (lSize <= 0) {
        SDL_Log("movie %s: not on the disc", sName.AsChar());
        m_bEOF = true;
        return;
    }
    pMovie->pFileData = static_cast<uint8 *>(SDL_malloc(static_cast<size_t>(lSize)));
    if (!pMovie->pFileData) {
        m_bEOF = true;
        return;
    }
    pMovie->lFileSize = lSize;
    if (g_pSysFile->Load(sName, pMovie->pFileData, lSize, 0, false) != lSize) {
        SDL_Log("movie %s: read failed", sName.AsChar());
        m_bEOF = true;
        return;
    }
    SDL_Log("movie %s: %ld bytes", sName.AsChar(), lSize);

    // Open the picture first: a movie that cannot be shown is skipped, and
    // its audio must not start playing over the game.
#if defined(OPENBLOOD_HAVE_FFMPEG)
    if (!OpenMovieStream(pMovie)) {
        SDL_Log("movie %s: no decodable video stream", sName.AsChar());
        m_bEOF = true;
        return;
    }
#else
    SDL_Log("movie %s: built without FFmpeg, video skipped", sName.AsChar());
    m_bEOF = true;
    return;
#endif

#if defined(OPENBLOOD_HAVE_FFMPEG)
    // Only the FFmpeg build gets here; without it the player returned above.
    ParsePssAudio(pMovie);
#endif
    if (pMovie->lAudioSize) {
        if (!SDL_WasInit(SDL_INIT_AUDIO))
            SDL_InitSubSystem(SDL_INIT_AUDIO);
        SDL_AudioSpec Spec;
        SDL_zero(Spec);
        // PSS private-stream samples are little-endian 16-bit PCM.
        Spec.format = SDL_AUDIO_S16LE;
        Spec.channels = pMovie->lAudioChannels;
        Spec.freq = pMovie->lAudioRate;
        pMovie->pAudioStream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &Spec, 0, 0);
        if (pMovie->pAudioStream) {
            SDL_SetAudioStreamGain(pMovie->pAudioStream, MovieVolume());
            // The whole cutscene is in memory, so queue it in one go: a
            // per-game-frame feed starved the device between updates and the
            // dropouts were audible as static.
            uint32 lQueued = 0;
            while (lQueued < pMovie->lAudioSize) {
                uint32 lChunk = pMovie->lAudioSize - lQueued;
                if (lChunk > MOVIE_AUDIO_CHUNK)
                    lChunk = MOVIE_AUDIO_CHUNK;
                lChunk -= lChunk % (pMovie->lAudioChannels * 2);
                if (!lChunk || !SDL_PutAudioStreamData(pMovie->pAudioStream, pMovie->pAudioData + lQueued, lChunk))
                    break;
                lQueued += lChunk;
            }
            const char *pszDump = SDL_getenv("OPENBLOOD_MOVIE_DUMP");
            if (pszDump && SoundWriteWaveFile(pszDump, pMovie->pAudioData, pMovie->lAudioSize, static_cast<uint32>(pMovie->lAudioChannels), static_cast<uint32>(pMovie->lAudioRate)))
                SDL_Log("movie audio: dumped %s", pszDump);
            // The device stays paused until the first ShowNextFrame starts the
            // movie clock, so the sound and the picture start together.
            SDL_Log("movie audio: queued %u of %u bytes", lQueued, pMovie->lAudioSize);
            SDL_Log("movie audio: %d Hz, %d channels, %u bytes", pMovie->lAudioRate, pMovie->lAudioChannels, pMovie->lAudioSize);
        } else {
            SDL_Log("movie audio: %s", SDL_GetError());
        }
    }

    m_bInitialized = true;
    m_tStart = 0;
    m_tCurrentTime = 0;
}

void ZPS2Video::Play()
{
    // A movie that failed to open keeps its decoder until the player is
    // destroyed; opening it again would leak that and read the file again.
    if (!m_bInitialized && !m_pDecoder)
        Init();
    if (m_bInitialized)
        PlayMovie();
}

bool ZPS2Video::PlayMovieNew()
{
    return true;
}

bool ZPS2Video::PlayMovie()
{
    return PlayMovieNew();
}

void ZPS2Video::ShowNextFrame()
{
    ZPssDecoder *pMovie = static_cast<ZPssDecoder *>(m_pDecoder);
    if (!m_bInitialized || !pMovie) {
        m_bEOF = true;
        return;
    }
    if (!pMovie->bStarted) {
        // Start the audio on the same tick as the picture clock. Resuming the
        // device when the player opened let the sound lead by however long
        // the stream setup and the first frame took.
        pMovie->bHoldsGameAudio = true;
        SoundMoviePause(true);
        if (pMovie->pAudioStream)
            SDL_ResumeAudioStreamDevice(pMovie->pAudioStream);
        pMovie->lStartTicks = ClockTicksNS();
        pMovie->bStarted = true;
    }
    const double dElapsed = static_cast<double>(ClockTicksNS() - pMovie->lStartTicks) / 1000000000.0;
    m_tCurrentTime = static_cast<float>(dElapsed);

#if defined(OPENBLOOD_HAVE_FFMPEG)
    if (pMovie->bPcMovie)
        FeedPcAudio(pMovie);
    if (!pMovie->bEndOfStream) {
        // Decode every frame whose presentation time has arrived. The game
        // flips at 60 Hz while the stream is 25 fps, so most calls only repeat
        // the previous texture.
        while (pMovie->dNextFrameTime <= dElapsed + 0.0005) {
            if (!DecodeNextFrame(pMovie)) {
                pMovie->bEndOfStream = true;
                pMovie->dEndTime = pMovie->dNextFrameTime + pMovie->dFrameDuration;
                break;
            }
            GpuMovieFrame(pMovie->pRGBA, pMovie->lWidth, pMovie->lHeight);
            pMovie->bHasFrame = true;
        }
    }
    if (pMovie->bEndOfStream && dElapsed >= pMovie->dEndTime) {
        SDL_Log("movie: end of stream at %.2fs", dElapsed);
        m_bEOF = true;
        if (pMovie->bHoldsGameAudio) {
            pMovie->bHoldsGameAudio = false;
            SoundMoviePause(false);
        }
        if (pMovie->pAudioStream)
            SDL_PauseAudioStreamDevice(pMovie->pAudioStream);
    }
#endif

    if (m_bFirstFrame && pMovie->bHasFrame) {
        m_bFirstFrame = false;
        m_tStart = g_pSysInterface->m_fRealTime;
    }
    UpdateSubtitles(m_tCurrentTime);
}

bool ZPS2Video::IsLastFrame()
{
    return false;
}

void ZPS2Video::DecodeFrame(void *p)
{
    static_cast<ZPS2Video *>(p)->DecodeFrame();
}

void ZPS2Video::DecodeFrame() {}

// The base implementations the platform player supplies: the PS2 build keeps
// them in its own video unit, which the port's SDL unit replaces.
bool ZBaseVideo::EndOfFile() const
{
    return m_bEOF;
}

void ZBaseVideo::SetSize(int, int) {}

