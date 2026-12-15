/**
 *    Name:        player/riders.c
 *    Description: the four cowboys: their moves, shots, hits, deaths and lives
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the object's direction-based movement state machine by handing run_rider_state_dispatch the
   direction box and its table of handlers, which it indexes by the object's action. */
void run_rider_direction_handler(uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_code_table)
{
	uint32_t position_data = 0;

	position_data = rider_direction_probe_offsets_ADDRESS;
	*p_code_table = code_table_01bdd8_ADDRESS;
	run_rider_state_dispatch(object, position_data, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
}

/* Updates the rider's map animations; on step zero it only advances the step and starts animation 2,
   otherwise it probes the ground with sprite collision checks and sets the rider's action from the tile
   kind found, or runs the jump check on tile kind 3. */
void update_rider_map_collisions(uint16_t x_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint16_t jump_x = 0, y_position = 0;
	uint32_t ignored = 0, updated_x_position = 0, y_position_2 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, player, p_collision_tile, p_tile_line, &updated_x_position, &ignored, p_target_slot);
	if (OBJECT(player)->step != 0u)
	{
		updated_x_position = (uint16_t)second_probe_x_0_15;
		fetch_x_offset_0_7 = updated_x_position;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		y_position_2 = (uint16_t)tile_number;
		check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_tile_line, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_2);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found || (uint8_t)probe_tile_kind_0_15 == 1u || (uint8_t)probe_tile_kind_0_15 == 2u)
		{
			if ((uint8_t)probe_tile_kind_0_15 != 3u)
			{
				x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
				updated_x_position = x_position;
				fetch_x_offset_0_7 = updated_x_position;
				y_position_2 = (uint16_t)probe_y_0_15;
				check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_tile_line, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_2);
				probe_tile_kind_0_15 = *p_collision_tile;
				if (ground_found == 0u)
					set_player_state_6(player);
				else
				{
					switch ((uint8_t)probe_tile_kind_0_15)
					{
					case 3:
						jump_x = second_probe_x_0_15 & 0xFFFFu;
						tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
						check_player_jump_collision(jump_x, tile_number, player, p_collision_tile, p_tile_line, &updated_x_position, p_target_slot);
						break;
					case 1:
						set_player_state_3_or_2(player);
						break;
					case 2:
						set_player_state_2_or_3(player);
						break;
					case 5:
						set_player_state_6(player);
						break;
					case 0:
					case 4:
					case 6:
					case 7:
					case 8:
					case 9:
					case 10:
					case 11:
					case 12:
					case 13:
					case 14:
					case 15:
						set_player_state_1(player);
						break;
					}
				}
			}
			else
			{
				*p_tile_line = (*p_tile_line & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(player)->y += *p_tile_line;
				jump_x = second_probe_x_0_15 & 0xFFFFu;
				tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				check_player_jump_collision(jump_x, tile_number, player, p_collision_tile, p_tile_line, &updated_x_position, p_target_slot);
			}
		}
		else
			set_player_state_5(player);
	}
	else
	{
		OBJECT(player)->step++;
		OBJECT(player)->animation = 2u;
		OBJECT(player)->animation_flags = 0u;
	}
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Sets the player's state byte to 5 and clears their state counter and velocities. */
void set_player_state_5(uint32_t player)
{
	OBJECT(player)->action = 5u;
	clear_player_state_and_velocities(player);
}

/* Probes for a collision at the rider's jump position and sets action 4 unless it hits a tile of kind 3,
   in which case it flips the rider's mirrored facing and sets action 1. */
void check_player_jump_collision(uint16_t jump_x, uint32_t jump_y, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_tile_line, uint32_t *p_jump_x_result, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t jump_x_result = 0, y_position = 0;

	jump_x_result = jump_x;
	fetch_x_offset_0_7 = jump_x_result;
	y_position = (uint16_t)(jump_y + 0x48u);
	probe_tile_number_8_15 = jump_y;
	check_sprite_collision(jump_y, player, 0u, p_collision_tile, p_tile_line, &jump_x_result, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
		set_player_state_4(player);
	else
	{
		OBJECT(player)->mirrored ^= 1u;
		set_player_state_1(player);
	}
	*p_jump_x_result = (*p_jump_x_result & 0xFFFF0000u) | (jump_x_result & 0xFFFFu);
}

/* Sets the player's state byte to 4 and clears their state counter and velocities. */
void set_player_state_4(uint32_t player)
{
	OBJECT(player)->action = 4u;
	clear_player_state_and_velocities(player);
}

/* Sets the object's action to 3 when it is mirrored and to 2 otherwise, then clears its step and
   velocities. */
void set_player_state_3_or_2(uint32_t player)
{
	if (OBJECT(player)->mirrored != 0u)
	{
		OBJECT(player)->action = 3u;
		clear_player_state_and_velocities(player);
		return;
	}
	OBJECT(player)->action = 2u;
	clear_player_state_and_velocities(player);
}

/* Sets the object's action to 2 when it is mirrored and to 3 otherwise, then clears its step and
   velocities. */
void set_player_state_2_or_3(uint32_t player)
{
	if (OBJECT(player)->mirrored != 0u)
	{
		OBJECT(player)->action = 2u;
		clear_player_state_and_velocities(player);
		return;
	}
	OBJECT(player)->action = 3u;
	clear_player_state_and_velocities(player);
}

/* Sets the player's state byte to 6 and clears their state counter and velocities. */
void set_player_state_6(uint32_t player)
{
	OBJECT(player)->action = 6u;
	clear_player_state_and_velocities(player);
}

/* Sets the player's state byte to 1 and clears their state counter and velocities. */
void set_player_state_1(uint32_t player)
{
	OBJECT(player)->action = 1u;
	clear_player_state_and_velocities(player);
}

/* Updates the rider's map animations, then on its first step probes the ground, advances the step and
   aims its sprite, and on later steps probes ahead and below to snap its y to the ground and set its
   action from the tile kind found (5 or 6 when the ground is missing, 3 or 2 on slopes, or the jump
   check). */
void resolve_player_rider_collisions(uint16_t x_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint16_t jump_x = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, y_position_3 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, player, p_collision_tile, p_y_distance, p_y_position, &ignored, &ignored_2);
	if (OBJECT(player)->step == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_y_position = (*p_y_position & ~0xFFFFu) | x_position;
		fetch_x_offset_0_7 = *p_y_position;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
		{
			set_player_state_6(player);
			return;
		}
		OBJECT(player)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(player)->y += *p_y_distance;
		aim_sprite_with_direction(player, p_y_distance, p_y_position);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_y_position;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	y_position_3 = (uint16_t)tile_number;
	check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u && (uint8_t)probe_tile_kind_0_15 != 1u && (uint8_t)probe_tile_kind_0_15 != 2u)
	{
		set_player_state_5(player);
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 3u)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(player)->y += *p_y_distance;
		jump_x = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_player_jump_collision(jump_x, tile_number, player, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_y_position = (*p_y_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_y_position;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		set_player_state_6(player);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
	apply_offset_to_position(*p_collision_tile, player, *p_target_slot);
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(player)->y += *p_y_distance;
	switch ((uint8_t)probe_tile_kind_0_15)
	{
	case 5:
		set_player_state_5(player);
		return;
	case 3:
		jump_x = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_player_jump_collision(jump_x, tile_number, player, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 1:
		set_player_state_3_or_2(player);
		return;
	case 2:
		set_player_state_2_or_3(player);
		return;
	case 0:
	case 4:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		skip_rider_collision_check();
		return;
	}
}

/* Does nothing: the response resolve_player_rider_collisions gives to the tile kinds that need none. */
void skip_rider_collision_check(void)
{
}

/* Updates the rider's map animations; on its first step it probes the ground and, if found, advances the
   step and launches the downward shot, and on later steps it probes the ground and sets the rider's
   action from the tile kind found. */
void handle_rider_downward_shooting(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint16_t jump_x = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, y_position_2 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, &ignored_2);
	if (OBJECT(rider)->step == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			set_player_state_6(rider);
			return;
		}
		OBJECT(rider)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->y += *p_y_distance;
		start_rider_downward_launch(rider, p_y_distance, p_updated_x_position);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_updated_x_position;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	y_position_2 = (uint16_t)tile_number;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, &ignored_2, &ground_found, &ignored_3);
	if (ground_found && (uint8_t)*p_collision_tile == 3u)
	{
		jump_x = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_player_jump_collision(jump_x, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		set_player_state_6(rider);
		return;
	}
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(rider)->y += *p_y_distance;
	switch ((uint8_t)probe_tile_kind_0_15)
	{
	case 3:
		set_player_state_4(rider);
		return;
	case 5:
		set_player_state_6(rider);
		return;
	case 0:
	case 4:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		set_player_state_1(rider);
		return;
	case 1:
		begin_state_three_if_mirrored(rider);
		return;
	case 2:
		begin_state_three_if_not_mirrored(rider);
		return;
	}
}

/* If the object is mirrored, sets its action to 3 and clears its step and velocities. */
void begin_state_three_if_mirrored(uint32_t object)
{
	if (OBJECT(object)->mirrored == 0u)
		return;
	OBJECT(object)->action = 3u;
	clear_player_state_and_velocities(object);
}

/* If the object is not mirrored, sets its action to 3 and clears its step and velocities. */
void begin_state_three_if_not_mirrored(uint32_t object)
{
	if (OBJECT(object)->mirrored == 0u)
	{
		OBJECT(object)->action = 3u;
		clear_player_state_and_velocities(object);
		return;
	}
}

/* Updates the rider's map animations; on its first step it probes the ground and, if found, advances the
   step and launches the upward shot, and on later steps it probes the ground and sets the rider's action
   from the tile kind found. */
void handle_rider_upward_shooting(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint16_t jump_x = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, y_position_2 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, &ignored_2);
	if (OBJECT(rider)->step == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			set_player_state_6(rider);
			return;
		}
		OBJECT(rider)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->y += *p_y_distance;
		start_rider_upward_launch(rider, p_y_distance, p_updated_x_position);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_updated_x_position;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	y_position_2 = (uint16_t)tile_number;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, &ignored_2, &ground_found, &ignored_3);
	if (ground_found && (uint8_t)*p_collision_tile == 3u)
	{
		jump_x = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_player_jump_collision(jump_x, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		set_player_state_6(rider);
		return;
	}
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(rider)->y += *p_y_distance;
	switch ((uint8_t)probe_tile_kind_0_15)
	{
	case 3:
		jump_x = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_player_jump_collision(jump_x, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 5:
		set_player_state_6(rider);
		return;
	case 0:
	case 4:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		set_player_state_1(rider);
		return;
	case 1:
		begin_state_two_if_not_mirrored(rider);
		return;
	case 2:
		begin_state_two_if_mirrored(rider);
		return;
	}
}

/* If the object is not mirrored, sets its action to 2 and clears its step and velocities. */
void begin_state_two_if_not_mirrored(uint32_t object)
{
	if (OBJECT(object)->mirrored != 0u)
		return;
	OBJECT(object)->action = 2u;
	clear_player_state_and_velocities(object);
}

/* If the object is mirrored, sets its action to 2 and clears its step and velocities. */
void begin_state_two_if_mirrored(uint32_t object)
{
	if (OBJECT(object)->mirrored != 0u)
	{
		OBJECT(object)->action = 2u;
		clear_player_state_and_velocities(object);
		return;
	}
}

/* Updates the rider's map direction, then by its step runs the ledge bounce check (step 0), the falling
   ground check (step 1) or the landing check (step 2). */
void rider_collision_bounce_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t landing_y = 0, y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch (OBJECT(object)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		player_jump_ledge_bounce(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		enemy_fall_ground_check(x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		landing_y = probe_y_0_15 & 0xFFFFu;
		check_player_landing_collision(x_position, landing_y, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Probes the ground at the rider's position and sets action 6 when there is none, otherwise advances the
   step, snaps y to the ground, starts animation 4 and bounces the rider off the ledge. */
void player_jump_ledge_bounce(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_jump_x_result, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint16_t x_position_2 = 0;
	uint32_t y_position_2 = 0;

	*p_jump_x_result = (*p_jump_x_result & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_jump_x_result;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_y_distance, p_jump_x_result, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		set_player_state_6(player);
		return;
	}
	OBJECT(player)->step++;
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(player)->y += *p_y_distance;
	OBJECT(player)->animation = 4u;
	x_position_2 = second_probe_x_0_15 & 0xFFFFu;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	bounce_off_ledge(x_position_2, tile_number, player, p_collision_tile, p_y_distance, p_jump_x_result, p_target_slot);
}

/* Clamps the enemy's y speed and, while it is falling, checks the ground under it and then re-checks
   above it with collide_check_above to decide whether to stop it or keep its height. */
void enemy_fall_ground_check(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t distance = 0, x_position_2 = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	limit_object_fall_speed(enemy);
	if (OBJECT(enemy)->y_speed < 0)
	{
		x_position_2 = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_enemy_ground_collision(x_position_2, tile_number, enemy, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		distance = probe_y_0_15 & 0xFFFFu;
		collide_check_above(x_position, distance, tile_number, enemy, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
	}
}

/* Probes the ground at the rider's landing position and snaps its y to it, setting action 6 when nothing
   or tile kind 5 is hit and action 7 otherwise. */
void check_player_landing_collision(uint16_t landing_x, uint16_t landing_y, uint32_t jump_y, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_tile_line, uint32_t *p_landing_x_result, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t landing_x_result = 0, y_position = 0;

	landing_x_result = landing_x;
	fetch_x_offset_0_7 = landing_x_result;
	y_position = landing_y;
	check_sprite_collision(jump_y, player, 0u, p_collision_tile, p_tile_line, &landing_x_result, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		set_player_state_6(player);
	else
	{
		*p_tile_line = (*p_tile_line & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(player)->y += *p_tile_line;
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 5:
			set_player_state_6(player);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_state_seven(player);
			break;
		}
	}
	*p_landing_x_result = (*p_landing_x_result & 0xFFFF0000u) | (landing_x_result & 0xFFFFu);
}

/* Sets the object's state to 7 and clears its velocities. */
void set_state_seven(uint32_t object)
{
	OBJECT(object)->action = 7u;
	clear_player_state_and_velocities(object);
}

/* Updates the rider's map direction, then by its step runs the falling ground check (step 1), the
   landing check (step 2) or the jump check that turns the rider away from the obstacle (step 0). */
void rider_collision_direction_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t landing_y = 0, y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch (OBJECT(object)->step)
	{
	case 1:
		enemy_fall_ground_check(x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		landing_y = probe_y_0_15 & 0xFFFFu;
		check_player_landing_collision(x_position, landing_y, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		player_jump_set_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Probes the ground at the rider's position and sets action 6 when there is none, otherwise advances the
   step, snaps y to the ground, starts animation 4 and sets its direction and speed away from the
   obstacle. */
void player_jump_set_direction(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_jump_x_result, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint16_t angle = 0;
	uint32_t y_position_2 = 0;

	*p_jump_x_result = (*p_jump_x_result & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_jump_x_result;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_y_distance, p_jump_x_result, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		set_player_state_6(player);
		return;
	}
	OBJECT(player)->step++;
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(player)->y += *p_y_distance;
	OBJECT(player)->animation = 4u;
	angle = second_probe_x_0_15 & 0xFFFFu;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	collide_and_set_direction(angle, tile_number, player, p_collision_tile, p_y_distance, p_jump_x_result, p_target_slot);
}

/* Updates the rider's map direction, then by its step runs the landing check (step 2), the knockback
   reset (step 0) or the check of the ground below (step 1). */
void rider_collision_knockback_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t distance = 0, landing_y = 0, y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch (OBJECT(object)->step)
	{
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		landing_y = probe_y_0_15 & 0xFFFFu;
		check_player_landing_collision(x_position, landing_y, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		break;
	case 0:
		reset_object_knockback(object);
		break;
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		distance = probe_y_0_15 & 0xFFFFu;
		collide_check_below(x_position, distance, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		break;
	}
}

/* Advances the object's step, starts animation 5, clears its animation flags and velocities and sets its
   y acceleration so that it falls. */
void reset_object_knockback(uint32_t object)
{
	OBJECT(object)->step++;
	OBJECT(object)->animation = 5u;
	OBJECT(object)->animation_flags = 0u;
	clear_object_velocities(object);
	OBJECT(object)->y_acceleration = -0x40;
}

/* Updates the rider's map animations, then by its step runs the platform check (step 0) or the jump
   collision response (step 1). */
void rider_platform_jump_collision_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t platform_y = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	switch (OBJECT(object)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		platform_y = probe_y_0_15 & 0xFFFFu;
		check_player_platform_collision(x_position, platform_y, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		player_jump_collision_response(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Clears the rider's velocities and probes for a platform; with none, or on tile kind 5, it sets action
   6, otherwise it applies the platform's offset, advances the step, snaps y to the ground and starts
   animation 5. */
void check_player_platform_collision(uint16_t platform_x, uint16_t platform_y, uint32_t platform_y_base, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_tile_line, uint32_t *p_platform_x_result, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t platform_x_result = 0, y_position = 0;

	clear_object_velocities(player);
	platform_x_result = platform_x;
	fetch_x_offset_0_7 = platform_x_result;
	y_position = platform_y;
	check_sprite_collision(platform_y_base, player, 0u, p_collision_tile, p_tile_line, &platform_x_result, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		set_player_state_6(player);
	else
	{
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position(*p_collision_tile, player, *p_target_slot);
		OBJECT(player)->step++;
		*p_tile_line = (*p_tile_line & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(player)->y += *p_tile_line;
		OBJECT(player)->animation = 5u;
		OBJECT(player)->animation_flags = 0u;
	}
	*p_platform_x_result = (*p_platform_x_result & 0xFFFF0000u) | (platform_x_result & 0xFFFFu);
}

/* Applies the offset of what the rider stands on, then once its animation raises the flag bit it probes
   the ground and sets its action from the tile kind found (6 when there is none, 3 or 2 on slopes, 1
   otherwise, or the jump check). */
void player_jump_collision_response(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_jump_x_result, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint16_t jump_x = 0;
	uint32_t updated_x_position = 0, y_position_2 = 0;

	check_collision_apply_offset(x_position, y_position, tile_number, player, 0u, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	if ((OBJECT(player)->animation_flags & 4u) != 0u)
	{
		updated_x_position = x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
			set_player_state_6(player);
		else
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(player)->y += *p_y_distance;
			switch ((uint8_t)probe_tile_kind_0_15)
			{
			case 3:
				jump_x = second_probe_x_0_15 & 0xFFFFu;
				tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				check_player_jump_collision(jump_x, tile_number, player, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
				break;
			case 1:
				set_player_state_3_or_2(player);
				break;
			case 2:
				set_player_state_2_or_3(player);
				break;
			case 5:
				set_player_state_6(player);
				break;
			case 0:
			case 4:
			case 6:
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
			case 13:
			case 14:
			case 15:
				set_player_state_1(player);
				break;
			}
		}
	}
	*p_jump_x_result = (*p_jump_x_result & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Shifts the probe position down by a fixed amount, then by the object's step runs the start handler
   (0), the jump launch (1), the landing (2) or the platform contact (3). */
void process_rider_physics(uint32_t object, uint32_t *p_jump_flag, uint32_t *p_tile_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint32_t tile_position = *p_tile_position;
	uint16_t y_position = 0;

	probe_y_0_15 = (uint16_t)(probe_y_0_15 + 0x10u);
	tile_position = (tile_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	tile_position = (tile_position & ~0xFFFFu) | (uint16_t)(tile_position + 0x10u);
	probe_tile_number_8_15 = tile_position;
	switch (OBJECT(object)->step)
	{
	case 0:
		set_rider_facing_by_position(tile_position, object, p_jump_flag, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		break;
	case 1:
		player_jump_set_vector(*p_jump_flag, tile_position, object, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		break;
	case 2:
		y_position = probe_y_0_15;
		resolve_physics_landing(*p_jump_flag, y_position, tile_position, object, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		break;
	case 3:
		resolve_rider_platform_contact(*p_jump_flag, tile_position, object, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		break;
	}
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
}

/* Updates the rider's map animations, advances its step, applies the offset of what it stands on, then
   faces it by its x position (mirrored when x is under 288) and starts animation 8. */
void set_rider_facing_by_position(uint32_t tile_number, uint32_t object, uint32_t *p_jump_flag, uint32_t *p_object_type, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t jump_flag = (uint16_t)*p_jump_flag;
	uint16_t y_position = 0;
	uint32_t ignored = 0, mirror_flag = 0;

	jump_flag = (jump_flag & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(jump_flag, y_position, tile_number, object, p_object_type, p_y_distance, p_updated_x_position, &ignored, p_target_slot);
	OBJECT(object)->step++;
	*p_object_type = (*p_object_type & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
	apply_offset_to_position(*p_object_type, object, *p_target_slot);
	mirror_flag = 0u;
	probe_x_8_15 = 0u;
	if (OBJECT(object)->x < 0x120u)
		mirror_flag = (uint8_t)(mirror_flag + 1u);
	OBJECT(object)->mirrored = mirror_flag;
	OBJECT(object)->animation = 8u;
	OBJECT(object)->animation_flags = 0u;
	*p_jump_flag = mirror_flag;
}

/* Applies the offset of what the rider stands on and, once its animation raises the flag bit, advances
   the step and launches the rider on a jump with a fixed speed, a direction flipped by its facing, and
   falling acceleration. */
void player_jump_set_vector(uint16_t x_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_direction, uint32_t *p_collision_speed, uint32_t *p_target_slot, uint32_t *p_target_slot_result)
{
	uint16_t y_position = 0;
	uint32_t object = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_collision_apply_offset(x_position, y_position, tile_number, player, 0u, p_collision_direction, p_collision_speed, p_target_slot, p_target_slot_result);
	if ((OBJECT(player)->animation_flags & 4u) != 0u)
	{
		OBJECT(player)->step++;
		*p_collision_direction = (*p_collision_direction & ~0xFFu) | 0x18u;
		if (OBJECT(player)->mirrored == 0u)
			*p_collision_direction = (*p_collision_direction & ~0xFFu) | (uint8_t)(0u - *p_collision_direction);
		*p_collision_speed = (*p_collision_speed & ~0xFFFFu) | 0x400u;
		ground_distance_0_7 = *p_collision_speed;
		OBJECT(player)->x_acceleration = 0;
		OBJECT(player)->y_acceleration = -0x40;
		object = player;
		*p_target_slot = set_sprite_direction_vector(*p_collision_direction, *p_collision_speed, object);
	}
}

/* Shifts the rider by its sprite offset, applies the ground's offset, updates its map direction and
   clamps its y speed; while it falls it plays animation 9 and, on reaching the ground, snaps y to it,
   clears its velocities, advances the step and starts the landing animation. */
void resolve_physics_landing(uint32_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint16_t speed = 0, x_position_2 = 0;
	uint32_t animation = 0, ignored = 0, ignored_2 = 0, y_position_2 = 0;
	uint16_t stack = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	speed = second_probe_x_0_15 & 0xFFFFu;
	x_position = apply_rider_sprite_offset(x_position, speed, object);
	probe_x_8_15 = x_position;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &ignored, p_target_slot);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &animation, p_target_slot);
	limit_object_fall_speed(object);
	if (OBJECT(object)->y_speed < 0)
	{
		OBJECT(object)->animation = 9u;
		OBJECT(object)->animation_flags = 0u;
		x_position_2 = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_enemy_ground_collision(x_position_2, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		animation = (uint16_t)x_position;
		fetch_x_offset_0_7 = animation;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &animation, &y_position_2, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found)
		{
			if ((uint8_t)probe_tile_kind_0_15 == 0xBu || (uint8_t)probe_tile_kind_0_15 == 0xCu)
			{
				*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(object)->y += *p_y_distance;
				clear_object_velocities(object);
				OBJECT(object)->step++;
				animation = 0xB0Au;
				fetch_x_offset_0_7 = 0xB0Au;
				if ((uint8_t)OBJECT(object)->link != 0xEu)
				{
					animation = animation >> 8;
					fetch_x_offset_0_7 = animation;
				}
				OBJECT(object)->animation = animation;
				OBJECT(object)->animation_flags = 0u;
			}
			else if ((uint8_t)probe_tile_kind_0_15 < 8u && (uint8_t)probe_tile_kind_0_15 != 5u)
			{
				if ((uint8_t)probe_tile_kind_0_15 != 3u)
				{
					*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(object)->y += *p_y_distance;
					clear_object_velocities(object);
					OBJECT(object)->step++;
					animation = 0xB0Au;
					fetch_x_offset_0_7 = 0xB0Au;
					if ((uint8_t)OBJECT(object)->link != 0xEu)
					{
						animation = animation >> 8;
						fetch_x_offset_0_7 = animation;
					}
					OBJECT(object)->animation = animation;
					OBJECT(object)->animation_flags = 0u;
				}
				else
				{
					*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					stack = *p_y_distance;
					x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
					animation = (uint16_t)x_position;
					fetch_x_offset_0_7 = animation;
					y_position_2 = (uint16_t)(y_position - 8u);
					check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &animation, &y_position_2, p_target_slot, &ground_found, &ignored_3);
					probe_tile_kind_0_15 = *p_collision_tile;
					if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
					{
						*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
						ground_distance_0_7 = *p_y_distance;
						*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						OBJECT(object)->y += *p_y_distance;
						clear_object_velocities(object);
						OBJECT(object)->step++;
						animation = 0xB0Au;
						fetch_x_offset_0_7 = 0xB0Au;
						if ((uint8_t)OBJECT(object)->link != 0xEu)
						{
							animation = animation >> 8;
							fetch_x_offset_0_7 = animation;
						}
						OBJECT(object)->animation = animation;
						OBJECT(object)->animation_flags = 0u;
					}
					else
					{
						*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
						ground_distance_0_7 = *p_y_distance;
					}
				}
			}
		}
	}
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (animation & 0xFFFFu);
}

/* Shifts the rider by its sprite offset, applies the offset of what it stands on and updates its map
   animations, then once its animation raises the flag bit advances its script position, clears its
   second step counter and sets its draw order to 8. */
void resolve_rider_platform_contact(uint32_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint16_t speed = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	speed = second_probe_x_0_15 & 0xFFFFu;
	x_position = apply_rider_sprite_offset(x_position, speed, object);
	probe_x_8_15 = x_position;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &ignored, p_target_slot);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_y_position, &ignored_2, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->script_position++;
		OBJECT(object)->sub_step = 0u;
		OBJECT(object)->draw_order = 8u;
	}
}

/* Moves the first probe x one pixel and the second probe x thirty-one pixels in a direction set by
   whether the object is mirrored, and returns the moved first x. */
uint32_t apply_rider_sprite_offset(uint32_t coord, uint16_t speed, uint32_t object)
{
	uint16_t centre_offset = 0, probe_reach = 0;

	centre_offset = 0x10u;
	if (OBJECT(object)->mirrored != 0u)
		centre_offset = (uint16_t)(0u - centre_offset);
	coord = (coord & ~0xFFFFu) | (uint16_t)(coord + centre_offset);
	speed -= centre_offset;
	probe_reach = 0xFu;
	if (OBJECT(object)->mirrored == 0u)
		probe_reach = (uint16_t)(0u - probe_reach);
	coord = (coord & ~0xFFFFu) | (uint16_t)(coord + probe_reach);
	second_probe_x_0_15 = (uint16_t)(speed + probe_reach);
	return coord;
}

/* Runs the object's collision-based movement state machine by handing run_rider_state_logic the
   collision box and its table of handlers, which it indexes by the object's action. */
void run_rider_collision_handler(uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_code_table)
{
	uint32_t ignored = 0, position_data = 0;

	position_data = rider_collision_probe_box_ADDRESS;
	*p_code_table = code_table_01c4d8_ADDRESS;
	run_rider_state_logic(object, position_data, &ignored, p_tile_number, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
}

/* Empty function with no body; a placeholder or stub with no effect. */
void empty_placeholder_one(void)
{
}

/* Empty function with no body; a placeholder or stub with no effect. */
void empty_placeholder_two(void)
{
}

/* Runs the direction handler for the object's step: knockback start (0), waiting for the animation flag
   (1) or the blink-and-remove countdown (2). */
void dispatch_rider_direction_action(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_code_table)
{
	switch (OBJECT(object)->step)
	{
	case 0:
		resolve_rider_direction_knockback(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 1:
		resolve_rider_direction_clear_flag(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 2:
		*p_target_slot = fetch_x_offset_16_31 & ~0xFFFFu;
		blink_and_remove_object(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	}
}

/* Updates the rider's map direction, clears its knockback (advancing the step) and starts animation 5,
   or animation 11 when the first byte of its link is set. */
void resolve_rider_direction_knockback(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_y_position, p_target_slot);
	clear_object_knockback(object);
	if ((uint8_t)(OBJECT(object)->link >> 24u) == 0u)
		OBJECT(object)->animation = 5u;
	else
		OBJECT(object)->animation = 0xBu;
}

/* Updates the rider's map direction and, once its animation raises the flag bit, clears that bit on the
   rider and its linked part, advances the step and starts a 63 frame countdown in action_time. */
void resolve_rider_direction_clear_flag(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_y_position, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->animation_flags &= ~4u;
		if ((uint8_t)(OBJECT(object)->link >> 24u) == 0u)
			OBJECT(object + 0x100u)->animation_flags &= ~4u;
		else
			OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object)->step++;
		OBJECT(object)->action_time = 0x3Fu;
	}
}

/* Runs the collision handler for the object's step: knockback start (0), bounce wait (1), map step
   collision (2), vertical step collision (3) or the blink-and-remove countdown (4). */
void dispatch_rider_collision_action(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_code_table)
{
	switch (OBJECT(object)->step)
	{
	case 0:
		rider_map_step_knockback(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 1:
		rider_map_step_bounce(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 2:
		check_object_map_step_collision(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 3:
		check_object_step_collision_y(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 4:
		*p_target_slot = fetch_x_offset_16_31 & ~0xFFFFu;
		blink_and_remove_object(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	}
}

/* Updates the rider's map direction, clears its knockback and turns it a quarter turn (the other way
   when bit 7 of hit is set), copying the angle to its linked part and starting animation 6, or 12 when
   the first byte of its link is set. */
void rider_map_step_knockback(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint8_t angle = 0;
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
	clear_object_knockback(object);
	angle = 0x40u;
	if ((OBJECT(object)->hit & 0x80u) != 0u)
		angle = (uint8_t)(0u - angle);
	OBJECT(object)->angle = angle;
	if ((uint8_t)(OBJECT(object)->link >> 24u) == 0u)
	{
		OBJECT(object + 0x100u)->angle = angle;
		OBJECT(object)->animation = 6u;
		return;
	}
	OBJECT(object + 0x80u)->angle = angle;
	OBJECT(object)->animation = 0xCu;
}

/* Updates the rider's map direction and, once its animation raises the flag bit, advances the step,
   clears that bit and sets its y acceleration so that it falls. */
void rider_map_step_bounce(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		clear_object_bit_two(object);
		OBJECT(object)->y_acceleration = -0x40;
	}
}

/* Clamps the object's y speed and steps it along the map direction; while it is falling it also checks
   the ground below and on landing stops it, advances the step and bounces it back up with a fixed speed. */
void check_object_map_step_collision(uint16_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_carry_extend)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint32_t ignored = 0, object_2 = 0, y_position = 0;
	uint16_t stack = 0, saved_probe_tile_kind_0 = 0;

	limit_object_fall_speed(object);
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) >= 0)
	{
		map_step_direction(direction, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_carry_extend);
		return;
	}
	map_step_direction(direction, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, &ignored);
	direction = (direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_target_slot = (*p_target_slot & ~0xFFFFu) | direction;
	fetch_x_offset_0_7 = *p_target_slot;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_target_slot, &y_position, p_carry_extend, &ground_found, &ignored_2);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found && (uint8_t)probe_tile_kind_0_15 < 8u)
	{
		OBJECT(object)->x_speed = 0;
		saved_probe_tile_kind_0 = probe_tile_kind_0_15;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		stack = *p_y_distance;
		direction = (direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_target_slot = (*p_target_slot & ~0xFFFFu) | direction;
		fetch_x_offset_0_7 = *p_target_slot;
		y_position = 0xFFE8u;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_target_slot, &y_position, p_carry_extend, &ground_found, &ignored_2);
		if (ground_found == 0u || (uint8_t)*p_collision_tile != 3u)
		{
			*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
			*p_y_distance = (int16_t)stack;
			OBJECT(object)->y += *p_y_distance;
			clear_object_velocities(object);
			clear_object_bit_two(object);
			OBJECT(object)->step++;
			OBJECT(object)->y_acceleration = -0x40;
			*p_collision_tile &= ~0xFFu;
			*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x240u;
			ground_distance_0_7 = *p_y_distance;
			object_2 = object;
			*p_target_slot = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
			return;
		}
		*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
		probe_tile_kind_0_15 = *p_collision_tile;
		*p_y_distance = (int16_t)stack;
		ground_distance_0_7 = *p_y_distance;
	}
}

/* Checks the map collision at the object's position and updates its facing direction, forwarding the
   target slot result. */
void map_step_direction(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	check_map_collision_direction(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
}

/* Steps the object along the map direction and clamps its y speed; when it is falling and reaches the
   ground it snaps y to it, clears its velocities, advances the step and starts a 63 frame countdown in
   action_time. */
void check_object_step_collision_y(uint16_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_carry_extend)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t target_slot = 0, y_position = 0;
	uint16_t stack = 0;

	map_step_direction(direction, tile_number, object, p_collision_tile, p_y_distance, &target_slot, p_carry_extend);
	limit_object_fall_speed(object);
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) < 0)
	{
		direction = (direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		target_slot = direction;
		fetch_x_offset_0_7 = target_slot;
		y_position = palettes_00fff0_ADDRESS;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &target_slot, &y_position, p_carry_extend, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found && (uint8_t)probe_tile_kind_0_15 < 8u)
		{
			if ((uint8_t)probe_tile_kind_0_15 != 3u)
			{
				*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(object)->y += *p_y_distance;
				clear_object_velocities(object);
				clear_object_bit_two(object);
				OBJECT(object)->step++;
				OBJECT(object)->action_time = 0x3Fu;
			}
			else
			{
				*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				stack = *p_y_distance;
				direction = (direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
				target_slot = direction;
				fetch_x_offset_0_7 = target_slot;
				y_position = 0xFFE8u;
				check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &target_slot, &y_position, p_carry_extend, &ground_found, &ignored);
				probe_tile_kind_0_15 = *p_collision_tile;
				if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
				{
					*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
					ground_distance_0_7 = *p_y_distance;
					*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(object)->y += *p_y_distance;
					clear_object_velocities(object);
					clear_object_bit_two(object);
					OBJECT(object)->step++;
					OBJECT(object)->action_time = 0x3Fu;
				}
				else
				{
					*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
					ground_distance_0_7 = *p_y_distance;
				}
			}
		}
	}
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (target_slot & 0xFFFFu);
}

/* Steps the object along its map direction, then blinks it and its linked part by setting or clearing
   bit 7 of their flags from a bit mask table indexed by action_time, and counts action_time down; when
   it expires it clears the object's flags, contact mask and draw fields to remove it. */
void blink_and_remove_object(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_carry_extend)
{
	uint32_t target_slot = *p_target_slot;
	uint8_t visibility_bit_index = 0;
	uint16_t action_time = 0;

	map_step_direction(direction, tile_number, object, p_collision_tile, p_y_distance, &target_slot, p_carry_extend);
	target_slot = LINKED(target_slot, OBJECT(object)->action_time);
	visibility_bit_index = (uint16_t)target_slot;
	target_slot = LINKED(target_slot, (uint16_t)target_slot >> 4);
	target_slot = LINKED(target_slot, (uint16_t)(target_slot << 1));
	target_slot = LINKED(target_slot, bit_masks_01e57a[(uint16_t)target_slot / 2u]);
	if ((target_slot & shl32(1u, (int)(visibility_bit_index & 0xFu))) != 0u)
	{
		OBJECT(object)->flags |= 0x80u;
		if ((uint8_t)(OBJECT(object)->link >> 24u) == 0u)
			OBJECT(object + 0x100u)->flags |= 0x80u;
		else
			OBJECT(object + 0x80u)->flags |= 0x80u;
	}
	else
	{
		OBJECT(object)->flags &= 0x7Fu;
		if ((uint8_t)(OBJECT(object)->link >> 24u) == 0u)
			OBJECT(object + 0x100u)->flags &= 0x7Fu;
		else
			OBJECT(object + 0x80u)->flags &= 0x7Fu;
	}
	action_time = OBJECT(object)->action_time;
	OBJECT(object)->action_time = action_time - 1u;
	if (action_time == 0u)
	{
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
		OBJECT(object)->sprite_control = 0u;
		OBJECT(object)->draw_order = 0u;
		OBJECT(object)->frame_extra = 0u;
	}
	fetch_x_offset_0_7 = target_slot;
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (target_slot & 0xFFFFu);
}

/* Runs the step handler for the object's step: knockback speed (0), launch upward (1), horizontal map
   collision (2), vertical map collision (3) or the blink-and-remove countdown of its parts (4). */
void dispatch_rider_step_action(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_code_table)
{
	switch (OBJECT(object)->step)
	{
	case 0:
		rider_map_step_knockback_speed(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 1:
		rider_map_step_launch_up(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 2:
		resolve_horizontal_map_collision(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 3:
		resolve_vertical_map_collision(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 4:
		*p_target_slot = fetch_x_offset_16_31 & ~0xFFFFu;
		blink_parts_and_remove_object(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	}
}

/* Updates the rider's map direction, then clears its knockback and sets the angle of its two linked
   blocks for the side it was hit from. */
void rider_map_step_knockback_speed(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
	set_knockback_speed(object);
}

/* Clears the object's knockback, sets the angle of the two blocks after it to a quarter turn (the other
   way when bit 7 of hit is set) and starts animation 20. */
void set_knockback_speed(uint32_t object)
{
	uint8_t angle = 0;

	clear_object_knockback(object);
	angle = 0x40u;
	if ((OBJECT(object)->hit & 0x80u) != 0u)
		angle = (uint8_t)(0u - angle);
	OBJECT(object + 0x80u)->angle = angle;
	OBJECT(object + 0x100u)->angle = angle;
	OBJECT(object)->animation = 0x14u;
}

/* Updates the rider's map direction, then lets fire_object_upward launch it. */
void rider_map_step_launch_up(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_direction, uint32_t *p_target_slot_out)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_direction, p_target_slot_out);
	fire_object_upward(object, p_speed, p_direction);
}

/* Once the next block's animation raises the flag bit, advances the step, clears that bit on the two
   blocks after the object and launches it upward with a fixed speed, leaning to the side its angle
   gives, with falling acceleration. */
void fire_object_upward(uint32_t object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t launch_direction = 0;
	uint32_t object_2 = 0;

	if ((OBJECT(object + 0x80u)->animation_flags & 4u) == 0u)
		return;
	OBJECT(object)->step++;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	launch_direction = 0x10u;
	if (OBJECT(object)->angle != 0u)
		launch_direction = (uint8_t)(0u - launch_direction);
	speed = 0x140u;
	ground_distance_0_7 = 0x140u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	object_2 = object;
	*p_direction = set_sprite_direction_vector(launch_direction, speed, object_2);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Clamps the object's y speed and steps it along the map direction; at rest it clears the animation flag
   bit of its two linked blocks, and while it is falling it checks the ground and on landing stops it,
   advances the step and bounces it up with a fixed speed. */
void resolve_horizontal_map_collision(uint16_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint32_t ignored = 0, object_2 = 0, y_position = 0;
	uint16_t stack = 0, saved_probe_tile_kind_0 = 0;

	limit_object_fall_speed(object);
	if (OBJECT(object)->y_speed >= 0)
	{
		if ((uint16_t)OBJECT(object)->y_speed == 0u)
		{
			OBJECT(object + 0x80u)->animation_flags &= ~4u;
			OBJECT(object + 0x100u)->animation_flags &= ~4u;
		}
		map_step_direction(direction, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	}
	map_step_direction(direction, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, &ignored);
	direction = (direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_target_slot = (*p_target_slot & ~0xFFFFu) | direction;
	fetch_x_offset_0_7 = *p_target_slot;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_target_slot, &y_position, p_target_slot_out, &ground_found, &ignored_2);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found && (uint8_t)probe_tile_kind_0_15 < 8u)
	{
		if ((uint8_t)probe_tile_kind_0_15 != 3u)
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_y_distance;
			clear_object_velocities(object);
			OBJECT(object + 0x80u)->animation_flags &= ~4u;
			OBJECT(object + 0x100u)->animation_flags &= ~4u;
			OBJECT(object)->step++;
			OBJECT(object)->y_acceleration = -0x40;
			*p_collision_tile &= ~0xFFu;
			*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x240u;
			ground_distance_0_7 = *p_y_distance;
			object_2 = object;
			*p_target_slot = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
			return;
		}
		OBJECT(object)->x_speed = 0;
		saved_probe_tile_kind_0 = probe_tile_kind_0_15;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		stack = *p_y_distance;
		direction = (direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_target_slot = (*p_target_slot & ~0xFFFFu) | direction;
		fetch_x_offset_0_7 = *p_target_slot;
		y_position = 0xFFE8u;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_target_slot, &y_position, p_target_slot_out, &ground_found, &ignored_2);
		if (ground_found == 0u || (uint8_t)*p_collision_tile != 3u)
		{
			*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
			*p_y_distance = (int16_t)stack;
			ground_distance_0_7 = *p_y_distance;
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_y_distance;
			clear_object_velocities(object);
			OBJECT(object + 0x80u)->animation_flags &= ~4u;
			OBJECT(object + 0x100u)->animation_flags &= ~4u;
			OBJECT(object)->step++;
			OBJECT(object)->y_acceleration = -0x40;
			*p_collision_tile &= ~0xFFu;
			*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x240u;
			ground_distance_0_7 = *p_y_distance;
			object_2 = object;
			*p_target_slot = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
			return;
		}
		*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
		probe_tile_kind_0_15 = *p_collision_tile;
		*p_y_distance = (int16_t)stack;
		ground_distance_0_7 = *p_y_distance;
	}
}

/* Steps the object along the map direction and clamps its y speed; when it is falling and reaches the
   ground it snaps y to it, clears its velocities and the animation flag bit of its two linked blocks,
   advances the step and starts a 63 frame countdown in action_time. */
void resolve_vertical_map_collision(uint16_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t target_slot = 0, y_position = 0;
	uint16_t stack = 0;

	map_step_direction(direction, tile_number, object, p_collision_tile, p_y_distance, &target_slot, p_target_slot_out);
	limit_object_fall_speed(object);
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) < 0)
	{
		direction = (direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		target_slot = direction;
		fetch_x_offset_0_7 = target_slot;
		y_position = palettes_00fff0_ADDRESS;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &target_slot, &y_position, p_target_slot_out, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found && (uint8_t)probe_tile_kind_0_15 < 8u)
		{
			if ((uint8_t)probe_tile_kind_0_15 != 3u)
			{
				*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(object)->y += *p_y_distance;
				clear_object_velocities(object);
				OBJECT(object + 0x80u)->animation_flags &= ~4u;
				OBJECT(object + 0x100u)->animation_flags &= ~4u;
				OBJECT(object)->step++;
				OBJECT(object)->action_time = 0x3Fu;
			}
			else
			{
				*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				stack = *p_y_distance;
				direction = (direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
				target_slot = direction;
				fetch_x_offset_0_7 = target_slot;
				y_position = 0xFFE8u;
				check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &target_slot, &y_position, p_target_slot_out, &ground_found, &ignored);
				probe_tile_kind_0_15 = *p_collision_tile;
				if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
				{
					*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
					ground_distance_0_7 = *p_y_distance;
					*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(object)->y += *p_y_distance;
					clear_object_velocities(object);
					OBJECT(object + 0x80u)->animation_flags &= ~4u;
					OBJECT(object + 0x100u)->animation_flags &= ~4u;
					OBJECT(object)->step++;
					OBJECT(object)->action_time = 0x3Fu;
				}
				else
				{
					*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
					ground_distance_0_7 = *p_y_distance;
				}
			}
		}
	}
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (target_slot & 0xFFFFu);
}

/* Steps the rider along the map direction, blinks its two linked blocks by setting or clearing bit 7 of
   their flags from a bit mask table indexed by action_time, and counts action_time down; when it expires
   it clears the rider's own flags, contact mask and draw fields to remove it. */
void blink_parts_and_remove_object(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t target_slot = *p_target_slot;
	uint8_t visibility_bit_index = 0;
	uint16_t action_time = 0;

	map_step_direction(direction, tile_number, object, p_collision_tile, p_y_distance, &target_slot, p_target_slot_out);
	target_slot = LINKED(target_slot, OBJECT(object)->action_time);
	visibility_bit_index = (uint16_t)target_slot;
	target_slot = LINKED(target_slot, (uint16_t)target_slot >> 4);
	target_slot = LINKED(target_slot, (uint16_t)(target_slot << 1));
	target_slot = LINKED(target_slot, bit_masks_01e57a[(uint16_t)target_slot / 2u]);
	if ((target_slot & shl32(1u, (int)(visibility_bit_index & 0xFu))) != 0u)
	{
		OBJECT(object + 0x80u)->flags |= 0x80u;
		OBJECT(object + 0x100u)->flags |= 0x80u;
	}
	else
	{
		OBJECT(object + 0x80u)->flags &= 0x7Fu;
		OBJECT(object + 0x100u)->flags &= 0x7Fu;
	}
	action_time = OBJECT(object)->action_time;
	OBJECT(object)->action_time = action_time - 1u;
	if (action_time == 0u)
	{
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
		OBJECT(object)->sprite_control = 0u;
		OBJECT(object)->draw_order = 0u;
		OBJECT(object)->frame_extra = 0u;
	}
	fetch_x_offset_0_7 = target_slot;
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (target_slot & 0xFFFFu);
}

/* Runs the rider's map step by its step: clears its knockback and starts animation 16 (step 0), or
   removes it once its animation ends (step 1). */
void rider_step_normal(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	switch (OBJECT(object)->step)
	{
	case 0:
		rider_map_step_set_state(direction, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 1:
		remove_rider_after_animation(direction, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	}
}

/* Updates the rider's map direction, clears its knockback (advancing the step) and starts animation 16. */
void rider_map_step_set_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
	clear_object_knockback(object);
	OBJECT(object)->animation = 0x10u;
}

/* Runs the rider's knockback step by its step: clears its knockback and starts animation 28 (step 0), or
   removes it once its animation ends (step 1). */
void rider_step_knockback_check(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	switch (OBJECT(object)->step)
	{
	case 0:
		rider_step_clear_knockback(direction, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 1:
		remove_rider_after_animation(direction, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	}
}

/* Updates the rider's map direction, clears its knockback (advancing the step) and starts animation 28. */
void rider_step_clear_knockback(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	clear_object_knockback(object);
	OBJECT(object)->animation = 0x1Cu;
}

/* Updates the rider's map direction and, once its animation raises the flag bit, removes it by clearing
   its flags, contact mask, rest_y, sprite control, draw order and frame_extra. */
void remove_rider_after_animation(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
		OBJECT(object)->sprite_control = 0u;
		OBJECT(object)->draw_order = 0u;
		OBJECT(object)->frame_extra = 0u;
	}
}

/* Clears bit 2 of the object's animation_flags and of its linked part's: the block two ahead when the
   first byte of its link is zero, otherwise the next block. */
void clear_object_bit_two(uint32_t object)
{
	OBJECT(object)->animation_flags &= ~4u;
	if ((uint8_t)(OBJECT(object)->link >> 24u) == 0u)
		OBJECT(object + 0x100u)->animation_flags &= ~4u;
	else
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
}

/* Advances the object's step, clears bit 3 of its flags and its mirrored flag, and clears its velocities
   and animation flags. */
void clear_object_knockback(uint32_t object)
{
	OBJECT(object)->step++;
	OBJECT(object)->flags &= ~8u;
	OBJECT(object)->mirrored = 0u;
	clear_object_velocities(object);
	OBJECT(object)->animation_flags = 0u;
}

/* Runs the player's recovery by its step: knockback start (0), the fall after its animation (1), the hop
   at the ground line (2), the landing (3) or nothing (4). */
void rider_step_recovery(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	switch (OBJECT(object)->step)
	{
	case 0:
		rider_map_step_knockback(direction, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		break;
	case 1:
		start_player_fall_after_animation(object);
		break;
	case 2:
		hop_player_at_ground_line(object);
		break;
	case 3:
		land_player_at_ground_line(object);
		break;
	case 4:
		empty_placeholder_three();
		break;
	}
}

/* Once the player's animation raises the flag bit, advances the step, clears that bit, sets the draw
   order of the player and its next block to 2 and sets its y acceleration so that it falls. */
void start_player_fall_after_animation(uint32_t player)
{
	if ((OBJECT(player)->animation_flags & 4u) != 0u)
	{
		OBJECT(player)->step++;
		clear_object_bit_two(player);
		OBJECT(player)->draw_order = 2u;
		OBJECT(player + 0x80u)->draw_order = 2u;
		OBJECT(player)->y_acceleration = -0x40;
	}
}

/* While the player is falling, checks whether it has reached the stage's ground line; on reaching it,
   snaps y to the line, flips bit 5 of its flags, stops its horizontal motion, advances the step and
   gives it a small upward hop. */
void hop_player_at_ground_line(uint32_t player)
{
	uint16_t ground_check_y = 0;
	uint32_t y = 0;

	limit_object_fall_speed(player);
	if ((int8_t)(uint8_t)(OBJECT(player)->y_speed >> 8u) >= 0)
		return;
	ground_check_y = (uint16_t)(OBJECT(player)->y - 0x10u);
	y = get_stage_ground_line(0u);
	probe_x_8_15 = y;
	if ((int16_t)ground_check_y <= (int16_t)y)
	{
		y = (uint16_t)(y + 0x10u);
		probe_x_8_15 = y;
		OBJECT(player)->y = y;
		OBJECT(player)->flags ^= 0x20u;
		OBJECT(player)->x_acceleration = 0;
		OBJECT(player)->x_speed = 0;
		clear_object_bit_two(player);
		OBJECT(player)->step++;
		OBJECT(player)->y_acceleration = -0x40;
		OBJECT(player)->y_speed = 0x180;
	}
}

/* While the player is falling, checks whether it has reached the stage's ground line; on reaching it,
   snaps y to the line, clears its velocities and the animation flag bit, and advances the step. */
void land_player_at_ground_line(uint32_t player)
{
	uint16_t ground_check_y = 0;
	uint32_t y = 0;

	limit_object_fall_speed(player);
	if ((int8_t)(uint8_t)(OBJECT(player)->y_speed >> 8u) >= 0)
		return;
	ground_check_y = (uint16_t)(OBJECT(player)->y - 0x10u);
	y = get_stage_ground_line(0u);
	probe_x_8_15 = y;
	if ((int16_t)y < (int16_t)ground_check_y)
	{
		empty_placeholder_three();
		return;
	}
	y = (uint16_t)(y + 0x10u);
	OBJECT(player)->y = y;
	clear_object_velocities(player);
	clear_object_bit_two(player);
	OBJECT(player)->step++;
	probe_x_8_15 = y;
	empty_placeholder_three();
}

/* Empty function with no body; a placeholder or stub with no effect. */
void empty_placeholder_three(void)
{
}

/* Returns the stage's ground line y in the low word of its argument: 104 on stage number 1 and 8 on
   every other stage. */
uint32_t get_stage_ground_line(uint32_t value)
{
	value = (value & ~0xFFFFu) | 0x68u;
	if (stage_number != 1u)
		value = (value & ~0xFFFFu) | 8u;
	return value;
}

/* Runs the post-step handler for the object's step: knockback speed (0), launch upward (1), bounce off
   the ground (2), landing with a countdown (3) or the blink-and-remove countdown of its parts (4). */
void dispatch_rider_post_step_action(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_code_table)
{
	switch (OBJECT(object)->step)
	{
	case 0:
		set_knockback_speed(object);
		return;
	case 1:
		fire_object_upward(object, p_y_distance, p_target_slot);
		return;
	case 4:
		*p_target_slot = fetch_x_offset_16_31 & ~0xFFFFu;
		blink_parts_and_remove_object(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 2:
		clamp_object_to_ground(object, p_y_distance, p_target_slot);
		return;
	case 3:
		land_player_and_start_countdown(object);
		return;
	}
}

/* Clamps the object's y speed; once it is falling and has reached the ground it snaps y to it, clears
   its velocities and the animation flag bit of its two linked blocks, advances the step and bounces it
   upward with a fixed speed, and at rest it only clears those flag bits. */
void clamp_object_to_ground(uint32_t object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;
	uint32_t object_2 = 0;

	limit_object_fall_speed(object);
	if (OBJECT(object)->y_speed >= 0)
	{
		if ((uint16_t)OBJECT(object)->y_speed != 0u)
			return;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object + 0x100u)->animation_flags &= ~4u;
		return;
	}
	if ((int16_t)(OBJECT(object)->y - 0x10u) > 0x88)
		return;
	OBJECT(object)->y = 0x98u;
	clear_object_velocities(object);
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	OBJECT(object)->step++;
	OBJECT(object)->y_acceleration = -0x40;
	direction = 0u;
	speed = 0x240u;
	ground_distance_0_7 = 0x240u;
	object_2 = object;
	*p_direction = set_sprite_direction_vector(direction, speed, object_2);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* When the player is falling and reaches the ground it snaps y to it, clears its velocities and the
   animation flag bit of its two linked blocks, advances the step and starts a 63 frame countdown in
   action_time. */
void land_player_and_start_countdown(uint32_t player)
{
	limit_object_fall_speed(player);
	if ((int8_t)(uint8_t)(OBJECT(player)->y_speed >> 8u) < 0 && (int16_t)(OBJECT(player)->y - 0x10u) <= 0x88)
	{
		OBJECT(player)->y = 0x98u;
		clear_object_velocities(player);
		OBJECT(player + 0x80u)->animation_flags &= ~4u;
		OBJECT(player + 0x100u)->animation_flags &= ~4u;
		OBJECT(player)->step++;
		OBJECT(player)->action_time = 0x3Fu;
	}
}

/* Limits the object's fall speed: when y_speed is more negative than the terminal fall speed it is set
   to that speed and y_acceleration is cleared. */
void limit_object_fall_speed(uint32_t object)
{
	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
}

/* Step handler for one kind of rider object: counts down the action_time of the object in the next slot,
   then runs run_rider_state_dispatch with this kind's probe box and handler table, which pick the
   handler by the object's action. */
void step_rider_with_probe_box(uint32_t object, uint32_t *p_text_number, uint32_t *p_box_flags, uint32_t *p_colour, uint32_t *p_text_position, uint32_t *p_extra_flags, uint32_t *p_code_table)
{
	uint32_t position_data = 0;

	if (OBJECT(object + 0x80u)->action_time != 0u)
		OBJECT(object + 0x80u)->action_time--;
	position_data = rider_state_probe_box_a_ADDRESS;
	*p_code_table = code_table_01cb3c_ADDRESS;
	run_rider_state_dispatch(object, position_data, p_text_number, p_box_flags, p_colour, p_text_position, p_extra_flags, p_code_table);
}

/* Loads the probe offsets and tile number from the box data into the probe variables (negating the
   second x offset when the object's angle is negative), then calls the handler its table lists for the
   object's action. */
void run_rider_state_logic(uint32_t rider, uint32_t position_data, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint16_t second_x_offset = 0;
	uint32_t jump_target = 0;

	*p_x_position = (*p_x_position & ~0xFFFFu) | RIDER_PROBE_OFFSETS(position_data)->x;
	probe_x_8_15 = *p_x_position;
	position_data += 2u;
	probe_y_0_15 = RIDER_PROBE_OFFSETS(position_data - 0x2u)->y;
	position_data += 2u;
	second_x_offset = RIDER_PROBE_OFFSETS(position_data - 0x4u)->second_x;
	second_probe_x_0_15 = second_x_offset;
	tile_number = (tile_number & ~0xFFFFu) | RIDER_PROBE_OFFSETS(position_data - 0x4u)->tile_data;
	probe_tile_number_8_15 = tile_number;
	if ((int8_t)OBJECT(rider)->angle < 0)
		second_probe_x_0_15 = (uint16_t)(0u - second_x_offset);
	jump_target = mem_read32(*p_target_slot + (OBJECT(rider)->action << 2));
	switch (jump_target)
	{
	case update_rider_map_collisions_ADDRESS:
		update_rider_map_collisions(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case resolve_player_rider_collisions_ADDRESS:
		resolve_player_rider_collisions(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case handle_rider_downward_shooting_ADDRESS:
		handle_rider_downward_shooting(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case handle_rider_upward_shooting_ADDRESS:
		handle_rider_upward_shooting(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_collision_bounce_check_ADDRESS:
		rider_collision_bounce_check(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_collision_direction_check_ADDRESS:
		rider_collision_direction_check(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_collision_knockback_check_ADDRESS:
		rider_collision_knockback_check(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_platform_jump_collision_check_ADDRESS:
		rider_platform_jump_collision_check(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case process_rider_physics_ADDRESS:
		process_rider_physics(rider, p_x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case empty_placeholder_one_ADDRESS:
		empty_placeholder_one();
		break;
	case empty_placeholder_two_ADDRESS:
		empty_placeholder_two();
		break;
	case dispatch_rider_direction_action_ADDRESS:
		dispatch_rider_direction_action(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_collision_action_ADDRESS:
		dispatch_rider_collision_action(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_step_action_ADDRESS:
		dispatch_rider_step_action(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_step_normal_ADDRESS:
		rider_step_normal(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_step_knockback_check_ADDRESS:
		rider_step_knockback_check(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_step_recovery_ADDRESS:
		rider_step_recovery(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_post_step_action_ADDRESS:
		dispatch_rider_post_step_action(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case resolve_rider_map_sprite_hit_ADDRESS:
		resolve_rider_map_sprite_hit(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case resolve_rider_collision_state_ADDRESS:
		resolve_rider_collision_state(tile_number, rider, p_x_position, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case update_rider_mounted_state_ADDRESS:
		update_rider_mounted_state(tile_number, rider, p_x_position, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case update_rider_platform_state_ADDRESS:
		update_rider_platform_state(tile_number, rider, p_x_position, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case check_rider_map_and_shoot_ADDRESS:
		check_rider_map_and_shoot(tile_number, rider, p_x_position, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_step_jump_and_landing_ADDRESS:
		rider_step_jump_and_landing(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_dispatch_collision_substates_ADDRESS:
		rider_dispatch_collision_substates(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case enemy_state_collision_dispatch_ADDRESS:
		enemy_state_collision_dispatch(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_movement_and_bounce_ADDRESS:
		rider_movement_and_bounce(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_collision_dispatch_ADDRESS:
		rider_collision_dispatch(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_dispatch_platform_states_ADDRESS:
		rider_dispatch_platform_states(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_dispatch_jump_states_ADDRESS:
		rider_dispatch_jump_states(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_check_vertical_proximity_walk_ADDRESS:
		rider_check_vertical_proximity_walk(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_check_vertical_proximity_fall_ADDRESS:
		rider_check_vertical_proximity_fall(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_dispatch_platform_fall_ADDRESS:
		rider_dispatch_platform_fall(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_update_state_transitions_ADDRESS:
		rider_update_state_transitions(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_dispatch_state_with_animations_ADDRESS:
		rider_dispatch_state_with_animations(rider, p_x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_collision_check_ADDRESS:
		dispatch_rider_collision_check(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case handle_rider_mounted_physics_ADDRESS:
		handle_rider_mounted_physics(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_main_state_ADDRESS:
		dispatch_rider_main_state(rider, p_x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_hit_type_a_ADDRESS:
		dispatch_rider_hit_type_a(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_hit_type_b_ADDRESS:
		dispatch_rider_hit_type_b(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_shot_hit_types_ADDRESS:
		dispatch_rider_shot_hit_types(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case handle_rider_platform_landing_ADDRESS:
		handle_rider_platform_landing(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case resolve_rider_sprite_collisions_ADDRESS:
		resolve_rider_sprite_collisions(tile_number, rider, p_x_position, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case update_rider_surface_state_ADDRESS:
		update_rider_surface_state(tile_number, rider, p_x_position, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_check_platform_landing_ADDRESS:
		rider_check_platform_landing(tile_number, rider, p_x_position, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case resolve_rider_platform_collision_ADDRESS:
		resolve_rider_platform_collision(tile_number, rider, p_x_position, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case resolve_state_landing_ADDRESS:
		resolve_state_landing(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_ground_surface_check_ADDRESS:
		rider_ground_surface_check(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_map_bounce_check_ADDRESS:
		rider_map_bounce_check(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_map_stop_or_launch_ADDRESS:
		rider_map_stop_or_launch(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_collision_state_dispatch_ADDRESS:
		rider_collision_state_dispatch(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_state_update_ADDRESS:
		dispatch_rider_state_update(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_movement_state_dispatch_ADDRESS:
		rider_movement_state_dispatch(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_jump_up_to_surface_ADDRESS:
		rider_jump_up_to_surface(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_dismount_on_platform_ADDRESS:
		rider_dismount_on_platform(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_map_animations_update_ADDRESS:
		rider_map_animations_update(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_landing_animations_ADDRESS:
		rider_landing_animations(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_dismount_handler_ADDRESS:
		rider_dismount_handler(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_landing_collision_check_ADDRESS:
		rider_landing_collision_check(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_state_twenty_update_ADDRESS:
		rider_state_twenty_update(rider, p_x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_walk_direction_check_ADDRESS:
		rider_walk_direction_check(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_walk_landing_direction_ADDRESS:
		rider_walk_landing_direction(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_multi_state_dispatch_ADDRESS:
		rider_multi_state_dispatch(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_collision_state_ADDRESS:
		dispatch_rider_collision_state(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_landing_state_ADDRESS:
		dispatch_rider_landing_state(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_map_anim_sprite_collision_ADDRESS:
		rider_map_anim_sprite_collision(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case check_rider_mounted_platform_ADDRESS:
		check_rider_mounted_platform(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case check_rider_platform_collision_alt_ADDRESS:
		check_rider_platform_collision_alt(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case resolve_rider_hit_dispatch_ADDRESS:
		resolve_rider_hit_dispatch(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_map_movement_response_ADDRESS:
		rider_map_movement_response(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Per-frame rider handler unless enter_state_20 takes over: it updates the map animations, then on step
   zero it picks a random wait and starts animation 2, and on later steps it probes the map ahead and
   chooses the next action from the tile kind (double jump check, state toggles, resets, or a move toward
   the nearby player). */
void resolve_rider_map_sprite_hit(uint16_t x_position, uint32_t y_position, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t updated_x_position = *p_updated_x_position;
	uint32_t carry = 0, ignored = 0;
	uint16_t first_y = 0, second_x = 0, y_position_2 = 0;
	uint32_t left_caller = 0, random_roll = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position_2 = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(x_position, y_position_2, y_position, object, p_collision_tile, p_y_distance, &updated_x_position, &random_roll, p_target_slot);
		if (OBJECT(object)->step != 0u)
		{
			updated_x_position = (uint16_t)second_probe_x_0_15;
			fetch_x_offset_0_7 = updated_x_position;
			y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			y_position_3 = (uint16_t)y_position;
			check_sprite_collision(y_position, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_3, p_target_slot, &carry, &ignored);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (carry || (uint8_t)probe_tile_kind_0_15 == 1u || (uint8_t)probe_tile_kind_0_15 == 2u)
			{
				if ((uint8_t)probe_tile_kind_0_15 != 3u)
				{
					x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
					updated_x_position = x_position;
					fetch_x_offset_0_7 = updated_x_position;
					y_position_3 = (uint16_t)probe_y_0_15;
					check_sprite_collision(y_position, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_3, p_target_slot, &carry, &ignored);
					probe_tile_kind_0_15 = *p_collision_tile;
					if (carry == 0u)
						reset_rider_state_to_seven(object);
					else
					{
						*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
						apply_offset_to_position(*p_collision_tile, object, *p_target_slot);
						*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						OBJECT(object)->y += *p_y_distance;
						carry = check_screen_scroll_position();
						if (carry)
						{
							switch ((uint8_t)probe_tile_kind_0_15)
							{
							case 5:
								reset_rider_state_to_seven(object);
								break;
							case 3:
								x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
								first_y = probe_y_0_15 & 0xFFFFu;
								second_x = second_probe_x_0_15 & 0xFFFFu;
								y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
								check_player_double_jump_collision(x_position, first_y, second_x, y_position, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
								break;
							case 1:
								toggle_object_state_four_three(object);
								break;
							case 2:
								toggle_object_state_three_four(object);
								break;
							case 4:
								reset_player_state_for_rider(object);
								break;
							case 6:
								leave_rider_state_unchanged();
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
								reset_rider_state_and_velocities(object);
								break;
							case 8:
								set_player_state_thirty_eight_copy(object);
								break;
							}
						}
						else
						{
							check_horizontal_proximity_four_zones(object, &updated_x_position, &carry);
							if (carry)
							{
								if ((OBJECT(nearby_player)->move_flags & 1u) != 0u)
								{
									OBJECT(object)->action = 0xAu;
									clear_player_state_and_velocities(object);
								}
								else
								{
									OBJECT(object)->action = 0x18u;
									clear_player_state_and_velocities(object);
								}
							}
							else
							{
								switch ((uint8_t)probe_tile_kind_0_15)
								{
								case 5:
									reset_rider_state_to_seven(object);
									break;
								case 3:
									x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
									first_y = probe_y_0_15 & 0xFFFFu;
									second_x = second_probe_x_0_15 & 0xFFFFu;
									y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
									check_player_double_jump_collision(x_position, first_y, second_x, y_position, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
									break;
								case 1:
									toggle_object_state_four_three(object);
									break;
								case 2:
									toggle_object_state_three_four(object);
									break;
								case 4:
									reset_player_state_for_rider(object);
									break;
								case 6:
									leave_rider_state_unchanged();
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
									reset_rider_state_and_velocities(object);
									break;
								case 8:
									set_player_state_thirty_eight_copy(object);
									break;
								}
							}
						}
					}
				}
				else
				{
					*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(object)->y += *p_y_distance;
					x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
					first_y = probe_y_0_15 & 0xFFFFu;
					second_x = second_probe_x_0_15 & 0xFFFFu;
					y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
					check_player_double_jump_collision(x_position, first_y, second_x, y_position, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
				}
			}
			else
			{
				OBJECT(object)->action = 6u;
				clear_player_state_and_velocities(object);
			}
		}
		else
		{
			random_roll = set_random_wait(random_roll, object);
			OBJECT(object)->step++;
			OBJECT(object)->animation = 2u;
			OBJECT(object)->animation_flags = 0u;
			random_roll = generate_random_seed(random_roll);
			OBJECT(object)->wait = ((uint8_t)random_roll >> 4) + 8u;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Sets the object's state to seven and clears its state counter and all velocities. */
void reset_rider_state_to_seven(uint32_t object)
{
	OBJECT(object)->action = 7u;
	clear_player_state_and_velocities(object);
}

/* Resets the player's state counter to zero and clears all velocity fields. */
void clear_player_state_and_velocities(uint32_t player)
{
	OBJECT(player)->step = 0u;
	clear_object_velocities(player);
}

/* Clears the object's x_acceleration, x_speed, y_acceleration and y_speed. */
void clear_object_velocities(uint32_t object)
{
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Checks for a collision at two positions around the player, setting state five, seven, eight, nine, or
   toggling a flag and setting state one depending on which tile type is hit. */
void check_player_double_jump_collision(uint16_t first_x, uint16_t first_y, uint16_t second_x, uint32_t second_y, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_tile_line, uint32_t *p_second_x_result, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t second_x_result = 0, y_position = 0;

	second_x_result = second_x;
	fetch_x_offset_0_7 = second_x_result;
	y_position = (uint16_t)(second_y + 0x48u);
	probe_tile_number_8_15 = second_y;
	check_sprite_collision(second_y, player, 0u, p_collision_tile, p_tile_line, &second_x_result, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
	{
		OBJECT(player)->action = 5u;
		clear_player_state_and_velocities(player);
	}
	else
	{
		second_x_result = first_x;
		fetch_x_offset_0_7 = second_x_result;
		y_position = first_y;
		probe_tile_number_8_15 = second_y;
		check_sprite_collision(second_y, player, 0u, p_collision_tile, p_tile_line, &second_x_result, &y_position, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
			reset_rider_state_to_seven(player);
		else if ((probe_tile_kind_0_15 & 0x200u) != 0u)
		{
			OBJECT(player)->action = 8u;
			clear_player_state_and_velocities(player);
		}
		else if ((probe_tile_kind_0_15 & 0x400u) != 0u)
		{
			OBJECT(player)->action = 9u;
			clear_player_state_and_velocities(player);
		}
		else
		{
			OBJECT(player)->mirrored ^= 1u;
			reset_rider_state_and_velocities(player);
		}
	}
	*p_second_x_result = (*p_second_x_result & 0xFFFF0000u) | (second_x_result & 0xFFFFu);
}

/* Sets the object's state to eight, nine, or five depending on which of the two flag bits is set,
   clearing velocities each time. */
void set_object_state_by_bit(uint16_t flags, uint32_t object)
{
	if ((flags & 0x200u) != 0u)
	{
		OBJECT(object)->action = 8u;
		clear_player_state_and_velocities(object);
		return;
	}
	if ((flags & 0x400u) != 0u)
	{
		OBJECT(object)->action = 9u;
		clear_player_state_and_velocities(object);
		return;
	}
	OBJECT(object)->action = 5u;
	clear_player_state_and_velocities(object);
}

/* Sets the object's action to 4 if it is mirrored, otherwise to 3, then clears its step and velocities. */
void toggle_object_state_four_three(uint32_t object)
{
	if (OBJECT(object)->mirrored != 0u)
	{
		OBJECT(object)->action = 4u;
		clear_player_state_and_velocities(object);
		return;
	}
	OBJECT(object)->action = 3u;
	clear_player_state_and_velocities(object);
}

/* Sets the object's action to 3 if it is mirrored, otherwise to 4, then clears its step and velocities. */
void toggle_object_state_three_four(uint32_t object)
{
	if (OBJECT(object)->mirrored != 0u)
	{
		OBJECT(object)->action = 3u;
		clear_player_state_and_velocities(object);
		return;
	}
	OBJECT(object)->action = 4u;
	clear_player_state_and_velocities(object);
}

/* Sets the player's state byte to 2 and resets the state counter and all velocities. */
void reset_player_state_for_rider(uint32_t player)
{
	OBJECT(player)->action = 2u;
	clear_player_state_and_velocities(player);
}

/* Does nothing: an empty handler the rider routines call for the tile kind that must leave the rider's
   state as it is. */
void leave_rider_state_unchanged(void)
{
}

/* Sets the player's state byte to 1 and resets the state counter and all velocities. */
void reset_rider_state_and_velocities(uint32_t player)
{
	OBJECT(player)->action = 1u;
	clear_player_state_and_velocities(player);
}

/* Sets the player's state byte to 38 and resets the state counter and all velocities. */
void set_player_state_thirty_eight_copy(uint32_t player)
{
	OBJECT(player)->action = 0x26u;
	clear_player_state_and_velocities(player);
}

/* Per-frame rider handler unless enter_state_20 takes over: it updates the map animations; on step zero
   it faces the rider by screen position, probes the ground, advances step and aims with
   aim_sprite_with_direction, and on later steps it probes the map ahead and chooses the next action from
   the tile kind or the nearby player's zones. */
void resolve_rider_collision_state(uint32_t tile_number, uint32_t rider, uint32_t *p_x_position, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, ignored_3 = 0;
	uint16_t first_y = 0, second_x = 0, tile_kind_shifted = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(*p_x_position, y_position, tile_number, rider, p_tile_line, p_y_distance, p_y_position, &ignored, &ignored_2);
		if (OBJECT(rider)->step != 0u)
		{
			*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
			fetch_x_offset_0_7 = *p_y_position;
			tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			y_position_3 = (uint16_t)tile_number;
			check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &ignored_3);
			probe_tile_kind_0_15 = *p_tile_line;
			if (carry == 0u && (uint8_t)probe_tile_kind_0_15 != 1u && (uint8_t)probe_tile_kind_0_15 != 2u)
			{
				OBJECT(rider)->action = 6u;
				clear_player_state_and_velocities(rider);
				return;
			}
			if ((uint8_t)probe_tile_kind_0_15 == 3u)
			{
				*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(rider)->y += *p_y_distance;
				*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
				first_y = probe_y_0_15 & 0xFFFFu;
				second_x = second_probe_x_0_15 & 0xFFFFu;
				tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				check_player_double_jump_collision(*p_x_position, first_y, second_x, tile_number, rider, p_tile_line, p_y_distance, p_y_position, p_target_slot);
				return;
			}
			*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)*p_x_position;
			fetch_x_offset_0_7 = *p_y_position;
			y_position_3 = (uint16_t)probe_y_0_15;
			check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &ignored_3);
			probe_tile_kind_0_15 = *p_tile_line;
			if (carry == 0u)
			{
				reset_rider_state_to_seven(rider);
				return;
			}
			*p_tile_line = (*p_tile_line & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
			apply_offset_to_position(*p_tile_line, rider, *p_target_slot);
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(rider)->y += *p_y_distance;
			carry = check_screen_scroll_position();
			if (carry == 0u)
			{
				check_horizontal_proximity_four_zones(rider, p_y_position, &carry);
				if (carry)
				{
					if ((OBJECT(nearby_player)->move_flags & 1u) != 0u)
					{
						OBJECT(rider)->action = 0xAu;
						clear_player_state_and_velocities(rider);
						return;
					}
					OBJECT(rider)->action = 0x18u;
					clear_player_state_and_velocities(rider);
					return;
				}
			}
			tile_kind_shifted = (uint16_t)((uint32_t)(int8_t)probe_tile_kind_0_15 << 2);
			switch (tile_kind_shifted)
			{
			case 20:
				reset_rider_state_to_seven(rider);
				return;
			case 12:
				*p_tile_line = (*p_tile_line & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
				set_object_state_by_bit(*p_tile_line, rider);
				break;
			case 4:
				toggle_object_state_four_three(rider);
				break;
			case 8:
				toggle_object_state_three_four(rider);
				break;
			case 16:
				reset_player_state_for_rider(rider);
				break;
			case 24:
				leave_rider_state_unchanged();
				break;
			case 28:
			case 32:
			case 36:
			case 40:
			case 52:
			case 56:
			case 60:
				reset_rider_state_and_velocities(rider);
				break;
			case 0:
			case 44:
			case 48:
				*p_tile_line = (*p_tile_line & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
				check_player_layer_and_face(*p_tile_line, tile_kind_shifted, rider, p_x_position, p_y_position);
				break;
			}
		}
		else
		{
			if ((section_flags & 0x80u) != 0u)
				OBJECT(rider)->mirrored = 1u;
			else if (OBJECT(rider + 0x80u)->action_time != 0u)
			{
				if ((int16_t)OBJECT(rider)->x < 0 || X_BETWEEN(OBJECT(rider)->x, PAST_LEFT(0x70), PAST_LEFT(0x18)))
				{
					OBJECT(rider)->mirrored = 1u;
					*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
					*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)*p_x_position;
					fetch_x_offset_0_7 = *p_y_position;
					y_position_3 = (uint16_t)probe_y_0_15;
					check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &ignored_3);
					probe_tile_kind_0_15 = *p_tile_line;
					if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
						reset_rider_state_to_seven(rider);
					else
					{
						OBJECT(rider)->step++;
						*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						OBJECT(rider)->y += *p_y_distance;
						if (OBJECT(rider)->animation == 3u)
							aim_sprite_no_flag_reset(rider, p_y_distance, p_y_position);
						else
							aim_sprite_with_direction(rider, p_y_distance, p_y_position);
					}
					return;
				}
				if (X_BETWEEN(OBJECT(rider)->x, PAST_LEFT(0x70), PAST_LEFT(0)))
					OBJECT(rider)->wait = 1u;
				else if (!X_BETWEEN(OBJECT(rider)->x, PAST_LEFT(0x70), PAST_RIGHT(0)))
				{
					if (X_BETWEEN(OBJECT(rider)->x, PAST_LEFT(0x70), PAST_RIGHT(0x30)))
					{
						OBJECT(rider)->wait = 1u;
						*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
						*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)*p_x_position;
						fetch_x_offset_0_7 = *p_y_position;
						y_position_3 = (uint16_t)probe_y_0_15;
						check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &ignored_3);
						probe_tile_kind_0_15 = *p_tile_line;
						if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
							reset_rider_state_to_seven(rider);
						else
						{
							OBJECT(rider)->step++;
							*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
							OBJECT(rider)->y += *p_y_distance;
							if (OBJECT(rider)->animation == 3u)
								aim_sprite_no_flag_reset(rider, p_y_distance, p_y_position);
							else
								aim_sprite_with_direction(rider, p_y_distance, p_y_position);
						}
						return;
					}
					OBJECT(rider)->mirrored = 0u;
				}
			}
			*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)*p_x_position;
			fetch_x_offset_0_7 = *p_y_position;
			y_position_3 = (uint16_t)probe_y_0_15;
			check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &ignored_3);
			probe_tile_kind_0_15 = *p_tile_line;
			if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
			{
				reset_rider_state_to_seven(rider);
				return;
			}
			OBJECT(rider)->step++;
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(rider)->y += *p_y_distance;
			if (OBJECT(rider)->animation == 3u)
				aim_sprite_no_flag_reset(rider, p_y_distance, p_y_position);
			else
				aim_sprite_with_direction(rider, p_y_distance, p_y_position);
		}
	}
}

/* Sets the object's animation to 3 with its animation flags cleared, then gives it a velocity at its own
   angle (negated when mirrored) and speed through set_sprite_direction_vector. */
void aim_sprite_with_direction(uint32_t player, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint8_t facing_angle = 0;
	uint16_t speed_low = 0;
	uint32_t object = 0;

	OBJECT(player)->animation = 3u;
	OBJECT(player)->animation_flags = 0u;
	facing_angle = OBJECT(player)->angle;
	if (OBJECT(player)->mirrored != 0u)
		facing_angle = (uint8_t)(0u - facing_angle);
	object = player;
	speed_low = OBJECT(object)->speed;
	ground_distance_0_7 = speed_low;
	*p_direction_vector = set_sprite_direction_vector(facing_angle, speed_low, object);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed_low;
}

/* Decides whether a rider changes layer: only when the low five bits of its x are 30 or more does it
   roll a random number, which can send it to action 8 (tile flag bit 9) or action 9 (bit 10, with a
   stage 2 exception), otherwise it calls resolve_player_layer_priority. */
void check_player_layer_and_face(uint16_t layer_flags, uint32_t sprite_attribute, uint32_t player, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	sprite_attribute = (sprite_attribute & ~0xFFu) | (uint8_t)(OBJECT(player)->x_fixed >> 16u);
	sprite_attribute = sprite_attribute & ~0xE0u;
	if ((uint8_t)sprite_attribute < 0x1Eu)
		resolve_player_layer_priority(layer_flags, sprite_attribute, player, p_offscreen_flag, p_slot_offset);
	else
	{
		sprite_attribute = generate_random_seed(sprite_attribute);
		if ((uint8_t)sprite_attribute >= 0x40u)
			resolve_player_layer_priority(layer_flags, sprite_attribute, player, p_offscreen_flag, p_slot_offset);
		else if ((uint8_t)sprite_attribute >= 0x20u)
		{
			if ((layer_flags & 0x200u) != 0u)
			{
				OBJECT(player)->action = 8u;
				clear_player_state_and_velocities(player);
			}
			else
				resolve_player_layer_priority(layer_flags, sprite_attribute, player, p_offscreen_flag, p_slot_offset);
		}
		else if ((layer_flags & 0x400u) == 0u)
			resolve_player_layer_priority(layer_flags, sprite_attribute, player, p_offscreen_flag, p_slot_offset);
		else if (stage_number != 2u || timed_spawns_halted == 0u)
		{
			OBJECT(player)->action = 9u;
			clear_player_state_and_velocities(player);
		}
		else if ((layer_flags & 0x200u) != 0u)
		{
			OBJECT(player)->action = 8u;
			clear_player_state_and_velocities(player);
		}
		else
			resolve_player_layer_priority(layer_flags, sprite_attribute, player, p_offscreen_flag, p_slot_offset);
	}
}

/* Without a free sprite slot, or while the wait countdown runs, it only sets the facing by screen
   position. Otherwise it compares the object's layer (bits 4 and 5 of contact_mask) with
   nearby_player's: a lower layer goes to action 8 if tile flag bit 9 allows, a higher one to action 9 if
   bit 10 allows, else it turns toward the player. */
void resolve_player_layer_priority(uint16_t layer_flags, uint32_t slot_index, uint32_t player, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	uint32_t carry = 0;
	uint8_t layer_priority = 0;
	uint32_t other_player = 0;
	uint8_t wait = 0;

	select_target_player(player, p_slot_offset, &slot_index, &carry);
	if (carry == 0u)
	{
		*p_offscreen_flag = set_rider_facing_by_edges(player);
		return;
	}
	if (OBJECT(player)->wait != 0u)
	{
		wait = OBJECT(player)->wait;
		OBJECT(player)->wait = wait - 1u;
		if (wait != 1u)
		{
			*p_offscreen_flag = set_rider_facing_by_edges(player);
			return;
		}
	}
	set_random_wait(slot_index, player);
	*p_slot_offset = (*p_slot_offset & ~0xFFu) | OBJECT(nearby_player)->contact_mask;
	*p_slot_offset = (*p_slot_offset & ~0xFFu) | ((uint8_t)*p_slot_offset >> 4);
	*p_slot_offset = *p_slot_offset & ~0xFCu;
	layer_priority = (OBJECT(player)->contact_mask >> 4) & 3u;
	if ((uint8_t)*p_slot_offset == layer_priority)
	{
		other_player = nearby_player;
		fetch_x_offset_0_7 = *p_slot_offset;
		set_rider_facing_toward_player(player, other_player, p_offscreen_flag, p_slot_offset);
		return;
	}
	if (layer_priority <= (uint8_t)*p_slot_offset)
	{
		if ((layer_flags & 0x200u) != 0u)
		{
			OBJECT(player)->action = 8u;
			fetch_x_offset_0_7 = *p_slot_offset;
			clear_player_state_and_velocities(player);
			return;
		}
		other_player = nearby_player;
		fetch_x_offset_0_7 = *p_slot_offset;
		set_rider_facing_toward_player(player, other_player, p_offscreen_flag, p_slot_offset);
		return;
	}
	if ((layer_flags & 0x400u) == 0u)
	{
		other_player = nearby_player;
		fetch_x_offset_0_7 = *p_slot_offset;
		set_rider_facing_toward_player(player, other_player, p_offscreen_flag, p_slot_offset);
		return;
	}
	OBJECT(player)->action = 9u;
	fetch_x_offset_0_7 = *p_slot_offset;
	clear_player_state_and_velocities(player);
}

/* Sets the object's mirrored flag and clears its step: 1 when section_flags bit 7 is set, by x position
   when the next slot object's action_time is zero, otherwise 1 when the object is right of the other
   player and 0 when not. Does nothing but clear step when the next slot object's step is set. */
void set_rider_facing_toward_player(uint32_t player, uint32_t other_player, uint32_t *p_offscreen_flag, uint32_t *p_scroll_position)
{
	uint16_t scroll_position = (uint16_t)*p_scroll_position;

	if (OBJECT(player + 0x80u)->step != 0u)
		OBJECT(player)->step = 0u;
	else
	{
		*p_offscreen_flag = 0u;
		probe_x_8_15 = 0u;
		if ((section_flags & 0x80u) != 0u)
		{
			*p_offscreen_flag = (uint8_t)(*p_offscreen_flag + 1u);
			OBJECT(player)->mirrored = *p_offscreen_flag;
			OBJECT(player)->step = 0u;
		}
		else if (OBJECT(player + 0x80u)->action_time == 0u)
			*p_offscreen_flag = set_rider_facing_by_x(player);
		else
		{
			scroll_position = OBJECT(other_player)->x;
			fetch_x_offset_0_7 = scroll_position;
			if (OBJECT(player)->x <= scroll_position)
			{
				OBJECT(player)->mirrored = *p_offscreen_flag;
				OBJECT(player)->step = 0u;
			}
			else
			{
				*p_offscreen_flag = (uint8_t)(*p_offscreen_flag + 1u);
				OBJECT(player)->mirrored = *p_offscreen_flag;
				OBJECT(player)->step = 0u;
			}
		}
	}
	*p_scroll_position = (*p_scroll_position & 0xFFFF0000u) | scroll_position;
}

/* Sets the object's mirrored flag to 1 when section_flags bit 7 is set or its x is below 256, otherwise
   to 0, sets the next slot object's step to 1, clears the object's step and probe_x_8_15, and returns
   mirrored. */
uint32_t set_rider_facing_by_x(uint32_t object)
{
	uint32_t mirrored = 0;

	mirrored = 0u;
	probe_x_8_15 = 0u;
	OBJECT(object + 0x80u)->step = 1u;
	if ((section_flags & 0x80u) != 0u || (int16_t)OBJECT(object)->x < 0 || X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_LEFT(0x18)) || (X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_RIGHT(0x30)) && OBJECT(object)->x < 0x100u))
		mirrored = (uint8_t)(mirrored + 1u);
	OBJECT(object)->mirrored = mirrored;
	OBJECT(object)->step = 0u;
	return mirrored;
}

/* Sets the object's mirrored flag from where it is on screen and clears its step: 1 when section_flags
   bit 7 is set or near the left edge or in a zone near the right edge, 0 in the zones beside them, and
   by set_rider_facing_by_x when the next slot object's action_time is zero. */
uint32_t set_rider_facing_by_edges(uint32_t object)
{
	uint32_t facing_result = 0;

	facing_result = 0u;
	probe_x_8_15 = 0u;
	if ((section_flags & 0x80u) != 0u)
	{
		OBJECT(object)->mirrored = 1u;
		OBJECT(object)->step = 0u;
		return facing_result;
	}
	if (OBJECT(object + 0x80u)->action_time == 0u)
		return set_rider_facing_by_x(object);
	if ((int16_t)OBJECT(object)->x < 0 || X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_LEFT(0x18)))
	{
		OBJECT(object)->mirrored = 1u;
		OBJECT(object)->step = 0u;
		return facing_result;
	}
	if (X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_LEFT(0)) || !X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_RIGHT(0x30)))
	{
		OBJECT(object)->mirrored = 0u;
		OBJECT(object)->step = 0u;
		return facing_result;
	}
	if (!X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_RIGHT(0)))
	{
		OBJECT(object)->mirrored = 1u;
		OBJECT(object)->step = 0u;
		return facing_result;
	}
	return facing_result;
}

/* Per-frame rider handler unless enter_state_20 takes over: it updates the map animations; on step zero
   it faces the rider by screen position, probes the ground, advances step and starts animation 4 with
   aim_sprite_no_flag_reset, and on later steps it probes the map ahead and chooses the next action from
   the tile kind or the nearby player's zones. */
void update_rider_mounted_state(uint32_t tile_number, uint32_t rider, uint32_t *p_x_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, ignored_3 = 0;
	uint16_t tile_kind_shifted = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(*p_x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, &ignored_2);
		if (OBJECT(rider)->step != 0u)
		{
			*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
			fetch_x_offset_0_7 = *p_updated_x_position;
			tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			y_position_2 = (uint16_t)tile_number;
			check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &ignored_3);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (carry == 0u)
			{
				OBJECT(rider)->action = 6u;
				clear_player_state_and_velocities(rider);
				return;
			}
			carry = check_screen_scroll_position();
			if (carry == 0u)
			{
				check_horizontal_proximity_four_zones(rider, p_updated_x_position, &carry);
				if (carry)
				{
					if ((OBJECT(nearby_player)->move_flags & 1u) != 0u)
					{
						OBJECT(rider)->action = 0xAu;
						clear_player_state_and_velocities(rider);
						return;
					}
					OBJECT(rider)->action = 0x18u;
					clear_player_state_and_velocities(rider);
					return;
				}
			}
			if ((uint8_t)probe_tile_kind_0_15 != 3u)
			{
				*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
				*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)*p_x_position;
				fetch_x_offset_0_7 = *p_updated_x_position;
				y_position_2 = (uint16_t)probe_y_0_15;
				check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &ignored_3);
				probe_tile_kind_0_15 = *p_collision_tile;
				if (carry == 0u)
					reset_rider_state_to_seven(rider);
				else
				{
					*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
					apply_offset_to_position(*p_collision_tile, rider, *p_target_slot);
					*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(rider)->y += *p_y_distance;
					tile_kind_shifted = (uint16_t)((uint32_t)(int8_t)probe_tile_kind_0_15 << 2);
					switch (tile_kind_shifted)
					{
					case 20:
						reset_rider_state_to_seven(rider);
						return;
					case 4:
						toggle_object_state_four_three(rider);
						break;
					case 8:
						toggle_object_state_three_four(rider);
						break;
					case 24:
						leave_rider_state_unchanged();
						break;
					case 0:
					case 28:
					case 36:
					case 40:
					case 44:
					case 48:
					case 52:
					case 56:
					case 60:
						reset_rider_state_and_velocities(rider);
						break;
					case 32:
						set_player_state_thirty_eight_copy(rider);
						break;
					case 12:
						*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
						set_state_from_action_flags(*p_collision_tile, rider);
						break;
					case 16:
						*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
						check_enemy_layer_transition(*p_collision_tile, tile_kind_shifted, rider, p_x_position, p_updated_x_position);
						break;
					}
				}
			}
			else
			{
				*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(rider)->y += *p_y_distance;
				*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
				fetch_x_offset_0_7 = *p_updated_x_position;
				tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				y_position_2 = (uint16_t)(tile_number + 0x48u);
				check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &ignored_3);
				probe_tile_kind_0_15 = *p_collision_tile;
				if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
				{
					OBJECT(rider)->action = 0x16u;
					clear_player_state_and_velocities(rider);
					return;
				}
				*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
				*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)*p_x_position;
				fetch_x_offset_0_7 = *p_updated_x_position;
				y_position_2 = (uint16_t)probe_y_0_15;
				check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &ignored_3);
				probe_tile_kind_0_15 = *p_collision_tile;
				if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
				{
					reset_rider_state_to_seven(rider);
					return;
				}
				if ((probe_tile_kind_0_15 & 0x200u) != 0u)
				{
					OBJECT(rider)->action = 0x17u;
					clear_player_state_and_velocities(rider);
				}
				else if ((probe_tile_kind_0_15 & 0x400u) != 0u)
				{
					OBJECT(rider)->action = 9u;
					clear_player_state_and_velocities(rider);
				}
				else
				{
					OBJECT(rider)->mirrored ^= 1u;
					OBJECT(rider)->action = 2u;
					clear_player_state_and_velocities(rider);
				}
			}
		}
		else
		{
			if ((section_flags & 0x80u) != 0u)
				OBJECT(rider)->mirrored = 1u;
			else if (OBJECT(rider + 0x80u)->action_time != 0u)
			{
				if ((int16_t)OBJECT(rider)->x < 0 || X_BETWEEN(OBJECT(rider)->x, PAST_LEFT(0x70), PAST_LEFT(0x18)))
					OBJECT(rider)->mirrored = 1u;
				else if (X_BETWEEN(OBJECT(rider)->x, PAST_LEFT(0x70), PAST_LEFT(0)))
					OBJECT(rider)->wait = 1u;
				else if (!X_BETWEEN(OBJECT(rider)->x, PAST_LEFT(0x70), PAST_RIGHT(0)))
				{
					if (!X_BETWEEN(OBJECT(rider)->x, PAST_LEFT(0x70), PAST_RIGHT(0x30)))
						OBJECT(rider)->mirrored = 0u;
					else
						OBJECT(rider)->wait = 1u;
				}
			}
			*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)*p_x_position;
			fetch_x_offset_0_7 = *p_updated_x_position;
			y_position_2 = (uint16_t)probe_y_0_15;
			check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &ignored_3);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
			{
				reset_rider_state_to_seven(rider);
				return;
			}
			OBJECT(rider)->step++;
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(rider)->y += *p_y_distance;
			if (OBJECT(rider)->animation == 4u)
				aim_sprite_no_flag_reset(rider, p_y_distance, p_updated_x_position);
			else
			{
				OBJECT(rider)->animation = 4u;
				OBJECT(rider)->animation_flags = 0u;
				aim_sprite_no_flag_reset(rider, p_y_distance, p_updated_x_position);
			}
		}
	}
}

/* Like aim_sprite_with_direction but leaves the animation and its flags alone: gives the object a
   velocity at its own angle (negated when mirrored) and speed through set_sprite_direction_vector. */
void aim_sprite_no_flag_reset(uint32_t player, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint8_t facing_angle = 0;
	uint16_t speed_low = 0;
	uint32_t object = 0;

	facing_angle = OBJECT(player)->angle;
	if (OBJECT(player)->mirrored != 0u)
		facing_angle = (uint8_t)(0u - facing_angle);
	object = player;
	speed_low = OBJECT(object)->speed;
	ground_distance_0_7 = speed_low;
	*p_direction_vector = set_sprite_direction_vector(facing_angle, speed_low, object);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed_low;
}

/* Sets the player's state byte to 23, 9, or 22 depending on which action flags are set, then clears the
   state counter and velocities. */
void set_state_from_action_flags(uint16_t action_flags, uint32_t player)
{
	if ((action_flags & 0x200u) != 0u)
	{
		OBJECT(player)->action = 0x17u;
		clear_player_state_and_velocities(player);
		return;
	}
	if ((action_flags & 0x400u) != 0u)
	{
		OBJECT(player)->action = 9u;
		clear_player_state_and_velocities(player);
		return;
	}
	OBJECT(player)->action = 0x16u;
	clear_player_state_and_velocities(player);
}

/* Decides whether a rider changes layer: only when the low five bits of its x are 30 or more does it
   roll a random number that can send it to action 23 (tile flag bit 9) or action 9 (bit 10); then, like
   resolve_player_layer_priority, it compares its layer (bits 4 and 5 of contact_mask) with
   nearby_player's and moves toward it or turns toward the player. */
void check_enemy_layer_transition(uint16_t spawn_flags, uint32_t object_data, uint32_t enemy, uint32_t *p_offscreen_flag, uint32_t *p_sprite_attribute)
{
	uint32_t carry = 0;
	uint8_t layer_priority = 0;
	uint32_t other_player = 0;
	uint8_t wait = 0;

	object_data = (object_data & ~0xFFu) | (uint8_t)(OBJECT(enemy)->x_fixed >> 16u);
	object_data = object_data & ~0xE0u;
	if ((uint8_t)object_data >= 0x1Eu)
	{
		object_data = generate_random_seed(object_data);
		if ((uint8_t)object_data < 0x40u)
		{
			if ((uint8_t)object_data >= 0x20u)
			{
				if ((spawn_flags & 0x200u) != 0u)
				{
					OBJECT(enemy)->action = 0x17u;
					clear_player_state_and_velocities(enemy);
					return;
				}
			}
			else if ((spawn_flags & 0x400u) != 0u)
			{
				OBJECT(enemy)->action = 9u;
				clear_player_state_and_velocities(enemy);
				return;
			}
		}
	}
	select_target_player(enemy, p_sprite_attribute, &object_data, &carry);
	if (carry == 0u)
	{
		*p_offscreen_flag = set_rider_facing_by_edges(enemy);
		return;
	}
	if (OBJECT(enemy)->wait != 0u)
	{
		wait = OBJECT(enemy)->wait;
		OBJECT(enemy)->wait = wait - 1u;
		if (wait != 1u)
		{
			*p_offscreen_flag = set_rider_facing_by_edges(enemy);
			return;
		}
	}
	set_random_wait(object_data, enemy);
	*p_sprite_attribute = (*p_sprite_attribute & ~0xFFu) | OBJECT(nearby_player)->contact_mask;
	*p_sprite_attribute = (*p_sprite_attribute & ~0xFFu) | ((uint8_t)*p_sprite_attribute >> 4);
	*p_sprite_attribute = *p_sprite_attribute & ~0xFCu;
	fetch_x_offset_0_7 = *p_sprite_attribute;
	layer_priority = (OBJECT(enemy)->contact_mask >> 4) & 3u;
	if ((uint8_t)*p_sprite_attribute == layer_priority)
	{
		other_player = nearby_player;
		set_rider_facing_toward_player(enemy, other_player, p_offscreen_flag, p_sprite_attribute);
		return;
	}
	if (layer_priority <= (uint8_t)*p_sprite_attribute)
	{
		if ((spawn_flags & 0x200u) != 0u)
		{
			OBJECT(enemy)->action = 0x17u;
			clear_player_state_and_velocities(enemy);
			return;
		}
		other_player = nearby_player;
		set_rider_facing_toward_player(enemy, other_player, p_offscreen_flag, p_sprite_attribute);
		return;
	}
	if ((spawn_flags & 0x400u) == 0u)
	{
		other_player = nearby_player;
		set_rider_facing_toward_player(enemy, other_player, p_offscreen_flag, p_sprite_attribute);
		return;
	}
	OBJECT(enemy)->action = 9u;
	clear_player_state_and_velocities(enemy);
}

/* Per-frame rider handler unless enter_state_20 takes over: it updates the map animations; on step zero
   it faces the rider by screen position, probes the ground, advances step and starts the downward
   launch, and on later steps it probes the map ahead and chooses the next action from the tile kind, the
   nearby player's zones or the layer rules. */
void update_rider_platform_state(uint32_t tile_number, uint32_t object, uint32_t *p_x_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, ignored_3 = 0;
	uint16_t collision_tile_kind_shifted = 0, first_y = 0, second_x = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(*p_x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, &ignored, &ignored_2);
		if (OBJECT(object)->step != 0u)
		{
			*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
			fetch_x_offset_0_7 = *p_y_position;
			tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			y_position_3 = (uint16_t)tile_number;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &ignored_3);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (carry)
			{
				carry = check_screen_scroll_position();
				if (carry == 0u)
				{
					check_horizontal_proximity_four_zones(object, p_y_position, &carry);
					if (carry)
					{
						if ((OBJECT(nearby_player)->move_flags & 1u) != 0u)
						{
							OBJECT(object)->action = 0xAu;
							clear_player_state_and_velocities(object);
						}
						else
						{
							OBJECT(object)->action = 0x18u;
							clear_player_state_and_velocities(object);
						}
						return;
					}
				}
				if ((uint8_t)probe_tile_kind_0_15 == 3u)
				{
					*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
					first_y = probe_y_0_15 & 0xFFFFu;
					second_x = second_probe_x_0_15 & 0xFFFFu;
					tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
					check_player_double_jump_collision(*p_x_position, first_y, second_x, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
					return;
				}
			}
			*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)*p_x_position;
			fetch_x_offset_0_7 = *p_y_position;
			y_position_3 = (uint16_t)probe_y_0_15;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &ignored_3);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (carry == 0u)
				reset_rider_state_to_seven(object);
			else
			{
				*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(object)->y += *p_y_distance;
				collision_tile_kind_shifted = (uint16_t)((uint32_t)(int8_t)probe_tile_kind_0_15 << 2);
				switch (collision_tile_kind_shifted)
				{
				case 20:
					reset_rider_state_to_seven(object);
					return;
				case 12:
					*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
					set_object_state_by_bit(*p_collision_tile, object);
					break;
				case 16:
					reset_player_state_for_rider(object);
					break;
				case 24:
					leave_rider_state_unchanged();
					break;
				case 0:
				case 28:
				case 36:
				case 40:
				case 44:
				case 48:
				case 52:
				case 56:
				case 60:
					reset_rider_state_and_velocities(object);
					break;
				case 32:
					set_player_state_thirty_eight_copy(object);
					break;
				case 4:
					resolve_layer_priority_or_reset(collision_tile_kind_shifted, object, p_x_position, p_y_position);
					break;
				case 8:
					resolve_layer_priority_or_reset_alt(collision_tile_kind_shifted, object, p_x_position, p_y_position);
					break;
				}
			}
		}
		else
		{
			if ((section_flags & 0x80u) != 0u)
				OBJECT(object)->mirrored = 1u;
			else if (OBJECT(object + 0x80u)->action_time != 0u)
			{
				if ((int16_t)OBJECT(object)->x < 0 || X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_LEFT(0x18)))
				{
					OBJECT(object)->mirrored = 1u;
					*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
					*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)*p_x_position;
					fetch_x_offset_0_7 = *p_y_position;
					y_position_3 = (uint16_t)probe_y_0_15;
					check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &ignored_3);
					probe_tile_kind_0_15 = *p_collision_tile;
					if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
						reset_rider_state_to_seven(object);
					else
					{
						OBJECT(object)->step++;
						*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						OBJECT(object)->y += *p_y_distance;
						if (OBJECT(object)->animation == 3u)
							aim_rider_downward(object, p_y_distance, p_y_position);
						else
							start_rider_downward_launch(object, p_y_distance, p_y_position);
					}
					return;
				}
				if (X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_LEFT(0)))
					OBJECT(object)->wait = 1u;
				else if (!X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_RIGHT(0)))
				{
					if (X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_RIGHT(0x30)))
					{
						OBJECT(object)->wait = 1u;
						*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
						*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)*p_x_position;
						fetch_x_offset_0_7 = *p_y_position;
						y_position_3 = (uint16_t)probe_y_0_15;
						check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &ignored_3);
						probe_tile_kind_0_15 = *p_collision_tile;
						if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
							reset_rider_state_to_seven(object);
						else
						{
							OBJECT(object)->step++;
							*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
							OBJECT(object)->y += *p_y_distance;
							if (OBJECT(object)->animation == 3u)
								aim_rider_downward(object, p_y_distance, p_y_position);
							else
								start_rider_downward_launch(object, p_y_distance, p_y_position);
						}
						return;
					}
					OBJECT(object)->mirrored = 0u;
				}
			}
			*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)*p_x_position;
			fetch_x_offset_0_7 = *p_y_position;
			y_position_3 = (uint16_t)probe_y_0_15;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &ignored_3);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
			{
				reset_rider_state_to_seven(object);
				return;
			}
			OBJECT(object)->step++;
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_y_distance;
			if (OBJECT(object)->animation == 3u)
				aim_rider_downward(object, p_y_distance, p_y_position);
			else
				start_rider_downward_launch(object, p_y_distance, p_y_position);
		}
	}
}

/* Sets the object's animation to 3 with its animation flags cleared, then gives it the fixed downward
   launch velocity with aim_rider_downward and stores the resulting speed. */
void start_rider_downward_launch(uint32_t enemy, uint32_t *p_speed_result, uint32_t *p_direction)
{
	OBJECT(enemy)->animation = 3u;
	OBJECT(enemy)->animation_flags = 0u;
	aim_rider_downward(enemy, p_speed_result, p_direction);
}

/* Gives the object a velocity through set_sprite_direction_vector at a fixed angle of one eighth of a
   turn (negated when mirrored) using the object's own speed, and stores that speed. */
void aim_rider_downward(uint32_t object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint8_t launch_angle = 0;
	uint16_t speed_low = 0;
	uint32_t object_2 = 0;

	launch_angle = 0x20u;
	if (OBJECT(object)->mirrored != 0u)
		launch_angle = (uint8_t)(0u - launch_angle);
	object_2 = object;
	speed_low = OBJECT(object_2)->speed;
	ground_distance_0_7 = speed_low;
	*p_direction = set_sprite_direction_vector(launch_angle, speed_low, object_2);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed_low;
}

/* When the object is not mirrored it runs the layer decision with the tile flags kept in
   probe_tile_kind_0_15, otherwise it sets action 4 and clears its step and velocities. */
void resolve_layer_priority_or_reset(uint16_t sprite_attribute, uint32_t player, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	if (OBJECT(player)->mirrored == 0u)
	{
		resolve_layer_priority_by_probe_flags(sprite_attribute, player, p_offscreen_flag, p_slot_offset);
		return;
	}
	OBJECT(player)->action = 4u;
	clear_player_state_and_velocities(player);
}

/* Takes the tile flags from the high byte of probe_tile_kind_0_15 and runs resolve_player_layer_priority
   with them. */
void resolve_layer_priority_by_probe_flags(uint16_t sprite_attribute, uint32_t player, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	uint16_t layer_flags = 0;

	layer_flags = probe_tile_kind_0_15 & 0xFF00u;
	resolve_player_layer_priority(layer_flags, sprite_attribute, player, p_offscreen_flag, p_slot_offset);
}

/* When the object is mirrored it runs the layer decision with the tile flags kept in
   probe_tile_kind_0_15, otherwise it sets action 4 and clears its step and velocities. */
void resolve_layer_priority_or_reset_alt(uint16_t sprite_attribute, uint32_t player, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	if (OBJECT(player)->mirrored != 0u)
	{
		resolve_layer_priority_by_probe_flags(sprite_attribute, player, p_offscreen_flag, p_slot_offset);
		return;
	}
	OBJECT(player)->action = 4u;
	clear_player_state_and_velocities(player);
}

/* Per-frame rider handler unless enter_state_20 takes over: it updates the map animations; on step zero
   it faces the rider by screen position, probes the ground, advances step and starts the upward launch,
   and on later steps it probes the map ahead and chooses the next action from the tile kind, the nearby
   player's zones or the layer rules. */
void check_rider_map_and_shoot(uint32_t tile_number, uint32_t object, uint32_t *p_screen_x, uint32_t *p_collision_tile, uint32_t *p_tile_line, uint32_t *p_screen_y, uint32_t *p_target_slot)
{
	uint32_t carry = 0, ignored_3 = 0;
	uint16_t collision_kind_shifted = 0, first_y = 0, second_x = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		*p_screen_x = (*p_screen_x & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(*p_screen_x, y_position, tile_number, object, p_collision_tile, p_tile_line, p_screen_y, &ignored, &ignored_2);
		if (OBJECT(object)->step != 0u)
		{
			*p_screen_y = (*p_screen_y & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
			fetch_x_offset_0_7 = *p_screen_y;
			tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			y_position_2 = (uint16_t)tile_number;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_tile_line, p_screen_y, &y_position_2, p_target_slot, &carry, &ignored_3);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (carry)
			{
				carry = check_screen_scroll_position();
				if (carry == 0u)
				{
					check_horizontal_proximity_four_zones(object, p_screen_y, &carry);
					if (carry)
					{
						if ((OBJECT(nearby_player)->move_flags & 1u) != 0u)
						{
							OBJECT(object)->action = 0xAu;
							clear_player_state_and_velocities(object);
						}
						else
						{
							OBJECT(object)->action = 0x18u;
							clear_player_state_and_velocities(object);
						}
						return;
					}
				}
				if ((uint8_t)probe_tile_kind_0_15 == 3u)
				{
					*p_screen_x = (*p_screen_x & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
					first_y = probe_y_0_15 & 0xFFFFu;
					second_x = second_probe_x_0_15 & 0xFFFFu;
					tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
					check_player_double_jump_collision(*p_screen_x, first_y, second_x, tile_number, object, p_collision_tile, p_tile_line, p_screen_y, p_target_slot);
					return;
				}
			}
			*p_screen_x = (*p_screen_x & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			*p_screen_y = (*p_screen_y & ~0xFFFFu) | (uint16_t)*p_screen_x;
			fetch_x_offset_0_7 = *p_screen_y;
			y_position_2 = (uint16_t)probe_y_0_15;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_tile_line, p_screen_y, &y_position_2, p_target_slot, &carry, &ignored_3);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (carry == 0u)
				reset_rider_state_to_seven(object);
			else
			{
				*p_tile_line = (*p_tile_line & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(object)->y += *p_tile_line;
				collision_kind_shifted = (uint16_t)((uint32_t)(int8_t)probe_tile_kind_0_15 << 2);
				switch (collision_kind_shifted)
				{
				case 20:
					reset_rider_state_to_seven(object);
					return;
				case 12:
					*p_screen_x = (*p_screen_x & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
					first_y = probe_y_0_15 & 0xFFFFu;
					second_x = second_probe_x_0_15 & 0xFFFFu;
					tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
					check_player_double_jump_collision(*p_screen_x, first_y, second_x, tile_number, object, p_collision_tile, p_tile_line, p_screen_y, p_target_slot);
					return;
				case 16:
					reset_player_state_for_rider(object);
					break;
				case 24:
					leave_rider_state_unchanged();
					break;
				case 0:
				case 28:
				case 36:
				case 40:
				case 44:
				case 48:
				case 52:
				case 56:
				case 60:
					reset_rider_state_and_velocities(object);
					break;
				case 32:
					set_player_state_thirty_eight_copy(object);
					break;
				case 4:
					resolve_priority_alt_or_reset(collision_kind_shifted, object, p_screen_x, p_screen_y);
					break;
				case 8:
					resolve_layer_priority_alt_inverted(collision_kind_shifted, object, p_screen_x, p_screen_y);
					break;
				}
			}
		}
		else
		{
			if ((section_flags & 0x80u) != 0u)
				OBJECT(object)->mirrored = 1u;
			else if (OBJECT(object + 0x80u)->action_time != 0u)
			{
				if ((int16_t)OBJECT(object)->x < 0 || X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_LEFT(0x18)))
				{
					OBJECT(object)->mirrored = 1u;
					*p_screen_x = (*p_screen_x & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
					*p_screen_y = (*p_screen_y & ~0xFFFFu) | (uint16_t)*p_screen_x;
					fetch_x_offset_0_7 = *p_screen_y;
					y_position_2 = (uint16_t)probe_y_0_15;
					check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_tile_line, p_screen_y, &y_position_2, p_target_slot, &carry, &ignored_3);
					probe_tile_kind_0_15 = *p_collision_tile;
					if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
						reset_rider_state_to_seven(object);
					else
					{
						OBJECT(object)->step++;
						*p_tile_line = (*p_tile_line & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						OBJECT(object)->y += *p_tile_line;
						if (OBJECT(object)->animation == 3u)
							aim_rider_upward(object, p_tile_line, p_screen_y);
						else
							start_rider_upward_launch(object, p_tile_line, p_screen_y);
					}
					return;
				}
				if (X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_LEFT(0)))
					OBJECT(object)->wait = 1u;
				else if (!X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_RIGHT(0)))
				{
					if (X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_RIGHT(0x30)))
					{
						OBJECT(object)->wait = 1u;
						*p_screen_x = (*p_screen_x & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
						*p_screen_y = (*p_screen_y & ~0xFFFFu) | (uint16_t)*p_screen_x;
						fetch_x_offset_0_7 = *p_screen_y;
						y_position_2 = (uint16_t)probe_y_0_15;
						check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_tile_line, p_screen_y, &y_position_2, p_target_slot, &carry, &ignored_3);
						probe_tile_kind_0_15 = *p_collision_tile;
						if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
							reset_rider_state_to_seven(object);
						else
						{
							OBJECT(object)->step++;
							*p_tile_line = (*p_tile_line & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
							OBJECT(object)->y += *p_tile_line;
							if (OBJECT(object)->animation == 3u)
								aim_rider_upward(object, p_tile_line, p_screen_y);
							else
								start_rider_upward_launch(object, p_tile_line, p_screen_y);
						}
						return;
					}
					OBJECT(object)->mirrored = 0u;
				}
			}
			*p_screen_x = (*p_screen_x & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			*p_screen_y = (*p_screen_y & ~0xFFFFu) | (uint16_t)*p_screen_x;
			fetch_x_offset_0_7 = *p_screen_y;
			y_position_2 = (uint16_t)probe_y_0_15;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_tile_line, p_screen_y, &y_position_2, p_target_slot, &carry, &ignored_3);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
			{
				reset_rider_state_to_seven(object);
				return;
			}
			OBJECT(object)->step++;
			*p_tile_line = (*p_tile_line & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_tile_line;
			if (OBJECT(object)->animation == 3u)
				aim_rider_upward(object, p_tile_line, p_screen_y);
			else
				start_rider_upward_launch(object, p_tile_line, p_screen_y);
		}
	}
}

/* Sets the object's animation to 3 with its animation flags cleared, then gives it the fixed upward
   launch velocity with aim_rider_upward and stores the resulting speed. */
void start_rider_upward_launch(uint32_t enemy, uint32_t *p_speed_result, uint32_t *p_direction)
{
	OBJECT(enemy)->animation = 3u;
	OBJECT(enemy)->animation_flags = 0u;
	aim_rider_upward(enemy, p_speed_result, p_direction);
}

/* Gives the object a velocity through set_sprite_direction_vector at a fixed angle of three eighths of a
   turn (negated when mirrored) using the object's own speed, and stores that speed. */
void aim_rider_upward(uint32_t object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint8_t launch_angle = 0;
	uint16_t speed_low = 0;
	uint32_t object_2 = 0;

	launch_angle = 0x60u;
	if (OBJECT(object)->mirrored != 0u)
		launch_angle = (uint8_t)(0u - launch_angle);
	object_2 = object;
	speed_low = OBJECT(object_2)->speed;
	ground_distance_0_7 = speed_low;
	*p_direction = set_sprite_direction_vector(launch_angle, speed_low, object_2);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed_low;
}

/* When the object is mirrored it runs the second layer decision with the tile flags kept in
   probe_tile_kind_0_15, otherwise it sets action 3 and clears its step and velocities. */
void resolve_priority_alt_or_reset(uint16_t sprite_attribute, uint32_t player, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	if (OBJECT(player)->mirrored != 0u)
	{
		resolve_layer_priority_by_probe_flags_alt(sprite_attribute, player, p_offscreen_flag, p_slot_offset);
		return;
	}
	OBJECT(player)->action = 3u;
	clear_player_state_and_velocities(player);
}

/* When the object is mirrored it sets action 3 and clears its step and velocities, otherwise it runs the
   second layer decision with the tile flags kept in probe_tile_kind_0_15. */
void resolve_layer_priority_alt_inverted(uint16_t sprite_attribute, uint32_t player, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	if (OBJECT(player)->mirrored != 0u)
	{
		OBJECT(player)->action = 3u;
		clear_player_state_and_velocities(player);
		return;
	}
	resolve_layer_priority_by_probe_flags_alt(sprite_attribute, player, p_offscreen_flag, p_slot_offset);
}

/* Takes the tile flags from the high byte of probe_tile_kind_0_15 and runs resolve_player_layer_priority
   with them, as the other copy does. */
void resolve_layer_priority_by_probe_flags_alt(uint16_t sprite_attribute, uint32_t player, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	uint16_t layer_flags = 0;

	layer_flags = probe_tile_kind_0_15 & 0xFF00u;
	resolve_player_layer_priority(layer_flags, sprite_attribute, player, p_offscreen_flag, p_slot_offset);
}

/* Unless enter_state_20 takes the object over, it updates the map direction and then acts by step: 0
   starts the ledge bounce, 1 and 2 check the forward landing, 3 collides and changes state. */
void rider_step_jump_and_landing(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint16_t distance = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
	switch (OBJECT(object)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		enemy_jump_ledge_bounce(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 1:
		check_forward_landing_with_timer(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 2:
		check_forward_landing_entry(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 3:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		distance = probe_y_0_15 & 0xFFFFu;
		collide_and_change_state(x_position, distance, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	}
}

/* Checks for a sprite collision at the enemy's jumping position and, on a hit that is not a wall,
   bounces the enemy off the ledge. */
void enemy_jump_ledge_bounce(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_jump_x_result, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint16_t x_position_2 = 0;
	uint32_t y_position_2 = 0;

	*p_jump_x_result = (*p_jump_x_result & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_jump_x_result;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, p_jump_x_result, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		reset_rider_state_to_seven(enemy);
		return;
	}
	OBJECT(enemy)->step++;
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(enemy)->y += *p_y_distance;
	OBJECT(enemy)->animation = 7u;
	x_position_2 = second_probe_x_0_15 & 0xFFFFu;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	bounce_off_ledge(x_position_2, tile_number, enemy, p_collision_tile, p_y_distance, p_jump_x_result, p_target_slot);
}

/* Unused: Sets the object's launch velocity using a direction vector computed from its facing sign, with
   a higher speed when a collision is detected at the launch position. */
void launch_object_forward_at_speed_chosen_by_collision_probe(uint16_t launch_x, uint32_t launch_y, uint32_t unused_param_d4, uint32_t unused_param_d5, uint32_t object, uint8_t sr_system)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint8_t launch_angle = 0;
	uint16_t speed = 0;
	uint32_t ignored = 0, launch_x_truncated = 0, object_2 = 0, y_position = 0;

	OBJECT(object)->animation_flags = 0u;
	launch_x_truncated = launch_x;
	fetch_x_offset_0_7 = launch_x_truncated;
	y_position = (uint16_t)(launch_y + 0x28u);
	check_sprite_collision(launch_y, object, sr_system, &unused_param_d4, &unused_param_d5, &launch_x_truncated, &y_position, &ignored, &ground_found, &ignored_2);
	if (ground_found)
	{
		launch_angle = 8u;
		if ((int8_t)OBJECT(object)->angle < 0)
			launch_angle = (uint8_t)(0u - launch_angle);
		speed = 0x640u;
		ground_distance_0_7 = 0x640u;
	}
	else
	{
		launch_angle = 8u;
		if ((int8_t)OBJECT(object)->angle < 0)
			launch_angle = (uint8_t)(0u - launch_angle);
		speed = 0x540u;
		ground_distance_0_7 = 0x540u;
	}
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	object_2 = object;
	set_sprite_direction_vector(launch_angle, speed, object_2);
}

/* Runs check_vertical_proximity_with_timer, which can switch the object to animation 27 and counts its
   step, then check_forward_landing with the probe point. */
void check_forward_landing_with_timer(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t result_y = *p_result_y;
	uint16_t x_offset = 0;

	result_y = check_vertical_proximity_with_timer(result_y, object);
	y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	x_offset = probe_y_0_15 & 0xFFFFu;
	check_forward_landing(y_position, x_offset, tile_number, object, p_collision_tile, p_y_distance, &result_y, p_target_slot);
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* Runs check_vertical_proximity_entry, which can switch the object to animation 27, then
   check_forward_landing with the probe point. */
void check_forward_landing_entry(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t result_y = *p_result_y;
	uint16_t x_offset = 0;

	result_y = check_vertical_proximity_entry(result_y, object);
	y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	x_offset = probe_y_0_15 & 0xFFFFu;
	check_forward_landing(y_position, x_offset, tile_number, object, p_collision_tile, p_y_distance, &result_y, p_target_slot);
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* While the object is falling it limits the fall speed, checks the ground below and probes the point
   ahead: on a landing surface it stands the object on it, clears its velocities, advances step and sets
   a flag bit on the object two slots on; on stage number 4 with y below 16 it sets state 32 instead. */
void check_forward_landing(uint16_t y_position, uint16_t x_offset, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t result_y = *p_result_y;
	uint32_t ground_found = 0, ignored = 0;
	uint16_t x_position = 0;
	uint32_t y_position_2 = 0;
	uint16_t stack = 0;

	limit_object_fall_speed(enemy);
	if (OBJECT(enemy)->y_speed < 0)
	{
		x_position = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_enemy_ground_collision(x_position, tile_number, enemy, p_collision_tile, p_y_distance, &result_y, p_target_slot);
		if (stage_number != 4u || (int16_t)OBJECT(enemy)->y >= 0x10)
		{
			result_y = y_position;
			fetch_x_offset_0_7 = result_y;
			y_position_2 = x_offset;
			check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &result_y, &y_position_2, p_target_slot, &ground_found, &ignored);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (ground_found && (uint8_t)probe_tile_kind_0_15 != 5u)
			{
				if ((uint8_t)probe_tile_kind_0_15 != 3u)
				{
					*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(enemy)->y += *p_y_distance;
					clear_object_velocities(enemy);
					OBJECT(enemy)->step++;
					OBJECT(enemy + 0x100u)->flags |= 0x40u;
				}
				else
				{
					*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					stack = *p_y_distance;
					result_y = y_position;
					fetch_x_offset_0_7 = result_y;
					y_position_2 = (uint16_t)(x_offset - 8u);
					check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &result_y, &y_position_2, p_target_slot, &ground_found, &ignored);
					probe_tile_kind_0_15 = *p_collision_tile;
					if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
					{
						*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
						ground_distance_0_7 = *p_y_distance;
						*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						OBJECT(enemy)->y += *p_y_distance;
						clear_object_velocities(enemy);
						OBJECT(enemy)->step++;
						OBJECT(enemy + 0x100u)->flags |= 0x40u;
					}
					else
					{
						*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
						ground_distance_0_7 = *p_y_distance;
					}
				}
			}
		}
		else
			set_enemy_state_32(enemy);
	}
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* Sets the object's action to 32 by calling set_player_state_32. */
void set_enemy_state_32(uint32_t enemy)
{
	set_player_state_32(enemy);
}

/* Probes the map at the given point: with no ground it resets to state 7, otherwise it stands the object
   on the ground and chooses by tile kind between action 38, action 15, action 14, or (kind 5) undoing
   the ground adjustment of y. */
void collide_and_change_state(uint16_t angle, uint16_t distance, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t y_position = 0, y_position_2 = 0;

	y_position = angle;
	fetch_x_offset_0_7 = y_position;
	y_position_2 = distance;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &y_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		reset_rider_state_to_seven(object);
	else
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 8:
			set_player_state_thirty_eight_copy(object);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_object_state_fourteen(object);
			break;
		case 4:
			set_object_state_fifteen(object);
			break;
		case 5:
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			subtract_from_object_y(*p_y_distance, object);
			break;
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Sets the object's action to 14 and clears its step and velocities. */
void set_object_state_fourteen(uint32_t object)
{
	OBJECT(object)->action = 0xEu;
	clear_player_state_and_velocities(object);
}

/* Sets the object's action to 15 and clears its step and velocities. */
void set_object_state_fifteen(uint32_t object)
{
	OBJECT(object)->action = 0xFu;
	clear_player_state_and_velocities(object);
}

/* Subtracts the given amount from the object's y position. */
void subtract_from_object_y(uint16_t amount, uint32_t object)
{
	OBJECT(object)->y -= amount;
}

/* Unless enter_state_20 has just put the rider into state 32, updates the rider's map direction and then
   dispatches on its step to collide_and_change_state, check_forward_bounce or the two screen-offset
   landing checks. */
void rider_dispatch_collision_substates(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t distance = 0, x_offset = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch (OBJECT(rider)->step)
	{
	case 3:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		distance = probe_y_0_15 & 0xFFFFu;
		collide_and_change_state(x_position, distance, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		x_offset = probe_y_0_15 & 0xFFFFu;
		check_forward_bounce(x_position, x_offset, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		rider_step_screen_offset_landing(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		update_screen_and_check_forward_landing(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks for a surface ahead and bounces the enemy off it, or stops it in state 7 when nothing is hit. */
void check_forward_bounce(uint16_t y_position, uint16_t x_offset, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint16_t x_position = 0;
	uint32_t y_position_2 = 0;

	*p_result_y = (*p_result_y & ~0xFFFFu) | y_position;
	fetch_x_offset_0_7 = *p_result_y;
	y_position_2 = x_offset;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, p_result_y, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		reset_rider_state_to_seven(enemy);
		return;
	}
	OBJECT(enemy)->step++;
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(enemy)->y += *p_y_distance;
	OBJECT(enemy)->animation = 0xFu;
	OBJECT(enemy)->animation_flags = 0u;
	x_position = second_probe_x_0_15 & 0xFFFFu;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	bounce_off_ledge(x_position, tile_number, enemy, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
}

/* Updates the object's screen offset from its velocities, then checks for a forward landing surface with
   a timer. */
void rider_step_screen_offset_landing(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	update_object_screen_offset(object);
	check_forward_landing_with_timer(direction, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
}

/* Unless bit 6 of the third sprite part's flags is set, moves that part's sprite_x and sprite_y with the
   scroll of layer A or layer B (chosen by bit 5 of the object's contact_mask), the horizontal scroll
   subtracted. */
void update_object_screen_offset(uint32_t object)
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

/* Updates the object's screen offset, then checks for a forward landing surface and stores the resulting
   vertical distance. */
void update_screen_and_check_forward_landing(uint8_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	update_object_screen_offset(object);
	check_forward_landing_entry(y_position, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
}

/* Unless enter_state_20 has put the object into state 32, updates its map direction and dispatches on
   its step to collide_and_change_state, check_forward_redirect, check_overhead_with_timer or
   check_overhead_entry. */
void enemy_state_collision_dispatch(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint16_t distance = 0, x_offset = 0, y_position_2 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position_2 = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(y_position, y_position_2, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
	switch (OBJECT(object)->step)
	{
	case 3:
		y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		distance = probe_y_0_15 & 0xFFFFu;
		collide_and_change_state(y_position, distance, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	case 0:
		y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		x_offset = probe_y_0_15 & 0xFFFFu;
		check_forward_redirect(y_position, x_offset, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	case 1:
		check_overhead_with_timer(y_position, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	case 2:
		check_overhead_entry(y_position, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	}
}

/* Checks for a surface ahead and redirects the enemy away from it, or stops it in state 7 when nothing
   is hit. */
void check_forward_redirect(uint16_t y_position, uint16_t x_offset, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint16_t angle = 0;
	uint32_t y_position_2 = 0;

	*p_result_y = (*p_result_y & ~0xFFFFu) | y_position;
	fetch_x_offset_0_7 = *p_result_y;
	y_position_2 = x_offset;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, p_result_y, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		reset_rider_state_to_seven(enemy);
		return;
	}
	OBJECT(enemy)->step++;
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(enemy)->y += *p_y_distance;
	OBJECT(enemy)->animation = 8u;
	angle = second_probe_x_0_15 & 0xFFFFu;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	collide_and_set_direction(angle, tile_number, enemy, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
}

/* Checks for a collision and, whether hit or not, sets the object's direction and speed to move away
   from or toward the obstacle. */
void collide_and_set_direction(uint16_t angle, uint32_t tile_number, uint32_t object, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_direction_vector, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t probe_x_position = 0, y_position = 0;

	OBJECT(object)->animation_flags = 0u;
	if (stage_number != 4u || layer_a_progress < 0x520u || (layer_a_progress < 0x680u && layer_a_progress >= 0x5C0u))
	{
		*p_direction = (*p_direction & ~0xFFu) | 0xCu;
		if (OBJECT(object)->mirrored != 0u)
			*p_direction = (*p_direction & ~0xFFu) | (uint8_t)(0u - *p_direction);
		*p_speed = (*p_speed & ~0xFFFFu) | 0x380u;
		ground_distance_0_7 = *p_speed;
		*p_direction_vector = set_object_direction_vector(*p_direction, *p_speed, object);
		return;
	}
	probe_x_position = angle;
	fetch_x_offset_0_7 = probe_x_position;
	y_position = (uint16_t)(tile_number - 0x20u);
	check_sprite_collision(tile_number, object, 0u, p_direction, p_speed, &probe_x_position, &y_position, p_target_slot, &ground_found, &ignored);
	if (ground_found == 0u)
	{
		*p_direction = (*p_direction & ~0xFFu) | 0x20u;
		if (OBJECT(object)->mirrored != 0u)
			*p_direction = (*p_direction & ~0xFFu) | (uint8_t)(0u - *p_direction);
		*p_speed = (*p_speed & ~0xFFFFu) | 0x4C0u;
		ground_distance_0_7 = *p_speed;
		*p_direction_vector = set_object_direction_vector(*p_direction, *p_speed, object);
		return;
	}
	*p_direction = (*p_direction & ~0xFFu) | 0xCu;
	if (OBJECT(object)->mirrored != 0u)
		*p_direction = (*p_direction & ~0xFFu) | (uint8_t)(0u - *p_direction);
	*p_speed = (*p_speed & ~0xFFFFu) | 0x380u;
	ground_distance_0_7 = *p_speed;
	*p_direction_vector = set_object_direction_vector(*p_direction, *p_speed, object);
}

/* Checks vertical proximity with a timer, then checks for an overhead ceiling and adjusts the object's
   vertical position. */
void check_overhead_with_timer(uint8_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t result_y = *p_result_y;

	result_y = check_vertical_proximity_with_timer(result_y, object);
	check_overhead_clearance(y_position, tile_number, object, p_collision_tile, p_y_distance, &result_y, p_target_slot);
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* Checks vertical proximity entry, then checks for an overhead ceiling and adjusts the object's vertical
   position. */
void check_overhead_entry(uint8_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t result_y = *p_result_y;

	result_y = check_vertical_proximity_entry(result_y, object);
	check_overhead_clearance(y_position, tile_number, object, p_collision_tile, p_y_distance, &result_y, p_target_slot);
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* Clamps the enemy's vertical position, gives it downward acceleration when it has no vertical speed,
   and once it is falling checks the ground with check_enemy_ground_collision and then
   collide_check_above (or, in stage 4 near the top, puts it in state 32). */
void check_overhead_clearance(uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint16_t distance = 0, x_position = 0;

	limit_object_fall_speed(enemy);
	if ((uint16_t)OBJECT(enemy)->y_speed == 0u)
	{
		if ((uint16_t)OBJECT(enemy)->y_acceleration == 0u)
			OBJECT(enemy)->y_acceleration = -0x40;
	}
	else if (OBJECT(enemy)->y_speed < 0)
	{
		x_position = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_enemy_ground_collision(x_position, tile_number, enemy, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		if (stage_number != 4u || (int16_t)OBJECT(enemy)->y >= 0x10)
		{
			y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			distance = probe_y_0_15 & 0xFFFFu;
			collide_check_above(y_position, distance, tile_number, enemy, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		}
		else
			set_enemy_state_32(enemy);
	}
}

/* Checks for a collision and, on a hit with a non-floor tile, re-checks eight units above to decide
   whether to stop the object or keep its height. */
void collide_check_above(uint16_t angle, uint16_t distance, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t y_position = 0, y_position_2 = 0;
	uint16_t stack = 0;

	y_position = angle;
	fetch_x_offset_0_7 = y_position;
	y_position_2 = distance;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &y_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found && (uint8_t)probe_tile_kind_0_15 != 5u)
	{
		if ((uint8_t)probe_tile_kind_0_15 != 3u)
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_y_distance;
			clear_object_velocities(object);
			OBJECT(object)->step++;
		}
		else
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			stack = *p_y_distance;
			y_position = angle;
			fetch_x_offset_0_7 = y_position;
			y_position_2 = (uint16_t)(distance - 8u);
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &y_position, &y_position_2, p_target_slot, &ground_found, &ignored);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
			{
				*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
				ground_distance_0_7 = *p_y_distance;
				*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(object)->y += *p_y_distance;
				clear_object_velocities(object);
				OBJECT(object)->step++;
			}
			else
			{
				*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
				ground_distance_0_7 = *p_y_distance;
			}
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Unless enter_state_20 put the rider into state 32, updates its map direction and dispatches on its
   step to collide_and_change_state, bounce_object_downward or check_below_and_stop. */
void rider_movement_and_bounce(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t result_y = *p_result_y;
	uint16_t distance = 0, y_position_2 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position_2 = probe_y_0_15 & 0xFFFFu;
		set_rider_part_priorities_from_map(y_position, y_position_2, tile_number, object, p_collision_tile, p_y_distance, &result_y, p_target_slot);
		switch (OBJECT(object)->step)
		{
		case 2:
			y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			distance = probe_y_0_15 & 0xFFFFu;
			collide_and_change_state(y_position, distance, tile_number, object, p_collision_tile, p_y_distance, &result_y, p_target_slot);
			break;
		case 0:
			result_y = bounce_object_downward(result_y, object);
			break;
		case 1:
			check_below_and_stop(y_position, tile_number, object, p_collision_tile, p_y_distance, &result_y, p_target_slot);
			break;
		}
	}
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* Steps the object on, picks animation 9 or 27 from the vertical proximity check's carry, clears its
   animation flags and velocities, and sets its downward acceleration. */
uint32_t bounce_object_downward(uint32_t vertical_distance, uint32_t object)
{
	uint32_t in_proximity = 0;

	OBJECT(object)->step++;
	check_vertical_proximity_four_zones(object, &vertical_distance, &in_proximity);
	if (in_proximity == 0u)
		OBJECT(object)->animation = 9u;
	else
		OBJECT(object)->animation = 0x1Bu;
	OBJECT(object)->animation_flags = 0u;
	clear_object_velocities(object);
	OBJECT(object)->y_acceleration = -0x40;
	return vertical_distance;
}

/* Checks vertical proximity, then checks for ground below the enemy and stops it if it hits solid
   ground. */
void check_below_and_stop(uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint16_t distance = 0;
	uint32_t result_y = 0;

	check_vertical_proximity_entry(result_y, enemy);
	y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	distance = probe_y_0_15 & 0xFFFFu;
	collide_check_below(y_position, distance, tile_number, enemy, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
}

/* Clamps the object's vertical position, checks for a collision with a non-floor tile, and stops the
   object if it hits solid ground. */
void collide_check_below(uint16_t angle, uint16_t distance, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t y_position = 0, y_position_2 = 0;

	limit_object_fall_speed(object);
	y_position = angle;
	fetch_x_offset_0_7 = y_position;
	y_position_2 = distance;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &y_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found && (uint8_t)probe_tile_kind_0_15 != 5u)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		clear_object_velocities(object);
		OBJECT(object)->step++;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Dispatches rider collision handling by sub-state, covering sprite collision, platform landing,
   overhead, facing direction, and projectile launch. */
void rider_collision_dispatch(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint16_t x_position = 0, y_position_2 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	switch (OBJECT(object)->step)
	{
	case 0:
		y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		x_position = probe_y_0_15 & 0xFFFFu;
		rider_sprite_collision_check(y_position, x_position, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	case 1:
		y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position_2 = probe_y_0_15 & 0xFFFFu;
		check_rider_platform_landing(y_position, y_position_2, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	case 2:
		y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		check_rider_platform_overhead(y_position, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	case 3:
		*p_result_y = step_on_when_falling(*p_result_y, object);
		return;
	case 4:
		y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		check_platform_landing(y_position, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	case 5:
		launch_object_horizontally(object, p_y_distance, p_result_y);
		return;
	case 6:
		y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position_2 = probe_y_0_15 & 0xFFFFu;
		check_rider_platform_below(y_position, y_position_2, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	case 7:
		y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position_2 = probe_y_0_15 & 0xFFFFu;
		check_rider_platform_transition(y_position, y_position_2, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	}
}

/* Updates the rider's map direction and checks for a sprite collision; a miss or a tile of kind five
   resets it to state 7, otherwise it steps on, snaps its y to the surface, starts animation 10 and sets
   the draw order of its three parts. */
void rider_sprite_collision_check(uint16_t y_position, uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0, result_y = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(y_position, x_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	result_y = y_position;
	fetch_x_offset_0_7 = result_y;
	y_position_2 = x_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_y, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		reset_rider_state_to_seven(object);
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
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* Updates the map direction and checks for a sprite collision; a miss flags the third part and sets
   action 7, a hit snaps the rider's y to the surface and, once its animation flag bit 2 is set, steps it
   on and launches it with set_sprite_direction_vector at speed 0x480. */
void check_rider_platform_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_carry_flag)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint32_t ignored = 0, object_2 = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_carry_flag, &ground_found, &ignored_2);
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

/* Checks map and sprite collisions above the rider and sets a downward velocity when no blocking tile is
   found at the primary or secondary height. */
void check_rider_platform_overhead(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_carry_flag)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = 0x38u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_carry_flag, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 3u)
	{
		updated_x_position = x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = 0x18u;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_carry_flag, &ground_found, &ignored_3);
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
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Runs reset_part_priorities and, once the object's vertical speed has turned negative (it is falling),
   steps it on and clears animation flag bit 2 on its first two parts. */
uint32_t step_on_when_falling(uint32_t count, uint32_t object)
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

/* Checks for a surface at a fixed depth below the object; on a hit it steps on, snaps its y to the
   surface, clears its velocities and clears animation flag bit 2 on its first two parts. */
void check_platform_landing(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t x_position = 0, y_position_2 = 0;

	x_position = y_position;
	fetch_x_offset_0_7 = x_position;
	y_position_2 = 0x18u;
	check_sprite_collision(tile_number, object, 0u, p_tile_result, p_y_distance, &x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_result;
	if (ground_found)
	{
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		clear_object_velocities(object);
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
}

/* Once the object's animation flag bit 2 is set, steps it on, clears that flag on its first two parts,
   zeroes its horizontal acceleration, sets its downward acceleration and launches the object itself
   horizontally (angle zero, speed 0x4C0) with set_sprite_direction_vector. */
void launch_object_horizontally(uint32_t object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;
	uint32_t object_2 = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	OBJECT(object)->step++;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	direction = 0u;
	speed = 0x4C0u;
	ground_distance_0_7 = 0x4C0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	object_2 = object;
	*p_direction = set_sprite_direction_vector(direction, speed, object_2);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Clamps the rider's vertical speed; while it is still rising only runs reset_part_priorities, and once
   falling updates the map direction, sets the draw order and, on a sprite collision with a tile other
   than kind five, snaps y to the surface, clears velocities and steps on. */
void check_rider_platform_below(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_carry_flag)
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
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_carry_flag, &ground_found, &ignored_3);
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

/* Checks map and sprite collisions for the rider and transitions to the appropriate state based on the
   collision tile type when the landing flag is set. */
void check_rider_platform_transition(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_carry_flag)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_carry_flag, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		reset_rider_state_to_seven(object);
	else if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 5:
			reset_rider_state_to_seven(object);
			break;
		case 3:
			*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
			set_object_state_by_bit(*p_collision_tile, object);
			break;
		case 1:
			toggle_object_state_four_three(object);
			break;
		case 2:
			toggle_object_state_three_four(object);
			break;
		case 4:
			reset_player_state_for_rider(object);
			break;
		case 6:
			leave_rider_state_unchanged();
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
			reset_rider_state_and_velocities(object);
			break;
		case 8:
			set_player_state_thirty_eight_copy(object);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Unless enter_state_20 put the rider into state 32, dispatches on its step to the platform checks:
   starting the descent, landing, overhead, falling, surface below, launch, and the two platform-below
   transitions. */
void rider_dispatch_platform_states(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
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
		check_rider_platform_below(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 7:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_rider_platform_transition(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		rider_check_and_set_state_ten(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 1:
		update_screen_and_check_rider_landing(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 2:
		update_screen_and_check_rider_overhead(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 3:
		*p_target_slot = offset_and_step_on_when_falling(*p_target_slot, rider);
		return;
	case 4:
		check_surface_below(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 5:
		scroll_and_launch_horizontally(rider, p_y_distance, p_target_slot);
		return;
	}
}

/* Updates the rider's map direction and checks for a sprite collision; a miss or a tile of kind five
   resets it to state 7, otherwise it steps on, snaps y to the surface, starts animation 16 and sets the
   draw order of its three parts. */
void rider_check_and_set_state_ten(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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
		reset_rider_state_to_seven(object);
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

/* Updates the object's screen offset and then checks for a rider platform landing surface. */
void update_screen_and_check_rider_landing(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint16_t y_position_2 = 0;

	update_object_screen_offset(object);
	y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position_2 = probe_y_0_15 & 0xFFFFu;
	check_rider_platform_landing(y_position, y_position_2, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
}

/* Updates the object's screen offset and then checks for a rider platform overhead ceiling. */
void update_screen_and_check_rider_overhead(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	update_object_screen_offset(object);
	y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	check_rider_platform_overhead(y_position, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
}

/* Moves the third sprite part with the layer scroll via update_object_screen_offset, then runs
   step_on_when_falling. */
uint32_t offset_and_step_on_when_falling(uint32_t count, uint32_t object)
{
	update_object_screen_offset(object);
	return step_on_when_falling(count, object);
}

/* Updates the object's screen offset and checks for a platform or surface beneath it to land on. */
void check_surface_below(uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	update_object_screen_offset(enemy);
	y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	check_platform_landing(y_position, tile_number, enemy, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
}

/* Moves the third sprite part with the layer scroll via update_object_screen_offset, then runs
   launch_object_horizontally on the enemy. */
void scroll_and_launch_horizontally(uint32_t enemy, uint32_t *p_speed_result, uint32_t *p_direction)
{
	update_object_screen_offset(enemy);
	launch_object_horizontally(enemy, p_speed_result, p_direction);
}

/* Unless enter_state_20 put the rider into state 32, dispatches on its step to the jump phases: the
   start (animation 11), the launch, the two proximity-checked flights and the landing collision. */
void rider_dispatch_jump_states(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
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
		rider_check_and_set_state_eleven(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		rider_collide_and_launch(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 2:
		update_rider_position_with_proximity(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 3:
		rider_check_vertical_proximity_jump(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 4:
		rider_map_collide_and_change_state(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	}
}

/* Updates the rider's map direction and checks for a sprite collision; a miss or a tile of kind five
   resets it to state 7, otherwise it steps on, snaps y to the surface, starts animation 11 and sets the
   draw order of its three parts. */
void rider_check_and_set_state_eleven(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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
		reset_rider_state_to_seven(object);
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

/* Updates the map direction and checks for a sprite collision; a miss resets the rider to state 7, a hit
   snaps y and, once its animation flag bit 2 is set, steps on, stores a height timer in action_time_byte
   and launches it with set_sprite_direction_vector at speed 0x480. */
void rider_collide_and_launch(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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
		reset_rider_state_to_seven(object);
	else
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		if ((OBJECT(object)->animation_flags & 4u) != 0u)
		{
			OBJECT(object)->step++;
			OBJECT(object)->animation_flags &= ~4u;
			OBJECT(object + 0x80u)->animation_flags &= ~4u;
			OBJECT(object)->action_time_byte = m68k_shift(M68K_ROR, (uint16_t)(OBJECT(object)->y - 0x10u), 4u, 0u, 16);
			*p_collision_tile &= ~0xFFu;
			*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x480u;
			ground_distance_0_7 = *p_y_distance;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->y_acceleration = -0x40;
			object_2 = object;
			*p_updated_x_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
		}
	}
}

/* Checks vertical proximity with a timer, then updates the rider's position and checks for map or sprite
   collisions. */
void update_rider_position_with_proximity(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint16_t y_position_2 = 0;
	uint32_t result_y = 0;

	check_vertical_proximity_with_timer(result_y, object);
	y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position_2 = probe_y_0_15 & 0xFFFFu;
	rider_update_position_and_collide(y_position, y_position_2, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
}

/* Checks vertical proximity for entry, then updates the rider's position and collision for the jump
   state. */
void rider_check_vertical_proximity_jump(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t x_position_result = 0;

	check_vertical_proximity_entry(x_position_result, rider);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	rider_update_position_and_collide(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
}

/* Clamps the object's vertical position, then updates map direction or checks sprite collision depending
   on the vertical state, adjusting the scroll and clearing velocities on a hit. */
void rider_update_position_and_collide(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	limit_object_fall_speed(object);
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) >= 0)
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	else if (OBJECT(object)->action_time_byte <= (uint8_t)m68k_shift(M68K_ROR, OBJECT(object)->y, 4u, 0u, 16))
		updated_x_position = reset_part_priorities(updated_x_position, object);
	else
	{
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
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
			OBJECT(object)->draw_order = 0x20u;
			OBJECT(object + 0x80u)->draw_order = 0x20u;
			OBJECT(object + 0x100u)->draw_order = 0x20u;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the rider's map direction at the probe position, then runs collide_and_change_state and passes
   the resulting position back to the caller. */
void rider_map_collide_and_change_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t distance = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	distance = probe_y_0_15 & 0xFFFFu;
	collide_and_change_state(x_position, distance, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Unless enter_state_20 put the rider into state 32, runs update_rider_map_animations and dispatches on
   its step to check_platform_landing_jump (landing) or rider_collide_with_offset_and_state (waiting on
   the animation). */
void rider_check_vertical_proximity_walk(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint16_t jump_height = 0, y_position = 0;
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
			jump_height = probe_y_0_15 & 0xFFFFu;
			check_platform_landing_jump(x_position, jump_height, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
			break;
		case 1:
			rider_collide_with_offset_and_state(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
			break;
		}
	}
}

/* Clears the object's velocities and checks for a sprite collision; a miss or a tile of kind five resets
   it to state 7, otherwise it applies the platform's offset, steps on, snaps y, clears bit 7 of combat
   (it can no longer be hit) and starts animation 12. */
void check_platform_landing_jump(uint16_t y_position, uint16_t jump_height, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t x_position = 0, y_position_2 = 0;

	clear_object_velocities(object);
	x_position = y_position;
	fetch_x_offset_0_7 = x_position;
	y_position_2 = jump_height;
	check_sprite_collision(tile_number, object, 0u, p_tile_result, p_y_distance, &x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_result;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		reset_rider_state_to_seven(object);
	else
	{
		*p_tile_result = (*p_tile_result & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position(*p_tile_result, object, *p_target_slot);
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->combat &= 0x7Fu;
		OBJECT(object)->animation = 0xCu;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
}

/* Runs check_collision_apply_offset at the probe position and, once the object's animation flag bit 2 is
   set, runs check_sprite_and_set_state. */
void rider_collide_with_offset_and_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_sprite_and_set_state(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	}
}

/* Checks for a sprite collision and sets the object's state according to the collision type, or state
   seven if nothing was hit. */
void check_sprite_and_set_state(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint16_t second_x = 0;
	uint32_t probe_x_position = 0, y_position_2 = 0;

	probe_x_position = x_position;
	fetch_x_offset_0_7 = probe_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &probe_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		reset_rider_state_to_seven(object);
	else
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 5:
			reset_rider_state_to_seven(object);
			break;
		case 3:
			second_x = second_probe_x_0_15 & 0xFFFFu;
			tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			check_player_double_jump_collision(x_position, y_position, second_x, tile_number, object, p_collision_tile, p_y_distance, &probe_x_position, p_target_slot);
			break;
		case 1:
			toggle_object_state_four_three(object);
			break;
		case 2:
			toggle_object_state_three_four(object);
			break;
		case 4:
			reset_player_state_for_rider(object);
			break;
		case 6:
			leave_rider_state_unchanged();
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
			reset_rider_state_and_velocities(object);
			break;
		case 8:
			set_player_state_thirty_eight_copy(object);
			break;
		}
	}
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (probe_x_position & 0xFFFFu);
}

/* Unless enter_state_20 put the rider into state 32, runs update_rider_map_animations and dispatches on
   its step to check_platform_landing_walk (landing) or check_rider_landing_sprite (waiting on the
   animation). */
void rider_check_vertical_proximity_fall(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint16_t walk_height = 0, y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_result, &ignored, p_target_slot);
		switch (OBJECT(rider)->step)
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			walk_height = probe_y_0_15 & 0xFFFFu;
			check_platform_landing_walk(x_position, walk_height, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
			break;
		case 1:
			check_rider_landing_sprite(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
			break;
		}
	}
}

/* Clears the object's velocities and checks for a sprite collision; a miss or a tile of kind five resets
   it to state 7, otherwise it steps on, snaps y, clears bit 7 of combat (it can no longer be hit) and
   starts animation 13. */
void check_platform_landing_walk(uint16_t y_position, uint16_t walk_height, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t x_position = 0, y_position_2 = 0;

	clear_object_velocities(object);
	x_position = y_position;
	fetch_x_offset_0_7 = x_position;
	y_position_2 = walk_height;
	check_sprite_collision(tile_number, object, 0u, p_tile_result, p_y_distance, &x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_result;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		reset_rider_state_to_seven(object);
	else
	{
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->combat &= 0x7Fu;
		OBJECT(object)->animation = 0xDu;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
}

/* Once animation flag bit 2 of the rider's third sprite part is set, runs check_sprite_and_set_state at
   the probe position. */
void check_rider_landing_sprite(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	if ((OBJECT(rider + 0x100u)->animation_flags & 4u) != 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_sprite_and_set_state(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
	}
}

/* Unless enter_state_20 put the rider into state 32, dispatches on its step to the platform-fall phases:
   jumping off, waiting for the target column, the two timed or entry fall checks and the landing
   collision. */
void rider_dispatch_platform_fall(uint8_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint16_t fall_state_index = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	fall_state_index = (uint16_t)((uint32_t)(int8_t)OBJECT(rider)->step << 2);
	switch (fall_state_index)
	{
	case 16:
		rider_map_collide_and_change_state(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 0:
		rider_jump_from_platform(x_position, tile_number, fall_state_index, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 4:
		rider_handle_platform_landing(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 8:
		rider_check_platform_fall_timed(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 12:
		rider_check_platform_fall_entry(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	}
}

/* Picks a random target column into action_time_byte from the random seed, updates the rider's map
   direction, steps on and starts animation 14 with draw order 4 on its three parts. */
void rider_jump_from_platform(uint16_t x_position, uint32_t tile_number, uint32_t seed, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	seed = generate_random_seed(seed);
	OBJECT(rider)->action_time_byte = ((seed & 0xF0u) + 0x80u) >> 4;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
	OBJECT(rider)->step++;
	OBJECT(rider)->animation = 0xEu;
	OBJECT(rider)->animation_flags = 0u;
	OBJECT(rider)->draw_order = 4u;
	OBJECT(rider + 0x80u)->draw_order = 4u;
	OBJECT(rider + 0x100u)->draw_order = 4u;
}

/* Updates the rider's map direction; once it has reached the target column in action_time_byte (or none
   is set) and its animation flag bit 2 is set, steps on and launches it with set_sprite_direction_vector
   at speed 0x640. Reaching the column also clears it and mirrors the rider by which half of the screen
   it is in. */
void rider_handle_platform_landing(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint8_t mirrored = 0;
	uint16_t y_position = 0;
	uint32_t object = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
	if (OBJECT(rider)->action_time_byte == 0u)
	{
		if ((OBJECT(rider)->animation_flags & 4u) != 0u)
		{
			OBJECT(rider)->step++;
			OBJECT(rider)->animation_flags &= ~4u;
			OBJECT(rider + 0x80u)->animation_flags &= ~4u;
			*p_collision_tile &= ~0xFFu;
			*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x640u;
			ground_distance_0_7 = *p_y_distance;
			OBJECT(rider)->x_acceleration = 0;
			OBJECT(rider)->y_acceleration = -0x40;
			object = rider;
			*p_x_position_result = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object);
		}
	}
	else if ((uint8_t)(OBJECT(rider)->x >> 4) == OBJECT(rider)->action_time_byte)
	{
		OBJECT(rider)->action_time_byte = 0u;
		mirrored = 1u;
		if (OBJECT(rider)->x < 0x100u)
			mirrored = 0u;
		OBJECT(rider)->mirrored = mirrored;
		OBJECT(rider)->animation_flags &= ~4u;
		OBJECT(rider + 0x80u)->animation_flags &= ~4u;
		if ((OBJECT(rider)->animation_flags & 4u) != 0u)
		{
			OBJECT(rider)->step++;
			OBJECT(rider)->animation_flags &= ~4u;
			OBJECT(rider + 0x80u)->animation_flags &= ~4u;
			*p_collision_tile &= ~0xFFu;
			*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x640u;
			ground_distance_0_7 = *p_y_distance;
			OBJECT(rider)->x_acceleration = 0;
			OBJECT(rider)->y_acceleration = -0x40;
			object = rider;
			*p_x_position_result = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object);
		}
	}
}

/* Checks vertical proximity with a timer, then checks for a platform fall collision for the rider. */
void rider_check_platform_fall_timed(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t x_position_result = 0;

	check_vertical_proximity_with_timer(x_position_result, rider);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	rider_check_platform_fall(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
}

/* Checks vertical proximity for entry, then checks for a platform fall collision for the rider. */
void rider_check_platform_fall_entry(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t x_position_result = 0;

	check_vertical_proximity_entry(x_position_result, rider);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	rider_check_platform_fall(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
}

/* Clamps the rider's vertical position and checks for a sprite collision when falling, adjusting the
   position and clearing velocities on a hit. */
void rider_check_platform_fall(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t map_direction_result = 0, y_position_2 = 0;

	limit_object_fall_speed(rider);
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &map_direction_result, p_target_slot);
	if ((int8_t)(uint8_t)(OBJECT(rider)->y_speed >> 8u) < 0)
	{
		map_direction_result = x_position;
		fetch_x_offset_0_7 = map_direction_result;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &map_direction_result, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found && (uint8_t)probe_tile_kind_0_15 != 5u)
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(rider)->y += *p_y_distance;
			clear_object_velocities(rider);
			OBJECT(rider)->step++;
			OBJECT(rider)->draw_order = 8u;
			OBJECT(rider + 0x80u)->draw_order = 8u;
			OBJECT(rider + 0x100u)->draw_order = 8u;
		}
	}
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (map_direction_result & 0xFFFFu);
}

/* Unless enter_state_20 put the rider into state 32, updates its map direction and dispatches on its
   step to check_platform_landing_type18 (landing) or check_collision_and_clear_state. */
void rider_update_state_transitions(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint16_t height = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		switch (OBJECT(rider)->step)
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			height = probe_y_0_15 & 0xFFFFu;
			check_platform_landing_type18(x_position, height, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
			break;
		case 1:
			check_collision_and_clear_state(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
			break;
		}
	}
}

/* Checks for a sprite collision; a miss or a tile of kind five sets action 7, otherwise it applies the
   platform's offset, steps on, snaps y, starts animation 18 and queues sound 0x40. */
void check_platform_landing_type18(uint16_t y_position, uint16_t height, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint8_t sound_byte = 0;
	uint32_t x_position = 0, y_position_2 = 0;

	x_position = y_position;
	fetch_x_offset_0_7 = x_position;
	y_position_2 = height;
	check_sprite_collision(tile_number, object, 0u, p_tile_result, p_y_distance, &x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_result;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		OBJECT(object)->action = 7u;
		OBJECT(object)->step = 0u;
	}
	else
	{
		*p_tile_result = (*p_tile_result & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position(*p_tile_result, object, *p_target_slot);
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->animation = 0x12u;
		OBJECT(object)->animation_flags = 0u;
		sound_byte = 0x40u;
		queue_or_play_sound(sound_byte, 0u);
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
}

/* Runs check_collision_apply_offset at the probe position and, once the object's animation flag bit 2 is
   set, sets its action to 0 and clears its player state and velocities. */
void check_collision_and_clear_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->action = 0u;
		clear_player_state_and_velocities(object);
	}
}

/* Unless enter_state_20 put the rider into state 32, runs update_rider_map_animations and dispatches on
   its step to start_object_state_transition or rider_dispatch_state. */
void rider_dispatch_state_with_animations(uint32_t rider, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint16_t y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(*p_x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_result, &ignored, p_target_slot);
		switch (OBJECT(rider)->step)
		{
		case 0:
			start_object_state_transition(rider);
			break;
		case 1:
			rider_dispatch_state(rider, p_x_position, &tile_number, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
			break;
		}
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Steps the object on, clears its sub-step and starts animation 1 with its animation flags cleared. */
void start_object_state_transition(uint32_t object)
{
	OBJECT(object)->step++;
	OBJECT(object)->sub_step = 0u;
	OBJECT(object)->animation = 1u;
	OBJECT(object)->animation_flags = 0u;
}

/* Dispatches on the rider's sub-step to start_animation_when_on_screen (waiting to come on screen),
   start_wave_batch or check_collision_and_clear_state. */
void rider_dispatch_state(uint32_t rider, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;

	switch (OBJECT(rider)->sub_step)
	{
	case 2:
		check_collision_and_clear_state(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
		break;
	case 0:
		start_animation_when_on_screen(rider);
		break;
	case 1:
		start_wave_batch(rider, p_x_position, &tile_number, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
		break;
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* When check_object_screen_position says the object is inside the visible area, starts animation 26 with
   its flags cleared and advances its sub-step. */
void start_animation_when_on_screen(uint32_t object)
{
	uint32_t on_screen = 0;

	on_screen = check_object_screen_position(object);
	if (on_screen == 0u)
		return;
	OBJECT(object)->animation = 0x1Au;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->sub_step++;
}

/* Returns nonzero when the object's y is inside the visible rows and its x inside the visible columns,
   leaving the last offset computed in probe_x_8_15. */
uint32_t check_object_screen_position(uint32_t object)
{
	uint32_t on_screen = 0;
	uint16_t view_offset = 0;
	uint16_t x = 0;

	view_offset = (uint16_t)(OBJECT(object)->y - 0x10u);
	if (view_offset < 0xD0u)
	{
		x = OBJECT(object)->x;
		view_offset = (uint16_t)(x - PAST_LEFT(0x10));
		if (x >= PAST_LEFT(0x10))
		{
			on_screen = view_offset < SCREEN_SPAN(0x10, 0x18);
			probe_x_8_15 = view_offset;
			return on_screen;
		}
	}
	on_screen = 0u;
	probe_x_8_15 = view_offset;
	return on_screen;
}

/* Once the object's animation flag bit 2 is set, runs initialise_wave_batch_for_player, clears the
   second byte of its link, clears that flag on its three parts and advances its sub-step. */
void start_wave_batch(uint32_t player, uint32_t *p_entity_result, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_extend)
{
	if ((OBJECT(player)->animation_flags & 4u) == 0u)
		return;
	initialise_wave_batch_for_player(player, p_entity_result, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_extend);
	OBJECT(player)->link &= 0xFFFF00FFu;
	OBJECT(player)->animation_flags &= ~4u;
	OBJECT(player + 0x80u)->animation_flags &= ~4u;
	OBJECT(player + 0x100u)->animation_flags &= ~4u;
	OBJECT(player)->sub_step++;
}

/* Unless enter_state_20 put the rider into state 32, updates its map direction and dispatches on its
   step to check_platform_landing_type17 (landing) or check_rider_landing_from_dispatch. */
void dispatch_rider_collision_check(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t height = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		switch (OBJECT(rider)->step)
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			height = probe_y_0_15 & 0xFFFFu;
			check_platform_landing_type17(x_position, height, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
			break;
		case 1:
			check_rider_landing_from_dispatch(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
			break;
		}
	}
}

/* Checks for a sprite collision; a miss or a tile of kind five sets action 7, otherwise it applies the
   platform's offset, steps on, snaps y, starts animation 17 and queues sound 0x40. */
void check_platform_landing_type17(uint16_t y_position, uint16_t height, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint8_t sound_byte = 0;
	uint32_t x_position = 0, y_position_2 = 0;

	x_position = y_position;
	fetch_x_offset_0_7 = x_position;
	y_position_2 = height;
	check_sprite_collision(tile_number, object, 0u, p_tile_result, p_y_distance, &x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_result;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		OBJECT(object)->action = 7u;
		OBJECT(object)->step = 0u;
	}
	else
	{
		*p_tile_result = (*p_tile_result & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position(*p_tile_result, object, *p_target_slot);
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->animation = 0x11u;
		OBJECT(object)->animation_flags = 0u;
		sound_byte = 0x40u;
		queue_or_play_sound(sound_byte, 0u);
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
}

/* Applies the collision offset at the probe position and checks for a sprite collision; a miss or a tile
   of kind five sets action 7, otherwise it snaps y to the surface and runs
   check_collision_and_clear_state. */
void check_rider_landing_from_dispatch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, map_direction_result = 0, y_position_2 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	map_direction_result = x_position;
	fetch_x_offset_0_7 = map_direction_result;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &map_direction_result, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		OBJECT(object)->action = 7u;
		OBJECT(object)->step = 0u;
	}
	else
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		check_collision_and_clear_state(x_position, tile_number, object, p_collision_tile, p_y_distance, &map_direction_result, p_target_slot);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (map_direction_result & 0xFFFFu);
}

/* Unless enter_state_20 put the rider into state 32, updates its map direction. At step zero it lands
   the rider, starts animation 3 and launches it along the surface angle; later it checks the tile below
   and either sets action 6, runs check_player_double_jump_collision or acts on the tile kind. */
void handle_rider_mounted_physics(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint16_t first_y = 0, second_x = 0, y_position = 0;
	uint32_t ignored = 0, left_caller = 0, object_2 = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored);
	if (OBJECT(object)->step == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_2);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			reset_rider_state_to_seven(object);
			return;
		}
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->animation = 3u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->draw_order = 0x20u;
		OBJECT(object + 0x80u)->draw_order = 0x20u;
		OBJECT(object + 0x100u)->draw_order = 0x20u;
		OBJECT(object)->contact_mask |= 0x30u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x40u;
		OBJECT(object)->angle = *p_collision_tile;
		OBJECT(object + 0x80u)->angle = *p_collision_tile;
		OBJECT(object + 0x100u)->angle = *p_collision_tile;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | mem_read16(*p_target_slot + 0x76u);
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | (uint16_t)(*p_y_distance - OBJECT(object)->speed);
		ground_distance_0_7 = *p_y_distance;
		object_2 = object;
		*p_updated_x_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_updated_x_position;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	y_position_2 = (uint16_t)tile_number;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_2);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		OBJECT(object)->action = 6u;
		clear_player_state_and_velocities(object);
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 3u)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		first_y = probe_y_0_15 & 0xFFFFu;
		second_x = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_player_double_jump_collision(x_position, first_y, second_x, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_2);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		reset_rider_state_to_seven(object);
		return;
	}
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_y_distance;
	switch ((uint8_t)probe_tile_kind_0_15)
	{
	case 5:
		reset_rider_state_to_seven(object);
		return;
	case 3:
		*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
		set_object_state_by_bit(*p_collision_tile, object);
		return;
	case 1:
		toggle_object_state_four_three(object);
		return;
	case 2:
		toggle_object_state_three_four(object);
		return;
	case 4:
		reset_player_state_for_rider(object);
		return;
	case 6:
		leave_rider_state_unchanged();
		return;
	case 0:
	case 7:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		reset_rider_state_and_velocities(object);
		return;
	case 8:
		skip_rider_physics_step();
		return;
	}
}

/* Empty stub that handle_rider_mounted_physics calls for a tile of kind eight; it does nothing in the C
   and sits directly before dispatch_rider_main_state's code, which it falls into. */
void skip_rider_physics_step(void)
{
}

/* Reads the rider's sub-state and dispatches the matching collision or state handler, saving back the
   updated position and tile number. */
void dispatch_rider_main_state(uint32_t rider, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint16_t y_position = 0;

	switch (OBJECT(rider)->step)
	{
	case 0:
		y_position = probe_y_0_15 & 0xFFFFu;
		process_rider_object_state(y_position, rider, p_x_position, &tile_number, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		break;
	case 1:
		update_rider_after_hit(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		break;
	case 2:
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		resolve_object_map_collision(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		break;
	case 3:
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		resolve_rider_landing_offset(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		break;
	case 4:
		check_rider_collision_blink_out(*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		break;
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Checks the rider's map and sprite collisions, transitions its state based on the collision result and
   object flags, and plays sound effects. */
void process_rider_object_state(uint16_t y_position, uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t ground_found = 0, ground_found_x = 0;
	uint8_t hit_state = 0, mirrored = 0, sound_byte = 0;
	uint32_t collision_y_position = 0, ignored = 0, y_position_2 = 0;

	*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	set_rider_part_priorities_from_map(*p_x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored);
	*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)*p_x_position;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &ground_found, &ground_found_x);
	probe_tile_kind_0_15 = *p_collision_tile;
	fetch_x_offset_0_7 = m68k_shift(M68K_ROXR, (uint8_t)fetch_x_offset_0_7, 1u, ground_found_x, 8);
	if ((uint8_t)(OBJECT(object)->link >> 8u) != 0u)
	{
		initialise_wave_batch_for_player(object, p_x_position, &tile_number, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		OBJECT(object)->link &= 0xFFFF00FFu;
	}
	OBJECT(object)->combat &= 0x3Fu;
	hit_state = OBJECT(object)->hit & 0xFu;
	if (hit_state == 3u)
	{
		sound_byte = 0x3Fu;
		queue_or_play_sound(sound_byte, 0u);
		OBJECT(object)->action = 0x22u;
		OBJECT(object)->step = 0u;
	}
	else if ((uint8_t)fetch_x_offset_0_7 == 0u || hit_state != 4u)
	{
		if (hit_state == 5u)
		{
			sound_byte = 0x3Fu;
			queue_or_play_sound(sound_byte, 0u);
			OBJECT(object)->action = 0x24u;
			OBJECT(object)->step = 0u;
		}
		else
		{
			OBJECT(object)->step++;
			OBJECT(object)->flags &= ~8u;
			clear_object_velocities(object);
			mirrored = 0u;
			if ((OBJECT(object)->hit & 0x80u) == 0u)
				mirrored++;
			OBJECT(object)->mirrored = mirrored;
			OBJECT(object)->sub_step = 0u;
			*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)*p_x_position;
			fetch_x_offset_0_7 = *p_updated_x_position;
			collision_y_position = y_position;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &collision_y_position, p_target_slot, &ground_found, &ground_found_x);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (ground_found)
			{
				collision_y_position = generate_random_seed(collision_y_position);
				if ((uint8_t)collision_y_position >= 0x60u)
				{
					*p_collision_tile = (*p_collision_tile & ~0xFFFFu) | (probe_tile_kind_0_15 & 0x400u);
					*p_collision_tile = (*p_collision_tile & ~0xFFFFu) | ((uint16_t)*p_collision_tile >> 8);
					probe_tile_kind_0_15 = *p_collision_tile;
					OBJECT(object)->sub_step = *p_collision_tile;
					OBJECT(object)->action_time_byte = m68k_shift(M68K_ROR, (uint16_t)(OBJECT(object)->y - 0x18u), 4u, 0u, 16);
				}
			}
			sound_byte = 0x3Fu;
			queue_or_play_sound(sound_byte, 0u);
			OBJECT(object)->animation = 0x13u;
			OBJECT(object)->animation_flags = 0u;
		}
	}
	else
	{
		sound_byte = 0x3Fu;
		queue_or_play_sound(sound_byte, 0u);
		OBJECT(object)->action = 0x23u;
		OBJECT(object)->step = 0u;
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Updates the rider's map direction; once its animation end flag is set it advances step and either
   launches the object toward its facing direction (hit kind 5) or gives it a knockback direction vector
   with the standard gravity acceleration. */
void update_rider_after_hit(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t object_2 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		if ((OBJECT(object)->hit & 0xFu) == 5u)
		{
			launch_object_toward_direction(object, p_y_distance, p_updated_x_position);
			return;
		}
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0xF0u;
		if (OBJECT(object)->mirrored != 0u)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x300u;
		ground_distance_0_7 = *p_y_distance;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = -0x40;
		object_2 = object;
		*p_updated_x_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
	}
}

/* Launches the object upward and forward: resets its sub-step counter, picks a fixed launch angle
   (reversed when mirrored), sets the standard gravity acceleration and stores the direction vector for a
   fixed launch speed. */
void launch_object_toward_direction(uint32_t object, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint8_t facing_angle = 0;
	uint16_t speed = 0;
	uint32_t object_2 = 0;

	OBJECT(object)->sub_step = 0u;
	facing_angle = 0xE0u;
	if (OBJECT(object)->mirrored != 0u)
		facing_angle = (uint8_t)(0u - facing_angle);
	speed = 0x640u;
	ground_distance_0_7 = 0x640u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	object_2 = object;
	*p_direction_vector = set_sprite_direction_vector(facing_angle, speed, object_2);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Resolves a falling object's contact with the ground: while it rises only the map collision is checked,
   while it falls a landing on a solid or platform tile adds the ground distance to its y, clears its
   velocities, advances its step, picks the landing animation and gives it a small upward bounce vector. */
void resolve_object_map_collision(uint16_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_distance, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t object_2 = 0, y_position = 0;
	uint16_t stack = 0, saved_probe_tile_kind_0 = 0;

	limit_object_fall_speed(object);
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) >= 0)
	{
		check_map_collision_direction(direction, tile_number, object, p_collision_tile, p_speed, p_distance, p_target_slot);
		return;
	}
	if (OBJECT(object)->sub_step != 0u && OBJECT(object)->action_time_byte <= (uint8_t)m68k_shift(M68K_ROR, OBJECT(object)->y, 4u, 0u, 16))
	{
		*p_distance = reset_part_priorities(*p_distance, object);
		return;
	}
	check_map_collision_direction(direction, tile_number, object, p_collision_tile, p_speed, p_distance, p_target_slot);
	if (stage_number == 4u && (int16_t)OBJECT(object)->y < 0x10)
	{
		OBJECT(object)->y = 0x10u;
		clear_object_velocities(object);
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object)->step++;
		OBJECT(object)->y_acceleration = -0x40;
		*p_collision_tile &= ~0xFFu;
		*p_speed = (*p_speed & ~0xFFFFu) | 0x240u;
		ground_distance_0_7 = *p_speed;
		object_2 = object;
		*p_distance = set_sprite_direction_vector(*p_collision_tile, *p_speed, object_2);
		return;
	}
	*p_distance = (*p_distance & ~0xFFFFu) | direction;
	fetch_x_offset_0_7 = *p_distance;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_speed, p_distance, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 != 0xBu && (uint8_t)probe_tile_kind_0_15 != 0xCu)
	{
		if ((uint8_t)probe_tile_kind_0_15 >= 8u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			return;
		}
		if ((uint8_t)probe_tile_kind_0_15 == 3u || (uint8_t)probe_tile_kind_0_15 == 6u)
		{
			OBJECT(object)->x_speed = 0;
			saved_probe_tile_kind_0 = probe_tile_kind_0_15;
			*p_speed = (*p_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			stack = *p_speed;
			*p_distance = (*p_distance & ~0xFFFFu) | direction;
			fetch_x_offset_0_7 = *p_distance;
			y_position = 0xFFE8u;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_speed, p_distance, &y_position, p_target_slot, &ground_found, &ignored);
			if (ground_found && ((uint8_t)*p_collision_tile == 3u || (uint8_t)*p_collision_tile == 6u))
			{
				*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
				probe_tile_kind_0_15 = *p_collision_tile;
				*p_speed = (int16_t)stack;
				ground_distance_0_7 = *p_speed;
				return;
			}
			*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
			probe_tile_kind_0_15 = *p_collision_tile;
			*p_speed = (int16_t)stack;
			ground_distance_0_7 = *p_speed;
		}
		else if (OBJECT(object)->sub_step != 0u && (probe_tile_kind_0_15 & 0x400u) != 0u)
		{
			return;
		}
	}
	if ((uint8_t)probe_tile_kind_0_15 != 4u)
	{
		if (OBJECT(object)->action != 0x20u)
		{
			OBJECT(object)->animation = 0x18u;
			OBJECT(object)->animation_flags = 0u;
		}
	}
	else
	{
		OBJECT(object)->animation = 0x14u;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_speed = (*p_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_speed;
	clear_object_velocities(object);
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object)->step++;
	OBJECT(object)->y_acceleration = -0x40;
	*p_collision_tile &= ~0xFFu;
	*p_speed = (*p_speed & ~0xFFFFu) | 0x240u;
	ground_distance_0_7 = *p_speed;
	object_2 = object;
	*p_distance = set_sprite_direction_vector(*p_collision_tile, *p_speed, object_2);
}

/* Checks for a map collision at the object's position and updates the facing direction bits based on the
   result. */
void check_map_collision_direction(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint16_t sprite_flags = 0;
	uint32_t map_x_position = 0;

	map_x_position = x_position;
	fetch_x_offset_0_7 = map_x_position;
	sprite_flags = 0xFFF0u;
	set_part_priorities_from_map_tile(tile_number, sprite_flags, object, p_collision_tile, p_y_distance, &map_x_position, p_target_slot);
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (map_x_position & 0xFFFFu);
}

/* Checks the map collision and clamps the rider's y; while the rider is falling and touches ground or a
   platform it adds the ground distance to its y, clears its velocities, advances step and sets
   action_time for the blink-out. */
void resolve_rider_landing_offset(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t landing_x_position = 0, y_position = 0;
	uint16_t stack = 0;

	check_map_collision_direction(x_position, tile_number, rider, p_collision_tile, p_y_distance, &landing_x_position, p_target_slot);
	limit_object_fall_speed(rider);
	if ((int8_t)(uint8_t)(OBJECT(rider)->y_speed >> 8u) < 0)
	{
		if (stage_number != 4u || (int16_t)OBJECT(rider)->y >= 0x10)
		{
			landing_x_position = x_position;
			fetch_x_offset_0_7 = landing_x_position;
			y_position = palettes_00fff0_ADDRESS;
			check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &landing_x_position, &y_position, p_target_slot, &ground_found, &ignored);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (ground_found)
			{
				if ((uint8_t)probe_tile_kind_0_15 == 0xBu || (uint8_t)probe_tile_kind_0_15 == 0xCu)
				{
					*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(rider)->y += *p_y_distance;
					clear_object_velocities(rider);
					OBJECT(rider)->animation_flags &= ~4u;
					OBJECT(rider + 0x80u)->animation_flags &= ~4u;
					OBJECT(rider)->step++;
					OBJECT(rider)->action_time = 0x3Fu;
				}
				else if ((uint8_t)probe_tile_kind_0_15 < 8u && (uint8_t)probe_tile_kind_0_15 != 5u)
				{
					if ((uint8_t)probe_tile_kind_0_15 == 3u || (uint8_t)probe_tile_kind_0_15 == 6u)
					{
						*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						stack = *p_y_distance;
						landing_x_position = x_position;
						fetch_x_offset_0_7 = landing_x_position;
						y_position = 0xFFE8u;
						check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &landing_x_position, &y_position, p_target_slot, &ground_found, &ignored);
						probe_tile_kind_0_15 = *p_collision_tile;
						if (ground_found == 0u || ((uint8_t)probe_tile_kind_0_15 != 3u && (uint8_t)probe_tile_kind_0_15 != 6u))
						{
							*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
							ground_distance_0_7 = *p_y_distance;
							*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
							OBJECT(rider)->y += *p_y_distance;
							clear_object_velocities(rider);
							OBJECT(rider)->animation_flags &= ~4u;
							OBJECT(rider + 0x80u)->animation_flags &= ~4u;
							OBJECT(rider)->step++;
							OBJECT(rider)->action_time = 0x3Fu;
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
						OBJECT(rider)->y += *p_y_distance;
						clear_object_velocities(rider);
						OBJECT(rider)->animation_flags &= ~4u;
						OBJECT(rider + 0x80u)->animation_flags &= ~4u;
						OBJECT(rider)->step++;
						OBJECT(rider)->action_time = 0x3Fu;
					}
				}
			}
		}
		else
		{
			OBJECT(rider)->y = 0x10u;
			clear_object_velocities(rider);
			OBJECT(rider)->animation_flags &= ~4u;
			OBJECT(rider + 0x80u)->animation_flags &= ~4u;
			OBJECT(rider)->step++;
			OBJECT(rider)->action_time = 0x3Fu;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (landing_x_position & 0xFFFFu);
}

/* Checks the rider's map collision, then runs blink_out_rider to flicker the rider by its action_time
   and remove it when the countdown ends. */
void check_rider_collision_blink_out(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ignored = 0, ignored_2 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	check_map_collision_direction(x_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	*p_updated_x_position = fetch_x_offset_16_31 & ~0xFFFFu;
	blink_out_rider(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Applies the collision offset, then flickers the rider (and its second part) by toggling the hidden
   flag from a bit mask indexed by action_time, counts action_time down and clears the object's flags and
   sprite fields when it runs out. */
void blink_out_rider(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t x_position_result = *p_x_position_result;
	uint8_t visibility_bit_index = 0;
	uint16_t y_position = 0;
	uint16_t action_time = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &x_position_result, p_target_slot);
	x_position_result = LINKED(x_position_result, OBJECT(object)->action_time);
	visibility_bit_index = (uint16_t)x_position_result;
	x_position_result = LINKED(x_position_result, (uint16_t)x_position_result >> 4);
	x_position_result = LINKED(x_position_result, (uint16_t)(x_position_result << 1));
	x_position_result = LINKED(x_position_result, bit_masks_01e57a[(uint16_t)x_position_result / 2u]);
	if ((x_position_result & shl32(1u, (int)(visibility_bit_index & 0xFu))) != 0u)
	{
		OBJECT(object)->flags |= 0x80u;
		if (OBJECT(object)->parts != 1u)
			OBJECT(object + 0x80u)->flags |= 0x80u;
	}
	else
	{
		OBJECT(object)->flags &= 0x7Fu;
		if (OBJECT(object)->parts != 1u)
			OBJECT(object + 0x80u)->flags &= 0x7Fu;
	}
	action_time = OBJECT(object)->action_time;
	OBJECT(object)->action_time = action_time - 1u;
	if (action_time == 0u)
	{
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
		OBJECT(object)->sprite_control = 0u;
		OBJECT(object)->draw_order = 0u;
		OBJECT(object)->frame_extra = 0u;
	}
	fetch_x_offset_0_7 = x_position_result;
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (x_position_result & 0xFFFFu);
}

/* Dispatches a hit-reaction handler by the rider's step: facing hit, landing, fall sound, animation
   offset or blink-out. */
void dispatch_rider_hit_type_a(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch (OBJECT(rider)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		resolve_rider_hit_with_facing(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		resolve_hit_landing(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		trigger_rider_fall_sound(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 3:
		update_rider_animations_apply_offset(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 4:
		update_rider_animations_blink_out(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Updates the rider's map direction, clears the flag bit 8 and pushes a wave command, then checks the
   sprite collision: on a hit it applies the hit offset, advances step (by two unless the tile kind is
   eleven), adds the ground distance to y and clears velocities; with no hit it advances step and sets
   the gravity acceleration. */
void resolve_rider_hit_with_facing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	OBJECT(rider)->flags &= ~8u;
	queue_score_for_hit(0u, rider);
	updated_x_position = x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found)
	{
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position(*p_collision_tile, rider, *p_target_slot);
		if ((uint8_t)probe_tile_kind_0_15 != 0xBu)
			OBJECT(rider)->step += 2u;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->y += *p_y_distance;
		clear_object_velocities(rider);
	}
	else
	{
		OBJECT(rider)->step++;
		OBJECT(rider)->y_acceleration = -0x40;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the rider's map direction and clamps its y; while the rider is falling and a sprite collision
   is found it adds the ground distance to y, clears its velocities and advances step. */
void resolve_hit_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t updated_x_position = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	limit_object_fall_speed(rider);
	if (OBJECT(rider)->y_speed < 0)
	{
		updated_x_position = x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found)
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(rider)->y += *p_y_distance;
			clear_object_velocities(rider);
			OBJECT(rider)->step++;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the rider's map animations, switches it to its fall animation, advances step, plays the fall
   sound, then checks the collision and applies the hit offset. */
void trigger_rider_fall_sound(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint8_t sound_byte = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	OBJECT(rider)->animation = 0x15u;
	OBJECT(rider)->animation_flags = 0u;
	OBJECT(rider)->step++;
	sound_byte = 0x20u;
	queue_or_play_sound(sound_byte, 0u);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_collision_apply_offset(x_position, y_position, tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Updates the rider's map animations; once the animation end flag is set it advances step and sets
   action_time for the blink-out, then applies the collision offset. */
void update_rider_animations_apply_offset(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_flags, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->action_time = 0x3Fu;
	}
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_result_flags, p_target_slot);
}

/* Updates the rider's map animations, then runs blink_out_rider to flicker the rider by its action_time
   and remove it when the countdown ends. */
void update_rider_animations_blink_out(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_flags, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	*p_result_flags = fetch_x_offset_16_31 & ~0xFFFFu;
	blink_out_rider(x_position, tile_number, object, p_collision_tile, p_y_distance, p_result_flags, p_target_slot);
}

/* Like the sprite-hit dispatch but routes sub-state two to the animation set-state handler instead of
   the fall-sound handler. */
void dispatch_rider_hit_type_b(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch (OBJECT(rider)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		resolve_rider_hit_with_facing(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		resolve_hit_landing(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 3:
		update_rider_animations_apply_offset(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 4:
		update_rider_animations_blink_out(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		update_rider_animations_set_state(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Updates the rider's map animations, switches it to its next animation, advances step and sets the
   draw_order of its three sprite parts to 2. */
void update_rider_animations_set_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_flags, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_result_flags, &ignored, p_target_slot);
	OBJECT(object)->animation = 0x16u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	OBJECT(object)->draw_order = 2u;
	OBJECT(object + 0x80u)->draw_order = 2u;
	OBJECT(object + 0x100u)->draw_order = 2u;
}

/* Dispatches by the rider's step to knockback after a shot, direction launch, map collision, landing
   offset or blink-out collision. */
void dispatch_rider_shot_hit_types(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch (OBJECT(rider)->step)
	{
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		resolve_object_map_collision(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 3:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		resolve_rider_landing_offset(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 4:
		check_rider_collision_blink_out(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		apply_rider_shot_knockback(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		update_rider_direction_launch_object(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Starts the knockback after a shot hit: advances step, pushes a wave command, clears the velocities,
   sets mirrored from the hit direction bit and resets the sub-step counter; when a sprite collision is
   found and a random roll is high enough it records a bounce limit from the tile kind and y; then starts
   the knockback animation. */
void apply_rider_shot_knockback(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_hit_y, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint8_t mirrored = 0;
	uint32_t collision_y_probe = 0, hit_y = 0;

	OBJECT(enemy)->step++;
	OBJECT(enemy)->flags &= ~8u;
	queue_score_for_hit(0u, enemy);
	clear_object_velocities(enemy);
	mirrored = 0u;
	if ((OBJECT(enemy)->hit & 0x80u) == 0u)
		mirrored++;
	OBJECT(enemy)->mirrored = mirrored;
	OBJECT(enemy)->sub_step = 0u;
	hit_y = x_position;
	fetch_x_offset_0_7 = hit_y;
	collision_y_probe = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &hit_y, &collision_y_probe, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found)
	{
		collision_y_probe = generate_random_seed(collision_y_probe);
		if ((uint8_t)collision_y_probe >= 0x60u)
		{
			*p_collision_tile = (*p_collision_tile & ~0xFFFFu) | (probe_tile_kind_0_15 & 0x400u);
			*p_collision_tile = (*p_collision_tile & ~0xFFFFu) | ((uint16_t)*p_collision_tile >> 8);
			probe_tile_kind_0_15 = *p_collision_tile;
			OBJECT(enemy)->sub_step = *p_collision_tile;
			OBJECT(enemy)->action_time_byte = m68k_shift(M68K_ROR, (uint16_t)(OBJECT(enemy)->y - 0x18u), 4u, 0u, 16);
		}
	}
	OBJECT(enemy)->animation = 0x17u;
	OBJECT(enemy)->animation_flags = 0u;
	*p_hit_y = (*p_hit_y & 0xFFFF0000u) | (hit_y & 0xFFFFu);
}

/* Updates the rider's map direction; once its animation end flag is set it advances step and launches
   the object toward its facing direction. */
void update_rider_direction_launch_object(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_flags, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_result_flags, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		launch_object_toward_direction(object, p_y_distance, p_result_flags);
	}
}

/* Checks the collision at the rider's position and runs the action that depends on the object's action,
   returning the updated x position. */
void rider_collision_apply_state(uint8_t tile_number, uint32_t speed, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_target_slot)
{
	check_collision_apply_state(tile_number, speed, object, p_collision_tile, p_y_distance, p_target_slot, p_output_target_slot);
}

/* Dispatches to dismount landing, projectile launch, object landing, platform landing, or direction map
   check based on the rider's state byte shifted left by two. */
void rider_multi_state_dispatch(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch (OBJECT(rider)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		rider_dismount_landing(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		rider_state_projectile_launch(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		check_object_landing_collision(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 3:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		check_rider_negative_y_landing(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 4:
		check_object_collision_blink_out(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Updates the rider's map direction and checks the sprite collision; when the hit kind is 3 it switches
   the rider to its dismount action, otherwise it advances step, sets mirrored from the hit direction
   bit, may record a bounce limit, plays the hit sound and starts the fall animation. */
void rider_dismount_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_target_slot)
{
	uint32_t ground_found = 0, ground_found_x = 0;
	uint8_t mirrored = 0, sound_byte = 0;
	uint32_t collision_y_probe = 0, ignored = 0, ignored_2 = 0, target_slot = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	target_slot = x_position;
	fetch_x_offset_0_7 = target_slot;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &target_slot, &y_position_2, p_output_target_slot, &ground_found, &ground_found_x);
	probe_tile_kind_0_15 = *p_collision_tile;
	fetch_x_offset_0_7 = m68k_shift(M68K_ROXR, (uint8_t)fetch_x_offset_0_7, 1u, ground_found_x, 8);
	OBJECT(object)->combat &= 0x3Fu;
	if ((OBJECT(object)->hit & 0xFu) == 3u)
	{
		OBJECT(object)->action = 0x22u;
		OBJECT(object)->step = 0u;
	}
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->flags &= ~8u;
		clear_object_velocities(object);
		mirrored = 0u;
		if ((OBJECT(object)->hit & 0x80u) == 0u)
			mirrored++;
		OBJECT(object)->mirrored = mirrored;
		OBJECT(object)->sub_step = 0u;
		target_slot = x_position;
		fetch_x_offset_0_7 = target_slot;
		collision_y_probe = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &target_slot, &collision_y_probe, p_output_target_slot, &ground_found, &ground_found_x);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found)
		{
			collision_y_probe = generate_random_seed(collision_y_probe);
			if ((uint8_t)collision_y_probe >= 0x60u)
			{
				*p_collision_tile = (*p_collision_tile & ~0xFFFFu) | (probe_tile_kind_0_15 & 0x400u);
				*p_collision_tile = (*p_collision_tile & ~0xFFFFu) | ((uint16_t)*p_collision_tile >> 8);
				probe_tile_kind_0_15 = *p_collision_tile;
				OBJECT(object)->sub_step = *p_collision_tile;
				OBJECT(object)->action_time_byte = m68k_shift(M68K_ROR, (uint16_t)(OBJECT(object)->y - 0x18u), 4u, 0u, 16);
			}
		}
		sound_byte = 0x3Fu;
		queue_or_play_sound(sound_byte, 0u);
		OBJECT(object)->animation = 0x13u;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (target_slot & 0xFFFFu);
}

/* Unused: Puts the object in the action that process_rider_object_state selects for hit kind 4 and
   resets its step to zero. */
void rider_set_action_35_reset_step(uint32_t object)
{
	OBJECT(object)->action = 0x23u;
	OBJECT(object)->step = 0u;
}

/* Unused: Puts the object in the action that process_rider_object_state selects for hit kind 5 and
   resets its step to zero. */
void rider_set_action_36_reset_step(uint32_t object)
{
	OBJECT(object)->action = 0x24u;
	OBJECT(object)->step = 0u;
}

/* Updates the rider's map direction; once its animation end flag is set it advances step and launches
   the object by its mirrored flag: the fast launch after pushing a wave command when the hit kind is 5,
   otherwise a slower knockback. */
void rider_state_projectile_launch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_speed, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) == 0u)
	{
		return;
	}
	OBJECT(object)->step++;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	if ((OBJECT(object)->hit & 0xFu) == 5u)
	{
		queue_score_for_hit(0u, object);
		OBJECT(object)->sub_step = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0xE0u;
		if (OBJECT(object)->mirrored != 0u)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x640u;
		ground_distance_0_7 = *p_y_distance;
		*p_speed = set_object_direction_vector(*p_collision_tile, *p_y_distance, object);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0xF0u;
	if (OBJECT(object)->mirrored != 0u)
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x300u;
	ground_distance_0_7 = *p_y_distance;
	*p_speed = set_object_direction_vector(*p_collision_tile, *p_y_distance, object);
}

/* Sets the object's x acceleration to zero and its y acceleration to the standard gravity value, then
   sets its direction vector from the given angle and speed with set_sprite_direction_vector. */
uint32_t set_object_direction_vector(uint8_t direction, uint16_t speed, uint32_t object)
{
	uint32_t object_2 = 0;

	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	object_2 = object;
	return set_sprite_direction_vector(direction, speed, object_2);
}

/* Resolves a falling object's contact with the ground: while it rises only the map facing direction is
   updated, while it falls a landing on a solid or platform tile adds the ground distance to its y,
   clears its velocities, advances its step, picks the landing animation and gives it a small upward
   bounce vector. */
void check_object_landing_collision(uint16_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_collision_speed, uint32_t *p_facing_direction, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t object_2 = 0, y_position = 0;
	uint16_t stack = 0, saved_probe_tile_kind_0 = 0;

	limit_object_fall_speed(object);
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) >= 0)
	{
		update_map_facing_direction(direction, tile_number, object, p_collision_tile, p_collision_speed, p_facing_direction, p_target_slot);
		return;
	}
	if (OBJECT(object)->sub_step != 0u && OBJECT(object)->action_time_byte <= (uint8_t)m68k_shift(M68K_ROR, OBJECT(object)->y, 4u, 0u, 16))
	{
		*p_facing_direction = reset_part_priorities(*p_facing_direction, object);
		return;
	}
	update_map_facing_direction(direction, tile_number, object, p_collision_tile, p_collision_speed, p_facing_direction, p_target_slot);
	if (stage_number == 4u && (int16_t)OBJECT(object)->y < 0x10)
	{
		OBJECT(object)->y = 0x10u;
		clear_object_velocities(object);
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object)->step++;
		OBJECT(object)->y_acceleration = -0x40;
		*p_collision_tile &= ~0xFFu;
		*p_collision_speed = (*p_collision_speed & ~0xFFFFu) | 0x240u;
		ground_distance_0_7 = *p_collision_speed;
		object_2 = object;
		*p_facing_direction = set_sprite_direction_vector(*p_collision_tile, *p_collision_speed, object_2);
		return;
	}
	*p_facing_direction = (*p_facing_direction & ~0xFFFFu) | direction;
	fetch_x_offset_0_7 = *p_facing_direction;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_speed, p_facing_direction, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 != 0xBu && (uint8_t)probe_tile_kind_0_15 != 0xCu)
	{
		if ((uint8_t)probe_tile_kind_0_15 >= 8u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			return;
		}
		if ((uint8_t)probe_tile_kind_0_15 == 3u || (uint8_t)probe_tile_kind_0_15 == 6u)
		{
			OBJECT(object)->x_speed = 0;
			saved_probe_tile_kind_0 = probe_tile_kind_0_15;
			*p_collision_speed = (*p_collision_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			stack = *p_collision_speed;
			*p_facing_direction = (*p_facing_direction & ~0xFFFFu) | direction;
			fetch_x_offset_0_7 = *p_facing_direction;
			y_position = 0xFFE8u;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_speed, p_facing_direction, &y_position, p_target_slot, &ground_found, &ignored);
			if (ground_found && ((uint8_t)*p_collision_tile == 3u || (uint8_t)*p_collision_tile == 6u))
			{
				*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
				probe_tile_kind_0_15 = *p_collision_tile;
				*p_collision_speed = (int16_t)stack;
				ground_distance_0_7 = *p_collision_speed;
				return;
			}
			*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
			probe_tile_kind_0_15 = *p_collision_tile;
			*p_collision_speed = (int16_t)stack;
			ground_distance_0_7 = *p_collision_speed;
		}
		else if (OBJECT(object)->sub_step != 0u && (probe_tile_kind_0_15 & 0x400u) != 0u)
		{
			return;
		}
	}
	if ((uint8_t)probe_tile_kind_0_15 != 4u)
	{
		if (OBJECT(object)->action != 0x20u)
		{
			OBJECT(object)->animation = 0x18u;
			OBJECT(object)->animation_flags = 0u;
		}
	}
	else
	{
		OBJECT(object)->animation = 0x14u;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_collision_speed = (*p_collision_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_collision_speed;
	clear_object_velocities(object);
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object)->step++;
	OBJECT(object)->y_acceleration = -0x40;
	*p_collision_tile &= ~0xFFu;
	*p_collision_speed = (*p_collision_speed & ~0xFFFFu) | 0x240u;
	ground_distance_0_7 = *p_collision_speed;
	object_2 = object;
	*p_facing_direction = set_sprite_direction_vector(*p_collision_tile, *p_collision_speed, object_2);
}

/* Checks the map collision at the object's position and updates the facing direction bits of the
   object's sprite group members. */
void update_map_facing_direction(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x, uint32_t *p_target_slot)
{
	uint16_t sprite_flags = 0;
	uint32_t map_x_position = 0;

	map_x_position = x_position;
	fetch_x_offset_0_7 = map_x_position;
	sprite_flags = 0xFFF0u;
	set_part_priorities_from_map_tile(tile_number, sprite_flags, object, p_collision_tile, p_y_distance, &map_x_position, p_target_slot);
	*p_updated_x = (*p_updated_x & 0xFFFF0000u) | (map_x_position & 0xFFFFu);
}

/* Checks the map facing direction; while the rider is falling and touches ground or a platform it adds
   the ground distance to its y, clears its velocities, advances step and sets action_time for the
   blink-out. */
void check_rider_negative_y_landing(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t collision_probe_x = 0, y_position = 0;
	uint16_t stack = 0;

	update_map_facing_direction(x_position, tile_number, object, p_collision_tile, p_y_distance, &collision_probe_x, p_target_slot);
	limit_object_fall_speed(object);
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) < 0)
	{
		if (stage_number != 4u || (int16_t)OBJECT(object)->y >= 0x10)
		{
			collision_probe_x = x_position;
			fetch_x_offset_0_7 = collision_probe_x;
			y_position = palettes_00fff0_ADDRESS;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_probe_x, &y_position, p_target_slot, &ground_found, &ignored);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (ground_found)
			{
				if ((uint8_t)probe_tile_kind_0_15 == 0xBu || (uint8_t)probe_tile_kind_0_15 == 0xCu)
				{
					*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(object)->y += *p_y_distance;
					clear_object_velocities(object);
					OBJECT(object)->animation_flags &= ~4u;
					OBJECT(object + 0x80u)->animation_flags &= ~4u;
					OBJECT(object)->step++;
					OBJECT(object)->action_time = 0x3Fu;
				}
				else if ((uint8_t)probe_tile_kind_0_15 < 8u && (uint8_t)probe_tile_kind_0_15 != 5u)
				{
					if ((uint8_t)probe_tile_kind_0_15 == 3u || (uint8_t)probe_tile_kind_0_15 == 6u)
					{
						*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						stack = *p_y_distance;
						collision_probe_x = x_position;
						fetch_x_offset_0_7 = collision_probe_x;
						y_position = 0xFFE8u;
						check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_probe_x, &y_position, p_target_slot, &ground_found, &ignored);
						probe_tile_kind_0_15 = *p_collision_tile;
						if (ground_found == 0u || ((uint8_t)probe_tile_kind_0_15 != 3u && (uint8_t)probe_tile_kind_0_15 != 6u))
						{
							*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
							ground_distance_0_7 = *p_y_distance;
							*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
							OBJECT(object)->y += *p_y_distance;
							clear_object_velocities(object);
							OBJECT(object)->animation_flags &= ~4u;
							OBJECT(object + 0x80u)->animation_flags &= ~4u;
							OBJECT(object)->step++;
							OBJECT(object)->action_time = 0x3Fu;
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
						OBJECT(object)->y += *p_y_distance;
						clear_object_velocities(object);
						OBJECT(object)->animation_flags &= ~4u;
						OBJECT(object + 0x80u)->animation_flags &= ~4u;
						OBJECT(object)->step++;
						OBJECT(object)->action_time = 0x3Fu;
					}
				}
			}
		}
		else
		{
			OBJECT(object)->y = 0x10u;
			clear_object_velocities(object);
			OBJECT(object)->animation_flags &= ~4u;
			OBJECT(object + 0x80u)->animation_flags &= ~4u;
			OBJECT(object)->step++;
			OBJECT(object)->action_time = 0x3Fu;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (collision_probe_x & 0xFFFFu);
}

/* Updates the map facing direction, then runs blink_out_object to flicker the object by its action_time
   and clear it when the countdown ends. */
void check_object_collision_blink_out(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ignored = 0, ignored_2 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	update_map_facing_direction(x_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	*p_updated_x_position = fetch_x_offset_16_31 & ~0xFFFFu;
	blink_out_object(x_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Applies the collision offset, then flickers the object and its next part by toggling the hidden flag
   from a bit mask indexed by action_time, counts action_time down and clears the object's flags and
   sprite fields when it runs out. */
void blink_out_object(uint16_t x_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x, uint32_t *p_target_slot)
{
	uint32_t updated_x = *p_updated_x;
	uint8_t visibility_bit_index = 0;
	uint16_t y_position = 0;
	uint16_t action_time = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_collision_apply_offset(x_position, y_position, tile_number, object, sr_system, p_collision_tile, p_y_distance, &updated_x, p_target_slot);
	updated_x = LINKED(updated_x, OBJECT(object)->action_time);
	visibility_bit_index = (uint16_t)updated_x;
	updated_x = LINKED(updated_x, (uint16_t)updated_x >> 4);
	updated_x = LINKED(updated_x, (uint16_t)(updated_x << 1));
	updated_x = LINKED(updated_x, blink_visibility_mask[(uint16_t)updated_x / 2u]);
	if ((updated_x & shl32(1u, (int)(visibility_bit_index & 0xFu))) != 0u)
	{
		OBJECT(object)->flags |= 0x80u;
		OBJECT(object + 0x80u)->flags |= 0x80u;
	}
	else
	{
		OBJECT(object)->flags &= 0x7Fu;
		OBJECT(object + 0x80u)->flags &= 0x7Fu;
	}
	action_time = OBJECT(object)->action_time;
	OBJECT(object)->action_time = action_time - 1u;
	if (action_time == 0u)
	{
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
		OBJECT(object)->sprite_control = 0u;
		OBJECT(object)->draw_order = 0u;
		OBJECT(object)->frame_extra = 0u;
	}
	fetch_x_offset_0_7 = updated_x;
	*p_updated_x = (*p_updated_x & 0xFFFF0000u) | (updated_x & 0xFFFFu);
}

/* Dispatches a rider's collision routine by its step: wave sprite check, check below the platform,
   landing with sound, animation offset or blink-out. */
void dispatch_rider_collision_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch (OBJECT(object)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_rider_sprite_for_wave(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_rider_below_platform(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		check_rider_landing_with_sound(x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 3:
		rider_map_anim_collision_offset(x_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 4:
		rider_map_anim_blink_out(x_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Updates the rider's map direction, clears the flag bit 8 and pushes a wave command, then checks the
   sprite collision: on a hit it applies the hit offset, advances step (by two unless the tile kind is
   eleven), adds the ground distance to y and clears velocities; with no hit it advances step and sets
   the gravity acceleration. */
void check_rider_sprite_for_wave(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	OBJECT(object)->flags &= ~8u;
	queue_score_for_hit(0u, object);
	updated_x_position = x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, sr_system, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found)
	{
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position(*p_collision_tile, object, *p_target_slot);
		if ((uint8_t)probe_tile_kind_0_15 != 0xBu)
			OBJECT(object)->step += 2u;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		clear_object_velocities(object);
	}
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y_acceleration = -0x40;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the rider's map direction and clamps its y; while the rider is falling and a sprite collision
   is found it adds the ground distance to y, clears its velocities and advances step. */
void check_rider_below_platform(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t updated_x_position = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	limit_object_fall_speed(object);
	if (OBJECT(object)->y_speed < 0)
	{
		updated_x_position = x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, sr_system, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found)
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_y_distance;
			clear_object_velocities(object);
			OBJECT(object)->step++;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the rider's map animations, switches it to its fall animation, advances step, plays the fall
   sound, then checks the collision and applies the hit offset. */
void check_rider_landing_with_sound(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint8_t sound_byte = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	OBJECT(object)->animation = 0x15u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	sound_byte = 0x20u;
	queue_or_play_sound(sound_byte, 0u);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Updates the rider's map animations; once the animation end flag is set it advances step and sets
   action_time for the blink-out, then applies the collision offset. */
void rider_map_anim_collision_offset(uint16_t x_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->action_time = 0x3Fu;
	}
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_collision_apply_offset(x_position, y_position, tile_number, object, sr_system, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Updates the rider's map animations, then runs blink_out_object to flicker the rider by its action_time
   and clear it when the countdown ends. */
void rider_map_anim_blink_out(uint16_t x_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	*p_updated_x_position = fetch_x_offset_16_31 & ~0xFFFFu;
	blink_out_object(x_position, tile_number, object, sr_system, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Unused: Dispatches rider collision logic by its step: wave sprite check, check below the platform,
   animation offset, blink-out or animation reset. */
void rider_collision_dispatch_by_step(uint16_t x_position, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t object, uint8_t sr_system)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	switch (OBJECT(object)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_rider_sprite_for_wave(x_position, y_position, tile_number, object, sr_system, &collision_tile, &y_distance, &ignored, &ignored_2);
		return;
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_rider_below_platform(x_position, y_position, tile_number, object, sr_system, &collision_tile, &y_distance, &ignored, &ignored_2);
		return;
	case 3:
		rider_map_anim_collision_offset(x_position, tile_number, object, sr_system, &collision_tile, &y_distance, &ignored, &ignored_2);
		return;
	case 4:
		rider_map_anim_blink_out(x_position, tile_number, object, sr_system, &collision_tile, &y_distance, &ignored, &ignored_2);
		return;
	case 2:
		rider_map_anim_reset_state(x_position, tile_number, collision_tile, y_distance, object);
		return;
	}
}

/* Updates the rider's map animations, switches it to its next animation, advances step and sets the
   draw_order of its three sprite parts to 2. */
void rider_map_anim_reset_state(uint16_t x_position, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t object)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, &collision_tile, &y_distance, &ignored, &ignored_2, &ignored_3);
	OBJECT(object)->animation = 0x16u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	OBJECT(object)->draw_order = 2u;
	OBJECT(object + 0x80u)->draw_order = 2u;
	OBJECT(object + 0x100u)->draw_order = 2u;
}

/* Dispatches rider landing logic by its step: landing collision, falling landing, blink-out collision,
   knockback after a hit or direction launch. */
void dispatch_rider_landing_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_collision_speed, uint32_t *p_facing_direction, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch (OBJECT(object)->step)
	{
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		check_object_landing_collision(x_position, tile_number, object, p_collision_tile, p_collision_speed, p_facing_direction, p_target_slot);
		return;
	case 3:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		check_rider_negative_y_landing(x_position, tile_number, object, p_collision_tile, p_collision_speed, p_facing_direction, p_target_slot);
		return;
	case 4:
		check_object_collision_blink_out(x_position, tile_number, object, p_collision_tile, p_collision_speed, p_facing_direction, p_target_slot);
		return;
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		start_rider_hit_knockback(x_position, y_position, tile_number, object, p_collision_tile, p_collision_speed, p_facing_direction, p_target_slot);
		return;
	case 1:
		rider_map_direction_launch(x_position, tile_number, object, p_collision_tile, p_collision_speed, p_facing_direction, p_target_slot);
		return;
	}
}

/* Starts the knockback after a hit: advances step, clears the velocities, pushes a wave command, sets
   mirrored from the hit direction bit and resets the sub-step counter; when a sprite collision is found
   and a random roll is high enough it records a bounce limit from the tile kind and y; then starts the
   knockback animation. */
void start_rider_hit_knockback(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_output_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint8_t mirrored = 0;
	uint32_t collision_probe_y = 0, output_y_position = 0;

	OBJECT(object)->step++;
	OBJECT(object)->flags &= ~8u;
	OBJECT(object)->mirrored = 0u;
	clear_object_velocities(object);
	queue_score_for_hit(0u, object);
	mirrored = 0u;
	if ((OBJECT(object)->hit & 0x80u) == 0u)
		mirrored ^= 1u;
	OBJECT(object)->mirrored = mirrored;
	OBJECT(object)->sub_step = 0u;
	output_y_position = x_position;
	fetch_x_offset_0_7 = output_y_position;
	collision_probe_y = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &output_y_position, &collision_probe_y, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found)
	{
		collision_probe_y = generate_random_seed(collision_probe_y);
		if ((uint8_t)collision_probe_y >= 0x60u)
		{
			*p_collision_tile = (*p_collision_tile & ~0xFFFFu) | (probe_tile_kind_0_15 & 0x400u);
			*p_collision_tile = (*p_collision_tile & ~0xFFFFu) | ((uint16_t)*p_collision_tile >> 8);
			probe_tile_kind_0_15 = *p_collision_tile;
			OBJECT(object)->sub_step = *p_collision_tile;
			OBJECT(object)->action_time_byte = m68k_shift(M68K_ROR, (uint16_t)(OBJECT(object)->y - 0x18u), 4u, 0u, 16);
		}
	}
	OBJECT(object)->animation = 0x17u;
	OBJECT(object)->animation_flags = 0u;
	*p_output_y_position = (*p_output_y_position & 0xFFFF0000u) | (output_y_position & 0xFFFFu);
}

/* Updates the rider's map direction; once its animation end flag is set it advances step, pushes a wave
   command and launches the object with the fast launch vector (reversed when mirrored). */
void rider_map_direction_launch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		queue_score_for_hit(0u, object);
		OBJECT(object)->sub_step = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0xE0u;
		if (OBJECT(object)->mirrored != 0u)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x640u;
		ground_distance_0_7 = *p_y_distance;
		*p_updated_x_position = set_object_direction_vector(*p_collision_tile, *p_y_distance, object);
	}
}

/* Selects a child script table by the object's mirrored flag, then calls initialise_wave_batch to spawn
   the next batch of enemies with their speeds and positions. */
void initialise_wave_enemies(uint32_t wave_data, uint32_t *p_entity_count, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_out)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	table_address = child_script_0205b6_ADDRESS;
	if (OBJECT(wave_data)->mirrored != 0u)
		table_address = wave_enemies_child_type_minus_64_mirrored_ADDRESS;
	initialise_wave_batch(wave_data, table_address, &ignored, p_y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data_out);
	*p_entity_count = probe_x_0_7 & 0xFFu;
}

/* Runs the type B group part handler by loading a box table and a code table, then calling the shared
   dispatch routine. */
void run_group_part_type_b_handler(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_slot)
{
	uint32_t position_data = 0;

	position_data = group_part_type_b_probe_offsets_ADDRESS;
	*p_output_slot = code_table_0205e0_ADDRESS;
	run_rider_state_logic(object, position_data, p_x_position, p_y_position, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
}

/* Updates the rider's map animations then checks for a sprite collision and sets the object's state
   based on the collision direction. */
void rider_map_anim_sprite_collision(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_4 = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, updated_x_position = 0, y_position_2 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	updated_x_position = x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_4);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		set_state_four_clear(object);
	else
	{
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 3:
			stop_object_and_set_state(object);
			break;
		case 1:
			set_object_state_by_facing(object);
			break;
		case 2:
			set_state_from_facing(object);
			break;
		case 5:
			set_state_four_clear(object);
			break;
		case 0:
		case 4:
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_state_one_clear(object);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Sets the object's state byte to four and clears all its velocities. */
void stop_object_and_set_state(uint32_t object)
{
	OBJECT(object)->action = 4u;
	clear_player_state_and_velocities(object);
}

/* Sets the object's state to three or two depending on whether its facing byte is negative, then clears
   its velocities. */
void set_object_state_by_facing(uint32_t object)
{
	if ((int8_t)OBJECT(object)->angle < 0)
	{
		OBJECT(object)->action = 3u;
		clear_player_state_and_velocities(object);
		return;
	}
	OBJECT(object)->action = 2u;
	clear_player_state_and_velocities(object);
}

/* Sets the player's state byte to 2 or 3 depending on the sign of the facing byte, then clears
   velocities. */
void set_state_from_facing(uint32_t player)
{
	if ((int8_t)OBJECT(player)->angle < 0)
	{
		OBJECT(player)->action = 2u;
		clear_player_state_and_velocities(player);
		return;
	}
	OBJECT(player)->action = 3u;
	clear_player_state_and_velocities(player);
}

/* Sets the player's state byte to 4 and clears all velocities. */
void set_state_four_clear(uint32_t player)
{
	OBJECT(player)->action = 4u;
	clear_player_state_and_velocities(player);
}

/* Sets the player's state byte to 1 and clears all velocities. */
void set_state_one_clear(uint32_t player)
{
	OBJECT(player)->action = 1u;
	clear_player_state_and_velocities(player);
}

/* Checks map and sprite collisions for a rider, stopping it when no platform is found or mounting it
   when one is. */
void check_rider_mounted_platform(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, object = 0, y_position_2 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, &ignored_2);
	if (OBJECT(rider)->step == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
		{
			set_state_four_clear(rider);
			return;
		}
		OBJECT(rider)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->y += *p_y_distance;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | OBJECT(rider)->angle;
		object = rider;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | OBJECT(object)->speed;
		ground_distance_0_7 = *p_y_distance;
		*p_updated_x_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object);
		return;
	}
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		set_state_four_clear(rider);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
	apply_offset_to_position(*p_collision_tile, rider, *p_target_slot);
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(rider)->y += *p_y_distance;
	switch ((uint8_t)probe_tile_kind_0_15)
	{
	case 3:
		stop_object_and_set_state(rider);
		return;
	case 1:
		set_object_state_by_facing(rider);
		return;
	case 2:
		set_state_from_facing(rider);
		return;
	case 5:
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		subtract_object_y_offset(*p_y_distance, rider);
		return;
	case 0:
	case 4:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		skip_platform_collision_step();
		return;
	}
}

/* Subtracts the given amount from the object's y, undoing the ground offset the platform collision
   handlers just added. */
void subtract_object_y_offset(uint16_t amount, uint32_t object)
{
	OBJECT(object)->y -= amount;
	skip_platform_collision_step();
}

/* Does nothing: it is the shared return point of the rider platform collision handlers. */
void skip_platform_collision_step(void)
{
}

/* Moves a rider along a platform: on its first step it snaps the rider to the ground it touches,
   advances step and sets a direction vector from the object's speed and angle (reversed when the angle
   is negative); on later steps it keeps the collision check and sets the action by tile kind (stop,
   ground, or a facing-dependent action). */
void check_rider_platform_collision_alt(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, object = 0, y_position_2 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, &ignored_2);
	if (OBJECT(rider)->step == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			set_state_four_clear(rider);
			return;
		}
		OBJECT(rider)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->y += *p_y_distance;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x20u;
		if ((int8_t)OBJECT(rider)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		object = rider;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | OBJECT(object)->speed;
		ground_distance_0_7 = *p_y_distance;
		*p_updated_x_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object);
		return;
	}
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		set_state_four_clear(rider);
		return;
	}
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(rider)->y += *p_y_distance;
	switch ((uint8_t)probe_tile_kind_0_15)
	{
	case 3:
		stop_object_and_set_state(rider);
		return;
	case 0:
	case 4:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		set_state_one_clear(rider);
		return;
	case 5:
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		subtract_object_y_offset(*p_y_distance, rider);
		return;
	case 1:
		set_state_three_if_facing_neg(rider);
		return;
	case 2:
		set_state_three_if_facing_pos(rider);
		return;
	}
}

/* Sets the player's state byte to 3 and clears velocities only when the facing byte is negative. */
void set_state_three_if_facing_neg(uint32_t player)
{
	if ((int8_t)OBJECT(player)->angle >= 0)
		return;
	OBJECT(player)->action = 3u;
	clear_player_state_and_velocities(player);
}

/* Sets the player's state byte to 3 and clears velocities only when the facing byte is non-negative. */
void set_state_three_if_facing_pos(uint32_t player)
{
	if ((int8_t)OBJECT(player)->angle >= 0)
	{
		OBJECT(player)->action = 3u;
		clear_player_state_and_velocities(player);
		return;
	}
}

/* Moves a rider along a surface after a hit: on its first step it snaps the rider to the ground it
   touches, advances step and sets a direction vector from the object's speed and angle (reversed when
   the angle is negative); on later steps it keeps the collision check and sets the action by tile kind
   (stop, ground, or a facing-dependent action). */
void resolve_rider_hit_dispatch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, object_2 = 0, y_position_3 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, &ignored, &ignored_2);
	if (OBJECT(object)->step == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_y_position = (*p_y_position & ~0xFFFFu) | x_position;
		fetch_x_offset_0_7 = *p_y_position;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			set_state_four_clear(object);
			return;
		}
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x60u;
		if ((int8_t)OBJECT(object)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		object_2 = object;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | OBJECT(object_2)->speed;
		ground_distance_0_7 = *p_y_distance;
		*p_y_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
		return;
	}
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_y_position = (*p_y_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_y_position;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		set_state_four_clear(object);
		return;
	}
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_y_distance;
	switch ((uint8_t)probe_tile_kind_0_15)
	{
	case 3:
		stop_object_and_set_state(object);
		return;
	case 0:
	case 4:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		set_state_one_clear(object);
		return;
	case 5:
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		subtract_object_y_offset(*p_y_distance, object);
		return;
	case 1:
		set_state_two_if_facing_pos(object);
		return;
	case 2:
		set_state_two_if_facing_neg(object);
		return;
	}
}

/* Sets the player's state byte to 2 and clears velocities only when the facing byte is non-negative. */
void set_state_two_if_facing_pos(uint32_t player)
{
	if ((int8_t)OBJECT(player)->angle < 0)
		return;
	OBJECT(player)->action = 2u;
	clear_player_state_and_velocities(player);
}

/* Sets the object's action to 2 and clears its velocities only when its angle byte is negative. */
void set_state_two_if_facing_neg(uint32_t object)
{
	if ((int8_t)OBJECT(object)->angle < 0)
	{
		OBJECT(object)->action = 2u;
		clear_player_state_and_velocities(object);
		return;
	}
}

/* Updates the rider's map direction and then responds based on the object's state: checks for ground
   below, resets the fall, or checks a sprite hit response. */
void rider_map_movement_response(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t distance = 0, y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
	switch (OBJECT(object)->step)
	{
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		distance = probe_y_0_15 & 0xFFFFu;
		collide_check_below(x_position, distance, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 0:
		reset_object_fall(object);
		break;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_sprite_hit_response(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
}

/* Advances the object's step, clears its velocities and sets the standard gravity acceleration so it
   starts to fall. */
void reset_object_fall(uint32_t object)
{
	OBJECT(object)->step++;
	clear_object_velocities(object);
	OBJECT(object)->y_acceleration = -0x40;
}

/* Checks the sprite collision at the object's position: with no hit it sets action 4 and clears
   velocities; otherwise it adds the ground distance to y and, unless the tile kind is 5 (which takes the
   offset back off), sets action 0 and clears velocities. */
void check_sprite_hit_response(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_output_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t output_y_position = 0, y_position_2 = 0;

	output_y_position = x_position;
	fetch_x_offset_0_7 = output_y_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &output_y_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		set_state_four_clear(object);
	else
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 5:
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			subtract_object_y_offset(*p_y_distance, object);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			reset_object_state_and_velocities(object);
			break;
		}
	}
	*p_output_y_position = (*p_output_y_position & 0xFFFF0000u) | (output_y_position & 0xFFFFu);
}

/* Sets the object's action to zero and clears its velocities. */
void reset_object_state_and_velocities(uint32_t object)
{
	OBJECT(object)->action = 0u;
	clear_player_state_and_velocities(object);
}

/* Falling object that blows up on landing: runs check_rider_facing_update, caps the fall speed, and
   while it moves downward probes the tile just above its position; on touching ground (not on a kind 11
   tile or a blocked line, unless the top byte of link is 0x20) it snaps to the ground, zeroes its
   accelerations and speeds, sets contact_mask bits 4 and 5, plays sound 3 and starts
   set_explosion_sequence. */
void check_rider_fall_death(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint8_t sound_byte = 0;
	uint32_t y_position = 0;
	uint16_t line_blocked_flag = 0;

	check_rider_facing_update(tile_number, object, p_collision_tile, p_y_distance, p_x_position, p_target_slot);
	limit_object_fall_speed(object);
	if (OBJECT(object)->y_speed >= 0)
	{
		return;
	}
	*p_x_position = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	y_position = 0xFFF8u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_x_position, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		return;
	}
	if ((uint8_t)(OBJECT(object)->link >> 24u) == 0x20u)
	{
		if ((uint8_t)probe_tile_kind_0_15 == 0xBu)
			OBJECT(object)->y -= 4u;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->y -= 8u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->contact_mask |= 0x30u;
		sound_byte = 3u;
		queue_or_play_sound(sound_byte, 0u);
		set_explosion_sequence(object);
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 0xBu)
	{
		return;
	}
	line_blocked_flag = probe_tile_kind_0_15 & 0x800u;
	probe_tile_kind_0_15 = line_blocked_flag;
	if (line_blocked_flag != 0u)
	{
		return;
	}
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_y_distance;
	OBJECT(object)->y -= 8u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	OBJECT(object)->contact_mask |= 0x30u;
	sound_byte = 3u;
	queue_or_play_sound(sound_byte, 0u);
	set_explosion_sequence(object);
}

/* Starts an explosion on the object: loads the explosion animation list, restarts at animation 0, steps
   its state on, sets screen_flash_timer and starts a screen shake (shake_timer and shake_phase) unless
   an endless shake is already running. */
void set_explosion_sequence(uint32_t object)
{
	OBJECT(object)->animations = type_minus_44_first_animation_ADDRESS;
	OBJECT(object)->animation = 0u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->state++;
	screen_flash_timer = 0x20u;
	if ((int8_t)shake_timer >= 0)
	{
		shake_timer = 0x30u;
		shake_phase = 1u;
	}
}

/* When the top byte of the object's link is 0x20, sets bit 2 of its flags and runs
   set_part_priorities_from_map_tile with a probe 8 above its position, which sets the draw priority bits
   of each part's colour from the tile under it. */
void check_rider_facing_update(uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_flags, uint32_t *p_sprite_flags)
{
	uint16_t sprite_flags = 0;

	if ((uint8_t)(OBJECT(rider)->link >> 24u) != 0x20u)
		return;
	OBJECT(rider)->flags |= 4u;
	*p_collision_flags = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	sprite_flags = 0xFFF8u;
	set_part_priorities_from_map_tile(tile_number, sprite_flags, rider, p_collision_tile, p_y_distance, p_collision_flags, p_sprite_flags);
}

/* Clears the object's motion fields (deactivate_object) only once bit 2 of its animation_flags has been
   raised by its animation script. */
void clear_motion_on_flag(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	deactivate_object(object);
}

/* Object script command: runs the handler for the object's action: 0 run_object_slide_state (the
   jump-in), 1 update_rider_group_movement, 2 process_slide_phases, 3 dispatch_rider_phase_state, 4
   run_enemy_jump_state. */
void dispatch_rider_phase(uint32_t object, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	switch (OBJECT(object)->action)
	{
	case 0:
		run_object_slide_state(object);
		return;
	case 1:
		update_rider_group_movement(object, p_speed_x, p_speed_y, p_angle, p_facing_offset);
		return;
	case 2:
		*p_speed_x = process_slide_phases(*p_speed_x, object);
		return;
	case 3:
		dispatch_rider_phase_state(object, p_speed_x, p_speed_y, p_screen_x, p_screen_y, p_angle, p_facing_offset);
		return;
	case 4:
		*p_speed_y = run_enemy_jump_state(*p_speed_y, object);
		return;
	}
}

/* Action 0, the object's entry: the object jumps toward the left, lands, plays an animation and moves on
   to action 1. Runs the handler for its step: 0 launch_enemy_jump_left, 1 update_slide_landing, 2
   enemy_check_special_state, 3 enter_group_movement. */
void run_object_slide_state(uint32_t object)
{
	switch (OBJECT(object)->step)
	{
	case 0:
		launch_enemy_jump_left(object);
		return;
	case 1:
		update_slide_landing(object);
		return;
	case 2:
		enemy_check_special_state(object);
		return;
	case 3:
		enter_group_movement(object);
		return;
	}
}

/* Launches the enemy's jump toward the left: a negative x_speed, a positive (upward) y_speed with a
   negative y_acceleration as gravity, animation 5, and steps on. */
void launch_enemy_jump_left(uint32_t enemy)
{
	OBJECT(enemy)->x_speed = -0x200;
	OBJECT(enemy)->y_speed = 0x400;
	OBJECT(enemy)->y_acceleration = -0x40;
	OBJECT(enemy)->animation = 5u;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->step++;
}

/* Action 0 step 1, the jump in flight: caps the fall speed; when y_speed is 0 it clears bit 2 of
   animation_flags on the object and the two blocks after it; once it is falling below y 0x39 it lands at
   y 0x38, clears its velocities, restarts animation 0 and steps on. */
void update_slide_landing(uint32_t player)
{
	limit_object_fall_speed(player);
	if ((uint16_t)OBJECT(player)->y_speed == 0u)
	{
		OBJECT(player)->animation_flags &= ~4u;
		OBJECT(player + 0x80u)->animation_flags &= ~4u;
		OBJECT(player + 0x100u)->animation_flags &= ~4u;
		return;
	}
	if (OBJECT(player)->y_speed < 0 && OBJECT(player)->y < 0x39u)
	{
		OBJECT(player)->y = 0x38u;
		clear_object_velocities(player);
		OBJECT(player)->step++;
		OBJECT(player)->animation = 0u;
		OBJECT(player)->animation_flags = 0u;
	}
}

/* Action 0 step 2: once bit 2 of animation_flags is set on the object two blocks after it, starts
   animation 15 and steps on. */
void enemy_check_special_state(uint32_t enemy)
{
	if ((OBJECT(enemy + 0x100u)->animation_flags & 4u) != 0u)
	{
		OBJECT(enemy)->animation = 0xFu;
		OBJECT(enemy)->animation_flags = 0u;
		OBJECT(enemy)->step++;
	}
}

/* Action 0 step 3: once bit 2 of animation_flags is set on the object two blocks after it, clears
   boss_active, sets combat bit 6 (it can hit), loads its table pointer and switches to action 1 (group
   movement) at step 0 with animation 2. */
void enter_group_movement(uint32_t player)
{
	if ((OBJECT(player + 0x100u)->animation_flags & 4u) != 0u)
	{
		boss_active = 0u;
		OBJECT(player)->combat |= 0x40u;
		OBJECT(player)->table = rider_slide_start_part_record_ADDRESS;
		OBJECT(player)->action = 1u;
		OBJECT(player)->step = 0u;
		OBJECT(player)->animation = 2u;
		OBJECT(player)->animation_flags = 0u;
	}
}

/* Action 1, the group movement: counts the wait timer down, then runs the handler for its step: 0
   update_object_group_position, 1 update_object_group_reverse. */
void update_rider_group_movement(uint32_t rider, uint32_t *p_position_x, uint32_t *p_position_y, uint32_t *p_spacing, uint32_t *p_group_offset)
{
	decrement_slide_timer(rider);
	switch (OBJECT(rider)->step)
	{
	case 0:
		update_object_group_position(rider, p_position_x, p_position_y, p_spacing, p_group_offset);
		return;
	case 1:
		update_object_group_reverse(rider, p_position_x, p_position_y, p_spacing, p_group_offset);
		return;
	}
}

/* Group movement step 0: when wait has run out it sets up the next wait and action with
   initialise_object_group; otherwise, if find_nearby_object_and_set_facing finds a sprite near it, it
   steps on, sets combat bits 6 and 7 on the next block and starts animation 3 (animation 4 when y is
   under 0x58), else if face_nearby_player finds a player in range it switches to action 2. */
void update_object_group_position(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_spacing, uint32_t *p_group_offset)
{
	uint32_t carry = 0;

	if (OBJECT(object)->wait == 0u)
	{
		initialise_object_group(object, p_spacing, p_group_offset);
		return;
	}
	find_nearby_object_and_set_facing(object, p_x_position, p_y_position, &carry);
	if (carry)
	{
		OBJECT(object)->step++;
		OBJECT(object + 0x80u)->combat |= 0xC0u;
		*p_x_position = (*p_x_position & ~0xFFu) | 3u;
		if (OBJECT(object)->y < 0x58u)
			*p_x_position = (*p_x_position & ~0xFFu) | (uint8_t)(*p_x_position + 1u);
		OBJECT(object)->animation = *p_x_position;
		OBJECT(object)->animation_flags = 0u;
		return;
	}
	face_nearby_player(object, p_y_position, &carry);
	if (carry == 0u)
	{
		return;
	}
	OBJECT(object)->action = 2u;
	OBJECT(object)->step = 0u;
}

/* Sets the object's next wait and action: takes difficulty_rank (at most 7) to build a spacing and a
   base offset, lets randomise_group_spacing draw a random wait from them, stores it in wait and switches
   the object to action 3 at step 0. */
void initialise_object_group(uint32_t object, uint32_t *p_spacing, uint32_t *p_group_offset)
{
	uint16_t group_offset_word = 0, spacing_seed = 0;
	uint32_t wait = 0;

	group_offset_word = difficulty_rank;
	if (group_offset_word >= 8u)
		group_offset_word = 7u;
	group_offset_word &= 7u;
	wait = group_offset_word;
	group_offset_word = (uint8_t)(group_offset_word << 1);
	group_offset_word = (uint8_t)(group_offset_word - 0x14u);
	fetch_x_offset_0_7 = (uint8_t)(0u - group_offset_word);
	wait = (uint8_t)(wait << 3);
	wait = (uint8_t)(wait - 0x60u);
	wait = (uint8_t)(0u - wait);
	spacing_seed = fetch_x_offset_0_7;
	randomise_group_spacing(spacing_seed, p_spacing, &wait);
	OBJECT(object)->wait = wait;
	OBJECT(object)->action = 3u;
	OBJECT(object)->step = 0u;
	*p_group_offset = (*p_group_offset & 0xFFFF0000u) | spacing_seed;
}

/* Counts the object's wait timer down by one until it reaches zero. */
void decrement_slide_timer(uint32_t player)
{
	if (OBJECT(player)->wait != 0u)
		OBJECT(player)->wait--;
}

/* Group movement step 1: when wait has run out it calls initialise_object_group; otherwise, if
   find_nearby_object_and_set_facing finds no sprite near it, it clears combat bits 6 and 7 on the next
   block, goes back to animation 2 and steps back to step 0. */
void update_object_group_reverse(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_spacing, uint32_t *p_group_offset)
{
	uint32_t slot_found = 0;

	if (OBJECT(object)->wait == 0u)
		initialise_object_group(object, p_spacing, p_group_offset);
	else
	{
		find_nearby_object_and_set_facing(object, p_x_position, p_y_position, &slot_found);
		if (slot_found == 0u)
		{
			OBJECT(object + 0x80u)->combat &= 0x3Fu;
			OBJECT(object)->animation = 2u;
			OBJECT(object)->animation_flags = 0u;
			OBJECT(object)->step--;
		}
	}
}

/* Action 2: counts the wait timer down, then runs the handler for its step: 0 player_end_slide, 1
   player_slide_direction, 2 player_reset_slide. */
uint32_t process_slide_phases(uint32_t speed, uint32_t player)
{
	decrement_slide_timer(player);
	switch (OBJECT(player)->step)
	{
	case 0:
		player_end_slide(player);
		return speed;
	case 1:
		return player_slide_direction(speed, player);
	case 2:
		player_reset_slide(player);
		return speed;
	}
	unreachable();
}

/* Action 2 step 0: steps on and starts animation 6. */
void player_end_slide(uint32_t player)
{
	OBJECT(player)->step++;
	OBJECT(player)->animation = 6u;
	OBJECT(player)->animation_flags = 0u;
}

/* Action 2 step 1: once bit 2 of animation_flags is set it moves x by 1 (minus 1 when mirrored), clears
   that bit on the four blocks of the object, steps on and returns the x change. */
uint32_t player_slide_direction(uint32_t speed, uint32_t player)
{
	if ((OBJECT(player)->animation_flags & 4u) == 0u)
		return speed;
	speed = 1u;
	probe_x_8_15 = 1u;
	if (OBJECT(player)->mirrored != 0u)
	{
		speed = (uint16_t)(0u - speed);
		probe_x_8_15 = speed;
	}
	OBJECT(player)->x += speed;
	OBJECT(player)->animation_flags &= ~4u;
	OBJECT(player + 0x80u)->animation_flags &= ~4u;
	OBJECT(player + 0x100u)->animation_flags &= ~4u;
	OBJECT(player + 0x180u)->animation_flags &= ~4u;
	OBJECT(player)->step++;
	return speed;
}

/* Action 2 step 2: once bit 2 of animation_flags is set, goes back to action 1 (group movement) at step
   0 with animation 2. */
void player_reset_slide(uint32_t player)
{
	if ((OBJECT(player)->animation_flags & 4u) == 0u)
		return;
	OBJECT(player)->action = 1u;
	OBJECT(player)->step = 0u;
	OBJECT(player)->animation = 2u;
	OBJECT(player)->animation_flags = 0u;
}

/* Action 3: runs the handler for the object's step: 0 update_brother_sprite_speeds, 1
   calculate_object_approach, 2 copy_jump_speeds_from_next_object, 3 start_aiming_near_jump_peak, 4
   update_enemy_aim_and_clamp_y, 5 resume_enemy_pursuit_on_animation_end. */
void dispatch_rider_phase_state(uint32_t entity, uint32_t *p_speed_x, uint32_t *p_frame_offset, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint16_t phase_offset = 0;

	phase_offset = (uint16_t)((uint32_t)(int8_t)OBJECT(entity)->step << 2);
	switch (phase_offset)
	{
	case 0:
		update_brother_sprite_speeds(phase_offset, entity, p_speed_x, p_screen_x, p_screen_y, p_angle, p_facing_offset);
		break;
	case 4:
		calculate_object_approach(entity, p_speed_x, p_frame_offset, p_screen_x, p_screen_y, p_angle, p_facing_offset);
		break;
	case 8:
		copy_jump_speeds_from_next_object(entity);
		break;
	case 12:
		start_aiming_near_jump_peak(entity);
		break;
	case 16:
		update_enemy_aim_and_clamp_y(entity, p_angle, p_facing_offset);
		break;
	case 20:
		resume_enemy_pursuit_on_animation_end(entity);
		break;
	}
}

/* Runs update_nearest_player, which works out which of the four players is closest and stores it in the
   object's mode, then advances the object's step. */
void update_brother_sprite_speeds(uint32_t speed_x, uint32_t brother, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x_low, uint32_t *p_speed_y)
{
	uint32_t ignored = 0;

	update_nearest_player(brother, p_screen_x, p_screen_y, p_speed_flag, p_speed_x_low, p_speed_y, &speed_x, &ignored);
	OBJECT(brother)->step++;
}

/* While the object is in animation 1 (in flight), probes for a platform sprite and then for a map tile
   at its position; on a hit it clears combat bit 7 (it can no longer be hit) and switches to animation
   2, or to animation 3 on a kind 4 tile (a kind 3 tile leaves it as it is). */
void check_simple_rider_transition(uint32_t rider, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_number, uint32_t *p_tile_index, uint32_t *p_y_distance, uint32_t *p_tile_data_table)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, carry = 0, ignored_4 = 0;
	uint16_t probe_offset_y = 0;
	uint32_t probe_offset_x = 0;

	if (OBJECT(rider)->animation == 1u)
	{
		*p_scroll_flags = 0u;
		probe_x_8_15 = 0u;
		probe_offset_x = 0u;
		probe_offset_y = 0u;
		find_object_box_at_point(probe_offset_x, probe_offset_y, rider, p_tile_number, p_y_distance, p_tile_data_table, &ignored, &ignored_2, &ignored_3, &carry, &ignored_4);
		if (carry && (uint8_t)*p_tile_number != 0xBu)
		{
			OBJECT(rider)->combat &= 0x7Fu;
			OBJECT(rider)->animation = 2u;
			OBJECT(rider)->animation_flags = 0u;
			return;
		}
		fetch_scroll_line_simple(*p_scroll_flags, probe_offset_y, rider, p_map_base, p_tile_number, p_tile_index, p_y_distance, &probe_offset_x, p_tile_data_table, &carry);
		if (carry)
		{
			if ((uint8_t)*p_tile_number == 4u)
			{
				OBJECT(rider)->combat &= 0x7Fu;
				OBJECT(rider)->animation = 3u;
				OBJECT(rider)->animation_flags = 0u;
			}
			else if ((uint8_t)*p_tile_number != 3u)
			{
				OBJECT(rider)->combat &= 0x7Fu;
				OBJECT(rider)->animation = 2u;
				OBJECT(rider)->animation_flags = 0u;
				return;
			}
		}
	}
}

/* Dispatches a type 51 object's state to its handler, advancing the phase, initializing the object, or
   checking a full rider terrain transition. */
void dispatch_type_51_state_handler(uint16_t state, uint32_t object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_number, uint32_t *p_y_distance, uint32_t *p_tile_index, uint32_t *p_tile_data_table)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(last_blocks_kind_2_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case start_animation_4_and_step_back_ADDRESS:
		start_animation_4_and_step_back(object);
		return;
	case skip_object_state_step_ADDRESS:
		skip_object_state_step();
		return;
	case init_type_51_object_ADDRESS:
		init_type_51_object(object);
		return;
	case check_full_rider_transition_ADDRESS:
		check_full_rider_transition(object, p_scroll_flags, p_map_base, p_tile_number, p_y_distance, p_tile_index, p_tile_data_table);
		return;
	}
}

/* Starts a type 51 object: loads its animation list and animation 1, sets draw_order, advances its
   state, sets timer to 26, takes flags, contact_mask, rest_y and attack from its start values and plays
   sound 0x51. */
void init_type_51_object(uint32_t object)
{
	uint8_t sound_byte = 0;

	OBJECT(object)->animations = projectile_type_2_first_animation_ADDRESS;
	OBJECT(object)->animation = 1u;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->state++;
	OBJECT(object)->timer = 0x1Au;
	OBJECT(object)->flags = (uint8_t)(start_values_044a2e >> 8u);
	OBJECT(object)->contact_mask = (uint8_t)start_values_044a2e;
	OBJECT(object)->rest_y = object_start_rest_y[0];
	OBJECT(object)->attack = object_start_attack[0];
	sound_byte = 0x51u;
	queue_or_play_sound(sound_byte, 0u);
}

/* While the object is in animation 1 (in flight): unless its angle is between 0x48 and 0xB7 and y is
   under 0x80 (then it only runs update_sprite_facing_timer), probes a platform sprite and then the map
   at its box offset; on a hit it moves by that offset, clears combat bit 7 and switches to animation 2,
   3 (kind 4 tile) or 5 (kind 3 tile); with no hit it runs update_sprite_facing_timer. */
void check_full_rider_transition(uint32_t rider, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_number, uint32_t *p_tile_index, uint32_t *p_y_distance, uint32_t *p_tile_data_table)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, carry = 0, ignored_4 = 0;
	uint8_t angle = 0;
	uint32_t collision_x = 0, collision_y = 0;

	if (OBJECT(rider)->animation != 1u)
		return;
	angle = OBJECT(rider)->angle;
	if (angle <= 0x47u || angle >= 0xB8u || OBJECT(rider)->y >= 0x80u)
	{
		*p_y_distance = update_sprite_facing_timer(*p_y_distance, rider);
		return;
	}
	*p_scroll_flags = 0u;
	probe_x_8_15 = 0u;
	collision_x = (uint16_t)OBJECT(rider)->box_offset_x;
	fetch_x_offset_0_7 = collision_x;
	collision_y = (uint16_t)OBJECT(rider)->box_offset_y;
	collision_x = (collision_x & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
	find_object_box_at_point(collision_x, collision_y, rider, p_tile_number, p_y_distance, p_tile_data_table, &ignored, &ignored_2, &ignored_3, &carry, &ignored_4);
	if (carry == 0u || (uint8_t)*p_tile_number == 0xAu || (uint8_t)*p_tile_number == 3u)
	{
		fetch_scroll_line_full_map_layer(*p_scroll_flags, rider, p_map_base, p_tile_number, p_tile_index, p_y_distance, &collision_x, &collision_y, p_tile_data_table, &ignored, &ignored_2, &ignored_3, &carry, &ignored_4);
		if (carry == 0u)
		{
			*p_y_distance = update_sprite_facing_timer(*p_y_distance, rider);
			return;
		}
		if ((uint8_t)*p_tile_number != 4u)
		{
			if ((uint8_t)*p_tile_number == 3u)
			{
				OBJECT(rider)->x += OBJECT(rider)->box_offset_x;
				OBJECT(rider)->y += OBJECT(rider)->box_offset_y;
				OBJECT(rider)->combat &= 0x7Fu;
				OBJECT(rider)->animation = 5u;
				OBJECT(rider)->animation_flags = 0u;
				return;
			}
			OBJECT(rider)->x += OBJECT(rider)->box_offset_x;
			OBJECT(rider)->y += OBJECT(rider)->box_offset_y;
			OBJECT(rider)->combat &= 0x7Fu;
			OBJECT(rider)->animation = 2u;
			OBJECT(rider)->animation_flags = 0u;
			return;
		}
		OBJECT(rider)->x += OBJECT(rider)->box_offset_x;
		OBJECT(rider)->y += OBJECT(rider)->box_offset_y;
		OBJECT(rider)->combat &= 0x7Fu;
		OBJECT(rider)->animation = 3u;
		OBJECT(rider)->animation_flags = 0u;
		return;
	}
	OBJECT(rider)->x += OBJECT(rider)->box_offset_x;
	OBJECT(rider)->y += OBJECT(rider)->box_offset_y;
	OBJECT(rider)->combat &= 0x7Fu;
	OBJECT(rider)->animation = 2u;
	OBJECT(rider)->animation_flags = 0u;
}

/* Counts the object's timer down and each time it runs out turns its angle one step toward 0x80
   (restarting the animation when the angle enters another 16-step direction), recomputes its speeds with
   set_sprite_direction_from_speed and re-arms the timer to 2 (1 for kind 4). */
uint32_t update_sprite_facing_timer(uint32_t speed, uint32_t sprite)
{
	uint8_t angle = 0, facing_step = 0;
	uint32_t ignored = 0;
	uint8_t timer = 0;

	timer = OBJECT(sprite)->timer;
	OBJECT(sprite)->timer = timer - 1u;
	if (timer == 1u)
	{
		angle = OBJECT(sprite)->angle;
		probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | angle;
		if (angle == 0x80u)
			return speed;
		facing_step = 1u;
		if ((int8_t)angle < 0)
			facing_step = (uint8_t)(0u - facing_step);
		angle += facing_step;
		if (((angle + 8u) & 0xF0u) != ((OBJECT(sprite)->angle + 8u) & 0xF0u))
			OBJECT(sprite)->animation_flags = 0u;
		OBJECT(sprite)->angle = angle;
		set_sprite_direction_from_speed(sprite, &speed, &ignored);
		OBJECT(sprite)->timer = 2u;
		if (OBJECT(sprite)->kind == 4u)
			OBJECT(sprite)->timer = 1u;
	}
	return speed;
}

/* Dispatches a projectile object's state to its handler, advancing the phase, setting up sprite
   animation, or updating the projectile's flight. */
void dispatch_projectile_state_handler(uint16_t state, uint32_t object, uint32_t *p_sub_state, uint32_t *p_tile_number, uint32_t *p_target_tile, uint32_t *p_y_distance, uint32_t *p_facing_timer, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(last_blocks_kind_3_and_4_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case start_animation_4_and_step_back_ADDRESS:
		start_animation_4_and_step_back(object);
		return;
	case skip_object_state_step_ADDRESS:
		skip_object_state_step();
		return;
	case init_projectile_object_ADDRESS:
		init_projectile_object(object);
		return;
	case update_projectile_flight_ADDRESS:
		update_projectile_flight(object, p_sub_state, p_tile_number, p_target_tile, p_y_distance, p_facing_timer, p_target_slot);
		return;
	}
}

/* Starts a projectile: loads its animation list and animation 1, sets draw_order, advances its state,
   sets timer to 26 (1 for kind 4), takes flags, contact_mask, rest_y and attack from its start values
   and plays sound 0x51. */
void init_projectile_object(uint32_t sprite)
{
	uint8_t sound_byte = 0;

	OBJECT(sprite)->animations = projectile_types_3_4_first_animation_ADDRESS;
	OBJECT(sprite)->animation = 1u;
	OBJECT(sprite)->draw_order = 0x40u;
	OBJECT(sprite)->state++;
	OBJECT(sprite)->timer = 0x1Au;
	if (OBJECT(sprite)->kind == 4u)
		OBJECT(sprite)->timer = 1u;
	OBJECT(sprite)->flags = (uint8_t)(projectile_flags_and_contact_mask >> 8u);
	OBJECT(sprite)->contact_mask = (uint8_t)projectile_flags_and_contact_mask;
	OBJECT(sprite)->rest_y = projectile_rest_y[0];
	OBJECT(sprite)->attack = projectile_attack[0];
	sound_byte = 0x51u;
	queue_or_play_sound(sound_byte, 0u);
}

/* While the projectile is in animation 1: unless its angle is between 0x48 and 0xB7 and y is under 0x80
   (then it only runs update_sprite_facing_timer), probes a platform sprite and then the map at its box
   offset; with no hit it runs update_sprite_facing_timer; on a hit it moves by that offset, clears
   combat bit 7 and switches to animation 3 (kind 4 tile) or to animation 2 and starts a child wave batch
   with initialise_wave_batch. */
void update_projectile_flight(uint32_t projectile, uint32_t *p_sub_state, uint32_t *p_tile_number, uint32_t *p_target_tile, uint32_t *p_y_distance, uint32_t *p_facing_timer, uint32_t *p_target_slot)
{
	uint32_t ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, carry = 0, ignored_6 = 0;
	uint8_t angle = 0;
	uint32_t ignored = 0, ignored_2 = 0, probe_offset_x = 0, probe_offset_y = 0, projectile_box_offset_x = 0, table_address = 0;

	if (OBJECT(projectile)->animation != 1u)
		return;
	angle = OBJECT(projectile)->angle;
	if (angle <= 0x47u || angle >= 0xB8u || OBJECT(projectile)->y >= 0x80u)
	{
		*p_facing_timer = update_sprite_facing_timer(*p_facing_timer, projectile);
		return;
	}
	*p_sub_state = 0u;
	probe_x_8_15 = 0u;
	probe_offset_x = (uint16_t)OBJECT(projectile)->box_offset_x;
	fetch_x_offset_0_7 = probe_offset_x;
	probe_offset_y = (uint16_t)OBJECT(projectile)->box_offset_y;
	probe_offset_x = (probe_offset_x & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
	find_object_box_at_point(probe_offset_x, probe_offset_y, projectile, p_target_tile, p_facing_timer, p_target_slot, &ignored_3, &ignored_4, &ignored_5, &carry, &ignored_6);
	if (carry == 0u || (uint8_t)*p_target_tile == 0xAu || (uint8_t)*p_target_tile == 3u)
	{
		fetch_scroll_line_full_map_layer(*p_sub_state, projectile, p_tile_number, p_target_tile, p_y_distance, p_facing_timer, &probe_offset_x, &probe_offset_y, p_target_slot, &ignored_3, &ignored_4, &ignored_5, &carry, &ignored_6);
		if (carry == 0u)
		{
			*p_facing_timer = update_sprite_facing_timer(*p_facing_timer, projectile);
			return;
		}
		if ((uint8_t)*p_target_tile == 4u)
		{
			OBJECT(projectile)->x += OBJECT(projectile)->box_offset_x;
			OBJECT(projectile)->y += OBJECT(projectile)->box_offset_y;
			OBJECT(projectile)->combat &= 0x7Fu;
			OBJECT(projectile)->animation = 3u;
			OBJECT(projectile)->animation_flags = 0u;
			return;
		}
		projectile_box_offset_x = (uint16_t)OBJECT(projectile)->box_offset_x;
		OBJECT(projectile)->x += projectile_box_offset_x;
		OBJECT(projectile)->y += OBJECT(projectile)->box_offset_y;
		OBJECT(projectile)->combat &= 0x7Fu;
		OBJECT(projectile)->animation = 2u;
		OBJECT(projectile)->animation_flags = 0u;
		table_address = child_script_044de4_ADDRESS;
		initialise_wave_batch(projectile, table_address, p_sub_state, p_target_tile, p_y_distance, p_facing_timer, &projectile_box_offset_x, &ignored, &ignored_2, p_target_slot);
		return;
	}
	projectile_box_offset_x = (uint16_t)OBJECT(projectile)->box_offset_x;
	OBJECT(projectile)->x += projectile_box_offset_x;
	OBJECT(projectile)->y += OBJECT(projectile)->box_offset_y;
	OBJECT(projectile)->combat &= 0x7Fu;
	OBJECT(projectile)->animation = 2u;
	OBJECT(projectile)->animation_flags = 0u;
	table_address = child_script_044de4_ADDRESS;
	initialise_wave_batch(projectile, table_address, p_sub_state, p_target_tile, p_y_distance, p_facing_timer, &projectile_box_offset_x, &ignored, &ignored_2, p_target_slot);
}

/* Object script command: loads the collision probe points (first x and y, second x and y; the second x
   is negated when the angle faces left) from a small table, then runs the handler for the object's
   action, 0 to 43: the walking, jumping and landing handlers, the mounted enemy handlers and the horse
   handlers. */
void dispatch_rider_physics_state(uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t second_probe_offset_x = 0;

	*p_x_position = (*p_x_position & ~0xFFFFu) | rider_physics_probe_x;
	probe_x_8_15 = *p_x_position;
	probe_y_0_15 = rider_physics_probe_offsets[0];
	second_probe_offset_x = rider_physics_probe_offsets[1];
	second_probe_x_0_15 = second_probe_offset_x;
	*p_tile_number = (*p_tile_number & ~0xFFFFu) | rider_physics_probe_offsets[2];
	probe_tile_number_8_15 = *p_tile_number;
	if ((int8_t)OBJECT(object)->angle < 0)
		second_probe_x_0_15 = (uint16_t)(0u - second_probe_offset_x);
	switch (OBJECT(object)->action)
	{
	case 0:
	case 11:
	case 12:
	case 13:
		update_rider_landing_state(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 1:
		check_rider_mounting_surface(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 2:
		check_rider_map_sprite_landing(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 3:
		rider_check_landing_target(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 4:
		check_rider_map_collision(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 5:
		check_rider_direction_collision(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 6:
		rider_aimed_knock_ground(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 7:
		rider_landing_head_check(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 8:
		run_rider_script_state_machine(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 9:
		dispatch_rider_contact_state(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 10:
		mounted_ground_walk_handler(object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 14:
		update_rider_ground_check(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 15:
		update_rider_ground_ahead(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 16:
		dispatch_rider_phase_b(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 17:
		update_rider_map_animations_step(*p_x_position, object, p_tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 18:
		mounted_rider_state_dispatch(object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 19:
		dispatch_rider_phase_c(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 20:
		update_mounted_state(object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 21:
		update_mounted_walk_cycle(object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 22:
		rider_map_knock_move(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 23:
		dispatch_rider_phase_a(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 24:
	case 25:
	case 26:
		mounted_walk_shoot_handler(object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 27:
	case 29:
		mounted_horse_update_first(object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_y_position);
		break;
	case 28:
		mounted_horse_update_second(object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_y_position);
		break;
	case 30:
	case 31:
		mounted_face_hit_handler(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 32:
	case 33:
		rider_state_dispatch(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 34:
		rider_direction_state_dispatch(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 35:
		dispatch_rider_mount_state(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 36:
	case 37:
		dispatch_rider_spawn_phase(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 38:
		dismount_rider_sprite_check(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 39:
		mounted_enemy_update(object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_y_position);
		break;
	case 40:
		*p_y_position = horse_mounted_movement_handler(*p_y_position, object);
		break;
	case 41:
		update_mounted_horse(object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 42:
		horse_mounted_action_handler(object, p_y_distance, p_y_position);
		break;
	case 43:
		mounted_spawn_approach_handler(object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
}

/* Actions 0, 11, 12 and 13. Takes action 32 when the object's health has run out. At step 0 it refreshes
   its parts' draw priority, steps on, restarts animation 0 and sets a random wait. At later steps it
   probes the sprites and map: a kind 5 tile at the first probe gives action 17, no ground at the second
   point action 6, otherwise the tile kind picks the action (landing check, action 1, 2, 18, 38 or a
   reset to 7). */
void update_rider_landing_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t y_position = *p_y_position;
	uint32_t ground_found = 0, ignored = 0;
	uint16_t x_high = 0, y_low = 0, y_position_2 = 0;
	uint32_t left_caller = 0, random_seed = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position_2 = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(x_position, y_position_2, tile_number, object, p_collision_tile, p_y_distance, &y_position, &random_seed, p_target_slot);
		if (OBJECT(object)->step != 0u)
		{
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = x_position;
			fetch_x_offset_0_7 = y_position;
			y_position_3 = 0x25u;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &ground_found, &ignored);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 != 5u)
			{
				y_position = (uint16_t)second_probe_x_0_15;
				fetch_x_offset_0_7 = y_position;
				tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				y_position_3 = (uint16_t)tile_number;
				check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &ground_found, &ignored);
				probe_tile_kind_0_15 = *p_collision_tile;
				if (ground_found == 0u)
					set_object_state_six(object);
				else if ((uint8_t)probe_tile_kind_0_15 != 3u)
				{
					x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
					y_position = x_position;
					fetch_x_offset_0_7 = y_position;
					y_position_3 = (uint16_t)probe_y_0_15;
					check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &ground_found, &ignored);
					probe_tile_kind_0_15 = *p_collision_tile;
					if (ground_found == 0u)
						reset_object_script_state(object);
					else
					{
						switch ((uint8_t)probe_tile_kind_0_15)
						{
						case 5:
							reset_object_script_state(object);
							break;
						case 3:
							x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
							x_high = probe_y_0_15 & 0xFFFFu;
							y_low = second_probe_x_0_15 & 0xFFFFu;
							tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
							check_rider_landing_surface(x_position, x_high, y_low, tile_number, object, p_collision_tile, p_y_distance, &y_position, p_target_slot);
							break;
						case 1:
							set_object_state_facing_right(object);
							break;
						case 2:
							set_object_state_facing_left(object);
							break;
						case 4:
							set_object_state_two(object);
							break;
						case 6:
							keep_object_action();
							break;
						case 0:
						case 7:
						case 9:
						case 10:
						case 11:
						case 12:
						case 13:
						case 14:
							set_object_state_one(object);
							break;
						case 8:
							set_object_state_38(object);
							break;
						case 15:
							set_object_state_18(object);
							break;
						}
					}
				}
				else
				{
					*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(object)->y += *p_y_distance;
					x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
					x_high = probe_y_0_15 & 0xFFFFu;
					y_low = second_probe_x_0_15 & 0xFFFFu;
					tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
					check_rider_landing_surface(x_position, x_high, y_low, tile_number, object, p_collision_tile, p_y_distance, &y_position, p_target_slot);
				}
			}
			else
			{
				*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(object)->y += *p_y_distance;
				set_object_state_seventeen(object);
			}
		}
		else
		{
			OBJECT(object)->step++;
			OBJECT(object)->animation = 0u;
			OBJECT(object)->animation_flags = 0u;
			random_seed = generate_random_seed(random_seed);
			OBJECT(object)->wait = ((uint8_t)random_seed >> 4) + 1u;
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Sets the object's action to 7 at step 0 and zeroes its accelerations and speeds. */
void reset_object_script_state(uint32_t object)
{
	OBJECT(object)->action = 7u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's action to 6 at step 0 and zeroes its accelerations and speeds. */
void set_object_state_six(uint32_t object)
{
	OBJECT(object)->action = 6u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Landing check: probes the point 0x48 below the second probe point; unless it is a kind 3 tile the
   object takes action 5. Otherwise it probes the first point: no hit resets it to action 7, tile flag
   0x200 gives action 8, flag 0x400 gives action 9, and anything else turns it around (angle negated on
   its three blocks) into action 1. */
void check_rider_landing_surface(uint16_t x_low, uint16_t x_high, uint16_t y_low, uint32_t y_high, uint32_t object, uint32_t *p_tile_result, uint32_t *p_tile_line, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint8_t angle = 0;
	uint32_t x_position = 0, y_position = 0;

	x_position = y_low;
	fetch_x_offset_0_7 = x_position;
	y_position = (uint16_t)(y_high + 0x48u);
	probe_tile_number_8_15 = y_high;
	check_sprite_collision(y_high, object, 0u, p_tile_result, p_tile_line, &x_position, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_result;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
	{
		OBJECT(object)->action = 5u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
	}
	else
	{
		x_position = x_low;
		fetch_x_offset_0_7 = x_position;
		y_position = x_high;
		probe_tile_number_8_15 = y_high;
		check_sprite_collision(y_high, object, 0u, p_tile_result, p_tile_line, &x_position, &y_position, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_tile_result;
		if (ground_found == 0u)
			reset_object_script_state(object);
		else if ((probe_tile_kind_0_15 & 0x200u) != 0u)
		{
			OBJECT(object)->action = 8u;
			OBJECT(object)->step = 0u;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
		}
		else if ((probe_tile_kind_0_15 & 0x400u) != 0u)
		{
			OBJECT(object)->action = 9u;
			OBJECT(object)->step = 0u;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
		}
		else
		{
			angle = (uint8_t)(0u - OBJECT(object)->angle);
			OBJECT(object)->angle = angle;
			OBJECT(object + 0x80u)->angle = angle;
			OBJECT(object + 0x100u)->angle = angle;
			OBJECT(object)->action = 1u;
			OBJECT(object)->step = 0u;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
		}
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
}

/* Sets the object's action to 8 when bit 0x200 of the flags is set, 9 when bit 0x400 is set, else 5, at
   step 0 with its accelerations and speeds cleared. */
void set_object_state_from_direction(uint16_t direction_flags, uint32_t object)
{
	if ((direction_flags & 0x200u) == 0u)
	{
		if ((direction_flags & 0x400u) != 0u)
		{
			OBJECT(object)->action = 9u;
			OBJECT(object)->step = 0u;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			return;
		}
		OBJECT(object)->action = 5u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return;
	}
	OBJECT(object)->action = 8u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's state to 4 when facing left or 3 when facing right, and clears its sub-state and
   speed fields. */
void set_object_state_facing_right(uint32_t object)
{
	if ((int8_t)OBJECT(object)->angle < 0)
	{
		OBJECT(object)->action = 4u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return;
	}
	OBJECT(object)->action = 3u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's state to 3 when facing left or 4 when facing right, the inverse of the facing-right
   state setter. */
void set_object_state_facing_left(uint32_t object)
{
	if ((int8_t)OBJECT(object)->angle < 0)
	{
		OBJECT(object)->action = 3u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return;
	}
	OBJECT(object)->action = 4u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's action to 2 at step 0 and zeroes its accelerations and speeds. */
void set_object_state_two(uint32_t object)
{
	OBJECT(object)->action = 2u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's action to 17 at step 0 and zeroes its accelerations and speeds. */
void set_object_state_seventeen(uint32_t object)
{
	OBJECT(object)->action = 0x11u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Empty handler that just returns: the tile kinds that lead to it leave the object's action as it is. */
void keep_object_action(void)
{
}

/* Sets the object's action to 1 at step 0 and zeroes its accelerations and speeds. */
void set_object_state_one(uint32_t object)
{
	OBJECT(object)->action = 1u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's action to 38 at step 0 and zeroes its accelerations and speeds. */
void set_object_state_38(uint32_t object)
{
	OBJECT(object)->action = 0x26u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's action to 18 at step 0 and zeroes its accelerations and speeds. */
void set_object_state_18(uint32_t object)
{
	OBJECT(object)->action = 0x12u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Action 1, walking along its angle at its speed. Takes action 32 when its health has run out. At step 0
   it probes the ground, snaps y, starts animation 1 and sets its velocity from angle and speed. Later
   steps keep probing the sprites and map, move with platform tiles of kinds 11 and 12, and switch the
   action by tile kind (turning, falling, landing check, enemy_group_window_check or another action). */
void check_rider_mounting_surface(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint16_t tile_kind_shifted = 0, x_high = 0, y_low = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object_2 = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_result_x_position, &ignored, &ignored_2);
	if (OBJECT(object)->step == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_result_x_position = (*p_result_x_position & ~0xFFFFu) | x_position;
		fetch_x_offset_0_7 = *p_result_x_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_result_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
		{
			reset_object_script_state(object);
			return;
		}
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->animation = 1u;
		OBJECT(object)->animation_flags = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | OBJECT(object)->angle;
		object_2 = object;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | OBJECT(object_2)->speed;
		ground_distance_0_7 = *p_y_distance;
		*p_result_x_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
		return;
	}
	*p_result_x_position = (*p_result_x_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_result_x_position;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	y_position_2 = (uint16_t)tile_number;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_result_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		set_object_state_six(object);
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 3u)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		x_high = probe_y_0_15 & 0xFFFFu;
		y_low = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_rider_landing_surface(x_position, x_high, y_low, tile_number, object, p_collision_tile, p_y_distance, p_result_x_position, p_target_slot);
		return;
	}
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_result_x_position = (*p_result_x_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_result_x_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_result_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		reset_object_script_state(object);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
	apply_offset_to_position(*p_collision_tile, object, *p_target_slot);
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_y_distance;
	tile_kind_shifted = (uint16_t)((uint32_t)(int8_t)probe_tile_kind_0_15 << 2);
	switch (tile_kind_shifted)
	{
	case 20:
		set_object_state_six(object);
		return;
	case 12:
		*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
		set_object_state_from_direction(*p_collision_tile, object);
		return;
	case 4:
		set_object_state_facing_right(object);
		return;
	case 8:
		set_object_state_facing_left(object);
		return;
	case 16:
		set_object_state_two(object);
		return;
	case 24:
		keep_object_action();
		return;
	case 28:
	case 32:
	case 36:
	case 40:
	case 52:
	case 56:
		set_object_state_one(object);
		return;
	case 60:
		set_object_state_18(object);
		return;
	case 0:
	case 44:
	case 48:
		*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
		*p_result_x_position = enemy_group_window_check(*p_collision_tile, *p_result_x_position, tile_kind_shifted, object);
		return;
	}
}

/* Picks a group member's next action on a tile of kind 0, 11 or 12: when the low five bits of x are 0x1E
   or more it rolls generate_random_seed; 0x20 to 0x3F gives action 8 if tile flag 0x200 is set, under
   0x20 gives action 9 if flag 0x400 is set (action 8 on stage 2 once timed_spawns_halted is set), and
   every other case runs update_group_window_facing. */
uint32_t enemy_group_window_check(uint16_t flags, uint32_t x_position, uint32_t timer, uint32_t group)
{
	timer = (timer & ~0xFFu) | (uint8_t)(OBJECT(group)->x_fixed >> 16u);
	timer = timer & ~0xE0u;
	if ((uint8_t)timer < 0x1Eu)
		return update_group_window_facing(x_position, group);
	timer = generate_random_seed(timer);
	if ((uint8_t)timer >= 0x40u)
		return update_group_window_facing(x_position, group);
	if ((uint8_t)timer >= 0x20u)
	{
		if ((flags & 0x200u) == 0u)
			return update_group_window_facing(x_position, group);
		OBJECT(group)->action = 8u;
		OBJECT(group)->step = 0u;
		OBJECT(group)->x_acceleration = 0;
		OBJECT(group)->x_speed = 0;
		OBJECT(group)->y_acceleration = 0;
		OBJECT(group)->y_speed = 0;
		return x_position;
	}
	if ((flags & 0x400u) == 0u)
		return update_group_window_facing(x_position, group);
	if (stage_number == 2u && timed_spawns_halted != 0u)
	{
		if ((flags & 0x200u) == 0u)
			return update_group_window_facing(x_position, group);
		OBJECT(group)->action = 8u;
		OBJECT(group)->step = 0u;
		OBJECT(group)->x_acceleration = 0;
		OBJECT(group)->x_speed = 0;
		OBJECT(group)->y_acceleration = 0;
		OBJECT(group)->y_speed = 0;
		return x_position;
	}
	OBJECT(group)->action = 9u;
	OBJECT(group)->step = 0u;
	OBJECT(group)->x_acceleration = 0;
	OBJECT(group)->x_speed = 0;
	OBJECT(group)->y_acceleration = 0;
	OBJECT(group)->y_speed = 0;
	return x_position;
}

/* Inside the window region with no boss out, counts wait down and at zero takes action 24. Otherwise,
   once timed_spawns_halted is set and no boss is active, it herds the object back into view: under x
   0x50 it faces right (angle 0x40), from x 0x1B0 on it faces left (angle 0xC0), setting that angle on
   its three blocks and restarting action 1. */
uint32_t update_group_window_facing(uint32_t x_position, uint32_t group_object)
{
	uint32_t inside_window = 0;
	uint8_t angle = 0;
	uint32_t ignored = 0;
	uint8_t wait = 0;

	check_group_in_window(group_object, &x_position, &ignored, &inside_window);
	if (inside_window == 0u || boss_active != 0u)
	{
		if (boss_active != 0u || timed_spawns_halted == 0u)
			return x_position;
		angle = 0x40u;
		if (!X_BETWEEN(OBJECT(group_object)->x, PAST_LEFT(0x70), PAST_LEFT(0x20)))
		{
			angle = 0xC0u;
			if (!X_BETWEEN(OBJECT(group_object)->x, PAST_LEFT(0x70), PAST_RIGHT(0x20)))
			{
				if (angle == OBJECT(group_object)->angle)
					return x_position;
				OBJECT(group_object)->angle = angle;
				OBJECT(group_object + 0x80u)->angle = angle;
				OBJECT(group_object + 0x100u)->angle = angle;
				OBJECT(group_object)->action = 1u;
				OBJECT(group_object)->step = 0u;
				OBJECT(group_object)->x_acceleration = 0;
				OBJECT(group_object)->x_speed = 0;
				OBJECT(group_object)->y_acceleration = 0;
				OBJECT(group_object)->y_speed = 0;
				return x_position;
			}
			return x_position;
		}
		if (angle == OBJECT(group_object)->angle)
			return x_position;
		OBJECT(group_object)->angle = angle;
		OBJECT(group_object + 0x80u)->angle = angle;
		OBJECT(group_object + 0x100u)->angle = angle;
		OBJECT(group_object)->action = 1u;
		OBJECT(group_object)->step = 0u;
		OBJECT(group_object)->x_acceleration = 0;
		OBJECT(group_object)->x_speed = 0;
		OBJECT(group_object)->y_acceleration = 0;
		OBJECT(group_object)->y_speed = 0;
		return x_position;
	}
	if (OBJECT(group_object)->wait == 0u)
	{
		OBJECT(group_object)->action = 0x18u;
		OBJECT(group_object)->step = 0u;
		OBJECT(group_object)->x_acceleration = 0;
		OBJECT(group_object)->x_speed = 0;
		OBJECT(group_object)->y_acceleration = 0;
		OBJECT(group_object)->y_speed = 0;
		return x_position;
	}
	wait = OBJECT(group_object)->wait;
	OBJECT(group_object)->wait = wait - 1u;
	if (wait != 1u)
	{
		if (boss_active != 0u || timed_spawns_halted == 0u)
			return x_position;
		angle = 0x40u;
		if (!X_BETWEEN(OBJECT(group_object)->x, PAST_LEFT(0x70), PAST_LEFT(0x20)))
		{
			angle = 0xC0u;
			if (!X_BETWEEN(OBJECT(group_object)->x, PAST_LEFT(0x70), PAST_RIGHT(0x20)))
			{
				if (angle == OBJECT(group_object)->angle)
					return x_position;
				OBJECT(group_object)->angle = angle;
				OBJECT(group_object + 0x80u)->angle = angle;
				OBJECT(group_object + 0x100u)->angle = angle;
				OBJECT(group_object)->action = 1u;
				OBJECT(group_object)->step = 0u;
				OBJECT(group_object)->x_acceleration = 0;
				OBJECT(group_object)->x_speed = 0;
				OBJECT(group_object)->y_acceleration = 0;
				OBJECT(group_object)->y_speed = 0;
				return x_position;
			}
			return x_position;
		}
		if (angle == OBJECT(group_object)->angle)
			return x_position;
		OBJECT(group_object)->angle = angle;
		OBJECT(group_object + 0x80u)->angle = angle;
		OBJECT(group_object + 0x100u)->angle = angle;
		OBJECT(group_object)->action = 1u;
		OBJECT(group_object)->step = 0u;
		OBJECT(group_object)->x_acceleration = 0;
		OBJECT(group_object)->x_speed = 0;
		OBJECT(group_object)->y_acceleration = 0;
		OBJECT(group_object)->y_speed = 0;
		return x_position;
	}
	OBJECT(group_object)->action = 0x18u;
	OBJECT(group_object)->step = 0u;
	OBJECT(group_object)->x_acceleration = 0;
	OBJECT(group_object)->x_speed = 0;
	OBJECT(group_object)->y_acceleration = 0;
	OBJECT(group_object)->y_speed = 0;
	return x_position;
}

/* Action 2, like action 1 but with animation 2. Takes action 32 when its health has run out. At step 0
   it probes the ground, snaps y, starts animation 2 and sets its velocity from angle and speed. Later
   steps probe the map and sprites: no ground gives action 6, a kind 3 platform edge gives action 22 or
   23 or a turn-around, and other tile kinds pick action 1, 38, a facing action or
   enemy_group_window_check_alt. */
void check_rider_map_sprite_landing(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint8_t angle = 0;
	uint16_t tile_kind_offset = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object_2 = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_tile_line, p_y_distance, p_y_position, &ignored, &ignored_2);
	if (OBJECT(object)->step == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_y_position = (*p_y_position & ~0xFFFFu) | x_position;
		fetch_x_offset_0_7 = *p_y_position;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_tile_line;
		if (ground_found == 0u)
		{
			reset_object_script_state(object);
			return;
		}
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->animation = 2u;
		OBJECT(object)->animation_flags = 0u;
		*p_tile_line = (*p_tile_line & ~0xFFu) | OBJECT(object)->angle;
		object_2 = object;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | OBJECT(object_2)->speed;
		ground_distance_0_7 = *p_y_distance;
		*p_y_position = set_sprite_direction_vector(*p_tile_line, *p_y_distance, object_2);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_y_position;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	y_position_3 = (uint16_t)tile_number;
	check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_tile_line;
	if (ground_found == 0u)
	{
		OBJECT(object)->action = 6u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 3u)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
		fetch_x_offset_0_7 = *p_y_position;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		y_position_3 = (uint16_t)(tile_number + 0x48u);
		check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_tile_line;
		if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
		{
			OBJECT(object)->action = 0x16u;
			OBJECT(object)->step = 0u;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			return;
		}
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_y_position = (*p_y_position & ~0xFFFFu) | x_position;
		fetch_x_offset_0_7 = *p_y_position;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_tile_line;
		if (ground_found == 0u)
		{
			reset_object_script_state(object);
			return;
		}
		if ((probe_tile_kind_0_15 & 0x200u) == 0u)
		{
			if ((probe_tile_kind_0_15 & 0x400u) != 0u)
			{
				OBJECT(object)->action = 9u;
				OBJECT(object)->step = 0u;
				OBJECT(object)->x_acceleration = 0;
				OBJECT(object)->x_speed = 0;
				OBJECT(object)->y_acceleration = 0;
				OBJECT(object)->y_speed = 0;
				return;
			}
			angle = (uint8_t)(0u - OBJECT(object)->angle);
			OBJECT(object)->angle = angle;
			OBJECT(object + 0x80u)->angle = angle;
			OBJECT(object + 0x100u)->angle = angle;
			OBJECT(object)->action = 2u;
			OBJECT(object)->step = 0u;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			return;
		}
		OBJECT(object)->action = 0x17u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return;
	}
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_y_position = (*p_y_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_y_position;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_tile_line;
	if (ground_found == 0u)
	{
		reset_object_script_state(object);
		return;
	}
	*p_tile_line = (*p_tile_line & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
	apply_offset_to_position(*p_tile_line, object, *p_target_slot);
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_y_distance;
	tile_kind_offset = (uint16_t)((uint32_t)(int8_t)probe_tile_kind_0_15 << 2);
	switch (tile_kind_offset)
	{
	case 20:
		reset_object_script_state(object);
		return;
	case 4:
		set_object_state_facing_right(object);
		return;
	case 8:
		set_object_state_facing_left(object);
		return;
	case 24:
		keep_object_action();
		return;
	case 0:
	case 28:
	case 36:
	case 40:
	case 44:
	case 48:
	case 52:
	case 56:
	case 60:
		set_object_state_one(object);
		return;
	case 32:
		set_object_state_38(object);
		return;
	case 12:
		*p_tile_line = (*p_tile_line & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
		set_object_state_from_flags(*p_tile_line, object);
		return;
	case 16:
		*p_tile_line = (*p_tile_line & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
		*p_y_position = enemy_group_window_check_alt(*p_tile_line, *p_y_position, tile_kind_offset, object);
		return;
	}
}

/* Sets the object's action to 23 when bit 0x200 of the flags is set, 9 when bit 0x400 is set, else 22,
   at step 0 with its accelerations and speeds cleared. */
void set_object_state_from_flags(uint16_t flags, uint32_t object)
{
	if ((flags & 0x200u) == 0u)
	{
		if ((flags & 0x400u) != 0u)
		{
			OBJECT(object)->action = 9u;
			OBJECT(object)->step = 0u;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			return;
		}
		OBJECT(object)->action = 0x16u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return;
	}
	OBJECT(object)->action = 0x17u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* The action 2 version of enemy_group_window_check: when the low five bits of x are 0x1E or more it
   rolls generate_random_seed; 0x20 to 0x3F gives action 23 if tile flag 0x200 is set, under 0x20 gives
   action 9 if flag 0x400 is set, and every other case runs update_group_window_facing. */
uint32_t enemy_group_window_check_alt(uint16_t flags, uint32_t x_position, uint32_t timer, uint32_t group)
{
	timer = (timer & ~0xFFu) | (uint8_t)(OBJECT(group)->x_fixed >> 16u);
	timer = timer & ~0xE0u;
	if ((uint8_t)timer < 0x1Eu)
		return update_group_window_facing(x_position, group);
	timer = generate_random_seed(timer);
	if ((uint8_t)timer >= 0x40u)
		return update_group_window_facing(x_position, group);
	if ((uint8_t)timer >= 0x20u)
	{
		if ((flags & 0x200u) == 0u)
			return update_group_window_facing(x_position, group);
		OBJECT(group)->action = 0x17u;
		OBJECT(group)->step = 0u;
		OBJECT(group)->x_acceleration = 0;
		OBJECT(group)->x_speed = 0;
		OBJECT(group)->y_acceleration = 0;
		OBJECT(group)->y_speed = 0;
		return x_position;
	}
	if ((flags & 0x400u) == 0u)
		return update_group_window_facing(x_position, group);
	OBJECT(group)->action = 9u;
	OBJECT(group)->step = 0u;
	OBJECT(group)->x_acceleration = 0;
	OBJECT(group)->x_speed = 0;
	OBJECT(group)->y_acceleration = 0;
	OBJECT(group)->y_speed = 0;
	return x_position;
}

/* Action 3, like action 1 but with animation 3 and a heading of 0x20 (negated when facing left). Takes
   action 32 when its health has run out. At step 0 it probes the ground, snaps y and starts moving;
   later steps probe below (retrying 8 higher) and switch the action by tile kind: reset to 7, the flag
   based actions, action 2, 38, or the facing refreshes for kinds 1 and 2. */
void rider_check_landing_target(uint16_t x_position, uint32_t y_position, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint16_t adjusted_probe_y = 0, x_high = 0, y_low = 0, y_position_2 = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object_2 = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position_2 = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position_2, y_position, object, p_collision_tile, p_collision_distance, p_updated_x_position, &ignored_2, &ignored);
	if (OBJECT(object)->step == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(y_position, object, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
		{
			reset_object_script_state(object);
			return;
		}
		OBJECT(object)->step++;
		*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_collision_distance;
		OBJECT(object)->animation = 3u;
		OBJECT(object)->animation_flags = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x20u;
		if ((int8_t)OBJECT(object)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		object_2 = object;
		*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | OBJECT(object_2)->speed;
		ground_distance_0_7 = *p_collision_distance;
		*p_updated_x_position = set_sprite_direction_vector(*p_collision_tile, *p_collision_distance, object_2);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	y_position_3 = (uint16_t)y_position;
	check_sprite_collision(y_position, object, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_3, &ignored, &ground_found, &ignored_3);
	if (ground_found && (uint8_t)*p_collision_tile == 3u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		x_high = probe_y_0_15 & 0xFFFFu;
		y_low = second_probe_x_0_15 & 0xFFFFu;
		y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_rider_landing_surface(x_position, x_high, y_low, y_position, object, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
		return;
	}
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_sprite_collision(y_position, object, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		adjusted_probe_y = (uint16_t)(probe_y_0_15 - 8u);
		probe_y_0_15 = adjusted_probe_y;
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_3 = adjusted_probe_y;
		check_sprite_collision(y_position, object, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
		{
			reset_object_script_state(object);
			return;
		}
		OBJECT(object)->y -= 8u;
	}
	*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_collision_distance;
	switch ((uint8_t)probe_tile_kind_0_15)
	{
	case 5:
		reset_object_script_state(object);
		return;
	case 3:
		*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
		set_object_state_from_direction(*p_collision_tile, object);
		return;
	case 4:
		set_object_state_two(object);
		return;
	case 6:
		keep_object_action();
		return;
	case 0:
	case 7:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		set_object_state_one(object);
		return;
	case 8:
		set_object_state_38(object);
		return;
	case 1:
		*p_updated_x_position = refresh_group_facing_right(*p_updated_x_position, object);
		return;
	case 2:
		*p_updated_x_position = refresh_group_facing_left(*p_updated_x_position, object);
		return;
	}
}

/* When the object faces right it runs refresh_group_window_facing; when it faces left it takes action 4
   at step 0 with its accelerations and speeds cleared. */
uint32_t refresh_group_facing_right(uint32_t x_position, uint32_t group)
{
	if ((int8_t)OBJECT(group)->angle >= 0)
		return refresh_group_window_facing(x_position, group);
	OBJECT(group)->action = 4u;
	OBJECT(group)->step = 0u;
	OBJECT(group)->x_acceleration = 0;
	OBJECT(group)->x_speed = 0;
	OBJECT(group)->y_acceleration = 0;
	OBJECT(group)->y_speed = 0;
	return x_position;
}

/* Just calls update_group_window_facing and returns its result. */
uint32_t refresh_group_window_facing(uint32_t x_position, uint32_t group_object)
{
	return update_group_window_facing(x_position, group_object);
}

/* When the object faces left it runs refresh_group_window_facing; when it faces right it takes action 4
   at step 0 with its accelerations and speeds cleared. */
uint32_t refresh_group_facing_left(uint32_t x_position, uint32_t group)
{
	if ((int8_t)OBJECT(group)->angle < 0)
		return refresh_group_window_facing(x_position, group);
	OBJECT(group)->action = 4u;
	OBJECT(group)->step = 0u;
	OBJECT(group)->x_acceleration = 0;
	OBJECT(group)->x_speed = 0;
	OBJECT(group)->y_acceleration = 0;
	OBJECT(group)->y_speed = 0;
	return x_position;
}

/* Action 4, like action 3 but with animation 4 and a heading of 0x60 (negated when facing left). Takes
   action 32 when its health has run out. At step 0 it probes the ground, snaps y and starts moving;
   later steps probe below (retrying 8 higher) and switch the action by tile kind: reset to 7, landing
   check, action 2, 1, 38, or the facing responses for kinds 1 and 2. */
void check_rider_map_collision(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint16_t adjusted_probe_y = 0, x_high = 0, y_low = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object_2 = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_collision_distance, p_updated_position, &ignored_2, &ignored);
	if (OBJECT(object)->step == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_updated_position = (*p_updated_position & ~0xFFFFu) | x_position;
		fetch_x_offset_0_7 = *p_updated_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_distance, p_updated_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
		{
			reset_object_script_state(object);
			return;
		}
		OBJECT(object)->step++;
		*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_collision_distance;
		OBJECT(object)->animation = 4u;
		OBJECT(object)->animation_flags = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x60u;
		if ((int8_t)OBJECT(object)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		object_2 = object;
		*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | OBJECT(object_2)->speed;
		ground_distance_0_7 = *p_collision_distance;
		*p_updated_position = set_sprite_direction_vector(*p_collision_tile, *p_collision_distance, object_2);
		return;
	}
	*p_updated_position = (*p_updated_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_updated_position;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	y_position_2 = (uint16_t)tile_number;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_distance, p_updated_position, &y_position_2, &ignored, &ground_found, &ignored_3);
	if (ground_found && (uint8_t)*p_collision_tile == 3u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		x_high = probe_y_0_15 & 0xFFFFu;
		y_low = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_rider_landing_surface(x_position, x_high, y_low, tile_number, object, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	}
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_updated_position = (*p_updated_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_updated_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_distance, p_updated_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		adjusted_probe_y = (uint16_t)(probe_y_0_15 - 8u);
		probe_y_0_15 = adjusted_probe_y;
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_updated_position = (*p_updated_position & ~0xFFFFu) | x_position;
		fetch_x_offset_0_7 = *p_updated_position;
		y_position_2 = adjusted_probe_y;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_distance, p_updated_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
		{
			reset_object_script_state(object);
			return;
		}
		OBJECT(object)->y -= 8u;
	}
	*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_collision_distance;
	switch ((uint8_t)probe_tile_kind_0_15)
	{
	case 5:
		reset_object_script_state(object);
		return;
	case 3:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		x_high = probe_y_0_15 & 0xFFFFu;
		y_low = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_rider_landing_surface(x_position, x_high, y_low, tile_number, object, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 4:
		set_object_state_two(object);
		return;
	case 6:
		keep_object_action();
		return;
	case 0:
	case 7:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		set_object_state_one(object);
		return;
	case 8:
		set_object_state_38(object);
		return;
	case 1:
		*p_updated_position = enter_action_three_if_facing_right(*p_updated_position, object);
		return;
	case 2:
		*p_updated_position = enter_action_three_if_facing_left(*p_updated_position, object);
		return;
	}
}

/* When the enemy faces left it runs the window facing refresh; when it faces right it takes action 3 at
   step 0 with its accelerations and speeds cleared. */
uint32_t enter_action_three_if_facing_right(uint32_t speed_data, uint32_t enemy)
{
	if ((int8_t)OBJECT(enemy)->angle < 0)
		return refresh_group_window_facing_alias(speed_data, enemy);
	OBJECT(enemy)->action = 3u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
	return speed_data;
}

/* When the enemy faces right it runs the window facing refresh; when it faces left it takes action 3 at
   step 0 with its accelerations and speeds cleared. */
uint32_t enter_action_three_if_facing_left(uint32_t speed_data, uint32_t enemy)
{
	if ((int8_t)OBJECT(enemy)->angle >= 0)
		return refresh_group_window_facing_alias(speed_data, enemy);
	OBJECT(enemy)->action = 3u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
	return speed_data;
}

/* Just calls update_group_window_facing and returns its result. */
uint32_t refresh_group_window_facing_alias(uint32_t x_position, uint32_t group_object)
{
	return update_group_window_facing(x_position, group_object);
}

/* Action 5, a jump. Takes action 32 when its health has run out, updates its parts' draw priority from
   the map with set_rider_part_priorities_from_map, then runs the handler for its step: 0
   launch_object_jump (the take-off), 1 check_group_window_response (the flight), 2
   check_collision_set_state (the landing). */
void check_rider_direction_collision(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint16_t distance = 0, speed = 0, tile_high = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
	switch (OBJECT(object)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		distance = probe_y_0_15 & 0xFFFFu;
		tile_high = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		launch_object_jump(x_position, distance, tile_high, tile_number, object, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		distance = probe_y_0_15 & 0xFFFFu;
		tile_high = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_group_window_response(x_position, distance, tile_high, tile_number, object, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		speed = probe_y_0_15 & 0xFFFFu;
		check_collision_set_state(x_position, speed, tile_number, object, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	}
}

/* Action 5 step 0, the take-off: probes the ground at its position (none resets it to action 7); on
   ground it steps on, snaps y, starts animation 5 and launches a jump with heading 8 (negated when
   facing left), y_acceleration -0x40 and an initial vertical speed of 0x640 when a second point 0x28
   further also hits ground, 0x540 when it does not. */
void launch_object_jump(uint16_t tile_low, uint16_t distance, uint16_t tile_high, uint32_t screen_x, uint32_t object, uint32_t *p_tile_result, uint32_t *p_distance_result, uint32_t *p_tile_high_result, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t ahead_probe_x = 0, object_2 = 0, y_position = 0;

	*p_tile_high_result = (*p_tile_high_result & ~0xFFFFu) | tile_low;
	fetch_x_offset_0_7 = *p_tile_high_result;
	y_position = distance;
	probe_tile_number_8_15 = screen_x;
	check_sprite_collision(screen_x, object, 0u, p_tile_result, p_distance_result, p_tile_high_result, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_result;
	if (ground_found == 0u)
	{
		reset_object_script_state(object);
		return;
	}
	OBJECT(object)->step++;
	*p_distance_result = (*p_distance_result & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_distance_result;
	OBJECT(object)->animation = 5u;
	OBJECT(object)->animation_flags = 0u;
	ahead_probe_x = tile_high;
	fetch_x_offset_0_7 = ahead_probe_x;
	y_position = (uint16_t)(screen_x + 0x28u);
	check_sprite_collision(screen_x, object, 0u, p_tile_result, p_distance_result, &ahead_probe_x, &y_position, p_target_slot, &ground_found, &ignored);
	if (ground_found)
	{
		*p_tile_result = (*p_tile_result & ~0xFFu) | 8u;
		if ((int8_t)OBJECT(object)->angle < 0)
			*p_tile_result = (*p_tile_result & ~0xFFu) | (uint8_t)(0u - *p_tile_result);
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = -0x40;
		*p_distance_result = (*p_distance_result & ~0xFFFFu) | 0x640u;
		ground_distance_0_7 = *p_distance_result;
		object_2 = object;
		*p_tile_high_result = set_sprite_direction_vector(*p_tile_result, *p_distance_result, object_2);
		return;
	}
	*p_tile_result = (*p_tile_result & ~0xFFu) | 8u;
	if ((int8_t)OBJECT(object)->angle < 0)
		*p_tile_result = (*p_tile_result & ~0xFFu) | (uint8_t)(0u - *p_tile_result);
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	*p_distance_result = (*p_distance_result & ~0xFFFFu) | 0x540u;
	ground_distance_0_7 = *p_distance_result;
	object_2 = object;
	*p_tile_high_result = set_sprite_direction_vector(*p_tile_result, *p_distance_result, object_2);
}

/* Action 5 step 1, the jump in flight: while the group is inside the window region it counts wait down,
   caps the fall speed, and while falling probes for ground: a kind 5 tile gives action 17, solid ground
   below lands it (y snapped, speeds cleared, steps on, bit 6 of flags set on the block two parts on),
   and on stage 4 under y 0x10 it takes set_object_state_32. */
void check_group_window_response(uint16_t tile_low, uint16_t distance, uint16_t tile_high, uint32_t screen_x, uint32_t object, uint32_t *p_tile_result, uint32_t *p_distance_result, uint32_t *p_tile_high_result, uint32_t *p_target_slot)
{
	uint32_t tile_high_result = *p_tile_high_result;
	uint32_t carry = 0, ignored_2 = 0;
	uint32_t ignored = 0, y_position = 0;
	uint16_t stack = 0;

	check_group_in_window(object, &tile_high_result, &ignored, &carry);
	if (carry && OBJECT(object)->wait != 0u)
		OBJECT(object)->wait--;
	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if (OBJECT(object)->y_speed < 0)
	{
		tile_high_result = tile_low;
		fetch_x_offset_0_7 = tile_high_result;
		y_position = 0x25u;
		probe_tile_number_8_15 = screen_x;
		check_sprite_collision(screen_x, object, 0u, p_tile_result, p_distance_result, &tile_high_result, &y_position, p_target_slot, &carry, &ignored_2);
		probe_tile_kind_0_15 = *p_tile_result;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 5u)
		{
			tile_high_result = tile_high;
			fetch_x_offset_0_7 = tile_high_result;
			y_position = (uint16_t)screen_x;
			probe_tile_number_8_15 = screen_x;
			check_sprite_collision(screen_x, object, 0u, p_tile_result, p_distance_result, &tile_high_result, &y_position, p_target_slot, &carry, &ignored_2);
			probe_tile_kind_0_15 = *p_tile_result;
			if (carry && (uint8_t)probe_tile_kind_0_15 == 3u)
				OBJECT(object)->x_speed = 0;
			if (stage_number != 4u || (int16_t)OBJECT(object)->y >= 0x10)
			{
				tile_high_result = tile_low;
				fetch_x_offset_0_7 = tile_high_result;
				y_position = distance;
				probe_tile_number_8_15 = screen_x;
				check_sprite_collision(screen_x, object, 0u, p_tile_result, p_distance_result, &tile_high_result, &y_position, p_target_slot, &carry, &ignored_2);
				probe_tile_kind_0_15 = *p_tile_result;
				if (carry && (uint8_t)probe_tile_kind_0_15 != 5u)
				{
					if ((uint8_t)probe_tile_kind_0_15 != 3u)
					{
						*p_distance_result = (*p_distance_result & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						OBJECT(object)->y += *p_distance_result;
						OBJECT(object)->x_acceleration = 0;
						OBJECT(object)->x_speed = 0;
						OBJECT(object)->y_acceleration = 0;
						OBJECT(object)->y_speed = 0;
						OBJECT(object)->step++;
						OBJECT(object + 0x100u)->flags |= 0x40u;
					}
					else
					{
						*p_distance_result = (*p_distance_result & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						stack = *p_distance_result;
						tile_high_result = tile_low;
						fetch_x_offset_0_7 = tile_high_result;
						y_position = (uint16_t)(distance - 8u);
						probe_tile_number_8_15 = screen_x;
						check_sprite_collision(screen_x, object, 0u, p_tile_result, p_distance_result, &tile_high_result, &y_position, p_target_slot, &carry, &ignored_2);
						probe_tile_kind_0_15 = *p_tile_result;
						if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
						{
							*p_distance_result = (*p_distance_result & ~0xFFFFu) | stack;
							ground_distance_0_7 = *p_distance_result;
							*p_distance_result = (*p_distance_result & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
							OBJECT(object)->y += *p_distance_result;
							OBJECT(object)->x_acceleration = 0;
							OBJECT(object)->x_speed = 0;
							OBJECT(object)->y_acceleration = 0;
							OBJECT(object)->y_speed = 0;
							OBJECT(object)->step++;
							OBJECT(object + 0x100u)->flags |= 0x40u;
						}
						else
						{
							*p_distance_result = (*p_distance_result & ~0xFFFFu) | stack;
							ground_distance_0_7 = *p_distance_result;
						}
					}
				}
			}
			else
				set_object_state_32(object);
		}
		else
		{
			*p_distance_result = (*p_distance_result & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_distance_result;
			set_object_state_seventeen(object);
		}
	}
	*p_tile_high_result = (*p_tile_high_result & 0xFFFF0000u) | (tile_high_result & 0xFFFFu);
}

/* Puts the object into action 32, the one an object takes when its health has run out: sets y to 0x10
   and bit 5 of flags, clears combat bits 6 and 7 and the hit kind nibble of combat_detail, stores a hit
   value built from its angle, and clears step, accelerations and speeds. */
void set_object_state_32(uint32_t object)
{
	OBJECT(object)->y = 0x10u;
	OBJECT(object)->flags |= 0x20u;
	OBJECT(object)->combat &= 0x3Fu;
	OBJECT(object)->combat_detail &= ~0xFu;
	OBJECT(object)->hit = (OBJECT(object)->angle & ~0xFu) | 1u;
	OBJECT(object)->action = 0x20u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Action 5 step 2, the landing: probes the ground; none resets the object to action 7, otherwise y is
   snapped to it and the tile kind picks the action: kind 5 resets to 7, kind 8 gives action 38, kind 4
   gives set_object_state_f, any other kind gives action 14. */
void check_collision_set_state(uint16_t angle, uint16_t speed, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t x_position = 0, y_position = 0;

	x_position = angle;
	fetch_x_offset_0_7 = x_position;
	y_position = speed;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &x_position, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		reset_object_script_state(object);
	else
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 5:
			reset_object_script_state(object);
			break;
		case 8:
			set_object_state_38(object);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_object_state_e(object);
			break;
		case 4:
			set_object_state_f(object);
			break;
		}
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
}

/* Sets the object's action to 14 at step 0 and zeroes its accelerations and speeds. */
void set_object_state_e(uint32_t object)
{
	OBJECT(object)->action = 0xEu;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's action to 15 and restarts its step, zeroing its speeds and accelerations. */
void set_object_state_f(uint32_t object)
{
	OBJECT(object)->action = 0xFu;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Action 22 handler: unless enter_state_20 takes the object over, refreshes its map direction, then by
   step runs the knock-back ground probe (0), the window check with the layer scroll shift (1) or the
   plain ground probe (2). */
void rider_map_knock_move(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t speed = 0, y_position = 0;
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
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		speed = probe_y_0_15 & 0xFFFFu;
		check_collision_knock_back(x_position, speed, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		move_and_check_window_collision(x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		move_and_check_sprite_collision(x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Probes the ground at the given offsets: a miss resets the object's script state; a hit snaps it to the
   ground, advances its step, starts animation 22 and throws it up at speed 1600, tilted slightly toward
   the way it faces. */
void check_collision_knock_back(uint16_t angle, uint16_t speed, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t object_2 = 0, y_position = 0;

	*p_x_position = (*p_x_position & ~0xFFFFu) | angle;
	fetch_x_offset_0_7 = *p_x_position;
	y_position = speed;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_x_position, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		reset_object_script_state(object);
		return;
	}
	OBJECT(object)->step++;
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_y_distance;
	OBJECT(object)->animation = 0x16u;
	OBJECT(object)->animation_flags = 0u;
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | 8u;
	if ((int8_t)OBJECT(object)->angle < 0)
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x640u;
	ground_distance_0_7 = *p_y_distance;
	object_2 = object;
	*p_x_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
}

/* Shifts the group with the layer scroll, then runs check_group_window_response: wait counts down inside
   the window and the ground probes land the object, set action 17 or set action 32. */
void move_and_check_window_collision(uint16_t tile_low, uint32_t tile_high, uint32_t object, uint32_t *p_tile_result, uint32_t *p_distance_result, uint32_t *p_tile_high_result, uint32_t *p_target_slot)
{
	uint16_t distance = 0, tile_high_2 = 0;

	shift_group_sprite_with_layer_scroll(object);
	tile_low = (tile_low & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	distance = probe_y_0_15 & 0xFFFFu;
	tile_high_2 = second_probe_x_0_15 & 0xFFFFu;
	tile_high = (tile_high & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	check_group_window_response(tile_low, distance, tile_high_2, tile_high, object, p_tile_result, p_distance_result, p_tile_high_result, p_target_slot);
}

/* Unless flags bit 6 is set on the group's third block, shifts that block's sprite position by this
   frame's scroll of the object's layer: layer A, or layer B when contact_mask bit 5 is set. */
void shift_group_sprite_with_layer_scroll(uint32_t object)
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

/* Runs the ground probe of check_collision_set_state with the offsets the caller left: a miss resets the
   object's script state, a hit sets its action by the kind of tile found. */
void move_and_check_sprite_collision(uint16_t tile_low, uint32_t tile_high, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint16_t speed = 0;

	tile_low = (tile_low & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	speed = probe_y_0_15 & 0xFFFFu;
	check_collision_set_state(tile_low, speed, tile_high, object, p_collision_tile, p_y_distance, p_x_position, p_target_slot);
}

/* Action 6 handler: unless enter_state_20 takes the object over, refreshes its map direction, then by
   step runs the aimed knock probe (0), the ground-ahead fall check (1) or the front probe (2). */
void rider_aimed_knock_ground(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t alternate_angle = 0, center_x_offset = 0, right_x_offset = 0, speed = 0, y_offset = 0, y_position = 0;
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
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		speed = probe_y_0_15 & 0xFFFFu;
		alternate_angle = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_collision_aimed_knock(x_position, speed, alternate_angle, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		right_x_offset = probe_y_0_15 & 0xFFFFu;
		center_x_offset = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_enemy_ground_ahead(x_position, right_x_offset, center_x_offset, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_offset = probe_y_0_15 & 0xFFFFu;
		check_enemy_front_collision(x_position, y_offset, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Probes the ground: a miss resets the object's script state; a hit snaps it to the ground, advances its
   step, starts animation 6 and throws it up tilted toward its facing. On stage 4, in some ranges of
   layer_a_progress, a second probe picks a wider, faster throw when it finds no ground. */
void check_collision_aimed_knock(uint16_t angle, uint16_t speed, uint16_t alternate_angle, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t alternate_angle_offset = 0, object_2 = 0, y_position = 0;

	*p_x_position = (*p_x_position & ~0xFFFFu) | angle;
	fetch_x_offset_0_7 = *p_x_position;
	y_position = speed;
	probe_tile_number_8_15 = tile_number;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_x_position, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		reset_object_script_state(object);
		return;
	}
	OBJECT(object)->step++;
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_y_distance;
	OBJECT(object)->animation = 6u;
	OBJECT(object)->animation_flags = 0u;
	if (stage_number != 4u || layer_a_progress < 0x520u || (layer_a_progress < 0x680u && layer_a_progress >= 0x5C0u))
	{
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0xCu;
		if ((int8_t)OBJECT(object)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = -0x40;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x380u;
		ground_distance_0_7 = *p_y_distance;
		object_2 = object;
		*p_x_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
		return;
	}
	alternate_angle_offset = alternate_angle;
	fetch_x_offset_0_7 = alternate_angle_offset;
	y_position = (uint16_t)(tile_number - 0x20u);
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &alternate_angle_offset, &y_position, p_target_slot, &ground_found, &ignored);
	if (ground_found == 0u)
	{
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x20u;
		if ((int8_t)OBJECT(object)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = -0x40;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x4C0u;
		ground_distance_0_7 = *p_y_distance;
		object_2 = object;
		*p_x_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0xCu;
	if ((int8_t)OBJECT(object)->angle < 0)
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x380u;
	ground_distance_0_7 = *p_y_distance;
	object_2 = object;
	*p_x_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
}

/* Counts wait down while the object is inside the window and clamps its fall speed; while it falls it
   probes below: a kind 5 floor gives action 17, another floor lands it (snaps y, zeroes speeds, advances
   step), and on stage 4 dropping below y 16 gives action 32. */
void check_enemy_ground_ahead(uint16_t left_x_offset, uint16_t right_x_offset, uint16_t center_x_offset, uint32_t map_tile_base, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_tile_line, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t y_position = *p_y_position;
	uint32_t carry = 0, ignored_2 = 0;
	uint32_t ignored = 0, y_position_2 = 0;
	uint16_t stack = 0;

	check_group_in_window(object, &y_position, &ignored, &carry);
	if (carry && OBJECT(object)->wait != 0u)
		OBJECT(object)->wait--;
	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if (OBJECT(object)->y_speed < 0)
	{
		y_position = left_x_offset;
		fetch_x_offset_0_7 = y_position;
		y_position_2 = 0x25u;
		probe_tile_number_8_15 = map_tile_base;
		check_sprite_collision(map_tile_base, object, 0u, p_collision_tile, p_tile_line, &y_position, &y_position_2, p_target_slot, &carry, &ignored_2);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 5u)
		{
			y_position = center_x_offset;
			fetch_x_offset_0_7 = y_position;
			y_position_2 = (uint16_t)map_tile_base;
			probe_tile_number_8_15 = map_tile_base;
			check_sprite_collision(map_tile_base, object, 0u, p_collision_tile, p_tile_line, &y_position, &y_position_2, p_target_slot, &carry, &ignored_2);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (carry && (uint8_t)probe_tile_kind_0_15 == 3u)
				OBJECT(object)->x_speed = 0;
			if (stage_number != 4u || (int16_t)OBJECT(object)->y >= 0x10)
			{
				y_position = left_x_offset;
				fetch_x_offset_0_7 = y_position;
				y_position_2 = right_x_offset;
				probe_tile_number_8_15 = map_tile_base;
				check_sprite_collision(map_tile_base, object, 0u, p_collision_tile, p_tile_line, &y_position, &y_position_2, p_target_slot, &carry, &ignored_2);
				probe_tile_kind_0_15 = *p_collision_tile;
				if (carry && (uint8_t)probe_tile_kind_0_15 != 5u)
				{
					if ((uint8_t)probe_tile_kind_0_15 != 3u)
					{
						*p_tile_line = (*p_tile_line & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						OBJECT(object)->y += *p_tile_line;
						OBJECT(object)->x_acceleration = 0;
						OBJECT(object)->x_speed = 0;
						OBJECT(object)->y_acceleration = 0;
						OBJECT(object)->y_speed = 0;
						OBJECT(object)->step++;
					}
					else
					{
						*p_tile_line = (*p_tile_line & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						stack = *p_tile_line;
						y_position = left_x_offset;
						fetch_x_offset_0_7 = y_position;
						y_position_2 = (uint16_t)(right_x_offset - 8u);
						probe_tile_number_8_15 = map_tile_base;
						check_sprite_collision(map_tile_base, object, 0u, p_collision_tile, p_tile_line, &y_position, &y_position_2, p_target_slot, &carry, &ignored_2);
						probe_tile_kind_0_15 = *p_collision_tile;
						if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
						{
							*p_tile_line = (*p_tile_line & ~0xFFFFu) | stack;
							ground_distance_0_7 = *p_tile_line;
							*p_tile_line = (*p_tile_line & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
							OBJECT(object)->y += *p_tile_line;
							OBJECT(object)->x_acceleration = 0;
							OBJECT(object)->x_speed = 0;
							OBJECT(object)->y_acceleration = 0;
							OBJECT(object)->y_speed = 0;
							OBJECT(object)->step++;
						}
						else
						{
							*p_tile_line = (*p_tile_line & ~0xFFFFu) | stack;
							ground_distance_0_7 = *p_tile_line;
						}
					}
				}
			}
			else
				set_object_state_32(object);
		}
		else
		{
			*p_tile_line = (*p_tile_line & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_tile_line;
			set_object_state_seventeen(object);
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Probes the ground at the given offsets: a miss resets the object's script state; a hit snaps it to the
   ground and sets its action by tile kind: kind 5 resets the script state, 8 gives action 38, 4 action
   15 and any other kind action 14. */
void check_enemy_front_collision(uint16_t x_offset, uint16_t y_offset, uint32_t map_tile_base, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_tile_line, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t y_position = 0, y_position_2 = 0;

	y_position = x_offset;
	fetch_x_offset_0_7 = y_position;
	y_position_2 = y_offset;
	check_sprite_collision(map_tile_base, object, 0u, p_collision_tile, p_tile_line, &y_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		reset_object_script_state(object);
	else
	{
		*p_tile_line = (*p_tile_line & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_tile_line;
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 5:
			reset_object_script_state(object);
			break;
		case 8:
			set_object_state_38(object);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_object_state_e(object);
			break;
		case 4:
			set_object_state_f(object);
			break;
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Action 7 handler, the fall after a script reset: unless enter_state_20 takes the object over,
   refreshes its map direction, then by step runs start_object_fall (0), check_landing_from_above (1) or
   check_object_head_collision (2). */
void rider_landing_head_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		switch (OBJECT(object)->step)
		{
		case 0:
			start_object_fall_with_animation_seven(object);
			break;
		case 1:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			check_landing_from_above(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
			break;
		case 2:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			check_object_head_collision(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
			break;
		}
	}
}

/* Advances the object's step, starts animation 7, zeroes its x speed, x acceleration and y speed and
   turns gravity on through y_acceleration. */
void start_object_fall_with_animation_seven(uint32_t object)
{
	OBJECT(object)->step++;
	OBJECT(object)->animation = 7u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_speed = 0;
	OBJECT(object)->y_acceleration = -0x40;
}

/* Clamps the fall speed, then probes below the object: a kind 5 tile snaps it to the ground and gives
   action 17; any other floor snaps it, stops it and advances its step. */
void check_landing_from_above(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t collision_x = 0, y_position_2 = 0;

	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	collision_x = x_position;
	fetch_x_offset_0_7 = collision_x;
	y_position_2 = 0x25u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_x, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 != 5u)
	{
		collision_x = x_position;
		fetch_x_offset_0_7 = collision_x;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_x, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found && (uint8_t)probe_tile_kind_0_15 != 5u)
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_y_distance;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			OBJECT(object)->step++;
		}
	}
	else
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		set_object_state_seventeen(object);
	}
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (collision_x & 0xFFFFu);
}

/* Probes the ground at the given offsets: a miss resets the object's script state; a hit snaps it to the
   ground and sets its action by tile kind: kind 5 resets the script state, 8 gives action 38, 4 action
   15 and any other kind action 14. */
void check_object_head_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t collision_x = 0, y_position_2 = 0;

	collision_x = x_position;
	fetch_x_offset_0_7 = collision_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_x, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		reset_object_script_state(object);
	else
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 5:
			reset_object_script_state(object);
			break;
		case 8:
			set_object_state_38(object);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_object_state_e(object);
			break;
		case 4:
			set_object_state_f(object);
			break;
		}
	}
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (collision_x & 0xFFFFu);
}

/* Action 8 handler: unless enter_state_20 takes the object over, runs the routine for its step: ground
   probe with animation 8 (0), directional probe (1), landing check (2), group colour update (3), low
   probe (4), upward launch (5), fall check (6) or landing action switch (7). */
void run_rider_script_state_machine(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_direction_vector, uint32_t *p_target_slot)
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
		rider_script_collision_step(x_position, y_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		rider_directional_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		check_rider_landing(x_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	case 3:
		*p_direction_vector = update_group_sprite_frame(*p_direction_vector, rider);
		return;
	case 4:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		check_object_low_collision(x_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	case 5:
		launch_group_upward(rider, p_speed, p_direction_vector);
		return;
	case 6:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_rider_dismount(x_position, y_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	case 7:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_rider_landing_on_mount(x_position, y_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	}
}

/* Refreshes the map direction and probes the ground: a miss resets the object's script state; a hit
   advances its step, snaps y, starts animation 8 and sets draw_order 16 on its three blocks. */
void rider_script_collision_step(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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
		reset_object_script_state(object);
	else
	{
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->animation = 8u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->draw_order = 0x10u;
		OBJECT(object + 0x80u)->draw_order = 0x10u;
		OBJECT(object + 0x100u)->draw_order = 0x10u;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Refreshes the map direction and probes the ground. On a hit it snaps y and, once animation_flags bit 2
   is set, clears it, advances step and launches the object straight up at speed 1152 with no gravity; on
   a miss it sets flags bit 6 on the third block and drops the object into action 7. */
void rider_directional_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint32_t ignored = 0, object_2 = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_2);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found)
	{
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
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = 0;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x480u;
		ground_distance_0_7 = *p_y_distance;
		object_2 = object;
		*p_updated_x_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
		return;
	}
	OBJECT(object + 0x100u)->flags |= 0x40u;
	OBJECT(object)->action = 7u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Refreshes the map direction and probes the ground at two heights (56, then 24); a floor that is not
   kind 3 at either advances the object's step and turns gravity on through y_acceleration. */
void check_rider_landing(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = 0x38u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 3u)
	{
		updated_x_position = x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = 0x18u;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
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
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Sets colour bit 5 and clears bit 6 on the group's flagged blocks through reset_part_priorities, and
   once the object is falling (negative y_speed) advances its step and clears animation_flags bit 2 on
   its first two blocks. */
uint32_t update_group_sprite_frame(uint32_t count, uint32_t group_object)
{
	count = reset_part_priorities(count, group_object);
	if ((int8_t)(uint8_t)(OBJECT(group_object)->y_speed >> 8u) < 0)
	{
		OBJECT(group_object)->step++;
		OBJECT(group_object)->animation_flags &= ~4u;
		OBJECT(group_object + 0x80u)->animation_flags &= ~4u;
	}
	return count;
}

/* Probes the ground at height 24: on a hit it snaps y, then a kind 5 tile gives action 17, while any
   other floor zeroes the speeds, clears animation_flags bit 2 on the first two blocks and advances the
   step. */
void check_object_low_collision(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t collision_x = 0, y_position = 0;

	collision_x = x_position;
	fetch_x_offset_0_7 = collision_x;
	y_position = 0x18u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_x, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		if ((uint8_t)probe_tile_kind_0_15 == 5u)
			set_object_state_seventeen(object);
		else
		{
			OBJECT(object)->step++;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			OBJECT(object)->animation_flags &= ~4u;
			OBJECT(object + 0x80u)->animation_flags &= ~4u;
		}
	}
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (collision_x & 0xFFFFu);
}

/* Once animation_flags bit 2 is set, advances the object's step, turns gravity on through y_acceleration
   and launches it straight up at speed 1216. */
void launch_group_upward(uint32_t group_object, uint32_t *p_speed, uint32_t *p_result)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;
	uint32_t object = 0;

	if ((OBJECT(group_object)->animation_flags & 4u) == 0u)
		return;
	OBJECT(group_object)->step++;
	direction = 0u;
	OBJECT(group_object)->x_acceleration = 0;
	OBJECT(group_object)->y_acceleration = -0x40;
	speed = 0x4C0u;
	ground_distance_0_7 = 0x4C0u;
	object = group_object;
	*p_result = set_sprite_direction_vector(direction, speed, object);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Clamps the fall speed. While the object rises it only sets the group's colour bits; once it falls it
   sets draw_order 8 on its three blocks and probes the ground: a hit snaps y, stops the object, advances
   its step and clears animation_flags bit 2. */
void check_rider_dismount(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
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
		if (ground_found)
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_y_distance;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			OBJECT(object)->step++;
			OBJECT(object)->animation_flags &= ~4u;
			OBJECT(object + 0x80u)->animation_flags &= ~4u;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Probes the ground: a miss resets the object's script state; a hit waits for animation_flags bit 2,
   snaps y and sets the action by tile kind: 5 resets the script state, 3 uses the direction, 1 and 2
   face right or left, 4 gives action 2, 8 action 38, 6 changes nothing and others action 1. */
void check_rider_landing_on_mount(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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
		reset_object_script_state(object);
	else if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 5:
			reset_object_script_state(object);
			break;
		case 3:
			*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
			set_object_state_from_direction(*p_collision_tile, object);
			break;
		case 1:
			set_object_state_facing_right(object);
			break;
		case 2:
			set_object_state_facing_left(object);
			break;
		case 4:
			set_object_state_two(object);
			break;
		case 6:
			keep_object_action();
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
			set_object_state_one(object);
			break;
		case 8:
			set_object_state_38(object);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Action 23 handler: unless enter_state_20 takes the object over, runs the routine for its step: ground
   probe with animation 23 (0), then with the layer scroll shift the directional probe (1), landing check
   (2), colour update (3), low probe (4) or upward launch (5), and the fall check (6) or landing action
   switch (7). */
void dispatch_rider_phase_a(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_animation_frame, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	switch (OBJECT(object)->step)
	{
	case 6:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_rider_dismount(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 7:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_rider_landing_on_mount(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_rider_phase_platform(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 1:
		move_rider_and_check_collision(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 2:
		update_rider_movement_step(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 3:
		*p_animation_frame = move_and_animate_group(*p_animation_frame, object);
		return;
	case 4:
		move_and_check_low_collision(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 5:
		move_group_launching_upward(object, p_speed, p_animation_frame);
		return;
	}
}

/* Refreshes the map direction and probes the ground: a miss resets the object's script state; a hit
   advances its step, snaps y, starts animation 23 and sets draw_order 16 on its three blocks. */
void check_rider_phase_platform(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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
		reset_object_script_state(object);
	else
	{
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->animation = 0x17u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->draw_order = 0x10u;
		OBJECT(object + 0x80u)->draw_order = 0x10u;
		OBJECT(object + 0x100u)->draw_order = 0x10u;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Shifts the group with the layer scroll, then runs the ground probe of rider_directional_collision. */
void move_rider_and_check_collision(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_direction_vector, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	shift_group_sprite_with_layer_scroll(rider);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	rider_directional_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
}

/* Shifts the group with the layer scroll, then runs the two-height ground probe of check_rider_landing. */
void update_rider_movement_step(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	shift_group_sprite_with_layer_scroll(rider);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	check_rider_landing(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Shifts the group with the layer scroll, then runs update_group_sprite_frame and returns its result. */
uint32_t move_and_animate_group(uint32_t count, uint32_t group_object)
{
	shift_group_sprite_with_layer_scroll(group_object);
	return update_group_sprite_frame(count, group_object);
}

/* Shifts the group with the layer scroll, then runs the low ground probe of check_object_low_collision. */
void move_and_check_low_collision(uint16_t tile_low, uint32_t tile_high, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	shift_group_sprite_with_layer_scroll(object);
	tile_low = (tile_low & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	check_object_low_collision(tile_low, tile_high, object, p_collision_tile, p_y_distance, p_collision_x, p_target_slot);
}

/* Shifts the group with the layer scroll, then runs launch_group_upward. */
void move_group_launching_upward(uint32_t group_object, uint32_t *p_speed, uint32_t *p_direction_result)
{
	shift_group_sprite_with_layer_scroll(group_object);
	launch_group_upward(group_object, p_speed, p_direction_result);
}

/* Action 9 handler: unless enter_state_20 takes the object over, runs the routine for its step: ground
   probe with animation 9 (0), launch wait (1), jump fall check (2) or landing action switch (3). */
void dispatch_rider_contact_state(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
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
		check_rider_map_and_sprite_hit(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_rider_hit_and_set_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_rider_climb_progress(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 3:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_rider_hit_and_switch_state(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
}

/* Refreshes the map direction and probes the ground: a miss resets the object's script state; a hit
   advances its step, snaps y, starts animation 9 and sets draw_order 16 on its three blocks. */
void check_rider_map_and_sprite_hit(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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
		reset_object_script_state(object);
	else
	{
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->animation = 9u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->draw_order = 0x10u;
		OBJECT(object + 0x80u)->draw_order = 0x10u;
		OBJECT(object + 0x100u)->draw_order = 0x10u;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Refreshes the map direction and probes the ground: a miss resets the script state; a hit snaps y and,
   once animation_flags bit 2 is set, advances step, keeps its starting height in action_time_byte and
   launches the object straight up at speed 1152 with gravity. */
void check_rider_hit_and_set_direction(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint32_t ignored = 0, object_2 = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_2);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		reset_object_script_state(object);
	else
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		if ((OBJECT(object)->animation_flags & 4u) != 0u)
		{
			OBJECT(object)->step++;
			OBJECT(object)->animation_flags &= ~4u;
			OBJECT(object + 0x80u)->animation_flags &= ~4u;
			OBJECT(object)->action_time_byte = m68k_shift(M68K_ROR, (uint16_t)(OBJECT(object)->y - 0x10u), 4u, 0u, 16);
			*p_collision_tile &= ~0xFFu;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->y_acceleration = -0x40;
			*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x480u;
			ground_distance_0_7 = *p_y_distance;
			object_2 = object;
			*p_updated_x_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
		}
	}
}

/* Clamps the fall speed. While the object rises it only refreshes the map direction; while it falls
   above its starting height it sets the group's colour bits; below it, it probes the ground and a floor
   that is not kind 5 stops it, advances its step and sets draw_order 32 on its three blocks. */
void check_rider_climb_progress(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) >= 0)
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	else if (OBJECT(object)->action_time_byte <= (uint8_t)m68k_shift(M68K_ROR, OBJECT(object)->y, 4u, 0u, 16))
		updated_x_position = reset_part_priorities(updated_x_position, object);
	else
	{
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		updated_x_position = x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found && (uint8_t)probe_tile_kind_0_15 != 5u)
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_y_distance;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			OBJECT(object)->step++;
			OBJECT(object)->draw_order = 0x20u;
			OBJECT(object + 0x80u)->draw_order = 0x20u;
			OBJECT(object + 0x100u)->draw_order = 0x20u;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Probes the ground at the given offsets: a miss resets the object's script state; a hit snaps it to the
   ground and sets its action by tile kind: kind 5 resets the script state, 8 gives action 38, 4 action
   15 and any other kind action 14. */
void check_rider_hit_and_switch_state(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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
		reset_object_script_state(object);
	else
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 5:
			reset_object_script_state(object);
			break;
		case 8:
			set_object_state_38(object);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_object_state_e(object);
			break;
		case 4:
			set_object_state_f(object);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Action 14 handler: unless enter_state_20 takes the object over, refreshes the map animations, then by
   step runs the stationary ground probe with animation 14 (0) or the animation-gated landing check (1). */
void update_rider_ground_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
		switch (OBJECT(object)->step)
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			check_object_ground_collision(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_collision_x, p_target_slot);
			break;
		case 1:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			check_rider_script_collision(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_collision_x, p_target_slot);
			break;
		}
	}
}

/* Zeroes the object's speeds and accelerations and probes the ground: a miss resets its script state; a
   hit carries it with a moving platform (apply_offset_to_position), advances its step, snaps y and
   starts animation 14. */
void check_object_ground_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t collision_x = 0, y_position_2 = 0;

	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	collision_x = x_position;
	fetch_x_offset_0_7 = collision_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_x, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		reset_object_script_state(object);
	else
	{
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position(*p_collision_tile, object, *p_target_slot);
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->animation = 0xEu;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (collision_x & 0xFFFFu);
}

/* Probes the ground with the platform offset applied, then once animation_flags bit 2 is set probes
   again: a miss resets the script state; a hit snaps y and sets the action by tile kind (5 resets, 3
   runs check_rider_landing_surface, 1 and 2 face right or left, 4 gives action 2, 8 action 38, 6
   nothing, others action 1). */
void check_rider_script_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint16_t y_low = 0;
	uint32_t updated_x_position = 0, y_position_2 = 0;

	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		updated_x_position = x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
			reset_object_script_state(object);
		else
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_y_distance;
			switch ((uint8_t)probe_tile_kind_0_15)
			{
			case 5:
				reset_object_script_state(object);
				break;
			case 3:
				y_low = second_probe_x_0_15 & 0xFFFFu;
				tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				check_rider_landing_surface(x_position, y_position, y_low, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
				break;
			case 1:
				set_object_state_facing_right(object);
				break;
			case 2:
				set_object_state_facing_left(object);
				break;
			case 4:
				set_object_state_two(object);
				break;
			case 6:
				keep_object_action();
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
				set_object_state_one(object);
				break;
			case 8:
				set_object_state_38(object);
				break;
			}
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Action 15 handler: unless enter_state_20 takes the object over, refreshes the map animations, then by
   step runs the stationary ground probe with animation 15 (0) or the third block's animation-gated
   landing check (1). */
void update_rider_ground_ahead(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_collision_x, &ignored, p_target_slot);
		switch (OBJECT(object)->step)
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			check_ground_ahead_for_enemy(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_collision_x, p_target_slot);
			break;
		case 1:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			check_rider_secondary_collision(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_collision_x, p_target_slot);
			break;
		}
	}
}

/* Zeroes the object's speeds and accelerations and probes the ground: a miss resets its script state; a
   hit advances its step, snaps y and starts animation 15. */
void check_ground_ahead_for_enemy(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t target_x_position = 0, y_position_2 = 0;

	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
	target_x_position = x_position;
	fetch_x_offset_0_7 = target_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &target_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		reset_object_script_state(enemy);
	else
	{
		OBJECT(enemy)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->y += *p_y_distance;
		OBJECT(enemy)->animation = 0xFu;
		OBJECT(enemy)->animation_flags = 0u;
	}
	*p_target_x_position = (*p_target_x_position & 0xFFFF0000u) | (target_x_position & 0xFFFFu);
}

/* Once animation_flags bit 2 is set on the group's third block, probes the ground: a miss resets the
   script state; a hit snaps y and sets the action by tile kind (5 resets, 3 runs
   check_rider_landing_surface, 1 and 2 face right or left, 4 gives action 2, 8 action 38, 6 nothing,
   others action 1). */
void check_rider_secondary_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t updated_x_position = *p_updated_x_position;
	uint32_t ground_found = 0, ignored = 0;
	uint16_t y_low = 0;
	uint32_t y_position_2 = 0;

	if ((OBJECT(object + 0x100u)->animation_flags & 4u) != 0u)
	{
		updated_x_position = x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
			reset_object_script_state(object);
		else
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_y_distance;
			switch ((uint8_t)probe_tile_kind_0_15)
			{
			case 5:
				reset_object_script_state(object);
				break;
			case 3:
				y_low = second_probe_x_0_15 & 0xFFFFu;
				tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				check_rider_landing_surface(x_position, y_position, y_low, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
				break;
			case 1:
				set_object_state_facing_right(object);
				break;
			case 2:
				set_object_state_facing_left(object);
				break;
			case 4:
				set_object_state_two(object);
				break;
			case 6:
				keep_object_action();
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
				set_object_state_one(object);
				break;
			case 8:
				set_object_state_38(object);
				break;
			}
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Action 16 handler: unless enter_state_20 takes the object over, runs the routine for its step:
   choosing a random target column (0), waiting for its x to reach that column and launching (1), the
   airborne landing check (2) or the landing action switch (3). */
void dispatch_rider_phase_b(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_animation_frame, uint32_t *p_target_slot)
{
	uint16_t step_shifted_index = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	step_shifted_index = (uint16_t)((uint32_t)(int8_t)OBJECT(object)->step << 2);
	switch (step_shifted_index)
	{
	case 0:
		pick_random_launch_column(x_position, tile_number, step_shifted_index, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 4:
		update_rider_direction_launch_check(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 8:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_speed_and_landing(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 12:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_collision_transition(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	}
}

/* Picks a random target column from 12 to 19 into action_time_byte, then runs
   update_rider_map_direction_step. */
void pick_random_launch_column(uint8_t x_position, uint32_t tile_number, uint32_t random_seed, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	random_seed = generate_random_seed(random_seed);
	OBJECT(rider)->action_time_byte = ((random_seed & 0x70u) + 0xC0u) >> 4;
	update_rider_map_direction_step(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Refreshes the map direction, advances the object's step, starts animation 16 and sets draw_order 4 on
   its three blocks. */
void update_rider_map_direction_step(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_collision_x, p_target_slot);
	OBJECT(object)->step++;
	OBJECT(object)->animation = 0x10u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->draw_order = 4u;
	OBJECT(object + 0x80u)->draw_order = 4u;
	OBJECT(object + 0x100u)->draw_order = 4u;
}

/* Refreshes the map direction; with action_time_byte 0 it launches the high jump, otherwise it waits
   until the object's x divided by 16 equals action_time_byte and then turns the group toward the screen
   center. */
void update_rider_direction_launch_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_collision_x, p_target_slot);
	if (OBJECT(object)->action_time_byte == 0u)
		launch_group_high_jump(object, p_speed, p_collision_x);
	else if ((uint8_t)(OBJECT(object)->x >> 4) == OBJECT(object)->action_time_byte)
		turn_group_toward_center_and_launch(object, p_speed, p_collision_x);
}

/* Clears action_time_byte, turns all three blocks toward the middle of the screen (right when x is under
   256, else left), clears animation_flags bit 2 on the first two and runs launch_group_high_jump, which
   waits until the animation sets that bit again. */
void turn_group_toward_center_and_launch(uint32_t group_object, uint32_t *p_speed, uint32_t *p_direction_result)
{
	uint8_t angle = 0;

	OBJECT(group_object)->action_time_byte = 0u;
	angle = 0xC0u;
	if (OBJECT(group_object)->x < 0x100u)
		angle = 0x40u;
	OBJECT(group_object)->angle = angle;
	OBJECT(group_object + 0x80u)->angle = angle;
	OBJECT(group_object + 0x100u)->angle = angle;
	OBJECT(group_object)->animation_flags &= ~4u;
	OBJECT(group_object + 0x80u)->animation_flags &= ~4u;
	launch_group_high_jump(group_object, p_speed, p_direction_result);
}

/* Once animation_flags bit 2 is set, clears it on the first two blocks, advances the object's step,
   turns gravity on through y_acceleration and launches it straight up at speed 1600. */
void launch_group_high_jump(uint32_t group_object, uint32_t *p_speed, uint32_t *p_result)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;
	uint32_t object = 0;

	if ((OBJECT(group_object)->animation_flags & 4u) == 0u)
		return;
	OBJECT(group_object)->step++;
	OBJECT(group_object)->animation_flags &= ~4u;
	OBJECT(group_object + 0x80u)->animation_flags &= ~4u;
	direction = 0u;
	OBJECT(group_object)->x_acceleration = 0;
	OBJECT(group_object)->y_acceleration = -0x40;
	speed = 0x640u;
	ground_distance_0_7 = 0x640u;
	object = group_object;
	*p_result = set_sprite_direction_vector(direction, speed, object);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Clamps the fall speed and refreshes the map direction; while the object falls at y 208 or lower it
   probes the ground and a hit snaps y, stops it, advances its step and sets draw_order 8 on its three
   blocks. */
void update_rider_speed_and_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t collision_x_offset = 0, y_position_2 = 0;

	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_speed, &collision_x_offset, p_target_slot);
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) < 0 && OBJECT(object)->y <= 0xD0u)
	{
		collision_x_offset = x_position;
		fetch_x_offset_0_7 = collision_x_offset;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_speed, &collision_x_offset, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found)
		{
			*p_speed = (*p_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_speed;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			OBJECT(object)->step++;
			OBJECT(object)->draw_order = 8u;
			OBJECT(object + 0x80u)->draw_order = 8u;
			OBJECT(object + 0x100u)->draw_order = 8u;
		}
	}
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (collision_x_offset & 0xFFFFu);
}

/* Probes the ground at the given offsets: a miss resets the object's script state; a hit snaps it to the
   ground and sets its action by tile kind: kind 5 resets the script state, 8 gives action 38, 4 action
   15 and any other kind action 14. */
void update_rider_collision_transition(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint32_t collision_x = 0, ignored = 0, ignored_2 = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_speed, &ignored, &ignored_2);
	collision_x = x_position;
	fetch_x_offset_0_7 = collision_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_speed, &collision_x, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
		reset_object_script_state(object);
	else
	{
		*p_speed = (*p_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_speed;
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 5:
			reset_object_script_state(object);
			break;
		case 8:
			set_object_state_38(object);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_object_state_e(object);
			break;
		case 4:
			set_object_state_f(object);
			break;
		}
	}
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (collision_x & 0xFFFFu);
}

/* Action 19 handler: unless enter_state_20 takes the object over, runs the routine for its step: arming
   the turn toward the center (0), launching (1), the airborne landing check (2) or the landing action
   switch (3). */
void dispatch_rider_phase_c(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_animation_frame, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	switch (OBJECT(object)->step)
	{
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_speed_and_landing(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 3:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_collision_transition(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 0:
		arm_center_facing_launch(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 1:
		update_rider_map_and_launch(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	}
}

/* Sets action_time_byte to 1, so the launch that follows turns the group toward the screen center first,
   then runs update_rider_map_direction_step. */
void arm_center_facing_launch(uint8_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	OBJECT(rider)->action_time_byte = 1u;
	update_rider_map_direction_step(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Refreshes the map direction, then launches the high jump directly when action_time_byte is 0, or turns
   the group toward the screen center first (turn_group_toward_center_and_launch) otherwise. */
void update_rider_map_and_launch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	if (OBJECT(object)->action_time_byte == 0u)
		launch_group_high_jump(object, p_y_distance, p_updated_x_position);
	else
		turn_group_toward_center_and_launch(object, p_y_distance, p_updated_x_position);
}

/* Action 17 handler, walking on a kind 5 floor: step 0 starts animation 17 and sets the object's speed
   from its angle; later steps probe the ground ahead and below, drop the object into action 7 when the
   floor is missing, and inside the window count wait down to switch it to action 43. */
void update_rider_map_animations_step(uint16_t x_position, uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t carry = 0, ignored_3 = 0;
	uint16_t map_y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object_2 = 0, y_position = 0;
	uint8_t wait = 0;

	map_y_position = 0x25u;
	tile_number = (tile_number & ~0xFFFFu) | 0x25u;
	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
	{
		probe_y_0_15 = map_y_position;
		probe_tile_number_8_15 = tile_number;
	}
	else
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		update_rider_map_animations(x_position, map_y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, &ignored_2);
		if (OBJECT(object)->step != 0u)
		{
			*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
			fetch_x_offset_0_7 = *p_updated_x_position;
			y_position = (uint16_t)tile_number;
			probe_tile_number_8_15 = tile_number;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position, p_target_slot, &carry, &ignored_3);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 5u)
			{
				OBJECT(object)->y -= 8u;
				probe_y_0_15 = map_y_position;
				probe_tile_number_8_15 = tile_number;
				reset_object_script_state(object);
			}
			else
			{
				x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
				*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
				fetch_x_offset_0_7 = *p_updated_x_position;
				y_position = map_y_position;
				probe_tile_number_8_15 = tile_number;
				check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position, p_target_slot, &carry, &ignored_3);
				probe_tile_kind_0_15 = *p_collision_tile;
				if (carry == 0u)
				{
					probe_y_0_15 = map_y_position;
					probe_tile_number_8_15 = tile_number;
					reset_object_script_state(object);
				}
				else
				{
					*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(object)->y += *p_y_distance;
					if ((uint8_t)probe_tile_kind_0_15 != 5u)
					{
						probe_y_0_15 = map_y_position;
						probe_tile_number_8_15 = tile_number;
						reset_object_script_state(object);
					}
					else
					{
						check_group_in_window(object, p_updated_x_position, &ignored, &carry);
						if (carry)
						{
							if (OBJECT(object)->wait == 0u)
							{
								OBJECT(object)->action = 0x2Bu;
								OBJECT(object)->step = 0u;
								OBJECT(object)->x_acceleration = 0;
								OBJECT(object)->x_speed = 0;
								OBJECT(object)->y_acceleration = 0;
								OBJECT(object)->y_speed = 0;
							}
							else
							{
								wait = OBJECT(object)->wait;
								OBJECT(object)->wait = wait - 1u;
								if (wait == 1u)
								{
									OBJECT(object)->action = 0x2Bu;
									OBJECT(object)->step = 0u;
									OBJECT(object)->x_acceleration = 0;
									OBJECT(object)->x_speed = 0;
									OBJECT(object)->y_acceleration = 0;
									OBJECT(object)->y_speed = 0;
								}
							}
						}
						probe_y_0_15 = map_y_position;
						probe_tile_number_8_15 = tile_number;
					}
				}
			}
		}
		else
		{
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
			fetch_x_offset_0_7 = *p_updated_x_position;
			y_position = map_y_position;
			probe_tile_number_8_15 = tile_number;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position, p_target_slot, &carry, &ignored_3);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (carry == 0u)
			{
				probe_y_0_15 = map_y_position;
				probe_tile_number_8_15 = tile_number;
				reset_object_script_state(object);
			}
			else
			{
				OBJECT(object)->step++;
				*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(object)->y += *p_y_distance;
				OBJECT(object)->animation = 0x11u;
				OBJECT(object)->animation_flags = 0u;
				*p_collision_tile = (*p_collision_tile & ~0xFFu) | OBJECT(object)->angle;
				*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x100u;
				ground_distance_0_7 = *p_y_distance;
				object_2 = object;
				probe_y_0_15 = map_y_position;
				probe_tile_number_8_15 = tile_number;
				*p_updated_x_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
			}
		}
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Probes the ground at the given offsets and, on a hit, calls apply_offset_to_position with the tile
   kind so that an object on a moving platform is carried with it. */
void check_collision_apply_offset(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t target_x_position = 0, y_position_2 = 0;

	target_x_position = x_position;
	fetch_x_offset_0_7 = target_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, sr_system, p_collision_tile, p_y_distance, &target_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found)
	{
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position(*p_collision_tile, object, *p_target_slot);
	}
	*p_target_x_position = (*p_target_x_position & 0xFFFF0000u) | (target_x_position & 0xFFFFu);
}

/* For types 11 or 12, adds a 16-bit signed offset from the source object's fields to the target object's
   position as a fixed-point value. */
void apply_offset_to_position(uint8_t type, uint32_t object, uint32_t source)
{
	uint32_t adjusted_x_fixed = 0, adjusted_y_fixed = 0;

	if (type != 0xBu && type != 0xCu)
		return;
	adjusted_x_fixed = OBJECT(object)->x_fixed + ((uint32_t)(int16_t)mem_read16(source + 0x40u) << 8);
	OBJECT(object)->x_fraction = adjusted_x_fixed;
	OBJECT(object)->x = adjusted_x_fixed >> 16;
	adjusted_y_fixed = OBJECT(object)->y_fixed + ((uint32_t)(int16_t)mem_read16(source + 0x42u) << 8);
	OBJECT(object)->y_fraction = adjusted_y_fixed;
	OBJECT(object)->y = adjusted_y_fixed >> 16;
}

/* If the object's flags bit 3 (its health ran out) is set, puts it in action 32 with its steps restarted
   and speeds zeroed, sets flags bit 6 on its three blocks and returns 1; otherwise returns the value it
   was given. */
uint32_t enter_state_20(uint32_t object, uint32_t left_caller)
{
	uint32_t left_caller_2 = 0;

	if ((OBJECT(object)->flags & 8u) == 0u)
		return left_caller;
	OBJECT(object)->action = 0x20u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->sub_step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	OBJECT(object)->flags |= 0x40u;
	OBJECT(object + 0x80u)->flags |= 0x40u;
	OBJECT(object + 0x100u)->flags |= 0x40u;
	left_caller_2 = 1u;
	return left_caller_2;
}

/* Refreshes the object's layer bit: clears flags bit 5 and sets it again when contact_mask bit 6 is set. */
void refresh_object_layer_flag(uint32_t object)
{
	OBJECT(object)->flags &= 0xDFu;
	if ((OBJECT(object)->contact_mask & 0x40u) != 0u)
		OBJECT(object)->flags |= 0x20u;
}

/* Loads the x and y probe offsets and runs update_map_collision_animations on the object, handing back
   the offsets it left. */
void update_rider_map_animations(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_sprite_flags, uint32_t *p_target_slot)
{
	uint32_t collision_x_offset = 0, sprite_flags = 0;

	collision_x_offset = x_position;
	fetch_x_offset_0_7 = collision_x_offset;
	sprite_flags = y_position;
	update_map_collision_animations(tile_number, object, p_collision_tile, p_y_distance, &collision_x_offset, &sprite_flags, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (collision_x_offset & 0xFFFFu);
	*p_sprite_flags = (*p_sprite_flags & 0xFFFF0000u) | (sprite_flags & 0xFFFFu);
}

/* Probes the map and, for each block of the group, sets colour bit 6 or 5 by the tile's facing flag on
   each block whose flags bit 2 is set, then sets its draw_order and the layer bits of its contact_mask
   from the tile flags and the object's layer. */
void update_map_collision_animations(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_group_member_counter, uint32_t *p_sprite_flags, uint32_t *p_target_slot)
{
	uint32_t group_member_counter = *p_group_member_counter;
	uint32_t sprite_flags = *p_sprite_flags;
	uint16_t d6 = 0;
	uint32_t object_2 = 0;
	uint16_t group_count_cursor = 0;

	check_map_collision(tile_number, object, p_collision_tile, p_y_distance, &group_member_counter, &sprite_flags, p_target_slot);
	probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFF00u) | (*p_collision_tile & 0xFF00u);
	d6 = (uint16_t)((int8_t)OBJECT(object)->parts - 1u);
	object_2 = object;
	do
	{
		if ((OBJECT(object_2)->flags & 4u) != 0u)
		{
			sprite_flags = (sprite_flags & ~0xFFu) | OBJECT(object_2)->colour;
			sprite_flags = sprite_flags & ~0x60u;
			if ((probe_tile_kind_0_15 & 0x100u) == 0u)
				sprite_flags = sprite_flags | 0x20u;
			else
				sprite_flags = sprite_flags | 0x40u;
			OBJECT(object_2)->colour = sprite_flags;
		}
		OBJECT(object_2)->contact_mask &= 0xCFu;
		sprite_flags = (sprite_flags & ~0xFFu) | 1u;
		*p_y_distance = 0u;
		if ((OBJECT(object)->flags & 0x20u) == 0u)
		{
			sprite_flags = (sprite_flags & ~0xFFu) | 0x20u;
			*p_y_distance = 0x10u;
			if ((probe_tile_kind_0_15 & 0x800u) != 0u)
			{
				sprite_flags = (sprite_flags & ~0xFFu) | 8u;
				*p_y_distance = 0x20u;
			}
		}
		OBJECT(object_2)->draw_order = sprite_flags;
		OBJECT(object_2)->contact_mask |= *p_y_distance;
		group_count_cursor = d6 - 1u;
		d6 = group_count_cursor;
		object_2 += 0x80u;
	} while (group_count_cursor != 0xFFFFu);
	ground_distance_0_7 = *p_y_distance;
	fetch_x_offset_0_7 = d6;
	*p_group_member_counter = (*p_group_member_counter & 0xFFFF0000u) | d6;
	*p_sprite_flags = (*p_sprite_flags & 0xFFFF0000u) | (sprite_flags & 0xFFFFu);
}

/* Loads the probe x offset for the tile fetch and calls the map tile check that sets the draw priority
   of each of the object's parts, passing the y offset through, then returns the x offset in the result
   word. */
void set_rider_part_priorities_from_map(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t sprite_flags = 0;
	uint32_t probe_x_offset = 0;

	probe_x_offset = x_position;
	fetch_x_offset_0_7 = probe_x_offset;
	sprite_flags = y_position;
	set_part_priorities_from_map_tile(tile_number, sprite_flags, object, p_collision_tile, p_y_distance, &probe_x_offset, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (probe_x_offset & 0xFFFFu);
}

/* Probes the map tile under the object and, for each of its parts that keeps its colour priority (flags
   bit 2), sets the colour byte's priority bits to 1, or to 2 when the tile's flag bit 8 is set. */
void set_part_priorities_from_map_tile(uint32_t tile_number, uint32_t sprite_flags, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_probe_x_offset, uint32_t *p_target_slot)
{
	uint32_t probe_x_offset = *p_probe_x_offset;
	uint8_t colour = 0;
	uint16_t d6 = 0;
	uint32_t object_2 = 0;
	uint16_t group_count_cursor = 0;

	check_map_collision(tile_number, object, p_collision_tile, p_y_distance, &probe_x_offset, &sprite_flags, p_target_slot);
	probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFF00u) | (*p_collision_tile & 0xFF00u);
	d6 = (uint16_t)((int8_t)OBJECT(object)->parts - 1u);
	object_2 = object;
	do
	{
		if ((OBJECT(object_2)->flags & 4u) != 0u)
		{
			colour = OBJECT(object_2)->colour & 0x9Fu;
			if ((probe_tile_kind_0_15 & 0x100u) == 0u)
				colour |= 0x20u;
			else
				colour |= 0x40u;
			OBJECT(object_2)->colour = colour;
		}
		object_2 += 0x80u;
		group_count_cursor = d6 - 1u;
		d6 = group_count_cursor;
	} while (group_count_cursor != 0xFFFFu);
	fetch_x_offset_0_7 = d6;
	*p_probe_x_offset = (*p_probe_x_offset & 0xFFFF0000u) | d6;
}

/* Sets the colour byte's priority bits to 1 for each of the object's parts that keeps its colour
   priority (flags bit 2), with no map check; the count of parts goes in and a left over count comes
   back. */
uint32_t reset_part_priorities(uint32_t count, uint32_t object)
{
	uint32_t object_2 = 0;
	uint16_t group_count_cursor = 0;

	count = (count & ~0xFFu) | OBJECT(object)->parts;
	count = (count & ~0xFFFFu) | (uint16_t)(int8_t)count;
	count = (count & ~0xFFFFu) | (uint16_t)(count - 1u);
	object_2 = object;
	do
	{
		if ((OBJECT(object_2)->flags & 4u) != 0u)
			OBJECT(object_2)->colour = (OBJECT(object_2)->colour & 0x9Fu) | 0x20u;
		object_2 += 0x80u;
		group_count_cursor = count - 1u;
		count = (count & ~0xFFFFu) | group_count_cursor;
	} while (group_count_cursor != 0xFFFFu);
	fetch_x_offset_0_7 = count;
	return count;
}

/* Dispatches on the object's step to the handlers of the sequence for actions 32 and 33: first hit
   reaction, launch, fall and landing, ground snap and flicker-out timer. */
void rider_state_dispatch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch (OBJECT(object)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		handle_rider_movement(x_position, y_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		handle_rider_knockback(x_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		resolve_sprite_movement_collision(x_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 3:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		check_ground_and_snap_object(x_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 4:
		rider_flip_and_timer(x_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Step 0 of the action 32 and 33 sequence: for two special status values, or on other stages than the
   one tested when flags bit 5 is set, it switches to another action; otherwise it sets part priorities
   from the map and picks the next action from the hit kind, or for other hits stops the object, turns it
   away from the side it was hit from, plays a sound and starts its hit animation. */
void handle_rider_movement(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_offset, uint32_t *p_target_slot)
{
	uint32_t y_offset = *p_y_offset;
	uint32_t ground_found = 0, ground_found_x = 0;
	uint8_t angle = 0, hit_kind = 0, sound_byte = 0;
	uint16_t status = 0;
	uint32_t ignored = 0, ignored_2 = 0, second_probe_y = 0, y_position_2 = 0;

	status = OBJECT(object)->status;
	if (status == 0x15u || status == 0x16u)
	{
		OBJECT(object)->action = 0x28u;
		OBJECT(object)->step = 0u;
	}
	else if (stage_number == 4u || (OBJECT(object)->flags & 0x20u) == 0u)
	{
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		y_offset = x_position;
		fetch_x_offset_0_7 = y_offset;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &y_offset, &y_position_2, p_target_slot, &ground_found, &ground_found_x);
		probe_tile_kind_0_15 = *p_collision_tile;
		y_offset = (y_offset & ~0xFFu) | m68k_shift(M68K_ROXR, (uint8_t)fetch_x_offset_0_7, 1u, ground_found_x, 8);
		hit_kind = OBJECT(object)->hit & 0xFu;
		if (hit_kind == 3u)
		{
			OBJECT(object)->action = 0x22u;
			OBJECT(object)->step = 0u;
			fetch_x_offset_0_7 = y_offset;
		}
		else if ((uint8_t)y_offset == 0u || hit_kind != 4u)
		{
			if (hit_kind == 5u)
			{
				OBJECT(object)->action = 0x24u;
				OBJECT(object)->step = 0u;
				fetch_x_offset_0_7 = y_offset;
			}
			else
			{
				OBJECT(object)->step++;
				OBJECT(object)->flags &= ~8u;
				OBJECT(object)->mirrored = 0u;
				OBJECT(object)->x_acceleration = 0;
				OBJECT(object)->x_speed = 0;
				OBJECT(object)->y_acceleration = 0;
				OBJECT(object)->y_speed = 0;
				angle = 0x40u;
				if ((OBJECT(object)->hit & 0x80u) == 0u)
					angle = (uint8_t)(0u - angle);
				OBJECT(object)->angle = angle;
				OBJECT(object + 0x80u)->angle = angle;
				OBJECT(object + 0x100u)->angle = angle;
				OBJECT(object)->sub_step = 0u;
				y_offset = x_position;
				fetch_x_offset_0_7 = y_offset;
				second_probe_y = y_position;
				check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &y_offset, &second_probe_y, p_target_slot, &ground_found, &ground_found_x);
				probe_tile_kind_0_15 = *p_collision_tile;
				if (ground_found)
				{
					second_probe_y = generate_random_seed(second_probe_y);
					if ((uint8_t)second_probe_y >= 0x60u)
					{
						*p_collision_tile = (*p_collision_tile & ~0xFFFFu) | (probe_tile_kind_0_15 & 0x400u);
						*p_collision_tile = (*p_collision_tile & ~0xFFFFu) | ((uint16_t)*p_collision_tile >> 8);
						probe_tile_kind_0_15 = *p_collision_tile;
						OBJECT(object)->sub_step = *p_collision_tile;
						OBJECT(object)->action_time_byte = m68k_shift(M68K_ROR, (uint16_t)(OBJECT(object)->y - 0x18u), 4u, 0u, 16);
					}
				}
				sound_byte = 0x67u;
				queue_or_play_sound(sound_byte, 0u);
				OBJECT(object)->animation = 0x20u;
				OBJECT(object)->animation_flags = 0u;
			}
		}
		else
		{
			OBJECT(object)->action = 0x23u;
			OBJECT(object)->step = 0u;
			fetch_x_offset_0_7 = y_offset;
		}
	}
	else
	{
		OBJECT(object)->action = 0x2Au;
		OBJECT(object)->step = 0u;
	}
	*p_y_offset = (*p_y_offset & 0xFFFF0000u) | (y_offset & 0xFFFFu);
}

/* Step 1 of the sequence: sets part priorities from the map and, when the animation has ended, advances
   the step and launches the object along a fixed angle mirrored by its facing, faster for hit kind 5
   than for the others, with an upward acceleration. */
void handle_rider_knockback(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_speed, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t object_2 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_result_speed, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) == 0u)
	{
		return;
	}
	OBJECT(object)->step++;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	if ((OBJECT(object)->hit & 0xFu) == 5u)
	{
		OBJECT(object)->sub_step = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0xE0u;
		if ((int8_t)OBJECT(object)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = -0x40;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x640u;
		ground_distance_0_7 = *p_y_distance;
		object_2 = object;
		*p_result_speed = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0xF0u;
	if ((int8_t)OBJECT(object)->angle < 0)
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x300u;
	ground_distance_0_7 = *p_y_distance;
	object_2 = object;
	*p_result_speed = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
}

/* Step 2, the fall: while the object is not falling it only refreshes the parts' priorities; when it is
   falling (speed capped) it probes the ground and on contact snaps y onto the surface, stops it,
   advances the step and bounces it up with a small fixed speed, with a floor at a fixed height on one
   stage. */
void resolve_sprite_movement_collision(uint16_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_direction, uint32_t *p_speed, uint32_t *p_frame_counter, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint16_t sprite_flags = 0;
	uint32_t object_2 = 0, y_position = 0;
	uint16_t stack = 0, saved_probe_tile_kind_0 = 0;

	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) >= 0)
	{
		*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | direction;
		fetch_x_offset_0_7 = *p_frame_counter;
		sprite_flags = 0xFFF0u;
		set_part_priorities_from_map_tile(tile_number, sprite_flags, object, p_collision_direction, p_speed, p_frame_counter, p_target_slot);
		return;
	}
	if (OBJECT(object)->sub_step != 0u && OBJECT(object)->action_time_byte <= (uint8_t)m68k_shift(M68K_ROR, OBJECT(object)->y, 4u, 0u, 16))
	{
		*p_frame_counter = reset_part_priorities(*p_frame_counter, object);
		return;
	}
	*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | direction;
	fetch_x_offset_0_7 = *p_frame_counter;
	sprite_flags = 0xFFF0u;
	set_part_priorities_from_map_tile(tile_number, sprite_flags, object, p_collision_direction, p_speed, p_frame_counter, p_target_slot);
	if (stage_number == 4u && (int16_t)OBJECT(object)->y < 0x10)
	{
		OBJECT(object)->y = 0x10u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object)->step++;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = -0x40;
		*p_collision_direction &= ~0xFFu;
		*p_speed = (*p_speed & ~0xFFFFu) | 0x240u;
		ground_distance_0_7 = *p_speed;
		object_2 = object;
		*p_frame_counter = set_sprite_direction_vector(*p_collision_direction, *p_speed, object_2);
		return;
	}
	*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | direction;
	fetch_x_offset_0_7 = *p_frame_counter;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, object, 0u, p_collision_direction, p_speed, p_frame_counter, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_direction;
	if (ground_found == 0u)
	{
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 != 0xBu && (uint8_t)probe_tile_kind_0_15 != 0xCu)
	{
		if ((uint8_t)probe_tile_kind_0_15 >= 8u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			return;
		}
		if ((uint8_t)probe_tile_kind_0_15 == 3u || (uint8_t)probe_tile_kind_0_15 == 6u)
		{
			OBJECT(object)->x_speed = 0;
			saved_probe_tile_kind_0 = probe_tile_kind_0_15;
			*p_speed = (*p_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			stack = *p_speed;
			*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | direction;
			fetch_x_offset_0_7 = *p_frame_counter;
			y_position = 0xFFE8u;
			check_sprite_collision(tile_number, object, 0u, p_collision_direction, p_speed, p_frame_counter, &y_position, p_target_slot, &ground_found, &ignored);
			if (ground_found && ((uint8_t)*p_collision_direction == 3u || (uint8_t)*p_collision_direction == 6u))
			{
				*p_collision_direction = (int16_t)saved_probe_tile_kind_0;
				probe_tile_kind_0_15 = *p_collision_direction;
				*p_speed = (int16_t)stack;
				ground_distance_0_7 = *p_speed;
				return;
			}
			*p_collision_direction = (int16_t)saved_probe_tile_kind_0;
			probe_tile_kind_0_15 = *p_collision_direction;
			*p_speed = (int16_t)stack;
			ground_distance_0_7 = *p_speed;
		}
		else if (OBJECT(object)->sub_step != 0u && (probe_tile_kind_0_15 & 0x400u) != 0u)
		{
			return;
		}
	}
	if ((uint8_t)probe_tile_kind_0_15 == 4u)
	{
		OBJECT(object)->animation = 0x21u;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_speed = (*p_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_speed;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object)->step++;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	*p_collision_direction &= ~0xFFu;
	*p_speed = (*p_speed & ~0xFFFFu) | 0x240u;
	ground_distance_0_7 = *p_speed;
	object_2 = object;
	*p_frame_counter = set_sprite_direction_vector(*p_collision_direction, *p_speed, object_2);
}

/* Step 3: sets part priorities from the map, caps the fall speed and, while the object is falling,
   probes the ground; on contact (or at a fixed height floor on one stage) it snaps the object onto the
   surface, stops it, advances the step and sets its action timer to a fixed value. */
void check_ground_and_snap_object(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_count, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint16_t sprite_flags = 0;
	uint32_t count = 0, y_position = 0;
	uint16_t stack = 0;

	count = x_position;
	fetch_x_offset_0_7 = count;
	sprite_flags = 0xFFF0u;
	set_part_priorities_from_map_tile(tile_number, sprite_flags, object, p_collision_tile, p_y_distance, &count, p_target_slot);
	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) < 0)
	{
		if (stage_number != 4u || (int16_t)OBJECT(object)->y >= 0x10)
		{
			count = x_position;
			fetch_x_offset_0_7 = count;
			y_position = palettes_00fff0_ADDRESS;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &count, &y_position, p_target_slot, &ground_found, &ignored);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (ground_found)
			{
				if ((uint8_t)probe_tile_kind_0_15 == 0xBu || (uint8_t)probe_tile_kind_0_15 == 0xCu)
				{
					*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(object)->y += *p_y_distance;
					OBJECT(object)->x_acceleration = 0;
					OBJECT(object)->x_speed = 0;
					OBJECT(object)->y_acceleration = 0;
					OBJECT(object)->y_speed = 0;
					OBJECT(object)->animation_flags &= ~4u;
					OBJECT(object + 0x80u)->animation_flags &= ~4u;
					OBJECT(object)->step++;
					OBJECT(object)->action_time = 0x3Fu;
				}
				else if ((uint8_t)probe_tile_kind_0_15 < 8u && (uint8_t)probe_tile_kind_0_15 != 5u)
				{
					if ((uint8_t)probe_tile_kind_0_15 == 3u || (uint8_t)probe_tile_kind_0_15 == 6u)
					{
						*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						stack = *p_y_distance;
						count = x_position;
						fetch_x_offset_0_7 = count;
						y_position = 0xFFE8u;
						check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &count, &y_position, p_target_slot, &ground_found, &ignored);
						probe_tile_kind_0_15 = *p_collision_tile;
						if (ground_found == 0u || ((uint8_t)probe_tile_kind_0_15 != 3u && (uint8_t)probe_tile_kind_0_15 != 6u))
						{
							*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
							ground_distance_0_7 = *p_y_distance;
							*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
							OBJECT(object)->y += *p_y_distance;
							OBJECT(object)->x_acceleration = 0;
							OBJECT(object)->x_speed = 0;
							OBJECT(object)->y_acceleration = 0;
							OBJECT(object)->y_speed = 0;
							OBJECT(object)->animation_flags &= ~4u;
							OBJECT(object + 0x80u)->animation_flags &= ~4u;
							OBJECT(object)->step++;
							OBJECT(object)->action_time = 0x3Fu;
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
						OBJECT(object)->y += *p_y_distance;
						OBJECT(object)->x_acceleration = 0;
						OBJECT(object)->x_speed = 0;
						OBJECT(object)->y_acceleration = 0;
						OBJECT(object)->y_speed = 0;
						OBJECT(object)->animation_flags &= ~4u;
						OBJECT(object + 0x80u)->animation_flags &= ~4u;
						OBJECT(object)->step++;
						OBJECT(object)->action_time = 0x3Fu;
					}
				}
			}
		}
		else
		{
			OBJECT(object)->y = 0x10u;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			OBJECT(object)->animation_flags &= ~4u;
			OBJECT(object + 0x80u)->animation_flags &= ~4u;
			OBJECT(object)->step++;
			OBJECT(object)->action_time = 0x3Fu;
		}
	}
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
}

/* Step 4: sets the parts' draw order and contact masks from the map tile under the object, then runs the
   flip and timer routine that flickers the object and frees it when its action timer runs out. */
void rider_flip_and_timer(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_flags, uint32_t *p_target_slot)
{
	uint32_t ignored = 0, probe_x_offset = 0, sprite_flags = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	probe_x_offset = x_position;
	fetch_x_offset_0_7 = probe_x_offset;
	sprite_flags = palettes_00fff0_ADDRESS;
	update_map_collision_animations(tile_number, object, p_collision_tile, p_y_distance, &probe_x_offset, &sprite_flags, &ignored);
	*p_tile_flags = fetch_x_offset_16_31 & ~0xFFFFu;
	probe_y_0_15 = palettes_00fff0_ADDRESS;
	update_object_flip_and_timer(x_position, tile_number, object, p_collision_tile, p_y_distance, p_tile_flags, p_target_slot);
}

/* Probes the sprite collision at the object, then uses its action timer to pick a bit from a pattern
   table that sets or clears flags bit 7 on the object and its next block (a flicker), counts the timer
   down and, when it was already zero, clears the object's flags and drawing fields so it disappears. */
void update_object_flip_and_timer(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_flags, uint32_t *p_target_slot)
{
	uint32_t tile_flags = *p_tile_flags;
	uint8_t blink_bit_index = 0;
	uint16_t y_position = 0;
	uint16_t action_time = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &tile_flags, p_target_slot);
	tile_flags = LINKED(tile_flags, OBJECT(object)->action_time);
	blink_bit_index = (uint16_t)tile_flags;
	tile_flags = LINKED(tile_flags, (uint16_t)tile_flags >> 4);
	tile_flags = LINKED(tile_flags, (uint16_t)(tile_flags << 1));
	tile_flags = LINKED(tile_flags, bit_masks_0489b2[(uint16_t)tile_flags / 2u]);
	if ((tile_flags & shl32(1u, (int)(blink_bit_index & 0xFu))) != 0u)
	{
		OBJECT(object)->flags |= 0x80u;
		OBJECT(object + 0x80u)->flags |= 0x80u;
	}
	else
	{
		OBJECT(object)->flags &= 0x7Fu;
		OBJECT(object + 0x80u)->flags &= 0x7Fu;
	}
	action_time = OBJECT(object)->action_time;
	OBJECT(object)->action_time = action_time - 1u;
	if (action_time == 0u)
	{
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
		OBJECT(object)->sprite_control = 0u;
		OBJECT(object)->draw_order = 0u;
		OBJECT(object)->frame_extra = 0u;
	}
	fetch_x_offset_0_7 = tile_flags;
	*p_tile_flags = (*p_tile_flags & 0xFFFF0000u) | (tile_flags & 0xFFFFu);
}

/* Action 34: dispatches on the object's step to the first fall or landing check, the landing after a
   fall, the start of the next animation, the wait for that animation to end and the flicker-out timer. */
void rider_direction_state_dispatch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch (OBJECT(object)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		start_rider_fall_or_landing(x_position, y_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		land_falling_rider(x_position, y_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		start_rider_animation_and_probe(x_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 3:
		rider_check_flag_collide(x_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 4:
		rider_update_flip_timer(x_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Sets part priorities from the map, clears flags bit 3 and probes the sprite collision: on contact it
   applies the surface's offset, snaps y, stops the object and skips two steps; otherwise it advances one
   step with an upward acceleration set. Either way it pushes a wave command. */
void start_rider_fall_or_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_copy = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	OBJECT(object)->flags &= ~8u;
	updated_x_position = x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_copy = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_copy, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found)
	{
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position(*p_collision_tile, object, *p_target_slot);
		if ((uint8_t)probe_tile_kind_0_15 != 0xBu)
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_y_distance;
		}
		OBJECT(object)->step += 2u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		queue_score_for_hit(y_position_copy, object);
	}
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y_acceleration = -0x40;
		queue_score_for_hit(y_position_copy, object);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Sets part priorities from the map, caps the fall speed and, while the object is falling, probes the
   sprite collision; on contact it snaps y onto the surface, stops the object and advances the step. */
void land_falling_rider(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t updated_x_position = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if (OBJECT(object)->y_speed < 0)
	{
		updated_x_position = x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found)
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_y_distance;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			OBJECT(object)->step++;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Sets the parts' draw order and contact masks from the map, switches the object to a fixed animation,
   advances the step, plays a sound and then probes the sprite collision and applies the offset of what
   it found. */
void start_rider_animation_and_probe(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint8_t sound_byte = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	OBJECT(object)->animation = 0x22u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	sound_byte = 0x20u;
	queue_or_play_sound(sound_byte, 0u);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Sets the parts' draw order and contact masks from the map; when the animation has ended it advances
   the step and sets the action timer to a fixed value; then probes the sprite collision and applies the
   offset of what it found. */
void rider_check_flag_collide(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->action_time = 0x3Fu;
	}
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Sets the parts' draw order and contact masks from the map, then runs the flip and timer routine that
   flickers the object and frees it when its action timer runs out. */
void rider_update_flip_timer(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_flags, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	*p_tile_flags = fetch_x_offset_16_31 & ~0xFFFFu;
	update_object_flip_and_timer(x_position, tile_number, object, p_collision_tile, p_y_distance, p_tile_flags, p_target_slot);
}

/* Action 35: dispatches on the object's step to the fall or landing check, the landing after a fall, the
   start of an animation with draw order set, the wait for that animation to end and the flicker-out
   timer. */
void dispatch_rider_mount_state(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_animation_frame, uint32_t *p_target_slot)
{
	switch (OBJECT(object)->step)
	{
	case 0:
		rider_fall_or_landing_step(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 1:
		rider_land_falling_step(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 2:
		start_rider_animation_and_set_draw_order(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 3:
		advance_step_when_animation_ends(object);
		return;
	case 4:
		run_object_flip_and_timer(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	}
}

/* Loads the probe offsets and runs the first fall or landing check of the sequence, returning its x
   result in the low word. */
void rider_fall_or_landing_step(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	start_rider_fall_or_landing(x_position, y_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Loads the probe offsets and runs the landing check for a falling object, returning its x result in the
   low word. */
void rider_land_falling_step(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	land_falling_rider(x_position, y_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Sets the parts' draw order and contact masks from the map, starts a fixed animation, advances the step
   and sets the draw order of the object and its next two blocks. */
void start_rider_animation_and_set_draw_order(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, p_target_slot);
	OBJECT(object)->animation = 0x23u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	OBJECT(object)->draw_order = 2u;
	OBJECT(object + 0x80u)->draw_order = 2u;
	OBJECT(object + 0x100u)->draw_order = 2u;
}

/* When the animation has ended, advances the step and sets the action timer to a fixed value. */
void advance_step_when_animation_ends(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->action_time = 0x3Fu;
	}
}

/* Clears the low word of the tile flags result and runs the flip and timer routine that flickers the
   object and frees it when its action timer runs out. */
void run_object_flip_and_timer(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_flags, uint32_t *p_target_slot)
{
	*p_tile_flags = fetch_x_offset_16_31 & ~0xFFFFu;
	update_object_flip_and_timer(direction, tile_number, object, p_collision_tile, p_y_distance, p_tile_flags, p_target_slot);
}

/* Actions 36 and 37: dispatches on the object's step to spawn_horse_rider,
   launch_rider_on_animation_end, resolve_enemy_platform_landing, check_ground_and_update_flags and
   rider_collision_state_update. */
void dispatch_rider_spawn_phase(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_animation_frame, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch (OBJECT(object)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		spawn_horse_rider(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 1:
		launch_rider_on_animation_end(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		resolve_enemy_platform_landing(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 3:
		check_ground_and_update_flags(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 4:
		rider_collision_state_update(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	}
}

/* Advances the step, stops the object and turns its three blocks away from the side it was hit from,
   probes the sprite collision and, with a random chance, records the ground tile flag and height in its
   second step byte and action_time_byte, then plays a sound, starts an animation and pushes a wave
   command. */
void spawn_horse_rider(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t horse, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_new_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint8_t angle = 0;
	uint32_t collision_x_position = 0, hit_sound_and_score_code = 0, sound_number = 0;

	OBJECT(horse)->step++;
	OBJECT(horse)->flags &= ~8u;
	OBJECT(horse)->mirrored = 0u;
	OBJECT(horse)->x_acceleration = 0;
	OBJECT(horse)->x_speed = 0;
	OBJECT(horse)->y_acceleration = 0;
	OBJECT(horse)->y_speed = 0;
	angle = 0x40u;
	if ((OBJECT(horse)->hit & 0x80u) == 0u)
		angle = (uint8_t)(0u - angle);
	OBJECT(horse)->angle = angle;
	OBJECT(horse + 0x80u)->angle = angle;
	OBJECT(horse + 0x100u)->angle = angle;
	OBJECT(horse)->sub_step = 0u;
	collision_x_position = x_position;
	fetch_x_offset_0_7 = collision_x_position;
	sound_number = y_position;
	check_sprite_collision(tile_number, horse, 0u, p_tile_result, p_y_distance, &collision_x_position, &sound_number, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_result;
	if (ground_found)
	{
		sound_number = generate_random_seed(sound_number);
		if ((uint8_t)sound_number >= 0x60u)
		{
			*p_tile_result = (*p_tile_result & ~0xFFFFu) | (probe_tile_kind_0_15 & 0x400u);
			*p_tile_result = (*p_tile_result & ~0xFFFFu) | ((uint16_t)*p_tile_result >> 8);
			probe_tile_kind_0_15 = *p_tile_result;
			OBJECT(horse)->sub_step = *p_tile_result;
			OBJECT(horse)->action_time_byte = m68k_shift(M68K_ROR, (uint16_t)(OBJECT(horse)->y - 0x18u), 4u, 0u, 16);
		}
	}
	hit_sound_and_score_code = 6u;
	queue_or_play_sound(hit_sound_and_score_code, 0u);
	OBJECT(horse)->animation = 0x24u;
	OBJECT(horse)->animation_flags = 0u;
	queue_score_for_hit(hit_sound_and_score_code, horse);
	*p_new_y_position = (*p_new_y_position & 0xFFFF0000u) | (collision_x_position & 0xFFFFu);
}

/* Sets part priorities from the map and, when the animation has ended, advances the step, clears the
   second step byte and launches the object along a fixed angle (mirrored by its facing) at a high fixed
   speed with an upward acceleration. */
void launch_rider_on_animation_end(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_flags, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t object_2 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_tile_flags, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object)->sub_step = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0xE0u;
		if ((int8_t)OBJECT(object)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = -0x40;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x640u;
		ground_distance_0_7 = *p_y_distance;
		object_2 = object;
		*p_tile_flags = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
	}
}

/* The fall step for actions 36 and 37: while the object is not falling it only refreshes part
   priorities; when falling (speed capped) it probes the ground and on contact snaps y onto the surface,
   stops it, picks the landing animation by tile kind, advances the step and bounces it up with a small
   fixed speed. */
void resolve_enemy_platform_landing(uint16_t direction, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_frame_counter, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint16_t sprite_flags = 0;
	uint32_t ignored = 0, object = 0, y_position = 0;
	uint16_t stack = 0, saved_probe_tile_kind_0 = 0;

	if (OBJECT(enemy)->y_speed < -0x700)
	{
		OBJECT(enemy)->y_speed = -0x700;
		OBJECT(enemy)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(enemy)->y_speed >> 8u) >= 0)
	{
		*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | direction;
		fetch_x_offset_0_7 = *p_frame_counter;
		sprite_flags = 0xFFF0u;
		set_part_priorities_from_map_tile(tile_number, sprite_flags, enemy, p_collision_tile, p_collision_distance, p_frame_counter, p_target_slot);
	}
	else if (OBJECT(enemy)->sub_step == 0u || (uint8_t)m68k_shift(M68K_ROR, OBJECT(enemy)->y, 4u, 0u, 16) < OBJECT(enemy)->action_time_byte)
	{
		*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | direction;
		fetch_x_offset_0_7 = *p_frame_counter;
		sprite_flags = 0xFFF0u;
		set_part_priorities_from_map_tile(tile_number, sprite_flags, enemy, p_collision_tile, p_collision_distance, p_frame_counter, &ignored);
		*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | direction;
		fetch_x_offset_0_7 = *p_frame_counter;
		y_position = palettes_00fff0_ADDRESS;
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, p_frame_counter, &y_position, p_target_slot, &ground_found, &ignored_2);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found)
		{
			if ((uint8_t)probe_tile_kind_0_15 == 0xBu || (uint8_t)probe_tile_kind_0_15 == 0xCu)
			{
				if ((uint8_t)probe_tile_kind_0_15 != 4u)
					OBJECT(enemy)->animation = 0x25u;
				else
					OBJECT(enemy)->animation = 0x21u;
				OBJECT(enemy)->animation_flags = 0u;
				*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(enemy)->y += *p_collision_distance;
				OBJECT(enemy)->x_acceleration = 0;
				OBJECT(enemy)->x_speed = 0;
				OBJECT(enemy)->y_acceleration = 0;
				OBJECT(enemy)->y_speed = 0;
				OBJECT(enemy)->step++;
				OBJECT(enemy)->x_acceleration = 0;
				OBJECT(enemy)->y_acceleration = -0x40;
				*p_collision_tile &= ~0xFFu;
				*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | 0x240u;
				ground_distance_0_7 = *p_collision_distance;
				object = enemy;
				*p_frame_counter = set_sprite_direction_vector(*p_collision_tile, *p_collision_distance, object);
			}
			else if ((uint8_t)probe_tile_kind_0_15 < 8u && (uint8_t)probe_tile_kind_0_15 != 5u)
			{
				if ((uint8_t)probe_tile_kind_0_15 == 3u || (uint8_t)probe_tile_kind_0_15 == 6u)
				{
					OBJECT(enemy)->x_speed = 0;
					saved_probe_tile_kind_0 = probe_tile_kind_0_15;
					*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					stack = *p_collision_distance;
					*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | direction;
					fetch_x_offset_0_7 = *p_frame_counter;
					y_position = 0xFFE8u;
					check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, p_frame_counter, &y_position, p_target_slot, &ground_found, &ignored_2);
					if (ground_found == 0u || ((uint8_t)*p_collision_tile != 3u && (uint8_t)*p_collision_tile != 6u))
					{
						*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
						probe_tile_kind_0_15 = *p_collision_tile;
						*p_collision_distance = (int16_t)stack;
						ground_distance_0_7 = *p_collision_distance;
						if ((uint8_t)probe_tile_kind_0_15 != 4u)
							OBJECT(enemy)->animation = 0x25u;
						else
							OBJECT(enemy)->animation = 0x21u;
						OBJECT(enemy)->animation_flags = 0u;
						*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						OBJECT(enemy)->y += *p_collision_distance;
						OBJECT(enemy)->x_acceleration = 0;
						OBJECT(enemy)->x_speed = 0;
						OBJECT(enemy)->y_acceleration = 0;
						OBJECT(enemy)->y_speed = 0;
						OBJECT(enemy)->step++;
						OBJECT(enemy)->x_acceleration = 0;
						OBJECT(enemy)->y_acceleration = -0x40;
						*p_collision_tile &= ~0xFFu;
						*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | 0x240u;
						ground_distance_0_7 = *p_collision_distance;
						object = enemy;
						*p_frame_counter = set_sprite_direction_vector(*p_collision_tile, *p_collision_distance, object);
						return;
					}
					*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
					probe_tile_kind_0_15 = *p_collision_tile;
					*p_collision_distance = (int16_t)stack;
					ground_distance_0_7 = *p_collision_distance;
				}
				else if (OBJECT(enemy)->sub_step == 0u || (probe_tile_kind_0_15 & 0x400u) == 0u)
				{
					if ((uint8_t)probe_tile_kind_0_15 != 4u)
						OBJECT(enemy)->animation = 0x25u;
					else
						OBJECT(enemy)->animation = 0x21u;
					OBJECT(enemy)->animation_flags = 0u;
					*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(enemy)->y += *p_collision_distance;
					OBJECT(enemy)->x_acceleration = 0;
					OBJECT(enemy)->x_speed = 0;
					OBJECT(enemy)->y_acceleration = 0;
					OBJECT(enemy)->y_speed = 0;
					OBJECT(enemy)->step++;
					OBJECT(enemy)->x_acceleration = 0;
					OBJECT(enemy)->y_acceleration = -0x40;
					*p_collision_tile &= ~0xFFu;
					*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | 0x240u;
					ground_distance_0_7 = *p_collision_distance;
					object = enemy;
					*p_frame_counter = set_sprite_direction_vector(*p_collision_tile, *p_collision_distance, object);
					return;
				}
			}
		}
	}
	else
		*p_frame_counter = reset_part_priorities(*p_frame_counter, enemy);
}

/* Checks for ground below the object and snaps it onto the surface, updating the lower half of the tile
   flags with the result. */
void check_ground_and_update_flags(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_flags, uint32_t *p_target_slot)
{
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	check_ground_and_snap_object(x_position, tile_number, object, p_collision_tile, p_y_distance, p_tile_flags, p_target_slot);
}

/* Plain wrapper that runs rider_flip_and_timer, the draw order and flicker-out timer step. */
void rider_collision_state_update(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_tile_flags, uint32_t *p_target_slot)
{
	rider_flip_and_timer(x_position, tile_number, object, p_tile_line, p_y_distance, p_tile_flags, p_target_slot);
}

/* Action 40: dispatches on the horse's step to enemy_dismount_player, handle_enemy_jump_physics,
   horse_landing_check and stop_horse_when_x_speed_negative, passing the speed data through. */
uint32_t horse_mounted_movement_handler(uint32_t speed_data, uint32_t horse)
{
	switch (OBJECT(horse)->step)
	{
	case 0:
		return enemy_dismount_player(speed_data, horse);
	case 1:
		return handle_enemy_jump_physics(speed_data, horse);
	case 2:
		horse_landing_check(horse);
		return speed_data;
	case 3:
		stop_horse_when_x_speed_negative(horse);
		return speed_data;
	}
	unreachable();
}

/* Copies the position and facing from the linked object, advances the step, clears flags bit 3 and the
   mirror flag, sets a fixed angle on its three blocks, starts a fixed animation and plays a sound. */
uint32_t enemy_dismount_player(uint32_t speed_data, uint32_t enemy)
{
	uint8_t sound_byte = 0;
	uint32_t source_data = 0;

	nearby_player = OBJECT(enemy)->link;
	source_data = nearby_player;
	speed_data = set_enemy_position_and_direction(speed_data, enemy, source_data);
	OBJECT(enemy)->step++;
	OBJECT(enemy)->flags &= ~8u;
	OBJECT(enemy)->mirrored = 0u;
	OBJECT(enemy)->angle = 0xC0u;
	OBJECT(enemy + 0x80u)->angle = 0xC0u;
	OBJECT(enemy + 0x100u)->angle = 0xC0u;
	OBJECT(enemy)->animation = 0x28u;
	OBJECT(enemy)->animation_flags = 0u;
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
	return speed_data;
}

/* Follows the linked object's position and, when the animation has ended, advances the step, moves x
   left, sets the draw order of its three blocks, negates their angle and launches it with fixed x and y
   speeds under an upward acceleration. */
uint32_t handle_enemy_jump_physics(uint32_t coordinates, uint32_t enemy)
{
	uint8_t angle = 0;
	uint32_t source_data = 0;

	nearby_player = OBJECT(enemy)->link;
	source_data = nearby_player;
	coordinates = set_enemy_position_and_direction(coordinates, enemy, source_data);
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->x -= 0x10u;
		OBJECT(enemy)->target &= 0xFF00FFFFu;
		OBJECT(enemy + 0x80u)->target &= 0xFF00FFFFu;
		OBJECT(enemy + 0x100u)->target &= 0xFF00FFFFu;
		OBJECT(enemy)->draw_order = 0x10u;
		OBJECT(enemy + 0x80u)->draw_order = 0x10u;
		OBJECT(enemy + 0x100u)->draw_order = 0x10u;
		angle = (uint16_t)(0u - OBJECT(enemy)->angle);
		OBJECT(enemy)->angle = angle;
		OBJECT(enemy + 0x80u)->angle = angle;
		OBJECT(enemy + 0x100u)->angle = angle;
		OBJECT(enemy)->animation_flags &= ~4u;
		OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
		OBJECT(enemy)->x_speed = 0x300;
		OBJECT(enemy)->y_speed = 0x200;
		OBJECT(enemy)->y_acceleration = -0x40;
	}
	return coordinates;
}

/* Caps the fall speed; once the horse is falling and its y has reached the floor value it sets y to that
   value, gives it a small x acceleration, stops its vertical motion, clears the animation end flags and
   advances the step. */
void horse_landing_check(uint32_t horse)
{
	if (OBJECT(horse)->y_speed < -0x700)
	{
		OBJECT(horse)->y_speed = -0x700;
		OBJECT(horse)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(horse)->y_speed >> 8u) < 0 && (int16_t)OBJECT(horse)->y <= 0x40)
	{
		OBJECT(horse)->y = 0x40u;
		OBJECT(horse)->x_acceleration = -0x20;
		OBJECT(horse)->y_acceleration = 0;
		OBJECT(horse)->y_speed = 0;
		OBJECT(horse)->animation_flags &= ~4u;
		OBJECT(horse + 0x80u)->animation_flags &= ~4u;
		OBJECT(horse)->step++;
	}
}

/* Once the horse's x speed has gone negative, zeroes its x speed and x acceleration. */
void stop_horse_when_x_speed_negative(uint32_t horse)
{
	if (OBJECT(horse)->x_speed < 0)
	{
		OBJECT(horse)->x_acceleration = 0;
		OBJECT(horse)->x_speed = 0;
	}
}

/* Follows the linked object: when that object is in its first action it clears the horse's top combat
   bits and sends it to the movement action; otherwise it copies the linked position and facing, checks
   enter_state_20 and runs horse_enter_walk_state (step 0) or dispatch_horse_wave_action (step 1). */
void update_mounted_horse(uint32_t horse, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_y_distance, uint32_t *p_new_y_position, uint32_t *p_target_slot)
{
	uint32_t left_caller = 0, linked_object = 0;

	linked_object = OBJECT(horse)->link;
	if (OBJECT(linked_object)->action == 1u)
	{
		OBJECT(horse)->combat &= 0x3Fu;
		OBJECT(horse)->action = 0x28u;
		OBJECT(horse)->step = 0u;
		OBJECT(horse)->sub_step = 0u;
		nearby_player = linked_object;
		return;
	}
	*p_new_y_position = set_enemy_position_and_direction(*p_new_y_position, horse, linked_object);
	left_caller = 0u;
	left_caller = enter_state_20(horse, left_caller);
	if (left_caller != 0u)
	{
		nearby_player = linked_object;
		return;
	}
	switch (OBJECT(horse)->step)
	{
	case 0:
		nearby_player = linked_object;
		horse_enter_walk_state(horse);
		return;
	case 1:
		nearby_player = linked_object;
		dispatch_horse_wave_action(horse, p_x_position, p_y_position, p_speed_flag, p_y_distance, p_new_y_position, p_target_slot);
		return;
	}
}

/* Advances the step, clears wait and the second step byte, sets the colour byte of its three blocks and
   starts a fixed animation. */
void horse_enter_walk_state(uint32_t horse)
{
	OBJECT(horse)->step++;
	OBJECT(horse)->wait = 0u;
	OBJECT(horse)->sub_step = 0u;
	OBJECT(horse)->colour = 0x20u;
	OBJECT(horse + 0x80u)->colour = 0x20u;
	OBJECT(horse + 0x100u)->colour = 0x20u;
	OBJECT(horse)->animation = 0x29u;
	OBJECT(horse)->animation_flags = 0u;
}

/* Dispatches on the horse's second step byte: wait for the window and set a timer, count the timer down
   in the window, start a wave batch, or restart the cycle. */
void dispatch_horse_wave_action(uint32_t horse, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_wave_data)
{
	switch (OBJECT(horse)->sub_step)
	{
	case 0:
		*p_speed_y = start_group_timer_in_window(*p_speed_y, horse);
		return;
	case 1:
		*p_speed_y = check_group_window_decrement_timer(*p_speed_y, horse);
		return;
	case 2:
		horse_spawn_wave_rider(horse, p_x_position, p_y_position, p_speed_flag, p_speed_x, p_speed_y, p_wave_data);
		return;
	case 3:
		reset_horse_wave_cycle(horse);
		return;
	}
}

/* When the group is inside its window region, loads action_time_byte from a table indexed by
   difficulty_rank and advances the second step byte. */
uint32_t start_group_timer_in_window(uint32_t x_position, uint32_t group_object)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0;

	check_group_in_window(group_object, &x_position, &ignored, &inside_window);
	if (inside_window)
	{
		OBJECT(group_object)->action_time_byte = TABLE8(group_window_action_time_by_rank, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		OBJECT(group_object)->sub_step++;
	}
	return x_position;
}

/* When the group is inside its window region, counts action_time_byte down; when it was 1, clears the
   animation end flags of the object and its next block and advances the second step byte. */
uint32_t check_group_window_decrement_timer(uint32_t x_position, uint32_t group_object)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0;
	uint8_t action_time_byte = 0;

	check_group_in_window(group_object, &x_position, &ignored, &inside_window);
	if (inside_window)
	{
		action_time_byte = OBJECT(group_object)->action_time_byte;
		OBJECT(group_object)->action_time_byte = action_time_byte - 1u;
		if (action_time_byte == 1u)
		{
			OBJECT(group_object)->animation_flags &= ~4u;
			OBJECT(group_object + 0x80u)->animation_flags &= ~4u;
			OBJECT(group_object)->sub_step++;
		}
	}
	return x_position;
}

/* Once the animation has ended, clears its end flags, picks a script from the child script table by
   wait, starts that wave batch with initialise_wave_batch, steps wait around eight values and advances
   the second step byte. */
void horse_spawn_wave_rider(uint32_t horse, uint32_t *p_spawn_flags, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint16_t wait = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	if ((OBJECT(horse)->animation_flags & 4u) == 0u)
		return;
	OBJECT(horse)->animation_flags &= ~4u;
	OBJECT(horse + 0x80u)->animation_flags &= ~4u;
	wait = (uint16_t)(int8_t)OBJECT(horse)->wait;
	table_address = TABLE32(child_script_table_048f72, (uint32_t)(int16_t)(((wait & ~0xFFu) | TABLE8(rider_wave_script_low_bytes, (uint32_t)(int16_t)wait)) << 2));
	initialise_wave_batch(horse, table_address, &ignored, p_y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data);
	*p_spawn_flags = probe_x_0_7 & 0xFFu;
	OBJECT(horse)->wait++;
	OBJECT(horse)->wait &= 7u;
	OBJECT(horse)->sub_step++;
}

/* When the animation end flag is set, resets the second step byte to zero so the wave cycle starts over. */
void reset_horse_wave_cycle(uint32_t horse)
{
	if ((OBJECT(horse)->animation_flags & 4u) != 0u)
		OBJECT(horse)->sub_step = 0u;
}

/* Action 42: dispatches on the horse's step to reset_object_and_face_direction,
   launch_enemy_on_animation_end, horse_rear_up_check, horse_rear_down_check and the empty last step. */
void horse_mounted_action_handler(uint32_t horse, uint32_t *p_speed_data, uint32_t *p_direction)
{
	switch (OBJECT(horse)->step)
	{
	case 0:
		reset_object_and_face_direction(horse);
		return;
	case 1:
		launch_enemy_on_animation_end(horse, p_speed_data, p_direction);
		return;
	case 2:
		horse_rear_up_check(horse);
		return;
	case 3:
		horse_rear_down_check(horse);
		return;
	case 4:
		skip_mounted_action_step();
		return;
	}
}

/* Advances the step, clears flags bit 3 and the mirror flag, stops the object, sets the angle of its
   three blocks from the side it was hit from, plays a sound and starts a fixed animation. */
void reset_object_and_face_direction(uint32_t object)
{
	uint8_t angle = 0, sound_byte = 0;

	OBJECT(object)->step++;
	OBJECT(object)->flags &= ~8u;
	OBJECT(object)->mirrored = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	angle = 0x40u;
	if ((OBJECT(object)->hit & 0x80u) == 0u)
		angle = (uint8_t)(0u - angle);
	OBJECT(object)->angle = angle;
	OBJECT(object + 0x80u)->angle = angle;
	OBJECT(object + 0x100u)->angle = angle;
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
	OBJECT(object)->animation = 0x20u;
	OBJECT(object)->animation_flags = 0u;
}

/* When the animation has ended, advances the step, sets the draw order of its three blocks and launches
   the enemy itself along a fixed angle (mirrored by its facing) at a fixed speed with an upward
   acceleration. */
void launch_enemy_on_animation_end(uint32_t enemy, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction_byte = 0;
	uint32_t object = 0;

	if ((OBJECT(enemy)->animation_flags & 4u) == 0u)
		return;
	OBJECT(enemy)->step++;
	OBJECT(enemy)->animation_flags &= ~4u;
	OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
	OBJECT(enemy)->draw_order = 2u;
	OBJECT(enemy + 0x80u)->draw_order = 2u;
	OBJECT(enemy + 0x100u)->draw_order = 2u;
	direction_byte = 0xF0u;
	if ((int8_t)OBJECT(enemy)->angle < 0)
		direction_byte = (uint8_t)(0u - direction_byte);
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->y_acceleration = -0x40;
	speed = 0x300u;
	ground_distance_0_7 = 0x300u;
	object = enemy;
	*p_direction = set_sprite_direction_vector(direction_byte, speed, object);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Caps the fall speed; once the horse is falling and low enough it sets y to a fixed height, clears
   flags bit 5, advances the step and gives it a fixed upward speed with an upward acceleration. */
void horse_rear_up_check(uint32_t horse)
{
	if (OBJECT(horse)->y_speed < -0x700)
	{
		OBJECT(horse)->y_speed = -0x700;
		OBJECT(horse)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(horse)->y_speed >> 8u) < 0 && (int16_t)(OBJECT(horse)->y - 0x10u) <= 0x68)
	{
		OBJECT(horse)->y = 0x78u;
		OBJECT(horse)->flags &= 0xDFu;
		OBJECT(horse)->animation_flags &= ~4u;
		OBJECT(horse + 0x80u)->animation_flags &= ~4u;
		OBJECT(horse)->step++;
		OBJECT(horse)->x_acceleration = 0;
		OBJECT(horse)->x_speed = 0;
		OBJECT(horse)->y_speed = 0x180;
		OBJECT(horse)->y_acceleration = -0x40;
	}
}

/* Caps the fall speed; once the horse is falling and low enough it sets y to a fixed height, stops all
   its motion, clears the animation end flags and advances the step. */
void horse_rear_down_check(uint32_t horse)
{
	if (OBJECT(horse)->y_speed < -0x700)
	{
		OBJECT(horse)->y_speed = -0x700;
		OBJECT(horse)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(horse)->y_speed >> 8u) < 0 && (int16_t)(OBJECT(horse)->y - 0x10u) <= 0x68)
	{
		OBJECT(horse)->y = 0x78u;
		OBJECT(horse)->x_acceleration = 0;
		OBJECT(horse)->x_speed = 0;
		OBJECT(horse)->y_acceleration = 0;
		OBJECT(horse)->y_speed = 0;
		OBJECT(horse)->animation_flags &= ~4u;
		OBJECT(horse + 0x80u)->animation_flags &= ~4u;
		OBJECT(horse)->step++;
	}
}

/* An empty function that does nothing. */
void skip_mounted_action_step(void)
{
}

/* Loads the probe offsets from a table (the second x mirrored by the angle sign), dispatches on the
   object's action to the matching collision handler and then, when it has a linked object, moves that
   object to its x and to its y minus 32. */
void route_rider_collision_state(uint32_t rider, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint16_t linked_object_y = 0, second_probe_offset = 0;
	uint32_t linked_object_base = 0, linked_object_pointer = 0;
	uint32_t link = 0;

	*p_x_position = (*p_x_position & ~0xFFFFu) | rider_collision_probe_x;
	probe_x_8_15 = *p_x_position;
	probe_y_0_15 = rider_collision_probe_offsets[0];
	second_probe_offset = rider_collision_probe_offsets[1];
	second_probe_x_0_15 = second_probe_offset;
	*p_y_position = (*p_y_position & ~0xFFFFu) | rider_collision_probe_offsets[2];
	probe_tile_number_8_15 = *p_y_position;
	if ((int8_t)OBJECT(rider)->angle < 0)
		second_probe_x_0_15 = (uint16_t)(0u - second_probe_offset);
	switch (OBJECT(rider)->action)
	{
	case 0:
	case 10:
	case 11:
	case 12:
	case 13:
	case 17:
	case 18:
	case 20:
	case 21:
	case 27:
	case 28:
	case 29:
	case 30:
	case 31:
		rider_collision_route(*p_x_position, *p_y_position, rider, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		break;
	case 1:
		check_rider_idle_ground(*p_x_position, rider, p_y_position, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		break;
	case 2:
		check_rider_ground_and_collisions(*p_x_position, rider, p_y_position, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		break;
	case 3:
		rider_jump_fall_collision(*p_x_position, rider, p_y_position, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		break;
	case 4:
		horse_jump_collision_check(*p_x_position, rider, p_y_position, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		break;
	case 5:
		shot_environment_collision_check(*p_x_position, *p_y_position, rider, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		break;
	case 6:
		check_heavy_explosion_hit(*p_x_position, *p_y_position, rider, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		break;
	case 7:
		check_enemy_directional_hit(*p_x_position, *p_y_position, rider, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		break;
	case 8:
		dispatch_enemy_collision_phase(*p_x_position, *p_y_position, rider, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		break;
	case 9:
		dispatch_ground_collision_phase(*p_x_position, *p_y_position, rider, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		break;
	case 14:
		rider_state14_collision_check(*p_x_position, *p_y_position, rider, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		break;
	case 15:
		rider_state15_collision_check(*p_x_position, *p_y_position, rider, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		break;
	case 16:
		dispatch_rider_combat_state(*p_x_position, *p_y_position, rider, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		break;
	case 19:
		dispatch_rider_motion_state(*p_x_position, *p_y_position, rider, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		break;
	case 22:
		check_light_explosion_hit(*p_x_position, *p_y_position, rider, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		break;
	case 23:
		dispatch_enemy_drift_state(*p_x_position, *p_y_position, rider, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		break;
	case 24:
	case 26:
		rider_collision_dispatch_state_0(rider, p_x_position, p_y_position, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		break;
	case 25:
		rider_check_shot_collision_state_10(*p_x_position, rider, p_y_position, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		break;
	case 32:
	case 33:
		dispatch_rider_map_fall(*p_x_position, *p_y_position, rider, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		break;
	case 34:
		dispatch_rider_step_update(*p_x_position, *p_y_position, rider, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		break;
	case 35:
		dispatch_rider_position_update(*p_x_position, *p_y_position, rider, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		break;
	case 36:
	case 37:
		dispatch_rider_spawn_map_check(*p_x_position, *p_y_position, rider, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		break;
	case 38:
		rider_check_ground_collision(*p_x_position, *p_y_position, rider, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
		break;
	}
	link = OBJECT(rider)->link;
	linked_object_pointer = link;
	if (link != 0u)
	{
		linked_object_base = linked_object_pointer;
		*p_updated_y_position = (*p_updated_y_position & ~0xFFFFu) | OBJECT(rider)->x;
		fetch_x_offset_0_7 = *p_updated_y_position;
		linked_object_y = (uint16_t)(OBJECT(rider)->y - 0x20u);
		OBJECT(linked_object_base)->x = *p_updated_y_position;
		OBJECT(linked_object_base)->y = linked_object_y;
	}
}

/* Refreshes part priorities and draw order from the map, then with step 0 it probes the ground, snaps
   onto it, starts animation 0 and sets a random wait, and with later steps probes two points and
   switches to action 6 or 7 when the ground is missing, or picks the landing, walk or idle handler from
   the tile kind. */
void rider_collision_route(uint16_t x_position, uint32_t y_position, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_landing_y, uint32_t *p_target_slot)
{
	uint32_t landing_y = *p_landing_y;
	uint32_t ground_found = 0, ignored_4 = 0;
	uint16_t speed_x = 0, y_position_2 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0, probe_y_position = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position_2 = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(x_position, y_position_2, y_position, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
		if (OBJECT(rider)->step != 0u)
		{
			landing_y = (uint16_t)second_probe_x_0_15;
			fetch_x_offset_0_7 = landing_y;
			y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			y_position_3 = (uint16_t)y_position;
			check_sprite_collision(y_position, rider, 0u, p_collision_tile, p_y_distance, &landing_y, &y_position_3, p_target_slot, &ground_found, &ignored_4);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (ground_found == 0u)
			{
				OBJECT(rider)->action = 6u;
				OBJECT(rider)->step = 0u;
				OBJECT(rider)->x_acceleration = 0;
				OBJECT(rider)->x_speed = 0;
				OBJECT(rider)->y_acceleration = 0;
				OBJECT(rider)->y_speed = 0;
			}
			else if ((uint8_t)probe_tile_kind_0_15 != 3u)
			{
				x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
				landing_y = x_position;
				fetch_x_offset_0_7 = landing_y;
				y_position_3 = (uint16_t)probe_y_0_15;
				check_sprite_collision(y_position, rider, 0u, p_collision_tile, p_y_distance, &landing_y, &y_position_3, p_target_slot, &ground_found, &ignored_4);
				probe_tile_kind_0_15 = *p_collision_tile;
				if (ground_found == 0u)
				{
					OBJECT(rider)->action = 7u;
					OBJECT(rider)->step = 0u;
					OBJECT(rider)->x_acceleration = 0;
					OBJECT(rider)->x_speed = 0;
					OBJECT(rider)->y_acceleration = 0;
					OBJECT(rider)->y_speed = 0;
				}
				else
				{
					switch ((uint8_t)probe_tile_kind_0_15)
					{
					case 3:
						x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
						y_position_2 = probe_y_0_15 & 0xFFFFu;
						speed_x = second_probe_x_0_15 & 0xFFFFu;
						y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
						check_horse_landing(x_position, y_position_2, speed_x, y_position, rider, p_collision_tile, p_y_distance, &landing_y, p_target_slot);
						break;
					case 1:
						face_right_walk_state(rider);
						break;
					case 2:
						face_left_walk_state(rider);
						break;
					case 4:
						enemy_set_walk_state(rider);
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
						enemy_set_idle_state(rider);
						break;
					case 8:
						enemy_set_special_state(rider);
						break;
					}
				}
			}
			else
			{
				*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(rider)->y += *p_y_distance;
				x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
				y_position_2 = probe_y_0_15 & 0xFFFFu;
				speed_x = second_probe_x_0_15 & 0xFFFFu;
				y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				check_horse_landing(x_position, y_position_2, speed_x, y_position, rider, p_collision_tile, p_y_distance, &landing_y, p_target_slot);
			}
		}
		else
		{
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			landing_y = x_position;
			fetch_x_offset_0_7 = landing_y;
			probe_y_position = (uint16_t)probe_y_0_15;
			check_sprite_collision(y_position, rider, 0u, p_collision_tile, p_y_distance, &landing_y, &probe_y_position, p_target_slot, &ground_found, &ignored_4);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (ground_found == 0u)
			{
				OBJECT(rider)->action = 7u;
				OBJECT(rider)->step = 0u;
				OBJECT(rider)->x_acceleration = 0;
				OBJECT(rider)->x_speed = 0;
				OBJECT(rider)->y_acceleration = 0;
				OBJECT(rider)->y_speed = 0;
			}
			else
			{
				OBJECT(rider)->step++;
				*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(rider)->y += *p_y_distance;
				OBJECT(rider)->animation = 0u;
				OBJECT(rider)->animation_flags = 0u;
				probe_y_position = generate_random_seed(probe_y_position);
				OBJECT(rider)->wait = ((uint8_t)probe_y_position >> 4) + 1u;
			}
		}
	}
	*p_landing_y = (*p_landing_y & 0xFFFF0000u) | (landing_y & 0xFFFFu);
}

/* Probes the ground at the second point and, unless it is a tile of kind 3, stops the object in action
   5; otherwise it probes the first point and switches to action 7 when it is empty, or flips the
   object's direction when it is blocked. */
void check_horse_landing(uint16_t x_position, uint16_t y_position, uint16_t speed_x, uint32_t tile_number, uint32_t horse, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_new_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t new_y_position = 0, y_position_2 = 0;

	new_y_position = speed_x;
	fetch_x_offset_0_7 = new_y_position;
	y_position_2 = (uint16_t)(tile_number + 0x48u);
	probe_tile_number_8_15 = tile_number;
	check_sprite_collision(tile_number, horse, 0u, p_tile_result, p_y_distance, &new_y_position, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_result;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
	{
		OBJECT(horse)->action = 5u;
		OBJECT(horse)->step = 0u;
		OBJECT(horse)->x_acceleration = 0;
		OBJECT(horse)->x_speed = 0;
		OBJECT(horse)->y_acceleration = 0;
		OBJECT(horse)->y_speed = 0;
	}
	else
	{
		new_y_position = x_position;
		fetch_x_offset_0_7 = new_y_position;
		y_position_2 = y_position;
		probe_tile_number_8_15 = tile_number;
		check_sprite_collision(tile_number, horse, 0u, p_tile_result, p_y_distance, &new_y_position, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_tile_result;
		if (ground_found == 0u)
		{
			OBJECT(horse)->action = 7u;
			OBJECT(horse)->step = 0u;
			OBJECT(horse)->x_acceleration = 0;
			OBJECT(horse)->x_speed = 0;
			OBJECT(horse)->y_acceleration = 0;
			OBJECT(horse)->y_speed = 0;
		}
		else
			flip_object_direction(horse);
	}
	*p_new_y_position = (*p_new_y_position & 0xFFFF0000u) | (new_y_position & 0xFFFFu);
}

/* Negates the angle of the object and its next two blocks, switches it to action 1 with step 0 and
   zeroes its speeds and accelerations. */
void flip_object_direction(uint32_t object)
{
	OBJECT(object)->angle = 0u - OBJECT(object)->angle;
	OBJECT(object + 0x80u)->angle = 0u - OBJECT(object + 0x80u)->angle;
	OBJECT(object + 0x100u)->angle = 0u - OBJECT(object + 0x100u)->angle;
	OBJECT(object)->action = 1u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Unused: Switches the object to action 8 or 9 when flag bit 9 or 10 is set, otherwise to action 5, with
   step 0 and its speeds and accelerations zeroed. */
void horse_choose_action_5_8_or_9_by_flags(uint16_t flags, uint32_t object)
{
	if ((flags & 0x200u) != 0u)
	{
		horse_set_action_8_clear_motion(object);
		return;
	}
	if ((flags & 0x400u) != 0u)
	{
		horse_set_action_9_clear_motion(object);
		return;
	}
	OBJECT(object)->action = 5u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Unused: Sets the object's action to 8, step to 0 and zeroes its speeds and accelerations. */
void horse_set_action_8_clear_motion(uint32_t object)
{
	OBJECT(object)->action = 8u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Unused: Sets the object's action to 9, step to 0 and zeroes its speeds and accelerations. */
void horse_set_action_9_clear_motion(uint32_t object)
{
	OBJECT(object)->action = 9u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Plain wrapper that calls flip_object_direction. */
void flip_object_direction_wrapper(uint32_t object)
{
	flip_object_direction(object);
}

/* Sets the action to 4 when the object's angle is negative and to 3 otherwise, with step 0 and its
   speeds and accelerations zeroed. */
void face_right_walk_state(uint32_t object)
{
	if ((int8_t)OBJECT(object)->angle < 0)
	{
		OBJECT(object)->action = 4u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return;
	}
	OBJECT(object)->action = 3u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the action to 3 when the object's angle is negative and to 4 otherwise, with step 0 and its
   speeds and accelerations zeroed. */
void face_left_walk_state(uint32_t object)
{
	if ((int8_t)OBJECT(object)->angle < 0)
	{
		OBJECT(object)->action = 3u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return;
	}
	OBJECT(object)->action = 4u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's action to 2, step to 0 and zeroes its speeds and accelerations. */
void enemy_set_walk_state(uint32_t enemy)
{
	OBJECT(enemy)->action = 2u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
}

/* Empty handler that does nothing for this enemy state. */
void enemy_state_noop_a(void)
{
}

/* Empty handler that does nothing for this enemy state. */
void enemy_state_noop_b(void)
{
}

/* Sets the object's action to 1, step to 0 and zeroes its speeds and accelerations. */
void enemy_set_idle_state(uint32_t enemy)
{
	OBJECT(enemy)->action = 1u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
}

/* Sets the enemy to state 38 and clears its speed and direction fields. */
void enemy_set_special_state(uint32_t enemy)
{
	OBJECT(enemy)->action = 0x26u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
}

/* State 1 ground check of a rider: on its first step it probes the ground under it (dropping to state 7
   when there is none), starts animation 1 and sets its speed along its angle; on later steps it probes
   ahead and below, dropping to state 6 or 7 without ground, landing through check_horse_landing, or
   choosing flip, walk, idle or aim from the ground tile kind. */
void check_rider_idle_ground(uint16_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_new_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint16_t speed_x = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	tile_number = (tile_number & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(tile_number, y_position, *p_collision_tile, rider, p_tile_result, p_y_distance, p_new_y_position, &ignored, &ignored_2);
	if (OBJECT(rider)->step == 0u)
	{
		tile_number = (tile_number & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_new_y_position = (*p_new_y_position & ~0xFFFFu) | tile_number;
		fetch_x_offset_0_7 = *p_new_y_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(*p_collision_tile, rider, 0u, p_tile_result, p_y_distance, p_new_y_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_tile_result;
		if (ground_found == 0u)
		{
			OBJECT(rider)->action = 7u;
			OBJECT(rider)->step = 0u;
			OBJECT(rider)->x_acceleration = 0;
			OBJECT(rider)->x_speed = 0;
			OBJECT(rider)->y_acceleration = 0;
			OBJECT(rider)->y_speed = 0;
			return;
		}
		OBJECT(rider)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->y += *p_y_distance;
		OBJECT(rider)->animation = 1u;
		OBJECT(rider)->animation_flags = 0u;
		*p_tile_result = (*p_tile_result & ~0xFFu) | OBJECT(rider)->angle;
		object = rider;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | OBJECT(object)->speed;
		ground_distance_0_7 = *p_y_distance;
		*p_new_y_position = set_sprite_direction_vector(*p_tile_result, *p_y_distance, object);
		return;
	}
	*p_new_y_position = (*p_new_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_new_y_position;
	*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	y_position_2 = (uint16_t)*p_collision_tile;
	check_sprite_collision(*p_collision_tile, rider, 0u, p_tile_result, p_y_distance, p_new_y_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_tile_result;
	if (ground_found == 0u)
	{
		OBJECT(rider)->action = 6u;
		OBJECT(rider)->step = 0u;
		OBJECT(rider)->x_acceleration = 0;
		OBJECT(rider)->x_speed = 0;
		OBJECT(rider)->y_acceleration = 0;
		OBJECT(rider)->y_speed = 0;
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 3u)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->y += *p_y_distance;
		tile_number = (tile_number & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		speed_x = second_probe_x_0_15 & 0xFFFFu;
		*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_horse_landing(tile_number, y_position, speed_x, *p_collision_tile, rider, p_tile_result, p_y_distance, p_new_y_position, p_target_slot);
		return;
	}
	tile_number = (tile_number & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_new_y_position = (*p_new_y_position & ~0xFFFFu) | tile_number;
	fetch_x_offset_0_7 = *p_new_y_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(*p_collision_tile, rider, 0u, p_tile_result, p_y_distance, p_new_y_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_tile_result;
	if (ground_found == 0u)
	{
		OBJECT(rider)->action = 7u;
		OBJECT(rider)->step = 0u;
		OBJECT(rider)->x_acceleration = 0;
		OBJECT(rider)->x_speed = 0;
		OBJECT(rider)->y_acceleration = 0;
		OBJECT(rider)->y_speed = 0;
		return;
	}
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(rider)->y += *p_y_distance;
	switch ((uint8_t)probe_tile_kind_0_15)
	{
	case 3:
		flip_object_direction_wrapper(rider);
		return;
	case 1:
		face_right_walk_state(rider);
		return;
	case 2:
		face_left_walk_state(rider);
		return;
	case 4:
		enemy_set_walk_state(rider);
		return;
	case 5:
		enemy_state_noop_a();
		return;
	case 6:
		enemy_state_noop_b();
		return;
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		enemy_set_idle_state(rider);
		return;
	case 0:
		aim_at_sprite_from_window_wrapper(tile_number, rider, p_collision_tile, p_y_distance, p_new_y_position, p_target_slot);
		return;
	}
}

/* Calls aim_at_sprite_from_window and merges the returned distance and target_y into the caller's output
   pointers. */
void aim_at_sprite_from_window_wrapper(uint8_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	aim_at_sprite_from_window(aim_angle, enemy, p_found_flags, p_distance, p_target_y, p_sprite_slot);
}

/* Unused: Runs aim_at_sprite_from_window unless the low five bits of the object's x byte are 30 or more
   and a random roll is under 64; then flag bit 9 (roll 32 to 63) selects state 8 and flag bit 10 (roll
   under 32) selects state 9, otherwise it still aims. */
void horse_random_aim_or_action_8_or_9_by_flags(uint8_t aim_angle, uint32_t found_flags, uint16_t state_flags, uint32_t random_seed, uint32_t object)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	random_seed = (random_seed & ~0xFFu) | (uint8_t)(OBJECT(object)->x_fixed >> 16u);
	random_seed = random_seed & ~0xE0u;
	if ((uint8_t)random_seed < 0x1Eu)
	{
		aim_at_sprite_from_window(aim_angle, object, &found_flags, &ignored, &ignored_2, &ignored_3);
		return;
	}
	random_seed = generate_random_seed(random_seed);
	if ((uint8_t)random_seed >= 0x40u)
	{
		aim_at_sprite_from_window(aim_angle, object, &found_flags, &ignored, &ignored_2, &ignored_3);
		return;
	}
	if ((uint8_t)random_seed >= 0x20u)
	{
		if ((state_flags & 0x200u) != 0u)
		{
			horse_set_action_8_clear_motion(object);
			return;
		}
		aim_at_sprite_from_window(aim_angle, object, &found_flags, &ignored, &ignored_2, &ignored_3);
		return;
	}
	if ((state_flags & 0x400u) == 0u)
	{
		aim_at_sprite_from_window(aim_angle, object, &found_flags, &ignored, &ignored_2, &ignored_3);
		return;
	}
	horse_set_action_9_clear_motion(object);
}

/* Window-gated check for a nearby attack: outside the window, or with no link, it only runs
   check_sprite_type_for_aim; inside the window and linked, it first waits out its wait timer and then
   sets state 24 with its step and speeds cleared before running the same check. */
void aim_at_sprite_from_window(uint16_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0;
	uint8_t wait = 0;

	check_group_in_window(enemy, p_target_y, &ignored, &inside_window);
	if (inside_window == 0u || OBJECT(enemy)->link == 0u)
	{
		aim_angle = (aim_angle & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		check_sprite_type_for_aim(aim_angle, enemy, p_found_flags, p_distance, p_target_y, p_sprite_slot);
		return;
	}
	if (OBJECT(enemy)->wait != 0u)
	{
		wait = OBJECT(enemy)->wait;
		OBJECT(enemy)->wait = wait - 1u;
		if (wait != 1u)
		{
			return;
		}
	}
	OBJECT(enemy)->action = 0x18u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
	aim_angle = (aim_angle & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	check_sprite_type_for_aim(aim_angle, enemy, p_found_flags, p_distance, p_target_y, p_sprite_slot);
}

/* State 2 ground check of a rider: on its first step it probes the ground under it (dropping to state 7
   when there is none), starts animation 2 and sets its speed along its angle; later it probes ahead and
   below, dropping to state 6 or 7 without ground, turning around or going to state 22 at a drop ahead,
   or choosing walk, idle, special or aim from the ground tile kind. */
void check_rider_ground_and_collisions(uint16_t direction, uint32_t rider, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_collision_y, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	direction = (direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(direction, y_position, *p_tile_number, rider, p_collision_tile, p_collision_distance, p_collision_y, &ignored, &ignored_2);
	if (OBJECT(rider)->step == 0u)
	{
		direction = (direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_collision_y = (*p_collision_y & ~0xFFFFu) | direction;
		fetch_x_offset_0_7 = *p_collision_y;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(*p_tile_number, rider, 0u, p_collision_tile, p_collision_distance, p_collision_y, &y_position_2, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
		{
			OBJECT(rider)->action = 7u;
			OBJECT(rider)->step = 0u;
			OBJECT(rider)->x_acceleration = 0;
			OBJECT(rider)->x_speed = 0;
			OBJECT(rider)->y_acceleration = 0;
			OBJECT(rider)->y_speed = 0;
			return;
		}
		OBJECT(rider)->step++;
		*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->y += *p_collision_distance;
		OBJECT(rider)->animation = 2u;
		OBJECT(rider)->animation_flags = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | OBJECT(rider)->angle;
		object = rider;
		*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | OBJECT(object)->speed;
		ground_distance_0_7 = *p_collision_distance;
		*p_collision_y = set_sprite_direction_vector(*p_collision_tile, *p_collision_distance, object);
		return;
	}
	*p_collision_y = (*p_collision_y & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_collision_y;
	*p_tile_number = (*p_tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	y_position_2 = (uint16_t)*p_tile_number;
	check_sprite_collision(*p_tile_number, rider, 0u, p_collision_tile, p_collision_distance, p_collision_y, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		OBJECT(rider)->action = 6u;
		OBJECT(rider)->step = 0u;
		OBJECT(rider)->x_acceleration = 0;
		OBJECT(rider)->x_speed = 0;
		OBJECT(rider)->y_acceleration = 0;
		OBJECT(rider)->y_speed = 0;
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 3u)
	{
		*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->y += *p_collision_distance;
		*p_collision_y = (*p_collision_y & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
		fetch_x_offset_0_7 = *p_collision_y;
		*p_tile_number = (*p_tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		y_position_2 = (uint16_t)(*p_tile_number + 0x48u);
		check_sprite_collision(*p_tile_number, rider, 0u, p_collision_tile, p_collision_distance, p_collision_y, &y_position_2, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found && (uint8_t)probe_tile_kind_0_15 == 3u)
		{
			direction = (direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			*p_collision_y = (*p_collision_y & ~0xFFFFu) | direction;
			fetch_x_offset_0_7 = *p_collision_y;
			y_position_2 = (uint16_t)probe_y_0_15;
			check_sprite_collision(*p_tile_number, rider, 0u, p_collision_tile, p_collision_distance, p_collision_y, &y_position_2, p_target_slot, &ground_found, &ignored_3);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (ground_found)
			{
				enemy_flip_facing_walk(rider);
				return;
			}
			OBJECT(rider)->action = 7u;
			OBJECT(rider)->step = 0u;
			OBJECT(rider)->x_acceleration = 0;
			OBJECT(rider)->x_speed = 0;
			OBJECT(rider)->y_acceleration = 0;
			OBJECT(rider)->y_speed = 0;
			return;
		}
		OBJECT(rider)->action = 0x16u;
		OBJECT(rider)->step = 0u;
		OBJECT(rider)->x_acceleration = 0;
		OBJECT(rider)->x_speed = 0;
		OBJECT(rider)->y_acceleration = 0;
		OBJECT(rider)->y_speed = 0;
		return;
	}
	direction = (direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_collision_y = (*p_collision_y & ~0xFFFFu) | direction;
	fetch_x_offset_0_7 = *p_collision_y;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(*p_tile_number, rider, 0u, p_collision_tile, p_collision_distance, p_collision_y, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		OBJECT(rider)->action = 7u;
		OBJECT(rider)->step = 0u;
		OBJECT(rider)->x_acceleration = 0;
		OBJECT(rider)->x_speed = 0;
		OBJECT(rider)->y_acceleration = 0;
		OBJECT(rider)->y_speed = 0;
		return;
	}
	*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(rider)->y += *p_collision_distance;
	switch ((uint8_t)probe_tile_kind_0_15)
	{
	case 1:
		face_right_walk_state(rider);
		return;
	case 2:
		face_left_walk_state(rider);
		return;
	case 5:
		enemy_state_noop_a();
		return;
	case 6:
		enemy_state_noop_b();
		return;
	case 0:
	case 7:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		enemy_set_idle_state(rider);
		return;
	case 8:
		enemy_set_special_state(rider);
		return;
	case 3:
		enemy_flip_facing_walk_wrapper(rider);
		return;
	case 4:
		horse_aim_at_sprite(direction, rider, p_tile_number, p_collision_distance, p_collision_y, p_target_slot);
		return;
	}
}

/* Reverses the enemy's facing direction and sets it to state 2, clearing speed and direction fields. */
void enemy_flip_facing_walk(uint32_t enemy)
{
	OBJECT(enemy)->angle = 0u - OBJECT(enemy)->angle;
	OBJECT(enemy + 0x80u)->angle = 0u - OBJECT(enemy + 0x80u)->angle;
	OBJECT(enemy + 0x100u)->angle = 0u - OBJECT(enemy + 0x100u)->angle;
	OBJECT(enemy)->action = 2u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
}

/* Unused: Puts the object in state 22 with its step and speeds cleared, unless flag bit 9 or bit 10 is
   set, which sends it to the state 23 or the state 9 setter instead. */
void rider_choose_action_22_23_or_9_by_flags(uint16_t flags, uint32_t object)
{
	if ((flags & 0x200u) != 0u)
	{
		rider_set_action_23_clear_motion(object);
		return;
	}
	if ((flags & 0x400u) != 0u)
	{
		rider_set_action_9_clear_motion(object);
		return;
	}
	OBJECT(object)->action = 0x16u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Unused: Puts the object in state 23 with its step and speeds cleared. */
void rider_set_action_23_clear_motion(uint32_t object)
{
	OBJECT(object)->action = 0x17u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Unused: Puts the object in state 9 with its step and speeds cleared. */
void rider_set_action_9_clear_motion(uint32_t object)
{
	OBJECT(object)->action = 9u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Reverses the enemy's facing direction and sets it to state 2, clearing speed and direction fields. */
void enemy_flip_facing_walk_wrapper(uint32_t enemy)
{
	enemy_flip_facing_walk(enemy);
}

/* Aims the horse at a target sprite from its window position and merges the distance and target Y into
   the output pointers. */
void horse_aim_at_sprite(uint8_t aim_angle, uint32_t horse, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	aim_at_sprite_from_window_merge(aim_angle, horse, p_found_flags, p_distance, p_target_y, p_sprite_slot);
}

/* Unused: Runs aim_at_sprite_from_window_merge unless the low five bits of the enemy's x byte are 30 or
   more and a random roll is under 64; then flag bit 9 (roll 32 to 63) puts it in state 23 and flag bit
   10 (roll under 32) in state 9, otherwise it still aims. */
void rider_random_aim_or_action_23_or_9_by_flags(uint8_t aim_angle, uint32_t found_flags, uint16_t spawn_flags, uint32_t seed, uint32_t enemy)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	seed = (seed & ~0xFFu) | (uint8_t)(OBJECT(enemy)->x_fixed >> 16u);
	seed = seed & ~0xE0u;
	if ((uint8_t)seed < 0x1Eu)
	{
		aim_at_sprite_from_window_merge(aim_angle, enemy, &found_flags, &ignored, &ignored_2, &ignored_3);
		return;
	}
	seed = generate_random_seed(seed);
	if ((uint8_t)seed >= 0x40u)
	{
		aim_at_sprite_from_window_merge(aim_angle, enemy, &found_flags, &ignored, &ignored_2, &ignored_3);
		return;
	}
	if ((uint8_t)seed >= 0x20u)
	{
		if ((spawn_flags & 0x200u) != 0u)
		{
			rider_set_action_23_clear_motion(enemy);
			return;
		}
		aim_at_sprite_from_window_merge(aim_angle, enemy, &found_flags, &ignored, &ignored_2, &ignored_3);
		return;
	}
	if ((spawn_flags & 0x400u) == 0u)
	{
		aim_at_sprite_from_window_merge(aim_angle, enemy, &found_flags, &ignored, &ignored_2, &ignored_3);
		return;
	}
	rider_set_action_9_clear_motion(enemy);
}

/* Calls aim_at_sprite_from_window and merges the returned distance and target_y into the caller's output
   pointers. */
void aim_at_sprite_from_window_merge(uint8_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	aim_at_sprite_from_window(aim_angle, enemy, p_found_flags, p_distance, p_target_y, p_sprite_slot);
}

/* Handles the horse's jump arc, checks map and sprite collisions each frame, resets the horse to state 7
   when no ground is found, or switches to a landing or idle/aim state based on the collision tile. */
void rider_jump_fall_collision(uint16_t y_position, uint32_t horse, uint32_t *p_tile_number, uint32_t *p_collision_result, uint32_t *p_y_distance, uint32_t *p_y_offset, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint16_t adjusted_probe_y = 0, speed_x = 0, y_position_2 = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(horse, left_caller);
	if (left_caller != 0u)
	{
		return;
	}
	y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position_2 = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(y_position, y_position_2, *p_tile_number, horse, p_collision_result, p_y_distance, p_y_offset, &ignored_2, &ignored);
	if (OBJECT(horse)->step == 0u)
	{
		y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_y_offset = (*p_y_offset & ~0xFFFFu) | y_position;
		fetch_x_offset_0_7 = *p_y_offset;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(*p_tile_number, horse, 0u, p_collision_result, p_y_distance, p_y_offset, &y_position_3, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_result;
		if (ground_found == 0u)
		{
			OBJECT(horse)->action = 7u;
			OBJECT(horse)->step = 0u;
			OBJECT(horse)->x_acceleration = 0;
			OBJECT(horse)->x_speed = 0;
			OBJECT(horse)->y_acceleration = 0;
			OBJECT(horse)->y_speed = 0;
			return;
		}
		OBJECT(horse)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(horse)->y += *p_y_distance;
		OBJECT(horse)->animation = 3u;
		OBJECT(horse)->animation_flags = 0u;
		*p_collision_result = (*p_collision_result & ~0xFFu) | 0x20u;
		if ((int8_t)OBJECT(horse)->angle < 0)
			*p_collision_result = (*p_collision_result & ~0xFFu) | (uint8_t)(0u - *p_collision_result);
		object = horse;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | OBJECT(object)->speed;
		ground_distance_0_7 = *p_y_distance;
		*p_y_offset = set_sprite_direction_vector(*p_collision_result, *p_y_distance, object);
		return;
	}
	*p_y_offset = (*p_y_offset & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_y_offset;
	*p_tile_number = (*p_tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	y_position_3 = (uint16_t)*p_tile_number;
	check_sprite_collision(*p_tile_number, horse, 0u, p_collision_result, p_y_distance, p_y_offset, &y_position_3, &ignored, &ground_found, &ignored_3);
	if (ground_found && (uint8_t)*p_collision_result == 3u)
	{
		y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position_2 = probe_y_0_15 & 0xFFFFu;
		speed_x = second_probe_x_0_15 & 0xFFFFu;
		*p_tile_number = (*p_tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_horse_landing(y_position, y_position_2, speed_x, *p_tile_number, horse, p_collision_result, p_y_distance, p_y_offset, p_target_slot);
		return;
	}
	y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_y_offset = (*p_y_offset & ~0xFFFFu) | y_position;
	fetch_x_offset_0_7 = *p_y_offset;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_sprite_collision(*p_tile_number, horse, 0u, p_collision_result, p_y_distance, p_y_offset, &y_position_3, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_result;
	if (ground_found == 0u)
	{
		adjusted_probe_y = (uint16_t)(probe_y_0_15 - 8u);
		probe_y_0_15 = adjusted_probe_y;
		y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_y_offset = (*p_y_offset & ~0xFFFFu) | y_position;
		fetch_x_offset_0_7 = *p_y_offset;
		y_position_3 = adjusted_probe_y;
		check_sprite_collision(*p_tile_number, horse, 0u, p_collision_result, p_y_distance, p_y_offset, &y_position_3, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_result;
		if (ground_found == 0u)
		{
			OBJECT(horse)->action = 7u;
			OBJECT(horse)->step = 0u;
			OBJECT(horse)->x_acceleration = 0;
			OBJECT(horse)->x_speed = 0;
			OBJECT(horse)->y_acceleration = 0;
			OBJECT(horse)->y_speed = 0;
			return;
		}
		OBJECT(horse)->y -= 8u;
	}
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(horse)->y += *p_y_distance;
	switch ((uint8_t)probe_tile_kind_0_15)
	{
	case 3:
		flip_object_direction_wrapper(horse);
		return;
	case 4:
		enemy_set_walk_state(horse);
		return;
	case 5:
		enemy_state_noop_a();
		return;
	case 6:
		enemy_state_noop_b();
		return;
	case 0:
	case 7:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		enemy_set_idle_state(horse);
		return;
	case 8:
		enemy_set_special_state(horse);
		return;
	case 1:
		aim_or_reset_if_facing_right(y_position, horse, p_tile_number, p_y_distance, p_y_offset, p_target_slot);
		return;
	case 2:
		aim_or_reset_if_facing_left(y_position, horse, p_tile_number, p_y_distance, p_y_offset, p_target_slot);
		return;
	}
}

/* Aims at a sprite from a window when the enemy faces right, otherwise resets the enemy's state and
   timers. */
void aim_or_reset_if_facing_right(uint8_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	if ((int8_t)OBJECT(enemy)->angle >= 0)
	{
		aim_at_sprite_from_window_call(aim_angle, enemy, p_found_flags, p_distance, p_target_y, p_sprite_slot);
		return;
	}
	OBJECT(enemy)->action = 4u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
}

/* Calls aim_at_sprite_from_window and merges the returned distance and target_y into the caller's output
   pointers. */
void aim_at_sprite_from_window_call(uint8_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	aim_at_sprite_from_window(aim_angle, enemy, p_found_flags, p_distance, p_target_y, p_sprite_slot);
}

/* Aims at a sprite from a window when the enemy faces left, otherwise resets the enemy's state and
   timers. */
void aim_or_reset_if_facing_left(uint8_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	if ((int8_t)OBJECT(enemy)->angle < 0)
	{
		aim_at_sprite_from_window_call(aim_angle, enemy, p_found_flags, p_distance, p_target_y, p_sprite_slot);
		return;
	}
	OBJECT(enemy)->action = 4u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
}

/* State 4 ground check of a horse rider: on its first step it probes the ground, starts animation 4 and
   sets its speed along a fixed angle mirrored by its facing; later it probes ahead and below (retrying 8
   units higher), dropping to state 7 without ground, landing through check_horse_landing, or choosing
   walk, idle, special or a facing-dependent aim or state 3 reset from the ground tile kind. */
void horse_jump_collision_check(uint16_t y_position, uint32_t horse, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_new_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint16_t adjusted_probe_y = 0, speed_x = 0, y_position_2 = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(horse, left_caller);
	if (left_caller != 0u)
	{
		return;
	}
	y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position_2 = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(y_position, y_position_2, *p_tile_number, horse, p_collision_tile, p_collision_distance, p_new_y_position, &ignored_2, &ignored);
	if (OBJECT(horse)->step == 0u)
	{
		y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_new_y_position = (*p_new_y_position & ~0xFFFFu) | y_position;
		fetch_x_offset_0_7 = *p_new_y_position;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(*p_tile_number, horse, 0u, p_collision_tile, p_collision_distance, p_new_y_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
		{
			OBJECT(horse)->action = 7u;
			OBJECT(horse)->step = 0u;
			OBJECT(horse)->x_acceleration = 0;
			OBJECT(horse)->x_speed = 0;
			OBJECT(horse)->y_acceleration = 0;
			OBJECT(horse)->y_speed = 0;
			return;
		}
		OBJECT(horse)->step++;
		*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(horse)->y += *p_collision_distance;
		OBJECT(horse)->animation = 4u;
		OBJECT(horse)->animation_flags = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x60u;
		if ((int8_t)OBJECT(horse)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		object = horse;
		*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | OBJECT(object)->speed;
		ground_distance_0_7 = *p_collision_distance;
		*p_new_y_position = set_sprite_direction_vector(*p_collision_tile, *p_collision_distance, object);
		return;
	}
	*p_new_y_position = (*p_new_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_new_y_position;
	*p_tile_number = (*p_tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	y_position_3 = (uint16_t)*p_tile_number;
	check_sprite_collision(*p_tile_number, horse, 0u, p_collision_tile, p_collision_distance, p_new_y_position, &y_position_3, &ignored, &ground_found, &ignored_3);
	if (ground_found && (uint8_t)*p_collision_tile == 3u)
	{
		y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position_2 = probe_y_0_15 & 0xFFFFu;
		speed_x = second_probe_x_0_15 & 0xFFFFu;
		*p_tile_number = (*p_tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_horse_landing(y_position, y_position_2, speed_x, *p_tile_number, horse, p_collision_tile, p_collision_distance, p_new_y_position, p_target_slot);
		return;
	}
	y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_new_y_position = (*p_new_y_position & ~0xFFFFu) | y_position;
	fetch_x_offset_0_7 = *p_new_y_position;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_sprite_collision(*p_tile_number, horse, 0u, p_collision_tile, p_collision_distance, p_new_y_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		adjusted_probe_y = (uint16_t)(probe_y_0_15 - 8u);
		probe_y_0_15 = adjusted_probe_y;
		y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_new_y_position = (*p_new_y_position & ~0xFFFFu) | y_position;
		fetch_x_offset_0_7 = *p_new_y_position;
		y_position_3 = adjusted_probe_y;
		check_sprite_collision(*p_tile_number, horse, 0u, p_collision_tile, p_collision_distance, p_new_y_position, &y_position_3, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
		{
			OBJECT(horse)->action = 7u;
			OBJECT(horse)->step = 0u;
			OBJECT(horse)->x_acceleration = 0;
			OBJECT(horse)->x_speed = 0;
			OBJECT(horse)->y_acceleration = 0;
			OBJECT(horse)->y_speed = 0;
			return;
		}
		OBJECT(horse)->y -= 8u;
	}
	*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(horse)->y += *p_collision_distance;
	switch ((uint8_t)probe_tile_kind_0_15)
	{
	case 3:
		y_position = (y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position_2 = probe_y_0_15 & 0xFFFFu;
		speed_x = second_probe_x_0_15 & 0xFFFFu;
		*p_tile_number = (*p_tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_horse_landing(y_position, y_position_2, speed_x, *p_tile_number, horse, p_collision_tile, p_collision_distance, p_new_y_position, p_target_slot);
		return;
	case 4:
		enemy_set_walk_state(horse);
		return;
	case 5:
		enemy_state_noop_a();
		return;
	case 6:
		enemy_state_noop_b();
		return;
	case 0:
	case 7:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		enemy_set_idle_state(horse);
		return;
	case 8:
		enemy_set_special_state(horse);
		return;
	case 1:
		aim_or_reset_state_three(y_position, horse, p_tile_number, p_collision_distance, p_new_y_position, p_target_slot);
		return;
	case 2:
		reset_state_three_or_aim(y_position, horse, p_tile_number, p_collision_distance, p_new_y_position, p_target_slot);
		return;
	}
}

/* Aims at a sprite from a window when the enemy faces left, otherwise resets the enemy's state to 3 and
   clears its timers. */
void aim_or_reset_state_three(uint8_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	if ((int8_t)OBJECT(enemy)->angle < 0)
	{
		aim_at_sprite_from_window_invoke(aim_angle, enemy, p_found_flags, p_distance, p_target_y, p_sprite_slot);
		return;
	}
	OBJECT(enemy)->action = 3u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
}

/* Resets the enemy's state to 3 and clears its timers when facing left, otherwise aims at a sprite from
   a window. */
void reset_state_three_or_aim(uint8_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	if ((int8_t)OBJECT(enemy)->angle >= 0)
	{
		aim_at_sprite_from_window_invoke(aim_angle, enemy, p_found_flags, p_distance, p_target_y, p_sprite_slot);
		return;
	}
	OBJECT(enemy)->action = 3u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
}

/* Calls aim_at_sprite_from_window and merges the returned distance and target_y into the caller's output
   pointers. */
void aim_at_sprite_from_window_invoke(uint8_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	aim_at_sprite_from_window(aim_angle, enemy, p_found_flags, p_distance, p_target_y, p_sprite_slot);
}

/* After set_rider_part_priorities_from_map, probes for ground at two fixed offsets from the rider (the
   larger one first) and, when it finds ground that is not tile kind 3, advances its step and sets its
   vertical acceleration to the gravity value. */
void rider_check_rider_collision(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = 0x38u;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 == 3u)
	{
		updated_x_position = x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = 0x18u;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found && (uint8_t)probe_tile_kind_0_15 != 3u)
		{
			OBJECT(rider)->step++;
			OBJECT(rider)->y_acceleration = -0x40;
		}
	}
	else
	{
		OBJECT(rider)->step++;
		OBJECT(rider)->y_acceleration = -0x40;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Runs reset_part_priorities and, once the object's vertical speed is negative (falling), advances its
   step and clears bit 2 of the animation flags on its first two parts. */
uint32_t update_facing_sprite_frame(uint32_t count, uint32_t object)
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

/* Probes for ground at a fixed offset from the enemy and, when it finds some, snaps the enemy to it,
   advances its step, zeroes its speeds and accelerations and clears bit 2 of the animation flags on its
   first two parts. */
void land_enemy_on_ground(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_hit_tile, uint32_t *p_hit_distance, uint32_t *p_x_speed, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t x_speed = 0, y_position = 0;

	x_speed = x_position;
	fetch_x_offset_0_7 = x_speed;
	y_position = 0x18u;
	check_sprite_collision(tile_number, enemy, 0u, p_hit_tile, p_hit_distance, &x_speed, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_hit_tile;
	if (ground_found)
	{
		OBJECT(enemy)->step++;
		*p_hit_distance = (*p_hit_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->y += *p_hit_distance;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy)->y_acceleration = 0;
		OBJECT(enemy)->y_speed = 0;
		OBJECT(enemy)->animation_flags &= ~4u;
		OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
	}
	*p_x_speed = (*p_x_speed & 0xFFFF0000u) | (x_speed & 0xFFFFu);
}

/* Once bit 2 of the animation flags is set, advances the step and launches the enemy straight up at a
   fixed speed, zeroing its horizontal acceleration and setting the gravity value as its vertical
   acceleration. */
void launch_enemy_upward(uint32_t enemy, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;
	uint32_t object = 0;

	if ((OBJECT(enemy)->animation_flags & 4u) == 0u)
		return;
	OBJECT(enemy)->step++;
	direction = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->y_acceleration = -0x40;
	speed = 0x4C0u;
	ground_distance_0_7 = 0x4C0u;
	object = enemy;
	*p_direction = set_sprite_direction_vector(direction, speed, object);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Clamps the fall speed; while the rider is still rising it only runs reset_part_priorities, and once it
   is falling it sets the draw order of its three parts and probes for ground, landing it (snapped to the
   ground, speeds cleared, step advanced, animation flag cleared) when ground is found. */
void rider_check_rider_contact(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	if (OBJECT(rider)->y_speed < -0x700)
	{
		OBJECT(rider)->y_speed = -0x700;
		OBJECT(rider)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(rider)->y_speed >> 8u) >= 0)
		updated_x_position = reset_part_priorities(updated_x_position, rider);
	else
	{
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		OBJECT(rider)->draw_order = 8u;
		OBJECT(rider + 0x80u)->draw_order = 8u;
		OBJECT(rider + 0x100u)->draw_order = 8u;
		updated_x_position = x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found)
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(rider)->y += *p_y_distance;
			OBJECT(rider)->x_acceleration = 0;
			OBJECT(rider)->x_speed = 0;
			OBJECT(rider)->y_acceleration = 0;
			OBJECT(rider)->y_speed = 0;
			OBJECT(rider)->step++;
			OBJECT(rider)->animation_flags &= ~4u;
			OBJECT(rider + 0x80u)->animation_flags &= ~4u;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Probes for ground under the rider, dropping it to state 7 when there is none; once bit 2 of its
   animation flags is set it snaps the rider to the ground and picks its next state from the ground tile
   kind (flip, walk, idle or special). */
void rider_check_rider_state(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		OBJECT(rider)->action = 7u;
		OBJECT(rider)->step = 0u;
		OBJECT(rider)->x_acceleration = 0;
		OBJECT(rider)->x_speed = 0;
		OBJECT(rider)->y_acceleration = 0;
		OBJECT(rider)->y_speed = 0;
	}
	else if ((OBJECT(rider)->animation_flags & 4u) != 0u)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->y += *p_y_distance;
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 3:
			flip_object_direction_wrapper(rider);
			break;
		case 1:
			face_right_walk_state(rider);
			break;
		case 2:
			face_left_walk_state(rider);
			break;
		case 4:
			enemy_set_walk_state(rider);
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
			enemy_set_idle_state(rider);
			break;
		case 8:
			enemy_set_special_state(rider);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Handles state 23: unless enter_state_20 takes over, runs the handler for the rider's current step,
   from the first ground and explosion checks through the drift, landing and upward launch steps to the
   final ground check that picks the next state. */
void dispatch_enemy_drift_state(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller != 0u)
		return;
	switch (OBJECT(enemy)->step)
	{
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
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		rider_check_rider_dismount(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 1:
		drift_and_check_explosion(x_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 2:
		drift_and_check_rider(x_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 3:
		*p_updated_position = drift_and_animate_facing(*p_updated_position, enemy);
		return;
	case 4:
		enemy_drift_and_land(x_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 5:
		enemy_drift_and_launch(enemy, p_collision_distance, p_updated_position);
		return;
	}
}

/* Probes for ground under the rider and drops it to state 7 when there is none; otherwise it snaps the
   rider to the ground, advances its step, starts animation 23 and sets the draw order of its three
   parts. */
void rider_check_rider_dismount(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		OBJECT(rider)->action = 7u;
		OBJECT(rider)->step = 0u;
		OBJECT(rider)->x_acceleration = 0;
		OBJECT(rider)->x_speed = 0;
		OBJECT(rider)->y_acceleration = 0;
		OBJECT(rider)->y_speed = 0;
	}
	else
	{
		OBJECT(rider)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->y += *p_y_distance;
		OBJECT(rider)->animation = 0x17u;
		OBJECT(rider)->animation_flags = 0u;
		OBJECT(rider)->draw_order = 0x10u;
		OBJECT(rider + 0x80u)->draw_order = 0x10u;
		OBJECT(rider + 0x100u)->draw_order = 0x10u;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Applies the enemy's drift movement and then checks for an explosion collision. */
void drift_and_check_explosion(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	update_enemy_drift(enemy);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	check_enemy_explosion_collision(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
}

/* Applies the enemy's drift movement and then checks for a rider collision, preserving the upper half of
   the position result. */
void drift_and_check_rider(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	update_enemy_drift(rider);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	rider_check_rider_collision(x_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
}

/* Applies the enemy's drift movement, then runs update_facing_sprite_frame, which advances its step once
   its vertical speed turns negative. */
uint32_t drift_and_animate_facing(uint32_t count, uint32_t enemy)
{
	update_enemy_drift(enemy);
	return update_facing_sprite_frame(count, enemy);
}

/* Applies the enemy's drift, then runs land_enemy_on_ground to land it when ground is within reach. */
void enemy_drift_and_land(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_hit_tile, uint32_t *p_hit_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	update_enemy_drift(enemy);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	land_enemy_on_ground(x_position, tile_number, enemy, p_hit_tile, p_hit_distance, p_y_position, p_target_slot);
}

/* Updates the enemy's drift and tries to launch it upward, passing back the updated speed and direction. */
void enemy_drift_and_launch(uint32_t enemy, uint32_t *p_speed, uint32_t *p_direction)
{
	update_enemy_drift(enemy);
	launch_enemy_upward(enemy, p_speed, p_direction);
}

/* Handles state 9: unless enter_state_20 takes over, runs the ground check for the rider's current step:
   the first ground hit, then the bounce, the fall and landing, and last the transform into state 38, 15
   or 10. */
void dispatch_ground_collision_phase(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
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
		rider_check_ground_hit(x_position, y_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		rider_check_ground_hit_bounce(x_position, y_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		rider_check_ground_hit_slide(x_position, y_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 3:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		rider_check_ground_hit_transform(x_position, y_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	}
}

/* Probes for ground under the object and drops it to state 7 when there is none; otherwise it snaps the
   object to the ground, advances its step, starts animation 9 and sets the draw order of its three
   parts. */
void rider_check_ground_hit(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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
	{
		OBJECT(object)->action = 7u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
	}
	else
	{
		OBJECT(object)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->animation = 9u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->draw_order = 0x10u;
		OBJECT(object + 0x80u)->draw_order = 0x10u;
		OBJECT(object + 0x100u)->draw_order = 0x10u;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Probes for ground under the object and drops it to state 7 when there is none; on ground it snaps to
   it and, once bit 2 of the animation flags is set, advances its step, stores its launch height in
   action_time_byte and launches it upward with gravity. */
void rider_check_ground_hit_bounce(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint32_t ignored = 0, object_2 = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_2);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		if ((OBJECT(object)->animation_flags & 4u) == 0u)
		{
			return;
		}
		OBJECT(object)->step++;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object)->action_time_byte = m68k_shift(M68K_ROR, (uint16_t)(OBJECT(object)->y - 0x10u), 4u, 0u, 16);
		*p_collision_tile &= ~0xFFu;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = -0x40;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x480u;
		ground_distance_0_7 = *p_y_distance;
		object_2 = object;
		*p_updated_x_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
		return;
	}
	OBJECT(object)->action = 7u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Clamps the fall speed; while rising it only runs set_rider_part_priorities_from_map, while its height
   is still at or above the one stored in action_time_byte it runs reset_part_priorities, and below that
   height it probes for ground and lands (speeds cleared, step advanced, draw order set). */
void rider_check_ground_hit_slide(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) >= 0)
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	else if (OBJECT(object)->action_time_byte <= (uint8_t)m68k_shift(M68K_ROR, OBJECT(object)->y, 4u, 0u, 16))
		updated_x_position = reset_part_priorities(updated_x_position, object);
	else
	{
		set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		updated_x_position = x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored_3);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found)
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_y_distance;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			OBJECT(object)->step++;
			OBJECT(object)->draw_order = 0x20u;
			OBJECT(object + 0x80u)->draw_order = 0x20u;
			OBJECT(object + 0x100u)->draw_order = 0x20u;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Probes for ground under the object and drops it to state 7 when there is none; on ground it snaps to
   it and goes to state 38 for tile kind 8, state 15 for kind 4 and state 10 for every other kind. */
void rider_check_ground_hit_transform(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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
	{
		OBJECT(object)->action = 7u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
	}
	else
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		switch ((uint8_t)probe_tile_kind_0_15)
		{
		case 8:
			enemy_set_special_state(object);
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
			set_enemy_action_fourteen(object);
			break;
		case 4:
			set_enemy_type_fifteen(object);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Handles state 14: unless enter_state_20 takes over, it runs update_rider_map_animations, then at step
   0 runs enemy_check_collision_state_14 and at step 1 runs enemy_upper_collision_resolve. */
void rider_state14_collision_check(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_y_position, &ignored, p_target_slot);
		switch (OBJECT(enemy)->step)
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			enemy_check_collision_state_14(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
			break;
		case 1:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			enemy_upper_collision_resolve(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
			break;
		}
	}
}

/* Zeroes the enemy's speeds and accelerations and probes for ground: with none it drops to state 7,
   otherwise it snaps to the ground, advances its step and starts animation 14. */
void enemy_check_collision_state_14(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t x_position_out = 0, y_position_2 = 0;

	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
	x_position_out = x_position;
	fetch_x_offset_0_7 = x_position_out;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &x_position_out, &y_position_2, p_target_slot, &ground_found, &ignored);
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
		OBJECT(enemy)->animation = 0xEu;
		OBJECT(enemy)->animation_flags = 0u;
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Once bit 2 of the animation flags of the enemy's first part is set, probes for ground: with none it
   drops to state 7, otherwise it snaps to the ground and picks its next state from the tile kind (horse
   landing, walk, idle or special). */
void enemy_upper_collision_resolve(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_hit_tile, uint32_t *p_hit_distance, uint32_t *p_new_y_position, uint32_t *p_target_slot)
{
	uint32_t new_y_position = *p_new_y_position;
	uint32_t ground_found = 0, ignored = 0;
	uint16_t speed_x = 0;
	uint32_t y_position_2 = 0;

	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
	{
		new_y_position = x_position;
		fetch_x_offset_0_7 = new_y_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, enemy, 0u, p_hit_tile, p_hit_distance, &new_y_position, &y_position_2, p_target_slot, &ground_found, &ignored);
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
			case 3:
				speed_x = second_probe_x_0_15 & 0xFFFFu;
				tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				check_horse_landing(x_position, y_position, speed_x, tile_number, enemy, p_hit_tile, p_hit_distance, &new_y_position, p_target_slot);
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
	}
	*p_new_y_position = (*p_new_y_position & 0xFFFF0000u) | (new_y_position & 0xFFFFu);
}

/* Handles state 15: unless enter_state_20 takes over, it runs update_rider_map_animations, then at step
   0 runs enemy_check_collision_state_15 and at step 1 runs enemy_lower_collision_resolve. */
void rider_state15_collision_check(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_map_animations(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_y_position, &ignored, p_target_slot);
		switch (OBJECT(enemy)->step)
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			enemy_check_collision_state_15(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
			break;
		case 1:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			enemy_lower_collision_resolve(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
			break;
		}
	}
}

/* Zeroes the enemy's speeds and accelerations and probes for ground: with none it drops to state 7,
   otherwise it snaps to the ground, advances its step and starts animation 15. */
void enemy_check_collision_state_15(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t x_position_out = 0, y_position_2 = 0;

	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
	x_position_out = x_position;
	fetch_x_offset_0_7 = x_position_out;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &x_position_out, &y_position_2, p_target_slot, &ground_found, &ignored);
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
		OBJECT(enemy)->animation = 0xFu;
		OBJECT(enemy)->animation_flags = 0u;
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Once bit 2 of the animation flags of the enemy's third part is set, probes for ground: with none it
   drops to state 7, otherwise it snaps to the ground and picks its next state from the tile kind (horse
   landing, walk, idle or special). */
void enemy_lower_collision_resolve(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_hit_tile, uint32_t *p_hit_distance, uint32_t *p_new_y_position, uint32_t *p_target_slot)
{
	uint32_t new_y_position = *p_new_y_position;
	uint32_t ground_found = 0, ignored = 0;
	uint16_t speed_x = 0;
	uint32_t y_position_2 = 0;

	if ((OBJECT(enemy + 0x100u)->animation_flags & 4u) != 0u)
	{
		new_y_position = x_position;
		fetch_x_offset_0_7 = new_y_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, enemy, 0u, p_hit_tile, p_hit_distance, &new_y_position, &y_position_2, p_target_slot, &ground_found, &ignored);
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
			case 3:
				speed_x = second_probe_x_0_15 & 0xFFFFu;
				tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				check_horse_landing(x_position, y_position, speed_x, tile_number, enemy, p_hit_tile, p_hit_distance, &new_y_position, p_target_slot);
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
	}
	*p_new_y_position = (*p_new_y_position & 0xFFFF0000u) | (new_y_position & 0xFFFFu);
}

/* Handles state 16: unless enter_state_20 takes over, runs the handler for the rider's current step:
   pick a random launch column, launch upward, land, then the full ground check. */
void dispatch_rider_combat_state(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint16_t action_step_offset = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	action_step_offset = (uint16_t)((uint32_t)(int8_t)OBJECT(rider)->step << 2);
	switch (action_step_offset)
	{
	case 0:
		randomize_direction_and_check(x_position, tile_number, action_step_offset, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 4:
		rider_launch_upward_check(x_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 8:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		rider_landing_collision_resolve(x_position, y_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 12:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_rider_full_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	}
}

/* Rolls a random value and stores it in action_time_byte as the launch column (the rider's x divided by
   16, from 12 to 19), then runs rider_update_direction_reset. */
void randomize_direction_and_check(uint8_t x_position, uint32_t tile_number, uint32_t seed_value, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	seed_value = generate_random_seed(seed_value);
	OBJECT(rider)->action_time_byte = ((seed_value & 0x70u) + 0xC0u) >> 4;
	rider_update_direction_reset(x_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
}

/* Runs set_rider_part_priorities_from_map, then advances the step, starts animation 16 and sets the draw
   order of the rider's three parts. */
void rider_update_direction_reset(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
	OBJECT(enemy)->step++;
	OBJECT(enemy)->animation = 0x10u;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->draw_order = 4u;
	OBJECT(enemy + 0x80u)->draw_order = 4u;
	OBJECT(enemy + 0x100u)->draw_order = 4u;
}

/* Runs set_rider_part_priorities_from_map, then launches the rider upward at once when action_time_byte
   is 0, or when its x divided by 16 reaches the launch column stored in action_time_byte. */
void rider_launch_upward_check(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
	if (OBJECT(enemy)->action_time_byte == 0u)
		launch_faster_upward_projectile(enemy, p_collision_distance, p_updated_y_position);
	else if ((uint8_t)(OBJECT(enemy)->x >> 4) == OBJECT(enemy)->action_time_byte)
		enemy_launch_fast_upward(enemy, p_collision_distance, p_updated_y_position);
}

/* Clears action_time_byte, sets the facing angle of its three parts from whether its x is below 256,
   clears bit 2 of the animation flags and then tries launch_faster_upward_projectile. */
void enemy_launch_fast_upward(uint32_t enemy, uint32_t *p_speed, uint32_t *p_direction)
{
	uint8_t angle = 0;

	OBJECT(enemy)->action_time_byte = 0u;
	angle = 0xC0u;
	if (OBJECT(enemy)->x < 0x100u)
		angle = 0x40u;
	OBJECT(enemy)->angle = angle;
	OBJECT(enemy + 0x80u)->angle = angle;
	OBJECT(enemy + 0x100u)->angle = angle;
	OBJECT(enemy)->animation_flags &= ~4u;
	OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
	launch_faster_upward_projectile(enemy, p_speed, p_direction);
}

/* Once bit 2 of the animation flags is set, advances the step, clears the flag on the first two parts
   and launches the object straight up at a fixed speed with the gravity value as its vertical
   acceleration. */
void launch_faster_upward_projectile(uint32_t enemy, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;
	uint32_t object = 0;

	if ((OBJECT(enemy)->animation_flags & 4u) == 0u)
		return;
	OBJECT(enemy)->step++;
	OBJECT(enemy)->animation_flags &= ~4u;
	OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
	direction = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->y_acceleration = -0x40;
	speed = 0x640u;
	ground_distance_0_7 = 0x640u;
	object = enemy;
	*p_direction = set_sprite_direction_vector(direction, speed, object);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Clamps the fall speed and runs set_rider_part_priorities_from_map; once the rider is falling at or
   below a fixed height it probes for ground and, on finding it, snaps to the ground, zeroes its speeds,
   advances its step and sets the draw order of its three parts. */
void rider_landing_collision_resolve(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t updated_x_position = 0, y_position_2 = 0;

	if (OBJECT(enemy)->y_speed < -0x700)
	{
		OBJECT(enemy)->y_speed = -0x700;
		OBJECT(enemy)->y_acceleration = 0;
	}
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &updated_x_position, p_target_slot);
	if ((int8_t)(uint8_t)(OBJECT(enemy)->y_speed >> 8u) < 0 && OBJECT(enemy)->y <= 0xD0u)
	{
		updated_x_position = x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found)
		{
			*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(enemy)->y += *p_collision_distance;
			OBJECT(enemy)->x_acceleration = 0;
			OBJECT(enemy)->x_speed = 0;
			OBJECT(enemy)->y_acceleration = 0;
			OBJECT(enemy)->y_speed = 0;
			OBJECT(enemy)->step++;
			OBJECT(enemy)->draw_order = 8u;
			OBJECT(enemy + 0x80u)->draw_order = 8u;
			OBJECT(enemy + 0x100u)->draw_order = 8u;
		}
	}
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Runs set_rider_part_priorities_from_map and probes for ground: with none it drops to state 7,
   otherwise it snaps to the ground and goes to state 38 for tile kind 8, state 15 for kind 4 and state
   10 for every other kind. */
void check_rider_full_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Handles state 19: unless enter_state_20 takes over, runs the handler for the rider's current step:
   direction reset, upward launch, landing, then the full ground check. */
void dispatch_rider_motion_state(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	switch (OBJECT(rider)->step)
	{
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		rider_landing_collision_resolve(x_position, y_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 3:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		check_rider_full_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 0:
		check_direction_and_reset(x_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 1:
		launch_rider_upward_projectile(x_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	}
}

/* Calls rider_update_direction_reset (map direction update, step advance, animation 16 and draw order). */
void check_direction_and_reset(uint8_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	rider_update_direction_reset(x_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
}

/* Runs set_rider_part_priorities_from_map, then launches the rider upward at once when action_time_byte
   is 0 and otherwise runs enemy_launch_fast_upward. */
void launch_rider_upward_projectile(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
	if (OBJECT(enemy)->action_time_byte == 0u)
		launch_faster_upward_projectile(enemy, p_collision_distance, p_updated_x_position);
	else
		enemy_launch_fast_upward(enemy, p_collision_distance, p_updated_x_position);
}

/* Handles state 25: unless enter_state_20 takes over, it runs set_rider_part_priorities_from_map and
   then, by step, enemy_check_collision_state_10 (ground probe and animation 10),
   enemy_check_shot_collision (link to a nearby attack) or choose_state_after_animation (leave the state
   when the animation ends). */
void rider_check_shot_collision_state_10(uint16_t x_position, uint32_t enemy, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		set_rider_part_priorities_from_map(x_position, y_position, *p_tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
		switch (OBJECT(enemy)->step)
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = probe_y_0_15 & 0xFFFFu;
			enemy_check_collision_state_10(x_position, y_position, *p_tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
			break;
		case 1:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			enemy_check_shot_collision(x_position, enemy, p_tile_number, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
			break;
		case 2:
			choose_state_after_animation(enemy);
			break;
		}
	}
}

/* Probes for ground under the enemy: with none it runs set_enemy_flip_direction, otherwise it snaps to
   the ground, advances its step and starts animation 10. */
void enemy_check_collision_state_10(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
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
		*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->y += *p_collision_distance;
		OBJECT(enemy)->animation = 0xAu;
		OBJECT(enemy)->animation_flags = 0u;
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Probes for ground under the enemy (set_enemy_flip_direction when there is none); on ground it snaps to
   it, looks for the closest sprite and, if that sprite has attack type 9, sets its state to 2, clears
   its combat bit 4 and bit 7 of the flags of its first two parts and stores it in the enemy's link; it
   then advances the step and clears bit 2 of the animation flags. */
void enemy_check_shot_collision(uint16_t x_position, uint32_t enemy, uint32_t *p_tile_number, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t carry = 0, ignored = 0;
	uint16_t target_y = 0;
	uint32_t x_position_out = 0, y_position = 0;

	x_position_out = x_position;
	fetch_x_offset_0_7 = x_position_out;
	y_position = (uint16_t)probe_y_0_15;
	check_sprite_collision(*p_tile_number, enemy, 0u, p_tile_line, p_y_distance, &x_position_out, &y_position, p_target_slot, &carry, &ignored);
	probe_tile_kind_0_15 = *p_tile_line;
	if (carry == 0u)
		set_enemy_flip_direction(enemy);
	else
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->y += *p_y_distance;
		x_position_out = x_position;
		fetch_x_offset_0_7 = x_position_out;
		target_y = probe_y_0_15;
		x_position_out = (x_position_out & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
		find_object_box_at_point_reverse(x_position_out, target_y, enemy, p_tile_number, p_y_distance, p_target_slot, &carry);
		if (carry && (uint8_t)*p_tile_number == 9u)
		{
			OBJECT(*p_target_slot)->state = 2u;
			OBJECT(*p_target_slot)->combat &= 0xEFu;
			OBJECT(*p_target_slot)->flags &= 0x7Fu;
			OBJECT(*p_target_slot + 0x80u)->flags &= 0x7Fu;
			OBJECT(enemy)->link = *p_target_slot;
		}
		OBJECT(enemy)->step++;
		OBJECT(enemy)->animation_flags &= ~4u;
		OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Once bit 2 of the animation flags is set, returns the object to state 1 when it has no link, or to
   state 24 when it is linked to another object, restarting its steps. */
void choose_state_after_animation(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	if (OBJECT(object)->link == 0u)
	{
		OBJECT(object)->action = 1u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->sub_step = 0u;
		return;
	}
	OBJECT(object)->action = 0x18u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->sub_step = 0u;
}

/* State 38 ground check of a rider: on its first step it probes the ground, starts animation 1, sets the
   draw order and facing angle of its three parts and a speed relative to the object found under it;
   later it probes ahead and below, dropping to state 6 or 7 without ground, landing through
   check_horse_landing, or choosing flip, walk or idle from the ground tile kind. */
void rider_check_ground_collision(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint16_t speed_x = 0, y_position = 0;
	uint32_t ignored = 0, left_caller = 0, object = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, &ignored);
	if (OBJECT(rider)->step == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_y_position = (*p_y_position & ~0xFFFFu) | x_position;
		fetch_x_offset_0_7 = *p_y_position;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &ground_found, &ignored_2);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found == 0u)
		{
			OBJECT(rider)->action = 7u;
			OBJECT(rider)->step = 0u;
			OBJECT(rider)->x_acceleration = 0;
			OBJECT(rider)->x_speed = 0;
			OBJECT(rider)->y_acceleration = 0;
			OBJECT(rider)->y_speed = 0;
			return;
		}
		OBJECT(rider)->step++;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->y += *p_y_distance;
		OBJECT(rider)->animation = 1u;
		OBJECT(rider)->animation_flags = 0u;
		OBJECT(rider)->draw_order = 0x20u;
		OBJECT(rider + 0x80u)->draw_order = 0x20u;
		OBJECT(rider + 0x100u)->draw_order = 0x20u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x40u;
		OBJECT(rider)->angle = *p_collision_tile;
		OBJECT(rider + 0x80u)->angle = *p_collision_tile;
		OBJECT(rider + 0x100u)->angle = *p_collision_tile;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | mem_read16(*p_target_slot + 0x76u);
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | (uint16_t)(*p_y_distance - OBJECT(rider)->speed);
		ground_distance_0_7 = *p_y_distance;
		object = rider;
		*p_y_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_y_position;
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	y_position_3 = (uint16_t)tile_number;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &ground_found, &ignored_2);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		OBJECT(rider)->action = 6u;
		OBJECT(rider)->step = 0u;
		OBJECT(rider)->x_acceleration = 0;
		OBJECT(rider)->x_speed = 0;
		OBJECT(rider)->y_acceleration = 0;
		OBJECT(rider)->y_speed = 0;
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 3u)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->y += *p_y_distance;
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		speed_x = second_probe_x_0_15 & 0xFFFFu;
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_horse_landing(x_position, y_position, speed_x, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_y_position = (*p_y_position & ~0xFFFFu) | x_position;
	fetch_x_offset_0_7 = *p_y_position;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &ground_found, &ignored_2);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found == 0u)
	{
		OBJECT(rider)->action = 7u;
		OBJECT(rider)->step = 0u;
		OBJECT(rider)->x_acceleration = 0;
		OBJECT(rider)->x_speed = 0;
		OBJECT(rider)->y_acceleration = 0;
		OBJECT(rider)->y_speed = 0;
		return;
	}
	*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(rider)->y += *p_y_distance;
	switch ((uint8_t)probe_tile_kind_0_15)
	{
	case 3:
		flip_object_direction_wrapper(rider);
		return;
	case 1:
		face_right_walk_state(rider);
		return;
	case 2:
		face_left_walk_state(rider);
		return;
	case 4:
		enemy_set_walk_state(rider);
		return;
	case 5:
		enemy_state_noop_a();
		return;
	case 6:
		enemy_state_noop_b();
		return;
	case 0:
	case 7:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		enemy_set_idle_state(rider);
		return;
	case 8:
		dummy_stub();
		return;
	}
}

/* Empty handler that rider_check_ground_collision calls for ground tile kind 8, which has no reaction. */
void dummy_stub(void)
{
}

/* Dispatches by the rider's step (0 to 4) to the handler of its fall sequence: hit reaction, launch,
   fall to the ground, landing animation, then the blink before it is removed. */
void dispatch_rider_map_fall(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch (OBJECT(rider)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		handle_rider_fall_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 1:
		update_rider_map_movement(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 2:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		check_map_collision_and_fall(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 3:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		check_map_collision_landing(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 4:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_y_position = fetch_x_offset_16_31 & ~0xFFFFu;
		check_map_collision_on_surface(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
}

/* Step 0 of the rider's fall: releases the object linked to it so that it drops, probes the ground, then
   by the hit state switches to the next hit action (hit state 5 also plays sound 8) or knocks the rider
   back, stopping its motion, setting its angle by the hit direction and starting its knockback
   animation. */
void handle_rider_fall_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ground_found_x = 0;
	uint8_t angle = 0, hit_state = 0, sound_byte = 0;
	uint32_t ignored = 0, ignored_2 = 0, link_pointer = 0, linked_object_slot = 0, updated_y_position = 0, y_position_2 = 0, y_then_random_seed = 0;
	uint32_t link = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	link = OBJECT(rider)->link;
	link_pointer = link;
	if (link != 0u)
	{
		linked_object_slot = link_pointer;
		if (OBJECT(linked_object_slot)->state < 8u)
		{
			OBJECT(linked_object_slot)->state = 3u;
			OBJECT(linked_object_slot)->y_acceleration = -0x40;
		}
		OBJECT(rider)->link &= 0xFFFF0000u;
		OBJECT(rider)->link &= 0xFFFFu;
	}
	updated_y_position = x_position;
	fetch_x_offset_0_7 = updated_y_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_y_position, &y_position_2, p_target_slot, &ground_found, &ground_found_x);
	probe_tile_kind_0_15 = *p_collision_tile;
	updated_y_position = (updated_y_position & ~0xFFu) | m68k_shift(M68K_ROXR, (uint8_t)fetch_x_offset_0_7, 1u, ground_found_x, 8);
	hit_state = OBJECT(rider)->hit & 0xFu;
	if (hit_state == 3u)
	{
		OBJECT(rider)->action = 0x22u;
		OBJECT(rider)->step = 0u;
		fetch_x_offset_0_7 = updated_y_position;
	}
	else if ((uint8_t)updated_y_position == 0u || hit_state != 4u)
	{
		if (hit_state == 5u)
		{
			sound_byte = 8u;
			queue_or_play_sound(sound_byte, linked_object_slot);
			OBJECT(rider)->action = 0x24u;
			OBJECT(rider)->step = 0u;
			fetch_x_offset_0_7 = updated_y_position;
		}
		else
		{
			OBJECT(rider)->step++;
			OBJECT(rider)->flags &= ~8u;
			OBJECT(rider)->mirrored = 0u;
			OBJECT(rider)->x_acceleration = 0;
			OBJECT(rider)->x_speed = 0;
			OBJECT(rider)->y_acceleration = 0;
			OBJECT(rider)->y_speed = 0;
			angle = 0x40u;
			if ((OBJECT(rider)->hit & 0x80u) == 0u)
				angle = (uint8_t)(0u - angle);
			OBJECT(rider)->angle = angle;
			OBJECT(rider + 0x80u)->angle = angle;
			OBJECT(rider + 0x100u)->angle = angle;
			OBJECT(rider)->sub_step = 0u;
			updated_y_position = x_position;
			fetch_x_offset_0_7 = updated_y_position;
			y_then_random_seed = y_position;
			check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_y_position, &y_then_random_seed, p_target_slot, &ground_found, &ground_found_x);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (ground_found)
			{
				y_then_random_seed = generate_random_seed(y_then_random_seed);
				if ((uint8_t)y_then_random_seed >= 0x60u)
				{
					*p_collision_tile = (*p_collision_tile & ~0xFFFFu) | (probe_tile_kind_0_15 & 0x400u);
					*p_collision_tile = (*p_collision_tile & ~0xFFFFu) | ((uint16_t)*p_collision_tile >> 8);
					probe_tile_kind_0_15 = *p_collision_tile;
					OBJECT(rider)->sub_step = *p_collision_tile;
					OBJECT(rider)->action_time_byte = m68k_shift(M68K_ROR, (uint16_t)(OBJECT(rider)->y - 0x18u), 4u, 0u, 16);
				}
			}
			sound_byte = 8u;
			queue_or_play_sound(sound_byte, linked_object_slot);
			OBJECT(rider)->animation = 0x20u;
			OBJECT(rider)->animation_flags = 0u;
		}
	}
	else
	{
		OBJECT(rider)->action = 0x23u;
		OBJECT(rider)->step = 0u;
		fetch_x_offset_0_7 = updated_y_position;
	}
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (updated_y_position & 0xFFFFu);
}

/* Step 1 of the rider's fall: probes the ground and, once its current animation ends, advances the step
   and launches the rider along a direction vector (stronger when the hit state is 5, mirrored by the
   sign of its angle) with y_acceleration set for the fall. */
void update_rider_map_movement(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t object = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
	if ((OBJECT(rider)->animation_flags & 4u) == 0u)
	{
		return;
	}
	OBJECT(rider)->step++;
	OBJECT(rider)->animation_flags &= ~4u;
	OBJECT(rider + 0x80u)->animation_flags &= ~4u;
	if ((OBJECT(rider)->hit & 0xFu) == 5u)
	{
		OBJECT(rider)->sub_step = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0xE0u;
		if ((int8_t)OBJECT(rider)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		OBJECT(rider)->x_acceleration = 0;
		OBJECT(rider)->y_acceleration = -0x40;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x640u;
		ground_distance_0_7 = *p_y_distance;
		object = rider;
		*p_y_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0xF0u;
	if ((int8_t)OBJECT(rider)->angle < 0)
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
	OBJECT(rider)->x_acceleration = 0;
	OBJECT(rider)->y_acceleration = -0x40;
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x300u;
	ground_distance_0_7 = *p_y_distance;
	object = rider;
	*p_y_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object);
}

/* Step 2 of the rider's fall: caps the falling speed and, while it falls, probes the ground below; on
   reaching the ground it snaps y to it, zeroes its speeds and accelerations, clears the animation-end
   flags of its sprites and advances the step, after a second probe when the ground tile kind is 3. */
void check_map_collision_and_fall(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_new_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint16_t sprite_flags = 0;
	uint32_t collision_probe_x = 0, ignored = 0, new_x_position = 0, y_position = 0;
	uint16_t stack = 0, saved_probe_tile_kind_0 = 0;

	if (OBJECT(enemy)->y_speed < -0x700)
	{
		OBJECT(enemy)->y_speed = -0x700;
		OBJECT(enemy)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(enemy)->y_speed >> 8u) >= 0)
	{
		new_x_position = x_position;
		fetch_x_offset_0_7 = new_x_position;
		sprite_flags = 0xFFE8u;
		set_part_priorities_from_map_tile(tile_number, sprite_flags, enemy, p_collision_tile, p_y_distance, &new_x_position, p_target_slot);
	}
	else if (OBJECT(enemy)->sub_step == 0u || (uint8_t)m68k_shift(M68K_ROR, OBJECT(enemy)->y, 4u, 0u, 16) < OBJECT(enemy)->action_time_byte)
	{
		collision_probe_x = x_position;
		fetch_x_offset_0_7 = collision_probe_x;
		sprite_flags = 0xFFE8u;
		set_part_priorities_from_map_tile(tile_number, sprite_flags, enemy, p_collision_tile, p_y_distance, &collision_probe_x, &ignored);
		new_x_position = x_position;
		fetch_x_offset_0_7 = new_x_position;
		y_position = 0xFFE8u;
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &new_x_position, &y_position, p_target_slot, &ground_found, &ignored_2);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found && (uint8_t)probe_tile_kind_0_15 < 8u)
		{
			if ((uint8_t)probe_tile_kind_0_15 == 3u)
			{
				OBJECT(enemy)->x_speed = 0;
				saved_probe_tile_kind_0 = probe_tile_kind_0_15;
				*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				stack = *p_y_distance;
				new_x_position = x_position;
				fetch_x_offset_0_7 = new_x_position;
				y_position = 0xFFE0u;
				check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &new_x_position, &y_position, p_target_slot, &ground_found, &ignored_2);
				if (ground_found == 0u || (uint8_t)*p_collision_tile != 3u)
				{
					*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
					probe_tile_kind_0_15 = *p_collision_tile;
					*p_y_distance = (int16_t)stack;
					ground_distance_0_7 = *p_y_distance;
					if ((uint8_t)probe_tile_kind_0_15 == 4u)
					{
						OBJECT(enemy)->animation = 0x21u;
						OBJECT(enemy)->animation_flags = 0u;
					}
					*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(enemy)->y += *p_y_distance;
					OBJECT(enemy)->x_acceleration = 0;
					OBJECT(enemy)->x_speed = 0;
					OBJECT(enemy)->y_acceleration = 0;
					OBJECT(enemy)->y_speed = 0;
					OBJECT(enemy)->animation_flags &= ~4u;
					OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
					OBJECT(enemy)->step++;
				}
				else
				{
					*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
					probe_tile_kind_0_15 = *p_collision_tile;
					*p_y_distance = (int16_t)stack;
					ground_distance_0_7 = *p_y_distance;
				}
			}
			else if (OBJECT(enemy)->sub_step == 0u || (probe_tile_kind_0_15 & 0x400u) == 0u)
			{
				if ((uint8_t)probe_tile_kind_0_15 == 4u)
				{
					OBJECT(enemy)->animation = 0x21u;
					OBJECT(enemy)->animation_flags = 0u;
				}
				*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(enemy)->y += *p_y_distance;
				OBJECT(enemy)->x_acceleration = 0;
				OBJECT(enemy)->x_speed = 0;
				OBJECT(enemy)->y_acceleration = 0;
				OBJECT(enemy)->y_speed = 0;
				OBJECT(enemy)->animation_flags &= ~4u;
				OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
				OBJECT(enemy)->step++;
			}
		}
	}
	else
		new_x_position = reset_part_priorities(new_x_position, enemy);
	*p_new_x_position = (*p_new_x_position & 0xFFFF0000u) | (new_x_position & 0xFFFFu);
}

/* Refreshes the ground-dependent colour bits, draw order and contact mask of the rider's sprites and,
   once its animation has ended, advances the step and sets action_time to 63 frames for the blink that
   follows. */
void check_map_collision_landing(uint16_t tile_number, uint32_t target_object, uint32_t self_object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	uint32_t sprite_flags = 0, tile_line = 0;

	tile_line = tile_number;
	fetch_x_offset_0_7 = tile_line;
	sprite_flags = 0xFFE8u;
	update_map_collision_animations(target_object, self_object, p_collision_tile, p_y_distance, &tile_line, &sprite_flags, p_target_slot);
	if ((OBJECT(self_object)->animation_flags & 4u) != 0u)
	{
		OBJECT(self_object)->step++;
		OBJECT(self_object)->action_time = 0x3Fu;
	}
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (tile_line & 0xFFFFu);
}

/* Last step of the rider's fall: refreshes the ground-dependent flags of its sprites, flickers it (sets
   or clears flag bit 7 on its first two sprites from a bit pattern table indexed by action_time) while
   action_time counts down, and clears the object when it reaches zero. */
void check_map_collision_on_surface(uint16_t tile_number, uint32_t target_object, uint32_t self_object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;
	uint8_t flicker_phase = 0;
	uint32_t sprite_flags = 0;
	uint16_t action_time = 0;

	tile_line |= tile_number;
	fetch_x_offset_0_7 = tile_line;
	sprite_flags = 0xFFE8u;
	update_map_collision_animations(target_object, self_object, p_collision_tile, p_y_distance, &tile_line, &sprite_flags, p_target_slot);
	tile_line = LINKED(tile_line, OBJECT(self_object)->action_time);
	flicker_phase = (uint16_t)tile_line;
	tile_line = LINKED(tile_line, (uint16_t)tile_line >> 4);
	tile_line = LINKED(tile_line, (uint16_t)(tile_line << 1));
	tile_line = LINKED(tile_line, rider_flicker_bit_pattern[(uint16_t)tile_line / 2u]);
	if ((tile_line & shl32(1u, (int)(flicker_phase & 0xFu))) != 0u)
	{
		OBJECT(self_object)->flags |= 0x80u;
		OBJECT(self_object + 0x80u)->flags |= 0x80u;
	}
	else
	{
		OBJECT(self_object)->flags &= 0x7Fu;
		OBJECT(self_object + 0x80u)->flags &= 0x7Fu;
	}
	action_time = OBJECT(self_object)->action_time;
	OBJECT(self_object)->action_time = action_time - 1u;
	if (action_time == 0u)
	{
		OBJECT(self_object)->flags = 0u;
		OBJECT(self_object)->contact_mask = 0u;
		OBJECT(self_object)->rest_y = 0u;
		OBJECT(self_object)->sprite_control = 0u;
		OBJECT(self_object)->draw_order = 0u;
		OBJECT(self_object)->frame_extra = 0u;
	}
	fetch_x_offset_0_7 = tile_line;
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (tile_line & 0xFFFFu);
}

/* Dispatches by the rider's step (0 to 4) to the handler of its hit state 3 sequence: ground check,
   fall, next animation with sound, wait for the animation end, then the blink before removal. */
void dispatch_rider_step_update(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch (OBJECT(rider)->step)
	{
	case 0:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_running_step(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 1:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = probe_y_0_15 & 0xFFFFu;
		update_rider_falling_step(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 2:
		update_rider_dismount_step(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 3:
		update_rider_idle_step(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 4:
		update_rider_surface_step(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
}

/* Step 0: probes the ground below; on ground it snaps y, stops all motion and skips ahead two steps,
   otherwise it starts the fall (y_acceleration set) and advances one step; either way it pushes a wave
   command for the rider. */
void update_rider_running_step(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_3 = 0;
	uint32_t collision_probe_y = 0, ignored = 0, ignored_2 = 0, updated_x_position = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	OBJECT(rider)->flags &= ~8u;
	updated_x_position = x_position;
	fetch_x_offset_0_7 = updated_x_position;
	collision_probe_y = y_position;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &collision_probe_y, p_target_slot, &ground_found, &ignored_3);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found)
	{
		OBJECT(rider)->step += 2u;
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->y += *p_y_distance;
		OBJECT(rider)->x_acceleration = 0;
		OBJECT(rider)->x_speed = 0;
		OBJECT(rider)->y_acceleration = 0;
		OBJECT(rider)->y_speed = 0;
		queue_score_for_hit(collision_probe_y, rider);
	}
	else
	{
		OBJECT(rider)->step++;
		OBJECT(rider)->y_acceleration = -0x40;
		queue_score_for_hit(collision_probe_y, rider);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Step 1: caps the falling speed and, while the rider is falling, probes the ground below; on reaching
   it, snaps y to the ground, stops all motion and advances the step. */
void update_rider_falling_step(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t updated_x_position = 0, y_position_2 = 0;

	set_rider_part_priorities_from_map(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	if (OBJECT(rider)->y_speed < -0x700)
	{
		OBJECT(rider)->y_speed = -0x700;
		OBJECT(rider)->y_acceleration = 0;
	}
	if (OBJECT(rider)->y_speed < 0)
	{
		updated_x_position = x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found)
		{
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(rider)->y += *p_y_distance;
			OBJECT(rider)->x_acceleration = 0;
			OBJECT(rider)->x_speed = 0;
			OBJECT(rider)->y_acceleration = 0;
			OBJECT(rider)->y_speed = 0;
			OBJECT(rider)->step++;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Step 2: refreshes the ground-dependent flags of the rider's sprites, starts its next animation,
   advances the step and plays a sound effect. */
void update_rider_dismount_step(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint8_t sound_byte = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, p_target_slot);
	OBJECT(rider)->animation = 0x22u;
	OBJECT(rider)->animation_flags = 0u;
	OBJECT(rider)->step++;
	sound_byte = 0x20u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Step 3: refreshes the ground-dependent flags of the rider's sprites and, once its animation has ended,
   advances the step and sets action_time to 63 frames for the final blink. */
void update_rider_idle_step(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, p_target_slot);
	if ((OBJECT(rider)->animation_flags & 4u) != 0u)
	{
		OBJECT(rider)->step++;
		OBJECT(rider)->action_time = 0x3Fu;
	}
}

/* Step 4: runs check_map_collision_on_surface, which flickers the rider while action_time counts down
   and then clears the object. */
void update_rider_surface_step(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_updated_x_position = fetch_x_offset_16_31 & ~0xFFFFu;
	check_map_collision_on_surface(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Dispatches by the rider's step (0 to 4) to the handler of its hit state 4 sequence: ground check,
   fall, next animation, wait for the animation end, then the blink before removal. */
void dispatch_rider_position_update(uint8_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	switch (OBJECT(rider)->step)
	{
	case 0:
		update_rider_running_position(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		return;
	case 1:
		update_rider_falling_position(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		return;
	case 2:
		update_rider_mount_step(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		return;
	case 3:
		check_rider_map_animations(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		return;
	case 4:
		check_rider_surface_collision(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		return;
	}
}

/* Runs the rider's running step update and merges the resulting low word into the caller's updated
   position. */
void update_rider_running_position(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_running_step(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Runs the rider's falling step update and merges the resulting low word into the caller's updated
   position. */
void update_rider_falling_position(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_falling_step(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Step 2 of the hit state 4 sequence: refreshes the ground-dependent flags of the rider's sprites,
   starts its next animation and advances the step. */
void update_rider_mount_step(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, p_target_slot);
	OBJECT(rider)->animation = 0x23u;
	OBJECT(rider)->animation_flags = 0u;
	OBJECT(rider)->step++;
}

/* Step 3 of the hit state 4 sequence: refreshes the ground-dependent flags of the rider's sprites and,
   once its animation has ended, advances the step and sets action_time to 63 frames. */
void check_rider_map_animations(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = probe_y_0_15 & 0xFFFFu;
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->action_time = 0x3Fu;
	}
}
