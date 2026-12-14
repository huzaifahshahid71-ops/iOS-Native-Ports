"""
Name:        make_scenarios.py
Description: writes the control scripts of tests/controls: the attract mode, the EEPROM's reset, each page of the
             test mode, games of one and four players, a continue, a second player joining, and a four-player game
             in each of the eight stages, to its boss's end and, in the last, the ending
Version:     0.1.0
Created:     28-11-2026
Modified:    28-11-2026
Author:      Sebastian Toyos

Usage: python tools/make_scenarios.py

The players do what a script can do without looking. A game starts with a coin and the shoot button in a seat
(the board, MAME's ssridr4p, has four coin slots and no start buttons): Steve in the first, then Billy, Bob and
Cormano. From PLAY_FROM each player shoots every SHOOT_EVERY frames and moves in one of two ways, each player
OFFSET frames after the one before:
  - walk: cycles of 'approach' frames walking right, pressing up and jump together every 90 frames (they climb
    onto the crates and balconies the arrow points at) and holding down 60 frames every 480 (without it they stand
    under the first crate of stage 1), then 'sweep_len' frames holding up, left and right in turn every 'sweep'
    frames (a boss above them, on a balcony or a roof, is in reach only of shots up and to the side);
  - climb: holding up, left and right in turn every 'turn' frames, jumping every 'jump' (stage 6's canyon, whose
    trail goes up in turns and scrolls up: walking right, they stand at its first turn).

Places of the work RAM that make the rest of the game reachable (found by kref's RAM dumps of the attract mode's
demos, which play stages 1 and 2, of games losing their lives, and by the code that reads them):
  - the stage being played, at 104300 (0 to 7): the program clears it as the game starts (006212) and loads the
    stage some frames later, its boss's poster first: a poke at STAGE_POKE_AT starts the game in another stage,
    poster included (at frame 780 the poster is stage 1's and the stage the poked one). At a stage's end
    (005BB4) it goes to the next, and from the last to the ending;
  - each player's lives, at 104200 + 40 x the player's seat (3 at the start): a poke every LIVES_EVERY frames
    keeps them up, so a game goes on as long as the script says (every 300 frames, a player who falls three times
    between two pokes gets the continue countdown).
A stage ends when its boss falls: the boss's code sets 104308 and 104317 and moves the play (the game's mode
104005 = 4) from its step 0 (104007) on, and the clear's tally (mode 5) brings the next stage.

The test switch held from the power-on resets the EEPROM ("EEPROM INITIALIZE COMPLETE"); pressed during the attract
mode it opens the test mode's menu (I/O CHECK to GAME MODE), which the first player's joystick (a move every
MENU_STEP frames) and shoot button go through.
"""
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CONTROLS = ROOT / "tests" / "controls"

STAGE = 0x104300
LIVES = 0x104200                # the first player's; each other player's LIVES_STRIDE bytes further
LIVES_STRIDE = 0x40
COIN_AT = 700                   # the attract mode's title is on by then
START_AT = 760
STAGE_POKE_AT = 770             # after the program clears the stage, before it loads it
PLAY_FROM = 900
SHOOT_EVERY = 8
LIVES_EVERY = 100
OFFSET = 30                     # each player's moves this much after the one before
PAST_THE_END = 1500             # a stage's game goes on this much past the next stage's start
SERVICE_AT = 3000               # the test switch, in the attract mode
MENU_STEP = 60                  # the frames between two moves of the test mode's cursor
SOUND_CODES = 40                # the sound codes the sound check plays, one every SOUND_STEP frames
SOUND_STEP = 150
KEPT = {"test_options": ["the screen's flip"], "test_coins": ["the free play"]}
CONTINUE_AT = 3100              # a player walking right without shooting runs out of lives about frame 2650
JOIN_AT = 3000

