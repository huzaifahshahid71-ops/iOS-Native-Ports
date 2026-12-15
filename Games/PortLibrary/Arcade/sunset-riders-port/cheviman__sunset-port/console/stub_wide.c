/**
 *    Name:        stub_wide.c
 *    Description: WIDE's API doing nothing, built only while there is no console/wide*.c
 *    Version:     0.1.0
 *    Created:     10-12-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#include "console_internal.h"

/* (game/support.h's PAST_LEFT and PAST_RIGHT take them in a console build: wide.c's once it is here) */
int screen_more_left, screen_more_right;

void console_set_screen_wide(int kind)
{
	(void)kind;
}

int console_wide_in_effect(void)
{
	return WIDE_OFF;
}

void console_wide_sides(int *left, int *right)
{
	*left = 0;
	*right = 0;
}

int console_wide_hidden_left(void)
{
	return 0;
}

int console_wide_hidden_right(void)
{
	return 0;
}

void console_wide_frame(void)
{
}

void console_wide_menus(void)
{
}

int console_wide_presentation(void)
{
	return 0;
}

void wide_power_on(void)
{
}

int console_wide_check(char *text, size_t size)
{
	if (size)
		text[0] = '\0';
	return 0;
}

int console_wide_spawn_check(char *text, size_t size)
{
	return console_wide_check(text, size);
}

int console_wide_gone_check(char *text, size_t size)
{
	return console_wide_check(text, size);
}
