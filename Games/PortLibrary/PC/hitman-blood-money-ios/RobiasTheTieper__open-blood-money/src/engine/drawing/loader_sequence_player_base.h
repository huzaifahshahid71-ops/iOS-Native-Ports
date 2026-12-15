#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_LOADER_SEQUENCE_PLAYER_BASE_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_LOADER_SEQUENCE_PLAYER_BASE_H

class ZLoader_Sequence_Player_Base {
public:
    virtual ~ZLoader_Sequence_Player_Base();
    virtual void Start() = 0;
    virtual void Finish() = 0;
    virtual void Progress(float fProgress) = 0;
    virtual void Disable_Render() = 0;
    virtual void Enable_Render() = 0;
};

class ZLoader_Sequence_Player {
public:
    static void Begin();
    static void End();
    static void Set_Progress(float fProgress);
    static void Disable_Render();
    static void Enable_Render();
    static ZLoader_Sequence_Player_Base *(*m_pCreate_Func)();
    static ZLoader_Sequence_Player_Base *m_pLoader_Sequence_Player;

private:
    static void Create();
};

#endif
