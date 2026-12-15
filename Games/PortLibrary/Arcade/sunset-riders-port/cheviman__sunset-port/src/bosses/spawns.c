/**
 *    Name:        bosses/spawns.c
 *    Description: the bosses' entrances and the outlaws they call
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Dispatches on the boss's state index to load the El Greco boss, update its spawner timers, trigger its
   explosion, or do nothing. */
uint32_t run_boss_state_handler(uint32_t return_value, uint16_t state_index, uint32_t boss)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(el_greco_states, 0x8u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case load_el_greco_boss_ADDRESS:
		return load_el_greco_boss(boss);
	case update_boss_spawner_timers_ADDRESS:
		update_boss_spawner_timers(boss);
		return return_value;
	case trigger_explosion_ADDRESS:
		trigger_explosion(boss);
		return return_value;
	case reset_explosion_flags_ADDRESS:
		reset_explosion_flags();
		return return_value;
	}
	unreachable();
}

/* Loads the El Greco boss's data from its table, sets its initial direction, advances its animation
   counter, and starts its appearance sequence. */
uint32_t load_el_greco_boss(uint32_t boss)
{
	uint32_t ignored = 0, table_base_address = 0, table_offset = 0;

	OBJECT(boss)->animations = el_greco_first_animation_ADDRESS;
	table_base_address = el_greco_parts_ADDRESS;
	load_object_data_from_table(boss, &table_offset, &ignored, &table_base_address);
	set_boss_health_by_player_count(boss, table_base_address);
	OBJECT(boss)->state++;
	start_boss_appearance(boss);
	return table_offset;
}

/* Steps the boss spawner's timer and plays the boss entry sound when its countdown reaches one. */
void update_boss_spawner_timers(uint32_t boss)
{
	uint8_t sound_number = 0;
	uint32_t entity = 0;

	entity = boss + 0x500u;
	process_entity_hit(entity);
	sound_number = 0x8Au;
	tick_boss_entry_timer(sound_number, boss);
}

/* Marks the boss defeated (state back one, boss_death_cleanup and boss_defeated set, scene_step
   advanced), sets action 8 step 0 and zeroes its speeds and accelerations. */
void trigger_explosion(uint32_t object)
{
	OBJECT(object)->state--;
	boss_death_cleanup = 1u;
	boss_defeated = 1u;
	scene_step++;
	OBJECT(object)->action = 8u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* An empty handler that does nothing. */
void reset_explosion_flags(void)
{
}

/* Dispatches a type 72 object's state, spawning it, loading wave map blocks, or resetting its stream
   buffer. */
void dispatch_type_72_handler(uint16_t state_index, uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_tile_index, uint32_t *p_spawn_result, uint32_t *p_tile_offset, uint32_t *p_source_pointer, uint32_t *p_source_data)
{
	switch (state_index)
	{
	case 0:
		*p_spawn_result = spawn_type_minus_72(object);
		break;
	case 4:
		load_wave_map_blocks(object, p_column_count, p_row_count, p_tile_index, p_tile_offset, p_source_pointer, p_source_data);
		break;
	case 8:
		reset_object_stream_buffer();
		break;
	}
}

/* Loads the type 72 object's parts from its table, sets draw_order 4 on its four consecutive objects,
   sets its animations and animation 0x1F, advances the state and returns the loaded count. */
uint32_t spawn_type_minus_72(uint32_t table)
{
	uint32_t data_pointer = 0, ignored = 0, loaded_count = 0;

	shared_object = table;
	data_pointer = type_minus_72_parts_ADDRESS;
	load_object_data_from_table(table, &loaded_count, &ignored, &data_pointer);
	OBJECT(table)->animations = common_type_minus_3_first_animation_ADDRESS;
	OBJECT(table)->draw_order = 4u;
	OBJECT(table + 0x80u)->draw_order = 4u;
	OBJECT(table + 0x100u)->draw_order = 4u;
	OBJECT(table + 0x180u)->draw_order = 4u;
	OBJECT(table)->animation = 0x1Fu;
	OBJECT(table)->state++;
	return loaded_count;
}

/* When the object's link byte is non-zero, clears animation_flags bit 2 and sets draw_order 0x40 on its
   four objects, moves it by 0x40, loads three wave map blocks from fixed tables and advances the state. */
void load_wave_map_blocks(uint32_t enemy, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_tile_index, uint32_t *p_tile_offset_out, uint32_t *p_source_pointer)
{
	uint8_t tile_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, source_pointer = 0;

	if ((uint8_t)(OBJECT(enemy)->link >> 24u) == 0u)
	{
		reset_object_stream_buffer();
		return;
	}
	OBJECT(enemy)->animation_flags &= ~4u;
	OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
	OBJECT(enemy + 0x100u)->animation_flags &= ~4u;
	OBJECT(enemy + 0x180u)->animation_flags &= ~4u;
	OBJECT(enemy)->draw_order = 0x40u;
	OBJECT(enemy + 0x80u)->draw_order = 0x40u;
	OBJECT(enemy + 0x100u)->draw_order = 0x40u;
	OBJECT(enemy + 0x180u)->draw_order = 0x40u;
	OBJECT(enemy)->x += 0x40u;
	OBJECT(enemy)->y -= 0x40u;
	source_pointer = boss_wave_map_block_header_ADDRESS;
	*p_tile_offset_out = 0xFFC0u;
	tile_offset = 0x20u;
	ground_distance_0_7 = 1u;
	load_wave_map_block(tile_offset, enemy, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_tile_offset_out, &ignored_6, &source_pointer);
	source_pointer = boss_wave_map_block_header_2_ADDRESS;
	*p_tile_offset_out = 0xFFE0u;
	tile_offset = 0xE0u;
	ground_distance_0_7 = 1u;
	load_wave_map_block(tile_offset, enemy, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_tile_offset_out, &ignored_6, &source_pointer);
	source_pointer = boss_wave_map_block_header_3_ADDRESS;
	*p_tile_offset_out = 0xFFA0u;
	tile_offset = 0xE0u;
	ground_distance_0_7 = 0u;
	load_wave_map_block(tile_offset, enemy, &ignored, p_column_count, p_row_count, p_copy_flags, p_tile_index, p_tile_offset_out, p_source_pointer, &source_pointer);
	OBJECT(enemy)->state++;
	reset_object_stream_buffer();
}

/* An empty handler that does nothing. */
void reset_object_stream_buffer(void)
{
}

/* Dispatches the boss wave state by index, spawning enemies or stepping the wave timer and motion flags. */
void dispatch_boss_wave_handler(uint16_t state_index, uint32_t boss, uint32_t *p_wave_state, uint32_t *p_result, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_wave_data)
{
	switch (state_index)
	{
	case 0:
		*p_result = spawn_type_minus_74(boss);
		return;
	case 4:
		spawn_boss_wave(boss, p_wave_state, p_result, p_speed_x, p_speed_y, p_wave_data);
		return;
	case 8:
		decrement_object_delay(boss);
		return;
	case 12:
		clear_motion_on_flag(boss);
		return;
	}
}

/* Loads the type 74 object's parts from its table, makes it the featured object, sets draw_order 4 on
   its two objects, animation 0x21 and a countdown word of 0xF0, advances the state and returns the
   loaded count. */
uint32_t spawn_type_minus_74(uint32_t table)
{
	uint32_t data_pointer = 0, ignored = 0, object_count = 0;

	featured_object = table;
	data_pointer = type_minus_74_parts_ADDRESS;
	load_object_data_from_table(table, &object_count, &ignored, &data_pointer);
	OBJECT(table)->animations = common_type_minus_3_first_animation_ADDRESS;
	OBJECT(table)->draw_order = 4u;
	OBJECT(table + 0x80u)->draw_order = 4u;
	OBJECT(table)->animation = 0x21u;
	OBJECT(table)->wait = 0u;
	OBJECT(table)->step = 0xF0u;
	OBJECT(table)->state++;
	return object_count;
}

/* Plays a sound and spawns two batches of enemies from script tables when the boss's wave timer expires. */
void spawn_boss_wave(uint32_t boss, uint32_t *p_wave_state, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint8_t sound_byte = 0;
	uint32_t entity = 0, ignored = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, table_address = 0;
	uint16_t wait = 0;
	uint32_t wait_halfword = 0;

	wait = (((uint32_t)OBJECT(boss)->wait << 8u) | OBJECT(boss)->step);
	wait_halfword = wait - 1u;
	OBJECT(boss)->wait = (uint8_t)(wait_halfword >> 8u);
	OBJECT(boss)->step = (uint8_t)wait_halfword;
	if (wait != 1u)
		return;
	sound_byte = 3u;
	queue_or_play_sound(sound_byte, 0u);
	OBJECT(boss)->animations = types_19_minus_74_first_animation_ADDRESS;
	OBJECT(boss)->animation = 0u;
	OBJECT(boss)->animation_flags = 0u;
	OBJECT(boss)->state++;
	screen_flash_timer = 0x20u;
	OBJECT(boss)->wait = 8u;
	table_address = child_script_026d16_ADDRESS;
	entity = boss;
	spawn_wave_from_entity(entity, &ignored, p_wave_state, p_speed_x, p_speed_y, p_speed_z, &ignored_3, &ignored_4, &ignored_5, &table_address);
	table_address = boss_wave_second_type_19_child_ADDRESS;
	entity = boss;
	spawn_wave_from_entity(entity, &ignored, p_wave_state, p_speed_x, p_speed_y, p_speed_z, &ignored_3, &ignored_4, p_wave_data, &table_address);
}

/* Decrements the object's delay counter and, when it reaches one, increments the state counter and sets
   a flag on a shared object. */
void decrement_object_delay(uint32_t object)
{
	uint32_t player = 0;
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(object)->state++;
		player = shared_object;
		nearby_player = player;
		OBJECT(player)->link = (OBJECT(player)->link & 0xFFFFFFu) | 0x1000000u;
	}
}

/* Dispatches on the state index to spawn the type 76 object, wait for its flash flag and play sound 4,
   advance the state once animation_flags bit 2 is set, wait for the flash flag and play sound 5, or do
   nothing. */
uint32_t dispatch_boss_type_handler(uint32_t return_value, uint16_t state_index, uint32_t boss)
{
	switch (state_index)
	{
	case 0:
		return spawn_type_minus_76(boss);
	case 4:
		clear_boss_flash_flag(boss);
		return return_value;
	case 8:
		advance_state_on_animation_flag(boss);
		return return_value;
	case 12:
		clear_boss_flash_flag_alt(boss);
		return return_value;
	case 16:
		empty_stub_handler();
		return return_value;
	}
	unreachable();
}

/* Loads the type 76 object's parts from its table, makes it the shared object, sets draw_order 4 on its
   two objects and animation 0x22, advances the state and returns the loaded count. */
uint32_t spawn_type_minus_76(uint32_t table)
{
	uint32_t data_pointer = 0, ignored = 0, loaded_count = 0;

	shared_object = table;
	data_pointer = type_minus_76_parts_ADDRESS;
	load_object_data_from_table(table, &loaded_count, &ignored, &data_pointer);
	OBJECT(table)->animations = common_type_minus_3_first_animation_ADDRESS;
	OBJECT(table)->draw_order = 4u;
	OBJECT(table + 0x80u)->draw_order = 4u;
	OBJECT(table)->animation = 0x22u;
	OBJECT(table)->state++;
	return loaded_count;
}

/* When the flag byte in the object's link word (offset 0x42) is set, clears it and bit 2 of
   animation_flags on the object and the next one, plays sound 4 and advances the state. */
void clear_boss_flash_flag(uint32_t boss)
{
	uint8_t sound_byte = 0;

	if ((uint8_t)(OBJECT(boss)->link >> 8u) != 0u)
	{
		OBJECT(boss)->link &= 0xFFFF00FFu;
		OBJECT(boss)->animation_flags &= ~4u;
		OBJECT(boss + 0x80u)->animation_flags &= ~4u;
		sound_byte = 4u;
		queue_or_play_sound(sound_byte, 0u);
		OBJECT(boss)->state++;
	}
}

/* Advances the object's state once bit 2 of its animation_flags is set. */
void advance_state_on_animation_flag(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
		OBJECT(object)->state++;
}

/* When the flag byte in the object's link word (offset 0x42) is set, clears it and bit 2 of
   animation_flags on the object and the next one, plays sound 5 and advances the state; does nothing
   otherwise. */
void clear_boss_flash_flag_alt(uint32_t boss)
{
	uint8_t sound_byte = 0;

	if ((uint8_t)(OBJECT(boss)->link >> 8u) == 0u)
	{
		empty_stub_handler();
		return;
	}
	OBJECT(boss)->link &= 0xFFFF00FFu;
	OBJECT(boss)->animation_flags &= ~4u;
	OBJECT(boss + 0x80u)->animation_flags &= ~4u;
	sound_byte = 5u;
	queue_or_play_sound(sound_byte, 0u);
	OBJECT(boss)->state++;
	empty_stub_handler();
}

/* Does nothing at all; it is an empty handler left in the code. */
void empty_stub_handler(void)
{
}

/* Dispatches a train command: spawns a type-83 object or resets the enemy slot table. */
uint32_t dispatch_object_spawn_command(uint32_t result, uint16_t command, uint32_t table)
{
	switch (command)
	{
	case 0:
		return spawn_type_minus_83(table);
	case 4:
		reset_enemy_slot_table(table);
		return result;
	}
	unreachable();
}

/* Loads the type 83 object's parts from its table, sets draw_order 0x40 on its four consecutive objects
   and animation 0x2B, advances the state and returns the loaded count. */
