/**
 *    Name:        system/sound_commands.c
 *    Description: the commands to the sound board, queued and sent to the Z80
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Adds one pixel to layer B's y scroll (layer_b_scroll_y is 16.16 fixed point); the high score screen
   calls it after drawing each entry. */
void scroll_layer_b_one_pixel(void)
{
	layer_b_scroll_y += 0x10000u;
}

/* Queues a sound command byte for the sound board: always in the test mode and while a game is played,
   and in the attract only when the byte's top bit is clear and demo_sounds allows it, bytes with the top
   bit set being dropped there. */
uint32_t queue_or_play_sound(uint8_t sound_byte, uint32_t unused_data)
{
	if (game_mode == 3u || game_on != 0u)
		return enqueue_sound_byte(sound_byte);
	if (sound_byte < 0x80u || sound_byte > 0xFFu)
		return play_sound_if_enabled(sound_byte, unused_data);
	return unused_data;
}

/* Queues a sound command byte only when demo_sounds is set, the setting for sounds in the attract, and
   drops it otherwise. */
uint32_t play_sound_if_enabled(uint8_t sound_byte, uint32_t unused_data)
{
	if (demo_sounds == 0u)
		return unused_data;
	return enqueue_sound_byte(sound_byte);
}

/* Writes a byte into the circular sound command buffer at the write pointer and advances the pointer,
   wrapping at the buffer end. */
uint32_t enqueue_sound_byte(uint8_t value)
{
	uint32_t write_cursor = 0;

	write_cursor = sound_queue_write;
	mem_write8(write_cursor, value);
	write_cursor++;
	if (write_cursor > 0x10453Fu)
		write_cursor = 0x1044C0u;
	sound_queue_write = write_cursor;
	return write_cursor;
}

/* Once a frame, sends the next queued sound command to the sound board along with the given command
   byte, and does nothing when the queue is empty. */
void dequeue_sound_byte(uint8_t command)
{
	uint8_t command_byte = 0;
	uint32_t read_cursor = 0;

	read_cursor = sound_queue_read;
	if (read_cursor == sound_queue_write)
		return;
	command_byte = mem_read8(read_cursor);
	read_cursor++;
	if (read_cursor > 0x10453Fu)
		read_cursor = 0x1044C0u;
	sound_queue_read = read_cursor;
	io_write8(SOUND_5C0601, command_byte);
	io_write8(SOUND_5C0605, command);
}

/* Unused: Erases the whole EEPROM: shifts the erase-all command out through the EEPROM port and ends it
   with the chip select pulses. */
void send_fixed_value_sound_command_after_start_signal(uint16_t command_byte)
{
	uint32_t ignored_2 = 0;
	uint32_t ignored = 0;

	io_write8(IO_1C0201, 0x10u);
	delay_loop();
	command_byte = (command_byte & ~0xFFu) | 0xCu;
	probe_x_0_7 = command_byte;
	probe_x_8_15 = command_byte;
	probe_y_0_15 = 0x4800u;
	shift_out_eeprom_bits();
	end_eeprom_command(&ignored, &ignored_2);
}

/* Unlocks the EEPROM for writing: shifts the unlock command out through the EEPROM port and ends the
   command. */
void unlock_eeprom(void)
{
	uint32_t ignored_2 = 0;
	uint32_t ignored = 0;

	io_write8(IO_1C0201, 0x10u);
	delay_loop();
	probe_x_0_7 = 0xCu;
	probe_x_8_15 = 0xCu;
	probe_y_0_15 = 0x4C00u;
	shift_out_eeprom_bits();
	end_eeprom_command(&ignored, &ignored_2);
}

/* Ends an EEPROM command: raises and drops the chip select and gives the clock one more pulse through
   the EEPROM port, so the chip carries out the command just shifted in. */
void end_eeprom_command(uint32_t *p_next_stage, uint32_t *p_carry)
{
	io_write8(IO_1C0201, 0x12u);
	delay_loop();
	io_write8(IO_1C0201, 0x10u);
	delay_loop();
	io_write8(IO_1C0201, 0x14u);
	delay_loop();
	*p_next_stage = eeprom_command_end_return_ADDRESS;
	io_write8(IO_1C0201, 0x10u);
	*p_carry = delay_loop();
}

