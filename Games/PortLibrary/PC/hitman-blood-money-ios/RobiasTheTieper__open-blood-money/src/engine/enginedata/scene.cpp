#include "engine/enginedata/scene.h"

// 0x0014e318: ZScene::ZScene (152 bytes)
ZScene::ZScene() {
    m_Changing = false;
    m_Loaded = false;
    m_SceneName[0] = 0;
    _pBigFiles = 0;
    _pRoot = 0;
    _rEnvionmentRef = 0;
    _pDisplayRouts = 0;
    _pClassFirst = 0;
    _pClassLast = 0;
    _pSceneCom = 0;
    _FrameTime = 0;
    _PreFrameTime = 0;
    _ActTime = 0;
    _pInputActions = 0;
    _pAllGroupsMMChk = 0;
    _pStaticBuffer = 0;
    _lStaticBufferLength = 0;
    _pPackedAnims = 0;
    _lPackedAnimsLength = 0;
    _pGeomBuffer = 0;
    _lLockMinMax = 0;
    _pPackedTreeData = 0;
    _pFrameUpdateList = 0;
    m_WordTable = 0;
}

// 0x0014e3b0: ZScene::Load (92 bytes)
void ZScene::Load(const char *scene_name) {
    m_Changing = true;
    char *t = m_SceneName;
    while (*scene_name) {
        if (*scene_name == '/')
            *t = '\\';
        else
            *t = *scene_name;
        scene_name++;
        t++;
    }
    *t = 0;
}

// 0x0014e40c: ZScene::LoadDoneNotify (20 bytes)
void ZScene::LoadDoneNotify(char *word_table) {
    m_WordTable = word_table;
    m_Loaded = true;
    m_Changing = false;
}

// 0x0014e420: ZScene::Unload (16 bytes)
void ZScene::Unload() {
    m_Changing = m_Loaded;
    m_SceneName[0] = 0;
}

// 0x0014e430: ZScene::UnloadDoneNotify (52 bytes)
void ZScene::UnloadDoneNotify() {
    m_Changing = false;
    m_Loaded = false;
    operator delete(m_WordTable);
    m_WordTable = 0;
}

