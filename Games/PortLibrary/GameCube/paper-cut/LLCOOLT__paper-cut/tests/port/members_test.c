/* Unit test for standalone members (members.h): id/engine mapping, thermometer rank bits,
 * migration on synthetic GSW arrays, and availability/join helpers. */
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "driver/swdrv.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "party.h"
#include "port/members.h"
#include "port/save_words.h"

/* Minimal game-state stubs for linking port/src/common/members_pc.c standalone. */
static GlobalWork s_gp;
GlobalWork* gp = &s_gp;
static PouchData s_pouch;
static unsigned char s_sw_bits[1024];
static unsigned char s_gsw[4096];
s16 _party_max_hp_table[9][4] = {
    {0, 0, 0, 0},   {10, 20, 30, 0}, {15, 25, 35, 0}, {20, 30, 40, 0},
    {10, 20, 30, 0}, {15, 25, 35, 0}, {15, 25, 35, 0}, {15, 25, 35, 0}, {0, 0, 0, 0},
};
static int s_pm64_active = 1;
static int s_pixl_active = 1;

void swSet(s32 no) {
    if (no >= 0 && (size_t)(no >> 3) < sizeof(s_sw_bits)) s_sw_bits[no >> 3] |= (unsigned char)(1u << (no & 7));
}
void swClear(s32 no) {
    if (no >= 0 && (size_t)(no >> 3) < sizeof(s_sw_bits)) s_sw_bits[no >> 3] &= (unsigned char)~(1u << (no & 7));
}
BOOL swGet(s32 no) {
    if (no >= 0 && (size_t)(no >> 3) < sizeof(s_sw_bits)) return ((s_sw_bits[no >> 3] >> (no & 7)) & 1u) != 0;
    return 0;
}
void swByteSet(s32 no, s32 val) {
    if (no >= 0 && no < (s32)sizeof(s_gsw)) s_gsw[no] = (u8)val;
}
s32 swByteGet(s32 no) {
    if (no >= 0 && no < (s32)sizeof(s_gsw)) return s_gsw[no];
    return 0;
}

PouchData* pouchGetPtr(void) { return &s_pouch; }
void pouchRevisePartyParam(void) {}
s32 pouchEquipCheckBadge(s32 id) { (void)id; return 0; }
s32 marioChkCtrl(void) { return 1; }
s32 marioGetPartyId(void) { return 0; }
PartyEntry* partyGetPtr(s32 id) { (void)id; return NULL; }
void partyChgPaper(PartyEntry* party, const char* paper) { (void)party; (void)paper; }
s32 seqGetSeq(void) { return 0; }
const char* msgSearch(const char* key) { return key; }

void portLookHpSync(void) {}
void portPm64UnitsInit(void) {}
void portPixlUnitsInit(void) {}
const char* portPm64PartnerName(int p) { (void)p; return "PM64"; }
int portPm64JoinHeld(void) { return 0; }
int portPm64PartnersActive(void) { return s_pm64_active; }
int portPm64HasRom(void) { return s_pm64_active; }
const char* portPm64BossOf(int p) { (void)p; return NULL; }
int portPm64GameJoined(int p) { (void)p; return 0; }
int portSpmPixlPartyOn(void) { return s_pixl_active; }
int portSpmPixlLinked(void) { return s_pixl_active; }
const char* portSpmPixlName(int which) { (void)which; return "Pixl"; }
int portSpmPixlUnlockChapter(int which) { (void)which; return 1; }
void portSpmPixlOnHost(int which, int eng) { (void)which; (void)eng; }
int portReplayActive(void) { return 0; }
int portSpmBossIsDefeated(int idx) { (void)idx; return 0; }
int portGamePlusActive(void) { return 0; }
int portApNativeActive(void) { return 0; }
int portRandoActive(void) { return 0; }
int portPlayerGet(void) { return 0; }
int portSettingGet(const char* name) { (void)name; return 0; }
int portPcApLocked(int id) { (void)id; return 0; }
const char* portPm64PartnerNameGame(int p) { (void)p; return "PM64"; }
const char* portSpmPixlMenuNameByIndex(int i) { (void)i; return "Pixl"; }
const int* portSettingsFind(const char* name) { (void)name; return NULL; }
int swStoryPeek(void) { return 0; }
int portPartySwapPartner(int id) { (void)id; return 0; }
int portPm64JoinByBoss(void) { return 0; }
int portPm64BossBeaten(int p) { (void)p; return 0; }
int portSpmPixlJoinByBoss(void) { return 0; }
int portSpmPixlBoss(int i) { (void)i; return 0; }
int portSpmBossBeaten(int b) { (void)b; return 0; }

