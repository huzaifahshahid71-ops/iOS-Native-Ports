/**
 *    Name:        riders.c
 *    Description: who plays whom: the rider choice on the game's riders screen as a game starts, and a rider chosen
 *                 again in a game (after a continue, or coming in)
 *    Version:     0.1.1
 *    Created:     10-12-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The board's four seats are its four riders (0 Steve, 1 Billy, 2 Bob, 3 Cormano): the console puts a player's
 *    controls on the seat of the rider he chooses, and the program stays as it is (console/PLAN.md, guideline 3; as
 *    simpsons-port's characters.c).
 *
 *    The choice is the game's own riders screen (the attract mode's step 1, shown when players have credits: the four
 *    riders' boxes over FREE PRESS START), which the console holds while players choose: the player who picked ARCADE
 *    is in it, the others come in with START or SHOOT; LEFT and RIGHT go among the riders no other player has picked,
 *    SHOOT or START picks one; JUMP leaves it (the one who started the game: back to the menu, while nobody has
 *    picked). Once everyone in has picked, the game starts with their seats. With the KONAMI CODE's SAME RIDER every
 *    player picks that rider: the first on its own seat, the others on seats no one has, which are drawn as it.
 *
 *    In a game, the START of a player who is not playing (his lives are over, or he has not come in) opens a line over
 *    the game, "1P < BOB >": his own rider first if its seat is free, LEFT and RIGHT among the free ones, SHOOT or
 *    START brings him in on it, JUMP closes it. The game goes on meanwhile, and his controls reach no seat while he
 *    chooses. His continues are his, whichever rider he comes back as.
 *
 *    So too on the continue screen, where the game goes once no one is left playing (every death of a game of one):
 *    the line opens over it while the countdown runs. A continue as another rider takes the countdown and what a
 *    continue keeps (the score, the extra lives) to the new seat, so the game takes his START there as one.
 *
 *    With COINS INSERT each player's COIN goes into the slot of the rider they have (console.c), and the screen shows
 *    the cabinet's words in each box. The game starts once someone has pressed START or SHOOT with a coin in and no one
 *    is still choosing: for those with a coin. The others come in during the game, with a coin and START.
 */
#include "console_internal.h"

#include <stdio.h>

#define RIDERS          4
#define BOX_LEFT        2       /* the screen's boxes (their sprites 72 pixels apart, the name's plate at 32 to 47, */
#define BOX_STEP        72      /* the portrait from 48 to 175): the first's outline, and the next one's */
#define BOX_WIDTH       68
#define BOX_TOP         30
#define BOX_HEIGHT      148
#define OUTLINE         2
#define TAG_Y           52      /* the players' tags, at their boxes' top */
#define TAG_STEP        18
#define HEADING_Y       188     /* under the boxes */
#define JOIN_Y          204
#define CHANGE_Y        176     /* the change's lines over the game's lower part */
#define CHANGE_STEP     12
#define CHOSEN_FRAMES   45      /* from the last pick to the game: the picks seen */
#define CONTINUE_LAST   2u      /* SCENE_END_SCREEN's scene_step with its continues: up to this one */
#define SCENE_RIDERS    2u      /* the riders step's game_scene once its picture is loaded, */
#define RIDERS_WAIT     1u      /* ... its scene_step while it waits, */
#define RIDERS_TIME     0x0Eu   /* ... and its countdown (draw_credited_player_sprites) */
#define PICK_SOUND      0x01u   /* what the program plays for a coin (detect_new_coins) */

static const char *const rider_names[RIDERS] = { "STEVE", "BILLY", "BOB", "CORMANO" };
static const char *const tags[CONSOLE_PLAYERS] = { "1P", "2P", "3P", "4P" };
static const uint32_t colours[CONSOLE_PLAYERS] = { 0xFF5050u, 0x50A0FFu, 0x50E050u, 0xFFD040u };

/* The rider every player plays (the KONAMI CODE's SAME RIDER), or -1 */
static int same_rider(void)
{
	return console.konami ? console.same_rider - 1 : -1;
}

int console_player_of(int seat)
{
	for (int player = 0; player < CONSOLE_PLAYERS; player++)
		if (console.seat[player] == seat)
			return player;
	return -1;
}

/* 'player' in 'seat': whoever had it before has none */
static void take_seat(int player, int seat)
{
	for (int other = 0; other < CONSOLE_PLAYERS; other++)
		if (console.seat[other] == seat)
			console.seat[other] = -1;
	console.seat[player] = seat;
}

/* ---- the choice on the riders screen ---- */

