/**
 *    Name:        system/frame.c
 *    Description: the VBLANK interrupt and the frame's work: the inputs, the game's states and the frame's jobs
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Trap handler that raises the interrupt mask to level 6 and keeps the other status bits, so the frame
   interrupt cannot run until the mask is lowered again; used around the board's ROM check and the saving
   of the settings. */
void set_interrupt_mask_six(void)
{
	uint16_t caller_status = 0;

	caller_status = read_status();
	write_status(STATUS_SUPERVISOR | STATUS_MASK(6u));
	take_interrupts();
	caller_status |= STATUS_MASK(6u);
	write_status(caller_status);
	take_interrupts();
}

/* Trap handler that clears the interrupt mask to level 0 and keeps the other status bits, so the frame
   interrupt runs again; the counterpart of the level 6 handler, used after the board's ROM check and the
   saving of the settings. */
void set_interrupt_mask_zero(void)
{
	uint16_t caller_status = 0;

	caller_status = read_status();
	write_status(STATUS_SUPERVISOR | STATUS_MASK(0u));
	take_interrupts();
	caller_status &= ~STATUS_MASK(7u);
	write_status(caller_status);
	take_interrupts();
}

/* Trap handler that sets the interrupt mask to level 6, clears the tile chip control and starts the full
   hardware test (palette, tile RAM, sound board and EEPROM checks). */
void reset_and_run_hardware_test(uint32_t *p_out_d0, uint32_t *p_buffer)
{
	uint32_t ignored = 0;

	write_status(STATUS_SUPERVISOR | STATUS_MASK(6u));
	take_interrupts();
	io_write8(TILES_603A00, 0u);
	run_full_hardware_test(p_out_d0, p_buffer, &ignored);
}

/* Trap handler that sets the interrupt mask to level 6, clears the tile chip control and starts the
   game's initialisation, which ends in the job queue loop. */
void reset_and_run_game_init(uint32_t *p_out_d0, uint32_t *p_buffer)
{
	uint32_t ignored = 0;

	write_status(STATUS_SUPERVISOR | STATUS_MASK(6u));
	take_interrupts();
	io_write8(TILES_603A00, 0u);
	init_game_and_run_display_loop(p_out_d0, p_buffer, &ignored);
}

/* Hangs in an endless loop: the handler of every unused exception vector, and where the game's checks
   end up on a state that must never happen. */
void halt_forever(void)
{
	for (;;)
	{
	}
}

/* Unused: Fills a column of 28 tile cells in tile RAM with the given tile code and a zero attribute
   byte, one cell per row. */
void fill_tile_column_with_pattern_byte(uint8_t pattern_byte)
{
	uint16_t count = 0;
	uint32_t tile_write_addr = 0;
	uint16_t rows_left = 0;

	tile_write_addr = TILE_RAM + 0x11Au;
	count = 0x1Bu;
	do
	{
		io_write8(tile_write_addr, 0u);
		io_write8(tile_write_addr + 1u, pattern_byte);
		tile_write_addr += 0x80u;
		rows_left = count - 1u;
		count = rows_left;
	} while (rows_left != 0xFFFFu);
}

/* The frame interrupt handler: it runs process_coin_inputs and, unless the previous frame is still being
   handled (vblank_busy), counts the frame in vblank_count, sends the next queued sound command, reads
   the inputs, updates the video layers and runs the step of the current game_mode (power-on screens,
   attract, game or test mode), then clears credits_this_frame. */
