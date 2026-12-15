#!/usr/bin/env python3
"""Play as, seen: every field and battle action of Mario's played as each pick, recorded as review clips and stills
(tests/port/testpass/playas_look_*.json; docs/REVIEW_GIFS.md), and the text swap seen in every language.

Each pick (Mario too, the reference every other is judged against) gets the same scenarios, so a reviewer can put
any two side by side frame by frame:

  field_moves     hei_00: standing, a walk, a run and its stop, a jump, the Spin Jump, the hammer
  field_spin      hei_00: the Ultra Hammer's charge and spin, then the Spring Jump's charge and launch
  field_forms     hei_00: Yoshi's ride (on, a run, off), Paper Mode, Tube Mode rolled about
  field_plane     tik_04: onto the plane panel, Plane Mode's take-off and glide
  field_boat      tik_02: onto the boat panel, Boat Mode sailed out, back and turned
  field_life      gor_01: standing still a long while (the idle and sleep poses), a talk, then made-up play
  field_fight     hei_00: into an enemy, the battle the auto battler plays, back in the field
  battle_basic    a battle's ring, Jump and Hammer (Peach's parasol, Bowser's fire), the enemies' turn on him
  battle_items    a Mushroom on himself, a Fire Flower thrown, Sweet Treat and Earth Tremor
  battle_badges   Multibounce, Power Bounce, Tornado Jump, Power Smash, Quake Hammer, Hammer Throw
  battle_tactics  Appeal, Defend, Change Partner, then the win (his victory pose) and the field again
  battle_peril    at 1 HP (Danger), an enemy's hit, then Run Away (hold to mash)
  battle_superguard  the enemies' stomps Superguarded (B pressed in time by the script), the counter
  battle_game_over   at 1 HP against tripled attacks, the hit that fells him, his fall, the Game Over screen
  text_<lang>     the Start menu's every tab, a battle's ring and help, Rogueport's people talked to, in that
                  language (en us, ja jp, de fr es it on the European disc): the name swap on screen

Every one runs with $TTYD_LUIGI_TRACE (each pose the stand-in plays, "[play-as] field: Mario <Mario's> <pick> <its>")
and fails on the runtime safety net's line ("[play-as] <model> has no <anim>": a pose a pick lacks, drawn as a
stand-in nobody chose; tools/port/anim_parity.py is the static check).

  gen_playas_look.py           write the scenarios (and drop ones no longer made)
  gen_playas_look.py --check   exit 1 if the files differ from what this writes (CI, lint)
"""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
OUT = os.path.join(REPO, "tests", "port", "testpass")
PREFIX = "playas_look_"

# pick: (setting value, name)
PICKS = {
    "mario": (0, "Mario"),
    "luigi": (1, "Luigi"),
    "peach": (2, "Peach"),
    "bowser": (3, "Bowser"),
}
HAMMER = {"peach": "her parasol", "bowser": "his fire breath"}

NO_SAFETY_NET = [
    "^\\[play-as\\] \\S+ has no \\S+ \\(for Mario's",
    "^play as: couldn't make ",
    "^play as: \\S+ fails its check",
    "OSPanic",
]
CLIP_DONE = ["^\\[burst\\] \\S*clip_end: until frame", "^\\[input\\] end$"]


def circle(button, turns, start=0):
    """the stick turned round full circles, a frame a step, button held"""
    pts = [(100, 0), (92, 38), (71, 71), (38, 92), (0, 100), (-38, 92), (-71, 71), (-92, 38), (-100, 0),
           (-92, -38), (-71, -71), (-38, -92), (0, -100), (38, -92), (71, -71), (92, -38)]
    out = []
    for i in range(turns * len(pts)):
        x, y = pts[(i + start) % len(pts)]
        out.append(f"stick {x} {y} 1 {button}")
    return out


def where(name, motion=None):
    """a where line and its log check (the motion Mario's own: the pick plays it over him)"""
    rx = f"^\\[input\\] frame \\d+: where {name}\\s*\\n\\[input\\] where: map '\\w+', Mario at "
    if motion is not None:
        rx += f"-?\\d+ -?\\d+ -?\\d+, .*motion {motion},"
    return [f"where {name}"], rx


FIELD_START = ["press_until_control b 900", "give 0x7", "give 0x8", "give 0xA", "give 0xB", "give 0x2", "give 0x3",
               "goto -100 27 50", "wait 60"]


