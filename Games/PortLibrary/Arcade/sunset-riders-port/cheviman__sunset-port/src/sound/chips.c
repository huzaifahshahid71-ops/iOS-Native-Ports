/**
 *    Name:        chips.c
 *    Description: the YM2151's register writes, each after the chip's busy flag, and the voices' operators
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the Z80 sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#include "sound.h"

/* Sends a byte to the sound chip and waits for its busy flag to clear before the next write, handing the
   call to the alternate handler while the chip is still busy. */
void write_when_ready(uint8_t register_value, uint16_t fm_address_port, uint16_t fm_data_port, uint8_t register_number)
{
	z80_block(22);
	if (z80_read8(fm_data_port) >> 7 != 0u)
	{
		write_fm_register(register_value, fm_address_port, fm_data_port, register_number);
		return;
	}
	z80_block(24);
	z80_write8(fm_address_port, register_number);
	short_wait();
	z80_block(17);
	short_wait();
	z80_block(17);
	short_wait();
	z80_block(17);
	short_wait();
	z80_block(17);
	short_wait();
	do
	{
		z80_block(22);
	} while (z80_read8(fm_data_port) >> 7 != 0u);
	z80_block(24);
	z80_write8(fm_data_port, register_value);
	short_wait();
	z80_block(17);
	short_wait();
	z80_block(17);
	short_wait();
	z80_block(17);
	short_wait();
	z80_block(17);
	short_wait();
	z80_block(10);
}

/* Waits a fixed number of cycles and nothing else: a plain delay the sound program's routines call,
   touching no channel, voice, note, track, command or effect. */
void short_wait(void)
{
	z80_block(50);
}

/* Steps to the next byte of the voice being loaded, waits for the YM2151 to be free, selects the
   register it was given, waits again and writes that byte with its release rate at the fastest (its low
   four bits set). */
void write_register_fast_release(uint16_t fm_address_port, uint16_t fm_data_port, uint16_t *p_release_byte_pointer, uint8_t *p_register_number)
{
	uint8_t fast_release_value = 0;
	uint8_t written_release_value = 0;

	z80_block(6);
	(*p_release_byte_pointer)++;
	do
	{
		z80_block(22);
	} while (z80_read8(fm_data_port) >> 7 != 0u);
	z80_block(25);
	z80_write8(fm_address_port, *p_register_number);
	a_alt = *p_register_number;
	fast_release_value = z80_read8(*p_release_byte_pointer) | 0xFu;
	do
	{
		z80_block(22);
	} while (z80_read8(fm_data_port) >> 7 != 0u);
	z80_block(21);
	z80_write8(fm_data_port, fast_release_value);
	written_release_value = fast_release_value;
	*p_register_number = a_alt;
	a_alt = written_release_value;
}

/* Waits for the FM chip's busy flag to clear, sends it a register number, waits again and then sends
   that register's value, the way the music's channels and effects are programmed. */
void write_fm_register(uint8_t register_value, uint16_t fm_address_port, uint16_t fm_data_port, uint8_t register_number)
{
	do
	{
		z80_block(22);
	} while (z80_read8(fm_data_port) >> 7 != 0u);
	z80_block(7);
	z80_write8(fm_address_port, register_number);
	do
	{
		z80_block(22);
	} while (z80_read8(fm_data_port) >> 7 != 0u);
	z80_block(17);
	z80_write8(fm_data_port, register_value);
}

/* It walks a track forward past its note and command bytes to the next duration byte, writes a value
   just before it and a second value on it, and hands back the pointer one byte earlier. */
uint16_t track_store_pair_after_run(uint16_t register_number_pair, uint16_t fm_address_port, uint8_t register_value)
{
	z80_block(6);
	fm_address_port++;
	do
	{
		z80_block(22);
	} while (z80_read8(fm_address_port) >> 7 != 0u);
	z80_block(19);
	fm_address_port--;
	z80_write8(fm_address_port, register_number_pair >> 8);
	fm_address_port++;
	do
	{
		z80_block(22);
	} while (z80_read8(fm_address_port) >> 7 != 0u);
	z80_block(23);
	z80_write8(fm_address_port, register_value);
	fm_address_port--;
	return fm_address_port;
}

/* Sends a byte to the sound chip only once it signals it is free, then puts the mark back so the next
   write can be made. */
