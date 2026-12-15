#include "engine/zstdlib/zhash.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/zwindows/winevent.h"
#include "engine/zwindows/interface.h"
#include "hitman3/gui/statisticsscreen.h"
#include "engine/zstdlib/zstring.h"
#include "engine/system/sysinterface.h"
#include "engine/geomsbase/zcamera.h"
#include "engine/system/actions_new.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/zsimplehtml.h"
#include "engine/zwindows/zwindow.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "engine/zstdlib/zmath.h"
#include "openblood/crt.h"
#include "engine/zstdlib/zscriptc_messages.h"
#include "openblood/replaceable.h"

struct SVariableDefinition {
    const char *szDebugName;
    const char *szScriptName;
    const void *pAddress;

    int32 Read(const sStatStruct &stats) const;
};

template <> ZWINDOWS *CWinEvent<ZWINGROUP>::GetSystem() const;
template <> bool CWinEvent<ZWINGROUP>::WndMessage(ZWMEVENT *pMsg);

// 0x0039f128: ZStatisticsParser::ZStatisticsParser (16 bytes)
ZStatisticsParser::ZStatisticsParser(const sStatStruct *pStats, ZStrHash<int> *pUserVars) {
    m_pStats = pStats;
    m_pUserVars = pUserVars;
    m_pOutBuffer = 0;
}

extern const V3 vMinZoomPan;
extern const V3 vMaxZoomPan;

sStatStruct g_sStats;

// The original table stores addresses in g_sStats. Use each field's offset
// to read the same 32-bit counter or enum from the article's own stats.
inline int32 SVariableDefinition::Read(const sStatStruct &stats) const {
    const char *source = reinterpret_cast<const char *>(&stats)
        + (static_cast<const char *>(pAddress) - reinterpret_cast<const char *>(&g_sStats));
    return *reinterpret_cast<const int32 *>(source);
}

typedef char check_stat_enum_size[(sizeof(EHM3ItemType) == sizeof(int32)) ? 1 : -1];

static SVariableDefinition g_aVars[] = {
    { "Stat_CurrentLevel", "CurrentLevel", &g_sStats.lCurrentLevel },
    { "Stat_ShotsFired", "ShotsFired", &g_sStats.lShotsFired },
    { "Stat_ShotsHit", "ShotsHit", &g_sStats.lShotsHit },
    { "Stat_ShotsMissed", "ShotsMissed", &g_sStats.lShotsMissed },
    { "Stat_HeadShots", "HeadShots", &g_sStats.lHeadShots },
    { "Stat_CleanKills", "CleanKills", &g_sStats.lCleanKills },
    { "Stat_TargetCleanKills", "TargetCleanKills", &g_sStats.lTargetCleanKills },
    { "Stat_Alarms", "Alarms", &g_sStats.lAlarms },
    { "Stat_Witnesses", "Witnesses", &g_sStats.lWitnesses },
    { "Stat_EnemiesKilled", "EnemiesKilled", &g_sStats.lEnemiesKilled },
    { "Stat_EnemiesWounded", "EnemiesWounded", &g_sStats.lEnemiesWounded },
    { "Stat_EnemiesPushedToDeath", "EnemiesPushedToDeath", &g_sStats.lEnemiesPushedToDeath },
    { "Stat_PoliceMenKilled", "PoliceMenKilled", &g_sStats.lPoliceMenKilled },
    { "Stat_PoliceMenWounded", "PoliceMenWounded", &g_sStats.lPoliceMenWounded },
    { "Stat_InnocentsKilled", "InnocentsKilled", &g_sStats.lInnocentsKilled },
    { "Stat_InnocentsWounded", "InnocentsWounded", &g_sStats.lInnocentsWounded },
    { "Stat_AccidentKills", "AccidentKills", &g_sStats.lAccidentKills },
    { "Stat_TargetsSniped", "TargetsSniped", &g_sStats.lTargetsSniped },
    { "Stat_PreferredWeapon", "PreferredWeapon", &g_sStats.ePreferredWeapon },
    { "Stat_NoisyShots", "NoisyShots", &g_sStats.lNoisyShots },
    { "Stat_NumSaves", "NumSaves", &g_sStats.lNumSaves },
    { "Stat_BodiesHidden", "BodiesHidden", &g_sStats.lBodiesHidden },
    { "Stat_DisguisesUsed", "DisguisesUsed", &g_sStats.lDisguisesUsed },
    { "Stat_Impersonations", "Impersonations", &g_sStats.lImpersonations },
    { "Stat_AgencyPickups", "AgencyPickups", &g_sStats.lAgencyPickups },
    { "Stat_Time", "Time", &g_sStats.lTime },
    { "Stat_Money", "Money", &g_sStats.lMoney },
    { "Stat_SuitLeftOnLevel", "SuitLeftOnLevel", &g_sStats.lSuitLeftOnLevel },
    { "Stat_Target1KilledWith", "Target1KilledWith", &g_sStats.alTargetKilledWith[0] },
    { "Stat_Target2KilledWith", "Target2KilledWith", &g_sStats.alTargetKilledWith[1] },
    { "Stat_Target3KilledWith", "Target3KilledWith", &g_sStats.alTargetKilledWith[2] },
    { "Stat_Target4KilledWith", "Target4KilledWith", &g_sStats.alTargetKilledWith[3] },
    { "Stat_Target5KilledWith", "Target5KilledWith", &g_sStats.alTargetKilledWith[4] },
    { "Stat_Target6KilledWith", "Target6KilledWith", &g_sStats.alTargetKilledWith[5] },
    { "Stat_MainTargetNumber", "MainTargetNumber", &g_sStats.lMainTargetNumber },
    { "Stat_TargetsPoisoned", "TargetsPoisoned", &g_sStats.lTargetsPoisoned },
    { "Stat_FriskFailed", "FriskFailed", &g_sStats.lFriskFailed },
    { "Stat_GhostFailed", "GhostFailed", &g_sStats.bGhostFailed },
    { "Stat_BodiesFound", "BodiesFound", &g_sStats.lBodiesFound },
    { "Stat_CoverBlown", "CoverBlown", &g_sStats.lCoverBlown },
    { "Stat_Notoriety", "Notoriety", &g_sStats.lNotoriety },
    { "Stat_TotalNotoriety", "TotalNotoriety", &g_sStats.lTotalNotoriety },
    { "Stat_CustomSniperSilenced", "CustomSniperSilenced", &g_sStats.lCustomSniperSilenced },
    { "Stat_CustomHardballerSilenced", "CustomHardballerSilenced", &g_sStats.lCustomHardballerSilenced },
    { "Stat_CustomSGSilenced", "CustomSGSilenced", &g_sStats.lCustomSGSilenced },
    { "Stat_CustomMGSilenced", "CustomMGSilenced", &g_sStats.lCustomMGSilenced },
    { "Stat_CustomSMGSilenced", "CustomSMGSilenced", &g_sStats.lCustomSMGSilenced },
    { "Stat_Noise", "Noise", &g_sStats.eNoise },
    { "Stat_Violence", "Violence", &g_sStats.eViolence },
    { "Stat_SpecialRating", "SpecialRating", &g_sStats.eSpecial },
    { "Stat_CustomWeaponsLeftOnLevel", "CustomWeaponsLeftOnLevel", &g_sStats.lCustomWeaponsLeftOnLevel },
    { 0, 0, 0 }
};