/* Locks the EEPROM against writes again: shifts the lock command out through the EEPROM port and ends
   the command. */
void lock_eeprom(uint32_t *p_command_byte, uint32_t *p_data_pointer, uint32_t *p_carry)
{
	*p_command_byte = 0xCu;
	probe_x_0_7 = 0xCu;
	probe_x_8_15 = 0xCu;
	probe_y_0_15 = 0x4000u;
	shift_out_eeprom_bits();
	end_eeprom_command(p_data_pointer, p_carry);
}

/* Writes one byte to the EEPROM: shifts out the write command and the address held in the top bits of
   its argument, then the eight bits of the byte in fetch_x_offset, ends the command and waits until the
   chip is ready. */
void write_eeprom_byte(uint16_t wave_value)
{
	uint8_t bit_flags = 0;
	uint16_t count = 0;
	uint8_t data_byte_before_shift = 0;
	uint16_t bit_count = 0;

	probe_x_0_7 = 5u;
	probe_x_8_15 = 5u;
	probe_y_0_15 = 0x7000u;
	shift_out_eeprom_bits();
	probe_x_0_7 = 6u;
	probe_x_8_15 = 6u;
	probe_y_0_15 = wave_value;
	shift_out_eeprom_bits();
	count = 7u;
	do
	{
		bit_flags = 2u;
		data_byte_before_shift = fetch_x_offset_0_7;
		fetch_x_offset_0_7 = (uint8_t)(data_byte_before_shift << 1);
		if (data_byte_before_shift >> 7)
			bit_flags |= 1u;
		bit_flags |= 0x10u;
		io_write8(IO_1C0201, bit_flags);
		delay_loop();
		io_write8(IO_1C0201, bit_flags | 4u | 0x10u);
		delay_loop();
		bit_count = count - 1u;
		count = bit_count;
	} while (bit_count != 0xFFFFu);
	io_write8(IO_1C0201, 0x12u);
	delay_loop();
	io_write8(IO_1C0201, 0x10u);
	delay_loop();
	io_write8(IO_1C0201, 0x14u);
	delay_loop();
	io_write8(IO_1C0201, 0x10u);
	delay_loop();
	wait_for_eeprom_ready();
}

/* Waits until the board's ready bit for the EEPROM is set, that is until the write in progress has
   finished. */
void wait_for_eeprom_ready(void)
{
	do
	{
	} while ((io_read8(IO_1C0103) & 2u) == 0u);
}

/* Waits until the board's ready bit for the EEPROM is set; a second copy of the routine that waits for
   the write in progress to finish. */
void wait_for_eeprom_idle(void)
{
	do
	{
	} while ((io_read8(IO_1C0103) & 2u) == 0u);
}

/* Writes the four bytes of the settings' checksum into the EEPROM's last cells, the sum's two bytes and
   the complement's two, one write each, reading the board status after each. */
uint32_t write_eeprom_checksum(uint8_t parameter_one, uint32_t base_value, uint8_t parameter_two, uint8_t parameter_three, uint8_t parameter_four)
{
	uint8_t status_byte_one = 0, status_byte_two = 0, status_byte_three = 0, status_byte_four = 0;

	base_value = (base_value & ~0xFFFFu) | 0xFC00u;
	fetch_x_offset_0_7 = parameter_one;
	write_eeprom_byte(base_value);
	status_byte_one = io_read8(IO_1C0401);
	base_value = (base_value & ~0xFFFFu) | 0xFE00u;
	fetch_x_offset_0_7 = parameter_two;
	write_eeprom_byte(base_value);
	status_byte_two = io_read8(IO_1C0401);
	base_value = (base_value & ~0xFFFFu) | 0xEC00u;
	fetch_x_offset_0_7 = parameter_three;
	write_eeprom_byte(base_value);
	status_byte_three = io_read8(IO_1C0401);
	base_value = (base_value & ~0xFFFFu) | 0xEE00u;
	fetch_x_offset_0_7 = parameter_four;
	write_eeprom_byte(base_value);
	status_byte_four = io_read8(IO_1C0401);
	return base_value;
}

