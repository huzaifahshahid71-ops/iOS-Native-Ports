#!/usr/bin/env python3
"""The real online test: two players' games on the real WebSocket path, menus driven by input, a bad network.

What it does (and what the old online rows didn't):
- two separate Aurora processes (offscreen: never shown or focused), each with its own fresh user folder;
- no injected join: no $TTYD_SYNC_HOST_ROOM / JOIN_ROOM / TEST_RELAY, no god mode, no auto battle, no auto text,
  no warp, the house Labs left at the game's defaults. The host loads a normal story save from its file select,
  opens the Start menu's Multiplayer tab, Online..., Host a room, Copy room code (the system clipboard); the guest
  starts at the title, Multiplayer, Online..., Join by code..., Paste, Done. Every press is a device's (flows_pc.c's
  virtual controller and mouse: `dev pad`, `dev click`), read by the game as a player's;
- the game's own WebSocket client (online_ws_pc.c) and sealing, to the relay worker itself: `wrangler dev` here
  (--relay local, ws://), or the live relay (--relay live, wss:// through Cloudflare and TLS);
- a bad network: --rtt MS --loss PCT puts the local relay behind a forwarder in WSL2 whose eth0 is under
  `tc netem` (real packet delay and loss: the game's TCP retransmits, its WebSocket stalls);
- the host walks into real enemies (`walk_to npc`: the stick, a real touch), both games play the battle with their
  own controllers (A pressed every 24 frames: the command menus and every action command, judged on that game);
  player 2's turns are the guest's;
- pass or fail from both games' own state: "[mp] where" lines (map, battle, where each character is) from each,
  compared, battles counted on both sides, shots checked not black; the log lines only as the reason why.

    python tools/port/online_real.py --exe <build dir>/ttyd-us.exe \
        --relay local --rtt 150 --loss 2 --minutes 30 --out <out dir>/run1

Needs: wrangler (npx cache) for --relay local, WSL2 with tc for --rtt/--loss, Pillow for the shots.
Never deploys anything. The live relay run spends some of the relay's day (about 2 requests a second a room).
"""
import argparse
import datetime
import json
import os
import re
import shutil
import subprocess
import sys
import threading
import time

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
LIVE = "wss://papercut-relay.llcoolt.workers.dev"
SAVE = os.path.join("Ch 7", "Sewers East After First Card Key.gci")
NO_HOST_PADS = {"SDL_XINPUT_ENABLED": "0", "SDL_JOYSTICK_RAWINPUT": "0", "SDL_JOYSTICK_WGI": "0",
                "SDL_JOYSTICK_DIRECTINPUT": "0", "SDL_JOYSTICK_GAMEINPUT": "0", "SDL_JOYSTICK_HIDAPI": "0",
                "SDL_JOYSTICK_MFI": "0", "SDL_JOYSTICK_IOKIT": "0"}
WHERE = re.compile(r"\[mp\] where: map '(?P<map>\w*)' story (?P<story>-?\d+) seq (?P<seq>\d+) battle (?P<battle>\d)"
                   r".*?players (?P<players>\d+) guest (?P<guest>\d)")


def wsl(cmd, timeout=60):
    """a bash command line in WSL (root), its output"""
    r = subprocess.run(["wsl.exe", "-d", os.environ.get("ONLINE_REAL_WSL", "Ubuntu-24.04"), "--", "bash", "-c", cmd],
                       capture_output=True, timeout=timeout, env=dict(os.environ, MSYS_NO_PATHCONV="1"))
    return r.stdout.decode("utf-8", "replace").replace("\0", "").strip()


def wsl_path(p):
    p = os.path.abspath(p).replace("\\", "/")
    return "/mnt/" + p[0].lower() + p[2:]


def settings_txt(user, extra):
    s = {"skip_intro": 1, "fullscreen": 0, "discord_status": 0, "settings_hint_shown": 1, "update_check": 0,
         "paper_notes": 0, "background_input": 1, "window_w": 960, "window_h": 540,
         "wide_hud_050": 1, "remake_look_060": 1, "recap_060": 1, "pm64_partners_060": 1,
         "defaults_070": 1, "bindings_070": 1,
         }
    s.update(extra)
    with open(os.path.join(user, "settings.txt"), "w") as f:
        for k, v in s.items():
            f.write("%s=%s\n" % (k, v))


# ---- the players' scripts (port/src/common/input_pc.c, flows_pc.c's dev steps) ----

