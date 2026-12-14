#include "openblood/include_asm.h"
#include "engine/system/debugbreak.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/scriptc.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/enginedata/eventbuffer.h"
#include "engine/system/offsetalloc.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/zstdlib/ccom.h"
#include "engine/zstdlib/zscriptc.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "openblood/crt.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/ScriptInterfaces/zscevent.h"
#include "openblood/replaceable.h"

typedef std::map<zstring, const char *, std::less<zstring>, std::allocator<std::pair<const zstring, const char *> > >
    ScriptStringMap;
OBM_STATIC ScriptStringMap *s_pStringMap = 0;

#if !defined(NON_MATCHING)
typedef ScriptStringMap::value_type ScriptStringPair;
typedef std::_Rb_tree_node<ScriptStringPair> ScriptStringNode;
typedef ScriptStringMap::_Rep_type ScriptStringTree;
typedef SaveTableMap::value_type SaveTablePair;
typedef std::_Rb_tree_node<SaveTablePair> SaveTableNode;
typedef SaveTableMap::_Rep_type SaveTableTree;

template <> void std::allocator<ScriptStringNode>::deallocate(ScriptStringNode *, unsigned int);
template <> void ScriptStringTree::clear();
template <> void ScriptStringTree::_M_erase(ScriptStringNode *);

template ScriptStringNode *ScriptStringTree::_M_lower_bound(const zstring &) const;
template ScriptStringTree::iterator ScriptStringTree::insert_unique(ScriptStringTree::iterator, const ScriptStringPair &);
template std::pair<ScriptStringTree::iterator, bool> ScriptStringTree::insert_unique(const ScriptStringPair &);
template ScriptStringTree::iterator ScriptStringTree::_M_insert(std::_Rb_tree_node_base *, std::_Rb_tree_node_base *,
    const ScriptStringPair &, std::_Rb_tree_node_base *);
template void SaveTableTree::_M_erase(SaveTableNode *);
#endif
OBM_STATIC bool s_bLoading = false;
extern "C" int GetMessageBodySize(ZMSG msg);
#if !defined(OPENBLOOD_TARGET_PS2)
extern "C" int GetNativeMessageBodySize(ZMSG msg);
void ScriptDeliverMessage(void (*pProcessMessage)(ScriptState *, ZMSG, void *), ScriptState *pSS, ZMSG msg, void *pData);
#endif
extern ZOffsetAlloc *g_pMessageAllocator;
#if defined(OPENBLOOD_TARGET_PS2)
extern SCRIPTCREATOR **ScriptsPtr;
#endif

template <class T, class T0, class T1, class T2, class T3>
T *znew_placement(void *pMemory, T0 p0, T1 p1, T2 p2, T3 p3);

char *g_szActorFilter = "";
static SaveTableVector *g_pSaveTable;
static SaveTableMap *g_pSavedPointersMap;
OBM_STATIC ZScheduledScript *g_pZSC;
OBM_STATIC REF s_CurrentRootScriptCRef;

char *g_szScriptFlightRecorderFile = "scriptflightrecorder.csv";

ZMessageResolver ZScriptC::m_msgEnterCamera("CAM_ENTERCAMERA");

ZROUTCLASSINFO ZGEOM_ScriptC_ClassInfo("ZGEOM_ScriptC", sizeof(ZScriptC), 0, "ScriptC", "ZGEOM", 0, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command | ZEventBase::ROUTCASE_ScheduleUpdate | 0x200, 0);
ZFactoryProducer<ZScriptC> ZScriptC_Producer("ZGEOM_ScriptC", ZGEOM_ScriptC_ClassInfo);
ZFactoryProducer<ZScriptC> ZScriptC_Producer2("ScriptC", ZGEOM_ScriptC_ClassInfo);

// 0x001fb358: ForkStateFree (92 bytes)
float ForkStateFree(ScriptState *pSS) {
    LocalVarEntry *pVariables = pSS->m_pVariables;
    LocalVarEntry *pPrevVariables = pVariables->m_pPrevVariables;
    ScriptEngine::Free(pVariables->m_pNextVariables);
    ScriptEngine::Free(pVariables);
    pPrevVariables->m_pNextVariables = 0;
    pSS->m_pVariables = pPrevVariables;
    return SCR_CONTINUE;
}

// 0x001fb3b4: ZScriptC::GetName (12 bytes)
void ZScriptC::GetName(ZRTString &name) {
    ZDebugBreak();
}

// 0x001fb3c0: ZScriptC::SetName (668 bytes)
void ZScriptC::SetName(const ZRTString &name) {
    const char *pDll = CComRead(g_pEngineData->GetSceneCom(), "ScriptCModule");
    if (!pDll) {
        return;
    }
    MYSTR scripts;
    char *szScriptPath;
    if (g_pSysInterface->GetOption("OverrideScriptPath", &szScriptPath)) {
        scripts += szScriptPath;
        scripts += "/";
        scripts += pDll;
    } else {
        scripts = g_pSysInterface->ProjectPath() + "scriptcs/_gamerelease/" + pDll;
    }
    char *pDisableScripts;
    float fDisableScripts = 0.0f;
    if (g_pSysInterface->GetOption("DisableScripts", &pDisableScripts)) {
        fDisableScripts = atof(pDisableScripts);
    }
    if (fDisableScripts == 0.0f) {
        bool bAttached = ScriptEngine::AttachSceneScripts(scripts + ".ps2");
        if (!bAttached) {
            ZDebugBreak();
            return;
        }
        m_pScriptCreator = FindScript(name);
    } else {
        m_pScriptCreator = 0;
    }
}

// 0x001fb65c: ZScriptC::NukeAndRestart (12 bytes)
void ZScriptC::NukeAndRestart() {
    s_pStringMap = 0;
}

char *g_pZScriptCDataBlock = 0;

// 0x001fb668: ZScriptC::PostLoad (2540 bytes)
OBM_FN bool ZScriptC::PostLoad(ISerializerStream &stream) {
    if (m_pScriptCreator) {
        const bool bSaveGame = g_pEngineData->m_LoadingGame;
        if (stream.IsSavedGame()) {
            LoadSaveGame(stream);
        } else {
            if (!s_pStringMap) {
                s_pStringMap = new ScriptStringMap;
            }
            s_bLoading = true;
            const SCRIPTCREATOR *pScriptCreator = m_pScriptCreator;
            if (pScriptCreator) {
                if (!bSaveGame) {
                    m_pInitialScriptStateInfo = CreateScript(pScriptCreator);
                }
                if (pScriptCreator->m_pImports) {
                    // Measure the packed block in bytes and the temporary array in elements.
                    int lOffset = 0;
                    int lLargestImport = 0;
                    for (const SCRIPTIMPORT *pImport = pScriptCreator->m_pImports; pImport->m_SIT != SIT_END; pImport++) {
                        const int lCount = pImport->m_lAmount;
                        switch (pImport->m_SIT) {
                        case SIT_BYTE:
                            lOffset += lCount;
                            break;
                        case SIT_SHORT:
                            lOffset += lCount * sizeof(int16);
                            break;
                        case SIT_LONG:
                        case SIT_FLOAT:
#if defined(OPENBLOOD_TARGET_PS2)
                        case SIT_STRING:
#endif
                        case SIT_REF:
                            lOffset += pImport->m_lAmount * sizeof(int32);
                            break;
#if !defined(OPENBLOOD_TARGET_PS2)
                        case SIT_STRING:
                            lOffset += pImport->m_lAmount * sizeof(const char *);
                            break;
#endif
                        default:
                            ZDebugBreak();
                            break;
                        }
                        if (lLargestImport < lCount) {
                            lLargestImport = lCount;
                        }
                    }
                    const int lBlockSize = lOffset;
                    char *pDataBlock;
                    if (!bSaveGame) {
                        pDataBlock = static_cast<char *>(__builtin_alloca(lBlockSize));
                    }
                    // Restoring a saved game still consumes the scene imports from the stream.
                    lOffset = 0;
                    int32 aValues[lLargestImport];
                    for (const SCRIPTIMPORT *pImport = pScriptCreator->m_pImports; pImport->m_SIT != SIT_END; pImport++) {
                        switch (pImport->m_SIT) {
                        case SIT_BYTE: {
                            stream.ExchangeArray(ZToken::Void, aValues, pImport->m_lAmount);
                            if (bSaveGame) {
                                break;
                            }
                            int8 *pDest = static_cast<int8 *>(pDataBlock + lOffset);
                            for (uint32 i = 0; i < pImport->m_lAmount; i++) {
                                pDest[i] = aValues[i];
                            }
                            lOffset += pImport->m_lAmount;
                            break;
                        }
                        case SIT_SHORT: {
                            stream.ExchangeArray(ZToken::Void, aValues, pImport->m_lAmount);
                            if (bSaveGame) {
                                break;
                            }
                            int16 *pDest = reinterpret_cast<int16 *>(pDataBlock + lOffset);
                            for (uint32 i = 0; i < pImport->m_lAmount; i++) {
                                pDest[i] = aValues[i];
                            }
                            lOffset += pImport->m_lAmount * sizeof(int16);
                            break;
                        }
                        case SIT_FLOAT:
                            stream.ExchangeArray(ZToken::Void, reinterpret_cast<float *>(aValues), pImport->m_lAmount);
                            if (bSaveGame) {
                                break;
                            }
                            memcpy(pDataBlock + lOffset, aValues, pImport->m_lAmount * sizeof(int32));
                            lOffset += pImport->m_lAmount * sizeof(int32);
                            break;
                        case SIT_STRING: {
#if defined(OPENBLOOD_TARGET_PS2)
                            const char **pStrings = reinterpret_cast<const char **>(aValues);
#else
                            const char *pStrings[lLargestImport];
#endif
                            stream.ExchangeArray(ZToken::Void, pStrings, pImport->m_lAmount);
                            if (bSaveGame || !m_pInitialScriptStateInfo) {
                                break;
                            }
                            for (uint32 i = 0; i < pImport->m_lAmount; i++) {
                                zstring key = pStrings[i];
                                if (!(*s_pStringMap)[key]) {
                                    char *pString = static_cast<char *>(ScriptEngine::Alloc(strlen(pStrings[i]) + 1));
                                    strcpy(pString, pStrings[i]);
                                    (*s_pStringMap)[key] = pString;
                                }
                                pStrings[i] = (*s_pStringMap)[key];
                            }
                            memcpy(pDataBlock + lOffset, pStrings, pImport->m_lAmount * sizeof(*pStrings));
                            lOffset += pImport->m_lAmount * sizeof(*pStrings);
                            break;
                        }
                        case SIT_LONG:
                            stream.ExchangeArray(ZToken::Void, aValues, pImport->m_lAmount);
                            if (bSaveGame) {
                                break;
                            }
                            memcpy(pDataBlock + lOffset, aValues, pImport->m_lAmount * sizeof(int32));
                            lOffset += pImport->m_lAmount * sizeof(int32);
                            break;
                        case SIT_REF: {
                            uint8 *pReferenceBytes;
                            if (!bSaveGame) {
                                pReferenceBytes = reinterpret_cast<uint8 *>(pDataBlock + lOffset);
                            }
                            // The original resolves the name once per byte of the little-endian REF.
                            for (uint32 i = pImport->m_lAmount; i--;) {
                                const char *pName;
                                stream.Exchange(ZToken::Void, pName);
                                if (!bSaveGame) {
                                    pReferenceBytes[0] = g_pEngineData->GetREFByName(pName);
                                    pReferenceBytes[1] = g_pEngineData->GetREFByName(pName) >> 8;
                                    pReferenceBytes[2] = g_pEngineData->GetREFByName(pName) >> 16;
                                    pReferenceBytes[3] = g_pEngineData->GetREFByName(pName) >> 24;
                                    pReferenceBytes += sizeof(int32);
                                }
                            }
                            lOffset += pImport->m_lAmount * sizeof(int32);
                            break;
                        }
                        default:
                            ZDebugBreak();
                            break;
                        }
                    }
                    if (lOffset > lBlockSize) {
                        ZDebugBreak();
                    }
                    if ((!bSaveGame && stristr(g_pEngineData->GetSceneName(), "M00_MAIN")) || stristr(g_pEngineData->GetSceneName(), "Respawn")) {
                        m_pStoredDataBlock = new char[lOffset];
                        memcpy(m_pStoredDataBlock, pDataBlock, lOffset);
                    } else {
                        m_pStoredDataBlock = 0;
                    }
                    if (!bSaveGame && m_pInitialScriptStateInfo) {
                        g_pZScriptCDataBlock = pDataBlock;
                        ScriptState *pSS = m_pInitialScriptStateInfo->m_pRootScriptState;
                        pScriptCreator->Imports(pSS);
                        pScriptCreator->UnpackResources(pSS);
                    }
                }
            }
        }
    }
    if (!stream.IsSavedGame() && stream.IsTagged()) {
        stream.Skip();
    }
    return true;
}

