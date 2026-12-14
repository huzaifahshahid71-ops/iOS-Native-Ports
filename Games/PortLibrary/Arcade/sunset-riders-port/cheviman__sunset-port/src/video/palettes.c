/**
 *    Name:        video/palettes.c
 *    Description: the palettes: requests, fades, colour cycles and their effects
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Starts a palette fade: for each listed palette it stores the palette RAM address in the fade buffer
   and, for every colour, the current red, green and blue levels with the per-frame step toward the
   target colour, then sets palette_blend_steps to two to the power of the list's shift (the fade's
   length in frames). */
void start_palette_fade(uint32_t entry_list, uint32_t *p_count, uint32_t *p_last_palette_word, uint32_t *p_last_shifted_word, uint32_t *p_tile_pointer)
{
	uint16_t count = (uint16_t)*p_count;
	uint16_t last_palette_word = (uint16_t)*p_last_palette_word;
	uint16_t blue_level = 0, count_2 = 0, current_red = 0, fade_shift = 0, green_or_blue_level = 0, target_colour = 0;
	uint32_t entry_list_cursor = 0, fade_buffer_ptr = 0, last_shifted_word = 0, target_colours_ptr = 0;
	uint16_t entry_count = 0, color_index = 0, remaining_entries = 0;
	uint32_t red_start_ptr = 0, red_step_ptr = 0, green_start_ptr = 0, green_step_ptr = 0, blue_start_ptr = 0, blue_step_ptr = 0;

	last_shifted_word = clear_palette_fade_buffer(last_shifted_word);
	entry_count = mem_read16(entry_list);
	count_2 = entry_count;
	entry_list += 2u;
	if (entry_count != 0u)
	{
		count_2--;
		fade_shift = mem_read16(entry_list);
		probe_y_0_15 = fade_shift;
		palette_blend_steps = m68k_shift(M68K_LSL, 1u, fade_shift & 0x3Fu, 0u, 16);
		entry_list_cursor = entry_list + 2u;
		fade_buffer_ptr = TILE_SLOT_ADDRESS(0);
		do
		{
			get_fade_palette_address(&entry_list_cursor, p_tile_pointer);
			target_colours_ptr = mem_read32(entry_list_cursor);
			mem_write32(fade_buffer_ptr, *p_tile_pointer);
			count = 0xFu;
			entry_list_cursor += 4u;
			fade_buffer_ptr += 4u;
			do
			{
				target_colour = mem_read16(target_colours_ptr);
				probe_tile_kind_0_15 = target_colour;
				last_palette_word = mem_read16(*p_tile_pointer);
				ground_distance_0_7 = last_palette_word;
				current_red = (last_palette_word << 8) & 0x1F00u;
				red_start_ptr = fade_buffer_ptr;
				fade_buffer_ptr += 2u;
				mem_write16(red_start_ptr, current_red);
				red_step_ptr = fade_buffer_ptr;
				fade_buffer_ptr += 2u;
				mem_write16(red_step_ptr, m68k_shift(M68K_ASR, (uint16_t)(((target_colour << 8) & 0x1F00u) - current_red), fade_shift & 0x3Fu, 0u, 16));
				green_or_blue_level = (last_palette_word << 3) & 0x1F00u;
				green_start_ptr = fade_buffer_ptr;
				fade_buffer_ptr += 2u;
				mem_write16(green_start_ptr, green_or_blue_level);
				green_step_ptr = fade_buffer_ptr;
				fade_buffer_ptr += 2u;
				mem_write16(green_step_ptr, m68k_shift(M68K_ASR, (uint16_t)(((target_colour << 3) & 0x1F00u) - green_or_blue_level), fade_shift & 0x3Fu, 0u, 16));
				blue_level = (last_palette_word >> 2) & 0x1F00u;
				blue_start_ptr = fade_buffer_ptr;
				fade_buffer_ptr += 2u;
				mem_write16(blue_start_ptr, blue_level);
				last_shifted_word = m68k_shift(M68K_ASR, (uint16_t)(((target_colour >> 2) & 0x1F00u) - blue_level), fade_shift & 0x3Fu, 0u, 16);
				fetch_x_offset_0_7 = last_shifted_word;
				blue_step_ptr = fade_buffer_ptr;
				fade_buffer_ptr += 2u;
				mem_write16(blue_step_ptr, last_shifted_word);
				color_index = count - 1u;
				count = color_index;
				probe_tile_number_8_15 = count;
				target_colours_ptr += 2u;
				*p_tile_pointer += 2u;
			} while (color_index != 0xFFFFu);
			remaining_entries = count_2 - 1u;
			count_2 = remaining_entries;
		} while (remaining_entries != 0xFFFFu);
	}
	probe_x_8_15 = count_2;
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_last_palette_word = (*p_last_palette_word & 0xFFFF0000u) | last_palette_word;
	*p_last_shifted_word = (*p_last_shifted_word & 0xFFFF0000u) | (last_shifted_word & 0xFFFFu);
}

/* Takes the next fade entry word and works out the palette RAM address of the palette it names: the bank
   base chosen by its high bits plus the palette number in its low byte times the palette size, then
   advances the entry pointer past the word. */
void get_fade_palette_address(uint32_t *p_entry_pointer, uint32_t *p_tile_pointer)
{
	*p_tile_pointer = TABLE32(palette_banks_00ce52, (mem_read16(*p_entry_pointer) & 0x300u) >> 6) + ((mem_read16(*p_entry_pointer) & 0xFFu) << 5);
	*p_entry_pointer += 2u;
}

/* Advances the palette fade by one frame: adds each colour's step to its red, green and blue levels in
   the fade buffer and writes the packed colours into palette RAM, then counts palette_blend_steps down
   and reports completion on the last frame. */
