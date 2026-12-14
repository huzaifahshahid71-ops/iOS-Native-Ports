/**
 *    Name:        objects/groups.c
 *    Description: objects made of several parts and the groups that spawn them
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Configures a group spawn part by type, either loading its initial data from a table or aiming it at a
   target. */
void configure_group_spawn_part(uint16_t part_type, uint32_t part, uint32_t *p_count, uint32_t *p_speed, uint32_t *p_direction)
{
	switch (part_type)
	{
	case 0:
		init_group_spawn_parts(part, p_count, p_speed, p_direction);
		break;
	case 4:
		aim_group_part_at_target(part, p_speed, p_direction);
		break;
	}
}

/* Loads the group spawn parts data from a ROM table, sets the object's sprite state, and computes its
   initial direction and speed. */
void init_group_spawn_parts(uint32_t object, uint32_t *p_count, uint32_t *p_speed, uint32_t *p_direction)
{
	uint32_t data_pointer = 0, ignored = 0;

	OBJECT(object)->animations = el_greco_first_animation_ADDRESS;
	OBJECT(object)->animation = 9u;
	data_pointer = type_47_parts_ADDRESS;
	load_object_data_from_table(object, p_count, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x80u;
	OBJECT(object)->speed = 0x280u;
	set_sprite_direction_from_speed(object, p_speed, p_direction);
	OBJECT(object)->state++;
}

/* Looks up the target's sprite table and, when the target is farther than the part's box width in X or
   box height in Y, aims the part at it with the direction vector; when the target is inside both ranges
   it sets the flag at offset 0xD4 of the target and disables the part (flags and contact_mask cleared). */
void aim_group_part_at_target(uint32_t object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint32_t no_player = 0;
	uint8_t angle = 0;
	uint16_t box_width = 0;
	uint32_t ignored = 0, object_2 = 0, object_3 = 0;
	uint16_t box_x = 0, target_x_position = 0, box_y = 0, target_y_position = 0;

	object_2 = object;
	get_nearest_player_object(object_2, &ignored, &object_3, &no_player);
	if (no_player == 0u)
	{
		box_x = OBJECT(object)->box_x;
		target_x_position = OBJECT(object_3)->box_x;
		box_width = (uint16_t)(target_x_position - box_x);
		probe_tile_kind_0_15 = box_width;
		if (target_x_position < box_x)
		{
			box_width = (uint16_t)(0u - box_width);
			probe_tile_kind_0_15 = box_width;
		}
		if (OBJECT(object)->box_width < box_width)
		{
			aim_turret_at_object(object, object_2, object_3);
			OBJECT(object)->angle = OBJECT(object)->target_angle;
			angle = OBJECT(object_2)->angle;
			speed = OBJECT(object_2)->speed;
			ground_distance_0_7 = speed;
			*p_direction = set_sprite_direction_vector(angle, speed, object_2);
		}
		else
		{
			box_y = OBJECT(object)->box_y;
			target_y_position = OBJECT(object_3)->box_y;
			speed = (uint16_t)(target_y_position - box_y);
			ground_distance_0_7 = speed;
			if (target_y_position < box_y)
			{
				speed = (uint16_t)(0u - speed);
				ground_distance_0_7 = speed;
			}
			if (OBJECT(object)->box_height < speed)
			{
				aim_turret_at_object(object, object_2, object_3);
				OBJECT(object)->angle = OBJECT(object)->target_angle;
				angle = OBJECT(object_2)->angle;
				speed = OBJECT(object_2)->speed;
				ground_distance_0_7 = speed;
				*p_direction = set_sprite_direction_vector(angle, speed, object_2);
			}
			else
			{
				OBJECT(object_3 + 0x80u)->y_fixed = (OBJECT(object_3 + 0x80u)->y_fixed & 0xFFFFFFu) | 0x1000000u;
				OBJECT(object)->flags = 0u;
				OBJECT(object)->contact_mask = 0u;
			}
		}
	}
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Dispatches the spawn handler for the object's state, loading enemy data or doing nothing. */
uint32_t spawn_handler_dispatch(uint32_t count, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_48_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case load_object_data_ADDRESS:
		return load_object_data(object);
	case skip_group_action_step_ADDRESS:
		skip_group_action_step();
		return count;
	}
	unreachable();
}

/* Loads enemy data from a ROM table into the object array and increments the spawn counter, returning
   the number of enemies loaded. */
uint32_t load_object_data(uint32_t enemy)
{
	uint32_t data_pointer = 0, enemies_loaded = 0, ignored = 0;

	OBJECT(enemy)->animations = type_48_first_animation_ADDRESS;
	OBJECT(enemy)->state++;
	data_pointer = part_records_022f56_ADDRESS;
	load_object_data_from_table(enemy, &enemies_loaded, &ignored, &data_pointer);
	return enemies_loaded;
}

/* Empty function that performs no operations. */
void skip_group_action_step(void)
{
}

/* Dispatches a group part's action through a jump table indexed by a signed byte, calling either an
   empty handler or setting the spawn parts state. */
uint32_t dispatch_group_part_action(uint32_t unused_value, uint16_t action_index, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_49_states, 0x8u + (uint32_t)(int16_t)action_index);
	switch (jump_target)
	{
	case skip_group_action_step_ADDRESS:
		skip_group_action_step();
		return unused_value;
	case set_spawn_parts_state_ADDRESS:
		return set_spawn_parts_state(object);
	}
	unreachable();
}

