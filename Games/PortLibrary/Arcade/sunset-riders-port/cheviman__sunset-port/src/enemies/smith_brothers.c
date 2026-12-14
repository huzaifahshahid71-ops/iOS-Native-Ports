/**
 *    Name:        enemies/smith_brothers.c
 *    Description: the Smith Brothers
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Steps a Smith brother's current state, handling pre-spawning, aiming, proximity checks, delay
   countdown, and state flag transitions, and writing back the speed values. */
void step_brother_state(uint32_t brother, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint16_t state_shift = 0;

	state_shift = (uint16_t)((uint32_t)(int8_t)OBJECT(brother)->step << 2);
	switch (state_shift)
	{
	case 0:
		update_brother_pre_spawning(state_shift, brother, p_screen_x, p_screen_y, p_speed_flag, p_speed_x, p_speed_y);
		break;
	case 4:
		aim_rider_with_proximity_check(brother, p_speed_x, p_speed_y);
		break;
	case 8:
		check_boss_state_flags(brother);
		break;
	case 12:
		force_boss_state_four(brother);
		break;
	case 16:
		check_rider_proximity_reanimate(brother);
		break;
	case 20:
		update_brother_delay_countdown(state_shift, brother, p_screen_x, p_screen_y, p_speed_flag, p_speed_x, p_speed_y);
		break;
	case 24:
		aim_rider_and_face_forward(brother, p_speed_x, p_speed_y);
		break;
	}
}

/* Updates the Smith brothers' pre-spawning phase, resetting the timer and spacing or checking screen
   proximity and advancing the sprite speed counters. */
void update_brother_pre_spawning(uint32_t speed_x, uint32_t brother, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x_low, uint32_t *p_speed_y)
{
	uint32_t speed_y = *p_speed_y;
	uint32_t sprite_nearby = 0;
	uint32_t delay = 0, object = 0;

	if (OBJECT(brother)->delay == 0u)
	{
		fetch_x_offset_0_7 = 0x78u;
		delay = 0x12Cu;
		speed_y = 0x78u;
		randomise_group_spacing(speed_y, p_speed_x_low, &delay);
		OBJECT(brother)->delay = delay;
		OBJECT(brother)->action = 2u;
		OBJECT(brother)->step = 0u;
	}
	else
	{
		sprite_nearby = check_rider_screen_proximity(brother);
		if (sprite_nearby)
		{
			OBJECT(brother)->action = 2u;
			OBJECT(brother)->step = 0u;
		}
		else
		{
			update_nearest_player(brother, p_screen_x, p_screen_y, p_speed_flag, p_speed_x_low, &speed_y, &speed_x, &object);
			if (OBJECT(object)->mode != 0u)
				OBJECT(brother)->step++;
		}
	}
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Aims the rider at the screen position, then sets its facing flags and movement state based on a
   proximity check or a countdown timer. */
void aim_rider_with_proximity_check(uint32_t rider, uint32_t *p_angle, uint32_t *p_direction_vector)
{
	uint32_t sprite_nearby = 0;
	uint8_t wait = 0;

	aim_rider_at_screen_position_wide(rider, p_angle, p_direction_vector);
	if (OBJECT(rider + 0x80u)->step != 0u)
	{
		OBJECT(rider)->animation_flags |= 1u;
		OBJECT(rider + 0x80u)->animation_flags |= 1u;
		OBJECT(rider + 0x100u)->animation_flags |= 1u;
		OBJECT(rider + 0x180u)->animation_flags |= 1u;
		OBJECT(rider)->step++;
		OBJECT(rider)->script_flags |= 0x10u;
		return;
	}
	sprite_nearby = check_rider_screen_proximity(rider);
	if (sprite_nearby)
	{
		OBJECT(rider)->action = 2u;
		OBJECT(rider)->step = 0u;
		return;
	}
	wait = OBJECT(rider)->wait;
	OBJECT(rider)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(rider)->animation_flags |= 1u;
		OBJECT(rider + 0x80u)->animation_flags |= 1u;
		OBJECT(rider + 0x100u)->animation_flags |= 1u;
		OBJECT(rider + 0x180u)->animation_flags |= 1u;
		OBJECT(rider)->step++;
		OBJECT(rider)->script_flags |= 0x10u;
		return;
	}
	OBJECT(rider)->step--;
	OBJECT(rider)->animation_flags |= 1u;
	OBJECT(rider + 0x80u)->animation_flags |= 1u;
	OBJECT(rider + 0x100u)->animation_flags |= 1u;
	OBJECT(rider + 0x180u)->animation_flags |= 1u;
}

