/* Pixls v2's framework (port/include/port/pixl.h, the spec): who is out,
 * the field ability's lifecycle on the partner button, the animation overrides and procedural motion the stand-in
 * draw (spm_pixl_party_pc.c, luigi_pc.c) takes, Mario's Pixl states, messages, input and logs. Gates and effects:
 * pixl_gates_pc.c; battle: pixl_battle_pc.c; sound: pixl_sound_pc.c; the game's hooks: port/src/aurora/pixl_aurora.c. */
#include "port/members.h"
#include "port/pixl.h"
#include "port/spm.h"
#include "port/replay.h"
#include "port/ping.h"
#include "port/tr.h"
#include "port/flip3d.h"
#include "port/players.h" /* PORT_PARTY_SLOTS */
#ifdef PORT_MODS
#include "port/mod_host.h"
#endif

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "mario/mario.h"
#include "mario/mario_party.h"
#include "mario/mariost.h"
#include "party.h"
#include "party/party_move.h"
#include "system.h"

/* ---------------------------------------------------------------- who */

static int hostOutField(void) {
    PartyEntry* party;
    if (gp == NULL || gp->inBattle || marioGetPtr() == NULL) {
        return 0;
    }
    party = partyGetPtr(marioGetPartyId());
    return party != NULL ? party->currentMemberId : 0;
}

int pixlOut(void) {
    const int host = hostOutField();
    return host >= 1 && host <= 7 ? portSpmPixlOnHost(host) : 0;
}

static int hostInBattle(void) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* unit;
    if (gp == NULL || !gp->inBattle || wp == NULL || (unit = BattleGetPartyPtr(wp)) == NULL) {
        return 0;
    }
    return BattleTransPartyId((BattleUnitType)unit->currentKind);
}

int pixlInBattle(void) {
    const int host = hostInBattle();
    return host >= 1 && host <= 7 ? portSpmPixlOnHost(host) : 0;
}

int pixlRank(int which) {
    const int m = portMemberOfPixl(which);
    return m > 0 ? portMemberRank(m) : 0;
}

void pixlLog(int which, const char* fmt, ...) {
    char line[256];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(line, sizeof(line), fmt, ap);
    va_end(ap);
    printf("[pixl] %s: %s\n", which > 0 ? portSpmPixlName(which) : "-", line);
    fflush(stdout);
}

/* ---------------------------------------------------------------- the look: overrides and procedural motion */

typedef struct {
    char anim[16];  /* the override ("" none) */
    int loop;
    int ended;      /* a once-played override reached its end (spm_pixl_party_pc.c tells: pixlAnimEnded) */
    int fx;         /* PIXL_FX_* preset */
    int fxT;        /* its frames */
    float raw[9];   /* rx ry rz sx sy sz ox oy oz on top (scales as 0 = 1) */
} Look;

static Look sLook[2][8]; /* [battle][host] */

/* the field abilities' runners: 0 the partner out with Mario (the partner button), 1 player 3's companion, 2 player
   4's (pixlCompanionPress). A companion's look is its runner's own, never its host's: a companion may stand in the
   partner's host's place too */
#define ACTORS 3
static Look sCompanionLook[ACTORS]; /* [1], [2] */

static Look* look(int host, int battle) {
    return host >= 1 && host <= 7 ? &sLook[battle ? 1 : 0][host] : NULL;
}

static int actorOf(const PixlField* f) {
    return f != NULL && f->actor > 0 && f->actor < ACTORS ? f->actor : 0;
}

/* a field ability's look: the partner's host's place, or the companion runner's own */
static Look* fieldLook(const PixlField* f) {
    const int a = actorOf(f);
    return a > 0 ? &sCompanionLook[a] : look(f != NULL ? f->host : hostOutField(), 0);
}

static void lookAnim(Look* l, const char* anim, int loop) {
    if (l == NULL) {
        return;
    }
    snprintf(l->anim, sizeof(l->anim), "%s", anim != NULL ? anim : "");
    l->loop = loop;
    l->ended = 0;
}

static void lookFx(Look* l, int fx) {
    if (l != NULL) {
        l->fx = fx > 0 && fx < PIXL_FX_COUNT ? fx : 0;
        l->fxT = 0;
    }
}

static void lookRaw(Look* l, const float v[9]) {
    if (l != NULL) {
        memcpy(l->raw, v, sizeof(l->raw));
    }
}

void pixlFieldAnim(PixlField* f, const char* anim, int loop) {
    lookAnim(fieldLook(f), anim, loop);
}

int pixlFieldAnimDone(PixlField* f) {
    const Look* l = fieldLook(f);
    return l == NULL || l->anim[0] == '\0' || l->ended;
}

void pixlFieldFx(PixlField* f, int fx) {
    lookFx(fieldLook(f), fx);
}

void pixlFieldFxSet(PixlField* f, float rx, float ry, float rz, float sx, float sy, float sz, float ox, float oy,
                    float oz) {
    const float v[9] = {rx, ry, rz, sx, sy, sz, ox, oy, oz};
    lookRaw(fieldLook(f), v);
}