// 0x001fc054: ZScriptC::GetNrThreads (84 bytes)
int ZScriptC::GetNrThreads() {
    int lThreads = 0;
    ZScheduledEvent *pFirst = m_pScheduleEvent;
    ZScheduledEvent *pThread = pFirst;
    while (pThread) {
        pThread = pThread->GetNextThread();
        lThreads++;
        if (pFirst == pThread) {
            break;
        }
    }
    return lThreads;
}

// 0x001fc0a8: ZScriptC::IsValidThread (104 bytes)
// The scheduled threads form a ring, so the walk ends either when it returns
// to the first thread or when the list runs out; neither means a valid thread.
bool ZScriptC::IsValidThread(ScriptState *pScriptState) {
    ZScheduledEvent *pFirst = m_pScheduleEvent;
    ZScheduledEvent *pThread = pFirst;
    while (pThread) {
        if (static_cast<ScriptStateInfo *>(pFirst->m_pStoredStack)->m_pRootScriptState == pScriptState) {
            return true;
        }
        pThread = pThread->GetNextThread();
        if (pFirst == pThread) {
            return false;
        }
    }
    return false;
}

// 0x001fc110: ZScriptC::PreLoad (8 bytes)
void ZScriptC::PreLoad(ISerializerStream &stream) {}

// 0x001fc118: ZScriptC::ZScriptC (56 bytes)
ZScriptC::ZScriptC() : m_pScriptCreator(0), m_pStoredDataBlock(0) {}

// 0x001fc150: ZScriptC::~ZScriptC (160 bytes)
ZScriptC::~ZScriptC() {
    ZScheduledEvent *pFirst = m_pScheduleEvent;
    ZScheduledEvent *pThread = pFirst;
    while (pThread) {
        FreeThread(static_cast<ScriptStateInfo *>(pThread->m_pStoredStack));
        pThread = pThread->GetNextThread();
        if (pThread == pFirst) {
            break;
        }
    }
    ScriptEngine::DetachSceneScripts();
    if (m_pStoredDataBlock) {
        delete[] m_pStoredDataBlock;
    }
}

// 0x001fc2a0: ZScriptC::Init2 (236 bytes)
void ZScriptC::Init2() {
    if (s_pStringMap) {
        delete s_pStringMap;
        s_pStringMap = 0;
    }
    if (g_pEngineData->m_LoadingGame) {
        DeactivateFrameUpdate();
        return;
    }
    if (m_pInitialScriptStateInfo) {
        m_pScheduleEvent->m_pStoredStack = m_pInitialScriptStateInfo;
        m_pInitialScriptStateInfo->m_pRootScriptState->m_pThreadInfo = static_cast<ZScheduledScript *>(m_pScheduleEvent);
    } else {
        DeactivateFrameUpdate();
        DeactivateScheduleUpdate();
        m_lRoutCases &= ~ROUTCASE_Command;
        Remove();
    }
}

// 0x001fc38c: ZScriptC::FrameUpdate (48 bytes)
void ZScriptC::FrameUpdate() {
    SchedUpdate();
    DeactivateFrameUpdate();
}

// Even a run with no inputs needs room for the local-variable header.
static inline LocalVarEntry *AllocRunFrame(const STATECONTROLLER *pController) {
    uint32 lSize = pController->m_pRun->m_lInputSize;
    lSize = lSize < sizeof(LocalVarEntry) ? sizeof(LocalVarEntry) : lSize;
    return static_cast<LocalVarEntry *>(ScriptEngine::Alloc(lSize));
}

static inline int MessageCount(const ScriptState *pState) {
    return (pState->m_Flags & SSF_MESSAGECOUNT) >> SSF_MESSAGECOUNT_SHIFT;
}

static inline void SetMessageCount(ScriptState *pState, int lCount) {
    pState->m_Flags = (pState->m_Flags & ~SSF_MESSAGECOUNT) | (lCount << SSF_MESSAGECOUNT_SHIFT);
}

static inline void PopScriptMessage(ScriptState *pState, MessageCue *pCue) {
    pState->m_pMessageCue = pCue->m_pNext;
    if (pState->m_pMessageCue) {
        pState->m_pMessageCue->m_pLast = pCue->m_pLast;
    }
    ScriptEngine::Free(pCue);
    SetMessageCount(pState, MessageCount(pState) - 1);
}

enum { SSF_ASYNC_UNAVAILABLE = SSF_DEFER_ASYNC | SSF_BLOCKS_ASYNC };

// 0x001fc3bc: ZScriptC::SchedUpdate (1344 bytes)
OBM_FN void ZScriptC::SchedUpdate() {
    ScriptStateInfo *pScriptStateInfo = static_cast<ScriptStateInfo *>(m_pScheduleEvent->m_pStoredStack);
    if (!pScriptStateInfo) {
        DeactivateScheduleUpdate();
        m_lRoutCases &= ~ROUTCASE_Command;
        Remove();
        return;
    }
    s_CurrentRootScriptCRef = GetRef();
    ScriptEngine::SetRunningThread(pScriptStateInfo->m_pRootScriptState);
    ScriptState *pState = pScriptStateInfo->m_pCurrentScriptState;
    g_lCurrentScriptMaxTime = g_pSysInterface->TimeStampCounter(0, 0);
    bool bRunningAlienAsync = false;
    for (;;) {
        if (!pState || !pState->m_pVariables) {
            break;
        }
        float fStoredNextRun = 0.0f;
        const FUNCTIONCONTROLLER *pFunction;
        AsyncCall_Struct *pAsyncCall;
        float fResult;
        // An async call on an earlier state can interrupt the current alien call.
        if (pState->m_Flags & SSF_ALIENCALL) {
            for (ScriptState *pAlienState = pScriptStateInfo->m_pRootScriptState; pAlienState; pAlienState = pAlienState->m_pAlienCall) {
                if (pAlienState->m_Flags & SSF_INASYNC) {
                    continue;
                }
                pAsyncCall = (pAlienState->m_Flags & SSF_ASYNC_UNAVAILABLE) ? 0 : pAlienState->m_pAsyncCall;
                if (pAsyncCall) {
                    pState = pAlienState;
                    bRunningAlienAsync = true;
                    goto RunAsyncCall;
                }
            }
        }
        for (;;) {
            pAsyncCall = (pState->m_Flags & SSF_ASYNC_UNAVAILABLE) ? 0 : pState->m_pAsyncCall;
            if (pAsyncCall || !bRunningAlienAsync) {
                break;
            }
            bRunningAlienAsync = false;
            pState = pScriptStateInfo->m_pCurrentScriptState;
        }
        if (pAsyncCall) {
        RunAsyncCall:
            fStoredNextRun = pAsyncCall->m_fStoredNextRun;
            pFunction = pAsyncCall->m_pLVE->m_pFunctionController;
            pState->m_Flags |= SSF_INASYNC;
        } else {
            if (!(pState->m_Flags & SSF_MESSAGECUE) && pState->m_pMessageCue) {
                MessageCue *pCue = pState->m_pMessageCue;
                if (!(pState->m_Flags & SSF_NOMESSAGES)) {
                    Command(pCue->msg, pCue + 1);
                }
                PopScriptMessage(pState, pCue);
                goto CheckTimeBudget;
            }
            if (!pState->m_pVariables->m_pFunctionController) {
                ScriptEngine::Free(pState->m_pVariables);
                pState->m_pVariables = AllocRunFrame(pState->m_pStateController);
                if (!pState->m_pVariables) {
                    return;
                }
                pState->m_pVariables->m_pFunctionController = pState->m_pStateController->m_pRun;
                if (!pState->m_pVariables->m_pFunctionController) {
                    ZDebugBreak();
                }
                pState->m_pVariables->m_lFunctionIndex = 0;
                pState->m_pVariables->m_lExitFunctionIndex = -1;
            }
            pFunction = pState->m_pVariables->m_pFunctionController;
        }
        fResult = pFunction->m_pEntryPoint(pState);
        pState->m_Flags &= ~SSF_FORCE_TIMEOUT;
        if (!bRunningAlienAsync && (pState->m_Flags & SSF_ALIENCALL)) {
            if (pState->m_pAlienCall) {
                pState = pState->m_pAlienCall;
            }
            if (!pState->m_pVariables->m_pFunctionController) {
                // Return the completed frame to the caller's normal or async variable chain.
                ScriptState *pAlienCall = pState;
                pState = pScriptStateInfo->m_pRootScriptState;
                while (pState->m_pAlienCall != pAlienCall) {
                    pState = pState->m_pAlienCall;
                }
                if (pState == pScriptStateInfo->m_pRootScriptState) {
                    pState->m_Flags &= ~SSF_ALIENCALL;
                }
                if (pAlienCall->m_Flags & SSF_ALIENASYNC) {
                    pState->m_Flags &= ~SSF_ALIENASYNC;
                    pAsyncCall = pState->m_pAsyncCall;
                    pAlienCall->m_pVariables->m_pPrevVariables = pAsyncCall->m_pLVE;
                    pAsyncCall->m_pLVE->m_pNextVariables = pAlienCall->m_pVariables;
                    ScriptEngine::Free(pAlienCall);
                } else {
                    pAlienCall->m_pVariables->m_pPrevVariables = pState->m_pVariables;
                    pState->m_pVariables->m_pNextVariables = pAlienCall->m_pVariables;
                    ScriptEngine::Free(pAlienCall);
                }
                pState->m_pAlienCall = 0;
            }
            pScriptStateInfo->m_pCurrentScriptState = pState;
        }
        if ((pState->m_Flags & (SSF_DEFER_ASYNC | SSF_INASYNC)) == (SSF_DEFER_ASYNC | SSF_INASYNC)) {
            pState->m_Flags &= ~SSF_DEFER_ASYNC;
        }
        if ((pState->m_Flags & (SSF_INASYNC | SSF_BLOCKS_ASYNC)) == (SSF_INASYNC | SSF_BLOCKS_ASYNC)) {
            pState->m_Flags &= ~SSF_INASYNC;
            goto CheckTimeBudget;
        }
        if ((pState->m_Flags & SSF_INASYNC) && !pState->m_pAsyncCall) {
            pState->m_Flags &= ~SSF_INASYNC;
            // Restore the interrupted sleep, accounting for time spent in the async call.
            TIMETYPE tRemaining = fStoredNextRun;
            if (tRemaining > 0) {
                tRemaining -= g_pSysInterface->FrameTime;
                if (tRemaining.secs < 0) {
                    tRemaining = 0;
                }
            }
            if (tRemaining.secs == 0) {
                goto CheckTimeBudget;
            }
            m_pScheduleEvent->m_tNextRun = tRemaining;
        } else {
            switch (static_cast<int>(fResult)) {
            case SCR_TERMINATE:
                m_pScheduleEvent->m_tNextRun = SCR_TERMINATE;
                TerminateScript();
                return;
            case SCR_YIELD:
                m_pScheduleEvent->m_tNextRun = 0.0f;
                return;
            case SCR_SET_PRIORITY: {
                uint32 lPriority = ScriptEngine::SpecialScriptReturn().m_lPriority;
                lPriority = lPriority < SCHEDULE_PRIORITY_COUNT ? lPriority : SCHEDULE_PRIORITY_COUNT - 1;
                m_pScheduleEvent->SetPriority(lPriority);
                continue;
            }
            case SCR_KEEP_RUNNING:
                continue;
            case SCR_FORK:
                ScriptEngine::SpecialScriptReturn().m_pForkReturnScriptState =
                    ForkState(ScriptEngine::SpecialScriptReturn().m_pForkStateController);
                continue;
            case SCR_CONTINUE:
                break;
            default:
                goto SetDelay;
            }
        CheckTimeBudget:
            fResult = 0.0f;
            if (g_pSysInterface->TimeStampCounter(0, 0) - g_lCurrentScriptMaxTime < SCRIPT_TIME_BUDGET) {
                continue;
            }
        SetDelay:
            m_pScheduleEvent->m_tNextRun = fResult;
        }
        if (!(pState->m_Flags & SSF_KEEP_RUNNING_MASK)) {
            return;
        }
    }
    m_pScheduleEvent->m_tNextRun = SCR_TERMINATE;
}

