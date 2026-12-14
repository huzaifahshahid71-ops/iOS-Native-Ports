/* ---- Passing the room on: the host hand-off (0.6.0; included by statesync_pc.c after statesync_modes_pc.inc) ----
 *
 * port/include/port/statesync.h's portStateSyncHandoff*, docs/STATE_SYNC.md "Passing the room on". (Since protocol 5
 * every guest's mirror is the host's world exactly, so a guest can also take over when the host is gone: succession,
 * at the end of this file. The hand-off below, a Lab, moves the host's own save as well.) At a calm moment (the
 * field, no battle, no scene, no menu) the host holds its world still, sends its save as it stands to the guest it
 * chose, and that guest's game loads it and takes the relay's host place.
 *
 * What moves is two identities, never anything the other games must learn:
 * - the host's: its session id and its relay ticket. The new host opens the room with both (as a host's game opened
 *   again after a crash does, online_resume_pc.c), so the relay gives it the host place at once, closing the old
 *   host's connection ("Replaced", 4000: the atomic switch), and every other game sees its host come back, the same
 *   session, its players' places and seats kept (the new host has their session ids by place);
 * - the new host's old place: its session id (and ticket), which the old host takes, joining as a guest.
 * So players 3 and 4 need nothing new (an older version plays on), but the one taking the room must have this:
 * each game says so to the host (HO_CAN) as it links.
 *
 * The steps (M_HANDOFF words, reliable, between the host and a guest only: never passed on, the answer carries a
 * ticket). The host: asked (PENDING) -> a calm moment: world held, HO_OFFER with the save (OFFERED) -> HO_ACCEPT:
 * HO_GO to every guest, its relay connection held (GOING) -> that connection closed (the new host took the place)
 * -> joins the new host as a guest in its old place (GUESTING) -> in: HO_DONE. The taker: HO_OFFER -> calm and
 * able: HO_ACCEPT (ACCEPTED) -> HO_GO: its session left quietly, the save loaded, the room hosted (NEWHOST).
 * Drops: no answer or a refusal -> the host goes on (a refusal says why); no take within a few seconds of the go ->
 * HO_CANCEL, the host goes on, its guests never lost it; the new host gone before the old host is in its room ->
 * after HOLD_GUEST_MS the old host hosts again with its own session and ticket (the others see their host come back:
 * the same session); a late take after a cancel or a revert is followed once (the place is the taker's), never
 * fought over. A phone's app going to the background sends the offer and the go in one (HO_OFFER, auto): it can't
 * wait for answers there. The others wait as for any host's return (the host-wait window, its Leave). */

#define HO_VERSION 1
/* (HO_SUCC, HO_SUCC_GO: succession, below; never behind the hand-off's Lab) */
enum { HO_CAN = 1, HO_OFFER, HO_ACCEPT, HO_REFUSE, HO_GO, HO_CANCEL, HO_DONE, HO_SUCC, HO_SUCC_GO };
/* why a taker said no, or the host called it off */
enum { HO_WHY_NONE, HO_WHY_BUSY, HO_WHY_NOT_PLAYING, HO_WHY_BAD, HO_WHY_TIMEOUT };
enum { HO_IDLE, HO_PENDING, HO_OFFERED, HO_GOING, HO_CANCELLED, HO_GUESTING, HO_REVERTED, HO_ACCEPTED, HO_NEWHOST,
       HO_MOVING };

/* the offer's bytes: kind, version, flags (1 auto: it's its own go; 2 the host leaves), the taker's player number,
   the host's session id, its relay ticket, its players' session ids by place, its room list's name, the seats
   (the player in seats 1-4, the host's numbering; 0x80 a second controller's), the save's length, the save */
#define HO_AT_FLAGS 2
#define HO_AT_TO 3
#define HO_AT_NONCE 4
#define HO_AT_TICKET 12
#define HO_AT_PEERS 60
#define HO_AT_LIST 84
#define HO_AT_SEATS 116
#define HO_AT_LEN 124
#define HO_HEAD 128
#define HO_TICKET 48
#define HO_LIST 32
/* the answer: kind, the taker's place (1 a peer's), its session id, its relay ticket */
#define HO_ACCEPT_LEN (10 + HO_TICKET)

#define HO_CALM_WAIT_MS 60000ull  /* asked: a calm moment within this, or it's dropped */
#define HO_ANSWER_MS 10000ull     /* offered: an answer within this */
#define HO_TAKE_MS 12000ull       /* gone: the new host in the place within this, else called off */
#define HO_LATE_MS 60000ull       /* called off or hosting again: a late take still followed this long */
#define HO_GO_WAIT_MS 15000ull    /* the taker: the go within this after its yes */
#define HO_GO_BUSY_MS 8000ull     /* the taker, busy as the go came: free within this (under HO_TAKE_MS), else no */
#define HO_RETRY_MS 1500ull       /* the host: a busy taker's no, offered again no sooner than this */
#define HO_CONFIRM_MS 30000ull    /* the new host: its place its own for good after this (or the old host in) */
#define HO_MOVING_MS 180000ull    /* another guest: the move said on screen at most this long */

int portCardSnapshot(void* image);                  /* cardmgr.c: the running game as a save image */
int portCardLoadSlotImage(int slot, const void* image); /* cardmgr.c */
int portCardSlotHold(int slot, int keep);           /* cardmgr.c */
void portContinueGame(int slot);                    /* seq_load.c */
#define HO_SLOT 3 /* the card slot the room's save is loaded through, in memory only (kept and put back) */

static struct {
    int phase;
    unsigned long long at; /* the phase's start (ssNetMs) */
    int to;                /* the host: the player taking it; the taker: its own old number; a mover: the new host's */
    int leave, autoGo;
    int can[SS_PLAYERS + 1]; /* the host: that player's game can take a room (HO_CAN's version) */
    int canSent;             /* a guest: its HO_CAN went to this host link */
    int held;                /* the host's world held still (the offer's save is the world) */
    /* the old host: its session as it was (host again), the seats, its room's code and list name */
    SsNetResume mine;
    int seats[5];
    char code[16];
    char list[HO_LIST];
    /* the old host: the taker's old place (it goes there); the taker: its own (it goes back there if it loses) */
    uint64_t placeNonce;
    char placeTicket[HO_TICKET];
    int placePeer;
    /* the taker: the offer */
    uint8_t image[PORT_CARD_SLOT_SIZE];
    uint64_t hostNonce;
    char hostTicket[HO_TICKET];
    uint64_t peers[SS_PLAYERS - 1];
    /* names as shown (the game's encoding), and the new host's as it came (UTF-8, the wait window's) */
    char toName[SS_NAME * 2], fromName[SS_NAME * 2];
    char toUtf8[SS_NAME];
    char owner[SS_NAME]; /* the adventure's host as it came (UTF-8): the new host's saves are kept under it */
    int confirmed;
    int reverted;  /* the old host: hosting again once already (a second take is followed, never fought) */
    int linkLost;  /* a mover: the host's link went (the move under way) */
    int takeNow;   /* the taker: the go came (or the offer was its own go): the room taken at the frame's step */
    int world;    /* the adventure in memory came with the room: its saves go to the co-op copies */
    int took;     /* the taker, hosting the room it took: its old host back in the place ("Replaced") steps it down */
    unsigned tookReplaced; /* ... ssNetReplaced() as it took it */
    /* (onlhand 12-09) the taker: the go came while it was busy (a menu, a scene, a battle): it takes the room as
       soon as it's free (since goAt, at most HO_GO_BUSY_MS), never a no for a passing moment */
    int goWait;
    unsigned long long goAt;
    /* the host: asked at askedAt (the calm-moment window runs from there across retries); a busy taker's no asks
       again at the next calm moment from retryAt on, retries the times so far */
    unsigned long long askedAt, retryAt;
    int retries;
    unsigned overs; /* tests: the hand-off steps that end one here, moved or not (wait_peer handoff_over) */
} H;

/* (statesync_pc.c's portStateSyncPeerShows "handoff_over": declared there) */
static unsigned hoOvers(void) {
    return H.overs;
}

