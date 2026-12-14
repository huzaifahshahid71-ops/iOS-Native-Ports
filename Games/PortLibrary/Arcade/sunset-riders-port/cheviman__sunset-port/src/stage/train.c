/**
 *    Name:        stage/train.c
 *    Description: the train stage: its cars and parts
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Dispatches a train car object's state through its steps: init, scroll, clear flag, advance step, or
   clear state. */
void dispatch_train_car_state(uint16_t state_index, uint32_t object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table)
{
	switch (state_index)
	{
	case 8:
	case 16:
		advance_counter_on_flag(object);
		break;
	case 0:
		*p_tile_offset = init_train_car_object(object);
		break;
	case 4:
		drop_train_car_to_ground(object, p_map_base, p_tile_index, p_tile_offset, p_tile_line, p_scroll_offset, p_tile_data_table);
		break;
	case 12:
		clear_flag_and_advance_step(object);
		break;
	case 20:
		clear_flag_and_advance_step_alt(object);
		break;
	case 24:
		handle_train_car_step(object);
		break;
	case 28:
		clear_train_car_state();
		break;
	}
}

/* Starts the train car: loads its parts from the part records table, gives its three objects draw order
   4, animation 13, X 288 and Y 112 with their starting speeds, sets the second byte of shared_object's
   link to 1, makes it the featured_object and moves to the next state; returns the loader's result. */
uint32_t init_train_car_object(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0, shared_state_object = 0;

	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	data_pointer = part_records_0264ca_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 4u;
	OBJECT(object + 0x80u)->draw_order = 4u;
	OBJECT(object + 0x100u)->draw_order = 4u;
	OBJECT(object)->animation = 0xDu;
	OBJECT(object)->x = 0x120u;
	OBJECT(object)->y = 0x70u;
	OBJECT(object + 0x80u)->y = 0x70u;
	OBJECT(object)->x_speed = -0x100;
	OBJECT(object + 0x80u)->y_speed = -0x200;
	OBJECT(object + 0x100u)->y_speed = 0x500;
	OBJECT(object + 0x100u)->y_acceleration = -0x40;
	shared_state_object = shared_object;
	OBJECT(shared_state_object)->link = (OBJECT(shared_state_object)->link & 0xFFFF00FFu) | 0x100u;
	featured_object = object;
	OBJECT(object)->state++;
	nearby_player = shared_state_object;
	return parts_remaining;
}

/* Drops the train car: applies the third object's acceleration to its speed and Y (not below 0), moves
   the second object by its Y speed, rebuilds the car's Y from both and checks the map's tile line below;
   on touching the ground it settles the car's Y, stops its speed, sets draw_order 64 and animation 14,
   moves to the next state and plays sound command 0x4E. */
void drop_train_car_to_ground(uint32_t object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table)
{
	uint32_t carry = 0;
	uint8_t scroll_flags = 0, sound_byte = 0;
	uint32_t ground_probe_offset = 0, scroll_offset = 0;
	uint32_t combined_y_fixed = 0;

	OBJECT(object + 0x100u)->y_speed += OBJECT(object + 0x100u)->y_acceleration;
	OBJECT(object + 0x100u)->y += OBJECT(object + 0x100u)->y_speed;
	if ((int16_t)OBJECT(object + 0x100u)->y < 0)
		OBJECT(object + 0x100u)->y = 0u;
	combined_y_fixed = OBJECT(object + 0x80u)->y_fixed + ((uint32_t)OBJECT(object + 0x80u)->y_speed << 8);
	OBJECT(object + 0x80u)->y_fraction = combined_y_fixed;
	OBJECT(object + 0x80u)->y = combined_y_fixed >> 16;
	OBJECT(object)->y_fixed = ((uint32_t)(int16_t)OBJECT(object + 0x100u)->y << 8) + OBJECT(object + 0x80u)->y_fixed;
	scroll_offset = 0u;
	ground_probe_offset = 0xFFE7u;
	scroll_flags = 0u;
	fetch_scroll_line_map_layer(scroll_flags, object, p_map_base, p_tile_index, p_tile_offset, p_tile_line, &scroll_offset, &ground_probe_offset, p_tile_data_table, &carry);
	if (carry)
	{
		OBJECT(object)->y += ground_probe_offset;
		OBJECT(object)->y -= 8u;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->draw_order = 0x40u;
		OBJECT(object + 0x80u)->draw_order = 0x40u;
		OBJECT(object + 0x100u)->draw_order = 0x40u;
		OBJECT(object)->animation = 0xEu;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->state++;
		sound_byte = 0x4Eu;
		queue_or_play_sound(sound_byte, 0u);
	}
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
}

