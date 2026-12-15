/**
 *    Name:        music.c
 *    Description: the FM channels' tracks: their notes, commands, voices, volumes, pitch slides and random modulation
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the Z80 sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#include "sound.h"

/* Runs one pass of an FM channel's music: reads the next byte of the channel's track, playing it as a
   note (keying the voice and setting its pitch and volume) or carrying out the track's command (volume,
   pan, voice, repeats, calls, sweeps, shapes, glides, or the track's end, which releases the voice); a
   channel in effect mode (flags bit 0) goes to fm_effect_run instead. */
uint16_t run_fm_channel(uint16_t fm_address_port, uint16_t channel, uint16_t channel_2, uint8_t fm_channel_number)
{
	uint32_t carry = 0;
	uint8_t a = 0, b = 0, c = 0, c1_release = 0, c2_release = 0, count = 0, detune_low = 0, dynamic = 0, dynamic_scale = 0, flags = 0, gate_ticks = 0, grace_ticks = 0, length_base = 0, length_unit = 0, lfo_delay = 0, lfo_ramp_period = 0, lfo_sensitivity = 0, m1_release = 0, m2_release = 0, register_number = 0, register_value = 0, register_value_2 = 0, saved_unit = 0, segment_pass = 0, shape_depth = 0, stretch_period = 0, stretch_period_2 = 0, sweep_pitch_step = 0, sweep_volume_step = 0, track_byte = 0, volume_update_flags = 0, wait = 0, wait_high = 0, wait_low = 0;
	uint16_t bc = 0, de = 0, field_pointer = 0, fm_address_port_2 = 0, fm_address_port_3 = 0, fm_data_port = 0, hl = 0, register_number_pair = 0, register_value_3 = 0, shape_stepped = 0, track_pointer = 0;
	uint8_t saved_a = 0;
	uint16_t stack = 0;
	uint8_t stretch_timer = 0, lfo_delay_timer = 0, lfo_ramp_timer = 0, note_length_code = 0, extended_length_code = 0, shape_delay_bits = 0, lfo_period_bits = 0, sweep_count = 0, sweep_timer = 0, call_target_high = 0, second_call_target_high = 0, lfo_register = 0, gate_multiplier_bits = 0, note_number_nibble = 0, t1 = 0;
	uint16_t extended_wait = 0, remaining_wait = 0, parked_carried_de = 0, parked_alternate_de = 0, lfo_data_port = 0, gate_ticks_left = 0, expired_gate_ticks = 0, channel_number_pair = 0, key_off_data_port = 0, playing_glided_pitch = 0, playing_offset_pointer = 0, release_window_pair = 0, release_window_address_port = 0, parked_address_port = 0, parked_grace_pair = 0, parked_track_pointer = 0, shifted_gate_ticks = 0, gate_length = 0, channel_detune = 0, detune_field_pointer = 0, starting_glided_pitch = 0, starting_offset_pointer = 0;

	z80_block(29);
	current_channel_index = fm_channel_number;
	if (CHANNEL(channel - 0x1u)->sound == 0u)
	{
		z80_cycles(6);
		return fm_address_port;
	}
	z80_block(28);
	channel++;
	if ((CHANNEL(channel - 0x2u)->flags & 1u) != 0u)
		return fm_effect_run(fm_address_port, channel, channel_2);
	z80_block(22);
	if (tempo_skip_flag != 0u)
	{
		z80_cycles(6);
		return fm_address_port;
	}
	z80_block(53);
	channel++;
	stretch_period = CHANNEL(channel - 0x3u)->stretch_period;
	channel++;
	wait_low = (uint8_t)CHANNEL(channel - 0x4u)->wait;
	channel++;
	wait_high = (uint8_t)(CHANNEL(channel - 0x5u)->wait >> 8u);
	if (stretch_period != 0u)
	{
		z80_block(30);
		stretch_timer = CHANNEL(channel_2)->stretch_timer;
		CHANNEL(channel_2)->stretch_timer = stretch_timer - 1u;
		if (stretch_timer != 1u)
			z80_cycles(5);
		else
		{
			z80_block(25);
			CHANNEL(channel_2)->stretch_timer = stretch_period;
			extended_wait = (((uint32_t)wait_high << 8) | wait_low) + 1u;
			wait_high = (uint8_t)(extended_wait >> 8);
			wait_low = (uint8_t)extended_wait;
		}
	}
	z80_block(50);
	remaining_wait = (((uint32_t)wait_high << 8) | wait_low) - 1u;
	b = (uint8_t)(remaining_wait >> 8);
	wait = (uint8_t)remaining_wait;
	AT8(CHANNEL(channel - 0x5u)->wait, 1) = b;
	AS8(CHANNEL(channel_2)->wait) = wait;
	if ((wait | b) != 0u)
	{
		z80_block(25);
		if (CHANNEL(channel_2)->flags >> 7 != 0u)
		{
			z80_cycles(6);
			return fm_address_port;
		}
		z80_block(33);
		lfo_ramp_period = CHANNEL(channel_2)->lfo_ramp_period;
		if (lfo_ramp_period != 0u)
		{
			z80_block(33);
			lfo_delay_timer = CHANNEL(channel_2)->lfo_delay_timer;
			CHANNEL(channel_2)->lfo_delay_timer = lfo_delay_timer - 1u;
			if (lfo_delay_timer == 1u)
			{
				z80_block(56);
				CHANNEL(channel_2)->lfo_delay_timer++;
				lfo_ramp_timer = CHANNEL(channel_2)->lfo_ramp_timer;
				CHANNEL(channel_2)->lfo_ramp_timer = lfo_ramp_timer - 1u;
				if (lfo_ramp_timer == 1u)
				{
					z80_block(62);
					CHANNEL(channel_2)->lfo_ramp_timer = lfo_ramp_period;
					lfo_sensitivity = CHANNEL(channel_2)->lfo_sensitivity + 0x11u;
					if (lfo_sensitivity >= 0x88u)
					{
						z80_block(7);
						lfo_sensitivity = 0x77u;
					}
					z80_block(118);
					CHANNEL(channel_2)->lfo_sensitivity = lfo_sensitivity;
					b = lfo_sensitivity;
					c = lfo_sensitivity & 0x70u;
					a = (((b >> 1) | ((uint32_t)b << 7)) & 3u) | c;
					bc_alt = ((uint32_t)b << 8) | c;
					parked_carried_de = fm_address_port;
					de = de_alt;
					de_alt = parked_carried_de;
					hl_alt = channel;
					hl = 0xF801u;
					b = 0xF8u;
					c = 0u;
					a_alt = a;
					register_number = current_channel_index + 0x38u;
					fm_address_port_3 = FM_F800;
					write_when_chip_ready(fm_address_port_3, hl, register_number);
					z80_block(4);
					bc_alt = ((uint32_t)b << 8) | c;
					parked_alternate_de = de;
					fm_address_port = de_alt;
					de_alt = parked_alternate_de;
					lfo_data_port = hl;
					channel = hl_alt;
					hl_alt = lfo_data_port;
				}
			}
		}
		z80_block(56);
		gate_ticks = (uint8_t)CHANNEL(channel_2)->gate_ticks;
		a = (uint8_t)(CHANNEL(channel_2)->gate_ticks >> 8u);
		b = a;
		if ((a | gate_ticks) != 0u)
		{
			z80_block(62);
			gate_ticks_left = (((uint32_t)b << 8) | gate_ticks) - 1u;
			b = (uint8_t)(gate_ticks_left >> 8);
			c = (uint8_t)gate_ticks_left;
			CHANNEL(channel_2)->gate_ticks = ((uint32_t)b << 8) | c;
			if ((b | c) == 0u)
			{
				z80_block(65);
				expired_gate_ticks = ((uint32_t)b << 8) | c;
				b = (uint8_t)(bc_alt >> 8);
				bc_alt = expired_gate_ticks;
				de_alt = fm_address_port;
				hl_alt = channel;
				c = current_channel_index;
				register_number = 8u;
				de = FM_F800;
				hl = 0xF801u;
				register_value_2 = c;
				write_fm_register(register_value_2, de, hl, register_number);
				z80_block(4);
				channel_number_pair = ((uint32_t)b << 8) | c;
				b = (uint8_t)(bc_alt >> 8);
				bc_alt = channel_number_pair;
				de_alt = de;
				key_off_data_port = hl;
				channel = hl_alt;
				hl_alt = key_off_data_port;
			}
		}
		z80_block(66);
		channel = IN_PAGE(channel, (uint8_t)(0x16u + channel));
		fm_address_port = z80_read8(channel);
		channel++;
		fm_address_port |= (uint32_t)z80_read8(channel) << 8;
		channel++;
		a = z80_read8(channel);
		c = a;
		if (a != 0u)
		{
			z80_cycles(7);
			music_shape_step(channel_2, &shape_stepped, &fm_address_port, &channel);
			b = (uint8_t)(shape_stepped >> 8);
			c = (uint8_t)shape_stepped;
		}
		z80_block(27);
		channel++;
		a = z80_read8(channel);
		if (a != 0u)
		{
			z80_cycles(7);
			bc = ((uint32_t)b << 8) | c;
			music_glide(channel_2, &bc, &fm_address_port, &channel, &a);
			c = (uint8_t)bc;
		}
		z80_block(31);
		channel = IN_PAGE(channel, (uint8_t)(channel + 1u));
		z80_write8(channel, (uint8_t)fm_address_port);
		channel = IN_PAGE(channel, (uint8_t)(channel + 1u));
		z80_write8(channel, fm_address_port >> 8);
		if ((a | c) == 0u)
		{
			z80_cycles(6);
			return fm_address_port;
		}
		z80_block(201);
		channel++;
		c = z80_read8(channel);
		channel++;
		playing_glided_pitch = fm_address_port;
		playing_offset_pointer = channel;
		de = playing_glided_pitch + (((uint32_t)z80_read8(channel) << 8) | c);
		hl = playing_offset_pointer + 1u;
		z80_write16(hl, de);
		hl = de * 2u * 2u;
		register_number = current_channel_index + 0x28u;
		b = (uint8_t)hl;
		fm_address_port = FM_F800;
		c = rom_161C[hl >> 8];
		fm_data_port = 0xF801u;
		register_value_2 = c;
		write_fm_register(register_value_2, fm_address_port, fm_data_port, register_number);
		z80_block(21);
		register_number += 8u;
		register_value_2 = b;
		write_fm_register(register_value_2, fm_address_port, fm_data_port, register_number);
		return fm_address_port;
	}
	z80_block(37);
	channel++;
	track_pointer = (uint8_t)CHANNEL(channel - 0x6u)->track;
	channel++;
	track_pointer |= (uint32_t)(uint8_t)(CHANNEL(channel - 0x7u)->track >> 8u) << 8;
	stack = channel;
	z80_block(6);
	track_pointer++;
	for (;;)
	{
		z80_block(24);
		track_byte = z80_read8(track_pointer);
		if (track_byte < 0xD0u)
		{
			z80_block(14);
			if ((track_byte & ~0xFu) != 0u)
				z80_cycles(5);
			else
			{
				z80_block(23);
				CHANNEL(channel_2)->flags |= 0x80u;
			}
			z80_block(24);
			note_length_code = z80_read8(track_pointer) & 0xFu;
			a = note_length_code;
			if (note_length_code != 0u)
				break;
			z80_block(7);
			a |= 0x10u;
			break;
		}
		z80_block(82);
		c = (track_byte + 0x30u) << 1;
		count = 0u;
		hl = track_commands_2[c / 2u];
		a = z80_read8(track_pointer);
		switch (hl)
		{
		case 0x00167Eu:
			z80_block(62);
			c = TABLE8(volume_steps, (uint16_t)(((uint32_t)count << 8) | (a & 0xFu)));
			count = CHANNEL(channel_2)->dynamic_scale;
			dynamic = 0u;
			for (;;)
			{
				z80_block(12);
				dynamic += c;
				count--;
				if (count == 0u)
					break;
				z80_cycles(5);
			}
			z80_block(52);
			CHANNEL(channel_2)->dynamic = dynamic;
			CHANNEL(channel_2)->flags |= 8u;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x00169Fu:
			z80_block(30);
			track_pointer++;
			dynamic_scale = z80_read8(track_pointer);
			if (dynamic_scale >= 0x13u)
			{
				z80_block(7);
				dynamic_scale = 0x12u;
			}
			z80_block(29);
			CHANNEL(channel_2)->dynamic_scale = dynamic_scale;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x0016AEu:
			for (;;)
			{
				z80_block(31);
				track_pointer++;
				count++;
				a = z80_read8(track_pointer);
				if (a != 0xD9u)
					break;
				z80_cycles(5);
			}
			z80_block(14);
			extended_length_code = a & 0xFu;
			a = extended_length_code;
			if (extended_length_code != 0u)
				z80_cycles(5);
			else
			{
				z80_block(7);
				a = 0x10u;
			}
			for (;;)
			{
				z80_block(15);
				a += 0x10u;
				count--;
				if (count == 0u)
					break;
				z80_cycles(5);
			}
			z80_block(10);
			break;
		case 0x0016C2u:
			z80_block(75);
			track_pointer++;
			a = z80_read8(track_pointer);
			a = (a >> 1) | ((uint32_t)a << 7);
			a_alt = (((a >> 1) | ((uint32_t)a << 7)) & 0xC0u) | CHANNEL(channel_2)->connection;
			if (stereo_panning_enabled != 0u)
				z80_cycles(5);
			else
			{
				z80_block(15);
				a_alt = a_alt | 0xC0u;
			}
			z80_block(57);
			fm_data_port = 0xF801u;
			register_number = current_channel_index + 0x20u;
			bc = FM_F800;
			write_when_chip_ready(bc, fm_data_port, register_number);
			z80_block(10);
			z80_block(6);
			track_pointer++;
			continue;
		case 0x0016E7u:
			z80_block(42);
			track_pointer++;
			CHANNEL(channel_2)->gate = z80_read8(track_pointer);
			z80_block(6);
			track_pointer++;
			continue;
		case 0x0016EFu:
			z80_block(186);
			track_pointer++;
			a = z80_read8(track_pointer) & ~0xFu;
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			CHANNEL(channel_2)->m1_release = (a >> 1) | ((uint32_t)a << 7);
			CHANNEL(channel_2)->c1_release = z80_read8(track_pointer) & 0xFu;
			track_pointer++;
			a = z80_read8(track_pointer) & ~0xFu;
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			CHANNEL(channel_2)->m2_release = (a >> 1) | ((uint32_t)a << 7);
			CHANNEL(channel_2)->c2_release = z80_read8(track_pointer) & 0xFu;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x001714u:
			z80_block(48);
			length_base = CHANNEL(channel_2)->length_base;
			if (length_base == CHANNEL(channel_2)->length_unit)
			{
				z80_block(41);
				CHANNEL(channel_2)->length_unit = length_base * 2u + length_base;
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(29);
			CHANNEL(channel_2)->length_unit = length_base;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x00172Cu:
			z80_block(33);
			CHANNEL(channel_2)->flags |= 0x20u;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x001733u:
			z80_block(33);
			saved_unit = CHANNEL(channel_2)->saved_unit;
			if (saved_unit != 0u)
			{
				z80_block(86);
				CHANNEL(channel_2)->length_unit = saved_unit;
				CHANNEL(channel_2)->stretch_timer = count;
				CHANNEL(channel_2)->stretch_period = count;
				CHANNEL(channel_2)->saved_unit = count;
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(57);
			a = CHANNEL(channel_2)->length_unit;
			stretch_period_2 = a;
			CHANNEL(channel_2)->saved_unit = a;
			carry = a & 1u;
			a = a >> 1;
			if (carry == 0u)
				z80_cycles(5);
			else
			{
				z80_block(42);
				CHANNEL(channel_2)->stretch_period = stretch_period_2;
				CHANNEL(channel_2)->stretch_timer = stretch_period_2 - 1u;
			}
			z80_block(29);
			CHANNEL(channel_2)->length_unit = a;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x001761u:
			z80_block(27);
			track_pointer++;
			length_base = z80_read8(track_pointer);
			if (length_base == 0u)
			{
				z80_block(52);
				track_pointer++;
				a = z80_read8(track_pointer);
				tempo_divider_counter = a;
				tempo_divider_reload = a;
				track_pointer++;
				length_base = z80_read8(track_pointer);
			}
			z80_block(67);
			CHANNEL(channel_2)->length_base = length_base;
			c = length_base;
			CHANNEL(channel_2)->length_unit = length_base * 2u + c;
			bc = ((uint32_t)count << 8) | c;
			track_pointer = load_fm_voice(bc, track_pointer, hl, channel_2);
			z80_block(74);
			track_pointer++;
			CHANNEL(channel_2)->volume = z80_read8(track_pointer);
			track_pointer++;
			CHANNEL(channel_2)->gate = z80_read8(track_pointer);
			z80_block(6);
			track_pointer++;
			continue;
		case 0x00178Au:
			z80_block(42);
			track_pointer++;
			CHANNEL(channel_2)->flags = z80_read8(track_pointer);
			z80_block(6);
			track_pointer++;
			continue;
		case 0x001792u:
			z80_block(73);
			track_pointer++;
			length_base = z80_read8(track_pointer);
			CHANNEL(channel_2)->length_base = length_base;
			CHANNEL(channel_2)->length_unit = length_base * 2u + length_base;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x0017A0u:
			z80_block(17);
			bc = ((uint32_t)count << 8) | c;
			track_pointer = load_fm_voice(bc, track_pointer, hl, channel_2);
			z80_block(10);
			z80_block(6);
			track_pointer++;
			continue;
		case 0x0017A6u:
			z80_block(65);
			track_pointer++;
			CHANNEL(channel_2)->volume = z80_read8(track_pointer);
			CHANNEL(channel_2)->flags |= 8u;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x0017B2u:
			z80_block(46);
			track_pointer++;
			a = z80_read8(track_pointer);
			CHANNEL(channel_2)->shape_number = a;
			if (a == 0u)
			{
				z80_block(67);
				CHANNEL(channel_2)->shape_offset = ((uint32_t)a << 8) | a;
				CHANNEL(channel_2)->shape_delay = a;
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(133);
			c = ((uint32_t)a << 1) | (a >> 7);
			CHANNEL(channel_2)->shape = TABLE16(fm_shapes, (uint16_t)(((uint32_t)count << 8) | c));
			track_pointer++;
			shape_delay_bits = z80_read8(track_pointer) & ~0xFu;
			a = (shape_delay_bits >> 1) | ((uint32_t)shape_delay_bits << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			if (shape_delay_bits != 0u)
			{
				z80_block(27);
				count = a;
				a = 0u;
				length_unit = CHANNEL(channel_2)->length_unit;
				for (;;)
				{
					z80_block(12);
					a += length_unit;
					count--;
					if (count == 0u)
						break;
					z80_cycles(5);
				}
			}
			z80_block(70);
			CHANNEL(channel_2)->shape_delay = a + 1u;
			shape_depth = z80_read8(track_pointer) & 0xFu;
			CHANNEL(channel_2)->shape_depth = shape_depth;
			if (shape_depth != 0u)
			{
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(33);
			CHANNEL(channel_2)->shape_depth++;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x0017FDu:
			z80_block(70);
			hl = track_pointer + 1u;
			a = tempo_divider_reload + z80_read8(hl);
			tempo_divider_reload = a;
			tempo_divider_counter = a;
			track_pointer = hl;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x00180Du:
			z80_block(44);
			fm_address_port_2 = FM_F800;
			b = 0x18u;
			track_pointer++;
			lfo_delay = z80_read8(track_pointer);
			if (lfo_delay != 0u)
			{
				z80_block(17);
				register_number_pair = (bc & 0xFFu) | ((uint32_t)b << 8);
				fm_address_port_2 = track_store_pair_after_run(register_number_pair, fm_address_port_2, lfo_delay);
				z80_block(41);
				b++;
				track_pointer++;
				register_value = z80_read8(track_pointer) | 0x80u;
				register_number_pair = (register_number_pair & 0xFFu) | ((uint32_t)b << 8);
				fm_address_port_2 = track_store_pair_after_run(register_number_pair, fm_address_port_2, register_value);
				z80_block(37);
				track_pointer++;
				register_value = z80_read8(track_pointer) & 0x7Fu;
				register_number_pair = (register_number_pair & 0xFFu) | ((uint32_t)b << 8);
				fm_address_port_2 = track_store_pair_after_run(register_number_pair, fm_address_port_2, register_value);
				z80_block(42);
				track_pointer++;
				lfo_period_bits = z80_read8(track_pointer) & ~0xFu;
				lfo_ramp_period = (lfo_period_bits >> 1) | ((uint32_t)lfo_period_bits << 7);
				lfo_ramp_period = (lfo_ramp_period >> 1) | ((uint32_t)lfo_ramp_period << 7);
				lfo_ramp_period = (lfo_ramp_period >> 1) | ((uint32_t)lfo_ramp_period << 7);
				if (lfo_period_bits == 0u)
				{
					z80_block(4);
					lfo_ramp_period++;
				}
				z80_block(57);
				CHANNEL(channel_2)->lfo_ramp_period = lfo_ramp_period;
				register_value = z80_read8(track_pointer) & 3u;
				bc = (register_number_pair & 0xFFu) | 0x1B00u;
				track_store_pair_after_run(bc, fm_address_port_2, register_value);
				z80_block(24);
				track_pointer++;
				lfo_delay = z80_read8(track_pointer);
				if (lfo_delay != 0u)
					z80_cycles(5);
				else
				{
					z80_block(4);
					lfo_delay++;
				}
			}
			z80_block(29);
			CHANNEL(channel_2)->lfo_delay = lfo_delay;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x001840u:
			z80_block(24);
			track_pointer++;
			lfo_delay = z80_read8(track_pointer);
			if (lfo_delay != 0u)
				z80_cycles(5);
			else
			{
				z80_block(4);
				lfo_delay++;
			}
			z80_block(29);
			CHANNEL(channel_2)->lfo_delay = lfo_delay;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x00184Cu:
			z80_block(50);
			track_pointer++;
			CHANNEL(channel_2)->glide_rate = 0u - z80_read8(track_pointer);
			z80_block(6);
			track_pointer++;
			continue;
		case 0x001856u:
			z80_block(108);
			track_pointer++;
			a = z80_read8(track_pointer) & 0x30u;
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			c = TABLE8(octave_steps, (uint16_t)(((uint32_t)count << 8) | (uint8_t)((a >> 1) | ((uint32_t)a << 7))));
			a = z80_read8(track_pointer);
			b = a;
			a = (a & 0xFu) + c;
			if (b >> 7)
			{
				z80_block(8);
				a = 0u - a;
			}
			z80_block(18);
			if (((b >> 6) & 1u) != 0u)
			{
				z80_block(23);
				global_transpose = a;
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(29);
			CHANNEL(channel_2)->transposition = a;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x001881u:
			z80_block(42);
			track_pointer++;
			a = z80_read8(track_pointer);
			c = a;
			a &= 0x7Fu;
			if (c >> 7)
			{
				z80_block(12);
				count--;
				a = 0u - a;
			}
			z80_block(48);
			CHANNEL(channel_2)->detune = ((uint32_t)count << 8) | a;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x001897u:
			z80_block(33);
			if (CHANNEL(channel_2)->sweep_count != 0u)
			{
				z80_block(33);
				sweep_count = CHANNEL(channel_2)->sweep_count;
				CHANNEL(channel_2)->sweep_count = sweep_count - 1u;
				if (sweep_count == 1u)
				{
					z80_block(90);
					CHANNEL(channel_2)->sweep_volume = 0u;
					CHANNEL(channel_2)->sweep_pitch = 0u;
					CHANNEL(channel_2)->sweep_count = 0u;
					CHANNEL(channel_2)->flags |= 8u;
					z80_block(6);
					track_pointer++;
					continue;
				}
				z80_block(90);
				CHANNEL(channel_2)->sweep_pitch += CHANNEL(channel_2)->sweep_pitch_step;
				sweep_timer = CHANNEL(channel_2)->sweep_timer;
				CHANNEL(channel_2)->sweep_timer = sweep_timer - 1u;
				if (sweep_timer == 1u)
				{
					z80_block(118);
					CHANNEL(channel_2)->flags |= 8u;
					CHANNEL(channel_2)->sweep_timer = CHANNEL(channel_2)->sweep_period;
					CHANNEL(channel_2)->sweep_volume += CHANNEL(channel_2)->sweep_volume_step;
				}
				z80_block(48);
				track_pointer = CHANNEL(channel_2)->sweep_return;
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(74);
			track_pointer++;
			CHANNEL(channel_2)->sweep_count = z80_read8(track_pointer);
			track_pointer++;
			sweep_pitch_step = z80_read8(track_pointer);
			c = sweep_pitch_step;
			sweep_pitch_step &= 0x7Fu;
			if (c >> 7)
			{
				z80_block(8);
				sweep_pitch_step = 0u - sweep_pitch_step;
			}
			z80_block(61);
			CHANNEL(channel_2)->sweep_pitch_step = sweep_pitch_step;
			track_pointer++;
			sweep_volume_step = z80_read8(track_pointer);
			c = sweep_volume_step;
			sweep_volume_step &= 0xFu;
			if (c >> 7 == 0u)
			{
				z80_block(8);
				sweep_volume_step = 0u - sweep_volume_step;
			}
			z80_block(170);
			CHANNEL(channel_2)->sweep_volume_step = sweep_volume_step;
			a = c & 0x70u;
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			CHANNEL(channel_2)->sweep_period = a;
			CHANNEL(channel_2)->sweep_timer = a;
			CHANNEL(channel_2)->sweep_return = track_pointer;
			CHANNEL(channel_2)->sweep_volume = 0u;
			CHANNEL(channel_2)->sweep_pitch = 0u;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x001923u:
			z80_block(42);
			track_pointer++;
			a = z80_read8(track_pointer);
			c = a;
			a &= 0x7Fu;
			if (c >> 7)
			{
				z80_block(12);
				a = 0u - a;
				count--;
			}
			z80_block(68);
			fm_level_offset = a;
			fm_level_offset_sign = count;
			b = 0u;
			track_pointer++;
			a = z80_read8(track_pointer);
			if (a >> 7)
			{
				z80_block(19);
				a = 0u - (a & 0x7Fu);
				b--;
			}
			z80_block(40);
			pcm_volume_offset_low = a;
			pcm_volume_offset_high = b;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x00194Fu:
			z80_block(68);
			CHANNEL(channel_2)->octave = TABLE8(octave_steps, (uint16_t)(((uint32_t)count << 8) | (a & 0xFu)));
			z80_block(6);
			track_pointer++;
			continue;
		case 0x001965u:
			z80_block(65);
			release_window_pair = ((uint32_t)count << 8) | c;
			b = (uint8_t)(bc_alt >> 8);
			bc_alt = release_window_pair;
			de_alt = track_pointer;
			hl_alt = hl;
			de = FM_F800;
			hl = 0xF801u;
			c = current_channel_index;
			register_number = 8u;
			register_value_2 = c;
			write_fm_register(register_value_2, de, hl, register_number);
			z80_block(47);
			register_number = c - 0x20u;
			register_value_3 = CHANNEL(channel_2)->m1_release;
			write_byte_when_ready(de, hl, &register_value_3, &register_number);
			z80_block(43);
			register_number += 0x10u;
			register_value_3 = CHANNEL(channel_2)->c1_release;
			write_byte_when_ready(de, hl, &register_value_3, &register_number);
			z80_block(43);
			register_number -= 8u;
			register_value_3 = CHANNEL(channel_2)->m2_release;
			write_byte_when_ready(de, hl, &register_value_3, &register_number);
			z80_block(43);
			register_number += 0x10u;
			bc = CHANNEL(channel_2)->c2_release;
			write_byte_when_ready(de, hl, &bc, &register_number);
			c = (uint8_t)bc;
			z80_block(14);
			bc_alt = ((uint32_t)b << 8) | c;
			release_window_address_port = de;
			track_pointer = de_alt;
			de_alt = release_window_address_port;
			hl_alt = hl;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x00199Au:
			z80_block(38);
			track_pointer = z80_read16((uint16_t)(track_pointer + 1u));
			z80_block(10);
			continue;
		case 0x0019A1u:
			z80_block(10);
			continue;
		case 0x0019A4u:
			z80_block(54);
			track_pointer++;
			if (((uint8_t)CHANNEL(channel_2)->repeat_start | (uint8_t)(CHANNEL(channel_2)->repeat_start >> 8u)) != 0u)
			{
				z80_block(59);
				CHANNEL(channel_2)->repeat_count++;
				if (z80_read8(track_pointer) == CHANNEL(channel_2)->repeat_count)
				{
					z80_block(48);
					CHANNEL(channel_2)->repeat_start = ((uint32_t)count << 8) | count;
					z80_block(6);
					track_pointer++;
					continue;
				}
				z80_block(48);
				track_pointer = CHANNEL(channel_2)->repeat_start;
				continue;
			}
			z80_block(67);
			CHANNEL(channel_2)->repeat_start = track_pointer;
			CHANNEL(channel_2)->repeat_count = count;
			continue;
		case 0x0019D6u:
			z80_block(54);
			track_pointer++;
			if (((uint8_t)CHANNEL(channel_2)->repeat_2_start | (uint8_t)(CHANNEL(channel_2)->repeat_2_start >> 8u)) != 0u)
			{
				z80_block(59);
				CHANNEL(channel_2)->repeat_2_count++;
				if (z80_read8(track_pointer) == CHANNEL(channel_2)->repeat_2_count)
				{
					z80_block(48);
					CHANNEL(channel_2)->repeat_2_start = ((uint32_t)count << 8) | count;
					z80_block(6);
					track_pointer++;
					continue;
				}
				z80_block(48);
				track_pointer = CHANNEL(channel_2)->repeat_2_start;
				continue;
			}
			z80_block(67);
			CHANNEL(channel_2)->repeat_2_start = track_pointer;
			CHANNEL(channel_2)->repeat_2_count = count;
			continue;
		case 0x001A08u:
			z80_block(48);
			if (((uint8_t)CHANNEL(channel_2)->call_return | (uint8_t)(CHANNEL(channel_2)->call_return >> 8u)) != 0u)
			{
				z80_block(86);
				track_pointer = CHANNEL(channel_2)->call_return;
				CHANNEL(channel_2)->call_return = ((uint32_t)count << 8) | count;
				continue;
			}
			z80_block(96);
			track_pointer++;
			a_alt = z80_read8(track_pointer);
			track_pointer++;
			a = z80_read8(track_pointer);
			track_pointer++;
			CHANNEL(channel_2)->call_return = track_pointer;
			track_pointer = (uint32_t)a << 8;
			call_target_high = a;
			a = a_alt;
			a_alt = call_target_high;
			track_pointer |= a;
			continue;
		case 0x001A32u:
			z80_block(48);
			if (((uint8_t)CHANNEL(channel_2)->call_2_return | (uint8_t)(CHANNEL(channel_2)->call_2_return >> 8u)) != 0u)
			{
				z80_block(86);
				track_pointer = CHANNEL(channel_2)->call_2_return;
				CHANNEL(channel_2)->call_2_return = ((uint32_t)count << 8) | count;
				continue;
			}
			z80_block(96);
			track_pointer++;
			a_alt = z80_read8(track_pointer);
			track_pointer++;
			a = z80_read8(track_pointer);
			track_pointer++;
			CHANNEL(channel_2)->call_2_return = track_pointer;
			track_pointer = (uint32_t)a << 8;
			second_call_target_high = a;
			a = a_alt;
			a_alt = second_call_target_high;
			track_pointer |= a;
			continue;
		case 0x001A5Cu:
			z80_block(59);
			segment_pass = CHANNEL(channel_2)->segment_pass + 1u;
			CHANNEL(channel_2)->segment_pass = segment_pass;
			if (segment_pass == 1u)
			{
				z80_block(48);
				CHANNEL(channel_2)->segment_start = track_pointer;
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(18);
			if ((segment_pass & 1u) == 0u)
			{
				z80_block(17);
				if (segment_pass == 2u)
				{
					z80_block(6);
					track_pointer++;
					continue;
				}
				z80_block(48);
				track_pointer = CHANNEL(channel_2)->segment_end;
				continue;
			}
			z80_block(30);
			track_pointer++;
			if (z80_read8(track_pointer) == 0xFEu)
			{
				z80_block(25);
				CHANNEL(channel_2)->segment_pass = 0xFFu;
				track_pointer++;
			}
			z80_block(86);
			CHANNEL(channel_2)->segment_end = track_pointer;
			track_pointer = CHANNEL(channel_2)->segment_start;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x001A9Fu:
			z80_block(71);
			fm_address_port = FM_F800;
			fm_data_port = 0xF801u;
			c = current_channel_index;
			register_number = 8u;
			register_value_2 = c;
			write_fm_register(register_value_2, fm_address_port, fm_data_port, register_number);
			z80_block(85);
			CHANNEL(channel_2)->sound = count;
			CHANNEL(channel_2)->priority = count;
			register_number = c - 0x20u;
			register_value_3 = CHANNEL(channel_2)->m1_release;
			write_byte_when_ready(fm_address_port, fm_data_port, &register_value_3, &register_number);
			z80_block(43);
			register_number += 0x10u;
			register_value_3 = CHANNEL(channel_2)->c1_release;
			write_byte_when_ready(fm_address_port, fm_data_port, &register_value_3, &register_number);
			z80_block(43);
			register_number -= 8u;
			register_value_3 = CHANNEL(channel_2)->m2_release;
			write_byte_when_ready(fm_address_port, fm_data_port, &register_value_3, &register_number);
			z80_block(36);
			register_number += 0x10u;
			register_value_3 = CHANNEL(channel_2)->c2_release;
			write_byte_when_ready(fm_address_port, fm_data_port, &register_value_3, &register_number);
			return fm_address_port;
		}
		break;
	}
	z80_block(127);
	channel = stack;
	stack = track_pointer;
	saved_a = a;
	AT8(CHANNEL(channel - 0x7u)->track, 1) = track_pointer >> 8;
	AS8(CHANNEL(channel_2)->track) = (uint8_t)track_pointer;
	de = channel;
	b = 0xF8u;
	c = 0u;
	field_pointer = 0xF801u;
	a_alt = 0u;
	a = current_channel_index + 0x38u;
	fm_address_port_3 = FM_F800;
	a = write_when_chip_ready(fm_address_port_3, field_pointer, a);
	z80_block(31);
	lfo_register = a;
	register_number = a_alt;
	a_alt = lfo_register;
	if (CHANNEL(channel_2)->flags >> 7 == 0u)
	{
		z80_cycles(5);
		z80_block(24);
		register_number -= 0x58u;
		fm_address_port_3 = ((uint32_t)b << 8) | c;
		write_register_fast_release(fm_address_port_3, field_pointer, &de, &register_number);
		z80_block(24);
		register_number += 0x10u;
		fm_address_port_3 = ((uint32_t)b << 8) | c;
		write_register_fast_release(fm_address_port_3, field_pointer, &de, &register_number);
		z80_block(24);
		register_number -= 8u;
		fm_address_port_3 = ((uint32_t)b << 8) | c;
		write_register_fast_release(fm_address_port_3, field_pointer, &de, &register_number);
		z80_block(24);
		register_number += 0x10u;
		fm_address_port_3 = ((uint32_t)b << 8) | c;
		write_register_fast_release(fm_address_port_3, field_pointer, &de, &register_number);
	}
	else
	{
		z80_block(36);
		de += 4u;
	}
	z80_block(54);
	hl = de;
	a = saved_a;
	de = stack;
	if (((CHANNEL(channel_2)->flags >> 5) & 1u) == 0u)
	{
		z80_block(43);
		parked_address_port = ((uint32_t)b << 8) | c;
		c = (uint8_t)bc_alt;
		bc_alt = parked_address_port;
		de_alt = de;
		hl_alt = hl;
		count = a;
		hl = 0u;
		de = CHANNEL(channel_2)->length_unit;
		for (;;)
		{
			z80_block(19);
			hl += de;
			count--;
			if (count == 0u)
				break;
			z80_cycles(5);
		}
		z80_block(30);
		if ((CHANNEL(channel_2)->flags >> 6) & 1u)
		{
			z80_block(68);
			CHANNEL(channel_2)->flags &= 0xBFu;
			c = CHANNEL(channel_2)->grace_ticks;
			count = 0u;
			hl -= c;
		}
		z80_block(19);
		AT8(CHANNEL(channel_2)->wait, 1) = hl >> 8;
	}
	else
	{
		z80_block(116);
		CHANNEL(channel_2)->flags &= 0xDFu;
		CHANNEL(channel_2)->flags |= 0x40u;
		grace_ticks = z80_read8(de) & 0xFu;
		c = grace_ticks;
		grace_ticks = grace_ticks * 2u + c;
		CHANNEL(channel_2)->grace_ticks = grace_ticks;
		parked_grace_pair = ((uint32_t)b << 8) | c;
		count = (uint8_t)(bc_alt >> 8);
		c = (uint8_t)bc_alt;
		bc_alt = parked_grace_pair;
		parked_track_pointer = de;
		de = de_alt;
		de_alt = parked_track_pointer;
		hl_alt = hl;
		hl = grace_ticks;
	}
	z80_block(52);
	AS8(CHANNEL(channel_2)->wait) = (uint8_t)hl;
	a = CHANNEL(channel_2)->gate;
	if (a != 0u)
	{
		z80_block(23);
		de = hl;
		hl = ((uint32_t)count << 8) | count;
		count = 8u;
		c = (uint8_t)de;
		for (;;)
		{
			z80_block(30);
			carry = (de >> 8) & 1u;
			de = (de & 0xFFu) | ((uint32_t)((de >> 8) >> 1) << 8);
			de = IN_PAGE(de, (uint8_t)(((uint8_t)de >> 1) | (carry << 7)));
			gate_multiplier_bits = a;
			a = ((uint32_t)gate_multiplier_bits << 1) | (gate_multiplier_bits >> 7);
			if (gate_multiplier_bits >> 7)
			{
				z80_block(11);
				hl += de;
			}
			z80_block(8);
			count--;
			if (count == 0u)
				break;
			z80_cycles(5);
		}
		z80_block(15);
		if (hl >> 8 != 0u)
			z80_cycles(5);
		else
		{
			z80_block(21);
			if ((uint8_t)hl < 2u)
			{
				z80_block(7);
				hl = IN_PAGE(hl, 2u);
			}
		}
	}
	z80_block(225);
	CHANNEL(channel_2)->gate_ticks = hl;
	bc_alt = ((uint32_t)count << 8) | c;
	shifted_gate_ticks = de;
	de = de_alt;
	de_alt = shifted_gate_ticks;
	gate_length = hl;
	hl = hl_alt;
	hl_alt = gate_length;
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	CHANNEL(channel_2)->shape_offset = 0u;
	z80_write8(hl, 0u);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	z80_write8(hl, 0u);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	z80_write8(hl, 0u);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	z80_write8(hl, 1u);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	z80_write8(hl, 1u);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	z80_write8(hl, 0xFFu);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	a = z80_read8(hl);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	z80_write8(hl, a);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	a = z80_read8(hl);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	z80_write8(hl, a);
	note_number_nibble = z80_read8(de) & ~0xFu;
	a = note_number_nibble;
	if (note_number_nibble == 0u)
	{
		z80_block(61);
		fm_address_port = FM_F800;
		fm_data_port = 0xF801u;
		register_number = 8u;
		register_value_2 = current_channel_index;
		write_fm_register(register_value_2, fm_address_port, fm_data_port, register_number);
		z80_block(10);
		return fm_address_port;
	}
	z80_block(227);
	CHANNEL(channel_2)->flags &= 0x7Fu;
	a = (a >> 1) | ((uint32_t)a << 7);
	a = (a >> 1) | ((uint32_t)a << 7);
	a = (a >> 1) | ((uint32_t)a << 7);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	a = ((a >> 1) | ((uint32_t)a << 7)) + z80_read8(hl);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	a += z80_read8(hl);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	b = global_transpose + (a + z80_read8(hl));
	carry = b & 1u;
	b = b >> 1;
	a = carry << 7;
	carry = b & 1u;
	b = b >> 1;
	c = (a >> 1) | (carry << 7);
	hl++;
	detune_low = z80_read8(hl);
	hl++;
	channel_detune = detune_low | ((uint32_t)z80_read8(hl) << 8);
	detune_field_pointer = hl;
	de = channel_detune + (((uint32_t)b << 8) | c);
	hl = detune_field_pointer + 1u;
	z80_write8(hl, (uint8_t)de);
	hl++;
	z80_write8(hl, de >> 8);
	hl++;
	if (z80_read8(hl) != 0u)
	{
		z80_cycles(7);
		music_shape_step(channel_2, &shape_stepped, &de, &hl);
		b = (uint8_t)(shape_stepped >> 8);
		c = (uint8_t)shape_stepped;
	}
	z80_block(27);
	hl++;
	a = z80_read8(hl);
	if (a != 0u)
	{
		z80_cycles(7);
		shape_stepped = ((uint32_t)b << 8) | c;
		music_glide_start(shape_stepped, channel_2, a, &de, &hl);
	}
	z80_block(244);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	z80_write8(hl, (uint8_t)de);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	z80_write8(hl, de >> 8);
	hl++;
	c = z80_read8(hl);
	hl++;
	b = z80_read8(hl);
	starting_glided_pitch = de;
	starting_offset_pointer = hl;
	de = starting_glided_pitch + (((uint32_t)b << 8) | c);
	hl = starting_offset_pointer + 1u;
	z80_write8(hl, (uint8_t)de);
	hl++;
	z80_write8(hl, de >> 8);
	stack = de;
	bc_alt = ((uint32_t)b << 8) | c;
	de_alt = de;
	hl_alt = hl;
	hl = stack * 2u * 2u;
	register_number = current_channel_index + 0x28u;
	b = (uint8_t)hl;
	fm_address_port = FM_F800;
	c = rom_161C[hl >> 8];
	fm_data_port = 0xF801u;
	register_value_2 = c;
	write_fm_register(register_value_2, fm_address_port, fm_data_port, register_number);
	z80_block(28);
	register_number += 8u;
	register_value_2 = b;
	write_fm_register(register_value_2, fm_address_port, fm_data_port, register_number);
	z80_block(61);
	flags = CHANNEL(channel_2)->flags;
	b = flags;
	c = flags & 0xCu;
	t1 = fade_step_countdown | c;
	volume_update_flags = t1;
	if (t1 != 0u)
	{
		z80_cycles(7);
		bc = ((uint32_t)b << 8) | c;
		set_channel_operator_volume(channel_2, volume_update_flags, &bc, &fm_address_port, &fm_data_port);
		b = (uint8_t)(bc >> 8);
	}
	z80_block(86);
	CHANNEL(channel_2)->flags = b & ~0xCu;
	a = current_channel_index - 0x20u;
	m1_release = CHANNEL(channel_2)->m1_release;
	write_fm_register(m1_release, fm_address_port, fm_data_port, a);
	z80_block(43);
	a += 0x10u;
	c1_release = CHANNEL(channel_2)->c1_release;
	write_fm_register(c1_release, fm_address_port, fm_data_port, a);
	z80_block(43);
	a -= 8u;
	m2_release = CHANNEL(channel_2)->m2_release;
	write_fm_register(m2_release, fm_address_port, fm_data_port, a);
	z80_block(43);
	a += 0x10u;
	c2_release = CHANNEL(channel_2)->c2_release;
	write_fm_register(c2_release, fm_address_port, fm_data_port, a);
	z80_block(35);
	c = (a + 8u) | 0x78u;
	register_number = 8u;
	register_value_2 = c;
	write_fm_register(register_value_2, fm_address_port, fm_data_port, register_number);
	return fm_address_port;
}

/* Unused: copies an FM voice's four operator release rates into the sound channel's release-rate fields,
   exactly as the track command that carries them does. */
void copy_fm_voice_release_rates(uint8_t fm_channel_number, uint16_t fm_address_port, uint16_t fm_data_port, uint16_t channel_record)
{
	uint8_t release_register = 0;
	uint16_t register_value = 0, release_rate = 0;

	z80_block(47);
	release_register = fm_channel_number - 0x20u;
	release_rate = z80_read8((uint16_t)(channel_record + 8u));
	write_byte_when_ready(fm_address_port, fm_data_port, &release_rate, &release_register);
	z80_block(43);
	release_register += 0x10u;
	register_value = z80_read8((uint16_t)(channel_record + 9u));
	write_byte_when_ready(fm_address_port, fm_data_port, &register_value, &release_register);
	z80_block(43);
	release_register -= 8u;
	register_value = z80_read8((uint16_t)(channel_record + 0xAu));
	write_byte_when_ready(fm_address_port, fm_data_port, &register_value, &release_register);
	z80_block(36);
	release_register += 0x10u;
	register_value = z80_read8((uint16_t)(channel_record + 0xBu));
	write_byte_when_ready(fm_address_port, fm_data_port, &register_value, &release_register);
}

/* Steps an FM channel's shape (a list of signed pitch offsets) once its delay and its period have run
   out: reads the next value, following the loop (F0), the period (F1-FE) and the hold-on-last (FF)
   bytes, and keeps the value times the shape's depth as the channel's shape offset. */
void music_shape_step(uint16_t channel, uint16_t *p_shape_stepped, uint16_t *p_working_pitch, uint16_t *p_field_pointer)
{
	uint8_t b = 0, count = 0, current_shape_index = 0, shape_byte = 0, shape_offset_high = 0, shape_position = 0, step_high = 0;
	uint16_t shape_offset = 0, shape_pointer = 0, shape_step = 0;
	uint8_t shape_delay_timer = 0, shape_timer = 0;
	uint16_t parked_shape_pair = 0, parked_shape_step = 0, parked_shape_offset = 0;

	z80_block(39);
	step_high = 0u;
	shape_position = 0u;
	shape_delay_timer = CHANNEL(channel)->shape_delay_timer;
	CHANNEL(channel)->shape_delay_timer = shape_delay_timer - 1u;
	if (shape_delay_timer != 1u)
	{
		z80_cycles(6);
		*p_shape_stepped = ((uint32_t)step_high << 8) | shape_position;
		return;
	}
	z80_block(51);
	CHANNEL(channel)->shape_delay_timer++;
	shape_timer = CHANNEL(channel)->shape_timer;
	CHANNEL(channel)->shape_timer = shape_timer - 1u;
	if (shape_timer != 1u)
	{
		z80_cycles(6);
		*p_shape_stepped = ((uint32_t)step_high << 8) | shape_position;
		return;
	}
	z80_block(61);
	CHANNEL(channel)->shape_timer = CHANNEL(channel)->shape_period;
	bc_alt = ((uint32_t)step_high << 8) | shape_position;
	de_alt = *p_working_pitch;
	hl_alt = *p_field_pointer;
	current_shape_index = CHANNEL(channel)->shape_index;
	for (;;)
	{
		z80_block(4);
		current_shape_index++;
		z80_block(56);
		shape_offset_high = 0u;
		shape_pointer = CHANNEL(channel)->shape + current_shape_index;
		for (;;)
		{
			z80_block(24);
			shape_byte = z80_read8(shape_pointer);
			if (shape_byte == 0x80u)
				break;
			z80_block(10);
			if (shape_byte < 0x80u)
			{
				z80_block(56);
				CHANNEL(channel)->shape_index = current_shape_index;
				shape_step = ((uint32_t)shape_offset_high << 8) | shape_byte;
				shape_offset = 0u;
				count = CHANNEL(channel)->shape_depth;
				for (;;)
				{
					z80_block(19);
					shape_offset += shape_step;
					count--;
					if (count == 0u)
						break;
					z80_cycles(5);
				}
				z80_block(59);
				CHANNEL(channel)->shape_offset = shape_offset;
				parked_shape_pair = ((uint32_t)count << 8) | current_shape_index;
				b = (uint8_t)(bc_alt >> 8);
				bc_alt = parked_shape_pair;
				parked_shape_step = shape_step;
				*p_working_pitch = de_alt;
				de_alt = parked_shape_step;
				parked_shape_offset = shape_offset;
				*p_field_pointer = hl_alt;
				hl_alt = parked_shape_offset;
				*p_shape_stepped = ((uint32_t)b << 8) | 1u;
				return;
			}
			z80_block(17);
			if (shape_byte == 0xF0u)
			{
				z80_block(33);
				if (CHANNEL(channel)->shape_loop_start != 0u)
				{
					z80_block(53);
					CHANNEL(channel)->shape_loop_count++;
					shape_pointer++;
					if (0xFFu != z80_read8(shape_pointer))
					{
						z80_block(36);
						if (CHANNEL(channel)->shape_loop_count == z80_read8(shape_pointer))
						{
							z80_block(62);
							shape_pointer++;
							current_shape_index += 2u;
							CHANNEL(channel)->shape_loop_start = 0u;
							CHANNEL(channel)->shape_loop_count = 0u;
							continue;
						}
					}
					z80_block(29);
					current_shape_index = CHANNEL(channel)->shape_loop_start;
					z80_block(56);
					shape_offset_high = 0u;
					shape_pointer = CHANNEL(channel)->shape + current_shape_index;
					continue;
				}
				z80_block(39);
				current_shape_index++;
				CHANNEL(channel)->shape_loop_start = current_shape_index;
				shape_pointer++;
				continue;
			}
			z80_block(10);
			if (shape_byte < 0xF0u)
			{
				z80_block(19);
				shape_byte = 0u - (shape_byte & 0x7Fu);
				shape_offset_high--;
				z80_block(56);
				CHANNEL(channel)->shape_index = current_shape_index;
				shape_step = ((uint32_t)shape_offset_high << 8) | shape_byte;
				shape_offset = 0u;
				count = CHANNEL(channel)->shape_depth;
				for (;;)
				{
					z80_block(19);
					shape_offset += shape_step;
					count--;
					if (count == 0u)
						break;
					z80_cycles(5);
				}
				z80_block(59);
				CHANNEL(channel)->shape_offset = shape_offset;
				parked_shape_pair = ((uint32_t)count << 8) | current_shape_index;
				b = (uint8_t)(bc_alt >> 8);
				bc_alt = parked_shape_pair;
				parked_shape_step = shape_step;
				*p_working_pitch = de_alt;
				de_alt = parked_shape_step;
				parked_shape_offset = shape_offset;
				*p_field_pointer = hl_alt;
				hl_alt = parked_shape_offset;
				*p_shape_stepped = ((uint32_t)b << 8) | 1u;
				return;
			}
			z80_block(17);
			if (shape_byte == 0xFFu)
			{
				z80_block(20);
				current_shape_index--;
				shape_pointer--;
				continue;
			}
			z80_block(65);
			shape_byte &= 0xFu;
			CHANNEL(channel)->shape_period = shape_byte;
			CHANNEL(channel)->shape_timer = shape_byte;
			current_shape_index++;
			shape_pointer++;
		}
	}
}

/* Starts an FM channel's glide (run_fm_channel 13C5, on a note while the glide is set): marks it active
   and takes its first step toward the target pitch. */
void music_glide_start(uint16_t shape_stepped, uint16_t channel, uint8_t glide_fraction, uint16_t *p_working_pitch, uint16_t *p_field_pointer)
{
	z80_block(19);
	CHANNEL(channel)->glide_active = 1u;
	music_glide(channel, &shape_stepped, p_working_pitch, p_field_pointer, &glide_fraction);
}

/* Takes one step of an FM channel's glide: moves its glide pitch toward the target pitch by the fraction
   the glide rate gives of the distance between them (at least 1), and ends the glide when the two are
   equal. */
void music_glide(uint16_t channel, uint16_t *p_shape_stepped, uint16_t *p_working_pitch, uint16_t *p_field_pointer, uint8_t *p_glide_fraction)
{
	uint32_t carry = 0, carry_alt = 0;
	uint8_t a = 0, caller_shape_stepped = 0, restored_fraction_byte = 0;
	uint16_t count = 0, glide_position = 0, glide_step = 0, hl = 0, saved_hl_value = 0, scaled_distance = 0, scaled_distance_sum = 0;
	uint16_t stack = 0, saved_scaled_distance_sum = 0;
	uint8_t glide_position_high = 0, compared_pitch_byte = 0, fraction_byte = 0, distance_nonzero_bits = 0, restored_shape_stepped = 0, parked_distance_check = 0;
	uint16_t parked_shape_stepped_pair = 0, alternate_bank_pair = 0, parked_glide_position = 0, parked_target_pitch = 0, higher_pitch = 0, spent_counter_pair = 0, parked_glide_step = 0, caller_field_pointer = 0;

	z80_block(25);
	if ((CHANNEL(channel)->glide_active & 1u) == 0u)
	{
		z80_cycles(6);
		return;
	}
	z80_block(96);
	stack = *p_working_pitch;
	parked_shape_stepped_pair = *p_shape_stepped;
	glide_step = bc_alt;
	bc_alt = parked_shape_stepped_pair;
	de_alt = *p_working_pitch;
	hl_alt = *p_field_pointer;
	scaled_distance = stack;
	glide_position = CHANNEL(channel)->glide_pitch;
	stack = glide_position;
	a_alt = *p_glide_fraction;
	*p_glide_fraction = (uint8_t)(scaled_distance >> 8);
	glide_position_high = glide_position >> 8;
	carry = *p_glide_fraction < glide_position_high;
	if (*p_glide_fraction == glide_position_high)
	{
		z80_block(18);
		*p_glide_fraction = (uint8_t)scaled_distance;
		carry = *p_glide_fraction < (uint8_t)glide_position;
		if (*p_glide_fraction == (uint8_t)glide_position)
		{
			z80_block(47);
			CHANNEL(channel)->glide_active &= ~1u;
			alternate_bank_pair = glide_step;
			*p_shape_stepped = bc_alt;
			bc_alt = alternate_bank_pair;
			parked_glide_position = stack;
			*p_working_pitch = de_alt;
			de_alt = parked_glide_position;
			parked_target_pitch = scaled_distance;
			*p_field_pointer = hl_alt;
			hl_alt = parked_target_pitch;
			return;
		}
		z80_block(10);
		if (*p_glide_fraction < (uint8_t)glide_position)
		{
			z80_block(4);
			higher_pitch = glide_position;
			glide_position = scaled_distance;
			scaled_distance = higher_pitch;
		}
	}
	else
	{
		z80_block(10);
		if (*p_glide_fraction < glide_position >> 8)
		{
			z80_block(4);
			higher_pitch = glide_position;
			glide_position = scaled_distance;
			scaled_distance = higher_pitch;
		}
		else
			z80_block(10);
	}
	z80_block(44);
	compared_pitch_byte = *p_glide_fraction;
	restored_fraction_byte = a_alt;
	a_alt = compared_pitch_byte;
	carry_alt = carry;
	glide_position = scaled_distance - glide_position;
	scaled_distance_sum = 0u;
	count = (glide_step & 0xFFu) | 0x800u;
	for (;;)
	{
		z80_block(30);
		carry = (glide_position >> 8) & 1u;
		glide_position = (glide_position & 0xFFu) | ((uint32_t)((glide_position >> 8) >> 1) << 8);
		glide_position = (glide_position & ~0xFFu) | (uint8_t)(((uint8_t)glide_position >> 1) | (carry << 7));
		fraction_byte = restored_fraction_byte;
		restored_fraction_byte = ((uint32_t)fraction_byte << 1) | (fraction_byte >> 7);
		if (fraction_byte >> 7)
		{
			z80_block(11);
			scaled_distance_sum += glide_position;
		}
		z80_block(8);
		count = (count & 0xFFu) | ((uint32_t)(uint8_t)((count >> 8) - 1u) << 8);
		if (count >> 8 == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(18);
	distance_nonzero_bits = scaled_distance_sum | (scaled_distance_sum >> 8);
	a = distance_nonzero_bits;
	if (distance_nonzero_bits == 0u)
	{
		z80_block(4);
		scaled_distance_sum = (scaled_distance_sum & ~0xFFu) | (uint8_t)(scaled_distance_sum + 1u);
	}
	z80_block(14);
	a_alt = a;
	carry = carry_alt;
	if (carry)
	{
		z80_block(33);
		glide_position = scaled_distance_sum;
		scaled_distance_sum = 0u - glide_position;
	}
	z80_block(84);
	saved_scaled_distance_sum = scaled_distance_sum;
	spent_counter_pair = count;
	caller_shape_stepped = (uint8_t)bc_alt;
	bc_alt = spent_counter_pair;
	de_alt = glide_position;
	parked_glide_step = scaled_distance_sum;
	hl = hl_alt;
	hl_alt = parked_glide_step;
	restored_shape_stepped = caller_shape_stepped;
	saved_hl_value = saved_scaled_distance_sum;
	caller_field_pointer = hl;
	*p_working_pitch = stack + saved_hl_value;
	*p_field_pointer = caller_field_pointer;
	parked_distance_check = a_alt;
	*p_glide_fraction = restored_shape_stepped;
	a_alt = parked_distance_check;
	*p_shape_stepped = (saved_hl_value & ~0xFFu) | *p_glide_fraction;
	(*p_glide_fraction)++;
}

/* Writes the channel's volume to the YM2151 operators the voice's algorithm's carrier mask selects,
   taking the value from the track's three bytes and the channel's state. */
void set_channel_operator_volume(uint16_t channel, uint8_t volume_update_flags, uint16_t *p_channel_flags_pair, uint16_t *p_fm_address_port, uint16_t *p_fm_data_port)
{
	uint32_t carry = 0;
	uint8_t a = 0, attenuation = 0, b = 0, c = 0, carrier_mask = 0, level_step = 0, level_to_write = 0, operator_register = 0, register_number = 0, restored_flags_low = 0;
	uint16_t bc = 0, connection_pointer = 0, field_pointer = 0, field_pointer_plus_one = 0, fm_chip_data_port = 0;
	uint8_t algorithm = 0, first_stepped_level = 0, second_stepped_level = 0, third_stepped_level = 0, first_written_level = 0, second_written_level = 0, third_written_level = 0;
	uint16_t parked_flags_pair = 0, parked_address_port = 0, parked_data_port = 0, silenced_pair = 0, silenced_alternate_de = 0, silenced_record_pointer = 0, stepped_pair = 0, stepped_alternate_de = 0, stepped_data_port = 0, written_pair = 0, written_alternate_de = 0, written_data_port = 0;

	z80_block(107);
	a_alt = volume_update_flags;
	parked_flags_pair = *p_channel_flags_pair;
	carrier_mask = (uint8_t)(bc_alt >> 8);
	bc_alt = parked_flags_pair;
	parked_address_port = *p_fm_address_port;
	connection_pointer = de_alt;
	de_alt = parked_address_port;
	parked_data_port = *p_fm_data_port;
	field_pointer = hl_alt;
	hl_alt = parked_data_port;
	field_pointer++;
	operator_register = z80_read8(field_pointer);
	field_pointer++;
	operator_register += z80_read8(field_pointer);
	field_pointer++;
	attenuation = fm_level_offset + (operator_register + z80_read8(field_pointer));
	a = fm_fade_attenuation + attenuation;
	if (a >> 7 != 0u)
	{
		z80_block(17);
		bc = (*p_channel_flags_pair & 0xFFu) | ((uint32_t)carrier_mask << 8);
		bc = fm_write_register_and_clear(bc, field_pointer, a);
		z80_block(24);
		a -= 8u;
		bc = fm_write_register_and_clear(bc, field_pointer, a);
		z80_block(24);
		a -= 8u;
		bc = fm_write_register_and_clear(bc, field_pointer, a);
		z80_block(24);
		a -= 8u;
		bc = fm_write_register_and_clear(bc, field_pointer, a);
		b = (uint8_t)(bc >> 8);
		z80_block(14);
		silenced_pair = ((uint32_t)b << 8) | attenuation;
		b = (uint8_t)(bc_alt >> 8);
		c = (uint8_t)bc_alt;
		bc_alt = silenced_pair;
		silenced_alternate_de = connection_pointer;
		*p_fm_address_port = de_alt;
		de_alt = silenced_alternate_de;
		silenced_record_pointer = field_pointer;
		*p_fm_data_port = hl_alt;
		hl_alt = silenced_record_pointer;
		*p_channel_flags_pair = ((uint32_t)b << 8) | c;
		return;
	}
	z80_block(135);
	a_alt = a;
	field_pointer_plus_one = field_pointer + 1u;
	a = z80_read8(field_pointer_plus_one) & 7u;
	b = carrier_masks[a];
	fm_chip_data_port = 0xF801u;
	algorithm = a;
	a = a_alt;
	a_alt = algorithm;
	restored_flags_low = a;
	a = current_channel_index + 0x78u;
	if (((CHANNEL(channel)->flags >> 2) & 1u) != 0u)
	{
		z80_block(17);
		bc = ((uint32_t)b << 8) | restored_flags_low;
		fm_operator_level_step(fm_chip_data_port, &bc, &field_pointer_plus_one, &a);
		b = (uint8_t)(bc >> 8);
		z80_block(28);
		first_stepped_level = a;
		a = a_alt;
		a_alt = first_stepped_level;
		a -= 8u;
		bc = ((uint32_t)b << 8) | restored_flags_low;
		fm_operator_level_step(fm_chip_data_port, &bc, &field_pointer_plus_one, &a);
		b = (uint8_t)(bc >> 8);
		z80_block(28);
		second_stepped_level = a;
		a = a_alt;
		a_alt = second_stepped_level;
		a -= 8u;
		bc = ((uint32_t)b << 8) | restored_flags_low;
		fm_operator_level_step(fm_chip_data_port, &bc, &field_pointer_plus_one, &a);
		b = (uint8_t)(bc >> 8);
		z80_block(28);
		third_stepped_level = a;
		register_number = a_alt;
		a_alt = third_stepped_level;
		register_number -= 8u;
		bc = ((uint32_t)b << 8) | restored_flags_low;
		fm_operator_level_step(fm_chip_data_port, &bc, &field_pointer_plus_one, &register_number);
		b = (uint8_t)(bc >> 8);
		z80_block(14);
		stepped_pair = ((uint32_t)b << 8) | restored_flags_low;
		b = (uint8_t)(bc_alt >> 8);
		c = (uint8_t)bc_alt;
		bc_alt = stepped_pair;
		stepped_alternate_de = field_pointer_plus_one;
		*p_fm_address_port = de_alt;
		de_alt = stepped_alternate_de;
		stepped_data_port = fm_chip_data_port;
		*p_fm_data_port = hl_alt;
		hl_alt = stepped_data_port;
		*p_channel_flags_pair = ((uint32_t)b << 8) | c;
		return;
	}
	z80_block(17);
	level_to_write = restored_flags_low;
	wait_ready_and_write_value(level_to_write, fm_chip_data_port, &field_pointer_plus_one, &a);
	z80_block(26);
	b = b >> 1;
	carry = b & 1u;
	b = b >> 1;
	if (carry)
	{
		z80_block(28);
		first_written_level = a;
		a = a_alt;
		a_alt = first_written_level;
		a -= 8u;
		level_step = restored_flags_low;
		wait_ready_and_write_value(level_step, fm_chip_data_port, &field_pointer_plus_one, &a);
		z80_block(18);
		carry = b & 1u;
		b = b >> 1;
		if (carry)
		{
			z80_block(28);
			second_written_level = a;
			a = a_alt;
			a_alt = second_written_level;
			a -= 8u;
			level_step = restored_flags_low;
			wait_ready_and_write_value(level_step, fm_chip_data_port, &field_pointer_plus_one, &a);
			z80_block(18);
			carry = b & 1u;
			b = b >> 1;
			if (carry)
			{
				z80_block(28);
				third_written_level = a;
				register_number = a_alt;
				a_alt = third_written_level;
				register_number -= 8u;
				level_step = restored_flags_low;
				wait_ready_and_write_value(level_step, fm_chip_data_port, &field_pointer_plus_one, &register_number);
			}
		}
	}
	z80_block(14);
	written_pair = ((uint32_t)b << 8) | restored_flags_low;
	b = (uint8_t)(bc_alt >> 8);
	c = (uint8_t)bc_alt;
	bc_alt = written_pair;
	written_alternate_de = field_pointer_plus_one;
	*p_fm_address_port = de_alt;
	de_alt = written_alternate_de;
	written_data_port = fm_chip_data_port;
	*p_fm_data_port = hl_alt;
	hl_alt = written_data_port;
	*p_channel_flags_pair = ((uint32_t)b << 8) | c;
}

/* Reads the voice number that follows the track's command byte and writes that FM voice's operator
   settings (connection, detune/multiple, attack, decay, release and total levels) into the record of the
   YM2151 channel the track plays on, so its notes sound with that voice. */
uint16_t load_fm_voice(uint16_t parked_register_pair, uint16_t track_pointer, uint16_t parked_data_port, uint16_t channel)
{
	uint8_t c1_release = 0, c1_total_level = 0, c2_total_level = 0, connection = 0, fm_register = 0, m1_release = 0, m1_total_level = 0, m2_release = 0, m2_total_level = 0, register_number = 0;
	uint16_t bc = 0, fm_address_port = 0, fm_chip_data_port = 0, fm_data_port = 0, voice_data_pointer = 0;
	uint8_t connection_register = 0, parked_connection = 0, parked_m1_total_level = 0, parked_m1_release = 0, parked_c1_total_level = 0, parked_c1_release = 0, parked_m2_total_level = 0, parked_m2_release = 0, parked_c2_total_level = 0;
	uint16_t parked_address_port = 0;

	z80_block(189);
	CHANNEL(channel)->flags |= 4u;
	track_pointer++;
	bc_alt = parked_register_pair;
	de_alt = track_pointer;
	hl_alt = parked_data_port;
	voice_data_pointer = z80_read8(track_pointer);
	fm_data_port = voice_data_pointer * 2u;
	bc = fm_data_port;
	bc = fm_voice_pointers[bc / 2u];
	fm_address_port = FM_F800;
	fm_chip_data_port = 0xF801u;
	fm_register = current_channel_index + 0x20u;
	fm_register = fm_chip_byte_write(bc, fm_address_port, fm_chip_data_port, fm_register);
	z80_block(58);
	connection_register = fm_register;
	connection = a_alt & 0x3Fu;
	CHANNEL(channel)->connection = connection;
	parked_connection = connection;
	a_alt = parked_connection;
	m1_total_level = connection_register + 0x20u;
	fm_voice_write_byte(fm_address_port, fm_chip_data_port, &bc, &m1_total_level);
	z80_block(47);
	CHANNEL(channel)->m1_total_level = m1_total_level;
	parked_m1_total_level = m1_total_level;
	m1_release = a_alt;
	a_alt = parked_m1_total_level;
	m1_release += 0x40u;
	apply_next_voice_byte(fm_address_port, fm_chip_data_port, &bc, &m1_release);
	z80_block(24);
	m1_release += 0x20u;
	apply_next_voice_byte(fm_address_port, fm_chip_data_port, &bc, &m1_release);
	z80_block(24);
	m1_release += 0x20u;
	fm_voice_write_byte(fm_address_port, fm_chip_data_port, &bc, &m1_release);
	z80_block(47);
	CHANNEL(channel)->m1_release = m1_release;
	parked_m1_release = m1_release;
	c1_total_level = a_alt;
	a_alt = parked_m1_release;
	c1_total_level -= 0x70u;
	fm_voice_write_byte(fm_address_port, fm_chip_data_port, &bc, &c1_total_level);
	z80_block(47);
	CHANNEL(channel)->c1_total_level = c1_total_level;
	parked_c1_total_level = c1_total_level;
	c1_release = a_alt;
	a_alt = parked_c1_total_level;
	c1_release += 0x40u;
	apply_next_voice_byte(fm_address_port, fm_chip_data_port, &bc, &c1_release);
	z80_block(24);
	c1_release += 0x20u;
	apply_next_voice_byte(fm_address_port, fm_chip_data_port, &bc, &c1_release);
	z80_block(24);
	c1_release += 0x20u;
	fm_voice_write_byte(fm_address_port, fm_chip_data_port, &bc, &c1_release);
	z80_block(47);
	CHANNEL(channel)->c1_release = c1_release;
	parked_c1_release = c1_release;
	m2_total_level = a_alt;
	a_alt = parked_c1_release;
	m2_total_level += 0x78u;
	fm_voice_write_byte(fm_address_port, fm_chip_data_port, &bc, &m2_total_level);
	z80_block(47);
	CHANNEL(channel)->m2_total_level = m2_total_level;
	parked_m2_total_level = m2_total_level;
	m2_release = a_alt;
	a_alt = parked_m2_total_level;
	m2_release += 0x40u;
	apply_next_voice_byte(fm_address_port, fm_chip_data_port, &bc, &m2_release);
	z80_block(24);
	m2_release += 0x20u;
	apply_next_voice_byte(fm_address_port, fm_chip_data_port, &bc, &m2_release);
	z80_block(24);
	m2_release += 0x20u;
	fm_voice_write_byte(fm_address_port, fm_chip_data_port, &bc, &m2_release);
	z80_block(47);
	CHANNEL(channel)->m2_release = m2_release;
	parked_m2_release = m2_release;
	c2_total_level = a_alt;
	a_alt = parked_m2_release;
	c2_total_level -= 0x70u;
	fm_voice_write_byte(fm_address_port, fm_chip_data_port, &bc, &c2_total_level);
	z80_block(47);
	CHANNEL(channel)->c2_total_level = c2_total_level;
	parked_c2_total_level = c2_total_level;
	register_number = a_alt;
	a_alt = parked_c2_total_level;
	register_number += 0x40u;
	apply_next_voice_byte(fm_address_port, fm_chip_data_port, &bc, &register_number);
	z80_block(24);
	register_number += 0x20u;
	apply_next_voice_byte(fm_address_port, fm_chip_data_port, &bc, &register_number);
	z80_block(24);
	register_number += 0x20u;
	fm_voice_write_byte(fm_address_port, fm_chip_data_port, &bc, &register_number);
	z80_block(33);
	CHANNEL(channel)->c2_release = register_number;
	bc_alt = bc;
	parked_address_port = fm_address_port;
	track_pointer = de_alt;
	de_alt = parked_address_port;
	hl_alt = fm_chip_data_port;
	return track_pointer;
}

/* Runs one pass of an FM sound effect on its YM2151 channel: counts the record's tick timer down, reads
   the effect's track (its own command table at 2417: voice, volume, fade, slide, random modulation,
   shape, glide, repeats and calls), steps the slide, the random modulation, the shape, the glide and the
   fade, and writes the effect's pitch and volume to the chip. */
uint16_t fm_effect_run(uint16_t fm_address_port, uint16_t channel, uint16_t channel_2)
{
	bool note_is_tied = false;
	uint32_t zero = 0, carry = 0, zero_alt = 0, carry_alt = 0;
	uint8_t a = 0, b = 0, base_pitch_low = 0, c = 0, c1_release = 0, c2_release = 0, count = 0, dynamic = 0, dynamic_scale = 0, fade_step = 0, flags = 0, flags_2 = 0, high_byte = 0, lfo_delay = 0, lfo_ramp_period = 0, lfo_sensitivity = 0, low_byte = 0, m1_release = 0, m2_release = 0, priority = 0, priority_step = 0, random_period = 0, register_number = 0, register_value = 0, register_value_2 = 0, segment_pass = 0, shape_delay = 0, shape_number = 0, slide_period = 0, sweep_volume_step = 0, tick_period = 0, volume_flags = 0;
	uint16_t bc = 0, caller_pair = 0, de = 0, fm_address_port_2 = 0, fm_data_port = 0, hl = 0, key_pitch = 0, pitch_slide_offset = 0, register_number_pair = 0, register_value_3 = 0, release_rate = 0, sweep_pitch = 0, track_pointer = 0;
	uint16_t stack = 0;
	uint8_t tick_timer = 0, priority_2 = 0, lfo_delay_timer = 0, lfo_ramp_timer = 0, lfo_ramp_bits = 0, sweep_count = 0, sweep_timer = 0, jump_target_high = 0, call_target_high = 0, second_call_target_high = 0, pitch_low_byte = 0, pending_volume_flags = 0;
	uint16_t parked_lfo_sensitivity_pair = 0, parked_fm_data_port = 0, pitch_before_slide_offset = 0, field_pointer_before_slide_offset = 0, pitch_before_shape_delta = 0, field_pointer_before_shape_delta = 0, pitch_before_random_offset = 0, field_pointer_before_random_offset = 0, parked_fm_address_port = 0, track_base_pitch = 0, field_pointer_at_base_pitch = 0, pitch_before_transposition = 0, field_pointer_before_transposition = 0, pitch_before_detune = 0, field_pointer_before_detune = 0, note_pitch_before_shape_delta = 0, note_field_pointer_before_shape_delta = 0, note_pitch_before_random_offset = 0, note_field_pointer_before_random_offset = 0;

	z80_block(60);
	flags = CHANNEL(channel - 0x2u)->flags;
	channel++;
	priority_step = CHANNEL(channel - 0x3u)->fm_effect.priority_step;
	channel++;
	tick_period = CHANNEL(channel - 0x4u)->fm_effect.tick_period;
	channel++;
	tick_timer = CHANNEL(channel - 0x5u)->fm_effect.tick_timer;
	CHANNEL(channel - 0x5u)->fm_effect.tick_timer = tick_timer - 1u;
	if (tick_timer != 1u)
	{
		z80_block(13);
		if (flags >> 7 != 0u)
		{
			z80_cycles(6);
			return fm_address_port;
		}
		z80_block(18);
		if ((flags >> 5) & 1u)
		{
			z80_block(33);
			priority_2 = CHANNEL(channel_2)->priority;
			priority = priority_2 - priority_step;
			if (priority_step <= priority_2)
			{
				z80_block(19);
				CHANNEL(channel_2)->priority = priority;
			}
		}
		z80_block(33);
		lfo_ramp_period = CHANNEL(channel_2)->fm_effect.lfo_ramp_period;
		if (lfo_ramp_period != 0u)
		{
			z80_block(33);
			lfo_delay_timer = CHANNEL(channel_2)->lfo_delay_timer;
			CHANNEL(channel_2)->lfo_delay_timer = lfo_delay_timer - 1u;
			if (lfo_delay_timer == 1u)
			{
				z80_block(56);
				CHANNEL(channel_2)->lfo_delay_timer++;
				lfo_ramp_timer = CHANNEL(channel_2)->fm_effect.lfo_ramp_timer;
				CHANNEL(channel_2)->fm_effect.lfo_ramp_timer = lfo_ramp_timer - 1u;
				if (lfo_ramp_timer == 1u)
				{
					z80_block(62);
					CHANNEL(channel_2)->fm_effect.lfo_ramp_timer = lfo_ramp_period;
					lfo_sensitivity = CHANNEL(channel_2)->fm_effect.lfo_sensitivity + 0x11u;
					if (lfo_sensitivity >= 0x88u)
					{
						z80_block(7);
						lfo_sensitivity = 0x77u;
					}
					z80_block(118);
					CHANNEL(channel_2)->fm_effect.lfo_sensitivity = lfo_sensitivity;
					b = lfo_sensitivity;
					c = lfo_sensitivity & 0x70u;
					a = (((b >> 1) | ((uint32_t)b << 7)) & 3u) | c;
					parked_lfo_sensitivity_pair = ((uint32_t)b << 8) | c;
					b = (uint8_t)(bc_alt >> 8);
					bc_alt = parked_lfo_sensitivity_pair;
					de_alt = fm_address_port;
					hl_alt = channel;
					hl = 0xF801u;
					de = FM_F800;
					c = a;
					register_number = current_channel_index + 0x38u;
					register_value_2 = c;
					write_fm_register(register_value_2, de, hl, register_number);
					z80_block(4);
					bc_alt = ((uint32_t)b << 8) | c;
					de_alt = de;
					parked_fm_data_port = hl;
					channel = hl_alt;
					hl_alt = parked_fm_data_port;
				}
			}
		}
		z80_block(62);
		channel = IN_PAGE(channel, (uint8_t)(0x15u + channel));
		de = z80_read8(channel);
		channel++;
		de |= (uint32_t)z80_read8(channel) << 8;
		channel++;
		if (z80_read8(channel) != 0u)
		{
			z80_cycles(7);
			fm_effect_slide_step(channel_2, &de, &channel);
		}
		z80_block(72);
		channel++;
		c = z80_read8(channel);
		channel++;
		b = z80_read8(channel);
		pitch_before_slide_offset = de;
		field_pointer_before_slide_offset = channel;
		de = pitch_before_slide_offset + (((uint32_t)b << 8) | c);
		hl = field_pointer_before_slide_offset + 1u;
		if (z80_read8(hl) != 0u)
		{
			z80_cycles(7);
			pitch_slide_offset = ((uint32_t)b << 8) | c;
			fm_effect_shape_step(pitch_slide_offset, channel_2, &de, &hl);
		}
		z80_block(72);
		hl++;
		c = z80_read8(hl);
		hl++;
		pitch_before_shape_delta = de;
		field_pointer_before_shape_delta = hl;
		de = pitch_before_shape_delta + (((uint32_t)z80_read8(hl) << 8) | c);
		hl = field_pointer_before_shape_delta + 1u;
		a = z80_read8(hl);
		if (a != 0u)
		{
			z80_cycles(7);
			fm_effect_random_step(channel_2, a, &de, &hl);
		}
		z80_block(72);
		hl++;
		c = z80_read8(hl);
		hl++;
		b = z80_read8(hl);
		pitch_before_random_offset = de;
		field_pointer_before_random_offset = hl;
		de = pitch_before_random_offset + (((uint32_t)b << 8) | c);
		hl = field_pointer_before_random_offset + 1u;
		a = z80_read8(hl);
		if (a != 0u)
		{
			z80_cycles(7);
			bc = ((uint32_t)b << 8) | c;
			fm_effect_glide(channel_2, a, &bc, &de, &hl);
			b = (uint8_t)(bc >> 8);
			c = (uint8_t)bc;
		}
		z80_block(63);
		hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
		z80_write8(hl, (uint8_t)de);
		hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
		z80_write8(hl, de >> 8);
		stack = de;
		bc_alt = ((uint32_t)b << 8) | c;
		de_alt = de;
		hl_alt = hl + 2u;
		hl = stack;
		a = (uint8_t)(hl >> 8);
		for (;;)
		{
			z80_block(17);
			if (a < 0x18u)
				break;
			z80_block(17);
			a -= 0x18u;
		}
		z80_block(168);
		key_pitch = (hl & 0xFFu) | ((uint32_t)a << 8);
		CHANNEL(channel_2)->fm_effect.key_pitch = key_pitch;
		key_pitch = key_pitch * 2u * 2u;
		register_number = current_channel_index + 0x28u;
		b = (uint8_t)key_pitch;
		fm_address_port = FM_F800;
		c = key_codes[key_pitch >> 8];
		fm_data_port = 0xF801u;
		register_value_2 = c;
		write_fm_register(register_value_2, fm_address_port, fm_data_port, register_number);
		z80_block(28);
		c = b;
		register_number += 8u;
		register_value_2 = c;
		write_fm_register(register_value_2, fm_address_port, fm_data_port, register_number);
		z80_block(14);
		volume_flags = 0u;
		caller_pair = ((uint32_t)b << 8) | c;
		fm_effect_set_volume(channel_2, volume_flags, &caller_pair, &fm_address_port, &fm_data_port);
		return fm_address_port;
	}
	z80_block(59);
	CHANNEL(channel - 0x5u)->fm_effect.tick_timer = tick_period;
	channel++;
	track_pointer = (uint8_t)CHANNEL(channel - 0x6u)->track;
	channel++;
	track_pointer |= (uint32_t)(uint8_t)(CHANNEL(channel - 0x7u)->track >> 8u) << 8;
	stack = channel;
	if (((flags >> 1) & 1u) != 0u)
	{
		z80_cycles(5);
		z80_block(6);
		track_pointer++;
	}
	else
	{
		z80_block(33);
		CHANNEL(channel_2)->flags |= 0x20u;
		if (((flags >> 1) & 1u) == 0u)
		{
			z80_block(78);
			bc_alt = ((uint32_t)priority_step << 8) | flags;
			de_alt = track_pointer + 1u;
			hl_alt = channel;
			a = current_channel_index;
			b = a;
			de = FM_F800;
			hl = 0xF801u;
			a += 0x38u;
			register_value_2 = 0u;
			write_fm_register(register_value_2, de, hl, a);
			z80_block(28);
			register_number = 8u;
			register_value_2 = b;
			write_fm_register(register_value_2, de, hl, register_number);
			z80_block(47);
			register_number = b - 0x20u;
			register_value_3 = CHANNEL(channel_2)->fm_effect.m1_release;
			write_byte_when_ready(de, hl, &register_value_3, &register_number);
			z80_block(43);
			register_number += 0x10u;
			register_value_3 = CHANNEL(channel_2)->fm_effect.c1_release;
			write_byte_when_ready(de, hl, &register_value_3, &register_number);
			z80_block(43);
			register_number -= 8u;
			register_value_3 = CHANNEL(channel_2)->fm_effect.m2_release;
			write_byte_when_ready(de, hl, &register_value_3, &register_number);
			z80_block(43);
			register_number += 0x10u;
			bc = CHANNEL(channel_2)->fm_effect.c2_release;
			write_byte_when_ready(de, hl, &bc, &register_number);
			c = (uint8_t)bc;
			z80_block(22);
			bc_alt = ((uint32_t)b << 8) | c;
			parked_fm_address_port = de;
			track_pointer = de_alt;
			de_alt = parked_fm_address_port;
			hl_alt = hl;
		}
		else
		{
			z80_block(6);
			track_pointer++;
		}
	}
	for (;;)
	{
		z80_block(24);
		register_number = z80_read8(track_pointer);
		if (register_number == 0xDFu)
		{
			z80_block(30);
			if (((CHANNEL(channel_2)->flags >> 6) & 1u) != 0u)
			{
				z80_block(33);
				CHANNEL(channel_2)->flags &= 0xBFu;
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(33);
			CHANNEL(channel_2)->flags |= 0x40u;
			z80_block(6);
			track_pointer++;
			continue;
		}
		z80_block(30);
		note_is_tied = ((CHANNEL(channel_2)->flags >> 6) & 1u) != 0u;
		if (note_is_tied)
			break;
		z80_block(17);
		if (register_number < 0xD0u)
			break;
		z80_block(71);
		register_number += 0x30u;
		c = ((uint32_t)register_number << 1) | (register_number >> 7);
		b = 0u;
		hl = TABLE16(track_commands, c);
		switch (hl)
		{
		case 0x001FC9u:
			z80_block(73);
			c = TABLE8(volume_steps, (uint16_t)(((uint32_t)b << 8) | (z80_read8(track_pointer) & 0xFu)));
			count = CHANNEL(channel_2)->fm_effect.dynamic_scale + 1u;
			dynamic = 0u;
			for (;;)
			{
				z80_block(12);
				dynamic += c;
				count--;
				if (count == 0u)
					break;
				z80_cycles(5);
			}
			z80_block(52);
			CHANNEL(channel_2)->fm_effect.dynamic = dynamic;
			CHANNEL(channel_2)->flags |= 8u;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x001FE4u:
			z80_block(30);
			track_pointer++;
			dynamic_scale = z80_read8(track_pointer);
			if (dynamic_scale < 0x13u)
			{
				z80_block(29);
				CHANNEL(channel_2)->fm_effect.dynamic_scale = dynamic_scale;
			}
			else
			{
				z80_block(7);
				dynamic_scale = 0x12u;
				z80_block(29);
				CHANNEL(channel_2)->fm_effect.dynamic_scale = dynamic_scale;
			}
			z80_block(6);
			track_pointer++;
			continue;
		case 0x001FF3u:
			z80_block(108);
			track_pointer++;
			a = z80_read8(track_pointer);
			a = (a >> 1) | ((uint32_t)a << 7);
			a_alt = (((a >> 1) | ((uint32_t)a << 7)) & 0xC0u) | CHANNEL(channel_2)->fm_effect.connection;
			fm_data_port = 0xF801u;
			register_number = current_channel_index + 0x20u;
			bc = FM_F800;
			write_when_chip_ready(bc, fm_data_port, register_number);
			z80_block(10);
			z80_block(6);
			track_pointer++;
			continue;
		case 0x00200Eu:
			z80_block(158);
			AT8(CHANNEL(stack - 0x7u)->track, 1) = track_pointer >> 8;
			CHANNEL(channel_2)->flags |= 0x80u;
			AS8(CHANNEL(channel_2)->track) = (uint8_t)track_pointer;
			CHANNEL(channel_2)->fm_effect.tick_timer = CHANNEL(channel_2)->fm_effect.tick_period;
			fm_address_port = FM_F800;
			fm_data_port = 0xF801u;
			c = current_channel_index;
			register_number = 8u;
			register_value_2 = c;
			write_fm_register(register_value_2, fm_address_port, fm_data_port, register_number);
			z80_block(47);
			register_number = c - 0x20u;
			register_value_3 = CHANNEL(channel_2)->fm_effect.m1_release;
			write_byte_when_ready(fm_address_port, fm_data_port, &register_value_3, &register_number);
			z80_block(43);
			register_number += 0x10u;
			register_value_3 = CHANNEL(channel_2)->fm_effect.c1_release;
			write_byte_when_ready(fm_address_port, fm_data_port, &register_value_3, &register_number);
			z80_block(43);
			register_number -= 8u;
			register_value_3 = CHANNEL(channel_2)->fm_effect.m2_release;
			write_byte_when_ready(fm_address_port, fm_data_port, &register_value_3, &register_number);
			z80_block(36);
			register_number += 0x10u;
			register_value_3 = CHANNEL(channel_2)->fm_effect.c2_release;
			write_byte_when_ready(fm_address_port, fm_data_port, &register_value_3, &register_number);
			return fm_address_port;
		case 0x00204Du:
			z80_block(30);
			if (((CHANNEL(channel_2)->flags >> 6) & 1u) != 0u)
			{
				z80_block(33);
				CHANNEL(channel_2)->flags &= 0xBFu;
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(33);
			CHANNEL(channel_2)->flags |= 0x40u;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x002062u:
			z80_block(126);
			track_pointer++;
			a = z80_read8(track_pointer) & 0x10u;
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			CHANNEL(channel_2)->flags = (a >> 1) | ((uint32_t)a << 7) | 1u;
			track_pointer++;
			a = z80_read8(track_pointer);
			CHANNEL(channel_2)->fm_effect.tick_period = a;
			CHANNEL(channel_2)->fm_effect.tick_timer = a;
			bc = ((uint32_t)b << 8) | c;
			fm_effect_load_voice(channel_2, &bc, &track_pointer, &hl);
			z80_block(65);
			track_pointer++;
			CHANNEL(channel_2)->fm_effect.volume = z80_read8(track_pointer);
			CHANNEL(channel_2)->flags |= 0x20u;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x002085u:
			z80_block(68);
			track_pointer++;
			a = z80_read8(track_pointer) & 0x10u;
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			CHANNEL(channel_2)->flags = (a >> 1) | ((uint32_t)a << 7) | 1u;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x002094u:
			z80_block(61);
			track_pointer++;
			a = z80_read8(track_pointer);
			CHANNEL(channel_2)->fm_effect.tick_period = a;
			CHANNEL(channel_2)->fm_effect.tick_timer = a;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x00209Fu:
			z80_block(17);
			bc = ((uint32_t)b << 8) | c;
			fm_effect_load_voice(channel_2, &bc, &track_pointer, &hl);
			b = (uint8_t)(bc >> 8);
			c = (uint8_t)bc;
			z80_block(30);
			if (((CHANNEL(channel_2)->flags >> 1) & 1u) == 0u)
			{
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(10);
			z80_block(23);
			CHANNEL(channel_2)->flags |= 0x20u;
		case 0x002296u:
			break;
		case 0x0020ACu:
			z80_block(65);
			track_pointer++;
			CHANNEL(channel_2)->fm_effect.volume = z80_read8(track_pointer);
			CHANNEL(channel_2)->flags |= 8u;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x0020B8u:
			z80_block(46);
			track_pointer++;
			shape_number = z80_read8(track_pointer);
			CHANNEL(channel_2)->fm_effect.shape_number = shape_number;
			if (shape_number == 0u)
			{
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(185);
			c = ((uint32_t)shape_number << 1) | (shape_number >> 7);
			hl = fm_shapes_ADDRESS + (((uint32_t)b << 8) | c);
			c = TABLE8(fm_shapes, (uint16_t)(((uint32_t)b << 8) | c));
			b = SOUND_ROM8(hl + 1u);
			CHANNEL(channel_2)->fm_effect.shape = ((uint32_t)b << 8) | c;
			track_pointer++;
			a = z80_read8(track_pointer) & ~0xFu;
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			CHANNEL(channel_2)->shape_delay = ((a >> 1) | ((uint32_t)a << 7)) + 1u;
			CHANNEL(channel_2)->fm_effect.shape_depth = z80_read8(track_pointer) & 0xFu;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x0020E4u:
			z80_block(46);
			track_pointer++;
			random_period = z80_read8(track_pointer);
			CHANNEL(channel_2)->fm_effect.random_period = random_period;
			if (random_period == 0u)
			{
				z80_block(48);
				CHANNEL(channel_2)->fm_effect.random_offset = ((uint32_t)random_period << 8) | random_period;
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(138);
			track_pointer++;
			AT8(CHANNEL(channel_2)->fm_effect.random_mask, 1) = z80_read8(track_pointer);
			track_pointer++;
			AS8(CHANNEL(channel_2)->fm_effect.random_mask) = z80_read8(track_pointer);
			track_pointer++;
			AT8(CHANNEL(channel_2)->fm_effect.random_base, 1) = z80_read8(track_pointer);
			track_pointer++;
			AS8(CHANNEL(channel_2)->fm_effect.random_base) = z80_read8(track_pointer);
			z80_block(6);
			track_pointer++;
			continue;
		case 0x00210Du:
			z80_block(50);
			track_pointer++;
			slide_period = z80_read8(track_pointer);
			CHANNEL(channel_2)->fm_effect.slide_period = slide_period;
			if (slide_period == 0u)
			{
				z80_block(48);
				CHANNEL(channel_2)->fm_effect.slide_offset = 0u;
			}
			else
			{
				z80_block(73);
				track_pointer++;
				zero = (z80_read8(track_pointer) & 0x80u) == 0u;
				carry = 0u;
				zero_alt = zero;
				carry_alt = carry;
				b = z80_read8(track_pointer) & 0x7Fu;
				track_pointer++;
				a = z80_read8(track_pointer);
				c = a;
				a_alt = a;
				zero = zero_alt;
				carry = carry_alt;
				if (zero)
				{
					z80_block(38);
					CHANNEL(channel_2)->fm_effect.slide_step = ((uint32_t)b << 8) | c;
					z80_block(48);
					CHANNEL(channel_2)->fm_effect.slide_offset = 0u;
				}
				else
				{
					z80_block(33);
					hl = 0u - (((uint32_t)b << 8) | c) - carry;
					c = (uint8_t)hl;
					b = (uint8_t)(hl >> 8);
					z80_block(38);
					CHANNEL(channel_2)->fm_effect.slide_step = ((uint32_t)b << 8) | c;
					z80_block(48);
					CHANNEL(channel_2)->fm_effect.slide_offset = 0u;
				}
			}
			z80_block(6);
			track_pointer++;
			continue;
		case 0x00213Fu:
			z80_block(46);
			track_pointer++;
			a = z80_read8(track_pointer);
			CHANNEL(channel_2)->fm_effect.fade_period = a;
			if (a == 0u)
			{
				z80_block(48);
				CHANNEL(channel_2)->fm_effect.fade_step = a;
				CHANNEL(channel_2)->fm_effect.fade = b;
			}
			else
			{
				z80_block(61);
				CHANNEL(channel_2)->fm_effect.fade_timer = a;
				track_pointer++;
				fade_step = z80_read8(track_pointer);
				c = fade_step;
				fade_step &= 0x7Fu;
				if (c >> 7 != 0u)
				{
					z80_block(48);
					CHANNEL(channel_2)->fm_effect.fade_step = fade_step;
					CHANNEL(channel_2)->fm_effect.fade = b;
				}
				else
				{
					z80_block(8);
					fade_step = 0u - fade_step;
					z80_block(48);
					CHANNEL(channel_2)->fm_effect.fade_step = fade_step;
					CHANNEL(channel_2)->fm_effect.fade = b;
				}
			}
			z80_block(6);
			track_pointer++;
			continue;
		case 0x002160u:
			z80_block(47);
			fm_address_port_2 = FM_F800;
			b = 0x18u;
			track_pointer++;
			register_value = z80_read8(track_pointer);
			register_number_pair = (bc & 0xFFu) | 0x1800u;
			fm_address_port_2 = track_store_pair_after_run(register_number_pair, fm_address_port_2, register_value);
			z80_block(41);
			b++;
			track_pointer++;
			register_value = z80_read8(track_pointer) | 0x80u;
			register_number_pair = (register_number_pair & 0xFFu) | ((uint32_t)b << 8);
			fm_address_port_2 = track_store_pair_after_run(register_number_pair, fm_address_port_2, register_value);
			z80_block(37);
			track_pointer++;
			register_value = z80_read8(track_pointer) & 0x7Fu;
			register_number_pair = (register_number_pair & 0xFFu) | ((uint32_t)b << 8);
			fm_address_port_2 = track_store_pair_after_run(register_number_pair, fm_address_port_2, register_value);
			z80_block(44);
			track_pointer++;
			register_value = z80_read8(track_pointer) & 3u;
			bc = (register_number_pair & 0xFFu) | 0x1B00u;
			track_store_pair_after_run(bc, fm_address_port_2, register_value);
			z80_block(36);
			lfo_ramp_bits = z80_read8(track_pointer) & ~0xFu;
			lfo_ramp_period = (lfo_ramp_bits >> 1) | ((uint32_t)lfo_ramp_bits << 7);
			lfo_ramp_period = (lfo_ramp_period >> 1) | ((uint32_t)lfo_ramp_period << 7);
			lfo_ramp_period = (lfo_ramp_period >> 1) | ((uint32_t)lfo_ramp_period << 7);
			if (lfo_ramp_bits != 0u)
			{
				z80_block(19);
				CHANNEL(channel_2)->fm_effect.lfo_ramp_period = lfo_ramp_period;
				z80_block(42);
				track_pointer++;
				CHANNEL(channel_2)->lfo_delay = z80_read8(track_pointer);
			}
			else
			{
				z80_block(4);
				lfo_ramp_period++;
				z80_block(19);
				CHANNEL(channel_2)->fm_effect.lfo_ramp_period = lfo_ramp_period;
				z80_block(42);
				track_pointer++;
				CHANNEL(channel_2)->lfo_delay = z80_read8(track_pointer);
			}
			z80_block(6);
			track_pointer++;
			continue;
		case 0x00218Fu:
			z80_block(42);
			track_pointer++;
			CHANNEL(channel_2)->lfo_delay = z80_read8(track_pointer);
			z80_block(6);
			track_pointer++;
			continue;
		case 0x002197u:
			z80_block(42);
			track_pointer++;
			CHANNEL(channel_2)->fm_effect.glide_rate = z80_read8(track_pointer);
			z80_block(6);
			track_pointer++;
			continue;
		case 0x00219Fu:
			z80_block(42);
			track_pointer++;
			a = z80_read8(track_pointer);
			c = a;
			a &= 0x7Fu;
			if (c >> 7 == 0u)
			{
				z80_block(48);
				CHANNEL(channel_2)->fm_effect.detune = ((uint32_t)b << 8) | a;
			}
			else
			{
				z80_block(12);
				a = 0u - a;
				b--;
				z80_block(48);
				CHANNEL(channel_2)->fm_effect.detune = ((uint32_t)b << 8) | a;
			}
			z80_block(6);
			track_pointer++;
			continue;
		case 0x0021B5u:
			z80_block(33);
			if (CHANNEL(channel_2)->fm_effect.sweep_count != 0u)
			{
				z80_block(33);
				sweep_count = CHANNEL(channel_2)->fm_effect.sweep_count;
				CHANNEL(channel_2)->fm_effect.sweep_count = sweep_count - 1u;
				if (sweep_count == 1u)
				{
					z80_block(109);
					CHANNEL(channel_2)->fm_effect.sweep_volume = 0u;
					CHANNEL(channel_2)->fm_effect.sweep_pitch = 0u;
					CHANNEL(channel_2)->fm_effect.sweep_count = 0u;
					CHANNEL(channel_2)->flags |= 8u;
					z80_block(6);
					track_pointer++;
					continue;
				}
				z80_block(158);
				sweep_pitch = CHANNEL(channel_2)->fm_effect.sweep_pitch + CHANNEL(channel_2)->fm_effect.sweep_pitch_step;
				CHANNEL(channel_2)->fm_effect.sweep_pitch = sweep_pitch;
				sweep_timer = CHANNEL(channel_2)->fm_effect.sweep_timer;
				CHANNEL(channel_2)->fm_effect.sweep_timer = sweep_timer - 1u;
				if (sweep_timer != 1u)
				{
					z80_block(48);
					track_pointer = CHANNEL(channel_2)->fm_effect.sweep_return;
				}
				else
				{
					z80_block(118);
					CHANNEL(channel_2)->flags |= 8u;
					CHANNEL(channel_2)->fm_effect.sweep_timer = CHANNEL(channel_2)->fm_effect.sweep_period;
					CHANNEL(channel_2)->fm_effect.sweep_volume += CHANNEL(channel_2)->fm_effect.sweep_volume_step;
					z80_block(48);
					track_pointer = CHANNEL(channel_2)->fm_effect.sweep_return;
				}
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(74);
			track_pointer++;
			CHANNEL(channel_2)->fm_effect.sweep_count = z80_read8(track_pointer);
			track_pointer++;
			a = z80_read8(track_pointer);
			c = a;
			a &= 0x7Fu;
			if (c >> 7)
			{
				z80_block(12);
				a = 0u - a;
				b--;
			}
			z80_block(80);
			CHANNEL(channel_2)->fm_effect.sweep_pitch_step = ((uint32_t)b << 8) | a;
			track_pointer++;
			sweep_volume_step = z80_read8(track_pointer);
			c = sweep_volume_step;
			sweep_volume_step &= 0xFu;
			if (c >> 7 == 0u)
			{
				z80_block(8);
				sweep_volume_step = 0u - sweep_volume_step;
			}
			z80_block(57);
			CHANNEL(channel_2)->fm_effect.sweep_volume_step = sweep_volume_step;
			a = c & 0x70u;
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			if (a != 0u)
				z80_cycles(5);
			else
			{
				z80_block(4);
				a++;
			}
			z80_block(143);
			CHANNEL(channel_2)->fm_effect.sweep_period = a;
			CHANNEL(channel_2)->fm_effect.sweep_timer = a;
			CHANNEL(channel_2)->fm_effect.sweep_return = track_pointer;
			CHANNEL(channel_2)->fm_effect.sweep_volume = 0u;
			CHANNEL(channel_2)->fm_effect.sweep_pitch = 0u;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x00225Bu:
			z80_block(46);
			track_pointer++;
			a = z80_read8(track_pointer);
			CHANNEL(channel_2)->fm_effect.slide_period = a;
			if (a == 0u)
				z80_block(10);
			else
			{
				z80_block(58);
				CHANNEL(channel_2)->fm_effect.slide_timer = a;
				track_pointer++;
				a = z80_read8(track_pointer);
				c = a;
				a &= 0x7Fu;
				if (c >> 7 == 0u)
					z80_cycles(5);
				else
				{
					z80_block(12);
					a = 0u - a - 1u;
				}
				z80_block(66);
				AT8(CHANNEL(channel_2)->fm_effect.slide_offset, 1) = 0u;
				AT8(CHANNEL(channel_2)->fm_effect.slide_step, 1) = a;
				track_pointer++;
				a = z80_read8(track_pointer);
				if (c >> 7 == 0u)
				{
					z80_cycles(5);
					z80_block(38);
					AS8(CHANNEL(channel_2)->fm_effect.slide_offset) = 0u;
					AS8(CHANNEL(channel_2)->fm_effect.slide_step) = a;
					z80_block(10);
				}
				else
				{
					z80_block(19);
					a = 0u - a;
					if (a != 0u)
					{
						z80_cycles(5);
						z80_block(38);
						AS8(CHANNEL(channel_2)->fm_effect.slide_offset) = 0u;
						AS8(CHANNEL(channel_2)->fm_effect.slide_step) = a;
						z80_block(10);
					}
					else
					{
						z80_block(23);
						AT8(CHANNEL(channel_2)->fm_effect.slide_step, 1)++;
						z80_block(38);
						AS8(CHANNEL(channel_2)->fm_effect.slide_offset) = 0u;
						AS8(CHANNEL(channel_2)->fm_effect.slide_step) = a;
						z80_block(10);
					}
				}
			}
			z80_block(6);
			track_pointer++;
			continue;
		case 0x002292u:
			z80_block(23);
			CHANNEL(channel_2)->flags |= 0x20u;
			break;
		case 0x0022D6u:
			z80_block(52);
			track_pointer++;
			a_alt = z80_read8(track_pointer);
			a = z80_read8((uint16_t)(track_pointer + 1u));
			track_pointer = (uint32_t)a << 8;
			jump_target_high = a;
			a = a_alt;
			a_alt = jump_target_high;
			track_pointer |= a;
			continue;
		case 0x0022E1u:
			z80_block(54);
			track_pointer++;
			if (((uint8_t)CHANNEL(channel_2)->fm_effect.repeat_start | (uint8_t)(CHANNEL(channel_2)->fm_effect.repeat_start >> 8u)) != 0u)
			{
				z80_block(59);
				CHANNEL(channel_2)->fm_effect.repeat_count++;
				if (z80_read8(track_pointer) == CHANNEL(channel_2)->fm_effect.repeat_count)
				{
					z80_block(48);
					CHANNEL(channel_2)->fm_effect.repeat_start = ((uint32_t)b << 8) | b;
					z80_block(6);
					track_pointer++;
					continue;
				}
				z80_block(48);
				track_pointer = CHANNEL(channel_2)->fm_effect.repeat_start;
				continue;
			}
			z80_block(67);
			CHANNEL(channel_2)->fm_effect.repeat_start = track_pointer;
			CHANNEL(channel_2)->fm_effect.repeat_count = b;
			continue;
		case 0x002313u:
			z80_block(54);
			track_pointer++;
			if (((uint8_t)CHANNEL(channel_2)->fm_effect.repeat_2_start | (uint8_t)(CHANNEL(channel_2)->fm_effect.repeat_2_start >> 8u)) != 0u)
			{
				z80_block(59);
				CHANNEL(channel_2)->fm_effect.repeat_2_count++;
				if (z80_read8(track_pointer) == CHANNEL(channel_2)->fm_effect.repeat_2_count)
				{
					z80_block(48);
					CHANNEL(channel_2)->fm_effect.repeat_2_start = ((uint32_t)b << 8) | b;
					z80_block(6);
					track_pointer++;
					continue;
				}
				z80_block(48);
				track_pointer = CHANNEL(channel_2)->fm_effect.repeat_2_start;
				continue;
			}
			z80_block(67);
			CHANNEL(channel_2)->fm_effect.repeat_2_start = track_pointer;
			CHANNEL(channel_2)->fm_effect.repeat_2_count = b;
			continue;
		case 0x002345u:
			z80_block(48);
			if (((uint8_t)CHANNEL(channel_2)->fm_effect.call_return | (uint8_t)(CHANNEL(channel_2)->fm_effect.call_return >> 8u)) != 0u)
			{
				z80_block(86);
				track_pointer = CHANNEL(channel_2)->fm_effect.call_return;
				CHANNEL(channel_2)->fm_effect.call_return = ((uint32_t)b << 8) | b;
				continue;
			}
			z80_block(96);
			track_pointer++;
			a_alt = z80_read8(track_pointer);
			track_pointer++;
			a = z80_read8(track_pointer);
			track_pointer++;
			CHANNEL(channel_2)->fm_effect.call_return = track_pointer;
			track_pointer = (uint32_t)a << 8;
			call_target_high = a;
			a = a_alt;
			a_alt = call_target_high;
			track_pointer |= a;
			continue;
		case 0x00236Fu:
			z80_block(48);
			if (((uint8_t)CHANNEL(channel_2)->fm_effect.call_2_return | (uint8_t)(CHANNEL(channel_2)->fm_effect.call_2_return >> 8u)) != 0u)
			{
				z80_block(86);
				track_pointer = CHANNEL(channel_2)->fm_effect.call_2_return;
				CHANNEL(channel_2)->fm_effect.call_2_return = ((uint32_t)b << 8) | b;
				continue;
			}
			z80_block(96);
			track_pointer++;
			a_alt = z80_read8(track_pointer);
			track_pointer++;
			a = z80_read8(track_pointer);
			track_pointer++;
			CHANNEL(channel_2)->fm_effect.call_2_return = track_pointer;
			track_pointer = (uint32_t)a << 8;
			second_call_target_high = a;
			a = a_alt;
			a_alt = second_call_target_high;
			track_pointer |= a;
			continue;
		case 0x002399u:
			z80_block(59);
			segment_pass = CHANNEL(channel_2)->fm_effect.segment_pass + 1u;
			CHANNEL(channel_2)->fm_effect.segment_pass = segment_pass;
			if (segment_pass == 1u)
			{
				z80_block(48);
				CHANNEL(channel_2)->fm_effect.segment_start = track_pointer;
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(18);
			if ((segment_pass & 1u) == 0u)
			{
				z80_block(17);
				if (segment_pass == 2u)
				{
					z80_block(6);
					track_pointer++;
					continue;
				}
				z80_block(48);
				track_pointer = CHANNEL(channel_2)->fm_effect.segment_end;
				continue;
			}
			z80_block(30);
			track_pointer++;
			if (z80_read8(track_pointer) != 0xFEu)
			{
				z80_block(86);
				CHANNEL(channel_2)->fm_effect.segment_end = track_pointer;
				track_pointer = CHANNEL(channel_2)->fm_effect.segment_start;
			}
			else
			{
				z80_block(25);
				CHANNEL(channel_2)->fm_effect.segment_pass = 0xFFu;
				track_pointer++;
				z80_block(86);
				CHANNEL(channel_2)->fm_effect.segment_end = track_pointer;
				track_pointer = CHANNEL(channel_2)->fm_effect.segment_start;
			}
			z80_block(6);
			track_pointer++;
			continue;
		case 0x0023DCu:
			z80_block(113);
			CHANNEL(channel_2)->sound = b;
			CHANNEL(channel_2)->priority = b;
			fm_address_port = FM_F800;
			fm_data_port = 0xF801u;
			a = current_channel_index;
			b = a;
			c = a;
			register_number = 8u;
			register_value_2 = c;
			write_fm_register(register_value_2, fm_address_port, fm_data_port, register_number);
			z80_block(47);
			register_number = b - 0x20u;
			register_value_3 = CHANNEL(channel_2)->fm_effect.m1_release;
			write_byte_when_ready(fm_address_port, fm_data_port, &register_value_3, &register_number);
			z80_block(43);
			register_number += 0x10u;
			register_value_3 = CHANNEL(channel_2)->fm_effect.c1_release;
			write_byte_when_ready(fm_address_port, fm_data_port, &register_value_3, &register_number);
			z80_block(43);
			register_number -= 8u;
			register_value_3 = CHANNEL(channel_2)->fm_effect.m2_release;
			write_byte_when_ready(fm_address_port, fm_data_port, &register_value_3, &register_number);
			z80_block(36);
			register_number += 0x10u;
			register_value_3 = CHANNEL(channel_2)->fm_effect.c2_release;
			write_byte_when_ready(fm_address_port, fm_data_port, &register_value_3, &register_number);
			return fm_address_port;
		case 0x002414u:
			z80_block(10);
			z80_block(6);
			track_pointer++;
			continue;
		}
		z80_block(78);
		bc_alt = ((uint32_t)b << 8) | c;
		de_alt = track_pointer + 1u;
		hl_alt = hl;
		a = current_channel_index;
		b = a;
		de = FM_F800;
		hl = 0xF801u;
		a += 0x38u;
		register_value_2 = 0u;
		write_fm_register(register_value_2, de, hl, a);
		z80_block(28);
		register_number = 8u;
		register_value_2 = b;
		write_fm_register(register_value_2, de, hl, register_number);
		z80_block(47);
		register_number = b - 0x20u;
		register_value_3 = CHANNEL(channel_2)->fm_effect.m1_release;
		write_byte_when_ready(de, hl, &register_value_3, &register_number);
		z80_block(43);
		register_number += 0x10u;
		register_value_3 = CHANNEL(channel_2)->fm_effect.c1_release;
		write_byte_when_ready(de, hl, &register_value_3, &register_number);
		z80_block(43);
		register_number -= 8u;
		register_value_3 = CHANNEL(channel_2)->fm_effect.m2_release;
		write_byte_when_ready(de, hl, &register_value_3, &register_number);
		z80_block(43);
		register_number += 0x10u;
		bc = CHANNEL(channel_2)->fm_effect.c2_release;
		write_byte_when_ready(de, hl, &bc, &register_number);
		c = (uint8_t)bc;
		z80_block(22);
		bc_alt = ((uint32_t)b << 8) | c;
		parked_fm_address_port = de;
		track_pointer = de_alt;
		de_alt = parked_fm_address_port;
		hl_alt = hl;
		continue;
	}
	if (!note_is_tied)
		z80_block(17);
	if (note_is_tied || register_number >= 0x20u)
	{
		if (!note_is_tied)
		{
			z80_block(50);
			low_byte = register_number;
			register_number &= ~0xFu;
			register_number = (register_number >> 1) | ((uint32_t)register_number << 7);
			register_number = (register_number >> 1) | ((uint32_t)register_number << 7);
			register_number = (register_number >> 1) | ((uint32_t)register_number << 7);
			count = (register_number >> 1) | ((uint32_t)register_number << 7);
			low_byte &= 0xFu;
			register_number = 0u;
			for (;;)
			{
				z80_block(12);
				register_number += low_byte;
				count--;
				if (count == 0u)
					break;
				z80_cycles(5);
			}
		}
		z80_block(92);
		channel = stack;
		AT8(CHANNEL(channel - 0x7u)->track, 1) = track_pointer >> 8;
		AS8(CHANNEL(channel_2)->track) = (uint8_t)track_pointer;
		channel++;
		base_pitch_low = (uint8_t)CHANNEL(channel - 0x8u)->fm_effect.base_pitch;
		channel++;
		track_base_pitch = base_pitch_low | ((uint32_t)(uint8_t)(CHANNEL(channel - 0x9u)->fm_effect.base_pitch >> 8u) << 8);
		field_pointer_at_base_pitch = channel;
		de = track_base_pitch + register_number;
		channel = field_pointer_at_base_pitch;
	}
	else
	{
		z80_block(101);
		channel = stack;
		a_alt = register_number;
		track_pointer++;
		a = z80_read8(track_pointer);
		AT8(CHANNEL(channel - 0x7u)->track, 1) = track_pointer >> 8;
		AS8(CHANNEL(channel_2)->track) = (uint8_t)track_pointer;
		de = a;
		pitch_low_byte = a;
		a = a_alt;
		a_alt = pitch_low_byte;
		de |= (uint32_t)a << 8;
		channel++;
		AS8(CHANNEL(channel - 0x8u)->fm_effect.base_pitch) = (uint8_t)de;
		channel++;
		AT8(CHANNEL(channel - 0x9u)->fm_effect.base_pitch, 1) = de >> 8;
	}
	z80_block(348);
	channel++;
	CHANNEL(channel - 0xAu)->fm_effect.shape_loop_start = 0u;
	channel++;
	CHANNEL(channel - 0xBu)->fm_effect.shape_loop_count = 0u;
	channel++;
	CHANNEL(channel - 0xCu)->fm_effect.lfo_sensitivity = 0u;
	channel++;
	CHANNEL(channel - 0xDu)->fm_effect.random_timer = 1u;
	channel++;
	CHANNEL(channel - 0xEu)->fm_effect.slide_timer = 1u;
	channel++;
	CHANNEL(channel - 0xFu)->fm_effect.shape_timer = 1u;
	channel++;
	CHANNEL(channel - 0x10u)->fm_effect.lfo_ramp_timer = 1u;
	channel++;
	CHANNEL(channel - 0x11u)->shape_index = 0xFFu;
	channel++;
	shape_delay = CHANNEL(channel - 0x12u)->shape_delay;
	channel++;
	CHANNEL(channel - 0x13u)->shape_delay_timer = shape_delay;
	channel++;
	lfo_delay = CHANNEL(channel - 0x14u)->lfo_delay;
	channel++;
	CHANNEL(channel - 0x15u)->lfo_delay_timer = lfo_delay;
	channel++;
	c = (uint8_t)CHANNEL(channel - 0x16u)->fm_effect.detune;
	channel++;
	pitch_before_transposition = de;
	field_pointer_before_transposition = channel;
	de = pitch_before_transposition + (((uint32_t)(uint8_t)(CHANNEL(channel - 0x17u)->fm_effect.detune >> 8u) << 8) | c);
	channel = field_pointer_before_transposition + 1u;
	c = (uint8_t)CHANNEL(channel - 0x18u)->fm_effect.sweep_pitch;
	channel++;
	high_byte = (uint8_t)(CHANNEL(channel - 0x19u)->fm_effect.sweep_pitch >> 8u);
	pitch_before_detune = de;
	field_pointer_before_detune = channel;
	de = pitch_before_detune + (((uint32_t)high_byte << 8) | c);
	channel = field_pointer_before_detune + 1u;
	AS8(CHANNEL(channel - 0x1Au)->fm_effect.note_pitch) = (uint8_t)de;
	channel++;
	AT8(CHANNEL(channel - 0x1Bu)->fm_effect.note_pitch, 1) = de >> 8;
	channel += 2u;
	AS8(CHANNEL(channel - 0x1Du)->fm_effect.slide_offset) = 0u;
	channel++;
	AT8(CHANNEL(channel - 0x1Eu)->fm_effect.slide_offset, 1) = 0u;
	channel++;
	if (CHANNEL(channel - 0x1Fu)->fm_effect.shape_number != 0u)
	{
		z80_cycles(7);
		release_rate = ((uint32_t)high_byte << 8) | c;
		fm_effect_shape_step(release_rate, channel_2, &de, &channel);
	}
	z80_block(72);
	channel++;
	c = (uint8_t)CHANNEL(channel - 0x20u)->fm_effect.shape_offset;
	channel++;
	note_pitch_before_shape_delta = de;
	note_field_pointer_before_shape_delta = channel;
	de = note_pitch_before_shape_delta + (((uint32_t)(uint8_t)(CHANNEL(channel - 0x21u)->fm_effect.shape_offset >> 8u) << 8) | c);
	channel = note_field_pointer_before_shape_delta + 1u;
	random_period = CHANNEL(channel - 0x22u)->fm_effect.random_period;
	if (random_period != 0u)
	{
		z80_cycles(7);
		fm_effect_random_step(channel_2, random_period, &de, &channel);
	}
	z80_block(72);
	channel++;
	c = z80_read8(channel);
	channel++;
	b = z80_read8(channel);
	note_pitch_before_random_offset = de;
	note_field_pointer_before_random_offset = channel;
	de = note_pitch_before_random_offset + (((uint32_t)b << 8) | c);
	fm_data_port = note_field_pointer_before_random_offset + 1u;
	a = z80_read8(fm_data_port);
	if (a != 0u)
	{
		z80_cycles(7);
		bc = ((uint32_t)b << 8) | c;
		fm_effect_glide_start(channel_2, a, &bc, &de, &fm_data_port);
		b = (uint8_t)(bc >> 8);
		c = (uint8_t)bc;
	}
	z80_block(63);
	fm_data_port = IN_PAGE(fm_data_port, (uint8_t)(fm_data_port + 1u));
	z80_write8(fm_data_port, (uint8_t)de);
	fm_data_port = IN_PAGE(fm_data_port, (uint8_t)(fm_data_port + 1u));
	z80_write8(fm_data_port, de >> 8);
	stack = de;
	bc_alt = ((uint32_t)b << 8) | c;
	de_alt = de;
	hl_alt = fm_data_port + 2u;
	hl = stack;
	a = (uint8_t)(hl >> 8);
	for (;;)
	{
		z80_block(17);
		if (a < 0x18u)
			break;
		z80_block(17);
		a -= 0x18u;
	}
	z80_block(168);
	key_pitch = (hl & 0xFFu) | ((uint32_t)a << 8);
	CHANNEL(channel_2)->fm_effect.key_pitch = key_pitch;
	key_pitch = key_pitch * 2u * 2u;
	register_number = current_channel_index + 0x28u;
	b = (uint8_t)key_pitch;
	fm_address_port = FM_F800;
	c = key_codes[key_pitch >> 8];
	fm_data_port = 0xF801u;
	register_value_2 = c;
	write_fm_register(register_value_2, fm_address_port, fm_data_port, register_number);
	z80_block(28);
	c = b;
	register_number += 8u;
	register_value_2 = c;
	write_fm_register(register_value_2, fm_address_port, fm_data_port, register_number);
	z80_block(40);
	flags_2 = CHANNEL(channel_2)->flags;
	b = flags_2;
	pending_volume_flags = flags_2 & 0xCu;
	volume_flags = pending_volume_flags;
	if (pending_volume_flags != 0u)
	{
		z80_cycles(7);
		bc = ((uint32_t)b << 8) | c;
		fm_effect_set_volume(channel_2, volume_flags, &bc, &fm_address_port, &fm_data_port);
		b = (uint8_t)(bc >> 8);
	}
	z80_block(57);
	flags_2 = b & ~0xCu;
	CHANNEL(channel_2)->flags = flags_2;
	if (CHANNEL(channel_2)->flags >> 7 == 0u)
	{
		z80_cycles(5);
		z80_block(12);
		if ((flags_2 & 0x20u) == 0u)
		{
			z80_cycles(6);
			return fm_address_port;
		}
	}
	else
	{
		z80_block(35);
		CHANNEL(channel_2)->flags &= 0x7Fu;
	}
	z80_block(79);
	CHANNEL(channel_2)->flags &= 0xDFu;
	a = current_channel_index - 0x20u;
	m1_release = CHANNEL(channel_2)->fm_effect.m1_release;
	write_fm_register(m1_release, fm_address_port, fm_data_port, a);
	z80_block(43);
	a += 0x10u;
	c1_release = CHANNEL(channel_2)->fm_effect.c1_release;
	write_fm_register(c1_release, fm_address_port, fm_data_port, a);
	z80_block(43);
	a -= 8u;
	m2_release = CHANNEL(channel_2)->fm_effect.m2_release;
	write_fm_register(m2_release, fm_address_port, fm_data_port, a);
	z80_block(43);
	a += 0x10u;
	c2_release = CHANNEL(channel_2)->fm_effect.c2_release;
	write_fm_register(c2_release, fm_address_port, fm_data_port, a);
	z80_block(35);
	c = (a + 8u) | 0x78u;
	register_number = 8u;
	register_value_2 = c;
	write_fm_register(register_value_2, fm_address_port, fm_data_port, register_number);
	return fm_address_port;
}

/* Each time an FM effect's slide timer runs out, reloads it from the slide's period and adds the slide's
   step to the effect's slide offset, so the effect's pitch bends at a steady rate. */
void fm_effect_slide_step(uint16_t channel, uint16_t *p_pitch, uint16_t *p_field_pointer)
{
	uint16_t slide_offset = 0, slide_step = 0;
	uint8_t slide_timer = 0;
	uint16_t parked_slide_step = 0, parked_slide_offset = 0;

	z80_block(28);
	slide_timer = CHANNEL(channel)->fm_effect.slide_timer;
	CHANNEL(channel)->fm_effect.slide_timer = slide_timer - 1u;
	if (slide_timer != 1u)
	{
		z80_cycles(6);
		return;
	}
	z80_block(181);
	CHANNEL(channel)->fm_effect.slide_timer = CHANNEL(channel)->fm_effect.slide_period;
	de_alt = *p_pitch;
	hl_alt = *p_field_pointer;
	slide_step = CHANNEL(channel)->fm_effect.slide_step;
	slide_offset = CHANNEL(channel)->fm_effect.slide_offset + slide_step;
	CHANNEL(channel)->fm_effect.slide_offset = slide_offset;
	parked_slide_step = slide_step;
	*p_pitch = de_alt;
	de_alt = parked_slide_step;
	parked_slide_offset = slide_offset;
	*p_field_pointer = hl_alt;
	hl_alt = parked_slide_offset;
}

/* Each time an FM effect's random timer runs out, reloads it from the random period and sets the
   effect's random offset from two of the program's random bytes (F68B) masked by the random mask and
   combined with the random base, so the effect's pitch jitters. */
void fm_effect_random_step(uint16_t channel, uint8_t random_timer, uint16_t *p_pitch, uint16_t *p_field_pointer)
{
	uint16_t random_base = 0, random_mask = 0, random_pointer = 0;
	uint8_t random_timer_2 = 0;
	uint16_t parked_random_base = 0, parked_random_pointer = 0;

	z80_block(28);
	random_timer_2 = CHANNEL(channel)->fm_effect.random_timer;
	CHANNEL(channel)->fm_effect.random_timer = random_timer_2 - 1u;
	if (random_timer_2 != 1u)
	{
		z80_cycles(6);
		return;
	}
	z80_block(203);
	CHANNEL(channel)->fm_effect.random_timer = random_timer;
	de_alt = *p_pitch;
	hl_alt = *p_field_pointer;
	random_pointer = random_bytes_pointer;
	random_mask = CHANNEL(channel)->fm_effect.random_mask;
	random_base = CHANNEL(channel)->fm_effect.random_base;
	AS8(CHANNEL(channel)->fm_effect.random_offset) = (z80_read8(random_pointer) & random_mask) | random_base;
	random_pointer++;
	AT8(CHANNEL(channel)->fm_effect.random_offset, 1) = (z80_read8(random_pointer) & (random_mask >> 8)) | (random_base >> 8);
	bc_alt = random_mask;
	parked_random_base = random_base;
	*p_pitch = de_alt;
	de_alt = parked_random_base;
	parked_random_pointer = random_pointer;
	*p_field_pointer = hl_alt;
	hl_alt = parked_random_pointer;
}

/* Steps an FM effect's shape (a list of signed pitch offsets) once its delay and its period have run
   out: reads the next value, following the loop (F0), the period (F1-FE) and the hold-on-last (FF)
   bytes, and keeps the value times the shape's depth as the effect's shape offset. */
void fm_effect_shape_step(uint16_t pitch_slide_offset, uint16_t channel, uint16_t *p_pitch, uint16_t *p_field_pointer)
{
	uint8_t count = 0, delta_sign_extension = 0, next_shape_index = 0, shape_byte = 0, shape_index_high = 0, shape_position = 0;
	uint16_t delta = 0, shape_offset = 0, shape_pointer = 0;
	uint8_t shape_delay_timer = 0, shape_timer = 0;
	uint16_t parked_delta = 0, parked_shape_offset = 0;

	delta_sign_extension = (uint8_t)(pitch_slide_offset >> 8);
	shape_position = (uint8_t)pitch_slide_offset;
	z80_block(28);
	shape_delay_timer = CHANNEL(channel)->shape_delay_timer;
	CHANNEL(channel)->shape_delay_timer = shape_delay_timer - 1u;
	if (shape_delay_timer != 1u)
		z80_cycles(6);
	else
	{
		z80_block(51);
		CHANNEL(channel)->shape_delay_timer++;
		shape_timer = CHANNEL(channel)->fm_effect.shape_timer;
		CHANNEL(channel)->fm_effect.shape_timer = shape_timer - 1u;
		if (shape_timer != 1u)
			z80_cycles(6);
		else
		{
			z80_block(72);
			CHANNEL(channel)->fm_effect.shape_timer = CHANNEL(channel)->fm_effect.shape_period;
			bc_alt = ((uint32_t)delta_sign_extension << 8) | shape_position;
			de_alt = *p_pitch;
			hl_alt = *p_field_pointer;
			shape_index_high = 0u;
			next_shape_index = CHANNEL(channel)->shape_index + 1u;
			z80_block(49);
			shape_pointer = CHANNEL(channel)->fm_effect.shape + (((uint32_t)shape_index_high << 8) | next_shape_index);
			for (;;)
			{
				z80_block(24);
				shape_byte = z80_read8(shape_pointer);
				if (shape_byte == 0x80u)
				{
					z80_block(21);
					next_shape_index++;
					shape_byte = z80_read8(shape_pointer);
					z80_block(19);
					shape_byte = 0u - (shape_byte & 0x7Fu);
					shape_index_high--;
					break;
				}
				z80_block(10);
				if (shape_byte < 0x80u)
					break;
				z80_block(17);
				if (shape_byte == 0xF0u)
				{
					z80_block(33);
					if (CHANNEL(channel)->fm_effect.shape_loop_start != 0u)
					{
						z80_block(65);
						CHANNEL(channel)->fm_effect.shape_loop_count++;
						shape_pointer++;
						if (CHANNEL(channel)->fm_effect.shape_loop_count == z80_read8(shape_pointer))
						{
							z80_block(62);
							shape_pointer++;
							next_shape_index += 2u;
							CHANNEL(channel)->fm_effect.shape_loop_start = shape_index_high;
							CHANNEL(channel)->fm_effect.shape_loop_count = shape_index_high;
							continue;
						}
						z80_block(29);
						next_shape_index = CHANNEL(channel)->fm_effect.shape_loop_start;
						z80_block(49);
						shape_pointer = CHANNEL(channel)->fm_effect.shape + (((uint32_t)shape_index_high << 8) | next_shape_index);
						continue;
					}
					z80_block(39);
					next_shape_index++;
					CHANNEL(channel)->fm_effect.shape_loop_start = next_shape_index;
					shape_pointer++;
					continue;
				}
				z80_block(10);
				if (shape_byte >= 0xF0u)
				{
					z80_block(17);
					if (shape_byte == 0xFFu)
					{
						z80_block(20);
						next_shape_index--;
						shape_pointer--;
						continue;
					}
					z80_block(65);
					shape_byte &= 0xFu;
					CHANNEL(channel)->fm_effect.shape_period = shape_byte;
					CHANNEL(channel)->fm_effect.shape_timer = shape_byte;
					next_shape_index++;
					shape_pointer++;
					continue;
				}
				z80_block(19);
				shape_byte = 0u - (shape_byte & 0x7Fu);
				shape_index_high--;
				break;
			}
			z80_block(56);
			CHANNEL(channel)->shape_index = next_shape_index;
			delta = ((uint32_t)shape_index_high << 8) | shape_byte;
			shape_offset = 0u;
			count = CHANNEL(channel)->fm_effect.shape_depth;
			for (;;)
			{
				z80_block(19);
				shape_offset += delta;
				count--;
				if (count == 0u)
					break;
				z80_cycles(5);
			}
			z80_block(52);
			CHANNEL(channel)->fm_effect.shape_offset = shape_offset;
			bc_alt = ((uint32_t)count << 8) | next_shape_index;
			parked_delta = delta;
			*p_pitch = de_alt;
			de_alt = parked_delta;
			parked_shape_offset = shape_offset;
			*p_field_pointer = hl_alt;
			hl_alt = parked_shape_offset;
		}
	}
}

/* Starts an FM effect's glide: marks it active and takes its first step toward the target pitch. */
void fm_effect_glide_start(uint16_t channel, uint8_t glide_fraction, uint16_t *p_pitch_random_offset, uint16_t *p_pitch, uint16_t *p_field_pointer)
{
	z80_block(19);
	CHANNEL(channel)->fm_effect.glide_active = 1u;
	fm_effect_glide(channel, glide_fraction, p_pitch_random_offset, p_pitch, p_field_pointer);
}

/* Takes one step of an FM effect's glide: moves its pitch toward the target pitch by the fraction the
   glide rate gives of the distance between them (at least 1), and ends the glide when the two are equal. */
void fm_effect_glide(uint16_t channel, uint8_t glide_fraction, uint16_t *p_pitch_random_offset, uint16_t *p_pitch, uint16_t *p_field_pointer)
{
	uint32_t carry = 0, carry_alt = 0;
	uint8_t a = 0, caller_low_byte = 0, fraction_bits = 0, restored_fraction_byte = 0;
	uint16_t count = 0, hl = 0, pitch_difference = 0, pitch_step = 0, saved_hl_value = 0, scaled_difference_sum = 0, target_pitch = 0;
	uint16_t stack = 0, saved_scaled_difference_sum = 0;
	uint8_t previous_pitch_high = 0, parked_compare_byte = 0, fraction_byte = 0, step_bits_or = 0, restored_low_byte = 0, parked_step_bits = 0;
	uint16_t parked_pitch_random_offset = 0, parked_alternate_pair = 0, parked_previous_pitch = 0, parked_target_pitch = 0, swapped_previous_pitch = 0, parked_loop_count = 0, parked_step_size = 0, restored_field_pointer = 0;

	z80_block(25);
	if ((CHANNEL(channel)->fm_effect.glide_active & 1u) == 0u)
	{
		z80_cycles(6);
		return;
	}
	z80_block(96);
	stack = *p_pitch;
	parked_pitch_random_offset = *p_pitch_random_offset;
	pitch_step = bc_alt;
	bc_alt = parked_pitch_random_offset;
	de_alt = *p_pitch;
	hl_alt = *p_field_pointer;
	target_pitch = stack;
	pitch_difference = CHANNEL(channel)->fm_effect.pitch;
	stack = pitch_difference;
	a_alt = glide_fraction;
	fraction_bits = (uint8_t)(target_pitch >> 8);
	previous_pitch_high = pitch_difference >> 8;
	carry = fraction_bits < previous_pitch_high;
	if (fraction_bits == previous_pitch_high)
	{
		z80_block(18);
		fraction_bits = (uint8_t)target_pitch;
		carry = fraction_bits < (uint8_t)pitch_difference;
		if (fraction_bits == (uint8_t)pitch_difference)
		{
			z80_block(47);
			CHANNEL(channel)->fm_effect.glide_active &= ~1u;
			parked_alternate_pair = pitch_step;
			*p_pitch_random_offset = bc_alt;
			bc_alt = parked_alternate_pair;
			parked_previous_pitch = stack;
			*p_pitch = de_alt;
			de_alt = parked_previous_pitch;
			parked_target_pitch = target_pitch;
			*p_field_pointer = hl_alt;
			hl_alt = parked_target_pitch;
			return;
		}
		z80_block(10);
		if (fraction_bits < (uint8_t)pitch_difference)
		{
			z80_block(4);
			swapped_previous_pitch = pitch_difference;
			pitch_difference = target_pitch;
			target_pitch = swapped_previous_pitch;
		}
	}
	else
	{
		z80_block(10);
		if (fraction_bits < pitch_difference >> 8)
		{
			z80_block(4);
			swapped_previous_pitch = pitch_difference;
			pitch_difference = target_pitch;
			target_pitch = swapped_previous_pitch;
		}
		else
			z80_block(10);
	}
	z80_block(44);
	parked_compare_byte = fraction_bits;
	restored_fraction_byte = a_alt;
	a_alt = parked_compare_byte;
	carry_alt = carry;
	pitch_difference = target_pitch - pitch_difference;
	scaled_difference_sum = 0u;
	count = (pitch_step & 0xFFu) | 0x800u;
	for (;;)
	{
		z80_block(30);
		carry = (pitch_difference >> 8) & 1u;
		pitch_difference = (pitch_difference & 0xFFu) | ((uint32_t)(uint8_t)((int8_t)(pitch_difference >> 8) >> 1) << 8);
		pitch_difference = (pitch_difference & ~0xFFu) | (uint8_t)(((uint8_t)pitch_difference >> 1) | (carry << 7));
		fraction_byte = restored_fraction_byte;
		restored_fraction_byte = ((uint32_t)fraction_byte << 1) | (fraction_byte >> 7);
		if (fraction_byte >> 7)
		{
			z80_block(11);
			scaled_difference_sum += pitch_difference;
		}
		z80_block(8);
		count = (count & 0xFFu) | ((uint32_t)(uint8_t)((count >> 8) - 1u) << 8);
		if (count >> 8 == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(18);
	step_bits_or = scaled_difference_sum | (scaled_difference_sum >> 8);
	a = step_bits_or;
	if (step_bits_or == 0u)
	{
		z80_block(4);
		scaled_difference_sum = (scaled_difference_sum & ~0xFFu) | (uint8_t)(scaled_difference_sum + 1u);
	}
	z80_block(14);
	a_alt = a;
	carry = carry_alt;
	if (carry)
	{
		z80_block(33);
		pitch_difference = scaled_difference_sum;
		scaled_difference_sum = 0u - pitch_difference;
	}
	z80_block(84);
	saved_scaled_difference_sum = scaled_difference_sum;
	parked_loop_count = count;
	caller_low_byte = (uint8_t)bc_alt;
	bc_alt = parked_loop_count;
	de_alt = pitch_difference;
	parked_step_size = scaled_difference_sum;
	hl = hl_alt;
	hl_alt = parked_step_size;
	restored_low_byte = caller_low_byte;
	saved_hl_value = saved_scaled_difference_sum;
	restored_field_pointer = hl;
	*p_pitch = stack + saved_hl_value;
	*p_field_pointer = restored_field_pointer;
	parked_step_bits = a_alt;
	a_alt = parked_step_bits;
	*p_pitch_random_offset = (saved_hl_value & ~0xFFu) | restored_low_byte;
}

/* It sets an effect's voice volume by writing the level to the FM operators the voice's algorithm routes
   to the output, taking the algorithm from the voice's data and the operators from the effect's carrier
   mask. */
void fm_effect_set_volume(uint16_t channel, uint8_t volume_flags, uint16_t *p_caller_pair, uint16_t *p_fm_address_port, uint16_t *p_fm_data_port)
{
	uint32_t carry = 0;
	uint8_t a = 0, b = 0, c = 0, carrier_mask = 0, fade_timer = 0, level_step = 0, level_to_add = 0, operator_level = 0, register_number = 0, restored_flags_high = 0, restored_flags_low = 0, volume_level = 0;
	uint16_t bc = 0, field_pointer = 0, field_pointer_plus_one = 0, fm_chip_data_port = 0, voice_pointer = 0;
	uint8_t fade_timer_2 = 0, positive_adjust_byte = 0, negative_adjust_byte = 0, negative_adjust = 0, volume_sum_before_adjust = 0, parked_connection = 0, loaded_register_after_first = 0, loaded_register_after_second = 0, loaded_register_after_third = 0, carrier_register_after_first = 0, carrier_register_after_second = 0, carrier_register_after_third = 0;
	uint16_t parked_caller_pair = 0, parked_fm_address_port = 0, parked_fm_data_port = 0, parked_pair_silenced = 0, parked_voice_pointer_silenced = 0, parked_field_pointer_silenced = 0, parked_pair_loaded = 0, parked_voice_pointer_loaded = 0, parked_field_pointer_loaded = 0, parked_pair_carriers = 0, parked_voice_pointer_carriers = 0, parked_field_pointer_carriers = 0;

	z80_block(41);
	a_alt = volume_flags;
	parked_caller_pair = *p_caller_pair;
	fade_timer = (uint8_t)(bc_alt >> 8);
	operator_level = (uint8_t)bc_alt;
	bc_alt = parked_caller_pair;
	parked_fm_address_port = *p_fm_address_port;
	voice_pointer = de_alt;
	de_alt = parked_fm_address_port;
	parked_fm_data_port = *p_fm_data_port;
	field_pointer = hl_alt;
	hl_alt = parked_fm_data_port;
	field_pointer++;
	volume_level = z80_read8(field_pointer);
	field_pointer++;
	if (volume_level != 0u)
	{
		z80_block(44);
		operator_level = volume_level;
		volume_level = z80_read8(field_pointer);
		fade_timer_2 = CHANNEL(channel)->fm_effect.fade_timer;
		CHANNEL(channel)->fm_effect.fade_timer = fade_timer_2 - 1u;
		if (fade_timer_2 == 1u)
		{
			z80_block(49);
			fade_timer = CHANNEL(channel)->fm_effect.fade_period;
			CHANNEL(channel)->fm_effect.fade_timer = fade_timer;
			volume_level += operator_level;
			z80_write8(field_pointer, volume_level);
		}
	}
	z80_block(45);
	field_pointer++;
	volume_level += z80_read8(field_pointer);
	field_pointer++;
	a_alt = volume_level;
	a = z80_read8(field_pointer);
	if (a >> 7 == 0u)
	{
		z80_cycles(5);
		z80_block(11);
		positive_adjust_byte = a;
		a = a_alt;
		a_alt = positive_adjust_byte;
		a += z80_read8(field_pointer);
	}
	else
	{
		z80_block(18);
		negative_adjust_byte = a;
		a = a_alt;
		a_alt = negative_adjust_byte;
		negative_adjust = z80_read8(field_pointer);
		volume_sum_before_adjust = a;
		a = volume_sum_before_adjust + negative_adjust;
		if ((uint8_t)(volume_sum_before_adjust + negative_adjust) < volume_sum_before_adjust)
			z80_cycles(5);
		else
		{
			z80_block(16);
			a = 0u;
		}
	}
	z80_block(31);
	field_pointer++;
	a += z80_read8(field_pointer);
	if (a >> 7 != 0u)
	{
		z80_block(17);
		bc = (*p_caller_pair & 0xFFu) | ((uint32_t)fade_timer << 8);
		bc = fm_write_register_and_clear(bc, field_pointer, a);
		z80_block(24);
		a -= 8u;
		bc = fm_write_register_and_clear(bc, field_pointer, a);
		z80_block(24);
		a -= 8u;
		bc = fm_write_register_and_clear(bc, field_pointer, a);
		z80_block(24);
		a -= 8u;
		bc = fm_write_register_and_clear(bc, field_pointer, a);
		b = (uint8_t)(bc >> 8);
		z80_block(14);
		parked_pair_silenced = ((uint32_t)b << 8) | operator_level;
		b = (uint8_t)(bc_alt >> 8);
		c = (uint8_t)bc_alt;
		bc_alt = parked_pair_silenced;
		parked_voice_pointer_silenced = voice_pointer;
		*p_fm_address_port = de_alt;
		de_alt = parked_voice_pointer_silenced;
		parked_field_pointer_silenced = field_pointer;
		*p_fm_data_port = hl_alt;
		hl_alt = parked_field_pointer_silenced;
		*p_caller_pair = ((uint32_t)b << 8) | c;
		return;
	}
	z80_block(135);
	a_alt = a;
	field_pointer_plus_one = field_pointer + 1u;
	a = z80_read8(field_pointer_plus_one) & 7u;
	carrier_mask = effect_carrier_masks[a];
	parked_connection = a;
	a = a_alt;
	a_alt = parked_connection;
	restored_flags_low = a;
	fm_chip_data_port = 0xF801u;
	a = current_channel_index + 0x78u;
	if (((CHANNEL(channel)->flags >> 2) & 1u) != 0u)
	{
		z80_block(17);
		bc = ((uint32_t)carrier_mask << 8) | restored_flags_low;
		fm_operator_level_step(fm_chip_data_port, &bc, &field_pointer_plus_one, &a);
		b = (uint8_t)(bc >> 8);
		z80_block(28);
		loaded_register_after_first = a;
		a = a_alt;
		a_alt = loaded_register_after_first;
		a -= 8u;
		bc = ((uint32_t)b << 8) | restored_flags_low;
		fm_operator_level_step(fm_chip_data_port, &bc, &field_pointer_plus_one, &a);
		b = (uint8_t)(bc >> 8);
		z80_block(28);
		loaded_register_after_second = a;
		a = a_alt;
		a_alt = loaded_register_after_second;
		a -= 8u;
		bc = ((uint32_t)b << 8) | restored_flags_low;
		fm_operator_level_step(fm_chip_data_port, &bc, &field_pointer_plus_one, &a);
		b = (uint8_t)(bc >> 8);
		z80_block(28);
		loaded_register_after_third = a;
		register_number = a_alt;
		a_alt = loaded_register_after_third;
		register_number -= 8u;
		bc = ((uint32_t)b << 8) | restored_flags_low;
		fm_operator_level_step(fm_chip_data_port, &bc, &field_pointer_plus_one, &register_number);
		b = (uint8_t)(bc >> 8);
		z80_block(14);
		parked_pair_loaded = ((uint32_t)b << 8) | restored_flags_low;
		b = (uint8_t)(bc_alt >> 8);
		c = (uint8_t)bc_alt;
		bc_alt = parked_pair_loaded;
		parked_voice_pointer_loaded = field_pointer_plus_one;
		*p_fm_address_port = de_alt;
		de_alt = parked_voice_pointer_loaded;
		parked_field_pointer_loaded = fm_chip_data_port;
		*p_fm_data_port = hl_alt;
		hl_alt = parked_field_pointer_loaded;
		*p_caller_pair = ((uint32_t)b << 8) | c;
		return;
	}
	z80_block(17);
	level_to_add = restored_flags_low;
	wait_ready_and_write_value(level_to_add, fm_chip_data_port, &field_pointer_plus_one, &a);
	z80_block(26);
	carrier_mask = carrier_mask >> 1;
	carry = carrier_mask & 1u;
	carrier_mask = carrier_mask >> 1;
	if (carry)
	{
		z80_block(28);
		carrier_register_after_first = a;
		a = a_alt;
		a_alt = carrier_register_after_first;
		a -= 8u;
		level_step = restored_flags_low;
		wait_ready_and_write_value(level_step, fm_chip_data_port, &field_pointer_plus_one, &a);
		z80_block(18);
		carry = carrier_mask & 1u;
		carrier_mask = carrier_mask >> 1;
		if (carry)
		{
			z80_block(28);
			carrier_register_after_second = a;
			a = a_alt;
			a_alt = carrier_register_after_second;
			a -= 8u;
			level_step = restored_flags_low;
			wait_ready_and_write_value(level_step, fm_chip_data_port, &field_pointer_plus_one, &a);
			z80_block(18);
			carry = carrier_mask & 1u;
			carrier_mask = carrier_mask >> 1;
			if (carry)
			{
				z80_block(28);
				carrier_register_after_third = a;
				register_number = a_alt;
				a_alt = carrier_register_after_third;
				register_number -= 8u;
				level_step = restored_flags_low;
				wait_ready_and_write_value(level_step, fm_chip_data_port, &field_pointer_plus_one, &register_number);
			}
		}
	}
	z80_block(14);
	parked_pair_carriers = ((uint32_t)carrier_mask << 8) | restored_flags_low;
	restored_flags_high = (uint8_t)(bc_alt >> 8);
	c = (uint8_t)bc_alt;
	bc_alt = parked_pair_carriers;
	parked_voice_pointer_carriers = field_pointer_plus_one;
	*p_fm_address_port = de_alt;
	de_alt = parked_voice_pointer_carriers;
	parked_field_pointer_carriers = fm_chip_data_port;
	*p_fm_data_port = hl_alt;
	hl_alt = parked_field_pointer_carriers;
	*p_caller_pair = ((uint32_t)restored_flags_high << 8) | c;
}

/* Reads the voice number a track's pointer names, looks it up in the effects' FM voice table and applies
   it to the effect's FM channel, writing the operators' settings to the chip and to the channel's
   record. */
void fm_effect_load_voice(uint16_t channel, uint16_t *p_command_table_offset, uint16_t *p_track_pointer, uint16_t *p_command_address)
{
	uint8_t c1_release = 0, c1_total_level = 0, c2_total_level = 0, connection = 0, m1_release = 0, m1_total_level = 0, m2_release = 0, m2_total_level = 0, register_number = 0, voice_register_number = 0;
	uint16_t fm_address_port = 0, fm_chip_data_port = 0, voice_pointer = 0, voice_table_offset = 0;
	uint8_t parked_register_number = 0, parked_connection = 0, parked_m1_total_level_register = 0, parked_m1_release_register = 0, parked_c1_total_level_register = 0, parked_c1_release_register = 0, parked_m2_total_level_register = 0, parked_m2_release_register = 0, parked_c2_total_level_register = 0;
	uint16_t parked_voice_pointer = 0, parked_fm_address_port = 0, parked_fm_data_port = 0;

	z80_block(153);
	CHANNEL(channel)->flags |= 4u;
	(*p_track_pointer)++;
	register_number = z80_read8(*p_track_pointer);
	bc_alt = *p_command_table_offset;
	de_alt = *p_track_pointer;
	hl_alt = *p_command_address;
	voice_table_offset = (uint8_t)(((uint32_t)register_number << 1) | (register_number >> 7));
	voice_pointer = TABLE16(effect_fm_voice_pointers, voice_table_offset);
	fm_address_port = FM_F800;
	fm_chip_data_port = 0xF801u;
	voice_register_number = current_channel_index + 0x20u;
	voice_register_number = fm_voice_write_register(voice_pointer, fm_address_port, fm_chip_data_port, voice_register_number);
	z80_block(58);
	parked_register_number = voice_register_number;
	connection = a_alt & 0x3Fu;
	CHANNEL(channel)->fm_effect.connection = connection;
	parked_connection = connection;
	a_alt = parked_connection;
	m1_total_level = parked_register_number + 0x20u;
	fm_voice_write_byte(fm_address_port, fm_chip_data_port, &voice_pointer, &m1_total_level);
	z80_block(47);
	CHANNEL(channel)->fm_effect.m1_total_level = m1_total_level;
	parked_m1_total_level_register = m1_total_level;
	m1_release = a_alt;
	a_alt = parked_m1_total_level_register;
	m1_release += 0x40u;
	apply_next_voice_byte(fm_address_port, fm_chip_data_port, &voice_pointer, &m1_release);
	z80_block(24);
	m1_release += 0x20u;
	apply_next_voice_byte(fm_address_port, fm_chip_data_port, &voice_pointer, &m1_release);
	z80_block(24);
	m1_release += 0x20u;
	fm_voice_write_byte(fm_address_port, fm_chip_data_port, &voice_pointer, &m1_release);
	z80_block(47);
	CHANNEL(channel)->fm_effect.m1_release = m1_release;
	parked_m1_release_register = m1_release;
	c1_total_level = a_alt;
	a_alt = parked_m1_release_register;
	c1_total_level -= 0x70u;
	fm_voice_write_byte(fm_address_port, fm_chip_data_port, &voice_pointer, &c1_total_level);
	z80_block(47);
	CHANNEL(channel)->fm_effect.c1_total_level = c1_total_level;
	parked_c1_total_level_register = c1_total_level;
	c1_release = a_alt;
	a_alt = parked_c1_total_level_register;
	c1_release += 0x40u;
	apply_next_voice_byte(fm_address_port, fm_chip_data_port, &voice_pointer, &c1_release);
	z80_block(24);
	c1_release += 0x20u;
	apply_next_voice_byte(fm_address_port, fm_chip_data_port, &voice_pointer, &c1_release);
	z80_block(24);
	c1_release += 0x20u;
	fm_voice_write_byte(fm_address_port, fm_chip_data_port, &voice_pointer, &c1_release);
	z80_block(47);
	CHANNEL(channel)->fm_effect.c1_release = c1_release;
	parked_c1_release_register = c1_release;
	m2_total_level = a_alt;
	a_alt = parked_c1_release_register;
	m2_total_level += 0x78u;
	fm_voice_write_byte(fm_address_port, fm_chip_data_port, &voice_pointer, &m2_total_level);
	z80_block(47);
	CHANNEL(channel)->fm_effect.m2_total_level = m2_total_level;
	parked_m2_total_level_register = m2_total_level;
	m2_release = a_alt;
	a_alt = parked_m2_total_level_register;
	m2_release += 0x40u;
	apply_next_voice_byte(fm_address_port, fm_chip_data_port, &voice_pointer, &m2_release);
	z80_block(24);
	m2_release += 0x20u;
	apply_next_voice_byte(fm_address_port, fm_chip_data_port, &voice_pointer, &m2_release);
	z80_block(24);
	m2_release += 0x20u;
	fm_voice_write_byte(fm_address_port, fm_chip_data_port, &voice_pointer, &m2_release);
	z80_block(47);
	CHANNEL(channel)->fm_effect.m2_release = m2_release;
	parked_m2_release_register = m2_release;
	c2_total_level = a_alt;
	a_alt = parked_m2_release_register;
	c2_total_level -= 0x70u;
	fm_voice_write_byte(fm_address_port, fm_chip_data_port, &voice_pointer, &c2_total_level);
	z80_block(47);
	CHANNEL(channel)->fm_effect.c2_total_level = c2_total_level;
	parked_c2_total_level_register = c2_total_level;
	register_number = a_alt;
	a_alt = parked_c2_total_level_register;
	register_number += 0x40u;
	apply_next_voice_byte(fm_address_port, fm_chip_data_port, &voice_pointer, &register_number);
	z80_block(24);
	register_number += 0x20u;
	apply_next_voice_byte(fm_address_port, fm_chip_data_port, &voice_pointer, &register_number);
	z80_block(24);
	register_number += 0x20u;
	fm_voice_write_byte(fm_address_port, fm_chip_data_port, &voice_pointer, &register_number);
	z80_block(33);
	CHANNEL(channel)->fm_effect.c2_release = register_number;
	parked_voice_pointer = voice_pointer;
	*p_command_table_offset = bc_alt;
	bc_alt = parked_voice_pointer;
	parked_fm_address_port = fm_address_port;
	*p_track_pointer = de_alt;
	de_alt = parked_fm_address_port;
	parked_fm_data_port = fm_chip_data_port;
	*p_command_address = hl_alt;
	hl_alt = parked_fm_data_port;
}