void handle_frame_interrupt(void)
{
	uint8_t command = 0, sixth_input_value = 0;
	uint32_t input_state_a = 0, input_state_b = 0, input_state_c = 0, input_state_d = 0, saved_sound_command = 0, sprite_control_word = 0;
	uint32_t saved_script_arguments = 0, saved_nearby_player = 0, stack = 0, saved_ground_distance = 0, saved_probe_tile_kind = 0, saved_probe_tile_number = 0, saved_second_probe_x = 0, saved_probe_y = 0, saved_probe_x = 0;
	uint8_t watchdog_status = 0;

	saved_probe_x = (probe_x_0_7 & 0xFFu) | (probe_x_8_15 & 0xFF00u) | (probe_x_16_31 & ~0xFFFFu);
	saved_probe_y = (probe_y_0_15 & 0xFFFFu) | (probe_y_16_31 & ~0xFFFFu);
	saved_second_probe_x = (second_probe_x_0_15 & 0xFFFFu) | (second_probe_x_16_31 & ~0xFFFFu);
	saved_probe_tile_number = (probe_tile_number_0_7 & 0xFFu) | (probe_tile_number_8_15 & 0xFF00u) | (probe_tile_number_16_31 & ~0xFFFFu);
	saved_probe_tile_kind = (probe_tile_kind_0_15 & 0xFFFFu) | (probe_tile_kind_16_31 & ~0xFFFFu);
	saved_ground_distance = (ground_distance_0_7 & 0xFFu) | (ground_distance_8_31 & ~0xFFu);
	stack = (fetch_x_offset_0_7 & 0xFFu) | (fetch_x_offset_8_15 & 0xFF00u) | (fetch_x_offset_16_31 & ~0xFFFFu);
	saved_nearby_player = nearby_player;
	saved_script_arguments = script_arguments;
	tile_chip_control &= ~4u;
	io_write8(TILES_603A00, tile_chip_control);
	watchdog_status = io_read8(IO_1C0401);
	shift_input_history();
	process_coin_inputs();
	empty_frame_interrupt_hook();
	sprite_control_word = saved_probe_x;
	probe_y_0_15 = saved_probe_y;
	second_probe_x_0_15 = saved_second_probe_x;
	probe_tile_number_8_15 = saved_probe_tile_number;
	probe_tile_kind_0_15 = saved_probe_tile_kind;
	ground_distance_0_7 = saved_ground_distance;
	saved_sound_command = stack;
	fetch_x_offset_0_7 = saved_sound_command;
	fetch_x_offset_16_31 = saved_sound_command;
	nearby_player = saved_nearby_player;
	script_arguments = saved_script_arguments;
	tile_chip_control |= 4u;
	io_write8(TILES_603A00, tile_chip_control);
	if (vblank_busy != 0u)
	{
		return_from_exception();
		return;
	}
	vblank_busy = 0xFFu;
	io_write8(SPRITE_CONTROL_5A000C, sprite_control_word);
	write_status(STATUS_MASK(0u));
	probe_x_0_7 = sprite_control_word;
	probe_x_8_15 = sprite_control_word;
	take_interrupts();
	vblank_count++;
	command = fetch_x_offset_0_7 & 0xFFu;
	dequeue_sound_byte(command);
	input_state_a = probe_y_0_15 & 0xFFFFu;
	input_state_b = second_probe_x_0_15 & 0xFF00u;
	input_state_c = probe_tile_number_8_15 & 0xFF00u;
	input_state_d = probe_tile_kind_0_15 & 0xFFFFu;
	sixth_input_value = ground_distance_0_7 & 0xFFu;
	read_and_shift_inputs(sixth_input_value, &sprite_control_word, &input_state_a, &input_state_b, &input_state_c, &input_state_d);
	probe_x_8_15 = sprite_control_word;
	probe_y_0_15 = input_state_a;
	second_probe_x_0_15 = input_state_b & 0xFF00u;
	probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | (input_state_d & 0xFFu);
	update_video_layers();
	vblank_cleared_hold = 0u;
	do
	{
	} while ((io_read8(IO_1C0103) & 4u) != 0u);
	switch (game_mode)
	{
	case 0:
		dispatch_power_on_step();
		break;
	case 1:
		dispatch_attract_step(sprite_control_word, input_state_a, input_state_b, input_state_c, input_state_d);
		break;
	case 2:
		dispatch_game_mode_scene(sprite_control_word, input_state_a, input_state_b, input_state_c, input_state_d);
		break;
	case 3:
		dispatch_test_mode_step();
		break;
	}
	credits_this_frame = 0u;
	vblank_busy = 0u;
}

/* Moves the coin switch readings one frame back (coin_inputs into coin_inputs_last, then
   coin_inputs_before and coin_inputs_oldest) and reads the coin switches, inverted, into coin_inputs. */