/* Consumes the object's script_flags: flag 2 sends it to step 4; otherwise flag 1 clears the
   animation-finished flags of its four parts and goes to step 5 with a wait from the difficulty table if
   flag 0x10 was set, else to the next step. */
void check_boss_state_flags(uint32_t object)
{
	uint8_t flags_before = 0, flags_aim_bit = 0, state_flags = 0;

	flags_before = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = flags_before & ~2u;
	if ((flags_before & 2u) != 0u)
	{
		OBJECT(object)->step = 4u;
		return;
	}
	flags_aim_bit = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = flags_aim_bit & ~1u;
	if ((flags_aim_bit & 1u) == 0u)
		return;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	OBJECT(object + 0x180u)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->step = 0u;
	state_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = state_flags & 0xEFu;
	if ((state_flags & 0x10u) != 0u)
	{
		OBJECT(object)->step = 5u;
		OBJECT(object)->wait = TABLE8(rider_motion_records_71, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(object)->step++;
}

/* Forces the object's state byte at 0x73 to 4 when the flag at offset 0x16 bit 2 is set. */
void force_boss_state_four(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
		OBJECT(object)->step = 4u;
}

/* When the rider's animation has ended, switches it to action 2 if a sprite is near the screen proximity
   check, otherwise restarts it at step 0 with a random wave animation. */
void check_rider_proximity_reanimate(uint32_t rider)
{
	uint32_t sprite_nearby = 0;

	if ((OBJECT(rider)->animation_flags & 4u) == 0u)
		return;
	sprite_nearby = check_rider_screen_proximity(rider);
	if (sprite_nearby)
	{
		OBJECT(rider)->action = 2u;
		OBJECT(rider)->step = 0u;
		return;
	}
	OBJECT(rider)->step = 0u;
	set_random_wait_by_difficulty(rider);
}

/* Counts down the brothers' entry delay while the animation flag is set, checking screen proximity and
   advancing the sub-state when the delay expires. */
void update_brother_delay_countdown(uint32_t speed_x, uint32_t brother, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x_low, uint32_t *p_speed_y)
{
	uint32_t sprite_nearby = 0;
	uint32_t object = 0;
	uint8_t wait = 0;

	if ((OBJECT(brother)->animation_flags & 4u) == 0u)
		return;
	sprite_nearby = check_rider_screen_proximity(brother);
	if (sprite_nearby)
	{
		OBJECT(brother)->action = 2u;
		OBJECT(brother)->step = 0u;
		return;
	}
	wait = OBJECT(brother)->wait;
	OBJECT(brother)->wait = wait - 1u;
	if (wait != 1u)
		return;
	OBJECT(brother)->step++;
	update_nearest_player(brother, p_screen_x, p_screen_y, p_speed_flag, p_speed_x_low, p_speed_y, &speed_x, &object);
	if (OBJECT(object)->mode == 0u)
	{
		OBJECT(brother)->step = 4u;
		return;
	}
}

/* Aims the rider at the screen position, forces its facing flags, and sets its movement state to 2. */
void aim_rider_and_face_forward(uint32_t rider, uint32_t *p_angle, uint32_t *p_direction_vector)
{
	aim_rider_at_screen_position_wide(rider, p_angle, p_direction_vector);
	OBJECT(rider)->animation_flags |= 1u;
	OBJECT(rider + 0x80u)->animation_flags |= 1u;
	OBJECT(rider + 0x100u)->animation_flags |= 1u;
	OBJECT(rider + 0x180u)->animation_flags |= 1u;
	OBJECT(rider)->step = 2u;
	OBJECT(rider)->script_flags |= 0x10u;
}

/* Computes the rider's aim angle toward its target sprite, clamps it to the range from -0x40 to 0x40,
   stores it as the aim angle and angle of the rider and its three sub-objects, and returns the combined
   angle and direction. */
void aim_rider_at_screen_position_wide(uint32_t rider, uint32_t *p_combined_angle, uint32_t *p_direction_vector)
{
	uint32_t ignored_2 = 0;
	uint8_t aim_angle_byte = 0;
	uint32_t ignored = 0, rider_slot = 0, sprite_entry = 0;

	rider_slot = rider;
	get_nearest_player_object(rider_slot, &ignored, &sprite_entry, &ignored_2);
	compute_sprite_facing_from_offset(rider, rider_slot, sprite_entry, p_combined_angle, p_direction_vector, &ignored);
	aim_angle_byte = OBJECT(rider)->aim_angle;
	if (aim_angle_byte >= 0x80u)
	{
		if (aim_angle_byte < 0xC0u)
			aim_angle_byte = 0xC0u;
	}
	else if ((int8_t)aim_angle_byte > 0x40)
		aim_angle_byte = 0x40u;
	OBJECT(rider)->aim_angle = aim_angle_byte;
	OBJECT(rider)->angle = aim_angle_byte;
	OBJECT(rider + 0x80u)->angle = aim_angle_byte;
	OBJECT(rider + 0x100u)->angle = aim_angle_byte;
	OBJECT(rider + 0x180u)->angle = aim_angle_byte;
}

/* Runs the rider object's current state, dispatching to the matching handler for dismount, walking,
   jumping or stopping. */
uint32_t run_rider_state(uint32_t return_value, uint32_t object)
{
	switch (OBJECT(object)->step)
	{
	case 0:
		set_boss_screen_speed(object);
		return return_value;
	case 1:
		return check_rider_screen_edge(object);
	case 2:
		begin_dismount_transition(object);
		return return_value;
	case 3:
		activate_boss_walk_state(object);
		return return_value;
	case 4:
		return advance_rider_frame(object);
	case 5:
		stop_rider_movement(object);
		return return_value;
	case 6:
		start_rider_jump(object);
		return return_value;
	}
	unreachable();
}

/* When the object's x is below 0x118 it stops and jumps to step 2; otherwise it starts animation 7, sets
   its x speed to 0x100 toward the left, sets the matching angle on its four parts and advances its step. */
void set_boss_screen_speed(uint32_t object)
{
	uint8_t angle = 0;
	uint16_t x_speed = 0;

	if (OBJECT(object)->x < 0x118u)
	{
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->step = 2u;
		return;
	}
	OBJECT(object)->animation = 7u;
	OBJECT(object)->animation_flags = 0u;
	x_speed = 0x100u;
	angle = 0x40u;
	if (OBJECT(object)->x >= 0x100u)
	{
		x_speed = (uint16_t)(0u - x_speed);
		angle = (uint8_t)(0u - angle);
	}
	OBJECT(object)->step++;
	OBJECT(object)->x_speed = x_speed;
	OBJECT(object)->angle = angle;
	OBJECT(object + 0x80u)->angle = angle;
	OBJECT(object + 0x100u)->angle = angle;
	OBJECT(object + 0x180u)->angle = angle;
	probe_y_0_15 = angle;
	second_probe_x_0_15 = x_speed;
}

/* Finds a nearby rider and, if the object's x position is past the left screen edge, stops horizontal
   movement and advances its state, otherwise sets it moving left. */
uint32_t check_rider_screen_edge(uint32_t object)
{
	uint32_t nearby_rider_index = 0;

	nearby_rider_index = find_nearby_rider(object);
	if (OBJECT(object)->x < 0x118u)
	{
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->step = 2u;
		return nearby_rider_index;
	}
	OBJECT(object)->x_speed = -0x100;
	OBJECT(object)->angle = 0xC0u;
	OBJECT(object + 0x80u)->angle = 0xC0u;
	OBJECT(object + 0x100u)->angle = 0xC0u;
	OBJECT(object + 0x180u)->angle = 0xC0u;
	probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | 0xC0u;
	return nearby_rider_index;
}

/* Advances the object's state, sets animation frame to eight, clears its velocities, and disables a
   movement flag bit. */
void begin_dismount_transition(uint32_t object)
{
	OBJECT(object)->step++;
	OBJECT(object)->animation = 8u;
	OBJECT(object)->animation_flags = 0u;
	clear_object_velocities(object);
	OBJECT(object)->combat &= 0xBFu;
}

/* Dispatches the left Smith brother's state through its handler table to init_brother_left,
   set_object_hit_state or two do-nothing states. */
uint32_t run_brother_left_state(uint32_t return_value, uint16_t state_index, uint32_t brother)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(smith_brother_left_states, 0x8u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case init_brother_left_ADDRESS:
		return init_brother_left(brother);
	case empty_brother_state_a_ADDRESS:
		empty_brother_state_a();
		return return_value;
	case set_object_hit_state_ADDRESS:
		set_object_hit_state(brother);
		return return_value;
	case empty_brother_state_b_ADDRESS:
		empty_brother_state_b();
		return return_value;
	}
	unreachable();
}

/* Dispatches the right Smith brother's state through its handler table to init_brother_right,
   set_object_hit_state or two do-nothing states. */
uint32_t run_brother_right_state(uint32_t return_value, uint16_t state_index, uint32_t brother)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(smith_brother_right_states, 0x8u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case init_brother_right_ADDRESS:
		return init_brother_right(brother);
	case empty_brother_state_a_ADDRESS:
		empty_brother_state_a();
		return return_value;
	case set_object_hit_state_ADDRESS:
		set_object_hit_state(brother);
		return return_value;
	case empty_brother_state_b_ADDRESS:
		empty_brother_state_b();
		return return_value;
	}
	unreachable();
}

