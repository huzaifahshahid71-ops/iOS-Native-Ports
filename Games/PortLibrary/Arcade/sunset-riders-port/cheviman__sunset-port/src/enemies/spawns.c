/**
 *    Name:        enemies/spawns.c
 *    Description: where and when the outlaws come in
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Iterates the sub-objects of a wave spawner, dispatching each to update or run the spawner state
   depending on its type. */
void update_wave_spawner_objects(uint32_t object, uint32_t *p_count, uint32_t *p_frame_countdown, uint32_t *p_spawn_direction, uint32_t *p_spawn_speed_x, uint32_t *p_spawn_speed_y, uint32_t *p_frame_table)
{
	uint32_t object_2 = 0, sub_object_index = 0;
	uint16_t stack = 0;
	uint16_t next_sub_object_index = 0;
	uint32_t jump_target = 0;

	*p_count = OBJECT(object)->parts;
	*p_count = (uint16_t)(*p_count - 1u);
	object_2 = object;
	do
	{
		stack = *p_count;
		if (OBJECT(object_2)->table != 0u)
		{
			*p_frame_table = OBJECT(object_2)->table;
			jump_target = DATA32(*p_frame_table - 4u);
			switch (jump_target)
			{
			case update_wave_object_ADDRESS:
				update_wave_object(object, object_2, p_frame_countdown, p_spawn_direction, p_spawn_speed_x, p_spawn_speed_y, p_frame_table);
				break;
			case run_wave_spawner_state_ADDRESS:
				run_wave_spawner_state(object, object_2, p_frame_countdown, p_spawn_direction, p_spawn_speed_x, p_spawn_speed_y, p_frame_table);
				break;
			}
		}
		sub_object_index = stack;
		next_sub_object_index = sub_object_index - 1u;
		*p_count = next_sub_object_index;
		object_2 += 0x80u;
	} while (next_sub_object_index != 0xFFFFu);
	probe_x_8_15 = *p_count;
}

/* When the object's state is non-negative, dispatches the spawner on the high byte of its terrain_flags:
   0 loads its frame data, 1 runs update_wave_spawner. */
void update_wave_object(uint32_t player, uint32_t spawner, uint32_t *p_frame_countdown, uint32_t *p_spawn_direction, uint32_t *p_spawn_speed_x, uint32_t *p_spawn_speed_y, uint32_t *p_frame_table)
{
	if ((int8_t)OBJECT(player)->state < 0)
		return;
	switch ((uint8_t)(OBJECT(spawner)->terrain_flags >> 8u))
	{
	case 0:
		load_frame_data(spawner, *p_frame_table);
		return;
	case 1:
		update_wave_spawner(player, spawner, p_frame_countdown, p_spawn_direction, p_spawn_speed_x, p_spawn_speed_y, p_frame_table);
		return;
	}
}

/* Loads the spawner's per-difficulty values: the byte for difficulty_rank from the first table into the
   low byte of terrain_flags, the byte from the second table into colour_priority, and moves the high
   byte of terrain_flags up by one. */
void load_frame_data(uint32_t object, uint32_t frame_table)
{
	uint16_t difficulty_offset = 0;

	difficulty_offset = (uint16_t)((uint32_t)(int8_t)difficulty_rank << 1);
	OBJECT(object)->terrain_flags = (OBJECT(object)->terrain_flags & 0xFF00u) | (SPAWN_DELAY_PAIR(SPAWN_PART_RECORD(frame_table)->spawn_delays + (int16_t)difficulty_offset)->first_delay & 0xFFu);
	OBJECT(object)->colour_priority = SPAWN_COUNTS_BY_RANK(SPAWN_PART_RECORD(frame_table)->spawn_counts + ((int16_t)((int16_t)difficulty_offset >> 1)));
	OBJECT(object)->terrain_flags = (OBJECT(object)->terrain_flags & 0xFFu) | (((uint8_t)(OBJECT(object)->terrain_flags >> 8u) + 1u & 0xFFu) << 8u);
}

/* Decrements the wave spawner's frame countdown and, when it reaches one, reads the wave data to spawn
   or defer sprites and advances the frame data accordingly. */
void update_wave_spawner(uint32_t player, uint32_t spawner, uint32_t *p_frame_countdown, uint32_t *p_spawn_direction, uint32_t *p_spawn_speed_x, uint32_t *p_spawn_speed_y, uint32_t *p_spawn_data)
{
	uint16_t frame_countdown = (uint16_t)*p_frame_countdown;
	uint8_t aim_angle = 0;
	uint16_t difficulty_offset = 0, spawn_x_offset = 0;
	uint32_t spawn_result = 0, sprite_table = 0, wave_sprite_table = 0;
	uint8_t frame_counter = 0;

	if ((OBJECT(spawner)->script_flags & 0x10u) != 0u && (uint8_t)OBJECT(spawner)->terrain_flags != 0xFFu)
	{
		frame_counter = (uint8_t)OBJECT(spawner)->terrain_flags;
		OBJECT(spawner)->terrain_flags = (OBJECT(spawner)->terrain_flags & 0xFF00u) | (frame_counter - 1u & 0xFFu);
		if (frame_counter == 1u)
		{
			difficulty_offset = (uint16_t)((uint32_t)(int8_t)difficulty_rank << 1);
			probe_y_0_15 = WAVE_DIFFICULTY_WORDS(WAVE_SPRITE_SPAWNER(*p_spawn_data)->y_by_difficulty + (int16_t)difficulty_offset);
			*p_spawn_speed_y = LINKED(*p_spawn_speed_y, WAVE_DIFFICULTY_WORDS(WAVE_SPRITE_SPAWNER(*p_spawn_data)->speed_by_difficulty + (int16_t)difficulty_offset));
			fetch_x_offset_0_7 = *p_spawn_speed_y;
			if ((uint16_t)OBJECT(spawner)->base_offset_y < (uint16_t)*p_spawn_speed_y)
				decrement_sprite_timer(spawner);
			else
			{
				wave_sprite_table = WAVE_SPRITE_SPAWNER(*p_spawn_data)->offsets_by_direction;
				fetch_x_offset_16_31 = 0u;
				*p_spawn_speed_y = OBJECT(spawner)->aim_angle;
				if (OBJECT(player)->mirrored != 0u)
					*p_spawn_speed_y = (uint8_t)(0u - *p_spawn_speed_y);
				*p_spawn_speed_y = (uint8_t)(*p_spawn_speed_y + 8u);
				*p_spawn_speed_y = *p_spawn_speed_y >> 4;
				*p_spawn_speed_y = (uint16_t)(*p_spawn_speed_y << 1);
				fetch_x_offset_0_7 = *p_spawn_speed_y;
				spawn_x_offset = (uint16_t)WAVE_SPAWN_OFFSETS(wave_sprite_table + (int32_t)*p_spawn_speed_y);
				frame_countdown = (uint16_t)WAVE_SPAWN_OFFSETS(wave_sprite_table + ((int32_t)(*p_spawn_speed_y + 1u)));
				if (OBJECT(player)->mirrored != 0u)
					spawn_x_offset = (uint16_t)(0u - spawn_x_offset);
				second_probe_x_0_15 = (uint16_t)(spawn_x_offset + OBJECT(player)->x);
				frame_countdown += OBJECT(player)->y;
				probe_tile_number_8_15 = frame_countdown;
				aim_angle = OBJECT(spawner)->aim_angle;
				sprite_table = WAVE_SPRITE_SPAWNER(*p_spawn_data)->sprite_table;
				spawn_or_defer_wave(aim_angle, frame_countdown, spawner, sprite_table, p_spawn_direction, p_spawn_speed_x, p_spawn_speed_y, &spawn_result, p_spawn_data);
				switch ((uint16_t)(spawn_result << 2))
				{
				case 0:
					*p_spawn_data = advance_frame_data(spawner, *p_spawn_data);
					break;
				case 4:
					set_frame_byte(spawner);
					break;
				case 8:
					decrement_sprite_timer(spawner);
					break;
				case 12:
					reset_sprite_timer(spawner);
					break;
				}
			}
		}
	}
	*p_frame_countdown = (*p_frame_countdown & 0xFFFF0000u) | frame_countdown;
}

/* Decrements the object's frame countdown; while it is above one it sets a flag and loads the next frame
   byte from the current table, otherwise it resets the flag and decrements the frame counter. */
uint32_t advance_frame_data(uint32_t object, uint32_t fallback_table)
{
	uint32_t part_record_pointer = 0;
	uint8_t frame_counter = 0;

	frame_counter = OBJECT(object)->colour_priority;
	OBJECT(object)->colour_priority = frame_counter - 1u;
	if (frame_counter != 1u)
	{
		OBJECT(object)->script_flags |= 1u;
		part_record_pointer = OBJECT(object)->table;
		OBJECT(object)->terrain_flags = (OBJECT(object)->terrain_flags & 0xFF00u) | (SPAWN_DELAY_PAIR(SPAWN_PART_RECORD(part_record_pointer)->spawn_delays + (int16_t)((uint32_t)(int8_t)difficulty_rank << 1))->repeat_delay & 0xFFu);
		return part_record_pointer;
	}
	OBJECT(object)->script_flags = 1u;
	OBJECT(object)->terrain_flags = (OBJECT(object)->terrain_flags & 0xFFu) | (((uint8_t)(OBJECT(object)->terrain_flags >> 8u) - 1u & 0xFFu) << 8u);
	return fallback_table;
}

/* Sets the object's byte at offset 0x37 to one. */
void set_frame_byte(uint32_t object)
{
	OBJECT(object)->terrain_flags = (OBJECT(object)->terrain_flags & 0xFF00u) | 0x1u;
}

/* Sets the object's script_flags to 2 and decrements the high byte of its terrain_flags, sending the
   spawner back to its loading phase. */
void decrement_sprite_timer(uint32_t object)
{
	OBJECT(object)->script_flags = 2u;
	OBJECT(object)->terrain_flags = (OBJECT(object)->terrain_flags & 0xFFu) | (((uint8_t)(OBJECT(object)->terrain_flags >> 8u) - 1u & 0xFFu) << 8u);
}

/* Sets the object's script_flags to 2 and decrements the high byte of its terrain_flags, sending the
   spawner back to its loading phase. */
void reset_sprite_timer(uint32_t object)
{
	OBJECT(object)->script_flags = 2u;
	OBJECT(object)->terrain_flags = (OBJECT(object)->terrain_flags & 0xFFu) | (((uint8_t)(OBJECT(object)->terrain_flags >> 8u) - 1u & 0xFFu) << 8u);
}

/* Runs the wave spawner's current state: either loads the next frame data or processes the spawner to
   emit the next batch of wave sprites. */
void run_wave_spawner_state(uint32_t spawner_object, uint32_t wave_data, uint32_t *p_y_position, uint32_t *p_sprite_direction, uint32_t *p_speed_x, uint32_t *p_y_speed, uint32_t *p_frame_table)
{
	switch ((uint8_t)(OBJECT(wave_data)->terrain_flags >> 8u))
	{
	case 0:
		load_frame_data(wave_data, *p_frame_table);
		return;
	case 1:
		process_wave_spawner(spawner_object, wave_data, p_y_position, p_sprite_direction, p_speed_x, p_y_speed, p_frame_table);
		return;
	}
}

/* Decrements the wave data frame counter, and when it reaches one, loads the y speed from the data table
   and spawns the next batch of wave sprites with direction and speed data. */