void shift_input_history(void)
{
	coin_inputs_oldest = coin_inputs_before;
	coin_inputs_before = coin_inputs_last;
	coin_inputs_last = coin_inputs;
	coin_inputs = ~io_read8(IO_1C0101);
}

/* Moves the frame history of the system switches, the board switches and the four players' controls one
   frame back, then reads them again, inverted, into system_inputs, p1_controls to p4_controls and
   board_inputs, and adds the first two players' controls into random_input_mix; the five values it was
   given come back sign-extended. */
void read_and_shift_inputs(uint8_t sixth_input_value, uint32_t *p_first_input_value, uint32_t *p_second_input_value, uint32_t *p_third_input_value, uint32_t *p_fourth_input_value, uint32_t *p_fifth_input_value)
{
	uint16_t first_input_value = (uint16_t)*p_first_input_value;
	uint16_t second_input_value = (uint16_t)*p_second_input_value;
	uint16_t third_input_value = (uint16_t)*p_third_input_value;
	uint16_t fourth_input_value = (uint16_t)*p_fourth_input_value;
	uint16_t fifth_input_value = (uint16_t)*p_fifth_input_value;
	uint8_t player1_controls = 0, player2_controls = 0;
	uint32_t fifth_input_sign_extended = 0, first_input_sign_extended = 0, fourth_input_sign_extended = 0, second_input_sign_extended = 0, third_input_sign_extended = 0;
	uint16_t stack = 0, saved_fifth_input = 0, saved_fourth_input = 0, saved_third_input = 0, saved_second_input = 0, saved_first_input = 0;

	system_inputs_oldest = system_inputs_before;
	system_inputs_before = system_inputs_last;
	system_inputs_last = system_inputs;
	board_inputs_oldest = board_inputs_before;
	board_inputs_before = board_inputs_last;
	board_inputs_last = board_inputs;
	controls_three_frames_ago = controls_two_frames_ago;
	controls_two_frames_ago = AT32(CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(4))->buttons, -3);
	AT32(CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(4))->buttons, -3) = AT32(CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons, -3);
	saved_first_input = first_input_value;
	saved_second_input = second_input_value;
	saved_third_input = third_input_value;
	saved_fourth_input = fourth_input_value;
	saved_fifth_input = fifth_input_value;
	stack = sixth_input_value;
	system_inputs = ~io_read8(IO_1C0101);
	player1_controls = (uint8_t)~io_read8(IO_1C0001);
	CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons = player1_controls;
	player2_controls = (uint8_t)~io_read8(IO_1C0003);
	CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(1))->buttons = player2_controls;
	random_input_mix += player1_controls + player2_controls;
	CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(2))->buttons = ~io_read8(IO_1C0005);
	CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(3))->buttons = ~io_read8(IO_1C0007);
	board_inputs = ~io_read8(IO_1C0103);
	first_input_sign_extended = (int16_t)saved_first_input;
	second_input_sign_extended = (int16_t)saved_second_input;
	third_input_sign_extended = (int16_t)saved_third_input;
	fourth_input_sign_extended = (int16_t)saved_fourth_input;
	fifth_input_sign_extended = (int16_t)saved_fifth_input;
	probe_tile_kind_0_15 = fifth_input_sign_extended;
	ground_distance_0_7 = (int16_t)stack;
	*p_first_input_value = first_input_sign_extended;
	*p_second_input_value = second_input_sign_extended;
	*p_third_input_value = third_input_sign_extended;
	*p_fourth_input_value = fourth_input_sign_extended;
	*p_fifth_input_value = fifth_input_sign_extended;
}

/* Writes the tile layers' scroll positions to the tile chip each frame: layers A and B as one x scroll
   or, when their scroll flags ask for parallax rows, as row bands, plus their y scroll; it also shifts
   each layer's last x and y into the older copies, and the third scroll pair's too. */
