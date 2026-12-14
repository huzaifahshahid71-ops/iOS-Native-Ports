/**
 *    Name:        objects/explosions.c
 *    Description: explosions, hit effects and other effects
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Starts the object's explosion when its flag is set, sets a direction-dependent speed, and signals the
   explosion to begin. */
void start_explosion(uint32_t object)
{
	uint16_t x_speed = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	OBJECT(object)->step++;
	OBJECT(object)->animation = 0xAu;
	OBJECT(object)->animation_flags = 0u;
	x_speed = 0x200u;
	if (OBJECT(object)->mirrored != 0u)
		x_speed = (uint16_t)(0u - x_speed);
	OBJECT(object)->x_speed = x_speed;
	boss_phase_armed = 1u;
}

/* When the object's x leaves the range 8 to 0x1F7, advances its step and scene_step, stops it and frees
   its slot. */
void check_explosion_bounds(uint32_t object)
{
	if (X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_LEFT(0x68)) || !X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_RIGHT(0x68)))
	{
		OBJECT(object)->step++;
		scene_step++;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
	}
}

/* Does nothing: an empty state handler (a bare return). */
void empty_explosion_state(void)
{
}

/* Steps the object through its phase machine, loading parts data or checking the explosion target
   depending on the phase. */
uint32_t step_object_phase(uint32_t return_value, uint16_t phase_index, uint32_t object)
{
	switch (phase_index)
	{
	case 0:
		return load_object_data_from_parts_table(object);
	case 4:
		check_explosion_target(object);
		return return_value;
	}
	unreachable();
}

/* Loads the object's parts data and animations pointer, sets draw_order 0x80 and countdown 0x78,
   advances its state and returns the parts left to load. */
uint32_t load_object_data_from_parts_table(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = type_62_first_animation_ADDRESS;
	data_pointer = type_62_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x80u;
	OBJECT(object)->state++;
	OBJECT(object)->countdown = 0x78u;
	return parts_remaining;
}

/* Frees the object when its countdown runs out, when scene_step is non-zero, or when its linked object
   has reached action 4 or later; otherwise counts its countdown down on each call. */
void check_explosion_target(uint32_t object)
{
	uint32_t linked_address = 0, linked_object = 0;
	uint16_t countdown = 0;
	uint32_t link = 0;

	link = OBJECT(object)->link;
	linked_address = link;
	if (link == 0u)
	{
		if (scene_step == 0u)
		{
			countdown = OBJECT(object)->countdown;
			OBJECT(object)->countdown = countdown - 1u;
			if (countdown == 1u)
			{
				OBJECT(object)->flags = 0u;
				OBJECT(object)->contact_mask = 0u;
			}
			return;
		}
	}
	else
	{
		linked_object = linked_address;
		script_arguments = linked_object;
		if (OBJECT(linked_object)->action < 4u)
		{
			if (scene_step == 0u)
			{
				countdown = OBJECT(object)->countdown;
				OBJECT(object)->countdown = countdown - 1u;
				if (countdown == 1u)
				{
					OBJECT(object)->flags = 0u;
					OBJECT(object)->contact_mask = 0u;
				}
				return;
			}
			OBJECT(object)->flags = 0u;
			OBJECT(object)->contact_mask = 0u;
			return;
		}
	}
	OBJECT(object)->flags = 0u;
	OBJECT(object)->contact_mask = 0u;
}

/* Dispatches an explosion object's state, loading explosion parts for the first state or returning the
   value unchanged for the remaining states. */
uint32_t dispatch_explosion_state(uint32_t pass_through_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(explosion_states, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case load_explosion_parts_ADDRESS:
		return load_explosion_parts(object);
	case noop_empty_ADDRESS:
		noop_empty();
		return pass_through_value;
	case noop_empty_two_ADDRESS:
		noop_empty_two();
		return pass_through_value;
	}
	unreachable();
}

/* Loads the object's parts data from the type_minus_3_parts table, sets its animations pointer, advances
   its state and returns the parts left to load. */
uint32_t load_explosion_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	data_pointer = type_minus_3_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return parts_remaining;
}

/* An empty function that does nothing. */
void noop_empty(void)
{
}

/* An empty function that does nothing. */
void noop_empty_two(void)
{
}

/* An empty function that does nothing. */
void noop_empty_three(void)
{
}

/* When the enemy's state is negative, sets it to 1, advances script_position and clears its combat bits. */
void advance_script_on_negative_state(uint32_t enemy)
{
	if ((int8_t)OBJECT(enemy)->state < 0)
	{
		OBJECT(enemy)->state = 1u;
		OBJECT(enemy)->script_position++;
		OBJECT(enemy)->combat = 0u;
	}
}

