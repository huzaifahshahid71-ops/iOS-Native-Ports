/* ---- the guest's auto resync (included by statesync_pc.c after statesync_world_pc.inc) ----
 * A co-op guest whose state the small heals didn't put right takes the host's whole state again by itself, with no
 * player's action and nothing on screen: the host's whole world (the progress, the pouch, the party, the area's
 * flags: SS_R_WSNAP), the room's defeat records, and its own character's place where the host has it far from the
 * guest's (a new epoch; the guest's character blended there over a few frames, never popped). The room is loaded
 * again only when it is another room than the host's (the usual follow, with the game's own loading look).
 * It's asked for (C_RESYNC, v[0] RESYNC_FULL) when:
 *   - the world's drift a mismatch found isn't healed by the host's whole world within RESYNC_HEAL_FRAMES, or a
 *     mismatch comes again soon after one was healed; the mirror is checked against the host's hash on its own
 *     every RESYNC_CHECK_FRAMES too (a quiet room sends no deltas to find it by);
 *   - the progress digests (playing apart) or the room's still differ after their heal;
 *   - the link to the host is back (a session resumed) or a new session with it began (a rejoin);
 *   - this game stood still RESYNC_HITCH_MS or more (a phone's stall, the app in the background);
 *   - the host refused an action of this guest's for a state mismatch (AR_MISMATCH).
 * Each is logged "auto resync: <reason>". The relay's budget (Workers Free: each relay message counts): at most one
 * every RESYNC_GAP_MS, and RESYNC_BURST in RESYNC_WINDOW_MS; one asked for meanwhile waits (the newest reason
 * kept). The host takes at most one a guest every RESYNC_HOST_GAP_MS. One costs the host's whole world (a few
 * relay messages, batched) and a defeats record: next to the field's ~24 a second, nothing. */

/* (RESYNC_FULL: statesync_pc.c) */
#define RESYNC_GAP_MS 20000ull
#define RESYNC_WINDOW_MS 300000ull
#define RESYNC_BURST 4
#define RESYNC_HOST_GAP_MS 8000ull
#define RESYNC_HEAL_FRAMES 300  /* a world mismatch the host's whole world didn't heal by then */
#define RESYNC_AGAIN_FRAMES 1800 /* a drift again this soon after its heal: the heal didn't hold */
#define RESYNC_CHECK_FRAMES 300  /* the mirror's own check against the host's hash */
#define RESYNC_HITCH_MS 1500ull
#define RESYNC_SEAT_FAR 120.0f   /* the host: a guest's character this far from its report: its place again */

static struct {
    /* the guest */
    char why[96];                 /* the one waiting ("" none) */
    unsigned long long due;       /* ms: not before */
    unsigned long long last;      /* ms: the last one asked for */
    unsigned long long burst[RESYNC_BURST];
    unsigned long long frameMs;   /* the last settled field frame's time (the hitch's) */
    char frameMap[16];
    int hadHost;                  /* a session with the host before this one (a rejoin's) */
    unsigned mismatchAt;          /* G.frame of a world mismatch not healed yet (0 none) */
    unsigned healedAt;            /* G.frame the host's whole world was last taken after a mismatch */
    unsigned checkAt;
    unsigned roomFound, roomHealed, roomUnhealed, roomAt;
    unsigned progressAskedAt;     /* G.frame the digests' heal asked for the host's progress */
    unsigned blendUntil;          /* G.frame: a new epoch meanwhile is the resync's (blended, not snapped) */
    int dropSnaps;                /* tests: the host's whole worlds dropped here (a heal that didn't take) */
    unsigned asked;               /* this session's count (the status line) */
    /* the scenes' heals (onlfield 12-09, below "scenes: follow the host's, never hang") */
    unsigned hostFree;            /* frames in a row the host's game has been free (its keys on, in its field) */
    unsigned long long pressFirst, pressLast; /* ms: this streak of pressing on (portStateSyncGuestPressOn) */
    char pressSaid[32];
    unsigned long long pressSaidAt;
    unsigned long long sceneMissSince; /* ms: the host in a scene in this room and this game not held for it */
    unsigned long long loadSince;      /* ms: this game in a room change while the host is settled */
    unsigned long long stuckHealAt;    /* ms: the last stuck copy's heal */
    unsigned long long levelSince;     /* ms: a system level held here while the host is free */
    /* the host */
    unsigned long long hostAt[SS_PLAYERS + 1];
} RS;