uint32_t spawn_type_minus_83(uint32_t table)
{
	uint32_t data_pointer = 0, ignored = 0, loaded_part_count = 0;

	data_pointer = type_minus_83_parts_ADDRESS;
	load_object_data_from_table(table, &loaded_part_count, &ignored, &data_pointer);
	OBJECT(table)->animations = common_type_minus_3_first_animation_ADDRESS;
	OBJECT(table)->draw_order = 0x40u;
	OBJECT(table + 0x80u)->draw_order = 0x40u;
	OBJECT(table + 0x100u)->draw_order = 0x40u;
	OBJECT(table + 0x180u)->draw_order = 0x40u;
	OBJECT(table)->animation = 0x2Bu;
	OBJECT(table)->state++;
	return loaded_part_count;
}

/* Clears the enemy slot table at the given address when the global flag is set or the object's word at
   0x50 plus 0x30 is negative. */
void reset_enemy_slot_table(uint32_t table)
{
	if (camera_stopped != 0u || (int16_t)(OBJECT(table)->x + WIDER_LEFT(0x30)) < 0)
		clear_enemy_slot_table(table);
}

/* When the next object's x_acceleration high byte is non-zero and the player's status has none of the
   busy bits set, clears its combat, colour override and animation, then either enters the stage from the
   left (contact_mask bit 0x20) or sets state 5 with a counter, spawns the first and follow-up groups and
   resets its combat state. */