/* Sets three state bytes of the object to nine and loads its enemy data. */
uint32_t set_spawn_parts_state(uint32_t object)
{
	OBJECT(object)->colour_override = 9u;
	OBJECT(object + 0x80u)->colour_override = 9u;
	OBJECT(object + 0x100u)->colour_override = 9u;
	return load_object_data(object);
}

/* Loads object data from the type-minus-30 table, sets its state fields, and stores the object as the
   current reference. */
uint32_t spawn_type_minus_30_object(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, object_id = 0;

	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	data_pointer = type_minus_30_parts_ADDRESS;
	load_object_data_from_table(object, &object_id, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 4u;
	OBJECT(object + 0x80u)->draw_order = 4u;
	OBJECT(object)->animation = 0xFu;
	shared_object = object;
	OBJECT(object)->state++;
	return object_id;
}

/* When the object's animation has finished, restarts it with animation 0xC and steps its state back by
   one. */
void clear_object_flag_and_step(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->animation = 0xCu;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->state--;
	}
}

/* Dispatches on the spawn type to either do nothing or spawn a type-four part object. */
uint32_t dispatch_spawn_type_four(uint32_t result, uint16_t spawn_type, uint32_t object)
{
	switch (spawn_type)
	{
	case 4:
		skip_spawn_type_step();
		return result;
	case 0:
		return spawn_part_object_type_four(object);
	}
	unreachable();
}

/* Dispatches on the spawn type to either do nothing or spawn a type-one part object. */
uint32_t dispatch_spawn_type_one(uint32_t result, uint16_t spawn_type, uint32_t object)
{
	switch (spawn_type)
	{
	case 4:
		skip_spawn_type_step();
		return result;
	case 0:
		return spawn_part_object_type_one(object);
	}
	unreachable();
}

/* Loads object data from the part records, sets draw_order 4 and animation 9 and advances the state. */
uint32_t spawn_part_object_type_four(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, object_id = 0;

	OBJECT(object)->draw_order = 4u;
	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	data_pointer = part_records_0264ca_ADDRESS;
	load_object_data_from_table(object, &object_id, &ignored, &data_pointer);
	OBJECT(object)->animation = 9u;
	OBJECT(object)->state++;
	return object_id;
}

/* Loads object data from the part records, sets draw_order 1 and animation 9 and advances the state. */
uint32_t spawn_part_object_type_one(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, object_id = 0;

	OBJECT(object)->draw_order = 1u;
	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	data_pointer = part_records_0264ca_ADDRESS;
	load_object_data_from_table(object, &object_id, &ignored, &data_pointer);
	OBJECT(object)->animation = 9u;
	OBJECT(object)->state++;
	return object_id;
}

/* Dispatches on the spawn type to either do nothing or spawn a type-two part object. */
uint32_t dispatch_spawn_type_two(uint32_t result, uint16_t spawn_type, uint32_t object)
{
	switch (spawn_type)
	{
	case 4:
		skip_spawn_type_step();
		return result;
	case 0:
		return spawn_part_object_type_two(object);
	}
	unreachable();
}

/* Loads object data from the part records, sets draw_order 2 and animation 0xB and advances the state. */
uint32_t spawn_part_object_type_two(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, object_return_code = 0;

	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	data_pointer = part_records_0264ca_ADDRESS;
	load_object_data_from_table(object, &object_return_code, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 2u;
	OBJECT(object)->animation = 0xBu;
	OBJECT(object)->state++;
	return object_return_code;
}

/* Dispatches to the handler for the object's current part state, loading parts, updating the destruction
   timer, or clearing the enemy slot. */
uint32_t dispatch_part_state(uint32_t passthrough_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_18_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case load_type_18_parts_ADDRESS:
		return load_type_18_parts(object);
	case update_object_destruction_timer_ADDRESS:
		update_object_destruction_timer(object);
		return passthrough_value;
	case keep_object_state_ADDRESS:
		keep_object_state();
		return passthrough_value;
	case clear_enemy_slot_if_flag_ADDRESS:
		clear_enemy_slot_if_flag(object);
		return passthrough_value;
	}
	unreachable();
}

/* Loads object data from the type minus 18 parts table and sets the object's animation and behaviour
   fields. */
