/* ---- The spectator camera's statesync side (included by statesync_pc.c, after statesync_coop_pc.inc) ----
 *
 * port/include/port/spectate.h: a watcher picks whom it watches (spectate_pc.c keeps the pick). Here, where that
 * player's character is as this game knows it: a player in their own game, their own place and room (their
 * words, as their ghost is drawn: interpolate); a co-op seat's player, their character in the host's world (the
 * host's words: its Mario, partner, Luigi, follower or companion, as this game draws them). watchFrame then
 * goes after them as it goes after the host: their room (warped along), its hidden Mario where they are, so the
 * game's own camera frames them. The free camera holds the watcher where it is. The host (the default) is
 * watchFrame's own, unchanged. Nothing here is sent: the pick is this watcher's alone. */

int portStateSyncSpectatable(int player) {
    /* (a seated player quiet a while, loading a battle or a room, is still there to follow: seatedLinked) */
    if (!G.on || !G.watch || player < 1 || player > SS_PLAYERS || player == ssNetMe() ||
        !(present(player) || seatedLinked(player)) ||
        G.pl[player].info.watch || G.pl[player].count == 0) {
        return 0;
    }
    /* (a Pit's or Paper Tower's floor shares its room's name with every other floor: only the host's is
       followed there, as watchFrame always has) */
    return player == 1 || G.pl[player].info.coop || G.pl[player].info.modeFloor == 0;
}

static int spectateSpot(char map[16], float pos[3]) {
    const int p = portSpectateFollowed();
    SsGhostPose me, partner, luigi;
    int hasPartner = 0, hasLuigi = 0, s;
    const Other* o;
    if (p == 0) {
        return SPOT_HOLD; /* (the free camera: this room, the watcher's hidden Mario left where it is) */
    }
    if (p == 1 || !portStateSyncSpectatable(p)) {
        return SPOT_HOST;
    }
    s = coopTogether() ? seatOf(p) : 0;
    o = s >= 1 ? &G.pl[1] : &G.pl[p]; /* (a co-op seat's character is in the host's world, its words) */
    if (o->info.seq != SEQ_GAME && o->info.seq != SEQ_BATTLE) {
        return SPOT_HOLD; /* (between rooms, a scene of the title's: where they go next is waited for) */
    }
    snprintf(map, 16, "%s", o->info.map);
    if (o->info.seq != SEQ_GAME || !interpolate(s >= 1 ? 1 : p, &me, &partner, &hasPartner, &luigi, &hasLuigi)) {
        return SPOT_ROOM; /* (a battle: their room, joined under way there as the host's is) */
    }
    if (s == 2) {
        if (portBrothersOn() && hasLuigi) {
            me = luigi;
        } else if (hasPartner) {
            me = partner;
        } else {
            return SPOT_ROOM;
        }
    } else if (s >= 3 && !helperPose(1, s - 3, &me)) {
        return SPOT_ROOM;
    }
    pos[0] = me.x;
    pos[1] = me.y;
    pos[2] = me.z;
    return SPOT_FOLLOW;
}

static void spectateGo(int how, const char* map, const float pos[3], MarioWork* mario) {
    if (how == SPOT_HOLD) {
        screenNote("watch");
        return;
    }
    if (strcmp(map, gp->currentMapName) != 0) {
        /* (as after the host: once, then again every few seconds while this game is settled elsewhere) */
        const int again = !strcmp(G.watchWarp, map) && G.frame - G.watchWarpAt >= FOLLOW_RETRY_FRAMES;
        if ((strcmp(G.watchWarp, map) != 0 || again) && ssMapNameOk(map, 16) && !followHeld("watch", map)) {
            snprintf(G.watchWarp, sizeof(G.watchWarp), "%s", map);
            G.watchWarpAt = G.frame;
            ssLog("watch: player %d (followed) went to %s: after them%s", portSpectateFollowed(), map,
                  again ? " (again: this game is elsewhere)" : "");
            seqSetSeq(SEQ_MAP_CHANGE, G.watchWarp, NULL);
        }
        return;
    }
    if (how != SPOT_FOLLOW) {
        return;
    }
    screenNote("watch");
    mario->position.x = pos[0];
    mario->position.y = pos[1];
    mario->position.z = pos[2];
}