/* (pixl_battle_pc.c's user functions) */
void pixlLookAnim(int host, int battle, const char* anim, int loop) {
    lookAnim(look(host, battle), anim, loop);
}
int pixlLookEnded(int host, int battle) {
    const Look* l = look(host, battle);
    return l == NULL || l->anim[0] == '\0' || l->ended;
}
void pixlLookFx(int host, int battle, int fx) {
    lookFx(look(host, battle), fx);
}
void pixlLookRaw(int host, int battle, const float v[9]) {
    lookRaw(look(host, battle), v);
}
/* the look back to plain: no override, no preset, no transform on top. A battle move's end (pixlBtlAnim with no
   anim, every Pixl's end) and a move cut short: a pose a move set on top (Thoreau's air grab rolls him 90 degrees)
   never outlives the move ("after one of the attacks thoreau disappeared": he stayed rolled on his
   side, low behind the stage's bush) */
void pixlLookReset(int host, int battle) {
    Look* l = look(host, battle);
    if (l != NULL) {
        memset(l, 0, sizeof(*l));
    }
}

/* the look in words, for a log line (pixlBtlAfterMove's "a look still on top") */
void pixlLookDescribe(int host, int battle, char* out, size_t size) {
    const Look* l = look(host, battle);
    if (l == NULL) {
        snprintf(out, size, "none");
        return;
    }
    snprintf(out, size, "anim '%s', fx %d at %d, raw r %.0f %.0f %.0f s %.2f %.2f %.2f o %.1f %.1f %.1f", l->anim,
             l->fx, l->fxT, l->raw[0], l->raw[1], l->raw[2], l->raw[3], l->raw[4], l->raw[5], l->raw[6], l->raw[7],
             l->raw[8]);
}

static int letterKind(const char* want) {
    /* the kind letter as spm_pixl_party_pc.c finds it (kindOf): the first capital followed by "_<digit>" or a digit
       right after a "_" */
    const char* p;
    for (p = want; *p != '\0'; p++) {
        if (p[0] >= 'A' && p[0] <= 'Z' && (p == want || p[-1] == '_') &&
            ((p[1] == '_' && p[2] >= '0' && p[2] <= '9') || (p[1] >= '0' && p[1] <= '9'))) {
            return p[0];
        }
    }
    return 0;
}

int pixlAnimFor(int host, int battle, const char* want, const char** anim, int* fx, int* override) {
    const Look* l = look(host, battle);
    *anim = NULL;
    *fx = 0;
    *override = 0;
    if (l != NULL && l->anim[0] != '\0') {
        *anim = l->anim;
        *override = l->loop ? 1 : 2;
        return 1;
    }
    return pixlAnimOf(host >= 1 && host <= 7 ? portSpmPixlOnHost(host) : 0, want, anim, fx);
}

int pixlAnimOf(int which, const char* want, const char** anim, int* fx) {
    const PixlDef* d = pixlDef(which);
    int i, k;
    *anim = NULL;
    *fx = 0;
    if (d == NULL || d->anims == NULL || want == NULL) {
        return 0;
    }
    for (i = 0; i < d->animCount; i++) { /* a whole name first */
        if (d->anims[i].want != NULL && d->anims[i].want[1] != '\0' && !strcmp(d->anims[i].want, want)) {
            *anim = d->anims[i].anim;
            *fx = d->anims[i].fx;
            return 1;
        }
    }
    k = letterKind(want);
    for (i = 0; k != 0 && i < d->animCount; i++) {
        if (d->anims[i].want != NULL && d->anims[i].want[0] == k && d->anims[i].want[1] == '\0') {
            *anim = d->anims[i].anim;
            *fx = d->anims[i].fx;
            return 1;
        }
    }
    return 0;
}

/* the stand-in's once-played override reached its end (spm_pixl_party_pc.c) */
void pixlAnimEnded(int host, int battle) {
    Look* l = look(host, battle);
    if (l != NULL && l->anim[0] != '\0' && !l->loop) {
        l->ended = 1;
    }
}

