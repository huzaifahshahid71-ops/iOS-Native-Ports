/**
 *    Name:        enemies/outlaws.c
 *    Description: the outlaws: their actions, aim, shots and states
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Dispatches an enemy's step through a table of handler addresses, running spawn, reset, facing,
   explosion collision, or speed clamp as indexed. */
void enemy_step_dispatch(uint32_t tile_number, uint16_t sub_index, uint32_t enemy, uint32_t *p_result_value, uint32_t *p_collision_distance, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_8_states, 0xCu + (uint32_t)(int16_t)sub_index);
	switch (jump_target)
	{
	case spawn_type_8_object_ADDRESS:
		*p_result_value = spawn_type_8_object(enemy);
		break;
	case empty_enemy_step_stub_ADDRESS:
		empty_enemy_step_stub();
		break;
	case set_enemy_facing_direction_ADDRESS:
		set_enemy_facing_direction(enemy);
		break;
	case boss_explosion_hit_check_ADDRESS:
		boss_explosion_hit_check(tile_number, enemy, p_result_value, p_collision_distance, p_y_distance, p_target_slot);
		break;
	case clamp_enemy_y_speed_ADDRESS:
		clamp_enemy_y_speed(enemy);
		break;
	}
}

/* Loads an object from the type-8 parts table, sets its initial direction from the table entry, and
   configures its sprite type and part index. */
uint32_t spawn_type_8_object(uint32_t object)
{
	uint32_t ignored = 0, parts_table_pointer = 0, table_data = 0;

	OBJECT(object)->animations = type_8_first_animation_ADDRESS;
	parts_table_pointer = type_8_parts_ADDRESS;
	load_object_data_from_table(object, &table_data, &ignored, &parts_table_pointer);
	set_boss_health_by_player_count(object, parts_table_pointer);
	OBJECT(object)->draw_order = 0x10u;
	OBJECT(object)->state++;
	return table_data;
}

/* Empty handler that does nothing. */
void empty_enemy_step_stub(void)
{
}

/* Decrements the enemy's state, flags it as in combat, sets its angle to 0x40 if its x is 0x108 or more
   and to the opposite angle otherwise, clears its animation flag, sets draw order 0x40 and a y
   acceleration. */
void set_enemy_facing_direction(uint32_t enemy)
{
	uint8_t angle = 0;

	OBJECT(enemy)->state--;
	OBJECT(enemy)->combat |= 0x80u;
	angle = 0x40u;
	if (OBJECT(enemy)->x < 0x108u)
		angle = (uint8_t)(0u - angle);
	OBJECT(enemy)->angle = angle;
	OBJECT(enemy)->animation_flags &= ~4u;
	OBJECT(enemy)->draw_order = 0x40u;
	OBJECT(enemy)->y_acceleration = -0x30;
}

/* Checks for a collision below the boss during an explosion, and on hit plays explosion sounds and sets
   a launch direction vector. */
void boss_explosion_hit_check(uint32_t tile_number, uint32_t boss, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint8_t sound_byte = 0;
	uint32_t ignored = 0, object = 0, y_position = 0;

	if (OBJECT(boss)->y_speed < -0x700)
	{
		OBJECT(boss)->y_speed = -0x700;
		OBJECT(boss)->y_acceleration = 0;
	}
	*p_y_distance = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, boss, 0u, p_collision_tile, p_collision_distance, p_y_distance, &y_position, p_target_slot, &ground_found, &ignored_2);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found)
	{
		*p_collision_distance = (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(boss)->y += *p_collision_distance;
		OBJECT(boss)->x_acceleration = 0;
		OBJECT(boss)->x_speed = 0;
		OBJECT(boss)->y_acceleration = 0;
		OBJECT(boss)->y_speed = 0;
		OBJECT(boss)->animation_flags &= ~4u;
		OBJECT(boss)->state--;
		OBJECT(boss)->attack = 4u;
		sound_byte = 0x23u;
		queue_or_play_sound(sound_byte, 0u);
		sound_byte = 0x24u;
		queue_or_play_sound(sound_byte, ignored);
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x10u;
		if ((int8_t)OBJECT(boss)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFFFu) | (uint16_t)(0u - *p_collision_tile);
		OBJECT(boss)->y_acceleration = -0x40;
		*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | 0x280u;
		ground_distance_0_7 = *p_collision_distance;
		object = boss;
		*p_y_distance = set_sprite_direction_vector(*p_collision_tile, *p_collision_distance, object);
	}
}

/* Clamps the enemy's y speed to a minimum of -0x700 and zeroes its y acceleration when it falls below
   that. */
void clamp_enemy_y_speed(uint32_t enemy)
{
	if (OBJECT(enemy)->y_speed < -0x700)
	{
		OBJECT(enemy)->y_speed = -0x700;
		OBJECT(enemy)->y_acceleration = 0;
	}
}

/* Dispatches the Dark Horse boss's step through a switch, running type-13 object load, wall collision
   check, or a no-op as indexed. */
void dark_horse_step_dispatch(uint32_t tile_number, uint16_t sub_index, uint32_t boss, uint32_t *p_result_value, uint32_t *p_collision_distance, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	switch (sub_index)
	{
	case 0:
		*p_result_value = load_type_13_object(boss);
		break;
	case 4:
		check_dark_horse_ground_bounce(tile_number, boss, p_result_value, p_collision_distance, p_y_distance, p_target_slot);
		break;
	case 8:
		skip_dark_horse_action();
		break;
	}
}

/* Loads the object from the type 13 parts table, sets draw order 0x10, an x speed of 0xC0 and a y
   acceleration, and advances its state. */
uint32_t load_type_13_object(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, object_id = 0;

	OBJECT(object)->animations = type_13_first_animation_ADDRESS;
	data_pointer = type_13_parts_ADDRESS;
	load_object_data_from_table(object, &object_id, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x10u;
	OBJECT(object)->state++;
	OBJECT(object)->x_speed = 0xC0;
	OBJECT(object)->y_acceleration = -0x30;
	return object_id;
}

/* Clamps the boss's y speed, then probes the ground below it; on a hit snaps its y and, if it was still
   moving sideways, stops its x speed, bounces it with a quarter of its y speed and plays sound 0x41,
   otherwise stops it completely, sets draw order 4 and advances its state. */
void check_dark_horse_ground_bounce(uint32_t tile_number, uint32_t boss, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint8_t sound_byte = 0;
	uint32_t y_position = 0;

	if (OBJECT(boss)->y_speed < -0x700)
	{
		OBJECT(boss)->y_speed = -0x700;
		OBJECT(boss)->y_acceleration = 0;
	}
	*p_x_position = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	y_position = 0xFFF4u;
	check_sprite_collision(tile_number, boss, 0u, p_collision_tile, p_y_distance, p_x_position, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (ground_found)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(boss)->y += *p_y_distance;
		if ((uint16_t)OBJECT(boss)->x_speed != 0u)
		{
			OBJECT(boss)->x_speed = 0;
			OBJECT(boss)->y_speed = (int16_t)(0u - OBJECT(boss)->y_speed) >> 2;
			OBJECT(boss)->y_acceleration = -0x40;
			OBJECT(boss)->animation_flags &= ~4u;
			sound_byte = 0x41u;
			queue_or_play_sound(sound_byte, 0u);
			return;
		}
		OBJECT(boss)->x_acceleration = 0;
		OBJECT(boss)->x_speed = 0;
		OBJECT(boss)->y_acceleration = 0;
		OBJECT(boss)->y_speed = 0;
		OBJECT(boss)->animation_flags &= ~4u;
		OBJECT(boss)->draw_order = 4u;
		OBJECT(boss)->state++;
	}
}

/* An empty function body that performs no operation. */
void skip_dark_horse_action(void)
{
}

/* When the object's state is 0xFF, starts animation 0xC, plays sounds 0xFE and 9, steps its state down,
   sets boss_death_cleanup and boss_defeated and advances scene_step. */
void trigger_object_explosion(uint32_t object)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0;

	if (OBJECT(object)->state == 0xFFu)
	{
		OBJECT(object)->animation = 0xCu;
		OBJECT(object)->animation_flags = 0u;
		sound_byte = 0xFEu;
		queue_or_play_sound(sound_byte, 0u);
		sound_byte = 9u;
		queue_or_play_sound(sound_byte, ignored);
		OBJECT(object)->state--;
		boss_death_cleanup = 1u;
		boss_defeated = 1u;
		scene_step++;
	}
}

/* If the enemy's state byte is negative, switches it to action 5 step 0 and returns 1, otherwise returns
   left_caller unchanged. */
uint32_t start_explosion_action_if_flagged(uint32_t enemy, uint32_t left_caller)
{
	uint32_t left_caller_2 = 0;

	if ((int8_t)OBJECT(enemy)->state >= 0)
		return left_caller;
	OBJECT(enemy)->action = 5u;
	OBJECT(enemy)->step = 0u;
	left_caller_2 = 1u;
	return left_caller_2;
}

/* Dispatches the object's script step by its state byte to the script command, death check, death
   dispatch, Dark Horse phase, action dispatch, or explosion state handler. */
void dispatch_object_script_step(uint32_t *p_frame_flags, uint32_t *p_frame_value, uint32_t *p_frame_extra, uint32_t *p_frame_extra_two, uint32_t *p_frame_extra_three, uint32_t *p_frame_extra_four, uint32_t *p_frame_extra_five, uint32_t *p_object, uint32_t *p_wave_data)
{
	switch (OBJECT(*p_object)->action)
	{
	case 0:
		execute_object_script_command(*p_object, p_frame_flags, p_frame_extra_two, p_frame_extra_three, p_frame_extra_four, p_frame_extra_five, p_wave_data);
		return;
	case 1:
		check_boss_death_or_switch(*p_object);
		return;
	case 2:
		enemy_death_dispatch(p_frame_flags, p_frame_value, p_frame_extra, p_frame_extra_two, p_frame_extra_three, p_frame_extra_four, p_frame_extra_five, p_object, p_wave_data);
		return;
	case 3:
		dark_horse_phase_handler(*p_object, p_frame_flags, p_frame_extra_two, p_frame_extra_three, p_frame_extra_four, p_frame_extra_five);
		return;
	case 4:
		enemy_action_dispatch(p_frame_flags, p_frame_value, p_frame_extra, p_frame_extra_two, p_frame_extra_three, p_frame_extra_four, p_frame_extra_five, p_object, p_wave_data);
		return;
	case 5:
		*p_frame_extra_four = step_explosion_state(*p_frame_extra_four, *p_object);
		return;
	}
}

/* Dispatches the object's script command from its state byte, running one of seven actions such as frame
   counter updates, wave spawning, or timer ticks. */
void execute_object_script_command(uint32_t object, uint32_t *p_spawned_count, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	switch (OBJECT(object)->step)
	{
	case 0:
		enemy_increment_frame_counter(object);
		return;
	case 1:
		enemy_decrement_frame_counter(object);
		return;
	case 2:
		enemy_check_x_position_threshold(object);
		return;
	case 3:
		spawn_wave_batch(object, p_spawned_count, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		return;
	case 4:
		*p_speed_y = decrement_object_frame_timer(*p_speed_y, object);
		return;
	case 5:
		enemy_step_down_from_timer(object);
		return;
	case 6:
		tick_object_timer(object);
		return;
	}
}

/* Sets the object's wait to 0x80 and advances its step. */
void enemy_increment_frame_counter(uint32_t enemy)
{
	OBJECT(enemy)->wait = 0x80u;
	OBJECT(enemy)->step++;
}

/* Counts the enemy's wait down; when it expires advances its step, starts animation 1 and sets its x
   speed to the negative of its speed field. */
void enemy_decrement_frame_counter(uint32_t enemy)
{
	uint8_t wait = 0;

	wait = OBJECT(enemy)->wait;
	OBJECT(enemy)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->animation = 1u;
		OBJECT(enemy)->animation_flags = 0u;
		OBJECT(enemy)->x_speed = 0u - OBJECT(enemy)->speed;
	}
}

/* When the enemy's x position is 0x160 or less, advances its step and sets its x acceleration to 0x40. */
void enemy_check_x_position_threshold(uint32_t enemy)
{
	if (OBJECT(enemy)->x <= 0x160u)
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->x_acceleration = 0x40;
	}
}

/* Once the object's x speed is no longer negative, stops it, advances its step, starts animation 4 with
   a wait of 0xBE and spawns a batch of enemies from the child script, storing the spawned count and
   linking the spawned object back to it when the count is 0xF. */
void spawn_wave_batch(uint32_t object, uint32_t *p_spawned_count, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	if (OBJECT(object)->x_speed >= 0)
	{
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->step++;
		OBJECT(object)->animation = 4u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->wait = 0xBEu;
		table_address = child_script_021b48_ADDRESS;
		initialise_wave_batch(object, table_address, &ignored, p_y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data);
		*p_spawned_count = probe_x_0_7 & 0xFFu;
		if (*p_spawned_count == 0xFu)
			OBJECT(script_arguments)->link = object;
	}
}

/* Counts the object's wait down; when it expires advances its step, starts animation 5 with a wait of
   0x40, clears boss_active and sets the sprite write position to its maximum. */
uint32_t decrement_object_frame_timer(uint32_t value, uint32_t object)
{
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->animation = 5u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->wait = 0x40u;
		boss_active = 0u;
		value = return_minus_one_in_ground_distance();
	}
	return value;
}

/* Counts the enemy's wait down; when it expires advances its step, starts animation 0xB with a wait of
   0x48 and plays sound 0x13. */
void enemy_step_down_from_timer(uint32_t enemy)
{
	uint8_t sound_byte = 0;
	uint8_t wait = 0;

	wait = OBJECT(enemy)->wait;
	OBJECT(enemy)->wait = wait - 1u;
	if (wait != 1u)
		return;
	OBJECT(enemy)->step++;
	OBJECT(enemy)->animation = 0xBu;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->wait = 0x48u;
	sound_byte = 0x13u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Decrements the object's timer and, when it reaches one, switches its state to one and resets a
   counter. */
void tick_object_timer(uint32_t object)
{
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(object)->action = 1u;
		OBJECT(object)->step = 0u;
	}
}

/* Action 1 handler: runs die_face_check_or_switch on the object (the step switch has no other case). */
void check_boss_death_or_switch(uint32_t object)
{
	switch (OBJECT(object)->step)
	{
	case 0:
		break;
	}
	die_face_check_or_switch(object);
}

/* Triggers the object's explosion; unless that switched it to action 5, sets it to action 4 when the
   sprite slot flags read zero and to action 2 otherwise, with its wait and step cleared. */
void die_face_check_or_switch(uint32_t object)
{
	uint32_t left_caller = 0, sprite_slot_flags = 0;

	trigger_object_explosion(object);
	left_caller = 0u;
	left_caller = start_explosion_action_if_flagged(object, left_caller);
	if (left_caller != 0u)
		return;
	sprite_slot_flags = read_sprite_slot_flags();
	if (sprite_slot_flags == 0u)
	{
		OBJECT(object)->action = 4u;
		OBJECT(object)->wait = 0u;
		OBJECT(object)->step = 0u;
		return;
	}
	OBJECT(object)->action = 2u;
	OBJECT(object)->wait = 0u;
	OBJECT(object)->step = 0u;
}

/* Dispatches an enemy's death animation step through its state byte, running face-check, fall, launch,
   settle, or the Dark Horse death sequence. */
void enemy_death_dispatch(uint32_t *p_frame_flags, uint32_t *p_frame_value, uint32_t *p_frame_extra, uint32_t *p_frame_extra_two, uint32_t *p_frame_extra_three, uint32_t *p_frame_extra_four, uint32_t *p_frame_extra_five, uint32_t *p_object, uint32_t *p_frame_extra_six)
{
	switch (OBJECT(*p_object)->step)
	{
	case 0:
		die_face_check_or_increment(*p_object);
		return;
	case 1:
		die_face_check_or_reset(*p_object);
		return;
	case 2:
		enemy_death_fall(*p_object);
		return;
	case 3:
		enemy_death_launch(*p_object);
		return;
	case 4:
		dark_horse_death_sequence(p_frame_flags, p_frame_value, p_frame_extra, p_frame_extra_two, p_frame_extra_three, p_frame_extra_four, p_frame_extra_five, p_object, p_frame_extra_six);
		return;
	case 5:
		enemy_death_launch_no_face_check(*p_object);
		return;
	case 6:
		dark_horse_defeat_transition(p_frame_flags, p_frame_value, p_frame_extra, p_frame_extra_two, p_frame_extra_three, p_frame_extra_four, p_frame_extra_five, p_object, p_frame_extra_six);
		return;
	case 7:
		enemy_death_settle(*p_object);
		return;
	}
}

/* Triggers the object's explosion and, unless that switched it to action 5, advances its step. */
void die_face_check_or_increment(uint32_t object)
{
	uint32_t left_caller = 0;

	trigger_object_explosion(object);
	left_caller = 0u;
	left_caller = start_explosion_action_if_flagged(object, left_caller);
	if (left_caller != 0u)
		return;
	OBJECT(object)->step++;
}

/* Triggers the object's explosion and, unless that switched it to action 5, starts animation 5 with a
   wait of 0x38, advances its step and plays sound 0x13. */
void die_face_check_or_reset(uint32_t object)
{
	uint8_t sound_byte = 0;
	uint32_t left_caller = 0;

	trigger_object_explosion(object);
	left_caller = 0u;
	left_caller = start_explosion_action_if_flagged(object, left_caller);
	if (left_caller != 0u)
		return;
	OBJECT(object)->animation = 5u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->wait = 0x38u;
	OBJECT(object)->step++;
	sound_byte = 0x13u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Triggers the enemy's explosion and, unless that switched it to action 5, counts its wait down and when
   it expires advances its step and starts animation 0xB. */
void enemy_death_fall(uint32_t enemy)
{
	uint32_t left_caller = 0;
	uint8_t wait = 0;

	trigger_object_explosion(enemy);
	left_caller = 0u;
	left_caller = start_explosion_action_if_flagged(enemy, left_caller);
	if (left_caller != 0u)
		return;
	wait = OBJECT(enemy)->wait;
	OBJECT(enemy)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->animation = 0xBu;
		OBJECT(enemy)->animation_flags = 0u;
	}
}

/* Triggers the enemy's explosion; unless that switched it to action 5 or its animation_flags bit 2 is
   set, advances its step, starts animation 1 and sets its x speed from its speed field, negated when it
   is mirrored. */
void enemy_death_launch(uint32_t enemy)
{
	uint16_t x_speed = 0;
	uint32_t left_caller = 0;

	trigger_object_explosion(enemy);
	left_caller = 0u;
	left_caller = start_explosion_action_if_flagged(enemy, left_caller);
	if (left_caller != 0u)
		return;
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
		return;
	OBJECT(enemy)->step++;
	OBJECT(enemy)->animation = 1u;
	OBJECT(enemy)->animation_flags = 0u;
	x_speed = OBJECT(enemy)->speed;
	if (OBJECT(enemy)->mirrored != 0u)
		x_speed = (uint16_t)(0u - x_speed);
	OBJECT(enemy)->x_speed = x_speed;
}

/* Triggers the object's explosion; once its x leaves the 8 to 0x1F8 range it stops its x movement, flips
   its mirrored flag, starts animation 1 (animation 0xC when its state is negative), advances its step
   and sets a wait of 0x10. */
void dark_horse_death_sequence(uint32_t *p_frame_flags, uint32_t *p_frame_value, uint32_t *p_frame_extra, uint32_t *p_frame_extra_two, uint32_t *p_frame_extra_three, uint32_t *p_frame_extra_four, uint32_t *p_frame_extra_five, uint32_t *p_boss, uint32_t *p_frame_extra_six)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	trigger_object_explosion(*p_boss);
	if (!X_BETWEEN(OBJECT(*p_boss)->x, PAST_LEFT(0x70), PAST_LEFT(0x68)) && X_BETWEEN(OBJECT(*p_boss)->x, PAST_LEFT(0x70), PAST_RIGHT(0x68)))
		return;
	OBJECT(*p_boss)->x_acceleration = 0;
	OBJECT(*p_boss)->x_speed = 0;
	OBJECT(*p_boss)->mirrored ^= 1u;
	OBJECT(*p_boss)->animation = 1u;
	OBJECT(*p_boss)->animation_flags = 0u;
	if ((int8_t)OBJECT(*p_boss)->state < 0)
	{
		apply_object_frame(p_frame_flags, p_frame_value, p_frame_extra, p_frame_extra_two, p_frame_extra_three, p_frame_extra_four, p_frame_extra_five, p_boss, &ignored, &ignored_2, p_frame_extra_six, &ignored_3);
		OBJECT(*p_boss)->animation = 0xCu;
		OBJECT(*p_boss)->animation_flags = 0u;
	}
	OBJECT(*p_boss)->step++;
	OBJECT(*p_boss)->wait = 0x10u;
}

/* Triggers the enemy's explosion and on the last frame assigns a horizontal velocity from its stored
   speed, without checking the facing direction. */
void enemy_death_launch_no_face_check(uint32_t enemy)
{
	uint16_t x_speed = 0;
	uint8_t wait = 0;

	trigger_object_explosion(enemy);
	wait = OBJECT(enemy)->wait;
	OBJECT(enemy)->wait = wait - 1u;
	if (wait != 1u)
		return;
	OBJECT(enemy)->step++;
	x_speed = OBJECT(enemy)->speed;
	if (OBJECT(enemy)->mirrored != 0u)
		x_speed = (uint16_t)(0u - x_speed);
	OBJECT(enemy)->x_speed = x_speed;
}

/* Triggers the object's explosion; while its x is within 0xC0 to 0x140 it stops its x movement, advances
   its step and starts animation 3, then either applies the object frame (negative state) or spawns a
   wave batch from the child script. */
void dark_horse_defeat_transition(uint32_t *p_frame_flags, uint32_t *p_frame_value, uint32_t *p_frame_extra, uint32_t *p_frame_extra_two, uint32_t *p_frame_extra_three, uint32_t *p_frame_extra_four, uint32_t *p_frame_extra_five, uint32_t *p_boss, uint32_t *p_frame_extra_six)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, table_address = 0;

	trigger_object_explosion(*p_boss);
	if (OBJECT(*p_boss)->x < 0xC0u || OBJECT(*p_boss)->x >= 0x140u)
		return;
	OBJECT(*p_boss)->x_acceleration = 0;
	OBJECT(*p_boss)->x_speed = 0;
	OBJECT(*p_boss)->step++;
	OBJECT(*p_boss)->wait = 1u;
	OBJECT(*p_boss)->animation = 3u;
	OBJECT(*p_boss)->animation_flags = 0u;
	if ((int8_t)OBJECT(*p_boss)->state < 0)
	{
		apply_object_frame(p_frame_flags, p_frame_value, p_frame_extra, p_frame_extra_two, p_frame_extra_three, p_frame_extra_four, p_frame_extra_five, p_boss, &ignored_2, &ignored_3, p_frame_extra_six, &ignored_4);
		OBJECT(*p_boss)->animation = 0xCu;
		OBJECT(*p_boss)->animation_flags = 0u;
		return;
	}
	table_address = child_script_021b48_ADDRESS;
	initialise_wave_batch(*p_boss, table_address, &ignored, p_frame_extra_two, p_frame_extra_three, p_frame_extra_four, p_frame_extra_five, &ignored_2, &ignored_3, p_frame_extra_six);
	*p_frame_flags = probe_x_0_7 & 0xFFu;
	if (*p_frame_flags != 0xFu)
	{
		return;
	}
	OBJECT(script_arguments)->link = *p_boss;
}

/* Triggers the enemy's explosion and, unless that switched it to action 5, counts its wait down and when
   it expires sets it to action 3 step 0. */
void enemy_death_settle(uint32_t enemy)
{
	uint32_t left_caller = 0;
	uint8_t wait = 0;

	trigger_object_explosion(enemy);
	left_caller = 0u;
	left_caller = start_explosion_action_if_flagged(enemy, left_caller);
	if (left_caller != 0u)
		return;
	wait = OBJECT(enemy)->wait;
	OBJECT(enemy)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(enemy)->action = 3u;
		OBJECT(enemy)->step = 0u;
	}
}