static const char* const kHoPhase[] = {"idle", "asked", "offered", "going", "called off", "joining as a guest",
                                       "hosting again", "said yes", "the new host", "moving"};

static void hoCrashTest(const char* when);

static void hoPhase(int phase) {
    if (phase != H.phase) {
        ssLog("handoff: %s -> %s", kHoPhase[H.phase], kHoPhase[phase]);
        /* (an end as this game sees it: back to idle, the taker hosting, the old host a guest or hosting again,
           the host's call-off) */
        if (phase == HO_IDLE || phase == HO_NEWHOST || phase == HO_GUESTING || phase == HO_REVERTED ||
            phase == HO_CANCELLED) {
            H.overs++;
        }
    }
    H.phase = phase;
    H.at = ssNetMs();
    if (phase != HO_ACCEPTED) {
        H.goWait = 0;
    }
}

static int hoTestOff(void) {
    /* tests: $TTYD_SYNC_HANDOFF_OFF=1 plays a game from before the hand-off (never says it can, never answers) */
    const char* v = getenv("TTYD_SYNC_HANDOFF_OFF");
    /* (and the hand-off a Lab switched off: port/include/port/labs.h) */
    return (v != NULL && *v == '1') || !portLabOn("handoff");
}

static unsigned long long hoEnvMs(const char* name, unsigned long long dflt) {
    const char* v = getenv(name);
    return v != NULL && atoi(v) > 0 ? (unsigned long long)atoi(v) * 1000ull : dflt;
}

/* the old host, in the new host's room: not there within this, it hosts again ($TTYD_SYNC_HANDOFF_REVERT=<s>) */
static unsigned long long hoRevertMs(void) {
    return hoEnvMs("TTYD_SYNC_HANDOFF_REVERT", 20000ull);
}

static void hoPut64(uint8_t* p, uint64_t v) {
    int i;
    for (i = 0; i < 8; i++) {
        p[i] = (uint8_t)(v >> (8 * i));
    }
}

static uint64_t hoGet64(const uint8_t* p) {
    uint64_t v = 0;
    int i;
    for (i = 7; i >= 0; i--) {
        v = (v << 8) | p[i];
    }
    return v;
}

static size_t hoLen(const char* s, size_t cap) {
    size_t n = 0;
    while (n < cap && s[n] != '\0') {
        n++;
    }
    return n;
}

static void hoText(uint8_t* at, size_t cap, const char* s) {
    memset(at, 0, cap);
    memcpy(at, s, hoLen(s, cap - 1));
}

/* a text field of the message (not trusted: at most cap bytes, maybe not ended) */
static void hoTextGet(char* out, size_t size, const uint8_t* at, size_t cap) {
    const size_t n = hoLen((const char*)at, cap);
    snprintf(out, size, "%.*s", (int)(n < size ? n : size - 1), (const char*)at);
}

static void hoWord(int to, int kind, int a) {
    uint8_t m[2];
    m[0] = (uint8_t)kind;
    m[1] = (uint8_t)a;
    ssNetSendRelTo(to, SS_R_HANDOFF_WORD, m, sizeof(m));
}

/* a player's name as shown, for the notices (the game's encoding) */
static void hoName(int p, char* out, size_t size) {
    portStateSyncPlayerNameShown(p, out, size);
    if (out[0] == '\0') {
        snprintf(out, size, "%s", portTrGame(p == 1 ? "The host" : "A player"));
    }
}

/* a notice over the picture with one or two names in it (English format, translated here) */
static void hoNotice(const char* fmt, const char* a, const char* b) {
    static char sLine[4][SS_NAME * 4 + 96];
    static int sAt;
    char* line = sLine[sAt++ % 4]; /* (a notice keeps the pointer: a few in a row each their own) */
    snprintf(line, sizeof(sLine[0]), portTrGame(fmt), a != NULL ? a : "", b != NULL ? b : "");
    portCoopNoticeMade(line); /* (already the player's language, a name filled in: not looked up again) */
    ssLog("handoff: said: %s", line);
}

/* the host's world held still while its save is the offer (the guest playing Mario's Start menu's way) */
static void hoHold(int on) {
    if (on && !H.held && gp != NULL && marioStGetSystemLevel() == 0) {
        marioStSystemLevel(4);
        marioCtrlOff2();
        partyCtrlOff();
        fbatChangeMode(7);
        H.held = 1;
        ssLog("handoff: the host's world held still (its save is the offer)");
    } else if (!on && H.held) {
        if (gp != NULL && marioStGetSystemLevel() == 0xF) {
            fbatChangeMode(1);
            marioCtrlOn2();
            partyCtrlOn();
            marioStSystemLevel(0);
        }
        H.held = 0;
        ssLog("handoff: the world goes on");
    }
}

/* the host: a calm moment (the field, no battle, no scene or talk, no menu, no seat change waiting, nobody's
   battle), else 0 */
static int hoHostCalm(void) {
    int p;
    if (gp == NULL || G.seq != SEQ_GAME || seqCheckSeq() || gp->inBattle || ssBattleHeld() || ssBattleBusy() ||
        !marioChkKey() || !marioChkCtrl() || winCheck() || portStateSyncCoopMarioMenuHeld() || C.pendOn ||
        ssScenePulled() || portOnlineEndUp()) {
        return 0;
    }
    for (p = 2; p <= SS_PLAYERS; p++) {
        if (present(p) && (G.pl[p].info.inBattle || G.pl[p].info.seq != SEQ_GAME)) {
            return 0; /* (a guest loading a room or in a battle of its own: never mid-way) */
        }
    }
    return 1;
}

/* the taker: calm here too, and in the host's world (its save is what it plays from now) */
static int hoTakerCalm(void) {
    return gp != NULL && G.seq == SEQ_GAME && !seqCheckSeq() && !gp->inBattle && !ssBattleHeld() && !ssBattleBusy() &&
           !winCheck() && !ssScenePulled() && !portOnlineEndUp() && portStateSyncCoopGuest() && C.was;
}

int portStateSyncHandoffHeld(void) {
    return H.held;
}

int portStateSyncHandoffBusy(void) {
    return G.on && H.phase != HO_IDLE && H.phase != HO_MOVING && H.phase != HO_CANCELLED &&
           !(H.phase == HO_NEWHOST && H.confirmed);
}

/* why that player can't take the room now (English), NULL it can; anyPhase: this game's own hand-off under way
   isn't a reason (it's the one asked) */
static const char* hoCheck(int player, int anyPhase) {
    const char* no = NULL;
    if (!G.on || !ssNetIsHost() || !ssNetConnected()) {
        no = "You're not hosting a room.";
    } else if (!portLabOn("handoff")) {
        /* (this host's own Lab: before, it fell through to the other player's "older version", which it isn't) */
        no = "Passing the room is in Labs: switch it on there first.";
    } else if (!ssNetRoom()) {
        no = "Only a room on the online service can be passed on: by address, your computer is the room.";
    } else if (!anyPhase && H.phase != HO_IDLE && !(H.phase == HO_NEWHOST && H.confirmed)) {
        no = "A hand-off is already under way.";
    } else if (player < 2 || player > SS_PLAYERS || !ssNetLinked(player) || !present(player)) {
        no = "That player isn't in the room.";
    } else if (G.pl[player].info.watch) {
        no = "That player is watching: only a player can take the room.";
    } else if (!coopTogether() || !coopPlayer(player)) {
        no = "Only the adventure together can be passed on, not a party game.";
    } else if (ssPlayerAway(player)) {
        no = "That player stepped away.";
    } else if (H.can[player] < 1) {
        no = "That player has Pass the room turned off in Online options, or is on an older version.";
    }
    return no;
}

int portStateSyncHandoffCan(int player, const char** why) {
    const char* no = hoCheck(player, 0);
    if (why != NULL) {
        *why = no;
    }
    return no == NULL;
}