// 0x001fc8fc: ZScriptC::FreeThread (352 bytes)
// The thread's root state is released together with everything it owns: the
// alien state chain, async calls, message cues and the local-variable chain
// (unlinked from its neighbours before each entry is freed). The scheduled
// event still holds the freed state info until the whole thread is gone.
bool ZScriptC::FreeThread(ScriptStateInfo *pScriptStateInfo) {
    bool bFreed = false;
    if (pScriptStateInfo) {
        ScriptState *pSS = pScriptStateInfo->m_pRootScriptState;
        ScriptEngine::Free(pSS->m_pStateVariables);
        if (!m_pScheduleEvent->m_pThread) {
            ScriptEngine::Free(pSS->m_pScriptVariables);
            bFreed = true;
            pSS->m_pScriptVariables = 0;
        }
        while (pSS) {
            ScriptState *pAlienCall = pSS->m_pAlienCall;
            LocalVarEntry *pVariables = pSS->m_pVariables;
            while (pSS->m_pAsyncCall) {
                AsyncCall_Struct *pAsyncCall = pSS->m_pAsyncCall;
                pSS->m_pAsyncCall = pAsyncCall->m_pNext;
                ScriptEngine::Free(pAsyncCall->m_pLVE);
                ScriptEngine::Free(pAsyncCall);
            }
            MessageCue *pMessageCue = pSS->m_pMessageCue;
            while (pMessageCue) {
                MessageCue *pNextCue = pMessageCue->m_pNext;
                ScriptEngine::Free(pMessageCue);
                pMessageCue = pNextCue;
            }
            pSS->m_pMessageCue = 0;
            pSS->m_Flags &= ~SSF_MESSAGECOUNT;
            if (pVariables) {
                while (pVariables->m_pPrevVariables) {
                    pVariables = pVariables->m_pPrevVariables;
                }
                while (pVariables) {
                    LocalVarEntry *pNextVariables = pVariables->m_pNextVariables;
                    if (pNextVariables) {
                        pNextVariables->m_pPrevVariables = pVariables->m_pPrevVariables;
                    }
                    pVariables->m_pNextVariables = 0;
                    ScriptEngine::Free(pVariables);
                    pVariables = pNextVariables;
                }
            }
            pSS->m_pVariables = 0;
            ScriptEngine::Free(pSS);
            pSS = pAlienCall;
        }
        ScriptEngine::Free(pScriptStateInfo);
        m_pScheduleEvent->m_pStoredStack = 0;
    }
    return bFreed;
}

// 0x001fca5c: ZScriptC::TerminateScript (124 bytes)
bool ZScriptC::TerminateScript() {
    bool bTerminated = true;
    ZScheduledEvent *pThread = m_pScheduleEvent;
    if (pThread) {
        bTerminated = FreeThread(static_cast<ScriptStateInfo *>(pThread->m_pStoredStack));
        if (bTerminated) {
            DeactivateFrameUpdate();
            DeactivateScheduleUpdate();
            m_lRoutCases &= ~ROUTCASE_Command;
            Remove();
        }
    }
    return bTerminated;
}

// 0x001fcad8: ZScriptC::ForkState (456 bytes)
// A forked state inherits the root state's script and state variables and gets
// its own local-variable chain: the run controller's entry, then a marker entry
// whose controller frees the fork, then the enter controller's entry. An exit
// function index of 0x7fff marks an entry that never reaches an exit; the run
// entry uses -1 instead, which is what the fork-free step tests for.
static const FUNCTIONCONTROLLER ForkStateFree_FUNCTIONCONTROLLER = {
    static_cast<float (*)(ScriptState *)>(ForkStateFree), 0, 0, 0
};
void *g_pForkStateFree = const_cast<FUNCTIONCONTROLLER *>(&ForkStateFree_FUNCTIONCONTROLLER);

ScriptState *ZScriptC::ForkState(const STATECONTROLLER *pStateController) {
    if (!pStateController) {
        return 0;
    }
    ScriptState *pRootScriptState =
        static_cast<ScriptStateInfo *>(m_pScheduleEvent->m_pStoredStack)->m_pRootScriptState;
    ScriptState *pScriptState = 0;
    const SCRIPTCREATOR *pCreator = pRootScriptState->m_pCreator;
    ScriptStateInfo *pNewScriptStateInfo =
        static_cast<ScriptStateInfo *>(ScriptEngine::Alloc(sizeof(ScriptStateInfo)));
    void *stateVariables;
    if (!pNewScriptStateInfo
        || !(pScriptState = static_cast<ScriptState *>(ScriptEngine::Alloc(sizeof(ScriptState))))
        || !(stateVariables = ScriptEngine::Alloc(pCreator->m_lStateVariablesSize))) {
        if (pScriptState) {
            ScriptEngine::Free(pScriptState);
        }
        if (pNewScriptStateInfo) {
            ScriptEngine::Free(pNewScriptStateInfo);
        }
        return 0;
    }
    pScriptState->m_pStateController = pStateController;
    pScriptState->m_pScriptVariables = pRootScriptState->m_pScriptVariables;
    pScriptState->m_pStateVariables = stateVariables;
    pScriptState->m_rThis = pRootScriptState->m_rThis;
    pScriptState->m_pCreator = pCreator;
    if (pStateController->m_lScriptLevel >= pCreator->m_pStateController->m_lScriptLevel) {
        pScriptState->m_pFunctionsVirtualTable = pStateController->m_pFunctionsVirtualTable;
    } else {
        pScriptState->m_pFunctionsVirtualTable = pCreator->m_pStateController->m_pFunctionsVirtualTable;
    }
    LocalVarEntry *pVariables = AllocRunFrame(pStateController);
    pVariables->m_lExitFunctionIndex = -1;
    pScriptState->m_pVariables = pVariables;
    pVariables->m_lFunctionIndex = 0;
    pVariables->m_pFunctionController = pScriptState->m_pStateController->m_pRun;
    if (pStateController->m_pEnter) {
        LocalVarEntry *pForkFreeVars = static_cast<LocalVarEntry *>(ScriptEngine::Alloc(sizeof(LocalVarEntry)));
        pForkFreeVars->m_pFunctionController = &ForkStateFree_FUNCTIONCONTROLLER;
        pForkFreeVars->m_lFunctionIndex = 0;
        pForkFreeVars->m_lExitFunctionIndex = LVE_EXIT_INDEX;
        LocalVarEntry *pEnterVars =
            static_cast<LocalVarEntry *>(ScriptEngine::Alloc(pStateController->m_pEnter->m_lInputSize));
        pScriptState->m_pVariables->m_pNextVariables = pForkFreeVars;
        pEnterVars->m_pPrevVariables = pForkFreeVars;
        pForkFreeVars->m_pNextVariables = pEnterVars;
        pEnterVars->m_lExitFunctionIndex = LVE_EXIT_INDEX;
        pEnterVars->m_pNextVariables = 0;
        pEnterVars->m_pFunctionController = pStateController->m_pEnter;
        pEnterVars->m_lFunctionIndex = 0;
        pForkFreeVars->m_pPrevVariables = pScriptState->m_pVariables;
        pScriptState->m_pVariables = pEnterVars;
    }
    pNewScriptStateInfo->m_pCurrentScriptState = pScriptState;
    pNewScriptStateInfo->m_pRootScriptState = pScriptState;
    ZScheduledScript *pSchedEvent = static_cast<ZScheduledScript *>(m_pScheduleEvent->Fork());
    pSchedEvent->m_pStoredStack = pNewScriptStateInfo;
    pScriptState->m_pThreadInfo = pSchedEvent;
    return pScriptState;
}

// 0x001fcca0: ScriptEngine::Sleep (48 bytes)
void ScriptEngine::Sleep(float fTime) {
    if (g_pZSC) {
        g_pZSC->Sleep(fTime);
    }
}

enum {
    IN_CAMERA_PRIORITY = 6,
    MESSAGE_MEMORY_SIZE = 0x1000,
    MESSAGE_MAX_ALLOCS = 32,
    MESSAGE_MEMORY_START = sizeof(ZOffsetAlloc) + MESSAGE_MAX_ALLOCS * sizeof(ZOffsetAlloc::ZLink)
};

// Message bodies follow their cue in the same allocation. Only the head carries the tail link.
// Keep this path in Command as in the original EE build.
static inline __attribute__((always_inline)) void QueueScriptMessage(ScriptState *pState, ZMSG msg, const void *pData) {
    int lCount = MessageCount(pState);
    if (lCount == SSF_MAXMESSAGES) {
        return;
    }
#if defined(OPENBLOOD_TARGET_PS2)
    int lBodySize = GetMessageBodySize(msg);
#else
    int lBodySize = GetNativeMessageBodySize(msg);
#endif
    if (lBodySize < 0) {
        return;
    }
    for (MessageCue *pEntry = pState->m_pMessageCue; pEntry; pEntry = pEntry->m_pNext) {
        if (pEntry->msg == msg && !memcmp(pEntry + 1, pData, lBodySize)) {
            return;
        }
    }
    MessageCue *pNew = static_cast<MessageCue *>(ScriptEngine::AllocNM(lBodySize + sizeof(MessageCue)));
    if (!pNew) {
        return;
    }
    pNew->msg = msg;
    if (lBodySize && pData) {
        memcpy(pNew + 1, pData, lBodySize);
    }
    if (pState->m_pMessageCue) {
        pState->m_pMessageCue->m_pLast->m_pNext = pNew;
        pState->m_pMessageCue->m_pLast = pNew;
    } else {
        pState->m_pMessageCue = pNew;
        pNew->m_pLast = pNew;
        pState->m_pMessageCue->m_pNext = 0;
    }
    lCount++;
    SetMessageCount(pState, lCount);
}

static inline void DeliverScriptMessage(void (*pHandler)(ScriptState *, ZMSG, void *), ScriptState *pState, ZMSG msg, void *pData) {
#if defined(OPENBLOOD_TARGET_PS2)
    pHandler(pState, msg, pData);
#else
    ScriptDeliverMessage(pHandler, pState, msg, pData);
#endif
}

// 0x001fccd0: ZScriptC::Command (832 bytes)
OBM_FN int32 ZScriptC::Command(ZMSG Msg, void *pData) {
    static int lMessageAllocatorCount = 0;
    ZScheduledScript *pFirst = static_cast<ZScheduledScript *>(m_pScheduleEvent);
    ZScheduledScript *pThread = pFirst;
    while (pThread) {
        if (pThread->m_pStoredStack) {
            ScriptState *pState = static_cast<ScriptStateInfo *>(pThread->m_pStoredStack)->m_pRootScriptState;
            g_pZSC = pThread;
            if (!(pState->m_Flags & SSF_NOMESSAGES)) {
                if (pState->m_Flags & SSF_MESSAGECUE) {
                    QueueScriptMessage(pState, Msg, pData);
                } else {
                    const SCRIPTCREATOR *pHandler = pState->m_pCreator;
                    const SCRIPTCREATOR *pPreviousHandler = pState->m_pMessageHandler;
                    bool bWasInMessage = (pState->m_Flags & SSF_INMESSAGE) != 0;
                    pState->m_Flags |= SSF_INMESSAGE;
                    pState->m_pMessageHandler = pHandler;
                    // Nested dispatch shares the outermost handler's stack allocator.
                    if (!g_pMessageAllocator) {
                        char *pMemory = static_cast<char *>(__builtin_alloca(MESSAGE_MEMORY_SIZE));
                        g_pMessageAllocator = reinterpret_cast<ZOffsetAlloc *>(pMemory);
                        ZOffsetAlloc::ZLink *pBuffer = reinterpret_cast<ZOffsetAlloc::ZLink *>(pMemory + sizeof(ZOffsetAlloc));
                        znew_placement<ZOffsetAlloc, int, int, int, ZOffsetAlloc::ZLink *>(pMemory, MESSAGE_MEMORY_START, MESSAGE_MEMORY_SIZE, MESSAGE_MAX_ALLOCS, pBuffer);
                    }
                    bool bHadAsyncCall = pState->m_pAsyncCall != 0;
                    lMessageAllocatorCount++;
                    const STATECONTROLLER *pStateController = pState->m_pStateController;
                    if (pStateController && pState->m_pVariables) {
                        bool bFrameInMessage = (pState->m_pVariables->m_lFunctionIndex & LVE_INMESSAGE) != 0;
                        pState->m_pVariables->m_lFunctionIndex |= LVE_INMESSAGE;
                        if (pStateController->ProcessMessage) {
                            DeliverScriptMessage(pStateController->ProcessMessage, pState, Msg, pData);
                        } else {
                            while (pHandler) {
                                pState->m_pMessageHandler = pHandler->m_pParentCreator;
                                if (pHandler->ProcessMessage) {
                                    DeliverScriptMessage(pHandler->ProcessMessage, pState, Msg, pData);
                                    break;
                                }
                                pHandler = pState->m_pMessageHandler;
                            }
                        }
                        if (!bFrameInMessage) {
                            pState->m_pVariables->m_lFunctionIndex &= ~LVE_INMESSAGE;
                        }
                    }
                    pState->m_pMessageHandler = pPreviousHandler;
                    if (!bWasInMessage) {
                        pState->m_Flags &= ~SSF_INMESSAGE;
                    }
                    AsyncCall_Struct *pAsyncCall = pState->m_pAsyncCall;
                    // A newly queued async call wakes the thread until the old delay can be restored.
                    if (!bHadAsyncCall && pAsyncCall) {
                        pAsyncCall->m_fStoredNextRun = pThread->m_tNextRun;
                        pThread->Sleep(0.0f);
                    }
                    lMessageAllocatorCount--;
                }
            }
        }
        if (Msg == m_msgEnterCamera && static_cast<int>(pThread->m_lPriority) > IN_CAMERA_PRIORITY) {
            pThread->SetPriority(IN_CAMERA_PRIORITY);
        }
        pThread = pThread->GetNextThread();
        if (pThread == pFirst) {
            break;
        }
    }
    if (g_pMessageAllocator && !lMessageAllocatorCount) {
        g_pMessageAllocator = 0;
    }
    g_pZSC = 0;
    return 0;
}