# each stage's boss (its poster), the players' moves (from PLAY_FROM, then from a frame on in another way), and the
# frame the next stage starts at with them (measured on build/bin/kref, within 500 frames)
STAGES = [
    ("Simon Greedwell", [("walk", 240, 480, 60)], 13000),
    ("Hawkeye Hank Hatfield", [("walk", 240, 480, 60)], 18300),
    ("Dark Horse", [("walk", 960, 240, 60)], 25200),
    ("the Smith Bros", [("walk", 480, 480, 60)], 9000),
    ("El Greco", [("walk", 960, 480, 60)], 11500),
    ("Chief Scalpem", [("climb", 240, 180)], 14400),
    ("Paco Loco", [("walk", 480, 480, 60)], 10200),
    ("Sir Richard Rose", [("walk", 480, 480, 60), (20000, "climb", 240, 180)], 46300),
]
# stage 8: the players walk through the rafts, the mill and the house (to about frame 20000), then climb the slope
# that goes up to the left and the mine's steps, where they stay. At CLEARED_AT the boss is taken as fallen as its
# own code does it (020F16 and the other bosses': 104308 and 104317 set, the play's step 104007 from 0 to 1), and
# once its fall would be over, the step from 2 to 3 (021534) with the clear's flag that its sequence sets (104309,
# 0547A2): the tally, the reward, the riders at sunset (the ending) and the game again from stage 1
CLEARED_AT = 45000
CLEARED_FLAGS = (0x104308, 0x104317)
PLAY_STEP = 0x104007
CLEAR = 0x104309
ENDING_FRAMES = 3000            # stage 8's game goes on this much past the second round's start


def start(lines, players):
    """a coin and the shoot button in each seat"""
    for player in players:
        lines.append(f"{COIN_AT + 5 * (player - 1)} press coin{player}")
        lines.append(f"{START_AT + 5 * (player - 1)} press shoot{player}")


def shoot(lines, players, first, last):
    for player in players:
        for frame in range(first + 2 * (player - 1), last, SHOOT_EVERY):
            lines.append(f"{frame} press shoot{player}")


def keep_lives(lines, players, first, last):
    for frame in range(first, last, LIVES_EVERY):
        for player in players:
            lines.append(f"{frame} poke {LIVES + LIVES_STRIDE * (player - 1):06X} 03")


def walk(lines, player, first, last, approach, sweep_len, sweep):
    """walk right and climb for 'approach' frames, then sweep up and to the sides for 'sweep_len', in turn"""
    for cycle in range(first, last, approach + sweep_len):
        lines.append(f"{cycle} hold right{player}")
        for frame in range(cycle + 4, cycle + approach - 12, 90):
            lines += [f"{frame} hold up{player}", f"{frame} press jump{player}", f"{frame + 12} release up{player}"]
        for frame in range(cycle + 50, cycle + approach - 60, 480):
            lines += [f"{frame} hold down{player}", f"{frame + 60} release down{player}"]
        sweep_from = cycle + approach
        lines += [f"{sweep_from} release right{player}", f"{sweep_from} hold up{player}"]
        for frame in range(sweep_from, sweep_from + sweep_len, 2 * sweep):
            lines += [f"{frame} hold left{player}", f"{frame + sweep} release left{player}",
                      f"{frame + sweep} hold right{player}", f"{frame + 2 * sweep} release right{player}"]
        lines.append(f"{sweep_from + sweep_len} release up{player}")


def climb(lines, player, first, last, turn, jump):
    """hold up, left and right in turn every 'turn' frames, a jump every 'jump'"""
    lines.append(f"{first} hold up{player}")
    for frame in range(first, last, 2 * turn):
        lines += [f"{frame} hold left{player}", f"{frame + turn} release left{player}",
                  f"{frame + turn} hold right{player}", f"{frame + 2 * turn} release right{player}"]
    for frame in range(first + 50, last, jump):
        lines.append(f"{frame} press jump{player}")


