/**
 *    Name:        player/collision.c
 *    Description: the cowboys against the ground, floors, roofs and the surfaces they land on
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Unless the rider enters state 20, updates its map direction and then, by its step, lands it on the
   tile below, bounces it off the surface, or applies drift and snaps it to the ground. */
void rider_ground_surface_check(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
	switch (OBJECT(rider)->step)
	{
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_object_tile_landing(x_position, y_position, tile_number, rider, 0u, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		bounce_object_off_surface(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 1:
		snap_enemy_drift_to_ground(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	}
}

/* Checks the surface at the object's position; with none, or kind 5, it resets the object to state
   seven, otherwise it snaps y to the surface, steps on, starts animation 15 and launches the object at a
   fixed angle (mirrored when it faces the other way) and speed. */
void bounce_object_off_surface(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t y_position_2 = 0;

	*p_result_x_position = (*p_result_x_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_result_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		reset_object_state_to_seven(object);
		return;
	}
	OBJECT(object)->step++;
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_y_distance;
	OBJECT(object)->animation = 0xFu;
	OBJECT(object)->animation_flags = 0u;
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | 8u;
	if (OBJECT(object)->mirrored != 0u)
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x640u;
	ground_distance_0_7 = *p_y_distance;
	*p_result_x_position = set_object_direction_vector(*p_collision_tile, *p_y_distance, object);
}

/* Applies the object's drift, then snaps the enemy to the ground beneath it with snap_enemy_to_ground. */
void snap_enemy_drift_to_ground(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_screen_y, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	update_object_drift(object);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	snap_enemy_to_ground(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_screen_y, p_target_slot);
}

/* Moves the sprite position of the object's third block with the scrolling layer (layer A, or layer B
   when the object's contact_mask bit 5 is set), unless that block's flags bit 6 is set. */
void update_object_drift(uint32_t object)
{
	if ((OBJECT(object + 0x100u)->flags & 0x40u) != 0u)
		return;
	if ((OBJECT(object)->contact_mask & 0x20u) == 0u)
	{
		OBJECT(object + 0x100u)->sprite_y += layer_a_moved_y;
		OBJECT(object + 0x100u)->sprite_x += 0u - layer_a_moved_x;
		return;
	}
	OBJECT(object + 0x100u)->sprite_y += layer_b_moved_y;
	OBJECT(object + 0x100u)->sprite_x += 0u - layer_b_moved_x;
}

/* Unless the rider enters state 20, updates its map direction and then, by its step, bounces it from a
   wall, checks tile landing or checks vertical landing. */
void rider_map_bounce_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch (OBJECT(object)->step)
	{
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_object_tile_landing(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		bounce_object_from_wall(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_enemy_vertical_landing(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Like bounce_object_off_surface but for a wall hit: starts animation 8 and launches the object at a
   lower speed and a steeper angle, switching to the faster launch only on stage 5 once
   stage_target_matched is set. */
void bounce_object_from_wall(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t y_position_2 = 0;

	*p_result_x_position = (*p_result_x_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_result_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		reset_object_state_to_seven(object);
		return;
	}
	OBJECT(object)->step++;
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_y_distance;
	OBJECT(object)->animation = 8u;
	OBJECT(object)->animation_flags = 0u;
	if (stage_number != 5u || stage_target_matched == 0u)
	{
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0xCu;
		if (OBJECT(object)->mirrored != 0u)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x380u;
		ground_distance_0_7 = *p_y_distance;
		*p_result_x_position = set_object_direction_vector(*p_collision_tile, *p_y_distance, object);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x10u;
	if (OBJECT(object)->mirrored != 0u)
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x640u;
	ground_distance_0_7 = *p_y_distance;
	*p_result_x_position = set_object_direction_vector(*p_collision_tile, *p_y_distance, object);
}

/* Clamps the enemy's vertical speed and, while it is falling or at rest, checks the ground and the
   surface below it; on a surface it snaps y to it (rechecking one row higher for platform kinds), clears
   the velocities and steps on, and near the top of stage 4 it sends the enemy to state 32 instead. */
void check_enemy_vertical_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_target, uint32_t *p_target_slot)
{
	uint32_t y_target = *p_y_target;
	uint32_t ground_found = 0, ignored = 0;
	uint16_t x_position_2 = 0;
	uint32_t y_position_2 = 0;
	uint16_t stack = 0;

	limit_object_fall_speed(enemy);
	if (OBJECT(enemy)->y_speed < 0)
	{
		x_position_2 = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_enemy_ground_collision(x_position_2, tile_number, enemy, p_collision_tile, p_y_distance, &y_target, p_target_slot);
		if (stage_number != 4u || (int16_t)OBJECT(enemy)->y >= 0x10)
		{
			y_target = x_position;
			fetch_x_offset_0_7 = y_target;
			y_position_2 = y_position;
			check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &y_target, &y_position_2, p_target_slot, &ground_found, &ignored);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (ground_found && (uint8_t)probe_tile_kind_0_15 != 5u)
			{
				if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
				{
					*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					stack = *p_y_distance;
					y_target = x_position;
					fetch_x_offset_0_7 = y_target;
					y_position_2 = (uint16_t)(y_position - 8u);
					check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &y_target, &y_position_2, p_target_slot, &ground_found, &ignored);
					probe_tile_kind_0_15 = *p_collision_tile;
					if (ground_found == 0u || ((uint8_t)probe_tile_kind_0_15 != 6u && (uint8_t)probe_tile_kind_0_15 != 3u))
					{
						*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
						ground_distance_0_7 = *p_y_distance;
						*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						OBJECT(enemy)->y += *p_y_distance;
						clear_object_velocities(enemy);
						OBJECT(enemy)->step++;
					}
					else
					{
						*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
						ground_distance_0_7 = *p_y_distance;
					}
				}
				else
				{
					*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(enemy)->y += *p_y_distance;
					clear_object_velocities(enemy);
					OBJECT(enemy)->step++;
				}
			}
		}
		else
			set_player_state_32(enemy);
	}
	else if ((uint16_t)OBJECT(enemy)->y_speed == 0u)
	{
		OBJECT(enemy)->animation_flags &= ~4u;
		x_position_2 = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_enemy_ground_collision(x_position_2, tile_number, enemy, p_collision_tile, p_y_distance, &y_target, p_target_slot);
		if (stage_number != 4u || (int16_t)OBJECT(enemy)->y >= 0x10)
		{
			y_target = x_position;
			fetch_x_offset_0_7 = y_target;
			y_position_2 = y_position;
			check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &y_target, &y_position_2, p_target_slot, &ground_found, &ignored);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (ground_found && (uint8_t)probe_tile_kind_0_15 != 5u)
			{
				if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
				{
					*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					stack = *p_y_distance;
					y_target = x_position;
					fetch_x_offset_0_7 = y_target;
					y_position_2 = (uint16_t)(y_position - 8u);
					check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &y_target, &y_position_2, p_target_slot, &ground_found, &ignored);
					probe_tile_kind_0_15 = *p_collision_tile;
					if (ground_found == 0u || ((uint8_t)probe_tile_kind_0_15 != 6u && (uint8_t)probe_tile_kind_0_15 != 3u))
					{
						*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
						ground_distance_0_7 = *p_y_distance;
						*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						OBJECT(enemy)->y += *p_y_distance;
						clear_object_velocities(enemy);
						OBJECT(enemy)->step++;
					}
					else
					{
						*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
						ground_distance_0_7 = *p_y_distance;
					}
				}
				else
				{
					*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(enemy)->y += *p_y_distance;
					clear_object_velocities(enemy);
					OBJECT(enemy)->step++;
				}
			}
		}
		else
			set_player_state_32(enemy);
	}
	*p_y_target = (*p_y_target & 0xFFFF0000u) | (y_target & 0xFFFFu);
}

/* Unless the rider enters state 20, updates its map direction and then, by its step, lands it on the
   tile below, starts it falling or stops it on the ground. */
void rider_map_stop_or_launch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_screen_y, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_screen_y, p_target_slot);
		switch (OBJECT(object)->step)
		{
		case 2:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			check_object_tile_landing(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_screen_y, p_target_slot);
			break;
		case 0:
			start_object_fall_with_animation_nine(object);
			break;
		case 1:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			check_object_ground_stop(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_screen_y, p_target_slot);
			break;
		}
	}
}