// 0x001fd010: ZScriptC::End (8 bytes)
void ZScriptC::End() {}

// A save game sweeps every script object once; the first object of the sweep
// resets the running object count that PostInit and the file header consume.
static bool s_bSaving = false;
static int s_lObjectSaveCount = 0;
static ZScriptC *s_pCurrentSaveGameObject = 0;

static void PrepareSave(ScriptState *pSS);

// 0x001fd018: ZScriptC::PreSaveGame (144 bytes)
void ZScriptC::PreSaveGame() {
    if (!s_bSaving) {
        s_bSaving = true;
        s_lObjectSaveCount = 0;
    }
    s_pCurrentSaveGameObject = this;
    ZScheduledEvent *pFirst = m_pScheduleEvent;
    ZScheduledEvent *pThread = pFirst;
    while (pThread) {
        PrepareSave(static_cast<ScriptStateInfo *>(pThread->m_pStoredStack)->m_pRootScriptState);
        pThread = pThread->GetNextThread();
        if (pFirst == pThread) {
            break;
        }
    }
    s_lObjectSaveCount++;
}

// 0x001fd0a8: ZScriptC::PreSave (8 bytes)
void ZScriptC::PreSave(ISerializerStream &stream) {}

static SaveRefEntry *s_pLoadEntries = 0;

static void FixupData(uint16 *pFixup, char *pBlock, bool bUndo, bool bLoading);

template <class T>
static inline void UndoBlockPointer(T *&pBlock) {
    pBlock = static_cast<T *>((*g_pSaveTable)[reinterpret_cast<uintptr>(pBlock)].m_pAddr);
}

template <class T>
static inline void LoadBlockPointer(T *&pBlock) {
    pBlock = static_cast<T *>(s_pLoadEntries[reinterpret_cast<uintptr>(pBlock)].m_pAddr);
}

// 0x001fd0b0: ZScriptC::LoadSaveGame (1532 bytes)
void ZScriptC::LoadSaveGame(ISerializerStream &stream) {
    uint32 lThreads;
    if (s_bLoading) {
        s_bLoading = false;
        uint32 lCount;
        stream.Exchange(ZToken::Void, lCount);
        s_pLoadEntries = new SaveRefEntry[lCount];
        uint32 i;
        for (i = 0; i < lCount; i++) {
            uint32 lSize;
            uint32 eSrt;
            REF lRef1;
            stream.Exchange(ZToken::Void, lSize);
            stream.Exchange(ZToken::Void, eSrt);
            stream.Exchange(ZToken::Void, lRef1);
            if (eSrt == SRT_EVENTREF) {
                s_pLoadEntries[i].m_pAddr = reinterpret_cast<void *>(lSize);
                s_pLoadEntries[i].m_lSize = 0;
                s_pLoadEntries[i].m_pExtra = reinterpret_cast<const void *>(lRef1);
            } else {
                s_pLoadEntries[i].m_pAddr = ScriptEngine::Alloc(lSize);
                s_pLoadEntries[i].m_lSize = lSize;
                s_pLoadEntries[i].m_pExtra = ScriptEngine::GetAddressInScriptCode(lRef1);
            }
            s_pLoadEntries[i].m_srt = static_cast<SaveRefType>(eSrt);
        }
        for (i = 0; i < lCount; i++) {
            SaveRefEntry &sre = s_pLoadEntries[i];
            if (sre.m_srt != SRT_EVENTREF) {
                stream.ExchangeRaw(ZToken::Void, sre.m_pAddr, sre.m_lSize);
            }
            switch (sre.m_srt) {
            case SRT_NULL:
            case SRT_DYNSTRING:
            case SRT_EVENTREF:
                break;
            case SRT_VARIABLES: {
                LocalVarEntry *pLVE = static_cast<LocalVarEntry *>(sre.m_pAddr);
                if (!pLVE) {
                    break;
                }
                pLVE->m_pFunctionController = static_cast<const FUNCTIONCONTROLLER *>(
                    ScriptEngine::GetAddressInScriptCode(reinterpret_cast<REF>(pLVE->m_pFunctionController)));
                LoadBlockPointer(pLVE->m_pNextVariables);
                LoadBlockPointer(pLVE->m_pPrevVariables);
                FixupData(static_cast<uint16 *>(const_cast<void *>(sre.m_pExtra)), reinterpret_cast<char *>(pLVE), false, true);
                break;
            }
            case SRT_SCRIPTSTATE: {
                ScriptState *pSS = static_cast<ScriptState *>(sre.m_pAddr);
                if (!pSS) {
                    break;
                }
                LoadBlockPointer(pSS->m_pAlienCall);
                LoadBlockPointer(pSS->m_pVariables);
                LoadBlockPointer(pSS->m_pStateVariables);
                LoadBlockPointer(pSS->m_pScriptVariables);
                pSS->m_pFunctionsVirtualTable =
                    ScriptEngine::GetAddressInScriptCode(reinterpret_cast<REF>(pSS->m_pFunctionsVirtualTable));
                pSS->m_pStateController = static_cast<const STATECONTROLLER *>(
                    ScriptEngine::GetAddressInScriptCode(reinterpret_cast<REF>(pSS->m_pStateController)));
                pSS->m_pNextStateController = static_cast<const STATECONTROLLER *>(
                    ScriptEngine::GetAddressInScriptCode(reinterpret_cast<REF>(pSS->m_pNextStateController)));
                pSS->m_pPreviousStateController = static_cast<const STATECONTROLLER *>(
                    ScriptEngine::GetAddressInScriptCode(reinterpret_cast<REF>(pSS->m_pPreviousStateController)));
                pSS->m_pCreator = static_cast<const SCRIPTCREATOR *>(
                    ScriptEngine::GetAddressInScriptCode(reinterpret_cast<REF>(pSS->m_pCreator)));
                LoadBlockPointer(pSS->m_pAsyncCall);
                if (pSS->m_pAsyncCall) {
                    LoadBlockPointer(pSS->m_pAsyncCallLast);
                } else {
                    pSS->m_pAsyncCallLast = 0;
                }
                LoadBlockPointer(pSS->m_pMessageCue);
                break;
            }
            case SRT_SCRIPTVARIABLES: {
                const STATECONTROLLER *pStateController = static_cast<const STATECONTROLLER *>(sre.m_pExtra);
                while (pStateController) {
                    FixupData(pStateController->m_lStringOffsets, static_cast<char *>(sre.m_pAddr), false, true);
                    pStateController = pStateController->m_pParent;
                }
                break;
            }
            case SRT_STATEVARIABLES: {
                const STATECONTROLLER *pStateController = static_cast<const STATECONTROLLER *>(sre.m_pExtra);
                while (pStateController) {
                    if (pStateController->m_lLevel < 2) {
                        break;
                    }
                    FixupData(pStateController->m_lStringOffsets, static_cast<char *>(sre.m_pAddr), false, true);
                    pStateController = pStateController->m_pParent;
                }
                break;
            }
            case SRT_ASYNCCALL_STRUCT: {
                AsyncCall_Struct *pAsync = static_cast<AsyncCall_Struct *>(sre.m_pAddr);
                if (!pAsync) {
                    break;
                }
                LoadBlockPointer(pAsync->m_pNext);
                LoadBlockPointer(pAsync->m_pLVE);
                break;
            }
            case SRT_ENTERS: {
                const STATECONTROLLER **pEnters = static_cast<const STATECONTROLLER **>(sre.m_pAddr);
                if (!pEnters) {
                    break;
                }
                for (int i = 0; i < sre.m_lSize / sizeof(const STATECONTROLLER *); i++) {
                    pEnters[i] = static_cast<const STATECONTROLLER *>(
                        ScriptEngine::GetAddressInScriptCode(reinterpret_cast<REF>(pEnters[i])));
                }
                break;
            }
            case SRT_MESSAGECUE: {
                MessageCue *pMessageCue = static_cast<MessageCue *>(sre.m_pAddr);
                if (!pMessageCue) {
                    break;
                }
                LoadBlockPointer(pMessageCue->m_pLast);
                LoadBlockPointer(pMessageCue->m_pNext);
                break;
            }
            default:
                ZDebugBreak();
                break;
            }
        }
        for (i = 1; ScriptsPtr[i]; i++) {
            const SCRIPTCREATOR *pCreator = ScriptsPtr[i];
            const SAVEGAMESTATICS *pStatics = pCreator->m_pSaveGameStatics;
            for (;; pStatics++) {
                if (pStatics->m_eType < SGST_END) {
                    if (pStatics->m_eType == SGST_RAW) {
                        stream.ExchangeRaw(ZToken::Void, pStatics->m_pAddr, pStatics->m_lSize);
                    } else {
                        ZDebugBreak();
                    }
                } else if (pStatics->m_eType == SGST_END) {
                    break;
                }
            }
        }
    }
    stream.Exchange(ZToken::Void, lThreads);
    ZScheduledScript *pSchedEvent = static_cast<ZScheduledScript *>(m_pScheduleEvent);
    for (uint32 i = 0; i < lThreads; i++) {
        REF r1;
        REF r2;
        uint32 lPriority;
        float fTimeLeft;
        stream.Exchange(ZToken::Void, r1);
        stream.Exchange(ZToken::Void, r2);
        stream.Exchange(ZToken::Void, lPriority);
        stream.Exchange(ZToken::Void, fTimeLeft);
        ScriptStateInfo *pInitialScriptStateInfo = static_cast<ScriptStateInfo *>(ScriptEngine::Alloc(sizeof(ScriptStateInfo)));
        if (!pInitialScriptStateInfo) {
            ZDebugBreak();
        }
        pInitialScriptStateInfo->m_pRootScriptState = static_cast<ScriptState *>(s_pLoadEntries[r1].m_pAddr);
        pInitialScriptStateInfo->m_pCurrentScriptState = static_cast<ScriptState *>(s_pLoadEntries[r2].m_pAddr);
        if (i) {
            pSchedEvent = pSchedEvent->Fork();
        }
        pSchedEvent->m_pStoredStack = pInitialScriptStateInfo;
        pSchedEvent->SetPriority(lPriority);
        pSchedEvent->Sleep(fTimeLeft);
        pInitialScriptStateInfo->m_pRootScriptState->m_pThreadInfo = pSchedEvent;
    }
}

static void FixupSaveTable(bool bUndo);

