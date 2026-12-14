#ifndef OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM07_H
#define OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELCONTROLM07_H

#include "openblood/engine_types.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/geomsbase/zpropertyinfo.h"

class ZHM3LevelControlM07 : public ZHM3LevelControl {
public:
    virtual ~ZHM3LevelControlM07();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void Init2();
    void CopyData(ZEventBase *pSource);
    void FrameUpdate();
    void End();
    void MusicInit();
    void CharacterKilled(REF rCharacter);
    static ZPropertyInfo Info;
private:
    bool m_bNegotiatorKilled;                         // 0x5d8
    bool m_bCrabBossKilled;                           // 0x5d9
    bool m_bPilotKilled;                              // 0x5da
    bool m_bMessengerKilled;                          // 0x5db
    bool m_bGamblerKilled;                            // 0x5dc
    bool m_bMissionCompleted;                         // 0x5dd
    unsigned char unknown_5de[0x2];
};

typedef char check_zhm3levelcontrolm07_size[(sizeof(void *) != 4 || (sizeof(ZHM3LevelControlM07) == 0x5e0)) ? 1 : -1];

#endif