/* the guest: an auto resync asked for (after `ms`: the link's backlog through first) */
static void resyncSoon(const char* why, unsigned long long ms) {
    if (ssNetIsHost() || !portStateSyncCoopGuest()) {
        return;
    }
    if (RS.why[0] == '\0' || ssNetMs() + ms < RS.due) {
        RS.due = ssNetMs() + ms;
    }
    snprintf(RS.why, sizeof(RS.why), "%s", why != NULL && why[0] ? why : "?");
}

static void resyncAuto(const char* why) {
    resyncSoon(why, 0);
}

/* statesync_world_pc.inc: a world mismatch found here (the host's whole world asked for); the host's taken */
static void resyncWorldMismatch(void) {
    if (RS.healedAt != 0 && G.frame - RS.healedAt < RESYNC_AGAIN_FRAMES) {
        resyncAuto("world mismatch again soon after its heal");
    }
    if (RS.mismatchAt == 0) {
        RS.mismatchAt = G.frame ? G.frame : 1;
    }
}

static void resyncWorldTaken(void) {
    if (RS.mismatchAt != 0) {
        RS.healedAt = G.frame;
    }
    RS.mismatchAt = 0;
}

/* tests: one of the host's whole worlds dropped here (1: dropped) */
static int resyncSnapDropped(void) {
    if (RS.dropSnaps <= 0) {
        return 0;
    }
    RS.dropSnaps--;
    ssLog("test: the host's whole world dropped here (the small heal kept from taking)");
    return 1;
}

/* statesync_coop_pc.inc's coopDigest: the digests' drift healed by the host's whole progress (asked for now) */
static void resyncProgressAsked(const char* what) {
    char why[96];
    if (RS.progressAskedAt != 0 && G.frame - RS.progressAskedAt < RESYNC_AGAIN_FRAMES) {
        snprintf(why, sizeof(why), "progress drift not healed (%s)", what);
        resyncAuto(why);
    }
    RS.progressAskedAt = G.frame;
}

/* ssOnSession: the guest's session with the host, new or resumed */
static void resyncSession(int player, int fresh) {
    if (ssNetIsHost() || player != 1) {
        return;
    }
    if (!fresh) {
        resyncSoon("reconnect", 1000); /* (its resent messages through first) */
    } else if (RS.hadHost) {
        resyncSoon("rejoin", 2000);
    }
    RS.hadHost = 1;
}

/* the host: a guest's full resync (C_RESYNC v[0] RESYNC_FULL), after its whole world went (1: taken, 0: too soon) */
static int resyncHostTake(int from) {
    const unsigned long long now = ssNetMs();
    if (from < 2 || from > SS_PLAYERS) {
        return 0;
    }
    if (RS.hostAt[from] != 0 && now - RS.hostAt[from] < RESYNC_HOST_GAP_MS) {
        ssLog("auto resync: player %d's ask %llu ms after its last: not now", from, now - RS.hostAt[from]);
        return 0;
    }
    RS.hostAt[from] = now;
    return 1;
}

static void resyncHostRest(int from) {
    int s;
    ssRoomHeldSend(); /* (the defeats this game keeps, told again) */
    for (s = 2; s <= 4; s++) {
        const PartyEntry* party = seatParty(s);
        float dx, dy, dz;
        if (holder(s) != from || party == NULL || !O[s].any || O[s].rep.seat != s) {
            continue;
        }
        dx = party->position.x - O[s].rep.x;
        dy = party->position.y - O[s].rep.y;
        dz = party->position.z - O[s].rep.z;
        if (dx * dx + dy * dy + dz * dz > RESYNC_SEAT_FAR * RESYNC_SEAT_FAR) {
            portStateSyncCoopSeatMoved(s, "a resync: its guest's report far from here");
        }
    }
    ssLog("auto resync: player %d's whole state sent (the world, the room's defeats, its character's place)", from);
}

/* the guest: a new epoch while a resync's is due: its character's way there blended (OG.blend*) */
static int resyncBlendNow(void) {
    return RS.blendUntil != 0 && (int)(RS.blendUntil - G.frame) > 0;
}

/* tests: $TTYD_SYNC_DRIFT_AT=<frame>[:stuck]: this guest's mirror of the host's world put off (its coins), as a
   lost delta would; ":stuck": the host's next whole world after it dropped here, so the small heal doesn't take
   (armed at the drift, not before: the join's own whole world came first and was the one dropped) */
