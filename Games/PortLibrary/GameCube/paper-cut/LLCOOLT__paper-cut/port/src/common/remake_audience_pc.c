/* Remake audience (packet B2): the crowd drawn as the remake's own audience models (character/pera/*_Audience) in
 * place of the GameCube's sprite quads, and the junk they throw as the remake's StgGuest* props in place of the
 * item icons. Every GameCube rule stays: who sits where, how many, when they cheer, boo, hop, throw, run off, sleep
 * or get eaten (battle_audience.c runs all of it); only the drawing is the remake's.
 *
 * Kinds: one remake audience model per AudienceMemberType 0-12, in the GameCube's order (the table below).
 * Animations: each kind's GameCube scripts sit in fixed slots (battle_audience_kind_data.c: 0 wait front, 1 wait
 * back, 2 jump front, 3 jump back, 4 raise back, 5 item-on back, 6 item-throw back, 7 run front, 8 tumble front,
 * 9 damage front, 10 sleep front, 11 sleep back, 12 confuse front, 13 confuse back; 14 the kind's own: Dayzee sing,
 * Koopa shell, Bob-omb ignite front, Piranha eat; 15 Bob-omb ignite back), and the remake's models have one clip
 * per slot by the same words. A slot's clip starts when the member's script changes.
 * Placement: the GameCube quad's bottom middle (its seat, hop and Boo bob, turned as the member is), mirrored when
 * the quad is drawn flipped, the model as tall as fill x the quad's height (fill 0.8: a guess at how much of the
 * 64-texel picture the figure takes; $TTYD_REMAKE_AUDIENCE_FIT overrides). Facing: the remake's _front clips face
 * the camera and its _back clips show the back on the same model facing it (a guess; $TTYD_REMAKE_AUDIENCE_TURN=1
 * turns the model round for the _back clips instead).
 * Throws: ITEM_AUDIENCE_CAN, _ROCK, _BONE, _HAMMER as the remake's matching battle props, spun as the icon is,
 * about its middle, 24 units tall x the item's scale (guess: an icon's size); good items stay icons (remake icons when those are on).
 * Seats: a member who comes in after the opening house has the remake seat nearest its place play its pop-up
 * (remake_3d_stage.inc portRemake3dStageSeatPop; $TTYD_REMAKE_SEATPOP_OFF=1 without).
 * $TTYD_REMAKE_AUDIENCE=0 leaves the crowd the GameCube's (the A/B). */
#include "port/remake_theatre.h"
#include "port/remake_names.h"

#include <stdlib.h>
#include <string.h>

#include "battle/battle_audience.h"
#include "battle/battle_audience_kind_data.h"
#include "driver/camdrv.h"
#include "mario/mario_pouch.h"
#include <dolphin/mtx.h>

#define AUD_MEMBERS 200
#define AUD_SLOTS 16

static const char* const kAudienceModel[AUDIENCE_MAX] = {
    "character/pera/#hfae7a62684012607",  "character/pera/#hcce4873439c0725d", "character/pera/#h794e50b4a595c99b",
    "character/pera/#h3c8a6e36644cdab1", "character/pera/#h8eae00039bf8afce", "character/pera/#h0e20bd41d6cb87f4",
    "character/pera/#h33573344b39ea5cb",  "character/pera/#h25afed9d53562a31",  "character/pera/#h8551a1e6c6317b9a",
    "character/pera/#h6612ebef791c33c1", "character/pera/#hc081d387054ce994", "character/pera/#h773b38ca7604f781",
    "character/pera/#h6eba8ea962d15a06",
};

static const char* const kSlotClip[14] = {
    "#h55bbbe0e4f013c69",    "#h3bf9d1fc4138cabd",      "#ha625162ccf70f204",   "#h761241a69f0be816",   "#hcbeb618a02952f42",
    "#h496917eb6d534a9c",   "#hcbcf26c098969f19", "#h5f434f1189a3c89d",    "#h03637123d276c0bf", "#h8bead25313213191",
    "#hbd00fe013d7c1d93",   "#h44dc98119e977d67",     "#h85c54cc414099f65", "#h50828739ed4fa8b1",
};

static int sSlot[AUD_MEMBERS];
static unsigned char sIn[AUD_MEMBERS]; /* active last step (a newcomer pops its seat: portRemake3dStageSeatPop) */
static unsigned sStart[AUD_MEMBERS];
static unsigned sNow;

static int audienceOn(void) {
    static int off = -1;
    if (off < 0) {
        const char* e = getenv("TTYD_REMAKE_AUDIENCE");
        off = e != NULL && e[0] == '0';
    }
    return !off && portRemake3dTheatreOn();
}

/* the slot the member's script is (its animTable entry), or -1 */
static int memberSlot(const BattleAudienceMember* m) {
    int k;
    if (m->animTable == NULL) {
        return -1;
    }
    for (k = 0; k < AUD_SLOTS; k++) {
        if (m->animTable[k] == NULL) {
            if (k >= 14) {
                break;
            }
            continue;
        }
        if (m->animTable[k] == m->animStart) {
            return k;
        }
    }
    return -1;
}

static const char* slotClip(int type, int slot) {
    if (slot >= 0 && slot < 14) {
        return kSlotClip[slot];
    }
    if (slot == 14) {
        switch (type) {
            case AUDIENCE_CRAZY_DAYZEE: return "#h7c8dd819b24fd543";
            case AUDIENCE_KOOPA: return "#hd3c7ba557cd0352c";
            case AUDIENCE_BULKY_BOBOMB: return "#hffeed965b8502fba";
            case AUDIENCE_PIRANHA_PLANT: return "#hf7b25dd7d1f24236";
        }
    }
    if (slot == 15 && type == AUDIENCE_BULKY_BOBOMB) {
        return "#h6956ed17a0eeb43c";
    }
    return "#h3bf9d1fc4138cabd";
}

