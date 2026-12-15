/**
 *    Name:        enemies/collisions.c
 *    Description: the outlaws against the cowboys' shots, the ground and the map
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Checks for a map collision then dispatches to the forward, upward, or downward enemy hit check based
   on the enemy's hit phase, preserving the speed in the upper half. */
void check_enemy_directional_hit(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_x_speed, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_x_speed, p_target_slot);
		switch (OBJECT(enemy)->step)
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			check_enemy_forward_hit(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_x_speed, p_target_slot);
			break;
		case 1:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			check_enemy_upward_hit(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_x_speed, p_target_slot);
			break;
		case 2:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			check_enemy_downward_hit(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_x_speed, p_target_slot);
			break;
		}
	}
}

/* Checks for a collision ahead of an enemy and transforms it into a different enemy type on a hit, or
   resets its motion and advances its hit counter on a miss. */
void check_enemy_forward_hit(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_hit_tile, uint32_t *p_hit_distance, uint32_t *p_x_speed, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t x_speed = 0, y_position_2 = 0;

	x_speed = x_position;
	fetch_x_offset_0_7 = x_speed;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_hit_tile, p_hit_distance, &x_speed, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_hit_tile;
	if (ground_found)
	{
		*p_hit_distance = (*p_hit_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->y += *p_hit_distance;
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
	else
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->animation = 7u;
		OBJECT(enemy)->animation_flags = 0u;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy)->y_speed = 0;
		OBJECT(enemy)->y_acceleration = -0x40;
	}
	*p_x_speed = (*p_x_speed & 0xFFFF0000u) | (x_speed & 0xFFFFu);
}

/* Clamps the enemy's upward speed and checks for a collision above it, resetting its motion and
   advancing its hit counter when one is found. */
