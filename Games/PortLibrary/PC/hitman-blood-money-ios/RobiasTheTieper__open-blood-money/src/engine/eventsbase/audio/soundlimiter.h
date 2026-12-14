#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_AUDIO_SOUNDLIMITER_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_AUDIO_SOUNDLIMITER_H

class ISerializerStream;
struct ZROOM;

#include "engine/geomsbase/cbaseevent.h"
class ZSNDOBJ;
#include "engine/zstdlib/reftab.h"
#include "common/zstl/zstlstring.h"
#include "common/zstl/vectorS"
#include "common/basic/zfunctor.h"

typedef char check_hooks_size[(sizeof(void *) != 4 || (sizeof(Hooks) == 0x24)) ? 1 : -1];

struct ZSoundLimiterFadeLayoutCheck;

#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
class ZSoundLimiterFade : public CBaseEvent<ZSNDOBJ> {
    friend struct cProperties;
    friend struct ZSoundLimiterFadeLayoutCheck;

public:
    ZSoundLimiterFade();
    virtual ~ZSoundLimiterFade();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    bool PostLoad(ISerializerStream &stream);
    bool CheckInside(ZGEOM *pGeom);
    void Init();
    void PostInit();
    void FrameUpdate();
    void WillPlaySound();
    bool StartCurrentSound();
    bool StopCurrentSound();
    bool CanPlayInRoom();
    bool CanPlayInRoom_Quick();
    bool UseHm3Hack() const { return m_bUseHm3Hack; }

private:
    REFTAB *m_rPlayList;           // 0x30 references played by this limiter
    REFTAB *m_rSilenceList;        // 0x34 references silenced by this limiter
    float m_fFadeInTime;           // 0x38 fade-in duration in seconds
    float m_fFadeOutTime;          // 0x3c fade-out duration in seconds
    bool m_bUseHm3Hack;            // 0x40 Hitman 3 compatibility workaround
    unsigned char unknown_041[3];  // 0x41 alignment before float
    float m_fVolume;               // 0x44 limiter volume
    bool m_bResultLast;            // 0x48 result of the last room test
    bool m_bRunning;               // 0x49 limiter is active
    bool m_bRoomBasedOnly;         // 0x4a only constrain sound inside rooms
    bool m_bDisableSoundGraph;     // 0x4b disable sound graph processing
    ZROOM *m_pRoom;                // 0x4c current room, if any
    ZROOM *m_pLastRoom;            // 0x50 last room entered
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_soundlimiterfade_size[(sizeof(ZSoundLimiterFade) == 0x54) ? 1 : -1];
typedef char check_soundlimiterfade_align[(__alignof__(ZSoundLimiterFade) == 4) ? 1 : -1];
typedef char check_soundlimiterfade_functor_size[(sizeof(TFunctor<ZSoundLimiterFade, void *, void>) == 0x18) ? 1 : -1];
#endif
#if defined(OPENBLOOD_TARGET_PS2)
struct ZSoundLimiterFadeLayoutCheck {
    typedef char check_soundlimiterfade_playlist_offset[((unsigned int)&(((ZSoundLimiterFade *)0)->m_rPlayList) == 0x30) ? 1 : -1];
    typedef char check_soundlimiterfade_silencelist_offset[((unsigned int)&(((ZSoundLimiterFade *)0)->m_rSilenceList) == 0x34) ? 1 : -1];
    typedef char check_soundlimiterfade_fadeintime_offset[((unsigned int)&(((ZSoundLimiterFade *)0)->m_fFadeInTime) == 0x38) ? 1 : -1];
    typedef char check_soundlimiterfade_fadeouttime_offset[((unsigned int)&(((ZSoundLimiterFade *)0)->m_fFadeOutTime) == 0x3c) ? 1 : -1];
    typedef char check_soundlimiterfade_usehm3hack_offset[((unsigned int)&(((ZSoundLimiterFade *)0)->m_bUseHm3Hack) == 0x40) ? 1 : -1];
    typedef char check_soundlimiterfade_volume_offset[((unsigned int)&(((ZSoundLimiterFade *)0)->m_fVolume) == 0x44) ? 1 : -1];
    typedef char check_soundlimiterfade_resultlast_offset[((unsigned int)&(((ZSoundLimiterFade *)0)->m_bResultLast) == 0x48) ? 1 : -1];
    typedef char check_soundlimiterfade_running_offset[((unsigned int)&(((ZSoundLimiterFade *)0)->m_bRunning) == 0x49) ? 1 : -1];
    typedef char check_soundlimiterfade_roombasedonly_offset[((unsigned int)&(((ZSoundLimiterFade *)0)->m_bRoomBasedOnly) == 0x4a) ? 1 : -1];
    typedef char check_soundlimiterfade_disablesoundgraph_offset[((unsigned int)&(((ZSoundLimiterFade *)0)->m_bDisableSoundGraph) == 0x4b) ? 1 : -1];
    typedef char check_soundlimiterfade_room_offset[((unsigned int)&(((ZSoundLimiterFade *)0)->m_pRoom) == 0x4c) ? 1 : -1];
    typedef char check_soundlimiterfade_lastroom_offset[((unsigned int)&(((ZSoundLimiterFade *)0)->m_pLastRoom) == 0x50) ? 1 : -1];
};
#endif

class ZSoundLimiter : public CBaseEvent<ZSNDOBJ> {
    friend struct cProperties;
public:
    ZSoundLimiter();
    virtual ~ZSoundLimiter();
    static ZPropertyInfo Info;
    const ZPropertyInfo &GetProperties() const;
    void PostInit();
private:
    REFTAB *m_rPlayList; // 0x30
    REFTAB *m_rSilenceList; // 0x34
    bool m_bDisableSoundGraph; // 0x38
    unsigned char unknown_039[0x3];
};

typedef char check_zsoundlimiter_size[(sizeof(void *) != 4 || (sizeof(ZSoundLimiter) == 0x3c)) ? 1 : -1];

#endif
