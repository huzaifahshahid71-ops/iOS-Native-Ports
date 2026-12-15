/**
 *    Name:        enemies/groups.c
 *    Description: the outlaws that come in groups and the parts of a group
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Dispatches the group part's state for the fourth part type, spawning the part or advancing its hurt
   and countdown timers. */
void dispatch_group_part_four_states(uint32_t tile_number, uint32_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(group_part_four_states, 0x10u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_four_ADDRESS:
		spawn_group_part_four(tile_number, object, p_collision_tile, p_speed, p_target_slot, p_target_slot_out);
		break;
	case advance_hurt_with_delay_check_ADDRESS:
		advance_hurt_with_delay_check(object);
		break;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		break;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		break;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		break;
	case advance_hurt_or_clear_slot_ADDRESS:
		advance_hurt_or_clear_slot(state, object);
		break;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		break;
	case decrement_countdown_or_clear_slot_ADDRESS:
		decrement_countdown_or_clear_slot(state, object);
		break;
	}
}

/* Dispatches the group part's state for the fifth part type, spawning the part or advancing its hurt and
   countdown timers. */
void dispatch_group_part_five_states(uint32_t tile_number, uint32_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(group_part_five_states, 0x10u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_five_ADDRESS:
		spawn_group_part_five(tile_number, object, p_collision_tile, p_speed, p_target_slot, p_target_slot_out);
		break;
	case advance_hurt_with_delay_check_ADDRESS:
		advance_hurt_with_delay_check(object);
		break;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		break;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		break;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		break;
	case advance_hurt_or_clear_slot_ADDRESS:
		advance_hurt_or_clear_slot(state, object);
		break;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		break;
	case decrement_countdown_or_clear_slot_ADDRESS:
		decrement_countdown_or_clear_slot(state, object);
		break;
	}
}

/* Dispatches the group part state, checks sprite collision, and when tile type ten is hit, offsets the
   object's sprite position. */
void update_group_part_sprite_collision(uint32_t tile_number, uint32_t y_position, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_slot)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint32_t ignored = 0;

	dispatch_group_part_type_b_state(tile_number, object, p_collision_tile, p_y_distance, p_target_slot, &y_position, &ignored);
	probe_y_0_15 = 0xFFEFu;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_target_slot, &y_position, p_output_slot, &ground_found, &ignored_2);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found && (uint8_t)probe_tile_kind_0_15 == 0xAu)
	{
		OBJECT(object)->x = (uint16_t)(mem_read16(*p_output_slot + 0x50u) + 0x18u) + ((uint32_t)(int16_t)mem_read16(*p_output_slot + 0x40u) << 8);
		OBJECT(object)->y = (uint16_t)(mem_read16(*p_output_slot + 0x54u) - 0x10u) + ((uint32_t)(int16_t)mem_read16(*p_output_slot + 0x42u) << 8);
	}
}

/* Dispatches on the object's state through the type C handler table: spawn the part, advance its hurt
   with a delay, zero its speeds, advance its hurt or clear its slot, tick the damage flash or count down
   and clear its slot. */