def field_moves():
    inp, must = list(FIELD_START), []
    inp += ["shot clip_start", "wait 30", "shot stand"]
    inp += ["stick 50 0 45"]
    w, r = where("walk", "1"); inp += w + ["shot walk"]; must.append(r)
    inp += ["stick -127 0 50"]
    w, r = where("run", "2"); inp += w + ["shot run"]; must.append(r)
    inp += ["wait 4", "shot stop", "wait 40", "goto -100 27 50", "wait 30", "press a", "wait 6"]
    w, r = where("jump"); inp += w + ["shot jump_up", "wait 14", "shot jump_top", "wait 30", "shot jump_land"]
    must.append(r)
    inp += ["wait 30", "hold a 13", "wait 1", "press a", "wait 4"]
    w, r = where("spin_jump", "16"); inp += w + ["shot spin_jump", "wait 10", "shot spin_jump_b"]; must.append(r)
    inp += ["wait 70", "goto -100 27 50", "wait 30", "press b", "wait 4"]
    w, r = where("hammer", "18"); inp += w + ["shot hammer_a", "wait 8", "shot hammer_b", "wait 8", "shot hammer_c"]
    must.append(r)
    inp += ["wait 60", "stick 0 -127 20", "wait 30", "shot facing_camera", "stick 0 127 20", "wait 30",
            "shot facing_away", "wait 20", "shot clip_end", "wait 10", "end"]
    return dict(map="hei_00", party="1", frames=3000, input=inp, must=must,
                shots=["stand", "walk", "run", "jump_top", "spin_jump", "hammer_b", "facing_camera", "facing_away"],
                shows="control given -> standing, a walk, a run and its stop, a jump, the Spin Jump, the hammer, "
                      "turned to the camera and away",
                desc="the field's plain moves: standing, a walk, a run and its stop, a jump (up, top, landing), the "
                     "Spin Jump, the hammer{hammer}, turned to the camera and away")


def field_spin():
    inp, must = list(FIELD_START), []
    inp += ["shot clip_start", "hold b 12"] + circle("b", 3)
    w, r = where("hammer_spin_charge", "19"); inp += w + ["shot hammer_spin_charge"]; must.append(r)
    inp += ["wait 10", "shot hammer_spin_a", "wait 10", "shot hammer_spin_b", "wait 100"]
    w, r = where("after_hammer_spin"); inp += w; must.append(r)
    inp += ["goto -100 27 50", "wait 30", "hold a 40"] + circle("a", 6) + ["hold a 6"]
    w, r = where("spring_jump", "20"); inp += w + ["shot spring_charge"]; must.append(r)
    inp += ["wait 12"]
    w, r = where("spring_jump_up", "20"); inp += w + ["shot spring_up", "wait 30", "shot spring_high"]
    must.append(r)
    inp += ["wait 140", "shot spring_land", "wait 20", "shot clip_end", "wait 10", "end"]
    return dict(map="hei_00", party="1", frames=3000, input=inp, must=must,
                shots=["hammer_spin_charge", "hammer_spin_a", "spring_charge", "spring_up", "spring_high",
                       "spring_land"],
                shows="the Ultra Hammer's charge (B held, the stick spun) and spin -> the Spring Jump's charge and "
                      "launch, high up, the landing",
                desc="the Ultra Hammer's charge and spin{hammer}, then the Spring Jump's charge, launch and landing")


def field_forms(ride=True):
    """ride: Yoshi's ride first"""
    inp, must, shots = list(FIELD_START), [], []
    inp += ["shot clip_start"]
    if ride:
        inp += ["press x", "wait 40"]
        w, r = where("yoshi", "26"); inp += w + ["shot yoshi_on"]; must.append(r)
        inp += ["stick 0 100 30", "shot yoshi_run", "stick 100 0 20", "press a", "wait 10", "shot yoshi_jump",
                "wait 30", "press x", "wait 60"]
        w, r = where("yoshi_off", "0"); inp += w + ["shot yoshi_off"]; must.append(r)
        shots = ["yoshi_on", "yoshi_run", "yoshi_off"]
    inp += ["goto -100 27 50", "wait 30", "hold r 20"]
    w, r = where("paper", "21"); inp += w + ["shot paper", "stick 60 0 30", "shot paper_walk"]; must.append(r)
    inp += ["wait 90", "hold r 6"] + circle("r", 4)
    w, r = where("tube", "22"); inp += w + ["shot tube", "stick 100 0 40", "shot tube_roll", "stick -100 0 40"]
    must.append(r)
    inp += ["wait 60", "shot clip_end", "wait 10", "end"]
    return dict(map="hei_00", party="4" if ride else "1", frames=3000, input=inp, must=must,
                shots=shots + ["paper", "paper_walk", "tube", "tube_roll"],
                shows="Yoshi out -> on his back, a run, a flutter, off; Paper Mode and a walk; Tube Mode rolled "
                      "both ways",
                desc="Yoshi's ride (on, a run, a jump, off), Paper Mode and a walk in it, Tube Mode rolled both ways")


