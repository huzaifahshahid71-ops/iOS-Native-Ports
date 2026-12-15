/**
 *    Name:        video/scores.c
 *    Description: the scores and numbers: BCD digits, score entries and the players' scoreboards
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Job command: draws the game text numbered by the argument from game_texts onto the tile layer, one
   tile per character in digit_colour, each segment at its own position; a number with bit 7 set blanks
   that same text instead. Returns the pointer past the text. */
uint32_t draw_game_text(uint16_t text_number)
{
	uint8_t character_code = 0, digit_colour_byte = 0, text_colour = 0;
	uint32_t text_entry_pointer = 0, tile_buffer_cursor = 0;

	text_number = (uint16_t)(text_number << 2);
	if ((text_number & 0x200u) != 0u)
	{
		text_entry_pointer = TABLE32(game_texts, text_number & 0x1FFu);
		digit_colour_byte = digit_colour;
		for (;;)
		{
			tile_buffer_cursor = mem_read32(text_entry_pointer);
			text_entry_pointer += 4u;
			for (;;)
			{
				character_code = mem_read8(text_entry_pointer);
				text_entry_pointer++;
				if (character_code == 0x3Fu)
				{
					tile_ram_cursor = tile_buffer_cursor;
					fetch_x_offset_0_7 = character_code;
					return text_entry_pointer;
				}
				if (character_code == 0x2Fu)
					break;
				mem_write8(tile_buffer_cursor, digit_colour_byte);
				tile_buffer_cursor++;
				mem_write8(tile_buffer_cursor, 0x10u);
				tile_buffer_cursor++;
			}
		}
	}
	text_entry_pointer = TABLE32(game_texts, text_number);
	text_colour = digit_colour;
	for (;;)
	{
		tile_buffer_cursor = mem_read32(text_entry_pointer);
		text_entry_pointer += 4u;
		for (;;)
		{
			character_code = mem_read8(text_entry_pointer);
			text_entry_pointer++;
			if (character_code == 0x3Fu)
			{
				tile_ram_cursor = tile_buffer_cursor;
				fetch_x_offset_0_7 = character_code;
				return text_entry_pointer;
			}
			if (character_code == 0x2Fu)
				break;
			if (character_code == 0x5Bu)
			{
				mem_write8(tile_buffer_cursor, text_colour | 1u);
				tile_buffer_cursor++;
				mem_write8(tile_buffer_cursor, 0xEDu);
				tile_buffer_cursor++;
				continue;
			}
			mem_write8(tile_buffer_cursor, text_colour);
			tile_buffer_cursor++;
			mem_write8(tile_buffer_cursor, character_code - 0x30u);
			tile_buffer_cursor++;
		}
	}
	unreachable();
}

/* Job command: sets digit_colour, the colour attribute that game texts and score digits are drawn with
   on the tile layer. */
void set_score_digit_palette(uint8_t palette_value)
{
	digit_colour = palette_value;
}

/* Job command: sets digit_fill, the attribute byte that the number drawing puts on every tile cell it
   writes. */
void set_digit_fill(uint8_t value)
{
	digit_fill = value;
}

/* Awards points to the players picked by the flag bits (one bit per player in the high nibble, the low
   nibble choosing the points amount) while a game is on, adding to each player's score and redrawing it. */
void update_bonus_score_display(uint8_t score_flags, uint32_t *p_slot_count, uint32_t *p_next_slot, uint32_t *p_font_table, uint32_t *p_tile_output, uint32_t *p_record_table)
{
	uint8_t slot_count = (uint8_t)*p_slot_count;
	uint16_t score_slot = 0, score_slot_number = 0, second_score_slot_number = 0;
	uint32_t ignored = 0;

	if (game_on != 0u)
	{
		slot_count = score_flags;
		score_slot = 0u;
		if ((slot_count & 0x10u) != 0u)
		{
			probe_tile_kind_0_15 = score_slot;
			add_score_to_display(slot_count, &ignored, p_font_table, p_tile_output, p_record_table);
		}
		score_slot_number = 1u;
		if ((slot_count & 0x20u) != 0u)
		{
			probe_tile_kind_0_15 = score_slot_number;
			add_score_to_display(slot_count, &ignored, p_font_table, p_tile_output, p_record_table);
		}
		second_score_slot_number = 2u;
		if ((slot_count & 0x40u) != 0u)
		{
			probe_tile_kind_0_15 = second_score_slot_number;
			add_score_to_display(slot_count, &ignored, p_font_table, p_tile_output, p_record_table);
		}
		*p_next_slot = 3u;
		probe_tile_kind_0_15 = 3u;
		if ((slot_count & 0x80u) != 0u)
			add_score_to_display(slot_count, p_next_slot, p_font_table, p_tile_output, p_record_table);
	}
	*p_slot_count = (*p_slot_count & 0xFFFFFF00u) | slot_count;
}

/* Adds the points amount chosen by the low nibble of the flags, from a table of BCD amounts, to the
   score of the player in the slot, capping it at its maximum; raises top_score when the new score beats
   it, then redraws that player's score. */