// 0x001fd6ac: ZScriptC::PostSave (1344 bytes)
void ZScriptC::PostSave(ISerializerStream &stream) {
    static int s_lCount = 0;
    if (s_bSaving) {
        s_lCount = 0;
        s_bSaving = false;
        FixupSaveTable(false);
        uint32 i;
        uint32 lCount = g_pSaveTable->size();
        stream.Exchange(ZToken::Void, lCount);
        for (i = 0; i < lCount; i++) {
            const SaveRefEntry &sre = (*g_pSaveTable)[i];
            uint32 eSrt = sre.m_srt;
            uint32 lSize;
            REF lRef1;
            if (eSrt == SRT_EVENTREF) {
                lSize = reinterpret_cast<uintptr>(sre.m_pAddr);
                lRef1 = reinterpret_cast<REF>(sre.m_pExtra);
            } else {
                lSize = sre.m_lSize;
                lRef1 = ScriptEngine::GetOffsetInScriptCode(sre.m_pExtra);
            }
            stream.Exchange(ZToken::Void, lSize);
            stream.Exchange(ZToken::Void, eSrt);
            stream.Exchange(ZToken::Void, lRef1);
        }
        for (i = 0; i < lCount; i++) {
            const SaveRefEntry &sre = (*g_pSaveTable)[i];
            if (sre.m_srt != SRT_EVENTREF) {
                stream.ExchangeRaw(ZToken::Void, sre.m_pAddr, sre.m_lSize);
            }
        }
        FixupSaveTable(true);
        for (i = 1; ScriptsPtr[i]; i++) {
            const SCRIPTCREATOR *pCreator = ScriptsPtr[i];
            const SAVEGAMESTATICS *pStatics = pCreator->m_pSaveGameStatics;
            for (;; pStatics++) {
                switch (pStatics->m_eType) {
                case SGST_RAW:
                    stream.ExchangeRaw(ZToken::Void, pStatics->m_pAddr, pStatics->m_lSize);
                    continue;
                case SGST_STRING:
                case SGST_THREAD:
                case SGST_STATEREF:
                case SGST_EVENTREF:
                    ZDebugBreak();
                    continue;
                case SGST_END:
                    break;
                default:
                    continue;
                }
                break;
            }
        }
    }
    uint32 lThreads = GetNrThreads();
    stream.Exchange(ZToken::Void, lThreads);
    ZScheduledScript *pZSC = static_cast<ZScheduledScript *>(m_pScheduleEvent);
    for (uint32 i = 0; i < lThreads; i++) {
        ScriptStateInfo *pScriptStateInfo = static_cast<ScriptStateInfo *>(pZSC->m_pStoredStack);
        REF r1;
        REF r2;
        uint32 lPriority;
        float fTimeLeft;
        r1 = (*g_pSavedPointersMap)[pScriptStateInfo->m_pRootScriptState];
        r2 = (*g_pSavedPointersMap)[pScriptStateInfo->m_pCurrentScriptState];
        stream.Exchange(ZToken::Void, r1);
        stream.Exchange(ZToken::Void, r2);
        fTimeLeft = pZSC->GetSleepTimeLeft();
        lPriority = pZSC->m_lPriority;
        stream.Exchange(ZToken::Void, lPriority);
        stream.Exchange(ZToken::Void, fTimeLeft);
        pZSC = pZSC->GetNextThread();
    }
    if (++s_lCount == s_lObjectSaveCount) {
        g_pSaveTable->clear();
        ISaveMemoryManager::Free(g_pSaveTable);
        g_pSaveTable = 0;
        g_pSavedPointersMap->clear();
        ISaveMemoryManager::Free(g_pSavedPointersMap);
        g_pSavedPointersMap = 0;
    }
}

// The virtual PostInit hook releases the save-table load list built by PostLoad.
// The shipped code frees that array through scalar operator delete.
// 0x001fdbec: ZScriptC::PostInit (44 bytes)
void ZScriptC::PostInit() {
    delete s_pLoadEntries;
    s_pLoadEntries = 0;
}

// The save table is built on the first save. Entry 0 is a reserved null block,
// so the first committed block always gets index 1.
static void PrepareScriptState(ScriptState *pSS);

// 0x001fdc18: PrepareSave (428 bytes)
static void PrepareSave(ScriptState *pSS) {
    if (!g_pSavedPointersMap) {
        void *pSaveTableMapMem = ISaveMemoryManager::Alloc(sizeof(SaveTableMap));
        void *pSaveTableVectorMem = ISaveMemoryManager::Alloc(sizeof(SaveTableVector));
        g_pSavedPointersMap = znew_placement<SaveTableMap>(pSaveTableMapMem);
        (*g_pSavedPointersMap)[0] = 0;
        g_pSaveTable = znew_placement<SaveTableVector>(pSaveTableVectorMem);
        g_pSaveTable->push_back(SaveRefEntry());
    }
    PrepareScriptState(pSS);
}

// The enter frame begins with the ordinary local-variable header. Its pointers
// occupy native slots in memory and hold table indices or code offsets during a save.
struct ScriptStateEnters {
    LocalVarEntry m_Header;
    const STATECONTROLLER **m_ppEnters;
    uint16 m_lEnterCount;
    uint16 m_lExitCount;
    const STATECONTROLLER *m_pTarget;
    const STATECONTROLLER *m_pPrevious;
};

#if defined(OPENBLOOD_TARGET_PS2)
#define ENTERS_WORD(member) ((unsigned int)&(((ScriptStateEnters *)0)->member) / sizeof(uintptr))
typedef char check_enters_block[(ENTERS_WORD(m_ppEnters) == FIXUP_ENTERS_BLOCK) ? 1 : -1];
typedef char check_enters_target[(ENTERS_WORD(m_pTarget) == FIXUP_ENTERS_FIRSTCODE) ? 1 : -1];
typedef char check_enters_previous[(ENTERS_WORD(m_pPrevious) == FIXUP_ENTERS_SECONDCODE) ? 1 : -1];
#undef ENTERS_WORD
#endif

static inline void RestoreController(const STATECONTROLLER *&pController) {
    pController = static_cast<const STATECONTROLLER *>(ScriptEngine::GetAddressInScriptCode(reinterpret_cast<uintptr>(pController)));
}

static inline void SaveController(const STATECONTROLLER *&pController) {
    pController = reinterpret_cast<const STATECONTROLLER *>(static_cast<uintptr>(ScriptEngine::GetOffsetInScriptCode(pController)));
}

// 0x001fddc4: FixupData (1396 bytes)
// Saving replaces pointers in place. Undo restores from the live save table,
// while loading reads from the newly allocated blocks in s_pLoadEntries.
static void FixupData(uint16 *pFixup, char *pBlock, bool bUndo, bool bLoading) {
    if (!pBlock || !pFixup) {
        return;
    }
#if defined(OPENBLOOD_TARGET_PS2)
    // The original queries the allocation size here and discards the result.
    ScriptEngine::AllocSize(pBlock);
#endif
    for (;;) {
        int lCode = *pFixup++;
        if (lCode == FIXUP_END) {
            break;
        }
        int lStart = *pFixup++;
        int lEnd = *pFixup++;
        uintptr *pSlot = reinterpret_cast<uintptr *>(pBlock + lStart);
        uintptr *pEnd = reinterpret_cast<uintptr *>(pBlock + lEnd);
        switch (lCode) {
        case FIXUP_STRINGS:
            for (; pSlot < pEnd; pSlot++) {
                if (bLoading || bUndo) {
                    if (static_cast<int32>(*pSlot) < 0) {
                        *pSlot = reinterpret_cast<uintptr>(ScriptEngine::GetAddressInScriptCode(*pSlot));
                    } else if (bLoading) {
                        *pSlot = reinterpret_cast<uintptr>(s_pLoadEntries[*pSlot].m_pAddr);
                    } else if (bUndo) {
                        *pSlot = reinterpret_cast<uintptr>((*g_pSaveTable)[*pSlot].m_pAddr);
                    }
                } else if (ScriptEngine::IsScriptCode(reinterpret_cast<void *>(*pSlot))) {
                    *pSlot = ScriptEngine::GetOffsetInScriptCode(reinterpret_cast<void *>(*pSlot));
                } else {
                    *pSlot = (*g_pSavedPointersMap)[reinterpret_cast<void *>(*pSlot)];
                }
            }
            break;
        case FIXUP_SCRIPTSTATES:
            for (; pSlot < pEnd; pSlot++) {
                if (bLoading) {
                    *pSlot = reinterpret_cast<uintptr>(s_pLoadEntries[*pSlot].m_pAddr);
                } else if (bUndo) {
                    *pSlot = reinterpret_cast<uintptr>((*g_pSaveTable)[*pSlot].m_pAddr);
                } else {
                    *pSlot = (*g_pSavedPointersMap)[reinterpret_cast<void *>(*pSlot)];
                }
            }
            break;
        case FIXUP_CODEPOINTERS:
        case FIXUP_CODEPOINTERS_ALT:
            for (; pSlot < pEnd; pSlot++) {
                if (bLoading || bUndo) {
                    *pSlot = reinterpret_cast<uintptr>(ScriptEngine::GetAddressInScriptCode(*pSlot));
                } else {
                    *pSlot = ScriptEngine::GetOffsetInScriptCode(reinterpret_cast<void *>(*pSlot));
                }
            }
            break;
        case FIXUP_ENTERS: {
            ScriptStateEnters *pEnters = reinterpret_cast<ScriptStateEnters *>(pSlot);
            if (bLoading || bUndo) {
                if (pEnters->m_ppEnters) {
                    uintptr lIndex = reinterpret_cast<uintptr>(pEnters->m_ppEnters);
                    if (bLoading) {
                        pEnters->m_ppEnters = static_cast<const STATECONTROLLER **>(s_pLoadEntries[lIndex].m_pAddr);
                    } else if (bUndo) {
                        pEnters->m_ppEnters = static_cast<const STATECONTROLLER **>((*g_pSaveTable)[lIndex].m_pAddr);
                    }
                }
                RestoreController(pEnters->m_pTarget);
                RestoreController(pEnters->m_pPrevious);
            } else {
                if (pEnters->m_ppEnters) {
                    pEnters->m_ppEnters = reinterpret_cast<const STATECONTROLLER **>(static_cast<uintptr>((*g_pSavedPointersMap)[pEnters->m_ppEnters]));
                }
                SaveController(pEnters->m_pTarget);
                SaveController(pEnters->m_pPrevious);
            }
            break;
        }
        case FIXUP_EVENTREFS:
            // An event payload is an offset inside its owner's block. m_pExtra identifies the owner.
            for (ZSC_EVENT *pEvent = reinterpret_cast<ZSC_EVENT *>(pSlot); pEvent < reinterpret_cast<ZSC_EVENT *>(pEnd); pEvent++) {
                if (!pEvent->pData) {
                    continue;
                }
                if (bLoading) {
                    const SaveRefEntry &entry = s_pLoadEntries[reinterpret_cast<uintptr>(pEvent->pData)];
                    char *pOwner = static_cast<char *>(s_pLoadEntries[reinterpret_cast<uintptr>(entry.m_pExtra)].m_pAddr);
                    pEvent->pData = pOwner + reinterpret_cast<uintptr>(entry.m_pAddr);
                } else if (bUndo) {
                    const SaveRefEntry &entry = (*g_pSaveTable)[reinterpret_cast<uintptr>(pEvent->pData)];
                    char *pOwner = static_cast<char *>((*g_pSaveTable)[reinterpret_cast<uintptr>(entry.m_pExtra)].m_pAddr);
                    pEvent->pData = pOwner + reinterpret_cast<uintptr>(entry.m_pAddr);
                } else {
                    pEvent->pData = reinterpret_cast<void *>(static_cast<uintptr>((*g_pSavedPointersMap)[pEvent->pData]));
                }
            }
            break;
        }
    }
}

