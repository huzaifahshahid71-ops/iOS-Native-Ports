/**
 *    Name:        objects/shots.c
 *    Description: the bullets, dynamite and other shots
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Dispatches the shot's environment collision by its sub-state: ground hit, platform collision, or
   explosion hit on an enemy. */
void shot_environment_collision_check(uint16_t y_position, uint32_t tile_number, uint32_t shot, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_new_y_position, uint32_t *p_target_slot)
{
	uint16_t speed = 0, vertical_speed = 0, y_position_2 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(shot, left_caller);
	if (left_caller != 0u)
		return;
	y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position_2 = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(y_position, y_position_2, tile_number, shot, p_collision_tile, p_collision_distance, p_new_y_position, p_target_slot);
	switch (OBJECT(shot)->step)
	{
	case 0:
		y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		speed = probe_y_0_15 & 0xFFFFu;
		check_shot_ground_hit(y_position, speed, tile_number, shot, p_collision_tile, p_collision_distance, p_new_y_position, p_target_slot);
		return;
	case 1:
		y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		speed = probe_y_0_15 & 0xFFFFu;
		vertical_speed = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_shot_platform_collision(y_position, speed, vertical_speed, tile_number, shot, p_collision_tile, p_collision_distance, p_new_y_position, p_target_slot);
		return;
	case 2:
		y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position_2 = probe_y_0_15 & 0xFFFFu;
		check_explosion_hit_enemy(y_position, y_position_2, tile_number, shot, p_collision_tile, p_collision_distance, p_new_y_position, p_target_slot);
		return;
	}
}

/* Checks the shot against the ground: with none it sets action 7 and stops it, otherwise it snaps it to
   the surface, advances its step, starts animation 5 and bounces it up at speed 0x640 in direction 8
   (mirrored when its angle is negative). */