int portStateSyncHandoff(int player, int thenLeave, const char** why) {
    if (G.on && ssNetIsHost()) {
        (void)portOnlineLabOr("handoff", "passing the room"); /* (off: "labs: handoff off: ..." once; refused below) */
    }
    if (!portStateSyncHandoffCan(player, why)) {
        ssLog("handoff: asked for player %d: no (%s)", player, why != NULL && *why != NULL ? *why : "?");
        return 0;
    }
    H.to = player;
    H.leave = thenLeave != 0;
    H.autoGo = 0;
    H.reverted = 0;
    H.retries = 0;
    H.retryAt = 0;
    hoName(player, H.toName, sizeof(H.toName));
    hoPhase(HO_PENDING);
    H.askedAt = H.at;
    ssLog("handoff: asked: the room to player %d at the next calm moment%s", player, H.leave ? ", then this player leaves" : "");
    return 1;
}

/* the host: an offer's head (and a succession record's): the host's session id, ticket, its players' ids by place,
   its list name, the seats (into H.seats too). 0: not a room's host now */
static int hoHead(uint8_t* m, int kind, int to, int flags) {
    int s;
    if (!ssNetResumeInfo(&H.mine) || !H.mine.room) {
        return 0;
    }
    memset(m, 0, HO_HEAD);
    m[0] = (uint8_t)kind;
    m[1] = HO_VERSION;
    m[HO_AT_FLAGS] = (uint8_t)flags;
    m[HO_AT_TO] = (uint8_t)to;
    hoPut64(m + HO_AT_NONCE, H.mine.nonce);
    hoText(m + HO_AT_TICKET, HO_TICKET, H.mine.ticket);
    for (s = 0; s < SS_PLAYERS - 1; s++) {
        hoPut64(m + HO_AT_PEERS + 8 * s, H.mine.peers[s]);
    }
    hoText(m + HO_AT_LIST, HO_LIST, ssNetListName());
    for (s = 1; s <= 4; s++) {
        H.seats[s] = holder(s) | (seatSub(s) ? 0x80 : 0);
        m[HO_AT_SEATS + s - 1] = (uint8_t)H.seats[s];
    }
    return 1;
}

/* the host: its save and room to the taker (auto: the go with it) */
static int hoOffer(int autoGo) {
    static uint8_t m[HO_HEAD + PORT_CARD_SLOT_SIZE];
    const int b = H.to;
    uint32_t len = PORT_CARD_SLOT_SIZE;
    if (!hoHead(m, HO_OFFER, b, (autoGo ? 1 : 0) | (H.leave ? 2 : 0)) || !portCardSnapshot(H.image)) {
        ssLog("handoff: no save to offer (not in a file's game)");
        return 0;
    }
    portCardImageDropExtra(H.image); /* (this game's own Paper Cut block stays here: the taker's game is its own) */
    m[HO_AT_LEN] = (uint8_t)len;
    m[HO_AT_LEN + 1] = (uint8_t)(len >> 8);
    m[HO_AT_LEN + 2] = (uint8_t)(len >> 16);
    m[HO_AT_LEN + 3] = (uint8_t)(len >> 24);
    memcpy(m + HO_HEAD, H.image, PORT_CARD_SLOT_SIZE);
    snprintf(H.code, sizeof(H.code), "%s", H.mine.where);
    snprintf(H.list, sizeof(H.list), "%s", ssNetListName());
    /* (the taker's place, as this host knows it: its session id; its ticket comes with its yes) */
    H.placeNonce = b >= 2 ? H.mine.peers[b - 2] : 0;
    H.placeTicket[0] = '\0';
    H.placePeer = b >= 3;
    H.autoGo = autoGo;
    ssNetSendRelTo(b, SS_R_HANDOFF_WORD, m, sizeof(m));
    ssLog("handoff: the save and the room offered to player %d (%u bytes)%s; seats 1:%d 2:%d 3:%d 4:%d", b,
          (unsigned)sizeof(m), autoGo ? ", the go with it (the app goes to the background)" : "", H.seats[1],
          H.seats[2], H.seats[3], H.seats[4]);
    return 1;
}

/* the host: every guest told where the room goes (each takes it as the host coming back) */
static void hoGoAll(void) {
    int p;
    for (p = 2; p <= SS_PLAYERS; p++) {
        if (ssNetLinked(p)) {
            hoWord(p, HO_GO, H.to);
        }
    }
    ssNetHandoffHold(1);
    hoPhase(HO_GOING);
}

static void hoCancelAll(int why) {
    int p;
    for (p = 2; p <= SS_PLAYERS; p++) {
        if (ssNetLinked(p)) {
            hoWord(p, HO_CANCEL, why);
        }
    }
}

/* the session left for the hand-off: no goodbye to anyone, no "where now" window, the world as it is */
static void hoQuietLeave(void) {
    sHoQuiet = 1;
    portStateSyncLeave();
    sHoQuiet = 0;
}

/* the old host: the new host has the place; into its room as a guest in the taker's old place (or gone: Leave) */
static void hoBecomeGuest(void) {
    int ok;
    hoHold(0);
    hoQuietLeave();
    if (H.leave) {
        hoNotice("You passed the room to %s.", H.toName, NULL);
        hoPhase(HO_IDLE);
        return;
    }
    ssNetResumeSet(H.placeNonce, H.placeTicket, H.placePeer, NULL);
    K.welcomed = 1; /* (no "welcome back": this player is new in that place) */
    ok = portStateSyncJoin(H.code);
    ssLog("handoff: into player %d's old place as a guest (%s): %s", H.to, H.placePeer ? "a peer's" : "the guest's",
          ok ? "on" : portStateSyncNote());
    if (!ok) {
        hoNotice("Couldn't rejoin the room as a guest (%s).", portStateSyncNote(), NULL);
        hoPhase(HO_IDLE);
        return;
    }
    hoNotice("%s takes the room: you're a guest now.", H.toName, NULL);
    hoPhase(HO_GUESTING);
}

/* the old host: the new host never came; the room hosted again with this game's own session and ticket (the
   others see their host come back), every seat as it was */
static void hoRevert(void) {
    int p, s, ok;
    hoQuietLeave();
    memset(K.lastSeat, 0, sizeof(K.lastSeat));
    K.hostSeat = 0;
    for (s = 1; s <= 4; s++) {
        p = H.seats[s] & 0x7F;
        if (p == 1 && s >= 2) {
            K.hostSeat = s;
        } else if (p >= 2 && p <= SS_PLAYERS && !(H.seats[s] & 0x80) && K.lastSeat[p] == 0) {
            K.lastSeat[p] = s;
        }
    }
    ssNetResumeSet(H.mine.nonce, H.mine.ticket, 0, H.mine.peers);
    portStateSyncListAs(H.list[0] != '\0' ? H.list : NULL);
    snprintf(sHostCode, sizeof(sHostCode), "%s", H.code);
    ok = portStateSyncHost(0, 0);
    sHostCode[0] = '\0';
    ssLog("handoff: player %d's game never hosted the room: this game hosts it again (%s)", H.to,
          ok ? "on" : portStateSyncNote());
    if (!ok) {
        hoNotice("Couldn't host the room again (%s).", portStateSyncNote(), NULL);
        hoPhase(HO_IDLE);
        return;
    }
    ssNetHandoffHold(1); /* (a late take by the new host is followed, not fought: HO_REVERTED) */
    H.reverted = 1;
    hoNotice("%s didn't come: you host the room again.", H.toName, NULL);
    hoPhase(HO_REVERTED);
}

