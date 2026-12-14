/**
 *    Name:        system/test_mode.c
 *    Description: the test mode: the RAM and ROM checks, the inputs, the sounds, the screen tests and the settings
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* With carry set (the caller's EEPROM check failed) it clears the screen, draws the bad EEPROM text and
   loops forever. With carry clear it sends the sound board its start-up data in step with the frame and
   continues at the handler it selects, in practice eeprom_init_check_screen. */
void check_eeprom_and_display(uint32_t carry, uint32_t *p_command_byte, uint32_t *p_text_table, uint32_t *p_dispatch_target)
{
	uint8_t parameter_four = 0, parameter_three = 0, parameter_two = 0;
	uint16_t count = 0, score_high = 0, score_low = 0, score_mid = 0;
	uint32_t checksum_accumulator = 0, current_handler_address = 0, source_data = 0, wave_data_word = 0;
	uint8_t io_port_status = 0;
	uint16_t delay_counter = 0;

	while (carry == 0u)
	{
		*p_text_table = eeprom_init_check_screen_ADDRESS;
		current_handler_address = *p_text_table;
		unlock_eeprom();
		write_default_settings_to_eeprom();
		wait_for_eeprom_ready();
		checksum_accumulator = checksum_default_settings(checksum_accumulator);
		tile_ram_cursor = eeprom_checksum_written_ADDRESS;
		parameter_two = nearby_player & 0xFFu;
		parameter_three = script_arguments & 0xFFu;
		parameter_four = stage_script_place & 0xFFu;
		wave_data_word = write_eeprom_checksum(checksum_accumulator, wave_data_word, parameter_two, parameter_three, parameter_four);
		wait_for_eeprom_ready();
		*p_dispatch_target = eeprom_routine_return_to_caller_ADDRESS;
		lock_eeprom(p_command_byte, p_text_table, &carry);
		switch (current_handler_address)
		{
		case set_screen_flip_and_run_hardware_test_ADDRESS:
			set_screen_flip_and_run_hardware_test(wave_data_word, p_command_byte, p_text_table, p_dispatch_target);
			return;
		case check_eeprom_and_display_ADDRESS:
			continue;
		case eeprom_init_check_screen_ADDRESS:
			eeprom_init_check_screen(p_command_byte, p_text_table, p_dispatch_target);
			return;
		case show_power_on_check_results_ADDRESS:
			score_low = second_probe_x_0_15 & 0xFFFFu;
			wave_data_word = (wave_data_word & 0xFFFFu) | (test_page_high_word & ~0xFFFFu);
			score_mid = script_arguments & 0xFFFFu;
			score_high = tile_ram_cursor & 0xFFFFu;
			show_power_on_check_results(score_low, wave_data_word, score_mid, score_high, carry, p_command_byte, p_text_table, p_dispatch_target);
			return;
		case store_settings_status_and_enable_tile_interrupt_ADDRESS:
			store_settings_status_and_enable_tile_interrupt(wave_data_word, carry);
			return;
		}
	}
	clear_palette_and_tile_ram();
	source_data = eeprom_bad_text_ADDRESS;
	draw_text_records_until_end(source_data);
	for (;;)
	{
		count = 0x7FFFu;
		do
		{
			delay_counter = count - 1u;
			count = delay_counter;
		} while (delay_counter != 0xFFFFu);
		io_port_status = io_read8(IO_1C0401);
	}
}

/* Clears the screen and draws the EEPROM initialized text for a few seconds. If the test switch (bit 7
   of the board inputs) is already on it goes straight to start_hardware_test; otherwise it draws the
   test switch on text and waits until the switch comes on, then runs start_hardware_test. */
void eeprom_init_check_screen(uint32_t *p_command_byte, uint32_t *p_text_table, uint32_t *p_dispatch_target)
{
	uint32_t zero = 0;
	uint16_t count = 0, count_2 = 0;
	uint32_t source_data = 0;
	uint8_t dummy_read = 0, io_read_dummy = 0;
	uint16_t inner_loop_counter = 0, outer_loop_counter = 0, inner_wait_counter = 0;

	clear_palette_and_tile_ram();
	source_data = eeprom_initialized_text_ADDRESS;
	draw_text_records_until_end(source_data);
	count = 0x9Fu;
	do
	{
		count_2 = 0x7FFFu;
		do
		{
			inner_loop_counter = count_2 - 1u;
			count_2 = inner_loop_counter;
		} while (inner_loop_counter != 0xFFFFu);
		dummy_read = io_read8(IO_1C0401);
		outer_loop_counter = count - 1u;
		count = outer_loop_counter;
	} while (outer_loop_counter != 0xFFFFu);
	if ((io_read8(IO_1C0103) & 0x80u) != 0u)
	{
		start_hardware_test(p_command_byte, p_text_table, p_dispatch_target);
		return;
	}
	source_data = test_switch_on_text_ADDRESS;
	draw_text_records_until_end(source_data);
	for (;;)
	{
		count_2 = 0x7FFFu;
		probe_x_0_7 = count;
		probe_x_8_15 = count;
		probe_y_0_15 = 0x7FFFu;
		frame_wait_at(SSRIDERS_SWITCH_WAIT);
		zero = (io_read8(IO_1C0103) & 0x80u) == 0u;
		probe_x_0_7 = count;
		probe_x_8_15 = count;
		probe_y_0_15 = 0x7FFFu;
		take_interrupts();
		if (zero == 0u)
			break;
		do
		{
			inner_wait_counter = count_2 - 1u;
			count_2 = inner_wait_counter;
		} while (inner_wait_counter != 0xFFFFu);
		io_read_dummy = io_read8(IO_1C0401);
	}
	start_hardware_test(p_command_byte, p_text_table, p_dispatch_target);
}

/* Writes eight test screen palettes (the first from one table, the second from another, six copies of
   the first) at the start of the palette RAM, zeroes the rest of it, then fills the text layer of tile
   RAM with blank tiles. */
void clear_palette_and_tile_ram(void)
{
	uint16_t count = 0, count_2 = 0;
	uint32_t fill_cursor = 0, next_palette_source = 0, palette_source = 0, palette_zero_word = 0, ram_cursor = 0, repeated_palette_source = 0, tile_attribute_word = 0, tile_fill_word = 0, tile_ram_write_cursor = 0;
	uint8_t io_probe_result = 0;
	uint16_t first_palette_remaining = 0, second_palette_remaining = 0, inner_loop_remaining = 0, outer_palette_remaining = 0, palette_zero_remaining = 0, tile_loop_remaining = 0;
	uint32_t first_palette_address = 0, second_palette_address = 0, repeated_palette_address = 0;

	ram_cursor = 0x140000u;
	palette_source = test_text_white_palette_ADDRESS;
	count = 7u;
	do
	{
		first_palette_address = ram_cursor;
		ram_cursor += 4u;
		io_write32(first_palette_address, PALETTE_COLOUR_WORD_32(palette_source));
		first_palette_remaining = count - 1u;
		count = first_palette_remaining;
		palette_source += 4u;
	} while (first_palette_remaining != 0xFFFFu);
	next_palette_source = test_text_red_palette_ADDRESS;
	count = 7u;
	do
	{
		second_palette_address = ram_cursor;
		ram_cursor += 4u;
		io_write32(second_palette_address, PALETTE_COLOUR_WORD_32(next_palette_source));
		second_palette_remaining = count - 1u;
		count = second_palette_remaining;
		next_palette_source += 4u;
	} while (second_palette_remaining != 0xFFFFu);
	count_2 = 5u;
	do
	{
		repeated_palette_source = test_text_white_palette_ADDRESS;
		count = 7u;
		do
		{
			repeated_palette_address = ram_cursor;
			ram_cursor += 4u;
			io_write32(repeated_palette_address, DATA32(repeated_palette_source));
			inner_loop_remaining = count - 1u;
			count = inner_loop_remaining;
			repeated_palette_source += 4u;
		} while (inner_loop_remaining != 0xFFFFu);
		outer_palette_remaining = count_2 - 1u;
		count_2 = outer_palette_remaining;
	} while (outer_palette_remaining != 0xFFFFu);
	fill_cursor = PALETTE_RAM + 0x100u;
	count_2 = 0x3BFu;
	palette_zero_word = 0u;
	do
	{
		io_write32(fill_cursor, palette_zero_word);
		palette_zero_remaining = count_2 - 1u;
		count_2 = palette_zero_remaining;
		fill_cursor += 4u;
	} while (palette_zero_remaining != 0xFFFFu);
	io_probe_result = io_read8(IO_1C0401);
	tile_ram_write_cursor = TILE_RAM;
	tile_fill_word = 0x10101010u;
	tile_attribute_word = 0u;
	count_2 = 0x1FFu;
	do
	{
		io_write8(tile_ram_write_cursor, tile_attribute_word >> 24);
		io_write8(tile_ram_write_cursor + 2u, tile_attribute_word >> 16);
		io_write8(tile_ram_write_cursor + 4u, tile_attribute_word >> 8);
		io_write8(tile_ram_write_cursor + 6u, tile_attribute_word);
		io_write8(tile_ram_write_cursor + 1u, tile_fill_word >> 24);
		io_write8(tile_ram_write_cursor + 3u, tile_fill_word >> 16);
		io_write8(tile_ram_write_cursor + 5u, tile_fill_word >> 8);
		io_write8(tile_ram_write_cursor + 7u, tile_fill_word);
		tile_ram_write_cursor += 8u;
		tile_loop_remaining = count_2 - 1u;
		count_2 = tile_loop_remaining;
	} while (tile_loop_remaining != 0xFFFFu);
	fetch_x_offset_0_7 = tile_fill_word;
	fetch_x_offset_16_31 = tile_fill_word;
}

/* Draws a test screen text by number: takes entry count (its low seven bits) from the table of text
   record pointers and draws that record with draw_text_records_until_end. */
void draw_text_record_by_index(uint8_t count, uint32_t table)
{
	uint32_t source_data = 0;

	source_data = mem_read32(table + ((count & 0x7Fu) << 2));
	draw_text_records_until_end(source_data);
}

/* Draws text records into the text layer of tile RAM: each record gives a tile position and a palette,
   then characters stored as tile codes (the character minus the one for the digit 0), until a slash
   starts the next record or a question mark ends the text; the end position is left in tile_ram_cursor. */
void draw_text_records_until_end(uint32_t source_data)
{
	uint8_t text_record_palette = 0;
	uint16_t char_code = 0;
	uint32_t text_cursor = 0;

	for (;;)
	{
		text_cursor = 0x600000u + (int16_t)mem_read16(source_data);
		source_data += 2u;
		text_record_palette = (uint8_t)(mem_read16(source_data) << 5);
		source_data += 2u;
		for (;;)
		{
			char_code = mem_read8(source_data);
			source_data++;
			if (char_code == 0x3Fu)
			{
				tile_ram_cursor = text_cursor;
				probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | char_code;
				ground_distance_0_7 = text_record_palette;
				return;
			}
			if (char_code == 0x2Fu)
				break;
			char_code = (uint8_t)(char_code - 0x30u);
			probe_tile_kind_0_15 = char_code;
			io_write8(text_cursor, text_record_palette);
			text_cursor++;
			io_write8(text_cursor, char_code);
			text_cursor++;
		}
	}
}

/* Power-on check results screen: clears the screen, draws the ROM and RAM check text, then a bad text
   for each failed test bit in flags, and the four ROM sums as hex when one of the ROM checks failed.
   After a delay it goes on to run_display_setup if no test failed, otherwise it keeps the screen up
   forever. */
void show_power_on_check_results(uint16_t score_low, uint32_t flags, uint16_t score_mid, uint16_t score_high, uint32_t carry, uint32_t *p_out_d0, uint32_t *p_buffer, uint32_t *p_out_a6)
{
	uint16_t count = 0, count_2 = 0, count_3 = 0, first_rom_sum = 0, second_rom_sum = 0, value = 0;
	uint32_t cursor = 0, failure_bits_left = 0, source_data = 0, table = 0;
	uint8_t video_status = 0;
	uint16_t check_bits_remaining = 0, delay_counter = 0, outer_delay_remaining = 0;
	uint32_t failure_bits_before_shift = 0;

	if (carry)
		flags = flags | 1u;
	flags = flags << 1;
	first_rom_sum = score_low;
	second_rom_sum = score_high;
	clear_palette_and_tile_ram();
	source_data = rom_ram_check_ok_text_ADDRESS;
	draw_text_records_until_end(source_data);
	count = 0xEu;
	flags = flags >> 1;
	failure_bits_left = flags;
	do
	{
		failure_bits_before_shift = failure_bits_left;
		failure_bits_left = failure_bits_before_shift >> 1;
		if (failure_bits_before_shift & 1u)
		{
			table = rom_ram_check_bad_texts_ADDRESS;
			draw_text_record_by_index(count, table);
		}
		check_bits_remaining = count - 1u;
		count = check_bits_remaining;
	} while (check_bits_remaining != 0xFFFFu);
	if ((flags & 0x1Eu) != 0u)
	{
		cursor = rom_check_result_row_positions_ADDRESS;
		value = first_rom_sum;
		cursor = draw_hex_word(value, cursor);
		value = second_rom_sum;
		cursor = draw_hex_word(value, cursor);
		value = score_mid;
		cursor = draw_hex_word(value, cursor);
		value = stage_script_place & 0xFFFFu;
		draw_hex_word(value, cursor);
	}
	do
	{
		count_3 = 0x1Fu;
		do
		{
			count_2 = 0x7FFFu;
			do
			{
				delay_counter = count_2 - 1u;
				count_2 = delay_counter;
			} while (delay_counter != 0xFFFFu);
			video_status = io_read8(IO_1C0401);
			outer_delay_remaining = count_3 - 1u;
			count_3 = outer_delay_remaining;
		} while (outer_delay_remaining != 0xFFFFu);
	} while (flags != 0u);
	probe_x_0_7 = count_3;
	run_display_setup(p_out_d0, p_buffer, p_out_a6);
}

/* Unused: Calls the display setup function with dummy output pointers. */
void run_display_setup_discarding_its_results(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	run_display_setup(&ignored, &ignored_2, &ignored_3);
}

/* Hands over to init_game_and_run_display_loop, which sets the game's display up and then runs the job
   loop without returning. */
void run_display_setup(uint32_t *p_out_d0, uint32_t *p_buffer, uint32_t *p_out_a6)
{
	init_game_and_run_display_loop(p_out_d0, p_buffer, p_out_a6);
}

/* Memory test of page_count plus one pages of 4 KB from the given address: fills them with four patterns
   (zeros, alternating bits both ways, ones) and then an ascending byte ramp, reading each back after its
   fill; for every byte that differs it ORs the table's bit for that byte lane into the result mask,
   which first shifts left by two. */