static void resyncTest(void) {
    static int sRead, sAt, sStuck;
    if (!sRead) {
        const char* v = getenv("TTYD_SYNC_DRIFT_AT");
        sRead = 1;
        sAt = v != NULL ? (int)strtol(v, NULL, 10) : 0;
        sStuck = v != NULL && strstr(v, ":stuck") != NULL;
    }
    if (sAt > 0 && G.frame >= (unsigned)sAt && W.have && !ssNetIsHost()) {
        sAt = 0;
        RS.dropSnaps = sStuck ? 1 : 0;
        W.mirror.coins = (int16_t)(W.mirror.coins + 7);
        ssLog("test: this guest's mirror of the host's world put off (coins %d here)", W.mirror.coins);
    }
}

/* ---- scenes: follow the host's, never hang (onlfield 12-09) ----
 * A co-op guest's game runs its own copy of the room's scripts, so a scene the host's story starts plays here
 * too; its UI waits for this game's own A: an item's "You got" box (itemdrv.c), the important item's lecture
 * and any text box of its own (msgdrv.c), the mail's notice and window (evt_sub.c, evt_window.c). The host's
 * player read the host's and closed it; nobody closes this copy, and the item box's system level (2) stops
 * this game's scripts: online_story_39b's guest hung in gor_03 and then mid room change, gor_04's entry script
 * never run. The rule: such a copy presses on by itself once the host's game is free (its keys on, in its
 * field, not paused) for PRESS_ON_FRAMES and this game isn't held in the host's scene: what it showed is over
 * there. A copy still up STUCK_MS after that (a box that needs more than A) is healed: its system level let
 * go, the host's room entered again (this game's scripts begun anew from the host's world) and an auto resync.
 * The same when the host is in a scene in this room and this game isn't held for it for SCENE_MISS_MS (its
 * pull lost), and a room change that hasn't ended LOAD_STUCK_MS after the host's (a system level left over
 * stopping the room's entry script). Each heal is logged. */
#define PRESS_ON_FRAMES 30
#define STUCK_MS 6000ull
#define SCENE_MISS_MS 4000ull
#define LOAD_STUCK_MS 8000ull
#define STUCK_HEAL_GAP_MS 15000ull

int portStateSyncGuestPressOn(const char* what) {
    unsigned long long now;
    if (!G.on || ssNetIsHost() || !portStateSyncCoopGuest() || ssScenePulled() || RS.hostFree < PRESS_ON_FRAMES) {
        return 0;
    }
    now = ssNetMs();
    if (RS.pressLast == 0 || now - RS.pressLast > 1000) {
        RS.pressFirst = now; /* (a new streak) */
    }
    RS.pressLast = now;
    if (what == NULL) {
        what = "?";
    }
    if (strcmp(RS.pressSaid, what) != 0 || now - RS.pressSaidAt >= 2000) {
        snprintf(RS.pressSaid, sizeof(RS.pressSaid), "%s", what);
        RS.pressSaidAt = now;
        ssLog("co-op: this guest's own copy of %s pressed on: the host's game is free (its own read there)", what);
    }
    return 1;
}

/* the host's room entered again by this guest: its own copies of the room's scripts begun anew */
static void resyncReenter(const char* why) {
    static char sAgain[16];
    const Other* h = &G.pl[1];
    if (marioStGetSystemLevel() != 0) {
        ssLog("co-op heal: system level %u left by this game's own copy: let go", (unsigned)marioStGetSystemLevel());
        marioStSystemLevel(0);
    }
    if (h->info.valid && h->info.seq == SEQ_GAME && ssMapNameOk(h->info.map, sizeof(h->info.map)) &&
        seqGetSeq() == SEQ_GAME && !seqCheckSeq()) {
        snprintf(sAgain, sizeof(sAgain), "%s", h->info.map);
        snprintf(G.watchWarp, sizeof(G.watchWarp), "%s", sAgain);
        G.watchWarpAt = G.frame;
        ssLog("co-op heal: %s: the host's room %s entered again", why, sAgain);
        seqSetSeq(SEQ_MAP_CHANGE, sAgain, NULL); /* (seqSetSeq keeps the pointer) */
    }
    resyncAuto(why);
}

