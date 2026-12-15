// The game data's port behaviour: button prompts name keys while the keyboard and mouse
// are in use, and the buttons of a non-PlayStation pad.
// Kept out of the game source (port/overrides.json, docs/development/port/overrides.md).
#include "engine/enginedata/gamedata.h"
#include "engine/drawing/renderbase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "common/zstl/zstlstring.h"
#include "engine/animation/animation.h"
#include "engine/system/actions_new.h"
#include "engine/audio/sounddefowner.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/boids/boidsystem/boidsystem.h"
#include "engine/geomsextend/zlnkwhands.h"
#include "engine/geomsextend/zplayer.h"
#include "engine/globals/globals.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/system/debugbreak.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/gamestats.h"
#include "engine/system/sysinput.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zstring.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "openblood/crt.h"
#include "engine/system/_sdl/inputportsdl.h"
#include "hitman3/gui/_sdl/menuportsdl.h"
#include "engine/zstdlib/ccom.h"
#include "engine/system/_sdl/portoverride.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include "engine/system/_sdl/settingssdl.h"

// The copied game code below switches on enums without every value, as the game does.
#pragma GCC diagnostic ignored "-Wswitch"

// The prompt glyphs of the game's font (src/engine/enginedata/gamedata.cpp).
enum EPadIconGlyph {
    GLYPH_BULLET_SQUARE = 0xE008,
    GLYPH_CROSS = 0xE007,
    GLYPH_CIRCLE = 0xE004,
    GLYPH_SQUARE = 0xE005,
    GLYPH_TRIANGLE = 0xE006,
    GLYPH_START = 0xE009,
    // The bullet of the PC fonts, which have no U+E008.
    GLYPH_PC_BULLET = 0x2022
};

// Port copy of ZGameData::GetIcon (src/engine/enginedata/gamedata.cpp, 0x0014adb0).
const char *ZGameData::GetIcon(const char *pszIcon, bool bUpperCase)
{
    // On PC without a controller, menu button texts ("ACCEPT {ZW_SELECT4}",
    // "BACK {ZW_CANCEL}", "{ZW_CANCEL} CANCEL") strip their {ZW_*} tags
    // (PC 0x00463b30), leaving clean clickable labels like "ACCEPT", "BACK", "CANCEL".
    // Prompt strings passed with bUpperCase=true (such as the newspaper's
    // "PRESS {ZW_SELECT} TO CONTINUE") keep a visible key label instead.
    if (!bUpperCase && PcDataActive() && Settings().lVersion == GAME_VERSION_PC && InputKeyboardPrompts() &&
        pszIcon && strncmp(pszIcon, "ZW_", 3) == 0)
        return "";
    if (bUpperCase && InputKeyboardPrompts() && pszIcon && strcmp(pszIcon, "ZW_SELECT") == 0) {
        if (const char *pszContinue = InputPromptKeyText("StatContinue"))
            return pszContinue;
    }
    if (const char *pszKey = InputPromptKeyText(pszIcon))
        return pszKey;
    const char *pszName = InputPromptPadName(pszIcon);
    if (const char *pszLabel = InputPromptPadLabel(pszName && *pszName ? pszName : pszIcon))
        return pszLabel;
    if (pszName && strlen(pszName) == 0)
        pszName = pszIcon;
    uint32 eIcon = 0;
    if (!strcmp(pszIcon, "bullet_square"))
        eIcon = PcDataActive() ? GLYPH_PC_BULLET : GLYPH_BULLET_SQUARE; // Port: the PC fonts' bullet
    if (!strcasecmp(pszName, "cross"))
        eIcon = GLYPH_CROSS;
    if (!strcasecmp(pszName, "circle"))
        eIcon = GLYPH_CIRCLE;
    if (!strcasecmp(pszName, "square"))
        eIcon = GLYPH_SQUARE;
    if (!strcasecmp(pszName, "triangle"))
        eIcon = GLYPH_TRIANGLE;
    if (!strcasecmp(pszName, "start"))
        eIcon = GLYPH_START;
    if (!strcasecmp(pszName, "select"))
        return "SELECT";
    if (!strcasecmp(pszName, "left2"))
        return "L2";
    if (!strcasecmp(pszName, "left1"))
        return "L1";
    if (!strcasecmp(pszName, "leftstick"))
        return "L3";
    if (!strcasecmp(pszName, "rightstick"))
        return "R3";
    if (!strcasecmp(pszName, "left"))
        return "left";
    if (!strcasecmp(pszName, "right"))
        return "right";
    if (!strcasecmp(pszName, "up"))
        return "up";
    if (!strcasecmp(pszName, "down"))
        return "down";
    if (!strcasecmp(pszName, "right1"))
        return "R1";
    if (!strcasecmp(pszName, "Map"))
        return "L2";
    static char szBuffer[5];
    if (eIcon) {
        UTC4ToUTF8(reinterpret_cast<unsigned char *>(szBuffer), eIcon);
        return szBuffer;
    }
    return 0;
}