void step_palette_fade(uint32_t *p_count, uint32_t *p_packed_nybbles, uint32_t *p_next_write_ptr, uint32_t *p_update_complete)
{
	uint16_t count = (uint16_t)*p_count;
	uint16_t packed_nybbles = (uint16_t)*p_packed_nybbles;
	uint16_t blue_level = 0, green_or_blue_level = 0, red_level = 0;
	uint32_t fade_buffer_ptr = 0;
	uint16_t remaining_words = 0, remaining_blend_steps = 0;

	if (palette_blend_steps == 0u)
		*p_update_complete = 1u;
	else
	{
		fade_buffer_ptr = TILE_SLOT_ADDRESS(0);
		do
		{
			*p_next_write_ptr = mem_read32(fade_buffer_ptr);
			fade_buffer_ptr += 4u;
			if (*p_next_write_ptr == 0u)
				fade_buffer_ptr += 0xC0u;
			else
			{
				count = 0xFu;
				do
				{
					red_level = mem_read16(fade_buffer_ptr);
					fade_buffer_ptr += 2u;
					red_level += mem_read16(fade_buffer_ptr);
					fade_buffer_ptr += 2u;
					mem_write16(fade_buffer_ptr - 4u, red_level);
					packed_nybbles = red_level >> 8;
					green_or_blue_level = mem_read16(fade_buffer_ptr);
					fade_buffer_ptr += 2u;
					green_or_blue_level += mem_read16(fade_buffer_ptr);
					fade_buffer_ptr += 2u;
					mem_write16(fade_buffer_ptr - 4u, green_or_blue_level);
					packed_nybbles |= (green_or_blue_level & 0x1F00u) >> 3;
					blue_level = mem_read16(fade_buffer_ptr);
					fade_buffer_ptr += 2u;
					blue_level += mem_read16(fade_buffer_ptr);
					fade_buffer_ptr += 2u;
					mem_write16(fade_buffer_ptr - 4u, blue_level);
					packed_nybbles |= (blue_level & 0x1F00u) << 2;
					fetch_x_offset_0_7 = packed_nybbles;
					mem_write16(*p_next_write_ptr, packed_nybbles);
					remaining_words = count - 1u;
					count = remaining_words;
					probe_tile_number_8_15 = count;
					*p_next_write_ptr += 2u;
				} while (remaining_words != 0xFFFFu);
			}
		} while (fade_buffer_ptr < 0x105798u);
		remaining_blend_steps = palette_blend_steps;
		*p_update_complete = remaining_blend_steps == 0u;
		palette_blend_steps = remaining_blend_steps - 1u;
		if (remaining_blend_steps == 1u)
			*p_update_complete = 1u;
	}
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_packed_nybbles = (*p_packed_nybbles & 0xFFFF0000u) | packed_nybbles;
}

/* Empties the palette fade buffer by zeroing the palette address that starts each of its six slots, and
   zeroes palette_blend_steps so no fade is pending. */
uint32_t clear_palette_fade_buffer(uint32_t count)
{
	uint32_t empty_address = 0, fade_slot_ptr = 0;
	uint16_t remaining_slots = 0;

	palette_blend_steps = 0u;
	fade_slot_ptr = TILE_SLOT_ADDRESS(0);
	count = (count & ~0xFFFFu) | 5u;
	empty_address = 0u;
	do
	{
		mem_write32(fade_slot_ptr, empty_address);
		fade_slot_ptr += 0xC4u;
		remaining_slots = count - 1u;
		count = (count & ~0xFFFFu) | remaining_slots;
	} while (remaining_slots != 0xFFFFu);
	fetch_x_offset_0_7 = count;
	return count;
}

/* Starts the colour cycles listed for the current stage, doing nothing when that list is empty. */
void start_stage_colour_cycles(void)
{
	uint32_t stage_cycle_list = 0;

	stage_cycle_list = palette_table_00d16a[stage_number];
	if (COLOUR_CYCLE_LIST(stage_cycle_list)->count == 0u)
		return;
	start_colour_cycles(stage_cycle_list);
}

/* Starts each colour cycle of a list in a free slot of the colour cycle table: the slot keeps the first
   step's delay, a pointer to the following steps and the palette RAM address of the colour, the first
   step's colour is written at once, and a cycle on the first palette bank gets a flag. */
void start_colour_cycles(uint32_t entry_list)
{
	uint16_t count = 0, step_word = 0;
	uint32_t cycle_list_cursor = 0, cycle_ptr = 0, cycle_slot_ptr = 0, palette_bank = 0, video_ram_address = 0;
	uint16_t cycle_count = 0, remaining_cycles = 0;

	cycle_count = COLOUR_CYCLE_LIST(entry_list)->count;
	count = cycle_count;
	entry_list += 2u;
	if (cycle_count == 0u)
		return;
	count--;
	cycle_slot_ptr = 0x104736u;
	cycle_list_cursor = entry_list;
	do
	{
		cycle_ptr = COLOUR_CYCLE_ENTRY(cycle_list_cursor);
		cycle_list_cursor += 4u;
		do
		{
			cycle_slot_ptr += 0xAu;
			if (cycle_slot_ptr >= 0x1049C0u)
				return;
		} while (mem_read8(cycle_slot_ptr + 1u) != 0u);
		read_colour_cycle_address(&palette_bank, &video_ram_address, &cycle_ptr);
		for (;;)
		{
			step_word = mem_read16(cycle_ptr);
			cycle_ptr += 2u;
			if ((step_word & 0x4000u) == 0u)
				break;
			cycle_ptr = mem_read32(cycle_ptr);
		}
		step_word &= 0xFFu;
		if ((uint8_t)palette_bank == 0u)
			step_word |= 0x2000u;
		mem_write16(cycle_slot_ptr, step_word);
		mem_write16(video_ram_address, mem_read16(cycle_ptr));
		mem_write32(cycle_slot_ptr + 2u, cycle_ptr + 2u);
		mem_write32(cycle_slot_ptr + 6u, video_ram_address);
		remaining_cycles = count - 1u;
		count = remaining_cycles;
	} while (remaining_cycles != 0xFFFFu);
}

/* Reads the first word of a colour cycle, whose bank bits and colour number give the palette RAM address
   of the colour it animates, returns that address and the bank bits, and advances the cycle pointer past
   the word. */
void read_colour_cycle_address(uint32_t *p_palette_bank, uint32_t *p_video_ram_address, uint32_t *p_source_pointer)
{
	uint8_t palette_bank = 0;
	uint16_t bank_offset_bits = 0;

	bank_offset_bits = mem_read8(*p_source_pointer) & 0x30u;
	palette_bank = bank_offset_bits;
	*p_video_ram_address = TABLE32(palette_banks_00ce52, bank_offset_bits >> 2) + ((mem_read16(*p_source_pointer) & 0xFFFu) << 1);
	*p_source_pointer += 2u;
	*p_palette_bank = (*p_palette_bank & 0xFFFFFF00u) | palette_bank;
}

/* Stops each colour cycle of a list: finds the table slot that animates the same palette RAM colour and
   clears its delay, step pointer and palette address. */
uint32_t stop_colour_cycles(uint32_t entry_list)
{
	uint16_t count = 0;
	uint32_t cycle_colour_address = 0, cycle_list_cursor = 0, cycle_slot_ptr = 0, ignored = 0, source_pointer = 0;
	uint16_t remaining_cycles = 0;

	count = (uint16_t)(mem_read16(entry_list) - 1u);
	cycle_slot_ptr = 0x104736u;
	cycle_list_cursor = entry_list + 2u;
	do
	{
		source_pointer = mem_read32(cycle_list_cursor);
		cycle_list_cursor += 4u;
		read_colour_cycle_address(&ignored, &cycle_colour_address, &source_pointer);
		do
		{
			cycle_slot_ptr += 0xAu;
			if (cycle_slot_ptr >= 0x1049C0u)
				return cycle_colour_address;
		} while (mem_read8(cycle_slot_ptr + 1u) == 0u || cycle_colour_address != mem_read32(cycle_slot_ptr + 6u));
		mem_write8(cycle_slot_ptr + 1u, 0u);
		mem_write16(cycle_slot_ptr + 8u, 0u);
		mem_write16(cycle_slot_ptr + 6u, 0u);
		mem_write16(cycle_slot_ptr + 4u, 0u);
		mem_write16(cycle_slot_ptr + 2u, 0u);
		remaining_cycles = count - 1u;
		count = remaining_cycles;
	} while (remaining_cycles != 0xFFFFu);
	return cycle_colour_address;
}

