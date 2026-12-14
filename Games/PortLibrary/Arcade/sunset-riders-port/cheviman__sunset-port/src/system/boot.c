/**
 *    Name:        system/boot.c
 *    Description: the reset, the video and RAM set-up, the CPU's modes and the main loop
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Reset entry: puts the CPU in supervisor mode and sets up the tile, priority and sprite chips. With the
   test switch idle it goes straight to start_hardware_test; with the switch held it clears the screen,
   draws the CHECKING EEPROM text and bit-checks all 128 EEPROM bytes (ascending, then descending
   patterns), then runs check_eeprom_and_display, which reports a failed check. */
void init_video_and_palette(void)
{
	uint32_t carry = 0;
	uint8_t eeprom_check_index = 0, eeprom_write_index = 0;
	uint16_t count = 0, eeprom_block_offset = 0, eeprom_write_address = 0, score_high = 0, score_low = 0, score_mid = 0;
	uint32_t eeprom_check_address = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, palette_ram_write_pointer = 0, palette_source_pointer = 0, source_data = 0, switch_value = 0, test_mode_selector = 0;
	uint8_t boot_watchdog_read = 0, eeprom_write_watchdog_read = 0, eeprom_check_watchdog_read = 0, reverse_eeprom_write_watchdog_read = 0, reverse_eeprom_check_watchdog_read = 0;
	uint16_t palette_remaining = 0;

	write_status(STATUS_SUPERVISOR | STATUS_MASK(6u));
	take_interrupts();
	mem_write8(0x60B801u, 0x13u);
	boot_watchdog_read = io_read8(IO_1C0401);
	io_write8(TILES_603A00, 0u);
	lock_eeprom(&ignored, &ignored_2, &carry);
	io_write8(PRIORITY_5C0717, 0u);
	io_write8(PRIORITY_5C0719, 4u);
	io_write8(PRIORITY_5C0705, 0x24u);
	io_write8(PRIORITY_5C0709, 0x2Cu);
	io_write8(PRIORITY_5C0707, 0x34u);
	io_write8(PRIORITY_5C070B, 0x2Au);
	io_write8(PRIORITY_5C070D, 0x32u);
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	tile_rom_banks = 0u;
	io_write8(TILES_603E00, 0u);
	io_write8(TILES_603B00, 0u);
	io_write8(IO_1C0301, 0u);
	io_write8(IO_1C0201, 0x10u);
	io_write8(SPRITE_CONTROL_5A0008, 0xF4u);
	io_write8(SPRITE_CONTROL_5A000D, 0u);
	io_write8(TILES_603900, 0u);
	io_write8(TILES_603402, 0u);
	io_write8(TILES_603400, 0u);
	io_write8(TILES_603403, 0u);
	io_write8(TILES_603401, 0u);
	io_write8(TILES_603018, 0u);
	io_write8(TILES_603019, 0u);
	io_write8(0x5A0000u, 3u);
	io_write8(SPRITE_CONTROL_5A0001, 0xA3u);
	io_write8(SPRITE_CONTROL_5A0004, 2u);
	io_write8(SPRITE_CONTROL_5A0005, 0xF9u);
	if ((io_read8(IO_1C0103) & 0x80u) != 0u)
	{
		start_hardware_test(&ignored, &ignored_2, &ignored_3);
		return;
	}
	clear_palette_and_tile_ram();
	source_data = checking_eeprom_text_ADDRESS;
	draw_text_records_until_end(source_data);
	test_mode_selector = check_eeprom_and_display_ADDRESS;
	palette_ram_write_pointer = PALETTE_RAM;
	palette_source_pointer = test_text_white_palette_ADDRESS;
	count = 0xFu;
	do
	{
		io_write16(palette_ram_write_pointer, PALETTE_COLOUR_WORD(palette_source_pointer));
		palette_remaining = count - 1u;
		count = palette_remaining;
		palette_source_pointer += 2u;
		palette_ram_write_pointer += 2u;
	} while (palette_remaining != 0xFFFFu);
	unlock_eeprom();
	eeprom_write_address = 0xFE00u;
	eeprom_write_index = 0u;
	do
	{
		fetch_x_offset_0_7 = eeprom_write_index;
		write_eeprom_byte(eeprom_write_address);
		eeprom_write_watchdog_read = io_read8(IO_1C0401);
		eeprom_write_address -= 0x200u;
		eeprom_write_index++;
	} while (eeprom_write_index < 0x80u);
	eeprom_check_address = 0xFE00u;
	eeprom_check_index = 0u;
	for (;;)
	{
		read_eeprom_byte(eeprom_check_address, &ignored, &switch_value, &ignored_2);
		eeprom_check_watchdog_read = io_read8(IO_1C0401);
		if ((uint8_t)switch_value == eeprom_check_index)
		{
			eeprom_check_address = (uint16_t)(eeprom_check_address - 0x200u);
			eeprom_check_index++;
			if (eeprom_check_index >= 0x80u)
				break;
			continue;
		}
		lock_eeprom(&ignored, &ignored_2, &carry);
		carry = 1u;
		switch (test_mode_selector)
		{
		case set_screen_flip_and_run_hardware_test_ADDRESS:
			set_screen_flip_and_run_hardware_test(eeprom_check_address, &ignored, &ignored_2, &ignored_3);
			return;
		case check_eeprom_and_display_ADDRESS:
			check_eeprom_and_display(carry, &ignored, &ignored_2, &ignored_3);
			return;
		case eeprom_init_check_screen_ADDRESS:
			nearby_player = palette_source_pointer;
			eeprom_init_check_screen(&ignored, &ignored_2, &ignored_3);
			return;
		case show_power_on_check_results_ADDRESS:
			score_low = second_probe_x_0_15 & 0xFFFFu;
			eeprom_check_address |= test_page_high_word & ~0xFFFFu;
			score_mid = script_arguments & 0xFFFFu;
			score_high = tile_ram_cursor & 0xFFFFu;
			show_power_on_check_results(score_low, eeprom_check_address, score_mid, score_high, carry, &ignored, &ignored_2, &ignored_3);
			return;
		case store_settings_status_and_enable_tile_interrupt_ADDRESS:
			nearby_player = palette_source_pointer;
			ground_distance_0_7 = eeprom_write_index;
			fetch_x_offset_0_7 = eeprom_check_index;
			store_settings_status_and_enable_tile_interrupt(eeprom_check_address, carry);
			return;
		}
	}
	eeprom_block_offset = 0xFE00u;
	eeprom_write_index = 0xFFu;
	do
	{
		fetch_x_offset_0_7 = eeprom_write_index;
		write_eeprom_byte(eeprom_block_offset);
		reverse_eeprom_write_watchdog_read = io_read8(IO_1C0401);
		eeprom_block_offset -= 0x200u;
		eeprom_write_index--;
	} while (eeprom_write_index >= 0x80u);
	eeprom_check_address = 0xFE00u;
	eeprom_check_index = 0xFFu;
	for (;;)
	{
		read_eeprom_byte(eeprom_check_address, &ignored, &switch_value, &ignored_2);
		reverse_eeprom_check_watchdog_read = io_read8(IO_1C0401);
		if ((uint8_t)switch_value == eeprom_check_index)
		{
			eeprom_check_address = (uint16_t)(eeprom_check_address - 0x200u);
			eeprom_check_index--;
			if (eeprom_check_index < 0x80u)
				break;
			continue;
		}
		lock_eeprom(&ignored, &ignored_2, &carry);
		carry = 1u;
		switch (test_mode_selector)
		{
		case set_screen_flip_and_run_hardware_test_ADDRESS:
			set_screen_flip_and_run_hardware_test(eeprom_check_address, &ignored, &ignored_2, &ignored_3);
			return;
		case check_eeprom_and_display_ADDRESS:
			check_eeprom_and_display(carry, &ignored, &ignored_2, &ignored_3);
			return;
		case eeprom_init_check_screen_ADDRESS:
			nearby_player = palette_source_pointer;
			eeprom_init_check_screen(&ignored, &ignored_2, &ignored_3);
			return;
		case show_power_on_check_results_ADDRESS:
			score_low = second_probe_x_0_15 & 0xFFFFu;
			eeprom_check_address |= test_page_high_word & ~0xFFFFu;
			score_mid = script_arguments & 0xFFFFu;
			score_high = tile_ram_cursor & 0xFFFFu;
			show_power_on_check_results(score_low, eeprom_check_address, score_mid, score_high, carry, &ignored, &ignored_2, &ignored_3);
			return;
		case store_settings_status_and_enable_tile_interrupt_ADDRESS:
			nearby_player = palette_source_pointer;
			ground_distance_0_7 = eeprom_write_index;
			fetch_x_offset_0_7 = eeprom_check_index;
			store_settings_status_and_enable_tile_interrupt(eeprom_check_address, carry);
			return;
		}
	}
	lock_eeprom(&ignored, &ignored_2, &carry);
	carry = 0u;
	switch (test_mode_selector)
	{
	case set_screen_flip_and_run_hardware_test_ADDRESS:
		set_screen_flip_and_run_hardware_test(eeprom_check_address, &ignored, &ignored_2, &ignored_3);
		return;
	case check_eeprom_and_display_ADDRESS:
		check_eeprom_and_display(carry, &ignored, &ignored_2, &ignored_3);
		return;
	case eeprom_init_check_screen_ADDRESS:
		nearby_player = palette_source_pointer;
		eeprom_init_check_screen(&ignored, &ignored_2, &ignored_3);
		return;
	case show_power_on_check_results_ADDRESS:
		score_low = second_probe_x_0_15 & 0xFFFFu;
		eeprom_check_address |= test_page_high_word & ~0xFFFFu;
		score_mid = script_arguments & 0xFFFFu;
		score_high = tile_ram_cursor & 0xFFFFu;
		show_power_on_check_results(score_low, eeprom_check_address, score_mid, score_high, carry, &ignored, &ignored_2, &ignored_3);
		return;
	case store_settings_status_and_enable_tile_interrupt_ADDRESS:
		nearby_player = palette_source_pointer;
		ground_distance_0_7 = eeprom_write_index;
		fetch_x_offset_0_7 = eeprom_check_index;
		store_settings_status_and_enable_tile_interrupt(eeprom_check_address, carry);
		return;
	}
}

/* Reads the flip screen setting byte from the EEPROM and starts the hardware test with it through
   set_screen_flip_and_run_hardware_test; the other test pages in its dispatch are never selected. */
void start_hardware_test(uint32_t *p_test_results, uint32_t *p_next_stage, uint32_t *p_test_text_address)
{
	uint32_t carry = 0;
	uint16_t score_high = 0, score_low = 0, score_mid = 0, wave_value = 0;
	uint32_t eeprom_setting_word = 0, switch_value = 0, test_mode = 0;
	uint8_t watchdog_read = 0;

	test_mode = set_screen_flip_and_run_hardware_test_ADDRESS;
	wave_value = 0x3C00u;
	*p_test_text_address = eeprom_test_word_read_done_ADDRESS;
	read_eeprom_byte(wave_value, p_test_results, &switch_value, p_next_stage);
	probe_y_0_15 = switch_value;
	watchdog_read = io_read8(IO_1C0401);
	carry = 0u;
	eeprom_setting_word = 0x3C00u | (uint8_t)probe_y_0_15;
	switch (test_mode)
	{
	case set_screen_flip_and_run_hardware_test_ADDRESS:
		set_screen_flip_and_run_hardware_test(eeprom_setting_word, p_test_results, p_next_stage, p_test_text_address);
		return;
	case check_eeprom_and_display_ADDRESS:
		check_eeprom_and_display(carry, p_test_results, p_next_stage, p_test_text_address);
		return;
	case eeprom_init_check_screen_ADDRESS:
		eeprom_init_check_screen(p_test_results, p_next_stage, p_test_text_address);
		return;
	case show_power_on_check_results_ADDRESS:
		score_low = second_probe_x_0_15 & 0xFFFFu;
		eeprom_setting_word |= test_page_high_word & ~0xFFFFu;
		score_mid = script_arguments & 0xFFFFu;
		score_high = tile_ram_cursor & 0xFFFFu;
		show_power_on_check_results(score_low, eeprom_setting_word, score_mid, score_high, carry, p_test_results, p_next_stage, p_test_text_address);
		return;
	case store_settings_status_and_enable_tile_interrupt_ADDRESS:
		store_settings_status_and_enable_tile_interrupt(eeprom_setting_word, carry);
		return;
	}
}

