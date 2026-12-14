#include "hitman3/gui/mcprogressps2.h"
#include "engine/serializerlib/_ps2/filestreamps2.h"

// The PS2 draws the memory card progress bar from a GS vblank callback while
// a save blocks the game loop. Saves to the user folder take no visible time,
// so the port only resets the byte counters the bar reads, as the PS2 does.

void SaveProgress_Init(int, bool, float)
{
    ZMCInputStream::m_lTotalRead = 0;
    ZMCOutputStream::m_lTotalWritten = 0;
}

void SaveProgress_End() {}
