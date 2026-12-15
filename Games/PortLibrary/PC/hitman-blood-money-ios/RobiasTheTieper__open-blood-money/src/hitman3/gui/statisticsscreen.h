#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_STATISTICSSCREEN_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_STATISTICSSCREEN_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zwindows/winevent.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "engine/zstdlib/zhash.h"
#include "engine/zstdlib/zstring.h"

namespace RTP { struct ZPropertyInfo; }
struct sStatStruct;
class ZSIMPLEHTML;

class ZStatisticsParser {
public:
    enum EStatTagType {
        UNKNOWN = 0,
        IF = 1,
        ELSE = 2,
        ENDIF = 3,
        LESS = 4,
        MORE = 5,
        EQUAL = 6,
        NOT = 7,
        AND = 8,
        OR = 9,
        LOCALE = 10,
        ENDLOCALE = 11,
        SET = 12,
        COMMENT = 13,
        ENDCOMMENT = 14
    };

    enum EOperator {
        OP_NONE = 0,
        OP_MINUS = 1,
        OP_PLUS = 2,
        OP_MULTIPLY = 3,
        OP_DIVIDE = 4,
        OP_AND = 5,
        OP_OR = 6
    };

    struct SSymbolDef {
        const char *szName;
        uint32 eType;
    };

    ZStatisticsParser(const sStatStruct *pStats, ZStrHash<int> *pUserVars);
    ~ZStatisticsParser();
    const char *ParseArticle(const char *szInput);
    void ParseStatement(const char *&pInPointer);
    void CheckBalance(const char *&pInPointer);
    bool FindNextExpression(const char *&pInPointer);
    bool EvaluateComparison(const char *&pInPointer);
    int32 EvaluateAssignment(const char *&pInPointer);
    uint32 FindSymbol(const SSymbolDef *pSymbols, const char *&pInPointer);
    EStatTagType FindTag(const char *&pInPointer);
    EOperator FindOperator(const char *&pInPointer);
    int32 GetVariableValue(const char *&pInPointer);
    int32 FindValue(const char *&pInPointer);
    int32 Random(int32 iLow, int32 iHigh);
    bool FindElse(const char *&pInPointer, bool bSkipText);
    bool NextStartMarker(const char *&pInPointer, bool bSkipText);
    void NextEndMarker(const char *&pInPointer);
    void SkipBlanks(const char *&pInPointer);
    int32 WordLength(const char *pInPointer);
    void ReadBytes(MYSTR *pDest, const char *pSrc, int32 iLen);
    void InsertVariable(const char *&pInPointer);
    void Expect(uint32 c, const char *&pInPointer);
    void Error(const char *szFormat, const char *szOffendingWord);
    bool Error() const { return m_szError != 0; }

private:
    ZStrHash<int> *m_pUserVars; // 0x00
    int32 m_iOutIndex; // 0x04
    int32 m_iNestLocale; // 0x08
    char *m_pOutBuffer; // 0x0c
    int32 m_iOutMax; // 0x10
    const char *m_pInputMax; // 0x14
    const sStatStruct *m_pStats; // 0x18
    const char *m_szError; // 0x1c
};

typedef char check_zstatisticsparser_size[(sizeof(void *) != 4 || (sizeof(ZStatisticsParser) == 0x20)) ? 1 : -1];

class ZStatisticsTest : public CWinEvent<ZWINGROUP> {
    friend struct cProperties;
public:
    ZStatisticsTest();
    virtual ~ZStatisticsTest();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void End();
    void UpdateInput();
    void Init();
    bool OnWindowClose(REF rNextWindkw, bool bPop);
    virtual void Init2();
    virtual void PostInit();
    virtual void FrameUpdate();
    virtual bool OnCommand(uint32 iCommand);
    virtual bool OnKeyUp(uint32 lKey);
    virtual bool OnKeyDown(uint32 lKey);
    virtual bool OnWindowOpen(REF rPrevWindow, bool bPush);
    virtual void ShowPage(uint32 iPage);
    virtual void GenerateText(ZSIMPLEHTML *pTextObject, const char *szText);
    virtual void GenerateTexts();
    virtual void LoadText(ZSIMPLEHTML *pText);
private:
    void GetMovementInput(float *vInput);
    void LoadStats();
    void Zoom(float fLen);
    void FinishMouseZoom();
    void QueueMouseZoom(float factor);
    void ControlMoveSmooth();
    void SetZoomPan(float *vZoomPan, bool bSilent);
    void ZoomPanClamp(float *vTarget);
    sStatStruct *m_pStats;            // 0x30
    sStatStruct m_sStats;              // 0x34
    V2 m_vLastMousePos;               // 0x140
    V2 m_v2MouseStartPosition;        // 0x148
    bool m_bMouseDown;                // 0x150
    bool m_bMouseMoving;              // 0x151
    unsigned char unknown_152[2];
    V3 m_vZoomPanTarget;              // 0x154
    V3 m_vZoomPanCurrent;             // 0x160
    float m_fZoomPanTime;             // 0x16c
    bool m_bOpen;                     // 0x170
    bool m_bMoving_Zoom;              // 0x171
    bool m_bStopped_Zoom;             // 0x172
    bool m_bMoving_Pan;               // 0x173
    bool m_bStopped_Pan;              // 0x174
    unsigned char unknown_175[3];
    REF m_rZoomGroup;                 // 0x178
    REF m_rOverlayGroup;              // 0x17c
    REF m_rOverlayCamera;             // 0x180
    REF m_rClearGroup;                // 0x184
    REF m_rClearCamera;               // 0x188
    REF m_rSplashWindow;              // 0x18c
};

typedef char check_zstatisticstest_size[(sizeof(void *) != 4 || (sizeof(ZStatisticsTest) == 0x190)) ? 1 : -1];

#endif