void test_memory_pages(uint16_t page_count, uint32_t palette_ram, uint32_t colour_table, uint32_t *p_scratch_value, uint32_t *p_parity_mask)
{
	uint16_t count = 0, count_2 = 0, count_3 = 0;
	uint32_t a1 = 0, expected_pattern = 0, memory_cursor = 0, pattern_cursor = 0, ramp_check_pattern = 0, ramp_cursor = 0, ramp_pattern = 0, read_word = 0;
	uint8_t fill_page_wait = 0, verify_page_wait = 0, ramp_fill_page_wait = 0, ramp_verify_page_wait = 0;
	uint16_t fill_index_left = 0, fill_page_count_left = 0, verify_lane_left = 0, verify_index_left = 0, verify_page_count_left = 0, ramp_fill_index_left = 0, ramp_fill_page_count_left = 0, ramp_verify_lane_left = 0, ramp_verify_index_left = 0, ramp_verify_page_count_left = 0;

	*p_parity_mask = *p_parity_mask << 2;
	expected_pattern = 0u;
	for (;;)
	{
		memory_cursor = palette_ram;
		count = page_count;
		do
		{
			count_2 = 0x3FFu;
			do
			{
				mem_write32(memory_cursor, expected_pattern);
				fill_index_left = count_2 - 1u;
				count_2 = fill_index_left;
				memory_cursor += 4u;
			} while (fill_index_left != 0xFFFFu);
			fill_page_wait = io_read8(IO_1C0401);
			fill_page_count_left = count - 1u;
			count = fill_page_count_left;
		} while (fill_page_count_left != 0xFFFFu);
		pattern_cursor = palette_ram;
		count = page_count;
		do
		{
			count_2 = 0x3FFu;
			do
			{
				read_word = mem_read32(pattern_cursor);
				pattern_cursor += 4u;
				if (read_word != expected_pattern)
				{
					count_3 = 3u;
					do
					{
						if ((uint8_t)read_word != (uint8_t)expected_pattern)
							*p_parity_mask = *p_parity_mask | mem_read8(colour_table + (int16_t)count_3);
						read_word = m68k_shift(M68K_ROR, read_word, 8u, 0u, 32);
						verify_lane_left = count_3 - 1u;
						count_3 = verify_lane_left;
					} while (verify_lane_left != 0xFFFFu);
				}
				verify_index_left = count_2 - 1u;
				count_2 = verify_index_left;
			} while (verify_index_left != 0xFFFFu);
			verify_page_wait = io_read8(IO_1C0401);
			verify_page_count_left = count - 1u;
			count = verify_page_count_left;
		} while (verify_page_count_left != 0xFFFFu);
		if (expected_pattern == 0xFFFFFFFFu)
			break;
		expected_pattern += 0x55555555u;
	}
	ramp_pattern = RAMP_FIRST_LONG;
	ramp_cursor = palette_ram;
	count = page_count;
	do
	{
		count_2 = 0x3FFu;
		do
		{
			mem_write32(ramp_cursor, ramp_pattern);
			ramp_pattern += 0x4040404u;
			ramp_cursor += 4u;
			if ((uint16_t)ramp_pattern == 0x303u)
				ramp_pattern = RAMP_FIRST_LONG;
			ramp_fill_index_left = count_2 - 1u;
			count_2 = ramp_fill_index_left;
		} while (ramp_fill_index_left != 0xFFFFu);
		ramp_fill_page_wait = io_read8(IO_1C0401);
		ramp_fill_page_count_left = count - 1u;
		count = ramp_fill_page_count_left;
	} while (ramp_fill_page_count_left != 0xFFFFu);
	ramp_check_pattern = RAMP_FIRST_LONG;
	a1 = palette_ram;
	count = page_count;
	do
	{
		count_2 = 0x3FFu;
		do
		{
			*p_scratch_value = mem_read32(a1);
			a1 += 4u;
			if (*p_scratch_value != ramp_check_pattern)
			{
				count_3 = 3u;
				do
				{
					if ((uint8_t)*p_scratch_value != (uint8_t)ramp_check_pattern)
						*p_parity_mask = *p_parity_mask | mem_read8(colour_table + (int16_t)count_3);
					*p_scratch_value = m68k_shift(M68K_ROR, *p_scratch_value, 8u, 0u, 32);
					ramp_check_pattern = m68k_shift(M68K_ROR, ramp_check_pattern, 8u, 0u, 32);
					ramp_verify_lane_left = count_3 - 1u;
					count_3 = ramp_verify_lane_left;
				} while (ramp_verify_lane_left != 0xFFFFu);
			}
			ramp_check_pattern += 0x4040404u;
			if ((uint16_t)ramp_check_pattern == 0x303u)
				ramp_check_pattern = RAMP_FIRST_LONG;
			ramp_verify_index_left = count_2 - 1u;
			count_2 = ramp_verify_index_left;
		} while (ramp_verify_index_left != 0xFFFFu);
		ramp_verify_page_wait = io_read8(IO_1C0401);
		ramp_verify_page_count_left = count - 1u;
		count = ramp_verify_page_count_left;
	} while (ramp_verify_page_count_left != 0xFFFFu);
}

/* Shifts the shared result mask left by two bits and then runs test_tile_layer_pages, the tile RAM
   version of the memory test, on the first tile layer. */
void test_text_layer(uint16_t plane_count, uint32_t video_address, uint32_t checksum_table, uint32_t *p_accumulated_value, uint32_t *p_checksum_result)
{
	*p_checksum_result = *p_checksum_result << 2;
	test_tile_layer_pages(plane_count, video_address, checksum_table, p_accumulated_value, p_checksum_result);
}

/* Tile RAM test of page_count plus one pages of 4 KB from the given address, written and read back a
   byte at a time: four fill patterns and then an ascending byte ramp, ORing the table's bit for each
   differing byte lane into the result. */
void test_tile_layer_pages(uint16_t plane_count, uint32_t video_address, uint32_t checksum_table, uint32_t *p_accumulated_value, uint32_t *p_checksum_result)
{
	uint8_t checksum_result = (uint8_t)*p_checksum_result;
	uint16_t count = 0, count_2 = 0, count_3 = 0;
	uint32_t a1 = 0, ramp_check_pattern = 0, ramp_pattern = 0, ramp_video_cursor = 0, rolling_pattern = 0, video_cursor = 0, video_read_pointer = 0;
	uint8_t fill_page_port_read = 0, fill_verify_port_read = 0, rolling_port_read = 0, rolling_verify_port_read = 0;
	uint16_t inner_loop_remaining = 0, fill_pages_left = 0, fill_verify_byte_remaining = 0, fill_verify_inner_remaining = 0, fill_verify_pages_left = 0, rolling_inner_remaining = 0, rolling_pages_left = 0, rolling_verify_byte_remaining = 0, rolling_verify_inner_remaining = 0, rolling_verify_pages_left = 0;

	rolling_pattern = 0u;
	for (;;)
	{
		video_read_pointer = video_address;
		count = plane_count;
		do
		{
			count_2 = 0x3FFu;
			do
			{
				io_write8(video_read_pointer, rolling_pattern);
				video_read_pointer++;
				io_write8(video_read_pointer, rolling_pattern);
				video_read_pointer++;
				io_write8(video_read_pointer, rolling_pattern);
				video_read_pointer++;
				io_write8(video_read_pointer, rolling_pattern);
				inner_loop_remaining = count_2 - 1u;
				count_2 = inner_loop_remaining;
				video_read_pointer++;
			} while (inner_loop_remaining != 0xFFFFu);
			fill_page_port_read = io_read8(IO_1C0401);
			fill_pages_left = count - 1u;
			count = fill_pages_left;
		} while (fill_pages_left != 0xFFFFu);
		video_cursor = video_address;
		count = plane_count;
		do
		{
			count_2 = 0x3FFu;
			do
			{
				*p_accumulated_value = ((*p_accumulated_value & ~0xFFu) | io_read8(video_cursor)) << 8;
				video_cursor++;
				*p_accumulated_value = (*p_accumulated_value | io_read8(video_cursor)) << 8;
				video_cursor++;
				*p_accumulated_value = (*p_accumulated_value | io_read8(video_cursor)) << 8;
				video_cursor++;
				*p_accumulated_value |= io_read8(video_cursor);
				video_cursor++;
				if (*p_accumulated_value != rolling_pattern)
				{
					count_3 = 3u;
					do
					{
						if ((uint8_t)*p_accumulated_value != (uint8_t)rolling_pattern)
							checksum_result |= mem_read8(checksum_table + (int16_t)count_3);
						*p_accumulated_value = m68k_shift(M68K_ROR, *p_accumulated_value, 8u, 0u, 32);
						fill_verify_byte_remaining = count_3 - 1u;
						count_3 = fill_verify_byte_remaining;
					} while (fill_verify_byte_remaining != 0xFFFFu);
				}
				fill_verify_inner_remaining = count_2 - 1u;
				count_2 = fill_verify_inner_remaining;
			} while (fill_verify_inner_remaining != 0xFFFFu);
			fill_verify_port_read = io_read8(IO_1C0401);
			fill_verify_pages_left = count - 1u;
			count = fill_verify_pages_left;
		} while (fill_verify_pages_left != 0xFFFFu);
		if (rolling_pattern == 0xFFFFFFFFu)
			break;
		rolling_pattern += 0x55555555u;
	}
	ramp_pattern = RAMP_FIRST_LONG;
	ramp_video_cursor = video_address;
	count = plane_count;
	do
	{
		count_2 = 0x3FFu;
		do
		{
			ramp_pattern = m68k_shift(M68K_ROL, ramp_pattern, 8u, 0u, 32);
			io_write8(ramp_video_cursor, ramp_pattern);
			ramp_pattern = m68k_shift(M68K_ROL, ramp_pattern, 8u, 0u, 32);
			ramp_video_cursor++;
			io_write8(ramp_video_cursor, ramp_pattern);
			ramp_pattern = m68k_shift(M68K_ROL, ramp_pattern, 8u, 0u, 32);
			ramp_video_cursor++;
			io_write8(ramp_video_cursor, ramp_pattern);
			ramp_pattern = m68k_shift(M68K_ROL, ramp_pattern, 8u, 0u, 32);
			ramp_video_cursor++;
			io_write8(ramp_video_cursor, ramp_pattern);
			ramp_pattern += 0x4040404u;
			ramp_video_cursor++;
			if ((uint16_t)ramp_pattern == 0x303u)
				ramp_pattern = RAMP_FIRST_LONG;
			rolling_inner_remaining = count_2 - 1u;
			count_2 = rolling_inner_remaining;
		} while (rolling_inner_remaining != 0xFFFFu);
		rolling_port_read = io_read8(IO_1C0401);
		rolling_pages_left = count - 1u;
		count = rolling_pages_left;
	} while (rolling_pages_left != 0xFFFFu);
	ramp_check_pattern = RAMP_FIRST_LONG;
	a1 = video_address;
	count = plane_count;
	do
	{
		count_2 = 0x3FFu;
		do
		{
			*p_accumulated_value = ((*p_accumulated_value & ~0xFFu) | io_read8(a1)) << 8;
			a1++;
			*p_accumulated_value = (*p_accumulated_value | io_read8(a1)) << 8;
			a1++;
			*p_accumulated_value = (*p_accumulated_value | io_read8(a1)) << 8;
			a1++;
			*p_accumulated_value |= io_read8(a1);
			a1++;
			if (*p_accumulated_value != ramp_check_pattern)
			{
				count_3 = 3u;
				do
				{
					if ((uint8_t)*p_accumulated_value != (uint8_t)ramp_check_pattern)
						checksum_result |= mem_read8(checksum_table + (int16_t)count_3);
					*p_accumulated_value = m68k_shift(M68K_ROR, *p_accumulated_value, 8u, 0u, 32);
					ramp_check_pattern = m68k_shift(M68K_ROR, ramp_check_pattern, 8u, 0u, 32);
					rolling_verify_byte_remaining = count_3 - 1u;
					count_3 = rolling_verify_byte_remaining;
				} while (rolling_verify_byte_remaining != 0xFFFFu);
			}
			ramp_check_pattern += 0x4040404u;
			if ((uint16_t)ramp_check_pattern == 0x303u)
				ramp_check_pattern = RAMP_FIRST_LONG;
			rolling_verify_inner_remaining = count_2 - 1u;
			count_2 = rolling_verify_inner_remaining;
		} while (rolling_verify_inner_remaining != 0xFFFFu);
		rolling_verify_port_read = io_read8(IO_1C0401);
		rolling_verify_pages_left = count - 1u;
		count = rolling_verify_pages_left;
	} while (rolling_verify_pages_left != 0xFFFFu);
	*p_checksum_result = (*p_checksum_result & 0xFFFFFF00u) | checksum_result;
}

/* ROM sum check: takes a ROM area (its start address and its number of 8 KB blocks) from the record at
   the cursor, adds up every other byte of it, compares the sum with the checksum word stored at the
   address the record gives next, shifts a failure bit into flags and moves the cursor on to the next
   record. */
void checksum_data_block(uint32_t *p_sum, uint32_t *p_flags, uint32_t *p_cursor)
{
	uint16_t block_byte = 0, count = 0, count_2 = 0, rom_byte = 0;
	uint32_t checksum_pointer = 0, checksum_word_address = 0;
	uint8_t port_status = 0;
	uint16_t word_index = 0, blocks_remaining = 0;

	checksum_pointer = mem_read32(*p_cursor);
	*p_cursor += 4u;
	count = (uint16_t)(mem_read16(*p_cursor) - 1u);
	*p_sum = 0u;
	block_byte = 0u;
	*p_cursor += 2u;
	do
	{
		count_2 = 0xFFFu;
		do
		{
			rom_byte = mem_read8(checksum_pointer);
			*p_sum = (uint16_t)(*p_sum + rom_byte);
			checksum_pointer += 2u;
			word_index = count_2 - 1u;
			count_2 = word_index;
		} while (word_index != 0xFFFFu);
		port_status = io_read8(IO_1C0401);
		blocks_remaining = count - 1u;
		count = blocks_remaining;
	} while (blocks_remaining != 0xFFFFu);
	checksum_word_address = mem_read32(*p_cursor);
	*p_cursor += 4u;
	if (*p_sum != mem_read16(checksum_word_address))
		*p_flags = *p_flags | 1u;
	*p_flags = *p_flags << 1;
}

/* Draws the four hex digits of a 16-bit value, most significant first, as tiles in tile RAM: the start
   address is the longword at the cursor, which moves on to the next entry, each digit is a zero
   attribute byte and the digit's tile code (A to F offset past the gap), and the end position is left in
   tile_ram_cursor. */
uint32_t draw_hex_word(uint16_t value, uint32_t cursor)
{
	uint8_t hex_digit_code = 0;
	uint16_t count = 0;
	uint32_t vram_write_pointer = 0;
	uint16_t nibbles_remaining = 0;

	vram_write_pointer = mem_read32(cursor);
	count = 3u;
	cursor += 4u;
	do
	{
		value = m68k_shift(M68K_ROL, value, 4u, 0u, 16);
		hex_digit_code = value & 0xFu;
		if (hex_digit_code >= 0xAu)
			hex_digit_code += 7u;
		mem_write8(vram_write_pointer, 0u);
		vram_write_pointer++;
		mem_write8(vram_write_pointer, hex_digit_code);
		nibbles_remaining = count - 1u;
		count = nibbles_remaining;
		vram_write_pointer++;
	} while (nibbles_remaining != 0xFFFFu);
	tile_ram_cursor = vram_write_pointer;
	return cursor;
}