uint32_t load_type_18_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, object_id = 0;

	OBJECT(object)->animations = common_type_minus_18_first_animation_ADDRESS;
	data_pointer = type_minus_18_parts_ADDRESS;
	load_object_data_from_table(object, &object_id, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x10u;
	OBJECT(object)->animation = 0xAu;
	OBJECT(object)->delay_byte = 3u;
	OBJECT(object)->state++;
	return object_id;
}

/* Counts down delay_byte: while it has not run out it clears the animation-finished flag on two parts,
   sets state 1, restores health from start_health and sets combat bit 0x40; on the last count it steps
   the state back and gives the object a downward y_acceleration instead. */
void update_object_destruction_timer(uint32_t object)
{
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(object)->delay_byte;
	OBJECT(object)->delay_byte = delay_byte - 1u;
	if (delay_byte == 1u)
	{
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object)->state--;
		OBJECT(object)->y_acceleration = -0x40;
		return;
	}
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object)->state = 1u;
	OBJECT(object)->health = OBJECT(object)->start_health;
	OBJECT(object)->combat |= 0x40u;
}

/* Does nothing to the object this frame, leaving its state exactly as it was. */
void keep_object_state(void)
{
}

/* Clears the enemy slot table when the object's byte at offset 0x16 has bit 2 set. */
void clear_enemy_slot_if_flag(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		clear_enemy_slot_table(object);
		return;
	}
}

/* Dispatches to the handler for variant A part states, either loading part records or leaving the object
   unchanged. */
uint32_t dispatch_variant_a_state(uint32_t passthrough_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_58_colour_10_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case load_part_records_variant_a_ADDRESS:
		return load_part_records_variant_a(object);
	case leave_object_alone_ADDRESS:
		leave_object_alone();
		return passthrough_value;
	}
	unreachable();
}

/* Sets the object's behaviour fields and loads object data from the part records table. */
uint32_t load_part_records_variant_a(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, loaded_data = 0;

	OBJECT(object)->colour_override = 0xAu;
	OBJECT(object + 0x80u)->colour_override = 0xAu;
	OBJECT(object + 0x100u)->colour_override = 0xAu;
	OBJECT(object)->animations = types_minus_58_minus_63_first_animation_ADDRESS;
	OBJECT(object)->state++;
	OBJECT(object + 0x80u)->action_time = 0x384u;
	OBJECT(object)->animation = 1u;
	data_pointer = part_records_028fde_ADDRESS;
	load_object_data_from_table(object, &loaded_data, &ignored, &data_pointer);
	return loaded_data;
}

/* Does nothing to the object this frame, leaving its state exactly as it was. */
void leave_object_alone(void)
{
}

/* Dispatches to the handler for variant B part states, either loading part records or leaving the object
   unchanged. */
uint32_t dispatch_variant_b_state(uint32_t passthrough_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_59_colour_11_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case leave_object_alone_ADDRESS:
		leave_object_alone();
		return passthrough_value;
	case load_part_records_variant_b_ADDRESS:
		return load_part_records_variant_b(object);
	}
	unreachable();
}

/* Sets the object's behaviour fields with a slightly different variant value and loads object data from
   the part records table. */
uint32_t load_part_records_variant_b(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, loaded_data = 0;

	OBJECT(object)->colour_override = 0xBu;
	OBJECT(object + 0x80u)->colour_override = 0xBu;
	OBJECT(object + 0x100u)->colour_override = 0xBu;
	OBJECT(object)->animations = types_minus_58_minus_63_first_animation_ADDRESS;
	OBJECT(object)->state++;
	OBJECT(object + 0x80u)->action_time = 0x384u;
	OBJECT(object)->animation = 1u;
	data_pointer = part_records_028fde_ADDRESS;
	load_object_data_from_table(object, &loaded_data, &ignored, &data_pointer);
	return loaded_data;
}

/* Decrements the object's direction counter and, when it reaches zero, flips the direction bit at offset
   0x402 to reverse the object's facing. */
void toggle_object_direction(uint32_t object)
{
	uint16_t delay = 0;
	uint16_t delay_2 = 0;

	delay_2 = OBJECT(object)->delay;
	OBJECT(object)->delay = delay_2 - 1u;
	if (delay_2 > 1u)
		return;
	OBJECT(object + 0x400u)->flags ^= 0x80u;
	delay = 0x80u;
	if ((OBJECT(object + 0x400u)->flags & 0x80u) == 0u)
		delay = 0xF0u;
	OBJECT(object)->delay = delay;
}

/* Steps the type 43 object through its state (explosion, wave spawn, reset, or spawner), then sets the
   hit-effect frame. */