/* Steps the object on, starts animation 9, clears its velocities and sets the downward acceleration so
   that it begins to fall. */
void start_object_fall_with_animation_nine(uint32_t object)
{
	OBJECT(object)->step++;
	OBJECT(object)->animation = 9u;
	OBJECT(object)->animation_flags = 0u;
	clear_object_velocities(object);
	OBJECT(object)->y_acceleration = -0x40;
}

/* Checks for a surface below the object; on one other than kind 5 it snaps y to it, clears the
   velocities and steps the object on. */
void check_object_ground_stop(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t result_x_position = 0, y_position_2 = 0;

	limit_object_fall_speed(object);
	result_x_position = x_position;
	fetch_x_offset_0_7 = result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found && (uint8_t)probe_tile_kind_0_15 != 5u)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		clear_object_velocities(object);
		OBJECT(object)->step++;
	}
	*p_result_x_position = (*p_result_x_position & 0xFFFF0000u) | (result_x_position & 0xFFFFu);
}

/* Unless the rider enters state 20, runs the handler for its step: head bump, body bump, overhead
   obstacle, frame direction update, ceiling hit, vertical launch, vertical fall or map-sprite collision. */
void rider_collision_state_dispatch(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	switch (OBJECT(rider)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		rider_check_head_bump(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		rider_check_body_bump(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		rider_check_overhead_obstacle(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 3:
		*p_x_position_out = update_object_frame_direction(*p_x_position_out, rider);
		return;
	case 4:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		check_object_ceiling_hit(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 5:
		launch_object_vertical(rider, p_y_distance, p_x_position_out);
		return;
	case 6:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_vertical_fall(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 7:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_map_sprite_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	}
}

/* Checks the rider's map direction and the surface at its position; with none, or kind 5, it resets to
   state seven, otherwise it snaps y to the surface, steps on, starts animation 10 and sets draw order 16
   on the object and its next two blocks. */
void rider_check_head_bump(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_screen_y, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0, screen_y = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	screen_y = x_position;
	fetch_x_offset_0_7 = screen_y;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &screen_y, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		reset_object_state_to_seven(object);
	else
	{
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->animation = 0xAu;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->draw_order = 0x10u;
		OBJECT(object + 0x80u)->draw_order = 0x10u;
		OBJECT(object + 0x100u)->draw_order = 0x10u;
	}
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
}

/* Checks the surface at the rider's position. With none, or kind 5, it flags the third block, sets
   action 7 and clears the rider's state and velocities; otherwise it snaps y to the surface and, once
   the animation has finished, steps on and launches the rider at a fixed speed. */
void rider_check_body_bump(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint32_t ignored = 0, object_2 = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_2);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		OBJECT(object + 0x100u)->flags |= 0x40u;
		OBJECT(object)->action = 7u;
		clear_player_state_and_velocities(object);
		return;
	}
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_y_distance;
	if ((OBJECT(object)->animation_flags & 4u) == 0u)
	{
		return;
	}
	OBJECT(object)->step++;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	*p_collision_tile &= ~0xFFu;
	clear_object_velocities(object);
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x480u;
	ground_distance_0_7 = *p_y_distance;
	object_2 = object;
	*p_updated_x_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
}

/* Tests for a surface at two heights above the rider (56 and 24); when either is a surface other than
   kind 3 it steps on and sets the downward acceleration so the rider starts to fall. */
void rider_check_overhead_obstacle(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_screen_y, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, screen_y = 0, y_position_2 = 0;

	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	screen_y = x_position;
	fetch_x_offset_0_7 = screen_y;
	y_position_2 = 0x38u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &screen_y, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 3u)
	{
		screen_y = x_position;
		fetch_x_offset_0_7 = screen_y;
		y_position_2 = 0x18u;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &screen_y, &y_position_2, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found && (uint8_t)probe_tile_kind_0_15 != 3u)
		{
			OBJECT(object)->step++;
			OBJECT(object)->y_acceleration = -0x40;
		}
	}
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y_acceleration = -0x40;
	}
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
}