void process_wave_spawner(uint32_t object, uint32_t wave_data, uint32_t *p_y_position, uint32_t *p_sprite_direction, uint32_t *p_speed_x, uint32_t *p_y_speed, uint32_t *p_data_pointer)
{
	uint16_t y_position = (uint16_t)*p_y_position;
	uint8_t aim_angle = 0;
	uint16_t difficulty_offset = 0, spawn_x_offset = 0;
	uint32_t sprite_full = 0, sprite_table = 0, wave_sprite_table = 0;
	uint8_t frame_counter = 0;

	if ((OBJECT(wave_data)->script_flags & 0x10u) != 0u && (uint8_t)OBJECT(wave_data)->terrain_flags != 0xFFu)
	{
		frame_counter = (uint8_t)OBJECT(wave_data)->terrain_flags;
		OBJECT(wave_data)->terrain_flags = (OBJECT(wave_data)->terrain_flags & 0xFF00u) | (frame_counter - 1u & 0xFFu);
		if (frame_counter == 1u)
		{
			difficulty_offset = (uint16_t)((uint32_t)(int8_t)difficulty_rank << 1);
			probe_y_0_15 = WAVE_DIFFICULTY_WORDS(WAVE_SPRITE_SPAWNER(*p_data_pointer)->y_by_difficulty + (int16_t)difficulty_offset);
			*p_y_speed = LINKED(*p_y_speed, WAVE_DIFFICULTY_WORDS(WAVE_SPRITE_SPAWNER(*p_data_pointer)->speed_by_difficulty + (int16_t)difficulty_offset));
			fetch_x_offset_0_7 = *p_y_speed;
			if ((uint16_t)OBJECT(wave_data)->base_offset_y < (uint16_t)*p_y_speed)
				decrement_sprite_timer(wave_data);
			else
			{
				wave_sprite_table = WAVE_SPRITE_SPAWNER(*p_data_pointer)->offsets_by_direction;
				fetch_x_offset_16_31 = 0u;
				*p_y_speed = OBJECT(wave_data)->aim_angle;
				if (OBJECT(object)->mirrored != 0u)
					*p_y_speed = (uint8_t)(0u - *p_y_speed);
				*p_y_speed = (uint8_t)(*p_y_speed + 8u);
				*p_y_speed = *p_y_speed >> 4;
				*p_y_speed = (uint16_t)(*p_y_speed << 1);
				spawn_x_offset = (uint16_t)WAVE_SPAWN_OFFSETS(wave_sprite_table + (int32_t)*p_y_speed);
				y_position = (uint16_t)WAVE_SPAWN_OFFSETS(wave_sprite_table + ((int32_t)(*p_y_speed + 1u)));
				if (OBJECT(object)->mirrored != 0u)
					spawn_x_offset = (uint16_t)(0u - spawn_x_offset);
				second_probe_x_0_15 = (uint16_t)(spawn_x_offset + OBJECT(object)->x);
				y_position += OBJECT(object)->y;
				probe_tile_number_8_15 = y_position;
				aim_angle = OBJECT(wave_data)->aim_angle;
				sprite_table = WAVE_SPRITE_SPAWNER(*p_data_pointer)->sprite_table;
				spawn_wave_sprites(aim_angle, y_position, wave_data, sprite_table, p_sprite_direction, p_speed_x, p_y_speed, &sprite_full, p_data_pointer);
				switch ((uint16_t)(sprite_full << 2))
				{
				case 0:
					*p_data_pointer = advance_frame_data(wave_data, *p_data_pointer);
					break;
				case 4:
					set_frame_byte(wave_data);
					break;
				case 8:
					decrement_sprite_timer(wave_data);
					break;
				case 12:
					reset_sprite_timer(wave_data);
					break;
				}
			}
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | y_position;
}

/* Spawns wave sprites immediately unless a global deferral flag or a pending-wave flag is set, in which
   case it records the deferral reason instead. */
void spawn_or_defer_wave(uint8_t direction, uint8_t y_position, uint32_t wave_data, uint32_t sprite_table, uint32_t *p_sprite_direction, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_spawn_result, uint32_t *p_data_pointer)
{
	if (sprite_table_loaded != 0u)
		*p_spawn_result = 1u;
	else if (boss_defeated != 0u || boss_active != 0u)
		*p_spawn_result = 2u;
	else
		spawn_wave_sprites(direction, y_position, wave_data, sprite_table, p_sprite_direction, p_speed_x, p_speed_y, p_spawn_result, p_data_pointer);
}

/* Loads the wave's sprite table and initialises each sprite record from it, stopping early when a sprite
   slot cannot be allocated. */
void spawn_wave_sprites(uint8_t direction, uint16_t y_position, uint32_t entity, uint32_t table_address, uint32_t *p_sprite_direction, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_sprite_full, uint32_t *p_data_pointer)
{
	uint32_t carry = 0;
	uint16_t count = 0, x_offset = 0, x_position = 0;
	uint32_t sprite_slot = 0;
	uint16_t sprites_remaining = 0;

	x_position = probe_y_0_15 & 0xFFFFu;
	x_offset = second_probe_x_0_15 & 0xFFFFu;
	y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	*p_sprite_direction = load_sprite_table(direction, x_position, x_offset, y_position, entity, table_address);
	sprite_slot = SPRITE_RAM + 0x3880u;
	*p_data_pointer = 0x105C20u;
	count = sprite_table_count;
	do
	{
		init_sprite_from_data(*p_data_pointer, p_sprite_direction, p_speed_x, p_speed_y, &sprite_slot, &carry);
		if (carry)
		{
			*p_sprite_full = 3u;
			probe_y_0_15 = count;
			return;
		}
		*p_data_pointer += 8u;
		sprites_remaining = count - 1u;
		count = sprites_remaining;
	} while (sprites_remaining != 0xFFFFu);
	*p_sprite_full = 0u;
	probe_y_0_15 = count;
}

/* Reads a sprite table from memory and writes 8-byte sprite records into a work buffer, applying
   position offsets and masking the direction. */
uint32_t load_sprite_table(uint8_t direction, uint16_t x_position, uint16_t x_offset, uint16_t y_offset, uint32_t object, uint32_t table)
{
	uint8_t direction_mask = 0, masked_direction = 0;
	uint32_t count = 0, work_buffer_pointer = 0;
	uint8_t angle_flag = 0;
	uint16_t remaining_entries = 0;

	sprite_table_loaded |= 1u;
	count = mem_read8(table);
	count = (uint16_t)(count - 1u);
	sprite_table_count = count;
	work_buffer_pointer = 0x105C20u;
	table++;
	do
	{
		mem_write8(work_buffer_pointer, mem_read8(table));
		mem_write16(work_buffer_pointer + 6u, x_position);
		table++;
		mem_write16(work_buffer_pointer + 2u, (int8_t)mem_read8(table) + x_offset);
		table++;
		mem_write16(work_buffer_pointer + 4u, (int8_t)mem_read8(table) + y_offset);
		direction_mask = direction;
		table++;
		angle_flag = mem_read8(table);
		table++;
		if (angle_flag != 0u)
			direction_mask = OBJECT(object)->angle;
		masked_direction = mem_read8(table) & direction_mask;
		table++;
		mem_write8(work_buffer_pointer + 1u, masked_direction + mem_read8(table));
		remaining_entries = count - 1u;
		count = remaining_entries;
		table++;
		work_buffer_pointer += 8u;
	} while (remaining_entries != 0xFFFFu);
	probe_tile_kind_0_15 = count;
	fetch_x_offset_0_7 = direction_mask;
	return count;
}

/* Finds a free object slot in the sprite RAM (setting carry when none is left), clears it, and fills in
   its kind, speed, angle, speed vector and position from the 8-byte data record. */
void init_sprite_from_data(uint32_t data, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_x_component, uint32_t *p_sprite_slot, uint32_t *p_carry)
{
	uint32_t ignored = 0, y_component = 0;
	uint32_t slot_clear_cursor = 0, slot_clear_cursor_2 = 0, slot_clear_cursor_3 = 0, slot_clear_cursor_4 = 0, slot_clear_cursor_5 = 0, slot_clear_cursor_6 = 0, slot_clear_cursor_7 = 0, slot_clear_cursor_8 = 0, slot_clear_cursor_9 = 0, slot_clear_cursor_10 = 0, slot_clear_cursor_11 = 0, slot_clear_cursor_12 = 0, slot_clear_cursor_13 = 0, slot_clear_cursor_14 = 0, slot_clear_cursor_15 = 0, slot_clear_cursor_16 = 0, slot_clear_cursor_17 = 0, slot_clear_cursor_18 = 0, slot_clear_cursor_19 = 0, slot_clear_cursor_20 = 0, slot_clear_cursor_21 = 0, slot_clear_cursor_22 = 0, slot_clear_cursor_23 = 0, slot_clear_cursor_24 = 0, slot_clear_cursor_25 = 0, slot_clear_cursor_26 = 0, slot_clear_cursor_27 = 0, slot_clear_cursor_28 = 0, slot_clear_cursor_29 = 0, slot_clear_cursor_30 = 0, slot_clear_cursor_31 = 0, slot_clear_cursor_32 = 0;

	for (;;)
	{
		if ((OBJECT(*p_sprite_slot)->flags & 1u) != 0u)
		{
			*p_sprite_slot += 0x80u;
			if (*p_sprite_slot < SPRITE_RAM + 0x3F80u)
				continue;
			*p_carry = 1u;
			break;
		}
		slot_clear_cursor = *p_sprite_slot + 0x80u - 4u;
		OBJECT(slot_clear_cursor - 0x7Cu)->y_acceleration = 0;
		OBJECT(slot_clear_cursor - 0x7Cu)->y_speed = 0;
		slot_clear_cursor_2 = slot_clear_cursor - 4u;
		OBJECT(slot_clear_cursor_2 - 0x78u)->x_acceleration = 0;
		OBJECT(slot_clear_cursor_2 - 0x78u)->x_speed = 0;
		slot_clear_cursor_3 = slot_clear_cursor_2 - 4u;
		OBJECT(slot_clear_cursor_3 - 0x74u)->speed = 0u;
		OBJECT(slot_clear_cursor_3 - 0x74u)->action_time = 0u;
		slot_clear_cursor_4 = slot_clear_cursor_3 - 4u;
		OBJECT(slot_clear_cursor_4 - 0x70u)->wait = 0u;
		OBJECT(slot_clear_cursor_4 - 0x70u)->step = 0u;
		OBJECT(slot_clear_cursor_4 - 0x70u)->scroll_speed = 0;
		slot_clear_cursor_5 = slot_clear_cursor_4 - 4u;
		OBJECT(slot_clear_cursor_5 - 0x6Cu)->attack = 0u;
		OBJECT(slot_clear_cursor_5 - 0x6Cu)->hit = 0u;
		OBJECT(slot_clear_cursor_5 - 0x6Cu)->frame_number = 0u;
		slot_clear_cursor_6 = slot_clear_cursor_5 - 4u;
		OBJECT(slot_clear_cursor_6 - 0x68u)->box_offset_y = 0;
		OBJECT(slot_clear_cursor_6 - 0x68u)->box_offset_x = 0;
		slot_clear_cursor_7 = slot_clear_cursor_6 - 4u;
		OBJECT(slot_clear_cursor_7 - 0x64u)->box_height = 0u;
		OBJECT(slot_clear_cursor_7 - 0x64u)->box_width = 0u;
		slot_clear_cursor_8 = slot_clear_cursor_7 - 4u;
		OBJECT(slot_clear_cursor_8 - 0x60u)->start_health = 0u;
		OBJECT(slot_clear_cursor_8 - 0x60u)->rest_y = 0u;
		slot_clear_cursor_9 = slot_clear_cursor_8 - 4u;
		OBJECT(slot_clear_cursor_9 - 0x5Cu)->base_offset_y = 0;
		OBJECT(slot_clear_cursor_9 - 0x5Cu)->base_offset_x = 0;
		slot_clear_cursor_10 = slot_clear_cursor_9 - 4u;
		OBJECT(slot_clear_cursor_10 - 0x58u)->sprite_offset_y = 0;
		OBJECT(slot_clear_cursor_10 - 0x58u)->sprite_offset_x = 0;
		slot_clear_cursor_11 = slot_clear_cursor_10 - 4u;
		OBJECT(slot_clear_cursor_11 - 0x54u)->y_fraction = 0u;
		OBJECT(slot_clear_cursor_11 - 0x54u)->y = 0u;
		slot_clear_cursor_12 = slot_clear_cursor_11 - 4u;
		OBJECT(slot_clear_cursor_12 - 0x50u)->x_fraction = 0u;
		OBJECT(slot_clear_cursor_12 - 0x50u)->x = 0u;
		slot_clear_cursor_13 = slot_clear_cursor_12 - 4u;
		OBJECT(slot_clear_cursor_13 - 0x4Cu)->animations &= 0xFFFF0000u;
		OBJECT(slot_clear_cursor_13 - 0x4Cu)->animations &= 0xFFFFu;
		slot_clear_cursor_14 = slot_clear_cursor_13 - 4u;
		OBJECT(slot_clear_cursor_14 - 0x48u)->table &= 0xFFFF0000u;
		OBJECT(slot_clear_cursor_14 - 0x48u)->table &= 0xFFFFu;
		slot_clear_cursor_15 = slot_clear_cursor_14 - 4u;
		OBJECT(slot_clear_cursor_15 - 0x44u)->source &= 0xFFFF0000u;
		OBJECT(slot_clear_cursor_15 - 0x44u)->source &= 0xFFFFu;
		slot_clear_cursor_16 = slot_clear_cursor_15 - 4u;
		OBJECT(slot_clear_cursor_16 - 0x40u)->link &= 0xFFFF0000u;
		OBJECT(slot_clear_cursor_16 - 0x40u)->link &= 0xFFFFu;
		slot_clear_cursor_17 = slot_clear_cursor_16 - 4u;
		OBJECT(slot_clear_cursor_17 - 0x3Cu)->box_y = 0u;
		OBJECT(slot_clear_cursor_17 - 0x3Cu)->box_x = 0u;
		slot_clear_cursor_18 = slot_clear_cursor_17 - 4u;
		OBJECT(slot_clear_cursor_18 - 0x38u)->wave_delay = 0u;
		OBJECT(slot_clear_cursor_18 - 0x38u)->extra_blocks = 0u;
		OBJECT(slot_clear_cursor_18 - 0x38u)->saved_x_fixed &= 0xFFFFu;
		slot_clear_cursor_19 = slot_clear_cursor_18 - 4u;
		OBJECT(slot_clear_cursor_19 - 0x34u)->terrain_flags = 0u;
		OBJECT(slot_clear_cursor_19 - 0x34u)->delay = 0u;
		slot_clear_cursor_20 = slot_clear_cursor_19 - 4u;
		OBJECT(slot_clear_cursor_20 - 0x30u)->countdown = 0u;
		OBJECT(slot_clear_cursor_20 - 0x30u)->scroll_offset = 0u;
		slot_clear_cursor_21 = slot_clear_cursor_20 - 4u;
		OBJECT(slot_clear_cursor_21 - 0x2Cu)->tile_position = 0u;
		OBJECT(slot_clear_cursor_21 - 0x2Cu)->goal_position = 0u;
		slot_clear_cursor_22 = slot_clear_cursor_21 - 4u;
		OBJECT(slot_clear_cursor_22 - 0x28u)->action = 0u;
		OBJECT(slot_clear_cursor_22 - 0x28u)->mirrored = 0u;
		OBJECT(slot_clear_cursor_22 - 0x28u)->data_cursor &= 0xFFFFu;
		slot_clear_cursor_23 = slot_clear_cursor_22 - 4u;
		OBJECT(slot_clear_cursor_23 - 0x24u)->angle = 0u;
		OBJECT(slot_clear_cursor_23 - 0x24u)->target_angle = 0u;
		OBJECT(slot_clear_cursor_23 - 0x24u)->group_table &= 0xFFFFu;
		slot_clear_cursor_24 = slot_clear_cursor_23 - 4u;
		OBJECT(slot_clear_cursor_24 - 0x20u)->status = 0u;
		OBJECT(slot_clear_cursor_24 - 0x20u)->input_pointer &= 0xFFFFu;
		slot_clear_cursor_25 = slot_clear_cursor_24 - 4u;
		OBJECT(slot_clear_cursor_25 - 0x1Cu)->frame &= 0xFFFF0000u;
		OBJECT(slot_clear_cursor_25 - 0x1Cu)->frame &= 0xFFFFu;
		slot_clear_cursor_26 = slot_clear_cursor_25 - 4u;
		OBJECT(slot_clear_cursor_26 - 0x18u)->part_animation = 0u;
		OBJECT(slot_clear_cursor_26 - 0x18u)->script_end = 0u;
		OBJECT(slot_clear_cursor_26 - 0x18u)->sprite_attributes = 0u;
		slot_clear_cursor_27 = slot_clear_cursor_26 - 4u;
		OBJECT(slot_clear_cursor_27 - 0x14u)->animation_flags = 0u;
		OBJECT(slot_clear_cursor_27 - 0x14u)->frame_time = 0u;
		OBJECT(slot_clear_cursor_27 - 0x14u)->sprite_zoom_x = 0u;
		slot_clear_cursor_28 = slot_clear_cursor_27 - 4u;
		OBJECT(slot_clear_cursor_28 - 0x10u)->mode = 0u;
		OBJECT(slot_clear_cursor_28 - 0x10u)->animation = 0u;
		OBJECT(slot_clear_cursor_28 - 0x10u)->sprite_zoom_y = 0u;
		slot_clear_cursor_29 = slot_clear_cursor_28 - 4u;
		OBJECT(slot_clear_cursor_29 - 0xCu)->saved_colour = 0u;
		OBJECT(slot_clear_cursor_29 - 0xCu)->scale = 0u;
		OBJECT(slot_clear_cursor_29 - 0xCu)->sprite_x = 0u;
		slot_clear_cursor_30 = slot_clear_cursor_29 - 4u;
		OBJECT(slot_clear_cursor_30 - 0x8u)->health = 0u;
		OBJECT(slot_clear_cursor_30 - 0x8u)->sprite_y = 0u;
		slot_clear_cursor_31 = slot_clear_cursor_30 - 4u;
		OBJECT(slot_clear_cursor_31 - 0x4u)->draw_order = 0u;
		OBJECT(slot_clear_cursor_31 - 0x4u)->frame_extra = 0u;
		OBJECT(slot_clear_cursor_31 - 0x4u)->sprite_code = 0u;
		slot_clear_cursor_32 = slot_clear_cursor_31 - 4u;
		OBJECT(slot_clear_cursor_32)->flags = 0u;
		OBJECT(slot_clear_cursor_32)->contact_mask = 0u;
		OBJECT(slot_clear_cursor_32)->sprite_control = 0u;
		OBJECT(*p_sprite_slot)->flags = 1u;
		OBJECT(*p_sprite_slot)->kind = mem_read8(data);
		OBJECT(*p_sprite_slot)->parts = 1u;
		*p_speed = mem_read16(data + 6u);
		OBJECT(*p_sprite_slot)->speed = *p_speed;
		*p_direction = mem_read8(data + 1u);
		OBJECT(*p_sprite_slot)->angle = *p_direction;
		compute_direction_vector(*p_direction, *p_speed, p_x_component, &y_component, &ignored);
		fetch_x_offset_0_7 = *p_x_component;
		fetch_x_offset_16_31 = *p_x_component;
		*p_x_component = (*p_x_component & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
		OBJECT(*p_sprite_slot)->x_speed = *p_x_component;
		OBJECT(*p_sprite_slot)->y_speed = y_component;
		OBJECT(*p_sprite_slot)->x = mem_read16(data + 2u);
		OBJECT(*p_sprite_slot)->y = mem_read16(data + 4u);
		*p_carry = 0u;
		ground_distance_0_7 = *p_speed;
		break;
	}
}

/* Frees the sprite RAM object slots from 81 up (clear_sprite_ram_block does the top ones) by zeroing
   their flags, contact mask, sprite control and draw order. */
void clear_extra_sprite_slots(void)
{
	uint32_t object = 0;

	clear_sprite_ram_block();
	object = SPRITE_RAM + 0x2880u;
	do
	{
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
		OBJECT(object)->sprite_control = 0u;
		OBJECT(object)->draw_order = 0u;
		OBJECT(object)->frame_extra = 0u;
		object += 0x80u;
	} while (object < SPRITE_RAM + 0x3880u);
}

/* Frees the sprite RAM object slots 113 to 126 by zeroing their flags, contact mask, rest_y, sprite
   control, draw order and frame extra. */
void clear_sprite_ram_block(void)
{
	uint32_t object = 0;

	object = SPRITE_RAM + 0x3880u;
	do
	{
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
		OBJECT(object)->sprite_control = 0u;
		OBJECT(object)->draw_order = 0u;
		OBJECT(object)->frame_extra = 0u;
		object += 0x80u;
	} while (object < SPRITE_RAM + 0x3F80u);
}

/* When the entity's combat_detail bit 7 is set and its low nibble is non-zero, adds the given damage to
   the boss damage total of the player that nibble selects. */
void add_boss_damage_to_player(uint16_t velocity, uint32_t entity)
{
	uint16_t damage_index = 0;
	uint16_t damage_source = 0;
	uint32_t damage_address = 0;

	if ((OBJECT(entity)->combat_detail & 0x80u) != 0u)
	{
		damage_source = OBJECT(entity)->combat_detail & 0xFu;
		damage_index = damage_source;
		if (damage_source != 0u)
		{
			damage_address = PLAYER_DAMAGE_ADDRESS(0) + (uint16_t)(damage_player_by_hit_mask[damage_index] << 1);
			PLAYER_DAMAGE(damage_address)->damage += velocity;
		}
	}
}

/* For each part of the group that is not excluded (combat_detail bit 4, contact_mask bit 7), saves its
   colour unless a colour_hold is running and switches its colour index to 0x1D. */
uint32_t set_group_hit_flash_colour(uint32_t entity_group)
{
	uint8_t colour = 0;
	uint32_t count = 0, object = 0;
	uint16_t count_before_decrement = 0;

	object = entity_group;
	count = OBJECT(entity_group)->parts;
	count = (uint16_t)(count - 1u);
	do
	{
		if ((OBJECT(object)->combat_detail & 0x10u) == 0u && (OBJECT(object)->contact_mask & 0x80u) == 0u)
		{
			colour = OBJECT(object)->colour;
			if (OBJECT(entity_group)->colour_hold == 0u)
				OBJECT(object)->saved_colour = colour;
			OBJECT(object)->colour = (colour & 0xE0u) | 0x1Du;
		}
		count_before_decrement = count - 1u;
		count = count_before_decrement;
		object += 0x80u;
	} while (count_before_decrement != 0xFFFFu);
	probe_x_8_15 = count;
	return count;
}

/* When the group's colour_hold runs out, decides by check_group_hit_flash_phase whether the group blinks
   this frame, restores each eligible part's saved colour and gives it colour index 0x1E when it should
   blink. */
void tick_group_hit_flash_timer(uint32_t entity, uint32_t *p_count, uint32_t *p_spawn_ready, uint32_t *p_spawn_index, uint32_t *p_spawn_flags)
{
	uint32_t object = 0;
	uint8_t colour_hold = 0;
	uint16_t part_count = 0;

	if (OBJECT(entity)->colour_hold == 0u)
		return;
	colour_hold = OBJECT(entity)->colour_hold;
	OBJECT(entity)->colour_hold = colour_hold - 1u;
	if (colour_hold != 1u)
		return;
	object = entity;
	*p_count = OBJECT(entity)->parts;
	*p_count = (uint16_t)(*p_count - 1u);
	*p_spawn_flags = (*p_spawn_flags & 0xFFFFu) | (fetch_x_offset_16_31 & ~0xFFFFu);
	check_group_hit_flash_phase(entity, p_spawn_ready, p_spawn_index, p_spawn_flags);
	do
	{
		if ((OBJECT(object)->combat_detail & 0x10u) == 0u && (OBJECT(object)->contact_mask & 0x80u) == 0u)
		{
			OBJECT(object)->colour = OBJECT(object)->saved_colour;
			*p_spawn_ready = probe_y_0_15 & 0xFFu;
			set_entity_second_flash_colour(*p_spawn_ready, object);
		}
		part_count = *p_count - 1u;
		*p_count = part_count;
		probe_x_8_15 = *p_count;
		object += 0x80u;
	} while (part_count != 0xFFFFu);
}

/* For an entity with start_health and a non-negative state, sets its colour_hold to 1 and tests a blink
   pattern, picked by its remaining health in eighths, against the frame count; sets the ready flag when
   the pattern's bit is on. */
void check_group_hit_flash_phase(uint32_t entity, uint32_t *p_spawn_ready, uint32_t *p_spawn_index, uint32_t *p_spawn_flags)
{
	uint32_t spawn_flags = *p_spawn_flags;
	uint32_t health_ratio = 0;
	uint16_t start_health = 0;

	*p_spawn_ready = 0u;
	probe_y_0_15 = 0u;
	if (OBJECT(entity)->start_health != 0u && (int8_t)OBJECT(entity)->state >= 0)
	{
		*p_spawn_index = 0u;
		second_probe_x_0_15 = 0u;
		health_ratio = OBJECT(entity)->health << 3;
		start_health = OBJECT(entity)->start_health;
		health_ratio = start_health == 0u ? health_ratio : m68k_divu(health_ratio, start_health);
		if (start_health == 0u)
			halt_forever();
		OBJECT(entity)->colour_hold = 1u;
		spawn_flags = (spawn_flags & ~0xFFFFu) | TABLE16(health_blink_frame_masks, (uint32_t)(int16_t)(health_ratio << 1));
		fetch_x_offset_0_7 = spawn_flags;
		if ((spawn_flags & shl32(1u, (int)((uint8_t)vblank_count & 0xFu))) != 0u)
		{
			*p_spawn_ready = 1u;
			probe_y_0_15 = 1u;
		}
	}
	*p_spawn_flags = (*p_spawn_flags & 0xFFFF0000u) | (spawn_flags & 0xFFFFu);
}

/* When enabled is non-zero, sets the entity's colour index to 0x1E, keeping its palette bits. */
void set_entity_second_flash_colour(uint8_t enabled, uint32_t entity)
{
	if (enabled != 0u)
		OBJECT(entity)->colour = (OBJECT(entity)->colour & 0xE0u) | 0x1Eu;
}

/* Processes a hit on an entity: clears it at once when the boss has died, ignores it when nothing hit
   it, plays only a sound when its health is 65,535 (cannot be hurt), otherwise takes 2 off its health,
   retiring it when the health runs out or else playing the hit sound and flashing it. */
void CONSOLE_ORIGINAL(process_entity_hit)(uint32_t entity)
{
	uint8_t sound_byte = 0;
	uint16_t health = 0;

	OBJECT(entity)->combat &= ~2u;
	if (boss_death_cleanup != 0u && (OBJECT(entity)->combat_detail & 0x20u) == 0u && OBJECT(entity)->health != 0xFFFFu && (OBJECT(entity)->combat & 0x40u) != 0u)
	{
		OBJECT(entity)->combat &= 0x3Eu;
		OBJECT(entity)->state = 0xFFu;
		tick_entity_hit_flash_timer(entity);
		return;
	}
	if ((OBJECT(entity)->combat & 1u) == 0u)
	{
		tick_entity_hit_flash_timer(entity);
		return;
	}
	if (OBJECT(entity)->health == 0xFFFFu)
	{
		OBJECT(entity)->combat &= ~1u;
		OBJECT(entity)->combat_detail &= ~0xFu;
		if ((OBJECT(entity)->combat & 0x40u) == 0u)
			return;
		sound_byte = 0x4Fu;
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	OBJECT(entity)->combat &= ~1u;
	health = OBJECT(entity)->health;
	OBJECT(entity)->health = health - 2u;
	if (health <= 2u)
	{
		reset_entity_and_enqueue(entity);
		return;
	}
	OBJECT(entity)->combat |= 2u;
	play_hit_sound_and_flash_entity(entity);
}

/* Unused: takes 3 off the entity's health and retires it when the health runs out, otherwise plays the
   hit sound and flashes it. */
void take_three_health_then_die_or_play_hurt_reaction(uint32_t entity)
{
	uint16_t timer_ticks = 0;

	timer_ticks = OBJECT(entity)->health;
	OBJECT(entity)->health = timer_ticks - 3u;
	if (timer_ticks <= 3u)
	{
		reset_entity_and_enqueue(entity);
		return;
	}
	play_hit_sound_and_flash_entity(entity);
}

/* Plays sound 0x52 when combat_detail bit 7 is set, sends the entity's sprite attribute byte, and unless
   combat_detail bit 4 is set switches it to its hit colour with a colour_hold of 2. */
void play_hit_sound_and_flash_entity(uint32_t entity)
{
	uint8_t sound_byte = 0;

	if ((OBJECT(entity)->combat_detail & 0x80u) != 0u)
	{
		sound_byte = 0x52u;
		queue_or_play_sound(sound_byte, 0u);
	}
	queue_fixed_score_for_hit(entity);
	if ((OBJECT(entity)->combat_detail & 0x10u) == 0u)
	{
		set_entity_hit_flash_colour(entity);
		OBJECT(entity)->colour_hold = 2u;
	}
}

/* Retires an entity whose health ran out: clears combat bits 6 and 7, sets flags bit 3, sets state 0xFF,
   ends its colour hold and pushes a wave command carrying its hit kind into the wave buffer. */
void reset_entity_and_enqueue(uint32_t entity)
{
	uint16_t value = 0, wave_command = 0;
	uint16_t stack = 0;

	OBJECT(entity)->combat &= 0x3Fu;
	OBJECT(entity)->flags |= 8u;
	OBJECT(entity)->state = 0xFFu;
	tick_entity_hit_flash_timer(entity);
	wave_command = 0x402u;
	stack = wave_command;
	value = ((OBJECT(entity)->combat_detail & 0xFu) << 4) | stack;
	enqueue_job_word(value);
}

/* Saves the entity's colour unless a colour_hold is running and switches its colour index to 0x1D,
   keeping its palette bits. */
void set_entity_hit_flash_colour(uint32_t entity)
{
	uint8_t colour = 0;

	colour = OBJECT(entity)->colour;
	if (OBJECT(entity)->colour_hold == 0u)
		OBJECT(entity)->saved_colour = colour;
	OBJECT(entity)->colour = (colour & 0xE0u) | 0x1Du;
}

/* Counts the entity's colour_hold down and, when it ends, puts its saved colour back. */
void tick_entity_hit_flash_timer(uint32_t entity)
{
	uint8_t colour_hold = 0;

	if (OBJECT(entity)->colour_hold != 0u)
	{
		colour_hold = OBJECT(entity)->colour_hold;
		OBJECT(entity)->colour_hold = colour_hold - 1u;
		if (colour_hold == 1u)
			OBJECT(entity)->colour = OBJECT(entity)->saved_colour;
	}
}

/* Moves the entity by its speed: adds each acceleration to its speed and each speed (8.8) to its
   fixed-point x and y position, updating x, y and their fractions. */
uint32_t update_entity_scroll_position(uint32_t entity)
{
	uint32_t y_step_fixed = 0;
	uint32_t new_x_fixed = 0, new_y_fixed = 0;

	OBJECT(entity)->x_speed += OBJECT(entity)->x_acceleration;
	new_x_fixed = OBJECT(entity)->x_fixed + ((uint32_t)OBJECT(entity)->x_speed << 8);
	OBJECT(entity)->x_fraction = new_x_fixed;
	OBJECT(entity)->x = new_x_fixed >> 16;
	OBJECT(entity)->y_speed += OBJECT(entity)->y_acceleration;
	y_step_fixed = (uint32_t)OBJECT(entity)->y_speed << 8;
	new_y_fixed = OBJECT(entity)->y_fixed + y_step_fixed;
	OBJECT(entity)->y_fraction = new_y_fixed;
	OBJECT(entity)->y = new_y_fixed >> 16;
	return y_step_fixed;
}

/* When flags bit 4 is set the object moves with the scroll: adds the scroll's vertical movement to its y
   and takes the horizontal movement off its x, using layer B's movement when flags bit 5 is set and
   layer A's otherwise. */
uint32_t apply_scroll_movement_to_object(uint32_t scroll_offset, uint32_t group)
{
	if ((OBJECT(group)->flags & 0x10u) == 0u)
		return scroll_offset;
	if ((OBJECT(group)->flags & 0x20u) != 0u)
	{
		scroll_offset = (scroll_offset & ~0xFFFFu) | layer_b_moved_y;
		OBJECT(group)->y += scroll_offset;
		scroll_offset = (scroll_offset & ~0xFFFFu) | layer_b_moved_x;
		scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(0u - scroll_offset);
		OBJECT(group)->x += scroll_offset;
		return scroll_offset;
	}
	scroll_offset = (scroll_offset & ~0xFFFFu) | layer_a_moved_y;
	OBJECT(group)->y += scroll_offset;
	scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)layer_a_moved_x;
	scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(0u - scroll_offset);
	OBJECT(group)->x += scroll_offset;
	return scroll_offset;
}

/* Steps through each member of the group, updating screen positions from the group offset, clearing
   members whose group is inactive, and returning the end pointer and remaining count. */
void update_group_members(uint32_t *p_count, uint32_t *p_sprite_y, uint32_t *p_group_position, uint32_t *p_group)
{
	uint16_t sprite_y = (uint16_t)*p_sprite_y;
	uint32_t group_counts_base = 0, object = 0;
	uint16_t next_count = 0, member_count = 0;

	object = *p_group;
	*p_count = OBJECT(*p_group)->parts;
	*p_count = (uint16_t)(*p_count - 1u);
	if (OBJECT(*p_group)->flags == 0u)
	{
		group_counts_base = enemy_group_counts_ADDRESS;
		*p_group_position = OBJECT(*p_group)->ride_state;
		if (*p_group_position <= 7u && enemy_group_counts(*p_group_position) != 0u)
			enemy_group_counts(*p_group_position)--;
		do
		{
			OBJECT(object)->flags = 0u;
			OBJECT(object)->contact_mask = 0u;
			OBJECT(object)->rest_y = 0u;
			OBJECT(object)->sprite_control = 0u;
			OBJECT(object)->frame_extra = 0u;
			OBJECT(object)->draw_order = 0u;
			next_count = *p_count - 1u;
			*p_count = next_count;
			object += 0x80u;
		} while (next_count != 0xFFFFu);
		*p_group = object;
		probe_x_8_15 = *p_count;
		return;
	}
	do
	{
		*p_group_position = (*p_group_position & ~0xFFFFu) | OBJECT(*p_group)->x;
		*p_group_position = (*p_group_position & ~0xFFFFu) | (uint16_t)(*p_group_position + OBJECT(object)->box_offset_x);
		OBJECT(object)->box_x = *p_group_position;
		*p_group_position = (*p_group_position & ~0xFFFFu) | OBJECT(*p_group)->y;
		*p_group_position = (*p_group_position & ~0xFFFFu) | (uint16_t)(*p_group_position + OBJECT(object)->box_offset_y);
		OBJECT(object)->box_y = *p_group_position;
		if ((OBJECT(object)->flags & 0x40u) != 0u)
		{
			*p_group_position = (*p_group_position & ~0xFFFFu) | OBJECT(*p_group)->x;
			*p_group_position = (*p_group_position & ~0xFFFFu) | (uint16_t)(*p_group_position + OBJECT(object)->sprite_offset_x);
			*p_group_position = (*p_group_position & ~0xFFFFu) | (uint16_t)(*p_group_position + (int8_t)(uint8_t)(OBJECT(object)->target >> 24u));
			OBJECT(object)->sprite_x = *p_group_position;
			*p_group_position = (*p_group_position & ~0xFFFFu) | OBJECT(*p_group)->y;
			*p_group_position = (*p_group_position & ~0xFFFFu) | (uint16_t)(*p_group_position + OBJECT(object)->sprite_offset_y);
			sprite_y = (uint16_t)(int8_t)(uint8_t)(OBJECT(object)->target >> 16u);
			fetch_x_offset_0_7 = sprite_y;
			*p_group_position = (*p_group_position & ~0xFFFFu) | (uint16_t)(*p_group_position + sprite_y);
			OBJECT(object)->sprite_y = *p_group_position;
		}
		OBJECT(object)->sprite_flags &= 0x7Fu;
		if ((OBJECT(object)->flags & 0x80u) != 0u && ((OBJECT(object)->contact_mask & 0x80u) == 0u || (vblank_count & 1u) == 0u))
			OBJECT(object)->sprite_flags |= 0x80u;
		member_count = *p_count - 1u;
		*p_count = member_count;
		object += 0x80u;
	} while (member_count != 0xFFFFu);
	*p_group = object;
	probe_x_8_15 = *p_count;
	*p_sprite_y = (*p_sprite_y & 0xFFFF0000u) | sprite_y;
}

/* Checks whether the entity lies outside the rectangular bounds defined by the group bounds table and
   clears it if so. */
void check_entity_group_bounds(uint32_t entity)
{
	uint32_t bounds = 0;

	bounds = entity_group_bounds_box_ADDRESS;
	check_group_bounds(entity, bounds);
}

/* Clears the group if its position lies outside the rectangular bounds given by the table. */
void check_group_bounds(uint32_t group, uint32_t bounds)
{
	uint16_t x = 0, y = 0;

	x = OBJECT(group)->x;
	if ((int16_t)WINDOW_BOX(bounds)->x_min <= (int16_t)x && (int16_t)x < (int16_t)WINDOW_BOX(bounds)->x_max)
	{
		y = OBJECT(group)->y;
		if ((int16_t)y < WINDOW_BOX(bounds)->y_min || WINDOW_BOX(bounds)->y_max <= (int16_t)y)
		{
			OBJECT(group)->flags = 0u;
			OBJECT(group)->contact_mask = 0u;
			OBJECT(group)->rest_y = 0u;
			OBJECT(group)->sprite_flags = 0u;
			OBJECT(group)->frame_extra = 0u;
			OBJECT(group)->draw_order = 0u;
		}
		return;
	}
	OBJECT(group)->flags = 0u;
	OBJECT(group)->contact_mask = 0u;
	OBJECT(group)->rest_y = 0u;
	OBJECT(group)->sprite_flags = 0u;
	OBJECT(group)->frame_extra = 0u;
	OBJECT(group)->draw_order = 0u;
}

/* Turns the group's angle toward its target angle by up to turn_speed per call, snapping to the target
   when it is within one step, and returns the new angle. */
uint32_t turn_group_angle_toward_target(uint32_t frame_index, uint32_t group)
{
	uint8_t current_angle = 0, goal_angle = 0, turn_step = 0;
	uint8_t angle_difference = 0;

	current_angle = OBJECT(group)->angle;
	goal_angle = OBJECT(group)->target_angle;
	if (current_angle == goal_angle)
	{
		frame_index = (frame_index & ~0xFFu) | current_angle;
		probe_tile_kind_0_15 = current_angle;
		return frame_index;
	}
	turn_step = OBJECT(group)->turn_speed;
	frame_index = (frame_index & ~0xFFu) | goal_angle;
	angle_difference = frame_index - current_angle;
	frame_index = (frame_index & ~0xFFu) | angle_difference;
	if ((int8_t)angle_difference < 0)
	{
		frame_index = (frame_index & ~0xFFu) | (uint8_t)(0u - frame_index);
		turn_step = (uint8_t)(0u - turn_step);
	}
	if (OBJECT(group)->turn_speed <= (uint8_t)frame_index)
		current_angle += turn_step;
	else
		current_angle = goal_angle;
	frame_index = (frame_index & ~0xFFu) | current_angle;
	probe_tile_kind_0_15 = current_angle;
	return frame_index;
}

/* Unused: computes the absolute difference between the group's angle and its target angle and discards
   it. */
void turn_angle_toward_target_angle_by_turn_speed(uint32_t group)
{
	uint8_t absolute_difference = 0, current_angle = 0, goal_angle = 0;
	uint8_t angle_difference = 0;

	current_angle = OBJECT(group)->angle;
	goal_angle = OBJECT(group)->target_angle;
	if (current_angle == goal_angle)
		return;
	angle_difference = goal_angle - current_angle;
	absolute_difference = angle_difference;
	if ((int8_t)angle_difference < 0)
		absolute_difference = (uint8_t)(0u - absolute_difference);
}

/* Sets the enemy's animation to 0x1C, then advances its script_position and prepares it with
   init_enemy_object_state. */
uint32_t start_enemy_animation_28(uint32_t count, uint32_t enemy)
{
	OBJECT(enemy)->animation = 0x1Cu;
	return increment_enemy_counter_and_init(count, enemy);
}

/* Sets the enemy's animation to 0x1B, then advances its script_position and prepares it with
   init_enemy_object_state. */
uint32_t start_enemy_animation_27(uint32_t count, uint32_t enemy)
{
	OBJECT(enemy)->animation = 0x1Bu;
	return increment_enemy_counter_and_init(count, enemy);
}

/* Increments the enemy's counter at offset 0x71 and resets the enemy's state through
   init_enemy_object_state. */
uint32_t increment_enemy_counter_and_init(uint32_t count, uint32_t enemy)
{
	OBJECT(enemy)->script_position++;
	return init_enemy_object_state(count, enemy);
}

/* Resets the enemy's animation and movement fields to their initial values and updates the sprite frame
   counter. */
uint32_t init_enemy_object_state(uint32_t count, uint32_t enemy)
{
	OBJECT(enemy)->contact_mask &= 0x7Fu;
	OBJECT(enemy)->state = 0xFDu;
	OBJECT(enemy)->scale = 8u;
	OBJECT(enemy)->y_speed = 0x80;
	OBJECT(enemy)->action_time_byte = 0x20u;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->combat = 0u;
	OBJECT(enemy)->colour_override = 0x3Fu;
	count = reset_part_priorities(count, enemy);
	OBJECT(enemy)->draw_order = 0x40u;
	return count;
}

/* Makes the enemy ready to fight: copies its link byte to attack, sets combat bit 7, clears hit,
   restores health from start_health, sets countdown to 0x1A4 and advances its state and script_position. */
void spawn_enemy_horse(uint32_t enemy)
{
	OBJECT(enemy)->attack = (uint8_t)OBJECT(enemy)->link;
	OBJECT(enemy)->combat = 0x80u;
	OBJECT(enemy)->hit = 0u;
	OBJECT(enemy)->health = OBJECT(enemy)->start_health;
	OBJECT(enemy)->countdown = 0x1A4u;
	OBJECT(enemy)->state++;
	OBJECT(enemy)->script_position++;
}

/* Looks through four fixed object slots for one in use whose target_angle has the bit for this enemy's
   link direction clear, leaves it in nearby_player, and advances script_position by 2 when one is found
   and by 1 otherwise. */
void advance_enemy_sprite_slot(uint32_t enemy)
{
	uint32_t carry = 0;
	uint8_t direction_bit = 0;
	uint32_t enemy_2 = 0;

	direction_bit = (uint8_t)OBJECT(enemy)->link & 1u;
	nearby_player = SPRITE_RAM + 0x1C80u;
	enemy_2 = SPRITE_RAM + 0x1C80u;
	carry = check_enemy_direction_bit(direction_bit, enemy_2);
	if (carry == 0u)
	{
		nearby_player = SPRITE_RAM + 0x1F80u;
		enemy_2 = SPRITE_RAM + 0x1F80u;
		carry = check_enemy_direction_bit(direction_bit, enemy_2);
		if (carry == 0u)
		{
			nearby_player = SPRITE_RAM + 0x2280u;
			enemy_2 = SPRITE_RAM + 0x2280u;
			carry = check_enemy_direction_bit(direction_bit, enemy_2);
			if (carry == 0u)
			{
				nearby_player = SPRITE_RAM + 0x2580u;
				enemy_2 = SPRITE_RAM + 0x2580u;
				carry = check_enemy_direction_bit(direction_bit, enemy_2);
				if (carry)
					OBJECT(enemy)->script_position++;
				OBJECT(enemy)->script_position++;
				return;
			}
		}
	}
	OBJECT(enemy)->script_position++;
	OBJECT(enemy)->script_position++;
}

/* Returns whether the enemy is active and the bit for the given direction index is clear in its
   direction mask. */
uint32_t check_enemy_direction_bit(uint8_t direction_bit, uint32_t enemy)
{
	uint32_t carry = 0;

	carry = 0u;
	if (OBJECT(enemy)->flags != 0u && (OBJECT(enemy)->target_angle & shl32(1u, (int)(direction_bit))) == 0u)
		carry = 1u;
	return carry;
}

/* Sets the enemy's countdown to 60 frames and advances its script_position. */
void start_enemy_countdown(uint32_t enemy)
{
	OBJECT(enemy)->countdown = 0x3Cu;
	OBJECT(enemy)->script_position++;
}

/* When the enemy's state is negative, starts its death state; otherwise counts its countdown down and
   keeps running its movement until it is in action 2 or 3 with the countdown run out, then stops it,
   clears its action, starts animation 7 and advances script_position. */
void update_dying_enemy_fall(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_slot)
{
	if ((int8_t)OBJECT(enemy)->state < 0)
	{
		start_enemy_death_state(enemy);
		return;
	}
	OBJECT(enemy)->countdown--;
	*p_x_position = (*p_x_position & ~0xFFu) | OBJECT(enemy)->action;
	*p_x_position = (*p_x_position & ~0xFFu) | (uint8_t)(*p_x_position - 2u);
	if ((uint8_t)*p_x_position >= 2u || (int16_t)OBJECT(enemy)->countdown >= 0)
	{
		run_rider_direction_handler(enemy, p_x_position, p_y_position, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
		return;
	}
	OBJECT(enemy)->script_position++;
	OBJECT(enemy)->action = 0u;
	OBJECT(enemy)->sub_step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
	*p_target_slot = (*p_target_slot & ~0xFFFFu) | 0x707u;
	if ((uint8_t)OBJECT(enemy)->link != 0xEu)
		*p_target_slot = (*p_target_slot & ~0xFFFFu) | ((uint16_t)*p_target_slot >> 8);
	OBJECT(enemy)->animation = *p_target_slot;
	OBJECT(enemy)->animation_flags = 0u;
	fetch_x_offset_0_7 = *p_target_slot;
}

/* Resets the enemy's death state if it is dying, otherwise runs its normal movement and collision
   handler. */
void update_enemy_death_or_move(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_slot)
{
	if ((int8_t)OBJECT(enemy)->state < 0)
		start_enemy_death_state(enemy);
	else
		run_rider_direction_handler(enemy, p_x_position, p_y_position, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
}

/* Puts the enemy into its dying state: sets script_position and action to 8, clears its combat bits,
   step and speeds, sets state 1 and plays sound 6. */
void start_enemy_death_state(uint32_t enemy)
{
	uint8_t sound_byte = 0;

	OBJECT(enemy)->script_position = 8u;
	OBJECT(enemy)->combat = 0u;
	OBJECT(enemy)->action = 8u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
	OBJECT(enemy)->state = 1u;
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Starts the enemy's death state when its state is negative; otherwise advances script_position once its
   animation has finished. */
void wait_enemy_animation_end(uint32_t enemy)
{
	if ((int8_t)OBJECT(enemy)->state < 0)
	{
		start_enemy_death_state(enemy);
		return;
	}
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
		OBJECT(enemy)->script_position++;
}

/* Dispatches enemy type 0x0E through its state handler table and updates the sprite frame bounds. */
void dispatch_enemy_type_0x0e_state(uint16_t state_index, uint32_t enemy, uint32_t *p_spawn_count, uint32_t *p_spawn_result, uint32_t *p_frame_count)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(enemy_horse_e_states, 0x10u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_type_14_with_colour_82_ADDRESS:
		spawn_type_14_with_colour_82(enemy, p_spawn_count, p_spawn_result);
		break;
	case update_enemy_horse_timer_ADDRESS:
		update_enemy_horse_timer(enemy);
		break;
	case update_enemy_horse_position_ADDRESS:
		update_enemy_horse_position(enemy);
		break;
	case empty_enemy_horse_state_ADDRESS:
		empty_enemy_horse_state();
		break;
	case update_enemy_spawn_timer_ADDRESS:
		update_enemy_spawn_timer(enemy);
		break;
	case tick_enemy_spawn_timer_ADDRESS:
		tick_enemy_spawn_timer(enemy);
		break;
	case update_enemy_byte_timer_ADDRESS:
		update_enemy_byte_timer(enemy);
		break;
	}
	*p_frame_count = update_enemy_frame_bounds(*p_frame_count, enemy);
}

/* Dispatches enemy type 0x0F through its state handler table and updates the sprite frame bounds. */
void dispatch_enemy_type_0x0f_state(uint16_t state_index, uint32_t enemy, uint32_t *p_spawn_count, uint32_t *p_spawn_result, uint32_t *p_frame_count)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(enemy_horse_f_states, 0x10u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_type_15_with_colour_83_ADDRESS:
		spawn_type_15_with_colour_83(enemy, p_spawn_count, p_spawn_result);
		break;
	case update_enemy_horse_timer_ADDRESS:
		update_enemy_horse_timer(enemy);
		break;
	case update_enemy_horse_position_ADDRESS:
		update_enemy_horse_position(enemy);
		break;
	case empty_enemy_horse_state_ADDRESS:
		empty_enemy_horse_state();
		break;
	case update_enemy_spawn_timer_ADDRESS:
		update_enemy_spawn_timer(enemy);
		break;
	case tick_enemy_spawn_timer_ADDRESS:
		tick_enemy_spawn_timer(enemy);
		break;
	case update_enemy_byte_timer_ADDRESS:
		update_enemy_byte_timer(enemy);
		break;
	}
	*p_frame_count = update_enemy_frame_bounds(*p_frame_count, enemy);
}

/* Updates the sprite frame counter and checks the enemy against its group bounds. */
uint32_t update_enemy_frame_bounds(uint32_t count, uint32_t enemy)
{
	uint32_t bounds = 0;

	count = reset_part_priorities(count, enemy);
	bounds = enemy_group_bounds_box_ADDRESS;
	check_group_bounds(enemy, bounds);
	return count;
}

/* Sets the enemy's link kind to 0x0E and the colour override of its next two parts to 0x52, then loads
   it with spawn_enemy_from_table. */
void spawn_type_14_with_colour_82(uint32_t enemy, uint32_t *p_spawn_count, uint32_t *p_spawn_result)
{
	OBJECT(enemy)->link = (OBJECT(enemy)->link & 0xFFFFFF00u) | 0xEu;
	OBJECT(enemy + 0x80u)->colour_override = 0x52u;
	OBJECT(enemy + 0x100u)->colour_override = 0x52u;
	spawn_enemy_from_table(enemy, p_spawn_count, p_spawn_result);
}

/* Sets the enemy's link kind to 0x0F and the colour override of its next two parts to 0x53, then loads
   it with spawn_enemy_from_table. */
void spawn_type_15_with_colour_83(uint32_t enemy, uint32_t *p_spawn_count, uint32_t *p_spawn_result)
{
	OBJECT(enemy)->link = (OBJECT(enemy)->link & 0xFFFFFF00u) | 0xFu;
	OBJECT(enemy + 0x80u)->colour_override = 0x53u;
	OBJECT(enemy + 0x100u)->colour_override = 0x53u;
	spawn_enemy_from_table(enemy, p_spawn_count, p_spawn_result);
}

/* Loads the enemy's parts data and animations pointer, looks up its spawn table entry, sets its x speed
   to 0x380 (0x480 when it is left of x 0x100) and advances its state. */
void spawn_enemy_from_table(uint32_t enemy, uint32_t *p_count, uint32_t *p_spawn_result)
{
	uint16_t x_speed = 0;
	uint32_t data_pointer = 0, ignored = 0;

	OBJECT(enemy)->animations = common_type_minus_98_first_animation_ADDRESS;
	data_pointer = part_records_023c52_ADDRESS;
	load_object_data_from_table(enemy, p_count, &ignored, &data_pointer);
	*p_spawn_result = set_draw_order_from_y(enemy);
	x_speed = 0x380u;
	if ((int16_t)OBJECT(enemy)->x < 0 || OBJECT(enemy)->x < 0x100u)
		x_speed = 0x480u;
	OBJECT(enemy)->x_speed = x_speed;
	OBJECT(enemy)->state++;
}

/* Counts the enemy's countdown down (it only slows to x speed 0x100 while section_flags bit 7 is set);
   when it runs out, sets contact_mask bit 7 on its next part, reloads the countdown to 0x3C and advances
   its state. */
void update_enemy_horse_timer(uint32_t enemy)
{
	uint16_t countdown = 0;

	if ((section_flags & 0x80u) != 0u)
	{
		OBJECT(enemy)->x_speed = 0x100;
		return;
	}
	countdown = OBJECT(enemy)->countdown;
	OBJECT(enemy)->countdown = countdown - 1u;
	if (countdown != 1u)
	{
		empty_enemy_horse_state();
		return;
	}
	OBJECT(enemy + 0x80u)->contact_mask |= 0x80u;
	OBJECT(enemy)->countdown = 0x3Cu;
	OBJECT(enemy)->state++;
}

/* Sets the enemy's x speed to 0x100 while section_flags bit 7 is set, otherwise raises it to 0x380 once
   its x is 0x180 or more. */
void update_enemy_horse_position(uint32_t object)
{
	if ((section_flags & 0x80u) != 0u)
	{
		OBJECT(object)->x_speed = 0x100;
		return;
	}
	if (X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_RIGHT(-0x10)))
	{
		empty_enemy_horse_state();
		return;
	}
	OBJECT(object)->x_speed = 0x380;
	empty_enemy_horse_state();
}

/* Does nothing: an empty state handler (a bare return) that the horse enemies' state tables use for
   states with nothing to do. */
void empty_enemy_horse_state(void)
{
}

/* Counts the enemy's countdown down, slowing it to x speed 0x100 while section_flags bit 7 is set, and
   calls init_enemy_spawn_object when it runs out. */
void update_enemy_spawn_timer(uint32_t object)
{
	uint16_t countdown = 0;

	if ((section_flags & 0x80u) != 0u)
		OBJECT(object)->x_speed = 0x100;
	countdown = OBJECT(object)->countdown;
	OBJECT(object)->countdown = countdown - 1u;
	if (countdown != 1u)
		return;
	init_enemy_spawn_object(object);
}

/* Sets the object's x speed to 0x100, clears its combat bits, sets state 4 and starts animation 0x0F. */
void init_enemy_spawn_object(uint32_t object)
{
	OBJECT(object)->x_speed = 0x100;
	OBJECT(object)->combat = 0u;
	OBJECT(object)->state = 4u;
	OBJECT(object)->animation = 0xFu;
	OBJECT(object)->animation_flags = 0u;
}

/* Each frame grows the next part's scale by one (and adds one to its sprite_y on even timer values),
   counts action_time_byte down and, when it runs out, reloads it to 0x10 and steps the object's state
   back by one. */
void tick_enemy_spawn_timer(uint32_t object)
{
	uint8_t action_time_byte = 0;

	if ((OBJECT(object)->action_time_byte & 1u) == 0u)
		OBJECT(object + 0x80u)->sprite_y++;
	OBJECT(object + 0x80u)->scale++;
	OBJECT(object + 0x80u)->animation_flags |= 1u;
	action_time_byte = OBJECT(object)->action_time_byte;
	OBJECT(object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
	{
		OBJECT(object)->action_time_byte = 0x10u;
		OBJECT(object)->state--;
	}
}

/* Decrements the byte timer at offset 0x74 and initializes the spawn object when the timer reaches zero. */
void update_enemy_byte_timer(uint32_t object)
{
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(object)->action_time_byte;
	OBJECT(object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
	{
		init_enemy_spawn_object(object);
		return;
	}
}

/* Starts the animation named by the script's argument (one higher unless the enemy's link kind is 0x0E),
   clears animation_flags and advances script_position. */
void start_scripted_enemy_animation(uint32_t object)
{
	uint8_t animation = 0;

	animation = SCRIPT_ARGUMENT_WORD(script_arguments);
	if ((uint8_t)OBJECT(object)->link != 0xEu)
		animation++;
	OBJECT(object)->animation = animation;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->script_position++;
}

/* Initialises the rider's wave entry by reading its position, clamping it, and spawning a batch of
   enemies if the position is below a threshold. */
void initialise_rider_wave_entry(uint32_t rider, uint32_t *p_screen_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_object_pointer, uint32_t *p_wave_data)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0, ignored_3 = 0, ignored_4 = 0, table_address = 0;

	*p_screen_position = (*p_screen_position & ~0xFFFFu) | OBJECT(rider)->y;
	probe_x_8_15 = *p_screen_position;
	if ((uint16_t)*p_screen_position < 0x61u)
	{
		OBJECT(rider)->y = 0x60u;
		OBJECT(rider)->y_acceleration = 0;
		OBJECT(rider)->y_speed = 0;
		sound_byte = 0x4Eu;
		queue_or_play_sound(sound_byte, 0u);
		table_address = child_script_028b66_ADDRESS;
		initialise_wave_batch(rider, table_address, &ignored, p_speed_x, p_speed_y, p_speed_z, p_object_pointer, &ignored_3, &ignored_4, p_wave_data);
		*p_screen_position = probe_x_0_7 & 0xFFu;
		OBJECT(rider)->step++;
		OBJECT(rider)->countdown_byte = 0x28u;
	}
}

/* Counts the brother's countdown_byte down, runs advance_wave_spawner_direct, and when that reports 0xF
   sets the delay to 0x28 and advances its step. */
void update_brother_wave_motion(uint32_t brother, uint32_t *p_direction, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t ignored = 0;

	clear_parts_flags_bit7_on_countdown(brother);
	advance_wave_spawner_direct(brother, &ignored, p_spawn_data, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
	*p_direction = probe_x_0_7 & 0xFFu;
	if (*p_direction == 0xFu)
	{
		OBJECT(brother)->delay = 0x28u;
		OBJECT(brother)->step++;
	}
}

/* Counts the entity's countdown_byte down and, when it runs out, clears flags bit 7 on the object and
   its three following parts. */
void clear_parts_flags_bit7_on_countdown(uint32_t entity)
{
	uint8_t countdown_byte = 0;

	countdown_byte = OBJECT(entity)->countdown_byte;
	OBJECT(entity)->countdown_byte = countdown_byte - 1u;
	if (countdown_byte == 1u)
	{
		OBJECT(entity)->flags &= 0x7Fu;
		OBJECT(entity + 0x80u)->flags &= 0x7Fu;
		OBJECT(entity + 0x100u)->flags &= 0x7Fu;
		OBJECT(entity + 0x180u)->flags &= 0x7Fu;
	}
}

/* Counts the entity's delay down and, when it runs out, reloads it to 0x12C, advances its step and sets
   boss_phase_armed. */
void reset_entity_long_timer(uint32_t entity)
{
	uint16_t delay = 0;

	delay = OBJECT(entity)->delay;
	OBJECT(entity)->delay = delay - 1u;
	if (delay == 1u)
	{
		OBJECT(entity)->delay = 0x12Cu;
		OBJECT(entity)->step++;
		boss_phase_armed = 1u;
	}
}

/* Counts the object's delay down and, when it runs out, advances its step and scene_step. */
void advance_brother_state_timer(uint32_t object)
{
	uint16_t delay = 0;

	delay = OBJECT(object)->delay;
	OBJECT(object)->delay = delay - 1u;
	if (delay != 1u)
	{
		empty_brother_state_c();
		return;
	}
	OBJECT(object)->step++;
	scene_step++;
	empty_brother_state_c();
}

/* Does nothing: an empty state handler (a bare return) that the brothers' state tables and timer code
   call. */
void empty_brother_state_c(void)
{
}

/* Spawns a batch of enemies for the rider using one of two wave tables depending on a flag in the
   rider's data. */
void spawn_rider_wave_batch(uint32_t rider, uint32_t *p_screen_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_object_pointer, uint32_t *p_wave_data)
{
	uint32_t ignored = 0, ignored_2 = 0, table_address = 0;

	if ((uint8_t)OBJECT(rider)->link == 0u)
	{
		table_address = brother_wave_type_minus_45_step_ADDRESS;
		initialise_wave_batch(rider, table_address, p_screen_position, p_speed_x, p_speed_y, p_speed_z, p_object_pointer, &ignored, &ignored_2, p_wave_data);
		return;
	}
	table_address = child_script_028bc0_ADDRESS;
	initialise_wave_batch(rider, table_address, p_screen_position, p_speed_x, p_speed_y, p_speed_z, p_object_pointer, &ignored, &ignored_2, p_wave_data);
}

/* Subtracts 17 from the object's y and then runs the handler that sets colour_override and draw_order on
   the object and the three after it. */
uint32_t frame_command_raise_object_and_set_parts_colour_and_draw_order(uint32_t stream_data, uint32_t object)
{
	OBJECT(object)->y -= 0x11u;
	return frame_command_set_parts_colour_and_draw_order(stream_data, object);
}

/* Sets the high three bits of colour_override to 001 and draw_order to 16 on the entity and the three
   objects after it, returning the colour byte. */
uint32_t frame_command_set_parts_colour_and_draw_order(uint32_t stream_data, uint32_t entity)
{
	stream_data = (stream_data & ~0xFFu) | OBJECT(entity)->colour_override;
	stream_data = stream_data & ~0xE0u;
	stream_data = stream_data | 0x20u;
	OBJECT(entity)->colour_override = stream_data;
	OBJECT(entity + 0x80u)->colour_override = stream_data;
	OBJECT(entity + 0x100u)->colour_override = stream_data;
	OBJECT(entity + 0x180u)->colour_override = stream_data;
	OBJECT(entity)->draw_order = 0x10u;
	OBJECT(entity + 0x80u)->draw_order = 0x10u;
	OBJECT(entity + 0x100u)->draw_order = 0x10u;
	OBJECT(entity + 0x180u)->draw_order = 0x10u;
	return stream_data;
}

/* Handles the boss object's current state by spawning an explosion object or clearing its motion fields. */
uint32_t handle_boss_phase(uint32_t return_value, uint16_t index, uint32_t object)
{
	switch (index)
	{
	case 0:
		return spawn_explosion_object(object);
	case 4:
		clear_motion_on_flag(object);
		return return_value;
	}
	unreachable();
}

/* Loads the object's parts data from its table, sets draw_order 0x20 on the object and its next part,
   starts the explosion sequence and returns the parts left to load. */
uint32_t spawn_explosion_object(uint32_t table_base)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	data_pointer = part_records_028cac_ADDRESS;
	load_object_data_from_table(table_base, &parts_remaining, &ignored, &data_pointer);
	OBJECT(table_base)->draw_order = 0x20u;
	OBJECT(table_base + 0x80u)->draw_order = 0x20u;
	set_explosion_sequence(table_base);
	return parts_remaining;
}

/* Dispatches the Smith brother's state handler through its table (load group data, fall-death check or
   clear motion on flag), then clears its motion fields once its y is 0x200 or more. */
void dispatch_brother_state_handler(uint32_t tile_number, uint16_t state_index, uint32_t brother_object, uint32_t *p_count, uint32_t *p_scroll_x, uint32_t *p_scroll_tile, uint32_t *p_x_position)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(smith_brothers_group_states, 0x4u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case load_brother_group_data_ADDRESS:
		load_brother_group_data(brother_object, p_count, p_scroll_x, p_scroll_tile);
		break;
	case check_rider_fall_death_ADDRESS:
		check_rider_fall_death(tile_number, brother_object, p_count, p_scroll_x, p_scroll_tile, p_x_position);
		break;
	case clear_motion_on_flag_ADDRESS:
		clear_motion_on_flag(brother_object);
		break;
	}
	if (OBJECT(brother_object)->y >= 0x200u)
		deactivate_object(brother_object);
}

/* Loads the brother's parts data and animations pointer, sets its x speed from the scroll offset, stores
   0x20 (when the linked object has contact_mask bit 5) or 0x10 in the top byte of its link, starts
   animation 6, sets draw_order 0x40 on it and its next part and advances its state. */
void load_brother_group_data(uint32_t brother, uint32_t *p_count, uint32_t *p_scroll_x, uint32_t *p_scroll_tile)
{
	uint8_t link = 0;
	uint32_t data_pointer = 0, linked_object_slot = 0, nearby_object_slot = 0, sprite_scroll_offset = 0;
	uint32_t link_2 = 0;

	OBJECT(brother)->animations = common_type_minus_18_first_animation_ADDRESS;
	data_pointer = part_records_028cac_ADDRESS;
	load_object_data_from_table(brother, p_count, &sprite_scroll_offset, &data_pointer);
	compute_launch_at_right_player(sprite_scroll_offset, brother, p_scroll_x, p_scroll_tile);
	fetch_x_offset_0_7 = *p_scroll_tile;
	*p_scroll_tile = (*p_scroll_tile & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
	OBJECT(brother)->x_speed = *p_scroll_tile;
	link = 0x10u;
	link_2 = OBJECT(brother)->link;
	linked_object_slot = link_2;
	if (link_2 != 0u)
	{
		nearby_object_slot = linked_object_slot;
		nearby_player = nearby_object_slot;
		if ((OBJECT(nearby_object_slot)->contact_mask & 0x20u) != 0u)
			link = 0x20u;
	}
	OBJECT(brother)->link = (OBJECT(brother)->link & 0xFFFFFFu) | ((link & 0xFFu) << 24u);
	OBJECT(brother)->animation = 6u;
	OBJECT(brother)->draw_order = 0x40u;
	OBJECT(brother + 0x80u)->draw_order = 0x40u;
	OBJECT(brother)->state++;
	probe_y_0_15 = link;
}

/* Advances the random seed and sets the object's countdown_byte to 0x17 minus the low nibble of
   difficulty_rank (shorter waits on harder levels), returning that value. */
uint32_t set_countdown_by_difficulty(uint32_t seed, uint32_t object)
{
	seed = generate_random_seed(seed);
	seed = seed & ~0xE0u;
	OBJECT(object)->countdown_byte = seed;
	seed = (seed & ~0xFFu) | difficulty_rank;
	seed = seed & ~0xF0u;
	seed = (seed & ~0xFFu) | (uint8_t)(seed - 0xFu);
	seed = (seed & ~0xFFu) | (uint8_t)(0u - seed);
	seed = (seed & ~0xFFFFu) | (uint16_t)(seed + 8u);
	OBJECT(object)->countdown_byte = seed;
	return seed;
}

/* Updates the rider's map animations, then dispatches on its step: with contact_mask bit 5 clear to the
   random action, boss screen entry or bullet direction handlers, and with it set to the spawn behaviour
   or screen check handlers. */
void update_rider_behaviour(uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_state_value, uint32_t *p_target_slot)
{
	uint16_t step_jump_offset = 0, step_table_offset = 0, y_position = 0;
	uint32_t behavior_state = 0, ignored = 0;

	*p_x_position |= probe_x_8_15 & 0xFF00u;
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(*p_x_position, y_position, *p_tile_number, object, p_collision_tile, p_y_distance, &behavior_state, &ignored, p_target_slot);
	if ((OBJECT(object)->contact_mask & 0x20u) == 0u)
	{
		step_jump_offset = (uint16_t)((uint32_t)(int8_t)OBJECT(object)->step << 2);
		switch (step_jump_offset)
		{
		case 0:
			update_npc_random_action(step_jump_offset, object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, &behavior_state);
			break;
		case 4:
			*p_x_position = boss_enter_screen(*p_x_position, step_jump_offset, object);
			break;
		case 8:
			behavior_state = choose_action_by_x_span(behavior_state, object);
			break;
		}
	}
	else
	{
		step_table_offset = (uint16_t)((uint32_t)(int8_t)OBJECT(object)->step << 2);
		switch (step_table_offset)
		{
		case 0:
			update_enemy_spawn_behaviour(step_table_offset, object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, &behavior_state);
			break;
		case 4:
			entity_check_screen_and_respond(step_table_offset, object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, &behavior_state, p_target_slot);
			break;
		}
	}
	*p_state_value = (*p_state_value & 0xFFFF0000u) | (behavior_state & 0xFFFFu);
}

/* Updates the enemy's spawn behaviour: sets facing, despawns when off-screen or timed out, checks screen
   proximity and nearby sprite slots to decide whether to randomize state or begin active movement. */
void update_enemy_spawn_behaviour(uint32_t seed, uint32_t enemy, uint32_t *p_timer, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t ignored = 0, carry = 0;
	uint32_t object = 0, object_2 = 0;
	uint16_t enemy_x = 0;

	if ((uint8_t)(OBJECT(enemy)->link >> 16u) == 0u)
	{
		set_object_facing(enemy);
		return;
	}
	if ((uint8_t)(OBJECT(enemy)->link >> 16u) == 1u)
	{
		OBJECT(enemy)->mirrored = 0u;
		OBJECT(enemy)->action = 9u;
		clear_player_state_and_velocities(enemy);
		return;
	}
	*p_timer = (*p_timer & ~0xFFFFu) | OBJECT(enemy)->x;
	enemy_x = *p_timer;
	*p_timer = (*p_timer & ~0xFFFFu) | (uint16_t)(enemy_x - PAST_LEFT(0x10));
	probe_x_8_15 = *p_timer;
	if (enemy_x < PAST_LEFT(0x10))
	{
		OBJECT(enemy)->mirrored = 0u;
		OBJECT(enemy)->action = 9u;
		clear_player_state_and_velocities(enemy);
		return;
	}
	*p_timer = (*p_timer & ~0xFFFFu) | (uint16_t)(*p_timer - 0x20u);
	probe_x_8_15 = *p_timer;
	if ((uint16_t)*p_timer >= SCREEN_SPAN(-0x10, -0x10))
	{
		OBJECT(enemy)->mirrored = 0u;
		OBJECT(enemy)->action = 9u;
		clear_player_state_and_velocities(enemy);
		return;
	}
	carry = check_screen_proximity_four(enemy);
	if (carry)
	{
		randomize_object_state(seed, enemy);
		return;
	}
	carry = find_nearby_sprite_slot(enemy);
	if (carry == 0u)
	{
		if (OBJECT(enemy)->action_time_byte == 0u)
		{
			set_object_facing(enemy);
			return;
		}
		*p_timer = set_object_direction_by_position(enemy);
		return;
	}
	if ((uint8_t)(OBJECT(enemy)->link >> 24u) != 0u)
	{
		update_nearest_player(enemy, p_timer, p_speed_x, p_speed_y, p_angle, p_facing_offset, &seed, &object);
		if (OBJECT(object)->mode != 0u)
		{
			object = enemy;
			get_nearest_player_object(object, &seed, &object_2, &ignored);
			if ((OBJECT(object_2)->contact_mask & 0x20u) != 0u)
			{
				OBJECT(enemy)->action = 3u;
				clear_player_state_and_velocities(enemy);
				return;
			}
		}
	}
	randomize_object_state(seed, enemy);
}

/* Faces the object by its x position (mirrored 1 when x is 0x100 or more, otherwise 0), advances its
   step and sets angle 0x40 on its eight parts. */
uint32_t set_object_direction_by_position(uint32_t object)
{
	uint32_t facing_direction = 0;

	facing_direction = 0u;
	probe_x_8_15 = 0u;
	if (OBJECT(object)->x >= 0x100u)
		facing_direction = (uint8_t)(facing_direction + 1u);
	OBJECT(object)->step++;
	set_object_direction(facing_direction, object);
	return facing_direction;
}

/* Sets the object's mirrored flag to the given direction and sets angle 0x40 on it and its seven
   following parts. */
void set_object_direction(uint8_t direction, uint32_t object)
{
	OBJECT(object)->mirrored = direction;
	OBJECT(object)->angle = 0x40u;
	OBJECT(object + 0x80u)->angle = 0x40u;
	OBJECT(object + 0x100u)->angle = 0x40u;
	OBJECT(object + 0x180u)->angle = 0x40u;
	OBJECT(object + 0x200u)->angle = 0x40u;
	OBJECT(object + 0x280u)->angle = 0x40u;
	OBJECT(object + 0x300u)->angle = 0x40u;
	OBJECT(object + 0x380u)->angle = 0x40u;
}

/* Generates a random seed and uses it to pick one of two states for the object, setting the state byte
   and clearing velocities. */
void randomize_object_state(uint32_t seed, uint32_t object)
{
	seed = generate_random_seed(seed);
	seed = seed & ~0xF0u;
	if ((uint8_t)seed < 8u)
	{
		OBJECT(object)->mirrored = 0u;
		OBJECT(object)->action = 9u;
		clear_player_state_and_velocities(object);
		return;
	}
	set_countdown_by_difficulty(seed, object);
	OBJECT(object)->action = 4u;
	clear_player_state_and_velocities(object);
}

/* Puts the object in action 2 with animation 3; when its angle is 0x40 it copies that angle (negated if
   it was mirrored) to its eight parts, and clears mirrored. */
void set_object_facing(uint32_t object)
{
	uint16_t angle = 0;

	OBJECT(object)->action = 2u;
	clear_player_state_and_velocities(object);
	OBJECT(object)->animation = 3u;
	OBJECT(object)->animation_flags = 0u;
	angle = 0x40u;
	if (0x40u != OBJECT(object)->angle)
	{
		OBJECT(object)->mirrored = 0u;
		return;
	}
	if (OBJECT(object)->mirrored != 0u)
	{
		angle = (uint16_t)(0u - (0x40u | (probe_x_8_15 & 0xFF00u)));
		probe_x_8_15 = angle;
	}
	OBJECT(object)->angle = angle;
	OBJECT(object + 0x80u)->angle = angle;
	OBJECT(object + 0x100u)->angle = angle;
	OBJECT(object + 0x180u)->angle = angle;
	OBJECT(object + 0x200u)->angle = angle;
	OBJECT(object + 0x280u)->angle = angle;
	OBJECT(object + 0x300u)->angle = angle;
	OBJECT(object + 0x380u)->angle = angle;
	OBJECT(object)->mirrored = 0u;
}

/* Checks whether the entity is near a screen edge to randomize its state, otherwise tests for a sprite
   collision and clears state, generates a random speed, or enters a follow state based on the result. */
void entity_check_screen_and_respond(uint32_t seed, uint32_t entity, uint32_t *p_speed_x, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_y_distance, uint32_t *p_facing_offset, uint32_t *p_target_slot)
{
	uint32_t facing_offset = *p_facing_offset;
	uint32_t ignored = 0, carry = 0, ignored_2 = 0;
	uint32_t object = 0, object_2 = 0;

	carry = check_screen_proximity_four(entity);
	if (carry)
		randomize_object_state(seed, entity);
	else if (OBJECT(entity)->action_time_byte == 0u)
		set_object_facing(entity);
	else
	{
		facing_offset = (uint16_t)second_probe_x_0_15;
		fetch_x_offset_0_7 = facing_offset;
		*p_screen_x = (*p_screen_x & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		seed = (uint16_t)*p_screen_x;
		check_sprite_collision(*p_screen_x, entity, 0u, p_screen_y, p_y_distance, &facing_offset, &seed, p_target_slot, &carry, &ignored_2);
		probe_tile_kind_0_15 = *p_screen_y;
		if (carry == 0u)
		{
			OBJECT(entity)->mirrored = 0u;
			OBJECT(entity)->action = 9u;
			clear_player_state_and_velocities(entity);
		}
		else if ((uint8_t)*p_screen_x != 3u)
		{
			set_countdown_by_difficulty(seed, entity);
			OBJECT(entity)->action = 4u;
			clear_player_state_and_velocities(entity);
		}
		else
		{
			update_nearest_player(entity, p_speed_x, p_screen_x, p_screen_y, p_y_distance, &facing_offset, &seed, &object);
			if (OBJECT(object)->mode == 0u)
				randomize_object_state(seed, entity);
			else
			{
				object = entity;
				get_nearest_player_object(object, &seed, &object_2, &ignored);
				if ((OBJECT(object_2)->contact_mask & 0x20u) == 0u)
					randomize_object_state(seed, entity);
				else
				{
					OBJECT(entity)->action = 6u;
					clear_player_state_and_velocities(entity);
				}
			}
		}
	}
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Unused: Empty function that does nothing. */
void empty_handler_before_npc_random_action(void)
{
}

/* Chooses what an idle NPC does next: advances its step when its x is outside the band from 0x80 to
   0x17F, otherwise picks a random action (facing, a walk in action 4 or 5, or a step change) from the
   screen proximity, nearby sprite slots and its countdown_byte. */
void update_npc_random_action(uint32_t seed, uint32_t npc, uint32_t *p_timer_value, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_sprite)
{
	uint32_t ignored = 0, carry = 0;
	uint32_t object = 0, object_2 = 0;
	uint8_t facing_random_bit = 0;
	uint16_t npc_x = 0;

	*p_timer_value = (*p_timer_value & ~0xFFFFu) | OBJECT(npc)->x;
	npc_x = *p_timer_value;
	*p_timer_value = (*p_timer_value & ~0xFFFFu) | (uint16_t)(npc_x - PAST_LEFT(0x10));
	probe_x_8_15 = *p_timer_value;
	if (npc_x < PAST_LEFT(0x10))
		OBJECT(npc)->step++;
	else
	{
		*p_timer_value = (*p_timer_value & ~0xFFFFu) | (uint16_t)(*p_timer_value - 0x20u);
		probe_x_8_15 = *p_timer_value;
		if ((uint16_t)*p_timer_value >= SCREEN_SPAN(-0x10, -0x10))
			OBJECT(npc)->step++;
		else
		{
			carry = check_screen_proximity_four(npc);
			if (carry)
				pick_random_player_action(seed, npc);
			else
			{
				update_nearest_player(npc, p_timer_value, p_speed_x, p_speed_y, p_speed_z, p_sprite, &seed, &object);
				if (OBJECT(object)->mode == 0u)
				{
					carry = find_nearby_sprite_slot(npc);
					if (carry)
					{
						seed = generate_random_seed(seed);
						seed = seed & ~0xF8u;
						if ((uint8_t)seed < 5u)
							set_object_facing(npc);
						else
						{
							set_countdown_by_difficulty(seed, npc);
							OBJECT(npc)->action = 5u;
							clear_player_state_and_velocities(npc);
						}
					}
					else if (OBJECT(npc)->action_time_byte == 0u)
						set_object_facing(npc);
					else if (OBJECT(npc)->countdown_byte != 0u)
						OBJECT(npc)->step = 2u;
					else
					{
						set_countdown_by_difficulty(seed, npc);
						OBJECT(npc)->action = 4u;
						clear_player_state_and_velocities(npc);
					}
				}
				else
				{
					object = npc;
					get_nearest_player_object(object, &seed, &object_2, &ignored);
					if ((OBJECT(object_2)->contact_mask & 0x20u) != 0u)
					{
						carry = find_nearby_sprite_slot(npc);
						if (carry)
						{
							seed = generate_random_seed(seed);
							seed = seed & ~0xF8u;
							if ((uint8_t)seed < 5u)
								set_object_facing(npc);
							else
							{
								set_countdown_by_difficulty(seed, npc);
								OBJECT(npc)->action = 5u;
								clear_player_state_and_velocities(npc);
							}
						}
						else if (OBJECT(npc)->action_time_byte == 0u)
							set_object_facing(npc);
						else if (OBJECT(npc)->countdown_byte != 0u)
							OBJECT(npc)->step = 2u;
						else
						{
							set_countdown_by_difficulty(seed, npc);
							OBJECT(npc)->action = 4u;
							clear_player_state_and_velocities(npc);
						}
					}
					else
					{
						carry = find_nearby_sprite_slot(npc);
						if (carry == 0u)
						{
							if (OBJECT(npc)->action_time_byte == 0u)
								set_object_facing(npc);
							else if (OBJECT(npc)->countdown_byte != 0u)
							{
								seed = generate_random_seed(seed);
								if ((seed & 0x10u) == 0u)
								{
									OBJECT(npc)->action = 5u;
									clear_player_state_and_velocities(npc);
								}
								else
									OBJECT(npc)->step++;
							}
							else
							{
								seed = set_countdown_by_difficulty(seed, npc);
								seed = generate_random_seed(seed);
								facing_random_bit = seed & 4u;
								seed = (seed & ~0xFFu) | facing_random_bit;
								if (facing_random_bit == 0u)
									OBJECT(npc)->step = 2u;
								else
								{
									set_countdown_by_difficulty(seed, npc);
									OBJECT(npc)->action = 4u;
									clear_player_state_and_velocities(npc);
								}
							}
						}
						else if ((uint8_t)(OBJECT(npc)->link >> 24u) == 0u)
						{
							if (OBJECT(npc)->countdown_byte != 0u)
								OBJECT(npc)->step = 2u;
							else
							{
								set_countdown_by_difficulty(seed, npc);
								OBJECT(npc)->step++;
							}
						}
						else if (OBJECT(npc)->action_time_byte == 0u)
						{
							OBJECT(npc)->action = 3u;
							clear_player_state_and_velocities(npc);
						}
						else if (OBJECT(npc)->countdown_byte != 0u)
							OBJECT(npc)->step = 2u;
						else
						{
							set_countdown_by_difficulty(seed, npc);
							OBJECT(npc)->step++;
						}
					}
				}
			}
		}
	}
}

/* Keeps the enemy on screen and, when its countdown_byte runs out, sets rider_wave_lock, switches the
   enemy to link kind 1, clears flags bit 7 on its parts and the shared object, sends all four players to
   exit step 4, spawns the four rider groups with init_rider_spawn and advances its step. */
void init_rider_wave(uint32_t enemy, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_object_slot)
{
	uint32_t restored_enemy = 0, rider = 0, shared_object_pointer = 0;
	uint32_t stack = 0;
	uint8_t countdown_byte = 0;

	limit_object_fall_speed(enemy);
	stop_enemy_at_screen_edge(enemy);
	countdown_byte = OBJECT(enemy)->countdown_byte;
	OBJECT(enemy)->countdown_byte = countdown_byte - 1u;
	if (countdown_byte != 1u)
		return;
	rider_wave_lock = 1u;
	OBJECT(enemy)->link = (OBJECT(enemy)->link & 0xFFFFFF00u) | 0x1u;
	OBJECT(enemy)->flags &= 0x7Fu;
	OBJECT(enemy + 0x80u)->flags &= 0x7Fu;
	OBJECT(enemy + 0x100u)->flags &= 0x7Fu;
	OBJECT(enemy + 0x180u)->flags &= 0x7Fu;
	OBJECT(enemy + 0x200u)->flags &= 0x7Fu;
	OBJECT(enemy + 0x280u)->flags &= 0x7Fu;
	OBJECT(enemy + 0x300u)->flags &= 0x7Fu;
	OBJECT(enemy + 0x380u)->flags &= 0x7Fu;
	shared_object_pointer = shared_object;
	nearby_player = shared_object_pointer;
	OBJECT(shared_object_pointer)->flags &= 0x7Fu;
	OBJECT(shared_object_pointer + 0x80u)->flags &= 0x7Fu;
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(0))->exit_state = 0u;
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(0))->exit_step = 4u;
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(1))->exit_state = 0u;
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(1))->exit_step = 4u;
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(2))->exit_state = 0u;
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(2))->exit_step = 4u;
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(3))->exit_state = 0u;
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(3))->exit_step = 4u;
	stack = enemy;
	rider = SPRITE_RAM + 0x1C80u;
	init_rider_spawn(rider, p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_object_slot);
	rider = SPRITE_RAM + 0x1F80u;
	init_rider_spawn(rider, p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_object_slot);
	rider = SPRITE_RAM + 0x2280u;
	init_rider_spawn(rider, p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_object_slot);
	rider = SPRITE_RAM + 0x2580u;
	init_rider_spawn(rider, p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_object_slot);
	restored_enemy = stack;
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x3Fu);
	OBJECT(restored_enemy)->step++;
}