/* When the object's flag at offset 0x42 is set, clears bit 2 of the state flags at offsets 0x16 and
   0x96, resets the flag, and increments the step counter. */
void clear_flag_and_advance_step(uint32_t object)
{
	if ((uint8_t)(OBJECT(object)->link >> 8u) != 0u)
	{
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object)->link &= 0xFFFF00FFu;
		OBJECT(object)->state++;
	}
}

/* Unused: Empty function body with no operations. */
void empty_handler_before_train_flag_step_advance(void)
{
}

/* When the object's flag at offset 0x42 is set, clears bit 2 of the state flags at offsets 0x16 and
   0x96, resets the flag, and increments the step counter. */
void clear_flag_and_advance_step_alt(uint32_t object)
{
	if ((uint8_t)(OBJECT(object)->link >> 8u) != 0u)
	{
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object)->link &= 0xFFFF00FFu;
		OBJECT(object)->state++;
	}
}

/* Moves the object to the next state when the second byte of its link is not 0. */
void handle_train_car_step(uint32_t object)
{
	if ((uint8_t)(OBJECT(object)->link >> 8u) == 0u)
	{
		clear_train_car_state();
		return;
	}
	OBJECT(object)->state++;
	clear_train_car_state();
}

/* Empty function that does nothing. */
void clear_train_car_state(void)
{
}

/* Dispatches the train stage handler by index, initializing the wave, updating sprite RAM, flashing
   palettes, and loading palette data. */
void dispatch_train_stage_handler(uint16_t state_index, uint32_t train_object, uint32_t *p_wave_state, uint32_t *p_object_count, uint32_t *p_palette_offset, uint32_t *p_palette_result, uint32_t *p_palette_address)
{
	switch (state_index)
	{
	case 0:
		init_train_stage_wave(train_object, p_wave_state, p_object_count, p_palette_offset, p_palette_result, p_palette_address);
		return;
	case 4:
		update_object_and_sprite_ram(train_object, p_wave_state, p_palette_result, p_palette_address);
		return;
	case 8:
		*p_palette_result = flash_object_palette_on_timeout(*p_palette_result, train_object);
		return;
	case 12:
		update_train_flash_wave(train_object, p_wave_state, p_object_count, p_palette_offset, p_palette_result, p_palette_address);
		return;
	case 16:
		load_train_palette_data(train_object, p_wave_state, p_palette_offset, p_palette_result, p_palette_address);
		return;
	case 20:
		flush_sprites_and_clear_enemies(train_object, p_wave_state, p_palette_result, p_palette_address);
		return;
	}
}

/* Initialises a train stage object with sprite and animation data, loads its palette, then spawns the
   enemy wave entries for the stage. */