/* Writes the screen-flipped or the normal settings to the tile and sprite chips according to the flip
   flag it is given, then runs run_full_hardware_test. */
void set_screen_flip_and_run_hardware_test(uint8_t test_flags, uint32_t *p_test_results, uint32_t *p_next_stage, uint32_t *p_test_text_address)
{
	uint8_t sprite_flip_bits = 0, tile_flip_bits = 0;

	tile_flip_bits = 0u;
	sprite_flip_bits = 0u;
	if (test_flags != 0u)
	{
		io_write8(0x5A0000u, 0u);
		io_write8(SPRITE_CONTROL_5A0001, 0x5Du);
		io_write8(SPRITE_CONTROL_5A0004, 3u);
		io_write8(SPRITE_CONTROL_5A0005, 0xF9u);
		tile_flip_bits |= 1u;
		sprite_flip_bits |= 3u;
	}
	io_write8(TILES_603D00, tile_flip_bits);
	io_write8(SPRITE_CONTROL_5A0009, sprite_flip_bits);
	run_full_hardware_test(p_test_results, p_next_stage, p_test_text_address);
}

/* Runs the boot's ROM RAM CHECK: tests the palette RAM and three pages of tile RAM, clears the screen
   and draws the ROM RAM CHECK text, tests the work RAM and the sprite RAM, waits for the sound board's
   status and keeps its two low bits, and sums the four program ROM areas against their stored checksums,
   all into one result word; then runs verify_eeprom_for_test_page with it and
   show_power_on_check_results as the result page. */
void run_full_hardware_test(uint32_t *p_test_results, uint32_t *p_next_stage, uint32_t *p_test_text_address)
{
	uint8_t sound_status_bits = 0;
	uint16_t first_rom_checksum = 0, page_count = 0, plane_count = 0, second_rom_checksum = 0;
	uint32_t checksum_table = 0, colour_table = 0, cursor = 0, ignored = 0, memory_test_last_word = 0, palette_ram = 0, source_data = 0, sum = 0, test_page_address = 0, test_result_word = 0, video_address = 0;
	uint8_t sound_status_byte = 0;

	test_result_word = 0u;
	colour_table = ram_test_bits_ADDRESS;
	palette_ram = 0x140000u;
	page_count = 0u;
	test_memory_pages(page_count, palette_ram, colour_table, &memory_test_last_word, &test_result_word);
	checksum_table = ram_test_bits_ADDRESS + 0x4u;
	video_address = 0x600000u;
	plane_count = 0u;
	test_text_layer(plane_count, video_address, checksum_table, &memory_test_last_word, &test_result_word);
	video_address = TILE_RAM + 0x1000u;
	plane_count = 0u;
	test_tile_layer_pages(plane_count, video_address, checksum_table, &memory_test_last_word, &test_result_word);
	video_address = TILE_RAM + 0x2000u;
	plane_count = 0u;
	test_tile_layer_pages(plane_count, video_address, checksum_table, &memory_test_last_word, &test_result_word);
	clear_palette_and_tile_ram();
	source_data = rom_ram_check_text_ADDRESS;
	draw_text_records_until_end(source_data);
	colour_table = ram_test_bits_ADDRESS + 0x8u;
	palette_ram = test_area_start_ADDRESS;
	page_count = 3u;
	test_memory_pages(page_count, palette_ram, colour_table, &ignored, &test_result_word);
	colour_table = ram_test_bits_ADDRESS + 0xCu;
	palette_ram = 0x180000u;
	page_count = 3u;
	test_memory_pages(page_count, palette_ram, colour_table, &ignored, &test_result_word);
	do
	{
		sound_status_byte = io_read8(SOUND_5C0601);
		sound_status_bits = sound_status_byte;
	} while ((int8_t)sound_status_byte >= 0);
	test_result_word = test_result_word << 2;
	test_result_word = test_result_word | ((sound_status_bits & 3u) << 1);
	cursor = checksum_areas_ADDRESS;
	checksum_data_block(&sum, &test_result_word, &cursor);
	first_rom_checksum = sum;
	checksum_data_block(&sum, &test_result_word, &cursor);
	second_rom_checksum = sum;
	checksum_data_block(&sum, &test_result_word, &cursor);
	script_arguments = sum;
	checksum_data_block(&sum, &test_result_word, &cursor);
	stage_script_place = sum;
	second_probe_x_0_15 = first_rom_checksum;
	tile_ram_cursor = second_rom_checksum;
	test_page_address = show_power_on_check_results_ADDRESS;
	verify_eeprom_for_test_page(test_result_word, test_page_address, p_test_results, p_next_stage, p_test_text_address);
}

/* Game start-up: clears the tile RAM, the work RAM and the job and sound queues, loads the default high
   scores, copies the EEPROM settings and sets up the four coin slots, applies the flip screen setting,
   enables interrupts, then each frame takes one job from job_queue_read and runs its display handler
   (scores, text, scroll layers, stage and scene setup). */