/* Runs reset_part_priorities and, once the object's vertical speed has turned negative (it is falling),
   steps it on and clears the animation-finished bit on it and its next block. */
uint32_t update_object_frame_direction(uint32_t count, uint32_t object)
{
	count = reset_part_priorities(count, object);
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) < 0)
	{
		OBJECT(object)->step++;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
	}
	return count;
}

/* Looks for a surface at a fixed height of 24 above the object; when found it snaps y to it, clears the
   velocities, steps on and clears the animation-finished bit on the object and its next block. */
void check_object_ceiling_hit(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t result_x_position = 0, y_position = 0;

	result_x_position = x_position;
	fetch_x_offset_0_7 = result_x_position;
	y_position = 0x18u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_x_position, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found)
	{
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		clear_object_velocities(object);
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
	}
	*p_result_x_position = (*p_result_x_position & 0xFFFF0000u) | (result_x_position & 0xFFFFu);
}

/* Once the animation-finished bit (animation_flags bit 2) is set, steps the object on, clears that bit
   on it and its next block and launches it at a fixed speed along angle zero. */
void launch_object_vertical(uint32_t object, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	OBJECT(object)->step++;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	direction = 0u;
	speed = 0x4C0u;
	ground_distance_0_7 = 0x4C0u;
	*p_direction_vector = set_object_direction_vector(direction, speed, object);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Clamps the rider's vertical speed. While the speed is not negative (rising) it runs the frame counter;
   once it is falling it sets draw order 8 on its three blocks and checks the surface below, landing on
   any surface except kind 5 (snap y, clear velocities, step on, clear the animation-finished bit). */
void update_rider_vertical_fall(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	limit_object_fall_speed(object);
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) >= 0)
		updated_x_position = reset_part_priorities(updated_x_position, object);
	else
	{
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		OBJECT(object)->draw_order = 8u;
		OBJECT(object + 0x80u)->draw_order = 8u;
		OBJECT(object + 0x100u)->draw_order = 8u;
		updated_x_position = x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found && (uint8_t)probe_tile_kind_0_15 != 5u)
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_y_distance;
			clear_object_velocities(object);
			OBJECT(object)->step++;
			OBJECT(object)->animation_flags &= ~4u;
			OBJECT(object + 0x80u)->animation_flags &= ~4u;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks the surface at the rider's position; with none it resets to state seven. Once its animation has
   finished it snaps y to the surface and picks the rider's next state from the surface kind (state
   seven, five, three or four, two, one or 38). */
void update_rider_map_sprite_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		reset_object_state_to_seven(object);
	else if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 5:
			reset_object_state_to_seven(object);
			break;
		case 3:
			set_player_state_five(object);
			break;
		case 1:
			set_player_state_from_flag_high(object);
			break;
		case 2:
			set_player_state_from_flag_low(object);
			break;
		case 4:
			reset_player_state_for_platform(object);
			break;
		case 6:
			skip_rider_collision_step();
			break;
		case 0:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			reset_sprite_state_and_velocities(object);
			break;
		case 8:
			set_player_state_38(object);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for state twenty on the rider, then dispatches to the handler for its current state (walk,
   fall, drift, ceiling, launch). */
