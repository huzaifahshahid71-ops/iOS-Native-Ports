/**
 *    Name:        player/states.c
 *    Description: the cowboys' states: standing, sliding, jumping and the controls that change them
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Reads each player's newly pressed buttons in turn and stores those of players 2 and 3 in the low bytes
   of the two words given. */
void update_player23_input_flags(uint32_t *p_input_flags, uint32_t *p_player3_flags)
{
	uint32_t no_button_pressed = 0;

	check_player1_input();
	update_player2_input_flags(p_input_flags, &no_button_pressed);
	update_player3_input_flags(p_player3_flags, &no_button_pressed);
	check_player4_input();
}

/* Finds which of player 1's two buttons were newly pressed this frame, keeps them in probe_y_0_15 and
   returns 1 when none was. */
uint32_t check_player1_input(void)
{
	uint32_t no_button_pressed = 0;
	uint8_t player1_button_bits = 0;

	player1_button_bits = (CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons ^ CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(4))->buttons) & CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons & 0x30u;
	no_button_pressed = player1_button_bits == 0u;
	probe_y_0_15 = player1_button_bits;
	return no_button_pressed;
}

/* Finds which of player 2's two buttons were newly pressed this frame, stores them in the low byte of
   the given flags word and writes 1 into the given zero flag when none was. */
void update_player2_input_flags(uint32_t *p_input_flags, uint32_t *p_no_button_pressed)
{
	uint8_t input_flags = 0;
	uint8_t player2_button_bits = 0;

	player2_button_bits = (CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(1))->buttons ^ CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(5))->buttons) & CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(1))->buttons & 0x30u;
	*p_no_button_pressed = player2_button_bits == 0u;
	input_flags = player2_button_bits;
	*p_input_flags = (*p_input_flags & 0xFFFFFF00u) | input_flags;
}

/* Finds which of player 3's two buttons were newly pressed this frame, stores them in the low byte of
   the given flags word and writes 1 into the given zero flag when none was. */
void update_player3_input_flags(uint32_t *p_input_flags, uint32_t *p_no_button_pressed)
{
	uint8_t input_flags = 0;
	uint8_t player3_button_bits = 0;

	player3_button_bits = (CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(2))->buttons ^ CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(6))->buttons) & CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(2))->buttons & 0x30u;
	*p_no_button_pressed = player3_button_bits == 0u;
	input_flags = player3_button_bits;
	*p_input_flags = (*p_input_flags & 0xFFFFFF00u) | input_flags;
}

/* Finds which of player 4's two buttons were newly pressed this frame, keeps them in
   probe_tile_kind_0_15 and returns 1 when none was. */
uint32_t check_player4_input(void)
{
	uint32_t no_button_pressed = 0;
	uint8_t player4_button_bits = 0;

	player4_button_bits = (CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(3))->buttons ^ CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(7))->buttons) & CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(3))->buttons & 0x30u;
	no_button_pressed = player4_button_bits == 0u;
	probe_tile_kind_0_15 = player4_button_bits;
	return no_button_pressed;
}

/* Unused: Calls no_op_stub, which does nothing. */
void read_new_presses_of_control_bit_7_for_players_1_and_2(void)
{
	no_op_stub();
}

/* Unused: Does nothing; only unused code calls it. */
void no_op_stub(void)
{
}

/* Unused: an empty function body with no effect. */
void read_new_press_of_control_bit_7_for_player_3(void)
{
}

/* Unused: an empty function body with no effect. */
void read_new_press_of_control_bit_7_for_player_4(void)
{
}

/* Starts a game when a player with a credit (or free play) presses a button: converts each starter's
   credits to lives, marks them in game, playing and entering, queues a job for each player, resets every
   player's extra-life score and clears the records of the players who did not start. */
void start_game_from_player_buttons(void)
{
	uint32_t no_button_pressed = 0;
	uint8_t joined_player_mask = 0;
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t start_pressed_mask = 0;

	start_pressed = 0u;
	no_button_pressed = check_player1_input();
	if (no_button_pressed == 0u && (free_play != 0u || COIN_CREDIT(COIN_CREDIT_ADDRESS(0))->credits != 0u))
		start_player_one_from_credits();
	update_player2_input_flags(&ignored, &no_button_pressed);
	if (no_button_pressed == 0u && (free_play != 0u || COIN_CREDIT(COIN_CREDIT_ADDRESS(1))->credits != 0u))
		start_player_two_from_credits();
	update_player3_input_flags(&ignored_2, &no_button_pressed);
	if (no_button_pressed == 0u && (free_play != 0u || COIN_CREDIT(COIN_CREDIT_ADDRESS(2))->credits != 0u))
		start_player_three_from_credits();
	no_button_pressed = check_player4_input();
	if (no_button_pressed == 0u && (free_play != 0u || COIN_CREDIT(COIN_CREDIT_ADDRESS(3))->credits != 0u))
		start_player_four_from_credits();
	start_pressed_mask = start_pressed;
	joined_player_mask = start_pressed_mask;
	if (start_pressed_mask == 0u)
		return;
	players_in_game = joined_player_mask;
	players_playing = joined_player_mask;
	players_entering = joined_player_mask;
	players_spawning = 0u;
	game_on = 1u;
	gameplay_started = 1u;
	continues_closed = 0u;
	value = 0x501u;
	enqueue_job_word(value);
	value = 0x502u;
	enqueue_job_word(value);
	value = 0x504u;
	enqueue_job_word(value);
	value = 0x508u;
	enqueue_job_word(value);
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(0))->next_extend = first_extend_at;
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(0))->extends = 0u;
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(1))->next_extend = first_extend_at;
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(1))->extends = 0u;
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(2))->next_extend = first_extend_at;
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(2))->extends = 0u;
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(3))->next_extend = first_extend_at;
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(3))->extends = 0u;
	if ((start_pressed & 1u) == 0u)
		clear_player_one_state(&ignored_3, &ignored_4);
	if ((start_pressed & 2u) == 0u)
		clear_player_two_state(&ignored_3, &ignored_4);
	if ((start_pressed & 4u) == 0u)
		clear_player_three_state(&ignored_3, &ignored_4);
	if ((start_pressed & 8u) == 0u)
		clear_player_four_state(&ignored_3, &ignored_4);
}