/* Adds up the 128 bytes of the settings block (sound_wave_block(0)), returning the sum's high byte in its
   first argument and the sum sign-extended in its second, and leaving the complement of the sum in
   stage_script_place (low half) and script_arguments (high byte) for the EEPROM's checksum cells. */
void compute_block_checksum(uint32_t *p_checksum, uint32_t *p_data_pointer)
{
	uint16_t block_byte_or_complement = 0, checksum = 0, checksum_byte = 0, checksum_complement = 0, count = 0, running_sum = 0;
	uint16_t byte_count = 0;

	checksum_byte = 0u;
	running_sum = 0u;
	count = 0x7Fu;
	do
	{
		block_byte_or_complement = mem_read8(*p_data_pointer);
		running_sum += block_byte_or_complement;
		byte_count = count - 1u;
		count = byte_count;
		(*p_data_pointer)++;
	} while (byte_count != 0xFFFFu);
	checksum_complement = (uint16_t)(0xFFFFu - running_sum);
	checksum = running_sum >> 8;
	*p_data_pointer = (int16_t)running_sum;
	stage_script_place = (int16_t)checksum_complement;
	script_arguments = checksum_complement >> 8;
	second_probe_x_0_15 = count;
	*p_checksum = (*p_checksum & 0xFFFF0000u) | checksum;
}

/* Adds up the 128 bytes of the factory default settings (120 from the default table, six from a second
   table and the last two), returning the sum's high byte, and leaves the sum in nearby_player and its
   complement in stage_script_place and script_arguments. */
uint32_t checksum_default_settings(uint32_t checksum)
{
	uint16_t checksum_byte = 0, count = 0, d0 = 0, default_eeprom_byte = 0, last_byte_or_complement = 0, running_sum = 0, settings_byte_or_complement = 0;
	uint32_t signature_cursor = 0, test_table_pointer = 0;
	uint16_t byte_count = 0, test_count = 0;

	test_table_pointer = default_eeprom_image_ADDRESS;
	checksum_byte = 0u;
	running_sum = 0u;
	count = 0x77u;
	do
	{
		default_eeprom_byte = DEFAULT_EEPROM_BYTE(test_table_pointer);
		running_sum += default_eeprom_byte;
		byte_count = count - 1u;
		count = byte_count;
		test_table_pointer++;
	} while (byte_count != 0xFFFFu);
	signature_cursor = eeprom_signature_entries_ADDRESS;
	count = 5u;
	do
	{
		default_eeprom_byte = DEFAULT_EEPROM_BYTE(signature_cursor);
		running_sum += default_eeprom_byte;
		test_count = count - 1u;
		count = test_count;
		signature_cursor++;
	} while (test_count != 0xFFFFu);
	settings_byte_or_complement = factory_defaults_last_word;
	running_sum += settings_byte_or_complement;
	last_byte_or_complement = eeprom_image_checksum_last_byte[0];
	running_sum += last_byte_or_complement;
	d0 = (uint16_t)(0xFFFFu - running_sum);
	checksum = (checksum & ~0xFFFFu) | running_sum;
	checksum = (checksum & ~0xFFFFu) | ((uint16_t)checksum >> 8);
	nearby_player = (int16_t)running_sum;
	stage_script_place = (int16_t)d0;
	script_arguments = d0 >> 8;
	second_probe_x_0_15 = count;
	return checksum;
}

/* Writes the given settings block into the EEPROM one byte at a time: the first 118 bytes, then six more
   after skipping the two cells of the checksum's complement; the checksum cells are written afterwards. */
void write_settings_to_eeprom(uint32_t data_table)
{
	uint16_t count = 0, eeprom_address_word = 0;
	uint8_t status_byte_one = 0, status_byte_two = 0;
	uint16_t loop_count = 0, trailer_count = 0;

	eeprom_address_word = 0u;
	count = 0x75u;
	do
	{
		fetch_x_offset_0_7 = mem_read8(data_table);
		data_table++;
		write_eeprom_byte(eeprom_address_word);
		status_byte_one = io_read8(IO_1C0401);
		eeprom_address_word += 0x200u;
		loop_count = count - 1u;
		count = loop_count;
	} while (loop_count != 0xFFFFu);
	eeprom_address_word += 0x400u;
	data_table += 2u;
	count = 5u;
	do
	{
		fetch_x_offset_0_7 = mem_read8(data_table);
		data_table++;
		write_eeprom_byte(eeprom_address_word);
		status_byte_two = io_read8(IO_1C0401);
		eeprom_address_word += 0x200u;
		trailer_count = count - 1u;
		count = trailer_count;
	} while (trailer_count != 0xFFFFu);
	nearby_player = data_table;
	ground_distance_0_7 = count;
}