void init_game_and_run_display_loop(uint32_t *p_display_state, uint32_t *p_switch_table, uint32_t *p_switch_table_end)
{
	uint32_t negative = 0;
	uint8_t coins_per_credit_setting = 0, control_value = 0, credits_per_coins_setting = 0, first_coins_credits = 0, first_credit_coins = 0, sprite_control_flags = 0, tile_flip_flags = 0;
	uint16_t command_data_byte = 0, count = 0, count_2 = 0, count_3 = 0, count_4 = 0, delay_countdown = 0, display_command_offset = 0;
	uint32_t bottom_row_pattern = 0, command_result_pointer = 0, destination = 0, display_data_pointer = 0, display_data_pointer_2 = 0, display_list_status = 0, fill_long = 0, fill_word_five = 0, fill_word_four = 0, fill_word_one = 0, fill_word_seven = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, job_queue_clear_address = 0, job_queue_cursor = 0, queue_clear_cursor = 0, queue_fill_word = 0, record = 0, top_row_pattern = 0, value2 = 0, value3 = 0, value6 = 0, value8 = 0;
	uint8_t watchdog_read_after_tile_fill = 0, delay_watchdog_read = 0, watchdog_read_after_clear = 0;
	uint16_t inner_loop_counter = 0, outer_loop_counter = 0, delay_loop_counter = 0, delay_outer_counter = 0, clear_loop_counter = 0, sound_clear_loop_counter = 0, queue_entry_word = 0;

	exception_pending = 0u;
	control_value = probe_x_0_7 & 0xFFu;
	wait_and_set_sprite_control(control_value);
	clear_tile_ram();
	clear_all_objects();
	record = palette_record_00d1aa_ADDRESS;
	copy_palette_from_record(record, &ignored_2, &ignored, &ignored_3);
	display_data_pointer = TILE_RAM;
	fill_long = 0u;
	top_row_pattern = 0x2C2D2C2Du;
	bottom_row_pattern = 0x2E2F2E2Fu;
	count_4 = 0xFu;
	do
	{
		count_2 = 0xFu;
		do
		{
			io_write8(display_data_pointer + 0x80u, fill_long >> 24);
			io_write8(display_data_pointer + 0x82u, fill_long >> 16);
			io_write8(display_data_pointer + 0x84u, fill_long >> 8);
			io_write8(display_data_pointer + 0x86u, fill_long);
			io_write8(display_data_pointer + 0x81u, bottom_row_pattern >> 24);
			io_write8(display_data_pointer + 0x83u, bottom_row_pattern >> 16);
			io_write8(display_data_pointer + 0x85u, bottom_row_pattern >> 8);
			io_write8(display_data_pointer + 0x87u, bottom_row_pattern);
			io_write8(display_data_pointer, fill_long >> 24);
			io_write8(display_data_pointer + 2u, fill_long >> 16);
			io_write8(display_data_pointer + 4u, fill_long >> 8);
			io_write8(display_data_pointer + 6u, fill_long);
			io_write8(display_data_pointer + 1u, top_row_pattern >> 24);
			io_write8(display_data_pointer + 3u, top_row_pattern >> 16);
			io_write8(display_data_pointer + 5u, top_row_pattern >> 8);
			io_write8(display_data_pointer + 7u, top_row_pattern);
			inner_loop_counter = count_2 - 1u;
			count_2 = inner_loop_counter;
			display_data_pointer += 8u;
		} while (inner_loop_counter != 0xFFFFu);
		outer_loop_counter = count_4 - 1u;
		count_4 = outer_loop_counter;
		display_data_pointer += 0x80u;
	} while (outer_loop_counter != 0xFFFFu);
	watchdog_read_after_tile_fill = io_read8(IO_1C0401);
	count = 0x80u;
	do
	{
		delay_countdown = 0x3000u;
		do
		{
			delay_loop_counter = delay_countdown;
			delay_countdown = (uint16_t)(delay_loop_counter - 1u);
		} while (delay_loop_counter != 1u);
		delay_watchdog_read = io_read8(IO_1C0401);
		delay_outer_counter = count - 1u;
		count = delay_outer_counter;
	} while (delay_outer_counter != 0xFFFFu);
	destination = 0x104A00u;
	count = 9u;
	clear_work_memory_rows(count, destination, &fill_word_one, &ignored_4, &ignored_5, &fill_word_four, &fill_word_five, &ignored_6, &fill_word_seven);
	destination = 0x108000u;
	count = 0x31u;
	value2 = second_probe_x_0_15 & 0xFF00u;
	value3 = probe_tile_number_8_15 & 0xFF00u;
	value6 = fetch_x_offset_16_31 & ~0xFFFFu;
	value8 = script_arguments;
	fill_work_memory_rows(count, fill_word_one, value2, value3, fill_word_four, fill_word_five, value6, fill_word_seven, value8, destination);
	watchdog_read_after_clear = io_read8(IO_1C0401);
	protection_command = 0u;
	job_queue_clear_address = JOB_QUEUE_ENTRY_ADDRESS(0);
	job_queue_read = JOB_QUEUE_ENTRY_ADDRESS(0);
	job_queue_write = JOB_QUEUE_ENTRY_ADDRESS(0);
	queue_fill_word = 0xFFFFFFFFu;
	count_3 = 0x6Fu;
	do
	{
		AT32(JOB_QUEUE_ENTRY(job_queue_clear_address)->job, -2) = queue_fill_word;
		clear_loop_counter = count_3 - 1u;
		count_3 = clear_loop_counter;
		job_queue_clear_address += 4u;
	} while (clear_loop_counter != 0xFFFFu);
	queue_clear_cursor = 0x1044C0u;
	sound_queue_read = 0x1044C0u;
	sound_queue_write = 0x1044C0u;
	count_3 = 0x1Fu;
	do
	{
		mem_write32(queue_clear_cursor, queue_fill_word);
		sound_clear_loop_counter = count_3 - 1u;
		count_3 = sound_clear_loop_counter;
		queue_clear_cursor += 4u;
	} while (sound_clear_loop_counter != 0xFFFFu);
	load_default_high_scores();
	read_settings_from_eeprom(&display_data_pointer_2, &command_result_pointer);
	coins_per_credit_setting = coins_per_credit;
	fetch_x_offset_0_7 = coins_per_credit_setting;
	credits_per_coins_setting = credits_per_coins;
	first_coins_credits = credits_per_coins_setting;
	ground_distance_0_7 = first_coins_credits;
	first_credit_coins = (uint8_t)(coins_per_credit_setting + first_credit_extra_coins);
	probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | first_credit_coins;
	COIN_SLOT(COIN_SLOT_ADDRESS(0))->first_coins = first_credit_coins;
	COIN_SLOT(COIN_SLOT_ADDRESS(0))->first_credits = first_coins_credits;
	COIN_SLOT(COIN_SLOT_ADDRESS(0))->later_coins = coins_per_credit_setting;
	COIN_SLOT(COIN_SLOT_ADDRESS(0))->later_credits = credits_per_coins_setting;
	COIN_SLOT(COIN_SLOT_ADDRESS(1))->first_coins = first_credit_coins;
	COIN_SLOT(COIN_SLOT_ADDRESS(1))->first_credits = first_coins_credits;
	COIN_SLOT(COIN_SLOT_ADDRESS(1))->later_coins = coins_per_credit_setting;
	COIN_SLOT(COIN_SLOT_ADDRESS(1))->later_credits = credits_per_coins_setting;
	COIN_SLOT(COIN_SLOT_ADDRESS(2))->first_coins = first_credit_coins;
	COIN_SLOT(COIN_SLOT_ADDRESS(2))->first_credits = first_coins_credits;
	COIN_SLOT(COIN_SLOT_ADDRESS(2))->later_coins = coins_per_credit_setting;
	COIN_SLOT(COIN_SLOT_ADDRESS(2))->later_credits = credits_per_coins_setting;
	nearby_player = COIN_SLOT_ADDRESS(3);
	COIN_SLOT(COIN_SLOT_ADDRESS(3))->first_coins = first_credit_coins;
	COIN_SLOT(COIN_SLOT_ADDRESS(3))->first_credits = first_coins_credits;
	COIN_SLOT(COIN_SLOT_ADDRESS(3))->later_coins = coins_per_credit_setting;
	COIN_SLOT(COIN_SLOT_ADDRESS(3))->later_credits = credits_per_coins_setting;
	boot_cleared_byte = 0u;
	boot_marker = 0xA1u;
	boot_cleared_byte_2 = 0u;
	display_list_status = 0u;
	probe_x_0_7 = 0u;
	probe_x_8_15 = 0u;
	board_output = 0u;
	io_write8(IO_1C0301, 0u);
	eeprom_port_latch = 0x10u;
	io_write8(IO_1C0201, 0x10u);
	io_write8(SOUND_5C0601, 0u);
	io_write8(SOUND_5C0605, 0u);
	io_write8(0x5A0000u, 3u);
	io_write8(SPRITE_CONTROL_5A0001, 0xA3u);
	io_write8(SPRITE_CONTROL_5A0004, 2u);
	io_write8(SPRITE_CONTROL_5A0005, 0xF9u);
	tile_flip_flags = 0u;
	probe_y_0_15 &= ~0xFFu;
	sprite_control_flags = 0u;
	second_probe_x_0_15 &= ~0xFFu;
	if (flip_screen != 0u)
	{
		io_write8(0x5A0000u, 0u);
		io_write8(SPRITE_CONTROL_5A0001, 0x5Du);
		io_write8(SPRITE_CONTROL_5A0004, 3u);
		io_write8(SPRITE_CONTROL_5A0005, 0xF9u);
		tile_flip_flags |= 1u;
		probe_y_0_15 |= tile_flip_flags;
		sprite_control_flags |= 3u;
		second_probe_x_0_15 |= sprite_control_flags;
	}
	io_write8(TILES_603D00, tile_flip_flags);
	tile_flip_latch = tile_flip_flags;
	io_write8(SPRITE_CONTROL_5A0009, sprite_control_flags);
	sprite_control_latch = sprite_control_flags;
	write_status(STATUS_MASK(0u));
	take_interrupts();
	tile_chip_control |= 4u;
	io_write8(TILES_603A00, tile_chip_control);
	for (;;)
	{
		job_queue_cursor = job_queue_read;
		frame_wait();
		queue_entry_word = JOB_QUEUE_ENTRY(job_queue_cursor)->job;
		negative = queue_entry_word >> 15;
		display_command_offset = queue_entry_word;
		probe_y_0_15 = display_command_offset;
		take_interrupts();
		if (negative)
			continue;
		command_data_byte = (uint8_t)display_command_offset;
		display_command_offset = (display_command_offset & 0x3F00u) >> 6;
		probe_y_0_15 = display_command_offset;
		JOB_QUEUE_ENTRY(job_queue_cursor)->job = 0xFFFFu;
		job_queue_cursor += 2u;
		if (job_queue_cursor > 0x1046FFu)
			job_queue_cursor = JOB_QUEUE_ENTRY_ADDRESS(0);
		job_queue_read = job_queue_cursor;
		switch (display_command_offset)
		{
		case 0:
			command_result_pointer = clear_tile_layers(command_data_byte, command_result_pointer);
			break;
		case 4:
			command_result_pointer = draw_game_text(command_data_byte);
			break;
		case 8:
			set_score_digit_palette(command_data_byte);
			break;
		case 12:
			set_digit_fill(command_data_byte);
			break;
		case 16:
			update_bonus_score_display(command_data_byte, &ignored_5, &ignored_8, &ignored_2, &display_data_pointer_2, &command_result_pointer);
			break;
		case 20:
			reset_scores(command_data_byte);
			break;
		case 24:
			draw_scoreboard_entries(command_data_byte, &display_data_pointer_2, &command_result_pointer);
			break;
		case 28:
			execute_display_command_list(command_data_byte, &display_list_status, &display_data_pointer_2, &command_result_pointer);
			break;
		case 32:
			update_wave_display(command_data_byte, &display_data_pointer_2, &command_result_pointer);
			break;
		case 36:
			expand_text_block(command_data_byte, &display_data_pointer_2, &command_result_pointer);
			break;
		case 40:
			draw_credits_line(&display_data_pointer_2, &command_result_pointer);
			break;
		case 44:
			draw_score_line(&display_data_pointer_2, &command_result_pointer);
			break;
		case 48:
			draw_stage_header_text(command_data_byte, &display_data_pointer_2, &command_result_pointer);
			break;
		case 52:
			noop_display_command();
			break;
		case 56:
			command_result_pointer = draw_extend_score_settings();
			break;
		case 60:
			draw_or_erase_stage_text(command_data_byte, &display_data_pointer_2, &command_result_pointer);
			break;
		case 64:
			draw_stage_text_block(command_data_byte, &display_data_pointer_2, &command_result_pointer);
			break;
		case 68:
		case 92:
			command_result_pointer = fill_text_tile_rows(command_data_byte);
			break;
		case 72:
			check_graphics_roms(&display_list_status, &display_data_pointer_2, &command_result_pointer);
			break;
		case 76:
			prescroll_stage_layers(&display_list_status, &ignored_7, &ignored_4, &ignored_5, &ignored_8, &ignored_2, &ignored_6, &display_data_pointer_2, &command_result_pointer);
			break;
		case 80:
			init_scroll_layer_display(command_data_byte, &display_list_status, &display_data_pointer_2, &command_result_pointer);
			break;
		case 84:
			setup_wave_stage_scene(command_data_byte, &display_list_status, &display_data_pointer_2, &command_result_pointer);
			break;
		case 88:
			command_result_pointer = fill_screen_tile_background(command_data_byte);
			break;
		case 96:
			init_stage_display(command_data_byte, &display_list_status, &display_data_pointer_2, &command_result_pointer);
			break;
		case 100:
			command_result_pointer = draw_text_strings(command_data_byte);
			break;
		case 104:
			init_display_for_stage(command_data_byte, &display_list_status, &command_result_pointer);
			break;
		case 108:
			init_display_with_protection(command_data_byte, &display_list_status, &command_result_pointer);
			break;
		case 112:
			load_graphics_table(&display_list_status, &command_result_pointer);
			break;
		case 116:
			send_wave_intro_data(&display_list_status, &display_data_pointer_2, &command_result_pointer);
			break;
		case 120:
			run_protection_command(command_data_byte, &display_list_status, &display_data_pointer_2, &command_result_pointer);
			break;
		case 124:
			dispatch_wave_setup_phase(&display_list_status, &display_data_pointer_2, &command_result_pointer);
			break;
		case 128:
			dispatch_wave_command_phase(&display_list_status, &display_data_pointer_2, &command_result_pointer);
			break;
		}
	}
}

/* Waits until the input port bit is cleared, then writes the value to the sprite control register. */
void wait_and_set_sprite_control(uint8_t control_value)
{
	do
	{
	} while ((io_read8(IO_1C0103) & 4u) != 0u);
	io_write8(SPRITE_CONTROL_5A000D, control_value);
}

/* Fills three 4 KB pages of the tile RAM with one repeated two-byte cell (a zero byte and a byte of 16),
   then zeroes the tile chip's scroll and layer registers. */
void clear_tile_ram(void)
{
	uint16_t count = 0;
	uint32_t destination = 0, first_value = 0, second_value = 0;

	first_value = 0u;
	second_value = 0x10101010u;
	destination = TILE_RAM + 0x1000u;
	count = 0xFu;
	fill_interleaved_word_pairs(count, first_value, second_value, destination);
	destination = TILE_RAM + 0x2000u;
	count = 0xFu;
	fill_interleaved_word_pairs(count, first_value, second_value, destination);
	destination = TILE_RAM + 0x3000u;
	count = 0xFu;
	fill_interleaved_word_pairs(count, first_value, second_value, destination);
	io_write8(TILES_603900, 0u);
	io_write8(TILES_603402, 0u);
	io_write8(TILES_603400, 0u);
	io_write8(TILES_603018, 0u);
	io_write8(TILES_603403, 0u);
	io_write8(TILES_603401, 0u);
	io_write8(TILES_603019, 0u);
}

/* Unused: Empty function body with no operations. */
void zero_block_clear_registers_without_clearing(void)
{
}

/* Zeroes the carried probe and script values and the values it returns, then clears count plus one rows
   of 256 bytes of work RAM below the destination with those zeros through fill_work_memory_rows. */
void clear_work_memory_rows(uint16_t count, uint32_t destination, uint32_t *p_value_one, uint32_t *p_value_two, uint32_t *p_value_three, uint32_t *p_value_four, uint32_t *p_value_five, uint32_t *p_value_six, uint32_t *p_value_seven)
{
	uint32_t value8 = 0;

	*p_value_one = 0u;
	second_probe_x_0_15 = 0u;
	probe_tile_number_8_15 = 0u;
	*p_value_four = 0u;
	*p_value_five = 0u;
	fetch_x_offset_16_31 = 0u;
	*p_value_seven = 0u;
	script_arguments = 0u;
	*p_value_two = 0u;
	*p_value_three = 0u;
	*p_value_six = 0u;
	value8 = 0u;
	fill_work_memory_rows(count, *p_value_one, *p_value_two, *p_value_three, *p_value_four, *p_value_five, *p_value_six, *p_value_seven, value8, destination);
}

/* Fills count plus one rows of 256 bytes of work RAM, working downward from the destination, with the
   eight 32-bit values repeated eight times in each row. */