void step_object_state(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	switch (OBJECT(object)->step)
	{
	case 0:
		trigger_type_43_explosion(object);
		break;
	case 1:
		spawn_wave_on_timer_expiry(object, p_return_value, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 2:
		reset_object_on_timer(object);
		break;
	case 3:
		spawn_child_wave_on_position(object, p_return_value, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 4:
		update_wave_spawner_entity(object, p_return_value, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	}
	set_hit_effect_frame(object);
}

/* Starts the type 43 object's sequence: sets wait to 0x60, advances the step, clears bit 7 of the flags
   of the part eight slots on and plays sound 0x4D. */
void trigger_type_43_explosion(uint32_t object)
{
	uint8_t sound_byte = 0;

	OBJECT(object)->wait = 0x60u;
	OBJECT(object)->step++;
	OBJECT(object + 0x400u)->flags &= 0x7Fu;
	sound_byte = 0x4Du;
	queue_or_play_sound(sound_byte, 0u);
}

/* Decrements a countdown timer on the object and when it reaches one, spawns a wave batch, advances the
   step counter, and resets the timer. */
void spawn_wave_on_timer_expiry(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait != 1u)
		return;
	OBJECT(object + 0x380u)->flags &= 0x77u;
	table_address = child_script_0419ee_ADDRESS;
	initialise_wave_batch(object, table_address, &ignored, p_y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data);
	*p_return_value = probe_x_0_7 & 0xFFu;
	OBJECT(script_arguments)->x_speed = OBJECT(object)->x_speed;
	OBJECT(object)->timer++;
	OBJECT(object)->wait = 0x20u;
	OBJECT(object)->step++;
}

/* Counts down wait; when it expires sets the object's speeds and accelerations, restarts animation 1,
   clears combat bit 0x10, advances the step and sets draw_order 0x10 on all eight of its parts. */
void reset_object_on_timer(uint32_t object)
{
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(object)->x_speed = 0x440;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->x_acceleration = -5;
		OBJECT(object)->y_acceleration = -8;
		OBJECT(object)->animation = 1u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->combat &= 0xEFu;
		OBJECT(object)->step++;
		OBJECT(object)->draw_order = 0x10u;
		OBJECT(object + 0x80u)->draw_order = 0x10u;
		OBJECT(object + 0x100u)->draw_order = 0x10u;
		OBJECT(object + 0x180u)->draw_order = 0x10u;
		OBJECT(object + 0x200u)->draw_order = 0x10u;
		OBJECT(object + 0x280u)->draw_order = 0x10u;
		OBJECT(object + 0x300u)->draw_order = 0x10u;
		OBJECT(object + 0x380u)->draw_order = 0x10u;
	}
}

/* When the object's y has risen to minus 0x30 or less, advances its step, stops its y_acceleration,
   spawns a child wave batch and starts a screen shake (shake_timer 0x30) unless one is already set. */
void spawn_child_wave_on_position(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	if ((int16_t)OBJECT(object)->y > -0x30)
		return;
	OBJECT(object)->step++;
	OBJECT(object)->y_acceleration = 0;
	table_address = type_20_children_script_ADDRESS;
	initialise_wave_batch(object, table_address, &ignored, p_y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data);
	*p_return_value = probe_x_0_7 & 0xFFu;
	if ((int8_t)shake_timer < 0)
	{
		return;
	}
	shake_timer = 0x30u;
	shake_phase = 1u;
}

/* Advances the wave spawner for an entity, passing its spawn data and wave data pointer through and
   writing back the low word of the spawn data. */
void update_wave_spawner_entity(uint32_t object, uint32_t *p_sub_state, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_pointer)
{
	advance_wave_spawner_direct(object, p_sub_state, p_spawn_data, p_speed_x, p_speed_y, p_speed_z, p_wave_data_pointer);
}

/* Runs the child spawner and, once the object's timer has counted up to 1 (one batch spawned), sets its
   action to 1 and its step to 0. */
void update_child_spawner_object(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	update_child_spawner_entity(object, p_return_value, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
	if (OBJECT(object)->timer == 1u)
	{
		OBJECT(object)->action = 1u;
		OBJECT(object)->step = 0u;
	}
}

/* Updates the child spawner entity's timer and flags, and when its condition is met initialises a new
   wave batch from the child script table. */
void update_child_spawner_entity(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, object_2 = 0, table_address = 0;

	object_2 = object + 0x300u;
	OBJECT(object_2)->target &= 0xFF00FFFFu;
	if ((OBJECT(object_2)->combat & 1u) != 0u)
		OBJECT(object_2)->target = (OBJECT(object_2)->target & 0xFF00FFFFu) | 0xFC0000u;
	process_entity_hit(object_2);
	if ((OBJECT(object_2)->flags & 8u) == 0u)
		return;
	OBJECT(object)->timer++;
	OBJECT(object_2)->flags &= 0x77u;
	OBJECT(object_2)->target &= 0xFF00FFFFu;
	table_address = child_script_0419e4_ADDRESS;
	initialise_wave_batch(object, table_address, &ignored, p_y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data);
	*p_return_value = probe_x_0_7 & 0xFFu;
	OBJECT(script_arguments)->x_speed = OBJECT(object)->x_speed;
}

/* Dispatches a type 19 object's state: sets it up on state 0, or assigns its colour from a table on
   state 4. */
uint32_t dispatch_type_19_handler(uint32_t result, uint16_t state, uint32_t object)
{
	switch (state)
	{
	case 0:
		return setup_type_19_object(object);
	case 4:
		set_object_color_from_table(object);
		return result;
	}
	unreachable();
}

/* Sets up a type 19 object: loads its parts, sets draw_order 0x20 and gives it negative x and y
   accelerations. */
uint32_t setup_type_19_object(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, object_id = 0;

	OBJECT(object)->animations = type_18_first_animation_ADDRESS;
	data_pointer = type_18_parts_ADDRESS;
	load_object_data_from_table(object, &object_id, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x20u;
	OBJECT(object)->state++;
	OBJECT(object)->x_acceleration = -0xC;
	OBJECT(object)->y_acceleration = -6;
	return object_id;
}

/* Looks up a color value from a table indexed by a global counter and stores it into the object's color
   field at offset 0x5D. */
void set_object_color_from_table(uint32_t object)
{
	uint8_t color_byte = 0;

	color_byte = object_color_cycle_values[(uint8_t)vblank_count & 7u];
	OBJECT(object)->target = (OBJECT(object)->target & 0xFF00FFFFu) | ((color_byte & 0xFFu) << 16u);
	fetch_x_offset_0_7 = color_byte;
}

/* Dispatches a type 20 object's state: sets it up on state 0, clamps its position bounds on state 4, or
   does nothing on state 8. */
uint32_t dispatch_type_20_handler(uint32_t result, uint16_t state, uint32_t object)
{
	switch (state)
	{
	case 0:
		return setup_type_20_object(object);
	case 4:
		clamp_dispatch_vertical_bounds(object);
		return result;
	case 8:
		skip_type_20_handler();
		return result;
	}
	unreachable();
}

/* Sets up a type 20 object: loads its parts, sets draw_order 8, x_speed 0x380 and a negative
   y_acceleration. */
uint32_t setup_type_20_object(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, loaded_object = 0;

	OBJECT(object)->animations = type_21_first_animation_ADDRESS;
	data_pointer = type_21_parts_ADDRESS;
	load_object_data_from_table(object, &loaded_object, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 8u;
	OBJECT(object)->state++;
	OBJECT(object)->x_speed = 0x380;
	OBJECT(object)->y_acceleration = -0x20;
	return loaded_object;
}

/* Caps the object's upward y_speed at minus 0x700; when its y falls below 0x48 it sets y to 0x48, stops
   all its movement, sets combat bit 0x10 and the animation-finished flag and advances the state. */
void clamp_dispatch_vertical_bounds(uint32_t object)
{
	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if ((int16_t)OBJECT(object)->y < 0x48)
	{
		OBJECT(object)->y = 0x48u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->combat |= 0x10u;
		OBJECT(object)->animation_flags |= 4u;
		OBJECT(object)->state++;
	}
}

/* Empty function that performs no operations; likely a stub or placeholder for a state handler. */
void skip_type_20_handler(void)
{
}

/* Dispatches one script step for a type 41 object, running spawn, timer, countdown, ground check, or
   speed stop, then checks the group bounds. */
void dispatch_type_41_script_step(uint16_t script_step, uint32_t object, uint32_t *p_result, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t bounds = 0;

	switch (script_step)
	{
	case 0:
		*p_collision_tile = spawn_part_group(object);
		break;
	case 4:
		wait_or_advance_object_timer(object);
		break;
	case 8:
		countdown_object_timer_and_stop(object);
		break;
	case 12:
		check_object_ground_and_spawn(object, p_result, p_collision_tile, p_y_distance, p_x_position, p_target_slot);
		break;
	case 16:
		countdown_timer_and_stop_speed(object);
		break;
	}
	bounds = type_41_bounds_box_ADDRESS;
	check_group_bounds(object, bounds);
}

/* Spawns a part group: loads its parts and offsets its y by a value from a table indexed by a running
   spawn index, which is also stored in its timer. */
uint32_t spawn_part_group(uint32_t object)
{
	uint16_t timer = 0;
	uint32_t data_pointer = 0, ignored = 0, spawn_data = 0;

	OBJECT(object)->state++;
	OBJECT(object)->draw_order = 0x20u;
	OBJECT(object)->animations = type_54_first_animation_ADDRESS;
	timer = part_spawn_index;
	part_spawn_index++;
	OBJECT(object)->timer = timer;
	OBJECT(object)->y += (int8_t)part_group_y_offsets[timer];
	data_pointer = type_54_parts_ADDRESS;
	load_object_data_from_table(object, &spawn_data, &ignored, &data_pointer);
	return spawn_data;
}

/* Waits for the release latch, which is set when the object's timer is 0 and layer_a_progress has
   reached 0x6D8; then loads the timer from a table by its old value and advances the state. */
void wait_or_advance_object_timer(uint32_t object)
{
	if (OBJECT(object)->timer == 0u && layer_a_progress >= 0x6D8u)
		part_release_latch = 1u;
	if (part_release_latch != 0u)
	{
		OBJECT(object)->timer = part_release_timer_reload_values[OBJECT(object)->timer];
		OBJECT(object)->state++;
		return;
	}
}

/* Counts down the object's timer; when it expires clears combat bits 0x10 and 0x20, sets attack 1,
   clears the animation-finished flag, gives it a downward y_acceleration and advances the state. */
void countdown_object_timer_and_stop(uint32_t object)
{
	uint8_t timer = 0;

	timer = OBJECT(object)->timer;
	OBJECT(object)->timer = timer - 1u;
	if (timer == 1u)
	{
		OBJECT(object)->combat &= 0xCFu;
		OBJECT(object)->attack = 1u;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object)->y_acceleration = -0x40;
		OBJECT(object)->state++;
	}
}

/* Checks sprite and ground collision for the object, adjusts its vertical position on landing, and
   initialises a wave batch when a valid surface is found. */
void check_object_ground_and_spawn(uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t ground_found = 0, ignored_4 = 0;
	uint16_t collision_x_offset = 0, collision_y_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0, y_position = 0;
	uint16_t stack = 0;

	collision_x_offset = 0u;
	collision_y_offset = 0xFFE0u;
	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	*p_x_position = (*p_x_position & ~0xFFFFu) | collision_x_offset;
	fetch_x_offset_0_7 = *p_x_position;
	y_position = collision_y_offset;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_x_position, &y_position, p_target_slot, &ground_found, &ignored_4);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 >= 8u)
		probe_y_0_15 = collision_y_offset;
	else if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		stack = *p_y_distance;
		*p_x_position = (*p_x_position & ~0xFFFFu) | collision_x_offset;
		fetch_x_offset_0_7 = *p_x_position;
		y_position = (uint16_t)(collision_y_offset - 8u);
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_x_position, &y_position, p_target_slot, &ground_found, &ignored_4);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
		{
			*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
			ground_distance_0_7 = *p_y_distance;
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_y_distance;
			OBJECT(object)->y_speed = -0x100;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->timer = 0x10u;
			OBJECT(object)->state++;
			table_address = child_script_04255c_ADDRESS;
			initialise_wave_batch(object, table_address, &ignored, &tile_number, p_collision_tile, p_y_distance, p_x_position, &ignored_2, &ignored_3, p_target_slot);
			probe_y_0_15 = collision_y_offset;
		}
		else
		{
			*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
			ground_distance_0_7 = *p_y_distance;
			probe_y_0_15 = collision_y_offset;
		}
	}
	else
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->y_speed = -0x100;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->timer = 0x10u;
		OBJECT(object)->state++;
		table_address = child_script_04255c_ADDRESS;
		initialise_wave_batch(object, table_address, &ignored, &tile_number, p_collision_tile, p_y_distance, p_x_position, &ignored_2, &ignored_3, p_target_slot);
		probe_y_0_15 = collision_y_offset;
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Counts down the object's timer; when it expires clears its flags and contact_mask, disabling it. */
void countdown_timer_and_stop_speed(uint32_t object)
{
	uint8_t timer = 0;

	timer = OBJECT(object)->timer;
	OBJECT(object)->timer = timer - 1u;
	if (timer == 1u)
	{
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
	}
}