/* Sets bit 4 in the object's flags at offset 0x60, clears the bytes at offsets 0x13 and 0x16, and
   increments the counter at offset 0x71. */
void set_object_flag_and_step_timer(uint32_t object)
{
	OBJECT(object)->combat |= 0x10u;
	OBJECT(object)->animation = 0u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->script_position++;
}

/* Dispatches the object's state to spawn a blood spray, clear data, set a timer, check a projectile hit,
   or enforce the floor. */
void dispatch_blood_effect_state(uint32_t tile_number, uint16_t state_index, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_spawn_type, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(blood_effect_states, 0xCu + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_blood_spray_ADDRESS:
		*p_collision_tile = spawn_blood_spray(object);
		break;
	case empty_effect_state_ADDRESS:
		empty_effect_state();
		break;
	case make_effect_object_hittable_ADDRESS:
		make_effect_object_hittable(object);
		break;
	case check_enemy_projectile_hit_ADDRESS:
		check_enemy_projectile_hit(tile_number, object, p_collision_tile, p_y_distance, p_spawn_type, p_target_slot);
		break;
	case enforce_object_floor_ADDRESS:
		enforce_object_floor(object);
		break;
	}
}

/* Dispatches the object's state to spawn a dust puff, clear data, set a timer, check a projectile hit,
   or enforce the floor. */
void dispatch_dust_effect_state(uint32_t tile_number, uint16_t state_index, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_spawn_type, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(dust_effect_states, 0xCu + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_dust_puff_ADDRESS:
		*p_collision_tile = spawn_dust_puff(object);
		break;
	case empty_effect_state_ADDRESS:
		empty_effect_state();
		break;
	case make_effect_object_hittable_ADDRESS:
		make_effect_object_hittable(object);
		break;
	case check_enemy_projectile_hit_ADDRESS:
		check_enemy_projectile_hit(tile_number, object, p_collision_tile, p_y_distance, p_spawn_type, p_target_slot);
		break;
	case enforce_object_floor_ADDRESS:
		enforce_object_floor(object);
		break;
	}
}

/* Dispatches the object's state to spawn a debris burst, find a spawn target, set a timer, check a
   projectile hit, or enforce the floor. */
void dispatch_debris_effect_state(uint16_t state_index, uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_spawn_type, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(debris_effect_states, 0xCu + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_debris_burst_ADDRESS:
		*p_collision_tile = spawn_debris_burst(object);
		break;
	case find_nearest_spawn_target_ADDRESS:
		find_nearest_spawn_target(object, p_tile_number, p_y_distance, p_spawn_type, p_target_slot);
		break;
	case make_effect_object_hittable_ADDRESS:
		make_effect_object_hittable(object);
		break;
	case check_enemy_projectile_hit_ADDRESS:
		check_enemy_projectile_hit(*p_tile_number, object, p_collision_tile, p_y_distance, p_spawn_type, p_target_slot);
		break;
	case enforce_object_floor_ADDRESS:
		enforce_object_floor(object);
		break;
	}
}

/* Sets draw_order 8 and animation 8, loads the blood spray parts data with the shared animations
   pointer, advances the state and returns the parts left to load. */