void fill_work_memory_rows(uint16_t count, uint32_t value1, uint32_t value2, uint32_t value3, uint32_t value4, uint32_t value5, uint32_t value6, uint32_t value7, uint32_t value8, uint32_t destination)
{
	uint16_t rows_left = 0;
	uint32_t fill_cursor = 0, fill_cursor_2 = 0, fill_cursor_3 = 0, fill_cursor_4 = 0, fill_cursor_5 = 0, fill_cursor_6 = 0, fill_cursor_7 = 0, fill_cursor_8 = 0, fill_cursor_9 = 0, fill_cursor_10 = 0, fill_cursor_11 = 0, fill_cursor_12 = 0, fill_cursor_13 = 0, fill_cursor_14 = 0, fill_cursor_15 = 0, fill_cursor_16 = 0, fill_cursor_17 = 0, fill_cursor_18 = 0, fill_cursor_19 = 0, fill_cursor_20 = 0, fill_cursor_21 = 0, fill_cursor_22 = 0, fill_cursor_23 = 0, fill_cursor_24 = 0, fill_cursor_25 = 0, fill_cursor_26 = 0, fill_cursor_27 = 0, fill_cursor_28 = 0, fill_cursor_29 = 0, fill_cursor_30 = 0, fill_cursor_31 = 0, fill_cursor_32 = 0, fill_cursor_33 = 0, fill_cursor_34 = 0, fill_cursor_35 = 0, fill_cursor_36 = 0, fill_cursor_37 = 0, fill_cursor_38 = 0, fill_cursor_39 = 0, fill_cursor_40 = 0, fill_cursor_41 = 0, fill_cursor_42 = 0, fill_cursor_43 = 0, fill_cursor_44 = 0, fill_cursor_45 = 0, fill_cursor_46 = 0, fill_cursor_47 = 0, fill_cursor_48 = 0, fill_cursor_49 = 0, fill_cursor_50 = 0, fill_cursor_51 = 0, fill_cursor_52 = 0, fill_cursor_53 = 0, fill_cursor_54 = 0, fill_cursor_55 = 0, fill_cursor_56 = 0, fill_cursor_57 = 0, fill_cursor_58 = 0, fill_cursor_59 = 0, fill_cursor_60 = 0, fill_cursor_61 = 0, fill_cursor_62 = 0, fill_cursor_63 = 0, fill_cursor_64 = 0;

	do
	{
		fill_cursor = destination - 4u;
		mem_write16(fill_cursor + 2u, value8);
		mem_write16(fill_cursor, value8 >> 16);
		fill_cursor_2 = fill_cursor - 4u;
		mem_write16(fill_cursor_2 + 2u, value7);
		mem_write16(fill_cursor_2, value7 >> 16);
		fill_cursor_3 = fill_cursor_2 - 4u;
		mem_write16(fill_cursor_3 + 2u, value6);
		mem_write16(fill_cursor_3, value6 >> 16);
		fill_cursor_4 = fill_cursor_3 - 4u;
		mem_write16(fill_cursor_4 + 2u, value5);
		mem_write16(fill_cursor_4, value5 >> 16);
		fill_cursor_5 = fill_cursor_4 - 4u;
		mem_write16(fill_cursor_5 + 2u, value4);
		mem_write16(fill_cursor_5, value4 >> 16);
		fill_cursor_6 = fill_cursor_5 - 4u;
		mem_write16(fill_cursor_6 + 2u, value3);
		mem_write16(fill_cursor_6, value3 >> 16);
		fill_cursor_7 = fill_cursor_6 - 4u;
		mem_write16(fill_cursor_7 + 2u, value2);
		mem_write16(fill_cursor_7, value2 >> 16);
		fill_cursor_8 = fill_cursor_7 - 4u;
		mem_write16(fill_cursor_8 + 2u, value1);
		mem_write16(fill_cursor_8, value1 >> 16);
		fill_cursor_9 = fill_cursor_8 - 4u;
		mem_write16(fill_cursor_9 + 2u, value8);
		mem_write16(fill_cursor_9, value8 >> 16);
		fill_cursor_10 = fill_cursor_9 - 4u;
		mem_write16(fill_cursor_10 + 2u, value7);
		mem_write16(fill_cursor_10, value7 >> 16);
		fill_cursor_11 = fill_cursor_10 - 4u;
		mem_write16(fill_cursor_11 + 2u, value6);
		mem_write16(fill_cursor_11, value6 >> 16);
		fill_cursor_12 = fill_cursor_11 - 4u;
		mem_write16(fill_cursor_12 + 2u, value5);
		mem_write16(fill_cursor_12, value5 >> 16);
		fill_cursor_13 = fill_cursor_12 - 4u;
		mem_write16(fill_cursor_13 + 2u, value4);
		mem_write16(fill_cursor_13, value4 >> 16);
		fill_cursor_14 = fill_cursor_13 - 4u;
		mem_write16(fill_cursor_14 + 2u, value3);
		mem_write16(fill_cursor_14, value3 >> 16);
		fill_cursor_15 = fill_cursor_14 - 4u;
		mem_write16(fill_cursor_15 + 2u, value2);
		mem_write16(fill_cursor_15, value2 >> 16);
		fill_cursor_16 = fill_cursor_15 - 4u;
		mem_write16(fill_cursor_16 + 2u, value1);
		mem_write16(fill_cursor_16, value1 >> 16);
		fill_cursor_17 = fill_cursor_16 - 4u;
		mem_write16(fill_cursor_17 + 2u, value8);
		mem_write16(fill_cursor_17, value8 >> 16);
		fill_cursor_18 = fill_cursor_17 - 4u;
		mem_write16(fill_cursor_18 + 2u, value7);
		mem_write16(fill_cursor_18, value7 >> 16);
		fill_cursor_19 = fill_cursor_18 - 4u;
		mem_write16(fill_cursor_19 + 2u, value6);
		mem_write16(fill_cursor_19, value6 >> 16);
		fill_cursor_20 = fill_cursor_19 - 4u;
		mem_write16(fill_cursor_20 + 2u, value5);
		mem_write16(fill_cursor_20, value5 >> 16);
		fill_cursor_21 = fill_cursor_20 - 4u;
		mem_write16(fill_cursor_21 + 2u, value4);
		mem_write16(fill_cursor_21, value4 >> 16);
		fill_cursor_22 = fill_cursor_21 - 4u;
		mem_write16(fill_cursor_22 + 2u, value3);
		mem_write16(fill_cursor_22, value3 >> 16);
		fill_cursor_23 = fill_cursor_22 - 4u;
		mem_write16(fill_cursor_23 + 2u, value2);
		mem_write16(fill_cursor_23, value2 >> 16);
		fill_cursor_24 = fill_cursor_23 - 4u;
		mem_write16(fill_cursor_24 + 2u, value1);
		mem_write16(fill_cursor_24, value1 >> 16);
		fill_cursor_25 = fill_cursor_24 - 4u;
		mem_write16(fill_cursor_25 + 2u, value8);
		mem_write16(fill_cursor_25, value8 >> 16);
		fill_cursor_26 = fill_cursor_25 - 4u;
		mem_write16(fill_cursor_26 + 2u, value7);
		mem_write16(fill_cursor_26, value7 >> 16);
		fill_cursor_27 = fill_cursor_26 - 4u;
		mem_write16(fill_cursor_27 + 2u, value6);
		mem_write16(fill_cursor_27, value6 >> 16);
		fill_cursor_28 = fill_cursor_27 - 4u;
		mem_write16(fill_cursor_28 + 2u, value5);
		mem_write16(fill_cursor_28, value5 >> 16);
		fill_cursor_29 = fill_cursor_28 - 4u;
		mem_write16(fill_cursor_29 + 2u, value4);
		mem_write16(fill_cursor_29, value4 >> 16);
		fill_cursor_30 = fill_cursor_29 - 4u;
		mem_write16(fill_cursor_30 + 2u, value3);
		mem_write16(fill_cursor_30, value3 >> 16);
		fill_cursor_31 = fill_cursor_30 - 4u;
		mem_write16(fill_cursor_31 + 2u, value2);
		mem_write16(fill_cursor_31, value2 >> 16);
		fill_cursor_32 = fill_cursor_31 - 4u;
		mem_write16(fill_cursor_32 + 2u, value1);
		mem_write16(fill_cursor_32, value1 >> 16);
		fill_cursor_33 = fill_cursor_32 - 4u;
		mem_write16(fill_cursor_33 + 2u, value8);
		mem_write16(fill_cursor_33, value8 >> 16);
		fill_cursor_34 = fill_cursor_33 - 4u;
		mem_write16(fill_cursor_34 + 2u, value7);
		mem_write16(fill_cursor_34, value7 >> 16);
		fill_cursor_35 = fill_cursor_34 - 4u;
		mem_write16(fill_cursor_35 + 2u, value6);
		mem_write16(fill_cursor_35, value6 >> 16);
		fill_cursor_36 = fill_cursor_35 - 4u;
		mem_write16(fill_cursor_36 + 2u, value5);
		mem_write16(fill_cursor_36, value5 >> 16);
		fill_cursor_37 = fill_cursor_36 - 4u;
		mem_write16(fill_cursor_37 + 2u, value4);
		mem_write16(fill_cursor_37, value4 >> 16);
		fill_cursor_38 = fill_cursor_37 - 4u;
		mem_write16(fill_cursor_38 + 2u, value3);
		mem_write16(fill_cursor_38, value3 >> 16);
		fill_cursor_39 = fill_cursor_38 - 4u;
		mem_write16(fill_cursor_39 + 2u, value2);
		mem_write16(fill_cursor_39, value2 >> 16);
		fill_cursor_40 = fill_cursor_39 - 4u;
		mem_write16(fill_cursor_40 + 2u, value1);
		mem_write16(fill_cursor_40, value1 >> 16);
		fill_cursor_41 = fill_cursor_40 - 4u;
		mem_write16(fill_cursor_41 + 2u, value8);
		mem_write16(fill_cursor_41, value8 >> 16);
		fill_cursor_42 = fill_cursor_41 - 4u;
		mem_write16(fill_cursor_42 + 2u, value7);
		mem_write16(fill_cursor_42, value7 >> 16);
		fill_cursor_43 = fill_cursor_42 - 4u;
		mem_write16(fill_cursor_43 + 2u, value6);
		mem_write16(fill_cursor_43, value6 >> 16);
		fill_cursor_44 = fill_cursor_43 - 4u;
		mem_write16(fill_cursor_44 + 2u, value5);
		mem_write16(fill_cursor_44, value5 >> 16);
		fill_cursor_45 = fill_cursor_44 - 4u;
		mem_write16(fill_cursor_45 + 2u, value4);
		mem_write16(fill_cursor_45, value4 >> 16);
		fill_cursor_46 = fill_cursor_45 - 4u;
		mem_write16(fill_cursor_46 + 2u, value3);
		mem_write16(fill_cursor_46, value3 >> 16);
		fill_cursor_47 = fill_cursor_46 - 4u;
		mem_write16(fill_cursor_47 + 2u, value2);
		mem_write16(fill_cursor_47, value2 >> 16);
		fill_cursor_48 = fill_cursor_47 - 4u;
		mem_write16(fill_cursor_48 + 2u, value1);
		mem_write16(fill_cursor_48, value1 >> 16);
		fill_cursor_49 = fill_cursor_48 - 4u;
		mem_write16(fill_cursor_49 + 2u, value8);
		mem_write16(fill_cursor_49, value8 >> 16);
		fill_cursor_50 = fill_cursor_49 - 4u;
		mem_write16(fill_cursor_50 + 2u, value7);
		mem_write16(fill_cursor_50, value7 >> 16);
		fill_cursor_51 = fill_cursor_50 - 4u;
		mem_write16(fill_cursor_51 + 2u, value6);
		mem_write16(fill_cursor_51, value6 >> 16);
		fill_cursor_52 = fill_cursor_51 - 4u;
		mem_write16(fill_cursor_52 + 2u, value5);
		mem_write16(fill_cursor_52, value5 >> 16);
		fill_cursor_53 = fill_cursor_52 - 4u;
		mem_write16(fill_cursor_53 + 2u, value4);
		mem_write16(fill_cursor_53, value4 >> 16);
		fill_cursor_54 = fill_cursor_53 - 4u;
		mem_write16(fill_cursor_54 + 2u, value3);
		mem_write16(fill_cursor_54, value3 >> 16);
		fill_cursor_55 = fill_cursor_54 - 4u;
		mem_write16(fill_cursor_55 + 2u, value2);
		mem_write16(fill_cursor_55, value2 >> 16);
		fill_cursor_56 = fill_cursor_55 - 4u;
		mem_write16(fill_cursor_56 + 2u, value1);
		mem_write16(fill_cursor_56, value1 >> 16);
		fill_cursor_57 = fill_cursor_56 - 4u;
		mem_write16(fill_cursor_57 + 2u, value8);
		mem_write16(fill_cursor_57, value8 >> 16);
		fill_cursor_58 = fill_cursor_57 - 4u;
		mem_write16(fill_cursor_58 + 2u, value7);
		mem_write16(fill_cursor_58, value7 >> 16);
		fill_cursor_59 = fill_cursor_58 - 4u;
		mem_write16(fill_cursor_59 + 2u, value6);
		mem_write16(fill_cursor_59, value6 >> 16);
		fill_cursor_60 = fill_cursor_59 - 4u;
		mem_write16(fill_cursor_60 + 2u, value5);
		mem_write16(fill_cursor_60, value5 >> 16);
		fill_cursor_61 = fill_cursor_60 - 4u;
		mem_write16(fill_cursor_61 + 2u, value4);
		mem_write16(fill_cursor_61, value4 >> 16);
		fill_cursor_62 = fill_cursor_61 - 4u;
		mem_write16(fill_cursor_62 + 2u, value3);
		mem_write16(fill_cursor_62, value3 >> 16);
		fill_cursor_63 = fill_cursor_62 - 4u;
		mem_write16(fill_cursor_63 + 2u, value2);
		mem_write16(fill_cursor_63, value2 >> 16);
		fill_cursor_64 = fill_cursor_63 - 4u;
		mem_write16(fill_cursor_64 + 2u, value1);
		mem_write16(fill_cursor_64, value1 >> 16);
		destination = fill_cursor_64;
		rows_left = count - 1u;
		count = rows_left;
	} while (rows_left != 0xFFFFu);
}