/* Updates a simple part group, spawning it on entry and stopping its speed when the state flag is set,
   then checks the group bounds. */
uint32_t update_simple_part_group(uint32_t speed, uint16_t state, uint32_t group)
{
	uint32_t bounds = 0;

	switch (state)
	{
	case 0:
		speed = spawn_part_group_40(group);
		break;
	case 4:
		stop_speed_if_flag_set(group);
		break;
	}
	bounds = simple_part_group_bounds_box_ADDRESS;
	check_group_bounds(group, bounds);
	return speed;
}

/* Spawns a part group: sets draw_order 0x40 and its animation table, loads its parts from the fixed
   part-records table and advances the state. */
uint32_t spawn_part_group_40(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, loaded_data = 0;

	OBJECT(object)->state++;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->animations = type_55_first_animation_ADDRESS;
	data_pointer = part_records_0425ae_ADDRESS;
	load_object_data_from_table(object, &loaded_data, &ignored, &data_pointer);
	return loaded_data;
}

/* When the object's animation has finished, clears its flags and contact_mask, disabling it. */
void stop_speed_if_flag_set(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
	}
}

/* Runs one step of a group's script (spawn, idle, movement, timer or action sound), copies position
   fields, and clears the group when it leaves the bounds. */
uint32_t run_group_script_step(uint32_t result, uint16_t script_step, uint32_t group)
{
	uint32_t bounds = 0;

	switch (script_step)
	{
	case 0:
		result = spawn_part_group_470(group);
		break;
	case 4:
		store_player_carrier_object(group);
		break;
	case 8:
		match_type_and_stop_movement(group);
		break;
	case 12:
		set_object_frame_timer(group);
		break;
	case 16:
		play_action_sound_and_clear_motion(group);
		break;
	}
	OBJECT(group)->counter = 0u;
	OBJECT(group)->link = (OBJECT(group)->link & 0xFFFFu) | ((OBJECT(group)->x_speed & 0xFFFFu) << 16u);
	OBJECT(group)->link = (OBJECT(group)->link & 0xFFFF0000u) | (OBJECT(group)->y_speed & 0xFFFFu);
	bounds = script_group_bounds_box_ADDRESS;
	check_group_bounds(group, bounds);
	return result;
}