void dispatch_rider_state_update(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	switch (OBJECT(rider)->step)
	{
	case 6:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_vertical_fall(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
		return;
	case 7:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_map_sprite_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
		return;
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_walk_on_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
		return;
	case 1:
		rider_drift_body_bump(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
		return;
	case 2:
		rider_drift_overhead_check(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
		return;
	case 3:
		*p_target_slot = update_object_drift_and_direction(*p_target_slot, rider);
		return;
	case 4:
		check_object_ceiling_drift(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
		return;
	case 5:
		update_enemy_drift_and_launch(rider, p_y_distance, p_target_slot);
		return;
	}
}

/* Checks the surface at the rider's position; with none, or kind 5, it resets to state seven, otherwise
   it snaps y to the surface, steps on, starts animation 16 and sets draw order 16 on the object and its
   next two blocks. */
void update_rider_walk_on_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		reset_object_state_to_seven(object);
	else
	{
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->animation = 0x10u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->draw_order = 0x10u;
		OBJECT(object + 0x80u)->draw_order = 0x10u;
		OBJECT(object + 0x100u)->draw_order = 0x10u;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Applies the rider's drift then checks for a body collision at the updated position. */
void rider_drift_body_bump(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	update_object_drift(rider);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	rider_check_body_bump(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
}

/* Applies the rider's drift then checks for an overhead obstacle, updating the low word of the output
   position. */
void rider_drift_overhead_check(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	update_object_drift(rider);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	rider_check_overhead_obstacle(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
}

/* Applies drift to the object's position and then updates its frame direction. */
uint32_t update_object_drift_and_direction(uint32_t count, uint32_t object)
{
	update_object_drift(object);
	return update_object_frame_direction(count, object);
}

/* Applies the object's drift movement and then checks for a ceiling collision above it, returning the
   collision tile and distance. */
void check_object_ceiling_drift(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	update_object_drift(object);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	check_object_ceiling_hit(x_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Updates the enemy's drift position and then launches it vertically if the launch flag is set, carrying
   back the speed and direction. */
void update_enemy_drift_and_launch(uint32_t enemy, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	update_object_drift(enemy);
	launch_object_vertical(enemy, p_speed, p_direction_vector);
}

/* Dispatches the rider's movement state to run-on-collision, dismount landing, fall and landing, or
   platform landing. */
void rider_movement_state_dispatch(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	switch (OBJECT(rider)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_run_on_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_rider_dismount_landing(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_rider_fall_and_landing(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	case 3:
		check_rider_surface_landing(x_position, tile_number, rider, 0u, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
		return;
	}
}

/* Checks the surface at the rider's position; with none, or kind 5, it resets to state seven, otherwise
   it snaps y to the surface, steps on, starts animation 11 and sets draw order 16 on the object and its
   next two blocks. */
void update_rider_run_on_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		reset_object_state_to_seven(object);
	else
	{
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->animation = 0xBu;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->draw_order = 0x10u;
		OBJECT(object + 0x80u)->draw_order = 0x10u;
		OBJECT(object + 0x100u)->draw_order = 0x10u;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks the surface at the rider's position (state seven when none or kind 5), snaps y to it and, once
   the animation has finished, steps on, keeps the rider's height divided by sixteen in action_time_byte
   and launches it at a fixed speed along angle zero. */
void check_rider_dismount_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_carry_out)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint32_t ignored = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_carry_out, &ground_found, &ignored_2);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		reset_object_state_to_seven(rider);
	else
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->y += *p_y_distance;
		if ((OBJECT(rider)->animation_flags & 4u) != 0u)
		{
			OBJECT(rider)->step++;
			OBJECT(rider)->animation_flags &= ~4u;
			OBJECT(rider + 0x80u)->animation_flags &= ~4u;
			OBJECT(rider)->action_time_byte = m68k_shift(M68K_ROR, (uint16_t)(OBJECT(rider)->y - 0x10u), 4u, 0u, 16);
			*p_collision_tile &= ~0xFFu;
			*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x480u;
			ground_distance_0_7 = *p_y_distance;
			*p_updated_x_position = set_object_direction_vector(*p_collision_tile, *p_y_distance, rider);
		}
	}
}

/* Clamps the rider's vertical speed. While rising it only updates its map direction; while falling it
   compares its height with the one kept in action_time_byte and, below it, looks for a surface and lands
   on it unless the kind is 5 (snap y, clear velocities, step on, draw order 32 on its three blocks). */
void check_rider_fall_and_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_carry_out)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	limit_object_fall_speed(rider);
	if ((int8_t)(uint8_t)(OBJECT(rider)->y_speed >> 8u) >= 0)
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_carry_out);
	else if (OBJECT(rider)->action_time_byte <= (uint8_t)m68k_shift(M68K_ROR, OBJECT(rider)->y, 4u, 0u, 16))
		updated_x_position = reset_part_priorities(updated_x_position, rider);
	else
	{
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		updated_x_position = x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_carry_out, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found && (uint8_t)probe_tile_kind_0_15 != 5u)
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(rider)->y += *p_y_distance;
			clear_object_velocities(rider);
			OBJECT(rider)->step++;
			OBJECT(rider)->draw_order = 0x20u;
			OBJECT(rider + 0x80u)->draw_order = 0x20u;
			OBJECT(rider + 0x100u)->draw_order = 0x20u;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for a tile landing under the rider and sets its state to match the surface type hit. */
void check_rider_surface_landing(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_object_tile_landing(x_position, y_position, tile_number, rider, sr_system, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
}

/* In its first step the rider starts animation 27 with no acceleration and is launched straight up at a
   low speed; afterwards it tests for a surface at a fixed height and, once it finds one, sets action 16
   with its state and velocities cleared. Does nothing if the rider enters state 20. */
void rider_jump_up_to_surface(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint16_t probe_offset_y = 0;
	uint32_t ignored = 0, left_caller = 0, object = 0, y_position = 0;

	probe_offset_y = 0x20u;
	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
	{
		probe_y_0_15 = probe_offset_y;
		return;
	}
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	update_rider_map_animations(x_position, probe_offset_y, tile_number, rider, p_collision_tile, p_speed, p_updated_x_position, &ignored, p_target_slot);
	if (OBJECT(rider)->step != 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position = probe_offset_y;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_speed, p_updated_x_position, &y_position, p_target_slot, &ground_found, &ignored_2);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
		{
			probe_y_0_15 = probe_offset_y;
			return;
		}
		OBJECT(rider)->action = 0x10u;
		probe_y_0_15 = probe_offset_y;
		clear_player_state_and_velocities(rider);
		return;
	}
	OBJECT(rider)->step++;
	OBJECT(rider)->animation = 0x1Bu;
	OBJECT(rider)->animation_flags = 0u;
	*p_collision_tile &= ~0xFFu;
	OBJECT(rider)->x_acceleration = 0;
	OBJECT(rider)->y_acceleration = 0;
	OBJECT(rider)->mirrored = 0u;
	OBJECT(rider)->target_angle = *p_collision_tile;
	*p_speed = 0x140u;
	ground_distance_0_7 = *p_speed;
	object = rider;
	probe_y_0_15 = probe_offset_y;
	*p_updated_x_position = set_sprite_direction_vector(*p_collision_tile, *p_speed, object);
}

/* In its first step the rider starts animation 28 with no acceleration and is launched straight down at
   a low speed; afterwards it looks for a surface at a fixed offset and, once found, mirrors it when its
   x is at least 256, sets action 6 and clears its state and velocities. Does nothing if the rider enters
   state 20. */
void rider_dismount_on_platform(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_sprite_direction, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint8_t mirrored = 0;
	uint16_t probe_offset_y = 0;
	uint32_t ignored = 0, left_caller = 0, object = 0, y_position = 0;

	probe_offset_y = 0xFF90u;
	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
	{
		probe_y_0_15 = probe_offset_y;
		return;
	}
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	update_rider_map_animations(x_position, probe_offset_y, tile_number, rider, p_collision_tile, p_y_distance, p_sprite_direction, &ignored, p_target_slot);
	if (OBJECT(rider)->step != 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_sprite_direction = (*p_sprite_direction & ~0xFFFFu) | x_position;
		fetch_x_offset_0_7 = *p_sprite_direction;
		y_position = probe_offset_y;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_sprite_direction, &y_position, p_target_slot, &ground_found, &ignored_2);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
		{
			probe_y_0_15 = probe_offset_y;
			return;
		}
		mirrored = 1u;
		if (OBJECT(rider)->x < 0x100u)
			mirrored = 0u;
		OBJECT(rider)->mirrored = mirrored;
		OBJECT(rider)->action = 6u;
		probe_y_0_15 = probe_offset_y;
		clear_player_state_and_velocities(rider);
		return;
	}
	OBJECT(rider)->step++;
	OBJECT(rider)->animation = 0x1Cu;
	OBJECT(rider)->animation_flags = 0u;
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x80u;
	OBJECT(rider)->x_acceleration = 0;
	OBJECT(rider)->y_acceleration = 0;
	OBJECT(rider)->mirrored = 0u;
	OBJECT(rider)->target_angle = *p_collision_tile;
	*p_y_distance = 0x140u;
	ground_distance_0_7 = *p_y_distance;
	object = rider;
	probe_y_0_15 = probe_offset_y;
	*p_sprite_direction = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object);
}

/* Unless the rider enters state 20, updates its map animations and then, by its step, lands it with
   land_object_and_apply_offset or resolves its collision with an offset through
   rider_collision_with_offset. */
void rider_map_animations_update(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
		switch (OBJECT(rider)->step)
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			land_object_and_apply_offset(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
			break;
		case 1:
			rider_collision_with_offset(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_out, p_target_slot);
			break;
		}
	}
}

/* Clears the object's velocities and checks the surface at its position; with none, or kind 5, it resets
   to state seven, otherwise it applies the surface object's position offset (apply_offset_to_position),
   snaps y, steps on and starts animation 12. */
void land_object_and_apply_offset(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t x_position_out = 0, y_position_2 = 0;

	clear_object_velocities(object);
	x_position_out = x_position;
	fetch_x_offset_0_7 = x_position_out;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_tile_result, p_y_distance, &x_position_out, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_result;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		reset_object_state_to_seven(object);
	else
	{
		*p_tile_result = (*p_tile_result & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position(*p_tile_result, object, *p_target_slot);
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->animation = 0xCu;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Probes the ground at the rider's position and applies the movement of a moving surface it stands on,
   then, once the rider's animation has raised its event flag, resolves the landing with
   resolve_object_collision_and_state. */
void rider_collision_with_offset(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_sprite_direction, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_collision_apply_offset(x_position, y_position, tile_number, rider, 0u, p_collision_tile, p_y_distance, p_sprite_direction, p_target_slot);
	if ((OBJECT(rider)->animation_flags & 4u) != 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		resolve_object_collision_and_state(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_sprite_direction, p_target_slot);
	}
}

/* Probes the ground under the object. With no hit it sets action 7; on a hit it snaps the object's y to
   the surface and picks the next action by the surface kind: action 3 or 4 by which way it faces, action
   2, action 1, action 38, action 11 riding a moving surface, a platform landing check, or nothing for
   kind 6. */
void resolve_object_collision_and_state(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint16_t x_position_2 = 0;
	uint32_t collision_adjusted_x = 0, y_position_2 = 0;

	collision_adjusted_x = x_position;
	fetch_x_offset_0_7 = collision_adjusted_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_adjusted_x, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		reset_object_state_to_seven(object);
	else
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 5:
			reset_object_state_to_seven(object);
			break;
		case 3:
			x_position_2 = second_probe_x_0_15 & 0xFFFFu;
			tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			check_enemy_platform_landing(x_position, y_position, x_position_2, tile_number, object, p_collision_tile, p_y_distance, &collision_adjusted_x, p_target_slot);
			break;
		case 1:
			set_player_state_from_flag_high(object);
			break;
		case 2:
			set_player_state_from_flag_low(object);
			break;
		case 4:
			reset_player_state_for_platform(object);
			break;
		case 6:
			skip_rider_collision_step();
			break;
		case 0:
		case 7:
		case 9:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			reset_sprite_state_and_velocities(object);
			break;
		case 8:
			set_player_state_38(object);
			break;
		case 10:
			set_player_state_11(object, *p_target_slot);
			break;
		}
	}
	*p_updated_x = (*p_updated_x & 0xFFFF0000u) | (collision_adjusted_x & 0xFFFFu);
}

/* Unless the rider's health ran out (it then goes to action 32), reads the map under the rider and, by
   step, either lands it with land_object_and_advance_step or runs rider_secondary_collision. */
void rider_landing_animations(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, p_target_slot);
		switch (OBJECT(rider)->step)
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			land_object_and_advance_step(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
			break;
		case 1:
			rider_secondary_collision(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
			break;
		}
	}
}

/* Stops the object and probes the ground. With no hit (or a kind 5 surface) it sets action 7; on a hit
   it steps on, snaps the object's y to the surface and starts animation 13. */
void land_object_and_advance_step(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t x_position_out = 0, y_position_2 = 0;

	clear_object_velocities(object);
	x_position_out = x_position;
	fetch_x_offset_0_7 = x_position_out;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_tile_result, p_y_distance, &x_position_out, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_result;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		reset_object_state_to_seven(object);
	else
	{
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->animation = 0xDu;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Resolves the rider's landing with resolve_object_collision_and_state, but only once the animation of
   its third sprite block has raised its event flag. */
void rider_secondary_collision(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_sprite_direction, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	if ((OBJECT(rider + 0x100u)->animation_flags & 4u) != 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		resolve_object_collision_and_state(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_sprite_direction, p_target_slot);
	}
}

/* Unless the rider's health ran out, runs its dismount by step: rider_dismount_direction,
   rider_dismount_reset, rider_dismount_clamp_and_check, and a landing check on the surface it comes down
   on (check_rider_surface_landing). */
void rider_dismount_handler(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	switch (OBJECT(rider)->step)
	{
	case 3:
		check_rider_surface_landing(x_position, tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 0:
		rider_dismount_direction(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		rider_dismount_reset(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		rider_dismount_clamp_and_check(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Starts the dismount: refreshes the rider's sprite priority from the map, steps on, starts animation
   14, mirrors it when it is on the right half of the screen and sets the draw order of its three sprite
   blocks to 0x40. */
void rider_dismount_direction(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_sprite_direction, uint32_t *p_target_slot)
{
	uint8_t mirrored = 0;
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_sprite_direction, p_target_slot);
	OBJECT(rider)->step++;
	OBJECT(rider)->animation = 0xEu;
	OBJECT(rider)->animation_flags = 0u;
	mirrored = 1u;
	if (OBJECT(rider)->x < 0x100u)
		mirrored = 0u;
	OBJECT(rider)->mirrored = mirrored;
	OBJECT(rider)->draw_order = 0x40u;
	OBJECT(rider + 0x80u)->draw_order = 0x40u;
	OBJECT(rider + 0x100u)->draw_order = 0x40u;
}

/* Once the animation has raised its event flag, steps on, refreshes the rider's sprite priority, clears
   the flag on its first two blocks and launches the rider straight up at speed 0x640 under gravity. */
void rider_dismount_reset(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_sprite_direction, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0;

	if ((OBJECT(rider)->animation_flags & 4u) == 0u)
		return;
	OBJECT(rider)->step++;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, p_target_slot);
	OBJECT(rider)->animation_flags &= ~4u;
	OBJECT(rider + 0x80u)->animation_flags &= ~4u;
	*p_collision_tile &= ~0xFFu;
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x640u;
	ground_distance_0_7 = *p_y_distance;
	*p_sprite_direction = set_object_direction_vector(*p_collision_tile, *p_y_distance, rider);
}

/* Limits the rider's fall speed, refreshes its sprite priority and, while it is falling, probes the
   ground; on landing it snaps to the surface, stops, steps on, clears the animation event flag on its
   first two blocks and sets the draw order of its three blocks to 0x20. */
void rider_dismount_clamp_and_check(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_sprite_direction, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t landing_x_position = 0, y_position_2 = 0;

	limit_object_fall_speed(rider);
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &landing_x_position, p_target_slot);
	if ((int8_t)(uint8_t)(OBJECT(rider)->y_speed >> 8u) < 0)
	{
		landing_x_position = x_position;
		fetch_x_offset_0_7 = landing_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &landing_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found && (uint8_t)probe_tile_kind_0_15 != 5u)
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(rider)->y += *p_y_distance;
			clear_object_velocities(rider);
			OBJECT(rider)->step++;
			OBJECT(rider)->animation_flags &= ~4u;
			OBJECT(rider + 0x80u)->animation_flags &= ~4u;
			OBJECT(rider)->draw_order = 0x20u;
			OBJECT(rider + 0x80u)->draw_order = 0x20u;
			OBJECT(rider + 0x100u)->draw_order = 0x20u;
		}
	}
	*p_sprite_direction = (*p_sprite_direction & 0xFFFF0000u) | (landing_x_position & 0xFFFFu);
}

/* Unused: Once the rider's animation has raised its event flag, runs check_rider_surface_landing. */
void rider_check_surface_landing_if_flagged(uint8_t x_position, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t rider, uint8_t sr_system)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if ((OBJECT(rider)->animation_flags & 4u) == 0u)
		return;
	check_rider_surface_landing(x_position, tile_number, rider, sr_system, &collision_tile, &y_distance, &ignored, &ignored_2);
}

/* Unless the rider's health ran out, refreshes its sprite priority from the map and, by step, either
   lands it (land_object_and_store_surface_kind) or probes the ground and applies a moving surface's
   offset (check_collision_apply_state). */
void rider_landing_collision_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		switch (OBJECT(object)->step)
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			land_object_and_store_surface_kind(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_output_target_slot);
			break;
		case 1:
			check_collision_apply_state(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_output_target_slot);
			break;
		}
	}
}

/* Probes the ground. With no hit (or a kind 5 surface) it sets action 7; on a hit it keeps the surface
   kind in the next block's link, applies a moving surface's offset, steps on, snaps the object's y to
   the surface and starts animation 18. */
void land_object_and_store_surface_kind(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t x_position_out = 0, y_position_2 = 0;

	x_position_out = x_position;
	fetch_x_offset_0_7 = x_position_out;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_tile_result, p_y_distance, &x_position_out, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_result;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		OBJECT(object)->action = 7u;
		OBJECT(object)->step = 0u;
	}
	else
	{
		OBJECT(object + 0x80u)->link = (OBJECT(object + 0x80u)->link & 0xFFFFFFu) | ((probe_tile_kind_0_15 & 0xFFu) << 24u);
		OBJECT(object)->sub_step = 0u;
		*p_tile_result = (*p_tile_result & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position(*p_tile_result, object, *p_target_slot);
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->animation = 0x12u;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Probes the ground at the object's position and applies a moving surface's offset, then by its second
   step either pushes it sideways (apply_object_jump_push) or ends its action
   (clear_player_state_on_flag). */
void check_collision_apply_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x, p_target_slot);
	switch (OBJECT(object)->sub_step)
	{
	case 0:
		apply_object_jump_push(object);
		return;
	case 1:
		clear_player_state_on_flag(object);
		return;
	}
}

/* Once the animation has raised its event flag, pushes the object 0x18 along x (negated when mirrored),
   steps its second step on, clears the flag on its three blocks and, by the surface kind kept in the
   next block's link, shifts its y by 0x18 one way or the other. */
void apply_object_jump_push(uint32_t object)
{
	uint8_t link = 0;
	uint16_t push_offset = 0, push_step = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	push_offset = 0x18u;
	probe_x_8_15 = 0x18u;
	if (OBJECT(object)->mirrored != 0u)
	{
		push_offset = (uint16_t)(0u - push_offset);
		probe_x_8_15 = push_offset;
	}
	OBJECT(object)->x += push_offset;
	OBJECT(object)->sub_step++;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	link = (uint8_t)(OBJECT(object + 0x80u)->link >> 24u);
	probe_tile_kind_0_15 = link;
	if (link == 1u)
	{
		push_step = 0x18u;
		if (OBJECT(object)->mirrored != 0u)
			push_step = (uint16_t)(0u - push_step);
		OBJECT(object)->y += push_step;
		probe_x_8_15 = push_step;
		return;
	}
	if (link != 2u)
		return;
	push_step = 0xFFE8u;
	if (OBJECT(object)->mirrored != 0u)
		push_step = (uint16_t)(0u - push_step);
	OBJECT(object)->y += push_step;
	probe_x_8_15 = push_step;
}

/* Once the animation has raised its event flag, restarts the step when the object is in action 11; in
   any other action it returns to action 0 with its step and velocities cleared. */
void clear_player_state_on_flag(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	if (OBJECT(object)->action == 0xBu)
	{
		OBJECT(object)->step = 0u;
		return;
	}
	OBJECT(object)->action = 0u;
	clear_player_state_and_velocities(object);
}

/* Unless the rider's health ran out, reads the map under the rider and, by step, either resets its
   motion (advance_step_and_set_animation_1) or processes its child state (process_object_child_state). */
void rider_state_twenty_update(uint32_t object, uint32_t *p_spawn_result, uint32_t *p_y_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_target_slot)
{
	uint32_t y_position = *p_y_position;
	uint16_t y_position_2 = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		*p_spawn_result = (*p_spawn_result & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position_2 = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(*p_spawn_result, y_position_2, y_position, object, p_collision_tile, p_y_distance, p_target_slot, &ignored, p_output_target_slot);
		switch (OBJECT(object)->step)
		{
		case 0:
			advance_step_and_set_animation_1(object);
			break;
		case 1:
			process_object_child_state(object, p_spawn_result, &y_position, p_collision_tile, p_y_distance, p_target_slot, p_output_target_slot);
			break;
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Limits the rider's fall speed and, while it is falling, probes the ground; on a hit it stops, starts
   animation 29, steps on, sets attack 0x60 and updates its combat bits (it can no longer be hit, bit 4
   set). */
void check_rider_ground_collision(uint32_t tile_number, uint32_t rider, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_carry_flag)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t y_position = 0;

	limit_object_fall_speed(rider);
	if (OBJECT(rider)->y_speed >= 0)
		return;
	*p_x_position = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	y_position = 0xFFDFu;
	check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_x_position, &y_position, p_carry_flag, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_line;
	if (ground_found == 0u)
	{
		return;
	}
	clear_object_velocities(rider);
	OBJECT(rider)->animation = 0x1Du;
	OBJECT(rider)->animation_flags = 0u;
	OBJECT(rider)->step++;
	OBJECT(rider)->attack = 0x60u;
	OBJECT(rider)->combat &= 0x7Fu;
	OBJECT(rider)->combat |= 0x10u;
}

/* Sets the enemy's attack to 0x60, combat bit 4 and state 1; while its animation event flag is clear it
   also starts the action timer at 0xB4 and steps on. */
void set_enemy_attack_and_start_timer(uint32_t enemy)
{
	OBJECT(enemy)->attack = 0x60u;
	OBJECT(enemy)->combat |= 0x10u;
	OBJECT(enemy)->state = 1u;
	if ((OBJECT(enemy)->animation_flags & 4u) == 0u)
	{
		OBJECT(enemy)->action_time_byte = 0xB4u;
		OBJECT(enemy)->step++;
	}
}

/* Sets the enemy's attack to 0x60, combat bit 4 and state 1, then counts its action timer down; when it
   runs out it sets a new action time of 0x3F, steps on and clears combat bit 4. */
void enemy_step_timer_update(uint32_t enemy)
{
	uint8_t action_time_byte = 0;

	OBJECT(enemy)->attack = 0x60u;
	OBJECT(enemy)->combat |= 0x10u;
	OBJECT(enemy)->state = 1u;
	action_time_byte = OBJECT(enemy)->action_time_byte;
	OBJECT(enemy)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
	{
		OBJECT(enemy)->action_time = 0x3Fu;
		OBJECT(enemy)->step++;
		OBJECT(enemy)->combat &= 0xEFu;
	}
}

/* Script command: reads the enemy's direction, draw order, action and speed from the script arguments,
   mirrors it when it is on the right half of the screen, sets the angle, target angle, aim angle and
   draw order of all its parts, and moves the script on. */
void enemy_init_from_data(uint32_t enemy, uint32_t *p_direction, uint32_t *p_count)
{
	uint8_t draw_order = 0;
	uint32_t mirrored = 0, object = 0, script_data_cursor = 0;
	uint16_t remaining_parts = 0;

	mirrored = 0u;
	probe_x_8_15 = 0u;
	if (OBJECT(enemy)->x >= 0x100u)
		mirrored = mirrored ^ 1u;
	script_data_cursor = script_arguments + 1u;
	OBJECT(enemy)->mirrored = mem_read8(script_arguments);
	OBJECT(enemy)->mirrored = mirrored;
	*p_direction = SCRIPT_ARGUMENT_WORD_8(script_data_cursor);
	script_data_cursor++;
	draw_order = SCRIPT_ARGUMENT_WORD_8(script_data_cursor);
	script_data_cursor++;
	OBJECT(enemy)->action = SCRIPT_ARGUMENT_WORD_8(script_data_cursor);
	script_data_cursor++;
	script_arguments = script_data_cursor + 2u;
	OBJECT(enemy)->speed = SCRIPT_ARGUMENT_WORD(script_data_cursor);
	fetch_x_offset_16_31 = 0u;
	*p_count = OBJECT(enemy)->parts;
	*p_count = (uint16_t)(*p_count - 1u);
	object = enemy;
	do
	{
		OBJECT(object)->angle = *p_direction;
		OBJECT(object)->target_angle = *p_direction;
		OBJECT(object)->aim_angle = *p_direction;
		OBJECT(object)->draw_order = draw_order;
		remaining_parts = *p_count - 1u;
		*p_count = remaining_parts;
		object += 0x80u;
	} while (remaining_parts != 0xFFFFu);
	OBJECT(enemy)->script_position++;
	object_script_continue |= 1u;
	probe_y_0_15 = draw_order;
	fetch_x_offset_0_7 = *p_count;
}

/* Dispatches the object's step handler by index to Chief Scalpem init, brother death, brother handler,
   or the empty handler. */
uint32_t dispatch_step_handler(uint32_t return_value, uint16_t handler_index, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(chief_scalpem_states, 0x8u + (uint32_t)(int16_t)handler_index);
	switch (jump_target)
	{
	case initialise_chief_scalpem_boss_ADDRESS:
		return initialise_chief_scalpem_boss(object);
	case trigger_brother_death_ADDRESS:
		trigger_brother_death(object);
		return return_value;
	case step_brother_handler_ADDRESS:
		step_brother_handler(object);
		return return_value;
	case enemy_step_handler_empty_ADDRESS:
		enemy_step_handler_empty();
		return return_value;
	}
	unreachable();
}

/* Initialises Chief Scalpem as the boss by loading his object data, setting his direction, and starting
   his appearance sequence. */
uint32_t initialise_chief_scalpem_boss(uint32_t boss)
{
	uint32_t boss_part_table = 0, ignored = 0, parts_remaining = 0;

	shared_object = boss;
	OBJECT(boss)->animations = chief_scalpem_first_animation_ADDRESS;
	shared_object = boss;
	boss_active = 1u;
	boss_part_table = chief_scalpem_parts_ADDRESS;
	load_object_data_from_table(boss, &parts_remaining, &ignored, &boss_part_table);
	set_boss_health_by_player_count(boss, boss_part_table);
	OBJECT(boss)->sub_step = 0u;
	OBJECT(boss)->state++;
	start_boss_appearance(boss);
	return parts_remaining;
}

/* Starts a Smith brother's death: steps its state back, sets boss_defeated and boss_death_cleanup, moves
   the scene on, sets action 4, queues two sounds and runs step_brother_handler. */
void trigger_brother_death(uint32_t brother)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0;

	OBJECT(brother)->state--;
	boss_death_cleanup = 1u;
	boss_defeated = 1u;
	scene_step++;
	OBJECT(brother)->action = 4u;
	OBJECT(brother)->step = 0u;
	OBJECT(brother)->link &= 0xFFFFFFu;
	sound_byte = 0xFEu;
	queue_or_play_sound(sound_byte, 0u);
	sound_byte = 9u;
	queue_or_play_sound(sound_byte, ignored);
	step_brother_handler(brother);
}

/* Steps the Smith brothers' main handler, updating the spawner timer when active, ticking the entry
   timer, and running the empty step handler. */
void step_brother_handler(uint32_t brother)
{
	uint8_t sound_number = 0;
	uint32_t entity = 0;

	if (OBJECT(brother)->action == 1u)
	{
		entity = brother + 0x80u;
		process_entity_hit(entity);
	}
	sound_number = 0x90u;
	tick_boss_entry_timer(sound_number, brother);
	enemy_step_handler_empty();
}

/* A handler for the enemy step state that does nothing. */
void enemy_step_handler_empty(void)
{
}