void init_train_stage_wave(uint32_t train_object, uint32_t *p_wave_state, uint32_t *p_object_count, uint32_t *p_palette_offset, uint32_t *p_result, uint32_t *p_palette_address)
{
	uint32_t data_pointer = 0, entity = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, source = 0, table_address = 0;

	featured_object = train_object;
	OBJECT(train_object)->scale = 0x28u;
	OBJECT(train_object)->wait = 2u;
	data_pointer = type_minus_98_parts_ADDRESS;
	load_object_data_from_table(train_object, p_object_count, &ignored, &data_pointer);
	OBJECT(train_object)->animations = common_type_minus_98_first_animation_ADDRESS;
	OBJECT(train_object)->draw_order = 0x40u;
	OBJECT(train_object)->animation = 0x12u;
	OBJECT(train_object)->x = 0xB0u;
	OBJECT(train_object)->y = 0x60u;
	OBJECT(train_object)->x_speed = 0x6A;
	OBJECT(train_object)->y_speed = 0x2D;
	OBJECT(train_object)->countdown = 0x10Eu;
	source = fade_06f1a6_ADDRESS;
	start_palette_fade_from_records(source, p_wave_state, p_palette_offset, p_result, p_palette_address);
	entity = train_object;
	table_address = child_script_026fe2_ADDRESS;
	spawn_wave_from_entity(entity, &ignored_2, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address);
	entity = train_object;
	table_address = train_stage_child_type_minus_99_x_minus_32_y_32_ADDRESS;
	spawn_wave_from_entity(entity, &ignored_2, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address);
	entity = train_object;
	table_address = train_stage_child_type_minus_99_x_0_y_0_ADDRESS;
	spawn_wave_from_entity(entity, &ignored_2, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address);
	entity = train_object;
	table_address = train_stage_child_type_minus_99_x_16_y_minus_48_ADDRESS;
	spawn_wave_from_entity(entity, &ignored_2, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address);
	entity = train_object;
	table_address = train_stage_child_type_minus_99_x_minus_24_y_48_ADDRESS;
	spawn_wave_from_entity(entity, &ignored_2, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address);
	entity = train_object;
	table_address = train_stage_child_type_minus_99_x_minus_40_y_0_ADDRESS;
	spawn_wave_from_entity(entity, &ignored_2, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address);
	entity = train_object;
	table_address = train_stage_child_type_minus_99_x_16_y_48_ADDRESS;
	spawn_wave_from_entity(entity, &ignored_2, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address);
	entity = train_object;
	table_address = train_stage_child_type_minus_99_x_32_y_minus_16_ADDRESS;
	spawn_wave_from_entity(entity, &ignored_2, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address);
	entity = train_object;
	table_address = train_stage_child_type_minus_99_x_48_y_16_ADDRESS;
	spawn_wave_from_entity(entity, &ignored_2, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address);
	entity = train_object;
	table_address = train_stage_child_type_minus_99_x_minus_24_y_minus_16_ADDRESS;
	spawn_wave_from_entity(entity, &ignored_2, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address);
	entity = train_object;
	table_address = train_stage_child_type_minus_99_x_minus_32_y_minus_40_ADDRESS;
	spawn_wave_from_entity(entity, &ignored_2, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address);
	entity = train_object;
	table_address = train_stage_child_type_minus_99_x_40_y_minus_32_ADDRESS;
	spawn_wave_from_entity(entity, &ignored_2, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address);
	entity = train_object;
	table_address = train_stage_child_type_minus_99_x_24_y_24_ADDRESS;
	spawn_wave_from_entity(entity, &ignored_2, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address);
	entity = train_object;
	table_address = train_stage_child_type_minus_99_x_minus_16_y_16_ADDRESS;
	spawn_wave_from_entity(entity, &ignored_2, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, &ignored_4, &table_address);
	entity = train_object;
	table_address = train_stage_child_type_minus_99_x_24_y_0_ADDRESS;
	spawn_wave_from_entity(entity, &ignored_2, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored, &ignored_3, p_palette_address, &table_address);
	OBJECT(train_object)->state++;
}

/* Shrinks the object's scale step by step, counts its countdown down, copies the sprite RAM buffer into
   video RAM and moves to the next state when the copy is complete. */
void update_object_and_sprite_ram(uint32_t object, uint32_t *p_count, uint32_t *p_packed_nybbles, uint32_t *p_next_write_ptr)
{
	uint32_t update_complete = 0;

	shrink_object_scale_over_time(object);
	OBJECT(object)->countdown--;
	step_palette_fade(p_count, p_packed_nybbles, p_next_write_ptr, &update_complete);
	if (update_complete)
		OBJECT(object)->state++;
}

/* Shrinks the object's scale, counts its countdown down and, when it reaches 1, sets the top byte of its
   link to 1, clears the low byte of the countdown, moves to the next state, sets the layer priority
   values and starts the palette flash. */
uint32_t flash_object_palette_on_timeout(uint32_t colour, uint32_t object)
{
	uint32_t ignored = 0;
	uint16_t countdown = 0;

	shrink_object_scale_over_time(object);
	countdown = OBJECT(object)->countdown;
	OBJECT(object)->countdown = countdown - 1u;
	if (countdown == 1u)
	{
		OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFFu) | 0x1000000u;
		OBJECT(object)->countdown &= 0xFF00u;
		OBJECT(object)->state++;
		io_write8(PRIORITY_5C0713, 0x3Cu);
		io_write8(PRIORITY_5C0715, 0x36u);
		flash_palette_colour(object, &colour, &ignored);
	}
	return colour;
}

/* Every two frames lowers the object's scale by one and sets bit 0 of its animation_flags, until the
   scale reaches 32. */
void shrink_object_scale_over_time(uint32_t object)
{
	uint8_t wait = 0;

	if (OBJECT(object)->scale != 0x20u)
	{
		wait = OBJECT(object)->wait;
		OBJECT(object)->wait = wait - 1u;
		if (wait == 1u)
		{
			OBJECT(object)->scale--;
			OBJECT(object)->animation_flags |= 1u;
			OBJECT(object)->wait = 2u;
		}
	}
}

/* Counts down the object's byte timer; when it reaches zero it triggers the palette flash, otherwise
   keeps the carry flag set for the next call. */
void flash_object_byte_timer(uint32_t object, uint32_t *p_colour, uint32_t *p_carry)
{
	uint8_t countdown_byte = 0;

	countdown_byte = OBJECT(object)->countdown_byte;
	OBJECT(object)->countdown_byte = countdown_byte - 1u;
	if (countdown_byte != 1u)
		*p_carry = 1u;
	else
		flash_palette_colour(object, p_colour, p_carry);
}