/* Writes the factory default settings into the EEPROM one byte at a time: 118 bytes from the default
   table, then six from another table after skipping two cells; the checksum cells are written
   afterwards. */
void write_default_settings_to_eeprom(void)
{
	uint16_t count = 0, eeprom_address_word = 0;
	uint32_t signature_cursor = 0, trailer_data = 0;
	uint8_t status_byte_one = 0, status_byte_two = 0;
	uint16_t loop_count = 0, trailer_count = 0;

	trailer_data = default_eeprom_image_ADDRESS;
	eeprom_address_word = 0u;
	count = 0x75u;
	do
	{
		fetch_x_offset_0_7 = DEFAULT_EEPROM_BYTE(trailer_data);
		trailer_data++;
		write_eeprom_byte(eeprom_address_word);
		status_byte_one = io_read8(IO_1C0401);
		eeprom_address_word += 0x200u;
		loop_count = count - 1u;
		count = loop_count;
	} while (loop_count != 0xFFFFu);
	eeprom_address_word += 0x400u;
	signature_cursor = eeprom_signature_entries_ADDRESS;
	count = 5u;
	do
	{
		fetch_x_offset_0_7 = DEFAULT_EEPROM_BYTE(signature_cursor);
		signature_cursor++;
		write_eeprom_byte(eeprom_address_word);
		status_byte_two = io_read8(IO_1C0401);
		eeprom_address_word += 0x200u;
		trailer_count = count - 1u;
		count = trailer_count;
	} while (trailer_count != 0xFFFFu);
	ground_distance_0_7 = count;
}

/* Unused: Draws a text list from a table into tile RAM: each block gives a destination, a colour byte
   and characters written as colour and tile pairs, a block marker starting the next block and an end
   marker stopping; an index with its top bit set fills each block with blank tiles of the block's colour
   instead. */
void write_indexed_text_entry_to_tile_layer(uint16_t tile_index)
{
	uint8_t block_char_byte = 0, block_colour_byte = 0, text_char_byte = 0, tile_code_byte = 0;
	uint32_t block_table_cursor = 0, block_vram_cursor = 0, entry_cursor = 0, vram_destination = 0;

	tile_index = (uint16_t)(tile_index << 2);
	if ((tile_index & 0x200u) != 0u)
	{
		block_table_cursor = TABLE32(text_block_pointers, tile_index & 0x1FFu);
		for (;;)
		{
			block_vram_cursor = mem_read32(block_table_cursor);
			block_table_cursor += 4u;
			block_colour_byte = mem_read8(block_table_cursor);
			block_table_cursor++;
			for (;;)
			{
				block_char_byte = mem_read8(block_table_cursor);
				block_table_cursor++;
				if (block_char_byte == 0x7Eu)
					return;
				if (block_char_byte == 0x7Fu)
					break;
				mem_write8(block_vram_cursor, block_colour_byte);
				block_vram_cursor++;
				mem_write8(block_vram_cursor, 0x10u);
				block_vram_cursor++;
			}
		}
	}
	entry_cursor = TABLE32(text_block_pointers, (uint32_t)(int16_t)tile_index);
	for (;;)
	{
		vram_destination = mem_read32(entry_cursor);
		entry_cursor += 4u;
		tile_code_byte = mem_read8(entry_cursor);
		entry_cursor++;
		for (;;)
		{
			text_char_byte = mem_read8(entry_cursor);
			entry_cursor++;
			if (text_char_byte == 0x7Eu)
				return;
			if (text_char_byte == 0x7Fu)
				break;
			mem_write8(vram_destination, tile_code_byte);
			vram_destination++;
			mem_write8(vram_destination, text_char_byte - 0x30u);
			vram_destination++;
		}
	}
}

/* Unused: Traps execution by jumping to an invalid address. */
void return_to_caller_by_indirect_jump(void)
{
}