/* Unused: Fills a buffer with a repeating pair of zero words. */
void fill_buffer_with_zero_word_pairs(uint16_t count, uint32_t destination)
{
	uint32_t first_value = 0, second_value = 0;

	first_value = 0u;
	second_value = 0u;
	fill_interleaved_word_pairs(count, first_value, second_value, destination);
}

/* Fills count plus one rows of 256 bytes below the destination, working downward, with the four bytes of
   first_value on the even offsets and the four bytes of second_value on the odd ones, repeated, so each
   pair of bytes is one two-byte cell of the tile RAM. */
void fill_interleaved_word_pairs(uint16_t count, uint32_t first_value, uint32_t second_value, uint32_t destination)
{
	uint16_t rows_left = 0;

	do
	{
		io_write8(destination - 8u, first_value >> 24);
		io_write8(destination - 6u, first_value >> 16);
		io_write8(destination - 4u, first_value >> 8);
		io_write8(destination - 2u, first_value);
		io_write8(destination - 7u, second_value >> 24);
		io_write8(destination - 5u, second_value >> 16);
		io_write8(destination - 3u, second_value >> 8);
		io_write8(destination - 1u, second_value);
		io_write8(destination - 0x10u, first_value >> 24);
		io_write8(destination - 0xEu, first_value >> 16);
		io_write8(destination - 0xCu, first_value >> 8);
		io_write8(destination - 0xAu, first_value);
		io_write8(destination - 0xFu, second_value >> 24);
		io_write8(destination - 0xDu, second_value >> 16);
		io_write8(destination - 0xBu, second_value >> 8);
		io_write8(destination - 9u, second_value);
		io_write8(destination - 0x18u, first_value >> 24);
		io_write8(destination - 0x16u, first_value >> 16);
		io_write8(destination - 0x14u, first_value >> 8);
		io_write8(destination - 0x12u, first_value);
		io_write8(destination - 0x17u, second_value >> 24);
		io_write8(destination - 0x15u, second_value >> 16);
		io_write8(destination - 0x13u, second_value >> 8);
		io_write8(destination - 0x11u, second_value);
		io_write8(destination - 0x20u, first_value >> 24);
		io_write8(destination - 0x1Eu, first_value >> 16);
		io_write8(destination - 0x1Cu, first_value >> 8);
		io_write8(destination - 0x1Au, first_value);
		io_write8(destination - 0x1Fu, second_value >> 24);
		io_write8(destination - 0x1Du, second_value >> 16);
		io_write8(destination - 0x1Bu, second_value >> 8);
		io_write8(destination - 0x19u, second_value);
		io_write8(destination - 0x28u, first_value >> 24);
		io_write8(destination - 0x26u, first_value >> 16);
		io_write8(destination - 0x24u, first_value >> 8);
		io_write8(destination - 0x22u, first_value);
		io_write8(destination - 0x27u, second_value >> 24);
		io_write8(destination - 0x25u, second_value >> 16);
		io_write8(destination - 0x23u, second_value >> 8);
		io_write8(destination - 0x21u, second_value);
		io_write8(destination - 0x30u, first_value >> 24);
		io_write8(destination - 0x2Eu, first_value >> 16);
		io_write8(destination - 0x2Cu, first_value >> 8);
		io_write8(destination - 0x2Au, first_value);
		io_write8(destination - 0x2Fu, second_value >> 24);
		io_write8(destination - 0x2Du, second_value >> 16);
		io_write8(destination - 0x2Bu, second_value >> 8);
		io_write8(destination - 0x29u, second_value);
		io_write8(destination - 0x38u, first_value >> 24);
		io_write8(destination - 0x36u, first_value >> 16);
		io_write8(destination - 0x34u, first_value >> 8);
		io_write8(destination - 0x32u, first_value);
		io_write8(destination - 0x37u, second_value >> 24);
		io_write8(destination - 0x35u, second_value >> 16);
		io_write8(destination - 0x33u, second_value >> 8);
		io_write8(destination - 0x31u, second_value);
		io_write8(destination - 0x40u, first_value >> 24);
		io_write8(destination - 0x3Eu, first_value >> 16);
		io_write8(destination - 0x3Cu, first_value >> 8);
		io_write8(destination - 0x3Au, first_value);
		io_write8(destination - 0x3Fu, second_value >> 24);
		io_write8(destination - 0x3Du, second_value >> 16);
		io_write8(destination - 0x3Bu, second_value >> 8);
		io_write8(destination - 0x39u, second_value);
		io_write8(destination - 0x48u, first_value >> 24);
		io_write8(destination - 0x46u, first_value >> 16);
		io_write8(destination - 0x44u, first_value >> 8);
		io_write8(destination - 0x42u, first_value);
		io_write8(destination - 0x47u, second_value >> 24);
		io_write8(destination - 0x45u, second_value >> 16);
		io_write8(destination - 0x43u, second_value >> 8);
		io_write8(destination - 0x41u, second_value);
		io_write8(destination - 0x50u, first_value >> 24);
		io_write8(destination - 0x4Eu, first_value >> 16);
		io_write8(destination - 0x4Cu, first_value >> 8);
		io_write8(destination - 0x4Au, first_value);
		io_write8(destination - 0x4Fu, second_value >> 24);
		io_write8(destination - 0x4Du, second_value >> 16);
		io_write8(destination - 0x4Bu, second_value >> 8);
		io_write8(destination - 0x49u, second_value);
		io_write8(destination - 0x58u, first_value >> 24);
		io_write8(destination - 0x56u, first_value >> 16);
		io_write8(destination - 0x54u, first_value >> 8);
		io_write8(destination - 0x52u, first_value);
		io_write8(destination - 0x57u, second_value >> 24);
		io_write8(destination - 0x55u, second_value >> 16);
		io_write8(destination - 0x53u, second_value >> 8);
		io_write8(destination - 0x51u, second_value);
		io_write8(destination - 0x60u, first_value >> 24);
		io_write8(destination - 0x5Eu, first_value >> 16);
		io_write8(destination - 0x5Cu, first_value >> 8);
		io_write8(destination - 0x5Au, first_value);
		io_write8(destination - 0x5Fu, second_value >> 24);
		io_write8(destination - 0x5Du, second_value >> 16);
		io_write8(destination - 0x5Bu, second_value >> 8);
		io_write8(destination - 0x59u, second_value);
		io_write8(destination - 0x68u, first_value >> 24);
		io_write8(destination - 0x66u, first_value >> 16);
		io_write8(destination - 0x64u, first_value >> 8);
		io_write8(destination - 0x62u, first_value);
		io_write8(destination - 0x67u, second_value >> 24);
		io_write8(destination - 0x65u, second_value >> 16);
		io_write8(destination - 0x63u, second_value >> 8);
		io_write8(destination - 0x61u, second_value);
		io_write8(destination - 0x70u, first_value >> 24);
		io_write8(destination - 0x6Eu, first_value >> 16);
		io_write8(destination - 0x6Cu, first_value >> 8);
		io_write8(destination - 0x6Au, first_value);
		io_write8(destination - 0x6Fu, second_value >> 24);
		io_write8(destination - 0x6Du, second_value >> 16);
		io_write8(destination - 0x6Bu, second_value >> 8);
		io_write8(destination - 0x69u, second_value);
		io_write8(destination - 0x78u, first_value >> 24);
		io_write8(destination - 0x76u, first_value >> 16);
		io_write8(destination - 0x74u, first_value >> 8);
		io_write8(destination - 0x72u, first_value);
		io_write8(destination - 0x77u, second_value >> 24);
		io_write8(destination - 0x75u, second_value >> 16);
		io_write8(destination - 0x73u, second_value >> 8);
		io_write8(destination - 0x71u, second_value);
		io_write8(destination - 0x80u, first_value >> 24);
		io_write8(destination - 0x7Eu, first_value >> 16);
		io_write8(destination - 0x7Cu, first_value >> 8);
		io_write8(destination - 0x7Au, first_value);
		io_write8(destination - 0x7Fu, second_value >> 24);
		io_write8(destination - 0x7Du, second_value >> 16);
		io_write8(destination - 0x7Bu, second_value >> 8);
		io_write8(destination - 0x79u, second_value);
		io_write8(destination - 0x88u, first_value >> 24);
		io_write8(destination - 0x86u, first_value >> 16);
		io_write8(destination - 0x84u, first_value >> 8);
		io_write8(destination - 0x82u, first_value);
		io_write8(destination - 0x87u, second_value >> 24);
		io_write8(destination - 0x85u, second_value >> 16);
		io_write8(destination - 0x83u, second_value >> 8);
		io_write8(destination - 0x81u, second_value);
		io_write8(destination - 0x90u, first_value >> 24);
		io_write8(destination - 0x8Eu, first_value >> 16);
		io_write8(destination - 0x8Cu, first_value >> 8);
		io_write8(destination - 0x8Au, first_value);
		io_write8(destination - 0x8Fu, second_value >> 24);
		io_write8(destination - 0x8Du, second_value >> 16);
		io_write8(destination - 0x8Bu, second_value >> 8);
		io_write8(destination - 0x89u, second_value);
		io_write8(destination - 0x98u, first_value >> 24);
		io_write8(destination - 0x96u, first_value >> 16);
		io_write8(destination - 0x94u, first_value >> 8);
		io_write8(destination - 0x92u, first_value);
		io_write8(destination - 0x97u, second_value >> 24);
		io_write8(destination - 0x95u, second_value >> 16);
		io_write8(destination - 0x93u, second_value >> 8);
		io_write8(destination - 0x91u, second_value);
		io_write8(destination - 0xA0u, first_value >> 24);
		io_write8(destination - 0x9Eu, first_value >> 16);
		io_write8(destination - 0x9Cu, first_value >> 8);
		io_write8(destination - 0x9Au, first_value);
		io_write8(destination - 0x9Fu, second_value >> 24);
		io_write8(destination - 0x9Du, second_value >> 16);
		io_write8(destination - 0x9Bu, second_value >> 8);
		io_write8(destination - 0x99u, second_value);
		io_write8(destination - 0xA8u, first_value >> 24);
		io_write8(destination - 0xA6u, first_value >> 16);
		io_write8(destination - 0xA4u, first_value >> 8);
		io_write8(destination - 0xA2u, first_value);
		io_write8(destination - 0xA7u, second_value >> 24);
		io_write8(destination - 0xA5u, second_value >> 16);
		io_write8(destination - 0xA3u, second_value >> 8);
		io_write8(destination - 0xA1u, second_value);
		io_write8(destination - 0xB0u, first_value >> 24);
		io_write8(destination - 0xAEu, first_value >> 16);
		io_write8(destination - 0xACu, first_value >> 8);
		io_write8(destination - 0xAAu, first_value);
		io_write8(destination - 0xAFu, second_value >> 24);
		io_write8(destination - 0xADu, second_value >> 16);
		io_write8(destination - 0xABu, second_value >> 8);
		io_write8(destination - 0xA9u, second_value);
		io_write8(destination - 0xB8u, first_value >> 24);
		io_write8(destination - 0xB6u, first_value >> 16);
		io_write8(destination - 0xB4u, first_value >> 8);
		io_write8(destination - 0xB2u, first_value);
		io_write8(destination - 0xB7u, second_value >> 24);
		io_write8(destination - 0xB5u, second_value >> 16);
		io_write8(destination - 0xB3u, second_value >> 8);
		io_write8(destination - 0xB1u, second_value);
		io_write8(destination - 0xC0u, first_value >> 24);
		io_write8(destination - 0xBEu, first_value >> 16);
		io_write8(destination - 0xBCu, first_value >> 8);
		io_write8(destination - 0xBAu, first_value);
		io_write8(destination - 0xBFu, second_value >> 24);
		io_write8(destination - 0xBDu, second_value >> 16);
		io_write8(destination - 0xBBu, second_value >> 8);
		io_write8(destination - 0xB9u, second_value);
		io_write8(destination - 0xC8u, first_value >> 24);
		io_write8(destination - 0xC6u, first_value >> 16);
		io_write8(destination - 0xC4u, first_value >> 8);
		io_write8(destination - 0xC2u, first_value);
		io_write8(destination - 0xC7u, second_value >> 24);
		io_write8(destination - 0xC5u, second_value >> 16);
		io_write8(destination - 0xC3u, second_value >> 8);
		io_write8(destination - 0xC1u, second_value);
		io_write8(destination - 0xD0u, first_value >> 24);
		io_write8(destination - 0xCEu, first_value >> 16);
		io_write8(destination - 0xCCu, first_value >> 8);
		io_write8(destination - 0xCAu, first_value);
		io_write8(destination - 0xCFu, second_value >> 24);
		io_write8(destination - 0xCDu, second_value >> 16);
		io_write8(destination - 0xCBu, second_value >> 8);
		io_write8(destination - 0xC9u, second_value);
		io_write8(destination - 0xD8u, first_value >> 24);
		io_write8(destination - 0xD6u, first_value >> 16);
		io_write8(destination - 0xD4u, first_value >> 8);
		io_write8(destination - 0xD2u, first_value);
		io_write8(destination - 0xD7u, second_value >> 24);
		io_write8(destination - 0xD5u, second_value >> 16);
		io_write8(destination - 0xD3u, second_value >> 8);
		io_write8(destination - 0xD1u, second_value);
		io_write8(destination - 0xE0u, first_value >> 24);
		io_write8(destination - 0xDEu, first_value >> 16);
		io_write8(destination - 0xDCu, first_value >> 8);
		io_write8(destination - 0xDAu, first_value);
		io_write8(destination - 0xDFu, second_value >> 24);
		io_write8(destination - 0xDDu, second_value >> 16);
		io_write8(destination - 0xDBu, second_value >> 8);
		io_write8(destination - 0xD9u, second_value);
		io_write8(destination - 0xE8u, first_value >> 24);
		io_write8(destination - 0xE6u, first_value >> 16);
		io_write8(destination - 0xE4u, first_value >> 8);
		io_write8(destination - 0xE2u, first_value);
		io_write8(destination - 0xE7u, second_value >> 24);
		io_write8(destination - 0xE5u, second_value >> 16);
		io_write8(destination - 0xE3u, second_value >> 8);
		io_write8(destination - 0xE1u, second_value);
		io_write8(destination - 0xF0u, first_value >> 24);
		io_write8(destination - 0xEEu, first_value >> 16);
		io_write8(destination - 0xECu, first_value >> 8);
		io_write8(destination - 0xEAu, first_value);
		io_write8(destination - 0xEFu, second_value >> 24);
		io_write8(destination - 0xEDu, second_value >> 16);
		io_write8(destination - 0xEBu, second_value >> 8);
		io_write8(destination - 0xE9u, second_value);
		io_write8(destination - 0xF8u, first_value >> 24);
		io_write8(destination - 0xF6u, first_value >> 16);
		io_write8(destination - 0xF4u, first_value >> 8);
		io_write8(destination - 0xF2u, first_value);
		io_write8(destination - 0xF7u, second_value >> 24);
		io_write8(destination - 0xF5u, second_value >> 16);
		io_write8(destination - 0xF3u, second_value >> 8);
		io_write8(destination - 0xF1u, second_value);
		io_write8(destination - 0x100u, first_value >> 24);
		io_write8(destination - 0xFEu, first_value >> 16);
		io_write8(destination - 0xFCu, first_value >> 8);
		io_write8(destination - 0xFAu, first_value);
		io_write8(destination - 0xFFu, second_value >> 24);
		io_write8(destination - 0xFDu, second_value >> 16);
		io_write8(destination - 0xFBu, second_value >> 8);
		io_write8(destination - 0xF9u, second_value);
		destination -= 0x100u;
		rows_left = count - 1u;
		count = rows_left;
	} while (rows_left != 0xFFFFu);
}