/* When the rider slot is in use, clears flags bit 7 on its six parts, sets its status and state 3,
   spawns its follow-up and boss groups, and places it at y 0x38 with x taken from a table by its kind
   and contact_mask bits 4-5 set to 1. */
void init_rider_spawn(uint32_t rider, uint32_t *p_sprite_index, uint32_t *p_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_object_slot)
{
	uint32_t ignored_8 = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;

	if (OBJECT(rider)->flags == 0u)
		return;
	OBJECT(rider)->flags &= 0x7Fu;
	OBJECT(rider + 0x80u)->flags &= 0x7Fu;
	OBJECT(rider + 0x100u)->flags &= 0x7Fu;
	OBJECT(rider + 0x180u)->flags &= 0x7Fu;
	OBJECT(rider + 0x200u)->flags &= 0x7Fu;
	OBJECT(rider + 0x280u)->flags &= 0x7Fu;
	OBJECT(rider)->status = 0x8100u;
	OBJECT(rider + 0x80u)->animations = (OBJECT(rider + 0x80u)->animations & 0xFF00FFFFu) | 0x40000u;
	horse_rider_spawn_followup_group(rider, &ignored, &ignored_2, &ignored_3, p_sprite_attributes, p_source_data, &ignored_4, &ignored_5);
	OBJECT(rider)->sub_step = 0u;
	OBJECT(rider)->state = 3u;
	OBJECT(rider)->counter = 0u;
	OBJECT(rider)->ride_state = 0u;
	count = 0x153u;
	probe_x_8_15 = 0x153u;
	spawn_rider_group_plain(rider, &count, p_count, &ignored_3, p_sprite_attributes, p_source_data, &ignored_6, &ignored_7, &ignored_4, &ignored_5);
	rider_group_spawn_facing_right(rider, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_source_data, &ignored_6, &ignored_7, p_object_slot, &ignored_5, &ignored_8);
	*p_sprite_index = IN_PAGE(*p_sprite_index, OBJECT(rider)->kind);
	*p_sprite_index = LINKED(*p_sprite_index, *p_sprite_index & 3u);
	*p_sprite_index = LINKED(*p_sprite_index, (uint16_t)(*p_sprite_index << 1));
	probe_x_8_15 = *p_sprite_index;
	nearby_player = rider_spawn_x_by_kind_ADDRESS;
	OBJECT(rider)->x = rider_spawn_x_by_kind[(uint16_t)*p_sprite_index / 2u];
	OBJECT(rider)->y = 0x38u;
	OBJECT(rider)->contact_mask &= 0xCFu;
	OBJECT(rider)->contact_mask |= 0x10u;
}

