// The scene localisation table's port behaviour (port/overrides.json,
// docs/development/port/overrides.md): with a PC installation, a disc run takes
// the PC version's text key by key (pcloc.h). PCLOC_INTERFACE_KEYS adds the PC's
// mouse and key names, which no PS2 code reads; pc_text (off by default) also takes
// the PC's corrections. A PC-data run reads the PC tables themselves and changes
// nothing. docs/development/port/pc-assets.md, "Text and languages", has the keys.
//
// OPENBLOOD_PC_TEXT_TEMPLATE=pc|logic|disc chooses how pc_text takes the newspaper's
// murder article template (EPcLocTemplate: pc, the default, is the PC's text; logic
// the PC's was/were logic with the disc's layout values). It is for comparing the
// three in captures.
#include "engine/enginedata/locale.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/mods/_sdl/modhooks.h"
#include "engine/system/sysfile.h"
#include "engine/audio/soundengine/_sdl/roomeffectsdl.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include "engine/system/_sdl/pcdata/pcloc.h"
#include "engine/system/_sdl/settingssdl.h"
#include "openblood/crt.h"
#include <SDL3/SDL.h>
#include <stdlib.h>

static EPcLocTemplate PcTextTemplate()
{
    const char *pszTemplate = SDL_getenv("OPENBLOOD_PC_TEXT_TEMPLATE");
    if (pszTemplate && SDL_strcasecmp(pszTemplate, "logic") == 0)
        return PCLOC_TEMPLATE_LOGIC;
    if (pszTemplate && SDL_strcasecmp(pszTemplate, "disc") == 0)
        return PCLOC_TEMPLATE_DISC;
    return PCLOC_TEMPLATE_PC;
}

// Replaces *ppBuffer, the disc's table of the scene named by pszFile
// ("Scenes\M05\M05_news.loc"), with one that has the PC's text, when a PC
// installation has the scene. Leaves it as it is otherwise.
static void PcTextMerge(const char *pszFile, char **ppBuffer, int32 lSize)
{
    if (PcDataActive() || !SettingsPcInstall()[0])
        return;
    char szZip[SETTINGS_PATH_MAX + 256];
    if (!PcSceneZipPath(pszFile, szZip, sizeof(szZip))) {
        SDL_Log("pc text: no PC scene for %s", pszFile);
        return;
    }
    const uint64 lStart = SDL_GetTicksNS();
    uint32 lPcSize = 0;
    uint8 *pPc = PcSceneZipMember(szZip, ".loc", &lPcSize);
    if (!pPc) {
        SDL_Log("pc text: %s has no .LOC", szZip);
        return;
    }
    const uint32 lFlags = PCLOC_INTERFACE_KEYS | (Settings().bPcText ? PCLOC_CORRECTIONS : 0);
    uint8 *pMerged = 0;
    size_t lMerged = 0;
    SPcLocReport Report;
    if (PcLocMerge(reinterpret_cast<const uint8 *>(*ppBuffer), static_cast<size_t>(lSize), pPc, lPcSize, lFlags, PcTextTemplate(), &pMerged,
            &lMerged, &Report)) {
        char *pBuffer = new char[lMerged];
        memcpy(pBuffer, pMerged, lMerged);
        delete[] *ppBuffer;
        *ppBuffer = pBuffer;
        SDL_Log("pc text: %s: %u strings take the PC text, %u PC-only strings added, %d to %u bytes (%.0f ms)", pszFile, Report.lReplaced,
            Report.lAdded, lSize, static_cast<uint32>(lMerged), (SDL_GetTicksNS() - lStart) / 1e6);
        for (uint32 i = 0; PcLocCorrectionKey(i); i++) {
            if ((Report.lCorrections >> i) & 1)
                SDL_Log("pc text:   %s", PcLocCorrectionKey(i));
        }
    } else {
        SDL_Log("pc text: %s kept the disc's text: %s", pszFile, Report.szError);
    }
    free(pMerged);
    SDL_free(pPc);
}

// Port copy of 0x0014c4fc: ResourceCollection::LoadFile (168 bytes) (src/engine/enginedata/locale.cpp)
void ResourceCollection::LoadFile(char *szPackedFile)
{
    int32 size = g_pSysFile->GetSize(szPackedFile, false);
    if (size <= 0) {
        return;
    }
    if (m_pBuffer != 0) {
        delete m_pBuffer;
    }
    m_pBuffer = new char[size];
    g_pSysFile->Load(szPackedFile, m_pBuffer, size, 0, false);
    // Port: the PC's text, key by key, from a PC installation.
    PcTextMerge(szPackedFile, &m_pBuffer, size);
}

static inline int32 LookupPrevLE32(const unsigned char *pEnd)
{
    return (pEnd[-1] << 24) | (pEnd[-2] << 16) | (pEnd[-3] << 8) | pEnd[-4];
}

// Port copy of 0x0014c5a4: ResourceCollection::Lookup (448 bytes) (src/engine/enginedata/locale.cpp)
char *ResourceCollection::Lookup(const char *key, const char *data)
{
    // Port: the scene table's keys a mod set (obm.mission.add_objective) come
    // first.
    if (g_pEngineData && this == g_pEngineData->m_pLocaleResources && data == m_pBuffer) {
        char *pModText = PortModLocaleLookup(key);
        if (pModText) {
            return pModText;
        }
    }
    for (;;) {
        while (*key == '/') {
            key++;
        }
        int32 l = 0;
        while (key[l] != '/' && key[l] != 0) {
            l++;
        }
        uint8 numElems = static_cast<uint8>(*data);
        int32 p = numElems * 4 - 3;
        int32 *offsets = reinterpret_cast<int32 *>(const_cast<char *>(data) + 1);
        int32 len = numElems;
        int32 half;
        int32 middle;
        int32 first = 0;
        while (len > 0) {
            half = len >> 1;
            middle = first + half;
            const char *p1;
            if (middle != 0) {
                const unsigned char *pOffset = reinterpret_cast<const unsigned char *>(offsets + middle);
                p1 = data + (p + LookupPrevLE32(pOffset));
            } else {
                p1 = data + p;
            }
            if (strncasecmp(p1, key, l) < 0) {
                first = middle + 1;
                len = len - half - 1;
            } else {
                len = half;
            }
        }
        int32 offset = p;
        if (first != 0) {
            const unsigned char *pOffset = reinterpret_cast<const unsigned char *>(offsets + first);
            offset = p + LookupPrevLE32(pOffset);
        }
        if (first < numElems && strncasecmp(data + offset, key, l) == 0) {
            data = data + (offset + l) + 2;
            if (key[l] == 0) {
                return const_cast<char *>(data) - 1;
            }
            key = key + l + 1;
            continue;
        }
        return 0;
    }
}
