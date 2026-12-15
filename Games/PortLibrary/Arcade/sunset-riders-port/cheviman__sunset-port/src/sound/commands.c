/**
 *    Name:        commands.c
 *    Description: the 68000's sound commands: their dispatch and the starts of the music's and the effects' tracks
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the Z80 sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#include "sound.h"

/* Handles a command of the 68000: 0 stops everything (stop_everything); 01-71 start a sound, the music's
   or an effect's, on the channel its kind names (FM or PCM), unless one of a higher priority is playing
   there; 72-7F do nothing; FA clears the flag at F68E and FB sets it; FC waits and starts the program
   again (sound_main); FD and up are handled further on. */
void sound_command(uint8_t command, uint16_t *p_handed_back_pair, uint16_t *p_sound_entry, uint16_t *p_pcm_channel)
{
	uint8_t a = 0, b = 0, c = 0, command_number = 0, count = 0, incoming_command_copy = 0, priority = 0, priority_step = 0, record_priority = 0, register_number = 0, register_value = 0, release_byte = 0, sound = 0, sound_entry_byte = 0;
	uint16_t channel = 0, channel_record = 0, fm_channel_record = 0, hl = 0, ignored16 = 0, rom_byte = 0;
	uint16_t saved_hl = 0;
	uint8_t first_bank_page_counter = 0, second_bank_page_counter = 0, third_bank_page_counter = 0, fourth_bank_page_counter = 0, fifth_bank_page_counter = 0, sixth_bank_page_counter = 0, seventh_bank_page_counter = 0, eighth_bank_page_counter = 0, ninth_bank_page_counter = 0, tenth_bank_page_counter = 0, eleventh_bank_page_counter = 0, twelfth_bank_page_counter = 0, thirteenth_bank_page_counter = 0, fourteenth_bank_page_counter = 0, fifteenth_bank_page_counter = 0, sixteenth_bank_page_counter = 0, first_effect_pcm_priority = 0, first_effect_fm_priority = 0;
	uint16_t command_kind = 0;

	b = (uint8_t)(*p_handed_back_pair >> 8);
	z80_block(33);
	c = command;
	a_alt = command;
	incoming_command_copy = c;
	*p_sound_entry &= 0xFFu;
	if (incoming_command_copy == 0u)
	{
		stop_everything(p_handed_back_pair, p_sound_entry);
		return;
	}
	z80_block(10);
	if ((int8_t)incoming_command_copy < 0)
	{
		z80_block(14);
		if (incoming_command_copy == 0xFAu)
		{
			z80_block(27);
			stereo_panning_enabled = 0u;
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			return;
		}
		z80_cycles(5);
		z80_block(14);
		if (incoming_command_copy == 0xFBu)
		{
			z80_block(23);
			stereo_panning_enabled = incoming_command_copy;
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			return;
		}
		z80_cycles(5);
		z80_block(17);
		if (incoming_command_copy == 0xFCu)
		{
			z80_block(118);
			z80_write8(PCM_FA03, 0u);
			a_alt = 0x84u;
			z80_write8(PCM_FA2F, 1u);
			hl = 0u;
			z80_write8(PCM_FA0C, 0u);
			z80_write8(PCM_FA0D, 0u);
			z80_write8(PCM_FA0E, 0u);
			count = 0u;
			c = 0u;
			rom_byte = 0u;
			for (;;)
			{
				z80_block(30);
				if (z80_read8(PCM_FA00) == 0xFFu)
				{
					sound_main(p_handed_back_pair, p_sound_entry);
					return;
				}
				for (;;)
				{
					z80_block(36);
					*p_sound_entry = z80_read8(PCM_FA2E);
					hl += *p_sound_entry;
					count--;
					if (count == 0u)
						break;
					z80_cycles(5);
				}
				z80_block(11);
				first_bank_page_counter = c;
				c = first_bank_page_counter - 1u;
				if (first_bank_page_counter == 1u)
					break;
				z80_cycles(5);
			}
			z80_block(20);
			z80_write8(PCM_FA0E, 1u);
			for (;;)
			{
				z80_block(30);
				if (z80_read8(PCM_FA00) == 0xFFu)
				{
					sound_main(p_handed_back_pair, p_sound_entry);
					return;
				}
				for (;;)
				{
					z80_block(36);
					*p_sound_entry = z80_read8(PCM_FA2E);
					hl += *p_sound_entry;
					count--;
					if (count == 0u)
						break;
					z80_cycles(5);
				}
				z80_block(11);
				second_bank_page_counter = c;
				c = second_bank_page_counter - 1u;
				if (second_bank_page_counter == 1u)
					break;
				z80_cycles(5);
			}
			z80_block(20);
			z80_write8(PCM_FA0E, 2u);
			for (;;)
			{
				z80_block(30);
				if (z80_read8(PCM_FA00) == 0xFFu)
				{
					sound_main(p_handed_back_pair, p_sound_entry);
					return;
				}
				for (;;)
				{
					z80_block(36);
					*p_sound_entry = z80_read8(PCM_FA2E);
					hl += *p_sound_entry;
					count--;
					if (count == 0u)
						break;
					z80_cycles(5);
				}
				z80_block(11);
				third_bank_page_counter = c;
				c = third_bank_page_counter - 1u;
				if (third_bank_page_counter == 1u)
					break;
				z80_cycles(5);
			}
			z80_block(20);
			z80_write8(PCM_FA0E, 3u);
			for (;;)
			{
				z80_block(30);
				if (z80_read8(PCM_FA00) == 0xFFu)
				{
					sound_main(p_handed_back_pair, p_sound_entry);
					return;
				}
				for (;;)
				{
					z80_block(36);
					*p_sound_entry = z80_read8(PCM_FA2E);
					hl += *p_sound_entry;
					count--;
					if (count == 0u)
						break;
					z80_cycles(5);
				}
				z80_block(11);
				fourth_bank_page_counter = c;
				c = fourth_bank_page_counter - 1u;
				if (fourth_bank_page_counter == 1u)
					break;
				z80_cycles(5);
			}
			z80_block(20);
			z80_write8(PCM_FA0E, 4u);
			for (;;)
			{
				z80_block(30);
				if (z80_read8(PCM_FA00) == 0xFFu)
				{
					sound_main(p_handed_back_pair, p_sound_entry);
					return;
				}
				for (;;)
				{
					z80_block(36);
					*p_sound_entry = z80_read8(PCM_FA2E);
					hl += *p_sound_entry;
					count--;
					if (count == 0u)
						break;
					z80_cycles(5);
				}
				z80_block(11);
				fifth_bank_page_counter = c;
				c = fifth_bank_page_counter - 1u;
				if (fifth_bank_page_counter == 1u)
					break;
				z80_cycles(5);
			}
			z80_block(20);
			z80_write8(PCM_FA0E, 5u);
			for (;;)
			{
				z80_block(30);
				if (z80_read8(PCM_FA00) == 0xFFu)
				{
					sound_main(p_handed_back_pair, p_sound_entry);
					return;
				}
				for (;;)
				{
					z80_block(36);
					*p_sound_entry = z80_read8(PCM_FA2E);
					hl += *p_sound_entry;
					count--;
					if (count == 0u)
						break;
					z80_cycles(5);
				}
				z80_block(11);
				sixth_bank_page_counter = c;
				c = sixth_bank_page_counter - 1u;
				if (sixth_bank_page_counter == 1u)
					break;
				z80_cycles(5);
			}
			z80_block(20);
			z80_write8(PCM_FA0E, 6u);
			for (;;)
			{
				z80_block(30);
				if (z80_read8(PCM_FA00) == 0xFFu)
				{
					sound_main(p_handed_back_pair, p_sound_entry);
					return;
				}
				for (;;)
				{
					z80_block(36);
					*p_sound_entry = z80_read8(PCM_FA2E);
					hl += *p_sound_entry;
					count--;
					if (count == 0u)
						break;
					z80_cycles(5);
				}
				z80_block(11);
				seventh_bank_page_counter = c;
				c = seventh_bank_page_counter - 1u;
				if (seventh_bank_page_counter == 1u)
					break;
				z80_cycles(5);
			}
			z80_block(20);
			z80_write8(PCM_FA0E, 7u);
			for (;;)
			{
				z80_block(30);
				if (z80_read8(PCM_FA00) == 0xFFu)
				{
					sound_main(p_handed_back_pair, p_sound_entry);
					return;
				}
				for (;;)
				{
					z80_block(36);
					*p_sound_entry = z80_read8(PCM_FA2E);
					hl += *p_sound_entry;
					count--;
					if (count == 0u)
						break;
					z80_cycles(5);
				}
				z80_block(11);
				eighth_bank_page_counter = c;
				c = eighth_bank_page_counter - 1u;
				if (eighth_bank_page_counter == 1u)
					break;
				z80_cycles(5);
			}
			z80_block(20);
			z80_write8(PCM_FA0E, 8u);
			for (;;)
			{
				z80_block(30);
				if (z80_read8(PCM_FA00) == 0xFFu)
				{
					sound_main(p_handed_back_pair, p_sound_entry);
					return;
				}
				for (;;)
				{
					z80_block(36);
					*p_sound_entry = z80_read8(PCM_FA2E);
					hl += *p_sound_entry;
					count--;
					if (count == 0u)
						break;
					z80_cycles(5);
				}
				z80_block(11);
				ninth_bank_page_counter = c;
				c = ninth_bank_page_counter - 1u;
				if (ninth_bank_page_counter == 1u)
					break;
				z80_cycles(5);
			}
			z80_block(20);
			z80_write8(PCM_FA0E, 9u);
			for (;;)
			{
				z80_block(30);
				if (z80_read8(PCM_FA00) == 0xFFu)
				{
					sound_main(p_handed_back_pair, p_sound_entry);
					return;
				}
				for (;;)
				{
					z80_block(36);
					*p_sound_entry = z80_read8(PCM_FA2E);
					hl += *p_sound_entry;
					count--;
					if (count == 0u)
						break;
					z80_cycles(5);
				}
				z80_block(11);
				tenth_bank_page_counter = c;
				c = tenth_bank_page_counter - 1u;
				if (tenth_bank_page_counter == 1u)
					break;
				z80_cycles(5);
			}
			z80_block(20);
			z80_write8(PCM_FA0E, 0xAu);
			for (;;)
			{
				z80_block(30);
				if (z80_read8(PCM_FA00) == 0xFFu)
				{
					sound_main(p_handed_back_pair, p_sound_entry);
					return;
				}
				for (;;)
				{
					z80_block(36);
					*p_sound_entry = z80_read8(PCM_FA2E);
					hl += *p_sound_entry;
					count--;
					if (count == 0u)
						break;
					z80_cycles(5);
				}
				z80_block(11);
				eleventh_bank_page_counter = c;
				c = eleventh_bank_page_counter - 1u;
				if (eleventh_bank_page_counter == 1u)
					break;
				z80_cycles(5);
			}
			z80_block(20);
			z80_write8(PCM_FA0E, 0xBu);
			for (;;)
			{
				z80_block(30);
				if (z80_read8(PCM_FA00) == 0xFFu)
				{
					sound_main(p_handed_back_pair, p_sound_entry);
					return;
				}
				for (;;)
				{
					z80_block(36);
					*p_sound_entry = z80_read8(PCM_FA2E);
					hl += *p_sound_entry;
					count--;
					if (count == 0u)
						break;
					z80_cycles(5);
				}
				z80_block(11);
				twelfth_bank_page_counter = c;
				c = twelfth_bank_page_counter - 1u;
				if (twelfth_bank_page_counter == 1u)
					break;
				z80_cycles(5);
			}
			z80_block(20);
			z80_write8(PCM_FA0E, 0xCu);
			for (;;)
			{
				z80_block(30);
				if (z80_read8(PCM_FA00) == 0xFFu)
				{
					sound_main(p_handed_back_pair, p_sound_entry);
					return;
				}
				for (;;)
				{
					z80_block(36);
					*p_sound_entry = z80_read8(PCM_FA2E);
					hl += *p_sound_entry;
					count--;
					if (count == 0u)
						break;
					z80_cycles(5);
				}
				z80_block(11);
				thirteenth_bank_page_counter = c;
				c = thirteenth_bank_page_counter - 1u;
				if (thirteenth_bank_page_counter == 1u)
					break;
				z80_cycles(5);
			}
			z80_block(20);
			z80_write8(PCM_FA0E, 0xDu);
			for (;;)
			{
				z80_block(30);
				if (z80_read8(PCM_FA00) == 0xFFu)
				{
					sound_main(p_handed_back_pair, p_sound_entry);
					return;
				}
				for (;;)
				{
					z80_block(36);
					*p_sound_entry = z80_read8(PCM_FA2E);
					hl += *p_sound_entry;
					count--;
					if (count == 0u)
						break;
					z80_cycles(5);
				}
				z80_block(11);
				fourteenth_bank_page_counter = c;
				c = fourteenth_bank_page_counter - 1u;
				if (fourteenth_bank_page_counter == 1u)
					break;
				z80_cycles(5);
			}
			z80_block(20);
			z80_write8(PCM_FA0E, 0xEu);
			for (;;)
			{
				z80_block(30);
				if (z80_read8(PCM_FA00) == 0xFFu)
				{
					sound_main(p_handed_back_pair, p_sound_entry);
					return;
				}
				for (;;)
				{
					z80_block(36);
					*p_sound_entry = z80_read8(PCM_FA2E);
					hl += *p_sound_entry;
					count--;
					if (count == 0u)
						break;
					z80_cycles(5);
				}
				z80_block(11);
				fifteenth_bank_page_counter = c;
				c = fifteenth_bank_page_counter - 1u;
				if (fifteenth_bank_page_counter == 1u)
					break;
				z80_cycles(5);
			}
			z80_block(20);
			z80_write8(PCM_FA0E, 0xFu);
			for (;;)
			{
				z80_block(30);
				if (z80_read8(PCM_FA00) == 0xFFu)
				{
					sound_main(p_handed_back_pair, p_sound_entry);
					return;
				}
				for (;;)
				{
					z80_block(36);
					*p_sound_entry = z80_read8(PCM_FA2E);
					hl += *p_sound_entry;
					count--;
					if (count == 0u)
						break;
					z80_cycles(5);
				}
				z80_block(11);
				sixteenth_bank_page_counter = c;
				c = sixteenth_bank_page_counter - 1u;
				if (sixteenth_bank_page_counter == 1u)
					break;
				z80_cycles(5);
			}
			z80_block(38);
			z80_write8(PCM_FA2F, 2u);
			if (hl >> 8 != 0xB9u)
				z80_cycles(5);
			else
			{
				z80_block(18);
				if ((uint8_t)hl != 0x9Au)
					z80_cycles(5);
				else
				{
					z80_block(16);
					a_alt = a_alt & ~4u;
				}
			}
			z80_block(21);
			a = a_alt;
			z80_write8(PCM_FA03, a);
			a_alt = a;
			sound_main(p_handed_back_pair, p_sound_entry);
			return;
		}
		z80_block(17);
		if (incoming_command_copy == 0xFDu)
		{
			z80_block(50);
			fade_step_countdown = 0x1Au;
			fast_fade_flag = 1u;
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			return;
		}
		z80_block(17);
		if (incoming_command_copy == 0xFEu)
		{
			z80_block(47);
			fade_step_countdown = 0x2Cu;
			fast_fade_flag = 0u;
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			return;
		}
		z80_block(17);
		if (incoming_command_copy == 0xF9u)
		{
			z80_block(506);
			z80_write8(PCM_FA28, 0u);
			voice_key_and_reverse_copy = 0u;
			fm_level_offset = 0u;
			fm_level_offset_sign = 0u;
			pcm_volume_offset_low = 0u;
			pcm_volume_offset_high = 0u;
			global_transpose = 0u;
			tempo_divider_reload = 0u;
			tempo_divider_counter = 0u;
			tempo_skip_flag = 0u;
			fade_step_countdown = 0u;
			fade_unused_flag_before = 0u;
			fm_fade_attenuation = 0u;
			fade_step_count = 0u;
			fade_unused_flag_after = 0u;
			global_transpose = 0u;
			current_voice_mask = 0u;
			fast_fade_flag = 0u;
			CHANNEL(FM_0)->priority = 0u;
			CHANNEL(FM_0)->sound = 0u;
			CHANNEL(FM_1)->priority = 0u;
			CHANNEL(FM_1)->sound = 0u;
			CHANNEL(FM_2)->priority = 0u;
			CHANNEL(FM_2)->sound = 0u;
			CHANNEL(FM_3)->priority = 0u;
			CHANNEL(FM_3)->sound = 0u;
			CHANNEL(FM_4)->priority = 0u;
			CHANNEL(FM_4)->sound = 0u;
			CHANNEL(FM_5)->priority = 0u;
			CHANNEL(FM_5)->sound = 0u;
			CHANNEL(FM_6)->priority = 0u;
			CHANNEL(FM_6)->sound = 0u;
			CHANNEL(FM_7)->priority = 0u;
			CHANNEL(FM_7)->sound = 0u;
			CHANNEL(PCM_0)->priority = 0u;
			CHANNEL(PCM_0)->sound = 0u;
			CHANNEL(PCM_1)->priority = 0u;
			CHANNEL(PCM_1)->sound = 0u;
			CHANNEL(PCM_2)->priority = 0u;
			CHANNEL(PCM_2)->sound = 0u;
			CHANNEL(PCM_3)->priority = 0u;
			CHANNEL(PCM_3)->sound = 0u;
			CHANNEL(PCM_SOUND_CHANNEL)->priority = 0u;
			CHANNEL(PCM_SOUND_CHANNEL)->sound = 0u;
			record_priority = 0u;
			*p_sound_entry = FM_F800;
			fm_channel_record = 0xF801u;
			command_number = 8u;
			register_value = 0u;
			write_fm_register(register_value, *p_sound_entry, fm_channel_record, command_number);
			z80_block(21);
			record_priority++;
			register_value = record_priority;
			write_fm_register(register_value, *p_sound_entry, fm_channel_record, command_number);
			z80_block(21);
			record_priority++;
			register_value = record_priority;
			write_fm_register(register_value, *p_sound_entry, fm_channel_record, command_number);
			z80_block(21);
			record_priority++;
			register_value = record_priority;
			write_fm_register(register_value, *p_sound_entry, fm_channel_record, command_number);
			z80_block(21);
			record_priority++;
			register_value = record_priority;
			write_fm_register(register_value, *p_sound_entry, fm_channel_record, command_number);
			z80_block(21);
			record_priority++;
			register_value = record_priority;
			write_fm_register(register_value, *p_sound_entry, fm_channel_record, command_number);
			z80_block(21);
			record_priority++;
			register_value = record_priority;
			write_fm_register(register_value, *p_sound_entry, fm_channel_record, command_number);
			z80_block(21);
			register_value = (uint8_t)(record_priority + 1u);
			write_fm_register(register_value, *p_sound_entry, fm_channel_record, command_number);
			z80_block(37);
			release_byte = CHANNEL(FM_0)->m1_release;
			*p_handed_back_pair = 0xDF00u;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_0)->c1_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_0)->m2_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_0)->c2_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_1)->m1_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_1)->c1_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_1)->m2_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_1)->c2_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_2)->m1_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_2)->c1_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_2)->m2_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_2)->c2_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_3)->m1_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_3)->c1_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_3)->m2_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_3)->c2_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_4)->m1_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_4)->c1_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_4)->m2_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_4)->c2_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_5)->m1_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_5)->c1_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_5)->m2_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_5)->c2_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_6)->m1_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_6)->c1_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_6)->m2_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_6)->c2_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_7)->m1_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_7)->c1_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_7)->m2_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			z80_block(30);
			release_byte = CHANNEL(FM_7)->c2_release;
			fm_write_when_ready(*p_sound_entry, fm_channel_record, p_handed_back_pair, &release_byte);
			priority_step = (uint8_t)(*p_handed_back_pair >> 8);
			z80_block(31);
			register_number = 0x38u;
			c = 0u;
			register_value = 0u;
			write_fm_register(register_value, *p_sound_entry, fm_channel_record, register_number);
			z80_block(21);
			register_number++;
			register_value = c;
			write_fm_register(register_value, *p_sound_entry, fm_channel_record, register_number);
			z80_block(21);
			register_number++;
			register_value = c;
			write_fm_register(register_value, *p_sound_entry, fm_channel_record, register_number);
			z80_block(21);
			register_number++;
			register_value = c;
			write_fm_register(register_value, *p_sound_entry, fm_channel_record, register_number);
			z80_block(21);
			register_number++;
			register_value = c;
			write_fm_register(register_value, *p_sound_entry, fm_channel_record, register_number);
			z80_block(21);
			register_number++;
			register_value = c;
			write_fm_register(register_value, *p_sound_entry, fm_channel_record, register_number);
			z80_block(21);
			register_number++;
			register_value = c;
			write_fm_register(register_value, *p_sound_entry, fm_channel_record, register_number);
			z80_block(21);
			register_number++;
			register_value = c;
			write_fm_register(register_value, *p_sound_entry, fm_channel_record, register_number);
			z80_block(10);
			*p_handed_back_pair = ((uint32_t)priority_step << 8) | c;
			return;
		}
		z80_block(12);
		if (incoming_command_copy >= 0x99u)
		{
			z80_cycles(6);
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			return;
		}
		z80_block(299);
		incoming_command_copy &= 0x7Fu;
		*p_sound_entry = (uint8_t)(((uint32_t)incoming_command_copy << 1) | (incoming_command_copy >> 7));
		*p_sound_entry = TABLE16(song_pointers, *p_sound_entry);
		fm_level_offset = 0u;
		fm_level_offset_sign = 0u;
		pcm_volume_offset_low = 0u;
		pcm_volume_offset_high = 0u;
		global_transpose = 0u;
		tempo_skip_flag = 0u;
		fade_step_countdown = 0u;
		fade_unused_flag_before = 0u;
		fm_fade_attenuation = 0u;
		fade_step_count = 0u;
		fade_unused_flag_after = 0u;
		global_transpose = 0u;
		current_voice_mask = 0u;
		fast_fade_flag = 0u;
		tempo_divider_reload = 0x16u;
		tempo_divider_counter = 0x16u;
		sound_entry_byte = z80_read8(*p_sound_entry);
		if (sound_entry_byte != 0u)
		{
			z80_block(17);
			if (sound_entry_byte != 1u)
			{
				z80_block(17);
				if (sound_entry_byte != 2u)
				{
					z80_block(17);
					if (sound_entry_byte != 3u)
					{
						z80_block(10);
						*p_handed_back_pair = ((uint32_t)b << 8) | c;
						return;
					}
					z80_block(34);
					channel_record = 0xF001u;
					*p_handed_back_pair = c;
					silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
					c = (uint8_t)*p_handed_back_pair;
					z80_block(34);
					channel_record = 0xF081u;
					*p_handed_back_pair = 0x100u | c;
					silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
					c = (uint8_t)*p_handed_back_pair;
					z80_block(34);
					channel_record = 0xF101u;
					*p_handed_back_pair = 0x200u | c;
					silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
					c = (uint8_t)*p_handed_back_pair;
					z80_block(34);
					channel_record = 0xF181u;
					*p_handed_back_pair = 0x300u | c;
					silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
					c = (uint8_t)*p_handed_back_pair;
					z80_block(34);
					channel_record = 0xF201u;
					*p_handed_back_pair = 0x400u | c;
					silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
					c = (uint8_t)*p_handed_back_pair;
					z80_block(34);
					channel_record = 0xF281u;
					*p_handed_back_pair = 0x500u | c;
					silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
					c = (uint8_t)*p_handed_back_pair;
					z80_block(34);
					channel_record = unk_F301_ADDRESS;
					*p_handed_back_pair = 0x600u | c;
					silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
					c = (uint8_t)*p_handed_back_pair;
					z80_block(34);
					channel_record = unk_F381_ADDRESS;
					*p_handed_back_pair = 0x700u | c;
					silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
					c = (uint8_t)*p_handed_back_pair;
					z80_block(34);
					channel = 0xF401u;
					*p_sound_entry = start_channel_track((uint8_t)*p_handed_back_pair, *p_sound_entry, channel, *p_pcm_channel);
					z80_block(34);
					channel = 0xF481u;
					*p_sound_entry = start_channel_track((uint8_t)*p_handed_back_pair, *p_sound_entry, channel, *p_pcm_channel);
					z80_block(34);
					channel = 0xF501u;
					*p_sound_entry = start_channel_track((uint8_t)*p_handed_back_pair, *p_sound_entry, channel, *p_pcm_channel);
					z80_block(27);
					channel = unk_F581_ADDRESS;
					*p_handed_back_pair = 0x300u | c;
					*p_sound_entry = start_channel_track((uint8_t)*p_handed_back_pair, *p_sound_entry, channel, *p_pcm_channel);
					return;
				}
				z80_block(34);
				channel_record = 0xF001u;
				*p_handed_back_pair = c;
				silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
				c = (uint8_t)*p_handed_back_pair;
				z80_block(34);
				channel_record = 0xF081u;
				*p_handed_back_pair = 0x100u | c;
				silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
				c = (uint8_t)*p_handed_back_pair;
				z80_block(34);
				channel_record = 0xF101u;
				*p_handed_back_pair = 0x200u | c;
				silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
				c = (uint8_t)*p_handed_back_pair;
				z80_block(34);
				channel_record = 0xF181u;
				*p_handed_back_pair = 0x300u | c;
				silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
				c = (uint8_t)*p_handed_back_pair;
				z80_block(34);
				channel_record = 0xF201u;
				*p_handed_back_pair = 0x400u | c;
				silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
				c = (uint8_t)*p_handed_back_pair;
				z80_block(34);
				channel_record = 0xF281u;
				*p_handed_back_pair = 0x500u | c;
				silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
				c = (uint8_t)*p_handed_back_pair;
				z80_block(34);
				channel_record = unk_F301_ADDRESS;
				*p_handed_back_pair = 0x600u | c;
				silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
				c = (uint8_t)*p_handed_back_pair;
				z80_block(34);
				channel_record = unk_F381_ADDRESS;
				*p_handed_back_pair = 0x700u | c;
				silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
				c = (uint8_t)*p_handed_back_pair;
				z80_block(34);
				channel = 0xF401u;
				*p_sound_entry = start_channel_track((uint8_t)*p_handed_back_pair, *p_sound_entry, channel, *p_pcm_channel);
				z80_block(34);
				channel = 0xF481u;
				*p_sound_entry = start_channel_track((uint8_t)*p_handed_back_pair, *p_sound_entry, channel, *p_pcm_channel);
				z80_block(27);
				channel = 0xF501u;
				*p_handed_back_pair = 0x200u | c;
				*p_sound_entry = start_channel_track((uint8_t)*p_handed_back_pair, *p_sound_entry, channel, *p_pcm_channel);
				return;
			}
			z80_block(34);
			channel_record = 0xF001u;
			*p_handed_back_pair = c;
			silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
			c = (uint8_t)*p_handed_back_pair;
			z80_block(34);
			channel_record = 0xF081u;
			*p_handed_back_pair = 0x100u | c;
			silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
			c = (uint8_t)*p_handed_back_pair;
			z80_block(34);
			channel_record = 0xF101u;
			*p_handed_back_pair = 0x200u | c;
			silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
			c = (uint8_t)*p_handed_back_pair;
			z80_block(34);
			channel_record = 0xF181u;
			*p_handed_back_pair = 0x300u | c;
			silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
			c = (uint8_t)*p_handed_back_pair;
			z80_block(34);
			channel_record = 0xF201u;
			*p_handed_back_pair = 0x400u | c;
			silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
			c = (uint8_t)*p_handed_back_pair;
			z80_block(34);
			channel_record = 0xF281u;
			*p_handed_back_pair = 0x500u | c;
			silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
			c = (uint8_t)*p_handed_back_pair;
			z80_block(34);
			channel_record = unk_F301_ADDRESS;
			*p_handed_back_pair = 0x600u | c;
			silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
			c = (uint8_t)*p_handed_back_pair;
			z80_block(34);
			channel = 0xF401u;
			*p_sound_entry = start_channel_track((uint8_t)*p_handed_back_pair, *p_sound_entry, channel, *p_pcm_channel);
			z80_block(34);
			channel = 0xF481u;
			*p_sound_entry = start_channel_track((uint8_t)*p_handed_back_pair, *p_sound_entry, channel, *p_pcm_channel);
			z80_block(27);
			channel = 0xF501u;
			*p_handed_back_pair = 0x200u | c;
			*p_sound_entry = start_channel_track((uint8_t)*p_handed_back_pair, *p_sound_entry, channel, *p_pcm_channel);
			return;
		}
		z80_block(34);
		channel_record = 0xF001u;
		*p_handed_back_pair = c;
		silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(34);
		channel_record = 0xF081u;
		*p_handed_back_pair = 0x100u | c;
		silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(34);
		channel_record = 0xF101u;
		*p_handed_back_pair = 0x200u | c;
		silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(34);
		channel_record = 0xF181u;
		*p_handed_back_pair = 0x300u | c;
		silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(34);
		channel_record = 0xF201u;
		*p_handed_back_pair = 0x400u | c;
		silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(34);
		channel_record = 0xF281u;
		*p_handed_back_pair = 0x500u | c;
		silence_fm_channel(channel_record, p_handed_back_pair, p_sound_entry);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(48);
		*p_pcm_channel = PCM_0;
		channel = 0xF401u;
		*p_sound_entry = start_channel_track((uint8_t)*p_handed_back_pair, *p_sound_entry, channel, *p_pcm_channel);
		z80_block(41);
		*p_pcm_channel = PCM_1;
		channel = 0xF481u;
		*p_handed_back_pair = 0x100u | c;
		*p_sound_entry = start_channel_track((uint8_t)*p_handed_back_pair, *p_sound_entry, channel, *p_pcm_channel);
		return;
	}
	z80_block(12);
	if (incoming_command_copy >= 0x72u)
	{
		z80_cycles(6);
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		return;
	}
	z80_block(175);
	b = (uint8_t)(*p_sound_entry >> 8);
	*p_sound_entry = (uint8_t)(((uint32_t)incoming_command_copy << 1) | (incoming_command_copy >> 7));
	*p_sound_entry = TABLE16(effect_pointers, *p_sound_entry);
	a = z80_read8(*p_sound_entry) & 0xFu;
	command_kind = ((uint32_t)b << 7) | a;
	a = z80_read8(*p_sound_entry) & ~0xFu;
	a = (a >> 1) | ((uint32_t)a << 7);
	a = (a >> 1) | ((uint32_t)a << 7);
	a = (a >> 1) | ((uint32_t)a << 7);
	b = (a >> 1) | ((uint32_t)a << 7);
	(*p_sound_entry)++;
	priority = z80_read8(*p_sound_entry);
	c = priority;
	switch (command_kind)
	{
	case 0:
		z80_block(36);
		channel = PCM_3;
		*p_pcm_channel = PCM_3;
		if (priority < CHANNEL(PCM_3)->priority)
		{
			z80_cycles(6);
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			return;
		}
		z80_block(10);
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, p_pcm_channel);
		return;
	case 15:
		z80_block(34);
		channel = PCM_2;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, p_pcm_channel);
		return;
	case 1:
		z80_block(31);
		a_alt = priority;
		sound = received_command;
		if (sound == 0x39u)
		{
			z80_cycles(5);
			z80_block(20);
			channel = PCM_3;
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, p_pcm_channel);
			return;
		}
		z80_block(24);
		channel = 0xF501u;
		if (sound == CHANNEL(PCM_2)->sound)
		{
			z80_cycles(5);
			z80_block(20);
			a_alt = sound;
			channel--;
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, p_pcm_channel);
			return;
		}
		z80_block(24);
		channel = unk_F581_ADDRESS;
		if (sound == CHANNEL(PCM_3)->sound)
		{
			z80_cycles(5);
			z80_block(20);
			a_alt = sound;
			channel--;
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, p_pcm_channel);
			return;
		}
		z80_block(18);
		sound = 0u;
		if (0u == CHANNEL(channel - 0x1u)->sound)
		{
			z80_cycles(5);
			z80_block(20);
			a_alt = sound;
			channel--;
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, p_pcm_channel);
			return;
		}
		z80_block(24);
		channel = 0xF501u;
		if (sound == CHANNEL(PCM_2)->sound)
		{
			z80_cycles(5);
			z80_block(20);
			a_alt = sound;
			channel--;
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, p_pcm_channel);
			return;
		}
		z80_block(37);
		priority = CHANNEL(channel - 0x1u)->priority;
		channel = PCM_3;
		if (CHANNEL(PCM_3)->priority <= priority)
			z80_cycles(5);
		else
		{
			z80_block(10);
			channel = PCM_2;
		}
		z80_block(16);
		first_effect_pcm_priority = priority;
		priority = a_alt;
		a_alt = first_effect_pcm_priority;
		if (priority < CHANNEL(channel)->priority)
		{
			z80_cycles(6);
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			return;
		}
		z80_block(10);
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, p_pcm_channel);
		return;
	case 2:
		z80_block(22);
		if (priority < CHANNEL(PCM_3)->priority)
		{
			z80_cycles(6);
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			return;
		}
		z80_block(22);
		channel = PCM_SOUND_CHANNEL;
		if (priority < CHANNEL(PCM_SOUND_CHANNEL)->priority)
		{
			z80_cycles(6);
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			return;
		}
		z80_block(17);
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, &ignored16);
		z80_block(20);
		channel = PCM_3;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, p_pcm_channel);
		return;
	case 3:
		z80_block(41);
		a_alt = priority;
		sound = received_command;
		channel = unk_F301_ADDRESS;
		if (sound == CHANNEL(FM_6)->sound)
		{
			z80_cycles(5);
			z80_block(20);
			a_alt = sound;
			channel--;
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
			return;
		}
		z80_block(24);
		channel = unk_F381_ADDRESS;
		if (sound == CHANNEL(FM_7)->sound)
		{
			z80_cycles(5);
			z80_block(20);
			a_alt = sound;
			channel--;
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
			return;
		}
		z80_block(18);
		sound = 0u;
		if (0u == CHANNEL(channel - 0x1u)->sound)
		{
			z80_cycles(5);
			z80_block(20);
			a_alt = sound;
			channel--;
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
			return;
		}
		z80_block(24);
		channel = unk_F301_ADDRESS;
		if (sound == CHANNEL(FM_6)->sound)
		{
			z80_cycles(5);
			z80_block(20);
			a_alt = sound;
			channel--;
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
			return;
		}
		z80_block(37);
		priority = CHANNEL(channel - 0x1u)->priority;
		channel = FM_7;
		if (CHANNEL(FM_7)->priority <= priority)
			z80_cycles(5);
		else
		{
			z80_block(10);
			channel = FM_6;
		}
		z80_block(16);
		first_effect_fm_priority = priority;
		priority = a_alt;
		a_alt = first_effect_fm_priority;
		if (priority < CHANNEL(channel)->priority)
		{
			z80_cycles(6);
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			return;
		}
		z80_block(10);
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		return;
	case 4:
		z80_block(27);
		channel = FM_6;
		if (priority < CHANNEL(FM_6)->priority)
		{
			z80_block(22);
			channel = FM_7;
			if (priority < CHANNEL(FM_7)->priority)
			{
				z80_cycles(6);
				*p_handed_back_pair = ((uint32_t)b << 8) | c;
				return;
			}
		}
		z80_block(27);
		priority = CHANNEL(PCM_3)->priority;
		if (priority != c)
		{
			z80_block(5);
			if (c <= priority)
			{
				z80_cycles(6);
				*p_handed_back_pair = ((uint32_t)b << 8) | c;
				return;
			}
		}
		z80_block(17);
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(20);
		channel = PCM_3;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, p_pcm_channel);
		return;
	case 5:
		z80_block(27);
		hl = PCM_3;
		if (priority < CHANNEL(PCM_3)->priority)
		{
			z80_block(22);
			hl = PCM_SOUND_CHANNEL;
			if (priority < CHANNEL(PCM_SOUND_CHANNEL)->priority)
			{
				z80_cycles(6);
				*p_handed_back_pair = ((uint32_t)b << 8) | c;
				return;
			}
		}
		z80_block(38);
		saved_hl = hl;
		channel = FM_6;
		if (priority < CHANNEL(FM_6)->priority)
		{
			z80_block(22);
			channel = FM_7;
			if (priority < CHANNEL(FM_7)->priority)
			{
				z80_cycles(6);
				sound_invalid_jump(saved_hl);
				*p_handed_back_pair = ((uint32_t)b << 8) | c;
				return;
			}
		}
		z80_block(17);
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(20);
		channel = saved_hl;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, p_pcm_channel);
		return;
	case 6:
		z80_block(22);
		if (priority < CHANNEL(PCM_3)->priority)
		{
			z80_cycles(6);
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			return;
		}
		z80_block(22);
		if (priority < CHANNEL(PCM_SOUND_CHANNEL)->priority)
		{
			z80_cycles(6);
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			return;
		}
		z80_block(27);
		channel = FM_6;
		if (CHANNEL(FM_6)->priority <= priority)
		{
			z80_block(17);
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
			b = (uint8_t)(*p_handed_back_pair >> 8);
			c = (uint8_t)*p_handed_back_pair;
			z80_block(27);
			channel = PCM_SOUND_CHANNEL;
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, &ignored16);
			z80_block(20);
			channel = PCM_3;
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, p_pcm_channel);
			return;
		}
		z80_block(22);
		channel = FM_7;
		if (priority < CHANNEL(FM_7)->priority)
		{
			z80_cycles(6);
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			return;
		}
		z80_block(17);
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(27);
		channel = PCM_SOUND_CHANNEL;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, &ignored16);
		z80_block(20);
		channel = PCM_3;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, p_pcm_channel);
		return;
	case 7:
		z80_block(24);
		if (priority < CHANNEL(FM_7)->priority)
		{
			z80_block(22);
			channel = FM_6;
			if (priority < CHANNEL(FM_6)->priority)
			{
				z80_cycles(6);
				*p_handed_back_pair = ((uint32_t)b << 8) | c;
				return;
			}
			z80_block(10);
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
			return;
		}
		z80_cycles(5);
		z80_block(24);
		channel = FM_6;
		if (priority < CHANNEL(FM_6)->priority)
		{
			z80_block(20);
			channel = FM_7;
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
			return;
		}
		z80_cycles(5);
		z80_block(17);
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(20);
		channel = FM_7;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		return;
	case 8:
		z80_block(22);
		if (priority < CHANNEL(PCM_3)->priority)
		{
			z80_cycles(6);
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			return;
		}
		z80_block(22);
		if (priority < CHANNEL(FM_7)->priority)
		{
			z80_cycles(6);
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			return;
		}
		z80_block(22);
		channel = FM_6;
		if (priority < CHANNEL(FM_6)->priority)
		{
			z80_cycles(6);
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			return;
		}
		z80_block(17);
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(27);
		channel = FM_7;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(20);
		channel = PCM_3;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, p_pcm_channel);
		return;
	case 9:
		z80_block(27);
		hl = PCM_3;
		if (priority < CHANNEL(PCM_3)->priority)
		{
			z80_block(22);
			hl = PCM_SOUND_CHANNEL;
			if (priority < CHANNEL(PCM_SOUND_CHANNEL)->priority)
			{
				z80_cycles(6);
				*p_handed_back_pair = ((uint32_t)b << 8) | c;
				return;
			}
		}
		z80_block(33);
		saved_hl = hl;
		if (priority < CHANNEL(FM_7)->priority)
		{
			z80_cycles(6);
			sound_invalid_jump(saved_hl);
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			return;
		}
		z80_block(22);
		channel = FM_6;
		if (priority < CHANNEL(FM_6)->priority)
		{
			z80_cycles(6);
			sound_invalid_jump(saved_hl);
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			return;
		}
		z80_block(17);
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(27);
		channel = FM_7;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(20);
		channel = saved_hl;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, p_pcm_channel);
		return;
	case 10:
		z80_block(22);
		if (priority < CHANNEL(PCM_3)->priority)
		{
			z80_cycles(6);
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			return;
		}
		z80_block(22);
		if (priority < CHANNEL(PCM_SOUND_CHANNEL)->priority)
		{
			z80_cycles(6);
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			return;
		}
		z80_block(22);
		if (priority < CHANNEL(FM_7)->priority)
		{
			z80_cycles(6);
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			return;
		}
		z80_block(22);
		channel = FM_6;
		if (priority < CHANNEL(FM_6)->priority)
		{
			z80_cycles(6);
			*p_handed_back_pair = ((uint32_t)b << 8) | c;
			return;
		}
		z80_block(17);
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(27);
		channel = FM_7;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(27);
		channel = PCM_SOUND_CHANNEL;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, &ignored16);
		z80_block(20);
		channel = PCM_3;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, p_pcm_channel);
		return;
	case 13:
	case 14:
		z80_block(27);
		channel = FM_0;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(27);
		channel = FM_1;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(27);
		channel = FM_2;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(27);
		channel = FM_3;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(27);
		channel = FM_4;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(27);
		channel = FM_5;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(27);
		channel = FM_6;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(27);
		channel = FM_7;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(27);
		channel = PCM_0;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, &ignored16);
		z80_block(27);
		channel = PCM_1;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, &ignored16);
		z80_block(27);
		channel = PCM_2;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, &ignored16);
		z80_block(20);
		channel = PCM_3;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, p_pcm_channel);
		return;
	case 11:
		z80_block(27);
		channel = PCM_0;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, &ignored16);
		z80_block(27);
		channel = PCM_1;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, &ignored16);
		z80_block(27);
		channel = PCM_2;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, &ignored16);
		z80_block(20);
		channel = PCM_3;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		pcm_sound_begin(*p_handed_back_pair, channel, p_sound_entry, p_pcm_channel);
		return;
	case 12:
		z80_block(27);
		channel = FM_0;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(27);
		channel = FM_1;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(27);
		channel = FM_2;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(27);
		channel = FM_3;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(27);
		channel = FM_4;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(27);
		channel = FM_5;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(27);
		channel = FM_6;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		b = (uint8_t)(*p_handed_back_pair >> 8);
		c = (uint8_t)*p_handed_back_pair;
		z80_block(20);
		channel = FM_7;
		*p_handed_back_pair = ((uint32_t)b << 8) | c;
		fm_effect_begin(channel, p_handed_back_pair, p_sound_entry, p_pcm_channel);
		return;
	}
}