/* Stops the enemy at the edge and fills two tile RAM regions with alternating 0 and 0x31 byte patterns. */
void fill_tile_ram_pattern(uint32_t enemy)
{
	uint8_t tile_blank_byte = 0, tile_pattern_byte = 0;
	uint32_t second_tile_cursor = 0, tile_write_cursor = 0;
	uint32_t first_tile_copy = 0, second_tile_copy = 0;

	stop_enemy_at_edge(enemy);
	tile_blank_byte = 0u;
	tile_pattern_byte = 0x31u;
	tile_write_cursor = TILE_RAM + 0x2000u;
	second_tile_cursor = TILE_RAM + 0x1000u;
	do
	{
		io_write8(tile_write_cursor, tile_blank_byte);
		first_tile_copy = second_tile_cursor;
		second_tile_cursor++;
		io_write8(first_tile_copy, tile_blank_byte);
		tile_write_cursor++;
		io_write8(tile_write_cursor, tile_pattern_byte);
		second_tile_copy = second_tile_cursor;
		second_tile_cursor++;
		io_write8(second_tile_copy, tile_pattern_byte);
		tile_write_cursor++;
	} while (tile_write_cursor != TILE_RAM + 0x3000u);
	OBJECT(enemy)->step++;
	nearby_player = tile_write_cursor;
	script_arguments = second_tile_cursor;
	probe_y_0_15 = tile_pattern_byte;
}