// 0x001fe338: FixupSaveTable (3156 bytes)
static void FixupSaveTable(bool bUndo) {
    for (uint32 i = 0; i < g_pSaveTable->size(); i++) {
        SaveRefEntry &sre = (*g_pSaveTable)[i];
        switch (sre.m_srt) {
        case SRT_NULL:
        case SRT_DYNSTRING:
        case SRT_EVENTREF:
            break;
        case SRT_VARIABLES: {
            LocalVarEntry *pLVE = static_cast<LocalVarEntry *>(sre.m_pAddr);
            if (!bUndo) {
                pLVE->m_pFunctionController = reinterpret_cast<const FUNCTIONCONTROLLER *>(
                    ScriptEngine::GetOffsetInScriptCode(pLVE->m_pFunctionController));
                pLVE->m_pNextVariables = reinterpret_cast<LocalVarEntry *>((*g_pSavedPointersMap)[pLVE->m_pNextVariables]);
                pLVE->m_pPrevVariables = reinterpret_cast<LocalVarEntry *>((*g_pSavedPointersMap)[pLVE->m_pPrevVariables]);
                FixupData(static_cast<uint16 *>(const_cast<void *>(sre.m_pExtra)), reinterpret_cast<char *>(pLVE), false, false);
            } else {
                pLVE->m_pFunctionController = static_cast<const FUNCTIONCONTROLLER *>(
                    ScriptEngine::GetAddressInScriptCode(reinterpret_cast<REF>(pLVE->m_pFunctionController)));
                UndoBlockPointer(pLVE->m_pNextVariables);
                UndoBlockPointer(pLVE->m_pPrevVariables);
                FixupData(static_cast<uint16 *>(const_cast<void *>(sre.m_pExtra)), reinterpret_cast<char *>(pLVE), true, false);
            }
            break;
        }
        case SRT_SCRIPTSTATE: {
            ScriptState *pSS = static_cast<ScriptState *>(sre.m_pAddr);
            if (!pSS) {
                break;
            }
            if (!bUndo) {
                pSS->m_pAlienCall = reinterpret_cast<ScriptState *>((*g_pSavedPointersMap)[pSS->m_pAlienCall]);
                pSS->m_pVariables = reinterpret_cast<LocalVarEntry *>((*g_pSavedPointersMap)[pSS->m_pVariables]);
                pSS->m_pStateVariables = reinterpret_cast<void *>((*g_pSavedPointersMap)[pSS->m_pStateVariables]);
                pSS->m_pScriptVariables = reinterpret_cast<void *>((*g_pSavedPointersMap)[pSS->m_pScriptVariables]);
                pSS->m_pFunctionsVirtualTable = reinterpret_cast<const void *>(
                    ScriptEngine::GetOffsetInScriptCode(pSS->m_pFunctionsVirtualTable));
                pSS->m_pStateController = reinterpret_cast<const STATECONTROLLER *>(
                    ScriptEngine::GetOffsetInScriptCode(pSS->m_pStateController));
                pSS->m_pNextStateController = reinterpret_cast<const STATECONTROLLER *>(
                    ScriptEngine::GetOffsetInScriptCode(pSS->m_pNextStateController));
                pSS->m_pPreviousStateController = reinterpret_cast<const STATECONTROLLER *>(
                    ScriptEngine::GetOffsetInScriptCode(pSS->m_pPreviousStateController));
                pSS->m_pCreator = reinterpret_cast<const SCRIPTCREATOR *>(ScriptEngine::GetOffsetInScriptCode(pSS->m_pCreator));
                pSS->m_pAsyncCall = reinterpret_cast<AsyncCall_Struct *>((*g_pSavedPointersMap)[pSS->m_pAsyncCall]);
                if (pSS->m_pAsyncCall) {
                    pSS->m_pAsyncCallLast = reinterpret_cast<AsyncCall_Struct *>((*g_pSavedPointersMap)[pSS->m_pAsyncCallLast]);
                } else {
                    pSS->m_pAsyncCallLast = 0;
                }
                pSS->m_pMessageCue = reinterpret_cast<MessageCue *>((*g_pSavedPointersMap)[pSS->m_pMessageCue]);
            } else {
                UndoBlockPointer(pSS->m_pAlienCall);
                UndoBlockPointer(pSS->m_pVariables);
                UndoBlockPointer(pSS->m_pStateVariables);
                UndoBlockPointer(pSS->m_pScriptVariables);
                pSS->m_pFunctionsVirtualTable =
                    ScriptEngine::GetAddressInScriptCode(reinterpret_cast<REF>(pSS->m_pFunctionsVirtualTable));
                pSS->m_pStateController = static_cast<const STATECONTROLLER *>(
                    ScriptEngine::GetAddressInScriptCode(reinterpret_cast<REF>(pSS->m_pStateController)));
                pSS->m_pNextStateController = static_cast<const STATECONTROLLER *>(
                    ScriptEngine::GetAddressInScriptCode(reinterpret_cast<REF>(pSS->m_pNextStateController)));
                pSS->m_pPreviousStateController = static_cast<const STATECONTROLLER *>(
                    ScriptEngine::GetAddressInScriptCode(reinterpret_cast<REF>(pSS->m_pPreviousStateController)));
                pSS->m_pCreator = static_cast<const SCRIPTCREATOR *>(
                    ScriptEngine::GetAddressInScriptCode(reinterpret_cast<REF>(pSS->m_pCreator)));
                UndoBlockPointer(pSS->m_pAsyncCall);
                if (pSS->m_pAsyncCall) {
                    UndoBlockPointer(pSS->m_pAsyncCallLast);
                } else {
                    pSS->m_pAsyncCallLast = 0;
                }
                UndoBlockPointer(pSS->m_pMessageCue);
            }
            break;
        }
        case SRT_SCRIPTVARIABLES: {
            const STATECONTROLLER *pStateController = static_cast<const STATECONTROLLER *>(sre.m_pExtra);
            while (pStateController) {
                FixupData(pStateController->m_lStringOffsets, static_cast<char *>(sre.m_pAddr), bUndo, false);
                pStateController = pStateController->m_pParent;
            }
            break;
        }
        case SRT_STATEVARIABLES: {
            const STATECONTROLLER *pStateController = static_cast<const STATECONTROLLER *>(sre.m_pExtra);
            while (pStateController) {
                if (pStateController->m_lLevel < 2) {
                    break;
                }
                FixupData(pStateController->m_lStringOffsets, static_cast<char *>(sre.m_pAddr), bUndo, false);
                pStateController = pStateController->m_pParent;
            }
            break;
        }
        case SRT_ASYNCCALL_STRUCT: {
            AsyncCall_Struct *pAsync = static_cast<AsyncCall_Struct *>(sre.m_pAddr);
            if (!pAsync) {
                break;
            }
            if (!bUndo) {
                pAsync->m_pNext = reinterpret_cast<AsyncCall_Struct *>((*g_pSavedPointersMap)[pAsync->m_pNext]);
                pAsync->m_pLVE = reinterpret_cast<LocalVarEntry *>((*g_pSavedPointersMap)[pAsync->m_pLVE]);
            } else {
                UndoBlockPointer(pAsync->m_pNext);
                UndoBlockPointer(pAsync->m_pLVE);
            }
            break;
        }
        case SRT_ENTERS: {
            const STATECONTROLLER **pEnters = static_cast<const STATECONTROLLER **>(sre.m_pAddr);
            if (!pEnters) {
                break;
            }
            if (!bUndo) {
                for (int i = 0; i < sre.m_lSize / sizeof(const STATECONTROLLER *); i++) {
                    pEnters[i] = reinterpret_cast<const STATECONTROLLER *>(ScriptEngine::GetOffsetInScriptCode(pEnters[i]));
                }
            } else {
                for (int i = 0; i < sre.m_lSize / sizeof(const STATECONTROLLER *); i++) {
                    pEnters[i] = static_cast<const STATECONTROLLER *>(
                        ScriptEngine::GetAddressInScriptCode(reinterpret_cast<REF>(pEnters[i])));
                }
            }
            break;
        }
        case SRT_MESSAGECUE: {
            MessageCue *pMessageCue = static_cast<MessageCue *>(sre.m_pAddr);
            if (!pMessageCue) {
                break;
            }
            if (!bUndo) {
                pMessageCue->m_pLast = reinterpret_cast<MessageCue *>((*g_pSavedPointersMap)[pMessageCue->m_pLast]);
                pMessageCue->m_pNext = reinterpret_cast<MessageCue *>((*g_pSavedPointersMap)[pMessageCue->m_pNext]);
            } else {
                UndoBlockPointer(pMessageCue->m_pLast);
                UndoBlockPointer(pMessageCue->m_pNext);
            }
            break;
        }
        default:
            ZDebugBreak();
            break;
        }
    }
}

// 0x001fef8c: PrepareData (1572 bytes)
static void PrepareData(uint16 *pFixup, char *pBlock) {
    if (!pBlock || !pFixup) {
        return;
    }
    const int32 lLength = ScriptEngine::AllocSize(pBlock);
    for (;;) {
        int lCode = *pFixup++;
        if (lCode == FIXUP_END) {
            break;
        }
        int lStart = *pFixup++;
        int lEnd = *pFixup++;
        uintptr *pSlot = reinterpret_cast<uintptr *>(pBlock + lStart);
        uintptr *pEnd = reinterpret_cast<uintptr *>(pBlock + lEnd);
        switch (lCode) {
        case FIXUP_STRINGS:
            for (; pSlot < pEnd; pSlot++) {
                const char *pString = reinterpret_cast<const char *>(*pSlot);
                if (pString && !ScriptEngine::IsScriptCode(pString)) {
                    SaveRefEntry entry = { const_cast<char *>(pString), static_cast<uint32>(strlen(pString) + 1), SRT_DYNSTRING, 0 };
                    REF index = g_pSaveTable->size();
                    g_pSaveTable->push_back(entry);
                    (*g_pSavedPointersMap)[static_cast<void *>(const_cast<char *>(pString))] = index;
                }
            }
            break;
        case FIXUP_ENTERS: {
            ScriptStateEnters *pEnters = reinterpret_cast<ScriptStateEnters *>(pSlot);
            if (!pEnters->m_ppEnters) {
                return;
            }
            if (!(*g_pSavedPointersMap)[pEnters->m_ppEnters]) {
                SaveRefEntry entry = { pEnters->m_ppEnters, ScriptEngine::AllocSize(pEnters->m_ppEnters), SRT_ENTERS, 0 };
                REF index = g_pSaveTable->size();
                g_pSaveTable->push_back(entry);
                (*g_pSavedPointersMap)[reinterpret_cast<void *&>(pEnters->m_ppEnters)] = index;
            }
            break;
        }
        case FIXUP_EVENTREFS:
            for (ZSC_EVENT *pEvent = reinterpret_cast<ZSC_EVENT *>(pSlot); pEvent < reinterpret_cast<ZSC_EVENT *>(pEnd);
                pEvent++) {
                if (!pEvent->pData) {
                    continue;
                }
                intptr lOffset = static_cast<char *>(pEvent->pData) - pBlock;
                if (lOffset >= 0 && lOffset < lLength) {
                    SaveRefEntry entry = { reinterpret_cast<void *>(lOffset), 0, SRT_EVENTREF,
                        reinterpret_cast<const void *>(static_cast<uintptr>((*g_pSavedPointersMap)[pBlock])) };
                    REF index = g_pSaveTable->size();
                    g_pSaveTable->push_back(entry);
                    void *pData = pEvent->pData;
                    (*g_pSavedPointersMap)[pData] = index;
                }
            }
            break;
        case FIXUP_SCRIPTSTATES:
            for (; pSlot < pEnd; pSlot++) {
                ScriptState **ppState = reinterpret_cast<ScriptState **>(pSlot);
                if (s_pCurrentSaveGameObject->IsValidThread(*ppState)) {
                    PrepareScriptState(*ppState);
                } else {
                    *ppState = 0;
                }
            }
            break;
        }
    }
}

// 0x001ff5b0: PrepareVariables (576 bytes)
// Store each frame with its controller's fixup table before visiting either neighbour.
static void PrepareVariables(LocalVarEntry *pVars) {
    if (!pVars || (*g_pSavedPointersMap)[pVars]) {
        return;
    }
    const FUNCTIONCONTROLLER *pFC = pVars->m_pFunctionController;
    SaveRefEntry entry;
    entry.m_lSize = ScriptEngine::AllocSize(pVars);
    entry.m_srt = SRT_VARIABLES;
    entry.m_pAddr = pVars;
    entry.m_pExtra = pFC ? pFC->m_lStringOffsets : 0;
    REF index = g_pSaveTable->size();
    g_pSaveTable->push_back(entry);
    (*g_pSavedPointersMap)[pVars] = index;
    PrepareVariables(pVars->m_pNextVariables);
    PrepareVariables(pVars->m_pPrevVariables);
    if (pFC) {
        PrepareData(pFC->m_lStringOffsets, static_cast<char *>(entry.m_pAddr));
    }
}

