# Paper echoes

Faint paper silhouettes of other players passing through the room you're
in, a few seconds of someone's walk each, like the phantoms of other
worlds in some games. Nobody is named: an echo is only a path through a
room and which character walked it. Echoes are kept on the online relay
([ONLINE_RELAY.md](ONLINE_RELAY.md)), beside [paper notes](PAPER_NOTES.md),
and are shared by every release and language.

The setting Multiplayer → Notes and echoes → **Paper echoes**
turns them on or off. Off, nothing is fetched or sent.

## In the game

- **Seeing them**: entering a room, up to two of the echoes other players
  left there walk their paths, one shortly after the other: Mario's own
  figure (or Luigi's, Peach's, Bowser's... whoever they played as) drawn
  see-through in a pale grey-blue with a soft blur, fading in at the start
  of the walk and out at its end. They walk through everything: nothing
  bumps into them, and they never block the way. Each room visit plays
  them once; the next visit may start with another of the room's echoes.
- **Leaving them**: with the setting on, now and then a few seconds of your
  own walk through a room (about six, four places a second, with the way
  you face and whether you walk, run or jump) is sent, at most one a room
  visit and one every few minutes. Standing still isn't sent: a walk has
  to cover some ground. A battle, a scene or leaving the room before the
  walk is kept drops it.
- **What's sent**: the room's name, the Play as pick's number, and the
  walk's samples. No name, no player id, no save or device detail. The
  relay keeps only a hash of the sender's address, for its limits.
- **Online co-op**: the echoes show, each game drawing its own; they are
  only drawn (poses of their own, nothing of the game read but where Mario
  and the camera are, no random number taken), so the players' games stay
  the same.
- **Replays**: off while one records or plays, so a replay's playback shows
  exactly what its recording did.
- **An older relay**: one without echoes answers that it has none; the game
  then asks it nothing more about echoes until it starts again, and the
  rooms simply show none.

## Tests

The scenarios `paper_echoes_record_show` and `paper_echoes_off`
(`tests/port/testpass/`) use the local stand-in relay
(`tools/port/sync_test_relay.py`, `$TTYD_SYNC_TEST_RELAY`), never the live
one. In the first, one game walks Mario through a room and sends its echo;
a second game in the same room fetches it and draws it, with captures as it
fades in and mid-walk. The second plays with the setting off and checks
nothing is fetched or sent.

- `TTYD_ECHOES_TEST_POLL=<ms>`: an area fetched with no echoes is asked
  again after that long (a game that came in before another's echo was
  sent finds it).
- `TTYD_ECHOES_TEST_SHOT=<F1>,<F2>,...`: a capture `echo_<F>` as the first
  echo's walk reaches frame F.

The game logs `[echoes] ...` lines: the area's fetch, a walk recorded and
sent, the echoes picked, each drawn and faded out.

## On the relay

`port/relay/src/index.js`, the `Echoes` Durable Object, one per area (all
the maps that start with the same three letters):

    GET  /echoes?area=<AAA>   echoes <N>
                              <MAP> <HERO> <EVERY_MS> <X,Y,Z,DIR,POSE> ...   (each map's newest 3)
    POST /echoes?area=<AAA>   echo <MAP> <HERO> <EVERY_MS> <X,Y,Z,DIR,POSE> ...   -> ok

`HERO` is the Play as pick (0-15, 0 Mario), `EVERY_MS` the time between
samples (100-1000), `DIR` the facing in tens of degrees (0-35), `POSE` a
small number for stand, walk, run, jump or fall (+8 seen from behind; a
game that doesn't know one shows a stand). A refusal is a status other than
200 with `<why>: <words>` (`bad`, `today`).

The bounds:

- 4 to 40 samples an echo, places within ±20000, a body of 1 KiB at most;
- the newest 12 kept a map, its newest 3 sent; older than two weeks dropped;
- one address keeps at most 2 on a map (a newer one replaces its oldest
  there) and sends at most 60 a day in an area;
- the relay's usual per-address limit on its web requests applies too.

A relay without the `ECHOES` binding (`port/relay/wrangler.toml`) answers
404, which the games take as "no echoes here". `port/relay/test/echoes.mjs`
(run by `run_compat.sh`) checks all of the above.

## Requests on the Workers Free plan

Nothing is polled. For each player with echoes on:

- **fetching**: one request per area entered, kept 30 minutes (the last 8
  areas together), so walking back and forth asks nothing again; a failed
  fetch is tried again after 10 minutes;
- **sending**: at most one a room visit and one every 3 minutes, so at most
  20 an hour of play, fewer in practice (a walk must cover ground first);
- against an older relay: one request a run, then none.

So an hour of play costs one player roughly a fetch per area visited
(typically 5-15) and at most 20 sends: about 25-35 requests, each a Worker
request and a Durable Object request.
