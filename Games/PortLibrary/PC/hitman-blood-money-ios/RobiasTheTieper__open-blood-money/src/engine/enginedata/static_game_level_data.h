#ifndef OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_STATIC_GAME_LEVEL_DATA_H
#define OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_STATIC_GAME_LEVEL_DATA_H

struct SStaticGameLevelDataBlock;

class ZStaticGameLevelData {
public:
    ZStaticGameLevelData();
    ~ZStaticGameLevelData();
    static void Create();
    void Destroy();
    static ZStaticGameLevelData *Instance();
    void Load(const void *pStaticGameData);

private:
    static ZStaticGameLevelData *m_Instance;
    const SStaticGameLevelDataBlock *m_pFirstDataBlock; // 0x00
};

typedef char check_staticgameleveldata_size[(sizeof(void *) != 4 || (sizeof(ZStaticGameLevelData) == 4)) ? 1 : -1];
typedef char check_staticgameleveldata_align[(sizeof(void *) != 4 || (__alignof__(ZStaticGameLevelData) == 4)) ? 1 : -1];

#endif