/* a preset at frame t: rx ry rz (degrees) sx sy sz ox oy oz; returns 0 when a one-shot preset is over */
static int preset(int fx, int t, float v[9]) {
    const float pi = 3.14159265f;
    float k;
    v[0] = v[1] = v[2] = v[6] = v[7] = v[8] = 0.0f;
    v[3] = v[4] = v[5] = 1.0f;
    switch (fx) {
        case PIXL_FX_BOB:
            v[7] = 3.0f * sinf((float)t * 2.0f * pi / 90.0f);
            return 1;
        case PIXL_FX_FLINCH:
            if (t >= 20) {
                return 0;
            }
            k = 1.0f - (float)t / 20.0f;
            v[3] = 1.0f + 0.25f * k;
            v[4] = 1.0f - 0.25f * k;
            v[6] = 4.0f * k * sinf((float)t * pi * 0.9f);
            v[2] = -12.0f * k;
            return 1;
        case PIXL_FX_SPIN:
            v[1] = 360.0f * (float)(t % 20) / 20.0f;
            return 1;
        case PIXL_FX_SPIN_FAST:
            v[1] = 360.0f * (float)(t % 8) / 8.0f;
            return 1;
        case PIXL_FX_SQUASH:
            if (t >= 12) {
                return 0;
            }
            k = sinf((float)t / 12.0f * pi);
            v[4] = t < 6 ? 1.0f - 0.35f * k : 1.0f + 0.15f * k;
            v[3] = v[5] = t < 6 ? 1.0f + 0.25f * k : 1.0f - 0.08f * k;
            return 1;
        case PIXL_FX_STRETCH:
            if (t >= 8) {
                return 0;
            }
            k = sinf((float)t / 8.0f * pi);
            v[4] = 1.0f + 0.3f * k;
            v[3] = v[5] = 1.0f - 0.15f * k;
            return 1;
        case PIXL_FX_WOBBLE:
            v[2] = 15.0f * sinf((float)t * 2.0f * pi / 30.0f);
            v[0] = 8.0f * sinf((float)t * 2.0f * pi / 45.0f);
            return 1;
        case PIXL_FX_SWAY:
            v[2] = 8.0f * sinf((float)t * 2.0f * pi / 120.0f);
            v[7] = -4.0f - 2.0f * sinf((float)t * 2.0f * pi / 120.0f);
            return 1;
        case PIXL_FX_KO:
            k = t >= 30 ? 1.0f : (float)t / 30.0f;
            v[2] = 80.0f * k;
            v[7] = -10.0f * k;
            return 1;
        case PIXL_FX_SHAKE:
            v[6] = 1.5f * sinf((float)t * pi * 0.8f);
            v[8] = 1.0f * cosf((float)t * pi * 0.6f);
            return 1;
        case PIXL_FX_TILT_FWD:
            v[2] = -20.0f;
            return 1;
        case PIXL_FX_FLASH: /* (a pop: the game's own flash is the material's; this is the shape's) */
            if (t >= 10) {
                return 0;
            }
            v[3] = v[4] = v[5] = 1.0f + 0.12f * sinf((float)t / 10.0f * pi);
            return 1;
        default:
            return 0;
    }
}

/* the transform on top of a look: mtx (3x4, row-major as Mtx); 0 if none */
static int lookMtx(const Look* l, int mapFx, float mtx[3][4]) {
    float v[9], p[9];
    int i, fx;
    if (l == NULL) {
        return 0;
    }
    for (i = 0; i < 9; i++) {
        v[i] = l->raw[i];
    }
    for (i = 3; i < 6; i++) {
        if (v[i] == 0.0f) {
            v[i] = 1.0f;
        }
    }
    fx = l->fx != 0 ? l->fx : mapFx;
    if (fx != 0 && preset(fx, l->fxT, p)) {
        for (i = 0; i < 3; i++) {
            v[i] += p[i];
            v[3 + i] *= p[3 + i];
            v[6 + i] += p[6 + i];
        }
    }
    if (v[0] == 0.0f && v[1] == 0.0f && v[2] == 0.0f && v[3] == 1.0f && v[4] == 1.0f && v[5] == 1.0f &&
        v[6] == 0.0f && v[7] == 0.0f && v[8] == 0.0f) {
        return 0;
    }
    {
        const float d = 3.14159265f / 180.0f;
        const float cx = cosf(v[0] * d), sx = sinf(v[0] * d), cy = cosf(v[1] * d), sy = sinf(v[1] * d),
                    cz = cosf(v[2] * d), sz = sinf(v[2] * d);
        /* R = Rz * Ry * Rx, then scaled per axis (columns), then the offset */
        const float r[3][3] = {{cz * cy, cz * sy * sx - sz * cx, cz * sy * cx + sz * sx},
                               {sz * cy, sz * sy * sx + cz * cx, sz * sy * cx - cz * sx},
                               {-sy, cy * sx, cy * cx}};
        int a, b;
        for (a = 0; a < 3; a++) {
            for (b = 0; b < 3; b++) {
                mtx[a][b] = r[a][b] * v[3 + b];
            }
            mtx[a][3] = v[6 + a];
        }
    }
    return 1;
}

/* the transform on top of the Pixl's model for host's place */
int pixlLookMtx(int host, int battle, int mapFx, float mtx[3][4]) {
    return lookMtx(look(host, battle), mapFx, mtx);
}

static void lookStepOne(Look* l) {
    float p[9];
    if (l->fx != 0) {
        l->fxT++;
        if (!preset(l->fx, l->fxT, p)) {
            l->fx = 0; /* (a one-shot preset over) */
        }
    }
}

static void lookStep(void) {
    int b, h;
    for (b = 0; b < 2; b++) {
        for (h = 1; h <= 7; h++) {
            lookStepOne(&sLook[b][h]);
        }
    }
    for (h = 1; h < ACTORS; h++) {
        lookStepOne(&sCompanionLook[h]);
    }
}