/* Initialises the left Smith brother: clears the low byte of its link, selects animation 0 and colour
   override 0x56 for its four sprite parts, and calls load_smith_bros_parts. */
uint32_t init_brother_left(uint32_t object)
{
	OBJECT(object)->link &= 0xFFFFFF00u;
	OBJECT(object)->colour_override = 0x56u;
	OBJECT(object + 0x80u)->colour_override = 0x56u;
	OBJECT(object + 0x100u)->colour_override = 0x56u;
	OBJECT(object + 0x180u)->colour_override = 0x56u;
	OBJECT(object)->animation = 0u;
	return load_smith_bros_parts(object);
}

/* Initialises the right Smith brother: selects animation 1 and colour override 0x57 for its four sprite
   parts, sets the low byte of its link to 1, and calls load_smith_bros_parts. */
uint32_t init_brother_right(uint32_t object)
{
	OBJECT(object)->animation = 1u;
	OBJECT(object)->colour_override = 0x57u;
	OBJECT(object + 0x80u)->colour_override = 0x57u;
	OBJECT(object + 0x100u)->colour_override = 0x57u;
	OBJECT(object + 0x180u)->colour_override = 0x57u;
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFF00u) | 0x1u;
	return load_smith_bros_parts(object);
}

/* Loads the Smith brothers' parts table into the object, sets its initial direction and animations
   pointer, sets boss_active and clears boss_helper_count, sets its delay to 0x4B0 and advances its
   state. */