/* Advances every colour cycle slot by one frame: when a slot's delay runs out it reads the next step,
   which can stop the cycle, jump to another step list or flip the direction, and otherwise writes the
   step's colour into palette RAM and loads the next delay. Also gathers the steps' low flag bits in
   display_list_bits. */
uint32_t step_colour_cycles(uint32_t count)
{
	uint8_t step_flags = 0;
	uint32_t cycle_colour_ptr = 0, cycle_slot_ptr = 0, cycle_step_ptr = 0;
	uint8_t slot_delay = 0;
	uint16_t remaining_slots = 0;

	display_list_bits = 0u;
	cycle_slot_ptr = 0x104740u;
	count = (count & ~0xFFFFu) | 0x3Fu;
	do
	{
		if (COLOUR_CYCLE(cycle_slot_ptr)->delay != 0u)
		{
			slot_delay = COLOUR_CYCLE(cycle_slot_ptr)->delay;
			COLOUR_CYCLE(cycle_slot_ptr)->delay = slot_delay - 1u;
			if (slot_delay == 1u)
			{
				cycle_step_ptr = COLOUR_CYCLE(cycle_slot_ptr)->step_pointer;
				cycle_colour_ptr = COLOUR_CYCLE(cycle_slot_ptr)->colour_pointer;
				for (;;)
				{
					step_flags = COLOUR_CYCLE_STEP(cycle_step_ptr)->flags;
					probe_tile_kind_0_15 = step_flags;
					display_list_bits |= step_flags & 0xFu;
					if ((step_flags & 0x80u) != 0u)
					{
						COLOUR_CYCLE(cycle_slot_ptr)->delay = 0u;
						break;
					}
					if ((step_flags & 0x40u) != 0u)
					{
						cycle_step_ptr = COLOUR_CYCLE_STEP(cycle_step_ptr)->next_steps;
						continue;
					}
					if ((step_flags & 0x20u) != 0u)
						break;
					if ((step_flags & 0x10u) != 0u)
						COLOUR_CYCLE(cycle_slot_ptr)->flags ^= 0x10u;
					COLOUR_CYCLE(cycle_slot_ptr)->delay = COLOUR_CYCLE_STEP(cycle_step_ptr)->delay;
					mem_write16(cycle_colour_ptr, COLOUR_CYCLE_STEP(cycle_step_ptr)->colour);
					if ((COLOUR_CYCLE(cycle_slot_ptr)->flags & 0x10u) != 0u)
						cycle_step_ptr -= 4u;
					else
						cycle_step_ptr += 4u;
					COLOUR_CYCLE(cycle_slot_ptr)->step_pointer = cycle_step_ptr;
					break;
				}
			}
		}
		cycle_slot_ptr += 0xAu;
		remaining_slots = count - 1u;
		count = (count & ~0xFFFFu) | remaining_slots;
	} while (remaining_slots != 0xFFFFu);
	probe_tile_number_8_15 = count;
	return count;
}

/* Like step_colour_cycles, but advances only the colour cycles flagged as being on the first palette
   bank, and gathers the same flag bits in display_list_bits. */
void step_first_bank_colour_cycles(void)
{
	uint8_t step_flags = 0;
	uint16_t count = 0;
	uint32_t cycle_colour_ptr = 0, cycle_slot_ptr = 0, cycle_step_ptr = 0;
	uint8_t slot_delay = 0;
	uint16_t slots_remaining = 0;

	display_list_bits = 0u;
	cycle_slot_ptr = 0x104740u;
	count = 0x3Fu;
	do
	{
		if ((COLOUR_CYCLE(cycle_slot_ptr)->flags & 0x20u) != 0u && COLOUR_CYCLE(cycle_slot_ptr)->delay != 0u)
		{
			slot_delay = COLOUR_CYCLE(cycle_slot_ptr)->delay;
			COLOUR_CYCLE(cycle_slot_ptr)->delay = slot_delay - 1u;
			if (slot_delay == 1u)
			{
				cycle_step_ptr = COLOUR_CYCLE(cycle_slot_ptr)->step_pointer;
				cycle_colour_ptr = COLOUR_CYCLE(cycle_slot_ptr)->colour_pointer;
				for (;;)
				{
					step_flags = COLOUR_CYCLE_STEP(cycle_step_ptr)->flags;
					display_list_bits |= step_flags & 0xFu;
					if ((step_flags & 0x80u) != 0u)
					{
						COLOUR_CYCLE(cycle_slot_ptr)->delay = 0u;
						break;
					}
					if ((step_flags & 0x40u) != 0u)
					{
						cycle_step_ptr = COLOUR_CYCLE_STEP(cycle_step_ptr)->next_steps;
						continue;
					}
					if ((step_flags & 0x20u) != 0u)
						break;
					if ((step_flags & 0x10u) != 0u)
						COLOUR_CYCLE(cycle_slot_ptr)->flags ^= 0x10u;
					COLOUR_CYCLE(cycle_slot_ptr)->delay = COLOUR_CYCLE_STEP(cycle_step_ptr)->delay;
					mem_write16(cycle_colour_ptr, COLOUR_CYCLE_STEP(cycle_step_ptr)->colour);
					if ((COLOUR_CYCLE(cycle_slot_ptr)->flags & 0x10u) != 0u)
						cycle_step_ptr -= 4u;
					else
						cycle_step_ptr += 4u;
					COLOUR_CYCLE(cycle_slot_ptr)->step_pointer = cycle_step_ptr;
					break;
				}
			}
		}
		cycle_slot_ptr += 0xAu;
		slots_remaining = count - 1u;
		count = slots_remaining;
	} while (slots_remaining != 0xFFFFu);
}

/* Copies the bank selected by palette_load_step from the current stage's palette table into palette RAM
   (the stage entry holds one palette list per step), advances palette_load_step and returns whether
   steps remain, so a stage's palettes load one bank per call. */
