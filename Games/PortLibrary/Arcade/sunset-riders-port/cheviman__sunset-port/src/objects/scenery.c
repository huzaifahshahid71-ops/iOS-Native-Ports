/**
 *    Name:        objects/scenery.c
 *    Description: the scenery that moves or breaks: platforms, barrels, doors and the like
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Spawns enemy type 46 when the value is 0, or updates its phase when the value is 4. */
uint32_t spawn_or_update_type_46(uint32_t result, uint16_t switch_value, uint32_t object)
{
	switch (switch_value)
	{
	case 0:
		return spawn_enemy_type_46(object);
	case 4:
		update_enemy_type_46_phase(object);
		return result;
	}
	unreachable();
}

/* Spawns type 46: loads its parts, sets animation 0x2E, draw_order 0x40 and scale 0x20, launches it with
   x_speed minus 0x200 and an upward y_speed 0x600 under gravity and sets countdown_byte to 2. */
uint32_t spawn_enemy_type_46(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, loaded_part_count = 0;

	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	OBJECT(object)->animation = 0x2Eu;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->scale = 0x20u;
	data_pointer = type_minus_86_parts_ADDRESS;
	load_object_data_from_table(object, &loaded_part_count, &ignored, &data_pointer);
	OBJECT(object)->x_speed = -0x200;
	OBJECT(object)->y_speed = 0x600;
	OBJECT(object)->y_acceleration = -0x40;
	OBJECT(object)->countdown_byte = 2u;
	OBJECT(object)->state++;
	return loaded_part_count;
}

/* Counts down countdown_byte and grows the object's scale by one each time it expires (reloading 2),
   then clamps its y position; shared by the type 46 to 48 and minus 89 and minus 90 objects. */
void update_enemy_type_46_phase(uint32_t object)
{
	uint8_t countdown_byte = 0;

	countdown_byte = OBJECT(object)->countdown_byte;
	OBJECT(object)->countdown_byte = countdown_byte - 1u;
	if (countdown_byte == 1u)
	{
		OBJECT(object)->scale++;
		OBJECT(object)->countdown_byte = 2u;
	}
	limit_object_fall_speed(object);
}

/* Spawns enemy type 47 when the value is 0, or updates the shared phase counter when the value is 4. */
uint32_t spawn_or_update_type_47(uint32_t result, uint16_t switch_value, uint32_t object)
{
	switch (switch_value)
	{
	case 4:
		update_enemy_type_46_phase(object);
		return result;
	case 0:
		return spawn_enemy_type_47(object);
	}
	unreachable();
}

/* Spawns type 47: loads its parts, sets animation 0x2F, draw_order 0x40 and scale 0x20, launches it with
   x_speed 0x200 and an upward y_speed 0x500 under gravity and sets countdown_byte to 2. */
uint32_t spawn_enemy_type_47(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, object_id = 0;

	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	OBJECT(object)->animation = 0x2Fu;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->scale = 0x20u;
	data_pointer = type_minus_87_parts_ADDRESS;
	load_object_data_from_table(object, &object_id, &ignored, &data_pointer);
	OBJECT(object)->x_speed = 0x200;
	OBJECT(object)->y_speed = 0x500;
	OBJECT(object)->y_acceleration = -0x40;
	OBJECT(object)->countdown_byte = 2u;
	OBJECT(object)->state++;
	return object_id;
}

/* Spawns enemy type 48 when the value is 0, or updates the shared phase counter when the value is 4. */
uint32_t spawn_or_update_type_48(uint32_t result, uint16_t switch_value, uint32_t object)
{
	switch (switch_value)
	{
	case 4:
		update_enemy_type_46_phase(object);
		return result;
	case 0:
		return spawn_enemy_type_48(object);
	}
	unreachable();
}

/* Spawns type 48: loads its parts, sets animation 0x30, draw_order 0x40 and scale 0x20, launches it with
   x_speed minus 0x100 and an upward y_speed 0x600 under gravity and sets countdown_byte to 2. */
uint32_t spawn_enemy_type_48(uint32_t object)
{
	uint32_t data_pointer = 0, enemy_type = 0, ignored = 0;

	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	OBJECT(object)->animation = 0x30u;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->scale = 0x20u;
	data_pointer = type_minus_88_parts_ADDRESS;
	load_object_data_from_table(object, &enemy_type, &ignored, &data_pointer);
	OBJECT(object)->x_speed = -0x100;
	OBJECT(object)->y_speed = 0x600;
	OBJECT(object)->y_acceleration = -0x40;
	OBJECT(object)->countdown_byte = 2u;
	OBJECT(object)->state++;
	return enemy_type;
}

/* Spawns a type-minus-89 object when the value is 0, or updates the shared phase counter when the value
   is 4. */
uint32_t spawn_or_update_type_minus_89(uint32_t result, uint16_t switch_value, uint32_t object)
{
	switch (switch_value)
	{
	case 4:
		update_enemy_type_46_phase(object);
		return result;
	case 0:
		return spawn_type_minus_89(object);
	}
	unreachable();
}