static void resyncSceneFrame(unsigned long long now) {
    const Other* h = &G.pl[1];
    const int linked = ssNetLinked(1) && h->info.valid;
    const int hostField = linked && h->info.seq == SEQ_GAME && !h->info.inBattle;
    const int pulled = ssScenePulled();
    RS.hostFree = hostField && !h->info.keysOff && !(h->info.paused & 1) && !pulled ? RS.hostFree + 1 : 0;
    if (gp == NULL) {
        return;
    }
    /* a copy pressed on for STUCK_MS and still up */
    if (RS.pressLast != 0 && now - RS.pressLast > 1000) {
        RS.pressLast = RS.pressFirst = 0; /* (it closed) */
    }
    if (RS.pressLast != 0 && now - RS.pressFirst >= STUCK_MS && now - RS.stuckHealAt >= STUCK_HEAL_GAP_MS) {
        char why[96];
        RS.stuckHealAt = now;
        snprintf(why, sizeof(why), "this game's own copy of %s still up %llu ms after the host's was over",
                 RS.pressSaid, now - RS.pressFirst);
        RS.pressLast = RS.pressFirst = 0;
        resyncReenter(why);
        return;
    }
    /* a system level this game's own copy of a scene holds (an item's get, 2: its box never reached, the guest's
       Mario never in the motion it waits for) while the host's game is free: it stops this game's scripts, its
       doors' among them (39b's stale gor_03 door) and the next room's entry. Let go; the copy's own script may
       wait on (this game's keys are the host's anyway) */
    if (marioStGetSystemLevel() != 0 && RS.hostFree >= PRESS_ON_FRAMES && G.seq == SEQ_GAME && !seqCheckSeq() &&
        !gp->inBattle && !winCheck()) {
        if (RS.levelSince == 0) {
            RS.levelSince = now;
        } else if (now - RS.levelSince >= STUCK_MS) {
            RS.levelSince = 0;
            ssLog("co-op heal: system level %u held by this game's own copy of a scene %llu ms after the host's "
                  "was over: let go",
                  (unsigned)marioStGetSystemLevel(), STUCK_MS);
            marioStSystemLevel(0);
        }
    } else {
        RS.levelSince = 0;
    }
    /* the host's scene in this room, this game not held for it */
    if (hostField && h->info.keysOff && !pulled && G.seq == SEQ_GAME && !seqCheckSeq() && !gp->inBattle &&
        !strcmp(h->info.map, gp->currentMapName) && !ssBattleBusy()) {
        if (RS.sceneMissSince == 0) {
            RS.sceneMissSince = now;
        } else if (RS.sceneMissSince != ~0ull && now - RS.sceneMissSince >= SCENE_MISS_MS) {
            char why[96];
            RS.sceneMissSince = ~0ull; /* (once while it lasts) */
            snprintf(why, sizeof(why), "the host's scene in %s not shown here for %llu ms", gp->currentMapName,
                     SCENE_MISS_MS);
            ssLog("co-op heal: %s", why);
            resyncAuto(why);
        }
    } else {
        RS.sceneMissSince = 0;
    }
    /* a room change of this game's that hasn't ended long after the host's */
    if (G.seq == SEQ_MAP_CHANGE && hostField) {
        if (RS.loadSince == 0) {
            RS.loadSince = now;
        } else if (now - RS.loadSince >= LOAD_STUCK_MS) {
            RS.loadSince = now; /* (again after as long, if this didn't do) */
            ssLog("co-op: this game's room change to %s not over %llu ms after the host settled in %s (system "
                  "level %u)",
                  gp->currentMapName, LOAD_STUCK_MS, h->info.map, (unsigned)marioStGetSystemLevel());
            if (marioStGetSystemLevel() != 0) {
                /* (its scripts stopped by a box left from the last room: begun again, the host's state taken) */
                ssLog("co-op heal: system level %u let go: the room's entry script runs",
                      (unsigned)marioStGetSystemLevel());
                marioStSystemLevel(0);
                resyncAuto("a room change held by a box left from the last room");
            }
        }
    } else {
        RS.loadSince = 0;
    }
}