void update_video_layers(void)
{
	uint32_t dest_sprite_ram = 0, first_source_table = 0, second_source_table = 0, third_source_table = 0;

	if ((layer_a_scroll_flags & 4u) == 0u)
	{
		io_write8(TILES_603402, layer_a_scroll_x_high);
		io_write8(TILES_603400, layer_a_scroll_x_low);
	}
	else
	{
		dest_sprite_ram = TILES_603400;
		third_source_table = layer_a_scroll_x_high_ADDRESS;
		first_source_table = a_band_one_scroll_ADDRESS;
		second_source_table = a_band_two_scroll_ADDRESS;
		write_row_scroll_values(dest_sprite_ram, third_source_table, first_source_table, second_source_table);
		a_band_one_delayed_more = a_band_one_delayed;
		a_band_two_delayed_more = a_band_two_delayed;
		a_band_one_delayed = a_band_one_scroll;
		a_band_two_delayed = a_band_two_scroll;
	}
	layer_a_x_older = layer_a_last_x;
	layer_a_last_x = AT32(layer_a_scroll_x_high, -3);
	io_write8(TILES_603018, (uint8_t)(layer_a_scroll_y >> 16u));
	layer_a_y_older = layer_a_last_y;
	layer_a_last_y = layer_a_scroll_y;
	if ((layer_b_scroll_flags & 4u) == 0u)
	{
		io_write8(TILES_603403, (uint8_t)(layer_b_scroll_x >> 24u));
		io_write8(TILES_603401, (uint8_t)(layer_b_scroll_x >> 16u));
	}
	else
	{
		dest_sprite_ram = TILES_603401;
		third_source_table = layer_b_scroll_x_ADDRESS;
		first_source_table = b_band_one_scroll_ADDRESS;
		second_source_table = b_band_two_scroll_ADDRESS;
		write_row_scroll_values(dest_sprite_ram, third_source_table, first_source_table, second_source_table);
		b_band_one_delayed_more = b_band_one_delayed;
		b_band_two_delayed_more = b_band_two_delayed;
		b_band_one_delayed = b_band_one_scroll;
		b_band_two_delayed = b_band_two_scroll;
	}
	layer_b_x_older = layer_b_last_x;
	layer_b_last_x = layer_b_scroll_x;
	io_write8(TILES_603019, (uint8_t)(layer_b_scroll_y >> 16u));
	layer_b_y_older = layer_b_last_y;
	layer_b_last_y = layer_b_scroll_y;
	third_layer_x_older = third_layer_last_x;
	third_layer_last_x = third_scroll_x;
	third_layer_y_older = third_layer_last_y;
	third_layer_last_y = third_scroll_y;
}

/* Writes the 32 row scroll entries of one tile layer into the tile chip: the first rows from the first
   band's scroll value, the next rows from the second band's (their sizes are parallax_rows_one and
   parallax_rows_two) and the rest from the layer's own scroll value. */
void write_row_scroll_values(uint32_t dest_sprite_ram, uint32_t third_source_table, uint32_t first_source_table, uint32_t second_source_table)
{
	uint16_t count = 0, count_2 = 0;
	uint8_t first_rows_remaining = 0, second_rows_remaining = 0;
	uint16_t band_one_entries_left = 0, band_two_entries_left = 0, rest_rows_left = 0;

	count = 0x1Fu;
	fetch_x_offset_16_31 = 0u;
	count_2 = parallax_rows_one;
	do
	{
		io_write8(dest_sprite_ram + 2u, mem_read8(first_source_table));
		io_write8(dest_sprite_ram, mem_read8(first_source_table + 1u));
		first_rows_remaining = count - 1u;
		count = first_rows_remaining;
		dest_sprite_ram += 0x20u;
		if ((int8_t)first_rows_remaining < 0)
			return;
		band_one_entries_left = count_2 - 1u;
		count_2 = band_one_entries_left;
	} while (band_one_entries_left != 0xFFFFu);
	fetch_x_offset_16_31 = 0u;
	count_2 = parallax_rows_two;
	do
	{
		io_write8(dest_sprite_ram + 2u, mem_read8(second_source_table));
		io_write8(dest_sprite_ram, mem_read8(second_source_table + 1u));
		second_rows_remaining = count - 1u;
		count = second_rows_remaining;
		dest_sprite_ram += 0x20u;
		if ((int8_t)second_rows_remaining < 0)
			return;
		band_two_entries_left = count_2 - 1u;
		count_2 = band_two_entries_left;
	} while (band_two_entries_left != 0xFFFFu);
	do
	{
		io_write8(dest_sprite_ram + 2u, mem_read8(third_source_table));
		io_write8(dest_sprite_ram, mem_read8(third_source_table + 1u));
		rest_rows_left = count - 1u;
		count = rest_rows_left;
		dest_sprite_ram += 0x20u;
	} while (rest_rows_left != 0xFFFFu);
}

