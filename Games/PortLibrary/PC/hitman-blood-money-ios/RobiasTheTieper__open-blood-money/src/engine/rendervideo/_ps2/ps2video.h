#ifndef OPENBLOOD_INCLUDE_ENGINE_RENDERVIDEO__PS2_PS2VIDEO_H
#define OPENBLOOD_INCLUDE_ENGINE_RENDERVIDEO__PS2_PS2VIDEO_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/zstring.h"
#include "engine/rendervideo/basevideo.h"

// The decoder is only referenced through a pointer here; its layout belongs
// to the pssdecoder translation unit.
struct ZPssDecoder;

// The original ZPS2Video derives from ZBaseVideo (0x1d8 bytes) and adds the
// members below, giving an object size of 0x1f0. The slot order follows the
// reference vtable _ZTV9ZPS2Video: the inherited slots keep the ZBaseVideo
// order and Play is the one new virtual, last.
class ZPS2Video : public ZBaseVideo {
public:
    ZPS2Video();
    virtual ~ZPS2Video();
    virtual void SetFileName(const char *szFilename);
    virtual void Init();
    virtual void ShowNextFrame();

    // The PS2 video path does not detect a last frame.
    virtual bool IsLastFrame();
    virtual void Play();

    // Movie start needs no PS2-side preparation, so the request is accepted
    // immediately and playback state is left to the caller.
    bool PlayMovieNew();

    // Entry point used by the generic video interface; the PS2 implementation
    // forwards to PlayMovieNew.
    bool PlayMovie();

    // Decode callback registered with a void* context: p is the ZPS2Video
    // object to decode. The PS2 path forwards to the frame decoder.
    static void DecodeFrame(void *p);

    // Decode one frame using the object's own decoder state.
    void DecodeFrame();

private:
    ZPssDecoder *m_pDecoder;                       // 0x1d8
    TIMETYPE m_tStart;                             // 0x1dc
    TIMETYPE m_tCurrentTime;                       // 0x1e0

public:
    uint32 *m_pRGB32;                              // 0x1e4
    bool m_bFlipWasDisabled;                       // 0x1e8

private:
    bool m_bFirstFrame;                            // 0x1e9
    unsigned char unknown_1ea[6];                  // 0x1ea tail padding

    friend struct ZPS2VideoLayoutCheck;
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_zps2video_size[(sizeof(ZPS2Video) == 0x1f0) ? 1 : -1];
typedef char check_zps2video_align[(__alignof__(ZPS2Video) == 8) ? 1 : -1];

// The decoder and timing members are private in the recovered class; their
// offset checks run in a befriended probe and emit no data or functions. The
// nonzero fake object address keeps GCC 3.2 from diagnosing the null-member
// offset idiom on a class with a base; the expressions are unevaluated.
#define ZPS2VIDEO_MEMBER_OFFSET(type, member) \
    (static_cast<unsigned int>((char *)&(((type *)0x1000)->member) - (char *)0x1000))
struct ZPS2VideoLayoutCheck {
    typedef char check_zps2video_decoder_offset[(ZPS2VIDEO_MEMBER_OFFSET(ZPS2Video, m_pDecoder) == 0x1d8) ? 1 : -1];
    typedef char check_zps2video_start_offset[(ZPS2VIDEO_MEMBER_OFFSET(ZPS2Video, m_tStart) == 0x1dc) ? 1 : -1];
    typedef char check_zps2video_current_time_offset[(ZPS2VIDEO_MEMBER_OFFSET(ZPS2Video, m_tCurrentTime) == 0x1e0) ? 1 : -1];
    typedef char check_zps2video_rgb32_offset[(ZPS2VIDEO_MEMBER_OFFSET(ZPS2Video, m_pRGB32) == 0x1e4) ? 1 : -1];
    typedef char check_zps2video_flip_offset[(ZPS2VIDEO_MEMBER_OFFSET(ZPS2Video, m_bFlipWasDisabled) == 0x1e8) ? 1 : -1];
    typedef char check_zps2video_first_frame_offset[(ZPS2VIDEO_MEMBER_OFFSET(ZPS2Video, m_bFirstFrame) == 0x1e9) ? 1 : -1];
};
#undef ZPS2VIDEO_MEMBER_OFFSET
#endif

#endif