void add_score_to_display(uint8_t score_flags, uint32_t *p_slot_index, uint32_t *p_font_table, uint32_t *p_tile_output, uint32_t *p_record_table)
{
	uint32_t extend = 0;
	uint16_t points_table_index = 0;
	uint32_t accumulated_score_total = 0, player_score_pointer = 0, points_amount_pointer = 0;
	uint8_t least_significant_score_digit = 0, least_significant_display_digit = 0, least_significant_display_sum = 0, second_least_significant_score_digit = 0, second_least_significant_display_digit = 0, second_least_significant_display_sum = 0, third_least_significant_score_digit = 0, third_least_significant_display_digit = 0, third_least_significant_display_sum = 0;
	uint16_t points_nibble = 0;

	points_nibble = score_flags & 0xFu;
	points_table_index = points_nibble;
	if (points_nibble == 0u)
		return;
	extend = 0u;
	points_amount_pointer = score_points_bcd_amounts[points_table_index & 0x3FFFu] - 1u;
	least_significant_score_digit = mem_read8(points_amount_pointer);
	player_score_pointer = TABLE32(player_score_display_addresses, (uint32_t)(int16_t)(probe_tile_kind_0_15 << 2)) + 3u;
	least_significant_display_digit = mem_read8(player_score_pointer);
	least_significant_display_sum = m68k_abcd(least_significant_display_digit, least_significant_score_digit, extend);
	extend = m68k_abcd_cy(least_significant_display_digit, least_significant_score_digit, extend);
	mem_write8(player_score_pointer, least_significant_display_sum);
	points_amount_pointer--;
	second_least_significant_score_digit = mem_read8(points_amount_pointer);
	player_score_pointer--;
	second_least_significant_display_digit = mem_read8(player_score_pointer);
	second_least_significant_display_sum = m68k_abcd(second_least_significant_display_digit, second_least_significant_score_digit, extend);
	extend = m68k_abcd_cy(second_least_significant_display_digit, second_least_significant_score_digit, extend);
	mem_write8(player_score_pointer, second_least_significant_display_sum);
	points_amount_pointer--;
	third_least_significant_score_digit = mem_read8(points_amount_pointer);
	player_score_pointer--;
	third_least_significant_display_digit = mem_read8(player_score_pointer);
	third_least_significant_display_sum = m68k_abcd(third_least_significant_display_digit, third_least_significant_score_digit, extend);
	extend = m68k_abcd_cy(third_least_significant_display_digit, third_least_significant_score_digit, extend);
	mem_write8(player_score_pointer, third_least_significant_display_sum);
	player_score_pointer--;
	mem_write8(player_score_pointer, m68k_abcd(mem_read8(player_score_pointer), mem_read8(points_amount_pointer - 1u), extend));
	if (mem_read8(player_score_pointer) >= 0x10u)
		mem_write32(player_score_pointer, 0x9999990u);
	accumulated_score_total = mem_read32(player_score_pointer);
	*p_record_table = top_score_ADDRESS;
	if (accumulated_score_total <= top_score)
	{
		*p_slot_index = probe_tile_kind_0_15 & 0xFFu;
		draw_score_entry(p_slot_index, p_font_table, p_tile_output, p_record_table);
		return;
	}
	top_score = accumulated_score_total;
	*p_slot_index = probe_tile_kind_0_15 & 0xFFu;
	draw_score_entry(p_slot_index, p_font_table, p_tile_output, p_record_table);
}

/* Dispatches to the correct score-entry drawing routine based on the slot index to render a single
   player's score on screen. */
void draw_score_entry(uint32_t *p_slot_index, uint32_t *p_font_table, uint32_t *p_tile_output, uint32_t *p_record_table)
{
	fetch_x_offset_16_31 = 0u;
	switch ((uint8_t)*p_slot_index)
	{
	case 0:
		draw_first_player_score(p_slot_index, p_font_table, p_tile_output, p_record_table);
		return;
	case 1:
		draw_second_player_score(p_slot_index, p_font_table, p_tile_output, p_record_table);
		return;
	case 2:
		draw_third_player_score(p_slot_index, p_font_table, p_tile_output, p_record_table);
		return;
	case 3:
		draw_fourth_player_score(p_slot_index, p_font_table, p_tile_output, p_record_table);
		return;
	}
}

/* Draws player 1's score (p1_score) at its place on the tile layer. */
void draw_first_player_score(uint32_t *p_glyph_count, uint32_t *p_font_table, uint32_t *p_output_slot, uint32_t *p_record)
{
	uint32_t vram_position = 0;

	*p_record = p1_score_ADDRESS;
	vram_position = TILE_RAM + 0x19Eu;
	tile_ram_cursor = TILE_RAM + 0x19Eu;
	draw_score_digits_with_glyphs(vram_position, *p_record, p_glyph_count, p_font_table, p_output_slot);
}

/* Draws player 2's score (p2_score) at its place on the tile layer. */
void draw_second_player_score(uint32_t *p_glyph_count, uint32_t *p_font_table, uint32_t *p_output_slot, uint32_t *p_record)
{
	uint32_t vram_position = 0;

	*p_record = p2_score_ADDRESS;
	vram_position = TILE_RAM + 0x1B0u;
	tile_ram_cursor = TILE_RAM + 0x1B0u;
	draw_score_digits_with_glyphs(vram_position, *p_record, p_glyph_count, p_font_table, p_output_slot);
}

/* Draws player 3's score (p3_score) at its place on the tile layer. */
void draw_third_player_score(uint32_t *p_glyph_count, uint32_t *p_font_table, uint32_t *p_output_slot, uint32_t *p_score_record)
{
	uint32_t vram_position = 0;

	*p_score_record = p3_score_ADDRESS;
	vram_position = TILE_RAM + 0x1C2u;
	tile_ram_cursor = TILE_RAM + 0x1C2u;
	draw_score_digits_with_glyphs(vram_position, *p_score_record, p_glyph_count, p_font_table, p_output_slot);
}

/* Draws player 4's score (p4_score) at its place on the tile layer. */
void draw_fourth_player_score(uint32_t *p_glyph_count, uint32_t *p_font_table, uint32_t *p_output_slot, uint32_t *p_score_record)
{
	uint32_t vram_position = 0;

	*p_score_record = p4_score_ADDRESS;
	vram_position = TILE_RAM + 0x1D4u;
	tile_ram_cursor = TILE_RAM + 0x1D4u;
	draw_score_digits_with_glyphs(vram_position, *p_score_record, p_glyph_count, p_font_table, p_output_slot);
}

