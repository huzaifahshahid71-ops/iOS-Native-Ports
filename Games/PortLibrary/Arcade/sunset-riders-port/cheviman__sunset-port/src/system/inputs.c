/**
 *    Name:        system/inputs.c
 *    Description: the joysticks, buttons, coins and service switches read into the players' inputs
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Returns the entry of the given table (a list of handlers) for the test mode key that player 1 is
   pressing now, the key code being 0 for none. */
uint32_t look_up_test_key_handler(uint32_t settings_table)
{
	uint32_t key_code = 0;

	key_code = 0u;
	key_code = read_test_key(key_code);
	settings_table = mem_read32(settings_table + (uint16_t)(key_code << 2));
	return settings_table;
}

/* Turns player 1's controls into a test mode key code: 5 while the button is held, 6 on the frame after
   it was held, 1 to 4 for a held direction, given at once and again each time colour_editor_repeat
   counts down, and 0 for nothing. */
uint32_t read_test_key(uint32_t default_port)
{
	uint16_t repeat_left_key_one = 0, repeat_left_key_two = 0, repeat_left_key_three = 0, repeat_left_key_four = 0;

	if ((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons & 0x10u) != 0u)
	{
		default_port = 5u;
		return default_port;
	}
	if ((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(4))->buttons & 0x10u) != 0u)
	{
		default_port = 6u;
		return default_port;
	}
	if ((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons & 4u) != 0u)
	{
		if ((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(4))->buttons & 4u) != 0u)
		{
			repeat_left_key_one = colour_editor_repeat;
			colour_editor_repeat = repeat_left_key_one - 1u;
			if (repeat_left_key_one != 1u)
				return default_port;
		}
		default_port = 1u;
		colour_editor_repeat = 0xAu;
		return default_port;
	}
	if ((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons & 8u) != 0u)
	{
		if ((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(4))->buttons & 8u) != 0u)
		{
			repeat_left_key_two = colour_editor_repeat;
			colour_editor_repeat = repeat_left_key_two - 1u;
			if (repeat_left_key_two != 1u)
				return default_port;
		}
		default_port = 2u;
		colour_editor_repeat = 0xAu;
		return default_port;
	}
	if ((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons & 2u) != 0u)
	{
		if ((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(4))->buttons & 2u) != 0u)
		{
			repeat_left_key_three = colour_editor_repeat;
			colour_editor_repeat = repeat_left_key_three - 1u;
			if (repeat_left_key_three != 1u)
				return default_port;
		}
		default_port = 3u;
		colour_editor_repeat = 0xCu;
		return default_port;
	}
	if ((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons & 1u) == 0u)
		return default_port;
	if ((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(4))->buttons & 1u) != 0u)
	{
		repeat_left_key_four = colour_editor_repeat;
		colour_editor_repeat = repeat_left_key_four - 1u;
		if (repeat_left_key_four != 1u)
			return default_port;
	}
	default_port = 4u;
	colour_editor_repeat = 0xCu;
	return default_port;
}