/* Empty hook (a bare return): the bounty, high score and score screen frame handlers call it just before
   they dispatch on their state. */
void empty_scene_dispatch_hook(void)
{
}

/* Empty hook (a bare return): run_main_game_loop calls it each frame just before it dispatches on
   scene_step. */
void empty_main_game_loop_hook(void)
{
}

/* Empty hook (a bare return): dispatch_stage_display_state calls it first, before it dispatches on
   scene_substep. */
void empty_stage_display_hook(void)
{
}

/* Empty hook (a bare return): handle_frame_interrupt calls it right after process_coin_inputs, before it
   puts the carried values back. */
void empty_frame_interrupt_hook(void)
{
}

/* Empty hook (a bare return): begin_stage_initialization calls it last, after it clears the display and
   advances the wave buffer. */
void empty_stage_start_hook(void)
{
}

/* Empty hook (a bare return): process_dying_players_and_continues calls it when player 1 has run out of
   lives while the game is on. */
void empty_player_one_game_over_hook(void)
{
}

/* Empty hook (a bare return): process_dying_players_and_continues calls it when player 2 has run out of
   lives while the game is on. */
void empty_player_two_game_over_hook(void)
{
}

/* Empty hook (a bare return): process_player_joins calls it when player 1 has joined, after player 1's
   data is reset. */
void empty_player_one_join_hook(void)
{
}

/* Empty hook (a bare return): process_player_joins calls it when player 2 has joined, after player 2's
   data is reset. */
void empty_player_two_join_hook(void)
{
}

/* Zeroes the timed display entry table, the scene state variables and the whole sprite RAM (every
   object), through clear_display_entry_table, clear_scene_state and clear_all_objects. */
uint32_t clear_all_display_ram(void)
{
	clear_display_entry_table();
	clear_scene_state();
	return clear_all_objects();
}

/* Waits for a status bit of the board's input port to clear, then zeroes the whole sprite RAM (all 128
   objects, 16 KB) through fill_word_table_with_zeros. */
uint32_t clear_all_objects(void)
{
	uint16_t count = 0;
	uint32_t clear_result = 0, table = 0;

	do
	{
	} while ((io_read8(IO_1C0103) & 4u) != 0u);
	table = 0x184000u;
	count = 0x3Fu;
	clear_result = fill_word_table_with_zeros(count, table);
	return clear_result;
}

/* Gives each of the 128 objects its slot number, 0 up to 127, as its sprite_priority, the code the
   sprite chip sorts them by. */
void set_ascending_sprite_priorities(void)
{
	uint8_t sprite_priority = 0;
	uint16_t count = 0;
	uint32_t object = 0;
	uint16_t remaining = 0;

	object = SPRITE_RAM;
	count = 0x7Fu;
	sprite_priority = 0u;
	do
	{
		OBJECT(object)->sprite_priority = sprite_priority;
		sprite_priority++;
		remaining = count - 1u;
		count = remaining;
		object += 0x80u;
	} while (remaining != 0xFFFFu);
}

/* Unused: Gives each of the 128 objects a sprite_priority counting down from 127 to 0 in slot order, the
   reverse of set_ascending_sprite_priorities. */
void fill_sprite_priorities_with_descending_numbers(void)
{
	uint16_t sprite_priority = 0;
	uint32_t object = 0;
	uint16_t next_priority = 0;

	object = SPRITE_RAM;
	sprite_priority = 0x7Fu;
	do
	{
		OBJECT(object)->sprite_priority = sprite_priority;
		next_priority = sprite_priority - 1u;
		sprite_priority = next_priority;
		object += 0x80u;
	} while (next_priority != 0xFFFFu);
}

/* Zeroes the 3,328 bytes of work RAM below push_speed_x (the scene, bonus, boss damage and spawn state)
   through fill_word_table_with_zeros, and clears protection_command. */
void clear_scene_state(void)
{
	uint16_t count = 0;
	uint32_t table = 0;

	table = push_speed_x_ADDRESS;
	count = 0xCu;
	fill_word_table_with_zeros(count, table);
	protection_command = 0u;
}

/* Zeroes count plus one rows of 256 bytes below the given address, working downward and taking its zeros
   from zero_output_parameters; returns the last zero. */