const char *StatisticsTestActions =
    "StatisticsTestActions={StatUp=ana(gc,righty);"
    "StatLeft=ana(gc,rightx);"
    "StatIn=tap(gc,up);"
    "StatOut=tap(gc,down);"
    "StatInA=ana(gc,lefty);"
    "StatContinue=tap(gc,a);"
    "};";
Action::ZHandle a_StatisticsTestActions("StatisticsTestActions");
Action::ZHandle a_Up("StatUp");
Action::ZHandle a_Down("StatDown");
Action::ZHandle a_Left("StatLeft");
Action::ZHandle a_Right("StatRight");
Action::ZHandle a_In("StatIn");
Action::ZHandle a_InA("StatInA");
Action::ZHandle a_Out("StatOut");
Action::ZHandle a_Continue("StatContinue");
ZROUTCLASSINFO ZWINGROUP_StatisticsTest_ClassInfo("ZWINGROUP_StatisticsTest", sizeof(ZStatisticsTest), 0, "StatisticsTest", "ZWINGROUP", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_FrameUpdateWhenPaused, 0);
ZFactoryProducer<ZStatisticsTest> ZStatisticsTest_Producer("ZWINGROUP_StatisticsTest", ZWINGROUP_StatisticsTest_ClassInfo);
ZFactoryProducer<ZStatisticsTest> ZStatisticsTest_Producer2("StatisticsTest", ZWINGROUP_StatisticsTest_ClassInfo);
static Action::ZStaticBinds NewsControlBinding(StatisticsTestActions);

// 0x0039f138: ZStatisticsParser::~ZStatisticsParser (44 bytes)
ZStatisticsParser::~ZStatisticsParser() {
    if (m_pOutBuffer) {
        delete m_pOutBuffer;
    }
}

// 0x0039f164: ZStatisticsParser::ParseArticle (236 bytes)
const char *ZStatisticsParser::ParseArticle(const char *szInput) {
    if (m_pOutBuffer) {
        delete m_pOutBuffer;
    }
    m_pOutBuffer = 0;
    m_iOutIndex = 0;
    m_iNestLocale = 0;
    uint32 textLength = strlen(szInput);
    uint32 length = textLength + 1;
    m_iOutMax = length;
    m_pInputMax = szInput + textLength;
    m_pOutBuffer = new char[length];
    m_szError = 0;
    m_iOutIndex = 0;
    const char *start = szInput;
    memset(m_pOutBuffer, 0, length);
    CheckBalance(szInput);
    // The balance pass also copies literal text. Restart both cursors for expansion.
    m_iOutIndex = 0;
    memset(m_pOutBuffer, 0, length);
    szInput = start;
    while (*szInput != '\0' && m_szError == 0) {
        ParseStatement(szInput);
    }
    return m_pOutBuffer;
}

// 0x0039f250: ZStatisticsParser::ParseStatement (108 bytes)
void ZStatisticsParser::ParseStatement(const char *&pInPointer) {
    while (FindNextExpression(pInPointer) && (EvaluateComparison(pInPointer) || FindElse(pInPointer, true))) {
    }
}

// 0x0039f2bc: ZStatisticsParser::CheckBalance (272 bytes)
void ZStatisticsParser::CheckBalance(const char *&pInPointer) {
    int32 depth = 0;
    while (*pInPointer != '\0') {
        NextStartMarker(pInPointer, false);
        switch (FindTag(pInPointer)) {
        case IF:
            depth++;
            break;
        case ELSE:
            if (depth == 0) {
                Error("Else without if", pInPointer);
            }
            break;
        case ENDIF:
            if (depth == 0) {
                Error("Endif without if", pInPointer);
            }
            depth--;
            break;
        }
    }
    if (depth != 0) {
        Error("If without Endif", 0);
    }
}

// 0x0039f3cc: ZStatisticsParser::FindNextExpression (1040 bytes)
bool ZStatisticsParser::FindNextExpression(const char *&pInPointer) {
    while (*pInPointer) {
        if (*pInPointer == '{') {
            NextStartMarker(pInPointer, false);
            EStatTagType tag = FindTag(pInPointer);
            switch (tag) {
            case IF:
                return true;
            case ELSE:
                FindElse(pInPointer, true);
                return false;
            case ENDIF:
                return false;
            case LESS:
            case MORE:
            case EQUAL:
            case NOT:
            case AND:
            case OR:
                InsertVariable(pInPointer);
                return false;
            case LOCALE: {
                uint32 iLocaleStart = m_iOutIndex;
                const char *pInputStart = pInPointer;
                NextEndMarker(pInPointer);
                int32 iLocaleNest = m_iNestLocale++;
                while (*pInPointer && iLocaleNest != m_iNestLocale)
                    ParseStatement(pInPointer);
                m_pOutBuffer[m_iOutIndex] = 0;
                const char *szLocaleId =
                    g_pEngineData->m_pLocaleResources->GetResourceText("", m_pOutBuffer + iLocaleStart);
                m_iOutIndex = iLocaleStart;
                ZStatisticsParser Parser(m_pStats, m_pUserVars);
                const char *szInsert = Parser.ParseArticle(szLocaleId);
                int32 iAddBytes = static_cast<int32>(strlen(szInsert)) + (pInputStart - pInPointer) + 1;
                if (iAddBytes > 0) {
                    m_iOutMax += iAddBytes;
                    char *pNewBuffer = new char[m_iOutMax];
                    memcpy(pNewBuffer, m_pOutBuffer, m_iOutIndex);
                    if (m_pOutBuffer)
                        delete[] m_pOutBuffer;
                    m_pOutBuffer = pNewBuffer;
                }
                strcpy(m_pOutBuffer + m_iOutIndex, szInsert);
                m_iOutIndex += static_cast<int32>(strlen(szInsert));
                return false;
            }
            case ENDLOCALE:
                NextEndMarker(pInPointer);
                m_iNestLocale--;
                return false;
            case SET: {
                SkipBlanks(pInPointer);
                int32 iNameLength = WordLength(pInPointer);
                if (!iNameLength) {
                    Error("Not a valid variable name", pInPointer);
                    return false;
                }
                MYSTR sName;
                ReadBytes(&sName, pInPointer, iNameLength);
                pInPointer += iNameLength;
                SkipBlanks(pInPointer);
                if (*pInPointer != '=')
                    Error("Not an assignment", pInPointer);
                pInPointer++;
                int32 iValue = EvaluateAssignment(pInPointer);
                sName.ToLower();
                m_pUserVars->Put(sName, iValue, true);
                NextEndMarker(pInPointer);
                return false;
            }
            case COMMENT: {
                const char *pStart = pInPointer;
                bool bFound = false;
                while (*pInPointer) {
                    if (NextStartMarker(pInPointer, true)) {
                        if (FindTag(pInPointer) == ENDCOMMENT) {
                            bFound = true;
                            break;
                        }
                        NextEndMarker(pInPointer);
                    }
                }
                if (!bFound)
                    Error("Unterminated comment", pStart);
                break;
            }
            case ENDCOMMENT:
                Error("Found end-comment outside of comment", pInPointer);
                InsertVariable(pInPointer);
                return false;
            default:
                InsertVariable(pInPointer);
                return false;
            }
        } else {
            m_pOutBuffer[m_iOutIndex++] = *pInPointer;
            pInPointer++;
        }
    }
    m_pOutBuffer[m_iOutIndex] = 0;
    return false;
}