/* Triggers the object's explosion and, unless that switched it to action 5, runs the handler for its
   step: start timer, advance from sprites, aim and step, step-down transition, set counter on flag,
   reset on flag, wave spawner countdown or aim and set state. */
void dark_horse_phase_handler(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_flag, uint32_t *p_speed_z)
{
	uint16_t phase_step = 0;
	uint32_t left_caller = 0;

	trigger_object_explosion(boss);
	left_caller = 0u;
	left_caller = start_explosion_action_if_flagged(boss, left_caller);
	if (left_caller == 0u)
	{
		phase_step = (uint16_t)((uint32_t)(int8_t)OBJECT(boss)->step << 2);
		switch (phase_step)
		{
		case 0:
			start_object_timer(boss);
			break;
		case 4:
			advance_script_state_from_sprites(phase_step, boss, p_sprite_index, p_speed_x, p_speed_y, p_speed_flag, p_speed_z);
			break;
		case 8:
			enemy_aim_and_step(boss, p_speed_flag, p_speed_z);
			break;
		case 12:
			enemy_step_down_transition(boss);
			break;
		case 16:
			set_counter_on_flag(boss);
			break;
		case 20:
			reset_object_on_flag(boss);
			break;
		case 24:
			tick_wave_spawner_countdown(phase_step, boss, p_sprite_index, p_speed_x, p_speed_y, p_speed_flag, p_speed_z);
			break;
		case 28:
			enemy_aim_and_set_state(boss, p_speed_flag, p_speed_z);
			break;
		}
	}
}

/* Points the object's table at a fixed record, advances its step and loads its wait from a byte table
   indexed by difficulty_rank. */
void start_object_timer(uint32_t object)
{
	OBJECT(object)->table = object_timer_start_part_record_ADDRESS;
	OBJECT(object)->step++;
	OBJECT(object)->wait = TABLE8(object_timer_wait_by_rank, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
}

/* Computes entity sprite speeds and positions, then either clears the object's timer and sets its state
   to one when the sprite slot is empty, or advances the script state byte. */
void advance_script_state_from_sprites(uint32_t speed_z, uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_y, uint32_t *p_speed_z_output)
{
	uint32_t object_2 = 0;

	update_nearest_player(object, p_x_position, p_y_position, p_speed_flag, p_speed_y, p_speed_z_output, &speed_z, &object_2);
	if (OBJECT(object_2)->mode == 0u)
	{
		OBJECT(object)->action = 1u;
		OBJECT(object)->wait = 0u;
		OBJECT(object)->step = 0u;
		return;
	}
	OBJECT(object)->step++;
}

/* Computes the aim toward its target, limits the aim angle to a range and copies it to the angle of the
   object and its slots, then counts its wait down: when it expires advances the step and sets script
   flag 0x10, otherwise steps back and restarts animation 7. */
void enemy_aim_and_step(uint32_t enemy, uint32_t *p_facing_angle, uint32_t *p_direction_vector)
{
	uint32_t ignored_2 = 0;
	uint8_t clamped_angle = 0;
	uint32_t enemy_object = 0, ignored = 0, sprite_offset = 0;
	uint8_t wait = 0;

	enemy_object = enemy;
	get_nearest_player_object(enemy_object, &ignored, &sprite_offset, &ignored_2);
	compute_sprite_facing_from_offset(enemy, enemy_object, sprite_offset, p_facing_angle, p_direction_vector, &ignored);
	clamped_angle = (uint8_t)(OBJECT(enemy)->aim_angle - 0x80u);
	if (clamped_angle < 0x20u)
		clamped_angle = 0x20u;
	if (clamped_angle > 0xE0u)
		clamped_angle = 0xE0u;
	clamped_angle -= 0x80u;
	OBJECT(enemy)->aim_angle = clamped_angle;
	OBJECT(enemy)->angle = clamped_angle;
	OBJECT(enemy + 0x380u)->angle = clamped_angle;
	OBJECT(enemy + 0x400u)->angle = clamped_angle;
	OBJECT(enemy + 0x480u)->angle = clamped_angle;
	wait = OBJECT(enemy)->wait;
	OBJECT(enemy)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->script_flags |= 0x10u;
		return;
	}
	OBJECT(enemy)->step--;
	OBJECT(enemy)->animation = 7u;
	OBJECT(enemy)->animation_flags = 0u;
}

/* Clears movement flags and plays a step-down sound, then transitions the enemy to the next animation
   state, or to state six with a new timer when a specific flag is set. */
void enemy_step_down_transition(uint32_t enemy)
{
	uint8_t sound_byte = 0;
	uint8_t previous_movement_flags = 0, movement_flags_before_clear = 0, movement_flags_before_step = 0;

	previous_movement_flags = OBJECT(enemy)->script_flags;
	OBJECT(enemy)->script_flags = previous_movement_flags & ~2u;
	if ((previous_movement_flags & 2u) != 0u)
	{
		OBJECT(enemy)->step = 5u;
		return;
	}
	movement_flags_before_clear = OBJECT(enemy)->script_flags;
	OBJECT(enemy)->script_flags = movement_flags_before_clear & ~1u;
	if ((movement_flags_before_clear & 1u) == 0u)
		return;
	OBJECT(enemy)->animation_flags &= ~4u;
	OBJECT(enemy + 0x380u)->animation_flags &= ~4u;
	OBJECT(enemy + 0x400u)->animation_flags &= ~4u;
	OBJECT(enemy + 0x480u)->animation_flags &= ~4u;
	sound_byte = 0xAu;
	queue_or_play_sound(sound_byte, 0u);
	movement_flags_before_step = OBJECT(enemy)->script_flags;
	OBJECT(enemy)->script_flags = movement_flags_before_step & 0xEFu;
	if ((movement_flags_before_step & 0x10u) != 0u)
	{
		OBJECT(enemy)->step = 6u;
		OBJECT(enemy)->wait = TABLE8(object_timer_wait_by_rank, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(enemy)->step++;
}

/* Sets the object's counter to five when a specific flag in its state byte is set. */
void set_counter_on_flag(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
		OBJECT(object)->step = 5u;
}

/* Resets the object's timer and switches its state to one when a specific flag in its state byte is set. */
void reset_object_on_flag(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->action = 1u;
		OBJECT(object)->wait = 0u;
		OBJECT(object)->step = 0u;
	}
}

/* Counts the spawner's timer down each frame and, when it expires, increments the wave counter and
   recomputes sprite speeds, resetting the counter to five if the sprite is unused. */
void tick_wave_spawner_countdown(uint32_t speed_z, uint32_t spawner, uint32_t *p_sprite_index, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z_low)
{
	uint32_t object = 0;
	uint8_t wait = 0;

	wait = OBJECT(spawner)->wait;
	OBJECT(spawner)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(spawner)->step++;
		update_nearest_player(spawner, p_sprite_index, p_speed_flag, p_speed_x, p_speed_y, p_speed_z_low, &speed_z, &object);
		if (OBJECT(object)->mode == 0u)
			OBJECT(spawner)->step = 5u;
	}
}

/* Computes the aim toward its target, limits the aim angle to a range, copies it to the angle of the
   object and its slots, starts animation 7, sets its step to 3 and sets script flag 0x10. */
void enemy_aim_and_set_state(uint32_t enemy, uint32_t *p_facing_angle, uint32_t *p_direction_vector)
{
	uint32_t ignored_2 = 0;
	uint8_t clamped_angle = 0;
	uint32_t enemy_object = 0, ignored = 0, sprite_entry = 0;

	enemy_object = enemy;
	get_nearest_player_object(enemy_object, &ignored, &sprite_entry, &ignored_2);
	compute_sprite_facing_from_offset(enemy, enemy_object, sprite_entry, p_facing_angle, p_direction_vector, &ignored);
	clamped_angle = (uint8_t)(OBJECT(enemy)->aim_angle - 0x80u);
	if (clamped_angle < 0x20u)
		clamped_angle = 0x20u;
	if (clamped_angle > 0xE0u)
		clamped_angle = 0xE0u;
	clamped_angle -= 0x80u;
	OBJECT(enemy)->aim_angle = clamped_angle;
	OBJECT(enemy)->angle = clamped_angle;
	OBJECT(enemy + 0x380u)->angle = clamped_angle;
	OBJECT(enemy + 0x400u)->angle = clamped_angle;
	OBJECT(enemy + 0x480u)->angle = clamped_angle;
	OBJECT(enemy)->animation = 7u;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->step = 3u;
	OBJECT(enemy)->script_flags |= 0x10u;
}

/* Dispatches an enemy's action step through its state byte, running action set, jump start, death end
   flag, or explosion state reset. */
void enemy_action_dispatch(uint32_t *p_frame_flags, uint32_t *p_frame_value, uint32_t *p_frame_extra, uint32_t *p_frame_extra_two, uint32_t *p_frame_extra_three, uint32_t *p_frame_extra_four, uint32_t *p_frame_extra_five, uint32_t *p_object, uint32_t *p_frame_extra_six)
{
	switch (OBJECT(*p_object)->step)
	{
	case 0:
		start_animation_three_and_advance(*p_object);
		return;
	case 1:
		enemy_start_jump(*p_object);
		return;
	case 2:
		enemy_death_end_flag(*p_object);
		return;
	case 3:
		reset_explosion_object_state(p_frame_flags, p_frame_value, p_frame_extra, p_frame_extra_two, p_frame_extra_three, p_frame_extra_four, p_frame_extra_five, p_object, p_frame_extra_six);
		return;
	}
}

/* Starts animation 3, clears the animation flags and advances the object's step. */
void start_animation_three_and_advance(uint32_t object)
{
	OBJECT(object)->animation = 3u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
}

/* Starts animation 6 with a wait of 0x60, advances the step, sets a y speed of 0x500 with a y
   acceleration, sets an x speed of 0x200 (negated when mirrored) and plays sound 0x13. */
void enemy_start_jump(uint32_t enemy)
{
	uint8_t sound_byte = 0;
	uint16_t x_speed = 0;

	OBJECT(enemy)->animation = 6u;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->wait = 0x60u;
	OBJECT(enemy)->step++;
	OBJECT(enemy)->y_speed = 0x500;
	OBJECT(enemy)->y_acceleration = -0x40;
	x_speed = 0x200u;
	if (OBJECT(enemy)->mirrored != 0u)
		x_speed = (uint16_t)(0u - x_speed);
	OBJECT(enemy)->x_speed = x_speed;
	sound_byte = 0x13u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Triggers the enemy's explosion; once its y speed is negative clears animation_flags bit 2 on the
   object and its six following sprite slots and advances its step. */
void enemy_death_end_flag(uint32_t enemy)
{
	trigger_object_explosion(enemy);
	if (OBJECT(enemy)->y_speed < 0)
	{
		OBJECT(enemy)->animation_flags &= ~4u;
		OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
		OBJECT(enemy + 0x100u)->animation_flags &= ~4u;
		OBJECT(enemy + 0x180u)->animation_flags &= ~4u;
		OBJECT(enemy + 0x200u)->animation_flags &= ~4u;
		OBJECT(enemy + 0x280u)->animation_flags &= ~4u;
		OBJECT(enemy + 0x300u)->animation_flags &= ~4u;
		OBJECT(enemy)->step++;
	}
}

/* Triggers the explosion; once the object's y is 0x40 or less pins it there, stops its movement, starts
   animation 3 and, unless that switched it to action 5, sets action 2 if its x is outside 0xB0 to 0x150
   and action 3 inside it. */
void reset_explosion_object_state(uint32_t *p_frame_param_one, uint32_t *p_frame_param_two, uint32_t *p_frame_param_three, uint32_t *p_frame_param_four, uint32_t *p_frame_param_five, uint32_t *p_frame_param_six, uint32_t *p_frame_param_seven, uint32_t *p_object, uint32_t *p_frame_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	trigger_object_explosion(*p_object);
	if (OBJECT(*p_object)->y_speed <= -0x800)
		OBJECT(*p_object)->y_acceleration = 0;
	if (OBJECT(*p_object)->y > 0x40u)
		return;
	OBJECT(*p_object)->x_acceleration = 0;
	OBJECT(*p_object)->x_speed = 0;
	OBJECT(*p_object)->y_acceleration = 0;
	OBJECT(*p_object)->y_speed = 0;
	OBJECT(*p_object)->y = 0x40u;
	OBJECT(*p_object)->animation = 3u;
	OBJECT(*p_object)->animation_flags = 0u;
	if ((int8_t)OBJECT(*p_object)->state < 0)
	{
		apply_object_frame(p_frame_param_one, p_frame_param_two, p_frame_param_three, p_frame_param_four, p_frame_param_five, p_frame_param_six, p_frame_param_seven, p_object, &ignored, &ignored_2, p_frame_data, &ignored_3);
		OBJECT(*p_object)->animation = 0xCu;
		OBJECT(*p_object)->animation_flags = 0u;
	}
	if (OBJECT(*p_object)->x < 0xB0u || OBJECT(*p_object)->x >= 0x150u)
	{
		left_caller = 0u;
		left_caller = start_explosion_action_if_flagged(*p_object, left_caller);
		if (left_caller != 0u)
		{
			return;
		}
		OBJECT(*p_object)->action = 2u;
		OBJECT(*p_object)->wait = 0u;
		OBJECT(*p_object)->step = 0u;
		return;
	}
	left_caller = 0u;
	left_caller = start_explosion_action_if_flagged(*p_object, left_caller);
	if (left_caller != 0u)
	{
		return;
	}
	OBJECT(*p_object)->action = 3u;
	OBJECT(*p_object)->wait = 0u;
	OBJECT(*p_object)->step = 0u;
}

/* Steps the explosion object through its state machine, dispatching to the handler for each explosion
   phase. */
uint32_t step_explosion_state(uint32_t return_value, uint32_t object)
{
	switch (OBJECT(object)->step)
	{
	case 0:
		start_animation_eight_with_long_wait(object);
		return return_value;
	case 1:
		return update_object_phase_and_advance(return_value, object);
	case 2:
		start_explosion(object);
		return return_value;
	case 3:
		check_explosion_bounds(object);
		return return_value;
	case 4:
		empty_explosion_state();
		return return_value;
	}
	unreachable();
}

/* Advances the object's step, sets its wait to 0xC8 and starts animation 8. */
void start_animation_eight_with_long_wait(uint32_t object)
{
	OBJECT(object)->step++;
	OBJECT(object)->wait = 0xC8u;
	OBJECT(object)->animation = 8u;
	OBJECT(object)->animation_flags = 0u;
}

/* Counts the object's wait down; when it expires sets the sprite write position to its maximum, advances
   its step and starts animation 9. */
uint32_t update_object_phase_and_advance(uint32_t return_value, uint32_t object)
{
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
	{
		return_value = return_minus_one_in_ground_distance();
		OBJECT(object)->step++;
		OBJECT(object)->animation = 9u;
		OBJECT(object)->animation_flags = 0u;
	}
	return return_value;
}

/* Dispatches the enemy's per-frame step by its state byte to the spawner, pursuit, walk, run, animation
   direction, fall, walk state, or boss wave state handler. */
void dispatch_enemy_step_state(uint32_t enemy, uint32_t *p_spawn_flag, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data, uint32_t *p_tile_pointer)
{
	switch (OBJECT(enemy)->action)
	{
	case 0:
		run_spawner_state_machine(enemy, p_spawn_flag, p_speed_x, p_speed_y, p_speed_z, p_wave_data, p_tile_pointer);
		return;
	case 1:
		enemy_pursuit_handler(enemy, p_spawn_flag, p_speed_x, p_speed_y, p_speed_z, p_wave_data, p_tile_pointer);
		return;
	case 2:
		step_walk_state(enemy);
		return;
	case 3:
		step_run_state(enemy);
		return;
	case 4:
		step_object_animation_direction_2(enemy);
		return;
	case 5:
		step_object_animation_direction_3(enemy);
		return;
	case 6:
		run_enemy_leap_state_handler(enemy, p_speed_x, p_speed_y, p_speed_z, p_wave_data, p_tile_pointer);
		return;
	case 7:
		run_enemy_hop_state_handler(enemy, p_speed_x, p_speed_y, p_speed_z, p_wave_data, p_tile_pointer);
		return;
	case 8:
		run_boss_wave_state_handler(enemy, p_spawn_flag, p_speed_x, p_speed_y, p_speed_z, p_wave_data, p_tile_pointer);
		return;
	}
}

/* Runs the spawner's state machine, dispatching to the appropriate countdown, wave advance, or phase
   handler based on its current state byte. */
void run_spawner_state_machine(uint32_t spawner, uint32_t *p_spawn_result, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	switch (OBJECT(spawner)->step)
	{
	case 0:
		start_frame_countdown(spawner);
		return;
	case 1:
		tick_frame_countdown(spawner);
		return;
	case 2:
		*p_speed_y = update_object_phase_and_set_state(*p_speed_y, spawner);
		return;
	case 3:
		advance_boss_wave_spawner(spawner, p_spawn_result, p_speed_flag, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		return;
	case 4:
		tick_frame_countdown_type2(spawner);
		return;
	case 5:
		start_single_frame_countdown(spawner);
		return;
	case 6:
		tick_single_frame_countdown(spawner);
		return;
	}
}

/* Sets the object's wait to 0x80 and advances its step. */
void start_frame_countdown(uint32_t object)
{
	OBJECT(object)->wait = 0x80u;
	OBJECT(object)->step++;
}

/* Counts the object's wait down; when it expires advances its step, clears animation_flags bit 2 on the
   sprite slot 8 slots on and reloads the wait with 0x56. */
void tick_frame_countdown(uint32_t object)
{
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(object)->step++;
		OBJECT(object + 0x400u)->animation_flags &= ~4u;
		OBJECT(object)->wait = 0x56u;
	}
}

/* Counts the object's wait down; when it expires advances its step, starts animation 1 and sets the
   sprite write position to its maximum. */
uint32_t update_object_phase_and_set_state(uint32_t return_value, uint32_t object)
{
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->animation = 1u;
		OBJECT(object)->animation_flags = 0u;
		return_value = return_minus_one_in_ground_distance();
	}
	return return_value;
}

/* Once the animation_flags bit 2 of the sprite slot 6 slots on is set, advances the boss's step, clears
   boss_active, sets a wait of 0x20 and spawns a wave batch from the child script, storing the spawn
   result. */
void advance_boss_wave_spawner(uint32_t boss, uint32_t *p_result_flag, uint32_t *p_sub_state, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	if ((OBJECT(boss + 0x300u)->animation_flags & 4u) == 0u)
		return;
	OBJECT(boss)->step++;
	boss_active = 0u;
	OBJECT(boss)->wait = 0x20u;
	table_address = child_script_02237e_ADDRESS;
	initialise_wave_batch(boss, table_address, &ignored, p_sub_state, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data);
	*p_result_flag = probe_x_0_7 & 0xFFu;
}

/* Counts the object's wait down; when it expires advances its step and starts animation 2. */
void tick_frame_countdown_type2(uint32_t object)
{
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->animation = 2u;
		OBJECT(object)->animation_flags = 0u;
	}
}

/* Sets the object's wait to 1 and advances its step. */
void start_single_frame_countdown(uint32_t object)
{
	OBJECT(object)->wait = 1u;
	OBJECT(object)->step++;
}

/* Counts the object's wait down; when it expires sets the object to action 1 step 0 with a countdown
   byte of 0x40. */
void tick_single_frame_countdown(uint32_t object)
{
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(object)->action = 1u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->countdown_byte = 0x40u;
	}
}

/* Checks the enemy's state byte and then sets its pursuit state toward the nearest target. */
void enemy_pursuit_handler(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_x_offset, uint32_t *p_y_position, uint32_t *p_y_offset, uint32_t *p_facing_direction, uint32_t *p_sprite_end)
{
	switch (OBJECT(enemy)->step)
	{
	case 0:
		break;
	}
	set_enemy_pursuit_state(enemy, p_x_position, p_x_offset, p_y_position, p_y_offset, p_facing_direction, p_sprite_end);
}

/* Looks for the nearest target in front of the enemy; if one is in range it turns toward it and switches
   to action 4 (walk pose) or 5 (run pose) by vertical distance, otherwise after its countdown it picks
   walk, run, or sideways leap/hop (actions 2, 3, 6, 7) from the distance, the target's side and the
   screen limits. */