/* Fills 1024 bytes of palette RAM from offset 0xC00 with one colour taken from a four-entry table
   indexed by the object's countdown byte, then steps that index; after the fourth colour it restores the
   layer priority values and returns carry 0, otherwise it sets countdown_byte to 2 and returns carry 1. */
void flash_palette_colour(uint32_t object, uint32_t *p_colour, uint32_t *p_carry)
{
	uint16_t count = 0;
	uint32_t colour_source = 0, palette_write_cursor = 0;
	uint16_t palette_count = 0;

	colour_source = palette_flash_colour_entries_ADDRESS;
	*p_colour = palette_flash_colour_entries[(uint8_t)OBJECT(object)->countdown];
	palette_write_cursor = PALETTE_RAM + 0xC00u;
	count = 0x1Fu;
	do
	{
		io_write32(palette_write_cursor, *p_colour);
		palette_write_cursor += 4u;
		io_write32(palette_write_cursor, *p_colour);
		palette_write_cursor += 4u;
		io_write32(palette_write_cursor, *p_colour);
		palette_write_cursor += 4u;
		io_write32(palette_write_cursor, *p_colour);
		palette_write_cursor += 4u;
		io_write32(palette_write_cursor, *p_colour);
		palette_write_cursor += 4u;
		io_write32(palette_write_cursor, *p_colour);
		palette_write_cursor += 4u;
		io_write32(palette_write_cursor, *p_colour);
		palette_write_cursor += 4u;
		io_write32(palette_write_cursor, *p_colour);
		palette_count = count - 1u;
		count = palette_count;
		palette_write_cursor += 4u;
	} while (palette_count != 0xFFFFu);
	OBJECT(object)->countdown = (OBJECT(object)->countdown & 0xFF00u) | ((uint8_t)OBJECT(object)->countdown + 1u & 0xFFu);
	if ((uint8_t)OBJECT(object)->countdown == 4u)
	{
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x3Fu);
		*p_carry = 0u;
		nearby_player = colour_source;
		fetch_x_offset_0_7 = *p_colour;
		fetch_x_offset_16_31 = *p_colour;
		return;
	}
	OBJECT(object)->countdown_byte = 2u;
	*p_carry = 1u;
	nearby_player = colour_source;
	fetch_x_offset_0_7 = *p_colour;
	fetch_x_offset_16_31 = *p_colour;
}

/* Steps the palette flash and, once it has finished, clears bit 2 of the object's animation_flags,
   spawns a second set of 19 enemies, sets the countdown to 144 and moves to the next state. */
void update_train_flash_wave(uint32_t train_object, uint32_t *p_wave_state, uint32_t *p_object_count, uint32_t *p_palette_offset, uint32_t *p_result, uint32_t *p_palette_address)
{
	uint32_t carry = 0;
	uint32_t entity = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, table_address = 0;

	flash_object_byte_timer(train_object, p_result, &carry);
	if (carry == 0u)
	{
		OBJECT(train_object)->animation_flags &= ~4u;
		entity = train_object;
		table_address = child_script_02724c_ADDRESS;
		spawn_wave_from_entity(entity, &ignored, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address);
		entity = train_object;
		table_address = train_flash_child_type_minus_108_x_minus_32_y_32_ADDRESS;
		spawn_wave_from_entity(entity, &ignored, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address);
		entity = train_object;
		table_address = train_flash_child_type_minus_108_x_minus_16_y_8_ADDRESS;
		spawn_wave_from_entity(entity, &ignored, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address);
		entity = train_object;
		table_address = train_flash_child_type_minus_108_x_minus_32_y_minus_8_ADDRESS;
		spawn_wave_from_entity(entity, &ignored, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address);
		entity = train_object;
		table_address = train_flash_child_type_minus_108_x_minus_48_y_24_ADDRESS;
		spawn_wave_from_entity(entity, &ignored, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address);
		entity = train_object;
		table_address = train_flash_child_type_minus_108_x_minus_8_y_minus_16_ADDRESS;
		spawn_wave_from_entity(entity, &ignored, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address);
		entity = train_object;
		table_address = train_flash_child_type_minus_108_x_0_y_0_ADDRESS;
		spawn_wave_from_entity(entity, &ignored, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address);
		entity = train_object;
		table_address = train_flash_child_type_minus_108_x_minus_24_y_minus_24_ADDRESS;
		spawn_wave_from_entity(entity, &ignored, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address);
		entity = train_object;
		table_address = train_flash_child_type_minus_108_x_0_y_minus_32_ADDRESS;
		spawn_wave_from_entity(entity, &ignored, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address);
		entity = train_object;
		table_address = train_flash_child_type_minus_108_x_minus_40_y_8_ADDRESS;
		spawn_wave_from_entity(entity, &ignored, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address);
		entity = train_object;
		table_address = train_flash_child_type_minus_108_x_minus_40_y_minus_40_ADDRESS;
		spawn_wave_from_entity(entity, &ignored, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address);
		entity = train_object;
		table_address = train_flash_child_type_minus_100_ADDRESS;
		spawn_wave_from_entity(entity, &ignored, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address);
		entity = train_object;
		table_address = train_flash_child_type_minus_101_ADDRESS;
		spawn_wave_from_entity(entity, &ignored, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address);
		entity = train_object;
		table_address = train_wave_type_minus_102_step_ADDRESS;
		spawn_wave_from_entity(entity, &ignored, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address);
		entity = train_object;
		table_address = train_wave_type_minus_103_step_ADDRESS;
		spawn_wave_from_entity(entity, &ignored, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address);
		entity = train_object;
		table_address = train_wave_type_minus_104_step_ADDRESS;
		spawn_wave_from_entity(entity, &ignored, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address);
		entity = train_object;
		table_address = train_wave_type_minus_105_step_ADDRESS;
		spawn_wave_from_entity(entity, &ignored, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address);
		entity = train_object;
		table_address = train_wave_type_minus_106_step_ADDRESS;
		spawn_wave_from_entity(entity, &ignored, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, &ignored_4, &table_address);
		entity = train_object;
		table_address = train_wave_type_minus_107_step_ADDRESS;
		spawn_wave_from_entity(entity, &ignored, p_wave_state, p_object_count, p_palette_offset, p_result, &ignored_2, &ignored_3, p_palette_address, &table_address);
		OBJECT(train_object)->countdown = 0x90u;
		OBJECT(train_object)->state++;
	}
}