static bool riders_shown(void)
{
	return game_mode == GAME_MODE_ATTRACT && (uint8_t)mode_step == ATTRACT_CREDITED && game_scene == SCENE_RIDERS
		&& scene_step == RIDERS_WAIT;
}

void riders_open(int player)
{
	console_open_page(PAGE_CHOICE);
	for (int other = 0; other < CONSOLE_PLAYERS; other++)
	{
		console.seat[other] = -1;
		console.cursor[other] = -1;
		console.picked[other] = false;
		console.change[other] = 0;
	}
	console.chooser = player;
	console.cursor[player] = same_rider() >= 0 ? same_rider() : 0;
	console.chosen_frames = 0;
	console.coin_start = false;
	screen_leave();
	console_attract_step(ATTRACT_CREDITED);
	scene_step = 0u;
}

/* 'rider', or the next one in the direction 'by' (+1, -1) no other player has picked; -1 for none */
static int free_choice(int player, int rider, int by)
{
	if (same_rider() >= 0)
		return same_rider();
	for (int tries = 0; tries < RIDERS; tries++, rider = (rider + by + RIDERS) % RIDERS)
	{
		bool taken = false;

		for (int other = 0; other < CONSOLE_PLAYERS; other++)
			taken = taken || (other != player && console.picked[other] && console.cursor[other] == rider);
		if (!taken)
			return rider;
	}
	return -1;
}

static void pick(int player)
{
	const int rider = console.cursor[player];
	int seat = rider;

	/* (SAME RIDER: its own seat first, then the first no one has) */
	if (console_player_of(seat) >= 0)
		for (seat = 0; seat < RIDERS - 1 && console_player_of(seat) >= 0; seat++)
			;
	take_seat(player, seat);
	console.picked[player] = true;
	console.chosen_frames = 0;
	enqueue_sound_byte(PICK_SOUND);
	for (int other = 0; other < CONSOLE_PLAYERS; other++)
		if (!console.picked[other] && console.cursor[other] == rider)
			console.cursor[other] = free_choice(other, rider, 1);    /* (off the picked one) */
}

/* JUMP (and Escape): a player out of the choice; the one who started the game, back to the menu while nobody has
   picked */
static void leave(int player)
{
	if (player != console.chooser)
	{
		console.cursor[player] = -1;
		return;
	}
	for (int other = 0; other < CONSOLE_PLAYERS; other++)
		if (console.picked[other] && !(console_coins_on() && !console.coin_start))
			return;
	menu_return();
}

void riders_coin(int player)
{
	if (console.cursor[player] < 0)
		console.cursor[player] = free_choice(player, 0, 1);
}

void riders_input(const uint8_t fresh[CONSOLE_PLAYERS], uint8_t starts)
{
	for (int player = 0; player < CONSOLE_PLAYERS && console.page == PAGE_CHOICE && riders_shown(); player++)
	{
		const bool picks = (fresh[player] & SSRIDERS_BUTTON1) || (starts & (1u << player));
		const int by = (fresh[player] & SSRIDERS_LEFT) ? -1 : (fresh[player] & SSRIDERS_RIGHT) ? 1 : 0;
		const int rider = console.cursor[player];

		if (console.picked[player])
		{
			if (picks && console_coins_on() && console_credited(player))
				console.coin_start = true;
			/* (COINS: the screen waits for a coin, so JUMP still goes back; what is in a slot stays there) */
			else if (console_coins_on() && !console.coin_start && player == console.chooser
				&& (fresh[player] & SSRIDERS_BUTTON2))
				menu_return();
			continue;
		}
		if (rider < 0)
		{
			if (picks)
			{
				console.cursor[player] = free_choice(player, 0, 1);
				enqueue_sound_byte(MOVE_SOUND);
			}
			continue;
		}
		if (fresh[player] & SSRIDERS_BUTTON2)
		{
			leave(player);
			continue;
		}
		if (by && same_rider() < 0)
		{
			const int other = free_choice(player, (rider + by + RIDERS) % RIDERS, by);

			if (other >= 0 && other != rider)
			{
				console.cursor[player] = other;
				enqueue_sound_byte(MOVE_SOUND);
			}
		}
		if (picks && free_choice(player, console.cursor[player], 1) == console.cursor[player])
		{
			pick(player);
			if (console_coins_on() && console_credited(player))
				console.coin_start = true;    /* (its START with a coin in) */
		}
	}
}