void write_byte_when_ready(uint16_t fm_address_port, uint16_t fm_data_port, uint16_t *p_register_value, uint8_t *p_register_number)
{
	uint8_t register_value = (uint8_t)*p_register_value;
	uint8_t fast_release_value = 0, register_sent = 0;
	uint16_t written_value_pair = 0;
	uint8_t parked_fast_release_value = 0;

	z80_block(23);
	a_alt = *p_register_number;
	register_sent = register_value | 0xFu;
	fast_release_value = register_sent;
	parked_fast_release_value = register_sent;
	*p_register_number = a_alt;
	a_alt = parked_fast_release_value;
	do
	{
		z80_block(22);
	} while (z80_read8(fm_data_port) >> 7 != 0u);
	z80_block(7);
	z80_write8(fm_address_port, *p_register_number);
	do
	{
		z80_block(22);
	} while (z80_read8(fm_data_port) >> 7 != 0u);
	z80_block(17);
	z80_write8(fm_data_port, fast_release_value);
	written_value_pair = fast_release_value;
	*p_register_value = (*p_register_value & 0xFF00u) | written_value_pair;
}

/* Steps to the next byte of the FM voice a channel is loading and applies it, so the voice is written
   into the YM2151 one byte at a time. */
void apply_next_voice_byte(uint16_t fm_address_port, uint16_t fm_data_port, uint16_t *p_voice_pointer, uint8_t *p_register_number)
{
	z80_block(6);
	(*p_voice_pointer)++;
	*p_register_number = fm_voice_write_register(*p_voice_pointer, fm_address_port, fm_data_port, *p_register_number);
}

/* Writes one register of an FM voice to the YM2151, waiting for the chip to be ready, taking the
   register number and the voice's next byte, and keeping the register number for the next write. */
uint8_t fm_voice_write_register(uint16_t voice_pointer, uint16_t fm_address_port, uint16_t fm_data_port, uint8_t register_number)
{
	uint8_t voice_byte = 0;
	uint8_t parked_voice_byte = 0;

	do
	{
		z80_block(22);
	} while (z80_read8(fm_data_port) >> 7 != 0u);
	z80_block(18);
	z80_write8(fm_address_port, register_number);
	a_alt = register_number;
	voice_byte = z80_read8(voice_pointer);
	do
	{
		z80_block(22);
	} while (z80_read8(fm_data_port) >> 7 != 0u);
	z80_block(21);
	z80_write8(fm_data_port, voice_byte);
	parked_voice_byte = voice_byte;
	register_number = a_alt;
	a_alt = parked_voice_byte;
	return register_number;
}

/* Unused: steps one byte further into an FM voice's definition, the byte the voice writer reads next
   while setting that voice up on the FM chip. */
void advance_fm_voice_byte(uint16_t voice_pointer, uint16_t fm_address_port, uint16_t fm_data_port, uint8_t register_number)
{
	z80_block(6);
	voice_pointer++;
	fm_chip_byte_write(voice_pointer, fm_address_port, fm_data_port, register_number);
}

/* Waits for the FM chip to be ready and then writes a byte to it, the step the FM voice loaders use when
   they set a music or effect voice's operators up. */
uint8_t fm_chip_byte_write(uint16_t voice_pointer, uint16_t fm_address_port, uint16_t fm_data_port, uint8_t register_number)
{
	uint8_t channel_control_byte = 0, channel_control_value = 0, written_control_byte = 0;
	uint8_t parked_control_byte = 0;

	do
	{
		channel_control_byte = (uint8_t)voice_pointer;
		z80_block(22);
	} while (z80_read8(fm_data_port) >> 7 != 0u);
	z80_block(57);
	z80_write8(fm_address_port, register_number);
	a_alt = register_number;
	channel_control_value = z80_read8(IN_PAGE(voice_pointer, channel_control_byte));
	if (stereo_panning_enabled != 0u)
		z80_cycles(5);
	else
	{
		z80_block(15);
		channel_control_value |= 0xC0u;
	}
	z80_block(14);
	written_control_byte = channel_control_value;
	do
	{
		z80_block(22);
	} while (z80_read8(fm_data_port) >> 7 != 0u);
	z80_block(21);
	z80_write8(fm_data_port, written_control_byte);
	parked_control_byte = written_control_byte;
	register_number = a_alt;
	a_alt = parked_control_byte;
	return register_number;
}

/* Waits until the FM chip is ready, then hands it one of an FM voice's settings and the next setting to
   change, stepping through the voice's bytes so an effect or a music channel can be given its voice. */
void fm_voice_write_byte(uint16_t fm_address_port, uint16_t fm_data_port, uint16_t *p_voice_pointer, uint8_t *p_register_number)
{
	uint8_t voice_byte = 0;

	z80_block(6);
	(*p_voice_pointer)++;
	do
	{
		z80_block(22);
	} while (z80_read8(fm_data_port) >> 7 != 0u);
	z80_block(24);
	z80_write8(fm_address_port, *p_register_number);
	a_alt = *p_register_number;
	voice_byte = z80_read8(*p_voice_pointer);
	(*p_voice_pointer)++;
	do
	{
		z80_block(22);
	} while (z80_read8(fm_data_port) >> 7 != 0u);
	z80_block(24);
	z80_write8(fm_data_port, voice_byte);
	*p_register_number = z80_read8(*p_voice_pointer);
}