/* Unused: Draws the top score (top_score) at its place at the top of the tile layer. */
void draw_top_score_at_its_tile_position(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0, vram_position = 0;

	record = top_score_ADDRESS;
	vram_position = TILE_RAM + 0x1B8u;
	tile_ram_cursor = TILE_RAM + 0x1B8u;
	draw_score_digits_with_glyphs(vram_position, record, &ignored, &ignored_2, &ignored_3);
}

/* Writes a packed BCD score record into a text buffer as digit cells, blanking the leading zeros but
   always writing the last digit, then appends the end marker. */
void draw_record_digits_with_blanks(uint32_t buffer, uint32_t record)
{
	uint8_t digit = 0;

	buffer += 2u;
	if ((mem_read8(record) & 0xFu) != 0u)
	{
		write_five_score_digits(buffer, record);
		return;
	}
	buffer = write_blank_digit_pair(buffer);
	if (mem_read8(record + 1u) >> 4 != 0u)
	{
		write_four_score_digits(buffer, record);
		return;
	}
	buffer = write_blank_digit_pair(buffer);
	if ((mem_read8(record + 1u) & 0xFu) != 0u)
	{
		write_three_score_digits(buffer, record);
		return;
	}
	buffer = write_blank_digit_pair(buffer);
	if (mem_read8(record + 2u) >> 4 != 0u)
	{
		write_last_two_score_digits(buffer, record);
		return;
	}
	buffer = write_blank_digit_pair(buffer);
	if ((mem_read8(record + 2u) & 0xFu) != 0u)
	{
		digit = mem_read8(record + 2u) & 0xFu;
		buffer = write_score_digit_pair(digit, buffer);
	}
	else
		buffer = write_blank_digit_pair(buffer);
	mem_write8(buffer, 1u);
	mem_write8(buffer + 1u, 0x7Fu);
}

/* Unused: Writes the high nibble of the record's first byte as a digit cell, then the five digits that
   follow it. */
void write_record_digits_as_pairs_into_buffer_with_end_marker(uint32_t buffer, uint32_t record)
{
	uint8_t digit = 0;

	digit = mem_read8(record) >> 4;
	buffer = write_score_digit_pair(digit, buffer);
	write_five_score_digits(buffer, record);
}

/* Writes the low nibble of the record's first byte as a digit cell, then the remaining digits with
   write_four_score_digits. */
void write_five_score_digits(uint32_t buffer, uint32_t record)
{
	uint8_t digit = 0;

	digit = mem_read8(record) & 0xFu;
	buffer = write_score_digit_pair(digit, buffer);
	write_four_score_digits(buffer, record);
}

/* Writes the high nibble of the record's second byte as a digit cell, then the remaining digits with
   write_three_score_digits. */
void write_four_score_digits(uint32_t buffer, uint32_t source)
{
	uint8_t digit = 0;

	digit = mem_read8(source + 1u) >> 4;
	buffer = write_score_digit_pair(digit, buffer);
	write_three_score_digits(buffer, source);
}

/* Writes the low nibble of the record's second byte as a digit cell, then the last two digits with
   write_last_two_score_digits. */
void write_three_score_digits(uint32_t buffer, uint32_t source)
{
	uint8_t digit = 0;

	digit = mem_read8(source + 1u) & 0xFu;
	buffer = write_score_digit_pair(digit, buffer);
	write_last_two_score_digits(buffer, source);
}

/* Writes the two digits of the record's third byte as digit cells, then appends the end marker. */
void write_last_two_score_digits(uint32_t buffer, uint32_t source)
{
	uint8_t digit = 0;

	digit = mem_read8(source + 2u) >> 4;
	buffer = write_score_digit_pair(digit, buffer);
	digit = mem_read8(source + 2u) & 0xFu;
	buffer = write_score_digit_pair(digit, buffer);
	mem_write8(buffer, 1u);
	mem_write8(buffer + 1u, 0x7Fu);
}

/* Writes a single blank digit pair (value sixteen) into the buffer and returns the advanced buffer
   pointer. */
uint32_t write_blank_digit_pair(uint32_t buffer)
{
	uint8_t digit = 0;

	digit = 0x10u;
	return write_score_digit_pair(digit, buffer);
}

/* Writes one digit cell, a zero attribute byte followed by the digit value, into the buffer and returns
   the advanced pointer. */
uint32_t write_score_digit_pair(uint8_t digit, uint32_t buffer)
{
	mem_write8(buffer, 0u);
	buffer++;
	mem_write8(buffer, digit);
	buffer++;
	return buffer;
}

/* Draws a seven-digit packed BCD score record on the tile layer: every leading zero becomes a blank
   glyph, then one fixed glyph is drawn and the digits from the first nonzero one onward are drawn as
   glyphs, the last digit always. */