def field_plane():
    inp = ["wait 60", "give 0x4", "goto a_hikou", "wait 30", "shot clip_start", "shot on_panel", "press y",
           "wait 30", "shot plane_fold", "wait 30"]
    w, r = where("plane", "24")
    inp += w + ["shot plane_take_off", "wait 30", "shot plane_glide", "stick 0 -60 30", "shot plane_dip", "wait 60",
                "shot plane_down", "wait 30", "shot clip_end", "wait 10", "end"]
    return dict(map="tik_04", party="1", frames=1500, input=inp, must=[r],
                shots=["on_panel", "plane_fold", "plane_take_off", "plane_glide", "plane_down"],
                shows="on the Rogueport Sewers' plane panel -> folded into a plane, the take-off, the glide, "
                      "the landing",
                desc="Plane Mode from the Rogueport Sewers' panel (tik_04): folded, the take-off, the glide, down")


def field_boat():
    # (the panels are entered with the map: evt_map_entry_airport_harbor sets them up only with the Boat Curse in
    # the pouch, so it is given first and the room entered after; tik_02's panel is the hit ue_1)
    inp = ["wait 60", "give 0x5", "practice warp tik_02 w_bero_1", "wait_map tik_02 900", "wait 90",
           "goto ue_1", "wait 30", "shot clip_start", "shot on_panel", "press y", "wait 30", "shot boat_fold",
           "wait 30"]
    w, r = where("boat", "25")
    inp += w + ["shot boat_on", "stick 100 0 60", "shot boat_sail", "stick -100 0 60", "shot boat_back",
                "stick 0 100 40", "shot boat_turn", "wait 30", "shot clip_end", "wait 10", "end"]
    return dict(map="gor_01", party="1", frames=2400, input=inp, must=[r],
                shots=["on_panel", "boat_fold", "boat_on", "boat_sail", "boat_back"],
                shows="on the Rogueport Sewers' boat panel -> folded into a boat, sailed out, back and turned",
                desc="Boat Mode from the Rogueport Sewers' panel (tik_02): folded into a boat, sailed out and back, "
                     "turned")


def field_life():
    inp = ["press_until_control b 900", "wait 30", "shot stand_0"]
    for i in range(1, 7):
        inp += ["wait 300", f"shot idle_{i * 5}s"]
    inp += ["walk_to npc 0 400", "wait 10", "shot clip_start", "press a", "wait 40"]
    w, r = where("talk")
    inp += w + ["shot talk_a", "wait 60", "shot talk_b", "press b", "wait 20", "press b", "wait 20", "press b",
                "wait 40", "random 900 11", "shot random_a", "shot clip_end", "random 600 12", "shot random_b",
                "wait 10", "end"]
    return dict(map="gor_01", party="1", frames=6000, input=inp, must=[r],
                shots=["stand_0", "idle_15s", "idle_30s", "talk_a", "random_a"],
                shows="a talk with one of Rogueport's people -> made-up play (walks, jumps, the hammer, the "
                      "partner, the menus)",
                desc="standing still half a minute (the idle and dozing poses, stills every 5 s), a talk with one "
                     "of Rogueport's people, then made-up play: walks, jumps, the hammer, the partner, the menus",
                env={"TTYD_AUTO_TEXT": "1"}, clip_frames=1800)


def field_fight():
    inp = ["press_until_control b 900", "wait 30", "shot clip_start", "fight 4000", "wait 60", "shot back",
           "shot clip_end", "wait 10", "end"]
    # (hei_01: hei_00, the meadow's first room, has no enemy at all, only Hooktail's flyover NPC)
    return dict(map="hei_01", party="1", frames=7000, input=inp, must=["^\\[input\\] frame \\d+: fight enemy: beaten"],
                shots=["back"], step=4,
                shows="walked into an enemy -> the battle's entry, the auto battler's turns, the win -> the field",
                desc="walked into a Petal Meadows enemy: the battle's entry, a whole battle the auto battler plays, "
                     "the win and the field again",
                env={"TTYD_AUTO_BATTLE": "1", "TTYD_AUTO_TEXT": "1"})


BATTLE_START = ["wait 60", "maxhp 99", "maxfp 50", "fp 50", "give 0x94", "give 0x84", "stars 0x3", "maxsp 600", "sp 600",
                "battle 4", "wait_seq 4"]


# (the ring and lists below are moved by the stick held 3 frames: r49_labsb2's stills stayed on Jump
# with the old presses; the battle's menus take the D-pad too since 0.6.0, input_parity_battle_menus checks it)
# the entry the ring comes back on (it keeps its place between turns), each turn's start
RING_AT = {"jump": "jump", "hammer": "jump", "item1": "jump", "item2": "item", "sweet_treat": "item",
           "earth_tremor": "special",
           "appeal": "jump", "defend": "tactics", "change_partner": "tactics", "multibounce": "jump",
           "power_bounce": "jump", "tornado_jump": "jump", "power_smash": "jump", "quake_hammer": "hammer",
           "hammer_throw": "hammer"}