// Port copy of 0x001453e0: ZEngineDataBase::PurgePrimBuffer (1016 bytes) (src/engine/enginedata/enginedatabase.cpp)
void ZEngineDataBase::PurgePrimBuffer()
{
    // Port: the mission briefing supplies the mesh hashes of the player's loadout.
    // A direct mission start (the launcher's quick start) skips the briefing, so the
    // level's used-mesh list alone would discard models the player carries in.
    if (!GetGlobalCom()->Exists("WeaponHashesCount", 0))
        return;
    SWeaponPrimRecord *pTotalPrims = reinterpret_cast<SWeaponPrimRecord *>(g_pGameData->GetTotalWeaponPrims());
    SWeaponPrimRecord *pUsedPrims = reinterpret_cast<SWeaponPrimRecord *>(g_pGameData->GetUsedWeaponPrims());
    SWeaponPrimRecord *pBigPrims = reinterpret_cast<SWeaponPrimRecord *>(g_pGameData->GetBigWeaponPrims());
    int32 lTotalCount = g_pGameData->GetTotalWeaponPrimsCount();
    int32 lUsedCount = g_pGameData->GetUsedWeaponPrimsCount();
    int32 lBigCount = g_pGameData->GetBigWeaponPrimsCount();
    SWeaponPathHash aWeaponHashes[WEAPON_HASH_WORD_CAPACITY / WEAPON_HASH_WORDS];
    // Port: zeroed. The game leaves the entry of a hash no prim matches unset and
    // compares it below; 0 matches only entries that are already cleared.
    uint32 aKeptPrimHandles[WEAPON_HASH_WORD_CAPACITY] = { 0 };
    int lWeaponHashWords = CComRead(g_pEngineData->GetGlobalCom(), "WeaponHashesCount");
    if (stristr(g_pSysInterface->m_sDefaultScene.AsChar(), "m00_main")) {
        lWeaponHashWords = 0;
    }
    if (lWeaponHashWords) {
        g_pEngineData->GetGlobalCom()->GetVal("WeaponHashes", reinterpret_cast<char *>(aWeaponHashes));
    }
    if (lTotalCount) {
        for (int i = 0; i < lWeaponHashWords / WEAPON_HASH_WORDS; i++) {
            for (int j = 0; j < lTotalCount; j++) {
                if (aWeaponHashes[i].lLow == pTotalPrims[j].PathHash.lLow && aWeaponHashes[i].lHigh == pTotalPrims[j].PathHash.lHigh) {
                    aKeptPrimHandles[i] = pTotalPrims[j].lPrimHandle;
                    break;
                }
            }
        }
    }
    if (g_pSysInterface->GetOption("NoHitmanBigWeaponsPurge", 0)) {
        for (int i = 0; i < lBigCount; i++) {
            for (int j = 0; j < lTotalCount; j++) {
                if (pBigPrims[i].lPrimHandle == pTotalPrims[j].lPrimHandle) {
                    pTotalPrims[j].lPrimHandle = 0;
                }
            }
        }
    }
    for (int i = 0; i < lUsedCount; i++) {
        for (int j = 0; j < lTotalCount; j++) {
            if (pUsedPrims[i].lPrimHandle == pTotalPrims[j].lPrimHandle) {
                pTotalPrims[j].lPrimHandle = 0;
            }
        }
    }
    for (int i = 0; i < lWeaponHashWords / WEAPON_HASH_WORDS; i++) {
        for (int j = 0; j < lTotalCount; j++) {
            if (aKeptPrimHandles[i] == pTotalPrims[j].lPrimHandle) {
                pTotalPrims[j].lPrimHandle = 0;
            }
        }
    }
    for (int i = 0; i < lTotalCount - 1; i++) {
        for (int j = i + 1; j < lTotalCount; j++) {
            if (pTotalPrims[i].lPrimHandle == pTotalPrims[j].lPrimHandle) {
                pTotalPrims[j].lPrimHandle = 0;
            }
        }
    }
    for (int i = 0; i < lTotalCount; i++) {
        g_pRenderDll->m_pPrimControl->FreePrimData(pTotalPrims[i].lPrimHandle);
    }
}