/* Job 0 of the job queue: clears the 4 KB tile layers that the bits of flags name to blank tiles (bit 0
   the text layer, which also gets its border tiles in the side margins, bit 1 the next layer, bit 2 the
   one after it) and then counts the job done in jobs_pending. */
uint32_t clear_tile_layers(uint8_t flags, uint32_t destination)
{
	uint32_t blank_attribute_word = 0, blank_code_word = 0, extra_layer_attribute_word = 0, extra_layer_code_word = 0;

	load_blank_tile_words(&blank_attribute_word, &blank_code_word);
	if ((flags & 1u) != 0u)
	{
		destination = TILE_RAM + 0x1000u;
		destination = clear_text_layer_with_margins(blank_attribute_word, blank_code_word, destination);
	}
	load_blank_tile_words(&extra_layer_attribute_word, &extra_layer_code_word);
	if ((flags & 2u) != 0u)
	{
		destination = TILE_RAM + 0x2000u;
		destination = clear_tile_layer(extra_layer_attribute_word, extra_layer_code_word, destination);
	}
	if ((flags & 4u) != 0u)
	{
		destination = TILE_RAM + 0x3000u;
		destination = clear_tile_layer(extra_layer_attribute_word, extra_layer_code_word, destination);
	}
	jobs_pending--;
	return destination;
}

/* Gives the two fill words of a blank tile, in the outputs and in the shared scratch words the fills
   read: zero for the attribute bytes and the blank tile's code repeated in every byte for the code
   bytes. */
void load_blank_tile_words(uint32_t *p_sprite_position, uint32_t *p_sprite_offset)
{
	*p_sprite_position = 0u;
	probe_y_0_15 = 0u;
	*p_sprite_offset = 0x10101010u;
	second_probe_x_0_15 = 0x10101010u;
}

/* Clears the 4 KB tile layer just below tile_ram_base to blank tiles, then paints the first 14 and last
   14 of the text layer's 64 tile columns, the margins outside the 36 visible ones, with a border tile on
   every row. */
uint32_t clear_text_layer_with_margins(uint32_t destination, uint32_t colour, uint32_t tile_ram_base)
{
	uint16_t count = 0;
	uint32_t margin_attribute_word = 0, margin_code_word = 0, word_one = 0;
	uint16_t rows_left = 0;

	word_one = probe_y_0_15 & 0xFFFFu;
	colour = (colour & ~0xFFFFu) | (second_probe_x_0_15 & 0xFFFFu);
	probe_x_0_7 = 0xFu;
	probe_x_8_15 = 0xFu;
	fill_tile_block(word_one, colour, tile_ram_base);
	tile_ram_base = TILE_RAM;
	margin_attribute_word = 0u;
	margin_code_word = 0x90909090u;
	count = 0x1Fu;
	do
	{
		io_write8(tile_ram_base, margin_attribute_word >> 24);
		io_write8(tile_ram_base + 2u, margin_attribute_word >> 16);
		io_write8(tile_ram_base + 4u, margin_attribute_word >> 8);
		io_write8(tile_ram_base + 6u, margin_attribute_word);
		io_write8(tile_ram_base + 1u, margin_code_word >> 24);
		io_write8(tile_ram_base + 3u, margin_code_word >> 16);
		io_write8(tile_ram_base + 5u, margin_code_word >> 8);
		io_write8(tile_ram_base + 7u, margin_code_word);
		io_write8(tile_ram_base + 8u, margin_attribute_word >> 24);
		io_write8(tile_ram_base + 0xAu, margin_attribute_word >> 16);
		io_write8(tile_ram_base + 0xCu, margin_attribute_word >> 8);
		io_write8(tile_ram_base + 0xEu, margin_attribute_word);
		io_write8(tile_ram_base + 9u, margin_code_word >> 24);
		io_write8(tile_ram_base + 0xBu, margin_code_word >> 16);
		io_write8(tile_ram_base + 0xDu, margin_code_word >> 8);
		io_write8(tile_ram_base + 0xFu, margin_code_word);
		io_write8(tile_ram_base + 0x10u, margin_attribute_word >> 24);
		io_write8(tile_ram_base + 0x12u, margin_attribute_word >> 16);
		io_write8(tile_ram_base + 0x14u, margin_attribute_word >> 8);
		io_write8(tile_ram_base + 0x16u, margin_attribute_word);
		io_write8(tile_ram_base + 0x11u, margin_code_word >> 24);
		io_write8(tile_ram_base + 0x13u, margin_code_word >> 16);
		io_write8(tile_ram_base + 0x15u, margin_code_word >> 8);
		io_write8(tile_ram_base + 0x17u, margin_code_word);
		io_write8(tile_ram_base + 0x18u, margin_attribute_word >> 8);
		io_write8(tile_ram_base + 0x1Au, margin_attribute_word);
		io_write8(tile_ram_base + 0x19u, margin_code_word >> 8);
		io_write8(tile_ram_base + 0x1Bu, margin_code_word);
		io_write8(tile_ram_base + 0x64u, margin_attribute_word >> 24);
		io_write8(tile_ram_base + 0x66u, margin_attribute_word >> 16);
		io_write8(tile_ram_base + 0x68u, margin_attribute_word >> 8);
		io_write8(tile_ram_base + 0x6Au, margin_attribute_word);
		io_write8(tile_ram_base + 0x65u, margin_code_word >> 24);
		io_write8(tile_ram_base + 0x67u, margin_code_word >> 16);
		io_write8(tile_ram_base + 0x69u, margin_code_word >> 8);
		io_write8(tile_ram_base + 0x6Bu, margin_code_word);
		io_write8(tile_ram_base + 0x6Cu, margin_attribute_word >> 24);
		io_write8(tile_ram_base + 0x6Eu, margin_attribute_word >> 16);
		io_write8(tile_ram_base + 0x70u, margin_attribute_word >> 8);
		io_write8(tile_ram_base + 0x72u, margin_attribute_word);
		io_write8(tile_ram_base + 0x6Du, margin_code_word >> 24);
		io_write8(tile_ram_base + 0x6Fu, margin_code_word >> 16);
		io_write8(tile_ram_base + 0x71u, margin_code_word >> 8);
		io_write8(tile_ram_base + 0x73u, margin_code_word);
		io_write8(tile_ram_base + 0x74u, margin_attribute_word >> 24);
		io_write8(tile_ram_base + 0x76u, margin_attribute_word >> 16);
		io_write8(tile_ram_base + 0x78u, margin_attribute_word >> 8);
		io_write8(tile_ram_base + 0x7Au, margin_attribute_word);
		io_write8(tile_ram_base + 0x75u, margin_code_word >> 24);
		io_write8(tile_ram_base + 0x77u, margin_code_word >> 16);
		io_write8(tile_ram_base + 0x79u, margin_code_word >> 8);
		io_write8(tile_ram_base + 0x7Bu, margin_code_word);
		io_write8(tile_ram_base + 0x7Cu, margin_attribute_word >> 8);
		io_write8(tile_ram_base + 0x7Eu, margin_attribute_word);
		io_write8(tile_ram_base + 0x7Du, margin_code_word >> 8);
		io_write8(tile_ram_base + 0x7Fu, margin_code_word);
		rows_left = count - 1u;
		count = rows_left;
		tile_ram_base += 0x80u;
	} while (rows_left != 0xFFFFu);
	probe_tile_number_8_15 = count;
	return tile_ram_base;
}

/* Clears the 4 KB tile layer just below the given address to blank tiles, using the fill words in the
   shared scratch words, and returns the address where the fill stopped, the layer's start. */
uint32_t clear_tile_layer(uint32_t destination, uint32_t colour, uint32_t table)
{
	uint32_t word_one = 0;

	word_one = probe_y_0_15 & 0xFFFFu;
	colour = (colour & ~0xFFFFu) | (second_probe_x_0_15 & 0xFFFFu);
	probe_x_0_7 = 0xFu;
	probe_x_8_15 = 0xFu;
	return fill_tile_block(word_one, colour, table);
}

/* Fills 256-byte blocks of tile RAM downward from the destination, as many as the shared counter says
   (16 for a whole layer), with the first word's bytes on the even addresses and the second word's on the
   odd ones, and returns the address where it stopped. */
