"""The Terran tutorial's Skip Tutorial driven by input (GitHub issues #11 and #12): what the original does with a ready
room's result 19.

From a normal start (no warp): Single Player, Original, a new ID, Ok, the Terran episode (the tutorial, mission 1);
in its ready room T is pressed every `press_ms` virtual milliseconds until the campaign mission key 0x526524 changes
(the briefing's Enable Skip Tutorial 0x44fec0 shows the button first), then the run waits for the next ready room.
Hooks record the campaign's functions (AdvanceCampaignAfterGame 0x4bb790, RecordNextMissionReached 0x4bb970,
RecordCampaignProgress 0x4bbc20 with its row, CreateCampaignMissionGame 0x4bb6c0) and the music's (StopMusicFadeOut
0x46f040, PlayMusicTrack 0x46ef10) with the mission key and the glue state. The input log (with the establishing
texts' `credits` records) is written like a chain's (scenario.install_logs): <out>/menus/input.jsonl; the screens
visited (game mode, glue state, mission key, the topmost dialog's BIN), the calls and the outcome to <out>/skip.json.
"""
from __future__ import annotations

import logging
import time
from pathlib import Path

from . import game, process
from .inputs import VK_RETURN, Input
from .session import Session, write_json

log = logging.getLogger(__name__)
DIALOG_LIST = 0x6CE6D8
PROFILE_NAME = "Koprulu"
TERRAN_ROOM = 7
TERRAN_ROOM_BIN = "rez\\glurdyt.bin"
GLUE_MODE = 4
HOOKS = {0x4BB790: "AdvanceCampaignAfterGame", 0x4BB970: "RecordNextMissionReached",
         0x4BBC20: "RecordCampaignProgress", 0x4BB6C0: "CreateCampaignMissionGame", 0x46F040: "StopMusicFadeOut",
         0x46EF10: "PlayMusicTrack"}
ROW_SIZE = 8
# (expected glue state, its topmost dialog's BIN, the hotkey or None for the new ID's text)
STEPS = (
    (0, "rez\\glumain.bin", "S"),
    (0, "rez\\glugamemode.bin", "O"),
    (5, "rez\\glupedit.bin", None),
    (5, "rez\\glulogin.bin", "O"),
    (6, "rez\\glucmpgn.bin", "T"),
)


def run_skip_tutorial(out: Path, cd: str = "expansion", settle_ms: int = 3000, press_ms: int = 2000,
                      max_wall: float = 2400) -> dict:
    out.mkdir(parents=True, exist_ok=True)
    s = Session(process.Config(command_line='"C:\\StarCraft\\StarCraft.exe"', cd=cd))
    m = s.m
    inp = Input(s)
    from unicorn import x86_const as X

    from . import scenario
    logs = scenario.install_logs(s, out / "menus")
    s.start()
    t0 = time.time()
    visited: list[list] = []
    calls: list[dict] = []

    def on_call(name: str):
        def hook():
            ecx = m.reg(X.UC_X86_REG_ECX)
            rec = {"ms": m.clock_us // 1000, "fn": name, "ecx": ecx, "mission": m.r16(game.MISSION_INDEX),
                   "glue": m.r32(game.GLUE_STATE)}
            if name == "RecordCampaignProgress" and ecx:
                rec["row"] = [m.r16(ecx + k) for k in range(0, ROW_SIZE, 2)]
            calls.append(rec)
        return hook

    for addr, name in HOOKS.items():
        s.hook(addr, on_call(name))

    def top_bin():
        ref = logs["uilog"]["dialog_ref"](m.r32(DIALOG_LIST))
        return ref[0].lower() if isinstance(ref, list) else None

    def note():
        cur = [m.r16(game.GAME_MODE), m.r32(game.GLUE_STATE), m.r16(game.MISSION_INDEX), top_bin()]
        if not visited or visited[-1][1:] != cur:
            visited.append([m.clock_us // 1000, *cur])

    def settle(state: int, bin_name: str) -> bool:
        """Waits until the screen (glue state, its topmost dialog of bin_name) stood settle_ms virtual milliseconds."""
        since, last = m.clock_us, []
        while time.time() - t0 < max_wall:
            inp.wait(100)
            note()
            if visited[-1][1:] != last:
                last, since = visited[-1][1:], m.clock_us
                continue
            if m.clock_us - since >= settle_ms * 1000 and last[0] == GLUE_MODE and last[1] == state \
                    and last[3] == bin_name:
                return True
        return False

    result: dict = {"skipped": False, "next_room": False}
    for state, bin_name, key in STEPS:
        if not settle(state, bin_name):
            log.warning("skip-tutorial: no %s in state %d (at %s)", bin_name, state, visited[-1:])
            break
        if key is None:  # the login screen of a fresh profile opens the new ID popup: type the name
            inp.text(PROFILE_NAME)
            inp.key(VK_RETURN)
        else:
            inp.key(ord(key))
    else:
        if settle(TERRAN_ROOM, TERRAN_ROOM_BIN):
            room = result["room_mission"] = m.r16(game.MISSION_INDEX)
            presses = 0
            while time.time() - t0 < max_wall and m.r16(game.MISSION_INDEX) == room:
                inp.key(ord("T"))
                presses += 1
                inp.wait(press_ms)
                note()
            result.update(presses=presses, skipped=m.r16(game.MISSION_INDEX) != room,
                          next_mission=m.r16(game.MISSION_INDEX))
            result["next_room"] = settle(TERRAN_ROOM, TERRAN_ROOM_BIN)
    result.update(visited=visited, calls=calls, virtual_ms=m.clock_us // 1000, wall_seconds=time.time() - t0)
    write_json(out / "skip.json", result)
    return result