void draw_score_digits_with_glyphs(uint32_t vram_position, uint32_t record, uint32_t *p_glyph_count, uint32_t *p_font_table, uint32_t *p_output_slot)
{
	uint8_t index = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if ((mem_read8(record) & 0xFu) != 0u)
	{
		vram_position = draw_single_glyph(vram_position);
		draw_seven_glyph_digits(vram_position, record, p_font_table, p_output_slot);
		return;
	}
	if (mem_read8(record + 1u) >> 4 != 0u)
	{
		vram_position = draw_single_glyph(vram_position);
		draw_six_glyph_digits(vram_position, record, p_font_table, p_output_slot);
		return;
	}
	draw_priority_glyph(p_glyph_count, &vram_position);
	if ((mem_read8(record + 1u) & 0xFu) != 0u)
	{
		vram_position = draw_single_glyph(vram_position);
		draw_five_glyph_digits(vram_position, record, p_font_table, p_output_slot);
		return;
	}
	draw_priority_glyph(p_glyph_count, &vram_position);
	if (mem_read8(record + 2u) >> 4 != 0u)
	{
		vram_position = draw_single_glyph(vram_position);
		draw_four_glyph_digits(vram_position, record, p_font_table, p_output_slot);
		return;
	}
	draw_priority_glyph(p_glyph_count, &vram_position);
	if ((mem_read8(record + 2u) & 0xFu) != 0u)
	{
		vram_position = draw_single_glyph(vram_position);
		draw_three_glyph_digits(vram_position, record, p_font_table, p_output_slot);
		return;
	}
	draw_priority_glyph(p_glyph_count, &vram_position);
	if (mem_read8(record + 3u) >> 4 != 0u)
	{
		vram_position = draw_single_glyph(vram_position);
		index = mem_read8(record + 3u) >> 4;
		draw_glyph_with_slot(index, &ignored, &vram_position, &ignored_2);
	}
	else
	{
		draw_priority_glyph(p_glyph_count, &vram_position);
		vram_position = draw_single_glyph(vram_position);
	}
	index = mem_read8(record + 3u) & 0xFu;
	draw_glyph_with_slot(index, p_font_table, &vram_position, p_output_slot);
}

/* Unused: Draws the fixed glyph, the high nibble of the record's first byte as a glyph, then the rest of
   the score with draw_seven_glyph_digits. */
void draw_record_digits_each_preceded_by_a_glyph(uint32_t vram_position, uint32_t record)
{
	uint8_t index = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	vram_position = draw_single_glyph(vram_position);
	index = mem_read8(record) >> 4;
	draw_glyph_with_slot(index, &ignored, &vram_position, &ignored_2);
	draw_seven_glyph_digits(vram_position, record, &ignored, &ignored_2);
}

/* Draws the low nibble of the record's first byte as a glyph, then the other six digits with
   draw_six_glyph_digits. */
void draw_seven_glyph_digits(uint32_t vram_position, uint32_t record, uint32_t *p_font_table, uint32_t *p_output_slot)
{
	uint8_t index = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	index = mem_read8(record) & 0xFu;
	draw_glyph_with_slot(index, &ignored, &vram_position, &ignored_2);
	draw_six_glyph_digits(vram_position, record, p_font_table, p_output_slot);
}

/* Draws the high nibble of the record's second byte as a glyph, then the remaining five digits with
   draw_five_glyph_digits. */
void draw_six_glyph_digits(uint32_t vram_position, uint32_t record, uint32_t *p_font_table, uint32_t *p_output_slot)
{
	uint8_t index = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	index = mem_read8(record + 1u) >> 4;
	draw_glyph_with_slot(index, &ignored, &vram_position, &ignored_2);
	draw_five_glyph_digits(vram_position, record, p_font_table, p_output_slot);
}

/* Draws the low nibble of the record's second byte as a glyph, then the remaining four digits with
   draw_four_glyph_digits. */
void draw_five_glyph_digits(uint32_t vram_position, uint32_t record, uint32_t *p_font_table, uint32_t *p_output_slot)
{
	uint8_t index = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	index = mem_read8(record + 1u) & 0xFu;
	draw_glyph_with_slot(index, &ignored, &vram_position, &ignored_2);
	draw_four_glyph_digits(vram_position, record, p_font_table, p_output_slot);
}

/* Draws the high nibble of the record's third byte as a glyph, then the last three digits with
   draw_three_glyph_digits. */
void draw_four_glyph_digits(uint32_t vram_position, uint32_t record, uint32_t *p_font_table, uint32_t *p_output_slot)
{
	uint8_t index = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	index = mem_read8(record + 2u) >> 4;
	draw_glyph_with_slot(index, &ignored, &vram_position, &ignored_2);
	draw_three_glyph_digits(vram_position, record, p_font_table, p_output_slot);
}

/* Draws the last three digits of the record (the low nibble of its third byte and its whole fourth byte)
   as glyphs, passing the output pointers through to the last one. */
void draw_three_glyph_digits(uint32_t vram_base, uint32_t digit_data, uint32_t *p_output_slot, uint32_t *p_font_table)
{
	uint8_t index = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	index = mem_read8(digit_data + 2u) & 0xFu;
	draw_glyph_with_slot(index, &ignored, &vram_base, &ignored_2);
	index = mem_read8(digit_data + 3u) >> 4;
	draw_glyph_with_slot(index, &ignored, &vram_base, &ignored_2);
	index = mem_read8(digit_data + 3u) & 0xFu;
	draw_glyph_with_slot(index, p_output_slot, &vram_base, p_font_table);
}

/* Draws the one fixed glyph that comes before a score's first digit at the tile position, using the
   first font table, and returns the advanced position. */
uint32_t draw_single_glyph(uint32_t vram_base)
{
	uint8_t fixed_glyph = 0, glyph_column_offset = 0, glyph_row_offset = 0;
	uint16_t font_slot = 0;
	uint32_t data_table = 0;

	fixed_glyph = 0x2Eu;
	glyph_row_offset = 0u;
	glyph_column_offset = 0u;
	font_slot = 0u;
	data_table = font_table_0090e4[font_slot / 4u];
	probe_tile_kind_0_15 = (uint8_t)(glyph_row_offset << 5);
	return draw_font_glyph(font_slot, fixed_glyph, vram_base, data_table);
}