/* the guest each frame */
static void resyncFrame(void) {
    const unsigned long long now = ssNetMs();
    unsigned found, healed, unhealed;
    int i, used = 0, roomWorse, roomAgain;
    /* (the room's session counts, followed every frame: only what grows while this guest plays together counts) */
    ssRoomDesyncCounts(&found, &healed, &unhealed);
    roomWorse = unhealed > RS.roomUnhealed || (found > RS.roomFound && found - healed > RS.roomFound - RS.roomHealed);
    roomAgain = found > RS.roomFound && RS.roomAt != 0 && G.frame - RS.roomAt < RESYNC_AGAIN_FRAMES;
    if (found > RS.roomFound) {
        RS.roomAt = G.frame;
    }
    RS.roomFound = found;
    RS.roomHealed = healed;
    RS.roomUnhealed = unhealed;
    if (!G.on) {
        RS.hadHost = 0; /* (the room's over: the next one's first session is a join, not a rejoin) */
        memset(RS.hostAt, 0, sizeof(RS.hostAt));
    }
    if (ssNetIsHost() || !ssNetConnected()) {
        if (ssNetIsHost() || !G.on) {
            RS.why[0] = '\0';
        }
        RS.frameMs = 0;
        RS.mismatchAt = 0;
        RS.hostFree = 0;
        return;
    }
    if (!portStateSyncCoopGuest()) {
        RS.why[0] = '\0';
        RS.hostFree = 0;
        return;
    }
    resyncTest();
    resyncSceneFrame(now);
    /* a hitch: a settled field frame this long after the last (a load between is no hitch) */
    if (gp != NULL && G.seq == SEQ_GAME && !seqCheckSeq() && !gp->inBattle) {
        if (RS.frameMs != 0 && !strcmp(RS.frameMap, gp->currentMapName) && now - RS.frameMs >= RESYNC_HITCH_MS) {
            char why[64];
            snprintf(why, sizeof(why), "a hitch of %llu ms here", now - RS.frameMs);
            resyncSoon(why, 500);
        }
        RS.frameMs = now;
        snprintf(RS.frameMap, sizeof(RS.frameMap), "%s", gp->currentMapName);
    } else {
        RS.frameMs = 0;
    }
    /* the world's drift: the mirror's own check, and a mismatch the host's whole world didn't heal */
    if (W.have && !W.stale && G.frame - RS.checkAt >= RESYNC_CHECK_FRAMES) {
        RS.checkAt = G.frame;
        if (worldHash(&W.mirror) != W.hash) {
            W.mismatches++;
            ssLog("WORLD MISMATCH rev %u: the mirror's hash %016llx, the host's %016llx (its own check)", W.rev,
                  worldHash(&W.mirror), W.hash);
            resyncWorldMismatch();
            worldAskWhole("the mirror's own check");
        }
    }
    if (RS.mismatchAt != 0 && G.frame - RS.mismatchAt >= RESYNC_HEAL_FRAMES) {
        RS.mismatchAt = 0;
        resyncAuto("world drift not healed");
    }
    /* the room's: a drift its heal couldn't put right, or one again soon after its heal */
    if (roomWorse) {
        resyncAuto("room drift not healed");
    } else if (roomAgain) {
        resyncAuto("room drift again soon after its heal");
    }
    if (RS.why[0] == '\0' || now < RS.due || !G.baseline || gp == NULL || G.seq != SEQ_GAME || gp->inBattle ||
        ssBattleBusy() || modeHold() || !ssNetLinked(1)) {
        return; /* (none, not yet, or a battle's or scene's: after it) */
    }
    /* the relay's budget */
    for (i = 0; i < RESYNC_BURST; i++) {
        used += RS.burst[i] != 0 && now - RS.burst[i] < RESYNC_WINDOW_MS;
    }
    if ((RS.last != 0 && now - RS.last < RESYNC_GAP_MS) || used >= RESYNC_BURST) {
        return; /* (it waits: the newest reason kept) */
    }
    {
        CoopMsg m;
        int oldest = 0;
        for (i = 1; i < RESYNC_BURST; i++) {
            if (RS.burst[i] < RS.burst[oldest]) {
                oldest = i;
            }
        }
        RS.burst[oldest] = now;
        RS.last = now;
        RS.asked++;
        ssLog("auto resync: %s", RS.why);
        RS.why[0] = '\0';
        RS.blendUntil = G.frame + 600;
        memset(&m, 0, sizeof(m));
        m.kind = C_RESYNC;
        m.v[0] = RESYNC_FULL;
        coopSend(1, &m);
        /* (another room than the host's: followed now, with the game's own loading look; the same room never
           loaded again) */
        if (G.pl[1].info.valid && G.pl[1].info.seq == SEQ_GAME && strcmp(G.pl[1].info.map, gp->currentMapName) != 0 &&
            !strcmp(G.watchWarp, G.pl[1].info.map)) {
            G.watchWarpAt = G.frame - FOLLOW_RETRY_FRAMES;
        }
    }
}
