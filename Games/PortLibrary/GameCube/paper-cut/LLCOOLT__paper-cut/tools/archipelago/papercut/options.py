"""Paper Cut's Archipelago options (Archipelago's Options API)."""
from dataclasses import dataclass

from Options import Choice, DeathLink, DefaultOnToggle, PerGameCommonOptions, Range, Toggle


class Goal(Choice):
    """What finishes the slot: the Shadow Queen beaten, the end credits seen, or a number of this slot's
    achievements earned (Achievement Goal)."""
    display_name = "Goal"
    option_shadow_queen = 0
    option_credits = 1
    option_achievements = 2
    default = 0


class AchievementGoal(Range):
    """With the achievements goal: how many of this slot's achievement checks finish it (at most as many as the
    slot has)."""
    display_name = "Achievement Goal"
    range_start = 5
    range_end = 200
    default = 40


class ModesAsItems(DefaultOnToggle):
    """Each of Paper Cut's modes (the Boss rush, the Paper Tower, the Roguelike...) is an item: the mode stays
    hidden on this slot's file until it is found."""
    display_name = "Modes as Items"


class SpecialPlaces(DefaultOnToggle):
    """Each Special place (the rooms only a scene reaches, visited from the Journal's map with fast travel on) is
    an item that opens its trip, and its first visit is a check."""
    display_name = "Special Places"


class PaperMario64(Toggle):
    """The player links a Paper Mario 64 ROM: its partners are items (each one joins only once found) and its
    achievements are checks."""
    display_name = "Paper Mario 64 Linked"


class SuperPaperMario(Toggle):
    """The player links Super Paper Mario: its Pixls are items (each one joins only once found) and its
    achievements are checks."""
    display_name = "Super Paper Mario Linked"


class LuigisPartners(Toggle):
    """Luigi's partners (Blooey, Jerry, Torque, Hayzee, Screamy and Patty) are items: each one joins only once found
    (with his partner along), and until then he stays put in Rogueport. The player has "Luigi's partners" on."""
    display_name = "Luigi's Partners"


class MultiplayerChecks(Toggle):
    """Achievements that need a second player (co-op, versus, online, the party games) are checks."""
    display_name = "Multiplayer Checks"


class LongChecks(Toggle):
    """Achievements that take many hours (every badge, every Tattle, level 99, 10,000 coins...) are checks."""
    display_name = "Long Checks"


@dataclass
class PaperCutOptions(PerGameCommonOptions):
    goal: Goal
    achievement_goal: AchievementGoal
    modes_as_items: ModesAsItems
    special_places: SpecialPlaces
    paper_mario_64: PaperMario64
    super_paper_mario: SuperPaperMario
    luigis_partners: LuigisPartners
    multiplayer_checks: MultiplayerChecks
    long_checks: LongChecks
    death_link: DeathLink