def mario_turn(tag, keys, shots_after=(40, 60, 60)):
    """Mario's turn: the enemies' HP up, the ring moved and A through the list and the target, captures as it plays"""
    # (the ring itself waited for: wait_command comes as the turn begins, and an A 30 frames on could still land
    # while the ring turned back to its place: the second turn's A lost, its list's A became the item's and the
    # target's A was never pressed, every battle_items and battle_tactics row, fin060b; likewise a first stick
    # move: the tactics row's finish, 4 right from Tactics, stopped on Items. So the ring at rest on its entry first)
    out = ["wait_command mario 3600", "foe_hp 99", "fp 50", "until battle menu mario 900"]
    if tag in RING_AT:
        out += [f"until battle cursor={RING_AT[tag]} 900"]
    out += ["wait 30", f"shot {tag}_ring"]
    out += keys
    t = 0
    for i, w in enumerate(shots_after):
        out += [f"wait {w}", f"shot {tag}_{chr(97 + i)}"]
        t += w
    return out


def partner_turn():
    return ["wait_command partner 3600", "until battle menu partner 900", "wait 30", "press a", "wait 30", "press a",
            "wait 30", "press a", "wait 60"]


def battle_basic():
    inp = list(BATTLE_START) + ["wait_command mario 3600", "shot clip_start"]
    inp += mario_turn("jump", ["press a", "wait 30", "shot jump_list", "press a", "wait 30", "shot jump_target",
                               "press a"], (20, 30, 40))
    inp += partner_turn() + ["shot enemy_turn_a", "wait 60", "shot enemy_turn_b"]
    inp += mario_turn("hammer", ["stick 127 0 3", "wait 20", "shot hammer_ring_on", "press a", "wait 30",
                                 "shot hammer_list", "press a", "wait 30", "shot hammer_target", "press a"],
                      (20, 30, 40))
    inp += partner_turn() + ["wait_command mario 3600", "shot clip_end", "wait 10", "end"]
    return dict(map="hei_00", party="1,2", frames=9000, input=inp, step=4,
                must=["^\\[input\\] frame \\d+: wait_command mario"],
                shots=["jump_ring", "jump_target", "jump_b", "hammer_ring_on", "hammer_b", "enemy_turn_a"],
                shows="the command ring -> Jump on a foe, the enemies' turn on him -> the Hammer{hammer}",
                desc="a battle (Petal Meadows, battle 4): the command ring, Jump (list, target, the stomp), the "
                     "enemies' turn on him (hurt), the Hammer{hammer}")


def battle_items():
    inp = list(BATTLE_START) + ["wait_command mario 3600", "shot clip_start"]
    # Items: two to the right of Jump with no Star Power... with Star Powers the ring is Jump, Hammer, Items,
    # Special, Tactics (Tactics left of Jump): Items two right
    # (the ring and the lists keep no place between turns but the ring's: it stays on Items, then on Special)
    inp += mario_turn("item1", ["stick 127 0 3", "wait 12", "stick 127 0 3", "wait 20", "shot items_ring", "press a",
                                "wait 30", "shot items_list", "press a", "wait 30", "press a"], (30, 40, 40))
    inp += partner_turn()
    inp += mario_turn("item2", ["press a", "wait 30", "stick 0 -127 3", "wait 12", "shot items_list2", "press a",
                                "wait 30", "press a"], (30, 40, 40))
    inp += partner_turn()
    inp += ["wait_command mario 3600", "sp 600"]
    # (Special one right of Items, where the last turn left the ring: three right went round to Jump, r15)
    inp += mario_turn("sweet_treat", ["stick 127 0 3", "wait 20",
                                      "shot special_ring", "press a", "wait 30", "shot special_list", "press a",
                                      "wait 30", "press a"], (120, 200, 120))
    inp += partner_turn()
    inp += ["wait_command mario 3600", "sp 600"]
    inp += mario_turn("earth_tremor", ["press a", "wait 30", "stick 0 -127 3", "wait 12", "shot earth_tremor_list",
                                       "press a", "wait 30", "press a"], (120, 200, 120))
    inp += ["wait_command partner 3600", "shot clip_end", "wait 10", "end"]
    # (the four turns, played through, ~6400 frames from clip_start (r16): room for 9000 at a step of 10)
    return dict(map="hei_00", party="1,2", frames=16000, input=inp, step=10, clip_frames=9000,
                must=["^\\[input\\] frame \\d+: wait_command partner"],
                shots=["items_list", "item1_b", "item2_b", "special_list", "sweet_treat_b",
                       "earth_tremor_b"],
                shows="the item list -> a Mushroom and a Fire Flower used -> Sweet Treat, Earth Tremor",
                desc="items and Star Powers in battle: the list's first two (a Mushroom on himself and a Fire Flower "
                     "thrown, given in that order), Sweet Treat and Earth Tremor (Mario's own poses: holding up, "
                     "throwing, the dances)",
                timeout=600)


