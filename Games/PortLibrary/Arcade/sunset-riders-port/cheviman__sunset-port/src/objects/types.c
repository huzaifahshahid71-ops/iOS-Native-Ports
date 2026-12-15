/**
 *    Name:        objects/types.c
 *    Description: the objects' kinds and their handlers
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Dispatches the horse rider's state handler from the state table, passing through the sound number or
   returning the result of initialization or phase advance. */
uint32_t dispatch_horse_rider_state(uint32_t sound_number, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(horse_rider_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case empty_object_handler_ADDRESS:
		empty_object_handler();
		return sound_number;
	case init_horse_rider_object_ADDRESS:
		return init_horse_rider_object(object);
	case advance_horse_rider_phase_ADDRESS:
		return advance_horse_rider_phase(sound_number, object);
	case start_horse_rider_walk_ADDRESS:
		start_horse_rider_walk(object);
		return sound_number;
	case stop_horse_rider_walk_ADDRESS:
		stop_horse_rider_walk(object);
		return sound_number;
	case start_footstep_sequence_ADDRESS:
		start_footstep_sequence(object);
		return sound_number;
	case clear_horse_rider_motion_ADDRESS:
		clear_horse_rider_motion(object);
		return sound_number;
	}
	unreachable();
}

/* Empty handler that is called for this object but performs no action and leaves it unchanged. */
void empty_object_handler(void)
{
}

/* Sets up a horse rider object: points it at its animation table, picks colour_override, draw_order,
   scale, status, y_speed, x and y from tables indexed by target_angle and angle, sets bit 7 of flags on
   it and its second block, loads the timer with 16 and advances state. */
uint32_t init_horse_rider_object(uint32_t object)
{
	uint8_t angle_colour_bits = 0, colour_override = 0;
	uint16_t status = 0;
	uint32_t angle_table_index = 0, angle_table_offset = 0;

	OBJECT(object)->animations = kind_zero_animations_ADDRESS + 0x4u;
	OBJECT(object)->animation = 0u;
	OBJECT(object)->animation_flags = 0u;
	angle_table_index = OBJECT(object)->target_angle;
	colour_override = horse_rider_colour_by_target_angle[angle_table_index];
	OBJECT(object)->colour_override = colour_override;
	OBJECT(object + 0x80u)->colour_override = colour_override;
	angle_table_offset = OBJECT(object)->angle;
	angle_colour_bits = horse_rider_colour_bits_by_angle[angle_table_offset];
	OBJECT(object)->colour_override |= angle_colour_bits;
	OBJECT(object + 0x80u)->colour_override |= angle_colour_bits;
	OBJECT(object)->draw_order = horse_rider_draw_order_by_angle[angle_table_offset];
	OBJECT(object + 0x80u)->draw_order = horse_rider_draw_order_by_angle[angle_table_offset];
	status = horse_rider_status_by_angle[angle_table_offset];
	OBJECT(object)->status = status;
	OBJECT(object)->scale = horse_rider_scale_by_status[status];
	OBJECT(object + 0x80u)->scale = horse_rider_scale_by_status[status];
	angle_table_offset = (uint16_t)(angle_table_offset << 1);
	OBJECT(object)->y_speed = horse_rider_y_speed_by_angle[angle_table_offset / 2u];
	OBJECT(object)->timer = 0x10u;
	angle_table_offset = (uint16_t)(angle_table_offset << 1);
	OBJECT(object)->x = horse_rider_x_by_angle[angle_table_offset / 2u];
	OBJECT(object)->y = horse_rider_start_y_by_angle[angle_table_offset / 2u];
	OBJECT(object)->flags |= 0x80u;
	OBJECT(object + 0x80u)->flags |= 0x80u;
	OBJECT(object)->countdown_byte = 0u;
	OBJECT(object)->state++;
	probe_tile_kind_0_15 = angle_table_offset;
	return angle_table_offset;
}

/* Counts down the horse rider's timer and sets countdown_byte when it reaches 4; when it expires, stops
   y_speed, advances state and reloads the timer from a table indexed by target_angle (entry 3 while
   scene_subsubstep is 1). */
uint32_t advance_horse_rider_phase(uint32_t default_result, uint32_t object)
{
	uint8_t timer = 0;

	timer = OBJECT(object)->timer;
	OBJECT(object)->timer = timer - 1u;
	if (timer == 1u)
	{
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->state++;
		default_result = OBJECT(object)->target_angle;
		if (scene_subsubstep == 1u)
			default_result = 3u;
		OBJECT(object)->timer = horse_rider_phase_timers_by_angle[default_result];
		probe_tile_kind_0_15 = default_result;
		return default_result;
	}
	if (OBJECT(object)->timer == 4u)
		OBJECT(object)->countdown_byte = 1u;
	return default_result;
}

/* Counts down the horse rider's timer; when it expires, advances state, clears the animation_flags bit
   with value 4 on the object and its second block, sets y_speed to the negated table speed for its angle
   and reloads the timer with 16. */
void start_horse_rider_walk(uint32_t object)
{
	uint8_t timer = 0;

	timer = OBJECT(object)->timer;
	OBJECT(object)->timer = timer - 1u;
	if (timer == 1u)
	{
		OBJECT(object)->state++;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object)->y_speed = 0u - horse_rider_y_speed_by_angle[OBJECT(object)->angle];
		OBJECT(object)->timer = 0x10u;
	}
}

/* Counts down the horse rider's timer, clearing countdown_byte when it reaches 4; when it expires,
   clears bit 7 of flags on the object and its second block, stops y_speed, sets state to 0 and clears
   animations. */
void stop_horse_rider_walk(uint32_t object)
{
	uint8_t timer = 0;

	timer = OBJECT(object)->timer;
	OBJECT(object)->timer = timer - 1u;
	if (timer != 1u)
	{
		if (OBJECT(object)->timer == 4u)
			OBJECT(object)->countdown_byte = 0u;
		return;
	}
	OBJECT(object)->flags &= 0x7Fu;
	OBJECT(object + 0x80u)->flags &= 0x7Fu;
	OBJECT(object)->y_speed = 0;
	OBJECT(object)->state = 0u;
	OBJECT(object)->animations &= 0xFFFF0000u;
	OBJECT(object)->animations &= 0xFFFFu;
}

/* Starts a footstep of the horse rider: sets animation 1 with animation_flags 0x40, stops y_speed, steps
   state back, reloads the timer with 16, clears countdown_byte and queues sound 0x6F. */
void start_footstep_sequence(uint32_t object)
{
	uint8_t sound_byte = 0;

	OBJECT(object)->animation = 1u;
	OBJECT(object)->animation_flags = 0x40u;
	OBJECT(object)->y_speed = 0;
	OBJECT(object)->state--;
	OBJECT(object)->timer = 0x10u;
	OBJECT(object)->countdown_byte = 0u;
	sound_byte = 0x6Fu;
	queue_or_play_sound(sound_byte, 0u);
}

/* Counts down the horse rider's timer; when it expires, clears bit 7 of flags on the object and its
   second block, sets state to 0 and clears animations, leaving y_speed and countdown_byte alone. */
void clear_horse_rider_motion(uint32_t object)
{
	uint8_t timer = 0;

	timer = OBJECT(object)->timer;
	OBJECT(object)->timer = timer - 1u;
	if (timer == 1u)
	{
		OBJECT(object)->flags &= 0x7Fu;
		OBJECT(object + 0x80u)->flags &= 0x7Fu;
		OBJECT(object)->state = 0u;
		OBJECT(object)->animations &= 0xFFFF0000u;
		OBJECT(object)->animations &= 0xFFFFu;
	}
}

/* Advances the object's step, clears substep and starts animation 1 with animation_flags cleared. */
void advance_step_and_set_animation_1(uint32_t object)
{
	OBJECT(object)->step++;
	OBJECT(object)->sub_step = 0u;
	OBJECT(object)->animation = 1u;
	OBJECT(object)->animation_flags = 0u;
}

/* Dispatches on the object's child state at offset 0x75 to clear its state, check a window advance, or
   trigger a wave spawn. */
void process_object_child_state(uint32_t object, uint32_t *p_spawn_result, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_out)
{
	switch (OBJECT(object)->sub_step)
	{
	case 2:
		clear_player_state_on_flag(object);
		return;
	case 0:
		*p_speed_z = check_group_window_advance(*p_speed_z, object);
		return;
	case 1:
		trigger_wave_spawn(object, p_spawn_result, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data_out);
		return;
	}
}

/* Checks whether the group object's position falls inside a window region and, if so, sets its state and
   increments a counter. */
uint32_t check_group_window_advance(uint32_t x_position, uint32_t group_object)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0;

	check_group_in_window(group_object, &x_position, &ignored, &inside_window);
	if (inside_window == 0u)
		return x_position;
	OBJECT(group_object)->animation = 0x1Au;
	OBJECT(group_object)->animation_flags = 0u;
	OBJECT(group_object)->sub_step++;
	return x_position;
}

/* When the spawn flag is set, initialises the wave enemies and clears the spawn flag on the wave object
   and its sub-objects, then increments the wave counter. */
void trigger_wave_spawn(uint32_t wave_object, uint32_t *p_spawn_result, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_out)
{
	if ((OBJECT(wave_object)->animation_flags & 4u) == 0u)
		return;
	initialise_wave_enemies(wave_object, p_spawn_result, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data_out);
	OBJECT(wave_object)->link &= 0xFFFF00FFu;
	OBJECT(wave_object)->animation_flags &= ~4u;
	OBJECT(wave_object + 0x80u)->animation_flags &= ~4u;
	OBJECT(wave_object + 0x100u)->animation_flags &= ~4u;
	OBJECT(wave_object)->sub_step++;
}

/* Unless the rider transitions to state 32, updates the map direction and then checks for a ledge to
   flip or updates the position based on the rider's state. */
void rider_walk_direction_check(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored);
		switch (OBJECT(rider)->step)
		{
		case 0:
			check_ledge_and_flip(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
			break;
		case 1:
			rider_collision_update_position(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
			break;
		}
	}
}

/* Checks the ground ahead of the walking object and flips its mirrored direction when it ends (a ledge),
   then advances its step and updates its position from the velocity words of its linked block. */
void check_ledge_and_flip(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y, uint32_t *p_subpixel_pointer)
{
	uint32_t no_ledge_ahead = 0;
	uint32_t ignored = 0;

	check_ledge_ahead(x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_y, &ignored, &no_ledge_ahead);
	if (no_ledge_ahead == 0u)
		OBJECT(object)->mirrored ^= 1u;
	advance_step_and_set_animation_17(object);
	*p_subpixel_pointer = update_object_subpixel_position(object);
}

/* Checks for a collision at the rider's position, then updates the object's sub-pixel position. */
void rider_collision_update_position(uint8_t tile_number, uint32_t speed, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_subpixel_position)
{
	uint32_t ignored = 0;

	check_collision_apply_state(tile_number, speed, object, p_collision_tile, p_y_distance, p_target_slot, &ignored);
	*p_subpixel_position = update_object_subpixel_position(object);
}

/* Reads the object's sub-pixel position pointer, adds the 16-bit velocity deltas to the 32-bit position
   fields, and returns the pointer. */
uint32_t update_object_subpixel_position(uint32_t object)
{
	uint32_t linked_object = 0;
	uint32_t new_x_fixed = 0, new_y_fixed = 0;

	linked_object = OBJECT(object + 0x80u)->link;
	new_x_fixed = OBJECT(object)->x_fixed + ((uint32_t)(int16_t)(uint16_t)(OBJECT(linked_object)->link >> 16u) << 8);
	OBJECT(object)->x_fraction = new_x_fixed;
	OBJECT(object)->x = new_x_fixed >> 16;
	new_y_fixed = OBJECT(object)->y_fixed + ((uint32_t)(int16_t)(uint16_t)OBJECT(linked_object)->link << 8);
	OBJECT(object)->y_fraction = new_y_fixed;
	OBJECT(object)->y = new_y_fixed >> 16;
	return linked_object;
}

/* Unless the rider transitions to state 32, updates the map direction and then handles landing state
   nineteen or applies collision state based on the rider's state. */
void rider_walk_landing_direction(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		switch (OBJECT(rider)->step)
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			land_object_state_nineteen(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
			break;
		case 1:
			rider_collision_apply_state(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
			break;
		}
	}
}

/* Checks for a sprite collision and either sets the object's state to seven or stores the collision
   tile, applies the offset, and advances the timer to state nineteen. */