def play(lines, players, first, last, moves):
    """the players shoot and move from 'first' to 'last' ('moves': walk or climb and their frames), and let go
    of the directions they hold at 'last' (for the next way of moving; at a file's end, the end comes first)"""
    shoot(lines, players, first, last)
    for player in players:
        begin = first + OFFSET * (player - 1)
        own = []
        if moves[0] == "walk":
            walk(own, player, begin, last, *moves[1:])
        else:
            climb(own, player, begin, last, *moves[1:])
        lines += [line for line in own if int(line.split()[0]) < last]
        lines += [f"{last} release {control}{player}" for control in ("left", "right", "up", "down")]


def menu(lines, item):
    """the test mode's menu opened, its cursor moved down to 'item' and the page chosen; returns that frame"""
    lines += [f"{SERVICE_AT} hold test", f"{SERVICE_AT + 10} release test"]
    for move in range(item):
        lines.append(f"{SERVICE_AT + 100 + MENU_STEP * move} press down1")
    frame = SERVICE_AT + 100 + MENU_STEP * item + 30
    lines.append(f"{frame} press shoot1")
    return frame


def write(name, header, lines, end):
    """the lines up to 'end' in the order of their frames (those of a frame in the order they were made)"""
    lines = sorted((line for line in lines if int(line.split()[0]) < end), key=lambda line: int(line.split()[0]))
    text = "\n".join([f"# {line}" for line in header] + lines + [f"{end} end"]) + "\n"
    (CONTROLS / f"{name}.txt").write_text(text, encoding="ascii", newline="\n")


def test_mode():
    lines = []
    frame = menu(lines, 0) + 120
    for player in range(1, 5):
        for control in ("left", "right", "up", "down", "shoot", "jump"):
            lines.append(f"{frame} press {control}{player} 8")
            frame += 30
    for control in [f"coin{n}" for n in range(1, 5)] + [f"service{n}" for n in range(1, 5)]:
        lines.append(f"{frame} press {control} 8")
        frame += 30
    lines += [f"{frame + 60} press shoot1 8", f"{frame + 60} press shoot2 8"]
    write("test_io", ["The test mode's I/O CHECK: every input pressed in turn, then the first and second players'",
                      "shoot buttons together, back to the menu"], lines, frame + 400)

    for name, item, title in (("test_screen", 1, "SCREEN CHECK"), ("test_color", 2, "COLOR CHECK")):
        lines = []
        frame = menu(lines, item)
        for press in range(1, 4):
            lines.append(f"{frame + 240 * press} press shoot1")
        write(name, [f"The test mode's {title}: the page, the menu, the page again and the menu"], lines,
              frame + 1300)

    lines = []
    frame = menu(lines, 3) + 120
    lines.append(f"{frame} press up1")
    frame += 120
    for sound in range(SOUND_CODES):
        lines.append(f"{frame} press right1")
        frame += SOUND_STEP
    lines.append(f"{frame} press shoot1")
    write("test_sound", ["The test mode's SOUND CHECK: the cursor up to SOUND CODE (from the top it goes round to",
                         "the last), the first sound codes one after the other, and back to the menu"], lines,
          frame + 300)

    lines = []
    frame = menu(lines, 4)
    lines.append(f"{frame + 2400} press shoot1")
    write("test_rom", ["The test mode's MASK ROM CHECK: the 68000's sums of the tile and sprite ROMs, the sound",
                       "board's of the K053260's (command FC), the five ROMs OK, and back to the menu"], lines,
          frame + 3000)

    for name, item, title, rows, keep in (("test_options", 5, "GAME OPTIONS", 6, {3}),
                                          ("test_coins", 6, "COIN OPTIONS", 4, {0})):
        lines = []
        frame = menu(lines, item) + 120
        for row in range(rows):
            if row not in keep:
                lines.append(f"{frame} press right1")
            lines.append(f"{frame + MENU_STEP} press down1")
            frame += 2 * MENU_STEP
        lines += [f"{frame} press down1", f"{frame + MENU_STEP} press shoot1"]
        write(name, [f"The test mode's {title}: each setting changed once ({' and '.join(KEPT[name])} kept),",
                     "then SAVE AND EXIT"], lines, frame + 900)

    lines = []
    frame = menu(lines, 7)
    write("test_game_mode", ["The test mode's GAME MODE: back to the game, its attract mode"], lines, frame + 3000)



