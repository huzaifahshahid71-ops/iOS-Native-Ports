#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCLOC_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCLOC_H

// The PC version's text in a PS2 scene's localisation table (.LOC).
//
// Both releases are English and have the same keys, but the PC corrected a
// few strings and added PC-only ones (docs/development/port/pc-assets.md,
// "Text and languages", lists all 14 differing keys and how each is
// classified). PcLocMerge keeps the disc's table and changes it key by key:
//
// - PCLOC_CORRECTIONS: the strings the PC corrects take the PC text
//   (PcLocCorrectionKey lists them). Only the text changes; the mask, the
//   sound id and the trailing word stay the disc's, so voice lines still
//   name the disc's .SND. How the murder article's template is taken is
//   EPcLocTemplate.
// - PCLOC_INTERFACE_KEYS: the PC-only strings under
//   AllLevels/Interface/Mouse, AllLevels/Interface/KeyConfiguration and
//   AllLevels/Interface/Options (the mouse buttons, the PC's extra key names,
//   the Sound menu's EAX and the PC's other option names) are added. No PS2
//   code reads them; they are there for port features that name PC controls
//   and for the PC menu elements the port keeps.
//
// A key whose disc or PC entry is missing, or is not a plain string, is left
// as the disc has it. The result is a complete table in the disc's layout
// (docs/internals/formats/loc.md), every offset recomputed.
//
// No globals, no SDL; deterministic.

#include "openblood/engine_types.h"
#include <stddef.h>

enum {
    PCLOC_CORRECTIONS = 1,
    PCLOC_INTERFACE_KEYS = 2
};

// How NewsPaper/Texts/NewsPaperTextStats_Murder is taken. Both PC forms
// render correctly with the disc's fonts (pc-assets.md, "Text and
// languages", has the captures); the port takes the PC's.
enum EPcLocTemplate {
    // The PC's text as it is: the was/were logic, LinesInArticle 83 and a
    // <kerning -40> headline.
    PCLOC_TEMPLATE_PC = 0,
    // The PC's text with the disc's layout values: LinesInArticle 85 and no
    // <kerning -40> around the headline.
    PCLOC_TEMPLATE_LOGIC = 1,
    // The disc's text.
    PCLOC_TEMPLATE_DISC = 2
};

struct SPcLocReport {
    uint32 lReplaced;      // strings that took the PC text
    uint32 lAdded;         // PC-only strings added
    uint32 lCorrections;   // bit i: PcLocCorrectionKey(i) took the PC text
    char szError[128];     // why PcLocMerge returned false
};

// The keys PCLOC_CORRECTIONS takes, 0 past the last.
const char *PcLocCorrectionKey(uint32 lIndex);

// Builds a malloc'd table from the disc's and the PC's tables of the same
// scene. Returns false, with ppOut unset, when either does not parse or the
// result would not fit the layout. pReport may be 0.
bool PcLocMerge(const uint8 *pDisc, size_t lDiscSize, const uint8 *pPc, size_t lPcSize, uint32 lFlags, EPcLocTemplate eTemplate,
    uint8 **ppOut, size_t *plOut, SPcLocReport *pReport);

// The text of a key in a table, as ResourceCollection::Lookup and
// Resource::GetText find it, or 0. For tests and logs.
const char *PcLocText(const uint8 *pData, size_t lSize, const char *pszKey);

#endif