/* the taker: the room's save loaded, the room hosted with the old host's session and ticket */
static void hoTake(void) {
    SsNetResume own;
    int s, p, ok;
    const int b = H.to;
    if (!ssNetResumeInfo(&own) || !portCardSlotHold(HO_SLOT, 1)) {
        hoWord(1, HO_REFUSE, HO_WHY_BAD);
        hoPhase(HO_IDLE);
        return;
    }
    portCardImageDropExtra(H.image); /* (the host's own block, an older host's: never taken for this game's) */
    if (!portCardLoadSlotImage(HO_SLOT, H.image)) {
        portCardSlotHold(HO_SLOT, 0);
        ssLog("handoff: the host's save didn't load: said no");
        hoWord(1, HO_REFUSE, HO_WHY_BAD);
        hoPhase(HO_IDLE);
        return;
    }
    /* (this game's own place, for if the old host takes the room back: back there as a guest) */
    H.placeNonce = own.nonce;
    snprintf(H.placeTicket, sizeof(H.placeTicket), "%s", own.ticket);
    H.placePeer = own.asPeer;
    snprintf(H.code, sizeof(H.code), "%s", own.where);
    snprintf(H.owner, sizeof(H.owner), "%s", portStateSyncPlayerName(1));
    worldCarryTake(); /* (the mirror: the world this game hosts from, at the old host's revision) */
    hoQuietLeave();
    /* the seats in the new numbering: the host and this game swap numbers (1 <-> b), and so their seats: this game,
       the room's host now, takes the old host's seat (Mario's, as a host has) and the old host this game's, a guest
       like any other. Players 3 and 4 keep theirs. (Before, each seat stayed with its player: the new host walked
       the partner while Mario was the old host's, now a guest following it, so nobody led: the swap rows' new host
       never moved, its run ended and the old host was left on the title, online_story_swap_10/_50. A host whose
       own seat wasn't Mario's (K.hostSeat) hands that seat on the same way) */
    memset(K.lastSeat, 0, sizeof(K.lastSeat));
    memset(K.awayUntil, 0, sizeof(K.awayUntil));
    K.hostSeat = 0;
    for (s = 1; s <= 4; s++) {
        /* (the old numbering's 1 is the new host's seat now and b the old host's: the numbers aren't swapped here) */
        p = H.seats[s] & 0x7F;
        if (p == 1 && s >= 2 && !(H.seats[s] & 0x80)) {
            K.hostSeat = s; /* (this game's own seat: back to it once the old host comes back to Mario's) */
        } else if (p >= 2 && p <= SS_PLAYERS && !(H.seats[s] & 0x80) && K.lastSeat[p] == 0 && !(H.leave && p == b)) {
            K.lastSeat[p] = s;
        }
    }
    portContinueGame(HO_SLOT); /* (cardCopy2Main takes the slot into the game at once; the room loads after) */
    portCardSlotHold(HO_SLOT, 0);
    ssLog("handoff: the room's save taken into the game (card slot %d is the player's own again)", HO_SLOT + 1);
    sHostWorld = 1; /* (the room's adventure: never saved over this player's own file) */
    H.world = 1;
    ssNetResumeSet(H.hostNonce, H.hostTicket, 0, H.peers);
    portStateSyncListAs(H.list[0] != '\0' ? H.list : NULL);
    snprintf(sHostCode, sizeof(sHostCode), "%s", H.code);
    ok = portStateSyncHost(0, 0);
    sHostCode[0] = '\0';
    if (!ok) {
        H.confirmed = 0;
        H.took = 0;
        ssLog("handoff: couldn't host the room (%s)", portStateSyncNote());
        hoNotice("Couldn't host the room (%s).", portStateSyncNote(), NULL);
        hoPhase(HO_IDLE);
        return;
    }
    worldCarryPut();
    ssNetHandoffHold(1); /* (until the room is surely this game's: a take back by the old host is followed) */
    H.confirmed = 0;
    H.took = 1;
    H.tookReplaced = ssNetReplaced();
    ssLog("handoff: the room's save loaded and the room hosted with the host's session (the old host's seat "
          "this game's, players 2-4 to "
          "seats %d %d %d, this game's %d): on",
          K.lastSeat[2], K.lastSeat[3], K.lastSeat[4], K.hostSeat ? K.hostSeat : 1);
    hoNotice("You host the room now.", NULL, NULL);
    hoPhase(HO_NEWHOST);
}

/* the new host: the old host took the room back (its ticket): back to this game's old place as a guest */
static void hoStepDown(void) {
    int ok;
    hoQuietLeave();
    ssNetResumeSet(H.placeNonce, H.placeTicket, H.placePeer, NULL);
    K.welcomed = 1;
    ok = portStateSyncJoin(H.code);
    ssLog("handoff: the old host hosts the room again: this game back in its place as a guest: %s",
          ok ? "on" : portStateSyncNote());
    if (!ok) {
        hoNotice("Couldn't rejoin the room (%s).", portStateSyncNote(), NULL);
        hoPhase(HO_IDLE);
        return;
    }
    hoNotice("%s hosts the room again: you're a guest.", H.fromName, NULL);
    hoPhase(HO_IDLE);
}

static void hoOfferIn(const uint8_t* p, size_t n) {
    uint32_t len;
    int s, why = HO_WHY_NONE;
    const char* test = getenv("TTYD_SYNC_HANDOFF_REFUSE");
    if (n < HO_HEAD) {
        return;
    }
    len = (uint32_t)p[HO_AT_LEN] | (uint32_t)p[HO_AT_LEN + 1] << 8 | (uint32_t)p[HO_AT_LEN + 2] << 16 |
          (uint32_t)p[HO_AT_LEN + 3] << 24;
    if (len != PORT_CARD_SLOT_SIZE || n < HO_HEAD + (size_t)len || p[HO_AT_TO] != ssNetMe()) {
        why = HO_WHY_BAD;
    } else if (G.watch || !portStateSyncCoopGuest()) {
        why = HO_WHY_NOT_PLAYING;
    } else if (!hoTakerCalm() || (H.phase != HO_IDLE && H.phase != HO_MOVING) || (test != NULL && *test == '1')) {
        why = HO_WHY_BUSY;
    }
    if (why != HO_WHY_NONE) {
        ssLog("handoff: the host offers this game the room: no (%s)",
              why == HO_WHY_BAD ? "not an offer this game reads" : why == HO_WHY_NOT_PLAYING ? "not playing the adventure"
                                                                 : "not a calm moment here");
        hoWord(1, HO_REFUSE, why);
        return;
    }
    H.to = ssNetMe();
    H.autoGo = (p[HO_AT_FLAGS] & 1) != 0;
    H.leave = (p[HO_AT_FLAGS] & 2) != 0;
    H.hostNonce = hoGet64(p + HO_AT_NONCE);
    hoTextGet(H.hostTicket, sizeof(H.hostTicket), p + HO_AT_TICKET, HO_TICKET);
    for (s = 0; s < SS_PLAYERS - 1; s++) {
        H.peers[s] = hoGet64(p + HO_AT_PEERS + 8 * s);
    }
    hoTextGet(H.list, sizeof(H.list), p + HO_AT_LIST, HO_LIST);
    for (s = 1; s <= 4; s++) {
        H.seats[s] = p[HO_AT_SEATS + s - 1];
    }
    memcpy(H.image, p + HO_HEAD, PORT_CARD_SLOT_SIZE);
    hoName(1, H.fromName, sizeof(H.fromName));
    {
        /* yes: this game's place (the old host goes there), its session id and ticket */
        SsNetResume own;
        uint8_t m[HO_ACCEPT_LEN];
        memset(m, 0, sizeof(m));
        ssNetResumeInfo(&own);
        m[0] = HO_ACCEPT;
        m[1] = (uint8_t)own.asPeer;
        hoPut64(m + 2, own.nonce);
        hoText(m + 10, HO_TICKET, own.ticket);
        ssNetSendRelTo(1, SS_R_HANDOFF_WORD, m, sizeof(m));
    }
    ssLog("handoff: the host offers this game the room (%s): yes", H.autoGo ? "its app going to the background: now"
                                                                            : "waiting for the go");
    hoPhase(HO_ACCEPTED);
    if (H.autoGo) {
        H.takeNow = 1; /* (at the frame's hand-off step, never inside the pump: the yes goes out with the leave) */
    }
}

static void succRel(int from, const uint8_t* p, size_t n);