def main():
    CONTROLS.mkdir(parents=True, exist_ok=True)
    write("attract", ["The attract mode from power-on, no input: the RAM, ROM and EEPROM checks, the story, the",
                      "title, stage 1's demo, the high scores, the outlaws, stage 2's demo, and stage 1's again"],
          [], 30000)
    write("eeprom_reset", ["The test switch held from the power-on: the EEPROM's settings reset to the factory's,",
                           "then the attract mode"], ["0 hold test", "600 release test"], 4000)
    test_mode()

    lines = []
    start(lines, [1])
    write("one_player", ["A one-player game: a coin and the shoot button, then nothing: the player stands, the",
                         "HURRY UP, the outlaws come"], lines, 9000)

    lines = []
    start(lines, [1])
    lines.append(f"{PLAY_FROM} hold right1")
    for frame in range(PLAY_FROM, CONTINUE_AT, 120):
        lines.append(f"{frame} press jump1")
    lines += [f"{CONTINUE_AT} release right1", f"{CONTINUE_AT} press coin1", f"{CONTINUE_AT + 60} press shoot1"]
    write("continue", ["A one-player game whose player walks right without shooting: the lives run out, a coin",
                       "and the shoot button in the continue countdown, and the game goes on"], lines,
          CONTINUE_AT + 3000)

    lines = []
    start(lines, [1])
    play(lines, [1], PLAY_FROM, JOIN_AT + 4000, STAGES[0][1][0])
    lines += [f"{JOIN_AT} press coin2", f"{JOIN_AT + 60} press shoot2"]
    play(lines, [2], JOIN_AT + 120, JOIN_AT + 4000, STAGES[0][1][0])
    write("join", ["A one-player game of stage 1, and a second player who joins it (JOIN NOW)"], lines,
          JOIN_AT + 4000)

    lines = []
    start(lines, [1, 2, 3, 4])
    play(lines, [1, 2, 3, 4], PLAY_FROM, 20000, STAGES[0][1][0])
    write("four_players", ["A four-player game of stage 1, their lives not kept: they play until they run out"],
          lines, 20000)

    for number, (boss, phases, ends_at) in enumerate(STAGES, start=1):
        final = number == len(STAGES)
        last = ends_at + (ENDING_FRAMES if final else PAST_THE_END)
        lines = []
        start(lines, [1, 2, 3, 4])
        lines.append(f"{STAGE_POKE_AT} poke {STAGE:06X} {number - 1:02X}")
        firsts = [PLAY_FROM] + [phase[0] for phase in phases[1:]]
        for index, first in enumerate(firsts):
            moves = phases[index] if index == 0 else phases[index][1:]
            play(lines, [1, 2, 3, 4], first, firsts[index + 1] if index + 1 < len(firsts) else last, moves)
        keep_lives(lines, [1, 2, 3, 4], 1000, last)
        if final:
            lines += [f"{CLEARED_AT} poke {flag:06X} 01" for flag in CLEARED_FLAGS]
            lines += [f"{CLEARED_AT} poke {PLAY_STEP:06X} 01", f"{CLEARED_AT + 200} poke {PLAY_STEP:06X} 03",
                      f"{CLEARED_AT + 200} poke {CLEAR:06X} 01"]
            header = [f"Stage {number}, {boss}'s: a four-player game started there (the stage poked at {STAGE:06X}),",
                      f"their lives kept up, through the rafts, the mill, the house and the mine; at frame {CLEARED_AT}",
                      "the boss taken as fallen (pokes of what its code sets), the tally, the ending, and the game",
                      f"again from stage 1, about frame {ends_at}"]
        else:
            header = [f"Stage {number}, {boss}'s: a four-player game started there (the stage poked at {STAGE:06X}),",
                      f"their lives kept up, until the boss falls and the next stage starts, about frame {ends_at}"]
        write(f"stage{number}", header, lines, last)


if __name__ == "__main__":
    main()