// 0x0039f7dc: ZStatisticsParser::EvaluateComparison (348 bytes)
bool ZStatisticsParser::EvaluateComparison(const char *&pInPointer) {
    int32 lReferenceVal = FindValue(pInPointer);
    EStatTagType tagType = FindTag(pInPointer);
    bool bTrue = false;
    bool bNot = false;
    if (tagType == NOT) {
        bNot = true;
        tagType = FindTag(pInPointer);
    }
    if (tagType >= LESS && tagType <= EQUAL) {
        int32 lParameterVal = FindValue(pInPointer);
        if (tagType == LESS) {
            if (lReferenceVal < lParameterVal)
                bTrue = true;
        } else if (tagType == MORE) {
            if (lReferenceVal > lParameterVal)
                bTrue = true;
        } else {
            bTrue = lReferenceVal == lParameterVal;
        }
        if (bNot)
            bTrue = !bTrue;
    } else {
        Error("Unknown comparison", pInPointer);
        return false;
    }
    tagType = FindTag(pInPointer);
    if (tagType == AND) {
        if (bTrue)
            return EvaluateComparison(pInPointer);
        NextEndMarker(pInPointer);
        return false;
    }
    if (tagType == OR) {
        if (!bTrue)
            return EvaluateComparison(pInPointer);
        NextEndMarker(pInPointer);
        return true;
    }
    NextEndMarker(pInPointer);
    return bTrue;
}

int32 ZStatisticsParser::EvaluateAssignment(const char *&pInPointer) {
    SkipBlanks(pInPointer);
    int32 value = FindValue(pInPointer);
    switch (FindOperator(pInPointer)) {
    case OP_NONE:
        return value;
    case OP_MINUS:
        return value - FindValue(pInPointer);
    case OP_PLUS:
        return value + FindValue(pInPointer);
    case OP_MULTIPLY:
        return value * FindValue(pInPointer);
    case OP_DIVIDE:
        return value / FindValue(pInPointer);
    case OP_AND:
        return value & FindValue(pInPointer);
    case OP_OR:
        return value | FindValue(pInPointer);
    }
    Error("Internal error: Unknown operator returned by FindOperator", pInPointer);
    return 0;
}

static const uint32 SYMBOL_NOT_FOUND = 0xffffffff;

uint32 ZStatisticsParser::FindSymbol(const SSymbolDef *pSymbols, const char *&pInPointer) {
    SkipBlanks(pInPointer);
    MYSTR word;
    strncpy(word, pInPointer, 32);
    word.ToLower();
    while (pSymbols->szName) {
        int32 length = strlen(pSymbols->szName);
        if (strncmp(word, pSymbols->szName, length) == 0) {
            uint32 type = pSymbols->eType;
            pInPointer += length;
            return type;
        }
        pSymbols++;
    }
    return SYMBOL_NOT_FOUND;
}

// 0x0039fb1c: ZStatisticsParser::FindTag (112 bytes)
ZStatisticsParser::EStatTagType ZStatisticsParser::FindTag(const char *&pInPointer) {
    static SSymbolDef aTags[] = {
        { "if", IF },
        { "else", ELSE },
        { "endif", ENDIF },
        { "less", LESS },
        { "more", MORE },
        { "equal", EQUAL },
        { "not", NOT },
        { "and", AND },
        { "or", OR },
        { "locale", LOCALE },
        { "endlocale", ENDLOCALE },
        { "set", SET },
        { "!--", COMMENT },
        { "--", ENDCOMMENT },
        { 0, UNKNOWN }
    };
    uint32 iSymbol = FindSymbol(aTags, pInPointer);
    if (iSymbol == SYMBOL_NOT_FOUND) {
        return UNKNOWN;
    }
    if (iSymbol == ELSE || iSymbol == ENDIF) {
        NextEndMarker(pInPointer);
    }
    return static_cast<EStatTagType>(iSymbol);
}

// 0x0039fb8c: ZStatisticsParser::FindOperator (44 bytes)
ZStatisticsParser::EOperator ZStatisticsParser::FindOperator(const char *&pInPointer) {
    static SSymbolDef aTags[] = {
        { "-", OP_MINUS },
        { "+", OP_PLUS },
        { "*", OP_MULTIPLY },
        { "/", OP_DIVIDE },
        { "&", OP_AND },
        { "|", OP_OR },
        { 0, OP_NONE }
    };
    uint32 iSymbol = FindSymbol(aTags, pInPointer);
    return iSymbol == SYMBOL_NOT_FOUND ? OP_NONE : static_cast<EOperator>(iSymbol);
}

// 0x0039fbb8: ZStatisticsParser::GetVariableValue (356 bytes)
int32 ZStatisticsParser::GetVariableValue(const char *&pInPointer) {
    SkipBlanks(pInPointer);
    int32 iLen = WordLength(pInPointer);
    MYSTR word;
    ReadBytes(&word, pInPointer, iLen);
    word.ToLower();
    int32 *pValue = m_pUserVars->Get(word);
    if (pValue) {
        pInPointer += iLen;
        return *pValue;
    }
    for (int32 i = 0; g_aVars[i].szScriptName; i++) {
        const SVariableDefinition &variable = g_aVars[i];
        if (iLen == static_cast<int32>(strlen(variable.szScriptName))
            && strncasecmp(pInPointer, variable.szScriptName, iLen) == 0) {
            pInPointer += iLen;
            return variable.Read(*m_pStats);
        }
    }
    Error("Unknown variable name ", pInPointer);
    return -1;
}

