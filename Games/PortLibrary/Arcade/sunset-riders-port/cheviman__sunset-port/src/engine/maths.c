/**
 *    Name:        engine/maths.c
 *    Description: small maths the game shares: directions, distances, random numbers
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Returns the next 16-bit random number: during a game it adds the players' control mix, the vblank
   count and the previous random value, rotates the sum by an amount taken from itself and keeps it as
   random_value; outside a game it steps random_state instead. */
uint32_t generate_random_seed(uint32_t seed_value)
{
	if (game_on == 0u)
	{
		seed_value = (uint8_t)(random_state >> 8u);
		seed_value = (uint16_t)(seed_value + 0x5555u);
		seed_value = m68k_shift(M68K_ROR, seed_value, seed_value & 0x3Fu, 0u, 16);
		random_state ^= seed_value;
		return seed_value;
	}
	seed_value = (seed_value & ~0xFFu) | random_input_mix;
	seed_value = (seed_value & ~0xFFFFu) | (uint16_t)(seed_value + vblank_count);
	seed_value = (seed_value & ~0xFFFFu) | (uint16_t)(seed_value + random_value);
	seed_value = (seed_value & ~0xFFFFu) | m68k_shift(M68K_ROR, (uint16_t)seed_value, seed_value & 0x3Fu, 0u, 16);
	random_value = seed_value;
	return seed_value;
}

/* Unused: Sets an object's health from the player-count health data and copies it into the object's
   start health. */
void set_start_health_from_health_after_frame_read(uint32_t output_object, uint32_t sprite_data)
{
	uint32_t health_object = 0;

	health_object = set_object_health_from_table(output_object, sprite_data);
	OBJECT(health_object)->start_health = OBJECT(health_object)->health;
}

/* Unused: Sets the object's health to a word of the health data, picked by whether players 1 and 2 are
   both playing, plus an extra word chosen by sprite_tile_mode when that is not zero; returns the object. */
uint32_t set_object_health_from_table(uint32_t output_object, uint32_t sprite_data)
{
	uint16_t base_health = 0, entry_offset = 0, extra_health = 0, extra_health_index = 0;
	uint32_t health_object = 0;
	uint8_t extra_health_mode = 0;

	health_object = output_object;
	entry_offset = 0u;
	if (players_playing == 3u)
		entry_offset += 2u;
	base_health = mem_read16(sprite_data + entry_offset);
	extra_health = 0u;
	extra_health_mode = sprite_tile_mode;
	extra_health_index = extra_health_mode;
	sprite_data += 4u;
	if (extra_health_mode != 0u)
		extra_health = mem_read16(sprite_data + (uint16_t)((uint8_t)(extra_health_index - 1u) << 1));
	OBJECT(health_object)->health = base_health + extra_health;
	return health_object;
}

/* Unused: Writes the given byte at the given field offset of the object and of each part after it, as
   many blocks as the object's part count says. */
void fill_byte_at_given_offset_in_every_part(uint8_t fill_byte, uint16_t row_stride, uint32_t object)
{
	uint16_t count = 0;
	uint32_t part_object = 0;
	uint16_t parts_remaining = 0;

	count = (uint16_t)(OBJECT(object)->parts - 1u);
	part_object = object;
	do
	{
		mem_write8(part_object + (int16_t)row_stride, fill_byte);
		parts_remaining = count - 1u;
		count = parts_remaining;
		part_object += 0x80u;
	} while (parts_remaining != 0xFFFFu);
}

/* Queues a points job for the main loop: the players whose shots hit the entity (its combat_detail low
   nibble) are to be credited the points its kind is worth, taken from a per-kind table. */