void land_object_state_nineteen(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t x_position_out = 0, y_position_2 = 0;

	x_position_out = x_position;
	fetch_x_offset_0_7 = x_position_out;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_tile_result, p_y_distance, &x_position_out, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_result;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		OBJECT(object)->action = 7u;
		OBJECT(object)->step = 0u;
	}
	else
	{
		OBJECT(object + 0x80u)->link = (OBJECT(object + 0x80u)->link & 0xFFFFFFu) | ((probe_tile_kind_0_15 & 0xFFu) << 24u);
		OBJECT(object)->sub_step = 0u;
		*p_tile_result = (*p_tile_result & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position(*p_tile_result, object, *p_target_slot);
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		advance_step_and_set_animation_17(object);
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Advances the object's step and starts animation 17 with animation_flags cleared. */
void advance_step_and_set_animation_17(uint32_t object)
{
	OBJECT(object)->step++;
	OBJECT(object)->animation = 0x11u;
	OBJECT(object)->animation_flags = 0u;
}

/* Dispatches rider actions based on a state index, handling object spawning, platform landing, timer
   updates, visibility, explosions, and sprite resets. */
void dispatch_wave_action_state(uint16_t state_index, uint32_t object, uint32_t *p_tile_number, uint32_t *p_result_value, uint32_t *p_collision_tile, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	switch (state_index)
	{
	case 0:
		*p_result_value = spawn_type_4_object(object);
		break;
	case 4:
		resolve_rider_action_landing(object, 0u, p_tile_number, p_result_value, p_collision_tile, p_y_position, p_target_slot);
		break;
	case 8:
		update_object_timer(object);
		break;
	case 12:
		set_object_visible(object);
		break;
	case 16:
		skip_rider_action_step();
		break;
	case 20:
		reset_sprite_position_if_flagged(object);
		break;
	case 24:
	case 28:
	case 32:
		enter_explosion_state(object, p_tile_number, p_y_position);
		break;
	case 36:
		reset_sprite_position_if_state(object);
		break;
	}
}

/* Sets the object's type byte to 4 and loads it from its part records table. */
uint32_t spawn_type_4_object(uint32_t object)
{
	uint32_t table = 0;

	OBJECT(object)->state = 4u;
	table = part_records_020b20_ADDRESS;
	return spawn_object_with_table(object, table);
}

/* Loads the object's parts from the given table, then sets its animations pointer, the draw_order of
   both blocks and its delay to 160, and returns the parts left. */
uint32_t spawn_object_with_table(uint32_t object, uint32_t table)
{
	uint32_t ignored = 0, parts_remaining = 0;

	load_object_data_from_table(object, &parts_remaining, &ignored, &table);
	OBJECT(object)->animations = type_11_first_animation_ADDRESS;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object + 0x80u)->draw_order = 0x40u;
	OBJECT(object)->delay = 0xA0u;
	return parts_remaining;
}

/* Moves a rider flung by a wave action: tests sprite and map collisions and, on landing, bounces it with
   sound 0x1A, x_speed quartered and y_speed halved. When the bounce is too weak it stops, advances
   state, takes its draw_order from the tile flags and switches to animation 3 if its delay is low; a
   tile of kind 4 sets state 5 instead. */
void resolve_rider_action_landing(uint32_t object, uint8_t sr_system, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t ground_found = 0, ignored_3 = 0;
	uint8_t draw_order = 0, sound_byte = 0;
	uint16_t impact_speed = 0, reduced_x_speed = 0, y_position_2 = 0;
	uint32_t ignored = 0, ignored_2 = 0, x_accel = 0, x_speed = 0, y_position = 0, y_position_3 = 0, y_speed = 0;
	uint16_t stack = 0, saved_probe_tile_kind_0 = 0;

	set_object_speeds(object, &x_speed, &y_speed, &x_accel, &tile_number);
	probe_y_0_15 = y_speed;
	second_probe_x_0_15 = x_accel;
	probe_tile_number_8_15 = tile_number;
	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if (OBJECT(object)->animation == 1u || (OBJECT(object)->y_speed < 0 && OBJECT(object)->y_speed <= -0x500))
	{
		y_position_2 = probe_y_0_15 & 0xFFFFu;
		set_rider_part_priorities_from_map(x_speed, y_position_2, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	}
	else
		reset_part_priorities(y_position, object);
	y_position = (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = y_position;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	y_position_3 = (uint16_t)tile_number;
	check_sprite_collision(tile_number, object, sr_system, p_collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found && (uint8_t)probe_tile_kind_0_15 == 3u)
		OBJECT(object)->x_speed = 0;
	if (OBJECT(object)->y_speed >= 0)
	{
		*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
		*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
		return;
	}
	y_position = (uint16_t)x_speed;
	fetch_x_offset_0_7 = y_position;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, sr_system, p_collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
		*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 != 0xBu)
	{
		if ((uint8_t)probe_tile_kind_0_15 >= 8u)
		{
			*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
			*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
			return;
		}
		if ((uint8_t)probe_tile_kind_0_15 == 3u)
		{
			saved_probe_tile_kind_0 = probe_tile_kind_0_15;
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			stack = *p_y_distance;
			y_position = (uint16_t)x_speed;
			fetch_x_offset_0_7 = y_position;
			y_position_3 = (uint16_t)(probe_y_0_15 - 8u);
			check_sprite_collision(tile_number, object, sr_system, p_collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
			if (ground_found && (uint8_t)*p_collision_tile == 3u)
			{
				*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
				probe_tile_kind_0_15 = *p_collision_tile;
				*p_y_distance = (int16_t)stack;
				ground_distance_0_7 = *p_y_distance;
				*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
				*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
				return;
			}
			*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
			probe_tile_kind_0_15 = *p_collision_tile;
			*p_y_distance = (int16_t)stack;
			ground_distance_0_7 = *p_y_distance;
		}
	}
	if ((uint8_t)probe_tile_kind_0_15 == 4u)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->state = 5u;
		OBJECT(object)->animation = 2u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object + 0x80u)->flags |= 0x80u;
		*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
		*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
		return;
	}
	if ((probe_tile_kind_0_15 & 0x400u) != 0u && OBJECT(object)->animation != 1u && OBJECT(object)->y_speed > -0x500)
	{
		*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
		*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
		return;
	}
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_y_distance;
	if (OBJECT(object)->animation != 1u)
	{
		OBJECT(object)->animation = 1u;
		OBJECT(object)->animation_flags = 0u;
		sound_byte = 0x1Au;
		queue_or_play_sound(sound_byte, 0u);
	}
	reduced_x_speed = (uint16_t)((int16_t)OBJECT(object)->x_speed >> 2);
	fetch_x_offset_0_7 = reduced_x_speed;
	OBJECT(object)->x_speed = reduced_x_speed;
	impact_speed = (uint16_t)(0u - OBJECT(object)->y_speed);
	if (impact_speed >= 0x80u)
	{
		OBJECT(object)->y_speed = (int16_t)impact_speed >> 1;
		OBJECT(object)->y_acceleration = -0x40;
		*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
		*p_y_position = (*p_y_position & 0xFFFF0000u) | reduced_x_speed;
		return;
	}
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	OBJECT(object + 0x80u)->flags |= 0x80u;
	OBJECT(object)->combat |= 0x10u;
	OBJECT(object)->state++;
	y_position = (uint16_t)x_speed;
	fetch_x_offset_0_7 = y_position;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_map_collision(tile_number, object, p_collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot);
	probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFF00u) | (*p_collision_tile & 0xFF00u);
	draw_order = 0x40u;
	if ((probe_tile_kind_0_15 & 0x800u) != 0u)
		draw_order = 0x10u;
	OBJECT(object)->draw_order = draw_order;
	OBJECT(object + 0x80u)->draw_order = draw_order;
	OBJECT(object + 0x80u)->colour = (OBJECT(object + 0x80u)->colour & 0x9Fu) | 0x20u;
	if (OBJECT(object)->delay > 0x50u)
	{
		*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
		*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
		return;
	}
	OBJECT(object)->animation = 3u;
	OBJECT(object)->animation_flags = 0u;
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Sets the object's horizontal and vertical speeds and accelerations to fixed defaults, flipping the
   horizontal acceleration when the facing byte is negative. */
void set_object_speeds(uint32_t object, uint32_t *p_x_speed, uint32_t *p_y_speed, uint32_t *p_x_accel, uint32_t *p_y_accel)
{
	uint16_t x_accel = 0, x_speed = 0, y_accel = 0, y_speed = 0;

	x_speed = 0u;
	y_speed = 0xFFFCu;
	x_accel = 8u;
	y_accel = 0xFFFCu;
	if ((int8_t)OBJECT(object)->angle < 0)
		x_accel = (uint16_t)(0u - x_accel);
	*p_x_speed = (*p_x_speed & 0xFFFF0000u) | x_speed;
	*p_y_speed = (*p_y_speed & 0xFFFF0000u) | y_speed;
	*p_x_accel = (*p_x_accel & 0xFFFF0000u) | x_accel;
	*p_y_accel = (*p_y_accel & 0xFFFF0000u) | y_accel;
}

/* Switches the object to animation 3 once its delay is at most 0x50, counts the delay down and, when it
   expires, sets state 8 and clears bit 4 of combat. */
void update_object_timer(uint32_t object)
{
	uint16_t delay = 0;

	if (OBJECT(object)->animation != 3u && OBJECT(object)->delay <= 0x50u)
	{
		OBJECT(object)->animation = 3u;
		OBJECT(object)->animation_flags = 0u;
	}
	delay = OBJECT(object)->delay;
	OBJECT(object)->delay = delay - 1u;
	if (delay == 1u)
	{
		OBJECT(object)->state = 8u;
		OBJECT(object)->combat &= 0xEFu;
	}
}

/* Sets bit 7 of flags on the object and clears it on its second block, restarts animation 0 and sets
   state to 1. */
void set_object_visible(uint32_t object)
{
	OBJECT(object)->flags |= 0x80u;
	OBJECT(object + 0x80u)->flags &= 0x7Fu;
	OBJECT(object)->animation = 0u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->state = 1u;
}

/* An empty function body that does nothing. */
void skip_rider_action_step(void)
{
}

/* Once the second block's animation_flags bit with value 4 is set, clears the object's sprite_control,
   flags, contact_mask, draw_order and status, taking it out of play. */
void reset_sprite_position_if_flagged(uint32_t object)
{
	if ((OBJECT(object + 0x80u)->animation_flags & 4u) == 0u)
		return;
	OBJECT(object)->sprite_control = 0u;
	OBJECT(object)->flags = 0u;
	OBJECT(object)->contact_mask = 0u;
	OBJECT(object)->rest_y = 0u;
	OBJECT(object)->draw_order = 0u;
	OBJECT(object)->frame_extra = 0u;
	OBJECT(object)->status = 0u;
}

/* Starts the object's explosion: sets its draw_order, contact_mask bits and the explosion animations
   pointer, starts animation 0, advances state, sets screen_flash_timer, plays sound 3 and starts a
   screen shake when shake_timer allows. */
void enter_explosion_state(uint32_t object, uint32_t *p_y_speed, uint32_t *p_count)
{
	uint8_t sound_byte = 0;
	uint32_t count = 0, fall_y_accel = 0, ignored = 0, x_accel = 0, y_speed = 0;

	set_object_speeds(object, &ignored, &y_speed, &x_accel, &fall_y_accel);
	probe_y_0_15 = y_speed;
	second_probe_x_0_15 = x_accel;
	probe_tile_number_8_15 = fall_y_accel;
	count = reset_part_priorities(count, object);
	OBJECT(object)->flags |= 0x80u;
	OBJECT(object + 0x80u)->flags |= 0x80u;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object + 0x80u)->draw_order = 0x40u;
	OBJECT(object)->contact_mask |= 0x30u;
	OBJECT(object)->animations = types_11_40_minus_97_first_animation_ADDRESS;
	OBJECT(object)->animation = 0u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->state++;
	screen_flash_timer = 0x20u;
	sound_byte = 3u;
	queue_or_play_sound(sound_byte, 0u);
	if ((int8_t)shake_timer >= 0)
	{
		shake_timer = 0x30u;
		shake_phase = 1u;
	}
	*p_y_speed = (*p_y_speed & 0xFFFF0000u) | (fall_y_accel & 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
}

/* Once the object's own animation_flags bit with value 4 is set, clears its sprite_control, flags,
   contact_mask, draw_order and status, taking it out of play. */
void reset_sprite_position_if_state(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->sprite_control = 0u;
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
		OBJECT(object)->draw_order = 0u;
		OBJECT(object)->frame_extra = 0u;
		OBJECT(object)->status = 0u;
	}
}

/* Unused: Dispatches rider actions based on a state index, handling platform landing, object spawning,
   countdowns, explosions, and proximity checks. */
void object_action_dispatch_spawn_hide_explode_proximity(uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint16_t state_index, uint32_t object, uint8_t sr_system)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	switch (state_index)
	{
	case 4:
		ground_distance_0_7 = y_distance;
		resolve_rider_action_landing(object, sr_system, &tile_number, &collision_tile, &y_distance, &ignored_2, &ignored_3);
		return;
	case 12:
		set_object_visible(object);
		return;
	case 16:
		skip_rider_action_step();
		return;
	case 20:
		reset_sprite_position_if_flagged(object);
		return;
	case 24:
	case 28:
	case 32:
		enter_explosion_state(object, &ignored, &ignored_2);
		return;
	case 0:
		spawn_type_2_object(object);
		return;
	case 8:
		countdown_and_hide_sprite(object);
		return;
	case 36:
		check_platform_proximity(tile_number, collision_tile, y_distance, object, sr_system);
		return;
	}
}

/* Sets the object's type byte to 2 and a flag to 1, loads it from its part records table, and sets its
   word at offset 0x34 to 160. */
void spawn_type_2_object(uint32_t object)
{
	uint32_t table = 0;

	OBJECT(object)->state = 2u;
	OBJECT(object)->animation = 1u;
	table = part_records_020dea_ADDRESS;
	spawn_object_with_table(object, table);
	OBJECT(object)->delay = 0xA0u;
}

/* While the word at offset 0x50 is below 0x160, clears bit 2 of the byte at offset 2 and counts down the
   word at offset 0x34; when that expires, sets the state byte to 8 and clears bit 4 of the byte at
   offset 0x60. */
void countdown_and_hide_sprite(uint32_t object)
{
	uint16_t frame_countdown = 0;

	if ((int16_t)OBJECT(object)->x < 0x160)
	{
		OBJECT(object)->flags &= ~2u;
		frame_countdown = OBJECT(object)->delay;
		OBJECT(object)->delay = frame_countdown - 1u;
		if (frame_countdown == 1u)
		{
			OBJECT(object)->state = 8u;
			OBJECT(object)->combat &= 0xEFu;
		}
	}
}

/* Once the animation-done bit (value 4) of the byte at offset 0x16 is set, tests the sprite collision
   for a tile of kind 0xB and, when the touched object is within 0x20 of the object's frame and in state
   1, advances that object's state. Either way it clears the object's speed, flag and acceleration words. */
