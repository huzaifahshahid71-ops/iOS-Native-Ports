/**
 *    Name:        enemies/riders.c
 *    Description: the outlaws on horseback and their actions
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Dispatches the rider's sub-state at offset 0x2A to the matching handler for collect, step, dismount,
   scroll, phase action, brother step, or walk. */
void dispatch_rider_state_machine(uint32_t rider, uint32_t *p_sprite_count, uint32_t *p_dismount_result, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_direction_vector)
{
	if (OBJECT(rider)->delay != 0u)
		OBJECT(rider)->delay--;
	switch (OBJECT(rider)->action)
	{
	case 0:
		dispatch_rider_wave_action(rider, p_sprite_count, p_speed_x, p_direction_vector);
		return;
	case 1:
		step_rider_state(rider, p_sprite_count, p_screen_y, p_speed_flag, p_speed_x, p_direction_vector);
		return;
	case 2:
		*p_dismount_result = run_rider_dismount_state(*p_dismount_result, rider);
		return;
	case 3:
		*p_sprite_count = dispatch_rider_scroll_state(*p_sprite_count, rider);
		return;
	case 4:
		update_rider_phase_action(rider, p_sprite_count, p_screen_y, p_speed_x, p_direction_vector);
		return;
	case 5:
		step_brother_state(rider, p_sprite_count, p_screen_y, p_speed_flag, p_speed_x, p_direction_vector);
		return;
	case 6:
		*p_sprite_count = run_rider_state(*p_sprite_count, rider);
		return;
	}
}

/* Dispatches the rider's state at offset 0x73 to the matching handler for collect, dismount, countdown,
   or spawn. */
void dispatch_rider_wave_action(uint32_t rider, uint32_t *p_sprite_count, uint32_t *p_angle, uint32_t *p_direction_vector)
{
	switch (OBJECT(rider)->step)
	{
	case 0:
		*p_sprite_count = collect_wave_sprites(*p_sprite_count, rider);
		return;
	case 1:
		tick_rider_dismount_timer(rider);
		return;
	case 2:
		countdown_enemy_state_timer(rider);
		return;
	case 3:
		spawn_rider_group(rider, p_angle, p_direction_vector);
		return;
	}
}

/* When push_scroll_mode is clear, collects the active sprites, sets the object's wait timer to 0x30 and
   advances its step; returns the sprite count. */
uint32_t collect_wave_sprites(uint32_t sprite_count, uint32_t object)
{
	if (push_scroll_mode == 0u)
	{
		sprite_count = collect_boss_objects();
		OBJECT(object)->wait = 0x30u;
		OBJECT(object)->step++;
	}
	return sprite_count;
}

/* Counts down the rider's wait timer and, when it expires, advances its step, clears animation flag 4 on
   the rider's four objects, queues sound 0x28 and reloads the wait timer with 0x48. */
void tick_rider_dismount_timer(uint32_t rider)
{
	uint8_t sound_byte = 0;
	uint8_t wait = 0;

	wait = OBJECT(rider)->wait;
	OBJECT(rider)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(rider)->step++;
		OBJECT(rider)->animation_flags &= ~4u;
		OBJECT(rider + 0x80u)->animation_flags &= ~4u;
		OBJECT(rider + 0x100u)->animation_flags &= ~4u;
		OBJECT(rider + 0x180u)->animation_flags &= ~4u;
		sound_byte = 0x28u;
		queue_or_play_sound(sound_byte, 0u);
		OBJECT(rider)->wait = 0x48u;
	}
}

/* Counts down the enemy's wait timer and, when it expires, sets the angle 0x80 on its four objects, sets
   animation 2 with the animation flags cleared and advances its step. */
void countdown_enemy_state_timer(uint32_t enemy)
{
	uint8_t wait = 0;

	wait = OBJECT(enemy)->wait;
	OBJECT(enemy)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(enemy)->angle = 0x80u;
		OBJECT(enemy + 0x80u)->angle = 0x80u;
		OBJECT(enemy + 0x100u)->angle = 0x80u;
		OBJECT(enemy + 0x180u)->angle = 0x80u;
		OBJECT(enemy)->animation = 2u;
		OBJECT(enemy)->animation_flags = 0u;
		OBJECT(enemy)->step++;
	}
}

/* Once animation flag 4 is set, clears boss_active, sets combat flag 0x40, points the rider's table at
   its next data, gives it a random delay between 0x78 and 0x12C and sends it to action 2 at step 0. */
void spawn_rider_group(uint32_t rider, uint32_t *p_spacing, uint32_t *p_group_offset)
{
	uint16_t group_offset = (uint16_t)*p_group_offset;
	uint32_t delay = 0;

	if ((OBJECT(rider)->animation_flags & 4u) != 0u)
	{
		boss_active = 0u;
		OBJECT(rider)->combat |= 0x40u;
		OBJECT(rider)->table = rider_group_spawn_part_record_ADDRESS;
		fetch_x_offset_0_7 = 0x78u;
		delay = 0x12Cu;
		group_offset = 0x78u;
		randomise_group_spacing(group_offset, p_spacing, &delay);
		OBJECT(rider)->delay = delay;
		OBJECT(rider)->action = 2u;
		OBJECT(rider)->step = 0u;
	}
	*p_group_offset = (*p_group_offset & 0xFFFF0000u) | group_offset;
}

/* Steps a rider's current state, updating aim, movement, firing, group behaviour, or damage handling,
   and writing back the speed values. */
void step_rider_state(uint32_t rider, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint16_t state_step = 0;

	state_step = (uint16_t)((uint32_t)(int8_t)OBJECT(rider)->step << 2);
	switch (state_step)
	{
	case 0:
		rider_aim_and_move(state_step, rider, p_screen_x, p_screen_y, p_speed_flag, p_speed_x, p_speed_y);
		return;
	case 4:
		update_rider_group_state(state_step, rider, p_screen_x, p_screen_y, p_speed_flag, p_speed_x, p_speed_y);
		return;
	case 8:
		update_rider_approach_state(rider, p_speed_x, p_speed_y);
		return;
	case 12:
		handle_enemy_damage_and_knockback(rider);
		return;
	case 16:
		check_enemy_knockback_state(rider);
		return;
	case 20:
		update_rider_firing_state(state_step, rider);
		return;
	case 24:
		update_rider_timed_group(state_step, rider, p_screen_x, p_screen_y, p_speed_flag, p_speed_x, p_speed_y);
		return;
	case 28:
		update_rider_spawn_state(rider, p_speed_x, p_speed_y);
		return;
	}
}

/* Checks the rider's position threshold and screen proximity, then either randomises its spacing or aims
   it at the screen position and advances its facing. */
void rider_aim_and_move(uint32_t unused_data, uint32_t rider, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_y = *p_speed_y;
	uint32_t carry = 0;
	uint32_t delay = 0, object = 0;

	carry = check_rider_health_low(rider);
	if (carry == 0u)
	{
		if (OBJECT(rider)->delay == 0u)
		{
			fetch_x_offset_0_7 = 0x78u;
			delay = 0x12Cu;
			speed_y = 0x78u;
			randomise_group_spacing(speed_y, p_speed_x, &delay);
			OBJECT(rider)->delay = delay;
			OBJECT(rider)->action = 2u;
			OBJECT(rider)->step = 0u;
		}
		else
		{
			carry = check_rider_screen_proximity(rider);
			if (carry == 0u)
			{
				update_nearest_player(rider, p_x_position, p_y_position, p_speed_flag, p_speed_x, &speed_y, &unused_data, &object);
				if (OBJECT(object)->mode == 0u)
				{
					fetch_x_offset_0_7 = 0x78u;
					delay = 0x12Cu;
					speed_y = 0x78u;
					randomise_group_spacing(speed_y, p_speed_x, &delay);
					OBJECT(rider)->delay = delay;
					OBJECT(rider)->action = 2u;
					OBJECT(rider)->step = 0u;
				}
				else
				{
					aim_rider_at_screen_position(rider, p_speed_x, &speed_y);
					OBJECT(rider + 0x80u)->step = 1u;
					OBJECT(rider)->step++;
					OBJECT(rider)->combat |= 0x40u;
					OBJECT(rider)->animation = 3u;
					OBJECT(rider)->animation_flags = 0u;
				}
			}
		}
	}
	else
	{
		OBJECT(rider)->sub_step++;
		if (OBJECT(rider)->sub_step != 1u)
		{
			OBJECT(rider)->action = 6u;
			OBJECT(rider)->step = 0u;
		}
		else if (OBJECT(rider)->delay == 0u)
		{
			fetch_x_offset_0_7 = 0x78u;
			delay = 0x12Cu;
			speed_y = 0x78u;
			randomise_group_spacing(speed_y, p_speed_x, &delay);
			OBJECT(rider)->delay = delay;
			OBJECT(rider)->action = 2u;
			OBJECT(rider)->step = 0u;
		}
		else
		{
			carry = check_rider_screen_proximity(rider);
			if (carry == 0u)
			{
				update_nearest_player(rider, p_x_position, p_y_position, p_speed_flag, p_speed_x, &speed_y, &unused_data, &object);
				if (OBJECT(object)->mode == 0u)
				{
					fetch_x_offset_0_7 = 0x78u;
					delay = 0x12Cu;
					speed_y = 0x78u;
					randomise_group_spacing(speed_y, p_speed_x, &delay);
					OBJECT(rider)->delay = delay;
					OBJECT(rider)->action = 2u;
					OBJECT(rider)->step = 0u;
				}
				else
				{
					aim_rider_at_screen_position(rider, p_speed_x, &speed_y);
					OBJECT(rider + 0x80u)->step = 1u;
					OBJECT(rider)->step++;
					OBJECT(rider)->combat |= 0x40u;
					OBJECT(rider)->animation = 3u;
					OBJECT(rider)->animation_flags = 0u;
				}
			}
		}
	}
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Updates a rider's group state, resetting spacing and facing when the rider is off screen or the sprite
   is not flagged for group movement, and incrementing the group counter when it is. */
void update_rider_group_state(uint32_t seed, uint32_t rider, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_y = *p_speed_y;
	uint32_t carry = 0;
	uint32_t delay = 0, object = 0;

	carry = check_rider_health_low(rider);
	if (carry == 0u)
	{
		if (OBJECT(rider)->delay == 0u)
		{
			fetch_x_offset_0_7 = 0x78u;
			delay = 0x12Cu;
			speed_y = 0x78u;
			randomise_group_spacing(speed_y, p_speed_x, &delay);
			OBJECT(rider)->delay = delay;
			OBJECT(rider)->action = 2u;
			OBJECT(rider)->step = 0u;
		}
		else
		{
			carry = check_rider_screen_proximity(rider);
			if (carry)
				randomly_dismount_or_reset_rider(seed, rider);
			else
			{
				update_nearest_player(rider, p_x_position, p_y_position, p_speed_flag, p_speed_x, &speed_y, &seed, &object);
				if (OBJECT(object)->mode == 0u || (OBJECT(object)->combat & 0x40u) == 0u)
				{
					fetch_x_offset_0_7 = 0x78u;
					delay = 0x12Cu;
					speed_y = 0x78u;
					randomise_group_spacing(speed_y, p_speed_x, &delay);
					OBJECT(rider)->delay = delay;
					OBJECT(rider)->action = 2u;
					OBJECT(rider)->step = 0u;
				}
				else
					OBJECT(rider)->step++;
			}
		}
	}
	else
	{
		OBJECT(rider)->sub_step++;
		if (OBJECT(rider)->sub_step != 1u)
		{
			OBJECT(rider)->action = 6u;
			OBJECT(rider)->step = 0u;
		}
		else if (OBJECT(rider)->delay == 0u)
		{
			fetch_x_offset_0_7 = 0x78u;
			delay = 0x12Cu;
			speed_y = 0x78u;
			randomise_group_spacing(speed_y, p_speed_x, &delay);
			OBJECT(rider)->delay = delay;
			OBJECT(rider)->action = 2u;
			OBJECT(rider)->step = 0u;
		}
		else
		{
			carry = check_rider_screen_proximity(rider);
			if (carry)
				randomly_dismount_or_reset_rider(seed, rider);
			else
			{
				update_nearest_player(rider, p_x_position, p_y_position, p_speed_flag, p_speed_x, &speed_y, &seed, &object);
				if (OBJECT(object)->mode == 0u || (OBJECT(object)->combat & 0x40u) == 0u)
				{
					fetch_x_offset_0_7 = 0x78u;
					delay = 0x12Cu;
					speed_y = 0x78u;
					randomise_group_spacing(speed_y, p_speed_x, &delay);
					OBJECT(rider)->delay = delay;
					OBJECT(rider)->action = 2u;
					OBJECT(rider)->step = 0u;
				}
				else
					OBJECT(rider)->step++;
			}
		}
	}
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Picks at random: either sends the object to action 2 at step 0, or clears its combat flag 0x40,
   restarts animation 0xB and clears the step of the object and of its second object. */
void randomly_dismount_or_reset_rider(uint32_t seed, uint32_t object)
{
	seed = generate_random_seed(seed);
	if ((seed & 1u) != 0u)
	{
		OBJECT(object)->action = 2u;
		OBJECT(object)->step = 0u;
		return;
	}
	OBJECT(object)->combat &= 0xBFu;
	OBJECT(object)->animation = 0xBu;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step = 0u;
	OBJECT(object + 0x80u)->step = 0u;
}

/* Unused: Sets the object's action to 4 and clears its step. */
void enemy_rider_set_action_4_reset_step(uint32_t enemy)
{
	OBJECT(enemy)->action = 4u;
	OBJECT(enemy)->step = 0u;
}

/* Advances the rider's approach state, aiming at the screen position and transitioning to the next state
   when the timer expires or the position flag is set. */
void update_rider_approach_state(uint32_t rider, uint32_t *p_angle, uint32_t *p_direction_vector)
{
	uint32_t carry = 0;
	uint8_t wait = 0;

	carry = check_rider_health_low(rider);
	if (carry)
	{
		OBJECT(rider)->sub_step++;
		if (OBJECT(rider)->sub_step != 1u)
		{
			OBJECT(rider)->action = 6u;
			OBJECT(rider)->step = 0u;
			return;
		}
	}
	aim_rider_at_screen_position(rider, p_angle, p_direction_vector);
	if (OBJECT(rider + 0x80u)->step == 0u)
	{
		wait = OBJECT(rider)->wait;
		OBJECT(rider)->wait = wait - 1u;
		if (wait != 1u)
		{
			OBJECT(rider)->step--;
			OBJECT(rider)->animation_flags |= 1u;
			OBJECT(rider + 0x80u)->animation_flags |= 1u;
			OBJECT(rider + 0x100u)->animation_flags |= 1u;
			OBJECT(rider + 0x180u)->animation_flags |= 1u;
			return;
		}
	}
	OBJECT(rider)->animation_flags |= 1u;
	OBJECT(rider + 0x80u)->animation_flags |= 1u;
	OBJECT(rider + 0x100u)->animation_flags |= 1u;
	OBJECT(rider + 0x180u)->animation_flags |= 1u;
	OBJECT(rider)->step++;
	OBJECT(rider)->script_flags |= 0x10u;
}

/* Consumes the enemy's script flags: flag 2 sets step 5; flag 1 clears animation flag 4 on the four
   objects and the second object's step, then sets step 6 with a difficulty-based wait when flag 0x10 was
   set, otherwise advances the step. */
void handle_enemy_damage_and_knockback(uint32_t enemy)
{
	uint8_t script_flags_at_bit_2 = 0, script_flags_at_bit = 0, script_flags_at_bit_16 = 0;

	script_flags_at_bit_2 = OBJECT(enemy)->script_flags;
	OBJECT(enemy)->script_flags = script_flags_at_bit_2 & ~2u;
	if ((script_flags_at_bit_2 & 2u) != 0u)
	{
		OBJECT(enemy)->step = 5u;
		return;
	}
	script_flags_at_bit = OBJECT(enemy)->script_flags;
	OBJECT(enemy)->script_flags = script_flags_at_bit & ~1u;
	if ((script_flags_at_bit & 1u) == 0u)
		return;
	OBJECT(enemy)->animation_flags &= ~4u;
	OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
	OBJECT(enemy + 0x100u)->animation_flags &= ~4u;
	OBJECT(enemy + 0x180u)->animation_flags &= ~4u;
	OBJECT(enemy + 0x80u)->step = 0u;
	script_flags_at_bit_16 = OBJECT(enemy)->script_flags;
	OBJECT(enemy)->script_flags = script_flags_at_bit_16 & 0xEFu;
	if ((script_flags_at_bit_16 & 0x10u) != 0u)
	{
		OBJECT(enemy)->step = 6u;
		OBJECT(enemy)->wait = TABLE8(rider_motion_records_71, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(enemy)->step++;
}

/* When the object's animation flag 4 is set, sets its step to 5. */
void check_enemy_knockback_state(uint32_t enemy)
{
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
		OBJECT(enemy)->step = 5u;
}

/* Once animation flag 4 is set, looks at the second object's substep: at 0 it randomly either sends the
   rider to action 2 or sets step 1 with a random wait; at 1 or higher it switches to action 4 at step 0
   or 2 and clears that substep. */
void update_rider_firing_state(uint32_t seed, uint32_t rider)
{
	if ((OBJECT(rider)->animation_flags & 4u) == 0u)
		return;
	if (OBJECT(rider + 0x80u)->sub_step == 0u)
	{
		seed = generate_random_seed(seed);
		if ((seed & 0xFu) >= 8u)
		{
			OBJECT(rider)->action = 2u;
			OBJECT(rider)->step = 0u;
			return;
		}
		OBJECT(rider)->step = 1u;
		set_random_wait_by_difficulty(rider);
		return;
	}
	if (OBJECT(rider + 0x80u)->sub_step == 1u)
	{
		OBJECT(rider)->action = 4u;
		OBJECT(rider)->step = 0u;
		OBJECT(rider + 0x80u)->sub_step = 0u;
		return;
	}
	OBJECT(rider)->action = 4u;
	OBJECT(rider)->step = 2u;
	OBJECT(rider + 0x80u)->sub_step = 0u;
}

/* Sets the object's wait timer to the difficulty-based value from rank_pairs_01593c plus a random 6 to
   21. */
void set_random_wait_by_difficulty(uint32_t object)
{
	uint32_t rank_pair_index = 0;

	rank_pair_index = (uint16_t)((uint32_t)(int8_t)difficulty_rank << 1);
	OBJECT(object)->wait = TABLE8(rider_motion_records_71, (uint32_t)(int16_t)rank_pair_index);
	rank_pair_index = generate_random_seed(rank_pair_index);
	OBJECT(object)->wait += (rank_pair_index & 0xFu) + 6u;
}

/* Updates a rider's timed group state by decrementing a countdown and advancing the group counter when
   it expires, resetting the group state when the rider is off screen. */
void update_rider_timed_group(uint32_t seed, uint32_t rider, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t carry = 0;
	uint32_t object = 0;
	uint8_t wait = 0;

	if ((OBJECT(rider)->animation_flags & 4u) != 0u)
	{
		carry = check_rider_health_low(rider);
		if (carry)
		{
			OBJECT(rider)->sub_step++;
			if (OBJECT(rider)->sub_step != 1u)
			{
				OBJECT(rider)->action = 6u;
				OBJECT(rider)->step = 0u;
				return;
			}
		}
		carry = check_rider_screen_proximity(rider);
		if (carry)
			randomly_dismount_or_reset_rider(seed, rider);
		else
		{
			wait = OBJECT(rider)->wait;
			OBJECT(rider)->wait = wait - 1u;
			if (wait == 1u)
			{
				OBJECT(rider)->step++;
				update_nearest_player(rider, p_x_position, p_y_position, p_speed_flag, p_speed_x, p_speed_y, &seed, &object);
				if (OBJECT(object)->mode == 0u)
					OBJECT(rider)->step = 5u;
			}
		}
	}
}

/* Aims the rider at the screen position, sets animation flag 1 on its four objects, sets its step to 3
   and raises script flag 0x10; a second position-threshold hit sends it to action 6 instead. */
void update_rider_spawn_state(uint32_t rider, uint32_t *p_angle, uint32_t *p_direction_vector)
{
	uint16_t angle = (uint16_t)*p_angle;
	uint16_t direction_vector = (uint16_t)*p_direction_vector;
	uint32_t carry = 0;
	uint32_t aim_angle = 0, aim_direction_vector = 0;

	carry = check_rider_health_low(rider);
	if (carry)
	{
		OBJECT(rider)->sub_step++;
		if (OBJECT(rider)->sub_step != 1u)
		{
			OBJECT(rider)->action = 6u;
			OBJECT(rider)->step = 0u;
			return;
		}
	}
	aim_rider_at_screen_position(rider, &aim_angle, &aim_direction_vector);
	OBJECT(rider)->animation_flags |= 1u;
	OBJECT(rider + 0x80u)->animation_flags |= 1u;
	OBJECT(rider + 0x100u)->animation_flags |= 1u;
	OBJECT(rider + 0x180u)->animation_flags |= 1u;
	OBJECT(rider)->step = 3u;
	OBJECT(rider)->script_flags |= 0x10u;
	*p_angle = (*p_angle & 0xFFFF0000u) | (aim_angle & 0xFFFFu);
	*p_direction_vector = (*p_direction_vector & 0xFFFF0000u) | (aim_direction_vector & 0xFFFFu);
}

/* Computes the rider's facing from its sprite table and screen offset, clamps its aim angle to 0x50
   through 0xB0 and stores it as the angle of its four objects. */
void aim_rider_at_screen_position(uint32_t rider, uint32_t *p_combined_angle, uint32_t *p_direction_vector)
{
	uint32_t ignored_2 = 0;
	uint8_t clamped_aim_angle = 0;
	uint32_t ignored = 0, rider_object = 0, sprite_table_pointer = 0;

	rider_object = rider;
	get_nearest_player_object(rider_object, &ignored, &sprite_table_pointer, &ignored_2);
	compute_sprite_facing_from_offset(rider, rider_object, sprite_table_pointer, p_combined_angle, p_direction_vector, &ignored);
	clamped_aim_angle = OBJECT(rider)->aim_angle;
	if (clamped_aim_angle < 0x50u)
		clamped_aim_angle = 0x50u;
	if (clamped_aim_angle > 0xB0u)
		clamped_aim_angle = 0xB0u;
	OBJECT(rider)->aim_angle = clamped_aim_angle;
	OBJECT(rider)->angle = clamped_aim_angle;
	OBJECT(rider + 0x80u)->angle = clamped_aim_angle;
	OBJECT(rider + 0x100u)->angle = clamped_aim_angle;
	OBJECT(rider + 0x180u)->angle = clamped_aim_angle;
}

/* Dispatches the rider's dismount state machine through five phases: init, start, screen position, land,
   and movement phase. */
uint32_t run_rider_dismount_state(uint32_t unused_data, uint32_t rider)
{
	switch (OBJECT(rider)->step)
	{
	case 0:
		return init_enemy_dismount_state(rider);
	case 1:
		start_enemy_dismount(rider);
		return unused_data;
	case 2:
		update_object_screen_position(rider);
		return unused_data;
	case 3:
		land_enemy_from_horse(rider);
		return unused_data;
	case 4:
		update_rider_movement_phase(rider);
		return unused_data;
	}
	unreachable();
}

/* Resets the enemy's state fields and sets the facing direction for the dismount animation. */
uint32_t init_enemy_dismount_state(uint32_t object)
{
	uint32_t angle = 0;

	OBJECT(object)->step++;
	OBJECT(object)->combat &= 0x7Fu;
	OBJECT(object)->animation = 1u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	angle = 0x40u;
	if (OBJECT(object)->x >= 0x100u)
		angle = (uint8_t)(0u - angle);
	OBJECT(object)->angle = angle;
	OBJECT(object + 0x80u)->angle = angle;
	OBJECT(object + 0x100u)->angle = angle;
	OBJECT(object + 0x180u)->angle = angle;
	probe_y_0_15 = angle;
	return angle;
}

/* Once animation flag 4 is set, gives the object a horizontal speed of 0x400 (negative when its x is
   0x100 or more) and an upward speed of 0x180, stores its y minus 8 as the target y in its link, clears
   combat flag 0x40 and advances the step. */
void start_enemy_dismount(uint32_t object)
{
	uint16_t link = 0, x_speed = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	x_speed = 0x400u;
	if (OBJECT(object)->x >= 0x100u)
		x_speed = (uint16_t)(0u - x_speed);
	OBJECT(object)->x_speed = x_speed;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	OBJECT(object + 0x180u)->animation_flags &= ~4u;
	OBJECT(object)->y_speed = 0x180;
	OBJECT(object)->y_acceleration = -0x40;
	link = (uint16_t)(OBJECT(object)->y - 8u);
	probe_x_8_15 = link;
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFu) | ((link & 0xFFFFu) << 16u);
	OBJECT(object)->combat &= 0xBFu;
	OBJECT(object)->step++;
}

/* Waits until the object's y reaches the target y stored in its link; then snaps y to it, clears the
   velocities, moves x by 0x20 in its facing direction, clears animation flag 4 on the four objects and
   advances the step. */
void update_object_screen_position(uint32_t object)
{
	uint16_t y = 0;

	y = (uint16_t)(OBJECT(object)->link >> 16u);
	if (y < OBJECT(object)->y)
	{
		probe_x_8_15 = y;
		return;
	}
	OBJECT(object)->y = y;
	clear_object_velocities(object);
	y = 0x20u;
	if (OBJECT(object)->angle != 0x40u)
		y = (uint16_t)(0u - y);
	OBJECT(object)->x += y;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	OBJECT(object + 0x180u)->animation_flags &= ~4u;
	OBJECT(object)->step++;
	probe_x_8_15 = y;
}

/* Once animation flag 4 is set, clears it on the four objects, moves the enemy down by 8 and sideways by
   0x10 in its facing direction, sets combat flag 0x40 and advances the step. */
void land_enemy_from_horse(uint32_t object)
{
	uint16_t landing_x_offset = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	OBJECT(object + 0x180u)->animation_flags &= ~4u;
	OBJECT(object)->y += 8u;
	landing_x_offset = 0x10u;
	probe_x_8_15 = 0x10u;
	if (OBJECT(object)->angle != 0x40u)
	{
		landing_x_offset = (uint16_t)(0u - landing_x_offset);
		probe_x_8_15 = landing_x_offset;
	}
	OBJECT(object)->x += landing_x_offset;
	OBJECT(object)->combat |= 0x40u;
	OBJECT(object)->step++;
}

/* Once animation flag 4 is set, picks the next action from the rider's substep: 0 or 1 return it to
   action 1 and mark its second object with substep 2 or 1; otherwise it goes to action 5 with animation
   6 and a random wait. */
void update_rider_movement_phase(uint32_t rider)
{
	if ((OBJECT(rider)->animation_flags & 4u) == 0u)
		return;
	if (OBJECT(rider)->sub_step == 0u)
	{
		OBJECT(rider + 0x80u)->sub_step = 2u;
		OBJECT(rider + 0x80u)->step = 1u;
		OBJECT(rider)->action = 1u;
		OBJECT(rider)->step = 0u;
		return;
	}
	if (OBJECT(rider)->sub_step == 1u)
	{
		OBJECT(rider + 0x80u)->sub_step = 1u;
		OBJECT(rider + 0x80u)->step = 1u;
		OBJECT(rider)->action = 1u;
		OBJECT(rider)->step = 0u;
		return;
	}
	OBJECT(rider)->action = 5u;
	OBJECT(rider)->step = 0u;
	OBJECT(rider)->animation = 6u;
	OBJECT(rider)->animation_flags = 0u;
	OBJECT(rider + 0x80u)->step = 1u;
	set_random_wait_by_difficulty(rider);
}

/* Dispatches the rider's state at offset 0x73 to the matching scroll, fall, or dismount handler. */
uint32_t dispatch_rider_scroll_state(uint32_t scroll_value, uint32_t rider)
{
	switch (OBJECT(rider)->step)
	{
	case 0:
		begin_enemy_fall(rider);
		return scroll_value;
	case 1:
		return advance_rider_scroll_and_check(scroll_value, rider);
	case 2:
		return advance_rider_state_after_scroll(scroll_value, rider);
	case 3:
		arm_boss_phase_with_delay_after_animation(rider);
		return scroll_value;
	case 4:
		tick_dismount_timer(rider);
		return scroll_value;
	case 5:
		dismount_noop();
		return scroll_value;
	}
	unreachable();
}

/* Begins the enemy's fall by resetting movement and setting up the falling animation state. */
void begin_enemy_fall(uint32_t object)
{
	uint16_t link = 0;

	OBJECT(object)->step++;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	OBJECT(object)->animation = 4u;
	OBJECT(object)->animation_flags = 0u;
	link = (uint16_t)(OBJECT(object)->y - 0x18u);
	OBJECT(object + 0x180u)->link = (OBJECT(object + 0x180u)->link & 0xFFFFu) | ((link & 0xFFFFu) << 16u);
	OBJECT(object + 0x180u)->y_speed = 0;
	OBJECT(object + 0x180u)->y_acceleration = -0x40;
	probe_x_8_15 = link;
}

/* Advances the scroll position for the rider's layer and, when a flag is set, clears the movement flags,
   plays a sound, and increments the dismount phase. */
uint32_t advance_rider_scroll_and_check(uint32_t scroll_value, uint32_t rider)
{
	uint8_t sound_byte = 0;

	scroll_value = rise_part_to_target_height(scroll_value, rider);
	if ((OBJECT(rider)->animation_flags & 4u) != 0u)
	{
		OBJECT(rider)->animation_flags &= ~4u;
		OBJECT(rider + 0x80u)->animation_flags &= ~4u;
		OBJECT(rider + 0x100u)->animation_flags &= ~4u;
		sound_byte = 0x42u;
		queue_or_play_sound(sound_byte, 0u);
		OBJECT(rider)->wait = 0x42u;
		OBJECT(rider)->step++;
	}
	return scroll_value;
}

/* Advances the layer's scroll position, decrements a countdown timer on the object, and when it expires,
   increments the state counter and sets the object's next state. */
uint32_t advance_rider_state_after_scroll(uint32_t scroll_value, uint32_t object)
{
	uint8_t wait = 0;

	scroll_value = rise_part_to_target_height(scroll_value, object);
	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->animation = 5u;
		OBJECT(object)->animation_flags = 0u;
	}
	return scroll_value;
}

/* When animation flag 4 is set, sets boss_phase_armed, sets the object's delay to 0x12C and advances its
   step. */
void arm_boss_phase_with_delay_after_animation(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		boss_phase_armed = 1u;
		OBJECT(object)->delay = 0x12Cu;
		OBJECT(object)->step++;
	}
}

/* Decrements the object's dismount timer and, when it reaches one, advances its state counter and
   increments a global counter. */
void tick_dismount_timer(uint32_t object)
{
	uint16_t delay = 0;

	delay = OBJECT(object)->delay;
	OBJECT(object)->delay = delay - 1u;
	if (delay != 1u)
	{
		dismount_noop();
		return;
	}
	OBJECT(object)->step++;
	scene_step++;
	dismount_noop();
}

/* Empty handler with no operations. */
void dismount_noop(void)
{
}

/* Finds a nearby rider and dispatches the rider's phase action: launch toward rider, group advance, or
   find nearest boss direction. */
void update_rider_phase_action(uint32_t rider, uint32_t *p_count, uint32_t *p_direction, uint32_t *p_spacing, uint32_t *p_group_offset)
{
	uint16_t step_phase = 0;

	*p_count = find_nearby_rider(rider);
	step_phase = (uint16_t)((uint32_t)(int8_t)OBJECT(rider)->step << 2);
	switch (step_phase)
	{
	case 0:
		launch_object_toward_rider(step_phase, rider);
		return;
	case 4:
		update_rider_group_advance(rider, p_spacing, p_group_offset);
		return;
	case 8:
		find_nearest_boss_direction(rider, p_count, p_direction, p_spacing);
		return;
	}
}

/* Advances the object's step, picks one of the four boss objects at random and sets the object's x
   speed, angle and wait timer so that it flies toward that boss's x position. */
void launch_object_toward_rider(uint32_t seed, uint32_t object)
{
	uint8_t angle = 0;
	uint16_t wait = 0, x_speed = 0;
	uint32_t target_boss = 0;
	uint16_t horizontal_distance = 0;

	OBJECT(object)->step++;
	OBJECT(object)->animation = 7u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	seed = generate_random_seed(seed);
	target_boss = boss_objects(seed & 3u);
	x_speed = 0x100u;
	angle = 0x40u;
	horizontal_distance = OBJECT(target_boss)->x - OBJECT(object)->x;
	wait = horizontal_distance;
	if ((int16_t)horizontal_distance < 0)
	{
		x_speed = (uint16_t)(0u - x_speed);
		angle = (uint8_t)(0u - angle);
		wait = (uint16_t)(0u - wait);
	}
	if ((uint8_t)wait == 0u)
		wait = (wait & ~0xFFu) | (uint8_t)(wait + 1u);
	OBJECT(object)->wait = wait;
	OBJECT(object)->x_speed = x_speed;
	OBJECT(object)->angle = angle;
	OBJECT(object + 0x80u)->angle = angle;
	OBJECT(object + 0x100u)->angle = angle;
	OBJECT(object + 0x180u)->angle = angle;
	nearby_player = target_boss;
	probe_x_8_15 = wait;
	probe_y_0_15 = angle;
	second_probe_x_0_15 = x_speed;
}

/* Manages the rider group's advance, spawning a new group if needed, checking screen proximity, counting
   down a timer to trigger a phase transition or dismount. */
void update_rider_group_advance(uint32_t rider, uint32_t *p_spacing, uint32_t *p_group_offset)
{
	uint16_t group_offset = (uint16_t)*p_group_offset;
	uint32_t sprite_nearby = 0;
	uint32_t delay = 0;
	uint8_t wait = 0;

	if (OBJECT(rider)->delay == 0u)
	{
		fetch_x_offset_0_7 = 0x78u;
		delay = 0x12Cu;
		group_offset = 0x78u;
		randomise_group_spacing(group_offset, p_spacing, &delay);
		OBJECT(rider)->delay = delay;
		OBJECT(rider)->action = 2u;
		OBJECT(rider)->step = 0u;
	}
	else
	{
		sprite_nearby = check_rider_screen_proximity(rider);
		if (sprite_nearby)
		{
			OBJECT(rider)->action = 2u;
			OBJECT(rider)->step = 0u;
		}
		else
		{
			wait = OBJECT(rider)->wait;
			OBJECT(rider)->wait = wait - 1u;
			if (wait == 1u)
			{
				OBJECT(rider)->x_speed = 0;
				if (OBJECT(rider)->sub_step == 2u)
				{
					OBJECT(rider)->action = 5u;
					OBJECT(rider)->step = 0u;
					OBJECT(rider)->animation = 6u;
					OBJECT(rider)->animation_flags = 0u;
					OBJECT(rider + 0x80u)->step = 1u;
					set_random_wait_by_difficulty(rider);
				}
				else
				{
					OBJECT(rider)->combat &= 0xBFu;
					OBJECT(rider)->action = 1u;
					OBJECT(rider)->step = 0u;
					OBJECT(rider)->animation = 0xBu;
					OBJECT(rider)->animation_flags = 0u;
					OBJECT(rider + 0x80u)->step = 0u;
					set_random_wait_by_difficulty(rider);
				}
			}
		}
	}
	*p_group_offset = (*p_group_offset & 0xFFFF0000u) | group_offset;
}

/* Finds the closest boss in the list, sets the object's facing speed and direction toward it, and stores
   the results. */
void find_nearest_boss_direction(uint32_t object, uint32_t *p_count, uint32_t *p_direction, uint32_t *p_nearest_boss_x)
{
	uint16_t direction = (uint16_t)*p_direction;
	uint16_t horizontal_distance = 0, wait = 0, x_speed = 0;
	uint32_t boss_list_pointer = 0, boss_object = 0;
	uint16_t boss_slot_remaining = 0;

	OBJECT(object)->step--;
	OBJECT(object)->animation = 7u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	boss_list_pointer = boss_objects_ADDRESS;
	*p_count = 3u;
	wait = 0xFFFFu;
	*p_nearest_boss_x = 0u;
	do
	{
		boss_object = BOSS_OBJECT_POINTER(boss_list_pointer);
		boss_list_pointer += 4u;
		if (OBJECT(boss_object)->kind == 0xEAu && OBJECT(boss_object)->flags != 0u)
		{
			horizontal_distance = (uint16_t)(OBJECT(boss_object)->x - OBJECT(object)->x);
			direction = horizontal_distance;
			probe_tile_number_8_15 = direction;
			if ((int16_t)horizontal_distance < 0)
				horizontal_distance = (uint16_t)(0u - horizontal_distance);
			if (horizontal_distance < wait)
			{
				wait = horizontal_distance;
				*p_nearest_boss_x = direction;
			}
		}
		boss_slot_remaining = *p_count - 1u;
		*p_count = boss_slot_remaining;
	} while (boss_slot_remaining != 0xFFFFu);
	x_speed = 0x100u;
	*p_count = (*p_count & ~0xFFu) | 0x40u;
	if ((int16_t)*p_nearest_boss_x < 0)
	{
		x_speed = (uint16_t)(0u - x_speed);
		*p_count = (*p_count & ~0xFFu) | (uint8_t)(0u - *p_count);
	}
	if ((uint8_t)wait == 0u)
		wait = (wait & ~0xFFu) | (uint8_t)(wait + 1u);
	OBJECT(object)->wait = wait;
	OBJECT(object)->x_speed = x_speed;
	OBJECT(object)->angle = *p_count;
	OBJECT(object + 0x80u)->angle = *p_count;
	OBJECT(object + 0x100u)->angle = *p_count;
	OBJECT(object + 0x180u)->angle = *p_count;
	nearby_player = boss_list_pointer;
	script_arguments = boss_object;
	probe_x_8_15 = *p_count;
	probe_y_0_15 = wait;
	second_probe_x_0_15 = x_speed;
	ground_distance_0_7 = *p_nearest_boss_x;
	*p_direction = (*p_direction & 0xFFFF0000u) | direction;
}

/* Once animation flag 4 is set, sets draw order 0x20 on the four objects, gives the second object the
   rider's y with an upward speed of 0x240, clears animation flag 4, sets the target y in the rider's
   link and advances the step. */
void activate_boss_walk_state(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->draw_order = 0x20u;
		OBJECT(object + 0x80u)->draw_order = 0x20u;
		OBJECT(object + 0x100u)->draw_order = 0x20u;
		OBJECT(object + 0x180u)->draw_order = 0x20u;
		OBJECT(object + 0x80u)->y_fixed = OBJECT(object)->y_fixed;
		OBJECT(object + 0x80u)->link &= 0xFFFF0000u;
		OBJECT(object + 0x80u)->link &= 0xFFFFu;
		OBJECT(object + 0x80u)->y_acceleration = -0x40;
		OBJECT(object + 0x80u)->y_speed = 0x240;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object + 0x100u)->animation_flags &= ~4u;
		OBJECT(object + 0x180u)->animation_flags &= ~4u;
		OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFu) | 0x640000u;
		OBJECT(object)->step++;
	}
}