/* once a frame (after the scripts step): each member's clip clock, restarted when its script changes */
void portRemakeAudienceStep(void) {
    int i;
    sNow++;
    for (i = 0; i < AUD_MEMBERS; i++) {
        BattleAudienceMember* m = BattleAudienceGetPtr(i);
        int slot;
        if (m == NULL || !(m->flags & MEMBER_FLAG_ACTIVE)) {
            sSlot[i] = -1;
            sIn[i] = 0;
            continue;
        }
        if (!sIn[i]) {
            sIn[i] = 1;
            /* the remake theatre's seat by its place pops up (the stage skips the opening house) */
            if (audienceOn()) {
                portRemake3dStageSeatPop(m->homePosition.x, m->homePosition.z);
            }
        }
        slot = memberSlot(m);
        if (slot != sSlot[i]) {
            sSlot[i] = slot;
            /* (looping waits start a little apart, so a full house doesn't bob as one) */
            sStart[i] = sNow - (slot == 0 || slot == 1 ? (unsigned)(i * 7 % 40) : 0u);
        }
    }
}

/* member i in place of its quad: rot its turn, at (the quad's bottom middle), height its quad's height, flip
 * the GameCube's mirror. 1 drawn (skip the quad). */
int portRemakeAudienceDraw(int i, float (*rot)[4], const float* at, float height, int flip, float (*view)[4]) {
    BattleAudienceMember* m = BattleAudienceGetPtr(i);
    static float fill = -1.0f;
    static int turnBack = -1;
    const char* model;
    const char* clip;
    float h, k, frame;
    unsigned char tint[4];
    Mtx place, t;
    int flags = REMAKE_THEATRE_PAPER;
    if (m == NULL || i < 0 || i >= AUD_MEMBERS || m->type >= AUDIENCE_MAX || !audienceOn()) {
        return 0;
    }
    if (fill < 0.0f) {
        const char* e = getenv("TTYD_REMAKE_AUDIENCE_FIT");
        fill = e != NULL ? (float)atof(e) : 0.8f;
        if (!(fill > 0.0f)) {
            fill = 0.8f;
        }
        e = getenv("TTYD_REMAKE_AUDIENCE_TURN");
        turnBack = e != NULL && e[0] == '1';
    }
    model = rtNameOf(kAudienceModel[m->type]);
    h = portRemake3dTheatreHeight(model);
    if (h <= 0.0f) {
        return 0;
    }
    clip = rtNameOf(slotClip(m->type, sSlot[i] >= 0 ? sSlot[i] : memberSlot(m)));
    if (!portRemake3dTheatreHasAnim(model, clip)) {
        clip = rtNameOf(strstr(clip, "_back") != NULL ? "#h3bf9d1fc4138cabd" : "#h55bbbe0e4f013c69");
    }
    k = fill * height / h;
    PSMTXCopy(rot, place);
    place[0][3] = at[0];
    place[1][3] = at[1];
    place[2][3] = at[2];
    if (turnBack && strstr(clip, "_back") != NULL) {
        PSMTXRotRad(t, 'y', 3.14159265f);
        PSMTXConcat(place, t, place);
    }
    if (flip) {
        flags |= REMAKE_THEATRE_MIRROR;
    }
    /* (the member's colour is the GameCube's ADDED colour, 0 = none: its quads' TEV is texture + raster colour,
     * battle_audience.c, so a flash brightens it. The theatre draw multiplies its tint, so passing the colour as it
     * was drew every remake audience member black. Here: white (the added flash is left out), its alpha kept) */
    tint[0] = 255;
    tint[1] = 255;
    tint[2] = 255;
    tint[3] = m->colorA;
    frame = (float)(sNow - sStart[i]);
    return portRemake3dTheatreDraw(model, clip, frame, place, view, k, tint, flags);
}

/* a thrown item at its place (pos), spun rotZ degrees about its middle 20 above it, at scale; 1 drawn */
int portRemakeAudienceItemDraw(int itemType, const float* pos, float rotZ, float scale, float (*view)[4]) {
    const char* model;
    float h;
    Mtx place, t;
    switch (itemType) {
        case ITEM_AUDIENCE_CAN: model = "mobj/battle/#h18188439fde59819"; break;
        case ITEM_AUDIENCE_ROCK: model = "mobj/battle/#h8194f5a7bfe23752"; break;
        case ITEM_AUDIENCE_BONE: model = "mobj/battle/#h148b29e338c6e215"; break;
        case ITEM_AUDIENCE_HAMMER: model = "mobj/battle/#h7b98a4c7f3815ebd"; break;
        default: return 0;
    }
    if (!audienceOn()) {
        return 0;
    }
    h = portRemake3dTheatreHeight(model);
    if (h <= 0.0f) {
        return 0;
    }
    {
        const float k = 24.0f * scale / h;
        /* T(pos) . T(0, 20) . Rz . T(0, -h k / 2): the model's middle on the spin's point */
        PSMTXTrans(place, pos[0], pos[1] + 20.0f, pos[2]);
        PSMTXRotRad(t, 'z', 0.017453292f * rotZ);
        PSMTXConcat(place, t, place);
        PSMTXTrans(t, 0.0f, -0.5f * h * k, 0.0f);
        PSMTXConcat(place, t, place);
        return portRemake3dTheatreDraw(model, "C1", 0.0f, place, view, k, NULL, REMAKE_THEATRE_LIT);
    }
}