uint32_t spawn_blood_spray(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->draw_order = 8u;
	OBJECT(object)->animation = 8u;
	data_pointer = part_records_024a9c_ADDRESS;
	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Sets draw_order 8 and animation 0x1A, loads the dust puff parts data with the shared animations
   pointer, advances the state and returns the parts left to load. */
uint32_t spawn_dust_puff(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->draw_order = 8u;
	OBJECT(object)->animation = 0x1Au;
	data_pointer = part_records_024a9c_ADDRESS;
	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Sets draw_order 8 and animation 0x1E, loads the debris burst parts data with the shared animations
   pointer, advances the state and returns the parts left to load. */
uint32_t spawn_debris_burst(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->draw_order = 8u;
	OBJECT(object)->animation = 0x1Eu;
	data_pointer = part_records_024aa4_ADDRESS;
	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Finds the nearest active sprite to the object and either assigns it as the spawn target or resets the
   object's state if none is found. */
void find_nearest_spawn_target(uint32_t object, uint32_t *p_tile_number, uint32_t *p_y_distance, uint32_t *p_spawn_type, uint32_t *p_target_slot)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, sprite_found = 0, ignored_4 = 0;
	uint16_t y_offset = 0;
	uint32_t linked_object = 0;

	*p_spawn_type = 0u;
	y_offset = 0xFFEFu;
	find_object_box_at_point(*p_spawn_type, y_offset, object, p_tile_number, p_y_distance, p_target_slot, &ignored, &ignored_2, &ignored_3, &sprite_found, &ignored_4);
	if (sprite_found)
	{
		OBJECT(object)->link = *p_target_slot;
		fetch_x_offset_0_7 = *p_spawn_type;
		fetch_x_offset_16_31 = *p_spawn_type;
		empty_effect_state();
		return;
	}
	OBJECT(object)->state = 0xFFu;
	if (OBJECT(object)->link != 0u)
	{
		linked_object = OBJECT(object)->link;
		nearby_player = linked_object;
		*p_spawn_type = OBJECT(object)->combat_detail;
		*p_spawn_type = *p_spawn_type & ~0xFu;
		OBJECT(object)->combat_detail = (OBJECT(linked_object)->combat_detail & 0xFu) | *p_spawn_type;
	}
	fetch_x_offset_0_7 = *p_spawn_type;
	fetch_x_offset_16_31 = *p_spawn_type;
}

/* This function is called by the game but has an empty body, so it performs no operations on the object. */
void empty_effect_state(void)
{
}

/* Steps the object's state back by one, makes it hittable but unhurtable (combat bit 7, start_health and
   health 65,535), clears its animation-finished flag and gives it y acceleration -0x30 and draw_order
   0x40. */
void make_effect_object_hittable(uint32_t object)
{
	OBJECT(object)->state--;
	OBJECT(object)->combat |= 0x80u;
	OBJECT(object)->start_health = 0xFFFFu;
	OBJECT(object)->health = OBJECT(object)->start_health;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object)->y_acceleration = -0x30;
	OBJECT(object)->draw_order = 0x40u;
}

/* Checks the enemy for a hit, and on contact it adjusts the position, clears the velocities, decrements
   the hit counter, plays a pain sound and sets the knockdown state. */
void check_enemy_projectile_hit(uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t object = 0, y_position = 0;

	limit_object_fall_speed(enemy);
	*p_y_position = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->y += *p_y_distance;
		clear_object_velocities(enemy);
		OBJECT(enemy)->animation_flags &= ~4u;
		OBJECT(enemy)->state--;
		enemy_pain_sound(enemy);
		OBJECT(enemy)->attack = 4u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x10u;
		if ((int8_t)OBJECT(enemy)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFFFu) | (uint16_t)(0u - *p_collision_tile);
		OBJECT(enemy)->y_acceleration = -0x40;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x280u;
		ground_distance_0_7 = *p_y_distance;
		object = enemy;
		*p_y_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object);
	}
}

/* Clamps the object's vertical position to the floor value. */
void enforce_object_floor(uint32_t object)
{
	limit_object_fall_speed(object);
}

/* Dispatches on the object's state byte to update the hit effect or step the explosion object state,
   writing back the updated y position. */