/* Silences an FM channel: sets the four operators' release values and clears the channel record so its
   track stops playing. */
void silence_fm_channel(uint16_t channel_record, uint16_t *p_channel_and_sound, uint16_t *p_sound_entry)
{
	uint8_t register_number = 0;
	uint16_t bc = 0, channel_and_sound_pair = 0, channel_cursor = 0, entry_cursor = 0, hl = 0, restored_channel_pair = 0;
	uint16_t saved_bc = 0;
	uint16_t parked_channel_and_sound = 0, parked_sound_entry = 0, parked_channel = 0, alternate_pair_high = 0, fm_address_port = 0, fm_data_port = 0, kept_channel_and_sound = 0, kept_sound_entry = 0, kept_channel = 0, alternate_pair_with_channel = 0, parked_fm_address_port = 0, parked_fm_data_port = 0, entry_pointer = 0, parked_channel_cursor = 0;

	z80_block(39);
	register_number = 0x38u + (*p_channel_and_sound >> 8);
	parked_channel_and_sound = *p_channel_and_sound;
	channel_and_sound_pair = bc_alt;
	bc_alt = parked_channel_and_sound;
	parked_sound_entry = *p_sound_entry;
	entry_cursor = de_alt;
	de_alt = parked_sound_entry;
	parked_channel = channel_record;
	channel_cursor = hl_alt;
	hl_alt = parked_channel;
	channel_and_sound_pair &= ~0xFFu;
	write_fm_register((uint8_t)channel_and_sound_pair, entry_cursor, channel_cursor, register_number);
	z80_block(40);
	alternate_pair_high = channel_and_sound_pair;
	restored_channel_pair = bc_alt;
	fm_address_port = entry_cursor;
	fm_data_port = channel_cursor;
	kept_channel_and_sound = restored_channel_pair;
	bc_alt = kept_channel_and_sound;
	kept_sound_entry = de_alt;
	*p_sound_entry = fm_address_port;
	de_alt = kept_sound_entry;
	kept_channel = hl_alt;
	hl = fm_data_port;
	hl_alt = kept_channel;
	restored_channel_pair = alternate_pair_high | (restored_channel_pair >> 8);
	register_number = 8u;
	write_fm_register((uint8_t)restored_channel_pair, *p_sound_entry, hl, register_number);
	z80_block(185);
	alternate_pair_with_channel = restored_channel_pair;
	bc = bc_alt;
	bc_alt = alternate_pair_with_channel;
	parked_fm_address_port = *p_sound_entry;
	*p_sound_entry = de_alt;
	de_alt = parked_fm_address_port;
	parked_fm_data_port = hl;
	hl = hl_alt;
	hl_alt = parked_fm_data_port;
	z80_write8(hl, (uint8_t)bc);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 1u);
	hl++;
	z80_write8(hl, 0u);
	saved_bc = bc;
	entry_pointer = *p_sound_entry;
	*p_sound_entry = hl;
	hl = entry_pointer + 1u;
	bc = z80_read8(hl);
	hl++;
	bc = (bc | ((uint32_t)z80_read8(hl) << 8)) - 1u;
	parked_channel_cursor = *p_sound_entry;
	*p_sound_entry = hl;
	hl = parked_channel_cursor + 1u;
	z80_write8(hl, (uint8_t)bc);
	hl++;
	z80_write8(hl, bc >> 8);
	*p_channel_and_sound = saved_bc;
	register_number = 0xE0u + (*p_channel_and_sound >> 8);
	write_fm_chip_when_ready(p_channel_and_sound, p_sound_entry, &hl, &register_number);
	z80_block(24);
	register_number += 0x10u;
	write_fm_chip_when_ready(p_channel_and_sound, p_sound_entry, &hl, &register_number);
	z80_block(24);
	register_number -= 8u;
	write_fm_chip_when_ready(p_channel_and_sound, p_sound_entry, &hl, &register_number);
	z80_block(24);
	register_number += 0x10u;
	write_fm_chip_when_ready(p_channel_and_sound, p_sound_entry, &hl, &register_number);
	z80_block(410);
	hl = IN_PAGE(hl, (uint8_t)(0xCu + hl));
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl += 3u;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	z80_write8(hl, 0u);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl += 3u;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl = IN_PAGE(hl, (uint8_t)(6u + hl));
	z80_write8(hl, 1u);
	for (uint32_t repeat = 0; repeat < 12u; repeat++)
	{
		hl++;
		z80_write8(hl, 0u);
	}
	z80_write8((uint16_t)(hl + 1u), 0u);
}

