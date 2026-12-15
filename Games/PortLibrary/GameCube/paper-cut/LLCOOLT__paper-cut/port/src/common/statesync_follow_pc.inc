/* Online co-op's follow lines (tests: $TTYD_ONLINE_FOLLOW; tools/port/online_follow.py reads them). Included by
 * statesync_pc.c.
 *
 * Every game in a co-op session, host and guests alike, says where it is each time that changes: its room, the house
 * door it shows from inside (evt_door.c), a scene on its screen, a battle and its part in it, the story; and again
 * once that has held for a second of wall time ("settled": where its camera, Mario and partner are then). The lines
 * carry the wall clock, so the host's and a guest's logs line up, and the host's input script's step, so a guest
 * left behind is named at the exact place: the map, the step that took the host there, the story.
 *
 *   [online-follow] change role=host p=1 t=1765212345678 f=1234 seq=4 map=gor_02 door=0001a2b3 scene=0 battle=0
 *                   bst=0 bid=00000000 watch=0 pulled=0 story=9 step=14 text="press a" hmap=gor_02 hseq=4 hbattle=0
 *   [online-follow] settled ... pos=12.0,0.0,-40.0 partner=1 ppos=... cam=12.0,180.0,520.0
 */

static unsigned long long followWallMs(void) {
    struct timespec ts;
#ifdef _WIN32
    timespec_get(&ts, TIME_UTC);
#else
    clock_gettime(CLOCK_REALTIME, &ts); /* the wall clock (host and guest logs line up); Android before API 29 has no timespec_get */
#endif
    return (unsigned long long)ts.tv_sec * 1000ull + (unsigned long long)(ts.tv_nsec / 1000000);
}

typedef struct FollowState {
    int seq;
    char map[16];
    uint32_t door;
    int scene;
    int battle;
    int bst;
    uint32_t bid;
    int watch;
    int pulled;
    int story;
} FollowState;

static void followRead(FollowState* f) {
    memset(f, 0, sizeof(*f));
    f->seq = G.seq;
    snprintf(f->map, sizeof(f->map), "%s", gp != NULL ? gp->currentMapName : "");
    f->door = G.seq == SEQ_GAME ? portStateSyncDoorInside() : 0;
    f->scene = G.seq == SEQ_GAME ? (portStateSyncSceneShown() != 0) : 0;
    f->battle = gp != NULL && (gp->inBattle || G.seq == SEQ_BATTLE);
    f->bst = portStateSyncBattleFollow(&f->bid, &f->watch);
    f->pulled = portStateSyncWatching();
    f->story = gp != NULL ? gp->gsw0 : -1;
}

static int finite3(float x, float y, float z) {
    return isfinite(x) && isfinite(y) && isfinite(z);
}

static void followSay(const char* kind, const FollowState* f) {
    const char* text = "";
    const int step = portInputStepNow(&text);
    const SsPeer* h = ssNetIsHost() ? NULL : ssPeerOf(1);
    char clean[100], where[200];
    size_t i, n = 0;
    for (i = 0; text[i] != '\0' && n + 1 < sizeof(clean); i++) {
        clean[n++] = text[i] == '"' ? '\'' : text[i];
    }
    clean[n] = '\0';
    where[0] = '\0';
    if (strcmp(kind, "settled") == 0 && G.seq == SEQ_GAME) {
        MarioWork* m = marioGetPtr();
        PartyEntry* party = partyGetPtr(marioGetPartyId());
        CameraEntry* cam = camGetPtr(CAMERA_3D);
        const int ok = m != NULL && finite3(m->position.x, m->position.y, m->position.z);
        snprintf(where, sizeof(where), " pos=%.1f,%.1f,%.1f partner=%d ppos=%.1f,%.1f,%.1f cam=%.1f,%.1f,%.1f",
                 ok ? m->position.x : 99999.0f, ok ? m->position.y : 99999.0f, ok ? m->position.z : 99999.0f,
                 party != NULL, party != NULL ? party->position.x : 0.0f, party != NULL ? party->position.y : 0.0f,
                 party != NULL ? party->position.z : 0.0f, cam != NULL ? cam->cameraPos.x : 99999.0f,
                 cam != NULL ? cam->cameraPos.y : 99999.0f, cam != NULL ? cam->cameraPos.z : 99999.0f);
    }
    printf("[online-follow] %s role=%s p=%d t=%llu f=%u seq=%d map=%s door=%08x scene=%d battle=%d bst=%d bid=%08x "
           "watch=%d pulled=%d story=%d step=%d text=\"%s\" hmap=%s hseq=%d hbattle=%d hbid=%08x hkeysoff=%d%s\n",
           kind, ssNetIsHost() ? "host" : (G.watch ? "watch" : "guest"), ssNetMe(), followWallMs(), G.frame, f->seq,
           f->map[0] ? f->map : "-", (unsigned)f->door, f->scene, f->battle, f->bst, (unsigned)f->bid, f->watch,
           f->pulled, f->story, step, clean, h != NULL && h->valid && h->map[0] ? h->map : "-",
           h != NULL && h->valid ? h->seq : -1, h != NULL && h->valid ? h->inBattle : -1,
           h != NULL && h->valid ? (unsigned)h->battleId : 0u, h != NULL && h->valid ? h->keysOff : -1, where);
    fflush(stdout);
}

/* each game frame of a session, after the co-op layers ran */
static void followFrame(void) {
    static int sOn = -1, sHave, sSettled;
    static FollowState sLast;
    static unsigned long long sSince;
    FollowState now;
    if (sOn < 0) {
        const char* e = getenv("TTYD_ONLINE_FOLLOW");
        sOn = e != NULL && *e != '\0' && *e != '0';
    }
    if (!sOn || !ssNetConnected()) {
        return;
    }
    followRead(&now);
    if (!sHave || memcmp(&now, &sLast, sizeof(now)) != 0) {
        sLast = now;
        sHave = 1;
        sSettled = 0;
        sSince = followWallMs();
        followSay("change", &now);
        return;
    }
    if (!sSettled && followWallMs() - sSince >= 1000) {
        sSettled = 1;
        followSay("settled", &now);
    }
}