def host_script(a):
    s = ["dev pad 1 attach xbox", "dev wait 30",
         # the title, its menu's Play, the file select, file 1: A is what a player presses through all of them
         "dev mash pad 1 a field 6000", "press_until_control a 6000", "where coop 900", "shot h_field"]
    # (--pre: before hosting, alone: a practice warp to another area's room, its foes the session's battles)
    pre = [r.strip() for r in a.pre.split(";") if r.strip()]
    if pre:
        s += pre + ["dev until settled 1800", "where coop 300", "shot h_pre"]
    s += [
         # the Start menu's Multiplayer tab, Online..., Host a room, Copy room code
         "dev mash pad 1 start menu 900", "dev wait 40", "dev click tab:online", "dev wait 60",
         "dev ifnot page=online then click tab:online", "dev wait 60", "shot h_tab",
         # (a row's first click puts the cursor on it, the second chooses it: as with a mouse)
         "dev click orow:Online...", "dev wait 10", "dev click orow:Online...", "dev wait 40",
         "dev click orow:Host_a_room", "dev wait 10", "dev click orow:Host_a_room", "dev wait 240", "shot h_hosted",
         "dev click orow:Copy_room_code", "dev wait 10", "dev click orow:Copy_room_code", "dev wait 40", "shot h_room",
         "dev pad 1 start 4", "dev until nomenu 600",
         "dev ifnot menu closed then pad 1 b 4", "dev ifnot menu closed then pad 1 b 4",
         # the guest comes in (its join is typed by its own player): wait for it in the same room
         "wait_peer coop %d" % (60 * 600), "wait_peer room 6000", "dev wait 180", "where coop 600", "shot h_together"]
    # then the session: walk into an enemy, fight it with the controller, back in the field, again
    # to the enemies' room (Petal Meadows Begining's hei_00 has none: east past x -100 Hooktail's shadow flies over
    # (story 24, A through it), then hei_13 and its foes); the guest's game follows the host's as a player's does
    for step in [r.strip() for r in a.route.split(";") if r.strip()]:
        s += [step]
    s += ["dev until settled 1800", "where coop 300"]
    s += ["shot h_enemies"]
    for i in range(a.battles):
        s += ["dev wait 150", "where npcs"]
        if a.enemy:
            s += ["walk_to npc %s 2400" % a.enemy]
        # walk about the room until one of its enemies (they come at Mario once they see him) touches him
        # (tik_01's Spiky Goomba is east and below the west door Mario comes in by: to the front, east, jumps up the
        # broken steps at x -12, east over the top and down to its floor at y -50, where it comes at him)
        # (the controller's stick, a walk: each push only while no battle has begun, so a battle met on the way is
        # left to the turns below; an input step such as walk_to holds the script through a battle met during it,
        # and Mario's turns then never come: one session sat 9 minutes at his first menu)
        walks = a.walk.split("|")  # (one walk per battle, '|' between them: the last for the rest)
        for d in [w.strip() for w in walks[min(i, len(walks) - 1)].split(";") if w.strip()]:
            s += [d if " " in d else "dev ifnot battle then pad 1 %s %s" % tuple((d + ":80").split(":")[:2])]
        s += ["dev until battle 900",
              "shot h_battle%02d" % i]
        # Mario's turns by the controller: the ring to Hammer (tik_01's Spiky Goombas hurt a jump: A alone, always
        # Jump, lost every fight), A through the target and the swing, A through the enemies' turns (guards), until
        # his next turn's menu; after the battle the waits just run out (dev until/mash never end a script)
        for t in range(a.turns):
            # (the ring turned by the stick until it rests on Hammer: a click on the ring's entry wasn't on the screen;
            # an A in the move list or the target pick that follows is what a player presses there too)
            s += ["dev ifnot battle over then until battle menu mario 1500"]
            # (the first turns on Jump, the ring as it comes: a Spiky Goomba takes nothing from it, so the battle
            # lasts and player 2's partner gets its turns, the outcomes the network has to carry back in time)
            for k in range(4 if t >= a.jump_turns else 0):
                s += ["dev ifnot battle cursor=hammer then pad 1 right 4", "dev wait 12"]
            s += ["dev ifnot battle over then pad 1 a 4", "dev wait 30",
                  "dev ifnot battle over then pad 1 a 4", "dev wait 30",
                  "dev ifnot battle over then pad 1 a 4", "dev wait 30",
                  "dev ifnot battle over then mash pad 1 a battle menu mario 1500"]
        s += ["dev mash pad 1 a battle over 6000",
              "dev until settled 1800",
              "where coop 300",
              "shot h_after%02d" % i]
        if a.host_busy:
            # the host busy its own way (a shop's talk, a scene) while player 2 presses its field buttons
            s += [st.strip() for st in a.host_busy.split(";") if st.strip()]
        elif a.busy_host:
            # the host in its Start menu ~9 s while player 2 presses its field buttons
            s += ["dev pad 1 start 4", "dev wait 300", "shot h_menu%02d" % i, "dev wait 240", "dev pad 1 start 4",
                  "dev until nomenu 300", "dev ifnot menu closed then pad 1 b 4", "dev ifnot menu closed then pad 1 b 4"]
        s += [
              # a walk about between fights: both players move in the field
              "dev pad 1 left 50", "dev pad 1 right 50", "dev wait 120"]
        if i % a.exit_every == a.exit_every - 1:
            # out and in again, both games through each door. (The sewers keep a beaten foe away until the area is
            # left, online too (portDefeatsMapLoad's shared rule), and the way back from Rogueport is a pipe the
            # script couldn't take reliably: so one battle a session here, then field play to the session's end.
            # More battles: more sessions.)
            outs = a.respawn.split("|")  # (one way out and back per battle, '|' between them: the last for the rest)
            s += [st.strip() for st in outs[min(i, len(outs) - 1)].split(";") if st.strip()] + ["where coop 300"]
    s += ["where coop", "dev wait 2000000"]
    return s


