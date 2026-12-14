/**
 *    Name:        video/texts.c
 *    Description: the texts: from the program's tables into the fixed layer, fonts and their display
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Draws the status blocks of all four players, left to right, in tile RAM: players 1 to 3 through
   draw_player1_status, draw_player2_status and draw_player3_status, then player 4 from the record at
   p4_lives itself. */
void draw_all_player_statuses(uint32_t *p_colour, uint32_t *p_player, uint32_t *p_tile_index, uint32_t *p_text_table)
{
	uint32_t sprite_destination = 0;

	draw_player1_status(p_colour, p_player);
	draw_player2_status(p_colour, p_player);
	draw_player3_status(p_colour, p_player);
	sprite_destination = TILE_RAM + 0x1D2u;
	*p_text_table = PLAYER_RECORD_ADDRESS(3);
	*p_tile_index = 3u;
	draw_player_status(sprite_destination, p_colour, p_player, p_tile_index, p_text_table);
}

/* Draws player 1's status block in tile RAM, from the player record at p1_lives, through
   draw_player_status. */
void draw_player1_status(uint32_t *p_colour, uint32_t *p_player)
{
	uint32_t player_index = 0, player_record = 0, sprite_destination = 0;

	sprite_destination = TILE_RAM + 0x19Cu;
	player_record = PLAYER_RECORD_ADDRESS(0);
	player_index = 0u;
	draw_player_status(sprite_destination, p_colour, p_player, &player_index, &player_record);
}

/* Draws player 2's status block in tile RAM, from the player record at p2_lives, through
   draw_player_status. */
void draw_player2_status(uint32_t *p_colour, uint32_t *p_player)
{
	uint32_t player_index = 0, player_record = 0, sprite_destination = 0;

	sprite_destination = TILE_RAM + 0x1AEu;
	player_record = PLAYER_RECORD_ADDRESS(1);
	player_index = 1u;
	draw_player_status(sprite_destination, p_colour, p_player, &player_index, &player_record);
}

/* Draws player 3's status block in tile RAM, from the player record at p3_lives, through
   draw_player_status. */
void draw_player3_status(uint32_t *p_value, uint32_t *p_tile_offset)
{
	uint32_t player_index = 0, player_record = 0, sprite_destination = 0;

	sprite_destination = TILE_RAM + 0x1C0u;
	player_record = PLAYER_RECORD_ADDRESS(2);
	player_index = 2u;
	draw_player_status(sprite_destination, p_value, p_tile_offset, &player_index, &player_record);
}

/* Draws one player's status block in tile RAM. In play with lives left it shows the score and the lives
   as icons (one per extra life, or one icon and a count above four). Out of lives with a continue on
   offer it shows the CONTINUE prompt and counts the continue timer down on vblank_count. Otherwise it
   shows the JOIN NOW text with the credits or free play marker, or the no-credit message. */