uint32_t load_smith_bros_parts(uint32_t object)
{
	uint32_t ignored = 0, parts_remaining = 0, parts_table_pointer = 0;

	OBJECT(object)->animations = common_type_minus_18_first_animation_ADDRESS;
	boss_active = 1u;
	boss_helper_count = 0u;
	parts_table_pointer = smith_bros_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &parts_table_pointer);
	set_boss_health_by_player_count(object, parts_table_pointer);
	OBJECT(object)->sub_step = 0u;
	OBJECT(object)->delay = 0x4B0u;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Does nothing: an empty state handler (a bare return) that the left and right brother state tables use
   for a state with nothing to do. */
void empty_brother_state_a(void)
{
}

/* Decrements the object's state; when boss_helper_count is set it flags the boss as defeated
   (boss_death_cleanup, boss_defeated) and advances scene_step; then switches the object to action 3,
   step 0. */
void set_object_hit_state(uint32_t object)
{
	OBJECT(object)->state--;
	if (boss_helper_count != 0u)
	{
		boss_death_cleanup = 1u;
		boss_defeated = 1u;
		scene_step++;
	}
	OBJECT(object)->action = 3u;
	OBJECT(object)->step = 0u;
}

/* Does nothing: an empty state handler (a bare return) that the left and right brother state tables use
   for a state with nothing to do. */
void empty_brother_state_b(void)
{
}

/* Dispatches the Smith brother's action: 0 and 1 run its two entry sequences, 2 steps its scroll state
   and 3 runs its main state machine. */
void dispatch_object_state_machine(uint32_t object, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_scroll_tile, uint32_t *p_wave_data)
{
	switch (OBJECT(object)->action)
	{
	case 0:
		run_brother_entry_a(object);
		return;
	case 1:
		run_brother_entry_b(object);
		return;
	case 2:
		step_brother_scroll_state(object, p_screen_x, p_screen_y, p_speed_flag, p_speed_x, p_scroll_tile, p_wave_data);
		return;
	case 3:
		step_brother_state_machine(object, p_screen_x, p_screen_y, p_speed_flag, p_speed_x, p_scroll_tile, p_wave_data);
		return;
	}
}

/* Runs the first Smith brother entry sequence by step: wait for boss_helper_count, start animation 7
   with a wait of 16, count that wait down, then move to action 2 once boss_active is clear. */
void run_brother_entry_a(uint32_t object)
{
	switch (OBJECT(object)->step)
	{
	case 0:
		brother_entry_a_wait_for_helper(object);
		return;
	case 1:
		brother_entry_a_start_animation(object);
		return;
	case 2:
		brother_entry_a_count_down_wait(object);
		return;
	case 3:
		brother_entry_a_finish(object);
		return;
	}
}

/* When boss_helper_count is non-zero, advances the object's step, clears the animation-finished flag on
   it and its next two parts, and sets it mirrored. */