/* Starts a track on a channel: marks the channel active, stores the track pointer read from the given
   table entry, clears the channel's registers and the second channel's pan override, and returns the
   pointer just past the entry it read. */
uint16_t start_channel_track(uint8_t sound, uint16_t sound_entry, uint16_t channel, uint16_t channel_2)
{
	uint8_t track_pointer_low = 0;
	uint16_t entry_cursor = 0, entry_read_pointer = 0;
	uint16_t parked_sound_entry = 0, track_pointer_less_one = 0, parked_channel_cursor = 0;

	z80_block(601);
	CHANNEL(channel - 0x1u)->sound = sound;
	channel++;
	CHANNEL(channel - 0x2u)->flags = 0u;
	channel++;
	CHANNEL(channel - 0x3u)->stretch_period = 0u;
	channel++;
	AS8(CHANNEL(channel - 0x4u)->wait) = 1u;
	channel++;
	AT8(CHANNEL(channel - 0x5u)->wait, 1) = 0u;
	parked_sound_entry = sound_entry;
	entry_cursor = channel;
	entry_read_pointer = parked_sound_entry + 1u;
	track_pointer_low = z80_read8(entry_read_pointer);
	entry_read_pointer++;
	track_pointer_less_one = (((uint32_t)z80_read8(entry_read_pointer) << 8) | track_pointer_low) - 1u;
	parked_channel_cursor = entry_cursor;
	sound_entry = entry_read_pointer;
	channel = parked_channel_cursor + 1u;
	AS8(CHANNEL(channel - 0x6u)->track) = track_pointer_less_one;
	channel++;
	AT8(CHANNEL(channel - 0x7u)->track, 1) = track_pointer_less_one >> 8;
	channel = IN_PAGE(channel, (uint8_t)(0x12u + channel));
	z80_write8(channel, 0u);
	channel++;
	z80_write8(channel, 0u);
	channel++;
	z80_write8(channel, 0u);
	channel++;
	z80_write8(channel, 0u);
	channel += 3u;
	z80_write8(channel, 0u);
	channel = IN_PAGE(channel, (uint8_t)(channel + 1u));
	z80_write8(channel, 0u);
	channel = IN_PAGE(channel, (uint8_t)(channel + 1u));
	z80_write8(channel, channel >> 8);
	channel++;
	z80_write8(channel, 0u);
	channel++;
	z80_write8(channel, 0u);
	channel++;
	z80_write8(channel, 0u);
	channel += 4u;
	z80_write8(channel, 0u);
	channel++;
	z80_write8(channel, 0u);
	channel++;
	z80_write8(channel, 0u);
	channel++;
	z80_write8(channel, 0u);
	channel++;
	z80_write8(channel, 0u);
	channel = IN_PAGE(channel, (uint8_t)(0xDu + channel));
	for (uint32_t repeat = 0; repeat < 10u; repeat++)
	{
		z80_write8(channel, 0u);
		channel++;
	}
	z80_write8(channel, 1u);
	channel++;
	z80_write8(channel, 0u);
	z80_write8((uint16_t)(channel + 1u), 0u);
	CHANNEL(channel_2)->track_pan = 0u;
	return sound_entry;
}