static void handoffRel(int from, const uint8_t* p, size_t n) {
    if (n >= 1 && (p[0] == HO_SUCC || p[0] == HO_SUCC_GO)) {
        succRel(from, p, n); /* (succession: the supported game's, never behind the hand-off's Lab) */
        return;
    }
    if (n < 1 || hoTestOff()) {
        if (n >= 1) {
            ssLog("modes: player %d's message %d (%u bytes): not known here", from, SS_R_HANDOFF_WORD, (unsigned)n);
        }
        return;
    }
    switch (p[0]) {
        case HO_CAN:
            if (ssNetIsHost() && from >= 2 && from <= SS_PLAYERS && n >= 2) {
                if (H.can[from] != p[1]) {
                    ssLog("handoff: player %d's game can take the room (version %d)", from, p[1]);
                }
                H.can[from] = p[1];
            }
            break;
        case HO_OFFER:
            if (!ssNetIsHost() && from == 1) {
                hoOfferIn(p, n);
            }
            break;
        case HO_ACCEPT:
            if (!ssNetIsHost() || from != H.to || n < HO_ACCEPT_LEN || (H.phase != HO_OFFERED && H.phase != HO_GOING)) {
                break;
            }
            H.placePeer = p[1] != 0;
            H.placeNonce = hoGet64(p + 2) != 0 ? hoGet64(p + 2) : H.placeNonce;
            hoTextGet(H.placeTicket, sizeof(H.placeTicket), p + 10, HO_TICKET);
            ssLog("handoff: player %d says yes", from);
            if (H.phase == HO_OFFERED) {
                hoGoAll();
                hoNotice("Passing the room to %s...", H.toName, NULL);
            }
            break;
        case HO_REFUSE:
            if (!ssNetIsHost() || from != H.to || (H.phase != HO_OFFERED && H.phase != HO_GOING)) {
                break;
            }
            ssLog("handoff: player %d says no (%d)", from, n >= 2 ? p[1] : 0);
            if (H.phase == HO_GOING) {
                hoCancelAll(HO_WHY_BUSY);
                ssNetHandoffHold(0);
            }
            hoHold(0);
            if (n >= 2 && p[1] == HO_WHY_BUSY && !H.autoGo && ssNetMs() - H.askedAt < HO_CALM_WAIT_MS) {
                /* (onlhand 12-09) busy for now (a menu, a scene, a battle): asked again at the next calm moment
                   from a little later on, within the ask's own window, never dropped for a passing moment */
                ssLog("handoff: player %d is busy: offered again in a moment (try %d)", from, H.retries + 1);
                if (H.retries++ == 0) {
                    hoNotice("%s is busy (a menu, a scene or a battle): the room passes once they're free.",
                             H.toName, NULL);
                }
                hoPhase(HO_PENDING);
                H.retryAt = ssNetMs() + HO_RETRY_MS;
                break;
            }
            hoNotice(n >= 2 && p[1] == HO_WHY_BUSY
                         ? "%s can't take the room now (a menu, a scene or a battle): try again in a moment."
                         : "%s didn't take the room: you're still the host.",
                     H.toName, NULL);
            hoPhase(HO_IDLE);
            break;
        case HO_GO:
            if (ssNetIsHost() || from != 1 || n < 2) {
                break;
            }
            if (p[1] == ssNetMe()) {
                if (H.phase == HO_ACCEPTED) {
                    ssLog("handoff: the go: this game takes the room");
                    hoCrashTest("go"); /* (tests: gone after its yes, before it takes the place) */
                    if (!hoTakerCalm()) {
                        /* (onlhand 12-09) a menu, a scene or a battle came meanwhile: the yes stands, the room
                           taken once this game is free (handoffFrame), a no only if it stays busy. Before, a
                           passing moment said no at once and the host gave the hand-off up */
                        ssLog("handoff: the go came while this game is busy: it takes the room once free");
                        H.goWait = 1;
                        H.goAt = ssNetMs();
                    } else {
                        H.takeNow = 1; /* (at the frame's hand-off step: the session is left there, not in its pump) */
                    }
                }
                break;
            }
            H.to = p[1];
            H.linkLost = 0;
            hoName(1, H.fromName, sizeof(H.fromName));
            hoName(H.to, H.toName, sizeof(H.toName));
            snprintf(H.toUtf8, sizeof(H.toUtf8), "%s", portStateSyncPlayerName(H.to));
            hoPhase(HO_MOVING);
            hoNotice("%s passes the room to %s...", H.fromName, H.toName);
            break;
        case HO_CANCEL:
            if (ssNetIsHost() || from != 1) {
                break;
            }
            if (H.phase == HO_ACCEPTED) {
                ssLog("handoff: the host called it off");
                hoPhase(HO_IDLE);
            } else if (H.phase == HO_MOVING) {
                hoNotice("The room stays with %s.", H.fromName, NULL);
                hoPhase(HO_IDLE);
            }
            break;
        case HO_DONE:
            if (ssNetIsHost() && H.phase == HO_NEWHOST && from == H.to && !H.confirmed) {
                H.confirmed = 1;
                ssNetHandoffHold(0);
                ssLog("handoff: the old host is in this room as player %d: the room is this game's", from);
            }
            break;
        default:
            break;
    }
}

/* tests: $TTYD_SYNC_HANDOFF_AT=<frame>:<player>[:leave] the host asks then (as the Multiplayer page's Pass the
   room); $TTYD_SYNC_HANDOFF_CRASH=go|taken the taker's game ends at once there (a drop mid-hand-off): go, as the
   go comes (after its yes, before it takes the place); taken, as soon as the relay has it in the host place
   (before the old host is in its room) */
static void hoTests(void) {
    static int sAt = -1, sWho, sLeave;
    if (sAt < 0) {
        const char* v = getenv("TTYD_SYNC_HANDOFF_AT");
        const char* c = v != NULL ? strchr(v, ':') : NULL;
        sAt = c != NULL ? (int)strtol(v, NULL, 10) : 0;
        sWho = c != NULL ? (int)strtol(c + 1, NULL, 10) : 0;
        sLeave = c != NULL && strstr(c + 1, "leave") != NULL;
    }
    if (sAt > 0 && G.frame >= (unsigned)sAt && ssNetIsHost() && ssNetConnected()) {
        const char* why = NULL;
        sAt = 0;
        ssLog("test: the Multiplayer page's Pass the room to player %d%s: %s", sWho, sLeave ? " (Leave)" : "",
              portStateSyncHandoff(sWho, sLeave, &why) ? "asked" : why);
    }
}

static void hoCrashTest(const char* when) {
    const char* v = getenv("TTYD_SYNC_HANDOFF_CRASH");
    if (v != NULL && !strcmp(v, when)) {
        ssLog("test: the game ends at once mid-hand-off (%s: no word, no Leave)", when);
        fflush(stdout);
        _Exit(0);
    }
}

static void succFrame(void);
static void titleJoinFrame(void);