/* Stops the enemy at the screen edge and clears all its velocities when it is moving up and its y is
   under 0x38. */
void stop_enemy_at_edge(uint32_t enemy)
{
	stop_enemy_at_screen_edge(enemy);
	if (OBJECT(enemy)->y_speed < 0 && OBJECT(enemy)->y < 0x38u)
		clear_object_velocities(enemy);
}

/* Keeps the enemy stopped at the edge, copies a palette record, spawns a wave from the enemy with its
   child script, then sets its countdown_byte to 0x60, clears the low byte of its countdown and advances
   its step. */
void spawn_wave_with_palette(uint32_t enemy, uint32_t *p_sub_state, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_pointer)
{
	uint32_t entity = 0, ignored = 0, ignored_2 = 0, record = 0, table_address = 0;

	stop_enemy_at_edge(enemy);
	record = palette_record_06f120_ADDRESS;
	copy_palette_from_record(record, p_speed_y, &ignored, p_wave_data_pointer);
	entity = enemy;
	table_address = child_script_02ae20_ADDRESS;
	spawn_wave_from_entity(entity, p_sub_state, p_spawn_data, p_speed_x, p_speed_y, p_speed_z, &ignored, &ignored_2, p_wave_data_pointer, &table_address);
	OBJECT(enemy)->countdown_byte = 0x60u;
	OBJECT(enemy)->step++;
	OBJECT(enemy)->countdown &= 0xFF00u;
}

