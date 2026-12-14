/**
 *    Name:        stage/maps.c
 *    Description: the stages' maps and the tiles they bring in
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Reads the wave's tile data from the source, decoding compressed rows into the tile data buffer and
   updating the source pointer. */
void load_wave_tile_data(uint32_t *p_tile_data, uint32_t *p_source_data)
{
	uint8_t row_index = 0;
	uint16_t count = 0, row_control_word = 0, row_header = 0;
	uint32_t end_pointer = 0, row_skip_count = 0, row_word = 0, tile_row_offset = 0, tile_slot = 0, wave_data_base = 0, wave_header = 0, wave_row_offset_table = 0;
	uint16_t rows_remaining = 0;

	row_header = stage_area;
	row_header = (uint8_t)(row_header << 2);
	wave_header = mem_read32(*p_source_data + row_header);
	wave_data_base = mem_read32(wave_header - 4u);
	script_arguments = mem_read32(wave_header);
	wave_header += 4u;
	count = (uint16_t)(mem_read16(wave_header) - 1u);
	tile_slot = 0x1052F0u;
	wave_row_offset_table = wave_header + 2u;
	*p_source_data = wave_data_base + (int16_t)mem_read16(wave_row_offset_table);
	wave_row_offset_table += 2u;
	for (;;)
	{
		tile_slot += 0x10u;
		if (tile_slot >= palette_load_step_ADDRESS)
			break;
		if (mem_read8(tile_slot + 1u) != 0u)
			continue;
		row_word = mem_read8(*p_source_data);
		row_word = (uint8_t)(row_word << 2);
		*p_tile_data = tile_row_base_offsets[row_word / 4u];
		(*p_source_data)++;
		row_skip_count = mem_read8(*p_source_data);
		tile_row_offset = row_skip_count;
		row_skip_count = row_skip_count & 0xFu;
		row_skip_count = (uint8_t)(row_skip_count << 3);
		tile_row_offset = tile_row_offset & 0xF0u;
		tile_row_offset = (uint16_t)(tile_row_offset << 5);
		*p_tile_data = *p_tile_data + row_skip_count + tile_row_offset;
		(*p_source_data)++;
		for (;;)
		{
			row_control_word = mem_read16(*p_source_data);
			*p_source_data += 2u;
			if ((row_control_word & 0x8000u) == 0u)
				break;
			*p_source_data = mem_read32(*p_source_data);
		}
		mem_write16(tile_slot, row_control_word & 0xFFu);
		row_index = mem_read16(*p_source_data);
		*p_source_data += 2u;
		mem_write32(tile_slot + 2u, *p_source_data);
		mem_write32(tile_slot + 6u, *p_tile_data);
		mem_write32(tile_slot + 8u, script_arguments);
		read_compressed_tile_row(row_index, tile_slot, &end_pointer, p_tile_data);
		script_arguments = end_pointer;
		rows_remaining = count - 1u;
		count = rows_remaining;
		if (rows_remaining == 0xFFFFu)
			break;
		*p_source_data = wave_data_base + (int16_t)mem_read16(wave_row_offset_table);
		wave_row_offset_table += 2u;
	}
	nearby_player = wave_data_base;
	stage_script_place = wave_row_offset_table;
	tile_ram_cursor = tile_slot;
	probe_x_0_7 = count;
	probe_x_8_15 = count;
}

/* Copies one 32-byte tile image, selected by the row index from the slot's graphics data, into the
   destination as four runs of 8 bytes spaced 0x80 apart, and hands back the source and destination end
   pointers. */