/* each frame, on or off line (the room's save loading, a switch's next step) */
static void handoffFrame(void) {
    const unsigned long long now = ssNetMs();
    const unsigned long long since = now > H.at ? now - H.at : 0;
    int p;
    succFrame();
    titleJoinFrame();
    if (!G.on) {
        H.reverted = 0;
        if (H.phase != HO_IDLE) {
            hoHold(0);
            hoPhase(HO_IDLE); /* (left meanwhile: nothing to finish) */
        }
        return;
    }
    hoTests();
    if (H.took && (!ssNetIsHost() || H.phase == HO_PENDING || H.phase == HO_OFFERED || H.phase == HO_GOING)) {
        H.took = 0; /* (a guest again, or passing the room on itself: what comes next is that's own) */
    } else if (H.took && ssNetReplaced() != H.tookReplaced) {
        /* the room taken (succession, a hand-off) and confirmed this game's, then its old host came back to the
           place with its ticket (a blip longer than succession's wait: its link back): the relay put it in, and
           this game in again would put it out, the two in turns for good (online_host_gone_back's succession).
           The old host's room it is: this game back in its own place as a guest */
        H.took = 0;
        ssLog("succession: the old host is back in its place: this game steps down to its own as a guest");
        hoStepDown();
        return;
    }
    if (H.takeNow) {
        H.takeNow = 0;
        if (H.phase == HO_ACCEPTED) {
            hoTake();
            return;
        }
    }
    /* every player's word that its game can take a room: a guest's, to the host, as it links */
    if (ssNetIsHost()) {
        for (p = 2; p <= SS_PLAYERS; p++) {
            if (!ssNetLinked(p)) {
                H.can[p] = 0;
            }
        }
    } else if (ssNetLinked(1) && ssNetMe() >= 2) {
        if (!H.canSent && !G.watch && !hoTestOff()) {
            hoWord(1, HO_CAN, HO_VERSION);
            H.canSent = 1;
        }
    } else {
        H.canSent = 0;
    }
    switch (H.phase) {
        case HO_PENDING: {
            const char* why = hoCheck(H.to, 1);
            if (why != NULL) {
                ssLog("handoff: dropped before its calm moment (%s)", why);
                portCoopNotice(why);
                hoPhase(HO_IDLE);
            } else if (now - H.askedAt > HO_CALM_WAIT_MS) {
                hoNotice(H.retries > 0 ? "The room wasn't passed on: %s stayed busy (a battle, a scene or a menu)."
                                       : "The room wasn't passed on: no calm moment came (a battle, a scene or a menu).",
                         H.toName, NULL);
                hoPhase(HO_IDLE);
            } else if (now >= H.retryAt && hoHostCalm()) {
                hoHold(1);
                if (hoOffer(0)) {
                    hoPhase(HO_OFFERED);
                } else {
                    hoHold(0);
                    hoPhase(HO_IDLE);
                }
            }
            break;
        }
        case HO_OFFERED:
            if (!ssNetLinked(H.to) || since > HO_ANSWER_MS) {
                ssLog("handoff: player %d %s: called off", H.to, ssNetLinked(H.to) ? "didn't answer" : "is gone");
                hoWord(H.to, HO_CANCEL, HO_WHY_TIMEOUT);
                hoHold(0);
                hoNotice("%s didn't take the room: you're still the host.", H.toName, NULL);
                hoPhase(HO_IDLE);
            }
            break;
        case HO_GOING:
            if (ssNetHandoffClosed()) {
                ssLog("handoff: this game's host place is %s: the room is player %d's", ssNetHandoffClosed() == 2 ?
                      "taken (the relay: another game took it)" : "gone (its connection closed)", H.to);
                hoBecomeGuest();
            } else if (since > hoEnvMs("TTYD_SYNC_HANDOFF_TAKE", HO_TAKE_MS)) { /* (tests: <seconds>) */
                ssLog("handoff: player %d never took the host place: called off, this game hosts on", H.to);
                hoCancelAll(HO_WHY_TIMEOUT);
                hoHold(0);
                hoNotice("%s didn't take the room: you're still the host.", H.toName, NULL);
                hoPhase(HO_CANCELLED);
            }
            break;
        case HO_CANCELLED:
            if (ssNetHandoffClosed() == 2) {
                ssLog("handoff: player %d took the host place after all: followed", H.to);
                hoBecomeGuest();
            } else if (ssNetHandoffClosed() == 1 || since > HO_LATE_MS) {
                ssNetHandoffHold(0);
                hoPhase(HO_IDLE);
            }
            break;
        case HO_GUESTING:
            if (ssNetLinked(1) && ssNetMe() >= 2) {
                hoWord(1, HO_DONE, 0);
                ssLog("handoff: in the new host's room as player %d: done", ssNetMe());
                hoPhase(HO_IDLE);
            } else if (since > hoRevertMs()) {
                if (!H.reverted) {
                    hoRevert();
                } else {
                    hoNotice("The room didn't move: couldn't rejoin.", NULL, NULL);
                    hoPhase(HO_IDLE);
                }
            }
            break;
        case HO_REVERTED:
            if (ssNetHandoffClosed() == 2) {
                ssLog("handoff: player %d took the host place after all: followed (once)", H.to);
                hoBecomeGuest();
            } else if (ssNetHandoffClosed() == 1 || since > HO_LATE_MS) {
                ssNetHandoffHold(0);
                hoPhase(HO_IDLE);
            }
            break;
        case HO_ACCEPTED:
            if (H.goWait) {
                const unsigned long long busy = now > H.goAt ? now - H.goAt : 0;
                if (!ssNetLinked(1)) {
                    ssLog("handoff: the host is gone while this game waited to be free: the offer let go");
                    hoPhase(HO_IDLE);
                } else if (hoTakerCalm()) {
                    ssLog("handoff: free again after %llu ms: this game takes the room", busy);
                    H.goWait = 0;
                    hoTake();
                    return;
                } else if (busy > HO_GO_BUSY_MS) {
                    ssLog("handoff: still busy %llu ms after the go: no", busy);
                    hoWord(1, HO_REFUSE, HO_WHY_BUSY); /* (the host calls it off, and asks again if it can) */
                    hoPhase(HO_IDLE);
                }
                break;
            }
            if (since > HO_GO_WAIT_MS || !ssNetLinked(1)) {
                ssLog("handoff: no go from the host: the offer let go");
                hoPhase(HO_IDLE);
            }
            break;
        case HO_NEWHOST:
            if (!H.confirmed) {
                if (!ssNetSelfDown()) {
                    hoCrashTest("taken"); /* (tests: in the host place, the old host not in yet) */
                }
                if (ssNetHandoffClosed() == 2) {
                    hoStepDown();
                } else if (ssNetHandoffClosed() == 1) {
                    ssNetHandoffHold(0); /* (a drop of its own: in again with the ticket, as any host) */
                } else if (ssNetLinked(H.to) || since > HO_CONFIRM_MS) {
                    H.confirmed = 1;
                    ssNetHandoffHold(0);
                    ssLog("handoff: the room is this game's (%s)", ssNetLinked(H.to) ? "the old host is in it"
                                                                                     : "nobody took it back");
                }
            }
            break;
        case HO_MOVING:
            K.welcomed = 1; /* (the host's link back is the new host, no "welcome back") */
            if (!ssNetLinked(1)) {
                H.linkLost = 1;
            } else if (H.linkLost) {
                hoNotice("%s hosts the room now.", H.toName, NULL);
                hoPhase(HO_IDLE);
            }
            if (since > HO_MOVING_MS) {
                hoPhase(HO_IDLE);
            }
            break;
        default:
            break;
    }
}

/* statesync_coop_pc.inc's host wait: the room moving to its new host (its name, UTF-8), NULL not */
static const char* handoffWaitName(void) {
    return H.phase == HO_MOVING && H.toUtf8[0] != '\0' ? H.toUtf8 : NULL;
}

/* the new host's save (cardWrite, statesync_coop_pc.inc's portStateSyncSaveHeld): the adventure came with the
   room, so it's kept as this player's co-op copy of it, never over their own file. 1: done so */
static int handoffSaveHere(void) {
    static uint8_t sImage[PORT_CARD_SLOT_SIZE];
    if (!H.world || !sHostWorld) {
        return 0;
    }
    if (portCardLiveImage(sImage) && portCoopCopyWrite(H.owner, H.code, sImage, sizeof(sImage))) {
        portCoopNotice("Saved to your copy of the room's adventure (Save files, Co-op copies).");
        ssLog("handoff: a save: kept as this player's co-op copy of the room's adventure");
    } else {
        portCoopNotice("This is the host's adventure: load your own file to save.");
    }
    return 1;
}

static void handoffWorldGone(void) {
    H.world = 0;
}

/* a phone's app going to the background (portStateSyncBackground) as a room's host: the room to the guest with the
   best link, the offer its own go (no answer can come back while the app is held). 1: handed on */
static int handoffAway(void) {
    int p, best = 0, bestRtt = 0;
    const char* v = getenv("TTYD_SYNC_HANDOFF_AWAY");
    const int phone = coopPlatformSelf() == PORT_SYNC_OS_IOS || coopPlatformSelf() == PORT_SYNC_OS_ANDROID;
    if (!(phone || (v != NULL && *v == '1')) || !G.on || !ssNetIsHost() || H.phase != HO_IDLE || !hoHostCalm()) {
        return 0;
    }
    for (p = 2; p <= SS_PLAYERS; p++) {
        const int rtt = ssNetRttMs(p);
        if (portStateSyncHandoffCan(p, NULL) && (best == 0 || (rtt >= 0 && (bestRtt < 0 || rtt < bestRtt)))) {
            best = p;
            bestRtt = rtt;
        }
    }
    if (best == 0) {
        return 0;
    }
    H.to = best;
    H.leave = 0;
    hoName(best, H.toName, sizeof(H.toName));
    hoHold(1);
    if (!hoOffer(1)) {
        hoHold(0);
        return 0;
    }
    hoGoAll();
    ssLog("handoff: the app goes to the background: the room to player %d", best);
    return 1;
}