void check_platform_proximity(uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t object, uint8_t sr_system)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint16_t frame_distance = 0;
	uint32_t ignored = 0, probe_x_offset = 0, target_slot = 0, x_speed = 0, y_position = 0, y_speed = 0;
	uint16_t object_frame = 0, target_frame = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	set_object_speeds(object, &x_speed, &y_speed, &ignored, &tile_number);
	probe_x_offset = (uint16_t)x_speed;
	fetch_x_offset_0_7 = probe_x_offset;
	y_position = (uint16_t)y_speed;
	check_sprite_collision(tile_number, object, sr_system, &collision_tile, &y_distance, &probe_x_offset, &y_position, &target_slot, &ground_found, &ignored_2);
	if (ground_found == 0u || (uint8_t)collision_tile != 0xBu)
	{
		OBJECT(object)->sprite_control = 0u;
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
		OBJECT(object)->draw_order = 0u;
		OBJECT(object)->frame_extra = 0u;
		OBJECT(object)->status = 0u;
		return;
	}
	object_frame = OBJECT(object)->x;
	target_frame = OBJECT(target_slot)->x + 0x80u;
	frame_distance = (uint16_t)(target_frame - object_frame);
	if (target_frame < object_frame)
		frame_distance = (uint16_t)(0u - frame_distance);
	if (frame_distance > 0x20u || OBJECT(target_slot)->state != 1u)
	{
		OBJECT(object)->sprite_control = 0u;
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
		OBJECT(object)->draw_order = 0u;
		OBJECT(object)->frame_extra = 0u;
		OBJECT(object)->status = 0u;
		return;
	}
	OBJECT(target_slot)->state++;
	OBJECT(object)->sprite_control = 0u;
	OBJECT(object)->flags = 0u;
	OBJECT(object)->contact_mask = 0u;
	OBJECT(object)->rest_y = 0u;
	OBJECT(object)->draw_order = 0u;
	OBJECT(object)->frame_extra = 0u;
	OBJECT(object)->status = 0u;
}

/* Dispatches on the type index: loads a type 14 object for index 0 or does nothing for index 4. */
uint32_t dispatch_load_type_14(uint32_t result, uint16_t type_index, uint32_t object)
{
	switch (type_index)
	{
	case 0:
		return load_type_14_object(object);
	case 4:
		skip_stage_load_handler();
		return result;
	}
	unreachable();
}

/* Sets the object's animations pointer, loads its parts from the shared parts table, sets draw_order to
   0x80 and advances state, returning the parts left. */
uint32_t load_type_14_object(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = type_12_first_animation_ADDRESS;
	data_pointer = types_12_67_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x80u;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* A placeholder routine with an empty body that does nothing. */
void skip_stage_load_handler(void)
{
}

/* Dispatches on the type index: loads a type 15 object for index 0 or does nothing for index 4. */
uint32_t dispatch_load_type_15(uint32_t result, uint16_t type_index, uint32_t object)
{
	switch (type_index)
	{
	case 4:
		skip_stage_load_handler();
		return result;
	case 0:
		return load_type_15_object(object);
	}
	unreachable();
}

/* Sets the object's animations pointer, loads its parts from the shared parts table, sets draw_order to
   2 and advances state, returning the parts left. */
uint32_t load_type_15_object(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = type_67_first_animation_ADDRESS;
	data_pointer = types_12_67_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 2u;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Loads the boss object's parts when the command is zero or clears it when the command is four, then
   checks the object against the group bounds. */
uint32_t load_boss_and_check_bounds(uint32_t result, uint16_t command, uint32_t object)
{
	uint32_t bounds = 0;

	switch (command)
	{
	case 0:
		result = load_boss_object_parts(object);
		break;
	case 4:
		clear_object_if_flagged(object);
		break;
	}
	bounds = spawn_group_bounds_box_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Sets the boss's parts-table pointer and loads its sprite and animation data from the parts table. */
uint32_t load_boss_object_parts(uint32_t boss)
{
	OBJECT(boss)->animations = types_19_minus_74_first_animation_ADDRESS;
	return load_object_parts(boss);
}

/* Loads the object's parts from the parts table, sets draw_order 0x80 on the object and its second
   block, sets screen_flash_timer, advances state and plays sound 3. */
uint32_t load_object_parts(uint32_t object)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0, parts_remaining = 0, table_pointer = 0;

	table_pointer = part_records_0217cc_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &table_pointer);
	OBJECT(object)->draw_order = 0x80u;
	OBJECT(object + 0x80u)->draw_order = 0x80u;
	screen_flash_timer = 0x20u;
	OBJECT(object)->state++;
	sound_byte = 3u;
	queue_or_play_sound(sound_byte, table_pointer);
	return parts_remaining;
}

/* Once the object's animation_flags bit with value 4 is set, clears its sprite_control, flags,
   contact_mask, draw_order and status, taking it out of play. */
void clear_object_if_flagged(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->sprite_control = 0u;
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
		OBJECT(object)->draw_order = 0u;
		OBJECT(object)->frame_extra = 0u;
		OBJECT(object)->status = 0u;
	}
}

/* Spawns a simple object when the command is zero or clears it when the command is four, then checks the
   object against the group bounds. */
uint32_t spawn_object_and_check_bounds(uint32_t result, uint16_t command, uint32_t object)
{
	uint32_t bounds = 0;

	switch (command)
	{
	case 0:
		result = spawn_simple_object(object);
		break;
	case 4:
		clear_object_if_flagged(object);
		break;
	}
	bounds = spawn_group_bounds_box_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Sets the object's parts table pointer and loads its parts with load_object_parts. */
uint32_t spawn_simple_object(uint32_t object)
{
	OBJECT(object)->animations = type_20_first_animation_ADDRESS;
	return load_object_parts(object);
}

/* Dispatches on the type index through a jump table: loads a type 16 object for one case or does nothing
   for the other, then checks the object's group bounds. */
uint32_t dispatch_load_type_16(uint32_t result, uint16_t type_index, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_16_states, 0x8u + (uint32_t)(int16_t)type_index);
	switch (jump_target)
	{
	case load_type_16_object_ADDRESS:
		result = load_type_16_object(object);
		break;
	case idle_stub_ADDRESS:
		idle_stub();
		break;
	}
	bounds = enemy_group_bounds_box_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Loads object data from the type 16 parts table and advances the object's part counter. */
uint32_t load_type_16_object(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = type_16_first_animation_ADDRESS;
	data_pointer = type_16_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return parts_remaining;
}

/* An empty function body that executes no instructions. */
void idle_stub(void)
{
}

/* Dispatches the object's state through a handler table for state set A, optionally changing its sprite
   set, and checks group bounds. */
uint32_t handle_state_a(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_16_colour_41_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case idle_stub_ADDRESS:
		idle_stub();
		break;
	case set_object_sprite_set_a_ADDRESS:
		return_value = set_object_sprite_set_a(object);
		break;
	}
	bounds = enemy_group_bounds_box_ADDRESS;
	check_group_bounds(object, bounds);
	return return_value;
}

/* Sets colour_override on the object's five blocks (0x29 on three of them, 0x31 and 0x2C on the others)
   and then loads its type 16 parts. */
uint32_t set_object_sprite_set_a(uint32_t object)
{
	OBJECT(object)->colour_override = 0x29u;
	OBJECT(object + 0x100u)->colour_override = 0x2Cu;
	OBJECT(object + 0x180u)->colour_override = 0x29u;
	OBJECT(object + 0x200u)->colour_override = 0x29u;
	OBJECT(object + 0x80u)->colour_override = 0x31u;
	return load_type_16_object(object);
}

/* Dispatches the object's state through a handler table for state set B, optionally changing its sprite
   set, and checks group bounds. */
uint32_t handle_state_b(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_16_colour_42_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case idle_stub_ADDRESS:
		idle_stub();
		break;
	case set_object_sprite_set_b_ADDRESS:
		return_value = set_object_sprite_set_b(object);
		break;
	}
	bounds = enemy_group_bounds_box_ADDRESS;
	check_group_bounds(object, bounds);
	return return_value;
}

/* Sets colour_override on the object's five blocks (0x2A on three of them, 0x31 and 0x2C on the others)
   and then loads its type 16 parts. */
uint32_t set_object_sprite_set_b(uint32_t object)
{
	OBJECT(object)->colour_override = 0x2Au;
	OBJECT(object + 0x100u)->colour_override = 0x2Cu;
	OBJECT(object + 0x180u)->colour_override = 0x2Au;
	OBJECT(object + 0x200u)->colour_override = 0x2Au;
	OBJECT(object + 0x80u)->colour_override = 0x31u;
	return load_type_16_object(object);
}

/* Advances the object's part counter for variant 0 or calls a stub for variant 4. */
void set_object_by_variant(uint16_t variant, uint32_t object)
{
	switch (variant)
	{
	case 0:
		increment_object_byte_31(object);
		return;
	case 4:
		void_stub();
		return;
	}
}

/* Increments the byte at offset 0x31 of the object by one. */
void increment_object_byte_31(uint32_t object)
{
	OBJECT(object)->state++;
}

/* A routine with no body that returns immediately. */
void void_stub(void)
{
}

/* Dispatches the Dark Horse boss to the handler for its current state: spawn, wave spawner update, or
   idle. */
uint32_t dark_horse_state_dispatch(uint32_t return_value, uint16_t state, uint32_t boss)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(dark_horse_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_dark_horse_boss_ADDRESS:
		return spawn_dark_horse_boss(boss);
	case update_boss_spawners_and_timer_ADDRESS:
		update_boss_spawners_and_timer(boss);
		return return_value;
	case enemy_idle_handler_ADDRESS:
		enemy_idle_handler();
		return return_value;
	case enemy_idle_handler_alt_ADDRESS:
		enemy_idle_handler_alt();
		return return_value;
	}
	unreachable();
}

/* Loads the Dark Horse boss parts from the table, sets its initial direction, increments its wave
   counter, and starts its boss appearance sequence. */
uint32_t spawn_dark_horse_boss(uint32_t object)
{
	uint32_t ignored = 0, parts_remaining = 0, table_pointer = 0;

	OBJECT(object)->animations = dark_horse_first_animation_ADDRESS;
	table_pointer = dark_horse_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &table_pointer);
	set_boss_health_by_player_count(object, table_pointer);
	OBJECT(object)->state++;
	start_boss_appearance(object);
	return parts_remaining;
}

/* Steps the timers of the boss's three wave spawner slots and ticks the boss entry timer with sound
   eighty-eight. */
void update_boss_spawners_and_timer(uint32_t boss)
{
	uint8_t sound_number = 0;
	uint32_t entity = 0;

	entity = boss + 0x180u;
	process_entity_hit(entity);
	entity = boss + 0x200u;
	process_entity_hit(entity);
	entity = boss + 0x280u;
	process_entity_hit(entity);
	sound_number = 0x88u;
	tick_boss_entry_timer(sound_number, boss);
}

/* Empty handler for an enemy state. */
void enemy_idle_handler(void)
{
}

/* Empty handler for another enemy state. */
void enemy_idle_handler_alt(void)
{
}

/* Runs the type 45 object's state handler: loads its parts (state 0), shrinks it every other frame
   (state 4) or limits its leftward x_speed (state 8). */
uint32_t type_45_physics_update(uint32_t count, uint16_t state, uint32_t object)
{
	switch (state)
	{
	case 0:
		return load_type_45_parts(object);
	case 4:
		handle_object_timer_decay(object);
		return count;
	case 8:
		clamp_object_x_speed(object);
		return count;
	}
	unreachable();
}

/* Sets the object's animations pointer, animation 7 and scale 0x30, loads its parts from the type 45
   table, sets draw_order 0x40, x_speed -0x100 and y_speed 0xE0 and advances state. */
uint32_t load_type_45_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = el_greco_first_animation_ADDRESS;
	OBJECT(object)->animation = 7u;
	OBJECT(object)->scale = 0x30u;
	data_pointer = type_45_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->state++;
	OBJECT(object)->x_speed = -0x100;
	OBJECT(object)->y_speed = 0xE0;
	return parts_remaining;
}

/* Every other frame sets animation_flags bit 1 and shrinks the object's scale; once it is down to 0x20,
   gives it x_acceleration -8 and y_speed 0x20, sets draw_order 8 and advances state. */
void handle_object_timer_decay(uint32_t object)
{
	if ((vblank_count & 1u) != 0u)
	{
		OBJECT(object)->animation_flags |= 1u;
		OBJECT(object)->scale--;
		if (OBJECT(object)->scale <= 0x20u)
		{
			OBJECT(object)->x_acceleration = -8;
			OBJECT(object)->y_speed = 0x20;
			OBJECT(object)->draw_order = 8u;
			OBJECT(object)->state++;
		}
	}
}

/* Limits the object's leftward x_speed to -0x200 and clears its x_acceleration when the limit is passed. */
void clamp_object_x_speed(uint32_t object)
{
	if (OBJECT(object)->x_speed < -0x200)
	{
		OBJECT(object)->x_speed = -0x200;
		OBJECT(object)->x_acceleration = 0;
	}
}

/* Runs the type 46 object's state handler: loads its parts (state 0), caps its fall and bounces it off
   the floor line (state 4), or caps its fall and removes it above the top (state 8). */
uint32_t type_46_physics_update(uint32_t count, uint16_t state, uint32_t object)
{
	switch (state)
	{
	case 0:
		return load_type_46_parts(object);
	case 4:
		bounce_object_off_floor_line(object);
		return count;
	case 8:
		clamp_physics_vertical_bounds(object);
		return count;
	}
	unreachable();
}

/* Sets the object's animations pointer and animation 8, loads its parts from the type 46 table, sets
   draw_order 0x80, y_acceleration -0x40 and advances state. */
uint32_t load_type_46_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = el_greco_first_animation_ADDRESS;
	OBJECT(object)->animation = 8u;
	data_pointer = type_46_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x80u;
	OBJECT(object)->state++;
	OBJECT(object)->y_acceleration = -0x40;
	return parts_remaining;
}

/* Caps the object's fall speed at -0x700; when its y drops below 0x10, sets bit 0x20 of flags, clears
   its walk flags, puts y at 0x10, launches it upward with y_speed 0x300 under gravity and advances
   state. */