void read_compressed_tile_row(uint8_t row_index, uint32_t table_base, uint32_t *p_end_pointer, uint32_t *p_destination)
{
	uint32_t count = 0;
	uint16_t loop_count = 0;
	uint32_t dest_address = 0, dest_address_1 = 0, dest_address_2 = 0, dest_address_3 = 0, dest_address_4 = 0, dest_address_5 = 0, dest_address_6 = 0, dest_address_7 = 0;

	*p_end_pointer = mem_read32(table_base + 8u) + ((row_index & 0xFFu) << 5);
	count = 3u;
	do
	{
		dest_address = *p_destination;
		(*p_destination)++;
		mem_write8(dest_address, mem_read8(*p_end_pointer));
		(*p_end_pointer)++;
		dest_address_1 = *p_destination;
		(*p_destination)++;
		mem_write8(dest_address_1, mem_read8(*p_end_pointer));
		(*p_end_pointer)++;
		dest_address_2 = *p_destination;
		(*p_destination)++;
		mem_write8(dest_address_2, mem_read8(*p_end_pointer));
		(*p_end_pointer)++;
		dest_address_3 = *p_destination;
		(*p_destination)++;
		mem_write8(dest_address_3, mem_read8(*p_end_pointer));
		(*p_end_pointer)++;
		dest_address_4 = *p_destination;
		(*p_destination)++;
		mem_write8(dest_address_4, mem_read8(*p_end_pointer));
		(*p_end_pointer)++;
		dest_address_5 = *p_destination;
		(*p_destination)++;
		mem_write8(dest_address_5, mem_read8(*p_end_pointer));
		(*p_end_pointer)++;
		dest_address_6 = *p_destination;
		(*p_destination)++;
		mem_write8(dest_address_6, mem_read8(*p_end_pointer));
		(*p_end_pointer)++;
		dest_address_7 = *p_destination;
		mem_write8(dest_address_7, mem_read8(*p_end_pointer));
		*p_destination += 0x79u;
		loop_count = count - 1u;
		count = loop_count;
		(*p_end_pointer)++;
	} while (loop_count != 0xFFFFu);
	fetch_x_offset_0_7 = count;
	fetch_x_offset_16_31 = count;
}

/* Updates the wave display by iterating through 80 tile slots, decoding compressed tile data and
   managing animation state for each slot. */
void update_wave_tile_display(uint32_t *p_tile_data, uint32_t *p_source_data)
{
	uint8_t row_index = 0, tile_flags = 0;
	uint16_t count = 0;
	uint32_t end_pointer = 0, tile_slot_address = 0;
	uint8_t tile_countdown = 0;
	uint16_t slot_remaining = 0;

	tile_slot_bits = 0u;
	tile_slot_address = TILE_SLOT_ADDRESS(0);
	count = 0x4Fu;
	do
	{
		if (TILE_SLOT(tile_slot_address)->countdown != 0u)
		{
			tile_countdown = TILE_SLOT(tile_slot_address)->countdown;
			TILE_SLOT(tile_slot_address)->countdown = tile_countdown - 1u;
			if (tile_countdown == 1u)
			{
				*p_source_data = TILE_SLOT(tile_slot_address)->step_pointer;
				*p_tile_data = TILE_SLOT(tile_slot_address)->tile_pointer;
				for (;;)
				{
					tile_flags = mem_read8(*p_source_data);
					probe_tile_kind_0_15 = tile_flags;
					tile_slot_bits |= tile_flags & 0xFu;
					if ((tile_flags & 0x80u) != 0u)
					{
						TILE_SLOT(tile_slot_address)->countdown = 0u;
						break;
					}
					if ((tile_flags & 0x40u) != 0u)
					{
						*p_source_data = mem_read32(*p_source_data + 2u);
						continue;
					}
					if ((tile_flags & 0x20u) != 0u)
						break;
					if ((tile_flags & 0x10u) != 0u)
						TILE_SLOT(tile_slot_address)->flags ^= 0x10u;
					TILE_SLOT(tile_slot_address)->countdown = mem_read8(*p_source_data + 1u);
					row_index = mem_read16(*p_source_data + 2u);
					read_compressed_tile_row(row_index, tile_slot_address, &end_pointer, p_tile_data);
					script_arguments = end_pointer;
					if ((TILE_SLOT(tile_slot_address)->flags & 0x10u) != 0u)
						*p_source_data -= 4u;
					else
						*p_source_data += 4u;
					TILE_SLOT(tile_slot_address)->step_pointer = *p_source_data;
					break;
				}
			}
		}
		tile_slot_address += 0x10u;
		slot_remaining = count - 1u;
		count = slot_remaining;
	} while (slot_remaining != 0xFFFFu);
	tile_ram_cursor = tile_slot_address;
	probe_tile_number_8_15 = count;
}

/* Parses a map block command from the stream, plays an optional sound, loads the metatile block, and
   advances the stream pointer. */
