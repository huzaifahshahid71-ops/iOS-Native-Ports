/**
 *    Name:        bosses/richard_rose.c
 *    Description: Sir Richard Rose, the last boss
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Dispatches on the boss's state index through a jump table, calling the handler for each state such as
   loading parts, death, or boss entry. */
uint32_t dispatch_richard_rose_state(uint32_t return_value, uint16_t state_index, uint32_t boss)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(richard_rose_states, 0x8u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case load_richard_rose_parts_ADDRESS:
		return load_richard_rose_parts(boss);
	case handle_object_death_ADDRESS:
		handle_object_death(boss);
		return return_value;
	case trigger_boss_entry_ADDRESS:
		trigger_boss_entry(boss);
		return return_value;
	case tick_boss_entry_ADDRESS:
		tick_boss_entry(boss);
		return return_value;
	case skip_richard_rose_phase_ADDRESS:
		skip_richard_rose_phase();
		return return_value;
	}
	unreachable();
}

/* Makes the object the featured object and sets boss_active, shifts its y by 6, loads Richard Rose's
   parts from his parts table, sets the initial direction, resets substep and advances the state. */
uint32_t load_richard_rose_parts(uint32_t object)
{
	uint32_t ignored = 0, parts_remaining = 0, parts_table_pointer = 0;

	featured_object = object;
	OBJECT(object)->y += 6u;
	OBJECT(object)->animations = sir_richard_rose_first_animation_ADDRESS;
	boss_active = 1u;
	parts_table_pointer = sir_richard_rose_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &parts_table_pointer);
	set_boss_health_by_player_count(object, parts_table_pointer);
	OBJECT(object)->sub_step = 0u;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Marks the boss defeated (state back one, boss_death_cleanup and boss_defeated set) and picks the death
   action: 13 with sound 9 when the next object's link byte is 0, otherwise action 12 with scene_step
   advanced and sounds 0xFE and 9. */
void handle_object_death(uint32_t object)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0;

	OBJECT(object)->state--;
	boss_death_cleanup = 1u;
	boss_defeated = 1u;
	if ((uint8_t)OBJECT(object + 0x80u)->link == 0u)
	{
		OBJECT(object)->action = 0xDu;
		OBJECT(object)->step = 0u;
		sound_byte = 9u;
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	scene_step++;
	OBJECT(object)->action = 0xCu;
	OBJECT(object)->step = 0u;
	sound_byte = 0xFEu;
	queue_or_play_sound(sound_byte, 0u);
	sound_byte = 9u;
	queue_or_play_sound(sound_byte, ignored);
}

/* When section_flags bit 0x80 is set, advances the boss's state and starts its appearance sequence. */
void trigger_boss_entry(uint32_t boss)
{
	if ((section_flags & 0x80u) != 0u)
	{
		OBJECT(boss)->state++;
		start_boss_appearance(boss);
	}
}

/* Counts down the boss's entry timer with the boss entrance sound number and calls the empty handler. */
void tick_boss_entry(uint32_t boss)
{
	uint8_t sound_number = 0;

	sound_number = 0x92u;
	tick_boss_entry_timer(sound_number, boss);
	skip_richard_rose_phase();
}

/* An empty handler that leaves the object untouched. */
void skip_richard_rose_phase(void)
{
}

/* Decrements the object's timers, then dispatches to the appropriate rider or boss state handler based
   on the object's state byte at offset 0x2A. */
void update_rider_main_state(uint32_t object, uint32_t *p_x_position, uint32_t *p_walk_speed, uint32_t *p_speed_flag, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_count, uint32_t *p_target_slot)
{
	if (OBJECT(object)->countdown_byte != 0u)
		OBJECT(object)->countdown_byte--;
	if (OBJECT(object)->action_time_byte != 0u)
		OBJECT(object)->action_time_byte--;
	*p_x_position &= ~0xFFFFu;
	probe_x_8_15 = *p_x_position;
	probe_y_0_15 = 0xFFDFu;
	*p_speed_flag = (*p_speed_flag & ~0xFFFFu) | 0x10u;
	*p_tile_number = (*p_tile_number & ~0xFFFFu) | 0xFFDFu;
	probe_tile_number_8_15 = *p_tile_number;
	if (OBJECT(object)->mirrored != 0u)
		*p_speed_flag = (*p_speed_flag & ~0xFFFFu) | (uint16_t)(0u - *p_speed_flag);
	switch (OBJECT(object)->action)
	{
	case 0:
		second_probe_x_0_15 = *p_speed_flag;
		dispatch_boss_sequence_state(object, p_x_position, p_walk_speed, p_speed_flag, p_tile_number, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 1:
		second_probe_x_0_15 = *p_speed_flag;
		update_rider_behaviour(object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 2:
		second_probe_x_0_15 = *p_speed_flag;
		handle_rider_map_state(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 3:
		second_probe_x_0_15 = *p_speed_flag;
		handle_boss_screen_state(object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 4:
		second_probe_x_0_15 = *p_speed_flag;
		handle_rider_timed_move_state(object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 14:
		second_probe_x_0_15 = *p_speed_flag;
		handle_rider_direction_state(*p_tile_number, object, p_x_position, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 5:
		second_probe_x_0_15 = *p_speed_flag;
		handle_rider_diagonal_jump_state(*p_tile_number, object, p_x_position, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 6:
		second_probe_x_0_15 = *p_speed_flag;
		handle_rider_state_move(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 7:
		second_probe_x_0_15 = *p_speed_flag;
		update_rider_state_animations(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 8:
		second_probe_x_0_15 = *p_speed_flag;
		run_rider_state_machine(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 9:
		second_probe_x_0_15 = *p_speed_flag;
		run_rider_walk_state_machine(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 10:
		second_probe_x_0_15 = *p_speed_flag;
		rider_update_state_animations(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 11:
		second_probe_x_0_15 = *p_speed_flag;
		update_rider_player_state(*p_x_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 12:
		second_probe_x_0_15 = *p_speed_flag;
		update_rider_enemy_state_dispatch(object, p_x_position, p_walk_speed, p_speed_flag, p_tile_number, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 13:
		second_probe_x_0_15 = *p_speed_flag;
		update_rider_enemy_state(*p_x_position, *p_tile_number, object, p_walk_speed, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	}
}

/* Dispatches the boss object's state to flash, hit-flash, countdown, wave spawn, or projectile-hit
   handlers. */
void dispatch_boss_sequence_state(uint32_t boss_object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_map_row_count, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_map_flags, uint32_t *p_target_slot)
{
	switch (OBJECT(boss_object)->step)
	{
	case 0:
		advance_when_camera_stopped(boss_object);
		return;
	case 1:
		lower_parts_draw_order_on_shared_animation(boss_object);
		return;
	case 2:
		start_wait_on_part_animation_flag(boss_object);
		return;
	case 3:
		start_animation_one_after_wait(boss_object);
		return;
	case 4:
		spawn_wave_from_object(boss_object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_map_flags, p_target_slot);
		return;
	case 5:
		raise_parts_draw_order_on_part_animation(boss_object);
		return;
	case 6:
		clear_direction_high_bit(boss_object);
		return;
	case 7:
		start_fall_after_wait(boss_object);
		return;
	case 8:
		land_object_and_load_map_block(boss_object, p_x_position, p_y_position, p_map_row_count, p_tile_number, p_collision_tile, p_y_distance, p_map_flags, p_target_slot);
		return;
	}
}
