#ifndef OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_GAMEDATA_H
#define OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_GAMEDATA_H

#include "openblood/engine_types.h"
#include "engine/enginedata/materialdescriptiondb.h"
#include "engine/zstdlib/reftab.h"
#include "common/zstl/zstlstring.h"
#include "common/zstl/vectorS"
#include "openblood/crt.h"
class ZEventBase;
class ISerializerStream;
class ZItem;
class ZCheckPointBuffer;
class ZGEOM;
class ZActor;
class ZBoidSystem;
class ZLIST;
struct REFTAB;
class ZMenuElements;
class zstring;
class ZPlayer;
class ZGameStats;
class ZSDOwner;
class ZAnimExclude;
class ZHM3GameData;

struct SWeaponPathHash {
    uint32 lLow;
    uint32 lHigh;
};

struct SWeaponPrimRecord {
    uint32 lPrimHandle;
    SWeaponPathHash PathHash;
};

enum {
    WEAPON_HASH_WORDS = sizeof(SWeaponPathHash) / sizeof(uint32),
    WEAPON_HASH_WORD_CAPACITY = 256
};

typedef char check_weapon_hash_size[sizeof(SWeaponPathHash) == 0x8 ? 1 : -1];
typedef char check_weapon_prim_record_size[sizeof(SWeaponPrimRecord) == 0xc ? 1 : -1];

struct ZStripData {
    zstring m_sGeom;
};

class ZGameDataStripDB {
public:
    ZGameDataStripDB() : m_iCount(0), m_pStrips(0) {}
    ~ZGameDataStripDB() {
        for (int i = 0; i < m_iCount; i++)
            delete m_pStrips[i];
        free(m_pStrips);
        m_pStrips = 0;
        m_iEnd = 0;
        m_iCount = 0;
    }
    void Add(ZStripData *pStrip);

private:
    int m_iCount;                               // 0x0
    int m_iEnd;                                 // 0x4
    ZStripData **m_pStrips;                     // 0x8
};

extern ZGameDataStripDB *g_pSTRIPDB;

class ZGameData {
    friend class ZHM3GameData;
    friend class ZActor;
    friend class ZParticleTemplate;
    friend class ZIKLNKOBJ;
public:
    ZGameData();
    virtual ~ZGameData();
    virtual void LoadSave(ISerializerStream &stream, bool isSaving);
    virtual void Init();
    virtual void Init2();
    virtual void RemapRefs(uint32 *pRemaps, uint32 lNrPackedGeoms);
    virtual void OnLevelChangeBegin();
    virtual void OnLevelChangeLoadDone() const;
    virtual void OnLevelChangeFinish() const;
    virtual void PreFrameUpdate();
    virtual void PostFrameUpdate();
    virtual void AddGeomToCheckPoint(ZGEOM *pGeom);
    virtual void AddEventToCheckPoint(ZEventBase *pEvent);
    virtual void AddItemOnGround(ZItem *pItem);
    virtual void RemoveItemOnGround(ZItem *pItem);
    virtual void CheckPointSave(ZCheckPointBuffer &CheckPointBufferSave);
    virtual void CheckPointLoad(ZCheckPointBuffer &CheckPointBufferLoad);
    virtual TEnumID GetAmmoEnumId(const char *pName) = 0;
    virtual bool IsFrontEnd() const;
    virtual ZGameStats &GetStats();
    virtual void InitExcludedAnimNames(uint32 *pData);
    virtual ZAnimExclude *GetAnimExclude();
    virtual void InitWeaponHandles(uint32 *pData);
    virtual uint32 GetTotalWeaponPrimsCount() const;
    virtual uint32 *GetTotalWeaponPrims() const;
    virtual uint32 GetUsedWeaponPrimsCount() const;
    virtual uint32 *GetUsedWeaponPrims() const;
    virtual uint32 GetBigWeaponPrimsCount() const;
    virtual uint32 *GetBigWeaponPrims() const;
    virtual void OnDecalRemoval(uint32 index) const;
    virtual void GetSuitcaseWeaponPrims(int &Count, uint32 *pPrims) const;
    virtual bool IsInCutsequence();
    virtual const char *LoadGameFailureScene();
    virtual void AddIconToText(zstring &sDestination, const char *pszIcon, bool bUpperCase);
    void SetPlayer(ZPlayer *pPlayer, int32 iPlayerIndex);
    void SetAudioOSDInterface(ZSDOwner *pInterface);
    ZLIST *GetTrackLinkObjectList() const { return m_pTrackLinkObjectList; }
    void SetTrackLinkObjectList(ZLIST *pList) { m_pTrackLinkObjectList = pList; }
    ZPlayer *GetPlayer(int32 iPlayer) const { return m_apPlayerIndex[iPlayer]; }
    enum EEffectSound {
        eSneaking = 0,
        eDying = 1,
        eInCutsequence = 2
    };
    ZSDOwner *GetSoundDefEffects() const { return m_pSoundDef_Effects; }
    void SetSoundDefEffects(ZSDOwner *pOwner) { m_pSoundDef_Effects = pOwner; }
    ZSDOwner *GetSoundDefOSD() const { return m_pSoundDef_OSD; }
    ZMenuElements *GetMenuElements() const { return m_pMenuElements; }
    ZSDOwner &GetAudioOSDInterface() const { return *m_pSoundDef_OSD; }
    ZSDOwner *GetOSDSoundDef() const { return m_pSoundDef_OSD; }
    void InsertIconsInText(zstring &sDestination, const char *pszSource, bool bUpperCase);
    void ZStringToUpper(zstring &sDestination, const char *pszSource);
private:
    const char *GetIcon(const char *pszIcon, bool bUpperCase);
public:
    ZBoidSystem *m_pkBoidSystem;                    // 0x004
    std::vectorS<ZActor *, 512> actor_vec;          // 0x008
    ZLIST *m_pTrackLinkObjectList;                  // 0x80c
    std::vectorS<ZGEOM *, 128> mpitem_vec;          // 0x810
    bool m_bDisableDust;                            // 0xa14
    REFTAB *m_pParticleTemplates;                   // 0xa18
    ZMenuElements *m_pMenuElements;                 // 0xa1c
protected:
    ZPlayer *m_apPlayerIndex[4];                    // 0xa20
    ZGameStats *m_pStats;                           // 0xa30
    ZSDOwner *m_pSoundDef_OSD;                      // 0xa34
    ZSDOwner *m_pSoundDef_Effects;                  // 0xa38
    bool m_bGameJustLoaded;                         // 0xa3c
};

typedef char check_zgamedata_size[(sizeof(void *) != 4 || (sizeof(ZGameData) == 0xa40)) ? 1 : -1];

extern ZGameData *g_pGameData;

#endif