int main(void) {
    int p, i;
    memset(&s_gp, 0, sizeof(s_gp));
    memset(&s_pouch, 0, sizeof(s_pouch));
    memset(s_sw_bits, 0, sizeof(s_sw_bits));

    /* 1. Member id <-> PM64 / Pixl / Engine maps */
    for (p = 1; p <= 8; p++) {
        int m = portMemberOfPm64(p);
        assert(m == PORT_MEMBER_PM64_FIRST + p - 1);
        assert(portMemberPm64(m) == p);
        assert(portMemberPixl(m) == 0);
        assert(portMemberEngine(m) >= 1 && portMemberEngine(m) <= 7);
    }
    for (i = 1; i <= 13; i++) {
        int m = portMemberOfPixl(i);
        assert(m == PORT_MEMBER_PIXL_FIRST + i - 1);
        assert(portMemberPixl(m) == i);
        assert(portMemberPm64(m) == 0);
        assert(portMemberEngine(m) >= 1 && portMemberEngine(m) <= 7);
    }
    assert(portMemberOfPm64(0) == 0);
    assert(portMemberOfPm64(9) == 0);
    assert(portMemberOfPixl(0) == 0);
    assert(portMemberOfPixl(14) == 0);
    assert(portMemberEngine(1) == 1);
    assert(portMemberEngine(7) == 7);
    assert(portMemberEngine(portMemberOfPm64(5)) == 7); /* Watt -> Mowz */
    assert(portMemberEngine(portMemberOfPixl(9)) == 7); /* Dottie -> Mowz */

    /* 2. Thermometer rank bits: monotonic 0 -> 1 -> 2 */
    int goombario = portMemberOfPm64(1);
    assert(portMemberRank(goombario) == 0);
    portMemberSetRank(goombario, 1);
    assert(portMemberRank(goombario) == 1);
    portMemberSetRank(goombario, 2);
    assert(portMemberRank(goombario) == 2);
    portMemberSetRank(goombario, 0);
    assert(portMemberRank(goombario) == 0);

    /* 3. Join & availability */
    assert(portMemberJoined(goombario) == 0);
    portMemberSetJoined(goombario);
    assert(portMemberJoined(goombario) == 1);
    assert(portMemberAvailable(goombario) == 1);

    /* 4. Legacy migration on synthetic GSW array */
    memset(&s_gp, 0, sizeof(s_gp));
    memset(&s_pouch, 0, sizeof(s_pouch));
    memset(s_sw_bits, 0, sizeof(s_sw_bits));
    memset(s_gsw, 0, sizeof(s_gsw));
    swByteSet(PORT_GSW_PM64_FIRST + 1, 1); /* legacy Goombario worn on engine 1 */
    swByteSet(PORT_GSW_PM64_FIRST + 8, 0x80); /* legacy stand-in bit */
    s_pouch.partyData[7].flags |= 1; /* engine 7 (Ms. Mowz) slot */
    portMemberMigrate();
    assert(portMemberJoined(goombario) == 1);
    assert(portMemberWorn(1) == goombario);

    printf("members_test: OK\n");
    return 0;
}