/* back in front (portStateSyncBackground): the hand-off it began goes on from now (its wait counts from here) */
static int handoffBack(void) {
    if (H.phase == HO_GOING && H.autoGo) {
        H.at = ssNetMs();
        ssLog("handoff: back in front: is the host place the new host's?");
        return 1;
    }
    return 0;
}

/* ---- Succession (protocol 5; docs/STATE_SYNC.md "When the host leaves") ----
 *
 * Playing together in a relay room, every guest's mirror is the host's world at its revision, and every guest's
 * game follows the host's room: any of them can host on from there. So the host keeps each guest told (HO_SUCC,
 * on any change and every 10 seconds) of what taking its place needs (its session id and relay ticket, its
 * players' ids by place, its list name, the seats) and of the order its guests come in (by player number). The
 * host's Leave says who goes first (HO_SUCC_GO, then it leaves without a goodbye): that guest takes the room at
 * once. A host gone without a word: once the relay says its place is empty (its connection closed) the first guest
 * in the order whose own connection is up takes it after SUCC_MS, the next SUCC_NEXT_MS later if the room is still
 * without a host; with no word from the relay (the host's link silent, its connection not closed) only after
 * SUCC_QUIET_MS. Taking it: this game's own state as a save (the world pinned to the mirror, the host's room),
 * loaded and hosted with the old host's session and ticket (as a hand-off's taker does, hoTake), its world
 * carried on at the old host's revision (worldCarryPut): the others' games see their host come back, the same
 * session, and their mirrors are in step with it at once. A take that loses to another (the relay's "Replaced")
 * goes back to its own place as a guest (HO_NEWHOST's step down). */

#define SUCC_MS 15000ull       /* the relay said the host's place is empty: the first in the order takes it then */
#define SUCC_NEXT_MS 10000ull  /* each next in the order this much later */
#define SUCC_QUIET_MS 45000ull /* the host only silent (no word from the relay): this long first */
#define SUCC_EVERY 600u        /* the host: its record again at least every this many frames */
#define SUCC_LEN (HO_HEAD + SS_PLAYERS - 1) /* the record: an offer's head, then the order (player numbers, 0 ends) */

static struct {
    /* the host: what each player was last told, and when */
    uint8_t sent[SS_PLAYERS + 1][SUCC_LEN];
    unsigned sentAt[SS_PLAYERS + 1];
    int sentOk[SS_PLAYERS + 1];
    int leaveTo; /* LeavePass's pick (0: the first in the order) */
    /* a guest: the host's last record */
    int have;
    uint8_t rec[SUCC_LEN];
    int go;                    /* the host left on purpose: the player it named (0 none) */
    unsigned long long lostAt; /* the host's link gone since (0 linked) */
    int waitSaid;
} SC;

static int succOff(void) {
    /* tests: $TTYD_SYNC_SUCCESSION_OFF=1 plays a game from before succession */
    const char* v = getenv("TTYD_SYNC_SUCCESSION_OFF");
    return v != NULL && *v == '1';
}

/* the host: its room goes on without it (the Lab "succession"; off: the host's Leave ends the room, as before).
   The host's own switch decides for its room: a guest follows the host's record whatever its own says */
static int succHostOff(void) {
    return succOff() || !portLabOn("succession");
}

/* the host: that player could take the room (a co-op player, linked, not watching, not stepped away) */
static int succCan(int p) {
    return p >= 2 && p <= SS_PLAYERS && ssNetLinked(p) && present(p) && !G.pl[p].info.watch && coopPlayer(p) &&
           !ssPlayerAway(p);
}

/* the host: its record (go: HO_SUCC_GO naming that player), its length, 0 none (not a relay room playing
   together, nobody to take it) */
static int succRecord(uint8_t* m, int go) {
    const SsNetResume mine = H.mine;
    int seats[5];
    int p, n = 0, ok;
    if (succHostOff() || !G.on || !ssNetIsHost() || !ssNetRoom() || !ssNetConnected() || !coopTogether() || modeHold()) {
        return 0;
    }
    memcpy(seats, H.seats, sizeof(seats)); /* (a hand-off under way keeps its own: hoHead writes both) */
    ok = hoHead(m, go ? HO_SUCC_GO : HO_SUCC, go, 0);
    H.mine = mine;
    memcpy(H.seats, seats, sizeof(seats));
    if (!ok) {
        return 0;
    }
    memset(m + HO_HEAD, 0, SS_PLAYERS - 1);
    for (p = 2; p <= SS_PLAYERS; p++) {
        if (succCan(p)) {
            m[HO_HEAD + n++] = (uint8_t)p;
        }
    }
    return n > 0 ? SUCC_LEN : 0;
}

/* the host each frame: each guest told of a change, and again now and then (a guest back from a blip has it) */
static void succHostFrame(void) {
    static uint8_t m[SUCC_LEN];
    int p, n;
    for (p = 2; p <= SS_PLAYERS; p++) {
        if (!ssNetLinked(p)) {
            SC.sentOk[p] = 0;
        }
    }
    if (G.frame % 30 != 0 || H.phase != HO_IDLE || (n = succRecord(m, 0)) == 0) {
        return;
    }
    for (p = 2; p <= SS_PLAYERS; p++) {
        if (!ssNetLinked(p) ||
            (SC.sentOk[p] && !memcmp(SC.sent[p], m, (size_t)n) && G.frame - SC.sentAt[p] < SUCC_EVERY)) {
            continue;
        }
        if (!SC.sentOk[p] || memcmp(SC.sent[p] + HO_HEAD, m + HO_HEAD, SS_PLAYERS - 1) != 0) {
            ssLog("succession: player %d told who comes after this host: players %d %d %d", p, m[HO_HEAD],
                  m[HO_HEAD + 1], m[HO_HEAD + 2]);
        }
        ssNetSendRelTo(p, SS_R_HANDOFF_WORD, m, (size_t)n);
        memcpy(SC.sent[p], m, (size_t)n);
        SC.sentAt[p] = G.frame;
        SC.sentOk[p] = 1;
    }
}

int portStateSyncSuccessionCan(int player) {
    static uint8_t m[SUCC_LEN];
    int i;
    if (succRecord(m, 0) == 0) {
        return 0;
    }
    for (i = 0; i < SS_PLAYERS - 1; i++) {
        if (m[HO_HEAD + i] != 0 && (player == 0 || m[HO_HEAD + i] == player)) {
            return 1;
        }
    }
    return 0;
}

/* coopLeave (the host's Leave, not LeaveEnd): the room passed on at once; 1 done (no goodbye then) */
static int succLeave(void) {
    static uint8_t m[SUCC_LEN];
    char name[SS_NAME * 2];
    int p, to;
    if (succRecord(m, 0) == 0 || H.phase != HO_IDLE) {
        return 0;
    }
    to = SC.leaveTo >= 2 && succCan(SC.leaveTo) ? SC.leaveTo : m[HO_HEAD];
    SC.leaveTo = 0;
    m[0] = HO_SUCC_GO;
    m[HO_AT_TO] = (uint8_t)to;
    for (p = 2; p <= SS_PLAYERS; p++) {
        if (ssNetLinked(p)) {
            ssNetSendRelTo(p, SS_R_HANDOFF_WORD, m, SUCC_LEN);
        }
    }
    hoName(to, name, sizeof(name));
    ssLog("succession: the host leaves: the room passes to player %d (the others follow it)", to);
    hoNotice("You passed the room to %s.", name, NULL);
    return 1;
}