def guest_script(a):
    s = ["dev pad 1 attach xbox", "dev wait 30",
         # Press Start, the title menu's third button (Multiplayer)
         # (the boot's logos first: A until the title menu's buttons are up)
         "dev mash pad 1 a menu 6000", "dev wait 60", "dev pad 1 dright 4", "dev wait 20", "dev pad 1 dright 4", "dev wait 20",
         "shot g_title", "dev pad 1 a 4", "dev wait 180", "dev ifnot page=online then click tab:online", "dev wait 60",
         "shot g_tab",
         "dev click orow:Online...", "dev wait 10", "dev click orow:Online...", "dev wait 40",
         "dev click orow:Join_by_code...", "dev wait 10", "dev click orow:Join_by_code...", "dev wait 40", "shot g_keys",
         # the page's keyboard: X pastes (its hint says so), Start is OK
         "dev pad 1 west 4", "dev wait 30", "shot g_code", "dev pad 1 start 4", "dev wait 30",
         "wait_peer here 36000", "dev until field 7200", "dev until settled 1800", "where coop 600", "shot g_together",
         "dev pad 1 right 40", "dev pad 1 left 40"]
    if a.guest_early_act >= 0:
        # player 2's field buttons soon after joining, while the host's route runs (a story scene, a shop's talk)
        s += ["dev wait %d" % a.guest_early_act]
        for k in range(6):
            s += ["dev pad 1 b 4", "dev wait 45", "dev pad 1 x 4", "dev wait 45", "dev pad 1 a 4", "dev wait 45"]
        s += ["shot g_early"]
    for i in range(a.battles):
        # (pictures while it waits: what this player sees through the host's doors and the resyncs)
        for j in range(3):
            s += ["dev until battle 1200", "shot g_wait%02d_%d" % (i, j)]
        s += ["dev until battle 1800",
              "shot g_battle%02d" % i,
              "dev mash pad 1 a battle over 30000",
              "dev until settled 1800",
              "where coop 300",
              "shot g_after%02d" % i,
              "dev pad 1 right 30", "dev pad 1 left 30"]
        if a.busy_host or a.host_busy:
            # the field buttons a player presses while the host has its Start menu open (the host's script opens it
            # after the same battle): each must happen after or say why on screen ("fieldact:" in the logs)
            # (after the host's own settle and picture, ~5 s: its menu is up by then)
            s += ["dev wait %d" % a.guest_act_wait]
            for k in range(4):
                s += ["dev pad 1 b 4", "dev wait 45", "dev pad 1 x 4", "dev wait 45", "dev pad 1 a 4", "dev wait 45"]
            s += ["shot g_acts%02d" % i]
    s += ["where coop", "dev wait 2000000"]
    return s


# ---- the pieces ----