/* Moves the rider right by 2 pixels per frame while its second object falls under acceleration to set
   the rider's y; when the fall reaches the target y in the rider's link it ends the fall, sets the
   rider's x speed 0x200 and y speed -0x400, clears animation flag 4 and advances the step. */
uint32_t advance_rider_frame(uint32_t rider)
{
	uint32_t y = 0;
	uint32_t x_fixed_accumulated = 0, link_accumulated = 0;

	x_fixed_accumulated = OBJECT(rider)->x_fixed + 0x20000u;
	OBJECT(rider)->x_fraction = x_fixed_accumulated;
	OBJECT(rider)->x = x_fixed_accumulated >> 16;
	OBJECT(rider + 0x80u)->y -= 4u;
	OBJECT(rider + 0x80u)->y_speed += OBJECT(rider + 0x80u)->y_acceleration;
	y = (uint32_t)OBJECT(rider + 0x80u)->y_speed << 8;
	link_accumulated = OBJECT(rider + 0x80u)->link + y;
	OBJECT(rider + 0x80u)->link = (OBJECT(rider + 0x80u)->link & 0xFFFF0000u) | (link_accumulated & 0xFFFFu);
	OBJECT(rider + 0x80u)->link = (OBJECT(rider + 0x80u)->link & 0xFFFFu) | ((link_accumulated >> 16 & 0xFFFFu) << 16u);
	if ((int32_t)link_accumulated < 0)
	{
		OBJECT(rider + 0x80u)->link &= 0xFFFF0000u;
		OBJECT(rider + 0x80u)->link &= 0xFFFFu;
	}
	y = (y & ~0xFFFFu) | OBJECT(rider + 0x80u)->y;
	y = (y & ~0xFFFFu) | (uint16_t)(y + (uint16_t)(OBJECT(rider + 0x80u)->link >> 16u));
	OBJECT(rider)->y = y;
	y = (y & ~0xFFFFu) | (uint16_t)(OBJECT(rider)->link >> 16u);
	if (OBJECT(rider + 0x80u)->y <= (uint16_t)y)
	{
		OBJECT(rider)->y = y;
		OBJECT(rider + 0x80u)->y_acceleration = 0;
		OBJECT(rider + 0x80u)->y_speed = 0;
		OBJECT(rider + 0x80u)->link &= 0xFFFF0000u;
		OBJECT(rider + 0x80u)->link &= 0xFFFFu;
		OBJECT(rider + 0x80u)->y_fraction = 0u;
		OBJECT(rider + 0x80u)->y = 0u;
		OBJECT(rider)->x_speed = 0x200;
		OBJECT(rider)->y_speed = -0x400;
		OBJECT(rider)->animation_flags &= ~4u;
		OBJECT(rider + 0x80u)->animation_flags &= ~4u;
		OBJECT(rider + 0x100u)->animation_flags &= ~4u;
		OBJECT(rider + 0x180u)->animation_flags &= ~4u;
		OBJECT(rider)->step++;
	}
	probe_x_8_15 = y;
	return y;
}

/* Stops the rider's movement when the active flag is set, clears the flag on all four sprite layers, and
   increments the frame counter. */
void stop_rider_movement(uint32_t rider)
{
	if ((OBJECT(rider)->animation_flags & 4u) != 0u)
	{
		OBJECT(rider)->x_speed = 0;
		OBJECT(rider)->y_speed = 0;
		OBJECT(rider)->animation_flags &= ~4u;
		OBJECT(rider + 0x80u)->animation_flags &= ~4u;
		OBJECT(rider + 0x100u)->animation_flags &= ~4u;
		OBJECT(rider + 0x180u)->animation_flags &= ~4u;
		OBJECT(rider)->combat |= 0x40u;
		OBJECT(rider)->step++;
	}
}

/* Launches the rider into a jump, setting the jump state, facing direction based on travel, and sprite
   animation frames. */
void start_rider_jump(uint32_t rider)
{
	uint8_t angle = 0;

	if ((OBJECT(rider)->animation_flags & 4u) == 0u)
		return;
	OBJECT(rider)->link = (OBJECT(rider)->link & 0xFFFFFF00u) | 0x1u;
	OBJECT(rider)->wait = TABLE8(rider_motion_records_71, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
	angle = 0x40u;
	if (OBJECT(rider)->x >= 0x100u)
		angle = (uint8_t)(0u - angle);
	OBJECT(rider)->angle = angle;
	OBJECT(rider + 0x80u)->angle = angle;
	OBJECT(rider + 0x100u)->angle = angle;
	OBJECT(rider + 0x180u)->angle = angle;
	OBJECT(rider)->action = 5u;
	OBJECT(rider)->step = 0u;
	OBJECT(rider)->animation = 6u;
	OBJECT(rider)->animation_flags = 0u;
	OBJECT(rider)->contact_mask &= 0xDFu;
	OBJECT(rider)->contact_mask |= 0x10u;
}

/* Scans the four boss objects for an active one whose x is up to 0x20 pixels left of the rider's x plus
   8; clears the rider's combat flag 0x40 when one is found and sets it when none is. */
uint32_t find_nearby_rider(uint32_t rider)
{
	uint16_t horizontal_distance = 0;
	uint32_t candidate_rider_object = 0, candidate_table_base = 0, count = 0;
	uint16_t candidate_rider_x = 0, rider_x_with_offset = 0, remaining_candidates = 0;

	candidate_table_base = boss_objects_ADDRESS;
	count = 3u;
	for (;;)
	{
		candidate_rider_object = BOSS_OBJECT_POINTER(candidate_table_base);
		candidate_table_base += 4u;
		if (OBJECT(candidate_rider_object)->kind == 0xEAu && OBJECT(candidate_rider_object)->flags != 0u)
		{
			candidate_rider_x = OBJECT(candidate_rider_object)->x;
			rider_x_with_offset = OBJECT(rider)->x + 8u;
			horizontal_distance = (uint16_t)(rider_x_with_offset - candidate_rider_x);
			probe_y_0_15 = horizontal_distance;
			if (candidate_rider_x <= rider_x_with_offset && horizontal_distance < 0x20u)
				break;
		}
		remaining_candidates = count - 1u;
		count = remaining_candidates;
		if (remaining_candidates == 0xFFFFu)
		{
			OBJECT(rider)->combat |= 0x40u;
			nearby_player = candidate_table_base;
			script_arguments = candidate_rider_object;
			probe_x_8_15 = count;
			return count;
		}
	}
	OBJECT(rider)->combat &= 0xBFu;
	nearby_player = candidate_table_base;
	script_arguments = candidate_rider_object;
	probe_x_8_15 = count;
	return count;
}

/* Sets the active flag on the rider's sub-objects, spawns its follow-up group, and resets its
   animations. */
void activate_rider_group(uint32_t *p_direction_byte, uint32_t *p_speed_byte, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_object_slot)
{
	uint32_t horse_rider = 0, ignored = 0;

	if (OBJECT(nearby_player)->flags == 0u)
		return;
	horse_rider = nearby_player;
	OBJECT(nearby_player)->flags |= 0x80u;
	OBJECT(nearby_player + 0x80u)->flags |= 0x80u;
	OBJECT(nearby_player + 0x100u)->flags |= 0x80u;
	OBJECT(nearby_player + 0x180u)->flags |= 0x80u;
	OBJECT(nearby_player + 0x200u)->flags |= 0x80u;
	OBJECT(nearby_player + 0x280u)->flags |= 0x80u;
	horse_rider_spawn_followup_group(horse_rider, p_direction_byte, p_speed_byte, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot, &ignored);
	horse_rider_reset_animations(horse_rider);
}

/* Decrements the enemy's timer byte, and when it reaches one, increments a counter and a global tally. */
void decrement_enemy_timer(uint32_t enemy)
{
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(enemy)->delay_byte;
	OBJECT(enemy)->delay_byte = delay_byte - 1u;
	if (delay_byte == 1u)
	{
		OBJECT(enemy)->step++;
		scene_step++;
	}
}

/* Empty handler for an enemy type that does nothing each frame. */
void skip_rider_state_step(void)
{
}

/* Updates the rider enemy's map direction then dispatches on its state to set walk direction, check
   ground landing, check platform snap, or force idle. */
void update_rider_enemy_state(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_walk_speed, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	x_position |= probe_x_8_15 & 0xFF00u;
	*p_walk_speed = (*p_walk_speed & ~0xFFFFu) | (probe_y_0_15 & 0xFFFFu);
	set_rider_part_priorities_from_map(x_position, *p_walk_speed, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
	switch (OBJECT(enemy)->step)
	{
	case 0:
		*p_walk_speed = set_enemy_walk_direction(enemy);
		return;
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_walk_speed = (*p_walk_speed & ~0xFFFFu) | (probe_y_0_15 & 0xFFFFu);
		check_enemy_ground_landing(x_position, *p_walk_speed, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_walk_speed = (*p_walk_speed & ~0xFFFFu) | (probe_y_0_15 & 0xFFFFu);
		check_enemy_platform_snap(x_position, *p_walk_speed, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		return;
	case 3:
		refill_health_and_return_to_idle(enemy);
		return;
	}
}

/* Sets the enemy leaping sideways: clears combat flags 0xC0, advances its step, sets animation 0xE, x
   speed 0x180 (negative, with mirrored cleared, when its x is 0x100 or more) and y speed 0x600 with
   acceleration -0x40. */
uint32_t set_enemy_walk_direction(uint32_t enemy)
{
	uint16_t x_speed = 0;
	uint32_t mirrored = 0;

	OBJECT(enemy)->combat &= 0x3Fu;
	OBJECT(enemy)->step++;
	OBJECT(enemy)->animation = 0xEu;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	mirrored = 1u;
	x_speed = 0x180u;
	if (OBJECT(enemy)->x >= 0x100u)
	{
		x_speed = (uint16_t)(0u - x_speed);
		mirrored = (uint8_t)(mirrored - 1u);
	}
	OBJECT(enemy)->x_speed = x_speed;
	OBJECT(enemy)->mirrored = mirrored;
	OBJECT(enemy)->y_speed = 0x600;
	OBJECT(enemy)->y_acceleration = -0x40;
	probe_x_8_15 = x_speed;
	probe_y_0_15 = mirrored;
	return mirrored;
}

/* Stops the enemy at the screen edge, then checks ground collision when falling and lands the enemy on
   the surface. */
void check_enemy_ground_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;
	uint32_t ground_found = 0, ignored = 0;
	uint32_t y_position_2 = 0;

	stop_enemy_at_screen_edge(enemy);
	if ((uint16_t)OBJECT(enemy)->y_speed == 0u)
	{
		OBJECT(enemy)->animation_flags &= ~4u;
		OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
		OBJECT(enemy + 0x100u)->animation_flags &= ~4u;
		OBJECT(enemy + 0x180u)->animation_flags &= ~4u;
		OBJECT(enemy + 0x200u)->animation_flags &= ~4u;
	}
	else if (OBJECT(enemy)->y_speed < 0)
	{
		limit_object_fall_speed(enemy);
		tile_line = x_position;
		fetch_x_offset_0_7 = tile_line;
		y_position_2 = (uint16_t)(y_position + 0x10u);
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &tile_line, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found && (probe_tile_kind_0_15 & 0x800u) == 0u)
		{
			*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(enemy)->y += *p_collision_distance;
			OBJECT(enemy)->step++;
			OBJECT(enemy)->y_speed = 0x300;
			OBJECT(enemy)->y_acceleration = -0x40;
			OBJECT(enemy)->animation_flags &= ~4u;
			OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
			OBJECT(enemy + 0x100u)->animation_flags &= ~4u;
			OBJECT(enemy + 0x180u)->animation_flags &= ~4u;
			OBJECT(enemy + 0x200u)->animation_flags &= ~4u;
		}
	}
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (tile_line & 0xFFFFu);
}

/* Checks the falling enemy's collision with the platform below and snaps the enemy onto it, clearing all
   velocities. */
void check_enemy_platform_snap(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;
	uint32_t ground_found = 0, ignored = 0;
	uint32_t y_position_2 = 0;

	if (OBJECT(enemy)->y_speed < 0)
	{
		limit_object_fall_speed(enemy);
		tile_line = x_position;
		fetch_x_offset_0_7 = tile_line;
		y_position_2 = (uint16_t)(y_position + 0x10u);
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &tile_line, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found && (probe_tile_kind_0_15 & 0x800u) == 0u)
		{
			*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(enemy)->y += *p_collision_distance;
			OBJECT(enemy)->y += 0x10u;
			OBJECT(enemy)->step++;
			clear_object_velocities(enemy);
			OBJECT(enemy)->animation_flags &= ~4u;
			OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
			OBJECT(enemy + 0x100u)->animation_flags &= ~4u;
			OBJECT(enemy + 0x180u)->animation_flags &= ~4u;
			OBJECT(enemy + 0x200u)->animation_flags &= ~4u;
		}
	}
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (tile_line & 0xFFFFu);
}

/* Once animation flag 4 is set, refills the object's health from start_health, sets combat flag 0x40 and
   state 2, clears boss_death_cleanup and boss_defeated, and returns it to action 1 at step 0. */
void refill_health_and_return_to_idle(uint32_t player)
{
	if ((OBJECT(player)->animation_flags & 4u) == 0u)
		return;
	OBJECT(player)->combat |= 0x40u;
	OBJECT(player)->state = 2u;
	OBJECT(player)->health = OBJECT(player)->start_health;
	OBJECT(player + 0x80u)->link = (OBJECT(player + 0x80u)->link & 0xFFFFFF00u) | 0x1u;
	boss_death_cleanup = 0u;
	boss_defeated = 0u;
	reset_player_to_idle(player);
}

/* Stops the enemy's horizontal movement when it reaches the edge of the screen on either side. */
void stop_enemy_at_screen_edge(uint32_t enemy)
{
	if (X_BETWEEN(OBJECT(enemy)->x, PAST_LEFT(0x70), PAST_LEFT(-0x10)))
	{
		if (OBJECT(enemy)->x_speed >= 0)
			return;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		return;
	}
	if (X_BETWEEN(OBJECT(enemy)->x, PAST_LEFT(0x70), PAST_RIGHT(-0x10)) || OBJECT(enemy)->x_speed < 0)
		return;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
}

/* Checks whether the object is within the proximity box of any of the four players' objects, leaving the
   first one found in nearby_player; returns whether one is close. */
uint32_t check_screen_proximity_four(uint32_t object)
{
	uint32_t within_screen_distance = 0;
	uint32_t other_object = 0;

	nearby_player = SPRITE_RAM + 0x1C80u;
	other_object = SPRITE_RAM + 0x1C80u;
	within_screen_distance = check_object_screen_proximity(object, other_object);
	if (within_screen_distance == 0u)
	{
		nearby_player = SPRITE_RAM + 0x1F80u;
		other_object = SPRITE_RAM + 0x1F80u;
		within_screen_distance = check_object_screen_proximity(object, other_object);
		if (within_screen_distance == 0u)
		{
			nearby_player = SPRITE_RAM + 0x2280u;
			other_object = SPRITE_RAM + 0x2280u;
			within_screen_distance = check_object_screen_proximity(object, other_object);
			if (within_screen_distance == 0u)
			{
				nearby_player = SPRITE_RAM + 0x2580u;
				other_object = SPRITE_RAM + 0x2580u;
				return check_object_screen_proximity(object, other_object);
			}
		}
	}
	return within_screen_distance;
}

/* Checks whether one object is within a small screen-distance of another by comparing their screen
   coordinates, returning whether it is close. */
uint32_t check_object_screen_proximity(uint32_t object, uint32_t other_object)
{
	uint32_t within_screen_distance = 0;
	uint16_t screen_distance = 0;

	screen_distance = (uint16_t)(OBJECT(object)->y - OBJECT(other_object)->y + 0x28u);
	within_screen_distance = screen_distance < 0x51u;
	if (screen_distance < 0x51u)
	{
		screen_distance = (uint16_t)(OBJECT(object)->x - OBJECT(other_object)->x + 0x28u);
		within_screen_distance = screen_distance < 0x51u;
	}
	probe_x_8_15 = screen_distance;
	return within_screen_distance;
}

/* Scans the sprite RAM objects from 10,368 up to 14,464 for an active one within 0x38 pixels of the
   object's box position; returns carry set with it in nearby_player and sets the high byte of the
   object's link to 1 when the one found has y not less than the box y, else 0. */
uint32_t find_nearby_sprite_slot(uint32_t object)
{
	uint32_t carry = 0;
	uint16_t x_distance = 0, y_distance = 0;
	uint32_t object_2 = 0;

	object_2 = SPRITE_RAM + 0x2880u;
	for (;;)
	{
		if (OBJECT(object_2)->flags != 0u)
		{
			x_distance = (uint16_t)(OBJECT(object_2)->x - OBJECT(object)->box_x + 0x38u);
			probe_x_8_15 = x_distance;
			if (x_distance < 0x70u)
			{
				y_distance = (uint16_t)(OBJECT(object_2)->y - OBJECT(object)->box_y + 0x38u);
				probe_y_0_15 = y_distance;
				if (y_distance < 0x70u)
					break;
			}
		}
		object_2 += 0x80u;
		carry = object_2 < SPRITE_RAM + 0x3880u;
		if (object_2 >= SPRITE_RAM + 0x3880u)
		{
			nearby_player = object_2;
			return carry;
		}
	}
	OBJECT(object)->link &= 0xFFFFFFu;
	if (y_distance >= 0x38u)
		OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFFu) | (((uint8_t)(OBJECT(object)->link >> 24u) + 1u & 0xFFu) << 24u);
	carry = 1u;
	nearby_player = object_2;
	return carry;
}

/* Updates the mounted enemy's map animations then dispatches its sub-state to check ground ahead or run
   the idle state machine. */
void mounted_ground_walk_handler(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(*p_x_position, y_position, *p_tile_number, enemy, p_collision_tile, p_y_distance, p_y_position, &ignored, p_target_slot);
		switch (OBJECT(enemy)->step)
		{
		case 0:
			*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			check_ground_ahead_for_flip_enemy(*p_x_position, y_position, *p_tile_number, enemy, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
			break;
		case 1:
			mounted_idle_state_dispatch(enemy, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_y_position);
			break;
		}
	}
}

/* Checks for ground ahead of an enemy, flips the enemy's facing direction when no ground is found or
   advances its position and animation counter when ground exists. */
void check_ground_ahead_for_flip_enemy(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t target_x_position = 0, y_position_2 = 0;

	target_x_position = x_position;
	fetch_x_offset_0_7 = target_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &target_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		enemy_set_flip_direction(enemy);
	else
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->sub_step = 0u;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->y += *p_y_distance;
		OBJECT(enemy)->animation = 0xAu;
		OBJECT(enemy)->animation_flags = 0u;
	}
	*p_target_x_position = (*p_target_x_position & 0xFFFF0000u) | (target_x_position & 0xFFFFu);
}

/* Dispatches the mounted enemy's idle state by reading its state byte, calling the appropriate reset,
   shoot, window-facing, or hurt handler. */
void mounted_idle_state_dispatch(uint32_t enemy, uint32_t *p_player_x, uint32_t *p_tile_number, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_direction)
{
	uint16_t sub_step_index = 0;

	sub_step_index = (uint16_t)((uint32_t)(int8_t)OBJECT(enemy)->sub_step << 2);
	switch (sub_step_index)
	{
	case 0:
		reset_sprite_after_rank_change(enemy);
		break;
	case 4:
		mounted_shoot_advance(sub_step_index, enemy, p_player_x, p_tile_number, p_tile_line, p_y_distance, p_direction);
		break;
	case 8:
		update_group_window_facing_on_tick(enemy, p_y_distance, p_direction);
		break;
	case 12:
		tick_mounted_shoot_anim(enemy);
		break;
	case 16:
		handle_sprite_state_transitions(enemy);
		break;
	case 20:
		end_mounted_state_after_animation(enemy);
		break;
	case 24:
		enemy_clear_hurt_state(enemy);
		break;
	case 28:
		mounted_aim_step(sub_step_index, enemy, p_player_x, p_tile_number, p_tile_line, p_y_distance, p_direction);
		break;
	case 32:
		set_group_window_facing_state(enemy, p_y_distance, p_direction);
		break;
	}
}

/* First step of the mounted enemy's idle machine: points the object's table at its data, clears the high
   byte of its terrain flags, loads its action timer from a difficulty-based table and advances its
   substep. */
void reset_sprite_after_rank_change(uint32_t object)
{
	OBJECT(object)->table = mounted_shoot_start_other_kind_part_record_ADDRESS;
	OBJECT(object)->terrain_flags &= 0xFFu;
	OBJECT(object)->action_time_byte = TABLE8(rank_pairs_01595c, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
	OBJECT(object)->sub_step++;
}

/* Counts down the mounted enemy's shoot timer and on expiry advances its shooting animation, or resets
   the frame if the sprite is gone. */
void mounted_shoot_advance(uint32_t flags, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint8_t angle = 0;
	uint32_t object = 0;
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(enemy)->action_time_byte;
	OBJECT(enemy)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte != 1u)
		return;
	OBJECT(enemy)->sub_step++;
	update_nearest_player(enemy, p_x_position, p_y_position, p_speed_flag, p_speed_x, p_speed_y, &flags, &object);
	if (OBJECT(object)->mode == 0u)
	{
		OBJECT(enemy)->sub_step = 0u;
		return;
	}
	angle = (uint8_t)((OBJECT(enemy)->angle & 0x80u) + 0x40u);
	OBJECT(enemy)->angle = angle;
	OBJECT(enemy + 0x80u)->angle = angle;
	OBJECT(enemy + 0x100u)->angle = angle;
	OBJECT(enemy)->animation = 0x19u;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->action_time_byte = 0x10u;
}

/* Decrements the group's window timer and when it reaches one, looks up the sprite facing toward the
   target and either clears the window counter or enters the window-facing state. */