MORE_A = ("power_bounce", "tornado_jump", "power_smash", "quake_hammer", "hammer_throw")


def battle_badges():
    inp = ["wait 60", "practice wear 0xF1", "practice wear 0xF2", "practice wear 0xF3", "practice wear 0xF7",
           "practice wear 0xF8", "practice wear 0xF9"] + BATTLE_START[1:]
    inp += ["wait_command mario 3600"]
    for n, (name, ring, downs) in enumerate([("multibounce", [], 1), ("power_bounce", [], 2),
                                             ("tornado_jump", [], 3), ("power_smash", ["stick 127 0 3", "wait 20"], 1),
                                             ("quake_hammer", [], 2), ("hammer_throw", [], 3)]):
        if n == 4:
            inp += ["shot clip_start"]  # (the clip: the last two hammer moves; the others have their stills)
        keys = ring + ["press a", "wait 30"]
        for _ in range(downs):
            keys += ["stick 0 -127 3", "wait 12"]
        keys += [f"shot {name}_list", "press a", "wait 30", "press a"]
        if name in MORE_A:
            # (a move further down the list takes one more A: with two after the list's, Power Bounce's hand stayed
            # on the Goomba and Quake Hammer never came, the partner's turn never came, every pick, r62_fix89; gw7_pb3
            # played them with the extra one; Multibounce, the first, plays with two and its jump takes no stray A)
            keys += ["wait 30", "press a"]
        inp += mario_turn(name, keys, (30, 50, 60))
        if n < 5:
            inp += partner_turn()
    # (the next command menu, either side's: six rounds of the foes' turns can knock the partner out, and a partner
    # down has no turn: gw8_b3, every pick's Goombella at 0 HP after Hammer Throw)
    inp += ["until battle menu 3600", "shot clip_end", "wait 10", "end"]
    # (the last two rounds, ~2300 frames from clip_start, room for 3000 (three made an 8.4 MB GIF): all six (~6800) needed a step of 12 to stay
    # under the GIF's size, and the lint allows 6 at most; gw9_a, all six at the default 3600 ended before clip_end)
    return dict(map="hei_00", party="1,2", frames=20000, input=inp, step=6, clip_frames=3000,
                must=["^\\[input\\] frame \\d+: until battle menu"],
                shots=["multibounce_b", "power_bounce_b", "tornado_jump_b", "power_smash_b", "quake_hammer_b",
                       "hammer_throw_b"],
                shows="the badge moves: Multibounce, Power Bounce, Tornado Jump -> Power Smash, Quake Hammer, "
                      "Hammer Throw",
                desc="the badges' moves in battle: Multibounce, Power Bounce, Tornado Jump, Power Smash, Quake "
                     "Hammer, Hammer Throw{hammer}",
                timeout=720)


def battle_tactics():
    inp = list(BATTLE_START) + ["wait_command mario 3600", "shot clip_start"]
    # Tactics (left of Jump): Change Partner, Appeal, Defend, Run Away (Change Partner first with two partners)
    inp += mario_turn("appeal", ["stick -127 0 3", "wait 20", "shot tactics_ring", "press a", "wait 30",
                                 "shot tactics_list", "stick 0 -127 3", "wait 12", "press a"], (30, 60, 60))
    inp += partner_turn()
    inp += mario_turn("defend", ["press a", "wait 30", "stick 0 -127 3", "wait 12", "stick 0 -127 3",
                                 "wait 12", "shot defend_row", "press a"], (20, 60, 60))
    inp += partner_turn()
    inp += mario_turn("change_partner", ["press a", "wait 30", "press a", "wait 30",
                                         "shot partner_list", "stick 0 -127 3", "wait 12", "press a"], (60, 60, 60))
    inp += partner_turn()
    # the win: every foe at 1 HP, Earth Tremor (Special, two right of Tactics) shakes them all down
    inp += ["wait_command mario 3600", "foe_hp 1", "sp 600", "until battle cursor=tactics 900", "wait 30",
            "stick 127 0 3", "wait 12", "stick 127 0 3",
            "wait 12", "stick 127 0 3", "wait 12", "stick 127 0 3", "wait 20", "shot finish_ring", "press a", "wait 30",
            "stick 0 -127 3", "wait 12", "press a", "wait 30", "press a", "wait 300", "shot tremor_a", "wait 60",
            "shot tremor_b"]
    # (the Paragoomba in the air is out of the quake's reach: Earth Tremor fells the three on the ground and takes
    # the partner's turn too, so the next command is Mario's again; a Jump (two right of Special) on the one left
    # wins. "It leaves the foes at 1 HP" (r16-r19, playfin1126) was that Paragoomba alone)
    inp += ["wait_command mario 3600", "foe_hp 1", "until battle menu mario 900", "until battle cursor=special 900",
            "wait 30", "stick 127 0 3", "wait 12", "stick 127 0 3", "wait 20", "until battle cursor=jump 900",
            "shot last_jump_ring", "press a", "wait 30", "press a", "wait 30", "press a", "wait 200", "shot win_a",
            "wait 60", "shot win_b", "wait_seq 2 3000", "wait 30", "shot field_again", "shot clip_end", "wait 10",
            "end"]
    # (clip_start to clip_end, the four turns and the win, ~5900 frames (playfin2_1126): 7200 at a step of 10)
    return dict(map="hei_00", party="1,2", frames=16000, input=inp, step=10, clip_frames=7200,
                must=["^\\[input\\] frame \\d+: wait_seq 2"],
                shots=["tactics_list", "appeal_b", "defend_b", "partner_list", "change_partner_b", "tremor_b",
                       "field_again"],
                shows="Tactics -> Appeal, Defend, Change Partner -> Earth Tremor on foes at 1 HP, a Jump on the "
                      "Paragoomba left, the win and the victory pose -> the field",
                desc="Tactics in battle: Appeal, Defend, Change Partner; then Earth Tremor on every foe at 1 HP (the "
                     "three on the ground), a Jump on the Paragoomba in the air, the win, the victory pose and the "
                     "field again",
                timeout=600)