uint32_t queue_score_for_hit(uint32_t command_word, uint32_t entity)
{
	uint32_t object = 0;
	uint16_t stack = 0;

	object = entity;
	command_word = IN_PAGE(command_word, OBJECT(object)->kind);
	command_word = LINKED(command_word, (uint16_t)(int8_t)command_word);
	command_word = (command_word & ~0xFFu) | TABLE8(object_type_bytes_0151a8, 0x80u + (uint32_t)(int16_t)command_word);
	command_word = LINKED(command_word, command_word & 0xFu);
	command_word = LINKED(command_word, (uint16_t)(command_word | 0x400u));
	stack = command_word;
	command_word = IN_PAGE(command_word, OBJECT(object)->combat_detail);
	command_word = LINKED(command_word, command_word & 0xFu);
	command_word = LINKED(command_word, (uint16_t)(command_word << 4));
	command_word = LINKED(command_word, (uint16_t)(command_word | stack));
	enqueue_job_word(command_word);
	return command_word;
}

/* Queues a points job for the players whose shots hit the object (its combat_detail low nibble), always
   with the points entry 1. */
void queue_fixed_score_for_hit(uint32_t object)
{
	uint16_t job_code = 0, value = 0;
	uint16_t stack = 0;

	job_code = 0x401u;
	stack = job_code;
	value = ((OBJECT(object)->combat_detail & 0xFu) << 4) | stack;
	enqueue_job_word(value);
}

/* Finds the player nearest to the entity and stores that player's number in the entity's mode field and
   the distance to it in its base_offset_y field, also returning the entity in the sprite output. */
void update_nearest_player(uint32_t entity, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_sprite)
{
	*p_sprite = entity;
	store_nearest_player(entity, *p_sprite, p_x_position, p_y_position, p_speed_flag, p_speed_x, p_speed_y, p_speed_z);
}

/* Finds the player nearest to the entity and stores that player's number in the given sprite object's
   mode field and the distance to it in its base_offset_y field. */
