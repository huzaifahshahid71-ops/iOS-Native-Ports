/**
 *    Name:        pcm.c
 *    Description: the K053260's voices: their tracks, samples, and volume, pitch and pan shapes, and the PCM sound
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the Z80 sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#include "sound.h"

/* Plays a K053260 voice's PCM track for one pass: it reads the track's next note or command (pitch,
   volume, pan, hold, release and the shapes they pick), keys the voice and writes its registers, and
   sends a voice in its effect mode to the PCM sound player. */
uint16_t pcm_voice_update(uint16_t held_pointer, uint16_t channel, uint16_t channel_2, uint16_t pcm_voice)
{
	bool note_byte_reached = false;
	uint32_t zero = 0, carry = 0;
	uint8_t a = 0, b = 0, c = 0, count = 0, current_byte = 0, de_2 = 0, flags = 0, length_base = 0, level = 0, octave = 0, pitch_shape_delay = 0, pitch_shape_depth = 0, pitch_shape_number = 0, release_level = 0, repeat_2_count = 0, repeat_count = 0, segment_pass = 0, stretch_period = 0, sweep_low_byte = 0, sweep_pitch_step = 0, sweep_volume_low = 0, word_high = 0, word_low = 0;
	uint16_t bc = 0, de = 0, field_pointer = 0, glide_held_pair = 0, held_word = 0, hl = 0, sound_record_pointer = 0, sweep_volume = 0, track_pointer = 0, word = 0;
	uint16_t saved_channel = 0;
	uint8_t stretch_timer = 0, release_timer = 0, glide_amount = 0, fadeout_doubled = 0, attenuation_overflow = 0, clamp_marker = 0, shape_level = 0, length_nibble = 0, release_period_nibble = 0, drum_kit_nibble = 0, pitch_shape_delay_nibble = 0, sweep_count = 0, sweep_timer = 0, jump_address_high = 0, extended_length_nibble = 0, drum_number_nibble = 0, hold_factor_bits = 0, pitch_step_nibble = 0, note_glide_amount = 0, note_fadeout_doubled = 0, note_attenuation_overflow = 0, note_clamp_marker = 0, note_shape_level = 0;
	uint16_t stretched_wait = 0, remaining_wait = 0, remaining_hold_ticks = 0, glided_pitch = 0, pitch_shape_cursor = 0, sweep_volume_word = 0, sweep_volume_cursor = 0, attenuation_with_fadeout = 0, unused_attenuation_cursor = 0, attenuation_with_unused = 0, release_level_cursor = 0, previous_sweep_volume = 0, parked_word = 0, parked_track_pointer = 0, note_length_word = 0, length_unit_word = 0, note_wait_ticks = 0, shifted_wait_ticks = 0, computed_hold_ticks = 0, detune_word = 0, detune_cursor = 0, note_glided_pitch = 0, note_pitch_shape_cursor = 0, note_sweep_volume_word = 0, note_sweep_volume_cursor = 0, note_attenuation_with_fadeout = 0, note_release_level_cursor = 0;
	uint32_t jump_target = 0;

	z80_block(16);
	if (CHANNEL(channel - 0x1u)->sound == 0u)
	{
		z80_cycles(6);
		return held_pointer;
	}
	z80_block(28);
	channel++;
	if ((CHANNEL(channel - 0x2u)->flags & 1u) != 0u)
		return pcm_sound_play(held_pointer, channel, channel_2, pcm_voice);
	z80_block(22);
	if (tempo_skip_flag != 0u)
	{
		z80_cycles(6);
		return held_pointer;
	}
	z80_block(53);
	channel++;
	stretch_period = CHANNEL(channel - 0x3u)->stretch_period;
	channel++;
	word_low = (uint8_t)CHANNEL(channel - 0x4u)->wait;
	channel++;
	word_high = (uint8_t)(CHANNEL(channel - 0x5u)->wait >> 8u);
	if (stretch_period != 0u)
	{
		z80_block(30);
		stretch_timer = CHANNEL(channel_2)->pcm.stretch_timer;
		CHANNEL(channel_2)->pcm.stretch_timer = stretch_timer - 1u;
		if (stretch_timer != 1u)
			z80_cycles(5);
		else
		{
			z80_block(25);
			CHANNEL(channel_2)->pcm.stretch_timer = stretch_period;
			stretched_wait = (((uint32_t)word_high << 8) | word_low) + 1u;
			word_high = (uint8_t)(stretched_wait >> 8);
			word_low = (uint8_t)stretched_wait;
		}
	}
	z80_block(50);
	remaining_wait = (((uint32_t)word_high << 8) | word_low) - 1u;
	count = (uint8_t)(remaining_wait >> 8);
	c = (uint8_t)remaining_wait;
	AT8(CHANNEL(channel - 0x5u)->wait, 1) = count;
	AS8(CHANNEL(channel_2)->wait) = c;
	if ((c | count) != 0u)
	{
		z80_block(25);
		if (CHANNEL(channel_2)->flags >> 7 != 0u)
		{
			z80_cycles(6);
			return held_pointer;
		}
		z80_block(30);
		if (((CHANNEL(channel_2)->flags >> 1) & 1u) != 0u)
		{
			z80_block(28);
			channel = channel - 1u - 1u - 1u;
			return pcm_sound_update(held_pointer, channel, channel_2, pcm_voice);
		}
		z80_block(30);
		if (current_channel_index == 3u)
		{
			z80_block(22);
			if (CHANNEL(PCM_SOUND_CHANNEL)->sound != 0u)
			{
				z80_cycles(6);
				return held_pointer;
			}
		}
		z80_block(100);
		remaining_hold_ticks = CHANNEL(channel_2)->pcm.hold_ticks - 1u;
		b = (uint8_t)(remaining_hold_ticks >> 8);
		c = (uint8_t)remaining_hold_ticks;
		CHANNEL(channel_2)->pcm.hold_ticks = ((uint32_t)b << 8) | c;
		if ((b | c) == 0u)
		{
			z80_block(56);
			AS8(CHANNEL(channel_2)->pcm.hold_ticks)++;
			release_timer = CHANNEL(channel_2)->pcm.release_timer;
			CHANNEL(channel_2)->pcm.release_timer = release_timer - 1u;
			if (release_timer == 1u)
			{
				z80_block(93);
				CHANNEL(channel_2)->pcm.release_timer = CHANNEL(channel_2)->pcm.release_period;
				release_level = CHANNEL(channel_2)->pcm.release_level + CHANNEL(channel_2)->pcm.release_step;
				if (release_level >= 0x80u)
				{
					z80_block(7);
					release_level = 0x7Fu;
				}
				z80_block(19);
				CHANNEL(channel_2)->pcm.release_level = release_level;
			}
		}
		z80_block(62);
		channel = IN_PAGE(channel, (uint8_t)(0x18u + channel));
		de = z80_read8(channel);
		channel++;
		de |= (uint32_t)z80_read8(channel) << 8;
		channel++;
		glide_amount = z80_read8(channel);
		a = glide_amount;
		if (glide_amount != 0u)
		{
			z80_cycles(7);
			bc = ((uint32_t)b << 8) | c;
			pcm_glide(channel_2, &bc, &de, &channel, &a);
			b = (uint8_t)(bc >> 8);
			c = (uint8_t)bc;
		}
		z80_block(45);
		channel = IN_PAGE(channel, (uint8_t)(channel + 1u));
		z80_write8(channel, (uint8_t)de);
		channel = IN_PAGE(channel, (uint8_t)(channel + 1u));
		z80_write8(channel, de >> 8);
		channel++;
		if ((a | z80_read8(channel)) != 0u)
		{
			z80_cycles(7);
			word = ((uint32_t)b << 8) | c;
			pcm_pitch_shape_step(word, channel_2, &de, &channel);
		}
		z80_block(140);
		channel++;
		c = z80_read8(channel);
		channel++;
		b = z80_read8(channel);
		glided_pitch = de;
		pitch_shape_cursor = channel;
		de = glided_pitch + (((uint32_t)b << 8) | c);
		hl = pitch_shape_cursor + 1u;
		z80_write8(hl, (uint8_t)de);
		hl++;
		z80_write8(hl, de >> 8);
		z80_write16(pcm_voice, de);
		hl++;
		a = z80_read8(hl);
		if (a >> 7 != 0u)
		{
			z80_cycles(7);
			word = ((uint32_t)b << 8) | c;
			pcm_volume_shape_step(channel_2, &word, &de, &hl, &a);
		}
		z80_block(70);
		a_alt = a;
		hl++;
		a = z80_read8(hl);
		hl++;
		c = a + z80_read8(hl);
		fadeout_doubled = (uint32_t)fade_step_count << 1;
		a = fadeout_doubled + c;
		if ((uint8_t)(fadeout_doubled + c) < fadeout_doubled == 0u)
			z80_cycles(5);
		else
		{
			z80_block(7);
			a = 0x7Fu;
		}
		z80_block(186);
		hl++;
		de_2 = z80_read8(hl);
		hl++;
		sweep_volume_word = de_2 | ((uint32_t)z80_read8(hl) << 8);
		sweep_volume_cursor = hl;
		hl = sweep_volume_cursor + 1u;
		attenuation_with_fadeout = sweep_volume_word + a;
		unused_attenuation_cursor = hl;
		de = attenuation_with_fadeout + z80_read8(hl);
		hl = unused_attenuation_cursor + 1u;
		attenuation_with_unused = de;
		de = hl;
		c = pcm_volume_offset_low;
		b = pcm_volume_offset_high;
		hl = attenuation_with_unused + z80_read8(hl) + (((uint32_t)b << 8) | c);
		attenuation_overflow = (hl & 0x80u) | (hl >> 8);
		a = attenuation_overflow;
		if (attenuation_overflow != 0u)
		{
			z80_block(18);
			if ((hl >> 8) >> 7 == 0u)
			{
				z80_block(11);
				a = 0x7Fu;
				hl = IN_PAGE(hl, 0x7Fu);
			}
		}
		z80_block(18);
		clamp_marker = a;
		a = a_alt;
		a_alt = clamp_marker;
		shape_level = a;
		a = shape_level - hl;
		if (shape_level < (uint8_t)hl)
		{
			z80_block(4);
			a = 0u;
		}
		else
		{
			z80_block(17);
			if (a < 4u)
			{
				z80_block(4);
				a = 0u;
			}
		}
		z80_block(54);
		z80_write8((uint16_t)(pcm_voice + 7u), a);
		release_level_cursor = de;
		held_pointer = hl;
		hl = release_level_cursor + 1u;
		a = z80_read8(hl);
		if (a >> 7 != 0u)
		{
			z80_cycles(7);
			bc = ((uint32_t)b << 8) | c;
			pcm_pan_shape_step(channel_2, &bc, &held_pointer, &hl, &a);
			b = (uint8_t)(bc >> 8);
			c = (uint8_t)bc;
		}
		z80_block(17);
		held_word = ((uint32_t)b << 8) | c;
		pcm_write_pan(held_word, a, &held_pointer, &hl);
		z80_block(46);
		if ((z80_read8(PCM_FA29) & current_voice_mask & 0xFu) != 0u)
		{
			z80_cycles(6);
			return held_pointer;
		}
		z80_block(25);
		hl++;
		if (z80_read8(hl) < 2u)
		{
			z80_cycles(6);
			return held_pointer;
		}
		z80_block(207);
		hl = IN_PAGE(hl, (uint8_t)(6u + hl));
		z80_write8((uint16_t)(pcm_voice + 2u), z80_read8(hl));
		hl++;
		z80_write8((uint16_t)(pcm_voice + 3u), z80_read8(hl));
		hl++;
		z80_write8((uint16_t)(pcm_voice + 4u), z80_read8(hl));
		z80_write8((uint16_t)(pcm_voice + 5u), z80_read8((uint16_t)(hl + 1u)));
		a = current_voice_mask & 0xFu;
		b = a;
		a = voice_key_and_reverse_copy & ~a;
		z80_write8(PCM_FA28, a);
		c = a | b;
		do
		{
			z80_block(34);
		} while ((z80_read8(PCM_FA29) & 0xFu & b) != 0u);
		z80_block(40);
		a = c;
		voice_key_and_reverse_copy = a;
		z80_write8(PCM_FA28, a);
		return held_pointer;
	}
	z80_block(37);
	channel++;
	track_pointer = (uint8_t)CHANNEL(channel - 0x6u)->track;
	channel++;
	track_pointer |= (uint32_t)(uint8_t)(CHANNEL(channel - 0x7u)->track >> 8u) << 8;
	saved_channel = channel;
	z80_block(6);
	track_pointer++;
	for (;;)
	{
		z80_block(24);
		current_byte = z80_read8(track_pointer);
		if (current_byte < 0xD0u)
		{
			z80_block(7);
			length_nibble = current_byte & 0xFu;
			zero = length_nibble == 0u;
			a = length_nibble;
			note_byte_reached = true;
		}
		if (note_byte_reached)
			break;
		z80_block(82);
		c = (current_byte + 0x30u) << 1;
		count = 0u;
		octave = z80_read8(track_pointer);
		jump_target = track_commands_3[c / 2u];
		switch (jump_target)
		{
		case 0x00480Eu:
			z80_block(79);
			c = TABLE8(pcm_volume_steps, (uint16_t)(((uint32_t)count << 8) | (z80_read8(track_pointer) & 0xFu)));
			a = CHANNEL(channel_2)->pcm.dynamic_scale;
			if (a == 0u)
			{
				z80_block(4);
				a++;
			}
			z80_block(8);
			count = a;
			a = 0u;
			for (;;)
			{
				z80_block(12);
				a += c;
				count--;
				if (count == 0u)
					break;
				z80_cycles(5);
			}
			z80_block(36);
			CHANNEL(channel_2)->pcm.dynamic = a & 0x7Fu;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x004834u:
			z80_block(42);
			track_pointer++;
			CHANNEL(channel_2)->pcm.dynamic_scale = z80_read8(track_pointer);
			z80_block(6);
			track_pointer++;
			continue;
		case 0x00483Cu:
			break;
		case 0x004852u:
			z80_block(69);
			track_pointer++;
			a = z80_read8(track_pointer);
			CHANNEL(channel_2)->pcm.pan = a;
			CHANNEL(channel_2)->track_pan = a;
			if (a >> 7 == 0u)
			{
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(104);
			a &= 0x7Fu;
			c = ((uint32_t)a << 1) | (a >> 7);
			CHANNEL(channel_2)->pcm.pan_shape = TABLE16(pcm_shapes_62, (uint16_t)(((uint32_t)count << 8) | c));
			z80_block(6);
			track_pointer++;
			continue;
		case 0x004873u:
			z80_block(42);
			track_pointer++;
			CHANNEL(channel_2)->pcm.hold = z80_read8(track_pointer);
			z80_block(6);
			track_pointer++;
			continue;
		case 0x00487Bu:
			z80_block(79);
			track_pointer++;
			CHANNEL(channel_2)->pcm.release_step = z80_read8(track_pointer) & 0xFu;
			release_period_nibble = z80_read8(track_pointer) & ~0xFu;
			a = (release_period_nibble >> 1) | ((uint32_t)release_period_nibble << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			if (release_period_nibble == 0u)
			{
				z80_block(19);
				CHANNEL(channel_2)->pcm.hold = a;
			}
			z80_block(29);
			CHANNEL(channel_2)->pcm.release_period = a;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x004895u:
			z80_block(48);
			length_base = CHANNEL(channel_2)->pcm.length_base;
			if (length_base == CHANNEL(channel_2)->pcm.length_unit)
			{
				z80_block(41);
				c = length_base;
				CHANNEL(channel_2)->pcm.length_unit = length_base * 2u + c;
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(29);
			CHANNEL(channel_2)->pcm.length_unit = length_base;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x0048ADu:
			z80_block(33);
			CHANNEL(channel_2)->flags |= 0x20u;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x0048B4u:
			z80_block(33);
			if (CHANNEL(channel_2)->pcm.saved_unit != 0u)
			{
				z80_block(105);
				CHANNEL(channel_2)->pcm.length_unit = CHANNEL(channel_2)->pcm.saved_unit;
				CHANNEL(channel_2)->pcm.saved_unit = count;
				CHANNEL(channel_2)->pcm.stretch_timer = count;
				CHANNEL(channel_2)->stretch_period = count;
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(57);
			a = CHANNEL(channel_2)->pcm.length_unit;
			c = a;
			CHANNEL(channel_2)->pcm.saved_unit = a;
			carry = a & 1u;
			a = a >> 1;
			if (carry == 0u)
				z80_cycles(5);
			else
			{
				z80_block(42);
				CHANNEL(channel_2)->stretch_period = c;
				c--;
				CHANNEL(channel_2)->pcm.stretch_timer = c;
			}
			z80_block(29);
			CHANNEL(channel_2)->pcm.length_unit = a;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x0048E5u:
			z80_block(30);
			track_pointer++;
			drum_kit_nibble = z80_read8(track_pointer) & ~0xFu;
			flags = drum_kit_nibble;
			if (drum_kit_nibble != 0u)
			{
				z80_block(168);
				flags = (flags >> 1) | ((uint32_t)flags << 7);
				flags = (flags >> 1) | ((uint32_t)flags << 7);
				flags = (flags >> 1) | ((uint32_t)flags << 7);
				CHANNEL(channel_2)->pcm.octave = ((flags >> 1) | ((uint32_t)flags << 7)) - 1u;
				length_base = z80_read8(track_pointer) & 0xFu;
				CHANNEL(channel_2)->pcm.length_base = length_base;
				c = length_base;
				CHANNEL(channel_2)->pcm.length_unit = length_base * 2u + c;
				track_pointer++;
				CHANNEL(channel_2)->pcm.volume = z80_read8(track_pointer);
				CHANNEL(channel_2)->flags |= 2u;
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(93);
			CHANNEL(channel_2)->flags = flags;
			length_base = z80_read8(track_pointer);
			CHANNEL(channel_2)->pcm.length_base = length_base;
			CHANNEL(channel_2)->pcm.length_unit = length_base * 2u + length_base;
			bc = (uint32_t)count << 8;
			pcm_load_sample(channel_2, &bc, &track_pointer);
			count = (uint8_t)(bc >> 8);
			c = (uint8_t)bc;
			z80_block(81);
			track_pointer++;
			CHANNEL(channel_2)->pcm.volume = z80_read8(track_pointer) & 0x7Fu;
			track_pointer++;
			CHANNEL(channel_2)->pcm.hold = z80_read8(track_pointer);
			z80_block(6);
			track_pointer++;
			continue;
		case 0x00492Bu:
			z80_block(50);
			track_pointer++;
			CHANNEL(channel_2)->flags &= 0x7Fu;
			a = z80_read8(track_pointer);
			if (a == 0u)
			{
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(56);
			CHANNEL(channel_2)->pcm.octave = a - 1u;
			CHANNEL(channel_2)->flags |= 2u;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x004940u:
			z80_block(73);
			track_pointer++;
			length_base = z80_read8(track_pointer);
			CHANNEL(channel_2)->pcm.length_base = length_base;
			c = length_base;
			CHANNEL(channel_2)->pcm.length_unit = length_base * 2u + c;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x00494Eu:
			z80_block(17);
			bc = (uint32_t)count << 8;
			pcm_load_sample(channel_2, &bc, &track_pointer);
			count = (uint8_t)(bc >> 8);
			c = (uint8_t)bc;
			z80_block(10);
			z80_block(6);
			track_pointer++;
			continue;
		case 0x004954u:
			z80_block(49);
			track_pointer++;
			CHANNEL(channel_2)->pcm.volume = z80_read8(track_pointer) & 0x7Fu;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x00495Eu:
			z80_block(46);
			track_pointer++;
			pitch_shape_number = z80_read8(track_pointer);
			CHANNEL(channel_2)->pcm.pitch_shape_number = pitch_shape_number;
			carry = 0u;
			if (pitch_shape_number == 0u)
			{
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(133);
			c = ((uint32_t)pitch_shape_number << 1) | carry;
			hl = pcm_shapes_60_ADDRESS + (((uint32_t)count << 8) | c);
			c = TABLE8(pcm_shapes_60, (uint16_t)(((uint32_t)count << 8) | c));
			count = SOUND_ROM8(hl + 1u);
			CHANNEL(channel_2)->pcm.pitch_shape = ((uint32_t)count << 8) | c;
			track_pointer++;
			pitch_shape_delay_nibble = z80_read8(track_pointer) & ~0xFu;
			pitch_shape_delay = (pitch_shape_delay_nibble >> 1) | ((uint32_t)pitch_shape_delay_nibble << 7);
			pitch_shape_delay = (pitch_shape_delay >> 1) | ((uint32_t)pitch_shape_delay << 7);
			pitch_shape_delay = (pitch_shape_delay >> 1) | ((uint32_t)pitch_shape_delay << 7);
			pitch_shape_delay = (pitch_shape_delay >> 1) | ((uint32_t)pitch_shape_delay << 7);
			if (pitch_shape_delay_nibble != 0u)
			{
				z80_block(27);
				count = pitch_shape_delay;
				c = CHANNEL(channel_2)->pcm.length_unit;
				pitch_shape_delay = 0u;
				for (;;)
				{
					z80_block(12);
					pitch_shape_delay += c;
					count--;
					if (count == 0u)
						break;
					z80_cycles(5);
				}
			}
			z80_block(66);
			CHANNEL(channel_2)->pcm.pitch_shape_delay = pitch_shape_delay;
			pitch_shape_depth = z80_read8(track_pointer) & 0xFu;
			CHANNEL(channel_2)->pcm.pitch_shape_depth = pitch_shape_depth;
			if (pitch_shape_depth != 0u)
			{
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(33);
			CHANNEL(channel_2)->pcm.pitch_shape_depth++;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x00499Cu:
			z80_block(27);
			track_pointer++;
			level = z80_read8(track_pointer);
			if (level == 0u)
			{
				z80_block(48);
				CHANNEL(channel_2)->pcm.level = CHANNEL(channel_2)->pcm.saved_level;
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(165);
			level |= 0x80u;
			CHANNEL(channel_2)->pcm.saved_level = CHANNEL(channel_2)->pcm.level;
			CHANNEL(channel_2)->pcm.level = level;
			c = (uint32_t)level << 1;
			CHANNEL(channel_2)->pcm.volume_shape = TABLE16(pcm_shapes_5e, (uint16_t)(((uint32_t)count << 8) | c));
			z80_block(6);
			track_pointer++;
			continue;
		case 0x0049C9u:
			z80_block(42);
			track_pointer++;
			CHANNEL(channel_2)->pcm.glide_rate = z80_read8(track_pointer);
			z80_block(6);
			track_pointer++;
			continue;
		case 0x0049D1u:
			z80_block(52);
			track_pointer++;
			a = z80_read8(track_pointer);
			hl = a;
			a &= 0x30u;
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			count = ((a >> 1) | ((uint32_t)a << 7)) + 1u;
			a = 0u;
			for (;;)
			{
				z80_block(15);
				a += 0xCu;
				count--;
				if (count == 0u)
					break;
				z80_cycles(5);
			}
			z80_block(47);
			hl |= (uint32_t)(uint8_t)(a - 0xCu) << 8;
			a = (z80_read8(track_pointer) & 0xFu) + (hl >> 8);
			if ((uint8_t)hl >> 7)
			{
				z80_block(8);
				a = 0u - a;
			}
			z80_block(18);
			if ((((uint8_t)hl >> 6) & 1u) != 0u)
			{
				z80_block(23);
				global_transpose = a;
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(29);
			CHANNEL(channel_2)->pcm.transposition = a;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x004A00u:
			z80_block(42);
			track_pointer++;
			a = z80_read8(track_pointer);
			c = a;
			a &= 0x7Fu;
			if (c >> 7)
			{
				z80_block(16);
				count--;
				c = 0u - a;
			}
			z80_block(48);
			CHANNEL(channel_2)->pcm.detune = ((uint32_t)count << 8) | c;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x004A17u:
			z80_block(33);
			if (CHANNEL(channel_2)->pcm.sweep_count != 0u)
			{
				z80_block(33);
				sweep_count = CHANNEL(channel_2)->pcm.sweep_count;
				CHANNEL(channel_2)->pcm.sweep_count = sweep_count - 1u;
				if (sweep_count == 1u)
				{
					z80_block(76);
					CHANNEL(channel_2)->pcm.sweep_volume = 0u;
					CHANNEL(channel_2)->pcm.sweep_pitch = 0u;
					CHANNEL(channel_2)->pcm.sweep_count = 0u;
					z80_block(10);
					z80_block(6);
					track_pointer++;
					continue;
				}
				z80_block(90);
				CHANNEL(channel_2)->pcm.sweep_pitch += CHANNEL(channel_2)->pcm.sweep_pitch_step;
				sweep_timer = CHANNEL(channel_2)->pcm.sweep_timer;
				CHANNEL(channel_2)->pcm.sweep_timer = sweep_timer - 1u;
				if (sweep_timer == 1u)
				{
					z80_block(171);
					CHANNEL(channel_2)->pcm.sweep_timer = CHANNEL(channel_2)->pcm.sweep_period;
					bc_alt = ((uint32_t)count << 8) | c;
					c = (uint8_t)CHANNEL(channel_2)->pcm.sweep_volume;
					b = (uint8_t)(CHANNEL(channel_2)->pcm.sweep_volume >> 8u);
					sweep_volume = CHANNEL(channel_2)->pcm.sweep_volume_step + (((uint32_t)b << 8) | c);
					CHANNEL(channel_2)->pcm.sweep_volume = sweep_volume;
					previous_sweep_volume = ((uint32_t)b << 8) | c;
					count = (uint8_t)(bc_alt >> 8);
					c = (uint8_t)bc_alt;
					bc_alt = previous_sweep_volume;
					hl_alt = sweep_volume;
				}
				z80_block(48);
				track_pointer = CHANNEL(channel_2)->pcm.sweep_return;
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(74);
			track_pointer++;
			CHANNEL(channel_2)->pcm.sweep_count = z80_read8(track_pointer);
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
			CHANNEL(channel_2)->pcm.sweep_pitch_step = sweep_pitch_step;
			track_pointer++;
			a = z80_read8(track_pointer);
			c = a;
			a &= 0xFu;
			if (c >> 7 == 0u)
			{
				z80_block(12);
				a = 0u - a;
				count--;
			}
			z80_block(208);
			AT8(CHANNEL(channel_2)->pcm.sweep_volume_step, 1) = count;
			AS8(CHANNEL(channel_2)->pcm.sweep_volume_step) = a;
			a = (c >> 1) | ((uint32_t)c << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			a = (a >> 1) | ((uint32_t)a << 7);
			a = ((a >> 1) | ((uint32_t)a << 7)) & 7u;
			CHANNEL(channel_2)->pcm.sweep_period = a;
			CHANNEL(channel_2)->pcm.sweep_timer = a;
			CHANNEL(channel_2)->pcm.sweep_return = track_pointer;
			CHANNEL(channel_2)->pcm.sweep_volume = 0u;
			CHANNEL(channel_2)->pcm.sweep_pitch = 0u;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x004AB0u:
			z80_block(10);
			z80_block(6);
			track_pointer++;
			continue;
		case 0x004AB3u:
			z80_block(49);
			b = 0u;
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
			z80_block(68);
			fm_level_offset = a;
			fm_level_offset_sign = b;
			count = 0u;
			track_pointer++;
			a = z80_read8(track_pointer);
			if (a >> 7)
			{
				z80_block(19);
				a = 0u - (a & 0x7Fu);
				count--;
			}
			z80_block(40);
			pcm_volume_offset_low = a;
			pcm_volume_offset_high = count;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x004AE1u:
			z80_block(41);
			octave = (octave & 0xFu) - 1u;
			if (((CHANNEL(channel_2)->flags >> 1) & 1u) == 0u)
			{
				z80_block(23);
				count = octave + 2u;
				c = 0xCu;
				octave = 0u;
				for (;;)
				{
					z80_block(12);
					octave += c;
					count--;
					if (count == 0u)
						break;
					z80_cycles(5);
				}
				z80_block(4);
				octave -= c;
			}
			z80_block(29);
			CHANNEL(channel_2)->pcm.octave = octave;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x004AFBu:
			z80_block(52);
			track_pointer++;
			a_alt = z80_read8(track_pointer);
			a = z80_read8((uint16_t)(track_pointer + 1u));
			track_pointer = (uint32_t)a << 8;
			jump_address_high = a;
			a = a_alt;
			a_alt = jump_address_high;
			track_pointer |= a;
			continue;
		case 0x004B06u:
			z80_block(48);
			if (((uint8_t)CHANNEL(channel_2)->pcm.repeat_start | (uint8_t)(CHANNEL(channel_2)->pcm.repeat_start >> 8u)) == 0u)
			{
				z80_block(67);
				CHANNEL(channel_2)->pcm.repeat_start = track_pointer;
				CHANNEL(channel_2)->pcm.repeat_count = 0u;
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(65);
			track_pointer++;
			repeat_count = z80_read8(track_pointer);
			CHANNEL(channel_2)->pcm.repeat_count++;
			if (repeat_count == CHANNEL(channel_2)->pcm.repeat_count)
			{
				z80_block(48);
				CHANNEL(channel_2)->pcm.repeat_start = 0u;
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(48);
			track_pointer = CHANNEL(channel_2)->pcm.repeat_start;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x004B3Bu:
			z80_block(48);
			if (((uint8_t)CHANNEL(channel_2)->pcm.repeat_2_start | (uint8_t)(CHANNEL(channel_2)->pcm.repeat_2_start >> 8u)) == 0u)
			{
				z80_block(67);
				CHANNEL(channel_2)->pcm.repeat_2_start = track_pointer;
				CHANNEL(channel_2)->pcm.repeat_2_count = 0u;
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(65);
			track_pointer++;
			repeat_2_count = z80_read8(track_pointer);
			CHANNEL(channel_2)->pcm.repeat_2_count++;
			if (repeat_2_count == CHANNEL(channel_2)->pcm.repeat_2_count)
			{
				z80_block(48);
				CHANNEL(channel_2)->pcm.repeat_2_start = 0u;
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(48);
			track_pointer = CHANNEL(channel_2)->pcm.repeat_2_start;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x004B70u:
			z80_block(48);
			if ((CHANNEL(channel_2)->pcm.call_return_low | CHANNEL(channel_2)->pcm.call_return_high) != 0u)
			{
				z80_block(86);
				track_pointer = CHANNEL(channel_2)->pcm.call_return_low | ((uint32_t)CHANNEL(channel_2)->pcm.call_return_high << 8);
				CHANNEL(channel_2)->pcm.call_return_low = 0u;
				CHANNEL(channel_2)->pcm.call_return_high = 0u;
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(86);
			track_pointer++;
			a = z80_read8(track_pointer);
			track_pointer++;
			CHANNEL(channel_2)->pcm.call_return_low = (uint8_t)track_pointer;
			CHANNEL(channel_2)->pcm.call_return_high = track_pointer >> 8;
			c = a;
			track_pointer = ((uint32_t)z80_read8(track_pointer) << 8) | c;
			continue;
		case 0x004B9Au:
			z80_block(48);
			if (((uint8_t)CHANNEL(channel_2)->pcm.call_2_return | (uint8_t)(CHANNEL(channel_2)->pcm.call_2_return >> 8u)) != 0u)
			{
				z80_block(86);
				track_pointer = CHANNEL(channel_2)->pcm.call_2_return;
				CHANNEL(channel_2)->pcm.call_2_return = 0u;
				z80_block(6);
				track_pointer++;
				continue;
			}
			z80_block(86);
			track_pointer++;
			a = z80_read8(track_pointer);
			track_pointer++;
			CHANNEL(channel_2)->pcm.call_2_return = track_pointer;
			c = a;
			track_pointer = ((uint32_t)z80_read8(track_pointer) << 8) | c;
			continue;
		case 0x004BC4u:
			z80_block(59);
			segment_pass = CHANNEL(channel_2)->pcm.segment_pass + 1u;
			CHANNEL(channel_2)->pcm.segment_pass = segment_pass;
			if (segment_pass == 1u)
			{
				z80_block(48);
				CHANNEL(channel_2)->pcm.segment_start = track_pointer;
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
				track_pointer = CHANNEL(channel_2)->pcm.segment_end;
				continue;
			}
			z80_block(30);
			track_pointer++;
			if (z80_read8(track_pointer) == 0xFEu)
			{
				z80_block(25);
				CHANNEL(channel_2)->pcm.segment_pass = 0xFFu;
				track_pointer++;
			}
			z80_block(86);
			CHANNEL(channel_2)->pcm.segment_end = track_pointer;
			track_pointer = CHANNEL(channel_2)->pcm.segment_start;
			z80_block(6);
			track_pointer++;
			continue;
		case 0x004C07u:
			z80_block(129);
			a = voice_key_and_reverse_copy & ~(current_voice_mask & 0xFu);
			voice_key_and_reverse_copy = a;
			z80_write8(PCM_FA28, a);
			CHANNEL(channel_2)->sound = 0u;
			CHANNEL(channel_2)->priority = 0u;
			return track_pointer;
		}
		break;
	}
	if (!note_byte_reached)
	{
		do
		{
			z80_block(34);
			count++;
			track_pointer++;
			a = z80_read8(track_pointer);
		} while (a == 0xD9u);
		z80_block(17);
		extended_length_nibble = a & 0xFu;
		a = extended_length_nibble;
		if (extended_length_nibble == 0u)
		{
			z80_block(7);
			a = 0x10u;
		}
		for (;;)
		{
			z80_block(15);
			zero = (uint8_t)(a + 0x10u) == 0u;
			a += 0x10u;
			count--;
			if (count == 0u)
				break;
			z80_cycles(5);
		}
		z80_block(10);
	}
	z80_block(50);
	channel = saved_channel;
	AT8(CHANNEL(channel - 0x7u)->track, 1) = track_pointer >> 8;
	AS8(CHANNEL(channel_2)->track) = (uint8_t)track_pointer;
	parked_word = ((uint32_t)count << 8) | c;
	count = (uint8_t)(bc_alt >> 8);
	c = (uint8_t)bc_alt;
	bc_alt = parked_word;
	parked_track_pointer = track_pointer;
	held_pointer = de_alt;
	de_alt = parked_track_pointer;
	hl_alt = channel;
	if (zero)
	{
		z80_block(7);
		a |= 0x10u;
	}
	z80_block(30);
	if (((CHANNEL(channel_2)->flags >> 5) & 1u) == 0u)
	{
		z80_block(39);
		count = a;
		field_pointer = 0u;
		held_pointer = CHANNEL(channel_2)->pcm.length_unit;
		for (;;)
		{
			z80_block(19);
			field_pointer += held_pointer;
			count--;
			if (count == 0u)
				break;
			z80_cycles(5);
		}
		z80_block(30);
		if ((CHANNEL(channel_2)->flags >> 6) & 1u)
		{
			z80_block(68);
			c = CHANNEL(channel_2)->pcm.grace_ticks;
			count = 0u;
			field_pointer -= c;
			CHANNEL(channel_2)->flags &= 0xBFu;
		}
		z80_block(38);
		CHANNEL(channel_2)->wait = field_pointer;
	}
	else
	{
		z80_block(117);
		c = a;
		a = a * 2u + c;
		AS8(CHANNEL(channel_2)->wait) = a;
		field_pointer = a;
		CHANNEL(channel_2)->pcm.grace_ticks = a;
		CHANNEL(channel_2)->flags |= 0x40u;
		CHANNEL(channel_2)->flags &= 0xDFu;
	}
	z80_block(30);
	if (((CHANNEL(channel_2)->flags >> 1) & 1u) != 0u)
	{
		z80_block(28);
		note_length_word = ((uint32_t)count << 8) | c;
		b = (uint8_t)(bc_alt >> 8);
		c = (uint8_t)bc_alt;
		bc_alt = note_length_word;
		length_unit_word = held_pointer;
		held_pointer = de_alt;
		de_alt = length_unit_word;
		note_wait_ticks = field_pointer;
		hl = hl_alt;
		hl_alt = note_wait_ticks;
		drum_number_nibble = z80_read8(held_pointer) & ~0xFu;
		a = drum_number_nibble;
		if (drum_number_nibble == 0u)
		{
			z80_block(104);
			CHANNEL(channel_2)->flags |= 0x80u;
			a = voice_key_and_reverse_copy & ~(current_voice_mask & 0xFu);
			voice_key_and_reverse_copy = a;
			z80_write8(PCM_FA28, a);
			return held_pointer;
		}
		z80_block(148);
		a = (a >> 1) | ((uint32_t)a << 7);
		a = (a >> 1) | ((uint32_t)a << 7);
		bc_alt = ((uint32_t)b << 8) | c;
		de_alt = held_pointer;
		hl_alt = hl;
		c = (a >> 1) | ((uint32_t)a << 7);
		octave = CHANNEL(channel_2)->pcm.octave;
		de = (uint8_t)(((uint32_t)octave << 1) | (octave >> 7));
		hl = TABLE16(pcm_drum_kits, de) + c;
		sound_record_pointer = z80_read16(hl);
		return pcm_sound_start(sound_record_pointer, channel_2, pcm_voice);
	}
	z80_block(30);
	if (current_channel_index == 3u)
	{
		z80_block(22);
		if (CHANNEL(PCM_SOUND_CHANNEL)->sound != 0u)
		{
			z80_cycles(6);
			return held_pointer;
		}
	}
	z80_block(33);
	a = CHANNEL(channel_2)->pcm.hold;
	if (a != 0u)
	{
		z80_block(19);
		held_pointer = field_pointer;
		field_pointer = count | ((uint32_t)count << 8);
		count = 8u;
		for (;;)
		{
			z80_block(30);
			carry = (held_pointer >> 8) & 1u;
			held_pointer = (held_pointer & 0xFFu) | ((uint32_t)((held_pointer >> 8) >> 1) << 8);
			held_pointer = IN_PAGE(held_pointer, (uint8_t)(((uint8_t)held_pointer >> 1) | (carry << 7)));
			hold_factor_bits = a;
			a = ((uint32_t)hold_factor_bits << 1) | (hold_factor_bits >> 7);
			if (hold_factor_bits >> 7)
			{
				z80_block(11);
				field_pointer += held_pointer;
			}
			z80_block(8);
			count--;
			if (count == 0u)
				break;
			z80_cycles(5);
		}
		z80_block(18);
		if ((uint8_t)((field_pointer >> 8) | field_pointer) == 0u)
		{
			z80_block(4);
			field_pointer = (field_pointer & ~0xFFu) | (uint8_t)(field_pointer + 1u);
		}
	}
	z80_block(113);
	CHANNEL(channel_2)->pcm.hold_ticks = field_pointer;
	bc_alt = ((uint32_t)count << 8) | c;
	shifted_wait_ticks = held_pointer;
	held_pointer = de_alt;
	de_alt = shifted_wait_ticks;
	computed_hold_ticks = field_pointer;
	hl = hl_alt;
	hl_alt = computed_hold_ticks;
	a = voice_key_and_reverse_copy & ~(current_voice_mask & 0xFu);
	voice_key_and_reverse_copy = a;
	z80_write8(PCM_FA28, a);
	for (;;)
	{
		z80_block(55);
		if ((z80_read8(PCM_FA29) & 0xFu & current_voice_mask & 0xFu) == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(360);
	a = voice_loop_and_adpcm_copy & ~(current_voice_mask & ~0xFu);
	voice_loop_and_adpcm_copy = a;
	z80_write8(PCM_FA2A, a);
	CHANNEL(channel_2)->pcm.pitch_shape_offset = 0u;
	b = 0u;
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 0u);
	hl++;
	z80_write8(hl, 1u);
	hl++;
	z80_write8(hl, 1u);
	hl++;
	z80_write8(hl, 1u);
	hl++;
	z80_write8(hl, 1u);
	hl++;
	z80_write8(hl, 1u);
	hl++;
	z80_write8(hl, 0xFFu);
	hl++;
	z80_write8(hl, 0xFFu);
	hl++;
	z80_write8(hl, 0xFFu);
	hl++;
	a = z80_read8(hl);
	hl++;
	z80_write8(hl, a);
	pitch_step_nibble = z80_read8(held_pointer) & ~0xFu;
	a = pitch_step_nibble;
	if (pitch_step_nibble == 0u)
	{
		z80_block(33);
		CHANNEL(channel_2)->flags |= 0x80u;
		return held_pointer;
	}
	z80_block(254);
	CHANNEL(channel_2)->flags &= 0x7Fu;
	a = (a >> 1) | ((uint32_t)a << 7);
	a = (a >> 1) | ((uint32_t)a << 7);
	a = (a >> 1) | ((uint32_t)a << 7);
	hl++;
	a = ((a >> 1) | ((uint32_t)a << 7)) + z80_read8(hl);
	hl++;
	a += z80_read8(hl);
	hl++;
	a = global_transpose + (a + z80_read8(hl));
	c = ((uint32_t)a << 1) | (a >> 7);
	de = hl;
	hl = pcm_pitches_ADDRESS - 0x2u + (((uint32_t)b << 8) | c);
	c = TABLE8(pcm_pitches, (uint16_t)((((uint32_t)b << 8) | c) - 2u));
	b = SOUND_ROM8(hl + 1u);
	hl = de + 1u;
	sweep_volume_low = z80_read8(hl);
	hl++;
	detune_word = sweep_volume_low | ((uint32_t)z80_read8(hl) << 8);
	detune_cursor = hl;
	de = detune_word + (((uint32_t)b << 8) | c);
	hl = detune_cursor + 1u;
	z80_write8(hl, (uint8_t)de);
	hl++;
	z80_write8(hl, de >> 8);
	hl++;
	note_glide_amount = z80_read8(hl);
	a = note_glide_amount;
	if (note_glide_amount != 0u)
	{
		z80_cycles(7);
		word = ((uint32_t)b << 8) | c;
		pcm_glide_start(channel_2, &word, &de, &hl, &a);
		b = (uint8_t)(word >> 8);
		c = (uint8_t)word;
	}
	z80_block(43);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	z80_write8(hl, (uint8_t)de);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	z80_write8(hl, de >> 8);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	if ((a | z80_read8(hl)) != 0u)
	{
		z80_cycles(7);
		word = ((uint32_t)b << 8) | c;
		pcm_pitch_shape_step(word, channel_2, &de, &hl);
	}
	z80_block(138);
	hl = IN_PAGE(hl, (uint8_t)(hl + 1u));
	c = z80_read8(hl);
	hl++;
	b = z80_read8(hl);
	note_glided_pitch = de;
	note_pitch_shape_cursor = hl;
	de = note_glided_pitch + (((uint32_t)b << 8) | c);
	hl = note_pitch_shape_cursor + 1u;
	z80_write8(hl, (uint8_t)de);
	hl++;
	z80_write8(hl, de >> 8);
	z80_write16(pcm_voice, de);
	hl++;
	a = z80_read8(hl);
	if (a >> 7 != 0u)
	{
		z80_cycles(7);
		word = ((uint32_t)b << 8) | c;
		pcm_volume_shape_step(channel_2, &word, &de, &hl, &a);
	}
	z80_block(70);
	a_alt = a;
	hl++;
	a = z80_read8(hl);
	hl++;
	c = a + z80_read8(hl);
	note_fadeout_doubled = (uint32_t)fade_step_count << 1;
	a = note_fadeout_doubled + c;
	if ((uint8_t)(note_fadeout_doubled + c) < note_fadeout_doubled == 0u)
		z80_cycles(5);
	else
	{
		z80_block(7);
		a = 0x7Fu;
	}
	z80_block(168);
	hl++;
	sweep_low_byte = z80_read8(hl);
	hl++;
	note_sweep_volume_word = sweep_low_byte | ((uint32_t)z80_read8(hl) << 8);
	note_sweep_volume_cursor = hl;
	hl = note_sweep_volume_cursor + 1u;
	note_attenuation_with_fadeout = note_sweep_volume_word + a;
	de = hl;
	c = pcm_volume_offset_low;
	a = pcm_volume_offset_high;
	b = a;
	hl = note_attenuation_with_fadeout + z80_read8(hl) + (((uint32_t)b << 8) | c);
	de++;
	z80_write8(de, a);
	note_attenuation_overflow = (hl & 0x80u) | (hl >> 8);
	a = note_attenuation_overflow;
	if (note_attenuation_overflow != 0u)
	{
		z80_block(18);
		if ((hl >> 8) >> 7 == 0u)
		{
			z80_block(11);
			a = 0x7Fu;
			hl = IN_PAGE(hl, 0x7Fu);
		}
	}
	z80_block(18);
	note_clamp_marker = a;
	a = a_alt;
	a_alt = note_clamp_marker;
	note_shape_level = a;
	a = note_shape_level - hl;
	if (note_shape_level < (uint8_t)hl)
	{
		z80_block(4);
		a = 0u;
	}
	else
	{
		z80_block(17);
		if (a < 4u)
		{
			z80_block(4);
			a = 0u;
		}
	}
	z80_block(54);
	z80_write8((uint16_t)(pcm_voice + 7u), a);
	note_release_level_cursor = de;
	held_pointer = hl;
	hl = note_release_level_cursor + 1u;
	a = z80_read8(hl);
	if (a >> 7 != 0u)
	{
		z80_cycles(7);
		glide_held_pair = ((uint32_t)b << 8) | c;
		pcm_pan_shape_step(channel_2, &glide_held_pair, &held_pointer, &hl, &a);
		b = (uint8_t)(glide_held_pair >> 8);
		c = (uint8_t)glide_held_pair;
	}
	z80_block(17);
	held_word = ((uint32_t)b << 8) | c;
	pcm_write_pan(held_word, a, &held_pointer, &hl);
	z80_block(243);
	hl += 2u;
	z80_write8((uint16_t)(pcm_voice + 2u), z80_read8(hl));
	hl++;
	z80_write8((uint16_t)(pcm_voice + 3u), z80_read8(hl));
	hl++;
	z80_write8((uint16_t)(pcm_voice + 4u), z80_read8(hl));
	hl++;
	z80_write8((uint16_t)(pcm_voice + 5u), z80_read8(hl));
	z80_write8((uint16_t)(pcm_voice + 6u), z80_read8((uint16_t)(hl + 1u)));
	a = voice_key_and_reverse_copy | (current_voice_mask & 0xFu);
	voice_key_and_reverse_copy = a;
	z80_write8(PCM_FA28, a);
	return held_pointer;
}

/* Unreached: sets a K053260 voice's pitch and end from the two words after the pointer and keys that
   voice on the chip. */
void pcm_key_on_with_end(uint16_t field_pointer, uint16_t channel_record, uint16_t pcm_voice)
{
	uint8_t key_on_voice_keys = 0, start_offset_high = 0, start_offset_low = 0, voice_keys = 0;
	uint16_t start_base = 0, voice_start = 0, voice_start_address = 0;

	z80_block(302);
	field_pointer++;
	start_base = z80_read8(field_pointer);
	field_pointer++;
	start_base |= (uint32_t)z80_read8(field_pointer) << 8;
	field_pointer++;
	start_offset_low = z80_read8(field_pointer);
	start_offset_high = z80_read8((uint16_t)(field_pointer + 1u));
	voice_start = start_base + (((uint32_t)start_offset_high << 8) | start_offset_low);
	z80_write16((uint16_t)(pcm_voice + 4u), voice_start);
	voice_start_address = z80_read16((uint16_t)(channel_record + 0x47u)) - (((uint32_t)start_offset_high << 8) | start_offset_low);
	z80_write16((uint16_t)(pcm_voice + 2u), voice_start_address);
	voice_keys = current_voice_mask & 0xFu;
	key_on_voice_keys = voice_keys;
	voice_keys = voice_key_and_reverse_copy & ~voice_keys;
	z80_write8(PCM_FA28, voice_keys);
	voice_keys |= key_on_voice_keys;
	voice_key_and_reverse_copy = voice_keys;
	z80_write8(PCM_FA28, voice_keys);
}

/* Each time a PCM voice's volume shape timer runs out, reloads it from the shape's period and reads the
   shape's next value. */
void pcm_volume_shape_step(uint16_t channel, uint16_t *p_word, uint16_t *p_voice_pitch, uint16_t *p_field_pointer, uint8_t *p_volume_level)
{
	uint16_t shape_word = 0;
	uint8_t volume_shape_timer = 0;
	uint16_t caller_word = 0, caller_voice_pitch = 0;

	z80_block(35);
	*p_volume_level &= 0x7Fu;
	volume_shape_timer = CHANNEL(channel)->pcm.volume_shape_timer;
	CHANNEL(channel)->pcm.volume_shape_timer = volume_shape_timer - 1u;
	if (volume_shape_timer != 1u)
	{
		z80_cycles(6);
		return;
	}
	z80_block(65);
	caller_word = *p_word;
	shape_word = bc_alt;
	bc_alt = caller_word;
	caller_voice_pitch = *p_voice_pitch;
	*p_voice_pitch = de_alt;
	de_alt = caller_voice_pitch;
	hl_alt = *p_field_pointer;
	*p_word = (shape_word & ~0xFFu) | CHANNEL(channel)->pcm.volume_shape_period;
	CHANNEL(channel)->pcm.volume_shape_timer = (uint8_t)*p_word;
	*p_volume_level = CHANNEL(channel)->pcm.volume_shape_index + 1u;
	pcm_volume_shape_next(channel, p_word, p_voice_pitch, p_field_pointer, p_volume_level);
}

/* Reads the next value of a PCM voice's volume shape, from the pointer the voice keeps (+5E). */
void pcm_volume_shape_next(uint16_t channel, uint16_t *p_word, uint16_t *p_voice_pitch, uint16_t *p_shape_pointer, uint8_t *p_shape_index)
{
	z80_block(38);
	*p_shape_pointer = CHANNEL(channel)->pcm.volume_shape;
	pcm_volume_shape_read(channel, p_word, p_voice_pitch, p_shape_pointer, p_shape_index);
}

/* Reads a PCM voice's volume shape from the index it is given, following the shape's loop (F0), period
   (F1-FE) and hold-on-last (FF) bytes, and keeps the index and the value it reached as the voice's level
   (with bit 7 set: the level is a shape's). */
void pcm_volume_shape_read(uint16_t channel, uint16_t *p_word, uint16_t *p_voice_pitch, uint16_t *p_shape_pointer, uint8_t *p_shape_index)
{
	uint8_t command_arg = 0, shape_position = 0;
	uint16_t shape_cursor = 0;
	uint8_t position_offset = 0, shape_pointer_low = 0, command_nibble = 0;
	uint16_t active_word_at_loop = 0, active_position_at_loop = 0, caller_word_at_loop = 0, caller_voice_pitch_at_loop = 0, active_word = 0, active_position_word = 0, shape_cursor_at_level = 0;

	z80_block(22);
	shape_position = *p_shape_index;
	position_offset = *p_shape_index;
	shape_pointer_low = (uint8_t)*p_shape_pointer;
	shape_cursor = (*p_shape_pointer & ~0xFFu) | (uint8_t)(position_offset + shape_pointer_low);
	if ((uint8_t)(position_offset + shape_pointer_low) < position_offset)
	{
		z80_block(4);
		shape_cursor = (shape_cursor & 0xFFu) | ((uint32_t)(uint8_t)((shape_cursor >> 8) + 1u) << 8);
	}
	for (;;)
	{
		z80_block(24);
		*p_shape_index = z80_read8(shape_cursor);
		if (*p_shape_index < 0xF0u)
			break;
		z80_block(17);
		command_nibble = *p_shape_index & 0xFu;
		command_arg = command_nibble;
		if (command_nibble != 0u)
		{
			z80_block(17);
			if (command_arg == 0xFu)
			{
				z80_block(20);
				shape_cursor--;
				shape_position--;
				continue;
			}
			z80_block(58);
			CHANNEL(channel)->pcm.volume_shape_period = command_arg;
			CHANNEL(channel)->pcm.volume_shape_timer = command_arg;
			shape_cursor++;
			shape_position++;
			continue;
		}
		z80_block(33);
		if (CHANNEL(channel)->pcm.volume_shape_loop_start == 0u)
		{
			z80_block(58);
			CHANNEL(channel)->pcm.volume_shape_loop_count = 0u;
			shape_position++;
			shape_cursor++;
			CHANNEL(channel)->pcm.volume_shape_loop_start = shape_position;
			continue;
		}
		z80_block(65);
		shape_cursor++;
		CHANNEL(channel)->pcm.volume_shape_loop_count++;
		if (CHANNEL(channel)->pcm.volume_shape_loop_count != z80_read8(shape_cursor))
		{
			z80_block(44);
			active_word_at_loop = *p_word;
			active_position_at_loop = (*p_voice_pitch & ~0xFFu) | shape_position;
			caller_word_at_loop = bc_alt;
			*p_word = active_word_at_loop;
			bc_alt = caller_word_at_loop;
			caller_voice_pitch_at_loop = de_alt;
			*p_voice_pitch = active_position_at_loop;
			de_alt = caller_voice_pitch_at_loop;
			*p_shape_index = CHANNEL(channel)->pcm.volume_shape_loop_start;
			pcm_volume_shape_next(channel, p_word, p_voice_pitch, p_shape_pointer, p_shape_index);
			return;
		}
		z80_block(43);
		CHANNEL(channel)->pcm.volume_shape_loop_start = 0u;
		shape_cursor++;
		shape_position += 2u;
	}
	z80_block(73);
	CHANNEL(channel)->pcm.volume_shape_index = shape_position;
	active_word = *p_word;
	*p_word = bc_alt;
	bc_alt = active_word;
	active_position_word = (*p_voice_pitch & ~0xFFu) | shape_position;
	*p_voice_pitch = de_alt;
	de_alt = active_position_word;
	shape_cursor_at_level = shape_cursor;
	*p_shape_pointer = hl_alt;
	hl_alt = shape_cursor_at_level;
	*p_shape_index = (*p_shape_index & 0x7Fu) | 0x80u;
	CHANNEL(channel)->pcm.level = *p_shape_index;
	*p_shape_index &= 0x7Fu;
}

/* Waits out a PCM voice's pitch shape delay, then steps the pitch shape. */
void pcm_pitch_shape_step(uint16_t word, uint16_t channel, uint16_t *p_voice_pitch, uint16_t *p_field_pointer)
{
	uint8_t pitch_shape_delay_timer = 0;

	z80_block(33);
	if (CHANNEL(channel)->pcm.pitch_shape_delay_timer != 0u)
	{
		z80_block(28);
		pitch_shape_delay_timer = CHANNEL(channel)->pcm.pitch_shape_delay_timer;
		CHANNEL(channel)->pcm.pitch_shape_delay_timer = pitch_shape_delay_timer - 1u;
		if (pitch_shape_delay_timer != 1u)
		{
			z80_cycles(6);
			return;
		}
	}
	pcm_pitch_shape_tick(word, channel, p_voice_pitch, p_field_pointer);
}

/* Each time a PCM voice's pitch shape timer runs out, reloads it from the shape's period and reads the
   shape's next value. */
void pcm_pitch_shape_tick(uint16_t word, uint16_t channel, uint16_t *p_voice_pitch, uint16_t *p_field_pointer)
{
	uint8_t pitch_shape_period = 0, pitch_shape_position = 0;
	uint8_t pitch_shape_timer = 0;

	z80_block(28);
	pitch_shape_timer = CHANNEL(channel)->pcm.pitch_shape_timer;
	CHANNEL(channel)->pcm.pitch_shape_timer = pitch_shape_timer - 1u;
	if (pitch_shape_timer != 1u)
	{
		z80_cycles(6);
		return;
	}
	z80_block(65);
	bc_alt = word;
	de_alt = *p_voice_pitch;
	hl_alt = *p_field_pointer;
	pitch_shape_period = CHANNEL(channel)->pcm.pitch_shape_period;
	CHANNEL(channel)->pcm.pitch_shape_timer = pitch_shape_period;
	pitch_shape_position = CHANNEL(channel)->pcm.pitch_shape_index + 1u;
	pcm_pitch_shape_next(pitch_shape_period, channel, pitch_shape_position, p_voice_pitch, p_field_pointer);
}

/* Reads the next value of a PCM voice's pitch shape, from the pointer the voice keeps (+60). */
void pcm_pitch_shape_next(uint8_t shape_period, uint16_t channel, uint8_t pitch_shape_position, uint16_t *p_voice_pitch, uint16_t *p_shape_pointer)
{
	z80_block(38);
	*p_shape_pointer = CHANNEL(channel)->pcm.pitch_shape;
	pcm_pitch_shape_read(shape_period, channel, pitch_shape_position, p_voice_pitch, p_shape_pointer);
}

/* Reads a PCM voice's pitch shape from the index it is given, following the shape's loop (F0), period
   (F1-FE) and hold-on-last (FF) bytes, and keeps the signed value times the shape's depth as the voice's
   pitch shape offset. */
void pcm_pitch_shape_read(uint8_t shape_period, uint16_t channel, uint8_t pitch_shape_position, uint16_t *p_voice_pitch, uint16_t *p_shape_pointer)
{
	uint8_t a = 0, command_nibble_copy = 0, count = 0, e = 0, offset_high = 0, pitch_high_byte = 0, pitch_shape_loop_start = 0, shape_byte = 0, shape_byte_low = 0, shape_position = 0;
	uint16_t pitch_shape_offset = 0, shape_cursor = 0;
	uint8_t position_offset = 0, shape_pointer_low = 0, command_nibble = 0;
	uint16_t shape_step_word = 0, stored_offset = 0;

	z80_block(22);
	shape_position = pitch_shape_position;
	position_offset = pitch_shape_position;
	shape_pointer_low = (uint8_t)*p_shape_pointer;
	shape_cursor = (*p_shape_pointer & ~0xFFu) | (uint8_t)(position_offset + shape_pointer_low);
	if ((uint8_t)(position_offset + shape_pointer_low) < position_offset)
	{
		z80_block(4);
		shape_cursor = (shape_cursor & 0xFFu) | ((uint32_t)(uint8_t)((shape_cursor >> 8) + 1u) << 8);
	}
	for (;;)
	{
		z80_block(24);
		shape_byte = z80_read8(shape_cursor);
		if (shape_byte != 0x80u)
		{
			z80_block(17);
			if (shape_byte >= 0xF0u)
			{
				z80_block(17);
				command_nibble = shape_byte & 0xFu;
				a = command_nibble;
				if (command_nibble != 0u)
				{
					z80_block(17);
					if (a == 0xFu)
					{
						z80_block(20);
						shape_cursor--;
						shape_position--;
						continue;
					}
					z80_block(58);
					CHANNEL(channel)->pcm.pitch_shape_period = a;
					CHANNEL(channel)->pcm.pitch_shape_timer = a;
					shape_cursor++;
					shape_position++;
					continue;
				}
				z80_block(33);
				if (CHANNEL(channel)->pcm.pitch_shape_loop_start != 0u)
				{
					z80_block(30);
					shape_cursor++;
					if (0xFFu != z80_read8(shape_cursor))
					{
						z80_block(59);
						CHANNEL(channel)->pcm.pitch_shape_loop_count++;
						if (CHANNEL(channel)->pcm.pitch_shape_loop_count == z80_read8(shape_cursor))
						{
							z80_block(43);
							CHANNEL(channel)->pcm.pitch_shape_loop_start = 0u;
							shape_cursor++;
							shape_position += 2u;
							continue;
						}
					}
					z80_block(29);
					pitch_shape_loop_start = CHANNEL(channel)->pcm.pitch_shape_loop_start;
					pcm_pitch_shape_next(shape_period, channel, pitch_shape_loop_start, p_voice_pitch, p_shape_pointer);
					break;
				}
				z80_block(58);
				CHANNEL(channel)->pcm.pitch_shape_loop_count = 0u;
				shape_position++;
				shape_cursor++;
				CHANNEL(channel)->pcm.pitch_shape_loop_start = shape_position;
				continue;
			}
		}
		else
		{
			z80_block(27);
			shape_byte = z80_read8((uint16_t)(shape_cursor + 1u));
			shape_position++;
		}
		z80_block(52);
		offset_high = 0u;
		pitch_shape_offset = 0u;
		CHANNEL(channel)->pcm.pitch_shape_index = shape_position;
		if (shape_byte >> 7)
		{
			z80_block(19);
			shape_byte = 0u - (shape_byte & 0x7Fu);
			offset_high--;
		}
		z80_block(37);
		shape_byte_low = shape_byte;
		command_nibble_copy = CHANNEL(channel)->pcm.pitch_shape_depth;
		if (command_nibble_copy == 0u)
		{
			z80_block(4);
			command_nibble_copy++;
		}
		z80_block(4);
		count = command_nibble_copy;
		for (;;)
		{
			z80_block(19);
			pitch_shape_offset += ((uint32_t)offset_high << 8) | shape_byte_low;
			count--;
			if (count == 0u)
				break;
			z80_cycles(5);
		}
		z80_block(52);
		CHANNEL(channel)->pcm.pitch_shape_offset = pitch_shape_offset;
		bc_alt = ((uint32_t)count << 8) | (shape_period & 0xFFu);
		shape_step_word = ((uint32_t)offset_high << 8) | shape_byte_low;
		pitch_high_byte = (uint8_t)(de_alt >> 8);
		e = (uint8_t)de_alt;
		de_alt = shape_step_word;
		stored_offset = pitch_shape_offset;
		*p_shape_pointer = hl_alt;
		hl_alt = stored_offset;
		*p_voice_pitch = ((uint32_t)pitch_high_byte << 8) | e;
		break;
	}
}

/* Starts a PCM voice's glide (pcm_voice_update 4206, on a note while the glide is set): marks it active
   and takes its first step toward the target pitch. */
void pcm_glide_start(uint16_t channel, uint16_t *p_word, uint16_t *p_voice_pitch, uint16_t *p_field_pointer, uint8_t *p_glide_amount)
{
	z80_block(19);
	CHANNEL(channel)->pcm.glide_active = 1u;
	pcm_glide(channel, p_word, p_voice_pitch, p_field_pointer, p_glide_amount);
}

/* Takes one step of a PCM voice's glide: moves its glide pitch toward the target pitch by the fraction
   the glide rate gives of the distance between them (at least 1), and ends the glide when the two are
   equal. */
void pcm_glide(uint16_t channel, uint16_t *p_word, uint16_t *p_voice_pitch, uint16_t *p_field_pointer, uint8_t *p_glide_amount)
{
	uint32_t carry = 0, carry_alt = 0;
	uint8_t a = 0, restored_fraction_byte = 0, restored_word_low = 0;
	uint16_t count = 0, glide_step = 0, hl = 0, pitch_difference = 0, restored_word = 0, saved_hl_value = 0, scaled_difference_sum = 0;
	uint16_t stack = 0, saved_scaled_difference_sum = 0;
	uint8_t current_pitch_high = 0, target_pitch_low = 0, rate_bits_before_rotation = 0, step_check = 0, caller_word_low = 0, step_check_saved = 0;
	uint16_t caller_word = 0, callee_word = 0, current_pitch = 0, target_pitch = 0, larger_pitch = 0, counter_word = 0, step_value = 0, restored_field_pointer = 0;

	z80_block(25);
	if ((CHANNEL(channel)->pcm.glide_active & 1u) == 0u)
	{
		z80_cycles(6);
		return;
	}
	z80_block(96);
	stack = *p_voice_pitch;
	caller_word = *p_word;
	restored_word = bc_alt;
	bc_alt = caller_word;
	de_alt = *p_voice_pitch;
	hl_alt = *p_field_pointer;
	glide_step = stack;
	pitch_difference = CHANNEL(channel)->pcm.glide_pitch;
	stack = pitch_difference;
	a_alt = *p_glide_amount;
	*p_glide_amount = (uint8_t)(glide_step >> 8);
	current_pitch_high = pitch_difference >> 8;
	carry = *p_glide_amount < current_pitch_high;
	if (*p_glide_amount == current_pitch_high)
	{
		z80_block(18);
		*p_glide_amount = (uint8_t)glide_step;
		carry = *p_glide_amount < (uint8_t)pitch_difference;
		if (*p_glide_amount == (uint8_t)pitch_difference)
		{
			z80_block(47);
			CHANNEL(channel)->pcm.glide_active &= ~1u;
			callee_word = restored_word;
			*p_word = bc_alt;
			bc_alt = callee_word;
			current_pitch = stack;
			*p_voice_pitch = de_alt;
			de_alt = current_pitch;
			target_pitch = glide_step;
			*p_field_pointer = hl_alt;
			hl_alt = target_pitch;
			return;
		}
		z80_block(10);
		if (*p_glide_amount < (uint8_t)pitch_difference)
		{
			z80_block(4);
			larger_pitch = pitch_difference;
			pitch_difference = glide_step;
			glide_step = larger_pitch;
		}
	}
	else
	{
		z80_block(10);
		if (*p_glide_amount < pitch_difference >> 8)
		{
			z80_block(4);
			larger_pitch = pitch_difference;
			pitch_difference = glide_step;
			glide_step = larger_pitch;
		}
		else
			z80_block(10);
	}
	z80_block(44);
	target_pitch_low = *p_glide_amount;
	restored_fraction_byte = a_alt;
	a_alt = target_pitch_low;
	carry_alt = carry;
	pitch_difference = glide_step - pitch_difference;
	scaled_difference_sum = 0u;
	count = (restored_word & 0xFFu) | 0x800u;
	for (;;)
	{
		z80_block(30);
		carry = (pitch_difference >> 8) & 1u;
		pitch_difference = (pitch_difference & 0xFFu) | ((uint32_t)(uint8_t)((int8_t)(pitch_difference >> 8) >> 1) << 8);
		pitch_difference = (pitch_difference & ~0xFFu) | (uint8_t)(((uint8_t)pitch_difference >> 1) | (carry << 7));
		rate_bits_before_rotation = restored_fraction_byte;
		restored_fraction_byte = ((uint32_t)rate_bits_before_rotation << 1) | (rate_bits_before_rotation >> 7);
		if (rate_bits_before_rotation >> 7)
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
	step_check = scaled_difference_sum | (scaled_difference_sum >> 8);
	a = step_check;
	if (step_check == 0u)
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
	counter_word = count;
	restored_word_low = (uint8_t)bc_alt;
	bc_alt = counter_word;
	de_alt = pitch_difference;
	step_value = scaled_difference_sum;
	hl = hl_alt;
	hl_alt = step_value;
	caller_word_low = restored_word_low;
	saved_hl_value = saved_scaled_difference_sum;
	restored_field_pointer = hl;
	*p_voice_pitch = stack + saved_hl_value;
	*p_field_pointer = restored_field_pointer;
	step_check_saved = a_alt;
	*p_glide_amount = caller_word_low;
	a_alt = step_check_saved;
	*p_word = (saved_hl_value & ~0xFFu) | *p_glide_amount;
	(*p_glide_amount)++;
}

/* Each time a PCM voice's pan shape timer runs out, reloads it from the shape's period and reads the
   shape's next value. */
void pcm_pan_shape_step(uint16_t channel, uint16_t *p_held_word, uint16_t *p_held_pointer, uint16_t *p_held_cursor, uint8_t *p_pan)
{
	uint8_t pan_shape_timer = 0;
	uint16_t parked_pointer = 0;

	z80_block(35);
	*p_pan &= 0x7Fu;
	pan_shape_timer = CHANNEL(channel)->pcm.pan_shape_timer;
	CHANNEL(channel)->pcm.pan_shape_timer = pan_shape_timer - 1u;
	if (pan_shape_timer != 1u)
	{
		z80_cycles(6);
		return;
	}
	z80_block(65);
	bc_alt = *p_held_word;
	parked_pointer = *p_held_pointer;
	*p_held_pointer = de_alt;
	de_alt = parked_pointer;
	hl_alt = *p_held_cursor;
	CHANNEL(channel)->pcm.pan_shape_timer = CHANNEL(channel)->pcm.pan_shape_period;
	*p_pan = CHANNEL(channel)->pcm.pan_shape_index + 1u;
	pcm_pan_shape_next(channel, p_held_word, p_held_pointer, p_held_cursor, p_pan);
}

/* Reads the next value of a PCM voice's pan shape, from the pointer the voice keeps (+62). */
void pcm_pan_shape_next(uint16_t channel, uint16_t *p_held_word, uint16_t *p_held_pointer, uint16_t *p_held_cursor, uint8_t *p_shape_index)
{
	z80_block(38);
	*p_held_cursor = CHANNEL(channel)->pcm.pan_shape;
	pcm_pan_shape_read(channel, p_held_word, p_held_pointer, p_held_cursor, p_shape_index);
}

/* Reads a PCM voice's pan shape from the index it is given, following the shape's loop (F0), period
   (F1-FE) and hold-on-last (FF) bytes: a value's low four bits are the pan (kept with bit 7 set), its
   high four bits how many periods the step lasts (0 is 1). */
void pcm_pan_shape_read(uint16_t channel, uint16_t *p_held_word, uint16_t *p_held_pointer, uint16_t *p_shape_pointer, uint8_t *p_start_index)
{
	uint8_t count = 0, count_nibble_rotated = 0, event_byte = 0, pan_shape_timer = 0, pan_shape_timer_2 = 0, restored_word_high = 0, restored_word_low = 0, shape_index = 0;
	uint16_t event_pointer = 0;
	uint8_t index_to_add = 0, pointer_low_byte = 0, count_nibble = 0;
	uint16_t parked_count_and_timer = 0, parked_pointer_and_index = 0, parked_event_pointer = 0;

	z80_block(22);
	shape_index = *p_start_index;
	index_to_add = *p_start_index;
	pointer_low_byte = (uint8_t)*p_shape_pointer;
	event_pointer = (*p_shape_pointer & ~0xFFu) | (uint8_t)(index_to_add + pointer_low_byte);
	if ((uint8_t)(index_to_add + pointer_low_byte) < index_to_add)
	{
		z80_block(4);
		event_pointer = (event_pointer & 0xFFu) | ((uint32_t)(uint8_t)((event_pointer >> 8) + 1u) << 8);
	}
	for (;;)
	{
		z80_block(24);
		event_byte = z80_read8(event_pointer);
		if (event_byte == 0xF0u)
		{
			z80_block(33);
			if (CHANNEL(channel)->pcm.pan_shape_loop_start != 0u)
			{
				z80_block(65);
				event_pointer++;
				CHANNEL(channel)->pcm.pan_shape_loop_count++;
				if (CHANNEL(channel)->pcm.pan_shape_loop_count != z80_read8(event_pointer))
				{
					z80_block(29);
					*p_start_index = CHANNEL(channel)->pcm.pan_shape_loop_start;
					pcm_pan_shape_next(channel, p_held_word, p_held_pointer, p_shape_pointer, p_start_index);
					return;
				}
				z80_block(24);
				event_pointer++;
				shape_index += 2u;
				continue;
			}
			z80_block(58);
			CHANNEL(channel)->pcm.pan_shape_loop_count = 0u;
			shape_index++;
			event_pointer++;
			CHANNEL(channel)->pcm.pan_shape_loop_start = shape_index;
			continue;
		}
		z80_block(10);
		if (event_byte < 0xF0u)
			break;
		z80_block(24);
		event_byte &= 0xFu;
		if (event_byte == 0xFu)
		{
			z80_block(20);
			shape_index--;
			event_pointer--;
			continue;
		}
		z80_block(58);
		CHANNEL(channel)->pcm.pan_shape_timer = event_byte;
		CHANNEL(channel)->pcm.pan_shape_period = event_byte;
		shape_index++;
		event_pointer++;
	}
	z80_block(52);
	CHANNEL(channel)->pcm.pan_shape_index = shape_index;
	count_nibble = event_byte & ~0xFu;
	count_nibble_rotated = (count_nibble >> 1) | ((uint32_t)count_nibble << 7);
	count_nibble_rotated = (count_nibble_rotated >> 1) | ((uint32_t)count_nibble_rotated << 7);
	count_nibble_rotated = (count_nibble_rotated >> 1) | ((uint32_t)count_nibble_rotated << 7);
	count_nibble_rotated = (count_nibble_rotated >> 1) | ((uint32_t)count_nibble_rotated << 7);
	if (count_nibble == 0u)
	{
		z80_block(4);
		count_nibble_rotated++;
	}
	z80_block(27);
	count = count_nibble_rotated;
	pan_shape_timer = 0u;
	pan_shape_timer_2 = CHANNEL(channel)->pcm.pan_shape_timer;
	for (;;)
	{
		z80_block(12);
		pan_shape_timer += pan_shape_timer_2;
		count--;
		if (count == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(80);
	CHANNEL(channel)->pcm.pan_shape_timer = pan_shape_timer;
	*p_start_index = (z80_read8(event_pointer) & 0xFu) | 0x80u;
	CHANNEL(channel)->pcm.pan = *p_start_index;
	*p_start_index &= 0xFu;
	parked_count_and_timer = ((uint32_t)count << 8) | pan_shape_timer_2;
	restored_word_high = (uint8_t)(bc_alt >> 8);
	restored_word_low = (uint8_t)bc_alt;
	bc_alt = parked_count_and_timer;
	parked_pointer_and_index = (*p_held_pointer & ~0xFFu) | shape_index;
	*p_held_pointer = de_alt;
	de_alt = parked_pointer_and_index;
	parked_event_pointer = event_pointer;
	*p_shape_pointer = hl_alt;
	hl_alt = parked_event_pointer;
	*p_held_word = ((uint32_t)restored_word_high << 8) | restored_word_low;
}

/* Writes a PCM voice's pan (0-7; 4, the middle, while the flag commands FB and FA set and clear at F68E
   is clear) into the K053260's pan register of the voice's pair (FA2C or FA2D), in the low or the high
   three bits by the voice's number, and into the program's copy of it (F689/F68A). */
void pcm_write_pan(uint16_t held_word, uint8_t pan, uint16_t *p_held_pointer, uint16_t *p_held_cursor)
{
	uint8_t a = 0, pair_pan_value = 0, pan_bits = 0, pan_bits_rotated = 0, pan_bits_shifted = 0, voice_number = 0;
	uint16_t pan_copy_pointer = 0, pan_register_port = 0;
	uint16_t odd_voice_pan_copy_pointer = 0, odd_voice_pan_register_port = 0, even_voice_pan_copy_pointer = 0, even_voice_pan_register_port = 0;

	z80_block(32);
	bc_alt = held_word;
	de_alt = *p_held_pointer;
	hl_alt = *p_held_cursor;
	pan_bits = pan;
	if (stereo_panning_enabled != 0u)
		z80_cycles(5);
	else
	{
		z80_block(7);
		pan_bits = 4u;
	}
	z80_block(59);
	pair_pan_value = current_channel_index;
	voice_number = pair_pan_value;
	pan_register_port = 0xFA2Cu;
	pan_copy_pointer = 0xF689u;
	if ((pair_pan_value & 2u) >> 1 == 0u)
		z80_cycles(5);
	else
	{
		z80_block(20);
		pan_register_port = 0xFA2Du;
		pan_copy_pointer = 0xF68Au;
	}
	z80_block(18);
	if ((voice_number & 1u) != 0u)
	{
		z80_block(66);
		a = ((uint32_t)pan_bits << 1) | (pan_bits >> 7);
		a = ((uint32_t)a << 1) | (a >> 7);
		pan_bits_shifted = ((uint32_t)a << 1) | (a >> 7);
		a = (z80_read8(pan_copy_pointer) & 7u) | pan_bits_shifted;
		z80_write8(pan_copy_pointer, a);
		z80_write8(pan_register_port, a);
		bc_alt = ((uint32_t)voice_number << 8) | pan_bits_shifted;
		odd_voice_pan_copy_pointer = pan_copy_pointer;
		*p_held_pointer = de_alt;
		de_alt = odd_voice_pan_copy_pointer;
		odd_voice_pan_register_port = pan_register_port;
		*p_held_cursor = hl_alt;
		hl_alt = odd_voice_pan_register_port;
		return;
	}
	z80_block(46);
	pan_bits_rotated = (z80_read8(pan_copy_pointer) & 0x38u) | pan_bits;
	z80_write8(pan_copy_pointer, pan_bits_rotated);
	z80_write8(pan_register_port, pan_bits_rotated);
	bc_alt = ((uint32_t)voice_number << 8) | pan_bits;
	even_voice_pan_copy_pointer = pan_copy_pointer;
	*p_held_pointer = de_alt;
	de_alt = even_voice_pan_copy_pointer;
	even_voice_pan_register_port = pan_register_port;
	*p_held_cursor = hl_alt;
	hl_alt = even_voice_pan_register_port;
}

/* Loads the PCM sample the argument picks from the sample table into a K053260 voice's record: its
   flags, length, start, bank, volume, hold, release and pan, plus the volume and pan shapes the sample
   points at, and sets the voices' keys from its reverse and KADPCM bits. */
void pcm_load_sample(uint16_t channel, uint16_t *p_held_word, uint16_t *p_track_pointer)
{
	uint8_t a = 0, b = 0, bank = 0, c = 0, hold = 0, key_mask = 0, length_high = 0, length_low = 0, level = 0, pan = 0, release_period = 0, sample_index_high = 0, voice_mask_high_bits = 0;
	uint16_t de = 0, hl = 0, length = 0, loop_length = 0, sample_cursor = 0, sample_field_pointer = 0, sample_start_pointer = 0, start = 0;
	uint8_t saved_length_high = 0, saved_length_low = 0;
	uint8_t parked_level = 0, volume_shape_offset = 0, release_nibble = 0;
	uint16_t length_before_swap = 0, start_before_swap = 0, plain_start_before_swap = 0, parked_hold_word = 0, parked_field_pointer = 0, saved_track_pointer = 0, pan_shape_word = 0, reparked_field_pointer = 0;

	sample_index_high = (uint8_t)(*p_held_word >> 8);
	z80_block(146);
	(*p_track_pointer)++;
	key_mask = z80_read8(*p_track_pointer);
	c = ((uint32_t)key_mask << 1) | (key_mask >> 7);
	sample_cursor = pcm_sample_pointers_ADDRESS + (((uint32_t)sample_index_high << 8) | c);
	length_low = TABLE8(pcm_sample_pointers, (uint16_t)(((uint32_t)sample_index_high << 8) | c));
	sample_cursor++;
	length_high = SOUND_ROM8(sample_cursor);
	saved_length_high = length_high;
	saved_length_low = length_low;
	bc_alt = ((uint32_t)length_high << 8) | length_low;
	de_alt = *p_track_pointer;
	hl_alt = sample_cursor;
	hl = ((uint32_t)saved_length_high << 8) | saved_length_low;
	c = voice_key_and_reverse_copy;
	voice_mask_high_bits = current_voice_mask & ~0xFu;
	if (((z80_read8(hl) >> 3) & 1u) == 0u)
	{
		z80_block(12);
		voice_mask_high_bits = ~voice_mask_high_bits & c;
		c = voice_mask_high_bits;
	}
	z80_block(76);
	voice_key_and_reverse_copy = voice_mask_high_bits | c;
	c = voice_loop_and_adpcm_copy;
	a = current_voice_mask & ~0xFu;
	if (((z80_read8(hl) >> 4) & 1u) == 0u)
	{
		z80_block(12);
		a = ~a & c;
		c = a;
	}
	z80_block(76);
	c |= a;
	CHANNEL(channel)->pcm.sample_flags = z80_read8(hl);
	a = current_voice_mask & 0xFu;
	if ((z80_read8(hl) & 1u) == 0u)
	{
		z80_block(12);
		a = ~a & c;
		c = a;
	}
	z80_block(67);
	a |= c;
	voice_loop_and_adpcm_copy = a;
	z80_write8(PCM_FA2A, a);
	a = z80_read8(hl);
	hl++;
	if ((a & 3u) == 2u)
	{
		z80_block(298);
		c = z80_read8(hl);
		hl++;
		b = z80_read8(hl);
		hl++;
		length = z80_read8(hl);
		hl++;
		length |= (uint32_t)z80_read8(hl) << 8;
		CHANNEL(channel)->pcm.length = length;
		length_before_swap = length;
		de = hl;
		loop_length = length_before_swap - (((uint32_t)b << 8) | c);
		CHANNEL(channel)->pcm.loop_length = loop_length;
		hl = de + 1u;
		start = z80_read8(hl);
		hl++;
		start |= (uint32_t)z80_read8(hl) << 8;
		hl++;
		bank = z80_read8(hl);
		CHANNEL(channel)->pcm.start = start;
		CHANNEL(channel)->pcm.bank = bank;
		start_before_swap = start;
		sample_start_pointer = hl;
		hl = start_before_swap + (((uint32_t)b << 8) | c);
		CHANNEL(channel)->pcm.loop_start = hl;
	}
	else
	{
		z80_block(150);
		c = z80_read8(hl);
		AS8(CHANNEL(channel)->pcm.length) = c;
		hl++;
		b = z80_read8(hl);
		AT8(CHANNEL(channel)->pcm.length, 1) = b;
		hl++;
		sample_field_pointer = z80_read8(hl);
		hl++;
		sample_field_pointer |= (uint32_t)z80_read8(hl) << 8;
		hl++;
		CHANNEL(channel)->pcm.bank = z80_read8(hl);
		plain_start_before_swap = sample_field_pointer;
		sample_start_pointer = hl;
		hl = plain_start_before_swap;
		if ((CHANNEL(channel)->pcm.sample_flags >> 3) & 1u)
		{
			z80_block(11);
			hl += ((uint32_t)b << 8) | c;
		}
		z80_block(48);
		CHANNEL(channel)->pcm.start = hl;
	}
	z80_block(31);
	sample_start_pointer++;
	level = z80_read8(sample_start_pointer);
	if (level >> 7)
	{
		z80_block(85);
		parked_level = level;
		a = a_alt & 0x7Fu;
		b = 0u;
		hl = pcm_shapes_5e_ADDRESS + c;
		CHANNEL(channel)->pcm.volume_shape = hl;
		volume_shape_offset = ((uint32_t)a << 1) | (a >> 7);
		level = parked_level;
		a_alt = volume_shape_offset;
	}
	z80_block(82);
	CHANNEL(channel)->pcm.level = level;
	sample_start_pointer++;
	hold = z80_read8(sample_start_pointer);
	sample_start_pointer++;
	release_nibble = z80_read8(sample_start_pointer) & ~0xFu;
	release_period = (release_nibble >> 1) | ((uint32_t)release_nibble << 7);
	release_period = (release_period >> 1) | ((uint32_t)release_period << 7);
	release_period = (release_period >> 1) | ((uint32_t)release_period << 7);
	release_period = (release_period >> 1) | ((uint32_t)release_period << 7);
	if (release_nibble == 0u)
	{
		z80_block(4);
		hold = release_period;
	}
	z80_block(107);
	CHANNEL(channel)->pcm.hold = hold;
	CHANNEL(channel)->pcm.release_period = release_period;
	CHANNEL(channel)->pcm.release_step = z80_read8(sample_start_pointer) & 0xFu;
	sample_start_pointer++;
	pan = CHANNEL(channel)->track_pan;
	if (pan != 0u)
		z80_cycles(5);
	else
	{
		z80_block(26);
		pan = z80_read8(sample_start_pointer);
		CHANNEL(channel)->pcm.pan = pan;
	}
	z80_block(17);
	parked_hold_word = ((uint32_t)b << 8) | hold;
	b = (uint8_t)(bc_alt >> 8);
	c = (uint8_t)bc_alt;
	bc_alt = parked_hold_word;
	parked_field_pointer = sample_start_pointer;
	*p_track_pointer = de_alt;
	de_alt = parked_field_pointer;
	hl_alt = hl;
	if (pan >> 7 == 0u)
	{
		z80_cycles(6);
		*p_held_word = ((uint32_t)b << 8) | c;
		return;
	}
	z80_block(119);
	bc_alt = ((uint32_t)b << 8) | c;
	saved_track_pointer = *p_track_pointer;
	pan &= 0x7Fu;
	c = ((uint32_t)pan << 1) | (pan >> 7);
	hl = pcm_shapes_62_ADDRESS + c;
	c = TABLE8(pcm_shapes_62, c);
	hl++;
	b = SOUND_ROM8(hl);
	CHANNEL(channel)->pcm.pan_shape = ((uint32_t)b << 8) | c;
	pan_shape_word = ((uint32_t)b << 8) | c;
	b = (uint8_t)(bc_alt >> 8);
	c = (uint8_t)bc_alt;
	bc_alt = pan_shape_word;
	reparked_field_pointer = de_alt;
	*p_track_pointer = saved_track_pointer;
	de_alt = reparked_field_pointer;
	hl_alt = hl;
	*p_held_word = ((uint32_t)b << 8) | c;
}

/* Works out a PCM voice's volume: adds up its attenuations (volume, dynamic, F697 twice, the sweep, +2C,
   the release level and the word at F691), caps the sum at 7F and takes it from the level it was given,
   giving 0 when less than 4 is left. */
void pcm_sound_volume(uint16_t channel, uint16_t *p_held_word, uint16_t *p_held_pointer, uint16_t *p_held_cursor, uint8_t *p_incoming_volume)
{
	uint8_t restored_volume = 0, voice_volume = 0;
	uint16_t modulation_sum = 0, random_word = 0, release_level = 0, unused_attenuation = 0;
	uint8_t overflow_bits = 0, parked_modulation_byte = 0, unmodulated_volume = 0;
	uint16_t parked_random_word = 0, parked_release_level = 0, parked_modulation_sum = 0;

	z80_block(291);
	bc_alt = *p_held_word;
	de_alt = *p_held_pointer;
	hl_alt = *p_held_cursor;
	a_alt = *p_incoming_volume;
	unused_attenuation = CHANNEL(channel)->pcm_sound.unused_attenuation;
	modulation_sum = (uint8_t)(CHANNEL(channel)->pcm_sound.volume + CHANNEL(channel)->pcm_sound.dynamic) + (uint8_t)((uint32_t)fade_step_count << 1) + CHANNEL(channel)->pcm_sound.sweep_volume + unused_attenuation;
	release_level = CHANNEL(channel)->pcm_sound.release_level;
	random_word = (pcm_volume_offset_low | ((uint32_t)pcm_volume_offset_high << 8u));
	modulation_sum = modulation_sum + release_level + random_word;
	overflow_bits = (modulation_sum & 0x80u) | (modulation_sum >> 8);
	voice_volume = overflow_bits;
	if (overflow_bits != 0u)
	{
		z80_block(18);
		if ((modulation_sum >> 8) >> 7 == 0u)
		{
			z80_block(11);
			voice_volume = 0x7Fu;
			modulation_sum = (modulation_sum & ~0xFFu) | 0x7Fu;
		}
	}
	z80_block(18);
	parked_modulation_byte = voice_volume;
	restored_volume = a_alt;
	a_alt = parked_modulation_byte;
	unmodulated_volume = restored_volume;
	*p_incoming_volume = unmodulated_volume - modulation_sum;
	if (unmodulated_volume < (uint8_t)modulation_sum)
	{
		z80_block(4);
		*p_incoming_volume = 0u;
	}
	else
	{
		z80_block(17);
		if (*p_incoming_volume < 4u)
		{
			z80_block(4);
			*p_incoming_volume = 0u;
		}
	}
	z80_block(14);
	parked_random_word = random_word;
	*p_held_word = bc_alt;
	bc_alt = parked_random_word;
	parked_release_level = release_level;
	*p_held_pointer = de_alt;
	de_alt = parked_release_level;
	parked_modulation_sum = modulation_sum;
	*p_held_cursor = hl_alt;
	hl_alt = parked_modulation_sum;
}

/* Runs the PCM sound player's record when it holds a sound, and does nothing when it is free. */
void pcm_sound_run(uint16_t held_pointer, uint16_t channel, uint16_t channel_record, uint16_t pcm_voice_registers)
{
	z80_block(16);
	if (CHANNEL(channel - 0x1u)->sound == 0u)
	{
		z80_cycles(6);
		return;
	}
	z80_block(6);
	channel++;
	pcm_sound_play(held_pointer, channel, channel_record, pcm_voice_registers);
}

/* Plays the PCM sound player's record for one pass: the first time, keys its voice off (FA28), marks the
   record as started (flags bit 4) and starts the sound its record describes (pcm_sound_start); after
   that, runs it (pcm_sound_update). */
uint16_t pcm_sound_play(uint16_t held_pointer, uint16_t channel, uint16_t channel_record, uint16_t pcm_voice_registers)
{
	uint8_t voice_keys = 0;
	uint16_t record = 0;

	z80_block(22);
	if (((CHANNEL(channel - 0x2u)->flags >> 4) & 1u) != 0u)
		return pcm_sound_update(held_pointer, channel, channel_record, pcm_voice_registers);
	z80_block(134);
	CHANNEL(channel - 0x2u)->flags |= 0x10u;
	voice_keys = voice_key_and_reverse_copy & ~(current_voice_mask & 0xFu);
	voice_key_and_reverse_copy = voice_keys;
	z80_write8(PCM_FA28, voice_keys);
	channel += 4u;
	record = CHANNEL(channel - 0x6u)->pcm_sound.record;
	return pcm_sound_start(record, channel_record, pcm_voice_registers);
}

/* Starts the PCM sound a fourteen-byte record describes on one of the K053260's four voices, taking its
   pitch and pitch shape, sample flags, length, start and bank, volume and volume shape, hold, release
   and pan, keying the voice on and clearing its release level. */
uint16_t pcm_sound_start(uint16_t sound_record_pointer, uint16_t channel, uint16_t pcm_voice_registers)
{
	uint8_t a = 0, b = 0, c = 0, count = 0, key_copy_low = 0, length_high = 0, length_low = 0, length_upper_byte = 0, pan = 0, pitch_shape_number = 0, sample_flags = 0, voice_volume = 0;
	uint16_t bc = 0, de = 0, held_cursor = 0, held_word = 0, hl = 0, length_word = 0, loop_length = 0, loop_start = 0, note_pitch = 0, sound_cursor = 0, sound_field_cursor = 0, sound_field_pointer = 0, volume_shape_held_pair = 0;
	uint8_t saved_b = 0;
	uint16_t saved_de = 0, saved_de_2 = 0;
	uint8_t kadpcm_bits = 0;
	uint16_t pitch_before_swap = 0, start_before_swap = 0, loop_end_before_swap = 0, loop_base_before_swap = 0;

	z80_block(114);
	note_pitch = z80_read8(sound_record_pointer);
	sound_record_pointer++;
	note_pitch |= (uint32_t)z80_read8(sound_record_pointer) << 8;
	CHANNEL(channel)->pcm_sound.note_pitch = note_pitch;
	sound_record_pointer++;
	length_high = 0u;
	length_low = 0u;
	pitch_shape_number = z80_read8(sound_record_pointer);
	CHANNEL(channel)->pcm_sound.pitch_shape_number = pitch_shape_number;
	if (pitch_shape_number != 0u)
	{
		z80_cycles(7);
		length_word = ((uint32_t)length_high << 8) | length_low;
		pcm_sound_set_pitch_shape(channel, pitch_shape_number, &length_word, &note_pitch, &sound_record_pointer);
		length_high = (uint8_t)(length_word >> 8);
		length_low = (uint8_t)length_word;
	}
	z80_block(122);
	pitch_before_swap = note_pitch;
	sound_field_pointer = sound_record_pointer;
	sound_cursor = pitch_before_swap + (((uint32_t)length_high << 8) | length_low);
	z80_write16(pcm_voice_registers, sound_cursor);
	sound_field_cursor = sound_field_pointer + 1u;
	key_copy_low = voice_key_and_reverse_copy;
	voice_volume = current_voice_mask & ~0xFu;
	if (((z80_read8(sound_field_cursor) >> 3) & 1u) == 0u)
	{
		z80_block(12);
		voice_volume = ~voice_volume & key_copy_low;
		key_copy_low = voice_volume;
	}
	z80_block(76);
	voice_key_and_reverse_copy = voice_volume | key_copy_low;
	c = voice_loop_and_adpcm_copy;
	a = current_voice_mask & ~0xFu;
	if (((z80_read8(sound_field_cursor) >> 4) & 1u) == 0u)
	{
		z80_block(12);
		a = ~a & c;
		c = a;
	}
	z80_block(86);
	a |= c;
	voice_loop_and_adpcm_copy = a;
	z80_write8(PCM_FA2A, a);
	sample_flags = z80_read8(sound_field_cursor);
	CHANNEL(channel)->pcm_sound.sample_flags = sample_flags;
	sound_field_cursor++;
	if ((sample_flags & 3u) < 2u)
	{
		z80_block(63);
		c = z80_read8(sound_field_cursor);
		sound_field_cursor++;
		b = z80_read8(sound_field_cursor);
		sound_field_cursor++;
		de = z80_read8(sound_field_cursor);
		sound_field_cursor++;
		de |= (uint32_t)z80_read8(sound_field_cursor) << 8;
		sound_field_cursor++;
		a = z80_read8(sound_field_cursor);
		start_before_swap = de;
		de = sound_field_cursor;
		held_cursor = start_before_swap;
	}
	else
	{
		z80_block(255);
		c = z80_read8(sound_field_cursor);
		sound_field_cursor++;
		length_upper_byte = z80_read8(sound_field_cursor);
		sound_field_cursor++;
		de = z80_read8(sound_field_cursor);
		sound_field_cursor++;
		de |= (uint32_t)z80_read8(sound_field_cursor) << 8;
		saved_de = de;
		loop_end_before_swap = de;
		de = sound_field_cursor;
		loop_length = loop_end_before_swap - (((uint32_t)length_upper_byte << 8) | c);
		CHANNEL(channel)->pcm_sound.loop_length = loop_length;
		hl = de + 1u;
		de = z80_read8(hl);
		hl++;
		de |= (uint32_t)z80_read8(hl) << 8;
		hl++;
		a = z80_read8(hl);
		saved_de_2 = de;
		loop_base_before_swap = de;
		de = hl;
		loop_start = loop_base_before_swap + (((uint32_t)length_upper_byte << 8) | c);
		CHANNEL(channel)->pcm_sound.loop_start = loop_start;
		held_cursor = saved_de_2;
		b = (uint8_t)(saved_de >> 8);
		c = (uint8_t)saved_de;
	}
	z80_block(164);
	z80_write8((uint16_t)(pcm_voice_registers + 2u), c);
	z80_write8((uint16_t)(pcm_voice_registers + 3u), b);
	z80_write16((uint16_t)(pcm_voice_registers + 4u), held_cursor);
	z80_write8((uint16_t)(pcm_voice_registers + 6u), a);
	CHANNEL(channel)->pcm_sound.release_level = 0u;
	de++;
	a = z80_read8(de);
	CHANNEL(channel)->pcm_sound.level = a;
	if (a >> 7 != 0u)
	{
		z80_cycles(7);
		volume_shape_held_pair = ((uint32_t)b << 8) | c;
		pcm_sound_set_volume_shape(channel, &volume_shape_held_pair, &de, &held_cursor, &a);
		b = (uint8_t)(volume_shape_held_pair >> 8);
		c = (uint8_t)volume_shape_held_pair;
	}
	z80_block(30);
	if (((CHANNEL(channel)->flags >> 1) & 1u) != 0u)
	{
		z80_cycles(7);
		bc = ((uint32_t)b << 8) | c;
		pcm_sound_volume(channel, &bc, &de, &held_cursor, &a);
		b = (uint8_t)(bc >> 8);
		c = (uint8_t)bc;
	}
	z80_block(226);
	z80_write8((uint16_t)(pcm_voice_registers + 7u), a);
	de++;
	AS8(CHANNEL(channel)->pcm_sound.hold_ticks) = z80_read8(de);
	de++;
	AT8(CHANNEL(channel)->pcm_sound.hold_ticks, 1) = z80_read8(de);
	de++;
	a = z80_read8(de) & ~0xFu;
	a = (a >> 1) | ((uint32_t)a << 7);
	a = (a >> 1) | ((uint32_t)a << 7);
	a = (a >> 1) | ((uint32_t)a << 7);
	CHANNEL(channel)->pcm_sound.release_timer = 1u;
	CHANNEL(channel)->pcm_sound.release_period = (a >> 1) | ((uint32_t)a << 7);
	CHANNEL(channel)->pcm_sound.release_step = z80_read8(de) & 0xFu;
	de++;
	pan = CHANNEL(channel)->track_pan;
	if (pan != 0u)
		z80_cycles(5);
	else
	{
		z80_block(26);
		pan = z80_read8(de);
		CHANNEL(channel)->pcm_sound.pan = pan;
	}
	z80_block(18);
	if (pan >> 7 != 0u)
	{
		z80_cycles(7);
		bc = ((uint32_t)b << 8) | c;
		pcm_sound_set_pan_shape(channel, &bc, &de, &held_cursor, &pan);
		b = (uint8_t)(bc >> 8);
		c = (uint8_t)bc;
	}
	z80_block(17);
	held_word = ((uint32_t)b << 8) | c;
	pcm_write_pan(held_word, pan, &de, &held_cursor);
	z80_block(83);
	a = current_voice_mask & 0xFu;
	c = a;
	a = voice_key_and_reverse_copy & ~a;
	z80_write8(PCM_FA28, a);
	a |= c;
	voice_key_and_reverse_copy = a;
	b = a;
	for (;;)
	{
		z80_block(31);
		if ((z80_read8(PCM_FA29) & 0xFu & c) == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(52);
	kadpcm_bits = current_voice_mask & ~0xFu & voice_loop_and_adpcm_copy;
	a = b;
	if (kadpcm_bits == 0u)
	{
		z80_block(23);
		z80_write8(PCM_FA28, a);
		return de;
	}
	z80_cycles(5);
	z80_block(68);
	nmi_arm_request = 0xFFu;
	nmi_arm_request = 0u;
	saved_b = b;
	count = 0xAu;
	for (;;)
	{
		z80_block(24);
		count--;
		if (count == 0u)
			break;
		z80_cycles(5);
	}
	z80_block(37);
	z80_write8(PCM_FA28, saved_b);
	return de;
}

/* Runs one tick of a PCM sound on its K053260 voice: counts the hold down, steps the release's
   attenuation and the volume, pitch and pan shapes, and writes the sound's pitch, length, start and
   volume to the voice, silencing it once its volume has run out. */
uint16_t pcm_sound_update(uint16_t held_pointer, uint16_t channel, uint16_t channel_2, uint16_t pcm_voice_registers)
{
	uint8_t a = 0, hold_ticks_high = 0, hold_ticks_low = 0, pan = 0, priority = 0, priority_2 = 0, release_level = 0, release_level_step = 0, release_volume_remaining = 0, voice_volume = 0;
	uint16_t bc = 0, held_word = 0, hold_ticks_pair = 0, hold_ticks_word = 0, returned_pointer = 0;
	uint8_t priority_3 = 0, release_timer = 0, volume_before_release = 0;
	uint16_t hold_ticks_left = 0;

	z80_block(113);
	channel++;
	priority = CHANNEL(channel - 0x3u)->pcm_sound.priority_step;
	hold_ticks_left = CHANNEL(channel_2)->pcm_sound.hold_ticks - 1u;
	hold_ticks_high = (uint8_t)(hold_ticks_left >> 8);
	hold_ticks_low = (uint8_t)hold_ticks_left;
	CHANNEL(channel_2)->pcm_sound.hold_ticks = ((uint32_t)hold_ticks_high << 8) | hold_ticks_low;
	if ((hold_ticks_high | hold_ticks_low) == 0u)
	{
		z80_block(56);
		AS8(CHANNEL(channel_2)->pcm_sound.hold_ticks)++;
		priority_3 = CHANNEL(channel_2)->priority;
		priority_2 = priority_3 - priority;
		if (priority <= priority_3)
		{
			z80_block(19);
			CHANNEL(channel_2)->priority = priority_2;
		}
		z80_block(33);
		release_timer = CHANNEL(channel_2)->pcm_sound.release_timer;
		CHANNEL(channel_2)->pcm_sound.release_timer = release_timer - 1u;
		if (release_timer == 1u)
		{
			z80_block(93);
			CHANNEL(channel_2)->pcm_sound.release_timer = CHANNEL(channel_2)->pcm_sound.release_period;
			release_level = CHANNEL(channel_2)->pcm_sound.release_level + CHANNEL(channel_2)->pcm_sound.release_step;
			if (release_level >= 0x80u)
			{
				z80_block(7);
				release_level = 0x7Fu;
			}
			z80_block(19);
			CHANNEL(channel_2)->pcm_sound.release_level = release_level;
		}
	}
	z80_block(37);
	voice_volume = CHANNEL(channel_2)->pcm_sound.level;
	if (voice_volume >> 7 != 0u)
	{
		z80_cycles(7);
		hold_ticks_word = ((uint32_t)hold_ticks_high << 8) | hold_ticks_low;
		held_pointer = (held_pointer & 0xFFu) | ((uint32_t)priority << 8);
		pcm_volume_shape_step(channel_2, &hold_ticks_word, &held_pointer, &channel, &voice_volume);
		priority = (uint8_t)(held_pointer >> 8);
		hold_ticks_high = (uint8_t)(hold_ticks_word >> 8);
		hold_ticks_low = (uint8_t)hold_ticks_word;
	}
	z80_block(30);
	if (((CHANNEL(channel_2)->flags >> 1) & 1u) == 0u)
	{
		z80_block(33);
		release_level_step = CHANNEL(channel_2)->pcm_sound.release_level;
		volume_before_release = voice_volume;
		release_volume_remaining = volume_before_release - release_level_step;
		if (volume_before_release < release_level_step)
		{
			z80_block(142);
			z80_write8((uint16_t)(pcm_voice_registers + 7u), 0u);
			a = voice_key_and_reverse_copy & ~(current_voice_mask & 0xFu);
			voice_key_and_reverse_copy = a;
			z80_write8(PCM_FA28, a);
			CHANNEL(channel_2)->sound = 0u;
			CHANNEL(channel_2)->priority = 0u;
			returned_pointer = (held_pointer & 0xFFu) | ((uint32_t)priority << 8);
			return returned_pointer;
		}
		z80_block(17);
		if (release_volume_remaining < 4u)
		{
			z80_block(142);
			z80_write8((uint16_t)(pcm_voice_registers + 7u), 0u);
			a = voice_key_and_reverse_copy & ~(current_voice_mask & 0xFu);
			voice_key_and_reverse_copy = a;
			z80_write8(PCM_FA28, a);
			CHANNEL(channel_2)->sound = 0u;
			CHANNEL(channel_2)->priority = 0u;
			returned_pointer = (held_pointer & 0xFFu) | ((uint32_t)priority << 8);
			return returned_pointer;
		}
		z80_block(18);
		if (release_volume_remaining >> 7 != 0u)
		{
			z80_block(142);
			z80_write8((uint16_t)(pcm_voice_registers + 7u), 0u);
			a = voice_key_and_reverse_copy & ~(current_voice_mask & 0xFu);
			voice_key_and_reverse_copy = a;
			z80_write8(PCM_FA28, a);
			CHANNEL(channel_2)->sound = 0u;
			CHANNEL(channel_2)->priority = 0u;
			returned_pointer = (held_pointer & 0xFFu) | ((uint32_t)priority << 8);
			return returned_pointer;
		}
		z80_block(29);
		z80_write8((uint16_t)(pcm_voice_registers + 7u), release_volume_remaining);
	}
	else
	{
		z80_block(17);
		hold_ticks_pair = ((uint32_t)hold_ticks_high << 8) | hold_ticks_low;
		held_pointer = (held_pointer & 0xFFu) | ((uint32_t)priority << 8);
		pcm_sound_volume(channel_2, &hold_ticks_pair, &held_pointer, &channel, &voice_volume);
		priority = (uint8_t)(held_pointer >> 8);
		hold_ticks_high = (uint8_t)(hold_ticks_pair >> 8);
		release_level_step = (uint8_t)hold_ticks_pair;
		z80_block(29);
		z80_write8((uint16_t)(pcm_voice_registers + 7u), voice_volume);
	}
	z80_block(33);
	if (CHANNEL(channel_2)->pcm_sound.pitch_shape_number != 0u)
	{
		z80_cycles(7);
		bc = ((uint32_t)hold_ticks_high << 8) | release_level_step;
		held_pointer = (held_pointer & 0xFFu) | ((uint32_t)priority << 8);
		pcm_sound_pitch_step(channel_2, pcm_voice_registers, &bc, &held_pointer, &channel);
		priority = (uint8_t)(held_pointer >> 8);
		hold_ticks_high = (uint8_t)(bc >> 8);
		release_level_step = (uint8_t)bc;
	}
	z80_block(37);
	pan = CHANNEL(channel_2)->pcm_sound.pan;
	if (pan >> 7 != 0u)
	{
		z80_cycles(7);
		held_word = ((uint32_t)hold_ticks_high << 8) | release_level_step;
		held_pointer = (held_pointer & 0xFFu) | ((uint32_t)priority << 8);
		held_pointer = pcm_sound_pan_step(held_word, held_pointer, channel, channel_2, pan);
		priority = (uint8_t)(held_pointer >> 8);
	}
	z80_block(53);
	if ((current_voice_mask & 0xFu & z80_read8(PCM_FA29) & 0xFu) != 0u)
	{
		z80_cycles(6);
		held_pointer = (held_pointer & 0xFFu) | ((uint32_t)priority << 8);
		return held_pointer;
	}
	z80_block(38);
	a = CHANNEL(channel_2)->pcm_sound.sample_flags & 3u;
	if (a == 1u)
	{
		z80_cycles(6);
		held_pointer = (held_pointer & 0xFFu) | ((uint32_t)priority << 8);
		return held_pointer;
	}
	z80_block(10);
	if (a == 0u)
	{
		z80_block(83);
		voice_key_and_reverse_copy &= ~(current_voice_mask & 0xFu);
		if (((CHANNEL(channel_2)->flags >> 1) & 1u) != 0u)
		{
			z80_cycles(6);
			held_pointer = (held_pointer & 0xFFu) | ((uint32_t)priority << 8);
			return held_pointer;
		}
		z80_block(48);
		CHANNEL(channel_2)->sound = 0u;
		CHANNEL(channel_2)->priority = 0u;
		held_pointer = (held_pointer & 0xFFu) | ((uint32_t)priority << 8);
		return held_pointer;
	}
	z80_block(229);
	z80_write8((uint16_t)(pcm_voice_registers + 2u), (uint8_t)CHANNEL(channel_2)->pcm_sound.loop_length);
	z80_write8((uint16_t)(pcm_voice_registers + 3u), (uint8_t)(CHANNEL(channel_2)->pcm_sound.loop_length >> 8u));
	z80_write8((uint16_t)(pcm_voice_registers + 3u), (uint8_t)CHANNEL(channel_2)->pcm_sound.loop_start);
	z80_write8((uint16_t)(pcm_voice_registers + 4u), (uint8_t)(CHANNEL(channel_2)->pcm_sound.loop_start >> 8u));
	a = voice_key_and_reverse_copy | (current_voice_mask & 0xFu);
	voice_key_and_reverse_copy = a;
	z80_write8(PCM_FA28, a);
	held_pointer = (held_pointer & 0xFFu) | ((uint32_t)priority << 8);
	return held_pointer;
}

/* Picks a PCM sound's pitch shape from pcm_shapes_60 by the low seven bits of its number, keeps its
   pointer in the voice's record (+60) and reads its first value. */
void pcm_sound_set_pitch_shape(uint16_t channel, uint8_t pitch_shape_number, uint16_t *p_held_word, uint16_t *p_held_pointer, uint16_t *p_held_cursor)
{
	uint8_t first_step_index = 0;
	uint16_t pitch_shape = 0, table_offset = 0;

	z80_block(130);
	bc_alt = *p_held_word;
	de_alt = *p_held_pointer;
	hl_alt = *p_held_cursor;
	pitch_shape_number &= 0x7Fu;
	table_offset = (uint8_t)(((uint32_t)pitch_shape_number << 1) | (pitch_shape_number >> 7));
	pitch_shape = TABLE16(pcm_shapes_60, table_offset);
	CHANNEL(channel)->pcm_sound.pitch_shape = pitch_shape;
	first_step_index = 0u;
	*p_held_cursor = pitch_shape;
	pcm_pitch_shape_read((uint8_t)table_offset, channel, first_step_index, p_held_pointer, p_held_cursor);
	z80_block(48);
	*p_held_word = CHANNEL(channel)->pcm_sound.pitch_shape_offset;
}

/* Steps a PCM sound's pitch shape and writes the voice's pitch as the record's note pitch plus the
   shape's offset. */
void pcm_sound_pitch_step(uint16_t channel, uint16_t pcm_voice_registers, uint16_t *p_held_word, uint16_t *p_held_pointer, uint16_t *p_held_cursor)
{
	z80_block(17);
	pcm_pitch_shape_tick(*p_held_word, channel, p_held_pointer, p_held_cursor);
	z80_block(135);
	*p_held_word = CHANNEL(channel)->pcm_sound.pitch_shape_offset;
	*p_held_cursor = CHANNEL(channel)->pcm_sound.note_pitch + *p_held_word;
	z80_write16(pcm_voice_registers, *p_held_cursor);
}

/* Picks a PCM sound's volume shape from pcm_shapes_5e by the low seven bits of its volume byte, keeps
   its pointer in the voice's record (+5E) and reads its first value. */
void pcm_sound_set_volume_shape(uint16_t channel, uint16_t *p_held_word, uint16_t *p_held_pointer, uint16_t *p_held_cursor, uint8_t *p_volume_shape_number)
{
	uint16_t volume_shape = 0;
	uint16_t parked_volume_shape = 0;

	z80_block(130);
	bc_alt = *p_held_word;
	de_alt = *p_held_pointer;
	hl_alt = *p_held_cursor;
	*p_volume_shape_number &= 0x7Fu;
	*p_held_word = (uint8_t)(((uint32_t)*p_volume_shape_number << 1) | (*p_volume_shape_number >> 7));
	*p_held_cursor = 0x55FAu + *p_held_word;
	volume_shape = TABLE8(pcm_shapes_5e, *p_held_word) | ((uint32_t)SOUND_ROM8(*p_held_cursor) << 8);
	CHANNEL(channel)->pcm_sound.volume_shape = volume_shape;
	parked_volume_shape = volume_shape;
	*p_held_pointer = *p_held_cursor;
	*p_held_cursor = parked_volume_shape;
	*p_volume_shape_number = 0u;
	pcm_volume_shape_read(channel, p_held_word, p_held_pointer, p_held_cursor, p_volume_shape_number);
	z80_block(10);
}

/* Picks a PCM sound's pan shape from pcm_shapes_62 by the low seven bits of its pan byte, keeps its
   pointer in the voice's record (+62) and reads its first value. */
void pcm_sound_set_pan_shape(uint16_t channel, uint16_t *p_held_word, uint16_t *p_held_pointer, uint16_t *p_held_cursor, uint8_t *p_pan_shape_number)
{
	uint16_t pan_shape_offset = 0, pan_shape_table_pointer = 0;
	uint16_t shape_pointer_word = 0;

	z80_block(130);
	*p_pan_shape_number &= 0x7Fu;
	bc_alt = *p_held_word;
	de_alt = *p_held_pointer;
	hl_alt = *p_held_cursor;
	pan_shape_offset = (uint8_t)(((uint32_t)*p_pan_shape_number << 1) | (*p_pan_shape_number >> 7));
	pan_shape_table_pointer = 0x5604u + pan_shape_offset;
	shape_pointer_word = TABLE8(pcm_shapes_62, pan_shape_offset) | ((uint32_t)SOUND_ROM8(pan_shape_table_pointer) << 8);
	*p_held_pointer = pan_shape_table_pointer;
	*p_held_cursor = shape_pointer_word;
	CHANNEL(channel)->pcm_sound.pan_shape = *p_held_cursor;
	*p_pan_shape_number = 0u;
	pcm_pan_shape_read(channel, p_held_word, p_held_pointer, p_held_cursor, p_pan_shape_number);
	z80_block(10);
}

/* Steps a PCM sound's pan shape and writes the pan it reached to the K053260. */
uint16_t pcm_sound_pan_step(uint16_t held_word, uint16_t held_pointer, uint16_t held_cursor, uint16_t channel, uint8_t pan)
{
	z80_block(17);
	pcm_pan_shape_step(channel, &held_word, &held_pointer, &held_cursor, &pan);
	z80_block(10);
	pcm_write_pan(held_word, pan, &held_pointer, &held_cursor);
	return held_pointer;
}