/* Counts the train car's countdown down and, when it reaches 1, decompresses a set of palette records
   into palette RAM and moves to the next state. */
void load_train_palette_data(uint32_t train_car, uint32_t *p_count, uint32_t *p_palette_offset, uint32_t *p_result, uint32_t *p_palette_ram_address)
{
	uint32_t source = 0;
	uint16_t countdown = 0;

	countdown = OBJECT(train_car)->countdown;
	OBJECT(train_car)->countdown = countdown - 1u;
	if (countdown == 1u)
	{
		source = fade_06f1c2_ADDRESS;
		start_palette_fade_from_records(source, p_count, p_palette_offset, p_result, p_palette_ram_address);
		OBJECT(train_car)->state++;
	}
}

/* Flushes pending sprite RAM words; when the buffer is fully written it clears the enemy slot table at
   the given base address. */
void flush_sprites_and_clear_enemies(uint32_t table_base, uint32_t *p_packed_count, uint32_t *p_packed_nybbles, uint32_t *p_next_write_ptr)
{
	uint32_t update_complete = 0;

	step_palette_fade(p_packed_count, p_packed_nybbles, p_next_write_ptr, &update_complete);
	if (update_complete)
		clear_enemy_slot_table(table_base);
}

/* Runs the train part's state machine, dispatching to init, tick, or group setup based on the state. */
void run_train_part_state(uint16_t state, uint32_t train_object, uint32_t *p_object_count, uint32_t *p_spacing, uint32_t *p_offset)
{
	switch (state)
	{
	case 0:
		init_train_part_object(train_object, p_object_count, p_spacing, p_offset);
		break;
	case 4:
		tick_object_and_clear_if_flagged(train_object);
		break;
	case 8:
		setup_train_car_group(train_object, p_spacing, p_offset);
		break;
	}
}

/* Loads the train part's data from the part records table, sets its animation set, draw order 64,
   animation 19 and X speed -64, moves it to the next state and randomises the spacing of the car group. */
void init_train_part_object(uint32_t train_object, uint32_t *p_object_count, uint32_t *p_spacing, uint32_t *p_offset)
{
	uint32_t data_pointer = 0, ignored = 0;

	data_pointer = common_parts_type_minus_98_ADDRESS;
	load_object_data_from_table(train_object, p_object_count, &ignored, &data_pointer);
	OBJECT(train_object)->animations = common_type_minus_98_first_animation_ADDRESS;
	OBJECT(train_object)->draw_order = 0x40u;
	OBJECT(train_object)->animation = 0x13u;
	OBJECT(train_object)->x_speed = -0x40;
	OBJECT(train_object)->state++;
	randomise_train_group_spacing(train_object, p_spacing, p_offset);
}