uint32_t fill_tile_block(uint32_t word_one, uint32_t word_two, uint32_t destination)
{
	uint16_t blocks_left = 0;

	do
	{
		io_write8(destination - 8u, word_one >> 24);
		io_write8(destination - 6u, word_one >> 16);
		io_write8(destination - 4u, word_one >> 8);
		io_write8(destination - 2u, word_one);
		io_write8(destination - 7u, word_two >> 24);
		io_write8(destination - 5u, word_two >> 16);
		io_write8(destination - 3u, word_two >> 8);
		io_write8(destination - 1u, word_two);
		io_write8(destination - 0x10u, word_one >> 24);
		io_write8(destination - 0xEu, word_one >> 16);
		io_write8(destination - 0xCu, word_one >> 8);
		io_write8(destination - 0xAu, word_one);
		io_write8(destination - 0xFu, word_two >> 24);
		io_write8(destination - 0xDu, word_two >> 16);
		io_write8(destination - 0xBu, word_two >> 8);
		io_write8(destination - 9u, word_two);
		io_write8(destination - 0x18u, word_one >> 24);
		io_write8(destination - 0x16u, word_one >> 16);
		io_write8(destination - 0x14u, word_one >> 8);
		io_write8(destination - 0x12u, word_one);
		io_write8(destination - 0x17u, word_two >> 24);
		io_write8(destination - 0x15u, word_two >> 16);
		io_write8(destination - 0x13u, word_two >> 8);
		io_write8(destination - 0x11u, word_two);
		io_write8(destination - 0x20u, word_one >> 24);
		io_write8(destination - 0x1Eu, word_one >> 16);
		io_write8(destination - 0x1Cu, word_one >> 8);
		io_write8(destination - 0x1Au, word_one);
		io_write8(destination - 0x1Fu, word_two >> 24);
		io_write8(destination - 0x1Du, word_two >> 16);
		io_write8(destination - 0x1Bu, word_two >> 8);
		io_write8(destination - 0x19u, word_two);
		io_write8(destination - 0x28u, word_one >> 24);
		io_write8(destination - 0x26u, word_one >> 16);
		io_write8(destination - 0x24u, word_one >> 8);
		io_write8(destination - 0x22u, word_one);
		io_write8(destination - 0x27u, word_two >> 24);
		io_write8(destination - 0x25u, word_two >> 16);
		io_write8(destination - 0x23u, word_two >> 8);
		io_write8(destination - 0x21u, word_two);
		io_write8(destination - 0x30u, word_one >> 24);
		io_write8(destination - 0x2Eu, word_one >> 16);
		io_write8(destination - 0x2Cu, word_one >> 8);
		io_write8(destination - 0x2Au, word_one);
		io_write8(destination - 0x2Fu, word_two >> 24);
		io_write8(destination - 0x2Du, word_two >> 16);
		io_write8(destination - 0x2Bu, word_two >> 8);
		io_write8(destination - 0x29u, word_two);
		io_write8(destination - 0x38u, word_one >> 24);
		io_write8(destination - 0x36u, word_one >> 16);
		io_write8(destination - 0x34u, word_one >> 8);
		io_write8(destination - 0x32u, word_one);
		io_write8(destination - 0x37u, word_two >> 24);
		io_write8(destination - 0x35u, word_two >> 16);
		io_write8(destination - 0x33u, word_two >> 8);
		io_write8(destination - 0x31u, word_two);
		io_write8(destination - 0x40u, word_one >> 24);
		io_write8(destination - 0x3Eu, word_one >> 16);
		io_write8(destination - 0x3Cu, word_one >> 8);
		io_write8(destination - 0x3Au, word_one);
		io_write8(destination - 0x3Fu, word_two >> 24);
		io_write8(destination - 0x3Du, word_two >> 16);
		io_write8(destination - 0x3Bu, word_two >> 8);
		io_write8(destination - 0x39u, word_two);
		io_write8(destination - 0x48u, word_one >> 24);
		io_write8(destination - 0x46u, word_one >> 16);
		io_write8(destination - 0x44u, word_one >> 8);
		io_write8(destination - 0x42u, word_one);
		io_write8(destination - 0x47u, word_two >> 24);
		io_write8(destination - 0x45u, word_two >> 16);
		io_write8(destination - 0x43u, word_two >> 8);
		io_write8(destination - 0x41u, word_two);
		io_write8(destination - 0x50u, word_one >> 24);
		io_write8(destination - 0x4Eu, word_one >> 16);
		io_write8(destination - 0x4Cu, word_one >> 8);
		io_write8(destination - 0x4Au, word_one);
		io_write8(destination - 0x4Fu, word_two >> 24);
		io_write8(destination - 0x4Du, word_two >> 16);
		io_write8(destination - 0x4Bu, word_two >> 8);
		io_write8(destination - 0x49u, word_two);
		io_write8(destination - 0x58u, word_one >> 24);
		io_write8(destination - 0x56u, word_one >> 16);
		io_write8(destination - 0x54u, word_one >> 8);
		io_write8(destination - 0x52u, word_one);
		io_write8(destination - 0x57u, word_two >> 24);
		io_write8(destination - 0x55u, word_two >> 16);
		io_write8(destination - 0x53u, word_two >> 8);
		io_write8(destination - 0x51u, word_two);
		io_write8(destination - 0x60u, word_one >> 24);
		io_write8(destination - 0x5Eu, word_one >> 16);
		io_write8(destination - 0x5Cu, word_one >> 8);
		io_write8(destination - 0x5Au, word_one);
		io_write8(destination - 0x5Fu, word_two >> 24);
		io_write8(destination - 0x5Du, word_two >> 16);
		io_write8(destination - 0x5Bu, word_two >> 8);
		io_write8(destination - 0x59u, word_two);
		io_write8(destination - 0x68u, word_one >> 24);
		io_write8(destination - 0x66u, word_one >> 16);
		io_write8(destination - 0x64u, word_one >> 8);
		io_write8(destination - 0x62u, word_one);
		io_write8(destination - 0x67u, word_two >> 24);
		io_write8(destination - 0x65u, word_two >> 16);
		io_write8(destination - 0x63u, word_two >> 8);
		io_write8(destination - 0x61u, word_two);
		io_write8(destination - 0x70u, word_one >> 24);
		io_write8(destination - 0x6Eu, word_one >> 16);
		io_write8(destination - 0x6Cu, word_one >> 8);
		io_write8(destination - 0x6Au, word_one);
		io_write8(destination - 0x6Fu, word_two >> 24);
		io_write8(destination - 0x6Du, word_two >> 16);
		io_write8(destination - 0x6Bu, word_two >> 8);
		io_write8(destination - 0x69u, word_two);
		io_write8(destination - 0x78u, word_one >> 24);
		io_write8(destination - 0x76u, word_one >> 16);
		io_write8(destination - 0x74u, word_one >> 8);
		io_write8(destination - 0x72u, word_one);
		io_write8(destination - 0x77u, word_two >> 24);
		io_write8(destination - 0x75u, word_two >> 16);
		io_write8(destination - 0x73u, word_two >> 8);
		io_write8(destination - 0x71u, word_two);
		io_write8(destination - 0x80u, word_one >> 24);
		io_write8(destination - 0x7Eu, word_one >> 16);
		io_write8(destination - 0x7Cu, word_one >> 8);
		io_write8(destination - 0x7Au, word_one);
		io_write8(destination - 0x7Fu, word_two >> 24);
		io_write8(destination - 0x7Du, word_two >> 16);
		io_write8(destination - 0x7Bu, word_two >> 8);
		io_write8(destination - 0x79u, word_two);
		io_write8(destination - 0x88u, word_one >> 24);
		io_write8(destination - 0x86u, word_one >> 16);
		io_write8(destination - 0x84u, word_one >> 8);
		io_write8(destination - 0x82u, word_one);
		io_write8(destination - 0x87u, word_two >> 24);
		io_write8(destination - 0x85u, word_two >> 16);
		io_write8(destination - 0x83u, word_two >> 8);
		io_write8(destination - 0x81u, word_two);
		io_write8(destination - 0x90u, word_one >> 24);
		io_write8(destination - 0x8Eu, word_one >> 16);
		io_write8(destination - 0x8Cu, word_one >> 8);
		io_write8(destination - 0x8Au, word_one);
		io_write8(destination - 0x8Fu, word_two >> 24);
		io_write8(destination - 0x8Du, word_two >> 16);
		io_write8(destination - 0x8Bu, word_two >> 8);
		io_write8(destination - 0x89u, word_two);
		io_write8(destination - 0x98u, word_one >> 24);
		io_write8(destination - 0x96u, word_one >> 16);
		io_write8(destination - 0x94u, word_one >> 8);
		io_write8(destination - 0x92u, word_one);
		io_write8(destination - 0x97u, word_two >> 24);
		io_write8(destination - 0x95u, word_two >> 16);
		io_write8(destination - 0x93u, word_two >> 8);
		io_write8(destination - 0x91u, word_two);
		io_write8(destination - 0xA0u, word_one >> 24);
		io_write8(destination - 0x9Eu, word_one >> 16);
		io_write8(destination - 0x9Cu, word_one >> 8);
		io_write8(destination - 0x9Au, word_one);
		io_write8(destination - 0x9Fu, word_two >> 24);
		io_write8(destination - 0x9Du, word_two >> 16);
		io_write8(destination - 0x9Bu, word_two >> 8);
		io_write8(destination - 0x99u, word_two);
		io_write8(destination - 0xA8u, word_one >> 24);
		io_write8(destination - 0xA6u, word_one >> 16);
		io_write8(destination - 0xA4u, word_one >> 8);
		io_write8(destination - 0xA2u, word_one);
		io_write8(destination - 0xA7u, word_two >> 24);
		io_write8(destination - 0xA5u, word_two >> 16);
		io_write8(destination - 0xA3u, word_two >> 8);
		io_write8(destination - 0xA1u, word_two);
		io_write8(destination - 0xB0u, word_one >> 24);
		io_write8(destination - 0xAEu, word_one >> 16);
		io_write8(destination - 0xACu, word_one >> 8);
		io_write8(destination - 0xAAu, word_one);
		io_write8(destination - 0xAFu, word_two >> 24);
		io_write8(destination - 0xADu, word_two >> 16);
		io_write8(destination - 0xABu, word_two >> 8);
		io_write8(destination - 0xA9u, word_two);
		io_write8(destination - 0xB8u, word_one >> 24);
		io_write8(destination - 0xB6u, word_one >> 16);
		io_write8(destination - 0xB4u, word_one >> 8);
		io_write8(destination - 0xB2u, word_one);
		io_write8(destination - 0xB7u, word_two >> 24);
		io_write8(destination - 0xB5u, word_two >> 16);
		io_write8(destination - 0xB3u, word_two >> 8);
		io_write8(destination - 0xB1u, word_two);
		io_write8(destination - 0xC0u, word_one >> 24);
		io_write8(destination - 0xBEu, word_one >> 16);
		io_write8(destination - 0xBCu, word_one >> 8);
		io_write8(destination - 0xBAu, word_one);
		io_write8(destination - 0xBFu, word_two >> 24);
		io_write8(destination - 0xBDu, word_two >> 16);
		io_write8(destination - 0xBBu, word_two >> 8);
		io_write8(destination - 0xB9u, word_two);
		io_write8(destination - 0xC8u, word_one >> 24);
		io_write8(destination - 0xC6u, word_one >> 16);
		io_write8(destination - 0xC4u, word_one >> 8);
		io_write8(destination - 0xC2u, word_one);
		io_write8(destination - 0xC7u, word_two >> 24);
		io_write8(destination - 0xC5u, word_two >> 16);
		io_write8(destination - 0xC3u, word_two >> 8);
		io_write8(destination - 0xC1u, word_two);
		io_write8(destination - 0xD0u, word_one >> 24);
		io_write8(destination - 0xCEu, word_one >> 16);
		io_write8(destination - 0xCCu, word_one >> 8);
		io_write8(destination - 0xCAu, word_one);
		io_write8(destination - 0xCFu, word_two >> 24);
		io_write8(destination - 0xCDu, word_two >> 16);
		io_write8(destination - 0xCBu, word_two >> 8);
		io_write8(destination - 0xC9u, word_two);
		io_write8(destination - 0xD8u, word_one >> 24);
		io_write8(destination - 0xD6u, word_one >> 16);
		io_write8(destination - 0xD4u, word_one >> 8);
		io_write8(destination - 0xD2u, word_one);
		io_write8(destination - 0xD7u, word_two >> 24);
		io_write8(destination - 0xD5u, word_two >> 16);
		io_write8(destination - 0xD3u, word_two >> 8);
		io_write8(destination - 0xD1u, word_two);
		io_write8(destination - 0xE0u, word_one >> 24);
		io_write8(destination - 0xDEu, word_one >> 16);
		io_write8(destination - 0xDCu, word_one >> 8);
		io_write8(destination - 0xDAu, word_one);
		io_write8(destination - 0xDFu, word_two >> 24);
		io_write8(destination - 0xDDu, word_two >> 16);
		io_write8(destination - 0xDBu, word_two >> 8);
		io_write8(destination - 0xD9u, word_two);
		io_write8(destination - 0xE8u, word_one >> 24);
		io_write8(destination - 0xE6u, word_one >> 16);
		io_write8(destination - 0xE4u, word_one >> 8);
		io_write8(destination - 0xE2u, word_one);
		io_write8(destination - 0xE7u, word_two >> 24);
		io_write8(destination - 0xE5u, word_two >> 16);
		io_write8(destination - 0xE3u, word_two >> 8);
		io_write8(destination - 0xE1u, word_two);
		io_write8(destination - 0xF0u, word_one >> 24);
		io_write8(destination - 0xEEu, word_one >> 16);
		io_write8(destination - 0xECu, word_one >> 8);
		io_write8(destination - 0xEAu, word_one);
		io_write8(destination - 0xEFu, word_two >> 24);
		io_write8(destination - 0xEDu, word_two >> 16);
		io_write8(destination - 0xEBu, word_two >> 8);
		io_write8(destination - 0xE9u, word_two);
		io_write8(destination - 0xF8u, word_one >> 24);
		io_write8(destination - 0xF6u, word_one >> 16);
		io_write8(destination - 0xF4u, word_one >> 8);
		io_write8(destination - 0xF2u, word_one);
		io_write8(destination - 0xF7u, word_two >> 24);
		io_write8(destination - 0xF5u, word_two >> 16);
		io_write8(destination - 0xF3u, word_two >> 8);
		io_write8(destination - 0xF1u, word_two);
		io_write8(destination - 0x100u, word_one >> 24);
		io_write8(destination - 0xFEu, word_one >> 16);
		io_write8(destination - 0xFCu, word_one >> 8);
		io_write8(destination - 0xFAu, word_one);
		io_write8(destination - 0xFFu, word_two >> 24);
		io_write8(destination - 0xFDu, word_two >> 16);
		io_write8(destination - 0xFBu, word_two >> 8);
		io_write8(destination - 0xF9u, word_two);
		destination -= 0x100u;
		blocks_left = ((probe_x_0_7 & 0xFFu) | (probe_x_8_15 & 0xFF00u)) - 1u;
		probe_x_0_7 = blocks_left;
		probe_x_8_15 = probe_x_0_7;
	} while (blocks_left != 0xFFFFu);
	return destination;
}

/* Unused: Hidden colour editor's entry point: runs the key dispatcher of the field that
   colour_editor_page selects (area, palette, entry, red, green or blue). */
void unused_colour_editor_page_key_dispatch(void)
{
	switch ((uint16_t)(colour_editor_page << 2))
	{
	case 0:
		dispatch_colour_editor_area_keys();
		return;
	case 4:
		dispatch_colour_editor_palette_keys();
		return;
	case 8:
		dispatch_colour_editor_entry_keys();
		return;
	case 12:
		dispatch_colour_editor_red_keys();
		return;
	case 16:
		dispatch_colour_editor_green_keys();
		return;
	case 20:
		dispatch_colour_editor_blue_keys();
		return;
	}
}

/* Hidden colour editor, area field selected: turns the player 1 keys into one of seven handlers through
   look_up_test_key_handler and this field's key table (no key refreshes, then increase, decrease, next
   field, previous field, flash, store) and runs it. */
void dispatch_colour_editor_area_keys(void)
{
	uint32_t key_handler = 0;

	key_handler = colour_editor_area_key_handlers_ADDRESS;
	key_handler = look_up_test_key_handler(key_handler);
	switch (key_handler)
	{
	case refresh_colour_editor_ADDRESS:
		refresh_colour_editor();
		return;
	case colour_editor_area_increase_ADDRESS:
		colour_editor_area_increase();
		return;
	case colour_editor_area_decrease_ADDRESS:
		colour_editor_area_decrease();
		return;
	case colour_editor_area_next_field_ADDRESS:
		colour_editor_area_next_field();
		return;
	case colour_editor_area_previous_field_ADDRESS:
		colour_editor_area_previous_field();
		return;
	case colour_editor_area_flash_ADDRESS:
		colour_editor_area_flash();
		return;
	case colour_editor_area_store_ADDRESS:
		colour_editor_area_store();
		return;
	}
}

/* Hidden colour editor, no key: reads the colour at the chosen area, palette and entry from palette RAM
   into the red, green and blue values and redraws the editor's text. */
