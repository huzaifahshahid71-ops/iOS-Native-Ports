/* Your Paper Mario 64 save's badges as a gift (port/include/port/pm64_gift.h): read the save's badge list once, keep
 * one bit a badge, and Rowf's parcel. */
#include "port/pm64_gift.h"
#include "port/discover.h"
#include "port/pm64.h"
#include "port/pm64_media.h"
#include "port/pm64_rom_id.h"
#include "port/pm64_save.h"
#include "port/save_words.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "driver/swdrv.h"
#include "evt/evt_cmd.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario_pouch.h"
#include "pmario_sound.h"
#include <stdio.h>
#include <string.h>

/* Paper Mario 64's save block (the decomp's SaveData): its magic, then at 0x40 the PlayerData, whose level is
 * at 0x09 and whose badges list (128 item ids, big-endian) at 0xB4 */
#define SAVE_PLAYER 0x40
#define PLAYER_LEVEL 0x09
#define PLAYER_BADGES 0xB4
#define BADGES_OWNED 128
#define GIFT_BADGES 24 /* (bits kept: three save words) */

typedef char kGiftWords[PORT_GSW_PM64_GIFT_LAST - PORT_GSW_PM64_GIFT_FIRST + 1 == GIFT_BADGES / 8 ? 1 : -1];

int portPm64GiftOn(void) {
    static int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsDeclare("pm64_save_gift", 0, 0, 1);
    }
    return sOn != NULL && *sOn != 0;
}

static int* owned(void) {
    static int* sOwned;
    static int sNone;
    if (sOwned == NULL) {
        sOwned = portSettingsDeclare("achievements_pm64_save_badges", 0, 0, (1 << GIFT_BADGES) - 1);
    }
    return sOwned != NULL ? sOwned : &sNone; /* (never NULL: a read of none, a write kept nowhere) */
}

/* the save's byte q in the byte order whose swap is s (pm64_rom_id.c's map: data[q ^ s]) */
static unsigned byteAt(const uint8_t* data, size_t q, size_t s) {
    return data[q ^ s];
}

int portPm64GiftScan(const uint8_t* data, size_t size) {
    static const char kMagic[] = PM64_SAVE_MAGIC;
    static const size_t kSwap[3] = {0, 1, 3};
    const size_t len = sizeof(kMagic) - 1;
    const size_t whole = size & ~(size_t)3;
    unsigned mask = 0;
    int o, blocks = 0, n = 0, b;
    if (portPm64Linked() == PM64_NONE) {
        printf("[pm64] save: its badges need the ROM linked to be read\n");
        fflush(stdout);
        return -1;
    }
    for (o = 0; o < 3 && data != NULL; o++) {
        const size_t s = kSwap[o];
        size_t p, k;
        for (p = 0; p + SAVE_PLAYER + PLAYER_BADGES + BADGES_OWNED * 2 <= whole; p += 4) {
            const size_t list = p + SAVE_PLAYER + PLAYER_BADGES;
            unsigned level;
            int i;
            for (k = 0; k < len && byteAt(data, p + k, s) == (uint8_t)kMagic[k]; k++) {
            }
            if (k < len) {
                continue;
            }
            level = byteAt(data, p + SAVE_PLAYER + PLAYER_LEVEL, s);
            if (level < 1 || level > 27) {
                continue; /* (not a file's block: the globals', or an empty one) */
            }
            blocks++;
            for (i = 0; i < BADGES_OWNED; i++) {
                const int id = (int)((byteAt(data, list + i * 2, s) << 8) | byteAt(data, list + i * 2 + 1, s));
                Pm64Item item;
                int badge;
                if (id <= 0 || !portPm64Item(id, &item) || item.moveId <= 0 ||
                    (badge = portPm64BadgeByMove(item.moveId)) < 0 || badge >= GIFT_BADGES) {
                    continue;
                }
                mask |= 1u << badge;
            }
        }
    }
    for (b = 0; b < GIFT_BADGES; b++) {
        n += (mask >> b) & 1;
    }
    printf("[pm64] save: %d file block%s, %d of Rowf's badges owned\n", blocks, blocks == 1 ? "" : "s", n);
    fflush(stdout);
    if (*owned() != (int)mask) {
        *owned() = (int)mask;
        portSettingsSave();
    }
    return n;
}

void portPm64GiftForget(void) {
    if (*owned() != 0) {
        *owned() = 0;
        portSettingsSave();
    }
}

int portPm64GiftCount(void) {
    int b, n = 0;
    for (b = 0; b < GIFT_BADGES; b++) {
        n += ((unsigned)*owned() >> b) & 1;
    }
    return n;
}

/* the badges the last parcel held (portPm64GiftLast) */
static int sLast[GIFT_BADGES];
static int sLastN;

int portPm64GiftLast(int* ids, int max) {
    int i;
    for (i = 0; i < sLastN && i < max; i++) {
        ids[i] = sLast[i];
    }
    return i;
}

static int given(int i) {
    return (swByteGet(PORT_GSW_PM64_GIFT_FIRST + i / 8) >> (i % 8)) & 1;
}

static void markGiven(int i) {
    const int w = PORT_GSW_PM64_GIFT_FIRST + i / 8;
    swByteSet(w, swByteGet(w) | (1 << (i % 8)));
}

int portEvtPm64Gift(struct EventEntry* event, int isFirstCall) {
    int stock[64];
    int sold, i, j, n = 0;
    (void)isFirstCall;
    /* (the save bonus's first look: tests' $TTYD_PM64_SAVE is read there, the ROM linked by now; a picked save
       was read already) */
    (void)portPm64SaveFound();
    sLastN = 0;
    if (!portPm64GiftOn() || *owned() == 0 || !portPm64BadgesActive() || portStateSyncOn()) {
        evtSetValue(event, event->args[0], 0);
        return EVT_RETURN_DONE;
    }
    sold = portPm64MerchantStock(stock, (int)(sizeof(stock) / sizeof(stock[0])));
    for (i = 0; i < portPm64BadgeCount() && i < GIFT_BADGES; i++) {
        const int id = portPm64BadgeId(i);
        int onSale = 0;
        if (!(((unsigned)*owned() >> i) & 1) || given(i)) {
            continue;
        }
        for (j = 0; j < sold; j++) {
            onSale |= stock[j] == id;
        }
        if (!onSale) {
            continue; /* (one the stall doesn't sell now: the Spin Dash's with it off) */
        }
        if (!pouchGetItem((ItemType)id)) {
            break; /* (the badges full: the rest wait for the next talk) */
        }
        markGiven(i);
        if (sLastN < GIFT_BADGES) {
            sLast[sLastN++] = id;
        }
        n++;
    }
    if (n > 0) {
        portDiscoverUsed("pm64_save_gift"); /* (the badge fanfare plays as its "You got" window opens) */
    }
    printf("[pm64] Rowf's parcel: %d badge%s\n", n, n == 1 ? "" : "s");
    fflush(stdout);
    evtSetValue(event, event->args[0], n);
    return EVT_RETURN_DONE;
}
