"""Graduated features with no switch of their own (settings_layout.cpp kAppear / kOwnRow), for the row generators
(gen_labs_grad_c, gen_labs_b, gen_labs_off; gen_remake_feat follows their rows).

A player can't turn one of these off by a switch, so its rows press none: the play looks at its row (row, the Start
menu's path; None: it just appears) and plays. Its OFF row is either not applicable (off None: the generators drop
it) or a test of what a player still can turn off: its own key, saved (off, the
settings.txt lines; off_note what the run shows). A row elsewhere that needs the feature off sets that key, or
$TTYD_SET_lab_<id>=0 where it has none (portLabOn: a graduated feature's $TTYD_SET_lab_<id>=0 still hides it).

Add a feature here when a settings merge takes its switch away (merge 11, Link your games, is next).
"""

SWITCHLESS = {
    # settings merge 5: no switch, always on
    "menu_search": dict(row=None, off=None,
                        why="Find in item and badge menus has no switch (merge 5): Y always finds"),
    "team_attacks": dict(row=None, off=None,
                         why="duo moves have their jobs whenever Duo moves is on (merge 5): no off of its own"),
    "cards_stage": dict(row=None, off={"cards_classic": 1},
                        off_note="Classic duels on (inside Tattle cards, merge 5): the old duel in its window, "
                                 "nothing on the stage"),
    # settings merge 12: the stall's on/off is a row inside Badge presets (badge_stall_on, on)
    "badge_stall": dict(row=None, off={"badge_stall_on": 0},
                        off_note="the stall's row in Badge presets off (badge_stall_on 0): no stall in the plaza"),
    # (not item_wheel: its own row, Controls > Item wheel, is its switch (kOwnRow; Off for a new player, lab_item_wheel
    # an opt-in): gen_labs_grad_c presses that row as any switch, ti9wG2_w1)
}


def switchless(lab):
    return SWITCHLESS.get(lab)