static void lookClear(int battle) {
    memset(sLook[battle ? 1 : 0], 0, sizeof(sLook[0]));
    if (!battle) {
        memset(sCompanionLook, 0, sizeof(sCompanionLook));
    }
}

/* ---------------------------------------------------------------- Mario's states */

static unsigned sState;
static int sActor; /* the runner whose Pixl code runs now: 0 the partner's (or none), 1 / 2 a companion's */

unsigned pixlState(void) {
    return sState;
}

void pixlStateSet(unsigned bits, int on) {
    if (sActor > 0) {
        return; /* (Mario's states are never a companion's move's) */
    }
    sState = on ? (sState | bits) : (sState & ~bits);
}

/* ---------------------------------------------------------------- the field ability */

static PixlField sField[ACTORS];
static int sActive[ACTORS]; /* the ability running (fieldFrame each frame) */
static int sStarted[ACTORS]; /* (the partner's) fieldStart said yes at the partner button (partyDoWork), the use not
                                begun yet */
/* a companion's anchor: its spot and facing as its move started (pixlFieldAnchor) */
static struct {
    float pos[3];
    float dir, dirTarget;
} sAnchor[ACTORS];
static unsigned sTicked[ACTORS]; /* (a companion's) the frame its runner last ran: one not run goes (pixlFrame) */
static unsigned sFrameNo;
static int sRideOn, sRideWhich; /* a riding Pixl's (pixlRideFrame, below) */

int pixlFieldRunning(void) {
    return sActive[0] || sStarted[0] ? sField[0].which : 0;
}

int pixlFieldActorNow(void) {
    return sActor;
}

/* (pixl_mario_pc.c's host contract) the running companion's partner place (1..7), 0 the partner's runner */
int pixlFieldActorHost(void) {
    return sActor > 0 ? sField[sActor].host : 0;
}

/* the runner running Pixl which (0 the partner's, its ride too; 1 / 2 a companion's), -1 none */
static int runningOn(int which) {
    int a;
    if (which <= 0) {
        return -1;
    }
    if (sRideOn && sRideWhich == which) {
        return 0;
    }
    for (a = 0; a < ACTORS; a++) {
        if ((sActive[a] || sStarted[a]) && sField[a].which == which) {
            return a;
        }
    }
    return -1;
}

/* a companion's runner on (1 / 2), 0 none */
static int companionOn(void) {
    int a;
    for (a = 1; a < ACTORS; a++) {
        if (sActive[a]) {
            return a;
        }
    }
    return 0;
}

void pixlFieldAnchor(const PixlField* f, float xyz[3]) {
    const int a = actorOf(f);
    const MarioWork* m = f != NULL && f->mario != NULL ? f->mario : marioGetPtr();
    if (a > 0) {
        xyz[0] = sAnchor[a].pos[0];
        xyz[1] = sAnchor[a].pos[1];
        xyz[2] = sAnchor[a].pos[2];
    } else if (m != NULL) {
        xyz[0] = m->position.x;
        xyz[1] = m->position.y;
        xyz[2] = m->position.z;
    } else {
        xyz[0] = xyz[1] = xyz[2] = 0.0f;
    }
}

float pixlFieldDir(const PixlField* f, int target) {
    const int a = actorOf(f);
    const MarioWork* m = f != NULL && f->mario != NULL ? f->mario : marioGetPtr();
    if (a > 0) {
        return target ? sAnchor[a].dirTarget : sAnchor[a].dir;
    }
    return m == NULL ? 0.0f : target ? m->displayDirectionTarget : m->displayDirection;
}

static void endUse(PartyEntry* party) {
    if (party != NULL) {
        partyChgRunMode(party, 2);
        partyChgMoveMode(party, 0);
        partyChgMot(party, 0);
        partyChgPoseId(party, 1);
        party->flags &= ~(PARTY_FLAG_IS_BEING_USED | PARTY_FLAG_DISABLE_FLOORS | PARTY_FLAG_FORCE_FALL);
    }
}

/* runner a's ability ends (0 the partner's, 1 / 2 a companion's) */
static void stopActor(int a, const char* why) {
    PixlField* f = &sField[a];
    const PixlDef* d = pixlDef(f->which);
    const int was = sActive[a] || sStarted[a];
    const int prev = sActor;
    sActor = a;
    /* (also when cut between its fieldStart and its first frame: a start's marioKeyOff, Fleep's, Cudge's, Thudley's,
       is counted and only its fieldEnd gives it back) */
    if (was && d != NULL && d->fieldEnd != NULL) {
        d->fieldEnd(f);
    }
    pixlSfxStopLoops(); /* (an SPM loop the Pixl left playing: never past its ability; this runner's) */
    sActor = prev;
    if (was && a > 0) {
        pixlLog(f->which, "field ability ends (%s; player %d's companion)", why, a + 2);
    } else if (was) {
        pixlLog(f->which, "field ability ends (%s)", why);
    }
    if (a > 0) {
        memset(&sCompanionLook[a], 0, sizeof(sCompanionLook[a]));
    } else {
        if (d != NULL) {
            pixlStateSet(d->stateWhileUsing, 0);
        }
        lookAnim(look(f->host, 0), NULL, 0);
        lookFx(look(f->host, 0), 0);
        {
            static const float kZero[9] = {0};
            lookRaw(look(f->host, 0), kZero);
        }
    }
    sActive[a] = 0;
    sStarted[a] = 0;
}