void dispatch_group_part_c_states(uint32_t tile_number, uint32_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(group_part_c_states, 0x10u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_type_c_ADDRESS:
		spawn_group_part_type_c(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case advance_hurt_with_delay_check_ADDRESS:
		advance_hurt_with_delay_check(object);
		break;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		break;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		break;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		break;
	case advance_hurt_or_clear_slot_ADDRESS:
		advance_hurt_or_clear_slot(state, object);
		break;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		break;
	case decrement_countdown_or_clear_slot_ADDRESS:
		decrement_countdown_or_clear_slot(state, object);
		break;
	}
}

/* Dispatches on the object's state through the type D handler table: spawn the part, advance its hurt
   with a delay, zero its speeds, advance its hurt or clear its slot, tick the damage flash or count down
   and clear its slot. */
void dispatch_group_part_d_states(uint32_t tile_number, uint32_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(group_part_d_states, 0x10u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_type_d_ADDRESS:
		spawn_group_part_type_d(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case advance_hurt_with_delay_check_ADDRESS:
		advance_hurt_with_delay_check(object);
		break;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		break;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		break;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		break;
	case advance_hurt_or_clear_slot_ADDRESS:
		advance_hurt_or_clear_slot(state, object);
		break;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		break;
	case decrement_countdown_or_clear_slot_ADDRESS:
		decrement_countdown_or_clear_slot(state, object);
		break;
	}
}

/* Dispatches on the object's state through the type E handler table: spawn the part, update its hurt,
   zero its speeds, update its hurt or clear its slot, tick the damage flash or count down and clear its
   slot. */
void dispatch_group_part_e_states(uint32_t tile_number, uint32_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(group_part_e_states, 0x10u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_type_e_ADDRESS:
		spawn_group_part_type_e(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case update_group_part_hurt_ADDRESS:
		update_group_part_hurt(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		return;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		return;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		return;
	case update_group_part_hurt_or_clear_ADDRESS:
		update_group_part_hurt_or_clear(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		return;
	case decrement_countdown_or_clear_slot_ADDRESS:
		decrement_countdown_or_clear_slot(state, object);
		return;
	}
}

/* Dispatches on the object's state through the type F handler table: spawn the part, update its hurt,
   zero its speeds, update its hurt or clear its slot, tick the damage flash or count down and clear its
   slot. */
void dispatch_group_part_type_f_state(uint32_t tile_number, uint32_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(group_part_f_states, 0x10u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_type_f_ADDRESS:
		spawn_group_part_type_f(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case update_group_part_hurt_ADDRESS:
		update_group_part_hurt(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		return;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		return;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		return;
	case update_group_part_hurt_or_clear_ADDRESS:
		update_group_part_hurt_or_clear(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		return;
	case decrement_countdown_or_clear_slot_ADDRESS:
		decrement_countdown_or_clear_slot(state, object);
		return;
	}
}

/* Dispatches on the object's state through the second type E handler table: spawn the part with a
   direction, update its hurt, zero its speeds, update its hurt or clear its slot, tick the damage flash
   or count down and clear its slot. */
void dispatch_group_part_type_e_state(uint32_t tile_number, uint32_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(group_part_e_directional_states, 0x10u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_type_e_dir_ADDRESS:
		spawn_group_part_type_e_dir(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case update_group_part_hurt_ADDRESS:
		update_group_part_hurt(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		return;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		return;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		return;
	case update_group_part_hurt_or_clear_ADDRESS:
		update_group_part_hurt_or_clear(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		return;
	case decrement_countdown_or_clear_slot_ADDRESS:
		decrement_countdown_or_clear_slot(state, object);
		return;
	}
}

/* Dispatches on the object's state through the directional handler table: spawn the part with a
   direction, update its hurt, zero its speeds, update its hurt or clear its slot, tick the damage flash
   or count down and clear its slot. */
void dispatch_group_part_directional_state(uint32_t tile_number, uint32_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(group_part_f_directional_states, 0x10u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_directional_ADDRESS:
		spawn_group_part_directional(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case update_group_part_hurt_ADDRESS:
		update_group_part_hurt(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		return;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		return;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		return;
	case update_group_part_hurt_or_clear_ADDRESS:
		update_group_part_hurt_or_clear(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		return;
	case decrement_countdown_or_clear_slot_ADDRESS:
		decrement_countdown_or_clear_slot(state, object);
		return;
	}
}

/* Dispatches on the object's state through the type B handler table: spawn the part, advance its hurt
   with a delay, zero its speeds, advance its hurt or clear its slot, tick the damage flash or count down
   and clear its slot. */
void dispatch_group_part_type_b_state(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_return_value, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(group_part_b_states, 0x10u + (uint32_t)(int16_t)*p_return_value);
	switch (jump_target)
	{
	case spawn_group_part_type_b_ADDRESS:
		spawn_group_part_type_b(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_return_value, p_target_slot);
		break;
	case advance_hurt_with_delay_check_ADDRESS:
		advance_hurt_with_delay_check(object);
		break;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		break;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		break;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		break;
	case advance_hurt_or_clear_slot_ADDRESS:
		*p_return_value = advance_hurt_or_clear_slot(*p_return_value, object);
		break;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		break;
	case decrement_countdown_or_clear_slot_ADDRESS:
		*p_return_value = decrement_countdown_or_clear_slot(*p_return_value, object);
		break;
	}
}

/* Marks the enemy as group part four (link byte 0xE, colour override 0x54) and spawns it from the shared
   part records table with collision. */
void spawn_group_part_four(uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t data_table = 0, ignored = 0;

	OBJECT(enemy)->link = (OBJECT(enemy)->link & 0xFFFFFF00u) | 0xEu;
	OBJECT(enemy)->colour_override = 0x54u;
	data_table = common_parts_type_minus_1_ADDRESS;
	spawn_group_part_with_collision(tile_number, enemy, data_table, p_collision_tile, p_speed, p_target_slot, &ignored, p_target_slot_out);
}

/* Marks the enemy as group part five (link byte 0xF, colour override 0x55) and spawns it from the shared
   part records table with collision. */
void spawn_group_part_five(uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t data_table = 0, ignored = 0;

	OBJECT(enemy)->link = (OBJECT(enemy)->link & 0xFFFFFF00u) | 0xFu;
	OBJECT(enemy)->colour_override = 0x55u;
	data_table = common_parts_type_minus_1_ADDRESS;
	spawn_group_part_with_collision(tile_number, enemy, data_table, p_collision_tile, p_speed, p_target_slot, &ignored, p_target_slot_out);
}

/* Marks the object as group part C (link byte 0xC, colour override 0x52) and spawns it from the shared
   part records table with collision. */
void spawn_group_part_type_c(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_table = 0, ignored = 0;

	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFF00u) | 0xCu;
	OBJECT(object)->colour_override = 0x52u;
	data_table = common_parts_type_minus_1_ADDRESS;
	spawn_group_part_with_collision(tile_number, object, data_table, p_collision_tile, p_y_distance, p_y_position, &ignored, p_target_slot);
}

/* Marks the object as group part D (link byte 0xD, colour override 0x54) and spawns it from the shared
   part records table with collision. */
void spawn_group_part_type_d(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_table = 0, ignored = 0;

	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFF00u) | 0xDu;
	OBJECT(object)->colour_override = 0x54u;
	data_table = common_parts_type_minus_1_ADDRESS;
	spawn_group_part_with_collision(tile_number, object, data_table, p_collision_tile, p_y_distance, p_y_position, &ignored, p_target_slot);
}

/* Marks the object as group part B (link byte 0xB, colour override 0x54) and spawns it from the shared
   part records table with collision and sprite flags. */
void spawn_group_part_type_b(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_sprite_flags, uint32_t *p_target_slot)
{
	uint32_t data_table = 0;

	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFF00u) | 0xBu;
	OBJECT(object)->colour_override = 0x54u;
	data_table = common_parts_type_minus_1_ADDRESS;
	spawn_group_part_with_collision(tile_number, object, data_table, p_collision_tile, p_y_distance, p_y_position, p_sprite_flags, p_target_slot);
}

/* Marks the object as group part E (link byte 0xE, colour override 0x52) and spawns it from the
   alternate part records table with collision. */
void spawn_group_part_type_e(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_table = 0, ignored = 0;

	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFF00u) | 0xEu;
	OBJECT(object)->colour_override = 0x52u;
	data_table = part_records_02383c_ADDRESS;
	spawn_group_part_with_collision(tile_number, object, data_table, p_collision_tile, p_y_distance, p_y_position, &ignored, p_target_slot);
}

/* Marks the object as group part F (link byte 0xF, colour override 0x53) and spawns it from the
   alternate part records table with collision. */
void spawn_group_part_type_f(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_table = 0, ignored = 0;

	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFF00u) | 0xFu;
	OBJECT(object)->colour_override = 0x53u;
	data_table = part_records_02383c_ADDRESS;
	spawn_group_part_with_collision(tile_number, object, data_table, p_collision_tile, p_y_distance, p_y_position, &ignored, p_target_slot);
}

/* Points the object at its animations, loads its data from the part records table, sets draw order 8,
   runs the map collision and animation update and advances its state. */
void spawn_group_part_with_collision(uint32_t tile_number, uint32_t object, uint32_t data_table, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_sprite_flags, uint32_t *p_target_slot)
{
	uint32_t ignored = 0;

	OBJECT(object)->animations = common_type_minus_98_first_animation_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_table);
	OBJECT(object)->draw_order = 8u;
	*p_y_position = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	*p_sprite_flags = 0xFFFFFFEFu;
	update_map_collision_animations(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_sprite_flags, p_target_slot);
	OBJECT(object)->state++;
}

/* Marks the object as group part E (link byte 0xE, colour override 0x52) and spawns it from the
   alternate part records table through spawn_group_part_with_direction. */
void spawn_group_part_type_e_dir(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_table = 0;

	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFF00u) | 0xEu;
	OBJECT(object)->colour_override = 0x52u;
	data_table = part_records_02383c_ADDRESS;
	spawn_group_part_with_direction(tile_number, object, data_table, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Marks the object as group part F (link byte 0xF, colour override 0x53) and spawns it from the
   alternate part records table through spawn_group_part_with_direction. */
void spawn_group_part_directional(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_table = 0;

	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFF00u) | 0xFu;
	OBJECT(object)->colour_override = 0x53u;
	data_table = part_records_02383c_ADDRESS;
	spawn_group_part_with_direction(tile_number, object, data_table, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Points the object at its second animation set, loads its data from the part records table, sets draw
   order 8, runs the map collision and animation update with a fixed sprite flag and advances its state. */
void spawn_group_part_with_direction(uint32_t tile_number, uint32_t object, uint32_t data_table, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ignored = 0, sprite_flags = 0;

	OBJECT(object)->animations = types_minus_60_minus_61_first_animation_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_table);
	OBJECT(object)->draw_order = 8u;
	*p_y_position = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	sprite_flags = 0xFFFFFFEFu;
	update_map_collision_animations(tile_number, object, p_collision_tile, p_y_distance, p_y_position, &sprite_flags, p_target_slot);
	OBJECT(object)->state++;
}

/* Checks collision offset and ground contact for a group part, then advances its hurt animation and
   delay countdown, merging the ground-contact result into the y position. */
void update_group_part_hurt(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t x_position = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	x_position = 0u;
	probe_y_0_15 = 0xFFEFu;
	y_position = 0xFFEFu;
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	check_ground_contact(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
	advance_hurt_with_delay_check(object);
}

/* Advances the hurt animation and counts down a delay counter; when it reaches one, sets a high flag
   bit, reloads the delay and steps the animation counter. */
void advance_hurt_with_delay_check(uint32_t object)
{
	uint16_t countdown = 0;

	advance_hurt_animation(object);
	if (OBJECT(object)->countdown != 0u)
	{
		countdown = OBJECT(object)->countdown;
		OBJECT(object)->countdown = countdown - 1u;
		if (countdown != 1u)
		{
			empty_stub_three();
			return;
		}
	}
	OBJECT(object)->contact_mask |= 0x80u;
	OBJECT(object)->countdown = 0x3Cu;
	OBJECT(object)->state++;
	empty_stub_two();
}

/* Empty function that does nothing. */
void empty_stub_two(void)
{
}

/* Zeroes the object's y acceleration and y speed. */
void zero_object_word_fields(uint32_t object)
{
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	empty_stub_three();
}

/* Empty function that does nothing. */
void empty_stub_three(void)
{
}

/* Checks collision offset and ground contact for a group part, then advances its hurt animation or
   clears its slot when the delay expires, merging the ground result into the y position. */
void update_group_part_hurt_or_clear(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t x_position = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	x_position = 0u;
	probe_y_0_15 = 0xFFEFu;
	y_position = 0xFFEFu;
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	check_ground_contact(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
	advance_hurt_or_clear_slot(0u, object);
}

/* Advances the hurt animation and decrements a delay counter; when the delay reaches zero or one, clears
   the enemy slot table. */
uint32_t advance_hurt_or_clear_slot(uint32_t return_value, uint32_t object)
{
	uint16_t countdown = 0;

	advance_hurt_animation(object);
	if (OBJECT(object)->countdown == 0u)
		return clear_enemy_slot_table(object);
	countdown = OBJECT(object)->countdown;
	OBJECT(object)->countdown = countdown - 1u;
	if (countdown != 1u)
	{
		empty_stub_three();
		return return_value;
	}
	return clear_enemy_slot_table(object);
}

/* Counts down the object's wait and, when it reaches one (or is already zero), steps its action, reloads
   the wait to 2 and sets its scale from a 16-step scale table, flagging its animation. */
void advance_hurt_animation(uint32_t object)
{
	uint8_t wait = 0;

	if (OBJECT(object)->wait != 0u)
	{
		wait = OBJECT(object)->wait;
		OBJECT(object)->wait = wait - 1u;
		if (wait == 1u)
		{
			OBJECT(object)->action++;
			OBJECT(object)->wait = 2u;
			nearby_player = scale_steps_0238d2_ADDRESS;
			OBJECT(object)->scale = scale_steps_0238d2[OBJECT(object)->action & 0xFu];
			OBJECT(object)->animation_flags |= 1u;
		}
		return;
	}
	OBJECT(object)->action++;
	OBJECT(object)->wait = 2u;
	nearby_player = scale_steps_0238d2_ADDRESS;
	OBJECT(object)->scale = scale_steps_0238d2[OBJECT(object)->action & 0xFu];
	OBJECT(object)->animation_flags |= 1u;
}

/* Checks the ground below the object, and when the contact is lost it sets a downward velocity and
   starts the fall counter, while contact clears both. */
void check_ground_contact(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t collision_y_position = 0, y_position = 0;

	if (OBJECT(object)->sub_step != 0u)
	{
		limit_object_fall_speed(object);
		collision_y_position = 0u;
		fetch_x_offset_0_7 = 0u;
		y_position = 0xFFEFu;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_y_position, &y_position, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found)
		{
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			OBJECT(object)->sub_step = 0u;
		}
	}
	else
	{
		collision_y_position = 0u;
		fetch_x_offset_0_7 = 0u;
		y_position = 0xFFEFu;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_y_position, &y_position, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
		{
			OBJECT(object)->y_acceleration = -0x40;
			OBJECT(object)->sub_step++;
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (collision_y_position & 0xFFFFu);
}

/* Advances the object's animation frame and counts down a flash timer, decrementing a secondary counter
   when it expires. */
void tick_damage_flash(uint32_t object)
{
	uint8_t action_time_byte = 0;

	OBJECT(object)->scale++;
	OBJECT(object)->animation_flags |= 1u;
	action_time_byte = OBJECT(object)->action_time_byte;
	OBJECT(object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
	{
		OBJECT(object)->action_time_byte = 0x10u;
		OBJECT(object)->state--;
	}
}

/* Decrements the object's action timer and, when it reaches one, clears the enemy slot table. */
uint32_t decrement_countdown_or_clear_slot(uint32_t return_value, uint32_t object)
{
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(object)->action_time_byte;
	OBJECT(object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
		return clear_enemy_slot_table(object);
	return return_value;
}

/* Once the enemy is flagged (negative state or combat bit 1), switches it to animation 0x1A, skips two
   script bytes and initializes its object state when its hit nibble is 0xB, otherwise sets state 1,
   clears its combat flags and moves one step on in its script. */
uint32_t enemy_spawn_check(uint32_t count, uint32_t enemy)
{
	if ((int8_t)OBJECT(enemy)->state >= 0 && (OBJECT(enemy)->combat & 1u) == 0u)
		return count;
	if ((OBJECT(enemy)->hit & 0xFu) == 0xBu)
	{
		OBJECT(enemy)->animations = common_type_minus_98_first_animation_ADDRESS;
		OBJECT(enemy)->animation = 0x1Au;
		OBJECT(enemy)->mirrored = 0u;
		OBJECT(enemy)->script_position += 2u;
		return init_enemy_object_state(count, enemy);
	}
	OBJECT(enemy)->state = 1u;
	OBJECT(enemy)->combat = 0u;
	OBJECT(enemy)->script_position++;
	return count;
}

/* Once the enemy is flagged, if its hit nibble is 0xB it starts animation 0x1D, skips two script bytes,
   sets state 0xFD with an action timer of 0x20 and recolours and reorders its second sprite slot,
   otherwise it sets state 1, clears its combat flags and moves one step on in its script. */
void update_enemy_horse_state(uint32_t enemy)
{
	if ((int8_t)OBJECT(enemy)->state >= 0 && (OBJECT(enemy)->combat & 1u) == 0u)
		return;
	if ((OBJECT(enemy)->hit & 0xFu) != 0xBu)
	{
		OBJECT(enemy)->state = 1u;
		OBJECT(enemy)->combat = 0u;
		OBJECT(enemy)->script_position++;
		return;
	}
	OBJECT(enemy)->animation = 0x1Du;
	OBJECT(enemy)->script_position += 2u;
	OBJECT(enemy)->state = 0xFDu;
	OBJECT(enemy + 0x80u)->scale = 8u;
	OBJECT(enemy)->action_time_byte = 0x20u;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->combat = 0u;
	OBJECT(enemy + 0x80u)->colour_override = 0x3Fu;
	OBJECT(enemy + 0x80u)->draw_order = 0x40u;
	OBJECT(enemy + 0x80u)->contact_mask &= 0x7Fu;
}

/* Unused: Clears the enemy slot table when the enemy's state byte is negative. */
void enemy_clear_slot_table_if_flagged(uint32_t enemy)
{
	if ((int8_t)OBJECT(enemy)->state >= 0)
		return;
	clear_enemy_slot_table(enemy);
}

/* Zeroes the sprite control, flags, contact mask, draw order and status of the object and of the
   following sprite slots, as many as its parts count, and returns the remaining count. */
uint32_t clear_enemy_slot_table(uint32_t table_base)
{
	uint32_t count = 0, object = 0;
	uint16_t slots_left = 0;

	object = table_base;
	count = OBJECT(table_base)->parts;
	count = (uint8_t)(count - 1u);
	do
	{
		OBJECT(object)->sprite_control = 0u;
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
		OBJECT(object)->draw_order = 0u;
		OBJECT(object)->frame_extra = 0u;
		OBJECT(object)->status = 0u;
		slots_left = count - 1u;
		count = slots_left;
		object += 0x80u;
	} while (slots_left != 0xFFFFu);
	nearby_player = object;
	return count;
}

/* Applies scroll speed, then dispatches the group part's state through a table to spawn, flash, or
   handle the part. */
void dispatch_group_part_state_table(uint16_t state_index, uint32_t object, uint32_t *p_y_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_slot)
{
	uint32_t y_position = *p_y_position;
	uint32_t jump_target = 0;

	apply_scroll_speed_upper(object);
	jump_target = TABLE32(group_part_facing_states, 0x8u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_group_part_facing_ADDRESS:
		spawn_group_part_facing(y_position, object, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
		break;
	case empty_handler_one_ADDRESS:
		empty_handler_one();
		break;
	case hit_and_flash_enemy_ADDRESS:
		*p_target_slot = hit_and_flash_enemy(*p_target_slot, state_index, object);
		break;
	case group_part_common_handler_ADDRESS:
		group_part_common_handler(object, &y_position, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Dispatches the group part's walk state to spawn a walking part, handle hit, or run the common handler. */
void dispatch_group_part_walk(uint16_t state, uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t jump_target = 0;

	jump_target = TABLE32(group_part_walk_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_facing_walk_ADDRESS:
		spawn_group_part_facing_walk(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case empty_handler_one_ADDRESS:
		empty_handler_one();
		break;
	case apply_enemy_hit_response_ADDRESS:
		*p_y_position = apply_enemy_hit_response(*p_y_position, state, object);
		break;
	case group_part_common_handler_ADDRESS:
		group_part_common_handler(object, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Dispatches on the object's state through its handler table: spawn the part with a y offset of 5, do
   nothing, apply the hit response or run the common rider collision handler. */
void dispatch_group_part_large_step(uint16_t state, uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t jump_target = 0;

	jump_target = TABLE32(group_part_large_step_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_facing_large_step_ADDRESS:
		spawn_group_part_facing_large_step(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case empty_handler_one_ADDRESS:
		empty_handler_one();
		break;
	case apply_enemy_hit_response_ADDRESS:
		*p_y_position = apply_enemy_hit_response(*p_y_position, state, object);
		break;
	case group_part_common_handler_ADDRESS:
		group_part_common_handler(object, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Dispatches on the object's state to initialize it from a part records table, do nothing, apply the hit
   response or run the common handler, then clears its slot if its x or y position is negative. */
void dispatch_group_part_init(uint16_t state, uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t jump_target = 0;

	jump_target = TABLE32(group_part_init_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case init_object_with_table_ADDRESS:
		init_object_with_table(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case empty_handler_one_ADDRESS:
		empty_handler_one();
		break;
	case apply_enemy_hit_response_ADDRESS:
		*p_y_position = apply_enemy_hit_response(*p_y_position, state, object);
		break;
	case group_part_common_handler_ADDRESS:
		group_part_common_handler(object, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	if ((int16_t)OBJECT(object)->x < 0 || (int16_t)OBJECT(object)->y < 0)
		clear_enemy_slot_table(object);
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Dispatches on the object's state through its handler table: spawn the part with a y offset of 4, do
   nothing, apply the hit response or run the common rider collision handler. */
void dispatch_group_part_medium_step(uint16_t state, uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t jump_target = 0;

	jump_target = TABLE32(group_part_medium_step_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_facing_medium_step_ADDRESS:
		spawn_group_part_facing_medium_step(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case empty_handler_one_ADDRESS:
		empty_handler_one();
		break;
	case apply_enemy_hit_response_ADDRESS:
		*p_y_position = apply_enemy_hit_response(*p_y_position, state, object);
		break;
	case group_part_common_handler_ADDRESS:
		group_part_common_handler(object, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Points the table of the object's third sprite slot at a fixed record, clears the top byte of its link
   and spawns a group part with a facing update. */
void spawn_group_part_facing(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	OBJECT(object + 0x100u)->table = group_walk_part_record_ADDRESS;
	OBJECT(object)->link &= 0xFFFFFFu;
	spawn_group_part_with_facing(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Adds 2 to the object's y (and subtracts 2 from its x on stage 2), points the table of its second
   sprite slot at a fixed record, sets the top byte of its link to 1 and spawns a group part with a
   facing update. */
void spawn_group_part_facing_walk(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	OBJECT(object)->y += 2u;
	OBJECT(object + 0x80u)->table = group_walk_part_record_ADDRESS;
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFFu) | 0x1000000u;
	if (stage_number != 2u)
	{
		spawn_group_part_with_facing(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
	OBJECT(object)->x -= 2u;
	spawn_group_part_with_facing(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Adds 5 to the object's y, points the table of its second sprite slot at a fixed record, sets the top
   byte of its link to 1 and spawns a group part with a facing update. */
void spawn_group_part_facing_large_step(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	OBJECT(object)->y += 5u;
	OBJECT(object + 0x80u)->table = group_walk_part_record_ADDRESS;
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFFu) | 0x1000000u;
	spawn_group_part_with_facing(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Adds 4 to the object's y, points the table of its second sprite slot at a fixed record, sets the top
   byte of its link to 1 and spawns a group part with a facing update. */
void spawn_group_part_facing_medium_step(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	OBJECT(object)->y += 4u;
	OBJECT(object + 0x80u)->table = group_walk_part_record_ADDRESS;
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFFu) | 0x1000000u;
	spawn_group_part_with_facing(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Points the object at its animations, sets colour override 0x28, loads its data from the part records
   table, runs the map collision and facing update and advances its state. */
void spawn_group_part_with_facing(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t sprite_flags = 0;
	uint32_t data_pointer = 0, ignored = 0;

	OBJECT(object)->animations = common_type_minus_8_first_animation_ADDRESS;
	OBJECT(object)->colour_override = 0x28u;
	data_pointer = part_records_023f3c_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	*p_y_position = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	sprite_flags = 0u;
	set_part_priorities_from_map_tile(tile_number, sprite_flags, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
	OBJECT(object)->state++;
}

/* Initializes the object's position and flags, loads part data from a table, and runs a map collision
   check to orient the object. */
void init_object_with_table(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_spawn_type, uint32_t *p_target_slot)
{
	uint16_t sprite_flags = 0;
	uint32_t data_pointer = 0, ignored = 0;

	OBJECT(object)->y += 0x87u;
	OBJECT(object + 0x80u)->table = group_walk_part_record_ADDRESS;
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFFu) | 0x1000000u;
	OBJECT(object)->animations = common_type_minus_8_first_animation_ADDRESS;
	OBJECT(object)->colour_override = 0x28u;
	data_pointer = part_records_023f54_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	*p_spawn_type = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	sprite_flags = 0u;
	set_part_priorities_from_map_tile(tile_number, sprite_flags, object, p_collision_tile, p_y_distance, p_spawn_type, p_target_slot);
	OBJECT(object)->state++;
}

/* Empty function with no effect; likely a stub or placeholder in the original code. */
void empty_handler_one(void)
{
}

/* Applies the enemy hit response (sprite and sound) and sets the enemy's flash flag to make it blink. */
uint32_t hit_and_flash_enemy(uint32_t seed, uint16_t wave_seed, uint32_t enemy)
{
	seed = apply_enemy_hit_response(seed, wave_seed, enemy);
	OBJECT(enemy + 0x100u)->flags |= 4u;
	return seed;
}

/* Enqueues a wave command if the enemy's mode calls for it, draws a random seed and puts the enemy into
   hit action 2 or 3 chosen from the seed. */
uint32_t apply_enemy_hit_response(uint32_t seed, uint32_t wave_seed, uint32_t enemy)
{
	uint8_t sprite_id = 0;

	wave_seed = enqueue_wave_command_if_active(wave_seed, enemy);
	wave_seed = generate_random_seed(wave_seed);
	seed = (seed & ~0xFFFFu) | ((uint16_t)seed >> 8);
	if (((wave_seed + seed) & 0x10u) == 0u)
	{
		probe_y_0_15 = 2u;
		sprite_id = 2u;
		fetch_x_offset_0_7 = seed;
		set_enemy_hit_sprite(sprite_id, enemy);
		return seed;
	}
	probe_y_0_15 = 3u;
	sprite_id = 3u;
	fetch_x_offset_0_7 = seed;
	set_enemy_hit_sprite(sprite_id, enemy);
	return seed;
}

/* Puts the enemy into the given hit action, decrements its state, clears its combat flags, status and
   step, flags its two sprite slots and plays sound 6. */
void set_enemy_hit_sprite(uint8_t sprite_id, uint32_t enemy)
{
	uint8_t sound_byte = 0;

	OBJECT(enemy)->action = sprite_id;
	OBJECT(enemy)->state--;
	OBJECT(enemy)->combat = 0u;
	OBJECT(enemy)->status = 0u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->flags |= 4u;
	OBJECT(enemy + 0x80u)->flags |= 4u;
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Hands the object to run_rider_collision_handler, the fallback of the group part state tables. */
void group_part_common_handler(uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	run_rider_collision_handler(object, p_tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Reads the enemy's lower mode nibble and enqueues a wave command when the mode is 3, 4, or 5, storing
   the mode in a global variable. */
uint32_t enqueue_wave_command_if_active(uint32_t command_word, uint32_t enemy)
{
	uint8_t enemy_mode = 0;

	enemy_mode = OBJECT(enemy)->hit & 0xFu;
	if (enemy_mode == 3u || enemy_mode == 5u || enemy_mode == 4u)
		command_word = queue_score_for_hit(command_word, enemy);
	probe_y_0_15 = enemy_mode;
	return command_word;
}

/* Dispatches on the object's state: initialize it from the part records table, do nothing, put the enemy
   into hit action 6, or run the common spawn handler. */
void dispatch_group_part_init_from_table(uint16_t state, uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(group_part_record_5_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case init_object_with_part_record_5_ADDRESS:
		*p_collision_tile = init_object_with_part_record_5(object);
		break;
	case skip_group_part_spawn_ADDRESS:
		skip_group_part_spawn();
		break;
	case apply_enemy_hit_action_six_ADDRESS:
		apply_enemy_hit_action_six(object);
		break;
	case common_spawn_handler_ADDRESS:
		common_spawn_handler(object, p_tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
}

/* Dispatches an object's spawn state to initialize it, apply a hit, or fall through to the common spawn
   handler. */
void dispatch_object_spawn_states(uint16_t state, uint32_t object, uint32_t *p_word_state, uint32_t *p_result, uint32_t *p_extra_result, uint32_t *p_count_out, uint32_t *p_count_2_out)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(group_part_record_0_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case init_object_with_part_record_0_ADDRESS:
		*p_result = init_object_with_part_record_0(object);
		break;
	case skip_group_part_spawn_ADDRESS:
		skip_group_part_spawn();
		break;
	case apply_enemy_hit_action_six_ADDRESS:
		apply_enemy_hit_action_six(object);
		break;
	case common_spawn_handler_ADDRESS:
		common_spawn_handler(object, p_word_state, p_result, p_extra_result, p_count_out, p_count_2_out);
		break;
	}
}

/* Points the table of the object's second sprite slot at the first part record and loads the object's
   data from that record. */
uint32_t init_object_with_part_record_5(uint32_t object)
{
	uint32_t table_pointer = 0;

	table_pointer = type_minus_21_parts_ADDRESS;
	OBJECT(object + 0x80u)->table = type_minus_27_part_record_ADDRESS;
	return load_object_data_with_defaults(object, table_pointer);
}

/* Adds 2 to the object's x, points the table of its second sprite slot at a fixed record and loads its
   data from the part records table. */
uint32_t init_object_with_part_record_0(uint32_t object)
{
	uint32_t table_pointer = 0;

	table_pointer = type_minus_53_parts_ADDRESS;
	OBJECT(object)->x += 2u;
	OBJECT(object + 0x80u)->table = group_walk_part_record_ADDRESS;
	return load_object_data_with_defaults(object, table_pointer);
}

/* Loads object data from the table and sets default values for position, animation, and behavior fields. */
uint32_t load_object_data_with_defaults(uint32_t object, uint32_t table_pointer)
{
	uint32_t ignored = 0, object_id = 0;

	load_object_data_from_table(object, &object_id, &ignored, &table_pointer);
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFFu) | 0x1000000u;
	OBJECT(object)->y += 3u;
	OBJECT(object)->animations = common_type_minus_8_first_animation_ADDRESS;
	OBJECT(object)->colour_override = 0x28u;
	OBJECT(object)->draw_order = 1u;
	OBJECT(object + 0x80u)->draw_order = 1u;
	OBJECT(object)->state++;
	return object_id;
}

/* Empty function with no effect; likely a stub or placeholder in the original code. */
void skip_group_part_spawn(void)
{
}

/* Enqueues a wave command for the enemy if its mode calls for it and puts it into hit action 6. */
void apply_enemy_hit_action_six(uint32_t enemy)
{
	uint8_t sprite_id = 0;

	enqueue_wave_command_if_active(0u, enemy);
	probe_y_0_15 = 6u;
	sprite_id = 6u;
	set_enemy_hit_sprite(sprite_id, enemy);
}

/* Hands the object and its spawn parameters to run_rider_collision_handler, the fallback of the spawn
   state tables. */
void common_spawn_handler(uint32_t object, uint32_t *p_word_state, uint32_t *p_result, uint32_t *p_extra_result, uint32_t *p_count_out, uint32_t *p_count_2_out)
{
	run_rider_collision_handler(object, p_word_state, p_result, p_extra_result, p_count_out, p_count_2_out);
}

/* Dispatches on the action to load an object from part records (action zero) or to do nothing (action
   four). */
uint32_t dispatch_load_from_part_records(uint32_t return_value, uint16_t action, uint32_t object)
{
	switch (action)
	{
	case 0:
		return load_object_from_part_records(object);
	case 4:
		empty_handler_three();
		return return_value;
	}
	unreachable();
}

/* Dispatches on the action to load part records with variant one (action zero) or to do nothing (action
   four). */
uint32_t dispatch_load_first_variant(uint32_t return_value, uint16_t action, uint32_t object)
{
	switch (action)
	{
	case 0:
		return load_part_record_first_variant(object);
	case 4:
		empty_handler_three();
		return return_value;
	}
	unreachable();
}

/* Dispatches on the action to load part records with variant two and advance the counter (action zero)
   or to do nothing (action four). */
uint32_t dispatch_load_next_variant(uint32_t return_value, uint16_t action, uint32_t object)
{
	switch (action)
	{
	case 0:
		return load_part_record_next_variant(object);
	case 4:
		empty_handler_three();
		return return_value;
	}
	unreachable();
}

/* Clears a flag, loads object data from the part records table, and increments the object's counter. */
uint32_t load_object_from_part_records(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, object_data = 0;

	OBJECT(object)->link &= 0xFFFFFF00u;
	OBJECT(object)->animations = common_type_minus_8_first_animation_ADDRESS;
	data_pointer = part_records_02411e_ADDRESS;
	load_object_data_from_table(object, &object_data, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return object_data;
}

/* Sets the object's variant byte to one, loads part records from the table into the object, and advances
   its part counter. */
uint32_t load_part_record_first_variant(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, object_data = 0;

	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFF00u) | 0x1u;
	OBJECT(object)->animations = common_type_minus_8_first_animation_ADDRESS;
	data_pointer = part_records_02411e_ADDRESS;
	load_object_data_from_table(object, &object_data, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return object_data;
}

/* Sets the object's variant byte to two, increments a word counter, loads part records into the object,
   and advances its part counter. */
uint32_t load_part_record_next_variant(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, object_data = 0;

	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFF00u) | 0x2u;
	OBJECT(object)->x++;
	OBJECT(object)->animations = common_type_minus_8_first_animation_ADDRESS;
	data_pointer = part_records_02411e_ADDRESS;
	load_object_data_from_table(object, &object_data, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return object_data;
}

/* Empty function with no effect; likely a stub or placeholder in the original code. */
void empty_handler_three(void)
{
}

/* Unused: Dispatches on the action to load type-33 part records with variant zero (action zero) or to do
   nothing (action four). */
void type_33_action_dispatch_load_parts_variant_zero(uint16_t action, uint32_t object)
{
	switch (action)
	{
	case 0:
		load_type_33_parts_variant_zero(object);
		return;
	case 4:
		empty_handler_four();
		return;
	}
}

/* Unused: Dispatches on the action to load type-33 part records with variant one (action zero) or to do
   nothing (action four). */
void type_33_action_dispatch_load_parts_variant_one(uint16_t action, uint32_t object)
{
	switch (action)
	{
	case 0:
		load_type_33_parts_variant_one(object);
		return;
	case 4:
		empty_handler_four();
		return;
	}
}

/* Dispatches on the action to load type-33 part records with variant two and return the record count
   (action zero) or to do nothing (action four). */
uint32_t dispatch_load_variant_two(uint32_t return_value, uint16_t action, uint32_t object)
{
	switch (action)
	{
	case 0:
		return load_type_33_parts_variant_two(object);
	case 4:
		empty_handler_four();
		return return_value;
	}
	unreachable();
}

/* Dispatches a type-33 object's state, loading variant-three parts for state zero or returning the value
   unchanged for state four. */
uint32_t dispatch_type_33_state(uint32_t pass_through_value, uint16_t state, uint32_t object)
{
	switch (state)
	{
	case 0:
		return load_type_33_parts_variant_three(object);
	case 4:
		empty_handler_four();
		return pass_through_value;
	}
	unreachable();
}

/* Sets the object's variant byte to zero, loads type-33 part records into the object, and advances its
   part counter. */
void load_type_33_parts_variant_zero(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, part_count = 0;

	OBJECT(object)->counter = 0u;
	OBJECT(object)->animations = common_type_minus_8_first_animation_ADDRESS;
	data_pointer = type_minus_33_parts_ADDRESS;
	load_object_data_from_table(object, &part_count, &ignored, &data_pointer);
	OBJECT(object)->state++;
}

/* Sets the object's variant byte to one, loads type-33 part records into the object, and advances its
   part counter. */
void load_type_33_parts_variant_one(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, part_count = 0;

	OBJECT(object)->counter = 1u;
	OBJECT(object)->animations = common_type_minus_8_first_animation_ADDRESS;
	data_pointer = type_minus_33_parts_ADDRESS;
	load_object_data_from_table(object, &part_count, &ignored, &data_pointer);
	OBJECT(object)->state++;
}

/* Sets the object's variant byte to two, loads type-33 part records into the object, advances its part
   counter, and returns the record count. */
uint32_t load_type_33_parts_variant_two(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, part_count = 0;

	OBJECT(object)->counter = 2u;
	OBJECT(object)->animations = common_type_minus_8_first_animation_ADDRESS;
	data_pointer = type_minus_33_parts_ADDRESS;
	load_object_data_from_table(object, &part_count, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return part_count;
}

/* Sets the object's variant byte to three, loads type-33 part records into the object, advances its part
   counter, and returns the record count. */
uint32_t load_type_33_parts_variant_three(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, part_count = 0;

	OBJECT(object)->counter = 3u;
	OBJECT(object)->animations = common_type_minus_8_first_animation_ADDRESS;
	data_pointer = type_minus_33_parts_ADDRESS;
	load_object_data_from_table(object, &part_count, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return part_count;
}

/* Empty function with no effect; likely a stub or placeholder in the original code. */
void empty_handler_four(void)
{
}

/* Sets the object's countdown byte to 4 and moves one step on in its script. */
void set_object_state_four(uint32_t object)
{
	OBJECT(object)->countdown_byte = 4u;
	OBJECT(object)->script_position++;
}

/* Dispatches the enemy's state through init, update, clamp, and slot-clear handlers for the type minus
   77 object. */
uint32_t dispatch_type_minus_77_state(uint32_t return_value, uint16_t state, uint32_t enemy)
{
	switch (state)
	{
	case 0:
		return init_type_minus_77_parts(enemy);
	case 4:
		update_type_minus_77_parts(enemy);
		return return_value;
	case 8:
		clamp_enemy_vertical_position(enemy);
		return return_value;
	case 12:
		check_and_clear_enemy_slots(enemy);
		return return_value;
	}
	unreachable();
}

/* Initializes an object from the type minus 77 parts table, setting its speed, flags, and Y position. */
uint32_t init_type_minus_77_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, loaded_word_count = 0;

	OBJECT(object)->animations = sir_richard_rose_first_animation_ADDRESS;
	OBJECT(object)->draw_order = 2u;
	OBJECT(object)->animation = 0xDu;
	OBJECT(object)->state++;
	OBJECT(object)->x_speed = 0x180;
	OBJECT(object)->y_speed = 0x400;
	OBJECT(object)->y_acceleration = -0x40;
	data_pointer = type_minus_77_parts_ADDRESS;
	load_object_data_from_table(object, &loaded_word_count, &ignored, &data_pointer);
	return loaded_word_count;
}

/* Clamps the Y position of the object and advances its state counter when it reaches the bottom
   threshold. */
void update_type_minus_77_parts(uint32_t object)
{
	if (OBJECT(object)->y_speed < 0)
	{
		limit_object_fall_speed(object);
		if (OBJECT(object)->y < 0x41u)
		{
			OBJECT(object)->y = 0x40u;
			OBJECT(object)->y_speed = 0x100;
			OBJECT(object)->state++;
		}
	}
}

/* While the enemy's y speed is negative, clamps its y; once y is 0x40 or less it pins y to 0x40, clears
   its velocities and advances its state; then runs check_and_clear_enemy_slots. */
void clamp_enemy_vertical_position(uint32_t enemy)
{
	if (OBJECT(enemy)->y_speed < 0)
	{
		limit_object_fall_speed(enemy);
		if (OBJECT(enemy)->y < 0x41u)
		{
			OBJECT(enemy)->y = 0x40u;
			clear_object_velocities(enemy);
			OBJECT(enemy)->state++;
			check_and_clear_enemy_slots(enemy);
			return;
		}
	}
	check_and_clear_enemy_slots(enemy);
}

/* Clears the enemy slot table when the low byte of the featured object's link is nonzero. */
void check_and_clear_enemy_slots(uint32_t table_base)
{
	uint32_t featured_player = 0;

	featured_player = featured_object;
	nearby_player = featured_player;
	if ((uint8_t)OBJECT(featured_player)->link != 0u)
		clear_enemy_slot_table(table_base);
}

/* Resets scroll state and calls prescroll_stage_layers to scroll the rider's layers into place before
   the screen shows. */
void render_rider_scroll(uint32_t *p_scroll_accumulator, uint32_t *p_result_flags, uint32_t *p_scroll_base, uint32_t *p_x_speed, uint32_t *p_y_speed, uint32_t *p_speed_flags, uint32_t *p_extra_flags, uint32_t *p_handler_type)
{
	uint32_t ignored = 0, layer_b_initial_speed_x = 0, layer_b_initial_x_offset = 0, layer_b_speed = 0, layer_b_x_step = 0;

	push_speed_x = 0;
	push_speed_y = 0;
	push_speed_spare_x = 0u;
	push_speed_spare_y = 0u;
	section_flags = 0u;
	screen_building = 1u;
	layer_a_start_x = layer_a_x;
	layer_b_start_x = layer_b_x;
	saved_layer_control = layer_control_flags;
	layer_control_flags = (layer_control_flags | 0x11u) & 0x7Fu;
	layer_b_speed = 0x40000u;
	prescroll_frames = 0x58u;
	layer_b_x_step = 0xFEA00000u;
	if ((scroll_direction_flags & 1u) != 0u)
	{
		layer_b_speed = 0u - layer_b_speed;
		layer_b_x_step = 0u - layer_b_x_step;
	}
	layer_a_x += layer_b_x_step;
	layer_a_x &= ~0x1FFFFFu;
	layer_a_speed_x = layer_b_speed;
	layer_b_initial_speed_x = 0x40000u;
	layer_b_initial_x_offset = 0xFEA00000u;
	if ((scroll_direction_flags & 4u) != 0u)
	{
		layer_b_initial_speed_x = 0u - layer_b_initial_speed_x;
		layer_b_initial_x_offset = 0u - layer_b_initial_x_offset;
	}
	layer_b_x += layer_b_initial_x_offset;
	layer_b_x &= ~0x1FFFFFu;
	layer_b_speed_x = layer_b_initial_speed_x;
	camera_stopped = 0u;
	prescroll_stage_layers(p_scroll_accumulator, p_result_flags, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, &ignored);
	camera_stopped = 1u;
}

/* Starts the entity's next wave batch from the child script table of the groups code through
   initialise_wave_batch, setting the speeds and wave data and returning the low byte the spawner leaves. */
void frame_command_spawn_rose_children(uint32_t enemy, uint32_t *p_return_value, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_object_pointer, uint32_t *p_wave_data_pointer, uint32_t *p_table_address)
{
	uint32_t ignored = 0, table_address = 0;

	table_address = child_script_02b32a_ADDRESS;
	initialise_wave_batch(enemy, table_address, &ignored, p_spawn_data, p_speed_x, p_speed_y, p_speed_z, p_object_pointer, p_wave_data_pointer, p_table_address);
	*p_return_value = probe_x_0_7 & 0xFFu;
}

/* Dispatches on the state byte to initialize platform parts, check platform snap-down, or update
   platform parts for the enemy. */
void dispatch_platform_snap_state(uint32_t tile_number, uint16_t state, uint32_t enemy, uint32_t *p_result, uint32_t *p_collision_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	switch (state)
	{
	case 0:
		*p_result = init_type_minus_109_parts(enemy);
		break;
	case 4:
		check_enemy_platform_snap_down(tile_number, enemy, p_result, p_collision_distance, p_tile_line, p_target_slot);
		break;
	case 8:
		update_type_minus_109_parts(enemy);
		break;
	}
}

/* Loads the object from the type minus 109 parts table, sets animation 0xF, draw order 0x40 and a y
   acceleration, and advances its state. */
uint32_t init_type_minus_109_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, object_speed = 0;

	OBJECT(object)->animations = sir_richard_rose_first_animation_ADDRESS;
	data_pointer = type_minus_109_parts_ADDRESS;
	load_object_data_from_table(object, &object_speed, &ignored, &data_pointer);
	OBJECT(object)->animation = 0xFu;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->y_acceleration = -0x40;
	OBJECT(object)->state++;
	return object_speed;
}

/* Checks the enemy's collision with the platform below and snaps the enemy down onto it, resetting
   velocities and advancing the state counter. */
void check_enemy_platform_snap_down(uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t collision_y_position = 0, y_position = 0;

	limit_object_fall_speed(enemy);
	collision_y_position = 0u;
	fetch_x_offset_0_7 = 0u;
	y_position = 0xFFF7u;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &collision_y_position, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found)
	{
		*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->y += *p_collision_distance;
		OBJECT(enemy)->draw_order = 0x40u;
		OBJECT(enemy)->y_speed = 0x300;
		OBJECT(enemy)->x_speed = 0x80;
		OBJECT(enemy)->animation = 0x10u;
		OBJECT(enemy)->state++;
	}
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (collision_y_position & 0xFFFFu);
}

/* Clamps the Y position of the object to prevent it from falling too far. */
void update_type_minus_109_parts(uint32_t object)
{
	if (OBJECT(object)->y_speed < 0)
		limit_object_fall_speed(object);
}

/* Unused: Advances the object's script position by one. */
void group_step_advance_step_counter(uint32_t object)
{
	OBJECT(object)->script_position++;
}

/* Script command: moves the object's script position forward by the 16-bit script argument and clears
   its controls. */
void advance_object_data_pointer(uint32_t object)
{
	OBJECT(object)->script_position += SCRIPT_ARGUMENT_WORD(script_arguments);
	OBJECT(object)->controls = 0u;
	script_arguments += 2u;
}

/* Reads direction and type bytes from the data stream, initializes the object's sprite group across
   multiple slots, and returns the count. */
uint32_t init_object_sprite_group(uint32_t object)
{
	uint8_t draw_order = 0, movement_direction = 0;
	uint32_t count = 0, object_2 = 0, script_argument_pointer = 0;
	uint16_t remaining_parts = 0;

	script_argument_pointer = script_arguments + 1u;
	OBJECT(object)->mirrored = mem_read8(script_arguments);
	movement_direction = SCRIPT_ARGUMENT_WORD_8(script_argument_pointer);
	script_argument_pointer++;
	draw_order = SCRIPT_ARGUMENT_WORD_8(script_argument_pointer);
	script_argument_pointer++;
	script_arguments = script_argument_pointer + 1u;
	OBJECT(object)->animation = SCRIPT_ARGUMENT_WORD_8(script_argument_pointer);
	fetch_x_offset_16_31 = 0u;
	count = OBJECT(object)->parts;
	count = (uint16_t)(count - 1u);
	object_2 = object;
	do
	{
		OBJECT(object_2)->angle = movement_direction;
		OBJECT(object_2)->target_angle = movement_direction;
		OBJECT(object_2)->aim_angle = movement_direction;
		OBJECT(object_2)->draw_order = draw_order;
		remaining_parts = count - 1u;
		count = remaining_parts;
		object_2 += 0x80u;
	} while (remaining_parts != 0xFFFFu);
	OBJECT(object)->script_position++;
	probe_y_0_15 = draw_order;
	fetch_x_offset_0_7 = count;
	return count;
}

/* Script command: reads the mirrored flag, draw order, action and speed from the script, then sets every
   part's angle (0x40 if the group's x is below 0x100, otherwise 0xC0) and draw order, and advances the
   script. */
uint32_t setup_enemy_group(uint32_t group)
{
	uint8_t facing_angle = 0, script_argument_word = 0;
	uint32_t count = 0, object = 0, script_read_ptr = 0;
	uint16_t parts_remaining = 0;

	OBJECT(group)->mirrored = mem_read8(script_arguments);
	script_read_ptr = script_arguments + 2u;
	script_argument_word = SCRIPT_ARGUMENT_WORD_8(script_read_ptr);
	script_read_ptr++;
	OBJECT(group)->action = SCRIPT_ARGUMENT_WORD_8(script_read_ptr);
	script_read_ptr++;
	script_arguments = script_read_ptr + 2u;
	OBJECT(group)->speed = SCRIPT_ARGUMENT_WORD(script_read_ptr);
	facing_angle = 0xC0u;
	if (OBJECT(group)->x < 0x100u)
		facing_angle = 0x40u;
	fetch_x_offset_16_31 = 0u;
	count = OBJECT(group)->parts;
	count = (uint16_t)(count - 1u);
	object = group;
	do
	{
		OBJECT(object)->angle = facing_angle;
		OBJECT(object)->target_angle = facing_angle;
		OBJECT(object)->aim_angle = facing_angle;
		OBJECT(object)->draw_order = script_argument_word;
		parts_remaining = count - 1u;
		count = parts_remaining;
		object += 0x80u;
	} while (parts_remaining != 0xFFFFu);
	OBJECT(group)->script_position++;
	object_script_continue |= 1u;
	probe_y_0_15 = script_argument_word;
	fetch_x_offset_0_7 = count;
	return count;
}

/* Reads a formation record from the spawn table, randomises the horizontal offset, and initialises each
   member of the group with the record's direction and sprite. */
void spawn_group_from_data(uint32_t seed, uint32_t group_object, uint32_t *p_offset, uint32_t *p_count)
{
	uint8_t draw_order = 0, movement_direction = 0;
	uint16_t formation_y_position = 0, offset = 0, random_spread_multiplier = 0;
	uint32_t data_pointer = 0, object = 0;
	uint16_t remaining_member_count = 0;

	data_pointer = script_arguments + 1u;
	OBJECT(group_object)->mirrored = mem_read8(script_arguments);
	movement_direction = mem_read8(data_pointer);
	data_pointer++;
	draw_order = mem_read8(data_pointer);
	data_pointer++;
	OBJECT(group_object)->action = mem_read8(data_pointer);
	data_pointer++;
	formation_y_position = mem_read16(data_pointer);
	data_pointer += 2u;
	offset = mem_read16(data_pointer);
	data_pointer += 2u;
	script_arguments = data_pointer + 2u;
	random_spread_multiplier = mem_read16(data_pointer);
	seed = generate_random_seed(seed);
	seed = (uint32_t)(uint16_t)seed * random_spread_multiplier;
	offset += (seed << 16) | (seed >> 16);
	if (OBJECT(group_object)->x < 0x100u)
		offset = (uint16_t)(0u - offset);
	formation_y_position -= offset;
	OBJECT(group_object)->speed = formation_y_position;
	fetch_x_offset_16_31 = 0u;
	*p_count = OBJECT(group_object)->parts;
	*p_count = (uint16_t)(*p_count - 1u);
	object = group_object;
	do
	{
		OBJECT(object)->angle = movement_direction;
		OBJECT(object)->target_angle = movement_direction;
		OBJECT(object)->aim_angle = movement_direction;
		OBJECT(object)->draw_order = draw_order;
		remaining_member_count = *p_count - 1u;
		*p_count = remaining_member_count;
		object += 0x80u;
	} while (remaining_member_count != 0xFFFFu);
	OBJECT(group_object)->script_position++;
	object_script_continue |= 1u;
	probe_y_0_15 = draw_order;
	second_probe_x_0_15 = formation_y_position;
	probe_tile_number_8_15 = offset;
	probe_tile_kind_0_15 = random_spread_multiplier;
	fetch_x_offset_0_7 = *p_count;
	*p_offset = (*p_offset & 0xFFFF0000u) | offset;
}

/* Script command: advances the object's script position only when its x and y lie inside the rectangle
   given by the script arguments, otherwise it stays on this command. */
uint32_t check_group_x_bounds(uint32_t x_position, uint32_t group)
{
	uint16_t y = 0;

	x_position = (x_position & ~0xFFFFu) | OBJECT(group)->x;
	if ((uint16_t)x_position < SCRIPT_ARGUMENT_WORD(script_arguments + 0x2u) && SCRIPT_ARGUMENT_WORD(script_arguments) <= (uint16_t)x_position)
	{
		y = OBJECT(group)->y;
		if (y < SCRIPT_ARGUMENT_WORD(script_arguments + 0x6u) && SCRIPT_ARGUMENT_WORD(script_arguments + 0x4u) <= y)
			OBJECT(group)->script_position++;
	}
	fetch_x_offset_0_7 = x_position;
	return x_position;
}

/* Script command: skips one extra script step when the object's x and y lie inside the rectangle given
   by the script arguments, and moves on in either case. */
uint32_t check_group_x_and_advance(uint32_t x_position, uint32_t group)
{
	uint16_t y = 0;

	x_position = (x_position & ~0xFFFFu) | OBJECT(group)->x;
	if ((uint16_t)x_position < SCRIPT_ARGUMENT_WORD(script_arguments + 0x2u) && SCRIPT_ARGUMENT_WORD(script_arguments) <= (uint16_t)x_position)
	{
		y = OBJECT(group)->y;
		if (y < SCRIPT_ARGUMENT_WORD(script_arguments + 0x6u) && SCRIPT_ARGUMENT_WORD(script_arguments + 0x4u) <= y)
			OBJECT(group)->script_position++;
	}
	OBJECT(group)->script_position++;
	fetch_x_offset_0_7 = x_position;
	return x_position;
}

/* Script command: reads a slot offset from the script, finds the player nearest to the group for the
   object at that offset with store_nearest_player, which stores that player's number and the distance in
   it, and advances the script. */
void store_nearest_player_for_script_slot(uint32_t group, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t script_offset = 0, sprite = 0;

	script_offset = SCRIPT_ARGUMENT_WORD(script_arguments);
	sprite = group + (int16_t)script_offset;
	script_arguments += 2u;
	store_nearest_player(group, sprite, p_x_position, p_y_position, p_speed_flag, p_speed_x, p_speed_y, &script_offset);
	OBJECT(group)->script_position++;
}

/* Script command: reads an offset from the script and skips one extra script step when the byte 0x12 of
   the object at that offset is nonzero, then moves on. */
void group_check_member_flag(uint32_t group)
{
	uint32_t member_data_pointer = 0;

	member_data_pointer = group + (int16_t)SCRIPT_ARGUMENT_WORD(script_arguments);
	script_arguments += 2u;
	if (OBJECT(member_data_pointer)->mode != 0u)
		OBJECT(group)->script_position++;
	OBJECT(group)->script_position++;
}

/* Looks up a sprite table for the player, computes the facing angle toward a target, and sets the
   direction for each spawned sprite in a group. */
void spawn_group_facing_player(uint32_t player, uint32_t *p_speed, uint32_t *p_count)
{
	uint16_t count = (uint16_t)*p_count;
	uint32_t no_player = 0;
	uint8_t facing_direction = 0;
	uint32_t ignored = 0, ignored_2 = 0, nearest_player_object = 0, script_cursor = 0, sprite_table_entry = 0, target_sprite_object = 0;
	uint16_t remaining_sprites = 0;

	script_cursor = script_arguments + 2u;
	target_sprite_object = player + (int16_t)mem_read16(script_arguments);
	get_nearest_player_object(target_sprite_object, &ignored, &nearest_player_object, &no_player);
	if (no_player == 0u)
	{
		compute_sprite_facing_from_offset(player, target_sprite_object, nearest_player_object, p_speed, &ignored_2, &ignored);
		count = (uint16_t)(SCRIPT_ARGUMENT_WORD(script_cursor) - 1u);
		sprite_table_entry = target_sprite_object;
		facing_direction = OBJECT(target_sprite_object)->aim_angle;
		script_cursor += 2u;
		do
		{
			OBJECT(sprite_table_entry)->aim_angle = facing_direction;
			OBJECT(sprite_table_entry)->angle = facing_direction;
			sprite_table_entry += 0x80u;
			remaining_sprites = count - 1u;
			count = remaining_sprites;
			fetch_x_offset_0_7 = count;
		} while (remaining_sprites != 0xFFFFu);
	}
	OBJECT(player)->script_position++;
	script_arguments = script_cursor;
	*p_count = (*p_count & 0xFFFF0000u) | count;
}

/* Script command: clears animation_flags bit 2 on every part of the group and advances the script. */
void clear_group_member_flags(uint32_t group)
{
	uint16_t count = 0;
	uint32_t object = 0;
	uint16_t parts_remaining = 0;

	count = (uint16_t)(OBJECT(group)->parts - 1u);
	object = group;
	do
	{
		OBJECT(object)->animation_flags &= ~4u;
		parts_remaining = count - 1u;
		count = parts_remaining;
		object += 0x80u;
	} while (parts_remaining != 0xFFFFu);
	OBJECT(group)->script_position++;
}

/* Script command: waits until animation_flags bit 2 of the object at the script's offset is set, then
   advances the script. */
void group_check_member_flag_no_advance(uint32_t group)
{
	uint16_t group_member_index = 0;

	group_member_index = SCRIPT_ARGUMENT_WORD(script_arguments);
	script_arguments += 2u;
	if ((mem_read8(group + 0x16u + (int16_t)group_member_index) & 4u) != 0u)
		OBJECT(group)->script_position++;
}

/* Script command: starts the animation given by the script argument, clears the animation flags and
   advances the script. */
void start_animation_from_script(uint32_t object)
{
	OBJECT(object)->animation = SCRIPT_ARGUMENT_WORD(script_arguments);
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->script_position++;
}

/* Reads a signed offset from the script stream, ORs a specific flag bit into the object's byte at that
   offset, and advances the script cursor. */
void set_object_script_flag(uint32_t object)
{
	uint32_t target_address = 0;

	target_address = object + 0x39u + (int16_t)SCRIPT_ARGUMENT_WORD(script_arguments);
	mem_write8(target_address, mem_read8(target_address) | 0x10u);
	OBJECT(object)->script_position++;
	script_arguments += 2u;
}

/* Clears the lower two flag bits at the offset from the script stream and advances the script cursor by
   one or two steps, setting a global dirty flag. */
void clear_object_flag_with_delay(uint32_t object)
{
	uint16_t flag_byte_offset = 0;
	uint32_t flag_address = 0;

	flag_byte_offset = SCRIPT_ARGUMENT_WORD(script_arguments);
	script_arguments += 2u;
	if ((mem_read8(object + 0x39u + (int16_t)flag_byte_offset) & 2u) != 0u)
	{
		OBJECT(object)->script_position++;
		flag_address = object + 0x39u + (int16_t)flag_byte_offset;
		mem_write8(flag_address, mem_read8(flag_address) & ~3u);
		object_script_continue |= 1u;
	}
	else if ((mem_read8(object + 0x39u + (int16_t)flag_byte_offset) & 1u) != 0u)
	{
		OBJECT(object)->script_position++;
		OBJECT(object)->script_position++;
		flag_address = object + 0x39u + (int16_t)flag_byte_offset;
		mem_write8(flag_address, mem_read8(flag_address) & ~3u);
		object_script_continue |= 1u;
		return;
	}
}

/* Advances the script cursor by one or two steps based on a flag bit at the offset from the script
   stream, setting a global dirty flag. */
void clear_flag_advance_script(uint32_t object)
{
	uint16_t argument_offset = 0;

	argument_offset = SCRIPT_ARGUMENT_WORD(script_arguments);
	script_arguments += 2u;
	if ((mem_read8(object + 0x39u + (int16_t)argument_offset) & 0x10u) == 0u)
		OBJECT(object)->script_position++;
	OBJECT(object)->script_position++;
	object_script_continue |= 1u;
}

/* Reads values from a table, randomises the group spacing from the base offset, and decrements a
   countdown timer, resetting the stagger counter when it reaches one. */
void stagger_group_spacing(uint32_t group, uint32_t *p_direction, uint32_t *p_base_offset)
{
	uint16_t base_offset = (uint16_t)*p_base_offset;
	uint32_t action_time = 0, script_pointer = 0;
	uint16_t action_time_2 = 0;

	if (OBJECT(group)->step == 0u)
	{
		script_pointer = script_arguments + 2u;
		base_offset = mem_read16(script_arguments);
		fetch_x_offset_0_7 = base_offset;
		script_arguments = script_pointer + 2u;
		action_time = SCRIPT_ARGUMENT_WORD(script_pointer);
		base_offset = (base_offset & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
		randomise_group_spacing(base_offset, p_direction, &action_time);
		OBJECT(group)->action_time = action_time;
		OBJECT(group)->step++;
	}
	action_time_2 = OBJECT(group)->action_time;
	OBJECT(group)->action_time = action_time_2 - 1u;
	if (action_time_2 == 1u)
	{
		OBJECT(group)->script_position++;
		OBJECT(group)->step = 0u;
	}
	*p_base_offset = (*p_base_offset & 0xFFFF0000u) | base_offset;
}

/* Generates a random spacing value from the base offset using the random seed, and returns the spacing
   and offset. */
void randomise_group_spacing(uint16_t base_offset, uint32_t *p_spacing, uint32_t *p_offset)
{
	uint16_t spacing = 0;

	*p_offset = (uint16_t)(*p_offset - base_offset);
	spacing = *p_offset;
	*p_offset = generate_random_seed(*p_offset);
	*p_offset = (uint32_t)(uint16_t)*p_offset * spacing;
	*p_offset = (*p_offset << 16) | (*p_offset >> 16);
	*p_offset = (*p_offset & ~0xFFFFu) | (uint16_t)(*p_offset + base_offset);
	ground_distance_0_7 = spacing;
	*p_spacing = (*p_spacing & 0xFFFF0000u) | spacing;
}

/* Script command: on its first run loads the wait from a byte table at the script's pointer, indexed by
   difficulty_rank, then counts it down each frame and advances the script when it expires. */
void load_delay_and_count_down(uint32_t object)
{
	uint8_t wait = 0;

	if (OBJECT(object)->step == 0u)
	{
		OBJECT(object)->wait = mem_read8(SCRIPT_ARGUMENT_WORD_32(script_arguments) + (difficulty_rank << 1));
		OBJECT(object)->step++;
		script_arguments += 4u;
	}
	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(object)->script_position++;
		OBJECT(object)->wait = 0u;
		OBJECT(object)->step = 0u;
	}
}

/* Unused: Copies the source data block into the group object and increments its member counter. */
void group_step_copy_member_data_and_count(uint32_t group_object, uint32_t source_data)
{
	uint16_t offset = 0;

	OBJECT(group_object)->draw_order = mem_read16(source_data);
	offset = 6u;
	copy_object_data(offset, group_object);
	OBJECT(group_object)->script_position++;
}

/* Script command: reads a speed from the script into the sprite's speed, sets its direction vector from
   it and advances the script. */
void update_sprite_direction_frame(uint32_t sprite, uint32_t *p_speed, uint32_t *p_direction)
{
	OBJECT(sprite)->speed = SCRIPT_ARGUMENT_WORD(script_arguments);
	script_arguments += 2u;
	set_sprite_direction_from_speed(sprite, p_speed, p_direction);
	OBJECT(sprite)->script_position++;
}