void set_enemy_pursuit_state(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_x_offset, uint32_t *p_y_position, uint32_t *p_y_offset, uint32_t *p_facing_direction, uint32_t *p_sprite_end)
{
	uint32_t ignored_2 = 0, at_screen_edge = 0, extend = 0;
	uint32_t ignored = 0, object = 0, object_2 = 0, target_is_left = 0, vertical_distance = 0, x_offset = 0, y_position = 0;
	uint8_t countdown_byte = 0;

	find_nearest_sprite_target(enemy, &y_position, &x_offset, p_x_offset, p_y_offset, p_facing_direction, &vertical_distance, p_sprite_end);
	probe_y_0_15 = y_position;
	second_probe_x_0_15 = x_offset;
	if ((int16_t)(uint16_t)(OBJECT(enemy)->link >> 16u) >= 0)
	{
		*p_facing_direction = (*p_facing_direction & ~0xFFu) | (uint8_t)(OBJECT(enemy)->link >> 8u);
		*p_facing_direction = (*p_facing_direction & ~0xFFu) | ((uint8_t)*p_facing_direction >> 7);
		*p_facing_direction = *p_facing_direction ^ 1u;
		fetch_x_offset_0_7 = *p_facing_direction;
		vertical_distance = (uint16_t)(OBJECT(enemy)->y + 0xBu - (uint16_t)(OBJECT(enemy + 0x80u)->link >> 16u));
		if (vertical_distance > 0x10u)
		{
			if (OBJECT(enemy)->timer == 0u || (uint8_t)*p_facing_direction != OBJECT(enemy)->mirrored)
			{
				OBJECT(enemy)->mirrored = *p_facing_direction;
				OBJECT(enemy)->action = 5u;
				OBJECT(enemy)->step = 0u;
				return;
			}
		}
		else if (OBJECT(enemy)->timer != 0u || (uint8_t)*p_facing_direction != OBJECT(enemy)->mirrored)
		{
			OBJECT(enemy)->mirrored = *p_facing_direction;
			OBJECT(enemy)->action = 4u;
			OBJECT(enemy)->step = 0u;
			return;
		}
	}
	if (OBJECT(enemy)->countdown_byte != 0u)
	{
		countdown_byte = OBJECT(enemy)->countdown_byte;
		OBJECT(enemy)->countdown_byte = countdown_byte - 1u;
		if (countdown_byte != 1u)
		{
			return;
		}
	}
	update_nearest_player(enemy, p_x_position, p_x_offset, p_y_position, p_y_offset, p_facing_direction, &vertical_distance, &object);
	if (OBJECT(object)->mode == 0u)
	{
		return;
	}
	get_nearest_player_object(object, &ignored, &object_2, &ignored_2);
	if ((uint16_t)probe_y_0_15 < 0x60u)
	{
		fetch_x_offset_16_31 = 0u;
		extend = OBJECT(object_2)->x < OBJECT(enemy)->x;
		*p_facing_direction = m68k_shift(M68K_ROXL, 0u, 1u, extend, 8);
		fetch_x_offset_0_7 = *p_facing_direction;
		extend = OBJECT(object_2)->y < OBJECT(enemy)->y;
		*p_y_offset = m68k_shift(M68K_ROXL, 0u, 1u, extend, 8);
		ground_distance_0_7 = *p_y_offset;
		if (OBJECT(enemy)->timer != 0u)
		{
			if (*p_y_offset == 0u)
			{
				if ((uint16_t)second_probe_x_0_15 < 0x22u)
				{
					OBJECT(enemy)->mirrored = *p_facing_direction;
					OBJECT(enemy)->action = 2u;
					OBJECT(enemy)->step = 0u;
					return;
				}
				*p_facing_direction = fetch_x_offset_0_7;
				at_screen_edge = check_object_screen_limit(*p_facing_direction, enemy);
				if (at_screen_edge)
				{
					OBJECT(enemy)->mirrored = *p_facing_direction;
					OBJECT(enemy)->action = 2u;
					OBJECT(enemy)->step = 0u;
					return;
				}
				OBJECT(enemy)->mirrored = *p_facing_direction;
				OBJECT(enemy)->action = 6u;
				OBJECT(enemy)->step = 0u;
				OBJECT(enemy)->countdown_byte = 4u;
				return;
			}
			if ((uint16_t)second_probe_x_0_15 < 0x32u && ((uint16_t)probe_y_0_15 < 0x20u || (uint16_t)probe_y_0_15 >= 0x30u))
			{
				OBJECT(enemy)->mirrored = *p_facing_direction;
				OBJECT(enemy)->action = 3u;
				OBJECT(enemy)->step = 0u;
				return;
			}
			*p_facing_direction = fetch_x_offset_0_7;
			at_screen_edge = check_object_screen_limit(*p_facing_direction, enemy);
			if (at_screen_edge)
			{
				OBJECT(enemy)->mirrored = *p_facing_direction;
				OBJECT(enemy)->action = 3u;
				OBJECT(enemy)->step = 0u;
				return;
			}
			OBJECT(enemy)->mirrored = *p_facing_direction;
			OBJECT(enemy)->action = 7u;
			OBJECT(enemy)->step = 0u;
			OBJECT(enemy)->countdown_byte = 4u;
			return;
		}
		if ((uint16_t)second_probe_x_0_15 < 0x22u)
		{
			OBJECT(enemy)->mirrored = *p_facing_direction;
			OBJECT(enemy)->action = 2u;
			OBJECT(enemy)->step = 0u;
			return;
		}
		if (*p_y_offset == 0u)
		{
			*p_facing_direction = fetch_x_offset_0_7;
			at_screen_edge = check_object_screen_limit(*p_facing_direction, enemy);
			if (at_screen_edge)
			{
				OBJECT(enemy)->mirrored = *p_facing_direction;
				OBJECT(enemy)->action = 2u;
				OBJECT(enemy)->step = 0u;
				return;
			}
			OBJECT(enemy)->mirrored = *p_facing_direction;
			OBJECT(enemy)->action = 6u;
			OBJECT(enemy)->step = 0u;
			OBJECT(enemy)->countdown_byte = 4u;
			return;
		}
		if ((uint16_t)second_probe_x_0_15 < 0x32u)
		{
			OBJECT(enemy)->mirrored = *p_facing_direction;
			OBJECT(enemy)->action = 3u;
			OBJECT(enemy)->step = 0u;
			return;
		}
		*p_facing_direction = fetch_x_offset_0_7;
		at_screen_edge = check_object_screen_limit(*p_facing_direction, enemy);
		if (at_screen_edge)
		{
			OBJECT(enemy)->mirrored = *p_facing_direction;
			OBJECT(enemy)->action = 3u;
			OBJECT(enemy)->step = 0u;
			return;
		}
		OBJECT(enemy)->mirrored = *p_facing_direction;
		OBJECT(enemy)->action = 7u;
		OBJECT(enemy)->step = 0u;
		OBJECT(enemy)->countdown_byte = 4u;
		return;
	}
	fetch_x_offset_16_31 = 0u;
	extend = OBJECT(object_2)->x < OBJECT(enemy)->x;
	target_is_left = m68k_shift(M68K_ROXL, 0u, 1u, extend, 8);
	fetch_x_offset_0_7 = target_is_left;
	if (OBJECT(object_2)->y < OBJECT(enemy)->y)
	{
		*p_facing_direction = fetch_x_offset_0_7;
		at_screen_edge = check_object_screen_limit(*p_facing_direction, enemy);
		if (at_screen_edge)
		{
			OBJECT(enemy)->mirrored = *p_facing_direction;
			OBJECT(enemy)->action = 3u;
			OBJECT(enemy)->step = 0u;
			return;
		}
		OBJECT(enemy)->mirrored = *p_facing_direction;
		OBJECT(enemy)->action = 7u;
		OBJECT(enemy)->step = 0u;
		OBJECT(enemy)->countdown_byte = 4u;
		return;
	}
	*p_facing_direction = fetch_x_offset_0_7;
	at_screen_edge = check_object_screen_limit(*p_facing_direction, enemy);
	if (at_screen_edge)
	{
		OBJECT(enemy)->mirrored = *p_facing_direction;
		OBJECT(enemy)->action = 2u;
		OBJECT(enemy)->step = 0u;
		return;
	}
	OBJECT(enemy)->mirrored = *p_facing_direction;
	OBJECT(enemy)->action = 6u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->countdown_byte = 4u;
}

/* Scans the 32 objects after the players' area for the nearest one with combat bit 0x80 set inside a box
   in front of the enemy (sized by its box_width and box_height and offset by tables indexed by the
   enemy's timer), and stores its distance, angle and y in the enemy's link fields. */
void find_nearest_sprite_target(uint32_t object, uint32_t *p_y_position, uint32_t *p_x_offset, uint32_t *p_y_offset, uint32_t *p_vertical_range, uint32_t *p_horizontal_range, uint32_t *p_vertical_distance, uint32_t *p_sprite_end)
{
	uint16_t vertical_range = (uint16_t)*p_vertical_range;
	uint16_t horizontal_range = (uint16_t)*p_horizontal_range;
	uint16_t link = 0, x = 0, x_offset = 0, y_offset = 0, y_position = 0;
	uint16_t x_2 = 0, y = 0;

	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFu) | 0xFFFF0000u;
	*p_vertical_distance = OBJECT(object)->timer;
	*p_vertical_distance = (uint16_t)(*p_vertical_distance << 3);
	x = (uint16_t)(OBJECT(object)->x + target_search_window_x[*p_vertical_distance / 2u]);
	y_position = (uint16_t)(OBJECT(object)->y + target_search_window_offsets[*p_vertical_distance / 2u]);
	x_offset = TABLE16(target_search_window_offsets, 0x2u + *p_vertical_distance);
	y_offset = TABLE16(target_search_window_offsets, 0x4u + *p_vertical_distance);
	*p_sprite_end = SPRITE_RAM + 0x2880u;
	do
	{
		if ((OBJECT(*p_sprite_end)->combat & 0x80u) != 0u)
		{
			horizontal_range = (uint16_t)(OBJECT(*p_sprite_end)->box_width + x_offset);
			fetch_x_offset_0_7 = horizontal_range;
			x_2 = OBJECT(*p_sprite_end)->x;
			link = (uint16_t)(x_2 - x);
			probe_tile_kind_0_15 = link;
			if (x_2 < x)
			{
				link = (uint16_t)(0u - link);
				probe_tile_kind_0_15 = link;
			}
			if (link <= horizontal_range)
			{
				*p_vertical_distance = OBJECT(*p_sprite_end)->box_height;
				*p_vertical_distance = (uint16_t)(*p_vertical_distance + y_offset);
				y = OBJECT(*p_sprite_end)->y;
				vertical_range = (uint16_t)(y - y_position);
				ground_distance_0_7 = vertical_range;
				if (y < y_position)
				{
					vertical_range = (uint16_t)(0u - vertical_range);
					ground_distance_0_7 = vertical_range;
				}
				if (vertical_range <= *p_vertical_distance && link <= (uint16_t)(OBJECT(object)->link >> 16u))
				{
					OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFu) | ((link & 0xFFFFu) << 16u);
					OBJECT(object)->link = (OBJECT(object)->link & 0xFFFF00FFu) | ((OBJECT(*p_sprite_end)->angle & 0xFFu) << 8u);
					OBJECT(object + 0x80u)->link = (OBJECT(object + 0x80u)->link & 0xFFFFu) | ((OBJECT(*p_sprite_end)->y & 0xFFFFu) << 16u);
				}
			}
		}
		*p_sprite_end += 0x80u;
	} while (*p_sprite_end != SPRITE_RAM + 0x3880u);
	probe_x_8_15 = x;
	probe_tile_number_8_15 = y_offset;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | y_position;
	*p_x_offset = (*p_x_offset & 0xFFFF0000u) | x_offset;
	*p_y_offset = (*p_y_offset & 0xFFFF0000u) | y_offset;
	*p_vertical_range = (*p_vertical_range & 0xFFFF0000u) | vertical_range;
	*p_horizontal_range = (*p_horizontal_range & 0xFFFF0000u) | horizontal_range;
}

/* Returns whether the object's horizontal position has reached the screen boundary for its direction. */
uint32_t check_object_screen_limit(uint8_t direction, uint32_t object)
{
	if (direction != 0u)
	{
		if (!X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_LEFT(-0x20)))
			return 0u;
		return 1u;
	}
	if (!X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_RIGHT(-0x20)))
		return 1u;
	return 0u;
}

/* Steps the object's walk state machine through its phases, starting or advancing the walk animation. */
void step_walk_state(uint32_t object)
{
	switch (OBJECT(object)->step)
	{
	case 0:
		set_walk_state_from_dispatch(object);
		return;
	case 1:
		update_object_phase_and_clear_walk(object);
		return;
	case 2:
		advance_object_walk_timer(object);
		return;
	case 3:
		update_object_walk_frame(object);
		return;
	}
}

/* Starts the walk: selects animation 2 with cleared animation flags, advances the step, arms the wait
   counter to 1 and marks the enemy as walking (timer 0). */
void set_walk_state_from_dispatch(uint32_t object)
{
	OBJECT(object)->animation = 2u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	OBJECT(object)->timer = 0u;
	OBJECT(object)->wait = 1u;
}

/* Decrements the object's phase timer and, when it reaches zero, clears the walk flags and advances the
   object's step counter. */
void update_object_phase_and_clear_walk(uint32_t object)
{
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(object)->step++;
		clear_object_walk_flags(object);
	}
}

/* Clears bit 2 of the animation flags of the object and of the 10 objects that follow it. */
void clear_object_walk_flags(uint32_t object)
{
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	OBJECT(object + 0x180u)->animation_flags &= ~4u;
	OBJECT(object + 0x200u)->animation_flags &= ~4u;
	OBJECT(object + 0x280u)->animation_flags &= ~4u;
	OBJECT(object + 0x300u)->animation_flags &= ~4u;
	OBJECT(object + 0x380u)->animation_flags &= ~4u;
	OBJECT(object + 0x400u)->animation_flags &= ~4u;
	OBJECT(object + 0x480u)->animation_flags &= ~4u;
	OBJECT(object + 0x500u)->animation_flags &= ~4u;
}

/* Waits until the next object's animation flags have bit 2 set, then advances the step and re-arms the
   wait counter to 1. */
void advance_object_walk_timer(uint32_t object)
{
	if ((OBJECT(object + 0x80u)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->wait = 1u;
	}
}

/* Counts down the wait counter; when it expires, returns the enemy to action 1 with step 0 and loads its
   countdown_byte from a table indexed by difficulty_rank. */
void update_object_walk_frame(uint32_t object)
{
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(object)->action = 1u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->countdown_byte = walk_countdown_by_difficulty[difficulty_rank];
	}
}

/* Steps the object's run state machine through its phases, starting or advancing the run animation. */
void step_run_state(uint32_t object)
{
	switch (OBJECT(object)->step)
	{
	case 1:
		update_object_phase_and_clear_walk(object);
		return;
	case 2:
		advance_object_walk_timer(object);
		return;
	case 3:
		update_object_walk_frame(object);
		return;
	case 0:
		start_object_run_state(object);
		return;
	}
}

/* Starts the run: selects animation 3 with cleared animation flags, advances the step, arms the wait
   counter to 1 and marks the enemy as running (timer 1). */
void start_object_run_state(uint32_t object)
{
	OBJECT(object)->animation = 3u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	OBJECT(object)->wait = 1u;
	OBJECT(object)->timer = 1u;
}

/* Handles action 4: at step 0 starts animation 2 (walk pose, timer 0), at step 1 waits for its counter
   and sends the enemy back to action 1. */
void step_object_animation_direction_2(uint32_t object)
{
	switch (OBJECT(object)->step)
	{
	case 0:
		set_directional_animation(object);
		return;
	case 1:
		step_directional_animation(object);
		return;
	}
}

/* Starts animation 2 with cleared animation flags, advances the step, arms the wait counter to 1 and
   clears the run marker (timer 0). */
void set_directional_animation(uint32_t object)
{
	OBJECT(object)->animation = 2u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	OBJECT(object)->wait = 1u;
	OBJECT(object)->timer = 0u;
}

/* Counts down the wait counter and, when it expires, returns the enemy to action 1 with step 0. */
void step_directional_animation(uint32_t object)
{
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(object)->action = 1u;
		OBJECT(object)->step = 0u;
	}
}

/* Handles action 5: at step 0 starts animation 3 (run pose, timer 1), at step 1 waits for its counter
   and sends the enemy back to action 1. */
void step_object_animation_direction_3(uint32_t object)
{
	switch (OBJECT(object)->step)
	{
	case 1:
		step_directional_animation(object);
		return;
	case 0:
		set_directional_animation_3(object);
		return;
	}
}

/* Starts animation 3 with cleared animation flags, advances the step, arms the wait counter to 1 and
   marks the enemy as running (timer 1). */
void set_directional_animation_3(uint32_t object)
{
	OBJECT(object)->animation = 3u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	OBJECT(object)->wait = 1u;
	OBJECT(object)->timer = 1u;
}

/* Runs the enemy's leap (action 6) by step: starts the jump animation, launches the leap, steers it in
   flight, checks the landing, then ends the jump; the probe offsets are read from tables and flipped by
   the facing. */