static void stop(const char* why) {
    stopActor(0, why);
}

/* marioUseParty's / marioUsePartyMain's pre-hooks (log only): why the game itself let a partner-button press go before
   it reached partyDoWork (pixlFieldButton), once per press while a Pixl is out (Piccolo's first X did nothing and
   nothing was logged). "main" 1: the 5-frame wait after the press was cancelled (the keys went off). */
void pixlFieldButtonWhy(int main) {
    MarioWork* m = marioGetPtr();
    const int host = hostOutField();
    const int which = host >= 1 && host <= 7 ? portSpmPixlOnHost(host) : 0;
    PartyEntry* party;
    const char* why = NULL;
    if (which == 0 || m == NULL) {
        return;
    }
    if (main) {
        if ((m->trigFlags & MARIO_TRIG_FLAG_USE_PARTNER) && marioKeyOffChk()) {
            pixlLog(which, "button: the wait after the press cancelled (Mario's keys off)");
        }
        return;
    }
    if (!(m->buttonTrg & PAD_BUTTON_X) || (m->trigFlags & MARIO_TRIG_FLAG_USE_PARTNER)) {
        return;
    }
    party = partyGetPtr(marioGetPartyId());
    if (N_marioChkUseParty()) {
        why = "N_marioChkUseParty";
    } else if (party != NULL && party->runMode == 3) {
        why = "the partner is in use (run mode 3)";
    } else if (m->currPartySlotId[0] < 0) {
        why = "no partner out";
    } else if (N_fbatPreventMarioEventChk()) {
        why = "a field battle is starting";
    } else if ((m->flags & (MARIO_FLAG_IS_JUMPING | MARIO_FLAG_IS_FALLING)) || m->airTimer != 0) {
        why = "Mario is in the air";
    } else if (m->currMotionId != MARIO_MOTION_STAY && m->currMotionId != MARIO_MOTION_WALK &&
               m->currMotionId != MARIO_MOTION_DASH) {
        pixlLog(which, "button: the game let it go (Mario's motion %d)", (int)m->currMotionId);
        return;
    } else if ((m->dispFlags & MARIO_DISP_FLAG_SLIT) || (party != NULL && party->slitOn == 1)) {
        why = "a slit";
    } else if (party != NULL && (party->flags & PARTY_FLAG_IS_BEING_USED)) {
        why = "the host's in-use flag";
    }
    if (why != NULL) {
        pixlLog(which, "button: the game let it go (%s)", why);
    }
}

/* the partner button (partyDoWork's pre-hook): 1 handled with *ok its answer (0: the buzzer) */
int pixlFieldButton(int* ok) {
    const int host = hostOutField();
    const int which = host >= 1 && host <= 7 ? portSpmPixlOnHost(host) : 0;
    const PixlDef* d = pixlDef(which);
    PartyEntry* party;
    if (which == 0 || portReplayActive()) {
        return 0;
    }
    if (d == NULL || d->fieldMode == PIXL_FIELD_NONE) {
        *ok = 0;
        pixlLog(which, "no field ability yet (the buzzer)");
        return 1;
    }
    if (d->fieldMode == PIXL_FIELD_RIDE) {
        return 0; /* (Yoshi's own ride logic; the Pixl's frame on top: pixlFrame) */
    }
    party = partyGetPtr(marioGetPartyId());
    if (party == NULL || (party->runMode != 0 && party->runMode != 1 && party->runMode != 2) || sActive[0]) {
        pixlLog(which, "button: the game's own answer (run mode %d%s)", party != NULL ? (int)party->runMode : -1,
                sActive[0] ? ", already on" : "");
        return 0; /* (the game's own answer) */
    }
    if (companionOn() > 0) {
        /* (one field move at a time in the party; the same Pixl never twice: its file's statics are one) */
        const int a = companionOn();
        *ok = 0;
        pixlLog(which, "button: player %d's companion's %s runs (%s; the buzzer)", a + 2,
                portSpmPixlName(sField[a].which), sField[a].which == which ? "the same Pixl" : "one at a time");
        return 1;
    }
    memset(&sField[0], 0, sizeof(sField[0]));
    sField[0].which = which;
    sField[0].host = host;
    sField[0].party = party;
    sField[0].mario = marioGetPtr();
    if (d->fieldStart != NULL && !d->fieldStart(&sField[0])) {
        *ok = 0;
        pixlLog(which, "field ability refused");
        return 1;
    }
    sStarted[0] = 1;
    pixlLog(which, "field ability starts");
    return 0; /* (the game puts the partner in its use mode: the use hook below runs the Pixl's) */
}

