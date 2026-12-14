// The script list interface's port behaviour. Kept out of the game source
// (port/overrides.json, docs/development/port/overrides.md).
//
// Zlist__Getref passes the script's index to REFTAB::GetRefNr, which returns 0
// for an index at or past the end but does not test a negative one: it reads
// the REF-sized word that far before the block's first entry, inside the
// block header (TabBlk) or the allocation before it. M06's socializing
// tourists (M06_M06_Socializingtourist.c, WalkToSpotState and the spot walks)
// ask for entry `spot - base` (lines 2109 and 2550), which is negative when
// the spot number is below the list's base. On the PS2 that read returns the header's uninitialised _Pad
// word or a neighbour's; in the 64-bit port the TabBlk header and the REFs are
// eight bytes wide, so it returns a value that is no REF a script can hold, and
// the thunk aborted the game ("Zlist__Getref: REF does not fit a script's
// 32-bit REF", seen once in M06 at frame 1). The port returns 0, the value the
// function gives for a missing list or an index past the end, which the
// tourist script already handles as "no spot".

#include "engine/ScriptInterfaces/list.si.h"
#include "engine/geomsbase/zlist.h"
#include "engine/zstdlib/reftab.h"

// Port copy of Zlist__Getref (src/engine/ScriptInterfaces/list.si.cpp, 0x0026b040).
REF Zlist__Getref(REF Ref, int iNr)
{
    ZLIST *pList = GetZLIST(Ref);
    if (!pList)
        return 0;
    pList->m_pZList->Count();
    if (iNr < 0)
        return 0;
    return pList->m_pZList->GetRefNr(iNr);
}