void run_enemy_leap_state_handler(uint32_t enemy, uint32_t *p_y_position, uint32_t *p_tile_result, uint32_t *p_vertical_speed, uint32_t *p_y_result, uint32_t *p_target_slot)
{
	uint32_t y_position = *p_y_position;
	uint16_t facing_probe_offset = 0, forward_probe_x = 0, forward_y = 0;

	forward_probe_x = enemy_walk_fall_probe_x;
	probe_x_8_15 = forward_probe_x;
	probe_y_0_15 = enemy_walk_fall_probe_offsets[0];
	facing_probe_offset = enemy_walk_fall_probe_offsets[1];
	y_position = (y_position & ~0xFFFFu) | enemy_walk_fall_probe_offsets[2];
	probe_tile_number_8_15 = y_position;
	if (OBJECT(enemy)->mirrored != 0u)
		facing_probe_offset = (uint16_t)(0u - facing_probe_offset);
	switch (OBJECT(enemy)->step)
	{
	case 0:
		second_probe_x_0_15 = facing_probe_offset;
		set_directional_animation_4(enemy);
		break;
	case 1:
		y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		second_probe_x_0_15 = facing_probe_offset;
		launch_enemy_leap(facing_probe_offset, y_position, enemy, p_tile_result, p_vertical_speed, p_y_result, p_target_slot);
		break;
	case 2:
		y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		second_probe_x_0_15 = facing_probe_offset;
		enemy_vertical_speed_handler(facing_probe_offset, y_position, enemy, p_tile_result, p_vertical_speed, p_y_result, p_target_slot);
		break;
	case 3:
		forward_probe_x = (forward_probe_x & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		forward_y = probe_y_0_15;
		y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		second_probe_x_0_15 = facing_probe_offset;
		check_object_ahead_collisions(forward_probe_x, forward_y, facing_probe_offset, y_position, enemy, p_tile_result, p_vertical_speed, p_y_result, p_target_slot);
		break;
	case 4:
		second_probe_x_0_15 = facing_probe_offset;
		end_enemy_jump(enemy);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Starts animation 4 with cleared animation flags and advances the step. */
void set_directional_animation_4(uint32_t object)
{
	OBJECT(object)->step++;
	OBJECT(object)->animation = 4u;
	OBJECT(object)->animation_flags = 0u;
}

/* Once the sixth part's animation flag (bit 2) is set, launches the leap: advances the step, sets
   x_speed 0x200 toward its facing and gravity, and picks a higher y_speed (0x880) than usual (0x780)
   when a collision check ahead hits. */
void launch_enemy_leap(uint16_t x_position, uint32_t y_position, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t x_position_out = *p_x_position_out;
	uint32_t ground_found = 0, ignored = 0;
	uint16_t x_speed = 0;
	uint32_t y_position_2 = 0;

	if ((OBJECT(enemy + 0x300u)->animation_flags & 4u) != 0u)
	{
		OBJECT(enemy)->step++;
		clear_object_walk_flags(enemy);
		x_speed = 0x200u;
		if (OBJECT(enemy)->mirrored != 0u)
			x_speed = (uint16_t)(0u - x_speed);
		OBJECT(enemy)->x_speed = x_speed;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->y_acceleration = -0x50;
		x_position_out = x_position;
		fetch_x_offset_0_7 = x_position_out;
		y_position_2 = (uint16_t)(y_position + 0x48u);
		probe_tile_number_8_15 = y_position;
		check_sprite_collision(y_position, enemy, 0u, p_tile_line, p_y_distance, &x_position_out, &y_position_2, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_tile_line;
		if (ground_found)
		{
			OBJECT(enemy)->y_speed = 0x880;
			stop_object_at_screen_edge(enemy);
		}
		else
		{
			OBJECT(enemy)->y_speed = 0x780;
			stop_object_at_screen_edge(enemy);
		}
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Steers a jumping enemy in flight: zeroes its x_speed when a collision check ahead hits, otherwise
   moves it at 0x200 toward its facing, advances the step once it starts descending, and stops it at the
   screen edge. */
void enemy_vertical_speed_handler(uint16_t x_position, uint32_t y_position, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint16_t x_speed = 0;
	uint32_t x_position_out = 0, y_position_2 = 0;

	x_position_out = x_position;
	fetch_x_offset_0_7 = x_position_out;
	y_position_2 = (uint16_t)y_position;
	probe_tile_number_8_15 = y_position;
	check_sprite_collision(y_position, enemy, 0u, p_tile_line, p_y_distance, &x_position_out, &y_position_2, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_line;
	if (ground_found == 0u)
	{
		x_speed = 0x200u;
		if (OBJECT(enemy)->mirrored != 0u)
			x_speed = (uint16_t)(0u - x_speed);
		OBJECT(enemy)->x_speed = x_speed;
	}
	else
		OBJECT(enemy)->x_speed = 0;
	if (OBJECT(enemy)->y_speed >= 0)
		stop_object_at_screen_edge(enemy);
	else
	{
		OBJECT(enemy)->step++;
		clear_object_walk_flags(enemy);
		stop_object_at_screen_edge(enemy);
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Zeroes the object's x_speed when it has reached the screen edge for its facing (x below 0x90 when
   mirrored, x at or above 0x170 when not). */
void stop_object_at_screen_edge(uint32_t object)
{
	if (OBJECT(object)->mirrored != 0u)
	{
		if (!X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_LEFT(-0x20)))
			return;
		OBJECT(object)->x_speed = 0;
		return;
	}
	if (!X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_RIGHT(-0x20)))
	{
		OBJECT(object)->x_speed = 0;
		return;
	}
}

/* Checks a jumping enemy for landing: limits its fall speed, zeroes its x_speed when it hits a wall, and
   on reaching the ground snaps y to it, zeroes its speeds and accelerations, advances the step and
   clears the walk flags. */
void check_object_ahead_collisions(uint16_t forward_x, uint16_t forward_y, uint16_t upper_y, uint32_t base_y, uint32_t object, uint32_t *p_tile_number, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint32_t ignored = 0, wall_probe_x_offset = 0, y_position = 0, y_position_2 = 0;
	uint16_t stack = 0;

	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	wall_probe_x_offset = upper_y;
	fetch_x_offset_0_7 = wall_probe_x_offset;
	y_position_2 = (uint16_t)base_y;
	check_sprite_collision(base_y, object, 0u, p_tile_number, p_y_distance, &wall_probe_x_offset, &y_position_2, &ignored, &ground_found, &ignored_2);
	if (ground_found)
		OBJECT(object)->x_speed = 0;
	y_position = forward_x;
	fetch_x_offset_0_7 = y_position;
	y_position_2 = forward_y;
	probe_tile_number_8_15 = base_y;
	check_sprite_collision(base_y, object, 0u, p_tile_number, p_y_distance, &y_position, &y_position_2, p_target_slot, &ground_found, &ignored_2);
	probe_tile_kind_0_15 = *p_tile_number;
	if (ground_found == 0u)
		stop_object_at_screen_edge(object);
	else if ((uint8_t)probe_tile_kind_0_15 != 3u)
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_y_distance;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->step++;
		clear_object_walk_flags(object);
		stop_object_at_screen_edge(object);
	}
	else
	{
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		stack = *p_y_distance;
		y_position = forward_x;
		fetch_x_offset_0_7 = y_position;
		y_position_2 = (uint16_t)(forward_y - 8u);
		probe_tile_number_8_15 = base_y;
		check_sprite_collision(base_y, object, 0u, p_tile_number, p_y_distance, &y_position, &y_position_2, p_target_slot, &ground_found, &ignored_2);
		probe_tile_kind_0_15 = *p_tile_number;
		if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
		{
			*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
			ground_distance_0_7 = *p_y_distance;
			*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_y_distance;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			OBJECT(object)->step++;
			clear_object_walk_flags(object);
			stop_object_at_screen_edge(object);
		}
		else
		{
			*p_y_distance = (*p_y_distance & ~0xFFFFu) | stack;
			ground_distance_0_7 = *p_y_distance;
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Once the sixth part's animation flag (bit 2) is set, returns the enemy to action 4 with step 0 and
   loads its countdown_byte from a table indexed by difficulty_rank and player_count. */
void end_enemy_jump(uint32_t object)
{
	if ((OBJECT(object + 0x300u)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->action = 4u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->countdown_byte = mem_read8(dynamite_hit_countdown_tables[difficulty_rank] + player_count);
	}
}

/* Runs the enemy's low hop (action 7) by step: starts the jump animation, launches the hop, steers it in
   flight, checks the landing, then ends the jump; the probe offsets are read from tables and flipped by
   the facing. */
void run_enemy_hop_state_handler(uint32_t enemy, uint32_t *p_y_position, uint32_t *p_tile_result, uint32_t *p_vertical_speed, uint32_t *p_y_result, uint32_t *p_target_slot)
{
	uint32_t y_position = *p_y_position;
	uint16_t facing_probe_offset = 0, forward_probe_x = 0, forward_y = 0;

	forward_probe_x = enemy_walk_fall_probe_x;
	probe_x_8_15 = forward_probe_x;
	probe_y_0_15 = enemy_walk_fall_probe_offsets[0];
	facing_probe_offset = enemy_walk_fall_probe_offsets[1];
	y_position = (y_position & ~0xFFFFu) | enemy_walk_fall_probe_offsets[2];
	probe_tile_number_8_15 = y_position;
	if (OBJECT(enemy)->mirrored != 0u)
		facing_probe_offset = (uint16_t)(0u - facing_probe_offset);
	switch (OBJECT(enemy)->step)
	{
	case 0:
		second_probe_x_0_15 = facing_probe_offset;
		set_directional_animation_4(enemy);
		break;
	case 2:
		y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		second_probe_x_0_15 = facing_probe_offset;
		enemy_vertical_speed_handler(facing_probe_offset, y_position, enemy, p_tile_result, p_vertical_speed, p_y_result, p_target_slot);
		break;
	case 3:
		forward_probe_x = (forward_probe_x & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		forward_y = probe_y_0_15;
		y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		second_probe_x_0_15 = facing_probe_offset;
		check_object_ahead_collisions(forward_probe_x, forward_y, facing_probe_offset, y_position, enemy, p_tile_result, p_vertical_speed, p_y_result, p_target_slot);
		break;
	case 4:
		second_probe_x_0_15 = facing_probe_offset;
		end_enemy_jump(enemy);
		break;
	case 1:
		second_probe_x_0_15 = facing_probe_offset;
		launch_enemy_hop(enemy);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Once the sixth part's animation flag (bit 2) is set, launches the hop: advances the step, sets x_speed
   0x200 toward its facing, y_speed 0x500 and gravity -0x50, and stops it at the screen edge. */
void launch_enemy_hop(uint32_t object)
{
	uint16_t x_speed = 0;

	if ((OBJECT(object + 0x300u)->animation_flags & 4u) == 0u)
		return;
	OBJECT(object)->step++;
	clear_object_walk_flags(object);
	x_speed = 0x200u;
	if (OBJECT(object)->mirrored != 0u)
		x_speed = (uint16_t)(0u - x_speed);
	OBJECT(object)->x_speed = x_speed;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x50;
	OBJECT(object)->y_speed = 0x500;
	stop_object_at_screen_edge(object);
}

/* Runs the boss's state handler, dispatching across wave spawning, below-collision, ground landing,
   sprite layer, walk speed, fall, and position clamping based on the state byte. */
void run_boss_wave_state_handler(uint32_t boss, uint32_t *p_spawn_flag, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;
	uint16_t sprite_x_offset = 0, y_position_2 = 0;

	*p_spawn_flag = (*p_spawn_flag & ~0xFFFFu) | boss_wave_probe_x;
	probe_x_8_15 = *p_spawn_flag;
	probe_y_0_15 = boss_wave_probe_offsets[0];
	sprite_x_offset = boss_wave_probe_offsets[1];
	y_position = (y_position & ~0xFFFFu) | boss_wave_probe_offsets[2];
	probe_tile_number_8_15 = y_position;
	if (OBJECT(boss)->mirrored != 0u)
		sprite_x_offset = (uint16_t)(0u - sprite_x_offset);
	switch (OBJECT(boss)->step)
	{
	case 0:
		second_probe_x_0_15 = sprite_x_offset;
		spawn_boss_wave_set(boss, p_spawn_flag, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 1:
		y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		second_probe_x_0_15 = sprite_x_offset;
		check_object_below_collision(sprite_x_offset, y_position, boss, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 2:
		*p_spawn_flag = (*p_spawn_flag & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position_2 = probe_y_0_15;
		y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		second_probe_x_0_15 = sprite_x_offset;
		check_object_ground_landing(*p_spawn_flag, y_position_2, sprite_x_offset, y_position, boss, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 3:
		second_probe_x_0_15 = sprite_x_offset;
		*p_speed_y = pick_target_player_and_turn(*p_speed_y, boss);
		break;
	case 4:
		second_probe_x_0_15 = sprite_x_offset;
		continue_boss_wave_spawning(boss, p_spawn_flag, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 5:
		second_probe_x_0_15 = sprite_x_offset;
		set_draw_order_all_parts(boss);
		break;
	case 6:
		second_probe_x_0_15 = sprite_x_offset;
		bounce_boss_off_ground(boss);
		break;
	case 7:
		second_probe_x_0_15 = sprite_x_offset;
		settle_object_on_ground(boss);
		break;
	case 8:
		second_probe_x_0_15 = sprite_x_offset;
		retire_object_at_left_edge(boss);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Starts the sequence: advances the step, selects animation 5, sets the facing from its hit byte,
   launches the object upward (y_speed 0x300), starts a child script batch with initialise_wave_batch,
   plays two sounds and stops it at the screen edge. */
void spawn_boss_wave_set(uint32_t boss, uint32_t *p_result_flag, uint32_t *p_sub_state, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint8_t sound_byte = 0;
	uint32_t batch_script_address = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	OBJECT(boss)->step++;
	OBJECT(boss)->animation = 5u;
	OBJECT(boss)->animation_flags = 0u;
	*p_speed_z = (*p_speed_z & ~0xFFu) | OBJECT(boss)->hit;
	*p_speed_z = (*p_speed_z & ~0xFFu) | m68k_shift(M68K_ROL, (uint8_t)*p_speed_z, 1u, 0u, 8);
	*p_speed_z = *p_speed_z & ~0xFEu;
	*p_speed_z = *p_speed_z ^ 1u;
	fetch_x_offset_0_7 = *p_speed_z;
	OBJECT(boss)->mirrored = *p_speed_z;
	OBJECT(boss)->x_speed = 0;
	OBJECT(boss)->x_acceleration = 0;
	OBJECT(boss)->y_acceleration = -0x40;
	OBJECT(boss)->y_speed = 0x300;
	batch_script_address = child_script_022acc_ADDRESS;
	initialise_wave_batch(boss, batch_script_address, &ignored, p_sub_state, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data);
	*p_result_flag = probe_x_0_7 & 0xFFu;
	sound_byte = 9u;
	queue_or_play_sound(sound_byte, batch_script_address);
	sound_byte = 0xFEu;
	queue_or_play_sound(sound_byte, batch_script_address);
	stop_object_at_screen_edge(boss);
}

/* Checks the sprite collision at the object's horizontal probe offset: zeroes x_speed when it hits,
   otherwise moves it at 0x100 against its facing; advances the step once its y_speed turns negative and
   stops it at the screen edge. */
void check_object_below_collision(uint16_t below_y, uint32_t base_y, uint32_t object, uint32_t *p_tile_number, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint16_t x_speed = 0;
	uint32_t negated_probe_x = 0, y_position = 0;

	negated_probe_x = (uint16_t)(0u - below_y);
	fetch_x_offset_0_7 = negated_probe_x;
	y_position = (uint16_t)base_y;
	probe_tile_number_8_15 = base_y;
	check_sprite_collision(base_y, object, 0u, p_tile_number, p_y_distance, &negated_probe_x, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_number;
	if (ground_found)
	{
		OBJECT(object)->x_speed = 0;
		if (OBJECT(object)->y_speed < 0)
			OBJECT(object)->step++;
		stop_object_at_screen_edge(object);
		*p_y_position = (*p_y_position & 0xFFFF0000u) | (negated_probe_x & 0xFFFFu);
		return;
	}
	x_speed = 0x100u;
	if (OBJECT(object)->mirrored == 0u)
		x_speed = (uint16_t)(0u - x_speed);
	OBJECT(object)->x_speed = x_speed;
	if (OBJECT(object)->y_speed < 0)
		OBJECT(object)->step++;
	stop_object_at_screen_edge(object);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (negated_probe_x & 0xFFFFu);
}

/* Checks the object for landing: limits its fall speed, zeroes x_speed when it hits a wall, and on
   reaching the ground snaps y to it, zeroes its speeds and accelerations, advances the step and sets
   wait to 0x85. */
void check_object_ground_landing(uint16_t x_position, uint16_t y_position, uint16_t scan_offset, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_vertical_speed, uint32_t *p_y_result, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint32_t ignored = 0, wall_probe_x_offset = 0, y_position_2 = 0, y_result = 0;
	uint16_t stack = 0;

	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	wall_probe_x_offset = scan_offset;
	fetch_x_offset_0_7 = wall_probe_x_offset;
	y_position_2 = (uint16_t)tile_number;
	check_sprite_collision(tile_number, object, 0u, p_tile_result, p_vertical_speed, &wall_probe_x_offset, &y_position_2, &ignored, &ground_found, &ignored_2);
	if (ground_found)
		OBJECT(object)->x_speed = 0;
	y_result = x_position;
	fetch_x_offset_0_7 = y_result;
	y_position_2 = y_position;
	probe_tile_number_8_15 = tile_number;
	check_sprite_collision(tile_number, object, 0u, p_tile_result, p_vertical_speed, &y_result, &y_position_2, p_target_slot, &ground_found, &ignored_2);
	probe_tile_kind_0_15 = *p_tile_result;
	if (ground_found == 0u)
		stop_object_at_screen_edge(object);
	else if ((uint8_t)probe_tile_kind_0_15 != 3u)
	{
		*p_vertical_speed = (*p_vertical_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_vertical_speed;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->step++;
		clear_object_walk_flags(object);
		OBJECT(object)->wait = 0x85u;
		stop_object_at_screen_edge(object);
	}
	else
	{
		*p_vertical_speed = (*p_vertical_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		stack = *p_vertical_speed;
		y_result = x_position;
		fetch_x_offset_0_7 = y_result;
		y_position_2 = (uint16_t)(y_position - 8u);
		probe_tile_number_8_15 = tile_number;
		check_sprite_collision(tile_number, object, 0u, p_tile_result, p_vertical_speed, &y_result, &y_position_2, p_target_slot, &ground_found, &ignored_2);
		probe_tile_kind_0_15 = *p_tile_result;
		if (ground_found == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
		{
			*p_vertical_speed = (*p_vertical_speed & ~0xFFFFu) | stack;
			ground_distance_0_7 = *p_vertical_speed;
			*p_vertical_speed = (*p_vertical_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->y += *p_vertical_speed;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			OBJECT(object)->step++;
			clear_object_walk_flags(object);
			OBJECT(object)->wait = 0x85u;
			stop_object_at_screen_edge(object);
		}
		else
		{
			*p_vertical_speed = (*p_vertical_speed & ~0xFFFFu) | stack;
			ground_distance_0_7 = *p_vertical_speed;
		}
	}
	*p_y_result = (*p_y_result & 0xFFFF0000u) | (y_result & 0xFFFFu);
}

/* Counts down the wait counter; when it expires, starts animation 6, picks a target player (the
   highest-numbered one whose character is 3 and whose combat bit 0x80 is set, else player 0), stores it
   in mode and turns the object toward that player. */
uint32_t pick_target_player_and_turn(uint32_t sprite_write_position, uint32_t object)
{
	uint32_t no_player = 0;
	uint8_t selected_player_index = 0;
	uint32_t ignored = 0, object_2 = 0, object_3 = 0;
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait != 1u)
		return sprite_write_position;
	OBJECT(object)->animation = 6u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	sprite_write_position = return_minus_one_in_ground_distance();
	selected_player_index = 4u;
	if (PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(3))->character != 3u || (OBJECT(SPRITE_RAM + 0x2580u)->combat & 0x80u) == 0u)
	{
		selected_player_index = 3u;
		if (PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(2))->character != 3u || (OBJECT(SPRITE_RAM + 0x2280u)->combat & 0x80u) == 0u)
		{
			selected_player_index = 2u;
			if (PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(1))->character != 3u || (OBJECT(SPRITE_RAM + 0x1F80u)->combat & 0x80u) == 0u)
			{
				selected_player_index = 1u;
				if (PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(0))->character != 3u || (OBJECT(SPRITE_RAM + 0x1C80u)->combat & 0x80u) == 0u)
					selected_player_index = 0u;
			}
		}
	}
	OBJECT(object)->mode = selected_player_index;
	object_2 = object;
	get_nearest_player_object(object_2, &ignored, &object_3, &no_player);
	if (no_player == 0u)
	{
		OBJECT(object)->mirrored = 0u;
		if (OBJECT(object_3)->x < OBJECT(object)->x)
			OBJECT(object)->mirrored = 1u;
	}
	return sprite_write_position;
}

/* Continues the boss's wave spawning when the spawn flag is set, clearing walk flags, initialising the
   batch, and copying the boss's facing to the spawn target. */
void continue_boss_wave_spawning(uint32_t boss, uint32_t *p_result_flag, uint32_t *p_sub_state, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	if ((OBJECT(boss + 0x300u)->animation_flags & 4u) == 0u)
		return;
	clear_object_walk_flags(boss);
	OBJECT(boss)->step++;
	table_address = child_script_022c4c_ADDRESS;
	initialise_wave_batch(boss, table_address, &ignored, p_sub_state, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data);
	*p_result_flag = probe_x_0_7 & 0xFFu;
	if (*p_result_flag == 0u)
	{
		return;
	}
	OBJECT(script_arguments)->mode = OBJECT(boss)->mode;
	OBJECT(script_arguments)->angle = m68k_shift(M68K_ROR, OBJECT(boss)->mirrored, 1u, 0u, 8) + 0x40u;
}

/* Once the sixth part's animation flag (bit 2) is set, clears the walk flags, sets y_acceleration to
   -0x40, advances the step and sets draw_order 0x80 on the object and the 10 objects that follow. */
void set_draw_order_all_parts(uint32_t object)
{
	if ((OBJECT(object + 0x300u)->animation_flags & 4u) != 0u)
	{
		clear_object_walk_flags(object);
		OBJECT(object)->y_acceleration = -0x40;
		OBJECT(object)->step++;
		OBJECT(object)->draw_order = 0x80u;
		OBJECT(object + 0x80u)->draw_order = 0x80u;
		OBJECT(object + 0x100u)->draw_order = 0x80u;
		OBJECT(object + 0x180u)->draw_order = 0x80u;
		OBJECT(object + 0x200u)->draw_order = 0x80u;
		OBJECT(object + 0x280u)->draw_order = 0x80u;
		OBJECT(object + 0x300u)->draw_order = 0x80u;
		OBJECT(object + 0x380u)->draw_order = 0x80u;
		OBJECT(object + 0x400u)->draw_order = 0x80u;
		OBJECT(object + 0x480u)->draw_order = 0x80u;
		OBJECT(object + 0x500u)->draw_order = 0x80u;
	}
}

/* Limits the fall speed to -0x700; when y drops below 0x10 it sets flag 0x20, puts y at 0x10 with an
   upward bounce (y_speed 0x280, y_acceleration -0x40), advances the step, sets boss_phase_armed and
   plays sound 0x4E. */
void bounce_boss_off_ground(uint32_t enemy)
{
	uint8_t sound_byte = 0;

	if (OBJECT(enemy)->y_speed < -0x700)
	{
		OBJECT(enemy)->y_speed = -0x700;
		OBJECT(enemy)->y_acceleration = 0;
	}
	if ((int16_t)OBJECT(enemy)->y >= 0x10)
		return;
	OBJECT(enemy)->flags |= 0x20u;
	clear_object_walk_flags(enemy);
	OBJECT(enemy)->y = 0x10u;
	OBJECT(enemy)->y_speed = 0x280;
	OBJECT(enemy)->y_acceleration = -0x40;
	OBJECT(enemy)->step++;
	boss_phase_armed = 1u;
	sound_byte = 0x4Eu;
	queue_or_play_sound(sound_byte, 0u);
}

/* Limits the fall speed to -0x700; when y drops below 0x10 it clears the walk flags, rests the object at
   y 0x10 with zero y_speed and y_acceleration and advances the step. */
void settle_object_on_ground(uint32_t object)
{
	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if ((int16_t)OBJECT(object)->y < 0x10)
	{
		clear_object_walk_flags(object);
		OBJECT(object)->y = 0x10u;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->step++;
	}
}

/* When the object's x falls below 0x48, advances scene_step and clears its flags and contact_mask. */
void retire_object_at_left_edge(uint32_t object)
{
	if ((int16_t)OBJECT(object)->x < PAST_LEFT(0x28))
	{
		scene_step++;
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
	}
}

/* Picks a random sprite frame variant, loads the sprite data from a ROM table, sets the animation
   direction on the enemy and all its group members, and advances the frame counter. */
uint32_t load_enemy_sprite_frame(uint32_t tile_data, uint32_t enemy)
{
	uint8_t aim_angle = 0;
	uint32_t action_time_byte = 0, sprite_data_base = 0;
	uint16_t sub_step_index = 0;

	action_time_byte = OBJECT(enemy)->action_time_byte;
	tile_data = IN_PAGE(tile_data, OBJECT(enemy)->sub_step);
	if ((tile_data & 0x1Fu) == 0u)
	{
		action_time_byte = generate_random_seed(action_time_byte);
		action_time_byte = action_time_byte & 3u;
		OBJECT(enemy)->action_time_byte = action_time_byte;
	}
	tile_data = IN_PAGE(tile_data, OBJECT(enemy)->sub_step);
	tile_data = LINKED(tile_data, tile_data & 0x1Fu);
	tile_data = LINKED(tile_data, (uint16_t)tile_data >> 3);
	tile_data = (tile_data & ~0xFFu) | mem_read8(enemy_aim_pattern_tables[action_time_byte & 0x3FFFu] + (uint16_t)tile_data);
	tile_data = LINKED(tile_data, (uint16_t)(tile_data << 2));
	sprite_data_base = enemy_sprite_frame_pointers[(uint16_t)tile_data / 4u];
	tile_data = IN_PAGE(tile_data, OBJECT(enemy)->sub_step);
	tile_data = LINKED(tile_data, tile_data & 7u);
	aim_angle = enemy_aim_angle_lookup[mem_read8(sprite_data_base + (uint16_t)tile_data)];
	OBJECT(enemy)->aim_angle = aim_angle;
	OBJECT(enemy)->angle = aim_angle;
	OBJECT(enemy + 0x80u)->angle = aim_angle;
	OBJECT(enemy + 0x100u)->angle = aim_angle;
	OBJECT(enemy + 0x180u)->angle = aim_angle;
	OBJECT(enemy + 0x200u)->angle = aim_angle;
	OBJECT(enemy + 0x280u)->angle = aim_angle;
	OBJECT(enemy + 0x300u)->angle = aim_angle;
	OBJECT(enemy + 0x380u)->angle = aim_angle;
	OBJECT(enemy)->animation = 3u;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy + 0x200u)->animation_flags |= 1u;
	OBJECT(enemy)->step++;
	tile_data = IN_PAGE(tile_data, OBJECT(enemy)->sub_step);
	sub_step_index = tile_data & 7u;
	tile_data = LINKED(tile_data, sub_step_index);
	fetch_x_offset_0_7 = tile_data;
	if (sub_step_index == 0u)
		OBJECT(enemy)->terrain_flags = (OBJECT(enemy)->terrain_flags & 0xFF00u) | (TABLE8(enemy_terrain_flags_by_rank, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1)) & 0xFFu);
	OBJECT(enemy)->sub_step++;
	OBJECT(enemy)->script_flags |= 0x10u;
	return tile_data;
}

/* Reads and clears script_flags bits: if bit 2 was set it resets step to 0; else if bit 1 was set it
   clears the group's bullet-active state, plays sound 10, and advances step by 2 when bit 0x10 was set,
   otherwise by 1. */
void handle_group_part_deactivate(uint32_t object)
{
	uint8_t sound_byte = 0;
	uint8_t group_flags = 0, bullet_flags = 0, step_flags = 0;

	group_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = group_flags & ~2u;
	if ((group_flags & 2u) != 0u)
	{
		OBJECT(object)->step = 0u;
		return;
	}
	bullet_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = bullet_flags & ~1u;
	if ((bullet_flags & 1u) == 0u)
		return;
	clear_group_bullet_active(object);
	sound_byte = 0xAu;
	queue_or_play_sound(sound_byte, 0u);
	step_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = step_flags & 0xEFu;
	if ((step_flags & 0x10u) != 0u)
	{
		OBJECT(object)->step += 2u;
		return;
	}
	OBJECT(object)->step++;
}

/* When the next object's animation flags have bit 2 set, resets the object's step to 0. */
void reset_step_when_animation_ends(uint32_t object)
{
	if ((OBJECT(object + 0x80u)->animation_flags & 4u) != 0u)
		OBJECT(object)->step = 0u;
}

/* When the next object's animation flags have bit 2 set, sets the object's step to 2 and sets bit 0x10
   of its script_flags. */
void jump_to_step_2_on_animation_end(uint32_t object)
{
	if ((OBJECT(object + 0x80u)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step = 2u;
		OBJECT(object)->script_flags |= 0x10u;
	}
}

/* Dispatches the group part's per-frame behaviour by stepping through its state byte, from transition
   and attack through collision checks and explosion to spawn and hurt timers. */
void run_group_part_state_machine(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	switch (OBJECT(object)->step)
	{
	case 0:
		trigger_group_part_transition(object);
		return;
	case 1:
		launch_group_part(object);
		return;
	case 2:
		bounce_group_part_off_ground(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 3:
		check_projectile_floor_hit(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 4:
		check_explosion_timer(object);
		return;
	case 5:
		*p_y_distance = decrement_frame_countdown(*p_y_distance, object);
		return;
	case 6:
		init_enemy_from_pattern(object);
		return;
	case 7:
		handle_group_part_explode(object);
		return;
	case 8:
		advance_step_by_2_on_animation_end(object);
		return;
	case 9:
		restart_at_step_6_on_animation_end(object);
		return;
	case 10:
		arm_boss_phase_on_animation_end(object);
		return;
	case 11:
		decrement_frame_countdown_with_global(object);
		return;
	case 12:
		skip_group_part_step();
		return;
	}
}

/* Starts animation 5 with cleared animation flags, advances the step and queues sound 0xFE then sound 9. */
void trigger_group_part_transition(uint32_t object)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0;

	OBJECT(object)->animation = 5u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	sound_byte = 0xFEu;
	queue_or_play_sound(sound_byte, 0u);
	sound_byte = 9u;
	queue_or_play_sound(sound_byte, ignored);
}

/* When its own animation flags have bit 2 set, sets draw_order 8, y_acceleration -0x20 and x_speed
   -0x140 and advances the step. */
void launch_group_part(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->draw_order = 8u;
		OBJECT(object)->y_acceleration = -0x20;
		OBJECT(object)->x_speed = -0x140;
		OBJECT(object)->step++;
	}
}

/* Limits the fall speed; when the object hits solid ground (a tile kind other than 3) it snaps y to it,
   zeroes its speeds, clears the group's bullet-active state, advances the step, applies gravity -0x40
   and a bounce vector, and plays sound 0x4E. */
void bounce_group_part_off_ground(uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_vertical_speed, uint32_t *p_y_result, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint8_t sound_byte = 0;
	uint32_t object_2 = 0, y_position = 0;

	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	*p_y_result = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	y_position = 0xFFDCu;
	check_sprite_collision(tile_number, object, 0u, p_tile_result, p_vertical_speed, p_y_result, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_result;
	if (ground_found && (uint8_t)probe_tile_kind_0_15 != 3u)
	{
		*p_vertical_speed = (*p_vertical_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y += *p_vertical_speed;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		clear_group_bullet_active(object);
		OBJECT(object)->step++;
		OBJECT(object)->y_acceleration = -0x40;
		*p_tile_result &= ~0xFFu;
		*p_vertical_speed = (*p_vertical_speed & ~0xFFFFu) | 0x480u;
		ground_distance_0_7 = *p_vertical_speed;
		object_2 = object;
		*p_y_result = set_sprite_direction_vector(*p_tile_result, *p_vertical_speed, object_2);
		sound_byte = 0x4Eu;
		queue_or_play_sound(sound_byte, 0u);
	}
}

/* Checks for a floor collision only when the object is falling, and on a hit adjusts position, clears
   bullet flags, and increments state. */
void check_projectile_floor_hit(uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_vertical_speed, uint32_t *p_y_result, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint32_t y_position = 0;

	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) >= 0)
		return;
	*p_y_result = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	y_position = 0xFFDCu;
	check_sprite_collision(tile_number, object, 0u, p_tile_result, p_vertical_speed, p_y_result, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_result;
	if (ground_found == 0u)
	{
		return;
	}
	*p_vertical_speed = (*p_vertical_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y += *p_vertical_speed;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	clear_group_bullet_active(object);
	OBJECT(object)->step++;
}

/* When the object's byte at offset 0x1B is nonzero, sets a timer byte to 0x78 and advances the state. */
void check_explosion_timer(uint32_t object)
{
	if (OBJECT(object)->script_end != 0u)
	{
		OBJECT(object)->wait = 0x78u;
		OBJECT(object)->step++;
	}
}

/* Decrements the object's countdown at offset 0x72 and, when it reaches one, advances a counter at
   offset 0x73, resets several fields, and sets the sprite write position to its maximum. */
uint32_t decrement_frame_countdown(uint32_t return_value, uint32_t object)
{
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->table = frame_countdown_end_part_record_ADDRESS;
		OBJECT(object)->terrain_flags &= 0xFFu;
		OBJECT(object)->sub_step = 0u;
		return_value = return_minus_one_in_ground_distance();
	}
	return return_value;
}

/* Takes an angle from a table indexed by substep, stores it in aim_angle and in the angle of the object
   and the 7 following, starts animation 6, advances step and substep and sets bit 0x10 of script_flags. */
void init_enemy_from_pattern(uint32_t object)
{
	uint8_t pattern_angle = 0;

	pattern_angle = enemy_pattern_init_angles[OBJECT(object)->sub_step & 7u];
	OBJECT(object)->aim_angle = pattern_angle;
	OBJECT(object)->angle = pattern_angle;
	OBJECT(object + 0x80u)->angle = pattern_angle;
	OBJECT(object + 0x100u)->angle = pattern_angle;
	OBJECT(object + 0x180u)->angle = pattern_angle;
	OBJECT(object + 0x200u)->angle = pattern_angle;
	OBJECT(object + 0x280u)->angle = pattern_angle;
	OBJECT(object + 0x300u)->angle = pattern_angle;
	OBJECT(object + 0x380u)->angle = pattern_angle;
	OBJECT(object)->animation = 6u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	OBJECT(object)->script_flags |= 0x10u;
	OBJECT(object)->sub_step++;
}

/* Reads and clears script_flags bits: if bit 2 was set it advances step by 2 and starts animation 7;
   else if bit 1 was set it clears the group's bullet-active state, plays sound 10, and advances step by
   2 when bit 0x10 was set, otherwise by 1. */
void handle_group_part_explode(uint32_t object)
{
	uint8_t sound_byte = 0;
	uint8_t group_flags = 0, bullet_flags = 0, step_flags = 0;

	group_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = group_flags & ~2u;
	if ((group_flags & 2u) != 0u)
	{
		OBJECT(object)->step += 2u;
		OBJECT(object)->animation = 7u;
		OBJECT(object)->animation_flags = 0u;
		return;
	}
	bullet_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = bullet_flags & ~1u;
	if ((bullet_flags & 1u) == 0u)
		return;
	clear_group_bullet_active(object);
	sound_byte = 0xAu;
	queue_or_play_sound(sound_byte, 0u);
	step_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = step_flags & 0xEFu;
	if ((step_flags & 0x10u) != 0u)
	{
		OBJECT(object)->step += 2u;
		return;
	}
	OBJECT(object)->step++;
}

/* When the animation flags of the third object after it have bit 2 set, advances step by 2 and starts
   animation 7. */
void advance_step_by_2_on_animation_end(uint32_t object)
{
	if ((OBJECT(object + 0x180u)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step += 2u;
		OBJECT(object)->animation = 7u;
		OBJECT(object)->animation_flags = 0u;
	}
}

/* When the animation flags of the third object after it have bit 2 set, sets step to 6. */
void restart_at_step_6_on_animation_end(uint32_t object)
{
	if ((OBJECT(object + 0x180u)->animation_flags & 4u) != 0u)
		OBJECT(object)->step = 6u;
}

/* When its own animation flags have bit 2 set, advances the step, sets wait to 0x80 and sets
   boss_phase_armed. */
void arm_boss_phase_on_animation_end(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->wait = 0x80u;
		boss_phase_armed = 1u;
	}
}

/* Decrements the object's countdown at offset 0x72 and, when it reaches one, advances a counter at
   offset 0x73 and increments a global counter. */
void decrement_frame_countdown_with_global(uint32_t object)
{
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait != 1u)
	{
		skip_group_part_step();
		return;
	}
	OBJECT(object)->step++;
	scene_step++;
	skip_group_part_step();
}

/* Empty function that does nothing. */
void skip_group_part_step(void)
{
}

/* Script command: reads an offset from the script arguments and tests the script_flags byte at that
   offset in the object; if its value 2 is set it advances script_position by 1, else if value 1 is set
   by 2, clearing bits 0, 1 and 4 of that byte and asking the script to continue. */
void check_flags_advance_frame(uint32_t object)
{
	uint16_t script_argument_offset = 0;
	uint32_t flag_address = 0;

	script_argument_offset = SCRIPT_ARGUMENT_WORD(script_arguments);
	script_arguments += 2u;
	if ((mem_read8(object + 0x39u + (int16_t)script_argument_offset) & 2u) != 0u)
	{
		OBJECT(object)->script_position++;
		flag_address = object + 0x39u + (int16_t)script_argument_offset;
		mem_write8(flag_address, mem_read8(flag_address) & 0xECu);
		object_script_continue |= 1u;
	}
	else if ((mem_read8(object + 0x39u + (int16_t)script_argument_offset) & 1u) != 0u)
	{
		OBJECT(object)->script_position++;
		OBJECT(object)->script_position++;
		flag_address = object + 0x39u + (int16_t)script_argument_offset;
		mem_write8(flag_address, mem_read8(flag_address) & 0xECu);
		object_script_continue |= 1u;
		return;
	}
}

/* Reads a value and a count of word offsets from the parameter data, writes the value to three bytes at
   each offset within the object, advances the frame counter, and returns the remaining count. */
uint32_t set_offsets_to_value(uint32_t object)
{
	uint8_t byte_to_write = 0;
	uint16_t offset = 0;
	uint32_t count = 0, offset_pointer = 0;
	uint16_t remaining = 0;

	offset_pointer = script_arguments + 1u;
	byte_to_write = mem_read8(script_arguments);
	count = SCRIPT_ARGUMENT_WORD_8(offset_pointer);
	count = (uint8_t)(count - 1u);
	offset_pointer++;
	do
	{
		offset = SCRIPT_ARGUMENT_WORD(offset_pointer);
		mem_write8(object + 0x27u + (int16_t)offset, byte_to_write);
		mem_write8(object + 0x28u + (int16_t)offset, byte_to_write);
		mem_write8(object + 0x26u + (int16_t)offset, byte_to_write);
		remaining = count - 1u;
		count = remaining;
		offset_pointer += 2u;
	} while (remaining != 0xFFFFu);
	OBJECT(object)->script_position++;
	script_arguments = offset_pointer;
	probe_y_0_15 = count;
	return count;
}

/* Applies the object's scroll speed, then dispatches its state to spawn parts, fall, or the common
   handler. */
void dispatch_scroll_enemy_states(uint16_t state, uint32_t object, uint32_t *p_word_state, uint32_t *p_result, uint32_t *p_extra_result, uint32_t *p_count_out, uint32_t *p_count_2_out)
{
	uint32_t jump_target = 0;

	apply_scroll_speed_normal(object);
	jump_target = TABLE32(type_minus_7_fall_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_part_records_ADDRESS:
		spawn_part_records(object, p_result, p_count_out);
		break;
	case empty_body_stub_ADDRESS:
		empty_body_stub();
		break;
	case enemy_fall_state_ADDRESS:
		enemy_fall_state(object);
		break;
	case common_hit_handler_ADDRESS:
		common_hit_handler(object, p_word_state, p_result, p_extra_result, p_count_out, p_count_2_out);
		break;
	}
}

/* Applies the object's scroll speed, then dispatches its state to spawn type-minus-27 parts, enter hit
   state, or the common handler. */
void dispatch_hit_enemy_states(uint16_t state, uint32_t object, uint32_t *p_word_state, uint32_t *p_result, uint32_t *p_extra_result, uint32_t *p_count_out, uint32_t *p_count_2_out)
{
	uint32_t jump_target = 0;

	apply_scroll_speed_normal(object);
	jump_target = TABLE32(type_minus_27_hit_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_type_minus_27_parts_ADDRESS:
		spawn_type_minus_27_parts(object, p_result, p_count_out);
		break;
	case empty_body_stub_ADDRESS:
		empty_body_stub();
		break;
	case enemy_hit_state_ADDRESS:
		enemy_hit_state(object);
		break;
	case common_hit_handler_ADDRESS:
		common_hit_handler(object, p_word_state, p_result, p_extra_result, p_count_out, p_count_2_out);
		break;
	}
}

/* Writes the object's tile and palette addresses, loads part records from a table, sets their frame
   flags, and increments the object's sub-type. */
void spawn_part_records(uint32_t object, uint32_t *p_count, uint32_t *p_count_2)
{
	uint32_t count = 0, data_pointer = 0, ignored = 0;

	OBJECT(object + 0x100u)->table = group_walk_part_record_ADDRESS;
	OBJECT(object)->animations = common_type_minus_8_first_animation_ADDRESS;
	OBJECT(object)->colour_override = 0x28u;
	data_pointer = part_records_02444e_ADDRESS;
	load_object_data_from_table(object, p_count, &ignored, &data_pointer);
	count = set_enemy_parts_colour(count, object);
	OBJECT(object)->state++;
	*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count & 0xFFFFu);
}

/* Loads type-minus-27 part records, sets flags at offsets 6, 0x86, and 0x106, counts sprite frames, and
   increments the object's sub-type. */
void spawn_type_minus_27_parts(uint32_t object, uint32_t *p_count, uint32_t *p_count_2)
{
	uint32_t count = 0, data_pointer = 0, ignored = 0;

	OBJECT(object + 0x100u)->table = type_minus_27_part_record_ADDRESS;
	OBJECT(object)->animations = common_type_minus_8_first_animation_ADDRESS;
	data_pointer = type_minus_27_parts_ADDRESS;
	load_object_data_from_table(object, p_count, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 1u;
	OBJECT(object + 0x80u)->draw_order = 1u;
	OBJECT(object + 0x100u)->draw_order = 1u;
	count = reset_part_priorities(count, object);
	OBJECT(object)->state++;
	*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count & 0xFFFFu);
}

/* A function with an empty body that performs no operations. */
void empty_body_stub(void)
{
}

/* Enqueues a wave command, sets the enemy's state to fall, decrements its animation counter, and plays a
   sound. */
void enemy_fall_state(uint32_t enemy)
{
	uint8_t sound_byte = 0;

	enqueue_wave_command_if_active(0u, enemy);
	OBJECT(enemy)->action = 4u;
	OBJECT(enemy)->flags &= ~4u;
	OBJECT(enemy)->state--;
	OBJECT(enemy)->combat = 0u;
	OBJECT(enemy)->status = 0u;
	OBJECT(enemy)->step = 0u;
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Sets the enemy's state to hit, decrements its animation counter, and plays a sound. */
void enemy_hit_state(uint32_t enemy)
{
	uint8_t sound_byte = 0;

	OBJECT(enemy)->action = 7u;
	OBJECT(enemy)->state--;
	OBJECT(enemy)->combat = 0u;
	OBJECT(enemy)->status = 0u;
	OBJECT(enemy)->step = 0u;
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Passes the object and its parameters on to run_rider_collision_handler, the common handler for the
   states the tables do not handle themselves. */
void common_hit_handler(uint32_t object, uint32_t *p_word_state, uint32_t *p_result, uint32_t *p_extra_result, uint32_t *p_count_out, uint32_t *p_count_2_out)
{
	run_rider_collision_handler(object, p_word_state, p_result, p_extra_result, p_count_out, p_count_2_out);
}

/* Dispatches an object's state to spawn type-minus-8 parts, enter stumble state, or fall through to the
   common handler. */
void dispatch_stumble_enemy_states(uint16_t state, uint32_t object, uint32_t *p_word_state, uint32_t *p_result, uint32_t *p_extra_result, uint32_t *p_count_out, uint32_t *p_count_2_out)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_8_stumble_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_type_minus_8_parts_ADDRESS:
		*p_result = spawn_type_minus_8_parts(object);
		break;
	case empty_body_placeholder_ADDRESS:
		empty_body_placeholder();
		break;
	case enemy_stumble_state_ADDRESS:
		enemy_stumble_state(object);
		break;
	case run_rider_state_wrapper_ADDRESS:
		run_rider_state_wrapper(object, p_word_state, p_result, p_extra_result, p_count_out, p_count_2_out);
		break;
	}
}

/* Selects a tile address based on two global flags, loads type-minus-8 part records, and increments the
   object's sub-type. */
uint32_t spawn_type_minus_8_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, part_record = 0;

	OBJECT(object + 0x100u)->table = group_walk_part_record_ADDRESS;
	if (second_loop == 0u && stage_number == 0u)
		OBJECT(object + 0x100u)->table = type_minus_8_first_stage_part_record_ADDRESS;
	OBJECT(object)->animations = common_type_minus_8_first_animation_ADDRESS;
	OBJECT(object)->colour_override = 0x28u;
	data_pointer = type_minus_8_parts_ADDRESS;
	load_object_data_from_table(object, &part_record, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return part_record;
}

/* A function with an empty body that performs no operations. */
void empty_body_placeholder(void)
{
}

/* Enqueues a wave command, sets the enemy's state to stumble, decrements its animation counter, and
   plays a sound. */
void enemy_stumble_state(uint32_t enemy)
{
	uint8_t sound_byte = 0;

	enqueue_wave_command_if_active(0u, enemy);
	OBJECT(enemy)->action = 5u;
	OBJECT(enemy)->state--;
	OBJECT(enemy)->combat = 0u;
	OBJECT(enemy)->status = 0u;
	OBJECT(enemy)->step = 0u;
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Delegates to the common rider state handler and merges the updated tile number back into the result. */
void run_rider_state_wrapper(uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	run_rider_collision_handler(object, p_tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Dispatches the rider's state through a jump table to spawn parts, a no-op, die, or the common rider
   state handler. */
void dispatch_rider_state_table(uint16_t state, uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_70_die_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_type_minus_70_parts_ADDRESS:
		*p_collision_tile = spawn_type_minus_70_parts(object);
		break;
	case empty_body_noop_ADDRESS:
		empty_body_noop();
		break;
	case enemy_die_state_ADDRESS:
		enemy_die_state(object);
		break;
	case run_rider_state_common_ADDRESS:
		run_rider_state_common(object, p_tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
}

/* Sets the object's tile and palette addresses, loads type-minus-70 part records, and increments the
   object's sub-type. */
uint32_t spawn_type_minus_70_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_offset = 0;

	OBJECT(object)->animations = common_type_minus_8_first_animation_ADDRESS;
	OBJECT(object)->colour_override = 0x29u;
	data_pointer = type_minus_70_parts_ADDRESS;
	load_object_data_from_table(object, &parts_offset, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return parts_offset;
}

/* A function with an empty body that performs no operations. */
void empty_body_noop(void)
{
}

/* Sets the enemy's state to die, decrements its animation counter, and plays a sound. */
void enemy_die_state(uint32_t enemy)
{
	uint8_t sound_byte = 0;

	OBJECT(enemy)->action = 8u;
	OBJECT(enemy)->state--;
	OBJECT(enemy)->combat = 0u;
	OBJECT(enemy)->status = 0u;
	OBJECT(enemy)->step = 0u;
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Delegates to the common rider state handler and merges the updated tile number back into the result. */
void run_rider_state_common(uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	run_rider_collision_handler(object, p_tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Stores the object as the current scroll target and applies its scroll speed to the scroll position. */
void apply_scroll_speed_normal(uint32_t object)
{
	uint32_t scroll_position = 0;

	nearby_player = object;
	scroll_position = nearby_player;
	apply_scroll_speed(object, scroll_position);
}

/* Stores the object offset by 0x80 as the current scroll target and applies its scroll speed to the
   scroll position. */
void apply_scroll_speed_upper(uint32_t object)
{
	uint32_t scroll_position = 0;

	nearby_player = object + 0x80u;
	scroll_position = nearby_player;
	apply_scroll_speed(object, scroll_position);
}

/* Moves the sprite position of the given object by the scroll movement, layer B's when bit 0x20 of the
   object's flags is set and layer A's otherwise. */
void apply_scroll_speed(uint32_t object, uint32_t scroll_position)
{
	uint16_t layer_b_negated_x_move = 0, negated_x_move = 0;

	if ((OBJECT(object)->flags & 0x20u) != 0u)
	{
		OBJECT(scroll_position)->sprite_y += layer_b_moved_y;
		layer_b_negated_x_move = (uint16_t)(0u - layer_b_moved_x);
		OBJECT(scroll_position)->sprite_x += layer_b_negated_x_move;
		probe_y_0_15 = layer_b_negated_x_move;
		return;
	}
	OBJECT(scroll_position)->sprite_y += layer_a_moved_y;
	negated_x_move = (uint16_t)(0u - layer_a_moved_x);
	OBJECT(scroll_position)->sprite_x += negated_x_move;
	probe_y_0_15 = negated_x_move;
}

/* Script command: reads an offset from the script arguments and, when bit 2 of the animation flags of
   the object at that offset is set, advances script_position, sets action_time_byte to 0xC and resets
   step. */
void advance_script_on_animation_end(uint32_t object)
{
	uint16_t object_offset = 0;

	object_offset = SCRIPT_ARGUMENT_WORD(script_arguments);
	script_arguments += 2u;
	if ((mem_read8(object + 0x16u + (int16_t)object_offset) & 4u) != 0u)
	{
		OBJECT(object)->script_position++;
		OBJECT(object)->action_time_byte = 0xCu;
		OBJECT(object)->step = 0u;
	}
}

/* Script command: tests whether the object's x lies within the range stored in the next object's link
   (start in the high word, end in the low word); if so it clears bit 2 of the animation flags of both
   objects and advances script_position. */
void advance_script_when_x_in_range(uint32_t object, uint32_t *p_current_position, uint32_t *p_scroll_start)
{
	uint16_t current_position = 0, link = 0, scroll_end = 0;
	uint16_t x = 0;

	link = (uint16_t)(OBJECT(object + 0x80u)->link >> 16u);
	scroll_end = (uint16_t)OBJECT(object + 0x80u)->link;
	x = OBJECT(object)->x;
	current_position = (uint16_t)(x - link);
	if (link <= x && current_position < (uint16_t)(scroll_end - link + 1u))
	{
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object)->script_position++;
	}
	ground_distance_0_7 = current_position;
	fetch_x_offset_0_7 = link;
	*p_current_position = (*p_current_position & 0xFFFF0000u) | current_position;
	*p_scroll_start = (*p_scroll_start & 0xFFFF0000u) | link;
}

/* Script command: picks a random pair of values from a table by a random seed, stores them in the next
   object's link (the x range tested by advance_script_when_x_in_range) and advances script_position. */
uint32_t pick_random_x_range(uint32_t base_data, uint32_t seed, uint32_t object)
{
	uint16_t range_end = 0;

	seed = generate_random_seed(seed);
	seed = ((uint16_t)seed >> 1) & 0xEu;
	base_data = (base_data & ~0xFFFFu) | pick_random_x_range_base_values[seed / 2u];
	range_end = random_x_band_ends[seed / 2u];
	OBJECT(object + 0x80u)->link = (OBJECT(object + 0x80u)->link & 0xFFFFu) | ((base_data & 0xFFFFu) << 16u);
	OBJECT(object + 0x80u)->link = (OBJECT(object + 0x80u)->link & 0xFFFF0000u) | (range_end & 0xFFFFu);
	OBJECT(object)->script_position++;
	fetch_x_offset_0_7 = base_data;
	return base_data;
}

/* Ticks the wave's facing timer, updates the facing sprite and speeds, and advances the wave step when
   the timer expires. */
void tick_wave_facing(uint32_t wave, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint16_t facing_direction = 0, facing_timer = 0;
	uint32_t script_ptr = 0;
	uint8_t wait = 0;

	script_ptr = script_arguments + 2u;
	facing_timer = mem_read16(script_arguments);
	facing_direction = SCRIPT_ARGUMENT_WORD(script_ptr);
	probe_x_8_15 = facing_direction;
	script_ptr += 2u;
	if (OBJECT(wave)->step == 0u)
	{
		facing_timer = difficulty_rank << 1;
		OBJECT(wave)->wait = mem_read8(SCRIPT_ARGUMENT_WORD_32(script_ptr) + facing_timer);
		OBJECT(wave)->step++;
		script_ptr += 4u;
	}
	aim_facing_sprite(facing_direction, facing_timer, wave, p_speed_y, p_speed_z, p_angle_x, p_angle_y);
	wait = OBJECT(wave)->wait;
	OBJECT(wave)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(wave)->script_position++;
		OBJECT(wave)->wait = 0u;
		OBJECT(wave)->step = 0u;
	}
	script_arguments = script_ptr;
}

/* When the entity's timer is one, updates sprite speeds, looks up the sprite table, and computes the
   facing angle from the offset, storing the facing direction and resetting the timer to eight. */
void aim_facing_sprite(uint8_t facing_direction, uint32_t sprite_offset, uint32_t entity, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t no_player = 0;
	uint8_t saved_facing_direction = 0;
	uint32_t ignored = 0, ignored_2 = 0, sprite_flags = 0, sprite_ram_entry = 0;
	uint32_t stack = 0, saved_probe_x_8 = 0;
	uint8_t action_time_byte = 0;

	saved_probe_x_8 = probe_x_8_15;
	action_time_byte = OBJECT(entity)->action_time_byte;
	OBJECT(entity)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
	{
		sprite_ram_entry = entity + (int16_t)sprite_offset;
		stack = facing_direction;
		store_nearest_player(entity, sprite_ram_entry, &ignored, p_speed_y, p_speed_z, p_angle_x, p_angle_y, &sprite_offset);
		OBJECT(entity)->action_time_byte++;
		get_nearest_player_object(sprite_ram_entry, &ignored_2, &sprite_flags, &no_player);
		saved_facing_direction = stack;
		if (no_player == 0u)
		{
			stack = saved_facing_direction;
			compute_sprite_facing_from_offset(entity, sprite_ram_entry, sprite_flags, p_angle_x, p_angle_y, &ignored_2);
			OBJECT(sprite_ram_entry)->angle = OBJECT(sprite_ram_entry)->aim_angle;
			OBJECT(entity)->animation = stack;
			OBJECT(entity)->animation_flags = 0u;
			OBJECT(entity)->action_time_byte = 8u;
		}
	}
	probe_x_8_15 = saved_probe_x_8;
}

/* For each part of the enemy, clears the colour bits 0x60 and sets 0x40 in stage 2 or 0x20 in the other
   stages. */
uint32_t set_enemy_parts_colour(uint32_t count, uint32_t enemies)
{
	uint8_t colour = 0;
	uint32_t object = 0;
	uint16_t remaining = 0;

	count = (count & ~0xFFu) | OBJECT(enemies)->parts;
	count = (count & ~0xFFFFu) | (uint16_t)(int8_t)count;
	count = (count & ~0xFFFFu) | (uint16_t)(count - 1u);
	object = enemies;
	do
	{
		colour = OBJECT(object)->colour & 0x9Fu;
		if (stage_number != 2u)
			colour |= 0x20u;
		else
			colour |= 0x40u;
		OBJECT(object)->colour = colour;
		object += 0x80u;
		remaining = count - 1u;
		count = (count & ~0xFFFFu) | remaining;
	} while (remaining != 0xFFFFu);
	fetch_x_offset_0_7 = count;
	return count;
}

/* Starts the entity's next wave batch from the child script table of the outlaws code through
   initialise_wave_batch, setting the speeds and wave data and returning the low byte the spawner leaves. */
void frame_command_spawn_type_minus_71_child(uint32_t entity, uint32_t *p_result_byte, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_object_pointer, uint32_t *p_entity_out, uint32_t *p_wave_data_pointer)
{
	uint32_t ignored = 0, table_address = 0;

	table_address = type_minus_71_child_script_ADDRESS;
	initialise_wave_batch(entity, table_address, &ignored, p_y_position, p_speed_x, p_speed_y, p_speed_z, p_object_pointer, p_entity_out, p_wave_data_pointer);
	*p_result_byte = probe_x_0_7 & 0xFFu;
}

/* Dispatches to load enemy parts, resolve a fall, or clear enemy position based on the action index from
   a handler table. */
void dispatch_enemy_group_action(uint32_t tile_number, uint16_t action_index, uint32_t enemy, uint32_t *p_count, uint32_t *p_x_position, uint32_t *p_y_offset, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_71_action_states, 0x4u + (uint32_t)(int16_t)action_index);
	switch (jump_target)
	{
	case load_enemy_parts_ADDRESS:
		load_enemy_parts(enemy, p_count, p_x_position, p_y_offset);
		break;
	case resolve_object_fall_ADDRESS:
		resolve_object_fall(tile_number, enemy, p_count, p_x_position, p_y_offset, p_target_slot);
		break;
	case deactivate_enemy_on_animation_end_ADDRESS:
		deactivate_enemy_on_animation_end(enemy);
		break;
	}
}

/* Loads enemy data from a ROM table, sets its sprite position, and initialises its animation and speed
   fields. */
void load_enemy_parts(uint32_t enemy, uint32_t *p_count, uint32_t *p_x_position, uint32_t *p_y_offset)
{
	uint32_t data_pointer = 0, ignored = 0;

	OBJECT(enemy)->animations = common_type_minus_18_first_animation_ADDRESS;
	data_pointer = type_minus_71_parts_ADDRESS;
	load_object_data_from_table(enemy, p_count, &ignored, &data_pointer);
	set_object_sprite_position(enemy, p_x_position, p_y_offset);
	fetch_x_offset_0_7 = *p_y_offset;
	*p_y_offset = (*p_y_offset & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
	OBJECT(enemy)->x_speed = *p_y_offset;
	OBJECT(enemy)->animation = 6u;
	OBJECT(enemy)->draw_order = 0x40u;
	OBJECT(enemy + 0x80u)->draw_order = 0x40u;
	OBJECT(enemy)->state++;
}

/* Checks the falling object (y_speed below zero) against the ground; on landing it snaps to the ground,
   zeroes its speeds, sets contact_mask bits 0x30, plays sound 3, switches to its landed animation set,
   advances its state, sets screen_flash_timer and starts a screen shake when shake_timer is not
   negative. */
void resolve_object_fall(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_spawn_type, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint8_t sound_byte = 0;
	uint16_t sprite_flags = 0;
	uint32_t y_position = 0;

	*p_spawn_type = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	sprite_flags = 0xFFF8u;
	set_part_priorities_from_map_tile(tile_number, sprite_flags, object, p_collision_tile, p_y_distance, p_spawn_type, p_target_slot);
	limit_object_fall_speed(object);
	if (OBJECT(object)->y_speed < 0)
	{
		*p_spawn_type = 0u;
		fetch_x_offset_0_7 = 0u;
		fetch_x_offset_16_31 = 0u;
		y_position = 0xFFF8u;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_spawn_type, &y_position, p_target_slot, &ground_found, &ignored);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found)
		{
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
			OBJECT(object)->animations = type_minus_71_first_animation_ADDRESS;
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
	}
}

/* When its animation flags have bit 2 set, deactivates the enemy by zeroing its sprite_control, flags,
   contact_mask, rest_y, draw_order, frame_extra and status. */
void deactivate_enemy_on_animation_end(uint32_t enemy)
{
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
	{
		OBJECT(enemy)->sprite_control = 0u;
		OBJECT(enemy)->flags = 0u;
		OBJECT(enemy)->contact_mask = 0u;
		OBJECT(enemy)->rest_y = 0u;
		OBJECT(enemy)->draw_order = 0u;
		OBJECT(enemy)->frame_extra = 0u;
		OBJECT(enemy)->status = 0u;
	}
}

/* Sets the object's sprite position, choosing a random offset when no sprite slot is free or computing
   the horizontal offset and direction flag from the distance to the reference object. */
void set_object_sprite_position(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_offset)
{
	uint16_t x_position = (uint16_t)*p_x_position;
	uint32_t no_free_sprite_slot = 0;
	uint16_t y_speed = 0;
	uint32_t ignored = 0, random_seed = 0;
	uint16_t adjusted_y_offset = 0;
	uint32_t x_fixed = 0, x_fixed_2 = 0;

	pick_random_active_player(&ignored, &random_seed, &no_free_sprite_slot);
	if (no_free_sprite_slot == 0u)
	{
		random_seed = generate_random_seed(random_seed);
		*p_y_offset = (uint16_t)random_seed;
		OBJECT(object)->y_speed = ((random_seed & 7u) + 1u) << 7;
		OBJECT(object)->y_acceleration = -0x40;
		*p_y_offset = *p_y_offset >> 8;
		*p_y_offset = *p_y_offset & 7u;
		*p_y_offset = (uint16_t)(*p_y_offset << 6);
		*p_y_offset = (uint16_t)(*p_y_offset + 0x100u);
		*p_y_offset = (uint16_t)(0u - *p_y_offset);
	}
	else
	{
		OBJECT(object)->link = nearby_player;
		OBJECT(object + 0x80u)->link &= 0xFFFFFFu;
		x_fixed = OBJECT(object)->x_fixed;
		x_fixed_2 = OBJECT(nearby_player)->x_fixed;
		*p_y_offset = x_fixed_2 - x_fixed;
		if (x_fixed_2 < x_fixed)
		{
			*p_y_offset = 0u - *p_y_offset;
			OBJECT(object + 0x80u)->link = (OBJECT(object + 0x80u)->link & 0xFFFFFFu) | 0x1000000u;
		}
		y_speed = 0x200u;
		*p_y_offset = *p_y_offset >> 8;
		*p_y_offset = 0x33u == 0u ? *p_y_offset : *p_y_offset / 0x33u;
		fetch_x_offset_16_31 = *p_y_offset;
		if (0x33u == 0u)
			halt_forever();
		*p_y_offset = *p_y_offset & ~0x3Fu;
		adjusted_y_offset = *p_y_offset;
		x_position = (uint16_t)(adjusted_y_offset - 0x600u);
		if (adjusted_y_offset >= 0x600u)
		{
			x_position &= 0x1C0u;
			y_speed += x_position;
			*p_y_offset = (*p_y_offset & ~0xFFFFu) | 0x600u;
		}
		OBJECT(object)->y_speed = y_speed;
		OBJECT(object)->y_acceleration = -0x40;
		if ((uint8_t)(OBJECT(object + 0x80u)->link >> 24u) != 0u)
			*p_y_offset = (*p_y_offset & ~0xFFFFu) | (uint16_t)(0u - *p_y_offset);
		ground_distance_0_7 = x_position;
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | x_position;
}

/* Computes the brother's spawn offsets and a random group spacing, then sets its wait counter to the
   resulting delay minus a value from a table indexed by difficulty_rank and advances its step. */
void set_brother_spawn_delay(uint32_t brother, uint32_t *p_spacing, uint32_t *p_scroll_tile)
{
	uint32_t wait_delay = 0;

	set_brother_spawn_offsets(brother, p_scroll_tile, &wait_delay);
	randomise_group_spacing(*p_scroll_tile, p_spacing, &wait_delay);
	*p_scroll_tile = IN_PAGE(*p_scroll_tile, difficulty_rank);
	*p_scroll_tile = LINKED(*p_scroll_tile, *p_scroll_tile & 0xFu);
	*p_scroll_tile = (*p_scroll_tile & ~0xFFu) | brother_spawn_delay_table[(uint16_t)*p_scroll_tile];
	OBJECT(brother)->wait = wait_delay - *p_scroll_tile;
	OBJECT(brother)->step++;
	nearby_player = brother_spawn_delay_table_ADDRESS;
	fetch_x_offset_0_7 = *p_scroll_tile;
}

/* Sets the x and y offsets for the Smith brothers' spawn position based on facing direction and whether
   a sprite slot is available. */
void set_brother_spawn_offsets(uint32_t object, uint32_t *p_x_offset, uint32_t *p_y_offset)
{
	uint32_t live_player_found = 0;
	uint32_t ignored = 0;

	if ((uint8_t)OBJECT(object)->link != 0u)
	{
		*p_x_offset = 0xFFFFFF80u;
		fetch_x_offset_16_31 = 0xFFFFFF80u;
		*p_y_offset = 0xFFFFFF90u;
		if (boss_helper_count == 0u)
		{
			find_live_player(&ignored, &live_player_found);
			if (live_player_found == 0u)
			{
				*p_x_offset = 0xFFFFFF98u;
				fetch_x_offset_16_31 = 0xFFFFFF98u;
				*p_y_offset = 0xFFFFFFB0u;
			}
		}
	}
	else
	{
		*p_x_offset = 0x50u;
		fetch_x_offset_16_31 = 0x50u;
		*p_y_offset = 0x68u;
		if (boss_helper_count == 0u)
		{
			find_live_player(&ignored, &live_player_found);
			if (live_player_found == 0u)
			{
				*p_x_offset = 0x58u;
				fetch_x_offset_16_31 = 0x58u;
				*p_y_offset = 0x68u;
			}
		}
	}
}

/* Counts down wait; when it expires it looks at the four player objects and, if one is active (flags
   nonzero and combat bit 0x80 set), records it in nearby_player, advances the step and clears bit 2 of
   the animation flags of its first four parts; otherwise it keeps waiting. */
void check_sprite_slots_and_advance(uint32_t object)
{
	uint32_t slot_occupied = 0;
	uint32_t enemy = 0;
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait != 1u)
		return;
	nearby_player = SPRITE_RAM + 0x1C80u;
	enemy = SPRITE_RAM + 0x1C80u;
	slot_occupied = is_object_active_and_combat_bit_set(enemy);
	if (slot_occupied == 0u)
	{
		nearby_player = SPRITE_RAM + 0x1F80u;
		enemy = SPRITE_RAM + 0x1F80u;
		slot_occupied = is_object_active_and_combat_bit_set(enemy);
		if (slot_occupied == 0u)
		{
			nearby_player = SPRITE_RAM + 0x2280u;
			enemy = SPRITE_RAM + 0x2280u;
			slot_occupied = is_object_active_and_combat_bit_set(enemy);
			if (slot_occupied == 0u)
			{
				nearby_player = SPRITE_RAM + 0x2580u;
				enemy = SPRITE_RAM + 0x2580u;
				slot_occupied = is_object_active_and_combat_bit_set(enemy);
				if (slot_occupied == 0u)
				{
					OBJECT(object)->wait++;
					return;
				}
			}
		}
	}
	OBJECT(object)->step++;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	OBJECT(object + 0x180u)->animation_flags &= ~4u;
}

/* Returns 1 when the object is active (flags nonzero) and its combat bit 0x80 is set, otherwise 0. */
uint32_t is_object_active_and_combat_bit_set(uint32_t enemy)
{
	uint32_t slot_occupied = 0;

	slot_occupied = 0u;
	if (OBJECT(enemy)->flags != 0u && (OBJECT(enemy)->combat & 0x80u) != 0u)
		slot_occupied = 1u;
	return slot_occupied;
}

/* Spawns a batch of enemies for the Smith brothers when the wave flag is set, advances the sub-state,
   and clears the flag from all four wave slots. */
void spawn_brother_wave_on_flag(uint32_t brother, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_wave_data)
{
	if ((OBJECT(brother)->animation_flags & 4u) == 0u)
		return;
	spawn_rider_wave_batch(brother, p_screen_x, p_screen_y, p_speed_flag, p_speed_x, p_speed_y, p_wave_data);
	OBJECT(brother)->step++;
	OBJECT(brother)->animation_flags &= ~4u;
	OBJECT(brother + 0x80u)->animation_flags &= ~4u;
	OBJECT(brother + 0x100u)->animation_flags &= ~4u;
	OBJECT(brother + 0x180u)->animation_flags &= ~4u;
}

/* Clears the enemy's frame counter at offset 0x73 when its action flag at offset 0x16 is set. */
void clear_frame_counter_on_action(uint32_t enemy)
{
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
		OBJECT(enemy)->step = 0u;
}

/* Dispatches the Smith brothers' sub-state through its state machine, running explosion, delay, frame,
   wave, timer, and countdown steps. */
void step_brother_state_machine(uint32_t brother, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_wave_data)
{
	switch (OBJECT(brother)->step)
	{
	case 0:
		trigger_brother_explosion(brother);
		return;
	case 1:
		tick_explosion_delay(brother);
		return;
	case 9:
		leave_state_unchanged();
		return;
	case 2:
		update_entity_frame_timer(brother);
		return;
	case 3:
		check_entity_animation_flag(brother);
		return;
	case 4:
		initialise_rider_wave_entry(brother, p_screen_x, p_screen_y, p_speed_flag, p_speed_x, p_speed_y, p_wave_data);
		return;
	case 5:
		update_brother_wave_motion(brother, p_screen_x, p_screen_y, p_speed_flag, p_speed_x, p_speed_y, p_wave_data);
		return;
	case 6:
		reset_entity_long_timer(brother);
		return;
	case 7:
		advance_brother_state_timer(brother);
		return;
	case 8:
		empty_brother_state_c();
		return;
	}
}

/* Clears mirrored; when boss_helper_count is already nonzero it advances the step by 2 with animation 5,
   sounds 0x2F and 0xFE and wait 0x60, otherwise it increments boss_helper_count and advances the step
   with animation 4, sound 0x2E and wait 0x4E. */
void trigger_brother_explosion(uint32_t brother)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0;

	OBJECT(brother)->mirrored = 0u;
	if (boss_helper_count != 0u)
	{
		OBJECT(brother)->step += 2u;
		OBJECT(brother)->animation = 5u;
		OBJECT(brother)->animation_flags = 0u;
		sound_byte = 0x2Fu;
		queue_or_play_sound(sound_byte, 0u);
		sound_byte = 0xFEu;
		queue_or_play_sound(sound_byte, ignored);
		OBJECT(brother)->wait = 0x60u;
		return;
	}
	boss_helper_count++;
	OBJECT(brother)->step++;
	OBJECT(brother)->animation = 4u;
	OBJECT(brother)->animation_flags = 0u;
	sound_byte = 0x2Eu;
	queue_or_play_sound(sound_byte, 0u);
	OBJECT(brother)->wait = 0x4Eu;
}

/* Decrements the object's delay counter at offset 0x72 and sets offset 0x73 to 9 when the counter
   reaches 1. */
void tick_explosion_delay(uint32_t object)
{
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait != 1u)
	{
		leave_state_unchanged();
		return;
	}
	OBJECT(object)->step = 9u;
	leave_state_unchanged();
}

/* An empty handler that changes nothing in the game's state when it is called. */
void leave_state_unchanged(void)
{
}

/* Counts down wait; when it expires, advances the step and starts animation 9 with cleared animation
   flags. */
void update_entity_frame_timer(uint32_t entity)
{
	uint8_t wait = 0;

	wait = OBJECT(entity)->wait;
	OBJECT(entity)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(entity)->step++;
		OBJECT(entity)->animation = 9u;
		OBJECT(entity)->animation_flags = 0u;
	}
}

/* When its animation flags have bit 2 set, sets y_acceleration to -0x40 and advances the step. */
void check_entity_animation_flag(uint32_t entity)
{
	if ((OBJECT(entity)->animation_flags & 4u) != 0u)
	{
		OBJECT(entity)->y_acceleration = -0x40;
		OBJECT(entity)->step++;
	}
}

/* Plans the object's jump to a landing point: picks a target x (near a player, or a random spacing from
   it, when y is at least 0x58, otherwise one of a few fixed screen positions chosen by its x), stores
   the landing y in the next object, sets the next object's y_speed and gravity, computes x_speed as
   distance over flight time, starts animation 5 and advances the step. */
void calculate_object_approach(uint32_t object, uint32_t *p_speed, uint32_t *p_frame_offset, uint32_t *p_target_position, uint32_t *p_object_x, uint32_t *p_spacing, uint32_t *p_group_offset)
{
	uint16_t group_offset = (uint16_t)*p_group_offset;
	uint32_t no_player = 0;
	uint8_t direction_sign = 0;
	uint16_t wait = 0, x = 0;
	uint32_t object_2 = 0, object_3 = 0, player_object_then_random_seed = 0, random_bits = 0, target_x_position = 0;
	uint32_t approach_target_x = 0;

	if (OBJECT(object)->y >= 0x58u)
	{
		OBJECT(object + 0x80u)->y_speed = 0x4C0;
		wait = 0x38u;
		object_2 = object;
		get_nearest_player_object(object_2, &player_object_then_random_seed, &object_3, &no_player);
		if (no_player)
		{
			fetch_x_offset_0_7 = 0x28u;
			random_bits = 0x58u;
			group_offset = 0x28u;
			randomise_group_spacing(group_offset, p_spacing, &random_bits);
			if (OBJECT(object)->x >= 0x11Au)
				random_bits = (uint16_t)(0u - random_bits);
			random_bits &= 0xFFFFu;
			target_x_position = OBJECT(object)->x_fixed + ((random_bits << 16) | (random_bits >> 16));
		}
		else
		{
			player_object_then_random_seed = generate_random_seed(player_object_then_random_seed);
			if ((player_object_then_random_seed & 8u) == 0u)
			{
				fetch_x_offset_0_7 = 0x28u;
				random_bits = 0x58u;
				group_offset = 0x28u;
				randomise_group_spacing(group_offset, p_spacing, &random_bits);
				if (OBJECT(object)->x >= 0x11Au)
					random_bits = (uint16_t)(0u - random_bits);
				random_bits &= 0xFFFFu;
				target_x_position = OBJECT(object)->x_fixed + ((random_bits << 16) | (random_bits >> 16));
			}
			else
				target_x_position = OBJECT(object_3)->x_fixed;
		}
		*p_speed = (*p_speed & ~0xFFFFu) | 0x35u;
		probe_x_8_15 = *p_speed;
		if (OBJECT(object)->y < 0xC0u)
		{
			*p_speed = (*p_speed & ~0xFFFFu) | 0x30u;
			probe_x_8_15 = *p_speed;
		}
	}
	else
	{
		OBJECT(object + 0x80u)->y_speed = 0x840;
		*p_speed = (*p_speed & ~0xFFFFu) | 0x2Cu;
		probe_x_8_15 = *p_speed;
		target_x_position = 0x11A0000u;
		wait = 0xACu;
		x = OBJECT(object)->x;
		if (x >= 0xEAu)
		{
			target_x_position = 0xBA0000u;
			if (x >= 0x11Au)
			{
				target_x_position = 0x11A0000u;
				if (x < 0x14Au)
				{
					target_x_position = 0x17A0000u;
					wait = 0x8Cu;
					*p_speed = (*p_speed & ~0xFFFFu) | 0x35u;
					probe_x_8_15 = *p_speed;
				}
			}
		}
	}
	OBJECT(object + 0x80u)->wait = (uint8_t)(wait >> 8u);
	OBJECT(object + 0x80u)->step = (uint8_t)wait;
	direction_sign = 0u;
	*p_target_position = 0x80000u;
	*p_object_x = OBJECT(object)->x_fixed;
	approach_target_x = target_x_position;
	*p_frame_offset = approach_target_x - *p_object_x;
	if (approach_target_x < *p_object_x)
	{
		direction_sign++;
		*p_target_position += 0x100000u;
	}
	*p_frame_offset = (int32_t)(*p_frame_offset - *p_target_position) >> 8;
	*p_frame_offset = (uint16_t)*p_speed == 0u ? *p_frame_offset : m68k_divs(*p_frame_offset, (uint16_t)*p_speed);
	if ((uint16_t)*p_speed == 0u)
		halt_forever();
	OBJECT(object + 0x80u)->x_speed = *p_frame_offset;
	OBJECT(object + 0x80u)->y_acceleration = -0x40;
	OBJECT(object)->step++;
	OBJECT(object)->animation = 5u;
	OBJECT(object)->animation_flags = 0u;
	probe_y_0_15 = direction_sign;
	*p_frame_offset = (*p_frame_offset & ~0xFFu) | probe_y_0_15;
	*p_speed = set_facing_and_shift_x(*p_speed, *p_frame_offset, object);
	probe_y_0_15 = (probe_y_0_15 & ~0xFF00u) | (*p_frame_offset & 0xFF00u);
	second_probe_x_0_15 = wait;
	probe_tile_number_8_15 = *p_target_position;
	probe_tile_kind_0_15 = *p_object_x;
	*p_group_offset = (*p_group_offset & 0xFFFF0000u) | group_offset;
}

/* When its animation flags have bit 2 set, copies x_speed, y_speed and y_acceleration from the next
   object and advances the step. */
void copy_jump_speeds_from_next_object(uint32_t player)
{
	if ((OBJECT(player)->animation_flags & 4u) != 0u)
	{
		OBJECT(player)->x_speed = OBJECT(player + 0x80u)->x_speed;
		OBJECT(player)->y_speed = OBJECT(player + 0x80u)->y_speed;
		OBJECT(player)->y_acceleration = OBJECT(player + 0x80u)->y_acceleration;
		OBJECT(player)->step++;
	}
}

/* Clamps the object's y; once its y_speed has dropped below 0x200 (without going negative) it clears bit
   2 of the animation flags of its first three parts and combat bit 0x40, resets substep, sets
   action_time_byte to 8 and advances the step. */
void start_aiming_near_jump_peak(uint32_t player)
{
	limit_object_fall_speed(player);
	if ((uint16_t)OBJECT(player)->y_speed < 0x200u)
	{
		OBJECT(player)->animation_flags &= ~4u;
		OBJECT(player + 0x80u)->animation_flags &= ~4u;
		OBJECT(player + 0x100u)->animation_flags &= ~4u;
		OBJECT(player)->combat &= 0xBFu;
		OBJECT(player)->sub_step = 0u;
		OBJECT(player)->action_time_byte = 8u;
		OBJECT(player)->step++;
	}
}

/* Runs the enemy's aim sub-state and clamps y; while it is falling (y_speed below zero), once it reaches
   the landing y stored in the next object it snaps to it, clears its velocities, advances the step and
   starts animation 13. */
void update_enemy_aim_and_clamp_y(uint32_t enemy, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint16_t wait = 0;

	run_enemy_aim_state(enemy, p_angle, p_facing_offset);
	limit_object_fall_speed(enemy);
	if (OBJECT(enemy)->y_speed < 0)
	{
		wait = (((uint32_t)OBJECT(enemy + 0x80u)->wait << 8u) | OBJECT(enemy + 0x80u)->step);
		probe_x_8_15 = wait;
		if (OBJECT(enemy)->y <= wait)
		{
			OBJECT(enemy)->y = wait;
			clear_object_velocities(enemy);
			OBJECT(enemy)->step++;
			OBJECT(enemy)->animation = 0xDu;
			OBJECT(enemy)->animation_flags = 0u;
		}
	}
}

/* When its animation flags have bit 2 set, returns the enemy to action 1 with step 0 and animation 2. */
void resume_enemy_pursuit_on_animation_end(uint32_t enemy)
{
	if ((OBJECT(enemy)->animation_flags & 4u) == 0u)
		return;
	OBJECT(enemy)->action = 1u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->animation = 2u;
	OBJECT(enemy)->animation_flags = 0u;
}

/* Runs the enemy's aim sub-state, dispatching on its aim state byte to aim at the player, update the
   slide speed, or do nothing, and writes back the updated angle and facing offset. */
void run_enemy_aim_state(uint32_t enemy, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	switch (OBJECT(enemy)->sub_step)
	{
	case 0:
		aim_object_at_player(enemy, p_angle, p_facing_offset);
		return;
	case 1:
		step_enemy_aim_turn(enemy);
		return;
	case 2:
		enemy_state_noop();
		return;
	}
}

/* Looks up the target player; if there is none (or its byte at offset 0x60 has bit 0x40 clear) it sets
   substep to 2, otherwise it sets the aim speed from difficulty_rank in the low byte of link, advances
   substep, computes the angle toward the player and adds a difficulty-dependent offset to aim_angle,
   setting bit 0x10 of script_flags. */
void aim_object_at_player(uint32_t object, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t facing_offset = *p_facing_offset;
	uint32_t no_player = 0;
	uint8_t aim_speed = 0;
	uint32_t ignored = 0, object_2 = 0, own_object = 0;

	own_object = object;
	get_nearest_player_object(own_object, &ignored, &object_2, &no_player);
	if (no_player || (OBJECT(object_2)->combat & 0x40u) == 0u)
		OBJECT(object)->sub_step = 2u;
	else
	{
		aim_speed = ((difficulty_rank & 0xCu) >> 2) + 2u;
		if (aim_speed < 3u)
			aim_speed = 3u;
		OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFF00u) | (aim_speed & 0xFFu);
		OBJECT(object)->sub_step++;
		compute_sprite_facing_from_offset(object, own_object, object_2, p_angle, &facing_offset, &ignored);
		facing_offset = (facing_offset & ~0xFFu) | difficulty_rank;
		if ((uint8_t)facing_offset >= 8u)
			facing_offset = (facing_offset & ~0xFFu) | 7u;
		facing_offset = facing_offset & ~0xF9u;
		facing_offset = (facing_offset & ~0xFFu) | (uint8_t)(facing_offset - 0x12u);
		facing_offset = (facing_offset & ~0xFFu) | (uint8_t)(0u - facing_offset);
		OBJECT(object)->aim_angle += facing_offset;
		OBJECT(object)->script_flags |= 0x10u;
		fetch_x_offset_0_7 = facing_offset;
	}
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Continues the enemy's aiming: unless bit 0x10 of script_flags is already set, it counts down the aim
   timer in the low byte of link and advances substep when it expires, otherwise it subtracts a
   difficulty-dependent amount from aim_angle and sets bit 0x10. */
void step_enemy_aim_turn(uint32_t player)
{
	uint8_t aim_turn_amount = 0;
	uint8_t aim_timer = 0;

	if ((OBJECT(player)->script_flags & 0x10u) != 0u)
	{
		enemy_state_noop();
		return;
	}
	aim_timer = (uint8_t)OBJECT(player)->link;
	OBJECT(player)->link = (OBJECT(player)->link & 0xFFFFFF00u) | (aim_timer - 1u & 0xFFu);
	if (aim_timer == 1u)
	{
		OBJECT(player)->sub_step++;
		enemy_state_noop();
		return;
	}
	aim_turn_amount = difficulty_rank;
	if (aim_turn_amount >= 8u)
		aim_turn_amount = 7u;
	aim_turn_amount = (uint8_t)(0u - ((aim_turn_amount & 6u) - 0x12u));
	OBJECT(player)->aim_angle -= aim_turn_amount;
	OBJECT(player)->script_flags |= 0x10u;
	fetch_x_offset_0_7 = aim_turn_amount;
}

/* Does nothing, leaving the enemy's state unchanged. */
void enemy_state_noop(void)
{
}

/* Dispatches on the enemy's jump state byte to run the corresponding jump or fall sub-state, such as
   setting jump speeds, updating the jump timer, or ticking the object delay, and hands back the angle. */
uint32_t run_enemy_jump_state(uint32_t angle, uint32_t enemy)
{
	switch (OBJECT(enemy)->step)
	{
	case 0:
		return enemy_set_jump_speeds(enemy);
	case 1:
		land_enemy_on_ground_line(enemy);
		return angle;
	case 2:
		trigger_object_jump(enemy);
		return angle;
	case 3:
		enemy_update_jump_timer(enemy);
		return angle;
	case 4:
		start_enemy_delay_on_animation_end(enemy);
		return angle;
	case 5:
		tick_jump_delay_counter(enemy);
		return angle;
	case 6:
		enemy_state_noop_two();
		return angle;
	}
	unreachable();
}

/* Starts the enemy's jump: clears combat bit 0x40, advances the step, selects animation 7, sets x_speed
   0x100 (reversed, with mirrored 0, on the right side of the screen), y_speed 0x400 and y_acceleration
   -0x40, and returns mirrored. */
uint32_t enemy_set_jump_speeds(uint32_t enemy)
{
	uint16_t x_speed = 0;
	uint32_t mirrored = 0;

	OBJECT(enemy)->combat &= 0xBFu;
	OBJECT(enemy)->step++;
	OBJECT(enemy)->animation = 7u;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	x_speed = 0x100u;
	mirrored = 1u;
	if (OBJECT(enemy)->x >= 0x120u || (OBJECT(enemy)->x >= 0xE0u && (int8_t)OBJECT(enemy)->hit < 0))
	{
		x_speed = (uint16_t)(0u - x_speed);
		mirrored = (uint8_t)(mirrored - 1u);
	}
	OBJECT(enemy)->x_speed = x_speed;
	OBJECT(enemy)->mirrored = mirrored;
	OBJECT(enemy)->y_speed = 0x400;
	OBJECT(enemy)->y_acceleration = -0x40;
	probe_x_8_15 = x_speed;
	probe_y_0_15 = mirrored;
	return mirrored;
}

/* Clamps y; while the enemy is falling (y_speed below zero), once y is below 0x39 it sets y to 0x38,
   clears its velocities, advances the step and starts animation 14. */
void land_enemy_on_ground_line(uint32_t player)
{
	limit_object_fall_speed(player);
	if (OBJECT(player)->y_speed < 0 && OBJECT(player)->y < 0x39u)
	{
		OBJECT(player)->y = 0x38u;
		clear_object_velocities(player);
		OBJECT(player)->step++;
		OBJECT(player)->animation = 0xEu;
		OBJECT(player)->animation_flags = 0u;
	}
}

/* Unless bit 2 of its animation flags is set, starts animation 8, sets mirrored to 1, plays sound 0x33,
   sets wait to 0x66 and advances the step. */
void trigger_object_jump(uint32_t object)
{
	uint8_t sound_byte = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
	{
		OBJECT(object)->animation = 8u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->mirrored = 1u;
		sound_byte = 0x33u;
		queue_or_play_sound(sound_byte, 0u);
		OBJECT(object)->wait = 0x66u;
		OBJECT(object)->step++;
	}
}

/* Decrements the enemy's jump timer each frame and advances to the next state when the timer reaches
   one. */
void enemy_update_jump_timer(uint32_t enemy)
{
	uint8_t wait = 0;

	wait = OBJECT(enemy)->wait;
	OBJECT(enemy)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->animation = 9u;
		OBJECT(enemy)->animation_flags = 0u;
	}
}

/* When its animation flags have bit 2 set, sets the delay counter to 0x30 and advances the step. */
void start_enemy_delay_on_animation_end(uint32_t enemy)
{
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
	{
		OBJECT(enemy)->delay = 0x30u;
		OBJECT(enemy)->step++;
	}
}

/* Decrements the object's delay counter and, when it reaches one, increments its animation frame counter
   and a global frame index. */
void tick_jump_delay_counter(uint32_t object)
{
	uint16_t delay = 0;

	delay = OBJECT(object)->delay;
	OBJECT(object)->delay = delay - 1u;
	if (delay != 1u)
	{
		enemy_state_noop_two();
		return;
	}
	OBJECT(object)->step++;
	scene_step++;
	enemy_state_noop_two();
}

/* Does nothing, leaving the enemy's state unchanged. */
void enemy_state_noop_two(void)
{
}

/* Generates a random seed and uses it to pick one of four player actions: idle, a speed change with
   state four, set facing, or state five with cleared velocities. */
void pick_random_player_action(uint32_t seed, uint32_t player)
{
	seed = generate_random_seed(seed);
	seed = seed & ~0xF8u;
	if ((uint8_t)seed < 2u)
	{
		OBJECT(player)->step = 2u;
		return;
	}
	if ((uint8_t)seed < 4u)
	{
		set_countdown_by_difficulty(seed, player);
		OBJECT(player)->action = 4u;
		clear_player_state_and_velocities(player);
		return;
	}
	if ((uint8_t)seed < 6u)
	{
		set_object_facing(player);
		return;
	}
	OBJECT(player)->action = 5u;
	clear_player_state_and_velocities(player);
}

/* Checks whether the boss is near a screen position; if so picks a random player action, otherwise sets
   the boss's direction, facing flag, state, and clears its velocities to begin its screen entry. */
uint32_t boss_enter_screen(uint32_t result, uint16_t seed, uint32_t boss)
{
	uint32_t within_screen_distance = 0;
	uint32_t direction = 0, mirrored = 0;

	within_screen_distance = check_screen_proximity_four(boss);
	if (within_screen_distance)
	{
		pick_random_player_action(seed, boss);
		return result;
	}
	direction = 0u;
	probe_x_8_15 = 0u;
	if (OBJECT(boss)->x >= 0x100u)
		direction = (uint8_t)(direction + 1u);
	set_object_direction(direction, boss);
	mirrored = 0u;
	if ((int16_t)OBJECT(boss)->x >= 0 && OBJECT(boss)->x >= 0x100u)
		mirrored = 1u;
	OBJECT(boss)->mirrored = mirrored;
	OBJECT(boss)->action = 0xBu;
	clear_player_state_and_velocities(boss);
	return mirrored;
}

/* Unused: Increments a counter byte at offset 0x73 when a condition at 0x40 and 0x74 is met, otherwise
   sets the object's state to 3 and clears velocities. */
void outlaw_advance_step_or_enter_action_3(uint32_t object)
{
	if ((uint8_t)(OBJECT(object)->link >> 24u) == 0u || OBJECT(object)->action_time_byte != 0u)
	{
		OBJECT(object)->step++;
		return;
	}
	OBJECT(object)->action = 3u;
	clear_player_state_and_velocities(object);
}

/* Checks whether the object's x is outside two screen spans; when it is inside them it sets action 14,
   otherwise it clears mirrored and sets action 8, in both cases clearing the object's state and
   velocities. */
uint32_t choose_action_by_x_span(uint32_t speed, uint32_t object)
{
	uint32_t carry = 0;

	is_object_x_outside_spans(object, &speed, &carry);
	if (carry == 0u)
	{
		OBJECT(object)->action = 0xEu;
		clear_player_state_and_velocities(object);
		return speed;
	}
	OBJECT(object)->mirrored = 0u;
	OBJECT(object)->action = 8u;
	clear_player_state_and_velocities(object);
	return speed;
}

/* Reads the object's x and returns carry 1 when it lies outside the spans 0xA0-0xEF and 0x118-0x14F
   (otherwise 0), with x in the low word of the speed value. */
void is_object_x_outside_spans(uint32_t object, uint32_t *p_speed_low, uint32_t *p_carry)
{
	uint16_t x = 0;

	x = OBJECT(object)->x;
	if (x < 0xA0u || (x >= 0xF0u && (x < 0x118u || x >= 0x150u)))
	{
		*p_carry = 1u;
		fetch_x_offset_0_7 = x;
	}
	else
	{
		*p_carry = 0u;
		fetch_x_offset_0_7 = x;
	}
	*p_speed_low = (*p_speed_low & 0xFFFF0000u) | x;
}

/* Updates the rider's map direction, then dispatches on the object's state to reset the bullet timer,
   handle the boss facing timer, clear landing flags, advance or cycle the facing animation. */
void handle_rider_map_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position |= probe_x_8_15 & 0xFF00u;
	y_position = probe_y_0_15 & 0xFFFFu;
	set_rider_part_priorities_from_map(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	if ((uint8_t)(OBJECT(object)->link >> 16u) != 2u)
		OBJECT(object + 0x380u)->draw_order = 0x20u;
	switch (OBJECT(object)->step)
	{
	case 0:
		set_timers_from_difficulty_if_in_range(object);
		return;
	case 1:
		boss_handle_facing_timer(object, p_y_distance, p_updated_x_position);
		return;
	case 2:
		advance_step_on_script_flag(object);
		return;
	case 3:
		step_and_count_down_on_animation_flag(object);
		return;
	case 4:
		cycle_facing_animation(object);
		return;
	}
}

/* If the object's x is outside 0x80-0x17F it returns to action 1 with step 0; otherwise it sets mode 1,
   derives action_time_byte and substep from difficulty_rank, clears script_flags and advances the step. */
void set_timers_from_difficulty_if_in_range(uint32_t object)
{
	uint8_t sub_step = 0;
	uint16_t action_time_byte = 0;
	uint16_t x = 0;

	x = OBJECT(object)->x;
	action_time_byte = (uint16_t)(x - PAST_LEFT(0x10));
	if (x < PAST_LEFT(0x10))
	{
		OBJECT(object)->action = 1u;
		OBJECT(object)->step = 0u;
		probe_x_8_15 = action_time_byte;
		return;
	}
	action_time_byte -= 0x20u;
	if (action_time_byte >= SCREEN_SPAN(-0x10, -0x10))
	{
		OBJECT(object)->action = 1u;
		OBJECT(object)->step = 0u;
		probe_x_8_15 = action_time_byte;
		return;
	}
	OBJECT(object)->table = charge_start_part_record_ADDRESS;
	OBJECT(object)->mode = 1u;
	action_time_byte = (action_time_byte & ~0xFFu) | difficulty_rank;
	action_time_byte = action_time_byte & ~0xF0u;
	sub_step = action_time_byte;
	action_time_byte = (action_time_byte & ~0xFFu) | ((uint8_t)action_time_byte >> 1);
	action_time_byte = (action_time_byte & ~0xFFu) | (uint8_t)(0u - action_time_byte);
	action_time_byte = (action_time_byte & ~0xFFu) | (uint8_t)(action_time_byte + 0xBu);
	OBJECT(object)->action_time_byte = action_time_byte;
	sub_step = (sub_step >> 2) + 6u;
	OBJECT(object)->sub_step = sub_step;
	OBJECT(object)->step++;
	OBJECT(object)->script_flags = 0u;
	probe_x_8_15 = action_time_byte;
	probe_y_0_15 = sub_step;
}

/* Updates the sprite placed in front of the enemy and counts down wait; when it expires it starts
   animation 12 with cleared animation flags and advances the step. */
void decrement_enemy_state_timer(uint32_t enemy)
{
	uint8_t wait = 0;

	place_front_sprite_of_enemy(enemy);
	wait = OBJECT(enemy)->wait;
	OBJECT(enemy)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(enemy)->animation = 0xCu;
		OBJECT(enemy)->animation_flags = 0u;
		OBJECT(enemy)->step++;
	}
}

/* Sets the sprite_x of the object three slots after it to this object's x and its sprite_y to 0x18. */
void place_sprite_part_at_object_x(uint32_t player)
{
	OBJECT(player + 0x180u)->sprite_x = OBJECT(player)->x;
	OBJECT(player + 0x180u)->sprite_y = 0x18u;
}

/* Positions the object three slots after the enemy at its x plus 0x20 (minus 0x20 when mirrored is
   nonzero), with sprite_y 0x20. */
void place_front_sprite_of_enemy(uint32_t enemy)
{
	uint16_t sprite_offset_x = 0, sprite_x = 0;

	sprite_x = OBJECT(enemy)->x;
	sprite_offset_x = 0xFFE0u;
	if (OBJECT(enemy)->mirrored == 0u)
		sprite_offset_x = (uint16_t)(0u - sprite_offset_x);
	sprite_x += sprite_offset_x;
	OBJECT(enemy + 0x180u)->sprite_x = sprite_x;
	OBJECT(enemy + 0x180u)->sprite_y = 0x20u;
	probe_x_8_15 = sprite_x;
	probe_y_0_15 = sprite_offset_x;
}

/* Starts a facing move when the move-pending flag is set, resets the object's speed to zero, generates a
   random speed, and sets the object's facing direction. */
void start_facing_move_random_reset_speed(uint32_t seed, uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	OBJECT(object)->combat |= 0x40u;
	OBJECT(object)->x_speed = 0;
	set_countdown_by_difficulty(seed, object);
	set_object_facing(object);
}

/* Updates the rider enemy's map direction and dispatches to a state handler based on the enemy's state
   byte at offset 0x73. */
void update_rider_enemy_state_dispatch(uint32_t object, uint32_t *p_x_position, uint32_t *p_walk_speed, uint32_t *p_speed_flag, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_count, uint32_t *p_target_slot)
{
	*p_x_position |= probe_x_8_15 & 0xFF00u;
	*p_walk_speed = (*p_walk_speed & ~0xFFFFu) | (probe_y_0_15 & 0xFFFFu);
	set_rider_part_priorities_from_map(*p_x_position, *p_walk_speed, *p_tile_number, object, p_collision_tile, p_y_distance, p_count, p_target_slot);
	switch (OBJECT(object)->step)
	{
	case 0:
		start_enemy_jump_with_screen_flash(object, p_x_position, p_walk_speed, p_count);
		return;
	case 1:
		init_rider_wave(object, p_x_position, p_walk_speed, p_tile_number, p_collision_tile, p_count, p_target_slot);
		return;
	case 2:
		fill_tile_ram_pattern(object);
		return;
	case 3:
		spawn_wave_with_palette(object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 4:
		update_type_minus_77_timer(object);
		return;
	case 5:
		update_rider_group(object, p_x_position, p_walk_speed, p_speed_flag, p_tile_number, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 6:
		enable_rider_group(object, p_x_position, p_walk_speed, p_tile_number, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 7:
		decrement_enemy_timer(object);
		return;
	case 8:
		skip_rider_state_step();
		return;
	}
}

/* Starts the enemy's jump: sets screen_flash_hold, clears combat bits 0xC0, selects animation 10, sets
   x_speed 0x180 and mirrored (toward the left when x is 0x100 or more), y_speed 0x680, gravity and
   countdown_byte 0x18, and blanks a bank of the palette RAM. */
void start_enemy_jump_with_screen_flash(uint32_t enemy, uint32_t *p_colour, uint32_t *p_direction, uint32_t *p_text_colour)
{
	uint16_t x_speed = 0;

	screen_flash_hold = 1u;
	OBJECT(enemy)->combat &= 0x3Fu;
	OBJECT(enemy)->step++;
	OBJECT(enemy)->animation = 0xAu;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	*p_direction = 1u;
	x_speed = 0x180u;
	if (OBJECT(enemy)->x >= 0x100u)
	{
		x_speed = (uint16_t)(0u - x_speed);
		*p_direction = (uint8_t)(*p_direction - 1u);
	}
	OBJECT(enemy)->x_speed = x_speed;
	OBJECT(enemy)->mirrored = *p_direction;
	OBJECT(enemy)->y_speed = 0x680;
	OBJECT(enemy)->y_acceleration = -0x40;
	OBJECT(enemy)->countdown_byte = 0x18u;
	probe_y_0_15 = *p_direction;
	clear_palette_bank(p_colour, p_text_colour);
}

/* Clears a bank of palette entries by writing a fixed colour value repeatedly, and returns the count and
   colour. */
void clear_palette_bank(uint32_t *p_count, uint32_t *p_colour)
{
	uint32_t palette_write_address = 0;
	uint16_t remaining_entries = 0;

	palette_write_address = PALETTE_RAM + 0xC00u;
	*p_count = 0x1Fu;
	*p_colour = 0x7FFF7FFFu;
	do
	{
		io_write32(palette_write_address, *p_colour);
		palette_write_address += 4u;
		io_write32(palette_write_address, *p_colour);
		palette_write_address += 4u;
		io_write32(palette_write_address, *p_colour);
		palette_write_address += 4u;
		io_write32(palette_write_address, *p_colour);
		palette_write_address += 4u;
		io_write32(palette_write_address, *p_colour);
		palette_write_address += 4u;
		io_write32(palette_write_address, *p_colour);
		palette_write_address += 4u;
		io_write32(palette_write_address, *p_colour);
		palette_write_address += 4u;
		io_write32(palette_write_address, *p_colour);
		remaining_entries = *p_count - 1u;
		*p_count = remaining_entries;
		palette_write_address += 4u;
	} while (remaining_entries != 0xFFFFu);
	probe_x_8_15 = *p_count;
	fetch_x_offset_0_7 = *p_colour;
	fetch_x_offset_16_31 = *p_colour;
}

/* Resets the enemy's action timers and speed, checks a sprite collision, and enqueues a wave command to
   spawn it. */
void enemy_set_spawn_state(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint8_t angle = 0;
	uint32_t collision_x_position = 0, collision_y_position = 0;

	OBJECT(enemy)->step++;
	OBJECT(enemy)->flags &= ~8u;
	OBJECT(enemy)->mirrored = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
	angle = 0x40u;
	if ((OBJECT(enemy)->hit & 0x80u) == 0u)
		angle = (uint8_t)(0u - angle);
	OBJECT(enemy)->angle = angle;
	OBJECT(enemy + 0x80u)->angle = angle;
	OBJECT(enemy + 0x100u)->angle = angle;
	OBJECT(enemy)->sub_step = 0u;
	collision_x_position = x_position;
	fetch_x_offset_0_7 = collision_x_position;
	collision_y_position = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_tile_line, p_y_distance, &collision_x_position, &collision_y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_line;
	if (ground_found)
	{
		collision_y_position = generate_random_seed(collision_y_position);
		if ((uint8_t)collision_y_position >= 0x60u)
		{
			*p_tile_line = (*p_tile_line & ~0xFFFFu) | (probe_tile_kind_0_15 & 0x400u);
			*p_tile_line = (*p_tile_line & ~0xFFFFu) | ((uint16_t)*p_tile_line >> 8);
			probe_tile_kind_0_15 = *p_tile_line;
			OBJECT(enemy)->sub_step = *p_tile_line;
			OBJECT(enemy)->action_time_byte = m68k_shift(M68K_ROR, (uint16_t)(OBJECT(enemy)->y - 0x18u), 4u, 0u, 16);
		}
	}
	OBJECT(enemy)->animation = 0x24u;
	OBJECT(enemy)->animation_flags = 0u;
	queue_score_for_hit(collision_y_position, enemy);
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (collision_x_position & 0xFFFFu);
}

/* Runs set_rider_part_priorities_from_map; when its animation flags have bit 2 set it advances the step,
   clears that bit on it and the next object, resets substep and launches it with a direction vector of
   0xE0 (negated when its angle is negative) at speed 0x640 under gravity -0x40. */
void check_rider_map_direction(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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
		OBJECT(object)->sub_step = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0xE0u;
		if ((int8_t)OBJECT(object)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = -0x40;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x640u;
		ground_distance_0_7 = *p_y_distance;
		object_2 = object;
		*p_updated_x_position = set_sprite_direction_vector(*p_collision_tile, *p_y_distance, object_2);
	}
}

/* Landing check for a falling object: limits the fall speed; while rising it only checks the map
   collision, while falling it looks for ground (tile kind below 8) and on landing starts animation 0x25
   (0x21 on tile kind 4), snaps y, zeroes its speeds and accelerations and advances the step; otherwise
   it counts sprite frames. */
void check_object_surface_collision(uint16_t tile_number, uint32_t target_object, uint32_t self_object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored_2 = 0;
	uint16_t sprite_flags = 0;
	uint32_t ground_tile_line = 0, ignored = 0, tile_line = 0, y_position = 0;
	uint16_t stack = 0, saved_probe_tile_kind_0 = 0;

	if (OBJECT(self_object)->y_speed < -0x700)
	{
		OBJECT(self_object)->y_speed = -0x700;
		OBJECT(self_object)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(self_object)->y_speed >> 8u) >= 0)
	{
		tile_line = tile_number;
		fetch_x_offset_0_7 = tile_line;
		sprite_flags = 0xFFE8u;
		set_part_priorities_from_map_tile(target_object, sprite_flags, self_object, p_collision_tile, p_y_distance, &tile_line, p_target_slot);
	}
	else if (OBJECT(self_object)->sub_step == 0u || (uint8_t)m68k_shift(M68K_ROR, OBJECT(self_object)->y, 4u, 0u, 16) < OBJECT(self_object)->action_time_byte)
	{
		ground_tile_line = tile_number;
		fetch_x_offset_0_7 = ground_tile_line;
		sprite_flags = 0xFFE8u;
		set_part_priorities_from_map_tile(target_object, sprite_flags, self_object, p_collision_tile, p_y_distance, &ground_tile_line, &ignored);
		tile_line = tile_number;
		fetch_x_offset_0_7 = tile_line;
		y_position = 0xFFE8u;
		check_sprite_collision(target_object, self_object, 0u, p_collision_tile, p_y_distance, &tile_line, &y_position, p_target_slot, &ground_found, &ignored_2);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (ground_found && (uint8_t)probe_tile_kind_0_15 < 8u)
		{
			if ((uint8_t)probe_tile_kind_0_15 == 3u)
			{
				OBJECT(self_object)->x_speed = 0;
				saved_probe_tile_kind_0 = probe_tile_kind_0_15;
				*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				stack = *p_y_distance;
				tile_line = tile_number;
				fetch_x_offset_0_7 = tile_line;
				y_position = 0xFFE0u;
				check_sprite_collision(target_object, self_object, 0u, p_collision_tile, p_y_distance, &tile_line, &y_position, p_target_slot, &ground_found, &ignored_2);
				if (ground_found == 0u || (uint8_t)*p_collision_tile != 3u)
				{
					*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
					probe_tile_kind_0_15 = *p_collision_tile;
					*p_y_distance = (int16_t)stack;
					ground_distance_0_7 = *p_y_distance;
					if ((uint8_t)probe_tile_kind_0_15 != 4u)
						OBJECT(self_object)->animation = 0x25u;
					else
						OBJECT(self_object)->animation = 0x21u;
					OBJECT(self_object)->animation_flags = 0u;
					*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(self_object)->y += *p_y_distance;
					OBJECT(self_object)->x_acceleration = 0;
					OBJECT(self_object)->x_speed = 0;
					OBJECT(self_object)->y_acceleration = 0;
					OBJECT(self_object)->y_speed = 0;
					OBJECT(self_object)->step++;
				}
				else
				{
					*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
					probe_tile_kind_0_15 = *p_collision_tile;
					*p_y_distance = (int16_t)stack;
					ground_distance_0_7 = *p_y_distance;
				}
			}
			else if (OBJECT(self_object)->sub_step == 0u || (probe_tile_kind_0_15 & 0x400u) == 0u)
			{
				if ((uint8_t)probe_tile_kind_0_15 != 4u)
					OBJECT(self_object)->animation = 0x25u;
				else
					OBJECT(self_object)->animation = 0x21u;
				OBJECT(self_object)->animation_flags = 0u;
				*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(self_object)->y += *p_y_distance;
				OBJECT(self_object)->x_acceleration = 0;
				OBJECT(self_object)->x_speed = 0;
				OBJECT(self_object)->y_acceleration = 0;
				OBJECT(self_object)->y_speed = 0;
				OBJECT(self_object)->step++;
			}
		}
	}
	else
		tile_line = reset_part_priorities(tile_line, self_object);
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (tile_line & 0xFFFFu);
}

/* Checks map collision for the rider's landing and advances the surface timer when the object is on a
   surface. */
void check_rider_map_landing(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	check_map_collision_landing(x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Checks map collision on a surface for the rider's landing and updates the collision flags and surface
   timer. */
void check_rider_landing_on_surface(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_tile_line = fetch_x_offset_16_31 & ~0xFFFFu;
	check_map_collision_on_surface(x_position, tile_number, object, p_collision_tile, p_y_distance, p_tile_line, p_target_slot);
}

/* Loads the enemy's speed and facing from the facing direction and calls the handler for its action
   state (ground, airborne, cart-riding, hit response, cart arrival, or rider spawn). */
void dispatch_enemy_action_state(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_y_speed, uint32_t *p_target_slot)
{
	uint16_t facing_offset = 0;
	uint32_t left_caller = 0;

	*p_x_position = (*p_x_position & ~0xFFFFu) | enemy_action_probe_x;
	probe_x_8_15 = *p_x_position;
	probe_y_0_15 = enemy_action_probe_offsets[0];
	facing_offset = enemy_action_probe_offsets[1];
	second_probe_x_0_15 = facing_offset;
	*p_y_position = (*p_y_position & ~0xFFFFu) | enemy_action_probe_offsets[2];
	probe_tile_number_8_15 = *p_y_position;
	if ((int8_t)OBJECT(enemy)->angle < 0)
		second_probe_x_0_15 = (uint16_t)(0u - facing_offset);
	left_caller = 0u;
	switch (OBJECT(enemy)->action)
	{
	case 0:
	case 11:
	case 13:
	case 16:
	case 17:
	case 18:
	case 19:
	case 20:
	case 21:
	case 24:
	case 25:
	case 26:
	case 27:
	case 28:
	case 29:
	case 30:
	case 31:
		skip_enemy_action_state();
		break;
	case 1:
		step_enemy_action_ground(enemy, p_x_position, p_y_position, p_direction, p_speed, p_y_speed, &left_caller);
		break;
	case 2:
		step_enemy_ground_action(enemy, p_x_position, p_y_position, p_direction, p_speed, p_y_speed, &left_caller);
		break;
	case 3:
		step_enemy_action_airborne(enemy, p_x_position, p_y_position, p_direction, p_speed, p_y_speed, &left_caller);
		break;
	case 4:
		step_airborne_enemy_action(enemy, p_x_position, p_y_position, p_direction, p_speed, p_y_speed, &left_caller);
		break;
	case 5:
		skip_enemy_action_step();
		break;
	case 6:
		skip_enemy_action_tail();
		break;
	case 7:
		skip_enemy_action_handler();
		break;
	case 8:
	case 9:
	case 14:
	case 15:
	case 23:
		set_object_direction_flags(enemy);
		break;
	case 10:
		start_enemy_cart_riding(enemy, p_speed, p_y_speed, &left_caller);
		break;
	case 12:
		step_cart_riding_action(enemy, p_x_position, p_y_position, p_direction, p_speed, p_y_speed, &left_caller);
		break;
	case 22:
		skip_enemy_state_step();
		break;
	case 32:
	case 33:
		enemy_hit_response(enemy);
		break;
	case 34:
	case 35:
		dispatch_cart_arrival_state(enemy);
		break;
	case 36:
	case 37:
		dispatch_rider_spawn_direction(*p_x_position, *p_y_position, enemy, p_direction, p_speed, p_y_speed, p_target_slot, &left_caller);
		break;
	}
}

/* Empty function placeholder with no operations. */
void skip_enemy_action_state(void)
{
}

/* Starts the enemy's cart-riding state, setting its animation and finding the nearest cart to face. */
void start_enemy_cart_riding(uint32_t enemy, uint32_t *p_speed, uint32_t *p_direction, uint32_t *p_left_caller)
{
	uint8_t action = 0, angle = 0;
	uint32_t ignored = 0, ignored_2 = 0, object = 0;

	*p_left_caller = 0u;
	*p_left_caller = start_cart_riding(enemy, *p_left_caller);
	if (*p_left_caller == 0u)
	{
		action = 1u;
		if (OBJECT(enemy)->speed >= 0x400u)
			action = 3u;
		OBJECT(enemy)->action = action;
		OBJECT(enemy)->step = 0u;
		set_parts_draw_order_by_y(enemy, &ignored, &ignored_2);
		set_parts_colour_priority(enemy);
		OBJECT(enemy)->animation = 0xAu;
		OBJECT(enemy)->animation_flags = 0u;
		angle = OBJECT(enemy)->angle;
		object = enemy;
		*p_speed = OBJECT(object)->speed;
		ground_distance_0_7 = *p_speed;
		*p_direction = set_sprite_direction_vector(angle, *p_speed, object);
		return;
	}
	*p_left_caller = 0u;
}

/* Steps an enemy's action state machine on the ground, trying cart-riding first and otherwise advancing
   the action timer or setting the facing direction and speed. */
void step_enemy_action_ground(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_y_speed, uint32_t *p_left_caller)
{
	uint32_t speed = *p_speed;
	uint32_t object = 0;

	*p_left_caller = 0u;
	*p_left_caller = start_cart_riding(enemy, *p_left_caller);
	if (*p_left_caller != 0u)
		*p_left_caller = 0u;
	else if (OBJECT(enemy)->step != 0u)
	{
		enemy_step_action_with_speed(enemy, p_x_position, p_y_position, p_direction, &speed, p_y_speed);
		OBJECT(enemy)->step = 1u;
	}
	else
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->animation = 1u;
		OBJECT(enemy)->animation_flags = 0u;
		*p_direction = (*p_direction & ~0xFFu) | OBJECT(enemy)->angle;
		object = enemy;
		speed = OBJECT(object)->speed;
		ground_distance_0_7 = speed;
		*p_y_speed = set_sprite_direction_vector(*p_direction, speed, object);
	}
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
}

/* Unused: Transitions the enemy to state 0x18 and resets its motion when it is inside the window bounds,
   with a countdown timer variant. */
void enemy_enter_action_24_when_in_window_after_wait(uint32_t enemy)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0;
	uint8_t countdown_timer = 0;

	check_window_bounds(enemy, &ignored, &inside_window);
	if (inside_window == 0u)
		return;
	if (OBJECT(enemy)->wait != 0u)
	{
		countdown_timer = OBJECT(enemy)->wait;
		OBJECT(enemy)->wait = countdown_timer - 1u;
		if (countdown_timer == 1u)
		{
			OBJECT(enemy)->action = 0x18u;
			OBJECT(enemy)->step = 0u;
			OBJECT(enemy)->x_acceleration = 0;
			OBJECT(enemy)->x_speed = 0;
			OBJECT(enemy)->y_acceleration = 0;
			OBJECT(enemy)->y_speed = 0;
		}
		return;
	}
	OBJECT(enemy)->action = 0x18u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
}

/* Steps the enemy's ground action state machine, trying cart-riding first and otherwise advancing the
   action timer or setting facing direction and speed. */
void step_enemy_ground_action(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_y_speed, uint32_t *p_left_caller)
{
	step_enemy_action_ground(enemy, p_x_position, p_y_position, p_direction, p_speed, p_y_speed, p_left_caller);
}

/* Steps an enemy's action state machine in the air, trying cart-riding first and resetting the enemy to
   a ground state once it has fallen far enough. */
void step_enemy_action_airborne(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_y_speed, uint32_t *p_left_caller)
{
	uint32_t speed = *p_speed;
	uint32_t object = 0;

	*p_left_caller = 0u;
	*p_left_caller = start_cart_riding(enemy, *p_left_caller);
	if (*p_left_caller != 0u)
		*p_left_caller = 0u;
	else if (OBJECT(enemy)->step != 0u)
	{
		enemy_step_action_with_speed(enemy, p_x_position, p_y_position, p_direction, &speed, p_y_speed);
		OBJECT(enemy)->step = 1u;
		if (OBJECT(enemy)->x >= 0x160u)
		{
			OBJECT(enemy)->speed = 0x300u;
			OBJECT(enemy)->action = 1u;
			OBJECT(enemy)->step = 0u;
		}
	}
	else
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->animation = 3u;
		OBJECT(enemy)->animation_flags = 0u;
		*p_direction = (*p_direction & ~0xFFu) | OBJECT(enemy)->angle;
		object = enemy;
		speed = OBJECT(object)->speed;
		ground_distance_0_7 = speed;
		*p_y_speed = set_sprite_direction_vector(*p_direction, speed, object);
	}
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
}

/* Steps the airborne enemy's action state machine, saving the low word of the speed across the call. */
void step_airborne_enemy_action(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_y_speed, uint32_t *p_left_caller)
{
	step_enemy_action_airborne(enemy, p_x_position, p_y_position, p_direction, p_speed, p_y_speed, p_left_caller);
}

/* Empty function placeholder with no operations. */
void skip_enemy_action_step(void)
{
}

/* Empty function placeholder with no operations. */
void skip_enemy_state_step(void)
{
}

/* Empty function placeholder with no operations. */
void skip_enemy_action_tail(void)
{
}

/* An empty function that does nothing when called. */
void skip_enemy_action_handler(void)
{
}

/* Sets the angle of the object and the two objects after it to 0x40 or 0xC0, following bit 0x80 of the
   object's own angle. */
void set_object_direction_flags(uint32_t object)
{
	uint8_t angle = 0;

	angle = (uint8_t)((OBJECT(object)->angle & 0x80u) + 0x40u);
	OBJECT(object)->angle = angle;
	OBJECT(object + 0x80u)->angle = angle;
	OBJECT(object + 0x100u)->angle = angle;
}

/* Steps the enemy's action state machine by its state byte and updates its speed and position through
   the matching handler. */
void enemy_step_action_with_speed(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_y = *p_speed_y;
	uint16_t action_state_shifted = 0;

	action_state_shifted = (uint16_t)((uint32_t)(int8_t)OBJECT(enemy)->sub_step << 2);
	switch (action_state_shifted)
	{
	case 0:
		speed_y = check_cart_position_limit(speed_y, enemy);
		break;
	case 4:
		tick_entity_action_state(action_state_shifted, enemy, p_x_position, p_y_position, p_speed_flag, p_speed_x, &speed_y);
		break;
	case 8:
		enemy_step_down_check_bounds(enemy, p_speed_x, &speed_y);
		break;
	case 12:
		update_object_action_timer(enemy);
		break;
	case 16:
		handle_object_action_state(enemy);
		break;
	case 20:
		force_object_action_complete(enemy);
		break;
	case 24:
		reset_object_action_state(enemy);
		break;
	}
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* When the object is inside the window bounds, switches to another animation table, loads
   action_time_byte from a table indexed by difficulty_rank, clears wait and advances substep; returns
   the x position. */
uint32_t check_cart_position_limit(uint32_t x_position, uint32_t cart)
{
	uint32_t inside_window = 0;

	check_window_bounds(cart, &x_position, &inside_window);
	if (inside_window)
	{
		OBJECT(cart)->table = cart_position_limit_part_record_ADDRESS;
		OBJECT(cart)->terrain_flags &= 0xFFu;
		OBJECT(cart)->action_time_byte = TABLE8(cart_position_limit_action_time_by_rank, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		OBJECT(cart)->wait = 0u;
		OBJECT(cart)->sub_step++;
	}
	return x_position;
}

/* Counts down the entity's action delay and, when it expires, decrements the sprite frame timer and
   recomputes sprite speeds, resetting the action state or advancing the frame counter. */
void tick_entity_action_state(uint32_t sprite_slot, uint32_t entity, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t object = 0;
	uint8_t wait = 0;

	if (OBJECT(entity)->wait == 0u)
	{
		OBJECT(entity)->action_time_byte--;
		update_nearest_player(entity, p_x_position, p_y_position, p_speed_flag, p_speed_x, p_speed_y, &sprite_slot, &object);
		if (OBJECT(object)->mode == 0u)
			reset_object_action_state(entity);
		else
			OBJECT(entity)->sub_step++;
	}
	else
	{
		wait = OBJECT(entity)->wait;
		OBJECT(entity)->wait = wait - 1u;
		if (wait == 1u)
		{
			OBJECT(entity)->action_time_byte--;
			update_nearest_player(entity, p_x_position, p_y_position, p_speed_flag, p_speed_x, p_speed_y, &sprite_slot, &object);
			if (OBJECT(object)->mode == 0u)
				reset_object_action_state(entity);
			else
				OBJECT(entity)->sub_step++;
		}
	}
}

/* Computes the enemy's facing angle, decrements its step counter, and checks window bounds to reset or
   advance. */
void enemy_step_down_check_bounds(uint32_t enemy, uint32_t *p_angle, uint32_t *p_direction)
{
	uint32_t ignored_2 = 0, inside_window = 0;
	uint8_t aim_angle = 0;
	uint32_t ignored = 0, lookup_object = 0, sprite_data = 0;
	uint8_t action_time_byte = 0;

	lookup_object = enemy;
	get_nearest_player_object(lookup_object, &ignored, &sprite_data, &ignored_2);
	compute_sprite_facing_from_offset(enemy, lookup_object, sprite_data, p_angle, p_direction, &ignored);
	aim_angle = OBJECT(enemy)->aim_angle;
	OBJECT(enemy + 0x180u)->angle = aim_angle;
	OBJECT(enemy + 0x200u)->angle = aim_angle;
	OBJECT(enemy)->animation = 0xCu;
	OBJECT(enemy)->animation_flags = 0u;
	action_time_byte = OBJECT(enemy)->action_time_byte;
	OBJECT(enemy)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte > 1u)
		OBJECT(enemy)->sub_step--;
	else
	{
		check_window_bounds(enemy, p_direction, &inside_window);
		if (inside_window == 0u)
			reset_object_action_state(enemy);
		else
			OBJECT(enemy)->sub_step++;
	}
}

/* Increments the object's timer at offset 0x75 and sets a flag bit when the action bit at 0x216 is
   active. */
void update_object_action_timer(uint32_t object)
{
	if ((OBJECT(object + 0x200u)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->sub_step++;
		OBJECT(object)->script_flags |= 0x10u;
	}
}

/* Reads and clears script_flags bits: if bit 2 was set it sets substep to 6; else if bit 1 was set it
   clears bit 2 of the animation flags of the object four slots on and, when bit 0x10 was set, goes back
   to substep 1 with wait 0x10 and a difficulty-based action_time_byte, otherwise it advances substep. */
void handle_object_action_state(uint32_t object)
{
	uint8_t end_flag_bits = 0, anim_done_flag_bits = 0, repeat_flag_bits = 0;

	end_flag_bits = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = end_flag_bits & ~2u;
	if ((end_flag_bits & 2u) != 0u)
	{
		OBJECT(object)->sub_step = 6u;
		return;
	}
	anim_done_flag_bits = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = anim_done_flag_bits & ~1u;
	if ((anim_done_flag_bits & 1u) == 0u)
		return;
	OBJECT(object + 0x200u)->animation_flags &= ~4u;
	repeat_flag_bits = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = repeat_flag_bits & 0xEFu;
	if ((repeat_flag_bits & 0x10u) != 0u)
	{
		OBJECT(object)->sub_step = 1u;
		OBJECT(object)->wait = 0x10u;
		OBJECT(object)->action_time_byte = TABLE8(cart_position_limit_action_time_by_rank, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(object)->sub_step++;
}

/* Forces the object's action timer to its final value when the action bit is set. */
void force_object_action_complete(uint32_t object)
{
	if ((OBJECT(object + 0x200u)->animation_flags & 4u) != 0u)
		OBJECT(object)->sub_step = 6u;
}

/* Clears wait, advances step and resets substep to 0. */
void reset_object_action_state(uint32_t object)
{
	OBJECT(object)->wait = 0u;
	OBJECT(object)->step++;
	OBJECT(object)->sub_step = 0u;
}

/* Steps a cart-riding enemy's action state by its state byte, starting the ride if it has not begun, or
   finding the nearest cart. */
void step_cart_riding_action(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_nearest_offset, uint32_t *p_cart_count, uint32_t *p_left_caller)
{
	uint16_t action_state_index = 0;

	*p_left_caller = 0u;
	*p_left_caller = start_cart_riding(enemy, *p_left_caller);
	if (*p_left_caller == 0u)
	{
		action_state_index = (uint16_t)((uint32_t)(int8_t)OBJECT(enemy)->step << 2);
		switch (action_state_index)
		{
		case 0:
			set_cart_riding_direction(enemy);
			break;
		case 4:
			set_enemy_state_3(enemy);
			break;
		case 8:
			pick_random_target_x_and_start_animation(action_state_index, enemy);
			break;
		case 12:
			check_enemy_reached_position(enemy);
			break;
		case 16:
			step_enemy_action_no_speed(*p_nearest_offset, *p_cart_count, enemy, p_x_position, p_y_position, p_speed_flag);
			break;
		case 20:
			set_enemy_state_11(enemy);
			break;
		case 24:
			enemy_state_handler_stub();
			break;
		}
		set_parts_draw_order_by_y(enemy, p_nearest_offset, p_cart_count);
		return;
	}
	*p_left_caller = 0u;
}

/* Advances the cart's frame counter, sets riding directions on all riders, and updates the sprite
   direction vector from the cart's facing and speed. */
void set_cart_riding_direction(uint32_t cart)
{
	uint8_t angle = 0;
	uint16_t speed_low = 0;
	uint32_t object = 0;

	OBJECT(cart)->step++;
	set_parts_colour_priority(cart);
	OBJECT(cart)->animation = 0xAu;
	OBJECT(cart)->animation_flags = 0u;
	angle = OBJECT(cart)->angle;
	object = cart;
	speed_low = OBJECT(object)->speed;
	ground_distance_0_7 = speed_low;
	set_sprite_direction_vector(angle, speed_low, object);
}

/* Sets the enemy's state byte to 3, clears the field at offset 0x16, and advances the enemy's step
   counter. */
void set_enemy_state_3(uint32_t enemy)
{
	OBJECT(enemy)->animation = 3u;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->step++;
}

/* Starts animation 11 with cleared animation flags, advances the step and picks a random target x of
   0x60 or 0x80, stored in action_time. */
void pick_random_target_x_and_start_animation(uint32_t random_seed, uint32_t enemy)
{
	OBJECT(enemy)->animation = 0xBu;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->step++;
	random_seed = generate_random_seed(random_seed);
	OBJECT(enemy)->action_time = (random_seed & 0x20u) + 0x60u;
}

/* Once the enemy's x has reached or passed the target x held in action_time, it climbs at y_speed 0x180
   until y reaches 0x36, then stops, resets substep, advances the step and starts animation 13. */
void check_enemy_reached_position(uint32_t enemy)
{
	if ((int16_t)OBJECT(enemy)->action_time <= (int16_t)OBJECT(enemy)->x)
	{
		OBJECT(enemy)->y_speed = 0x180;
		if ((int16_t)OBJECT(enemy)->y >= 0x36)
		{
			OBJECT(enemy)->y_speed = 0;
			OBJECT(enemy)->step++;
			OBJECT(enemy)->sub_step = 0u;
			OBJECT(enemy)->animation = 0xDu;
			OBJECT(enemy)->animation_flags = 0u;
		}
	}
}

/* Steps the enemy's action state machine by its state byte, passing the speed and position pointers
   through without modifying them. */
void step_enemy_action_no_speed(uint16_t speed_x, uint16_t speed_y, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag)
{
	enemy_step_action_no_speed(speed_x, speed_y, enemy, p_x_position, p_y_position, p_speed_flag);
}

/* Steps the enemy's action state machine by its state byte without updating the speed or position
   outputs. */
void enemy_step_action_no_speed(uint32_t speed_x, uint32_t speed_y, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag)
{
	uint16_t action_state_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	action_state_offset = (uint16_t)((uint32_t)(int8_t)OBJECT(enemy)->sub_step << 2);
	switch (action_state_offset)
	{
	case 4:
		tick_entity_action_state(action_state_offset, enemy, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y);
		return;
	case 8:
		enemy_step_down_check_bounds(enemy, &ignored, &ignored_2);
		return;
	case 12:
		update_object_action_timer(enemy);
		return;
	case 16:
		handle_object_action_state(enemy);
		return;
	case 20:
		force_object_action_complete(enemy);
		return;
	case 24:
		reset_object_action_state(enemy);
		return;
	case 0:
		check_cart_position_limit_alt(enemy);
		return;
	}
}

/* Like check_cart_position_limit but with another animation table and difficulty table: when the object
   is inside the window bounds it loads action_time_byte, clears wait and advances substep. */
void check_cart_position_limit_alt(uint32_t cart)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0;

	check_window_bounds(cart, &ignored, &inside_window);
	if (inside_window)
	{
		OBJECT(cart)->table = cart_position_limit_alt_part_record_ADDRESS;
		OBJECT(cart)->terrain_flags &= 0xFFu;
		OBJECT(cart)->action_time_byte = TABLE8(cart_position_limit_alt_action_time_by_rank, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		OBJECT(cart)->wait = 0u;
		OBJECT(cart)->sub_step++;
	}
}

/* Sets the enemy's state byte to 11, clears the field at offset 0x16, advances the step counter, and
   sets two motion-related values at offsets 0x7C and 0x7A. */
void set_enemy_state_11(uint32_t enemy)
{
	OBJECT(enemy)->animation = 0xBu;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->step++;
	OBJECT(enemy)->y_speed = -0xC0;
	OBJECT(enemy)->x_acceleration = -0xB;
}

/* Empty handler function for an enemy state that performs no actions. */
void enemy_state_handler_stub(void)
{
}

/* Plays a hit sound, spawns an explosion, or resets the enemy's timer depending on its hit response
   counter. */
void enemy_hit_response(uint32_t enemy)
{
	switch (OBJECT(enemy)->step)
	{
	case 0:
		enemy_play_hit_sound(enemy);
		return;
	case 1:
		enemy_spawn_explosion_child(enemy);
		return;
	case 2:
		reset_enemy_if_timer_low(enemy);
		return;
	}
}

/* Increments the enemy's hit counter, clears a movement flag, and plays a hit sound. */
void enemy_play_hit_sound(uint32_t enemy)
{
	uint8_t sound_byte = 0;

	OBJECT(enemy)->step++;
	OBJECT(enemy)->flags &= ~8u;
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Unused: Sets the enemy's type byte to 0x24 and resets the step counter at offset 0x73 to zero. */
void outlaw_set_action_36_reset_step(uint32_t enemy)
{
	OBJECT(enemy)->action = 0x24u;
	OBJECT(enemy)->step = 0u;
}