/* Waits for the FM sound chip to signal it is ready, then sends it the value held for it and refreshes
   the copy the driver keeps of that setting. */
void write_fm_chip_when_ready(uint16_t *p_channel_number_pair, uint16_t *p_track_word_pointer, uint16_t *p_release_byte_pointer, uint8_t *p_register_number)
{
	uint8_t fast_release_value = 0;
	uint16_t fm_address_port = 0, fm_data_port = 0, fm_value_pair = 0, hl = 0, restored_address_port = 0, restored_release_pointer = 0, restored_value_pair = 0;
	uint8_t parked_fast_release_value = 0;
	uint16_t parked_channel_number_pair = 0, parked_track_word_pointer = 0, parked_release_byte_pointer = 0, parked_fm_value_pair = 0, parked_fm_address_port = 0, parked_fm_data_port = 0, reparked_channel_number_pair = 0, reparked_track_word_pointer = 0, reparked_release_byte_pointer = 0, alternate_fm_value_pair = 0, alternate_fm_address_port = 0, alternate_fm_data_port = 0;

	z80_block(10);
	parked_channel_number_pair = *p_channel_number_pair;
	fm_value_pair = bc_alt;
	bc_alt = parked_channel_number_pair;
	parked_track_word_pointer = *p_track_word_pointer;
	fm_address_port = de_alt;
	de_alt = parked_track_word_pointer;
	parked_release_byte_pointer = *p_release_byte_pointer + 1u;
	fm_data_port = hl_alt;
	hl_alt = parked_release_byte_pointer;
	do
	{
		z80_block(22);
	} while (z80_read8(fm_data_port) >> 7 != 0u);
	z80_block(33);
	z80_write8(fm_address_port, *p_register_number);
	a_alt = *p_register_number;
	parked_fm_value_pair = fm_value_pair;
	parked_fm_address_port = fm_address_port;
	parked_fm_data_port = fm_data_port;
	restored_release_pointer = hl_alt;
	fast_release_value = z80_read8(restored_release_pointer) | 0xFu;
	reparked_channel_number_pair = bc_alt;
	restored_value_pair = parked_fm_value_pair;
	bc_alt = reparked_channel_number_pair;
	reparked_track_word_pointer = de_alt;
	restored_address_port = parked_fm_address_port;
	de_alt = reparked_track_word_pointer;
	reparked_release_byte_pointer = restored_release_pointer;
	hl = parked_fm_data_port;
	hl_alt = reparked_release_byte_pointer;
	do
	{
		z80_block(22);
	} while (z80_read8(hl) >> 7 != 0u);
	z80_block(25);
	z80_write8(hl, fast_release_value);
	parked_fast_release_value = fast_release_value;
	*p_register_number = a_alt;
	a_alt = parked_fast_release_value;
	alternate_fm_value_pair = restored_value_pair;
	*p_channel_number_pair = bc_alt;
	bc_alt = alternate_fm_value_pair;
	alternate_fm_address_port = restored_address_port;
	*p_track_word_pointer = de_alt;
	de_alt = alternate_fm_address_port;
	alternate_fm_data_port = hl;
	*p_release_byte_pointer = hl_alt;
	hl_alt = alternate_fm_data_port;
}

/* Waits until the FM chip is free, then writes a register number and a value to it, advancing the
   register number and the value it keeps for the caller. */
void fm_write_when_ready(uint16_t fm_address_port, uint16_t fm_data_port, uint16_t *p_register_number_pair, uint8_t *p_release_byte)
{
	uint16_t register_number_pair = (uint16_t)*p_register_number_pair;
	uint8_t fast_release_value = 0, release_register = 0;
	uint16_t next_register_number_pair = 0;
	uint8_t written_register_number = 0;

	z80_block(12);
	release_register = (register_number_pair >> 8) + 1u;
	a_alt = *p_release_byte;
	fast_release_value = release_register;
	do
	{
		z80_block(22);
	} while (z80_read8(fm_data_port) >> 7 != 0u);
	z80_block(18);
	z80_write8(fm_address_port, fast_release_value);
	written_register_number = fast_release_value;
	*p_release_byte = a_alt;
	a_alt = written_register_number;
	*p_release_byte |= 0xFu;
	do
	{
		z80_block(22);
	} while (z80_read8(fm_data_port) >> 7 != 0u);
	z80_block(17);
	z80_write8(fm_data_port, *p_release_byte);
	next_register_number_pair = (uint32_t)release_register << 8;
	*p_register_number_pair = (*p_register_number_pair & 0xFFu) | next_register_number_pair;
}

/* Waits for the sound chip's ready flag to clear before each of two writes, sending the value it was
   given and then the value it had kept from the previous call, so a channel's stored pair of values
   stays in step with the chip. */
