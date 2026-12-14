#include "hitman3/characters/hm3actorproperties.h"
#include "engine/zstdlib/reftab.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"

TypeID ZHM3ActorProperties::m_Id = 0;
TypeID ZHM3ActorProperties::m_Mask = 0;
ZFactoryProducer<ZHM3ActorProperties> ZHM3ActorProperties_Producer(0x20043f,
    ZGEOMCLASSINFO("ZHM3ActorProperties", sizeof(ZHM3ActorProperties), 0, 0x20043f, 0, "ZSTDOBJ",
        ZGeomValidator<ZHM3ActorProperties>::SetTypeIDAndMask, &ZHM3ActorProperties::m_Id, &ZHM3ActorProperties::m_Mask));
ZGEOMCLASSINFO &ZHM3ActorProperties::m_OldClassInfo = ZHM3ActorProperties_Producer.m_Data;

// 0x0037c0dc: ZHM3ActorProperties::ZHM3ActorProperties (52 bytes)
ZHM3ActorProperties::ZHM3ActorProperties(const char *Name, ZBaseGeom *pBaseGeom) : ZSTDOBJ(Name, pBaseGeom) {
    m_prtKnownHitmanAses = 0;
}

// 0x0037c110: ZHM3ActorProperties::~ZHM3ActorProperties (80 bytes)
ZHM3ActorProperties::~ZHM3ActorProperties() {
    delete m_prtKnownHitmanAses;
}

// 0x0037c160: ZHM3ActorProperties::~ZHM3ActorProperties (84 bytes)

// 0x0037c1b4: ZHM3ActorProperties::ClassInit (20 bytes)
void ZHM3ActorProperties::ClassInit() {
    ZSTDOBJ::ClassInit();
}

// 0x0037c1c8: ZHM3ActorProperties::ClassInit2 (356 bytes)
void ZHM3ActorProperties::ClassInit2() {
    ZGEOM::ClassInit2();
    sDifficultySettings ds = GetHM3GameData()->GetDifficultySettings();
    m_fInspectionDistMin *= ds.fseethroughdisguisedistance;
    m_fInspectionDistMax *= ds.fseethroughdisguisedistance;
    m_iForgetTime = static_cast<int32>(m_iForgetTime * ds.fforgetdisguisespeed);
    uint32 iNotoriety = GetHM3GameData()->GetLevelLinking()->GetProfileHeader()->GetHeader()->lNotoriety;
    float fNotorietyDistMult = 1.0f;
    if (iNotoriety >= 60 && iNotoriety < 70)
        fNotorietyDistMult = 1.1f;
    else if (iNotoriety >= 70 && iNotoriety < 80)
        fNotorietyDistMult = 1.2f;
    else if (iNotoriety >= 80 && iNotoriety < 90)
        fNotorietyDistMult = 1.3f;
    else if (iNotoriety >= 90 && iNotoriety <= 100)
        fNotorietyDistMult = 1.5f;
    m_fInspectionDistMin *= fNotorietyDistMult;
    m_fInspectionDistMax *= fNotorietyDistMult;
}

// 0x0037c32c: ZHM3ActorProperties::ClassCommand (32 bytes)
int32 ZHM3ActorProperties::ClassCommand(ZMSG Msg, void *pData) {
    ZGEOM::ClassCommand(Msg, pData);
    return 0;
}

// 0x0037c34c: ZHM3ActorProperties::ClassFrameUpdate (8 bytes)
void ZHM3ActorProperties::ClassFrameUpdate() {}

// 0x0037c354: ZHM3ActorProperties::IsKnownHitmanAs (116 bytes)
bool ZHM3ActorProperties::IsKnownHitmanAs(REF rHitmanAs) {
    if (m_prtKnownHitmanAses) {
        RefRun run;
        m_prtKnownHitmanAses->RunInitNxtRef(&run);
        REF rKnown = m_prtKnownHitmanAses->RunNxtRef(&run);
        while (run._RunPtr) {
            if (rHitmanAs == rKnown)
                return true;
            rKnown = m_prtKnownHitmanAses->RunNxtRef(&run);
        }
    }
    return false;
}

// 0x0037c3c8: ZHM3ActorProperties::GetInspectionMultiplier (104 bytes)
float ZHM3ActorProperties::GetInspectionMultiplier(float distance) {
    distance *= 0.01f;
    if (distance < m_fInspectionDistMin)
        return 1.0f;
    if (m_fInspectionDistMax < distance)
        return 0.0f;
    return 1.0f - (distance - m_fInspectionDistMin) / (m_fInspectionDistMax - m_fInspectionDistMin);
}

// 0x0037c430: __static_initialization_and_destruction_0 (340 bytes)

// 0x0037c584: global constructors keyed to ZHM3ActorProperties::m_Id (28 bytes)

// 0x0037c5a0: global destructors keyed to ZHM3ActorProperties::m_Id (28 bytes)

// 0x00464f8c: ZHM3ActorProperties::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3ActorProperties::GetProperties() const {
    return Info;
}

// 0x00464f98: ZHM3ActorProperties::GetObjectId (12 bytes)
TypeID ZHM3ActorProperties::GetObjectId() const {
    return m_Id;
}

// 0x00464fa4: ZHM3ActorProperties::GetObjectIdAndMask (28 bytes)
void ZHM3ActorProperties::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00464fc0: ZHM3ActorProperties::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3ActorProperties::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00464fcc: ZHM3ActorProperties::GetKnownHitmanAses (8 bytes)
REFTAB *ZHM3ActorProperties::GetKnownHitmanAses() { return m_prtKnownHitmanAses; }

// 0x00464fd4: ZGeomValidator<ZHM3ActorProperties>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3ActorProperties>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00464fe8: ZFactoryProducer<ZHM3ActorProperties>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3ActorProperties>::Create(ZGEOMCLASSINFO &);

// 0x00465030: znew_placement<ZHM3ActorProperties, char const*, ZBaseGeom*> (48 bytes)
template ZHM3ActorProperties *znew_placement<ZHM3ActorProperties, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);