void check_enemy_upward_hit(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_hit_tile, uint32_t *p_hit_distance, uint32_t *p_x_speed, uint32_t *p_target_slot)
{
	uint32_t x_speed = *p_x_speed;
	uint32_t ground_found = 0, ignored = 0;
	uint32_t y_position_2 = 0;

	if (OBJECT(enemy)->y_speed < -0x700)
	{
		OBJECT(enemy)->y_speed = -0x700;
		OBJECT(enemy)->y_acceleration = 0;
	}
	if (OBJECT(enemy)->y_speed < 0)
	{
		x_speed = x_position;
		fetch_x_offset_0_7 = x_speed;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, enemy, 0u, p_hit_tile, p_hit_distance, &x_speed, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_hit_tile;
		if (ground_found)
		{
			*p_hit_distance = (*p_hit_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(enemy)->y += *p_hit_distance;
			OBJECT(enemy)->x_acceleration = 0;
			OBJECT(enemy)->x_speed = 0;
			OBJECT(enemy)->y_acceleration = 0;
			OBJECT(enemy)->y_speed = 0;
			OBJECT(enemy)->step++;
		}
	}
	*p_x_speed = (*p_x_speed & 0xFFFF0000u) | (x_speed & 0xFFFFu);
}

/* Checks for a collision below an enemy and transforms it into a different enemy type on a hit, or
   resets its motion fields on a miss. */
void check_enemy_downward_hit(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_hit_tile, uint32_t *p_hit_distance, uint32_t *p_x_speed, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t x_speed = 0, y_position_2 = 0;

	x_speed = x_position;
	fetch_x_offset_0_7 = x_speed;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_hit_tile, p_hit_distance, &x_speed, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_hit_tile;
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
		*p_hit_distance = (*p_hit_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->y += *p_hit_distance;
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
	*p_x_speed = (*p_x_speed & 0xFFFF0000u) | (x_speed & 0xFFFFu);
}

/* Unless enter_state_20 takes the enemy over, dispatches on its step to the matching collision handler:
   ground check, explosion check, rider collision, facing frame update, side hit, upward launch, rider
   contact or rider state. */
void dispatch_enemy_collision_phase(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller != 0u)
		return;
	switch (OBJECT(enemy)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_enemy_sprite_collision(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_enemy_explosion_collision(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		rider_check_rider_collision(x_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 3:
		*p_updated_position = update_facing_sprite_frame(*p_updated_position, enemy);
		return;
	case 4:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		land_enemy_on_ground(x_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 5:
		launch_enemy_upward(enemy, p_collision_distance, p_updated_position);
		return;
	case 6:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		rider_check_rider_contact(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 7:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		rider_check_rider_state(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	}
}

/* Runs the collision probe at the enemy's position; on a hit advances its step, snaps its y to the
   ground, starts animation 8 and sets the draw order of its three sprite slots, on a miss resets it to
   action 7 with zero speeds. */
void check_enemy_sprite_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &ignored, &ignored_2);
	updated_x_position = x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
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
		OBJECT(enemy)->step++;
		*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->y += *p_collision_distance;
		OBJECT(enemy)->animation = 8u;
		OBJECT(enemy)->animation_flags = 0u;
		OBJECT(enemy)->draw_order = 0x10u;
		OBJECT(enemy + 0x80u)->draw_order = 0x10u;
		OBJECT(enemy + 0x100u)->draw_order = 0x10u;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Runs the collision probe at the enemy's position; on a hit snaps its y to the ground and, once its
   animation_flags bit 2 is set, advances its step, zeroes its accelerations and sets its direction
   vector, on a miss flags its third sprite slot and resets it to action 7 with zero speeds. */
void check_enemy_explosion_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint32_t ignored = 0, object = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_x_position, &ignored);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_2);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found)
	{
		*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->y += *p_collision_distance;
		if ((OBJECT(enemy)->animation_flags & 4u) == 0u)
		{
			return;
		}
		OBJECT(enemy)->step++;
		OBJECT(enemy)->animation_flags &= ~4u;
		OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
		*p_collision_tile &= ~0xFFu;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->y_acceleration = 0;
		*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | 0x480u;
		ground_distance_0_7 = *p_collision_distance;
		object = enemy;
		*p_updated_x_position = set_sprite_direction_vector(*p_collision_tile, *p_collision_distance, object);
		return;
	}
	OBJECT(enemy + 0x100u)->flags |= 0x40u;
	OBJECT(enemy)->action = 7u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
}

/* Checks the rider's map collision and dispatches to the appropriate state handler based on the enemy's
   collision sub-state. */
void rider_collision_dispatch_state_0(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller != 0u)
		return;
	*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(*p_x_position, y_position, *p_tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_x_position, &ignored);
	switch (OBJECT(enemy)->step)
	{
	case 0:
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		enemy_check_collision_state_0(*p_x_position, y_position, *p_tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		enemy_collision_dispatch(enemy, p_x_position, p_tile_number, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_sprite_collision_and_state(*p_x_position, y_position, *p_tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Runs the collision probe; on a hit advances the enemy's step, clears its substep, snaps its y to the
   ground and restarts animation 0, on a miss resets it to action 7 with its facing turned. */
void enemy_check_collision_state_0(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t x_position_out = 0, y_position_2 = 0;

	x_position_out = x_position;
	fetch_x_offset_0_7 = x_position_out;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &x_position_out, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		set_enemy_flip_direction(enemy);
	else
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->sub_step = 0u;
		*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->y += *p_collision_distance;
		OBJECT(enemy)->animation = 0u;
		OBJECT(enemy)->animation_flags = 0u;
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Checks sprite collision for the enemy and dispatches to the appropriate animation or state handler
   based on a sub-field value. */
void enemy_collision_dispatch(uint32_t enemy, uint32_t *p_position_data, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint16_t animation_state_code = 0;
	uint32_t y_position = 0;

	*p_position_data = (*p_position_data & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_x_position = (*p_x_position & ~0xFFFFu) | (uint16_t)*p_position_data;
	fetch_x_offset_0_7 = *p_x_position;
	y_position = (uint16_t)probe_y_0_15;
	check_sprite_collision(*p_tile_number, enemy, 0u, p_collision_tile, p_collision_distance, p_x_position, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		set_enemy_flip_direction(enemy);
		return;
	}
	*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(enemy)->y += *p_collision_distance;
	animation_state_code = (uint16_t)((uint32_t)(int8_t)OBJECT(enemy)->sub_step << 2);
	switch (animation_state_code)
	{
	case 0:
		start_two_tick_action_timer(enemy);
		return;
	case 4:
		tick_entity_sprite_frame(animation_state_code, enemy, p_position_data, p_tile_number, p_collision_tile, p_collision_distance, p_x_position);
		return;
	case 8:
		enemy_face_and_window_check(enemy, p_collision_distance, p_x_position);
		return;
	case 12:
		launch_linked_object(enemy, p_collision_distance, p_x_position);
		return;
	case 16:
		enemy_set_animation_state_20(enemy);
		return;
	case 20:
		enemy_set_animation_state_21(enemy);
		return;
	case 24:
		enemy_start_animation_10_with_long_timer(enemy);
		return;
	case 28:
		*p_x_position = update_enemy_aim_timer(*p_x_position, enemy);
		return;
	case 32:
		flip_facing_if_flagged(enemy);
		return;
	}
}

/* Runs the collision probe; on a miss resets the enemy to action 7, on a hit picks its next state from
   the tile kind found (horse landing, walk right, walk left, walk, idle or special). */
void check_sprite_collision_and_state(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_new_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint16_t speed_x = 0;
	uint32_t updated_x_position = 0, y_position_2 = 0;

	updated_x_position = x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		set_enemy_flip_direction(enemy);
	else
	{
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 3:
			speed_x = second_probe_x_0_15 & 0xFFFFu;
			tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			check_horse_landing(x_position, y_position, speed_x, tile_number, enemy, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
			break;
		case 1:
			face_right_walk_state(enemy);
			break;
		case 2:
			face_left_walk_state(enemy);
			break;
		case 4:
			enemy_set_walk_state(enemy);
			break;
		case 5:
			enemy_state_noop_a();
			break;
		case 6:
			enemy_state_noop_b();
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
			enemy_set_idle_state(enemy);
			break;
		case 8:
			enemy_set_special_state(enemy);
			break;
		}
	}
	*p_new_x_position = (*p_new_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Resets the object to action 7 step 0 and sets the angle of its three sprite slots to 0x40 or 0xC0
   according to the facing bit of its current angle. */
void set_enemy_flip_direction(uint32_t object)
{
	uint8_t angle = 0;

	OBJECT(object)->action = 7u;
	OBJECT(object)->step = 0u;
	angle = (uint8_t)((OBJECT(object)->angle & 0x80u) + 0x40u);
	OBJECT(object)->angle = angle;
	OBJECT(object + 0x80u)->angle = angle;
	OBJECT(object + 0x100u)->angle = angle;
}

/* Sets the object's action timer to 2 and advances its substep. */
void start_two_tick_action_timer(uint32_t object)
{
	OBJECT(object)->action_time_byte = 2u;
	OBJECT(object)->sub_step++;
}

/* Counts down the entity's frame timer and, when it expires, advances the sprite frame and recomputes
   the entity's sprite speeds. */
void tick_entity_sprite_frame(uint32_t sprite_slot, uint32_t entity, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t object = 0;
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(entity)->action_time_byte;
	OBJECT(entity)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
	{
		OBJECT(entity)->sub_step++;
		update_nearest_player(entity, p_x_position, p_y_position, p_speed_flag, p_speed_x, p_speed_y, &sprite_slot, &object);
		if (OBJECT(object)->mode == 0u)
			OBJECT(entity)->sub_step = 0u;
	}
}

/* Turns the enemy and its two other sprite slots to its aim angle; if its group is inside the window it
   advances substep and starts animation 0x18, otherwise it restarts with a turned facing. */
void enemy_face_and_window_check(uint32_t enemy, uint32_t *p_angle, uint32_t *p_direction)
{
	uint32_t ignored_2 = 0, inside_window = 0;
	uint8_t aim_angle = 0;
	uint32_t enemy_object = 0, ignored = 0, sprite_table_entry = 0;

	enemy_object = enemy;
	get_nearest_player_object(enemy_object, &ignored, &sprite_table_entry, &ignored_2);
	compute_sprite_facing_from_offset(enemy, enemy_object, sprite_table_entry, p_angle, p_direction, &ignored);
	aim_angle = OBJECT(enemy)->aim_angle;
	OBJECT(enemy)->angle = aim_angle;
	OBJECT(enemy + 0x80u)->angle = aim_angle;
	OBJECT(enemy + 0x100u)->angle = aim_angle;
	check_group_in_window(enemy, p_direction, &ignored, &inside_window);
	if (inside_window == 0u)
	{
		enemy_flip_facing_direction(enemy);
		return;
	}
	OBJECT(enemy)->sub_step++;
	OBJECT(enemy)->animation = 0x18u;
	OBJECT(enemy)->animation_flags = 0u;
}

/* Once its animation_flags bit 2 is set, launches the linked object: sets the linked object's state to
   3, copies the facing angle, gives it a launch speed and places it at this object's x and y plus 0x20,
   then drops the link and advances substep; with no link, or a linked state of 5 or more, it turns the
   facing instead. */
void launch_linked_object(uint32_t object, uint32_t *p_speed, uint32_t *p_vector)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t angle = 0, launch_angle = 0;
	uint32_t ignored = 0, launched_object = 0, link_object = 0, y_component = 0;
	uint32_t link = 0;

	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		link = OBJECT(object)->link;
		link_object = link;
		if (link == 0u)
			enemy_flip_facing_direction(object);
		else
		{
			launched_object = link_object;
			script_arguments = launched_object;
			if (OBJECT(launched_object)->state >= 5u)
				enemy_flip_facing_direction(object);
			else
			{
				OBJECT(launched_object)->state = 3u;
				angle = OBJECT(object)->angle;
				OBJECT(launched_object)->angle = angle;
				OBJECT(launched_object + 0x80u)->angle = angle;
				launch_angle = 0x24u;
				ground_distance_0_7 = 0x3C0u;
				if ((int8_t)angle < 0)
					launch_angle = (uint8_t)(0u - launch_angle);
				speed = 0x300u | (ground_distance_0_7 & 0xFFu);
				compute_direction_vector(launch_angle, speed, p_vector, &y_component, &ignored);
				fetch_x_offset_0_7 = *p_vector;
				fetch_x_offset_16_31 = *p_vector;
				*p_vector = (*p_vector & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
				OBJECT(launched_object)->x_speed = *p_vector;
				OBJECT(launched_object)->y_speed = y_component;
				OBJECT(launched_object)->y_acceleration = -0x40;
				OBJECT(launched_object)->x = OBJECT(object)->x;
				OBJECT(launched_object)->y = OBJECT(object)->y + 0x20u;
				OBJECT(launched_object)->combat_detail &= ~0xFu;
				OBJECT(object)->link &= 0xFFFF0000u;
				OBJECT(object)->link &= 0xFFFFu;
				OBJECT(object)->sub_step++;
				OBJECT(object)->animation_flags &= ~4u;
				OBJECT(object + 0x80u)->animation_flags &= ~4u;
				OBJECT(object + 0x100u)->animation_flags &= ~4u;
			}
		}
	}
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* When the object's animation flag bit is set, sets its animation state to 20, clears the flag, and
   advances the frame counter. */
void enemy_set_animation_state_20(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->animation = 0x14u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->sub_step++;
	}
}

/* When the object's animation flag bit is set, sets its animation state to 21, clears the flag, and
   advances the frame counter. */
void enemy_set_animation_state_21(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->animation = 0x15u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->sub_step++;
	}
}

/* When the object's animation_flags bit 2 is set, starts animation 10, clears the flag, advances substep
   and sets the action timer to 128. */
void enemy_start_animation_10_with_long_timer(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->animation = 0xAu;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->sub_step++;
		OBJECT(object)->action_time_byte = 0x80u;
	}
}

/* While the action timer runs, counts it down unless a nearby sprite makes the enemy face it; when the
   timer expires or a sprite is nearby it clears the timer and, if the animation_flags bit 2 is set,
   advances substep and clears that flag on its three sprite slots. */
uint32_t update_enemy_aim_timer(uint32_t distance, uint32_t enemy)
{
	uint32_t nearby_sprite_found = 0;
	uint8_t action_time_byte = 0;

	if (OBJECT(enemy)->action_time_byte != 0u)
	{
		face_nearby_sprite(enemy, &distance, &nearby_sprite_found);
		if (nearby_sprite_found == 0u)
		{
			action_time_byte = OBJECT(enemy)->action_time_byte;
			OBJECT(enemy)->action_time_byte = action_time_byte - 1u;
			if (action_time_byte == 1u)
			{
				OBJECT(enemy)->action_time_byte = 0u;
				if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
				{
					OBJECT(enemy)->sub_step++;
					OBJECT(enemy)->animation_flags &= ~4u;
					OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
					OBJECT(enemy + 0x100u)->animation_flags &= ~4u;
				}
			}
			return distance;
		}
	}
	OBJECT(enemy)->action_time_byte = 0u;
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
	{
		OBJECT(enemy)->sub_step++;
		OBJECT(enemy)->animation_flags &= ~4u;
		OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
		OBJECT(enemy + 0x100u)->animation_flags &= ~4u;
	}
	return distance;
}

/* Turns the enemy's facing and advances its step once its animation_flags bit 2 is set. */
void flip_facing_if_flagged(uint32_t enemy)
{
	if ((OBJECT(enemy)->animation_flags & 4u) == 0u)
		return;
	enemy_flip_facing_direction(enemy);
}

/* Advances the object's step, clears its substep and sets the angle of its three sprite slots to 0x40 or
   0xC0 according to the facing bit of its current angle. */
void enemy_flip_facing_direction(uint32_t object)
{
	uint8_t angle = 0;

	OBJECT(object)->step++;
	OBJECT(object)->sub_step = 0u;
	angle = (uint8_t)((OBJECT(object)->angle & 0x80u) + 0x40u);
	OBJECT(object)->angle = angle;
	OBJECT(object + 0x80u)->angle = angle;
	OBJECT(object + 0x100u)->angle = angle;
}

/* Scans sprite slots for one near the object's x position; when found, flips the object's facing
   direction toward it and sets the carry flag. */
void face_nearby_sprite(uint32_t object, uint32_t *p_distance, uint32_t *p_nearby_sprite_found)
{
	uint16_t distance = (uint16_t)*p_distance;
	uint8_t angle = 0;
	uint16_t x = 0;
	uint32_t object_2 = 0;
	uint16_t x_2 = 0, object_x_position = 0;

	object_2 = SPRITE_RAM + 0x900u;
	x = OBJECT(object)->x;
	for (;;)
	{
		if ((OBJECT(object_2)->combat & 0x10u) != 0u)
		{
			x_2 = OBJECT(object_2)->x;
			object_x_position = x;
			distance = (uint16_t)(object_x_position - x_2);
			fetch_x_offset_0_7 = distance;
			if (object_x_position < x_2)
			{
				distance = (uint16_t)(0u - distance);
				fetch_x_offset_0_7 = distance;
			}
			if (distance <= 0x60u)
			{
				angle = 0x40u;
				if (OBJECT(object_2)->x <= x)
					angle = (uint8_t)(0u - angle);
				OBJECT(object)->angle = angle;
				OBJECT(object + 0x80u)->angle = angle;
				OBJECT(object + 0x100u)->angle = angle;
				*p_nearby_sprite_found = 1u;
				probe_tile_kind_0_15 = x;
				break;
			}
		}
		object_2 += 0x80u;
		if (object_2 >= SPRITE_RAM + 0xC00u)
		{
			*p_nearby_sprite_found = 0u;
			probe_tile_kind_0_15 = x;
			break;
		}
	}
	*p_distance = (*p_distance & 0xFFFF0000u) | distance;
}

/* Searches for the closest sprite to the enemy's position and sets the enemy's action state if it finds
   a specific sprite type. */
void check_sprite_type_for_aim(uint16_t x_position, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_y_position, uint32_t *p_sprite_slot)
{
	uint16_t y_position = (uint16_t)*p_y_position;
	uint32_t sprite_found = 0;
	uint16_t target_y = 0;

	if (OBJECT(enemy)->link == 0u)
	{
		y_position = x_position;
		fetch_x_offset_0_7 = y_position;
		target_y = probe_y_0_15;
		y_position = (y_position & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
		find_object_box_at_point_reverse(y_position, target_y, enemy, p_found_flags, p_distance, p_sprite_slot, &sprite_found);
		if (sprite_found && (uint8_t)*p_found_flags == 9u)
		{
			OBJECT(enemy)->action = 0x19u;
			OBJECT(enemy)->step = 0u;
			OBJECT(enemy)->sub_step = 0u;
			OBJECT(enemy)->x_acceleration = 0;
			OBJECT(enemy)->x_speed = 0;
			OBJECT(enemy)->y_acceleration = 0;
			OBJECT(enemy)->y_speed = 0;
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | y_position;
}

/* Checks map collision on a surface for the rider and updates the collision flags and surface timer. */
void check_rider_surface_collision(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_tile_line = fetch_x_offset_16_31 & ~0xFFFFu;
	check_map_collision_on_surface(x_position, tile_number, object, p_collision_tile, p_y_distance, p_tile_line, p_target_slot);
}

/* Dispatches on the rider's step to the matching map check: spawn state, map direction, surface
   collision, map landing or landing on a surface. */
void dispatch_rider_spawn_map_check(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch (OBJECT(rider)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		enemy_set_spawn_state(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 1:
		check_rider_map_direction(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		check_object_surface_collision(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 3:
		check_rider_map_landing(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 4:
		check_rider_landing_on_surface(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
}

/* Checks the rider's map collision and animation, then dispatches a bounce, entity-state switch, or
   sprite collision reaction based on the object's sub-state. */
void update_rider_collision(uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_direction, uint32_t *p_target_slot)
{
	uint16_t step_times_four = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(*p_x_position, y_position, *p_tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
		step_times_four = (uint16_t)((uint32_t)(int8_t)OBJECT(object)->step << 2);
		switch (step_times_four)
		{
		case 0:
			*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			check_bounce_collision(*p_x_position, y_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_direction, p_target_slot);
			break;
		case 4:
			collide_and_switch_entity_state(object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_direction, p_target_slot);
			break;
		case 8:
			*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			check_sprite_collision_react(*p_x_position, y_position, *p_tile_number, step_times_four, object, p_collision_tile, p_y_distance, p_direction, p_target_slot);
			break;
		}
	}
}

/* Runs the collision probe; on a miss resets the object to action 7, on a hit applies the surface
   offset, advances its step, clears its substep, snaps its y to the ground and starts animation 0x18. */
void check_bounce_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_direction, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t direction = 0, y_position_2 = 0;

	direction = x_position;
	fetch_x_offset_0_7 = direction;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, &direction, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_line;
	if (ground_found == 0u)
		set_state_seven_flip_direction(object);
	else
	{
		*p_tile_line = (*p_tile_line & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position(*p_tile_line, object, *p_target_slot);
		OBJECT(object)->step++;
		OBJECT(object)->sub_step = 0u;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		if (OBJECT(object)->kind == 0x31u)
			OBJECT(object + 0x180u)->angle = OBJECT(object)->angle;
		OBJECT(object)->animation = 0x18u;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
}

/* Runs the collision probe; on a miss resets the object to action 7, on a hit applies the surface
   offset, snaps its y to the ground and runs the explosion handler picked by its substep (init, delayed
   tick, window group update, frame advance, start, final frame or cleanup). */
void collide_and_switch_entity_state(uint32_t object, uint32_t *p_direction, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_speed, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint16_t phase_state = 0;
	uint32_t probe_x_position = 0, y_position = 0;

	*p_direction = (*p_direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	probe_x_position = (uint16_t)*p_direction;
	fetch_x_offset_0_7 = probe_x_position;
	y_position = (uint16_t)probe_y_0_15;
	check_sprite_collision(*p_tile_number, object, 0u, p_collision_tile, p_y_distance, &probe_x_position, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		set_state_seven_flip_direction(object);
	else
	{
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position(*p_collision_tile, object, *p_target_slot);
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		phase_state = (uint16_t)((uint32_t)(int8_t)OBJECT(object)->sub_step << 2);
		switch (phase_state)
		{
		case 0:
			init_explosion_object(object);
			break;
		case 4:
			tick_entity_delayed_sprite(phase_state, object, p_direction, p_tile_number, p_collision_tile, p_y_distance, &probe_x_position);
			break;
		case 8:
			update_window_group(object, p_y_distance, &probe_x_position);
			break;
		case 12:
			advance_explosion_frame(object);
			break;
		case 16:
			start_explosion_state(object);
			break;
		case 20:
			force_explosion_final_frame(object);
			break;
		case 24:
			start_explosion_cleanup(object);
			break;
		}
	}
	*p_y_speed = (*p_y_speed & 0xFFFF0000u) | (probe_x_position & 0xFFFFu);
}

/* Turns the object a quarter turn on its sprite slots and sets a random wait, then runs the collision
   probe: on a miss resets it to action 7, on a hit applies the surface offset and picks its next state
   from the tile kind found. */
void check_sprite_collision_react(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t direction, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_new_direction, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint16_t initial_angle = 0;
	uint32_t new_x_offset = 0, y_position_2 = 0;

	direction = (direction & ~0xFFu) | OBJECT(object)->angle;
	direction = direction & ~0x7Fu;
	direction = (direction & ~0xFFu) | (uint8_t)(direction + 0x40u);
	OBJECT(object)->angle = direction;
	OBJECT(object + 0x80u)->angle = direction;
	OBJECT(object + 0x100u)->angle = direction;
	if (OBJECT(object)->kind == 0x31u)
		OBJECT(object + 0x180u)->angle = direction;
	direction = generate_random_seed(direction);
	OBJECT(object)->wait = ((uint8_t)direction >> 2) + 0x20u;
	new_x_offset = x_position;
	fetch_x_offset_0_7 = new_x_offset;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &new_x_offset, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		set_state_seven_flip_direction(object);
	else
	{
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position(*p_collision_tile, object, *p_target_slot);
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 3:
			initial_angle = second_probe_x_0_15 & 0xFFFFu;
			tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			enemy_check_collision_react(x_position, y_position, initial_angle, tile_number, object, p_collision_tile, p_y_distance, &new_x_offset, p_target_slot);
			break;
		case 6:
			enemy_set_state_five(object);
			break;
		case 1:
			enemy_set_state_by_direction(object);
			break;
		case 2:
			enemy_set_state_by_direction_reversed(object);
			break;
		case 4:
			enemy_set_state_two(object);
			break;
		case 5:
			start_walk_left_state(object);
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
			start_walk_right_state(object);
			break;
		case 8:
			start_idle_state(object);
			break;
		}
	}
	*p_new_direction = (*p_new_direction & 0xFFFF0000u) | (new_x_offset & 0xFFFFu);
}

/* Resets the object to action 7 step 0 and sets the angle of its three sprite slots to 0x40 or 0xC0
   according to the facing bit of its current angle. */
void set_state_seven_flip_direction(uint32_t object)
{
	uint8_t angle = 0;

	OBJECT(object)->action = 7u;
	OBJECT(object)->step = 0u;
	angle = (uint8_t)((OBJECT(object)->angle & 0x80u) + 0x40u);
	OBJECT(object)->angle = angle;
	OBJECT(object + 0x80u)->angle = angle;
	OBJECT(object + 0x100u)->angle = angle;
}