/* Randomises the spacing between train car groups and stores the result on the train car. */
void randomise_train_group_spacing(uint32_t train_car, uint32_t *p_spacing, uint32_t *p_offset)
{
	uint16_t car_group_offset = 0;
	uint32_t action_time_byte = 0;

	fetch_x_offset_0_7 = 0x30u;
	action_time_byte = 0x58u;
	car_group_offset = 0x30u;
	randomise_group_spacing(car_group_offset, p_spacing, &action_time_byte);
	OBJECT(train_car)->action_time_byte = action_time_byte;
	*p_offset = (*p_offset & 0xFFFF0000u) | car_group_offset;
}

/* Counts down the object's action timer and, when it runs out, clears bit 2 of its animation_flags and
   moves to the next state; then clears the enemy slot table if the byte at offset 0x40 of the featured
   object is set. */
void tick_object_and_clear_if_flagged(uint32_t object)
{
	uint32_t stage_flag_base = 0;
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(object)->action_time_byte;
	OBJECT(object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
	{
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object)->state++;
	}
	stage_flag_base = featured_object;
	nearby_player = stage_flag_base;
	if ((uint8_t)(OBJECT(stage_flag_base)->link >> 24u) != 0u)
		clear_enemy_slot_table(object);
}

/* When bit 2 of the object's animation_flags is set, steps it back one state and randomises the spacing
   of the car group again; then clears the enemy slot table if the byte at offset 0x40 of the featured
   object is set. */
void setup_train_car_group(uint32_t train_car, uint32_t *p_spacing, uint32_t *p_offset)
{
	uint32_t stage_flag_base = 0;

	if ((OBJECT(train_car)->animation_flags & 4u) != 0u)
	{
		OBJECT(train_car)->state--;
		randomise_train_group_spacing(train_car, p_spacing, p_offset);
	}
	stage_flag_base = featured_object;
	nearby_player = stage_flag_base;
	if ((uint8_t)(OBJECT(stage_flag_base)->link >> 24u) != 0u)
		clear_enemy_slot_table(train_car);
}

/* Runs the train car's state machine, dispatching to setup, tick, or respawn based on the state. */
void run_train_car_state(uint16_t state, uint32_t train_car, uint32_t *p_object, uint32_t *p_spacing, uint32_t *p_offset)
{
	switch (state)
	{
	case 0:
		setup_train_car_object(train_car, p_object, p_spacing, p_offset);
		break;
	case 4:
		tick_boss_part_timer(train_car);
		break;
	case 8:
		respawn_train_car(train_car, p_spacing, p_offset);
		break;
	}
}

/* Spawns a train object for type zero or initialises the boss for type four. */
uint32_t spawn_train_dispatch_object(uint32_t result, uint16_t type, uint32_t object)
{
	switch (type)
	{
	case 0:
		return spawn_train_object(object);
	case 4:
		init_boss_object(object);
		return result;
	}
	unreachable();
}

/* Spawns an explosion effect for type zero or initialises the boss for type four. */
uint32_t spawn_explosion_dispatch_object(uint32_t result, uint16_t type, uint32_t object)
{
	switch (type)
	{
	case 0:
		return spawn_explosion_effect(object);
	case 4:
		init_boss_object(object);
		return result;
	}
	unreachable();
}

/* Spawns a dust puff effect for type zero or initialises the boss for type four. */
uint32_t spawn_dust_dispatch_object(uint32_t result, uint16_t type, uint32_t object)
{
	switch (type)
	{
	case 0:
		return spawn_dust_puff_effect(object);
	case 4:
		init_boss_object(object);
		return result;
	}
	unreachable();
}

/* Spawns a smoke puff effect for type zero or initialises the boss for type four. */
uint32_t spawn_smoke_dispatch_object(uint32_t result, uint16_t type, uint32_t object)
{
	switch (type)
	{
	case 0:
		return spawn_smoke_puff_effect(object);
	case 4:
		init_boss_object(object);
		return result;
	}
	unreachable();
}

/* Spawns a small spark effect for type zero or initialises the boss for type four. */
uint32_t spawn_spark_dispatch_object(uint32_t result, uint16_t type, uint32_t object)
{
	switch (type)
	{
	case 0:
		return spawn_small_spark_effect(object);
	case 4:
		init_boss_object(object);
		return result;
	}
	unreachable();
}

/* Spawns an alternate explosion effect or initialises the boss object depending on the phase. */
uint32_t boss_part_spawn_or_init(uint32_t saved_value, uint16_t state, uint32_t object)
{
	switch (state)
	{
	case 0:
		return spawn_explosion_effect_alt(object);
	case 4:
		init_boss_object(object);
		return saved_value;
	}
	unreachable();
}

