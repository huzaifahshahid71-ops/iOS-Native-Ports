#ifndef OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_SCENE_H
#define OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_SCENE_H

#include "openblood/engine_types.h"

struct LINKREFTAB;
class ZROOM;
struct REFTAB;
class ZGEOMCLASSINFO;
class CCom;
struct ZInputActions;
struct MMCHK;
struct CHUNKFILE;
class ZGeomBuffer;
class ZEventList;

enum EToDo {
    TODO_Nothing = 0,
    TODO_Unload = 1,
    TODO_Load = 2,
    TODO_UnloadAndLoad = 3
};

class ZScene {
public:
    ZScene();
    void Load(const char *scene_name);
    void LoadDoneNotify(char *word_table);
    void Unload();
    void UnloadDoneNotify();
    EToDo GetToDo() const;
    const char *GetSceneName() const { return m_SceneName; }

    bool m_Changing;                // 0x000
    bool m_Loaded;                  // 0x001
    char m_SceneName[260];          // 0x002
    unsigned char unknown_106[0x02];
    LINKREFTAB *_pBigFiles;         // 0x108
    ZROOM *_pRoot;                  // 0x10c
    REF _rEnvionmentRef;            // 0x110
    REFTAB *_pDisplayRouts;         // 0x114
    ZGEOMCLASSINFO *_pClassFirst;   // 0x118
    ZGEOMCLASSINFO *_pClassLast;    // 0x11c
    CCom *_pSceneCom;               // 0x120
    TIMETYPE _FrameTime;            // 0x124
    TIMETYPE _PreFrameTime;         // 0x128
    TIMETYPE _ActTime;              // 0x12c
    ZInputActions *_pInputActions;  // 0x130
    MMCHK *_pAllGroupsMMChk;        // 0x134
    char *_pStaticBuffer;           // 0x138
    uint32 _lStaticBufferLength;    // 0x13c
    CHUNKFILE *_pPackedAnims;       // 0x140
    uint32 _lPackedAnimsLength;     // 0x144
    ZGeomBuffer *_pGeomBuffer;      // 0x148
    uint32 _lLockMinMax;            // 0x14c
    void *_pPackedTreeData;         // 0x150
    ZEventList *_pFrameUpdateList;  // 0x154
    char *m_WordTable;              // 0x158
};

typedef char check_zscene_size[(sizeof(void *) != 4 || (sizeof(ZScene) == 0x15c)) ? 1 : -1];

#endif