int pixlFieldUse(struct PartyEntry* party, int host) {
    const int which = host >= 1 && host <= 7 && gp != NULL && !gp->inBattle ? portSpmPixlOnHost(host) : 0;
    const PixlDef* d = pixlDef(which);
    if (which == 0 || party == NULL || portReplayActive()) {
        return 0;
    }
    if (d != NULL && d->fieldMode == PIXL_FIELD_RIDE) {
        return 0;
    }
    if (party->runMode != 3) {
        /* (goodbye's call to finish the ability, partyGoodbyeMain: the Pixl's is cut) */
        if (sActive[0] || sStarted[0]) {
            stop("goodbye");
        }
        return 1;
    }
    if (party->trigFlags & PARTY_TRIG_FLAG_CHG_RUN_MODE) {
        party->trigFlags &= ~PARTY_TRIG_FLAG_CHG_RUN_MODE;
        if (!sStarted[0] || d == NULL || d->fieldMode != PIXL_FIELD_OWN) {
            endUse(party);
            stop("not started");
            return 1;
        }
        sStarted[0] = 0;
        sActive[0] = 1;
        sField[0].party = party;
        sField[0].frame = 0;
        pixlStateSet(d->stateWhileUsing, 1);
    }
    if (!sActive[0] || d == NULL || d->fieldFrame == NULL) {
        endUse(party);
        stop("no frame");
        return 1;
    }
    sField[0].mario = marioGetPtr();
    if (d->fieldFrame(&sField[0]) == PIXL_DONE) {
        stop("done");
        endUse(party);
        return 1;
    }
    sField[0].frame++;
    /* party.c marks the host used every run-mode-3 frame, and marioChkKey holds Mario still while Flurrie, Vivian or
       Ms. Mowz is used: a Pixl's ability walks with Mario (one that wants him still calls marioKeyOff itself); run
       mode 3 still refuses a second use */
    party->flags &= ~PARTY_FLAG_IS_BEING_USED;
    return 1;
}

/* Yoshi's ride with a PIXL_FIELD_RIDE Pixl in his place (yoshi_use's post-hook): its frame on top, every frame */
/* a riding Pixl (Carrie, Dashell): fieldStart once Mario is on (Yoshi's ride motion), fieldFrame each frame of the
   ride, fieldEnd when it returns PIXL_DONE or the ride stops being run (pixlRideCut from pixlFrame) */
static unsigned sRideLast;

static void rideEnd(const char* why) {
    const PixlDef* d = pixlDef(sRideWhich);
    if (sRideOn && d != NULL && d->fieldEnd != NULL) {
        d->fieldEnd(&sField[0]);
    }
    pixlSfxStopLoops();
    if (sRideOn) {
        pixlLog(sRideWhich, "field ability ends (%s)", why);
    }
    sRideOn = 0;
}

void pixlRideFrame(struct PartyEntry* party) {
    const int which = party != NULL && gp != NULL && !gp->inBattle ? portSpmPixlOnHost(party->currentMemberId) : 0;
    const PixlDef* d = pixlDef(which);
    MarioWork* mario = marioGetPtr();
    if (d == NULL || d->fieldMode != PIXL_FIELD_RIDE || d->fieldFrame == NULL || portReplayActive() || mario == NULL) {
        return;
    }
    if (sRideOn && sRideWhich != which) {
        rideEnd("another Pixl");
    }
    sRideLast = sFrameNo;
    if (!sRideOn) {
        if (mario->currMotionId != MARIO_MOTION_YOSHI) {
            return; /* (not on yet: Yoshi's mount is still running) */
        }
        memset(&sField[0], 0, sizeof(sField[0]));
        sField[0].which = which;
        sField[0].host = party->currentMemberId;
        sField[0].party = party;
        sField[0].mario = mario;
        if (d->fieldStart != NULL && !d->fieldStart(&sField[0])) {
            return;
        }
        sRideOn = 1;
        sRideWhich = which;
        pixlStateSet(d->stateWhileUsing, 1);
        pixlLog(which, "field ability starts (ride)");
    }
    sField[0].party = party;
    sField[0].mario = mario;
    if (d->fieldFrame(&sField[0]) == PIXL_DONE) {
        rideEnd("done");
        return;
    }
    sField[0].frame++;
}

/* ---------------------------------------------------------------- players 3 and 4's companions */

/* the partner (1..7) a field entry is, its follower form too; 0 none */
static int entryHost(const PartyEntry* party) {
    int id = party != NULL ? party->currentMemberId : 0;
    if (id >= PARTY_MEMBER_GOOMBELLA_FOLLOWER && id <= PARTY_MEMBER_MS_MOWZ_FOLLOWER) {
        id = id - PARTY_MEMBER_GOOMBELLA_FOLLOWER + PARTY_MEMBER_GOOMBELLA;
    }
    return id >= PARTY_MEMBER_GOOMBELLA && id <= PARTY_MEMBER_MS_MOWZ ? id : 0;
}

/* runner a's companion still stands where it started: its party slot's entry, the same partner, not the partner
   out with Mario (a trade of places, a goodbye, a room's reload) */