/* Spawns type minus 89: loads its parts, sets animation 0x31, draw_order 0x40 and scale 0x20, launches
   it with x_speed 0x300 and y_speed 0x400 under gravity and sets countdown_byte to 2. */
uint32_t spawn_type_minus_89(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, loaded_data_word = 0;

	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	OBJECT(object)->animation = 0x31u;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->scale = 0x20u;
	data_pointer = type_minus_89_parts_ADDRESS;
	load_object_data_from_table(object, &loaded_data_word, &ignored, &data_pointer);
	OBJECT(object)->x_speed = 0x300;
	OBJECT(object)->y_speed = 0x400;
	OBJECT(object)->y_acceleration = -0x40;
	OBJECT(object)->countdown_byte = 2u;
	OBJECT(object)->state++;
	return loaded_data_word;
}

/* Spawns a type-minus-90 object when the value is 0, or updates the shared phase counter when the value
   is 4. */
uint32_t spawn_or_update_type_minus_90(uint32_t result, uint16_t switch_value, uint32_t object)
{
	switch (switch_value)
	{
	case 4:
		update_enemy_type_46_phase(object);
		return result;
	case 0:
		return spawn_type_minus_90(object);
	}
	unreachable();
}

/* Spawns type minus 90: loads its parts, sets animation 0x32, draw_order 0x40 and scale 0x20, launches
   it with x_speed minus 0x300 and y_speed 0x500 under gravity and sets countdown_byte to 2. */
uint32_t spawn_type_minus_90(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, loaded_size = 0;

	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	OBJECT(object)->animation = 0x32u;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->scale = 0x20u;
	data_pointer = type_minus_90_parts_ADDRESS;
	load_object_data_from_table(object, &loaded_size, &ignored, &data_pointer);
	OBJECT(object)->x_speed = -0x300;
	OBJECT(object)->y_speed = 0x500;
	OBJECT(object)->y_acceleration = -0x40;
	OBJECT(object)->countdown_byte = 2u;
	OBJECT(object)->state++;
	return loaded_size;
}

/* Dispatches the object's state for rider scenery, spawning enemies, landing the rider, or updating
   scroll and countdown timers. */
void run_rider_scenery_states(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_49_states, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_type_minus_49_ADDRESS:
		*p_collision_tile = spawn_type_minus_49(object);
		break;
	case clear_animation_state_ADDRESS:
		clear_animation_state();
		break;
	case land_rider_on_surface_ADDRESS:
		land_rider_on_surface(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case advance_scenery_state_after_delay_ADDRESS:
		advance_scenery_state_after_delay(object);
		break;
	case update_object_scroll_motion_ADDRESS:
		update_object_scroll_motion(object);
		break;
	case update_scenery_scroll_state_ADDRESS:
		update_scenery_scroll_state(object);
		break;
	}
}

/* Loads the object's data from the minus 49 parts table, sets its animation table, draw_order 8 on it
   and the next part and advances the state. */
uint32_t spawn_type_minus_49(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, spawned_enemy = 0;

	data_pointer = type_minus_49_parts_ADDRESS;
	load_object_data_from_table(object, &spawned_enemy, &ignored, &data_pointer);
	OBJECT(object)->animations = common_type_minus_26_first_animation_ADDRESS;
	OBJECT(object)->draw_order = 8u;
	OBJECT(object + 0x80u)->draw_order = 8u;
	OBJECT(object)->state++;
	return spawned_enemy;
}

/* Loads the rider's parts, launches it with x_speed minus 0x180 and y_speed 0x480 under gravity,
   advances the state and runs set_rider_draw_order_by_map. */