class Game:
    def __init__(self, role, a, out, relay):
        self.role, self.a = role, a
        self.dir = os.path.join(out, role)
        self.user = os.path.join(self.dir, "user")
        self.shots = os.path.join(self.dir, "shots")
        os.makedirs(self.user, exist_ok=True)
        os.makedirs(self.shots, exist_ok=True)
        settings_txt(self.user, {"online_name": "Real " + role.capitalize()})
        if role == "host":
            card = os.path.join(self.user, "USA", "Card A")
            os.makedirs(card, exist_ok=True)
            shutil.copy(a.save, os.path.join(card, "01-G8ME-mariost_save_file.gci"))
        script = host_script(a) if role == "host" else guest_script(a)
        self.script = os.path.join(self.dir, "input.txt")
        with open(self.script, "w") as f:
            f.write("\n".join(script) + "\n")
        self.env = dict(os.environ, **NO_HOST_PADS)
        for k in list(self.env):
            if k.startswith("TTYD_"):
                del self.env[k]  # (nothing of the shell's: only what a player's game has, plus the test's own below)
        self.env.update(TTYD_FAST="1",              # (the house rule; frames paced at 60 below while linked)
                        TTYD_SYNC_PACE="60",        # a player's 60 frames a second whenever the games are linked
                        TTYD_USER_DIR=self.user, TTYD_CACHE_DIR=os.path.join(self.dir, "cache"),
                        TTYD_SHOT_DIR=self.shots, TTYD_INPUT=self.script, TTYD_TITLE_MENU="1",
                        TTYD_OFFSCREEN="1", TTYD_WINDOW_POS="-5000,-5000", SDL_WINDOW_ACTIVATE_WHEN_SHOWN="0",
                        TTYD_NO_LAUNCHER="1", TTYD_WATCHDOG="120",
                        TTYD_ONLINE_RELAY=relay, TTYD_ONLINE_SERVICES="https://127.0.0.1:9")
        if a.direct is not None:
            self.env["TTYD_SYNC_DIRECT"] = a.direct
        if role == "host" and getattr(a, "host_env", None):
            for kv in a.host_env.split(","):
                if "=" in kv:
                    k, v = kv.split("=", 1)
                    self.env[k.strip()] = v.strip()
        self.p = None
        self.log_path = os.path.join(self.dir, "log.txt")

    def start(self):
        exe = self.a.exe
        if not self.a.no_copy:  # (a copy per game, so a build can link the original meanwhile)
            exe = os.path.join(os.path.dirname(self.a.exe), "ttyd-us-real-%s.exe" % self.role)
            shutil.copy2(self.a.exe, exe)
        self.log = open(self.log_path, "w", encoding="utf-8", errors="replace")
        self.p = subprocess.Popen([exe, self.a.iso], cwd=os.path.dirname(self.a.exe), env=self.env,
                                  stdout=self.log, stderr=subprocess.STDOUT)
        self.started = time.time()
        with open(os.path.join(os.path.dirname(self.dir), "pids.txt"), "a") as f:
            f.write("%s %d\n" % (self.role, self.p.pid))  # (a run stopped from outside: taskkill /PID these)

    def text(self):
        try:
            with open(self.log_path, encoding="utf-8", errors="replace") as f:
                return f.read()
        except OSError:
            return ""

    def stop(self):
        if self.p and self.p.poll() is None:
            self.p.kill()
            try:
                self.p.wait(10)
            except subprocess.TimeoutExpired:
                pass
        if self.p:
            self.log.close()