// 0x001ff7f0: PrepareStateVariables (568 bytes)
// A state variable block is committed with its controller chain's string
// offsets; levels below two belong to the creator and are already covered.
static void PrepareStateVariables(ScriptState *pSS) {
    if (!pSS->m_pStateVariables || (*g_pSavedPointersMap)[pSS->m_pStateVariables]) {
        return;
    }
    const STATECONTROLLER *pStateController = pSS->m_pStateController;
    REF index = g_pSaveTable->size();
    SaveRefEntry entry;
    entry.m_pAddr = pSS->m_pStateVariables;
    entry.m_lSize = pSS->m_pCreator->m_lStateVariablesSize;
    entry.m_srt = SRT_STATEVARIABLES;
    entry.m_pExtra = pStateController;
    g_pSaveTable->push_back(entry);
    (*g_pSavedPointersMap)[pSS->m_pStateVariables] = index;
    while (pStateController) {
        if (pStateController->m_lLevel < 2) {
            break;
        }
        PrepareData(pStateController->m_lStringOffsets, static_cast<char *>(entry.m_pAddr));
        pStateController = pStateController->m_pParent;
    }
}

// 0x001ffa28: PrepareScriptVariables (544 bytes)
// A script variable block is shared by every state of the thread, so it is
// committed once with the string offsets of the whole creator chain.
static void PrepareScriptVariables(ScriptState *pSS) {
    if (!pSS->m_pScriptVariables || (*g_pSavedPointersMap)[pSS->m_pScriptVariables]) {
        return;
    }
    const SCRIPTCREATOR *pCreator = pSS->m_pCreator;
    const STATECONTROLLER *pStateController = pCreator->m_pStateController;
    REF index = g_pSaveTable->size();
    SaveRefEntry entry;
    entry.m_pAddr = pSS->m_pScriptVariables;
    entry.m_lSize = pCreator->m_lScriptVariablesSize;
    entry.m_srt = SRT_SCRIPTVARIABLES;
    entry.m_pExtra = pStateController;
    g_pSaveTable->push_back(entry);
    (*g_pSavedPointersMap)[pSS->m_pScriptVariables] = index;
    while (pStateController) {
        PrepareData(pStateController->m_lStringOffsets, static_cast<char *>(entry.m_pAddr));
        pStateController = pStateController->m_pParent;
    }
}

// 0x001ffc48: PrepareAsyncCall (544 bytes)
// An async call commits its own block, then the calls queued behind it and the
// local variables its controller owns.
static void PrepareAsyncCall(AsyncCall_Struct *pAsync) {
    if (!pAsync || (*g_pSavedPointersMap)[pAsync]) {
        return;
    }
    SaveRefEntry entry;
    entry.m_lSize = ScriptEngine::AllocSize(pAsync);
    entry.m_pAddr = pAsync;
    entry.m_srt = SRT_ASYNCCALL_STRUCT;
    entry.m_pExtra = 0;
    REF index = g_pSaveTable->size();
    LocalVarEntry *pVars = pAsync->m_pLVE;
    g_pSaveTable->push_back(entry);
    (*g_pSavedPointersMap)[pAsync] = index;
    PrepareAsyncCall(pAsync->m_pNext);
    PrepareVariables(pVars);
}

// 0x001ffe68: PrepareMessageCue (532 bytes)
// Each cue is a separate block. Register it before following the tail and next links.
static void PrepareMessageCue(MessageCue *pMessageCue) {
    if (!pMessageCue || (*g_pSavedPointersMap)[pMessageCue]) {
        return;
    }
    SaveRefEntry entry;
    entry.m_lSize = ScriptEngine::AllocSize(pMessageCue);
    entry.m_pAddr = pMessageCue;
    entry.m_srt = SRT_MESSAGECUE;
    entry.m_pExtra = 0;
    REF index = g_pSaveTable->size();
    g_pSaveTable->push_back(entry);
    (*g_pSavedPointersMap)[pMessageCue] = index;
    PrepareMessageCue(pMessageCue->m_pLast);
    PrepareMessageCue(pMessageCue->m_pNext);
}

// 0x0020007c: PrepareScriptState (580 bytes)
// Record the state before descending into shared or cyclic chains. A nonzero
// table index means this block has already been visited.
static void PrepareScriptState(ScriptState *pSS) {
    if (!pSS || (*g_pSavedPointersMap)[pSS]) {
        return;
    }
    REF index = g_pSaveTable->size();
    SaveRefEntry entry = { pSS, sizeof(ScriptState), SRT_SCRIPTSTATE, 0 };
    g_pSaveTable->push_back(entry);
    (*g_pSavedPointersMap)[pSS] = index;
    PrepareScriptState(pSS->m_pAlienCall);
    PrepareVariables(pSS->m_pVariables);
    PrepareAsyncCall(pSS->m_pAsyncCall);
    if (pSS->m_pAsyncCall) {
        PrepareAsyncCall(pSS->m_pAsyncCallLast);
    }
    PrepareMessageCue(pSS->m_pMessageCue);
    PrepareStateVariables(pSS);
    PrepareScriptVariables(pSS);
}

// 0x002002c0: ZScriptC::CopyData (8 bytes)
void ZScriptC::CopyData(ZEventBase *pSource) {}

// 0x002002c8: ZScriptC::FindScript (284 bytes)
// Lookup flattens path separators to underscores and folds case, so a script
// may be named by any spelling of its file name. The mangled name carries one
// argument, so the lookup is a static member rather than a method.

const SCRIPTCREATOR *ZScriptC::FindScript(const char *name) {
    if (!ScriptsPtr) {
        return 0;
    }
    int lLength = strlen(name);
    char *pFlattened = static_cast<char *>(__builtin_alloca(lLength + 1));
    int lIndex = 0;
    for (; lIndex < lLength; lIndex++) {
        char cChar = name[lIndex];
        if (cChar == '/' || cChar == '\\') {
            cChar = '_';
        }
        pFlattened[lIndex] = cChar;
    }
    pFlattened[lLength] = 0;
    for (lIndex = 1; ScriptsPtr[lIndex]; lIndex++) {
        if (!strcasecmp(pFlattened, ScriptsPtr[lIndex]->m_pName)) {
            return ScriptsPtr[lIndex];
        }
    }
    return 0;
}

// 0x002003e4: ZScriptC::CreateScript (312 bytes)
// A new thread starts from the creator's state table: the state info, the root
// state, its state and script variable blocks and the run controller's local
// variables all come out of script memory, and anything already taken is
// returned when a later block cannot be allocated.
ScriptStateInfo *ZScriptC::CreateScript(const SCRIPTCREATOR *pScriptCreator) {
    REF rThis = m_pBaseGeom->GetRef();
    void *stateVariables = 0;
    void *scriptVariables = 0;
    ScriptState *pScriptState;
    ScriptStateInfo *pScriptStateInfo = static_cast<ScriptStateInfo *>(ScriptEngine::Alloc(sizeof(ScriptStateInfo)));
    if (!pScriptStateInfo) {
        goto failInfo;
    }
    pScriptState = static_cast<ScriptState *>(ScriptEngine::Alloc(sizeof(ScriptState)));
    if (!pScriptState) {
        goto failState;
    }
    if (pScriptCreator->m_lStateVariablesSize) {
        stateVariables = ScriptEngine::Alloc(pScriptCreator->m_lStateVariablesSize);
        if (!stateVariables) {
            goto failStateVariables;
        }
    }
    if (pScriptCreator->m_lScriptVariablesSize) {
        scriptVariables = ScriptEngine::Alloc(pScriptCreator->m_lScriptVariablesSize);
        if (!scriptVariables) {
            goto failScriptVariables;
        }
    }
    pScriptState->m_pCreator = pScriptCreator;
    pScriptState->m_pScriptVariables = scriptVariables;
    pScriptState->m_pStateVariables = stateVariables;
    pScriptState->m_pAsyncCall = 0;
    pScriptState->m_rThis = rThis;
    pScriptState->m_pStateController = pScriptCreator->m_pStateController;
    pScriptState->m_pVariables = static_cast<LocalVarEntry *>(ScriptEngine::Alloc(sizeof(LocalVarEntry)));
    pScriptState->m_pFunctionsVirtualTable = pScriptCreator->m_pStateController->m_pFunctionsVirtualTable;
    if (!pScriptState->m_pVariables) {
        goto failVariables;
    }
    pScriptState->m_Flags = SSF_INITIAL;
    memset(pScriptState->m_pVariables, 0, sizeof(LocalVarEntry));
    pScriptStateInfo->m_pRootScriptState = pScriptState;
    pScriptStateInfo->m_pCurrentScriptState = pScriptState;
    return pScriptStateInfo;

failVariables:
    ScriptEngine::Free(scriptVariables);
failScriptVariables:
    ScriptEngine::Free(stateVariables);
failStateVariables:
    ScriptEngine::Free(pScriptState);
failState:
    ScriptEngine::Free(pScriptStateInfo);
failInfo:
    return 0;
}

// 0x0020051c: ZScriptC::GetRootScriptState (32 bytes)
ScriptState *ZScriptC::GetRootScriptState() {
    ScriptState *pRootState = 0;
    if (m_pScheduleEvent) {
        ScriptStateInfo *pInfo = static_cast<ScriptStateInfo *>(m_pScheduleEvent->m_pStoredStack);
        if (pInfo) {
            pRootState = pInfo->m_pRootScriptState;
        }
    }
    return pRootState;
}

// 0x0020053c: ScriptSendCommand (572 bytes)
// Every event attached to the geom's control-routine list is a script object;
// only the ones whose event name is "ScriptC" receive the command.

void ScriptSendCommand(ZGEOM *pGeom, ZMSG msg, void *pData) {
#if !defined(OPENBLOOD_TARGET_PS2)
    // A geom without extra data has no event list at all. The expression below
    // is a pointer to its offset, which is never null, so the original relies on
    // every command target owning events; natively a bad REF from a script (or a
    // corrupted payload) must not take the process down.
    if (!pGeom->pExData) {
        return;
    }
#endif
    if (&pGeom->pExData->_Events) {
        ZGeomEventListBuffers::ValueRun Run;
        pGeom->pExData->_Events.InitValueRun(Run);
        REF Ref = pGeom->pExData->_Events.GetValueFromValueRun(Run);
        while (Run.m_bFin != true) {
            ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(Ref);
            if (pEvent) {
                if (pEvent->EventName() && !strcmp(pEvent->EventName(), "ScriptC")) {
                    pEvent->Command(msg, pData);
                }
            }
            pGeom->pExData->_Events.NextValueRun(Run);
            Run.m_bRunRemove = false;
            Ref = pGeom->pExData->_Events.GetValueFromValueRun(Run);
        }
    }
}

// 0x00200778: ScriptEngine::TerminateThread (28 bytes)
void ScriptEngine::TerminateThread(ScriptState *pSS) {
    if (pSS) {
        pSS->m_Flags |= SSF_TERMINATED;
    }
}

// 0x00200794: ScriptEngine::GetPriority (36 bytes)
int ScriptEngine::GetPriority(ScriptState *pSS) {
    int lPriority = 0;
    if (pSS) {
        ZScheduledScript *pThread = pSS->m_pThreadInfo;
        if (pThread) {
            lPriority = pThread->m_lPriority;
        }
    }
    return lPriority;
}

// 0x002007b8: ScriptEngine::SetPriority (60 bytes)
void ScriptEngine::SetPriority(ScriptState *pSS, int lPriority) {
    if (pSS) {
        ZScheduledScript *pThread = pSS->m_pThreadInfo;
        if (pThread) {
            if (lPriority > 15) {
                lPriority = 15;
            }
            pThread->SetPriority(lPriority);
        }
    }
}

// 0x002007f4: ScriptEngine::ResumeThread (52 bytes)
void ScriptEngine::ResumeThread(ScriptState *pSS) {
    if (pSS) {
        ZScheduledScript *pThread = pSS->m_pThreadInfo;
        if (pThread) {
            pThread->Sleep(SCHEDULE_RUN_NOW);
        }
    }
}

// 0x00200828: ScriptEngine::StopThread (60 bytes)
void ScriptEngine::StopThread(ScriptState *pSS) {
    if (pSS) {
        ZScheduledScript *pThread = pSS->m_pThreadInfo;
        if (pThread) {
            pThread->Sleep(SCHEDULE_STOPPED);
        }
    }
}

// The first script event on the geom whose creator chain names the wanted
// script type decides the answer; its event reference is what callers keep.
bool strscriptccmp(const char *s1, const char *s2);