/* The test mode's graphics ROM check, run as a job: it sums the sprite ROM into sprite_rom_sum_a and
   sprite_rom_sum_b, then the tile ROM in its four bank settings into tile_rom_sum_a and tile_rom_sum_b,
   with the interrupts masked and the tile chip's interrupt off, stopping early when rom_check_abort is
   set and clearing rom_check_running at the end. */
void check_graphics_roms(uint32_t *p_scroll_x_result, uint32_t *p_tile_write_low, uint32_t *p_tile_write_high)
{
	uint8_t scroll_y = 0;
	uint32_t bank_sum_low_word = 0, d1 = 0, sprite_sum_a = 0, sprite_sum_b = 0, tile_rom_address = 0, tile_rom_sum_total = 0, tile_sum_a_or_c = 0, tile_sum_b = 0, tile_sum_d = 0;

	sprite_sum_a = 0u;
	sprite_sum_b = 0u;
	scroll_y = 0u;
	probe_y_0_15 = 0u;
	probe_tile_number_8_15 = 0u;
	sum_sprite_rom(scroll_y, &sprite_sum_a, &sprite_sum_b, p_tile_write_low, p_tile_write_high);
	probe_x_0_7 = sprite_sum_a;
	probe_x_8_15 = sprite_sum_a;
	second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFF00u) | (sprite_sum_b & 0xFF00u);
	sprite_rom_sum_a = (probe_x_0_7 & 0xFFu) | (probe_x_8_15 & 0xFF00u);
	sprite_sum_b = (sprite_sum_b & ~0xFF00u) | (second_probe_x_0_15 & 0xFF00u);
	sprite_rom_sum_b = sprite_sum_b;
	tile_rom_address = tile_rom_sum_a_ADDRESS;
	set_interrupt_mask_six();
	tile_chip_control &= ~4u;
	io_write8(TILES_603A00, tile_chip_control);
	*p_scroll_x_result = 0u;
	tile_rom_sum_total = 0u;
	probe_y_0_15 = 0u;
	tile_sum_d = 0u;
	probe_tile_number_8_15 = 0u;
	if (rom_check_abort == 0u)
	{
		tile_rom_banks = 0x3210u;
		io_write8(TILES_603E00, 0x10u);
		io_write8(TILES_603B00, 0x32u);
		tile_sum_b = 0u;
		tile_sum_d = 0u;
		sum_tile_rom_bank_setting(p_scroll_x_result, &tile_sum_b, &tile_rom_sum_total, &tile_sum_d);
		probe_y_0_15 = tile_sum_b;
		probe_tile_number_8_15 = tile_sum_d;
		if (rom_check_abort == 0u)
		{
			tile_rom_banks = 0x7654u;
			io_write8(TILES_603E00, 0x54u);
			io_write8(TILES_603B00, 0x76u);
			tile_sum_a_or_c = probe_y_0_15 & 0xFFFFu;
			tile_sum_d = (tile_sum_d & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			sum_tile_rom_bank_setting(p_scroll_x_result, &tile_sum_a_or_c, &tile_rom_sum_total, &tile_sum_d);
			probe_y_0_15 = tile_sum_a_or_c;
			probe_tile_number_8_15 = tile_sum_d;
			if (rom_check_abort == 0u)
			{
				tile_rom_banks = 0xBA98u;
				io_write8(TILES_603E00, 0x98u);
				io_write8(TILES_603B00, 0xBAu);
				bank_sum_low_word = probe_y_0_15 & 0xFFFFu;
				tile_sum_d = (tile_sum_d & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				sum_tile_rom_bank_setting(p_scroll_x_result, &bank_sum_low_word, &tile_rom_sum_total, &tile_sum_d);
				probe_y_0_15 = bank_sum_low_word;
				probe_tile_number_8_15 = tile_sum_d;
				if (rom_check_abort == 0u)
				{
					tile_rom_banks = 0xFEDCu;
					io_write8(TILES_603E00, 0xDCu);
					io_write8(TILES_603B00, 0xFEu);
					d1 = probe_y_0_15 & 0xFFFFu;
					tile_sum_d = (tile_sum_d & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
					sum_tile_rom_bank_setting(p_scroll_x_result, &d1, &tile_rom_sum_total, &tile_sum_d);
					probe_y_0_15 = d1;
					probe_tile_number_8_15 = tile_sum_d;
				}
			}
		}
	}
	*p_scroll_x_result = (*p_scroll_x_result & ~0xFFFFu) | (uint16_t)(*p_scroll_x_result + probe_y_0_15);
	tile_sum_d = (tile_sum_d & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	tile_rom_sum_total = (uint16_t)(tile_rom_sum_total + tile_sum_d);
	tile_rom_sum_a = *p_scroll_x_result;
	tile_rom_sum_b = tile_rom_sum_total;
	tile_rom_banks = 0u;
	io_write8(TILES_603E00, 0u);
	io_write8(TILES_603B00, 0u);
	rom_check_running = 0u;
	probe_x_0_7 = *p_scroll_x_result;
	probe_x_8_15 = *p_scroll_x_result;
	second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFF00u) | (tile_rom_sum_total & 0xFF00u);
	set_interrupt_mask_zero();
	tile_chip_control |= 4u;
	io_write8(TILES_603A00, tile_chip_control);
	probe_x_0_7 = *p_scroll_x_result;
	probe_x_8_15 = *p_scroll_x_result;
	second_probe_x_0_15 = tile_rom_sum_total;
}

/* Sums the sprite ROM for the graphics ROM check: for each address counting down it writes the address
   to the sprite chip's ROM address ports, reads the four data byte ports and adds them into four sums,
   until the count runs out or rom_check_abort is set; bit 4 of sprite_control_latch is set meanwhile. */
void sum_sprite_rom(uint16_t scroll_y, uint32_t *p_scroll_x, uint32_t *p_scroll_y_accum, uint32_t *p_tile_write_low, uint32_t *p_tile_write_high)
{
	uint16_t scroll_x = (uint16_t)*p_scroll_x;
	uint16_t scroll_y_accum = (uint16_t)*p_scroll_y_accum;
	uint16_t d7 = 0, port_sample = 0, rom_byte_b_sum = 0, rom_byte_read = 0, sprite_rom_byte_sample = 0;
	uint32_t rom_address = 0, rom_byte_a_port = 0, rom_byte_b_port = 0, rom_byte_c_port = 0, rom_byte_d_port = 0;
	uint8_t rom_byte_a = 0, rom_byte_b = 0, rom_byte_c = 0, rom_byte_d = 0;
	uint32_t rom_address_before_step = 0;

	rom_address = SPRITE_CHECK_TOP_WORD;
	*p_tile_write_low = 0x5A0010u;
	*p_tile_write_high = 0x5A0014u;
	rom_byte_a_port = 0x5A001Cu;
	rom_byte_b_port = 0x5A001Du;
	rom_byte_c_port = 0x5A0018u;
	rom_byte_d_port = 0x5A0019u;
	port_sample = 0u;
	sprite_control_latch |= 0x10u;
	io_write8(SPRITE_CONTROL_5A0009, sprite_control_latch);
	do
	{
		io_write16(*p_tile_write_low, rom_address);
		rom_address = (rom_address << 16) | (rom_address >> 16);
		io_write16(*p_tile_write_high, rom_address);
		rom_address = (rom_address << 16) | (rom_address >> 16);
		rom_byte_a = io_read8(rom_byte_a_port);
		rom_byte_read = rom_byte_a;
		(void)rom_byte_a;
		scroll_x += rom_byte_read;
		rom_byte_b = io_read8(rom_byte_b_port);
		sprite_rom_byte_sample = rom_byte_b;
		(void)rom_byte_b;
		rom_byte_b_sum = (uint16_t)(probe_y_0_15 + sprite_rom_byte_sample);
		probe_y_0_15 = rom_byte_b_sum;
		rom_byte_c = io_read8(rom_byte_c_port);
		d7 = rom_byte_c;
		(void)rom_byte_c;
		scroll_y_accum += d7;
		rom_byte_d = io_read8(rom_byte_d_port);
		d7 = rom_byte_d;
		(void)rom_byte_d;
		scroll_y = (uint16_t)(((scroll_y & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u)) + d7);
		probe_tile_number_8_15 = scroll_y;
		if (rom_check_abort != 0u)
			break;
		rom_address_before_step = rom_address;
		rom_address = rom_address_before_step - 1u;
	} while (rom_address_before_step != 0u);
	sprite_control_latch &= 0xEFu;
	io_write8(SPRITE_CONTROL_5A0009, sprite_control_latch);
	scroll_x += rom_byte_b_sum;
	scroll_y_accum += scroll_y;
	nearby_player = rom_byte_a_port;
	script_arguments = rom_byte_b_port;
	stage_script_place = rom_byte_c_port;
	tile_ram_cursor = rom_byte_d_port;
	probe_tile_kind_0_15 = rom_address;
	*p_scroll_x = (*p_scroll_x & 0xFFFF0000u) | scroll_x;
	*p_scroll_y_accum = (*p_scroll_y_accum & 0xFFFF0000u) | scroll_y_accum;
}

/* Sums one bank setting of the tile ROM for the graphics ROM check: for each of 32 ROM windows it
   selects the window, reads its 2048 four-byte entries through the tile RAM window adding the bytes into
   four sums, and between windows reads the inputs and checks the coin interrupt, stopping when
   rom_check_abort is set. */
void sum_tile_rom_bank_setting(uint32_t *p_sum_blue, uint32_t *p_sum_green, uint32_t *p_sum_red, uint32_t *p_sum_alpha)
{
	uint8_t rom_window_index = 0;
	uint16_t colour_component = 0, count = 0, d7 = 0, rom_byte_read = 0, tile_rom_byte_sample = 0;
	uint32_t shifted_input_byte = 0, tile_ram_address = 0;
	uint8_t board_status = 0;
	uint16_t entries_left = 0;

	rom_window_index = 0u;
	probe_tile_kind_0_15 = 0u;
	colour_component = 0u;
	do
	{
		io_write8(TILES_603C00, rom_window_index);
		count = 0x7FFu;
		tile_ram_address = TILE_RAM;
		board_output |= 8u;
		io_write8(IO_1C0301, board_output);
		do
		{
			rom_byte_read = io_read8(tile_ram_address);
			*p_sum_alpha = (uint16_t)(*p_sum_alpha + rom_byte_read);
			tile_ram_address += 2u;
			tile_rom_byte_sample = io_read8(tile_ram_address);
			*p_sum_red = (uint16_t)(*p_sum_red + tile_rom_byte_sample);
			tile_ram_address += 2u;
			d7 = io_read8(tile_ram_address);
			*p_sum_green = (uint16_t)(*p_sum_green + d7);
			tile_ram_address += 2u;
			d7 = io_read8(tile_ram_address);
			*p_sum_blue = (uint16_t)(*p_sum_blue + d7);
			entries_left = count - 1u;
			count = entries_left;
			tile_ram_address += 2u;
		} while (entries_left != 0xFFFFu);
		board_status = io_read8(IO_1C0401);
		shifted_input_byte = probe_tile_kind_0_15 & 0xFFFFu;
		read_and_shift_inputs(count, p_sum_blue, p_sum_green, p_sum_red, p_sum_alpha, &shifted_input_byte);
		probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | (shifted_input_byte & 0xFFu);
		poll_rom_check_abort();
		if (rom_check_abort != 0u)
			break;
		board_output &= ~8u;
		io_write8(IO_1C0301, board_output);
		rom_window_index = (uint8_t)(probe_tile_kind_0_15 + 1u);
		probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | rom_window_index;
	} while (rom_window_index < 0x20u);
	board_output &= ~8u;
	io_write8(IO_1C0301, board_output);
	tile_ram_cursor = tile_ram_address;
}
