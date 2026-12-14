/**
 *    Name:        engine/objects.c
 *    Description: the objects' lists and slots, their states and the dispatch to their handlers
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the per-frame update of the game objects at the end of the sprite RAM and then clears
   sprite_table_loaded, so the next wave can load its sprite table. */
void tick_game_objects_and_clear_flag(uint32_t scroll_flags, uint32_t map_base, uint32_t *p_frame_value, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_sprite_position, uint32_t *p_tile_data_table)
{
	tick_all_game_objects(scroll_flags, map_base, p_frame_value, p_tile_index, p_tile_offset, p_tile_line, p_sprite_position, p_tile_data_table);
	sprite_table_loaded = 0u;
}

/* Walks the 14 object blocks at the end of the sprite RAM; for each one in use it applies the scroll
   offset, picks a state handler by the object's kind and state, runs it, advances the animation frame,
   moves the object by its speeds, removes it when it leaves the screen and updates its sprite and box
   positions. */
void tick_all_game_objects(uint32_t scroll_flags, uint32_t map_base, uint32_t *p_frame_value, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_sprite_position, uint32_t *p_tile_data_table)
{
	uint32_t extra_five = 0, ignored = 0, ignored_2 = 0, object = 0, state_handler_address = 0;

	object = SPRITE_RAM + 0x3880u;
	do
	{
		if (OBJECT(object)->flags != 0u)
		{
			*p_sprite_position = apply_scroll_movement_to_object(*p_sprite_position, object);
			reset_object_state_on_hit(object);
			*p_sprite_position = IN_PAGE(*p_sprite_position, OBJECT(object)->kind);
			*p_sprite_position = LINKED(*p_sprite_position, (uint16_t)(int8_t)*p_sprite_position);
			*p_sprite_position = LINKED(*p_sprite_position, (uint16_t)(*p_sprite_position << 2));
			state_handler_address = TABLE32(object_kind_state_dispatchers, (uint32_t)(int16_t)*p_sprite_position);
			*p_sprite_position = IN_PAGE(*p_sprite_position, OBJECT(object)->state);
			*p_sprite_position = LINKED(*p_sprite_position, (uint16_t)(int8_t)*p_sprite_position);
			*p_sprite_position = LINKED(*p_sprite_position, (uint16_t)(*p_sprite_position << 2));
			switch (state_handler_address)
			{
			case dispatch_object_state_ADDRESS:
				dispatch_object_state(*p_sprite_position, object);
				break;
			case dispatch_object_state_handler_b_ADDRESS:
				dispatch_object_state_handler_b(*p_sprite_position, object, &scroll_flags, &map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
				break;
			case dispatch_object_state_handler_c_ADDRESS:
				dispatch_object_state_handler_c(*p_sprite_position, object, &scroll_flags, &map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
				break;
			case dispatch_rider_state_handler_ADDRESS:
				dispatch_rider_state_handler(*p_sprite_position, object, &scroll_flags, &map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
				break;
			case dispatch_type_51_state_handler_ADDRESS:
				dispatch_type_51_state_handler(*p_sprite_position, object, &scroll_flags, &map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
				break;
			case dispatch_projectile_state_handler_ADDRESS:
				dispatch_projectile_state_handler(*p_sprite_position, object, &scroll_flags, &map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
				break;
			}
			apply_object_frame(&scroll_flags, p_frame_value, &map_base, p_tile_index, p_tile_offset, p_tile_line, &extra_five, &object, &ignored, &ignored_2, p_tile_data_table, &state_handler_address);
			apply_subpixel_drift(object);
			check_object_screen_bounds(object);
			*p_sprite_position = compute_sprite_positions(*p_sprite_position, object);
		}
		object += 0x80u;
	} while (object < SPRITE_RAM + 0x3F80u);
}

/* When the object's combat bit 0 (a hit being dealt with) is set, clears that bit and bit 7 and sets the
   object's state to 255. */
void reset_object_state_on_hit(uint32_t object)
{
	if ((OBJECT(object)->combat & 1u) != 0u)
	{
		OBJECT(object)->combat &= 0x7Eu;
		OBJECT(object)->state = 0xFFu;
	}
}

/* Works out where the object's sprite is drawn (its x and y plus the sprite offsets) and where its
   collision box is centred (its x and y plus the box offsets). */
uint32_t compute_sprite_positions(uint32_t combined_position, uint32_t object)
{
	OBJECT(object)->sprite_x = OBJECT(object)->x + OBJECT(object)->sprite_offset_x;
	combined_position = (combined_position & ~0xFFFFu) | OBJECT(object)->y;
	combined_position = (combined_position & ~0xFFFFu) | (uint16_t)(combined_position + OBJECT(object)->sprite_offset_y);
	OBJECT(object)->sprite_y = combined_position;
	OBJECT(object)->box_x = OBJECT(object)->x + OBJECT(object)->box_offset_x;
	combined_position = (combined_position & ~0xFFFFu) | OBJECT(object)->y;
	combined_position = (combined_position & ~0xFFFFu) | (uint16_t)(combined_position + OBJECT(object)->box_offset_y);
	OBJECT(object)->box_y = combined_position;
	return combined_position;
}

/* When the object's animation number is 1, adds its x and y accelerations to its speeds and moves it by
   the speeds in 16.16 fixed point, keeping the sub-pixel fraction. */
void apply_subpixel_drift(uint32_t object)
{
	uint32_t new_x_fixed = 0, new_y_fixed = 0;

	if (OBJECT(object)->animation == 1u)
	{
		OBJECT(object)->x_speed += OBJECT(object)->x_acceleration;
		new_x_fixed = OBJECT(object)->x_fixed + ((uint32_t)OBJECT(object)->x_speed << 8);
		OBJECT(object)->x_fraction = new_x_fixed;
		OBJECT(object)->x = new_x_fixed >> 16;
		OBJECT(object)->y_speed += OBJECT(object)->y_acceleration;
		new_y_fixed = OBJECT(object)->y_fixed + ((uint32_t)OBJECT(object)->y_speed << 8);
		OBJECT(object)->y_fraction = new_y_fixed;
		OBJECT(object)->y = new_y_fixed >> 16;
	}
}

/* Removes the object when it has left the play area: if its x is outside the visible range or its y is
   past the bottom, clears its in-use flags, contact mask, combat word, sprite control, draw order and
   frame extra. */
void check_object_screen_bounds(uint32_t object)
{
	uint16_t x = 0;

	x = OBJECT(object)->x;
	if (X_BETWEEN(x, PAST_LEFT(0x70), PAST_LEFT(0x10)) || !X_BETWEEN(x, PAST_LEFT(0x70), PAST_RIGHT(0x10)) || OBJECT(object)->y >= 0x100u)
	{
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
		OBJECT(object)->sprite_control = 0u;
		OBJECT(object)->draw_order = 0u;
		OBJECT(object)->frame_extra = 0u;
	}
}

/* For the object and each of its parts, reads the next record of the data at the data pointer: ORs its
   flags word into the flags and contact_mask bytes, and sets the combat word, health, start health and
   attack from it. */
void load_object_data_from_table(uint32_t table_base, uint32_t *p_count, uint32_t *p_flags, uint32_t *p_data_pointer)
{
	uint16_t flags = 0;
	uint32_t object = 0;
	uint16_t remaining_objects = 0;
	uint32_t flags_halfword = 0;

	*p_count = OBJECT(table_base)->parts;
	*p_count = (uint16_t)(*p_count - 1u);
	object = table_base;
	do
	{
		flags = PART_DATA_RECORD(*p_data_pointer)->flags_and_contact;
		flags_halfword = (((uint32_t)OBJECT(object)->flags << 8u) | OBJECT(object)->contact_mask) | flags;
		OBJECT(object)->flags = (uint8_t)(flags_halfword >> 8u);
		OBJECT(object)->contact_mask = (uint8_t)flags_halfword;
		*p_data_pointer += 2u;
		OBJECT(object)->rest_y = PART_DATA_RECORD(*p_data_pointer - 0x2u)->rest_y;
		*p_data_pointer += 2u;
		OBJECT(object)->health = PART_DATA_RECORD(*p_data_pointer - 0x4u)->health;
		OBJECT(object)->start_health = PART_DATA_RECORD(*p_data_pointer - 0x4u)->health;
		*p_data_pointer += 2u;
		OBJECT(object)->attack = PART_DATA_RECORD(*p_data_pointer - 0x6u)->attack;
		(*p_data_pointer)++;
		flags = (flags & ~0xFFu) | PART_DATA_RECORD(*p_data_pointer - 0x7u)->extra_flags;
		remaining_objects = *p_count - 1u;
		*p_count = remaining_objects;
		(*p_data_pointer)++;
		object += 0x80u;
	} while (remaining_objects != 0xFFFFu);
	probe_tile_kind_0_15 = *p_count;
	*p_flags = (*p_flags & 0xFFFF0000u) | flags;
}

/* Sets the boss object's health and start health from a table entry chosen by player_count; when its
   combat_detail has bits 6 and 7 both set, also clears the four players' damage tallies on the boss. */
void CONSOLE_ORIGINAL(set_boss_health_by_player_count)(uint32_t object, uint32_t table)
{
	uint16_t boss_health_by_players = 0, health_table_index = 0;
	uint8_t raw_player_count = 0;

	raw_player_count = player_count;
	health_table_index = raw_player_count;
	if (raw_player_count != 0u)
		health_table_index--;
	boss_health_by_players = BOSS_HEALTH_BY_PLAYERS(table + (int16_t)(health_table_index << 1));
	OBJECT(object)->health = boss_health_by_players;
	OBJECT(object)->start_health = boss_health_by_players;
	if ((OBJECT(object)->combat_detail & 0x40u) != 0u && (OBJECT(object)->combat_detail & 0x80u) != 0u)
	{
		PLAYER_DAMAGE(PLAYER_DAMAGE_ADDRESS(0))->damage = 0u;
		PLAYER_DAMAGE(PLAYER_DAMAGE_ADDRESS(1))->damage = 0u;
		PLAYER_DAMAGE(PLAYER_DAMAGE_ADDRESS(2))->damage = 0u;
		PLAYER_DAMAGE(PLAYER_DAMAGE_ADDRESS(3))->damage = 0u;
	}
}

/* Hands the wave records at the given address to the wave controller entity and runs its first spawn
   step. */
void initialise_wave_batch(uint32_t entity, uint32_t table_address, uint32_t *p_sub_state, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_object_pointer, uint32_t *p_entity_out, uint32_t *p_wave_data_pointer)
{
	uint32_t ignored = 0;

	*p_entity_out = entity;
	spawn_wave_from_entity(*p_entity_out, p_sub_state, p_y_position, p_speed_x, p_speed_y, p_speed_z, &ignored, p_object_pointer, p_wave_data_pointer, &table_address);
}

/* Points the wave controller at its wave records, loads its delay from the first record's second byte,
   and runs the spawner's first step. */
void spawn_wave_from_entity(uint32_t entity, uint32_t *p_sub_state, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_index, uint32_t *p_object_pointer, uint32_t *p_wave_data_pointer, uint32_t *p_table_address)
{
	OBJECT(entity)->source = *p_table_address;
	OBJECT(entity)->wave_delay = WAVE_RECORD(*p_table_address)->delay;
	advance_wave_spawner(entity, p_sub_state, p_spawn_data, p_speed_x, p_speed_y, p_speed_z, p_wave_index, p_object_pointer, p_wave_data_pointer, p_table_address);
}

/* Advances the wave spawner for an entity without writing the entity's table pointer first. */
void advance_wave_spawner_direct(uint32_t entity, uint32_t *p_sub_state, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_pointer)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, wave_controller = 0;

	wave_controller = entity;
	advance_wave_spawner(wave_controller, p_sub_state, p_spawn_data, p_speed_x, p_speed_y, p_speed_z, &ignored, &ignored_2, p_wave_data_pointer, &ignored_3);
}

/* Counts down the wave controller's delay; when it runs out, reads the current 8-byte wave record
   (following a jump pointer when its flag is set; a record with the top bit set ends the list), spawns
   its object forward or backward by a record bit, then moves to the next record and loads that record's
   delay. */
void advance_wave_spawner(uint32_t wave_controller, uint32_t *p_sub_state, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_index, uint32_t *p_object_pointer, uint32_t *p_wave_data_pointer, uint32_t *p_table_address)
{
	uint32_t carry = 0;
	uint8_t wave_delay = 0;

	*p_sub_state = 0u;
	probe_x_8_15 = 0u;
	*p_wave_data_pointer = OBJECT(wave_controller)->source;
	if (OBJECT(wave_controller)->wave_delay == 0u)
	{
		probe_x_0_7 = 0xFu;
		return;
	}
	wave_delay = OBJECT(wave_controller)->wave_delay;
	OBJECT(wave_controller)->wave_delay = wave_delay - 1u;
	if (wave_delay != 1u)
	{
		*p_sub_state = 0u;
		probe_x_0_7 = 0u;
		probe_x_8_15 = 0u;
		return;
	}
	*p_sub_state = WAVE_RECORD(*p_wave_data_pointer)->flags;
	probe_x_0_7 = *p_sub_state & 0xFu;
	if ((WAVE_RECORD(*p_wave_data_pointer)->flags & 0x80u) != 0u)
	{
		return;
	}
	if ((WAVE_RECORD(*p_wave_data_pointer)->flags & 0x40u) != 0u)
		*p_wave_data_pointer = WAVE_RECORD(*p_wave_data_pointer)->jump;
	if ((WAVE_RECORD(*p_wave_data_pointer)->flags & 0x10u) != 0u)
		spawn_wave_backward(wave_controller, *p_wave_data_pointer, p_spawn_data, p_speed_x, p_speed_y, p_speed_z, p_wave_index, p_object_pointer, p_table_address, &carry);
	else
		spawn_wave_forward(wave_controller, *p_wave_data_pointer, p_spawn_data, p_speed_x, p_speed_y, p_speed_z, p_wave_index, p_object_pointer, p_table_address, &carry);
	if (carry == 0u)
		probe_x_0_7 = 0u;
	*p_wave_data_pointer += 8u;
	OBJECT(wave_controller)->wave_delay = WAVE_RECORD(*p_wave_data_pointer)->delay;
	OBJECT(wave_controller)->source = *p_wave_data_pointer;
}

/* Spawns one wave record's object: scans the object blocks of the record's slot range, from the top of
   the range down, for a run of free blocks as long as the object's kind needs, then clears them, marks
   them in use, sets kind, status and part count, places the first block at the controller's position
   plus the record's x and y offsets and counts it in enemy_group_counts. Reports whether a run was
   found. */
void spawn_wave_forward(uint32_t enemy_table, uint32_t wave_record, uint32_t *p_enemy_count, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_index, uint32_t *p_object_end, uint32_t *p_last_object, uint32_t *p_wave_spawned)
{
	uint16_t enemy_count = (uint16_t)*p_enemy_count;
	uint16_t parts_per_object = 0;
	uint32_t record_x_offset = 0;
	uint32_t stack = 0;
	uint8_t free_blocks_left = 0, blocks_left_to_fill = 0;
	uint32_t write_cursor_1 = 0, write_cursor_2 = 0, write_cursor = 0, write_cursor_29 = 0, write_cursor_30 = 0, write_cursor_31 = 0, write_cursor_27 = 0, write_cursor_28 = 0, write_cursor_3 = 0, write_cursor_4 = 0, write_cursor_5 = 0, write_cursor_6 = 0, write_cursor_7 = 0, write_cursor_8 = 0, write_cursor_9 = 0, write_cursor_10 = 0, write_cursor_11 = 0, write_cursor_12 = 0, write_cursor_13 = 0, write_cursor_14 = 0, write_cursor_15 = 0, write_cursor_16 = 0, write_cursor_17 = 0, write_cursor_18 = 0, write_cursor_19 = 0, write_cursor_20 = 0, write_cursor_21 = 0, write_cursor_22 = 0, write_cursor_23 = 0, write_cursor_24 = 0, write_cursor_25 = 0, write_cursor_26 = 0;

	*p_wave_index = IN_PAGE(*p_wave_index, WAVE_RECORD(wave_record)->slot);
	*p_wave_index = LINKED(*p_wave_index, *p_wave_index & 0xFu);
	*p_wave_index = LINKED(*p_wave_index, (uint16_t)(*p_wave_index << 3));
	*p_object_end = object_slot_run_ends[(uint16_t)*p_wave_index / 4u] - 0x80u;
	stack = object_slot_run_starts[(uint16_t)*p_wave_index / 4u] - 0x80u;
	*p_last_object = object_part_counts_ADDRESS;
	parts_per_object = TABLE8(object_part_counts, (uint32_t)(int16_t)(int8_t)WAVE_RECORD(wave_record)->kind);
	*p_wave_index = LINKED(*p_wave_index, parts_per_object);
	for (;;)
	{
		if ((OBJECT(*p_object_end)->flags & 1u) != 0u)
		{
			*p_wave_index = LINKED(*p_wave_index, parts_per_object);
			*p_object_end -= 0x80u;
			if (stack < *p_object_end)
				continue;
			*p_wave_spawned = 0u;
			stage_script_place = *p_object_end;
			second_probe_x_0_15 = parts_per_object;
			break;
		}
		free_blocks_left = *p_wave_index;
		*p_wave_index = IN_PAGE(*p_wave_index, (uint8_t)(free_blocks_left - 1u));
		if (free_blocks_left != 1u)
		{
			*p_object_end -= 0x80u;
			if (stack < *p_object_end)
				continue;
			*p_wave_spawned = 0u;
			stage_script_place = *p_object_end;
			second_probe_x_0_15 = parts_per_object;
			break;
		}
		script_arguments = *p_object_end;
		enemy_count = parts_per_object;
		probe_tile_number_8_15 = enemy_count;
		*p_speed_z = 0u;
		*p_speed_y = 0u;
		*p_speed_x = 0u;
		do
		{
			*p_wave_index = *p_speed_x;
			write_cursor_1 = *p_object_end + 0x80u - 4u;
			OBJECT(write_cursor_1 - 0x7Cu)->y_acceleration = *p_wave_index;
			OBJECT(write_cursor_1 - 0x7Cu)->y_speed = *p_wave_index >> 16;
			write_cursor_2 = write_cursor_1 - 4u;
			OBJECT(write_cursor_2 - 0x78u)->x_acceleration = *p_speed_z;
			OBJECT(write_cursor_2 - 0x78u)->x_speed = *p_speed_z >> 16;
			write_cursor = write_cursor_2 - 4u;
			OBJECT(write_cursor - 0x74u)->speed = *p_speed_y;
			OBJECT(write_cursor - 0x74u)->action_time = *p_speed_y >> 16;
			write_cursor_29 = write_cursor - 4u;
			OBJECT(write_cursor_29 - 0x70u)->wait = (uint8_t)(*p_speed_x >> 8u);
			OBJECT(write_cursor_29 - 0x70u)->step = (uint8_t)*p_speed_x;
			OBJECT(write_cursor_29 - 0x70u)->scroll_speed = *p_speed_x >> 16;
			write_cursor_30 = write_cursor_29 - 4u;
			OBJECT(write_cursor_30 - 0x6Cu)->attack = (uint8_t)(*p_wave_index >> 8u);
			OBJECT(write_cursor_30 - 0x6Cu)->hit = (uint8_t)*p_wave_index;
			OBJECT(write_cursor_30 - 0x6Cu)->frame_number = *p_wave_index >> 16;
			write_cursor_31 = write_cursor_30 - 4u;
			OBJECT(write_cursor_31 - 0x68u)->box_offset_y = *p_speed_z;
			OBJECT(write_cursor_31 - 0x68u)->box_offset_x = *p_speed_z >> 16;
			write_cursor_27 = write_cursor_31 - 4u;
			OBJECT(write_cursor_27 - 0x64u)->box_height = *p_speed_y;
			OBJECT(write_cursor_27 - 0x64u)->box_width = *p_speed_y >> 16;
			write_cursor_28 = write_cursor_27 - 4u;
			OBJECT(write_cursor_28 - 0x60u)->start_health = *p_speed_x;
			OBJECT(write_cursor_28 - 0x60u)->rest_y = *p_speed_x >> 16;
			write_cursor_3 = write_cursor_28 - 4u;
			OBJECT(write_cursor_3 - 0x5Cu)->base_offset_y = *p_wave_index;
			OBJECT(write_cursor_3 - 0x5Cu)->base_offset_x = *p_wave_index >> 16;
			write_cursor_4 = write_cursor_3 - 4u;
			OBJECT(write_cursor_4 - 0x58u)->sprite_offset_y = *p_speed_z;
			OBJECT(write_cursor_4 - 0x58u)->sprite_offset_x = *p_speed_z >> 16;
			write_cursor_5 = write_cursor_4 - 4u;
			OBJECT(write_cursor_5 - 0x54u)->y_fraction = *p_speed_y;
			OBJECT(write_cursor_5 - 0x54u)->y = *p_speed_y >> 16;
			write_cursor_6 = write_cursor_5 - 4u;
			OBJECT(write_cursor_6 - 0x50u)->x_fraction = *p_speed_x;
			OBJECT(write_cursor_6 - 0x50u)->x = *p_speed_x >> 16;
			write_cursor_7 = write_cursor_6 - 4u;
			OBJECT(write_cursor_7 - 0x4Cu)->animations = (OBJECT(write_cursor_7 - 0x4Cu)->animations & 0xFFFF0000u) | (*p_wave_index & 0xFFFFu);
			OBJECT(write_cursor_7 - 0x4Cu)->animations = (OBJECT(write_cursor_7 - 0x4Cu)->animations & 0xFFFFu) | ((*p_wave_index >> 16 & 0xFFFFu) << 16u);
			write_cursor_8 = write_cursor_7 - 4u;
			OBJECT(write_cursor_8 - 0x48u)->table = (OBJECT(write_cursor_8 - 0x48u)->table & 0xFFFF0000u) | (*p_speed_z & 0xFFFFu);
			OBJECT(write_cursor_8 - 0x48u)->table = (OBJECT(write_cursor_8 - 0x48u)->table & 0xFFFFu) | ((*p_speed_z >> 16 & 0xFFFFu) << 16u);
			write_cursor_9 = write_cursor_8 - 4u;
			OBJECT(write_cursor_9 - 0x44u)->source = (OBJECT(write_cursor_9 - 0x44u)->source & 0xFFFF0000u) | (*p_speed_y & 0xFFFFu);
			OBJECT(write_cursor_9 - 0x44u)->source = (OBJECT(write_cursor_9 - 0x44u)->source & 0xFFFFu) | ((*p_speed_y >> 16 & 0xFFFFu) << 16u);
			write_cursor_10 = write_cursor_9 - 4u;
			OBJECT(write_cursor_10 - 0x40u)->link = (OBJECT(write_cursor_10 - 0x40u)->link & 0xFFFF0000u) | (*p_speed_x & 0xFFFFu);
			OBJECT(write_cursor_10 - 0x40u)->link = (OBJECT(write_cursor_10 - 0x40u)->link & 0xFFFFu) | ((*p_speed_x >> 16 & 0xFFFFu) << 16u);
			write_cursor_11 = write_cursor_10 - 4u;
			OBJECT(write_cursor_11 - 0x3Cu)->box_y = *p_wave_index;
			OBJECT(write_cursor_11 - 0x3Cu)->box_x = *p_wave_index >> 16;
			write_cursor_12 = write_cursor_11 - 4u;
			OBJECT(write_cursor_12 - 0x38u)->wave_delay = (uint8_t)(*p_speed_z >> 8u);
			OBJECT(write_cursor_12 - 0x38u)->extra_blocks = (uint8_t)*p_speed_z;
			OBJECT(write_cursor_12 - 0x38u)->saved_x_fixed = (OBJECT(write_cursor_12 - 0x38u)->saved_x_fixed & 0xFFFFu) | ((*p_speed_z >> 16 & 0xFFFFu) << 16u);
			write_cursor_13 = write_cursor_12 - 4u;
			OBJECT(write_cursor_13 - 0x34u)->terrain_flags = *p_speed_y;
			OBJECT(write_cursor_13 - 0x34u)->delay = *p_speed_y >> 16;
			write_cursor_14 = write_cursor_13 - 4u;
			OBJECT(write_cursor_14 - 0x30u)->countdown = *p_speed_x;
			OBJECT(write_cursor_14 - 0x30u)->scroll_offset = *p_speed_x >> 16;
			write_cursor_15 = write_cursor_14 - 4u;
			OBJECT(write_cursor_15 - 0x2Cu)->tile_position = *p_wave_index;
			OBJECT(write_cursor_15 - 0x2Cu)->goal_position = *p_wave_index >> 16;
			write_cursor_16 = write_cursor_15 - 4u;
			OBJECT(write_cursor_16 - 0x28u)->action = (uint8_t)(*p_speed_z >> 8u);
			OBJECT(write_cursor_16 - 0x28u)->mirrored = (uint8_t)*p_speed_z;
			OBJECT(write_cursor_16 - 0x28u)->data_cursor = (OBJECT(write_cursor_16 - 0x28u)->data_cursor & 0xFFFFu) | ((*p_speed_z >> 16 & 0xFFFFu) << 16u);
			write_cursor_17 = write_cursor_16 - 4u;
			OBJECT(write_cursor_17 - 0x24u)->angle = (uint8_t)(*p_speed_y >> 8u);
			OBJECT(write_cursor_17 - 0x24u)->target_angle = (uint8_t)*p_speed_y;
			OBJECT(write_cursor_17 - 0x24u)->group_table = (OBJECT(write_cursor_17 - 0x24u)->group_table & 0xFFFFu) | ((*p_speed_y >> 16 & 0xFFFFu) << 16u);
			write_cursor_18 = write_cursor_17 - 4u;
			OBJECT(write_cursor_18 - 0x20u)->status = *p_speed_x;
			OBJECT(write_cursor_18 - 0x20u)->input_pointer = (OBJECT(write_cursor_18 - 0x20u)->input_pointer & 0xFFFFu) | ((*p_speed_x >> 16 & 0xFFFFu) << 16u);
			write_cursor_19 = write_cursor_18 - 4u;
			OBJECT(write_cursor_19 - 0x1Cu)->frame = (OBJECT(write_cursor_19 - 0x1Cu)->frame & 0xFFFF0000u) | (*p_wave_index & 0xFFFFu);
			OBJECT(write_cursor_19 - 0x1Cu)->frame = (OBJECT(write_cursor_19 - 0x1Cu)->frame & 0xFFFFu) | ((*p_wave_index >> 16 & 0xFFFFu) << 16u);
			write_cursor_20 = write_cursor_19 - 4u;
			OBJECT(write_cursor_20 - 0x18u)->part_animation = (uint8_t)(*p_speed_z >> 8u);
			OBJECT(write_cursor_20 - 0x18u)->script_end = (uint8_t)*p_speed_z;
			OBJECT(write_cursor_20 - 0x18u)->sprite_attributes = *p_speed_z >> 16;
			write_cursor_21 = write_cursor_20 - 4u;
			OBJECT(write_cursor_21 - 0x14u)->animation_flags = (uint8_t)(*p_speed_y >> 8u);
			OBJECT(write_cursor_21 - 0x14u)->frame_time = (uint8_t)*p_speed_y;
			OBJECT(write_cursor_21 - 0x14u)->sprite_zoom_x = *p_speed_y >> 16;
			write_cursor_22 = write_cursor_21 - 4u;
			OBJECT(write_cursor_22 - 0x10u)->mode = (uint8_t)(*p_speed_x >> 8u);
			OBJECT(write_cursor_22 - 0x10u)->animation = (uint8_t)*p_speed_x;
			OBJECT(write_cursor_22 - 0x10u)->sprite_zoom_y = *p_speed_x >> 16;
			write_cursor_23 = write_cursor_22 - 4u;
			OBJECT(write_cursor_23 - 0xCu)->saved_colour = (uint8_t)(*p_wave_index >> 8u);
			OBJECT(write_cursor_23 - 0xCu)->scale = (uint8_t)*p_wave_index;
			OBJECT(write_cursor_23 - 0xCu)->sprite_x = *p_wave_index >> 16;
			write_cursor_24 = write_cursor_23 - 4u;
			OBJECT(write_cursor_24 - 0x8u)->health = *p_speed_z;
			OBJECT(write_cursor_24 - 0x8u)->sprite_y = *p_speed_z >> 16;
			write_cursor_25 = write_cursor_24 - 4u;
			OBJECT(write_cursor_25 - 0x4u)->draw_order = (uint8_t)(*p_speed_y >> 8u);
			OBJECT(write_cursor_25 - 0x4u)->frame_extra = (uint8_t)*p_speed_y;
			OBJECT(write_cursor_25 - 0x4u)->sprite_code = *p_speed_y >> 16;
			write_cursor_26 = write_cursor_25 - 4u;
			OBJECT(write_cursor_26)->flags = (uint8_t)(*p_speed_x >> 8u);
			OBJECT(write_cursor_26)->contact_mask = (uint8_t)*p_speed_x;
			OBJECT(write_cursor_26)->sprite_control = *p_speed_x >> 16;
			*p_last_object = write_cursor_26;
			OBJECT(*p_object_end)->flags = 1u;
			OBJECT(*p_object_end)->kind = WAVE_RECORD(wave_record)->kind;
			OBJECT(*p_object_end)->status = WAVE_RECORD(wave_record)->status;
			OBJECT(*p_object_end)->parts = parts_per_object;
			if (enemy_count == parts_per_object)
			{
				record_x_offset = (uint8_t)WAVE_RECORD(wave_record)->x_offset;
				record_x_offset = (uint16_t)(int8_t)record_x_offset;
				OBJECT(*p_object_end)->x_fixed = ((record_x_offset << 16) | (record_x_offset >> 16)) + OBJECT(enemy_table)->x_fixed;
				*p_wave_index = (uint8_t)WAVE_RECORD(wave_record)->y_offset;
				*p_wave_index = (uint16_t)(int8_t)*p_wave_index;
				*p_wave_index = ((*p_wave_index << 16) | (*p_wave_index >> 16)) + OBJECT(enemy_table)->y_fixed;
				OBJECT(*p_object_end)->y_fixed = *p_wave_index;
				*p_last_object = enemy_group_counts_ADDRESS;
				*p_wave_index = IN_PAGE(*p_wave_index, WAVE_RECORD(wave_record)->slot);
				*p_wave_index = LINKED(*p_wave_index, *p_wave_index & 0xF0u);
				*p_wave_index = (*p_wave_index & ~0xFFu) | ((uint8_t)*p_wave_index >> 4);
				OBJECT(*p_object_end)->ride_state = *p_wave_index;
				if (enemy_group_counts((uint16_t)*p_wave_index) != 0xFFu)
					enemy_group_counts((uint16_t)*p_wave_index)++;
			}
			blocks_left_to_fill = enemy_count;
			enemy_count = (uint8_t)(blocks_left_to_fill - 1u);
			*p_object_end += 0x80u;
		} while (blocks_left_to_fill != 1u);
		*p_wave_spawned = 1u;
		stage_script_place = *p_object_end;
		second_probe_x_0_15 = parts_per_object;
		probe_tile_kind_0_15 = *p_speed_x;
		ground_distance_0_7 = *p_speed_y;
		fetch_x_offset_0_7 = *p_speed_z;
		fetch_x_offset_16_31 = *p_speed_z;
		break;
	}
	*p_enemy_count = (*p_enemy_count & 0xFFFF0000u) | enemy_count;
}

/* Like spawn_wave_forward, but scans the record's slot range from its start upward for a run of free
   blocks and fills the run from its last block down, so the object's first block ends up at the lowest
   address; clears and marks the blocks, sets kind, status and part count, positions the first block from
   the controller's position plus the record's offsets and counts it in enemy_group_counts. Reports
   whether a run was found. */
void spawn_wave_backward(uint32_t base, uint32_t wave_data, uint32_t *p_count, uint32_t *p_fill_word_first, uint32_t *p_fill_word_second, uint32_t *p_fill_word_third, uint32_t *p_fill_word_fourth, uint32_t *p_object_pointer, uint32_t *p_table_address, uint32_t *p_spawned)
{
	uint16_t count = (uint16_t)*p_count;
	uint16_t parts_per_object = 0;
	uint32_t x_offset = 0;
	uint32_t stack = 0;
	uint8_t free_blocks_left = 0;
	uint16_t blocks_left_to_fill = 0;
	uint32_t fill_cursor = 0, fill_cursor_3 = 0, fill_cursor_4 = 0, fill_cursor_5 = 0, fill_cursor_6 = 0, fill_cursor_7 = 0, fill_cursor_8 = 0, fill_cursor_9 = 0, fill_cursor_10 = 0, fill_cursor_11 = 0, fill_cursor_12 = 0, fill_cursor_13 = 0, fill_cursor_14 = 0, fill_cursor_15 = 0, fill_cursor_16 = 0, fill_cursor_17 = 0, fill_cursor_18 = 0, fill_cursor_19 = 0, fill_cursor_20 = 0, fill_cursor_21 = 0, fill_cursor_22 = 0, fill_cursor_23 = 0, fill_cursor_24 = 0, fill_cursor_25 = 0, fill_cursor_26 = 0, fill_cursor_27 = 0, fill_cursor_28 = 0, fill_cursor_29 = 0, fill_cursor_30 = 0, fill_cursor_31 = 0, fill_cursor_32 = 0, fill_cursor_33 = 0;

	*p_fill_word_fourth = IN_PAGE(*p_fill_word_fourth, WAVE_RECORD(wave_data)->slot);
	*p_fill_word_fourth = LINKED(*p_fill_word_fourth, *p_fill_word_fourth & 0xFu);
	*p_fill_word_fourth = LINKED(*p_fill_word_fourth, (uint16_t)(*p_fill_word_fourth << 3));
	*p_object_pointer = object_slot_run_starts[(uint16_t)*p_fill_word_fourth / 4u];
	stack = object_slot_run_ends[(uint16_t)*p_fill_word_fourth / 4u];
	*p_table_address = object_part_counts_ADDRESS;
	parts_per_object = TABLE8(object_part_counts, (uint32_t)(int16_t)(int8_t)WAVE_RECORD(wave_data)->kind);
	*p_fill_word_fourth = LINKED(*p_fill_word_fourth, parts_per_object);
	for (;;)
	{
		if ((OBJECT(*p_object_pointer)->flags & 1u) != 0u)
		{
			*p_fill_word_fourth = LINKED(*p_fill_word_fourth, parts_per_object);
			*p_object_pointer += 0x80u;
			if (*p_object_pointer < stack)
				continue;
			*p_spawned = 0u;
			stage_script_place = *p_object_pointer;
			second_probe_x_0_15 = parts_per_object;
			break;
		}
		free_blocks_left = *p_fill_word_fourth;
		*p_fill_word_fourth = IN_PAGE(*p_fill_word_fourth, (uint8_t)(free_blocks_left - 1u));
		if (free_blocks_left != 1u)
		{
			*p_object_pointer += 0x80u;
			if (*p_object_pointer < stack)
				continue;
			*p_spawned = 0u;
			stage_script_place = *p_object_pointer;
			second_probe_x_0_15 = parts_per_object;
			break;
		}
		count = (uint16_t)(parts_per_object - 1u);
		*p_fill_word_third = 0u;
		*p_fill_word_second = 0u;
		*p_fill_word_first = 0u;
		do
		{
			*p_fill_word_fourth = *p_fill_word_first;
			fill_cursor = *p_object_pointer + 0x80u - 4u;
			OBJECT(fill_cursor - 0x7Cu)->y_acceleration = *p_fill_word_fourth;
			OBJECT(fill_cursor - 0x7Cu)->y_speed = *p_fill_word_fourth >> 16;
			fill_cursor_3 = fill_cursor - 4u;
			OBJECT(fill_cursor_3 - 0x78u)->x_acceleration = *p_fill_word_third;
			OBJECT(fill_cursor_3 - 0x78u)->x_speed = *p_fill_word_third >> 16;
			fill_cursor_4 = fill_cursor_3 - 4u;
			OBJECT(fill_cursor_4 - 0x74u)->speed = *p_fill_word_second;
			OBJECT(fill_cursor_4 - 0x74u)->action_time = *p_fill_word_second >> 16;
			fill_cursor_5 = fill_cursor_4 - 4u;
			OBJECT(fill_cursor_5 - 0x70u)->wait = (uint8_t)(*p_fill_word_first >> 8u);
			OBJECT(fill_cursor_5 - 0x70u)->step = (uint8_t)*p_fill_word_first;
			OBJECT(fill_cursor_5 - 0x70u)->scroll_speed = *p_fill_word_first >> 16;
			fill_cursor_6 = fill_cursor_5 - 4u;
			OBJECT(fill_cursor_6 - 0x6Cu)->attack = (uint8_t)(*p_fill_word_fourth >> 8u);
			OBJECT(fill_cursor_6 - 0x6Cu)->hit = (uint8_t)*p_fill_word_fourth;
			OBJECT(fill_cursor_6 - 0x6Cu)->frame_number = *p_fill_word_fourth >> 16;
			fill_cursor_7 = fill_cursor_6 - 4u;
			OBJECT(fill_cursor_7 - 0x68u)->box_offset_y = *p_fill_word_third;
			OBJECT(fill_cursor_7 - 0x68u)->box_offset_x = *p_fill_word_third >> 16;
			fill_cursor_8 = fill_cursor_7 - 4u;
			OBJECT(fill_cursor_8 - 0x64u)->box_height = *p_fill_word_second;
			OBJECT(fill_cursor_8 - 0x64u)->box_width = *p_fill_word_second >> 16;
			fill_cursor_9 = fill_cursor_8 - 4u;
			OBJECT(fill_cursor_9 - 0x60u)->start_health = *p_fill_word_first;
			OBJECT(fill_cursor_9 - 0x60u)->rest_y = *p_fill_word_first >> 16;
			fill_cursor_10 = fill_cursor_9 - 4u;
			OBJECT(fill_cursor_10 - 0x5Cu)->base_offset_y = *p_fill_word_fourth;
			OBJECT(fill_cursor_10 - 0x5Cu)->base_offset_x = *p_fill_word_fourth >> 16;
			fill_cursor_11 = fill_cursor_10 - 4u;
			OBJECT(fill_cursor_11 - 0x58u)->sprite_offset_y = *p_fill_word_third;
			OBJECT(fill_cursor_11 - 0x58u)->sprite_offset_x = *p_fill_word_third >> 16;
			fill_cursor_12 = fill_cursor_11 - 4u;
			OBJECT(fill_cursor_12 - 0x54u)->y_fraction = *p_fill_word_second;
			OBJECT(fill_cursor_12 - 0x54u)->y = *p_fill_word_second >> 16;
			fill_cursor_13 = fill_cursor_12 - 4u;
			OBJECT(fill_cursor_13 - 0x50u)->x_fraction = *p_fill_word_first;
			OBJECT(fill_cursor_13 - 0x50u)->x = *p_fill_word_first >> 16;
			fill_cursor_14 = fill_cursor_13 - 4u;
			OBJECT(fill_cursor_14 - 0x4Cu)->animations = (OBJECT(fill_cursor_14 - 0x4Cu)->animations & 0xFFFF0000u) | (*p_fill_word_fourth & 0xFFFFu);
			OBJECT(fill_cursor_14 - 0x4Cu)->animations = (OBJECT(fill_cursor_14 - 0x4Cu)->animations & 0xFFFFu) | ((*p_fill_word_fourth >> 16 & 0xFFFFu) << 16u);
			fill_cursor_15 = fill_cursor_14 - 4u;
			OBJECT(fill_cursor_15 - 0x48u)->table = (OBJECT(fill_cursor_15 - 0x48u)->table & 0xFFFF0000u) | (*p_fill_word_third & 0xFFFFu);
			OBJECT(fill_cursor_15 - 0x48u)->table = (OBJECT(fill_cursor_15 - 0x48u)->table & 0xFFFFu) | ((*p_fill_word_third >> 16 & 0xFFFFu) << 16u);
			fill_cursor_16 = fill_cursor_15 - 4u;
			OBJECT(fill_cursor_16 - 0x44u)->source = (OBJECT(fill_cursor_16 - 0x44u)->source & 0xFFFF0000u) | (*p_fill_word_second & 0xFFFFu);
			OBJECT(fill_cursor_16 - 0x44u)->source = (OBJECT(fill_cursor_16 - 0x44u)->source & 0xFFFFu) | ((*p_fill_word_second >> 16 & 0xFFFFu) << 16u);
			fill_cursor_17 = fill_cursor_16 - 4u;
			OBJECT(fill_cursor_17 - 0x40u)->link = (OBJECT(fill_cursor_17 - 0x40u)->link & 0xFFFF0000u) | (*p_fill_word_first & 0xFFFFu);
			OBJECT(fill_cursor_17 - 0x40u)->link = (OBJECT(fill_cursor_17 - 0x40u)->link & 0xFFFFu) | ((*p_fill_word_first >> 16 & 0xFFFFu) << 16u);
			fill_cursor_18 = fill_cursor_17 - 4u;
			OBJECT(fill_cursor_18 - 0x3Cu)->box_y = *p_fill_word_fourth;
			OBJECT(fill_cursor_18 - 0x3Cu)->box_x = *p_fill_word_fourth >> 16;
			fill_cursor_19 = fill_cursor_18 - 4u;
			OBJECT(fill_cursor_19 - 0x38u)->wave_delay = (uint8_t)(*p_fill_word_third >> 8u);
			OBJECT(fill_cursor_19 - 0x38u)->extra_blocks = (uint8_t)*p_fill_word_third;
			OBJECT(fill_cursor_19 - 0x38u)->saved_x_fixed = (OBJECT(fill_cursor_19 - 0x38u)->saved_x_fixed & 0xFFFFu) | ((*p_fill_word_third >> 16 & 0xFFFFu) << 16u);
			fill_cursor_20 = fill_cursor_19 - 4u;
			OBJECT(fill_cursor_20 - 0x34u)->terrain_flags = *p_fill_word_second;
			OBJECT(fill_cursor_20 - 0x34u)->delay = *p_fill_word_second >> 16;
			fill_cursor_21 = fill_cursor_20 - 4u;
			OBJECT(fill_cursor_21 - 0x30u)->countdown = *p_fill_word_first;
			OBJECT(fill_cursor_21 - 0x30u)->scroll_offset = *p_fill_word_first >> 16;
			fill_cursor_22 = fill_cursor_21 - 4u;
			OBJECT(fill_cursor_22 - 0x2Cu)->tile_position = *p_fill_word_fourth;
			OBJECT(fill_cursor_22 - 0x2Cu)->goal_position = *p_fill_word_fourth >> 16;
			fill_cursor_23 = fill_cursor_22 - 4u;
			OBJECT(fill_cursor_23 - 0x28u)->action = (uint8_t)(*p_fill_word_third >> 8u);
			OBJECT(fill_cursor_23 - 0x28u)->mirrored = (uint8_t)*p_fill_word_third;
			OBJECT(fill_cursor_23 - 0x28u)->data_cursor = (OBJECT(fill_cursor_23 - 0x28u)->data_cursor & 0xFFFFu) | ((*p_fill_word_third >> 16 & 0xFFFFu) << 16u);
			fill_cursor_24 = fill_cursor_23 - 4u;
			OBJECT(fill_cursor_24 - 0x24u)->angle = (uint8_t)(*p_fill_word_second >> 8u);
			OBJECT(fill_cursor_24 - 0x24u)->target_angle = (uint8_t)*p_fill_word_second;
			OBJECT(fill_cursor_24 - 0x24u)->group_table = (OBJECT(fill_cursor_24 - 0x24u)->group_table & 0xFFFFu) | ((*p_fill_word_second >> 16 & 0xFFFFu) << 16u);
			fill_cursor_25 = fill_cursor_24 - 4u;
			OBJECT(fill_cursor_25 - 0x20u)->status = *p_fill_word_first;
			OBJECT(fill_cursor_25 - 0x20u)->input_pointer = (OBJECT(fill_cursor_25 - 0x20u)->input_pointer & 0xFFFFu) | ((*p_fill_word_first >> 16 & 0xFFFFu) << 16u);
			fill_cursor_26 = fill_cursor_25 - 4u;
			OBJECT(fill_cursor_26 - 0x1Cu)->frame = (OBJECT(fill_cursor_26 - 0x1Cu)->frame & 0xFFFF0000u) | (*p_fill_word_fourth & 0xFFFFu);
			OBJECT(fill_cursor_26 - 0x1Cu)->frame = (OBJECT(fill_cursor_26 - 0x1Cu)->frame & 0xFFFFu) | ((*p_fill_word_fourth >> 16 & 0xFFFFu) << 16u);
			fill_cursor_27 = fill_cursor_26 - 4u;
			OBJECT(fill_cursor_27 - 0x18u)->part_animation = (uint8_t)(*p_fill_word_third >> 8u);
			OBJECT(fill_cursor_27 - 0x18u)->script_end = (uint8_t)*p_fill_word_third;
			OBJECT(fill_cursor_27 - 0x18u)->sprite_attributes = *p_fill_word_third >> 16;
			fill_cursor_28 = fill_cursor_27 - 4u;
			OBJECT(fill_cursor_28 - 0x14u)->animation_flags = (uint8_t)(*p_fill_word_second >> 8u);
			OBJECT(fill_cursor_28 - 0x14u)->frame_time = (uint8_t)*p_fill_word_second;
			OBJECT(fill_cursor_28 - 0x14u)->sprite_zoom_x = *p_fill_word_second >> 16;
			fill_cursor_29 = fill_cursor_28 - 4u;
			OBJECT(fill_cursor_29 - 0x10u)->mode = (uint8_t)(*p_fill_word_first >> 8u);
			OBJECT(fill_cursor_29 - 0x10u)->animation = (uint8_t)*p_fill_word_first;
			OBJECT(fill_cursor_29 - 0x10u)->sprite_zoom_y = *p_fill_word_first >> 16;
			fill_cursor_30 = fill_cursor_29 - 4u;
			OBJECT(fill_cursor_30 - 0xCu)->saved_colour = (uint8_t)(*p_fill_word_fourth >> 8u);
			OBJECT(fill_cursor_30 - 0xCu)->scale = (uint8_t)*p_fill_word_fourth;
			OBJECT(fill_cursor_30 - 0xCu)->sprite_x = *p_fill_word_fourth >> 16;
			fill_cursor_31 = fill_cursor_30 - 4u;
			OBJECT(fill_cursor_31 - 0x8u)->health = *p_fill_word_third;
			OBJECT(fill_cursor_31 - 0x8u)->sprite_y = *p_fill_word_third >> 16;
			fill_cursor_32 = fill_cursor_31 - 4u;
			OBJECT(fill_cursor_32 - 0x4u)->draw_order = (uint8_t)(*p_fill_word_second >> 8u);
			OBJECT(fill_cursor_32 - 0x4u)->frame_extra = (uint8_t)*p_fill_word_second;
			OBJECT(fill_cursor_32 - 0x4u)->sprite_code = *p_fill_word_second >> 16;
			fill_cursor_33 = fill_cursor_32 - 4u;
			OBJECT(fill_cursor_33)->flags = (uint8_t)(*p_fill_word_first >> 8u);
			OBJECT(fill_cursor_33)->contact_mask = (uint8_t)*p_fill_word_first;
			OBJECT(fill_cursor_33)->sprite_control = *p_fill_word_first >> 16;
			*p_table_address = fill_cursor_33;
			OBJECT(*p_object_pointer)->flags = 1u;
			OBJECT(*p_object_pointer)->kind = WAVE_RECORD(wave_data)->kind;
			OBJECT(*p_object_pointer)->status = WAVE_RECORD(wave_data)->status;
			OBJECT(*p_object_pointer)->parts = parts_per_object;
			if ((uint8_t)count == 0u)
			{
				x_offset = (uint8_t)WAVE_RECORD(wave_data)->x_offset;
				x_offset = (uint16_t)(int8_t)x_offset;
				OBJECT(*p_object_pointer)->x_fixed = ((x_offset << 16) | (x_offset >> 16)) + OBJECT(base)->x_fixed;
				*p_fill_word_fourth = (uint8_t)WAVE_RECORD(wave_data)->y_offset;
				*p_fill_word_fourth = (uint16_t)(int8_t)*p_fill_word_fourth;
				*p_fill_word_fourth = ((*p_fill_word_fourth << 16) | (*p_fill_word_fourth >> 16)) + OBJECT(base)->y_fixed;
				OBJECT(*p_object_pointer)->y_fixed = *p_fill_word_fourth;
				*p_table_address = enemy_group_counts_ADDRESS;
				*p_fill_word_fourth = IN_PAGE(*p_fill_word_fourth, WAVE_RECORD(wave_data)->slot);
				*p_fill_word_fourth = LINKED(*p_fill_word_fourth, *p_fill_word_fourth & 0xF0u);
				*p_fill_word_fourth = (*p_fill_word_fourth & ~0xFFu) | ((uint8_t)*p_fill_word_fourth >> 4);
				OBJECT(*p_object_pointer)->ride_state = *p_fill_word_fourth;
				if (enemy_group_counts((uint16_t)*p_fill_word_fourth) != 0xFFu)
					enemy_group_counts((uint16_t)*p_fill_word_fourth)++;
			}
			blocks_left_to_fill = count - 1u;
			count = blocks_left_to_fill;
			*p_object_pointer -= 0x80u;
		} while (blocks_left_to_fill != 0xFFFFu);
		script_arguments = *p_object_pointer + 0x80u;
		*p_spawned = 1u;
		stage_script_place = *p_object_pointer;
		second_probe_x_0_15 = parts_per_object;
		probe_tile_number_8_15 = count;
		probe_tile_kind_0_15 = *p_fill_word_first;
		ground_distance_0_7 = *p_fill_word_second;
		fetch_x_offset_0_7 = *p_fill_word_third;
		fetch_x_offset_16_31 = *p_fill_word_third;
		break;
	}
	*p_count = (*p_count & 0xFFFF0000u) | count;
}

/* Per-frame update of an object that takes hits, mainly boss parts. A pending hit subtracts damage from
   health (scaled down by player_count when combat_detail bit 6 is set, otherwise 2) and credits it
   through add_boss_damage_to_player, then the object either dies (targetable bits cleared, flags bit 3
   and state 255 set, wave command pushed) or flashes with a hit sound; maximum health ignores hits, with
   no hit it ticks the hit flash timer, and boss_death_cleanup removes it like a kill. */
void CONSOLE_ORIGINAL(update_wave_entity)(uint32_t entity, uint32_t *p_timer_count, uint32_t *p_spawn_ready, uint32_t *p_spawn_index, uint32_t *p_sub_entity_flags)
{
	uint8_t sound_byte = 0;
	uint32_t object = 0;
	uint16_t health = 0, health_2 = 0, health_3 = 0, health_4 = 0, health_5 = 0;

	OBJECT(entity)->combat &= ~2u;
	if (boss_death_cleanup != 0u && (OBJECT(entity)->combat_detail & 0x20u) == 0u && OBJECT(entity)->health != 0xFFFFu && (OBJECT(entity)->combat & 0x40u) != 0u)
	{
		OBJECT(entity)->combat &= 0x3Eu;
		OBJECT(entity)->flags |= 8u;
		OBJECT(entity)->state = 0xFFu;
		tick_group_hit_flash_timer(entity, p_timer_count, p_spawn_ready, p_spawn_index, p_sub_entity_flags);
		return;
	}
	if ((OBJECT(entity)->combat & 1u) == 0u)
	{
		tick_group_hit_flash_timer(entity, p_timer_count, p_spawn_ready, p_spawn_index, p_sub_entity_flags);
		return;
	}
	if (OBJECT(entity)->health == 0xFFFFu)
	{
		OBJECT(entity)->combat &= ~1u;
		if ((OBJECT(entity)->combat & 0x40u) == 0u)
			return;
		sound_byte = 0x4Fu;
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	OBJECT(entity)->combat &= ~1u;
	if ((OBJECT(entity)->combat_detail & 0x40u) != 0u)
	{
		if (player_count >= 4u)
		{
			*p_sub_entity_flags = (*p_sub_entity_flags & ~0xFFFFu) | 0xAu;
			fetch_x_offset_0_7 = *p_sub_entity_flags;
			*p_sub_entity_flags = (*p_sub_entity_flags & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
			add_boss_damage_to_player(*p_sub_entity_flags, entity);
			health = OBJECT(entity)->health;
			OBJECT(entity)->health = health - *p_sub_entity_flags;
			if (health <= (uint16_t)*p_sub_entity_flags)
			{
				OBJECT(entity)->combat &= 0x3Fu;
				OBJECT(entity)->flags |= 8u;
				OBJECT(entity)->state = 0xFFu;
				tick_group_hit_flash_timer(entity, p_timer_count, p_spawn_ready, p_spawn_index, p_sub_entity_flags);
				queue_score_for_hit(0u, entity);
				return;
			}
		}
		else if (player_count >= 3u)
		{
			*p_sub_entity_flags = (*p_sub_entity_flags & ~0xFFFFu) | 0xBu;
			fetch_x_offset_0_7 = *p_sub_entity_flags;
			*p_sub_entity_flags = (*p_sub_entity_flags & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
			add_boss_damage_to_player(*p_sub_entity_flags, entity);
			health_2 = OBJECT(entity)->health;
			OBJECT(entity)->health = health_2 - *p_sub_entity_flags;
			if (health_2 <= (uint16_t)*p_sub_entity_flags)
			{
				OBJECT(entity)->combat &= 0x3Fu;
				OBJECT(entity)->flags |= 8u;
				OBJECT(entity)->state = 0xFFu;
				tick_group_hit_flash_timer(entity, p_timer_count, p_spawn_ready, p_spawn_index, p_sub_entity_flags);
				queue_score_for_hit(0u, entity);
				return;
			}
		}
		else if (player_count >= 2u)
		{
			*p_sub_entity_flags = (*p_sub_entity_flags & ~0xFFFFu) | 0xCu;
			fetch_x_offset_0_7 = *p_sub_entity_flags;
			*p_sub_entity_flags = (*p_sub_entity_flags & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
			add_boss_damage_to_player(*p_sub_entity_flags, entity);
			health_3 = OBJECT(entity)->health;
			OBJECT(entity)->health = health_3 - *p_sub_entity_flags;
			if (health_3 <= (uint16_t)*p_sub_entity_flags)
			{
				OBJECT(entity)->combat &= 0x3Fu;
				OBJECT(entity)->flags |= 8u;
				OBJECT(entity)->state = 0xFFu;
				tick_group_hit_flash_timer(entity, p_timer_count, p_spawn_ready, p_spawn_index, p_sub_entity_flags);
				queue_score_for_hit(0u, entity);
				return;
			}
		}
		else
		{
			*p_sub_entity_flags = (*p_sub_entity_flags & ~0xFFFFu) | 0x10u;
			fetch_x_offset_0_7 = *p_sub_entity_flags;
			*p_sub_entity_flags = (*p_sub_entity_flags & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
			add_boss_damage_to_player(*p_sub_entity_flags, entity);
			health_4 = OBJECT(entity)->health;
			OBJECT(entity)->health = health_4 - *p_sub_entity_flags;
			if (health_4 <= (uint16_t)*p_sub_entity_flags)
			{
				OBJECT(entity)->combat &= 0x3Fu;
				OBJECT(entity)->flags |= 8u;
				OBJECT(entity)->state = 0xFFu;
				tick_group_hit_flash_timer(entity, p_timer_count, p_spawn_ready, p_spawn_index, p_sub_entity_flags);
				queue_score_for_hit(0u, entity);
				return;
			}
		}
	}
	else
	{
		health_5 = OBJECT(entity)->health;
		OBJECT(entity)->health = health_5 - 2u;
		if (health_5 <= 2u)
		{
			OBJECT(entity)->combat &= 0x3Fu;
			OBJECT(entity)->flags |= 8u;
			OBJECT(entity)->state = 0xFFu;
			tick_group_hit_flash_timer(entity, p_timer_count, p_spawn_ready, p_spawn_index, p_sub_entity_flags);
			queue_score_for_hit(0u, entity);
			return;
		}
	}
	OBJECT(entity)->combat |= 2u;
	if ((OBJECT(entity)->combat_detail & 0x80u) != 0u)
	{
		sound_byte = 0x52u;
		queue_or_play_sound(sound_byte, 0u);
	}
	object = entity;
	queue_fixed_score_for_hit(object);
	if ((OBJECT(entity)->combat_detail & 0x10u) != 0u)
	{
		return;
	}
	*p_timer_count = set_group_hit_flash_colour(entity);
	OBJECT(entity)->colour_hold = 2u;
}

/* Runs check_sprite_collision at the given probe point under the enemy and sets its x_speed to zero when
   the ground found is tile kind 3, returning the collision tile, distance and y through the out
   parameters. */
void check_enemy_ground_collision(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t y_position = 0, y_position_2 = 0;

	y_position = x_position;
	fetch_x_offset_0_7 = y_position;
	y_position_2 = (uint16_t)tile_number;
	probe_tile_number_8_15 = tile_number;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &y_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found && (uint8_t)probe_tile_kind_0_15 == 3u)
		OBJECT(enemy)->x_speed = 0;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* While bit 2 of animation_flags is set, looks for a player vertically close to the object with
   check_vertical_proximity_four_zones: if none is found it clears the bit on the object and the one
   after it, otherwise it switches the object to animation 27 with its flags cleared; either way step is
   incremented. */
uint32_t check_vertical_proximity_with_timer(uint32_t vertical_distance, uint32_t object)
{
	uint32_t in_proximity = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return vertical_distance;
	check_vertical_proximity_four_zones(object, &vertical_distance, &in_proximity);
	if (in_proximity == 0u)
	{
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
	}
	else
	{
		OBJECT(object)->animation = 0x1Bu;
		OBJECT(object)->animation_flags = 0u;
	}
	OBJECT(object)->step++;
	return vertical_distance;
}

/* Unless the object is already in animation 27, checks with check_vertical_proximity_four_zones whether
   a player is vertically close and, if so, switches the object to animation 27 with its animation flags
   cleared. */
uint32_t check_vertical_proximity_entry(uint32_t vertical_distance, uint32_t object)
{
	uint32_t in_proximity = 0;

	if (OBJECT(object)->animation != 0x1Bu)
	{
		check_vertical_proximity_four_zones(object, &vertical_distance, &in_proximity);
		if (in_proximity)
		{
			OBJECT(object)->animation = 0x1Bu;
			OBJECT(object)->animation_flags = 0u;
		}
	}
	return vertical_distance;
}

/* Checks the four player objects in order with check_object_vertical_proximity and stops at the first
   one that is close, which is left in nearby_player; carry is set when one is found. */
void check_vertical_proximity_four_zones(uint32_t object, uint32_t *p_vertical_distance, uint32_t *p_in_proximity)
{
	uint32_t other_object = 0;

	nearby_player = SPRITE_RAM + 0x1C80u;
	other_object = SPRITE_RAM + 0x1C80u;
	check_object_vertical_proximity(object, other_object, p_vertical_distance, p_in_proximity);
	if (*p_in_proximity == 0u)
	{
		nearby_player = SPRITE_RAM + 0x1F80u;
		other_object = SPRITE_RAM + 0x1F80u;
		check_object_vertical_proximity(object, other_object, p_vertical_distance, p_in_proximity);
		if (*p_in_proximity == 0u)
		{
			nearby_player = SPRITE_RAM + 0x2280u;
			other_object = SPRITE_RAM + 0x2280u;
			check_object_vertical_proximity(object, other_object, p_vertical_distance, p_in_proximity);
			if (*p_in_proximity == 0u)
			{
				nearby_player = SPRITE_RAM + 0x2580u;
				other_object = SPRITE_RAM + 0x2580u;
				check_object_vertical_proximity(object, other_object, p_vertical_distance, p_in_proximity);
			}
		}
	}
}

/* Sets carry when the other object is active, lies within 24 pixels of the object horizontally, and has
   a y between 0 and 95 less than the object's y; the vertical distance is returned. */
void check_object_vertical_proximity(uint32_t object, uint32_t other_object, uint32_t *p_vertical_distance, uint32_t *p_in_proximity)
{
	uint16_t vertical_distance = (uint16_t)*p_vertical_distance;

	*p_in_proximity = 0u;
	if (OBJECT(other_object)->flags != 0u)
	{
		vertical_distance = (uint16_t)(OBJECT(object)->x - OBJECT(other_object)->x + 0x18u);
		fetch_x_offset_0_7 = vertical_distance;
		*p_in_proximity = vertical_distance < 0x30u;
		if (vertical_distance < 0x30u)
		{
			vertical_distance = (uint16_t)(OBJECT(object)->y - OBJECT(other_object)->y);
			fetch_x_offset_0_7 = vertical_distance;
			*p_in_proximity = vertical_distance < 0x60u;
		}
	}
	*p_vertical_distance = (*p_vertical_distance & 0xFFFF0000u) | vertical_distance;
}

/* Clears carry, then when the action_time of the object after it is non-zero checks the four player
   objects in order with check_object_horizontal_proximity until one is close (left in nearby_player);
   carry is set when one is found. */
void check_horizontal_proximity_four_zones(uint32_t object, uint32_t *p_horizontal_distance, uint32_t *p_in_proximity)
{
	uint32_t other_object = 0;

	*p_in_proximity = 0u;
	if (OBJECT(object + 0x80u)->action_time != 0u)
	{
		nearby_player = SPRITE_RAM + 0x1C80u;
		other_object = SPRITE_RAM + 0x1C80u;
		check_object_horizontal_proximity(object, other_object, p_horizontal_distance, p_in_proximity);
		if (*p_in_proximity == 0u)
		{
			nearby_player = SPRITE_RAM + 0x1F80u;
			other_object = SPRITE_RAM + 0x1F80u;
			check_object_horizontal_proximity(object, other_object, p_horizontal_distance, p_in_proximity);
			if (*p_in_proximity == 0u)
			{
				nearby_player = SPRITE_RAM + 0x2280u;
				other_object = SPRITE_RAM + 0x2280u;
				check_object_horizontal_proximity(object, other_object, p_horizontal_distance, p_in_proximity);
				if (*p_in_proximity == 0u)
				{
					nearby_player = SPRITE_RAM + 0x2580u;
					other_object = SPRITE_RAM + 0x2580u;
					check_object_horizontal_proximity(object, other_object, p_horizontal_distance, p_in_proximity);
				}
			}
		}
	}
}

/* Sets in_proximity when the other object is an active player (flags set and combat bit 7 set) within
   about 36 pixels horizontally and 24 vertically of the object, and in that case sets the object's
   mirrored flag when its x is not below the player's x. */
void check_object_horizontal_proximity(uint32_t object, uint32_t other_object, uint32_t *p_horizontal_distance, uint32_t *p_in_proximity)
{
	uint16_t horizontal_distance = (uint16_t)*p_horizontal_distance;
	uint8_t mirrored = 0;
	uint16_t vertical_distance = 0;

	*p_in_proximity = 0u;
	if (OBJECT(other_object)->flags != 0u && (OBJECT(other_object)->combat & 0x80u) != 0u)
	{
		horizontal_distance = (uint16_t)(OBJECT(object)->x - OBJECT(other_object)->x + 0x24u);
		fetch_x_offset_0_7 = horizontal_distance;
		*p_in_proximity = horizontal_distance < 0x48u;
		if (horizontal_distance < 0x48u)
		{
			vertical_distance = (uint16_t)(OBJECT(object)->y - OBJECT(other_object)->y + 0x18u);
			*p_in_proximity = vertical_distance < 0x30u;
			if (vertical_distance < 0x30u)
			{
				mirrored = 0u;
				if (horizontal_distance >= 0x24u)
					mirrored++;
				OBJECT(object)->mirrored = mirrored;
				*p_in_proximity = 1u;
			}
		}
	}
	*p_horizontal_distance = (*p_horizontal_distance & 0xFFFF0000u) | horizontal_distance;
}

/* Sets carry when the object may go on to turn toward a player: always when section_flags bit 7 is set
   or the action_time of the object after it is zero, otherwise only if pick_random_active_player finds
   an active player, which it leaves in nearby_player. */
void select_target_player(uint32_t object, uint32_t *p_slot_index, uint32_t *p_slot_offset, uint32_t *p_carry)
{
	if ((section_flags & 0x80u) != 0u || OBJECT(object + 0x80u)->action_time == 0u)
		*p_carry = 1u;
	else
		pick_random_active_player(p_slot_index, p_slot_offset, p_carry);
}

/* Builds a mask of the four players that are active, then picks one at random (or the first active one
   when the random pick is inactive), leaves it in nearby_player and sets the carry; the carry is clear
   when no player is active. */
void pick_random_active_player(uint32_t *p_slot_index, uint32_t *p_slot_offset, uint32_t *p_no_free_sprite_slot)
{
	uint8_t flag_value = 0;
	uint32_t other_object = 0;
	uint8_t mask_before_first_shift = 0, mask_before_second_shift = 0, mask_before_third_shift = 0;

	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	flag_value = 1u;
	other_object = SPRITE_RAM + 0x1C80u;
	add_active_player_to_mask(flag_value, other_object);
	flag_value = 2u;
	other_object = SPRITE_RAM + 0x1F80u;
	add_active_player_to_mask(flag_value, other_object);
	flag_value = 4u;
	other_object = SPRITE_RAM + 0x2280u;
	add_active_player_to_mask(flag_value, other_object);
	*p_slot_offset = 8u;
	nearby_player = SPRITE_RAM + 0x2580u;
	other_object = SPRITE_RAM + 0x2580u;
	add_active_player_to_mask(*p_slot_offset, other_object);
	*p_slot_offset = generate_random_seed(*p_slot_offset);
	*p_slot_offset = LINKED(*p_slot_offset, (uint16_t)*p_slot_offset >> 5);
	*p_slot_offset = LINKED(*p_slot_offset, *p_slot_offset & 3u);
	*p_slot_index = fetch_x_offset_0_7 & 0xFFu;
	if ((*p_slot_index & shl32(1u, (int)((uint8_t)*p_slot_offset))) == 0u)
	{
		*p_slot_offset = 0u;
		mask_before_first_shift = fetch_x_offset_0_7;
		*p_slot_index = mask_before_first_shift >> 1;
		fetch_x_offset_0_7 = *p_slot_index;
		if ((mask_before_first_shift & 1u) == 0u)
		{
			*p_slot_offset = (uint8_t)(*p_slot_offset + 1u);
			mask_before_second_shift = *p_slot_index;
			*p_slot_index = mask_before_second_shift >> 1;
			fetch_x_offset_0_7 = *p_slot_index;
			if ((mask_before_second_shift & 1u) == 0u)
			{
				*p_slot_offset = (uint8_t)(*p_slot_offset + 1u);
				mask_before_third_shift = *p_slot_index;
				*p_slot_index = mask_before_third_shift >> 1;
				fetch_x_offset_0_7 = *p_slot_index;
				if ((mask_before_third_shift & 1u) == 0u)
				{
					*p_slot_offset = (uint8_t)(*p_slot_offset + 1u);
					*p_no_free_sprite_slot = *p_slot_index & 1u;
					fetch_x_offset_0_7 = *p_slot_index >> 1;
					if (*p_slot_index & 1u)
					{
						*p_slot_offset = LINKED(*p_slot_offset, (uint16_t)(*p_slot_offset << 2));
						nearby_player = player_slot_addresses[(uint16_t)*p_slot_offset / 4u];
						*p_no_free_sprite_slot = 1u;
					}
					return;
				}
			}
		}
	}
	*p_slot_offset = LINKED(*p_slot_offset, (uint16_t)(*p_slot_offset << 2));
	nearby_player = player_slot_addresses[(uint16_t)*p_slot_offset / 4u];
	*p_no_free_sprite_slot = 1u;
}

/* ORs flag_value into the running mask of active players when the given player object is in play (flags
   non-zero and combat bit 7 set). */
void add_active_player_to_mask(uint8_t flag_value, uint32_t other_object)
{
	if (OBJECT(other_object)->flags != 0u && (OBJECT(other_object)->combat & 0x80u) != 0u)
		fetch_x_offset_0_7 = (uint8_t)(fetch_x_offset_0_7 | flag_value);
}

/* Draws a random number and sets the object's wait timer to a random multiple of 16 from 16 to 64,
   returning the value. */
uint32_t set_random_wait(uint32_t seed, uint32_t object)
{
	seed = generate_random_seed(seed);
	seed = seed & ~0xCFu;
	seed = (seed & ~0xFFu) | (uint8_t)(seed + 0x10u);
	OBJECT(object)->wait = seed;
	return seed;
}

/* Returns 1 only in the first loop of stage 0 while layer_a_progress is below 1536, so only in the early
   part of the first stage, and 0 otherwise. */
uint32_t check_screen_scroll_position(void)
{
	uint32_t early_first_stage = 0;

	if (second_loop != 0u || stage_number != 0u)
	{
		early_first_stage = 0u;
		return early_first_stage;
	}
	early_first_stage = layer_a_progress < 0x600u;
	return early_first_stage;
}

/* Picks one of five wave tables from the high byte of the player's link, stage_number and bit 5 of its
   contact_mask, then starts the next wave batch from it with initialise_wave_batch and returns the
   entity result. */
void initialise_wave_batch_for_player(uint32_t player, uint32_t *p_entity_result, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_extend)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	table_address = wave_batch_child_type_minus_55_link_state_2_ADDRESS;
	if ((uint8_t)(OBJECT(player)->link >> 8u) != 2u)
	{
		table_address = wave_batch_child_type_minus_94_link_state_3_ADDRESS;
		if ((uint8_t)(OBJECT(player)->link >> 8u) != 3u)
		{
			table_address = wave_batch_child_type_minus_41_stage_2_ADDRESS;
			if (stage_number != 2u)
			{
				table_address = wave_batch_child_type_minus_41_default_ADDRESS;
				if ((OBJECT(player)->contact_mask & 0x20u) != 0u)
					table_address = child_script_01e99e_ADDRESS;
			}
		}
	}
	initialise_wave_batch(player, table_address, &ignored, p_y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_extend);
	*p_entity_result = probe_x_0_7 & 0xFFu;
}

/* Counts down action_time of the object after the rider when it is non-zero, then runs
   run_rider_state_dispatch with this rider type's probe offset record and action handler table. */
void rider_run_box_handler(uint32_t rider, uint32_t *p_speed, uint32_t *p_direction, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t position_data = 0;

	if (OBJECT(rider + 0x80u)->action_time != 0u)
		OBJECT(rider + 0x80u)->action_time--;
	position_data = rider_state_probe_box_b_ADDRESS;
	*p_target_slot_out = code_table_01e9fa_ADDRESS;
	run_rider_state_dispatch(rider, position_data, p_speed, p_direction, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
}

/* Loads the probe offsets from the given record into the probe variables, negating the second x offset
   when the rider is mirrored, then calls the handler that the rider's action selects in the given
   handler table. */
void run_rider_state_dispatch(uint32_t rider, uint32_t position_data, uint32_t *p_x_position, uint32_t *p_tile_data, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_handler_table)
{
	uint32_t tile_data = *p_tile_data;
	uint16_t second_probe_x_offset = 0;
	uint32_t jump_target = 0;

	*p_x_position = (*p_x_position & ~0xFFFFu) | RIDER_PROBE_OFFSETS(position_data)->x;
	probe_x_8_15 = *p_x_position;
	position_data += 2u;
	probe_y_0_15 = RIDER_PROBE_OFFSETS(position_data - 0x2u)->y;
	position_data += 2u;
	second_probe_x_offset = RIDER_PROBE_OFFSETS(position_data - 0x4u)->second_x;
	second_probe_x_0_15 = second_probe_x_offset;
	tile_data = (tile_data & ~0xFFFFu) | RIDER_PROBE_OFFSETS(position_data - 0x4u)->tile_data;
	probe_tile_number_8_15 = tile_data;
	if (OBJECT(rider)->mirrored != 0u)
		second_probe_x_0_15 = (uint16_t)(0u - second_probe_x_offset);
	jump_target = mem_read32(*p_handler_table + (OBJECT(rider)->action << 2));
	switch (jump_target)
	{
	case update_rider_map_collisions_ADDRESS:
		update_rider_map_collisions(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case resolve_player_rider_collisions_ADDRESS:
		resolve_player_rider_collisions(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case handle_rider_downward_shooting_ADDRESS:
		handle_rider_downward_shooting(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case handle_rider_upward_shooting_ADDRESS:
		handle_rider_upward_shooting(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_collision_bounce_check_ADDRESS:
		rider_collision_bounce_check(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_collision_direction_check_ADDRESS:
		rider_collision_direction_check(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_collision_knockback_check_ADDRESS:
		rider_collision_knockback_check(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_platform_jump_collision_check_ADDRESS:
		rider_platform_jump_collision_check(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case process_rider_physics_ADDRESS:
		process_rider_physics(rider, p_x_position, &tile_data, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case empty_placeholder_one_ADDRESS:
		empty_placeholder_one();
		break;
	case empty_placeholder_two_ADDRESS:
		empty_placeholder_two();
		break;
	case dispatch_rider_direction_action_ADDRESS:
		dispatch_rider_direction_action(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_collision_action_ADDRESS:
		dispatch_rider_collision_action(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_step_action_ADDRESS:
		dispatch_rider_step_action(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_step_normal_ADDRESS:
		rider_step_normal(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_step_knockback_check_ADDRESS:
		rider_step_knockback_check(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_step_recovery_ADDRESS:
		rider_step_recovery(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_post_step_action_ADDRESS:
		dispatch_rider_post_step_action(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case resolve_rider_map_sprite_hit_ADDRESS:
		resolve_rider_map_sprite_hit(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case resolve_rider_collision_state_ADDRESS:
		resolve_rider_collision_state(tile_data, rider, p_x_position, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case update_rider_mounted_state_ADDRESS:
		update_rider_mounted_state(tile_data, rider, p_x_position, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case update_rider_platform_state_ADDRESS:
		update_rider_platform_state(tile_data, rider, p_x_position, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case check_rider_map_and_shoot_ADDRESS:
		check_rider_map_and_shoot(tile_data, rider, p_x_position, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_step_jump_and_landing_ADDRESS:
		rider_step_jump_and_landing(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_dispatch_collision_substates_ADDRESS:
		rider_dispatch_collision_substates(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case enemy_state_collision_dispatch_ADDRESS:
		enemy_state_collision_dispatch(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_movement_and_bounce_ADDRESS:
		rider_movement_and_bounce(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_collision_dispatch_ADDRESS:
		rider_collision_dispatch(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_dispatch_platform_states_ADDRESS:
		rider_dispatch_platform_states(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_dispatch_jump_states_ADDRESS:
		rider_dispatch_jump_states(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_check_vertical_proximity_walk_ADDRESS:
		rider_check_vertical_proximity_walk(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_check_vertical_proximity_fall_ADDRESS:
		rider_check_vertical_proximity_fall(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_dispatch_platform_fall_ADDRESS:
		rider_dispatch_platform_fall(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_update_state_transitions_ADDRESS:
		rider_update_state_transitions(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_dispatch_state_with_animations_ADDRESS:
		rider_dispatch_state_with_animations(rider, p_x_position, &tile_data, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_collision_check_ADDRESS:
		dispatch_rider_collision_check(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case handle_rider_mounted_physics_ADDRESS:
		handle_rider_mounted_physics(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_main_state_ADDRESS:
		dispatch_rider_main_state(rider, p_x_position, &tile_data, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_hit_type_a_ADDRESS:
		dispatch_rider_hit_type_a(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_hit_type_b_ADDRESS:
		dispatch_rider_hit_type_b(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_shot_hit_types_ADDRESS:
		dispatch_rider_shot_hit_types(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case handle_rider_platform_landing_ADDRESS:
		handle_rider_platform_landing(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case resolve_rider_sprite_collisions_ADDRESS:
		resolve_rider_sprite_collisions(tile_data, rider, p_x_position, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case update_rider_surface_state_ADDRESS:
		update_rider_surface_state(tile_data, rider, p_x_position, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_check_platform_landing_ADDRESS:
		rider_check_platform_landing(tile_data, rider, p_x_position, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case resolve_rider_platform_collision_ADDRESS:
		resolve_rider_platform_collision(tile_data, rider, p_x_position, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case resolve_state_landing_ADDRESS:
		resolve_state_landing(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_ground_surface_check_ADDRESS:
		rider_ground_surface_check(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_map_bounce_check_ADDRESS:
		rider_map_bounce_check(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_map_stop_or_launch_ADDRESS:
		rider_map_stop_or_launch(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_collision_state_dispatch_ADDRESS:
		rider_collision_state_dispatch(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_state_update_ADDRESS:
		dispatch_rider_state_update(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_movement_state_dispatch_ADDRESS:
		rider_movement_state_dispatch(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_jump_up_to_surface_ADDRESS:
		rider_jump_up_to_surface(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_dismount_on_platform_ADDRESS:
		rider_dismount_on_platform(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_map_animations_update_ADDRESS:
		rider_map_animations_update(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_landing_animations_ADDRESS:
		rider_landing_animations(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_dismount_handler_ADDRESS:
		rider_dismount_handler(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_landing_collision_check_ADDRESS:
		rider_landing_collision_check(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_state_twenty_update_ADDRESS:
		rider_state_twenty_update(rider, p_x_position, &tile_data, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_walk_direction_check_ADDRESS:
		rider_walk_direction_check(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_walk_landing_direction_ADDRESS:
		rider_walk_landing_direction(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_multi_state_dispatch_ADDRESS:
		rider_multi_state_dispatch(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_collision_state_ADDRESS:
		dispatch_rider_collision_state(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case dispatch_rider_landing_state_ADDRESS:
		dispatch_rider_landing_state(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_map_anim_sprite_collision_ADDRESS:
		rider_map_anim_sprite_collision(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case check_rider_mounted_platform_ADDRESS:
		check_rider_mounted_platform(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case check_rider_platform_collision_alt_ADDRESS:
		check_rider_platform_collision_alt(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case resolve_rider_hit_dispatch_ADDRESS:
		resolve_rider_hit_dispatch(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	case rider_map_movement_response_ADDRESS:
		rider_map_movement_response(*p_x_position, tile_data, rider, p_collision_tile, p_y_distance, p_y_position, p_handler_table);
		break;
	}
	*p_tile_data = (*p_tile_data & 0xFFFF0000u) | (tile_data & 0xFFFFu);
}

/* Runs the rider's landing step unless enter_state_20 takes over. On step 0 it starts animation 2 with a
   random wait of 8 to 23; later it probes the ground under the rider and sets the next action from the
   tile kind (platform landing, slope walks, ledge check when a player is close, action resets, state 38
   or 11). */
void handle_rider_platform_landing(uint16_t x_position, uint32_t y_position, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y, uint32_t *p_target_object)
{
	uint32_t updated_y = *p_updated_y;
	uint32_t carry = 0, ignored = 0;
	uint16_t recheck_y = 0, x_position_2 = 0, y_position_2 = 0;
	uint32_t landing_random_seed = 0, left_caller = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position_2 = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(x_position, y_position_2, y_position, rider, p_collision_tile, p_y_distance, &updated_y, &landing_random_seed, p_target_object);
		if (OBJECT(rider)->step != 0u)
		{
			updated_y = (uint16_t)second_probe_x_0_15;
			fetch_x_offset_0_7 = updated_y;
			y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			y_position_3 = (uint16_t)y_position;
			check_sprite_collision(y_position, rider, 0u, p_collision_tile, p_y_distance, &updated_y, &y_position_3, p_target_object, &carry, &ignored);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (carry || (uint8_t)probe_tile_kind_0_15 == 1u || (uint8_t)probe_tile_kind_0_15 == 2u)
			{
				if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
				{
					*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(rider)->y += *p_y_distance;
					x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
					recheck_y = probe_y_0_15 & 0xFFFFu;
					x_position_2 = second_probe_x_0_15 & 0xFFFFu;
					y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
					check_enemy_platform_landing(x_position, recheck_y, x_position_2, y_position, rider, p_collision_tile, p_y_distance, &updated_y, p_target_object);
				}
				else
				{
					x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
					updated_y = x_position;
					fetch_x_offset_0_7 = updated_y;
					y_position_3 = (uint16_t)probe_y_0_15;
					check_sprite_collision(y_position, rider, 0u, p_collision_tile, p_y_distance, &updated_y, &y_position_3, p_target_object, &carry, &ignored);
					probe_tile_kind_0_15 = *p_collision_tile;
					if (carry == 0u)
						reset_object_state_to_seven(rider);
					else
					{
						*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
						apply_offset_to_position(*p_collision_tile, rider, *p_target_object);
						*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						OBJECT(rider)->y += *p_y_distance;
						check_horizontal_proximity_four_zones(rider, &updated_y, &carry);
						if (carry)
							check_ledge_and_set_state(x_position, y_position, rider, p_collision_tile, p_y_distance, &updated_y, p_target_object);
						else
						{
							switch ((uint8_t)probe_tile_kind_0_15)
							{
							case 5:
								reset_object_state_to_seven(rider);
								break;
							case 3:
								x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
								recheck_y = probe_y_0_15 & 0xFFFFu;
								x_position_2 = second_probe_x_0_15 & 0xFFFFu;
								y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
								check_enemy_platform_landing(x_position, recheck_y, x_position_2, y_position, rider, p_collision_tile, p_y_distance, &updated_y, p_target_object);
								break;
							case 1:
								set_player_state_from_flag_high(rider);
								break;
							case 2:
								set_player_state_from_flag_low(rider);
								break;
							case 4:
								reset_player_state_for_platform(rider);
								break;
							case 6:
								skip_rider_collision_step();
								break;
							case 0:
							case 7:
							case 9:
							case 11:
							case 12:
							case 13:
							case 14:
							case 15:
								reset_sprite_state_and_velocities(rider);
								break;
							case 8:
								set_player_state_38(rider);
								break;
							case 10:
								set_player_state_11(rider, *p_target_object);
								break;
							}
						}
					}
				}
			}
			else
				set_player_state_six(rider);
		}
		else
		{
			landing_random_seed = set_random_wait(landing_random_seed, rider);
			OBJECT(rider)->step++;
			OBJECT(rider)->animation = 2u;
			OBJECT(rider)->animation_flags = 0u;
			landing_random_seed = generate_random_seed(landing_random_seed);
			OBJECT(rider)->wait = ((uint8_t)landing_random_seed >> 4) + 8u;
		}
	}
	*p_updated_y = (*p_updated_y & 0xFFFF0000u) | (updated_y & 0xFFFFu);
}

/* Asks check_ledge_ahead whether ground continues ahead: if not, the object turns around (mirrored
   flips) and gets action 5, otherwise it gets action 24; step and speeds are cleared either way. */
void check_ledge_and_set_state(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t no_ledge_ahead = 0;

	check_ledge_ahead(x_position, tile_number, object, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot, &no_ledge_ahead);
	if (no_ledge_ahead)
	{
		OBJECT(object)->action = 0x18u;
		clear_player_state_and_velocities(object);
		return;
	}
	OBJECT(object)->mirrored ^= 1u;
	OBJECT(object)->action = 5u;
	clear_player_state_and_velocities(object);
}

/* Sets the object's state byte to seven and clears its state counter and all velocities. */
void reset_object_state_to_seven(uint32_t object)
{
	OBJECT(object)->action = 7u;
	clear_player_state_and_velocities(object);
}

/* Sets the player's state byte to 6 and resets the state counter and velocities. */
void set_player_state_six(uint32_t player)
{
	OBJECT(player)->action = 6u;
	clear_player_state_and_velocities(player);
}

/* Probes 72 pixels below the tile for platform ground (kind 6 or 3) and sets action 5 when there is
   none; otherwise probes the second point, setting action 7 when it has no ground or is tile kind 5, and
   turning the enemy around (mirrored flips) with action 1 when it does. */
void check_enemy_platform_landing(uint16_t recheck_x, uint16_t recheck_y, uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_hit_y, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t hit_y = 0, y_position = 0;

	hit_y = x_position;
	fetch_x_offset_0_7 = hit_y;
	y_position = (uint16_t)(tile_number + 0x48u);
	probe_tile_number_8_15 = tile_number;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &hit_y, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || ((uint8_t)probe_tile_kind_0_15 != 6u && (uint8_t)probe_tile_kind_0_15 != 3u))
	{
		OBJECT(enemy)->action = 5u;
		clear_player_state_and_velocities(enemy);
	}
	else
	{
		hit_y = recheck_x;
		fetch_x_offset_0_7 = hit_y;
		y_position = recheck_y;
		probe_tile_number_8_15 = tile_number;
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &hit_y, &y_position, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
			reset_object_state_to_seven(enemy);
		else
		{
			OBJECT(enemy)->mirrored ^= 1u;
			reset_sprite_state_and_velocities(enemy);
		}
	}
	*p_hit_y = (*p_hit_y & 0xFFFF0000u) | (hit_y & 0xFFFFu);
}

/* Sets the player's state byte to 5 and resets the state counter and velocities. */
void set_player_state_five(uint32_t player)
{
	OBJECT(player)->action = 5u;
	clear_player_state_and_velocities(player);
}

/* Sets action 4 when the object is mirrored, otherwise action 3, then clears step and speeds. */
void set_player_state_from_flag_high(uint32_t player)
{
	if (OBJECT(player)->mirrored != 0u)
	{
		OBJECT(player)->action = 4u;
		clear_player_state_and_velocities(player);
		return;
	}
	OBJECT(player)->action = 3u;
	clear_player_state_and_velocities(player);
}

/* Sets action 3 when the object is mirrored, otherwise action 4, then clears step and speeds. */
void set_player_state_from_flag_low(uint32_t player)
{
	if (OBJECT(player)->mirrored != 0u)
	{
		OBJECT(player)->action = 3u;
		clear_player_state_and_velocities(player);
		return;
	}
	OBJECT(player)->action = 4u;
	clear_player_state_and_velocities(player);
}

/* Sets the player's state byte to 2 and resets the state counter and velocities. */
void reset_player_state_for_platform(uint32_t player)
{
	OBJECT(player)->action = 2u;
	clear_player_state_and_velocities(player);
}

/* An empty handler that does nothing. */
void skip_rider_collision_step(void)
{
}

/* Sets the player's state byte to 1 and resets the state counter and velocities. */
void reset_sprite_state_and_velocities(uint32_t player)
{
	OBJECT(player)->action = 1u;
	clear_player_state_and_velocities(player);
}

/* Sets the player's state to 38 and clears its state counter and velocities. */
void set_player_state_38(uint32_t player)
{
	OBJECT(player)->action = 0x26u;
	clear_player_state_and_velocities(player);
}

/* Stores the source object in the link of the object after the player, copies two position words from
   the source into the player's x_fraction and y_fraction, sets action 11 and clears step and speeds. */
void set_player_state_11(uint32_t player, uint32_t source)
{
	OBJECT(player + 0x80u)->link = source;
	OBJECT(player)->x_fraction = OBJECT(source)->x_fraction;
	OBJECT(player)->y_fraction = OBJECT(source)->y_fraction;
	OBJECT(player)->action = 0xBu;
	clear_player_state_and_velocities(player);
}

/* Probes the ground 24 pixels ahead of the object (the other way when mirrored, and 24 pixels up or down
   for the two slope tile kinds) and sets no_ledge_ahead when ground of the same kind continues there; it
   is clear when the ground is missing or different, or the tile underfoot is kind 6. */
void check_ledge_ahead(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot, uint32_t *p_no_ledge_ahead)
{
	uint32_t y_position = *p_y_position;
	uint32_t ignored = 0;
	uint16_t horizontal_probe_offset = 0, probe_x_offset = 0, probe_y_offset = 0, slope_probe_offset = 0, vertical_probe_offset = 0;
	uint32_t ledge_probe_y = 0, probe_y_with_offset = 0, y_position_2 = 0;

	if ((uint8_t)probe_tile_kind_0_15 == 1u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = x_position;
		ledge_probe_y = (uint16_t)probe_y_0_15;
		horizontal_probe_offset = 0x18u;
		probe_x_8_15 = 0x18u;
		probe_y_offset = 0x18u;
		probe_y_0_15 = 0x18u;
		if (OBJECT(object)->mirrored != 0u)
		{
			horizontal_probe_offset = (uint16_t)(0u - horizontal_probe_offset);
			probe_x_8_15 = horizontal_probe_offset;
			probe_y_offset = (uint16_t)(0u - probe_y_offset);
			probe_y_0_15 = probe_y_offset;
		}
		y_position = (uint16_t)(y_position + horizontal_probe_offset);
		fetch_x_offset_0_7 = y_position;
		ledge_probe_y = (uint16_t)(ledge_probe_y + probe_y_offset);
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &y_position, &ledge_probe_y, p_target_slot, p_no_ledge_ahead, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (*p_no_ledge_ahead)
		{
			if ((uint8_t)probe_tile_kind_0_15 == 1u)
				*p_no_ledge_ahead = 1u;
			else
				*p_no_ledge_ahead = 0u;
		}
	}
	else if ((uint8_t)probe_tile_kind_0_15 == 2u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = x_position;
		probe_y_with_offset = (uint16_t)probe_y_0_15;
		slope_probe_offset = 0x18u;
		probe_x_8_15 = 0x18u;
		vertical_probe_offset = 0xFFE8u;
		probe_y_0_15 = 0xFFE8u;
		if (OBJECT(object)->mirrored != 0u)
		{
			slope_probe_offset = (uint16_t)(0u - slope_probe_offset);
			probe_x_8_15 = slope_probe_offset;
			vertical_probe_offset = (uint16_t)(0u - vertical_probe_offset);
			probe_y_0_15 = vertical_probe_offset;
		}
		y_position = (uint16_t)(y_position + slope_probe_offset);
		fetch_x_offset_0_7 = y_position;
		probe_y_with_offset = (uint16_t)(probe_y_with_offset + vertical_probe_offset);
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &y_position, &probe_y_with_offset, p_target_slot, p_no_ledge_ahead, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (*p_no_ledge_ahead)
		{
			if ((uint8_t)probe_tile_kind_0_15 != 2u)
				*p_no_ledge_ahead = 0u;
			else
				*p_no_ledge_ahead = 1u;
		}
	}
	else if ((uint8_t)probe_tile_kind_0_15 == 4u || (uint8_t)probe_tile_kind_0_15 != 6u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = x_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		probe_x_offset = 0x18u;
		probe_x_8_15 = 0x18u;
		if (OBJECT(object)->mirrored != 0u)
		{
			probe_x_offset = (uint16_t)(0u - probe_x_offset);
			probe_x_8_15 = probe_x_offset;
		}
		y_position = (uint16_t)(y_position + probe_x_offset);
		fetch_x_offset_0_7 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &y_position, &y_position_2, p_target_slot, p_no_ledge_ahead, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (*p_no_ledge_ahead)
		{
			if ((uint8_t)probe_tile_kind_0_15 == 0u || (uint8_t)probe_tile_kind_0_15 >= 8u || (uint8_t)probe_tile_kind_0_15 == 4u)
				*p_no_ledge_ahead = 1u;
			else
				*p_no_ledge_ahead = 0u;
		}
	}
	else
		*p_no_ledge_ahead = 0u;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Per-frame ground handling for a rider unless enter_state_20 takes over. On step 0 it turns the rider
   near the screen edges and sets it moving along its own angle with animation 3; later it probes the
   ground and sets the next action from the tile kind, with a ledge check when a player is close. */
void resolve_rider_sprite_collisions(uint32_t tile_number, uint32_t object, uint32_t *p_updated_x_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, ignored_3 = 0;
	uint16_t recheck_y = 0, tile_kind_shifted = 0, x_position = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object_2 = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	*p_updated_x_position = (*p_updated_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(*p_updated_x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_y_position, &ignored, &ignored_2);
	if (OBJECT(object)->step == 0u)
	{
		if ((section_flags & 0x80u) != 0u)
			OBJECT(object)->mirrored = 1u;
		else if (OBJECT(object + 0x80u)->action_time != 0u)
		{
			if ((int16_t)OBJECT(object)->x < 0 || X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_LEFT(0xF)))
				OBJECT(object)->mirrored = 1u;
			else if (X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_LEFT(0)))
				OBJECT(object)->wait = 1u;
			else if (!X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_RIGHT(0)))
			{
				if (!X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_RIGHT(0x30)))
					OBJECT(object)->mirrored = 0u;
				else
					OBJECT(object)->wait = 1u;
			}
		}
		*p_updated_x_position = (*p_updated_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_updated_y_position = (*p_updated_y_position & ~0xFFFFu) | (uint16_t)*p_updated_x_position;
		fetch_x_offset_0_7 = *p_updated_y_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_y_position, &y_position_2, p_target_slot, &carry, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			reset_object_state_to_seven(object);
			return;
		}
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		if (OBJECT(object)->animation != 3u)
		{
			OBJECT(object)->animation = 3u;
			OBJECT(object)->animation_flags = 0u;
		}
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | OBJECT(object)->angle;
		if (OBJECT(object)->mirrored != 0u)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		object_2 = object;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | OBJECT(object_2)->speed;
		ground_distance_0_7 = *p_y_distance;
		*p_updated_y_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
		return;
	}
	*p_updated_y_position = (*p_updated_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_updated_y_position;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	y_position_2 = (uint16_t)tile_number;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_y_position, &y_position_2, p_target_slot, &carry, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u && (uint8_t)probe_tile_kind_0_15 != 1u && (uint8_t)probe_tile_kind_0_15 != 2u)
	{
		set_player_state_six(object);
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		*p_updated_x_position = (*p_updated_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		recheck_y = probe_y_0_15 & 0xFFFFu;
		x_position = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_enemy_platform_landing(*p_updated_x_position, recheck_y, x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_y_position, p_target_slot);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_updated_y_position = (*p_updated_y_position & ~0xFFFFu) | (uint16_t)*p_updated_x_position;
	fetch_x_offset_0_7 = *p_updated_y_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_y_position, &y_position_2, p_target_slot, &carry, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		reset_object_state_to_seven(object);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
	apply_offset_to_position(*p_collision_tile, object, *p_target_slot);
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_y_distance;
	check_horizontal_proximity_four_zones(object, p_updated_y_position, &carry);
	if (carry)
	{
		check_ledge_and_set_state(*p_updated_x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_y_position, p_target_slot);
		return;
	}
	tile_kind_shifted = (uint16_t)((uint32_t)(int8_t)probe_tile_kind_0_15 << 2);
	switch (tile_kind_shifted)
	{
	case 20:
		set_player_state_six(object);
		return;
	case 12:
		set_player_state_five(object);
		return;
	case 4:
		set_player_state_from_flag_high(object);
		return;
	case 8:
		set_player_state_from_flag_low(object);
		return;
	case 16:
		reset_player_state_for_platform(object);
		return;
	case 24:
		skip_rider_collision_step();
		return;
	case 28:
	case 32:
	case 36:
	case 52:
	case 56:
	case 60:
		reset_sprite_state_and_velocities(object);
		return;
	case 40:
		set_player_state_11(object, *p_target_slot);
		return;
	case 0:
	case 44:
	case 48:
		face_target_player_after_wait(tile_kind_shifted, object, p_updated_x_position, p_updated_y_position);
		return;
	}
}

/* Picks a target player with select_target_player and, once the object's wait timer has run out (a
   non-zero wait counts down first), sets a new random wait with set_random_wait and turns the object
   toward that player with update_object_facing. */
void face_target_player_after_wait(uint32_t slot_offset, uint32_t enemy, uint32_t *p_facing, uint32_t *p_sprite_attribute)
{
	uint32_t carry = 0;
	uint32_t target_object = 0;
	uint8_t wait = 0;

	select_target_player(enemy, p_sprite_attribute, &slot_offset, &carry);
	if (carry == 0u)
	{
		return;
	}
	if (OBJECT(enemy)->wait != 0u)
	{
		wait = OBJECT(enemy)->wait;
		OBJECT(enemy)->wait = wait - 1u;
		if (wait != 1u)
		{
			return;
		}
	}
	set_random_wait(slot_offset, enemy);
	*p_sprite_attribute = (*p_sprite_attribute & ~0xFFu) | OBJECT(nearby_player)->contact_mask;
	*p_sprite_attribute = (*p_sprite_attribute & ~0xFFu) | ((uint8_t)*p_sprite_attribute >> 4);
	fetch_x_offset_0_7 = *p_sprite_attribute & 3u;
	target_object = nearby_player;
	update_object_facing(enemy, target_object, p_facing, p_sprite_attribute);
}

/* Chooses the object's mirrored flag when the object after it has step 0: set when section_flags bit 7
   is set, else set when x is below 288 if that object's action_time is zero (marking its step), else set
   when the target's x is below the object's x. Always resets the object's step to 0. */
void update_object_facing(uint32_t object, uint32_t target_object, uint32_t *p_facing, uint32_t *p_distance)
{
	uint16_t distance = (uint16_t)*p_distance;

	if (OBJECT(object + 0x80u)->step == 0u)
	{
		*p_facing = 0u;
		probe_x_8_15 = 0u;
		if ((section_flags & 0x80u) != 0u)
			*p_facing = (uint8_t)(*p_facing + 1u);
		else if (OBJECT(object + 0x80u)->action_time == 0u)
		{
			OBJECT(object + 0x80u)->step = 1u;
			if (OBJECT(object)->x < 0x120u)
				*p_facing = (uint8_t)(*p_facing + 1u);
		}
		else
		{
			distance = OBJECT(target_object)->x;
			fetch_x_offset_0_7 = distance;
			if (distance < OBJECT(object)->x)
				*p_facing = (uint8_t)(*p_facing + 1u);
		}
		OBJECT(object)->mirrored = *p_facing;
	}
	OBJECT(object)->step = 0u;
	*p_distance = (*p_distance & 0xFFFF0000u) | distance;
}

/* Per-frame ground handling for a rider on a surface unless enter_state_20 takes over. On step 0 it
   turns the rider near the screen edges and sets it moving along its own angle with animation 4; later
   it probes the ground and sets the next action from the tile kind, turning around at platform edges and
   checking ledges when a player is close. */
void update_rider_surface_state(uint32_t tile_number, uint32_t rider, uint32_t *p_x_position, uint32_t *p_surface_type, uint32_t *p_speed, uint32_t *p_y_position, uint32_t *p_source_object)
{
	uint32_t carry = 0, ignored_3 = 0;
	uint16_t surface_kind_shifted = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(*p_x_position, y_position, tile_number, rider, p_surface_type, p_speed, p_y_position, &ignored, &ignored_2);
	if (OBJECT(rider)->step == 0u)
	{
		if ((section_flags & 0x80u) != 0u)
			OBJECT(rider)->mirrored = 1u;
		else if (OBJECT(rider + 0x80u)->action_time != 0u)
		{
			if ((int16_t)OBJECT(rider)->x < 0 || X_BETWEEN(OBJECT(rider)->x, PAST_LEFT(0x70), PAST_LEFT(0xF)))
				OBJECT(rider)->mirrored = 1u;
			else if (X_BETWEEN(OBJECT(rider)->x, PAST_LEFT(0x70), PAST_LEFT(0)))
				OBJECT(rider)->wait = 1u;
			else if (!X_BETWEEN(OBJECT(rider)->x, PAST_LEFT(0x70), PAST_RIGHT(0)))
			{
				if (!X_BETWEEN(OBJECT(rider)->x, PAST_LEFT(0x70), PAST_RIGHT(0x30)))
					OBJECT(rider)->mirrored = 0u;
				else
					OBJECT(rider)->wait = 1u;
			}
		}
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)*p_x_position;
		fetch_x_offset_0_7 = *p_y_position;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, rider, 0u, p_surface_type, p_speed, p_y_position, &y_position_3, p_source_object, &carry, &ignored_3);
		probe_tile_kind_0_15 = *p_surface_type;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			reset_object_state_to_seven(rider);
			return;
		}
		OBJECT(rider)->step++;
		*p_speed = (*p_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->y += *p_speed;
		if (OBJECT(rider)->animation != 4u)
		{
			OBJECT(rider)->animation = 4u;
			OBJECT(rider)->animation_flags = 0u;
		}
		*p_surface_type = (*p_surface_type & ~0xFFu) | OBJECT(rider)->angle;
		if (OBJECT(rider)->mirrored != 0u)
			*p_surface_type = (*p_surface_type & ~0xFFu) | (uint8_t)(0u - *p_surface_type);
		object = rider;
		*p_speed = (*p_speed & ~0xFFFFu) | OBJECT(object)->speed;
		ground_distance_0_7 = *p_speed;
		*p_y_position = set_sprite_direction_vector(*p_surface_type, *p_speed, object);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_y_position;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	y_position_3 = (uint16_t)tile_number;
	check_sprite_collision(tile_number, rider, 0u, p_surface_type, p_speed, p_y_position, &y_position_3, p_source_object, &carry, &ignored_3);
	probe_tile_kind_0_15 = *p_surface_type;
	if (carry == 0u && (uint8_t)probe_tile_kind_0_15 != 1u && (uint8_t)probe_tile_kind_0_15 != 2u)
	{
		OBJECT(rider)->action = 6u;
		clear_player_state_and_velocities(rider);
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
	{
		*p_speed = (*p_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->y += *p_speed;
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
		fetch_x_offset_0_7 = *p_y_position;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		y_position_3 = (uint16_t)(tile_number + 0x48u);
		check_sprite_collision(tile_number, rider, 0u, p_surface_type, p_speed, p_y_position, &y_position_3, p_source_object, &carry, &ignored_3);
		probe_tile_kind_0_15 = *p_surface_type;
		if (carry == 0u || ((uint8_t)probe_tile_kind_0_15 != 6u && (uint8_t)probe_tile_kind_0_15 != 3u))
		{
			OBJECT(rider)->action = 0x16u;
			clear_player_state_and_velocities(rider);
			return;
		}
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)*p_x_position;
		fetch_x_offset_0_7 = *p_y_position;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, rider, 0u, p_surface_type, p_speed, p_y_position, &y_position_3, p_source_object, &carry, &ignored_3);
		probe_tile_kind_0_15 = *p_surface_type;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			reset_object_state_to_seven(rider);
			return;
		}
		OBJECT(rider)->mirrored ^= 1u;
		OBJECT(rider)->action = 2u;
		clear_player_state_and_velocities(rider);
		return;
	}
	*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)*p_x_position;
	fetch_x_offset_0_7 = *p_y_position;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, rider, 0u, p_surface_type, p_speed, p_y_position, &y_position_3, p_source_object, &carry, &ignored_3);
	probe_tile_kind_0_15 = *p_surface_type;
	if (carry == 0u)
	{
		reset_object_state_to_seven(rider);
		return;
	}
	*p_surface_type = (*p_surface_type & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
	apply_offset_to_position(*p_surface_type, rider, *p_source_object);
	*p_speed = (*p_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(rider)->y += *p_speed;
	check_horizontal_proximity_four_zones(rider, p_y_position, &carry);
	if (carry)
	{
		check_ledge_and_set_state(*p_x_position, tile_number, rider, p_surface_type, p_speed, p_y_position, p_source_object);
		return;
	}
	surface_kind_shifted = (uint16_t)((uint32_t)(int8_t)probe_tile_kind_0_15 << 2);
	switch (surface_kind_shifted)
	{
	case 20:
		reset_object_state_to_seven(rider);
		return;
	case 4:
		set_player_state_from_flag_high(rider);
		return;
	case 8:
		set_player_state_from_flag_low(rider);
		return;
	case 0:
	case 28:
	case 36:
	case 44:
	case 48:
	case 52:
	case 56:
	case 60:
		reset_sprite_state_and_velocities(rider);
		return;
	case 32:
		set_player_state_38(rider);
		return;
	case 40:
		set_player_state_11(rider, *p_source_object);
		return;
	case 12:
	case 24:
		set_player_state_22(rider);
		return;
	case 16:
		choose_player_and_face_after_wait(surface_kind_shifted, rider, p_x_position, p_y_position);
		return;
	}
}

/* Sets the player's state to 22 and clears its state counter and velocities. */
void set_player_state_22(uint32_t player)
{
	OBJECT(player)->action = 0x16u;
	clear_player_state_and_velocities(player);
}

/* Picks a target player with select_target_player and, once the object's wait timer has run out (a
   non-zero wait counts down first), sets a new random wait with set_random_wait and turns the object
   toward that player with update_object_facing. */
void choose_player_and_face_after_wait(uint32_t slot_offset, uint32_t object, uint32_t *p_facing, uint32_t *p_sprite_index)
{
	uint32_t carry = 0;
	uint32_t target_object = 0;
	uint8_t wait = 0;

	select_target_player(object, p_sprite_index, &slot_offset, &carry);
	if (carry)
	{
		if (OBJECT(object)->wait == 0u)
		{
			set_random_wait(slot_offset, object);
			*p_sprite_index = (*p_sprite_index & ~0xFFu) | OBJECT(nearby_player)->contact_mask;
			*p_sprite_index = (*p_sprite_index & ~0xFFu) | ((uint8_t)*p_sprite_index >> 4);
			*p_sprite_index = *p_sprite_index & ~0xFCu;
			if ((uint8_t)*p_sprite_index == ((OBJECT(object)->contact_mask >> 4) & 3u))
			{
				target_object = nearby_player;
				fetch_x_offset_0_7 = *p_sprite_index;
				update_object_facing(object, target_object, p_facing, p_sprite_index);
				return;
			}
			target_object = nearby_player;
			fetch_x_offset_0_7 = *p_sprite_index;
			update_object_facing(object, target_object, p_facing, p_sprite_index);
			return;
		}
		wait = OBJECT(object)->wait;
		OBJECT(object)->wait = wait - 1u;
		if (wait == 1u)
		{
			set_random_wait(slot_offset, object);
			*p_sprite_index = (*p_sprite_index & ~0xFFu) | OBJECT(nearby_player)->contact_mask;
			*p_sprite_index = (*p_sprite_index & ~0xFFu) | ((uint8_t)*p_sprite_index >> 4);
			*p_sprite_index = *p_sprite_index & ~0xFCu;
			if ((uint8_t)*p_sprite_index == ((OBJECT(object)->contact_mask >> 4) & 3u))
			{
				target_object = nearby_player;
				fetch_x_offset_0_7 = *p_sprite_index;
				update_object_facing(object, target_object, p_facing, p_sprite_index);
				return;
			}
			target_object = nearby_player;
			fetch_x_offset_0_7 = *p_sprite_index;
			update_object_facing(object, target_object, p_facing, p_sprite_index);
			return;
		}
	}
}

/* Per-frame ground handling for a rider unless enter_state_20 takes over. On step 0 it turns the rider
   near the screen edges and sets it moving at a fixed angle with animation 3; later it checks the ground
   at the second probe point (ledge check when a player is close, platform landing on tile kind 3) and
   sets the next action from the tile kind under it. */
void rider_check_platform_landing(uint32_t tile_number, uint32_t rider, uint32_t *p_x_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, ignored_3 = 0;
	uint16_t collision_tile_shifted = 0, recheck_y = 0, x_position = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(*p_x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, &ignored, &ignored_2);
	if (OBJECT(rider)->step == 0u)
	{
		if ((section_flags & 0x80u) != 0u)
			OBJECT(rider)->mirrored = 1u;
		else if (OBJECT(rider + 0x80u)->action_time != 0u)
		{
			if ((int16_t)OBJECT(rider)->x < 0 || X_BETWEEN(OBJECT(rider)->x, PAST_LEFT(0x70), PAST_LEFT(0xF)))
				OBJECT(rider)->mirrored = 1u;
			else if (X_BETWEEN(OBJECT(rider)->x, PAST_LEFT(0x70), PAST_LEFT(0)))
				OBJECT(rider)->wait = 1u;
			else if (!X_BETWEEN(OBJECT(rider)->x, PAST_LEFT(0x70), PAST_RIGHT(0)))
			{
				if (!X_BETWEEN(OBJECT(rider)->x, PAST_LEFT(0x70), PAST_RIGHT(0x30)))
					OBJECT(rider)->mirrored = 0u;
				else
					OBJECT(rider)->wait = 1u;
			}
		}
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)*p_x_position;
		fetch_x_offset_0_7 = *p_y_position;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			reset_object_state_to_seven(rider);
			return;
		}
		OBJECT(rider)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->y += *p_y_distance;
		if (OBJECT(rider)->animation != 3u)
		{
			OBJECT(rider)->animation = 3u;
			OBJECT(rider)->animation_flags = 0u;
		}
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x20u;
		if (OBJECT(rider)->mirrored != 0u)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		object = rider;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | OBJECT(object)->speed;
		ground_distance_0_7 = *p_y_distance;
		*p_y_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_y_position;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	y_position_3 = (uint16_t)tile_number;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry)
	{
		check_horizontal_proximity_four_zones(rider, p_y_position, &carry);
		if (carry)
		{
			check_ledge_and_set_state(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
			return;
		}
		if ((uint8_t)probe_tile_kind_0_15 == 3u)
		{
			*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			recheck_y = probe_y_0_15 & 0xFFFFu;
			x_position = second_probe_x_0_15 & 0xFFFFu;
			tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			check_enemy_platform_landing(*p_x_position, recheck_y, x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
			return;
		}
	}
	*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)*p_x_position;
	fetch_x_offset_0_7 = *p_y_position;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		reset_object_state_to_seven(rider);
		return;
	}
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(rider)->y += *p_y_distance;
	collision_tile_shifted = (uint16_t)((uint32_t)(int8_t)probe_tile_kind_0_15 << 2);
	switch (collision_tile_shifted)
	{
	case 20:
		reset_object_state_to_seven(rider);
		return;
	case 12:
		set_player_state_five(rider);
		return;
	case 16:
		reset_player_state_for_platform(rider);
		return;
	case 24:
		skip_rider_collision_step();
		return;
	case 0:
	case 28:
	case 36:
	case 44:
	case 48:
	case 52:
	case 56:
	case 60:
		reset_sprite_state_and_velocities(rider);
		return;
	case 32:
		set_player_state_38(rider);
		return;
	case 40:
		set_player_state_11(rider, *p_target_slot);
		return;
	case 4:
		face_player_when_unmirrored_else_action_four(collision_tile_shifted, rider, p_x_position, p_y_position);
		return;
	case 8:
		face_player_when_mirrored_else_action_four(collision_tile_shifted, rider, p_x_position, p_y_position);
		return;
	}
}

/* When the enemy is not mirrored it picks a target player and turns toward them with
   face_target_player_after_wait, otherwise it sets action 4 and clears step and speeds. */
void face_player_when_unmirrored_else_action_four(uint16_t sprite_attribute, uint32_t enemy, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	if (OBJECT(enemy)->mirrored == 0u)
	{
		face_target_player_after_wait(sprite_attribute, enemy, p_offscreen_flag, p_slot_offset);
		return;
	}
	OBJECT(enemy)->action = 4u;
	clear_player_state_and_velocities(enemy);
}

/* When the enemy is mirrored it picks a target player and turns toward them with
   face_target_player_after_wait, otherwise it sets action 4 and clears step and speeds. */
void face_player_when_mirrored_else_action_four(uint16_t sprite_attribute, uint32_t enemy, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	if (OBJECT(enemy)->mirrored != 0u)
	{
		face_target_player_after_wait(sprite_attribute, enemy, p_offscreen_flag, p_slot_offset);
		return;
	}
	OBJECT(enemy)->action = 4u;
	clear_player_state_and_velocities(enemy);
}

/* Per-frame ground handling for a rider unless enter_state_20 takes over. On step 0 it turns the rider
   near the screen edges and sets it moving at a fixed angle with animation 3; later it checks the ground
   (platform landing on tile kind 3, ledge check when a player is close) and sets the next action from
   the tile kind under it. */
void resolve_rider_platform_collision(uint32_t tile_number, uint32_t rider, uint32_t *p_x_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, ignored_3 = 0;
	uint16_t recheck_y = 0, tile_type_index = 0, x_position = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(*p_x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored_2, &ignored);
	if (OBJECT(rider)->step == 0u)
	{
		if ((section_flags & 0x80u) != 0u)
			OBJECT(rider)->mirrored = 1u;
		else if (OBJECT(rider + 0x80u)->action_time != 0u)
		{
			if ((int16_t)OBJECT(rider)->x < 0 || X_BETWEEN(OBJECT(rider)->x, PAST_LEFT(0x70), PAST_LEFT(0xF)))
				OBJECT(rider)->mirrored = 1u;
			else if (X_BETWEEN(OBJECT(rider)->x, PAST_LEFT(0x70), PAST_LEFT(0)))
				OBJECT(rider)->wait = 1u;
			else if (!X_BETWEEN(OBJECT(rider)->x, PAST_LEFT(0x70), PAST_RIGHT(0)))
			{
				if (!X_BETWEEN(OBJECT(rider)->x, PAST_LEFT(0x70), PAST_RIGHT(0x30)))
					OBJECT(rider)->mirrored = 0u;
				else
					OBJECT(rider)->wait = 1u;
			}
		}
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)*p_x_position;
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			reset_object_state_to_seven(rider);
			return;
		}
		OBJECT(rider)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->y += *p_y_distance;
		if (OBJECT(rider)->animation != 3u)
		{
			OBJECT(rider)->animation = 3u;
			OBJECT(rider)->animation_flags = 0u;
		}
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x60u;
		if (OBJECT(rider)->mirrored != 0u)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		object = rider;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | OBJECT(object)->speed;
		ground_distance_0_7 = *p_y_distance;
		*p_updated_x_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_updated_x_position;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	y_position_2 = (uint16_t)tile_number;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, &ignored, &carry, &ignored_3);
	if (carry && (uint8_t)*p_collision_tile == 3u)
	{
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		recheck_y = probe_y_0_15 & 0xFFFFu;
		x_position = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_enemy_platform_landing(*p_x_position, recheck_y, x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
	*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)*p_x_position;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		reset_object_state_to_seven(rider);
		return;
	}
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(rider)->y += *p_y_distance;
	check_horizontal_proximity_four_zones(rider, p_updated_x_position, &carry);
	if (carry)
	{
		check_ledge_and_set_state(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
	tile_type_index = (uint16_t)((uint32_t)(int8_t)probe_tile_kind_0_15 << 2);
	switch (tile_type_index)
	{
	case 20:
		reset_object_state_to_seven(rider);
		return;
	case 12:
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		recheck_y = probe_y_0_15 & 0xFFFFu;
		x_position = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_enemy_platform_landing(*p_x_position, recheck_y, x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 16:
		reset_player_state_for_platform(rider);
		return;
	case 24:
		skip_rider_collision_step();
		return;
	case 0:
	case 28:
	case 36:
	case 44:
	case 48:
	case 52:
	case 56:
	case 60:
		reset_sprite_state_and_velocities(rider);
		return;
	case 32:
		set_player_state_38(rider);
		return;
	case 40:
		set_player_state_11(rider, *p_target_slot);
		return;
	case 4:
		face_player_when_mirrored_else_action_three(tile_type_index, rider, p_x_position, p_updated_x_position);
		return;
	case 8:
		face_player_when_unmirrored_else_action_three(tile_type_index, rider, p_x_position, p_updated_x_position);
		return;
	}
}

/* When the enemy is mirrored it picks a target player and turns toward them with
   face_target_player_after_wait, otherwise it sets action 3 and clears step and speeds. */
void face_player_when_mirrored_else_action_three(uint16_t layer_slot, uint32_t enemy, uint32_t *p_facing, uint32_t *p_sprite_attribute)
{
	if (OBJECT(enemy)->mirrored != 0u)
	{
		face_target_player_after_wait(layer_slot, enemy, p_facing, p_sprite_attribute);
		return;
	}
	OBJECT(enemy)->action = 3u;
	clear_player_state_and_velocities(enemy);
}

/* When the enemy is mirrored it sets action 3 and clears step and speeds, otherwise it picks a target
   player and turns toward them with face_target_player_after_wait. */
void face_player_when_unmirrored_else_action_three(uint16_t layer_slot, uint32_t enemy, uint32_t *p_facing, uint32_t *p_sprite_attribute)
{
	if (OBJECT(enemy)->mirrored != 0u)
	{
		OBJECT(enemy)->action = 3u;
		clear_player_state_and_velocities(enemy);
		return;
	}
	face_target_player_after_wait(layer_slot, enemy, p_facing, p_sprite_attribute);
}

/* Unless enter_state_20 takes over, updates the rider's map direction and then, by the rider's step (0,
   1 or 2), runs check_sprite_bounce_ledge, snap_enemy_to_ground or check_object_tile_landing. */
void resolve_state_landing(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch (OBJECT(rider)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_sprite_bounce_ledge(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		snap_enemy_to_ground(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_object_tile_landing(x_position, y_position, tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks the ground at the given point: with none, or on tile kind 5, sets action 7; otherwise advances
   step, snaps y to the ground, switches to animation 7 and calls bounce_off_ledge. */
void check_sprite_bounce_ledge(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint16_t x_position_2 = 0;
	uint32_t y_position_2 = 0;

	*p_x_position_result = (*p_x_position_result & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_x_position_result;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_x_position_result, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		reset_object_state_to_seven(object);
		return;
	}
	OBJECT(object)->step++;
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_y_distance;
	OBJECT(object)->animation = 7u;
	x_position_2 = second_probe_x_0_15 & 0xFFFFu;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	bounce_off_ledge(x_position_2, tile_number, object, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
}

/* Resets the animation flags and launches the object along a fixed angle (negated when mirrored), faster
   when ground is found 40 pixels below the point and slower when it is not. */
void bounce_off_ledge(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_direction, uint32_t *p_collision_speed, uint32_t *p_result_vector, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t landing_probe_x = 0, y_position = 0;

	OBJECT(object)->animation_flags = 0u;
	landing_probe_x = x_position;
	fetch_x_offset_0_7 = landing_probe_x;
	y_position = (uint16_t)(tile_number + 0x28u);
	check_sprite_collision(tile_number, object, 0u, p_collision_direction, p_collision_speed, &landing_probe_x, &y_position, p_target_slot, &ground_found, &ignored);
	if (ground_found)
	{
		*p_collision_direction = (*p_collision_direction & ~0xFFu) | 8u;
		if (OBJECT(object)->mirrored != 0u)
			*p_collision_direction = (*p_collision_direction & ~0xFFu) | (uint8_t)(0u - *p_collision_direction);
		*p_collision_speed = (*p_collision_speed & ~0xFFFFu) | 0x640u;
		ground_distance_0_7 = *p_collision_speed;
		*p_result_vector = set_object_direction_vector(*p_collision_direction, *p_collision_speed, object);
		return;
	}
	*p_collision_direction = (*p_collision_direction & ~0xFFu) | 8u;
	if (OBJECT(object)->mirrored != 0u)
		*p_collision_direction = (*p_collision_direction & ~0xFFu) | (uint8_t)(0u - *p_collision_direction);
	*p_collision_speed = (*p_collision_speed & ~0xFFFFu) | 0x540u;
	ground_distance_0_7 = *p_collision_speed;
	*p_result_vector = set_object_direction_vector(*p_collision_direction, *p_collision_speed, object);
}

/* Limits the enemy's y_speed, then while that speed is negative or zero checks the ground under it: on
   ground it lands (y snapped, speeds cleared, step advanced, flags bit 6 set on the object two slots
   on), on platform tiles (kind 6 or 3) only when none is found 8 pixels higher; in stage 4 near the top
   of the screen it calls set_player_state_32 instead. */
void snap_enemy_to_ground(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_screen_y, uint32_t *p_target_slot)
{
	uint32_t screen_y = *p_screen_y;
	uint32_t ground_found = 0, ignored = 0;
	uint16_t x_position_2 = 0;
	uint32_t y_position_2 = 0;
	uint16_t stack = 0;

	limit_object_fall_speed(enemy);
	if (OBJECT(enemy)->y_speed < 0)
	{
		x_position_2 = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_enemy_ground_collision(x_position_2, tile_number, enemy, p_collision_tile, p_y_distance, &screen_y, p_target_slot);
		if (stage_number != 4u || (int16_t)OBJECT(enemy)->y >= 0x10)
		{
			screen_y = x_position;
			fetch_x_offset_0_7 = screen_y;
			y_position_2 = y_position;
			check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &screen_y, &y_position_2, p_target_slot, &ground_found, &ignored);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (ground_found && (uint8_t)probe_tile_kind_0_15 != 5u)
			{
				if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
				{
					*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					stack = *p_y_distance;
					screen_y = x_position;
					fetch_x_offset_0_7 = screen_y;
					y_position_2 = (uint16_t)(y_position - 8u);
					check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &screen_y, &y_position_2, p_target_slot, &ground_found, &ignored);
					probe_tile_kind_0_15 = *p_collision_tile;
					if (ground_found == 0u || ((uint8_t)probe_tile_kind_0_15 != 6u && (uint8_t)probe_tile_kind_0_15 != 3u))
					{
						*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
						ground_distance_0_7 = *p_y_distance;
						*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						OBJECT(enemy)->y += *p_y_distance;
						clear_object_velocities(enemy);
						OBJECT(enemy)->step++;
						OBJECT(enemy + 0x100u)->flags |= 0x40u;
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
					clear_object_velocities(enemy);
					OBJECT(enemy)->step++;
					OBJECT(enemy + 0x100u)->flags |= 0x40u;
				}
			}
		}
		else
			set_player_state_32(enemy);
	}
	else if ((uint16_t)OBJECT(enemy)->y_speed == 0u)
	{
		OBJECT(enemy)->animation_flags &= ~4u;
		x_position_2 = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_enemy_ground_collision(x_position_2, tile_number, enemy, p_collision_tile, p_y_distance, &screen_y, p_target_slot);
		if (stage_number != 4u || (int16_t)OBJECT(enemy)->y >= 0x10)
		{
			screen_y = x_position;
			fetch_x_offset_0_7 = screen_y;
			y_position_2 = y_position;
			check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &screen_y, &y_position_2, p_target_slot, &ground_found, &ignored);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (ground_found && (uint8_t)probe_tile_kind_0_15 != 5u)
			{
				if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
				{
					*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					stack = *p_y_distance;
					screen_y = x_position;
					fetch_x_offset_0_7 = screen_y;
					y_position_2 = (uint16_t)(y_position - 8u);
					check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &screen_y, &y_position_2, p_target_slot, &ground_found, &ignored);
					probe_tile_kind_0_15 = *p_collision_tile;
					if (ground_found == 0u || ((uint8_t)probe_tile_kind_0_15 != 6u && (uint8_t)probe_tile_kind_0_15 != 3u))
					{
						*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
						ground_distance_0_7 = *p_y_distance;
						*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						OBJECT(enemy)->y += *p_y_distance;
						clear_object_velocities(enemy);
						OBJECT(enemy)->step++;
						OBJECT(enemy + 0x100u)->flags |= 0x40u;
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
					clear_object_velocities(enemy);
					OBJECT(enemy)->step++;
					OBJECT(enemy + 0x100u)->flags |= 0x40u;
				}
			}
		}
		else
			set_player_state_32(enemy);
	}
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
}

/* Puts the object at y 16 and starts action 32: sets flags bit 5, clears combat bits 6 and 7 and the low
   nibble of combat_detail, stores in hit a direction taken from its angle (negated when mirrored), and
   clears step and speeds. */
void set_player_state_32(uint32_t player)
{
	uint8_t facing_direction = 0;

	OBJECT(player)->y = 0x10u;
	OBJECT(player)->flags |= 0x20u;
	OBJECT(player)->combat &= 0x3Fu;
	OBJECT(player)->combat_detail &= ~0xFu;
	facing_direction = OBJECT(player)->angle;
	if (OBJECT(player)->mirrored != 0u)
		facing_direction = (uint8_t)(0u - facing_direction);
	OBJECT(player)->hit = (facing_direction & ~0xFu) | 1u;
	OBJECT(player)->action = 0x20u;
	clear_player_state_and_velocities(player);
}

/* Probes the tile at the given point: with no ground it sets action 7; otherwise it snaps y to the
   ground and sets the action from the tile kind (5 gives 7, 8 gives 38, 10 gives 11 with the source
   object linked, 4 gives 15, the other kinds give 14). */
void check_object_tile_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t result_x_position = 0, y_position_2 = 0;

	result_x_position = x_position;
	fetch_x_offset_0_7 = result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, sr_system, p_collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		reset_object_state_to_seven(object);
	else
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 5:
			reset_object_state_to_seven(object);
			break;
		case 8:
			set_player_state_38(object);
			break;
		case 10:
			set_player_state_11(object, *p_target_slot);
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
			set_player_state_14(object);
			break;
		case 4:
			set_player_state_15(object);
			break;
		}
	}
	*p_result_x_position = (*p_result_x_position & 0xFFFF0000u) | (result_x_position & 0xFFFFu);
}

/* Sets the player's state to 14 and clears its state counter and velocities. */
void set_player_state_14(uint32_t player)
{
	OBJECT(player)->action = 0xEu;
	clear_player_state_and_velocities(player);
}

/* Sets the player's state to 15 and clears its state counter and velocities. */
void set_player_state_15(uint32_t player)
{
	OBJECT(player)->action = 0xFu;
	clear_player_state_and_velocities(player);
}

/* Unused: Subtracts an amount from the object's word at offset 0x54. */
void subtract_amount_from_object_y(uint16_t amount, uint32_t object)
{
	OBJECT(object)->y -= amount;
}

/* Looks up the handler for the given state index in the state table and dispatches to it, either
   spawning the object from parts or calling an empty stub. */
uint32_t run_object_state_handler(uint32_t result, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_6_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_object_from_parts_ADDRESS:
		return spawn_object_from_parts(object);
	case skip_object_state_handler_ADDRESS:
		skip_object_state_handler();
		return result;
	}
	unreachable();
}

/* Sets the object's animations pointer, steps its state and loads each of its parts (flags, contact
   mask, rest position, health and attack) from the parts table; the value it returns is only the loop
   counter left over from that load. */
uint32_t spawn_object_from_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, remaining_parts = 0;

	OBJECT(object)->animations = type_6_first_animation_ADDRESS;
	OBJECT(object)->state++;
	data_pointer = type_6_parts_ADDRESS;
	load_object_data_from_table(object, &remaining_parts, &ignored, &data_pointer);
	return remaining_parts;
}

/* Empty handler: the state tables point here for the states in which the object does nothing. */
void skip_object_state_handler(void)
{
}

/* Handler of one object kind: by the object's state it either does nothing or runs
   set_colour_override_nine. */
uint32_t dispatch_state_table(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_6_colour_9_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case skip_object_state_handler_ADDRESS:
		skip_object_state_handler();
		return return_value;
	case set_colour_override_nine_ADDRESS:
		return set_colour_override_nine(object);
	}
	unreachable();
}

/* Sets colour_override to 9 on the object and on the two blocks after it, then spawns its parts with
   spawn_object_from_parts. */
uint32_t set_colour_override_nine(uint32_t object)
{
	OBJECT(object)->colour_override = 9u;
	OBJECT(object + 0x80u)->colour_override = 9u;
	OBJECT(object + 0x100u)->colour_override = 9u;
	return spawn_object_from_parts(object);
}

/* Handler of another object kind: by the object's state it either does nothing or runs
   set_colour_override_ten. */
uint32_t dispatch_state_variant(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_6_colour_10_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case skip_object_state_handler_ADDRESS:
		skip_object_state_handler();
		return return_value;
	case set_colour_override_ten_ADDRESS:
		return set_colour_override_ten(object);
	}
	unreachable();
}

/* Sets colour_override to 10 on the object and on the two blocks after it, then spawns its parts with
   spawn_object_from_parts. */
uint32_t set_colour_override_ten(uint32_t object)
{
	OBJECT(object)->colour_override = 0xAu;
	OBJECT(object + 0x80u)->colour_override = 0xAu;
	OBJECT(object + 0x100u)->colour_override = 0xAu;
	return spawn_object_from_parts(object);
}

/* Handler of a third object kind: by the object's state it either does nothing or runs
   set_colour_override_six. */
uint32_t dispatch_state_alt(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_6_colour_6_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case skip_object_state_handler_ADDRESS:
		skip_object_state_handler();
		return return_value;
	case set_colour_override_six_ADDRESS:
		return set_colour_override_six(object);
	}
	unreachable();
}

/* Sets colour_override to 6 on the object and on the two blocks after it, then spawns its parts with
   spawn_object_from_parts. */
uint32_t set_colour_override_six(uint32_t object)
{
	OBJECT(object)->colour_override = 6u;
	OBJECT(object + 0x80u)->colour_override = 6u;
	OBJECT(object + 0x100u)->colour_override = 6u;
	return spawn_object_from_parts(object);
}

/* Dispatches the wave phase through a jump table, handling multi-part boss wave spawning and stub cases. */
void dispatch_wave_phase(uint16_t wave_step, uint32_t wave_object, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_out)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_10_states, 0x8u + (uint32_t)(int16_t)wave_step);
	switch (jump_target)
	{
	case spawn_multi_part_boss_wave_ADDRESS:
		spawn_multi_part_boss_wave(wave_object, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data_out);
		break;
	case skip_wave_phase_step_ADDRESS:
		skip_wave_phase_step();
		break;
	case empty_stub_2_ADDRESS:
		empty_stub_2();
		break;
	case empty_stub_3_ADDRESS:
		empty_stub_3();
		break;
	}
}

/* Sets the object's animations, loads its parts from the parts table, steps its state and starts a wave
   batch from its child script. When probe_x_0_7 comes back from the batch as 1 it links the object to
   the entity in script_arguments and copies the object's angle to that entity's first two blocks;
   otherwise it clears the object away. */
void spawn_multi_part_boss_wave(uint32_t wave_data, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_out)
{
	uint8_t angle = 0;
	uint32_t data_pointer = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, table_address = 0;

	OBJECT(wave_data)->animations = type_10_first_animation_ADDRESS;
	data_pointer = type_10_parts_ADDRESS;
	load_object_data_from_table(wave_data, p_speed_x, &ignored, &data_pointer);
	OBJECT(wave_data)->state++;
	table_address = child_script_020a98_ADDRESS;
	initialise_wave_batch(wave_data, table_address, &ignored_2, p_y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_3, &ignored_4, p_wave_data_out);
	if ((probe_x_0_7 & 0xFFu) == 1u)
	{
		OBJECT(wave_data)->link = script_arguments;
		angle = OBJECT(wave_data)->angle;
		OBJECT(script_arguments)->angle = angle;
		OBJECT(script_arguments + 0x80u)->angle = angle;
		return;
	}
	OBJECT(wave_data)->sprite_control = 0u;
	OBJECT(wave_data)->flags = 0u;
	OBJECT(wave_data)->contact_mask = 0u;
	OBJECT(wave_data)->rest_y = 0u;
	OBJECT(wave_data)->draw_order = 0u;
	OBJECT(wave_data)->frame_extra = 0u;
	OBJECT(wave_data)->status = 0u;
}

/* Empty stub that does nothing. */
void skip_wave_phase_step(void)
{
}

/* Empty stub that does nothing. */
void empty_stub_2(void)
{
}

/* Unused: Clears several word fields of the object (offsets 0, 2, 6, 0x22 and 0x60) to zero. */
void clear_object_sprite_and_flag_words(uint32_t object)
{
	OBJECT(object)->sprite_control = 0u;
	OBJECT(object)->flags = 0u;
	OBJECT(object)->contact_mask = 0u;
	OBJECT(object)->rest_y = 0u;
	OBJECT(object)->draw_order = 0u;
	OBJECT(object)->frame_extra = 0u;
	OBJECT(object)->status = 0u;
}

/* Empty stub that does nothing. */
void empty_stub_3(void)
{
}

/* Removes the object from play: zeroes its sprite control, flags, contact mask, rest position, draw
   order, frame extra and status, so the object loops skip it. */
void deactivate_object(uint32_t object)
{
	OBJECT(object)->sprite_control = 0u;
	OBJECT(object)->flags = 0u;
	OBJECT(object)->contact_mask = 0u;
	OBJECT(object)->rest_y = 0u;
	OBJECT(object)->draw_order = 0u;
	OBJECT(object)->frame_extra = 0u;
	OBJECT(object)->status = 0u;
}

/* Handler of the scenery object kind: by its state it waits out a delay, scrolls the object, initialises
   its sprite or lands it, and it deactivates the object once its y reaches the bottom of the screen. */
void dispatch_scenery_state_b(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_45_states, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case advance_scenery_state_after_delay_ADDRESS:
		advance_scenery_state_after_delay(object);
		break;
	case update_object_scroll_motion_ADDRESS:
		update_object_scroll_motion(object);
		break;
	case update_scenery_scroll_state_ADDRESS:
		update_scenery_scroll_state(object);
		break;
	case initialise_object_sprite_ADDRESS:
		initialise_object_sprite(object, p_collision_tile, p_y_distance, p_y_position);
		break;
	case clear_landing_flag_and_land_ADDRESS:
		clear_landing_flag_and_land(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	if (OBJECT(object)->y >= 0x200u)
		deactivate_object(object);
}

/* Starts the object's flight: sets its animations, loads its parts from the parts table, works out an
   aimed launch at a player with compute_launch_at_left_player, stores the negated horizontal speed as
   x_speed, starts animation 29 with draw order 64 and steps its state. */
void initialise_object_sprite(uint32_t object, uint32_t *p_count, uint32_t *p_scroll_offset, uint32_t *p_encoded_scroll)
{
	uint32_t data_pointer = 0, last_part_data = 0;

	OBJECT(object)->animations = common_type_minus_26_first_animation_ADDRESS;
	data_pointer = type_minus_45_parts_ADDRESS;
	load_object_data_from_table(object, p_count, &last_part_data, &data_pointer);
	compute_launch_at_left_player(last_part_data, object, p_scroll_offset, p_encoded_scroll);
	*p_encoded_scroll = (*p_encoded_scroll & ~0xFFFFu) | (uint16_t)(0u - *p_encoded_scroll);
	OBJECT(object)->x_speed = *p_encoded_scroll;
	OBJECT(object)->animation = 0x1Du;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->state++;
	fetch_x_offset_0_7 = *p_encoded_scroll;
}

/* Clears the animation-finished bit (animation_flags bit 2) when the rider's vertical speed is zero,
   then lands the rider on the surface below with land_rider_on_surface. */
void clear_landing_flag_and_land(uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	if ((uint16_t)OBJECT(rider)->y_speed == 0u)
		OBJECT(rider)->animation_flags &= ~4u;
	land_rider_on_surface(tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Picks a player to aim at (the first one find_live_player accepts, else a random one from
   pick_random_active_player) and links the object to it. When the object is at or to the right of that
   player it works out an aimed launch with set_aimed_launch_speeds, otherwise it uses a random launch
   from set_random_launch_speeds. Returns the horizontal speed word. */
void compute_launch_at_left_player(uint32_t random_seed, uint32_t object, uint32_t *p_scroll_x, uint32_t *p_encoded_scroll_word)
{
	uint32_t carry = 0;
	uint32_t source_object = 0, sprite_pointer = 0;
	uint32_t x_fixed = 0, x_fixed_2 = 0;

	find_live_player(&sprite_pointer, &carry);
	nearby_player = sprite_pointer;
	if (carry == 0u)
	{
		pick_random_active_player(p_encoded_scroll_word, &random_seed, &carry);
		if (carry)
		{
			OBJECT(object)->link = nearby_player;
			x_fixed = OBJECT(nearby_player)->x_fixed;
			x_fixed_2 = OBJECT(object)->x_fixed;
			*p_encoded_scroll_word = x_fixed_2 - x_fixed;
			fetch_x_offset_16_31 = *p_encoded_scroll_word;
			if (x_fixed <= x_fixed_2)
			{
				*p_encoded_scroll_word = (*p_encoded_scroll_word & 0xFFFFu) | (fetch_x_offset_16_31 & ~0xFFFFu);
				source_object = nearby_player;
				set_aimed_launch_speeds(object, source_object, p_scroll_x, p_encoded_scroll_word);
				return;
			}
		}
		*p_encoded_scroll_word = set_random_launch_speeds(*p_encoded_scroll_word, random_seed, object);
		return;
	}
	OBJECT(object)->link = nearby_player;
	x_fixed = OBJECT(nearby_player)->x_fixed;
	x_fixed_2 = OBJECT(object)->x_fixed;
	*p_encoded_scroll_word = x_fixed_2 - x_fixed;
	fetch_x_offset_16_31 = *p_encoded_scroll_word;
	if (x_fixed_2 < x_fixed)
	{
		*p_encoded_scroll_word = set_random_launch_speeds(*p_encoded_scroll_word, random_seed, object);
		return;
	}
	*p_encoded_scroll_word = (*p_encoded_scroll_word & 0xFFFFu) | (fetch_x_offset_16_31 & ~0xFFFFu);
	source_object = nearby_player;
	set_aimed_launch_speeds(object, source_object, p_scroll_x, p_encoded_scroll_word);
}

/* Like compute_launch_at_left_player but aims only at a player at or to the right of the object, and a
   random launch is used when the player is to its left, since the two x values are subtracted the other
   way round. */
void compute_launch_at_right_player(uint32_t random_seed, uint32_t object, uint32_t *p_scroll_x, uint32_t *p_encoded_scroll_word)
{
	uint32_t carry = 0;
	uint32_t source_object = 0, sprite_pointer = 0;
	uint32_t x_fixed = 0, x_fixed_2 = 0;

	find_live_player(&sprite_pointer, &carry);
	nearby_player = sprite_pointer;
	if (carry == 0u)
	{
		pick_random_active_player(p_encoded_scroll_word, &random_seed, &carry);
		if (carry)
		{
			OBJECT(object)->link = nearby_player;
			x_fixed = OBJECT(object)->x_fixed;
			x_fixed_2 = OBJECT(nearby_player)->x_fixed;
			*p_encoded_scroll_word = x_fixed_2 - x_fixed;
			fetch_x_offset_16_31 = *p_encoded_scroll_word;
			if (x_fixed <= x_fixed_2)
			{
				*p_encoded_scroll_word = (*p_encoded_scroll_word & 0xFFFFu) | (fetch_x_offset_16_31 & ~0xFFFFu);
				source_object = nearby_player;
				set_aimed_launch_speeds(object, source_object, p_scroll_x, p_encoded_scroll_word);
				return;
			}
		}
		*p_encoded_scroll_word = set_random_launch_speeds(*p_encoded_scroll_word, random_seed, object);
		return;
	}
	OBJECT(object)->link = nearby_player;
	x_fixed = OBJECT(object)->x_fixed;
	x_fixed_2 = OBJECT(nearby_player)->x_fixed;
	*p_encoded_scroll_word = x_fixed_2 - x_fixed;
	fetch_x_offset_16_31 = *p_encoded_scroll_word;
	if (x_fixed_2 < x_fixed)
	{
		*p_encoded_scroll_word = set_random_launch_speeds(*p_encoded_scroll_word, random_seed, object);
		return;
	}
	*p_encoded_scroll_word = (*p_encoded_scroll_word & 0xFFFFu) | (fetch_x_offset_16_31 & ~0xFFFFu);
	source_object = nearby_player;
	set_aimed_launch_speeds(object, source_object, p_scroll_x, p_encoded_scroll_word);
}

/* Works out an aimed launch from the distance between the object and its target: sets y_speed (a base
   value, raised for a player-side target) and y_acceleration (gravity), and hands back a horizontal
   speed word that grows with the distance (divided by 51 and capped). */
void set_aimed_launch_speeds(uint32_t object, uint32_t source_object, uint32_t *p_x_value, uint32_t *p_y_value)
{
	uint16_t y_speed = 0;
	uint16_t uncapped_x_speed = 0;

	y_speed = 0x200u;
	if ((OBJECT(source_object)->contact_mask & 0x20u) != 0u)
	{
		*p_x_value = ((*p_y_value << 16) | (*p_y_value >> 16)) & 0xFFu;
		*p_x_value = *p_x_value >> 2;
		*p_x_value = ((*p_x_value << 16) | (*p_x_value >> 16)) >> 1;
		*p_y_value = *p_y_value + 0x280000u + *p_x_value;
		*p_x_value = (*p_x_value << 16) | (*p_x_value >> 16);
		*p_x_value = (*p_x_value & ~0xFFFFu) | (uint16_t)(*p_x_value << 4);
		y_speed += *p_x_value;
	}
	*p_y_value = *p_y_value >> 8;
	*p_y_value = 0x33u == 0u ? *p_y_value : *p_y_value / 0x33u;
	fetch_x_offset_16_31 = *p_y_value;
	if (0x33u == 0u)
		halt_forever();
	*p_y_value = *p_y_value & ~0x3Fu;
	*p_x_value = (*p_x_value & ~0xFFFFu) | (uint16_t)*p_y_value;
	uncapped_x_speed = *p_x_value;
	*p_x_value = (*p_x_value & ~0xFFFFu) | (uint16_t)(uncapped_x_speed - 0x600u);
	if (uncapped_x_speed >= 0x600u)
	{
		*p_x_value = *p_x_value & ~0xFE3Fu;
		y_speed += *p_x_value;
		*p_y_value = (*p_y_value & ~0xFFFFu) | 0x600u;
	}
	OBJECT(object)->y_speed = y_speed;
	OBJECT(object)->y_acceleration = -0x40;
	ground_distance_0_7 = *p_x_value;
}

/* Draws a random number and uses it to set y_speed to a multiple of 128 between 128 and 1024 and
   y_acceleration to gravity, and returns a horizontal speed word of 256 plus a random multiple of 64 up
   to 448. */
uint32_t set_random_launch_speeds(uint32_t seed, uint32_t random_seed, uint32_t object)
{
	random_seed = generate_random_seed(random_seed);
	seed = (seed & ~0xFFFFu) | (uint16_t)random_seed;
	OBJECT(object)->y_speed = ((random_seed & 7u) + 1u) << 7;
	OBJECT(object)->y_acceleration = -0x40;
	seed = (seed & ~0xFFFFu) | ((uint16_t)seed >> 8);
	seed = seed & ~0xFFF8u;
	seed = (seed & ~0xFFFFu) | (uint16_t)(seed << 6);
	seed = (seed & ~0xFFFFu) | (uint16_t)(seed + 0x100u);
	return seed;
}

/* Checks the four players' objects in order and returns in sprite_pointer the first one
   check_object_hit_condition accepts, with carry 1; carry is 0 when none of them is a live target. */
void find_live_player(uint32_t *p_sprite_pointer, uint32_t *p_live_player_found)
{
	*p_sprite_pointer = SPRITE_RAM + 0x1C80u;
	*p_live_player_found = check_object_hit_condition(*p_sprite_pointer);
	if (*p_live_player_found == 0u)
	{
		*p_sprite_pointer = SPRITE_RAM + 0x1F80u;
		*p_live_player_found = check_object_hit_condition(*p_sprite_pointer);
		if (*p_live_player_found == 0u)
		{
			*p_sprite_pointer = SPRITE_RAM + 0x2280u;
			*p_live_player_found = check_object_hit_condition(*p_sprite_pointer);
			if (*p_live_player_found == 0u)
			{
				*p_sprite_pointer = SPRITE_RAM + 0x2580u;
				*p_live_player_found = check_object_hit_condition(*p_sprite_pointer);
			}
		}
	}
}

/* Returns 1 when the object is in use, can be hit (combat bit 7) and has contact_mask bit 5 set, which
   marks a player target; 0 otherwise. */
uint32_t check_object_hit_condition(uint32_t object)
{
	uint32_t player_target = 0;

	player_target = 0u;
	if (OBJECT(object)->flags != 0u && (OBJECT(object)->combat & 0x80u) != 0u && (OBJECT(object)->contact_mask & 0x20u) != 0u)
		player_target = 1u;
	return player_target;
}

/* Looks through the 32 object blocks after the players for an active object within about 56 pixels of
   this one on both axes; the first it finds goes to nearby_player, the object's mirrored flag is set
   through set_facing_and_shift_x (1 only when the object is high on the screen and the other is to its
   left), and the found flag is returned. */
void find_nearby_object_and_set_facing(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_slot_found)
{
	uint32_t object_2 = 0;

	object_2 = SPRITE_RAM + 0x2880u;
	do
	{
		if (OBJECT(object_2)->flags != 0u)
		{
			*p_x_position = (*p_x_position & ~0xFFFFu) | OBJECT(object_2)->x;
			*p_x_position = (*p_x_position & ~0xFFFFu) | (uint16_t)(*p_x_position - OBJECT(object)->box_x);
			*p_x_position = (*p_x_position & ~0xFFFFu) | (uint16_t)(*p_x_position + 0x38u);
			probe_x_8_15 = *p_x_position;
			if ((uint16_t)*p_x_position < 0x70u)
			{
				*p_y_position = (*p_y_position & ~0xFFFFu) | OBJECT(object_2)->y;
				*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)(*p_y_position - OBJECT(object)->box_y);
				*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)(*p_y_position + 0x38u);
				probe_y_0_15 = *p_y_position;
				if ((uint16_t)*p_y_position < 0x70u)
				{
					*p_y_position = 0u;
					if (OBJECT(object)->y < 0x58u && (uint16_t)*p_x_position < 0x38u)
						*p_y_position = (uint8_t)(*p_y_position + 1u);
					*p_x_position = set_facing_and_shift_x(*p_x_position, *p_y_position, object);
					*p_slot_found = 1u;
					nearby_player = object_2;
					probe_y_0_15 = *p_y_position;
					return;
				}
			}
		}
		object_2 += 0x80u;
		*p_slot_found = object_2 < SPRITE_RAM + 0x3880u;
	} while (object_2 < SPRITE_RAM + 0x3880u);
	nearby_player = object_2;
}

/* When the given value differs from the object's mirrored flag it stores it and, if the object is low on
   the screen (y at least 88), also shifts the object's x by 16 pixels, to the left when the value is
   nonzero. */
uint32_t set_facing_and_shift_x(uint32_t speed_delta, uint8_t frame_offset, uint32_t object)
{
	if (frame_offset != OBJECT(object)->mirrored)
	{
		OBJECT(object)->mirrored = frame_offset;
		if (OBJECT(object)->y >= 0x58u)
		{
			speed_delta = 0x10u;
			probe_x_8_15 = 0x10u;
			if (frame_offset != 0u)
			{
				speed_delta = (uint16_t)(0u - speed_delta);
				probe_x_8_15 = speed_delta;
			}
			OBJECT(object)->x += speed_delta;
		}
	}
	return speed_delta;
}

/* When the object is high on the screen (y under 88), finds the first active player within about 48
   pixels of it on both axes and sets the object's mirrored flag to 1 when that player is to its left;
   carry says whether one was found. */
void face_nearby_player(uint32_t object, uint32_t *p_result, uint32_t *p_carry)
{
	uint16_t horizontal_distance = 0;
	uint32_t object_2 = 0;
	uint16_t y = 0;

	y = OBJECT(object)->y;
	*p_carry = y < 0x58u;
	if (y < 0x58u)
	{
		object_2 = SPRITE_RAM + 0x1C80u;
		nearby_player = SPRITE_RAM + 0x1C80u;
		do
		{
			if (OBJECT(object_2)->flags != 0u)
			{
				horizontal_distance = (uint16_t)(OBJECT(object_2)->x - OBJECT(object)->box_x + 0x30u);
				probe_x_8_15 = horizontal_distance;
				if (horizontal_distance < 0x60u)
				{
					*p_result = (*p_result & ~0xFFFFu) | OBJECT(object_2)->y;
					*p_result = (*p_result & ~0xFFFFu) | (uint16_t)(*p_result - OBJECT(object)->box_y);
					*p_result = (*p_result & ~0xFFFFu) | (uint16_t)(*p_result + 0x30u);
					probe_y_0_15 = *p_result;
					if ((uint16_t)*p_result < 0x60u)
					{
						*p_result = 0u;
						if (horizontal_distance < 0x30u)
							*p_result = (uint8_t)(*p_result + 1u);
						OBJECT(object)->mirrored = *p_result;
						*p_carry = 1u;
						probe_y_0_15 = *p_result;
						break;
					}
				}
			}
			object_2 += 0x300u;
			nearby_player = object_2;
			*p_carry = object_2 < SPRITE_RAM + 0x2880u;
		} while (object_2 < SPRITE_RAM + 0x2880u);
	}
}

/* Dispatches the object's state handler by looking up the state index in a table of handler addresses. */
void dispatch_object_state(uint16_t state_index, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(last_blocks_kind_minus_1_states, 0x8u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_object_ADDRESS:
		spawn_object(object);
		return;
	case stop_object_at_top_ADDRESS:
		stop_object_at_top(object);
		return;
	case set_object_idle_state_ADDRESS:
		set_object_idle_state(object);
		return;
	case skip_idle_object_state_ADDRESS:
		skip_idle_object_state();
		return;
	}
}

/* Sets the object's animations pointer, draw order and first animation, steps its state and loads its
   flags, contact mask and rest position from the initial data. */
void spawn_object(uint32_t object)
{
	OBJECT(object)->animations = chief_scalpem_first_animation_ADDRESS;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->animation = 1u;
	OBJECT(object)->state++;
	OBJECT(object)->flags = (uint8_t)(spawned_object_default_flags >> 8u);
	OBJECT(object)->contact_mask = (uint8_t)spawned_object_default_flags;
	OBJECT(object)->rest_y = spawned_object_rest_y[0];
}

/* Once the object's y is under 25 it pins y at 24, starts animation 16, clears the animation flags and
   steps its state. */
void stop_object_at_top(uint32_t object)
{
	if (OBJECT(object)->y < 0x19u)
	{
		OBJECT(object)->y = 0x18u;
		OBJECT(object)->animation = 0x10u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->state++;
	}
}

/* Starts animation 17, clears the animation flags and steps the object's state back by one, then runs
   the empty handler. */
void set_object_idle_state(uint32_t object)
{
	OBJECT(object)->animation = 0x11u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->state--;
	skip_idle_object_state();
}

/* An empty handler that leaves the object untouched. */
void skip_idle_object_state(void)
{
}

/* Looks for an unused block (flags zero) in the run of eight blocks that starts at the address kept in
   the object's frame field, searching from the last block backwards; returns it with carry 0, or carry 1
   when all eight are in use. */
void find_free_block_in_run(uint32_t object, uint32_t *p_count, uint32_t *p_found_slot, uint32_t *p_carry)
{
	uint16_t remaining_slots = 0;

	*p_found_slot = OBJECT(object)->frame + 0x380u;
	*p_count = 7u;
	for (;;)
	{
		if (mem_read8(*p_found_slot + 2u) == 0u)
		{
			*p_carry = 0u;
			break;
		}
		*p_found_slot -= 0x80u;
		remaining_slots = *p_count - 1u;
		*p_count = remaining_slots;
		if (remaining_slots == 0xFFFFu)
		{
			*p_carry = 1u;
			break;
		}
	}
}

/* Places the destination object at the source object's position plus an offset from a table of x and y
   pairs, indexed by a byte kept in the source's next block and read from a second table when the
   source's move_flags bit 3 is set. */
uint32_t compute_sprite_position(uint32_t source, uint32_t dest)
{
	uint16_t pair_byte_offset = 0, x = 0, y = 0;
	uint32_t offset_table_base = 0;

	x = OBJECT(source)->x;
	y = OBJECT(source)->y;
	pair_byte_offset = (uint8_t)OBJECT(source + 0x80u)->y_acceleration << 2;
	offset_table_base = player_projectile_offset_pairs_ADDRESS;
	if ((OBJECT(source)->move_flags & 8u) != 0u)
		offset_table_base = player_projectile_alternate_offset_pairs_ADDRESS;
	y += DATA16(offset_table_base + 2u + pair_byte_offset);
	OBJECT(dest)->x = x + DATA16(offset_table_base + pair_byte_offset);
	OBJECT(dest)->y = y;
	probe_y_0_15 = y & 0xFFu;
	second_probe_x_0_15 = pair_byte_offset & 0xFFu;
	return offset_table_base;
}

/* Clears an object's whole 128-byte block to zero, every field in turn, so the slot is blank before a
   player spawn routine fills it in. */
void clear_object_block(uint32_t array)
{
	OBJECT(array)->flags = 0u;
	OBJECT(array)->contact_mask = 0u;
	OBJECT(array)->sprite_control = 0u;
	array += 4u;
	OBJECT(array - 0x4u)->draw_order = 0u;
	OBJECT(array - 0x4u)->frame_extra = 0u;
	OBJECT(array - 0x4u)->sprite_code = 0u;
	array += 4u;
	OBJECT(array - 0x8u)->health = 0u;
	OBJECT(array - 0x8u)->sprite_y = 0u;
	array += 4u;
	OBJECT(array - 0xCu)->saved_colour = 0u;
	OBJECT(array - 0xCu)->scale = 0u;
	OBJECT(array - 0xCu)->sprite_x = 0u;
	array += 4u;
	OBJECT(array - 0x10u)->mode = 0u;
	OBJECT(array - 0x10u)->animation = 0u;
	OBJECT(array - 0x10u)->sprite_zoom_y = 0u;
	array += 4u;
	OBJECT(array - 0x14u)->animation_flags = 0u;
	OBJECT(array - 0x14u)->frame_time = 0u;
	OBJECT(array - 0x14u)->sprite_zoom_x = 0u;
	array += 4u;
	OBJECT(array - 0x18u)->part_animation = 0u;
	OBJECT(array - 0x18u)->script_end = 0u;
	OBJECT(array - 0x18u)->sprite_attributes = 0u;
	array += 4u;
	OBJECT(array - 0x1Cu)->frame &= 0xFFFF0000u;
	OBJECT(array - 0x1Cu)->frame &= 0xFFFFu;
	array += 4u;
	OBJECT(array - 0x20u)->status = 0u;
	OBJECT(array - 0x20u)->input_pointer &= 0xFFFFu;
	array += 4u;
	OBJECT(array - 0x24u)->angle = 0u;
	OBJECT(array - 0x24u)->target_angle = 0u;
	OBJECT(array - 0x24u)->group_table &= 0xFFFFu;
	array += 4u;
	OBJECT(array - 0x28u)->action = 0u;
	OBJECT(array - 0x28u)->mirrored = 0u;
	OBJECT(array - 0x28u)->data_cursor &= 0xFFFFu;
	array += 4u;
	OBJECT(array - 0x2Cu)->tile_position = 0u;
	OBJECT(array - 0x2Cu)->goal_position = 0u;
	array += 4u;
	OBJECT(array - 0x30u)->countdown = 0u;
	OBJECT(array - 0x30u)->scroll_offset = 0u;
	array += 4u;
	OBJECT(array - 0x34u)->terrain_flags = 0u;
	OBJECT(array - 0x34u)->delay = 0u;
	array += 4u;
	OBJECT(array - 0x38u)->wave_delay = 0u;
	OBJECT(array - 0x38u)->extra_blocks = 0u;
	OBJECT(array - 0x38u)->saved_x_fixed &= 0xFFFFu;
	array += 4u;
	OBJECT(array - 0x3Cu)->box_y = 0u;
	OBJECT(array - 0x3Cu)->box_x = 0u;
	array += 4u;
	OBJECT(array - 0x40u)->link &= 0xFFFF0000u;
	OBJECT(array - 0x40u)->link &= 0xFFFFu;
	array += 4u;
	OBJECT(array - 0x44u)->source &= 0xFFFF0000u;
	OBJECT(array - 0x44u)->source &= 0xFFFFu;
	array += 4u;
	OBJECT(array - 0x48u)->table &= 0xFFFF0000u;
	OBJECT(array - 0x48u)->table &= 0xFFFFu;
	array += 4u;
	OBJECT(array - 0x4Cu)->animations &= 0xFFFF0000u;
	OBJECT(array - 0x4Cu)->animations &= 0xFFFFu;
	array += 4u;
	OBJECT(array - 0x50u)->x_fraction = 0u;
	OBJECT(array - 0x50u)->x = 0u;
	array += 4u;
	OBJECT(array - 0x54u)->y_fraction = 0u;
	OBJECT(array - 0x54u)->y = 0u;
	array += 4u;
	OBJECT(array - 0x58u)->sprite_offset_y = 0;
	OBJECT(array - 0x58u)->sprite_offset_x = 0;
	array += 4u;
	OBJECT(array - 0x5Cu)->base_offset_y = 0;
	OBJECT(array - 0x5Cu)->base_offset_x = 0;
	array += 4u;
	OBJECT(array - 0x60u)->start_health = 0u;
	OBJECT(array - 0x60u)->rest_y = 0u;
	array += 4u;
	OBJECT(array - 0x64u)->box_height = 0u;
	OBJECT(array - 0x64u)->box_width = 0u;
	array += 4u;
	OBJECT(array - 0x68u)->box_offset_y = 0;
	OBJECT(array - 0x68u)->box_offset_x = 0;
	array += 4u;
	OBJECT(array - 0x6Cu)->attack = 0u;
	OBJECT(array - 0x6Cu)->hit = 0u;
	OBJECT(array - 0x6Cu)->frame_number = 0u;
	array += 4u;
	OBJECT(array - 0x70u)->wait = 0u;
	OBJECT(array - 0x70u)->step = 0u;
	OBJECT(array - 0x70u)->scroll_speed = 0;
	array += 4u;
	OBJECT(array - 0x74u)->speed = 0u;
	OBJECT(array - 0x74u)->action_time = 0u;
	array += 4u;
	OBJECT(array - 0x78u)->x_acceleration = 0;
	OBJECT(array - 0x78u)->x_speed = 0;
	array += 4u;
	OBJECT(array - 0x7Cu)->y_acceleration = 0;
	OBJECT(array - 0x7Cu)->y_speed = 0;
}