/* Converts player 1's credits into lives (give_player_one_lives_from_credits) and sets player 1's bit in
   start_pressed. */
void start_player_one_from_credits(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	give_player_one_lives_from_credits(&ignored, &ignored_2);
	start_pressed |= 1u;
}

/* Converts player 2's credits into lives (give_player_two_lives_from_credits) and sets player 2's bit in
   start_pressed. */
void start_player_two_from_credits(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	give_player_two_lives_from_credits(&ignored, &ignored_2);
	start_pressed |= 2u;
}

/* Converts player 3's credits into lives (give_player_three_lives_from_credits) and sets player 3's bit
   in start_pressed. */
void start_player_three_from_credits(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	give_player_three_lives_from_credits(&ignored, &ignored_2);
	start_pressed |= 4u;
}

/* Converts player 4's credits into lives (give_player_four_lives_from_credits) and sets player 4's bit
   in start_pressed. */
void start_player_four_from_credits(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	give_player_four_lives_from_credits(&ignored, &ignored_2);
	start_pressed |= 8u;
}

/* While a game is on and continues are open, lets any player who is not playing join with a newly
   pressed button and a credit or free play: converts the credits to lives, queues the player's job,
   resets the extra-life score of a fresh join and adds the player to players_in_game, players_playing
   and players_entering. */
void process_player_joins(uint32_t *p_player_flags, uint32_t *p_display_state, uint32_t *p_high_score_table, uint32_t *p_score_slot_count)
{
	uint32_t no_button_pressed = 0;
	uint16_t value = 0;
	uint32_t ignored = 0;
	uint8_t player1_continuing_flags = 0, player2_continuing_flags = 0, player3_continuing_flags = 0, player4_continuing_flags = 0, joined_player_mask = 0;

	start_pressed = 0u;
	if (game_on != 0u && continues_closed == 0u)
	{
		no_button_pressed = check_player1_input();
		if (no_button_pressed == 0u && (players_playing & 1u) == 0u)
		{
			*p_player_flags = (*p_player_flags & ~0xFFu) | COIN_CREDIT(COIN_CREDIT_ADDRESS(0))->credits;
			if ((uint8_t)(*p_player_flags | free_play) != 0u)
			{
				start_pressed |= 1u;
				player1_continuing_flags = players_continuing;
				players_continuing = player1_continuing_flags & ~1u;
				if ((player1_continuing_flags & 1u) == 0u)
				{
					insert_player_one_high_score(p_high_score_table, p_score_slot_count);
					value = 0x501u;
					enqueue_job_word(value);
					PLAYER_RECORD(PLAYER_RECORD_ADDRESS(0))->next_extend = first_extend_at;
					PLAYER_RECORD(PLAYER_RECORD_ADDRESS(0))->extends = 0u;
				}
				give_player_one_lives_from_credits(p_player_flags, p_display_state);
				empty_player_one_join_hook();
			}
		}
		update_player2_input_flags(&ignored, &no_button_pressed);
		if (no_button_pressed == 0u && (players_playing & 2u) == 0u)
		{
			*p_player_flags = (*p_player_flags & ~0xFFu) | COIN_CREDIT(COIN_CREDIT_ADDRESS(1))->credits;
			if ((uint8_t)(*p_player_flags | free_play) != 0u)
			{
				start_pressed |= 2u;
				player2_continuing_flags = players_continuing;
				players_continuing = player2_continuing_flags & ~2u;
				if ((player2_continuing_flags & 2u) == 0u)
				{
					insert_player_two_high_score(p_high_score_table, p_score_slot_count);
					value = 0x502u;
					enqueue_job_word(value);
					PLAYER_RECORD(PLAYER_RECORD_ADDRESS(1))->next_extend = first_extend_at;
					PLAYER_RECORD(PLAYER_RECORD_ADDRESS(1))->extends = 0u;
				}
				give_player_two_lives_from_credits(p_player_flags, p_display_state);
				empty_player_two_join_hook();
			}
		}
		update_player3_input_flags(p_high_score_table, &no_button_pressed);
		if (no_button_pressed == 0u && (players_playing & 4u) == 0u)
		{
			*p_player_flags = (*p_player_flags & ~0xFFu) | COIN_CREDIT(COIN_CREDIT_ADDRESS(2))->credits;
			if ((uint8_t)(*p_player_flags | free_play) != 0u)
			{
				start_pressed |= 4u;
				player3_continuing_flags = players_continuing;
				players_continuing = player3_continuing_flags & ~4u;
				if ((player3_continuing_flags & 4u) == 0u)
				{
					insert_player_three_high_score(p_high_score_table, p_score_slot_count);
					value = 0x504u;
					enqueue_job_word(value);
					PLAYER_RECORD(PLAYER_RECORD_ADDRESS(2))->next_extend = first_extend_at;
					PLAYER_RECORD(PLAYER_RECORD_ADDRESS(2))->extends = 0u;
				}
				give_player_three_lives_from_credits(p_player_flags, p_display_state);
			}
		}
		no_button_pressed = check_player4_input();
		if (no_button_pressed == 0u && (players_playing & 8u) == 0u)
		{
			*p_player_flags = (*p_player_flags & ~0xFFu) | COIN_CREDIT(COIN_CREDIT_ADDRESS(3))->credits;
			if ((uint8_t)(*p_player_flags | free_play) != 0u)
			{
				start_pressed |= 8u;
				player4_continuing_flags = players_continuing;
				players_continuing = player4_continuing_flags & ~8u;
				if ((player4_continuing_flags & 8u) == 0u)
				{
					insert_player_four_high_score(p_high_score_table, p_score_slot_count);
					value = 0x508u;
					enqueue_job_word(value);
					PLAYER_RECORD(PLAYER_RECORD_ADDRESS(3))->next_extend = first_extend_at;
					PLAYER_RECORD(PLAYER_RECORD_ADDRESS(3))->extends = 0u;
				}
				give_player_four_lives_from_credits(p_player_flags, p_display_state);
			}
		}
		joined_player_mask = start_pressed;
		*p_player_flags = (*p_player_flags & ~0xFFu) | joined_player_mask;
		if (joined_player_mask != 0u)
		{
			players_in_game |= *p_player_flags;
			players_playing |= *p_player_flags;
			players_entering |= *p_player_flags;
		}
	}
}