void CONSOLE_ORIGINAL(draw_player_status)(uint32_t sprite_destination, uint32_t *p_input_flags, uint32_t *p_tile_flags, uint32_t *p_player_index, uint32_t *p_player_record)
{
	bool not_active = false, record_nonzero = false, score_digits_pending = false;
	uint32_t no_button_pressed = 0;
	uint8_t bcd_count = 0, extra_lives_to_draw = 0, value = 0;
	uint32_t credits_pointer = 0, credits_record_pointer = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, lives_icon_pointer = 0, source_data = 0, tile_write_cursor = 0;
	uint32_t stack = 0;
	uint8_t continue_timer = 0, icons_left = 0;

	do
	{
		do
		{
			do
			{
				do
				{
					if (not_active || score_digits_pending || game_on == 0u)
					{
						do
						{
							if (record_nonzero || score_digits_pending || free_play != 0u)
							{
								if (record_nonzero || !score_digits_pending)
								{
									if (record_nonzero || !score_digits_pending)
									{
										if (record_nonzero || !score_digits_pending)
										{
											if (status_screen_shown == 0u)
											{
												source_data = word_map_004a2a_ADDRESS;
												*p_tile_flags = IN_PAGE(*p_tile_flags, (uint8_t)vblank_count);
												probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | (*p_tile_flags & 3u);
												write_tile_cells(sprite_destination, source_data);
											}
											else
											{
												draw_join_now_text(*p_player_index);
												source_data = word_map_004a2a_ADDRESS;
												*p_tile_flags = IN_PAGE(*p_tile_flags, (uint8_t)vblank_count);
												probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | (*p_tile_flags & 3u);
												write_tile_cells(sprite_destination, source_data);
											}
										}
									}
								}
								blank_status_row_cells(sprite_destination);
								tile_write_cursor = sprite_destination - 0x7Au;
								if (status_setting == 0u)
								{
									return;
								}
								if (free_play != 0u)
								{
									io_write8(tile_write_cursor, 0xA0u);
									tile_write_cursor++;
									io_write8(tile_write_cursor, 0x16u);
									tile_write_cursor++;
									io_write8(tile_write_cursor, 0xA0u);
									tile_write_cursor++;
									io_write8(tile_write_cursor, 0x22u);
									tile_write_cursor++;
									io_write8(tile_write_cursor, 0xA0u);
									tile_write_cursor++;
									io_write8(tile_write_cursor, 0x15u);
									tile_write_cursor++;
									io_write8(tile_write_cursor, 0xA0u);
									io_write8(tile_write_cursor + 1u, 0x15u);
									return;
								}
								io_write8(tile_write_cursor, 0xA0u);
								tile_write_cursor++;
								io_write8(tile_write_cursor, 0x80u);
								tile_write_cursor++;
								io_write8(tile_write_cursor, 0xA0u);
								tile_write_cursor++;
								io_write8(tile_write_cursor, 0x81u);
								tile_write_cursor++;
								io_write8(tile_write_cursor, 0xA0u);
								tile_write_cursor++;
								io_write8(tile_write_cursor, 0x82u);
								bcd_count = mem_read8(player_credits_addresses[*p_player_index & 0x3FFFu]);
								probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | 5u;
								*p_tile_flags = (*p_tile_flags & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
								tile_write_cursor++;
								write_digit_row_without_blanking(*p_tile_flags, bcd_count, p_player_index, &tile_write_cursor, p_player_record);
								return;
							}
							credits_pointer = COIN_CREDIT_ADDRESS(0);
							if (status_setting != 0u)
							{
								*p_tile_flags = *p_player_index;
								*p_tile_flags = (uint16_t)(*p_tile_flags << 2);
								probe_tile_kind_0_15 = *p_tile_flags;
								credits_pointer = player_credits_addresses[*p_tile_flags / 4u];
							}
							record_nonzero = COIN_CREDIT(credits_pointer)->credits != 0u;
						} while (record_nonzero);
						if (PLAYER_RECORD(*p_player_record)->continue_timer == 0u)
						{
							if (status_screen_shown != 0u)
								draw_join_now_text(*p_player_index);
							source_data = word_map_004a02_ADDRESS;
							*p_tile_flags = IN_PAGE(*p_tile_flags, (uint8_t)vblank_count);
							probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | (*p_tile_flags & 7u);
							write_tile_cells(sprite_destination, source_data);
							blank_status_row_cells(sprite_destination);
							return;
						}
						if (status_screen_shown != 0u)
							*p_tile_flags = erase_continue_prompt_for_player(*p_player_index);
						PLAYER_RECORD(*p_player_record)->continue_timer--;
						source_data = word_map_004a7a_ADDRESS;
						write_tile_cells(sprite_destination, source_data);
						blank_status_row_cells(sprite_destination);
						return;
					}
					if (PLAYER_RECORD(*p_player_record)->lives == 0u)
					{
						not_active = (players_continuing & shl32(1u, (int)(*p_player_index))) == 0u;
						if (!not_active)
						{
							switch (*p_player_index << 2)
							{
							case 0:
								no_button_pressed = check_player1_input();
								break;
							case 4:
								update_player2_input_flags(&ignored_3, &no_button_pressed);
								break;
							case 8:
								update_player3_input_flags(p_input_flags, &no_button_pressed);
								break;
							case 12:
								no_button_pressed = check_player4_input();
								break;
							}
							if (no_button_pressed == 0u && status_screen_shown != 0u && PLAYER_RECORD(*p_player_record)->continue_timer != 0u)
								PLAYER_RECORD(*p_player_record)->continue_timer--;
							if ((vblank_count & 0x3Fu) == 0u)
							{
								continue_timer = PLAYER_RECORD(*p_player_record)->continue_timer;
								PLAYER_RECORD(*p_player_record)->continue_timer = continue_timer - 1u;
								if (continue_timer == 0u)
								{
									players_continuing &= ~shl32(1u, (int)(*p_player_index));
									credits_record_pointer = COIN_CREDIT_ADDRESS(0);
									if (status_setting != 0u)
										credits_record_pointer = player_credits_addresses[*p_player_index & 0x3FFFu];
									if (mem_read8(credits_record_pointer) != 0u)
									{
										PLAYER_RECORD(*p_player_record)->continue_timer = 0x60u;
										if (status_screen_shown != 0u)
											*p_tile_flags = erase_continue_prompt_for_player(*p_player_index);
										PLAYER_RECORD(*p_player_record)->continue_timer--;
										source_data = word_map_004a7a_ADDRESS;
										write_tile_cells(sprite_destination, source_data);
										blank_status_row_cells(sprite_destination);
										return;
									}
									slots_credited &= ~shl32(1u, (int)(*p_player_index));
									PLAYER_RECORD(*p_player_record)->continue_timer = 0x60u;
									if (status_screen_shown != 0u)
										*p_tile_flags = erase_continue_prompt_for_player(*p_player_index);
									PLAYER_RECORD(*p_player_record)->continue_timer--;
									source_data = word_map_004a7a_ADDRESS;
									write_tile_cells(sprite_destination, source_data);
									blank_status_row_cells(sprite_destination);
									return;
								}
							}
							if (status_screen_shown != 0u)
							{
								*p_tile_flags = draw_continue_countdown(*p_player_index, *p_player_record);
								if (free_play != 0u)
								{
									source_data = word_map_004a2a_ADDRESS;
									*p_tile_flags = IN_PAGE(*p_tile_flags, (uint8_t)vblank_count);
									probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | (*p_tile_flags & 3u);
									write_tile_cells(sprite_destination, source_data);
									score_digits_pending = true;
								}
								if (!score_digits_pending)
								{
									credits_pointer = COIN_CREDIT_ADDRESS(0);
									if (status_setting != 0u)
									{
										*p_tile_flags = *p_player_index;
										*p_tile_flags = (uint16_t)(*p_tile_flags << 2);
										probe_tile_kind_0_15 = *p_tile_flags;
										credits_pointer = player_credits_addresses[*p_tile_flags / 4u];
									}
									if (COIN_CREDIT(credits_pointer)->credits == 0u)
									{
										source_data = word_map_004a02_ADDRESS;
										*p_tile_flags = IN_PAGE(*p_tile_flags, (uint8_t)vblank_count);
										probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | (*p_tile_flags & 7u);
										write_tile_cells(sprite_destination, source_data);
										blank_status_row_cells(sprite_destination);
										return;
									}
									source_data = word_map_004a2a_ADDRESS;
									*p_tile_flags = IN_PAGE(*p_tile_flags, (uint8_t)vblank_count);
									probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | (*p_tile_flags & 3u);
									write_tile_cells(sprite_destination, source_data);
									score_digits_pending = true;
								}
							}
							if (!score_digits_pending)
							{
								if (!score_digits_pending)
								{
									source_data = word_map_004aca_ADDRESS;
									write_tile_cells(sprite_destination, source_data);
									draw_countdown_number(sprite_destination, *p_player_record);
									score_digits_pending = true;
								}
							}
						}
					}
				} while (not_active);
			} while (score_digits_pending);
		} while (score_digits_pending);
	} while (score_digits_pending);
	source_data = word_map_004a52_ADDRESS;
	write_tile_cells(sprite_destination, source_data);
	*p_tile_flags = LINKED(*p_tile_flags, *p_player_index);
	probe_tile_kind_0_15 = *p_tile_flags;
	stack = *p_player_record;
	draw_score_entry(p_tile_flags, p_player_index, &ignored, &ignored_2);
	*p_player_record = stack;
	blank_status_row_cells(sprite_destination);
	extra_lives_to_draw = PLAYER_RECORD(*p_player_record)->lives;
	value = 0x5Eu;
	lives_icon_pointer = sprite_destination - 0x78u;
	if (extra_lives_to_draw <= 1u)
	{
		return;
	}
	extra_lives_to_draw--;
	if (extra_lives_to_draw > 4u)
	{
		lives_icon_pointer = write_tile_cell(value, lives_icon_pointer);
		probe_tile_kind_0_15 &= ~0xFFu;
		*p_tile_flags &= ~0xFFu;
		draw_digit_row_with_priority(*p_tile_flags, extra_lives_to_draw, lives_icon_pointer, p_player_index, p_player_record, &ignored_2);
		return;
	}
	do
	{
		lives_icon_pointer = write_tile_cell(value, lives_icon_pointer);
		icons_left = extra_lives_to_draw;
		extra_lives_to_draw = (uint8_t)(icons_left - 1u);
	} while (icons_left != 1u);
}

/* Copies a small tile map into tile RAM at the destination: pairs of attribute and tile code bytes in
   order, a tile code byte of 254 moves to the start of the next row (128 bytes further down) and 255
   ends the map. */
void write_tile_cells(uint32_t destination, uint32_t source_data)
{
	uint8_t first_byte = 0, second_byte = 0;
	uint32_t dest_write_offset = 0;
	uint32_t stack = 0;

	dest_write_offset = destination;
	stack = dest_write_offset;
	for (;;)
	{
		first_byte = mem_read8(source_data);
		source_data++;
		second_byte = mem_read8(source_data);
		source_data++;
		if (second_byte == 0xFFu)
			break;
		if (second_byte == 0xFEu)
		{
			dest_write_offset = stack + 0x80u;
			stack = dest_write_offset;
			continue;
		}
		io_write8(dest_write_offset, first_byte);
		dest_write_offset++;
		io_write8(dest_write_offset, second_byte);
		dest_write_offset++;
	}
}

/* Blanks five text cells in the row above the destination, then writes one more fixed cell after them. */
void blank_status_row_cells(uint32_t destination)
{
	uint16_t count = 0;
	uint32_t sprite_write_ptr = 0;
	uint16_t cells_left = 0;

	sprite_write_ptr = destination - 0x7Au;
	count = 4u;
	do
	{
		io_write8(sprite_write_ptr, 0u);
		sprite_write_ptr++;
		io_write8(sprite_write_ptr, 0x10u);
		cells_left = count - 1u;
		count = cells_left;
		sprite_write_ptr++;
	} while (cells_left != 0xFFFFu);
	io_write8(sprite_write_ptr, 0x21u);
	io_write8(sprite_write_ptr + 1u, 0x7Au);
}

/* Writes one text cell at the destination, attribute zero and the given tile code, and returns the
   address after it. */
uint32_t write_tile_cell(uint8_t value, uint32_t destination)
{
	io_write8(destination, 0u);
	destination++;
	io_write8(destination, value);
	destination++;
	return destination;
}

/* Draws the player's continue countdown, the timer byte of the player record, as font digits with
   draw_score_with_font at a fixed offset into the status block, and leaves tile_ram_cursor there. */
void draw_countdown_number(uint32_t text_destination, uint32_t score_source)
{
	uint8_t continue_timer = 0, priority = 0;
	uint32_t text_cursor = 0;

	text_cursor = text_destination + 0xEu;
	tile_ram_cursor = text_cursor;
	continue_timer = PLAYER_RECORD(score_source)->continue_timer;
	priority = 4u;
	draw_score_with_font(priority, continue_timer, text_cursor);
}

/* Reads the continue timer from the player record and draws the CONTINUE prompt with that countdown as a
   big digit picture through draw_continue_prompt. */
uint32_t draw_continue_countdown(uint8_t tile_index, uint32_t wave_screen_data)
{
	uint8_t continue_timer = 0, tile_index_2 = 0;
	uint32_t digits_result = 0;

	tile_index_2 = tile_index;
	continue_timer = PLAYER_RECORD(wave_screen_data)->continue_timer;
	digits_result = draw_continue_prompt(tile_index_2, continue_timer);
	return digits_result;
}

/* Erases the player's CONTINUE prompt and big countdown digits through erase_continue_prompt and returns
   its result. */
uint32_t erase_continue_prompt_for_player(uint8_t char_index)
{
	uint8_t char_index_2 = 0;
	uint32_t tile_result = 0;

	char_index_2 = char_index;
	tile_result = erase_continue_prompt(char_index_2);
	return tile_result;
}

/* Draws the JOIN NOW text at the player's spot in tile RAM, taken from a per-player address table by the
   player index. */
void CONSOLE_ORIGINAL(draw_join_now_text)(uint8_t string_index)
{
	uint8_t font_index = 0, is_sprite = 0;
	uint32_t data_stream = 0, ignored = 0, join_text_address = 0;

	join_text_address = player_join_text_tile_addresses[string_index & 0x3FFFu];
	tile_ram_cursor = join_text_address;
	is_sprite = 5u;
	font_index = 0u;
	data_stream = join_now_text_string_ADDRESS;
	draw_mixed_digit_string(is_sprite, font_index, data_stream, &join_text_address, &ignored);
}

/* Unused: Erases the JOIN NOW text at the player's spot in tile RAM by blanking its cells with
   clear_font_string. */
void clear_sprite_digits_of_indexed_digit_table_entry(uint8_t digit_index)
{
	uint32_t data_stream = 0, join_text_address = 0;

	join_text_address = player_join_text_tile_addresses[digit_index];
	tile_ram_cursor = join_text_address;
	ground_distance_0_7 = 0u;
	data_stream = join_now_text_string_ADDRESS;
	clear_font_string(join_text_address, data_stream);
}

/* Looks up an entry of rom_test_texts by index and draws it as text with draw_text_entry or, when bit 7
   of the index is set, erases it with erase_text_entry. Returns the pointer after the entry. */
uint32_t load_test_text_entry(uint16_t text_index)
{
	uint32_t data_pointer = 0, entry_table = 0, ignored = 0;

	text_index = (uint16_t)(text_index << 2);
	if ((text_index & 0x200u) != 0u)
	{
		entry_table = TABLE32(rom_test_texts, text_index & 0x1FFu);
		return erase_text_entry(entry_table);
	}
	data_pointer = TABLE32(rom_test_texts, (uint32_t)(int16_t)text_index);
	draw_text_entry(&ignored, &data_pointer);
	return data_pointer;
}

/* Draws one text entry from the data stream: reads its tile RAM address into tile_ram_cursor and its
   attribute byte into fetch_x_offset_0_7, then draw_text_entry_chars writes the characters. The advanced
   stream pointer is handed back through the parameter. */
void draw_text_entry(uint32_t *p_hex_value, uint32_t *p_data_pointer)
{
	*p_hex_value = mem_read32(*p_data_pointer);
	tile_ram_cursor = *p_hex_value;
	*p_data_pointer += 4u;
	fetch_x_offset_0_7 = mem_read8(*p_data_pointer);
	(*p_data_pointer)++;
	draw_text_entry_chars(p_hex_value, p_data_pointer);
}

/* Writes a text entry's characters as tile cells from tile_ram_cursor on: the attribute byte and the
   character code less 30 hex for each, a special fixed cell for code 5B, ending at 3F or at 2F, which
   starts the next entry through draw_text_entry. */
void draw_text_entry_chars(uint32_t *p_hex_value, uint32_t *p_data_pointer)
{
	uint8_t char_code = 0;
	uint32_t special_tile_address = 0, char_tile_address = 0;

	for (;;)
	{
		char_code = mem_read8(*p_data_pointer);
		(*p_data_pointer)++;
		if (char_code == 0x3Fu)
		{
			return;
		}
		if (char_code == 0x2Fu)
			break;
		if (char_code == 0x5Bu)
		{
			*p_hex_value = LINKED(*p_hex_value, tile_ram_cursor & 0xFFFFu);
			mem_write8(*p_hex_value, fetch_x_offset_0_7 | 1u);
			(*p_hex_value)++;
			special_tile_address = *p_hex_value;
			(*p_hex_value)++;
			tile_ram_cursor = *p_hex_value;
			mem_write8(special_tile_address, 0xEDu);
			continue;
		}
		*p_hex_value = LINKED(*p_hex_value, tile_ram_cursor & 0xFFFFu);
		mem_write8(*p_hex_value, fetch_x_offset_0_7);
		(*p_hex_value)++;
		char_tile_address = *p_hex_value;
		(*p_hex_value)++;
		tile_ram_cursor = *p_hex_value;
		mem_write8(char_tile_address, char_code - 0x30u);
	}
	draw_text_entry(p_hex_value, p_data_pointer);
}

/* Erases a text entry: for each group reads the tile RAM address and attribute byte and writes a blank
   cell for every character until 3F, with 2F starting the next group, and leaves tile_ram_cursor and
   fetch_x_offset_0_7 set for the last group. Returns the pointer after the entry. */
uint32_t erase_text_entry(uint32_t entry_table)
{
	uint8_t attribute_byte = 0, character_byte = 0;
	uint32_t tile_address = 0;

	for (;;)
	{
		tile_address = mem_read32(entry_table);
		entry_table += 4u;
		attribute_byte = mem_read8(entry_table);
		entry_table++;
		for (;;)
		{
			character_byte = mem_read8(entry_table);
			entry_table++;
			if (character_byte == 0x3Fu)
			{
				tile_ram_cursor = tile_address;
				fetch_x_offset_0_7 = attribute_byte;
				return entry_table;
			}
			if (character_byte == 0x2Fu)
				break;
			mem_write8(tile_address, attribute_byte);
			tile_address++;
			mem_write8(tile_address, 0x10u);
			tile_address++;
		}
	}
	unreachable();
}

/* Runs a display command: each bit set in the flags (bits 0 to 6) reads the next pointer of the display
   list and loads that piece (text tile block, upper or lower small or large map section, metatile block,
   or a nested display command). With no flags set it loads the two large map sections of the current
   stage_area instead. Then decrements jobs_pending and saves the list position in stage_script_place. */
void execute_display_command_list(uint8_t command_flags, uint32_t *p_tile_ram_base, uint32_t *p_source_pointer, uint32_t *p_command_stream)
{
	uint32_t ignored = 0, read_cursor = 0, source_pointer = 0;

	text_display_mode = command_flags;
	if (command_flags != 0u)
	{
		read_cursor = display_list_cursor;
		if ((command_flags & 1u) != 0u)
		{
			*p_command_stream = mem_read32(read_cursor);
			read_cursor += 4u;
			*p_command_stream = copy_text_tile_block(*p_tile_ram_base, *p_source_pointer, *p_command_stream);
		}
		if ((text_display_mode & 2u) != 0u)
		{
			*p_command_stream = mem_read32(read_cursor);
			read_cursor += 4u;
			load_upper_small_map_section(*p_tile_ram_base, p_source_pointer, p_command_stream);
		}
		if ((text_display_mode & 4u) != 0u)
		{
			*p_command_stream = mem_read32(read_cursor);
			read_cursor += 4u;
			load_lower_small_map_section(*p_tile_ram_base, p_source_pointer, p_command_stream);
		}
		if ((text_display_mode & 8u) != 0u)
		{
			*p_command_stream = mem_read32(read_cursor);
			read_cursor += 4u;
			load_upper_large_map_section(*p_tile_ram_base, p_source_pointer, p_command_stream);
		}
		if ((text_display_mode & 0x10u) != 0u)
		{
			*p_command_stream = mem_read32(read_cursor);
			read_cursor += 4u;
			load_lower_large_map_section(*p_tile_ram_base, p_source_pointer, p_command_stream);
		}
		if ((text_display_mode & 0x20u) != 0u)
		{
			*p_command_stream = mem_read32(read_cursor);
			read_cursor += 4u;
			load_metatile_block(p_tile_ram_base, p_source_pointer, p_command_stream);
		}
		if ((text_display_mode & 0x40u) != 0u)
		{
			*p_command_stream = mem_read32(read_cursor);
			read_cursor += 4u;
			*p_command_stream = dispatch_display_command(*p_command_stream);
		}
	}
	else
	{
		read_cursor = 0x8DFEu + (stage_area << 3);
		source_pointer = DATA32(read_cursor);
		read_cursor += 4u;
		load_upper_large_map_section(*p_tile_ram_base, &ignored, &source_pointer);
		*p_command_stream = DATA32(read_cursor);
		load_lower_large_map_section(*p_tile_ram_base, p_source_pointer, p_command_stream);
	}
	jobs_pending--;
	stage_script_place = read_cursor;
}

/* Display command: with bit 0 of the mode clear it updates the wave tile display, otherwise it loads the
   wave tile data; either way it then decrements jobs_pending. */
void update_wave_display(uint8_t mode, uint32_t *p_tile_data, uint32_t *p_source_data)
{
	text_display_mode = mode;
	if ((mode & 1u) == 0u)
		update_wave_tile_display(p_tile_data, p_source_data);
	else
		load_wave_tile_data(p_tile_data, p_source_data);
	jobs_pending--;
}

/* Draws a stage_texts block into tile RAM: the block lists entries of a tile RAM address, a cell count
   and an attribute byte, followed by the tile codes, and each entry writes its cells as attribute and
   tile code pairs. The stream positions are handed back through the parameters. */
void expand_text_block(uint16_t text_index, uint32_t *p_output_end, uint32_t *p_table_end)
{
	uint8_t attribute_byte = 0, tile_code = 0;
	uint16_t count = 0, count_2 = 0;
	uint32_t tile_write_addr = 0;
	uint16_t inner_remaining = 0, outer_remaining = 0;

	*p_table_end = stage_texts[text_index & 0x3FFFu];
	count = mem_read16(*p_table_end);
	*p_table_end += 2u;
	*p_output_end = *p_table_end + (int16_t)(count * 6u);
	count = (count & ~0xFFu) | (uint8_t)(count - 1u);
	do
	{
		tile_write_addr = mem_read32(*p_table_end);
		*p_table_end += 4u;
		count_2 = mem_read8(*p_table_end);
		count_2 = (uint8_t)(count_2 - 1u);
		(*p_table_end)++;
		attribute_byte = mem_read8(*p_table_end);
		(*p_table_end)++;
		do
		{
			tile_code = mem_read8(*p_output_end);
			mem_write8(tile_write_addr, attribute_byte);
			tile_write_addr++;
			mem_write8(tile_write_addr, tile_code);
			inner_remaining = count_2 - 1u;
			count_2 = inner_remaining;
			(*p_output_end)++;
			tile_write_addr++;
		} while (inner_remaining != 0xFFFFu);
		outer_remaining = count - 1u;
		count = outer_remaining;
	} while (outer_remaining != 0xFFFFu);
	tile_ram_cursor = tile_write_addr;
	probe_tile_number_8_15 = count;
	probe_tile_kind_0_15 = count_2;
	fetch_x_offset_0_7 = tile_code;
}

/* Draws the credits line from the test text table: the free play text (entry 4) when free_play is set,
   the no-credit text (entry 3) when p1_credits is zero, otherwise the credits text (entry 0) followed by
   p1_credits as digits. */
void draw_credits_line(uint32_t *p_vram_base, uint32_t *p_text_entry)
{
	uint8_t credits = 0, digit_value = 0;
	uint16_t text_index = 0;
	uint32_t ignored = 0, vram_base = 0;

	text_index = 4u;
	if (free_play != 0u)
		*p_text_entry = load_test_text_entry(text_index);
	else if (COIN_CREDIT(COIN_CREDIT_ADDRESS(0))->credits == 0u)
	{
		text_index = 3u;
		*p_text_entry = load_test_text_entry(text_index);
	}
	else
	{
		text_index = 0u;
		load_test_text_entry(text_index);
		credits = COIN_CREDIT(COIN_CREDIT_ADDRESS(0))->credits;
		probe_tile_kind_0_15 = 6u;
		digit_value = 6u;
		vram_base = rom_test_texts_0 + 0xEu;
		draw_digit_row_with_priority(digit_value, credits, vram_base, &ignored, p_vram_base, p_text_entry);
	}
}

/* Pads the start of the text row with blank cells, then reads a count from the first byte of the address
   space and draws it: one init_text_line cell per count past one when it is four or less, or digits
   through draw_six_digit_score (with digit_fill cleared meanwhile) when above four. Does nothing past
   the padding when the count is one or less. */
void draw_score_line(uint32_t *p_bcd_result, uint32_t *p_hex_result)
{
	uint8_t rows_remaining = 0;
	uint16_t digits_to_draw = 0;
	uint32_t destination = 0, score_line_tile_address = 0, text_line_pointer = 0;
	uint8_t saved_digit_fill = 0;
	uint8_t counter = 0;

	destination = TILE_RAM + 0x208u;
	tile_ram_cursor = TILE_RAM + 0x208u;
	pad_text_line(destination);
	rows_remaining = mem_read8(0u);
	ground_distance_0_7 = rows_remaining;
	if (rows_remaining <= 1u)
		return;
	rows_remaining--;
	if (rows_remaining > 4u)
	{
		score_line_tile_address = TILE_RAM + 0x208u;
		score_line_tile_address = init_text_line(score_line_tile_address);
		saved_digit_fill = digit_fill;
		digit_fill = 0u;
		digits_to_draw = mem_read8(0u);
		digits_to_draw = (uint8_t)(digits_to_draw - 1u);
		score_line_tile_address = (score_line_tile_address & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
		draw_six_digit_score(digits_to_draw, score_line_tile_address, p_bcd_result, p_hex_result);
		digit_fill = saved_digit_fill;
		return;
	}
	text_line_pointer = TILE_RAM + 0x208u;
	tile_ram_cursor = TILE_RAM + 0x208u;
	do
	{
		text_line_pointer = (text_line_pointer & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
		text_line_pointer = init_text_line(text_line_pointer);
		counter = rows_remaining;
		rows_remaining = (uint8_t)(counter - 1u);
	} while (counter != 1u);
	ground_distance_0_7 = rows_remaining;
}

/* Writes one text cell (attribute zero, tile code 78 hex) at the destination, leaves tile_ram_cursor
   after it and returns that address. */
uint32_t init_text_line(uint32_t destination)
{
	uint32_t tile_code_address = 0;

	io_write8(destination, 0u);
	destination++;
	tile_code_address = destination;
	destination++;
	tile_ram_cursor = destination;
	io_write8(tile_code_address, 0x78u);
	return destination;
}

/* Writes four blank cells (attribute zero, tile code 10 hex) at tile_ram_cursor, leaving it after them,
   and clears fetch_x_offset_0_7. */
void pad_text_line(uint32_t destination)
{
	uint8_t blank_tile_code = 0, zero_byte = 0;
	uint16_t count = 0;
	uint16_t remaining_pairs = 0;
	uint32_t tile_code_address = 0;

	count = 3u;
	blank_tile_code = 0x10u;
	zero_byte = 0u;
	do
	{
		destination = LINKED(destination, tile_ram_cursor & 0xFFFFu);
		mem_write8(destination, zero_byte);
		destination++;
		tile_code_address = destination;
		destination++;
		tile_ram_cursor = destination;
		mem_write8(tile_code_address, blank_tile_code);
		remaining_pairs = count - 1u;
		count = remaining_pairs;
	} while (remaining_pairs != 0xFFFFu);
	fetch_x_offset_0_7 = zero_byte;
}

/* Draws the stage header: the STAGE text (with an extra text first when second_loop is set), then the
   stage number as a glyph after it (stage_number plus one plus the index). When the index has its top
   bit set it erases the two header texts instead. */
void draw_stage_header_text(uint8_t stage_index, uint32_t *p_font_table, uint32_t *p_data_stream)
{
	uint8_t flags = 0, glyph_index = 0;
	uint16_t digit_value = 0;
	uint32_t ignored = 0, ignored_2 = 0, tile_line = 0;

	if ((int8_t)stage_index < 0)
	{
		digit_value = 0x8Au;
		draw_or_erase_stage_text(digit_value, &ignored, &ignored_2);
		digit_value = 0x82u;
		draw_or_erase_stage_text(digit_value, p_font_table, p_data_stream);
		return;
	}
	text_display_mode = stage_index;
	if (second_loop != 0u)
	{
		digit_value = 0xAu;
		draw_or_erase_stage_text(digit_value, &ignored, &ignored_2);
	}
	digit_value = 2u;
	draw_or_erase_stage_text(digit_value, &ignored, p_data_stream);
	tile_line = stage_texts_2 + 0xCu;
	tile_ram_cursor = tile_line;
	glyph_index = (uint8_t)(stage_number + 1u + text_display_mode);
	*p_font_table = font_0090ec_ADDRESS;
	probe_tile_kind_0_15 = (uint8_t)(stage_header_text_attribute[0] << 5);
	flags = probe_tile_kind_0_15;
	write_text_glyph(flags, glyph_index, tile_line, *p_font_table);
}

/* Display command that does nothing: its handler only returns. */
void noop_display_command(void)
{
}

/* Test mode display command: writes the first_extend_at score digits (and the further_extend_top digits
   when further_extends_on is set) into the matching test text, then draws that text, entry 6 or 7. */
uint32_t draw_extend_score_settings(void)
{
	uint16_t text_index = 0;
	uint32_t buffer = 0, record = 0;

	if (further_extends_on == 0u)
	{
		buffer = first_extend_line_tile_position[0] + 0xFu;
		record = first_extend_at_ADDRESS;
		draw_record_digits_with_blanks(buffer, record);
		text_index = 6u;
		return load_test_text_entry(text_index);
	}
	buffer = first_extend_line_tile_position[0] + 0xFu;
	record = first_extend_at_ADDRESS;
	draw_record_digits_with_blanks(buffer, record);
	buffer = rom_test_texts_7 + 0xFu;
	record = further_extend_top_ADDRESS;
	draw_record_digits_with_blanks(buffer, record);
	text_index = 7u;
	return load_test_text_entry(text_index);
}

/* Draws or erases a stage_texts entry: the low six bits of the value pick the text, bit 6 picks the font
   table and bit 7 selects erasing instead of drawing. */
void draw_or_erase_stage_text(uint16_t digit_value, uint32_t *p_font_table, uint32_t *p_data_stream)
{
	uint16_t font_size_bits = 0;
	uint32_t ignored = 0;

	font_size_bits = (digit_value >> 4) & 4u;
	*p_font_table = font_table_0090e4[font_size_bits / 4u];
	if ((digit_value & 0x80u) != 0u)
	{
		*p_data_stream = stage_texts[digit_value & 0x3Fu];
		ground_distance_0_7 = font_size_bits;
		clear_font_string_records(&ignored, p_data_stream);
		return;
	}
	*p_data_stream = stage_texts[digit_value & 0x3Fu];
	ground_distance_0_7 = font_size_bits;
	draw_font_string_records(*p_font_table, &ignored, p_data_stream);
}

/* Converts the byte value to decimal digits with convert_value_to_decimal_digits, which leaves them on
   the stack, and has write_font_string draw them as font glyphs at the text destination with the given
   priority. */
void draw_score_with_font(uint8_t priority, uint16_t score_value, uint32_t text_destination)
{
	uint32_t ignored = 0, ignored_2 = 0;

	score_value &= 0xFFu;
	memory_sp = memory_sp - 4u;
	convert_value_to_decimal_digits(score_value, &ignored, &ignored_2);
	memory_sp = memory_sp + 4u;
	write_font_string(priority, text_destination);
}

/* Unused: Like draw_score_with_font, but first blanks a block of two cells by two rows at
   tile_ram_cursor before drawing the digits. */
void clear_two_sprite_pairs_and_write_score_font_string(uint8_t priority, uint16_t score_value, uint32_t text_destination)
{
	uint32_t ignored = 0, ignored_2 = 0;

	score_value &= 0xFFu;
	memory_sp = memory_sp - 4u;
	convert_value_to_decimal_digits(score_value, &ignored, &ignored_2);
	text_destination = LINKED(text_destination, tile_ram_cursor & 0xFFFFu);
	mem_write8(text_destination, 0u);
	mem_write8(text_destination + 1u, 0x10u);
	mem_write8(text_destination + 2u, 0u);
	mem_write8(text_destination + 3u, 0x10u);
	mem_write8(text_destination + 0x80u, 0u);
	mem_write8(text_destination + 0x81u, 0x10u);
	mem_write8(text_destination + 0x82u, 0u);
	mem_write8(text_destination + 0x83u, 0x10u);
	memory_sp = memory_sp + 4u;
	write_font_string(priority, text_destination);
}

/* Draws the decimal digits convert_value_to_decimal_digits left on the stack as font glyphs at the text
   destination, skipping a leading zero digit, with the priority shifted into the glyph attribute. Pops
   the digit buffer. */
void write_font_string(uint8_t priority, uint32_t text_destination)
{
	uint8_t flags = 0, glyph_index = 0;
	uint16_t count = 0;
	uint32_t glyph_table = 0, string_pointer = 0;
	uint8_t character_code = 0;
	uint16_t glyphs_remaining = 0, space_count = 0;

	probe_tile_kind_0_15 = (uint8_t)(priority << 5);
	count = 1u;
	string_pointer = memory_sp;
	for (;;)
	{
		character_code = mem_read8(string_pointer);
		glyph_index = character_code;
		if (character_code != 0u)
		{
			do
			{
				glyph_index = mem_read8(string_pointer);
				glyph_table = font_0090ec_ADDRESS;
				flags = probe_tile_kind_0_15 & 0xFFu;
				string_pointer++;
				text_destination = write_text_glyph(flags, glyph_index, text_destination, glyph_table);
				glyphs_remaining = count - 1u;
				count = glyphs_remaining;
			} while (glyphs_remaining != 0xFFFFu);
			break;
		}
		string_pointer++;
		space_count = count - 1u;
		count = space_count;
		if (space_count == 0xFFFFu)
		{
			glyph_table = font_0090ec_ADDRESS;
			flags = probe_tile_kind_0_15;
			write_text_glyph(flags, glyph_index, text_destination, glyph_table);
			break;
		}
	}
	memory_sp = string_pointer + 4u;
}

/* Unused: Converts a score value from BCD to hex and draws one row of font text sprites at the text
   destination with the given priority. */
void convert_score_and_draw_font_text_row(uint8_t priority, uint16_t score_value, uint32_t text_destination)
{
	uint32_t ignored = 0, ignored_2 = 0;

	score_value &= 0xFFu;
	memory_sp = memory_sp - 4u;
	convert_value_to_decimal_digits(score_value, &ignored, &ignored_2);
	memory_sp = memory_sp + 4u;
	draw_font_text_row(priority, text_destination);
}

/* Converts the value to decimal digits, blanks a block of four cells by two rows at tile_ram_cursor,
   then draws the digits as large glyphs with draw_font_text_row at the given priority. */
void clear_text_tile_and_draw_row(uint8_t priority, uint16_t score_value, uint32_t tile_ram_base)
{
	uint32_t ignored = 0, ignored_2 = 0;

	memory_sp = memory_sp - 4u;
	convert_value_to_decimal_digits(score_value, &ignored, &ignored_2);
	tile_ram_base = LINKED(tile_ram_base, tile_ram_cursor & 0xFFFFu);
	mem_write8(tile_ram_base, 0u);
	mem_write8(tile_ram_base + 1u, 0x10u);
	mem_write8(tile_ram_base + 2u, 0u);
	mem_write8(tile_ram_base + 3u, 0x10u);
	mem_write8(tile_ram_base + 4u, 0u);
	mem_write8(tile_ram_base + 5u, 0x10u);
	mem_write8(tile_ram_base + 6u, 0u);
	mem_write8(tile_ram_base + 7u, 0x10u);
	mem_write8(tile_ram_base + 0x80u, 0u);
	mem_write8(tile_ram_base + 0x81u, 0x10u);
	mem_write8(tile_ram_base + 0x82u, 0u);
	mem_write8(tile_ram_base + 0x83u, 0x10u);
	mem_write8(tile_ram_base + 0x84u, 0u);
	mem_write8(tile_ram_base + 0x85u, 0x10u);
	mem_write8(tile_ram_base + 0x86u, 0u);
	mem_write8(tile_ram_base + 0x87u, 0x10u);
	memory_sp = memory_sp + 4u;
	draw_font_text_row(priority, tile_ram_base);
}

/* Draws the decimal digits convert_value_to_decimal_digits left on the stack as large two-cell-tall font
   glyphs (draw_big_font_glyph) at tile_ram, skipping a leading zero digit, with the priority shifted
   into the glyph attribute. Pops the digit buffer. */
void draw_font_text_row(uint8_t priority, uint32_t tile_ram)
{
	uint8_t sprite_index = 0;
	uint16_t count = 0;
	uint32_t glyph_data_pointer = 0, tile_data = 0;
	uint8_t glyph_index = 0;
	uint16_t glyph_count = 0, leading_digits_left = 0;

	priority = (uint8_t)(priority << 5);
	count = 1u;
	glyph_data_pointer = memory_sp;
	for (;;)
	{
		glyph_index = mem_read8(glyph_data_pointer);
		sprite_index = glyph_index;
		if (glyph_index != 0u)
		{
			do
			{
				sprite_index = mem_read8(glyph_data_pointer);
				tile_data = font_0091b0_ADDRESS;
				glyph_data_pointer++;
				tile_ram = draw_big_font_glyph(priority, sprite_index, tile_ram, tile_data);
				glyph_count = count - 1u;
				count = glyph_count;
			} while (glyph_count != 0xFFFFu);
			break;
		}
		glyph_data_pointer++;
		leading_digits_left = count - 1u;
		count = leading_digits_left;
		if (leading_digits_left == 0xFFFFu)
		{
			tile_data = font_0091b0_ADDRESS;
			draw_big_font_glyph(priority, sprite_index, tile_ram, tile_data);
			break;
		}
	}
	memory_sp = glyph_data_pointer + 4u;
}

/* Converts the value to decimal digits, blanks an area of eleven cells by two rows at tile_ram, then
   draws up to six digits as large font glyphs with leading zeros skipped and a separator glyph after the
   third digit. */
void draw_bonus_score_row(uint8_t priority, uint16_t bcd_value, uint32_t tile_ram)
{
	uint8_t sprite_index = 0;
	uint16_t count = 0;
	uint32_t ignored = 0, ignored_2 = 0, stack_pointer = 0, tile_data = 0;
	uint8_t digit_code = 0;
	uint16_t digits_left = 0, digits_left_after_skip = 0;

	memory_sp = memory_sp - 4u;
	convert_value_to_decimal_digits(bcd_value, &ignored, &ignored_2);
	tile_ram = LINKED(tile_ram, tile_ram_cursor & 0xFFFFu);
	mem_write8(tile_ram, 0u);
	mem_write8(tile_ram + 1u, 0x10u);
	mem_write8(tile_ram + 2u, 0u);
	mem_write8(tile_ram + 3u, 0x10u);
	mem_write8(tile_ram + 4u, 0u);
	mem_write8(tile_ram + 5u, 0x10u);
	mem_write8(tile_ram + 6u, 0u);
	mem_write8(tile_ram + 7u, 0x10u);
	mem_write8(tile_ram + 8u, 0u);
	mem_write8(tile_ram + 9u, 0x10u);
	mem_write8(tile_ram + 0xAu, 0u);
	mem_write8(tile_ram + 0xBu, 0x10u);
	mem_write8(tile_ram + 0xCu, 0u);
	mem_write8(tile_ram + 0xDu, 0x10u);
	mem_write8(tile_ram + 0xEu, 0u);
	mem_write8(tile_ram + 0xFu, 0x10u);
	mem_write8(tile_ram + 0x10u, 0u);
	mem_write8(tile_ram + 0x11u, 0x10u);
	mem_write8(tile_ram + 0x12u, 0u);
	mem_write8(tile_ram + 0x13u, 0x10u);
	mem_write8(tile_ram + 0x14u, 0u);
	mem_write8(tile_ram + 0x15u, 0x10u);
	mem_write8(tile_ram + 0x80u, 0u);
	mem_write8(tile_ram + 0x81u, 0x10u);
	mem_write8(tile_ram + 0x82u, 0u);
	mem_write8(tile_ram + 0x83u, 0x10u);
	mem_write8(tile_ram + 0x84u, 0u);
	mem_write8(tile_ram + 0x85u, 0x10u);
	mem_write8(tile_ram + 0x86u, 0u);
	mem_write8(tile_ram + 0x87u, 0x10u);
	mem_write8(tile_ram + 0x88u, 0u);
	mem_write8(tile_ram + 0x89u, 0x10u);
	mem_write8(tile_ram + 0x8Au, 0u);
	mem_write8(tile_ram + 0x8Bu, 0x10u);
	mem_write8(tile_ram + 0x8Cu, 0u);
	mem_write8(tile_ram + 0x8Du, 0x10u);
	mem_write8(tile_ram + 0x8Eu, 0u);
	mem_write8(tile_ram + 0x8Fu, 0x10u);
	mem_write8(tile_ram + 0x90u, 0u);
	mem_write8(tile_ram + 0x91u, 0x10u);
	mem_write8(tile_ram + 0x92u, 0u);
	mem_write8(tile_ram + 0x93u, 0x10u);
	mem_write8(tile_ram + 0x94u, 0u);
	mem_write8(tile_ram + 0x95u, 0x10u);
	priority = (uint8_t)(priority << 5);
	count = 5u;
	stack_pointer = memory_sp;
	for (;;)
	{
		digit_code = mem_read8(stack_pointer);
		sprite_index = digit_code;
		if (digit_code != 0u)
		{
			do
			{
				sprite_index = mem_read8(stack_pointer);
				tile_data = font_0091b0_ADDRESS;
				stack_pointer++;
				tile_ram = draw_big_font_glyph(priority, sprite_index, tile_ram, tile_data);
				if (count == 3u)
				{
					sprite_index = 0xFCu;
					tile_data = font_0091b0_ADDRESS;
					tile_ram = draw_big_font_glyph(priority, sprite_index, tile_ram, tile_data);
				}
				digits_left = count - 1u;
				count = digits_left;
			} while (digits_left != 0xFFFFu);
			break;
		}
		digits_left_after_skip = count - 1u;
		count = digits_left_after_skip;
		stack_pointer++;
		if (digits_left_after_skip == 0xFFFFu)
		{
			tile_data = font_0091b0_ADDRESS;
			draw_big_font_glyph(priority, sprite_index, tile_ram, tile_data);
			break;
		}
	}
	memory_sp = stack_pointer + 4u;
}

/* Sets the carried ground_distance register to zero and returns zero. */
uint32_t return_zero_in_ground_distance(void)
{
	uint32_t zero_result = 0;

	zero_result = 0u;
	ground_distance_0_7 = 0u;
	return zero_result;
}

/* Sets the carried ground_distance register to minus one and returns it. */
uint32_t return_minus_one_in_ground_distance(void)
{
	uint32_t minus_one_result = 0;

	minus_one_result = 0xFFFFFFFFu;
	ground_distance_0_7 = 0xFFFFFFFFu;
	return minus_one_result;
}

/* Unused: Draws or blanks groups of cells from a table of blocks with write_tile_quad: each block gives
   a start address and colour bits, then one word per group (colour byte and tile code) until a zero word
   ends the block and an all-ones word ends the table. */
void draw_pixel_text_blocks_until_end_marker(uint8_t clear_flag, uint32_t block_table)
{
	uint8_t colour_high_bits = 0, pixel_colour = 0, pixel_row = 0;
	uint16_t group_word = 0;
	uint32_t pixel_data = 0;

	for (;;)
	{
		pixel_data = mem_read32(block_table);
		block_table += 4u;
		colour_high_bits = (uint8_t)(mem_read16(block_table) << 5);
		block_table += 2u;
		for (;;)
		{
			group_word = mem_read16(block_table);
			block_table += 2u;
			if (group_word == 0xFFFFu)
				return;
			if (group_word == 0u)
				break;
			pixel_colour = mem_read8(block_table - 2u) | colour_high_bits;
			pixel_row = mem_read8(block_table - 1u);
			pixel_data = write_tile_quad(clear_flag, pixel_colour, pixel_row, pixel_data);
		}
	}
}

/* Unused: Writes one block of two cells by two rows at the address: blank cells when clear_flag is set,
   otherwise the colour byte with consecutive tile codes on the first row and the codes 16 higher on the
   second. Returns the address four bytes further on. */
uint32_t write_tile_quad(uint8_t clear_flag, uint8_t pixel_colour, uint8_t pixel_row, uint32_t pixel_data)
{
	if (clear_flag != 0u)
	{
		mem_write8(pixel_data, 0u);
		mem_write8(pixel_data + 1u, 0x10u);
		mem_write8(pixel_data + 2u, 0u);
		mem_write8(pixel_data + 3u, 0x10u);
		mem_write8(pixel_data + 0x80u, 0u);
		mem_write8(pixel_data + 0x81u, 0x10u);
		mem_write8(pixel_data + 0x82u, 0u);
		mem_write8(pixel_data + 0x83u, 0x10u);
		pixel_data += 4u;
		return pixel_data;
	}
	mem_write8(pixel_data, pixel_colour);
	mem_write8(pixel_data + 1u, pixel_row);
	pixel_row++;
	mem_write8(pixel_data + 2u, pixel_colour);
	mem_write8(pixel_data + 3u, pixel_row);
	pixel_row += 0xFu;
	mem_write8(pixel_data + 0x80u, pixel_colour);
	mem_write8(pixel_data + 0x81u, pixel_row);
	mem_write8(pixel_data + 0x82u, pixel_colour);
	mem_write8(pixel_data + 0x83u, pixel_row + 1u);
	pixel_data += 4u;
	return pixel_data;
}

/* Display command: loads the fill words for the character index with load_char_palette, then fills each
   of the three tile RAM blocks whose bit is set in the index (bits 0, 1 and 2) with them, and decrements
   jobs_pending. */
uint32_t fill_text_tile_rows(uint8_t char_index)
{
	uint32_t bg_color = 0, fg_color = 0, tile_base_address = 0;

	load_char_palette(char_index, &fg_color, &bg_color, &tile_base_address);
	if ((char_index & 1u) != 0u)
	{
		tile_base_address = TILE_RAM + 0x1000u;
		tile_base_address = fill_text_rows_from_palette(fg_color, bg_color, tile_base_address);
	}
	if ((char_index & 2u) != 0u)
	{
		tile_base_address = TILE_RAM + 0x2000u;
		tile_base_address = fill_text_rows_from_palette_b(fg_color, bg_color, tile_base_address);
	}
	if ((char_index & 4u) != 0u)
	{
		tile_base_address = TILE_RAM + 0x3000u;
		tile_base_address = fill_text_rows_from_palette_b(fg_color, bg_color, tile_base_address);
	}
	jobs_pending--;
	return tile_base_address;
}

/* Takes the two bytes for the character's high nibble from the text_colour_pairs table, repeats each
   across a 32-bit word as the foreground and background fill words and keeps them in probe_y_0_15 and
   second_probe_x_0_15. */
void load_char_palette(uint8_t char_index, uint32_t *p_foreground_word, uint32_t *p_background_word, uint32_t *p_palette_source)
{
	uint16_t palette_row_index = 0;

	*p_palette_source = text_colour_pairs_ADDRESS;
	palette_row_index = (char_index & 0xF0u) >> 3;
	*p_foreground_word = (text_colour_pairs[palette_row_index] << 8) | text_colour_pairs[palette_row_index];
	*p_foreground_word = (*p_foreground_word << 16) | (*p_foreground_word >> 16) | text_colour_pairs[palette_row_index];
	*p_foreground_word = (*p_foreground_word & ~0xFFFFu) | (uint16_t)(*p_foreground_word << 8);
	probe_y_0_15 = *p_foreground_word | text_colour_pairs[palette_row_index];
	*p_background_word = (char_group_background_fill_bytes[palette_row_index] << 8) | char_group_background_fill_bytes[palette_row_index];
	*p_background_word = (*p_background_word << 16) | (*p_background_word >> 16) | char_group_background_fill_bytes[palette_row_index];
	*p_background_word = (*p_background_word & ~0xFFFFu) | (uint16_t)(*p_background_word << 8);
	second_probe_x_0_15 = *p_background_word | char_group_background_fill_bytes[palette_row_index];
	fetch_x_offset_0_7 = palette_row_index;
}

/* Takes the fill words from probe_y_0_15 and second_probe_x_0_15, sets the pass count in probe_x to 127
   and fills a whole tile RAM block through fill_text_rows, working down from the given end address. */
uint32_t fill_text_rows_from_palette(uint32_t foreground_palette, uint32_t background_palette, uint32_t tile_address)
{
	foreground_palette = (foreground_palette & ~0xFFFFu) | (probe_y_0_15 & 0xFFFFu);
	background_palette = (background_palette & ~0xFFFFu) | (second_probe_x_0_15 & 0xFFFFu);
	probe_x_0_7 = 0x7Fu;
	probe_x_8_15 = 0x7Fu;
	return fill_text_rows(foreground_palette, background_palette, tile_address);
}

/* Same as fill_text_rows_from_palette, entered for the second and third tile RAM blocks: takes the fill
   words from probe_y_0_15 and second_probe_x_0_15 and fills the block that ends at the given address. */
uint32_t fill_text_rows_from_palette_b(uint32_t foreground_palette, uint32_t background_palette, uint32_t tile_address)
{
	foreground_palette = (foreground_palette & ~0xFFFFu) | (probe_y_0_15 & 0xFFFFu);
	background_palette = (background_palette & ~0xFFFFu) | (second_probe_x_0_15 & 0xFFFFu);
	probe_x_0_7 = 0x7Fu;
	probe_x_8_15 = 0x7Fu;
	return fill_text_rows(foreground_palette, background_palette, tile_address);
}

/* Fills a 4 KB block of tile RAM that ends at the given address, working downwards in 32-byte passes
   (128 of them, counted in probe_x): the foreground word's bytes go to even addresses and the background
   word's to odd ones. Returns the block's start. */
uint32_t fill_text_rows(uint32_t foreground_word, uint32_t background_word, uint32_t tile_address)
{
	uint16_t passes_left = 0;

	do
	{
		io_write8(tile_address - 8u, foreground_word >> 24);
		io_write8(tile_address - 6u, foreground_word >> 16);
		io_write8(tile_address - 4u, foreground_word >> 8);
		io_write8(tile_address - 2u, foreground_word);
		io_write8(tile_address - 7u, background_word >> 24);
		io_write8(tile_address - 5u, background_word >> 16);
		io_write8(tile_address - 3u, background_word >> 8);
		io_write8(tile_address - 1u, background_word);
		io_write8(tile_address - 0x10u, foreground_word >> 24);
		io_write8(tile_address - 0xEu, foreground_word >> 16);
		io_write8(tile_address - 0xCu, foreground_word >> 8);
		io_write8(tile_address - 0xAu, foreground_word);
		io_write8(tile_address - 0xFu, background_word >> 24);
		io_write8(tile_address - 0xDu, background_word >> 16);
		io_write8(tile_address - 0xBu, background_word >> 8);
		io_write8(tile_address - 9u, background_word);
		io_write8(tile_address - 0x18u, foreground_word >> 24);
		io_write8(tile_address - 0x16u, foreground_word >> 16);
		io_write8(tile_address - 0x14u, foreground_word >> 8);
		io_write8(tile_address - 0x12u, foreground_word);
		io_write8(tile_address - 0x17u, background_word >> 24);
		io_write8(tile_address - 0x15u, background_word >> 16);
		io_write8(tile_address - 0x13u, background_word >> 8);
		io_write8(tile_address - 0x11u, background_word);
		io_write8(tile_address - 0x20u, foreground_word >> 24);
		io_write8(tile_address - 0x1Eu, foreground_word >> 16);
		io_write8(tile_address - 0x1Cu, foreground_word >> 8);
		io_write8(tile_address - 0x1Au, foreground_word);
		io_write8(tile_address - 0x1Fu, background_word >> 24);
		io_write8(tile_address - 0x1Du, background_word >> 16);
		io_write8(tile_address - 0x1Bu, background_word >> 8);
		io_write8(tile_address - 0x19u, background_word);
		tile_address -= 0x20u;
		passes_left = ((probe_x_0_7 & 0xFFu) | (probe_x_8_15 & 0xFF00u)) - 1u;
		probe_x_0_7 = passes_left;
		probe_x_8_15 = probe_x_0_7;
	} while (passes_left != 0xFFFFu);
	return tile_address;
}

/* Writes one fixed cell (the same attribute and tile code) down eighteen rows at each of three tile RAM
   positions listed in text_area_tile_addresses. */
void fill_three_tile_columns(void)
{
	uint8_t cell_attribute = 0, cell_tile_code = 0;
	uint16_t count = 0, count_2 = 0;
	uint32_t strip_cell_address = 0;
	uint16_t strip_rows_left = 0, strips_left = 0;

	cell_attribute = 0xC1u;
	cell_tile_code = 0xFDu;
	count = 2u;
	do
	{
		strip_cell_address = TABLE32(text_area_tile_addresses, (uint32_t)(int16_t)(count << 2));
		count_2 = 0x11u;
		do
		{
			mem_write8(strip_cell_address, cell_attribute);
			mem_write8(strip_cell_address + 1u, cell_tile_code);
			strip_rows_left = count_2 - 1u;
			count_2 = strip_rows_left;
			strip_cell_address += 0x80u;
		} while (strip_rows_left != 0xFFFFu);
		strips_left = count - 1u;
		count = strips_left;
	} while (strips_left != 0xFFFFu);
}

/* Draws the CONTINUE text at the player's spot from a per-player address table, then draws the big digit
   picture for the countdown value with build_char_tiles and returns its result. */
uint32_t draw_continue_prompt(uint16_t tile_index, uint8_t bank_number)
{
	uint8_t char_index = 0, font_index = 0, is_sprite = 0;
	uint32_t continue_text_address = 0, data_stream = 0, ignored = 0, saved_player_index = 0;
	uint16_t stack = 0, saved_tile_index = 0;

	saved_tile_index = tile_index;
	stack = bank_number;
	continue_text_address = continue_panel_tile_addresses[tile_index & 0x3FFFu];
	tile_ram_cursor = continue_text_address;
	is_sprite = 4u;
	font_index = 0u;
	data_stream = continue_prompt_text_ADDRESS;
	draw_mixed_digit_string(is_sprite, font_index, data_stream, &continue_text_address, &ignored);
	saved_player_index = saved_tile_index;
	fetch_x_offset_16_31 = saved_player_index;
	char_index = stack;
	continue_text_address = (continue_text_address & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
	return build_char_tiles(saved_player_index, char_index, continue_text_address);
}

/* Draws a picture of 8 cells by 9 rows into tile RAM from the pattern given by the low five bits of the
   index in data_00a058: each pattern nibble (0 to 5) picks a tile code from data_00995a, written with a
   fixed attribute. The patterns are the big digits of the continue countdown, with pattern 20 blank. */
uint32_t build_char_tiles(uint32_t tile_base, uint8_t char_index, uint32_t tile_ram)
{
	uint8_t cell_attribute = 0;
	uint16_t count_2 = 0, low_nibble = 0, low_pattern_nibble = 0;
	uint32_t count = 0, pattern_source_ptr = 0;
	uint16_t row_bytes_left = 0, rows_remaining = 0;

	pattern_source_ptr = big_digit_patterns_ADDRESS + (char_index & 0x1Fu) * 0x24u;
	count = 8u;
	tile_ram += 0x1F0u;
	do
	{
		count_2 = 3u;
		cell_attribute = 0x40u;
		do
		{
			low_nibble = BIG_DIGIT_PATTERN_BYTE(pattern_source_ptr) >> 4;
			mem_write8(tile_ram, cell_attribute);
			tile_ram++;
			mem_write8(tile_ram, big_digit_tile_codes[low_nibble]);
			low_pattern_nibble = BIG_DIGIT_PATTERN_BYTE(pattern_source_ptr) & 0xFu;
			tile_ram++;
			mem_write8(tile_ram, cell_attribute);
			tile_ram++;
			mem_write8(tile_ram, big_digit_tile_codes[low_pattern_nibble]);
			row_bytes_left = count_2 - 1u;
			count_2 = row_bytes_left;
			tile_ram++;
			pattern_source_ptr++;
		} while (row_bytes_left != 0xFFFFu);
		rows_remaining = count - 1u;
		count = rows_remaining;
		tile_ram += 0x70u;
	} while (rows_remaining != 0xFFFFu);
	probe_tile_kind_0_15 = count;
	return count;
}

/* Erases the CONTINUE text at the player's spot with clear_font_string, then draws the blank pattern 20
   over the big countdown digits with build_char_tiles. */
uint32_t erase_continue_prompt(uint16_t char_index)
{
	uint8_t char_index_2 = 0;
	uint32_t data_stream = 0, saved_player_index = 0, tile_ram_address = 0;
	uint16_t stack = 0;

	stack = char_index;
	tile_ram_address = continue_panel_tile_addresses[char_index & 0x3FFFu];
	tile_ram_cursor = tile_ram_address;
	ground_distance_0_7 = 0u;
	data_stream = continue_prompt_text_ADDRESS;
	tile_ram_address = clear_font_string(tile_ram_address, data_stream);
	saved_player_index = stack;
	fetch_x_offset_16_31 = saved_player_index;
	char_index_2 = 0x14u;
	tile_ram_address = (tile_ram_address & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
	return build_char_tiles(saved_player_index, char_index_2, tile_ram_address);
}

/* Writes the four BCD digits of the 16-bit value as text cells at the buffer, top digit first: the top
   digit here, then the other three through the three-digit writer. */
void write_four_digit_value_cells(uint16_t score_value, uint32_t buffer_pointer)
{
	uint8_t digit = 0;

	digit = m68k_shift(M68K_ROL, score_value, 4u, 0u, 16);
	buffer_pointer = write_digit_cell(digit, buffer_pointer);
	write_three_digit_value_cells(score_value, buffer_pointer);
}

/* Writes the low three BCD digits of the value as text cells at the buffer, hundreds first, then hands
   the last two to write_two_digit_value_cells. */
void write_three_digit_value_cells(uint16_t score_value, uint32_t buffer_pointer)
{
	uint8_t digit = 0;

	digit = score_value >> 8;
	buffer_pointer = write_digit_cell(digit, buffer_pointer);
	write_two_digit_value_cells(score_value, buffer_pointer);
}

/* Writes the low two BCD digits of the value (tens, then ones) as text cells at the buffer and returns
   the extend flag. */
void write_two_digit_value_cells(uint16_t score_value, uint32_t buffer_pointer)
{
	uint8_t digit = 0;

	digit = score_value >> 4;
	buffer_pointer = write_digit_cell(digit, buffer_pointer);
	write_one_digit_value_cell(score_value, buffer_pointer);
}

/* Writes the low BCD digit of the byte as a text cell at the buffer and returns the extend flag. */
void write_one_digit_value_cell(uint8_t digit, uint32_t buffer_pointer)
{
	uint8_t digit_2 = 0;

	digit_2 = digit;
	write_digit_cell(digit_2, buffer_pointer);
}

/* Writes one hex digit as a text cell at the buffer, attribute zero and the digit as tile code (letters
   A to F moved up by seven to reach the letter tiles), and advances the buffer pointer. */
uint32_t write_digit_cell(uint16_t digit, uint32_t buffer_pointer)
{
	digit &= 0xFu;
	if (digit > 9u)
		digit += 7u;
	mem_write8(buffer_pointer, 0u);
	buffer_pointer++;
	mem_write8(buffer_pointer, digit);
	buffer_pointer++;
	return buffer_pointer;
}

/* Processes the display list and counts down the 16-bit delay held in subsubstep_timer (high byte) and
   scene_minor_step (low byte); when it runs out moves on to the next scene_subsubstep. */
void advance_display_list_countdown(void)
{
	uint16_t combined_substep_counter = 0;
	uint32_t subsubstep_timer_halfword = 0;

	step_colour_cycles(0u);
	combined_substep_counter = (((uint32_t)subsubstep_timer << 8u) | scene_minor_step);
	subsubstep_timer_halfword = combined_substep_counter - 1u;
	subsubstep_timer = (uint8_t)(subsubstep_timer_halfword >> 8u);
	scene_minor_step = (uint8_t)subsubstep_timer_halfword;
	if (combined_substep_counter == 1u)
		scene_subsubstep++;
}

/* Processes the display list and ramps the scroll: adds the rate steps to the speeds of layers A and B
   and the parallax divisor step to layer B's divisors. Once layer A's speed reaches layer_a_rate_target,
   sets the x_speed of the first three objects to -4 and starts the text sequence from the region's text
   command list (another list when region_variant is set). */
void update_text_scroll_position(void)
{
	uint32_t text_command = 0;

	step_colour_cycles(0u);
	layer_a_speed_x += (uint32_t)layer_a_rate_step << 8;
	layer_b_speed_x += (uint32_t)layer_b_rate_step << 8;
	b_parallax_divisor_one += parallax_divisor_step;
	b_parallax_divisor_two += parallax_divisor_step;
	if ((int16_t)(uint16_t)(layer_a_speed_x >> 16u) < (int16_t)layer_a_rate_target)
		return;
	OBJECT(SPRITE_RAM)->x_speed = -4;
	OBJECT(SPRITE_RAM + 0x80u)->x_speed = -4;
	OBJECT(SPRITE_RAM + 0x100u)->x_speed = -4;
	text_command = text_command_list_default_ADDRESS;
	if (region_variant != 0u)
		text_command = text_command_list_region_variant_ADDRESS;
	start_text_display(text_command);
}

/* Processes the display list and waits out substep_timer; then draws the text record featured_object
   points at with draw_text_record, decodes the first palette fade list to start the fade and moves on to
   the next scene_subsubstep. */
void advance_wave_text_display(void)
{
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, text_data = 0;
	uint8_t substep_timer_snapshot = 0;

	step_colour_cycles(0u);
	substep_timer_snapshot = substep_timer;
	substep_timer = substep_timer_snapshot - 1u;
	if (substep_timer_snapshot == 1u)
	{
		text_data = TEXT_COMMAND_RECORD(featured_object)->text_data;
		draw_text_record(text_data);
		entry_list = fade_06f294_ADDRESS;
		start_palette_fade(entry_list, &ignored, &ignored_2, &ignored_3, &ignored_4);
		scene_subsubstep++;
	}
}

/* Processes the display list and runs the palette fade step; once the fade is finished sets
   boss_helper_count to 1 (which lets a button press skip the scene), loads substep_timer with the text's
   display time from the record and moves on to the next scene_subsubstep. */
void wait_for_text_palette_fade(void)
{
	uint32_t update_complete = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	step_colour_cycles(0u);
	step_palette_fade(&ignored, &ignored_2, &ignored_3, &update_complete);
	if (update_complete)
	{
		boss_helper_count = 1u;
		substep_timer = TEXT_COMMAND_RECORD(featured_object)->display_time;
		scene_subsubstep++;
	}
}

/* Draws a text record: for each group reads the tile RAM address and attribute byte and writes one cell
   per character (the attribute and the character code less 30 hex), with 2F starting the next group and
   3F ending the record. */
void draw_text_record(uint32_t source_table)
{
	uint8_t attribute_byte = 0, encoded_char = 0;
	uint32_t dest_write_ptr = 0;

	for (;;)
	{
		dest_write_ptr = mem_read32(source_table);
		source_table += 4u;
		attribute_byte = mem_read8(source_table);
		source_table++;
		for (;;)
		{
			encoded_char = mem_read8(source_table);
			source_table++;
			if (encoded_char == 0x3Fu)
				return;
			if (encoded_char == 0x2Fu)
				break;
			mem_write8(dest_write_ptr, attribute_byte);
			dest_write_ptr++;
			mem_write8(dest_write_ptr, encoded_char - 0x30u);
			dest_write_ptr++;
		}
	}
}

/* Erases a text record: for each group reads the tile RAM address and attribute byte and writes a blank
   cell for every character, with 2F starting the next group and 3F ending the record. */
void erase_text_record(uint32_t source_data)
{
	uint8_t attribute_byte = 0, char_byte = 0;
	uint32_t dest_buffer = 0;

	for (;;)
	{
		dest_buffer = mem_read32(source_data);
		source_data += 4u;
		attribute_byte = mem_read8(source_data);
		source_data++;
		for (;;)
		{
			char_byte = mem_read8(source_data);
			source_data++;
			if (char_byte == 0x3Fu)
				return;
			if (char_byte == 0x2Fu)
				break;
			mem_write8(dest_buffer, attribute_byte);
			dest_buffer++;
			mem_write8(dest_buffer, 0x10u);
			dest_buffer++;
		}
	}
}

/* Processes the display list and waits out substep_timer; then decodes the second palette fade list to
   start that fade and moves on to the next scene_subsubstep. */
void advance_wave_palette_display(void)
{
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t wave_display_counter = 0;

	step_colour_cycles(0u);
	wave_display_counter = substep_timer;
	substep_timer = wave_display_counter - 1u;
	if (wave_display_counter == 1u)
	{
		entry_list = fade_06f2aa_ADDRESS;
		start_palette_fade(entry_list, &ignored, &ignored_2, &ignored_3, &ignored_4);
		scene_subsubstep++;
	}
}

/* Processes the display list and runs the palette fade step; once it is finished erases the text record
   featured_object points at with erase_text_record and starts the next text command that follows the
   record with start_text_display. */
void erase_text_and_start_next(void)
{
	uint32_t update_complete = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, text_data = 0, text_record_pointer = 0;

	step_colour_cycles(0u);
	step_palette_fade(&ignored, &ignored_2, &ignored_3, &update_complete);
	if (update_complete == 0u)
		return;
	text_record_pointer = featured_object;
	text_data = TEXT_RECORD(text_record_pointer)->text_data;
	text_record_pointer += 6u;
	erase_text_record(text_data);
	start_text_display(text_record_pointer);
}

/* Reads the next text command word: the end marker moves to the next scene_subsubstep with substep_timer
   at 48 frames; otherwise substep_timer gets the delay before the text, featured_object points at the
   text record after the word and scene_subsubstep goes to step 15, which draws it. */
void start_text_display(uint32_t text_command)
{
	uint16_t text_command_word = 0;

	text_command_word = (uint16_t)(TEXT_RECORD(text_command)->text_data >> 16u);
	text_command += 2u;
	if (text_command_word == 0xFFFFu)
	{
		scene_subsubstep++;
		substep_timer = 0x30u;
		return;
	}
	substep_timer = text_command_word;
	featured_object = text_command;
	scene_subsubstep = 0xFu;
}

/* Processes the display list and waits out substep_timer; then removes the colour cycle entries from the
   palette lookup table, increments boss_encounter_state, plays wave sound 0 and moves on to the next
   scene_subsubstep. */
void advance_wave_fade_display(void)
{
	uint16_t sound_number = 0;
	uint32_t entry_list = 0;
	uint8_t substep_remaining = 0;

	step_colour_cycles(0u);
	substep_remaining = substep_timer;
	substep_timer = substep_remaining - 1u;
	if (substep_remaining != 1u)
		return;
	entry_list = wave_fade_colour_cycles_ADDRESS;
	stop_colour_cycles(entry_list);
	boss_encounter_state++;
	sound_number = 0u;
	queue_screen_fill_job(sound_number);
	scene_subsubstep++;
}

/* Once screen_building is clear: sets the y_speed of three objects with set_three_objects_y_speed, sets
   all scroll speeds, builds the palette lookup table from the colour cycle list, sets substep_timer to
   50 and moves on to the next scene_subsubstep. */
void init_wave_display(void)
{
	uint32_t display_base = 0, entry_list = 0;

	if (screen_building == 0u)
	{
		display_base = SPRITE_RAM + 0x180u;
		set_three_objects_y_speed(display_base);
		scale_four_objects_by_height();
		entry_list = wave_display_colour_cycles_ADDRESS;
		start_colour_cycles(entry_list);
		substep_timer = 0x32u;
		scene_subsubstep++;
	}
}

/* Sets the y_speed of three consecutive objects starting at display_base to a fixed value. */
void set_three_objects_y_speed(uint32_t display_base)
{
	uint16_t count = 0, y_speed = 0;
	uint16_t objects_left = 0;

	y_speed = 0xD0u;
	count = 2u;
	do
	{
		OBJECT(display_base)->y_speed = y_speed;
		display_base += 0x80u;
		objects_left = count - 1u;
		count = objects_left;
	} while (objects_left != 0xFFFFu);
}