/* Starts an FM sound effect in the record HL names: clears the YM2151 channel's LFO sensitivity
   (register 38 plus the channel), stores the effect's priority, sound number and priority step, sets the
   record's flags to effect mode and its tick timer to 1, takes the track from the sound's table entry
   and clears the rest of the record; sound 3C starts sound 64 as well. */
void fm_effect_begin(uint16_t channel, uint16_t *p_step_and_priority, uint16_t *p_sound_entry, uint16_t *p_pcm_channel)
{
	uint32_t carry = 0;
	uint8_t command = 0, received_command_copy = 0;
	uint16_t bc = 0, channel_cursor = 0, de = 0, entry_cursor = 0, hl = 0, record_step_and_priority = 0, restored_channel_pair = 0, restored_entry_pair = 0;
	uint16_t saved_restored_channel_pair = 0;
	uint16_t parked_step_and_priority = 0, parked_sound_entry = 0, parked_channel = 0, alternate_pair = 0, fm_address_port = 0, fm_data_port = 0, entry_pointer = 0, parked_channel_cursor = 0, kept_step_and_priority = 0;

	z80_block(58);
	carry = (uint8_t)channel >> 7;
	command = ((((uint32_t)(channel >> 8) << 1) | carry) & 7u) + 0x38u;
	parked_step_and_priority = *p_step_and_priority;
	record_step_and_priority = bc_alt;
	bc_alt = parked_step_and_priority;
	parked_sound_entry = *p_sound_entry;
	entry_cursor = de_alt;
	de_alt = parked_sound_entry;
	parked_channel = channel;
	channel_cursor = hl_alt;
	hl_alt = parked_channel;
	record_step_and_priority &= ~0xFFu;
	write_fm_register((uint8_t)record_step_and_priority, entry_cursor, channel_cursor, command);
	z80_block(686);
	alternate_pair = record_step_and_priority;
	restored_channel_pair = bc_alt;
	bc_alt = alternate_pair;
	fm_address_port = entry_cursor;
	restored_entry_pair = de_alt;
	de_alt = fm_address_port;
	fm_data_port = channel_cursor;
	hl = hl_alt;
	hl_alt = fm_data_port;
	z80_write8(hl, (uint8_t)restored_channel_pair);
	hl++;
	received_command_copy = received_command;
	z80_write8(hl, received_command_copy);
	a_alt = received_command_copy;
	hl++;
	z80_write8(hl, 1u);
	hl++;
	z80_write8(hl, restored_channel_pair >> 8);
	hl += 2u;
	z80_write8(hl, 1u);
	saved_restored_channel_pair = restored_channel_pair;
	entry_pointer = restored_entry_pair;
	de = hl;
	hl = entry_pointer + 1u;
	bc = z80_read8(hl);
	hl++;
	bc = (bc | ((uint32_t)z80_read8(hl) << 8)) - 1u;
	parked_channel_cursor = de;
	*p_sound_entry = hl;
	hl = parked_channel_cursor + 1u;
	z80_write8(hl, (uint8_t)bc);
	hl++;
	z80_write8(hl, bc >> 8);
	*p_step_and_priority = saved_restored_channel_pair;
	hl = IN_PAGE(hl, (uint8_t)(0xFu + hl));
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl += 3u;
	for (uint32_t repeat = 0; repeat < 9u; repeat++)
	{
		z80_write8(hl, 0u);
		hl++;
	}
	z80_write8(hl, 0u);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	z80_write8(hl, 0u);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	z80_write8(hl, 0u);
	hl += 3u;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl = IN_PAGE(hl, (uint8_t)(6u + hl));
	z80_write8(hl, 1u);
	for (uint32_t repeat = 0; repeat < 10u; repeat++)
	{
		hl++;
		z80_write8(hl, 0u);
	}
	z80_write8((uint16_t)(hl + 1u), 0u);
	if (received_command != 0x3Cu)
	{
		z80_cycles(6);
		return;
	}
	z80_block(54);
	command = 0x64u;
	received_command = 0x64u;
	kept_step_and_priority = *p_step_and_priority;
	*p_step_and_priority = bc_alt;
	bc_alt = kept_step_and_priority;
	*p_sound_entry = de_alt;
	de_alt = FM_F800;
	hl_alt = 0xF801u;
	sound_command(command, p_step_and_priority, p_sound_entry, p_pcm_channel);
}