void bounce_object_off_floor_line(uint32_t enemy)
{
	if (OBJECT(enemy)->y_speed < -0x700)
	{
		OBJECT(enemy)->y_speed = -0x700;
		OBJECT(enemy)->y_acceleration = 0;
	}
	if ((int16_t)OBJECT(enemy)->y < 0x10)
	{
		OBJECT(enemy)->flags |= 0x20u;
		clear_object_walk_flags(enemy);
		OBJECT(enemy)->y = 0x10u;
		OBJECT(enemy)->y_speed = 0x300;
		OBJECT(enemy)->y_acceleration = -0x40;
		OBJECT(enemy)->state++;
	}
}

/* Caps the object's fall speed at -0x700 and clears its flags and contact_mask once its y goes below 0,
   removing it. */
void clamp_physics_vertical_bounds(uint32_t object)
{
	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if ((int16_t)OBJECT(object)->y < 0)
	{
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
	}
}

/* Plays sound 0x50 when the enemy's kind is 0xCE, otherwise sound 0x23. */
void enemy_pain_sound(uint32_t enemy)
{
	uint8_t sound_byte = 0;

	if (OBJECT(enemy)->kind == 0xCEu)
	{
		sound_byte = 0x50u;
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	sound_byte = 0x23u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Dispatches a type-minus-62 object's state, loading its sprite parts for the first state or returning
   the value unchanged for the second. */
uint32_t dispatch_type_minus_62_state(uint32_t pass_through_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_62_states, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case load_type_minus_62_parts_ADDRESS:
		return load_type_minus_62_parts(object);
	case clear_object_data_b_ADDRESS:
		clear_object_data_b();
		return pass_through_value;
	}
	unreachable();
}

/* Sets draw_order 8, animation 0x1C and the animations pointer, loads the object's parts from the
   type-minus-62 table and advances state. */
uint32_t load_type_minus_62_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->draw_order = 8u;
	OBJECT(object)->animation = 0x1Cu;
	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	data_pointer = type_minus_62_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return parts_remaining;
}

/* This function is called by the game but has an empty body, so it performs no operations on the object. */
void clear_object_data_b(void)
{
}

/* Dispatches a type-minus-46 object's state, loading its sprite parts for state zero or returning the
   value unchanged for state four. */
uint32_t dispatch_type_minus_46_state(uint32_t pass_through_value, uint16_t state, uint32_t object)
{
	switch (state)
	{
	case 0:
		return load_type_minus_46_parts(object);
	case 4:
		clear_object_data_c();
		return pass_through_value;
	}
	unreachable();
}

/* Sets the object's state and animation, loads its sprite parts from the type-minus-46 table, sets
   several sub-object fields, and stores the object as the current active entity. */
uint32_t load_type_minus_46_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	OBJECT(object)->animation = 0x12u;
	data_pointer = type_minus_46_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 2u;
	OBJECT(object + 0x80u)->draw_order = 2u;
	OBJECT(object + 0x100u)->draw_order = 2u;
	OBJECT(object + 0x180u)->draw_order = 2u;
	OBJECT(object)->x -= 6u;
	shared_object = object;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* This function is called by the game but has an empty body, so it performs no operations on the object. */
void clear_object_data_c(void)
{
}

/* Dispatches a type-minus-67 object's state, loading its sprite parts, resetting its animation, or
   clearing its data depending on the state index. */
uint32_t dispatch_type_minus_67_state(uint32_t pass_through_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_67_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case load_type_minus_67_parts_ADDRESS:
		return load_type_minus_67_parts(object);
	case reset_object_parts_ADDRESS:
		reset_object_parts(object);
		return pass_through_value;
	case clear_object_data_d_ADDRESS:
		clear_object_data_d();
		return pass_through_value;
	}
	unreachable();
}

/* Sets the animations pointer and animation 0x1D, loads the object's parts from the type-minus-67 table,
   sets draw_order 8 and advances state. */
uint32_t load_type_minus_67_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	OBJECT(object)->animation = 0x1Du;
	data_pointer = type_minus_67_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 8u;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Steps the object's state back, clears the animation_flags bit with value 4 and bit 0x20 of combat,
   then calls the empty handler. */
void reset_object_parts(uint32_t object)
{
	OBJECT(object)->state--;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object)->combat &= 0xDFu;
	clear_object_data_d();
}

/* This function is called by the game but has an empty body, so it performs no operations on the object. */
void clear_object_data_d(void)
{
}

/* Dispatches a type-minus-73 object's state by looking up the handler table and calling the matching
   routine. */
uint32_t dispatch_type_minus_73_state(uint32_t return_value, uint16_t state_index, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_73_states, 0x4u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case load_type_minus_73_parts_ADDRESS:
		return load_type_minus_73_parts(object);
	case no_op_placeholder_ADDRESS:
		no_op_placeholder();
		return return_value;
	}
	unreachable();
}

/* Sets the animations pointer and animation 0x20, loads the object's parts from the type-minus-73 table
   and advances state. */
uint32_t load_type_minus_73_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	OBJECT(object)->animation = 0x20u;
	data_pointer = type_minus_73_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Empty function that does nothing. */
void no_op_placeholder(void)
{
}

/* Looks up the state handler by index, calls it (initializing type 2 parts or returning zero), then
   checks the object against group bounds. */
uint32_t dispatch_state_handler(uint32_t result, uint16_t state_index, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_2_states, 0x8u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case init_type_2_parts_ADDRESS:
		result = init_type_2_parts(object);
		break;
	case return_zero_ADDRESS:
		return_zero();
		break;
	case return_zero_alt_ADDRESS:
		return_zero_alt();
		break;
	}
	bounds = enemy_group_bounds_box_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Initializes an object from the type 2 parts table and increments its state counter. */
uint32_t init_type_2_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = type_2_first_animation_ADDRESS;
	data_pointer = type_2_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Returns zero without performing any action. */
void return_zero(void)
{
}

/* Returns zero without performing any action. */
void return_zero_alt(void)
{
}

/* Dispatches the type 35 object's state, optionally spawning variant 0xA5, then checks the object
   against the group bounds. */
uint32_t dispatch_type_35_state_a(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_2_colour_165_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case return_zero_ADDRESS:
		return_zero();
		break;
	case return_zero_alt_ADDRESS:
		return_zero_alt();
		break;
	case spawn_type_35_variant_a5_ADDRESS:
		return_value = spawn_type_35_variant_a5(object);
		break;
	}
	bounds = enemy_group_bounds_box_ADDRESS;
	check_group_bounds(object, bounds);
	return return_value;
}

/* Sets colour_override to 0xA5 on the object and its second block and initializes it from the type 2
   parts table. */
uint32_t spawn_type_35_variant_a5(uint32_t object)
{
	OBJECT(object)->colour_override = 0xA5u;
	OBJECT(object + 0x80u)->colour_override = 0xA5u;
	return init_type_2_parts(object);
}

/* Dispatches the type 35 object's state, optionally spawning variant 0xA6, then checks the object
   against the group bounds. */
uint32_t dispatch_type_35_state_b(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_2_colour_166_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case return_zero_ADDRESS:
		return_zero();
		break;
	case return_zero_alt_ADDRESS:
		return_zero_alt();
		break;
	case spawn_type_35_variant_a6_ADDRESS:
		return_value = spawn_type_35_variant_a6(object);
		break;
	}
	bounds = enemy_group_bounds_box_ADDRESS;
	check_group_bounds(object, bounds);
	return return_value;
}

/* Sets colour_override to 0xA6 on the object and its second block and initializes it from the type 2
   parts table. */
uint32_t spawn_type_35_variant_a6(uint32_t object)
{
	OBJECT(object)->colour_override = 0xA6u;
	OBJECT(object + 0x80u)->colour_override = 0xA6u;
	return init_type_2_parts(object);
}

/* Dispatches the type 35 object's state, optionally spawning variant 0xA7, then checks the object
   against the group bounds. */
uint32_t dispatch_type_35_state_c(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_2_colour_167_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case return_zero_ADDRESS:
		return_zero();
		break;
	case return_zero_alt_ADDRESS:
		return_zero_alt();
		break;
	case spawn_type_35_variant_a7_ADDRESS:
		return_value = spawn_type_35_variant_a7(object);
		break;
	}
	bounds = enemy_group_bounds_box_ADDRESS;
	check_group_bounds(object, bounds);
	return return_value;
}

/* Sets colour_override to 0xA7 on the object and its second block and initializes it from the type 2
   parts table. */
uint32_t spawn_type_35_variant_a7(uint32_t object)
{
	OBJECT(object)->colour_override = 0xA7u;
	OBJECT(object + 0x80u)->colour_override = 0xA7u;
	return init_type_2_parts(object);
}

/* Dispatches a type 9 object's sub-state to spawn a type 9 object, reset its random timer, or return
   zero. */
uint32_t dispatch_type_9_handler(uint32_t return_value, uint16_t sub_state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_9_states, 0x8u + (uint32_t)(int16_t)sub_state);
	switch (jump_target)
	{
	case spawn_type_9_object_ADDRESS:
		return spawn_type_9_object(object);
	case reset_object_random_timer_ADDRESS:
		reset_object_random_timer(sub_state, object);
		return return_value;
	case return_zero_check_ADDRESS:
		return_zero_check();
		return return_value;
	}
	unreachable();
}

/* Initializes a type 9 object from its parts table, increments its spawn counter, and plays sound 0x11. */
uint32_t spawn_type_9_object(uint32_t object)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0, parts_remaining = 0, table_pointer = 0;

	OBJECT(object)->animations = type_9_first_animation_ADDRESS;
	table_pointer = type_9_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &table_pointer);
	OBJECT(object)->state++;
	sound_byte = 0x11u;
	queue_or_play_sound(sound_byte, table_pointer);
	return parts_remaining;
}

/* When the object's script_end is set, clears it and sets frame_time to a random value from 1 to 4. */
void reset_object_random_timer(uint32_t seed, uint32_t object)
{
	if (OBJECT(object)->script_end != 0u)
	{
		OBJECT(object)->script_end = 0u;
		seed = generate_random_seed(seed);
		OBJECT(object)->frame_time = (seed & 3u) + 1u;
	}
}

/* Returns zero without performing any action. */
void return_zero_check(void)
{
}

/* Dispatches the boss's current action by indexing a handler table, resetting the random timer,
   returning zero, or spawning a type 9 object. */
uint32_t dispatch_boss_action(uint32_t return_value, uint16_t action_index, uint32_t boss)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_14_states, 0x8u + (uint32_t)(int16_t)action_index);
	switch (jump_target)
	{
	case reset_object_random_timer_ADDRESS:
		reset_object_random_timer(action_index, boss);
		return return_value;
	case return_zero_check_ADDRESS:
		return_zero_check();
		return return_value;
	case set_type_and_spawn_9_ADDRESS:
		return set_type_and_spawn_9(boss);
	}
	unreachable();
}

/* Sets the object's colour_override to 0x3B and spawns a type 9 object from it. */
uint32_t set_type_and_spawn_9(uint32_t object)
{
	OBJECT(object)->colour_override = 0x3Bu;
	return spawn_type_9_object(object);
}

/* Dispatches a type 31 object's sub-state to spawn a type 31 object, trigger an explosion, update its
   delay timer, or decrement its timer. */
uint32_t dispatch_type_31_handler(uint32_t return_value, uint16_t sub_state, uint32_t object)
{
	switch (sub_state)
	{
	case 0:
		return spawn_type_31_object(object);
	case 4:
		trigger_type_38_explosion(object);
		return return_value;
	case 8:
		update_object_delay_timer(sub_state, object);
		return return_value;
	case 12:
		type_31_tick_timer(object);
		return return_value;
	}
	unreachable();
}

/* Sets the animations pointer, loads the type 31 parts from the table, sets draw_order 2 and advances
   state. */