/* Spawns a small smoke effect or initialises the boss object depending on the phase. */
uint32_t boss_part_smoke_or_init(uint32_t saved_value, uint16_t state, uint32_t object)
{
	switch (state)
	{
	case 0:
		return spawn_small_smoke_effect(object);
	case 4:
		init_boss_object(object);
		return saved_value;
	}
	unreachable();
}

/* Spawns a boss part at the screen origin or initialises the boss object depending on the phase. */
uint32_t boss_part_origin_or_init(uint32_t saved_value, uint16_t state, uint32_t object)
{
	switch (state)
	{
	case 0:
		return spawn_boss_at_origin(object);
	case 4:
		init_boss_object(object);
		return saved_value;
	}
	unreachable();
}

/* Randomises the car group spacing, then starts the object as a train car with animation 25 and speed
   (-64, 0) through load_object_from_table, returning the spacing and offset. */
void setup_train_car_object(uint32_t train_car, uint32_t *p_object, uint32_t *p_spacing, uint32_t *p_offset)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	randomise_train_group_spacing(train_car, p_spacing, p_offset);
	direction = 0x19u;
	probe_y_0_15 = 0xFFC0u;
	second_probe_x_0_15 = 0u;
	x_position = 0xFFC0u;
	y_position = 0u;
	*p_object = load_object_from_table(direction, x_position, y_position, train_car);
}

/* Sets the object's scale to 32 and starts it with animation 20 and speed (-128, 32) through
   load_object_from_table. */
uint32_t spawn_train_object(uint32_t train_car)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	direction = 0x14u;
	probe_y_0_15 = 0xFF80u;
	second_probe_x_0_15 = 0x20u;
	OBJECT(train_car)->scale = 0x20u;
	x_position = 0xFF80u;
	y_position = 0x20u;
	return load_object_from_table(direction, x_position, y_position, train_car);
}

/* Sets the object's scale to 32 and starts it as the explosion piece with animation 21 and speed (-128,
   -48) through load_object_from_table. */
uint32_t spawn_explosion_effect(uint32_t object)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	direction = 0x15u;
	probe_y_0_15 = 0xFF80u;
	OBJECT(object)->scale = 0x20u;
	second_probe_x_0_15 = palettes_00ffd0_ADDRESS;
	x_position = 0xFF80u;
	y_position = 0xFFD0u;
	return load_object_from_table(direction, x_position, y_position, object);
}

/* Sets the object's scale to 32 and starts it as the dust puff with animation 22 and speed (-128, 0)
   through load_object_from_table. */
uint32_t spawn_dust_puff_effect(uint32_t object)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	direction = 0x16u;
	probe_y_0_15 = 0xFF80u;
	second_probe_x_0_15 = 0u;
	OBJECT(object)->scale = 0x20u;
	x_position = 0xFF80u;
	y_position = 0u;
	return load_object_from_table(direction, x_position, y_position, object);
}

/* Sets the object's scale to 32 and starts it as the smoke puff with animation 23 and speed (-128, -128)
   through load_object_from_table. */
uint32_t spawn_smoke_puff_effect(uint32_t object)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	direction = 0x17u;
	probe_y_0_15 = 0xFF80u;
	second_probe_x_0_15 = 0xFF80u;
	OBJECT(object)->scale = 0x20u;
	x_position = 0xFF80u;
	y_position = 0xFF80u;
	return load_object_from_table(direction, x_position, y_position, object);
}

/* Sets the object's scale to 32 and starts it as the small spark with animation 24 and speed (-128, 128)
   through load_object_from_table. */
uint32_t spawn_small_spark_effect(uint32_t object)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	direction = 0x18u;
	probe_y_0_15 = 0xFF80u;
	second_probe_x_0_15 = 0x80u;
	OBJECT(object)->scale = 0x20u;
	x_position = 0xFF80u;
	y_position = 0x80u;
	return load_object_from_table(direction, x_position, y_position, object);
}

/* Sets the object's scale to 40 and starts it as the alternate explosion piece with animation 21 and
   speed (-128, 0) through load_object_from_table. */
uint32_t spawn_explosion_effect_alt(uint32_t object)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	direction = 0x15u;
	probe_y_0_15 = 0xFF80u;
	second_probe_x_0_15 = 0u;
	OBJECT(object)->scale = 0x28u;
	x_position = 0xFF80u;
	y_position = 0u;
	return load_object_from_table(direction, x_position, y_position, object);
}

/* Sets the object's scale to 16 and starts it as the small smoke with animation 23 and speed (-128, 32)
   through load_object_from_table. */
