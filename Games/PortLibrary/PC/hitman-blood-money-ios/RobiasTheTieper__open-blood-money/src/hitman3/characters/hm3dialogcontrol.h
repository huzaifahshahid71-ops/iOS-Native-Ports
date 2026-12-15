#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HM3DIALOGCONTROL_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HM3DIALOGCONTROL_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "engine/zstdlib/zrtstring.h"
#include "engine/zstdlib/zmath.h"
#include "common/zstl/vectorS"

class ZLNKWHANDS;
class ISerializerStream;

struct ZHM3DialogControlLayoutCheck;

template <class T1, class T2>
struct pair {
    T1 first;
    T2 second;

    pair() : first(T1()), second(T2()) {}
    pair(T1 a, T2 b) : first(a), second(b) {}
};

class ZHM3DialogControl : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
    friend struct ZHM3DialogControlLayoutCheck;

public:
    struct SAudioLastPlayedPair : pair<uint32, TIMETYPE> {
        SAudioLastPlayedPair() {}
        SAudioLastPlayedPair(uint32 soundId, const TIMETYPE &time) : pair<uint32, TIMETYPE>(soundId, time) {}

        bool operator==(const SAudioLastPlayedPair &other) const {
            return first == other.first;
        }
    };

    enum {
        MAX_LAST_PLAYED_AUDIO = 200
    };

    ZHM3DialogControl();
    virtual ~ZHM3DialogControl();
    virtual void PostSave(ISerializerStream &stream);
    virtual bool PostLoad(ISerializerStream &stream);
    virtual void LoadSave(ISerializerStream &stream, const bool bSaving);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void Init();
    virtual void FrameUpdate();
    virtual int32 Command(ZMSG Msg, void *pData);
    static ZPropertyInfo Info;
    static ZMessageResolver s_msgSoundNotifyStopped;
    static ZMSG s_msgReady;
    void StartDialog(ZLNKWHANDS *pActor1, ZLNKWHANDS *pActor2, const char *szDialogPrefix, const char *szPrefixActor1, const char *szPrefixActor2, int start, bool bTurnA, bool bTurnB, bool bPlayActorAnimA, bool bPlayActorAnimB);
    void StopDialog();
    bool Next();
    void GenerateLocaleName(char *szOut, int iNum, const char *szPostFix);
    bool IsPlaying() { return m_bActive; }
    void TurnActor(ZLNKWHANDS *pWho, ZLNKWHANDS *pWhere);
    void SetDialogSkipable(bool bValue);
    void SetHMPositionBeforeDialog(float *vPosition);
    void ResetLookat(ZLNKWHANDS *pActor);
    void SetLookAt(ZLNKWHANDS *pWho, ZLNKWHANDS *pWhere);
    void NotifyOnEnd(REF rNotify, ZMSG msgNotify) {
        m_rNotifyOnEnd = rNotify;
        m_msgNotifyMessage = msgNotify;
    }
    void SetLastTimeSoundPlayed(uint32 lResourceIdx, TIMETYPE _time);
    TIMETYPE GetLastTimeSoundPlayed(uint32 lResourceIdx) const;

private:
    void DoStopDialog();

    ZLNKWHANDS *m_pActor1;    // 0x30
    ZLNKWHANDS *m_pActor2;    // 0x34
    ZLNKWHANDS *m_pCurrSpeaker;   // 0x38
    ZRTString m_szPostfix1;    // 0x3c
    ZRTString m_szPostfix2;    // 0x40
    ZRTString m_szPrefix;    // 0x44
    int m_iCounter;     // 0x48
    float m_fDialogTimer;    // 0x4c
    SREF m_AudioEffect_InCutsequence;  // 0x50
    union {
        struct {
            bool m_bActive : 1;
            bool m_bOneLiner : 1;
            bool m_bPlayActorAnimA : 1;
            bool m_bPlayActorAnimB : 1;
            bool m_bNext : 1;
            bool m_bSkipable : 1;
            bool m_bSetHMPositionBeforeDialog : 1;
            bool m_bTurnA : 1;
            bool m_bTurnB : 1;
            bool m_bFirstCut : 1;
            bool m_bStop : 1;
        };
        uint16 m_bVars;
    };      // 0x54
    V3 m_vHMPosition;    // 0x58
    ZMSG m_msgDialog;    // 0x64
    REF m_rNotifyOnEnd;    // 0x68
    ZMSG m_msgNotifyMessage;   // 0x6c
    std::vectorS<SAudioLastPlayedPair, MAX_LAST_PLAYED_AUDIO> m_Audio_LastTimeOfSpeech; // 0x70
};

inline void ZHM3DialogControl::SetHMPositionBeforeDialog(float *vPosition) {
    const float x = vPosition[0];
    const float y = vPosition[1];
    const float z = vPosition[2];
    zmath::vset(m_vHMPosition, x, y, z);
    m_bSetHMPositionBeforeDialog = true;
}

typedef char check_zhm3dialogcontrol_size[(sizeof(void *) != 4 || (sizeof(ZHM3DialogControl) == 0x6b4)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZHM3DialogControlLayoutCheck {
    typedef char check_zhm3dialogcontrol_actor1_offset[((unsigned int)&(((ZHM3DialogControl *)0)->m_pActor1) == 0x30) ? 1 : -1];
    typedef char check_zhm3dialogcontrol_postfix1_offset[((unsigned int)&(((ZHM3DialogControl *)0)->m_szPostfix1) == 0x3c) ? 1 : -1];
    typedef char check_zhm3dialogcontrol_counter_offset[((unsigned int)&(((ZHM3DialogControl *)0)->m_iCounter) == 0x48) ? 1 : -1];
    typedef char check_zhm3dialogcontrol_vars_offset[((unsigned int)&(((ZHM3DialogControl *)0)->m_bVars) == 0x54) ? 1 : -1];
    typedef char check_zhm3dialogcontrol_hmposition_offset[((unsigned int)&(((ZHM3DialogControl *)0)->m_vHMPosition) == 0x58) ? 1 : -1];
    typedef char check_zhm3dialogcontrol_msgdialog_offset[((unsigned int)&(((ZHM3DialogControl *)0)->m_msgDialog) == 0x64) ? 1 : -1];
    typedef char check_zhm3dialogcontrol_lasttimeofspeech_offset[((unsigned int)&(((ZHM3DialogControl *)0)->m_Audio_LastTimeOfSpeech) == 0x70) ? 1 : -1];
};
#endif

#endif