/* Spawns a part group, loading its parts from the fixed part-records table. */
uint32_t spawn_part_group_470(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, loaded_data_count = 0;

	OBJECT(object)->state++;
	OBJECT(object)->animations = types_56_57_first_animation_ADDRESS;
	data_pointer = types_56_57_parts_ADDRESS;
	load_object_data_from_table(object, &loaded_data_count, &ignored, &data_pointer);
	return loaded_data_count;
}

/* When a global frame threshold is reached, stores the object pointer in a global and advances the
   object's animation timer frame. */
void store_player_carrier_object(uint32_t object)
{
	if (layer_a_progress >= 0x9C0u)
	{
		player_carrier_object = object;
		OBJECT(object)->state++;
	}
}

/* When the object's counter equals player_count, sets stage_target_matched, clears the
   animation-finished flag on the object and the part two slots on, advances the state and sets y_speed
   to minus 0x80. */
void match_type_and_stop_movement(uint32_t object)
{
	if (OBJECT(object)->counter == player_count)
	{
		stage_target_matched = 1u;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x100u)->animation_flags &= ~4u;
		OBJECT(object)->state++;
		OBJECT(object)->y_speed = -0x80;
	}
}

/* Advances the state and sets the object's x_speed to 0x80. */
void set_object_frame_timer(uint32_t object)
{
	OBJECT(object)->state++;
	OBJECT(object)->x_speed = 0x80;
}

