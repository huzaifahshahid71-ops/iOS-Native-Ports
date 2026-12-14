#ifndef PORT_RUN_RULES_H
#define PORT_RUN_RULES_H

/* Run rules: the classic self-imposed runs the community plays TTYD by honour, kept honest by the game
 * (port/src/common/run_rules_pc.c; the settings on Settings > Adventure > Challenges, challenges.cpp).
 *
 * More rules (one row, Experimental "more_rules"):
 *   challenge_no_levels    no level-ups: battles give no Star Points (gameplus2_pc.c's portBattleExp)
 *   challenge_one_partner  one partner only: the file's first partner (turned on part way: the one out then) is
 *                          the only one who fights
 *   challenge_no_badges    no badges: none can be worn (the Badges page refuses, badge_builder_pc.c; any worn
 *                          when it is turned on are taken off at once)
 * Partner permadeath (its own row, Experimental "partner_permadeath"), the Nuzlocke run:
 *   challenge_permadeath     a partner knocked out in a battle Mario's side survives is gone for the file: a
 *                            goodbye card (a notice with the partner's icon), and never fights again. The field
 *                            keeps them: story scenes and puzzles that need a partner still find one.
 *   challenge_first_partner  with it: only each chapter's first partner may fight (a later one of the same
 *                            chapter is benched as it joins)
 *   challenge_fresh_seed     with it: each new file draws a new randomizer seed for the next one, so no seed is
 *                            played twice
 *
 * A partner who may not fight: a battle begun with them out is Mario's alone (as when the story sends a partner
 * away), and the battle's Change Partner list greys them out. The record is the file's own (save words
 * PORT_GSW_RUN_RULES_*), so a Game Over, a retry or a state loaded puts it back as the save has it. Each rule held
 * from a chapter's start earns a challenge seal (seals_aurora.c). Not in a replay or as an online guest. */

#ifdef __cplusplus
extern "C" {
#endif

/* partner (party id 1..7) may fight under the rules on now */
int portRunRulesPartnerMayFight(int partner);
/* seq_battle.c: the partner out (party id) at a battle's start; 0 when the battle is Mario's alone */
int portRunRulesBattleParty(int partner);
/* the rules on now */
int portRunRulesNoLevels(void);
int portRunRulesNoBadges(void);
int portRunRulesOnePartner(void);
int portRunRulesPermadeath(void);
/* the partners gone under permadeath (bit per party id), and those benched by the first-partner rule */
int portRunRulesGone(void);
int portRunRulesBenched(void);
/* the file's one partner (party id; 0 none yet) */
int portRunRulesOne(void);
/* the game's frame (vi_aurora.c, vi_pc.c) */
void portRunRulesFrame(void);
/* a retried battle (portBattleRetryLoaded): the partners knocked out in the try left behind are forgotten; the
   retried try's are counted from its start */
void portRunRulesRetried(void);

#ifdef __cplusplus
}
#endif

#endif