// 0x0039fd1c: ZStatisticsParser::FindValue (500 bytes)
int32 ZStatisticsParser::FindValue(const char *&pInPointer) {
    SkipBlanks(pInPointer);
    int32 digitCount = 0;
    MYSTR sScratchPad;
    while (isdigit(*pInPointer)) {
        digitCount++;
        pInPointer++;
    }
    if (digitCount) {
        strncpy(sScratchPad, pInPointer - digitCount, digitCount);
        sScratchPad[digitCount] = '\0';
        char *pStopString;
        return static_cast<int32>(strtod(sScratchPad, &pStopString));
    }
    int32 iWordLen = WordLength(pInPointer);
    if (iWordLen > 0) {
        if (strncasecmp("random", pInPointer, iWordLen) == 0) {
            pInPointer += iWordLen;
            Expect('(', pInPointer);
            int32 iLow = FindValue(pInPointer);
            Expect(',', pInPointer);
            int32 iHigh = FindValue(pInPointer);
            Expect(')', pInPointer);
            return Random(iLow, iHigh);
        }
        if (strncasecmp("numberoftargets", pInPointer, iWordLen) == 0) {
            pInPointer += iWordLen;
            Expect('(', pInPointer);
            int32 iLevel = FindValue(pInPointer);
            Expect(')', pInPointer);
            return GetHM3GameData()->GetBriefingControl()->GetNumberOfTargetObjectives(iLevel);
        }
    }
    return GetVariableValue(pInPointer);
}

int32 ZStatisticsParser::Random(int32 iLow, int32 iHigh) {
    int32 iRange = iHigh - iLow + 1;
    float fValue = g_pSysInterface->FRand(0, 0) * static_cast<float>(iRange) - 0.5f;
    int32 iTruncated = static_cast<int32>(fValue);
    if (fValue != static_cast<float>(iTruncated)) {
        if (fValue < 0.0f) {
            fValue = static_cast<float>(iTruncated - 1);
        } else {
            fValue = static_cast<float>(iTruncated);
        }
    }
    fValue += static_cast<float>(iLow);
    if (static_cast<float>(iHigh) < fValue) {
        return iHigh;
    }
    if (fValue < static_cast<float>(iLow)) {
        return iLow;
    }
    return static_cast<int32>(fValue);
}

// 0x0039fff0: ZStatisticsParser::FindElse (216 bytes)
bool ZStatisticsParser::FindElse(const char *&pInPointer, bool bSkipText) {
    int32 nesting = 0;
    while (*pInPointer) {
        NextStartMarker(pInPointer, bSkipText);
        EStatTagType tag = FindTag(pInPointer);
        if (tag == IF) {
            ++nesting;
        } else if (tag == ENDIF) {
            if (!nesting) {
                return false;
            }
            --nesting;
        } else if (tag == ELSE && !nesting) {
            return true;
        } else if (tag == UNKNOWN) {
            // Validate the skipped variable without advancing the main cursor.
            const char *variable = pInPointer;
            GetVariableValue(variable);
        }
    }
    return false;
}

bool ZStatisticsParser::NextStartMarker(const char *&pInPointer, bool bSkipText) {
    while (*pInPointer != '\0' && *pInPointer != '{') {
        if (!bSkipText) {
            m_pOutBuffer[m_iOutIndex++] = *pInPointer;
        }
        pInPointer++;
    }
    if (*pInPointer != '\0') {
        pInPointer++;
        return pInPointer[-1] == '{';
    }
    return false;
}

void ZStatisticsParser::NextEndMarker(const char *&pInPointer) {
    while (*pInPointer != '}') {
        pInPointer++;
    }
    pInPointer++;
}

void ZStatisticsParser::SkipBlanks(const char *&pInPointer) {
    while (*pInPointer == ' ' || *pInPointer == '\r' || *pInPointer == '\n' || *pInPointer == '\t') {
        pInPointer++;
    }
}

int32 ZStatisticsParser::WordLength(const char *pInPointer) {
    const char *pCurrent = pInPointer;
    const char *pEnd = pInPointer;
    UTC4CHAR c = GetNextUTC4Char(pCurrent);
    while ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_') {
        pEnd = pCurrent;
        c = GetNextUTC4Char(pCurrent);
    }
    return pEnd - pInPointer;
}

void ZStatisticsParser::ReadBytes(MYSTR *pDest, const char *pSrc, int32 iLen) {
    char *pTerminator = const_cast<char *>(pSrc) + iLen;
    char saved = *pTerminator;
    *pTerminator = '\0';
    *pDest = pSrc;
    *pTerminator = saved;
}

void ZStatisticsParser::InsertVariable(const char *&pInPointer) {
    MYSTR value;
    value = FindValue(pInPointer);
    strcpy(m_pOutBuffer + m_iOutIndex, value);
    m_iOutIndex += value.Length();
    NextEndMarker(pInPointer);
}

void ZStatisticsParser::Expect(uint32 c, const char *&pInPointer) {
    SkipBlanks(pInPointer);
    const char *pNext = pInPointer;
    if (GetNextUTC4Char(pNext) != c) {
        char szMessage[32];
        sprintf(szMessage, "Expected '%c'", c);
        Error(szMessage, pInPointer);
    }
    pInPointer = pNext;
}

// 0x003a03fc: ZStatisticsParser::Error (272 bytes)
void ZStatisticsParser::Error(const char *szFormat, const char *szOffendingWord) {
    static char szError[256];
    m_szError = szError;
    char *p = szError;
    int32 iLen = strlen(szFormat);
    memcpy(p, szFormat, iLen);
    p += iLen;
    if (szOffendingWord) {
        SkipBlanks(szOffendingWord);
        uint32 szOffLen = strcspn(szOffendingWord, " \t\n\r\"{}");
        if (!szOffLen && strlen(szOffendingWord) < 30) {
            szOffLen = strlen(szOffendingWord);
        }
        if (szOffLen) {
            *p++ = ' ';
            *p++ = '"';
            // Reserve the space, both quotes and the terminating null.
            iLen = sizeof(szError) - 4 - iLen;
            if (szOffLen < iLen) {
                iLen = szOffLen;
            }
            memcpy(p, szOffendingWord, iLen);
            p += iLen;
            *p++ = '"';
        }
    }
    *p = 0;
}

// 0x003a050c: ZStatisticsTest::ZStatisticsTest (84 bytes)
ZStatisticsTest::ZStatisticsTest() {
    m_pStats = &m_sStats;
    m_bOpen = false;
}

void ZStatisticsTest::Init() {
    LoadStats();
}