/* Plays sound 0x56 every 64 frames and, once layer_a_progress reaches 4096, zeroes the object's x_speed
   and y_speed. */
void play_action_sound_and_clear_motion(uint32_t object)
{
	uint8_t sound_byte = 0;

	if ((vblank_count & 0x3Fu) == 0u)
	{
		sound_byte = 0x56u;
		queue_or_play_sound(sound_byte, 0u);
	}
	if (layer_a_progress >= 0x1000u)
	{
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_speed = 0;
	}
}

/* Updates an animated part group through its state, spawning it, running frame timers and clearing
   animation counters, then copies position fields and checks the group bounds. */
uint32_t update_animated_part_group(uint32_t speed, uint16_t state, uint32_t group)
{
	uint32_t bounds = 0;

	switch (state)
	{
	case 0:
		speed = spawn_flagged_part_group(group);
		break;
	case 4:
		count_down_frame_timer(group);
		break;
	case 8:
		set_frame_timer_two(group);
		break;
	case 12:
		count_down_timer_above_threshold(group);
		break;
	case 16:
		reset_frame_timer(group);
		break;
	case 20:
		clear_animation_timers(group);
		break;
	}
	OBJECT(group)->counter = 0u;
	OBJECT(group)->link = (OBJECT(group)->link & 0xFFFFu) | ((OBJECT(group)->x_speed & 0xFFFFu) << 16u);
	OBJECT(group)->link = (OBJECT(group)->link & 0xFFFF0000u) | (OBJECT(group)->y_speed & 0xFFFFu);
	bounds = script_group_bounds_box_ADDRESS;
	check_group_bounds(group, bounds);
	return speed;
}

/* Spawns a part group: sets its animation table, animation 1 and timer 3, loads its parts from the
   part-records table and advances the state. */
uint32_t spawn_flagged_part_group(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, spawned_object = 0;

	OBJECT(object)->state++;
	OBJECT(object)->animations = types_56_57_first_animation_ADDRESS;
	OBJECT(object)->animation = 1u;
	OBJECT(object)->timer = 3u;
	data_pointer = types_56_57_parts_ADDRESS;
	load_object_data_from_table(object, &spawned_object, &ignored, &data_pointer);
	return spawned_object;
}

/* Counts down the object's timer; when it expires advances the state and sets y_speed to minus 0x100. */
void count_down_frame_timer(uint32_t object)
{
	uint8_t timer = 0;

	timer = OBJECT(object)->timer;
	OBJECT(object)->timer = timer - 1u;
	if (timer == 1u)
	{
		OBJECT(object)->state++;
		OBJECT(object)->y_speed = -0x100;
	}
}

/* Advances the state, sets the object's timer to 2 and its x_speed to 0x100. */
void set_frame_timer_two(uint32_t object)
{
	OBJECT(object)->state++;
	OBJECT(object)->timer = 2u;
	OBJECT(object)->x_speed = 0x100;
}