/* Starts a PCM sound in the PCM sound player's record (F600): keeps its priority, sound number, priority
   step and the record that describes it, and clears the track's pan; sounds 06, 10, 1F, 3F and 52 are
   left alone when they are already playing there, and sound 14 plays only once (F68D). */
void pcm_sound_begin(uint16_t priority, uint16_t channel, uint16_t *p_sound_entry, uint16_t *p_channel_2)
{
	uint8_t command = 0, sound = 0;
	uint16_t saved_channel = 0;
	uint8_t guard_counter = 0;

	z80_block(65);
	saved_channel = channel;
	*p_channel_2 = saved_channel;
	CHANNEL(channel)->priority = (uint8_t)priority;
	channel++;
	sound = received_command;
	if (sound != 0x10u)
	{
		z80_cycles(5);
		z80_block(14);
		if (sound != 0x1Fu)
			z80_cycles(5);
		else
		{
			z80_block(12);
			if (sound == CHANNEL(channel - 0x1u)->sound)
			{
				z80_cycles(6);
				return;
			}
		}
	}
	else
	{
		z80_block(12);
		if (sound == CHANNEL(channel - 0x1u)->sound)
		{
			z80_cycles(6);
			return;
		}
		z80_block(12);
	}
	z80_block(14);
	if (sound != 0x14u)
		z80_cycles(5);
	else
	{
		z80_block(26);
		a_alt = sound;
		command = repeat_lockout_counter;
		if (command != 0u)
		{
			z80_cycles(6);
			return;
		}
		z80_block(21);
		command++;
		repeat_lockout_counter = command;
		guard_counter = command;
		sound = a_alt;
		a_alt = guard_counter;
	}
	z80_block(14);
	if (sound != 6u)
		z80_cycles(5);
	else
	{
		z80_block(12);
		if (sound == CHANNEL(channel - 0x1u)->sound)
		{
			z80_cycles(6);
			return;
		}
	}
	z80_block(14);
	if (sound != 0x3Fu)
		z80_cycles(5);
	else
	{
		z80_block(12);
		if (sound == CHANNEL(channel - 0x1u)->sound)
		{
			z80_cycles(6);
			return;
		}
	}
	z80_block(14);
	if (sound != 0x52u)
		z80_cycles(5);
	else
	{
		z80_block(12);
		if (sound == CHANNEL(channel - 0x1u)->sound)
		{
			z80_cycles(6);
			return;
		}
	}
	z80_block(129);
	CHANNEL(channel - 0x1u)->sound = sound;
	channel++;
	CHANNEL(channel - 0x2u)->flags = 1u;
	channel++;
	CHANNEL(channel - 0x3u)->pcm_sound.priority_step = priority >> 8;
	channel += 3u;
	(*p_sound_entry)++;
	AS8(CHANNEL(channel - 0x6u)->pcm_sound.record) = z80_read8(*p_sound_entry);
	(*p_sound_entry)++;
	AT8(CHANNEL(channel - 0x6u)->pcm_sound.record, 1) = z80_read8(*p_sound_entry);
	CHANNEL(*p_channel_2)->track_pan = 0u;
}

/* Unused: adds fifteen to the command kind taken from a record's first byte and runs straight into the
   shared routine that follows, so that routine handles the command under a kind fifteen higher. */
void command_kind_plus_15(uint8_t register_value, uint16_t fm_address_port, uint16_t fm_data_port, uint8_t register_number)
{
	z80_block(7);
	register_number += 0xFu;
	write_when_ready(register_value, fm_address_port, fm_data_port, register_number);
}