uint32_t load_next_palette_bank(void)
{
	uint32_t more_palette_banks = 0;
	uint8_t bank_mask = 0;
	uint16_t palette_step_offset = 0, stage_table_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, palette_bank_address = 0;

	stage_table_offset = stage_number;
	stage_table_offset = (uint8_t)(stage_table_offset << 2);
	palette_bank_address = palette_table_00d3c2[stage_table_offset / 4u];
	palette_step_offset = palette_load_step;
	palette_step_offset = (uint8_t)(palette_step_offset << 1);
	palette_load_step++;
	bank_mask = palette_step_bits_00d000[palette_step_offset / 2u];
	palette_step_offset = (uint8_t)(palette_step_offset << 1);
	palette_bank_address += palette_step_offset;
	copy_palette_banks_by_mask(bank_mask, palette_bank_address, &ignored, &ignored_2, &ignored_3);
	more_palette_banks = palette_load_step < 4u;
	return more_palette_banks;
}

/* Does what load_next_palette_bank does but with the alternate stage table and bank masks, which skip
   the first bank and end with the filled one. */
uint32_t load_next_palette_bank_alt(void)
{
	uint32_t palette_steps_left = 0;
	uint8_t bank_mask = 0;
	uint16_t palette_step_offset = 0, step_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, palette_source_address = 0;

	step_offset = stage_number;
	step_offset = (uint8_t)(step_offset << 2);
	palette_source_address = palette_table_00d18a[step_offset / 4u];
	palette_step_offset = palette_load_step;
	palette_step_offset = (uint8_t)(palette_step_offset << 1);
	palette_load_step++;
	bank_mask = palette_step_bits_00d046[palette_step_offset / 2u];
	palette_step_offset = (uint8_t)(palette_step_offset << 1);
	palette_source_address += palette_step_offset;
	copy_palette_banks_by_mask(bank_mask, palette_source_address, &ignored, &ignored_2, &ignored_3);
	palette_steps_left = palette_load_step < 4u;
	return palette_steps_left;
}

/* Reads a bank mask from the start of a palette record and copies the palette entries into the palette
   RAM banks selected by that mask. */
void copy_palette_from_record(uint32_t record, uint32_t *p_entry_count, uint32_t *p_fill_mask, uint32_t *p_first_entry)
{
	uint8_t bank_mask = 0;

	probe_tile_kind_0_15 = mem_read16(record);
	bank_mask = probe_tile_kind_0_15 & 0xFFu;
	record += 2u;
	copy_palette_banks_by_mask(bank_mask, record, p_entry_count, p_fill_mask, p_first_entry);
}

/* Copies palettes into the palette RAM banks whose bits are set in the bank mask: the first four bits
   each take the next palette list from the source (eight palettes for the first three banks, thirty-two
   for the fourth) and the fifth bit fills thirty-two palettes with a fixed colour instead. */
void copy_palette_banks_by_mask(uint8_t bank_mask, uint32_t source_list, uint32_t *p_entry_count, uint32_t *p_fill_mask, uint32_t *p_first_entry)
{
	uint32_t dest = 0, list_base = 0;

	if ((bank_mask & 1u) != 0u)
	{
		dest = 0x140000u;
		*p_entry_count = 7u;
		copy_next_palette_list(dest, p_entry_count, p_first_entry, &source_list);
	}
	if ((bank_mask & 2u) != 0u)
	{
		dest = PALETTE_RAM + 0x800u;
		*p_entry_count = 7u;
		copy_next_palette_list(dest, p_entry_count, p_first_entry, &source_list);
	}
	if ((bank_mask & 4u) != 0u)
	{
		dest = PALETTE_RAM + 0xA00u;
		*p_entry_count = 7u;
		copy_next_palette_list(dest, p_entry_count, p_first_entry, &source_list);
	}
	if ((bank_mask & 8u) != 0u)
	{
		dest = PALETTE_RAM + 0x400u;
		*p_entry_count = 0x1Fu;
		copy_next_palette_list(dest, p_entry_count, p_first_entry, &source_list);
	}
	if ((bank_mask & 0x10u) != 0u)
	{
		list_base = PALETTE_RAM + 0xC00u;
		*p_entry_count = 0x1Fu;
		tile_ram_cursor = PALETTE_RAM + 0xC00u;
		ground_distance_0_7 = 0x1Fu;
		fill_palettes_with_colour(list_base, p_entry_count, p_fill_mask);
	}
}

/* Takes the next palette list pointer from the source list and copies that list's palettes (the count
   plus one) into palette RAM from the given address. */
void copy_next_palette_list(uint32_t dest, uint32_t *p_count, uint32_t *p_first_entry, uint32_t *p_source_list)
{
	uint32_t count = *p_count;

	*p_first_entry = mem_read32(*p_source_list);
	tile_ram_cursor = dest;
	ground_distance_0_7 = count;
	*p_source_list += 4u;
	copy_palettes_from_list(dest, &count, p_first_entry);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
}

/* Copies a run of sixteen-colour palettes (the count plus one) into consecutive palette RAM slots from
   the cursor; each palette's source address comes from a list of pointers, which advances as it is
   consumed. */