uint8_t write_when_chip_ready(uint16_t fm_address_port, uint16_t fm_data_port, uint8_t register_number)
{
	uint8_t register_value = 0;
	uint8_t parked_register_number = 0;

	do
	{
		z80_block(22);
	} while (z80_read8(fm_data_port) >> 7 != 0u);
	z80_block(11);
	z80_write8(fm_address_port, register_number);
	parked_register_number = register_number;
	register_value = a_alt;
	a_alt = parked_register_number;
	do
	{
		z80_block(22);
	} while (z80_read8(fm_data_port) >> 7 != 0u);
	z80_block(17);
	z80_write8(fm_data_port, register_value);
	return register_value;
}

/* Waits for the sound chip to signal it is ready, sends it the value held by the caller, then computes
   the next value from the track's data byte plus a fixed offset, caps it at 127 and stores it back to
   the polled location. */
void wait_ready_and_write_value(uint8_t level_step, uint16_t fm_data_port, uint16_t *p_operator_level_pointer, uint8_t *p_register_number)
{
	z80_block(6);
	(*p_operator_level_pointer)++;
	do
	{
		z80_block(22);
	} while (z80_read8(fm_data_port) >> 7 != 0u);
	z80_block(46);
	z80_write8(FM_F800, *p_register_number);
	a_alt = *p_register_number;
	*p_register_number = z80_read8(*p_operator_level_pointer) + level_step;
	if (*p_register_number >> 7)
	{
		z80_block(7);
		*p_register_number = 0x7Fu;
	}
	do
	{
		z80_block(22);
	} while (z80_read8(fm_data_port) >> 7 != 0u);
	z80_block(17);
	z80_write8(fm_data_port, *p_register_number);
}

/* Adds the given step to an FM operator's stored level, clamped at its maximum, only when the mask says
   that operator takes it, writes the result to the chip and back to the copy, and advances the mask one
   operator per call. */
void fm_operator_level_step(uint16_t fm_data_port, uint16_t *p_operator_mask_and_level_step, uint16_t *p_operator_level_pointer, uint8_t *p_register_number)
{
	uint16_t operator_mask_and_level_step = (uint16_t)*p_operator_mask_and_level_step;
	uint32_t carry = 0;
	uint8_t operator_mask = 0;
	uint16_t remaining_mask_pair = 0;

	operator_mask = (uint8_t)(operator_mask_and_level_step >> 8);
	z80_block(6);
	(*p_operator_level_pointer)++;
	do
	{
		z80_block(22);
	} while (z80_read8(fm_data_port) >> 7 != 0u);
	z80_block(42);
	z80_write8(FM_F800, *p_register_number);
	a_alt = *p_register_number;
	*p_register_number = z80_read8(*p_operator_level_pointer);
	carry = operator_mask & 1u;
	operator_mask = operator_mask >> 1;
	if (carry)
	{
		z80_block(22);
		*p_register_number += operator_mask_and_level_step;
		if (*p_register_number >> 7)
		{
			z80_block(7);
			*p_register_number = 0x7Fu;
		}
	}
	do
	{
		z80_block(22);
	} while (z80_read8(fm_data_port) >> 7 != 0u);
	z80_block(17);
	z80_write8(fm_data_port, *p_register_number);
	remaining_mask_pair = (uint32_t)operator_mask << 8;
	*p_operator_mask_and_level_step = (*p_operator_mask_and_level_step & 0xFFu) | remaining_mask_pair;
}

/* Writes a YM2151 register and, when the caller's bitmask bit is set, clears the channel's pending flag. */
uint16_t fm_write_register_and_clear(uint16_t operator_mask_and_level_step, uint16_t fm_data_port, uint8_t register_number)
{
	uint32_t carry = 0;
	uint8_t operator_mask = 0;
	uint16_t remaining_mask_pair = 0;

	do
	{
		operator_mask = (uint8_t)(operator_mask_and_level_step >> 8);
		z80_block(22);
	} while (z80_read8(fm_data_port) >> 7 != 0u);
	z80_block(26);
	z80_write8(FM_F800, register_number);
	carry = operator_mask & 1u;
	operator_mask = operator_mask >> 1;
	if (carry == 0u)
	{
		z80_cycles(6);
		operator_mask_and_level_step = (operator_mask_and_level_step & 0xFFu) | ((uint32_t)operator_mask << 8);
		return operator_mask_and_level_step;
	}
	do
	{
		z80_block(22);
	} while (z80_read8(fm_data_port) >> 7 != 0u);
	z80_block(20);
	z80_write8(fm_data_port, 0x7Fu);
	remaining_mask_pair = (operator_mask_and_level_step & 0xFFu) | ((uint32_t)operator_mask << 8);
	return remaining_mask_pair;
}