def battle_peril():
    inp = ["wait 60", "stars 0", "maxhp 10", "hp 1", "battle 4", "wait_seq 4", "wait_command mario 3600", "shot clip_start",
           "shot peril_ring", "press a", "wait 30", "press a", "wait 30", "press a", "wait 90", "shot peril_jump"]
    inp += partner_turn() + ["shot enemy_turn"]
    inp += ["hp 1", "wait_command mario 3600", "hp 1", "foe_hp 99", "wait 30", "shot peril_again", "stick -127 0 3",
            "wait 20", "press a", "wait 30", "stick 0 -127 3", "wait 12", "stick 0 -127 3", "wait 12", "stick 0 -127 3", "wait 12",
            "stick 0 -127 3", "wait 12", "stick 0 -127 3", "wait 12", "shot run_away_row", "press a", "wait 20",
            "hold a 240", "shot run_away", "wait_seq 2 3000", "wait 60", "shot field_after", "shot clip_end",
            "wait 10", "end"]
    return dict(map="hei_00", party="1,2", frames=9000, input=inp, step=4,
                must=["^\\[input\\] frame \\d+: wait_seq 2"],
                shots=["peril_ring", "peril_jump", "run_away_row", "run_away", "field_after"],
                shows="in Danger at 1 HP -> a Jump, the enemies' turn -> Run Away (A mashed) -> the field",
                desc="at 1 HP (Danger: the peril stance), a Jump, the enemies' turn, then Run Away (A held: hold to "
                     "mash) and back in the field",
                settings={"hold_to_mash": 1}, env={"TTYD_GOD": "1"}, timeout=480)


def battle_superguard():
    # controller 1 presses B 6 frames after each guard cue (the Guard window's middle; $TTYD_P1_PRESS b@ac~6), with the guard
    # assist's wider windows (a Superguard's 3 frames + 2): the enemies' stomps Superguarded, the counter played
    inp = list(BATTLE_START) + ["wait_command mario 3600", "foe_hp 99", "shot clip_start"]
    inp += mario_turn("jump", ["press a", "wait 30", "press a", "wait 30", "press a"], (30, 40, 40))
    inp += partner_turn() + ["shot enemy_turn_a", "wait 30", "shot enemy_turn_b", "wait 30", "shot enemy_turn_c",
                             "wait_command mario 3600", "shot after", "shot clip_end", "wait 10", "end"]
    return dict(map="hei_00", party="1,2", frames=9000, input=inp, step=3,
                must=["^\\[ac\\] guard by unit kind \\d+: result 5,"],
                shots=["jump_b", "enemy_turn_a", "enemy_turn_b", "after"],
                shows="a Jump -> the enemies' turn: each stomp Superguarded (B in time), the counter",
                desc="the Superguard: the enemies' stomps (Petal Meadows, battle 4) met with B in time (the guard "
                     "pose, the counter), after a Jump",
                settings={"ac_guard_assist": 1},
                env={"TTYD_P1_PRESS": "b@ac~6", "TTYD_AC_LOG": "1"}, timeout=480)