void parse_map_block_command(uint32_t *p_map_block_result, uint32_t *p_record_base, uint32_t *p_command_stream)
{
	uint8_t sound_byte = 0;
	uint16_t command_word = 0;
	uint32_t command_delay_address = 0, command_record_pointer = 0, record_pointer = 0;
	uint32_t stack = 0, saved_stream_or_record_base = 0, saved_command_delay_address = 0;

	command_delay_address = map_command_delay_ADDRESS;
	*p_record_base = mem_read32(*p_command_stream - 4u);
	map_command_base = *p_record_base;
	for (;;)
	{
		command_word = mem_read16(*p_command_stream);
		*p_command_stream += 2u;
		if ((command_word & 0x8000u) == 0u)
			break;
		*p_command_stream = *p_record_base + (int16_t)mem_read16(*p_command_stream);
	}
	if ((command_word & 0x2000u) != 0u)
	{
		stack = command_word;
		sound_byte = mem_read16(*p_command_stream);
		saved_stream_or_record_base = *p_command_stream + 2u;
		queue_or_play_sound(sound_byte, *p_command_stream);
		*p_command_stream = saved_stream_or_record_base;
		command_word = stack;
	}
	map_command_delay = command_word & 0xFFu;
	saved_command_delay_address = command_delay_address;
	saved_stream_or_record_base = *p_record_base;
	stack = *p_command_stream;
	record_pointer = *p_record_base + (int16_t)mem_read16(*p_command_stream);
	*p_map_block_result = load_map_block_from_record(record_pointer);
	command_record_pointer = saved_command_delay_address;
	*p_record_base = saved_stream_or_record_base;
	*p_command_stream = stack + 2u;
	map_command_cursor = *p_command_stream;
	tile_ram_cursor = command_record_pointer;
}

/* Executes the next pending map block command, handling its optional sound, video effect, and metatile
   block load, then advances the command stream. */
void execute_next_map_command(void)
{
	uint8_t sound_byte = 0;
	uint16_t command_word = 0;
	uint32_t command_base = 0, command_record = 0, command_record_pointer = 0, command_stream_pointer = 0, next_command_pointer = 0, record_pointer = 0;
	uint32_t stack = 0, saved_command_record = 0;
	uint8_t delay_count = 0;
	uint32_t jump_target = 0;

	command_record = map_command_delay_ADDRESS;
	map_command_bits = 0u;
	if ((uint8_t)map_command_delay != 0u)
	{
		delay_count = (uint8_t)map_command_delay;
		AS8(map_command_delay) = delay_count - 1u;
		if (delay_count != 1u)
			return;
		command_stream_pointer = map_command_cursor;
		command_base = map_command_base;
		for (;;)
		{
			command_word = mem_read16(command_stream_pointer);
			map_command_bits |= (command_word >> 8) & 0xFu;
			command_stream_pointer += 2u;
			if ((command_word & 0x8000u) != 0u)
			{
				AS8(map_command_delay) = 0u;
				return;
			}
			if ((command_word & 0x4000u) == 0u)
				break;
			command_stream_pointer = command_base + (int16_t)mem_read16(command_stream_pointer);
		}
		if ((command_word & 0x2000u) != 0u)
		{
			sound_byte = mem_read16(command_stream_pointer);
			stack = command_stream_pointer + 2u;
			queue_or_play_sound(sound_byte, command_stream_pointer);
			command_stream_pointer = stack;
		}
		if ((command_word & 0x1000u) != 0u)
		{
			stack = command_stream_pointer + 4u;
			jump_target = mem_read32(command_stream_pointer);
			switch (jump_target)
			{
			case set_priority_layer_four_ADDRESS:
				set_priority_layer_four();
				break;
			case fill_palette_with_black_ADDRESS:
				command_record = fill_palette_with_black();
				break;
			case set_priority_layer_four_alt_ADDRESS:
				set_priority_layer_four_alt();
				break;
			case fill_palette_with_white_ADDRESS:
				command_record = fill_palette_with_white();
				break;
			case set_priority_layer_four_max_ADDRESS:
				set_priority_layer_four_max();
				break;
			}
			command_stream_pointer = stack;
		}
		mem_write8(command_record + 1u, command_word);
		saved_command_record = command_record;
		stack = command_stream_pointer;
		record_pointer = command_base + (int16_t)mem_read16(command_stream_pointer);
		load_map_block_from_record(record_pointer);
		command_record_pointer = saved_command_record;
		next_command_pointer = stack;
		if ((mem_read8(command_record_pointer) & 0x10u) != 0u)
			next_command_pointer -= 4u;
		else
			next_command_pointer += 2u;
		mem_write32(command_record_pointer + 6u, next_command_pointer);
	}
}