/* Draws the glyph given by index at the tile position using the first font table, advances the position,
   and returns the font table and a zero through the pointers. */
void draw_glyph_with_slot(uint8_t index, uint32_t *p_slot, uint32_t *p_vram_base, uint32_t *p_font_table)
{
	uint8_t glyph_row = 0, tile_line = 0;

	glyph_row = 0u;
	tile_line = 0u;
	*p_slot = 0u;
	*p_slot = (uint16_t)(*p_slot << 2);
	*p_font_table = font_table_0090e4[*p_slot / 4u];
	probe_tile_kind_0_15 = (uint8_t)(glyph_row << 5);
	ground_distance_0_7 = *p_slot;
	*p_vram_base = draw_font_glyph(*p_slot, index, *p_vram_base, *p_font_table);
}

/* Draws one blank glyph at the tile position using the first font table and advances the position; used
   for the leading zeros of a score. */
void draw_priority_glyph(uint32_t *p_count, uint32_t *p_vram_base)
{
	uint8_t blank_glyph = 0, glyph_index = 0;
	uint16_t font_slot = 0;
	uint32_t data_table = 0;

	glyph_index = 0u;
	blank_glyph = 0x10u;
	*p_count = 0u;
	font_slot = 0u;
	data_table = font_table_0090e4[font_slot / 4u];
	probe_tile_kind_0_15 = (uint8_t)(*p_count << 5);
	*p_vram_base = draw_font_glyph(font_slot, blank_glyph, *p_vram_base, data_table);
}

/* Job command: clears the scores of the players whose bits (0 to 3) are set in the argument, and the top
   score when bit 4 is set. */
void reset_scores(uint8_t flags)
{
	if ((flags & 1u) != 0u)
		PLAYER_RECORD(PLAYER_RECORD_ADDRESS(0))->score = 0u;
	if ((flags & 2u) != 0u)
		PLAYER_RECORD(PLAYER_RECORD_ADDRESS(1))->score = 0u;
	if ((flags & 4u) != 0u)
		PLAYER_RECORD(PLAYER_RECORD_ADDRESS(2))->score = 0u;
	if ((flags & 8u) != 0u)
		PLAYER_RECORD(PLAYER_RECORD_ADDRESS(3))->score = 0u;
	if ((flags & 0x10u) != 0u)
		top_score = 0u;
}

/* Job command: draws the scoreboard frame, four rows copied from word maps, then the scores of the
   players playing, or of all four players when bit 0 of the argument is set. */
void draw_scoreboard_entries(uint8_t player_flags, uint32_t *p_output_slot, uint32_t *p_score_record)
{
	uint8_t active_player_mask = 0;
	uint32_t buffer = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, source_ptr = 0;

	if ((player_flags & 1u) == 0u)
	{
		active_player_mask = players_playing;
		probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | active_player_mask;
	}
	else
	{
		active_player_mask = 0xFu;
		probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | 0xFu;
	}
	source_ptr = word_map_008a28_ADDRESS;
	buffer = TILE_RAM + 0x11Cu;
	tile_ram_cursor = TILE_RAM + 0x11Cu;
	write_score_display_pairs(buffer, &source_ptr, &ignored);
	source_ptr = word_map_008a64_ADDRESS;
	buffer = TILE_RAM + 0x12Eu;
	tile_ram_cursor = TILE_RAM + 0x12Eu;
	write_score_display_pairs(buffer, &source_ptr, &ignored);
	source_ptr = word_map_008aa0_ADDRESS;
	buffer = TILE_RAM + 0x140u;
	tile_ram_cursor = TILE_RAM + 0x140u;
	write_score_display_pairs(buffer, &source_ptr, &ignored);
	*p_output_slot = word_map_008adc_ADDRESS;
	buffer = TILE_RAM + 0x152u;
	tile_ram_cursor = TILE_RAM + 0x152u;
	write_score_display_pairs(buffer, p_output_slot, p_score_record);
	if ((active_player_mask & 1u) != 0u)
		draw_first_player_score(&ignored_2, &ignored_3, p_output_slot, p_score_record);
	if ((probe_tile_kind_0_15 & 2u) != 0u)
		draw_second_player_score(&ignored_2, &ignored_3, p_output_slot, p_score_record);
	if ((probe_tile_kind_0_15 & 4u) != 0u)
		draw_third_player_score(&ignored_2, &ignored_3, p_output_slot, p_score_record);
	if ((probe_tile_kind_0_15 & 8u) != 0u)
		draw_fourth_player_score(&ignored_2, &ignored_3, p_output_slot, p_score_record);
}

/* Copies attribute and tile byte pairs from a word map into the tile layer cells at the cursor; a pair
   whose tile byte is the row marker starts the next row, 128 bytes down, and the end marker stops the
   copy. */
void write_score_display_pairs(uint32_t buffer, uint32_t *p_source_ptr, uint32_t *p_dest_ptr)
{
	uint8_t cell_attribute = 0, cell_tile = 0;
	uint32_t tile_address = 0;

	buffer = LINKED(buffer, tile_ram_cursor & 0xFFFFu);
	*p_dest_ptr = buffer;
	for (;;)
	{
		cell_attribute = mem_read8(*p_source_ptr);
		(*p_source_ptr)++;
		cell_tile = mem_read8(*p_source_ptr);
		(*p_source_ptr)++;
		if (cell_tile != 0xFEu)
		{
			if (cell_tile == 0xFFu)
				break;
			buffer = LINKED(buffer, tile_ram_cursor & 0xFFFFu);
			mem_write8(buffer, cell_attribute);
			buffer++;
			tile_address = buffer;
			buffer++;
			tile_ram_cursor = buffer;
			mem_write8(tile_address, cell_tile);
			continue;
		}
		*p_dest_ptr += 0x80u;
		buffer = *p_dest_ptr;
		tile_ram_cursor = buffer;
	}
	fetch_x_offset_0_7 = cell_attribute;
}