// 0x003a0574: ZStatisticsTest::Init2 (140 bytes)
void ZStatisticsTest::Init2() {
    GetSystem()->SetClearScreen(true);
    GetSystem()->GetMainCamera()->SetBackColor(0x404040);
    GetSystem()->SetShowMouse(true);
}

// 0x003a0600: ZStatisticsTest::PostInit (64 bytes)
void ZStatisticsTest::PostInit() {
    GetSystem()->PushWindow(static_cast<ZWINDOW *>(m_pBaseGeom));
}

// 0x003a0640: ZStatisticsTest::End (8 bytes)
void ZStatisticsTest::End() {}

// 0x003a0648: ZStatisticsTest::OnWindowOpen (1724 bytes)
bool ZStatisticsTest::OnWindowOpen(REF rPrevWindow, bool bPush) {
    GetSystem()->AddSubscriber(ZWM_KEYDOWN, _evdata(eZW_LBUTTON), static_cast<ZWINGROUP *>(m_pBaseGeom), 10.0f, true);
    GetSystem()->AddSubscriber(ZWM_KEYDOWN, _evdata(eZW_RBUTTON), static_cast<ZWINGROUP *>(m_pBaseGeom), 10.0f, true);
    m_bMouseDown = false;
    m_vLastMousePos[0] = 0.0f;
    m_vLastMousePos[1] = 0.0f;
    m_bOpen = true;
    if (!bPush) {
        ZCAMERA *pOverlayCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rOverlayCamera));
        if (g_pSysInterface->WindowFirst->m_bWideScreen)
            pOverlayCam->SetViewAspect(4.0f / 3.0f);
        pOverlayCam->ActivateCam();
        static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rClearCamera))->ActivateCam();
        return true;
    }
    GenerateTexts();
    ZCAMERA *pCam;
    ZGROUP *pGroup;
    V3 vStartPos;
    float fStartScale;
    float fStartX;
    float fStartY;
    IView *pView;
    ZGROUP *pOSDGroup;
    float fWidth;
    float fHeight;
    pCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rOverlayCamera));
    if (g_pSysInterface->WindowFirst->m_bWideScreen)
        pCam->SetViewAspect(4.0f / 3.0f);
    pGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_rOverlayGroup));
    m_fZoomPanTime = 0.0f;
    ZGEOM *pZoomGroup = ZGEOM::RefToPtr(m_rZoomGroup);
    fWidth = static_cast<float>(g_pSysInterface->m_lResolution[0]);
    fHeight = static_cast<float>(g_pSysInterface->m_lResolution[1]);
    fStartScale = fHeight / (fHeight + 200.0f);
    fStartX = fWidth * 0.5f + (fWidth - fStartScale * 1280.0f) * 0.5f;
    fStartY = fHeight * 0.5f;
    zmath::vset(vStartPos, fStartX, fStartY, fStartScale);
    SetZoomPan(vStartPos, false);
    v3copy(m_vZoomPanCurrent, vStartPos);
    pView = g_pSysInterface->WindowFirst->CreateView(0, ZDrawSurface::SCREEN);
    pView->EnablePostfilter();
    v3copy(m_vZoomPanTarget, m_vZoomPanCurrent);
    if (pCam && IsGeomType<ZCAMERA>(pCam) && pGroup && IsGeomType<ZGROUP>(pGroup)) {
        GetSystem()->GetMainCamera()->CameraCon &= ~CAMERA_NO_CLEAR;
        GetSystem()->GetMainCamera()->CameraListPri = 100;
        pCam->CameraListPri = 1000;
        pCam->SetCameraRoot(m_rOverlayGroup);
        pCam->ActivateCam();
        pCam->CameraType = 5;
        pCam->CameraCon |= CAMERA_HM3_CLASS;
        pView->AddCamera(pCam);
    }
    pCam = static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rClearCamera));
    pGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_rClearGroup));
    if (pCam && IsGeomType<ZCAMERA>(pCam) && pGroup && IsGeomType<ZGROUP>(pGroup)) {
        pCam->CameraListPri = 2000;
        pCam->SetCameraRoot(m_rClearGroup);
        pCam->ActivateCam();
        pCam->CameraType = 5;
        pCam->CameraCon &= ~CAMERA_HM3_CLASS;
        pCam->CameraCon |= CAMERA_OVERLAY | CAMERA_DISABLE_GATES;
        pView->AddCamera(pCam);
    }
    pOSDGroup = static_cast<ZGROUP *>(ZGEOM::RefToPtr(m_rClearGroup));
    if (pOSDGroup) {
        ZGROUP *pMovable = static_cast<ZGROUP *>(pOSDGroup->FindGeom("PresssXToContinue", 0));
        if (pMovable) {
            V3 vPos;
            zmath::vset(vPos, static_cast<float>(g_pSysInterface->m_lResolution[0]) / 14.0f + 20.0f,
                static_cast<float>(g_pSysInterface->m_lResolution[1]) - (static_cast<float>(g_pSysInterface->m_lResolution[1]) / 8.0f + 20.0f),
                0.0f);
            pMovable->SetPos(vPos);
            ZCHAROBJ *pPressToContinue = static_cast<ZCHAROBJ *>(pMovable->FindGeom("PresstoContinue", 0));
            ZCHAROBJ *pPressToContinueShadow = static_cast<ZCHAROBJ *>(pMovable->FindGeom("PresstoContinueShadow", 0));
            if (pPressToContinue && IsGeomType<ZCHAROBJ>(pPressToContinue)) {
                const char *szText = pPressToContinue->GetText();
                zstring sText;
                g_pGameData->InsertIconsInText(sText, szText, true);
                pPressToContinue->SetText(sText.c_str());
                if (pPressToContinueShadow && IsGeomType<ZCHAROBJ>(pPressToContinueShadow))
                    pPressToContinueShadow->SetText(sText.c_str());
            }
        }
        if (g_pSysInterface->WindowFirst->m_bWideScreen) {
            ZGROUP *pZoomPanIcons = static_cast<ZGROUP *>(pOSDGroup->FindGeom("ZoomPanIcons", 0));
            if (pZoomPanIcons) {
                V3 vPos;
                GetSystem()->GetMainCamera();
                zmath::vset(vPos, 0.0f, -1.6f, 0.0f);
                pZoomPanIcons->SetPos(vPos);
            }
        }
    }
    return false;
}

// 0x003a0d04: ZStatisticsTest::OnWindowClose (88 bytes)
bool ZStatisticsTest::OnWindowClose(REF rNextWindkw, bool bPop) {
    static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rOverlayCamera))->DeactivateCam();
    static_cast<ZCAMERA *>(ZGEOM::RefToPtr(m_rClearCamera))->DeactivateCam();
    m_bOpen = false;
    return false;
}