def shape_on(rtt, loss, relay_port):
    """the forwarder in WSL, netem on its eth0: (process, ws:// address for the games)"""
    fwd = os.path.join(REPO, "tools", "port", "online_fwd.py")
    # (parsed here: wsl.exe hands its arguments to a shell again, so an awk program's $3 came back empty and the
    # forwarder was told to reach "default via 172.19.208.1 dev eth0 ...")
    gw = re.search(r"default via (\d+\.\d+\.\d+\.\d+)", wsl("ip route")).group(1)
    ip = re.search(r"inet (\d+\.\d+\.\d+\.\d+)/", wsl("ip -4 addr show eth0")).group(1)
    half = rtt / 2.0  # (netem delays WSL's egress only: each direction crosses it once, so the round trip is 2x)
    jitter = max(1.0, half * 0.1)
    q = "delay %.0fms %.0fms distribution normal" % (half, jitter) if rtt > 0 else ""
    if loss > 0:
        q += " loss %.1f%%" % (loss / 2.0)  # (likewise: each leg's share, so a round trip loses about LOSS%)
    global SHAPE_Q
    SHAPE_Q = q
    wsl("tc qdisc del dev eth0 root 2>/dev/null; " + ("tc qdisc add dev eth0 root netem %s" % q if q else "true"))
    shown = wsl("tc qdisc show dev eth0 | head -1")
    p = subprocess.Popen(["wsl.exe", "-d", os.environ.get("ONLINE_REAL_WSL", "Ubuntu-24.04"), "--", "python3",
                          wsl_path(fwd), "9787", gw, str(relay_port)], env=dict(os.environ, MSYS_NO_PATHCONV="1"),
                         stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    time.sleep(3)
    return p, "ws://%s:9787" % ip, shown


SHAPE_Q = ""


def blackout(on):
    """every packet of both legs dropped (a phone in a tunnel, Wi-Fi gone) or back to the row's shaping"""
    if on:
        wsl("tc qdisc del dev eth0 root 2>/dev/null; tc qdisc add dev eth0 root netem loss 100%")
    else:
        wsl("tc qdisc del dev eth0 root 2>/dev/null; " + ("tc qdisc add dev eth0 root netem %s" % SHAPE_Q
                                                          if SHAPE_Q else "true"))


def shape_off():
    try:
        wsl("tc qdisc del dev eth0 root 2>/dev/null; true")
    except Exception:
        pass


WRANGLER = os.path.expanduser("~/AppData/Local/npm-cache/_npx/32026684e21afda6/node_modules/wrangler/bin/wrangler.js")


def relay_start(port, log, state):
    """wrangler dev with the repo's worker (port/relay), local only: never a deploy"""
    env = dict(os.environ, WRANGLER_SEND_METRICS="false", CI="1")
    p = subprocess.Popen(["node", os.environ.get("ONLINE_REAL_WRANGLER", WRANGLER), "dev", "--local", "--ip", "0.0.0.0",
                          "--port", str(port), "--persist-to", state], cwd=os.path.join(REPO, "port", "relay"),
                         env=env, stdout=open(log, "a"), stderr=subprocess.STDOUT)
    for _ in range(90):
        try:
            import urllib.request
            urllib.request.urlopen("http://127.0.0.1:%d/budget" % port, timeout=2).read()
            return p
        except Exception:
            time.sleep(1)
    return p


def relay_stop(p):
    # (wrangler's own children (workerd) end with it: taskkill /T on Windows)
    if p and p.poll() is None:
        if os.name == "nt":
            subprocess.run(["taskkill", "/T", "/F", "/PID", str(p.pid)], capture_output=True)
        else:
            p.kill()
        try:
            p.wait(20)
        except subprocess.TimeoutExpired:
            pass


def clipboard():
    try:
        return subprocess.run(["powershell", "-NoProfile", "-Command", "Get-Clipboard"], capture_output=True,
                              text=True, timeout=20).stdout.strip()
    except Exception:
        return ""


def not_black(path):
    try:
        from PIL import Image, ImageStat
        im = Image.open(path).convert("L")
        st = ImageStat.Stat(im)
        return st.mean[0] > 8 and st.stddev[0] > 4
    except Exception:
        return None


# ---- the verdict ----

def summarize(host, guest, a, extra):
    ht, gt = host.text(), guest.text()
    r = {"rtt": a.rtt, "loss": a.loss, "relay": a.relay_label, "minutes": round(extra["seconds"] / 60, 1)}
    hw = [m.groupdict() for m in WHERE.finditer(ht)]
    gw = [m.groupdict() for m in WHERE.finditer(gt)]
    r["host_where"] = len(hw)
    r["guest_where"] = len(gw)
    r["joined"] = bool(re.search(r"\[online\] joined|join(ed)? the room|coop: linked|guest .* joined", gt))
    r["host_together_lines"] = sum(1 for w in hw if int(w["players"]) >= 2)
    r["guest_coop_lines"] = sum(1 for w in gw if w["guest"] == "1")
    # battles from each game's own log (statesync_battle_pc.c's lines)
    pat = {
        "battle_started": r"the shared battle begins",
        "battle_ended": r"(the shared battle ends|battle \d+: over|shared battle .* ends|battle \d+ ends)",
        "miss": r"never came \(",
        "takeover": r"(plays their units|takes over|B_TAKE|played by A)",
        "a_gone": r"(finishes alone|player 1 unreachable)",
        "watch_fallback": r"watches from the field",
        "not_taken": r"this battle alone",
        "drift": r"(?-i:\bDRIFT\b)",  # (the real ones are capitals: "DRIFT room ...", "DRIFT battle stage")
        "resync": r"auto resync",
        "reconnect": r"net: (the relay restarted the connection|nothing from the relay|asking the relay again|into the room again|can't reach the host)",
        "link_lost": r"(link (lost|dropped)|connection (lost|closed)|disconnected)",
        "refused": r"refused",
        "flows_fail": r"\[flows\] FAIL",
        "stuck": r"\[flows\] STUCK",
        "input_fail": r"\[input\].*(FAIL|not reached)",
        "crash": r"(OSPanic|Assertion failed|\[crash\]|crashed|SIGSEGV|EXCEPTION_)",
    }
    for side, t in (("host", ht), ("guest", gt)):
        for k, p in pat.items():
            r["%s_%s" % (side, k)] = len(re.findall(p, t, flags=re.I))
    # player 2's own commands and outcomes: what the guest's game decided with its own controller
    r["guest_cmds_sent"] = len(re.findall(r"battle \d+: .*(my (command|outcome)|sent (cmd|res)|R_CMD)", gt, re.I))
    shots = {}
    for g in (host, guest):
        for f in sorted(os.listdir(g.shots)) if os.path.isdir(g.shots) else []:
            if f.endswith(".png"):
                shots[g.role + "/" + f] = not_black(os.path.join(g.shots, f))
    r["shots"] = len(shots)
    r["shots_black"] = sorted(k for k, v in shots.items() if v is False)
    # the same room on both screens, at the end of each battle: the host's and the guest's where lines paired
    hmaps = [w["map"] for w in hw if w["battle"] == "0" and w["map"]]
    gmaps = [w["map"] for w in gw if w["battle"] == "0" and w["map"]]
    r["host_maps"] = sorted(set(hmaps))
    r["guest_maps"] = sorted(set(gmaps))
    r["exit_host"] = host.p.poll() if host.p else None
    r["exit_guest"] = guest.p.poll() if guest.p else None
    r.update(extra)
    return r


def row_passed(r, want):
    """True, or the first reason it failed: both games together, battles fought to their end on both, player 2's
    outcomes never taken as misses, no drift, no crash, no black picture"""
    if "error" in r:
        return r["error"]
    if r.get("ended_early"):
        return "a game ended early: " + r["ended_early"]
    if not r.get("code_on_clipboard"):
        return "the host's room code never reached the clipboard"
    if r.get("guest_coop_lines", 0) == 0:
        return "the guest never followed the host's game"
    need = want.get("battles", 3)
    for side in ("host", "guest"):
        if r.get(side + "_battle_ended", 0) < need:
            return "%s: %d shared battles ended, %d wanted" % (side, r.get(side + "_battle_ended", 0), need)
    if r.get("host_miss", 0) > want.get("misses", 0):
        return "player 2's outcomes taken as misses: %d" % r["host_miss"]
    for k in ("host_drift", "guest_drift", "host_crash", "guest_crash", "host_takeover", "host_a_gone",
              "guest_a_gone", "host_watch_fallback", "guest_watch_fallback"):
        if r.get(k, 0) > want.get(k, 0):
            return "%s: %d" % (k, r[k])
    for k in sorted(r):
        if k.endswith("_title_back") and r[k] > 0:
            return "%s: sent back to the title %d times mid-session" % (k[:-len("_title_back")], r[k])
        if k.endswith("_resync") and r[k] > want.get("resync", 4):
            return "%s: %d auto resyncs" % (k, r[k])
    if r.get("shots_black"):
        return "black pictures: " + ", ".join(r["shots_black"][:4])
    if r.get("minutes", 0) < want.get("minutes", 0):
        return "only %.1f minutes" % r.get("minutes", 0)
    return True


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--exe", required=True)
    ap.add_argument("--iso", default=os.path.join(os.path.dirname(REPO), "ttyd-port", "orig", "G8ME01",
                                                  "Paper Mario - The Thousand-Year Door.iso"))
    ap.add_argument("--save", default=os.path.join(os.path.dirname(REPO), "ttyd-port", "data", "saves", "gci_us",
                                                   "TTYD Saves", SAVE))
    ap.add_argument("--relay", default="local", help="local (wrangler dev on --relay-port), live, or a ws(s):// URL")
    ap.add_argument("--relay-port", type=int, default=8787)
    ap.add_argument("--rtt", type=float, default=0, help="added round trip in ms (local relay only: WSL netem)")
    ap.add_argument("--loss", type=float, default=0, help="packet loss in %% over a round trip (local relay only)")
    ap.add_argument("--minutes", type=float, default=30)
    ap.add_argument("--battles", type=int, default=24, help="(the input script holds at most 4095 steps: ~150 a battle)")
    # (the save: chapter 7's Mario in the sewers' tik_01, its Goombas and Spinies a jump each; Petal Meadows Begining's
    # Mario has 6 HP and mashing A jumped on a Spiky Goomba: a game over in the first battle)
    ap.add_argument("--host-busy", default="", help="the host's steps after each battle in place of --busy-host's Start "
                                                  "menu (;-separated): a shop's talk, a scene; the guest acts meanwhile")
    ap.add_argument("--guest-act-wait", type=int, default=300, help="frames the guest waits after a battle before acting")
    ap.add_argument("--guest-early-act", type=int, default=-1, help="the guest acts this many frames after joining "
                                                                    "(while the host's --route runs), -1 never")
    ap.add_argument("--pre", default="", help="the host's steps after its file loads, before it hosts (;-separated): "
                                            "e.g. practice warp hei_01, another area's foes")
    ap.add_argument("--route", default="", help="the host's input steps first (;-separated), to the enemies")
    ap.add_argument("--enemy", default="", help="walk_to npc's NPC (name or index) first, else a walk about the room")
    ap.add_argument("--jump-turns", type=int, default=2, help="Mario's first turns on Jump (the battle lasts)")
    ap.add_argument("--turns", type=int, default=6, help="Mario's turns played per battle (then A to its end)")
    ap.add_argument("--respawn", default="walk_to w_bero_1 1800; dev until settled 1200; walk_to e_bero 1800; "
                    "dev until settled 1200",
                    help="the host's steps after each battle (;-separated): out the west door and back in")
    ap.add_argument("--exit-every", type=int, default=1, help="--respawn's steps after every Nth battle")
    ap.add_argument("--walk", default="down:62;right;right;right;" + ";".join(["right+a:30;right:60"] * 6),
                    help="the host's steps to meet an enemy (;-separated; DIR[:FRAMES]: the stick, 80 frames by default)")
    ap.add_argument("--direct", default=None, help="TTYD_SYNC_DIRECT for both games (default: the game's own)")
    ap.add_argument("--no-copy", action="store_true", help="run --exe itself (another's build dir: nothing written there)")
    ap.add_argument("--own-relay", action="store_true",
                    help="start wrangler dev for the run (else one must already listen on --relay-port)")
    ap.add_argument("--relay-restart-at", type=float, default=0,
                    help="seconds into the session: the local relay stopped and started again (a deploy's restart)")
    ap.add_argument("--guests", type=int, default=1, help="1-3 guests (players 2-4), each its own game and user dir")
    ap.add_argument("--busy-host", action="store_true",
                    help="after each battle the host opens its Start menu while player 2 presses B, X and A")
    ap.add_argument("--blackout-at", default="", help="SECONDS, or battle+SECONDS: both legs dropped (shaped runs)")
    ap.add_argument("--blackout-secs", type=float, default=12)
    ap.add_argument("--host-env", default="", help="KEY=VAL,... for the host's game only (TTYD_MAP=... and the like)")
    ap.add_argument("--out", required=True)
    ap.add_argument("--matrix", default=None,
                    help="a rows file (tests/port/online_real/gate.json): each row's options over these, one after "
                         "another, each in OUT/<row name>; a summary in OUT/summary.json")
    a = ap.parse_args()
    if not os.path.isabs(a.save):  # (a gate row's save: under the saves' folder, "Ch 1/Petal Meadows Begining.gci")
        a.save = os.path.join(os.path.dirname(REPO), "ttyd-port", "data", "saves", "gci_us", "TTYD Saves", a.save)
    if a.matrix:
        with open(a.matrix) as f:
            rows = json.load(f)["rows"]
        summary = []
        for row in rows:
            cmd = [sys.executable, os.path.abspath(__file__)]
            for k, v in vars(a).items():
                if k in ("matrix", "out") or v is None or v is False or k.replace("_", "-") in row or k in row:
                    continue
                cmd += ["--" + k.replace("_", "-")] + ([] if v is True else [str(v)])
            for k, v in row.items():
                if k not in ("name", "pass") and v is not False:
                    cmd += ["--" + k.replace("_", "-")] + ([] if v is True else [str(v)])
            cmd += ["--out", os.path.join(a.out, row["name"])]
            print("== row", row["name"], flush=True)
            subprocess.run(cmd)
            try:
                with open(os.path.join(a.out, row["name"], "result.json")) as f:
                    r = json.load(f)
            except OSError:
                r = {"error": "no result"}
            r["row"] = row["name"]
            r["passed"] = row_passed(r, row.get("pass", {}))
            summary.append(r)
            with open(os.path.join(a.out, "summary.json"), "w") as f:
                json.dump(summary, f, indent=1)
        for r in summary:
            print("%-20s %s" % (r["row"], "PASS" if r["passed"] is True else "FAIL: %s" % r["passed"]))
        sys.exit(0 if all(r["passed"] is True for r in summary) else 1)
    out = os.path.abspath(a.out)
    if os.path.exists(out):
        shutil.rmtree(out)
    os.makedirs(out)
    fwd = None
    relay_p = None
    relay_log = os.path.join(out, "relay.log")
    relay_state = os.path.join(out, "relay-state")
    with open(os.path.join(out, "pids.txt"), "a") as f:
        f.write("harness %d\n" % os.getpid())
    if a.relay == "local" and a.own_relay:
        relay_p = relay_start(a.relay_port, relay_log, relay_state)
        with open(os.path.join(out, "pids.txt"), "a") as f:
            f.write("relay %d\n" % relay_p.pid)
    if a.relay == "local":
        relay = "ws://127.0.0.1:%d" % a.relay_port
        a.relay_label = "local wrangler dev"
        if a.rtt > 0 or a.loss > 0:
            fwd, relay, shown = shape_on(a.rtt, a.loss, a.relay_port)
            a.relay_label += " via WSL netem (%s)" % shown
    elif a.relay == "live":
        relay, a.relay_label = LIVE, "live " + LIVE
        if a.rtt > 0 or a.loss > 0:
            sys.exit("--rtt/--loss shape the local relay only (the live one is reached over TLS by name)")
    else:
        relay, a.relay_label = a.relay, a.relay
    print("relay:", a.relay_label, flush=True)
    host, guest = Game("host", a, out, relay), Game("guest", a, out, relay)
    more = [Game("guest%d" % (n + 2), a, out, relay) for n in range(max(0, min(3, a.guests) - 1))]
    t0 = time.time()
    extra = {"started": datetime.datetime.now().isoformat(timespec="seconds")}
    try:
        before = clipboard()
        host.start()
        # the host's code: on the clipboard by its Copy room code, its first half the one its log names (the log
        # shows only that half: "in the relay's room ABCD as the host")
        code, deadline = None, time.time() + 900
        while time.time() < deadline and host.p.poll() is None:
            m = re.search(r"in the relay's room (\w{4}) as the host", host.text())
            clip = clipboard().strip()
            if m and clip != before and clip.upper().replace("-", "").startswith(m.group(1).upper()):
                code = clip
                break
            time.sleep(3)
        extra["code_half_in_log"] = bool(re.search(r"in the relay's room (\w{4}) as the host", host.text()))
        extra["code_on_clipboard"] = bool(code)
        print("host code on the clipboard:", bool(code), flush=True)
        extra["host_ready_s"] = round(time.time() - t0)
        guest.start()
        more_at = time.time() + 75  # (players 3 and 4 a little after player 2, each joining by the same code)
        more_started = 0
        end = t0 + a.minutes * 60 + extra["host_ready_s"]
        last = 0
        restarted = False
        dark = 0.0
        dark_done = False
        while time.time() < end:
            if more_started < len(more) and time.time() > more_at:
                more[more_started].start()
                more_started += 1
                more_at = time.time() + 60
            if a.blackout_at and fwd and not dark_done:
                due = None
                if a.blackout_at.startswith("battle"):
                    m = re.search(r"the shared battle begins", host.text())
                    if m and "battle_seen" not in extra:
                        extra["battle_seen"] = round(time.time() - t0)
                    if "battle_seen" in extra:
                        due = extra["battle_seen"] + float(a.blackout_at.split("+")[1] if "+" in a.blackout_at else 0)
                else:
                    due = float(a.blackout_at)
                if due is not None and not dark and time.time() - t0 >= due:
                    blackout(True)
                    dark = time.time()
                    extra["blackout_s"] = round(dark - t0)
                    print("network: dark for %.0f s" % a.blackout_secs, flush=True)
                if dark and time.time() - dark >= a.blackout_secs:
                    blackout(False)
                    dark_done = True
                    print("network: back", flush=True)
            if a.relay_restart_at > 0 and not restarted and relay_p and time.time() - t0 > a.relay_restart_at:
                restarted = True
                print("relay: stopped (a restart, as a deploy does)", flush=True)
                relay_stop(relay_p)
                time.sleep(5)
                relay_p = relay_start(a.relay_port, relay_log, relay_state)
                extra["relay_restarted_s"] = round(time.time() - t0)
                print("relay: started again", flush=True)
            if host.p.poll() is not None or guest.p.poll() is not None or any(
                    g.p is not None and g.p.poll() is not None for g in more):
                extra["ended_early"] = "host exit %s, guest exit %s%s" % (host.p.poll(), guest.p.poll(), "".join(
                    ", %s exit %s" % (g.role, g.p.poll()) for g in more if g.p is not None))
                break
            if time.time() - last > 60:
                last = time.time()
                r = summarize(host, guest, a, {"seconds": time.time() - t0})
                print("[%4.0f s] host battles %d/%d, guest %d/%d, misses %d, where %d/%d" % (
                    time.time() - t0, r["host_battle_started"], r["host_battle_ended"], r["guest_battle_started"],
                    r["guest_battle_ended"], r["host_miss"], r["host_where"], r["guest_where"]), flush=True)
            time.sleep(5)
    finally:
        extra["seconds"] = time.time() - t0
        host.stop()
        guest.stop()
        for g in more:
            g.stop()
        if fwd:
            fwd.kill()
            shape_off()
        if a.relay == "local":
            try:
                import urllib.request
                time.sleep(2)
                with open(os.path.join(out, "relay_health.txt"), "wb") as f:
                    f.write(urllib.request.urlopen("http://127.0.0.1:%d/health" % a.relay_port, timeout=10).read())
            except Exception as e:
                extra["relay_health_error"] = str(e)
        relay_stop(relay_p)
    r = summarize(host, guest, a, extra)
    for g in [guest] + more:
        t = g.text()
        m = re.search(r"this game is player (\d)", t)
        r[g.role + "_seat"] = int(m.group(1)) if m else 0
        if g is not guest:
            r[g.role + "_battle_ended"] = len(re.findall(r"the shared battle ends", t))
            r[g.role + "_resync"] = len(re.findall(r"auto resync", t))
            r[g.role + "_crash"] = len(re.findall(r"(OSPanic|Assertion failed|\[crash\]|crashed|SIGSEGV|EXCEPTION_)", t))
            r[g.role + "_drift"] = len(re.findall(r"\bDRIFT\b", t))
            r[g.role + "_role_lines"] = len(re.findall(r"(companion|crowd|watches from the field|player %s)" % (
                m.group(1) if m else "?"), t))
        # (a guest joined from the title back on it mid-session: out of the game, 0.6's drop break)
        r[g.role + "_title_back"] = len(re.findall(r"temporary file over: back to the title", t))
        r[g.role + "_fieldact_done"] = len(re.findall(r"fieldact: .*(done|happened|ok\b)", t))
        r[g.role + "_fieldact_refused"] = len(re.findall(r"fieldact: .*refused", t))
    r["host_fieldact_refused"] = len(re.findall(r"fieldact: .*refused", host.text()))
    with open(os.path.join(out, "result.json"), "w") as f:
        json.dump(r, f, indent=1)
    print(json.dumps(r, indent=1))


if __name__ == "__main__":
    main()