/* Converts a 16-bit binary value into six decimal digits, one per byte, in a buffer on the stack for
   write_digits_to_vram to read, by adding up the BCD form of the power of two for each set bit. */
void convert_value_to_decimal_digits(uint16_t value, uint32_t *p_bcd_result, uint32_t *p_hex_result)
{
	uint32_t extend = 0;
	uint8_t packed_digit_pair = 0;
	uint16_t count = 0, hex_word = 0, last_bcd_word = 0;
	uint32_t bcd_accumulator = 0, constant_table_cursor = 0, digit_output_pointer = 0, unpacked_digit_cursor = 0;
	uint8_t constant_byte = 0, bcd_byte = 0, bcd_sum = 0;
	uint16_t value_before_shift = 0, inner_remaining = 0, output_remaining = 0;

	bcd_accumulator = memory_sp - 8u;
	mem_write16(bcd_accumulator - 8u, 0u);
	mem_write16(bcd_accumulator - 0xAu, 0u);
	hex_word = 0u;
	fetch_x_offset_16_31 = 0u;
	do
	{
		value_before_shift = value;
		value = value_before_shift >> 1;
		if (value_before_shift & 1u)
		{
			digit_output_pointer = bcd_accumulator - 7u;
			constant_table_cursor = 0x8BC1u + (int16_t)((hex_word << 1) + hex_word);
			count = 2u;
			extend = 0u;
			do
			{
				constant_table_cursor--;
				constant_byte = BCD_POWER_DIGIT(constant_table_cursor);
				digit_output_pointer--;
				bcd_byte = mem_read8(digit_output_pointer);
				bcd_sum = m68k_abcd(bcd_byte, constant_byte, extend);
				extend = m68k_abcd_cy(bcd_byte, constant_byte, extend);
				mem_write8(digit_output_pointer, bcd_sum);
				inner_remaining = count - 1u;
				count = inner_remaining;
			} while (inner_remaining != 0xFFFFu);
		}
		hex_word++;
	} while (hex_word <= 0xFu);
	unpacked_digit_cursor = bcd_accumulator - 6u;
	*p_bcd_result = bcd_accumulator - 0xAu;
	count = 2u;
	do
	{
		packed_digit_pair = mem_read8(*p_bcd_result);
		mem_write8(unpacked_digit_cursor, packed_digit_pair >> 4);
		unpacked_digit_cursor++;
		mem_write8(unpacked_digit_cursor, packed_digit_pair & 0xFu);
		output_remaining = count - 1u;
		count = output_remaining;
		(*p_bcd_result)++;
		unpacked_digit_cursor++;
	} while (output_remaining != 0xFFFFu);
	last_bcd_word = mem_read16(bcd_accumulator - 6u);
	memory_sp = bcd_accumulator + 4u;
	*p_hex_result = mem_read32(memory_sp);
	mem_write32(memory_sp, mem_read32(bcd_accumulator - 4u));
	memory_sp = memory_sp - 2u;
	mem_write16(memory_sp, last_bcd_word);
}

/* Draws a number of up to six digits at the given tile position: blanks the six cells with digit_fill as
   their attribute, converts the value to decimal digits and writes them left-aligned without leading
   zeros. */
void draw_six_digit_score(uint16_t score_value, uint32_t buffer, uint32_t *p_bcd_result, uint32_t *p_hex_result)
{
	uint8_t cell_attribute = 0;
	uint16_t count = 0;

	memory_sp = memory_sp - 4u;
	convert_value_to_decimal_digits(score_value, p_bcd_result, p_hex_result);
	mem_write8(buffer + 1u, 0x10u);
	mem_write8(buffer + 3u, 0x10u);
	mem_write8(buffer + 5u, 0x10u);
	mem_write8(buffer + 7u, 0x10u);
	mem_write8(buffer + 9u, 0x10u);
	mem_write8(buffer + 0xBu, 0x10u);
	cell_attribute = digit_fill;
	mem_write8(buffer, cell_attribute);
	mem_write8(buffer + 2u, cell_attribute);
	mem_write8(buffer + 4u, cell_attribute);
	mem_write8(buffer + 6u, cell_attribute);
	mem_write8(buffer + 8u, cell_attribute);
	mem_write8(buffer + 0xAu, cell_attribute);
	count = 5u;
	tile_ram_cursor = buffer;
	ground_distance_0_7 = 5u;
	fetch_x_offset_0_7 = cell_attribute;
	memory_sp = memory_sp + 4u;
	write_digits_to_vram(count, cell_attribute, buffer);
}

/* Writes the decimal digits waiting in the buffer on the stack (the count plus one of them) into the
   tile layer at the cursor, each as an attribute byte digit_value and a digit tile; leading zeros are
   skipped, so the number is left-aligned, but the last digit is always written. Returns the new tile
   position. */