// 0x003a0d5c: ZStatisticsTest::ShowPage (12 bytes)
void ZStatisticsTest::ShowPage(uint32 iPage) {
    char szDebugText[128];
}

// 0x003a0d68: ZStatisticsTest::GenerateText (308 bytes)
void ZStatisticsTest::GenerateText(ZSIMPLEHTML *pTextObject, const char *szText) {
    if (!pTextObject) {
        return;
    }
    ZStrHash<int> Variables(0x20);
    const char *szLevelName = GetHM3GameData()->GetLevelLinking()->LevelNumToName(m_sStats.lCurrentLevel);
    int32 iLevelNum = atoi(szLevelName + 1);
    Variables.Put("currentlevel", iLevelNum, true);
    ZStatisticsParser Parser(&m_sStats, &Variables);
    szText = Parser.ParseArticle(szText);
    pTextObject->SetLineSpacing(-10);
    if (Parser.Error()) {
        pTextObject->SetTextRaw(szText);
    } else {
        pTextObject->SetText(szText);
    }
}

enum { STAT_REGENERATE_TEXT = 100 };

// 0x003a0e9c: ZStatisticsTest::OnCommand (108 bytes)
bool ZStatisticsTest::OnCommand(uint32 iCommand) {
    if (iCommand >= LEVEL_M01 && iCommand <= LEVEL_M13) {
        m_sStats.lCurrentLevel = iCommand;
        ShowPage(iCommand);
    }
    if (iCommand == STAT_REGENERATE_TEXT) {
        GenerateTexts();
    }
    return false;
}

// 0x003a0f08: ZStatisticsTest::GenerateTexts (244 bytes)
void ZStatisticsTest::GenerateTexts() {
    // The original counts the registered statistics variables here and then
    // never reads the count; the walk over the table is the observable part.
    int32 iVarCount = 0;
    while (g_aVars[iVarCount].szScriptName)
        iVarCount++;
    const ZBaseGeom *pGeom = m_pBaseGeom->m_pBaseGeom;
    while (pGeom) {
        if (IsGeomType<ZSIMPLEHTML>(pGeom)) {
            ZSIMPLEHTML *pText = static_cast<ZSIMPLEHTML *>(pGeom->m_pExtraGeom);
            LoadText(pText);
        }
        m_pBaseGeom->RecurGetNext(&pGeom);
    }
}

// Sound indices passed to ZSDOwner::PlaySound; the zoom and pan steps use
// their own index and both stop with the same one.
enum EStatisticsSound {
    STAT_SOUND_STOP = 4,
    STAT_SOUND_ZOOM = 6,
    STAT_SOUND_PAN = 10
};

// 0x003a0ffc: ZStatisticsTest::SetZoomPan (472 bytes)
void ZStatisticsTest::SetZoomPan(float *vZoomPan, bool bSilent) {
    if (vZoomPan[2] != m_vZoomPanCurrent[2]) {
        Zoom(vZoomPan[2]);
        if (!m_bMoving_Zoom) {
            m_bMoving_Zoom = true;
            if (!bSilent && g_pGameData->GetSoundDefOSD())
                g_pGameData->GetSoundDefOSD()->PlaySound(STAT_SOUND_ZOOM);
        }
        m_bStopped_Zoom = true;
    } else {
        m_bMoving_Zoom = false;
        if (m_bStopped_Zoom) {
            m_bStopped_Zoom = false;
            if (!bSilent && g_pGameData->GetSoundDefOSD())
                g_pGameData->GetSoundDefOSD()->PlaySound(STAT_SOUND_STOP);
        }
    }
    if (vZoomPan[0] != m_vZoomPanCurrent[0] || vZoomPan[1] != m_vZoomPanCurrent[1]) {
        if (!m_bMoving_Pan) {
            m_bMoving_Pan = true;
            if (!bSilent && g_pGameData->GetSoundDefOSD())
                g_pGameData->GetSoundDefOSD()->PlaySound(STAT_SOUND_PAN);
        }
        m_bStopped_Pan = true;
    } else {
        m_bMoving_Pan = false;
        if (m_bStopped_Pan) {
            m_bStopped_Pan = false;
            if (!bSilent && g_pGameData->GetSoundDefOSD())
                g_pGameData->GetSoundDefOSD()->PlaySound(STAT_SOUND_STOP);
        }
    }
    ZGEOM *pZoomGroup = ZGEOM::RefToPtr(m_rZoomGroup);
    if (!pZoomGroup)
        pZoomGroup = m_pBaseGeom;
    V3 vPos;
    vPos[2] = 0.0f;
    vPos[0] = vZoomPan[0] - g_pSysInterface->m_lResolution[0] * 0.5f;
    vPos[1] = vZoomPan[1] - g_pSysInterface->m_lResolution[1] * 0.5f;
    vscalar(vPos, vZoomPan[2]);
    pZoomGroup->SetPos(vPos);
}

// 0x003a11d4: ZStatisticsTest::Zoom (276 bytes)
void ZStatisticsTest::Zoom(float fLen) {
    ZGEOM *pZoomGroup = ZGEOM::RefToPtr(m_rZoomGroup);
    if (!pZoomGroup)
        pZoomGroup = m_pBaseGeom;
    ZBaseGeom *pBaseGeom = pZoomGroup->m_pBaseGeom;
    while (pBaseGeom) {
        if (!IsGeomType<ZWINGROUP>(pBaseGeom) || pBaseGeom->m_pExtraGeom == pZoomGroup) {
            M33 m0;
            pBaseGeom->GetMat(m0);
            // The original reads the current length of the Z axis and discards it.
            vlen(&m0[6]);
            vsetlen(&m0[6], fLen);
            vsetlen(&m0[3], fLen);
            pBaseGeom->SetMat(m0);
        }
        // RecurGetNext walks through a const pointer while the matrix edits
        // above need the non-const base geometry.
        pZoomGroup->RecurGetNext(const_cast<const ZBaseGeom **>(&pBaseGeom));
    }
}

// 0x003a12e8: ZStatisticsTest::GetMovementInput (112 bytes)
void ZStatisticsTest::GetMovementInput(float *vInput) {
    vreset(vInput);
    vInput[0] = a_Left.Analog();
    vInput[1] = a_Up.Analog();
    vInput[2] = a_InA.Analog() * -0.3f;
}

static const float MOUSE_ZOOM_FACTOR = 1.15f;

// A second click starts at the previous zoom target, even mid-transition.
inline void ZStatisticsTest::FinishMouseZoom() {
    if (m_fZoomPanTime != 0.0f) {
        v3copy(m_vZoomPanCurrent, m_vZoomPanTarget);
    }
}