uint32_t spawn_small_smoke_effect(uint32_t object)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	direction = 0x17u;
	probe_y_0_15 = 0xFF80u;
	second_probe_x_0_15 = 0x20u;
	OBJECT(object)->scale = 0x10u;
	x_position = 0xFF80u;
	y_position = 0x20u;
	return load_object_from_table(direction, x_position, y_position, object);
}

/* Sets the object's scale to 24 and starts it with animation 20 and speed (-128, 0) through
   load_object_from_table. */
uint32_t spawn_boss_at_origin(uint32_t object)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	direction = 0x14u;
	probe_y_0_15 = 0xFF80u;
	second_probe_x_0_15 = 0u;
	OBJECT(object)->scale = 0x18u;
	x_position = 0xFF80u;
	y_position = 0u;
	return load_object_from_table(direction, x_position, y_position, object);
}

/* Loads the object's data from the part records table, then sets its animation set, draw order 64,
   animation (the first argument) and X and Y speed (the next two arguments) and moves it to the next
   state; returns the loader's result. */
uint32_t load_object_from_table(uint8_t direction, uint16_t x_position, uint16_t y_position, uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	data_pointer = common_parts_type_minus_98_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->animations = common_type_minus_98_first_animation_ADDRESS;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->animation = direction;
	OBJECT(object)->x_speed = x_position;
	OBJECT(object)->y_speed = y_position;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Decrements the boss part's countdown timer, and when it expires clears a flag bit and advances the
   sub-state before reinitialising the boss. */
void tick_boss_part_timer(uint32_t object)
{
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(object)->action_time_byte;
	OBJECT(object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte != 1u)
	{
		init_boss_object(object);
		return;
	}
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object)->state++;
	init_boss_object(object);
}

/* When bit 2 of the car's animation_flags is set, steps it back one state and randomises the car group
   spacing again; in every case it then runs init_boss_object. */
void respawn_train_car(uint32_t train_car, uint32_t *p_spacing, uint32_t *p_offset)
{
	if ((OBJECT(train_car)->animation_flags & 4u) == 0u)
		init_boss_object(train_car);
	else
	{
		OBJECT(train_car)->state--;
		randomise_train_group_spacing(train_car, p_spacing, p_offset);
		init_boss_object(train_car);
	}
}

/* Checks the boss slot flag and clears the enemy slot table if the boss is not yet active. */
void init_boss_object(uint32_t table_base)
{
	uint32_t boss_state_base = 0;

	boss_state_base = featured_object;
	nearby_player = boss_state_base;
	if (OBJECT(boss_state_base)->flags == 0u)
		clear_enemy_slot_table(table_base);
}

/* Runs the upward-moving boss part's state machine, spawning it, ticking its timer, or updating its
   phase. */
void run_boss_part_up_state(uint16_t state, uint32_t boss_part, uint32_t *p_result, uint32_t *p_x_position, uint32_t *p_x_speed)
{
	switch (state)
	{
	case 0:
		*p_result = spawn_boss_part_upward(boss_part);
		return;
	case 4:
		update_boss_part_timer(boss_part);
		return;
	case 8:
		update_boss_part_phase(boss_part, p_result, p_x_position, p_x_speed);
		return;
	}
}

/* Runs the downward-moving boss part's state machine, spawning it, ticking its timer, or updating its
   phase. */
void run_boss_part_down_state(uint16_t state, uint32_t boss_part, uint32_t *p_result, uint32_t *p_x_position, uint32_t *p_x_speed)
{
	switch (state)
	{
	case 0:
		*p_result = spawn_boss_part_downward(boss_part);
		return;
	case 4:
		update_boss_part_timer(boss_part);
		return;
	case 8:
		update_boss_part_phase(boss_part, p_result, p_x_position, p_x_speed);
		return;
	}
}

/* Sets the object's X to 288, its delay_byte to 26 and the low byte of its countdown to 1, then spawns
   it through spawn_boss_part. */
uint32_t spawn_boss_part_upward(uint32_t object)
{
	OBJECT(object)->x = 0x120u;
	OBJECT(object)->delay_byte = 0x1Au;
	OBJECT(object)->countdown = (OBJECT(object)->countdown & 0xFF00u) | 0x1u;
	return spawn_boss_part(object);
}

/* Sets the object's X to 288, its delay_byte to 6 and clears the low byte of its countdown, then spawns
   it through spawn_boss_part. */
uint32_t spawn_boss_part_downward(uint32_t object)
{
	OBJECT(object)->x = 0x120u;
	OBJECT(object)->delay_byte = 6u;
	OBJECT(object)->countdown &= 0xFF00u;
	return spawn_boss_part(object);
}