/* Counts down the enemy's timer, stopping it at the edge, and on expiry plays a sound and resets the
   timer to either 0x68 or 0x48 depending on which tick it reached. */
void update_type_minus_77_timer(uint32_t enemy)
{
	uint8_t sound_byte = 0;
	uint8_t countdown_byte = 0;

	stop_enemy_at_edge(enemy);
	countdown_byte = OBJECT(enemy)->countdown_byte;
	OBJECT(enemy)->countdown_byte = countdown_byte - 1u;
	if (countdown_byte != 1u)
		return;
	OBJECT(enemy)->countdown = (OBJECT(enemy)->countdown & 0xFF00u) | ((uint8_t)OBJECT(enemy)->countdown + 1u & 0xFFu);
	if ((uint8_t)OBJECT(enemy)->countdown == 1u)
	{
		sound_byte = 0x37u;
		queue_or_play_sound(sound_byte, 0u);
		OBJECT(enemy)->countdown_byte = 0x68u;
		return;
	}
	sound_byte = 0x38u;
	queue_or_play_sound(sound_byte, 0u);
	OBJECT(enemy)->countdown_byte = 0x48u;
	OBJECT(enemy)->step++;
}

/* Stops the enemy at the screen edge, then when the rider's sub-object is inactive, runs the scroll
   phases for the group. */