void refresh_colour_editor(void)
{
	unpack_palette_colour_into_red_green_blue_editor_fields();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, area field, increase key: moves colour_editor_area to the next palette RAM area
   (0 to 3, wrapping), clamps colour_editor_palette to that area's last palette, re-reads the colour from
   palette RAM and redraws the editor. */
void colour_editor_area_increase(void)
{
	uint16_t next_area = 0;

	next_area = (uint16_t)(colour_editor_area + 1u);
	if (next_area > 3u)
		next_area = 0u;
	colour_editor_area = next_area;
	clamp_colour_editor_palette(next_area);
	unpack_palette_colour_into_red_green_blue_editor_fields();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor: lowers colour_editor_palette to the last palette number of the palette RAM area
   numbered scroll_index when it is higher. */
void clamp_colour_editor_palette(uint16_t scroll_index)
{
	uint16_t area_last_palette = 0;

	area_last_palette = TABLE16(colour_editor_area_last_palette, (uint32_t)(int16_t)(scroll_index << 1));
	if (area_last_palette < colour_editor_palette)
		colour_editor_palette = area_last_palette;
}

/* Hidden colour editor, area field, decrease key: moves colour_editor_area to the previous palette RAM
   area (from 0 it wraps to 3), clamps colour_editor_palette to that area's last palette, re-reads the
   colour from palette RAM and redraws the editor. */
void colour_editor_area_decrease(void)
{
	uint16_t previous_area = 0;
	uint16_t current_area = 0;

	current_area = colour_editor_area;
	previous_area = (uint16_t)(current_area - 1u);
	if (current_area == 0u)
		previous_area = 3u;
	colour_editor_area = previous_area;
	clamp_colour_editor_palette(previous_area);
	unpack_palette_colour_into_red_green_blue_editor_fields();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, area field, next-field key: moves the cursor to the next field by raising
   colour_editor_page and redraws the editor. */
void colour_editor_area_next_field(void)
{
	colour_editor_page++;
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, area field, previous-field key: moves the cursor back from the first field to
   the last by setting colour_editor_page to 5, the blue field, and redraws the editor. */
void colour_editor_area_previous_field(void)
{
	colour_editor_page = 5u;
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, area field, button held: makes the colour being edited flash between black and
   white in palette RAM, switching with vblank_count, and redraws the editor. */
void colour_editor_area_flash(void)
{
	blink_edited_palette_colour_between_black_and_white();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, area field, button released: writes the edited red, green and blue back as the
   colour in palette RAM and redraws the editor. */
void colour_editor_area_store(void)
{
	pack_red_green_blue_editor_fields_into_palette_colour();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, palette field selected: turns the player 1 keys into one of seven handlers
   through look_up_test_key_handler and this field's key table (no key refreshes, then increase,
   decrease, next field, previous field, flash, store) and runs it. */
void dispatch_colour_editor_palette_keys(void)
{
	uint32_t key_handler = 0;

	key_handler = colour_editor_palette_key_handlers_ADDRESS;
	key_handler = look_up_test_key_handler(key_handler);
	switch (key_handler)
	{
	case refresh_colour_editor_ADDRESS:
		refresh_colour_editor();
		return;
	case colour_editor_palette_increase_ADDRESS:
		colour_editor_palette_increase();
		return;
	case colour_editor_palette_decrease_ADDRESS:
		colour_editor_palette_decrease();
		return;
	case colour_editor_palette_next_field_ADDRESS:
		colour_editor_palette_next_field();
		return;
	case colour_editor_palette_previous_field_ADDRESS:
		colour_editor_palette_previous_field();
		return;
	case colour_editor_palette_flash_ADDRESS:
		colour_editor_palette_flash();
		return;
	case colour_editor_palette_store_ADDRESS:
		colour_editor_palette_store();
		return;
	}
}

/* Hidden colour editor, palette field, increase key: moves colour_editor_palette to the next palette of
   the area, back to 0 past the area's last one, re-reads the colour from palette RAM and redraws the
   editor. */
void colour_editor_palette_increase(void)
{
	uint16_t next_palette = 0;

	next_palette = (uint16_t)(colour_editor_palette + 1u);
	if (TABLE16(colour_editor_area_last_palette, (uint32_t)(int16_t)(colour_editor_area << 1)) < next_palette)
		next_palette = 0u;
	colour_editor_palette = next_palette;
	unpack_palette_colour_into_red_green_blue_editor_fields();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, palette field, decrease key: moves colour_editor_palette to the previous
   palette, from 0 to the area's last one, re-reads the colour from palette RAM and redraws the editor. */
void colour_editor_palette_decrease(void)
{
	uint16_t previous_palette = 0;
	uint16_t current_palette = 0;

	current_palette = colour_editor_palette;
	previous_palette = (uint16_t)(current_palette - 1u);
	if (current_palette == 0u)
		previous_palette = TABLE16(colour_editor_area_last_palette, (uint32_t)(int16_t)(colour_editor_area << 1));
	colour_editor_palette = previous_palette;
	unpack_palette_colour_into_red_green_blue_editor_fields();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, palette field, next-field key: moves the cursor to the next field by raising
   colour_editor_page and redraws the editor. */
void colour_editor_palette_next_field(void)
{
	colour_editor_page++;
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, palette field, previous-field key: moves the cursor to the previous field by
   lowering colour_editor_page and redraws the editor. */
void colour_editor_palette_previous_field(void)
{
	colour_editor_page--;
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, palette field, button held: makes the colour being edited flash between black
   and white in palette RAM, switching with vblank_count, and redraws the editor. */
void colour_editor_palette_flash(void)
{
	blink_edited_palette_colour_between_black_and_white();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, palette field, button released: writes the edited red, green and blue back as
   the colour in palette RAM and redraws the editor. */
void colour_editor_palette_store(void)
{
	pack_red_green_blue_editor_fields_into_palette_colour();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, entry field selected: turns the player 1 keys into one of seven handlers through
   look_up_test_key_handler and this field's key table (no key refreshes, then increase, decrease, next
   field, previous field, flash, store) and runs it. */
void dispatch_colour_editor_entry_keys(void)
{
	uint32_t key_handler = 0;

	key_handler = colour_editor_entry_key_handlers_ADDRESS;
	key_handler = look_up_test_key_handler(key_handler);
	switch (key_handler)
	{
	case refresh_colour_editor_ADDRESS:
		refresh_colour_editor();
		return;
	case colour_editor_entry_increase_ADDRESS:
		colour_editor_entry_increase();
		return;
	case colour_editor_entry_decrease_ADDRESS:
		colour_editor_entry_decrease();
		return;
	case colour_editor_entry_next_field_ADDRESS:
		colour_editor_entry_next_field();
		return;
	case colour_editor_entry_previous_field_ADDRESS:
		colour_editor_entry_previous_field();
		return;
	case colour_editor_entry_flash_ADDRESS:
		colour_editor_entry_flash();
		return;
	case colour_editor_entry_store_ADDRESS:
		colour_editor_entry_store();
		return;
	}
}

/* Hidden colour editor, entry field, increase key: moves colour_editor_entry to the next colour of the
   palette (0 to 15, wrapping), re-reads that colour from palette RAM and redraws the editor. */
void colour_editor_entry_increase(void)
{
	uint16_t next_entry = 0;

	next_entry = (uint16_t)(colour_editor_entry + 1u);
	if (next_entry > 0xFu)
		next_entry = 0u;
	colour_editor_entry = next_entry;
	unpack_palette_colour_into_red_green_blue_editor_fields();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, entry field, decrease key: moves colour_editor_entry to the previous colour of
   the palette (from 0 it wraps to 15), re-reads that colour from palette RAM and redraws the editor. */
void colour_editor_entry_decrease(void)
{
	uint16_t previous_entry = 0;
	uint16_t current_entry = 0;

	current_entry = colour_editor_entry;
	previous_entry = (uint16_t)(current_entry - 1u);
	if (current_entry == 0u)
		previous_entry = 0xFu;
	colour_editor_entry = previous_entry;
	unpack_palette_colour_into_red_green_blue_editor_fields();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, entry field, next-field key: moves the cursor to the next field by raising
   colour_editor_page and redraws the editor. */
void colour_editor_entry_next_field(void)
{
	colour_editor_page++;
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, entry field, previous-field key: moves the cursor to the previous field by
   lowering colour_editor_page and redraws the editor. */
void colour_editor_entry_previous_field(void)
{
	colour_editor_page--;
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, entry field, button held: makes the colour being edited flash between black and
   white in palette RAM, switching with vblank_count, and redraws the editor. */
void colour_editor_entry_flash(void)
{
	blink_edited_palette_colour_between_black_and_white();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, entry field, button released: writes the edited red, green and blue back as the
   colour in palette RAM and redraws the editor. */
void colour_editor_entry_store(void)
{
	pack_red_green_blue_editor_fields_into_palette_colour();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, red field selected: turns the player 1 keys into one of seven handlers through
   look_up_test_key_handler and this field's key table (no key refreshes, then increase, decrease, next
   field, previous field, flash, store) and runs it. */
void dispatch_colour_editor_red_keys(void)
{
	uint32_t key_handler = 0;

	key_handler = colour_editor_red_key_handlers_ADDRESS;
	key_handler = look_up_test_key_handler(key_handler);
	switch (key_handler)
	{
	case refresh_colour_editor_ADDRESS:
		refresh_colour_editor();
		return;
	case colour_editor_red_increase_ADDRESS:
		colour_editor_red_increase();
		return;
	case colour_editor_red_decrease_ADDRESS:
		colour_editor_red_decrease();
		return;
	case colour_editor_red_next_field_ADDRESS:
		colour_editor_red_next_field();
		return;
	case colour_editor_red_previous_field_ADDRESS:
		colour_editor_red_previous_field();
		return;
	case colour_editor_red_flash_ADDRESS:
		colour_editor_red_flash();
		return;
	case colour_editor_red_store_ADDRESS:
		colour_editor_red_store();
		return;
	}
}

/* Hidden colour editor, red field, increase key: raises colour_editor_red by one (0 to 31, wrapping),
   writes the colour to palette RAM at once and redraws the editor. */
void colour_editor_red_increase(void)
{
	uint16_t next_red = 0;

	next_red = (uint16_t)(colour_editor_red + 1u);
	if (next_red > 0x1Fu)
		next_red = 0u;
	colour_editor_red = next_red;
	pack_red_green_blue_editor_fields_into_palette_colour();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, red field, decrease key: lowers colour_editor_red by one (from 0 it wraps to
   31), writes the colour to palette RAM at once and redraws the editor. */
void colour_editor_red_decrease(void)
{
	uint16_t previous_red = 0;
	uint16_t current_red = 0;

	current_red = colour_editor_red;
	previous_red = (uint16_t)(current_red - 1u);
	if (current_red == 0u)
		previous_red = 0x1Fu;
	colour_editor_red = previous_red;
	pack_red_green_blue_editor_fields_into_palette_colour();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, red field, next-field key: moves the cursor to the next field by raising
   colour_editor_page and redraws the editor. */
void colour_editor_red_next_field(void)
{
	colour_editor_page++;
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, red field, previous-field key: moves the cursor to the previous field by
   lowering colour_editor_page and redraws the editor. */
void colour_editor_red_previous_field(void)
{
	colour_editor_page--;
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, red field, button held: makes the colour being edited flash between black and
   white in palette RAM, switching with vblank_count, and redraws the editor. */
void colour_editor_red_flash(void)
{
	blink_edited_palette_colour_between_black_and_white();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, red field, button released: writes the edited red, green and blue back as the
   colour in palette RAM and redraws the editor. */
void colour_editor_red_store(void)
{
	pack_red_green_blue_editor_fields_into_palette_colour();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, green field selected: turns the player 1 keys into one of seven handlers through
   look_up_test_key_handler and this field's key table (no key refreshes, then increase, decrease, next
   field, previous field, flash, store) and runs it. */
void dispatch_colour_editor_green_keys(void)
{
	uint32_t key_handler = 0;

	key_handler = colour_editor_green_key_handlers_ADDRESS;
	key_handler = look_up_test_key_handler(key_handler);
	switch (key_handler)
	{
	case refresh_colour_editor_ADDRESS:
		refresh_colour_editor();
		return;
	case colour_editor_green_increase_ADDRESS:
		colour_editor_green_increase();
		return;
	case colour_editor_green_decrease_ADDRESS:
		colour_editor_green_decrease();
		return;
	case colour_editor_green_next_field_ADDRESS:
		colour_editor_green_next_field();
		return;
	case colour_editor_green_previous_field_ADDRESS:
		colour_editor_green_previous_field();
		return;
	case colour_editor_green_flash_ADDRESS:
		colour_editor_green_flash();
		return;
	case colour_editor_green_store_ADDRESS:
		colour_editor_green_store();
		return;
	}
}

/* Hidden colour editor, green field, increase key: raises colour_editor_green by one (0 to 31,
   wrapping), writes the colour to palette RAM at once and redraws the editor. */
void colour_editor_green_increase(void)
{
	uint16_t next_green = 0;

	next_green = (uint16_t)(colour_editor_green + 1u);
	if (next_green > 0x1Fu)
		next_green = 0u;
	colour_editor_green = next_green;
	pack_red_green_blue_editor_fields_into_palette_colour();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, green field, decrease key: lowers colour_editor_green by one (from 0 it wraps to
   31), writes the colour to palette RAM at once and redraws the editor. */
void colour_editor_green_decrease(void)
{
	uint16_t previous_green = 0;
	uint16_t current_green = 0;

	current_green = colour_editor_green;
	previous_green = (uint16_t)(current_green - 1u);
	if (current_green == 0u)
		previous_green = 0x1Fu;
	colour_editor_green = previous_green;
	pack_red_green_blue_editor_fields_into_palette_colour();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, green field, next-field key: moves the cursor to the next field by raising
   colour_editor_page and redraws the editor. */
void colour_editor_green_next_field(void)
{
	colour_editor_page++;
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, green field, previous-field key: moves the cursor to the previous field by
   lowering colour_editor_page and redraws the editor. */
void colour_editor_green_previous_field(void)
{
	colour_editor_page--;
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, green field, button held: makes the colour being edited flash between black and
   white in palette RAM, switching with vblank_count, and redraws the editor. */
void colour_editor_green_flash(void)
{
	blink_edited_palette_colour_between_black_and_white();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, green field, button released: writes the edited red, green and blue back as the
   colour in palette RAM and redraws the editor. */
void colour_editor_green_store(void)
{
	pack_red_green_blue_editor_fields_into_palette_colour();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, blue field selected: turns the player 1 keys into one of seven handlers through
   look_up_test_key_handler and this field's key table (no key refreshes, then increase, decrease, next
   field, previous field, flash, store) and runs it. */
void dispatch_colour_editor_blue_keys(void)
{
	uint32_t screen_handler = 0;

	screen_handler = colour_editor_blue_key_handlers_ADDRESS;
	screen_handler = look_up_test_key_handler(screen_handler);
	switch (screen_handler)
	{
	case refresh_colour_editor_ADDRESS:
		refresh_colour_editor();
		return;
	case colour_editor_blue_increase_ADDRESS:
		colour_editor_blue_increase();
		return;
	case colour_editor_blue_decrease_ADDRESS:
		colour_editor_blue_decrease();
		return;
	case colour_editor_blue_next_field_ADDRESS:
		colour_editor_blue_next_field();
		return;
	case colour_editor_blue_previous_field_ADDRESS:
		colour_editor_blue_previous_field();
		return;
	case colour_editor_blue_flash_ADDRESS:
		colour_editor_blue_flash();
		return;
	case colour_editor_blue_store_ADDRESS:
		colour_editor_blue_store();
		return;
	}
}

/* Hidden colour editor, blue field, increase key: raises colour_editor_blue by one (0 to 31, wrapping),
   writes the colour to palette RAM at once and redraws the editor. */
void colour_editor_blue_increase(void)
{
	uint16_t next_blue = 0;

	next_blue = (uint16_t)(colour_editor_blue + 1u);
	if (next_blue > 0x1Fu)
		next_blue = 0u;
	colour_editor_blue = next_blue;
	pack_red_green_blue_editor_fields_into_palette_colour();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, blue field, decrease key: lowers colour_editor_blue by one (from 0 it wraps to
   31), writes the colour to palette RAM at once and redraws the editor. */
void colour_editor_blue_decrease(void)
{
	uint16_t previous_blue = 0;
	uint16_t current_blue = 0;

	current_blue = colour_editor_blue;
	previous_blue = (uint16_t)(current_blue - 1u);
	if (current_blue == 0u)
		previous_blue = 0x1Fu;
	colour_editor_blue = previous_blue;
	pack_red_green_blue_editor_fields_into_palette_colour();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, blue field, next-field key: moves the cursor from the last field back to the
   first by setting colour_editor_page to 0 and redraws the editor. */
void colour_editor_blue_next_field(void)
{
	colour_editor_page = 0u;
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, blue field, previous-field key: moves the cursor to the previous field by
   lowering colour_editor_page and redraws the editor. */
void colour_editor_blue_previous_field(void)
{
	colour_editor_page--;
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, blue field, button held: makes the colour being edited flash between black and
   white in palette RAM, switching with vblank_count, and redraws the editor. */
void colour_editor_blue_flash(void)
{
	blink_edited_palette_colour_between_black_and_white();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Hidden colour editor, blue field, button released: writes the edited red, green and blue back as the
   colour in palette RAM and redraws the editor. */
void colour_editor_blue_store(void)
{
	pack_red_green_blue_editor_fields_into_palette_colour();
	draw_colour_editor_values_blinking_the_selected_field();
}

/* Unused: Walks a table of entries, each a word and a longword address, storing the word's low byte at
   that address until an entry whose first byte is FF. */
void write_byte_values_to_listed_addresses(uint32_t source_table)
{
	uint8_t byte_value = 0;

	while ((uint8_t)(TEST_POKE(source_table)->value >> 8u) != 0xFFu)
	{
		byte_value = TEST_POKE(source_table)->value;
		source_table += 2u;
		mem_write8(TEST_POKE(source_table - 0x2u)->address, byte_value);
		source_table += 4u;
	}
}

/* Unused: Empty function with no body. */
void empty_handler_after_listed_locations_byte_writer(void)
{
}

/* Runs the step of test mode's mask ROM check scene that scene_step names: clear the screen, set up the
   check screen, start the check, show its results, or the closing wait. */
void dispatch_rom_check_step(void)
{
	switch (scene_step)
	{
	case 0:
		start_rom_check_scene();
		return;
	case 1:
		init_test_mode_display();
		return;
	case 2:
		start_mask_rom_check();
		return;
	case 3:
		update_test_mode_display();
		return;
	case 4:
		wait_for_rom_check_exit();
		return;
	}
}

/* Mask ROM check scene, first step: clears all the display RAM, counts one more job pending, queues the
   job that blanks the three tile layers and moves scene_step on. */
void start_rom_check_scene(void)
{
	uint16_t value = 0;

	clear_all_display_ram();
	jobs_pending++;
	value = 7u;
	enqueue_job_word(value);
	scene_step++;
}

/* Mask ROM check scene, second step: once no job is pending, resets the tile ROM banks and the scroll
   state, loads the screen's palette, draws the first test text and sends the sound board its restart
   command so that it runs its own check, then moves scene_step on. */
void init_test_mode_display(void)
{
	uint8_t value = 0;
	uint16_t text_index = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (jobs_pending != 0u)
		return;
	scene_step++;
	tile_rom_banks = 0u;
	io_write8(TILES_603E00, 0u);
	io_write8(TILES_603B00, 0u);
	init_scroll_state(&ignored, &ignored_2);
	record = palette_record_00e19a_ADDRESS;
	copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
	text_index = 8u;
	load_test_text_entry(text_index);
	value = 0xFCu;
	enqueue_sound_byte(value);
}

/* Mask ROM check scene, third step: sets the seconds countdown scene_timer to 7 and step_timer to a
   second's worth of frames, clears rom_check_abort, sets rom_check_running and queues the job that sums
   the sprite and tile ROMs, then moves scene_step on. */
void start_mask_rom_check(void)
{
	uint16_t value = 0;

	scene_step++;
	scene_timer = 7u;
	step_timer = 0x3Bu;
	rom_check_abort = 0u;
	rom_check_running = 1u;
	value = 0x1200u;
	enqueue_job_word(value);
}

/* Mask ROM check scene, fourth step, run each frame: draws the countdown and checks for an abort press,
   which queues a sound command and leaves for the first scene. When the check and the sound board are
   done it compares the four ROM sums with the expected ones, adds a bit for the sound board's status and
   draws the result texts for each failed bit. */
void update_test_mode_display(void)
{
	uint8_t value = 0;
	uint16_t count = 0, rom_word = 0, test_text_index = 0, text_index = 0;
	uint32_t sprite_rom_cursor = 0, test_data_cursor = 0, test_status_bits = 0;
	uint16_t rom_slots_left = 0, test_entries_left = 0;
	uint32_t expected_word_address = 0;

	draw_rom_check_countdown();
	poll_rom_check_abort();
	if (rom_check_abort != 0u)
	{
		sprite_control_latch &= 0xEFu;
		io_write8(SPRITE_CONTROL_5A0009, sprite_control_latch);
		value = 0xFFu;
		enqueue_sound_byte(value);
		game_scene = 0u;
		scene_timer = 0u;
		scene_step = 0u;
		step_timer = 0u;
		scene_substep = 0u;
		return;
	}
	if (rom_check_running != 0u || (int8_t)io_read8(SOUND_5C0603) >= 0)
		return;
	scene_step++;
	sprite_rom_cursor = sprite_rom_sum_a_ADDRESS;
	test_data_cursor = expected_graphics_sums_ADDRESS;
	test_status_bits = 0u;
	count = 3u;
	do
	{
		test_status_bits = test_status_bits << 1;
		rom_word = mem_read16(sprite_rom_cursor);
		expected_word_address = test_data_cursor;
		test_data_cursor += 2u;
		sprite_rom_cursor += 2u;
		if (rom_word != EXPECTED_GRAPHICS_SUM(expected_word_address))
			test_status_bits |= 1u;
		rom_slots_left = count - 1u;
		count = rom_slots_left;
	} while (rom_slots_left != 0xFFFFu);
	test_status_bits = test_status_bits << 1;
	if ((io_read8(SOUND_5C0603) & 0xFu) != 0u)
		test_status_bits |= 1u;
	if (test_status_bits != 0u)
		scene_timer = 0u;
	else
		scene_timer = 0u;
	text_index = 0xAu;
	load_test_text_entry(text_index);
	count = 4u;
	test_text_index = 0xBu;
	do
	{
		if ((test_status_bits & shl32(1u, (int)(count & 0x1Fu))) != 0u)
		{
			text_index = test_text_index;
			load_test_text_entry(text_index);
		}
		test_text_index++;
		test_entries_left = count - 1u;
		count = test_entries_left;
	} while (test_entries_left != 0xFFFFu);
}

/* Sets rom_check_abort when a new press of player 1's first button is seen (clear a frame ago, set now),
   to stop the mask ROM check. */
void poll_rom_check_abort(void)
{
	if ((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(4))->buttons & 0x10u) == 0u && (CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons & 0x10u) != 0u)
		rom_check_abort = 0xFFu;
}

/* Counts frames in step_timer and takes one off scene_timer each time a second has passed, then draws
   scene_timer as a single digit: the countdown shown during the mask ROM check. */
void draw_rom_check_countdown(void)
{
	uint8_t bcd_count = 0, digit_value = 0;
	uint32_t vram_base = 0;
	uint8_t step_timer_snapshot = 0;

	step_timer_snapshot = step_timer;
	step_timer = step_timer_snapshot - 1u;
	if (step_timer_snapshot == 1u && scene_timer != 0u)
	{
		scene_timer--;
		step_timer = 0x3Bu;
	}
	vram_base = countdown_digit_vram_base;
	bcd_count = scene_timer;
	digit_value = 0u;
	draw_two_digit_row_with_priority(digit_value, bcd_count, vram_base);
}

/* Last step of the mask ROM check screen: when the button is pressed (rom_check_abort) or scene_timer
   has run out, it goes back to scene 0 clearing the scene step, step_timer and the substep. */
void wait_for_rom_check_exit(void)
{
	uint8_t previous_scene_timer = 0;

	poll_rom_check_abort();
	if (rom_check_abort != 0u)
	{
		game_scene = 0u;
		scene_timer = 0u;
		scene_step = 0u;
		step_timer = 0u;
		scene_substep = 0u;
	}
	else if (scene_timer != 0u)
	{
		previous_scene_timer = scene_timer;
		scene_timer = previous_scene_timer - 1u;
		if (previous_scene_timer == 1u)
		{
			game_scene = 0u;
			scene_timer = 0u;
			scene_step = 0u;
			step_timer = 0u;
			scene_substep = 0u;
			return;
		}
	}
}

/* Draws the values of the nine lines of the game options screen from the table of lines (lives per
   credit, extra life, difficulty, screen flip, sound output and sound in attract mode), in another
   colour when a setting is not its factory value, then queues a display job that depends on whether the
   cursor is on one of the bottom lines. */
void draw_game_option_lines(void)
{
	uint8_t line_colour = 0;
	uint16_t count = 0, option_value = 0, setting_index = 0, value = 0;
	uint32_t command_cursor = 0, command_list_pointer = 0, line_tile_address = 0, settings_block_address = 0;
	uint16_t remaining_commands = 0;
	uint32_t jump_target = 0;

	handle_game_options_input();
	count = 8u;
	settings_block_address = sound_wave_block_ADDRESS;
	command_list_pointer = test_settings_line_addresses_ADDRESS;
	do
	{
		command_cursor = SETTINGS_SCREEN_LINE_POINTER(command_list_pointer);
		line_tile_address = SETTINGS_SCREEN_LINE(command_cursor)->value_place;
		command_cursor += 4u;
		setting_index = SETTINGS_SCREEN_LINE(command_cursor - 0x4u)->setting_index;
		line_colour = 0x60u;
		option_value = sound_wave_block((uint32_t)(int16_t)setting_index);
		command_list_pointer += 4u;
		command_cursor += 2u;
		if (option_value != TABLE8(default_eeprom_image, (uint32_t)(int16_t)setting_index))
			line_colour = 0x20u;
		jump_target = SETTINGS_SCREEN_LINE(command_cursor - 0x6u)->draw_routine;
		switch (jump_target)
		{
		case draw_lives_per_credit_line_ADDRESS:
			draw_lives_per_credit_line(line_colour, option_value, line_tile_address);
			break;
		case draw_extra_life_line_ADDRESS:
			draw_extra_life_line(line_colour, option_value, line_tile_address);
			break;
		case draw_difficulty_line_ADDRESS:
			draw_difficulty_line(line_colour, option_value, line_tile_address);
			break;
		case skip_cabinet_type_value_ADDRESS:
			skip_cabinet_type_value();
			break;
		case draw_screen_flip_value_ADDRESS:
			draw_screen_flip_value(line_colour, option_value, line_tile_address);
			break;
		case draw_sound_output_value_ADDRESS:
			draw_sound_output_value(line_colour, option_value, line_tile_address);
			break;
		case draw_attract_sound_value_ADDRESS:
			draw_attract_sound_value(line_colour, option_value, line_tile_address);
			break;
		case skip_hidden_option_value_ADDRESS:
			skip_hidden_option_value();
			break;
		case draw_no_or_yes_ADDRESS:
			draw_no_or_yes(line_colour, option_value, line_tile_address);
			break;
		case draw_no_value_ADDRESS:
			draw_no_value();
			break;
		case draw_premium_start_value_ADDRESS:
			draw_premium_start_value(line_colour, option_value, line_tile_address);
			break;
		case draw_coin_a_rate_ADDRESS:
			draw_coin_a_rate(line_colour, line_tile_address);
			break;
		case draw_coin_b_rate_ADDRESS:
			draw_coin_b_rate(line_colour, line_tile_address);
			break;
		}
		remaining_commands = count - 1u;
		count = remaining_commands;
	} while (remaining_commands != 0xFFFFu);
	value = 0x1998u;
	if (test_item_cursor >= 9u)
		value = 0x1918u;
	enqueue_job_word(value);
}

/* Draws the lives per credit line, the text 1 CREDIT then the number of lives, with LIFE in place of
   LIVES when the value is 1, and puts the value in the middle of the text as a digit tile. */
void draw_lives_per_credit_line(uint8_t colour, uint8_t mode, uint32_t destination)
{
	uint32_t source = 0;

	source = credit_lives_text_ADDRESS;
	if (mode == 1u)
		source = credit_life_text_ADDRESS;
	destination = decode_font_encoding(colour, destination, source);
	destination -= 0xEu;
	mem_write8(destination, colour);
	mem_write8(destination + 1u, mode);
}

/* Draws the extra life line: NO EXTRA LIFE when the choice is 3, otherwise a 1ST AT line with the first
   extra life score and, unless the second score is none, a 2ND AT line with the second one, or a blank
   second line. */
void draw_extra_life_line(uint8_t colour, uint8_t mode, uint32_t destination)
{
	uint32_t source = 0;

	source = no_extra_life_text_ADDRESS;
	if (mode != 3u)
	{
		source = first_extend_line_label_ADDRESS;
		destination = decode_font_encoding(colour, destination, source);
		destination -= 0x14u;
		source = 0x10641Bu;
		destination = write_digits_blank_leading_zeros(colour, destination, source);
		destination += 0x66u;
		source = second_extend_line_blank_marker_ADDRESS;
		if (first_extend_score != 0xFFFFFFFFu)
		{
			source = second_extend_line_label_and_difficulty_names_ADDRESS;
			destination = decode_font_encoding(colour, destination, source);
			destination -= 0x14u;
			source = 0x106417u;
			write_digits_blank_leading_zeros(colour, destination, source);
			return;
		}
	}
	decode_font_encoding(colour, destination, source);
}

/* Writes the six digits of three packed BCD bytes at the destination as tile pairs in the given colour,
   leaving leading zeros as blank tiles, and returns the position reached. */
uint32_t write_digits_blank_leading_zeros(uint8_t colour, uint32_t destination, uint32_t source)
{
	uint8_t digit_tile = 0, high_digit_tile = 0, nonzero_seen = 0;
	uint16_t count = 0;
	uint8_t high_digit = 0, low_digit = 0;
	uint16_t bytes_left = 0;

	nonzero_seen = 0u;
	count = 2u;
	do
	{
		high_digit = mem_read8(source) >> 4;
		high_digit_tile = high_digit;
		if (high_digit != 0u || nonzero_seen != 0u)
			nonzero_seen = 1u;
		else
			high_digit_tile = 0x10u;
		mem_write8(destination, colour);
		mem_write8(destination + 1u, high_digit_tile);
		destination += 2u;
		low_digit = mem_read8(source) & 0xFu;
		digit_tile = low_digit;
		source++;
		if (low_digit != 0u || nonzero_seen != 0u)
			nonzero_seen = 1u;
		else
			digit_tile = 0x10u;
		mem_write8(destination, colour);
		mem_write8(destination + 1u, digit_tile);
		destination += 2u;
		bytes_left = count - 1u;
		count = bytes_left;
	} while (bytes_left != 0xFFFFu);
	return destination;
}

/* Draws the difficulty line: the name of the level chosen by the index, from 1 EASIEST to 8 HARDEST, and
   overwrites the character after the level number with a marker tile. */
void draw_difficulty_line(uint8_t colour, uint16_t char_index, uint32_t destination)
{
	uint32_t source = 0;

	source = difficulty_level_font_pointers[char_index & 0x3FFFu];
	destination = decode_font_encoding(colour, destination, source);
	destination -= 0x18u;
	mem_write8(destination, colour | 1u);
	mem_write8(destination + 1u, 0xFEu);
}

/* Does nothing: the cabinet type line of the game options screen shows no value, so its entry in the
   table of lines draws nothing. */
void skip_cabinet_type_value(void)
{
}

/* Never reached: draws the cabinet type value, the text for single control upright, dual control upright
   or table chosen by the index. */
void unused_draw_cabinet_type_text(uint8_t colour, uint16_t char_index, uint32_t destination)
{
	uint32_t source = 0;

	source = TABLE32(cabinet_type_text_pointers, (uint32_t)(int16_t)(char_index << 2));
	decode_font_encoding(colour, destination, source);
}

/* Draws the screen flip line's value: NORMAL when the option is off, UPSIDE DOWN when it is on. */
void draw_screen_flip_value(uint8_t colour, uint8_t mode, uint32_t destination)
{
	uint32_t source = 0;

	source = normal_display_text_ADDRESS;
	if (mode == 0u)
	{
		decode_font_encoding(colour, destination, source);
		return;
	}
	source = upside_down_display_text_ADDRESS;
	decode_font_encoding(colour, destination, source);
}

/* Draws the sound output line's value: STEREO when the option is on, MONAURAL when it is off. */
void draw_sound_output_value(uint8_t colour, uint8_t alternate, uint32_t destination)
{
	uint32_t source = 0;

	source = stereo_sound_label_ADDRESS;
	if (alternate != 0u)
	{
		decode_font_encoding(colour, destination, source);
		return;
	}
	source = monaural_sound_text_ADDRESS;
	decode_font_encoding(colour, destination, source);
}

/* Draws the sound in attract mode line's value: ON when the option is nonzero, OFF when it is zero. */
void draw_attract_sound_value(uint8_t colour, uint8_t alternate, uint32_t destination)
{
	uint32_t source = 0;

	source = on_setting_text_ADDRESS;
	if (alternate != 0u)
	{
		decode_font_encoding(colour, destination, source);
		return;
	}
	source = off_setting_text_ADDRESS;
	decode_font_encoding(colour, destination, source);
}

/* Does nothing: the last two option lines in the table of lines have no value to draw. */
void skip_hidden_option_value(void)
{
}

/* Never reached: draws an ON or OFF value the opposite way round to draw_attract_sound_value, OFF when
   the option is nonzero. */
void decode_font_choosing_table_by_flag_inverted(uint8_t colour, uint8_t alternate, uint32_t destination)
{
	uint32_t source = 0;

	source = on_setting_text_ADDRESS;
	if (alternate == 0u)
	{
		decode_font_encoding(colour, destination, source);
		return;
	}
	source = off_setting_text_ADDRESS;
	decode_font_encoding(colour, destination, source);
}

/* Writes a text string into tile RAM as tile pairs, a colour byte and the character's tile code for each
   character, until the end marker; an address marker moves the write position to the address that
   follows it. Returns the position reached. */
uint32_t decode_font_encoding(uint8_t colour, uint32_t destination, uint32_t source)
{
	uint8_t font_char_code = 0;

	for (;;)
	{
		font_char_code = mem_read8(source);
		source++;
		if (font_char_code == 0x3Fu)
			break;
		if (font_char_code != 0x2Fu)
		{
			mem_write8(destination, colour);
			destination++;
			mem_write8(destination, font_char_code - 0x30u);
			destination++;
			continue;
		}
		destination = mem_read32(source);
		source += 4u;
	}
	return destination;
}

/* Handles the buttons newly pressed on the game options screen: up or down moves the cursor line, and
   left, right or (on the bottom three lines) the shoot button changes the setting of the cursor's line
   by calling that line's handler. */
void handle_game_options_input(void)
{
	uint8_t change_button_bits = 0, change_buttons_mask = 0, pressed_bits = 0;
	uint16_t button_selector = 0, move_button_bits = 0;
	uint32_t parameter_table = 0, settings_block_address = 0;
	uint8_t move_buttons_pressed = 0, change_buttons_pressed = 0;

	button_selector = test_pressed_inputs;
	pressed_bits = button_selector;
	if (button_selector == 0u)
	{
		end_option_handler();
		return;
	}
	move_buttons_pressed = button_selector & 0xCu;
	move_button_bits = move_buttons_pressed;
	if (move_buttons_pressed != 0u)
	{
		switch (move_button_bits)
		{
		case 4:
			move_option_cursor_up();
			return;
		case 8:
			move_option_cursor_down();
			return;
		case 0:
		case 12:
			end_option_handler();
			return;
		}
	}
	change_buttons_mask = 3u;
	if (test_item_cursor >= 9u)
		change_buttons_mask = 0x10u;
	change_buttons_pressed = pressed_bits & change_buttons_mask;
	change_button_bits = change_buttons_pressed;
	if (change_buttons_pressed == 0u)
	{
		end_option_handler();
		return;
	}
	settings_block_address = sound_wave_block_ADDRESS;
	parameter_table = default_eeprom_image_ADDRESS;
	switch (test_item_cursor)
	{
	case 0:
		step_lives_per_credit(change_button_bits, settings_block_address);
		return;
	case 1:
		step_extra_life_choice(change_button_bits, settings_block_address);
		return;
	case 2:
		step_difficulty_setting(change_button_bits, settings_block_address);
		return;
	case 3:
		step_cabinet_type_choice(change_button_bits, settings_block_address);
		return;
	case 4:
		toggle_screen_flip_option(settings_block_address);
		return;
	case 5:
		toggle_option_five_switch(settings_block_address);
		return;
	case 6:
		toggle_option_six_switch(settings_block_address);
		return;
	case 7:
		toggle_option_seven_switch(settings_block_address);
		return;
	case 8:
		toggle_option_eight_switch(settings_block_address);
		return;
	case 10:
		advance_scene_step_by_three();
		return;
	case 11:
		advance_scene_step();
		return;
	case 9:
		load_default_settings(parameter_table, settings_block_address);
		return;
	}
}

/* Moves the game options cursor up one line, wrapping from the first line to the last and stepping over
   the lines that cannot be selected, then queues the display jobs that redraw the old and the new line. */
void move_option_cursor_up(void)
{
	uint8_t wave_index = 0;
	uint8_t previous_cursor = 0;

	wave_index = test_item_cursor;
	previous_cursor = test_item_cursor;
	test_item_cursor = previous_cursor - 1u;
	if (previous_cursor == 0u)
		test_item_cursor = 0xBu;
	if (test_item_cursor == 3u)
	{
		test_item_cursor--;
		queue_game_options_cursor_jobs(wave_index);
		return;
	}
	if (test_item_cursor == 7u)
	{
		test_item_cursor--;
		queue_game_options_cursor_jobs(wave_index);
		return;
	}
	if (test_item_cursor == 8u)
	{
		test_item_cursor -= 2u;
		queue_game_options_cursor_jobs(wave_index);
		return;
	}
	queue_game_options_cursor_jobs(wave_index);
}

/* Moves the game options cursor down one line, wrapping from the last line to the first and stepping
   over the lines that cannot be selected, then queues the display jobs that redraw the old and the new
   line. */
void move_option_cursor_down(void)
{
	uint8_t wave_index = 0;

	wave_index = test_item_cursor;
	test_item_cursor++;
	if (test_item_cursor >= 0xCu)
		test_item_cursor = 0u;
	if (test_item_cursor == 3u)
	{
		test_item_cursor++;
		queue_game_options_cursor_jobs(wave_index);
		return;
	}
	if (test_item_cursor == 7u)
	{
		test_item_cursor += 2u;
		queue_game_options_cursor_jobs(wave_index);
		return;
	}
	if (test_item_cursor == 8u)
	{
		test_item_cursor++;
		queue_game_options_cursor_jobs(wave_index);
		return;
	}
	queue_game_options_cursor_jobs(wave_index);
}

/* Does nothing: the common return of the game options screen's input handlers, also the table entry for
   no cursor move. */
void end_option_handler(void)
{
}

/* Changes the lives per credit setting (option_zero_value) by one, down or up by the pressed button,
   wrapping between 1 and 9. */
void step_lives_per_credit(uint8_t flags, uint32_t context)
{
	if ((flags & 1u) != 0u)
	{
		option_zero_value--;
		if (option_zero_value != 0u)
		{
			end_option_handler();
			return;
		}
		option_zero_value = 9u;
		return;
	}
	option_zero_value++;
	if (option_zero_value < 0xAu)
	{
		end_option_handler();
		return;
	}
	option_zero_value = 1u;
}

/* Changes the extra life choice (extend_setting) by one, down or up by the pressed button, wrapping
   between 0 and 3, and loads the two extra life scores of the new choice from the table. */
void step_extra_life_choice(uint8_t direction_flag, uint32_t unused)
{
	uint16_t table_offset = 0;
	uint8_t previous_choice = 0;

	if ((direction_flag & 1u) != 0u)
	{
		previous_choice = extend_setting;
		extend_setting = previous_choice - 1u;
		if (previous_choice == 0u)
			extend_setting = 3u;
	}
	else
	{
		extend_setting++;
		if (extend_setting >= 4u)
			extend_setting = 0u;
	}
	table_offset = (extend_setting & 3u) << 3;
	next_extend_score = extend_setting_scores[table_offset / 4u];
	first_extend_score = first_extend_score_by_setting[table_offset / 4u];
}

/* Changes the difficulty setting by one, down or up by the pressed button, wrapping between 0 and 7. */
void step_difficulty_setting(uint8_t flags, uint32_t context)
{
	uint8_t previous_difficulty = 0;

	if ((flags & 1u) != 0u)
	{
		previous_difficulty = difficulty_setting;
		difficulty_setting = previous_difficulty - 1u;
		if (previous_difficulty != 0u)
		{
			end_option_handler();
			return;
		}
		difficulty_setting = 7u;
		return;
	}
	difficulty_setting++;
	if (difficulty_setting < 8u)
	{
		end_option_handler();
		return;
	}
	difficulty_setting = 0u;
}

/* Changes the cabinet type choice (option_three_choice) by one, down or up by the pressed button,
   wrapping between 0 and 2, and reloads the option's two values from the table when it wraps. */
void step_cabinet_type_choice(uint8_t flags, uint32_t context)
{
	uint16_t table_index = 0;
	uint8_t previous_choice = 0;

	if ((flags & 1u) != 0u)
	{
		previous_choice = option_three_choice;
		option_three_choice = previous_choice - 1u;
		if (previous_choice != 0u)
		{
			end_option_handler();
			return;
		}
		option_three_choice = 2u;
		table_index = (option_three_choice & 3u) << 1;
		option_three_value = cabinet_type_option_values[table_index];
		option_three_extra = fourth_option_extra_values[table_index];
		return;
	}
	option_three_choice++;
	if (option_three_choice < 3u)
	{
		end_option_handler();
		return;
	}
	option_three_choice = 0u;
	table_index = (option_three_choice & 3u) << 1;
	option_three_value = cabinet_type_option_values[table_index];
	option_three_extra = fourth_option_extra_values[table_index];
}

/* Inverts the screen flip option (option_four_switch) and writes the new flip state to the tile chip. */
void toggle_screen_flip_option(uint32_t unused_value)
{
	uint8_t enable_flag = 0;

	option_four_switch ^= 0xFFu;
	enable_flag = option_four_switch;
	set_screen_flip(enable_flag);
}

/* Reads all 128 bytes of the EEPROM, one at a time with read_eeprom_byte, into the settings block in
   work RAM that starts at free_play. */
void read_settings_from_eeprom(uint32_t *p_switch_values, uint32_t *p_table_address)
{
	uint16_t count = 0, eeprom_address_bits = 0;
	uint32_t ignored = 0, settings_pointer = 0, switch_value = 0;
	uint16_t bytes_left = 0;

	settings_pointer = free_play_ADDRESS;
	eeprom_address_bits = 0u;
	count = 0x7Fu;
	*p_table_address = eeprom_settings_copy_store_word_ADDRESS;
	do
	{
		read_eeprom_byte(eeprom_address_bits, &ignored, &switch_value, p_switch_values);
		probe_y_0_15 = switch_value & 0xFF00u;
		mem_write8(settings_pointer, switch_value);
		eeprom_address_bits += 0x200u;
		bytes_left = count - 1u;
		count = bytes_left;
		settings_pointer++;
	} while (bytes_left != 0xFFFFu);
}

/* Reads all 128 EEPROM bytes and adds them up, compares the sum with the checksum held in its last two
   bytes and the six bytes before them with the ROM's signature, then calls the test page the caller
   chose, telling it with the carry whether any check failed. */
void verify_eeprom_for_test_page(uint16_t test_mode, uint32_t test_page_address, uint32_t *p_dip_count, uint32_t *p_extra_switches, uint32_t *p_test_table_address)
{
	uint32_t carry = 0;
	uint16_t check_word = 0, eeprom_address_bits = 0, eeprom_byte_sum = 0, score_high = 0, score_low = 0, score_mid = 0, wave_value = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, stored_checksum = 0, switch_value = 0, test_mode_for_dispatch = 0, test_mode_selector = 0;
	uint8_t watchdog_read_in_loop = 0, watchdog_read_checksum_high = 0, watchdog_read_checksum_low = 0, watchdog_read_signature_first = 0, watchdog_read_signature_second = 0, watchdog_read_signature_third = 0, watchdog_read_signature_fourth = 0, watchdog_read_signature_fifth = 0, watchdog_read_signature_sixth = 0;
	uint16_t bytes_left = 0;

	test_mode_selector = (int16_t)test_mode;
	eeprom_address_bits = 0u;
	count = 0x7Fu;
	eeprom_byte_sum = 0u;
	do
	{
		read_eeprom_byte(eeprom_address_bits, &ignored, &switch_value, &ignored_2);
		watchdog_read_in_loop = io_read8(IO_1C0401);
		eeprom_byte_sum += switch_value;
		eeprom_address_bits += 0x200u;
		bytes_left = count - 1u;
		count = bytes_left;
	} while (bytes_left != 0xFFFFu);
	wave_value = 0xFC00u;
	read_eeprom_byte(wave_value, &ignored, &switch_value, &ignored_2);
	watchdog_read_checksum_high = io_read8(IO_1C0401);
	check_word = (uint8_t)switch_value;
	wave_value = 0xFE00u;
	*p_test_table_address = eeprom_verify_compare_checksum_ADDRESS;
	read_eeprom_byte(wave_value, p_dip_count, &stored_checksum, p_extra_switches);
	watchdog_read_checksum_low = io_read8(IO_1C0401);
	check_word = (uint16_t)(check_word << 8);
	stored_checksum = (stored_checksum & 0xFFu) | check_word;
	probe_y_0_15 = stored_checksum;
	if (eeprom_byte_sum == stored_checksum)
	{
		wave_value = 0xF000u;
		read_eeprom_byte(wave_value, p_dip_count, &switch_value, p_extra_switches);
		probe_y_0_15 = switch_value;
		watchdog_read_signature_first = io_read8(IO_1C0401);
		*p_test_table_address = eeprom_signature_entries_ADDRESS;
		check_word |= eeprom_signature_entries;
		if ((uint8_t)check_word != (uint8_t)probe_y_0_15)
		{
			test_mode_for_dispatch = test_mode_selector;
			test_page_high_word = test_mode_for_dispatch;
			carry = 1u;
			switch (test_page_address)
			{
			case set_screen_flip_and_run_hardware_test_ADDRESS:
				set_screen_flip_and_run_hardware_test(test_mode_for_dispatch, p_dip_count, p_extra_switches, p_test_table_address);
				return;
			case check_eeprom_and_display_ADDRESS:
				probe_tile_number_8_15 = check_word;
				fetch_x_offset_16_31 = count;
				check_eeprom_and_display(carry, p_dip_count, p_extra_switches, p_test_table_address);
				return;
			case eeprom_init_check_screen_ADDRESS:
				nearby_player = test_mode_selector;
				probe_tile_number_8_15 = check_word;
				eeprom_init_check_screen(p_dip_count, p_extra_switches, p_test_table_address);
				return;
			case show_power_on_check_results_ADDRESS:
				score_low = second_probe_x_0_15 & 0xFFFFu;
				test_mode_for_dispatch = (test_mode_for_dispatch & 0xFFFFu) | (test_page_high_word & ~0xFFFFu);
				score_mid = script_arguments & 0xFFFFu;
				score_high = tile_ram_cursor & 0xFFFFu;
				show_power_on_check_results(score_low, test_mode_for_dispatch, score_mid, score_high, carry, p_dip_count, p_extra_switches, p_test_table_address);
				return;
			case store_settings_status_and_enable_tile_interrupt_ADDRESS:
				break;
			}
		}
		else
		{
			wave_value = 0xF200u;
			read_eeprom_byte(wave_value, p_dip_count, &switch_value, p_extra_switches);
			probe_y_0_15 = switch_value;
			watchdog_read_signature_second = io_read8(IO_1C0401);
			*p_test_table_address = eeprom_signature_bytes_ADDRESS;
			check_word = (check_word & ~0xFFu) | eeprom_signature_bytes[0];
			if ((uint8_t)check_word != (uint8_t)probe_y_0_15)
			{
				test_mode_for_dispatch = test_mode_selector;
				test_page_high_word = test_mode_for_dispatch;
				carry = 1u;
				switch (test_page_address)
				{
				case set_screen_flip_and_run_hardware_test_ADDRESS:
					set_screen_flip_and_run_hardware_test(test_mode_for_dispatch, p_dip_count, p_extra_switches, p_test_table_address);
					return;
				case check_eeprom_and_display_ADDRESS:
					probe_tile_number_8_15 = check_word;
					fetch_x_offset_16_31 = count;
					check_eeprom_and_display(carry, p_dip_count, p_extra_switches, p_test_table_address);
					return;
				case eeprom_init_check_screen_ADDRESS:
					nearby_player = test_mode_selector;
					probe_tile_number_8_15 = check_word;
					eeprom_init_check_screen(p_dip_count, p_extra_switches, p_test_table_address);
					return;
				case show_power_on_check_results_ADDRESS:
					score_low = second_probe_x_0_15 & 0xFFFFu;
					test_mode_for_dispatch = (test_mode_for_dispatch & 0xFFFFu) | (test_page_high_word & ~0xFFFFu);
					score_mid = script_arguments & 0xFFFFu;
					score_high = tile_ram_cursor & 0xFFFFu;
					show_power_on_check_results(score_low, test_mode_for_dispatch, score_mid, score_high, carry, p_dip_count, p_extra_switches, p_test_table_address);
					return;
				case store_settings_status_and_enable_tile_interrupt_ADDRESS:
					break;
				}
			}
			else
			{
				wave_value = 0xF400u;
				read_eeprom_byte(wave_value, p_dip_count, &switch_value, p_extra_switches);
				probe_y_0_15 = switch_value;
				watchdog_read_signature_third = io_read8(IO_1C0401);
				*p_test_table_address = eeprom_signature_bytes_ADDRESS + 0x1u;
				check_word = (check_word & ~0xFFu) | eeprom_signature_bytes[1];
				if ((uint8_t)check_word != (uint8_t)probe_y_0_15)
				{
					test_mode_for_dispatch = test_mode_selector;
					test_page_high_word = test_mode_for_dispatch;
					carry = 1u;
					switch (test_page_address)
					{
					case set_screen_flip_and_run_hardware_test_ADDRESS:
						set_screen_flip_and_run_hardware_test(test_mode_for_dispatch, p_dip_count, p_extra_switches, p_test_table_address);
						return;
					case check_eeprom_and_display_ADDRESS:
						probe_tile_number_8_15 = check_word;
						fetch_x_offset_16_31 = count;
						check_eeprom_and_display(carry, p_dip_count, p_extra_switches, p_test_table_address);
						return;
					case eeprom_init_check_screen_ADDRESS:
						nearby_player = test_mode_selector;
						probe_tile_number_8_15 = check_word;
						eeprom_init_check_screen(p_dip_count, p_extra_switches, p_test_table_address);
						return;
					case show_power_on_check_results_ADDRESS:
						score_low = second_probe_x_0_15 & 0xFFFFu;
						test_mode_for_dispatch = (test_mode_for_dispatch & 0xFFFFu) | (test_page_high_word & ~0xFFFFu);
						score_mid = script_arguments & 0xFFFFu;
						score_high = tile_ram_cursor & 0xFFFFu;
						show_power_on_check_results(score_low, test_mode_for_dispatch, score_mid, score_high, carry, p_dip_count, p_extra_switches, p_test_table_address);
						return;
					case store_settings_status_and_enable_tile_interrupt_ADDRESS:
						break;
					}
				}
				else
				{
					wave_value = 0xF600u;
					read_eeprom_byte(wave_value, p_dip_count, &switch_value, p_extra_switches);
					probe_y_0_15 = switch_value;
					watchdog_read_signature_fourth = io_read8(IO_1C0401);
					*p_test_table_address = eeprom_signature_bytes_ADDRESS + 0x2u;
					check_word = (check_word & ~0xFFu) | eeprom_signature_bytes[2];
					if ((uint8_t)check_word != (uint8_t)probe_y_0_15)
					{
						test_mode_for_dispatch = test_mode_selector;
						test_page_high_word = test_mode_for_dispatch;
						carry = 1u;
						switch (test_page_address)
						{
						case set_screen_flip_and_run_hardware_test_ADDRESS:
							set_screen_flip_and_run_hardware_test(test_mode_for_dispatch, p_dip_count, p_extra_switches, p_test_table_address);
							return;
						case check_eeprom_and_display_ADDRESS:
							probe_tile_number_8_15 = check_word;
							fetch_x_offset_16_31 = count;
							check_eeprom_and_display(carry, p_dip_count, p_extra_switches, p_test_table_address);
							return;
						case eeprom_init_check_screen_ADDRESS:
							nearby_player = test_mode_selector;
							probe_tile_number_8_15 = check_word;
							eeprom_init_check_screen(p_dip_count, p_extra_switches, p_test_table_address);
							return;
						case show_power_on_check_results_ADDRESS:
							score_low = second_probe_x_0_15 & 0xFFFFu;
							test_mode_for_dispatch = (test_mode_for_dispatch & 0xFFFFu) | (test_page_high_word & ~0xFFFFu);
							score_mid = script_arguments & 0xFFFFu;
							score_high = tile_ram_cursor & 0xFFFFu;
							show_power_on_check_results(score_low, test_mode_for_dispatch, score_mid, score_high, carry, p_dip_count, p_extra_switches, p_test_table_address);
							return;
						case store_settings_status_and_enable_tile_interrupt_ADDRESS:
							break;
						}
					}
					else
					{
						wave_value = 0xF800u;
						read_eeprom_byte(wave_value, p_dip_count, &switch_value, p_extra_switches);
						probe_y_0_15 = switch_value;
						watchdog_read_signature_fifth = io_read8(IO_1C0401);
						*p_test_table_address = eeprom_signature_bytes_ADDRESS + 0x3u;
						check_word = (check_word & ~0xFFu) | eeprom_signature_bytes[3];
						if ((uint8_t)check_word != (uint8_t)probe_y_0_15)
						{
							test_mode_for_dispatch = test_mode_selector;
							test_page_high_word = test_mode_for_dispatch;
							carry = 1u;
							switch (test_page_address)
							{
							case set_screen_flip_and_run_hardware_test_ADDRESS:
								set_screen_flip_and_run_hardware_test(test_mode_for_dispatch, p_dip_count, p_extra_switches, p_test_table_address);
								return;
							case check_eeprom_and_display_ADDRESS:
								probe_tile_number_8_15 = check_word;
								fetch_x_offset_16_31 = count;
								check_eeprom_and_display(carry, p_dip_count, p_extra_switches, p_test_table_address);
								return;
							case eeprom_init_check_screen_ADDRESS:
								nearby_player = test_mode_selector;
								probe_tile_number_8_15 = check_word;
								eeprom_init_check_screen(p_dip_count, p_extra_switches, p_test_table_address);
								return;
							case show_power_on_check_results_ADDRESS:
								score_low = second_probe_x_0_15 & 0xFFFFu;
								test_mode_for_dispatch = (test_mode_for_dispatch & 0xFFFFu) | (test_page_high_word & ~0xFFFFu);
								score_mid = script_arguments & 0xFFFFu;
								score_high = tile_ram_cursor & 0xFFFFu;
								show_power_on_check_results(score_low, test_mode_for_dispatch, score_mid, score_high, carry, p_dip_count, p_extra_switches, p_test_table_address);
								return;
							case store_settings_status_and_enable_tile_interrupt_ADDRESS:
								break;
							}
						}
						else
						{
							wave_value = 0xFA00u;
							read_eeprom_byte(wave_value, p_dip_count, &switch_value, p_extra_switches);
							probe_y_0_15 = switch_value;
							watchdog_read_signature_sixth = io_read8(IO_1C0401);
							*p_test_table_address = eeprom_signature_bytes_ADDRESS + 0x4u;
							check_word = (check_word & ~0xFFu) | eeprom_signature_bytes[4];
							if ((uint8_t)check_word != (uint8_t)probe_y_0_15)
							{
								test_mode_for_dispatch = test_mode_selector;
								test_page_high_word = test_mode_for_dispatch;
								carry = 1u;
								switch (test_page_address)
								{
								case set_screen_flip_and_run_hardware_test_ADDRESS:
									set_screen_flip_and_run_hardware_test(test_mode_for_dispatch, p_dip_count, p_extra_switches, p_test_table_address);
									return;
								case check_eeprom_and_display_ADDRESS:
									probe_tile_number_8_15 = check_word;
									fetch_x_offset_16_31 = count;
									check_eeprom_and_display(carry, p_dip_count, p_extra_switches, p_test_table_address);
									return;
								case eeprom_init_check_screen_ADDRESS:
									nearby_player = test_mode_selector;
									probe_tile_number_8_15 = check_word;
									eeprom_init_check_screen(p_dip_count, p_extra_switches, p_test_table_address);
									return;
								case show_power_on_check_results_ADDRESS:
									score_low = second_probe_x_0_15 & 0xFFFFu;
									test_mode_for_dispatch = (test_mode_for_dispatch & 0xFFFFu) | (test_page_high_word & ~0xFFFFu);
									score_mid = script_arguments & 0xFFFFu;
									score_high = tile_ram_cursor & 0xFFFFu;
									show_power_on_check_results(score_low, test_mode_for_dispatch, score_mid, score_high, carry, p_dip_count, p_extra_switches, p_test_table_address);
									return;
								case store_settings_status_and_enable_tile_interrupt_ADDRESS:
									break;
								}
							}
							else
							{
								test_mode_for_dispatch = test_mode_selector;
								test_page_high_word = test_mode_for_dispatch;
								carry = 0u;
								switch (test_page_address)
								{
								case set_screen_flip_and_run_hardware_test_ADDRESS:
									set_screen_flip_and_run_hardware_test(test_mode_for_dispatch, p_dip_count, p_extra_switches, p_test_table_address);
									return;
								case check_eeprom_and_display_ADDRESS:
									probe_tile_number_8_15 = check_word;
									fetch_x_offset_16_31 = count;
									check_eeprom_and_display(carry, p_dip_count, p_extra_switches, p_test_table_address);
									return;
								case eeprom_init_check_screen_ADDRESS:
									nearby_player = test_mode_selector;
									probe_tile_number_8_15 = check_word;
									eeprom_init_check_screen(p_dip_count, p_extra_switches, p_test_table_address);
									return;
								case show_power_on_check_results_ADDRESS:
									score_low = second_probe_x_0_15 & 0xFFFFu;
									test_mode_for_dispatch = (test_mode_for_dispatch & 0xFFFFu) | (test_page_high_word & ~0xFFFFu);
									score_mid = script_arguments & 0xFFFFu;
									score_high = tile_ram_cursor & 0xFFFFu;
									show_power_on_check_results(score_low, test_mode_for_dispatch, score_mid, score_high, carry, p_dip_count, p_extra_switches, p_test_table_address);
									return;
								case store_settings_status_and_enable_tile_interrupt_ADDRESS:
									break;
								}
							}
						}
					}
				}
			}
		}
	}
	else
	{
		test_mode_for_dispatch = test_mode_selector;
		test_page_high_word = test_mode_for_dispatch;
		carry = 1u;
		switch (test_page_address)
		{
		case set_screen_flip_and_run_hardware_test_ADDRESS:
			set_screen_flip_and_run_hardware_test(test_mode_for_dispatch, p_dip_count, p_extra_switches, p_test_table_address);
			return;
		case check_eeprom_and_display_ADDRESS:
			probe_tile_number_8_15 = check_word;
			fetch_x_offset_16_31 = count;
			check_eeprom_and_display(carry, p_dip_count, p_extra_switches, p_test_table_address);
			return;
		case eeprom_init_check_screen_ADDRESS:
			nearby_player = test_mode_selector;
			probe_tile_number_8_15 = check_word;
			eeprom_init_check_screen(p_dip_count, p_extra_switches, p_test_table_address);
			return;
		case show_power_on_check_results_ADDRESS:
			score_low = second_probe_x_0_15 & 0xFFFFu;
			test_mode_for_dispatch = (test_mode_for_dispatch & 0xFFFFu) | (test_page_high_word & ~0xFFFFu);
			score_mid = script_arguments & 0xFFFFu;
			score_high = tile_ram_cursor & 0xFFFFu;
			show_power_on_check_results(score_low, test_mode_for_dispatch, score_mid, score_high, carry, p_dip_count, p_extra_switches, p_test_table_address);
			return;
		case store_settings_status_and_enable_tile_interrupt_ADDRESS:
			break;
		}
	}
	nearby_player = test_mode_selector;
	probe_tile_number_8_15 = check_word;
	ground_distance_0_7 = eeprom_byte_sum;
	fetch_x_offset_0_7 = count;
	fetch_x_offset_16_31 = count;
	store_settings_status_and_enable_tile_interrupt(test_mode_for_dispatch, carry);
}

/* Shifts a command word out to the EEPROM one bit at a time, most significant bit first from
   probe_y_0_15, writing each bit to the EEPROM port and then pulsing its clock; it sends one more bit
   than the count the caller leaves in probe_x_0_7. */
void shift_out_eeprom_bits(void)
{
	uint8_t port_value = 0;
	uint16_t command_word_before_shift = 0, bits_left = 0;

	do
	{
		port_value = 2u;
		command_word_before_shift = probe_y_0_15;
		probe_y_0_15 = (uint16_t)(command_word_before_shift << 1);
		if (command_word_before_shift >> 15)
			port_value |= 1u;
		port_value |= 0x10u;
		io_write8(IO_1C0201, port_value);
		io_write8(IO_1C0201, port_value | 4u | 0x10u);
		bits_left = ((probe_x_0_7 & 0xFFu) | (probe_x_8_15 & 0xFF00u)) - 1u;
		probe_x_0_7 = bits_left;
		probe_x_8_15 = probe_x_0_7;
	} while (bits_left != 0xFFFFu);
}

/* Reads one byte from the serial EEPROM: sends the read command and the address taken from the top bits
   of the word given, then clocks eight data bits in from the board's input port, and returns the byte in
   the second output. */
void read_eeprom_byte(uint16_t wave_value, uint32_t *p_count, uint32_t *p_switch_value, uint32_t *p_next_stage)
{
	uint16_t data_bits_left = 0;

	probe_x_0_7 = 5u;
	probe_x_8_15 = 5u;
	probe_y_0_15 = 0x6000u;
	shift_out_eeprom_bits();
	probe_x_0_7 = 6u;
	probe_x_8_15 = 6u;
	probe_y_0_15 = wave_value;
	shift_out_eeprom_bits();
	*p_count = 7u;
	*p_switch_value = 0u;
	do
	{
		io_write8(IO_1C0201, 0x12u);
		delay_loop();
		*p_switch_value = (uint16_t)(*p_switch_value << 1);
		io_write8(IO_1C0201, 0x16u);
		delay_loop();
		if ((io_read8(IO_1C0103) & 1u) != 0u)
		{
			*p_switch_value = (*p_switch_value & ~0xFFu) | (uint8_t)(*p_switch_value + 1u);
		}
		data_bits_left = *p_count - 1u;
		*p_count = data_bits_left;
	} while (data_bits_left != 0xFFFFu);
	io_write8(IO_1C0201, 0x12u);
	delay_loop();
	io_write8(IO_1C0201, 0x14u);
	delay_loop();
	io_write8(IO_1C0201, 0x10u);
	*p_next_stage = eeprom_read_word_return_ADDRESS;
	delay_loop();
	probe_x_0_7 = *p_count;
	probe_x_8_15 = *p_count;
}

/* Busy-waits a few cycles: the short pause between two writes to the EEPROM port. */
uint32_t delay_loop(void)
{
	uint32_t carry = 0;
	uint16_t count = 0;
	uint16_t delay_remaining = 0;

	carry = 0u;
	count = 5u;
	do
	{
		delay_remaining = count - 1u;
		count = delay_remaining;
	} while (delay_remaining != 0xFFFFu);
	probe_tile_kind_0_15 = count;
	return carry;
}