def battle_game_over():
    # the auto battler plays (no guards: $TTYD_AUTO_BATTLE_ASSIST=0) at 1 HP against tripled attacks, the foes'
    # HP up, until a hit fells him: the fall in battle, then the Game Over screen (no retry)
    inp = ["wait 60", "maxhp 10", "hp 1", "battle 4", "wait_seq 4", "wait_command mario 3600", "foe_hp 99", "hp 1",
           "shot clip_start", "shot start", "wait_seq 5 12000", "wait 60", "shot game_over_a", "wait 120",
           "shot game_over_b", "wait 60", "shot clip_end", "wait 10", "end"]
    return dict(map="hei_00", party="1", frames=16000, input=inp, step=4,
                must=["^\\[input\\] frame \\d+: shot game_over_a"],
                shots=["start", "game_over_a", "game_over_b"],
                shows="a battle at 1 HP -> the hit that fells him, his fall -> the Game Over screen",
                desc="a Game Over: a battle at 1 HP against tripled attacks (no guards), the hit that fells him and "
                     "his fall, then the Game Over screen",
                settings={"difficulty": 3, "difficulty_enemy_attack": 300, "gameover_retry": 0},
                env={"TTYD_AUTO_BATTLE": "1", "TTYD_AUTO_BATTLE_ASSIST": "0", "TTYD_AUTO_TEXT": "1"},
                clip_frames=3600, timeout=600)


FIELD = {"field_moves": field_moves, "field_spin": field_spin, "field_forms": field_forms,
         "field_plane": field_plane, "field_boat": field_boat, "field_life": field_life, "field_fight": field_fight}
BATTLE = {"battle_basic": battle_basic, "battle_items": battle_items, "battle_badges": battle_badges,
          "battle_tactics": battle_tactics, "battle_peril": battle_peril, "battle_superguard": battle_superguard,
          "battle_game_over": battle_game_over}

LANGS = {"en": ("us", None), "ja": ("jp", None), "de": ("eu", "de"), "fr": ("eu", "fr"), "es": ("eu", "es"),
         "it": ("eu", "it")}


def text_scenario(lang):
    version, code = LANGS[lang]
    inp = ["press_until_control b 900", "wait 30", "press start", "wait 60", "shot clip_start", "shot tab_0"]
    for i in range(1, 9):
        inp += ["press right", "wait 25", f"shot tab_{i}"]
    inp += ["press b", "wait 40", "press b", "wait 40", "press b", "wait 60", "walk_to npc 0 400", "press a",
            "wait 60", "shot talk_a", "wait 90", "shot talk_b", "press a", "wait 60", "shot talk_c", "press b",
            "wait 30", "press b", "wait 30", "press b", "wait 30", "walk_to npc 1 400", "press a", "wait 60",
            "shot talk2_a", "wait 90", "shot talk2_b", "press b", "wait 30", "press b", "wait 30", "press b",
            "wait 30", "shot clip_end", "practice warp tik_01", "wait_map tik_01 900", "wait 90", "battle",
            "wait_seq 4", "wait_command mario 3600", "wait 30", "shot battle_ring",
            "press a", "wait 30", "shot battle_jump_list", "wait 10", "end"]
    env = {}
    if code:
        env["TTYD_LANGUAGE"] = code
    return dict(map="gor_01", party="1", frames=9000, input=inp, versions=[version], step=4, dither="none",
                must=["^\\[input\\] frame \\d+: wait_command mario"],
                shots=["tab_0", "tab_1", "tab_4", "talk_a", "talk2_a", "battle_ring"],
                shows="the Start menu's every tab -> two of Rogueport's people talked to -> a battle's ring and Jump "
                      "list, in " + lang,
                desc="the text swap on screen in " + lang + ": the Start menu's every tab (the pick's name, the tab "
                     "lettering, the stats page), two of Rogueport's people talked to, then a battle in the sewers "
                     "(tik_01): its command ring and Jump list", env=env)


def scenario(pick, kind, spec):
    value, name = PICKS[pick]
    hammer = f" (as {name}: {HAMMER[pick]})" if pick in HAMMER else ""
    env = {"TTYD_MAP": spec["map"], "TTYD_STORY": "405", "TTYD_PARTY": spec["party"],
           "TTYD_EXIT_FRAMES": spec["frames"], "TTYD_LUIGI_TRACE": "1"}
    env.update(spec.get("env", {}))
    settings = {"playable_luigi": value}
    settings.update(spec.get("settings", {}))
    feature = f"Play as {name}"
    desc = (f"{feature}, seen: " + spec["desc"].format(hammer=hammer) +
            f". The same input for every pick (tools/port/gen_playas_look.py: playas_look_*_{kind}), Mario's the "
            "reference; the stand-in's every pose in the log ($TTYD_LUIGI_TRACE) and no pose drawn by the safety "
            "net")
    clip = {"from": "@clip_start", "to": "@clip_end", "step": spec.get("step", 3), "width": 480,
            "feature": f"{feature}: {kind.replace('_', ' ')}", "shows": spec["shows"].format(hammer=hammer)}
    if spec.get("dither"):
        clip["dither"] = spec["dither"]
    if spec.get("clip_frames"):
        clip["frames"] = spec["clip_frames"]
    must_not = list(NO_SAFETY_NET)
    if pick != "mario":
        must_not.append("^\\[play-as\\] .*: Mario's own$")
    s = {
        "desc": desc,
        "groups": ["playas_look", "play_as", f"playas_look_{pick}", f"playas_look_{kind.split('_')[0]}"],
        "versions": spec.get("versions", ["us"]),
        "env": env,
        "settings": settings,
        "input": spec["input"],
        "clip": clip,
        "expect_shots": spec["shots"],
        "log_must": spec["must"] + CLIP_DONE,
        "log_must_not": must_not,
        "timeout": spec.get("timeout", 420),
        "new": True,
    }
    if pick != "mario":
        s["log_must"].append(f"^\\[play-as\\] (field|battle|menu): Mario \\S+ {value} ")
    return s