inline void ZStatisticsTest::QueueMouseZoom(float factor) {
    V3 vTarget;
    v3copy(vTarget, m_vZoomPanCurrent);
    vTarget[2] *= factor;
    ZoomPanClamp(vTarget);
    if (vTarget[2] != m_vZoomPanCurrent[2]) {
        v3copy(m_vZoomPanTarget, vTarget);
        m_fZoomPanTime = 1.0f;
    }
}

// 0x003a1358: ZStatisticsTest::OnKeyDown (364 bytes)
bool ZStatisticsTest::OnKeyDown(uint32 lKey) {
    if (lKey == eZW_LBUTTON) {
        m_bMouseDown = true;
        m_bMouseMoving = false;
        GetSystem()->GetMousePos(m_v2MouseStartPosition);
        m_vLastMousePos[0] = m_v2MouseStartPosition[0];
        m_vLastMousePos[1] = m_v2MouseStartPosition[1];
        GetSystem()->AddSubscriber(ZWM_KEYUP, _evdata(lKey), static_cast<ZWINGROUP *>(m_pBaseGeom), 10.0f, true);
        return true;
    }
    if (lKey == eZW_RBUTTON) {
        FinishMouseZoom();
        QueueMouseZoom(1.0f / MOUSE_ZOOM_FACTOR);
        return true;
    }
    return false;
}

// 0x003a14c4: ZStatisticsTest::OnKeyUp (288 bytes)
bool ZStatisticsTest::OnKeyUp(uint32 lKey) {
    if (lKey == eZW_LBUTTON) {
        m_bMouseDown = false;
        GetSystem()->RemoveSubscriber(ZWM_KEYUP, _evdata(lKey), static_cast<ZWINGROUP *>(m_pBaseGeom));
        if (!m_bMouseMoving) {
            FinishMouseZoom();
            QueueMouseZoom(MOUSE_ZOOM_FACTOR);
        }
        return true;
    }
    return false;
}

// 0x003a15e4: ZStatisticsTest::ControlMoveSmooth (368 bytes)
OBM_FN void ZStatisticsTest::ControlMoveSmooth() {
    V3 vInput;
    GetMovementInput(vInput);
    vInput[0] *= g_pSysInterface->DeltaFrameTime * 5.0f / m_vZoomPanCurrent[2];
    vInput[1] *= g_pSysInterface->DeltaFrameTime * 5.0f / m_vZoomPanCurrent[2];
    if (vInput[2] < 0.0f)
        vInput[2] = powf(vInput[2] * 0.5f + 1.0f, g_pSysInterface->DeltaFrameTime * 2.0f);
    else if (vInput[2] > 0.0f)
        vInput[2] = powf(vInput[2] + 1.0f, g_pSysInterface->DeltaFrameTime * 2.0f);
    else
        vInput[2] = 1.0f;
    V3 vTarget;
    vaddscalar(vTarget, m_vZoomPanCurrent, vInput, -100.0f);
    vTarget[2] = m_vZoomPanCurrent[2] * vInput[2];
    ZoomPanClamp(vTarget);
    SetZoomPan(vTarget, false);
    v3copy(m_vZoomPanCurrent, vTarget);
}

// 0x003a1754: ZStatisticsTest::ZoomPanClamp (184 bytes)
void ZStatisticsTest::ZoomPanClamp(float *vTarget) {
    V3 vMin, vMax;
    v3copy(vMin, vMinZoomPan);
    v3copy(vMax, vMaxZoomPan);
    vMin[0] = vMinZoomPan[0] + static_cast<float>(g_pSysInterface->m_lResolution[0]);
    vMin[1] = vMinZoomPan[1] + static_cast<float>(g_pSysInterface->m_lResolution[1]);
    vMax[0] = vMaxZoomPan[0] + static_cast<float>(g_pSysInterface->m_lResolution[0]);
    vMax[1] = vMaxZoomPan[1] + static_cast<float>(g_pSysInterface->m_lResolution[1]);
    vMin[2] = static_cast<float>(g_pSysInterface->m_lResolution[1]) / (static_cast<float>(g_pSysInterface->m_lResolution[1]) + 200.0f);
    vmin(vTarget, vMax);
    vmax(vTarget, vMin);
}

// 0x003a180c: ZStatisticsTest::FrameUpdate (332 bytes)
void ZStatisticsTest::FrameUpdate() {
    if (!m_bOpen)
        return;
    ControlMoveSmooth();
    if (a_Continue.Digital()) {
        char *pszBuildTag = 0;
        if (g_pSysInterface->GetOption("BuildTag", &pszBuildTag) && pszBuildTag && strcasecmp(pszBuildTag, "Demo") == 0) {
            g_pEngineData->LoadScene("m00/postdemomovie");
            return;
        }
        // The original evaluates the level-name lookup twice: the second call
        // cannot reuse the first result across the call.
        if (GetHM3GameData()->GetLevelLinking()->LevelNumToName(
                GetHM3GameData()->GetLevelLinking()->GetProfileHeader()->GetHeader()->lLastCompletedLevel)
            && strcmp(GetHM3GameData()->GetLevelLinking()->LevelNumToName(
                          GetHM3GameData()->GetLevelLinking()->GetProfileHeader()->GetHeader()->lLastCompletedLevel),
                   "M00")
                == 0)
            g_pEngineData->LoadScene("m00/m00_albino");
        else
            g_pEngineData->LoadScene("saveandcontinue");
    }
    UpdateInput();
}

// 0x003a1958: ZStatisticsTest::LoadStats (124 bytes)
void ZStatisticsTest::LoadStats() {
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    sStatStruct stats;
    pLevelLinking->LevelNumToName(pLevelLinking->GetProfileHeader()->GetHeader()->lLastCompletedLevel);
    pLevelLinking->GetLastCompletedLevelStats(m_sStats);
}

// 0x003a19d4: ZStatisticsTest::UpdateInput (8 bytes)
void ZStatisticsTest::UpdateInput() {}

// 0x003a19dc: ZStatisticsTest::LoadText (124 bytes)
void ZStatisticsTest::LoadText(ZSIMPLEHTML *pText) {
    const char *szText = pText->Name();
    GenerateText(pText, g_pEngineData->m_pLocaleResources->GetResourceText("NewsPaper/Texts", szText));
}

// 0x003a1a58: __static_initialization_and_destruction_0 (1412 bytes)

// 0x003a1fdc: global constructors keyed to ZStatisticsParser::ZStatisticsParser(sStatStruct const*, ZStrHash<int>*) (28 bytes)

// 0x003a1ff8: global destructors keyed to ZStatisticsParser::ZStatisticsParser(sStatStruct const*, ZStrHash<int>*) (28 bytes)

// 0x00467c28: ZHash<MYSTR, int>::Put (584 bytes)
template bool ZHash<MYSTR, int32>::Put(const MYSTR &, int32, bool);