void update_rider_group(uint32_t enemy, uint32_t *p_sprite_index, uint32_t *p_result_flags, uint32_t *p_scroll_base, uint32_t *p_x_speed, uint32_t *p_y_speed, uint32_t *p_speed_flags, uint32_t *p_extra_flags, uint32_t *p_handler_type)
{
	uint32_t rider_sub_object = 0;

	stop_enemy_at_edge(enemy);
	rider_sub_object = featured_object;
	nearby_player = rider_sub_object;
	if (OBJECT(rider_sub_object)->flags != 0u)
		return;
	render_rider_scroll(p_sprite_index, p_result_flags, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type);
	OBJECT(enemy)->step++;
}

/* Activates the rider's sub-objects, copies the palette from a record, sets the facing flags on all
   sprite layers, and activates four rider groups. */
void enable_rider_group(uint32_t enemy, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_fill_mask, uint32_t *p_source_data, uint32_t *p_first_entry)
{
	uint32_t ignored = 0, record = 0, shared_sprite = 0;

	OBJECT(enemy)->step++;
	OBJECT(enemy)->animation = 0xBu;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->y = 0x38u;
	record = palette_record_010d9e_ADDRESS;
	copy_palette_from_record(record, p_fill_mask, &ignored, p_first_entry);
	OBJECT(enemy)->flags |= 0x80u;
	OBJECT(enemy + 0x80u)->flags |= 0x80u;
	OBJECT(enemy + 0x100u)->flags |= 0x80u;
	OBJECT(enemy + 0x180u)->flags |= 0x80u;
	OBJECT(enemy + 0x200u)->flags |= 0x80u;
	OBJECT(enemy + 0x280u)->flags |= 0x80u;
	OBJECT(enemy + 0x300u)->flags |= 0x80u;
	OBJECT(enemy + 0x380u)->flags |= 0x80u;
	shared_sprite = shared_object;
	OBJECT(shared_sprite)->flags |= 0x80u;
	OBJECT(shared_sprite + 0x80u)->flags |= 0x80u;
	nearby_player = SPRITE_RAM + 0x1C80u;
	activate_rider_group(p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_first_entry);
	nearby_player = SPRITE_RAM + 0x1F80u;
	activate_rider_group(p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_first_entry);
	nearby_player = SPRITE_RAM + 0x2280u;
	activate_rider_group(p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_first_entry);
	nearby_player = SPRITE_RAM + 0x2580u;
	activate_rider_group(p_sprite_index, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_first_entry);
	screen_flash_hold = 0u;
	rider_wave_lock = 0u;
	boss_phase_armed = 1u;
	OBJECT(enemy)->delay_byte = 0x18u;
}