void update_group_window_facing_on_tick(uint32_t group_object, uint32_t *p_speed, uint32_t *p_direction_result)
{
	uint32_t ignored_2 = 0, inside_window = 0;
	uint8_t aim_angle = 0;
	uint32_t ignored = 0, sprite_object = 0, target_object = 0;
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(group_object)->action_time_byte;
	OBJECT(group_object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
	{
		sprite_object = group_object;
		get_nearest_player_object(sprite_object, &ignored, &target_object, &ignored_2);
		compute_sprite_facing_from_offset(group_object, sprite_object, target_object, p_speed, p_direction_result, &ignored);
		check_group_in_window(group_object, p_direction_result, &ignored, &inside_window);
		if (inside_window == 0u)
			OBJECT(group_object)->sub_step = 0u;
		else
		{
			OBJECT(group_object)->sub_step++;
			aim_angle = OBJECT(group_object)->aim_angle;
			OBJECT(group_object)->angle = aim_angle;
			OBJECT(group_object + 0x80u)->angle = aim_angle;
			OBJECT(group_object + 0x100u)->angle = aim_angle;
			OBJECT(group_object)->animation = 0x19u;
			OBJECT(group_object)->animation_flags = 0u;
		}
	}
}

/* Runs advance_mounted_shoot_timer for the object. */
void tick_mounted_shoot_anim(uint32_t object)
{
	advance_mounted_shoot_timer(object);
}

/* Consumes the object's script flags: flag 2 sets substep 6 with animation 0xA; flag 1 clears animation
   flag 4 on its three objects, then sets substep 7 with a difficulty-based timer when flag 0x10 was set,
   otherwise advances substep. */
void handle_sprite_state_transitions(uint32_t object)
{
	uint8_t script_flags_at_bit_2 = 0, script_flags_at_bit = 0, script_flags_at_bit_16 = 0;

	script_flags_at_bit_2 = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = script_flags_at_bit_2 & ~2u;
	if ((script_flags_at_bit_2 & 2u) != 0u)
	{
		OBJECT(object)->sub_step = 6u;
		OBJECT(object)->animation = 0xAu;
		OBJECT(object)->animation_flags = 0u;
		return;
	}
	script_flags_at_bit = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = script_flags_at_bit & ~1u;
	if ((script_flags_at_bit & 1u) == 0u)
		return;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	script_flags_at_bit_16 = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = script_flags_at_bit_16 & 0xEFu;
	if ((script_flags_at_bit_16 & 0x10u) != 0u)
	{
		OBJECT(object)->sub_step = 7u;
		OBJECT(object)->action_time_byte = TABLE8(rank_pairs_01595c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(object)->sub_step++;
}

/* When the object's animation flag 4 is set, sets its substep to 6 with animation 0xA. */
void end_mounted_state_after_animation(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->sub_step = 6u;
		OBJECT(object)->animation = 0xAu;
		OBJECT(object)->animation_flags = 0u;
	}
}

/* When the object's animation flag 4 is set, resets its substep to 0. */
void enemy_clear_hurt_state(uint32_t enemy)
{
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
		OBJECT(enemy)->sub_step = 0u;
}

/* Counts down the mounted enemy's action timer and on expiry advances its substep, computing the sprite
   speeds; if the target object's mode is 0 it sets substep 6 with animation 0xA instead. */
void mounted_aim_step(uint32_t flags, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t object = 0;
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(enemy)->action_time_byte;
	OBJECT(enemy)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte != 1u)
		return;
	OBJECT(enemy)->sub_step++;
	update_nearest_player(enemy, p_x_position, p_y_position, p_speed_flag, p_speed_x, p_speed_y, &flags, &object);
	if (OBJECT(object)->mode == 0u)
	{
		OBJECT(enemy)->sub_step = 6u;
		OBJECT(enemy)->animation = 0xAu;
		OBJECT(enemy)->animation_flags = 0u;
		return;
	}
}

/* Looks up the sprite facing toward the target; when the group is outside the window it sets substep 6
   with animation 0xA, otherwise it copies the aim angle to its three objects, sets animation 0x19 and
   substep 3. */
void set_group_window_facing_state(uint32_t group_object, uint32_t *p_speed, uint32_t *p_direction_result)
{
	uint32_t ignored_2 = 0, inside_window = 0;
	uint8_t aim_angle = 0;
	uint32_t enemy_object = 0, graphic_entry = 0, ignored = 0;

	enemy_object = group_object;
	get_nearest_player_object(enemy_object, &ignored, &graphic_entry, &ignored_2);
	compute_sprite_facing_from_offset(group_object, enemy_object, graphic_entry, p_speed, p_direction_result, &ignored);
	check_group_in_window(group_object, p_direction_result, &ignored, &inside_window);
	if (inside_window == 0u)
	{
		OBJECT(group_object)->sub_step = 6u;
		OBJECT(group_object)->animation = 0xAu;
		OBJECT(group_object)->animation_flags = 0u;
		return;
	}
	aim_angle = OBJECT(group_object)->aim_angle;
	OBJECT(group_object)->angle = aim_angle;
	OBJECT(group_object + 0x80u)->angle = aim_angle;
	OBJECT(group_object + 0x100u)->angle = aim_angle;
	OBJECT(group_object)->animation = 0x19u;
	OBJECT(group_object)->animation_flags = 0u;
	OBJECT(group_object)->sub_step = 3u;
}

/* Checks whether the mounted enemy has transitioned and dispatches to the platform snap, active step, or
   spawn init handler based on its state byte. */
void update_mounted_state(uint32_t mounted_enemy, uint32_t *p_x_position, uint32_t *p_tile_line, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(mounted_enemy, left_caller);
	if (left_caller == 0u)
	{
		switch (OBJECT(mounted_enemy)->step)
		{
		case 0:
			mounted_platform_snap_handler(*p_x_position, *p_tile_line, mounted_enemy, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
			break;
		case 1:
			mounted_step_active_state(mounted_enemy, p_x_position, p_tile_line, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
			break;
		case 2:
			mounted_init_spawn_state(*p_x_position, *p_tile_line, mounted_enemy, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
			break;
		}
	}
}

/* Refreshes sprite visibility, advances the enemy's sub-state, resets its state and animation fields,
   then checks for a ground platform to snap onto. */
void mounted_platform_snap_handler(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	refresh_object_layer_flag(enemy);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	OBJECT(enemy)->step++;
	OBJECT(enemy)->sub_step = 0u;
	OBJECT(enemy)->animation = 0x18u;
	OBJECT(enemy)->animation_flags = 0u;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	mounted_check_ground_platform(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Checks the sprite collision under the mounted enemy; on tile kind 0xB or 0xC it sets the enemy's
   contact mask and draw order (8 or 0x20) on its three objects and moves it by the platform's own
   movement so it rides along. */
void mounted_check_ground_platform(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_adjusted_x, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t adjusted_x = 0, y_position_2 = 0;
	uint32_t fixed_point_x = 0, fixed_point_y = 0;

	adjusted_x = x_position;
	fetch_x_offset_0_7 = adjusted_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_tile_line, p_y_distance, &adjusted_x, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_line;
	if (ground_found)
	{
		if ((uint8_t)probe_tile_kind_0_15 == 0xBu)
		{
			OBJECT(enemy)->contact_mask &= 0xCFu;
			OBJECT(enemy)->contact_mask |= 0x20u;
			OBJECT(enemy)->draw_order = 8u;
			OBJECT(enemy + 0x80u)->draw_order = 8u;
			OBJECT(enemy + 0x100u)->draw_order = 8u;
			fixed_point_x = OBJECT(enemy)->x_fixed + ((uint32_t)(int16_t)mem_read16(*p_target_slot + 0x40u) << 8);
			OBJECT(enemy)->x_fraction = fixed_point_x;
			OBJECT(enemy)->x = fixed_point_x >> 16;
			fixed_point_y = OBJECT(enemy)->y_fixed + ((uint32_t)(int16_t)mem_read16(*p_target_slot + 0x42u) << 8);
			OBJECT(enemy)->y_fraction = fixed_point_y;
			OBJECT(enemy)->y = fixed_point_y >> 16;
		}
		else if ((uint8_t)probe_tile_kind_0_15 == 0xCu)
		{
			OBJECT(enemy)->contact_mask &= 0xCFu;
			OBJECT(enemy)->contact_mask |= 0x10u;
			OBJECT(enemy)->draw_order = 0x20u;
			OBJECT(enemy + 0x80u)->draw_order = 0x20u;
			OBJECT(enemy + 0x100u)->draw_order = 0x20u;
			fixed_point_x = OBJECT(enemy)->x_fixed + ((uint32_t)(int16_t)mem_read16(*p_target_slot + 0x40u) << 8);
			OBJECT(enemy)->x_fraction = fixed_point_x;
			OBJECT(enemy)->x = fixed_point_x >> 16;
			fixed_point_y = OBJECT(enemy)->y_fixed + ((uint32_t)(int16_t)mem_read16(*p_target_slot + 0x42u) << 8);
			OBJECT(enemy)->y_fraction = fixed_point_y;
			OBJECT(enemy)->y = fixed_point_y >> 16;
		}
	}
	*p_adjusted_x = (*p_adjusted_x & 0xFFFF0000u) | (adjusted_x & 0xFFFFu);
}

/* Checks the ground platform, then dispatches the mounted enemy's active sub-state (shoot, walk, hurt,
   or facing) and returns the adjusted x position. */
void mounted_step_active_state(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_adjusted_x, uint32_t *p_target_slot)
{
	uint16_t sub_step_index = 0, y_position = 0;
	uint32_t adjusted_x_position = 0;

	*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	mounted_check_ground_platform(*p_x_position, y_position, *p_y_position, enemy, p_tile_line, p_y_distance, &adjusted_x_position, p_target_slot);
	sub_step_index = (uint16_t)((uint32_t)(int8_t)OBJECT(enemy)->sub_step << 2);
	switch (sub_step_index)
	{
	case 0:
		adjusted_x_position = enter_mounted_shoot_state(adjusted_x_position, enemy);
		break;
	case 4:
		mounted_walk_cycle(sub_step_index, enemy, p_x_position, p_y_position, p_tile_line, p_y_distance, &adjusted_x_position);
		break;
	case 8:
		mounted_walk_step(enemy, p_y_distance, &adjusted_x_position);
		break;
	case 12:
		advance_shoot_timer(enemy);
		break;
	case 16:
		consume_mounted_script_flags(enemy);
		break;
	case 20:
		enemy_force_hurt_state(enemy);
		break;
	case 24:
		restart_mounted_enemy_at_step_two(enemy);
		break;
	}
	*p_adjusted_x = (*p_adjusted_x & 0xFFFF0000u) | (adjusted_x_position & 0xFFFFu);
}

/* Checks the platform under the spawning mounted enemy, loads its action timer from a difficulty-based
   table, sets step 1 and substep 1 and clears its wait timer. */
void mounted_init_spawn_state(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_adjusted_x, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	mounted_check_ground_platform(x_position, y_position, tile_number, enemy, p_tile_line, p_y_distance, p_adjusted_x, p_target_slot);
	OBJECT(enemy)->action_time_byte = TABLE8(rank_pairs_01595c, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
	OBJECT(enemy)->step = 1u;
	OBJECT(enemy)->sub_step = 1u;
	OBJECT(enemy)->wait = 0u;
}

/* When the object is in the shoot window, enters the mounted-shooting state by selecting the animation
   table and clearing the shooting flag. */
uint32_t enter_mounted_shoot_state(uint32_t x_position, uint32_t object)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0;

	check_group_in_window(object, &x_position, &ignored, &inside_window);
	if (inside_window == 0u)
		return x_position;
	if (second_loop != 0u || stage_number != 0u || layer_a_progress > 0x600u)
	{
		OBJECT(object)->table = mounted_shoot_start_kind_6_part_record_ADDRESS;
		if ((OBJECT(object)->flags & 0x20u) != 0u)
			OBJECT(object)->table = mounted_shoot_start_sprite_flag_part_record_ADDRESS;
	}
	else
		OBJECT(object)->table = mounted_shoot_start_first_stage_early_part_record_ADDRESS;
	OBJECT(object)->terrain_flags &= 0xFFu;
	OBJECT(object)->action_time_byte = TABLE8(rank_pairs_01595c, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
	OBJECT(object)->wait = 0u;
	OBJECT(object)->sub_step++;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	return x_position;
}

/* Once the object's wait timer has run out, decrements its action timer and computes the sprite speeds;
   advances substep, or returns it to step 2 at substep 0 when the target object's mode is 0. */
void mounted_walk_cycle(uint32_t flags, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t object = 0;
	uint8_t wait = 0;

	if (OBJECT(enemy)->wait == 0u)
	{
		OBJECT(enemy)->action_time_byte--;
		update_nearest_player(enemy, p_x_position, p_y_position, p_speed_flag, p_speed_x, p_speed_y, &flags, &object);
		if (OBJECT(object)->mode == 0u)
			restart_mounted_enemy_at_step_two(enemy);
		else
			OBJECT(enemy)->sub_step++;
	}
	else
	{
		wait = OBJECT(enemy)->wait;
		OBJECT(enemy)->wait = wait - 1u;
		if (wait == 1u)
		{
			OBJECT(enemy)->action_time_byte--;
			update_nearest_player(enemy, p_x_position, p_y_position, p_speed_flag, p_speed_x, p_speed_y, &flags, &object);
			if (OBJECT(object)->mode == 0u)
				restart_mounted_enemy_at_step_two(enemy);
			else
				OBJECT(enemy)->sub_step++;
		}
	}
}

/* Aims the three objects at the sprite facing with animation 0x19 and counts down the action timer:
   while it is above 1 it steps substep back; then, if the group is outside the shoot window it returns
   to step 2, otherwise it advances substep. */
void mounted_walk_step(uint32_t enemy, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t ignored_2 = 0, inside_window = 0;
	uint8_t aim_angle = 0;
	uint32_t enemy_object = 0, ignored = 0, sprite_offset = 0;
	uint8_t action_time_byte = 0;

	enemy_object = enemy;
	get_nearest_player_object(enemy_object, &ignored, &sprite_offset, &ignored_2);
	compute_sprite_facing_from_offset(enemy, enemy_object, sprite_offset, p_angle_x, p_angle_y, &ignored);
	aim_angle = OBJECT(enemy)->aim_angle;
	OBJECT(enemy)->angle = aim_angle;
	OBJECT(enemy + 0x80u)->angle = aim_angle;
	OBJECT(enemy + 0x100u)->angle = aim_angle;
	OBJECT(enemy)->animation = 0x19u;
	OBJECT(enemy)->animation_flags = 0u;
	action_time_byte = OBJECT(enemy)->action_time_byte;
	OBJECT(enemy)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte > 1u)
		OBJECT(enemy)->sub_step--;
	else
	{
		check_group_in_window(enemy, p_angle_y, &ignored, &inside_window);
		if (inside_window == 0u)
			restart_mounted_enemy_at_step_two(enemy);
		else
			OBJECT(enemy)->sub_step++;
	}
}

/* Runs advance_mounted_shoot_timer for the object. */
void advance_shoot_timer(uint32_t object)
{
	advance_mounted_shoot_timer(object);
}

/* Consumes the object's script flags: flag 2 sets substep 6; flag 1 clears animation flag 4 on its three
   objects, then sets substep 1 with a wait of 0x10 and a difficulty-based timer when flag 0x10 was set,
   otherwise advances substep. */
void consume_mounted_script_flags(uint32_t enemy)
{
	uint8_t script_flags_at_bit_2 = 0, script_flags_at_bit = 0, script_flags_at_bit_16 = 0;

	script_flags_at_bit_2 = OBJECT(enemy)->script_flags;
	OBJECT(enemy)->script_flags = script_flags_at_bit_2 & ~2u;
	if ((script_flags_at_bit_2 & 2u) != 0u)
	{
		OBJECT(enemy)->sub_step = 6u;
		return;
	}
	script_flags_at_bit = OBJECT(enemy)->script_flags;
	OBJECT(enemy)->script_flags = script_flags_at_bit & ~1u;
	if ((script_flags_at_bit & 1u) == 0u)
		return;
	OBJECT(enemy)->animation_flags &= ~4u;
	OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
	OBJECT(enemy + 0x100u)->animation_flags &= ~4u;
	script_flags_at_bit_16 = OBJECT(enemy)->script_flags;
	OBJECT(enemy)->script_flags = script_flags_at_bit_16 & 0xEFu;
	if ((script_flags_at_bit_16 & 0x10u) != 0u)
	{
		OBJECT(enemy)->sub_step = 1u;
		OBJECT(enemy)->wait = 0x10u;
		OBJECT(enemy)->action_time_byte = TABLE8(rider_motion_records_71, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(enemy)->sub_step++;
}

/* When the object's animation flag 4 is set, sets its substep to 6. */
void enemy_force_hurt_state(uint32_t enemy)
{
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
		OBJECT(enemy)->sub_step = 6u;
}

/* Sets the enemy's step to 2 and its substep to 0. */
void restart_mounted_enemy_at_step_two(uint32_t enemy)
{
	OBJECT(enemy)->step = 2u;
	OBJECT(enemy)->sub_step = 0u;
}

/* Updates the mounted enemy's map animations and dispatches to the platform snap, walk state, or shoot
   state handler based on its state byte. */
void update_mounted_walk_cycle(uint32_t mounted_enemy, uint32_t *p_x_position, uint32_t *p_tile_line, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t step_offset = 0, y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(mounted_enemy, left_caller);
	if (left_caller == 0u)
	{
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(*p_x_position, y_position, *p_tile_line, mounted_enemy, p_collision_tile, p_y_distance, p_y_position, &ignored, p_target_slot);
		step_offset = (uint16_t)((uint32_t)(int8_t)OBJECT(mounted_enemy)->step << 2);
		switch (step_offset)
		{
		case 0:
			mounted_platform_snap_handler(*p_x_position, *p_tile_line, mounted_enemy, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
			break;
		case 4:
			mounted_walk_state_dispatch(mounted_enemy, p_x_position, p_tile_line, p_collision_tile, p_y_distance, p_y_position);
			break;
		case 8:
			init_mounted_shoot_state(step_offset, mounted_enemy);
			break;
		}
	}
}

/* Dispatches the mounted enemy's walk state by reading its state byte, calling the appropriate
   walk-cycle, shoot, hurt, or facing-right handler. */
void mounted_walk_state_dispatch(uint32_t enemy, uint32_t *p_player_x, uint32_t *p_tile_number, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_direction)
{
	uint32_t direction = *p_direction;
	uint16_t walk_cycle_step = 0;

	walk_cycle_step = (uint16_t)((uint32_t)(int8_t)OBJECT(enemy)->sub_step << 2);
	switch (walk_cycle_step)
	{
	case 4:
		mounted_walk_cycle(walk_cycle_step, enemy, p_player_x, p_tile_number, p_tile_line, p_y_distance, &direction);
		break;
	case 8:
		mounted_walk_step(enemy, p_y_distance, &direction);
		break;
	case 12:
		advance_shoot_timer(enemy);
		break;
	case 16:
		consume_mounted_script_flags(enemy);
		break;
	case 20:
		enemy_force_hurt_state(enemy);
		break;
	case 24:
		restart_mounted_enemy_at_step_two(enemy);
		break;
	case 0:
		direction = mounted_enter_shoot_state(direction, enemy);
		break;
	}
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
}

/* Initializes the mounted-shooting state by setting direction, clearing timers, and generating a random
   animation frame delay. */
void init_mounted_shoot_state(uint32_t flags, uint32_t object)
{
	flags = (flags & ~0xFFu) | 0x40u;
	if ((int8_t)OBJECT(object)->angle < 0)
		flags = (flags & ~0xFFu) | (uint8_t)(0u - flags);
	OBJECT(object)->angle = flags;
	OBJECT(object + 0x80u)->angle = flags;
	OBJECT(object + 0x100u)->angle = flags;
	flags = generate_random_seed(flags);
	OBJECT(object)->wait = ((uint8_t)flags >> 2) + 0x40u;
	OBJECT(object)->action = 1u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->action_time = 0u;
}

/* Sets the angle of the enemy's three objects to 0x40, negated when its x is 0x100 or more, sets
   animation flag 1 on them and enters the mounted shoot state. */
uint32_t mounted_enter_shoot_state(uint32_t x_position, uint32_t enemy)
{
	uint8_t angle = 0;

	angle = 0x40u;
	if (OBJECT(enemy)->x >= 0x100u)
		angle = (uint8_t)(0u - angle);
	OBJECT(enemy)->angle = angle;
	OBJECT(enemy + 0x80u)->angle = angle;
	OBJECT(enemy + 0x100u)->angle = angle;
	OBJECT(enemy)->animation_flags |= 1u;
	OBJECT(enemy + 0x80u)->animation_flags |= 1u;
	OBJECT(enemy + 0x100u)->animation_flags |= 1u;
	return enter_mounted_shoot_state(x_position, enemy);
}

/* Updates the mounted enemy's map animations then dispatches its sub-state to walk with collision, shoot
   with collision stepping, or check sprite collision. */
void mounted_walk_shoot_handler(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(*p_x_position, y_position, *p_tile_number, enemy, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
		switch (OBJECT(enemy)->step)
		{
		case 0:
			*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			mounted_walk_collision_check(*p_x_position, y_position, *p_tile_number, enemy, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
			break;
		case 1:
			mounted_check_collision_and_step(enemy, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
			break;
		case 2:
			*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			mounted_check_sprite_collision(*p_x_position, y_position, *p_tile_number, enemy, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
			break;
		}
	}
}

/* Checks for a sprite collision during the mounted enemy's walk, flipping direction when nothing is
   found or applying the platform offset and resetting to idle state on contact. */
void mounted_walk_collision_check(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_adjusted_x, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t adjusted_x = 0, y_position_2 = 0;

	adjusted_x = x_position;
	fetch_x_offset_0_7 = adjusted_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_tile_line, p_y_distance, &adjusted_x, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_line;
	if (ground_found == 0u)
		enemy_set_flip_direction(enemy);
	else
	{
		*p_tile_line = (*p_tile_line & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position(*p_tile_line, enemy, *p_target_slot);
		OBJECT(enemy)->step++;
		OBJECT(enemy)->sub_step = 0u;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->y += *p_y_distance;
		OBJECT(enemy)->animation = 0x18u;
		OBJECT(enemy)->animation_flags = 0u;
	}
	*p_adjusted_x = (*p_adjusted_x & 0xFFFF0000u) | (adjusted_x & 0xFFFFu);
}

/* Checks the mounted enemy for a sprite collision, flips it away when clear or applies the offset and
   steps its mounted-shoot state machine when hit. */
void mounted_check_collision_and_step(uint32_t enemy, uint32_t *p_position_flags, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint16_t shoot_sub_step = 0;
	uint32_t computed_x_position = 0, y_position = 0;

	*p_position_flags = (*p_position_flags & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	computed_x_position = (uint16_t)*p_position_flags;
	fetch_x_offset_0_7 = computed_x_position;
	y_position = (uint16_t)probe_y_0_15;
	check_sprite_collision(*p_tile_number, enemy, 0u, p_collision_tile, p_y_distance, &computed_x_position, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		enemy_set_flip_direction(enemy);
	else
	{
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position(*p_collision_tile, enemy, *p_target_slot);
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->y += *p_y_distance;
		shoot_sub_step = (uint16_t)((uint32_t)(int8_t)OBJECT(enemy)->sub_step << 2);
		switch (shoot_sub_step)
		{
		case 0:
			set_mounted_table_and_advance(enemy);
			break;
		case 4:
			mounted_shoot_cycle_step(shoot_sub_step, enemy, p_position_flags, p_tile_number, p_collision_tile, p_y_distance, &computed_x_position);
			break;
		case 8:
			mounted_shoot_step(enemy, p_y_distance, &computed_x_position);
			break;
		case 12:
			advance_mounted_shoot_timer(enemy);
			break;
		case 16:
			handle_mounted_shoot_release(enemy);
			break;
		case 20:
			force_mounted_shoot_cancel(enemy);
			break;
		case 24:
			advance_mounted_shoot_frame(shoot_sub_step, enemy);
			break;
		case 28:
			mounted_aim_cycle_step(shoot_sub_step, enemy, p_position_flags, p_tile_number, p_collision_tile, p_y_distance, &computed_x_position);
			break;
		case 32:
			mounted_draw_weapon_step(enemy, p_y_distance, &computed_x_position);
			break;
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (computed_x_position & 0xFFFFu);
}

/* Checks for a sprite collision at the mounted enemy's position, flips its facing on a miss, or applies
   the offset and transitions its state on a hit. */
void mounted_check_sprite_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_adjusted_x, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint16_t y_low = 0;
	uint32_t collision_x_position = 0, y_position_2 = 0;

	collision_x_position = x_position;
	fetch_x_offset_0_7 = collision_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_tile_line, p_y_distance, &collision_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_line;
	if (ground_found == 0u)
		enemy_set_flip_direction(enemy);
	else
	{
		*p_tile_line = (*p_tile_line & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position(*p_tile_line, enemy, *p_target_slot);
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 3:
			y_low = second_probe_x_0_15 & 0xFFFFu;
			tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			check_rider_landing_surface(x_position, y_position, y_low, tile_number, enemy, p_tile_line, p_y_distance, &collision_x_position, p_target_slot);
			break;
		case 1:
			set_object_state_facing_right(enemy);
			break;
		case 2:
			set_object_state_facing_left(enemy);
			break;
		case 4:
			set_object_state_two(enemy);
			break;
		case 5:
			set_object_state_seventeen(enemy);
			break;
		case 6:
			keep_object_action();
			break;
		case 0:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_object_state_one(enemy);
			break;
		case 8:
			set_object_state_38(enemy);
			break;
		}
	}
	*p_adjusted_x = (*p_adjusted_x & 0xFFFF0000u) | (collision_x_position & 0xFFFFu);
}

/* Sets the enemy's action to 7 at step 0 and sets the angle of its three objects to 0x40 or 0xC0
   according to the side its angle already faces. */
void enemy_set_flip_direction(uint32_t enemy)
{
	uint8_t angle = 0;

	OBJECT(enemy)->action = 7u;
	OBJECT(enemy)->step = 0u;
	angle = (uint8_t)((OBJECT(enemy)->angle & 0x80u) + 0x40u);
	OBJECT(enemy)->angle = angle;
	OBJECT(enemy + 0x80u)->angle = angle;
	OBJECT(enemy + 0x100u)->angle = angle;
}

/* Selects the enemy's table pointer from the stage, loop and layer progress, clears the high byte of its
   terrain flags, loads its action timer from a difficulty-based table and advances its substep. */
void set_mounted_table_and_advance(uint32_t enemy)
{
	if (second_loop != 0u || stage_number != 0u || layer_a_progress > 0x600u)
	{
		OBJECT(enemy)->table = mounted_shoot_start_kind_6_part_record_ADDRESS;
		if (OBJECT(enemy)->kind != 6u)
			OBJECT(enemy)->table = mounted_shoot_start_other_kind_part_record_ADDRESS;
	}
	else
		OBJECT(enemy)->table = mounted_sound_advance_first_stage_early_part_record_ADDRESS;
	OBJECT(enemy)->terrain_flags &= 0xFFu;
	OBJECT(enemy)->action_time_byte = TABLE8(rider_motion_records_71, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
	OBJECT(enemy)->sub_step++;
}

/* Counts down the mounted enemy's shoot-cycle timer and on expiry cycles to the next shooting frame. */
void mounted_shoot_cycle_step(uint32_t flags, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t object = 0;
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(enemy)->action_time_byte;
	OBJECT(enemy)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
	{
		OBJECT(enemy)->sub_step++;
		update_nearest_player(enemy, p_x_position, p_y_position, p_speed_flag, p_speed_x, p_speed_y, &flags, &object);
		if (OBJECT(object)->mode == 0u)
			cycle_mounted_shoot_frame(flags, enemy);
	}
}

/* Steps the mounted shooting animation, cycling frames or turning to face the player when outside the
   shoot window. */
void mounted_shoot_step(uint32_t enemy, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t ignored_2 = 0, inside_window = 0;
	uint8_t aim_angle = 0;
	uint32_t enemy_object = 0, ignored = 0, sprite_base_address = 0, sprite_frame_index = 0;

	enemy_object = enemy;
	get_nearest_player_object(enemy_object, &ignored, &sprite_base_address, &ignored_2);
	compute_sprite_facing_from_offset(enemy, enemy_object, sprite_base_address, p_angle_x, p_angle_y, &sprite_frame_index);
	check_group_in_window(enemy, p_angle_y, &sprite_frame_index, &inside_window);
	if (inside_window == 0u)
	{
		cycle_mounted_shoot_frame(sprite_frame_index, enemy);
		return;
	}
	OBJECT(enemy)->sub_step++;
	aim_angle = OBJECT(enemy)->aim_angle;
	OBJECT(enemy)->angle = aim_angle;
	OBJECT(enemy + 0x80u)->angle = aim_angle;
	OBJECT(enemy + 0x100u)->angle = aim_angle;
	OBJECT(enemy)->animation_flags &= ~4u;
	OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
	OBJECT(enemy + 0x100u)->animation_flags &= ~4u;
}

/* When the object's animation flag 4 is set, advances its substep and sets script flag 0x10. */
void advance_mounted_shoot_timer(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->sub_step++;
		OBJECT(object)->script_flags |= 0x10u;
	}
}

/* Consumes the object's script flags: flag 2 sets substep 6 with animation 0x1A; flag 1 clears animation
   flag 4 on its three objects, then sets substep 7 with a difficulty-based timer when flag 0x10 was set,
   otherwise advances substep. */
void handle_mounted_shoot_release(uint32_t object)
{
	uint8_t script_flags_at_bit_2 = 0, script_flags_at_bit = 0, script_flags_at_bit_16 = 0;

	script_flags_at_bit_2 = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = script_flags_at_bit_2 & ~2u;
	if ((script_flags_at_bit_2 & 2u) != 0u)
	{
		OBJECT(object)->sub_step = 6u;
		OBJECT(object)->animation = 0x1Au;
		OBJECT(object)->animation_flags = 0u;
		return;
	}
	script_flags_at_bit = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = script_flags_at_bit & ~1u;
	if ((script_flags_at_bit & 1u) == 0u)
		return;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	script_flags_at_bit_16 = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = script_flags_at_bit_16 & 0xEFu;
	if ((script_flags_at_bit_16 & 0x10u) != 0u)
	{
		OBJECT(object)->sub_step = 7u;
		OBJECT(object)->action_time_byte = TABLE8(rider_motion_records_71, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(object)->sub_step++;
}

/* When the object's animation flag 4 is set, sets substep 6 with animation 0x1A. */
void force_mounted_shoot_cancel(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->sub_step = 6u;
		OBJECT(object)->animation = 0x1Au;
		OBJECT(object)->animation_flags = 0u;
	}
}

/* Advances the mounted-shooting animation frame when the object's shooting flag is set. */
void advance_mounted_shoot_frame(uint16_t direction, uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	cycle_mounted_shoot_frame(direction, object);
}

/* Advances the mounted-shooting animation to the next frame by cycling the direction byte and generating
   a new random delay. */
void cycle_mounted_shoot_frame(uint32_t flags, uint32_t object)
{
	flags = (flags & ~0xFFu) | OBJECT(object)->angle;
	flags = flags & ~0x7Fu;
	flags = (flags & ~0xFFu) | (uint8_t)(flags + 0x40u);
	OBJECT(object)->angle = flags;
	OBJECT(object + 0x80u)->angle = flags;
	OBJECT(object + 0x100u)->angle = flags;
	OBJECT(object)->step++;
	OBJECT(object)->sub_step = 0u;
	flags = generate_random_seed(flags);
	OBJECT(object)->wait = ((uint8_t)flags >> 2) + 0x20u;
}

/* Counts down the mounted enemy's action timer and on expiry advances its substep, computing the sprite
   speeds; if the target object's mode is 0 it sets substep 6 with animation 0x1A instead. */
void mounted_aim_cycle_step(uint32_t flags, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t object = 0;
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(enemy)->action_time_byte;
	OBJECT(enemy)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte != 1u)
		return;
	OBJECT(enemy)->sub_step++;
	update_nearest_player(enemy, p_x_position, p_y_position, p_speed_flag, p_speed_x, p_speed_y, &flags, &object);
	if (OBJECT(object)->mode == 0u)
	{
		OBJECT(enemy)->sub_step = 6u;
		OBJECT(enemy)->animation = 0x1Au;
		OBJECT(enemy)->animation_flags = 0u;
		return;
	}
}

/* Looks up the sprite facing toward the target; when the group is outside the window it sets substep 6
   with animation 0x1A, otherwise it copies the aim angle to its three objects, sets animation 0x19 and
   substep 3. */
void mounted_draw_weapon_step(uint32_t enemy, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t ignored_2 = 0, inside_window = 0;
	uint8_t aim_angle = 0;
	uint32_t enemy_object = 0, ignored = 0, sprite_offset = 0;

	enemy_object = enemy;
	get_nearest_player_object(enemy_object, &ignored, &sprite_offset, &ignored_2);
	compute_sprite_facing_from_offset(enemy, enemy_object, sprite_offset, p_angle_x, p_angle_y, &ignored);
	check_group_in_window(enemy, p_angle_y, &ignored, &inside_window);
	if (inside_window == 0u)
	{
		OBJECT(enemy)->sub_step = 6u;
		OBJECT(enemy)->animation = 0x1Au;
		OBJECT(enemy)->animation_flags = 0u;
		return;
	}
	aim_angle = OBJECT(enemy)->aim_angle;
	OBJECT(enemy)->angle = aim_angle;
	OBJECT(enemy + 0x80u)->angle = aim_angle;
	OBJECT(enemy + 0x100u)->angle = aim_angle;
	OBJECT(enemy)->animation = 0x19u;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->sub_step = 3u;
}

/* Updates the first mounted horse enemy by checking for state twenty, then dispatching its sub-state to
   initialise, step the first state machine, or count down the shoot timer. */
void mounted_horse_update_first(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_tile_line, uint32_t *p_adjusted_x, uint32_t *p_y_distance)
{
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller != 0u)
		return;
	switch (OBJECT(enemy)->step)
	{
	case 0:
		init_enemy_appearance(enemy);
		return;
	case 1:
		mounted_horse_state_step_first(enemy, p_x_position, p_y_position, p_tile_line, p_adjusted_x, p_y_distance);
		return;
	case 2:
		update_mounted_shoot_countdown(enemy);
		return;
	}
}

/* Advances the enemy's step with substep 0, sets contact mask 0x10, colour 0x40 on its first two objects
   and 0x20 on the third (0x20 on the first two as well when stage_number is 4, and on all three with
   draw order 1 when its flags have 0x20), refreshes sprite visibility and starts animation 0x1B. */
void init_enemy_appearance(uint32_t enemy)
{
	OBJECT(enemy)->step++;
	OBJECT(enemy)->sub_step = 0u;
	OBJECT(enemy)->contact_mask |= 0x10u;
	OBJECT(enemy)->colour = 0x40u;
	OBJECT(enemy + 0x80u)->colour = 0x40u;
	OBJECT(enemy + 0x100u)->colour = 0x20u;
	if (stage_number == 4u)
	{
		OBJECT(enemy)->colour = 0x20u;
		OBJECT(enemy + 0x80u)->colour = 0x20u;
	}
	refresh_object_layer_flag(enemy);
	if ((OBJECT(enemy)->flags & 0x20u) != 0u)
	{
		OBJECT(enemy)->draw_order = 1u;
		OBJECT(enemy + 0x80u)->draw_order = 1u;
		OBJECT(enemy + 0x100u)->draw_order = 1u;
		OBJECT(enemy)->colour = 0x20u;
		OBJECT(enemy + 0x80u)->colour = 0x20u;
		OBJECT(enemy + 0x100u)->colour = 0x20u;
	}
	OBJECT(enemy)->animation = 0x1Bu;
	OBJECT(enemy)->animation_flags = 0u;
}

/* Steps the mounted horse enemy through its first state machine, dispatching on the sub-state byte to
   shoot, crouch, jump, lean back, or transition. */
void mounted_horse_state_step_first(uint32_t enemy, uint32_t *p_position_flags, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_x_position, uint32_t *p_y_position)
{
	uint32_t y_position = *p_y_position;
	uint16_t sub_step_index = 0;

	sub_step_index = (uint16_t)((uint32_t)(int8_t)OBJECT(enemy)->sub_step << 2);
	switch (sub_step_index)
	{
	case 0:
		y_position = start_shoot_in_window(y_position, enemy);
		break;
	case 4:
		update_horse_wave_rider_state(sub_step_index, enemy, p_position_flags, p_tile_number, p_collision_tile, p_x_position, &y_position);
		break;
	case 8:
		mounted_crouch_step(enemy, p_x_position, &y_position);
		break;
	case 12:
		update_mounted_shoot_state(enemy);
		break;
	case 16:
		handle_walk_up_shoot_release(enemy);
		break;
	case 20:
		enemy_transition_to_next_state(enemy);
		break;
	case 24:
		reset_mounted_shoot_timer(enemy, p_x_position, &y_position);
		break;
	case 28:
		update_horse_jump_timer(sub_step_index, enemy, p_position_flags, p_tile_number, p_collision_tile, p_x_position, &y_position);
		break;
	case 32:
		mounted_lean_back_step(enemy, p_x_position, &y_position);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Counts down the object's action timer and, when it expires or at once when boss_death_cleanup is set,
   returns the object to step 1 at substep 0. */
void update_mounted_shoot_countdown(uint32_t object)
{
	uint8_t action_time_byte = 0;

	if (boss_death_cleanup == 0u)
	{
		action_time_byte = OBJECT(object)->action_time_byte;
		OBJECT(object)->action_time_byte = action_time_byte - 1u;
		if (action_time_byte == 1u)
		{
			OBJECT(object)->step = 1u;
			OBJECT(object)->sub_step = 0u;
		}
		return;
	}
	OBJECT(object)->step = 1u;
	OBJECT(object)->sub_step = 0u;
}

/* Sets the mounted-shoot animation when the object's position falls inside the shoot window. */
uint32_t start_shoot_in_window(uint32_t x_position, uint32_t object)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0;

	check_group_in_window(object, &x_position, &ignored, &inside_window);
	if (inside_window == 0u)
		return x_position;
	set_mounted_shoot_animation(object);
	return x_position;
}

/* Selects the object's table pointer from second_loop, stage_number, layer_a_progress, its flags and its
   kind, clears the high byte of its terrain flags, loads the action timer from a difficulty-based table,
   clears animation flag 4 on its three objects and advances substep. */
void set_mounted_shoot_animation(uint32_t object)
{
	if (second_loop != 0u || stage_number != 0u)
	{
		OBJECT(object)->table = mounted_shoot_later_part_record_ADDRESS;
		if (OBJECT(object)->kind == 6u)
			OBJECT(object)->table = mounted_shoot_kind_6_part_record_ADDRESS;
	}
	else
	{
		if (layer_a_progress > 0x900u)
		{
			OBJECT(object)->table = mounted_shoot_kind_6_part_record_ADDRESS;
			if ((OBJECT(object)->flags & 0x20u) != 0u)
				OBJECT(object)->table = mounted_shoot_sprite_flag_part_record_ADDRESS;
			OBJECT(object)->terrain_flags &= 0xFFu;
			OBJECT(object)->action_time_byte = TABLE8(rider_motion_records_71, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
			OBJECT(object)->animation_flags &= ~4u;
			OBJECT(object + 0x80u)->animation_flags &= ~4u;
			OBJECT(object + 0x100u)->animation_flags &= ~4u;
			OBJECT(object)->sub_step++;
			return;
		}
		OBJECT(object)->table = mounted_shoot_first_stage_early_part_record_ADDRESS;
	}
	if ((OBJECT(object)->flags & 0x20u) != 0u)
		OBJECT(object)->table = mounted_shoot_sprite_flag_part_record_ADDRESS;
	OBJECT(object)->terrain_flags &= 0xFFu;
	OBJECT(object)->action_time_byte = TABLE8(rider_motion_records_71, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	OBJECT(object)->sub_step++;
}

/* Once animation flag 4 is set, advances substep (at once when boss_death_cleanup is set, otherwise when
   the action timer expires) and computes the sprite speeds; if the target object's mode is 0 it sets
   substep 6 with animation 0x1C instead. */
void update_horse_wave_rider_state(uint32_t speed_z, uint32_t horse, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t object = 0;
	uint8_t action_time_byte = 0;

	if ((OBJECT(horse)->animation_flags & 4u) == 0u)
		return;
	if (boss_death_cleanup != 0u)
	{
		OBJECT(horse)->sub_step++;
		update_nearest_player(horse, p_x_position, p_y_position, p_speed_flag, p_speed_x, p_speed_y, &speed_z, &object);
		if (OBJECT(object)->mode == 0u)
		{
			OBJECT(horse)->sub_step = 6u;
			OBJECT(horse)->animation = 0x1Cu;
			OBJECT(horse)->animation_flags = 0u;
			return;
		}
		return;
	}
	action_time_byte = OBJECT(horse)->action_time_byte;
	OBJECT(horse)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte != 1u)
		return;
	OBJECT(horse)->sub_step++;
	update_nearest_player(horse, p_x_position, p_y_position, p_speed_flag, p_speed_x, p_speed_y, &speed_z, &object);
	if (OBJECT(object)->mode == 0u)
	{
		OBJECT(horse)->sub_step = 6u;
		OBJECT(horse)->animation = 0x1Cu;
		OBJECT(horse)->animation_flags = 0u;
		return;
	}
}

/* Looks up the sprite facing toward the target; when the group is outside the window it sets substep 6
   with animation 0x1C, otherwise it advances substep, copies the aim angle to its three objects and
   clears animation flag 4 on them. */
void mounted_crouch_step(uint32_t enemy, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t ignored_2 = 0, inside_window = 0;
	uint8_t aim_angle = 0;
	uint32_t ignored = 0, sprite_base_object = 0, sprite_offset = 0;

	sprite_base_object = enemy;
	get_nearest_player_object(sprite_base_object, &ignored, &sprite_offset, &ignored_2);
	compute_sprite_facing_from_offset(enemy, sprite_base_object, sprite_offset, p_angle_x, p_angle_y, &ignored);
	check_group_in_window(enemy, p_angle_y, &ignored, &inside_window);
	if (inside_window == 0u)
	{
		OBJECT(enemy)->sub_step = 6u;
		OBJECT(enemy)->animation = 0x1Cu;
		OBJECT(enemy)->animation_flags = 0u;
		return;
	}
	OBJECT(enemy)->sub_step++;
	aim_angle = OBJECT(enemy)->aim_angle;
	OBJECT(enemy)->angle = aim_angle;
	OBJECT(enemy + 0x80u)->angle = aim_angle;
	OBJECT(enemy + 0x100u)->angle = aim_angle;
	OBJECT(enemy)->animation_flags &= ~4u;
	OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
	OBJECT(enemy + 0x100u)->animation_flags &= ~4u;
}

/* Runs advance_mounted_shoot_timer for the enemy. */
void update_mounted_shoot_state(uint32_t enemy)
{
	advance_mounted_shoot_timer(enemy);
}

/* Consumes the object's script flags: flag 2 sets substep 6 with animation 0x1C; flag 1 clears animation
   flag 4 on its three objects, then sets substep 7 with a difficulty-based timer when flag 0x10 was set,
   otherwise advances substep. */
void handle_walk_up_shoot_release(uint32_t object)
{
	uint8_t script_flags_at_bit_2 = 0, script_flags_at_bit = 0, script_flags_at_bit_16 = 0;

	script_flags_at_bit_2 = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = script_flags_at_bit_2 & ~2u;
	if ((script_flags_at_bit_2 & 2u) != 0u)
	{
		OBJECT(object)->sub_step = 6u;
		OBJECT(object)->animation = 0x1Cu;
		OBJECT(object)->animation_flags = 0u;
		return;
	}
	script_flags_at_bit = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = script_flags_at_bit & ~1u;
	if ((script_flags_at_bit & 1u) == 0u)
		return;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	script_flags_at_bit_16 = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = script_flags_at_bit_16 & 0xEFu;
	if ((script_flags_at_bit_16 & 0x10u) != 0u)
	{
		OBJECT(object)->sub_step = 7u;
		OBJECT(object)->action_time_byte = TABLE8(rider_motion_records_71, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(object)->sub_step++;
}

/* If the enemy's state flag at offset 0x16 has bit 2 set, it switches to state 6, sets its animation
   frame, and clears the flag. */
void enemy_transition_to_next_state(uint32_t enemy)
{
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
	{
		OBJECT(enemy)->sub_step = 6u;
		OBJECT(enemy)->animation = 0x1Cu;
		OBJECT(enemy)->animation_flags = 0u;
	}
}

/* Once animation flag 4 is set, advances the step, clears substep and sets the action timer to a random
   value between 0x60 and 0xF0. */
void reset_mounted_shoot_timer(uint32_t object, uint32_t *p_spacing, uint32_t *p_offset)
{
	uint16_t offset = (uint16_t)*p_offset;
	uint32_t action_time_byte = 0;

	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->sub_step = 0u;
		fetch_x_offset_0_7 = 0x60u;
		action_time_byte = 0xF0u;
		offset = 0x60u;
		randomise_group_spacing(offset, p_spacing, &action_time_byte);
		OBJECT(object)->action_time_byte = action_time_byte;
	}
	*p_offset = (*p_offset & 0xFFFF0000u) | offset;
}

/* Counts down the action timer and on expiry advances substep and computes the sprite speeds; if the
   target object's mode is 0 it sets substep 6 with animation 0x1C instead. */
void update_horse_jump_timer(uint32_t speed_z, uint32_t horse, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t object = 0;
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(horse)->action_time_byte;
	OBJECT(horse)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte != 1u)
		return;
	OBJECT(horse)->sub_step++;
	update_nearest_player(horse, p_x_position, p_y_position, p_speed_flag, p_speed_x, p_speed_y, &speed_z, &object);
	if (OBJECT(object)->mode == 0u)
	{
		OBJECT(horse)->sub_step = 6u;
		OBJECT(horse)->animation = 0x1Cu;
		OBJECT(horse)->animation_flags = 0u;
		return;
	}
}

/* Looks up the sprite facing toward the target; when the group is outside the window it sets substep 6
   with animation 0x1C, otherwise it copies the aim angle to its three objects, sets animation 0x1D and
   substep 3. */
void mounted_lean_back_step(uint32_t enemy, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t ignored_2 = 0, inside_window = 0;
	uint8_t aim_angle = 0;
	uint32_t enemy_object = 0, ignored = 0, sprite_offset = 0;

	enemy_object = enemy;
	get_nearest_player_object(enemy_object, &ignored, &sprite_offset, &ignored_2);
	compute_sprite_facing_from_offset(enemy, enemy_object, sprite_offset, p_angle_x, p_angle_y, &ignored);
	check_group_in_window(enemy, p_angle_y, &ignored, &inside_window);
	if (inside_window == 0u)
	{
		OBJECT(enemy)->sub_step = 6u;
		OBJECT(enemy)->animation = 0x1Cu;
		OBJECT(enemy)->animation_flags = 0u;
		return;
	}
	aim_angle = OBJECT(enemy)->aim_angle;
	OBJECT(enemy)->angle = aim_angle;
	OBJECT(enemy + 0x80u)->angle = aim_angle;
	OBJECT(enemy + 0x100u)->angle = aim_angle;
	OBJECT(enemy)->animation = 0x1Du;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->sub_step = 3u;
}

/* Updates the second mounted horse enemy by checking for state twenty, then dispatching its sub-state to
   initialise, count down the shoot timer, or step the second state machine. */
void mounted_horse_update_second(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_tile_line, uint32_t *p_adjusted_x, uint32_t *p_y_distance)
{
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller != 0u)
		return;
	switch (OBJECT(enemy)->step)
	{
	case 0:
		init_enemy_appearance(enemy);
		return;
	case 2:
		update_mounted_shoot_countdown(enemy);
		return;
	case 1:
		mounted_horse_state_step_second(enemy, p_x_position, p_y_position, p_tile_line, p_adjusted_x, p_y_distance);
		return;
	}
}

/* Steps the mounted horse enemy through its second state machine, dispatching on the sub-state byte to
   shoot in the second window, crouch, jump, lean back, or transition. */
void mounted_horse_state_step_second(uint32_t enemy, uint32_t *p_position_flags, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_x_position, uint32_t *p_y_position)
{
	uint32_t y_position = *p_y_position;
	uint16_t sub_step_offset = 0;

	sub_step_offset = (uint16_t)((uint32_t)(int8_t)OBJECT(enemy)->sub_step << 2);
	switch (sub_step_offset)
	{
	case 4:
		update_horse_wave_rider_state(sub_step_offset, enemy, p_position_flags, p_tile_number, p_collision_tile, p_x_position, &y_position);
		break;
	case 8:
		mounted_crouch_step(enemy, p_x_position, &y_position);
		break;
	case 12:
		update_mounted_shoot_state(enemy);
		break;
	case 16:
		handle_walk_up_shoot_release(enemy);
		break;
	case 20:
		enemy_transition_to_next_state(enemy);
		break;
	case 24:
		reset_mounted_shoot_timer(enemy, p_x_position, &y_position);
		break;
	case 28:
		update_horse_jump_timer(sub_step_offset, enemy, p_position_flags, p_tile_number, p_collision_tile, p_x_position, &y_position);
		break;
	case 32:
		mounted_lean_back_step(enemy, p_x_position, &y_position);
		break;
	case 0:
		y_position = start_shoot_in_second_window(y_position, enemy);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Sets the mounted-shoot animation when the object's position falls inside the second window region. */
uint32_t start_shoot_in_second_window(uint32_t x_position, uint32_t object)
{
	uint32_t inside_window = 0;

	check_second_window_bounds(object, &x_position, &inside_window);
	if (inside_window)
	{
		set_mounted_shoot_animation(object);
		return x_position;
	}
	return x_position;
}

/* Keeps the enemy riding its linked object: when the linked object's action is 1 it clears the enemy's
   combat flags 0xC0 and sends it to action 0x28; otherwise it copies the linked object's position to the
   enemy and dispatches on step to the animation start, the state handler or the shoot countdown. */
void mounted_enemy_update(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_tile_line, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t angle_y = *p_angle_y;
	uint32_t left_caller = 0, linked_object = 0;

	linked_object = OBJECT(enemy)->link;
	if (OBJECT(linked_object)->action == 1u)
	{
		OBJECT(enemy)->combat &= 0x3Fu;
		OBJECT(enemy)->action = 0x28u;
		OBJECT(enemy)->step = 0u;
		OBJECT(enemy)->sub_step = 0u;
		nearby_player = linked_object;
	}
	else
	{
		angle_y = set_enemy_position_and_direction(angle_y, enemy, linked_object);
		left_caller = 0u;
		left_caller = enter_state_20(enemy, left_caller);
		if (left_caller != 0u)
			nearby_player = linked_object;
		else
		{
			switch (OBJECT(enemy)->step)
			{
			case 2:
				nearby_player = linked_object;
				update_mounted_shoot_countdown(enemy);
				break;
			case 0:
				nearby_player = linked_object;
				enemy_start_animation_cycle(enemy);
				break;
			case 1:
				nearby_player = linked_object;
				mounted_enemy_state_handler(enemy, p_x_position, p_y_position, p_tile_line, p_angle_x, &angle_y);
				break;
			}
		}
	}
	*p_angle_y = (*p_angle_y & 0xFFFF0000u) | (angle_y & 0xFFFFu);
}

/* Places the enemy at the source object's position plus fixed offsets and, from a table row chosen by
   the source object's state and indexed by the frame count, sets a byte of the target field of the
   enemy's three objects. */
uint32_t set_enemy_position_and_direction(uint32_t coordinates, uint32_t enemy, uint32_t source_data)
{
	uint16_t y = 0;

	coordinates = (coordinates & ~0xFFFFu) | OBJECT(source_data)->x;
	coordinates = (coordinates & ~0xFFFFu) | (uint16_t)(coordinates + enemy_spawn_position_offset);
	y = (uint16_t)(OBJECT(source_data)->y + enemy_spawn_y_offset[0]);
	OBJECT(enemy)->x = coordinates;
	OBJECT(enemy)->y = y;
	coordinates = (coordinates & ~0xFFu) | mem_read8(TABLE32(hit_flicker_sequence_pointers, (uint32_t)(int16_t)((uint32_t)(int8_t)OBJECT(source_data)->timer << 2)) + ((uint8_t)vblank_count & 7u));
	OBJECT(enemy)->target = (OBJECT(enemy)->target & 0xFF00FFFFu) | ((coordinates & 0xFFu) << 16u);
	OBJECT(enemy + 0x80u)->target = (OBJECT(enemy + 0x80u)->target & 0xFF00FFFFu) | ((coordinates & 0xFFu) << 16u);
	OBJECT(enemy + 0x100u)->target = (OBJECT(enemy + 0x100u)->target & 0xFF00FFFFu) | ((coordinates & 0xFFu) << 16u);
	fetch_x_offset_0_7 = coordinates;
	return coordinates;
}

/* Advances the enemy's step, clears substep, sets colour 0x20 on its three objects and starts animation
   0x1B. */
void enemy_start_animation_cycle(uint32_t enemy)
{
	OBJECT(enemy)->step++;
	OBJECT(enemy)->sub_step = 0u;
	OBJECT(enemy)->colour = 0x20u;
	OBJECT(enemy + 0x80u)->colour = 0x20u;
	OBJECT(enemy + 0x100u)->colour = 0x20u;
	OBJECT(enemy)->animation = 0x1Bu;
	OBJECT(enemy)->animation_flags = 0u;
}

/* Dispatches a mounted enemy's sub-state at offset 0x75 to the matching step routine and updates the
   angle fields. */
void mounted_enemy_state_handler(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_tile_line, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t angle_y = *p_angle_y;
	uint16_t sub_step_index = 0;

	sub_step_index = (uint16_t)((uint32_t)(int8_t)OBJECT(enemy)->sub_step << 2);
	switch (sub_step_index)
	{
	case 4:
		update_horse_wave_rider_state(sub_step_index, enemy, p_x_position, p_y_position, p_tile_line, p_angle_x, &angle_y);
		break;
	case 8:
		mounted_crouch_step(enemy, p_angle_x, &angle_y);
		break;
	case 12:
		update_mounted_shoot_state(enemy);
		break;
	case 16:
		handle_walk_up_shoot_release(enemy);
		break;
	case 20:
		enemy_transition_to_next_state(enemy);
		break;
	case 24:
		reset_mounted_shoot_timer(enemy, p_angle_x, &angle_y);
		break;
	case 28:
		update_horse_jump_timer(sub_step_index, enemy, p_x_position, p_y_position, p_tile_line, p_angle_x, &angle_y);
		break;
	case 32:
		mounted_lean_back_step(enemy, p_angle_x, &angle_y);
		break;
	case 0:
		angle_y = begin_state_when_in_window(angle_y, enemy);
		break;
	}
	*p_angle_y = (*p_angle_y & 0xFFFF0000u) | (angle_y & 0xFFFFu);
}

/* When the group is inside the window, sets the object's table pointer, clears the high byte of its
   terrain flags, loads the action timer from a difficulty-based table, clears animation flag 4 on its
   three objects and advances substep. */
uint32_t begin_state_when_in_window(uint32_t x_position, uint32_t object)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0;

	check_group_in_window(object, &x_position, &ignored, &inside_window);
	if (inside_window)
	{
		OBJECT(object)->table = shoot_window_exit_part_record_ADDRESS;
		OBJECT(object)->terrain_flags &= 0xFFu;
		OBJECT(object)->action_time_byte = TABLE8(rider_motion_records_71, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object + 0x100u)->animation_flags &= ~4u;
		OBJECT(object)->sub_step++;
	}
	return x_position;
}

/* Updates the mounted enemy's map animations then dispatches its sub-state to face or hit the player,
   run its enemy state machine, or reset its state. */
void mounted_face_hit_handler(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t y_position = *p_y_position;
	uint16_t y_position_2 = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position_2 = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(x_position, y_position_2, tile_number, enemy, p_collision_tile, p_y_distance, &y_position, &ignored, p_target_slot);
		switch (OBJECT(enemy)->step)
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position_2 = probe_y_0_15 & 0xFFFFu;
			mounted_enemy_face_or_hit(x_position, y_position_2, tile_number, enemy, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 1:
			y_position = run_enemy_state(y_position, enemy);
			break;
		case 2:
			enemy_reset_state(enemy);
			break;
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks the sprite collision under the mounted enemy; without one it sends it to action 7 through
   enemy_set_flip_direction, with one it advances the step, clears substep, snaps y to the ground and
   starts animation 0x1E. */
void mounted_enemy_face_or_hit(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_angle_x, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t angle_x = 0, y_position_2 = 0;

	angle_x = x_position;
	fetch_x_offset_0_7 = angle_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_tile_line, p_y_distance, &angle_x, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_line;
	if (ground_found == 0u)
		enemy_set_flip_direction(enemy);
	else
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->sub_step = 0u;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->y += *p_y_distance;
		OBJECT(enemy)->animation = 0x1Eu;
		OBJECT(enemy)->animation_flags = 0u;
	}
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (angle_x & 0xFFFFu);
}

/* Runs the enemy's current state (stored at offset 0x75) by dispatching to the matching handler such as
   countdown, facing, reaction check or stun timer. */
uint32_t run_enemy_state(uint32_t speed_data, uint32_t enemy)
{
	switch (OBJECT(enemy)->sub_step)
	{
	case 0:
		return advance_when_group_in_window(speed_data, enemy);
	case 1:
		enemy_countdown_timer(enemy);
		return speed_data;
	case 2:
		enemy_set_facing_direction(enemy);
		return speed_data;
	case 3:
		tick_mounted_shoot_timer(enemy);
		return speed_data;
	case 4:
		enemy_check_reactions(enemy);
		return speed_data;
	case 5:
		enemy_update_stun_timer(enemy);
		return speed_data;
	case 6:
		enemy_set_state_zero(enemy);
		return speed_data;
	case 7:
		enemy_countdown_and_advance(enemy);
		return speed_data;
	case 8:
		start_enemy_facing_action(enemy);
		return speed_data;
	}
	unreachable();
}

/* Sets the enemy back to action 0 at step 0 and substep 0, points its table at the default data and
   clears the high byte of its terrain flags. */
void enemy_reset_state(uint32_t enemy)
{
	OBJECT(enemy)->action = 0u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->sub_step = 0u;
	OBJECT(enemy)->table = mounted_shoot_start_other_kind_part_record_ADDRESS;
	OBJECT(enemy)->terrain_flags &= 0xFFu;
}

/* When the group is inside the window, sets the object's table pointer, clears the high byte of its
   terrain flags, sets its action timer to 1 and advances substep. */
uint32_t advance_when_group_in_window(uint32_t x_position, uint32_t group_object)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0;

	check_group_in_window(group_object, &x_position, &ignored, &inside_window);
	if (inside_window)
	{
		OBJECT(group_object)->table = group_window_enter_part_record_ADDRESS;
		OBJECT(group_object)->terrain_flags &= 0xFFu;
		OBJECT(group_object)->action_time_byte = 1u;
		OBJECT(group_object)->sub_step++;
	}
	return x_position;
}

/* Decrements the enemy's timer at offset 0x74 and increments the sub-state counter when the timer
   reaches 1. */
void enemy_countdown_timer(uint32_t enemy)
{
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(enemy)->action_time_byte;
	OBJECT(enemy)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
		OBJECT(enemy)->sub_step++;
}

/* Increments the enemy's sub-state counter and sets four direction or facing fields to 0xC0. */
void enemy_set_facing_direction(uint32_t enemy)
{
	OBJECT(enemy)->sub_step++;
	OBJECT(enemy)->aim_angle = 0xC0u;
	OBJECT(enemy)->angle = 0xC0u;
	OBJECT(enemy + 0x80u)->angle = 0xC0u;
	OBJECT(enemy + 0x100u)->angle = 0xC0u;
}

/* Runs advance_mounted_shoot_timer for the enemy. */
void tick_mounted_shoot_timer(uint32_t enemy)
{
	advance_mounted_shoot_timer(enemy);
}

/* Consumes the enemy's script flags: flag 2 sets substep 6; flag 1 clears animation flag 4 on its three
   objects, then sets substep 7 with a difficulty-based timer when flag 0x10 was set, otherwise advances
   substep and sets the action timer to 0x10. */
void enemy_check_reactions(uint32_t enemy)
{
	uint8_t script_flags_at_bit_2 = 0, script_flags_at_bit = 0, script_flags_at_bit_16 = 0;

	script_flags_at_bit_2 = OBJECT(enemy)->script_flags;
	OBJECT(enemy)->script_flags = script_flags_at_bit_2 & ~2u;
	if ((script_flags_at_bit_2 & 2u) != 0u)
	{
		OBJECT(enemy)->sub_step = 6u;
		return;
	}
	script_flags_at_bit = OBJECT(enemy)->script_flags;
	OBJECT(enemy)->script_flags = script_flags_at_bit & ~1u;
	if ((script_flags_at_bit & 1u) == 0u)
		return;
	OBJECT(enemy)->animation_flags &= ~4u;
	OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
	OBJECT(enemy + 0x100u)->animation_flags &= ~4u;
	script_flags_at_bit_16 = OBJECT(enemy)->script_flags;
	OBJECT(enemy)->script_flags = script_flags_at_bit_16 & 0xEFu;
	if ((script_flags_at_bit_16 & 0x10u) != 0u)
	{
		OBJECT(enemy)->sub_step = 7u;
		OBJECT(enemy)->action_time_byte = TABLE8(rider_motion_records_71, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(enemy)->sub_step++;
	OBJECT(enemy)->action_time_byte = 0x10u;
}

/* While the enemy's animation flag 4 is set, counts down its action timer and on expiry sets substep to
   6. */
void enemy_update_stun_timer(uint32_t enemy)
{
	uint8_t action_time_byte = 0;

	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
	{
		action_time_byte = OBJECT(enemy)->action_time_byte;
		OBJECT(enemy)->action_time_byte = action_time_byte - 1u;
		if (action_time_byte == 1u)
			OBJECT(enemy)->sub_step = 6u;
	}
}

/* Increments the enemy's counter at offset 0x73 and resets its state to 0. */
void enemy_set_state_zero(uint32_t enemy)
{
	OBJECT(enemy)->step++;
	OBJECT(enemy)->sub_step = 0u;
}

/* Decrements the enemy's timer at offset 0x74 and advances its state by one when the timer reaches one. */
void enemy_countdown_and_advance(uint32_t enemy)
{
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(enemy)->action_time_byte;
	OBJECT(enemy)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
		OBJECT(enemy)->sub_step++;
}

/* Starts animation 0x1E and, through enemy_set_facing_direction, sets the angle of the enemy's objects
   to 0xC0 and leaves its substep at 3. */
void start_enemy_facing_action(uint32_t enemy)
{
	OBJECT(enemy)->animation = 0x1Eu;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->sub_step = 2u;
	enemy_set_facing_direction(enemy);
}

/* Fixes the enemy's y-position to a spawn offset then dispatches its sub-state to face or hit the
   player, run the horse spawn handler, or face the player and set state seventeen. */
void mounted_spawn_approach_handler(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t spawn_y_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	spawn_y_offset = 0x25u;
	*p_tile_number = (*p_tile_number & ~0xFFFFu) | 0x25u;
	probe_tile_number_8_15 = *p_tile_number;
	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller != 0u)
	{
		probe_y_0_15 = spawn_y_offset;
		return;
	}
	*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	update_rider_map_animations(*p_x_position, spawn_y_offset, *p_tile_number, enemy, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	switch (OBJECT(enemy)->step)
	{
	case 0:
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		probe_y_0_15 = spawn_y_offset;
		mounted_enemy_face_or_hit_b(*p_x_position, spawn_y_offset, *p_tile_number, enemy, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 1:
		probe_y_0_15 = spawn_y_offset;
		horse_enemy_spawn_handler(enemy, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 2:
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		probe_y_0_15 = spawn_y_offset;
		enemy_face_or_set_state_seventeen(*p_x_position, spawn_y_offset, *p_tile_number, enemy, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
}

/* Checks the sprite collision under the mounted enemy; without one it calls enemy_face_player_direction,
   with one it advances the step, clears substep, snaps y to the ground and starts animation 0x2B. */
void mounted_enemy_face_or_hit_b(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_angle_x, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t angle_x = 0, y_position_2 = 0;

	angle_x = x_position;
	fetch_x_offset_0_7 = angle_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_tile_line, p_y_distance, &angle_x, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_line;
	if (ground_found == 0u)
		enemy_face_player_direction(enemy);
	else
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->sub_step = 0u;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->y += *p_y_distance;
		OBJECT(enemy)->animation = 0x2Bu;
		OBJECT(enemy)->animation_flags = 0u;
	}
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (angle_x & 0xFFFFu);
}

/* Handles a horse enemy's spawn sub-state: checks sprite collision and, if hit, dispatches the sub-state
   at offset 0x75 through spawn, mounting, dismounting, facing and delay steps. */
void horse_enemy_spawn_handler(uint32_t horse, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_tile_line, uint32_t *p_angle_x, uint32_t *p_angle_y, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint16_t spawn_sub_state_step = 0;
	uint32_t sprite_hit_x_position = 0, y_position = 0;

	*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	sprite_hit_x_position = (uint16_t)*p_x_position;
	fetch_x_offset_0_7 = sprite_hit_x_position;
	y_position = (uint16_t)probe_y_0_15;
	check_sprite_collision(*p_y_position, horse, 0u, p_tile_line, p_angle_x, &sprite_hit_x_position, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_line;
	if (ground_found == 0u)
		enemy_face_player_direction(horse);
	else
	{
		*p_angle_x = (*p_angle_x & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(horse)->y += *p_angle_x;
		spawn_sub_state_step = (uint16_t)((uint32_t)(int8_t)OBJECT(horse)->sub_step << 2);
		switch (spawn_sub_state_step)
		{
		case 0:
			enemy_set_spawn_animation(horse);
			break;
		case 4:
			advance_enemy_spawn_delay(spawn_sub_state_step, horse, p_x_position, p_y_position, p_tile_line, p_angle_x, &sprite_hit_x_position);
			break;
		case 8:
			update_enemy_facing_and_window(horse, p_angle_x, &sprite_hit_x_position);
			break;
		case 12:
			advance_substep_when_animation_ends(horse);
			break;
		case 16:
			consume_spawn_script_flags(horse);
			break;
		case 20:
			set_substep_6_when_animation_ends(horse);
			break;
		case 24:
			enemy_facing_update_if_flagged(spawn_sub_state_step, horse);
			break;
		case 28:
			tick_enemy_state_delay(spawn_sub_state_step, horse, p_x_position, p_y_position, p_tile_line, p_angle_x, &sprite_hit_x_position);
			break;
		case 32:
			enemy_window_check_and_shoot(horse, p_angle_x, &sprite_hit_x_position);
			break;
		}
	}
	*p_angle_y = (*p_angle_y & 0xFFFF0000u) | (sprite_hit_x_position & 0xFFFFu);
}

/* Checks sprite collision for an enemy; if no collision or the tile is not 5, faces the player's
   direction, otherwise sets the enemy's state to 17. */
void enemy_face_or_set_state_seventeen(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_angle_x, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t angle_x = 0, y_position_2 = 0;

	angle_x = x_position;
	fetch_x_offset_0_7 = angle_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_tile_line, p_y_distance, &angle_x, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_line;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 != 5u)
		enemy_face_player_direction(enemy);
	else
		set_object_state_seventeen(enemy);
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (angle_x & 0xFFFFu);
}

/* Sets the enemy's action to 7 at step 0 and sets the angle of its three objects to 0x40 or 0xC0
   according to the side its angle already faces. */
void enemy_face_player_direction(uint32_t enemy)
{
	uint8_t angle = 0;

	OBJECT(enemy)->action = 7u;
	OBJECT(enemy)->step = 0u;
	angle = (uint8_t)((OBJECT(enemy)->angle & 0x80u) + 0x40u);
	OBJECT(enemy)->angle = angle;
	OBJECT(enemy + 0x80u)->angle = angle;
	OBJECT(enemy + 0x100u)->angle = angle;
}

/* Sets the enemy's table pointer according to its kind, clears the high byte of its terrain flags, sets
   the action timer to 1 and advances substep. */
void enemy_set_spawn_animation(uint32_t enemy)
{
	OBJECT(enemy)->table = enemy_spawn_animation_kind_6_part_record_ADDRESS;
	if (OBJECT(enemy)->kind != 6u)
		OBJECT(enemy)->table = enemy_spawn_animation_other_kind_part_record_ADDRESS;
	OBJECT(enemy)->terrain_flags &= 0xFFu;
	OBJECT(enemy)->action_time_byte = TABLE8(rider_motion_records_71, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
	OBJECT(enemy)->action_time_byte = 1u;
	OBJECT(enemy)->sub_step++;
}

/* Counts down the action timer and on expiry advances substep and computes the sprite speeds; if the
   target object's mode is 0 it calls update_enemy_facing_and_spawn. */
void advance_enemy_spawn_delay(uint32_t speed_z, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t object = 0;
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(enemy)->action_time_byte;
	OBJECT(enemy)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
	{
		OBJECT(enemy)->sub_step++;
		update_nearest_player(enemy, p_x_position, p_y_position, p_speed_flag, p_speed_x, p_speed_y, &speed_z, &object);
		if (OBJECT(object)->mode == 0u)
			update_enemy_facing_and_spawn(speed_z, enemy);
	}
}

/* Computes the enemy's facing angle toward the player, then either updates its facing and spawn delay
   or, if the enemy is inside a window region, advances its state and sets its animation. */
void update_enemy_facing_and_window(uint32_t enemy, uint32_t *p_facing_angle, uint32_t *p_speed_component)
{
	uint32_t ignored_2 = 0, inside_window = 0;
	uint8_t aim_angle = 0;
	uint32_t enemy_object = 0, enemy_sprite_offset = 0, ignored = 0, window_offset = 0;

	enemy_object = enemy;
	get_nearest_player_object(enemy_object, &ignored, &enemy_sprite_offset, &ignored_2);
	compute_sprite_facing_from_offset(enemy, enemy_object, enemy_sprite_offset, p_facing_angle, p_speed_component, &window_offset);
	check_group_in_window(enemy, p_speed_component, &window_offset, &inside_window);
	if (inside_window == 0u)
	{
		update_enemy_facing_and_spawn(window_offset, enemy);
		return;
	}
	OBJECT(enemy)->sub_step++;
	aim_angle = OBJECT(enemy)->aim_angle;
	OBJECT(enemy)->angle = aim_angle;
	OBJECT(enemy + 0x80u)->angle = aim_angle;
	OBJECT(enemy + 0x100u)->angle = aim_angle;
	OBJECT(enemy)->animation = 0x2Bu;
	OBJECT(enemy)->animation_flags = 0u;
}

/* When the object's animation flag 4 is set, advances its substep and sets script flag 0x10. */
void advance_substep_when_animation_ends(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->sub_step++;
		OBJECT(object)->script_flags |= 0x10u;
	}
}

/* Consumes the object's script flags: flag 2 sets substep 6; flag 1 clears animation flag 4 on its three
   objects, then sets substep 7 with a difficulty-based timer when flag 0x10 was set, otherwise advances
   substep. */
void consume_spawn_script_flags(uint32_t object)
{
	uint8_t script_flags_at_bit_2 = 0, script_flags_at_bit = 0, script_flags_at_bit_16 = 0;

	script_flags_at_bit_2 = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = script_flags_at_bit_2 & ~2u;
	if ((script_flags_at_bit_2 & 2u) != 0u)
	{
		OBJECT(object)->sub_step = 6u;
		return;
	}
	script_flags_at_bit = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = script_flags_at_bit & ~1u;
	if ((script_flags_at_bit & 1u) == 0u)
		return;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	script_flags_at_bit_16 = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = script_flags_at_bit_16 & 0xEFu;
	if ((script_flags_at_bit_16 & 0x10u) != 0u)
	{
		OBJECT(object)->sub_step = 7u;
		OBJECT(object)->action_time_byte = TABLE8(rider_motion_records_71, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(object)->sub_step++;
}

/* When the object's animation flag 4 is set, sets its substep to 6. */
void set_substep_6_when_animation_ends(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
		OBJECT(object)->sub_step = 6u;
}

/* Updates the enemy's facing direction and spawn delay only when the enemy's flag byte has bit 2 set. */
void enemy_facing_update_if_flagged(uint16_t flags, uint32_t enemy)
{
	if ((OBJECT(enemy)->animation_flags & 4u) == 0u)
		return;
	update_enemy_facing_and_spawn(flags, enemy);
}

/* Updates the enemy's facing direction byte, advances its animation, generates a random seed, and sets
   its spawn delay counter. */
void update_enemy_facing_and_spawn(uint32_t flags, uint32_t enemy)
{
	flags = (flags & ~0xFFu) | OBJECT(enemy)->angle;
	flags = flags & ~0x7Fu;
	flags = (flags & ~0xFFu) | (uint8_t)(flags + 0x40u);
	OBJECT(enemy)->angle = flags;
	OBJECT(enemy + 0x80u)->angle = flags;
	OBJECT(enemy + 0x100u)->angle = flags;
	OBJECT(enemy)->step++;
	OBJECT(enemy)->sub_step = 0u;
	flags = generate_random_seed(flags);
	OBJECT(enemy)->wait = ((uint8_t)flags >> 2) + 0x20u;
}

/* Counts down the action timer and on expiry advances substep and computes the sprite speeds; if the
   target object's mode is 0 it sets substep 6 instead. */
void tick_enemy_state_delay(uint32_t speed_z, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t object = 0;
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(enemy)->action_time_byte;
	OBJECT(enemy)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
	{
		OBJECT(enemy)->sub_step++;
		update_nearest_player(enemy, p_x_position, p_y_position, p_speed_flag, p_speed_x, p_speed_y, &speed_z, &object);
		if (OBJECT(object)->mode == 0u)
			OBJECT(enemy)->sub_step = 6u;
	}
}

/* Computes the enemy's facing toward the player; if outside a window it resets the enemy's state,
   otherwise it copies the facing byte and enters the mounted-shooting state. */
void enemy_window_check_and_shoot(uint32_t enemy, uint32_t *p_facing_angle, uint32_t *p_speed_component)
{
	uint32_t ignored_2 = 0, inside_window = 0;
	uint8_t aim_angle = 0;
	uint32_t enemy_object = 0, ignored = 0, sprite_table_entry = 0;

	enemy_object = enemy;
	get_nearest_player_object(enemy_object, &ignored, &sprite_table_entry, &ignored_2);
	compute_sprite_facing_from_offset(enemy, enemy_object, sprite_table_entry, p_facing_angle, p_speed_component, &ignored);
	check_group_in_window(enemy, p_speed_component, &ignored, &inside_window);
	if (inside_window == 0u)
	{
		OBJECT(enemy)->sub_step = 6u;
		return;
	}
	aim_angle = OBJECT(enemy)->aim_angle;
	OBJECT(enemy)->angle = aim_angle;
	OBJECT(enemy + 0x80u)->angle = aim_angle;
	OBJECT(enemy + 0x100u)->angle = aim_angle;
	OBJECT(enemy)->animation = 0x2Bu;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->sub_step = 3u;
}

/* If the object has not left, dispatches its state to the mounted rider sprite check or the mounted
   horse draw. */
void mounted_rider_state_dispatch(uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_mount)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		switch (OBJECT(object)->step)
		{
		case 0:
			*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			mounted_rider_sprite_check(*p_x_position, y_position, *p_tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_mount);
			break;
		case 1:
			mounted_horse_draw(object, p_x_position, p_tile_number, p_tile_line, p_y_distance, p_updated_x_position, p_mount);
			break;
		}
	}
}

/* Checks for a sprite collision at the mounted rider's position, flips the rider on a miss, or attaches
   the rider to the mount and sets its state on a hit. */
void mounted_rider_sprite_check(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_mount)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint8_t angle = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	refresh_object_layer_flag(rider);
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_tile_line, p_y_distance, &ignored, &ignored_2);
	updated_x_position = x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, &updated_x_position, &y_position_2, p_mount, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_tile_line;
	if (ground_found == 0u)
		enemy_set_flip_direction(rider);
	else if ((uint8_t)probe_tile_kind_0_15 != 0xFu)
		mounted_check_sprite_collision(x_position, y_position, tile_number, rider, p_tile_line, p_y_distance, &updated_x_position, p_mount);
	else
	{
		OBJECT(rider)->link = *p_mount;
		OBJECT(*p_mount)->combat &= 0xCFu;
		OBJECT(*p_mount)->state = 2u;
		OBJECT(*p_mount)->delay_byte = 0u;
		angle = OBJECT(*p_mount)->angle;
		OBJECT(rider)->angle = angle;
		OBJECT(rider + 0x80u)->angle = angle;
		OBJECT(rider + 0x100u)->angle = angle;
		OBJECT(rider)->animation = 0x12u;
		OBJECT(rider)->animation_flags = 0u;
		OBJECT(rider)->step++;
		OBJECT(rider)->sub_step = 0u;
		compute_rider_mount_offset(rider, p_y_distance, &updated_x_position, p_mount);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Computes the rider's position on the mount from the mount's facing and movement, stores the result,
   and returns the facing index, x position, and mount object. */
void compute_rider_mount_offset(uint32_t object, uint32_t *p_facing_index, uint32_t *p_rider_x, uint32_t *p_mount)
{
	uint16_t facing_direction_index = 0, rider_x = 0, y = 0;

	*p_mount = OBJECT(object)->link;
	OBJECT(*p_mount)->link = object;
	facing_direction_index = ((uint8_t)(OBJECT(object)->angle + 8u) >> 4) << 1;
	rider_x = (uint16_t)((int8_t)rider_mount_point_offsets[facing_direction_index] + OBJECT(*p_mount)->x);
	y = (uint16_t)((int8_t)rider_mount_y_by_facing[facing_direction_index] + OBJECT(*p_mount)->y);
	OBJECT(object)->x = rider_x;
	OBJECT(object)->y = y;
	*p_facing_index = OBJECT(object)->angle;
	*p_facing_index = *p_facing_index >> 4;
	OBJECT(object)->draw_order = rider_draw_order_by_facing[*p_facing_index];
	ground_distance_0_7 = *p_facing_index;
	fetch_x_offset_0_7 = rider_x;
	*p_rider_x = (*p_rider_x & 0xFFFF0000u) | rider_x;
}

/* Draws a mounted horse by dispatching its state to the horse update routine and computing the rider's
   offset position on the mount, writing back the resulting facing index and y position. */
void mounted_horse_draw(uint32_t horse, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_tile_line, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_mount)
{
	uint16_t speed_x = (uint16_t)*p_speed_x;
	uint16_t speed_y = (uint16_t)*p_speed_y;
	uint32_t rider_offset_x = 0, rider_offset_y = 0;

	dispatch_horse_state(speed_x, speed_y, horse, p_x_position, p_y_position, p_tile_line);
	compute_rider_mount_offset(horse, &rider_offset_x, &rider_offset_y, p_mount);
	*p_speed_x = rider_offset_x;
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (rider_offset_y & 0xFFFFu);
}

/* Reads the horse's state byte and dispatches to the window-clear check, the jump update, or the
   mounted-enemy sprite update. */
void dispatch_horse_state(uint16_t speed_x, uint16_t speed_y, uint32_t horse, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag)
{
	uint16_t sub_state = 0;

	sub_state = (uint16_t)((uint32_t)(int8_t)OBJECT(horse)->sub_step << 2);
	switch (sub_state)
	{
	case 0:
		check_group_window_clear_state(horse);
		return;
	case 4:
		update_horse_jump_state(speed_x, speed_y, sub_state, horse, p_x_position, p_y_position, p_speed_flag);
		return;
	case 8:
		update_mounted_enemy_sprite(horse);
		return;
	}
}

/* When the group is inside the window, clears the object's wait timer and advances its substep. */
void check_group_window_clear_state(uint32_t group_object)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	check_group_in_window(group_object, &ignored, &ignored_2, &inside_window);
	if (inside_window)
	{
		OBJECT(group_object)->wait = 0u;
		OBJECT(group_object)->sub_step++;
	}
}

/* Ticks a hold timer on the horse; each frame computes sprite speeds and advances the state byte when
   the sprite is not yet free. */
void update_horse_jump_state(uint32_t speed_x, uint32_t speed_y, uint32_t speed_z, uint32_t horse, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag)
{
	uint32_t object = 0;
	uint8_t wait = 0;

	if (OBJECT(horse)->wait != 0u)
	{
		wait = OBJECT(horse)->wait;
		OBJECT(horse)->wait = wait - 1u;
		if (wait == 1u)
		{
			update_nearest_player(horse, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &speed_z, &object);
			if (OBJECT(object)->mode != 0u)
				OBJECT(horse)->sub_step++;
		}
		return;
	}
	update_nearest_player(horse, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &speed_z, &object);
	if (OBJECT(object)->mode != 0u)
		OBJECT(horse)->sub_step++;
}

/* Steps the mounted enemy's sprite frame, copies the facing to linked sprites, checks window proximity
   to adjust the animation, and decrements the state counter. */
void update_mounted_enemy_sprite(uint32_t enemy)
{
	uint32_t ignored_4 = 0, inside_window = 0;
	uint8_t facing_difference = 0;
	uint32_t frame_index = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, linked_object = 0, linked_object_2 = 0, object = 0, sprite_offset = 0;
	uint8_t signed_facing_difference = 0;

	object = enemy;
	get_nearest_player_object(object, &ignored, &sprite_offset, &ignored_4);
	compute_sprite_facing_from_offset(enemy, object, sprite_offset, &ignored_2, &ignored_3, &frame_index);
	OBJECT(object)->target_angle = OBJECT(object)->aim_angle;
	OBJECT(object)->turn_speed = 0x10u;
	frame_index = turn_group_angle_toward_target(frame_index, object);
	OBJECT(enemy)->angle = frame_index;
	OBJECT(enemy + 0x80u)->angle = frame_index;
	OBJECT(enemy + 0x100u)->angle = frame_index;
	OBJECT(enemy)->animation = 0x12u;
	OBJECT(enemy)->animation_flags = 0u;
	linked_object = OBJECT(enemy)->link;
	OBJECT(linked_object)->angle = frame_index;
	OBJECT(linked_object + 0x80u)->angle = frame_index;
	OBJECT(linked_object + 0x100u)->angle = frame_index;
	OBJECT(linked_object)->animation = 0u;
	OBJECT(linked_object)->animation_flags = 0u;
	if (OBJECT(linked_object)->state == 2u)
	{
		check_group_in_window(enemy, &ignored_3, &ignored, &inside_window);
		if (inside_window == 0u)
		{
			OBJECT(enemy)->sub_step--;
			OBJECT(enemy)->wait = 8u;
			return;
		}
		signed_facing_difference = OBJECT(enemy)->target_angle - OBJECT(enemy)->angle;
		facing_difference = signed_facing_difference;
		if ((int8_t)signed_facing_difference < 0)
			facing_difference = (uint8_t)(0u - facing_difference);
		if (facing_difference <= 0x20u)
		{
			OBJECT(enemy)->animation = 0x13u;
			OBJECT(enemy)->animation_flags = 0u;
			linked_object_2 = OBJECT(enemy)->link;
			OBJECT(linked_object_2)->state = 3u;
		}
	}
	OBJECT(enemy)->sub_step--;
	OBJECT(enemy)->wait = 8u;
}

/* Checks for a sprite collision at the dismounting rider's position and transitions the rider to
   landing, falling, or a direction-based state on a hit. */
void dismount_rider_sprite_check(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_mount)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint16_t x_high = 0, y_low = 0, y_position = 0;
	uint32_t ignored = 0, left_caller = 0, object = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_tile_line, p_y_distance, p_updated_x_position, &ignored);
	if (OBJECT(rider)->step == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_updated_x_position, &y_position_2, p_mount, &ground_found, &ignored_2);
		probe_tile_kind_0_15 = *p_tile_line;
		if (ground_found == 0u)
		{
			reset_object_script_state(rider);
			return;
		}
		OBJECT(rider)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->y += *p_y_distance;
		OBJECT(rider)->animation = 1u;
		OBJECT(rider)->animation_flags = 0u;
		OBJECT(rider)->draw_order = 0x20u;
		OBJECT(rider + 0x80u)->draw_order = 0x20u;
		OBJECT(rider + 0x100u)->draw_order = 0x20u;
		OBJECT(rider)->contact_mask |= 0x30u;
		*p_tile_line = (*p_tile_line & ~0xFFu) | 0x40u;
		OBJECT(rider)->angle = *p_tile_line;
		OBJECT(rider + 0x80u)->angle = *p_tile_line;
		OBJECT(rider + 0x100u)->angle = *p_tile_line;
		*p_tile_line = (*p_tile_line & ~0xFFu) | (uint8_t)(0u - *p_tile_line);
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | mem_read16(*p_mount + 0x76u);
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | (uint16_t)(*p_y_distance - OBJECT(rider)->speed);
		ground_distance_0_7 = *p_y_distance;
		object = rider;
		*p_updated_x_position = set_sprite_direction_vector(*p_tile_line, *p_y_distance, object);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_updated_x_position;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	y_position_2 = (uint16_t)tile_number;
	check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_updated_x_position, &y_position_2, p_mount, &ground_found, &ignored_2);
	probe_tile_kind_0_15 = *p_tile_line;
	if (ground_found == 0u)
	{
		set_object_state_six(rider);
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 3u)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->y += *p_y_distance;
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		x_high = probe_y_0_15 & 0xFFFFu;
		y_low = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_rider_landing_surface(x_position, x_high, y_low, tile_number, rider, p_tile_line, p_y_distance, p_updated_x_position, p_mount);
		return;
	}
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_updated_x_position, &y_position_2, p_mount, &ground_found, &ignored_2);
	probe_tile_kind_0_15 = *p_tile_line;
	if (ground_found == 0u)
	{
		reset_object_script_state(rider);
		return;
	}
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(rider)->y += *p_y_distance;
	switch ((uint8_t)probe_tile_kind_0_15)
	{
	case 3:
		*p_tile_line = (*p_tile_line & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
		set_object_state_from_direction(*p_tile_line, rider);
		return;
	case 1:
		set_object_state_facing_right(rider);
		return;
	case 2:
		set_object_state_facing_left(rider);
		return;
	case 4:
		set_object_state_two(rider);
		return;
	case 5:
		set_object_state_seventeen(rider);
		return;
	case 6:
		keep_object_action();
		return;
	case 0:
	case 7:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		set_object_state_one(rider);
		return;
	case 8:
		empty_rider_tile_handler();
		return;
	}
}

/* Does nothing: an empty handler that dismount_rider_sprite_check runs when the probed tile kind is 8. */
void empty_rider_tile_handler(void)
{
}

/* Dispatches on OBJECT(rider)->step: 0 starts the facing direction, 1 updates the direction, 2 checks
   for ground landing, 3 and 4 start cart riding. */
void dispatch_rider_spawn_direction(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot, uint32_t *p_left_caller)
{
	uint16_t seed = 0;

	switch (OBJECT(rider)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		seed = probe_y_0_15 & 0xFFFFu;
		enemy_start_facing_direction(x_position, seed, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 1:
		update_rider_direction(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		enemy_check_ground_landing(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 3:
	case 4:
		*p_left_caller = start_cart_riding(rider, *p_left_caller);
		return;
	}
}

/* Resets the enemy's animation and speeds, sets its facing direction, and checks for a collision to
   possibly randomise a secondary action. */
void enemy_start_facing_direction(uint16_t angle, uint16_t seed, uint32_t map_tile, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint8_t angle_2 = 0;
	uint32_t random_seed = 0, y_position = 0;

	OBJECT(enemy)->step++;
	OBJECT(enemy)->flags &= ~8u;
	OBJECT(enemy)->mirrored = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
	angle_2 = 0x40u;
	if ((OBJECT(enemy)->hit & 0x80u) == 0u)
		angle_2 = (uint8_t)(0u - angle_2);
	OBJECT(enemy)->angle = angle_2;
	OBJECT(enemy + 0x80u)->angle = angle_2;
	OBJECT(enemy + 0x100u)->angle = angle_2;
	OBJECT(enemy)->sub_step = 0u;
	y_position = angle;
	fetch_x_offset_0_7 = y_position;
	random_seed = seed;
	check_sprite_collision(map_tile, enemy, 0u, p_collision_tile, p_y_distance, &y_position, &random_seed, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found)
	{
		random_seed = generate_random_seed(random_seed);
		if ((uint8_t)random_seed >= 0x60u)
		{
			*p_collision_tile = (*p_collision_tile & ~0xFFFFu) | (probe_tile_kind_0_15 & 0x400u);
			*p_collision_tile = (*p_collision_tile & ~0xFFFFu) | ((uint16_t)*p_collision_tile >> 8);
			probe_tile_kind_0_15 = *p_collision_tile;
			OBJECT(enemy)->sub_step = *p_collision_tile;
			OBJECT(enemy)->action_time_byte = m68k_shift(M68K_ROR, (uint16_t)(OBJECT(enemy)->y - 0x18u), 4u, 0u, 16);
		}
	}
	OBJECT(enemy)->animation = 0x24u;
	OBJECT(enemy)->animation_flags = 0u;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks the rider's map collision and updates the facing direction, and when the pending flag is set,
   resets the rider's motion and recomputes the sprite direction vector. */
void update_rider_direction(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t object = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->animation_flags &= ~4u;
		OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
		OBJECT(enemy)->sub_step = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0xE0u;
		if ((int8_t)OBJECT(enemy)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->y_acceleration = -0x40;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x640u;
		ground_distance_0_7 = *p_y_distance;
		object = enemy;
		*p_updated_x_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object);
	}
}

/* Checks the enemy's map and sprite collisions to land it on valid ground, falling and resetting its
   velocity when none is found. */
void enemy_check_ground_landing(uint16_t direction, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_frame_counter, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint16_t sprite_flags = 0;
	uint32_t ignored = 0, object = 0, y_position = 0;
	uint16_t stack = 0, saved_probe_tile_kind_0 = 0;

	if (OBJECT(enemy)->y_speed < -0x700)
	{
		OBJECT(enemy)->y_speed = -0x700;
		OBJECT(enemy)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(enemy)->y_speed >> 8u) >= 0)
	{
		*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | direction;
		fetch_x_offset_0_7 = *p_frame_counter;
		sprite_flags = 0xFFF0u;
		set_part_priorities_from_map_tile(tile_number, sprite_flags, enemy, p_collision_tile, p_collision_distance, p_frame_counter, p_target_slot);
		return;
	}
	if (OBJECT(enemy)->sub_step != 0u && OBJECT(enemy)->action_time_byte <= (uint8_t)m68k_shift(M68K_ROR, OBJECT(enemy)->y, 4u, 0u, 16))
	{
		*p_frame_counter = reset_part_priorities(*p_frame_counter, enemy);
		return;
	}
	*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | direction;
	fetch_x_offset_0_7 = *p_frame_counter;
	sprite_flags = 0xFFF0u;
	set_part_priorities_from_map_tile(tile_number, sprite_flags, enemy, p_collision_tile, p_collision_distance, p_frame_counter, &ignored);
	*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | direction;
	fetch_x_offset_0_7 = *p_frame_counter;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, p_frame_counter, &y_position, p_target_slot, &ground_found, &ignored_2);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found && (uint8_t)probe_tile_kind_0_15 < 8u)
	{
		if ((uint8_t)probe_tile_kind_0_15 == 3u)
		{
			OBJECT(enemy)->x_speed = 0;
			saved_probe_tile_kind_0 = probe_tile_kind_0_15;
			*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			stack = *p_collision_distance;
			*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | direction;
			fetch_x_offset_0_7 = *p_frame_counter;
			y_position = 0xFFE8u;
			check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, p_frame_counter, &y_position, p_target_slot, &ground_found, &ignored_2);
			if (ground_found == 0u || (uint8_t)*p_collision_tile != 3u)
			{
				*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
				probe_tile_kind_0_15 = *p_collision_tile;
				*p_collision_distance = (int16_t)stack;
				ground_distance_0_7 = *p_collision_distance;
				if ((uint8_t)probe_tile_kind_0_15 != 4u)
					OBJECT(enemy)->animation = 0x25u;
				else
					OBJECT(enemy)->animation = 0x21u;
				OBJECT(enemy)->animation_flags = 0u;
				*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(enemy)->y += *p_collision_distance;
				OBJECT(enemy)->x_acceleration = 0;
				OBJECT(enemy)->x_speed = 0;
				OBJECT(enemy)->y_acceleration = 0;
				OBJECT(enemy)->y_speed = 0;
				OBJECT(enemy)->step++;
				OBJECT(enemy)->x_acceleration = 0;
				OBJECT(enemy)->y_acceleration = -0x40;
				*p_collision_tile &= ~0xFFu;
				*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | 0x240u;
				ground_distance_0_7 = *p_collision_distance;
				object = enemy;
				*p_frame_counter = set_sprite_direction_vector(*p_collision_tile, *p_collision_distance, object);
				return;
			}
			*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
			probe_tile_kind_0_15 = *p_collision_tile;
			*p_collision_distance = (int16_t)stack;
			ground_distance_0_7 = *p_collision_distance;
		}
		else if (OBJECT(enemy)->sub_step == 0u || (probe_tile_kind_0_15 & 0x400u) == 0u)
		{
			if ((uint8_t)probe_tile_kind_0_15 != 4u)
				OBJECT(enemy)->animation = 0x25u;
			else
				OBJECT(enemy)->animation = 0x21u;
			OBJECT(enemy)->animation_flags = 0u;
			*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(enemy)->y += *p_collision_distance;
			OBJECT(enemy)->x_acceleration = 0;
			OBJECT(enemy)->x_speed = 0;
			OBJECT(enemy)->y_acceleration = 0;
			OBJECT(enemy)->y_speed = 0;
			OBJECT(enemy)->step++;
			OBJECT(enemy)->x_acceleration = 0;
			OBJECT(enemy)->y_acceleration = -0x40;
			*p_collision_tile &= ~0xFFu;
			*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | 0x240u;
			ground_distance_0_7 = *p_collision_distance;
			object = enemy;
			*p_frame_counter = set_sprite_direction_vector(*p_collision_tile, *p_collision_distance, object);
			return;
		}
	}
}

/* If the object has flag 8 set, switches it to action 0x20 (cart riding) with step and substep cleared
   and returns 1; otherwise returns the caller's value unchanged. */
uint32_t start_cart_riding(uint32_t object, uint32_t left_caller)
{
	uint32_t left_caller_2 = 0;

	if ((OBJECT(object)->flags & 8u) == 0u)
		return left_caller;
	OBJECT(object)->action = 0x20u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->sub_step = 0u;
	left_caller_2 = 1u;
	return left_caller_2;
}

/* Picks the row of a five-entry table by comparing the object's y with the rows and sets the draw order
   of the object's six parts from that row. */
void set_parts_draw_order_by_y(uint32_t object, uint32_t *p_nearest_offset, uint32_t *p_count)
{
	uint8_t draw_order = 0;
	uint16_t count = 0, y = 0;
	uint16_t rows_left = 0;

	y = OBJECT(object)->y;
	*p_nearest_offset = 0u;
	count = 5u;
	do
	{
		if ((int16_t)TABLE16(rider_parts_draw_order_by_y, 0x2u + (uint32_t)(int16_t)*p_nearest_offset) <= (int16_t)y)
			break;
		*p_nearest_offset = (uint16_t)(*p_nearest_offset + 4u);
		rows_left = count - 1u;
		count = rows_left;
	} while (rows_left != 0xFFFFu);
	draw_order = TABLE16(rider_parts_draw_order_by_y, (uint32_t)(int16_t)*p_nearest_offset);
	OBJECT(object)->draw_order = draw_order;
	OBJECT(object + 0x80u)->draw_order = draw_order;
	OBJECT(object + 0x100u)->draw_order = draw_order;
	OBJECT(object + 0x180u)->draw_order = draw_order;
	OBJECT(object + 0x200u)->draw_order = draw_order;
	OBJECT(object + 0x280u)->draw_order = draw_order;
	probe_tile_kind_0_15 = y;
	ground_distance_0_7 = *p_nearest_offset;
	fetch_x_offset_0_7 = count;
	*p_count = (*p_count & 0xFFFF0000u) | count;
}

/* For each of the object's parts that has flag 4 set, sets the colour priority bits to 0x20, or to 0x40
   on stage 6 when the object's y is 0x90 or more. */
void set_parts_colour_priority(uint32_t object)
{
	uint8_t colour = 0;
	uint16_t count = 0;
	uint32_t object_2 = 0;
	uint16_t remaining_parts = 0;

	count = (uint16_t)((int8_t)OBJECT(object)->parts - 1u);
	object_2 = object;
	do
	{
		if ((OBJECT(object_2)->flags & 4u) != 0u)
		{
			colour = OBJECT(object_2)->colour & 0x9Fu;
			if (stage_number != 6u || (int16_t)OBJECT(object)->y < 0x90)
				colour |= 0x20u;
			else
				colour |= 0x40u;
			OBJECT(object_2)->colour = colour;
		}
		object_2 += 0x80u;
		remaining_parts = count - 1u;
		count = remaining_parts;
	} while (remaining_parts != 0xFFFFu);
}

/* Loads the probe offsets from the table, negates the second probe's x when the rider's angle points
   left, then dispatches on OBJECT(rider)->action to the matching map and sprite collision handler. */
void dispatch_rider_state_collision(uint32_t rider, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t second_probe_offset = 0;

	*p_x_position = (*p_x_position & ~0xFFFFu) | rider_state_probe_x;
	probe_x_8_15 = *p_x_position;
	probe_y_0_15 = rider_state_probe_offsets[0];
	second_probe_offset = rider_state_probe_offsets[1];
	second_probe_x_0_15 = second_probe_offset;
	*p_tile_number = (*p_tile_number & ~0xFFFFu) | rider_state_probe_offsets[2];
	probe_tile_number_8_15 = *p_tile_number;
	if ((int8_t)OBJECT(rider)->angle < 0)
		second_probe_x_0_15 = (uint16_t)(0u - second_probe_offset);
	switch (OBJECT(rider)->action)
	{
	case 0:
	case 8:
	case 9:
	case 17:
	case 18:
	case 19:
	case 23:
	case 35:
	case 38:
		rider_update_map_collision(*p_x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 1:
		rider_check_map_sprite_collision(*p_x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 2:
		resolve_rider_wall_contact(*p_x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 3:
		resolve_rider_collision_direction(*p_x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 4:
		rider_handle_ramp_state(*p_x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 5:
		rider_handle_jump_state(*p_x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 6:
		enemy_rider_check_knockback(*p_x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 7:
		enemy_rider_fall_check(*p_x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 10:
		update_rider_dispatch_state(rider, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 11:
	case 20:
		dispatch_rider_window_phase(rider, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 12:
		enemy_rider_window_timeout(*p_x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 13:
		rider_jump_up(*p_x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 14:
		rider_climb_up_check(*p_x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 15:
		rider_climb_down_check(*p_x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 16:
		dispatch_rider_substate(*p_x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 21:
		dispatch_rider_map_substate(rider, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 22:
		enemy_rider_check_recoil(*p_x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 24:
	case 25:
	case 26:
		update_rider_collision(rider, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 27:
	case 28:
	case 29:
		update_explosion_entity(rider, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 30:
	case 31:
		process_rider_collision_substate(*p_x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 32:
	case 33:
		dispatch_rider_motion_substate(*p_x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 34:
		dispatch_rider_action_substate(*p_x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 36:
	case 37:
		dispatch_rider_substate_group(*p_x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
}

/* Updates the rider's map collision and animation, then checks sprite collisions to decide which state
   to enter. */
void rider_update_map_collision(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t y_position = *p_y_position;
	uint32_t ground_found = 0, ignored = 0;
	uint16_t initial_angle = 0, speed = 0, y_position_2 = 0;
	uint32_t left_caller = 0, random_seed = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position_2 = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(x_position, y_position_2, tile_number, rider, p_collision_tile, p_y_distance, &y_position, &random_seed, p_target_slot);
		if (OBJECT(rider)->step != 0u)
		{
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = x_position;
			fetch_x_offset_0_7 = y_position;
			y_position_3 = 0x25u;
			check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &ground_found, &ignored);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 != 5u)
			{
				y_position = (uint16_t)second_probe_x_0_15;
				fetch_x_offset_0_7 = y_position;
				tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				y_position_3 = (uint16_t)tile_number;
				check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &ground_found, &ignored);
				probe_tile_kind_0_15 = *p_collision_tile;
				if (ground_found == 0u)
					enemy_set_state_six(rider);
				else if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
				{
					*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(rider)->y += *p_y_distance;
					x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
					speed = probe_y_0_15 & 0xFFFFu;
					initial_angle = second_probe_x_0_15 & 0xFFFFu;
					tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
					enemy_check_collision_react(x_position, speed, initial_angle, tile_number, rider, p_collision_tile, p_y_distance, &y_position, p_target_slot);
				}
				else
				{
					x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
					y_position = x_position;
					fetch_x_offset_0_7 = y_position;
					y_position_3 = (uint16_t)probe_y_0_15;
					check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &ground_found, &ignored);
					probe_tile_kind_0_15 = *p_collision_tile;
					if (ground_found == 0u)
						enemy_set_state_seven(rider);
					else
					{
						switch ((uint8_t)probe_tile_kind_0_15)
						{
						case 5:
							enemy_set_state_seven(rider);
							break;
						case 3:
							x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
							speed = probe_y_0_15 & 0xFFFFu;
							initial_angle = second_probe_x_0_15 & 0xFFFFu;
							tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
							enemy_check_collision_react(x_position, speed, initial_angle, tile_number, rider, p_collision_tile, p_y_distance, &y_position, p_target_slot);
							break;
						case 6:
							enemy_set_state_five(rider);
							break;
						case 1:
							enemy_set_state_by_direction(rider);
							break;
						case 2:
							enemy_set_state_by_direction_reversed(rider);
							break;
						case 4:
							enemy_set_state_two(rider);
							break;
						case 0:
						case 7:
						case 9:
						case 11:
						case 12:
						case 13:
						case 14:
						case 15:
							start_walk_right_state(rider);
							break;
						case 8:
							start_idle_state(rider);
							break;
						case 10:
							start_clone_from_source(rider, *p_target_slot);
							break;
						}
					}
				}
			}
			else
			{
				*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(rider)->y += *p_y_distance;
				start_walk_left_state(rider);
			}
		}
		else
		{
			OBJECT(rider)->step++;
			OBJECT(rider)->animation = 0u;
			OBJECT(rider)->animation_flags = 0u;
			random_seed = generate_random_seed(random_seed);
			OBJECT(rider)->wait = ((uint8_t)random_seed >> 4) + 1u;
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Sets the object's state to 7 and clears its sub-state and speed fields. */
void enemy_set_state_seven(uint32_t object)
{
	OBJECT(object)->action = 7u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's state to 6 and clears its sub-state and speed fields. */
void enemy_set_state_six(uint32_t object)
{
	OBJECT(object)->action = 6u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Checks for a collision with an obstacle, and if one is found checks again to turn the enemy around or
   reset it. */
void enemy_check_collision_react(uint16_t angle, uint16_t speed, uint16_t initial_angle, uint32_t map_tile, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint8_t angle_2 = 0;
	uint32_t y_position = 0, y_position_2 = 0;

	y_position = initial_angle;
	fetch_x_offset_0_7 = y_position;
	y_position_2 = (uint16_t)(map_tile + 0x48u);
	probe_tile_number_8_15 = map_tile;
	check_sprite_collision(map_tile, enemy, 0u, p_collision_tile, p_y_distance, &y_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || ((uint8_t)probe_tile_kind_0_15 != 6u && (uint8_t)probe_tile_kind_0_15 != 3u))
	{
		OBJECT(enemy)->action = 5u;
		OBJECT(enemy)->step = 0u;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy)->y_acceleration = 0;
		OBJECT(enemy)->y_speed = 0;
	}
	else
	{
		y_position = angle;
		fetch_x_offset_0_7 = y_position;
		y_position_2 = speed;
		probe_tile_number_8_15 = map_tile;
		check_sprite_collision(map_tile, enemy, 0u, p_collision_tile, p_y_distance, &y_position, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
			enemy_set_state_seven(enemy);
		else
		{
			angle_2 = (uint8_t)(0u - OBJECT(enemy)->angle);
			OBJECT(enemy)->angle = angle_2;
			OBJECT(enemy + 0x80u)->angle = angle_2;
			OBJECT(enemy + 0x100u)->angle = angle_2;
			OBJECT(enemy)->action = 1u;
			OBJECT(enemy)->step = 0u;
			OBJECT(enemy)->x_acceleration = 0;
			OBJECT(enemy)->x_speed = 0;
			OBJECT(enemy)->y_acceleration = 0;
			OBJECT(enemy)->y_speed = 0;
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Sets the object's state to 5 and clears its sub-state and speed fields. */
void enemy_set_state_five(uint32_t object)
{
	OBJECT(object)->action = 5u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's state to 4 or 3 depending on whether its direction byte is negative, and clears its
   sub-state and speed fields. */
void enemy_set_state_by_direction(uint32_t object)
{
	if ((int8_t)OBJECT(object)->angle < 0)
	{
		OBJECT(object)->action = 4u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return;
	}
	OBJECT(object)->action = 3u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's state to 3 or 4 depending on whether its direction byte is negative, and clears its
   sub-state and speed fields. */
void enemy_set_state_by_direction_reversed(uint32_t object)
{
	if ((int8_t)OBJECT(object)->angle < 0)
	{
		OBJECT(object)->action = 3u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return;
	}
	OBJECT(object)->action = 4u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's state to 2 and clears its sub-state and speed fields. */
void enemy_set_state_two(uint32_t object)
{
	OBJECT(object)->action = 2u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's action to 0x11 (walking left) and clears its step, speeds and accelerations. */
void start_walk_left_state(uint32_t object)
{
	OBJECT(object)->action = 0x11u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's action to 1 (walking right) and clears its step, speeds and accelerations. */
void start_walk_right_state(uint32_t object)
{
	OBJECT(object)->action = 1u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's action to 0x26 (idle) and clears its step, speeds and accelerations. */
void start_idle_state(uint32_t object)
{
	OBJECT(object)->action = 0x26u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Links the object's second part to the source object, copies the source's x and y fractions, sets
   action 11 and clears the step, speeds and accelerations. */
void start_clone_from_source(uint32_t object, uint32_t source_object)
{
	OBJECT(object + 0x80u)->link = source_object;
	OBJECT(object)->x_fraction = OBJECT(source_object)->x_fraction;
	OBJECT(object)->y_fraction = OBJECT(source_object)->y_fraction;
	OBJECT(object)->action = 0xBu;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Updates the rider's map animations, then checks for a map or sprite collision and sets the rider's
   state and position accordingly. */
void rider_check_map_sprite_collision(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint16_t initial_angle = 0, speed = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object_2 = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, &ignored_2);
	if (OBJECT(object)->step == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
		{
			enemy_set_state_seven(object);
			return;
		}
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->animation = 1u;
		OBJECT(object)->animation_flags = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | OBJECT(object)->angle;
		object_2 = object;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | OBJECT(object_2)->speed;
		ground_distance_0_7 = *p_y_distance;
		*p_updated_x_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_updated_x_position;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	y_position_2 = (uint16_t)tile_number;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		enemy_set_state_six(object);
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		speed = probe_y_0_15 & 0xFFFFu;
		initial_angle = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		enemy_check_collision_react(x_position, speed, initial_angle, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		enemy_set_state_seven(object);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
	apply_offset_to_position(*p_collision_tile, object, *p_target_slot);
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_y_distance;
	switch ((uint8_t)probe_tile_kind_0_15)
	{
	case 5:
		enemy_set_state_six(object);
		return;
	case 3:
	case 6:
		enemy_set_state_five(object);
		return;
	case 1:
		enemy_set_state_by_direction(object);
		return;
	case 2:
		enemy_set_state_by_direction_reversed(object);
		return;
	case 4:
		enemy_set_state_two(object);
		return;
	case 7:
	case 8:
	case 9:
	case 13:
	case 14:
	case 15:
		start_walk_right_state(object);
		return;
	case 10:
		start_clone_from_source(object, *p_target_slot);
		return;
	case 0:
	case 11:
	case 12:
		*p_updated_x_position = handle_group_window_position(*p_updated_x_position, object);
		return;
	}
}

/* Checks whether the group object is at a window: once its wait counter runs out it switches to action
   0x18, otherwise (and outside a window) when timed spawns are halted and no boss is active it turns the
   object toward the screen if x is under 0x50 or over 0x1B0 and restarts walking. */
uint32_t handle_group_window_position(uint32_t x_position, uint32_t object)
{
	uint32_t inside_window = 0;
	uint8_t angle = 0;
	uint32_t ignored = 0;
	uint8_t wait = 0;

	check_group_in_window(object, &x_position, &ignored, &inside_window);
	if (inside_window == 0u || stage_target_matched != 0u)
	{
		if (timed_spawns_halted == 0u || boss_active != 0u)
			return x_position;
		angle = 0x40u;
		if (!X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_LEFT(0x20)))
		{
			angle = 0xC0u;
			if (!X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_RIGHT(0x20)))
			{
				if (angle == OBJECT(object)->angle)
					return x_position;
				OBJECT(object)->angle = angle;
				OBJECT(object + 0x80u)->angle = angle;
				OBJECT(object + 0x100u)->angle = angle;
				OBJECT(object)->action = 1u;
				OBJECT(object)->step = 0u;
				OBJECT(object)->x_acceleration = 0;
				OBJECT(object)->x_speed = 0;
				OBJECT(object)->y_acceleration = 0;
				OBJECT(object)->y_speed = 0;
				return x_position;
			}
			return x_position;
		}
		if (angle == OBJECT(object)->angle)
			return x_position;
		OBJECT(object)->angle = angle;
		OBJECT(object + 0x80u)->angle = angle;
		OBJECT(object + 0x100u)->angle = angle;
		OBJECT(object)->action = 1u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return x_position;
	}
	if (OBJECT(object)->wait == 0u)
	{
		OBJECT(object)->action = 0x18u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return x_position;
	}
	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait != 1u)
	{
		if (timed_spawns_halted == 0u || boss_active != 0u)
			return x_position;
		angle = 0x40u;
		if (!X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_LEFT(0x20)))
		{
			angle = 0xC0u;
			if (!X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_RIGHT(0x20)))
			{
				if (angle == OBJECT(object)->angle)
					return x_position;
				OBJECT(object)->angle = angle;
				OBJECT(object + 0x80u)->angle = angle;
				OBJECT(object + 0x100u)->angle = angle;
				OBJECT(object)->action = 1u;
				OBJECT(object)->step = 0u;
				OBJECT(object)->x_acceleration = 0;
				OBJECT(object)->x_speed = 0;
				OBJECT(object)->y_acceleration = 0;
				OBJECT(object)->y_speed = 0;
				return x_position;
			}
			return x_position;
		}
		if (angle == OBJECT(object)->angle)
			return x_position;
		OBJECT(object)->angle = angle;
		OBJECT(object + 0x80u)->angle = angle;
		OBJECT(object + 0x100u)->angle = angle;
		OBJECT(object)->action = 1u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return x_position;
	}
	OBJECT(object)->action = 0x18u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	return x_position;
}

/* Resolves the rider's map collision by checking sprite and map hits at several probe points and sets
   the object's state, direction and position accordingly. */
void resolve_rider_wall_contact(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint8_t angle = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object_2 = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, &ignored, &ignored_2);
	if (OBJECT(object)->step == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_y_position = (*p_y_position & ~0xFFFFu) | x_position;
		fetch_x_offset_0_7 = *p_y_position;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
		{
			enemy_set_state_seven(object);
			return;
		}
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->animation = 2u;
		OBJECT(object)->animation_flags = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | OBJECT(object)->angle;
		object_2 = object;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | OBJECT(object_2)->speed;
		ground_distance_0_7 = *p_y_distance;
		*p_y_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_y_position;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	y_position_3 = (uint16_t)tile_number;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		OBJECT(object)->action = 6u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
		fetch_x_offset_0_7 = *p_y_position;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		y_position_3 = (uint16_t)(tile_number + 0x48u);
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found && ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u))
		{
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			*p_y_position = (*p_y_position & ~0xFFFFu) | x_position;
			fetch_x_offset_0_7 = *p_y_position;
			y_position_3 = (uint16_t)probe_y_0_15;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (ground_found == 0u)
			{
				enemy_set_state_seven(object);
				return;
			}
			angle = (uint8_t)(0u - OBJECT(object)->angle);
			OBJECT(object)->angle = angle;
			OBJECT(object + 0x80u)->angle = angle;
			OBJECT(object + 0x100u)->angle = angle;
			OBJECT(object)->action = 2u;
			OBJECT(object)->step = 0u;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			return;
		}
		OBJECT(object)->action = 0x16u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return;
	}
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_y_position = (*p_y_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_y_position;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		enemy_set_state_seven(object);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
	apply_offset_to_position(*p_collision_tile, object, *p_target_slot);
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_y_distance;
	switch ((uint8_t)probe_tile_kind_0_15)
	{
	case 5:
		enemy_set_state_seven(object);
		return;
	case 1:
		enemy_set_state_by_direction(object);
		return;
	case 2:
		enemy_set_state_by_direction_reversed(object);
		return;
	case 0:
	case 7:
	case 9:
	case 10:
	case 11:
	case 13:
	case 14:
	case 15:
		start_walk_right_state(object);
		return;
	case 8:
		start_idle_state(object);
		return;
	case 12:
		start_clone_from_source(object, *p_target_slot);
		return;
	case 3:
	case 6:
		start_shoot_state(object);
		return;
	case 4:
		*p_y_position = handle_window_group_position(*p_y_position, object);
		return;
	}
}

/* Sets the object's action to 0x16 (shooting) and clears its step, speeds and accelerations. */
void start_shoot_state(uint32_t object)
{
	OBJECT(object)->action = 0x16u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Passes the group object's position through the window position handler. */
uint32_t handle_window_group_position(uint32_t x_position, uint32_t group_object)
{
	return handle_group_window_position(x_position, group_object);
}

/* Checks the rider's landing on a surface or sprite, nudges the position up when no ground is found
   below, and sets the resulting state such as walking, idle, climbing, or cloning. */
void resolve_rider_collision_direction(uint16_t angle, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint16_t adjusted_probe_y = 0, initial_angle = 0, speed = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object_2 = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	angle = (angle & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(angle, y_position, tile_number, object, p_collision_tile, p_distance, p_y_position, &ignored_2, &ignored);
	if (OBJECT(object)->step == 0u)
	{
		angle = (angle & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_y_position = (*p_y_position & ~0xFFFFu) | angle;
		fetch_x_offset_0_7 = *p_y_position;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_distance, p_y_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
		{
			enemy_set_state_seven(object);
			return;
		}
		OBJECT(object)->step++;
		*p_distance = (*p_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_distance;
		OBJECT(object)->animation = 3u;
		OBJECT(object)->animation_flags = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x20u;
		if ((int8_t)OBJECT(object)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		object_2 = object;
		*p_distance = (*p_distance & ~0xFFFFu) | OBJECT(object_2)->speed;
		ground_distance_0_7 = *p_distance;
		*p_y_position = set_sprite_direction_vector(*p_collision_tile, *p_distance, object_2);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_y_position;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	y_position_3 = (uint16_t)tile_number;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_distance, p_y_position, &y_position_3, &ignored, &ground_found, &ignored_3);
	if (ground_found && (uint8_t)*p_collision_tile == 3u)
	{
		angle = (angle & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		speed = probe_y_0_15 & 0xFFFFu;
		initial_angle = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		enemy_check_collision_react(angle, speed, initial_angle, tile_number, object, p_collision_tile, p_distance, p_y_position, p_target_slot);
		return;
	}
	angle = (angle & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_y_position = (*p_y_position & ~0xFFFFu) | angle;
	fetch_x_offset_0_7 = *p_y_position;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_distance, p_y_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		adjusted_probe_y = (uint16_t)(probe_y_0_15 - 8u);
		probe_y_0_15 = adjusted_probe_y;
		angle = (angle & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_y_position = (*p_y_position & ~0xFFFFu) | angle;
		fetch_x_offset_0_7 = *p_y_position;
		y_position_3 = adjusted_probe_y;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_distance, p_y_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
		{
			enemy_set_state_seven(object);
			return;
		}
		OBJECT(object)->y -= 8u;
	}
	*p_distance = (*p_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_distance;
	switch ((uint8_t)probe_tile_kind_0_15)
	{
	case 5:
		enemy_set_state_seven(object);
		return;
	case 3:
	case 6:
		enemy_set_state_five(object);
		return;
	case 4:
		enemy_set_state_two(object);
		return;
	case 0:
	case 7:
	case 9:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		start_walk_right_state(object);
		return;
	case 8:
		start_idle_state(object);
		return;
	case 10:
		start_clone_from_source(object, *p_target_slot);
		return;
	case 1:
		*p_y_position = handle_left_window_group(*p_y_position, object);
		return;
	case 2:
		*p_y_position = handle_right_window_group(*p_y_position, object);
		return;
	}
}

/* When the group faces left, resets its state and timers; otherwise delegates to the window position
   handler. */
uint32_t handle_left_window_group(uint32_t x_position, uint32_t group_object)
{
	if ((int8_t)OBJECT(group_object)->angle >= 0)
		return handle_group_window_position(x_position, group_object);
	OBJECT(group_object)->action = 4u;
	OBJECT(group_object)->step = 0u;
	OBJECT(group_object)->x_acceleration = 0;
	OBJECT(group_object)->x_speed = 0;
	OBJECT(group_object)->y_acceleration = 0;
	OBJECT(group_object)->y_speed = 0;
	return x_position;
}

/* When the group faces right, resets its state and timers; otherwise delegates to the window position
   handler. */
uint32_t handle_right_window_group(uint32_t x_position, uint32_t group_object)
{
	if ((int8_t)OBJECT(group_object)->angle < 0)
		return handle_group_window_position(x_position, group_object);
	OBJECT(group_object)->action = 4u;
	OBJECT(group_object)->step = 0u;
	OBJECT(group_object)->x_acceleration = 0;
	OBJECT(group_object)->x_speed = 0;
	OBJECT(group_object)->y_acceleration = 0;
	OBJECT(group_object)->y_speed = 0;
	return x_position;
}

/* Handles the rider's ramp state by checking map and sprite collisions, adjusting position and speed,
   and transitioning to walking, idle, jumping, or a window group based on the collision type. */
void rider_handle_ramp_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint16_t adjusted_y_position = 0, initial_angle = 0, speed = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object_2 = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_collision_distance, p_updated_x_position, &ignored_2, &ignored);
	if (OBJECT(object)->step == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
		{
			enemy_set_state_seven(object);
			return;
		}
		OBJECT(object)->step++;
		*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_collision_distance;
		OBJECT(object)->animation = 4u;
		OBJECT(object)->animation_flags = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x60u;
		if ((int8_t)OBJECT(object)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		object_2 = object;
		*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | OBJECT(object_2)->speed;
		ground_distance_0_7 = *p_collision_distance;
		*p_updated_x_position = set_sprite_direction_vector(*p_collision_tile, *p_collision_distance, object_2);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_updated_x_position;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	y_position_2 = (uint16_t)tile_number;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_2, &ignored, &ground_found, &ignored_3);
	if (ground_found && (uint8_t)*p_collision_tile == 3u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		speed = probe_y_0_15 & 0xFFFFu;
		initial_angle = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		enemy_check_collision_react(x_position, speed, initial_angle, tile_number, object, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
		return;
	}
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		adjusted_y_position = (uint16_t)(probe_y_0_15 - 8u);
		probe_y_0_15 = adjusted_y_position;
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_2 = adjusted_y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
		{
			enemy_set_state_seven(object);
			return;
		}
		OBJECT(object)->y -= 8u;
	}
	*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_collision_distance;
	switch ((uint8_t)probe_tile_kind_0_15)
	{
	case 5:
		enemy_set_state_seven(object);
		return;
	case 3:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		speed = probe_y_0_15 & 0xFFFFu;
		initial_angle = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		enemy_check_collision_react(x_position, speed, initial_angle, tile_number, object, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
		return;
	case 6:
		enemy_set_state_five(object);
		return;
	case 4:
		enemy_set_state_two(object);
		return;
	case 0:
	case 7:
	case 9:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		start_walk_right_state(object);
		return;
	case 8:
		start_idle_state(object);
		return;
	case 10:
		start_clone_from_source(object, *p_target_slot);
		return;
	case 1:
		*p_updated_x_position = handle_right_window_group_slow(*p_updated_x_position, object);
		return;
	case 2:
		*p_updated_x_position = handle_left_window_group_slow(*p_updated_x_position, object);
		return;
	}
}

/* When the group faces right, sets state 3 and resets timers; otherwise delegates to the window position
   handler. */
uint32_t handle_right_window_group_slow(uint32_t x_position, uint32_t group_object)
{
	if ((int8_t)OBJECT(group_object)->angle < 0)
		return handle_group_window_position(x_position, group_object);
	OBJECT(group_object)->action = 3u;
	OBJECT(group_object)->step = 0u;
	OBJECT(group_object)->x_acceleration = 0;
	OBJECT(group_object)->x_speed = 0;
	OBJECT(group_object)->y_acceleration = 0;
	OBJECT(group_object)->y_speed = 0;
	return x_position;
}

/* When the group faces left, sets state 3 and resets timers; otherwise delegates to the window position
   handler. */
uint32_t handle_left_window_group_slow(uint32_t x_position, uint32_t group_object)
{
	if ((int8_t)OBJECT(group_object)->angle >= 0)
		return handle_group_window_position(x_position, group_object);
	OBJECT(group_object)->action = 3u;
	OBJECT(group_object)->step = 0u;
	OBJECT(group_object)->x_acceleration = 0;
	OBJECT(group_object)->x_speed = 0;
	OBJECT(group_object)->y_acceleration = 0;
	OBJECT(group_object)->y_speed = 0;
	return x_position;
}

/* Handles the rider's jump state by checking map and sprite collisions at the current position, then
   initiating a jump, checking for landing, or resolving the landing based on the jump phase counter. */
void rider_handle_jump_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t fallback_x = 0, secondary_angle = 0, speed = 0, target_y = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
	switch (OBJECT(object)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		speed = probe_y_0_15 & 0xFFFFu;
		secondary_angle = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		enemy_check_collision_jump(x_position, speed, secondary_angle, tile_number, object, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		target_y = probe_y_0_15 & 0xFFFFu;
		fallback_x = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		enemy_check_jump_landing(x_position, target_y, fallback_x, tile_number, object, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		target_y = probe_y_0_15 & 0xFFFFu;
		enemy_resolve_landing(x_position, target_y, tile_number, object, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks for a collision and if one is found checks for a second obstacle ahead, then jumps upward with
   the appropriate speed. */
void enemy_check_collision_jump(uint16_t angle, uint16_t speed, uint16_t secondary_angle, uint32_t map_tile, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t object = 0, second_check_x = 0, y_position = 0;

	*p_y_position = (*p_y_position & ~0xFFFFu) | angle;
	fetch_x_offset_0_7 = *p_y_position;
	y_position = speed;
	probe_tile_number_8_15 = map_tile;
	check_sprite_collision(map_tile, enemy, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		enemy_set_state_seven(enemy);
		return;
	}
	OBJECT(enemy)->step++;
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(enemy)->y += *p_y_distance;
	OBJECT(enemy)->animation = 5u;
	OBJECT(enemy)->animation_flags = 0u;
	second_check_x = secondary_angle;
	fetch_x_offset_0_7 = second_check_x;
	y_position = (uint16_t)(map_tile + 0x28u);
	check_sprite_collision(map_tile, enemy, 0u, p_collision_tile, p_y_distance, &second_check_x, &y_position, p_target_slot, &ground_found, &ignored);
	if (ground_found)
	{
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 8u;
		if ((int8_t)OBJECT(enemy)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->y_acceleration = -0x40;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x640u;
		ground_distance_0_7 = *p_y_distance;
		object = enemy;
		*p_y_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | 8u;
	if ((int8_t)OBJECT(enemy)->angle < 0)
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->y_acceleration = -0x40;
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x540u;
	ground_distance_0_7 = *p_y_distance;
	object = enemy;
	*p_y_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object);
}

/* Checks the enemy's jump arc against the map and sprites, landing on valid tiles or falling to the
   ground and resetting its velocity. */
void enemy_check_jump_landing(uint16_t target_x, uint16_t target_y, uint16_t fallback_x, uint32_t target_tile, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_adjusted_x, uint32_t *p_target_slot)
{
	uint32_t adjusted_x = *p_adjusted_x;
	uint32_t carry = 0, ignored_2 = 0;
	uint32_t ignored = 0, y_position = 0;
	uint16_t stack = 0;

	check_group_in_window(enemy, &adjusted_x, &ignored, &carry);
	if (carry && OBJECT(enemy)->wait != 0u)
		OBJECT(enemy)->wait--;
	if (OBJECT(enemy)->y_speed < -0x700)
	{
		OBJECT(enemy)->y_speed = -0x700;
		OBJECT(enemy)->y_acceleration = 0;
	}
	if (OBJECT(enemy)->y_speed < 0)
	{
		OBJECT(enemy)->animation_flags &= ~4u;
		OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
		adjusted_x = target_x;
		fetch_x_offset_0_7 = adjusted_x;
		y_position = 0x25u;
		probe_tile_number_8_15 = target_tile;
		check_sprite_collision(target_tile, enemy, 0u, p_collision_tile, p_collision_distance, &adjusted_x, &y_position, p_target_slot, &carry, &ignored_2);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 5u)
		{
			adjusted_x = fallback_x;
			fetch_x_offset_0_7 = adjusted_x;
			y_position = (uint16_t)target_tile;
			probe_tile_number_8_15 = target_tile;
			check_sprite_collision(target_tile, enemy, 0u, p_collision_tile, p_collision_distance, &adjusted_x, &y_position, p_target_slot, &carry, &ignored_2);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (carry && ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u))
				OBJECT(enemy)->x_speed = 0;
			if (stage_number != 4u || (int16_t)OBJECT(enemy)->y >= 0x10)
			{
				adjusted_x = target_x;
				fetch_x_offset_0_7 = adjusted_x;
				y_position = target_y;
				probe_tile_number_8_15 = target_tile;
				check_sprite_collision(target_tile, enemy, 0u, p_collision_tile, p_collision_distance, &adjusted_x, &y_position, p_target_slot, &carry, &ignored_2);
				probe_tile_kind_0_15 = *p_collision_tile;
				if (carry && (uint8_t)probe_tile_kind_0_15 != 5u)
				{
					if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
					{
						*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						stack = *p_collision_distance;
						adjusted_x = target_x;
						fetch_x_offset_0_7 = adjusted_x;
						y_position = (uint16_t)(target_y - 8u);
						probe_tile_number_8_15 = target_tile;
						check_sprite_collision(target_tile, enemy, 0u, p_collision_tile, p_collision_distance, &adjusted_x, &y_position, p_target_slot, &carry, &ignored_2);
						probe_tile_kind_0_15 = *p_collision_tile;
						if (carry == 0u || ((uint8_t)probe_tile_kind_0_15 != 6u && (uint8_t)probe_tile_kind_0_15 != 3u))
						{
							*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | stack;
							ground_distance_0_7 = *p_collision_distance;
							*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
							OBJECT(enemy)->y += *p_collision_distance;
							OBJECT(enemy)->x_acceleration = 0;
							OBJECT(enemy)->x_speed = 0;
							OBJECT(enemy)->y_acceleration = 0;
							OBJECT(enemy)->y_speed = 0;
							OBJECT(enemy)->step++;
							OBJECT(enemy + 0x100u)->flags |= 0x40u;
						}
						else
						{
							*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | stack;
							ground_distance_0_7 = *p_collision_distance;
						}
					}
					else
					{
						*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						OBJECT(enemy)->y += *p_collision_distance;
						OBJECT(enemy)->x_acceleration = 0;
						OBJECT(enemy)->x_speed = 0;
						OBJECT(enemy)->y_acceleration = 0;
						OBJECT(enemy)->y_speed = 0;
						OBJECT(enemy)->step++;
						OBJECT(enemy + 0x100u)->flags |= 0x40u;
					}
				}
			}
			else
				start_special_state(enemy);
		}
		else
		{
			*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(enemy)->y += *p_collision_distance;
			start_walk_left_state(enemy);
		}
	}
	*p_adjusted_x = (*p_adjusted_x & 0xFFFF0000u) | (adjusted_x & 0xFFFFu);
}

/* Pins the object at y 0x10, sets flag 0x20, clears its top combat bits and low combat_detail bits,
   copies its facing into hit, and switches it to action 0x20 with step, speeds and accelerations
   cleared. */
void start_special_state(uint32_t object)
{
	OBJECT(object)->y = 0x10u;
	OBJECT(object)->flags |= 0x20u;
	OBJECT(object)->combat &= 0x3Fu;
	OBJECT(object)->combat_detail &= ~0xFu;
	OBJECT(object)->hit = (OBJECT(object)->angle & ~0xFu) | 1u;
	OBJECT(object)->action = 0x20u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* After a jump, checks the tile the enemy lands on and adds the ground distance to y, then sets state 7
   when blocked, idle, the clone start, or action 14 (action 15 for tile kind 4). */
void enemy_resolve_landing(uint16_t target_x, uint16_t target_y, uint32_t target_tile, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_adjusted_x, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t adjusted_x = 0, y_position = 0;

	adjusted_x = target_x;
	fetch_x_offset_0_7 = adjusted_x;
	y_position = target_y;
	check_sprite_collision(target_tile, enemy, 0u, p_collision_tile, p_collision_distance, &adjusted_x, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		enemy_set_state_seven(enemy);
	else
	{
		*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->y += *p_collision_distance;
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 5:
			enemy_set_state_seven(enemy);
			break;
		case 8:
			start_idle_state(enemy);
			break;
		case 10:
			start_clone_from_source(enemy, *p_target_slot);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			enemy_set_state_fourteen(enemy);
			break;
		case 4:
			enemy_set_state_fifteen(enemy);
			break;
		}
	}
	*p_adjusted_x = (*p_adjusted_x & 0xFFFF0000u) | (adjusted_x & 0xFFFFu);
}

/* Sets the object's action to 14 and clears its step, speeds and accelerations. */
void enemy_set_state_fourteen(uint32_t object)
{
	OBJECT(object)->action = 0xEu;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's action to 15 and clears its step, speeds and accelerations. */
void enemy_set_state_fifteen(uint32_t object)
{
	OBJECT(object)->action = 0xFu;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Updates the rider's map direction, then checks for a sprite hit with recoil or drifts and sets landing
   state depending on its sub-state. */
void enemy_rider_check_recoil(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch (OBJECT(enemy)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_sprite_hit_recoil(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		enemy_drift_and_check_landing(x_position, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		enemy_set_landing_state(x_position, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks a sprite collision at the given position; on a hit it advances the step, plays animation 0x16
   and launches the object with speed 0x640 away from its facing, otherwise sets action 7. */
void check_sprite_hit_recoil(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_x_target, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t object_2 = 0, y_position_2 = 0;

	*p_x_target = (*p_x_target & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_x_target;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, p_x_target, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_line;
	if (ground_found == 0u)
	{
		enemy_set_state_seven(object);
		return;
	}
	OBJECT(object)->step++;
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_y_distance;
	OBJECT(object)->animation = 0x16u;
	OBJECT(object)->animation_flags = 0u;
	*p_tile_line = (*p_tile_line & ~0xFFu) | 8u;
	if ((int8_t)OBJECT(object)->angle < 0)
		*p_tile_line = (*p_tile_line & ~0xFFu) | (uint8_t)(0u - *p_tile_line);
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x640u;
	ground_distance_0_7 = *p_y_distance;
	object_2 = object;
	*p_x_target = set_sprite_direction_vector(*p_tile_line, *p_y_distance, object_2);
}

/* Moves the enemy with drift and checks its jump arc against the map and sprites to find a landing
   position. */
void enemy_drift_and_check_landing(uint16_t direction, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_frame_counter, uint32_t *p_target_slot)
{
	uint16_t fallback_x = 0, target_y = 0;

	move_object_with_drift(enemy);
	direction = (direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	target_y = probe_y_0_15 & 0xFFFFu;
	fallback_x = second_probe_x_0_15 & 0xFFFFu;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	enemy_check_jump_landing(direction, target_y, fallback_x, tile_number, enemy, p_collision_tile, p_collision_distance, p_frame_counter, p_target_slot);
}

/* Unless the object's third part has flag 0x40 set, moves that part's sprite position by the scroll
   movement of layer A, or of layer B when contact_mask bit 0x20 is set, so it follows the layer it
   stands on. */
void move_object_with_drift(uint32_t object)
{
	if ((OBJECT(object + 0x100u)->flags & 0x40u) != 0u)
		return;
	if ((OBJECT(object)->contact_mask & 0x20u) == 0u)
	{
		OBJECT(object + 0x100u)->sprite_y += layer_a_moved_y;
		OBJECT(object + 0x100u)->sprite_x += 0u - layer_a_moved_x;
		return;
	}
	OBJECT(object + 0x100u)->sprite_y += layer_b_moved_y;
	OBJECT(object + 0x100u)->sprite_x += 0u - layer_b_moved_x;
}

/* Resolves the enemy's landing state based on the tile it lands on, setting it to idle, walking, or a
   special state. */
void enemy_set_landing_state(uint16_t direction, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_frame_counter, uint32_t *p_target_slot)
{
	uint16_t target_y = 0;

	direction = (direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	target_y = probe_y_0_15 & 0xFFFFu;
	enemy_resolve_landing(direction, target_y, tile_number, enemy, p_collision_tile, p_collision_distance, p_frame_counter, p_target_slot);
}

/* Updates the rider's map direction, then checks for a sprite hit with knockback, checks windows and
   collisions, or sets state based on the tile hit. */
void enemy_rider_check_knockback(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t alternate_x = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch (OBJECT(enemy)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_sprite_hit_knockback(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		alternate_x = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		enemy_check_window_and_collide(x_position, y_position, alternate_x, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		enemy_check_collision_set_state(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks a sprite collision at the given position; on a hit it advances the step, plays animation 6 and
   launches the object with speed 0x380, or 0x640 on stage 5 once the stage target is matched, otherwise
   sets action 7. */
void check_sprite_hit_knockback(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_x_target, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t object_2 = 0, y_position_2 = 0;

	*p_x_target = (*p_x_target & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_x_target;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, p_x_target, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_line;
	if (ground_found == 0u)
	{
		enemy_set_state_seven(object);
		return;
	}
	OBJECT(object)->step++;
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_y_distance;
	OBJECT(object)->animation = 6u;
	OBJECT(object)->animation_flags = 0u;
	if (stage_number != 5u || stage_target_matched == 0u)
	{
		*p_tile_line = (*p_tile_line & ~0xFFu) | 0xCu;
		if ((int8_t)OBJECT(object)->angle < 0)
			*p_tile_line = (*p_tile_line & ~0xFFu) | (uint8_t)(0u - *p_tile_line);
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = -0x40;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x380u;
		ground_distance_0_7 = *p_y_distance;
		object_2 = object;
		*p_x_target = set_sprite_direction_vector(*p_tile_line, *p_y_distance, object_2);
		return;
	}
	*p_tile_line = (*p_tile_line & ~0xFFu) | 0x10u;
	if ((int8_t)OBJECT(object)->angle < 0)
		*p_tile_line = (*p_tile_line & ~0xFFu) | (uint8_t)(0u - *p_tile_line);
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x640u;
	ground_distance_0_7 = *p_y_distance;
	object_2 = object;
	*p_x_target = set_sprite_direction_vector(*p_tile_line, *p_y_distance, object_2);
}

/* Checks whether the enemy is in a window region and performs sprite collision checks at several
   offsets, adjusting its movement and landing state based on what it hits. */
void enemy_check_window_and_collide(uint16_t x_position, uint16_t y_position, uint16_t alternate_x, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_collision_y, uint32_t *p_target_slot)
{
	uint32_t collision_y = *p_collision_y;
	uint32_t carry = 0, ignored_2 = 0;
	uint32_t ignored = 0, y_position_2 = 0;
	uint16_t stack = 0;

	check_group_in_window(enemy, &collision_y, &ignored, &carry);
	if (carry && OBJECT(enemy)->wait != 0u)
		OBJECT(enemy)->wait--;
	if (OBJECT(enemy)->y_speed < -0x700)
	{
		OBJECT(enemy)->y_speed = -0x700;
		OBJECT(enemy)->y_acceleration = 0;
	}
	if (OBJECT(enemy)->y_speed < 0)
	{
		OBJECT(enemy)->animation_flags &= ~4u;
		OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
		collision_y = x_position;
		fetch_x_offset_0_7 = collision_y;
		y_position_2 = 0x25u;
		probe_tile_number_8_15 = tile_number;
		check_sprite_collision(tile_number, enemy, 0u, p_tile_line, p_y_distance, &collision_y, &y_position_2, p_target_slot, &carry, &ignored_2);
		probe_tile_kind_0_15 = *p_tile_line;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 5u)
		{
			collision_y = alternate_x;
			fetch_x_offset_0_7 = collision_y;
			y_position_2 = (uint16_t)tile_number;
			probe_tile_number_8_15 = tile_number;
			check_sprite_collision(tile_number, enemy, 0u, p_tile_line, p_y_distance, &collision_y, &y_position_2, p_target_slot, &carry, &ignored_2);
			probe_tile_kind_0_15 = *p_tile_line;
			if (carry && ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u))
				OBJECT(enemy)->x_speed = 0;
			if (stage_number != 4u || (int16_t)OBJECT(enemy)->y >= 0x10)
			{
				collision_y = x_position;
				fetch_x_offset_0_7 = collision_y;
				y_position_2 = y_position;
				probe_tile_number_8_15 = tile_number;
				check_sprite_collision(tile_number, enemy, 0u, p_tile_line, p_y_distance, &collision_y, &y_position_2, p_target_slot, &carry, &ignored_2);
				probe_tile_kind_0_15 = *p_tile_line;
				if (carry && (uint8_t)probe_tile_kind_0_15 != 5u)
				{
					if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
					{
						*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						stack = *p_y_distance;
						collision_y = x_position;
						fetch_x_offset_0_7 = collision_y;
						y_position_2 = (uint16_t)(y_position - 8u);
						probe_tile_number_8_15 = tile_number;
						check_sprite_collision(tile_number, enemy, 0u, p_tile_line, p_y_distance, &collision_y, &y_position_2, p_target_slot, &carry, &ignored_2);
						probe_tile_kind_0_15 = *p_tile_line;
						if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
						{
							*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
							ground_distance_0_7 = *p_y_distance;
							*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
							OBJECT(enemy)->y += *p_y_distance;
							OBJECT(enemy)->x_acceleration = 0;
							OBJECT(enemy)->x_speed = 0;
							OBJECT(enemy)->y_acceleration = 0;
							OBJECT(enemy)->y_speed = 0;
							OBJECT(enemy)->step++;
						}
						else
						{
							*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
							ground_distance_0_7 = *p_y_distance;
						}
					}
					else
					{
						*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						OBJECT(enemy)->y += *p_y_distance;
						OBJECT(enemy)->x_acceleration = 0;
						OBJECT(enemy)->x_speed = 0;
						OBJECT(enemy)->y_acceleration = 0;
						OBJECT(enemy)->y_speed = 0;
						OBJECT(enemy)->step++;
					}
				}
			}
			else
				start_special_state(enemy);
		}
		else
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(enemy)->y += *p_y_distance;
			start_walk_left_state(enemy);
		}
	}
	*p_collision_y = (*p_collision_y & 0xFFFF0000u) | (collision_y & 0xFFFFu);
}

/* Does one sprite collision check at the given position and sets the action from the tile kind hit:
   state 7 when blocked, idle, the clone start, or action 14 (action 15 for tile kind 4). */
void enemy_check_collision_set_state(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_collision_y, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t collision_y = 0, y_position_2 = 0;

	collision_y = x_position;
	fetch_x_offset_0_7 = collision_y;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_tile_line, p_y_distance, &collision_y, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_line;
	if (ground_found == 0u)
		enemy_set_state_seven(enemy);
	else
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->y += *p_y_distance;
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 5:
			enemy_set_state_seven(enemy);
			break;
		case 8:
			start_idle_state(enemy);
			break;
		case 10:
			start_clone_from_source(enemy, *p_target_slot);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			enemy_set_state_fourteen(enemy);
			break;
		case 4:
			enemy_set_state_fifteen(enemy);
			break;
		}
	}
	*p_collision_y = (*p_collision_y & 0xFFFF0000u) | (collision_y & 0xFFFFu);
}

/* Updates the rider's map direction, then dispatches on OBJECT(enemy)->step: 0 starts the fall, 1 checks
   for ground below while falling, 2 picks the next state from the tile it landed on. */
void enemy_rider_fall_check(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		switch (OBJECT(enemy)->step)
		{
		case 0:
			start_enemy_fall(enemy);
			break;
		case 1:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			check_fall_ground(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
			break;
		case 2:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			check_transition_tile(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
			break;
		}
	}
}

/* Advances the step, plays animation 7, stops the object's horizontal and vertical speed and sets the
   vertical acceleration to -0x40 so it starts to fall. */
void start_enemy_fall(uint32_t object)
{
	OBJECT(object)->step++;
	OBJECT(object)->animation = 7u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_speed = 0;
	OBJECT(object)->y_acceleration = -0x40;
}

/* Clamps the falling speed to -0x700, then probes for ground: kind 5 at the first probe puts the object
   into the walking-left state, and a ground that is not kind 5 at the second probe snaps its y, stops it
   and advances the step. */
void check_fall_ground(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t result_x_position = 0, y_position_2 = 0;

	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	result_x_position = x_position;
	fetch_x_offset_0_7 = result_x_position;
	y_position_2 = 0x25u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 != 5u)
	{
		result_x_position = x_position;
		fetch_x_offset_0_7 = result_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found && (uint8_t)probe_tile_kind_0_15 != 5u)
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_y_distance;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			OBJECT(object)->step++;
		}
	}
	else
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		start_walk_left_state(object);
	}
	*p_result_x_position = (*p_result_x_position & 0xFFFF0000u) | (result_x_position & 0xFFFFu);
}

/* Checks the collision tile the object is standing on and transitions its state based on the tile type. */
void check_transition_tile(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t result_x_position = 0, y_position_2 = 0;

	result_x_position = x_position;
	fetch_x_offset_0_7 = result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		enemy_set_state_seven(object);
	else
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 5:
			enemy_set_state_seven(object);
			break;
		case 8:
			start_idle_state(object);
			break;
		case 10:
			start_clone_from_source(object, *p_target_slot);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			enemy_set_state_fourteen(object);
			break;
		case 4:
			enemy_set_state_fifteen(object);
			break;
		}
	}
	*p_result_x_position = (*p_result_x_position & 0xFFFF0000u) | (result_x_position & 0xFFFFu);
}

/* Once step is nonzero it probes for ground at y 0x20: with none it runs handle_group_window_timeout,
   with ground it sets action 0x10. On step 0 it advances the step, sets a random wait (0x18 to 0x27),
   plays animation 0xC and launches the object at angle 0 with speed 0x140. */
void enemy_rider_window_timeout(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint16_t y_offset = 0;
	uint32_t left_caller = 0, object = 0, random_seed = 0, y_position = 0;

	y_offset = 0x20u;
	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller != 0u)
	{
		probe_y_0_15 = y_offset;
		return;
	}
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	update_rider_map_animations(x_position, y_offset, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, &random_seed, p_target_slot);
	if (OBJECT(enemy)->step != 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position = y_offset;
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
		{
			probe_y_0_15 = y_offset;
			*p_updated_x_position = handle_group_window_timeout(*p_updated_x_position, enemy);
			return;
		}
		OBJECT(enemy)->action = 0x10u;
		OBJECT(enemy)->step = 0u;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy)->y_acceleration = 0;
		OBJECT(enemy)->y_speed = 0;
		probe_y_0_15 = y_offset;
		return;
	}
	OBJECT(enemy)->step++;
	random_seed = generate_random_seed(random_seed);
	OBJECT(enemy)->wait = ((uint8_t)random_seed >> 4) + 0x18u;
	OBJECT(enemy)->animation = 0xCu;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->y_acceleration = 0;
	*p_collision_tile &= ~0xFFu;
	OBJECT(enemy)->angle = *p_collision_tile;
	OBJECT(enemy)->target_angle = *p_collision_tile;
	*p_y_distance = 0x140u;
	ground_distance_0_7 = *p_y_distance;
	object = enemy;
	probe_y_0_15 = y_offset;
	*p_updated_x_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object);
}

/* Decrements a timer while the group object remains in a window and transitions its state when the timer
   expires. */
uint32_t handle_group_window_timeout(uint32_t x_position, uint32_t object)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0;
	uint8_t wait = 0;

	check_group_in_window(object, &x_position, &ignored, &inside_window);
	if (inside_window == 0u)
		return x_position;
	if (OBJECT(object)->wait != 0u)
	{
		wait = OBJECT(object)->wait;
		OBJECT(object)->wait = wait - 1u;
		if (wait != 1u)
			return x_position;
	}
	OBJECT(object)->action = 0x1Bu;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	return x_position;
}

/* Once step is nonzero it probes for ground 0x70 above: with none it runs handle_group_window_timeout,
   with ground it turns the rider toward the screen centre (angle 0x40 if x is under 0x100, else 0xC0)
   and sets action 6. On step 0 it advances the step, sets a random wait (0x18 to 0x27), plays animation
   0xD and launches the object at angle 0x80 with speed 0x140. */
void rider_jump_up(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_result, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint8_t angle = 0;
	uint16_t probe_y_offset = 0;
	uint32_t left_caller = 0, object_2 = 0, random_seed = 0, y_position = 0;

	probe_y_offset = 0xFF90u;
	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
	{
		probe_y_0_15 = probe_y_offset;
		return;
	}
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	update_rider_map_animations(x_position, probe_y_offset, tile_number, object, p_collision_tile, p_y_distance, p_x_result, &random_seed, p_target_slot);
	if (OBJECT(object)->step != 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_x_result = (*p_x_result & ~0xFFFFu) | x_position;
		fetch_x_offset_0_7 = *p_x_result;
		y_position = probe_y_offset;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_x_result, &y_position, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
		{
			probe_y_0_15 = probe_y_offset;
			*p_x_result = handle_group_window_timeout(*p_x_result, object);
			return;
		}
		angle = 0xC0u;
		if (OBJECT(object)->x < 0x100u)
			angle = 0x40u;
		OBJECT(object)->angle = angle;
		OBJECT(object + 0x80u)->angle = angle;
		OBJECT(object + 0x100u)->angle = angle;
		OBJECT(object)->action = 6u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		probe_y_0_15 = probe_y_offset;
		return;
	}
	OBJECT(object)->step++;
	random_seed = generate_random_seed(random_seed);
	OBJECT(object)->wait = ((uint8_t)random_seed >> 4) + 0x18u;
	OBJECT(object)->animation = 0xDu;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = 0;
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x80u;
	OBJECT(object)->angle = *p_collision_tile;
	OBJECT(object)->target_angle = *p_collision_tile;
	*p_y_distance = 0x140u;
	ground_distance_0_7 = *p_y_distance;
	object_2 = object;
	probe_y_0_15 = probe_y_offset;
	*p_x_result = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
}

/* Updates map animations then checks the tile above for climbing up or reacts to an enemy collision
   based on the rider's sub-state. */
void rider_climb_up_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_result, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
		switch (OBJECT(object)->step)
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			check_climb_up_tile(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_x_result, p_target_slot);
			break;
		case 1:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			check_enemy_collision_react(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_x_result, p_target_slot);
			break;
		}
	}
}

/* Checks the collision tile above the object, applies a positional offset to climb onto it, and sets the
   animation type. */
void check_climb_up_tile(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t result_x_position = 0, y_position_2 = 0;

	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	result_x_position = x_position;
	fetch_x_offset_0_7 = result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		enemy_set_state_seven(object);
	else
	{
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position(*p_collision_tile, object, *p_target_slot);
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->animation = 0xEu;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_result_x_position = (*p_result_x_position & 0xFFFF0000u) | (result_x_position & 0xFFFFu);
}

/* Applies the collision offset at the enemy's position, then once its animation flag 4 is set probes the
   ground and sets the next action from the tile kind: state 7, 5 or 2, a facing-dependent state,
   walking, idle, the clone start or the collision reaction. */
void check_enemy_collision_react(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_result, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint16_t initial_angle = 0;
	uint32_t adjusted_x_position = 0, y_position_2 = 0;

	check_collision_apply_offset(x_position, y_position, tile_number, enemy, 0u, p_collision_tile, p_y_distance, &adjusted_x_position, p_target_slot);
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
	{
		adjusted_x_position = x_position;
		fetch_x_offset_0_7 = adjusted_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &adjusted_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
			enemy_set_state_seven(enemy);
		else
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(enemy)->y += *p_y_distance;
			switch ((uint8_t)probe_tile_kind_0_15)
			{
			case 5:
				enemy_set_state_seven(enemy);
				break;
			case 3:
				initial_angle = second_probe_x_0_15 & 0xFFFFu;
				tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				enemy_check_collision_react(x_position, y_position, initial_angle, tile_number, enemy, p_collision_tile, p_y_distance, &adjusted_x_position, p_target_slot);
				break;
			case 6:
				enemy_set_state_five(enemy);
				break;
			case 1:
				enemy_set_state_by_direction(enemy);
				break;
			case 2:
				enemy_set_state_by_direction_reversed(enemy);
				break;
			case 4:
				enemy_set_state_two(enemy);
				break;
			case 0:
			case 7:
			case 9:
			case 11:
			case 12:
			case 13:
			case 14:
			case 15:
				start_walk_right_state(enemy);
				break;
			case 8:
				start_idle_state(enemy);
				break;
			case 10:
				start_clone_from_source(enemy, *p_target_slot);
				break;
			}
		}
	}
	*p_x_result = (*p_x_result & 0xFFFF0000u) | (adjusted_x_position & 0xFFFFu);
}

/* Updates map animations then checks the tile below for climbing down or reacts to a window collision
   based on the rider's sub-state. */
void rider_climb_down_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_result, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_x_result, &ignored, p_target_slot);
		switch (OBJECT(object)->step)
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			check_climb_down_tile(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_x_result, p_target_slot);
			break;
		case 1:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			check_window_collision_react(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_x_result, p_target_slot);
			break;
		}
	}
}

/* Checks the collision tile below the object, resets its vertical timers, and sets the animation type
   for climbing down. */
void check_climb_down_tile(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t result_x_position = 0, y_position_2 = 0;

	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	result_x_position = x_position;
	fetch_x_offset_0_7 = result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		enemy_set_state_seven(object);
	else
	{
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->animation = 0xFu;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_result_x_position = (*p_result_x_position & 0xFFFF0000u) | (result_x_position & 0xFFFFu);
}

/* Once the third part's animation flag 4 is set, probes the ground at the position and sets the next
   action from the tile kind: state 7, 5 or 2, a facing-dependent state, walking, idle, the clone start
   or the collision reaction. */
void check_window_collision_react(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_result, uint32_t *p_target_slot)
{
	uint32_t x_result = *p_x_result;
	uint32_t ground_found = 0, ignored = 0;
	uint16_t initial_angle = 0;
	uint32_t y_position_2 = 0;

	if ((OBJECT(enemy + 0x100u)->animation_flags & 4u) != 0u)
	{
		x_result = x_position;
		fetch_x_offset_0_7 = x_result;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &x_result, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
			enemy_set_state_seven(enemy);
		else
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(enemy)->y += *p_y_distance;
			switch ((uint8_t)probe_tile_kind_0_15)
			{
			case 5:
				enemy_set_state_seven(enemy);
				break;
			case 3:
				initial_angle = second_probe_x_0_15 & 0xFFFFu;
				tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				enemy_check_collision_react(x_position, y_position, initial_angle, tile_number, enemy, p_collision_tile, p_y_distance, &x_result, p_target_slot);
				break;
			case 6:
				enemy_set_state_five(enemy);
				break;
			case 1:
				enemy_set_state_by_direction(enemy);
				break;
			case 2:
				enemy_set_state_by_direction_reversed(enemy);
				break;
			case 4:
				enemy_set_state_two(enemy);
				break;
			case 0:
			case 7:
			case 9:
			case 11:
			case 12:
			case 13:
			case 14:
			case 15:
				start_walk_right_state(enemy);
				break;
			case 8:
				start_idle_state(enemy);
				break;
			case 10:
				start_clone_from_source(enemy, *p_target_slot);
				break;
			}
		}
	}
	*p_x_result = (*p_x_result & 0xFFFF0000u) | (x_result & 0xFFFFu);
}

/* Dispatches the rider's sub-state to the matching handler for landing, launching a projectile, sprite
   collision, or grab collision. */
void dispatch_rider_substate(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	switch (OBJECT(rider)->step)
	{
	case 0:
		rider_land_on_map(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		rider_substate_projectile_launch(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_rider_sprite_in_substate(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 3:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_rider_sprite_collision_grab(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Updates the map direction, advances the sub-state timer, and sets the rider's animation facing
   direction after landing on a surface. */
void rider_land_on_map(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_result, uint32_t *p_target_slot)
{
	uint8_t angle = 0;
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_x_result, p_target_slot);
	OBJECT(object)->step++;
	OBJECT(object)->animation = 0x10u;
	OBJECT(object)->animation_flags = 0u;
	angle = 0xC0u;
	if (OBJECT(object)->x < 0x100u)
		angle = 0x40u;
	OBJECT(object)->angle = angle;
	OBJECT(object + 0x80u)->angle = angle;
	OBJECT(object + 0x100u)->angle = angle;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object + 0x80u)->draw_order = 0x40u;
	OBJECT(object + 0x100u)->draw_order = 0x40u;
}

/* Once animation flag 4 is set, advances the step, clears that flag on the first two parts and launches
   the object upward with speed 0x640 at angle 0 and gravity -0x40. */
void rider_substate_projectile_launch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_result, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, object_2 = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	OBJECT(object)->step++;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, p_target_slot);
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	*p_collision_tile &= ~0xFFu;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x640u;
	ground_distance_0_7 = *p_y_distance;
	object_2 = object;
	*p_x_result = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
}

/* Clamps the fall speed to -0x700; while the object is falling it checks for ground and, on a hit, snaps
   y, stops the object, advances the step, clears animation flag 4 and sets draw order 0x20 on its three
   parts. */
void check_rider_sprite_in_substate(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t updated_x_position = 0, y_position_2 = 0;

	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) < 0)
	{
		updated_x_position = x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found)
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_y_distance;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			OBJECT(object)->step++;
			OBJECT(object)->animation_flags &= ~4u;
			OBJECT(object + 0x80u)->animation_flags &= ~4u;
			OBJECT(object)->draw_order = 0x20u;
			OBJECT(object + 0x80u)->draw_order = 0x20u;
			OBJECT(object + 0x100u)->draw_order = 0x20u;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Once animation flag 4 is set, checks for ground and sets the next action from the tile kind: state 7,
   idle, the clone start, or action 14 (action 15 for tile kind 4). */
void check_rider_sprite_collision_grab(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t updated_x_position = *p_updated_x_position;
	uint32_t ground_found = 0, ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0, y_position_2 = 0;

	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		updated_x_position = x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
			enemy_set_state_seven(object);
		else
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_y_distance;
			switch ((uint8_t)probe_tile_kind_0_15)
			{
			case 5:
				enemy_set_state_seven(object);
				break;
			case 8:
				start_idle_state(object);
				break;
			case 10:
				start_clone_from_source(object, *p_target_slot);
				break;
			case 0:
			case 1:
			case 2:
			case 3:
			case 6:
			case 7:
			case 9:
			case 11:
			case 12:
			case 13:
			case 14:
			case 15:
				enemy_set_state_fourteen(object);
				break;
			case 4:
				enemy_set_state_fifteen(object);
				break;
			}
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Unused: Checks the rider for map and sprite collisions and, on a hit, adjusts its position, sets a
   facing byte, and transitions it to state forty-three or seven depending on the collision result. */
void rider_map_and_sprite_collision_to_action_43_or_7(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t object, uint8_t sr_system)
{
	uint32_t carry = 0, ignored_4 = 0;
	uint8_t angle = 0;
	uint16_t map_animation_row = 0, speed = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0, object_2 = 0, probe_axis_value = 0, probe_coordinate = 0, probe_x_coordinate = 0, y_position_2 = 0;
	uint8_t hit_counter = 0;

	map_animation_row = 0x25u;
	tile_number = (tile_number & ~0xFFFFu) | 0x25u;
	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	update_rider_map_animations(x_position, map_animation_row, tile_number, object, &collision_tile, &y_distance, &ignored_2, &ignored_3, &ignored);
	if (OBJECT(object)->step == 0u)
	{
		probe_coordinate = x_position;
		fetch_x_offset_0_7 = probe_coordinate;
		y_position_2 = map_animation_row;
		check_sprite_collision(tile_number, object, sr_system, &collision_tile, &y_distance, &probe_coordinate, &y_position_2, &ignored, &carry, &ignored_4);
		if (carry == 0u)
		{
			enemy_set_state_seven(object);
			return;
		}
		OBJECT(object)->step++;
		y_distance = (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += y_distance;
		OBJECT(object)->animation = 0x11u;
		OBJECT(object)->animation_flags = 0u;
		angle = OBJECT(object)->angle;
		speed = 0x100u;
		ground_distance_0_7 = 0x100u;
		object_2 = object;
		set_sprite_direction_vector(angle, speed, object_2);
		return;
	}
	probe_axis_value = y_position;
	fetch_x_offset_0_7 = probe_axis_value;
	y_position_2 = (uint16_t)tile_number;
	check_sprite_collision(tile_number, object, sr_system, &collision_tile, &y_distance, &probe_axis_value, &y_position_2, &ignored, &carry, &ignored_4);
	if (carry == 0u || (uint8_t)collision_tile != 5u)
	{
		OBJECT(object)->y -= 8u;
		enemy_set_state_seven(object);
		return;
	}
	probe_x_coordinate = x_position;
	fetch_x_offset_0_7 = probe_x_coordinate;
	y_position_2 = map_animation_row;
	check_sprite_collision(tile_number, object, sr_system, &collision_tile, &y_distance, &probe_x_coordinate, &y_position_2, &ignored, &carry, &ignored_4);
	if (carry == 0u)
	{
		enemy_set_state_seven(object);
		return;
	}
	y_distance = (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += y_distance;
	if ((uint8_t)collision_tile != 5u)
	{
		enemy_set_state_seven(object);
		return;
	}
	check_group_in_window(object, &ignored_2, &ignored_3, &carry);
	if (carry == 0u)
		return;
	if (OBJECT(object)->wait != 0u)
	{
		hit_counter = OBJECT(object)->wait;
		OBJECT(object)->wait = hit_counter - 1u;
		if (hit_counter == 1u)
		{
			OBJECT(object)->action = 0x2Bu;
			OBJECT(object)->step = 0u;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
		}
		return;
	}
	OBJECT(object)->action = 0x2Bu;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Unless the object enters state 20, updates the rider's map animations and dispatches on
   OBJECT(object)->step: 0 checks for a ledge below, 1 counts down the window frame timer, 2 dispatches
   the entity phase by substep, 3 starts the rank-timed wait. */
void update_rider_dispatch_state(uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t y_position = *p_y_position;
	uint16_t y_position_2 = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position_2 = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(*p_x_position, y_position_2, *p_tile_number, object, p_collision_tile, p_y_distance, &y_position, &ignored, p_target_slot);
		switch (OBJECT(object)->step)
		{
		case 0:
			*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position_2 = probe_y_0_15 & 0xFFFFu;
			check_walk_left_ledge(*p_x_position, y_position_2, *p_tile_number, object, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 1:
			y_position = update_group_window_frame(y_position, object);
			break;
		case 2:
			dispatch_entity_phase_state(object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, &y_position);
			break;
		case 3:
			start_rank_action_timer(object);
			break;
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks for a ledge under the object walking left, flips its facing direction if there is no ground, or
   sets the animation type if ground is found. */
void check_walk_left_ledge(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t result_x_position = 0, y_position_2 = 0;

	result_x_position = x_position;
	fetch_x_offset_0_7 = result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		set_state_seven_flip_direction(object);
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->action_time_byte = 1u;
		OBJECT(object)->sub_step = 0u;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		if (OBJECT(object)->kind == 0x31u)
			OBJECT(object + 0x180u)->angle = OBJECT(object)->angle;
		OBJECT(object)->animation = 0xAu;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_result_x_position = (*p_result_x_position & 0xFFFF0000u) | (result_x_position & 0xFFFFu);
}

/* Decrements a frame timer for the group object in a window and advances its animation frame when the
   timer reaches one. */
uint32_t update_group_window_frame(uint32_t x_position, uint32_t object)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0;
	uint8_t action_time_byte = 0;

	check_group_in_window(object, &x_position, &ignored, &inside_window);
	if (inside_window)
	{
		action_time_byte = OBJECT(object)->action_time_byte;
		OBJECT(object)->action_time_byte = action_time_byte - 1u;
		if (action_time_byte == 1u)
		{
			OBJECT(object)->step++;
			OBJECT(object)->animation = 0x18u;
			OBJECT(object)->animation_flags = 0u;
		}
	}
	return x_position;
}

/* Reads the object's state byte and dispatches to the matching handler for that state (explosion init,
   delayed sprite, window group, explosion frame, cleanup, or direction flip). */
void dispatch_entity_phase_state(uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_tile_line, uint32_t *p_angle, uint32_t *p_direction)
{
	uint16_t phase_state = 0;

	phase_state = (uint16_t)((uint32_t)(int8_t)OBJECT(object)->sub_step << 2);
	switch (phase_state)
	{
	case 0:
		init_explosion_object(object);
		break;
	case 4:
		tick_entity_delayed_sprite(phase_state, object, p_x_position, p_tile_number, p_tile_line, p_angle, p_direction);
		break;
	case 8:
		update_window_group(object, p_angle, p_direction);
		break;
	case 12:
		advance_explosion_frame(object);
		break;
	case 16:
		start_explosion_state(object);
		break;
	case 20:
		force_explosion_final_frame(object);
		break;
	case 24:
		start_explosion_cleanup(object);
		break;
	}
}

/* Loads action_time_byte from the rank table by the difficulty rank, plays animation 0xA and sets step
   to 1. */
void start_rank_action_timer(uint32_t object)
{
	OBJECT(object)->action_time_byte = TABLE8(rank_pairs_01595c, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
	OBJECT(object)->animation = 0xAu;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step = 1u;
}

/* Dispatches the rider's window phase to advance the entry, update the window group, or check the window
   and set direction. */
void dispatch_rider_window_phase(uint32_t rider, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		switch (OBJECT(rider)->step)
		{
		case 0:
			advance_rider_window_entry(*p_x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
			break;
		case 1:
			update_window_group_state(rider, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
			break;
		case 2:
			restart_window_group_step(*p_x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
			break;
		}
	}
}

/* Refreshes the rider's sprite visibility, increments its state byte, sets its facing and animation
   bytes, and checks for a window offset to apply. */
void advance_rider_window_entry(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	refresh_object_layer_flag(object);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, &ignored, &ignored_2);
	OBJECT(object)->step++;
	OBJECT(object)->sub_step = 0u;
	if (OBJECT(object)->kind == 0x31u)
		OBJECT(object + 0x180u)->angle = OBJECT(object)->angle;
	OBJECT(object)->animation = 0x18u;
	OBJECT(object)->animation_flags = 0u;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_window_offset(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Lets the object ride a moving platform: when its action is 11 it follows the linked object's offsets,
   otherwise a ground probe of tile kind 0xB or 0xC sets contact_mask layer bit 0x20 or 0x10 and draw
   order 8 or 0x20 on its parts and adds the platform's x and y offsets to its fixed position. */
void check_window_offset(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_direction, uint32_t *p_target_slot)
{
	uint32_t direction = *p_direction;
	uint32_t ground_found = 0, ignored = 0;
	uint32_t y_position_2 = 0;
	uint32_t x_fixed_offset = 0, y_fixed_offset = 0;

	if (OBJECT(object)->action == 0xBu)
	{
		*p_target_slot = OBJECT(object + 0x80u)->link;
		x_fixed_offset = OBJECT(object)->x_fixed + ((uint32_t)(int16_t)mem_read16(*p_target_slot + 0x40u) << 8);
		OBJECT(object)->x_fraction = x_fixed_offset;
		OBJECT(object)->x = x_fixed_offset >> 16;
		y_fixed_offset = OBJECT(object)->y_fixed + ((uint32_t)(int16_t)mem_read16(*p_target_slot + 0x42u) << 8);
		OBJECT(object)->y_fraction = y_fixed_offset;
		OBJECT(object)->y = y_fixed_offset >> 16;
	}
	else
	{
		direction = x_position;
		fetch_x_offset_0_7 = direction;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, &direction, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_tile_line;
		if (ground_found)
		{
			if ((uint8_t)probe_tile_kind_0_15 == 0xBu)
			{
				OBJECT(object)->contact_mask &= 0xCFu;
				OBJECT(object)->contact_mask |= 0x20u;
				OBJECT(object)->draw_order = 8u;
				OBJECT(object + 0x80u)->draw_order = 8u;
				OBJECT(object + 0x100u)->draw_order = 8u;
				x_fixed_offset = OBJECT(object)->x_fixed + ((uint32_t)(int16_t)mem_read16(*p_target_slot + 0x40u) << 8);
				OBJECT(object)->x_fraction = x_fixed_offset;
				OBJECT(object)->x = x_fixed_offset >> 16;
				y_fixed_offset = OBJECT(object)->y_fixed + ((uint32_t)(int16_t)mem_read16(*p_target_slot + 0x42u) << 8);
				OBJECT(object)->y_fraction = y_fixed_offset;
				OBJECT(object)->y = y_fixed_offset >> 16;
			}
			else if ((uint8_t)probe_tile_kind_0_15 == 0xCu)
			{
				OBJECT(object)->contact_mask &= 0xCFu;
				OBJECT(object)->contact_mask |= 0x10u;
				OBJECT(object)->draw_order = 0x20u;
				OBJECT(object + 0x80u)->draw_order = 0x20u;
				OBJECT(object + 0x100u)->draw_order = 0x20u;
				if (OBJECT(object)->kind != 0x31u)
				{
					x_fixed_offset = OBJECT(object)->x_fixed + ((uint32_t)(int16_t)mem_read16(*p_target_slot + 0x40u) << 8);
					OBJECT(object)->x_fraction = x_fixed_offset;
					OBJECT(object)->x = x_fixed_offset >> 16;
					y_fixed_offset = OBJECT(object)->y_fixed + ((uint32_t)(int16_t)mem_read16(*p_target_slot + 0x42u) << 8);
					OBJECT(object)->y_fraction = y_fixed_offset;
					OBJECT(object)->y = y_fixed_offset >> 16;
				}
				else
				{
					OBJECT(object + 0x180u)->draw_order = 0x20u;
					x_fixed_offset = OBJECT(object)->x_fixed + ((uint32_t)(int16_t)mem_read16(*p_target_slot + 0x40u) << 8);
					OBJECT(object)->x_fraction = x_fixed_offset;
					OBJECT(object)->x = x_fixed_offset >> 16;
					y_fixed_offset = OBJECT(object)->y_fixed + ((uint32_t)(int16_t)mem_read16(*p_target_slot + 0x42u) << 8);
					OBJECT(object)->y_fraction = y_fixed_offset;
					OBJECT(object)->y = y_fixed_offset >> 16;
				}
			}
		}
	}
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
}

/* Checks the window group for collisions and dispatches its state machine through explosion, sprite, and
   update phases based on the group's sub-state. */
void update_window_group_state(uint32_t group_object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_x_result, uint32_t *p_target_slot)
{
	uint32_t x_result = *p_x_result;
	uint16_t sub_state_index = 0, y_position = 0;

	*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_window_offset(*p_x_position, y_position, *p_y_position, group_object, p_tile_number, p_collision_tile, &x_result, p_target_slot);
	sub_state_index = (uint16_t)((uint32_t)(int8_t)OBJECT(group_object)->sub_step << 2);
	switch (sub_state_index)
	{
	case 0:
		x_result = trigger_group_window_explosion(x_result, group_object);
		break;
	case 4:
		tick_entity_delayed_sprite(sub_state_index, group_object, p_x_position, p_y_position, p_tile_number, p_collision_tile, &x_result);
		break;
	case 8:
		update_window_group(group_object, p_collision_tile, &x_result);
		break;
	case 12:
		advance_explosion_frame(group_object);
		break;
	case 16:
		start_explosion_state(group_object);
		break;
	case 20:
		force_explosion_final_frame(group_object);
		break;
	case 24:
		start_explosion_cleanup(group_object);
		break;
	}
	*p_x_result = (*p_x_result & 0xFFFF0000u) | (x_result & 0xFFFFu);
}

/* Applies the platform offset at the object's position, then plays animation 0x18 and sets step to 1 and
   substep to 0. */
void restart_window_group_step(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_direction, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_window_offset(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_direction, p_target_slot);
	OBJECT(object)->animation = 0x18u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step = 1u;
	OBJECT(object)->sub_step = 0u;
}

/* Spawns an explosion object at the group object's position if it is currently inside a window region. */
uint32_t trigger_group_window_explosion(uint32_t x_position, uint32_t object)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0;

	check_group_in_window(object, &x_position, &ignored, &inside_window);
	if (inside_window)
	{
		init_explosion_object(object);
		return x_position;
	}
	return x_position;
}

/* Updates the rider's map animations and dispatches the map sub-state to window entry, window group
   update, or enemy spawn. */
void dispatch_rider_map_substate(uint32_t rider, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t window_step_index = 0, y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(*p_x_position, y_position, *p_tile_number, rider, p_collision_tile, p_y_distance, p_y_position, &ignored, p_target_slot);
		window_step_index = (uint16_t)((uint32_t)(int8_t)OBJECT(rider)->step << 2);
		switch (window_step_index)
		{
		case 0:
			advance_rider_window_entry(*p_x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
			break;
		case 4:
			update_window_group_state(rider, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
			break;
		case 8:
			spawn_enemy_with_direction(window_step_index, rider);
			break;
		}
	}
}

/* Sets the object's angle on its parts to 0x40 (negated when it currently faces left), sets a random
   wait (0x40 to 0x7F) and switches it to action 1 with step and action_time cleared. */
void spawn_enemy_with_direction(uint32_t random_seed, uint32_t enemy)
{
	random_seed = (random_seed & ~0xFFu) | 0x40u;
	if ((int8_t)OBJECT(enemy)->angle < 0)
		random_seed = (random_seed & ~0xFFu) | (uint8_t)(0u - random_seed);
	OBJECT(enemy)->angle = random_seed;
	OBJECT(enemy + 0x80u)->angle = random_seed;
	OBJECT(enemy + 0x100u)->angle = random_seed;
	if (OBJECT(enemy)->kind == 0x31u)
		OBJECT(enemy + 0x180u)->angle = random_seed;
	random_seed = generate_random_seed(random_seed);
	OBJECT(enemy)->wait = ((uint8_t)random_seed >> 2) + 0x40u;
	OBJECT(enemy)->action = 1u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->action_time = 0u;
}

/* Checks the rider's map collision and animation, then dispatches a hit explosion, enemy state machine,
   or boss animation start based on its sub-state. */
void process_rider_collision_substate(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_direction, uint32_t *p_target_slot)
{
	uint32_t direction = *p_direction;
	uint16_t y_position = 0, y_speed = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &direction, &ignored, p_target_slot);
		switch (OBJECT(object)->step)
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_speed = probe_y_0_15 & 0xFFFFu;
			check_ground_then_advance_step(x_position, y_speed, tile_number, object, p_collision_tile, p_y_distance, &direction, p_target_slot);
			break;
		case 1:
			direction = run_enemy_state_machine(direction, object);
			break;
		case 2:
			set_step_one_clear_substep(object);
			break;
		}
	}
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
}

/* Probes for ground at the given position: with none it sets state 7 and flips the direction, with
   ground it advances the step, clears substep, snaps y and plays animation 0xA. */
void check_ground_then_advance_step(uint16_t direction, uint16_t y_speed, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_component, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t y_component = 0, y_position = 0;

	y_component = direction;
	fetch_x_offset_0_7 = y_component;
	y_position = y_speed;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &y_component, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		set_state_seven_flip_direction(object);
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->sub_step = 0u;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->animation = 0xAu;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_y_component = (*p_y_component & 0xFFFF0000u) | (y_component & 0xFFFFu);
}

/* Dispatches the enemy's state by reading its state byte, running the matching explosion, speed,
   animation, or window check routine. */
uint32_t run_enemy_state_machine(uint32_t unused_data, uint32_t object)
{
	uint16_t state_shifted = 0;

	state_shifted = (uint16_t)((uint32_t)(int8_t)OBJECT(object)->sub_step << 2);
	switch (state_shifted)
	{
	case 12:
		advance_explosion_frame(object);
		return unused_data;
	case 20:
		force_explosion_final_frame(object);
		return unused_data;
	case 24:
		start_explosion_cleanup(object);
		return unused_data;
	case 0:
		return init_window_group(unused_data, object);
	case 4:
		pick_random_aim_angle(state_shifted, object);
		return unused_data;
	case 8:
		advance_substep_on_timer(object);
		return unused_data;
	case 16:
		start_explosion_large(object);
		return unused_data;
	case 28:
		restart_group_wait_on_animation_end(object);
		return unused_data;
	}
	unreachable();
}

/* Sets the object's step to 1 and its substep to 0. */
void set_step_one_clear_substep(uint32_t object)
{
	OBJECT(object)->step = 1u;
	OBJECT(object)->sub_step = 0u;
}

/* Sets the object's table pointer (a different one for kind 0x31), clears terrain_flags, loads
   action_time_byte from the table indexed by difficulty_rank (1 when the group is outside a window),
   clears wait, advances substep and plays animation 0x1E. */
uint32_t init_window_group(uint32_t camera_x, uint32_t group)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0;

	OBJECT(group)->table = window_group_init_part_record_ADDRESS;
	if (OBJECT(group)->kind == 0x31u)
		OBJECT(group)->table = window_group_init_kind_49_part_record_ADDRESS;
	OBJECT(group)->terrain_flags &= 0xFFu;
	OBJECT(group)->action_time_byte = TABLE8(window_group_init_action_time_by_rank, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
	check_group_in_window(group, &camera_x, &ignored, &inside_window);
	if (inside_window == 0u)
		OBJECT(group)->action_time_byte = 1u;
	OBJECT(group)->wait = 0u;
	OBJECT(group)->sub_step++;
	OBJECT(group)->animation = 0x1Eu;
	OBJECT(group)->animation_flags = 0u;
	return camera_x;
}

/* Once wait runs out and animation flag 4 is set, picks a random angle from an eight-entry table
   (negated when the object faces left), sets it as aim_angle and angle on all its parts, plays animation
   0x1F and advances substep. */
void pick_random_aim_angle(uint32_t seed, uint32_t object)
{
	uint8_t chosen_angle = 0;
	uint8_t wait = 0;

	if (OBJECT(object)->wait == 0u)
	{
		if ((OBJECT(object)->animation_flags & 4u) == 0u)
			return;
		seed = generate_random_seed(seed);
		chosen_angle = rider_random_aim_angles[seed & 7u];
		if ((OBJECT(object)->angle & 0x80u) != 0u)
			chosen_angle = (uint8_t)(0u - chosen_angle);
		OBJECT(object)->aim_angle = chosen_angle;
		OBJECT(object)->angle = chosen_angle;
		OBJECT(object + 0x80u)->angle = chosen_angle;
		OBJECT(object + 0x100u)->angle = chosen_angle;
		if (OBJECT(object)->kind == 0x31u)
			OBJECT(object + 0x180u)->angle = chosen_angle;
		OBJECT(object)->animation = 0x1Fu;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->sub_step++;
	}
	else
	{
		wait = OBJECT(object)->wait;
		OBJECT(object)->wait = wait - 1u;
		if (wait == 1u)
		{
			if ((OBJECT(object)->animation_flags & 4u) == 0u)
				return;
			seed = generate_random_seed(seed);
			chosen_angle = rider_random_aim_angles[seed & 7u];
			if ((OBJECT(object)->angle & 0x80u) != 0u)
				chosen_angle = (uint8_t)(0u - chosen_angle);
			OBJECT(object)->aim_angle = chosen_angle;
			OBJECT(object)->angle = chosen_angle;
			OBJECT(object + 0x80u)->angle = chosen_angle;
			OBJECT(object + 0x100u)->angle = chosen_angle;
			if (OBJECT(object)->kind == 0x31u)
				OBJECT(object + 0x180u)->angle = chosen_angle;
			OBJECT(object)->animation = 0x1Fu;
			OBJECT(object)->animation_flags = 0u;
			OBJECT(object)->sub_step++;
			return;
		}
	}
}

/* Counts down action_time_byte and advances substep when it reaches zero. */
void advance_substep_on_timer(uint32_t object)
{
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(object)->action_time_byte;
	OBJECT(object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
		OBJECT(object)->sub_step++;
}

/* Reads and clears script_flags bit 2 (then runs the explosion cleanup) or bit 1 (then plays animation
   0xB and, when bit 0x10 was also set, jumps to substep 7 with a timer from the rank table, otherwise
   advances substep). */
void start_explosion_large(uint32_t object)
{
	uint8_t object_flags = 0, active_object_flags = 0, animation_object_flags = 0;

	object_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = object_flags & ~2u;
	if ((object_flags & 2u) != 0u)
	{
		start_explosion_cleanup(object);
		return;
	}
	active_object_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = active_object_flags & ~1u;
	if ((active_object_flags & 1u) == 0u)
		return;
	OBJECT(object)->animation = 0xBu;
	OBJECT(object)->animation_flags = 0u;
	animation_object_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = animation_object_flags & 0xEFu;
	if ((animation_object_flags & 0x10u) != 0u)
	{
		OBJECT(object)->sub_step = 7u;
		OBJECT(object)->action_time_byte = TABLE8(window_group_init_action_time_by_rank, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(object)->sub_step++;
}

/* Once animation flag 4 is set, returns substep to 1, clears wait and plays animation 0x1E. */
void restart_group_wait_on_animation_end(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->sub_step = 1u;
		OBJECT(object)->wait = 0u;
		OBJECT(object)->animation = 0x1Eu;
		OBJECT(object)->animation_flags = 0u;
	}
}

/* Dispatches the rider's motion sub-state to landing, knockback, sprite collision, ground snap, or
   platform contact. */
void dispatch_rider_motion_substate(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch (OBJECT(rider)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		process_rider_landing(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_speed, p_target_slot);
		return;
	case 1:
		update_rider_knockback(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_speed, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		resolve_motion_collision(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_speed, p_target_slot);
		return;
	case 3:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		snap_object_to_ground(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_speed, p_target_slot);
		return;
	case 4:
		update_rider_platform_contact(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_speed, p_target_slot);
		return;
	}
}

/* Starts the rider's landing: status 0x15 or 0x16 sets action 0x28 and flag 0x20 outside stage 4 sets
   action 0x2A; otherwise hit type 3 sets action 0x22 and hit type 5 plays sound 6 and sets action 0x24,
   and any other hit advances the step, stops the object, faces it by the hit's direction bit and plays
   animation 0x20 with sound 6. */
void process_rider_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint32_t updated_y_position = *p_updated_y_position;
	uint32_t ground_found = 0, ground_found_x = 0;
	uint8_t angle = 0, hit_type = 0, sound_byte = 0;
	uint16_t status = 0;
	uint32_t ignored = 0, ignored_2 = 0, random_number = 0, y_position_2 = 0;

	status = OBJECT(object)->status;
	if (status == 0x15u || status == 0x16u)
	{
		OBJECT(object)->action = 0x28u;
		OBJECT(object)->step = 0u;
	}
	else if (stage_number == 4u || (OBJECT(object)->flags & 0x20u) == 0u)
	{
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		updated_y_position = x_position;
		fetch_x_offset_0_7 = updated_y_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_y_position, &y_position_2, p_target_slot, &ground_found, &ground_found_x);
		probe_tile_kind_0_15 = *p_collision_tile;
		fetch_x_offset_0_7 = m68k_shift(M68K_ROXR, (uint8_t)fetch_x_offset_0_7, 1u, ground_found_x, 8);
		hit_type = OBJECT(object)->hit & 0xFu;
		if (hit_type == 3u)
		{
			OBJECT(object)->action = 0x22u;
			OBJECT(object)->step = 0u;
		}
		else if (hit_type == 5u)
		{
			sound_byte = 6u;
			queue_or_play_sound(sound_byte, 0u);
			OBJECT(object)->action = 0x24u;
			OBJECT(object)->step = 0u;
		}
		else
		{
			OBJECT(object)->step++;
			OBJECT(object)->flags &= ~8u;
			OBJECT(object)->mirrored = 0u;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			angle = 0x40u;
			if ((OBJECT(object)->hit & 0x80u) == 0u)
				angle = (uint8_t)(0u - angle);
			OBJECT(object)->angle = angle;
			OBJECT(object + 0x80u)->angle = angle;
			OBJECT(object + 0x100u)->angle = angle;
			OBJECT(object)->sub_step = 0u;
			updated_y_position = x_position;
			fetch_x_offset_0_7 = updated_y_position;
			random_number = y_position;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_y_position, &random_number, p_target_slot, &ground_found, &ground_found_x);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (ground_found)
			{
				random_number = generate_random_seed(random_number);
				if ((uint8_t)random_number >= 0x60u)
				{
					*p_collision_tile = (*p_collision_tile & ~0xFFFFu) | (probe_tile_kind_0_15 & 0x400u);
					*p_collision_tile = (*p_collision_tile & ~0xFFFFu) | ((uint16_t)*p_collision_tile >> 8);
					probe_tile_kind_0_15 = *p_collision_tile;
					OBJECT(object)->sub_step = *p_collision_tile;
					OBJECT(object)->action_time_byte = m68k_shift(M68K_ROR, (uint16_t)(OBJECT(object)->y - 0x18u), 4u, 0u, 16);
				}
			}
			sound_byte = 6u;
			queue_or_play_sound(sound_byte, 0u);
			OBJECT(object)->animation = 0x20u;
			OBJECT(object)->animation_flags = 0u;
		}
	}
	else
	{
		OBJECT(object)->action = 0x2Au;
		OBJECT(object)->step = 0u;
	}
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (updated_y_position & 0xFFFFu);
}

/* Unused: Sets the object's action to 0x23 and its step to 0. */
void enemy_rider_set_action_35_reset_step(uint32_t object)
{
	OBJECT(object)->action = 0x23u;
	OBJECT(object)->step = 0u;
}

/* Updates the rider's map direction; once animation flag 4 is set it advances the step and launches the
   object upward: at angle 0xE0 with speed 0x640 (and substep cleared) when its hit type is 5, otherwise
   at angle 0xF0 with speed 0x300. */
void update_rider_knockback(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t object_2 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_speed, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) == 0u)
	{
		return;
	}
	OBJECT(object)->step++;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	if ((OBJECT(object)->hit & 0xFu) == 5u)
	{
		OBJECT(object)->sub_step = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0xE0u;
		if ((int8_t)OBJECT(object)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = -0x40;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x640u;
		ground_distance_0_7 = *p_y_distance;
		object_2 = object;
		*p_speed = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0xF0u;
	if ((int8_t)OBJECT(object)->angle < 0)
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x300u;
	ground_distance_0_7 = *p_y_distance;
	object_2 = object;
	*p_speed = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
}

/* Resolves the object's collision with the map and other sprites, stopping it or bouncing it back with a
   forced direction vector when it hits a solid tile. */
void resolve_motion_collision(uint16_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_distance, uint32_t *p_frame_counter, uint32_t *p_target_slot)
{
	bool L_04D578 = false;
	uint32_t ground_found = 0, ignored = 0;
	uint16_t sprite_flags = 0;
	uint32_t object_2 = 0, y_position = 0;
	uint16_t stack = 0, saved_probe_tile_kind_0 = 0;

	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) >= 0)
	{
		*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | direction;
		fetch_x_offset_0_7 = *p_frame_counter;
		sprite_flags = 0xFFF0u;
		set_part_priorities_from_map_tile(tile_number, sprite_flags, object, p_collision_tile, p_distance, p_frame_counter, p_target_slot);
		return;
	}
	if (OBJECT(object)->sub_step != 0u && OBJECT(object)->action_time_byte <= (uint8_t)m68k_shift(M68K_ROR, OBJECT(object)->y, 4u, 0u, 16))
	{
		*p_frame_counter = reset_part_priorities(*p_frame_counter, object);
		return;
	}
	*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | direction;
	fetch_x_offset_0_7 = *p_frame_counter;
	sprite_flags = 0xFFF0u;
	set_part_priorities_from_map_tile(tile_number, sprite_flags, object, p_collision_tile, p_distance, p_frame_counter, p_target_slot);
	if (stage_number == 4u && (int16_t)OBJECT(object)->y < 0x10)
	{
		OBJECT(object)->y = 0x10u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object)->step++;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = -0x40;
		*p_collision_tile &= ~0xFFu;
		*p_distance = (*p_distance & ~0xFFFFu) | 0x240u;
		ground_distance_0_7 = *p_distance;
		object_2 = object;
		*p_frame_counter = set_sprite_direction_vector(*p_collision_tile, *p_distance, object_2);
		return;
	}
	*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | direction;
	fetch_x_offset_0_7 = *p_frame_counter;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_distance, p_frame_counter, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 != 0xBu && (uint8_t)probe_tile_kind_0_15 != 0xCu)
	{
		if ((uint8_t)probe_tile_kind_0_15 >= 8u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			return;
		}
		if ((uint8_t)probe_tile_kind_0_15 == 3u)
		{
			if (stage_number == 5u && layer_a_progress >= 0x9E0u)
			{
				return;
			}
			L_04D578 = true;
		}
		else
		{
			L_04D578 = (uint8_t)probe_tile_kind_0_15 == 6u;
			if (!L_04D578)
			{
				if (OBJECT(object)->sub_step != 0u && (probe_tile_kind_0_15 & 0x400u) != 0u)
				{
					return;
				}
			}
		}
		if (L_04D578)
		{
			OBJECT(object)->x_speed = 0;
			saved_probe_tile_kind_0 = probe_tile_kind_0_15;
			*p_distance = (*p_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			stack = *p_distance;
			*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | direction;
			fetch_x_offset_0_7 = *p_frame_counter;
			y_position = 0xFFE8u;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_distance, p_frame_counter, &y_position, p_target_slot, &ground_found, &ignored);
			if (ground_found && ((uint8_t)*p_collision_tile == 3u || (uint8_t)*p_collision_tile == 6u))
			{
				*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
				probe_tile_kind_0_15 = *p_collision_tile;
				*p_distance = (int16_t)stack;
				ground_distance_0_7 = *p_distance;
				return;
			}
			*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
			probe_tile_kind_0_15 = *p_collision_tile;
			*p_distance = (int16_t)stack;
			ground_distance_0_7 = *p_distance;
		}
	}
	if ((uint8_t)probe_tile_kind_0_15 == 4u)
	{
		OBJECT(object)->animation = 0x21u;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_distance = (*p_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_distance;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object)->step++;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	*p_collision_tile &= ~0xFFu;
	*p_distance = (*p_distance & ~0xFFFFu) | 0x240u;
	ground_distance_0_7 = *p_distance;
	object_2 = object;
	*p_frame_counter = set_sprite_direction_vector(*p_collision_tile, *p_distance, object_2);
}

/* Probes the map and then sprites below the falling object; on ground (or at y 0x10 on stage 4) it snaps
   y, stops the object, clears animation flag 4, advances the step and sets action_time to 0x3F. */
void snap_object_to_ground(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_count, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint16_t sprite_flags = 0;
	uint32_t count = 0, y_position = 0;
	uint16_t stack = 0;

	count = x_position;
	fetch_x_offset_0_7 = count;
	sprite_flags = 0xFFF0u;
	set_part_priorities_from_map_tile(tile_number, sprite_flags, object, p_collision_tile, p_y_distance, &count, p_target_slot);
	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) < 0)
	{
		if (stage_number != 4u || (int16_t)OBJECT(object)->y >= 0x10)
		{
			count = x_position;
			fetch_x_offset_0_7 = count;
			y_position = palettes_00fff0_ADDRESS;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &count, &y_position, p_target_slot, &ground_found, &ignored);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (ground_found)
			{
				if ((uint8_t)probe_tile_kind_0_15 == 0xBu || (uint8_t)probe_tile_kind_0_15 == 0xCu)
				{
					*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(object)->y += *p_y_distance;
					OBJECT(object)->x_acceleration = 0;
					OBJECT(object)->x_speed = 0;
					OBJECT(object)->y_acceleration = 0;
					OBJECT(object)->y_speed = 0;
					OBJECT(object)->animation_flags &= ~4u;
					OBJECT(object + 0x80u)->animation_flags &= ~4u;
					OBJECT(object)->step++;
					OBJECT(object)->action_time = 0x3Fu;
				}
				else if ((uint8_t)probe_tile_kind_0_15 < 8u && (uint8_t)probe_tile_kind_0_15 != 5u)
				{
					if ((uint8_t)probe_tile_kind_0_15 == 3u || (uint8_t)probe_tile_kind_0_15 == 6u)
					{
						*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						stack = *p_y_distance;
						count = x_position;
						fetch_x_offset_0_7 = count;
						y_position = 0xFFE8u;
						check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &count, &y_position, p_target_slot, &ground_found, &ignored);
						probe_tile_kind_0_15 = *p_collision_tile;
						if (ground_found == 0u || ((uint8_t)probe_tile_kind_0_15 != 3u && (uint8_t)probe_tile_kind_0_15 != 6u))
						{
							*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
							ground_distance_0_7 = *p_y_distance;
							*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
							OBJECT(object)->y += *p_y_distance;
							OBJECT(object)->x_acceleration = 0;
							OBJECT(object)->x_speed = 0;
							OBJECT(object)->y_acceleration = 0;
							OBJECT(object)->y_speed = 0;
							OBJECT(object)->animation_flags &= ~4u;
							OBJECT(object + 0x80u)->animation_flags &= ~4u;
							OBJECT(object)->step++;
							OBJECT(object)->action_time = 0x3Fu;
						}
						else
						{
							*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
							ground_distance_0_7 = *p_y_distance;
						}
					}
					else
					{
						*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						OBJECT(object)->y += *p_y_distance;
						OBJECT(object)->x_acceleration = 0;
						OBJECT(object)->x_speed = 0;
						OBJECT(object)->y_acceleration = 0;
						OBJECT(object)->y_speed = 0;
						OBJECT(object)->animation_flags &= ~4u;
						OBJECT(object + 0x80u)->animation_flags &= ~4u;
						OBJECT(object)->step++;
						OBJECT(object)->action_time = 0x3Fu;
					}
				}
			}
		}
		else
		{
			OBJECT(object)->y = 0x10u;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			OBJECT(object)->animation_flags &= ~4u;
			OBJECT(object + 0x80u)->animation_flags &= ~4u;
			OBJECT(object)->step++;
			OBJECT(object)->action_time = 0x3Fu;
		}
	}
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
}

/* Updates the rider's map collision animations and checks for contact with a platform surface. */
void update_rider_platform_contact(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed, uint32_t *p_target_slot)
{
	uint32_t ignored = 0, map_x_position = 0, sprite_flags = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	map_x_position = x_position;
	fetch_x_offset_0_7 = map_x_position;
	sprite_flags = palettes_00fff0_ADDRESS;
	update_map_collision_animations(tile_number, object, p_collision_tile, p_y_distance, &map_x_position, &sprite_flags, &ignored);
	*p_speed = fetch_x_offset_16_31 & ~0xFFFFu;
	probe_y_0_15 = palettes_00fff0_ADDRESS;
	check_object_platform_contact(x_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_speed, p_target_slot);
}

/* Checks for a sprite collision at the object's position, sets or clears the object's contact flag from
   the platform data, decrements the platform timer, and resets the object when the timer expires. */
void check_object_platform_contact(uint16_t x_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_platform_flags, uint32_t *p_target_slot)
{
	uint32_t platform_flags = *p_platform_flags;
	uint8_t contact_bit_index = 0;
	uint16_t y_position = 0;
	uint16_t action_time = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_collision_apply_offset(x_position, y_position, tile_number, object, sr_system, p_collision_tile, p_y_distance, &platform_flags, p_target_slot);
	platform_flags = LINKED(platform_flags, OBJECT(object)->action_time);
	contact_bit_index = (uint16_t)platform_flags;
	platform_flags = LINKED(platform_flags, (uint16_t)platform_flags >> 4);
	platform_flags = LINKED(platform_flags, (uint16_t)(platform_flags << 1));
	platform_flags = LINKED(platform_flags, platform_contact_flicker_bit_pattern[(uint16_t)platform_flags / 2u]);
	if ((platform_flags & shl32(1u, (int)(contact_bit_index & 0xFu))) != 0u)
	{
		OBJECT(object)->flags |= 0x80u;
		OBJECT(object + 0x80u)->flags |= 0x80u;
	}
	else
	{
		OBJECT(object)->flags &= 0x7Fu;
		OBJECT(object + 0x80u)->flags &= 0x7Fu;
	}
	action_time = OBJECT(object)->action_time;
	OBJECT(object)->action_time = action_time - 1u;
	if (action_time == 0u)
	{
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
		OBJECT(object)->sprite_control = 0u;
		OBJECT(object)->draw_order = 0u;
		OBJECT(object)->frame_extra = 0u;
	}
	fetch_x_offset_0_7 = platform_flags;
	*p_platform_flags = (*p_platform_flags & 0xFFFF0000u) | (platform_flags & 0xFFFFu);
}

/* Dispatches the rider's action sub-state to landing, ground check, shooting, state update, or platform
   contact. */
void dispatch_rider_action_substate(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch (OBJECT(rider)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		resolve_rider_map_direction(x_position, y_position, tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		rider_check_ground_below(x_position, y_position, tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		rider_shoot_and_check_hit(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 3:
		rider_update_state_and_check(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 4:
		rider_check_platform_contact(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks map direction and a ground probe: on ground it applies the platform offset, snaps y (unless the
   tile kind is 0xB), skips two steps and stops the rider; with no ground it advances one step and sets
   gravity -0x40 so the rider falls; both cases push a wave command. */
void resolve_rider_map_direction(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0, rider_y_position = 0, updated_x_position = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	OBJECT(object)->flags &= ~8u;
	updated_x_position = x_position;
	fetch_x_offset_0_7 = updated_x_position;
	rider_y_position = y_position;
	check_sprite_collision(tile_number, object, sr_system, p_collision_tile, p_y_distance, &updated_x_position, &rider_y_position, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found)
	{
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position(*p_collision_tile, object, *p_target_slot);
		if ((uint8_t)probe_tile_kind_0_15 != 0xBu)
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_y_distance;
		}
		OBJECT(object)->step += 2u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		queue_score_for_hit(rider_y_position, object);
	}
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y_acceleration = -0x40;
		queue_score_for_hit(rider_y_position, object);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks map direction and resets velocity when the rider's vertical speed is too negative, then checks
   sprite collision to land the rider on a surface. */
void rider_check_ground_below(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t updated_x_position = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if (OBJECT(object)->y_speed < 0)
	{
		updated_x_position = x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, sr_system, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found)
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_y_distance;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			OBJECT(object)->step++;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the rider's map animations, switches it to animation 0x22 and advances its step, queues a
   sound effect, then checks sprite collision and applies the offset to the hit target. */
void rider_shoot_and_check_hit(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint8_t sound_byte = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	OBJECT(object)->animation = 0x22u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	sound_byte = 0x20u;
	queue_or_play_sound(sound_byte, 0u);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Updates the rider's map animations; when its animation has finished it advances the step and sets
   action_time to 0x3F, then checks sprite collision and applies the offset. */
void rider_update_state_and_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->action_time = 0x3Fu;
	}
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Updates rider animations and checks for platform contact beneath the rider, storing the platform flags
   and target slot. */
void rider_check_platform_contact(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_platform_flags, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	*p_platform_flags = fetch_x_offset_16_31 & ~0xFFFFu;
	check_object_platform_contact(x_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_platform_flags, p_target_slot);
}

/* Unused: Dispatches the rider's sub-state at offset 0x73 to the landing check, ground check, disembark
   state, boss hit animation, or platform contact handler. */
void enemy_rider_step_dispatch_landing_ground_disembark_hit(uint8_t x_position, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t platform_flags, uint32_t rider, uint8_t sr_system)
{
	switch (OBJECT(rider)->step)
	{
	case 0:
		check_rider_landing_for_system(x_position, tile_number, collision_tile, y_distance, rider, sr_system);
		return;
	case 1:
		check_rider_ground(x_position, tile_number, collision_tile, y_distance, rider, sr_system);
		return;
	case 2:
		rider_set_disembark_state(x_position, tile_number, collision_tile, y_distance, rider);
		return;
	case 3:
		advance_step_on_animation_end(rider);
		return;
	case 4:
		check_rider_platform_contact(x_position, tile_number, collision_tile, y_distance, platform_flags, rider, sr_system);
		return;
	}
}

/* Checks whether the rider lands on a surface for the given system, passing through the collision and
   distance values. */
void check_rider_landing_for_system(uint16_t x_position, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t rider, uint8_t sr_system)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	resolve_rider_map_direction(x_position, y_position, tile_number, rider, sr_system, &collision_tile, &y_distance, &ignored, &ignored_2);
}

/* Combines the high byte of the x position with the given low byte and calls rider_check_ground_below to
   test the rider's landing surface. */
void check_rider_ground(uint16_t x_position, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t object, uint8_t sr_system)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	rider_check_ground_below(x_position, y_position, tile_number, object, sr_system, &collision_tile, &y_distance, &ignored, &ignored_2);
}

/* Updates rider animations and sets the object's animation and state fields to transition the rider to a
   disembarking or walking state. */
void rider_set_disembark_state(uint16_t x_position, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t object)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, &collision_tile, &y_distance, &ignored, &ignored_2, &ignored_3);
	OBJECT(object)->animation = 0x23u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	OBJECT(object)->draw_order = 2u;
	OBJECT(object + 0x80u)->draw_order = 2u;
	OBJECT(object + 0x100u)->draw_order = 2u;
}

/* When the object's animation has finished (animation_flags bit 2), advances its step and sets its
   action timer to 0x3F. */
void advance_step_on_animation_end(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->action_time = 0x3Fu;
	}
}

/* Checks whether the rider's object is standing on a platform and updates the collision tile, vertical
   distance, and platform flags. */
void check_rider_platform_contact(uint8_t direction, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t platform_flags, uint32_t object, uint8_t sr_system)
{
	uint32_t ignored = 0;

	check_object_platform_contact(direction, tile_number, object, sr_system, &collision_tile, &y_distance, &platform_flags, &ignored);
}

/* Reads the rider's sub-state from offset 0x73 and dispatches to the explosion init, dismount, sprite
   collision, ground snap, or platform update handler. */
void dispatch_rider_substate_group(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t y_speed = 0;

	switch (OBJECT(rider)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_speed = probe_y_0_15 & 0xFFFFu;
		collide_hit_init_explosion(x_position, y_speed, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 1:
		handle_rider_dismount(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		resolve_substate_collision(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 3:
		snap_rider_to_ground(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 4:
		update_rider_platform(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
}

/* Starts the object's hit reaction: advances its step, stops its movement, turns it to an angle set by
   the side it was hit from (copied to its sub-objects), starts animation 0x24, checks sprite collision
   with a random pick of landing spot, and enqueues a wave command. */
void collide_hit_init_explosion(uint16_t direction, uint16_t y_speed, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_component, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint8_t angle = 0;
	uint32_t sprite_check_x = 0, sprite_check_y = 0;

	OBJECT(object)->step++;
	OBJECT(object)->flags &= ~8u;
	OBJECT(object)->mirrored = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	angle = 0x40u;
	if ((OBJECT(object)->hit & 0x80u) == 0u)
		angle = (uint8_t)(0u - angle);
	OBJECT(object)->angle = angle;
	OBJECT(object + 0x80u)->angle = angle;
	OBJECT(object + 0x100u)->angle = angle;
	OBJECT(object)->sub_step = 0u;
	sprite_check_x = direction;
	fetch_x_offset_0_7 = sprite_check_x;
	sprite_check_y = y_speed;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &sprite_check_x, &sprite_check_y, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found)
	{
		sprite_check_y = generate_random_seed(sprite_check_y);
		if ((uint8_t)sprite_check_y >= 0x60u)
		{
			*p_collision_tile = (*p_collision_tile & ~0xFFFFu) | (probe_tile_kind_0_15 & 0x400u);
			*p_collision_tile = (*p_collision_tile & ~0xFFFFu) | ((uint16_t)*p_collision_tile >> 8);
			probe_tile_kind_0_15 = *p_collision_tile;
			OBJECT(object)->sub_step = *p_collision_tile;
			OBJECT(object)->action_time_byte = m68k_shift(M68K_ROR, (uint16_t)(OBJECT(object)->y - 0x18u), 4u, 0u, 16);
		}
	}
	OBJECT(object)->animation = 0x24u;
	OBJECT(object)->animation_flags = 0u;
	queue_score_for_hit(sprite_check_y, object);
	*p_y_component = (*p_y_component & 0xFFFF0000u) | (sprite_check_x & 0xFFFFu);
}

/* Updates the rider's map direction and, when its animation ends, advances its step and throws it off
   with a direction vector (mirrored by the sign of its angle) and an upward acceleration. */
void handle_rider_dismount(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_landing_count, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t object_2 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_landing_count, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object)->sub_step = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0xE0u;
		if ((int8_t)OBJECT(object)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = -0x40;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x640u;
		ground_distance_0_7 = *p_y_distance;
		object_2 = object;
		*p_landing_count = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
	}
}

/* Moves the thrown object through its arc: clamps its upward speed, checks map collision while falling
   and sprite collision while rising, and on landing on a hit tile starts animation 0x25 (0x21 for tile
   kind 4), stops it, advances its step and bounces it with a short direction vector. */
void resolve_substate_collision(uint16_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_frame_counter, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint16_t sprite_flags = 0;
	uint32_t ignored = 0, object_2 = 0, y_position = 0;
	uint16_t stack = 0, saved_probe_tile_kind_0 = 0;

	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) >= 0)
	{
		*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | direction;
		fetch_x_offset_0_7 = *p_frame_counter;
		sprite_flags = 0xFFF0u;
		set_part_priorities_from_map_tile(tile_number, sprite_flags, object, p_collision_tile, p_speed, p_frame_counter, p_target_slot);
	}
	else if (OBJECT(object)->sub_step == 0u || (uint8_t)m68k_shift(M68K_ROR, OBJECT(object)->y, 4u, 0u, 16) < OBJECT(object)->action_time_byte)
	{
		*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | direction;
		fetch_x_offset_0_7 = *p_frame_counter;
		sprite_flags = 0xFFF0u;
		set_part_priorities_from_map_tile(tile_number, sprite_flags, object, p_collision_tile, p_speed, p_frame_counter, &ignored);
		*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | direction;
		fetch_x_offset_0_7 = *p_frame_counter;
		y_position = palettes_00fff0_ADDRESS;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_speed, p_frame_counter, &y_position, p_target_slot, &ground_found, &ignored_2);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found)
		{
			if ((uint8_t)probe_tile_kind_0_15 == 0xBu || (uint8_t)probe_tile_kind_0_15 == 0xCu)
			{
				if ((uint8_t)probe_tile_kind_0_15 != 4u)
					OBJECT(object)->animation = 0x25u;
				else
					OBJECT(object)->animation = 0x21u;
				OBJECT(object)->animation_flags = 0u;
				*p_speed = (*p_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(object)->y += *p_speed;
				OBJECT(object)->x_acceleration = 0;
				OBJECT(object)->x_speed = 0;
				OBJECT(object)->y_acceleration = 0;
				OBJECT(object)->y_speed = 0;
				OBJECT(object)->step++;
				OBJECT(object)->x_acceleration = 0;
				OBJECT(object)->y_acceleration = -0x40;
				*p_collision_tile &= ~0xFFu;
				*p_speed = (*p_speed & ~0xFFFFu) | 0x240u;
				ground_distance_0_7 = *p_speed;
				object_2 = object;
				*p_frame_counter = set_sprite_direction_vector(*p_collision_tile, *p_speed, object_2);
			}
			else if ((uint8_t)probe_tile_kind_0_15 < 8u && (uint8_t)probe_tile_kind_0_15 != 5u)
			{
				if ((uint8_t)probe_tile_kind_0_15 == 3u || (uint8_t)probe_tile_kind_0_15 == 6u)
				{
					OBJECT(object)->x_speed = 0;
					saved_probe_tile_kind_0 = probe_tile_kind_0_15;
					*p_speed = (*p_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					stack = *p_speed;
					*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | direction;
					fetch_x_offset_0_7 = *p_frame_counter;
					y_position = 0xFFE8u;
					check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_speed, p_frame_counter, &y_position, p_target_slot, &ground_found, &ignored_2);
					if (ground_found == 0u || ((uint8_t)*p_collision_tile != 3u && (uint8_t)*p_collision_tile != 6u))
					{
						*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
						probe_tile_kind_0_15 = *p_collision_tile;
						*p_speed = (int16_t)stack;
						ground_distance_0_7 = *p_speed;
						if ((uint8_t)probe_tile_kind_0_15 != 4u)
							OBJECT(object)->animation = 0x25u;
						else
							OBJECT(object)->animation = 0x21u;
						OBJECT(object)->animation_flags = 0u;
						*p_speed = (*p_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						OBJECT(object)->y += *p_speed;
						OBJECT(object)->x_acceleration = 0;
						OBJECT(object)->x_speed = 0;
						OBJECT(object)->y_acceleration = 0;
						OBJECT(object)->y_speed = 0;
						OBJECT(object)->step++;
						OBJECT(object)->x_acceleration = 0;
						OBJECT(object)->y_acceleration = -0x40;
						*p_collision_tile &= ~0xFFu;
						*p_speed = (*p_speed & ~0xFFFFu) | 0x240u;
						ground_distance_0_7 = *p_speed;
						object_2 = object;
						*p_frame_counter = set_sprite_direction_vector(*p_collision_tile, *p_speed, object_2);
						return;
					}
					*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
					probe_tile_kind_0_15 = *p_collision_tile;
					*p_speed = (int16_t)stack;
					ground_distance_0_7 = *p_speed;
				}
				else if (OBJECT(object)->sub_step == 0u || (probe_tile_kind_0_15 & 0x400u) == 0u)
				{
					if ((uint8_t)probe_tile_kind_0_15 != 4u)
						OBJECT(object)->animation = 0x25u;
					else
						OBJECT(object)->animation = 0x21u;
					OBJECT(object)->animation_flags = 0u;
					*p_speed = (*p_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(object)->y += *p_speed;
					OBJECT(object)->x_acceleration = 0;
					OBJECT(object)->x_speed = 0;
					OBJECT(object)->y_acceleration = 0;
					OBJECT(object)->y_speed = 0;
					OBJECT(object)->step++;
					OBJECT(object)->x_acceleration = 0;
					OBJECT(object)->y_acceleration = -0x40;
					*p_collision_tile &= ~0xFFu;
					*p_speed = (*p_speed & ~0xFFFFu) | 0x240u;
					ground_distance_0_7 = *p_speed;
					object_2 = object;
					*p_frame_counter = set_sprite_direction_vector(*p_collision_tile, *p_speed, object_2);
					return;
				}
			}
		}
	}
	else
		*p_frame_counter = reset_part_priorities(*p_frame_counter, object);
}

/* Snaps the rider's object to the ground surface using map and sprite collision checks, clearing
   vertical state and updating the landing counter. */
void snap_rider_to_ground(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_landing_count, uint32_t *p_target_slot)
{
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	snap_object_to_ground(x_position, tile_number, object, p_collision_tile, p_y_distance, p_landing_count, p_target_slot);
}

/* Forwards the rider's position and object to update_rider_platform_contact to refresh platform
   collision state and map animations. */
void update_rider_platform(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed, uint32_t *p_target_slot)
{
	update_rider_platform_contact(x_position, tile_number, object, p_collision_tile, p_y_distance, p_speed, p_target_slot);
}