void copy_palettes_from_list(uint32_t dest, uint32_t *p_count, uint32_t *p_src)
{
	uint16_t count = (uint16_t)*p_count;
	uint32_t src_read_offset = 0;
	uint16_t next_count = 0;
	uint32_t src_entry_word0 = 0, dest_entry_word0 = 0, src_entry_word1 = 0, dest_entry_word1 = 0, src_entry_word2 = 0, dest_entry_word2 = 0, src_entry_word3 = 0, dest_entry_word3 = 0, src_entry_word4 = 0, dest_entry_word4 = 0, src_entry_word5 = 0, dest_entry_word5 = 0, src_entry_word6 = 0, dest_entry_word6 = 0, src_entry_word7 = 0, dest_entry_word7 = 0;

	do
	{
		src_read_offset = mem_read32(*p_src);
		src_entry_word0 = src_read_offset;
		src_read_offset += 4u;
		dest = (dest & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
		dest_entry_word0 = dest;
		dest += 4u;
		mem_write32(dest_entry_word0, mem_read32(src_entry_word0));
		src_entry_word1 = src_read_offset;
		src_read_offset += 4u;
		dest_entry_word1 = dest;
		dest += 4u;
		mem_write32(dest_entry_word1, mem_read32(src_entry_word1));
		src_entry_word2 = src_read_offset;
		src_read_offset += 4u;
		dest_entry_word2 = dest;
		dest += 4u;
		mem_write32(dest_entry_word2, mem_read32(src_entry_word2));
		src_entry_word3 = src_read_offset;
		src_read_offset += 4u;
		dest_entry_word3 = dest;
		dest += 4u;
		mem_write32(dest_entry_word3, mem_read32(src_entry_word3));
		src_entry_word4 = src_read_offset;
		src_read_offset += 4u;
		dest_entry_word4 = dest;
		dest += 4u;
		mem_write32(dest_entry_word4, mem_read32(src_entry_word4));
		src_entry_word5 = src_read_offset;
		src_read_offset += 4u;
		dest_entry_word5 = dest;
		dest += 4u;
		mem_write32(dest_entry_word5, mem_read32(src_entry_word5));
		src_entry_word6 = src_read_offset;
		src_read_offset += 4u;
		dest_entry_word6 = dest;
		dest += 4u;
		mem_write32(dest_entry_word6, mem_read32(src_entry_word6));
		src_entry_word7 = src_read_offset;
		stage_script_place = src_read_offset + 4u;
		dest_entry_word7 = dest;
		dest += 4u;
		tile_ram_cursor = dest;
		mem_write32(dest_entry_word7, mem_read32(src_entry_word7));
		count = (count & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		next_count = count - 1u;
		count = next_count;
		ground_distance_0_7 = count;
		*p_src += 4u;
	} while (next_count != 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | count;
}

/* Unused: Copies palettes from a list of pointers like copy_palettes_from_list, but adds a fixed amount
   to every colour component, which lightens the colours. */
void copy_palettes_from_pointer_list_one_step_brighter(uint16_t count, uint32_t dest_table, uint32_t source_list)
{
	uint32_t source_list_ptr = 0, source_read_ptr = 0;
	uint16_t rows_left = 0;
	uint32_t src_entry = 0, dst_entry = 0, src_entry_1 = 0, dst_entry_1 = 0, src_entry_2 = 0, dst_entry_2 = 0, src_entry_3 = 0, dst_entry_3 = 0, src_entry_4 = 0, dst_entry_4 = 0, src_entry_5 = 0, dst_entry_5 = 0, src_entry_6 = 0, dst_entry_6 = 0, dst_entry_7 = 0;

	source_list_ptr = mem_read32(source_list);
	do
	{
		source_read_ptr = mem_read32(source_list_ptr);
		src_entry = source_read_ptr;
		source_read_ptr += 4u;
		dst_entry = dest_table;
		dest_table += 4u;
		mem_write32(dst_entry, mem_read32(src_entry) + 0x42104210u);
		src_entry_1 = source_read_ptr;
		source_read_ptr += 4u;
		dst_entry_1 = dest_table;
		dest_table += 4u;
		mem_write32(dst_entry_1, mem_read32(src_entry_1) + 0x42104210u);
		src_entry_2 = source_read_ptr;
		source_read_ptr += 4u;
		dst_entry_2 = dest_table;
		dest_table += 4u;
		mem_write32(dst_entry_2, mem_read32(src_entry_2) + 0x42104210u);
		src_entry_3 = source_read_ptr;
		source_read_ptr += 4u;
		dst_entry_3 = dest_table;
		dest_table += 4u;
		mem_write32(dst_entry_3, mem_read32(src_entry_3) + 0x42104210u);
		src_entry_4 = source_read_ptr;
		source_read_ptr += 4u;
		dst_entry_4 = dest_table;
		dest_table += 4u;
		mem_write32(dst_entry_4, mem_read32(src_entry_4) + 0x42104210u);
		src_entry_5 = source_read_ptr;
		source_read_ptr += 4u;
		dst_entry_5 = dest_table;
		dest_table += 4u;
		mem_write32(dst_entry_5, mem_read32(src_entry_5) + 0x42104210u);
		src_entry_6 = source_read_ptr;
		dst_entry_6 = dest_table;
		dest_table += 4u;
		mem_write32(dst_entry_6, mem_read32(src_entry_6) + 0x42104210u);
		dst_entry_7 = dest_table;
		dest_table += 4u;
		mem_write32(dst_entry_7, mem_read32(source_read_ptr + 4u) + 0x42104210u);
		rows_left = count - 1u;
		count = rows_left;
		source_list_ptr += 4u;
	} while (rows_left != 0xFFFFu);
}

/* Fills the palettes (the count plus one) from the cursor in palette RAM with one fixed colour in every
   entry, so each shows that single colour. */
void fill_palettes_with_colour(uint32_t list_base, uint32_t *p_count, uint32_t *p_fill_value)
{
	uint16_t count = (uint16_t)*p_count;
	uint16_t remaining_palettes = 0;
	uint32_t last_colour_ptr = 0;

	*p_fill_value = 0x1F001Fu;
	do
	{
		list_base = LINKED(list_base, tile_ram_cursor & 0xFFFFu);
		mem_write32(list_base, *p_fill_value);
		list_base += 4u;
		mem_write32(list_base, *p_fill_value);
		list_base += 4u;
		mem_write32(list_base, *p_fill_value);
		list_base += 4u;
		mem_write32(list_base, *p_fill_value);
		list_base += 4u;
		mem_write32(list_base, *p_fill_value);
		list_base += 4u;
		mem_write32(list_base, *p_fill_value);
		list_base += 4u;
		mem_write32(list_base, *p_fill_value);
		list_base += 4u;
		last_colour_ptr = list_base;
		list_base += 4u;
		tile_ram_cursor = list_base;
		mem_write32(last_colour_ptr, *p_fill_value);
		count = (count & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		remaining_palettes = count - 1u;
		count = remaining_palettes;
		ground_distance_0_7 = count;
	} while (remaining_palettes != 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | count;
}

/* Unused: Copies a list of single palettes into palette RAM: each record gives a bank, a palette number
   and a pointer to the sixteen colours to copy, and the number of records comes first. */
void load_listed_palettes_into_palette_banks(uint32_t data)
{
	uint16_t count = 0;
	uint32_t count_2 = 0, data_read_cursor = 0, palette_dest_address = 0;
	uint16_t remaining_bank_count = 0;

	data_read_cursor = data;
	count = (uint16_t)(mem_read16(data_read_cursor) - 1u);
	data_read_cursor += 2u;
	do
	{
		palette_dest_address = palette_banks_00ce52[mem_read8(data_read_cursor) & 3u];
		data_read_cursor++;
		palette_dest_address += mem_read8(data_read_cursor) << 5;
		count_2 = 0u;
		tile_ram_cursor = palette_dest_address;
		ground_distance_0_7 = 0u;
		data_read_cursor++;
		copy_palettes_from_list(palette_dest_address, &count_2, &data_read_cursor);
		remaining_bank_count = count - 1u;
		count = remaining_bank_count;
	} while (remaining_bank_count != 0xFFFFu);
}

/* Once the screen is built, starts the colour cycles of this phase, sets substep_timer to the phase
   length (longer when region_variant is set) and advances scene_subsubstep. */
void start_colour_cycle_phase(void)
{
	uint32_t entry_list = 0;

	if (screen_building != 0u)
		return;
	entry_list = colour_cycles_010f70_ADDRESS;
	start_colour_cycles(entry_list);
	substep_timer = 0x78u;
	if (region_variant != 0u)
		substep_timer = 0xF0u;
	scene_subsubstep++;
}

/* Steps the colour cycles and counts substep_timer down; when it ends, sets layer B's scroll speed,
   loads the next object batch and gives the first twelve objects a leftward speed and a small scale,
   then advances scene_subsubstep. */
void tick_wave_display_sequence(void)
{
	uint32_t ignored = 0, ignored_3 = 0, object_table = 0;
	uint8_t wave_countdown = 0;

	step_colour_cycles(0u);
	wave_countdown = substep_timer;
	substep_timer = wave_countdown - 1u;
	if (wave_countdown == 1u)
	{
		layer_b_speed_x = 0x6D40;
		substep_timer = 0x96u;
		object_table = object_list_070ce2_ADDRESS;
		load_stage_object_batch_setup(object_table, &ignored, &ignored_3);
		OBJECT(SPRITE_RAM)->x_speed = -0x148;
		OBJECT(SPRITE_RAM)->scale = 0x10u;
		OBJECT(SPRITE_RAM + 0x80u)->x_speed = -0x148;
		OBJECT(SPRITE_RAM + 0x80u)->scale = 0x10u;
		OBJECT(SPRITE_RAM + 0x100u)->x_speed = -0x148;
		OBJECT(SPRITE_RAM + 0x100u)->scale = 0x10u;
		OBJECT(SPRITE_RAM + 0x180u)->x_speed = -0x148;
		OBJECT(SPRITE_RAM + 0x180u)->scale = 0x10u;
		OBJECT(SPRITE_RAM + 0x200u)->x_speed = -0x148;
		OBJECT(SPRITE_RAM + 0x200u)->scale = 0x10u;
		OBJECT(SPRITE_RAM + 0x280u)->x_speed = -0x148;
		OBJECT(SPRITE_RAM + 0x280u)->scale = 0x10u;
		OBJECT(SPRITE_RAM + 0x300u)->x_speed = -0x148;
		OBJECT(SPRITE_RAM + 0x300u)->scale = 0x10u;
		OBJECT(SPRITE_RAM + 0x380u)->x_speed = -0x148;
		OBJECT(SPRITE_RAM + 0x380u)->scale = 0x10u;
		OBJECT(SPRITE_RAM + 0x400u)->x_speed = -0x148;
		OBJECT(SPRITE_RAM + 0x400u)->scale = 0x10u;
		OBJECT(SPRITES_180480_ADDRESS)->x_speed = -0x148;
		OBJECT(SPRITES_180480_ADDRESS)->scale = 0x10u;
		OBJECT(SPRITE_RAM + 0x500u)->x_speed = -0x148;
		OBJECT(SPRITE_RAM + 0x500u)->scale = 0x10u;
		OBJECT(SPRITE_RAM + 0x580u)->x_speed = -0x148;
		OBJECT(SPRITE_RAM + 0x580u)->scale = 0x10u;
		scene_subsubstep++;
	}
}

/* Steps the colour cycles and counts substep_timer down; when it ends, stops layer B's scroll and the
   first twelve objects' x speeds, sets the timers of the next phase (shorter when region_variant is set)
   and advances scene_subsubstep. */
void stop_wave_scroll_and_objects(void)
{
	uint8_t remaining_substeps = 0;

	step_colour_cycles(0u);
	remaining_substeps = substep_timer;
	substep_timer = remaining_substeps - 1u;
	if (remaining_substeps != 1u)
		return;
	layer_b_speed_x = 0;
	layer_b_x &= 0xFFFF0000u;
	subsubstep_timer = 0u;
	scene_minor_step = 0x5Au;
	if (region_variant != 0u)
	{
		subsubstep_timer = 1u;
		scene_minor_step = 0xEu;
	}
	OBJECT(SPRITE_RAM)->x_speed = 0;
	OBJECT(SPRITE_RAM + 0x80u)->x_speed = 0;
	OBJECT(SPRITE_RAM + 0x100u)->x_speed = 0;
	OBJECT(SPRITE_RAM + 0x180u)->x_speed = 0;
	OBJECT(SPRITE_RAM + 0x200u)->x_speed = 0;
	OBJECT(SPRITE_RAM + 0x280u)->x_speed = 0;
	OBJECT(SPRITE_RAM + 0x300u)->x_speed = 0;
	OBJECT(SPRITE_RAM + 0x380u)->x_speed = 0;
	OBJECT(SPRITE_RAM + 0x400u)->x_speed = 0;
	OBJECT(SPRITES_180480_ADDRESS)->x_speed = 0;
	OBJECT(SPRITE_RAM + 0x500u)->x_speed = 0;
	OBJECT(SPRITE_RAM + 0x580u)->x_speed = 0;
	scene_subsubstep++;
}

/* Steps the colour cycles and counts down the 16-bit timer held in subsubstep_timer and
   scene_minor_step; when it ends, stops the colour cycles started in the first phase, increments
   boss_encounter_state, plays wave sound 0 and advances scene_subsubstep. */
void end_colour_cycle_phase(void)
{
	uint16_t sound_number = 0;
	uint32_t entry_list = 0;
	uint16_t combined_phase_timer = 0;
	uint32_t subsubstep_timer_halfword = 0;

	step_colour_cycles(0u);
	combined_phase_timer = (((uint32_t)subsubstep_timer << 8u) | scene_minor_step);
	subsubstep_timer_halfword = combined_phase_timer - 1u;
	subsubstep_timer = (uint8_t)(subsubstep_timer_halfword >> 8u);
	scene_minor_step = (uint8_t)subsubstep_timer_halfword;
	if (combined_phase_timer != 1u)
		return;
	entry_list = colour_cycles_010f70_ADDRESS;
	stop_colour_cycles(entry_list);
	boss_encounter_state++;
	sound_number = 0u;
	queue_screen_fill_job(sound_number);
	scene_subsubstep++;
}

/* Once the screen is built, gives layer A a diagonal scroll speed, points both layers' scroll lists at
   this scene's lists, sets substep_timer and subsubstep_timer for the countdown phases that follow, and
   advances scene_subsubstep. */
void init_scroll_layer_pointers(void)
{
	if (screen_building == 0u)
	{
		layer_a_speed_x = -0x49250;
		layer_a_speed_y = 0x4925;
		AT32(layer_a_progress, -2) = boss_intro_layer_a_scroll_list_ADDRESS;
		layer_b_progress = scroll_list_0707da_ADDRESS;
		substep_timer = 0x38u;
		scene_subsubstep++;
		subsubstep_timer = 1u;
	}
}

/* Plays the countdown beep and renders the scroll layers each frame; when substep_timer runs out, drops
   layer A's fractional position, gives it a faster diagonal scroll speed, reloads substep_timer and
   advances scene_subsubstep. */
void advance_boss_countdown_phase(void)
{
	uint8_t countdown_frames_remaining = 0;

	play_countdown_beep();
	render_scroll_tile_layers();
	countdown_frames_remaining = substep_timer;
	substep_timer = countdown_frames_remaining - 1u;
	if (countdown_frames_remaining == 1u)
	{
		layer_a_x &= 0xFFFF0000u;
		layer_a_y &= 0xFFFF0000u;
		layer_a_speed_x = -0x4EC50;
		layer_a_speed_y = 0x4EC5;
		substep_timer = 0x34u;
		scene_subsubstep++;
	}
}

/* Plays the countdown beep and renders the scroll layers each frame; when substep_timer runs out, drops
   layer A's fractional position, gives it a still faster diagonal scroll speed, reloads substep_timer
   and advances scene_subsubstep. */
void speed_up_countdown_scroll(void)
{
	uint8_t remaining = 0;

	play_countdown_beep();
	render_scroll_tile_layers();
	remaining = substep_timer;
	substep_timer = remaining - 1u;
	if (remaining == 1u)
	{
		layer_a_x &= 0xFFFF0000u;
		layer_a_y &= 0xFFFF0000u;
		layer_a_speed_x = -0x55558;
		layer_a_speed_y = 0x5558;
		substep_timer = 0x30u;
		scene_subsubstep++;
	}
}

/* Plays the countdown beep and renders the scroll layers each frame; when substep_timer runs out, drops
   layer A's fractional position, gives it a faster diagonal scroll speed, reloads substep_timer and
   advances scene_subsubstep. */
void play_countdown_and_advance_wave(void)
{
	uint8_t remaining_timer = 0;

	play_countdown_beep();
	render_scroll_tile_layers();
	remaining_timer = substep_timer;
	substep_timer = remaining_timer - 1u;
	if (remaining_timer == 1u)
	{
		layer_a_x &= 0xFFFF0000u;
		layer_a_y &= 0xFFFF0000u;
		layer_a_speed_x = -0x5D178;
		layer_a_speed_y = 0x5D18;
		substep_timer = 0x2Cu;
		scene_subsubstep++;
	}
}

/* Plays the countdown beep and renders the scroll layers each frame; when substep_timer runs out, drops
   layer A's fractional position, gives it the fastest diagonal scroll speed of the sequence, reloads
   substep_timer and advances scene_subsubstep. */
void play_countdown_and_advance_wave_variant(void)
{
	uint8_t saved_substep_timer = 0;

	play_countdown_beep();
	render_scroll_tile_layers();
	saved_substep_timer = substep_timer;
	substep_timer = saved_substep_timer - 1u;
	if (saved_substep_timer == 1u)
	{
		layer_a_x &= 0xFFFF0000u;
		layer_a_y &= 0xFFFF0000u;
		layer_a_speed_x = -0x66668;
		layer_a_speed_y = 0x6668;
		substep_timer = 0x28u;
		scene_subsubstep++;
	}
}

/* Plays the countdown beep and renders the scroll layers each frame; when substep_timer runs out, stops
   the colour cycles started by start_colour_cycle_phase and clears boss_encounter_state. */
void end_countdown_and_stop_cycles(void)
{
	uint32_t entry_list = 0;
	uint8_t remaining = 0;

	play_countdown_beep();
	render_scroll_tile_layers();
	remaining = substep_timer;
	substep_timer = remaining - 1u;
	if (remaining != 1u)
		return;
	entry_list = colour_cycles_010f70_ADDRESS;
	stop_colour_cycles(entry_list);
	boss_encounter_state = 0u;
}

/* Counts subsubstep_timer down and, every 36 frames, plays the countdown beep sound and reloads the
   timer. */
void play_countdown_beep(void)
{
	uint8_t sound_byte = 0;
	uint8_t beep_countdown = 0;

	beep_countdown = subsubstep_timer;
	subsubstep_timer = beep_countdown - 1u;
	if (beep_countdown == 1u)
	{
		sound_byte = 0x69u;
		queue_or_play_sound(sound_byte, 0u);
		subsubstep_timer = 0x24u;
	}
}

/* Copies the palette record chosen by the stage's palette table entry and palette_load_step (six bytes
   per step) into palette RAM, advances palette_load_step and returns whether steps remain. */
void copy_next_palette_record(uint32_t *p_palette_record_index, uint32_t *p_more_palette_records)
{
	uint16_t palette_record_index = (uint16_t)*p_palette_record_index;
	uint32_t ignored = 0, ignored_2 = 0, palette_byte_offset = 0, palette_entry_address = 0;

	palette_entry_address = palette_table_06d6c0[palette_record_index & 0x3FFFu];
	palette_byte_offset = (uint16_t)(int8_t)palette_load_step * 6u;
	palette_load_step++;
	palette_entry_address += (int16_t)palette_byte_offset;
	copy_palette_from_record(palette_entry_address, &ignored, &palette_byte_offset, &ignored_2);
	*p_more_palette_records = palette_load_step < 4u;
	*p_palette_record_index = palette_byte_offset;
}

/* Map command that writes the first of three fixed K053251 layer register settings, the one the bounty
   and bonus stage scenes use, without touching any palette. */
void set_priority_layer_four(void)
{
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
}

/* Map command that blacks out the last palette bank (thirty-two palettes) and writes the K053251 layer
   register setting used for the flash. */
uint32_t fill_palette_with_black(void)
{
	uint32_t colour = 0, palette_fill_end = 0;

	colour = 0u;
	palette_fill_end = fill_palette_range(colour);
	io_write8(PRIORITY_5C0713, 0xCu);
	io_write8(PRIORITY_5C0715, 0x36u);
	return palette_fill_end;
}

/* Map command that writes the second fixed K053251 layer register setting, the one the black and white
   flashes use, without touching any palette. */
void set_priority_layer_four_alt(void)
{
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x36u);
}

/* Map command that turns the last palette bank (thirty-two palettes) white and writes the K053251 layer
   register setting used for the flash. */
uint32_t fill_palette_with_white(void)
{
	uint32_t colour = 0, palette_fill_end = 0;

	colour = 0x7FFF7FFFu;
	palette_fill_end = fill_palette_range(colour);
	io_write8(PRIORITY_5C0713, 0xCu);
	io_write8(PRIORITY_5C0715, 0x36u);
	return palette_fill_end;
}

/* Map command that writes the third fixed K053251 layer register setting, the one a rider spawn also
   uses, without touching any palette. */
void set_priority_layer_four_max(void)
{
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x3Fu);
}

/* Fills the thirty-two palettes of the last palette RAM bank with one colour value in every entry and
   returns the end address. */
uint32_t fill_palette_range(uint32_t colour)
{
	uint16_t count = 0;
	uint32_t palette_write_addr = 0;
	uint16_t remaining_palettes = 0;

	palette_write_addr = PALETTE_RAM + 0xC00u;
	count = 0x1Fu;
	do
	{
		io_write32(palette_write_addr, colour);
		palette_write_addr += 4u;
		io_write32(palette_write_addr, colour);
		palette_write_addr += 4u;
		io_write32(palette_write_addr, colour);
		palette_write_addr += 4u;
		io_write32(palette_write_addr, colour);
		palette_write_addr += 4u;
		io_write32(palette_write_addr, colour);
		palette_write_addr += 4u;
		io_write32(palette_write_addr, colour);
		palette_write_addr += 4u;
		io_write32(palette_write_addr, colour);
		palette_write_addr += 4u;
		io_write32(palette_write_addr, colour);
		remaining_palettes = count - 1u;
		count = remaining_palettes;
		palette_write_addr += 4u;
	} while (remaining_palettes != 0xFFFFu);
	return palette_write_addr;
}

/* Starts a palette fade like start_palette_fade, but each entry's palette RAM address comes from
   read_palette_record_entry: for every listed palette it stores the address and, per colour, the current
   red, green and blue levels with their per-frame steps toward the target, and sets palette_blend_steps. */
void start_palette_fade_from_records(uint32_t source, uint32_t *p_count, uint32_t *p_palette_offset, uint32_t *p_result, uint32_t *p_palette_ram_address)
{
	uint16_t count = (uint16_t)*p_count;
	uint16_t palette_offset = (uint16_t)*p_palette_offset;
	uint16_t blue_level = 0, count_2 = 0, current_red = 0, fade_shift = 0, green_or_blue_level = 0;
	uint32_t fade_buffer_ptr = 0, result = 0, source_read_cursor = 0, target_colours_ptr = 0;
	uint16_t palette_count = 0, entry_count = 0, remaining_records = 0;
	uint32_t red_start_ptr = 0, red_step_ptr = 0, green_start_ptr = 0, green_step_ptr = 0, blue_start_ptr = 0, blue_step_ptr = 0;

	result = clear_fade_buffer_slots(result);
	palette_count = mem_read16(source);
	count_2 = palette_count;
	source += 2u;
	if (palette_count != 0u)
	{
		count_2--;
		fade_shift = mem_read16(source);
		probe_y_0_15 = fade_shift;
		palette_blend_steps = m68k_shift(M68K_LSL, 1u, fade_shift & 0x3Fu, 0u, 16);
		source_read_cursor = source + 2u;
		fade_buffer_ptr = TILE_SLOT_ADDRESS(0);
		do
		{
			read_palette_record_entry(&source_read_cursor, p_palette_ram_address);
			target_colours_ptr = mem_read32(source_read_cursor);
			mem_write32(fade_buffer_ptr, *p_palette_ram_address);
			count = 0xFu;
			source_read_cursor += 4u;
			fade_buffer_ptr += 4u;
			do
			{
				result = mem_read16(target_colours_ptr);
				fetch_x_offset_0_7 = result;
				palette_offset = mem_read16(*p_palette_ram_address);
				ground_distance_0_7 = palette_offset;
				current_red = (palette_offset << 8) & 0x1F00u;
				red_start_ptr = fade_buffer_ptr;
				fade_buffer_ptr += 2u;
				mem_write16(red_start_ptr, current_red);
				red_step_ptr = fade_buffer_ptr;
				fade_buffer_ptr += 2u;
				mem_write16(red_step_ptr, m68k_shift(M68K_ASR, (uint16_t)(((result << 8) & 0x1F00u) - current_red), fade_shift & 0x3Fu, 0u, 16));
				green_or_blue_level = (palette_offset << 3) & 0x1F00u;
				green_start_ptr = fade_buffer_ptr;
				fade_buffer_ptr += 2u;
				mem_write16(green_start_ptr, green_or_blue_level);
				green_step_ptr = fade_buffer_ptr;
				fade_buffer_ptr += 2u;
				mem_write16(green_step_ptr, m68k_shift(M68K_ASR, (uint16_t)(((result << 3) & 0x1F00u) - green_or_blue_level), fade_shift & 0x3Fu, 0u, 16));
				blue_level = (palette_offset >> 2) & 0x1F00u;
				probe_tile_kind_0_15 = blue_level;
				blue_start_ptr = fade_buffer_ptr;
				fade_buffer_ptr += 2u;
				mem_write16(blue_start_ptr, blue_level);
				blue_step_ptr = fade_buffer_ptr;
				fade_buffer_ptr += 2u;
				mem_write16(blue_step_ptr, m68k_shift(M68K_ASR, (uint16_t)(((result >> 2) & 0x1F00u) - blue_level), fade_shift & 0x3Fu, 0u, 16));
				entry_count = count - 1u;
				count = entry_count;
				probe_tile_number_8_15 = count;
				target_colours_ptr += 2u;
				*p_palette_ram_address += 2u;
			} while (entry_count != 0xFFFFu);
			remaining_records = count_2 - 1u;
			count_2 = remaining_records;
		} while (remaining_records != 0xFFFFu);
	}
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_palette_offset = (*p_palette_offset & 0xFFFF0000u) | palette_offset;
	*p_result = (*p_result & 0xFFFF0000u) | (result & 0xFFFFu);
}

/* Reads a fade record's palette word, asks the protection chip to translate it into a palette number,
   and returns the palette RAM address as the bank base chosen by the word's bank bits plus that number
   times the palette size, advancing the record pointer. */
void read_palette_record_entry(uint32_t *p_record_pointer, uint32_t *p_palette_ram_address)
{
	*p_palette_ram_address = TABLE32(palette_banks_05c358, (mem_read16(*p_record_pointer) & 0x700u) >> 6);
	protection_argument = mem_read16(*p_record_pointer);
	protection_command = 0x6007u;
	*p_palette_ram_address += (int16_t)(io_read16(PROTECTION_1C0800) << 5);
	*p_record_pointer += 2u;
}

/* Empties the palette fade buffer by zeroing the palette address that starts each of its six slots, like
   clear_palette_fade_buffer. */
uint32_t clear_fade_buffer_slots(uint32_t count)
{
	uint32_t empty_address = 0, fade_slot_ptr = 0;
	uint16_t remaining_slots = 0;

	fade_slot_ptr = TILE_SLOT_ADDRESS(0);
	count = (count & ~0xFFFFu) | 5u;
	empty_address = 0u;
	do
	{
		mem_write32(fade_slot_ptr, empty_address);
		fade_slot_ptr += 0xC4u;
		remaining_slots = count - 1u;
		count = (count & ~0xFFFFu) | remaining_slots;
	} while (remaining_slots != 0xFFFFu);
	fetch_x_offset_0_7 = count;
	return count;
}

/* Copies one fixed palette record, which sets all four of the first palette banks, into palette RAM;
   called once the stage's screen is ready. */
void load_stage_palette(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0;

	record = palette_record_00dea4_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_2, &ignored_3);
}