void riders_frame(uint32_t actions)
{
	uint8_t seats = 0u;
	bool waiting = false, coin_due = false;

	if (riders_shown())
	{
		mode_timer = RIDERS_TIME;    /* (the screen's own countdown held at its start) */
		if (actions & ACTION_BIT(ACTION_BACK))
			leave(console.chooser);
	}
	if (console.page != PAGE_CHOICE)
		return;
	if (console_coins_on())
		free_play = riders_shown() ? 0u : 1u;    /* (set up as with credits, every box; then the cabinet's words) */
	for (int player = 0; player < CONSOLE_PLAYERS; player++)
	{
		if (!console.picked[player])
			waiting = waiting || console.cursor[player] >= 0;
		else if (!console_coins_on() || console_credited(player))
		{
			seats |= (uint8_t)(1u << console.seat[player]);
			coin_due = coin_due || (console_coins_on()
				&& (console.coins[player] || console.coin_pulse[console.seat[player]]));
		}
	}
	if (!seats || waiting || (console_coins_on() && !console.coin_start))
		console.chosen_frames = 0;
	else if (++console.chosen_frames >= CHOSEN_FRAMES && !coin_due)
		console_start_game(seats);    /* (every coin in its slot: the starters press together) */
}

static void outline(console_picture *picture, int x, int y, int width, int height, uint32_t colour)
{
	draw_fill(picture, x, y, width, OUTLINE, colour);
	draw_fill(picture, x, y + height - OUTLINE, width, OUTLINE, colour);
	draw_fill(picture, x, y, OUTLINE, height, colour);
	draw_fill(picture, x + width - OUTLINE, y, OUTLINE, height, colour);
}

void riders_overlay(console_picture *picture)
{
	int on[RIDERS] = { 0 }, drawn[RIDERS] = { 0 }, in = 0;

	if (console.page != PAGE_CHOICE || !riders_shown())
		return;
	for (int player = 0; player < CONSOLE_PLAYERS; player++)
		if (console.cursor[player] >= 0)
		{
			on[console.cursor[player]]++;
			in++;
		}
	for (int player = 0; player < CONSOLE_PLAYERS; player++)
	{
		const int rider = console.cursor[player];
		int x, inset;

		if (rider < 0)
			continue;
		/* (his box's outline in his colour, nested inwards where two are on it; his tag at its top, blinking until
		   he picks) */
		x = BOX_LEFT + rider * BOX_STEP;
		inset = drawn[rider] * (OUTLINE + 1);
		outline(picture, x + inset, BOX_TOP + inset, BOX_WIDTH - 2 * inset, BOX_HEIGHT - 2 * inset, colours[player]);
		if (console.picked[player] || (console.frame & 16u) == 0u)
			draw_text(picture, x + (BOX_WIDTH - on[rider] * TAG_STEP) / 2 + drawn[rider] * TAG_STEP + 1, TAG_Y, 1,
				colours[player], tags[player]);
		drawn[rider]++;
	}
	draw_shade(picture, -picture->left, HEADING_Y - 4, picture->left + SSRIDERS_VIDEO_WIDTH + picture->right,
		JOIN_Y - HEADING_Y + 16, 96);
	draw_text_centred(picture, HEADING_Y, 1, INK_WHITE, "CHOOSE YOUR RIDER");
	if ((console.frame & 32u) != 0u)
		return;    /* (the line under it blinks) */
	if (console_coins_on())
		draw_text_centred(picture, JOIN_Y, 1, INK_WHITE, "INSERT COIN AND PRESS START");
	else if (in < CONSOLE_PLAYERS)
		draw_text_centred(picture, JOIN_Y, 1, INK_WHITE, "PRESS START TO JOIN");
}

/* ---- a rider chosen again in a game ---- */

/* The continue screen, while its countdowns run (and the scene's frame before it) */
static bool on_continue_screen(void)
{
	return game_scene == SCENE_PLAY_ENDED || (game_scene == SCENE_END_SCREEN && scene_step <= CONTINUE_LAST);
}

static bool change_allowed(void)
{
	return console.page == PAGE_GAME && !console.quitting && game_mode == GAME_MODE_PLAY
		&& (game_scene == SCENE_STAGE || game_scene == SCENE_BONUS || on_continue_screen());
}

/* Whether 'player' may come in on 'seat': no one playing it or counting down on it, and no other player's line on it */
static bool seat_free_for(int player, int seat)
{
	const uint8_t bit = (uint8_t)(1u << seat);
	const int owner = console_player_of(seat);

	if (((players_playing | players_in_game | players_entering) & bit) || console.join[seat])
		return false;
	if (owner >= 0 && owner != player && (players_continuing & bit))
		return false;
	for (int other = 0; other < CONSOLE_PLAYERS && same_rider() < 0; other++)
		if (other != player && console.change[other] == seat + 1)
			return false;
	return true;
}