/* While the object's y_fixed is at or below a limit, counts down its timer; when it expires advances the
   state and sets y_speed to minus 0x80. */
void count_down_timer_above_threshold(uint32_t object)
{
	uint8_t timer = 0;

	if (OBJECT(object)->y_fixed <= 0xB00000u)
	{
		timer = OBJECT(object)->timer;
		OBJECT(object)->timer = timer - 1u;
		if (timer == 1u)
		{
			OBJECT(object)->state++;
			OBJECT(object)->y_speed = -0x80;
		}
	}
}

/* Advances the state and sets the object's x_speed to 0x80. */
void reset_frame_timer(uint32_t object)
{
	OBJECT(object)->state++;
	OBJECT(object)->x_speed = 0x80;
}

/* Zeroes the object's x_speed and y_speed once layer_a_progress reaches 4096. */
void clear_animation_timers(uint32_t object)
{
	if (layer_a_progress >= 0x1000u)
	{
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_speed = 0;
	}
}

/* Processes one phase of a group object, initialising its segments, resetting or activating it, spawning
   wave batches, and clearing its position fields. */
void process_group_object_step(uint16_t step_code, uint32_t object, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	switch (step_code)
	{
	case 0:
		*p_speed_x = init_three_segment_object(object);
		break;
	case 4:
		clear_group_object_state();
		break;
	case 8:
		reset_object_if_inactive(object);
		break;
	case 12:
		reset_or_activate_object(object);
		break;
	case 16:
		process_group_wave_batch(object, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	}
	OBJECT(object)->link &= 0xFFFF0000u;
	OBJECT(object)->link &= 0xFFFFu;
}

/* Starts a three-part object: advances the state, sets draw_order 0x20 and angle 0xA0 on all three parts
   and loads their data from the part-records table. */
uint32_t init_three_segment_object(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, loaded_part_count = 0;

	OBJECT(object)->state++;
	OBJECT(object)->draw_order = 0x20u;
	OBJECT(object + 0x80u)->draw_order = 0x20u;
	OBJECT(object + 0x100u)->draw_order = 0x20u;
	OBJECT(object)->angle = 0xA0u;
	OBJECT(object + 0x80u)->angle = 0xA0u;
	OBJECT(object + 0x100u)->angle = 0xA0u;
	OBJECT(object)->animations = type_59_first_animation_ADDRESS;
	data_pointer = part_records_0427ee_ADDRESS;
	load_object_data_from_table(object, &loaded_part_count, &ignored, &data_pointer);
	return loaded_part_count;
}

/* Does nothing to the object's state. */
void clear_group_object_state(void)
{
}

/* Resets the object's state if it is marked inactive. */
void reset_object_if_inactive(uint32_t object)
{
	if (OBJECT(object)->link == 0u)
	{
		clear_object_state_flags(object);
		return;
	}
}

/* Resets an object's state by clearing its flags, setting animation values, and zeroing its counters. */
void clear_object_state_flags(uint32_t object)
{
	OBJECT(object)->delay_byte = 0u;
	OBJECT(object)->combat |= 0x30u;
	OBJECT(object)->angle = 0xA0u;
	OBJECT(object + 0x80u)->angle = 0xA0u;
	OBJECT(object + 0x100u)->angle = 0xA0u;
	OBJECT(object)->animation = 0u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->state = 1u;
}

/* Resets the object when it has no link; otherwise sets its countdown_byte to 4 and advances the state. */
void reset_or_activate_object(uint32_t object)
{
	if (OBJECT(object)->link == 0u)
	{
		clear_object_state_flags(object);
		return;
	}
	OBJECT(object)->countdown_byte = 4u;
	OBJECT(object)->state++;
}

/* Resets the group if it has no link; otherwise, once countdown_byte has run out, picks a child script
   by the group's angle and initialises a wave batch, and if one started passes it the delay_byte and
   angle and sets the group to state 2 with animation 1. */
void process_group_wave_batch(uint32_t group, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;
	uint8_t countdown_byte = 0;

	if (OBJECT(group)->link == 0u)
	{
		clear_object_state_flags(group);
		return;
	}
	if (OBJECT(group)->countdown_byte != 0u)
	{
		countdown_byte = OBJECT(group)->countdown_byte;
		OBJECT(group)->countdown_byte = countdown_byte - 1u;
		if (countdown_byte != 1u)
		{
			return;
		}
	}
	table_address = child_script_table_0428a8[(uint8_t)(OBJECT(group)->angle + 8u) >> 4];
	initialise_wave_batch(group, table_address, &ignored, p_y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data);
	if ((probe_x_0_7 & 0xFFu) == 0u)
	{
		return;
	}
	OBJECT(script_arguments)->combat_detail = OBJECT(group)->delay_byte & 0xFu;
	OBJECT(script_arguments)->angle = OBJECT(group)->angle;
	OBJECT(group)->state = 2u;
	OBJECT(group)->animation = 1u;
	OBJECT(group)->animation_flags = 0u;
}