uint32_t fill_word_table_with_zeros(uint16_t count, uint32_t table)
{
	uint32_t eighth_output = 0, fifth_output = 0, first_output = 0, fourth_output = 0, second_output = 0, seventh_output = 0, sixth_output = 0, third_output = 0;
	uint16_t rows_left = 0;
	uint32_t fill_cursor = 0, fill_cursor_2 = 0, fill_cursor_3 = 0, fill_cursor_4 = 0, fill_cursor_5 = 0, fill_cursor_6 = 0, fill_cursor_7 = 0, fill_cursor_8 = 0, fill_cursor_9 = 0, fill_cursor_10 = 0, fill_cursor_11 = 0, fill_cursor_12 = 0, fill_cursor_13 = 0, fill_cursor_14 = 0, fill_cursor_15 = 0, fill_cursor_16 = 0, fill_cursor_17 = 0, fill_cursor_18 = 0, fill_cursor_19 = 0, fill_cursor_20 = 0, fill_cursor_21 = 0, fill_cursor_22 = 0, fill_cursor_23 = 0, fill_cursor_24 = 0, fill_cursor_25 = 0, fill_cursor_26 = 0, fill_cursor_27 = 0, fill_cursor_28 = 0, fill_cursor_29 = 0, fill_cursor_30 = 0, fill_cursor_31 = 0, fill_cursor_32 = 0, fill_cursor_33 = 0, fill_cursor_34 = 0, fill_cursor_35 = 0, fill_cursor_36 = 0, fill_cursor_37 = 0, fill_cursor_38 = 0, fill_cursor_39 = 0, fill_cursor_40 = 0, fill_cursor_41 = 0, fill_cursor_42 = 0, fill_cursor_43 = 0, fill_cursor_44 = 0, fill_cursor_45 = 0, fill_cursor_46 = 0, fill_cursor_47 = 0, fill_cursor_48 = 0, fill_cursor_49 = 0, fill_cursor_50 = 0, fill_cursor_51 = 0, fill_cursor_52 = 0, fill_cursor_53 = 0, fill_cursor_54 = 0, fill_cursor_55 = 0, fill_cursor_56 = 0, fill_cursor_57 = 0, fill_cursor_58 = 0, fill_cursor_59 = 0, fill_cursor_60 = 0, fill_cursor_61 = 0, fill_cursor_62 = 0, fill_cursor_63 = 0, fill_cursor_64 = 0;

	zero_output_parameters(&first_output, &second_output, &third_output, &fourth_output, &fifth_output, &sixth_output, &seventh_output, &eighth_output);
	do
	{
		fill_cursor = table - 4u;
		mem_write16(fill_cursor + 2u, eighth_output);
		mem_write16(fill_cursor, eighth_output >> 16);
		fill_cursor_2 = fill_cursor - 4u;
		mem_write16(fill_cursor_2 + 2u, seventh_output);
		mem_write16(fill_cursor_2, seventh_output >> 16);
		fill_cursor_3 = fill_cursor_2 - 4u;
		mem_write16(fill_cursor_3 + 2u, sixth_output);
		mem_write16(fill_cursor_3, sixth_output >> 16);
		fill_cursor_4 = fill_cursor_3 - 4u;
		mem_write16(fill_cursor_4 + 2u, fifth_output);
		mem_write16(fill_cursor_4, fifth_output >> 16);
		fill_cursor_5 = fill_cursor_4 - 4u;
		mem_write16(fill_cursor_5 + 2u, fourth_output);
		mem_write16(fill_cursor_5, fourth_output >> 16);
		fill_cursor_6 = fill_cursor_5 - 4u;
		mem_write16(fill_cursor_6 + 2u, third_output);
		mem_write16(fill_cursor_6, third_output >> 16);
		fill_cursor_7 = fill_cursor_6 - 4u;
		mem_write16(fill_cursor_7 + 2u, second_output);
		mem_write16(fill_cursor_7, second_output >> 16);
		fill_cursor_8 = fill_cursor_7 - 4u;
		mem_write16(fill_cursor_8 + 2u, first_output);
		mem_write16(fill_cursor_8, first_output >> 16);
		fill_cursor_9 = fill_cursor_8 - 4u;
		mem_write16(fill_cursor_9 + 2u, eighth_output);
		mem_write16(fill_cursor_9, eighth_output >> 16);
		fill_cursor_10 = fill_cursor_9 - 4u;
		mem_write16(fill_cursor_10 + 2u, seventh_output);
		mem_write16(fill_cursor_10, seventh_output >> 16);
		fill_cursor_11 = fill_cursor_10 - 4u;
		mem_write16(fill_cursor_11 + 2u, sixth_output);
		mem_write16(fill_cursor_11, sixth_output >> 16);
		fill_cursor_12 = fill_cursor_11 - 4u;
		mem_write16(fill_cursor_12 + 2u, fifth_output);
		mem_write16(fill_cursor_12, fifth_output >> 16);
		fill_cursor_13 = fill_cursor_12 - 4u;
		mem_write16(fill_cursor_13 + 2u, fourth_output);
		mem_write16(fill_cursor_13, fourth_output >> 16);
		fill_cursor_14 = fill_cursor_13 - 4u;
		mem_write16(fill_cursor_14 + 2u, third_output);
		mem_write16(fill_cursor_14, third_output >> 16);
		fill_cursor_15 = fill_cursor_14 - 4u;
		mem_write16(fill_cursor_15 + 2u, second_output);
		mem_write16(fill_cursor_15, second_output >> 16);
		fill_cursor_16 = fill_cursor_15 - 4u;
		mem_write16(fill_cursor_16 + 2u, first_output);
		mem_write16(fill_cursor_16, first_output >> 16);
		fill_cursor_17 = fill_cursor_16 - 4u;
		mem_write16(fill_cursor_17 + 2u, eighth_output);
		mem_write16(fill_cursor_17, eighth_output >> 16);
		fill_cursor_18 = fill_cursor_17 - 4u;
		mem_write16(fill_cursor_18 + 2u, seventh_output);
		mem_write16(fill_cursor_18, seventh_output >> 16);
		fill_cursor_19 = fill_cursor_18 - 4u;
		mem_write16(fill_cursor_19 + 2u, sixth_output);
		mem_write16(fill_cursor_19, sixth_output >> 16);
		fill_cursor_20 = fill_cursor_19 - 4u;
		mem_write16(fill_cursor_20 + 2u, fifth_output);
		mem_write16(fill_cursor_20, fifth_output >> 16);
		fill_cursor_21 = fill_cursor_20 - 4u;
		mem_write16(fill_cursor_21 + 2u, fourth_output);
		mem_write16(fill_cursor_21, fourth_output >> 16);
		fill_cursor_22 = fill_cursor_21 - 4u;
		mem_write16(fill_cursor_22 + 2u, third_output);
		mem_write16(fill_cursor_22, third_output >> 16);
		fill_cursor_23 = fill_cursor_22 - 4u;
		mem_write16(fill_cursor_23 + 2u, second_output);
		mem_write16(fill_cursor_23, second_output >> 16);
		fill_cursor_24 = fill_cursor_23 - 4u;
		mem_write16(fill_cursor_24 + 2u, first_output);
		mem_write16(fill_cursor_24, first_output >> 16);
		fill_cursor_25 = fill_cursor_24 - 4u;
		mem_write16(fill_cursor_25 + 2u, eighth_output);
		mem_write16(fill_cursor_25, eighth_output >> 16);
		fill_cursor_26 = fill_cursor_25 - 4u;
		mem_write16(fill_cursor_26 + 2u, seventh_output);
		mem_write16(fill_cursor_26, seventh_output >> 16);
		fill_cursor_27 = fill_cursor_26 - 4u;
		mem_write16(fill_cursor_27 + 2u, sixth_output);
		mem_write16(fill_cursor_27, sixth_output >> 16);
		fill_cursor_28 = fill_cursor_27 - 4u;
		mem_write16(fill_cursor_28 + 2u, fifth_output);
		mem_write16(fill_cursor_28, fifth_output >> 16);
		fill_cursor_29 = fill_cursor_28 - 4u;
		mem_write16(fill_cursor_29 + 2u, fourth_output);
		mem_write16(fill_cursor_29, fourth_output >> 16);
		fill_cursor_30 = fill_cursor_29 - 4u;
		mem_write16(fill_cursor_30 + 2u, third_output);
		mem_write16(fill_cursor_30, third_output >> 16);
		fill_cursor_31 = fill_cursor_30 - 4u;
		mem_write16(fill_cursor_31 + 2u, second_output);
		mem_write16(fill_cursor_31, second_output >> 16);
		fill_cursor_32 = fill_cursor_31 - 4u;
		mem_write16(fill_cursor_32 + 2u, first_output);
		mem_write16(fill_cursor_32, first_output >> 16);
		fill_cursor_33 = fill_cursor_32 - 4u;
		mem_write16(fill_cursor_33 + 2u, eighth_output);
		mem_write16(fill_cursor_33, eighth_output >> 16);
		fill_cursor_34 = fill_cursor_33 - 4u;
		mem_write16(fill_cursor_34 + 2u, seventh_output);
		mem_write16(fill_cursor_34, seventh_output >> 16);
		fill_cursor_35 = fill_cursor_34 - 4u;
		mem_write16(fill_cursor_35 + 2u, sixth_output);
		mem_write16(fill_cursor_35, sixth_output >> 16);
		fill_cursor_36 = fill_cursor_35 - 4u;
		mem_write16(fill_cursor_36 + 2u, fifth_output);
		mem_write16(fill_cursor_36, fifth_output >> 16);
		fill_cursor_37 = fill_cursor_36 - 4u;
		mem_write16(fill_cursor_37 + 2u, fourth_output);
		mem_write16(fill_cursor_37, fourth_output >> 16);
		fill_cursor_38 = fill_cursor_37 - 4u;
		mem_write16(fill_cursor_38 + 2u, third_output);
		mem_write16(fill_cursor_38, third_output >> 16);
		fill_cursor_39 = fill_cursor_38 - 4u;
		mem_write16(fill_cursor_39 + 2u, second_output);
		mem_write16(fill_cursor_39, second_output >> 16);
		fill_cursor_40 = fill_cursor_39 - 4u;
		mem_write16(fill_cursor_40 + 2u, first_output);
		mem_write16(fill_cursor_40, first_output >> 16);
		fill_cursor_41 = fill_cursor_40 - 4u;
		mem_write16(fill_cursor_41 + 2u, eighth_output);
		mem_write16(fill_cursor_41, eighth_output >> 16);
		fill_cursor_42 = fill_cursor_41 - 4u;
		mem_write16(fill_cursor_42 + 2u, seventh_output);
		mem_write16(fill_cursor_42, seventh_output >> 16);
		fill_cursor_43 = fill_cursor_42 - 4u;
		mem_write16(fill_cursor_43 + 2u, sixth_output);
		mem_write16(fill_cursor_43, sixth_output >> 16);
		fill_cursor_44 = fill_cursor_43 - 4u;
		mem_write16(fill_cursor_44 + 2u, fifth_output);
		mem_write16(fill_cursor_44, fifth_output >> 16);
		fill_cursor_45 = fill_cursor_44 - 4u;
		mem_write16(fill_cursor_45 + 2u, fourth_output);
		mem_write16(fill_cursor_45, fourth_output >> 16);
		fill_cursor_46 = fill_cursor_45 - 4u;
		mem_write16(fill_cursor_46 + 2u, third_output);
		mem_write16(fill_cursor_46, third_output >> 16);
		fill_cursor_47 = fill_cursor_46 - 4u;
		mem_write16(fill_cursor_47 + 2u, second_output);
		mem_write16(fill_cursor_47, second_output >> 16);
		fill_cursor_48 = fill_cursor_47 - 4u;
		mem_write16(fill_cursor_48 + 2u, first_output);
		mem_write16(fill_cursor_48, first_output >> 16);
		fill_cursor_49 = fill_cursor_48 - 4u;
		mem_write16(fill_cursor_49 + 2u, eighth_output);
		mem_write16(fill_cursor_49, eighth_output >> 16);
		fill_cursor_50 = fill_cursor_49 - 4u;
		mem_write16(fill_cursor_50 + 2u, seventh_output);
		mem_write16(fill_cursor_50, seventh_output >> 16);
		fill_cursor_51 = fill_cursor_50 - 4u;
		mem_write16(fill_cursor_51 + 2u, sixth_output);
		mem_write16(fill_cursor_51, sixth_output >> 16);
		fill_cursor_52 = fill_cursor_51 - 4u;
		mem_write16(fill_cursor_52 + 2u, fifth_output);
		mem_write16(fill_cursor_52, fifth_output >> 16);
		fill_cursor_53 = fill_cursor_52 - 4u;
		mem_write16(fill_cursor_53 + 2u, fourth_output);
		mem_write16(fill_cursor_53, fourth_output >> 16);
		fill_cursor_54 = fill_cursor_53 - 4u;
		mem_write16(fill_cursor_54 + 2u, third_output);
		mem_write16(fill_cursor_54, third_output >> 16);
		fill_cursor_55 = fill_cursor_54 - 4u;
		mem_write16(fill_cursor_55 + 2u, second_output);
		mem_write16(fill_cursor_55, second_output >> 16);
		fill_cursor_56 = fill_cursor_55 - 4u;
		mem_write16(fill_cursor_56 + 2u, first_output);
		mem_write16(fill_cursor_56, first_output >> 16);
		fill_cursor_57 = fill_cursor_56 - 4u;
		mem_write16(fill_cursor_57 + 2u, eighth_output);
		mem_write16(fill_cursor_57, eighth_output >> 16);
		fill_cursor_58 = fill_cursor_57 - 4u;
		mem_write16(fill_cursor_58 + 2u, seventh_output);
		mem_write16(fill_cursor_58, seventh_output >> 16);
		fill_cursor_59 = fill_cursor_58 - 4u;
		mem_write16(fill_cursor_59 + 2u, sixth_output);
		mem_write16(fill_cursor_59, sixth_output >> 16);
		fill_cursor_60 = fill_cursor_59 - 4u;
		mem_write16(fill_cursor_60 + 2u, fifth_output);
		mem_write16(fill_cursor_60, fifth_output >> 16);
		fill_cursor_61 = fill_cursor_60 - 4u;
		mem_write16(fill_cursor_61 + 2u, fourth_output);
		mem_write16(fill_cursor_61, fourth_output >> 16);
		fill_cursor_62 = fill_cursor_61 - 4u;
		mem_write16(fill_cursor_62 + 2u, third_output);
		mem_write16(fill_cursor_62, third_output >> 16);
		fill_cursor_63 = fill_cursor_62 - 4u;
		mem_write16(fill_cursor_63 + 2u, second_output);
		mem_write16(fill_cursor_63, second_output >> 16);
		fill_cursor_64 = fill_cursor_63 - 4u;
		mem_write16(fill_cursor_64 + 2u, first_output);
		mem_write16(fill_cursor_64, first_output >> 16);
		table = fill_cursor_64;
		rows_left = count - 1u;
		count = rows_left;
	} while (rows_left != 0xFFFFu);
	return seventh_output;
}

