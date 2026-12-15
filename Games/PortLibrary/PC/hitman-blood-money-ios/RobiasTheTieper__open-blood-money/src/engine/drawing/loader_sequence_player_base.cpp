#include "engine/drawing/loader_sequence_player_base.h"
#include "engine/system/debugbreak.h"

ZLoader_Sequence_Player_Base *(*ZLoader_Sequence_Player::m_pCreate_Func)() = 0;

ZLoader_Sequence_Player_Base *ZLoader_Sequence_Player::m_pLoader_Sequence_Player = 0;

// 0x0013fc28: ZLoader_Sequence_Player::Begin (60 bytes)
void ZLoader_Sequence_Player::Begin() {
    Create();
    if (m_pLoader_Sequence_Player) {
        m_pLoader_Sequence_Player->Start();
    }
}

// 0x0013fc64: ZLoader_Sequence_Player::End (52 bytes)
void ZLoader_Sequence_Player::End() {
    if (m_pLoader_Sequence_Player) {
        m_pLoader_Sequence_Player->Finish();
    }
}

// 0x0013fc98: ZLoader_Sequence_Player::Set_Progress (52 bytes)
void ZLoader_Sequence_Player::Set_Progress(float fProgress) {
    if (m_pLoader_Sequence_Player) {
        m_pLoader_Sequence_Player->Progress(fProgress);
    }
}

// 0x0013fccc: ZLoader_Sequence_Player::Create (72 bytes)
void ZLoader_Sequence_Player::Create() {
    if (!m_pLoader_Sequence_Player && m_pCreate_Func) {
        m_pLoader_Sequence_Player = m_pCreate_Func();
    }
}

// 0x0013fd14: ZLoader_Sequence_Player_Base::~ZLoader_Sequence_Player_Base (24 bytes)
ZLoader_Sequence_Player_Base::~ZLoader_Sequence_Player_Base() {
    ZDebugBreak();
}