uint32_t spawn_type_31_object(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = type_31_first_animation_ADDRESS;
	data_pointer = type_31_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 2u;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Once camera_stopped is set, advances state, loads the timer with 0x48, starts animation 1 and plays
   sound 0x13. */
void trigger_type_38_explosion(uint32_t object)
{
	uint8_t sound_byte = 0;

	if (camera_stopped == 0u)
		return;
	OBJECT(object)->state++;
	OBJECT(object)->timer = 0x48u;
	OBJECT(object)->animation = 1u;
	OBJECT(object)->animation_flags = 0u;
	sound_byte = 0x13u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Decrements the object's delay counter; when it expires, increments the part counter, generates a new
   random delay, and resets state flags. */
void update_object_delay_timer(uint32_t seed, uint32_t object)
{
	uint8_t timer = 0;

	timer = OBJECT(object)->timer;
	OBJECT(object)->timer = timer - 1u;
	if (timer == 1u)
	{
		OBJECT(object)->state++;
		seed = generate_random_seed(seed);
		OBJECT(object)->timer = (seed & 0x3Fu) + 0x40u;
		OBJECT(object)->animation = 0u;
		OBJECT(object)->animation_flags = 0u;
	}
}

/* Counts down the object's timer and sets state to 1 when it expires. */
void type_31_tick_timer(uint32_t object)
{
	uint8_t timer = 0;

	timer = OBJECT(object)->timer;
	OBJECT(object)->timer = timer - 1u;
	if (timer == 1u)
		OBJECT(object)->state = 1u;
}

/* Initializes a spawned object by its type, spawning a type 35 object or setting up a scenery object. */
uint32_t init_spawned_object(uint32_t return_value, uint16_t spawn_type, uint32_t object)
{
	switch (spawn_type)
	{
	case 0:
		return spawn_type_35_object(object);
	case 4:
		skip_scenery_init();
		return return_value;
	}
	unreachable();
}

/* Sets the animations pointer, loads the type 35 parts from the table, sets draw_order 2 on the object
   and its second block and advances state. */
uint32_t spawn_type_35_object(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = type_35_first_animation_ADDRESS;
	data_pointer = type_35_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 2u;
	OBJECT(object + 0x80u)->draw_order = 2u;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* An empty handler: the scenery case of init_spawned_object does nothing. */
void skip_scenery_init(void)
{
}

/* Dispatches a type 4 object's state: sets it up as a part record on state 0, or updates its scenery
   sound on state 4. */
void dispatch_type_4_handler(uint16_t state, uint32_t object, uint32_t *p_result, uint32_t *p_sound_timer)
{
	switch (state)
	{
	case 0:
		*p_result = spawn_type_four_part_object(object);
		break;
	case 4:
		*p_sound_timer = pulse_scenery_zoom(*p_sound_timer, object);
		break;
	}
}

/* Sets the animations pointer and sprite_zoom_x and sprite_zoom_y to 0x40, loads the part records from
   the table, sets draw_order 4 and advances state. */
uint32_t spawn_type_four_part_object(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = type_1_first_animation_ADDRESS;
	OBJECT(object)->sprite_zoom_y = 0x40u;
	OBJECT(object)->sprite_zoom_x = 0x40u;
	data_pointer = types_1_66_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 4u;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Removes the scenery object while the camera is not stopped; otherwise, every other frame, steps
   counter through a 32-entry table to set sprite_zoom_x, so the object pulses, with sprite_zoom_y fixed
   at 0x40. */
uint32_t pulse_scenery_zoom(uint32_t return_value, uint32_t scenery)
{
	uint16_t sprite_zoom_x = 0;
	uint8_t delay_byte = 0;

	if (camera_stopped == 0u)
	{
		OBJECT(scenery)->flags = 0u;
		OBJECT(scenery)->contact_mask = 0u;
		return return_value;
	}
	delay_byte = OBJECT(scenery)->delay_byte;
	OBJECT(scenery)->delay_byte = delay_byte - 1u;
	if (delay_byte <= 1u)
	{
		fetch_x_offset_16_31 = 0u;
		return_value = OBJECT(scenery)->counter;
		fetch_x_offset_0_7 = return_value;
		sprite_zoom_x = scale_table[scenery_zoom_wobble_indexes[return_value]];
		OBJECT(scenery)->sprite_zoom_y = 0x40u;
		OBJECT(scenery)->sprite_zoom_x = sprite_zoom_x;
		OBJECT(scenery)->counter++;
		OBJECT(scenery)->counter &= 0x1Fu;
		OBJECT(scenery)->delay_byte = 2u;
	}
	return return_value;
}

/* Dispatches a type 17 object's state: sets it up on state 0, or on state 4 runs its zoom pulse and
   lifetime check. */
void dispatch_type_17_handler(uint16_t state, uint32_t object, uint32_t *p_result, uint32_t *p_timer)
{
	switch (state)
	{
	case 0:
		*p_result = setup_type_17_object(object);
		break;
	case 4:
		*p_timer = update_scenery_position_timer(*p_timer, object);
		break;
	}
}

/* Sets the animations pointer and sprite_zoom_x and sprite_zoom_y to 0x40, loads the part records from
   the table, sets draw_order 4, advances state and loads the timer with 0x80. */
uint32_t setup_type_17_object(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = type_66_first_animation_ADDRESS;
	OBJECT(object)->sprite_zoom_y = 0x40u;
	OBJECT(object)->sprite_zoom_x = 0x40u;
	data_pointer = types_1_66_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 4u;
	OBJECT(object)->state++;
	OBJECT(object)->timer = 0x80u;
	return parts_remaining;
}

/* Removes the scenery object when its x drops below 0x80 or its timer runs out; otherwise, every other
   frame, steps counter through a 32-entry table to set sprite_zoom_x, so the object pulses. */
uint32_t update_scenery_position_timer(uint32_t return_value, uint32_t scenery)
{
	uint16_t sprite_zoom_x = 0;
	uint8_t timer = 0, delay_byte = 0;

	if ((int16_t)OBJECT(scenery)->x < PAST_LEFT(-0x10))
	{
		OBJECT(scenery)->flags = 0u;
		OBJECT(scenery)->contact_mask = 0u;
		return return_value;
	}
	timer = OBJECT(scenery)->timer;
	OBJECT(scenery)->timer = timer - 1u;
	if (timer == 1u)
	{
		OBJECT(scenery)->flags = 0u;
		OBJECT(scenery)->contact_mask = 0u;
		return return_value;
	}
	delay_byte = OBJECT(scenery)->delay_byte;
	OBJECT(scenery)->delay_byte = delay_byte - 1u;
	if (delay_byte <= 1u)
	{
		fetch_x_offset_16_31 = 0u;
		return_value = OBJECT(scenery)->counter;
		fetch_x_offset_0_7 = return_value;
		sprite_zoom_x = scale_table[scenery_zoom_wobble_indexes[return_value]];
		OBJECT(scenery)->sprite_zoom_y = 0x40u;
		OBJECT(scenery)->sprite_zoom_x = sprite_zoom_x;
		OBJECT(scenery)->counter++;
		OBJECT(scenery)->counter &= 0x1Fu;
		OBJECT(scenery)->delay_byte = 2u;
	}
	return return_value;
}

/* Dispatches a type 18 object's state, then checks whether the object has moved outside the group
   bounds. */
uint32_t dispatch_type_18_handler(uint32_t result, uint16_t state, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_17_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case setup_type_18_object_ADDRESS:
		result = setup_type_18_object(object);
		break;
	case skip_type_18_handler_ADDRESS:
		skip_type_18_handler();
		break;
	case skip_type_eighteen_handler_ADDRESS:
		skip_type_eighteen_handler();
		break;
	}
	bounds = moving_scenery_bounds_box_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Sets the animations pointer, loads the object's parts from the type 17 parts table and advances state. */
uint32_t setup_type_18_object(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = type_17_first_animation_ADDRESS;
	data_pointer = type_17_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Does nothing; an empty handler that leaves the object untouched. */
void skip_type_18_handler(void)
{
}

/* Does nothing; an empty handler that leaves the object untouched. */
void skip_type_eighteen_handler(void)
{
}

/* Dispatches a type 21 variant A command: sets up the object's parts on command zero or updates its
   position on command four. */
void dispatch_type_21_variant_a(uint16_t command, uint32_t object, uint32_t *p_count, uint32_t *p_child_result)
{
	switch (command)
	{
	case 0:
		setup_type_21_object_a(object, p_count, p_child_result);
		break;
	case 4:
		*p_child_result = update_type_21_object_position(object);
		break;
	}
}

/* Sets the object's part table to type 21 and then calls setup_type_21_object with four child positions. */
void setup_type_21_object_a(uint32_t object, uint32_t *p_count, uint32_t *p_child_result)
{
	OBJECT(object)->animations = type_27_first_animation_ADDRESS;
	setup_type_21_object(object, p_count, p_child_result);
}

/* Sets up a type 21 object with four child positions, loads its parts, and updates child object
   positions. */
void setup_type_21_object(uint32_t object, uint32_t *p_count, uint32_t *p_child_result)
{
	uint32_t data_pointer = 0, ignored = 0;

	data_pointer = part_records_041b40_ADDRESS;
	load_object_data_from_table(object, p_count, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 1u;
	OBJECT(object + 0x80u)->draw_order = 1u;
	OBJECT(object + 0x100u)->draw_order = 1u;
	OBJECT(object + 0x180u)->draw_order = 1u;
	OBJECT(object)->sprite_offset_x = -0xC0;
	OBJECT(object + 0x80u)->sprite_offset_x = -0x40;
	OBJECT(object + 0x100u)->sprite_offset_x = 0x40;
	OBJECT(object + 0x180u)->sprite_offset_x = 0xC0;
	OBJECT(object)->state++;
	*p_child_result = update_child_object_positions(object);
}

/* Scrolls a type 21 object with background layer A: adds layer_a_moved_y to its y, subtracts
   layer_a_moved_x scaled down by 64 from its x, wraps x to 0x1FF and then repositions its child blocks. */
uint32_t update_type_21_object_position(uint32_t object)
{
	uint32_t scroll_offset_x = 0;
	uint32_t new_x_fixed = 0;

	OBJECT(object)->y += layer_a_moved_y;
	scroll_offset_x = (uint16_t)layer_a_moved_x;
	new_x_fixed = OBJECT(object)->x_fixed + (0u - ((int32_t)((scroll_offset_x << 16) | (scroll_offset_x >> 16)) >> 6));
	OBJECT(object)->x_fraction = new_x_fixed;
	OBJECT(object)->x = new_x_fixed >> 16;
	OBJECT(object)->x &= 0x1FFu;
	return update_child_object_positions(object);
}

/* Places each of the object's blocks (as many as its parts count, 0x80 bytes apart) at the first block's
   x and y plus the block's own sprite offsets, with x wrapped to 0x1FF. */
uint32_t update_child_object_positions(uint32_t object)
{
	uint32_t count = 0, object_2 = 0;
	uint16_t parts_remaining = 0;

	object_2 = object;
	fetch_x_offset_16_31 = 0u;
	count = OBJECT(object_2)->parts;
	count = (uint16_t)(count - 1u);
	do
	{
		OBJECT(object_2)->sprite_x = (OBJECT(object)->x + OBJECT(object_2)->sprite_offset_x) & 0x1FFu;
		OBJECT(object_2)->sprite_y = OBJECT(object)->y + OBJECT(object_2)->sprite_offset_y;
		parts_remaining = count - 1u;
		count = parts_remaining;
		object_2 += 0x80u;
	} while (parts_remaining != 0xFFFFu);
	fetch_x_offset_0_7 = count;
	return count;
}

/* Dispatches a type 21 variant B command: sets up the object's parts on command zero or updates its
   scroll offset on command four. */
void dispatch_type_21_variant_b(uint16_t command, uint32_t object, uint32_t *p_count, uint32_t *p_child_result)
{
	switch (command)
	{
	case 0:
		setup_type_21_object_b(object, p_count, p_child_result);
		break;
	case 4:
		*p_child_result = update_object_scroll_offset(object);
		break;
	}
}

/* Sets the object's part table to a different type 21 variant and then calls setup_type_21_object with
   four child positions. */
void setup_type_21_object_b(uint32_t object, uint32_t *p_count, uint32_t *p_child_result)
{
	OBJECT(object)->animations = type_28_first_animation_ADDRESS;
	setup_type_21_object(object, p_count, p_child_result);
}

/* Scrolls a type 21 object with background layer B: adds layer_b_moved_y to its y, subtracts
   layer_b_moved_x scaled down by 128 from its x, wraps x to 0x1FF and then repositions its child blocks. */
uint32_t update_object_scroll_offset(uint32_t object)
{
	uint32_t scroll_offset_x = 0;
	uint32_t new_x_fixed = 0;

	OBJECT(object)->y += layer_b_moved_y;
	scroll_offset_x = layer_b_moved_x;
	new_x_fixed = OBJECT(object)->x_fixed + (0u - ((int32_t)((scroll_offset_x << 16) | (scroll_offset_x >> 16)) >> 7));
	OBJECT(object)->x_fraction = new_x_fixed;
	OBJECT(object)->x = new_x_fixed >> 16;
	OBJECT(object)->x &= 0x1FFu;
	return update_child_object_positions(object);
}

/* Loads type 22 parts for the object when the part index is zero, then checks the object against the box
   bounds. */
uint32_t update_type_22_object(uint32_t result, uint16_t part_index, uint32_t object)
{
	uint32_t bounds = 0;

	switch (part_index)
	{
	case 0:
		result = load_type_22_object_parts(object);
		break;
	case 4:
		no_op_handler();
		break;
	}
	bounds = type_22_23_bounds_box_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Sets the animations pointer, loads the type 22 parts from the table, sets draw_order 0x80 on three
   blocks, gives the object x_speed -0x600 and advances state. */
uint32_t load_type_22_object_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = types_22_23_first_animation_ADDRESS;
	data_pointer = type_22_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x80u;
	OBJECT(object + 0x80u)->draw_order = 0x80u;
	OBJECT(object + 0x100u)->draw_order = 0x80u;
	OBJECT(object)->state++;
	OBJECT(object)->x_speed = -0x600;
	return parts_remaining;
}

/* An empty function body, likely a placeholder or a handler that performs no action. */
void no_op_handler(void)
{
}

/* Loads type 23 parts for the object when the part index is zero, then checks the object against the box
   bounds. */
uint32_t update_type_23_object(uint32_t result, uint16_t part_index, uint32_t object)
{
	uint32_t bounds = 0;

	switch (part_index)
	{
	case 0:
		result = load_type_23_object_parts(object);
		break;
	case 4:
		no_op_handler();
		break;
	}
	bounds = type_22_23_bounds_box_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Sets the animations pointer, loads the type 23 parts from the table, sets draw_order 0x80 on two
   blocks, gives the object x_speed -0x600 and advances state. */
uint32_t load_type_23_object_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = types_22_23_first_animation_ADDRESS;
	data_pointer = type_23_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x80u;
	OBJECT(object + 0x80u)->draw_order = 0x80u;
	OBJECT(object)->state++;
	OBJECT(object)->x_speed = -0x600;
	return parts_remaining;
}

/* Loads type 24 parts for the object when the part index is zero, then checks the object against a
   second box bounds table. */
uint32_t update_type_24_object(uint32_t result, uint16_t part_index, uint32_t object)
{
	uint32_t bounds = 0;

	switch (part_index)
	{
	case 0:
		result = load_type_24_object_parts(object);
		break;
	case 4:
		blank_handler();
		break;
	}
	bounds = type_24_bounds_box_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Loads the type 24 parts, sets sprite_mirror 1 and draw_order 2 on three blocks; when y is at most 0x90
   raises draw_order to 0x20 (0x40 and clears bit 0x20 of flags in stage 4), then advances state. */
uint32_t load_type_24_object_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = type_24_first_animation_ADDRESS;
	OBJECT(object)->sprite_mirror = 1u;
	data_pointer = type_24_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 2u;
	OBJECT(object + 0x80u)->draw_order = 2u;
	OBJECT(object + 0x100u)->draw_order = 2u;
	if (OBJECT(object)->y <= 0x90u)
	{
		OBJECT(object)->draw_order = 0x20u;
		OBJECT(object + 0x80u)->draw_order = 0x20u;
		OBJECT(object + 0x100u)->draw_order = 0x20u;
		if (stage_number == 4u)
		{
			OBJECT(object)->draw_order = 0x40u;
			OBJECT(object + 0x80u)->draw_order = 0x40u;
			OBJECT(object + 0x100u)->draw_order = 0x40u;
			OBJECT(object)->flags &= 0xDFu;
		}
	}
	OBJECT(object)->state++;
	return parts_remaining;
}

/* An empty function body, likely a placeholder or a handler that performs no action. */
void blank_handler(void)
{
}

/* Processes one phase of an enemy wave object, spawning parts and a child wave or advancing the wave
   spawner with its timer. */
void process_enemy_wave_step(uint16_t step_code, uint32_t object, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	switch (step_code)
	{
	case 0:
		spawn_parts_and_child_wave(object, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		return;
	case 4:
		advance_wave_spawner_with_timer(object, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		return;
	}
}

/* Loads type-25 parts from a table into the object, sets the object's state, optionally clears a flag
   bit, advances the step counter, and initialises a child wave batch. */
void spawn_parts_and_child_wave(uint32_t object, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t data_pointer = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, table_address = 0;

	OBJECT(object)->animations = type_25_first_animation_ADDRESS;
	data_pointer = type_25_parts_ADDRESS;
	load_object_data_from_table(object, p_speed_x, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 2u;
	if (stage_number == 4u)
		OBJECT(object)->flags &= 0xDFu;
	OBJECT(object)->state++;
	table_address = child_script_041dbc_ADDRESS;
	initialise_wave_batch(object, table_address, &ignored_2, p_y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_3, &ignored_4, p_wave_data);
}

/* Counts down the object's timer and plays a sound when it runs out, then advances the wave spawner for
   the object. */
void advance_wave_spawner_with_timer(uint32_t object, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_pointer)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0;
	uint8_t countdown_byte = 0;

	if ((uint8_t)OBJECT(object)->countdown < 2u)
	{
		countdown_byte = OBJECT(object)->countdown_byte;
		OBJECT(object)->countdown_byte = countdown_byte - 1u;
		if (countdown_byte <= 1u)
		{
			OBJECT(object)->countdown = (OBJECT(object)->countdown & 0xFF00u) | ((uint8_t)OBJECT(object)->countdown + 1u & 0xFFu);
			OBJECT(object)->countdown_byte = 0x38u;
			sound_byte = 0xCu;
			queue_or_play_sound(sound_byte, 0u);
		}
	}
	advance_wave_spawner_direct(object, &ignored, p_spawn_data, p_speed_x, p_speed_y, p_speed_z, p_wave_data_pointer);
}

/* Loads type 26 parts for the object when the part index is zero, otherwise falls through to a stub
   handler. */
uint32_t update_type_26_object(uint32_t result, uint16_t part_index, uint32_t object)
{
	switch (part_index)
	{
	case 0:
		return load_type_26_object_parts(object);
	case 4:
		stub_handler();
		return result;
	}
	unreachable();
}

/* Sets the animations pointer, loads the type 26 parts from the table, sets draw_order 2 and x_speed
   -0x200, in stage 4 also clears bit 0x20 of flags, and advances state. */
uint32_t load_type_26_object_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = type_26_first_animation_ADDRESS;
	data_pointer = type_26_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 2u;
	OBJECT(object)->x_speed = -0x200;
	if (stage_number == 4u)
	{
		OBJECT(object)->x_speed = -0x200;
		OBJECT(object)->flags &= 0xDFu;
	}
	OBJECT(object)->state++;
	return parts_remaining;
}

/* An empty function body, likely a placeholder or a handler that performs no action. */
void stub_handler(void)
{
}

/* Dispatches on the state to load type 30 parts, update camera animation flags, handle rider dismount or
   mount, compute camera scroll, or idle. */
void dispatch_type_30_state(uint32_t flags, uint16_t state, uint32_t *p_value, uint32_t *p_extra, uint32_t *p_extra_two, uint32_t *p_extra_three, uint32_t *p_extra_four, uint32_t *p_y_position, uint32_t *p_object, uint32_t *p_extra_six)
{
	switch (state)
	{
	case 0:
		*p_extra_three = load_type_30_object_parts(*p_object);
		return;
	case 4:
		update_camera_clear_anim_flag(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
		return;
	case 8:
		update_camera_rider_dismount(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
		return;
	case 12:
		update_camera_rider_mount(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
		return;
	case 16:
		scroll_object_or_compute_camera(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
		return;
	case 20:
		idle_handler();
		return;
	}
}

/* Loads type 30 parts from the ROM table into the object, sets sprite priorities to 8 across all eight
   sprite slots, and advances the part counter. */
uint32_t load_type_30_object_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = type_30_first_animation_ADDRESS;
	OBJECT(object)->sprite_mirror = 1u;
	data_pointer = type_30_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 8u;
	OBJECT(object + 0x80u)->draw_order = 8u;
	OBJECT(object + 0x100u)->draw_order = 8u;
	OBJECT(object + 0x180u)->draw_order = 8u;
	OBJECT(object + 0x200u)->draw_order = 8u;
	OBJECT(object + 0x280u)->draw_order = 8u;
	OBJECT(object + 0x300u)->draw_order = 8u;
	OBJECT(object + 0x380u)->draw_order = 8u;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Once boss_active is 0, advances state and clears the animation_flags bit with value 4 on the object's
   eight blocks; then computes the camera scroll position. */
void update_camera_clear_anim_flag(uint32_t flags, uint32_t *p_value, uint32_t *p_extra, uint32_t *p_extra_two, uint32_t *p_extra_three, uint32_t *p_extra_four, uint32_t *p_y_position, uint32_t *p_object, uint32_t *p_extra_six)
{
	if (boss_active == 0u)
	{
		OBJECT(*p_object)->state++;
		OBJECT(*p_object)->animation_flags &= ~4u;
		OBJECT(*p_object + 0x80u)->animation_flags &= ~4u;
		OBJECT(*p_object + 0x100u)->animation_flags &= ~4u;
		OBJECT(*p_object + 0x180u)->animation_flags &= ~4u;
		OBJECT(*p_object + 0x200u)->animation_flags &= ~4u;
		OBJECT(*p_object + 0x280u)->animation_flags &= ~4u;
		OBJECT(*p_object + 0x300u)->animation_flags &= ~4u;
		OBJECT(*p_object + 0x380u)->animation_flags &= ~4u;
	}
	compute_camera_scroll_position(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
}

/* When scene_step is non-zero and the object's part_animation is 0x48 with frame_time 1, advances state
   and starts animation 2; then computes the camera scroll position. */
void update_camera_rider_dismount(uint32_t flags, uint32_t *p_value, uint32_t *p_extra, uint32_t *p_extra_two, uint32_t *p_extra_three, uint32_t *p_extra_four, uint32_t *p_y_position, uint32_t *p_object, uint32_t *p_extra_six)
{
	if (scene_step != 0u && OBJECT(*p_object)->part_animation == 0x48u && OBJECT(*p_object)->frame_time == 1u)
	{
		OBJECT(*p_object)->state++;
		OBJECT(*p_object)->animation = 2u;
		OBJECT(*p_object)->animation_flags = 0u;
	}
	compute_camera_scroll_position(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
}

/* Once the object's animation_flags bit with value 4 is set, advances state and sets y_speed to 0x80;
   then computes the camera scroll position. */
void update_camera_rider_mount(uint32_t flags, uint32_t *p_value, uint32_t *p_extra, uint32_t *p_extra_two, uint32_t *p_extra_three, uint32_t *p_extra_four, uint32_t *p_y_position, uint32_t *p_object, uint32_t *p_extra_six)
{
	if ((OBJECT(*p_object)->animation_flags & 4u) != 0u)
	{
		OBJECT(*p_object)->state++;
		OBJECT(*p_object)->y_speed = 0x80;
	}
	compute_camera_scroll_position(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
}

/* When the object's y has reached 0x180, advances state and stops y_speed; then computes the camera
   scroll position. */
void scroll_object_or_compute_camera(uint32_t flags, uint32_t *p_scroll_x, uint32_t *p_scroll_extra, uint32_t *p_scroll_extra_two, uint32_t *p_scroll_extra_three, uint32_t *p_scroll_extra_four, uint32_t *p_y_position, uint32_t *p_object, uint32_t *p_extra)
{
	if (OBJECT(*p_object)->y >= 0x180u)
	{
		OBJECT(*p_object)->state++;
		OBJECT(*p_object)->y_speed = 0;
	}
	compute_camera_scroll_position(flags, p_scroll_x, p_scroll_extra, p_scroll_extra_two, p_scroll_extra_three, p_scroll_extra_four, p_y_position, p_object, p_extra);
}

/* An empty function body, likely a placeholder or a handler that performs no action. */
void idle_handler(void)
{
}

/* Applies the object's frame, then stores in link the object's x and y plus its box offsets, adjusted by
   layer_a_moved_x and layer_a_moved_y and by box_x and box_y, in 8.8 fixed point, and clears animations. */
void compute_camera_scroll_position(uint32_t flags, uint32_t *p_value, uint32_t *p_extra, uint32_t *p_extra_two, uint32_t *p_extra_three, uint32_t *p_extra_four, uint32_t *p_y_position, uint32_t *p_object, uint32_t *p_extra_six)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	OBJECT(*p_object)->animations = type_30_first_animation_ADDRESS;
	apply_object_frame(&flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, &ignored, &ignored_2, p_extra_six, &ignored_3);
	*p_y_position = (*p_y_position & ~0xFFFFu) | OBJECT(*p_object)->x;
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)(*p_y_position + OBJECT(*p_object)->box_offset_x);
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)(*p_y_position + layer_a_moved_x);
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)(*p_y_position - OBJECT(*p_object)->box_x);
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)(*p_y_position << 8);
	OBJECT(*p_object)->link = (OBJECT(*p_object)->link & 0xFFFFu) | ((*p_y_position & 0xFFFFu) << 16u);
	OBJECT(*p_object)->link = (OBJECT(*p_object)->link & 0xFFFF0000u) | ((uint32_t)(OBJECT(*p_object)->y + OBJECT(*p_object)->box_offset_y - layer_a_moved_y - OBJECT(*p_object)->box_y) << 8 & 0xFFFFu);
	OBJECT(*p_object)->animations &= 0xFFFF0000u;
	OBJECT(*p_object)->animations &= 0xFFFFu;
	fetch_x_offset_0_7 = *p_y_position;
}

/* Processes one phase of a type-39 object, initialising parts, updating or wrapping the scroll, and
   spawning a child wave with scroll. */
void process_type_39_step(uint16_t step_code, uint32_t object, uint32_t *p_y_position, uint32_t *p_result, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	switch (step_code)
	{
	case 0:
		*p_result = init_type_39_parts(object);
		break;
	case 4:
		update_type_39_scroll(object);
		break;
	case 8:
		spawn_child_wave_and_scroll(object, p_y_position, p_result, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 12:
		limit_type_39_x_speed(object);
		break;
	}
}

/* Loads type 39 part definitions from a ROM table into the object, sets layer priorities, and updates
   scroll position. */
uint32_t init_type_39_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = type_39_first_animation_ADDRESS;
	data_pointer = type_39_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 4u;
	OBJECT(object + 0x80u)->draw_order = 4u;
	OBJECT(object + 0x100u)->draw_order = 4u;
	OBJECT(object + 0x180u)->draw_order = 4u;
	OBJECT(object + 0x200u)->draw_order = 4u;
	OBJECT(object + 0x280u)->draw_order = 0x40u;
	OBJECT(object + 0x300u)->draw_order = 0x40u;
	OBJECT(object + 0x380u)->draw_order = 0x40u;
	OBJECT(object + 0x400u)->draw_order = 0x40u;
	OBJECT(object + 0x480u)->draw_order = 0x40u;
	OBJECT(object + 0x100u)->sprite_mirror = 1u;
	OBJECT(object + 0x300u)->sprite_mirror = 1u;
	OBJECT(object)->state++;
	update_scroll_from_offsets(object);
	return parts_remaining;
}

/* Updates the scroll position for the type 39 object. */
void update_type_39_scroll(uint32_t object)
{
	update_scroll_from_offsets(object);
}

/* Advances state, gives the object x_acceleration -2, spawns a child wave batch from its script and,
   when that reports a spawn, places the script_arguments object at x 0x100, y 0xA0; then updates the
   scroll. */
void spawn_child_wave_and_scroll(uint32_t object, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	OBJECT(object)->state++;
	OBJECT(object)->x_acceleration = -2;
	table_address = child_script_0420f4_ADDRESS;
	initialise_wave_batch(object, table_address, &ignored, p_y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data);
	if ((probe_x_0_7 & 0xFFu) != 0u)
	{
		OBJECT(script_arguments)->x = 0x100u;
		OBJECT(script_arguments)->y = 0xA0u;
	}
	update_scroll_from_offsets(object);
}

/* Limits the type 39 object's leftward x_speed to -0x200, clearing its x_acceleration when the limit is
   passed, then updates the scroll. */
void limit_type_39_x_speed(uint32_t object)
{
	if (OBJECT(object)->x_speed >= -0x200)
	{
		update_scroll_from_offsets(object);
		return;
	}
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = -0x200;
	update_scroll_from_offsets(object);
}

/* Removes the object once its x is at or below -0x30 and stores the sums of its x and y acceleration and
   speed into the two halves of link. */
void update_scroll_from_offsets(uint32_t object)
{
	if ((int16_t)OBJECT(object)->x <= PAST_LEFT(0xA0))
	{
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
	}
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFu) | ((OBJECT(object)->x_acceleration + OBJECT(object)->x_speed & 0xFFFFu) << 16u);
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFF0000u) | (OBJECT(object)->y_acceleration + OBJECT(object)->y_speed & 0xFFFFu);
}

/* Dispatches one script step for a type 40 object, running part init, scroll reset, frame tick, spawn,
   or collision based on the step value. */
void dispatch_type_40_script_step(uint32_t tile_number, uint16_t script_step, uint32_t object, uint32_t *p_result, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	switch (script_step)
	{
	case 0:
		*p_result = init_type_40_parts(object);
		return;
	case 4:
		reset_scroll_flag(object);
		return;
	case 8:
		tick_enemy_frame_timer(object);
		return;
	case 12:
		start_type_40_explosion(object);
		return;
	case 16:
		check_object_sprite_collision(tile_number, object, p_result, p_collision_tile, p_y_distance, p_target_slot);
		return;
	}
}

/* Loads type 40 part definitions from a ROM table into the object and sets its layer priorities and
   speed. */
uint32_t init_type_40_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	data_pointer = type_40_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x20u;
	OBJECT(object + 0x80u)->draw_order = 0x20u;
	OBJECT(object)->animations = type_40_first_animation_ADDRESS;
	OBJECT(object)->delay = 4u;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Clears a scroll flag and increments a counter on the object while its scroll value is below a
   threshold. */
void reset_scroll_flag(uint32_t object)
{
	if ((int16_t)OBJECT(object)->x < 0x160)
	{
		OBJECT(object)->flags &= ~2u;
		OBJECT(object)->state++;
	}
}

/* Decrements the enemy's frame timer and advances its frame counter when the timer reaches one. */
void tick_enemy_frame_timer(uint32_t enemy)
{
	uint16_t delay = 0;

	delay = OBJECT(enemy)->delay;
	OBJECT(enemy)->delay = delay - 1u;
	if (delay == 1u)
		OBJECT(enemy)->state++;
}

/* Starts an explosion on the object: sets its contact_mask bits, the explosion animations pointer,
   animation 0 and draw_order 0x40 on both blocks, advances state, sets screen_flash_timer, plays sound 3
   and starts a screen shake when shake_timer allows. */
void start_type_40_explosion(uint32_t object)
{
	uint8_t sound_byte = 0;

	OBJECT(object)->contact_mask |= 0x30u;
	OBJECT(object)->animations = types_11_40_minus_97_first_animation_ADDRESS;
	OBJECT(object)->animation = 0u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object + 0x80u)->draw_order = 0x40u;
	OBJECT(object)->state++;
	screen_flash_timer = 0x20u;
	sound_byte = 3u;
	queue_or_play_sound(sound_byte, 0u);
	if ((int8_t)shake_timer >= 0)
	{
		shake_timer = 0x30u;
		shake_phase = 1u;
	}
}

/* Once the object's animation_flags bit with value 4 is set, tests the sprite collision for a tile of
   kind 0xC, advances the touched object's state if it is 1, and removes the object by clearing its
   sprite_control, flags, contact_mask, draw_order and status. */
void check_object_sprite_collision(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint16_t x_position = (uint16_t)*p_x_position;
	uint32_t ground_found = 0, ignored = 0;
	uint32_t collision_offset_x = 0, y_position = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	collision_offset_x = 0u;
	fetch_x_offset_0_7 = 0u;
	y_position = 0xFFF6u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_offset_x, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found && (uint8_t)probe_tile_kind_0_15 == 0xCu && mem_read8(*p_target_slot + 0x31u) == 1u)
		mem_write8(*p_target_slot + 0x31u, mem_read8(*p_target_slot + 0x31u) + 1u);
	OBJECT(object)->sprite_control = 0u;
	OBJECT(object)->flags = 0u;
	OBJECT(object)->contact_mask = 0u;
	OBJECT(object)->rest_y = 0u;
	OBJECT(object)->draw_order = 0u;
	OBJECT(object)->frame_extra = 0u;
	OBJECT(object)->status = 0u;
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (collision_offset_x & 0xFFFFu);
}

/* Dispatches on the object's state to either load its type 41 parts or run the empty enemy handler stub. */
uint32_t init_or_update_type_41(uint32_t return_value, uint16_t state, uint32_t object)
{
	switch (state)
	{
	case 0:
		return init_type_41_parts(object);
	case 4:
		skip_enemy_update_step();
		return return_value;
	}
	unreachable();
}

/* Loads type 41 part definitions from a ROM table into the object, sets layer priorities and initial
   scroll offset. */
uint32_t init_type_41_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = type_41_first_animation_ADDRESS;
	data_pointer = type_41_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x80u;
	OBJECT(object + 0x80u)->draw_order = 0x80u;
	OBJECT(object + 0x100u)->draw_order = 2u;
	OBJECT(object)->sprite_mirror = 2u;
	OBJECT(object)->x_speed = -0x200;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Empty stub function called during the enemy update loop, performs no operation. */
void skip_enemy_update_step(void)
{
}

/* Dispatches a type 41 command: spawns the object on command zero or returns the speed unchanged on
   command four. */
uint32_t dispatch_type_41_command(uint32_t speed, uint16_t command, uint32_t object)
{
	switch (command)
	{
	case 4:
		skip_enemy_update_step();
		return speed;
	case 0:
		return spawn_type_41_object(object);
	}
	unreachable();
}

/* Sets the object's animation to 1 and loads its type 41 parts. */
uint32_t spawn_type_41_object(uint32_t object)
{
	OBJECT(object)->animation = 1u;
	return init_type_41_parts(object);
}

/* Dispatches on the object's state to load its type 50 parts, advance its frame, tick its sub-frame
   timer, or reverse its frame. */
uint32_t init_or_update_type_50(uint32_t return_value, uint16_t state, uint32_t object)
{
	switch (state)
	{
	case 0:
		return init_type_50_parts(object);
	case 4:
		grow_type_50_scale(object);
		return return_value;
	case 8:
		tick_enemy_subframe_timer(object);
		return return_value;
	case 12:
		shrink_type_50_scale_and_remove(object);
		return return_value;
	}
	unreachable();
}

/* Loads type 50 part definitions from a ROM table into the object and sets its layer priority and speed. */
uint32_t init_type_50_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = type_50_first_animation_ADDRESS;
	data_pointer = type_50_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->scale = 8u;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Grows the object's scale by one and sets animation_flags bit 1; when scale reaches 0x20 advances state
   and loads the timer with 0x28. */
void grow_type_50_scale(uint32_t enemy)
{
	OBJECT(enemy)->scale++;
	OBJECT(enemy)->animation_flags |= 1u;
	if (OBJECT(enemy)->scale == 0x20u)
	{
		OBJECT(enemy)->state++;
		OBJECT(enemy)->timer = 0x28u;
	}
}

/* Decrements the enemy's sub-frame counter and advances its frame counter when the counter reaches one. */
void tick_enemy_subframe_timer(uint32_t enemy)
{
	uint8_t timer = 0;

	timer = OBJECT(enemy)->timer;
	OBJECT(enemy)->timer = timer - 1u;
	if (timer == 1u)
		OBJECT(enemy)->state++;
}

/* Shrinks the object's scale by one and sets animation_flags bit 1; once scale is below 8 removes the
   object by clearing its flags and contact_mask. */
void shrink_type_50_scale_and_remove(uint32_t enemy)
{
	OBJECT(enemy)->scale--;
	OBJECT(enemy)->animation_flags |= 1u;
	if (OBJECT(enemy)->scale < 8u)
	{
		OBJECT(enemy)->flags = 0u;
		OBJECT(enemy)->contact_mask = 0u;
	}
}

/* Dispatches on the object's state to spawn its type 51 parts or call the enemy handler stub, then
   checks the group in bounds. */
uint32_t handle_type_51_state(uint32_t result, uint16_t state, uint32_t object)
{
	switch (state)
	{
	case 0:
		result = spawn_type_51_object(object);
		break;
	case 4:
		enemy_handler_stub_two();
		break;
	}
	check_group_in_bounds(object);
	return result;
}

/* Checks whether the group's position lies inside the rectangular bounds from the fixed table. */
void check_group_in_bounds(uint32_t group)
{
	uint32_t bounds = 0;

	bounds = simple_part_group_bounds_box_ADDRESS;
	check_group_bounds(group, bounds);
}

/* Sets the object's draw_order to 0x80 and spawns its type 51 parts. */
uint32_t spawn_type_51_object(uint32_t object)
{
	OBJECT(object)->draw_order = 0x80u;
	return spawn_type_51_parts(object);
}

/* Spawns a type 51 enemy, loading its parts from the type table and advancing the object's part counter. */
uint32_t spawn_type_51_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = type_51_first_animation_ADDRESS;
	data_pointer = type_51_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->state++;
	enemy_handler_stub_two();
	return parts_remaining;
}

/* Empty stub function called during the enemy update loop, performs no operation. */
void enemy_handler_stub_two(void)
{
}

/* Dispatches on the object's state to spawn its type 51 parts via the alternate spawner or call the
   enemy handler stub, then checks the group in bounds. */
uint32_t handle_type_51_alt_state(uint32_t result, uint16_t state, uint32_t object)
{
	switch (state)
	{
	case 0:
		result = spawn_type_51_alt(object);
		break;
	case 4:
		enemy_handler_stub_two();
		break;
	}
	check_group_in_bounds(object);
	return result;
}

/* Sets the object's animation to 1 and its draw_order to 4, then spawns its type 51 parts. */
uint32_t spawn_type_51_alt(uint32_t object)
{
	OBJECT(object)->animation = 1u;
	OBJECT(object)->draw_order = 4u;
	return spawn_type_51_parts(object);
}

/* Runs a group's script step, spawning reversed type 51 parts on step zero or playing an idle sound on
   step four, then checks the group is still in bounds. */
uint32_t run_group_spawn_or_idle(uint32_t result, uint16_t script_step, uint32_t group)
{
	switch (script_step)
	{
	case 0:
		result = spawn_type_51_reversed(group);
		break;
	case 4:
		play_idle_sound();
		break;
	}
	check_group_in_bounds(group);
	return result;
}

/* Sets animation 2 and draw_order 2 on the object and its second block, spawns its type 51 parts and
   then sets contact_mask to 0x80 on both blocks. */
uint32_t spawn_type_51_reversed(uint32_t object)
{
	uint32_t part_count = 0;

	OBJECT(object)->animation = 2u;
	OBJECT(object)->draw_order = 2u;
	OBJECT(object + 0x80u)->draw_order = 2u;
	part_count = spawn_type_51_parts(object);
	OBJECT(object)->contact_mask = 0x80u;
	OBJECT(object + 0x80u)->contact_mask = 0x80u;
	return part_count;
}

/* Plays sound 0x55 once every 64 frames, when the low six bits of vblank_count are zero. */
void play_idle_sound(void)
{
	uint8_t sound_byte = 0;

	if ((vblank_count & 0x3Fu) != 0u)
		return;
	sound_byte = 0x55u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Dispatches the object's state: init with the combat bits preserved, fire a projectile, check the tile
   ahead to pick its landing or stop animation, or remove the object. */
void dispatch_state_handler_a(uint16_t state, uint32_t object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_60_states, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case init_object_with_preserved_flags_ADDRESS:
		*p_tile_offset = init_object_with_preserved_flags(object);
		return;
	case fire_projectile_ADDRESS:
		fire_projectile(object, p_tile_line, p_scroll_offset);
		return;
	case check_scroll_tile_state_ADDRESS:
		check_scroll_tile_state(object, p_map_base, p_tile_index, p_tile_offset, p_tile_line, p_scroll_offset, p_tile_data_table);
		return;
	case remove_object_by_clearing_flags_ADDRESS:
		remove_object_by_clearing_flags(object);
		return;
	}
}

/* Initializes an object by loading part data from a table and preserving a specific byte's flags from
   the original object. */
uint32_t init_object_with_preserved_flags(uint32_t object)
{
	uint8_t combat_detail = 0;
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->state++;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->animations = type_60_first_animation_ADDRESS;
	combat_detail = OBJECT(object)->combat_detail;
	data_pointer = type_60_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->combat_detail |= combat_detail;
	return parts_remaining;
}

/* Fires a projectile from the object by computing a direction vector at speed 0x400, writing the
   resulting position and motion, and playing sound 10. */
void fire_projectile(uint32_t object, uint32_t *p_speed_and_flags, uint32_t *p_direction_vector)
{
	uint16_t speed_and_flags = (uint16_t)*p_speed_and_flags;
	uint8_t angle = 0, sound_byte = 0;
	uint16_t projectile_speed = 0;
	uint32_t ignored = 0, y_component = 0;

	if (OBJECT(object)->animation == 0u)
		return;
	OBJECT(object)->state++;
	angle = OBJECT(object)->angle;
	projectile_speed = 0x400u;
	OBJECT(object)->speed = 0x400u;
	compute_direction_vector(angle, projectile_speed, p_direction_vector, &y_component, &ignored);
	fetch_x_offset_0_7 = *p_direction_vector;
	fetch_x_offset_16_31 = *p_direction_vector;
	*p_direction_vector = (*p_direction_vector & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
	OBJECT(object)->x_speed = *p_direction_vector;
	OBJECT(object)->y_speed = y_component;
	sound_byte = 0xAu;
	ground_distance_0_7 = slow_speed_value_ADDRESS;
	queue_or_play_sound(sound_byte, ignored);
	*p_speed_and_flags = (*p_speed_and_flags & 0xFFFF0000u) | projectile_speed;
}

/* When the object is in state one, fetches the scroll tile line and transitions the object to state two,
   three, or five depending on the tile type found. */
void check_scroll_tile_state(uint32_t object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table)
{
	uint32_t carry = 0;
	uint8_t scroll_flags = 0;
	uint16_t tile_position = 0;

	if (OBJECT(object)->animation != 1u)
		return;
	if ((uint8_t)OBJECT(object)->countdown == 0xFFu)
	{
		OBJECT(object)->combat &= 0x7Fu;
		OBJECT(object)->animation = 5u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return;
	}
	scroll_flags = 0u;
	*p_scroll_offset = 0u;
	fetch_x_offset_16_31 = 0u;
	tile_position = 0u;
	fetch_scroll_line_simple(scroll_flags, tile_position, object, p_map_base, p_tile_index, p_tile_offset, p_tile_line, p_scroll_offset, p_tile_data_table, &carry);
	if (carry == 0u)
	{
		return;
	}
	if ((uint8_t)*p_tile_index != 4u)
	{
		if ((uint8_t)*p_tile_index == 3u)
		{
			OBJECT(object)->combat &= 0x7Fu;
			OBJECT(object)->animation = 5u;
			OBJECT(object)->animation_flags = 0u;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			return;
		}
		OBJECT(object)->combat &= 0x7Fu;
		OBJECT(object)->animation = 2u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return;
	}
	OBJECT(object)->combat &= 0x7Fu;
	OBJECT(object)->animation = 3u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Takes the object out of play by clearing its flags and contact_mask. */
void remove_object_by_clearing_flags(uint32_t object)
{
	OBJECT(object)->flags = 0u;
	OBJECT(object)->contact_mask = 0u;
}

/* Dispatches a four-segment object's state: on state 0 loads its parts, on state 4 removes it once
   boss_death_cleanup is set. */
uint32_t update_four_segment_object(uint32_t speed, uint16_t state, uint32_t object)
{
	switch (state)
	{
	case 0:
		return init_four_segment_object(object);
	case 4:
		remove_object_on_boss_death_cleanup(object);
		return speed;
	}
	unreachable();
}

/* Sets the animations pointer and draw_order 4, loads the object's parts from the table and advances
   state. */
uint32_t init_four_segment_object(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->state++;
	OBJECT(object)->draw_order = 4u;
	OBJECT(object)->animations = type_63_first_animation_ADDRESS;
	data_pointer = part_records_042a94_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	return parts_remaining;
}

/* When boss_death_cleanup is set, takes the object out of play by clearing its flags and contact_mask. */
void remove_object_on_boss_death_cleanup(uint32_t object)
{
	if (boss_death_cleanup != 0u)
	{
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
	}
}

/* Initializes a seven-segment object or sets its group formation with spacing and heading, then checks
   the group bounds. */
void update_seven_segment_group(uint16_t state, uint32_t group, uint32_t *p_speed, uint32_t *p_direction, uint32_t *p_formation)
{
	uint32_t bounds = 0;

	switch (state)
	{
	case 0:
		*p_speed = init_seven_segment_object(group);
		break;
	case 4:
		set_group_formation(group, p_direction, p_formation);
		break;
	}
	bounds = seven_segment_group_bounds_box_ADDRESS;
	check_group_bounds(group, bounds);
}

/* Sets draw_order 0x10 on the group's six blocks, sets the animations pointer, loads the group's parts
   from the table and advances state. */
uint32_t init_seven_segment_object(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->state++;
	OBJECT(object)->draw_order = 0x10u;
	OBJECT(object + 0x80u)->draw_order = 0x10u;
	OBJECT(object + 0x100u)->draw_order = 0x10u;
	OBJECT(object + 0x180u)->draw_order = 0x10u;
	OBJECT(object + 0x200u)->draw_order = 0x10u;
	OBJECT(object + 0x280u)->draw_order = 0x10u;
	OBJECT(object)->animations = type_61_first_animation_ADDRESS;
	data_pointer = part_records_042b06_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	return parts_remaining;
}

/* Keeps a 0x38 by 8 hit box on the group's last two blocks; once its timer runs out, advances angle and,
   every fourth step, places those two blocks at opposite points of a circle of radius 0x38 around the
   group and clears the group's bullet-active flags. */
void set_group_formation(uint32_t group_object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t angle = 0;
	uint16_t formation_x_offset = 0;
	uint32_t formation_y_offset = 0, ignored = 0;
	uint8_t timer = 0;

	OBJECT(group_object + 0x200u)->box_width = 0x38u;
	OBJECT(group_object + 0x200u)->box_height = 8u;
	OBJECT(group_object + 0x280u)->box_width = 0x38u;
	OBJECT(group_object + 0x280u)->box_height = 8u;
	OBJECT(group_object + 0x200u)->link = (OBJECT(group_object + 0x200u)->link & 0xFFFFu) | ((OBJECT(group_object + 0x200u)->sprite_offset_x & 0xFFFFu) << 16u);
	OBJECT(group_object + 0x200u)->link = (OBJECT(group_object + 0x200u)->link & 0xFFFF0000u) | (OBJECT(group_object + 0x200u)->sprite_offset_y & 0xFFFFu);
	OBJECT(group_object + 0x280u)->link = (OBJECT(group_object + 0x280u)->link & 0xFFFFu) | ((OBJECT(group_object + 0x280u)->sprite_offset_x & 0xFFFFu) << 16u);
	OBJECT(group_object + 0x280u)->link = (OBJECT(group_object + 0x280u)->link & 0xFFFF0000u) | (OBJECT(group_object + 0x280u)->sprite_offset_y & 0xFFFFu);
	timer = OBJECT(group_object)->timer;
	OBJECT(group_object)->timer = timer - 1u;
	if (timer > 1u)
		return;
	OBJECT(group_object)->angle++;
	if ((OBJECT(group_object)->angle & 3u) == 0u)
	{
		angle = OBJECT(group_object)->angle;
		speed = 0x3800u;
		compute_direction_vector(angle, speed, p_direction, &formation_y_offset, &ignored);
		*p_direction = (int32_t)*p_direction >> 8;
		fetch_x_offset_16_31 = *p_direction;
		formation_y_offset = (int32_t)formation_y_offset >> 8;
		formation_x_offset = *p_direction;
		speed = formation_y_offset;
		formation_y_offset = (uint16_t)(formation_y_offset - 0x10u);
		OBJECT(group_object + 0x200u)->box_offset_x = *p_direction;
		OBJECT(group_object + 0x200u)->box_offset_y = formation_y_offset;
		formation_y_offset = (uint16_t)(formation_y_offset + 8u);
		OBJECT(group_object + 0x200u)->sprite_offset_x = *p_direction;
		OBJECT(group_object + 0x200u)->sprite_offset_y = formation_y_offset;
		*p_direction = (*p_direction & ~0xFFFFu) | (uint16_t)(*p_direction - (uint16_t)(OBJECT(group_object + 0x200u)->link >> 16u));
		*p_direction = (*p_direction & ~0xFFFFu) | (uint16_t)(*p_direction << 8);
		fetch_x_offset_0_7 = *p_direction;
		OBJECT(group_object + 0x200u)->link = (OBJECT(group_object + 0x200u)->link & 0xFFFFu) | ((*p_direction & 0xFFFFu) << 16u);
		OBJECT(group_object + 0x200u)->link = (OBJECT(group_object + 0x200u)->link & 0xFFFF0000u) | ((formation_y_offset - (uint16_t)OBJECT(group_object + 0x200u)->link) << 8 & 0xFFFFu);
		formation_x_offset = (uint16_t)(0u - formation_x_offset);
		speed = (uint16_t)(0u - speed - 0x10u);
		OBJECT(group_object + 0x280u)->box_offset_x = formation_x_offset;
		OBJECT(group_object + 0x280u)->box_offset_y = speed;
		speed += 8u;
		OBJECT(group_object + 0x280u)->sprite_offset_x = formation_x_offset;
		OBJECT(group_object + 0x280u)->sprite_offset_y = speed;
		formation_x_offset = (uint16_t)((uint32_t)(formation_x_offset - (uint16_t)(OBJECT(group_object + 0x280u)->link >> 16u)) << 8);
		probe_tile_kind_0_15 = formation_x_offset;
		OBJECT(group_object + 0x280u)->link = (OBJECT(group_object + 0x280u)->link & 0xFFFFu) | ((formation_x_offset & 0xFFFFu) << 16u);
		speed = (uint16_t)((uint32_t)(speed - (uint16_t)OBJECT(group_object + 0x280u)->link) << 8);
		ground_distance_0_7 = speed;
		OBJECT(group_object + 0x280u)->link = (OBJECT(group_object + 0x280u)->link & 0xFFFF0000u) | (speed & 0xFFFFu);
		clear_group_bullet_active(group_object);
	}
	OBJECT(group_object)->timer = 2u;
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Dispatches the object's state: init from a table, check the sprite and tile ahead, start animation 4
   and step the state back, or do nothing. */
void dispatch_object_state_handler_b(uint16_t state, uint32_t object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_tile_data_table)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(last_blocks_kind_0_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case init_object_from_table_ADDRESS:
		init_object_from_table(object);
		return;
	case check_sprite_scroll_state_ADDRESS:
		check_sprite_scroll_state(object, p_scroll_flags, p_map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
		return;
	case start_animation_4_and_step_back_ADDRESS:
		start_animation_4_and_step_back(object);
		return;
	case skip_object_state_step_ADDRESS:
		skip_object_state_step();
		return;
	}
}

/* Initializes an object by writing a default state value, setting its animation data and properties from
   a lookup table. */
void init_object_from_table(uint32_t object)
{
	OBJECT(object)->animations = projectile_types_0_1_5_first_animation_ADDRESS;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->state++;
	OBJECT(object)->flags = (uint8_t)(start_values_044a2e >> 8u);
	OBJECT(object)->contact_mask = (uint8_t)start_values_044a2e;
	OBJECT(object)->rest_y = object_start_rest_y[0];
	OBJECT(object)->attack = object_start_attack[0];
}

/* When the object is in state one, searches for a nearby active sprite and fetches the scroll tile line,
   then transitions the object based on the tile type found. */
void check_sprite_scroll_state(uint32_t object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_tile_data_table)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, carry = 0, ignored_4 = 0;
	uint16_t search_sprite_slot = 0;
	uint32_t search_sprite_index = 0;

	if (OBJECT(object)->animation != 1u)
		return;
	*p_scroll_flags = 0u;
	probe_x_8_15 = 0u;
	search_sprite_index = 0u;
	search_sprite_slot = 0u;
	find_object_box_at_point(search_sprite_index, search_sprite_slot, object, p_tile_index, p_tile_line, p_tile_data_table, &ignored, &ignored_2, &ignored_3, &carry, &ignored_4);
	if (carry && (uint8_t)*p_tile_index != 0xBu && (uint8_t)*p_tile_index != 0xFu)
	{
		OBJECT(object)->combat &= 0x7Fu;
		OBJECT(object)->animation = 2u;
		OBJECT(object)->animation_flags = 0u;
		return;
	}
	fetch_scroll_line_simple(*p_scroll_flags, search_sprite_slot, object, p_map_base, p_tile_index, p_tile_offset, p_tile_line, &search_sprite_index, p_tile_data_table, &carry);
	if (carry == 0u)
	{
		return;
	}
	if ((uint8_t)*p_tile_index == 4u)
	{
		OBJECT(object)->combat &= 0x7Fu;
		OBJECT(object)->animation = 3u;
		OBJECT(object)->animation_flags = 0u;
		return;
	}
	if ((uint8_t)*p_tile_index == 3u)
	{
		OBJECT(object)->combat &= 0x7Fu;
		OBJECT(object)->animation = 5u;
		OBJECT(object)->animation_flags = 0u;
		return;
	}
	OBJECT(object)->combat &= 0x7Fu;
	OBJECT(object)->animation = 2u;
	OBJECT(object)->animation_flags = 0u;
}

/* Starts animation 4, clears animation_flags and steps the object's state back. */
void start_animation_4_and_step_back(uint32_t object)
{
	OBJECT(object)->animation = 4u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->state--;
}

/* An empty function that does nothing. */
void skip_object_state_step(void)
{
}

/* Dispatches the object's state: check the sprite and tile ahead, start animation 4 and step the state
   back, do nothing, or set up from a data table. */
void dispatch_object_state_handler_c(uint16_t state, uint32_t object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_tile_data_table)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(last_blocks_kind_1_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case check_sprite_scroll_state_ADDRESS:
		check_sprite_scroll_state(object, p_scroll_flags, p_map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
		return;
	case start_animation_4_and_step_back_ADDRESS:
		start_animation_4_and_step_back(object);
		return;
	case skip_object_state_step_ADDRESS:
		skip_object_state_step();
		return;
	case setup_object_with_data_table_ADDRESS:
		setup_object_with_data_table(object);
		return;
	}
}

/* Sets up an object by writing a data table address and configuration values into its fields. */
void setup_object_with_data_table(uint32_t object)
{
	OBJECT(object)->animations = projectile_types_0_1_5_first_animation_ADDRESS;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->state++;
	OBJECT(object)->flags = (uint8_t)(object_flags_and_contact_mask >> 8u);
	OBJECT(object)->contact_mask = (uint8_t)object_flags_and_contact_mask;
	OBJECT(object)->rest_y = table_setup_object_rest_y[0];
	OBJECT(object)->attack = table_setup_object_attack[0];
}

/* Dispatches a rider object's state to its handler, advancing the phase, setting up start values, or
   checking a simple rider terrain transition. */
void dispatch_rider_state_handler(uint16_t state, uint32_t object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_number, uint32_t *p_y_distance, uint32_t *p_tile_index, uint32_t *p_tile_data_table)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(last_blocks_kind_5_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case start_animation_4_and_step_back_ADDRESS:
		start_animation_4_and_step_back(object);
		return;
	case skip_object_state_step_ADDRESS:
		skip_object_state_step();
		return;
	case setup_object_with_start_values_ADDRESS:
		setup_object_with_start_values(object);
		return;
	case check_simple_rider_transition_ADDRESS:
		check_simple_rider_transition(object, p_scroll_flags, p_map_base, p_tile_number, p_y_distance, p_tile_index, p_tile_data_table);
		return;
	}
}

/* Sets up an object using start_values as its data table and writes matching configuration bytes. */
void setup_object_with_start_values(uint32_t object)
{
	OBJECT(object)->animations = projectile_types_0_1_5_first_animation_ADDRESS;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->state++;
	OBJECT(object)->flags = (uint8_t)(start_values_044a2e >> 8u);
	OBJECT(object)->contact_mask = (uint8_t)start_values_044a2e;
	OBJECT(object)->rest_y = object_start_rest_y[0];
	OBJECT(object)->attack = object_start_attack[0];
}