// 0x00467e70: ZHash<MYSTR, int>::Get (40 bytes)
template int32 *ZHash<MYSTR, int32>::Get(const MYSTR &) const;

// 0x00467e98: ZHash<MYSTR, int>::~ZHash (120 bytes)
template ZHash<MYSTR, int32>::~ZHash();

// 0x00467f10: ZHash<MYSTR, int>::ZHash (60 bytes)
template ZHash<MYSTR, int32>::ZHash(uint32 lMinSize);

// 0x00467f4c: ZHash<MYSTR, int>::Find (392 bytes)
template _SHashNode<MYSTR, int32> *ZHash<MYSTR, int32>::Find(const MYSTR &) const;

// 0x004680d4: ZHash<MYSTR, int>::Clear (308 bytes)
template void ZHash<MYSTR, int32>::Clear();

ZStatisticsTest::~ZStatisticsTest() {}

// 0x0046826c: ZStatisticsTest::GetProperties (12 bytes)
const ZPropertyInfo &ZStatisticsTest::GetProperties() const {
    return Info;
}

// 0x00468278: ZStrHash<int>::~ZStrHash (52 bytes)
// 0x004682ac: ZStrHash<int>::~ZStrHash (36 bytes)
template ZStrHash<int>::~ZStrHash();

// 0x004682d0: CWinEvent<ZWINGROUP>::GetSystem (40 bytes)
template <> ZWINDOWS *CWinEvent<ZWINGROUP>::GetSystem() const {
    return static_cast<ZWINGROUP *>(m_pBaseGeom)->GetSystem();
}

// 0x004682f8: ZHash<MYSTR, int>::~ZHash (120 bytes)
// 0x00468370: ZHash<MYSTR, int>::~ZHash (124 bytes)

// 0x004683ec: ZHash<MYSTR, int>::Equals (72 bytes)
template bool ZHash<MYSTR, int32>::Equals(const MYSTR &, const MYSTR &) const;

// 0x00468434: ZHash<MYSTR, int>::SetSize (488 bytes)
template void ZHash<MYSTR, int32>::SetSize(uint32);

// 0x0046861c: ZHash<MYSTR, int>::GetArray (8 bytes)
template const void *ZHash<MYSTR, int32>::GetArray() const;

// 0x00468624: ZHash<MYSTR, int>::NodeSize (8 bytes)
template uint32 ZHash<MYSTR, int32>::NodeSize();

// 0x0046862c: ZStrHash<int>::IntValue (72 bytes)
template void ZStrHash<int>::IntValue(const MYSTR &, uint32 &, uint32 &) const;

// 0x00468674: ZStrHash<int>::Equals (76 bytes)
template bool ZStrHash<int>::Equals(const MYSTR &, const MYSTR &) const;

// 0x004686c0: CWinEvent<ZWINGROUP>::Command (84 bytes)
template <> int32 CWinEvent<ZWINGROUP>::Command(ZMSG Msg, void *pData) {
    if (Msg == ZMSG_WND_MESSAGE) {
        ZWMEVENT *pEvent = static_cast<ZWMEVENT *>(pData);
        if (WndMessage(pEvent)) {
            pEvent->Return = true;
        }
    }
    return 0;
}

// 0x0046891c: CWinEvent<ZWINGROUP>::OnMouseMove (8 bytes)
template <> bool CWinEvent<ZWINGROUP>::OnMouseMove(float *vPosition) { return false; }

// 0x00468924: CWinEvent<ZWINGROUP>::OnKeyPress (8 bytes)
template <> bool CWinEvent<ZWINGROUP>::OnKeyPress(uint32 lKey) { return false; }

// 0x0046892c: CWinEvent<ZWINGROUP>::OnFocusReceived (8 bytes)
template <> bool CWinEvent<ZWINGROUP>::OnFocusReceived(REF rPrevFocus) { return false; }

// 0x00468934: CWinEvent<ZWINGROUP>::OnFocusLost (8 bytes)
template <> bool CWinEvent<ZWINGROUP>::OnFocusLost(REF rNextFocus) { return false; }

// 0x0046893c: CWinEvent<ZWINGROUP>::OnClick (8 bytes)
template <> bool CWinEvent<ZWINGROUP>::OnClick(float fx, float fy) { return false; }

// 0x00468944: CWinEvent<ZWINGROUP>::OnSliderChange (8 bytes)
template <> bool CWinEvent<ZWINGROUP>::OnSliderChange(REF rSlider, uint32 iValue) { return false; }

// 0x0046894c: CWinEvent<ZWINGROUP>::OnFocusChanged (8 bytes)
template <> bool CWinEvent<ZWINGROUP>::OnFocusChanged(REF rPrev, REF rNext) { return false; }

extern const V3 vMinZoomPan = { -1240.0f, -1730.0f, 0.8f };
extern const V3 vMaxZoomPan = { -180.0f, -50.0f, 1.3f };

// 0x00468954: ZFactoryProducer<ZStatisticsTest>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZStatisticsTest>::Create(ZROUTCLASSINFO &);

// 0x00468714: CWinEvent<ZWINGROUP>::WndMessage (520 bytes)
template <> bool CWinEvent<ZWINGROUP>::WndMessage(ZWMEVENT *pMsg) {
    switch (pMsg->Message) {
    case ZWM_COMMAND:
        return OnCommand(pMsg->Param1);
    case ZWM_MOUSEMOVE: {
        V2 vMPos;
        vMPos[0] = pMsg->Param1;
        vMPos[1] = pMsg->Param2;
        return OnMouseMove(vMPos);
    }
    case ZWM_KEYDOWN: {
        bool bHandled = false;
        if (OnKeyDown(pMsg->Param1) || OnKeyPress(pMsg->Param1))
            bHandled = true;
        return bHandled;
    }
    case ZWM_KEYREPEAT:
        return OnKeyPress(pMsg->Param1);
    case ZWM_KEYUP:
        return OnKeyUp(pMsg->Param1);
    case ZWM_FOCUSRECEIVED:
        return OnFocusReceived(pMsg->Param1);
    case ZWM_FOCUSLOST:
        return OnFocusLost(pMsg->Param1);
    case ZWM_CLICK:
        return OnClick(pMsg->Param1, pMsg->Param2);
    case ZWM_WINDOWOPEN:
        return OnWindowOpen(pMsg->Param1, pMsg->Param2);
    case ZWM_WINDOWCLOSE:
        return OnWindowClose(pMsg->Param1, pMsg->Param2);
    case ZWN_SLIDERCHANGE:
        return OnSliderChange(pMsg->Param1, pMsg->Param2);
    case ZWN_FOCUSCHANGED:
        return OnFocusChanged(pMsg->Param1, pMsg->Param2);
    }
    return false;
}
