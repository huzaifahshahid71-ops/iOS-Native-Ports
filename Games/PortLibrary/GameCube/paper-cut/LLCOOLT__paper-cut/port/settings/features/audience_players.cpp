// Idle players in the crowd (Multiplayer tab; port/include/port/crowd.h,
// port/src/common/crowd_seats_pc.c, docs/PLAYERS.md): in co-op, a player with
// no character in the battle cheers and throws from a seat in the crowd.
#include "port/crowd.h"
#include "port/settings.h"

namespace {

struct AudiencePlayersSettings {
  AudiencePlayersSettings() {
    // (declared as crowd_seats_pc.c does: nothing of the game's state here, before main; portCrowdSeatsOn asks
    // whether Brothers mode's Luigi is out, which reads Mario's work: a crash at start with Brothers mode on)
    // (0 auto, the default: battles of three or four pass the partner round, online or on one computer, so players
    // wait between turns, and every online battle; 1 always, two players on one computer too; 2 off. An older file's
    // 1 stays always; its default, off, wasn't written)
    static const char* const kChoices[] = {"Auto", "Always", "Off"};
    portSettingsDeclare("audience_players", PORT_AUDIENCE_PLAYERS_DEFAULT, 0, 2);
    portSettingsAddChoice("Multiplayer", "Idle players in the crowd",
                          "In co-op battles, a player with no character in the fight sits in the crowd: the buttons "
                          "cheer, and a few times a battle {L} throws a Mushroom to your side or {R} a rock at an "
                          "enemy. Online, player 1's setting. Auto (the default): online battles and battles of "
                          "three or four players.",
                          PORT_SETTING_CHANGES_PLAY, "audience_players", kChoices, 3,
                          "audience crowd idle cheer emote throw rock mushroom player 3 4 co-op coop multiplayer");
  }
} sAudiencePlayers;

} // namespace