static int companionHere(int a) {
    const PixlField* f = &sField[a];
    const PartyEntry* party = f->party;
    return party != NULL && party->currentSlotId >= 0 && party->currentSlotId < PORT_PARTY_SLOTS &&
           partyGetPtr(party->currentSlotId) == party && entryHost(party) == f->host &&
           party != partyGetPtr(marioGetPartyId());
}

int pixlCompanionPress(int h, struct PartyEntry* companion, int pixl) {
    const PixlDef* d = pixlDef(pixl);
    const int host = entryHost(companion);
    PixlField* f;
    int a, ok;
    if (h < 1 || h >= ACTORS || companion == NULL || d == NULL) {
        return 0;
    }
    if (sActive[h]) {
        /* its own move running: the press is that move's (Boomer's second press, read through pixlPadPressed) */
        return sField[h].which == pixl && sField[h].party == companion;
    }
    if (gp == NULL || gp->inBattle || marioGetPtr() == NULL || portReplayActive()) {
        pixlLog(pixl, "player %d's companion: no field ability now (the buzzer)", h + 2);
        return 0;
    }
    if (host == 0 || portSpmPixlHost(pixl) != host) {
        pixlLog(pixl, "player %d's companion (partner %d) isn't its place (the buzzer)", h + 2, host);
        return 0;
    }
    if (d->fieldMode != PIXL_FIELD_OWN || !d->companionOk) {
        pixlLog(pixl, "player %d's companion: %s (the buzzer)", h + 2,
                d->fieldMode == PIXL_FIELD_RIDE ? "a ride carries Mario: from the partner's place only"
                                                : "its field ability is Mario's own, not a companion's");
        return 0;
    }
    if ((a = runningOn(pixl)) >= 0) {
        /* the same Pixl never twice at once: its file's statics are one */
        if (a == 0) {
            pixlLog(pixl, "player %d's companion: already running from the partner's place (the buzzer)", h + 2);
        } else {
            pixlLog(pixl, "player %d's companion: already running from player %d's (the buzzer)", h + 2, a + 2);
        }
        return 0;
    }
    if (sActive[0] || sStarted[0] || sRideOn || companionOn() > 0) {
        pixlLog(pixl, "player %d's companion: another Pixl's ability runs (one at a time: the buzzer)", h + 2);
        return 0;
    }
    f = &sField[h];
    memset(f, 0, sizeof(*f));
    f->which = pixl;
    f->host = host;
    f->party = companion;
    f->mario = marioGetPtr();
    f->actor = h;
    sAnchor[h].pos[0] = companion->position.x;
    sAnchor[h].pos[1] = companion->position.y;
    sAnchor[h].pos[2] = companion->position.z;
    sAnchor[h].dir = companion->displayDirection;
    sAnchor[h].dirTarget = companion->displayDirectionTarget;
    memset(&sCompanionLook[h], 0, sizeof(sCompanionLook[h]));
    sActor = h;
    ok = d->fieldStart == NULL || d->fieldStart(f);
    sActor = 0;
    if (!ok) {
        memset(&sCompanionLook[h], 0, sizeof(sCompanionLook[h]));
        pixlLog(pixl, "field ability refused (player %d's companion)", h + 2);
        return 0;
    }
    sActive[h] = 1;
    sTicked[h] = sFrameNo;
    pixlLog(pixl, "field ability starts (player %d's companion, at %.0f %.0f %.0f)", h + 2, sAnchor[h].pos[0],
            sAnchor[h].pos[1], sAnchor[h].pos[2]);
    return 1;
}

void pixlCompanionFrame(void) {
    int h;
    for (h = 1; h < ACTORS; h++) {
        PixlField* f = &sField[h];
        const PixlDef* d = pixlDef(f->which);
        int r;
        if (!sActive[h]) {
            continue;
        }
        if (gp == NULL || gp->inBattle) {
            stopActor(h, "a battle");
            continue;
        }
        if (d == NULL || d->fieldFrame == NULL) {
            stopActor(h, "no frame");
            continue;
        }
        if (!companionHere(h)) {
            stopActor(h, "the companion left");
            continue;
        }
        sTicked[h] = sFrameNo;
        f->mario = marioGetPtr();
        sActor = h;
        r = d->fieldFrame(f);
        sActor = 0;
        if (r == PIXL_DONE) {
            stopActor(h, "done");
        } else {
            f->frame++;
        }
    }
}

void pixlCompanionStop(int h, const char* why) {
    if (h >= 1 && h < ACTORS && sActive[h]) {
        stopActor(h, why != NULL ? why : "stopped");
    }
}

int pixlCompanionRunning(int h) {
    return h >= 1 && h < ACTORS && sActive[h] ? sField[h].which : 0;
}

/* the runner whose companion party is, 0 none */
static int companionActor(const PartyEntry* party) {
    int h;
    for (h = 1; party != NULL && h < ACTORS; h++) {
        if (sActive[h] && sField[h].party == party) {
            return h;
        }
    }
    return 0;
}