uint32_t write_digits_to_vram(uint16_t count, uint8_t digit_value, uint32_t vram_base)
{
	uint8_t current_digit = 0;
	uint32_t buffer_read_pointer = 0;
	uint8_t buffer_digit = 0;
	uint16_t remaining_after_decrement = 0, slot_count_remaining = 0;

	buffer_read_pointer = memory_sp - 4u;
	for (;;)
	{
		buffer_digit = mem_read8(buffer_read_pointer);
		current_digit = buffer_digit;
		if (buffer_digit != 0u)
		{
			do
			{
				vram_base = LINKED(vram_base, tile_ram_cursor & 0xFFFFu);
				mem_write8(vram_base, digit_value);
				mem_write8(vram_base + 1u, mem_read8(buffer_read_pointer));
				vram_base += 2u;
				tile_ram_cursor = vram_base;
				count = (count & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				remaining_after_decrement = count - 1u;
				count = remaining_after_decrement;
				ground_distance_0_7 = count;
				buffer_read_pointer++;
			} while (remaining_after_decrement != 0xFFFFu);
			break;
		}
		buffer_read_pointer++;
		count = (count & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		slot_count_remaining = count - 1u;
		count = slot_count_remaining;
		ground_distance_0_7 = count;
		if (slot_count_remaining == 0xFFFFu)
		{
			vram_base = LINKED(vram_base, tile_ram_cursor & 0xFFFFu);
			mem_write8(vram_base, digit_value);
			mem_write8(vram_base + 1u, current_digit);
			vram_base += 2u;
			tile_ram_cursor = vram_base;
			break;
		}
	}
	stage_script_place = buffer_read_pointer;
	memory_sp = buffer_read_pointer + 4u;
	return vram_base;
}

/* Unused: Draws a two-digit number at the given tile position like draw_six_digit_score does for six:
   blanks two cells, converts the value and writes its digits left-aligned. */
void draw_two_digit_score_value_with_fill_colour(uint16_t score_value, uint32_t buffer)
{
	uint8_t cell_attribute = 0;
	uint16_t count = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	score_value &= 0xFFu;
	memory_sp = memory_sp - 4u;
	convert_value_to_decimal_digits(score_value, &ignored, &ignored_2);
	mem_write8(buffer + 1u, 0x10u);
	mem_write8(buffer + 3u, 0x10u);
	cell_attribute = digit_fill;
	mem_write8(buffer, cell_attribute);
	mem_write8(buffer + 2u, cell_attribute);
	count = 1u;
	tile_ram_cursor = buffer;
	ground_distance_0_7 = 1u;
	memory_sp = memory_sp + 8u;
	write_digits_to_vram(count, cell_attribute, buffer);
}

/* Draws a number of up to three digits at the tile position: blanks three cells whose attribute is the
   given value shifted up, converts the value to decimal digits and writes them left-aligned without
   leading zeros. */
void draw_digit_row_with_priority(uint8_t digit_value, uint16_t bcd_count, uint32_t vram_base, uint32_t *p_output_count, uint32_t *p_bcd_result, uint32_t *p_hex_result)
{
	uint8_t cell_attribute = 0;

	memory_sp = memory_sp - 4u;
	convert_value_to_decimal_digits(bcd_count, p_bcd_result, p_hex_result);
	io_write8(vram_base + 1u, 0x10u);
	io_write8(vram_base + 3u, 0x10u);
	io_write8(vram_base + 5u, 0x10u);
	cell_attribute = (uint8_t)(digit_value << 5);
	io_write8(vram_base, cell_attribute);
	io_write8(vram_base + 2u, cell_attribute);
	io_write8(vram_base + 4u, cell_attribute);
	*p_output_count = 2u;
	tile_ram_cursor = vram_base;
	ground_distance_0_7 = 2u;
	fetch_x_offset_0_7 = cell_attribute;
	memory_sp = memory_sp + 7u;
	write_digits_to_vram(*p_output_count, cell_attribute, vram_base);
}

/* Converts the value to decimal digits and writes up to three of them at the tile position, left-aligned
   without leading zeros, with the given value shifted up as the attribute; the cells are not blanked
   first. The new tile position goes back through the pointer. */
void write_digit_row_without_blanking(uint8_t digit_value, uint16_t bcd_count, uint32_t *p_output_count, uint32_t *p_vram_base, uint32_t *p_bcd_result)
{
	uint8_t digit_value_2 = 0;
	uint32_t ignored = 0;

	memory_sp = memory_sp - 4u;
	convert_value_to_decimal_digits(bcd_count, p_bcd_result, &ignored);
	digit_value_2 = (uint8_t)(digit_value << 5);
	*p_output_count = 2u;
	tile_ram_cursor = *p_vram_base;
	ground_distance_0_7 = 2u;
	memory_sp = memory_sp + 7u;
	*p_vram_base = write_digits_to_vram(*p_output_count, digit_value_2, *p_vram_base);
}

/* Draws a number of up to two digits at the tile position: blanks two cells whose attribute is the given
   value shifted up, converts the value to decimal digits and writes them left-aligned without leading
   zeros. */
uint32_t draw_two_digit_row_with_priority(uint8_t digit_value, uint16_t bcd_count, uint32_t vram_base)
{
	uint8_t cell_attribute = 0;
	uint16_t count = 0;
	uint32_t hex_count = 0, ignored = 0;

	memory_sp = memory_sp - 4u;
	convert_value_to_decimal_digits(bcd_count, &hex_count, &ignored);
	mem_write8(vram_base + 1u, 0x10u);
	mem_write8(vram_base + 3u, 0x10u);
	cell_attribute = (uint8_t)(digit_value << 5);
	mem_write8(vram_base, cell_attribute);
	mem_write8(vram_base + 2u, cell_attribute);
	count = 1u;
	tile_ram_cursor = vram_base;
	ground_distance_0_7 = 1u;
	memory_sp = memory_sp + 8u;
	write_digits_to_vram(count, cell_attribute, vram_base);
	return hex_count;
}

/* Draws the rest of a multi-record font string: each record gives a tile RAM position and an attribute
   byte, then characters (each less the digit zero character) drawn one by one with draw_font_glyph in
   the font the caller chose; a slash character starts the next record and a question mark ends the
   string, handing back the final position and stream pointer. */
void draw_font_string_records(uint32_t data_table, uint32_t *p_vram_position, uint32_t *p_data_stream)
{
	uint8_t is_sprite = 0, stream_byte = 0;

	for (;;)
	{
		*p_vram_position = mem_read32(*p_data_stream);
		tile_ram_cursor = *p_vram_position;
		*p_data_stream += 4u;
		probe_tile_kind_0_15 = (uint8_t)(mem_read8(*p_data_stream) << 5);
		(*p_data_stream)++;
		for (;;)
		{
			stream_byte = mem_read8(*p_data_stream);
			(*p_data_stream)++;
			if (stream_byte == 0x3Fu)
			{
				fetch_x_offset_0_7 = stream_byte;
				return;
			}
			if (stream_byte == 0x2Fu)
				break;
			stream_byte -= 0x30u;
			is_sprite = ground_distance_0_7 & 0xFFu;
			*p_vram_position = draw_font_glyph(is_sprite, stream_byte, *p_vram_position, data_table);
		}
	}
}

/* Draws one glyph of a font string in the font the flag chooses: draw_big_font_glyph when is_sprite is
   nonzero, write_text_glyph (the small font) when it is zero, both given the attribute bits the string's
   record set up. */
uint32_t draw_font_glyph(uint8_t is_sprite, uint8_t index, uint32_t vram_base, uint32_t data_table)
{
	uint8_t flags = 0, priority = 0;

	if (is_sprite != 0u)
	{
		priority = probe_tile_kind_0_15 & 0xFFu;
		return draw_big_font_glyph(priority, index, vram_base, data_table);
	}
	flags = probe_tile_kind_0_15 & 0xFFu;
	return write_text_glyph(flags, index, vram_base, data_table);
}

/* Draws one glyph of the small font into tile RAM at the text cursor: two tiles one above the other,
   whose code and attribute bytes come from the glyph table entry for the index (the attribute bits
   passed in are ORed into the code bytes); the cursor moves on one tile, and the blank index draws
   nothing. */
uint32_t write_text_glyph(uint8_t flags, uint16_t glyph_index, uint32_t destination, uint32_t glyph_table)
{
	uint32_t attr_tile_address = 0;

	if (glyph_index == 0xFEu)
	{
		fetch_x_offset_0_7 = glyph_index;
		return destination;
	}
	glyph_index = (uint16_t)(glyph_index << 2);
	destination = LINKED(destination, tile_ram_cursor & 0xFFFFu);
	mem_write8(destination + 0x80u, GLYPH_BYTE(glyph_table + ((int32_t)(glyph_index + 2u))) | flags);
	mem_write8(destination + 0x81u, GLYPH_BYTE(glyph_table + ((int32_t)(glyph_index + 3u))));
	mem_write8(destination, GLYPH_BYTE(glyph_table + glyph_index) | flags);
	destination++;
	attr_tile_address = destination;
	destination++;
	tile_ram_cursor = destination;
	mem_write8(attr_tile_address, GLYPH_BYTE(glyph_table + ((int32_t)(glyph_index + 1u))));
	fetch_x_offset_0_7 = glyph_index;
	return destination;
}

/* Draws one glyph of the big font into tile RAM at the text cursor: a block two tiles wide and two tall
   from the table entry for sprite_index, with priority ORed into each tile's first byte, and moves the
   cursor on two tiles; one special index draws a one tile wide block from the end of the table and the
   blank index draws nothing. */
uint32_t draw_big_font_glyph(uint8_t priority, uint16_t sprite_index, uint32_t tile_ram, uint32_t tile_data)
{
	uint32_t special_attribute_address = 0, last_attribute_address = 0;

	if (sprite_index == 0xFEu)
	{
		fetch_x_offset_0_7 = sprite_index;
		return tile_ram;
	}
	if (sprite_index == 0xFCu)
	{
		tile_ram = LINKED(tile_ram, tile_ram_cursor & 0xFFFFu);
		mem_write8(tile_ram + 0x80u, mem_read8(tile_data + 0x17Au) | priority);
		mem_write8(tile_ram + 0x81u, mem_read8(tile_data + 0x17Bu));
		mem_write8(tile_ram, mem_read8(tile_data + 0x178u) | priority);
		tile_ram++;
		special_attribute_address = tile_ram;
		tile_ram++;
		tile_ram_cursor = tile_ram;
		mem_write8(special_attribute_address, mem_read8(tile_data + 0x179u));
		fetch_x_offset_0_7 = 0x178u;
		return tile_ram;
	}
	sprite_index = (uint16_t)(sprite_index << 3);
	tile_ram = LINKED(tile_ram, tile_ram_cursor & 0xFFFFu);
	mem_write8(tile_ram + 0x80u, mem_read8(tile_data + 2u + sprite_index) | priority);
	mem_write8(tile_ram + 0x81u, mem_read8(tile_data + 3u + sprite_index));
	mem_write8(tile_ram, mem_read8(tile_data + sprite_index) | priority);
	tile_ram++;
	mem_write8(tile_ram, mem_read8(tile_data + 1u + sprite_index));
	tile_ram++;
	mem_write8(tile_ram + 0x80u, mem_read8(tile_data + 6u + sprite_index) | priority);
	mem_write8(tile_ram + 0x81u, mem_read8(tile_data + 7u + sprite_index));
	mem_write8(tile_ram, mem_read8(tile_data + 4u + sprite_index) | priority);
	tile_ram++;
	last_attribute_address = tile_ram;
	tile_ram++;
	tile_ram_cursor = tile_ram;
	mem_write8(last_attribute_address, mem_read8(tile_data + 5u + sprite_index));
	fetch_x_offset_0_7 = sprite_index;
	return tile_ram;
}
