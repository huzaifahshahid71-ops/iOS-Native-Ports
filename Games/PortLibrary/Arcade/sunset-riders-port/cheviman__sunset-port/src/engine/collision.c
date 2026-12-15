/**
 *    Name:        engine/collision.c
 *    Description: the collisions between objects' boxes
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Reports whether the group object is inside the visible screen area, returning its x and y; it never
   reports inside while a boss is active. */
void check_group_in_window(uint32_t group_object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_inside_window)
{
	uint32_t region = 0;

	region = screen_window_box_ADDRESS;
	check_sprite_in_window(group_object, region, p_x_position, p_y_position, p_inside_window);
}

/* Reports whether the object is inside the visible screen area extended upward past the top edge,
   returning its x; it never reports inside while a boss is active. */
void check_window_bounds(uint32_t object, uint32_t *p_x_position, uint32_t *p_inside_window)
{
	uint32_t ignored = 0, region = 0;

	region = enemy_window_box_ADDRESS;
	check_sprite_in_window(object, region, p_x_position, &ignored, p_inside_window);
}

/* Reports whether the object is inside the left part of the visible screen area, returning its x; it
   never reports inside while a boss is active. */
void check_second_window_bounds(uint32_t object, uint32_t *p_x_position, uint32_t *p_inside_window)
{
	uint32_t ignored = 0, region = 0;

	region = screen_left_window_box_ADDRESS;
	check_sprite_in_window(object, region, p_x_position, &ignored, p_inside_window);
}

/* Reports whether the object's x and y are inside the given rectangle (left, right, top and bottom
   words), always reporting outside while a boss is active, and returns the x and y it tested. */
void check_sprite_in_window(uint32_t object, uint32_t region, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_inside_window)
{
	uint16_t x_position = (uint16_t)*p_x_position;
	uint16_t y_position = (uint16_t)*p_y_position;

	if (boss_active != 0u)
		*p_inside_window = 0u;
	else
	{
		x_position = OBJECT(object)->x;
		fetch_x_offset_0_7 = x_position;
		if (WINDOW_BOX(region)->x_max <= x_position || x_position < WINDOW_BOX(region)->x_min)
			*p_inside_window = 0u;
		else
		{
			y_position = OBJECT(object)->y;
			if ((uint16_t)WINDOW_BOX(region)->y_max <= y_position || (int16_t)y_position < WINDOW_BOX(region)->y_min)
				*p_inside_window = 0u;
			else
				*p_inside_window = 1u;
		}
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | x_position;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | y_position;
}

/* Probes the ground at the object's position: first against the solid objects, taking the first one
   whose box holds the point, and when none does, against the stage map layer the object's flags select;
   returns the tile kind and the vertical distance and leaves the probe scratch variables as they were. */
void check_sprite_collision(uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_target_slot, uint32_t *p_ground_found, uint32_t *p_ground_found_x)
{
	uint32_t x_position = *p_x_position;
	uint32_t y_position = *p_y_position;
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint8_t map_layer_index = 0;
	uint32_t ignored = 0;
	uint16_t stack = 0;
	uint32_t saved_probe_tile_number_8 = 0, saved_second_probe_x_0 = 0, saved_probe_y_0 = 0, saved_script_arguments = 0;

	saved_probe_tile_number_8 = probe_tile_number_8_15;
	saved_second_probe_x_0 = second_probe_x_0_15;
	saved_probe_y_0 = probe_y_0_15;
	saved_script_arguments = script_arguments;
	x_position = (x_position & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
	find_object_box_at_point(x_position, y_position, object, &tile_number, p_y_distance, p_target_slot, &zero, &negative, &overflow, p_ground_found, p_ground_found_x);
	stack = sr_system | (*p_ground_found_x << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | *p_ground_found;
	if (*p_ground_found == 0u)
	{
		map_layer_index = 0u;
		if ((OBJECT(object)->flags & 0x20u) != 0u)
			map_layer_index++;
		fetch_scroll_line_full_map_layer(map_layer_index, object, &ignored, &tile_number, p_tile_line, p_y_distance, &x_position, &y_position, p_target_slot, &zero, &negative, &overflow, p_ground_found, p_ground_found_x);
		stack = sr_system | (*p_ground_found_x << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | *p_ground_found;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (uint8_t)y_position;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | (uint16_t)(int8_t)*p_y_distance;
		ground_distance_0_7 = *p_y_distance;
	}
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	*p_tile_line = tile_number;
	*p_ground_found_x = (stack >> 4) & 1u;
	*p_ground_found = stack & 1u;
	script_arguments = saved_script_arguments;
	probe_y_0_15 = saved_probe_y_0;
	second_probe_x_0_15 = saved_second_probe_x_0;
	probe_tile_number_8_15 = saved_probe_tile_number_8;
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Probes the stage map at the object's position, in the layer its flags select, and returns the tile and
   the vertical distance; leaves the probe scratch variables as they were. */
void check_map_collision(uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t y_position = *p_y_position;
	uint32_t ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint8_t map_layer_index = 0;
	uint32_t ignored = 0;
	uint32_t saved_probe_tile_number_8 = 0, saved_second_probe_x_0 = 0, saved_probe_y_0 = 0, saved_script_arguments = 0;

	saved_probe_tile_number_8 = probe_tile_number_8_15;
	saved_second_probe_x_0 = second_probe_x_0_15;
	saved_probe_y_0 = probe_y_0_15;
	saved_script_arguments = script_arguments;
	map_layer_index = 0u;
	if ((OBJECT(object)->flags & 0x20u) != 0u)
		map_layer_index++;
	fetch_scroll_line_full_map_layer(map_layer_index, object, &ignored, &tile_number, p_tile_line, p_y_distance, p_x_position, &y_position, p_target_slot, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	*p_y_distance = (*p_y_distance & ~0xFFu) | (uint8_t)y_position;
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | (uint16_t)(int8_t)*p_y_distance;
	ground_distance_0_7 = *p_y_distance;
	*p_tile_line = tile_number;
	probe_tile_kind_0_15 = *p_tile_line;
	script_arguments = saved_script_arguments;
	probe_y_0_15 = saved_probe_y_0;
	second_probe_x_0_15 = saved_second_probe_x_0;
	probe_tile_number_8_15 = saved_probe_tile_number_8;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}