void brother_entry_a_wait_for_helper(uint32_t player)
{
	if (boss_helper_count != 0u)
	{
		OBJECT(player)->step++;
		OBJECT(player)->animation_flags &= ~4u;
		OBJECT(player + 0x80u)->animation_flags &= ~4u;
		OBJECT(player + 0x100u)->animation_flags &= ~4u;
		OBJECT(player)->mirrored = 1u;
	}
}

/* When the object's animation has finished, starts animation 7, advances its step and sets its wait to
   16. */
void brother_entry_a_start_animation(uint32_t player)
{
	if ((OBJECT(player)->animation_flags & 4u) != 0u)
	{
		OBJECT(player)->animation = 7u;
		OBJECT(player)->animation_flags = 0u;
		OBJECT(player)->step++;
		OBJECT(player)->wait = 0x10u;
	}
}

/* Counts the object's wait down; when it reaches 1, advances the step and clears boss_helper_count. */
void brother_entry_a_count_down_wait(uint32_t player)
{
	uint8_t wait = 0;

	wait = OBJECT(player)->wait;
	OBJECT(player)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(player)->step++;
		boss_helper_count = 0u;
	}
}

/* When boss_active is clear, sets the object's combat bits 0xC0, moves it to action 2 (step 0) and
   starts animation 2. */
void brother_entry_a_finish(uint32_t player)
{
	if (boss_active == 0u)
	{
		OBJECT(player)->combat |= 0xC0u;
		OBJECT(player)->action += 2u;
		OBJECT(player)->step = 0u;
		OBJECT(player)->animation = 2u;
		OBJECT(player)->animation_flags = 0u;
	}
}

/* Runs the second Smith brother entry sequence by step: turn its four parts to angle 0x40, start
   animation 8 when the current one ends, set boss_helper_count when that ends, then move to action 2
   once boss_helper_count is clear. */
void run_brother_entry_b(uint32_t object)
{
	switch (OBJECT(object)->step)
	{
	case 0:
		brother_entry_b_turn_parts(object);
		return;
	case 1:
		brother_entry_b_start_animation(object);
		return;
	case 2:
		brother_entry_b_signal_helper(object);
		return;
	case 3:
		brother_entry_b_finish(object);
		return;
	}
}

/* Advances the object's step and sets angle 0x40 on it and its three following parts. */
void brother_entry_b_turn_parts(uint32_t player)
{
	OBJECT(player)->step++;
	OBJECT(player)->angle = 0x40u;
	OBJECT(player + 0x80u)->angle = 0x40u;
	OBJECT(player + 0x100u)->angle = 0x40u;
	OBJECT(player + 0x180u)->angle = 0x40u;
}

/* When the object's animation has finished, starts animation 8 and advances its step. */
void brother_entry_b_start_animation(uint32_t enemy)
{
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
	{
		OBJECT(enemy)->animation = 8u;
		OBJECT(enemy)->animation_flags = 0u;
		OBJECT(enemy)->step++;
	}
}

/* When the object's animation has finished, sets boss_helper_count to 1 and advances its step. */
void brother_entry_b_signal_helper(uint32_t enemy)
{
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
	{
		boss_helper_count = 1u;
		OBJECT(enemy)->step++;
	}
}

/* When boss_helper_count is clear, clears boss_active, sets the object's combat bits 0xC0, moves it to
   the next action (step 0) and starts animation 3. */
void brother_entry_b_finish(uint32_t enemy)
{
	if (boss_helper_count == 0u)
	{
		boss_active = 0u;
		OBJECT(enemy)->combat |= 0xC0u;
		OBJECT(enemy)->action++;
		OBJECT(enemy)->step = 0u;
		OBJECT(enemy)->animation = 3u;
		OBJECT(enemy)->animation_flags = 0u;
	}
}

/* Steps a Smith brother's scroll and spawn state, setting sprite scroll, checking sprite slots, spawning
   wave batches, or clearing the frame counter on action. */
void step_brother_scroll_state(uint32_t brother, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_scroll_tile, uint32_t *p_wave_data)
{
	switch (OBJECT(brother)->step)
	{
	case 0:
		set_brother_spawn_delay(brother, p_speed_x, p_scroll_tile);
		return;
	case 1:
		check_sprite_slots_and_advance(brother);
		return;
	case 2:
		spawn_brother_wave_on_flag(brother, p_screen_x, p_screen_y, p_speed_flag, p_speed_x, p_scroll_tile, p_wave_data);
		return;
	case 3:
		clear_frame_counter_on_action(brother);
		return;
	}
}