void store_nearest_player(uint32_t entity, uint32_t sprite, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z)
{
	find_nearest_player(entity, p_x_position, p_y_position, p_speed_flag, p_speed_x, p_speed_y, p_speed_z);
	OBJECT(sprite)->mode = *p_x_position;
	*p_y_position = (*p_y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	OBJECT(sprite)->base_offset_y = *p_y_position;
}

/* Measures the distance from the object to each of the four players' objects and keeps the nearest
   active one: returns its player number (0 when none) in the first output and its distance (all ones
   when none) in the second. */
void find_nearest_player(uint32_t object, uint32_t *p_x_combined, uint32_t *p_y_combined, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t speed_z = *p_speed_z;
	uint32_t skipped = 0;
	uint32_t object_b = 0;

	*p_x_combined = 0u;
	probe_x_8_15 = 0u;
	*p_y_combined = 0xFFFFFFFFu;
	probe_tile_number_8_15 = 0xFFFFFFFFu;
	probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | 1u;
	object_b = SPRITE_RAM + 0x1C80u;
	measure_player_distance(object, object_b, p_speed_flag, &speed_x, &speed_y, &speed_z, &skipped);
	if (skipped == 0u)
	{
		*p_speed_flag = (*p_speed_flag & ~0xFFFFu) | (probe_tile_kind_0_15 & 0xFFFFu);
		speed_x = (speed_x & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		speed_y = (speed_y & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
		save_nearest_player(*p_speed_flag, speed_x, speed_y, speed_z, p_x_combined, p_y_combined);
	}
	probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | 2u;
	object_b = SPRITE_RAM + 0x1F80u;
	measure_player_distance(object, object_b, p_speed_flag, &speed_x, &speed_y, &speed_z, &skipped);
	if (skipped == 0u)
		replace_nearest_player_if_closer(speed_x, speed_y, speed_z, p_x_combined, p_y_combined);
	probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | 3u;
	object_b = SPRITE_RAM + 0x2280u;
	measure_player_distance(object, object_b, p_speed_flag, &speed_x, &speed_y, &speed_z, &skipped);
	if (skipped == 0u)
		replace_nearest_player_if_closer(speed_x, speed_y, speed_z, p_x_combined, p_y_combined);
	probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | 4u;
	object_b = SPRITE_RAM + 0x2580u;
	measure_player_distance(object, object_b, p_speed_flag, &speed_x, &speed_y, &speed_z, &skipped);
	if (skipped == 0u)
		replace_nearest_player_if_closer(speed_x, speed_y, speed_z, p_x_combined, p_y_combined);
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
	*p_speed_z = (*p_speed_z & 0xFFFF0000u) | (speed_z & 0xFFFFu);
}

/* Keeps the nearest player found so far: when the new player's total distance is not larger than the
   saved best, stores that player's number and distances as the new best. */
void replace_nearest_player_if_closer(uint16_t y_high, uint16_t param_c, uint16_t threshold, uint32_t *p_x_low, uint32_t *p_y_low)
{
	uint32_t y_low = *p_y_low;
	uint16_t x_low = 0;

	y_low = (y_low & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	if (threshold <= (uint16_t)y_low)
	{
		x_low = probe_tile_kind_0_15 & 0xFFFFu;
		y_high = (y_high & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		param_c = (param_c & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
		save_nearest_player(x_low, y_high, param_c, threshold, p_x_low, &y_low);
	}
	*p_y_low = (*p_y_low & 0xFFFF0000u) | (y_low & 0xFFFFu);
}

/* Saves a player number with its x, y and total distances in the scratch variables that track the
   nearest player, and returns the number and the total distance in the outputs. */
void save_nearest_player(uint16_t x_low, uint16_t y_low, uint16_t param_c, uint16_t param_d, uint32_t *p_x_combined, uint32_t *p_d_combined)
{
	uint16_t d_combined = 0, x_combined = 0;

	x_combined = x_low;
	probe_x_8_15 = x_combined;
	probe_y_0_15 = y_low;
	second_probe_x_0_15 = param_c;
	d_combined = param_d;
	probe_tile_number_8_15 = d_combined;
	*p_x_combined = (*p_x_combined & 0xFFFF0000u) | x_combined;
	*p_d_combined = (*p_d_combined & 0xFFFF0000u) | d_combined;
}

/* Measures how far a player's object is from the first object as the absolute x difference, the absolute
   y difference and their sum, between their box centres; reports skipped when the player's object is not
   active (combat bits 6 and 7 both clear). */
void measure_player_distance(uint32_t object_a, uint32_t object_b, uint32_t *p_speed_flag, uint32_t *p_x_speed, uint32_t *p_y_speed, uint32_t *p_total_speed, uint32_t *p_skipped)
{
	uint16_t x_speed = (uint16_t)*p_x_speed;
	uint16_t y_speed = (uint16_t)*p_y_speed;
	uint16_t total_speed = (uint16_t)*p_total_speed;
	uint8_t combat_active_bits = 0;
	uint16_t box_x = 0, box_x_2 = 0, box_y = 0, box_y_2 = 0;

	total_speed = (total_speed & ~0xFFu) | OBJECT(object_b)->combat;
	combat_active_bits = total_speed & 0xC0u;
	total_speed = (total_speed & ~0xFFu) | combat_active_bits;
	if (combat_active_bits != 0u)
	{
		box_x = OBJECT(object_a)->box_x;
		box_x_2 = OBJECT(object_b)->box_x;
		x_speed = (uint16_t)(box_x_2 - box_x);
		if (box_x_2 < box_x)
			x_speed = (uint16_t)(0u - x_speed);
		box_y = OBJECT(object_a)->box_y;
		box_y_2 = OBJECT(object_b)->box_y;
		y_speed = (uint16_t)(box_y_2 - box_y);
		if (box_y_2 < box_y)
			y_speed = (uint16_t)(0u - y_speed);
		total_speed = (uint16_t)(x_speed + y_speed);
		*p_skipped = (uint8_t)probe_tile_kind_0_15 == 0u;
		ground_distance_0_7 = x_speed;
		fetch_x_offset_0_7 = y_speed;
	}
	else
	{
		*p_skipped = 0u == 0u;
		*p_speed_flag = 0u;
		probe_tile_kind_0_15 = 0u;
	}
	*p_x_speed = (*p_x_speed & 0xFFFF0000u) | x_speed;
	*p_y_speed = (*p_y_speed & 0xFFFF0000u) | y_speed;
	*p_total_speed = (*p_total_speed & 0xFFFF0000u) | total_speed;
}

/* Returns the address of the nearest player's object from a table indexed by the object's mode (the
   nearest player number), giving zero when there is no player, and sets the zero output when it does. */
void get_nearest_player_object(uint32_t object, uint32_t *p_table_address, uint32_t *p_lookup_result, uint32_t *p_no_player)
{
	*p_lookup_result = TABLE32(player_object_addresses, (uint32_t)(int16_t)((uint32_t)(int8_t)OBJECT(object)->mode << 2));
	*p_no_player = *p_lookup_result == 0u;
	*p_table_address = *p_lookup_result;
}

/* Returns a bitmask with one bit per player, player 1 lowest, of the players whose object hits (combat
   bit 6) and has contact_mask bit 4 set. */
uint32_t read_sprite_slot_flags(void)
{
	uint32_t object = 0, slot_flags = 0;

	slot_flags = 0u;
	object = SPRITE_RAM + 0x1C80u;
	if ((OBJECT(SPRITE_RAM + 0x1C80u)->combat & 0x40u) != 0u && (OBJECT(object)->contact_mask & 0x10u) != 0u)
		slot_flags |= 1u;
	object = SPRITE_RAM + 0x1F80u;
	if ((OBJECT(SPRITE_RAM + 0x1F80u)->combat & 0x40u) != 0u && (OBJECT(object)->contact_mask & 0x10u) != 0u)
		slot_flags |= 2u;
	object = SPRITE_RAM + 0x2280u;
	if ((OBJECT(SPRITE_RAM + 0x2280u)->combat & 0x40u) != 0u && (OBJECT(object)->contact_mask & 0x10u) != 0u)
		slot_flags |= 4u;
	object = SPRITE_RAM + 0x2580u;
	if ((OBJECT(SPRITE_RAM + 0x2580u)->combat & 0x40u) != 0u && (OBJECT(object)->contact_mask & 0x10u) != 0u)
		slot_flags |= 8u;
	return slot_flags;
}

/* Unused: Copies the object's byte at the given field offset into the same field of each of its parts,
   as many blocks as its part count says. */
void copy_object_data(uint16_t offset, uint32_t source_object)
{
	uint16_t count = 0;
	uint32_t dest_object = 0;
	uint16_t parts_remaining = 0;

	count = (uint16_t)(OBJECT(source_object)->parts - 1u);
	dest_object = source_object;
	do
	{
		mem_write8(dest_object + offset, mem_read8(source_object + offset));
		parts_remaining = count - 1u;
		count = parts_remaining;
		dest_object += 0x80u;
	} while (parts_remaining != 0xFFFFu);
}

/* Unused: Copies the object's word at the given field offset into the same field of each of its parts,
   as many blocks as its part count says. */
void copy_first_part_word_at_offset_to_all_parts(uint16_t offset, uint32_t source_object)
{
	uint16_t count = 0;
	uint32_t dest_object = 0;
	uint16_t parts_remaining = 0;

	count = (uint16_t)(mem_read8(source_object + 0x21u) - 1u);
	dest_object = source_object;
	do
	{
		mem_write16(dest_object + (int16_t)offset, mem_read16(source_object + (int16_t)offset));
		parts_remaining = count - 1u;
		count = parts_remaining;
		dest_object += 0x80u;
	} while (parts_remaining != 0xFFFFu);
}

/* Unused: Stores the angle from the entity to the target in the entity's target angle field. */
void aim_object_itself_at_target_as_turret(uint32_t entity, uint32_t target)
{
	uint32_t turret = 0;

	turret = entity;
	aim_turret_at_object(entity, turret, target);
}

/* Works out the angle from the object's box centre to the target's box centre and stores it in the
   turret's target angle field. */
void aim_turret_at_object(uint32_t object, uint32_t turret, uint32_t target)
{
	uint32_t ignored = 0, x_component = 0, y_delta = 0;

	x_component = (uint16_t)(OBJECT(target)->box_x - OBJECT(object)->box_x);
	y_delta = (uint16_t)(OBJECT(target)->box_y - OBJECT(object)->box_y);
	compute_sprite_angle_quadrant(&ignored, &x_component, &y_delta);
	OBJECT(turret)->target_angle = y_delta;
}

/* Unused: Stores the angle from the entity to the target as the entity's aim angle. */
void face_object_toward_target_from_screen_offset(uint32_t entity, uint32_t target)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, sprite_object = 0;

	sprite_object = entity;
	compute_sprite_facing_from_offset(entity, sprite_object, target, &ignored, &ignored_2, &ignored_3);
}

/* Works out the angle from the first object's box centre to the target's box centre and stores it as the
   second object's aim angle. */
void compute_sprite_facing_from_offset(uint32_t screen_position, uint32_t sprite_object, uint32_t target_position, uint32_t *p_combined_angle, uint32_t *p_x_component, uint32_t *p_y_component)
{
	uint32_t x_component = 0, y_component = 0;

	x_component = (uint16_t)(OBJECT(target_position)->box_x - OBJECT(screen_position)->box_x);
	y_component = (uint16_t)(OBJECT(target_position)->box_y - OBJECT(screen_position)->box_y);
	compute_sprite_angle_quadrant(p_combined_angle, &x_component, &y_component);
	OBJECT(sprite_object)->aim_angle = y_component;
	*p_x_component = (*p_x_component & 0xFFFF0000u) | (x_component & 0xFFFFu);
	*p_y_component = (*p_y_component & 0xFFFF0000u) | (y_component & 0xFFFFu);
}

/* Turns signed x and y offsets into an angle around the full 256-step circle: halves them, works on
   their absolute values through normalize_angle_pair and corrects the angle for the quadrant; the angle
   comes back in the y component. */
void compute_sprite_angle_quadrant(uint32_t *p_combined_angle, uint32_t *p_x_component, uint32_t *p_y_component)
{
	uint32_t x_component = *p_x_component;
	uint32_t y_component = *p_y_component;

	x_component = (uint16_t)((int16_t)x_component >> 1);
	y_component = (uint16_t)((int16_t)y_component >> 1);
	if ((int16_t)x_component < 0)
	{
		if ((int16_t)y_component < 0)
		{
			x_component = (uint16_t)(0u - x_component);
			y_component = (uint16_t)(0u - y_component);
			normalize_angle_pair(p_combined_angle, &x_component, &y_component);
			y_component = (y_component & ~0xFFu) | (uint8_t)(y_component - 0x80u);
		}
		else
		{
			x_component = (uint16_t)(0u - x_component);
			normalize_angle_pair(p_combined_angle, &x_component, &y_component);
			y_component = (y_component & ~0xFFu) | (uint8_t)(0u - y_component);
		}
	}
	else if ((int16_t)y_component < 0)
	{
		y_component = (uint16_t)(0u - y_component);
		normalize_angle_pair(p_combined_angle, &x_component, &y_component);
		y_component = (y_component & ~0xFFu) | (uint8_t)(0u - y_component);
		y_component = (y_component & ~0xFFu) | (uint8_t)(y_component - 0x80u);
	}
	else
		normalize_angle_pair(p_combined_angle, &x_component, &y_component);
	*p_x_component = (*p_x_component & 0xFFFF0000u) | (x_component & 0xFFFFu);
	*p_y_component = (*p_y_component & 0xFFFF0000u) | (y_component & 0xFFFFu);
}

/* Scales a pair of non-negative offsets down together until both fit in four bits, then looks the angle
   for the pair up in the angle table and returns it in place of the second offset. */
void normalize_angle_pair(uint32_t *p_combined_angle, uint32_t *p_base_angle, uint32_t *p_angle_index)
{
	uint16_t base_angle = (uint16_t)*p_base_angle;
	uint16_t angle_index = (uint16_t)*p_angle_index;
	uint16_t combined_angle = 0;
	uint16_t excess_bits = 0;

	combined_angle = angle_index | base_angle;
	for (;;)
	{
		excess_bits = combined_angle & 0xF0u;
		combined_angle = excess_bits;
		if (excess_bits == 0u)
			break;
		combined_angle = combined_angle >> 1;
		base_angle = base_angle >> 1;
		angle_index = angle_index >> 1;
	}
	base_angle = (uint16_t)(base_angle << 4);
	angle_index = angle_table[(angle_index + base_angle) & 0xFFu];
	ground_distance_0_7 = combined_angle;
	fetch_x_offset_0_7 = base_angle;
	*p_combined_angle = (*p_combined_angle & 0xFFFF0000u) | combined_angle;
	*p_base_angle = (*p_base_angle & 0xFFFF0000u) | base_angle;
	*p_angle_index = (*p_angle_index & 0xFFFF0000u) | angle_index;
}

/* Sets the object's x and y speeds from its angle and its speed field, and returns the speed through the
   speed output. */
void set_sprite_direction_from_speed(uint32_t sprite_object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint8_t angle = 0;
	uint16_t speed_low = 0;
	uint32_t object = 0;

	object = sprite_object;
	angle = OBJECT(object)->angle;
	speed_low = OBJECT(object)->speed;
	ground_distance_0_7 = speed_low;
	*p_direction = set_sprite_direction_vector(angle, speed_low, object);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed_low;
}

/* Splits a speed along a direction angle into the object's x_speed and y_speed and returns the x speed. */
uint32_t set_sprite_direction_vector(uint8_t direction, uint16_t speed, uint32_t object)
{
	uint32_t ignored = 0, x_speed = 0, y_component = 0;

	speed = (speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	compute_direction_vector(direction, speed, &x_speed, &y_component, &ignored);
	fetch_x_offset_0_7 = x_speed;
	fetch_x_offset_16_31 = x_speed;
	x_speed = (x_speed & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
	OBJECT(object)->x_speed = x_speed;
	OBJECT(object)->y_speed = y_component;
	return x_speed;
}

/* Turns a direction angle and a speed into x and y speed components: the unit vector for the angle comes
   from direction_vectors, is scaled by the speed and shifted down eight bits, and the y component is
   negated because screen y points down. */
void compute_direction_vector(uint16_t direction, uint16_t speed, uint32_t *p_x_component, uint32_t *p_y_component, uint32_t *p_vector_table_ptr)
{
	direction = (direction & 0xFFu) << 2;
	*p_vector_table_ptr = direction_vectors_ADDRESS + direction;
	*p_x_component = (uint16_t)UNIT_VECTOR(*p_vector_table_ptr)->x_unit;
	*p_vector_table_ptr += 2u;
	*p_x_component = (int32_t)((uint32_t)(int16_t)*p_x_component * (int16_t)speed) >> 8;
	*p_y_component = (int32_t)((uint32_t)(int16_t)(0u - UNIT_VECTOR(*p_vector_table_ptr - 0x2u)->y_unit) * (int16_t)speed) >> 8;
	probe_tile_kind_0_15 = direction;
}

/* Unused: Clears the object's status word, its speed, and its x and y speeds and accelerations. */
void clear_status_speed_and_motion_words(uint32_t object)
{
	OBJECT(object)->status = 0u;
	OBJECT(object)->speed = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Unused: Turns the object's angle one step toward its target angle, by at most its turn speed, keeping
   it inside the range given by two more byte fields, and stores it back. */
void turn_angle_toward_target_within_range_limits(uint32_t sprite_object)
{
	uint8_t ride_state = 0, start_ride_state = 0, target_angle = 0;
	uint32_t sprite = 0, turned_angle = 0;

	sprite = sprite_object;
	turned_angle = OBJECT(sprite)->angle;
	target_angle = OBJECT(sprite)->target_angle;
	ride_state = OBJECT(sprite)->ride_state;
	start_ride_state = OBJECT(sprite)->start_ride_state;
	second_probe_x_0_15 = OBJECT(sprite)->turn_speed;
	turned_angle = turn_angle_within_range(turned_angle, target_angle, ride_state, start_ride_state);
	if ((uint8_t)turned_angle == OBJECT(sprite)->angle)
	{
		OBJECT(sprite)->angle = turned_angle;
		return;
	}
	OBJECT(sprite)->angle = turned_angle;
}

/* Turns an angle one step toward the target angle, by at most the turn speed passed in a scratch
   variable and with no range limit, and returns the new angle; the second output is always zero. */
void turn_angle_toward_target(uint8_t target, uint32_t *p_current_position, uint32_t *p_range_start)
{
	uint32_t current_position = *p_current_position;
	uint8_t range_size = 0, range_start = 0;

	range_start = 0u;
	range_size = 0u;
	current_position = turn_angle_within_range(current_position, target, range_start, range_size);
	*p_current_position = (*p_current_position & 0xFFFF0000u) | (current_position & 0xFFFFu);
	*p_range_start = (*p_range_start & 0xFFFFFF00u) | range_start;
}

/* Turns an angle one step toward the target angle, taking the short way round and by at most the turn
   speed passed in a scratch variable; when a range size is given, an angle left outside the range is
   snapped to the nearer end of the range. Returns the new angle. */
uint32_t turn_angle_within_range(uint32_t current_pos, uint8_t target, uint16_t range_start, uint8_t range_size)
{
	uint8_t backward_step = 0, distance_to_range_start = 0, edge_distance = 0, forward_turn_distance = 0, half_range_size = 0, turn_distance = 0;
	uint32_t distance_from_range_middle = 0, distance_to_range_edge = 0, distance_to_range_end = 0;
	uint8_t target_position = 0;

	target_position = target;
	edge_distance = (uint8_t)(target_position - current_pos);
	probe_y_0_15 = edge_distance;
	if (target_position == current_pos)
		return current_pos;
	if ((int8_t)edge_distance >= 0)
	{
		forward_turn_distance = edge_distance;
		if (forward_turn_distance <= (uint8_t)second_probe_x_0_15)
			second_probe_x_0_15 = forward_turn_distance;
		current_pos = (uint8_t)(current_pos + second_probe_x_0_15);
	}
	else
	{
		edge_distance = (uint8_t)(0u - edge_distance);
		probe_y_0_15 = edge_distance;
		turn_distance = edge_distance;
		if (turn_distance <= (uint8_t)second_probe_x_0_15)
			second_probe_x_0_15 = turn_distance;
		backward_step = (uint8_t)(0u - second_probe_x_0_15);
		current_pos = (uint8_t)(current_pos + backward_step);
		second_probe_x_0_15 = (uint8_t)(0u - backward_step);
	}
	if (range_size != 0u)
	{
		half_range_size = range_size >> 1;
		distance_from_range_middle = (uint8_t)(range_start + half_range_size);
		distance_from_range_middle = absolute_byte_difference(current_pos, distance_from_range_middle);
		probe_y_0_15 = distance_from_range_middle & 0xFFu;
		if (half_range_size < probe_y_0_15)
		{
			distance_to_range_edge = range_start;
			distance_to_range_edge = absolute_byte_difference(current_pos, distance_to_range_edge);
			distance_to_range_start = distance_to_range_edge;
			second_probe_x_0_15 = distance_to_range_start;
			distance_to_range_end = (uint8_t)(range_start + range_size);
			distance_to_range_end = absolute_byte_difference(current_pos, distance_to_range_end);
			probe_y_0_15 = distance_to_range_end & 0xFFu;
			if (distance_to_range_start < probe_y_0_15)
				current_pos = range_start;
			else
			{
				current_pos = range_start;
				current_pos = (uint8_t)(current_pos + range_size);
			}
		}
	}
	return current_pos;
}

/* Returns the absolute value of the difference of two byte values taken as a signed byte, which is the
   shortest distance between two angles on the 256-step circle. */
uint32_t absolute_byte_difference(uint8_t first_value, uint32_t second_value)
{
	uint8_t difference = 0;

	difference = second_value - first_value;
	second_value = difference;
	if ((int8_t)difference < 0)
		second_value = (uint8_t)(0u - second_value);
	return second_value;
}