int pixlCompanionAnimFor(const struct PartyEntry* party, int which, const char* want, const char** anim, int* fx,
                         int* override) {
    const int a = companionActor(party);
    *override = 0;
    if (a > 0 && sField[a].which == which && sCompanionLook[a].anim[0] != '\0') {
        *anim = sCompanionLook[a].anim;
        *fx = 0;
        *override = sCompanionLook[a].loop ? 1 : 2;
        return 1;
    }
    return pixlAnimOf(which, want, anim, fx);
}

int pixlCompanionLookMtx(const struct PartyEntry* party, int mapFx, float mtx[3][4]) {
    const int a = companionActor(party);
    return a > 0 ? lookMtx(&sCompanionLook[a], mapFx, mtx) : 0;
}

void pixlCompanionAnimEnded(const struct PartyEntry* party) {
    const int a = companionActor(party);
    Look* l = a > 0 ? &sCompanionLook[a] : NULL;
    if (l != NULL && l->anim[0] != '\0' && !l->loop) {
        l->ended = 1;
    }
}

int pixlCompanionPlaced(const struct PartyEntry* party) {
    return companionActor(party) != 0;
}

/* ---------------------------------------------------------------- messages, input */

void pixlMsg(const char* tag, const char* english) {
#ifdef PORT_MODS
    if (tag != NULL && english != NULL) {
        portModsSetMessage(tag, portTrGame(english));
    }
#else
    (void)tag;
    (void)english;
#endif
}

/* (a companion's move reads its own player's controller: helper h's is controller h + 1, second_player_pc.c's) */
unsigned pixlPadHeld(void) {
    return keyGetButton(sActor > 0 ? (u32)sActor + 1u : 0u);
}

int pixlPing(float xyz[3]) {
    return xyz != NULL && sActor == 0 && portPingNewest(0, xyz); /* (player 1's: never a companion's) */
}

unsigned pixlPadPressed(void) {
    return keyGetButtonTrg(sActor > 0 ? (u32)sActor + 1u : 0u);
}

/* ---------------------------------------------------------------- each frame */

void pixlGatesFrame(void);  /* pixl_gates_pc.c */
void pixlMarioFrame(void);  /* pixl_mario_pc.c */
void pixlEmitFrame(void);
void pixlBattleFrame(void); /* pixl_battle_pc.c */
void pixlBattleInit(void);
void pixlSoundInit(void);   /* pixl_sound_pc.c */

void pixlInit(void) {
    static int sDone;
    int i;
    if (sDone) {
        return;
    }
    sDone = 1;
    for (i = 1; i < PIXL_COUNT; i++) {
        const PixlDef* d = pixlDef(i);
        if (d != NULL && d->init != NULL) {
            d->init();
        }
    }
    pixlBattleInit();
    pixlSoundInit();
}

void pixlFrame(void) {
    static int sWasBattle;
    const int battle = gp != NULL && gp->inBattle;
    const int which = pixlOut();
    const PixlDef* d = pixlDef(which);
    pixlInit();
    if (battle != sWasBattle) {
        lookClear(!battle); /* (the place left: its overrides go) */
        sWasBattle = battle;
    }
    if (sActive[0] || sStarted[0]) {
        const PartyEntry* party = partyGetPtr(marioGetPartyId());
        if (battle || which != sField[0].which || party == NULL || (sActive[0] && party->runMode != 3)) {
            stop(battle ? "a battle" : "cut");
        }
    }
    {
        /* a companion's: a battle, or its runner not run (coop_abilities_pc.c stopped calling: never left on) */
        int h;
        for (h = 1; h < ACTORS; h++) {
            if (sActive[h] && (battle || sFrameNo - sTicked[h] > 2u)) {
                stopActor(h, battle ? "a battle" : "not run");
            }
        }
    }
    if (which == 0 && !battle) {
        sState = 0;
    }
    if (!battle && d != NULL) {
        PixlField pf;
        PartyEntry* party = partyGetPtr(marioGetPartyId());
        if (d->fieldPassive != NULL && party != NULL) {
            memset(&pf, 0, sizeof(pf));
            pf.which = which;
            pf.host = party->currentMemberId;
            pf.party = party;
            pf.mario = marioGetPtr();
            /* (a running count for the passives' "every N frames": Tippi's and Tiptron's mark sparks, Barry's
               arrows. A 0 every frame made them fire every frame: a spark ring a frame, the effect pool's 512
               entries full in seconds, 11-21) */
            pf.frame = (int)sFrameNo;
            d->fieldPassive(&pf);
        }
    }
    sFrameNo++;
    if (sRideOn && (battle || sFrameNo - sRideLast > 2)) {
        rideEnd(battle ? "a battle" : "the ride stopped");
    }
    lookStep();
    pixlMarioFrame();
    pixlEmitFrame();
    pixlGatesFrame();
    pixlBattleFrame();
    portFlip3dFrame(); /* (Tippi's Flip to 3D: its turn, its flip back by itself, its button) */
}