void player_spawn_on_clear(uint32_t player, uint32_t *p_sprite_flags, uint32_t *p_animation_link, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags_2, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t ignored_7 = 0;
	uint8_t health_low_byte = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, sprite_index = 0;
	uint16_t masked_sprite_flags_left = 0, masked_sprite_flags_right = 0;

	if ((uint8_t)(OBJECT(player + 0x80u)->x_acceleration >> 8u) == 0u)
		return;
	if ((uint8_t)(OBJECT(player + 0x80u)->x_acceleration >> 8u) == 1u)
	{
		OBJECT(player)->status |= 0x8000u;
		OBJECT(player)->combat = 0u;
		OBJECT(player)->colour_override = 0u;
		OBJECT(player)->animation = 0u;
		*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | OBJECT(player)->status;
		masked_sprite_flags_left = *p_sprite_flags & 0x4C06u;
		*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | masked_sprite_flags_left;
		if (masked_sprite_flags_left != 0u)
		{
			return;
		}
		if (OBJECT(player)->ride_state == 4u)
		{
			OBJECT(player)->draw_order = (uint8_t)(OBJECT(player + 0x80u)->box_width >> 8u);
			OBJECT(player + 0x80u)->contact_mask &= ~8u;
			OBJECT(player + 0x100u)->contact_mask &= ~8u;
			OBJECT(player + 0x180u)->contact_mask &= ~8u;
			OBJECT(player + 0x200u)->contact_mask &= ~8u;
			OBJECT(player + 0x280u)->contact_mask &= ~8u;
		}
		if ((OBJECT(player)->move_flags & 1u) != 0u)
			advance_sprite_scroll(player);
		if ((OBJECT(player)->contact_mask & 0x20u) != 0u)
		{
			player_stage_enter_left(player, p_sprite_flags, p_animation_link, p_sprite_index, p_sprite_attributes, &ignored_2, p_sprite_flags_2, &ignored_4, p_source_data, p_source_data_2, &ignored_7);
			return;
		}
		OBJECT(player)->state = 5u;
		OBJECT(player)->counter = 0x43u;
		sprite_index = 0xAu;
		player_spawn_first_group(player, &sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
		*p_sprite_flags = 9u;
		player_spawn_followup_group(player, p_sprite_flags, p_animation_link, p_sprite_index, p_sprite_attributes, &ignored_2, p_sprite_flags_2, &ignored_4, p_source_data, p_source_data_2, &ignored_7);
		OBJECT(player)->x_speed = 0x200;
		OBJECT(player)->health &= 0xFF00u;
		OBJECT(player)->angle = 0x40u;
		OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0x40000000u;
		reset_object_combat_state(player);
		OBJECT(player)->flags |= 2u;
		return;
	}
	OBJECT(player)->status |= 0x8000u;
	OBJECT(player)->combat = 0u;
	OBJECT(player)->colour_override = 0u;
	OBJECT(player)->animation = 0u;
	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | OBJECT(player)->status;
	masked_sprite_flags_right = *p_sprite_flags & 0x6C06u;
	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | masked_sprite_flags_right;
	if (masked_sprite_flags_right != 0u)
	{
		return;
	}
	if (OBJECT(player)->ride_state == 4u)
	{
		OBJECT(player)->draw_order = (uint8_t)(OBJECT(player + 0x80u)->box_width >> 8u);
		OBJECT(player + 0x80u)->contact_mask &= ~8u;
		OBJECT(player + 0x100u)->contact_mask &= ~8u;
		OBJECT(player + 0x180u)->contact_mask &= ~8u;
		OBJECT(player + 0x200u)->contact_mask &= ~8u;
		OBJECT(player + 0x280u)->contact_mask &= ~8u;
	}
	if ((OBJECT(player)->move_flags & 1u) != 0u)
		advance_sprite_scroll(player);
	if ((OBJECT(player)->contact_mask & 0x20u) != 0u)
	{
		player_stage_enter_left(player, p_sprite_flags, p_animation_link, p_sprite_index, p_sprite_attributes, &ignored_2, p_sprite_flags_2, &ignored_4, p_source_data, p_source_data_2, &ignored_7);
		return;
	}
	OBJECT(player)->state = 5u;
	*p_sprite_flags = (*p_sprite_flags & ~0xFFu) | 0x4Fu;
	*p_animation_link = (*p_animation_link & ~0xFFFFu) | 0xFE00u;
	health_low_byte = 0x10u;
	second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | 0x10u;
	if (OBJECT(player)->y >= 0x50u)
	{
		*p_sprite_flags = (*p_sprite_flags & ~0xFFu) | (uint8_t)(*p_sprite_flags + 1u);
		*p_animation_link = (*p_animation_link & ~0xFFFFu) | (uint16_t)(0u - *p_animation_link);
		health_low_byte = 0u;
		second_probe_x_0_15 &= ~0xFFu;
		if (OBJECT(player)->y >= 0x90u)
		{
			OBJECT(player)->counter = 0x54u;
			reset_object_combat_state(player);
			probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (*p_animation_link & 0xFFu);
			return;
		}
	}
	OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | (health_low_byte & 0xFFu);
	OBJECT(player)->counter = *p_sprite_flags;
	OBJECT(player)->x_speed = *p_animation_link;
	sprite_index = 0xAu;
	player_spawn_first_group(player, &sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	*p_sprite_flags = 9u;
	player_spawn_followup_group(player, p_sprite_flags, p_animation_link, p_sprite_index, p_sprite_attributes, &ignored_2, p_sprite_flags_2, &ignored_4, p_source_data, p_source_data_2, &ignored_7);
	reset_object_combat_state(player);
}

/* Checks the player's action flags and spawn conditions, then spawns the player or resets its state when
   the action sequence finishes. */
void check_player_spawn_ready(uint32_t player, uint32_t *p_action_flags, uint32_t *p_sprite_flags, uint32_t *p_y_position, uint32_t *p_sprite_word, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t spawn_status_mask = 0, sprite_status_mask = 0, reset_status_mask = 0;

	if ((layer_b_scroll_flags & 0x20u) != 0u)
	{
		*p_action_flags = (*p_action_flags & ~0xFFFFu) | OBJECT(player)->status;
		spawn_status_mask = *p_action_flags & 0x5E7Eu;
		*p_action_flags = (*p_action_flags & ~0xFFFFu) | spawn_status_mask;
		if (spawn_status_mask == 0u)
		{
			OBJECT(player)->combat = 0u;
			OBJECT(player)->colour_override = 0u;
			OBJECT(player)->status |= 0x8000u;
			OBJECT(player)->animation = 0u;
			if (OBJECT(player)->angle_offset != 0u)
				init_player_from_spawn_params(player, p_action_flags, p_sprite_flags, p_y_position, p_sprite_word, p_active_flag, p_source_data, p_source_data_2);
			else if ((OBJECT(player)->contact_mask & 0x20u) != 0u)
				player_stage_enter_left(player, p_action_flags, p_sprite_flags, p_y_position, p_sprite_word, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2, &ignored_3);
			else
			{
				OBJECT(player)->state = 5u;
				OBJECT(player)->colour_override = 0u;
				OBJECT(player)->counter = 0x57u;
			}
		}
	}
	else if ((section_flags & 0x80u) != 0u)
	{
		OBJECT(player)->combat = 0u;
		OBJECT(player)->colour_override = 0u;
		OBJECT(player)->status |= 0x8000u;
		*p_action_flags = (*p_action_flags & ~0xFFFFu) | OBJECT(player)->status;
		*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | (uint16_t)*p_action_flags;
		sprite_status_mask = *p_sprite_flags & 0x402u;
		*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | sprite_status_mask;
		probe_y_0_15 = *p_sprite_flags;
		if (sprite_status_mask != 0u)
		{
			*p_sprite_flags = (*p_sprite_flags & ~0xFFu) | 0x10u;
			probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (*p_sprite_flags & 0xFFu);
			if (OBJECT(player)->x_speed < 0)
				OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | (*p_sprite_flags & 0xFFu);
			else if ((uint16_t)OBJECT(player)->x_speed != 0u)
			{
				*p_sprite_flags &= ~0xFFu;
				probe_y_0_15 &= ~0xFFu;
				OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | (*p_sprite_flags & 0xFFu);
			}
			if (stage_number == 5u && (uint16_t)OBJECT(player)->x_speed == 0u)
				OBJECT(player)->health &= 0xFF00u;
		}
		reset_status_mask = *p_action_flags & 0x5E7Eu;
		*p_action_flags = (*p_action_flags & ~0xFFFFu) | reset_status_mask;
		if (reset_status_mask == 0u)
			reset_player_after_spawn(player, p_action_flags, p_sprite_flags, p_y_position, p_sprite_word, p_active_flag, p_source_data, p_source_data_2);
	}
	else if ((camera_stopped & 1u) != 0u)
	{
		if (boss_active == 0u)
			OBJECT(player)->status &= 0x7FFFu;
		else
		{
			OBJECT(player)->combat = 0u;
			OBJECT(player)->colour_override = 0u;
			OBJECT(player)->status |= 0x8000u;
			*p_action_flags = (*p_action_flags & ~0xFFFFu) | OBJECT(player)->status;
			*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | (uint16_t)*p_action_flags;
			sprite_status_mask = *p_sprite_flags & 0x402u;
			*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | sprite_status_mask;
			probe_y_0_15 = *p_sprite_flags;
			if (sprite_status_mask != 0u)
			{
				*p_sprite_flags = (*p_sprite_flags & ~0xFFu) | 0x10u;
				probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (*p_sprite_flags & 0xFFu);
				if (OBJECT(player)->x_speed < 0)
					OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | (*p_sprite_flags & 0xFFu);
				else if ((uint16_t)OBJECT(player)->x_speed != 0u)
				{
					*p_sprite_flags &= ~0xFFu;
					probe_y_0_15 &= ~0xFFu;
					OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | (*p_sprite_flags & 0xFFu);
				}
				if (stage_number == 5u && (uint16_t)OBJECT(player)->x_speed == 0u)
					OBJECT(player)->health &= 0xFF00u;
			}
			reset_status_mask = *p_action_flags & 0x5E7Eu;
			*p_action_flags = (*p_action_flags & ~0xFFFFu) | reset_status_mask;
			if (reset_status_mask == 0u)
				reset_player_after_spawn(player, p_action_flags, p_sprite_flags, p_y_position, p_sprite_word, p_active_flag, p_source_data, p_source_data_2);
		}
	}
}

/* Clears the player's animation and sets status bit 15, then spawns its groups from the spawn parameters
   when angle_offset is set, enters the stage from the left when terrain_flags bit 0x400 and contact_mask
   bit 0x20 are both set, and otherwise sets state 5 with counter 0x2D. */
void reset_player_after_spawn(uint32_t player, uint32_t *p_action_flags, uint32_t *p_sprite_flags, uint32_t *p_y_position, uint32_t *p_sprite_word, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	OBJECT(player)->animation = 0u;
	OBJECT(player)->status |= 0x8000u;
	if (OBJECT(player)->angle_offset != 0u)
		init_player_from_spawn_params(player, p_action_flags, p_sprite_flags, p_y_position, p_sprite_word, p_active_flag, p_source_data, p_source_data_2);
	else if ((OBJECT(player)->terrain_flags & 0x400u) == 0u || (OBJECT(player)->contact_mask & 0x20u) == 0u)
	{
		OBJECT(player)->state = 5u;
		OBJECT(player)->colour_override = 0u;
		OBJECT(player)->counter = 0x2Du;
	}
	else
		player_stage_enter_left(player, p_action_flags, p_sprite_flags, p_y_position, p_sprite_word, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2, &ignored_3);
}

/* Spawns the player's initial sprite group by calling select_sprite_index_and_spawn_player_groups with
   the player's action parameters. */
void init_player_from_spawn_params(uint32_t player, uint32_t *p_action_type, uint32_t *p_sprite_word, uint32_t *p_y_position, uint32_t *p_sprite_flags, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	select_sprite_index_and_spawn_player_groups(player, p_action_type, p_sprite_word, p_y_position, p_sprite_flags, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2, &ignored_3);
}

/* Sets the object's y to a value read from a per-stage table (indexed by stage_number), picked by the
   low two bits of the object's kind. */
void set_horse_y_from_stage_table(uint32_t object)
{
	OBJECT(object)->y = HORSE_Y_BY_KIND(TABLE32(horse_y_tables, (uint32_t)(int16_t)((uint32_t)(int8_t)stage_number << 2)) + (OBJECT(object)->kind & 3u) * 0x2u);
}

/* When the timer byte is 0, increments the byte its next object's record pointer points to and plays a
   sound; otherwise decrements the timer and runs horse_rider_leave_mount for the player. */
void decrement_player_timer_and_tick(uint32_t player, uint32_t *p_timer, uint32_t *p_sprite_flags, uint32_t *p_y_position, uint32_t *p_sprite_word, uint32_t *p_unused_data, uint32_t *p_unused_data_a3, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint8_t sound_byte = 0;
	uint32_t player_spawn_record = 0;

	if ((uint8_t)*p_timer == 0u)
	{
		player_spawn_record = OBJECT(player + 0x80u)->record_pointer;
		PLAYER_SPAWN_RECORD(player_spawn_record)->counter++;
		sound_byte = 0x6Eu;
		*p_source_data_2 = queue_or_play_sound(sound_byte, *p_source_data_2);
		return;
	}
	*p_timer = (*p_timer & ~0xFFu) | (uint8_t)(*p_timer - 1u);
	horse_rider_leave_mount(player, p_timer, p_sprite_flags, p_y_position, p_sprite_word, p_unused_data, p_unused_data_a3, p_source_data, p_source_data_2);
}

/* Dismounts a horse rider by type: spawns the dismount animation, plays the sound, sets the priority
   flags, and updates the rider's sprite and animation state. */
void horse_rider_leave_mount(uint32_t horse_rider, uint32_t *p_dismount_type, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_sound_handle)
{
	uint8_t dismount_bonus_code = 0, score_flags = 0, sound_byte = 0;
	uint32_t ignored = 0, ignored_2 = 0, player_spawn_record = 0;
	uint32_t stack = 0;
	uint16_t masked_status = 0;

	OBJECT(horse_rider)->hit = 0u;
	if ((uint8_t)*p_dismount_type < 2u)
	{
		stack = *p_dismount_type;
		set_sprite_priority_flags(horse_rider);
		sound_byte = 0x5Du;
		*p_sound_handle = queue_or_play_sound(sound_byte, *p_sound_handle);
		*p_dismount_type = stack;
		dismount_bonus_code = 6u;
		if ((uint8_t)*p_dismount_type != 0u)
			dismount_bonus_code = 0xAu;
		*p_dismount_type = (*p_dismount_type & ~0xFFu) | (uint8_t)OBJECT(horse_rider + 0x80u)->y_acceleration;
		*p_dismount_type = *p_dismount_type & ~0xFFFCu;
		probe_x_8_15 = *p_dismount_type;
		*p_dismount_type = (*p_dismount_type & ~0xFFu) | (uint8_t)(*p_dismount_type + 4u);
		score_flags = (uint8_t)(m68k_shift(M68K_LSL, 1u, (uint8_t)*p_dismount_type, 0u, 8) + dismount_bonus_code);
		update_bonus_score_display(score_flags, p_animation_link, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_sound_handle);
		return;
	}
	if ((uint8_t)*p_dismount_type != 2u)
	{
		if ((OBJECT(horse_rider)->target_angle & 2u) != 0u)
		{
			set_sprite_priority_flags(horse_rider);
			sound_byte = 0x18u;
			*p_sound_handle = queue_or_play_sound(sound_byte, *p_sound_handle);
			dismount_bonus_code = 9u;
			*p_dismount_type = (*p_dismount_type & ~0xFFu) | (uint8_t)OBJECT(horse_rider + 0x80u)->y_acceleration;
			*p_dismount_type = *p_dismount_type & ~0xFFFCu;
			probe_x_8_15 = *p_dismount_type;
			*p_dismount_type = (*p_dismount_type & ~0xFFu) | (uint8_t)(*p_dismount_type + 4u);
			score_flags = (uint8_t)(m68k_shift(M68K_LSL, 1u, (uint8_t)*p_dismount_type, 0u, 8) + dismount_bonus_code);
			update_bonus_score_display(score_flags, p_animation_link, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_sound_handle);
			return;
		}
		OBJECT(horse_rider)->target_angle |= 2u;
		if (OBJECT(horse_rider)->state != 5u && OBJECT(horse_rider)->ride_state != 0u && OBJECT(horse_rider)->angle_offset == 0u && OBJECT(horse_rider)->sub_step != 5u)
		{
			*p_dismount_type = (*p_dismount_type & ~0xFFFFu) | OBJECT(horse_rider)->status;
			masked_status = *p_dismount_type & 0xF824u;
			*p_dismount_type = (*p_dismount_type & ~0xFFFFu) | masked_status;
			probe_x_8_15 = *p_dismount_type;
			if (masked_status == 0u)
				horse_rider_update_animation(horse_rider, p_dismount_type, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, p_sprite_table, p_sprite_data, p_sound_handle);
		}
		*p_dismount_type = (*p_dismount_type & ~0xFFu) | OBJECT(horse_rider)->script_end;
		*p_dismount_type = (*p_dismount_type & ~0xFFu) | (uint8_t)(*p_dismount_type << 1);
		OBJECT(horse_rider)->script_end = *p_dismount_type;
		player_spawn_record = OBJECT(horse_rider + 0x80u)->record_pointer;
		PLAYER_SPAWN_RECORD(player_spawn_record)->facing = OBJECT(horse_rider)->target_angle;
		PLAYER_SPAWN_RECORD(player_spawn_record)->script_end = OBJECT(horse_rider)->script_end;
		set_sprite_priority_flags(horse_rider);
		sound_byte = 0x18u;
		*p_sound_handle = queue_or_play_sound(sound_byte, *p_sound_handle);
		return;
	}
	if ((OBJECT(horse_rider)->target_angle & 1u) != 0u)
	{
		set_sprite_priority_flags(horse_rider);
		sound_byte = 0x18u;
		*p_sound_handle = queue_or_play_sound(sound_byte, *p_sound_handle);
		dismount_bonus_code = 9u;
		*p_dismount_type = (*p_dismount_type & ~0xFFu) | (uint8_t)OBJECT(horse_rider + 0x80u)->y_acceleration;
		*p_dismount_type = *p_dismount_type & ~0xFFFCu;
		probe_x_8_15 = *p_dismount_type;
		*p_dismount_type = (*p_dismount_type & ~0xFFu) | (uint8_t)(*p_dismount_type + 4u);
		score_flags = (uint8_t)(m68k_shift(M68K_LSL, 1u, (uint8_t)*p_dismount_type, 0u, 8) + dismount_bonus_code);
		update_bonus_score_display(score_flags, p_animation_link, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_sound_handle);
		return;
	}
	OBJECT(horse_rider)->target_angle |= 1u;
	player_spawn_record = OBJECT(horse_rider + 0x80u)->record_pointer;
	PLAYER_SPAWN_RECORD(player_spawn_record)->facing = OBJECT(horse_rider)->target_angle;
	PLAYER_SPAWN_RECORD(player_spawn_record)->script_end = OBJECT(horse_rider)->script_end;
	set_sprite_priority_flags(horse_rider);
	sound_byte = 0x18u;
	*p_sound_handle = queue_or_play_sound(sound_byte, *p_sound_handle);
}

/* Loads the horse rider's state byte and delegates to the common state machine runner to execute the
   current step. */
void run_horse_rider_state_step(uint32_t *p_action_word, uint32_t *p_sprite_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_closest_distance, uint32_t *p_source_data_2, uint32_t *p_horse_rider, uint32_t *p_source_data, uint32_t *p_object_slot)
{
	uint32_t ignored_3 = 0;
	uint32_t action_table = 0, ignored = 0, ignored_2 = 0;

	action_table = code_table_051f60_ADDRESS;
	*p_action_word = (*p_action_word & ~0xFFu) | OBJECT(*p_horse_rider)->controls;
	run_object_action_dispatch(action_table, p_action_word, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_closest_distance, &ignored, p_source_data_2, p_horse_rider, &ignored_2, p_source_data, p_object_slot, &ignored_3);
}

/* Updates the horse rider each frame, handling dismount, sprite loading, player group spawning, scroll
   and mount animation. */
void handle_horse_rider_frame(uint32_t horse_rider, uint32_t *p_facing_direction, uint32_t *p_action_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_pointer, uint32_t *p_carry)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, sprite_index = 0;
	uint32_t stack = 0;
	uint16_t masked_direction_flags = 0, dismount_buttons = 0, y_fraction = 0, direction_status_mask = 0, spawn_pending_flag = 0, direction_status_mask_2 = 0, spawn_pending_flag_2 = 0;

	if (OBJECT(horse_rider)->ride_state == 4u)
	{
		*p_facing_direction = (*p_facing_direction & ~0xFFu) | (uint8_t)OBJECT(horse_rider)->health;
		*p_facing_direction = (*p_facing_direction & ~0xFFu) | (uint8_t)(*p_facing_direction + 8u);
		*p_facing_direction = (*p_facing_direction & ~0xFFu) | (uint8_t)(*p_facing_direction << 3);
		clamp_horse_anim_frame(*p_facing_direction, horse_rider);
		OBJECT(horse_rider)->mode = 0u;
		OBJECT(horse_rider)->countdown_byte = 0u;
		*p_carry = apply_scroll_speed_offset(horse_rider);
	}
	else
	{
		*p_facing_direction = (*p_facing_direction & ~0xFFFFu) | OBJECT(horse_rider)->status;
		*p_action_flags = (*p_action_flags & ~0xFFFFu) | (uint16_t)*p_facing_direction;
		probe_y_0_15 = *p_action_flags;
		masked_direction_flags = *p_facing_direction & 0xE804u;
		*p_carry = 0u;
		*p_facing_direction = (*p_facing_direction & ~0xFFFFu) | masked_direction_flags;
		probe_x_8_15 = *p_facing_direction;
		if (masked_direction_flags == 0u)
		{
			*p_carry = 0u;
			*p_facing_direction = (*p_facing_direction & ~0xFFFFu) | (uint16_t)*p_action_flags;
			probe_x_8_15 = *p_facing_direction;
			if ((*p_action_flags & 0x100u) != 0u)
			{
				if ((*p_action_flags & 0x10u) != 0u)
					horse_rider_restore_ride_state_and_update(horse_rider, p_facing_direction, p_action_flags, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer, p_carry);
				else
				{
					dismount_buttons = *p_action_flags & 0x28u;
					*p_carry = 0u;
					*p_action_flags = (*p_action_flags & ~0xFFFFu) | dismount_buttons;
					probe_y_0_15 = *p_action_flags;
					if (dismount_buttons == 0u)
					{
						*p_carry = 0u;
						if (OBJECT(horse_rider)->angle_offset == 0u)
						{
							*p_carry = 0u;
							if (OBJECT(horse_rider)->sub_step == 0u)
							{
								y_fraction = OBJECT(horse_rider + 0x80u)->y_fraction;
								*p_carry = y_fraction == 0u;
								OBJECT(horse_rider + 0x80u)->y_fraction = y_fraction - 1u;
								if (y_fraction == 1u)
								{
									OBJECT(horse_rider)->sub_step = 7u;
									if (OBJECT(horse_rider)->start_ride_state == 2u)
									{
										OBJECT(horse_rider)->ride_state = OBJECT(horse_rider)->start_ride_state;
										OBJECT(horse_rider)->sub_step++;
										OBJECT(horse_rider)->status |= 0x1000u;
										horse_rider_load_sprites(horse_rider, &ignored_5, p_sprite_count, &ignored_3, &ignored_4, &ignored_6);
										*p_facing_direction = 0x11u;
										player_spawn_next_wave(horse_rider, p_facing_direction, p_action_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer, p_carry);
									}
									else
									{
										horse_rider_load_sprites(horse_rider, &ignored_5, p_sprite_count, &ignored_3, &ignored_4, &ignored_6);
										*p_facing_direction = 0x25u;
										player_spawn_followup_group(horse_rider, p_facing_direction, p_action_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer, p_carry);
									}
								}
							}
						}
					}
				}
			}
			else if ((*p_action_flags & 8u) != 0u)
			{
				direction_status_mask = *p_facing_direction & 0x402u;
				*p_facing_direction = (*p_facing_direction & ~0xFFFFu) | direction_status_mask;
				probe_x_8_15 = *p_facing_direction;
				if (direction_status_mask != 0u)
				{
					OBJECT(horse_rider)->status &= ~0x81u;
					spawn_pending_flag = *p_action_flags & 0x200u;
					*p_carry = 0u;
					*p_action_flags = (*p_action_flags & ~0xFFFFu) | spawn_pending_flag;
					probe_y_0_15 = *p_action_flags;
					if (spawn_pending_flag == 0u)
					{
						OBJECT(horse_rider + 0x80u)->animations = (OBJECT(horse_rider + 0x80u)->animations & 0xFFFFFFu) | 0x40000000u;
						spawn_player_group_with_wraparound(horse_rider, p_sprite_attributes, p_active_flag, p_pointer);
						spawn_player_group_with_sprite_data(horse_rider, p_facing_direction, p_action_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer, p_carry);
					}
				}
				else
				{
					if ((*p_action_flags & 0x200u) == 0u)
					{
						OBJECT(horse_rider + 0x80u)->animations = (OBJECT(horse_rider + 0x80u)->animations & 0xFFFFFFu) | 0x40000000u;
						spawn_player_group_from_direction(horse_rider, p_sprite_attributes, p_active_flag, p_pointer);
						spawn_player_group_with_sprite_data(horse_rider, p_facing_direction, p_action_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer, p_carry);
					}
					OBJECT(horse_rider)->x_acceleration = 0;
					OBJECT(horse_rider)->x_speed = 0;
					*p_carry = 0u;
					OBJECT(horse_rider)->y_acceleration = 0;
					OBJECT(horse_rider)->y_speed = 0;
				}
			}
			else if ((*p_action_flags & 0x10u) != 0u)
			{
				if ((*p_action_flags & 0x200u) == 0u)
				{
					OBJECT(horse_rider)->status |= 0x100u;
					reset_object_combat_state(horse_rider);
					spawn_player_group_from_frame_number(horse_rider, p_facing_direction, p_action_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer);
					advance_sprite_scroll(horse_rider);
					OBJECT(horse_rider)->status &= ~0x81u;
					OBJECT(horse_rider)->x_acceleration = 0;
					OBJECT(horse_rider)->x_speed = 0;
					*p_carry = horse_rider_set_mount_anim(horse_rider);
				}
			}
			else
			{
				direction_status_mask_2 = *p_facing_direction & 0x402u;
				*p_facing_direction = (*p_facing_direction & ~0xFFFFu) | direction_status_mask_2;
				probe_x_8_15 = *p_facing_direction;
				if (direction_status_mask_2 != 0u)
				{
					OBJECT(horse_rider)->status &= ~0x81u;
					spawn_pending_flag_2 = *p_action_flags & 0x200u;
					*p_carry = 0u;
					*p_action_flags = (*p_action_flags & ~0xFFFFu) | spawn_pending_flag_2;
					probe_y_0_15 = *p_action_flags;
					if (spawn_pending_flag_2 == 0u)
					{
						if ((uint16_t)OBJECT(horse_rider)->x_speed != 0u)
						{
							if (OBJECT(horse_rider)->x_speed >= 0)
							{
								*p_facing_direction = (*p_facing_direction & ~0xFFu) | (uint8_t)(OBJECT(horse_rider + 0x80u)->animations >> 24u);
								if ((uint8_t)*p_facing_direction >= 0x81u)
								{
									OBJECT(horse_rider)->mode = 0u;
									OBJECT(horse_rider + 0x80u)->animations = (OBJECT(horse_rider + 0x80u)->animations & 0xFFFFFFu) | ((0u - (uint8_t)(OBJECT(horse_rider + 0x80u)->animations >> 24u) & 0xFFu) << 24u);
									*p_facing_direction = (*p_facing_direction & ~0xFFu) | (uint8_t)(OBJECT(horse_rider + 0x80u)->animations >> 24u);
									*p_action_flags |= (uint8_t)*p_facing_direction;
									probe_y_0_15 |= *p_action_flags & 0xFFu;
									OBJECT(horse_rider)->angle = *p_facing_direction;
									*p_facing_direction = (*p_facing_direction & ~0xFFu) | ((uint8_t)*p_facing_direction >> 5);
									OBJECT(horse_rider)->direction = *p_facing_direction;
									OBJECT(horse_rider)->health &= 0xFF00u;
									if ((uint8_t)*p_action_flags >= 0x81u)
										OBJECT(horse_rider)->health = (OBJECT(horse_rider)->health & 0xFF00u) | 0x10u;
								}
							}
							else
							{
								*p_facing_direction = (*p_facing_direction & ~0xFFu) | (uint8_t)(OBJECT(horse_rider + 0x80u)->animations >> 24u);
								*p_facing_direction = (*p_facing_direction & ~0xFFu) | (uint8_t)(*p_facing_direction - 1u);
								if ((uint8_t)*p_facing_direction < 0x7Fu)
								{
									OBJECT(horse_rider)->mode = 0u;
									OBJECT(horse_rider + 0x80u)->animations = (OBJECT(horse_rider + 0x80u)->animations & 0xFFFFFFu) | ((0u - (uint8_t)(OBJECT(horse_rider + 0x80u)->animations >> 24u) & 0xFFu) << 24u);
									*p_facing_direction = (*p_facing_direction & ~0xFFu) | (uint8_t)(OBJECT(horse_rider + 0x80u)->animations >> 24u);
									*p_action_flags |= (uint8_t)*p_facing_direction;
									probe_y_0_15 |= *p_action_flags & 0xFFu;
									OBJECT(horse_rider)->angle = *p_facing_direction;
									*p_facing_direction = (*p_facing_direction & ~0xFFu) | ((uint8_t)*p_facing_direction >> 5);
									OBJECT(horse_rider)->direction = *p_facing_direction;
									OBJECT(horse_rider)->health &= 0xFF00u;
									if ((uint8_t)*p_action_flags >= 0x81u)
										OBJECT(horse_rider)->health = (OBJECT(horse_rider)->health & 0xFF00u) | 0x10u;
								}
							}
						}
						*p_facing_direction = (*p_facing_direction & ~0xFFu) | OBJECT(horse_rider)->direction;
						stack = *p_facing_direction;
						horse_rider_set_mount_anim(horse_rider);
						*p_facing_direction = stack;
						probe_x_8_15 = *p_facing_direction;
						*p_carry = (uint8_t)*p_facing_direction < 2u;
						if ((uint8_t)*p_facing_direction != 2u)
						{
							*p_carry = (uint8_t)*p_facing_direction < 6u;
							if ((uint8_t)*p_facing_direction != 6u)
								player_group_spawner(horse_rider, p_facing_direction, p_action_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer, p_carry);
						}
					}
				}
				else if ((*p_action_flags & 0x20u) != 0u)
				{
					OBJECT(horse_rider)->y_acceleration = 0;
					OBJECT(horse_rider)->y_speed = 0;
					advance_sprite_scroll(horse_rider);
					OBJECT(horse_rider)->status &= ~0x81u;
					OBJECT(horse_rider)->x_acceleration = 0;
					OBJECT(horse_rider)->x_speed = 0;
					*p_carry = horse_rider_set_mount_anim(horse_rider);
				}
				else
				{
					*p_carry = 0u;
					if (OBJECT(horse_rider)->angle_offset == 0u)
					{
						if ((*p_action_flags & 0x200u) != 0u)
						{
							OBJECT(horse_rider)->status &= ~0x80u;
							OBJECT(horse_rider)->y_acceleration = 0;
							OBJECT(horse_rider)->y_speed = 0;
							OBJECT(horse_rider)->x_acceleration = 0;
							OBJECT(horse_rider)->x_speed = 0;
							if ((*p_action_flags & 1u) != 0u)
								*p_carry = reset_horse_anim_state(horse_rider);
							else
							{
								*p_facing_direction = 1u;
								probe_x_8_15 = 1u;
								if (OBJECT(horse_rider)->direction == 0u)
								{
									*p_facing_direction = 0x45u;
									probe_x_8_15 = 0x45u;
								}
								spawn_rider_group_plain(horse_rider, p_facing_direction, p_action_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer);
								*p_carry = reset_horse_anim_state(horse_rider);
							}
						}
						else
						{
							spawn_rider_group_with_facing(horse_rider, p_facing_direction, p_action_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer);
							OBJECT(horse_rider)->status |= 0x100u;
							OBJECT(horse_rider)->y_acceleration = 0;
							OBJECT(horse_rider)->y_speed = 0;
							advance_sprite_scroll(horse_rider);
							OBJECT(horse_rider)->status &= ~0x81u;
							OBJECT(horse_rider)->x_acceleration = 0;
							OBJECT(horse_rider)->x_speed = 0;
							*p_carry = horse_rider_set_mount_anim(horse_rider);
						}
					}
					else if ((*p_action_flags & 0x200u) == 0u)
					{
						sprite_index = 0x1Fu;
						player_spawn_first_group(horse_rider, &sprite_index, p_action_flags, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_pointer);
						rider_group_spawn_facing_right(horse_rider, p_facing_direction, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_pointer, p_carry);
						OBJECT(horse_rider)->box_width = 6u;
						OBJECT(horse_rider)->box_height = 0x15u;
						OBJECT(horse_rider)->box_offset_x = 0;
						OBJECT(horse_rider)->box_offset_y = 0;
						OBJECT(horse_rider)->status |= 0x100u;
						OBJECT(horse_rider)->y_acceleration = 0;
						OBJECT(horse_rider)->y_speed = 0;
						advance_sprite_scroll(horse_rider);
						OBJECT(horse_rider)->status &= ~0x81u;
						OBJECT(horse_rider)->x_acceleration = 0;
						OBJECT(horse_rider)->x_speed = 0;
						*p_carry = horse_rider_set_mount_anim(horse_rider);
					}
				}
			}
		}
	}
}

/* Derives the mount animation parameters from the rider's direction byte and resets the horse's
   animation state. */
uint32_t horse_rider_set_mount_anim(uint32_t horse_rider)
{
	OBJECT(horse_rider + 0x80u)->animations = (OBJECT(horse_rider + 0x80u)->animations & 0xFFFFFFu) | ((((uint8_t)OBJECT(horse_rider)->health + 8u) << 3 & 0xFFu) << 24u);
	OBJECT(horse_rider)->direction = ((uint8_t)OBJECT(horse_rider)->health >> 2) + 2u;
	return reset_horse_anim_state(horse_rider);
}

/* Resets the object's animation state by clearing its bytes at offsets 0x12, 0x32, and setting offset
   0x26 from a bit of the byte at offset 0x0B. */
uint32_t reset_horse_anim_state(uint32_t object)
{
	OBJECT(object)->mode = 0u;
	OBJECT(object)->countdown_byte = 0u;
	OBJECT(object)->angle = (((uint8_t)OBJECT(object)->health & 0x10u) + 8u) << 3;
	return 0u;
}

/* Clamps the animation frame value stored at offset 0xF3 and the difference from offset 0xCC to a range
   of 0 to 4, writing the result to offset 0xF5. */
void clamp_horse_anim_frame(uint8_t frame, uint32_t object)
{
	uint8_t previous_frame = 0, sub_step = 0;

	OBJECT(object + 0x80u)->step = frame;
	sub_step = (uint8_t)(OBJECT(object + 0x80u)->animations >> 24u);
	previous_frame = sub_step;
	sub_step -= frame;
	frame -= previous_frame;
	if (frame <= sub_step)
	{
		if (sub_step >= 4u)
			sub_step = 4u;
		OBJECT(object + 0x80u)->sub_step = sub_step;
		second_probe_x_0_15 = previous_frame;
		return;
	}
	if (frame >= 4u)
		frame = 4u;
	OBJECT(object + 0x80u)->sub_step = 0u - frame;
	second_probe_x_0_15 = previous_frame;
}

/* Spawns a player group with fixed sprite data, sets the player's facing direction and animation state,
   then clears the spawn signal. */
void spawn_player_group_with_sprite_data(uint32_t player, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_count_out, uint32_t *p_sprite_attributes, uint32_t *p_count_3_2, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	*p_sprite_data = 0x1120101u;
	probe_x_8_15 = 0x1120101u;
	rider_group_spawn_with_direction(player, p_sprite_data, p_sprite_flags, p_count_out, p_sprite_attributes, p_count_3_2, p_active_flag, p_source_data, p_object_slot, p_source_data_2, p_carry);
	OBJECT(player)->status |= 0x100u;
	OBJECT(player)->angle = 0x40u;
	OBJECT(player)->direction = 2u;
	OBJECT(player)->status &= ~0x81u;
	OBJECT(player)->mode = 0u;
	*p_carry = 0u;
	OBJECT(player)->countdown_byte = 0u;
}

/* Updates the horse rider's state each frame, handling dismount, facing direction, spawn group
   selection, and animation transitions. */
void horse_rider_update_state(uint32_t horse_rider, uint32_t *p_direction_flags, uint32_t *p_state_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry_flag, uint32_t *p_carry)
{
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint8_t dismount_ready = 0, mount_ready = 0;
	uint16_t status_flags = 0, movement_flags = 0, spawn_group_flags = 0, movement_status = 0;

	if (OBJECT(horse_rider)->ride_state == 4u)
	{
		*p_direction_flags &= ~0xFFu;
		clamp_horse_anim_frame(*p_direction_flags, horse_rider);
		OBJECT(horse_rider)->mode = 1u;
		OBJECT(horse_rider)->countdown_byte = 0u;
		*p_carry = apply_scroll_speed_offset(horse_rider);
		return;
	}
	*p_direction_flags = (*p_direction_flags & ~0xFFFFu) | OBJECT(horse_rider)->status;
	*p_state_flags = (*p_state_flags & ~0xFFFFu) | (uint16_t)*p_direction_flags;
	probe_y_0_15 = *p_state_flags;
	status_flags = *p_direction_flags & 0xE804u;
	*p_carry = 0u;
	*p_direction_flags = (*p_direction_flags & ~0xFFFFu) | status_flags;
	probe_x_8_15 = *p_direction_flags;
	if (status_flags == 0u)
	{
		if ((*p_state_flags & 0x10u) != 0u)
		{
			if ((*p_state_flags & 0x200u) == 0u)
			{
				dismount_ready = OBJECT(horse_rider)->mode;
				*p_carry = dismount_ready == 0u;
				if (dismount_ready != 1u)
				{
					horse_rider_tick_if_dismounted(horse_rider, p_direction_flags, &ignored_6, &ignored, p_sprite_flags, p_sprite_count, p_source_data, &ignored_2, &ignored_3, &ignored_4, p_carry_flag, p_carry);
					OBJECT(horse_rider)->ride_state = OBJECT(horse_rider)->start_ride_state;
					*p_direction_flags = (*p_direction_flags & ~0xFFFFu) | 0x13Fu;
					probe_x_8_15 = *p_direction_flags;
					spawn_rider_group_plain(horse_rider, p_direction_flags, &ignored_6, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, p_carry_flag);
					*p_direction_flags = (*p_direction_flags & ~0xFFFFu) | 0x140u;
					probe_x_8_15 = *p_direction_flags;
					rider_group_spawn_facing_left(horse_rider, p_direction_flags, p_state_flags, p_sprite_attributes, p_sprite_flags, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag);
					OBJECT(horse_rider)->direction = 0u;
					horse_rider_reset_after_mount(horse_rider);
					OBJECT(horse_rider)->x_acceleration = 0;
					OBJECT(horse_rider)->x_speed = 0;
					*p_carry = 0u;
					OBJECT(horse_rider)->y_acceleration = 0;
					OBJECT(horse_rider)->y_speed = 0;
				}
			}
		}
		else
		{
			if ((*p_state_flags & 0x20u) != 0u || (OBJECT(horse_rider + 0x80u)->link & 0x80000000u) != 0u)
			{
				player_turn_and_charge(horse_rider, p_direction_flags, p_state_flags, p_sprite_attributes, p_sprite_flags, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag, p_carry);
				return;
			}
			mount_ready = OBJECT(horse_rider)->mode;
			*p_carry = mount_ready == 0u;
			if (mount_ready != 1u)
			{
				if ((*p_state_flags & 8u) != 0u)
				{
					*p_direction_flags = (*p_direction_flags & ~0xFFFFu) | (uint16_t)*p_state_flags;
					movement_flags = *p_direction_flags & 0x402u;
					*p_direction_flags = (*p_direction_flags & ~0xFFFFu) | movement_flags;
					probe_x_8_15 = *p_direction_flags;
					if (movement_flags != 0u)
					{
						OBJECT(horse_rider)->status &= ~0x180u;
						spawn_group_flags = *p_state_flags & 0x200u;
						*p_carry = 0u;
						*p_state_flags = (*p_state_flags & ~0xFFFFu) | spawn_group_flags;
						probe_y_0_15 = *p_state_flags;
						if (spawn_group_flags == 0u)
						{
							OBJECT(horse_rider + 0x80u)->animations &= 0xFFFFFFu;
							spawn_player_group_with_wraparound(horse_rider, p_sprite_flags, p_source_data, p_carry_flag);
							spawn_player_group_alt_sprite(horse_rider, p_direction_flags, p_state_flags, p_sprite_attributes, p_sprite_flags, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag, p_carry);
							return;
						}
					}
					else if ((*p_state_flags & 0x200u) != 0u)
					{
						OBJECT(horse_rider)->x_acceleration = 0;
						OBJECT(horse_rider)->x_speed = 0;
						*p_carry = 0u;
						OBJECT(horse_rider)->y_acceleration = 0;
						OBJECT(horse_rider)->y_speed = 0;
					}
					else
					{
						OBJECT(horse_rider + 0x80u)->animations &= 0xFFFFFFu;
						spawn_player_group_from_direction(horse_rider, p_sprite_flags, p_source_data, p_carry_flag);
						spawn_player_group_alt_sprite(horse_rider, p_direction_flags, p_state_flags, p_sprite_attributes, p_sprite_flags, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag, p_carry);
						OBJECT(horse_rider)->x_acceleration = 0;
						OBJECT(horse_rider)->x_speed = 0;
						*p_carry = 0u;
						OBJECT(horse_rider)->y_acceleration = 0;
						OBJECT(horse_rider)->y_speed = 0;
					}
				}
				else
				{
					if (OBJECT(horse_rider)->angle_offset != 0u)
					{
						if ((*p_state_flags & 0x200u) == 0u)
						{
							if ((*p_state_flags & 0x402u) == 0u)
							{
								count = 1u;
								probe_x_8_15 = 1u;
								spawn_rider_group_plain(horse_rider, &count, p_state_flags, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
								clear_horse_anim_fields(horse_rider);
							}
							else
							{
								count = 0x14u;
								probe_x_8_15 = 0x14u;
								spawn_rider_group_plain(horse_rider, &count, p_state_flags, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
								set_rider_default_hit_box(horse_rider);
							}
							*p_direction_flags = 0x2Eu;
							player_spawn_followup_group(horse_rider, p_direction_flags, p_state_flags, p_sprite_attributes, p_sprite_flags, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag, p_carry);
							OBJECT(horse_rider)->direction = 0u;
							*p_carry = horse_rider_reset_after_mount(horse_rider);
							return;
						}
					}
					else if ((*p_state_flags & 0x200u) != 0u)
					{
						movement_status = *p_state_flags & 0x402u;
						*p_state_flags = (*p_state_flags & ~0xFFFFu) | movement_status;
						probe_y_0_15 = *p_state_flags;
						if (movement_status == 0u)
							clear_horse_anim_fields(horse_rider);
					}
					else
					{
						if (OBJECT(horse_rider)->ride_state != 0u)
						{
							if ((*p_state_flags & 0x402u) != 0u)
							{
								count = 0x46u;
								probe_x_8_15 = 0x46u;
								spawn_rider_group_plain(horse_rider, &count, &ignored_6, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, p_carry_flag);
								set_rider_default_hit_box(horse_rider);
							}
							else
							{
								count = 0x45u;
								probe_x_8_15 = 0x45u;
								spawn_rider_group_plain(horse_rider, &count, &ignored_6, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, p_carry_flag);
								clear_horse_anim_fields(horse_rider);
							}
							OBJECT(horse_rider)->direction = 0u;
							*p_direction_flags = 0x660042u;
							probe_x_8_15 = 0x660042u;
							rider_group_spawn_with_direction(horse_rider, p_direction_flags, p_state_flags, p_sprite_attributes, p_sprite_flags, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag, p_carry);
							horse_rider_tick_if_dismounted(horse_rider, p_direction_flags, p_state_flags, p_sprite_attributes, p_sprite_flags, p_sprite_count, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag, p_carry);
							*p_carry = horse_rider_reset_after_mount(horse_rider);
							return;
						}
						if ((*p_state_flags & 0x402u) == 0u)
						{
							count = 1u;
							probe_x_8_15 = 1u;
							spawn_rider_group_plain(horse_rider, &count, p_state_flags, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
							load_player_sprites_set_state(horse_rider, p_direction_flags, p_state_flags, p_sprite_attributes, p_sprite_flags, p_sprite_count, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag);
							clear_horse_anim_fields(horse_rider);
						}
						else
						{
							count = 0x14u;
							probe_x_8_15 = 0x14u;
							spawn_rider_group_plain(horse_rider, &count, p_state_flags, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
							load_player_sprites_set_state(horse_rider, p_direction_flags, p_state_flags, p_sprite_attributes, p_sprite_flags, p_sprite_count, p_source_data, p_active_flag, p_object_slot, p_source_data_2, p_carry_flag);
							set_rider_default_hit_box(horse_rider);
						}
						advance_sprite_scroll(horse_rider);
						OBJECT(horse_rider)->status &= ~0x181u;
					}
					OBJECT(horse_rider)->status &= ~0x180u;
					OBJECT(horse_rider)->countdown_byte = 0u;
					OBJECT(horse_rider)->angle = 0u;
					OBJECT(horse_rider + 0x80u)->animations &= 0xFFFFFFu;
					*p_carry = 0u;
					OBJECT(horse_rider)->direction = 0u;
				}
			}
		}
	}
}

/* Advances the sprite scroll, then clears the rider's animation state, scroll source, and direction
   flags to prepare for the dismounted state. */
uint32_t horse_rider_reset_after_mount(uint32_t horse_rider)
{
	advance_sprite_scroll(horse_rider);
	OBJECT(horse_rider)->status &= ~0x181u;
	OBJECT(horse_rider)->mode = 1u;
	OBJECT(horse_rider + 0x80u)->animations &= 0xFFFFFFu;
	OBJECT(horse_rider)->countdown_byte = 0u;
	OBJECT(horse_rider)->angle = 0u;
	return 0u;
}

/* Spawns a player group with alternate fixed sprite data, sets the player's facing direction and
   animation state, then clears the spawn signal. */
void spawn_player_group_alt_sprite(uint32_t player, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_count_out, uint32_t *p_sprite_attributes, uint32_t *p_count_3_2, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	*p_sprite_data = 0x10A00FBu;
	probe_x_8_15 = 0x10A00FBu;
	rider_group_spawn_with_direction(player, p_sprite_data, p_sprite_flags, p_count_out, p_sprite_attributes, p_count_3_2, p_active_flag, p_source_data, p_object_slot, p_source_data_2, p_carry);
	OBJECT(player)->angle = 0u;
	OBJECT(player)->direction = 0u;
	OBJECT(player)->status &= ~0x181u;
	OBJECT(player)->mode = 1u;
	*p_carry = 0u;
	OBJECT(player)->countdown_byte = 0u;
}

/* Advances the player's riding animation, then either turns him to face right and spawn a charge group
   or turns him to face left and resets his riding state. */
void player_turn_and_charge(uint32_t player, uint32_t *p_frame_index, uint32_t *p_animation_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint16_t x_speed = 0;

	if (OBJECT(player)->direction != 0u)
		player_handle_riding_frame(player, p_frame_index, p_animation_index, p_sprite_flags, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_source_data_2, p_object_slot);
	*p_carry = check_horse_facing_right(player);
	if (*p_carry)
	{
		OBJECT(player)->status &= ~0xA0u;
		x_speed = 0x200u;
		if ((OBJECT(player)->health & 0x10u) != 0u)
			x_speed = (uint16_t)(0u - x_speed);
		OBJECT(player)->x_speed = x_speed;
		OBJECT(player)->x_acceleration = 0;
		OBJECT(player)->countdown_byte = 0u;
		OBJECT(player + 0x80u)->rest_y_fixed = OBJECT(player)->y_fixed;
		OBJECT(player + 0x80u)->terrain_flags = OBJECT(player)->terrain_flags;
		OBJECT(player)->angle = 0x40u;
		OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0x40000000u;
		OBJECT(player)->direction = 2u;
		player_spawn_group_with_sound(player, p_frame_index, p_animation_index, p_sprite_flags, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_source_data_2, p_object_slot, p_carry);
		return;
	}
	OBJECT(player)->y_speed = 0x180;
	OBJECT(player)->status |= 0x80u;
	OBJECT(player)->status &= 0xEFFFu;
	OBJECT(player)->direction = 0u;
	OBJECT(player)->mode = 1u;
	OBJECT(player + 0x80u)->animations &= 0xFFFFFFu;
	OBJECT(player)->countdown_byte = 0u;
	*p_carry = 0u;
	OBJECT(player)->angle = 0u;
}

/* Loads the player's sprite sequence when it is moving or already spawned, otherwise spawns its first
   group. */
void player_load_sprites_or_spawn(uint32_t player, uint32_t *p_direction, uint32_t *p_flags, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_sprite_table, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	if ((*p_flags & 0x80u) != 0u || (OBJECT(player)->angle_offset != 0u && (OBJECT(player)->status & 0x200u) != 0u))
		horse_rider_load_sprites(player, p_direction, p_sprite_data, p_sprite_table, p_source_data, p_source_data_2);
	else
	{
		*p_direction = 0u;
		player_spawn_first_group(player, p_direction, p_flags, p_sprite_count, p_sprite_attributes, p_count_3, p_active_flag, p_sprite_table, p_source_data, p_source_data_2);
	}
}

/* Loads the player's sprite sequence for the next wave and sets the player state byte to nine. */
void load_player_sprites_set_state(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	player_load_sprites_next_wave(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	OBJECT(player)->sub_step = 9u;
}

/* Reads the player's wave word and either spawns group 0x6E, sets a script pointer when bit seven is
   set, or spawns a follow-up group with a sprite value chosen from the player's state. */
void spawn_player_group_6e_phase(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t ignored = 0;

	*p_animation_link = (*p_animation_link & ~0xFFFFu) | OBJECT(player)->status;
	if (OBJECT(player)->ride_state != 0u)
	{
		probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (*p_animation_link & 0xFFu);
		player_spawn_group_6e(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
		return;
	}
	if ((*p_animation_link & 0x80u) != 0u)
	{
		probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (*p_animation_link & 0xFFu);
		set_script_pointer_from_index(player);
		return;
	}
	*p_sprite_index = 0x24u;
	if (OBJECT(player)->kind == 2u && (OBJECT(player)->target_angle & 2u) != 0u)
		*p_sprite_index = (uint8_t)(*p_sprite_index + 1u);
	player_spawn_followup_group(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &ignored);
}

/* Reads the player's wave word into the full register and either spawns group 0x6E or selects the player
   group facing direction. */
void spawn_player_group_6e_direction(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	*p_animation_link = OBJECT(player)->status;
	probe_y_0_15 = *p_animation_link;
	if (OBJECT(player)->ride_state != 0u)
		player_spawn_group_6e(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	else
		select_rider_group_facing_direction(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
}

/* Spawns a follow-up player group with sprite value 0x2E when the phase counter is set, otherwise spawns
   group 0x6E after ticking the horse rider. */
void player_spawn_group_6e(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t ignored_7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint16_t animation_link_flag = 0;

	if (OBJECT(player)->angle_offset != 0u)
	{
		if ((OBJECT(player)->status & 0x200u) != 0u)
			return;
		*p_sprite_index = (*p_sprite_index & ~0xFFu) | 0x2Eu;
		player_spawn_followup_group(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &ignored_7);
		return;
	}
	animation_link_flag = *p_animation_link & 0x1000u;
	*p_animation_link = (*p_animation_link & ~0xFFFFu) | animation_link_flag;
	probe_y_0_15 = *p_animation_link;
	if (animation_link_flag != 0u)
	{
		return;
	}
	horse_rider_tick_if_dismounted(player, &ignored, &ignored_2, &ignored_3, p_sprite_attributes, p_sprite_count, p_count, &ignored_4, &ignored_5, &ignored_6, p_object_slot, &ignored_7);
	*p_sprite_index = 0x6E0000u;
	probe_x_8_15 = 0x6E0000u;
	rider_group_spawn_with_direction(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &ignored_7);
}

/* Reads the player's wave word and either spawns group 0x6A, updates the facing byte when bit twelve is
   set, sets a script pointer when bit seven is set, or spawns a follow-up group. */
void spawn_player_group_6a_phase(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t ignored = 0;

	*p_animation_link = (*p_animation_link & ~0xFFFFu) | OBJECT(player)->status;
	if (OBJECT(player)->ride_state != 0u)
	{
		probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (*p_animation_link & 0xFFu);
		player_spawn_group_6a(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	}
	else if ((*p_animation_link & 0x1000u) != 0u)
		probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (*p_animation_link & 0xFFu);
	else if ((*p_animation_link & 0x80u) != 0u)
	{
		probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (*p_animation_link & 0xFFu);
		set_script_pointer_from_index(player);
	}
	else
	{
		*p_sprite_index = 0x24u;
		player_spawn_followup_group(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &ignored);
	}
}

/* Reads the player's wave word into the full register and either spawns group 0x6A or selects the player
   group facing direction when bit twelve is clear. */
void spawn_player_group_6a_direction(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	*p_animation_link = OBJECT(player)->status;
	probe_y_0_15 = *p_animation_link;
	if (OBJECT(player)->ride_state != 0u)
		player_spawn_group_6a(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	else if ((*p_animation_link & 0x1000u) == 0u)
		select_rider_group_facing_direction(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
}

/* Spawns a follow-up player group with sprite value 0x2E when the phase counter is set, otherwise spawns
   group 0x6A after ticking the horse rider. */
void player_spawn_group_6a(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t ignored_7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint16_t link_bit = 0;

	if (OBJECT(player)->angle_offset != 0u)
	{
		if ((OBJECT(player)->status & 0x200u) != 0u)
			return;
		*p_sprite_index = (*p_sprite_index & ~0xFFu) | 0x2Eu;
		player_spawn_followup_group(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &ignored_7);
		return;
	}
	link_bit = *p_animation_link & 0x1000u;
	*p_animation_link = (*p_animation_link & ~0xFFFFu) | link_bit;
	probe_y_0_15 = *p_animation_link;
	if (link_bit != 0u)
	{
		return;
	}
	horse_rider_tick_if_dismounted(player, &ignored, &ignored_2, &ignored_3, p_sprite_attributes, p_sprite_count, p_count, &ignored_4, &ignored_5, &ignored_6, p_object_slot, &ignored_7);
	*p_sprite_index = 0x6A0047u;
	probe_x_8_15 = 0x6A0047u;
	rider_group_spawn_with_direction(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &ignored_7);
}

/* Reads the player's wave word and either spawns group 0x72, updates the facing byte when bit twelve is
   set, sets a script pointer when bit seven is set, or spawns a follow-up group. */
void spawn_player_group_72_phase(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t ignored = 0;

	*p_animation_link = (*p_animation_link & ~0xFFFFu) | OBJECT(player)->status;
	if (OBJECT(player)->ride_state != 0u)
	{
		probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (*p_animation_link & 0xFFu);
		player_spawn_group_72(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	}
	else if ((*p_animation_link & 0x1000u) != 0u)
		probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (*p_animation_link & 0xFFu);
	else if ((*p_animation_link & 0x80u) != 0u)
	{
		probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (*p_animation_link & 0xFFu);
		set_script_pointer_from_index(player);
	}
	else
	{
		*p_sprite_index = 0x24u;
		player_spawn_followup_group(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &ignored);
	}
}

/* Reads the player state word and, depending on the phase flag, either spawns the follow-up group or
   selects the player group facing direction. */
void spawn_player_phase_group(uint32_t player, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_spawn_offset)
{
	*p_sprite_index = OBJECT(player)->status;
	probe_y_0_15 = *p_sprite_index;
	if (OBJECT(player)->ride_state != 0u)
		player_spawn_group_72(player, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_offset);
	else if ((*p_sprite_index & 0x1000u) == 0u)
		select_rider_group_facing_direction(player, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_sprite_count, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_offset);
}

/* Spawns a follow-up player group with sprite value 0x2E when the phase counter is set, otherwise spawns
   group 0x72 after ticking the horse rider. */
void player_spawn_group_72(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t ignored_7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint16_t animation_link_high_bit = 0;

	if (OBJECT(player)->angle_offset != 0u)
	{
		if ((OBJECT(player)->status & 0x200u) != 0u)
			return;
		*p_sprite_index = (*p_sprite_index & ~0xFFu) | 0x2Eu;
		player_spawn_followup_group(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &ignored_7);
		return;
	}
	animation_link_high_bit = *p_animation_link & 0x1000u;
	*p_animation_link = (*p_animation_link & ~0xFFFFu) | animation_link_high_bit;
	probe_y_0_15 = *p_animation_link;
	if (animation_link_high_bit != 0u)
	{
		return;
	}
	horse_rider_tick_if_dismounted(player, &ignored, &ignored_2, &ignored_3, p_sprite_attributes, p_sprite_count, p_count, &ignored_4, &ignored_5, &ignored_6, p_object_slot, &ignored_7);
	*p_sprite_index = 0x72004Cu;
	probe_x_8_15 = 0x72004Cu;
	rider_group_spawn_with_direction(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &ignored_7);
}

/* Calls horse_rider_update when the rider's substep is at least 4 and its ride_state is non-zero. */
void horse_rider_tick_if_dismounted(uint32_t horse_rider, uint32_t *p_state_byte, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_source_data_2, uint32_t *p_carry_flag, uint32_t *p_carry)
{
	*p_state_byte = (*p_state_byte & ~0xFFu) | OBJECT(horse_rider)->sub_step;
	*p_state_byte = (*p_state_byte & ~0xFFu) | (uint8_t)(*p_state_byte - 1u);
	*p_carry = (uint8_t)*p_state_byte < 3u;
	if ((uint8_t)*p_state_byte >= 3u)
	{
		*p_carry = 0u;
		if (OBJECT(horse_rider)->ride_state != 0u)
			horse_rider_update(horse_rider, p_state_byte, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_count, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2, p_carry_flag, p_carry);
	}
}

/* When the rider's substep is at least 4, sets its ride_state to start_ride_state and calls
   horse_rider_update. */
void horse_rider_restore_ride_state_and_update(uint32_t horse_rider, uint32_t *p_state_byte, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_source_data_2, uint32_t *p_carry_flag, uint32_t *p_carry)
{
	*p_state_byte = (*p_state_byte & ~0xFFu) | OBJECT(horse_rider)->sub_step;
	*p_state_byte = (*p_state_byte & ~0xFFu) | (uint8_t)(*p_state_byte - 1u);
	*p_carry = (uint8_t)*p_state_byte < 3u;
	if ((uint8_t)*p_state_byte >= 3u)
	{
		OBJECT(horse_rider)->ride_state = OBJECT(horse_rider)->start_ride_state;
		horse_rider_update(horse_rider, p_state_byte, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_count, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2, p_carry_flag, p_carry);
	}
}

/* Computes a script table entry from the object's index field and stores the address, then copies a byte
   into the object. */
void set_script_pointer_from_index(uint32_t object)
{
	OBJECT(object + 0x80u)->table = steve_scripts_36_ADDRESS + (((OBJECT(object + 0x80u)->frame_number - 5u) & 7u) << 2);
	OBJECT(object)->frame_time = (uint8_t)(OBJECT(object)->health >> 8u);
}

/* Loads the low byte of the object's health (its facing byte) into the low byte of direction, zeroes the
   object's x_speed when it differs from the expected direction, and returns the direction. */
uint32_t check_facing_and_stop_x_speed(uint8_t expected_direction, uint32_t direction, uint32_t object)
{
	direction = (direction & ~0xFFu) | (uint8_t)OBJECT(object)->health;
	if ((uint8_t)direction != expected_direction)
		OBJECT(object)->x_speed = 0;
	return direction;
}

/* Reads the player's facing direction, picks a script table, calls spawn_player_group, and sets the
   player's animation timing fields. */
void spawn_player_group_from_direction(uint32_t player, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data_2)
{
	uint8_t forward_offset_byte = 0;
	uint16_t backward_offset = 0, direction_offset = 0, facing_frame_base = 0, frame_base = 0;
	uint32_t direction_index = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, script_table_address = 0;
	uint32_t stack = 0, saved_facing_frame_base = 0, saved_direction_index = 0;

	direction_index = OBJECT(player + 0x80u)->frame_number;
	direction_offset = (uint16_t)(direction_index - 0x11Eu);
	if (direction_offset < 8u)
	{
		frame_base = 0xCDu;
		if ((OBJECT(player)->target_angle & 2u) != 0u)
			frame_base = 0x12Fu;
		direction_index = (uint16_t)(direction_offset + frame_base);
	}
	script_table_address = steve_scripts_81_ADDRESS;
	facing_frame_base = 0x12Fu;
	backward_offset = 0xCDu;
	if ((OBJECT(player)->target_angle & 2u) == 0u && (OBJECT(player)->kind != 2u || (uint8_t)(OBJECT(player + 0x80u)->animations >> 24u) != 0xE0u))
	{
		script_table_address = horse_rider_left_loop_script_ADDRESS;
		facing_frame_base = 0xCDu;
		backward_offset = 0x12Fu;
	}
	if ((uint16_t)(direction_index - facing_frame_base) >= 8u)
		direction_index = (uint16_t)(direction_index - backward_offset + facing_frame_base);
	probe_y_0_15 = (uint8_t)(OBJECT(player)->health >> 8u);
	saved_direction_index = direction_index;
	saved_facing_frame_base = facing_frame_base;
	stack = script_table_address;
	probe_x_8_15 = direction_index;
	spawn_rider_first_members(player, &direction_index, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
	forward_offset_byte = saved_facing_frame_base;
	OBJECT(player)->table = stack + (((saved_direction_index - forward_offset_byte + 1u) & 7u) << 2);
	OBJECT(player)->box_width = 8u;
	OBJECT(player)->box_height = 0xBu;
	OBJECT(player)->box_offset_x = 0;
	OBJECT(player)->box_offset_y = 0x21;
	second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | (forward_offset_byte & 0xFFu);
}

/* Reads the player's facing direction with wrapping, calls spawn_player_group, and sets the player's
   animation timing fields using a different script table. */
void spawn_player_group_wrap_direction(uint32_t player, uint32_t *p_direction, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data_2)
{
	uint16_t wrap_threshold = 0, wrapped_direction = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	*p_direction = (*p_direction & ~0xFFFFu) | OBJECT(player + 0x80u)->frame_number;
	wrap_threshold = 0xCDu;
	second_probe_x_0_15 = 0xCDu;
	if ((OBJECT(player)->target_angle & 2u) != 0u)
	{
		wrap_threshold = 0x12Fu;
		second_probe_x_0_15 = 0x12Fu;
	}
	wrapped_direction = (uint16_t)(*p_direction - wrap_threshold);
	if (wrapped_direction < 8u)
		*p_direction = (*p_direction & ~0xFFFFu) | (uint16_t)(wrapped_direction + 0x11Eu);
	probe_y_0_15 = (uint8_t)(OBJECT(player)->health >> 8u);
	probe_x_8_15 = *p_direction;
	spawn_rider_first_members(player, p_direction, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
	*p_direction = (*p_direction & ~0xFFFFu) | OBJECT(player + 0x80u)->frame_number;
	*p_direction = (*p_direction & ~0xFFFFu) | (uint16_t)(*p_direction - 0x11Eu);
	*p_direction = (*p_direction & ~0xFFFFu) | (uint16_t)(*p_direction + 1u);
	*p_direction = *p_direction & ~0xFFF8u;
	*p_direction = (*p_direction & ~0xFFFFu) | (uint16_t)(*p_direction << 2);
	OBJECT(player)->table = steve_scripts_74_ADDRESS + (uint16_t)*p_direction;
	OBJECT(player)->box_width = 8u;
	OBJECT(player)->box_height = 6u;
	OBJECT(player)->box_offset_x = 2;
	OBJECT(player)->box_offset_y = 0x12;
}

/* Reads the next object's frame number, wraps it between two ranges of frames chosen by target_angle bit
   2, start_ride_state and the facing byte, and spawns a plain player group with that frame. */
void spawn_player_group_with_wraparound(uint32_t player, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data_2)
{
	uint16_t wraparound_base = 0, wraparound_offset = 0;
	uint32_t current_frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	current_frame = OBJECT(player + 0x80u)->frame_number;
	wraparound_base = 0x12Du;
	wraparound_offset = 0xCBu;
	if ((OBJECT(player)->target_angle & 2u) == 0u && (OBJECT(player)->start_ride_state != 2u || (uint8_t)(OBJECT(player + 0x80u)->animations >> 24u) != 0xE0u))
	{
		wraparound_base = 0xCBu;
		wraparound_offset = 0x12Du;
	}
	if ((uint16_t)(current_frame - wraparound_base) >= 2u)
		current_frame = (uint16_t)(current_frame - wraparound_offset + wraparound_base);
	probe_x_8_15 = current_frame;
	second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | (wraparound_base & 0xFFu);
	spawn_rider_group_plain(player, &current_frame, &ignored, &ignored_2, p_sprite_attributes, p_count_3, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
}

/* Draws the background scroll layer unless the stage number is 3, in which case it finds the closest
   sprite for the target instead. */
void draw_scroll_or_find_sprite(uint32_t scroll_object, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_result_carry, uint32_t *p_carry)
{
	if (stage_number != 3u)
		draw_background_scroll_layer(scroll_object, p_tile_index, p_tile_offset, p_scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, p_result_carry, p_carry);
	else
		find_closest_sprite_for_target(scroll_object, p_tile_index, p_scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, p_carry);
}

/* When the player is active, calls player_countdown_spawn_projectile and adjusts vertical speed on the
   last two frames; otherwise clears the player's active flag. */
void player_projectile_and_vertical_step(uint16_t direction, uint32_t player, uint32_t *p_vertical_speed, uint32_t *p_attack_timer, uint32_t *p_sprite_flags, uint32_t *p_sound_data, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	if (OBJECT(player)->angle_offset != 0u && (OBJECT(player)->status & 0x200u) != 0u)
	{
		*p_carry = 0u;
		OBJECT(player)->status &= ~0x80u;
		return;
	}
	direction = (direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	OBJECT(player)->x_speed = direction;
	player_countdown_spawn_projectile(player, p_attack_timer, p_sprite_flags, p_sound_data, p_source_data_2);
	OBJECT(player)->y_speed = 0;
	*p_vertical_speed = (*p_vertical_speed & ~0xFFFFu) | OBJECT(player)->terrain_flags;
	*p_vertical_speed = *p_vertical_speed & ~0xFFF8u;
	*p_vertical_speed = (*p_vertical_speed & ~0xFFFFu) | (uint16_t)(*p_vertical_speed - 1u);
	probe_y_0_15 = *p_vertical_speed;
	*p_carry = (uint16_t)*p_vertical_speed == 0u;
	if ((uint16_t)*p_vertical_speed == 1u)
	{
		*p_vertical_speed = 0xFE80u;
		set_object_vertical_speed(player, p_vertical_speed, p_carry);
		return;
	}
	if ((uint16_t)*p_vertical_speed != 0u)
	{
		return;
	}
	*p_vertical_speed = 0x180u;
	set_object_vertical_speed(player, p_vertical_speed, p_carry);
}

/* Counts down the player's attack timer each frame and, when it reaches zero, spawns a projectile and
   plays a sound. */
void player_countdown_spawn_projectile(uint32_t player, uint32_t *p_sprite_flags, uint32_t *p_sprite_priority, uint32_t *p_sound_number, uint32_t *p_sound_data)
{
	uint8_t x_high_byte = 0;
	uint16_t y_high_byte = 0;
	uint32_t ignored = 0;
	uint8_t countdown_byte = 0;

	if ((OBJECT(player)->terrain_flags & 7u) != 4u)
		return;
	countdown_byte = OBJECT(player)->countdown_byte;
	OBJECT(player)->countdown_byte = countdown_byte - 1u;
	if (countdown_byte != 1u)
		return;
	x_high_byte = 0x80u;
	probe_x_8_15 = 0x80u;
	y_high_byte = 0xCu;
	spawn_player_projectile_type2(x_high_byte, y_high_byte, player, p_sprite_flags, p_sprite_priority, &ignored, p_sound_data);
	OBJECT(player)->countdown_byte = 0xCu;
	*p_sound_number = 0x14u;
	*p_sound_data = queue_or_play_sound(*p_sound_number, *p_sound_data);
}

/* Adds the stored scroll speed to the object's scroll position and resets the scroll source to the
   default value. */
uint32_t advance_sprite_scroll(uint32_t object)
{
	uint16_t scroll_amount = 0;

	scroll_amount = (uint16_t)(OBJECT(object + 0x80u)->tile_position + 0x21u);
	OBJECT(object)->y += scroll_amount;
	OBJECT(object + 0x80u)->tile_position = 0xFFDFu;
	probe_x_8_15 = scroll_amount;
	return 0u;
}

/* Places the object at its target's position plus a signed x and y offset read from a table indexed by
   the facing byte, and links the target back to the object. */
uint32_t apply_scroll_speed_offset(uint32_t object)
{
	uint16_t facing_table_index = 0, y = 0, y_offset = 0;
	uint32_t object_2 = 0, position_offset_pointer = 0;

	facing_table_index = ((uint8_t)(OBJECT(object + 0x80u)->animations >> 24u) >> 3) & 0x1Eu;
	object_2 = OBJECT(object + 0x80u)->target;
	OBJECT(object_2)->link = object;
	position_offset_pointer = rider_mount_point_offsets_ADDRESS + facing_table_index;
	OBJECT(object)->x = OBJECT(object_2)->x + MOUNT_POINT_OFFSET(position_offset_pointer)->x_offset;
	position_offset_pointer++;
	y_offset = (uint16_t)MOUNT_POINT_OFFSET(position_offset_pointer - 0x1u)->y_offset;
	y = (uint16_t)(OBJECT(object_2)->y + y_offset);
	OBJECT(object)->y = y;
	script_arguments = position_offset_pointer;
	probe_x_8_15 = y_offset;
	probe_y_0_15 = y & 0xFFu;
	return 0u;
}

/* Looks up sprite data and flags from a table indexed by the player's state, applies flip and priority,
   then spawns a player group facing right. */
void spawn_player_group_with_phase_data(uint32_t player, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_count_out, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint16_t flags = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, phase_entry = 0;

	phase_entry = player_phase_angle_poses_ADDRESS + (((uint8_t)(OBJECT(player + 0x80u)->animations >> 24u) >> 2) & 0x3Cu);
	flags = PLAYER_ANGLE_POSE(phase_entry)->flags;
	phase_entry += 2u;
	set_sprite_flip_priority(flags, player);
	*p_sprite_data = PLAYER_ANGLE_POSE(phase_entry - 0x2u)->sprite;
	probe_x_8_15 = *p_sprite_data;
	spawn_rider_group_plain(player, p_sprite_data, p_sprite_flags, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
	rider_group_spawn_facing_right(player, p_sprite_data, p_count_out, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2, p_carry);
	script_arguments = phase_entry;
}

/* Stores the low byte of flags into the player's health low byte and, when flags bit 15 is set, sets
   contact_mask bit 8 on the five following objects and gives them a draw_order taken from the next
   object's box_width, with the player using half its target's draw_order; otherwise it clears that
   contact_mask bit and restores the player's own draw_order. */
void set_sprite_flip_priority(uint16_t flags, uint32_t object)
{
	uint8_t box_width = 0;

	if ((flags & 0x8000u) != 0u)
	{
		OBJECT(object)->health = (OBJECT(object)->health & 0xFF00u) | (flags & 0xFFu);
		OBJECT(object + 0x80u)->contact_mask |= 8u;
		OBJECT(object + 0x100u)->contact_mask |= 8u;
		OBJECT(object + 0x180u)->contact_mask |= 8u;
		OBJECT(object + 0x200u)->contact_mask |= 8u;
		OBJECT(object + 0x280u)->contact_mask |= 8u;
		box_width = (uint8_t)(OBJECT(object + 0x80u)->box_width >> 8u);
		OBJECT(object + 0x80u)->draw_order = box_width;
		OBJECT(object + 0x100u)->draw_order = box_width;
		OBJECT(object + 0x180u)->draw_order = box_width;
		OBJECT(object + 0x200u)->draw_order = box_width;
		OBJECT(object + 0x280u)->draw_order = box_width;
		OBJECT(object)->draw_order = OBJECT(OBJECT(object + 0x80u)->target)->draw_order >> 1;
		return;
	}
	OBJECT(object)->health = (OBJECT(object)->health & 0xFF00u) | (flags & 0xFFu);
	OBJECT(object + 0x80u)->contact_mask &= ~8u;
	OBJECT(object + 0x100u)->contact_mask &= ~8u;
	OBJECT(object + 0x180u)->contact_mask &= ~8u;
	OBJECT(object + 0x200u)->contact_mask &= ~8u;
	OBJECT(object + 0x280u)->contact_mask &= ~8u;
	OBJECT(object)->draw_order = (uint8_t)(OBJECT(object + 0x80u)->box_width >> 8u);
}

/* Sets the player's state for entering from the right, then calls player_stage_enter_action and
   reset_object_combat_state. */
void player_enter_right(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	OBJECT(player)->counter = 0x11u;
	OBJECT(player)->status |= 0x4000u;
	OBJECT(player)->terrain_flags &= 0xEFFFu;
	OBJECT(player + 0x80u)->delay = 0x280u;
	OBJECT(player + 0x80u)->goal_position = OBJECT(player)->y + 8u;
	player_stage_enter_action(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	*p_carry = reset_object_combat_state(player);
}

/* Clears the sprite index and animation link, sets the scroll index to two, and calls
   player_reappear_with_group to reposition the player and spawn a group. */
void player_reappear_setup_group(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	*p_sprite_index = 0u;
	*p_animation_link = 0u;
	second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | 2u;
	player_reappear_with_group(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
}

/* Spawns a rider group around the player only when the player is not already in the process of spawning
   one. */
void player_spawn_riders_if_ready(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	if ((OBJECT(player)->move_flags & 0x20u) == 0u)
	{
		*p_sprite_index = 0u;
		probe_x_8_15 = 0u;
		player_spawn_rider_group(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
	}
}

/* Spawns the rider group with an x speed of 0x200, or with 0 when layer A's scroll flag bit 8 is set,
   scroll_direction_flags bit 1 is clear and the player's y_fixed has reached its limit. */
void player_spawn_riders_with_flags(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	*p_spawn_flags = (*p_spawn_flags & ~0xFFFFu) | 0x200u;
	probe_x_8_15 = *p_spawn_flags;
	if ((layer_a_scroll_flags & 8u) == 0u || (scroll_direction_flags & 1u) != 0u || OBJECT(player)->y_fixed < 0xC90000u)
	{
		player_spawn_rider_group(player, p_spawn_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, p_carry);
		return;
	}
	*p_spawn_flags &= ~0xFFFFu;
	probe_x_8_15 = *p_spawn_flags;
	player_spawn_rider_group(player, p_spawn_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, p_carry);
}

/* Sets the player's facing to a second direction variant and then spawns its rider group. */
void set_direction_two_and_spawn(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	set_object_direction_two(player);
	clear_state_and_spawn_riders(player, p_spawn_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, p_carry);
}

/* Sets the player to face left and then spawns its rider group. */
void set_facing_left_and_spawn(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	set_object_facing_left(player);
	clear_state_and_spawn_riders(player, p_spawn_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, p_carry);
}

/* Clears the player's byte at offset 0xB, sets the spawn flags to 0x200, and then spawns its rider
   group. */
void clear_state_and_spawn_riders(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	*p_spawn_flags = 0x200u;
	OBJECT(player)->health &= 0xFF00u;
	second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | 1u;
	player_reappear_center_right(player, p_spawn_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, p_carry);
}

/* Spawns the rider group with an x speed of -512 (leftward), or with 0 when layer A's scroll flag bit 8
   is set, scroll_direction_flags bit 1 is set and the player's y_fixed has reached its limit. */
void spawn_riders_with_direction_check(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	*p_spawn_flags = (*p_spawn_flags & ~0xFFFFu) | 0xFE00u;
	probe_x_8_15 = *p_spawn_flags;
	if ((layer_a_scroll_flags & 8u) == 0u || (scroll_direction_flags & 1u) == 0u || OBJECT(player)->y_fixed < 0xC90000u)
	{
		player_spawn_rider_group(player, p_spawn_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, p_carry);
		return;
	}
	*p_spawn_flags &= ~0xFFFFu;
	probe_x_8_15 = *p_spawn_flags;
	player_spawn_rider_group(player, p_spawn_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, p_carry);
}

/* Spawns a group of riders or guards around the player, resetting its scroll and throw state, playing a
   sound, and firing a projectile when facing right. */
void player_spawn_rider_group(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	bool position_in_spawn_range = false;
	uint8_t sound_byte = 0;
	uint16_t base_script_index = 0, current_script_index = 0, health_phase_index = 0, next_script_index = 0, projectile_offset_max = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, projectile_direction_table = 0, script_starts_by_character = 0, script_table_pointer = 0, spawn_offset_y = 0;
	uint32_t stack = 0, saved_script_index = 0, saved_frame_time = 0, saved_spawn_offset_y = 0;

	clear_object_walk_counter(player);
	if ((OBJECT(player)->move_flags & 8u) == 0u)
	{
		if ((OBJECT(player)->move_flags & 1u) == 0u || (OBJECT(player)->status & 0x200u) == 0u)
		{
			*p_spawn_flags = (*p_spawn_flags & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			OBJECT(player)->x_speed = *p_spawn_flags;
			OBJECT(player)->countdown_byte = 0u;
			OBJECT(player)->status |= 2u;
			OBJECT(player)->status &= ~0x181u;
			OBJECT(player)->counter = 1u;
			player_spawn_group_with_sound(player, p_spawn_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, p_carry);
			return;
		}
		*p_spawn_flags = (*p_spawn_flags & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		OBJECT(player + 0x80u)->countdown = *p_spawn_flags;
		OBJECT(player)->animation = 1u;
		*p_carry = 0u;
		OBJECT(player)->counter = 0x1Au;
		return;
	}
	*p_spawn_flags = (*p_spawn_flags & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	OBJECT(player)->x_speed = *p_spawn_flags;
	OBJECT(player)->x_acceleration = 0;
	OBJECT(player)->countdown_byte = 0u;
	if ((OBJECT(player)->move_flags & 1u) != 0u)
	{
		current_script_index = 0x107u;
		script_table_pointer = player_rider_script_starts_first_ADDRESS;
		projectile_offset_max = 0x11Au;
		second_probe_x_0_15 = 0x11Au;
		projectile_direction_table = player_rider_script_starts_first_facing_ADDRESS;
		script_arguments = player_rider_script_starts_first_facing_ADDRESS;
		next_script_index = (uint16_t)(OBJECT(player)->start_health - 0xECu);
		position_in_spawn_range = next_script_index < 3u;
		if (!position_in_spawn_range)
		{
			current_script_index = 0x104u;
			script_table_pointer = player_rider_script_starts_second_ADDRESS;
			projectile_offset_max = 0x116u;
			second_probe_x_0_15 = 0x116u;
			projectile_direction_table = player_rider_script_starts_second_facing_ADDRESS;
			script_arguments = player_rider_script_starts_second_facing_ADDRESS;
			next_script_index -= 0x90u;
			position_in_spawn_range = next_script_index < 3u;
			if (!position_in_spawn_range)
			{
				current_script_index = 0xE3u;
				script_table_pointer = player_rider_script_starts_third_ADDRESS;
				projectile_offset_max = 0xEFu;
				second_probe_x_0_15 = 0xEFu;
				projectile_direction_table = player_rider_script_starts_third_facing_ADDRESS;
				script_arguments = player_rider_script_starts_third_facing_ADDRESS;
				next_script_index -= 3u;
				position_in_spawn_range = next_script_index < 3u;
			}
		}
		if (position_in_spawn_range)
		{
			if ((OBJECT(player)->target_angle & 2u) != 0u)
			{
				current_script_index = projectile_offset_max;
				script_table_pointer = projectile_direction_table;
			}
			saved_script_index = current_script_index;
			stack = script_table_pointer;
			saved_spawn_offset_y = (uint16_t)(next_script_index + current_script_index);
			saved_frame_time = OBJECT(player)->frame_time;
			spawn_player_group_from_direction(player, p_sprite_attributes, p_active_flag, p_carry_data);
			spawn_offset_y = saved_spawn_offset_y;
			probe_x_8_15 = spawn_offset_y;
			probe_y_0_15 = saved_frame_time;
			spawn_rider_group_continuation(player, &spawn_offset_y, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_carry_data, p_carry);
			base_script_index = saved_script_index;
			script_starts_by_character = stack;
			if (OBJECT(player)->frame_time != 0u)
			{
				health_phase_index = (uint16_t)(OBJECT(player)->start_health - base_script_index);
				health_phase_index = (health_phase_index & ~0xFFu) | (uint8_t)(health_phase_index + 1u);
				if ((uint8_t)health_phase_index == 3u)
					health_phase_index = 0u;
				OBJECT(player + 0x80u)->table = PLAYER_CHARACTER_SCRIPT_STARTS(script_starts_by_character + (OBJECT(player)->kind & 3u) * 0x4u) + (int16_t)(health_phase_index << 2);
			}
		}
	}
	sound_byte = 0x1Cu;
	*p_carry_data = queue_or_play_sound(sound_byte, *p_carry_data);
	OBJECT(player)->status |= 2u;
	OBJECT(player)->status &= ~0x181u;
	OBJECT(player)->counter = 0x16u;
	OBJECT(player)->y_speed = 0x480;
	OBJECT(player)->y_acceleration = -0x40;
	OBJECT(player + 0x80u)->rest_y_fixed = OBJECT(player)->y_fixed;
	OBJECT(player + 0x80u)->terrain_flags = OBJECT(player)->terrain_flags;
	*p_spawn_flags = 0x12D00CBu;
	probe_x_8_15 = 0x12D00CBu;
	spawn_player_group_with_special_flip(player, p_spawn_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_carry_data);
	spawn_player_group_with_position(player, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data);
	clear_player_shot_type_a(player);
	player_fire_projectile(player, p_sprite_index, p_sprite_attributes, p_count, p_carry_data);
	OBJECT(player)->box_width = 0xAu;
	OBJECT(player)->box_height = 0xAu;
	OBJECT(player)->box_offset_x = -8;
	*p_carry = 0u;
	OBJECT(player)->box_offset_y = 0x2A;
}

/* Sets the player's facing to a third direction variant and then spawns its rider group. */
void set_direction_three_and_spawn(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	set_object_direction_three(player);
	player_face_right_reappear(player, p_spawn_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, p_carry);
}

/* Sets the player to face right and then spawns its rider group. */
void set_facing_right_and_spawn(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	set_object_facing_right(player);
	player_face_right_reappear(player, p_spawn_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, p_carry);
}

/* Sets the spawn speed to -512 and the low byte of the player's health to 0x10, then reappears the
   player through player_reappear_center_right. */
void player_face_right_reappear(uint32_t player, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	*p_x_position = 0xFE00u;
	OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | 0x10u;
	second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | 1u;
	player_reappear_center_right(player, p_x_position, p_y_position, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_source_data, p_object_slot, p_carry_data, p_carry);
}

/* Resets the object's walk or action counter at offset 0x2C to zero if it equals four. */
void clear_object_walk_counter(uint32_t object)
{
	if (OBJECT(object)->ride_state == 4u)
		OBJECT(object)->ride_state = 0u;
}

/* During the boss fight it dispatches the wave-spawning sub-state; when the game state equals 2 it
   checks player input and forces the decrement phase if a button is pressed. */
void update_boss_wave_state(uint32_t *p_wave_entity, uint32_t *p_spawn_delay, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_wave_table)
{
	uint32_t spawn_delay = *p_spawn_delay;
	uint8_t sound_byte = 0;
	uint32_t input_flags = 0;

	if (boss_encounter_state != 2u)
	{
		switch (scene_subsubstep)
		{
		case 0:
			spawn_boss_wave_group(p_wave_entity, &spawn_delay, p_speed_x, p_speed_y, p_wave_table);
			break;
		case 1:
			update_boss_wave_spawner(p_wave_entity, &spawn_delay, p_speed_x, p_speed_y, p_wave_table);
			break;
		case 2:
			countdown_wave_spawn_timer();
			break;
		case 3:
			trigger_boss_spawn_sound();
			break;
		case 4:
			decrement_global_counter();
			break;
		}
	}
	else
	{
		update_player23_input_flags(&input_flags, &spawn_delay);
		*p_speed_x = (*p_speed_x & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		if ((uint8_t)probe_y_0_15 != 0u || (uint8_t)input_flags != 0u || (uint8_t)spawn_delay != 0u || (uint8_t)*p_speed_x != 0u)
		{
			if (scene_subsubstep < 4u)
			{
				sound_byte = 0xFEu;
				queue_or_play_sound(sound_byte, 0u);
				substep_timer = 0x70u;
				scene_subsubstep = 4u;
			}
		}
		else
		{
			switch (scene_subsubstep)
			{
			case 0:
				spawn_boss_wave_group(p_wave_entity, &spawn_delay, p_speed_x, p_speed_y, p_wave_table);
				break;
			case 1:
				update_boss_wave_spawner(p_wave_entity, &spawn_delay, p_speed_x, p_speed_y, p_wave_table);
				break;
			case 2:
				countdown_wave_spawn_timer();
				break;
			case 3:
				trigger_boss_spawn_sound();
				break;
			case 4:
				decrement_global_counter();
				break;
			}
		}
	}
	*p_spawn_delay = (*p_spawn_delay & 0xFFFF0000u) | (spawn_delay & 0xFFFFu);
}

/* Activates the four boss sprites, spawns the first wave of enemies from the wave entity, sets a spawn
   delay, and plays a sound. */
void spawn_boss_wave_group(uint32_t *p_wave_entity, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_table_address)
{
	uint8_t sound_byte = 0;
	uint32_t enemy = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, sound_id = 0, wave_entity = 0;

	boss_encounter_state = 1u;
	enemy = SPRITE_RAM + 0x1C80u;
	set_enemy_state_to_five(enemy);
	enemy = SPRITE_RAM + 0x1F80u;
	set_enemy_state_to_five(enemy);
	enemy = SPRITE_RAM + 0x2280u;
	set_enemy_state_to_five(enemy);
	nearby_player = SPRITE_RAM + 0x2580u;
	enemy = SPRITE_RAM + 0x2580u;
	set_enemy_state_to_five(enemy);
	substep_timer = 1u;
	boss_helper_count = 0u;
	scene_subsubstep++;
	wave_entity = shared_object;
	*p_wave_entity = wave_entity;
	if (wave_entity == 0u)
	{
		boss_encounter_state = 0u;
		return;
	}
	sound_id = boss_wave_group_type_minus_110_step_ADDRESS;
	spawn_wave_from_entity(wave_entity, p_wave_entity, p_spawn_data, p_speed_x, p_speed_y, &ignored, &ignored_2, &ignored_3, p_table_address, &sound_id);
	subsubstep_timer = 0x14u;
	sound_byte = 0x8Bu;
	queue_or_play_sound(sound_byte, sound_id);
}

/* Sets the enemy's state byte at offset 0x31 to 5 and its byte at offset 0x35 to 0x5B when the enemy is
   active. */
void set_enemy_state_to_five(uint32_t enemy)
{
	if (OBJECT(enemy)->flags != 0u)
	{
		OBJECT(enemy)->state = 5u;
		OBJECT(enemy)->counter = 0x5Bu;
	}
}

/* Counts down the spawn delay, spawns the next boss wave when it expires, and cycles through three wave
   groups before advancing the boss phase counter. */
void update_boss_wave_spawner(uint32_t *p_command_stream, uint32_t *p_wave_state, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_table_address)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, spawned_boss_object = 0, table_address = 0;
	uint8_t substep_countdown = 0;

	spawn_boss_delayed_wave(p_command_stream, p_wave_state, p_speed_x, p_speed_y, p_table_address);
	substep_countdown = substep_timer;
	substep_timer = substep_countdown - 1u;
	if (substep_countdown == 1u)
	{
		spawned_boss_object = shared_object;
		*p_command_stream = spawned_boss_object;
		if (spawned_boss_object == 0u)
			boss_encounter_state = 0u;
		else
		{
			table_address = child_script_05b34e_ADDRESS;
			spawn_wave_from_entity(spawned_boss_object, p_command_stream, p_wave_state, p_speed_x, p_speed_y, &ignored, &ignored_2, &ignored_3, p_table_address, &table_address);
			substep_timer = 0x20u;
			boss_helper_count++;
			if (boss_helper_count == 3u)
			{
				boss_helper_count = 0u;
				substep_timer = 0x14u;
				subsubstep_timer = 0x14u;
				scene_subsubstep++;
			}
		}
	}
}

/* Counts down a spawn delay and when it reaches one, spawns the next wave of enemies from the wave
   entity. */
void spawn_boss_delayed_wave(uint32_t *p_wave_entity, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_table_address)
{
	uint32_t entity = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;
	uint8_t remaining = 0;

	if (subsubstep_timer == 0u)
		return;
	remaining = subsubstep_timer;
	subsubstep_timer = remaining - 1u;
	if (remaining != 1u)
		return;
	entity = shared_object;
	table_address = boss_delayed_wave_type_minus_113_step_ADDRESS;
	spawn_wave_from_entity(entity, p_wave_entity, p_spawn_data, p_speed_x, p_speed_y, &ignored, &ignored_2, &ignored_3, p_table_address, &table_address);
}

/* Unused: Counts down a spawn delay and when it reaches one, plays a sound. */
void countdown_spawn_delay_and_play_sound(void)
{
	uint8_t sound_byte = 0;
	uint8_t delay_remaining = 0;

	if (subsubstep_timer != 0u)
	{
		delay_remaining = subsubstep_timer;
		subsubstep_timer = delay_remaining - 1u;
		if (delay_remaining == 1u)
		{
			sound_byte = 0x8Bu;
			queue_or_play_sound(sound_byte, 0u);
		}
	}
}

/* Counts down a spawn timer and when it reaches one, plays a sound and increments a wave counter. */
void countdown_wave_spawn_timer(void)
{
	uint8_t sound_byte = 0;
	uint8_t current_substep = 0;

	current_substep = substep_timer;
	substep_timer = current_substep - 1u;
	if (current_substep == 1u)
	{
		sound_byte = 0x68u;
		queue_or_play_sound(sound_byte, 0u);
		scene_subsubstep++;
	}
}

/* When a boss spawn flag is set, plays a sound and resets the spawn timer and wave counter. */
void trigger_boss_spawn_sound(void)
{
	uint8_t sound_byte = 0;

	if (boss_helper_count != 0u)
	{
		sound_byte = 0xFEu;
		queue_or_play_sound(sound_byte, 0u);
		substep_timer = 0x70u;
		scene_subsubstep = 4u;
	}
}

/* Decrements a global counter and clears a separate flag variable when the counter reaches 1. */
void decrement_global_counter(void)
{
	uint8_t saved_substep_timer = 0;

	saved_substep_timer = substep_timer;
	substep_timer = saved_substep_timer - 1u;
	if (saved_substep_timer == 1u)
		boss_encounter_state = 0u;
}

/* Activates the boss sprites with offset values in phase zero or clears the active sprite flag in phase
   one, based on the current boss phase counter. */
void process_boss_group_state(void)
{
	switch (scene_subsubstep)
	{
	case 0:
		activate_boss_with_offset();
		return;
	case 1:
		clear_active_sprite_flag();
		return;
	}
}

/* Sets the four boss sprites to an active state with offset-based values, increments the wave counter,
   and plays a sound. */
void activate_boss_with_offset(void)
{
	uint8_t sound_byte = 0;
	uint32_t enemy = 0;

	enemy = SPRITE_RAM + 0x1C80u;
	set_enemy_state_with_offset(enemy);
	enemy = SPRITE_RAM + 0x1F80u;
	set_enemy_state_with_offset(enemy);
	enemy = SPRITE_RAM + 0x2280u;
	set_enemy_state_with_offset(enemy);
	nearby_player = SPRITE_RAM + 0x2580u;
	enemy = SPRITE_RAM + 0x2580u;
	set_enemy_state_with_offset(enemy);
	scene_subsubstep++;
	sound_byte = 0x95u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Sets the enemy's state byte at offset 0x31 to 5 and its byte at offset 0x35 to 0x3C or 0x3F depending
   on whether the byte at offset 0xC1 is zero. */
void set_enemy_state_with_offset(uint32_t enemy)
{
	uint8_t counter = 0;

	if (OBJECT(enemy)->flags == 0u)
		return;
	counter = 0x3Cu;
	if ((uint8_t)(OBJECT(enemy + 0x80u)->link >> 16u) == 0u)
		counter = 0x3Fu;
	OBJECT(enemy)->state = 5u;
	OBJECT(enemy)->counter = counter;
}

/* Walks the four boss sprite slots, leaving nearby_player on the first one still active (counter not
   0x28), and clears boss_encounter_state when none is. */
void clear_active_sprite_flag(void)
{
	uint32_t carry = 0;
	uint32_t object = 0;

	nearby_player = SPRITE_RAM + 0x1C80u;
	object = SPRITE_RAM + 0x1C80u;
	carry = check_sprite_active(object);
	if (carry == 0u)
	{
		nearby_player = SPRITE_RAM + 0x1F80u;
		object = SPRITE_RAM + 0x1F80u;
		carry = check_sprite_active(object);
		if (carry == 0u)
		{
			nearby_player = SPRITE_RAM + 0x2280u;
			object = SPRITE_RAM + 0x2280u;
			carry = check_sprite_active(object);
			if (carry == 0u)
			{
				nearby_player = SPRITE_RAM + 0x2580u;
				object = SPRITE_RAM + 0x2580u;
				carry = check_sprite_active(object);
				if (carry == 0u)
					boss_encounter_state = 0u;
			}
		}
	}
}

/* Returns 1 when the object is active and its counter is not 0x28, otherwise 0. */
uint32_t check_sprite_active(uint32_t object)
{
	if (OBJECT(object)->flags == 0u)
		return 0u;
	if (OBJECT(object)->counter != 0x28u)
		return 1u;
	return 0u;
}