/* Sets eight output parameters to zero through their pointers. */
void zero_output_parameters(uint32_t *p_first_output, uint32_t *p_second_output, uint32_t *p_third_output, uint32_t *p_fourth_output, uint32_t *p_fifth_output, uint32_t *p_sixth_output, uint32_t *p_seventh_output, uint32_t *p_eighth_output)
{
	*p_first_output = 0u;
	*p_second_output = 0u;
	*p_third_output = 0u;
	*p_fourth_output = 0u;
	*p_fifth_output = 0u;
	*p_sixth_output = 0u;
	*p_seventh_output = 0u;
	*p_eighth_output = 0u;
}

/* Zeroes the 704 bytes of work RAM that hold the timed palette and text display entries (the slots
   step_colour_cycles and step_first_bank_colour_cycles walk), using the zeros from
   zero_output_parameters. */
void clear_display_entry_table(void)
{
	uint16_t count = 0;
	uint32_t eighth_output = 0, entry_table_cursor = 0, fifth_output = 0, first_output = 0, fourth_output = 0, second_output = 0, seventh_output = 0, sixth_output = 0, third_output = 0;
	uint16_t remaining_blocks = 0;
	uint32_t block_addr_minus = 0, block_addr_minus_8 = 0, block_addr_minus_c = 0, block_addr_minus_10 = 0, block_addr_minus_14 = 0, block_addr_minus_18 = 0, block_addr_minus_1c = 0, block_addr_minus_20 = 0, block_addr_minus_24 = 0, block_addr_minus_28 = 0, block_addr_minus_2c = 0, block_addr_minus_30 = 0, block_addr_minus_34 = 0, block_addr_minus_38 = 0, block_addr_minus_3c = 0, block_addr_minus_40 = 0;

	entry_table_cursor = 0x104A00u;
	count = 0xAu;
	zero_output_parameters(&first_output, &second_output, &third_output, &fourth_output, &fifth_output, &sixth_output, &seventh_output, &eighth_output);
	do
	{
		block_addr_minus = entry_table_cursor - 4u;
		mem_write16(block_addr_minus + 2u, eighth_output);
		mem_write16(block_addr_minus, eighth_output >> 16);
		block_addr_minus_8 = block_addr_minus - 4u;
		mem_write16(block_addr_minus_8 + 2u, seventh_output);
		mem_write16(block_addr_minus_8, seventh_output >> 16);
		block_addr_minus_c = block_addr_minus_8 - 4u;
		mem_write16(block_addr_minus_c + 2u, sixth_output);
		mem_write16(block_addr_minus_c, sixth_output >> 16);
		block_addr_minus_10 = block_addr_minus_c - 4u;
		mem_write16(block_addr_minus_10 + 2u, fifth_output);
		mem_write16(block_addr_minus_10, fifth_output >> 16);
		block_addr_minus_14 = block_addr_minus_10 - 4u;
		mem_write16(block_addr_minus_14 + 2u, fourth_output);
		mem_write16(block_addr_minus_14, fourth_output >> 16);
		block_addr_minus_18 = block_addr_minus_14 - 4u;
		mem_write16(block_addr_minus_18 + 2u, third_output);
		mem_write16(block_addr_minus_18, third_output >> 16);
		block_addr_minus_1c = block_addr_minus_18 - 4u;
		mem_write16(block_addr_minus_1c + 2u, second_output);
		mem_write16(block_addr_minus_1c, second_output >> 16);
		block_addr_minus_20 = block_addr_minus_1c - 4u;
		mem_write16(block_addr_minus_20 + 2u, first_output);
		mem_write16(block_addr_minus_20, first_output >> 16);
		block_addr_minus_24 = block_addr_minus_20 - 4u;
		mem_write16(block_addr_minus_24 + 2u, eighth_output);
		mem_write16(block_addr_minus_24, eighth_output >> 16);
		block_addr_minus_28 = block_addr_minus_24 - 4u;
		mem_write16(block_addr_minus_28 + 2u, seventh_output);
		mem_write16(block_addr_minus_28, seventh_output >> 16);
		block_addr_minus_2c = block_addr_minus_28 - 4u;
		mem_write16(block_addr_minus_2c + 2u, sixth_output);
		mem_write16(block_addr_minus_2c, sixth_output >> 16);
		block_addr_minus_30 = block_addr_minus_2c - 4u;
		mem_write16(block_addr_minus_30 + 2u, fifth_output);
		mem_write16(block_addr_minus_30, fifth_output >> 16);
		block_addr_minus_34 = block_addr_minus_30 - 4u;
		mem_write16(block_addr_minus_34 + 2u, fourth_output);
		mem_write16(block_addr_minus_34, fourth_output >> 16);
		block_addr_minus_38 = block_addr_minus_34 - 4u;
		mem_write16(block_addr_minus_38 + 2u, third_output);
		mem_write16(block_addr_minus_38, third_output >> 16);
		block_addr_minus_3c = block_addr_minus_38 - 4u;
		mem_write16(block_addr_minus_3c + 2u, second_output);
		mem_write16(block_addr_minus_3c, second_output >> 16);
		block_addr_minus_40 = block_addr_minus_3c - 4u;
		mem_write16(block_addr_minus_40 + 2u, first_output);
		mem_write16(block_addr_minus_40, first_output >> 16);
		entry_table_cursor = block_addr_minus_40;
		remaining_blocks = count - 1u;
		count = remaining_blocks;
	} while (remaining_blocks != 0xFFFFu);
}

/* Clears every player's lives and per-life state (scores and extend counters stay) with
   clear_player_one_state to clear_player_four_state, then the stage progress variables with
   clear_stage_progress_state. */
void reset_players_and_stage_state(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	clear_player_one_state(&ignored, &ignored_2);
	clear_player_two_state(&ignored, &ignored_2);
	clear_player_three_state(&ignored, &ignored_2);
	clear_player_four_state(&ignored, &ignored_2);
	clear_stage_progress_state();
}

/* Zeroes the 128 bytes of work RAM that start at stage_number, the stage and round state (stage_area,
   the flags, the lives lost per player, difficulty_rank, spawn_clock and the like), through
   clear_memory_bytes. */
void clear_stage_progress_state(void)
{
	uint8_t count = 0;
	uint32_t target_address = 0;

	count = 0x7Fu;
	target_address = stage_number_ADDRESS;
	probe_x_8_15 = 0x7Fu;
	clear_memory_bytes(count, target_address);
}

/* Zeroes player 1's lives and the byte after it, then the bytes from p1_continue_timer to the end of the
   player's block, leaving the next extend threshold, p1_score and p1_extends alone; hands back zero. */
void clear_player_one_state(uint32_t *p_count, uint32_t *p_result)
{
	uint8_t count = 0;
	uint32_t target_address = 0;

	count = 1u;
	target_address = PLAYER_RECORD_ADDRESS(0);
	probe_x_8_15 = 1u;
	clear_memory_bytes(count, target_address);
	*p_count = 0x34u;
	target_address = p1_continue_timer_ADDRESS;
	probe_x_8_15 = 0x34u;
	*p_result = clear_memory_bytes(*p_count, target_address);
}

/* Zeroes player 2's lives and the byte after it, then the bytes from p2_continue_timer to the end of the
   player's block, leaving the next extend threshold, p2_score and p2_extends alone; hands back zero. */
void clear_player_two_state(uint32_t *p_count, uint32_t *p_result)
{
	uint8_t count = 0;
	uint32_t target_address = 0;

	count = 1u;
	target_address = PLAYER_RECORD_ADDRESS(1);
	probe_x_8_15 = 1u;
	clear_memory_bytes(count, target_address);
	*p_count = 0x34u;
	target_address = p2_continue_timer_ADDRESS;
	probe_x_8_15 = 0x34u;
	*p_result = clear_memory_bytes(*p_count, target_address);
}

/* Zeroes player 3's lives and the byte after it, then the bytes from p3_continue_timer to the end of the
   player's block, leaving the next extend threshold, p3_score and p3_extends alone; hands back zero. */
void clear_player_three_state(uint32_t *p_count, uint32_t *p_result)
{
	uint8_t count = 0;
	uint32_t target_address = 0;

	count = 1u;
	target_address = PLAYER_RECORD_ADDRESS(2);
	probe_x_8_15 = 1u;
	clear_memory_bytes(count, target_address);
	*p_count = 0x34u;
	target_address = p3_continue_timer_ADDRESS;
	probe_x_8_15 = 0x34u;
	*p_result = clear_memory_bytes(*p_count, target_address);
}

/* Zeroes player 4's lives and the byte after it, then the bytes from p4_continue_timer to the end of the
   player's block, leaving the next extend threshold, p4_score and p4_extends alone; hands back zero. */
void clear_player_four_state(uint32_t *p_count, uint32_t *p_result)
{
	uint8_t count = 0;
	uint32_t target_address = 0;

	count = 1u;
	target_address = PLAYER_RECORD_ADDRESS(3);
	probe_x_8_15 = 1u;
	clear_memory_bytes(count, target_address);
	*p_count = 0x34u;
	target_address = p4_continue_timer_ADDRESS;
	probe_x_8_15 = 0x34u;
	*p_result = clear_memory_bytes(*p_count, target_address);
}

/* Writes zero to count plus one bytes from the target address on, the count's high byte coming from
   probe_x_8_15, and returns zero (probe_y_0_15 is left at zero too). */
uint32_t clear_memory_bytes(uint16_t count, uint32_t target_address)
{
	uint32_t fill_byte = 0;
	uint16_t bytes_remaining = 0;

	fill_byte = 0u;
	do
	{
		mem_write8(target_address, fill_byte);
		count = (count & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		bytes_remaining = count - 1u;
		count = bytes_remaining;
		probe_x_8_15 = count;
		target_address++;
	} while (bytes_remaining != 0xFFFFu);
	probe_y_0_15 = fill_byte;
	return fill_byte;
}