/* 'seat', or the next one free for 'player' in the direction 'by'; -1 for none */
static int free_seat(int player, int seat, int by)
{
	for (int tries = 0; tries < RIDERS; tries++, seat = (seat + by + RIDERS) % RIDERS)
		if (seat_free_for(player, seat))
			return seat;
	return -1;
}

/* A continue as another rider, from one seat to another: the countdown, and what the game keeps over a continue (the
   score, the extra lives, the lives lost, the damage done to the boss), which it would otherwise start anew as for a
   player coming in. Swapped, not copied: what the new seat held stays on the old one, for the ranking */
static void carry_continue(int from, int to)
{
	struct player_record *const old_record = PLAYER_RECORD(PLAYER_RECORD_ADDRESS(from));
	struct player_record *const new_record = PLAYER_RECORD(PLAYER_RECORD_ADDRESS(to));
	const uint32_t score = new_record->score, next_extend = new_record->next_extend;
	const uint8_t extends = new_record->extends, lives_lost = RAM8(p1_lives_lost_ADDRESS + (uint32_t)to);
	const uint16_t damage = PLAYER_DAMAGE(PLAYER_DAMAGE_ADDRESS(to))->damage;

	new_record->score = old_record->score;
	new_record->next_extend = old_record->next_extend;
	new_record->extends = old_record->extends;
	new_record->continue_timer = old_record->continue_timer;
	RAM8(p1_lives_lost_ADDRESS + (uint32_t)to) = RAM8(p1_lives_lost_ADDRESS + (uint32_t)from);
	PLAYER_DAMAGE(PLAYER_DAMAGE_ADDRESS(to))->damage = PLAYER_DAMAGE(PLAYER_DAMAGE_ADDRESS(from))->damage;
	old_record->score = score;
	old_record->next_extend = next_extend;
	old_record->extends = extends;
	RAM8(p1_lives_lost_ADDRESS + (uint32_t)from) = lives_lost;
	PLAYER_DAMAGE(PLAYER_DAMAGE_ADDRESS(from))->damage = damage;
	players_continuing = (uint8_t)((players_continuing & ~(1u << from)) | (1u << to));
}

bool riders_change_open(int player)
{
	int seat;

	if (!change_allowed() || !console_can_return(player))
		return false;
	seat = free_seat(player, console.seat[player] >= 0 ? console.seat[player] : 0, 1);
	if (seat < 0)
		return false;
	console.change[player] = seat + 1;
	return true;
}

void riders_change_frame(int player, uint8_t fresh, bool start)
{
	int seat = console.change[player] - 1;

	if (!change_allowed() || (fresh & SSRIDERS_BUTTON2))
	{
		console.change[player] = 0;
		return;
	}
	if ((fresh & (SSRIDERS_LEFT | SSRIDERS_RIGHT)) && same_rider() < 0)
	{
		const int by = (fresh & SSRIDERS_LEFT) ? -1 : 1;

		seat = free_seat(player, (seat + by + RIDERS) % RIDERS, by);
		enqueue_sound_byte(MOVE_SOUND);
	}
	else
		seat = free_seat(player, seat, 1);    /* (another player may have come in on it) */
	if (seat < 0)
	{
		console.change[player] = 0;
		return;
	}
	if ((fresh & SSRIDERS_BUTTON1) || start)
	{
		console.change[player] = 0;
		if (console.seat[player] >= 0 && console.seat[player] != seat
			&& (players_continuing & (1u << console.seat[player])))
			carry_continue(console.seat[player], seat);    /* (never none counting down: it would be game over) */
		take_seat(player, seat);
		console.join[seat] = JOIN_FRAMES;
		return;
	}
	console.change[player] = seat + 1;
}

void riders_change_overlay(console_picture *picture)
{
	int lines = 0, line = 0;

	for (int player = 0; player < CONSOLE_PLAYERS; player++)
		lines += console.change[player] != 0;
	if (!lines || !change_allowed())
		return;
	draw_shade(picture, -picture->left, CHANGE_Y - 4, picture->left + SSRIDERS_VIDEO_WIDTH + picture->right,
		lines * CHANGE_STEP + 4, 96);
	for (int player = 0; player < CONSOLE_PLAYERS; player++)
	{
		char text[24];

		if (!console.change[player])
			continue;
		snprintf(text, sizeof(text), "%s  < %s >", tags[player],
			rider_names[same_rider() >= 0 ? same_rider() : console.change[player] - 1]);
		draw_text_centred(picture, CHANGE_Y + line++ * CHANGE_STEP, 1, colours[player], text);
	}
}