// 0x00200864: ScriptEngine::FindScriptStateByRef (580 bytes)
REF ScriptEngine::FindScriptStateByRef(REF GeomRef, const char *pScriptType) {
    ZGEOM *pGeom = ZGEOM::RefToPtr(GeomRef);
    if (pGeom && pGeom->ChkEvents()) {
        if (&pGeom->pExData->_Events) {
            ZGeomEventListBuffers::ValueRun RRun;
            pGeom->pExData->_Events.InitValueRun(RRun);
            REF Ref = pGeom->pExData->_Events.GetValueFromValueRun(RRun);
            while (RRun.m_bFin != true) {
                ZScriptC *pScript = static_cast<ZScriptC *>(ZEventBuffer::Instance().ConvEventRefToPtr(Ref));
                if (pScript) {
                    if (pScript->EventName() && !strcmp(pScript->EventName(), "ScriptC")) {
                        ScriptState *pSS = pScript->GetRootScriptState();
                        if (pSS) {
                            const SCRIPTCREATOR *pSC = pSS->m_pCreator;
                            while (pSC) {
                                if (strscriptccmp(pSC->m_pName, pScriptType)) {
                                    return pScript->m_Ref;
                                }
                                pSC = pSC->m_pParentCreator;
                            }
                        }
                    }
                }
                pGeom->pExData->_Events.NextValueRun(RRun);
                RRun.m_bRunRemove = false;
                Ref = pGeom->pExData->_Events.GetValueFromValueRun(RRun);
            }
        }
    }
    return 0;
}

// 0x00200aa8: ScriptEngine::GetAlienScriptState (64 bytes)
ScriptState *ScriptEngine::GetAlienScriptState(REF rAlien) {
    if (rAlien) {
        ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(rAlien);
        if (pEvent) {
            return static_cast<ZScriptC *>(pEvent)->GetRootScriptState();
        }
    }
    return 0;
}

// 0x00200ae8: ScriptEngine::GetAlienVirtualTableEntry (68 bytes)
// Script bytecode reaches an alien state's function-controller table by byte
// offset, so the offset is applied to the table bytes before the entry is read.
const FUNCTIONCONTROLLER *ScriptEngine::GetAlienVirtualTableEntry(REF rAlien, int lOffset) {
    ScriptState *pState = GetAlienScriptState(rAlien);
    if (pState) {
        const void *pVirtualTable = pState->m_pFunctionsVirtualTable;
        if (pVirtualTable) {
            return *reinterpret_cast<const FUNCTIONCONTROLLER *const *>(
                static_cast<const char *>(pVirtualTable) + lOffset);
        }
    }
    return 0;
}

// 0x00200b2c: ScriptEngine::GetRootScriptStateRef (12 bytes)
REF ScriptEngine::GetRootScriptStateRef() {
    return s_CurrentRootScriptCRef;
}

// 0x00200b38: ScriptEngine::SendCommand (116 bytes)
void ScriptEngine::SendCommand(REF Ref, ZMSG msg, void *pData, REF rCaller) {
    ZGEOM *pTarget = ZGEOM::RefToPtr(Ref);
    ZGEOM *pCaller = ZGEOM::RefToPtr(rCaller);
    if (pTarget) {
        pTarget->SendCommand(msg, pData, pCaller);
    }
}

// 0x00200bac: ScriptEngine::SendScriptCommand (552 bytes)
// The command reaches every script event on the target geom's control-routine
// list. The caller reference is resolved but a script event command carries no
// caller argument, so only the lookup side effect remains.
void ScriptEngine::SendScriptCommand(REF Ref, ZMSG msg, void *pData, REF rCaller) {
    if (Ref) {
        ZGEOM *pGeom = ZGEOM::RefToPtr(Ref);
#if !defined(OPENBLOOD_TARGET_PS2)
        if (pGeom && !pGeom->pExData) {
            return;
        }
#endif
        if (pGeom) {
            ZGEOM::RefToPtr(rCaller);
            if (&pGeom->pExData->_Events) {
                ZGeomEventListBuffers::ValueRun RRun;
                pGeom->pExData->_Events.InitValueRun(RRun);
                REF R = pGeom->pExData->_Events.GetValueFromValueRun(RRun);
                while (RRun.m_bFin != true) {
                    ZEventBase *pEvent = ZEventBuffer::Instance().ConvEventRefToPtr(R);
                    if (pEvent) {
                        if (pEvent->EventName() && !strcmp(pEvent->EventName(), "ScriptC")) {
                            pEvent->Command(msg, pData);
                        }
                    }
                    pGeom->pExData->_Events.NextValueRun(RRun);
                    RRun.m_bRunRemove = false;
                    R = pGeom->pExData->_Events.GetValueFromValueRun(RRun);
                }
            }
        }
    }
}

// 0x0044a9d4: std::_Rb_tree<zstring, std::pair<zstring const, char const*>, std::_Select1st<std::pair<zstring const, char const*> >, std::less<zstring>, std::allocator<std::pair<zstring const, char const*> > >::insert_unique (1316 bytes)

// 0x0044aef8: znew_placement<ZOffsetAlloc, int, int, int, ZOffsetAlloc::ZLink*> (48 bytes)
template <class T, class T0, class T1, class T2, class T3>
T *znew_placement(void *p, T0 p0, T1 p1, T2 p2, T3 p4) {
    return new (p) T(p0, p1, p2, p4);
}

template ZOffsetAlloc *znew_placement<ZOffsetAlloc, int, int, int, ZOffsetAlloc::ZLink *>(
    void *, int, int, int, ZOffsetAlloc::ZLink *);

// 0x0044af28: std::_Rb_tree<void*, std::pair<void* const, unsigned int>, std::_Select1st<std::pair<void* const, unsigned int> >, std::less<void*>, PrivateAllocator<std::pair<void const*, unsigned int>, ISaveMemoryManager> >::insert_unique (692 bytes)

// 0x0044b1dc: std::_Rb_tree<void*, std::pair<void* const, unsigned int>, std::_Select1st<std::pair<void* const, unsigned int> >, std::less<void*>, PrivateAllocator<std::pair<void const*, unsigned int>, ISaveMemoryManager> >::_M_erase (116 bytes)

// 0x0044b250: znew_placement<std::map<void*, unsigned int, std::less<void*>, PrivateAllocator<std::pair<void const*, unsigned int>, ISaveMemoryManager> > > (112 bytes)
template SaveTableMap *znew_placement<SaveTableMap>(void *);

// 0x0044b2c0: znew_placement<std::vector<SaveRefEntry, PrivateAllocator<SaveRefEntry, ISaveMemoryManager> > > (40 bytes)
template SaveTableVector *znew_placement<SaveTableVector>(void *);

// 0x0044b2e8: std::vector<SaveRefEntry, PrivateAllocator<SaveRefEntry, ISaveMemoryManager> >::_M_insert_overflow (556 bytes)

// 0x0044b514: std::_Rb_tree<zstring, std::pair<zstring const, char const*>, std::_Select1st<std::pair<zstring const, char const*> >, std::less<zstring>, std::allocator<std::pair<zstring const, char const*> > >::insert_unique (464 bytes)

// 0x0044b6e4: std::_Rb_tree<zstring, std::pair<zstring const, char const*>, std::_Select1st<std::pair<zstring const, char const*> >, std::less<zstring>, std::allocator<std::pair<zstring const, char const*> > >::_M_insert (408 bytes)

// 0x0044b87c: std::_Rb_tree<void*, std::pair<void* const, unsigned int>, std::_Select1st<std::pair<void* const, unsigned int> >, std::less<void*>, PrivateAllocator<std::pair<void const*, unsigned int>, ISaveMemoryManager> >::insert_unique (296 bytes)

// 0x0044b9a4: std::_Rb_tree<void*, std::pair<void* const, unsigned int>, std::_Select1st<std::pair<void* const, unsigned int> >, std::less<void*>, PrivateAllocator<std::pair<void const*, unsigned int>, ISaveMemoryManager> >::_M_insert (340 bytes)

// 0x0044baf8: ZScriptC::GetProperties (12 bytes)
const ZPropertyInfo &ZScriptC::GetProperties() const {
    return Info;
}

// 0x0044bb04: std::allocator<std::_Rb_tree_node<std::pair<zstring const, char const*> > >::deallocate (40 bytes)
// Debug signature: void std::allocator<std::_Rb_tree_node<std::pair<zstring const, char const*> > >::deallocate(/* a0 4 */ const allocator<std::_Rb_tree_node<std::pair<const zstring, const char*> > > *this, /* a1 5 */ _Rb_tree_node<std::pair<const zstring, const char*> > *__p, /* a2 6 */ size_t __n)
INCLUDE_ASM("asm/nonmatchings/engine/eventsbase/scriptc/0044bb04.s", ob_0044bb04);

// 0x0044bb2c: std::_Rb_tree<zstring, std::pair<zstring const, char const*>, std::_Select1st<std::pair<zstring const, char const*> >, std::less<zstring>, std::allocator<std::pair<zstring const, char const*> > >::clear (80 bytes)
// Debug signature: void std::_Rb_tree<zstring, std::pair<zstring const, char const*>, std::_Select1st<std::pair<zstring const, char const*> >, std::less<zstring>, std::allocator<std::pair<zstring const, char const*> > >::clear(/* s0 16 */ const _Rb_tree<zstring,std::pair<const zstring, const char*>,std::_Select1st<std::pair<const zstring, const char*> >,std::less<zstring>,std::allocator<std::pair<const zstring, const char*> > > *this)
INCLUDE_ASM("asm/nonmatchings/engine/eventsbase/scriptc/0044bb2c.s", ob_0044bb2c);

// 0x0044bb7c: std::_Rb_tree<zstring, std::pair<zstring const, char const*>, std::_Select1st<std::pair<zstring const, char const*> >, std::less<zstring>, std::allocator<std::pair<zstring const, char const*> > >::_M_lower_bound (184 bytes)

// 0x0044bc34: std::_Rb_tree<void*, std::pair<void* const, unsigned int>, std::_Select1st<std::pair<void* const, unsigned int> >, std::less<void*>, PrivateAllocator<std::pair<void const*, unsigned int>, ISaveMemoryManager> >::_M_lower_bound (68 bytes)

// 0x0044bc78: strscriptccmp (88 bytes)
// Script names compare with case folded and a dot read as a path separator, so
// "Scripts/Foo.SC" and "scripts_foo_sc" name the same script. The walk stops at
// the end of the first name, which makes a prefix comparison count as a match.
bool strscriptccmp(const char *s1, const char *s2) {
    const char cFoldedDot = '.' & ~0x20;
    for (int p = 0;; p++) {
        char c1 = s1[p];
        if (!c1) {
            return true;
        }
        char c2 = s2[p] & ~0x20;
        c1 &= ~0x20;
        if (c1 == cFoldedDot) {
            c1 = '_';
        }
        if (c2 == cFoldedDot) {
            c2 = '_';
        }
        if (c1 != c2) {
            return false;
        }
    }
}

// 0x0044bcd0: std::_Rb_tree<zstring, std::pair<zstring const, char const*>, std::_Select1st<std::pair<zstring const, char const*> >, std::less<zstring>, std::allocator<std::pair<zstring const, char const*> > >::_M_erase (108 bytes)
// Debug signature: void std::_Rb_tree<zstring, std::pair<zstring const, char const*>, std::_Select1st<std::pair<zstring const, char const*> >, std::less<zstring>, std::allocator<std::pair<zstring const, char const*> > >::_M_erase(/* t7 15 */ const _Rb_tree<zstring,std::pair<const zstring, const char*>,std::_Select1st<std::pair<const zstring, const char*> >,std::less<zstring>,std::allocator<std::pair<const zstring, const char*> > > *this, /* a0 4 */ _Rb_tree_node<std::pair<const zstring, const char*> > *__x)
INCLUDE_ASM("asm/nonmatchings/engine/eventsbase/scriptc/0044bcd0.s", ob_0044bcd0);

// 0x0044bd3c: PrivateAllocator<SaveRefEntry, ISaveMemoryManager>::deallocate (48 bytes)
template void PrivateAllocator<SaveRefEntry, ISaveMemoryManager>::deallocate(SaveRefEntry *__p,
    unsigned int __n) const;

// 0x0044bd6c: ZFactoryProducer<ZScriptC>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZScriptC>::Create(ZROUTCLASSINFO &);