def all_scenarios():
    out = {}
    for pick in PICKS:
        for kind, fn in list(FIELD.items()) + list(BATTLE.items()):
            out[f"{PREFIX}{pick}_{kind}"] = scenario(pick, kind, fn())
        if pick != "mario":
            for lang in LANGS:
                out[f"{PREFIX}{pick}_text_{lang}"] = scenario(pick, f"text_{lang}", text_scenario(lang))
        if pick in ("luigi", "peach", "bowser"):
            # the phone and tablet build (the on-screen controls drawn over the play): the same moves and battle
            for kind in ("field_moves", "battle_basic"):
                s = scenario(pick, kind + "_touch", (FIELD.get(kind) or BATTLE.get(kind))())
                s["build"] = "touch"
                s["desc"] += " (the touch build: the on-screen controls over it)"
                out[f"{PREFIX}{pick}_{kind}_touch"] = s
            out[f"{PREFIX}{pick}_travel_hei_10"] = travel_hei_10(pick)
    return out


def travel_hei_10(pick):
    """travel_hub_hei_10 (GitHub #61: the fortress room no warp reached) played as the pick: no clip, a sweep"""
    value, name = PICKS[pick]
    return {
        "desc": f"Play as {name} with GitHub #61's sweep (travel_hub_hei_10): fast travel from the Shhwonk Fortress "
                "(hei_10) to every way into every Petal Meadows room and back home each time, as the pick: every "
                "trip lands with the pick in control, no room without a way in, no pose drawn by the safety net",
        "groups": ["playas_look", "play_as", f"playas_look_{pick}", "playas_look_travel", "travel"],
        "versions": ["us"],
        "env": {"TTYD_MAP": "hei_10", "TTYD_STORY": "30", "TTYD_AUTO_TEXT": "1", "TTYD_TRAVEL_SWEEP": "ways",
                "TTYD_TRAVEL_SWEEP_AREA": "hei", "TTYD_TRAVEL_SWEEP_HUB": "1", "TTYD_EXIT_FRAMES": 200000,
                "TTYD_AUTO_BATTLE": "1", "TTYD_LUIGI_TRACE": "1"},
        "settings": {"fast_travel": 1, "playable_luigi": value},
        "log_must": ["\\[travel\\] sweep from hei_10", "\\[travel\\] sweep hei_10 w_bero: ok",
                     "\\[travel\\] sweep hei_10 e_bero: ok", "\\[travel\\] sweep hei_10 dokan: ok",
                     "\\[travel\\] sweep back home:", "\\[travel\\] sweep done",
                     f"^\\[play-as\\] (field|battle|menu): Mario \\S+ {value} "],
        "log_must_not": ["STUCK", "STRANDED", "FAILED", "NO WAY IN"] + NO_SAFETY_NET +
                        ["^\\[play-as\\] .*: Mario's own$"],
        "timeout": 900,
        "new": True,
    }


def main():
    check = "--check" in sys.argv[1:]
    want = {n: json.dumps(s, indent=1, ensure_ascii=False) + "\n" for n, s in all_scenarios().items()}
    have = {f[:-5] for f in os.listdir(OUT) if f.startswith(PREFIX) and f.endswith(".json")}
    bad = 0
    for n, text in want.items():
        path = os.path.join(OUT, n + ".json")
        # (newline="" reads the file as it is; a checkout's CRLF counts as LF)
        old = open(path, encoding="utf-8", newline="").read().replace("\r\n", "\n") if os.path.exists(path) else None
        if old != text:
            bad += 1
            if not check:
                open(path, "w", encoding="utf-8", newline="\n").write(text)
    for n in have - set(want):
        bad += 1
        if not check:
            os.remove(os.path.join(OUT, n + ".json"))
    if check:
        if bad:
            print(f"gen_playas_look: {bad} scenario files differ from what it writes (run it)")
            return 1
        print(f"gen_playas_look: {len(want)} scenarios as written")
        return 0
    print(f"gen_playas_look: {len(want)} scenarios, {bad} written or removed")
    return 0


if __name__ == "__main__":
    sys.exit(main())
