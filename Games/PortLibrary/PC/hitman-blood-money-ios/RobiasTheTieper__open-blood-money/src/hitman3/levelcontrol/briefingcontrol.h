#ifndef OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_BRIEFINGCONTROL_H
#define OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_BRIEFINGCONTROL_H

#include "openblood/engine_types.h"

class ISerializerStream;

class ZHM3BriefingControl {
    friend struct ZHM3BriefingControlLayoutCheck;
    friend class ZHM3TrainingInfo;
    friend class ZHM3TrainingPrev;
    friend class ZHM3TrainingNext;
public:
    ZHM3BriefingControl();
    ~ZHM3BriefingControl();
    void Update();
    void CompleteObjective(int32 iObjective, bool bTickoffMark);
    void UnCompleteObjective(int32 iObjective);
    void HideObjective(int32 iObjective);
    void UnHideObjective(int32 iObjective);
    void ChangeObjectiveText(int32 iObjective, const char *pText);
    void ClearChangedObjectiveText(int32 iObjective);
    void ChangeObjectivePath(int32 iObjective, const char *pText);
    void ClearChangedObjectivePath(int32 iObjective);
    bool ObjectiveExists(int32 iObjective, bool bIncludeHidden);
    bool ObjectiveExists(int32 iObjective, int32 iLevelNum, bool bIncludeHidden);
    bool HintExists(int32 iHint);
    bool IsObjectiveCompleted(int32 iObjective);
    char *GetChangedObjectiveText(int32 iObjective);
    char *GetChangedObjectivePath(int32 iObjective);
    void HideObjectivesIfAny();
    virtual void LoadSave(ISerializerStream &stream, bool isSaving);
    int8 GetNumberOfTargetObjectives();
    int8 GetNumberOfTargetObjectives(int32 iLevelNum);
    void PlaySpeech(bool bForcePlay);
    void StopSpeech();
    const char *GetBriefingSpeechText(char lNum);
    void SetCurrentHint(int8 iHint) { m_iCurrentHint = iHint; }

private:
    static const char *s_asHiddenObjectives[3][7];
    char *m_aszChangedObjectiveTexts[6];   // 0x04
    char *m_aszChangedObjectivePaths[6];   // 0x1c
    uint32 m_aiSoundRefs[12];              // 0x34
    int8 m_iSpeaking;                      // 0x64
    int8 m_iCurrentSpeechIdx;              // 0x65
    int8 m_iCurrentHint;                   // 0x66
    float m_fCurrentLength;                // 0x68
    float m_fStartTime;                    // 0x6c
    bool m_bSpoken;                        // 0x70
    int8 m_lObjectiveHiddenFlags;          // 0x71
    int8 m_lObjectiveCompletedFlags;       // 0x72
};

typedef char check_zhm3briefingcontrol_size[(sizeof(void *) != 4 || (sizeof(ZHM3BriefingControl) == 0x74)) ? 1 : -1];
typedef char check_zhm3briefingcontrol_align[(sizeof(void *) != 4 || (__alignof__(ZHM3BriefingControl) == 4)) ? 1 : -1];

#endif