void init_rider_object(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	data_pointer = part_records_025eda_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	OBJECT(object)->animations = common_type_minus_26_first_animation_ADDRESS;
	OBJECT(object)->x_speed = -0x180;
	OBJECT(object)->y_speed = 0x480;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	OBJECT(object)->state++;
	set_rider_draw_order_by_map(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Runs the rider's map-collision animation update, then sets draw_order to 0x10 when contact_mask bit
   0x20 is set and to 0x40 otherwise. */
void set_rider_draw_order_by_map(uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_sprite_flags)
{
	uint8_t draw_order = 0;
	uint32_t sprite_flags = 0;

	*p_target_slot = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	sprite_flags = 0xFFF7u;
	update_map_collision_animations(tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, &sprite_flags, p_sprite_flags);
	draw_order = 0x10u;
	if ((OBJECT(rider)->contact_mask & 0x20u) == 0u)
		draw_order = 0x40u;
	OBJECT(rider)->draw_order = draw_order;
}

/* Empty function; does nothing when called. */
void clear_animation_state(void)
{
}

/* Updates the rider's map collision and draw order, clears its animation-finished flag when y_speed is
   zero, then lands it on the surface. */
void update_rider_facing_and_land(uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ignored = 0, ignored_2 = 0;

	set_rider_draw_order_by_map(tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	if ((uint16_t)OBJECT(rider)->y_speed != 0u)
	{
		land_rider_on_surface(tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
	OBJECT(rider)->animation_flags &= ~4u;
	land_rider_on_surface(tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Clamps the rider's vertical position, checks for a surface below, adjusts the y position and
   animation, resets the rider's fall state, and plays a landing sound. */
void land_rider_on_surface(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint8_t sound_byte = 0;
	uint32_t delay_byte = 0, linked_player = 0, linked_player_object = 0, y_position = 0;
	uint16_t tile_bit = 0;
	uint32_t link = 0;

	limit_object_fall_speed(object);
	*p_y_position = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	y_position = 0xFFF7u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		return;
	}
	link = OBJECT(object)->link;
	linked_player_object = link;
	if (link == 0u)
	{
		if ((uint8_t)probe_tile_kind_0_15 == 0xBu)
		{
			return;
		}
		tile_bit = probe_tile_kind_0_15 & 0x800u;
		probe_tile_kind_0_15 = tile_bit;
		if (tile_bit != 0u)
		{
			return;
		}
		OBJECT(object)->flags |= 4u;
	}
	else
	{
		linked_player = linked_player_object;
		nearby_player = linked_player;
		if ((OBJECT(linked_player)->contact_mask & 0x20u) == 0u)
		{
			if ((uint8_t)probe_tile_kind_0_15 == 0xBu)
			{
				return;
			}
			tile_bit = probe_tile_kind_0_15 & 0x800u;
			probe_tile_kind_0_15 = tile_bit;
			if (tile_bit != 0u)
			{
				return;
			}
			OBJECT(object)->flags |= 4u;
		}
		else
		{
			OBJECT(object)->link &= 0xFFFF0000u;
			OBJECT(object)->link &= 0xFFFFu;
			if ((uint8_t)probe_tile_kind_0_15 != 0xBu)
				OBJECT(object)->flags |= 4u;
			else
			{
				OBJECT(object)->link = *p_target_slot;
				OBJECT(object)->contact_mask &= 0xCFu;
				OBJECT(object)->contact_mask |= 0x20u;
				OBJECT(object)->y -= 4u;
				OBJECT(object)->flags |= 4u;
				*p_y_position = reset_part_priorities(*p_y_position, object);
				OBJECT(object)->flags &= ~4u;
			}
		}
	}
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_y_distance;
	OBJECT(object)->y += 0x18u;
	if ((OBJECT(object)->flags & 4u) != 0u)
		update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
	OBJECT(object)->flags |= 4u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	OBJECT(object)->combat |= 0x80u;
	OBJECT(object)->attack = 3u;
	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	OBJECT(object)->animation = 0x10u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->start_health = 0xFFFFu;
	OBJECT(object)->health = 0xFFFFu;
	OBJECT(object)->contact_mask |= 0x80u;
	sound_byte = 0x15u;
	queue_or_play_sound(sound_byte, 0u);
	*p_y_position = (*p_y_position & ~0xFFFFu) | 0x38u;
	fetch_x_offset_0_7 = *p_y_position;
	delay_byte = 0x50u;
	*p_y_position = (*p_y_position & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
	randomise_group_spacing(*p_y_position, p_y_distance, &delay_byte);
	OBJECT(object)->delay_byte = delay_byte;
	OBJECT(object)->state++;
	apply_object_scroll_offset(object);
}

/* When the object is linked to another object, moves it by the two packed offset words of that object's
   link field, updating its x and y. */
void apply_object_scroll_offset(uint32_t object)
{
	uint32_t object_link = 0, target_player = 0;
	uint32_t link = 0, x_position = 0, y_position = 0;

	link = OBJECT(object)->link;
	object_link = link;
	if (link != 0u)
	{
		target_player = object_link;
		nearby_player = target_player;
		x_position = OBJECT(object)->x_fixed + ((uint32_t)(int16_t)(uint16_t)(OBJECT(target_player)->link >> 16u) << 8);
		OBJECT(object)->x_fraction = x_position;
		OBJECT(object)->x = x_position >> 16;
		y_position = OBJECT(object)->y_fixed + ((uint32_t)(int16_t)(uint16_t)OBJECT(target_player)->link << 8);
		OBJECT(object)->y_fraction = y_position;
		OBJECT(object)->y = y_position >> 16;
	}
}

/* Applies the object's scroll offset, decrements a countdown timer, and when it expires advances the
   state and resets the animation. */
void advance_scenery_state_after_delay(uint32_t object)
{
	uint8_t delay_byte = 0;

	apply_object_scroll_offset(object);
	delay_byte = OBJECT(object)->delay_byte;
	OBJECT(object)->delay_byte = delay_byte - 1u;
	if (delay_byte == 1u)
	{
		OBJECT(object)->state++;
		OBJECT(object)->animation = 0x11u;
		OBJECT(object)->animation_flags = 0u;
	}
}

/* Applies the object's scroll offset and clears its motion fields if the object's flag bit is set. */
void update_object_scroll_motion(uint32_t object)
{
	apply_object_scroll_offset(object);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
		deactivate_object(object);
}

/* If the object no longer uses the standard animation table, makes it fall (y_acceleration), clears
   combat bit 0x40 and sets state 2; otherwise it follows its linked object and, until animation 0x11
   runs, counts down delay_byte and starts animation 0x11 when it expires. */
void update_scenery_scroll_state(uint32_t object)
{
	uint8_t delay_byte = 0;

	if (OBJECT(object)->animations != common_type_minus_3_first_animation_ADDRESS)
	{
		OBJECT(object)->y_acceleration = -0x40;
		OBJECT(object)->combat &= 0xBFu;
		OBJECT(object)->state = 2u;
		return;
	}
	if (OBJECT(object)->animation == 0x11u)
	{
		update_object_scroll_motion(object);
		return;
	}
	apply_object_scroll_offset(object);
	delay_byte = OBJECT(object)->delay_byte;
	OBJECT(object)->delay_byte = delay_byte - 1u;
	if (delay_byte == 1u)
	{
		OBJECT(object)->animation = 0x11u;
		OBJECT(object)->animation_flags = 0u;
	}
}

/* Dispatches the scenery object's state handler by its state index and checks the group bounds. */
void dispatch_scenery_state_handler(uint32_t tile_number, uint16_t state_index, uint32_t scenery_object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_93_states, 0x4u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case advance_scenery_state_after_delay_ADDRESS:
		advance_scenery_state_after_delay(scenery_object);
		break;
	case update_object_scroll_motion_ADDRESS:
		update_object_scroll_motion(scenery_object);
		break;
	case update_scenery_scroll_state_ADDRESS:
		update_scenery_scroll_state(scenery_object);
		break;
	case init_type_minus_93_object_ADDRESS:
		init_type_minus_93_object(tile_number, scenery_object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	bounds = scenery_part_bounds_box_ADDRESS;
	check_group_bounds(scenery_object, bounds);
}

/* Loads the minus 93 parts, sets animation 0x10 and draw_order 0x40, gives it a random delay_byte that
   grows with difficulty_rank, updates its map collision and advances the state. */
void init_type_minus_93_object(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t base_offset = 0;
	uint32_t data_pointer = 0, delay_value = 0, ignored = 0;

	data_pointer = type_minus_93_parts_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	OBJECT(object)->animation = 0x10u;
	base_offset = 0x40u;
	delay_value = 0x60u;
	randomise_group_spacing(base_offset, p_y_distance, &delay_value);
	OBJECT(object)->delay_byte = delay_value + ((difficulty_rank & 0xFu) << 2);
	OBJECT(object)->draw_order = 0x40u;
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
	OBJECT(object)->state++;
}

/* Clears bit 7 of the object's combat field, the same command as the one in the stage events with a
   second copy used by the scenery scripts. */
void frame_command_disable_being_hit(uint32_t object)
{
	OBJECT(object)->combat &= 0x7Fu;
}

/* Runs the scenery object's left-moving step for the given step code, then checks the group bounds and
   preserves the high word of the y position. */
void dispatch_scenery_left_step(uint16_t step_code, uint32_t object, uint32_t *p_y_position, uint32_t *p_result, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_extend)
{
	uint32_t bounds = 0;

	switch (step_code)
	{
	case 0:
		*p_result = spawn_scenery_part_left(object);
		break;
	case 4:
		check_and_clear_object_flag(object);
		break;
	case 8:
		play_hit_sound_if_flagged(object);
		break;
	case 12:
		set_timer_and_advance_counter(object);
		break;
	case 16:
		tick_loop_timer_a(object);
		break;
	case 20:
		advance_counter_on_flag(object);
		break;
	case 24:
		handle_hit_flag_variants(object);
		break;
	case 28:
		tick_loop_timer_b(object);
		break;
	case 32:
		initialise_child_wave_batch(object, p_y_position, p_result, p_speed_x, p_speed_y, p_extend);
		break;
	case 36:
		skip_spawn_type_step();
		break;
	}
	bounds = moving_scenery_bounds_box_ADDRESS;
	check_group_bounds(object, bounds);
}

/* Moves the object two pixels left, sets animation 0xA and spawns it as a random part object. */
uint32_t spawn_scenery_part_left(uint32_t object)
{
	OBJECT(object)->x -= 2u;
	OBJECT(object)->animation = 0xAu;
	return spawn_random_part_object(object);
}

/* Sets draw_order 4 on the object's next part, sets animation 0xC and spawns it as a random part object. */
uint32_t spawn_scenery_part_up(uint32_t object)
{
	OBJECT(object + 0x80u)->draw_order = 4u;
	OBJECT(object)->animation = 0xCu;
	return spawn_random_part_object(object);
}

/* Loads an object's part data from a table, sets a random variation flag, and initialises its state. */
uint32_t spawn_random_part_object(uint32_t object)
{
	uint32_t data_pointer = 0, object_data = 0, variation_seed = 0;

	data_pointer = part_records_02616c_ADDRESS;
	load_object_data_from_table(object, &object_data, &variation_seed, &data_pointer);
	variation_seed = generate_random_seed(variation_seed);
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFF00u) | (((uint8_t)variation_seed >> 3) & 1u & 0xFFu);
	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	OBJECT(object)->draw_order = 4u;
	OBJECT(object)->state++;
	return object_data;
}

/* When the hit flag in the object's link is set, clears the object's combat bits and the flag and
   advances the state. */
void check_and_clear_object_flag(uint32_t object)
{
	if ((uint8_t)(OBJECT(object)->link >> 8u) != 0u)
	{
		OBJECT(object)->combat = 0u;
		OBJECT(object)->link &= 0xFFFF00FFu;
		OBJECT(object)->state++;
	}
}

/* When the hit flag in the object's link is set, clears it and the animation-finished flag, plays sound
   5 and advances the state. */
void play_hit_sound_if_flagged(uint32_t object)
{
	uint8_t sound_byte = 0;

	if ((uint8_t)(OBJECT(object)->link >> 8u) != 0u)
	{
		OBJECT(object)->link &= 0xFFFF00FFu;
		OBJECT(object)->animation_flags &= ~4u;
		sound_byte = 5u;
		queue_or_play_sound(sound_byte, 0u);
		OBJECT(object)->state++;
	}
}

/* When bit 2 of the flags at offset 0x16 is set, resets the word timer at 0x32 to 20 and advances the
   counter at 0x31 by one. */
void set_timer_and_advance_counter(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->countdown = 0x14u;
		OBJECT(object)->state++;
	}
}

/* Decrements the object's loop timer and when it reaches one, stops the loop animation, plays sound 4
   and bumps the sound index. */
void tick_loop_timer_a(uint32_t object)
{
	uint8_t sound_byte = 0;
	uint16_t countdown = 0;

	countdown = OBJECT(object)->countdown;
	OBJECT(object)->countdown = countdown - 1u;
	if (countdown == 1u)
	{
		OBJECT(object)->animation_flags &= ~4u;
		sound_byte = 4u;
		queue_or_play_sound(sound_byte, 0u);
		OBJECT(object)->state++;
	}
}

/* When bit 2 of the flags at offset 0x16 is set, advances the counter at offset 0x31 by one. */
void advance_counter_on_flag(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
		OBJECT(object)->state++;
}

/* Checks the object's hit flag: if greater than one, resets the loop timer to 180 and clears the flag;
   if one, stops the loop animation, plays sound 5 and bumps the sound index by two. */
void handle_hit_flag_variants(uint32_t object)
{
	uint8_t sound_byte = 0;

	if ((uint8_t)(OBJECT(object)->link >> 8u) == 0u)
		return;
	if ((uint8_t)(OBJECT(object)->link >> 8u) != 1u)
	{
		OBJECT(object)->countdown = 0xB4u;
		OBJECT(object)->link &= 0xFFFF00FFu;
		OBJECT(object)->state++;
		return;
	}
	OBJECT(object)->link &= 0xFFFF00FFu;
	OBJECT(object)->animation_flags &= ~4u;
	sound_byte = 5u;
	queue_or_play_sound(sound_byte, 0u);
	OBJECT(object)->state += 2u;
}

/* Decrements the object's loop timer and when it reaches one, stops the loop animation, plays sound 5
   and bumps the sound index. */
void tick_loop_timer_b(uint32_t object)
{
	uint8_t sound_byte = 0;
	uint16_t countdown = 0;

	countdown = OBJECT(object)->countdown;
	OBJECT(object)->countdown = countdown - 1u;
	if (countdown == 1u)
	{
		OBJECT(object)->animation_flags &= ~4u;
		sound_byte = 5u;
		queue_or_play_sound(sound_byte, 0u);
		OBJECT(object)->state++;
	}
}

/* If the object's spawn flag is set, initialises a child wave batch from the script table and steps the
   object, otherwise does nothing; preserves the high word of the y position. */
void initialise_child_wave_batch(uint32_t object, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_extend)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		skip_spawn_type_step();
	else
	{
		table_address = type_minus_14_child_script_ADDRESS;
		initialise_wave_batch(object, table_address, &ignored, p_y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_extend);
		OBJECT(object)->state++;
		skip_spawn_type_step();
	}
}

/* An empty handler that performs no action. */
void skip_spawn_type_step(void)
{
}

/* Runs the scenery object's upward step for the given step code, then checks the group bounds and
   preserves the high word of the y position. */
void dispatch_scenery_up_step(uint16_t step_code, uint32_t object, uint32_t *p_y_position, uint32_t *p_result, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_extend)
{
	uint32_t bounds = 0;

	switch (step_code)
	{
	case 0:
		*p_result = spawn_scenery_part_up(object);
		break;
	case 4:
		check_and_clear_object_flag(object);
		break;
	case 8:
		clear_hit_and_play_death(object);
		break;
	case 12:
		set_timer_and_advance_counter(object);
		break;
	case 16:
		decrement_timer_advance_counter(object);
		break;
	case 20:
		stop_loops_and_mark_dead(object);
		break;
	case 24:
		initialise_child_wave_no_step(object, p_y_position, p_result, p_speed_x, p_speed_y, p_extend);
		break;
	case 28:
		skip_spawn_type_step();
		break;
	}
	bounds = moving_scenery_bounds_box_ADDRESS;
	check_group_bounds(object, bounds);
}

/* If the object's hit flag is set, clears it, stops both the loop animation and the flag at offset 0x96,
   plays sound 60 and bumps the sound index. */
void clear_hit_and_play_death(uint32_t object)
{
	uint8_t sound_byte = 0;

	if ((uint8_t)(OBJECT(object)->link >> 8u) != 0u)
	{
		OBJECT(object)->link &= 0xFFFF00FFu;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		sound_byte = 0x3Cu;
		queue_or_play_sound(sound_byte, 0u);
		OBJECT(object)->state++;
	}
}

/* Decrements the word timer at offset 0x32 by one, and when the timer reaches one, advances the counter
   at offset 0x31 by one. */
void decrement_timer_advance_counter(uint32_t object)
{
	uint16_t countdown = 0;

	countdown = OBJECT(object)->countdown;
	OBJECT(object)->countdown = countdown - 1u;
	if (countdown == 1u)
		OBJECT(object)->state++;
}

/* When the hit flag in the object's link is set, clears the animation-finished flag on the object and
   its next part, sets draw_order 1 on both, plays sound 0x3C and advances the state. */
void stop_loops_and_mark_dead(uint32_t object)
{
	uint8_t sound_byte = 0;

	if ((uint8_t)(OBJECT(object)->link >> 8u) != 0u)
	{
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object)->draw_order = 1u;
		OBJECT(object + 0x80u)->draw_order = 1u;
		sound_byte = 0x3Cu;
		queue_or_play_sound(sound_byte, 0u);
		OBJECT(object)->state++;
	}
}

/* If the object's spawn flag is set, initialises a child wave batch from the script table, steps the
   object, and updates the y position; otherwise returns without action. */
void initialise_child_wave_no_step(uint32_t object, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_extend)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	table_address = child_script_02631a_ADDRESS;
	initialise_wave_batch(object, table_address, &ignored, p_y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_extend);
	OBJECT(object)->state++;
}

/* Dispatches an entity event: spawns a type-minus-30 object, clears the hit flag with a death sound, or
   clears a flag and steps the object, then checks the entity against the group bounds table. */
uint32_t dispatch_entity_event(uint32_t result, uint16_t event, uint32_t object)
{
	uint32_t bounds = 0;

	switch (event)
	{
	case 0:
		result = spawn_type_minus_30_object(object);
		break;
	case 4:
		clear_hit_and_play_death(object);
		break;
	case 8:
		clear_object_flag_and_step(object);
		break;
	}
	bounds = moving_scenery_bounds_box_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Dispatches the object's state handler by index, calling the appropriate action for the current state. */
uint32_t dispatch_wave_entity_action(uint32_t return_value, uint16_t state_index, uint32_t object)
{
	switch (state_index)
	{
	case 0:
		return init_platform_object(object);
	case 4:
		restart_object_animation(object);
		return return_value;
	case 8:
		repeat_animation_or_advance(object);
		return return_value;
	case 12:
		set_explosion_state(object);
		return return_value;
	case 16:
		update_explosion_duration(object);
		return return_value;
	case 20:
		advance_boss_dialog_step(object);
		return return_value;
	case 24:
		end_boss_dialog_step_noop();
		return return_value;
	}
	unreachable();
}

/* Starts a platform object: loads its parts, sets draw_order 1, angle 0xC0 and animation 0x13, places it
   at x 0x138 and y 0x90 moving left, takes its index from boss_helper_count (index 2 becomes
   featured_object) and sets its wait and colour override from a table by that index. */
uint32_t init_platform_object(uint32_t object)
{
	uint16_t helper_index = 0;
	uint32_t data_pointer = 0, ignored = 0, platform_type = 0;

	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	data_pointer = part_records_0264ca_ADDRESS;
	load_object_data_from_table(object, &platform_type, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 1u;
	OBJECT(object + 0x80u)->draw_order = 1u;
	OBJECT(object + 0x100u)->draw_order = 1u;
	OBJECT(object)->angle = 0xC0u;
	OBJECT(object + 0x80u)->angle = 0xC0u;
	OBJECT(object + 0x100u)->angle = 0xC0u;
	OBJECT(object)->animation = 0x13u;
	OBJECT(object)->x = 0x138u;
	OBJECT(object)->y = 0x90u;
	OBJECT(object)->x_speed = -0x100;
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFF00u) | (boss_helper_count & 0xFFu);
	helper_index = (uint8_t)OBJECT(object)->link;
	if (helper_index == 2u)
		featured_object = object;
	helper_index = (uint16_t)((uint32_t)(int8_t)helper_index << 1);
	OBJECT(object)->wait = TABLE8(platform_wait_colour_pairs, (uint32_t)(int16_t)helper_index);
	OBJECT(object)->colour_override = TABLE8(platform_wait_colour_pairs, 0x1u + (uint32_t)(int16_t)helper_index);
	OBJECT(object + 0x80u)->colour_override = OBJECT(object)->colour_override;
	OBJECT(object + 0x100u)->colour_override = OBJECT(object)->colour_override;
	OBJECT(object)->state++;
	nearby_player = platform_wait_colour_pairs_ADDRESS;
	return platform_type;
}

/* Counts down wait; when it expires stops the object, turns its three parts to angle 0x40, sets
   draw_order 4, starts animation 0x14, sets the repeat count in its link to 2 and advances the state. */
void restart_object_animation(uint32_t object)
{
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->angle = 0x40u;
		OBJECT(object + 0x80u)->angle = 0x40u;
		OBJECT(object + 0x100u)->angle = 0x40u;
		OBJECT(object)->draw_order = 4u;
		OBJECT(object + 0x80u)->draw_order = 4u;
		OBJECT(object + 0x100u)->draw_order = 4u;
		OBJECT(object)->animation = 0x14u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->link = (OBJECT(object)->link & 0xFFFF00FFu) | 0x200u;
		OBJECT(object)->state++;
	}
}

/* When the animation has finished, counts down the repeat count in the object's link; when it reaches 1
   advances the state, otherwise turns the three parts to angle 0xC0 and clears their animation-finished
   flags so the animation plays again. */
void repeat_animation_or_advance(uint32_t object)
{
	uint8_t repeats_left = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	repeats_left = (uint8_t)(OBJECT(object)->link >> 8u);
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFF00FFu) | ((repeats_left - 1u & 0xFFu) << 8u);
	if (repeats_left == 1u)
	{
		OBJECT(object)->state++;
		return;
	}
	OBJECT(object)->angle = 0xC0u;
	OBJECT(object + 0x80u)->angle = 0xC0u;
	OBJECT(object + 0x100u)->angle = 0xC0u;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
}

/* Spawns a type 38 object or updates a moving scenery object depending on the spawn type. */
void spawn_or_update_object(uint16_t spawn_type, uint32_t object, uint32_t *p_spawned_result, uint32_t *p_scenery_state)
{
	switch (spawn_type)
	{
	case 0:
		*p_spawned_result = spawn_type_38_object(object);
		break;
	case 4:
		*p_scenery_state = update_moving_scenery(*p_scenery_state, object);
		break;
	}
}

/* Loads the type 38 parts, sets draw_order 0x80, picks its animation from scroll_direction_flags and
   whether layer_a_speed_x is zero, advances the state and sets countdown to 0x1A0. */
uint32_t spawn_type_38_object(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, object_data_offset = 0;

	OBJECT(object)->animations = type_38_first_animation_ADDRESS;
	data_pointer = type_38_parts_ADDRESS;
	load_object_data_from_table(object, &object_data_offset, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x80u;
	if ((scroll_direction_flags & 1u) != 0u)
		OBJECT(object)->animation = 1u;
	if ((uint32_t)layer_a_speed_x == 0u)
	{
		OBJECT(object)->animation = 2u;
		if ((scroll_direction_flags & 2u) != 0u)
			OBJECT(object)->animation = 0u;
	}
	OBJECT(object)->state++;
	OBJECT(object)->countdown = 0x1A0u;
	return object_data_offset;
}

/* Disables the object (flags and contact_mask cleared) when a scene step, halted spawns, a stopped
   camera or a boss is active or when its countdown expires; otherwise, every delay_byte ticks, sets its
   zoom from the scale table, cycling through 32 steps. */
uint32_t update_moving_scenery(uint32_t return_value, uint32_t scenery)
{
	uint16_t zoom_level = 0;
	uint8_t delay_byte = 0;
	uint16_t countdown = 0;

	if (scene_step != 0u || timed_spawns_halted != 0u || camera_stopped != 0u || boss_active != 0u)
	{
		OBJECT(scenery)->flags = 0u;
		OBJECT(scenery)->contact_mask = 0u;
		return return_value;
	}
	countdown = OBJECT(scenery)->countdown;
	OBJECT(scenery)->countdown = countdown - 1u;
	if (countdown <= 1u)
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
		zoom_level = scale_table[mem_read8(scale_step_table_04133c[OBJECT(scenery)->timer] + return_value)];
		OBJECT(scenery)->sprite_zoom_y = zoom_level;
		OBJECT(scenery)->sprite_zoom_x = zoom_level;
		OBJECT(scenery)->counter++;
		OBJECT(scenery)->counter &= 0x1Fu;
		OBJECT(scenery)->delay_byte = 1u;
	}
	return return_value;
}

/* On command 0 spawns the type 38 object as active; on command 4 it updates the moving scenery. */
void spawn_or_update_type_38(uint16_t command, uint32_t object, uint32_t *p_return_value, uint32_t *p_scenery_state)
{
	switch (command)
	{
	case 4:
		*p_scenery_state = update_moving_scenery(*p_scenery_state, object);
		break;
	case 0:
		*p_return_value = spawn_type_38_active(object);
		break;
	}
}

/* Marks the object as active by setting its flag byte to 1 and spawns it as a type 38 object. */
uint32_t spawn_type_38_active(uint32_t object)
{
	OBJECT(object)->timer = 1u;
	return spawn_type_38_object(object);
}

/* On command 0 sets up the type 38 object; on command 4 it updates the moving scenery. */
void setup_or_update_type_38(uint16_t command, uint32_t object, uint32_t *p_return_value, uint32_t *p_scenery_state)
{
	switch (command)
	{
	case 4:
		*p_scenery_state = update_moving_scenery(*p_scenery_state, object);
		break;
	case 0:
		*p_return_value = setup_type_38_object(object);
		break;
	}
}

/* Sets the object's state byte to 2 and then configures it as a type 38 object. */
uint32_t setup_type_38_object(uint32_t object)
{
	OBJECT(object)->timer = 2u;
	return spawn_type_38_object(object);
}

/* Dispatches a type 43 object's action by code, calling init, advance, aim or toggle, and merges the
   resulting direction and speed into the outputs. */
void dispatch_type_43_action(uint16_t action_code, uint32_t object, uint32_t *p_direction, uint32_t *p_count, uint32_t *p_speed, uint32_t *p_aim_result)
{
	switch (action_code)
	{
	case 0:
		init_type_43_object(object, p_count, p_speed, p_aim_result);
		break;
	case 4:
		advance_scenery_direction(object);
		break;
	case 8:
		advance_scenery_phase(object);
		break;
	case 12:
		aim_turret_at_target(object, p_direction, p_speed, p_aim_result);
		break;
	case 16:
		aim_type_43_at_self(object, p_direction, p_speed, p_aim_result);
		break;
	}
}

/* Loads object data from the type 43 parts table and initialises the object's speed, direction, and
   animation fields. */
void init_type_43_object(uint32_t object, uint32_t *p_count, uint32_t *p_direction, uint32_t *p_speed)
{
	uint32_t data_pointer = 0, ignored = 0;

	OBJECT(object)->state++;
	OBJECT(object)->animations = type_43_first_animation_ADDRESS;
	data_pointer = type_43_parts_ADDRESS;
	load_object_data_from_table(object, p_count, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x80u;
	OBJECT(object)->countdown_byte = 0u;
	OBJECT(object)->delay_byte = players_playing;
	OBJECT(object)->timer = 0x30u;
	OBJECT(object)->turn_speed = 4u;
	OBJECT(object)->speed = 0x340u;
	OBJECT(object)->angle = 0x60u;
	set_sprite_direction_from_speed(object, p_direction, p_speed);
}

/* Counts down the object's timer and advances its state when it expires. */
void advance_scenery_direction(uint32_t scenery)
{
	uint8_t timer = 0;

	timer = OBJECT(scenery)->timer;
	OBJECT(scenery)->timer = timer - 1u;
	if (timer == 1u)
		OBJECT(scenery)->state++;
}

/* Scans from countdown_byte for the next player whose bit is set in delay_byte (the players-playing
   mask, up to four); when found stores that player's number in mode and advances the state, and when
   none is left sets target_angle 0x20 and jumps to state 4. */
void advance_scenery_phase(uint32_t scenery)
{
	uint8_t countdown_byte = 0;

	do
	{
		countdown_byte = OBJECT(scenery)->countdown_byte;
		if (countdown_byte >= 4u)
		{
			OBJECT(scenery)->target_angle = 0x20u;
			OBJECT(scenery)->state = 4u;
			return;
		}
		OBJECT(scenery)->countdown_byte++;
	} while ((OBJECT(scenery)->delay_byte & shl32(1u, (int)(countdown_byte & 7u))) == 0u);
	OBJECT(scenery)->mode = countdown_byte + 1u;
	OBJECT(scenery)->state++;
}

/* Looks up the turret's target; if the target's bit 0 is not set (or vblank_cleared_hold is set) steps
   the state back, otherwise aims the turret at it and sets the direction and speed vector. */
void aim_turret_at_target(uint32_t turret, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_return_value)
{
	uint32_t ignored_2 = 0;
	uint32_t ignored = 0, object = 0, turret_object = 0;

	turret_object = turret;
	get_nearest_player_object(turret_object, &ignored, &object, &ignored_2);
	if (vblank_cleared_hold != 0u || (OBJECT(object)->flags & 1u) == 0u)
		OBJECT(turret)->state--;
	else
	{
		aim_turret_at_object(turret, turret_object, object);
		aim_type_43_at_player(turret, turret_object, p_direction, p_speed, p_return_value);
	}
}

/* Reads the target's facing and speed, clamps the angle, sets the direction vector, and stores the
   resulting direction and speed. */
void aim_type_43_at_player(uint32_t object, uint32_t target, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_return_value)
{
	uint8_t angle_2 = 0, target_angle = 0;
	uint16_t speed_low = 0;
	uint32_t angle = 0;

	angle = OBJECT(target)->angle;
	target_angle = OBJECT(target)->target_angle;
	second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | OBJECT(target)->turn_speed;
	turn_angle_toward_target(target_angle, &angle, p_direction);
	OBJECT(target)->angle = angle;
	OBJECT(object)->animation_flags |= 1u;
	angle_2 = OBJECT(target)->angle;
	speed_low = OBJECT(target)->speed;
	ground_distance_0_7 = speed_low;
	*p_return_value = set_sprite_direction_vector(angle_2, speed_low, target);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed_low;
}

/* Aims the object at itself using aim type 43, checks its group bounds, and merges the resulting
   direction and speed bytes into the outputs. */
void aim_type_43_at_self(uint32_t object, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_aim_result)
{
	uint32_t bounds = 0, target = 0;

	target = object;
	aim_type_43_at_player(object, target, p_direction, p_speed, p_aim_result);
	bounds = entity_group_bounds_box_ADDRESS;
	check_group_bounds(object, bounds);
}