void check_shot_ground_hit(uint16_t direction, uint16_t speed, uint32_t tile_number, uint32_t shot, uint32_t *p_tile_result, uint32_t *p_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t object = 0, y_position = 0;

	*p_y_position = (*p_y_position & ~0xFFFFu) | direction;
	fetch_x_offset_0_7 = *p_y_position;
	y_position = speed;
	check_sprite_collision(tile_number, shot, 0u, p_tile_result, p_distance, p_y_position, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_result;
	if (ground_found)
	{
		OBJECT(shot)->step++;
		*p_distance = (*p_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(shot)->y += *p_distance;
		OBJECT(shot)->animation = 5u;
		OBJECT(shot)->animation_flags = 0u;
		*p_tile_result = (*p_tile_result & ~0xFFu) | 8u;
		if ((int8_t)OBJECT(shot)->angle < 0)
			*p_tile_result = (*p_tile_result & ~0xFFu) | (uint8_t)(0u - *p_tile_result);
		OBJECT(shot)->x_acceleration = 0;
		OBJECT(shot)->y_acceleration = -0x40;
		*p_distance = (*p_distance & ~0xFFFFu) | 0x640u;
		ground_distance_0_7 = *p_distance;
		object = shot;
		*p_y_position = set_sprite_direction_vector(*p_tile_result, *p_distance, object);
		return;
	}
	OBJECT(shot)->action = 7u;
	OBJECT(shot)->step = 0u;
	OBJECT(shot)->x_acceleration = 0;
	OBJECT(shot)->x_speed = 0;
	OBJECT(shot)->y_acceleration = 0;
	OBJECT(shot)->y_speed = 0;
}

/* While the shot is falling (y_speed negative, capped at minus 0x700), checks the ground at its
   position: a wall tile of kind 3 stops its x_speed, and on landing it snaps to the surface, stops all
   movement, advances its step and sets flag 0x40 (stop drifting) on the part two slots on. */
void check_shot_platform_collision(uint16_t direction, uint16_t speed, uint16_t vertical_speed, uint32_t tile_number, uint32_t shot, uint32_t *p_tile_result, uint32_t *p_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t y_position = *p_y_position;
	uint32_t ground_found = 0, ignored_2 = 0;
	uint32_t ignored = 0, vertical_speed_snapshot = 0, y_position_2 = 0;
	uint16_t stack = 0;

	if (OBJECT(shot)->y_speed < -0x700)
	{
		OBJECT(shot)->y_speed = -0x700;
		OBJECT(shot)->y_acceleration = 0;
	}
	if (OBJECT(shot)->y_speed < 0)
	{
		vertical_speed_snapshot = vertical_speed;
		fetch_x_offset_0_7 = vertical_speed_snapshot;
		y_position_2 = (uint16_t)tile_number;
		check_sprite_collision(tile_number, shot, 0u, p_tile_result, p_distance, &vertical_speed_snapshot, &y_position_2, &ignored, &ground_found, &ignored_2);
		if (ground_found && (uint8_t)*p_tile_result == 3u)
			OBJECT(shot)->x_speed = 0;
		y_position = direction;
		fetch_x_offset_0_7 = y_position;
		y_position_2 = speed;
		probe_tile_number_8_15 = tile_number;
		check_sprite_collision(tile_number, shot, 0u, p_tile_result, p_distance, &y_position, &y_position_2, p_target_slot, &ground_found, &ignored_2);
		probe_tile_kind_0_15 = *p_tile_result;
		if (ground_found)
		{
			if ((uint8_t)probe_tile_kind_0_15 != 3u)
			{
				*p_distance = (*p_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(shot)->y += *p_distance;
				OBJECT(shot)->x_acceleration = 0;
				OBJECT(shot)->x_speed = 0;
				OBJECT(shot)->y_acceleration = 0;
				OBJECT(shot)->y_speed = 0;
				OBJECT(shot)->step++;
				OBJECT(shot + 0x100u)->flags |= 0x40u;
			}
			else
			{
				*p_distance = (*p_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				stack = *p_distance;
				y_position = direction;
				fetch_x_offset_0_7 = y_position;
				y_position_2 = (uint16_t)(speed - 8u);
				probe_tile_number_8_15 = tile_number;
				check_sprite_collision(tile_number, shot, 0u, p_tile_result, p_distance, &y_position, &y_position_2, p_target_slot, &ground_found, &ignored_2);
				probe_tile_kind_0_15 = *p_tile_result;
				if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
				{
					*p_distance = (*p_distance & ~0xFFFFu) | stack;
					ground_distance_0_7 = *p_distance;
					*p_distance = (*p_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(shot)->y += *p_distance;
					OBJECT(shot)->x_acceleration = 0;
					OBJECT(shot)->x_speed = 0;
					OBJECT(shot)->y_acceleration = 0;
					OBJECT(shot)->y_speed = 0;
					OBJECT(shot)->step++;
					OBJECT(shot + 0x100u)->flags |= 0x40u;
				}
				else
				{
					*p_distance = (*p_distance & ~0xFFFFu) | stack;
					ground_distance_0_7 = *p_distance;
				}
			}
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks the enemy against the ground; with none it sets action 7 and stops it, otherwise it snaps it to
   the surface and sets its action by the tile kind: the special state for kind 8, action 0xF for kind 4
   and action 0xE for the rest. */
void check_explosion_hit_enemy(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_result_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t result_y_position = 0, y_position_2 = 0;

	result_y_position = x_position;
	fetch_x_offset_0_7 = result_y_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &result_y_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		OBJECT(enemy)->action = 7u;
		OBJECT(enemy)->step = 0u;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy)->y_acceleration = 0;
		OBJECT(enemy)->y_speed = 0;
	}
	else
	{
		*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->y += *p_collision_distance;
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 8:
			enemy_set_special_state(enemy);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 5:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_enemy_action_fourteen(enemy);
			break;
		case 4:
			set_enemy_type_fifteen(enemy);
			break;
		}
	}
	*p_result_y_position = (*p_result_y_position & 0xFFFF0000u) | (result_y_position & 0xFFFFu);
}

/* Sets the object's action to 0xE, resets its step to 0 and stops all its movement. */
void set_enemy_action_fourteen(uint32_t object)
{
	OBJECT(object)->action = 0xEu;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's action to 0xF, resets its step to 0 and stops all its movement. */
void set_enemy_type_fifteen(uint32_t object)
{
	OBJECT(object)->action = 0xFu;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Checks for a light explosion's map collision then dispatches to the light hit, platform drift, or
   damage check based on the enemy's hit phase. */
void check_light_explosion_hit(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_result_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
	switch (OBJECT(enemy)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_explosion_hit_enemy_light(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
		return;
	case 1:
		check_shot_platform_drift(x_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
		return;
	case 2:
		check_explosion_damage(x_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
		return;
	}
}

/* Checks for a sprite collision and on a hit launches the enemy upward at speed 0x640 in a direction
   derived from the collision tile, facing left or right. */
void check_explosion_hit_enemy_light(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_result_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t object = 0, y_position_2 = 0;

	*p_result_y_position = (*p_result_y_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_result_y_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, p_result_y_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found)
	{
		OBJECT(enemy)->step++;
		*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->y += *p_collision_distance;
		OBJECT(enemy)->animation = 0x16u;
		OBJECT(enemy)->animation_flags = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 8u;
		if ((int8_t)OBJECT(enemy)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->y_acceleration = -0x40;
		*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | 0x640u;
		ground_distance_0_7 = *p_collision_distance;
		object = enemy;
		*p_result_y_position = set_sprite_direction_vector(*p_collision_tile, *p_collision_distance, object);
		return;
	}
	OBJECT(enemy)->action = 7u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
}

/* Applies enemy drift then checks whether the shot collides with a platform or solid tile and adjusts
   its position accordingly. */
void check_shot_platform_drift(uint16_t direction, uint32_t tile_number, uint32_t shot, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t speed = 0, vertical_speed = 0;

	update_enemy_drift(shot);
	direction = (direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	speed = probe_y_0_15 & 0xFFFFu;
	vertical_speed = second_probe_x_0_15 & 0xFFFFu;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	check_shot_platform_collision(direction, speed, vertical_speed, tile_number, shot, p_collision_tile, p_collision_distance, p_y_position, p_target_slot);
}

/* Unless flag 0x40 of the part two slots on blocks it, moves that part's sprite_x and sprite_y by minus
   the scroll movement of layer A, or of layer B when the object's contact_mask bit 0x20 is set, so the
   enemy's sprite follows the scrolling layer. */
void update_enemy_drift(uint32_t object)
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

/* Checks whether an explosion at the given position hits an enemy, updating the enemy's hit state or
   resetting its animation fields. */
void check_explosion_damage(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_result_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_explosion_hit_enemy(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
}

/* Checks for a heavy explosion's map collision then dispatches to the heavy hit, foot ground, or body
   hit check based on the enemy's hit phase. */
void check_heavy_explosion_hit(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_result_y_position, uint32_t *p_target_slot)
{
	uint16_t new_y = 0, old_x = 0, y = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
	switch (OBJECT(enemy)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_explosion_hit_enemy_heavy(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
		return;
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		new_y = probe_y_0_15 & 0xFFFFu;
		old_x = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_enemy_foot_ground(x_position, new_y, old_x, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y = probe_y_0_15 & 0xFFFFu;
		check_enemy_body_hit(x_position, y, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
		return;
	}
}

/* Checks for a sprite collision and on a hit launches the enemy upward at speed 0x480 in a direction
   derived from the collision tile, facing left or right. */
void check_explosion_hit_enemy_heavy(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_result_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t object = 0, y_position_2 = 0;

	*p_result_y_position = (*p_result_y_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_result_y_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, p_result_y_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found)
	{
		OBJECT(enemy)->step++;
		*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->y += *p_collision_distance;
		OBJECT(enemy)->animation = 6u;
		OBJECT(enemy)->animation_flags = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0xCu;
		if ((int8_t)OBJECT(enemy)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->y_acceleration = -0x40;
		*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | 0x480u;
		ground_distance_0_7 = *p_collision_distance;
		object = enemy;
		*p_result_y_position = set_sprite_direction_vector(*p_collision_tile, *p_collision_distance, object);
		return;
	}
	OBJECT(enemy)->action = 7u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
}

/* While the enemy is falling (y_speed negative, capped at minus 0x700), checks the ground at its feet: a
   wall tile of kind 3 stops its x_speed, and on landing it snaps to the surface, stops all movement and
   advances its step. */
void check_enemy_foot_ground(uint16_t new_x, uint16_t new_y, uint16_t old_x, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile, uint32_t *p_distance, uint32_t *p_final_y, uint32_t *p_target_slot)
{
	uint32_t final_y = *p_final_y;
	uint32_t ground_found = 0, ignored_2 = 0;
	uint32_t horizontal_offset_snapshot = 0, ignored = 0, y_position = 0;
	uint16_t stack = 0;

	if (OBJECT(enemy)->y_speed < -0x700)
	{
		OBJECT(enemy)->y_speed = -0x700;
		OBJECT(enemy)->y_acceleration = 0;
	}
	if (OBJECT(enemy)->y_speed < 0)
	{
		horizontal_offset_snapshot = old_x;
		fetch_x_offset_0_7 = horizontal_offset_snapshot;
		y_position = (uint16_t)tile_number;
		check_sprite_collision(tile_number, enemy, 0u, p_tile, p_distance, &horizontal_offset_snapshot, &y_position, &ignored, &ground_found, &ignored_2);
		if (ground_found && (uint8_t)*p_tile == 3u)
			OBJECT(enemy)->x_speed = 0;
		final_y = new_x;
		fetch_x_offset_0_7 = final_y;
		y_position = new_y;
		probe_tile_number_8_15 = tile_number;
		check_sprite_collision(tile_number, enemy, 0u, p_tile, p_distance, &final_y, &y_position, p_target_slot, &ground_found, &ignored_2);
		probe_tile_kind_0_15 = *p_tile;
		if (ground_found)
		{
			if ((uint8_t)probe_tile_kind_0_15 != 3u)
			{
				*p_distance = (*p_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(enemy)->y += *p_distance;
				OBJECT(enemy)->x_acceleration = 0;
				OBJECT(enemy)->x_speed = 0;
				OBJECT(enemy)->y_acceleration = 0;
				OBJECT(enemy)->y_speed = 0;
				OBJECT(enemy)->step++;
			}
			else
			{
				*p_distance = (*p_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				stack = *p_distance;
				final_y = new_x;
				fetch_x_offset_0_7 = final_y;
				y_position = (uint16_t)(new_y - 8u);
				probe_tile_number_8_15 = tile_number;
				check_sprite_collision(tile_number, enemy, 0u, p_tile, p_distance, &final_y, &y_position, p_target_slot, &ground_found, &ignored_2);
				probe_tile_kind_0_15 = *p_tile;
				if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
				{
					*p_distance = (*p_distance & ~0xFFFFu) | stack;
					ground_distance_0_7 = *p_distance;
					*p_distance = (*p_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(enemy)->y += *p_distance;
					OBJECT(enemy)->x_acceleration = 0;
					OBJECT(enemy)->x_speed = 0;
					OBJECT(enemy)->y_acceleration = 0;
					OBJECT(enemy)->y_speed = 0;
					OBJECT(enemy)->step++;
				}
				else
				{
					*p_distance = (*p_distance & ~0xFFFFu) | stack;
					ground_distance_0_7 = *p_distance;
				}
			}
		}
	}
	*p_final_y = (*p_final_y & 0xFFFF0000u) | (final_y & 0xFFFFu);
}

/* Checks the enemy's body for a surface hit, resets its state when no hit is found, or changes its type
   based on the tile. */
void check_enemy_body_hit(uint16_t x, uint16_t y, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile, uint32_t *p_distance, uint32_t *p_final_y, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t final_y = 0, y_position = 0;

	final_y = x;
	fetch_x_offset_0_7 = final_y;
	y_position = y;
	check_sprite_collision(tile_number, enemy, 0u, p_tile, p_distance, &final_y, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile;
	if (ground_found == 0u)
	{
		OBJECT(enemy)->action = 7u;
		OBJECT(enemy)->step = 0u;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy)->y_acceleration = 0;
		OBJECT(enemy)->y_speed = 0;
	}
	else
	{
		*p_distance = (*p_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->y += *p_distance;
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 8:
			enemy_set_special_state(enemy);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 5:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_enemy_action_fourteen(enemy);
			break;
		case 4:
			set_enemy_type_fifteen(enemy);
			break;
		}
	}
	*p_final_y = (*p_final_y & 0xFFFF0000u) | (final_y & 0xFFFFu);
}

/* Disables the object five slots on (offset 0x280) from the player when it holds part_animation 6 and is
   active: its part_animation, flags and contact_mask are cleared. */
void clear_player_shot_type_a(uint32_t object)
{
	uint32_t object_2 = 0;

	object_2 = object + 0x280u;
	if (OBJECT(object_2)->part_animation == 6u)
	{
		if (OBJECT(object_2)->flags != 0u)
		{
			OBJECT(object_2)->part_animation = 0u;
			OBJECT(object_2)->flags = 0u;
			OBJECT(object_2)->contact_mask = 0u;
		}
	}
}

/* Disables the object three slots on (offset 0x180) from the player when it holds part_animation 8 and
   is active: its part_animation, flags and contact_mask are cleared. */
void clear_player_shot_type_b(uint32_t object)
{
	uint32_t object_2 = 0;

	object_2 = object + 0x180u;
	if (OBJECT(object_2)->part_animation == 8u && OBJECT(object_2)->flags != 0u)
	{
		OBJECT(object_2)->part_animation = 0u;
		OBJECT(object_2)->flags = 0u;
		OBJECT(object_2)->contact_mask = 0u;
	}
}

/* Finds a free slot in the player's projectile group, loads sprite data into it, positions it relative
   to the player with a directional offset, and initialises its state as a new projectile. */
void spawn_player_projectile_attack(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_projectile)
{
	uint32_t no_free_slot = 0;
	uint16_t facing_offset = 0, x = 0, y = 0;
	uint32_t object = 0, player_object = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_free_player_part_slot(player, p_count, p_projectile, &no_free_slot);
	if (no_free_slot == 0u)
	{
		clear_object_block(*p_projectile);
		stack = player;
		player_object = *p_projectile;
		sprite_data_source = sprite_stream_0674da_ADDRESS;
		load_player_sprite_data(player_object, sprite_data_source, p_sprite_index, p_sprite_flags);
		object = stack;
		x = OBJECT(object)->x;
		y = OBJECT(object)->y;
		facing_offset = 8u;
		second_probe_x_0_15 = 8u;
		if ((OBJECT(object)->health & 0x10u) == 0u)
		{
			facing_offset = (uint16_t)(0u - facing_offset);
			second_probe_x_0_15 = facing_offset;
		}
		OBJECT(*p_projectile)->x = x + facing_offset;
		OBJECT(*p_projectile)->y = y;
		OBJECT(*p_projectile)->flags = 0x91u;
		OBJECT(*p_projectile)->sprite_zoom_y = 0x40u;
		OBJECT(*p_projectile)->sprite_zoom_x = 0x40u;
		OBJECT(*p_projectile)->part_animation = 1u;
		OBJECT(*p_projectile)->parts = 1u;
		OBJECT(*p_projectile)->draw_order = OBJECT(object)->draw_order;
	}
}

/* When the player state is below six, clears a projectile slot, checks the screen boundary, and
   positions a player projectile relative to the player. */
void spawn_player_shot_type_a(uint32_t player, uint32_t *p_tile_value, uint32_t *p_sprite_flags, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_offset, uint32_t *p_projectile)
{
	uint32_t screen_y = *p_screen_y;
	uint32_t offset = *p_offset;
	uint32_t inside_zone = 0;
	uint32_t sprite_data = 0;

	if (OBJECT(player)->parts < 6u)
	{
		*p_projectile = player + 0x280u;
		clear_object_block(*p_projectile);
		OBJECT(*p_projectile)->sprite_zoom_y = 0x40u;
		OBJECT(*p_projectile)->sprite_zoom_x = 0x40u;
		OBJECT(*p_projectile)->part_animation = 6u;
		screen_y = 0u;
		fetch_x_offset_0_7 = 0u;
		offset = OBJECT(player + 0x80u)->tile_position;
		check_screen_boundary(player, p_tile_value, p_threshold, &screen_y, &offset, &inside_zone);
		probe_tile_number_8_15 = *p_tile_value;
		if (inside_zone)
		{
			*p_tile_value = (*p_tile_value & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			OBJECT(player + 0x80u)->box_offset_y = *p_tile_value;
			OBJECT(player)->terrain_flags = *p_tile_value;
			OBJECT(*p_projectile)->link &= 0xFFFFu;
			OBJECT(*p_projectile)->link = (OBJECT(*p_projectile)->link & 0xFFFF0000u) | 0x18u;
			sprite_data = sprite_stream_0678a8_ADDRESS;
			position_player_shot_relative(player, sprite_data, *p_projectile, p_tile_value, p_sprite_flags);
		}
		else
		{
			OBJECT(*p_projectile)->link = (OBJECT(*p_projectile)->link & 0xFFFFu) | 0x280000u;
			OBJECT(*p_projectile)->link = (OBJECT(*p_projectile)->link & 0xFFFF0000u) | 0x18u;
			sprite_data = sprite_stream_0676cc_ADDRESS;
			position_player_shot_relative(player, sprite_data, *p_projectile, p_tile_value, p_sprite_flags);
		}
	}
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
	*p_offset = (*p_offset & 0xFFFF0000u) | (offset & 0xFFFFu);
}

/* When the player state is below four, clears a projectile slot with larger dimensions, checks the
   screen boundary, and positions a player projectile relative to the player. */
void spawn_player_shot_type_b(uint32_t player, uint32_t *p_tile_value, uint32_t *p_sprite_flags, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_offset, uint32_t *p_projectile)
{
	uint32_t screen_y = *p_screen_y;
	uint32_t offset = *p_offset;
	uint32_t inside_zone = 0;
	uint32_t sprite_data = 0;

	if (OBJECT(player)->parts < 4u)
	{
		*p_projectile = player + 0x180u;
		clear_object_block(*p_projectile);
		OBJECT(*p_projectile)->part_animation = 8u;
		screen_y = 0u;
		fetch_x_offset_0_7 = 0u;
		offset = 0xFFE7u;
		check_screen_boundary(player, p_tile_value, p_threshold, &screen_y, &offset, &inside_zone);
		probe_tile_number_8_15 = *p_tile_value;
		if (inside_zone)
		{
			OBJECT(*p_projectile)->link &= 0xFFFFu;
			OBJECT(*p_projectile)->link = (OBJECT(*p_projectile)->link & 0xFFFF0000u) | 0xBu;
			OBJECT(*p_projectile)->sprite_zoom_y = 0x50u;
			OBJECT(*p_projectile)->sprite_zoom_x = 0x50u;
			sprite_data = sprite_stream_0678a8_ADDRESS;
			position_player_shot_relative(player, sprite_data, *p_projectile, p_tile_value, p_sprite_flags);
		}
		else
		{
			OBJECT(*p_projectile)->link = (OBJECT(*p_projectile)->link & 0xFFFFu) | 0x40000u;
			OBJECT(*p_projectile)->link = (OBJECT(*p_projectile)->link & 0xFFFF0000u) | 0xBu;
			OBJECT(*p_projectile)->sprite_zoom_y = 0x40u;
			OBJECT(*p_projectile)->sprite_zoom_x = 0x40u;
			sprite_data = sprite_stream_0676cc_ADDRESS;
			position_player_shot_relative(player, sprite_data, *p_projectile, p_tile_value, p_sprite_flags);
		}
	}
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
	*p_offset = (*p_offset & 0xFFFF0000u) | (offset & 0xFFFFu);
}

/* Loads sprite data into a projectile slot and positions it relative to the player's current
   coordinates, then sets its state and links it back to the player object. */
void position_player_shot_relative(uint32_t player, uint32_t sprite_data, uint32_t projectile, uint32_t *p_sprite_index, uint32_t *p_sprite_flags)
{
	uint16_t x = 0, y = 0;
	uint32_t object = 0, player_object = 0;
	uint32_t stack = 0;

	stack = player;
	player_object = projectile;
	load_player_sprite_data(player_object, sprite_data, p_sprite_index, p_sprite_flags);
	object = stack;
	x = (uint16_t)(OBJECT(object)->x - (uint16_t)(OBJECT(projectile)->link >> 16u));
	y = (uint16_t)(OBJECT(object)->y - (uint16_t)OBJECT(projectile)->link);
	OBJECT(projectile)->x = x;
	OBJECT(projectile)->y = y;
	OBJECT(projectile)->flags = 0x81u;
	OBJECT(projectile)->parts = 1u;
	OBJECT(projectile)->draw_order = OBJECT(object)->draw_order;
	OBJECT(projectile)->source = object;
	probe_x_8_15 = x;
	probe_y_0_15 = y & 0xFFu;
}

/* Spawns a player shot at the player's position, loads its sprite data, offsets its position by the
   facing direction, and sets it active. */
void spawn_player_projectile(uint16_t x_high_byte, uint16_t y_high_byte, uint32_t player, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_projectile_slot)
{
	uint32_t no_free_slot = 0;
	uint16_t facing_offset = 0, vertical_position_offset = 0, x = 0;
	uint32_t object = 0, player_object = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_free_player_part_slot(player, p_count, p_projectile_slot, &no_free_slot);
	if (no_free_slot == 0u)
	{
		clear_object_block(*p_projectile_slot);
		y_high_byte = (y_high_byte & ~0xFFu) | (probe_y_0_15 & 0xFFu);
		OBJECT(*p_projectile_slot)->y = y_high_byte;
		x_high_byte |= probe_x_8_15 & 0xFF00u;
		OBJECT(*p_projectile_slot)->sprite_zoom_y = x_high_byte;
		OBJECT(*p_projectile_slot)->sprite_zoom_x = x_high_byte;
		stack = player;
		player_object = *p_projectile_slot;
		sprite_data_source = sprite_stream_0674fc_ADDRESS;
		load_player_sprite_data(player_object, sprite_data_source, p_sprite_index, p_sprite_flags);
		object = stack;
		x = OBJECT(object)->x;
		vertical_position_offset = OBJECT(object)->y;
		facing_offset = 4u;
		second_probe_x_0_15 = 4u;
		if ((OBJECT(object)->health & 0x10u) == 0u)
		{
			facing_offset = (uint16_t)(0u - facing_offset);
			second_probe_x_0_15 = facing_offset;
		}
		x += facing_offset;
		probe_x_8_15 = x;
		OBJECT(*p_projectile_slot)->x = x;
		vertical_position_offset += OBJECT(object + 0x80u)->tile_position;
		probe_y_0_15 = vertical_position_offset;
		OBJECT(*p_projectile_slot)->y += vertical_position_offset;
		OBJECT(*p_projectile_slot)->flags = 0x91u;
		OBJECT(*p_projectile_slot)->part_animation = 2u;
		OBJECT(*p_projectile_slot)->parts = 1u;
		OBJECT(*p_projectile_slot)->draw_order = OBJECT(object)->draw_order;
	}
}

/* Spawns a second type of player shot, copying the player's direction byte, loading its sprite data, and
   offsetting its position by the facing direction. */
void spawn_player_projectile_type2(uint16_t x_high_byte, uint16_t y_high_byte, uint32_t player, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_projectile_slot)
{
	uint32_t no_free_slot = 0;
	uint16_t facing_offset = 0, x = 0, y = 0;
	uint32_t object = 0, player_object = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_free_player_part_slot(player, p_count, p_projectile_slot, &no_free_slot);
	if (no_free_slot == 0u)
	{
		clear_object_block(*p_projectile_slot);
		OBJECT(*p_projectile_slot)->sprite_flags = (uint8_t)OBJECT(player)->health;
		OBJECT(*p_projectile_slot)->y = y_high_byte;
		x_high_byte |= probe_x_8_15 & 0xFF00u;
		OBJECT(*p_projectile_slot)->sprite_zoom_y = x_high_byte;
		OBJECT(*p_projectile_slot)->sprite_zoom_x = x_high_byte;
		stack = player;
		player_object = *p_projectile_slot;
		sprite_data_source = player_projectile_type_two_stream_ADDRESS;
		load_player_sprite_data(player_object, sprite_data_source, p_sprite_index, p_sprite_flags);
		object = stack;
		x = OBJECT(object)->x;
		y = OBJECT(object)->y;
		facing_offset = 0xCu;
		second_probe_x_0_15 = 0xCu;
		if ((OBJECT(object)->health & 0x10u) == 0u)
		{
			facing_offset = (uint16_t)(0u - facing_offset);
			second_probe_x_0_15 = facing_offset;
		}
		x += facing_offset;
		probe_x_8_15 = x;
		OBJECT(*p_projectile_slot)->x = x;
		OBJECT(*p_projectile_slot)->y += y + OBJECT(object + 0x80u)->tile_position;
		OBJECT(*p_projectile_slot)->flags = 0x91u;
		OBJECT(*p_projectile_slot)->part_animation = 3u;
		OBJECT(*p_projectile_slot)->parts = 1u;
		OBJECT(*p_projectile_slot)->draw_order = OBJECT(object)->draw_order;
	}
}

/* Scans the player's three part slots (offsets 0x280, 0x200 and 0x180) for one whose flags are zero,
   returning its address and the remaining count, and sets no_free_slot when none is free. */
void find_free_player_part_slot(uint32_t group, uint32_t *p_count, uint32_t *p_found_slot, uint32_t *p_no_free_slot)
{
	uint16_t slots_remaining = 0;

	*p_count = 2u;
	*p_found_slot = group + 0x280u;
	do
	{
		*p_no_free_slot = 0u;
		if (OBJECT(*p_found_slot)->flags == 0u)
		{
			return;
		}
		*p_found_slot -= 0x80u;
		slots_remaining = *p_count - 1u;
		*p_count = slots_remaining;
	} while (slots_remaining != 0xFFFFu);
	*p_no_free_slot = 1u;
}

/* Spawns a player explosion effect at the player's position, choosing the sprite stream by the player's
   facing direction, and sets its velocity and position offsets. */
void spawn_player_explosion(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_explosion_slot)
{
	uint16_t sprite_index = (uint16_t)*p_sprite_index;
	uint32_t no_free_slot = 0;
	uint16_t facing_offset = 0, x = 0, y = 0;
	uint32_t ignored = 0, ignored_2 = 0, object = 0, player_object = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_free_player_part_slot(player, &ignored, p_explosion_slot, &no_free_slot);
	if (no_free_slot == 0u)
	{
		clear_object_block(*p_explosion_slot);
		stack = player;
		sprite_data_source = player_explosion_stream_ADDRESS;
		if ((OBJECT(player)->health & 0x10u) != 0u)
			sprite_data_source = player_explosion_stream_mid_loop_entry_ADDRESS;
		player_object = *p_explosion_slot;
		load_player_sprite_data(player_object, sprite_data_source, &ignored_2, p_sprite_flags);
		object = stack;
		x = OBJECT(object)->x;
		y = OBJECT(object)->y;
		facing_offset = 0x14u;
		second_probe_x_0_15 = 0x14u;
		sprite_index = 0xFC00u;
		probe_tile_number_8_15 = 0xFC00u;
		if ((OBJECT(object)->health & 0x10u) == 0u)
		{
			facing_offset = (uint16_t)(0u - facing_offset);
			second_probe_x_0_15 = facing_offset;
			sprite_index = (uint16_t)(0u - sprite_index);
			probe_tile_number_8_15 = sprite_index;
		}
		OBJECT(*p_explosion_slot)->x = x + facing_offset;
		OBJECT(*p_explosion_slot)->y = y + 0x17u;
		OBJECT(*p_explosion_slot)->flags = 0x91u;
		OBJECT(*p_explosion_slot)->sprite_zoom_y = 0x40u;
		OBJECT(*p_explosion_slot)->sprite_zoom_x = 0x40u;
		OBJECT(*p_explosion_slot)->part_animation = 4u;
		OBJECT(*p_explosion_slot)->parts = 1u;
		OBJECT(*p_explosion_slot)->draw_order = 8u;
		OBJECT(*p_explosion_slot)->x_speed = sprite_index;
		OBJECT(*p_explosion_slot)->y_acceleration = -0x40;
		OBJECT(*p_explosion_slot)->y_speed = 0x200;
		OBJECT(*p_explosion_slot)->start_health = OBJECT(object)->y - 0x21u;
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | sprite_index;
}

/* Finds a free shot slot in the player group, loads the player sprite data into it, sets its position
   below the player, plays a sound, and returns the slot. */
void spawn_player_projectile_slot(uint32_t player_object, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_projectile_slot, uint32_t *p_no_free_slot)
{
	uint8_t sound_byte = 0;
	uint16_t y = 0;
	uint32_t ignored = 0, object = 0, sprite_data_source = 0;
	uint32_t stack = 0, saved_player_object = 0;

	find_free_player_part_slot(player_object, &ignored, p_projectile_slot, p_no_free_slot);
	if (*p_no_free_slot == 0u)
	{
		clear_object_block(*p_projectile_slot);
		saved_player_object = player_object;
		stack = *p_projectile_slot;
		sprite_data_source = player_projectile_slot_stream_ADDRESS;
		player_object = *p_projectile_slot;
		load_player_sprite_data(player_object, sprite_data_source, p_sprite_index, p_sprite_flags);
		sound_byte = 0x3Bu;
		queue_or_play_sound(sound_byte, *p_projectile_slot);
		object = saved_player_object;
		*p_projectile_slot = stack;
		y = OBJECT(object)->y;
		OBJECT(*p_projectile_slot)->x = OBJECT(object)->x;
		OBJECT(*p_projectile_slot)->y = y + 0x18u;
		OBJECT(*p_projectile_slot)->flags = 0x91u;
		OBJECT(*p_projectile_slot)->sprite_zoom_y = 0x40u;
		OBJECT(*p_projectile_slot)->sprite_zoom_x = 0x40u;
		OBJECT(*p_projectile_slot)->part_animation = 4u;
		OBJECT(*p_projectile_slot)->parts = 1u;
		OBJECT(*p_projectile_slot)->draw_order = 8u;
		OBJECT(*p_projectile_slot)->state = 1u;
		*p_no_free_slot = 0u;
	}
}