int portStateSyncLeavePass(int player) {
    if (!portStateSyncSuccessionCan(player)) {
        return 0;
    }
    SC.leaveTo = player;
    portStateSyncLeave();
    return 1;
}

void portStateSyncLeaveEnd(void) {
    sLeaveEnd = 1;
    portStateSyncLeave();
    sLeaveEnd = 0;
}

/* a guest: the host's record, or its Leave's word */
static void succRel(int from, const uint8_t* p, size_t n) {
    if (ssNetIsHost() || from != 1 || n < SUCC_LEN || succOff() || G.watch) {
        return;
    }
    if (!SC.have || memcmp(SC.rec + HO_HEAD, p + HO_HEAD, SS_PLAYERS - 1) != 0) {
        ssLog("succession: after the host: players %d %d %d (this game player %d)", p[HO_HEAD], p[HO_HEAD + 1],
              p[HO_HEAD + 2], ssNetMe());
    }
    memcpy(SC.rec, p, SUCC_LEN);
    SC.have = 1;
    if (p[0] == HO_SUCC_GO) {
        SC.go = p[HO_AT_TO];
        ssLog("succession: the host leaves: player %d takes the room%s", SC.go,
              SC.go == ssNetMe() ? " (this game)" : "");
        if (SC.go != ssNetMe() && H.phase == HO_IDLE) {
            /* (the others: the room's move said, as a hand-off's; they wait for its new host as for any host's
               return) */
            H.to = SC.go;
            H.linkLost = 0;
            hoName(1, H.fromName, sizeof(H.fromName));
            hoName(H.to, H.toName, sizeof(H.toName));
            snprintf(H.toUtf8, sizeof(H.toUtf8), "%s", portStateSyncPlayerName(H.to));
            hoPhase(HO_MOVING);
            hoNotice("%s passes the room to %s...", H.fromName, H.toName);
        }
    }
}

/* a guest: calm enough to take the room (its own game as the save: the field, no battle, no room loading) */
static int succCalm(void) {
    return gp != NULL && G.seq == SEQ_GAME && !seqCheckSeq() && !gp->inBattle && !portOnlineEndUp() && G.baseline;
}

/* a guest: this game takes the room from the host's record */
static void succTake(const char* why) {
    int s;
    if (!portCardSnapshot(H.image)) {
        ssLog("succession: no save of this game to host from (not in a file's game): not taken");
        SC.have = 0;
        return;
    }
    H.hostNonce = hoGet64(SC.rec + HO_AT_NONCE);
    hoTextGet(H.hostTicket, sizeof(H.hostTicket), SC.rec + HO_AT_TICKET, HO_TICKET);
    for (s = 0; s < SS_PLAYERS - 1; s++) {
        H.peers[s] = hoGet64(SC.rec + HO_AT_PEERS + 8 * s);
    }
    hoTextGet(H.list, sizeof(H.list), SC.rec + HO_AT_LIST, HO_LIST);
    for (s = 1; s <= 4; s++) {
        H.seats[s] = SC.rec[HO_AT_SEATS + s - 1];
    }
    H.to = ssNetMe();
    H.leave = 1; /* (the old host's seat isn't kept for it: it's gone) */
    H.autoGo = 0;
    hoName(1, H.fromName, sizeof(H.fromName));
    ssLog("succession: %s: this game takes the room (player %d, the host's session and ticket; world rev %u)", why,
          ssNetMe(), W.rev);
    SC.have = 0;
    SC.go = 0;
    SC.lostAt = 0;
    hoPhase(HO_ACCEPTED); /* (as a hand-off's taker after its yes) */
    hoTake();
}

/* a guest each frame: the host gone, its successor's turn */
static void succGuestFrame(void) {
    const unsigned long long now = ssNetMs();
    unsigned long long wait, test;
    int i, rank = -1;
    const int me = ssNetMe();
    if (!SC.have || G.watch) {
        SC.lostAt = 0;
        return;
    }
    if (ssNetLinked(1)) {
        if (SC.lostAt != 0) {
            /* (the host back, or a new one: its own record comes; this one's stale) */
            SC.have = 0;
            SC.go = 0;
        }
        SC.lostAt = 0;
        SC.waitSaid = 0;
        return;
    }
    if (!C.was || !ssNetRoom() || K.bye || K.kicked || (H.phase != HO_IDLE && H.phase != HO_MOVING)) {
        return;
    }
    if (SC.lostAt == 0) {
        SC.lostAt = now | 1;
    }
    for (i = 0; i < SS_PLAYERS - 1; i++) {
        if (SC.rec[HO_HEAD + i] == me) {
            rank = i;
        }
    }
    if (rank < 0) {
        return;
    }
    test = hoEnvMs("TTYD_SYNC_SUCCESSION_WAIT", 0); /* (tests: <seconds> in place of 15 and 45) */
    wait = (test != 0 ? test : ssNetHostGoneWord() ? SUCC_MS : SUCC_QUIET_MS) + SUCC_NEXT_MS * (unsigned long long)rank;
    if (SC.go == me) {
        wait = 0; /* (named by the host's Leave: at once) */
    }
    if (msSince(SC.lostAt, now) < wait || ssNetSelfDown()) {
        return;
    }
    if (!succCalm()) {
        if (!SC.waitSaid) {
            SC.waitSaid = 1;
            ssLog("succession: this game's turn to take the room: waiting for the field (a battle, a room loading)");
        }
        return;
    }
    succTake(SC.go == me              ? "the host left and named this game"
             : ssNetHostGoneWord()    ? "the host's place is empty"
                                      : "the host is silent");
}

static void succFrame(void) {
    if (!G.on) {
        memset(&SC, 0, sizeof(SC));
        return;
    }
    if (ssNetIsHost()) {
        succHostFrame();
    } else {
        succGuestFrame();
    }
}

/* ---- a guest that joined on the title, playing together (headless builds) ----
 * Aurora's title follows the host's pick into a game (together_aurora.c guestGo: the title's file for the modes),
 * and the host's room brings that game along. A build without that title (headless) has nothing to start a game
 * with but its attract demo: a guest joined there waited on the title until the demo began (c60-005/051/056).
 * Here it does what Aurora's does, with the host's save that came for its co-op copy: loaded through the hand-off's
 * slot (in memory only, the player's own card kept), into a game the host's room then brings along. */
#ifndef TTYD_BACKEND_AURORA
static uint8_t sTitleImage[PORT_CARD_SLOT_SIZE];
static int sTitleImageOk;
#endif

static void titleJoinImage(const uint8_t* p, size_t n) {
#ifndef TTYD_BACKEND_AURORA
    if (p != NULL && n == PORT_CARD_SLOT_SIZE) {
        memcpy(sTitleImage, p, n);
        sTitleImageOk = 1;
    }
#else
    (void)p;
    (void)n;
#endif
}

static void titleJoinFrame(void) {
#ifndef TTYD_BACKEND_AURORA
    int step;
    if (!G.on || ssNetIsHost() || G.watch || !sTitleImageOk) {
        return; /* (the image kept across a Leave: a guest back on the title rejoins before the host's next save) */
    }
    static unsigned long long sAt;
    step = ssJoinWorldStep();
    if (seqGetSeq() != SEQ_TITLE || seqCheckSeq() || (step != 2 && step != 3) ||
        (sAt != 0 && ssNetMs() - sAt < 10000ull)) {
        return;
    }
    sAt = ssNetMs(); /* (once: the game starting takes a few frames on the title) */
    if (!portCardSlotHold(HO_SLOT, 1)) {
        return;
    }
    portCardImageDropExtra(sTitleImage); /* (the host's own block: never taken for this game's) */
    if (portCardLoadSlotImage(HO_SLOT, sTitleImage)) {
        portContinueGame(HO_SLOT);
        sHostWorld = 1; /* (the room's adventure: never saved over this player's own file) */
        ssLog("co-op: joined on the title: into a game from the host's save (the host's room brings it along)");
    } else {
        ssLog("co-op: joined on the title: the host's save didn't load here");
    }
    portCardSlotHold(HO_SLOT, 0);
#endif
}