void dispatch_hit_effect_state(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	switch (OBJECT(object)->action)
	{
	case 0:
		update_hit_effect_object(object, p_return_value, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		return;
	case 1:
		step_object_state(object, p_return_value, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		return;
	}
}

/* Updates the hit effect by dispatching on its state to start stun, reset, tick timer, or update
   direction, then updates the child spawner and sets the hit-effect frame. */
void update_hit_effect_object(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	switch (OBJECT(object)->step)
	{
	case 0:
		start_hit_stun(object);
		break;
	case 1:
		reset_object_and_spawn_child(object, p_return_value, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 2:
		tick_object_timer_spawn_child(object, p_return_value, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 3:
		update_stun_direction_spawn_child(object, p_return_value, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	}
	update_child_spawner_object(object, p_return_value, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
	set_hit_effect_frame(object);
}

/* Starts the object's routine: sets its x_speed to 0x380, loads the countdown in the next object's
   scroll_offset, advances its step and sets draw_order 8 on the object four slots on. */
void start_hit_stun(uint32_t object)
{
	OBJECT(object)->x_speed = 0x380;
	OBJECT(object + 0x80u)->scroll_offset = 0x33Au;
	OBJECT(object)->step++;
	OBJECT(object + 0x200u)->draw_order = 8u;
}

/* When the object's x has dropped to 0x160 or less, advances its step, sets its x_speed to 0x400 and a
   wait of 0x10, then spawns the next child wave from the script index. */
void reset_object_and_spawn_child(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	if (OBJECT(object)->x <= 0x160u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->x_speed = 0x400;
		OBJECT(object)->wait = 0x10u;
	}
	spawn_child_wave_from_index(object, p_return_value, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
}

/* Picks a flash value from a table by the object's timer and the low bits of vblank_count and stores it
   in the target field of four of the object's parts. */
void set_hit_effect_frame(uint32_t object)
{
	uint8_t effect_frame = 0;

	effect_frame = mem_read8(TABLE32(hit_flicker_sequence_pointers, (uint32_t)(int16_t)((uint32_t)(int8_t)OBJECT(object)->timer << 2)) + ((uint8_t)vblank_count & 7u));
	OBJECT(object)->target = (OBJECT(object)->target & 0xFF00FFFFu) | ((effect_frame & 0xFFu) << 16u);
	OBJECT(object + 0x180u)->target = (OBJECT(object + 0x180u)->target & 0xFF00FFFFu) | ((effect_frame & 0xFFu) << 16u);
	OBJECT(object + 0x200u)->target = (OBJECT(object + 0x200u)->target & 0xFF00FFFFu) | ((effect_frame & 0xFFu) << 16u);
	OBJECT(object + 0x280u)->target = (OBJECT(object + 0x280u)->target & 0xFF00FFFFu) | ((effect_frame & 0xFFu) << 16u);
	fetch_x_offset_0_7 = effect_frame;
}

/* Counts down the object's wait and advances its step when it expires, then spawns the next child wave
   from the script index. */
void tick_object_timer_spawn_child(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
		OBJECT(object)->step++;
	spawn_child_wave_from_index(object, p_return_value, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
}

/* Updates the object's hit-stun timer, spawns a child wave batch, and toggles its facing direction. */
void update_stun_direction_spawn_child(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	update_hit_stun_timer(object);
	spawn_child_wave_from_index(object, p_return_value, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
	toggle_object_direction(object);
}

/* Counts down the timer in the next object's scroll_offset and sets x_speed to 0x480 when it expires;
   meanwhile it raises x_speed when x is below 0x168 and lowers it when x is above 0x1A8. */
void update_hit_stun_timer(uint32_t object)
{
	uint16_t scroll_offset = 0;

	if (OBJECT(object + 0x80u)->scroll_offset == 0u)
		return;
	scroll_offset = OBJECT(object + 0x80u)->scroll_offset;
	OBJECT(object + 0x80u)->scroll_offset = scroll_offset - 1u;
	if (scroll_offset == 1u)
	{
		OBJECT(object)->x_speed = 0x480;
		return;
	}
	if (X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_RIGHT(-0x28)))
	{
		OBJECT(object)->x_speed = 0x430;
		return;
	}
	if (X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_RIGHT(0x19)))
		return;
	OBJECT(object)->x_speed = 0x3D0;
}

/* Unused: Sets the object's field at offset 0x7C to 8 when its field at offset 0x54 is below 0x30, or to
   minus 8 when it is above 0x38, and leaves it alone in between. */
void nudge_object_y_speed_into_band(uint32_t object)
{
	if (OBJECT(object)->y < 0x30u)
	{
		OBJECT(object)->y_speed = 8;
		return;
	}
	if (OBJECT(object)->y <= 0x38u)
		return;
	OBJECT(object)->y_speed = -8;
}

/* Reads a child script index from the object, initialises a wave batch from the corresponding table, and
   advances the index. */
void spawn_child_wave_from_index(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint16_t script_index = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	if (OBJECT(object + 0x80u)->scroll_offset == 0u || group1_enemy_count != 0u)
		return;
	script_index = (uint16_t)(int8_t)OBJECT(object)->countdown_byte;
	script_index = (script_index & ~0xFFu) | TABLE8(child_wave_script_indexes, (uint32_t)(int16_t)script_index);
	if ((uint8_t)script_index == 0xFFu)
		return;
	table_address = TABLE32(child_script_table_04182a, (uint32_t)(int16_t)(script_index << 2));
	initialise_wave_batch(object, table_address, &ignored, p_y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data);
	*p_return_value = probe_x_0_7 & 0xFFu;
	OBJECT(script_arguments)->link = object;
	OBJECT(object)->countdown_byte++;
}

/* Resets the enemy's state, plays an explosion sound, and spawns a linked explosion object at the
   enemy's position. */
void enemy_spawn_explosion_child(uint32_t enemy)
{
	uint8_t colour_override = 0, sound_byte = 0;
	uint16_t y = 0;
	uint32_t object = 0;

	OBJECT(enemy)->parts = 3u;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
	OBJECT(enemy)->x_acceleration = -0x20;
	OBJECT(enemy)->animation = 0x20u;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->base_offset_x = 0;
	OBJECT(enemy + 0x80u)->base_offset_x = 0;
	OBJECT(enemy + 0x100u)->base_offset_x = 0;
	OBJECT(enemy)->colour_override = OBJECT(enemy + 0x80u)->colour_override;
	OBJECT(enemy)->step++;
	sound_byte = 0x13u;
	queue_or_play_sound(sound_byte, 0u);
	object = enemy + 0x180u;
	OBJECT(object)->kind = 0xFu;
	OBJECT(object)->parts = 3u;
	OBJECT(object)->animations = OBJECT(enemy)->animations;
	OBJECT(object)->action = 0x22u;
	OBJECT(object)->base_offset_x = 0;
	OBJECT(object + 0x80u)->base_offset_x = 0;
	OBJECT(object + 0x100u)->base_offset_x = 0;
	OBJECT(object)->status = OBJECT(enemy)->status;
	OBJECT(object)->script_position = OBJECT(enemy)->script_position;
	OBJECT(object)->speed = OBJECT(enemy)->speed;
	OBJECT(object)->x = OBJECT(enemy)->x;
	y = (uint16_t)(OBJECT(enemy)->y + 0x18u);
	OBJECT(object)->y = y;
	OBJECT(object)->action_time = y - 0x38u;
	OBJECT(object + 0x100u)->colour_override = OBJECT(enemy + 0x180u)->colour_override;
	colour_override = OBJECT(enemy + 0x100u)->colour_override;
	OBJECT(enemy + 0x100u)->colour_override = 0u;
	OBJECT(object)->colour_override = colour_override;
	OBJECT(object + 0x80u)->colour_override = colour_override;
	nearby_player = object;
}

/* Stops the enemy's horizontal movement (x_speed and x_acceleration cleared) once its x_speed has fallen
   below 0x20, and clears bit 7 of the flags of the part two slots on. */
void reset_enemy_if_timer_low(uint32_t enemy)
{
	if ((uint16_t)OBJECT(enemy)->x_speed < 0x20u)
	{
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy + 0x100u)->flags &= 0x7Fu;
	}
}

/* Dispatches the cart's arrival state machine by its current step, calling the appropriate handler for
   each phase of the arrival sequence. */
void dispatch_cart_arrival_state(uint32_t cart)
{
	switch (OBJECT(cart)->step)
	{
	case 0:
		start_cart_arrival(cart);
		return;
	case 1:
		update_cart_arrival(cart);
		return;
	case 2:
		handle_enemy_arrival_state(cart);
		return;
	case 3:
		cart_arrival_check();
		return;
	}
}

/* Starts the cart's arrival: sets animation 0x22, copies its speed into x_speed, launches it upward with
   y_speed 0x300 under a negative y_acceleration and advances the step. */
void start_cart_arrival(uint32_t cart)
{
	OBJECT(cart)->animation = 0x22u;
	OBJECT(cart)->animation_flags = 0u;
	OBJECT(cart)->x_speed = OBJECT(cart)->speed;
	OBJECT(cart)->y_speed = 0x300;
	OBJECT(cart)->y_acceleration = -0x40;
	OBJECT(cart)->step++;
}

/* Caps the cart's upward speed and, when it reaches the landing line in action_time, snaps it there,
   stops its vertical movement, starts slowing it horizontally, clears the animation-finished flag on its
   three parts and advances the step. */
void update_cart_arrival(uint32_t cart)
{
	uint16_t y_overshoot = 0;
	uint16_t action_time = 0, adjusted_y = 0;

	if (OBJECT(cart)->y_speed < -0x700)
	{
		OBJECT(cart)->y_speed = -0x700;
		OBJECT(cart)->y_acceleration = 0;
	}
	action_time = OBJECT(cart)->action_time;
	adjusted_y = OBJECT(cart)->y - 0x20u;
	y_overshoot = (uint16_t)(adjusted_y - action_time);
	if ((int16_t)adjusted_y <= (int16_t)action_time)
	{
		OBJECT(cart)->y += 0u - y_overshoot;
		OBJECT(cart)->x_acceleration = -0x10;
		OBJECT(cart)->y_acceleration = 0;
		OBJECT(cart)->y_speed = 0;
		OBJECT(cart)->animation_flags &= ~4u;
		OBJECT(cart + 0x80u)->animation_flags &= ~4u;
		OBJECT(cart + 0x100u)->animation_flags &= ~4u;
		OBJECT(cart + 0x80u)->colour_override = OBJECT(cart + 0x100u)->colour_override;
		OBJECT(cart)->step++;
	}
}

/* Waits while the cart's x_speed is still 0x10 or more; once it is lower, stops it, switches to
   animation 0x26, swaps the colour overrides of the cart and its parts and advances the step. */
void handle_enemy_arrival_state(uint32_t enemy)
{
	if ((uint16_t)OBJECT(enemy)->x_speed >= 0x10u)
	{
		cart_arrival_check();
		return;
	}
	OBJECT(enemy)->step++;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->animation = 0x26u;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy + 0x100u)->colour_override = OBJECT(enemy)->colour_override;
	OBJECT(enemy)->colour_override = OBJECT(enemy + 0x80u)->colour_override;
}

/* Does nothing: an empty handler used for the cart's last arrival step and while it is still slowing
   down. */
void cart_arrival_check(void)
{
}

/* Unused: Checks a map collision for the object, sets or clears the flip bit on its sprite flags based
   on a lookup table, and decrements the object's timer, zeroing its position when it reaches zero. */
void object_mirror_from_map_table_and_clear_on_timeout(uint16_t linked_index, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t sprite_flags, uint32_t object)
{
	uint8_t flip_bit_index = 0;
	uint32_t ignored = 0, sprite_flags_2 = 0;
	uint16_t countdown_timer = 0;

	sprite_flags = LINKED(sprite_flags, linked_index);
	fetch_x_offset_0_7 = sprite_flags;
	sprite_flags_2 = palettes_00fff0_ADDRESS;
	update_map_collision_animations(tile_number, object, &collision_tile, &y_distance, &sprite_flags, &sprite_flags_2, &ignored);
	sprite_flags = LINKED(sprite_flags, OBJECT(object)->action_time);
	flip_bit_index = (uint16_t)sprite_flags;
	sprite_flags = LINKED(sprite_flags, (uint16_t)sprite_flags >> 4);
	sprite_flags = LINKED(sprite_flags, (uint16_t)(sprite_flags << 1));
	sprite_flags = LINKED(sprite_flags, explosion_flicker_bit_pattern[(uint16_t)sprite_flags / 2u]);
	if ((sprite_flags & shl32(1u, (int)(flip_bit_index & 0xFu))) != 0u)
	{
		OBJECT(object)->flags |= 0x80u;
		OBJECT(object + 0x80u)->flags |= 0x80u;
	}
	else
	{
		OBJECT(object)->flags &= 0x7Fu;
		OBJECT(object + 0x80u)->flags &= 0x7Fu;
	}
	countdown_timer = OBJECT(object)->action_time;
	OBJECT(object)->action_time = countdown_timer - 1u;
	if (countdown_timer == 0u)
	{
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
		OBJECT(object)->sprite_control = 0u;
		OBJECT(object)->draw_order = 0u;
		OBJECT(object)->frame_extra = 0u;
	}
}

/* Starts the object's routine: selects its table (another one for kind 0x31), takes action_time_byte
   from a table by difficulty_rank, clears wait and advances substep. */
void init_explosion_object(uint32_t object)
{
	OBJECT(object)->table = explosion_object_part_record_ADDRESS;
	if (OBJECT(object)->kind == 0x31u)
		OBJECT(object)->table = explosion_object_kind_49_part_record_ADDRESS;
	OBJECT(object)->terrain_flags &= 0xFFu;
	OBJECT(object)->action_time_byte = TABLE8(explosion_action_time_by_rank, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
	OBJECT(object)->wait = 0u;
	OBJECT(object)->sub_step++;
}

/* Counts down the entity's delay timer and, when it expires and a flag bit is set, decrements the sprite
   frame timer and recomputes sprite speeds, advancing the frame counter. */
void tick_entity_delayed_sprite(uint32_t sprite_slot, uint32_t entity, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t object = 0;
	uint8_t wait = 0;

	if (OBJECT(entity)->wait != 0u)
	{
		wait = OBJECT(entity)->wait;
		OBJECT(entity)->wait = wait - 1u;
		if (wait != 1u)
			return;
	}
	if ((OBJECT(entity)->animation_flags & 4u) == 0u)
		return;
	OBJECT(entity)->action_time_byte--;
	update_nearest_player(entity, p_x_position, p_y_position, p_speed_flag, p_speed_x, p_speed_y, &sprite_slot, &object);
	if (OBJECT(object)->mode == 0u)
	{
		return;
	}
	OBJECT(entity)->sub_step++;
}

/* Updates the window group's facing, decrements its timers, checks if it is still in the window, and
   returns the computed angle and direction components. */
void update_window_group(uint32_t group_object, uint32_t *p_combined_angle, uint32_t *p_x_component)
{
	uint32_t ignored_2 = 0, inside_window = 0;
	uint8_t aim_angle = 0;
	uint32_t facing_table_pointer = 0, ignored = 0, window_object = 0;
	uint8_t action_time_byte = 0;

	window_object = group_object;
	get_nearest_player_object(window_object, &ignored, &facing_table_pointer, &ignored_2);
	compute_sprite_facing_from_offset(group_object, window_object, facing_table_pointer, p_combined_angle, p_x_component, &ignored);
	aim_angle = OBJECT(group_object)->aim_angle;
	if (aim_angle != OBJECT(group_object)->angle)
	{
		OBJECT(group_object)->angle = aim_angle;
		OBJECT(group_object + 0x80u)->angle = aim_angle;
		OBJECT(group_object + 0x100u)->angle = aim_angle;
		if (OBJECT(group_object)->kind == 0x31u)
			OBJECT(group_object + 0x180u)->angle = aim_angle;
		OBJECT(group_object)->animation = 0x19u;
		OBJECT(group_object)->animation_flags = 0u;
	}
	action_time_byte = OBJECT(group_object)->action_time_byte;
	OBJECT(group_object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte > 1u)
		OBJECT(group_object)->sub_step--;
	else
	{
		check_group_in_window(group_object, p_x_component, &ignored, &inside_window);
		if (inside_window == 0u)
			start_explosion_cleanup(group_object);
		else
			OBJECT(group_object)->sub_step++;
	}
}

/* When the object's animation has finished, advances substep and sets bit 0x10 of its script_flags. */
void advance_explosion_frame(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->sub_step++;
		OBJECT(object)->script_flags |= 0x10u;
	}
}

/* Reads and clears the object's script flags: flag 2 sends it to cleanup; flag 1 starts animation 0x1A
   and, if flag 0x10 was set too, restarts substep at 1 with a wait of 0x10 and a delay by
   difficulty_rank, otherwise advances substep. */
void start_explosion_state(uint32_t object)
{
	uint8_t saved_object_flags = 0, cleared_object_flags = 0, final_object_flags = 0;

	saved_object_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = saved_object_flags & ~2u;
	if ((saved_object_flags & 2u) != 0u)
	{
		start_explosion_cleanup(object);
		return;
	}
	cleared_object_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = cleared_object_flags & ~1u;
	if ((cleared_object_flags & 1u) == 0u)
		return;
	OBJECT(object)->animation = 0x1Au;
	OBJECT(object)->animation_flags = 0u;
	final_object_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = final_object_flags & 0xEFu;
	if ((final_object_flags & 0x10u) != 0u)
	{
		OBJECT(object)->sub_step = 1u;
		OBJECT(object)->wait = 0x10u;
		OBJECT(object)->action_time_byte = TABLE8(explosion_action_time_by_rank, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(object)->sub_step++;
}

/* When the object's animation has finished, jumps its substep to 6. */
void force_explosion_final_frame(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
		OBJECT(object)->sub_step = 6u;
}

/* Advances the object's step and resets its substep to 0. */
void start_explosion_cleanup(uint32_t object)
{
	OBJECT(object)->step++;
	OBJECT(object)->sub_step = 0u;
}

/* Checks the explosion object's map collision and animation, then dispatches cleanup, state handling, or
   direction restoration based on its sub-state. */
void update_explosion_entity(uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_direction, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(*p_x_position, y_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_direction, &ignored, p_target_slot);
		switch (OBJECT(object)->step)
		{
		case 0:
			finish_explosion_cleanup(object);
			break;
		case 1:
			dispatch_entity_state_handler(object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_direction);
			break;
		case 2:
			restore_explosion_direction(object);
			break;
		}
	}
}

/* Advances the step, resets substep, saves the angle in target_angle, sets angle 0x70 on the object's
   parts (four when the kind is 0x31) and starts animation 0x1B. */
void finish_explosion_cleanup(uint32_t object)
{
	uint8_t angle = 0;

	OBJECT(object)->step++;
	OBJECT(object)->sub_step = 0u;
	OBJECT(object)->target_angle = OBJECT(object)->angle;
	angle = 0x70u;
	OBJECT(object)->angle = 0x70u;
	OBJECT(object + 0x80u)->angle = 0x70u;
	OBJECT(object + 0x100u)->angle = 0x70u;
	if (OBJECT(object)->kind == 0x31u)
		OBJECT(object + 0x180u)->angle = angle;
	OBJECT(object)->animation = 0x1Bu;
	OBJECT(object)->animation_flags = 0u;
}

/* Reads the object's state byte and dispatches the matching handler for delayed sprite, explosion, or
   enemy direction updates. */
void dispatch_entity_state_handler(uint32_t object, uint32_t *p_direction, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_speed, uint32_t *p_y_direction)
{
	uint16_t state_shifted = 0;

	state_shifted = (uint16_t)((uint32_t)(int8_t)OBJECT(object)->sub_step << 2);
	switch (state_shifted)
	{
	case 4:
		tick_entity_delayed_sprite(state_shifted, object, p_direction, p_tile_number, p_collision_tile, p_y_speed, p_y_direction);
		break;
	case 12:
		advance_explosion_frame(object);
		break;
	case 20:
		force_explosion_final_frame(object);
		break;
	case 24:
		start_explosion_cleanup(object);
		break;
	case 0:
		init_boss_wanted_object(object);
		break;
	case 8:
		update_enemy_sprite_direction(object, p_y_speed, p_y_direction);
		break;
	case 16:
		start_explosion_variant(object);
		break;
	}
}

/* Sets action 0xC (0xD when a saved target_angle exists), resets the step to 0 and restores the saved
   target_angle as the angle of the object's parts. */
void restore_explosion_direction(uint32_t object)
{
	uint8_t angle = 0;
	uint8_t saved_angle = 0;

	OBJECT(object)->action = 0xCu;
	saved_angle = OBJECT(object)->target_angle;
	angle = saved_angle;
	if (saved_angle != 0u)
		OBJECT(object)->action = 0xDu;
	OBJECT(object)->step = 0u;
	OBJECT(object)->angle = angle;
	OBJECT(object + 0x80u)->angle = angle;
	OBJECT(object + 0x100u)->angle = angle;
	if (OBJECT(object)->kind == 0x31u)
		OBJECT(object + 0x180u)->angle = angle;
}

/* Starts the object's routine like init_explosion_object but with another table (and another one for
   kind 0x31): takes action_time_byte from a table by difficulty_rank, clears wait and advances substep. */
void init_boss_wanted_object(uint32_t object)
{
	OBJECT(object)->table = boss_wanted_object_part_record_ADDRESS;
	if (OBJECT(object)->kind == 0x31u)
		OBJECT(object)->table = boss_wanted_object_kind_49_part_record_ADDRESS;
	OBJECT(object)->terrain_flags &= 0xFFu;
	OBJECT(object)->action_time_byte = TABLE8(explosion_action_time_by_rank, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
	OBJECT(object)->wait = 0u;
	OBJECT(object)->sub_step++;
}

/* Updates the enemy's facing and explosion timers, checks the window region, and returns the computed
   angle and direction components. */
void update_enemy_sprite_direction(uint32_t object, uint32_t *p_combined_angle, uint32_t *p_x_component)
{
	uint32_t ignored_2 = 0, inside_window = 0;
	uint8_t aim_angle = 0;
	uint32_t ignored = 0, object_slot = 0, sprite_offset = 0;
	uint8_t action_time_byte = 0;

	object_slot = object;
	get_nearest_player_object(object_slot, &ignored, &sprite_offset, &ignored_2);
	compute_sprite_facing_from_offset(object, object_slot, sprite_offset, p_combined_angle, p_x_component, &ignored);
	aim_angle = OBJECT(object)->aim_angle;
	if (aim_angle != OBJECT(object)->angle)
	{
		OBJECT(object)->angle = aim_angle;
		OBJECT(object + 0x80u)->angle = aim_angle;
		OBJECT(object + 0x100u)->angle = aim_angle;
		if (OBJECT(object)->kind == 0x31u)
			OBJECT(object + 0x180u)->angle = aim_angle;
		OBJECT(object)->animation = 0x1Cu;
		OBJECT(object)->animation_flags = 0u;
	}
	action_time_byte = OBJECT(object)->action_time_byte;
	OBJECT(object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte > 1u)
		OBJECT(object)->sub_step--;
	else
	{
		check_group_in_window(object, p_x_component, &ignored, &inside_window);
		if (inside_window == 0u)
			start_explosion_cleanup(object);
		else
			OBJECT(object)->sub_step++;
	}
}

/* Same as start_explosion_state but starts animation 0x1D: flag 2 sends it to cleanup; flag 1 starts the
   animation and, if flag 0x10 was set too, restarts substep at 1 with a wait of 0x10, otherwise advances
   substep. */
void start_explosion_variant(uint32_t object)
{
	uint8_t saved_object_flags = 0, cleared_object_flags = 0, final_object_flags = 0;

	saved_object_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = saved_object_flags & ~2u;
	if ((saved_object_flags & 2u) != 0u)
	{
		start_explosion_cleanup(object);
		return;
	}
	cleared_object_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = cleared_object_flags & ~1u;
	if ((cleared_object_flags & 1u) == 0u)
		return;
	OBJECT(object)->animation = 0x1Du;
	OBJECT(object)->animation_flags = 0u;
	final_object_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = final_object_flags & 0xEFu;
	if ((final_object_flags & 0x10u) != 0u)
	{
		OBJECT(object)->sub_step = 1u;
		OBJECT(object)->wait = 0x10u;
		OBJECT(object)->action_time_byte = TABLE8(explosion_action_time_by_rank, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(object)->sub_step++;
}