/* Dispatches the player's state to start a slide or to dispatch the rider action state for collision and
   movement. */
void dispatch_player_slide_state(uint8_t x_position, uint32_t tile_number, uint16_t state, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(player_slide_left_states, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case start_player_slide_ADDRESS:
		*p_collision_tile = start_player_slide(player);
		break;
	case dispatch_rider_action_state_ADDRESS:
		dispatch_rider_action_state(x_position, tile_number, player, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
}

/* Looks up the rider's state handler from the state index in a jump table and calls it to set slide
   speed or dispatch the rider's action state. */
void dispatch_rider_jump_table(uint8_t x_position, uint32_t tile_number, uint16_t state_index, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_count, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(player_slide_right_states, 0x4u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case set_object_slide_speed_ADDRESS:
		*p_collision_tile = set_object_slide_speed(object);
		break;
	case dispatch_rider_action_state_ADDRESS:
		dispatch_rider_action_state(x_position, tile_number, object, p_collision_tile, p_y_distance, p_count, p_target_slot);
		break;
	}
}

/* Sets the object's x speed to -0x300, mirrors it and launches it with init_slide_data. */
uint32_t start_player_slide(uint32_t player)
{
	OBJECT(player)->x_speed = -0x300;
	OBJECT(player)->mirrored = 1u;
	return init_slide_data(player);
}

/* Sets the object's x speed to 0x300 and launches it with init_slide_data. */
uint32_t set_object_slide_speed(uint32_t object)
{
	OBJECT(object)->x_speed = 0x300;
	return init_slide_data(object);
}

/* Launches the object upward at y speed 0x500 under gravity, sets its angle, target angle and draw
   order, points it at its animations, steps its state on and loads its parts and health from the part
   records; returns the leftover parts count. */
uint32_t init_slide_data(uint32_t player)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(player)->y_speed = 0x500;
	OBJECT(player)->y_acceleration = -0x40;
	OBJECT(player)->angle = 0u;
	OBJECT(player)->target_angle = 0x40u;
	OBJECT(player)->draw_order = 0x40u;
	OBJECT(player)->animations = types_minus_58_minus_63_first_animation_ADDRESS;
	OBJECT(player)->state++;
	data_pointer = part_records_02909c_ADDRESS;
	load_object_data_from_table(player, &parts_remaining, &ignored, &data_pointer);
	return parts_remaining;
}

/* Refreshes the rider's sprite priority from the map and then, by step, runs
   check_rider_collision_blink_out, check_rider_ground_collision, set_enemy_attack_and_start_timer or
   enemy_step_timer_update. */
void dispatch_rider_action_state(uint8_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_count, uint32_t *p_target_slot)
{
	uint16_t sprite_flags = 0;

	*p_count = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	sprite_flags = 0xFFDFu;
	set_part_priorities_from_map_tile(tile_number, sprite_flags, rider, p_collision_tile, p_y_distance, p_count, p_target_slot);
	switch (OBJECT(rider)->step)
	{
	case 3:
		check_rider_collision_blink_out(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 0:
		check_rider_ground_collision(tile_number, rider, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 1:
		set_enemy_attack_and_start_timer(rider);
		return;
	case 2:
		enemy_step_timer_update(rider);
		return;
	}
}

/* Sets the object's step to 8 once its animation has raised the event flag. */
void set_step_eight_on_animation_event(uint32_t player)
{
	if ((OBJECT(player)->animation_flags & 4u) != 0u)
		OBJECT(player)->step = 8u;
}

/* Puts the object back on action 1 at step 0 with animation 3, clearing its animation flags. */
void reset_player_to_idle(uint32_t player)
{
	OBJECT(player)->animation = 3u;
	OBJECT(player)->animation_flags = 0u;
	OBJECT(player)->action = 1u;
	OBJECT(player)->step = 0u;
}

/* Reads the map under the object and then, by step, starts its timed horizontal move
   (start_timed_horizontal_move) or keeps it going (update_timed_horizontal_move). */
void handle_rider_timed_move_state(uint32_t boss, uint32_t *p_target_x, uint32_t *p_tile_number, uint32_t *p_y_speed, uint32_t *p_y_distance, uint32_t *p_facing_offset, uint32_t *p_target_slot)
{
	uint16_t step_table_offset = 0, y_position = 0;
	uint32_t ignored = 0;

	*p_target_x |= probe_x_8_15 & 0xFF00u;
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(*p_target_x, y_position, *p_tile_number, boss, p_y_speed, p_y_distance, p_facing_offset, &ignored, p_target_slot);
	step_table_offset = (uint16_t)((uint32_t)(int8_t)OBJECT(boss)->step << 2);
	switch (step_table_offset)
	{
	case 0:
		start_timed_horizontal_move(step_table_offset, boss, p_y_distance, p_facing_offset);
		return;
	case 4:
		update_timed_horizontal_move(boss, p_target_x, p_tile_number, p_y_speed, p_y_distance, p_facing_offset, p_target_slot);
		return;
	}
}

/* Starts a timed horizontal move: picks a random wait of 32 to 47 frames, starts animation 2, steps on,
   sets the angle of its eight blocks to 0x40 and sets its velocity along that heading (reversed when
   mirrored) at its own speed. */
void start_timed_horizontal_move(uint32_t seed, uint32_t object, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint8_t facing_angle = 0;
	uint16_t speed_low = 0;
	uint32_t object_2 = 0;

	seed = generate_random_seed(seed);
	OBJECT(object)->wait = (seed & 0xFu) + 0x20u;
	OBJECT(object)->animation = 2u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	OBJECT(object)->angle = 0x40u;
	OBJECT(object + 0x80u)->angle = 0x40u;
	OBJECT(object + 0x100u)->angle = 0x40u;
	OBJECT(object + 0x180u)->angle = 0x40u;
	OBJECT(object + 0x200u)->angle = 0x40u;
	OBJECT(object + 0x280u)->angle = 0x40u;
	OBJECT(object + 0x300u)->angle = 0x40u;
	OBJECT(object + 0x380u)->angle = 0x40u;
	facing_angle = OBJECT(object)->angle;
	if (OBJECT(object)->mirrored != 0u)
		facing_angle = (uint8_t)(0u - facing_angle);
	object_2 = object;
	speed_low = OBJECT(object_2)->speed;
	ground_distance_0_7 = speed_low;
	*p_direction_vector = set_sprite_direction_vector(facing_angle, speed_low, object_2);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed_low;
}

/* Keeps the timed horizontal move going: returns the object to action 1 when it is off the screen or its
   wait runs out, and probes the ground ahead; when there is none (or a kind 3 surface) it picks action 6
   or 9 from its contact mask and the nearest player (update_nearest_player, get_nearest_player_object). */
void update_timed_horizontal_move(uint32_t boss, uint32_t *p_target_x, uint32_t *p_tile_number, uint32_t *p_y_speed, uint32_t *p_y_distance, uint32_t *p_facing_offset, uint32_t *p_target_slot)
{
	uint32_t facing_offset = *p_facing_offset;
	uint32_t ignored_2 = 0, ground_found = 0, ignored_3 = 0;
	uint32_t collision_y = 0, ignored = 0, object = 0, object_2 = 0;
	uint8_t wait = 0;
	uint16_t x = 0;

	x = OBJECT(boss)->x;
	*p_y_speed = (*p_y_speed & ~0xFFFFu) | x;
	if ((int16_t)x < 0)
	{
		probe_tile_kind_0_15 = *p_y_speed;
		reset_player_to_idle(boss);
	}
	else
	{
		*p_y_speed = (*p_y_speed & ~0xFFFFu) | (uint16_t)(*p_y_speed - PAST_LEFT(-0x10));
		if ((uint16_t)*p_y_speed >= SCREEN_SPAN(-0x10, -0xF))
		{
			probe_tile_kind_0_15 = *p_y_speed;
			reset_player_to_idle(boss);
		}
		else
		{
			wait = OBJECT(boss)->wait;
			OBJECT(boss)->wait = wait - 1u;
			if (wait == 1u)
			{
				probe_tile_kind_0_15 = *p_y_speed;
				reset_player_to_idle(boss);
			}
			else
			{
				*p_target_x = (*p_target_x & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
				facing_offset = (uint16_t)*p_target_x;
				fetch_x_offset_0_7 = facing_offset;
				collision_y = (uint16_t)probe_y_0_15;
				check_sprite_collision(*p_tile_number, boss, 0u, p_y_speed, p_y_distance, &facing_offset, &collision_y, p_target_slot, &ground_found, &ignored_3);
				probe_tile_kind_0_15 = *p_y_speed;
				if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 3u)
				{
					if ((OBJECT(boss)->contact_mask & 0x20u) == 0u)
					{
						OBJECT(boss)->action = 6u;
						clear_player_state_and_velocities(boss);
					}
					else
					{
						update_nearest_player(boss, p_target_x, p_tile_number, p_y_speed, p_y_distance, &facing_offset, &collision_y, &object);
						if (OBJECT(object)->mode == 0u)
						{
							OBJECT(boss)->mirrored = 0u;
							OBJECT(boss)->action = 9u;
							clear_player_state_and_velocities(boss);
						}
						else
						{
							object = boss;
							get_nearest_player_object(object, &ignored, &object_2, &ignored_2);
							if ((OBJECT(object_2)->contact_mask & 0x20u) != 0u)
							{
								OBJECT(boss)->mirrored = 0u;
								OBJECT(boss)->action = 9u;
								clear_player_state_and_velocities(boss);
							}
							else
							{
								OBJECT(boss)->action = 6u;
								clear_player_state_and_velocities(boss);
							}
						}
					}
				}
			}
		}
	}
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Reads the map under the rider and then, by step, starts its horizontal move (set_direction_and_speed)
   or checks its x against the screen (check_rider_screen_bounds). */
void handle_rider_direction_state(uint32_t tile_number, uint32_t object, uint32_t *p_direction_flag, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed_low, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0;

	*p_direction_flag |= probe_x_8_15 & 0xFF00u;
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(*p_direction_flag, y_position, tile_number, object, p_collision_tile, p_y_distance, p_speed_low, &ignored, p_target_slot);
	switch (OBJECT(object)->step)
	{
	case 0:
		set_direction_and_speed(object, p_direction_flag, p_y_distance, p_speed_low);
		return;
	case 1:
		*p_speed_low = check_rider_screen_bounds(*p_speed_low, object);
		return;
	}
}

/* Starts animation 2, steps on, sets the angle of its eight blocks to 0x40, mirrors the object when it
   is on the right half of the screen and sets its velocity along that heading (reversed when mirrored)
   at its own speed. */
void set_direction_and_speed(uint32_t object, uint32_t *p_direction_flag, uint32_t *p_speed_low, uint32_t *p_direction_vector)
{
	uint8_t facing_angle = 0;
	uint16_t speed_low = 0;
	uint32_t object_2 = 0;

	OBJECT(object)->animation = 2u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	OBJECT(object)->angle = 0x40u;
	OBJECT(object + 0x80u)->angle = 0x40u;
	OBJECT(object + 0x100u)->angle = 0x40u;
	OBJECT(object + 0x180u)->angle = 0x40u;
	OBJECT(object + 0x200u)->angle = 0x40u;
	OBJECT(object + 0x280u)->angle = 0x40u;
	OBJECT(object + 0x300u)->angle = 0x40u;
	OBJECT(object + 0x380u)->angle = 0x40u;
	*p_direction_flag = 0u;
	probe_x_8_15 = 0u;
	if (OBJECT(object)->x >= 0x100u)
		*p_direction_flag = (uint8_t)(*p_direction_flag + 1u);
	OBJECT(object)->mirrored = *p_direction_flag;
	facing_angle = OBJECT(object)->angle;
	if (OBJECT(object)->mirrored != 0u)
		facing_angle = (uint8_t)(0u - facing_angle);
	object_2 = object;
	speed_low = OBJECT(object_2)->speed;
	ground_distance_0_7 = speed_low;
	*p_direction_vector = set_sprite_direction_vector(facing_angle, speed_low, object_2);
	*p_speed_low = (*p_speed_low & 0xFFFF0000u) | speed_low;
}

/* Sends the object back to action 1 when its x is off the screen band; otherwise tests its x against the
   position bands of is_object_x_outside_spans and, when that reports a hit, unmirrors it and switches it
   to action 8, clearing its step and velocities. */
uint32_t check_rider_screen_bounds(uint32_t result_carry, uint32_t player)
{
	uint32_t carry = 0;
	uint16_t screen_x_offset = 0;
	uint16_t x = 0;

	x = OBJECT(player)->x;
	screen_x_offset = x;
	if ((int16_t)x < 0)
	{
		probe_tile_kind_0_15 = screen_x_offset;
		reset_player_to_idle(player);
		return result_carry;
	}
	screen_x_offset -= PAST_LEFT(-0x10);
	if (screen_x_offset >= SCREEN_SPAN(-0x10, -0xF))
	{
		probe_tile_kind_0_15 = screen_x_offset;
		reset_player_to_idle(player);
		return result_carry;
	}
	is_object_x_outside_spans(player, &result_carry, &carry);
	if (carry == 0u)
	{
		probe_tile_kind_0_15 = screen_x_offset;
		return result_carry;
	}
	OBJECT(player)->mirrored = 0u;
	OBJECT(player)->action = 8u;
	probe_tile_kind_0_15 = screen_x_offset;
	clear_player_state_and_velocities(player);
	return result_carry;
}

/* Reads the map under the rider and then, by step, faces it by its position (set_object_facing_state),
   launches its diagonal jump (launch_rider_diagonal_jump) or clamps its fall and checks the landing
   (clamp_boss_y_and_check_collision). */
void handle_rider_diagonal_jump_state(uint32_t tile_number, uint32_t object, uint32_t *p_direction_flag, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed_low, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0;

	*p_direction_flag |= probe_x_8_15 & 0xFF00u;
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(*p_direction_flag, y_position, tile_number, object, p_collision_tile, p_y_distance, p_speed_low, &ignored, p_target_slot);
	switch (OBJECT(object)->step)
	{
	case 0:
		*p_direction_flag = set_object_facing_state(object);
		return;
	case 1:
		launch_rider_diagonal_jump(object, p_y_distance, p_speed_low);
		return;
	case 2:
		*p_direction_flag = (*p_direction_flag & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		clamp_boss_y_and_check_collision(*p_direction_flag, y_position, tile_number, object, p_collision_tile, p_y_distance, p_speed_low, p_target_slot);
		return;
	}
}

/* Faces the object by its position (set_object_direction_by_position) and starts animation 9, returning
   the facing result. */
uint32_t set_object_facing_state(uint32_t object)
{
	uint32_t direction_result = 0;

	direction_result = set_object_direction_by_position(object);
	OBJECT(object)->animation = 9u;
	OBJECT(object)->animation_flags = 0u;
	return direction_result;
}

/* Once the animation has raised its event flag, launches the object diagonally up (angle 0x20, negated
   when mirrored) at speed 0x640 under gravity, starts animation 7 and steps on. */
void launch_rider_diagonal_jump(uint32_t object, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint16_t speed_x = (uint16_t)*p_speed_x;
	uint8_t facing_angle = 0;
	uint16_t speed_low = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	facing_angle = 0x20u;
	if (OBJECT(object)->mirrored != 0u)
		facing_angle = (uint8_t)(0u - facing_angle);
	speed_low = 0x640u;
	ground_distance_0_7 = 0x640u;
	*p_speed_y = set_object_direction_vector(facing_angle, speed_low, object);
	OBJECT(object)->animation = 7u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | speed_low;
}

/* While the object is falling, limits its fall speed and probes the ground; on a landing (any surface
   but kind 3) it snaps to the surface, sets action 10 and clears its step and velocities. */
void clamp_boss_y_and_check_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t boss, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_facing_offset, uint32_t *p_target_slot)
{
	uint32_t facing_offset = *p_facing_offset;
	uint32_t ground_found = 0, ignored = 0;
	uint32_t y_position_2 = 0;

	if (OBJECT(boss)->y_speed < 0)
	{
		limit_object_fall_speed(boss);
		facing_offset = x_position;
		fetch_x_offset_0_7 = facing_offset;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, boss, 0u, p_tile_line, p_y_distance, &facing_offset, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_tile_line;
		if (ground_found && (uint8_t)probe_tile_kind_0_15 != 3u)
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(boss)->y += *p_y_distance;
			OBJECT(boss)->action = 0xAu;
			clear_player_state_and_velocities(boss);
		}
	}
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Reads the map under the rider and then, by step, advances it (advance_player_state), starts a fast
   jump (start_fast_facing_move) or clamps its fall and checks the landing
   (clamp_boss_y_and_check_collision). */
void handle_rider_state_move(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed_low, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0;

	x_position |= probe_x_8_15 & 0xFF00u;
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_speed_low, &ignored, p_target_slot);
	switch (OBJECT(object)->step)
	{
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		clamp_boss_y_and_check_collision(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_speed_low, p_target_slot);
		return;
	case 0:
		advance_player_state(object);
		return;
	case 1:
		start_fast_facing_move(object, p_y_distance, p_speed_low);
		return;
	}
}

/* Steps the object on and starts animation 9 with its animation flags cleared. */
void advance_player_state(uint32_t player)
{
	OBJECT(player)->step++;
	OBJECT(player)->animation = 9u;
	OBJECT(player)->animation_flags = 0u;
}

/* Once the animation has raised its event flag, launches the object steeply up and forward (angle 8,
   negated when mirrored) at speed 0x640 under gravity, starts animation 7 and steps on. */
void start_fast_facing_move(uint32_t object, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t facing_angle = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	facing_angle = 8u;
	if (OBJECT(object)->mirrored != 0u)
		facing_angle = (uint8_t)(0u - facing_angle);
	speed = 0x640u;
	ground_distance_0_7 = 0x640u;
	*p_direction_vector = set_object_direction_vector(facing_angle, speed, object);
	OBJECT(object)->animation = 7u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Reads the map under the rider and then, by step, advances it (advance_player_state), starts a slower
   jump (start_slow_facing_move) or clamps its fall and checks the landing
   (clamp_boss_y_and_check_collision). */
void update_rider_state_animations(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0;

	x_position |= probe_x_8_15 & 0xFF00u;
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, p_target_slot);
	switch (OBJECT(rider)->step)
	{
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		clamp_boss_y_and_check_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 0:
		advance_player_state(rider);
		return;
	case 1:
		start_slow_facing_move(rider, p_y_distance, p_updated_x_position);
		return;
	}
}

/* Once the animation has raised its event flag, launches the object steeply up and forward (angle 8,
   negated when mirrored) at the slower speed 0x280 under gravity, starts animation 7 and steps on. */
void start_slow_facing_move(uint32_t object, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t facing_angle = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	facing_angle = 8u;
	if (OBJECT(object)->mirrored != 0u)
		facing_angle = (uint8_t)(0u - facing_angle);
	speed = 0x280u;
	ground_distance_0_7 = 0x280u;
	*p_direction_vector = set_object_direction_vector(facing_angle, speed, object);
	OBJECT(object)->animation = 7u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Runs action 8 by step: wind-up (advance_player_state), an upward jump (start_rider_upward_jump), the
   rise until it reaches a ledge (rider_check_map_direction), a straight-up launch (start_centered_move)
   and the fall back (rider_update_direction_or_fall). */
void run_rider_state_machine(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_direction_vector, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch (OBJECT(rider)->step)
	{
	case 0:
		advance_player_state(rider);
		return;
	case 1:
		start_rider_upward_jump(rider);
		return;
	case 2:
		x_position |= probe_x_8_15 & 0xFF00u;
		rider_check_map_direction(x_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	case 3:
		start_centered_move(rider, p_speed, p_direction_vector);
		return;
	case 4:
		x_position |= probe_x_8_15 & 0xFF00u;
		y_position = probe_y_0_15 & 0xFFFFu;
		rider_update_direction_or_fall(x_position, y_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	}
}

/* Once the animation has raised its event flag, clears combat bit 6 (it stops hitting), sets an upward y
   speed of 0x400, starts animation 5 and steps on. */
void start_rider_upward_jump(uint32_t player)
{
	if ((OBJECT(player)->animation_flags & 4u) != 0u)
	{
		OBJECT(player)->combat &= 0xBFu;
		OBJECT(player)->y_speed = 0x400;
		OBJECT(player)->animation = 5u;
		OBJECT(player)->animation_flags = 0u;
		OBJECT(player)->step++;
	}
}

/* Refreshes the rider's sprite priority from the map, probes just above the object and, when it finds a
   surface with the blocked flag (0x800), snaps its y there, stops it, clears the animation event flag on
   its three blocks and steps on. */
void rider_check_map_direction(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = 0x28u;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found && (probe_tile_kind_0_15 & 0x800u) != 0u)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->y += *p_y_distance;
		OBJECT(rider)->y_acceleration = 0;
		OBJECT(rider)->y_speed = 0;
		OBJECT(rider)->animation_flags &= ~4u;
		OBJECT(rider + 0x80u)->animation_flags &= ~4u;
		OBJECT(rider + 0x100u)->animation_flags &= ~4u;
		OBJECT(rider)->step++;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the sprite frame counter and, once the animation has raised its event flag, launches the
   object straight up at speed 0x640 under gravity, clears the flag on its three blocks and steps on. */
void start_centered_move(uint32_t object, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;

	*p_direction_vector = reset_part_priorities(*p_direction_vector, object);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		direction = 0u;
		speed = 0x640u;
		ground_distance_0_7 = 0x640u;
		*p_direction_vector = set_object_direction_vector(direction, speed, object);
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object + 0x100u)->animation_flags &= ~4u;
		OBJECT(object)->step++;
	}
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* While the object is still rising it only updates its sprite frame counter; once it falls it limits its
   fall speed and probes the ground, and on landing it hits again (combat bit 6), gets a random speed
   (set_countdown_by_difficulty), snaps to the surface and goes to action 10. */
void rider_update_direction_or_fall(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0, rider_y_position = 0, updated_x_position = 0;

	if (OBJECT(rider)->y_speed >= 0)
		updated_x_position = reset_part_priorities(updated_x_position, rider);
	else
	{
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		limit_object_fall_speed(rider);
		updated_x_position = x_position;
		fetch_x_offset_0_7 = updated_x_position;
		rider_y_position = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &rider_y_position, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found && (uint8_t)probe_tile_kind_0_15 != 3u)
		{
			OBJECT(rider)->combat |= 0x40u;
			set_countdown_by_difficulty(rider_y_position, rider);
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(rider)->y += *p_y_distance;
			OBJECT(rider)->action = 0xAu;
			clear_player_state_and_velocities(rider);
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Runs action 9 by step: wind-up (advance_player_state), a straight-up jump (start_rider_vertical_jump),
   then the ground check while it rises and falls (rider_ground_direction_collision). */
void run_rider_walk_state_machine(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_direction_vector, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch (OBJECT(rider)->step)
	{
	case 0:
		advance_player_state(rider);
		return;
	case 1:
		start_rider_vertical_jump(rider, p_speed, p_direction_vector);
		return;
	case 2:
		x_position |= probe_x_8_15 & 0xFF00u;
		y_position = probe_y_0_15 & 0xFFFFu;
		rider_ground_direction_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	}
}

/* Once the animation has raised its event flag, clears combat bit 6, launches the object straight up at
   speed 0x400 under gravity, starts animation 6, sets the draw order of its eight blocks to 0x10 and
   steps on. */
void start_rider_vertical_jump(uint32_t object, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	OBJECT(object)->combat &= 0xBFu;
	direction = 0u;
	speed = 0x400u;
	ground_distance_0_7 = slow_speed_value_ADDRESS;
	*p_direction_vector = set_object_direction_vector(direction, speed, object);
	OBJECT(object)->animation = 6u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->draw_order = 0x10u;
	OBJECT(object + 0x80u)->draw_order = 0x10u;
	OBJECT(object + 0x100u)->draw_order = 0x10u;
	OBJECT(object + 0x180u)->draw_order = 0x10u;
	OBJECT(object + 0x200u)->draw_order = 0x10u;
	OBJECT(object + 0x280u)->draw_order = 0x10u;
	OBJECT(object + 0x300u)->draw_order = 0x10u;
	OBJECT(object + 0x380u)->draw_order = 0x10u;
	OBJECT(object)->step++;
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Ground check of a jump: at the apex it clears the event flag on its four blocks and refreshes the
   sprite priority, while rising it only refreshes the priority, and while falling it limits the fall
   speed and probes the ground; on landing (not kind 3, not blocked) it gets a random speed, snaps to the
   surface and goes to action 10. */
void rider_ground_direction_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t rider_y_position = 0, updated_x_position = 0;

	if ((uint16_t)OBJECT(rider)->y_speed == 0u)
	{
		OBJECT(rider)->animation_flags &= ~4u;
		OBJECT(rider + 0x80u)->animation_flags &= ~4u;
		OBJECT(rider + 0x100u)->animation_flags &= ~4u;
		OBJECT(rider + 0x180u)->animation_flags &= ~4u;
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	}
	else if (OBJECT(rider)->y_speed >= 0)
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	else
	{
		reset_part_priorities(updated_x_position, rider);
		limit_object_fall_speed(rider);
		updated_x_position = x_position;
		fetch_x_offset_0_7 = updated_x_position;
		rider_y_position = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &rider_y_position, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found && (uint8_t)probe_tile_kind_0_15 != 3u && (probe_tile_kind_0_15 & 0x800u) == 0u)
		{
			set_countdown_by_difficulty(rider_y_position, rider);
			if ((uint8_t)(OBJECT(rider)->link >> 16u) == 1u)
			{
				OBJECT(rider)->combat |= 0x40u;
				OBJECT(rider)->link = (OBJECT(rider)->link & 0xFF00FFFFu) | (((uint8_t)(OBJECT(rider)->link >> 16u) + 1u & 0xFFu) << 16u);
			}
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(rider)->y += *p_y_distance;
			OBJECT(rider)->action = 0xAu;
			clear_player_state_and_velocities(rider);
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Reads the map under the rider and then, by step, advances it (advance_player_state) or starts a
   random-speed move (start_facing_move_random). */
void rider_update_state_animations(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t step_table_offset = 0, y_position = 0;
	uint32_t ignored = 0;

	x_position |= probe_x_8_15 & 0xFF00u;
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, p_target_slot);
	step_table_offset = (uint16_t)((uint32_t)(int8_t)OBJECT(rider)->step << 2);
	switch (step_table_offset)
	{
	case 0:
		advance_player_state(rider);
		return;
	case 4:
		start_facing_move_random(step_table_offset, rider);
		return;
	}
}

/* Once the animation has raised its event flag, makes the object hit again (combat bit 6), gives it a
   random speed (set_countdown_by_difficulty) and sets its facing (set_object_facing). */
void start_facing_move_random(uint32_t seed, uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	OBJECT(object)->combat |= 0x40u;
	set_countdown_by_difficulty(seed, object);
	set_object_facing(object);
}

/* Reads the map under the rider and then, by step, runs its wind-up, a forward hop (start_rider_hop),
   the landing check (check_player_ground_landing), two wait-timer steps and a random-speed move
   (start_facing_move_random_reset_speed). */
void update_rider_player_state(uint16_t x_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint16_t step_table_offset = 0, y_position = 0;
	uint32_t ignored = 0;

	x_position |= probe_x_8_15 & 0xFF00u;
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, player, p_collision_tile, p_collision_distance, p_updated_y_position, &ignored, p_target_slot);
	step_table_offset = (uint16_t)((uint32_t)(int8_t)OBJECT(player)->step << 2);
	switch (step_table_offset)
	{
	case 0:
		advance_player_state(player);
		return;
	case 4:
		start_rider_hop(player);
		return;
	case 8:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_player_ground_landing(x_position, y_position, tile_number, player, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		return;
	case 12:
		update_enemy_state_timer(player);
		return;
	case 16:
		decrement_enemy_state_timer(player);
		return;
	case 20:
		start_facing_move_random_reset_speed(step_table_offset, player);
		return;
	}
}

/* Once the animation has raised its event flag, clears combat bit 6, sets x speed 0x300 (negated when
   mirrored) and y speed 0x340 under gravity, starts animation 8, copies the object's y to its fourth
   block and steps on. */
void start_rider_hop(uint32_t player)
{
	uint16_t x_speed = 0;

	if ((OBJECT(player)->animation_flags & 4u) == 0u)
		return;
	OBJECT(player)->combat &= 0xBFu;
	x_speed = 0x300u;
	probe_tile_kind_0_15 = 0x300u;
	if (OBJECT(player)->mirrored != 0u)
	{
		x_speed = (uint16_t)(0u - x_speed);
		probe_tile_kind_0_15 = x_speed;
	}
	OBJECT(player)->y_speed = 0x340;
	OBJECT(player)->x_speed = x_speed;
	OBJECT(player)->y_acceleration = -0x40;
	OBJECT(player)->animation = 8u;
	OBJECT(player)->animation_flags = 0u;
	OBJECT(player + 0x180u)->y = OBJECT(player)->y;
	OBJECT(player)->step++;
}

/* Copies the object's position to its fourth block and, while it is falling, probes the ground; on
   landing it snaps to the surface, stops, steps on and clears the animation event flag on its four
   blocks. */
void check_player_ground_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;
	uint32_t ground_found = 0, ignored = 0;
	uint32_t y_position_2 = 0;

	place_sprite_part_at_object_x(player);
	if (OBJECT(player)->y_speed < 0)
	{
		limit_object_fall_speed(player);
		tile_line = x_position;
		fetch_x_offset_0_7 = tile_line;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_collision_distance, &tile_line, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found && (uint8_t)probe_tile_kind_0_15 != 3u)
		{
			*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(player)->y += *p_collision_distance;
			OBJECT(player)->y_acceleration = 0;
			OBJECT(player)->y_speed = 0;
			OBJECT(player)->step++;
			OBJECT(player)->animation_flags &= ~4u;
			OBJECT(player + 0x80u)->animation_flags &= ~4u;
			OBJECT(player + 0x100u)->animation_flags &= ~4u;
			OBJECT(player + 0x180u)->animation_flags &= ~4u;
		}
	}
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (tile_line & 0xFFFFu);
}

/* Copies the object's position to its fourth block and, once its animation has raised the event flag,
   sets its wait counter to 12 and steps on. */
void update_enemy_state_timer(uint32_t enemy)
{
	place_sprite_part_at_object_x(enemy);
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
	{
		OBJECT(enemy)->wait = 0xCu;
		OBJECT(enemy)->step++;
	}
}
