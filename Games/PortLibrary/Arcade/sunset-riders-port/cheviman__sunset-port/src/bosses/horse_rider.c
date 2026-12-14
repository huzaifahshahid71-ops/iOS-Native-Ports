/**
 *    Name:        bosses/horse_rider.c
 *    Description: the players on horseback: riding, shooting and getting off
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Initialises the player attack layer on the object, either through initialise_player_attack_layer or by
   writing state bytes and calling setup_player_attack_layer depending on the variant flag. */
void initialise_player_attack_variant(uint8_t variant_flag, uint32_t object, uint32_t source_data, uint32_t *p_tile_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_flags_out, uint32_t *p_slot_count)
{
	uint32_t sprite_flags_out = *p_sprite_flags_out;

	if (variant_flag == 0u)
		initialise_player_attack_layer(object, source_data, p_tile_index, p_sprite_flags, &sprite_flags_out, p_slot_count);
	else
	{
		OBJECT(object)->direction = 6u;
		OBJECT(object)->angle = 0xC0u;
		OBJECT(object + 0x80u)->animations = (OBJECT(object + 0x80u)->animations & 0xFFFFFFu) | 0xC0000000u;
		OBJECT(object)->mode = 7u;
		OBJECT(object)->health = (OBJECT(object)->health & 0xFF00u) | 0x10u;
		sprite_flags_out = ground_distance_0_7 & 0xFFu;
		setup_player_attack_layer(sprite_flags_out, object, source_data, p_tile_index, p_sprite_flags, p_slot_count);
	}
	*p_sprite_flags_out = (*p_sprite_flags_out & 0xFFFFFF00u) | (sprite_flags_out & 0xFFu);
}

/* Writes the object's state bytes, merges the current scroll flags, and calls setup_player_attack_layer
   to initialise the player attack sprite layer. */
void initialise_player_attack_layer(uint32_t object, uint32_t source_data, uint32_t *p_tile_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_flags_out, uint32_t *p_slot_count)
{
	uint16_t sprite_flags_out = (uint16_t)*p_sprite_flags_out;

	OBJECT(object)->direction = 2u;
	OBJECT(object)->angle = 0x40u;
	OBJECT(object + 0x80u)->animations = (OBJECT(object + 0x80u)->animations & 0xFFFFFFu) | 0x40000000u;
	OBJECT(object)->mode = 3u;
	sprite_flags_out = (sprite_flags_out & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	setup_player_attack_layer(sprite_flags_out, object, source_data, p_tile_index, p_sprite_flags, p_slot_count);
	*p_sprite_flags_out = (*p_sprite_flags_out & 0xFFFFFF00u) | (sprite_flags_out & 0xFFu);
}

/* Initialises the object from a source record: loads its frame, data cursor, input pointer, animations
   and group table pointers, sets zoom 0x40, colour priority, flags and extra blocks, applies the
   priority flags and spawns the player attack variant. */
void setup_player_attack_layer(uint16_t word_value, uint32_t object, uint32_t source_data, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_slot_count)
{
	OBJECT(object)->status = word_value;
	OBJECT(object)->frame = mem_read32(source_data);
	source_data += 4u;
	OBJECT(object)->data_cursor = mem_read32(source_data);
	source_data += 4u;
	OBJECT(object + 0x80u)->input_pointer = mem_read32(source_data);
	OBJECT(object + 0x80u)->record_pointer = script_arguments;
	source_data += 4u;
	OBJECT(object)->animations = mem_read32(source_data);
	OBJECT(object + 0x80u)->group_table = mem_read32(source_data + 4u);
	mem_write8(script_arguments + 0x10u, 0x81u);
	OBJECT(object)->sprite_zoom_y = 0x40u;
	OBJECT(object)->sprite_zoom_x = 0x40u;
	OBJECT(object)->colour_priority = 1u;
	OBJECT(object)->flags |= 0x11u;
	OBJECT(object)->extra_blocks = 5u;
	OBJECT(object + 0x80u)->tile_position = 0xFFDFu;
	OBJECT(object + 0x80u)->scroll_offset = 8u;
	set_sprite_priority_flags(object);
	spawn_player_attack_variant(object, p_sprite_index, p_sprite_flags, p_slot_count);
}

/* Writes a fixed priority byte into the object and sets its priority flags through
   set_object_priority_flags. */
void set_sprite_priority_flags(uint32_t object)
{
	OBJECT(object)->script_flags = 0xB4u;
	set_object_priority_flags(object);
}

/* Sets bit 7 of contact_mask on the object and the five slots after it and clears the object's combat
   byte. */
void set_object_priority_flags(uint32_t object)
{
	OBJECT(object)->contact_mask |= 0x80u;
	OBJECT(object + 0x80u)->contact_mask |= 0x80u;
	OBJECT(object + 0x100u)->contact_mask |= 0x80u;
	OBJECT(object + 0x180u)->contact_mask |= 0x80u;
	OBJECT(object + 0x200u)->contact_mask |= 0x80u;
	OBJECT(object + 0x280u)->contact_mask |= 0x80u;
	OBJECT(object)->combat = 0u;
}

/* Clears the object and the five slots after it (768 bytes) while keeping the object's animation_flags
   byte. */
uint32_t clear_object_word_fields(uint32_t object)
{
	uint8_t animation_flags = 0;
	uint32_t count = 0, object_cursor = 0;
	uint16_t words_remaining = 0;

	object_cursor = object;
	animation_flags = OBJECT(object)->animation_flags;
	count = 0xBFu;
	do
	{
		mem_write16(object_cursor + 2u, 0u);
		mem_write16(object_cursor, 0u);
		words_remaining = count - 1u;
		count = words_remaining;
		object_cursor += 4u;
	} while (words_remaining != 0xFFFFu);
	OBJECT(object)->animation_flags = animation_flags;
	probe_y_0_15 = animation_flags;
	ground_distance_0_7 = count;
	return count;
}

/* Applies the mount speeds, processes the sprite batch, and draws the resulting sprites. */
void update_mounts_and_draw(uint32_t mount_data, uint32_t scroll_state, uint32_t sprite_flags, uint32_t scroll_limit, uint32_t camera_state, uint32_t mount_record)
{
	uint32_t batch_flags = 0;

	mount_record = apply_all_mount_speeds(mount_record);
	update_player_horse_rider_slots(&batch_flags, &mount_data, &scroll_state, &sprite_flags, &scroll_limit, &camera_state, &mount_record);
	update_player_shots(batch_flags, mount_data, scroll_state, sprite_flags, scroll_limit, camera_state, mount_record);
	skip_mount_update();
}

/* Applies the mount speeds, processes the sprite batch, checks riding and spawns bosses, calculates
   camera scroll bounds, and draws the sprites. */
void update_riding_and_draw(uint32_t mount_data, uint32_t scroll_state, uint32_t sprite_flags, uint32_t scroll_limit, uint32_t camera_state, uint32_t mount_record)
{
	uint32_t batch_flags = 0;

	mount_record = apply_all_mount_speeds(mount_record);
	update_four_player_riders(&batch_flags, &mount_data, &scroll_state, &sprite_flags, &scroll_limit, &camera_state, &mount_record);
	check_riding_and_spawn_player(&batch_flags, &mount_data, &scroll_state, &sprite_flags, &scroll_limit, &camera_state, &mount_record);
	sprite_flags = (sprite_flags & ~0xFFFFu) | (probe_tile_kind_0_15 & 0xFFFFu);
	calculate_camera_scroll_bounds(&batch_flags, &mount_data, &scroll_state, &sprite_flags, &scroll_limit, &camera_state);
	update_player_shots(batch_flags, mount_data, scroll_state, sprite_flags, scroll_limit, camera_state, mount_record);
}

/* With bit 0x20 of layer_a_scroll_flags set and all four player slots passing
   find_nearest_riding_sprite, increments their counters; with bit 0x10 set and all four passing the
   entry-readiness check, spawns the player entry group for each and resets both layer y rates. */
void check_riding_and_spawn_player(uint32_t *p_action_id, uint32_t *p_sprite_index, uint32_t *p_result_flags, uint32_t *p_sprite_attributes, uint32_t *p_distance, uint32_t *p_result_slot, uint32_t *p_found_sprite)
{
	uint32_t carry = 0;
	uint32_t object = 0, player = 0;

	if ((layer_a_scroll_flags & 0x20u) != 0u)
	{
		object = SPRITE_RAM + 0x1C80u;
		find_nearest_riding_sprite(object, p_result_flags, p_distance, p_result_slot, p_found_sprite, &carry);
		if (carry == 0u)
		{
			object = SPRITE_RAM + 0x1F80u;
			find_nearest_riding_sprite(object, p_result_flags, p_distance, p_result_slot, p_found_sprite, &carry);
			if (carry == 0u)
			{
				object = SPRITE_RAM + 0x2280u;
				find_nearest_riding_sprite(object, p_result_flags, p_distance, p_result_slot, p_found_sprite, &carry);
				if (carry == 0u)
				{
					object = SPRITE_RAM + 0x2580u;
					find_nearest_riding_sprite(object, p_result_flags, p_distance, p_result_slot, p_found_sprite, &carry);
					if (carry == 0u)
					{
						OBJECT(SPRITE_RAM + 0x1C80u)->counter++;
						OBJECT(SPRITE_RAM + 0x1F80u)->counter++;
						OBJECT(SPRITE_RAM + 0x2280u)->counter++;
						OBJECT(SPRITE_RAM + 0x2580u)->counter++;
					}
				}
			}
		}
	}
	if ((layer_a_scroll_flags & 0x10u) != 0u)
	{
		object = SPRITE_RAM + 0x1C80u;
		carry = check_object_not_ready_for_entry(object);
		if (carry == 0u)
		{
			object = SPRITE_RAM + 0x1F80u;
			carry = check_object_not_ready_for_entry(object);
			if (carry == 0u)
			{
				object = SPRITE_RAM + 0x2280u;
				carry = check_object_not_ready_for_entry(object);
				if (carry == 0u)
				{
					object = SPRITE_RAM + 0x2580u;
					carry = check_object_not_ready_for_entry(object);
					if (carry == 0u)
					{
						player = SPRITE_RAM + 0x1C80u;
						player_spawn_entry_group(player, p_action_id, p_sprite_index, p_result_flags, p_sprite_attributes, p_result_slot, p_found_sprite);
						player = SPRITE_RAM + 0x1F80u;
						player_spawn_entry_group(player, p_action_id, p_sprite_index, p_result_flags, p_sprite_attributes, p_result_slot, p_found_sprite);
						player = SPRITE_RAM + 0x2280u;
						player_spawn_entry_group(player, p_action_id, p_sprite_index, p_result_flags, p_sprite_attributes, p_result_slot, p_found_sprite);
						player = SPRITE_RAM + 0x2580u;
						player_spawn_entry_group(player, p_action_id, p_sprite_index, p_result_flags, p_sprite_attributes, p_result_slot, p_found_sprite);
						layer_a_rate_y = 0x10000u;
						layer_b_rate_y = 0x10000u;
					}
				}
			}
		}
	}
}

/* Returns if the object's flags are zero; otherwise increments its counter, clears the facing bits of
   its health, sets x_speed to 0x200 and spawns its first player group and its follow-up group. */
void player_spawn_entry_group(uint32_t player, uint32_t *p_action_id, uint32_t *p_sprite_index, uint32_t *p_followup_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data_2)
{
	uint32_t ignored_7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, sprite_index = 0;

	if (OBJECT(player)->flags == 0u)
		return;
	OBJECT(player)->counter++;
	OBJECT(player)->health &= 0xFF00u;
	OBJECT(player)->x_speed = 0x200;
	sprite_index = 0xAu;
	player_spawn_first_group(player, &sprite_index, p_sprite_index, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	*p_action_id = 9u;
	player_spawn_followup_group(player, p_action_id, p_sprite_index, p_followup_flags, p_sprite_attributes, &ignored_2, p_active_flag, &ignored_4, p_source_data_2, &ignored_6, &ignored_7);
}

/* Reports in carry whether the object is ready: an inactive object passes, an active one passes only
   when its state is 5, its counter 0x44, layer_a_speed_x is zero and find_object_box_at_point_reverse
   finds a matching sprite at x 0x12C to 0x12E, which it stores as the next slot's target. */
void find_nearest_riding_sprite(uint32_t object, uint32_t *p_result_flags, uint32_t *p_result_distance, uint32_t *p_result_slot, uint32_t *p_found_sprite, uint32_t *p_riding_ready)
{
	uint16_t result_slot = (uint16_t)*p_result_slot;
	uint16_t target_x = 0;

	if (OBJECT(object)->flags == 0u)
		*p_riding_ready = 0u;
	else if (OBJECT(object)->state != 5u || OBJECT(object)->counter != 0x44u || (uint32_t)layer_a_speed_x != 0u)
		*p_riding_ready = 1u;
	else
	{
		target_x = 0xFFF0u;
		result_slot = 8u;
		find_object_box_at_point_reverse(target_x, result_slot, object, p_result_flags, p_result_distance, p_found_sprite, p_riding_ready);
		if (*p_riding_ready == 0u)
			*p_riding_ready = 1u;
		else
		{
			*p_result_flags = *p_result_flags & ~0xF0u;
			if ((uint8_t)*p_result_flags != 0xAu || OBJECT(*p_found_sprite)->sprite_x < 0x12C || OBJECT(*p_found_sprite)->sprite_x > 0x12E)
				*p_riding_ready = 1u;
			else
			{
				OBJECT(object + 0x80u)->target = *p_found_sprite;
				*p_riding_ready = 0u;
			}
		}
	}
	*p_result_slot = (*p_result_slot & 0xFFFF0000u) | result_slot;
}

/* Returns 1 when layer_a_progress has reached 0xC20 or the object is active and not yet in state 5 with
   counter 0x54, otherwise 0. */
uint32_t check_object_not_ready_for_entry(uint32_t object)
{
	if (layer_a_progress >= 0xC20u || (OBJECT(object)->flags != 0u && (OBJECT(object)->state != 5u || OBJECT(object)->counter != 0x54u)))
		return 1u;
	return 0u;
}

/* Applies the mount's speed deltas to four consecutive mount objects in sprite RAM, chaining the
   results. */
uint32_t apply_all_mount_speeds(uint32_t mount_record)
{
	uint32_t object = 0;

	object = SPRITE_RAM + 0x1C80u;
	mount_record = apply_mount_speed_delta(object, mount_record);
	object = SPRITE_RAM + 0x1F80u;
	mount_record = apply_mount_speed_delta(object, mount_record);
	object = SPRITE_RAM + 0x2280u;
	mount_record = apply_mount_speed_delta(object, mount_record);
	object = SPRITE_RAM + 0x2580u;
	return apply_mount_speed_delta(object, mount_record);
}

/* When the player's rider is active and flagged as standing on a carrier (bit 4096 of terrain_flags, or
   in stage 3 bit 0x10 of move_flags), clears that flag and moves the rider by the carrier's speed: x
   unless terrain blocks that side, y always; returns the carrier. */
uint32_t apply_mount_speed_delta(uint32_t object, uint32_t mount_record)
{
	uint32_t zero = 0, negative = 0;
	uint32_t speed_x_delta = 0;
	uint32_t carrier_x_speed_scaled = 0, new_y_fixed = 0, new_x_fixed = 0;

	if (OBJECT(object)->flags == 0u || ((stage_number != 3u || (OBJECT(object)->move_flags & 0x10u) == 0u) && (OBJECT(object)->terrain_flags & 0x1000u) == 0u))
		return mount_record;
	OBJECT(object)->terrain_flags &= 0xEFFFu;
	mount_record = OBJECT(object + 0x80u)->target;
	carrier_x_speed_scaled = (uint32_t)(int16_t)(uint16_t)(OBJECT(mount_record)->link >> 16u) << 8;
	negative = carrier_x_speed_scaled >> 31;
	speed_x_delta = carrier_x_speed_scaled;
	zero = check_object_direction_bit(object, negative);
	if (zero == 0u)
	{
		new_y_fixed = OBJECT(object)->y_fixed + ((uint32_t)(int16_t)(uint16_t)OBJECT(mount_record)->link << 8);
		OBJECT(object)->y_fraction = new_y_fixed;
		OBJECT(object)->y = new_y_fixed >> 16;
		return mount_record;
	}
	if (player_carrier_object != 0u)
	{
		speed_x_delta = (uint16_t)layer_a_moved_x;
		speed_x_delta = (speed_x_delta << 16) | (speed_x_delta >> 16);
	}
	new_x_fixed = OBJECT(object)->x_fixed + speed_x_delta;
	OBJECT(object)->x_fraction = new_x_fixed;
	OBJECT(object)->x = new_x_fixed >> 16;
	new_y_fixed = OBJECT(object)->y_fixed + ((uint32_t)(int16_t)(uint16_t)OBJECT(mount_record)->link << 8);
	OBJECT(object)->y_fraction = new_y_fixed;
	OBJECT(object)->y = new_y_fixed >> 16;
	return mount_record;
}

/* Returns 1 when the terrain flag on the side the rider moves toward is clear: bit 15 of terrain_flags
   when the direction is negative, bit 16,384 otherwise. */
uint32_t check_object_direction_bit(uint32_t object, uint32_t negative)
{
	uint32_t zero = 0;

	if (negative)
	{
		zero = (OBJECT(object)->terrain_flags & 0x8000u) == 0u;
		return zero;
	}
	zero = (OBJECT(object)->terrain_flags & 0x4000u) == 0u;
	return zero;
}

/* Runs the per-rider update-or-spawn routine for each of the four player rider slots, passing the player
   number 0 to 3. */
void update_four_player_riders(uint32_t *p_last_group_index, uint32_t *p_count, uint32_t *p_scroll_state, uint32_t *p_sprite_flags, uint32_t *p_scroll_limit, uint32_t *p_camera_state, uint32_t *p_mount_record)
{
	uint32_t player = 0;

	player = SPRITE_RAM + 0x1C80u;
	*p_last_group_index = 0u;
	update_or_spawn_player_rider(player, p_last_group_index, p_count, p_scroll_state, p_sprite_flags, p_scroll_limit, p_camera_state, p_mount_record);
	player = SPRITE_RAM + 0x1F80u;
	*p_last_group_index = 1u;
	update_or_spawn_player_rider(player, p_last_group_index, p_count, p_scroll_state, p_sprite_flags, p_scroll_limit, p_camera_state, p_mount_record);
	player = SPRITE_RAM + 0x2280u;
	*p_last_group_index = 2u;
	update_or_spawn_player_rider(player, p_last_group_index, p_count, p_scroll_state, p_sprite_flags, p_scroll_limit, p_camera_state, p_mount_record);
	player = SPRITE_RAM + 0x2580u;
	*p_last_group_index = 3u;
	update_or_spawn_player_rider(player, p_last_group_index, p_count, p_scroll_state, p_sprite_flags, p_scroll_limit, p_camera_state, p_mount_record);
}

/* For one of the four player rider slots (spawn_flag is the player number): while the slot is active it
   applies the layer scrolling and velocities chosen by its terrain and move flags and runs the action
   handler for its state; when it is empty and that player's bit is set in players_spawning (with
   rider_wave_lock clear) it fills the slot from the player's record and places and spawns the rider
   according to the stage and scroll flags. */
void update_or_spawn_player_rider(uint32_t player, uint32_t *p_spawn_flag, uint32_t *p_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_flags_out, uint32_t *p_scroll_flags, uint32_t *p_velocity, uint32_t *p_source_data)
{
	uint32_t ignored_11 = 0;
	uint16_t count_3 = 0, kind_x_offset = 0, spawn_x_position = 0, y = 0;
	uint32_t action_table = 0, anchor_object = 0, carrier_object = 0, count = 0, ignored = 0, ignored_10 = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0, kind = 0, kind_and_stage_flags = 0, object = 0, object_2 = 0, shared_anchor_object = 0, source_data = 0, spawn_data_base = 0, spawn_data_table = 0, spawn_y_and_attack_data = 0, sprite_index = 0, y_result = 0;
	uint32_t stack = 0, saved_anchor_object = 0, saved_scroll_flags = 0;
	uint8_t spawn_direction_byte = 0;
	uint16_t slots_remaining = 0, draw_order_flag = 0, carrier_y_position = 0, loop_slots_remaining = 0;

	if (OBJECT(player)->flags != 0u)
	{
		if ((OBJECT(player + 0x80u)->contact_mask & 1u) != 0u)
		{
			OBJECT(player + 0x80u)->contact_mask &= ~8u;
			OBJECT(player + 0x100u)->contact_mask &= ~8u;
			OBJECT(player + 0x180u)->contact_mask &= ~8u;
			OBJECT(player + 0x200u)->contact_mask &= ~8u;
			OBJECT(player + 0x280u)->contact_mask &= ~8u;
			OBJECT(player)->draw_order = OBJECT(player + 0x80u)->draw_order;
		}
		horse_rider_update_dismount_timer(player);
		if (player_carrier_object != 0u && ((uint16_t)OBJECT(player)->x_speed == 0u || (section_flags & 0x80u) == 0u))
		{
			*p_spawn_flag = OBJECT(player)->status;
			if ((*p_spawn_flag & 0x4000u) != 0u && (section_flags & 0x80u) != 0u)
			{
				*p_velocity = apply_object_x_velocity(*p_velocity, player);
				*p_spawn_flag = IN_PAGE(*p_spawn_flag, OBJECT(player)->state);
				action_table = code_table_04fd84_ADDRESS;
				run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &player, &ignored_4, p_source_data, &ignored_5, &ignored_11);
				return;
			}
			if ((*p_spawn_flag & 0x2000u) != 0u)
			{
				*p_velocity = apply_object_x_velocity(*p_velocity, player);
				*p_spawn_flag = IN_PAGE(*p_spawn_flag, OBJECT(player)->state);
				action_table = code_table_04fd84_ADDRESS;
				run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &player, &ignored_4, p_source_data, &ignored_5, &ignored_11);
				return;
			}
			if ((*p_spawn_flag & 0x402u) != 0u)
			{
				*p_spawn_flag = IN_PAGE(*p_spawn_flag, OBJECT(player)->state);
				action_table = code_table_04fd84_ADDRESS;
				run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &player, &ignored_4, p_source_data, &ignored_5, &ignored_11);
				return;
			}
			if ((OBJECT(player)->move_flags & 0x80u) == 0u)
			{
				*p_velocity = apply_object_x_velocity(*p_velocity, player);
				*p_velocity = apply_object_y_velocity(*p_velocity, player);
				*p_spawn_flag = IN_PAGE(*p_spawn_flag, OBJECT(player)->state);
				action_table = code_table_04fd84_ADDRESS;
				run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &player, &ignored_4, p_source_data, &ignored_5, &ignored_11);
				return;
			}
		}
		if ((OBJECT(player)->move_flags & 8u) != 0u)
		{
			*p_velocity = apply_object_y_velocity(*p_velocity, player);
			*p_spawn_flag = IN_PAGE(*p_spawn_flag, OBJECT(player)->state);
			action_table = code_table_04fd84_ADDRESS;
			run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &player, &ignored_4, p_source_data, &ignored_5, &ignored_11);
			return;
		}
		if ((OBJECT(player)->flags & 2u) != 0u)
		{
			*p_velocity = apply_object_x_velocity(*p_velocity, player);
			*p_velocity = apply_object_y_velocity(*p_velocity, player);
			*p_spawn_flag = IN_PAGE(*p_spawn_flag, OBJECT(player)->state);
			action_table = code_table_04fd84_ADDRESS;
			run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &player, &ignored_4, p_source_data, &ignored_5, &ignored_11);
			return;
		}
		if (layer_a_moved_x < 0)
		{
			if ((OBJECT(player)->terrain_flags & 0x8000u) != 0u)
			{
				*p_velocity = apply_object_y_velocity(*p_velocity, player);
				*p_spawn_flag = IN_PAGE(*p_spawn_flag, OBJECT(player)->state);
				action_table = code_table_04fd84_ADDRESS;
				run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &player, &ignored_4, p_source_data, &ignored_5, &ignored_11);
				return;
			}
			*p_velocity = apply_object_x_velocity(*p_velocity, player);
			*p_velocity = apply_object_y_velocity(*p_velocity, player);
			*p_spawn_flag = IN_PAGE(*p_spawn_flag, OBJECT(player)->state);
			action_table = code_table_04fd84_ADDRESS;
			run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &player, &ignored_4, p_source_data, &ignored_5, &ignored_11);
			return;
		}
		if ((OBJECT(player)->terrain_flags & 0x4000u) != 0u)
		{
			*p_velocity = apply_object_y_velocity(*p_velocity, player);
			*p_spawn_flag = IN_PAGE(*p_spawn_flag, OBJECT(player)->state);
			action_table = code_table_04fd84_ADDRESS;
			run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &player, &ignored_4, p_source_data, &ignored_5, &ignored_11);
			return;
		}
		if ((section_flags & 0x80u) != 0u)
		{
			*p_velocity = apply_object_x_velocity(*p_velocity, player);
			*p_velocity = apply_object_y_velocity(*p_velocity, player);
			*p_spawn_flag = IN_PAGE(*p_spawn_flag, OBJECT(player)->state);
			action_table = code_table_04fd84_ADDRESS;
			run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &player, &ignored_4, p_source_data, &ignored_5, &ignored_11);
			return;
		}
		if ((OBJECT(player)->terrain_flags & 0x8000u) == 0u)
			*p_velocity = apply_object_x_velocity(*p_velocity, player);
		*p_velocity = apply_object_y_velocity(*p_velocity, player);
		*p_spawn_flag = IN_PAGE(*p_spawn_flag, OBJECT(player)->state);
		action_table = code_table_04fd84_ADDRESS;
		run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &player, &ignored_4, p_source_data, &ignored_5, &ignored_11);
		return;
	}
	if ((players_spawning & shl32(1u, (int)(*p_spawn_flag))) == 0u || rider_wave_lock != 0u)
		return;
	if ((layer_a_scroll_flags & 0x10u) != 0u)
	{
		object = SPRITE_RAM + 0x1C80u;
		script_arguments = SPRITE_RAM + 0x1C80u;
		*p_count = 3u;
		probe_y_0_15 = 3u;
		do
		{
			if (player != object && OBJECT(object)->flags != 0u)
			{
				return;
			}
			object += 0x300u;
			script_arguments = object;
			slots_remaining = *p_count - 1u;
			*p_count = slots_remaining;
			probe_y_0_15 = *p_count;
		} while (slots_remaining != 0xFFFFu);
	}
	if ((stage_number == 1u || stage_number == 6u) && camera_stopped == 0u && (section_flags & 0x80u) != 0u && (int8_t)horse_dismount_request < 0)
	{
		return;
	}
	kind_and_stage_flags = clear_object_word_fields(player);
	players_spawning &= ~shl32(1u, (int)(*p_spawn_flag));
	OBJECT(player + 0x80u)->y_acceleration = (OBJECT(player + 0x80u)->y_acceleration & 0xFF00u) | (*p_spawn_flag & 0xFFu);
	*p_spawn_flag = (uint16_t)(*p_spawn_flag << 2);
	anchor_object = player_records[*p_spawn_flag / 4u];
	spawn_data_base = mem_read32(anchor_object);
	script_arguments = spawn_data_base;
	anchor_object += 4u;
	spawn_x_position = mem_read16(anchor_object);
	anchor_object += 2u;
	spawn_y_and_attack_data = mem_read16(anchor_object);
	anchor_object += 2u;
	kind = mem_read8(anchor_object);
	anchor_object++;
	kind_and_stage_flags = IN_PAGE(kind_and_stage_flags, mem_read8(anchor_object));
	OBJECT(player)->kind = kind;
	OBJECT(player)->start_ride_state = kind_and_stage_flags;
	kind_and_stage_flags = IN_PAGE(kind_and_stage_flags, stage_number);
	kind_and_stage_flags = (uint16_t)(int8_t)kind_and_stage_flags;
	kind_and_stage_flags = (uint16_t)(kind_and_stage_flags << 1);
	*p_scroll_flags = TABLE16(area_words_06796e, (uint32_t)(int16_t)kind_and_stage_flags);
	spawn_direction_byte = mem_read8(spawn_data_base + 0x10u);
	*p_spawn_flag = spawn_direction_byte;
	anchor_object++;
	if ((int8_t)spawn_direction_byte >= 0)
		mem_write8(spawn_data_base + 0x14u, 4u);
	OBJECT(player)->script_end = mem_read8(spawn_data_base + 0x14u);
	OBJECT(player)->target_angle = mem_read8(spawn_data_base + 0x11u);
	if (boss_encounter_state != 0u)
	{
		OBJECT(player)->state = 5u;
		*p_scroll_flags = *p_scroll_flags & ~8u;
		ground_distance_0_7 = *p_scroll_flags;
		initialise_player_attack_layer(player, anchor_object, &ignored, p_sprite_flags_out, p_scroll_flags, &ignored_2);
		set_mount_x_and_walk_speed(player);
		OBJECT(player)->draw_order = 0x20u;
		OBJECT(player)->status |= 0x8100u;
		*p_spawn_flag = stage_number;
		if (*p_spawn_flag == 2u)
		{
			OBJECT(player)->health &= 0xFF00u;
			if (OBJECT(player)->x >= 0x100u)
				OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | 0x10u;
			rider_spawn_with_facing(player, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
			*p_spawn_flag = (*p_spawn_flag & ~0xFFu) | 0x1Bu;
			if (scene_subsubstep < 6u)
			{
				OBJECT(player)->counter = *p_spawn_flag;
				return;
			}
			*p_spawn_flag = (*p_spawn_flag & ~0xFFu) | 0x23u;
			OBJECT(player)->counter = *p_spawn_flag;
			return;
		}
		if (*p_spawn_flag == 3u)
		{
			*p_spawn_flag = OBJECT(player)->kind;
			*p_spawn_flag = *p_spawn_flag & 3u;
			*p_spawn_flag = (uint16_t)(*p_spawn_flag << 2);
			OBJECT(player)->x = mounted_player_x_by_kind[*p_spawn_flag / 2u];
			OBJECT(player)->y = mounted_player_y_by_kind[*p_spawn_flag / 2u];
			if (featured_object == 0u || OBJECT(featured_object)->state < 4u)
			{
				OBJECT(player)->counter = 0x5Cu;
				player_launch_group(player, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, p_velocity, p_source_data, &ignored_5);
				return;
			}
			OBJECT(player)->counter = 0x1Bu;
			*p_spawn_flag = 0x45u;
			probe_x_8_15 = *p_spawn_flag;
			spawn_rider_group_plain(player, p_spawn_flag, &ignored_9, &ignored, p_sprite_flags_out, &ignored_3, &ignored_2, &ignored_4, &ignored_8, &ignored_5);
			*p_spawn_flag = LINKED(*p_spawn_flag, 0x172u);
			probe_x_8_15 = *p_spawn_flag;
			rider_group_spawn_facing_left(player, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
			return;
		}
		if (*p_spawn_flag != 6u)
		{
			OBJECT(player)->health &= 0xFF00u;
			if (OBJECT(player)->x >= 0x100u)
				OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | 0x10u;
			rider_spawn_with_facing(player, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
			*p_spawn_flag = (*p_spawn_flag & ~0xFFu) | 0x1Bu;
			if (scene_subsubstep < 6u)
			{
				OBJECT(player)->counter = *p_spawn_flag;
				return;
			}
			*p_spawn_flag = (*p_spawn_flag & ~0xFFu) | 0x23u;
			OBJECT(player)->counter = *p_spawn_flag;
			return;
		}
		spawn_data_table = player_rider_goal_x_by_kind_ADDRESS;
		OBJECT(player)->x = player_rider_goal_x_by_kind[OBJECT(player)->kind & 3u];
		OBJECT(player)->y -= 0x14u;
		OBJECT(player + 0x80u)->tile_position = 0xFFF3u;
		count = 0x21u;
		probe_x_8_15 = 0x21u;
		spawn_rider_group_plain(player, &count, p_count, &ignored, p_sprite_flags_out, &spawn_y_and_attack_data, &ignored_2, &ignored_4, &ignored_8, &spawn_data_table);
		rider_group_spawn_facing_right(player, p_spawn_flag, p_sprite_flags, p_sprite_flags_out, &spawn_y_and_attack_data, p_velocity, &ignored_4, p_source_data, &spawn_data_table, &ignored_11);
		OBJECT(player)->counter = 0x41u;
		return;
	}
	draw_order_flag = *p_scroll_flags & 8u;
	*p_scroll_flags = draw_order_flag;
	if (draw_order_flag != 0u)
	{
		OBJECT(player)->draw_order = 8u;
		OBJECT(player)->x = 0x38u;
		spawn_x_position = (uint16_t)(0u - (spawn_x_position - 0x3Cu));
		OBJECT(player)->x += spawn_x_position;
		OBJECT(player + 0x80u)->scroll_speed = spawn_x_position;
		OBJECT(player)->x_speed = 0x400;
		OBJECT(player + 0x80u)->attack = (uint8_t)(spawn_y_and_attack_data >> 8u);
		OBJECT(player + 0x80u)->hit = (uint8_t)spawn_y_and_attack_data;
		spawn_y_and_attack_data = (uint16_t)(spawn_y_and_attack_data + 0x58u);
		OBJECT(player)->y = spawn_y_and_attack_data;
		*p_scroll_flags = *p_scroll_flags | 0x8000u;
		if ((camera_stopped & 1u) != 0u)
		{
			OBJECT(player)->counter = 0x19u;
			OBJECT(player)->state = 5u;
			OBJECT(player)->colour_override = 0u;
			saved_scroll_flags = *p_scroll_flags;
			saved_anchor_object = anchor_object;
			stack = spawn_data_base;
			set_object_scroll_base(player, p_sprite_flags_out, &ignored_6, &ignored_7);
			probe_tile_kind_0_15 = *p_sprite_flags_out;
			source_data = saved_anchor_object;
			script_arguments = stack;
			*p_scroll_flags = saved_scroll_flags & ~8u;
			*p_scroll_flags = *p_scroll_flags | 0x8000u;
			ground_distance_0_7 = *p_scroll_flags;
			initialise_player_attack_layer(player, source_data, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_2);
			count = 0x153u;
			probe_x_8_15 = 0x153u;
			spawn_rider_group_plain(player, &count, p_count, &ignored, p_sprite_flags_out, &spawn_y_and_attack_data, &ignored_2, &ignored_4, &ignored_8, &ignored_5);
			rider_group_spawn_facing_right(player, p_spawn_flag, p_sprite_flags, p_sprite_flags_out, &spawn_y_and_attack_data, p_velocity, &ignored_4, p_source_data, &ignored_5, &ignored_11);
			return;
		}
		if ((section_flags & 0x80u) == 0u)
		{
			OBJECT(player)->colour_override = 0u;
			if ((uint32_t)layer_a_speed_x != 0u)
			{
				ground_distance_0_7 = *p_scroll_flags;
				initialise_player_attack_layer(player, anchor_object, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, p_velocity);
				return;
			}
			OBJECT(player)->counter++;
			OBJECT(player)->x = 0xB8u;
			OBJECT(player)->x += OBJECT(player + 0x80u)->scroll_speed;
			ground_distance_0_7 = *p_scroll_flags;
			initialise_player_attack_layer(player, anchor_object, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, p_velocity);
			return;
		}
		if ((int8_t)horse_dismount_request >= 0)
		{
			OBJECT(player)->colour_override = 0u;
			OBJECT(player)->state = 5u;
			OBJECT(player)->counter = 0xDu;
			set_object_default_direction(player);
			*p_scroll_flags = *p_scroll_flags | 0x8000u;
			ground_distance_0_7 = *p_scroll_flags;
			initialise_player_attack_layer(player, anchor_object, &ignored, p_sprite_flags_out, p_scroll_flags, &ignored_2);
			initialize_object_position(player);
			sprite_index = 0x513Eu;
			player_spawn_group_mirrored(player, &sprite_index, p_count, p_sprite_flags_out, &ignored_5);
			*p_spawn_flag = 0x1120101u;
			probe_x_8_15 = 0x1120101u;
			rider_group_spawn_with_direction(player, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5, &ignored_11);
			OBJECT(player)->x_speed = 0;
			OBJECT(player)->x = OBJECT(player + 0x80u)->rest_y;
			return;
		}
		OBJECT(player)->colour_override = 0u;
		OBJECT(player)->state = 5u;
		OBJECT(player)->counter = 0x2Du;
		set_object_default_direction(player);
		*p_scroll_flags = *p_scroll_flags | 0x8000u;
		*p_scroll_flags = *p_scroll_flags & ~8u;
		ground_distance_0_7 = *p_scroll_flags;
		initialise_player_attack_layer(player, anchor_object, &ignored, p_sprite_flags_out, p_scroll_flags, &ignored_2);
		rider_spawn_with_facing(player, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
		OBJECT(player + 0x80u)->scroll_offset = 8u;
		OBJECT(player)->x_speed = 0;
		OBJECT(player)->y = 0x38u;
		stack = nearby_player;
		*p_spawn_flag = (*p_spawn_flag & ~0xFFu) | OBJECT(player)->kind;
		*p_spawn_flag = *p_spawn_flag & ~0xFFFCu;
		*p_spawn_flag = (*p_spawn_flag & ~0xFFFFu) | (uint16_t)(*p_spawn_flag << 1);
		*p_spawn_flag = (*p_spawn_flag & ~0xFFFFu) | mem_read16(stack + (uint16_t)*p_spawn_flag);
		OBJECT(player)->x = *p_spawn_flag;
		return;
	}
	if (stage_number == 3u)
	{
		OBJECT(player)->draw_order = 8u;
		*p_scroll_flags = *p_scroll_flags | 0x8000u;
		OBJECT(player)->counter = 0x19u;
		OBJECT(player)->state = 5u;
		OBJECT(player)->colour_override = 0u;
		saved_scroll_flags = *p_scroll_flags;
		saved_anchor_object = anchor_object;
		stack = spawn_data_base;
		set_object_scroll_base(player, p_sprite_flags_out, &ignored_6, &ignored_7);
		probe_tile_kind_0_15 = *p_sprite_flags_out;
		source_data = saved_anchor_object;
		script_arguments = stack;
		*p_scroll_flags = saved_scroll_flags & ~8u;
		*p_scroll_flags = *p_scroll_flags | 0x8000u;
		ground_distance_0_7 = *p_scroll_flags;
		initialise_player_attack_layer(player, source_data, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_2);
		count = 0x153u;
		probe_x_8_15 = 0x153u;
		spawn_rider_group_plain(player, &count, p_count, &ignored, p_sprite_flags_out, &spawn_y_and_attack_data, &ignored_2, &ignored_4, &ignored_8, &ignored_5);
		rider_group_spawn_facing_right(player, p_spawn_flag, p_sprite_flags, p_sprite_flags_out, &spawn_y_and_attack_data, p_velocity, &ignored_4, p_source_data, &ignored_5, &ignored_11);
		return;
	}
	y = 0xE0u;
	OBJECT(player)->colour_override = 1u;
	OBJECT(player)->draw_order = 0x10u;
	if (camera_stopped != 0u || player_carrier_object == 0u)
	{
		spawn_x_position += 0x38u;
		*p_spawn_flag = 0u;
		if ((scroll_direction_flags & 1u) != 0u)
		{
			spawn_x_position = (uint16_t)(0u - (spawn_x_position - 0x138u));
			*p_spawn_flag = (uint8_t)(*p_spawn_flag + 1u);
		}
		spawn_x_position += 0x60u;
	}
	else
	{
		carrier_object = player_carrier_object;
		*p_source_data = player_carrier_x_offsets_ADDRESS;
		spawn_x_position = (uint16_t)((int8_t)TABLE8(player_carrier_x_offsets, (uint32_t)(int16_t)IN_PAGE(spawn_x_position, OBJECT(player)->kind)) + OBJECT(carrier_object)->x);
		carrier_y_position = OBJECT(carrier_object)->y + 0x20u;
		y = carrier_y_position;
		if ((int16_t)carrier_y_position < 0 || y < 0x20u)
			y = 0xE0u;
	}
	OBJECT(player)->x = spawn_x_position;
	OBJECT(player)->y = y;
	OBJECT(player)->state = 2u;
	OBJECT(player)->animation = 1u;
	OBJECT(player)->countdown_byte = 0x28u;
	OBJECT(player)->directions = 1u;
	OBJECT(player + 0x80u)->y_fraction = 0x78u;
	ground_distance_0_7 = *p_scroll_flags;
	initialise_player_attack_variant(*p_spawn_flag, player, anchor_object, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, p_velocity);
	if ((camera_stopped & 1u) != 0u)
	{
		if (boss_active == 0u)
		{
			ground_distance_0_7 = *p_scroll_flags;
			return;
		}
		OBJECT(player)->animation = 0u;
		reset_player_after_spawn(player, &ignored_10, p_count, &ignored, p_sprite_flags_out, &ignored_2, &ignored_8, &ignored_5);
		compute_direction_table_values(player, &ignored_10, &y_result);
		OBJECT(player)->x = y_result;
		set_horse_y_from_stage_table(player);
		spawn_mounted_player_group_facing(player, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_velocity, p_source_data, &ignored_5);
		OBJECT(player)->x_speed = 0;
		OBJECT(player + 0x80u)->tile_position = 0xFFDFu;
		OBJECT(player + 0x80u)->scroll_offset = 8u;
		OBJECT(player)->counter = 0x18u;
		ground_distance_0_7 = *p_scroll_flags;
		return;
	}
	if ((layer_a_scroll_flags & 0x10u) != 0u)
	{
		shared_anchor_object = shared_object;
		OBJECT(player)->x = ((OBJECT(player)->kind & 3u) << 3) + OBJECT(shared_anchor_object)->x - 0x20u;
		OBJECT(player)->y = OBJECT(shared_anchor_object)->y - 0x28u;
		OBJECT(player + 0x80u)->x_acceleration = (OBJECT(player + 0x80u)->x_acceleration & 0xFFu) | 0x200u;
		OBJECT(player)->state = 5u;
		OBJECT(player)->counter = 0x54u;
		OBJECT(player)->animation = 0u;
		OBJECT(player + 0x80u)->link &= 0x80FFFFFFu;
		OBJECT(player)->mode = 0u;
		OBJECT(player)->status &= 0x9379u;
		rider_spawn_with_facing(player, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
		ground_distance_0_7 = *p_scroll_flags;
		return;
	}
	if ((layer_a_scroll_flags & 0x20u) == 0u)
	{
		ground_distance_0_7 = *p_scroll_flags;
		return;
	}
	if ((uint32_t)layer_a_speed_x == 0u)
	{
		object_2 = SPRITE_RAM + 0x1C80u;
		count_3 = 3u;
		for (;;)
		{
			if (object_2 == player || OBJECT(object_2)->flags == 0u || OBJECT(object_2)->state != 5u || OBJECT(object_2)->counter < 0x44u)
			{
				loop_slots_remaining = count_3 - 1u;
				count_3 = loop_slots_remaining;
				object_2 += 0x300u;
				if (loop_slots_remaining == 0xFFFFu)
					break;
				continue;
			}
			OBJECT(player + 0x80u)->x_acceleration = (OBJECT(player + 0x80u)->x_acceleration & 0xFFu) | 0x100u;
			OBJECT(player)->state = 5u;
			if (OBJECT(object_2)->counter < 0x46u)
			{
				OBJECT(player)->counter = OBJECT(object_2)->counter;
				OBJECT(player)->x = ((OBJECT(player)->kind & 3u) << 4) + 0x668u - layer_a_progress + 0x1A0u;
				OBJECT(player)->y = 0x58u;
				OBJECT(player)->flags |= 2u;
				rider_spawn_with_facing(player, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
				ground_distance_0_7 = *p_scroll_flags;
				return;
			}
			if (OBJECT(object_2)->counter >= 0x48u)
			{
				OBJECT(player)->x = ((uint32_t)(int8_t)(OBJECT(player)->kind - OBJECT(object_2)->kind) << 4) + OBJECT(object_2)->x;
				OBJECT(player)->y = OBJECT(object_2)->y;
				object = OBJECT(object_2 + 0x80u)->target;
				OBJECT(player + 0x80u)->link = (OBJECT(player + 0x80u)->link & 0xFFFF00FFu) | ((OBJECT(player)->x - OBJECT(object)->sprite_x & 0xFFu) << 8u);
				OBJECT(player + 0x80u)->link = (OBJECT(player + 0x80u)->link & 0xFFFFFF00u) | (OBJECT(player)->y - OBJECT(object)->sprite_y & 0xFFu);
			}
			else
			{
				object = OBJECT(object_2 + 0x80u)->target;
				OBJECT(player)->y = OBJECT(object)->sprite_y + 0x21u;
				OBJECT(player + 0x80u)->link = (OBJECT(player + 0x80u)->link & 0xFFFFFF00u) | 0x21u;
				kind_x_offset = (uint16_t)(((OBJECT(player)->kind & 3u) << 4) - 0x10u);
				OBJECT(player)->x = OBJECT(object)->sprite_x + kind_x_offset;
				OBJECT(player + 0x80u)->link = (OBJECT(player + 0x80u)->link & 0xFFFF00FFu) | ((kind_x_offset & 0xFFu) << 8u);
			}
			OBJECT(player + 0x80u)->target = object;
			OBJECT(player)->flags |= 2u;
			OBJECT(player)->counter = 0x49u;
			rider_spawn_with_facing(player, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
			script_arguments = object;
			ground_distance_0_7 = *p_scroll_flags;
			return;
		}
		OBJECT(player)->x = ((OBJECT(player)->kind & 3u) << 4) + 0x5C0u - layer_a_progress + 0x1A0u;
		OBJECT(player)->y = 0x58u;
		OBJECT(player + 0x80u)->x_acceleration = (OBJECT(player + 0x80u)->x_acceleration & 0xFFu) | 0x100u;
		rider_spawn_with_facing(player, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
		ground_distance_0_7 = *p_scroll_flags;
		return;
	}
	OBJECT(player)->x = ((OBJECT(player)->kind & 3u) << 4) + 0x5C0u - layer_a_progress + 0x1A0u;
	OBJECT(player)->y = 0x58u;
	OBJECT(player + 0x80u)->x_acceleration = (OBJECT(player + 0x80u)->x_acceleration & 0xFFu) | 0x100u;
	rider_spawn_with_facing(player, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
	ground_distance_0_7 = *p_scroll_flags;
}

/* When bit 0x10 of the object's flags is set, subtracts layer A's horizontal movement from its x (layer
   B's when bit 0x20 is set) and returns the delta applied. */
uint32_t apply_object_x_velocity(uint32_t delta, uint32_t object)
{
	if ((OBJECT(object)->flags & 0x10u) == 0u)
		return delta;
	if ((OBJECT(object)->flags & 0x20u) == 0u)
	{
		delta = (delta & ~0xFFFFu) | (uint16_t)layer_a_moved_x;
		delta = (delta & ~0xFFFFu) | (uint16_t)(0u - delta);
		OBJECT(object)->x += delta;
		return delta;
	}
	delta = (delta & ~0xFFFFu) | layer_b_moved_x;
	delta = (delta & ~0xFFFFu) | (uint16_t)(0u - delta);
	OBJECT(object)->x += delta;
	return delta;
}

/* When bit 0x10 of the object's flags is set, adds layer A's vertical movement to its y (layer B's when
   bit 0x20 is set) and returns the delta applied. */
uint32_t apply_object_y_velocity(uint32_t delta, uint32_t object)
{
	if ((OBJECT(object)->flags & 0x10u) == 0u)
		return delta;
	if ((OBJECT(object)->flags & 0x20u) != 0u)
	{
		delta = (delta & ~0xFFFFu) | layer_b_moved_y;
		OBJECT(object)->y += delta;
		return delta;
	}
	delta = (delta & ~0xFFFFu) | layer_a_moved_y;
	OBJECT(object)->y += delta;
	return delta;
}

/* Calls update_horse_rider_slot for each of the four player slots, passing the player number 0 to 3. */
void update_player_horse_rider_slots(uint32_t *p_slot_count, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_animation_link, uint32_t *p_animation_flags, uint32_t *p_speed, uint32_t *p_object_slot)
{
	uint32_t sprite_slot = 0;

	sprite_slot = SPRITE_RAM + 0x1C80u;
	*p_slot_count = 0u;
	update_horse_rider_slot(sprite_slot, p_slot_count, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_speed, p_object_slot);
	sprite_slot = SPRITE_RAM + 0x1F80u;
	*p_slot_count = 1u;
	update_horse_rider_slot(sprite_slot, p_slot_count, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_speed, p_object_slot);
	sprite_slot = SPRITE_RAM + 0x2280u;
	*p_slot_count = 2u;
	update_horse_rider_slot(sprite_slot, p_slot_count, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_speed, p_object_slot);
	sprite_slot = SPRITE_RAM + 0x2580u;
	*p_slot_count = 3u;
	update_horse_rider_slot(sprite_slot, p_slot_count, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_speed, p_object_slot);
}

/* Updates one horse rider player sprite slot, either advancing an active rider or initialising a new one
   from the player record and spawning its player group. */
void update_horse_rider_slot(uint32_t sprite_slot, uint32_t *p_slot_index, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_animation_link, uint32_t *p_animation_flags, uint32_t *p_speed, uint32_t *p_object_slot)
{
	uint32_t ignored_6 = 0;
	uint8_t kind = 0;
	uint32_t action_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, player_data_pointer = 0, player_script_record = 0, spawn_record = 0;

	if ((OBJECT(sprite_slot)->contact_mask & 1u) != 0u)
		return;
	if (OBJECT(sprite_slot)->flags != 0u)
	{
		horse_rider_update_dismount_timer(sprite_slot);
		*p_speed = apply_object_x_velocity(*p_speed, sprite_slot);
		*p_speed = apply_object_y_velocity(*p_speed, sprite_slot);
		*p_slot_index = OBJECT(sprite_slot)->state;
		action_table = code_table_04ff40_ADDRESS;
		run_object_action_dispatch(action_table, p_slot_index, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, &ignored_3, p_speed, &sprite_slot, &ignored_4, p_object_slot, &ignored_5, &ignored_6);
		return;
	}
	*p_animation_flags = clear_object_word_fields(sprite_slot);
	if ((players_spawning & shl32(1u, (int)(*p_slot_index))) == 0u || rider_wave_lock != 0u)
	{
		return;
	}
	OBJECT(sprite_slot + 0x80u)->y_acceleration = (OBJECT(sprite_slot + 0x80u)->y_acceleration & 0xFF00u) | (*p_slot_index & 0xFFu);
	spawn_record = player_rider_slot_spawn_records[*p_slot_index & 0x3FFFu];
	if (mem_read8(spawn_record + 0x10u) == 0u)
	{
		mem_write8(spawn_record + 0x10u, 0x81u);
		mem_write8(spawn_record + 0x14u, 4u);
	}
	players_spawning &= ~shl32(1u, (int)(*p_slot_index));
	player_data_pointer = player_records[*p_slot_index & 0x3FFFu];
	player_script_record = mem_read32(player_data_pointer);
	script_arguments = player_script_record;
	player_data_pointer += 8u;
	kind = mem_read8(player_data_pointer);
	player_data_pointer++;
	*p_animation_flags = IN_PAGE(*p_animation_flags, mem_read8(player_data_pointer));
	OBJECT(sprite_slot)->kind = kind;
	OBJECT(sprite_slot)->start_ride_state = *p_animation_flags;
	*p_animation_flags = IN_PAGE(*p_animation_flags, stage_number);
	*p_animation_flags = (uint16_t)(int8_t)*p_animation_flags;
	*p_animation_flags = (uint16_t)(*p_animation_flags << 1);
	*p_animation_flags = TABLE16(area_words_06796e, (uint32_t)(int16_t)*p_animation_flags);
	ground_distance_0_7 = *p_animation_flags;
	player_data_pointer++;
	if ((int8_t)mem_read8(player_script_record + 0x10u) >= 0)
		mem_write8(player_script_record + 0x14u, 4u);
	OBJECT(sprite_slot)->script_end = mem_read8(player_script_record + 0x14u);
	OBJECT(sprite_slot)->target_angle = mem_read8(player_script_record + 0x11u);
	OBJECT(sprite_slot)->state = 3u;
	initialise_player_attack_layer(sprite_slot, player_data_pointer, &ignored, p_animation_link, p_animation_flags, &ignored_2);
	set_mount_x_and_walk_speed(sprite_slot);
	rider_spawn_with_facing(sprite_slot, p_slot_index, p_sprite_index, p_sprite_attributes, p_animation_link, &ignored_3, p_speed, &ignored_4, p_object_slot, &ignored_5);
	OBJECT(sprite_slot)->draw_order = 0x20u;
	OBJECT(sprite_slot)->status |= 0x8100u;
	*p_slot_index = set_facing_and_state_by_x(*p_slot_index, sprite_slot);
	horse_rider_reset_animations(sprite_slot);
}

/* Sets the object's x from the stage's table entry for its kind (low two bits), mirrored in stage 5,
   then sets its horse walking speed. */
void set_mount_x_and_walk_speed(uint32_t object)
{
	uint32_t x = 0;

	x = HORSE_X_BY_KIND(horse_x_tables[stage_number] + (OBJECT(object)->kind & 3u) * 0x2u);
	x = mirror_spawn_x_in_stage_five(x);
	OBJECT(object)->x = x;
	set_horse_y_from_stage_table(object);
}

/* When horse_dismount_request is set it spawns the attack group; otherwise it dispatches on the object's
   counter value (0 to 5) to the entrance screen check, speed reset, dismount, update-or-spawn group,
   entrance sequence or group countdown handler. */
void run_horse_rider_state_handler(uint32_t *p_state, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_animation_link, uint32_t *p_animation_flags, uint32_t *p_carry_value, uint32_t *p_speed, uint32_t *p_object, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	if (horse_dismount_request != 0u)
	{
		player_start_dismount_line_up(p_state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, p_object, p_source_data, p_object_slot, p_source_data_2, p_carry);
		return;
	}
	*p_state = IN_PAGE(*p_state, OBJECT(*p_object)->counter);
	*p_state = LINKED(*p_state, (uint16_t)(*p_state << 2));
	switch ((uint16_t)*p_state)
	{
	case 4:
		reset_horse_rider_speeds(*p_object, p_state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, p_source_data, p_object_slot, p_source_data_2, p_carry);
		return;
	case 8:
		dismount_horse_rider(*p_object, p_state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, p_source_data, p_object_slot, p_source_data_2, p_carry);
		return;
	case 12:
		player_update_or_spawn_group(*p_object, p_state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, p_source_data, p_object_slot, p_source_data_2, p_carry);
		return;
	case 16:
		probe_x_8_15 = *p_state;
		player_entrance_sequence(p_state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, p_object, p_source_data, p_object_slot, p_source_data_2, p_carry);
		return;
	case 20:
		probe_x_8_15 = *p_state;
		player_group_countdown(p_state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, p_object, p_source_data, p_object_slot, p_source_data_2, p_carry);
		return;
	case 0:
		player_entrance_screen_check(p_state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, p_object, p_source_data, p_object_slot, p_source_data_2, p_carry);
		return;
	}
}

/* Zeroes the object's x and y acceleration and speed, then spawns its player groups through
   player_spawn_group_and_update. */
void reset_horse_rider_speeds(uint32_t object, uint32_t *p_state, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_animation_link, uint32_t *p_animation_flags, uint32_t *p_carry_value, uint32_t *p_speed, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	player_spawn_group_and_update(object, p_state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, p_source_data, p_object_slot, p_source_data_2, p_carry);
}

/* Counts down the dismount timer; when it reaches one the rider dismounts, resets animations, spawns the
   dismounted sprite groups, and advances to the next state. */
void dismount_horse_rider(uint32_t object, uint32_t *p_state, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_animation_link, uint32_t *p_animation_flags, uint32_t *p_carry_value, uint32_t *p_speed, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(object)->delay_byte;
	OBJECT(object)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
	{
		player_spawn_wave_group(*p_state, *p_sprite_index, object, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_source_data, p_object_slot, p_source_data_2);
		update_object_screen_x_clamped(object, p_state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, p_object_slot, p_carry);
		return;
	}
	horse_rider_reset_animations(object);
	*p_state = (*p_state & ~0xFFFFu) | 0x5B5Du;
	player_spawn_group_mirrored(object, p_state, p_sprite_index, p_animation_link, &ignored);
	*p_state = (*p_state & ~0xFFFFu) | 0x5C48u;
	if (stage_number == 6u)
		*p_state = (*p_state & ~0xFFFFu) | 0x7473u;
	player_spawn_followup_mirrored(object, p_state, p_sprite_index, p_sprite_attributes, p_animation_link, p_speed, &ignored_2, p_source_data_2);
	OBJECT(object)->counter++;
	player_spawn_wave_group(*p_state, *p_sprite_index, object, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_source_data, p_object_slot, p_source_data_2);
	update_object_screen_x_clamped(object, p_state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, p_object_slot, p_carry);
}

/* Updates the player when its group is already active, otherwise spawns the player group first and then
   updates it. */
void player_update_or_spawn_group(uint32_t player, uint32_t *p_screen_x, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_sprite_attributes, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_speed_offset, uint32_t *p_camera_table, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_carry)
{
	if ((uint8_t)(OBJECT(player)->health >> 8u) != 0u)
	{
		player_spawn_wave_group(*p_screen_x, *p_sprite_flags, player, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_camera_table, p_sprite_data, p_source_data);
		update_object_screen_x_clamped(player, p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_sprite_data, p_carry);
		return;
	}
	player_spawn_group_and_update(player, p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_camera_table, p_sprite_data, p_source_data, p_carry);
}

/* Spawns the player's sprite groups with direction and mirror, sets the group timer, then updates the
   player's screen position. */
void player_spawn_group_and_update(uint32_t player, uint32_t *p_screen_x, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_sprite_attributes, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_speed_offset, uint32_t *p_camera_table, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_carry)
{
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, spawn_config_word = 0;

	OBJECT(player)->delay_byte = 0x18u;
	count = 0x12C00CAu;
	probe_x_8_15 = 0x12C00CAu;
	spawn_player_group_with_flip(player, &count, &ignored, p_sprite_attributes, p_source_data);
	spawn_config_word = 0x1120101u;
	if (stage_number == 6u)
		spawn_config_word = 0x190018Fu;
	probe_x_8_15 = spawn_config_word;
	rider_group_spawn_with_direction(player, &spawn_config_word, p_sprite_flags, p_tile_value, p_sprite_attributes, p_screen_y, p_speed_offset, &ignored_2, &ignored_3, p_source_data, p_carry);
	OBJECT(player)->counter++;
	player_spawn_wave_group(spawn_config_word, *p_sprite_flags, player, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_camera_table, p_sprite_data, p_source_data);
	update_object_screen_x_clamped(player, p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_sprite_data, p_carry);
}

/* Checks the player group timer and sprite slots; when the group is ready, spawns the player entrance,
   sets the camera, and updates the player. */
void player_entrance_sequence(uint32_t *p_screen_x, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_sprite_attributes, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_speed_offset, uint32_t *p_player, uint32_t *p_camera_table, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_carry)
{
	uint32_t camera_axis_index = 0, count = 0, group_spawn_word = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, object = 0, register_address = 0, sprite_index = 0;
	uint8_t delay_byte = 0;
	uint16_t remaining_slots = 0;

	if (OBJECT(*p_player)->delay_byte != 0u)
	{
		delay_byte = OBJECT(*p_player)->delay_byte;
		OBJECT(*p_player)->delay_byte = delay_byte - 1u;
		if (delay_byte != 1u)
		{
			update_player_scroll_layer(p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_player, &ignored_3, &ignored_4, p_source_data, p_carry);
			player_spawn_wave_group(*p_screen_x, *p_sprite_flags, *p_player, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_camera_table, p_sprite_data, p_source_data);
			update_object_screen_x_clamped(*p_player, p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_sprite_data, p_carry);
			return;
		}
	}
	object = SPRITE_RAM + 0x1C80u;
	count = 3u;
	probe_x_8_15 = 3u;
	do
	{
		if (object != *p_player && OBJECT(object)->flags != 0u && OBJECT(object)->state == 0u && (OBJECT(object)->counter < 4u || (OBJECT(object)->counter == 4u && OBJECT(object)->delay_byte != 0u)))
		{
			update_player_scroll_layer(&count, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_player, &ignored_3, &ignored_4, p_source_data, p_carry);
			player_spawn_wave_group(count, *p_sprite_flags, *p_player, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_camera_table, p_sprite_data, p_source_data);
			update_object_screen_x_clamped(*p_player, p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_sprite_data, p_carry);
			return;
		}
		remaining_slots = count - 1u;
		count = remaining_slots;
		probe_x_8_15 = count;
		object += 0x300u;
	} while (remaining_slots != 0xFFFFu);
	set_sprite_priority_flags(*p_player);
	sprite_index = 0x4B3Du;
	player_spawn_group_mirrored(*p_player, &sprite_index, p_sprite_flags, p_sprite_attributes, p_source_data);
	group_spawn_word = 0x1120101u;
	probe_x_8_15 = 0x1120101u;
	rider_group_spawn_with_direction(*p_player, &group_spawn_word, &ignored, p_tile_value, p_sprite_attributes, p_screen_y, &ignored_2, &ignored_3, &ignored_4, p_source_data, p_carry);
	spawn_player_shot_type_a(*p_player, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, &ignored_2, p_source_data);
	register_address = layer_a_scroll_flags_ADDRESS;
	camera_axis_index = 0u;
	set_camera_axis_table(camera_axis_index, register_address);
	if (stage_number == 6u)
	{
		register_address = layer_b_scroll_flags_ADDRESS;
		camera_axis_index = 1u;
		set_camera_axis_table(camera_axis_index, register_address);
	}
	OBJECT(*p_player)->delay_byte = 0x30u;
	OBJECT(*p_player)->counter++;
	OBJECT(*p_player + 0x80u)->tile_position = 0xFFDFu;
	OBJECT(*p_player + 0x80u)->scroll_offset = 0x18u;
	OBJECT(*p_player)->ride_state = OBJECT(*p_player)->start_ride_state;
	update_player_scroll_layer(&group_spawn_word, &camera_axis_index, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_player, &ignored_3, &ignored_4, p_source_data, p_carry);
	player_spawn_wave_group(group_spawn_word, camera_axis_index, *p_player, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_camera_table, p_sprite_data, p_source_data);
	update_object_screen_x_clamped(*p_player, p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_sprite_data, p_carry);
}

/* Decrements the player group timer; while it is positive the player is updated, and when it reaches one
   the player group is re-initialised. */
void player_group_countdown(uint32_t *p_screen_x, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_sprite_attributes, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_speed_offset, uint32_t *p_player, uint32_t *p_camera_table, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_carry)
{
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(*p_player)->delay_byte;
	OBJECT(*p_player)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
	{
		update_player_scroll_layer(p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_player, &ignored, &ignored_2, p_source_data, p_carry);
		player_spawn_wave_group(*p_screen_x, *p_sprite_flags, *p_player, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_camera_table, p_sprite_data, p_source_data);
		update_object_screen_x_clamped(*p_player, p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_sprite_data, p_carry);
		return;
	}
	OBJECT(*p_player)->counter = 0u;
	player_set_entry_window(p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_player, p_camera_table, p_sprite_data, p_source_data, p_carry);
}

/* Checks the player's screen boundary and a free sprite slot; when both pass, spawns the player entrance
   group, sets the camera, and updates the player. */
void player_entrance_screen_check(uint32_t *p_screen_x, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_sprite_attributes, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_speed_offset, uint32_t *p_player, uint32_t *p_camera_table, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_carry)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, sprite_index = 0;

	*p_screen_y = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	*p_speed_offset = (*p_speed_offset & ~0xFFFFu) | OBJECT(*p_player + 0x80u)->tile_position;
	check_screen_boundary(*p_player, p_tile_value, p_threshold, p_screen_y, p_speed_offset, p_carry);
	probe_tile_number_8_15 = *p_tile_value;
	*p_tile_value = (*p_tile_value & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	OBJECT(*p_player)->terrain_flags = *p_tile_value;
	check_sprite_slot_free(*p_player, p_screen_x, p_carry);
	if (*p_carry == 0u)
	{
		sprite_index = 0x513Eu;
		player_spawn_group_mirrored(*p_player, &sprite_index, p_sprite_flags, p_sprite_attributes, p_source_data);
		*p_screen_x = 0x1120101u;
		probe_x_8_15 = 0x1120101u;
		rider_group_spawn_with_direction(*p_player, p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_screen_y, &ignored, &ignored_2, &ignored_3, p_source_data, p_carry);
		spawn_player_shot_type_a(*p_player, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, &ignored, p_source_data);
		OBJECT(*p_player + 0x80u)->tile_position = 0xFFDFu;
		OBJECT(*p_player + 0x80u)->scroll_offset = 0x18u;
		OBJECT(*p_player)->ride_state = OBJECT(*p_player)->start_ride_state;
		layer_a_speed_x = 0x40000;
		player_set_entry_window(p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_player, p_camera_table, p_sprite_data, p_source_data, p_carry);
	}
}

/* Sets the object's hit box (width 8, height 6, offsets 0 and 0x2C), saves its y as the next slot's
   rest_y, advances the state, then updates its scroll layer, wave group and clamped screen x. */
void player_set_entry_window(uint32_t *p_scroll_x, uint32_t *p_screen_x, uint32_t *p_sprite_data, uint32_t *p_speed_offset, uint32_t *p_new_screen_x, uint32_t *p_sprite_y_low, uint32_t *p_sprite_y_high, uint32_t *p_player, uint32_t *p_spawn_flags, uint32_t *p_linked_object, uint32_t *p_source_data, uint32_t *p_carry)
{
	uint32_t ignored = 0, ignored_2 = 0;

	OBJECT(*p_player)->box_width = 8u;
	OBJECT(*p_player)->box_height = 6u;
	OBJECT(*p_player)->box_offset_x = 0;
	OBJECT(*p_player)->box_offset_y = 0x2C;
	OBJECT(*p_player + 0x80u)->rest_y = OBJECT(*p_player)->y;
	OBJECT(*p_player)->state++;
	update_player_scroll_layer(p_scroll_x, p_screen_x, p_sprite_data, p_speed_offset, p_new_screen_x, p_sprite_y_low, p_sprite_y_high, p_player, &ignored, &ignored_2, p_source_data, p_carry);
	player_spawn_wave_group(*p_scroll_x, *p_screen_x, *p_player, p_sprite_data, p_speed_offset, p_new_screen_x, p_sprite_y_low, p_spawn_flags, p_linked_object, p_source_data);
	update_object_screen_x_clamped(*p_player, p_scroll_x, p_screen_x, p_sprite_data, p_speed_offset, p_new_screen_x, p_sprite_y_low, p_sprite_y_high, p_linked_object, p_carry);
}

/* Walks the four player slots comparing them with the object; reports in carry 1 when it reaches a slot
   other than the object while the object's state is 0 and its counter is non-zero, otherwise 0. */
void check_sprite_slot_free(uint32_t object, uint32_t *p_count, uint32_t *p_slot_occupied)
{
	uint32_t sprite_cursor = 0;
	uint16_t remaining_slots = 0;

	sprite_cursor = SPRITE_RAM + 0x1C80u;
	*p_count = 3u;
	while (sprite_cursor == object || OBJECT(object)->state != 0u || OBJECT(object)->counter == 0u)
	{
		sprite_cursor += 0x300u;
		remaining_slots = *p_count - 1u;
		*p_count = remaining_slots;
		if (remaining_slots == 0xFFFFu)
		{
			*p_slot_occupied = 0u;
			probe_x_8_15 = *p_count;
			return;
		}
	}
	*p_slot_occupied = 1u;
	probe_x_8_15 = *p_count;
}

/* When horse_dismount_request is set it spawns the attack group; otherwise it updates the scroll layer,
   dispatches the state handler and wave group, then puts the object in state 3 with zero x_speed once
   bit 8192 of terrain_flags is set or its x has passed 0xB8 beyond the next slot's scroll_speed. */
void player_update_state(uint32_t *p_sub_state, uint32_t *p_screen_x, uint32_t *p_sprite_data, uint32_t *p_speed_offset, uint32_t *p_new_screen_x, uint32_t *p_sprite_y_low, uint32_t *p_timer_value, uint32_t *p_player, uint32_t *p_spawn_flags, uint32_t *p_linked_object, uint32_t *p_source_data, uint32_t *p_carry)
{
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t x_2 = 0;

	if (horse_dismount_request != 0u)
	{
		player_start_dismount_line_up(p_sub_state, p_screen_x, p_sprite_data, p_speed_offset, p_new_screen_x, p_sprite_y_low, p_timer_value, p_player, p_spawn_flags, p_linked_object, p_source_data, p_carry);
		return;
	}
	update_player_scroll_layer(&ignored, p_screen_x, p_sprite_data, p_speed_offset, p_new_screen_x, p_sprite_y_low, p_timer_value, p_player, &ignored_2, p_linked_object, p_source_data, p_carry);
	player_dispatch_state_handler(*p_player, p_sub_state, p_screen_x, p_sprite_data, p_speed_offset, p_new_screen_x, p_timer_value, p_linked_object, p_source_data);
	player_spawn_wave_group(*p_sub_state, *p_screen_x, *p_player, p_sprite_data, p_speed_offset, p_new_screen_x, p_sprite_y_low, p_spawn_flags, p_linked_object, p_source_data);
	update_object_screen_x_clamped(*p_player, p_sub_state, p_screen_x, p_sprite_data, p_speed_offset, p_new_screen_x, p_sprite_y_low, p_timer_value, p_linked_object, p_carry);
	*p_carry = 0u;
	if ((int16_t)OBJECT(*p_player)->x < 0)
	{
		return;
	}
	if ((OBJECT(*p_player)->terrain_flags & 0x2000u) == 0u)
	{
		*p_timer_value = (*p_timer_value & ~0xFFFFu) | (uint16_t)OBJECT(*p_player + 0x80u)->scroll_speed;
		*p_timer_value = (*p_timer_value & ~0xFFFFu) | (uint16_t)(*p_timer_value + 0xB8u);
		x_2 = OBJECT(*p_player)->x;
		*p_carry = (uint16_t)*p_timer_value < x_2;
		if (x_2 < (uint16_t)*p_timer_value)
		{
			return;
		}
	}
	OBJECT(*p_player)->terrain_flags &= 0xDFFFu;
	OBJECT(*p_player)->status &= 0x7FFFu;
	OBJECT(*p_player)->x_speed = 0;
	OBJECT(*p_player)->state = 3u;
	*p_carry = 0u;
	OBJECT(*p_player)->colour_override = 1u;
}

/* Advances the state, sets the next slot's scroll_offset to 8, spawns the group with facing and updates
   the scroll layer; when bit 0x40 of terrain_flags is set it also clears the animation and directions. */
void player_spawn_group_entry(uint32_t *p_spawn_flags, uint32_t *p_screen_x, uint32_t *p_sprite_data, uint32_t *p_speed_offset, uint32_t *p_new_screen_x, uint32_t *p_sprite_y_low, uint32_t *p_sprite_y_high, uint32_t *p_player, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	OBJECT(*p_player)->state++;
	OBJECT(*p_player + 0x80u)->scroll_offset = 8u;
	rider_spawn_with_facing(*p_player, p_spawn_flags, p_screen_x, p_sprite_data, p_speed_offset, p_sprite_y_low, p_sprite_y_high, p_source_data, p_object_slot, p_source_data_2);
	update_player_scroll_layer(p_spawn_flags, p_screen_x, p_sprite_data, p_speed_offset, p_new_screen_x, p_sprite_y_low, p_sprite_y_high, p_player, p_source_data, p_object_slot, p_source_data_2, p_carry);
	if ((OBJECT(*p_player)->terrain_flags & 0x40u) != 0u)
	{
		OBJECT(*p_player)->animation = 0u;
		*p_carry = 0u;
		OBJECT(*p_player)->directions = 0u;
	}
}

/* Sets the next slot's tile_position to 65,503 and spawns the group through
   spawn_rider_group_with_facing. */
void rider_spawn_with_facing(uint32_t rider, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_member_counter, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	OBJECT(rider + 0x80u)->tile_position = 0xFFDFu;
	spawn_rider_group_with_facing(rider, p_spawn_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_member_counter, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
}

/* Spawns the plain rider group, then the facing group (chosen by kind through
   select_rider_group_facing_direction when the object is not riding, or a fixed-direction group when
   ride_state is set), then sets the hit box to 6 by 0x15 with zero offsets and clears status bit 7 and
   mode. */
void spawn_rider_group_with_facing(uint32_t rider, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_count_3, uint32_t *p_sprite_attributes, uint32_t *p_member_counter, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t ignored_6 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	*p_spawn_flags = 1u;
	probe_x_8_15 = 1u;
	spawn_rider_group_plain(rider, p_spawn_flags, &ignored, &ignored_2, p_sprite_attributes, p_member_counter, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
	if (OBJECT(rider)->ride_state == 0u)
		select_rider_group_facing_direction(rider, p_spawn_flags, p_sprite_index, p_count_3, p_sprite_attributes, p_member_counter, p_active_flag, p_object_slot, p_source_data, p_source_data_2);
	else
	{
		*p_spawn_flags = 0x6E0000u;
		probe_x_8_15 = 0x6E0000u;
		rider_group_spawn_with_direction(rider, p_spawn_flags, p_sprite_index, p_count_3, p_sprite_attributes, p_member_counter, p_active_flag, p_object_slot, p_source_data, p_source_data_2, &ignored_6);
	}
	OBJECT(rider)->box_width = 6u;
	OBJECT(rider)->box_height = 0x15u;
	OBJECT(rider)->box_offset_x = 0;
	OBJECT(rider)->box_offset_y = 0;
	OBJECT(rider)->status &= ~0x80u;
	OBJECT(rider)->mode = 0u;
}

/* Picks the group parameters from the object's kind: kind 2 spawns a group with direction, kinds 0 and 1
   a group facing left, and larger kinds a group facing left with another value in stage 4 when the next
   slot's state byte is non-zero. */
void select_rider_group_facing_direction(uint32_t rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_count_3_2, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t ignored = 0;

	if (OBJECT(rider)->kind == 2u)
	{
		*p_sprite_flags = 0x890097u;
		probe_x_8_15 = 0x890097u;
		rider_group_spawn_with_direction(rider, p_sprite_flags, p_sprite_index, p_count, p_count_3, p_count_3_2, p_active_flag, p_object_slot, p_source_data, p_source_data_2, &ignored);
		return;
	}
	if (OBJECT(rider)->kind < 2u)
	{
		*p_sprite_flags = 3u;
		probe_x_8_15 = 3u;
		rider_group_spawn_facing_left(rider, p_sprite_flags, p_sprite_index, p_count, p_count_3, p_count_3_2, p_active_flag, p_object_slot, p_source_data, p_source_data_2);
		return;
	}
	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x97u;
	probe_x_8_15 = *p_sprite_flags;
	if (stage_number == 4u && (uint8_t)(OBJECT(rider + 0x80u)->animations >> 16u) != 0u)
	{
		*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x6Cu;
		probe_x_8_15 = *p_sprite_flags;
	}
	rider_group_spawn_facing_left(rider, p_sprite_flags, p_sprite_index, p_count, p_count_3, p_count_3_2, p_active_flag, p_object_slot, p_source_data, p_source_data_2);
}

/* Puts the object on the mount record: clears mode unless already mounted, offsets y by the given speed,
   sets bit 0x40 in move_flags and terrain_flags and stores the mount record as the next slot's target. */
void mount_object(uint16_t vertical_speed, uint32_t object, uint32_t mount_record)
{
	if ((OBJECT(object)->move_flags & 0x40u) == 0u)
		OBJECT(object)->mode = 0u;
	OBJECT(object)->y += vertical_speed;
	OBJECT(object)->y_fraction = 0u;
	OBJECT(object)->move_flags |= 0x40u;
	OBJECT(object + 0x80u)->target = mount_record;
	OBJECT(object)->terrain_flags |= 0x40u;
	skip_horse_rider_action();
}

/* When the object is in state 3 and idle (no blocking status bits, animation 0, no angle offset), links
   the given sub-object as its source, clears bit 7 of the sub-object's flags, spawns a plain group and a
   group facing right, shrinks the hit box to 8 by 12, sets counter to 0x10 and clears velocities. */
void spawn_player_group_on_signal(uint32_t player, uint32_t *p_sprite_data, uint32_t *p_count_out, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_sub_object, uint32_t *p_source_data_2)
{
	uint32_t ignored_6 = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint16_t masked_status_flags = 0;

	if (OBJECT(player)->state == 3u)
	{
		*p_sprite_data = (*p_sprite_data & ~0xFFFFu) | OBJECT(player)->status;
		masked_status_flags = *p_sprite_data & 0xCC76u;
		*p_sprite_data = (*p_sprite_data & ~0xFFFFu) | masked_status_flags;
		probe_x_8_15 = *p_sprite_data;
		if (masked_status_flags == 0u && OBJECT(player)->animation == 0u && OBJECT(player)->angle_offset == 0u && (OBJECT(player)->status & 0x200u) == 0u)
		{
			reset_object_combat_state(player);
			OBJECT(player + 0x80u)->source = *p_sub_object;
			OBJECT(*p_sub_object)->flags &= 0x7Fu;
			OBJECT(*p_sub_object + 0x80u)->flags &= 0x7Fu;
			OBJECT(*p_sub_object)->combat &= 0xEFu;
			OBJECT(player)->countdown_byte = 6u;
			count = 0x21u;
			probe_x_8_15 = 0x21u;
			spawn_rider_group_plain(player, &count, p_count_out, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
			rider_group_spawn_facing_right(player, p_sprite_data, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, p_source_data, p_sub_object, p_source_data_2, &ignored_6);
			advance_sprite_scroll(player);
			OBJECT(player)->y -= 0x14u;
			OBJECT(player + 0x80u)->tile_position += 0x14u;
			OBJECT(player)->box_width = 8u;
			OBJECT(player)->box_height = 0xCu;
			OBJECT(player)->box_offset_x = 0;
			OBJECT(player)->box_offset_y = 0;
			OBJECT(player)->status |= 0x8000u;
			OBJECT(player)->status &= 0x9278u;
			OBJECT(player)->counter = 0x10u;
			clear_object_velocities(player);
		}
	}
}

/* Mounts at once when bit 4096 of terrain_flags is set; otherwise, when the target is standing still at
   least 0x2A ahead of the rider, starts the approach by setting bit 0x40 of terrain_flags, storing the
   target and setting draw order 0x20; in any other case it increments the target's counter and mounts. */
void horse_rider_approach_target(uint16_t speed, uint32_t horse_rider, uint32_t target)
{
	uint16_t horizontal_gap = 0;
	uint16_t x = 0, x_2 = 0;

	if ((OBJECT(horse_rider)->terrain_flags & 0x1000u) != 0u)
	{
		horse_rider_mount(speed, horse_rider, target);
		return;
	}
	if ((uint16_t)OBJECT(target)->x_speed == 0u)
	{
		x = OBJECT(horse_rider)->x;
		x_2 = OBJECT(target)->x;
		horizontal_gap = (uint16_t)(x_2 - x);
		probe_x_8_15 = horizontal_gap;
		if (x <= x_2 && horizontal_gap >= 0x2Au)
		{
			OBJECT(horse_rider)->terrain_flags |= 0x40u;
			OBJECT(horse_rider + 0x80u)->y_acceleration = (OBJECT(horse_rider + 0x80u)->y_acceleration & 0xFFu) | 0x100u;
			OBJECT(horse_rider)->y += speed;
			OBJECT(horse_rider)->y_fraction = 0u;
			OBJECT(horse_rider + 0x80u)->target = target;
			OBJECT(horse_rider)->contact_mask &= 0xCFu;
			OBJECT(horse_rider)->contact_mask |= 0x10u;
			OBJECT(horse_rider)->draw_order = 0x20u;
			return;
		}
	}
	OBJECT(target)->counter++;
	horse_rider_mount(speed, horse_rider, target);
}

/* Unless in stage 3 with status bit 16,384 set, offsets the rider's y by the speed minus 4, stores the
   target as the next slot's target, sets bits 6208 of terrain_flags and switches contact_mask to 0x20. */
void horse_rider_dismount(uint16_t speed, uint32_t horse_rider, uint32_t target)
{
	if (stage_number != 3u || (OBJECT(horse_rider)->status & 0x4000u) == 0u)
	{
		OBJECT(horse_rider)->y += speed;
		OBJECT(horse_rider)->y_fraction = 0u;
		OBJECT(horse_rider)->y -= 4u;
		OBJECT(horse_rider + 0x80u)->target = target;
		OBJECT(horse_rider)->terrain_flags |= 0x1840u;
		OBJECT(horse_rider)->contact_mask &= 0xCFu;
		OBJECT(horse_rider)->contact_mask |= 0x20u;
	}
}

/* In stage 5, when status bit 0x400 is clear, the animation is 0 or the target is standing still, mounts
   the target; otherwise only sets the rider's draw order to 0x40. */
void horse_rider_check_mount(uint16_t speed, uint32_t horse_rider, uint32_t target)
{
	if (stage_number == 5u || (OBJECT(horse_rider)->status & 0x400u) == 0u || OBJECT(horse_rider)->animation == 0u || (uint16_t)OBJECT(target)->x_speed == 0u)
	{
		speed = (speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		horse_rider_mount(speed, horse_rider, target);
		return;
	}
	OBJECT(horse_rider)->draw_order = 0x40u;
}

/* Offsets the rider's y by the speed with a zero fraction, sets bits 4160 of terrain_flags, stores the
   target as the next slot's target and switches contact_mask to 0x10 with draw order 0x20. */
void horse_rider_mount(uint16_t speed, uint32_t horse_rider, uint32_t target)
{
	OBJECT(horse_rider)->terrain_flags |= 0x1040u;
	OBJECT(horse_rider)->y += speed;
	OBJECT(horse_rider)->y_fraction = 0u;
	OBJECT(horse_rider + 0x80u)->target = target;
	OBJECT(horse_rider)->contact_mask &= 0xCFu;
	OBJECT(horse_rider)->contact_mask |= 0x10u;
	OBJECT(horse_rider)->draw_order = 0x20u;
}

/* Acts only in state 3: in stage 3, once bit 0x40 of the next slot's box_offset_y is set, links the
   source object, sets counter 0x36 and state 5 and respawns the group with facing; in other stages, when
   no blocking status bits are set and the controls' low nibble is 4, stops the object, links the source
   object and runs player_update_combat_state. */
void player_update_riding_state(uint32_t player, uint32_t *p_action_word, uint32_t *p_sprite_word, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t masked_status_flags = 0;

	if (OBJECT(player)->state != 3u)
		return;
	if (stage_number == 3u)
	{
		if ((OBJECT(player + 0x80u)->box_offset_y & 0x40u) == 0u)
			return;
		OBJECT(player + 0x80u)->target = *p_source_data_2;
		OBJECT(*p_source_data_2)->combat = 0u;
		OBJECT(player)->combat = 0u;
		OBJECT(player)->colour_override = 0u;
		OBJECT(*p_source_data_2)->link = (OBJECT(*p_source_data_2)->link & 0xFFFF00FFu) | 0x100u;
		OBJECT(player)->status |= 0x8000u;
		OBJECT(player)->counter = 0x36u;
		OBJECT(player)->state = 5u;
		clear_object_velocities(player);
		reset_object_combat_state(player);
		advance_sprite_scroll(player);
		rider_spawn_with_facing(player, p_action_word, p_sprite_word, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, p_source_data, p_source_data_2, p_object_slot);
		return;
	}
	*p_action_word = (*p_action_word & ~0xFFFFu) | OBJECT(player)->status;
	masked_status_flags = *p_action_word & 0x4C76u;
	*p_action_word = (*p_action_word & ~0xFFFFu) | masked_status_flags;
	probe_x_8_15 = *p_action_word;
	if (masked_status_flags != 0u)
	{
		return;
	}
	*p_sprite_word = (*p_sprite_word & ~0xFFu) | OBJECT(player)->controls;
	*p_sprite_word = *p_sprite_word & ~0xF0u;
	if ((uint8_t)*p_sprite_word != 4u)
	{
		return;
	}
	OBJECT(player)->x_acceleration = 0;
	OBJECT(player)->x_speed = 0;
	OBJECT(player)->y_acceleration = 0;
	OBJECT(player)->y_speed = 0;
	OBJECT(player)->status |= 0x8000u;
	OBJECT(player)->entry_timer = 1u;
	OBJECT(player + 0x80u)->target = *p_source_data_2;
	OBJECT(*p_source_data_2)->combat = 0u;
	OBJECT(player)->combat = 0u;
	OBJECT(player)->colour_override = 0u;
	OBJECT(*p_source_data_2)->link = (OBJECT(*p_source_data_2)->link & 0xFFFF00FFu) | 0x100u;
	player_update_combat_state(player, p_action_word, p_sprite_word, p_sprite_flags, p_sprite_attributes, p_source_data, p_source_data_2, p_object_slot);
}

/* Reads the player's action word and either spawns its first group via
   select_sprite_index_and_spawn_player_groups or resets its combat state and timer when not ready to
   spawn. */
void player_update_combat_state(uint32_t player, uint32_t *p_action_word, uint32_t *p_sprite_word, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	*p_action_word = (*p_action_word & ~0xFFFFu) | OBJECT(player)->status;
	*p_action_word = *p_action_word & ~0xEDFFu;
	if ((uint16_t)*p_action_word == 0x200u)
		probe_x_8_15 = *p_action_word;
	else if (OBJECT(player)->angle_offset != 0u)
		select_sprite_index_and_spawn_player_groups(player, p_action_word, p_sprite_word, p_sprite_flags, p_count_3, &ignored, &ignored_2, p_source_data, p_source_data_2, p_object_slot, &ignored_3);
	else
	{
		OBJECT(player)->entry_timer = 0u;
		OBJECT(player)->counter = 0u;
		OBJECT(player)->state = 5u;
		reset_object_combat_state(player);
		probe_x_8_15 = *p_action_word;
	}
}

/* Moves the rider 4 to the left and sets bit 8192 of its terrain_flags. */
void horse_rider_face_left(uint32_t horse_rider)
{
	OBJECT(horse_rider)->x -= 4u;
	OBJECT(horse_rider)->terrain_flags |= 0x2000u;
}

/* Adds the object's speed field to its y position, zeroes the y fraction and returns the speed. */
uint32_t apply_speed_to_object_y(uint32_t speed, uint32_t horse_rider)
{
	speed = (speed & ~0xFFFFu) | OBJECT(horse_rider)->speed;
	OBJECT(horse_rider)->y += speed;
	OBJECT(horse_rider)->y_fraction = 0u;
	return speed;
}

/* Counts down the object's script_flags timer and resets its animations when it runs out; with no timer
   running, resets the animations when bit 7 of contact_mask is set unless the object is in state 4. */
void horse_rider_update_dismount_timer(uint32_t horse_rider)
{
	uint8_t remaining_dismount_ticks = 0;

	if (OBJECT(horse_rider)->script_flags != 0u)
	{
		remaining_dismount_ticks = OBJECT(horse_rider)->script_flags;
		OBJECT(horse_rider)->script_flags = remaining_dismount_ticks - 1u;
		if (remaining_dismount_ticks != 1u)
			return;
		horse_rider_reset_animations(horse_rider);
		return;
	}
	if (OBJECT(horse_rider)->state == 4u)
		return;
	if ((OBJECT(horse_rider)->contact_mask & 0x80u) != 0u)
	{
		horse_rider_reset_animations(horse_rider);
		return;
	}
}

/* Clears the object's script_flags and bit 7 of contact_mask on the object and the five slots after it,
   and sets combat to 0xC0 when colour_override is set. */
void horse_rider_reset_animations(uint32_t horse_rider)
{
	OBJECT(horse_rider)->script_flags = 0u;
	OBJECT(horse_rider)->contact_mask &= 0x7Fu;
	OBJECT(horse_rider + 0x80u)->contact_mask &= 0x7Fu;
	OBJECT(horse_rider + 0x100u)->contact_mask &= 0x7Fu;
	OBJECT(horse_rider + 0x180u)->contact_mask &= 0x7Fu;
	OBJECT(horse_rider + 0x200u)->contact_mask &= 0x7Fu;
	OBJECT(horse_rider + 0x280u)->contact_mask &= 0x7Fu;
	if (OBJECT(horse_rider)->colour_override != 0u)
		OBJECT(horse_rider)->combat = 0xC0u;
}

/* Checks whether the horse rider should spawn or dismount based on its state, then runs the resulting
   action through the state machine. */
void run_horse_rider_spawn_step(uint32_t sprite_flags, uint32_t object_slot, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_count, uint32_t *p_source_data_2, uint32_t *p_horse_rider, uint32_t *p_state)
{
	horse_rider_init_spawn_check(*p_horse_rider, &sprite_flags, p_sprite_index, p_sprite_attributes, p_sprite_data, p_sprite_count, p_source_data_2, &object_slot, p_state);
	run_horse_rider_action_step(object_slot, &sprite_flags, p_sprite_index, p_sprite_attributes, p_sprite_data, p_sprite_count, p_source_data_2, p_horse_rider, p_state);
}

/* Loads the horse rider's action byte from its state field and delegates to the common state machine
   runner to execute the step. */
void run_horse_rider_action_step(uint32_t object_slot, uint32_t *p_action_word, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_count, uint32_t *p_source_data_2, uint32_t *p_horse_rider, uint32_t *p_state)
{
	uint32_t ignored_3 = 0;
	uint32_t action_table = 0, ignored = 0, ignored_2 = 0;

	action_table = code_table_053e76_ADDRESS;
	*p_action_word = (*p_action_word & ~0xFFu) | OBJECT(*p_horse_rider)->sub_step;
	run_object_action_dispatch(action_table, p_action_word, p_sprite_index, p_sprite_attributes, p_sprite_data, p_sprite_count, &ignored, p_source_data_2, p_horse_rider, &ignored_2, &object_slot, p_state, &ignored_3);
}

/* Reads the horse rider's substate byte and dispatches to the matching sub-handler, passing through the
   sprite pointers and result flags. */
void dispatch_horse_rider_substate(uint32_t substate_index, uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t ignored_4 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	substate_index = IN_PAGE(substate_index, OBJECT(horse_rider)->sub_step);
	substate_index = LINKED(substate_index, substate_index & 0xFFu);
	substate_index = LINKED(substate_index, (uint16_t)(substate_index << 2));
	switch ((uint16_t)substate_index)
	{
	case 4:
		horse_rider_enter_next_state(substate_index, horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_data, p_sprite_flags, p_active_flag, p_source_data, p_source_data_2);
		return;
	case 0:
		skip_horse_rider_action_state_noop();
		return;
	case 8:
		horse_rider_update_if_idle(horse_rider, &ignored, p_sprite_index, p_sprite_attributes, p_sprite_data, p_sprite_flags, &ignored_2, p_active_flag, &ignored_3, p_source_data, p_source_data_2, &ignored_4);
		return;
	case 12:
	case 16:
	case 40:
	case 44:
		horse_rider_face_and_spawn(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_data, p_sprite_flags, p_active_flag, p_source_data, p_source_data_2);
		return;
	case 20:
		player_increment_wave_and_spawn(horse_rider, &ignored, p_sprite_index, p_sprite_attributes, p_sprite_data, p_sprite_flags, &ignored_2, p_active_flag, &ignored_3, p_source_data, p_source_data_2, &ignored_4);
		return;
	case 24:
		horse_rider_spawn_group(horse_rider, &ignored, p_sprite_index, p_sprite_attributes, p_sprite_data, p_sprite_flags, &ignored_2, p_active_flag, &ignored_3, p_source_data, p_source_data_2, &ignored_4);
		return;
	case 28:
		skip_horse_rider_substate();
		return;
	case 32:
		horse_rider_transition_check(horse_rider, &ignored, p_sprite_index, p_sprite_attributes, p_sprite_data, p_sprite_flags, &ignored_2, p_active_flag, &ignored_3, p_source_data, p_source_data_2, &ignored_4);
		return;
	case 36:
		horse_rider_mount_rider(horse_rider, &ignored, p_sprite_index, p_sprite_attributes, p_sprite_data, p_sprite_flags, &ignored_2, p_active_flag, &ignored_3, p_source_data, p_source_data_2, &ignored_4);
		return;
	case 48:
		reset_sprite_frame_timers(horse_rider);
		return;
	case 52:
		decrement_sprite_frame_timer(horse_rider);
		return;
	case 56:
		set_sprite_frame_timer_short(horse_rider);
		return;
	case 60:
		player_group_spawn_next(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_data, p_active_flag, p_source_data, p_source_data_2);
		return;
	case 64:
		start_object_delay(horse_rider);
		return;
	case 68:
		tick_rider_timer_countdown(horse_rider);
		return;
	case 72:
		set_player_default_state();
		return;
	}
}

/* Sets the active flag and calls the shared horse rider state update with the active flag set, entering
   the next substate. */
void horse_rider_enter_next_state(uint32_t substate_index, uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	*p_active_flag = 1u;
	dispatch_horse_rider_action(horse_rider, &substate_index, p_sprite_index, p_sprite_attributes, p_sprite_data, p_sprite_flags, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2, &ignored_3);
}

/* Clears the active flag and calls the shared horse rider state update with the active flag cleared,
   then passes the carry result back to the caller. */
void horse_rider_clear_active_flag(uint32_t horse_rider, uint32_t *p_substate_index, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry_result, uint32_t *p_carry)
{
	*p_active_flag = 0u;
	dispatch_horse_rider_action(horse_rider, p_substate_index, p_sprite_index, p_sprite_attributes, p_sprite_data, p_sprite_flags, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_carry_result, p_carry);
}

/* Dispatches the horse rider's current action by looking up a phase-specific jump table, then delegates
   to the matching spawn or attack handler. */
void dispatch_horse_rider_action(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_source_data_3, uint32_t *p_carry_flag, uint32_t *p_carry)
{
	uint32_t action_table_base = 0;
	uint32_t jump_target = 0;

	*p_carry = 0u;
	if (OBJECT(horse_rider)->frame_time != 0u)
	{
		skip_horse_rider_action_state_noop();
		return;
	}
	OBJECT(horse_rider)->status &= 0xEFFFu;
	if ((OBJECT(horse_rider)->move_flags & 8u) != 0u)
		action_table_base = horse_rider_move_action_handlers_ADDRESS;
	else if ((OBJECT(horse_rider)->move_flags & 0x10u) != 0u)
		action_table_base = horse_rider_attack_action_handlers_ADDRESS;
	else
		action_table_base = horse_rider_spawn_action_handlers_ADDRESS;
	*p_sprite_index = IN_PAGE(*p_sprite_index, (uint8_t)(OBJECT(horse_rider + 0x80u)->animations >> 24u));
	*p_sprite_index = (*p_sprite_index & ~0xFFu) | ((uint8_t)*p_sprite_index >> 3);
	*p_sprite_index = LINKED(*p_sprite_index, *p_sprite_index & 0x1Cu);
	jump_target = DATA32(action_table_base + (uint16_t)*p_sprite_index);
	switch (jump_target)
	{
	case spawn_horse_rider_phase_ADDRESS:
		spawn_horse_rider_phase(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, p_carry);
		return;
	case spawn_horse_rider_facing_variant_ADDRESS:
		spawn_horse_rider_facing_variant(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, p_carry);
		return;
	case spawn_horse_rider_state_variant_ADDRESS:
		spawn_horse_rider_state_variant(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, p_carry);
		return;
	case spawn_horse_rider_set_ADDRESS:
		spawn_horse_rider_set(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, p_carry);
		return;
	case horse_rider_group_action_ADDRESS:
		horse_rider_group_action(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, p_carry);
		return;
	case horse_rider_sprite_action_ADDRESS:
		horse_rider_sprite_action(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, p_carry);
		return;
	case horse_rider_directional_action_ADDRESS:
		horse_rider_directional_action(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, p_carry);
		return;
	case horse_rider_ne_action_ADDRESS:
		horse_rider_ne_action(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, p_carry);
		return;
	case horse_rider_sw_action_ADDRESS:
		horse_rider_sw_action(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, p_carry);
		return;
	case horse_rider_md_action_ADDRESS:
		horse_rider_md_action(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, p_carry);
		return;
	case horse_rider_stand_phase_action_ADDRESS:
		horse_rider_stand_phase_action(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, p_carry);
		return;
	case horse_rider_walk_phase_action_ADDRESS:
		horse_rider_walk_phase_action(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, p_carry);
		return;
	case horse_rider_run_phase_action_ADDRESS:
		horse_rider_run_phase_action(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, p_carry);
		return;
	case horse_rider_attack_54_ADDRESS:
		horse_rider_attack_54(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, p_carry);
		return;
	case horse_rider_attack_58_ADDRESS:
		horse_rider_attack_58(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, p_carry);
		return;
	case horse_rider_attack_variant_a_ADDRESS:
		horse_rider_attack_variant_a(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, p_carry);
		return;
	case horse_rider_attack_variant_b_ADDRESS:
		horse_rider_attack_variant_b(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, p_carry);
		return;
	case horse_rider_attack_variant_c_ADDRESS:
		horse_rider_attack_variant_c(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, p_carry);
		return;
	}
}

/* Sets the sprite flags for a horse rider phase and delegates to horse_rider_phase_action to spawn the
   mounted rider. */
void spawn_horse_rider_phase(uint32_t player, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_spawn_offset, uint32_t *p_carry)
{
	uint32_t screen_base = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x140Bu;
	screen_base = 0x660042u;
	second_probe_x_0_15 = 0x660042u;
	horse_rider_phase_action(screen_base, player, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_offset, p_carry);
}

/* Reads the player state and picks one of two horse rider facing variants before spawning through
   horse_rider_phase_action. */
void spawn_horse_rider_facing_variant(uint32_t player, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_spawn_offset, uint32_t *p_carry)
{
	uint32_t screen_base = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x180Fu;
	screen_base = 0x76004Fu;
	*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | OBJECT(player)->status;
	if ((*p_sprite_index & 1u) == 0u)
	{
		second_probe_x_0_15 = 0x76004Fu;
		horse_rider_phase_action(screen_base, player, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_offset, p_carry);
		return;
	}
	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x1910u;
	screen_base = 0x7D007Au;
	second_probe_x_0_15 = 0x7D007Au;
	horse_rider_phase_action(screen_base, player, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_offset, p_carry);
}

/* Unused: Sets sprite flags and calls horse_rider_phase_action with a fixed spawn configuration. */
void horse_rider_phase_action_with_fixed_spawn(uint32_t sprite_flags, uint32_t sprite_index, uint32_t sprite_count, uint32_t object_slot, uint32_t boss, uint32_t spawn_offset)
{
	uint32_t ignored_6 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, screen_base = 0;

	sprite_flags = (sprite_flags & ~0xFFFFu) | 0x160Du;
	screen_base = 0x6E0000u;
	second_probe_x_0_15 = 0x6E0000u;
	horse_rider_phase_action(screen_base, boss, &sprite_flags, &sprite_index, &ignored, &sprite_count, &ignored_2, &ignored_3, &object_slot, &ignored_4, &spawn_offset, &ignored_5, &ignored_6);
}

/* Reads the player state bit and selects one of two spawn configurations before calling
   horse_rider_phase_action. */
void spawn_horse_rider_state_variant(uint32_t player, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_spawn_offset, uint32_t *p_carry)
{
	uint32_t screen_base = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x160Du;
	screen_base = 0x6E0000u;
	*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | OBJECT(player)->status;
	if ((*p_sprite_index & 1u) == 0u)
	{
		second_probe_x_0_15 = 0x6E0000u;
		horse_rider_phase_action(screen_base, player, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_offset, p_carry);
		return;
	}
	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x7170u;
	screen_base = 0x1850182u;
	second_probe_x_0_15 = 0x1850182u;
	horse_rider_phase_action(screen_base, player, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_offset, p_carry);
}

/* Sets the sprite flags for a horse rider set and spawns it through horse_rider_phase_action. */
void spawn_horse_rider_set(uint32_t player, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_spawn_offset, uint32_t *p_carry)
{
	uint32_t screen_base = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x150Cu;
	screen_base = 0x6A0047u;
	second_probe_x_0_15 = 0x6A0047u;
	horse_rider_phase_action(screen_base, player, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_offset, p_carry);
}

/* Sets sprite flags from the rider's facing and calls horse_rider_phase_action to spawn or update a
   mounted player group. */
void horse_rider_group_action(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_source_data_3, uint32_t *p_carry)
{
	uint32_t screen_base = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x170Eu;
	screen_base = 0x72004Cu;
	*p_sprite_attributes = (*p_sprite_attributes & ~0xFFFFu) | OBJECT(horse_rider)->status;
	if ((*p_sprite_attributes & 1u) == 0u)
	{
		second_probe_x_0_15 = 0x72004Cu;
		horse_rider_phase_action(screen_base, horse_rider, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry);
		return;
	}
	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x6D6Cu;
	screen_base = 0x1780175u;
	second_probe_x_0_15 = 0x1780175u;
	horse_rider_phase_action(screen_base, horse_rider, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry);
}

/* Checks the horse rider's facing flag, spawn flag, proximity threshold and row collisions, then either
   spawns and updates a player group or falls through to spawn a mounted rider with a projectile. */
void horse_rider_phase_action(uint32_t screen_base, uint32_t horse_rider, uint32_t *p_spawn_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint8_t facing_flag = (uint8_t)*p_facing_flag;
	uint32_t facing_flag_out = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint32_t stack = 0, saved_spawn_offset = 0, saved_spawn_index = 0;

	if (facing_flag != 0u)
	{
		screen_base = (screen_base & ~0xFFFFu) | (second_probe_x_0_15 & 0xFFFFu);
		stack = screen_base;
		horse_rider_load_sprites(horse_rider, &ignored_2, p_sprite_data, &ignored_3, &ignored_4, p_source_data_2);
		*p_spawn_index = stack;
		probe_x_8_15 = *p_spawn_index;
		rider_group_spawn_with_direction(horse_rider, p_spawn_index, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_source_data, &facing_flag_out, p_object_slot, p_spawn_offset, p_source_data_2, p_carry);
		horse_rider_update(horse_rider, p_spawn_index, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, &facing_flag_out, p_object_slot, p_spawn_offset, p_source_data_2, p_carry);
	}
	else if (OBJECT(horse_rider)->angle_offset != 0u)
		select_sprite_index_and_spawn_player_groups(horse_rider, p_spawn_index, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_source_data, &facing_flag_out, p_object_slot, p_spawn_offset, p_source_data_2, p_carry);
	else
	{
		*p_carry = check_object_below_threshold(horse_rider);
		if (*p_carry)
		{
			screen_base = (screen_base & ~0xFFFFu) | (second_probe_x_0_15 & 0xFFFFu);
			stack = screen_base;
			horse_rider_load_sprites(horse_rider, &ignored_2, p_sprite_data, &ignored_3, &ignored_4, p_source_data_2);
			*p_spawn_index = stack;
			probe_x_8_15 = *p_spawn_index;
			rider_group_spawn_with_direction(horse_rider, p_spawn_index, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_source_data, &facing_flag_out, p_object_slot, p_spawn_offset, p_source_data_2, p_carry);
			horse_rider_update(horse_rider, p_spawn_index, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, &facing_flag_out, p_object_slot, p_spawn_offset, p_source_data_2, p_carry);
		}
		else
		{
			check_sprite_row_collisions(horse_rider, p_spawn_offset, p_source_data_2, p_carry);
			if (*p_carry)
			{
				screen_base = (screen_base & ~0xFFFFu) | (second_probe_x_0_15 & 0xFFFFu);
				stack = screen_base;
				horse_rider_load_sprites(horse_rider, &ignored_2, p_sprite_data, &ignored_3, &ignored_4, p_source_data_2);
				*p_spawn_index = stack;
				probe_x_8_15 = *p_spawn_index;
				rider_group_spawn_with_direction(horse_rider, p_spawn_index, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_source_data, &facing_flag_out, p_object_slot, p_spawn_offset, p_source_data_2, p_carry);
				horse_rider_update(horse_rider, p_spawn_index, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, &facing_flag_out, p_object_slot, p_spawn_offset, p_source_data_2, p_carry);
			}
			else
			{
				saved_spawn_index = *p_spawn_index;
				saved_spawn_offset = *p_spawn_offset;
				stack = *p_source_data_2;
				horse_rider_spawn_mounted(horse_rider, p_sprite_flags, p_sprite_count, p_sprite_data, p_source_data, &ignored);
				play_player_sounds_table(horse_rider);
				*p_spawn_index = saved_spawn_index;
				OBJECT(horse_rider)->sub_step++;
				OBJECT(horse_rider)->status |= 0x200u;
				player_spawn_followup_mirrored(horse_rider, p_spawn_index, p_sprite_flags, p_sprite_attributes, p_sprite_count, &facing_flag_out, p_object_slot, &ignored);
				trigger_sprite_effect(horse_rider);
				*p_spawn_offset = saved_spawn_offset;
				*p_source_data_2 = stack;
				spawn_player_projectile_by_state(horse_rider, *p_spawn_offset, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_source_data, p_source_data_2, p_carry);
			}
		}
	}
	*p_facing_flag = facing_flag_out;
}

/* Sets sprite flags and calls horse_rider_phase_action_b to load sprites for a mounted rider. */
void horse_rider_sprite_action(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_source_data_3, uint32_t *p_carry)
{
	uint32_t screen_base = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x4C43u;
	screen_base = 0x10A00FBu;
	second_probe_x_0_15 = 0x10A00FBu;
	horse_rider_phase_action_b(screen_base, horse_rider, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry);
}

/* Sets sprite flags based on the rider's facing direction and calls horse_rider_phase_action_b to spawn
   a mounted rider. */
void horse_rider_directional_action(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_source_data_3, uint32_t *p_carry)
{
	uint32_t right_sprite_base = 0, screen_base = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x5047u;
	right_sprite_base = 0x11A0107u;
	*p_sprite_attributes = (*p_sprite_attributes & ~0xFFFFu) | OBJECT(horse_rider)->status;
	if ((*p_sprite_attributes & 1u) == 0u)
	{
		second_probe_x_0_15 = 0x11A0007u | (right_sprite_base & 0xFF00u);
		horse_rider_phase_action_b(right_sprite_base, horse_rider, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry);
		return;
	}
	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x4239u;
	screen_base = 0xEC00ECu;
	second_probe_x_0_15 = 0xEC00ECu;
	horse_rider_phase_action_b(screen_base, horse_rider, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry);
}

/* Sets sprite flags and calls horse_rider_phase_action_b to load sprites for a northeast-facing mounted
   rider. */
void horse_rider_ne_action(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_source_data_3, uint32_t *p_carry)
{
	uint32_t screen_base = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x4E45u;
	screen_base = 0x1120101u;
	second_probe_x_0_15 = 0x1120101u;
	horse_rider_phase_action_b(screen_base, horse_rider, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry);
}

/* Sets sprite flags and calls horse_rider_phase_action_b to load sprites for a southwest-facing mounted
   rider. */
void horse_rider_sw_action(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_source_data_3, uint32_t *p_carry)
{
	uint32_t screen_base = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x4037u;
	screen_base = 0xF300E6u;
	second_probe_x_0_15 = 0xF300E6u;
	horse_rider_phase_action_b(screen_base, horse_rider, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry);
}

/* Sets sprite flags and calls horse_rider_phase_action_b to load sprites for a mid-distance mounted
   rider. */
void horse_rider_md_action(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_source_data_3, uint32_t *p_carry)
{
	uint32_t screen_base = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x4D44u;
	screen_base = 0x10E00FEu;
	second_probe_x_0_15 = 0x10E00FEu;
	horse_rider_phase_action_b(screen_base, horse_rider, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry);
}

/* Sets the horse rider's sprite attributes and delegates to horse_rider_phase_action_b for the stand
   phase. */
void horse_rider_stand_phase_action(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_state, uint32_t *p_carry)
{
	uint32_t screen_base = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x4138u;
	screen_base = 0xF700E9u;
	second_probe_x_0_15 = 0xF700E9u;
	horse_rider_phase_action_b(screen_base, horse_rider, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_state, p_carry);
}

/* Chooses a walk sprite set based on the horse rider's facing direction and delegates to
   horse_rider_phase_action_b. */
void horse_rider_walk_phase_action(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_state, uint32_t *p_carry)
{
	uint32_t right_sprite_base = 0, screen_base = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x4F46u;
	right_sprite_base = 0x1160104u;
	*p_sprite_attributes = (*p_sprite_attributes & ~0xFFFFu) | OBJECT(horse_rider)->status;
	if ((*p_sprite_attributes & 1u) == 0u)
	{
		second_probe_x_0_15 = 0x1160004u | (right_sprite_base & 0xFF00u);
		horse_rider_phase_action_b(right_sprite_base, horse_rider, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_state, p_carry);
		return;
	}
	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x6E6Eu;
	screen_base = 0x17C017Cu;
	second_probe_x_0_15 = 0x17C017Cu;
	horse_rider_phase_action_b(screen_base, horse_rider, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_state, p_carry);
}

/* Chooses a run sprite set based on the horse rider's facing direction and delegates to
   horse_rider_phase_action_b. */
void horse_rider_run_phase_action(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_state, uint32_t *p_carry)
{
	uint32_t screen_base = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x3F36u;
	screen_base = 0xEF00E3u;
	*p_sprite_attributes = (*p_sprite_attributes & ~0xFFFFu) | OBJECT(horse_rider)->status;
	if ((*p_sprite_attributes & 1u) == 0u)
	{
		second_probe_x_0_15 = 0xEF00E3u;
		horse_rider_phase_action_b(screen_base, horse_rider, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_state, p_carry);
		return;
	}
	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x6F6Fu;
	screen_base = 0x17F017Fu;
	second_probe_x_0_15 = 0x17F017Fu;
	horse_rider_phase_action_b(screen_base, horse_rider, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_state, p_carry);
}

/* Variant of horse_rider_phase_action that first copies the rider's angle into the top byte of the next
   slot's animations and, in its last case, loads the sprites rather than spawning a mounted rider before
   the follow-up group and projectile. */
void horse_rider_phase_action_b(uint32_t screen_base, uint32_t horse_rider, uint32_t *p_spawn_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint8_t facing_flag = (uint8_t)*p_facing_flag;
	uint32_t facing_flag_out = 0, facing_flag_result = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint32_t stack = 0, saved_spawn_offset = 0, saved_spawn_index = 0;

	if (facing_flag != 0u)
	{
		screen_base = (screen_base & ~0xFFFFu) | (second_probe_x_0_15 & 0xFFFFu);
		stack = screen_base;
		horse_rider_load_sprites(horse_rider, &ignored, p_sprite_data, &ignored_2, &ignored_3, p_source_data_2);
		*p_spawn_index = stack;
		probe_x_8_15 = *p_spawn_index;
		rider_group_spawn_with_direction(horse_rider, p_spawn_index, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_source_data, &facing_flag_result, p_object_slot, p_spawn_offset, p_source_data_2, p_carry);
		*p_facing_flag = facing_flag_result;
		horse_rider_update(horse_rider, p_spawn_index, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_carry);
		return;
	}
	OBJECT(horse_rider + 0x80u)->animations = (OBJECT(horse_rider + 0x80u)->animations & 0xFFFFFFu) | ((OBJECT(horse_rider)->angle & 0xFFu) << 24u);
	*p_carry = check_object_below_threshold(horse_rider);
	if (*p_carry)
	{
		screen_base = (screen_base & ~0xFFFFu) | (second_probe_x_0_15 & 0xFFFFu);
		stack = screen_base;
		horse_rider_load_sprites(horse_rider, &ignored, p_sprite_data, &ignored_2, &ignored_3, p_source_data_2);
		*p_spawn_index = stack;
		probe_x_8_15 = *p_spawn_index;
		rider_group_spawn_with_direction(horse_rider, p_spawn_index, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_source_data, &facing_flag_result, p_object_slot, p_spawn_offset, p_source_data_2, p_carry);
		*p_facing_flag = facing_flag_result;
		horse_rider_update(horse_rider, p_spawn_index, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_carry);
		return;
	}
	check_sprite_row_collisions(horse_rider, p_spawn_offset, p_source_data_2, p_carry);
	if (*p_carry)
	{
		screen_base = (screen_base & ~0xFFFFu) | (second_probe_x_0_15 & 0xFFFFu);
		stack = screen_base;
		horse_rider_load_sprites(horse_rider, &ignored, p_sprite_data, &ignored_2, &ignored_3, p_source_data_2);
		*p_spawn_index = stack;
		probe_x_8_15 = *p_spawn_index;
		rider_group_spawn_with_direction(horse_rider, p_spawn_index, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_source_data, &facing_flag_result, p_object_slot, p_spawn_offset, p_source_data_2, p_carry);
		*p_facing_flag = facing_flag_result;
		horse_rider_update(horse_rider, p_spawn_index, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_carry);
		return;
	}
	saved_spawn_index = *p_spawn_index;
	saved_spawn_offset = *p_spawn_offset;
	stack = *p_source_data_2;
	horse_rider_load_sprites(horse_rider, &ignored, p_sprite_data, &ignored_2, &ignored_3, &ignored_4);
	play_player_sounds_table(horse_rider);
	*p_spawn_index = saved_spawn_index;
	OBJECT(horse_rider)->sub_step++;
	OBJECT(horse_rider)->status |= 0x200u;
	player_spawn_followup_mirrored(horse_rider, p_spawn_index, p_sprite_flags, p_sprite_attributes, p_sprite_count, &facing_flag_out, p_object_slot, &ignored_4);
	trigger_sprite_effect(horse_rider);
	*p_spawn_offset = saved_spawn_offset;
	*p_source_data_2 = stack;
	spawn_player_projectile_by_state(horse_rider, *p_spawn_offset, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_source_data, p_source_data_2, p_carry);
	skip_horse_rider_action_state_noop();
	*p_facing_flag = facing_flag_out;
}

/* Empty function that does nothing; the rider action handlers call it when there is nothing to do. */
void skip_horse_rider_action_state_noop(void)
{
}

/* Sets the horse rider's spawn index and position for the 0x54 attack, then delegates to the shared
   spawn-or-attack routine. */
void horse_rider_attack_54(uint32_t horse_rider, uint32_t *p_spawn_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	*p_spawn_index = 0x54u;
	*p_sprite_attributes = 0x140u;
	second_probe_x_0_15 = 0x13Fu;
	horse_rider_spawn_or_attack(horse_rider, p_spawn_index, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_carry);
}

/* Sets the horse rider's spawn index and position for the 0x58 attack, then delegates to the shared
   spawn-or-attack routine. */
void horse_rider_attack_58(uint32_t horse_rider, uint32_t *p_spawn_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	*p_spawn_index = 0x58u;
	*p_sprite_attributes = 0x150u;
	second_probe_x_0_15 = 0x14Fu;
	horse_rider_spawn_or_attack(horse_rider, p_spawn_index, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_carry);
}

/* Sets the state and animation link for horse rider attack variant A and delegates to
   horse_rider_spawn_or_attack. */
void horse_rider_attack_variant_a(uint32_t horse_rider, uint32_t *p_state_byte, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_source_data_2, uint32_t *p_carry_flag, uint32_t *p_carry)
{
	*p_state_byte = 0x56u;
	*p_animation_link = 0x148u;
	second_probe_x_0_15 = 0x147u;
	horse_rider_spawn_or_attack(horse_rider, p_state_byte, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_count, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2, p_carry_flag, p_carry);
}

/* Sets the state and animation link for horse rider attack variant B and delegates to
   horse_rider_spawn_or_attack. */
void horse_rider_attack_variant_b(uint32_t horse_rider, uint32_t *p_state_byte, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_source_data_2, uint32_t *p_carry_flag, uint32_t *p_carry)
{
	*p_state_byte = 0x55u;
	*p_animation_link = 0x144u;
	second_probe_x_0_15 = 0x143u;
	horse_rider_spawn_or_attack(horse_rider, p_state_byte, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_count, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2, p_carry_flag, p_carry);
}

/* Sets the state and animation link for horse rider attack variant C and delegates to
   horse_rider_spawn_or_attack. */
void horse_rider_attack_variant_c(uint32_t horse_rider, uint32_t *p_state_byte, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_source_data_2, uint32_t *p_carry_flag, uint32_t *p_carry)
{
	*p_state_byte = 0x57u;
	*p_animation_link = 0x14Cu;
	second_probe_x_0_15 = 0x14Bu;
	horse_rider_spawn_or_attack(horse_rider, p_state_byte, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_count, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2, p_carry_flag, p_carry);
}

/* Spawns a player group and updates the horse rider if the object is below its threshold or a row
   collision is detected, otherwise spawns a projectile, plays a sound, and triggers a follow-up group. */
void horse_rider_spawn_or_attack(uint32_t horse_rider, uint32_t *p_state_byte, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_source_data_2, uint32_t *p_carry_flag, uint32_t *p_carry)
{
	uint16_t animation_link = (uint16_t)*p_animation_link;
	uint32_t animation_link_result = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, spawn_direction = 0, spawn_group_id = 0;
	uint32_t stack = 0, saved_source_data = 0, saved_state_byte = 0;

	OBJECT(horse_rider + 0x80u)->animations = (OBJECT(horse_rider + 0x80u)->animations & 0xFFFFFFu) | ((OBJECT(horse_rider)->angle & 0xFFu) << 24u);
	OBJECT(horse_rider)->x_speed = 0;
	OBJECT(horse_rider)->status &= ~0x80u;
	*p_carry = check_object_below_threshold(horse_rider);
	if (*p_carry)
	{
		*p_state_byte = animation_link;
		stack = *p_state_byte;
		*p_state_byte = (uint16_t)second_probe_x_0_15;
		probe_x_8_15 = *p_state_byte;
		spawn_rider_group_plain(horse_rider, p_state_byte, &ignored_6, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, p_carry_flag);
		*p_state_byte = stack;
		probe_x_8_15 = *p_state_byte;
		rider_group_spawn_facing_left(horse_rider, p_state_byte, p_sprite_index, &animation_link_result, p_sprite_flags, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2, p_carry_flag);
		*p_animation_link = animation_link_result;
		horse_rider_update(horse_rider, p_state_byte, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_count, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2, p_carry_flag, p_carry);
		return;
	}
	check_sprite_row_collisions(horse_rider, p_source_data_2, p_carry_flag, p_carry);
	if (*p_carry)
	{
		*p_state_byte = animation_link;
		stack = *p_state_byte;
		*p_state_byte = (uint16_t)second_probe_x_0_15;
		probe_x_8_15 = *p_state_byte;
		spawn_rider_group_plain(horse_rider, p_state_byte, &ignored_6, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, p_carry_flag);
		*p_state_byte = stack;
		probe_x_8_15 = *p_state_byte;
		rider_group_spawn_facing_left(horse_rider, p_state_byte, p_sprite_index, &animation_link_result, p_sprite_flags, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2, p_carry_flag);
		*p_animation_link = animation_link_result;
		horse_rider_update(horse_rider, p_state_byte, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_count, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2, p_carry_flag, p_carry);
		return;
	}
	saved_state_byte = *p_state_byte;
	saved_source_data = *p_source_data_2;
	stack = *p_carry_flag;
	spawn_group_id = (uint16_t)second_probe_x_0_15;
	probe_x_8_15 = spawn_group_id;
	spawn_rider_group_plain(horse_rider, &spawn_group_id, p_sprite_index, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	play_player_sounds_table(horse_rider);
	*p_state_byte = saved_state_byte;
	OBJECT(horse_rider)->sub_step++;
	OBJECT(horse_rider)->status |= 0x200u;
	player_spawn_followup_group(horse_rider, p_state_byte, p_sprite_index, &spawn_direction, p_sprite_flags, p_source_data, p_sprite_table, p_sprite_data, &ignored_4, &ignored_5, p_carry);
	trigger_sprite_effect(horse_rider);
	*p_source_data_2 = saved_source_data;
	*p_carry_flag = stack;
	*p_animation_link = spawn_direction;
	spawn_player_projectile_by_state(horse_rider, *p_source_data_2, p_sprite_index, p_animation_link, p_sprite_flags, p_source_data, p_carry_flag, p_carry);
}

/* Sets the object's effect counter to three when the object is active and the effect counter is not
   already running. */
void trigger_sprite_effect(uint32_t object)
{
	if ((OBJECT(object)->target_angle & 1u) != 0u && (uint8_t)OBJECT(object + 0x80u)->y_speed == 0u)
		OBJECT(object + 0x80u)->y_speed = (OBJECT(object + 0x80u)->y_speed & 0xFF00u) | 0x3u;
}

/* Calls horse_rider_update only when the object's frame_time is zero, passing the sprite values through
   and clearing carry first. */
void horse_rider_update_if_idle(uint32_t horse_rider, uint32_t *p_state_byte, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_source_data_2, uint32_t *p_carry_flag, uint32_t *p_carry)
{
	*p_carry = 0u;
	if (OBJECT(horse_rider)->frame_time == 0u)
		horse_rider_update(horse_rider, p_state_byte, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_count, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2, p_carry_flag, p_carry);
}

/* Clears status bits 4608 and, when move_flags has bit 0x40, the mode, updates the rider's animation,
   then either resets the sprite state (target_angle bit 0 clear, status bit 15 set or animation
   non-zero) or sets the next slot's y_fraction to 1 and substep to 3. */
void horse_rider_update(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count_3, uint32_t *p_source_data, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	OBJECT(horse_rider)->status &= 0xEDFFu;
	if ((OBJECT(horse_rider)->move_flags & 0x40u) != 0u)
		OBJECT(horse_rider)->mode = 0u;
	horse_rider_update_animation(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_count_3, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2);
	if ((OBJECT(horse_rider)->target_angle & 1u) == 0u || (OBJECT(horse_rider)->status & 0x8000u) != 0u || OBJECT(horse_rider)->animation != 0u)
	{
		*p_carry = reset_sprite_state(horse_rider);
		return;
	}
	OBJECT(horse_rider + 0x80u)->y_fraction = 1u;
	*p_carry = 0u;
	OBJECT(horse_rider)->sub_step = 3u;
}

/* When section_flags bit 7 is set it defers to horse_rider_check_spawn_or_advance; otherwise it counts
   down the rider's two-stage timer (y_fraction, then the low byte of y_speed) and when it runs out
   either calls reset_sprite_state or, if controls bit 4 is set, spawns the player with facing and sets
   substep to 1. */
void update_horse_rider_timers(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_source_data_3, uint32_t *p_carry_flag, uint32_t *p_carry)
{
	uint8_t y_speed_low_byte = 0;
	uint16_t y_fraction = 0;

	if ((section_flags & 0x80u) != 0u)
	{
		horse_rider_check_spawn_or_advance(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, p_carry);
		return;
	}
	y_fraction = OBJECT(horse_rider + 0x80u)->y_fraction;
	*p_carry = y_fraction == 0u;
	OBJECT(horse_rider + 0x80u)->y_fraction = y_fraction - 1u;
	if (y_fraction == 1u)
	{
		if ((uint8_t)OBJECT(horse_rider + 0x80u)->y_speed == 0u)
		{
			*p_sprite_index = (*p_sprite_index & ~0xFFu) | OBJECT(horse_rider)->controls;
			if ((*p_sprite_index & 0x10u) == 0u)
			{
				*p_carry = reset_sprite_state(horse_rider);
				return;
			}
		}
		else
		{
			y_speed_low_byte = (uint8_t)OBJECT(horse_rider + 0x80u)->y_speed;
			OBJECT(horse_rider + 0x80u)->y_speed = (OBJECT(horse_rider + 0x80u)->y_speed & 0xFF00u) | (y_speed_low_byte - 1u & 0xFFu);
			if (y_speed_low_byte == 1u)
			{
				*p_sprite_index = (*p_sprite_index & ~0xFFu) | OBJECT(horse_rider)->controls;
				if ((*p_sprite_index & 0x10u) == 0u)
				{
					*p_carry = reset_sprite_state(horse_rider);
					return;
				}
			}
		}
		if ((OBJECT(horse_rider)->move_flags & 0x40u) != 0u && (OBJECT(horse_rider)->move_flags & 1u) == 0u && (uint8_t)(OBJECT(horse_rider + 0x80u)->animations >> 24u) != 0u)
			rider_spawn_with_facing(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag);
		OBJECT(horse_rider)->frame_time = 0u;
		*p_carry = 0u;
		OBJECT(horse_rider)->sub_step = 1u;
	}
}

/* Resets the object's effect counters, clears a flag, resets the timer, and sets the object's animation
   state to four. */
uint32_t reset_sprite_state(uint32_t object)
{
	OBJECT(object + 0x80u)->y_speed &= 0xFFu;
	OBJECT(object + 0x80u)->y_speed &= 0xFF00u;
	OBJECT(object)->status &= 0xEDFFu;
	if ((OBJECT(object)->move_flags & 0x40u) != 0u)
		OBJECT(object)->mode = 0u;
	OBJECT(object + 0x80u)->y_fraction = 0x78u;
	OBJECT(object)->sub_step = 4u;
	return 0u;
}

/* Processes the horse rider's state: checks spawn or advance, counts down a timer, and loads sprites and
   spawns the next wave when the timer expires. */
void horse_rider_process_state(uint32_t horse_rider, uint32_t *p_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_state, uint32_t *p_carry)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t direction = 0;
	uint16_t status_flags_masked = 0, y_fraction = 0;

	if ((section_flags & 0x80u) != 0u)
	{
		if ((OBJECT(horse_rider)->terrain_flags & 0x1000u) == 0u)
		{
			horse_rider_check_spawn_or_advance(horse_rider, p_flags, p_sprite_index, p_sprite_attributes, p_sprite_data, p_sprite_count, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_state, p_carry);
			return;
		}
		return;
	}
	if (OBJECT(horse_rider)->direction != 2u)
	{
		direction = OBJECT(horse_rider)->direction;
		*p_carry = direction < 6u;
		if (direction != 6u)
		{
			return;
		}
	}
	*p_flags = (*p_flags & ~0xFFFFu) | OBJECT(horse_rider)->status;
	status_flags_masked = *p_flags & 0xAC7Fu;
	*p_carry = 0u;
	*p_flags = (*p_flags & ~0xFFFFu) | status_flags_masked;
	probe_x_8_15 = *p_flags;
	if (status_flags_masked != 0u)
	{
		return;
	}
	y_fraction = OBJECT(horse_rider + 0x80u)->y_fraction;
	*p_carry = y_fraction == 0u;
	OBJECT(horse_rider + 0x80u)->y_fraction = y_fraction - 1u;
	if (y_fraction != 1u)
	{
		return;
	}
	OBJECT(horse_rider + 0x80u)->y_speed &= 0xFFu;
	OBJECT(horse_rider + 0x80u)->y_speed &= 0xFF00u;
	OBJECT(horse_rider)->status &= 0xEFFFu;
	horse_rider_load_sprites(horse_rider, &ignored, p_sprite_count, &ignored_2, &ignored_3, &ignored_4);
	player_spawn_and_next_wave(horse_rider, p_flags, p_sprite_index, p_sprite_attributes, p_sprite_data, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_state, p_carry);
}

/* Spawns the player with facing (first resetting its angle, health byte and direction when it has no
   facing yet), then sets substep to 5 and state byte 0x12 if substep was 8 or kind is below 2, or
   substep 6 and state byte 0x13 otherwise, and spawns the next wave. */
void player_spawn_and_next_wave(uint32_t player, uint32_t *p_state_byte, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_member_counter, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if ((OBJECT(player)->move_flags & 1u) == 0u)
	{
		if ((uint8_t)(OBJECT(player + 0x80u)->animations >> 24u) == 0u)
		{
			OBJECT(player)->angle = 0x40u;
			OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0x40000000u;
			OBJECT(player)->health &= 0xFF00u;
			OBJECT(player)->direction = 2u;
			advance_sprite_scroll(player);
			rider_spawn_with_facing(player, &ignored, p_sprite_index, &ignored_2, p_sprite_flags, p_member_counter, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
		}
	}
	else
	{
		OBJECT(player)->status &= ~1u;
		if ((section_flags & 0x80u) == 0u)
		{
			advance_sprite_scroll(player);
			rider_spawn_with_facing(player, &ignored, p_sprite_index, &ignored_2, p_sprite_flags, p_member_counter, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
		}
		else
		{
			OBJECT(player)->status |= 0x8000u;
			advance_sprite_scroll(player);
			rider_spawn_with_facing(player, &ignored, p_sprite_index, &ignored_2, p_sprite_flags, p_member_counter, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
		}
	}
	OBJECT(player)->status &= 0xEDFFu;
	if (OBJECT(player)->sub_step == 8u || OBJECT(player)->kind < 2u)
	{
		OBJECT(player)->sub_step = 5u;
		*p_state_byte = 0x12u;
		player_spawn_next_wave(player, p_state_byte, p_sprite_index, p_animation_link, p_sprite_flags, p_member_counter, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
	}
	else
	{
		OBJECT(player)->sub_step = 6u;
		*p_state_byte = 0x13u;
		player_spawn_next_wave(player, p_state_byte, p_sprite_index, p_animation_link, p_sprite_flags, p_member_counter, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
	}
}

/* When none of the rider's blocking status bits are set, clears its two counters and its 4096 status
   bit, loads its sprites and moves on with player_spawn_and_next_wave. */
void horse_rider_check_spawn_or_advance(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_member_counter, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_state, uint32_t *p_carry)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t status_flags_masked = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | OBJECT(horse_rider)->status;
	status_flags_masked = *p_sprite_flags & 0x2C7Fu;
	*p_carry = 0u;
	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | status_flags_masked;
	probe_x_8_15 = *p_sprite_flags;
	if (status_flags_masked == 0u)
	{
		OBJECT(horse_rider + 0x80u)->y_speed &= 0xFFu;
		OBJECT(horse_rider + 0x80u)->y_speed &= 0xFF00u;
		OBJECT(horse_rider)->status &= 0xEFFFu;
		horse_rider_load_sprites(horse_rider, &ignored, p_source_data, &ignored_2, &ignored_3, &ignored_4);
		player_spawn_and_next_wave(horse_rider, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_member_counter, p_object_slot, p_spawn_offset, p_source_data_2, p_state, p_carry);
	}
}

/* Checks the horse rider's facing and spawn flags, then either spawns with facing or calls
   check_spawn_or_advance. */
void horse_rider_face_and_spawn(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_count, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_state)
{
	uint32_t ignored_4 = 0;
	uint16_t status = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint16_t facing_bit = 0;

	status = OBJECT(horse_rider)->status;
	*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | status;
	if ((status & 0x87Cu) == 0u)
	{
		facing_bit = *p_sprite_index & 1u;
		*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | facing_bit;
		if (facing_bit == 0u)
			horse_rider_check_spawn_or_advance(horse_rider, &ignored, p_sprite_index, p_sprite_attributes, p_sprite_data, p_sprite_count, &ignored_2, p_object_slot, &ignored_3, p_source_data_2, p_state, &ignored_4);
		else
		{
			OBJECT(horse_rider)->status &= ~1u;
			advance_sprite_scroll(horse_rider);
			rider_spawn_with_facing(horse_rider, &ignored, p_sprite_index, p_sprite_attributes, p_sprite_data, &ignored_2, p_object_slot, &ignored_3, p_source_data_2, p_state);
		}
	}
}

/* Once the player's frame_time has run out, advances its substep, loads the horse rider's sprites and
   spawns the next wave with state byte 0x13. */
void player_increment_wave_and_spawn(uint32_t player, uint32_t *p_state_byte, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	*p_carry = 0u;
	if (OBJECT(player)->frame_time == 0u)
	{
		OBJECT(player)->sub_step++;
		horse_rider_load_sprites(player, &ignored, p_sprite_count, &ignored_2, &ignored_3, &ignored_4);
		*p_state_byte = 0x13u;
		player_spawn_next_wave(player, p_state_byte, p_sprite_index, p_animation_link, p_sprite_flags, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
	}
}

/* Spawns a player group for the horse rider, loading sprites and selecting the facing direction based on
   the player state. */
void horse_rider_spawn_group(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_spawn_result, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_spawn_data, uint32_t *p_carry)
{
	uint32_t ignored = 0, ignored_2 = 0;

	*p_carry = 0u;
	if (OBJECT(horse_rider)->frame_time != 0u)
		skip_horse_rider_substate();
	else
	{
		horse_rider_load_sprites(horse_rider, p_sprite_index, p_spawn_result, &ignored, &ignored_2, p_spawn_data);
		select_rider_group_facing_direction(horse_rider, p_sprite_index, p_sprite_flags, p_count, p_count_3, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_data);
		OBJECT(horse_rider + 0x80u)->y_fraction = 0x78u;
		OBJECT(horse_rider)->sub_step = 0u;
		OBJECT(horse_rider)->ride_state = 0u;
		*p_carry = 0u;
		OBJECT(horse_rider)->mode = 0u;
		skip_horse_rider_substate();
	}
}

/* Does nothing; the horse rider handlers call it to leave early while frame_time is still running. */
void skip_horse_rider_substate(void)
{
}

/* Waits while the player's ready flag is set, otherwise copies the ready value, increments the wave
   counter, sets a sprite flag, loads sprites, and spawns the next wave. */
void player_wait_or_spawn_next_wave(uint32_t player, uint32_t *p_state_byte, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_active_flag, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry_value, uint32_t *p_carry)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	*p_carry = 0u;
	if (OBJECT(player)->frame_time != 0u)
		skip_horse_rider_substate();
	else
	{
		OBJECT(player)->ride_state = OBJECT(player)->start_ride_state;
		OBJECT(player)->sub_step++;
		OBJECT(player)->status |= 0x1000u;
		horse_rider_load_sprites(player, &ignored, p_sprite_count, &ignored_2, &ignored_3, &ignored_4);
		*p_state_byte = 0x11u;
		player_spawn_next_wave(player, p_state_byte, p_sprite_index, p_animation_link, p_sprite_flags, p_source_data, p_active_flag, p_source_data_2, p_object_slot, p_carry_value, p_carry);
	}
}

/* Waits while frame_time is running; when it is zero clears the rider's 4096 status bit and its
   counters, loads its sprites and moves on with player_spawn_and_next_wave. */
void horse_rider_transition_check(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_state, uint32_t *p_carry)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	*p_carry = 0u;
	if (OBJECT(horse_rider)->frame_time != 0u)
		skip_horse_rider_substate();
	else
	{
		OBJECT(horse_rider)->status &= 0xEFFFu;
		OBJECT(horse_rider + 0x80u)->y_speed &= 0xFFu;
		OBJECT(horse_rider + 0x80u)->y_speed &= 0xFF00u;
		OBJECT(horse_rider)->status &= 0xEFFFu;
		horse_rider_load_sprites(horse_rider, &ignored, p_source_data, &ignored_2, &ignored_3, &ignored_4);
		player_spawn_and_next_wave(horse_rider, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_active_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_state, p_carry);
	}
}

/* Spawns a mounted horse rider group, loads sprites, and spawns the player group with the correct
   direction. */
void horse_rider_mount_rider(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_spawn_result, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_spawn_data, uint32_t *p_carry)
{
	uint32_t ignored = 0;

	*p_carry = 0u;
	if (OBJECT(horse_rider)->frame_time != 0u)
		skip_horse_rider_substate();
	else
	{
		OBJECT(horse_rider)->status &= 0xEFFFu;
		horse_rider_spawn_mounted(horse_rider, &ignored, p_count_3, p_spawn_result, p_active_flag, p_spawn_data);
		*p_sprite_index = animation_pairs_055b30[OBJECT(horse_rider)->direction];
		probe_x_8_15 = *p_sprite_index;
		rider_group_spawn_with_direction(horse_rider, p_sprite_index, p_sprite_flags, p_count, p_count_3, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_data, p_carry);
		*p_carry = reset_sprite_state(horse_rider);
	}
}

/* Sets up the player's position and facing direction, then enters the horse rider into the scene or
   spawns the first group. */
void player_enter_state(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_sprite_attributes, uint32_t *p_facing_direction, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | OBJECT(player)->status;
	if ((*p_sprite_index & 0x2000u) != 0u)
	{
		probe_x_8_15 = *p_sprite_index;
		setup_player_first_group(player, p_sprite_index, &ignored, &ignored_2, p_sprite_attributes, p_facing_direction, p_active_flag, &ignored_3, &ignored_4, &ignored_5, p_carry_data, p_carry);
		horse_rider_enter_state(player, p_sprite_index, p_sprite_flags, p_count_3, p_sprite_attributes, p_facing_direction, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry_data, p_carry);
		return;
	}
	*p_carry = 0u;
	if ((uint8_t)(OBJECT(player)->health >> 8u) != 0u)
	{
		probe_x_8_15 = *p_sprite_index;
		return;
	}
	probe_x_8_15 = *p_sprite_index;
	setup_player_first_group(player, p_sprite_index, p_sprite_flags, p_count_3, p_sprite_attributes, p_facing_direction, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry_data, p_carry);
}

/* Sets up the player's position, sprite size, facing direction and scroll coordinates, then calls
   player_spawn_first_group if a sprite index is present. */
void setup_player_first_group(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_y_position, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_facing_direction, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_counter_wrapped)
{
	uint32_t source_object = 0, sprite_size_bits = 0, sprite_y_offset = 0;
	uint8_t sub_step = 0;

	source_object = OBJECT(player + 0x80u)->source;
	*p_sprite_attributes = (*p_sprite_attributes & ~0xFFu) | (uint8_t)OBJECT(player + 0x80u)->y_acceleration;
	*p_sprite_attributes = *p_sprite_attributes & ~0xFFFCu;
	sprite_size_bits = m68k_shift(M68K_LSL, 1u, (uint8_t)*p_sprite_attributes, 0u, 8);
	OBJECT(source_object)->combat_detail &= ~0xFu;
	OBJECT(source_object)->combat_detail |= sprite_size_bits;
	OBJECT(source_object)->state = 3u;
	*p_facing_direction = 0x40u;
	*p_sprite_attributes = (*p_sprite_attributes & ~0xFFFFu) | 0x300u;
	probe_tile_kind_0_15 = *p_sprite_attributes;
	*p_sprite_index = (*p_sprite_index & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	set_sprite_size_and_offset(p_sprite_index, &sprite_y_offset);
	*p_y_position = 0xFFEEu;
	if ((OBJECT(player)->health & 0x10u) != 0u)
	{
		*p_facing_direction = (uint8_t)(0u - *p_facing_direction);
		*p_sprite_attributes = (*p_sprite_attributes & ~0xFFFFu) | (uint16_t)(0u - *p_sprite_attributes);
		probe_tile_kind_0_15 = *p_sprite_attributes;
		*p_y_position = (uint16_t)(0u - *p_y_position);
	}
	*p_y_position = (uint16_t)(*p_y_position + OBJECT(player)->x);
	probe_y_0_15 = *p_y_position;
	sprite_y_offset = (uint16_t)(sprite_y_offset + OBJECT(player)->y);
	second_probe_x_0_15 = sprite_y_offset;
	OBJECT(source_object)->x = *p_y_position;
	OBJECT(source_object)->y = sprite_y_offset;
	OBJECT(source_object)->angle = *p_facing_direction;
	OBJECT(source_object)->x_acceleration = 0;
	OBJECT(source_object)->y_acceleration = -0x40;
	OBJECT(source_object)->x_speed = *p_sprite_attributes;
	OBJECT(source_object)->y_speed = 0x400;
	OBJECT(player)->angle_offset |= 0x80u;
	if (*p_sprite_index != 0u)
		player_spawn_first_group(player, p_sprite_index, p_y_position, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	sub_step = OBJECT(player)->sub_step;
	*p_counter_wrapped = (uint8_t)(sub_step + 1u) < sub_step;
	OBJECT(player)->sub_step = sub_step + 1u;
	ground_distance_0_7 = *p_facing_direction;
}

/* Updates the horse rider's animation based on its state flags, loading sprite sequences and spawning
   player groups when the rider is in the correct state. */
void horse_rider_update_animation(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_member_counter, uint32_t *p_source_data, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_source_data_2)
{
	uint32_t ignored_6 = 0;
	uint16_t riding_frame_offset = 0, shooting_frame_offset = 0;
	uint32_t animation_frame_number = 0, frame_index = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if ((OBJECT(horse_rider)->target_angle & 2u) != 0u && (OBJECT(horse_rider)->move_flags & 0x10u) == 0u)
	{
		if ((OBJECT(horse_rider)->move_flags & 8u) != 0u)
		{
			*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | OBJECT(horse_rider)->status;
			probe_x_8_15 = *p_sprite_index;
			if ((*p_sprite_index & 1u) == 0u)
			{
				if ((*p_sprite_index & 0x402u) != 0u)
				{
					animation_frame_number = OBJECT(horse_rider + 0x80u)->frame_number;
					shooting_frame_offset = (uint16_t)(animation_frame_number - 0xCBu);
					if (shooting_frame_offset < 2u)
						animation_frame_number = (uint16_t)(shooting_frame_offset + 0x12Du);
					probe_y_0_15 = (uint8_t)(OBJECT(horse_rider)->health >> 8u);
					probe_x_8_15 = animation_frame_number;
					spawn_rider_first_members(horse_rider, &animation_frame_number, &ignored_4, p_sprite_attributes, p_member_counter, &ignored_5, &ignored_2, &ignored_3, p_source_data_2);
				}
				else
				{
					frame_index = OBJECT(horse_rider + 0x80u)->frame_number;
					riding_frame_offset = (uint16_t)(frame_index - 0xCDu);
					if (riding_frame_offset < 8u)
						frame_index = (uint16_t)(riding_frame_offset + 0x12Fu);
					probe_y_0_15 = (uint8_t)(OBJECT(horse_rider)->health >> 8u);
					probe_x_8_15 = frame_index;
					spawn_rider_first_members(horse_rider, &frame_index, &ignored_4, p_sprite_attributes, p_member_counter, &ignored_5, &ignored_2, &ignored_3, p_source_data_2);
					OBJECT(horse_rider)->table = steve_scripts_81_ADDRESS + (((OBJECT(horse_rider + 0x80u)->frame_number - 0x12Fu + 1u) & 7u) << 2);
				}
				*p_sprite_index = player_rider_direction_sprites[OBJECT(horse_rider)->direction];
				probe_x_8_15 = *p_sprite_index;
				rider_group_spawn_with_direction(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_member_counter, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2, &ignored_6);
			}
		}
		else if ((OBJECT(horse_rider)->move_flags & 1u) != 0u)
		{
			horse_rider_load_sprites(horse_rider, p_sprite_index, p_sprite_count, p_sprite_table, p_sprite_data, p_source_data_2);
			*p_animation_link = IN_PAGE(*p_animation_link, OBJECT(horse_rider)->direction);
			*p_animation_link = LINKED(*p_animation_link, *p_animation_link & 0xFFu);
			*p_animation_link = LINKED(*p_animation_link, (uint16_t)(*p_animation_link - 2u));
			probe_y_0_15 = *p_animation_link;
			if ((uint16_t)*p_animation_link < 5u)
			{
				*p_sprite_index = TABLE32(animation_pairs_055b50, (uint32_t)(int16_t)(*p_animation_link << 2));
				probe_x_8_15 = *p_sprite_index;
				rider_group_spawn_with_direction(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_member_counter, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2, &ignored_6);
			}
		}
		else
		{
			horse_rider_load_sprites(horse_rider, &ignored, p_sprite_count, &ignored_2, &ignored_3, p_source_data_2);
			*p_sprite_index = animation_pairs_055b30[OBJECT(horse_rider)->direction];
			probe_x_8_15 = *p_sprite_index;
			rider_group_spawn_with_direction(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_member_counter, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2, &ignored_6);
		}
	}
}

/* Checks whether the horse rider is idle and ready to dismount, loading frame data and then stepping
   down or dismounting. */
void horse_rider_dismount_check(uint32_t horse_rider, uint32_t *p_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_count, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_state)
{
	uint16_t animation_state_mask = 0;

	*p_flags = (*p_flags & ~0xFFFFu) | OBJECT(horse_rider)->status;
	*p_sprite_index = (uint16_t)*p_flags;
	animation_state_mask = *p_flags & 0xAA74u;
	*p_flags = (*p_flags & ~0xFFFFu) | animation_state_mask;
	if (animation_state_mask == 0u && (OBJECT(horse_rider)->target_angle & 1u) != 0u)
	{
		*p_flags = (*p_flags & ~0xFFu) | OBJECT(horse_rider)->controls;
		if ((*p_flags & 0x10u) != 0u && OBJECT(horse_rider)->angle_offset == 0u)
		{
			load_object_frame_data(*p_flags, horse_rider);
			if (OBJECT(horse_rider)->ride_state != 0u)
				horse_rider_step_down(horse_rider, p_flags, p_sprite_index, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data_2, p_state);
			else
				horse_rider_dismount_or_step_down(horse_rider, p_flags, p_sprite_index, p_sprite_attributes, p_sprite_data, p_sprite_count, p_object_slot, p_source_data_2, p_state);
		}
	}
}

/* Takes the low nibble of frame_index and, when it is not zero, reads a four-byte table entry and stores
   its angle, animation byte, health byte (unless its top bit is set) and direction in the object; for
   nibble zero it sets direction to 4 or 6 from the facing bit of health and derives angle and the
   animation byte from it. */
void load_object_frame_data(uint8_t frame_index, uint32_t object)
{
	uint8_t direction_and_angle_byte = 0, frame_byte = 0;
	uint16_t facing_direction = 0;
	uint32_t frame_table_cursor = 0;
	uint16_t frame_nibble = 0;

	frame_table_cursor = horse_rider_facing_records_base_ADDRESS;
	frame_nibble = frame_index & 0xFu;
	facing_direction = frame_nibble;
	if (frame_nibble != 0u)
	{
		frame_table_cursor += (uint16_t)(facing_direction << 2);
		OBJECT(object)->angle = HORSE_RIDER_FACING_RECORD(frame_table_cursor)->angle;
		frame_table_cursor++;
		OBJECT(object + 0x80u)->animations = (OBJECT(object + 0x80u)->animations & 0xFFFFFFu) | ((HORSE_RIDER_FACING_RECORD(frame_table_cursor - 0x1u)->animation_angle & 0xFFu) << 24u);
		frame_table_cursor++;
		frame_byte = HORSE_RIDER_FACING_RECORD(frame_table_cursor - 0x2u)->health_bits;
		frame_table_cursor++;
		if ((frame_byte & 0x80u) == 0u)
			OBJECT(object)->health = (OBJECT(object)->health & 0xFF00u) | (frame_byte & 0xFFu);
		OBJECT(object)->direction = HORSE_RIDER_FACING_RECORD(frame_table_cursor - 0x3u)->direction;
		return;
	}
	direction_and_angle_byte = (((uint8_t)OBJECT(object)->health & 0x10u) >> 3) + 4u;
	OBJECT(object)->direction = direction_and_angle_byte;
	direction_and_angle_byte = (uint8_t)(direction_and_angle_byte << 5);
	OBJECT(object)->angle = direction_and_angle_byte;
	OBJECT(object + 0x80u)->animations = (OBJECT(object + 0x80u)->animations & 0xFFFFFFu) | ((direction_and_angle_byte & 0xFFu) << 24u);
}

/* Checks whether the horse rider should spawn or dismount based on its state and flags, delegating to
   the appropriate spawn or step-down function. */
void horse_rider_init_spawn_check(uint32_t horse_rider, uint32_t *p_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_count, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_state)
{
	uint32_t ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t animation_state_mask = 0;

	*p_flags = (*p_flags & ~0xFFFFu) | OBJECT(horse_rider)->status;
	*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | (uint16_t)*p_flags;
	probe_y_0_15 = *p_sprite_index;
	animation_state_mask = *p_flags & 0xEA24u;
	*p_flags = (*p_flags & ~0xFFFFu) | animation_state_mask;
	if (animation_state_mask == 0u && (section_flags & 0x80u) == 0u && OBJECT(horse_rider)->ride_state != 4u && OBJECT(horse_rider)->animation == 0u)
	{
		*p_flags = (*p_flags & ~0xFFu) | OBJECT(horse_rider)->script_position;
		if ((*p_flags & 0x10u) != 0u)
		{
			if (OBJECT(horse_rider)->angle_offset != 0u)
				select_sprite_index_and_spawn_player_groups(horse_rider, p_flags, p_sprite_index, p_sprite_attributes, p_sprite_data, &ignored, p_object_slot, &ignored_2, p_source_data_2, p_state, &ignored_3);
			else if (OBJECT(horse_rider)->ride_state != 0u)
				horse_rider_step_down(horse_rider, p_flags, p_sprite_index, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data_2, p_state);
			else
				horse_rider_dismount_or_step_down(horse_rider, p_flags, p_sprite_index, p_sprite_attributes, p_sprite_data, p_sprite_count, p_object_slot, p_source_data_2, p_state);
		}
	}
}

/* Handles the horse rider's dismount or step-down transition, spawning the dismount group or stepping
   down, or loading the next wave of sprites. */
void horse_rider_dismount_or_step_down(uint32_t horse_rider, uint32_t *p_state_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_animation_link, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if ((OBJECT(horse_rider)->move_flags & 0x40u) != 0u)
	{
		OBJECT(horse_rider)->ride_state = OBJECT(horse_rider)->start_ride_state;
		OBJECT(horse_rider)->frame_time = 0u;
		OBJECT(horse_rider)->sub_step = 1u;
		horse_rider_spawn_dismount(horse_rider, p_state_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2);
		return;
	}
	if ((OBJECT(horse_rider)->move_flags & 0x10u) != 0u)
	{
		OBJECT(horse_rider)->ride_state = OBJECT(horse_rider)->start_ride_state;
		horse_rider_step_down(horse_rider, p_state_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2);
		return;
	}
	if ((OBJECT(horse_rider)->status & 0x1000u) == 0u)
		player_load_sprites_next_wave(horse_rider, p_state_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_animation_link, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2);
	OBJECT(horse_rider)->sub_step = 1u;
}

/* Resets the rider's frame_time and sets substep to 1, spawning the dismount group when move_flags says
   dismount and not step down. */
void horse_rider_step_down(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	OBJECT(horse_rider)->frame_time = 0u;
	OBJECT(horse_rider)->sub_step = 1u;
	if ((OBJECT(horse_rider)->move_flags & 0x40u) != 0u && (OBJECT(horse_rider)->move_flags & 0x10u) == 0u)
		horse_rider_spawn_dismount(horse_rider, p_sprite_index, p_sprite_flags, p_count, p_count_3, p_active_flag, p_source_data, p_source_data_2);
}

/* Spawns a dismounting horse rider group with the appropriate sprite index, clearing the facing-left
   flag and spawning the correct group based on the dismount state. */
void horse_rider_spawn_dismount(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if ((OBJECT(horse_rider)->move_flags & 1u) == 0u)
	{
		if ((OBJECT(horse_rider)->status & 0x402u) != 0u)
		{
			*p_sprite_index = 0x14u;
			probe_x_8_15 = 0x14u;
			if ((uint8_t)(OBJECT(horse_rider + 0x80u)->animations >> 24u) == 0u)
			{
				*p_sprite_index = 0x46u;
				probe_x_8_15 = 0x46u;
			}
			spawn_rider_group_plain(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2);
		}
		else
		{
			OBJECT(horse_rider)->status &= ~0x80u;
			OBJECT(horse_rider)->mode = 0u;
			*p_sprite_index = 1u;
			probe_x_8_15 = 1u;
			if ((uint8_t)(OBJECT(horse_rider + 0x80u)->animations >> 24u) == 0u)
			{
				*p_sprite_index = 0x45u;
				probe_x_8_15 = 0x45u;
			}
			spawn_rider_group_plain(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2);
		}
	}
}

/* Picks a sprite index from the player's status bits (zeroing its speeds and accelerations unless bit
   0x402 is set), spawns its first group and its second group, then sets status bit 0x200, clears bit
   0x80 and sets substep to 10. */
void select_sprite_index_and_spawn_player_groups(uint32_t player, uint32_t *p_action_type, uint32_t *p_sprite_word, uint32_t *p_y_position, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, sprite_index = 0;

	sprite_index = 0x20u;
	*p_sprite_word = (*p_sprite_word & ~0xFFFFu) | OBJECT(player)->status;
	if ((*p_sprite_word & 1u) == 0u)
	{
		if ((*p_sprite_word & 0x402u) == 0u)
		{
			OBJECT(player)->x_acceleration = 0;
			OBJECT(player)->x_speed = 0;
			OBJECT(player)->y_acceleration = 0;
			OBJECT(player)->y_speed = 0;
		}
		else
			sprite_index = 0x33u;
	}
	else
	{
		sprite_index = 0x31u;
		OBJECT(player)->x_acceleration = 0;
		OBJECT(player)->x_speed = 0;
		OBJECT(player)->y_acceleration = 0;
		OBJECT(player)->y_speed = 0;
	}
	player_spawn_first_group(player, &sprite_index, p_sprite_word, &ignored, p_sprite_flags, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
	rider_group_spawn_facing_right(player, p_action_type, p_y_position, p_sprite_flags, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2, p_carry);
	OBJECT(player)->status |= 0x200u;
	OBJECT(player)->status &= ~0x80u;
	*p_carry = 0u;
	OBJECT(player)->sub_step = 0xAu;
}

/* Loads the player's sprites and spawns the next wave with state byte 0x11, then sets status bits 4608
   and copies start_ride_state into ride_state. */
void player_load_sprites_next_wave(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t ignored_5 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	horse_rider_load_sprites(player, &ignored, p_sprite_count, &ignored_2, &ignored_3, &ignored_4);
	*p_sprite_index = 0x11u;
	player_spawn_next_wave(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &ignored_5);
	OBJECT(player)->status |= 0x1200u;
	OBJECT(player)->ride_state = OBJECT(player)->start_ride_state;
}

/* When the rider's animation byte is set it only loads its sprites; otherwise it spawns the plain group
   with index 0x46 or 0x45 (by status bits) and clears status bit 0x80. */
void horse_rider_spawn_mounted(uint32_t horse_rider, uint32_t *p_animation_link, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count_3, uint32_t *p_source_data_2)
{
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if ((uint8_t)(OBJECT(horse_rider + 0x80u)->animations >> 24u) != 0u)
	{
		horse_rider_load_sprites(horse_rider, &ignored_5, p_sprite_count, &ignored_3, &ignored_4, p_source_data_2);
		return;
	}
	if ((OBJECT(horse_rider)->status & 0x402u) != 0u)
	{
		count = 0x46u;
		probe_x_8_15 = 0x46u;
	}
	else
	{
		count = 0x45u;
		probe_x_8_15 = 0x45u;
	}
	spawn_rider_group_plain(horse_rider, &count, p_animation_link, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
	OBJECT(horse_rider)->status &= ~0x80u;
}

/* Unused: Initializes a horse rider's sprite state and calls horse_rider_spawn_facing_right to spawn it. */
void horse_rider_reset_and_spawn_facing_right(uint32_t sprite_attributes, uint32_t horse_rider)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	OBJECT(horse_rider)->x_acceleration = 0;
	OBJECT(horse_rider)->x_speed = 0;
	OBJECT(horse_rider)->countdown_byte = 0u;
	OBJECT(horse_rider)->status |= 0x2002u;
	OBJECT(horse_rider)->status &= ~0x181u;
	OBJECT(horse_rider)->counter = 1u;
	OBJECT(horse_rider)->delay_byte = 2u;
	OBJECT(horse_rider + 0x80u)->delay = 0x600u;
	OBJECT(horse_rider)->y_acceleration = -0x40;
	OBJECT(horse_rider)->y_speed = 0;
	OBJECT(horse_rider + 0x80u)->rest_y_fixed = OBJECT(horse_rider)->y_fixed;
	OBJECT(horse_rider + 0x80u)->terrain_flags = OBJECT(horse_rider)->terrain_flags;
	horse_rider_spawn_facing_right(horse_rider, &ignored, &ignored_2, &ignored_3, &sprite_attributes, &ignored_4, &ignored_5, &ignored_6);
}

/* Spawns a horse rider group facing right, setting the sprite index based on the rider state and
   configuring the scroll position and animation timers. */
void horse_rider_spawn_facing_right(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t ignored_6 = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	count = 0x12u;
	probe_x_8_15 = 0x12u;
	if (OBJECT(horse_rider)->kind == 3u && stage_number == 4u && (uint8_t)(OBJECT(horse_rider + 0x80u)->animations >> 16u) != 0u)
	{
		count = 0x68u;
		probe_x_8_15 = 0x68u;
	}
	spawn_rider_group_plain(horse_rider, &count, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
	OBJECT(horse_rider)->step = OBJECT(horse_rider)->frame_time;
	rider_group_spawn_facing_right(horse_rider, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, p_active_flag, &ignored_4, p_source_data, p_source_data_2, &ignored_6);
	advance_sprite_scroll(horse_rider);
	OBJECT(horse_rider)->box_width = 6u;
	OBJECT(horse_rider)->box_height = 0xBu;
	OBJECT(horse_rider)->box_offset_x = 0;
	OBJECT(horse_rider)->box_offset_y = 0;
}

/* Sets the player's position to the screen centre and reappears it with a group of riders or guards. */
void player_reappear_center_right(uint32_t player, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	*p_y_position = 0x600u;
	player_reappear_with_group(player, p_x_position, p_y_position, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_source_data, p_object_slot, p_carry_data, p_carry);
}

/* Stores the spawn offset and spawn flags as the player's delay and countdown, sets status bit 2 and
   clears bits 0x1A1, sets counter 1 and an upward y_acceleration, remembers its y_fixed as rest_y_fixed,
   then spawns a group with sound. */
void player_reappear_with_group(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_spawn_offset, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint16_t spawn_flags = (uint16_t)*p_spawn_flags;
	uint16_t spawn_offset = (uint16_t)*p_spawn_offset;
	uint32_t unused_spawn_flags = 0, unused_spawn_offset = 0;

	OBJECT(player + 0x80u)->delay = spawn_offset;
	OBJECT(player + 0x80u)->link &= 0x80FFFFFFu;
	OBJECT(player + 0x80u)->link = (OBJECT(player + 0x80u)->link & 0xFFFFFFu) | (((uint8_t)(OBJECT(player + 0x80u)->link >> 24u) | second_probe_x_0_15 & 0xFFu) << 24u);
	OBJECT(player + 0x80u)->countdown = spawn_flags;
	OBJECT(player)->countdown_byte = 0u;
	OBJECT(player)->status |= 2u;
	OBJECT(player)->status &= ~0x1A1u;
	OBJECT(player)->counter = 1u;
	OBJECT(player)->y_acceleration = -0x40;
	OBJECT(player + 0x80u)->rest_y_fixed = OBJECT(player)->y_fixed;
	*p_spawn_flags = unused_spawn_flags;
	*p_spawn_offset = unused_spawn_offset;
	player_spawn_group_with_sound(player, p_spawn_flags, p_spawn_offset, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, p_carry);
}

/* Checks whether the player has reached the right side of the screen and triggers its reappear with a
   group when it does. */
void player_check_right_reappear(uint32_t player, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint16_t masked_right_edge = 0;

	if ((OBJECT(player)->move_flags & 8u) != 0u)
	{
		player_spawn_riders_with_flags(player, p_x_position, p_y_position, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_source_data, p_object_slot, p_carry_data, p_carry);
		return;
	}
	*p_x_position = (*p_x_position & ~0xFFFFu) | OBJECT(player)->terrain_flags;
	masked_right_edge = *p_x_position & 0x4010u;
	*p_carry = 0u;
	*p_x_position = (*p_x_position & ~0xFFFFu) | masked_right_edge;
	if (masked_right_edge == 0u)
	{
		*p_x_position = (*p_x_position & ~0xFFFFu) | OBJECT(player)->terrain_flags;
		*p_x_position = *p_x_position & ~0xFFF0u;
		*p_carry = (uint16_t)*p_x_position == 0u;
		if ((uint16_t)*p_x_position != 1u)
		{
			*p_x_position = (*p_x_position & ~0xFFFFu) | 0x400u;
			probe_x_8_15 = *p_x_position;
			second_probe_x_0_15 = 0u;
			player_spawn_group_or_advance(player, p_x_position, p_y_position, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_source_data, p_object_slot, p_carry_data, p_carry);
			return;
		}
	}
	probe_x_8_15 = *p_x_position;
}

/* Sets the player to face right, places it at the left edge of the screen, and reappears it with a
   group. */
void player_face_right_enter(uint32_t player, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	set_object_facing_right_wide(player);
	*p_x_position = 0x200u;
	*p_y_position = 0u;
	second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | 2u;
	player_reappear_with_group(player, p_x_position, p_y_position, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_source_data, p_object_slot, p_carry_data, p_carry);
}

/* Checks whether the player has reached the left side of the screen and triggers its reappear with a
   group when it does. */
void player_check_left_reappear(uint32_t player, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_at_left_edge)
{
	uint16_t masked_left_edge = 0;

	if ((OBJECT(player)->move_flags & 8u) != 0u)
	{
		spawn_riders_with_direction_check(player, p_x_position, p_y_position, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_source_data, p_object_slot, p_carry_data, p_at_left_edge);
		return;
	}
	*p_x_position = (*p_x_position & ~0xFFFFu) | OBJECT(player)->terrain_flags;
	masked_left_edge = *p_x_position & 0x8020u;
	*p_at_left_edge = 0u;
	*p_x_position = (*p_x_position & ~0xFFFFu) | masked_left_edge;
	if (masked_left_edge == 0u)
	{
		*p_x_position = (*p_x_position & ~0xFFFFu) | OBJECT(player)->terrain_flags;
		*p_x_position = *p_x_position & ~0xFFF0u;
		*p_at_left_edge = (uint16_t)*p_x_position < 2u;
		if ((uint16_t)*p_x_position != 2u)
		{
			*p_x_position = (*p_x_position & ~0xFFFFu) | 0xFC00u;
			probe_x_8_15 = *p_x_position;
			second_probe_x_0_15 = 0x10u;
			player_spawn_group_or_advance(player, p_x_position, p_y_position, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_source_data, p_object_slot, p_carry_data, p_at_left_edge);
			return;
		}
	}
	probe_x_8_15 = *p_x_position;
}

/* Resets the walk counter and spawns a group with speed, or advances the player's action counter when
   the group flags are set. */
void player_spawn_group_or_advance(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_scroll_flags, uint32_t *p_tile_data, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_pattern, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint8_t animation = 0;
	uint16_t masked_group_flags = 0;

	clear_object_walk_counter(player);
	*p_scroll_flags = (*p_scroll_flags & ~0xFFFFu) | OBJECT(player)->status;
	masked_group_flags = *p_scroll_flags & 0x48u;
	*p_carry = 0u;
	*p_scroll_flags = (*p_scroll_flags & ~0xFFFFu) | masked_group_flags;
	probe_y_0_15 = *p_scroll_flags;
	if (masked_group_flags == 0u)
	{
		if ((OBJECT(player)->status & 0x200u) == 0u)
		{
			player_spawn_group_with_speed(player, p_sprite_index, p_scroll_flags, p_tile_data, p_tile_offset, p_scroll_offset, p_tile_pattern, p_source_data, p_source_data_2, p_carry_data, p_carry);
			return;
		}
		animation = (uint8_t)(second_probe_x_0_15 + 1u);
		OBJECT(player)->animation = animation;
		*p_sprite_index = (*p_sprite_index & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		OBJECT(player + 0x80u)->countdown = *p_sprite_index;
		*p_carry = 0u;
		OBJECT(player)->counter = 0x1Eu;
		second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | animation;
	}
}

/* Resets the player's scroll and throw state, sets its vertical speed, plays a sound, spawns the first
   and facing-right groups, then resets combat state. */
void player_spawn_group_with_speed(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_vertical_speed, uint32_t *p_tile_data, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_pattern, uint32_t *p_source_data, uint32_t *p_carry_data, uint32_t *p_sound_data, uint32_t *p_carry)
{
	uint16_t sprite_index = (uint16_t)*p_sprite_index;
	uint8_t sound_byte = 0;
	uint32_t first_group_sprite_index = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, right_group_sprite_index = 0, sound_data = 0;

	OBJECT(player)->countdown_byte = 0u;
	OBJECT(player)->delay_byte = 0xCu;
	OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | (second_probe_x_0_15 & 0xFFu);
	sprite_index = (sprite_index & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_vertical_speed = set_group_vertical_speed(sprite_index, *p_vertical_speed, player);
	advance_sprite_scroll(player);
	sound_byte = 2u;
	queue_or_play_sound(sound_byte, sound_data);
	OBJECT(player)->status |= 4u;
	OBJECT(player)->status &= ~0x181u;
	OBJECT(player)->counter = 0xAu;
	first_group_sprite_index = 4u;
	player_spawn_first_group(player, &first_group_sprite_index, p_vertical_speed, &ignored, p_tile_offset, p_scroll_offset, &ignored_2, &ignored_3, &ignored_4, p_sound_data);
	rider_group_spawn_facing_right(player, &right_group_sprite_index, p_tile_data, p_tile_offset, p_scroll_offset, p_tile_pattern, p_source_data, p_carry_data, p_sound_data, p_carry);
	OBJECT(player)->box_width = 8u;
	OBJECT(player)->box_height = 0xEu;
	OBJECT(player)->box_offset_x = 0;
	OBJECT(player)->box_offset_y = 0;
	*p_carry = reset_object_combat_state(player);
	*p_sprite_index = right_group_sprite_index;
}

/* Sets the player to face left, places it at the left edge of the screen, and reappears it with a group. */
void player_face_left_reappear(uint32_t player, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	set_object_facing_left_wide(player);
	*p_x_position = 0xFE00u;
	*p_y_position = 0u;
	second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | 2u;
	player_reappear_with_group(player, p_x_position, p_y_position, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_source_data, p_object_slot, p_carry_data, p_carry);
}

/* Spawns the player's first group; when target_angle bit 2 is set the sprite index first takes the value
   of its high byte. */
void player_spawn_group_mirrored(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_source_data_2)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if ((OBJECT(player)->target_angle & 2u) == 0u)
	{
		player_spawn_first_group(player, p_sprite_index, p_animation_link, &ignored, p_sprite_flags, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
		return;
	}
	*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | ((uint16_t)*p_sprite_index >> 8);
	player_spawn_first_group(player, p_sprite_index, p_animation_link, &ignored, p_sprite_flags, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
}

/* Spawns the player's first group, with the sprite index shifted down to its high byte when target_angle
   bit 2 is set or when start_ride_state is 2 and the animation byte is 0xE0. */
void player_spawn_group_reversed(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_source_data_2)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if ((OBJECT(player)->target_angle & 2u) != 0u || (OBJECT(player)->start_ride_state == 2u && (uint8_t)(OBJECT(player + 0x80u)->animations >> 24u) == 0xE0u))
	{
		*p_sprite_index = *p_sprite_index >> 8;
		player_spawn_first_group(player, p_sprite_index, p_animation_link, &ignored, p_sprite_flags, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
		return;
	}
	player_spawn_first_group(player, p_sprite_index, p_animation_link, &ignored, p_sprite_flags, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
}

/* Reads the player's first sprite word, sets up the action data and pointers, then calls
   spawn_player_group_with_action. */
void player_spawn_first_group(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t ignored = 0;
	uint32_t action_data = 0, table = 0;

	OBJECT(player)->parts = 0u;
	table = read_sprite_ram_word(*p_sprite_index, player);
	OBJECT(player)->table = table;
	action_data = player + 0xAu;
	script_arguments = player + 0x48u;
	*p_source_data = player + 0xECu;
	*p_source_data_2 = player;
	*p_active_flag = 0u;
	spawn_player_group_with_action(player, action_data, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &ignored);
}

/* Spawns the player's follow-up group; when target_angle bit 2 is set the sprite index first takes the
   value of its high byte. */
void player_spawn_followup_mirrored(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot)
{
	uint32_t ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if ((OBJECT(player)->target_angle & 2u) == 0u)
	{
		player_spawn_followup_group(player, p_sprite_index, p_animation_link, p_sprite_attributes, p_sprite_flags, &ignored, p_active_flag, p_source_data, &ignored_2, p_object_slot, &ignored_3);
		return;
	}
	*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | ((uint16_t)*p_sprite_index >> 8);
	player_spawn_followup_group(player, p_sprite_index, p_animation_link, p_sprite_attributes, p_sprite_flags, &ignored, p_active_flag, p_source_data, &ignored_2, p_object_slot, &ignored_3);
}

/* Spawns the player's next wave of members, advancing the sprite index by nine when the player's
   follow-up flag is set. */
void player_spawn_next_wave(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	if ((OBJECT(player)->target_angle & 2u) == 0u)
	{
		player_spawn_followup_group(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
		return;
	}
	*p_sprite_index = (uint8_t)(*p_sprite_index + 9u);
	player_spawn_followup_group(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
}

/* Reads the player's follow-up sprite word, sets up the action data and pointers, then calls
   spawn_player_group_with_action. */
void player_spawn_followup_group(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t action_data = 0, table = 0;

	table = read_sprite_ram_word(*p_sprite_index, player);
	OBJECT(player + 0x80u)->table = table;
	action_data = player + 0x17u;
	script_arguments = player + 0xC8u;
	*p_source_data = player + 0x62u;
	*p_source_data_2 = OBJECT(player + 0x80u)->data_cursor;
	*p_active_flag = 1u;
	spawn_player_group_with_action(player, action_data, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry);
}

/* Returns the pointer stored at the given index (four bytes per entry) of the object's group_table. */
uint32_t read_sprite_ram_word(uint8_t index, uint32_t object)
{
	uint32_t group_table_entry = 0;

	group_table_entry = mem_read32(OBJECT(object + 0x80u)->group_table + ((index & 0xFFu) << 2));
	return group_table_entry;
}

/* Sets up the player's spawn state for a wave group, then walks the player's member slots clearing any
   that are inactive or were not filled by the spawn step. */
void player_spawn_wave_group(uint32_t spawn_index, uint32_t wave_byte, uint32_t player, uint32_t *p_flags_ptr, uint32_t *p_attributes_ptr, uint32_t *p_count_ptr, uint32_t *p_active_flag_ptr, uint32_t *p_source_data_ptr, uint32_t *p_extra_data_ptr, uint32_t *p_object_slot_ptr)
{
	uint32_t carry = 0;
	uint32_t active_flag_out = 0, count = 0, member_count = 0, member_slot_pointer = 0;
	uint32_t stack = 0;
	uint8_t last_member_index = 0;
	uint16_t remaining_members = 0;

	OBJECT(player)->parts = 0u;
	player_spawn_wave_a(player, &spawn_index, &wave_byte, p_flags_ptr, p_attributes_ptr, p_count_ptr, p_active_flag_ptr, p_object_slot_ptr);
	player_spawn_wave_b(spawn_index, player, &wave_byte, p_flags_ptr, p_attributes_ptr, p_count_ptr, p_active_flag_ptr, &active_flag_out, p_source_data_ptr, p_extra_data_ptr, p_object_slot_ptr);
	member_count = OBJECT(player)->parts;
	wave_byte = (wave_byte & ~0xFFu) | OBJECT(player)->extra_blocks;
	wave_byte = (wave_byte & ~0xFFu) | (uint8_t)(wave_byte + 1u);
	probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (wave_byte & 0xFFu);
	member_count = (uint8_t)(member_count - wave_byte);
	member_count = (uint8_t)(0u - member_count);
	last_member_index = member_count - 1u;
	count = last_member_index;
	if ((int8_t)last_member_index >= 0)
	{
		member_slot_pointer = OBJECT(player + 0x80u)->data_cursor;
		do
		{
			if (OBJECT(member_slot_pointer)->part_animation == 0u)
			{
				OBJECT(member_slot_pointer)->sprite_control = 0u;
				OBJECT(member_slot_pointer)->flags = 0u;
				OBJECT(member_slot_pointer)->contact_mask = 0u;
				OBJECT(member_slot_pointer)->action_time_byte = 0u;
				OBJECT(member_slot_pointer)->part_animation = 0u;
				OBJECT(member_slot_pointer)->draw_order = 0u;
				OBJECT(member_slot_pointer)->frame_extra = 0u;
			}
			else
			{
				stack = count;
				player_spawn_member_check(count, &wave_byte, p_flags_ptr, p_attributes_ptr, p_count_ptr, p_active_flag_ptr, &active_flag_out, &member_slot_pointer, p_source_data_ptr, p_extra_data_ptr, p_object_slot_ptr, &carry);
				count = stack;
				if (carry)
				{
					OBJECT(member_slot_pointer)->sprite_control = 0u;
					OBJECT(member_slot_pointer)->flags = 0u;
					OBJECT(member_slot_pointer)->contact_mask = 0u;
					OBJECT(member_slot_pointer)->action_time_byte = 0u;
					OBJECT(member_slot_pointer)->part_animation = 0u;
					OBJECT(member_slot_pointer)->draw_order = 0u;
					OBJECT(member_slot_pointer)->frame_extra = 0u;
				}
			}
			remaining_members = count - 1u;
			count = remaining_members;
			member_slot_pointer += 0x80u;
		} while (remaining_members != 0xFFFFu);
	}
}

/* Resets the object's parts and loads its sprite sequence with load_sprite_sequence, unless bit 7 of the
   high byte of its health is set, in which case it only points data_cursor at the rider itself. */
void horse_rider_load_sprites(uint32_t horse_rider, uint32_t *p_direction, uint32_t *p_sprite_count, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_source_data)
{
	OBJECT(horse_rider)->parts = 0u;
	*p_sprite_table = horse_rider + 0xECu;
	*p_sprite_data = horse_rider;
	if ((int8_t)(uint8_t)(OBJECT(horse_rider)->health >> 8u) < 0)
		OBJECT(horse_rider + 0x80u)->data_cursor = *p_sprite_data;
	else
		load_sprite_sequence(horse_rider, *p_sprite_table, p_direction, p_sprite_count, p_sprite_data, p_source_data);
}

/* Sets up the player's spawn state for one wave and steps the spawn sequence from the player's member
   table. */
void player_spawn_wave_a(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_object_slot)
{
	uint32_t active_flag = 0, source_data = 0, source_data_2 = 0, spawn_counter = 0;

	spawn_counter = player + 0xAu;
	script_arguments = player + 0x48u;
	source_data = player + 0xECu;
	source_data_2 = player;
	active_flag = 0u;
	player_step_spawn_sequence(player, spawn_counter, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, &active_flag, &source_data, &source_data_2, p_object_slot);
}

/* Sets up the player's spawn state for another wave from a different member table and steps the spawn
   sequence. */
void player_spawn_wave_b(uint32_t sprite_index, uint32_t player, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_active_flag_out, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t spawn_counter = 0;

	spawn_counter = player + 0x17u;
	script_arguments = player + 0xC8u;
	*p_source_data = player + 0x62u;
	*p_source_data_2 = OBJECT(player + 0x80u)->data_cursor;
	*p_active_flag_out = 1u;
	player_step_spawn_sequence(player, spawn_counter, &sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_active_flag_out, p_source_data, p_source_data_2, p_object_slot);
}

/* Steps the player's spawn sequence by decrementing a counter and loading sprite sequences, or spawns
   the player group when the counter reaches one. */
void player_step_spawn_sequence(uint32_t player, uint32_t spawn_counter, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t ignored = 0;
	uint8_t spawn_frame_byte = 0, frame_count = 0;

	spawn_frame_byte = PLAYER_SPAWN_COUNTER(spawn_counter)->count;
	*p_animation_link = (*p_animation_link & ~0xFFu) | spawn_frame_byte;
	if ((int8_t)spawn_frame_byte < 0)
		OBJECT(player + 0x80u)->data_cursor = *p_source_data_2;
	else if (PLAYER_SPAWN_COUNTER(spawn_counter)->count == 0u)
	{
		PLAYER_SPAWN_COUNTER(spawn_counter)->count = *p_animation_link;
		load_sprite_sequence(player, *p_source_data, p_sprite_index, p_count, p_source_data_2, p_object_slot);
	}
	else
	{
		*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | OBJECT(player)->status;
		*p_sprite_index = *p_sprite_index & ~0xFF5Fu;
		if ((uint16_t)*p_sprite_index == 0x20u)
			load_sprite_sequence(player, *p_source_data, p_sprite_index, p_count, p_source_data_2, p_object_slot);
		else
		{
			frame_count = *p_animation_link;
			*p_animation_link = (*p_animation_link & ~0xFFu) | (uint8_t)(frame_count - 1u);
			if (frame_count != 1u)
			{
				PLAYER_SPAWN_COUNTER(spawn_counter)->count = *p_animation_link;
				load_sprite_sequence(player, *p_source_data, p_sprite_index, p_count, p_source_data_2, p_object_slot);
			}
			else
				spawn_player_group_with_action(player, spawn_counter, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &ignored);
		}
	}
}

/* Reads the action word and index from the source table, dispatches the action, then spawns the player
   group members and advances the player's spawn counter. */
void spawn_player_group_with_action(uint32_t player, uint32_t action_data, uint32_t *p_action_word, uint32_t *p_action_index, uint32_t *p_count_2, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_result_carry, uint32_t *p_carry)
{
	uint32_t action_word_pointer = 0, action_index_pointer = 0;

	*p_result_carry = OBJECT(script_arguments - 0x48u)->table;
	action_word_pointer = *p_result_carry;
	*p_result_carry += 2u;
	*p_action_word = (*p_action_word & ~0xFFFFu) | DATA16(action_word_pointer);
	probe_x_8_15 = *p_action_word;
	action_index_pointer = *p_result_carry;
	*p_result_carry += 2u;
	*p_action_index = (*p_action_index & ~0xFFFFu) | DATA16(action_index_pointer);
	memory_sp = memory_sp - 4u;
	dispatch_object_action(player, p_action_word, p_action_index, p_active_flag, &action_data, p_source_data, p_object_slot, p_result_carry);
	probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | (*p_action_index & 0xFFu);
	if ((probe_y_0_15 & 0x40u) != 0u)
	{
		*p_result_carry = mem_read32(*p_result_carry);
		probe_y_0_15 = probe_y_0_15 & ~0xC0u;
	}
	mem_write32(script_arguments, *p_result_carry);
	nearby_player = action_data;
	spawn_group_members(*p_active_flag, player, *p_source_data, p_action_word, p_count_2, p_sprite_attributes, p_count_3, p_object_slot, p_result_carry, p_carry);
	OBJECT(player)->parts += second_probe_x_0_15;
	if (OBJECT(player)->parts >= 7u)
		OBJECT(player)->parts = 6u;
	*p_carry = 0u;
	OBJECT(player + 0x80u)->data_cursor = *p_object_slot;
	memory_sp = memory_sp + 4u;
}

/* Reads a sprite sequence from a table for the object, splitting it across frames when it exceeds the
   per-frame limit, and stores the updated sprite pointer and count. */
void load_sprite_sequence(uint32_t object, uint32_t sprite_table, uint32_t *p_direction, uint32_t *p_count, uint32_t *p_sprite_data, uint32_t *p_source_data)
{
	uint16_t count = 0, overflow_sprite_count = 0, sequence_last_index = 0;
	uint8_t parts = 0;
	uint16_t frame_sprite_capacity = 0, block_index = 0, sprites_left = 0;
	uint32_t sprite_block_pointer = 0;

	*p_direction = LINKED(*p_direction, OBJECT(sprite_table - 0x6Cu)->frame_number);
	*p_direction = LINKED(*p_direction, (uint16_t)(*p_direction << 2));
	probe_x_8_15 = *p_direction;
	*p_source_data = ANIMATION_POINTERS(OBJECT(object)->animations + (int16_t)*p_direction);
	sequence_last_index = mem_read16(*p_source_data);
	count = sequence_last_index;
	OBJECT(object)->parts += sequence_last_index + 1u;
	parts = OBJECT(object)->parts;
	overflow_sprite_count = (uint8_t)(parts - 6u);
	*p_source_data += 2u;
	if ((int8_t)parts > 6)
	{
		OBJECT(object)->parts = 6u;
		frame_sprite_capacity = count & 0xFFu;
		count = (uint16_t)(frame_sprite_capacity - overflow_sprite_count);
		if (frame_sprite_capacity < overflow_sprite_count)
		{
			OBJECT(object + 0x80u)->data_cursor = *p_sprite_data;
			second_probe_x_0_15 = overflow_sprite_count;
			ground_distance_0_7 = count;
			*p_count = (*p_count & 0xFFFF0000u) | count;
			return;
		}
		sprite_block_pointer = *p_sprite_data;
		*p_direction = sprite_block_pointer - object;
		probe_x_8_15 = *p_direction;
		if (sprite_block_pointer < object)
		{
			OBJECT(object + 0x80u)->data_cursor = *p_sprite_data;
			second_probe_x_0_15 = overflow_sprite_count;
			ground_distance_0_7 = count;
			*p_count = (*p_count & 0xFFFF0000u) | count;
			return;
		}
		*p_direction = 0x80u == 0u ? *p_direction : *p_direction / 0x80u;
		if (0x80u == 0u)
			halt_forever();
		block_index = *p_direction;
		*p_direction = LINKED(*p_direction, (uint16_t)(block_index - 6u));
		probe_x_8_15 = *p_direction;
		if (block_index >= 6u)
		{
			OBJECT(object + 0x80u)->data_cursor = *p_sprite_data;
			second_probe_x_0_15 = overflow_sprite_count;
			ground_distance_0_7 = count;
			*p_count = (*p_count & 0xFFFF0000u) | count;
			return;
		}
		*p_direction = LINKED(*p_direction, (uint16_t)(0u - *p_direction));
		*p_direction = LINKED(*p_direction, (uint16_t)(*p_direction - 1u));
		probe_x_8_15 = *p_direction;
		if ((uint16_t)*p_direction < count)
		{
			OBJECT(object + 0x80u)->data_cursor = *p_sprite_data;
			second_probe_x_0_15 = overflow_sprite_count;
			ground_distance_0_7 = count;
			*p_count = (*p_count & 0xFFFF0000u) | count;
			return;
		}
	}
	do
	{
		*p_source_data += 4u;
		*p_source_data = read_sprite_offsets(object, *p_sprite_data, *p_source_data);
		*p_sprite_data += 0x80u;
		sprites_left = count - 1u;
		count = sprites_left;
	} while (sprites_left != 0xFFFFu);
	OBJECT(object + 0x80u)->data_cursor = *p_sprite_data;
	second_probe_x_0_15 = overflow_sprite_count;
	ground_distance_0_7 = count;
	*p_count = (*p_count & 0xFFFF0000u) | count;
}

/* Checks the member slot's state byte and, if it is below the spawn limit, runs the spawn step for it;
   sets the cleared flag when the slot was cleared. */
void player_spawn_member_check(uint32_t count, uint32_t *p_wave_byte, uint32_t *p_flags_ptr, uint32_t *p_attributes_ptr, uint32_t *p_count_ptr, uint32_t *p_active_flag_ptr, uint32_t *p_active_flag_out, uint32_t *p_member_slot_ptr, uint32_t *p_source_data_ptr, uint32_t *p_extra_data_ptr, uint32_t *p_object_slot_ptr, uint32_t *p_carry)
{
	uint32_t action_table = 0;

	count = (count & ~0xFFu) | OBJECT(*p_member_slot_ptr)->part_animation;
	*p_carry = (uint8_t)count < 0xBu;
	if ((uint8_t)count < 0xBu)
	{
		action_table = player_member_update_handlers_ADDRESS;
		run_object_action_dispatch(action_table, &count, p_wave_byte, p_flags_ptr, p_attributes_ptr, p_count_ptr, p_active_flag_ptr, p_active_flag_out, p_member_slot_ptr, p_source_data_ptr, p_extra_data_ptr, p_object_slot_ptr, p_carry);
	}
}

/* Dispatches an object action by index, resetting state or playing the matching sound, and restores the
   saved registers afterwards. */
void dispatch_object_action(uint32_t object, uint32_t *p_action_word, uint32_t *p_action_index, uint32_t *p_saved_d7, uint32_t *p_saved_a1, uint32_t *p_saved_a3, uint32_t *p_saved_a5, uint32_t *p_saved_a6)
{
	*p_action_word = (*p_action_word & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	memory_sp = memory_sp - 4u;
	mem_write32(memory_sp - 0x20u, *p_action_word);
	mem_write32(memory_sp - 0x1Cu, *p_action_index);
	mem_write32(memory_sp - 0x18u, *p_saved_d7);
	mem_write32(memory_sp - 0x14u, *p_saved_a1);
	mem_write32(memory_sp - 0x10u, script_arguments);
	mem_write32(memory_sp - 0xCu, *p_saved_a3);
	mem_write32(memory_sp - 8u, *p_saved_a5);
	mem_write32(memory_sp - 4u, *p_saved_a6);
	*p_action_index = LINKED(*p_action_index, (uint16_t)*p_action_index >> 6);
	*p_action_index = LINKED(*p_action_index, *p_action_index & 0x3FCu);
	memory_sp = memory_sp - 0x20u;
	if ((uint16_t)*p_action_index < 0x2Cu)
	{
		switch ((uint16_t)*p_action_index)
		{
		case 0:
			clear_object_action_flag();
			break;
		case 4:
			set_object_flags_and_reset_state(object);
			break;
		case 8:
			clear_object_state_byte(object);
			break;
		case 12:
			play_sound_fifteen();
			break;
		case 16:
			play_sound_twenty_seven();
			break;
		case 20:
			play_hit_or_death_sound(object);
			break;
		case 24:
			play_item_pickup_sound();
			break;
		case 28:
			play_jump_sound();
			break;
		case 32:
			play_coin_drop_sound();
			break;
		case 36:
			play_coin_pickup_sound();
			break;
		case 40:
			play_explosion_sound();
			break;
		}
		*p_action_word = mem_read32(memory_sp);
		probe_x_8_15 = *p_action_word;
		*p_action_index = mem_read32(memory_sp + 4u);
		*p_saved_d7 = mem_read32(memory_sp + 8u);
		*p_saved_a1 = mem_read32(memory_sp + 0xCu);
		script_arguments = mem_read32(memory_sp + 0x10u);
		*p_saved_a3 = mem_read32(memory_sp + 0x14u);
		*p_saved_a5 = mem_read32(memory_sp + 0x18u);
		*p_saved_a6 = mem_read32(memory_sp + 0x1Cu);
		memory_sp = memory_sp + 0x20u;
	}
	memory_sp = memory_sp + 4u;
}

/* Sets the object's flag byte at offset 0xB to a fixed value and then resets its state. */
void set_object_flags_and_reset_state(uint32_t object)
{
	OBJECT(object)->health = (OBJECT(object)->health & 0xFF00u) | 0x30u;
	clear_object_action_flag();
}

/* Does nothing; the object-action table uses it as the no-op action. */
void clear_object_action_flag(void)
{
}

/* Clears the low byte of the object's health. */
void clear_object_state_byte(uint32_t object)
{
	OBJECT(object)->health &= 0xFF00u;
}

/* Plays sound command fifteen. */
void play_sound_fifteen(void)
{
	uint8_t sound_byte = 0;

	sound_byte = 0xFu;
	queue_or_play_sound(sound_byte, 0u);
}

/* Plays sound command twenty-seven. */
void play_sound_twenty_seven(void)
{
	uint8_t sound_byte = 0;

	sound_byte = 0x1Bu;
	queue_or_play_sound(sound_byte, 0u);
}

/* Plays the death sound when the low nibble of the object's terrain_flags is 4, otherwise plays the hit
   sound. */
void play_hit_or_death_sound(uint32_t object)
{
	uint8_t sound_byte = 0;

	if (((uint8_t)OBJECT(object)->terrain_flags & 0xFu) == 4u)
	{
		sound_byte = 0x14u;
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	sound_byte = 0x1Fu;
	queue_or_play_sound(sound_byte, 0u);
}

/* Plays the item pickup sound. */
void play_item_pickup_sound(void)
{
	uint8_t sound_byte = 0;

	sound_byte = 0x19u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Plays the jump sound. */
void play_jump_sound(void)
{
	uint8_t sound_byte = 0;

	sound_byte = 0x13u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Plays the coin drop sound. */
void play_coin_drop_sound(void)
{
	uint8_t sound_byte = 0;

	sound_byte = 0x6Bu;
	queue_or_play_sound(sound_byte, 0u);
}

/* Plays the coin pickup sound. */
void play_coin_pickup_sound(void)
{
	uint8_t sound_byte = 0;

	sound_byte = 0x6Cu;
	queue_or_play_sound(sound_byte, 0u);
}

/* Plays the explosion sound. */
void play_explosion_sound(void)
{
	uint8_t sound_byte = 0;

	sound_byte = 0x17u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Spawns the player's first group with group index 0 and the group byte set to 0xFF, which makes
   spawn_group_members clear the members' frame_extra instead of spawning them. */
void spawn_player_group_with_direction(uint32_t player, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data_2)
{
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	count = 0u;
	probe_x_8_15 = 0u;
	probe_y_0_15 = 0xFFu;
	spawn_rider_first_members(player, &count, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
}

/* Spawns a rider group with a zero member count and zeroed direction word, passing all output pointers
   through. */
void spawn_rider_group_plain(uint32_t rider, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_count_4, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	*p_count_2 = 0u;
	probe_y_0_15 = 0u;
	spawn_rider_first_members(rider, p_count, p_count_4, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
}

/* Spawns a player group, swapping the halves of the direction word when the player's facing flag is set. */
void spawn_player_group_with_flip(uint32_t player, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_sprite_attributes, uint32_t *p_source_data_2)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	*p_count_2 = 0u;
	probe_y_0_15 = 0u;
	if ((OBJECT(player)->target_angle & 2u) == 0u)
	{
		spawn_rider_first_members(player, p_count, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
		return;
	}
	*p_count = (*p_count & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_count = (*p_count << 16) | (*p_count >> 16);
	probe_x_8_15 = *p_count;
	spawn_rider_first_members(player, p_count, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
}

/* Spawns a player group, swapping the halves of the direction word when the player faces left or is in a
   special state. */
void spawn_player_group_with_special_flip(uint32_t player, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data_2)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	*p_count_2 = 0u;
	probe_y_0_15 = 0u;
	if ((OBJECT(player)->target_angle & 2u) != 0u || (OBJECT(player)->start_ride_state == 2u && (uint8_t)(OBJECT(player + 0x80u)->animations >> 24u) == 0xE0u))
	{
		*p_count |= probe_x_8_15 & 0xFF00u;
		*p_count = (*p_count << 16) | (*p_count >> 16);
		probe_x_8_15 = *p_count;
		spawn_rider_first_members(player, p_count, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
		return;
	}
	spawn_rider_first_members(player, p_count, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
}

/* Initializes the rider object and spawns its first group of members through spawn_group_members. */
void spawn_rider_first_members(uint32_t rider, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint32_t ignored = 0;

	OBJECT(rider)->parts = 0u;
	*p_source_data = rider + 0xECu;
	*p_object_slot = rider;
	*p_active_flag = 0u;
	nearby_player = rider + 0xAu;
	spawn_group_members(*p_active_flag, rider, *p_source_data, p_count, p_count_2, p_sprite_attributes, p_count_3, p_object_slot, p_source_data_2, &ignored);
	OBJECT(rider + 0x80u)->data_cursor = *p_object_slot;
}

/* Takes the group index from the player's start_health and the group byte from its frame_time, then
   spawns the second group through spawn_rider_group_continuation. */
void spawn_player_group_with_position(uint32_t player, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint32_t ignored = 0;

	*p_count = (*p_count & ~0xFFFFu) | OBJECT(player)->start_health;
	probe_x_8_15 = *p_count;
	probe_y_0_15 = OBJECT(player)->frame_time;
	spawn_rider_group_continuation(player, p_count, p_count_2, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2, &ignored);
}

/* Sets the group index to 0 and the group byte to 0xFF, which makes spawn_group_members clear the
   members' frame_extra instead of spawning them, and continues with spawn_rider_group_continuation for
   the second group. */
void rider_group_spawn_facing_right(uint32_t rider, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	*p_sprite_index = 0u;
	probe_x_8_15 = 0u;
	probe_y_0_15 = 0xFFu;
	spawn_rider_group_continuation(rider, p_sprite_index, p_sprite_flags, p_count, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2, p_carry);
}

/* Spawns the second group with the group byte at 0 and the caller's group index, through
   spawn_rider_group_continuation. */
void rider_group_spawn_facing_left(uint32_t rider, uint32_t *p_count_2, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_count_3_2, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_spawn_result)
{
	uint32_t ignored = 0;

	*p_sprite_flags = 0u;
	probe_y_0_15 = 0u;
	spawn_rider_group_continuation(rider, p_count_2, p_count, p_count_3, p_count_3_2, p_active_flag, p_object_slot, p_source_data_2, p_spawn_result, &ignored);
}

/* Spawns the second group with the group byte at 0, first swapping the halves of the group index word
   when target_angle bit 2 is set. */
void rider_group_spawn_with_direction(uint32_t rider, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_count_3_2, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_spawn_result, uint32_t *p_carry)
{
	*p_sprite_flags = 0u;
	probe_y_0_15 = 0u;
	if ((OBJECT(rider)->target_angle & 2u) == 0u)
	{
		spawn_rider_group_continuation(rider, p_sprite_index, p_count, p_count_3, p_count_3_2, p_active_flag, p_object_slot, p_source_data_2, p_spawn_result, p_carry);
		return;
	}
	*p_sprite_index = (*p_sprite_index & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	*p_sprite_index = (*p_sprite_index << 16) | (*p_sprite_index >> 16);
	probe_x_8_15 = *p_sprite_index;
	spawn_rider_group_continuation(rider, p_sprite_index, p_count, p_count_3, p_count_3_2, p_active_flag, p_object_slot, p_source_data_2, p_spawn_result, p_carry);
}

/* Spawns a second group of rider members, reading the object slot from the rider's stored data. */
void spawn_rider_group_continuation(uint32_t rider, uint32_t *p_count_2, uint32_t *p_count, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	nearby_player = rider + 0x17u;
	*p_source_data = rider + 0x62u;
	*p_object_slot = OBJECT(rider + 0x80u)->data_cursor;
	*p_active_flag = 1u;
	spawn_group_members(*p_active_flag, rider, *p_source_data, p_count_2, p_count, p_sprite_attributes, p_count_3, p_object_slot, p_source_data_2, p_carry);
}

/* Spawns a group of enemies from a data table, copying their positions, sprite attributes and offsets
   into object slots. */
void spawn_group_members(uint8_t active_flag, uint32_t source_object, uint32_t output_register, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_carry)
{
	uint8_t flip_direction_flag = 0;
	uint16_t group_entry_word = 0;
	uint32_t object = 0;
	uint8_t previous_slot_index = 0;
	uint16_t slot_index = 0, remaining_slot_index = 0, remaining_group_count = 0;

	*p_count = (*p_count & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	mem_write16(output_register, *p_count);
	mem_write8(nearby_player, probe_y_0_15);
	if ((int8_t)probe_y_0_15 < 0)
	{
		*p_count_2 = 5u;
		object = source_object;
		do
		{
			*p_carry = 0u;
			OBJECT(object)->frame_extra = 0u;
			slot_index = *p_count_2 - 1u;
			*p_count_2 = slot_index;
			object += 0x80u;
		} while (slot_index != 0xFFFFu);
		nearby_player = object;
		probe_tile_number_8_15 = *p_count_2;
		return;
	}
	*p_source_data = ANIMATION_POINTERS(OBJECT(source_object)->animations + (int16_t)(((*p_count & ~0xFF00u) | (probe_x_8_15 & 0xFF00u)) << 2));
	fetch_x_offset_16_31 = 0u;
	group_entry_word = mem_read16(*p_source_data);
	*p_count_3 = group_entry_word;
	second_probe_x_0_15 = (uint8_t)(group_entry_word + 1u);
	*p_source_data += 2u;
	clear_object_flags_range(active_flag, source_object, *p_object_slot);
	do
	{
		*p_count_2 = *p_object_slot - source_object;
		*p_count_2 = 0x80u == 0u ? *p_count_2 : *p_count_2 / 0x80u;
		probe_tile_number_8_15 = *p_count_2;
		if (0x80u == 0u)
			halt_forever();
		*p_count = (uint16_t)*p_count_2;
		probe_x_8_15 = *p_count;
		*p_carry = *p_count < 6u;
		if (*p_count >= 6u)
			break;
		*p_count_2 = (*p_count_2 & ~0xFFu) | mem_read8(*p_source_data);
		*p_sprite_attributes = (*p_sprite_attributes & ~0xFFu) | (uint8_t)*p_count_2;
		*p_count_2 = *p_count_2 & ~0xF0u;
		OBJECT(*p_object_slot)->sprite_flags = *p_count_2;
		*p_count_2 = (*p_count_2 & ~0xFFu) | (uint8_t)*p_sprite_attributes;
		*p_count_2 = *p_count_2 & ~0xCFu;
		OBJECT(*p_object_slot)->saved_colour = *p_count_2;
		*p_count_2 = (*p_count_2 & ~0xFFFFu) | *p_count;
		(*p_source_data)++;
		if ((*p_sprite_attributes & 0x80u) != 0u)
		{
			*p_count_2 = (*p_count_2 & ~0xFFu) | (uint8_t)(0u - *p_count_2);
			flip_direction_flag = 1u;
			probe_y_0_15 = 1u;
			object = source_object;
			nearby_player = object;
			previous_slot_index = *p_count - 1u;
			*p_count = IN_PAGE(*p_count, previous_slot_index);
			if ((int8_t)previous_slot_index >= 0)
			{
				do
				{
					OBJECT(object)->frame_extra = flip_direction_flag;
					object += 0x80u;
					nearby_player = object;
					remaining_slot_index = *p_count - 1u;
					*p_count = remaining_slot_index;
				} while (remaining_slot_index != 0xFFFFu);
			}
		}
		else
			*p_count_2 = 0u;
		if (active_flag != 0u)
			OBJECT(*p_object_slot)->frame_extra = *p_count_2;
		OBJECT(*p_object_slot)->part_animation = 0u;
		set_sprite_attributes(source_object, *p_object_slot, p_count_2, p_sprite_attributes, p_source_data);
		OBJECT(*p_object_slot)->action_time_byte = active_flag;
		*p_source_data = read_sprite_offsets(source_object, *p_object_slot, *p_source_data);
		OBJECT(*p_object_slot)->sprite_zoom_x = OBJECT(source_object)->sprite_zoom_x;
		OBJECT(*p_object_slot)->sprite_zoom_y = OBJECT(source_object)->sprite_zoom_y;
		OBJECT(*p_object_slot)->flags |= 0x81u;
		*p_carry = 0u;
		OBJECT(*p_object_slot)->contact_mask = OBJECT(source_object)->contact_mask;
		remaining_group_count = *p_count_3 - 1u;
		*p_count_3 = remaining_group_count;
		*p_object_slot += 0x80u;
	} while (remaining_group_count != 0xFFFFu);
	second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFF00u) | (group_entry_word & 0xFF00u);
	fetch_x_offset_0_7 = *p_count_3;
}

/* Clears a byte at offset 7 of each object in a range from the first object to the end, stopping if
   there are too many. */
void clear_object_flags_range(uint8_t count, uint32_t first_object, uint32_t end_object)
{
	uint32_t count_2 = 0, object = 0;
	uint16_t slot_index = 0;

	if (count == 0u)
		return;
	count_2 = end_object - first_object;
	count_2 = 0x80u == 0u ? count_2 : count_2 / 0x80u;
	if (0x80u == 0u)
		halt_forever();
	count_2 &= 0xFFu;
	if (count_2 >= 6u)
		return;
	object = first_object;
	do
	{
		OBJECT(object)->frame_extra = 0u;
		object += 0x80u;
		nearby_player = object;
		slot_index = count_2 - 1u;
		count_2 = slot_index;
	} while (slot_index != 0xFFFFu);
}

/* Reads signed sprite X and Y offsets from the source data, applying direction flip, or sets a special
   offset when the object's flag at 0x74 is active. */
uint32_t read_sprite_offsets(uint32_t object, uint32_t sprite_data, uint32_t source)
{
	uint16_t special_offset_index = 0, sprite_offset_x = 0, sprite_offset_y = 0;

	if (OBJECT(sprite_data)->action_time_byte != 0u)
	{
		special_offset_index = (uint16_t)(OBJECT(object)->start_health - 0xB0u);
		if (special_offset_index < 3u)
		{
			source += 2u;
			probe_x_8_15 = special_offset_index;
			return source;
		}
	}
	sprite_offset_x = (uint16_t)(int8_t)mem_read8(source);
	source++;
	if ((OBJECT(object)->health & 0x10u) != 0u)
		sprite_offset_x = (uint16_t)(0u - sprite_offset_x);
	OBJECT(sprite_data)->sprite_offset_x = sprite_offset_x;
	sprite_offset_y = (uint16_t)(int8_t)mem_read8(source);
	source++;
	if ((OBJECT(object)->health & 0x20u) != 0u)
		sprite_offset_y = (uint16_t)(0u - sprite_offset_y);
	OBJECT(sprite_data)->sprite_offset_y = sprite_offset_y;
	probe_x_8_15 = sprite_offset_y;
	return source;
}

/* Reads sprite attributes from the source data, writing the tile number, priority, colour and rotation
   flags into the sprite data structure. */
void set_sprite_attributes(uint32_t object, uint32_t sprite_data, uint32_t *p_colour, uint32_t *p_flags, uint32_t *p_source)
{
	uint8_t tile_number = 0, wait = 0;
	uint16_t colour = 0;

	tile_number = mem_read8(*p_source);
	wait = tile_number;
	tile_number &= 0x1Fu;
	(*p_source)++;
	if ((*p_flags & 0x40u) != 0u)
		tile_number += OBJECT(object)->kind;
	wait = (wait >> 5) & 3u;
	OBJECT(sprite_data)->wait = wait;
	if (wait == 0u)
		wait = OBJECT(object)->colour_priority;
	OBJECT(sprite_data)->colour = tile_number | (wait << 5);
	colour = mem_read16(*p_source);
	*p_flags = (*p_flags & ~0xFFFFu) | colour;
	colour &= 0x3FFFu;
	OBJECT(sprite_data)->sprite_code = colour;
	*p_flags = *p_flags << 2;
	*p_flags = (*p_flags << 16) | (*p_flags >> 16);
	probe_tile_kind_0_15 = *p_flags;
	*p_flags = *p_flags & ~0xFCu;
	OBJECT(sprite_data)->sprite_mirror = *p_flags;
	probe_tile_number_8_15 = colour;
	probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | (*p_flags & 0xFFu);
	*p_source += 2u;
	*p_colour = (*p_colour & 0xFFFF0000u) | colour;
}

/* Feeds the object a scripted control byte from its data_cursor: stores it in controls and the newly
   pressed bits in script_position, and when the byte's low nibble is 8 it holds the previous low nibble
   for a four-tick countdown before applying it. */
void read_scripted_controls(uint32_t object)
{
	uint8_t animation_mask = 0, pattern_entry = 0, script_position = 0;
	uint8_t frame_delay = 0;

	pattern_entry = mem_read8(OBJECT(object)->data_cursor);
	animation_mask = pattern_entry & 0xFu;
	if (animation_mask != 8u)
	{
		OBJECT(object + 0x80u)->x_acceleration &= 0xFF00u;
		script_position = mem_read8(OBJECT(object + 0x80u)->input_pointer);
		OBJECT(object)->controls = pattern_entry;
		script_position = (script_position ^ pattern_entry) & pattern_entry;
		OBJECT(object)->script_position = script_position;
		probe_y_0_15 = script_position;
		return;
	}
	if ((uint8_t)OBJECT(object + 0x80u)->x_acceleration == 0u)
	{
		OBJECT(object + 0x80u)->x_acceleration = (OBJECT(object + 0x80u)->x_acceleration & 0xFF00u) | 0x4u;
		pattern_entry = (pattern_entry & ~0xFu) | OBJECT(object)->controls;
		script_position = mem_read8(OBJECT(object + 0x80u)->input_pointer);
		OBJECT(object)->controls = pattern_entry;
		script_position = (script_position ^ pattern_entry) & pattern_entry;
		OBJECT(object)->script_position = script_position;
		probe_y_0_15 = script_position;
		return;
	}
	frame_delay = (uint8_t)OBJECT(object + 0x80u)->x_acceleration;
	OBJECT(object + 0x80u)->x_acceleration = (OBJECT(object + 0x80u)->x_acceleration & 0xFF00u) | (frame_delay - 1u & 0xFFu);
	if (frame_delay != 1u)
	{
		pattern_entry = (pattern_entry & ~0xFu) | OBJECT(object)->controls;
		script_position = mem_read8(OBJECT(object + 0x80u)->input_pointer);
		OBJECT(object)->controls = pattern_entry;
		script_position = (script_position ^ pattern_entry) & pattern_entry;
		OBJECT(object)->script_position = script_position;
		probe_y_0_15 = script_position;
		return;
	}
	pattern_entry = (pattern_entry & ~0xFu) | animation_mask;
	OBJECT(object + 0x80u)->x_acceleration &= 0xFF00u;
	script_position = mem_read8(OBJECT(object + 0x80u)->input_pointer);
	OBJECT(object)->controls = pattern_entry;
	script_position = (script_position ^ pattern_entry) & pattern_entry;
	OBJECT(object)->script_position = script_position;
	probe_y_0_15 = script_position;
}

/* Resets the player's scroll state and action counter when the spawn flag is clear, then spawns a group
   of riders or guards. */
void player_reset_and_spawn_group(uint32_t player, uint32_t *p_scroll_flags, uint32_t *p_action_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t ignored = 0;
	uint32_t saved_probe_tile_number_8 = 0;
	uint8_t state = 0;
	uint16_t status_mask = 0;

	saved_probe_tile_number_8 = probe_tile_number_8_15;
	state = OBJECT(player)->state;
	*p_carry = state < 4u;
	if (state != 4u)
	{
		*p_scroll_flags = (*p_scroll_flags & ~0xFFFFu) | OBJECT(player)->status;
		status_mask = *p_scroll_flags & 0xCC72u;
		*p_carry = 0u;
		*p_scroll_flags = (*p_scroll_flags & ~0xFFFFu) | status_mask;
		probe_x_8_15 = *p_scroll_flags;
		if (status_mask == 0u)
		{
			OBJECT(player)->status |= 0x400u;
			OBJECT(player)->status &= ~0x185u;
			OBJECT(player)->x_speed = 0;
			OBJECT(player)->y_speed = 0;
			OBJECT(player)->y_acceleration = -0x80;
			OBJECT(player)->counter = 2u;
			player_group_spawner(player, p_scroll_flags, p_action_flags, &ignored, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_source_data_2, p_carry_data, p_carry);
			*p_carry = 0u;
			if (OBJECT(player)->animation == 0u)
			{
				*p_carry = 0u;
				OBJECT(player)->countdown_byte = 0u;
			}
		}
	}
	probe_tile_number_8_15 = saved_probe_tile_number_8;
}

/* Unless the object is in state 4, clears its animation, sets status bit 15 and masks the rest, sets
   counter 13 and countdown 4, zeroes its speeds and accelerations, resets its combat state and scroll,
   and clears frame_time and the high byte of health unless they are 0xFF. */
void reset_object_combat(uint32_t object)
{
	if (OBJECT(object)->state == 4u)
		return;
	OBJECT(object)->animation = 0u;
	OBJECT(object)->status |= 0x8000u;
	OBJECT(object)->status &= 0x9278u;
	OBJECT(object)->counter = 0xDu;
	OBJECT(object)->countdown = 4u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	reset_object_combat_state(object);
	advance_sprite_scroll(object);
	if (OBJECT(object)->frame_time != 0xFFu)
		OBJECT(object)->frame_time = 0u;
	if ((uint8_t)(OBJECT(object)->health >> 8u) != 0xFFu)
		OBJECT(object)->health &= 0xFFu;
}

/* Initializes the first player's state, spawns its first and second groups of members facing right, and
   resets its combat state. */
void player_init_stage_one(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t ignored_6 = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, sprite_index = 0;

	OBJECT(player)->x_speed = 0;
	OBJECT(player)->y_speed = 0;
	OBJECT(player)->counter = 0u;
	OBJECT(player)->mode = 0u;
	OBJECT(player)->animation = 0u;
	OBJECT(player)->status |= 0x10u;
	OBJECT(player)->status &= 0xB23Du;
	sprite_index = 1u;
	player_spawn_first_group(player, &sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot);
	count = 0x22u;
	probe_x_8_15 = 0x22u;
	*p_animation_link = 6u;
	probe_y_0_15 = 6u;
	spawn_rider_first_members(player, &count, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot);
	rider_group_spawn_facing_right(player, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, p_active_flag, &ignored_4, p_source_data_2, p_object_slot, &ignored_6);
	OBJECT(player)->box_width = 6u;
	OBJECT(player)->box_height = 0x10u;
	OBJECT(player)->box_offset_x = 0;
	OBJECT(player)->box_offset_y = 0;
	OBJECT(player + 0x80u)->tile_position = 0xFFDFu;
	reset_object_combat_state(player);
}

/* Initializes the second player stage if the player's state flag is not already set. */
void player_try_init_stage_two(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count_3, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry_data)
{
	if ((OBJECT(player)->move_flags & 0x20u) == 0u)
		player_init_stage_two(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_active_flag, p_count_3, p_source_data, p_source_data_2, p_carry_data);
}

/* Initializes the second player's state, spawns its first and second groups of members facing right, and
   resets its combat state. */
void player_init_stage_two(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t ignored_5 = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, sprite_index = 0;

	OBJECT(player)->x_acceleration = 0;
	OBJECT(player)->x_speed = 0;
	OBJECT(player)->y_acceleration = 0;
	OBJECT(player)->y_speed = 0;
	OBJECT(player + 0x80u)->link &= 0xFFFF0000u;
	OBJECT(player)->animation = 0u;
	OBJECT(player + 0x80u)->link &= 0x80FFFFFFu;
	OBJECT(player)->status |= 0x20u;
	OBJECT(player)->status &= 0xA23Du;
	sprite_index = 0x1Du;
	player_spawn_first_group(player, &sprite_index, p_animation_link, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
	count = 0x3Bu;
	probe_x_8_15 = 0x3Bu;
	*p_animation_link = 8u;
	probe_y_0_15 = 8u;
	spawn_rider_first_members(player, &count, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
	rider_group_spawn_facing_right(player, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &ignored_5);
	OBJECT(player)->box_width = 6u;
	OBJECT(player)->box_height = 0x15u;
	OBJECT(player)->box_offset_x = 0;
	OBJECT(player)->box_offset_y = 0;
	reset_object_combat_state(player);
}

/* Reads the object's position and offset fields, then updates a batch of projectile positions relative
   to the object and writes back the final coordinates. */
void update_projectile_batch_from_object(uint32_t object, uint32_t *p_projectile_count, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y)
{
	uint16_t base_x_position = 0, box_x = 0;
	uint32_t box_x_2 = 0, box_y = 0;

	base_x_position = (uint16_t)(OBJECT(object + 0x80u)->saved_x_fixed >> 16u);
	box_x = OBJECT(object + 0x80u)->box_x;
	box_x_2 = (uint16_t)(base_x_position + OBJECT(object)->box_offset_x);
	box_y = (uint16_t)(box_x + OBJECT(object)->box_offset_y);
	OBJECT(object)->box_x = box_x_2;
	OBJECT(object)->box_y = box_y;
	*p_projectile_count = OBJECT(object)->parts;
	probe_tile_kind_0_15 = base_x_position;
	ground_distance_0_7 = box_x;
	fetch_x_offset_0_7 = box_x_2;
	update_projectile_positions(*p_projectile_count, base_x_position, box_x, object, &box_x_2, &box_y);
	*p_base_y = (*p_base_y & 0xFFFF0000u) | box_x;
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (box_x_2 & 0xFFFFu);
	*p_final_y = (*p_final_y & 0xFFFF0000u) | (box_y & 0xFFFFu);
}

/* Reads the object's position at offset 0x50, forces the projectile count to one, and updates a single
   projectile's position relative to the object. */
void update_single_projectile_position(uint32_t object, uint32_t *p_projectile_count, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y)
{
	uint16_t base_x = 0, object_y_position = 0;

	probe_tile_kind_0_15 = OBJECT(object)->x;
	object_y_position = OBJECT(object)->y;
	ground_distance_0_7 = object_y_position;
	*p_projectile_count = 1u;
	base_x = probe_tile_kind_0_15;
	object_y_position = (object_y_position & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	update_projectile_positions(*p_projectile_count, base_x, object_y_position, object, p_base_x, p_final_y);
	*p_base_y = (*p_base_y & 0xFFFF0000u) | object_y_position;
}

/* Moves a batch of projectile objects by adding offsets to their positions, manages their visibility
   flags, or clears them when inactive. */
void update_projectile_positions(uint16_t count, uint16_t base_x, uint16_t base_y, uint32_t object, uint32_t *p_final_x, uint32_t *p_final_y)
{
	uint16_t final_x = (uint16_t)*p_final_x;
	uint16_t final_y = (uint16_t)*p_final_y;
	uint8_t blink_phase = 0;
	uint32_t object_2 = 0;
	uint16_t remaining_count = 0, clear_loop_count = 0;

	object_2 = object;
	count--;
	if (OBJECT(object)->flags != 0u)
	{
		do
		{
			final_x = (uint16_t)(base_x + OBJECT(object_2)->sprite_offset_x);
			OBJECT(object_2)->sprite_x = final_x;
			final_y = (uint16_t)(base_y + OBJECT(object_2)->sprite_offset_y);
			OBJECT(object_2)->sprite_y = final_y;
			OBJECT(object_2)->sprite_flags &= 0x7Fu;
			if ((OBJECT(object_2)->flags & 0x80u) != 0u)
			{
				if ((OBJECT(object_2)->contact_mask & 0x80u) == 0u)
					OBJECT(object_2)->sprite_flags |= 0x80u;
				else
				{
					blink_phase = (uint8_t)vblank_count & 7u;
					probe_y_0_15 = blink_phase;
					if (blink_phase < 6u)
						OBJECT(object_2)->sprite_flags |= 0x80u;
				}
			}
			object_2 += 0x80u;
			remaining_count = count - 1u;
			count = remaining_count;
		} while (remaining_count != 0xFFFFu);
		tile_ram_cursor = object_2;
		probe_x_8_15 = count;
		fetch_x_offset_0_7 = final_x;
	}
	else
	{
		do
		{
			OBJECT(object_2)->flags = 0u;
			OBJECT(object_2)->contact_mask = 0u;
			OBJECT(object_2)->rest_y = 0u;
			OBJECT(object_2)->sprite_control = 0u;
			OBJECT(object_2)->frame_extra = 0u;
			OBJECT(object_2)->draw_order = 0u;
			object_2 += 0x80u;
			clear_loop_count = count - 1u;
			count = clear_loop_count;
		} while (clear_loop_count != 0xFFFFu);
		tile_ram_cursor = object_2;
		probe_x_8_15 = count;
	}
	*p_final_x = (*p_final_x & 0xFFFF0000u) | final_x;
	*p_final_y = (*p_final_y & 0xFFFF0000u) | final_y;
}

/* Reads the player's sub-state byte and dispatches to the matching state handler, from clearing fields
   to spawning groups, firing, or updating timers. */
void player_dispatch_state_handler(uint32_t player, uint32_t *p_sub_state, uint32_t *p_scroll_speed, uint32_t *p_tile_data, uint32_t *p_sprite_flags, uint32_t *p_tile_offset, uint32_t *p_source_data, uint32_t *p_sound_data, uint32_t *p_source_data_2)
{
	*p_sub_state = OBJECT(player)->counter;
	*p_sub_state = (uint16_t)(*p_sub_state << 2);
	switch (*p_sub_state)
	{
	case 4:
		player_countdown_spawn_group(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 0:
		clear_object_fields();
		return;
	case 8:
		player_update_scroll_and_act(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 96:
		advance_horse_rider_timer(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 12:
		player_spawn_on_timer(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 16:
		player_step_countdown(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 20:
		player_update_scroll_phases(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 24:
		*p_tile_data = apply_object_velocity(*p_tile_data, player);
		return;
	case 28:
		player_scroll_timer_update(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 32:
	case 68:
		horse_rider_countdown_check(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 36:
		step_horse_rider_timer(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 40:
		player_update_vertical_movement(player, p_scroll_speed, p_tile_data);
		return;
	case 44:
		player_fire_attack(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 48:
		player_group_movement_step(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 52:
		player_group_spawn_on_timer(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 56:
		player_tick_group_timer(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 60:
		player_countdown_or_move(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 64:
		player_group_spawn_on_byte_timer(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 72:
		player_update_group_timer(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 76:
	case 80:
	case 84:
		noop_placeholder();
		return;
	case 88:
		player_run_group_timer(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 92:
		player_clear_flag_spawn_group(player, p_sub_state, p_scroll_speed, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 100:
		player_spawn_group_and_face_right(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 104:
		player_scroll_spawn_reset(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 108:
		player_spawn_group_and_scroll(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 112:
		player_enter_from_left(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 116:
		player_enter_right_check(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 120:
		player_spawn_group_on_ready(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 124:
		horse_rider_check_spawn_flags(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 128:
		player_group_start_walk(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 132:
		player_horse_rider_step(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 136:
		step_player_group_action_timer(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	}
}

/* Decrements the player's countdown and spawns a group with sound when it reaches one, or performs an
   alternate action depending on the player's flag bits. */
void player_countdown_spawn_group(uint32_t player, uint32_t *p_sub_state, uint32_t *p_scroll_speed, uint32_t *p_tile_data, uint32_t *p_sprite_flags, uint32_t *p_tile_offset, uint32_t *p_source_data, uint32_t *p_sound_data, uint32_t *p_source_data_2)
{
	uint32_t ignored_4 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0;
	uint8_t delay_byte = 0;

	*p_sub_state = (*p_sub_state & ~0xFFu) | OBJECT(player)->controls;
	*p_sub_state = *p_sub_state & ~0xF0u;
	if ((OBJECT(player)->terrain_flags & 0x200u) == 0u || (uint8_t)*p_sub_state != 4u)
	{
		if ((OBJECT(player)->terrain_flags & 0x400u) == 0u || (uint8_t)*p_sub_state != 8u)
		{
			delay_byte = OBJECT(player)->delay_byte;
			OBJECT(player)->delay_byte = delay_byte - 1u;
			if (delay_byte != 1u)
			{
				clear_object_fields();
				return;
			}
			player_spawn_group_with_sound(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, &ignored_2, p_source_data, &ignored_3, p_sound_data, p_source_data_2, &ignored_4);
			return;
		}
		*p_sub_state = (*p_sub_state & ~0xFFu) | OBJECT(player)->delay_byte;
		stack = *p_sub_state;
		player_spawn_riders_if_ready(player, &ignored, p_scroll_speed, p_tile_data, p_sprite_flags, &ignored_2, p_source_data, &ignored_3, p_sound_data, p_source_data_2, &ignored_4);
		*p_sub_state = stack;
		OBJECT(player)->delay_byte = *p_sub_state;
		player_stage_enter_left(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, &ignored_2, p_source_data, &ignored_3, p_sound_data, p_source_data_2, &ignored_4);
		return;
	}
	*p_sub_state = (*p_sub_state & ~0xFFu) | OBJECT(player)->delay_byte;
	stack = *p_sub_state;
	player_spawn_riders_if_ready(player, &ignored, p_scroll_speed, p_tile_data, p_sprite_flags, &ignored_2, p_source_data, &ignored_3, p_sound_data, p_source_data_2, &ignored_4);
	*p_sub_state = stack;
	OBJECT(player)->delay_byte = *p_sub_state;
	player_group_spawn_and_reset(player, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, &ignored_2, p_source_data, &ignored_3, p_sound_data, p_source_data_2, &ignored_4);
}

/* Plays sound 0x1C and launches the player upward (status bit 2, y_speed 0x600 unless the layer A scroll
   flag is set and y_fixed is past the limit, y_acceleration -0x40, counter 2), then spawns its group
   with player_group_spawner. */
void player_spawn_group_with_sound(uint32_t player, uint32_t *p_action_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint8_t sound_byte = 0;

	sound_byte = 0x1Cu;
	*p_carry_data = queue_or_play_sound(sound_byte, *p_carry_data);
	OBJECT(player)->status &= 0xDE7Fu;
	OBJECT(player)->status |= 2u;
	OBJECT(player)->terrain_flags &= 0xEFFFu;
	OBJECT(player)->counter = 2u;
	OBJECT(player)->y_speed = 0x600;
	if ((layer_a_scroll_flags & 8u) != 0u && OBJECT(player)->y_fixed >= 0xC90000u)
		OBJECT(player)->y_speed = 0;
	OBJECT(player)->y_acceleration = -0x40;
	OBJECT(player + 0x80u)->terrain_flags = OBJECT(player)->terrain_flags;
	player_group_spawner(player, p_action_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_source_data_2, p_carry_data, p_carry);
}

/* Spawns the player's group of riders or guards, choosing the group type and facing direction from the
   player's state, then fires a projectile and advances the scroll. */
void player_group_spawner(uint32_t player, uint32_t *p_action_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint16_t animation_entry = 0, direction_shift = 0;
	uint32_t count = 0, followup_group_index = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint32_t stack = 0;

	if ((OBJECT(player)->move_flags & 8u) != 0u)
	{
		count = 0x12E00CCu;
		probe_x_8_15 = 0x12E00CCu;
		spawn_player_group_with_special_flip(player, &count, &ignored_5, p_sprite_attributes, p_active_flag, p_source_data_2);
		*p_action_flags = player_rider_direction_sprites[OBJECT(player)->direction];
		probe_x_8_15 = *p_action_flags;
		rider_group_spawn_with_direction(player, p_action_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_object_slot, p_source_data, p_source_data_2, p_carry);
	}
	else
	{
		*p_action_flags = 0x14u;
		probe_x_8_15 = 0x14u;
		if (OBJECT(player)->direction == 0u)
		{
			*p_action_flags = 0x46u;
			probe_x_8_15 = 0x46u;
		}
		OBJECT(player)->box_width = 6u;
		OBJECT(player)->box_height = 0x15u;
		OBJECT(player)->box_offset_x = 0;
		OBJECT(player)->box_offset_y = 0;
		if (OBJECT(player)->angle_offset == 0u)
		{
			direction_shift = OBJECT(player)->direction << 2;
			second_probe_x_0_15 = direction_shift;
			if (OBJECT(player)->ride_state == 0u)
			{
				if ((OBJECT(player)->status & 0x1000u) != 0u)
				{
					*p_action_flags = 0x14u;
					probe_x_8_15 = 0x14u;
					spawn_rider_group_plain(player, p_action_flags, p_sprite_flags, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
					spawn_player_group_with_position(player, p_action_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_object_slot, p_source_data, p_source_data_2);
				}
				else if ((uint8_t)direction_shift == 8u || (uint8_t)direction_shift == 0x18u)
				{
					spawn_rider_group_plain(player, p_action_flags, &ignored_5, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
					select_rider_group_facing_direction(player, p_action_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_object_slot, p_source_data, p_source_data_2);
					OBJECT(player)->sub_step = 0u;
				}
				else
				{
					OBJECT(player)->status |= 0x1000u;
					followup_group_index = 0x11u;
					if ((OBJECT(player)->target_angle & 2u) != 0u)
						followup_group_index = (uint8_t)(followup_group_index + 9u);
					stack = followup_group_index;
					*p_action_flags = 0x14u;
					probe_x_8_15 = *p_action_flags;
					spawn_rider_group_plain(player, p_action_flags, &ignored_5, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, &ignored_6);
					*p_sprite_flags = stack;
					*p_action_flags = (*p_action_flags & ~0xFFFFu) | *p_sprite_flags;
					player_spawn_followup_group(player, p_action_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_object_slot, p_source_data, p_source_data_2, p_carry);
					if (OBJECT(player)->angle_offset == 0u && (uint8_t)(OBJECT(player + 0x80u)->animations >> 16u) == 0u)
						OBJECT(player)->sub_step = 2u;
				}
			}
			else if ((OBJECT(player)->status & 0x200u) != 0u)
			{
				if ((uint8_t)(OBJECT(player + 0x80u)->animations >> 24u) != 0u)
				{
					*p_action_flags = 0x14u;
					probe_x_8_15 = 0x14u;
					spawn_rider_group_plain(player, p_action_flags, p_sprite_flags, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
					spawn_player_group_with_position(player, p_action_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_object_slot, p_source_data, p_source_data_2);
				}
				else
				{
					*p_action_flags = 0x46u;
					probe_x_8_15 = 0x46u;
					spawn_rider_group_plain(player, p_action_flags, p_sprite_flags, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
					spawn_player_group_with_position(player, p_action_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_object_slot, p_source_data, p_source_data_2);
				}
			}
			else
			{
				animation_entry = TABLE32(animation_pairs_055b30, direction_shift);
				stack = animation_entry;
				spawn_rider_group_plain(player, p_action_flags, &ignored_5, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
				*p_action_flags = (*p_action_flags & ~0xFFFFu) | (uint16_t)stack;
				probe_x_8_15 = *p_action_flags;
				rider_group_spawn_with_direction(player, p_action_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_object_slot, p_source_data, p_source_data_2, p_carry);
				if (OBJECT(player)->angle_offset == 0u && (uint8_t)(OBJECT(player + 0x80u)->animations >> 16u) == 0u)
					OBJECT(player)->sub_step = 2u;
			}
		}
		else
		{
			followup_group_index = 0x2Eu;
			stack = followup_group_index;
			*p_action_flags = 0x14u;
			probe_x_8_15 = *p_action_flags;
			spawn_rider_group_plain(player, p_action_flags, &ignored_5, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, &ignored_6);
			*p_sprite_flags = stack;
			*p_action_flags = (*p_action_flags & ~0xFFFFu) | *p_sprite_flags;
			player_spawn_followup_group(player, p_action_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_object_slot, p_source_data, p_source_data_2, p_carry);
			if (OBJECT(player)->angle_offset == 0u && (uint8_t)(OBJECT(player + 0x80u)->animations >> 16u) == 0u)
				OBJECT(player)->sub_step = 2u;
		}
		player_fire_projectile(player, p_sprite_index, p_sprite_attributes, p_count, p_source_data_2);
		*p_carry = advance_sprite_scroll(player);
		clear_object_fields();
	}
}

/* Does nothing; the player handler tables use it as the no-op handler. */
void clear_object_fields(void)
{
}

/* Adds y_acceleration to the player's y_speed and, when the sum is negative, counts down countdown_byte
   and clamps y_speed, then charges or fires if terrain_flags bit 0x40 is set, otherwise checks the
   background tile on stages other than 3, and on stage 3 looks for the closest sprite and, if found,
   lands the player and reinitialises it with player_init_stage_one. */
void player_update_scroll_and_act(uint32_t player, uint32_t *p_scroll_speed, uint32_t *p_tile_data, uint32_t *p_sprite_flags, uint32_t *p_tile_offset, uint32_t *p_tile_position, uint32_t *p_source_data, uint32_t *p_sound_data, uint32_t *p_source_data_2)
{
	uint32_t target_found = 0;
	uint32_t ignored = 0;
	uint8_t countdown_byte = 0;
	uint16_t new_y_speed = 0;

	*p_scroll_speed = (uint16_t)OBJECT(player)->y_acceleration;
	new_y_speed = OBJECT(player)->y_speed + *p_scroll_speed;
	OBJECT(player)->y_speed = new_y_speed;
	if ((int16_t)new_y_speed < 0)
	{
		if (OBJECT(player)->countdown_byte != 0u)
		{
			countdown_byte = OBJECT(player)->countdown_byte;
			OBJECT(player)->countdown_byte = countdown_byte - 1u;
			if (countdown_byte == 1u)
				OBJECT(player)->directions = 0u;
		}
		clamp_object_timer(player);
		if ((OBJECT(player)->terrain_flags & 0x40u) != 0u)
			horse_rider_charge_or_fire(player, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		else if (stage_number != 3u)
			player_check_background_tile(player, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_tile_position, p_source_data, p_sound_data, p_source_data_2);
		else
		{
			find_closest_sprite_for_target(player, p_sprite_flags, p_tile_position, &ignored, p_source_data, p_sound_data, &target_found);
			if (target_found)
			{
				*p_tile_position = (*p_tile_position & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(player)->y += *p_tile_position;
				OBJECT(player)->y -= 0x16u;
				set_object_hitbox_state(player);
				OBJECT(player)->contact_mask &= 0xCFu;
				OBJECT(player)->contact_mask |= 0x10u;
				player_init_stage_one(player, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
			}
		}
	}
}

/* Draws the background scroll layer and, when the tile fetch carries, initialises the player's stage-one
   state. */
void player_check_background_tile(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_tile_index, uint32_t *p_sprite_flags, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_result_carry)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	draw_background_scroll_layer(player, p_tile_index, p_sprite_flags, p_scroll_offset, &ignored, p_tile_data_table, p_tile_pattern_table, p_result_carry, &carry);
	if (carry)
	{
		OBJECT(player)->y += *p_tile_data_table;
		OBJECT(player)->y -= 3u;
		set_object_hitbox_state(player);
		player_init_stage_one(player, p_sprite_index, p_animation_link, p_tile_index, p_sprite_flags, p_tile_data_table, p_tile_pattern_table, p_result_carry);
	}
}

/* Sets the object's combat byte to 0xC0 when script_flags is zero, and always sets colour_override to 1. */
void set_object_hitbox_state(uint32_t object)
{
	if (OBJECT(object)->script_flags == 0u)
		OBJECT(object)->combat = 0xC0u;
	OBJECT(object)->colour_override = 1u;
}

/* Adds y_acceleration to the rider's y_speed and, when the sum is negative, clamps y_speed and calls
   horse_rider_charge_or_fire if terrain_flags bit 0x40 is set. */
void advance_horse_rider_timer(uint32_t horse_rider, uint32_t *p_timer, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_data, uint32_t *p_sound_number, uint32_t *p_source_data, uint32_t *p_sound_data)
{
	uint16_t new_y_speed = 0;

	*p_timer = (uint16_t)OBJECT(horse_rider)->y_acceleration;
	new_y_speed = OBJECT(horse_rider)->y_speed + *p_timer;
	OBJECT(horse_rider)->y_speed = new_y_speed;
	if ((int16_t)new_y_speed < 0)
	{
		clamp_object_timer(horse_rider);
		if ((OBJECT(horse_rider)->terrain_flags & 0x40u) != 0u)
			horse_rider_charge_or_fire(horse_rider, p_timer, p_sprite_flags, p_sprite_index, p_sprite_data, p_sound_number, p_source_data, p_sound_data);
	}
}

/* Clears the horse rider's velocity, fires a projectile or plays a sound depending on the sprite state,
   then spawns a facing-right group or sets the rider's state. */
void horse_rider_charge_or_fire(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_y_position, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_sound_number, uint32_t *p_source_data, uint32_t *p_sound_data)
{
	uint32_t ignored = 0;

	OBJECT(horse_rider)->x_acceleration = 0;
	OBJECT(horse_rider)->x_speed = 0;
	OBJECT(horse_rider)->y_acceleration = 0;
	OBJECT(horse_rider)->y_speed = 0;
	OBJECT(horse_rider + 0x80u)->y = 0u;
	OBJECT(horse_rider + 0x80u)->box_width &= 0xFF00u;
	*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | OBJECT(horse_rider)->terrain_flags;
	*p_sprite_index = *p_sprite_index & ~0xFFF8u;
	if ((uint16_t)*p_sprite_index != 4u)
	{
		*p_sound_number = (*p_sound_number & ~0xFFFFu) | 0x10u;
		*p_sound_data = queue_or_play_sound(*p_sound_number, *p_sound_data);
	}
	else
	{
		*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | 0x5Bu;
		*p_y_position &= ~0xFFFFu;
		probe_x_8_15 = *p_sprite_index;
		probe_y_0_15 &= ~0xFFu;
		spawn_player_projectile(*p_sprite_index, *p_y_position, horse_rider, p_sprite_data, p_sprite_flags, &ignored, p_sound_data);
		*p_sound_number = 0x16u;
		*p_sound_data = queue_or_play_sound(*p_sound_number, *p_sound_data);
	}
	*p_sound_number = apply_speed_to_object_y(*p_sound_number, horse_rider);
	OBJECT(horse_rider)->x_fraction = 0u;
	if ((OBJECT(horse_rider)->status & 0x200u) == 0u)
	{
		horse_rider_spawn_facing_right(horse_rider, p_sprite_index, p_y_position, p_sprite_data, p_sprite_flags, p_sound_number, p_source_data, p_sound_data);
		OBJECT(horse_rider)->delay_byte = 2u;
		OBJECT(horse_rider)->counter = 3u;
		OBJECT(horse_rider + 0x80u)->terrain_flags = OBJECT(horse_rider)->terrain_flags;
		OBJECT(horse_rider)->status |= 0x2000u;
		OBJECT(horse_rider)->animation = 0u;
	}
	else
	{
		OBJECT(horse_rider)->animation = 1u;
		OBJECT(horse_rider)->counter = 0x1Fu;
	}
}

/* Fetches a scroll tile line for the background layer and sets the scroll layer type bits when the
   fetched tile is 5. */
void draw_background_scroll_layer(uint32_t scroll_object, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_result_carry, uint32_t *p_carry)
{
	uint8_t layer_flags = 0, scroll_flags = 0;

	*p_tile_position = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	*p_tile_data_table = 0x22u;
	scroll_flags = 0u;
	probe_x_8_15 = 0u;
	fetch_scroll_line_scroll_layer(scroll_flags, scroll_object, p_tile_index, p_tile_offset, p_scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, p_result_carry, p_carry);
	if (*p_carry)
	{
		*p_tile_index = *p_tile_index & ~0xF8u;
		if ((uint8_t)*p_tile_index != 5u)
			*p_carry = 0u;
		else
		{
			layer_flags = 0x10u;
			probe_x_8_15 = 0x10u;
			if ((probe_tile_number_8_15 & 0x800u) != 0u)
			{
				layer_flags = 0x20u;
				probe_x_8_15 = 0x20u;
			}
			OBJECT(scroll_object)->contact_mask &= 0xCFu;
			OBJECT(scroll_object)->contact_mask |= layer_flags;
			*p_carry = 1u;
		}
	}
}

/* Searches for the closest active sprite to a target point using the sprite search routine, and if found
   and matching a specific flag value, records the slot and sets a hit flag on the object. */
void find_closest_sprite_for_target(uint32_t object, uint32_t *p_result_flags, uint32_t *p_result_distance, uint32_t *p_target_y, uint32_t *p_target_x, uint32_t *p_result_slot, uint32_t *p_target_found)
{
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	*p_target_x = 0x22u;
	*p_target_y = 0u;
	find_object_box_at_point_reverse(*p_target_y, *p_target_x, object, p_result_flags, p_result_distance, p_result_slot, p_target_found);
	if (*p_target_found)
	{
		*p_result_flags = *p_result_flags & ~0xF0u;
		if ((uint8_t)*p_result_flags != 0xBu)
			*p_target_found = 0u;
		else
		{
			OBJECT(object + 0x80u)->target = *p_result_slot;
			OBJECT(object)->terrain_flags |= 0x1000u;
			*p_target_found = 1u;
		}
	}
}

/* Limits the object's y_speed to -0x600 by setting it to that value when the word is below -1536. */
void clamp_object_timer(uint32_t object)
{
	if ((uint16_t)OBJECT(object)->y_speed < 0xFA00u)
		OBJECT(object)->y_speed = -0x600;
}

/* Decrements the player's spawn timer and, when it reaches one, clears state and spawns the player group
   with facing. */
void player_spawn_on_timer(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_result_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data)
{
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(player)->delay_byte;
	OBJECT(player)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	OBJECT(player)->animation = 0u;
	OBJECT(player)->directions = 0u;
	OBJECT(player + 0x80u)->link &= 0x80FFFFFFu;
	rider_spawn_with_facing(player, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_count_3, &ignored, p_active_flag, &ignored_2, p_object_slot, p_source_data);
	OBJECT(player)->counter = 0u;
	OBJECT(player)->mode = 0u;
	OBJECT(player)->status &= 0x93FDu;
	horse_rider_dismount_check(player, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_count_3, p_result_data, p_active_flag, p_object_slot, p_source_data);
}

/* Decrements the player's countdown and when it reaches one either resets and spawns a group with sound,
   or spawns a group and scrolls the background. */
void player_step_countdown(uint32_t player, uint32_t *p_scroll_speed, uint32_t *p_tile_data, uint32_t *p_sprite_flags, uint32_t *p_tile_offset, uint32_t *p_tile_position, uint32_t *p_source_data, uint32_t *p_sound_data, uint32_t *p_source_data_2)
{
	uint32_t ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(player)->delay_byte;
	OBJECT(player)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	if ((OBJECT(player)->terrain_flags & 0x200u) == 0u)
	{
		OBJECT(player + 0x80u)->delay = 0x600u;
		OBJECT(player)->y_acceleration = -0x40;
		OBJECT(player)->status &= 0xB7FFu;
		set_object_hitbox_state(player);
		player_spawn_group_with_sound(player, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, &ignored, p_source_data, &ignored_2, p_sound_data, p_source_data_2, &ignored_3);
		return;
	}
	player_group_spawn_and_scroll(player, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_tile_position, &ignored, p_source_data, &ignored_2, p_sound_data, p_source_data_2);
}

/* Starts the player's drop (status 0x802, counter incremented, y_speed 0x600), spawns its group, plays
   sound 0x1D and fires a projectile, then probes the foreground scroll layer at three offsets and when
   one hits the ground adjusts the player's y by 14, 6 or 0. */
void player_group_spawn_and_scroll(uint32_t player_group, uint32_t *p_sprite_index, uint32_t *p_y_position, uint32_t *p_tile_data, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_pattern, uint32_t *p_source_data, uint32_t *p_carry_data, uint32_t *p_sound_data)
{
	uint32_t carry = 0;
	uint32_t count = 0, drop_sound_number = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	OBJECT(player_group)->status &= 0xDE7Fu;
	OBJECT(player_group)->status |= 0x802u;
	OBJECT(player_group)->counter++;
	OBJECT(player_group)->y_speed = 0x600;
	count = 0x15u;
	probe_x_8_15 = 0x15u;
	spawn_rider_group_plain(player_group, &count, p_y_position, &ignored, p_tile_offset, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_sound_data);
	rider_group_spawn_facing_right(player_group, p_sprite_index, p_tile_data, p_tile_offset, &ignored_2, &ignored_3, p_source_data, p_carry_data, p_sound_data, &carry);
	OBJECT(player_group)->directions = 1u;
	OBJECT(player_group)->draw_order = 0x10u;
	drop_sound_number = 0x1Du;
	*p_sound_data = queue_or_play_sound(drop_sound_number, *p_sound_data);
	player_fire_projectile(player_group, p_tile_data, p_tile_offset, &drop_sound_number, p_sound_data);
	OBJECT(player_group + 0x80u)->tile_position = 0xFFD7u;
	*p_tile_position = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	*p_tile_pattern = 0x1Fu;
	*p_sprite_index &= ~0xFFFFu;
	probe_x_8_15 = *p_sprite_index;
	draw_foreground_scroll_layer(*p_sprite_index, player_group, p_tile_data, p_tile_offset, p_scroll_offset, p_tile_position, p_tile_pattern, p_carry_data, p_sound_data, &carry);
	probe_tile_number_8_15 = *p_tile_data;
	if (carry)
	{
		*p_tile_offset = 0xEu;
		probe_tile_kind_0_15 = 0xEu;
		*p_tile_data = (*p_tile_data & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		*p_tile_data = *p_tile_data | 0x10u;
		probe_tile_number_8_15 = *p_tile_data;
		OBJECT(player_group + 0x80u)->y = *p_tile_data;
		OBJECT(player_group)->y -= *p_tile_offset;
		return;
	}
	*p_tile_position = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	*p_tile_pattern = 0x27u;
	probe_x_8_15 = *p_sprite_index;
	draw_foreground_scroll_layer(*p_sprite_index, player_group, p_tile_data, p_tile_offset, p_scroll_offset, p_tile_position, p_tile_pattern, p_carry_data, p_sound_data, &carry);
	probe_tile_number_8_15 = *p_tile_data;
	if (carry)
	{
		*p_tile_offset = 6u;
		probe_tile_kind_0_15 = 6u;
		*p_tile_data = (*p_tile_data & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		*p_tile_data = *p_tile_data | 0x10u;
		probe_tile_number_8_15 = *p_tile_data;
		OBJECT(player_group + 0x80u)->y = *p_tile_data;
		OBJECT(player_group)->y -= *p_tile_offset;
		return;
	}
	*p_tile_position = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	*p_tile_pattern = 0x2Du;
	probe_x_8_15 = *p_sprite_index;
	draw_foreground_scroll_layer(*p_sprite_index, player_group, p_tile_data, p_tile_offset, p_scroll_offset, p_tile_position, p_tile_pattern, p_carry_data, p_sound_data, &carry);
	probe_tile_number_8_15 = *p_tile_data;
	if (carry == 0u)
	{
		return;
	}
	*p_tile_offset = 0u;
	probe_tile_kind_0_15 = 0u;
	*p_tile_data = (*p_tile_data & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	*p_tile_data = *p_tile_data | 0x10u;
	probe_tile_number_8_15 = *p_tile_data;
	OBJECT(player_group + 0x80u)->y = *p_tile_data;
	OBJECT(player_group)->y -= *p_tile_offset;
}

/* Checks the player's scroll phase and spawns the first group or the group spawner depending on the tile
   type and scroll position. */
void player_update_scroll_phases(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_tile_index, uint32_t *p_sprite_flags, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_result_carry)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, tile_position = 0;
	uint16_t y = 0;

	y = OBJECT(player + 0x80u)->y;
	*p_tile_index = (*p_tile_index & ~0xFFFFu) | y;
	probe_tile_number_8_15 = *p_tile_index;
	if (y == 0u)
	{
		if (OBJECT(player)->y >= 0xC0u)
		{
			OBJECT(player)->y_acceleration = 0x80;
			OBJECT(player)->status &= 0xB7FFu;
			set_object_hitbox_state(player);
			OBJECT(player)->counter = 2u;
			player_group_spawner(player, p_sprite_index, p_animation_link, p_tile_index, p_sprite_flags, &ignored, p_tile_data_table, &ignored_2, p_tile_pattern_table, p_result_carry, &carry);
			return;
		}
		tile_position = 0u;
		fetch_x_offset_0_7 = 0u;
		fetch_x_offset_16_31 = 0u;
		*p_tile_data_table = 0x2Du;
		*p_sprite_index = 0u;
		draw_foreground_scroll_layer(*p_sprite_index, player, p_tile_index, p_sprite_flags, p_scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, p_result_carry, &carry);
		probe_tile_number_8_15 = *p_tile_index;
		if (carry == 0u)
		{
			return;
		}
		if ((uint8_t)*p_tile_index != 5u)
		{
			OBJECT(player)->y_acceleration = 0;
			OBJECT(player)->y_speed = 0;
			*p_tile_index = (*p_tile_index & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			OBJECT(player + 0x80u)->terrain_flags = *p_tile_index;
			*p_sprite_index = 2u;
			player_spawn_first_group(player, p_sprite_index, p_animation_link, p_tile_index, p_sprite_flags, &ignored, p_tile_data_table, &ignored_2, p_tile_pattern_table, p_result_carry);
			OBJECT(player)->counter++;
			return;
		}
		OBJECT(player)->y += *p_tile_data_table;
		OBJECT(player)->y += 0x18u;
		OBJECT(player)->y_acceleration = 0;
		OBJECT(player)->y_speed = 0;
		OBJECT(player)->directions = 0u;
		*p_sprite_index = 0x5Eu;
		player_spawn_first_group(player, p_sprite_index, p_animation_link, p_tile_index, p_sprite_flags, &ignored, p_tile_data_table, &ignored_2, p_tile_pattern_table, p_result_carry);
		OBJECT(player)->status |= 0x10u;
		OBJECT(player)->counter++;
		return;
	}
	*p_tile_index = *p_tile_index & 7u;
	if (*p_tile_index != 5u)
	{
		OBJECT(player)->y_acceleration = 0;
		OBJECT(player)->y_speed = 0;
		*p_tile_index = (*p_tile_index & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		OBJECT(player + 0x80u)->terrain_flags = *p_tile_index;
		*p_sprite_index = 2u;
		player_spawn_first_group(player, p_sprite_index, p_animation_link, p_tile_index, p_sprite_flags, &ignored, p_tile_data_table, &ignored_2, p_tile_pattern_table, p_result_carry);
		OBJECT(player)->counter++;
		return;
	}
	OBJECT(player)->y += *p_tile_data_table;
	OBJECT(player)->y += 0x18u;
	OBJECT(player)->y_acceleration = 0;
	OBJECT(player)->y_speed = 0;
	OBJECT(player)->directions = 0u;
	*p_sprite_index = 0x5Eu;
	player_spawn_first_group(player, p_sprite_index, p_animation_link, p_tile_index, p_sprite_flags, &ignored, p_tile_data_table, &ignored_2, p_tile_pattern_table, p_result_carry);
	OBJECT(player)->status |= 0x10u;
	OBJECT(player)->counter++;
}

/* Fetches the scroll layer's tile at the given position and reports a hit through carry, except when the
   tile's low three bits are 3. */
void draw_foreground_scroll_layer(uint8_t scroll_flags, uint32_t scroll_object, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_result_carry, uint32_t *p_carry)
{
	fetch_scroll_line_scroll_layer(scroll_flags, scroll_object, p_tile_index, p_tile_offset, p_scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, p_result_carry, p_carry);
	*p_tile_index = (*p_tile_index & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	if (*p_carry)
	{
		*p_tile_index = *p_tile_index & ~0xF8u;
		*p_carry = (uint8_t)*p_tile_index < 3u;
		if ((uint8_t)*p_tile_index != 3u)
			*p_carry = 1u;
	}
}

/* Zeroes the object's speeds and, when the high byte of its health is 1, reads an x speed and y step
   from a table by frame_number (x speed negated when health bit 0x10 is set) and applies them; on frame
   0x18 it clears status bit 0x10, starts a jump (y_speed 0x400, y_acceleration -0x40) and increments
   counter. */
uint32_t apply_object_velocity(uint32_t speed, uint32_t object)
{
	uint16_t current_frame = 0, frame_number = 0, x_speed = 0;
	uint32_t velocity_table_pointer = 0;

	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_speed = 0;
	frame_number = OBJECT(object + 0x80u)->frame_number;
	if ((uint8_t)(OBJECT(object)->health >> 8u) != 1u)
		return speed;
	current_frame = frame_number;
	velocity_table_pointer = horse_rider_frame_velocities_ADDRESS + (int16_t)((frame_number - 0x15u) << 2);
	x_speed = (uint16_t)FRAME_VELOCITY(velocity_table_pointer)->x_speed;
	second_probe_x_0_15 = x_speed;
	speed = (speed & ~0xFFFFu) | (uint16_t)FRAME_VELOCITY(velocity_table_pointer)->y_step;
	probe_tile_number_8_15 = speed;
	if ((OBJECT(object)->health & 0x10u) != 0u)
	{
		x_speed = (uint16_t)(0u - x_speed);
		second_probe_x_0_15 = x_speed;
	}
	OBJECT(object)->x_speed = x_speed;
	OBJECT(object)->y += speed;
	if (current_frame == 0x18u)
	{
		OBJECT(object)->status &= ~0x10u;
		OBJECT(object)->y_speed = 0x400;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = -0x40;
		OBJECT(object)->counter++;
	}
	return speed;
}

/* Advances the player's scroll timer, spawns its first group when the timer was zero, and charges or
   checks the background tile when it goes negative. */
void player_scroll_timer_update(uint32_t player, uint32_t *p_scroll_speed, uint32_t *p_tile_data, uint32_t *p_sprite_flags, uint32_t *p_tile_offset, uint32_t *p_tile_position, uint32_t *p_source_data, uint32_t *p_sound_data, uint32_t *p_source_data_2)
{
	uint32_t zero = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t new_y_speed = 0;

	*p_scroll_speed = (uint16_t)OBJECT(player)->y_acceleration;
	new_y_speed = OBJECT(player)->y_speed + *p_scroll_speed;
	zero = new_y_speed == 0u;
	OBJECT(player)->y_speed = new_y_speed;
	if ((int16_t)new_y_speed < 0)
	{
		clamp_object_timer(player);
		if ((OBJECT(player)->terrain_flags & 0x40u) == 0u)
			player_check_background_tile(player, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_tile_position, p_source_data, p_sound_data, p_source_data_2);
		else
		{
			set_object_hitbox_state(player);
			horse_rider_charge_or_fire(player, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		}
	}
	else if (zero)
	{
		*p_scroll_speed = 3u;
		player_spawn_first_group(player, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, &ignored, p_source_data, &ignored_2, p_sound_data, p_source_data_2);
		OBJECT(player)->directions = 0u;
		OBJECT(player)->draw_order = 8u;
	}
}

/* Decrements the horse rider's countdown timer and triggers the player stage enter action when the timer
   reaches one. */
void horse_rider_countdown_check(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_y_position, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_sound_number, uint32_t *p_source_data, uint32_t *p_sound_data)
{
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(horse_rider)->delay_byte;
	OBJECT(horse_rider)->delay_byte = delay_byte - 1u;
	if (delay_byte == 1u)
		player_stage_enter_action(horse_rider, p_sprite_index, p_y_position, p_sprite_data, p_sprite_flags, &ignored, p_sound_number, &ignored_2, p_source_data, p_sound_data);
}

/* Initializes the player's animation and scroll state, spawns a group of members, plays a sound, and
   fires the player's first projectile. */
void player_stage_enter_action(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_sound_number, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_result_carry)
{
	uint32_t ignored_5 = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	OBJECT(player)->status &= 0xDE7Au;
	OBJECT(player)->status |= 0x4002u;
	OBJECT(player)->counter++;
	OBJECT(player)->x_acceleration = 0;
	OBJECT(player)->x_speed = 0;
	OBJECT(player)->y_speed = OBJECT(player + 0x80u)->delay;
	OBJECT(player)->y_acceleration = -0x40;
	count = 0x3Fu;
	probe_x_8_15 = 0x3Fu;
	spawn_rider_group_plain(player, &count, p_count, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_result_carry);
	rider_group_spawn_facing_right(player, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_count_3, &ignored_2, p_source_data, p_object_slot, p_result_carry, &ignored_5);
	advance_sprite_scroll(player);
	OBJECT(player + 0x80u)->tile_position = 0xFFD7u;
	OBJECT(player)->directions = 1u;
	*p_sound_number = 0x1Cu;
	*p_result_carry = queue_or_play_sound(*p_sound_number, *p_result_carry);
	player_fire_projectile(player, p_sprite_flags, p_sprite_attributes, p_sound_number, p_result_carry);
}

/* Checks the player's facing direction and spawns a projectile in the correct direction when facing
   right. */
void player_fire_projectile(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_projectile_slot)
{
	uint8_t x_high_byte = 0;
	uint16_t facing_direction = 0, y_high_byte = 0;

	facing_direction = OBJECT(player)->terrain_flags & 0xFu;
	probe_x_8_15 = facing_direction;
	if (facing_direction != 4u)
		return;
	x_high_byte = 0x80u;
	probe_x_8_15 = 0x80u;
	y_high_byte = 8u;
	probe_y_0_15 = 8u;
	spawn_player_projectile(x_high_byte, y_high_byte, player, p_sprite_index, p_sprite_flags, p_count, p_projectile_slot);
}

/* Adds y_acceleration to the rider's y_speed: when the sum is zero it spawns the plain group 0x40 and
   sets draw_order, when it is negative it clamps y_speed and, depending on move_flags, goal_position and
   terrain_flags, lowers the rider's priority or calls horse_rider_charge_or_fire. */
void step_horse_rider_timer(uint32_t horse_rider, uint32_t *p_timer_low, uint32_t *p_output_1, uint32_t *p_output_2, uint32_t *p_output_3, uint32_t *p_output_4, uint32_t *p_output_5, uint32_t *p_output_6)
{
	uint32_t negative = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t new_y_speed = 0;

	*p_timer_low = (*p_timer_low & ~0xFFFFu) | (uint16_t)OBJECT(horse_rider)->y_acceleration;
	new_y_speed = OBJECT(horse_rider)->y_speed + *p_timer_low;
	negative = new_y_speed >> 15;
	OBJECT(horse_rider)->y_speed = new_y_speed;
	if (new_y_speed == 0u)
	{
		*p_timer_low = 0x40u;
		probe_x_8_15 = 0x40u;
		spawn_rider_group_plain(horse_rider, p_timer_low, p_output_1, p_output_2, p_output_3, &ignored, p_output_4, &ignored_2, p_output_5, p_output_6);
		OBJECT(horse_rider)->draw_order = 0x10u;
		return;
	}
	if (negative == 0u)
	{
		return;
	}
	clamp_object_timer(horse_rider);
	if ((OBJECT(horse_rider)->move_flags & 0x40u) == 0u)
	{
		*p_timer_low = (*p_timer_low & ~0xFFFFu) | OBJECT(horse_rider)->y;
		if (OBJECT(horse_rider + 0x80u)->goal_position < (uint16_t)*p_timer_low)
		{
			OBJECT(horse_rider)->colour_priority = 1u;
			return;
		}
	}
	OBJECT(horse_rider)->directions = 0u;
	if ((OBJECT(horse_rider)->terrain_flags & 0x40u) == 0u || (OBJECT(horse_rider)->terrain_flags & 0x800u) != 0u)
	{
		return;
	}
	set_object_hitbox_state(horse_rider);
	OBJECT(horse_rider)->draw_order = 0x20u;
	if ((OBJECT(horse_rider)->move_flags & 0x40u) == 0u)
	{
		horse_rider_charge_or_fire(horse_rider, p_timer_low, p_output_1, p_output_2, p_output_3, p_output_4, p_output_5, p_output_6);
		return;
	}
	OBJECT(horse_rider)->y -= 8u;
	horse_rider_charge_or_fire(horse_rider, p_timer_low, p_output_1, p_output_2, p_output_3, p_output_4, p_output_5, p_output_6);
}

/* Adjusts the player's vertical speed and position based on its phase and facing direction, updating the
   sprite offset. */
void player_update_vertical_movement(uint32_t player, uint32_t *p_vertical_speed, uint32_t *p_sprite_flags)
{
	uint16_t sprite_flags = (uint16_t)*p_sprite_flags;
	uint16_t box_height = 0, frame_number = 0, tile_position = 0;

	*p_vertical_speed = apply_group_vertical_speed(*p_vertical_speed, player);
	frame_number = OBJECT(player + 0x80u)->frame_number;
	if ((uint8_t)(OBJECT(player)->health >> 8u) == 1u)
	{
		*p_vertical_speed = (*p_vertical_speed & ~0xFFFFu) | 0x10u;
		tile_position = 0xFFEFu;
		second_probe_x_0_15 = 0xFFEFu;
		sprite_flags = 0x14u;
		probe_tile_number_8_15 = 0x14u;
		box_height = 6u;
		if (frame_number == 0x1Eu)
		{
			*p_vertical_speed = (*p_vertical_speed & ~0xFFFFu) | 4u;
			tile_position = 0xFFF3u;
			second_probe_x_0_15 = 0xFFF3u;
			sprite_flags = 0x18u;
			probe_tile_number_8_15 = 0x18u;
			box_height = 8u;
			OBJECT(player)->box_offset_x = 8;
			OBJECT(player)->box_offset_y = 4;
			OBJECT(player)->counter++;
		}
		OBJECT(player)->y -= *p_vertical_speed;
		OBJECT(player + 0x80u)->tile_position = tile_position;
		OBJECT(player)->box_width = sprite_flags;
		OBJECT(player)->box_height = box_height;
	}
	*p_sprite_flags = (*p_sprite_flags & 0xFFFF0000u) | sprite_flags;
}

/* Ends the attack run (spawns its first group 5, moves y down by 4, sets the hitbox and increments
   counter) when the terrain flags show a wall in the x_speed direction or delay_byte runs out; otherwise
   applies the group's vertical speed and fires a projectile whenever the low two bits of delay_byte are
   zero. */
void player_fire_attack(uint32_t player, uint32_t *p_result_flags, uint32_t *p_result_action, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_projectile_count, uint32_t *p_object_slot, uint32_t *p_projectile_slot)
{
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t attack_phase_mask = 0, delay_byte = 0;

	if (OBJECT(player)->x_speed < 0)
	{
		*p_result_flags = OBJECT(player)->terrain_flags;
		*p_result_action = (*p_result_action & ~0xFFFFu) | *p_result_flags;
		if ((*p_result_flags & 0x8020u) == 0u)
		{
			*p_result_action = *p_result_action & ~0xFFF0u;
			if ((uint16_t)*p_result_action == 2u)
			{
				*p_result_flags = 5u;
				player_spawn_first_group(player, p_result_flags, p_result_action, p_sprite_flags, p_sprite_attributes, &ignored, p_projectile_count, &ignored_2, p_object_slot, p_projectile_slot);
				OBJECT(player)->y += 4u;
				OBJECT(player + 0x80u)->tile_position = 0xFFEFu;
				OBJECT(player)->box_width = 0xDu;
				OBJECT(player)->box_height = 6u;
				OBJECT(player)->box_offset_x = 0;
				OBJECT(player)->box_offset_y = 0;
				OBJECT(player)->counter++;
			}
			else
			{
				*p_result_action = apply_group_vertical_speed(*p_result_action, player);
				*p_result_flags = (*p_result_flags & ~0xFFu) | OBJECT(player)->delay_byte;
				attack_phase_mask = *p_result_flags & 3u;
				*p_result_flags = (*p_result_flags & ~0xFFu) | attack_phase_mask;
				if (attack_phase_mask == 0u)
				{
					*p_result_flags = OBJECT(player)->terrain_flags;
					*p_result_flags = *p_result_flags & 7u;
					if (*p_result_flags == 4u)
					{
						*p_result_flags = 0x40u;
						*p_result_action = (*p_result_action & ~0xFFFFu) | 4u;
						probe_x_8_15 = *p_result_flags;
						spawn_player_projectile_type2(*p_result_flags, *p_result_action, player, p_sprite_flags, p_sprite_attributes, p_projectile_count, p_projectile_slot);
					}
					else
						spawn_player_projectile_attack(player, p_sprite_flags, p_sprite_attributes, p_projectile_count, p_projectile_slot);
				}
				delay_byte = OBJECT(player)->delay_byte;
				OBJECT(player)->delay_byte = delay_byte - 1u;
				if (delay_byte == 1u)
				{
					*p_result_flags = 5u;
					player_spawn_first_group(player, p_result_flags, p_result_action, p_sprite_flags, p_sprite_attributes, &ignored, p_projectile_count, &ignored_2, p_object_slot, p_projectile_slot);
					OBJECT(player)->y += 4u;
					OBJECT(player + 0x80u)->tile_position = 0xFFEFu;
					OBJECT(player)->box_width = 0xDu;
					OBJECT(player)->box_height = 6u;
					OBJECT(player)->box_offset_x = 0;
					OBJECT(player)->box_offset_y = 0;
					OBJECT(player)->counter++;
					return;
				}
			}
			return;
		}
	}
	else
	{
		*p_result_flags = OBJECT(player)->terrain_flags;
		*p_result_action = (*p_result_action & ~0xFFFFu) | *p_result_flags;
		if ((*p_result_flags & 0x4010u) == 0u)
		{
			*p_result_action = *p_result_action & ~0xFFF0u;
			if ((uint16_t)*p_result_action != 1u)
			{
				*p_result_action = apply_group_vertical_speed(*p_result_action, player);
				*p_result_flags = (*p_result_flags & ~0xFFu) | OBJECT(player)->delay_byte;
				attack_phase_mask = *p_result_flags & 3u;
				*p_result_flags = (*p_result_flags & ~0xFFu) | attack_phase_mask;
				if (attack_phase_mask == 0u)
				{
					*p_result_flags = OBJECT(player)->terrain_flags;
					*p_result_flags = *p_result_flags & 7u;
					if (*p_result_flags == 4u)
					{
						*p_result_flags = 0x40u;
						*p_result_action = (*p_result_action & ~0xFFFFu) | 4u;
						probe_x_8_15 = *p_result_flags;
						spawn_player_projectile_type2(*p_result_flags, *p_result_action, player, p_sprite_flags, p_sprite_attributes, p_projectile_count, p_projectile_slot);
					}
					else
						spawn_player_projectile_attack(player, p_sprite_flags, p_sprite_attributes, p_projectile_count, p_projectile_slot);
				}
				delay_byte = OBJECT(player)->delay_byte;
				OBJECT(player)->delay_byte = delay_byte - 1u;
				if (delay_byte == 1u)
				{
					*p_result_flags = 5u;
					player_spawn_first_group(player, p_result_flags, p_result_action, p_sprite_flags, p_sprite_attributes, &ignored, p_projectile_count, &ignored_2, p_object_slot, p_projectile_slot);
					OBJECT(player)->y += 4u;
					OBJECT(player + 0x80u)->tile_position = 0xFFEFu;
					OBJECT(player)->box_width = 0xDu;
					OBJECT(player)->box_height = 6u;
					OBJECT(player)->box_offset_x = 0;
					OBJECT(player)->box_offset_y = 0;
					OBJECT(player)->counter++;
				}
				return;
			}
		}
	}
	*p_result_flags = 5u;
	player_spawn_first_group(player, p_result_flags, p_result_action, p_sprite_flags, p_sprite_attributes, &ignored, p_projectile_count, &ignored_2, p_object_slot, p_projectile_slot);
	OBJECT(player)->y += 4u;
	OBJECT(player + 0x80u)->tile_position = 0xFFEFu;
	OBJECT(player)->box_width = 0xDu;
	OBJECT(player)->box_height = 6u;
	OBJECT(player)->box_offset_x = 0;
	OBJECT(player)->box_offset_y = 0;
	OBJECT(player)->counter++;
}

/* Applies the group's vertical speed; when the high byte of health is 1 it sets the hitbox and moves the
   player by 4 until frame 0x21, on which it spawns the group with facing, resets counter, mode and
   animation, runs horse_rider_dismount_check and advances the sprite scroll. */
void player_group_movement_step(uint32_t player, uint32_t *p_sprite_flags, uint32_t *p_speed, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_result_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data)
{
	uint16_t tile_position = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	*p_speed = apply_group_vertical_speed(*p_speed, player);
	*p_sprite_flags = OBJECT(player + 0x80u)->frame_number;
	if (*p_sprite_flags == 0x21u)
	{
		OBJECT(player)->x_speed = 0;
		OBJECT(player)->y_speed = 0;
	}
	if ((uint8_t)(OBJECT(player)->health >> 8u) == 1u)
	{
		*p_speed = (*p_speed & ~0xFFFFu) | 0xFFFCu;
		tile_position = 0xFFF3u;
		second_probe_x_0_15 = 0xFFF3u;
		OBJECT(player)->box_width = 6u;
		OBJECT(player)->box_height = 0xAu;
		OBJECT(player)->box_offset_x = 0;
		OBJECT(player)->box_offset_y = 0;
		if (*p_sprite_flags == 0x21u)
		{
			spawn_rider_group_with_facing(player, p_sprite_flags, p_speed, p_sprite_attributes, p_count_3, &ignored, p_active_flag, &ignored_2, p_object_slot, p_source_data);
			OBJECT(player)->status &= 0xDFFBu;
			OBJECT(player)->counter = 0u;
			OBJECT(player)->mode = 0u;
			OBJECT(player)->animation = 0u;
			horse_rider_dismount_check(player, p_sprite_flags, p_speed, p_sprite_attributes, p_count_3, p_result_data, p_active_flag, p_object_slot, p_source_data);
			advance_sprite_scroll(player);
			return;
		}
		OBJECT(player)->y += *p_speed;
		OBJECT(player + 0x80u)->tile_position = tile_position;
	}
}

/* Passes the object's current x_speed and the given speed to set_group_vertical_speed. */
uint32_t apply_group_vertical_speed(uint32_t speed, uint32_t group)
{
	uint16_t x_speed = 0;

	x_speed = (uint16_t)OBJECT(group)->x_speed;
	return set_group_vertical_speed(x_speed, speed, group);
}

/* Stores the given word in x_speed and clears y_speed, then sets y_speed to -0x400 when the low bits of
   terrain_flags are 2 or to 0x400 when they are 1, through set_object_vertical_speed. */
uint32_t set_group_vertical_speed(uint16_t group_index, uint32_t speed, uint32_t group)
{
	uint32_t ignored = 0;
	uint32_t vertical_speed = 0;

	OBJECT(group)->x_speed = group_index;
	OBJECT(group)->y_speed = 0;
	speed = (speed & ~0xFFFFu) | OBJECT(group)->terrain_flags;
	speed = speed & ~0xFFF8u;
	speed = (speed & ~0xFFFFu) | (uint16_t)(speed - 1u);
	if ((uint16_t)speed == 1u)
	{
		vertical_speed = 0xFC00u;
		set_object_vertical_speed(group, &vertical_speed, &ignored);
		return vertical_speed;
	}
	if ((uint16_t)speed != 0u)
		return speed;
	vertical_speed = slow_speed_value_ADDRESS;
	set_object_vertical_speed(group, &vertical_speed, &ignored);
	return vertical_speed;
}

/* Sets the object's vertical speed, negating it if the object is facing a specific direction, and clears
   the carry flag. */
void set_object_vertical_speed(uint32_t object, uint32_t *p_vertical_speed, uint32_t *p_carry)
{
	if ((OBJECT(object)->health & 0x10u) != 0u)
		*p_vertical_speed = (uint16_t)(0u - *p_vertical_speed);
	*p_vertical_speed = (int16_t)*p_vertical_speed;
	*p_carry = 0u;
	OBJECT(object)->y_speed = *p_vertical_speed;
	probe_y_0_15 = *p_vertical_speed & 0xFFu;
}

/* Counts down the player's countdown and when it reaches one spawns the plain group 2 and the second
   group, restarts the countdown at 16, gives the player an x_speed of 0x200 (sign by health bit 0x10)
   and increments counter. */
void player_group_spawn_on_timer(uint32_t player, uint32_t *p_speed, uint32_t *p_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_result_carry)
{
	uint32_t ignored_6 = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint16_t countdown = 0;

	countdown = OBJECT(player)->countdown;
	OBJECT(player)->countdown = countdown - 1u;
	if (countdown != 1u)
		return;
	count = 2u;
	probe_x_8_15 = 2u;
	spawn_rider_group_plain(player, &count, p_count, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_result_carry);
	rider_group_spawn_facing_right(player, p_speed, p_sprite_flags, p_sprite_attributes, &ignored_2, p_active_flag, &ignored_4, p_object_slot, p_result_carry, &ignored_6);
	OBJECT(player)->countdown = 0x10u;
	*p_speed = (*p_speed & ~0xFFFFu) | 0x200u;
	if ((OBJECT(player)->health & 0x10u) == 0u)
		*p_speed = (*p_speed & ~0xFFFFu) | (uint16_t)(0u - *p_speed);
	OBJECT(player)->x_speed = *p_speed;
	OBJECT(player)->counter++;
}

/* Counts down the player's countdown and when it reaches one stops its x_speed; a player of kind 3 then
   spawns its first group 0x25 and jumps to counter 0x20, any other kind restarts the countdown at 60 and
   increments counter. */
void player_tick_group_timer(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t countdown = 0;

	countdown = OBJECT(player)->countdown;
	OBJECT(player)->countdown = countdown - 1u;
	if (countdown != 1u)
		return;
	OBJECT(player)->x_speed = 0;
	if (OBJECT(player)->kind == 3u)
	{
		*p_sprite_index = 0x25u;
		player_spawn_first_group(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2);
		OBJECT(player)->counter = 0x20u;
		return;
	}
	OBJECT(player)->countdown = 0x3Cu;
	OBJECT(player)->counter++;
}

/* Counts down the player's timer and spawns the player group on expiry, or adjusts its horizontal
   position each frame. */
void player_countdown_or_move(uint32_t player, uint32_t *p_remaining_time, uint32_t *p_speed, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_result_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data)
{
	uint32_t countdown = 0, ignored = 0, ignored_2 = 0;
	uint16_t countdown_2 = 0, countdown_parity = 0;

	countdown_2 = OBJECT(player)->countdown;
	OBJECT(player)->countdown = countdown_2 - 1u;
	if (countdown_2 == 1u)
	{
		rider_spawn_with_facing(player, p_remaining_time, p_speed, p_sprite_attributes, p_count_3, &ignored, p_active_flag, &ignored_2, p_object_slot, p_source_data);
		OBJECT(player)->status &= 0x7FFFu;
		OBJECT(player)->counter = 0u;
		OBJECT(player)->mode = 0u;
		horse_rider_dismount_check(player, p_remaining_time, p_speed, p_sprite_attributes, p_count_3, p_result_data, p_active_flag, p_object_slot, p_source_data);
		return;
	}
	countdown = OBJECT(player)->countdown;
	*p_speed = (*p_speed & ~0xFFFFu) | 1u;
	countdown_parity = countdown & 1u;
	*p_remaining_time = countdown_parity;
	if (countdown_parity != 0u)
		*p_speed = (*p_speed & ~0xFFFFu) | (uint16_t)(0u - *p_speed);
	OBJECT(player)->x += *p_speed;
}

/* Decrements the player's byte-sized spawn timer and when it reaches one, resets the player's state,
   spawns a group of members facing right, and advances the sprite scroll. */
void player_group_spawn_on_byte_timer(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_result_carry)
{
	uint32_t ignored_6 = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t countdown_byte = 0;

	countdown_byte = OBJECT(player)->countdown_byte;
	OBJECT(player)->countdown_byte = countdown_byte - 1u;
	if (countdown_byte != 1u)
		return;
	OBJECT(player)->status &= 0x7FFFu;
	OBJECT(player)->counter = 0u;
	OBJECT(player)->mode = 0u;
	OBJECT(player)->ride_state = 3u;
	OBJECT(player)->angle_offset++;
	advance_sprite_scroll(player);
	count = 0x34u;
	probe_x_8_15 = 0x34u;
	spawn_rider_group_plain(player, &count, p_count, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_result_carry);
	rider_group_spawn_facing_right(player, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, p_active_flag, &ignored_4, p_object_slot, p_result_carry, &ignored_6);
}

/* Adds y_acceleration to the player's y_speed; when the sum is zero it spawns the plain group 0x40, and
   when it is negative it clamps y_speed, clears directions and calls horse_rider_charge_or_fire if
   terrain_flags bit 0x40 is set. */
void player_update_group_timer(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t negative = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t new_y_speed = 0;

	*p_sprite_index = (uint16_t)OBJECT(player)->y_acceleration;
	new_y_speed = OBJECT(player)->y_speed + *p_sprite_index;
	negative = new_y_speed >> 15;
	OBJECT(player)->y_speed = new_y_speed;
	if (new_y_speed == 0u)
	{
		*p_sprite_index = 0x40u;
		probe_x_8_15 = 0x40u;
		spawn_rider_group_plain(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2);
	}
	else if (negative)
	{
		clamp_object_timer(player);
		OBJECT(player)->directions = 0u;
		if ((OBJECT(player)->terrain_flags & 0x40u) != 0u)
			horse_rider_charge_or_fire(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2);
	}
}

/* An empty function that does nothing. */
void noop_placeholder(void)
{
}

/* Adds y_acceleration to the player's y_speed: when the sum is zero and move_flags bit 8 is set it
   spawns the special group and sets the hitbox; when it is negative it clamps y_speed and, once the
   player's y is back at its rest_y, stops it, fires a projectile if the terrain direction is 4, resets
   counter and mode and spawns its groups and a type A projectile. */
void player_run_group_timer(uint32_t player, uint32_t *p_timer_result, uint32_t *p_sprite_index, uint32_t *p_tile_index, uint32_t *p_sprite_flags, uint32_t *p_screen_y, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_result_carry)
{
	uint32_t negative = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, projectile_type = 0, terrain_or_projectile_code = 0, y = 0;
	uint16_t new_vertical_speed = 0, rest_y = 0, current_y_position = 0;

	*p_timer_result = (uint16_t)OBJECT(player)->y_acceleration;
	new_vertical_speed = OBJECT(player)->y_speed + *p_timer_result;
	negative = new_vertical_speed >> 15;
	OBJECT(player)->y_speed = new_vertical_speed;
	if (new_vertical_speed == 0u)
	{
		if ((OBJECT(player)->move_flags & 8u) != 0u)
		{
			*p_timer_result = 0x12E00CCu;
			probe_x_8_15 = 0x12E00CCu;
			spawn_player_group_with_special_flip(player, p_timer_result, p_sprite_index, p_sprite_flags, &ignored_4, p_result_carry);
			spawn_player_group_with_position(player, p_timer_result, p_tile_index, p_sprite_flags, &ignored_4, p_tile_data_table, &ignored_5, p_tile_pattern_table, p_result_carry);
			OBJECT(player)->box_width = 8u;
			OBJECT(player)->box_height = 0xCu;
			OBJECT(player)->box_offset_x = 4;
			OBJECT(player)->box_offset_y = 0x18;
		}
	}
	else if (negative)
	{
		clamp_object_timer(player);
		y = OBJECT(player)->y;
		rest_y = OBJECT(player + 0x80u)->rest_y;
		current_y_position = y;
		*p_timer_result = (uint16_t)(current_y_position - rest_y);
		if (current_y_position <= rest_y)
		{
			OBJECT(player)->y = OBJECT(player + 0x80u)->rest_y;
			OBJECT(player)->x_acceleration = 0;
			OBJECT(player)->x_speed = 0;
			OBJECT(player)->y_acceleration = 0;
			OBJECT(player)->y_speed = 0;
			OBJECT(player + 0x80u)->y = 0u;
			OBJECT(player + 0x80u)->box_width &= 0xFF00u;
			OBJECT(player + 0x80u)->terrain_flags = OBJECT(player)->terrain_flags;
			terrain_or_projectile_code = OBJECT(player)->terrain_flags;
			terrain_or_projectile_code = terrain_or_projectile_code & 7u;
			if (terrain_or_projectile_code == 4u)
			{
				projectile_type = 0x5Bu;
				*p_sprite_index &= ~0xFFFFu;
				probe_x_8_15 = projectile_type;
				probe_y_0_15 = 0u;
				spawn_player_projectile(projectile_type, *p_sprite_index, player, &ignored, p_sprite_flags, &ignored_2, &ignored_3);
			}
			OBJECT(player)->counter = 0u;
			OBJECT(player)->mode = 0u;
			OBJECT(player)->status &= 0xB3FDu;
			*p_timer_result = 0x513Eu;
			player_spawn_group_reversed(player, p_timer_result, p_sprite_index, p_sprite_flags, p_result_carry);
			spawn_player_group_with_position(player, p_timer_result, p_tile_index, p_sprite_flags, &ignored_4, p_tile_data_table, &ignored_5, p_tile_pattern_table, p_result_carry);
			spawn_player_shot_type_a(player, p_tile_index, p_sprite_flags, p_screen_y, &ignored_4, p_tile_data_table, p_result_carry);
			OBJECT(player)->box_width = 8u;
			OBJECT(player)->box_height = 0xBu;
			OBJECT(player)->box_offset_x = 0;
			OBJECT(player)->box_offset_y = 0x21;
		}
	}
}

/* Unless status bit 0x200 is set, clears animation and status bit 0x10, spawns the player's group
   through player_reset_and_spawn_group with status bit 15 cleared meanwhile (then restored), and sets
   counter to 24. */
void player_clear_flag_spawn_group(uint32_t player, uint32_t *p_scroll_flags, uint32_t *p_action_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_sound_data, uint32_t *p_source_data_2)
{
	uint32_t ignored_4 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, status_bit = 0;
	uint32_t stack = 0;

	if ((OBJECT(player)->status & 0x200u) != 0u)
		return;
	OBJECT(player)->animation = 0u;
	OBJECT(player)->status &= ~0x10u;
	status_bit = OBJECT(player)->status;
	status_bit = status_bit & 0x8000u;
	stack = status_bit;
	OBJECT(player)->status &= 0x7FFFu;
	player_reset_and_spawn_group(player, &ignored, p_action_flags, p_sprite_attributes, &ignored_2, p_source_data, &ignored_3, p_sound_data, p_source_data_2, &ignored_4);
	*p_scroll_flags = stack;
	OBJECT(player)->status |= *p_scroll_flags;
	OBJECT(player)->counter = 0x18u;
}

/* Resets the player's combat state, spawns the first group and a facing-right group, then adjusts the
   spawn position and clears the timers. */
void player_spawn_group_and_face_right(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t ignored_6 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if ((OBJECT(player)->status & 0x200u) != 0u)
		return;
	OBJECT(player)->animation = 0u;
	OBJECT(player)->counter = 6u;
	OBJECT(player)->status |= 0x802u;
	OBJECT(player)->status &= 0xBE7Fu;
	reset_object_combat_state(player);
	*p_sprite_index = 0x5Eu;
	player_spawn_first_group(player, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
	rider_group_spawn_facing_right(player, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, p_active_flag, &ignored_4, p_source_data, p_source_data_2, &ignored_6);
	OBJECT(player)->y += 0x10u;
	OBJECT(player)->x_acceleration = 0;
	OBJECT(player)->x_speed = 0;
}

/* When the player's movement flags are clear, advances the scroll, spawns with facing, resets the
   counter, and spawns a group with sound. */
void player_scroll_spawn_reset(uint32_t player, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_sound_data, uint32_t *p_source_data_2)
{
	uint32_t ignored_8 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, status = 0;
	uint16_t blocking_status_bits = 0;

	status = OBJECT(player)->status;
	blocking_status_bits = status & 0x1200u;
	*p_sprite_flags = blocking_status_bits;
	if (blocking_status_bits == 0u)
	{
		OBJECT(player)->animation = 0u;
		advance_sprite_scroll(player);
		rider_spawn_with_facing(player, &ignored_3, &ignored_4, &ignored_5, p_count, &ignored, &ignored_6, &ignored_2, &ignored_7, p_source_data_2);
		OBJECT(player)->x_speed = OBJECT(player + 0x80u)->countdown;
		OBJECT(player)->countdown_byte = 0u;
		OBJECT(player)->status |= 2u;
		OBJECT(player)->status &= ~0x181u;
		OBJECT(player)->counter = 1u;
		player_spawn_group_with_sound(player, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_count, &ignored, p_source_data, &ignored_2, p_sound_data, p_source_data_2, &ignored_8);
	}
}

/* Checks the player's state flags; if clear, resets the step, clears the timers, spawns a group with
   scrolling, and resets the combat state. */
void player_spawn_group_and_scroll(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_tile_offset, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t ignored = 0, ignored_2 = 0, status = 0;
	uint16_t blocking_status_bits = 0;

	status = OBJECT(player)->status;
	blocking_status_bits = status & 0x1200u;
	*p_sprite_index = blocking_status_bits;
	if (blocking_status_bits == 0u)
	{
		OBJECT(player)->animation = 0u;
		OBJECT(player)->entry_timer = 0u;
		OBJECT(player)->counter = 4u;
		OBJECT(player)->status |= 0x800u;
		OBJECT(player)->x_acceleration = 0;
		OBJECT(player)->x_speed = 0;
		player_group_spawn_and_scroll(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_tile_offset, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2);
		reset_object_combat_state(player);
	}
}

/* Checks the player's state flags; if clear, resets the step and delegates to player_enter_left to begin
   the player's left-side entrance. */
void player_enter_from_left(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0, status = 0;
	uint16_t blocking_status_bits = 0;

	status = OBJECT(player)->status;
	blocking_status_bits = status & 0x1200u;
	*p_sprite_index = blocking_status_bits;
	if (blocking_status_bits == 0u)
	{
		OBJECT(player)->animation = 0u;
		player_enter_left(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2, &ignored_3);
	}
}

/* Checks the player's movement flags and, when clear, triggers the player's right-side entrance. */
void player_enter_right_check(uint32_t player, uint32_t *p_movement_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data)
{
	uint32_t ignored_8 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, status = 0;
	uint16_t blocking_status_bits = 0;

	status = OBJECT(player)->status;
	blocking_status_bits = status & 0x1200u;
	*p_movement_flags = blocking_status_bits;
	if (blocking_status_bits == 0u)
	{
		OBJECT(player)->animation = 0u;
		player_spawn_riders_if_ready(player, &ignored, &ignored_2, &ignored_3, p_count_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, p_source_data, &ignored_8);
		player_enter_right(player, p_movement_flags, p_sprite_index, p_sprite_attributes, p_count_3, &ignored_4, p_active_flag, &ignored_6, p_object_slot, p_source_data, &ignored_8);
	}
}

/* Spawns the player's first group with speed when its spawn flag is clear, then stores the scroll
   offset. */
void player_spawn_group_on_ready(uint32_t player, uint32_t *p_scroll_offset, uint32_t *p_sprite_index, uint32_t *p_vertical_speed, uint32_t *p_tile_data, uint32_t *p_tile_pattern, uint32_t *p_sound_data, uint32_t *p_spawn_carry)
{
	uint32_t ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0, status = 0;
	uint16_t blocking_status_bits = 0;

	status = OBJECT(player)->status;
	blocking_status_bits = status & 0x1200u;
	*p_scroll_offset = blocking_status_bits;
	if (blocking_status_bits == 0u)
	{
		second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | (uint8_t)(OBJECT(player)->animation - 1u);
		*p_scroll_offset = OBJECT(player + 0x80u)->countdown;
		probe_x_8_15 = *p_scroll_offset;
		OBJECT(player)->animation = 0u;
		player_spawn_group_with_speed(player, p_scroll_offset, p_sprite_index, p_vertical_speed, p_tile_data, &ignored, p_tile_pattern, &ignored_2, p_sound_data, p_spawn_carry, &ignored_3);
	}
}

/* Reads the horse rider's spawn flags and spawns a facing-right group when the relevant flag bits are
   clear. */
void horse_rider_check_spawn_flags(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_y_position, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_sound_data)
{
	uint32_t status = 0;
	uint16_t blocking_status_bits = 0;

	status = OBJECT(horse_rider)->status;
	blocking_status_bits = status & 0x1200u;
	*p_sprite_index = blocking_status_bits;
	if (blocking_status_bits == 0u)
	{
		OBJECT(horse_rider)->animation = 0u;
		horse_rider_spawn_facing_right(horse_rider, p_sprite_index, p_y_position, p_sprite_data, p_sprite_flags, p_active_flag, p_source_data, p_sound_data);
		OBJECT(horse_rider)->delay_byte = 2u;
		OBJECT(horse_rider)->counter = 3u;
		OBJECT(horse_rider + 0x80u)->terrain_flags = OBJECT(horse_rider)->terrain_flags;
		OBJECT(horse_rider)->status |= 0x2000u;
		OBJECT(horse_rider)->animation = 0u;
	}
}

/* Starts the player group's walk initialization when the object's state byte is zero, setting its walk
   speed and spawning the group. */
void player_group_start_walk(uint32_t player_group, uint32_t *p_state, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	if ((uint8_t)(OBJECT(player_group)->health >> 8u) != 0u)
		return;
	OBJECT(player_group)->countdown = 0x34u;
	player_group_init_walk(player_group, p_state, p_sprite_index, p_sprite_flags, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
}

/* Starts a hop: sets counter 0x21, an x_speed of 0x80 (negated when health bit 0x10 is set), y_speed
   0x300 and y_acceleration -0x40, and spawns the plain group 0x44. */
void player_group_init_walk(uint32_t player, uint32_t *p_state, uint32_t *p_count, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint16_t x_speed = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	OBJECT(player)->counter = 0x21u;
	x_speed = 0x80u;
	if ((OBJECT(player)->health & 0x10u) != 0u)
		x_speed = (uint16_t)(0u - x_speed);
	OBJECT(player)->x_speed = x_speed;
	OBJECT(player)->y_speed = 0x300;
	OBJECT(player)->y_acceleration = -0x40;
	*p_state = 0x44u;
	probe_x_8_15 = 0x44u;
	spawn_rider_group_plain(player, p_state, p_count, p_sprite_index, p_sprite_flags, &ignored, p_active_flag, &ignored_2, p_object_slot, p_source_data_2);
}

/* Counts down countdown and adds y_acceleration to y_speed; when the speed is negative it clamps it and,
   if terrain_flags bit 0x40 is set, stops the player and either (countdown at zero) spawns it with
   facing and resets counter and mode, or spawns the plain group 4, sets delay_byte 4 and increments
   counter. */
void player_horse_rider_step(uint32_t player, uint32_t *p_velocity_x, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_result_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data)
{
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t new_vertical_speed = 0;

	decrement_timer_if_positive(player);
	*p_velocity_x = (uint16_t)OBJECT(player)->y_acceleration;
	new_vertical_speed = OBJECT(player)->y_speed + *p_velocity_x;
	OBJECT(player)->y_speed = new_vertical_speed;
	if ((int16_t)new_vertical_speed < 0)
	{
		clamp_object_timer(player);
		if ((OBJECT(player)->terrain_flags & 0x40u) != 0u)
		{
			clear_object_velocities(player);
			OBJECT(player + 0x80u)->y = 0u;
			OBJECT(player + 0x80u)->box_width &= 0xFF00u;
			apply_speed_to_object_y(*p_active_flag, player);
			if (OBJECT(player)->countdown == 0u)
			{
				rider_spawn_with_facing(player, p_velocity_x, p_sprite_index, p_sprite_attributes, p_count_3, &ignored, p_active_flag, &ignored_2, p_object_slot, p_source_data);
				OBJECT(player)->status &= 0x7FFFu;
				OBJECT(player)->counter = 0u;
				OBJECT(player)->mode = 0u;
				horse_rider_dismount_check(player, p_velocity_x, p_sprite_index, p_sprite_attributes, p_count_3, p_result_data, p_active_flag, p_object_slot, p_source_data);
				return;
			}
			*p_velocity_x = 4u;
			probe_x_8_15 = 4u;
			spawn_rider_group_plain(player, p_velocity_x, p_sprite_index, p_sprite_attributes, p_count_3, &ignored, p_active_flag, &ignored_2, p_object_slot, p_source_data);
			OBJECT(player)->delay_byte = 4u;
			OBJECT(player)->counter++;
		}
	}
}

/* Decrements the group's action timer and, when it expires, either spawns the next group or toggles
   facing and starts walking. */
void step_player_group_action_timer(uint32_t player_group, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags, uint32_t *p_carry_state, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data)
{
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t delay_byte = 0;

	decrement_timer_if_positive(player_group);
	delay_byte = OBJECT(player_group)->delay_byte;
	OBJECT(player_group)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	if (OBJECT(player_group)->countdown == 0u)
	{
		rider_spawn_with_facing(player_group, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_sprite_flags, &ignored, p_active_flag, &ignored_2, p_object_slot, p_source_data);
		OBJECT(player_group)->status &= 0x7FFFu;
		OBJECT(player_group)->counter = 0u;
		OBJECT(player_group)->mode = 0u;
		horse_rider_dismount_check(player_group, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_sprite_flags, p_carry_state, p_active_flag, p_object_slot, p_source_data);
		return;
	}
	OBJECT(player_group)->health ^= 0x10u;
	player_group_init_walk(player_group, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_sprite_flags, p_active_flag, p_object_slot, p_source_data);
}

/* Decrements the 16-bit timer at offset 0x32 of the object by one, but only when it is not already zero. */
void decrement_timer_if_positive(uint32_t object)
{
	if (OBJECT(object)->countdown != 0u)
		OBJECT(object)->countdown--;
}

/* Dispatches the player group's current action by index, calling the matching handler for each of the
   nineteen action types. */
void dispatch_player_group_action(uint32_t *p_action_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags_2, uint32_t *p_carry_state, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_player_group, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	OBJECT(*p_player_group)->countdown_byte = 0u;
	*p_action_index = IN_PAGE(*p_action_index, OBJECT(*p_player_group)->counter);
	*p_action_index = LINKED(*p_action_index, *p_action_index & 0xFFu);
	*p_action_index = LINKED(*p_action_index, (uint16_t)(*p_action_index << 2));
	switch ((uint16_t)*p_action_index)
	{
	case 0:
		probe_x_8_15 = *p_action_index;
		player_fire_when_idle(*p_player_group, p_sprite_attributes, p_sprite_flags_2, p_active_flag, p_source_data_2);
		return;
	case 4:
		check_player_group_timer(*p_player_group, p_action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		return;
	case 8:
		probe_x_8_15 = *p_action_index;
		player_group_step_timer(*p_player_group, p_action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		return;
	case 12:
		player_group_check_land(*p_player_group, p_action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		return;
	case 16:
		probe_x_8_15 = *p_action_index;
		group_countdown_check(*p_player_group, p_action_index, p_active_flag, p_source_data_2);
		return;
	case 20:
		probe_x_8_15 = *p_action_index;
		player_set_jump_velocity(*p_player_group, p_action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		return;
	case 24:
		probe_x_8_15 = *p_action_index;
		player_group_check_goal_and_fire(*p_player_group, p_action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		return;
	case 28:
		probe_x_8_15 = *p_action_index;
		decrement_group_timer(*p_player_group, p_active_flag, p_source_data_2);
		return;
	case 32:
		player_group_check_jump(*p_player_group, p_action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		return;
	case 36:
		probe_x_8_15 = *p_action_index;
		decrement_timer_wrap_counter(*p_player_group);
		return;
	case 40:
		probe_x_8_15 = *p_action_index;
		advance_player_countdown_spawn_group(*p_player_group, p_action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		return;
	case 44:
		probe_x_8_15 = *p_action_index;
		group_clear_when_inactive(*p_player_group, p_action_index, p_active_flag, p_source_data_2);
		return;
	case 48:
		probe_x_8_15 = *p_action_index;
		player_spawn_group_on_timer(*p_player_group, p_action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		return;
	case 52:
		probe_x_8_15 = *p_action_index;
		clamp_object_x_to_minimum(*p_player_group);
		return;
	case 56:
		probe_x_8_15 = *p_action_index;
		player_spawn_group_with_thrown_item(*p_player_group, p_action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_carry_state, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		return;
	case 60:
		player_spawn_group_on_scroll(p_action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_player_group, p_source_data, p_object_slot, p_source_data_2);
		return;
	case 64:
		check_player_group_scroll_threshold(p_action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_carry_state, p_count_3, p_active_flag, p_player_group, p_source_data, p_object_slot, p_source_data_2);
		return;
	case 68:
		probe_x_8_15 = *p_action_index;
		player_spawn_group_with_mount(*p_player_group, p_action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		return;
	case 72:
		probe_x_8_15 = *p_action_index;
		clear_group_on_timer_expiry(*p_player_group, p_action_index, p_active_flag, p_source_data_2);
		return;
	}
}

/* When the high byte of the player's health is zero, fires a projectile and launches the player into a
   hop (x_speed from its partner's countdown, y_speed 0x200, y_acceleration -0x20) and increments
   counter. */
void player_fire_when_idle(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_spawn_result)
{
	if ((uint8_t)(OBJECT(player)->health >> 8u) != 0u)
		return;
	player_fire_projectile(player, p_sprite_index, p_sprite_flags, p_count, p_spawn_result);
	OBJECT(player)->x_speed = OBJECT(player + 0x80u)->countdown;
	OBJECT(player)->y_speed = 0x200;
	OBJECT(player)->y_acceleration = -0x20;
	OBJECT(player)->counter++;
}

/* When y_speed is negative, clamps it and, if terrain_flags bit 0x40 is set, lands the player with
   player_group_spawn_projectile. */
void check_player_group_timer(uint32_t player, uint32_t *p_state_word, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint16_t y_speed = 0;

	y_speed = OBJECT(player)->y_speed;
	*p_state_word = (*p_state_word & ~0xFFFFu) | y_speed;
	probe_x_8_15 = *p_state_word;
	if ((int16_t)y_speed < 0)
	{
		clamp_object_timer(player);
		if ((OBJECT(player)->terrain_flags & 0x40u) != 0u)
			player_group_spawn_projectile(player, p_state_word, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
	}
}

/* Spawns a player group, adjusts the player's movement speed, and fires a projectile if the object's
   state at offset 0x36 is four. */
void player_group_spawn_projectile(uint32_t player, uint32_t *p_state, uint32_t *p_count, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	*p_state = 0x2Bu;
	probe_x_8_15 = 0x2Bu;
	spawn_rider_group_plain(player, p_state, p_count, p_sprite_index, p_sprite_flags, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
	OBJECT(player)->delay_byte = 4u;
	OBJECT(player)->counter = 2u;
	OBJECT(player)->x_acceleration = 0;
	OBJECT(player)->x_speed = 0;
	*p_active_flag = apply_speed_to_object_y(*p_active_flag, player);
	OBJECT(player)->y_acceleration = 0;
	OBJECT(player)->y_speed = 0;
	OBJECT(player)->y -= 0x10u;
	OBJECT(player + 0x80u)->tile_position += 0x10u;
	*p_state = (*p_state & ~0xFFFFu) | OBJECT(player)->terrain_flags;
	*p_state = *p_state & ~0xFFF8u;
	probe_x_8_15 = *p_state;
	if ((uint16_t)*p_state == 4u)
	{
		*p_state = (*p_state & ~0xFFFFu) | 0x2Bu;
		probe_x_8_15 = *p_state;
		*p_count = 0u;
		probe_y_0_15 = *p_count;
		spawn_player_projectile(*p_state, *p_count, player, p_sprite_index, p_sprite_flags, p_active_flag, p_source_data_2);
	}
}

/* Decrements the player's timer byte at offset 0x34 and spawns a new group with a jump speed when the
   timer reaches one. */
void player_group_step_timer(uint32_t player, uint32_t *p_state, uint32_t *p_count, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(player)->delay_byte;
	OBJECT(player)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	*p_state = 0x2Cu;
	probe_x_8_15 = 0x2Cu;
	spawn_rider_group_plain(player, p_state, p_count, p_sprite_index, p_sprite_flags, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
	OBJECT(player)->y_speed = 0x180;
	OBJECT(player)->y_acceleration = -0x40;
	OBJECT(player)->counter++;
}

/* When y_speed is negative, clamps it and, if terrain_flags bit 0x40 is set, spawns the plain group
   0x2D, stops the player (delay_byte 0x20, counter 4), sets its priority flags and clears the group's
   object slots. */
void player_group_check_land(uint32_t player, uint32_t *p_state, uint32_t *p_count, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_count_2, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t y_speed = 0;

	y_speed = OBJECT(player)->y_speed;
	*p_state = (*p_state & ~0xFFFFu) | y_speed;
	probe_x_8_15 = *p_state;
	if ((int16_t)y_speed < 0)
	{
		clamp_object_timer(player);
		if ((OBJECT(player)->terrain_flags & 0x40u) != 0u)
		{
			*p_state = 0x2Du;
			probe_x_8_15 = 0x2Du;
			spawn_rider_group_plain(player, p_state, p_count, p_sprite_index, p_sprite_flags, p_count_3, &ignored, p_source_data, p_object_slot, &ignored_2);
			apply_speed_to_object_y(ignored, player);
			OBJECT(player)->y_acceleration = 0;
			OBJECT(player)->y_speed = 0;
			OBJECT(player)->delay_byte = 0x20u;
			OBJECT(player)->counter = 4u;
			set_object_priority_flags(player);
			clear_object_slots(player, p_count_2, p_source_data_2);
		}
	}
}

/* Decrements the group's countdown timer at offset 0x34 and clears the group state when it reaches zero. */
void group_countdown_check(uint32_t group, uint32_t *p_player_index, uint32_t *p_member_count, uint32_t *p_end_address)
{
	uint32_t ignored = 0;
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(group)->delay_byte;
	OBJECT(group)->delay_byte = delay_byte - 1u;
	if (delay_byte == 1u)
		clear_group_state(group, p_player_index, p_member_count, p_end_address, &ignored);
}

/* Clears the five consecutive objects of a group, resets its record fields and linked object slots, and
   marks the player stored in the next object's y_acceleration as dying in players_dying. */
void clear_group_state(uint32_t group, uint32_t *p_player_index, uint32_t *p_count, uint32_t *p_end_address, uint32_t *p_carry)
{
	uint16_t count = 0;
	uint32_t object = 0, player_spawn_record = 0;
	uint16_t slot_count_remaining = 0;

	object = group;
	count = 5u;
	do
	{
		OBJECT(object)->sprite_control = 0u;
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->action_time_byte = 0u;
		OBJECT(object)->draw_order = 0u;
		OBJECT(object)->frame_extra = 0u;
		slot_count_remaining = count - 1u;
		count = slot_count_remaining;
		object += 0x80u;
	} while (slot_count_remaining != 0xFFFFu);
	OBJECT(group)->rest_y = 0u;
	player_spawn_record = OBJECT(group + 0x80u)->record_pointer;
	PLAYER_SPAWN_RECORD(player_spawn_record)->script_end = 4u;
	PLAYER_SPAWN_RECORD(player_spawn_record)->facing = 0u;
	PLAYER_SPAWN_RECORD(player_spawn_record)->flags &= 0x7Fu;
	OBJECT(group + 0x80u)->box_width &= 0xFF00u;
	OBJECT(group)->animation_flags = 0u;
	clear_object_slots(group, p_count, p_end_address);
	probe_x_8_15 = 0u;
	*p_carry = 0u;
	*p_player_index = (uint8_t)OBJECT(group + 0x80u)->y_acceleration;
	players_dying |= shl32(1u, (int)(*p_player_index & 7u));
}

/* Unless the high byte of the player's health is set, starts a jump: gives it an upward y_speed and
   y_acceleration with a landing goal 0x18 above, spawns the first group, shifts x by 16 left or right by
   its facing bit and advances the counter. */
void player_set_jump_velocity(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	if ((uint8_t)(OBJECT(player)->health >> 8u) != 0u)
		return;
	OBJECT(player + 0x80u)->goal_position = OBJECT(player)->y - 0x18u;
	OBJECT(player + 0x80u)->box_width = (OBJECT(player + 0x80u)->box_width & 0xFF00u) | 0x1u;
	OBJECT(player)->directions = 1u;
	OBJECT(player)->colour_priority = 1u;
	OBJECT(player)->y_speed = -0x100;
	OBJECT(player)->y_acceleration = -0x80;
	*p_sprite_index = 8u;
	player_spawn_first_group(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	OBJECT(player)->status |= 0x800u;
	*p_sprite_index = 0x10u;
	probe_x_8_15 = 0x10u;
	if ((OBJECT(player)->health & 0x10u) == 0u)
	{
		*p_sprite_index = (uint16_t)(0u - *p_sprite_index);
		probe_x_8_15 = *p_sprite_index;
	}
	OBJECT(player)->x += *p_sprite_index;
	OBJECT(player)->counter++;
}

/* While the player rises (negative y_speed), clamps its timer and, once its y reaches the next object's
   goal_position on the ground, shifts x by 8 by its facing bit, toggles the facing and spawns a
   projectile. */
void player_group_check_goal_and_fire(uint32_t player, uint32_t *p_state_word, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint16_t horizontal_nudge = 0;

	if (OBJECT(player)->y_speed < 0)
	{
		clamp_object_timer(player);
		*p_state_word = (*p_state_word & ~0xFFFFu) | OBJECT(player)->y;
		probe_x_8_15 = *p_state_word;
		if ((uint16_t)*p_state_word <= OBJECT(player + 0x80u)->goal_position)
		{
			OBJECT(player)->directions = 0u;
			if ((OBJECT(player)->terrain_flags & 0x40u) != 0u)
			{
				horizontal_nudge = 8u;
				if ((OBJECT(player)->health & 0x10u) == 0u)
					horizontal_nudge = (uint16_t)(0u - horizontal_nudge);
				OBJECT(player)->x += horizontal_nudge;
				OBJECT(player)->health ^= 0x10u;
				player_group_spawn_projectile(player, p_state_word, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
			}
		}
	}
}

/* Decrements the group's timer and, when it reaches one, sets the state and clears the object slots. */
void decrement_group_timer(uint32_t group, uint32_t *p_count, uint32_t *p_end_address)
{
	uint16_t countdown = 0;

	countdown = OBJECT(group)->countdown;
	OBJECT(group)->countdown = countdown - 1u;
	if (countdown != 1u)
		return;
	OBJECT(group)->delay_byte = 0x20u;
	OBJECT(group)->counter = 4u;
	set_object_priority_flags(group);
	clear_object_slots(group, p_count, p_end_address);
}

/* When the player's y_speed is negative, spawns a plain player group and sets the counter to 1. */
void player_group_check_jump(uint32_t player, uint32_t *p_state, uint32_t *p_count, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint16_t y_speed = 0;

	y_speed = OBJECT(player)->y_speed;
	*p_state = (*p_state & ~0xFFFFu) | y_speed;
	probe_x_8_15 = *p_state;
	if ((int16_t)y_speed < 0)
	{
		*p_state = 0x2Au;
		probe_x_8_15 = 0x2Au;
		spawn_rider_group_plain(player, p_state, p_count, p_sprite_index, p_sprite_flags, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		OBJECT(player)->counter = 1u;
	}
}

/* Decrements the timer at offset 0x32 by one; when it reaches zero it resets the timer to 64 and
   increments a byte counter at offset 0x35. */
void decrement_timer_wrap_counter(uint32_t object)
{
	uint16_t countdown = 0;

	countdown = OBJECT(object)->countdown;
	OBJECT(object)->countdown = countdown - 1u;
	if (countdown == 1u)
	{
		OBJECT(object)->countdown = 0x40u;
		OBJECT(object)->counter++;
	}
}

/* Decrements the player's spawn timer and, when it reaches one, spawns a follow-up group and clears the
   player's object slots. */
void advance_player_countdown_spawn_group(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t countdown = 0;

	countdown = OBJECT(player)->countdown;
	OBJECT(player)->countdown = countdown - 1u;
	if (countdown != 1u)
		return;
	spawn_player_group_with_direction(player, p_sprite_attributes, p_count_3, &ignored);
	*p_sprite_index = 0x21u;
	player_spawn_followup_group(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, &ignored_2, p_source_data, p_source_data_2, &ignored, &ignored_3);
	OBJECT(player + 0x80u)->sprite_zoom_x = 0x40u;
	OBJECT(player + 0x80u)->sprite_zoom_y = 0x40u;
	OBJECT(player)->counter++;
	clear_object_slots(player, p_count, p_object_slot);
}

/* Clears the group state when the group's active flag at offset 0x17 is zero. */
void group_clear_when_inactive(uint32_t group, uint32_t *p_player_index, uint32_t *p_member_count, uint32_t *p_end_address)
{
	uint32_t ignored = 0;

	if (OBJECT(group)->frame_time == 0u)
		clear_group_state(group, p_player_index, p_member_count, p_end_address, &ignored);
}

/* While the player rises (negative y_speed), clamps its timer and, once its y reaches the next object's
   rest_y, snaps y to it and spawns a group facing right. */
void player_spawn_group_on_timer(uint32_t player, uint32_t *p_scroll_offset, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_end_address)
{
	if (OBJECT(player)->y_speed >= 0)
		return;
	clamp_object_timer(player);
	*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | OBJECT(player)->y;
	probe_x_8_15 = *p_scroll_offset;
	if (OBJECT(player + 0x80u)->rest_y < (uint16_t)*p_scroll_offset)
	{
		return;
	}
	OBJECT(player)->y = OBJECT(player + 0x80u)->rest_y;
	player_spawn_group_facing_right(player, p_scroll_offset, p_sprite_index, p_animation_link, p_sprite_flags, p_count_3, p_object_slot, p_source_data, p_source_data_2, p_end_address);
}

/* Clears the player's velocities, spawns a first group then a facing-right group, and advances the
   player's state counter. */
void player_spawn_group_facing_right(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t ignored_5 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	OBJECT(player)->x_acceleration = 0;
	OBJECT(player)->x_speed = 0;
	OBJECT(player)->y_acceleration = 0;
	OBJECT(player)->y_speed = 0;
	OBJECT(player)->flags |= 0x10u;
	OBJECT(player)->counter++;
	OBJECT(player)->status &= ~0xC0Au;
	*p_sprite_index = (uint8_t)(0x3Au + (uint8_t)(OBJECT(player + 0x80u)->y_fixed >> 24u));
	player_spawn_first_group(player, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
	rider_group_spawn_facing_right(player, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &ignored_5);
}

/* Raises the object's x to a minimum of 16 and, when it was below, clears all flags except bit 4. */
void clamp_object_x_to_minimum(uint32_t object)
{
	if (X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_LEFT(0x60)))
	{
		OBJECT(object)->x = PAST_LEFT(0x60);
		OBJECT(object)->flags &= 0x10u;
	}
}

/* When the player's timer has expired, clamps it and spawns a group facing right with a projectile if
   the threshold is reached. */
void player_spawn_group_with_thrown_item(uint32_t player, uint32_t *p_scroll_offset, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_projectile_type, uint32_t *p_screen_y, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_end_address)
{
	if (OBJECT(player)->y_speed >= 0)
		return;
	clamp_object_timer(player);
	*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | OBJECT(player)->y;
	probe_x_8_15 = *p_scroll_offset;
	if (OBJECT(player + 0x80u)->rest_y < (uint16_t)*p_scroll_offset)
	{
		return;
	}
	OBJECT(player)->y = OBJECT(player + 0x80u)->rest_y;
	OBJECT(player)->x_acceleration = -0x10;
	OBJECT(player)->counter = 0xFu;
	*p_scroll_offset = 0x49u;
	player_spawn_group_with_projectile(player, p_scroll_offset, p_sprite_index, p_animation_link, p_sprite_flags, p_projectile_type, p_screen_y, p_object_slot, p_source_data, p_source_data_2, p_end_address);
}

/* Spawns a player group facing right with a projectile type B, clears the player's object slots, and
   returns the updated threshold. */
void player_spawn_group_with_projectile(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t ignored_6 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	OBJECT(player)->y_acceleration = 0;
	OBJECT(player)->y_speed = 0;
	OBJECT(player)->y -= 8u;
	OBJECT(player)->status &= ~0xC0Au;
	OBJECT(player)->flags |= 0x10u;
	player_spawn_first_group(player, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, p_screen_y, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	rider_group_spawn_facing_right(player, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_screen_y, &ignored_2, p_source_data, p_source_data_2, &ignored_5, &ignored_6);
	spawn_player_shot_type_b(player, p_sprite_flags, p_sprite_attributes, p_threshold, p_screen_y, &ignored_2, &ignored_5);
	clear_object_slots(player, p_count, p_object_slot);
}

/* Reads the player's x_speed: when it is zero or its magnitude is above 16 it only updates the group's
   scroll position, otherwise it spawns a group with scroll. */
void player_spawn_group_on_scroll(uint32_t *p_scroll_offset, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_group, uint32_t *p_player, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_end_address)
{
	uint16_t x_speed = 0;

	x_speed = OBJECT(*p_player)->x_speed;
	*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | x_speed;
	if (x_speed == 0u)
	{
		probe_x_8_15 = *p_scroll_offset;
		update_group_scroll_position(p_scroll_offset, p_group, p_player, p_end_address);
		return;
	}
	if (OBJECT(*p_player)->x_speed < 0)
		*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | (uint16_t)(0u - *p_scroll_offset);
	if ((uint16_t)*p_scroll_offset >= 0x11u)
	{
		probe_x_8_15 = *p_scroll_offset;
		update_group_scroll_position(p_scroll_offset, p_group, p_player, p_end_address);
		return;
	}
	*p_scroll_offset = 0x53u;
	player_spawn_group_with_scroll(p_scroll_offset, p_sprite_index, p_animation_link, p_sprite_flags, p_count_3, p_group, p_player, p_source_data, p_source_data_2, p_end_address);
}

/* Spawns a player group facing right with hidden flags, clears its projectile, then updates the group's
   scroll position. */
void player_spawn_group_with_scroll(uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_scroll_offset, uint32_t *p_group, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_end_address)
{
	uint32_t ignored_6 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	OBJECT(*p_group)->x_acceleration = 0;
	OBJECT(*p_group)->x_speed = 0;
	OBJECT(*p_group)->contact_mask |= 0x80u;
	OBJECT(*p_group + 0x80u)->contact_mask |= 0x80u;
	OBJECT(*p_group + 0x100u)->contact_mask |= 0x80u;
	player_spawn_first_group(*p_group, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	rider_group_spawn_facing_right(*p_group, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_count_3, &ignored_2, p_source_data, p_source_data_2, &ignored_5, &ignored_6);
	clear_player_shot_type_b(*p_group);
	update_group_scroll_position(p_sprite_index, p_scroll_offset, p_group, p_end_address);
}

/* Clears the group's object slots, applies its speed offset, and clears its sub-object state when the
   group is past the scroll threshold. */
void update_group_scroll_position(uint32_t *p_player_index, uint32_t *p_scroll_offset, uint32_t *p_group, uint32_t *p_end_address)
{
	uint32_t ignored = 0;

	clear_object_slots(*p_group, p_scroll_offset, p_end_address);
	*p_scroll_offset = apply_scroll_movement_to_object(*p_scroll_offset, *p_group);
	if (X_BETWEEN(OBJECT(*p_group)->x, PAST_LEFT(0x70), PAST_LEFT(0)))
	{
		if (*p_group == SPRITE_RAM + 0x1C80u || *p_group == SPRITE_RAM + 0x1F80u || *p_group == SPRITE_RAM + 0x2280u || *p_group == SPRITE_RAM + 0x2580u)
			clear_group_state(*p_group, p_player_index, p_scroll_offset, p_end_address, &ignored);
		else
		{
			*p_group -= 0x100u;
			clear_group_state(*p_group, p_player_index, p_scroll_offset, p_end_address, &ignored);
		}
	}
}

/* Sets bits 4 and 5 of the player's flags, spawns the player entry group unless the next object's frame
   number is one of two known values, then updates the group's scroll position, or when the player's
   x_speed magnitude is 16 or less hides three objects and spawns a group with scroll. */
void check_player_group_scroll_threshold(uint32_t *p_scroll_offset, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_threshold, uint32_t *p_count_3, uint32_t *p_group, uint32_t *p_player, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_end_address)
{
	uint32_t ignored = 0;
	uint16_t x_speed = 0;

	OBJECT(*p_player)->flags |= 0x30u;
	*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | OBJECT(*p_player + 0x80u)->frame_number;
	*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | (uint16_t)(*p_scroll_offset - 0xE1u);
	if ((uint16_t)*p_scroll_offset >= 2u)
	{
		*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | OBJECT(*p_player + 0x80u)->frame_number;
		*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | (uint16_t)(*p_scroll_offset - 0x2Cu);
		if ((uint16_t)*p_scroll_offset >= 2u)
			spawn_player_entry_group(*p_player, p_scroll_offset, p_animation_link, p_sprite_flags, p_sprite_attributes, p_threshold, p_count_3, p_source_data, p_source_data_2, &ignored);
	}
	x_speed = OBJECT(*p_player)->x_speed;
	*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | x_speed;
	if (x_speed == 0u)
	{
		probe_x_8_15 = *p_scroll_offset;
		update_group_scroll_position(p_scroll_offset, p_group, p_player, p_end_address);
		return;
	}
	if (OBJECT(*p_player)->x_speed < 0)
		*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | (uint16_t)(0u - *p_scroll_offset);
	if ((uint16_t)*p_scroll_offset >= 0x11u)
	{
		probe_x_8_15 = *p_scroll_offset;
		update_group_scroll_position(p_scroll_offset, p_group, p_player, p_end_address);
		return;
	}
	OBJECT(*p_player + 0x200u)->contact_mask |= 0x80u;
	OBJECT(*p_player + 0x280u)->contact_mask |= 0x80u;
	OBJECT(*p_player + 0x300u)->contact_mask |= 0x80u;
	*p_scroll_offset = 0x60u;
	player_spawn_group_with_scroll(p_scroll_offset, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_group, p_player, p_source_data, p_source_data_2, p_end_address);
}

/* Clamps the player's timer and spawns a group facing left with a mount if the mount flag is set. */
void player_spawn_group_with_mount(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_member_counter, uint32_t *p_sound_number, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	clamp_object_timer(player);
	if ((OBJECT(player)->terrain_flags & 0x40u) != 0u)
		player_spawn_group_with_horse(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_member_counter, p_sound_number, p_source_data, p_source_data_2, p_object_slot);
}

/* Spawns a player group facing left with a mount, sets the spawn timer and plays a sound. */
void player_spawn_group_with_horse(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_member_counter, uint32_t *p_sound_number, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint16_t position_offset = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, sprite_index = 0;

	clear_object_velocities(player);
	position_offset = (uint16_t)(OBJECT(player + 0x80u)->tile_position + 1u);
	OBJECT(player)->y += position_offset;
	OBJECT(player + 0x80u)->tile_position -= position_offset;
	sprite_index = 0x22u;
	player_spawn_first_group(player, &sprite_index, p_animation_link, &ignored, p_sprite_attributes, p_member_counter, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	count = 0x5Bu;
	probe_x_8_15 = 0x5Bu;
	rider_group_spawn_facing_left(player, &count, p_animation_link, p_sprite_flags, p_sprite_attributes, p_member_counter, &ignored_2, p_source_data, p_source_data_2, &ignored_5);
	set_default_mount_scale(player, p_sprite_index, p_object_slot);
	OBJECT(player)->countdown = 0x40u;
	*p_sound_number = 0xBu;
	*p_object_slot = queue_or_play_sound(*p_sound_number, *p_object_slot);
	OBJECT(player)->counter = 9u;
}

/* Decrements the group's countdown timer and, when it reaches zero, clears the group's object slots and
   resets its state. */
void clear_group_on_timer_expiry(uint32_t group, uint32_t *p_player_index, uint32_t *p_scroll_offset, uint32_t *p_end_address)
{
	uint32_t ignored_3 = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(group)->delay_byte;
	OBJECT(group)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	clear_object_slots(group, &ignored, &ignored_2);
	clear_group_state(group, p_player_index, p_scroll_offset, p_end_address, &ignored_3);
}

/* Clears seven 128-byte object slots starting from the pointer stored at offset 0x1C of the object,
   zeroing fields at offsets 0, 2, 6, 0x22 and 0x60 in each slot. */
void clear_object_slots(uint32_t object, uint32_t *p_count, uint32_t *p_end_address)
{
	uint16_t slot_count_remaining = 0;

	*p_end_address = OBJECT(object)->frame;
	*p_count = 7u;
	do
	{
		mem_write16(*p_end_address, 0u);
		mem_write16(*p_end_address + 2u, 0u);
		mem_write16(*p_end_address + 0x60u, 0u);
		mem_write16(*p_end_address + 6u, 0u);
		mem_write8(*p_end_address + 0x22u, 0u);
		*p_end_address += 0x80u;
		slot_count_remaining = *p_count - 1u;
		*p_count = slot_count_remaining;
	} while (slot_count_remaining != 0xFFFFu);
}

/* Clears the player's movement flags, looks up its animation state in the jump table, and dispatches to
   the matching player or horse rider state handler. */
void dispatch_player_rider_state(uint16_t speed_byte, uint32_t scroll_base, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_object, uint32_t *p_object_slot)
{
	uint32_t jump_target = 0;

	OBJECT(*p_object)->terrain_flags &= 0xFFCFu;
	OBJECT(*p_object)->countdown_byte = 0u;
	*p_animation_link = IN_PAGE(*p_animation_link, OBJECT(*p_object)->counter);
	*p_animation_link = LINKED(*p_animation_link, *p_animation_link & 0xFFu);
	*p_animation_link = LINKED(*p_animation_link, (uint16_t)(*p_animation_link << 2));
	jump_target = code_table_0569fa[(uint16_t)*p_animation_link / 4u];
	switch (jump_target)
	{
	case horse_rider_aim_and_spawn_group_ADDRESS:
		horse_rider_aim_and_spawn_group(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_aim_and_spawn_rider_group_ADDRESS:
		player_aim_and_spawn_rider_group(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_group_mount_horse_ADDRESS:
		player_group_mount_horse(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_enter_stage_fight_ADDRESS:
		player_enter_stage_fight(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_countdown_spawn_riders_ADDRESS:
		player_countdown_spawn_riders(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_followup_group_phase_five_ADDRESS:
		spawn_followup_group_phase_five(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case advance_rider_phase_ADDRESS:
		advance_rider_phase(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_rider_group_phase_nine_ADDRESS:
		spawn_rider_group_phase_nine(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_spawn_projectile_or_horse_ADDRESS:
		player_spawn_projectile_or_horse(*p_object, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_horse_rider_timer_tick_ADDRESS:
		player_horse_rider_timer_tick(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_spawn_death_explosion_ADDRESS:
		player_spawn_death_explosion(*p_object, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_horse_rider_enter_check_ADDRESS:
		player_horse_rider_enter_check(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_horse_rider_reinforce_ADDRESS:
		player_horse_rider_reinforce(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_rider_player_ADDRESS:
		spawn_rider_player(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_spawn_wave_by_timer_ADDRESS:
		player_spawn_wave_by_timer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case check_rider_dismount_or_advance_ADDRESS:
		check_rider_dismount_or_advance(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case dismount_rider_if_requested_ADDRESS:
		dismount_rider_if_requested(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_player_group_facing_right_ADDRESS:
		spawn_player_group_facing_right(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case update_horse_rider_group_ADDRESS:
		update_horse_rider_group(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_update_and_spawn_next_ADDRESS:
		player_update_and_spawn_next(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_respawn_from_parent_ADDRESS:
		player_respawn_from_parent(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object, p_object_slot);
		return;
	case check_rider_vertical_entry_ADDRESS:
		check_rider_vertical_entry(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case check_rider_horizontal_entry_ADDRESS:
		check_rider_horizontal_entry(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case decrement_group_spawn_counter_ADDRESS:
		decrement_group_spawn_counter(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case rider_state_empty_handler_ADDRESS:
		rider_state_empty_handler();
		return;
	case spawn_player_rider_if_needed_ADDRESS:
		spawn_player_rider_if_needed(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_rider_aim_at_scroll_position_ADDRESS:
		player_rider_aim_at_scroll_position(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_respawn_clear_flag_ADDRESS:
		player_respawn_clear_flag(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case skip_rider_state_noop_ADDRESS:
		skip_rider_state_noop();
		return;
	case player_spawn_with_rider_source_ADDRESS:
		player_spawn_with_rider_source(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_player_group_on_approach_ADDRESS:
		spawn_player_group_on_approach(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_player_group_on_countdown_ADDRESS:
		spawn_player_group_on_countdown(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case horse_rider_countdown_and_spawn_ADDRESS:
		horse_rider_countdown_and_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_player_rider_group_ADDRESS:
		spawn_player_rider_group(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_rider_transition_timer_ADDRESS:
		player_rider_transition_timer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case decrement_object_counter_ADDRESS:
		decrement_object_counter(*p_object);
		return;
	case player_position_check_spawn_ADDRESS:
		player_position_check_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case check_group_position_threshold_ADDRESS:
		check_group_position_threshold(*p_object);
		return;
	case advance_player_rider_timer_ADDRESS:
		advance_player_rider_timer(*p_object);
		return;
	case enter_player_rider_attack_state_ADDRESS:
		enter_player_rider_attack_state(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case update_player_rider_countdown_ADDRESS:
		update_player_rider_countdown(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case horse_rider_step_ADDRESS:
		horse_rider_step(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case player_countdown_spawn_reset_ADDRESS:
		player_countdown_spawn_reset(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_rider_prepare_group_ADDRESS:
		player_rider_prepare_group(speed_byte, scroll_base, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case player_rider_update_state_ADDRESS:
		player_rider_update_state(speed_byte, scroll_base, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case update_player_rider_combat_ADDRESS:
		update_player_rider_combat(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case countdown_then_spawn_riders_ADDRESS:
		countdown_then_spawn_riders(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case update_rider_timer_and_spawn_ADDRESS:
		update_rider_timer_and_spawn(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case countdown_set_state_spawn_ADDRESS:
		countdown_set_state_spawn(speed_byte, scroll_base, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case countdown_clear_flags_advance_ADDRESS:
		countdown_clear_flags_advance(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case spawn_player_rider_with_random_ADDRESS:
		spawn_player_rider_with_random(speed_byte, *p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case initialize_player_rider_spawn_ADDRESS:
		initialize_player_rider_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_rider_check_distance_ADDRESS:
		player_rider_check_distance(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case player_launch_group_after_delay_ADDRESS:
		player_launch_group_after_delay(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_charge_forward_ADDRESS:
		player_charge_forward(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_player_group_on_vertical_match_ADDRESS:
		spawn_player_group_on_vertical_match(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_rider_tick_step_timer_ADDRESS:
		player_rider_tick_step_timer(*p_object);
		return;
	case player_scroll_charge_ADDRESS:
		player_scroll_charge(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_player_group_range_check_ADDRESS:
		spawn_player_group_range_check(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_slide_scroll_ADDRESS:
		player_slide_scroll(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case set_timer_on_threshold_ADDRESS:
		set_timer_on_threshold(*p_object);
		return;
	case update_player_rider_phases_ADDRESS:
		update_player_rider_phases(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case set_object_position_from_table_ADDRESS:
		set_object_position_from_table(*p_object);
		return;
	case set_flag_and_run_shared_handler_ADDRESS:
		set_flag_and_run_shared_handler(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_rider_countdown_then_spawn_ADDRESS:
		player_rider_countdown_then_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_rider_charge_timer_ADDRESS:
		player_rider_charge_timer(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case player_spawn_group_while_moving_ADDRESS:
		player_spawn_group_while_moving(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_group_spawn_when_stage_ready_ADDRESS:
		player_group_spawn_when_stage_ready(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_rider_spawn_group_ADDRESS:
		player_rider_spawn_group(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case player_draw_scroll_layer_ADDRESS:
		player_draw_scroll_layer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case apply_group_speed_with_flag_ADDRESS:
		*p_sprite_index = apply_group_speed_with_flag(*p_sprite_index, *p_object);
		return;
	case player_rider_spawn_or_charge_ADDRESS:
		player_rider_spawn_or_charge(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case player_reset_rider_on_timer_ADDRESS:
		player_reset_rider_on_timer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case handle_upward_movement_ADDRESS:
		handle_upward_movement(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case handle_downward_movement_ADDRESS:
		handle_downward_movement(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case player_rider_spawn_with_sound_ADDRESS:
		player_rider_spawn_with_sound(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case player_rider_charge_only_ADDRESS:
		player_rider_charge_only(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case player_incremental_group_spawn_ADDRESS:
		player_incremental_group_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case set_object_active_flag_ADDRESS:
		set_object_active_flag(*p_object);
		return;
	case horse_rider_scroll_and_direction_ADDRESS:
		horse_rider_scroll_and_direction(*p_object, p_animation_link, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_fetch_scroll_and_reset_rider_ADDRESS:
		player_fetch_scroll_and_reset_rider(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_player_rider_entry_ADDRESS:
		spawn_player_rider_entry(speed_byte, scroll_base, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case update_player_rider_scroll_ADDRESS:
		update_player_rider_scroll(speed_byte, scroll_base, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case run_object_countdown_handler_ADDRESS:
		run_object_countdown_handler(speed_byte, scroll_base, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case player_aim_at_player_and_spawn_ADDRESS:
		player_aim_at_player_and_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_launch_group_at_position_ADDRESS:
		player_launch_group_at_position(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_player_group_when_enemies_ready_ADDRESS:
		spawn_player_group_when_enemies_ready(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case horse_rider_enter_player_state_ADDRESS:
		horse_rider_enter_player_state(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case increment_object_counter_ADDRESS:
		increment_object_counter(*p_object);
		return;
	case advance_state_or_face_reference_slot_ADDRESS:
		advance_state_or_face_reference_slot(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_player_group_when_ready_ADDRESS:
		spawn_player_group_when_ready(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case handle_horse_rider_movement_ADDRESS:
		handle_horse_rider_movement(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case player_update_phase_timer_ADDRESS:
		player_update_phase_timer(*p_object, p_animation_link, p_object_slot);
		return;
	case skip_player_state_noop_ADDRESS:
		skip_player_state_noop();
		return;
	case delay_countdown_spawn_riders_and_advance_ADDRESS:
		delay_countdown_spawn_riders_and_advance(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case accelerate_player_then_spawn_horse_rider_ADDRESS:
		accelerate_player_then_spawn_horse_rider(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case tick_player_spawn_countdown_ADDRESS:
		tick_player_spawn_countdown(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case horse_rider_spawn_facing_left_ADDRESS:
		horse_rider_spawn_facing_left(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case horse_rider_load_group_ADDRESS:
		horse_rider_load_group(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case reset_object_state_if_stopped_ADDRESS:
		reset_object_state_if_stopped(*p_object);
		return;
	case horse_rider_face_direction_ADDRESS:
		horse_rider_face_direction(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_horse_rider_group_ADDRESS:
		spawn_horse_rider_group(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case advance_player_phase_ADDRESS:
		*p_animation_link = advance_player_phase(*p_object);
		return;
	case spawn_child_wave_on_timer_ADDRESS:
		spawn_child_wave_on_timer(*p_object, p_animation_link, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case horse_rider_charge_sound_on_state_ADDRESS:
		horse_rider_charge_sound_on_state(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case horse_rider_charge_sound_on_timer_ADDRESS:
		horse_rider_charge_sound_on_timer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case tick_horse_rider_spawn_timer_ADDRESS:
		tick_horse_rider_spawn_timer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case horse_rider_countdown_spawn_ADDRESS:
		horse_rider_countdown_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case horse_rider_spawn_next_wave_ADDRESS:
		horse_rider_spawn_next_wave(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_player_on_first_activation_ADDRESS:
		spawn_player_on_first_activation(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	}
}

/* Resets the horse rider's animations, toggles its combat flag, then aims toward the player and spawns a
   rider group. */
void horse_rider_aim_and_spawn_group(uint32_t horse_rider, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags_2, uint32_t *p_carry_state, uint32_t *p_object_slot)
{
	horse_rider_reset_animations(horse_rider);
	toggle_object_flag_bit(horse_rider);
	OBJECT(horse_rider)->terrain_flags &= 0x3FFFu;
	player_aim_and_spawn_rider_group(horse_rider, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_sprite_flags_2, p_carry_state, p_object_slot);
}

/* Resets the player's velocities and state, reads its screen position, then aims and spawns a rider
   group toward the player. */
void player_aim_and_spawn_rider_group(uint32_t player, uint32_t *p_facing, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_speed, uint32_t *p_object_slot)
{
	uint32_t delta_x_to_target = 0, delta_y_to_target = 0, ignored = 0;

	OBJECT(player)->colour_priority = 2u;
	OBJECT(player + 0x80u)->box_width = (OBJECT(player + 0x80u)->box_width & 0xFFu) | ((OBJECT(player)->draw_order & 0xFFu) << 8u);
	OBJECT(player)->draw_order = 4u;
	clear_object_velocities(player);
	OBJECT(player)->combat = 0u;
	OBJECT(player)->colour_override = 0u;
	read_object_offset_to_target(player, &delta_x_to_target, &delta_y_to_target, &ignored);
	player_aim_and_spawn_group(delta_x_to_target, delta_y_to_target, player, p_facing, p_animation_link, p_sprite_flags, p_sprite_attributes, p_speed, p_object_slot);
}

/* Computes the sprite angle quadrant from the x and y components, sets the player's direction vector at
   full speed, and spawns a group with the resulting facing. */
void player_aim_and_spawn_group(uint32_t x_component, uint32_t y_component, uint32_t player, uint32_t *p_facing, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_object_slot)
{
	uint16_t spawn_speed = 0;
	uint32_t ignored = 0, object = 0;

	x_component = (x_component & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
	compute_sprite_angle_quadrant(&ignored, &x_component, &y_component);
	spawn_speed = 0x200u;
	ground_distance_0_7 = 0x200u;
	*p_direction = (*p_direction & ~0xFFFFu) | (uint16_t)y_component;
	object = player;
	set_sprite_direction_vector(*p_direction, spawn_speed, object);
	player_spawn_group_set_facing(player, p_facing, p_animation_link, p_sprite_flags, p_direction, p_object_slot);
	*p_speed = (*p_speed & 0xFFFF0000u) | spawn_speed;
}

/* Spawns a player group facing right, then sets the player's facing direction based on its horizontal
   velocity. */
void player_spawn_group_set_facing(uint32_t player, uint32_t *p_facing, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_object_slot)
{
	uint32_t ignored_7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, sprite_index = 0;

	sprite_index = 0x26u;
	player_spawn_first_group(player, &sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot);
	rider_group_spawn_facing_right(player, &ignored_6, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot, &ignored_7);
	*p_facing = 0u;
	if (OBJECT(player)->x_speed < 0)
		*p_facing = 0x10u;
	OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | (*p_facing & 0xFFu);
	OBJECT(player)->counter++;
}

/* Reads the rider's target object: when its link byte is zero and bit 1 of the rider's target_angle is
   set it sets the link byte to 1, otherwise when bit 0 is set it clears the link byte. */
void toggle_object_flag_bit(uint32_t object)
{
	uint32_t object_2 = 0;

	object_2 = OBJECT(object + 0x80u)->target;
	if ((uint8_t)OBJECT(object_2)->link == 0u)
	{
		if ((OBJECT(object)->target_angle & 2u) != 0u)
			OBJECT(object_2)->link = (OBJECT(object_2)->link & 0xFFFFFF00u) | 0x1u;
		return;
	}
	if ((OBJECT(object)->target_angle & 1u) == 0u)
		return;
	OBJECT(object_2)->link &= 0xFFFFFF00u;
}

/* Spawns a player group and mounts the player on a horse when its screen position is within range,
   copying the horse's coordinates. */
void player_group_mount_horse(uint32_t player, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_screen_data, uint32_t *p_source_data_2)
{
	uint16_t screen_data = (uint16_t)*p_screen_data;
	uint32_t ignored_7 = 0;
	uint16_t y = 0;
	uint32_t horse_slot = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, screen_data_2 = 0, y_position = 0;
	uint32_t stack = 0;

	read_object_offset_to_target(player, &ignored, &y_position, &screen_data_2);
	if ((uint16_t)(y_position + 3u) >= 7u)
		return;
	stack = screen_data_2;
	*p_count = 0x153u;
	probe_x_8_15 = 0x153u;
	spawn_rider_group_plain(player, p_count, p_count_2, &ignored_2, p_sprite_index, &ignored, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
	rider_group_spawn_facing_right(player, &ignored_6, p_sprite_flags, p_sprite_index, &ignored, &ignored_3, &ignored_4, &ignored_5, p_source_data_2, &ignored_7);
	horse_slot = stack;
	check_group_slot_state(player, p_count, &ignored_7);
	*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | OBJECT(horse_slot)->x;
	OBJECT(player)->x = *p_sprite_index;
	OBJECT(player)->x_fraction = 0u;
	y = OBJECT(horse_slot)->y;
	ground_distance_0_7 = y;
	OBJECT(player)->y = y;
	OBJECT(player)->y_fraction = 0u;
	clear_object_velocities(player);
	OBJECT(horse_slot)->link = (OBJECT(horse_slot)->link & 0xFFFF00FFu) | 0x100u;
	OBJECT(player)->draw_order = 2u;
	OBJECT(player)->counter++;
	*p_screen_data = (*p_screen_data & 0xFFFF0000u) | y;
}

/* Returns the x and y distances from the object to its target object (the target's position minus its
   own) and the target object itself. */
void read_object_offset_to_target(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_screen_data)
{
	uint16_t x_position = 0, y_position = 0;

	*p_screen_data = OBJECT(object + 0x80u)->target;
	x_position = (uint16_t)(OBJECT(*p_screen_data)->x - OBJECT(object)->x);
	fetch_x_offset_0_7 = x_position;
	y_position = (uint16_t)(OBJECT(*p_screen_data)->y - OBJECT(object)->y);
	*p_x_position = (*p_x_position & 0xFFFF0000u) | x_position;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | y_position;
}

/* Sets up the player's entrance fight: spawns rider groups or follow-up waves depending on the
   sub-state, configures the player's timer and facing, and spawns rider variants. */
void player_enter_stage_fight(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_spawned_object)
{
	uint32_t ignored_7 = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, object = 0;

	object = OBJECT(player + 0x80u)->target;
	if (OBJECT(object)->state != 5u)
		return;
	OBJECT(player)->health &= 0xFF00u;
	if ((uint8_t)OBJECT(object)->link != 0u)
	{
		if (stage_number != 2u)
		{
			spawn_rider_group_phase_four(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_spawned_object);
			return;
		}
		*p_sprite_index = 0x27u;
		player_spawn_first_group(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_spawned_object);
		OBJECT(player)->delay_byte = 0x10u;
		OBJECT(player)->y_speed = -0x100;
		OBJECT(player)->counter = 3u;
		OBJECT(OBJECT(player + 0x80u)->target)->link = (OBJECT(OBJECT(player + 0x80u)->target)->link & 0xFFFF00FFu) | 0x100u;
		OBJECT(player)->draw_order = 4u;
		return;
	}
	count = 0xA5u;
	probe_x_8_15 = 0xA5u;
	spawn_rider_group_plain(player, &count, p_animation_link, &ignored_5, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_6);
	*p_sprite_index = 0x28u;
	player_spawn_followup_group(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_6, &ignored_7);
	OBJECT(player)->counter = 0xBu;
	if (stage_number == 2u)
	{
		OBJECT(player)->y -= 8u;
		OBJECT(OBJECT(player + 0x80u)->target)->link = (OBJECT(OBJECT(player + 0x80u)->target)->link & 0xFFFF00FFu) | 0x100u;
		OBJECT(player)->draw_order = 4u;
	}
	if ((OBJECT(player)->target_angle & 2u) != 0u)
	{
		OBJECT(OBJECT(player + 0x80u)->target)->link = (OBJECT(OBJECT(player + 0x80u)->target)->link & 0xFFFFFF00u) | 0x2u;
		spawn_player_rider_third(player, p_sprite_flags, p_sprite_attributes, p_spawned_object);
		return;
	}
	spawn_player_rider_variant(player, p_sprite_flags, p_sprite_attributes, p_spawned_object);
}

/* Spawns a player group facing right at sprite word 0x29, sets phase to 4, and spawns a rider (third
   variant if a flag is set). */
void spawn_rider_group_phase_four(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_spawned_object)
{
	uint32_t ignored_7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, sprite_index = 0;

	sprite_index = 0x29u;
	player_spawn_first_group(player, &sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	rider_group_spawn_facing_right(player, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7);
	OBJECT(player)->counter = 4u;
	if ((OBJECT(player)->target_angle & 1u) != 0u)
	{
		OBJECT(OBJECT(player + 0x80u)->target)->link = (OBJECT(OBJECT(player + 0x80u)->target)->link & 0xFFFFFF00u) | 0x2u;
		spawn_player_rider_third(player, p_sprite_flags, p_sprite_attributes, p_spawned_object);
		return;
	}
	spawn_player_rider(player, p_sprite_flags, p_sprite_attributes, p_spawned_object);
}

/* Counts down the player's delay byte; when it expires, stops its y_speed and spawns the phase-four
   rider group. */
void player_countdown_spawn_riders(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_spawned_object)
{
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(player)->delay_byte;
	OBJECT(player)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	OBJECT(player)->y_speed = 0;
	spawn_rider_group_phase_four(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_spawned_object);
}

/* Spawns a first group at sprite word 0x2A and a follow-up group at 0x2B, then advances the rider phase
   counter. */
void spawn_followup_group_phase_five(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_spawned_object)
{
	uint32_t ignored_7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if ((uint8_t)(OBJECT(player)->health >> 8u) != 0u)
		return;
	*p_sprite_index = 0x2Au;
	player_spawn_first_group(player, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	*p_sprite_index = 0x2Bu;
	player_spawn_followup_group(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_spawned_object, &ignored_7);
	OBJECT(player)->delay_byte = 0x2Cu;
	OBJECT(player)->counter++;
}

/* Counts down the delay byte: while running, loads the horse rider's sprites with a small vertical
   offset (one pixel more unless the next object's frame is 174); when it expires, spawns the first and
   facing-right groups and advances the counter (or sets it to 7 for kind 2 and above). */
void advance_rider_phase(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_source_data)
{
	uint32_t ignored_6 = 0;
	uint16_t rider_sprite_offset_y = 0, sprite_offset_y = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, object = 0, rider_sprite_offset_x = 0;
	uint32_t stack = 0, saved_rider_sprite_offset_x = 0;
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(player)->delay_byte;
	OBJECT(player)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
	{
		rider_sprite_offset_x = 0u;
		rider_sprite_offset_y = 0x10u;
		*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | OBJECT(player + 0x80u)->frame_number;
		if ((uint16_t)*p_sprite_index != 0xAEu)
			rider_sprite_offset_y = (uint8_t)(rider_sprite_offset_y + 1u);
		saved_rider_sprite_offset_x = rider_sprite_offset_x;
		stack = rider_sprite_offset_y;
		horse_rider_load_sprites(player, p_sprite_index, p_sprite_count, &ignored_4, &object, p_source_data);
		*p_animation_link = saved_rider_sprite_offset_x;
		sprite_offset_y = stack;
		OBJECT(object)->sprite_offset_x = *p_animation_link;
		OBJECT(object)->sprite_offset_y = sprite_offset_y;
		second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | sprite_offset_y;
		return;
	}
	*p_sprite_index = 0x2Cu;
	player_spawn_first_group(player, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data);
	rider_group_spawn_facing_right(player, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &ignored_6);
	if (OBJECT(player)->kind >= 2u)
	{
		OBJECT(player)->counter = 7u;
		return;
	}
	OBJECT(player)->counter++;
}

/* Spawns a player group facing right at sprite word 0x2D and sets the phase counter to 9. */
void spawn_rider_group_phase_nine(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint32_t ignored_6 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if ((uint8_t)(OBJECT(player)->health >> 8u) != 0u)
		return;
	*p_sprite_index = 0x2Du;
	player_spawn_first_group(player, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data);
	rider_group_spawn_facing_right(player, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &ignored_6);
	OBJECT(player)->counter = 9u;
}

/* Spawns a projectile or a horse depending on the shot state, incrementing the animation frame and
   setting the horse state on success. */
void player_spawn_projectile_or_horse(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_spawn_result)
{
	uint32_t no_free_slot = 0;

	if (OBJECT(player)->kind == 3u)
	{
		if (OBJECT(player + 0x80u)->frame_number == 0xB4u && (uint8_t)(OBJECT(player)->health >> 8u) == 1u)
		{
			spawn_player_projectile_slot(player, p_sprite_index, p_sprite_flags, p_spawn_result, &no_free_slot);
			if (no_free_slot == 0u)
				OBJECT(player)->counter++;
		}
	}
	else if ((uint8_t)(OBJECT(player)->health >> 8u) == 0u)
	{
		spawn_player_horse(player, p_sprite_index, p_sprite_flags, p_spawn_result, &no_free_slot);
		if (no_free_slot == 0u)
		{
			OBJECT(player)->counter++;
			OBJECT(player)->delay_byte = 0x2Cu;
		}
	}
}

/* For a kind 3 object, enters the horse rider once the high byte of its health is zero; otherwise counts
   down the delay byte and, when it expires, spawns the first and facing-right player groups and sets the
   counter to 9. */
void player_horse_rider_timer_tick(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_object_slot)
{
	uint32_t ignored_6 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t delay_byte = 0;

	if (OBJECT(horse_rider)->kind == 3u)
	{
		if ((uint8_t)(OBJECT(horse_rider)->health >> 8u) != 0u)
			return;
		player_horse_rider_enter(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_object_slot);
		return;
	}
	delay_byte = OBJECT(horse_rider)->delay_byte;
	OBJECT(horse_rider)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	*p_sprite_index = 0x2Du;
	player_spawn_first_group(horse_rider, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot);
	rider_group_spawn_facing_right(horse_rider, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot, &ignored_6);
	OBJECT(horse_rider)->counter = 9u;
}

/* Spawns a death explosion for the player when its phase reaches the final stage, incrementing the
   explosion counter. */
void player_spawn_death_explosion(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_explosion_slot)
{
	if (OBJECT(player + 0x80u)->frame_number != 0xB9u || (uint8_t)(OBJECT(player)->health >> 8u) != 1u)
		return;
	spawn_player_explosion(player, p_sprite_index, p_sprite_flags, p_explosion_slot);
	OBJECT(player)->counter++;
}

/* Calls the horse rider enter routine when the horse rider is not already active. */
void player_horse_rider_enter_check(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_object_slot)
{
	if ((uint8_t)(OBJECT(horse_rider)->health >> 8u) == 0u)
		player_horse_rider_enter(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_object_slot);
}

/* Sets the horse rider's state, marks its wave entry, and spawns it with scroll based on the wave's
   direction. */
void player_horse_rider_enter(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_object_slot)
{
	uint32_t object = 0;

	OBJECT(horse_rider)->counter = 0xCu;
	object = OBJECT(horse_rider + 0x80u)->target;
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFF00FFu) | 0x100u;
	*p_sprite_index = 2u;
	if ((uint8_t)OBJECT(object)->link != 2u)
	{
		horse_rider_enter_with_scroll(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_object_slot);
		return;
	}
	*p_sprite_index = 1u;
	horse_rider_enter_with_scroll(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_object_slot);
}

/* Advances the state, initialises a wave batch from the child script, marks the wave entry, and spawns
   the horse rider with scroll. */
void player_horse_rider_reinforce(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_object_slot)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, object = 0, table_address = 0;

	if (OBJECT(horse_rider)->frame_time != 0u)
		return;
	OBJECT(horse_rider)->counter++;
	table_address = child_script_0682ce_ADDRESS;
	initialise_wave_batch(horse_rider, table_address, &ignored, &ignored_2, p_sprite_attributes, p_count_3, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	object = OBJECT(horse_rider + 0x80u)->target;
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFF00FFu) | 0x200u;
	*p_sprite_index = 3u;
	if ((uint8_t)OBJECT(object)->link != 2u)
	{
		horse_rider_enter_with_scroll(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_object_slot);
		return;
	}
	*p_sprite_index = 1u;
	horse_rider_enter_with_scroll(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_object_slot);
}

/* Takes the horse rider off its mount, resets its animations, spawns its first and facing-right groups
   and launches it upward with a negative y_speed. */
void horse_rider_enter_with_scroll(uint32_t horse_rider, uint32_t *p_action_index, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags, uint32_t *p_carry_state, uint32_t *p_object_slot)
{
	uint32_t ignored_6 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, sprite_index = 0;

	horse_rider_leave_mount(horse_rider, p_action_index, p_sprite_index, p_sprite_attributes, p_sprite_flags, p_carry_state, &ignored, &ignored_2, p_object_slot);
	clear_or_flag_group_slot(horse_rider);
	horse_rider_reset_animations(horse_rider);
	sprite_index = 0x27u;
	player_spawn_first_group(horse_rider, &sprite_index, p_sprite_index, &ignored_3, p_sprite_flags, &ignored_4, &ignored_5, &ignored, &ignored_2, p_object_slot);
	rider_group_spawn_facing_right(horse_rider, p_action_index, p_sprite_attributes, p_sprite_flags, &ignored_4, &ignored_5, &ignored, &ignored_2, p_object_slot, &ignored_6);
	OBJECT(horse_rider)->draw_order = 4u;
	OBJECT(horse_rider)->y_speed = -0x200;
}

/* Fetches the scroll layer tile line for the player; on success resets the player's combat state,
   velocities and animation, then spawns its group with facing and sets the default direction. */
void spawn_rider_player(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_tile_offset, uint32_t *p_spawned_object)
{
	uint32_t tile_wrapped = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, scroll_offset = 0, y_position = 0;

	scroll_offset = 0u;
	fetch_x_offset_16_31 = 0u;
	y_position = 0xFFDFu;
	*p_sprite_index = 0u;
	fetch_scroll_line_full_scroll_layer(player, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_tile_offset, &scroll_offset, &y_position, &ignored, p_spawned_object, &tile_wrapped);
	if (tile_wrapped)
	{
		OBJECT(player)->y += y_position;
		clear_object_velocities(player);
		reset_object_combat_state(player);
		OBJECT(player)->animation = 0u;
		OBJECT(player)->ride_state = 0u;
		OBJECT(player)->status = 0u;
		OBJECT(player)->status &= 0x178u;
		OBJECT(player)->status |= 0x100u;
		OBJECT(player)->mode = 0u;
		OBJECT(player)->colour_override = 1u;
		set_sprite_priority_flags(player);
		OBJECT(player)->state = 3u;
		OBJECT(player)->counter = 0u;
		OBJECT(player)->draw_order = (uint8_t)(OBJECT(player + 0x80u)->box_width >> 8u);
		rider_spawn_with_facing(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored, p_spawned_object);
		set_object_default_direction(player);
	}
}

/* Sets the object's facing direction to right and its animation frame to the default start. */
void set_object_default_direction(uint32_t object)
{
	OBJECT(object)->angle = 0x40u;
	OBJECT(object + 0x80u)->animations = (OBJECT(object + 0x80u)->animations & 0xFFFFFFu) | 0x40000000u;
	OBJECT(object)->direction = 2u;
}

/* When y_speed is zero it spawns the flipped wave group; while the player rises (negative y_speed) it
   clamps the timer and, once its y reaches rest_y, spawns a mirrored group, snaps y to rest_y, resets
   the default direction and initializes the object position. */
void player_spawn_wave_by_timer(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_spawned_object)
{
	uint32_t ignored_5 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t rest_y = 0, current_y_position = 0;

	if ((uint16_t)OBJECT(player)->y_speed == 0u)
	{
		*p_sprite_index = 0x12E00CCu;
		probe_x_8_15 = 0x12E00CCu;
		spawn_player_group_with_flip(player, p_sprite_index, p_animation_link, p_sprite_attributes, p_spawned_object);
		spawn_player_group_with_position(player, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_spawned_object);
	}
	else if (OBJECT(player)->y_speed < 0)
	{
		clamp_object_timer(player);
		*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | OBJECT(player)->y;
		rest_y = OBJECT(player + 0x80u)->rest_y;
		current_y_position = *p_sprite_index;
		*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | (uint16_t)(current_y_position - rest_y);
		if (current_y_position <= rest_y)
		{
			*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | 0x513Eu;
			player_spawn_group_mirrored(player, p_sprite_index, p_animation_link, p_sprite_attributes, p_spawned_object);
			*p_sprite_index = 0x1120101u;
			probe_x_8_15 = 0x1120101u;
			rider_group_spawn_with_direction(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_spawned_object, &ignored_5);
			OBJECT(player)->y = OBJECT(player + 0x80u)->rest_y;
			set_object_default_direction(player);
			initialize_object_position(player);
		}
	}
}

/* Spawns a player group at a computed scroll offset, selecting the script table based on the object's
   facing direction, then initializes its position. */
void spawn_player_group_with_offset(uint32_t object, uint32_t *p_scroll_offset, uint32_t *p_player_index, uint32_t *p_count_2, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data_2, uint32_t *p_source_data)
{
	uint32_t ignored_7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, script_table_base = 0, script_table_index = 0;
	uint32_t stack = 0;

	script_table_index = (uint16_t)(OBJECT(object + 0x80u)->frame_number - 0xCDu);
	if (script_table_index >= 8u)
	{
		script_table_index = (uint16_t)(script_table_index - 0x51u);
		if (script_table_index >= 8u)
			script_table_index = (uint16_t)(script_table_index - 0x11u);
	}
	*p_player_index = (*p_player_index & ~0xFFFFu) | 0xCDu;
	if ((OBJECT(object)->target_angle & 2u) != 0u)
		*p_player_index = (*p_player_index & ~0xFFFFu) | 0x12Fu;
	script_table_index = (uint16_t)(script_table_index + *p_player_index);
	probe_x_8_15 = script_table_index;
	stack = *p_player_index;
	probe_y_0_15 = (uint8_t)(OBJECT(object)->health >> 8u);
	spawn_rider_first_members(object, &script_table_index, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data);
	*p_scroll_offset = 0x1120101u;
	probe_x_8_15 = 0x1120101u;
	rider_group_spawn_with_direction(object, p_scroll_offset, &ignored_6, p_count_2, p_sprite_attributes, &ignored_2, p_active_flag, &ignored_4, p_source_data_2, p_source_data, &ignored_7);
	*p_player_index = stack;
	*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | OBJECT(object + 0x80u)->frame_number;
	*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | (uint16_t)(*p_scroll_offset - *p_player_index);
	*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | (uint16_t)(*p_scroll_offset + 1u);
	*p_scroll_offset = *p_scroll_offset & ~0xFFF8u;
	*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | (uint16_t)(*p_scroll_offset << 2);
	script_table_base = horse_rider_left_loop_script_ADDRESS;
	if ((OBJECT(object)->target_angle & 2u) != 0u)
		script_table_base = steve_scripts_81_ADDRESS;
	OBJECT(object)->table = script_table_base + (uint16_t)*p_scroll_offset;
	initialize_object_position(object);
}

/* Looks up the object's rest_y from a table by its kind, sets x_speed to move toward it at 0x200, clears
   the other speeds and accelerations and advances the counter. */
void initialize_object_position(uint32_t object)
{
	uint16_t rest_y = 0, x_speed = 0;

	rest_y = mounted_player_rest_y_by_kind[OBJECT(object)->kind & 3u];
	OBJECT(object + 0x80u)->rest_y = rest_y;
	x_speed = 0x200u;
	if (rest_y < OBJECT(object)->x)
		x_speed = 0xFE00u;
	OBJECT(object)->x_speed = x_speed;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	OBJECT(object + 0x80u)->y = 0u;
	OBJECT(object + 0x80u)->box_width &= 0xFF00u;
	OBJECT(object)->counter++;
	OBJECT(object)->mode = 0u;
	OBJECT(object)->status &= 0xB3FDu;
	probe_y_0_15 = 0u;
}

/* Makes the player jump off the horse when bit 7 of horse_dismount_request is set; otherwise, when the
   player's x is within a couple of pixels of the next object's rest_y, stops its x_speed and advances
   the counter. */
void check_rider_dismount_or_advance(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	if ((int8_t)horse_dismount_request < 0)
	{
		player_dismount_horse(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_source_data);
		return;
	}
	*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | OBJECT(player)->x;
	*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | (uint16_t)(*p_sprite_index - OBJECT(player + 0x80u)->rest_y);
	*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | (uint16_t)(*p_sprite_index + 2u);
	if ((uint16_t)*p_sprite_index < 4u)
	{
		OBJECT(player)->x_speed = 0;
		OBJECT(player)->counter++;
	}
}

/* Makes the player jump off the horse when bit 7 of horse_dismount_request is set, otherwise does
   nothing. */
void dismount_rider_if_requested(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	if ((int8_t)horse_dismount_request < 0)
		player_dismount_horse(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_source_data);
}

/* The player jumps off the horse: the horse runs on (x_speed 0x600) and the player leaves it with an
   upward speed that gravity takes back, each with its script and its pose by the horse's frame. */
void player_dismount_horse(uint32_t player, uint32_t *p_state_word, uint32_t *p_direction_word, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint32_t ignored_7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, object = 0, object_2 = 0, spawn_group_id = 0;

	OBJECT(player + 0x180u)->frame_number = OBJECT(player + 0x80u)->frame_number;
	OBJECT(player)->extra_blocks = 1u;
	*p_state_word = (*p_state_word & ~0xFFFFu) | OBJECT(player + 0x80u)->frame_number;
	*p_state_word = (*p_state_word & ~0xFFFFu) | (uint16_t)(*p_state_word - 0xCDu);
	if ((uint16_t)*p_state_word >= 8u)
	{
		*p_state_word = (*p_state_word & ~0xFFFFu) | (uint16_t)(*p_state_word - 0x51u);
		if ((uint16_t)*p_state_word >= 8u)
			*p_state_word = (*p_state_word & ~0xFFFFu) | (uint16_t)(*p_state_word - 0x11u);
	}
	*p_state_word = (*p_state_word & ~0xFFFFu) | (uint16_t)(*p_state_word + 0x137u);
	probe_x_8_15 = *p_state_word;
	*p_direction_word = (*p_direction_word & ~0xFFu) | (uint8_t)(OBJECT(player)->health >> 8u);
	*p_direction_word = *p_direction_word & ~0xFF00u;
	probe_y_0_15 = *p_direction_word;
	spawn_rider_first_members(player, p_state_word, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data);
	rider_group_spawn_facing_right(player, &spawn_group_id, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &ignored_7);
	spawn_group_id = (spawn_group_id & ~0xFFFFu) | OBJECT(player + 0x80u)->frame_number;
	spawn_group_id = (spawn_group_id & ~0xFFFFu) | (uint16_t)(spawn_group_id - 0x137u);
	spawn_group_id = (spawn_group_id & ~0xFFFFu) | (uint16_t)(spawn_group_id + 1u);
	spawn_group_id = spawn_group_id & ~0xFFF8u;
	spawn_group_id = (spawn_group_id & ~0xFFFFu) | (uint16_t)(spawn_group_id << 2);
	OBJECT(player)->table = steve_scripts_82_ADDRESS + (uint16_t)spawn_group_id;
	OBJECT(player)->x_speed = 0x600;
	OBJECT(player + 0x80u)->y = 0u;
	OBJECT(player + 0x80u)->box_width &= 0xFF00u;
	OBJECT(player)->counter = 0x10u;
	OBJECT(player)->mode = 0u;
	OBJECT(player)->status &= 0xB3F5u;
	reset_object_combat_state(player);
	object = player + 0x100u;
	OBJECT(object)->extra_blocks = 3u;
	OBJECT(object)->status = OBJECT(player)->status;
	OBJECT(object)->counter = 0x11u;
	OBJECT(object)->flags = OBJECT(player)->flags;
	OBJECT(object)->contact_mask = OBJECT(player)->contact_mask;
	OBJECT(object)->draw_order = 0x20u;
	OBJECT(object)->sprite_zoom_y = OBJECT(player)->sprite_zoom_y;
	OBJECT(object)->sprite_zoom_x = OBJECT(player)->sprite_zoom_x;
	OBJECT(object)->colour_priority = OBJECT(player)->colour_priority;
	OBJECT(object)->animations = OBJECT(player)->animations;
	OBJECT(object + 0x80u)->group_table = OBJECT(player + 0x80u)->group_table;
	OBJECT(object)->kind = OBJECT(player)->kind;
	OBJECT(object)->start_ride_state = OBJECT(player)->start_ride_state;
	OBJECT(player)->ride_state = 0u;
	apply_position_offset_table(spawn_group_id, *p_direction_word, player, object);
	OBJECT(object)->x_speed = 0x180;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_speed = 0x400;
	OBJECT(object)->y_acceleration = -0x40;
	OBJECT(object + 0x80u)->tile_position = 0xFFDFu;
	OBJECT(object + 0x80u)->scroll_offset = 8u;
	object_2 = object;
	*p_state_word = 0x14u;
	probe_x_8_15 = 0x14u;
	spawn_rider_group_plain(object_2, p_state_word, &ignored_6, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data);
	select_rider_group_facing_direction(object_2, p_state_word, p_direction_word, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data);
	OBJECT(object_2)->health &= 0xFF00u;
	set_object_default_direction(object_2);
}

/* Once the object's x reaches 0x1DC, stops its x_speed, spawns a plain group and a facing-right group
   and clears the explosion object. */
void spawn_player_group_facing_right(uint32_t object, uint32_t *p_sprite_index, uint32_t *p_count_2, uint32_t *p_count_3, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint32_t ignored_6 = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if (X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_RIGHT(0x4C)))
		return;
	OBJECT(object)->x_speed = 0;
	count = 0x153u;
	probe_x_8_15 = 0x153u;
	spawn_rider_group_plain(object, &count, p_count_2, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data);
	rider_group_spawn_facing_right(object, p_sprite_index, p_count_3, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &ignored_6);
	clear_player_shot_type_a(object);
}

/* Applies the group's speed offset; while the rider rises (negative y_speed) it clamps the timer and
   checks the scroll layer line, and when that line is found adjusts y, spawns the rider facing right,
   clears its velocities and advances the counter. */
void update_horse_rider_group(uint32_t horse_rider, uint32_t *p_state_word, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_tile_offset, uint32_t *p_source_data)
{
	uint32_t tile_wrapped = 0;
	uint32_t ignored = 0, ignored_2 = 0, scroll_offset = 0, y_position = 0;

	update_group_speed(horse_rider);
	if (OBJECT(horse_rider)->y_speed >= 0)
		return;
	clamp_object_timer(horse_rider);
	scroll_offset = 0u;
	y_position = OBJECT(horse_rider + 0x80u)->tile_position;
	*p_state_word &= ~0xFFu;
	fetch_scroll_line_full_scroll_layer(horse_rider, p_state_word, p_sprite_flags, p_sprite_attributes, p_tile_offset, &scroll_offset, &y_position, &ignored, p_source_data, &tile_wrapped);
	if (tile_wrapped == 0u)
	{
		return;
	}
	OBJECT(horse_rider)->y += y_position;
	horse_rider_spawn_facing_right(horse_rider, p_state_word, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored, p_source_data);
	OBJECT(horse_rider)->ride_state = 0u;
	OBJECT(horse_rider)->delay_byte = 2u;
	OBJECT(horse_rider)->counter++;
	clear_object_velocities(horse_rider);
	OBJECT(horse_rider + 0x80u)->y = 0u;
	OBJECT(horse_rider + 0x80u)->box_width &= 0xFF00u;
	OBJECT(horse_rider + 0x80u)->terrain_flags = OBJECT(horse_rider)->terrain_flags;
	OBJECT(horse_rider)->status |= 0x2000u;
}

/* Updates the group speed, decrements the player's countdown timer, and when it reaches one spawns the
   next player group with facing and advances the sub-state. */
void player_update_and_spawn_next(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_spawned_object)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t delay_byte = 0;

	update_group_speed(player);
	delay_byte = OBJECT(player)->delay_byte;
	OBJECT(player)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	rider_spawn_with_facing(player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_spawned_object);
	OBJECT(player)->counter++;
	OBJECT(player)->mode = 0u;
	OBJECT(player)->status &= 0x93FDu;
	OBJECT(player)->status |= 0x100u;
}

/* Updates the group speed and when the parent's timer is zero, moves the player pointer back one object
   slot, resets its state and flags, and spawns a new player group with facing. */
void player_respawn_from_parent(uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_player, uint32_t *p_spawned_object)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	update_group_speed(*p_player);
	if ((uint16_t)OBJECT(*p_player - 0x100u)->x_speed != 0u)
		return;
	*p_player -= 0x100u;
	OBJECT(*p_player)->flags |= 0x81u;
	OBJECT(*p_player)->status &= ~0x68Bu;
	OBJECT(*p_player)->terrain_flags &= 0x3FFFu;
	OBJECT(*p_player)->draw_order = 0x20u;
	OBJECT(*p_player)->extra_blocks = 5u;
	OBJECT(*p_player)->box_offset_x = 0;
	OBJECT(*p_player)->box_offset_y = 0;
	OBJECT(*p_player)->x_fixed = OBJECT(*p_player + 0x100u)->x_fixed;
	OBJECT(*p_player)->y_fixed = OBJECT(*p_player + 0x100u)->y_fixed;
	rider_spawn_with_facing(*p_player, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_spawned_object);
	OBJECT(*p_player)->counter = 0x2Du;
}

/* Sets the player's position and facing, then spawns its first and follow-up sprite groups and advances
   its state counter. */
void spawn_player_group_positioned(uint16_t direction_word, uint32_t player, uint32_t *p_next_state, uint32_t *p_direction_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_object_slot)
{
	uint32_t ignored_7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	direction_word = (direction_word & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
	OBJECT(player + 0x80u)->goal_position = direction_word;
	*p_next_state = (*p_next_state & ~0xFFFFu) | 0x200u;
	*p_direction_flags = 0u;
	if ((int16_t)OBJECT(player)->x >= 0)
	{
		direction_word = (direction_word & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
		if (direction_word < OBJECT(player)->x)
		{
			*p_next_state = (*p_next_state & ~0xFFFFu) | (uint16_t)(0u - *p_next_state);
			*p_direction_flags = 0x10u;
		}
	}
	OBJECT(player)->x_speed = *p_next_state;
	OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | (*p_direction_flags & 0xFFu);
	*p_next_state = (*p_next_state & ~0xFFFFu) | 0xAu;
	player_spawn_first_group(player, p_next_state, p_direction_flags, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	*p_next_state = (*p_next_state & ~0xFFFFu) | 9u;
	if (OBJECT(player)->kind == 3u && stage_number == 4u && (uint8_t)(OBJECT(player + 0x80u)->animations >> 16u) != 0u)
		*p_next_state = (*p_next_state & ~0xFFFFu) | 0x77u;
	player_spawn_followup_group(player, p_next_state, p_direction_flags, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot, &ignored_7);
	OBJECT(player)->counter = 0x14u;
}

/* Checks the horse rider's vertical range and, when close enough, triggers a combat entrance with
   facing. */
void check_rider_vertical_entry(uint32_t horse_rider, uint32_t *p_vertical_result, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags, uint32_t *p_object_slot)
{
	uint32_t near_goal = 0;

	check_vertical_range(horse_rider, p_vertical_result, &near_goal);
	if (near_goal)
		player_rider_enter_with_combat(horse_rider, p_vertical_result, p_sprite_index, p_sprite_attributes, p_sprite_flags, p_object_slot);
}

/* Sets the object's x and y from a position table indexed by its kind, using a different table in stage
   6. */
void set_object_scroll_base(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_position_table)
{
	uint16_t x_position = 0, y_position = 0;

	*p_position_table = player_entrance_positions_ADDRESS;
	if (stage_number == 6u)
		*p_position_table = player_entrance_positions_last_stage_ADDRESS;
	*p_position_table += OBJECT(object)->kind << 3;
	x_position = DATA16(*p_position_table);
	OBJECT(object)->x = x_position;
	*p_position_table += 2u;
	y_position = DATA16(*p_position_table);
	OBJECT(object)->y = y_position;
	*p_position_table += 2u;
	*p_x_position = (*p_x_position & 0xFFFF0000u) | x_position;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | y_position;
}

/* Fetches a scroll line for the background layer using the object's direction flag to determine scroll
   direction, returning a carry result. */
void fetch_scroll_line_with_direction(uint32_t object, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_pattern_table, uint32_t *p_no_scroll_line)
{
	uint32_t ignored = 0, scroll_flags = 0, scroll_step = 0, tile_position = 0;

	scroll_step = 8u;
	fetch_x_offset_16_31 = 8u;
	if ((OBJECT(object)->health & 0x10u) != 0u)
		scroll_step = (uint16_t)(0u - scroll_step);
	tile_position = OBJECT(object + 0x80u)->tile_position;
	scroll_flags = 0u;
	fetch_scroll_line_full_scroll_layer(object, &scroll_flags, p_tile_index, p_tile_offset, p_scroll_offset, &scroll_step, &tile_position, &ignored, p_tile_pattern_table, p_no_scroll_line);
	if (*p_no_scroll_line)
	{
		if ((uint8_t)*p_tile_index == 3u)
			*p_no_scroll_line = 0u;
		else
			*p_no_scroll_line = 1u;
	}
}

/* Applies the group's per-frame speed offset to the group position using a zero base offset. */
void update_group_speed(uint32_t group)
{
	apply_scroll_movement_to_object(0u, group);
}

/* When the rider's y is non-negative and has reached the next object's goal_position, snaps y to it and
   triggers the combat entrance. */
void check_rider_horizontal_entry(uint32_t horse_rider, uint32_t *p_x_position, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags, uint32_t *p_object_slot)
{
	uint16_t y = 0;

	y = OBJECT(horse_rider)->y;
	*p_x_position = (*p_x_position & ~0xFFFFu) | y;
	if ((int16_t)y >= 0 && OBJECT(horse_rider + 0x80u)->goal_position <= (uint16_t)*p_x_position)
	{
		OBJECT(horse_rider)->y = OBJECT(horse_rider + 0x80u)->goal_position;
		player_rider_enter_with_combat(horse_rider, p_x_position, p_sprite_index, p_sprite_attributes, p_sprite_flags, p_object_slot);
	}
}

/* Resets the horse rider's animations and velocities, optionally resets its combat state, spawns it with
   facing, and starts a camera move when entering in combat mode. */
void player_rider_enter_with_combat(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data_2)
{
	uint32_t axis_config = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	horse_rider_reset_animations(player);
	clear_object_velocities(player);
	OBJECT(player)->status &= ~0x80u;
	if (boss_active != 0u)
		reset_object_combat_state(player);
	rider_spawn_with_facing(player, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_count_3, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
	set_object_facing_direction(player);
	if (boss_active == 0u)
	{
		OBJECT(player)->colour_override = 1u;
		set_sprite_priority_flags(player);
		player_init_and_spawn(player, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_count_3, p_source_data_2);
		return;
	}
	OBJECT(player)->delay_byte = 1u;
	if (OBJECT(player)->counter != 0x2Cu && stage_number == 1u && (uint16_t)(layer_b_progress >> 16u) < 0x1480u)
	{
		OBJECT(player)->delay_byte = 0x30u;
		axis_config = layer_b_scroll_flags_ADDRESS;
		layer_b_scroll_flags &= ~2u;
		start_camera_axis_move(axis_config);
		horse_rider_reset_animations(player);
	}
	OBJECT(player)->counter = 0x16u;
}

/* Unused: Sets the object's state byte to combat mode and calls player_rider_enter_with_combat to spawn
   the boss rider. */
void boss_rider_set_combat_state_and_enter(uint32_t spawn_param, uint32_t boss)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	OBJECT(boss)->counter = 0x2Cu;
	player_rider_enter_with_combat(boss, &ignored, &ignored_2, &ignored_3, &spawn_param, &ignored_4);
}

/* Reads the object's facing flag and sets its animation direction and frame offset accordingly. */
void set_object_facing_direction(uint32_t object)
{
	uint8_t animation_direction = 0, facing_flags = 0;

	facing_flags = (uint8_t)OBJECT(object)->health & 0x10u;
	OBJECT(object)->direction = (facing_flags >> 2) + 2u;
	animation_direction = (uint8_t)((facing_flags << 3) + 0x40u);
	OBJECT(object)->angle = animation_direction;
	OBJECT(object + 0x80u)->animations = (OBJECT(object + 0x80u)->animations & 0xFFFFFFu) | ((animation_direction & 0xFFu) << 24u);
}

/* Decrements the player group spawn counter and when it reaches zero spawns the next player group from
   the direction table and advances the state counter. */
void decrement_group_spawn_counter(uint32_t player, uint32_t *p_state_word, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(player)->delay_byte;
	OBJECT(player)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	spawn_mounted_player_group_facing(player, p_state_word, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, p_source_data);
	OBJECT(player)->counter += 2u;
}

/* Reads a direction and spawn data from a global table indexed by the object's facing direction, then
   spawns the player group with those parameters. */
void spawn_mounted_player_group_facing(uint32_t object, uint32_t *p_sprite_index, uint32_t *p_count_2, uint32_t *p_count_3, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data_2, uint32_t *p_source_data)
{
	uint32_t ignored_7 = 0;
	uint8_t facing_byte = 0;
	uint16_t direction_index_offset = 0;
	uint32_t direction_entry_pointer = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, spawn_data = 0;
	uint32_t stack = 0;

	direction_entry_pointer = read_stage_direction_table();
	direction_index_offset = (OBJECT(object)->kind & 3u) << 3;
	direction_entry_pointer += direction_index_offset;
	facing_byte = mem_read8(direction_entry_pointer);
	direction_entry_pointer++;
	OBJECT(object)->health = (OBJECT(object)->health & 0xFF00u) | (mem_read8(direction_entry_pointer + 1u + direction_index_offset) & 0xFFu);
	OBJECT(object)->angle = facing_byte;
	OBJECT(object + 0x80u)->animations = (OBJECT(object + 0x80u)->animations & 0xFFFFFFu) | ((facing_byte & 0xFFu) << 24u);
	OBJECT(object)->direction = facing_byte >> 5;
	OBJECT(object)->health = (OBJECT(object)->health & 0xFF00u) | (mem_read8(direction_entry_pointer) & 0xFFu);
	direction_entry_pointer++;
	spawn_data = mem_read16(direction_entry_pointer);
	probe_x_8_15 = spawn_data;
	stack = direction_entry_pointer + 2u;
	spawn_rider_group_plain(object, &spawn_data, &ignored, &ignored_2, p_sprite_attributes, &ignored_3, &ignored_4, &ignored_5, &ignored_6, p_source_data);
	*p_sprite_index = mem_read32(stack);
	probe_x_8_15 = *p_sprite_index;
	rider_group_spawn_with_direction(object, p_sprite_index, p_count_2, p_count_3, p_sprite_attributes, &ignored_3, p_active_flag, &ignored_5, p_source_data_2, p_source_data, &ignored_7);
}

/* Does nothing: an empty handler for a rider state in the jump table. */
void rider_state_empty_handler(void)
{
}

/* Unused: Reads a spawn count from a global table based on the object's facing direction and spawns a
   boss group with zeroed member count. */
void boss_spawn_group_count_by_facing_direction(uint32_t sprite_attributes, uint32_t object)
{
	uint32_t direction_entry_pointer = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, spawn_count = 0;

	direction_entry_pointer = read_stage_direction_table();
	spawn_count = mem_read16(direction_entry_pointer + 2u + ((OBJECT(object)->kind & 3u) << 2));
	probe_x_8_15 = spawn_count;
	spawn_rider_group_plain(object, &spawn_count, &ignored, &ignored_2, &sprite_attributes, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7);
}

/* Returns the pointer to the current stage's rider direction and spawn table. */
uint32_t read_stage_direction_table(void)
{
	uint32_t direction_table_pointer = 0;

	direction_table_pointer = stage_direction_table_pointers[stage_number];
	return direction_table_pointer;
}

/* Spawns the player rider with player_rider_simple_spawn only when the player spawn flag is not yet set. */
void spawn_player_rider_if_needed(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	if (boss_active == 0u)
		player_rider_simple_spawn(player, p_spawn_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_source_data);
}

/* Resets the horse rider's animations, marks it active, and spawns its sprite group. */
void player_rider_simple_spawn(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data)
{
	OBJECT(player)->colour_override = 1u;
	horse_rider_reset_animations(player);
	player_init_and_spawn(player, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_count_3, p_source_data);
}

/* Resets the player's facing, sprite and state fields, sets its facing direction, then spawns its sprite
   group. */
void player_init_and_spawn(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	OBJECT(player)->state = 3u;
	OBJECT(player)->colour_override = 1u;
	OBJECT(player)->counter = 0u;
	OBJECT(player)->status &= 0x178u;
	OBJECT(player)->status |= 0x100u;
	OBJECT(player)->mode = 0u;
	set_object_facing_direction(player);
	rider_spawn_with_facing(player, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_count_3, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
	OBJECT(player + 0x80u)->scroll_offset = 8u;
}

/* Reads the player's scroll-base position, computes the aim vector toward the scroll target, and spawns
   a group aimed at it. */
void player_rider_aim_at_scroll_position(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_object_slot)
{
	uint16_t aim_delta_x = 0, aim_delta_y = 0;
	uint32_t player_scroll_base_y = 0, position_table = 0;

	if (camera_stopped != 0u)
	{
		horse_dismount_request = 0u;
		OBJECT(player)->flags |= 0x81u;
		OBJECT(player)->status &= ~0x60Bu;
		OBJECT(player)->counter = 0x14u;
		OBJECT(player)->draw_order = 0x20u;
		OBJECT(player)->extra_blocks = 5u;
		OBJECT(player)->box_offset_x = 0;
		OBJECT(player)->box_offset_y = 0;
		set_object_scroll_base(player, p_x_position, &player_scroll_base_y, &position_table);
		aim_delta_x = (uint16_t)POSITION_OFFSET_PAIR(position_table)->x_offset;
		aim_delta_y = (uint16_t)POSITION_OFFSET_PAIR(position_table)->y_offset;
		OBJECT(player + 0x80u)->goal_position = aim_delta_y;
		*p_x_position = (*p_x_position & ~0xFFFFu) | (uint16_t)(*p_x_position + 0x10u);
		aim_delta_x = (uint16_t)(aim_delta_x + 0x10u - *p_x_position);
		fetch_x_offset_0_7 = aim_delta_x;
		aim_delta_y = (uint16_t)(aim_delta_y + 0x10u - (player_scroll_base_y + 0x10u));
		player_aim_and_spawn_group(aim_delta_x, aim_delta_y, player, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_x_position, p_y_position, p_object_slot);
	}
}

/* Clears the player's byte at offset 0x2C, spawns its sprite group, then increments the byte at offset
   0x35. */
void player_respawn_clear_flag(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	OBJECT(player)->ride_state = 0u;
	rider_spawn_with_facing(player, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_count_3, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
	OBJECT(player)->counter++;
}

/* An empty function body that performs no operation. */
void skip_rider_state_noop(void)
{
}

/* Reads the global rider source address and spawns the player's sprite group with facing based on that
   source. */
void player_spawn_with_rider_source(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data)
{
	uint32_t rider_source = 0;

	rider_source = featured_object;
	spawn_player_group_facing(player, rider_source, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_count_3, p_source_data);
}

/* Compares the rider source position against the player to determine facing, then spawns the player's
   first and follow-up sprite groups. */
void spawn_player_group_facing(uint32_t player, uint32_t rider_source, uint32_t *p_next_state, uint32_t *p_direction_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_object_slot)
{
	uint32_t ignored_7 = 0;
	uint16_t x = 0, x_speed = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, sprite_index = 0;

	x_speed = 0x180u;
	*p_direction_flags &= ~0xFFu;
	x = OBJECT(rider_source)->x;
	second_probe_x_0_15 = x;
	if (x < OBJECT(player)->x)
	{
		x_speed = (uint16_t)(0u - x_speed);
		*p_direction_flags |= 0x10u;
	}
	OBJECT(player)->x_speed = x_speed;
	OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | (*p_direction_flags & 0xFFu);
	sprite_index = 0x61u;
	player_spawn_first_group(player, &sprite_index, p_direction_flags, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	*p_next_state = 0x24u;
	player_spawn_followup_group(player, p_next_state, p_direction_flags, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot, &ignored_7);
	OBJECT(player)->counter++;
}

/* Spawns a player group facing right when the object is within five pixels of a target position,
   adjusting the object's position and resetting its state. */
void spawn_player_group_on_approach(uint32_t object, uint32_t *p_scroll_offset, uint32_t *p_count_2, uint32_t *p_count_3, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint32_t ignored_6 = 0;
	uint32_t count = 0, featured_object_pointer = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	featured_object_pointer = featured_object;
	*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | OBJECT(featured_object_pointer)->x;
	*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | (uint16_t)(*p_scroll_offset - OBJECT(object)->x);
	*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | (uint16_t)(*p_scroll_offset - 4u);
	if ((uint16_t)*p_scroll_offset < 5u)
	{
		OBJECT(object)->x = OBJECT(featured_object_pointer)->x - 8u;
		OBJECT(object)->y -= 0x10u;
		OBJECT(object)->delay_byte = 0x10u;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->health &= 0xFF00u;
		count = 0x21u;
		probe_x_8_15 = 0x21u;
		spawn_rider_group_plain(object, &count, p_count_2, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data);
		rider_group_spawn_facing_right(object, p_scroll_offset, p_count_3, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &ignored_6);
		OBJECT(object)->counter++;
	}
}

/* Decrements the player countdown and when it reaches one, spawns a plain group and the follow-up group,
   plays a sound, and advances the state. */
void spawn_player_group_on_countdown(uint32_t player, uint32_t *p_next_state, uint32_t *p_direction_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sound_data)
{
	uint32_t ignored_7 = 0;
	uint8_t sound_byte = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(player)->delay_byte;
	OBJECT(player)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	count = 0x154u;
	probe_x_8_15 = 0x154u;
	spawn_rider_group_plain(player, &count, p_direction_flags, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	*p_next_state = 0x59u;
	player_spawn_followup_group(player, p_next_state, p_direction_flags, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_sound_data, &ignored_7);
	sound_byte = 0x43u;
	*p_sound_data = queue_or_play_sound(sound_byte, *p_sound_data);
	OBJECT(player)->delay_byte = 0x4Eu;
	OBJECT(player)->counter++;
}

/* Decrements the horse rider's countdown at offset 0x34 and when it reaches one loads its sprites,
   spawns a player group facing left, and sets the spawn state byte at offset 0x35. */
void horse_rider_countdown_and_spawn(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_spawn_flags, uint32_t *p_spawn_data_1, uint32_t *p_spawn_data_2, uint32_t *p_sprite_index, uint32_t *p_source_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(horse_rider)->delay_byte;
	OBJECT(horse_rider)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	horse_rider_load_sprites(horse_rider, p_sprite_flags, p_sprite_index, &ignored, &ignored_2, p_source_data);
	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x155u;
	probe_x_8_15 = *p_sprite_flags;
	rider_group_spawn_facing_left(horse_rider, p_sprite_flags, p_spawn_flags, p_spawn_data_1, p_spawn_data_2, &ignored_3, &ignored_4, &ignored, &ignored_2, p_source_data);
	OBJECT(featured_object)->link = (OBJECT(featured_object)->link & 0xFFFF00FFu) | 0x100u;
	OBJECT(horse_rider)->counter++;
}

/* If the rider source is in state five, loads the horse rider sprites, spawns the follow-up group, plays
   a sound, and advances the state. */
void spawn_player_rider_group(uint32_t player, uint32_t *p_next_state, uint32_t *p_direction_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_object_slot)
{
	uint32_t ignored_7 = 0;
	uint8_t sound_byte = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (OBJECT(featured_object)->state != 5u)
		return;
	horse_rider_load_sprites(player, &ignored, p_sprite_count, &ignored_2, &ignored_3, &ignored_4);
	*p_next_state = 0x59u;
	player_spawn_followup_group(player, p_next_state, p_direction_flags, p_sprite_flags, p_sprite_attributes, &ignored_5, &ignored_6, &ignored_2, &ignored_3, p_object_slot, &ignored_7);
	OBJECT(player + 0x80u)->ride_state = 2u;
	OBJECT(player)->delay_byte = 0x42u;
	sound_byte = 0x44u;
	*p_object_slot = queue_or_play_sound(sound_byte, *p_object_slot);
	OBJECT(player)->counter++;
}

/* Counts down a timer on the player; when it expires, either spawns the player group and resets the
   timer or plays a sound, loads horse rider sprites, and spawns a follow-up group. */
void player_rider_transition_timer(uint32_t player, uint32_t *p_next_state, uint32_t *p_direction_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_source_data)
{
	uint32_t ignored_7 = 0;
	uint8_t sound_byte = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint8_t delay_byte = 0, spawn_delay_countdown = 0;

	delay_byte = OBJECT(player)->delay_byte;
	OBJECT(player)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	spawn_delay_countdown = OBJECT(player + 0x80u)->ride_state;
	OBJECT(player + 0x80u)->ride_state = spawn_delay_countdown - 1u;
	if (spawn_delay_countdown == 1u)
	{
		OBJECT(featured_object)->link = (OBJECT(featured_object)->link & 0xFFFF00FFu) | 0x100u;
		rider_spawn_with_facing(player, p_next_state, p_direction_flags, p_sprite_flags, p_sprite_attributes, &ignored_5, &ignored_6, &ignored_2, &ignored_3, p_source_data);
		OBJECT(player)->y += 0x10u;
		OBJECT(player)->delay_byte = 0x10u;
		OBJECT(player)->counter++;
		return;
	}
	OBJECT(player)->delay_byte = 0x54u;
	sound_byte = 0x45u;
	queue_or_play_sound(sound_byte, *p_source_data);
	horse_rider_load_sprites(player, &ignored, p_sprite_count, &ignored_2, &ignored_3, &ignored_4);
	*p_next_state = 0x59u;
	player_spawn_followup_group(player, p_next_state, p_direction_flags, p_sprite_flags, p_sprite_attributes, &ignored_5, &ignored_6, &ignored_2, &ignored_3, p_source_data, &ignored_7);
}

/* Decrements the object's byte at offset 0x34, and when it reaches one sets a global flag and the
   object's byte at offset 0x35 to 0x1B. */
void decrement_object_counter(uint32_t object)
{
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(object)->delay_byte;
	OBJECT(object)->delay_byte = delay_byte - 1u;
	if (delay_byte == 1u)
	{
		OBJECT(featured_object)->link = (OBJECT(featured_object)->link & 0xFFFF00FFu) | 0x100u;
		OBJECT(object)->counter = 0x1Bu;
	}
}

/* Checks whether the player has moved past a position threshold; if so, stores the value and sets a
   state, otherwise spawns the player's sprite group with facing. */
void player_position_check_spawn(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data)
{
	uint32_t within_threshold = 0;
	uint32_t table_pointer = 0;

	check_object_position_threshold(player, &table_pointer, &within_threshold);
	if (within_threshold)
	{
		OBJECT(player + 0x80u)->target = table_pointer;
		OBJECT(player)->counter = 0x25u;
		return;
	}
	spawn_player_group_facing(player, table_pointer, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_count_3, p_source_data);
}

/* Checks the group's position against a threshold and, when within range, updates the position and sets
   the state. */
void check_group_position_threshold(uint32_t group)
{
	uint32_t within_threshold = 0;
	uint32_t table_pointer = 0;

	check_object_position_threshold(group, &table_pointer, &within_threshold);
	if (within_threshold)
	{
		OBJECT(group + 0x80u)->target = table_pointer;
		OBJECT(group)->counter = 0x25u;
	}
}

/* Reads the object's word at offset 0x50, compares it against the global table entry at the same offset,
   and sets the carry flag when the difference is within the threshold range. */
void check_object_position_threshold(uint32_t object, uint32_t *p_table_pointer, uint32_t *p_within_threshold)
{
	*p_table_pointer = shared_object;
	*p_within_threshold = (uint16_t)(mem_read16(*p_table_pointer + 0x50u) - OBJECT(object)->x + 0x20u) < 0x40u;
}

/* Increments the object's byte at offset 0x35 when the referenced sub-object's byte at offset 0x31
   equals one. */
void advance_player_rider_timer(uint32_t object)
{
	if (OBJECT(OBJECT(object + 0x80u)->target)->state == 1u)
		OBJECT(object)->counter++;
}

/* Calls player_stage_enter_left, gives the player an upward y_acceleration and sets the counter to 0x2B. */
void enter_player_rider_attack_state(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint32_t ignored_5 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	player_stage_enter_left(player, p_spawn_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data, &ignored_5);
	OBJECT(player)->y_acceleration = -0x40;
	OBJECT(player)->counter = 0x2Bu;
}

/* Runs the horse rider countdown check and sets a default y position when the player state counter is
   not yet at the expected value. */
void update_player_rider_countdown(uint32_t player, uint32_t *p_next_state, uint32_t *p_y_position, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_sound_data)
{
	uint32_t ignored = 0, ignored_2 = 0;

	horse_rider_countdown_check(player, p_next_state, p_y_position, p_sprite_data, p_sprite_flags, &ignored, &ignored_2, p_sound_data);
	if (OBJECT(player)->counter != 0x2Au)
		OBJECT(player)->y_acceleration = -0x40;
}

/* Runs the common horse rider update and timer, then resets the state to the spawn value when it reaches
   three. */
void horse_rider_step(uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_horse_rider, uint32_t *p_object_slot)
{
	uint32_t ignored_5 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	probe_x_8_15 = *p_sprite_index;
	update_player_scroll_layer(p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, &ignored, &ignored_2, p_horse_rider, &ignored_3, &ignored_4, p_object_slot, &ignored_5);
	step_horse_rider_timer(*p_horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_4, p_object_slot);
	if (OBJECT(*p_horse_rider)->counter == 3u)
		OBJECT(*p_horse_rider)->counter = 0x2Cu;
}

/* Counts down the delay byte; when it expires, spawns the player's sprite group with facing, sets the
   counter to 0x1C and clears its mode and some status bits. */
void player_countdown_spawn_reset(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(player)->delay_byte;
	OBJECT(player)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	rider_spawn_with_facing(player, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_count_3, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
	OBJECT(player)->counter = 0x1Cu;
	OBJECT(player)->mode = 0u;
	OBJECT(player)->status &= 0x93FDu;
}

/* Initializes the player rider's sprite scroll, spawns its sprite groups, computes the facing and
   vertical offset for its entrance, and sets its animation state. */
void player_rider_prepare_group(uint32_t source_data, uint32_t tile_data_table, uint32_t *p_direction_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_source_data_2, uint32_t *p_player_rider, uint32_t *p_object_slot)
{
	uint32_t tile_wrapped = 0;
	uint32_t goal_position_from_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, scroll_flags = 0, scroll_offset = 0, scroll_y_delta = 0;

	OBJECT(*p_player_rider)->terrain_flags &= 0x3FFFu;
	run_horse_rider_action_step(tile_data_table, p_direction_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_source_data_2, &source_data, p_player_rider, p_object_slot);
	OBJECT(*p_player_rider)->health &= 0xFF00u;
	OBJECT(*p_player_rider)->direction = 2u;
	OBJECT(*p_player_rider)->angle = 0x40u;
	OBJECT(*p_player_rider + 0x80u)->animations = (OBJECT(*p_player_rider + 0x80u)->animations & 0xFFFFFFu) | 0x40000000u;
	if ((OBJECT(*p_player_rider)->move_flags & 0x80u) == 0u)
	{
		advance_sprite_scroll(*p_player_rider);
		*p_direction_flags = 0u;
		player_spawn_first_group(*p_player_rider, p_direction_flags, p_sprite_index, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot);
		if (OBJECT(*p_player_rider)->ride_state == 0u)
		{
			*p_direction_flags = 0x24u;
			player_spawn_followup_group(*p_player_rider, p_direction_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &tile_data_table, p_object_slot, &tile_wrapped);
		}
		else if (OBJECT(*p_player_rider)->frame_time == 0xFFu)
		{
			OBJECT(*p_player_rider)->sub_step = 8u;
			player_spawn_and_next_wave(*p_player_rider, p_direction_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &tile_data_table, p_object_slot, &tile_wrapped);
		}
		else
			spawn_player_group_with_position(*p_player_rider, p_direction_flags, p_sprite_count, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &tile_data_table, p_object_slot);
	}
	compute_direction_table_values(*p_player_rider, p_direction_flags, &goal_position_from_table);
	probe_x_8_15 = *p_direction_flags;
	OBJECT(*p_player_rider + 0x80u)->goal_position = goal_position_from_table;
	if ((int16_t)OBJECT(*p_player_rider)->x < 0)
	{
		*p_direction_flags = (*p_direction_flags & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		*p_direction_flags = (*p_direction_flags & ~0xFFFFu) | (uint16_t)(*p_direction_flags + 0x100u);
		probe_x_8_15 = *p_direction_flags;
	}
	else
	{
		*p_direction_flags = (*p_direction_flags & ~0xFFFFu) | 0x180u;
		probe_x_8_15 = *p_direction_flags;
		goal_position_from_table = (uint16_t)(goal_position_from_table - OBJECT(*p_player_rider)->x + 2u);
		if (goal_position_from_table >= 5u)
		{
			if ((int16_t)(goal_position_from_table - 5u) < 0)
			{
				*p_direction_flags = (*p_direction_flags & ~0xFFFFu) | (uint16_t)(*p_direction_flags - 0x100u);
				probe_x_8_15 = *p_direction_flags;
			}
			else
			{
				*p_direction_flags = (*p_direction_flags & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
				*p_direction_flags = (*p_direction_flags & ~0xFFFFu) | (uint16_t)(*p_direction_flags + 0x100u);
				probe_x_8_15 = *p_direction_flags;
			}
		}
	}
	OBJECT(*p_player_rider)->x_speed = *p_direction_flags;
	OBJECT(*p_player_rider)->counter++;
	OBJECT(*p_player_rider)->mode = 3u;
	OBJECT(*p_player_rider)->status |= 0x8080u;
	OBJECT(*p_player_rider)->status &= 0xDEFEu;
	if ((OBJECT(*p_player_rider)->terrain_flags & 0x1000u) == 0u)
	{
		scroll_offset = 0u;
		fetch_x_offset_16_31 = 0u;
		scroll_y_delta = OBJECT(*p_player_rider + 0x80u)->tile_position;
		scroll_flags = 0u;
		fetch_scroll_line_full_scroll_layer(*p_player_rider, &scroll_flags, p_sprite_count, p_sprite_attributes, p_source_data_2, &scroll_offset, &scroll_y_delta, &tile_data_table, p_object_slot, &tile_wrapped);
		if (tile_wrapped)
		{
			OBJECT(*p_player_rider)->y += scroll_y_delta;
			*p_sprite_count = *p_sprite_count & ~0xF0u;
			if ((uint8_t)*p_sprite_count == 1u)
				OBJECT(*p_player_rider)->y_speed = (OBJECT(*p_player_rider)->y_speed & 0xFFu) | (((uint8_t)(OBJECT(*p_player_rider)->x_speed >> 8u) & 0xFFu) << 8u);
		}
		*p_sprite_count = (*p_sprite_count & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		*p_direction_flags = set_object_colour_priority_and_draw_order(*p_sprite_count, *p_player_rider);
		return;
	}
	player_rider_attack_state(p_direction_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_source_data_2, p_player_rider, p_object_slot);
	OBJECT(*p_player_rider)->x_speed += 0x100u;
}

/* Processes the player rider's scroll and vertical position to spawn riders or transition to an attack
   state when the rider is off-screen. */
void player_rider_update_state(uint32_t source_data, uint32_t tile_data_table, uint32_t *p_direction_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_source_data_2, uint32_t *p_player_rider, uint32_t *p_object_slot)
{
	uint32_t carry = 0;
	uint32_t scroll_offset = 0, scroll_y_delta = 0;

	run_horse_rider_action_step(tile_data_table, p_direction_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_source_data_2, &source_data, p_player_rider, p_object_slot);
	OBJECT(*p_player_rider)->y_speed = 0;
	scroll_offset = 8u;
	fetch_x_offset_16_31 = 8u;
	scroll_y_delta = OBJECT(*p_player_rider + 0x80u)->tile_position;
	*p_direction_flags &= ~0xFFu;
	fetch_scroll_line_full_scroll_layer(*p_player_rider, p_direction_flags, p_sprite_count, p_sprite_attributes, p_source_data_2, &scroll_offset, &scroll_y_delta, &tile_data_table, p_object_slot, &carry);
	if (carry == 0u)
		player_rider_attack_state(p_direction_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_source_data_2, p_player_rider, p_object_slot);
	else
	{
		*p_sprite_count = *p_sprite_count & ~0xF0u;
		if ((uint8_t)*p_sprite_count == 3u)
		{
			player_rider_attack_state(p_direction_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_source_data_2, p_player_rider, p_object_slot);
			return;
		}
		OBJECT(*p_player_rider)->y += scroll_y_delta;
		if ((uint8_t)*p_sprite_count == 1u)
			OBJECT(*p_player_rider)->y_speed = (OBJECT(*p_player_rider)->y_speed & 0xFFu) | (((uint8_t)(OBJECT(*p_player_rider)->x_speed >> 8u) & 0xFFu) << 8u);
		*p_sprite_count = (*p_sprite_count & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		*p_direction_flags = set_object_colour_priority_and_draw_order(*p_sprite_count, *p_player_rider);
		horse_rider_load_and_spawn(*p_player_rider, p_direction_flags, p_sprite_count, p_sprite_attributes, p_source_data_2, p_object_slot);
		check_vertical_range(*p_player_rider, p_direction_flags, &carry);
		if (carry)
		{
			OBJECT(*p_player_rider)->x_speed = 0x180;
			if ((uint16_t)OBJECT(*p_player_rider)->y_speed != 0u)
				OBJECT(*p_player_rider)->y_speed = OBJECT(*p_player_rider)->x_speed;
		}
		if (camera_stopped != 0u)
		{
			horse_dismount_request = 0u;
			spawn_rider_attack_group(p_direction_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_source_data_2, p_player_rider, p_object_slot);
		}
	}
}

/* Spawns the player rider's attack sprite group at the stored position and advances the rider to the
   next state. */
void spawn_rider_attack_group(uint32_t *p_direction_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_source_data_2, uint32_t *p_player_rider, uint32_t *p_object_slot)
{
	uint16_t spawn_position = 0;

	spawn_position = OBJECT(*p_player_rider + 0x80u)->goal_position;
	fetch_x_offset_0_7 = spawn_position;
	spawn_player_group_positioned(spawn_position, *p_player_rider, p_direction_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot);
	OBJECT(*p_player_rider)->counter = 0x2Fu;
	update_player_rider_combat(p_direction_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_source_data_2, p_player_rider, p_object_slot);
}

/* Executes the player rider's attack logic, updates its animation, and sets the rider's facing and state
   for the attack sequence. */
void player_rider_attack_state(uint32_t *p_direction_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_source_data_2, uint32_t *p_player_rider, uint32_t *p_object_slot)
{
	uint32_t ignored_5 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	update_player_scroll_layer(p_direction_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_source_data_2, &ignored, &ignored_2, p_player_rider, &ignored_3, &ignored_4, p_object_slot, &ignored_5);
	update_player_rider_attack(*p_player_rider, p_direction_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot);
	OBJECT(*p_player_rider)->x_speed = 0x100;
	OBJECT(*p_player_rider)->counter = 0x31u;
}

/* Loads the horse rider's sprite sequence, selects the script for the rider's character, and spawns the
   player group. */
void horse_rider_load_and_spawn(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_sprite_count, uint32_t *p_source_data)
{
	uint32_t ignored_5 = 0;
	uint16_t script_entry_index = 0;
	uint32_t character_script_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, rider_script_table = 0;

	if (OBJECT(horse_rider)->sub_step != 0u)
		return;
	horse_rider_load_sprites(horse_rider, p_sprite_index, p_sprite_count, &ignored, &ignored_2, p_source_data);
	*p_sprite_index = LINKED(*p_sprite_index, OBJECT(horse_rider + 0x80u)->frame_number);
	*p_sprite_index = LINKED(*p_sprite_index, (uint16_t)(*p_sprite_index - 5u));
	if ((uint8_t)*p_sprite_index >= 6u)
	{
		return;
	}
	character_script_table = horse_rider_run_sprite_codes_ADDRESS;
	rider_script_table = steve_scripts_36_ADDRESS;
	if (OBJECT(horse_rider)->kind == 2u && (OBJECT(horse_rider)->target_angle & 2u) != 0u)
	{
		character_script_table = horse_rider_run_sprite_codes_other_character_ADDRESS;
		rider_script_table = bob_scripts_37_ADDRESS;
	}
	script_entry_index = (uint16_t)(*p_sprite_index + 1u);
	if (script_entry_index == 6u)
		script_entry_index = 0u;
	script_entry_index = (uint16_t)(script_entry_index << 2);
	second_probe_x_0_15 = script_entry_index;
	OBJECT(horse_rider + 0x80u)->table = rider_script_table + (int16_t)script_entry_index;
	*p_sprite_index = LINKED(*p_sprite_index, (uint16_t)(*p_sprite_index << 1));
	*p_sprite_index = LINKED(*p_sprite_index, DATA16(character_script_table + (int16_t)*p_sprite_index));
	probe_x_8_15 = *p_sprite_index;
	probe_y_0_15 = (uint8_t)(OBJECT(horse_rider)->health >> 8u);
	spawn_rider_group_continuation(horse_rider, p_sprite_index, p_count, p_count_3, &ignored_3, &ignored_4, &ignored, &ignored_2, p_source_data, &ignored_5);
}

/* Uses the object's kind and the stage number to look up a word in a per-stage table, returning the
   kind's table offset in the first output and the looked-up word in the second. */
void compute_direction_table_values(uint32_t object, uint32_t *p_x_result, uint32_t *p_y_result)
{
	uint16_t horse_goal_by_kind = 0, x_result = 0;

	x_result = (OBJECT(object)->kind & 3u) << 2;
	horse_goal_by_kind = HORSE_GOAL_BY_KIND(TABLE32(horse_goal_tables, (uint32_t)(int16_t)((uint32_t)(int8_t)stage_number << 2)) + (x_result / 2u) * 0x2u);
	*p_x_result = (*p_x_result & 0xFFFF0000u) | x_result;
	*p_y_result = (*p_y_result & 0xFFFF0000u) | horse_goal_by_kind;
}

/* Updates the player rider each frame, entering combat when close or otherwise adjusting speed, fetching
   the scroll line, and dispatching its attack. */
void update_player_rider_combat(uint32_t *p_speed, uint32_t *p_facing, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_player_rider, uint32_t *p_source_data)
{
	uint32_t carry = 0;
	uint16_t goal_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	check_vertical_range(*p_player_rider, p_speed, &carry);
	if (carry)
	{
		player_rider_enter_with_combat(*p_player_rider, p_speed, p_facing, p_tile_index, p_tile_offset, p_source_data);
		return;
	}
	if ((uint16_t)OBJECT(*p_player_rider)->x_speed == 0u)
	{
		goal_position = OBJECT(*p_player_rider + 0x80u)->goal_position;
		*p_speed = (*p_speed & ~0xFFFFu) | 0x200u;
		*p_facing = 0u;
		if ((int16_t)OBJECT(*p_player_rider)->x >= 0 && goal_position < OBJECT(*p_player_rider)->x)
		{
			*p_speed = (*p_speed & ~0xFFFFu) | (uint16_t)(0u - *p_speed);
			*p_facing = 0x10u;
		}
		OBJECT(*p_player_rider)->x_speed = *p_speed;
		OBJECT(*p_player_rider)->health = (OBJECT(*p_player_rider)->health & 0xFF00u) | (*p_facing & 0xFFu);
	}
	fetch_scroll_line_with_direction(*p_player_rider, p_tile_index, p_tile_offset, p_scroll_offset, p_source_data, &carry);
	if (carry == 0u)
	{
		probe_x_8_15 = *p_speed;
		update_player_scroll_layer(p_speed, p_facing, p_tile_index, p_tile_offset, p_scroll_offset, &ignored, &ignored_2, p_player_rider, &ignored_3, &ignored_4, p_source_data, &carry);
		update_player_rider_attack(*p_player_rider, p_speed, p_facing, p_tile_index, p_tile_offset, p_source_data);
		*p_speed = (*p_speed & ~0xFFFFu) | 0x200u;
		if ((OBJECT(*p_player_rider)->health & 0x10u) != 0u)
			*p_speed = (*p_speed & ~0xFFFFu) | (uint16_t)(0u - *p_speed);
		OBJECT(*p_player_rider)->x_speed = *p_speed;
		OBJECT(*p_player_rider)->counter = 0x34u;
	}
}

/* Decrements the player rider's frame counter at offset 0x34 and when it reaches one, advances the state
   byte and spawns the rider group. */
void countdown_then_spawn_riders(uint32_t *p_speed, uint32_t *p_facing, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_player_rider, uint32_t *p_source_data)
{
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(*p_player_rider)->delay_byte;
	OBJECT(*p_player_rider)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	OBJECT(*p_player_rider)->counter++;
	spawn_riders_and_advance(p_speed, p_facing, p_tile_index, p_tile_offset, p_scroll_offset, p_player_rider, p_source_data);
}

/* Resets the player rider's animation and speed fields, plays a sound effect, then spawns the group of
   riders through the group spawner. */
void spawn_riders_and_advance(uint32_t *p_speed, uint32_t *p_facing, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_player_rider, uint32_t *p_source_data)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint32_t ignored_6 = 0;
	uint8_t sound_byte = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, scroll_offset = 0;

	probe_x_8_15 = speed;
	update_player_scroll_layer(&ignored, p_facing, p_tile_index, p_tile_offset, p_scroll_offset, &ignored_2, &ignored_3, p_player_rider, &ignored_4, &ignored_5, p_source_data, &ignored_6);
	OBJECT(*p_player_rider)->status &= 0xDFFFu;
	OBJECT(*p_player_rider)->x_speed = OBJECT(*p_player_rider + 0x80u)->countdown;
	OBJECT(*p_player_rider)->y_speed = OBJECT(*p_player_rider + 0x80u)->delay;
	OBJECT(*p_player_rider)->y_acceleration = -0x40;
	OBJECT(*p_player_rider + 0x80u)->terrain_flags = OBJECT(*p_player_rider)->terrain_flags;
	sound_byte = 0x1Cu;
	*p_source_data = queue_or_play_sound(sound_byte, *p_source_data);
	*p_speed = scroll_offset;
	player_group_spawner(*p_player_rider, p_speed, p_facing, p_tile_index, p_tile_offset, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &ignored_6);
}

/* Updates the player scroll layer; while the rider rises (negative y_speed) it clamps the timer and,
   once terrain_flags bit 6 is set, advances the counter, adjusts the rider's speed and spawns the horse
   rider with a sound. */
void update_rider_timer_and_spawn(uint32_t *p_speed, uint32_t *p_facing, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_player_rider, uint32_t *p_source_data)
{
	uint32_t ignored_5 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	probe_x_8_15 = *p_speed;
	update_player_scroll_layer(p_speed, p_facing, p_tile_index, p_tile_offset, p_scroll_offset, &ignored, &ignored_2, p_player_rider, &ignored_3, &ignored_4, p_source_data, &ignored_5);
	if (OBJECT(*p_player_rider)->y_speed < 0)
	{
		clamp_object_timer(*p_player_rider);
		if ((OBJECT(*p_player_rider)->terrain_flags & 0x40u) != 0u)
		{
			OBJECT(*p_player_rider)->counter++;
			apply_speed_to_object_y(ignored_2, *p_player_rider);
			spawn_horse_rider_with_sound(*p_player_rider, p_speed, p_facing, p_tile_index, p_tile_offset, p_source_data);
		}
	}
}

/* Spawns a horse rider group facing right, clears velocities, sets the spawn counter and animation
   flags, and plays a sound effect. */
void spawn_horse_rider_with_sound(uint32_t horse_rider, uint32_t *p_state_word, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	horse_rider_spawn_facing_right(horse_rider, p_state_word, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, p_source_data);
	OBJECT(horse_rider)->delay_byte = 2u;
	clear_object_velocities(horse_rider);
	OBJECT(horse_rider + 0x80u)->y = 0u;
	OBJECT(horse_rider + 0x80u)->box_width &= 0xFF00u;
	OBJECT(horse_rider)->scale = 0u;
	OBJECT(horse_rider + 0x80u)->terrain_flags = OBJECT(horse_rider)->terrain_flags;
	OBJECT(horse_rider)->status |= 0x2000u;
	sound_byte = 0x10u;
	*p_source_data = queue_or_play_sound(sound_byte, *p_source_data);
}

/* Decrements the player rider's counter and when it reaches one, sets the state byte to 0x2D, clears
   velocity, resets speed, and calls the next handler. */
void countdown_set_state_spawn(uint16_t sound_number, uint32_t unused_data, uint32_t *p_speed, uint32_t *p_facing, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_player_rider, uint32_t *p_source_data)
{
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(*p_player_rider)->delay_byte;
	OBJECT(*p_player_rider)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	OBJECT(*p_player_rider)->counter = 0x2Du;
	OBJECT(*p_player_rider)->mode = 0u;
	OBJECT(*p_player_rider)->status &= 0x927Du;
	OBJECT(*p_player_rider)->x_speed = 0x180;
	player_rider_prepare_group(sound_number, unused_data, p_speed, p_facing, p_tile_index, p_tile_offset, p_scroll_offset, p_player_rider, p_source_data);
}

/* Counts down the delay byte; when it expires, clears the mode and some status bits and spawns the rider
   attack group. */
void countdown_clear_flags_advance(uint32_t *p_speed, uint32_t *p_facing, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_player_rider, uint32_t *p_source_data)
{
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(*p_player_rider)->delay_byte;
	OBJECT(*p_player_rider)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	OBJECT(*p_player_rider)->mode = 0u;
	OBJECT(*p_player_rider)->status &= 0x927Du;
	spawn_rider_attack_group(p_speed, p_facing, p_tile_index, p_tile_offset, p_scroll_offset, p_player_rider, p_source_data);
}

/* If the rider source is in state 0xFC, generates a random side, spawns a plain group, and then spawns
   the appropriate player rider variant based on the random result. */
void spawn_player_rider_with_random(uint32_t random_seed, uint32_t player, uint32_t *p_next_state, uint32_t *p_direction_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_object_slot)
{
	uint32_t ignored_8 = 0;
	uint8_t side_index = 0;
	uint16_t spawn_offset_x = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, object = 0, rider_data_pointer = 0;
	uint32_t stack = 0;

	object = OBJECT(player + 0x80u)->target;
	if (OBJECT(object)->state == 0xFCu)
	{
		stack = object;
		check_group_slot_state(player, &ignored, &ignored_8);
		rider_data_pointer = stack;
		spawn_offset_x = 0xAu;
		if ((OBJECT(rider_data_pointer)->angle & 0x80u) != 0u)
			spawn_offset_x = (uint16_t)(0u - spawn_offset_x);
		OBJECT(player)->x = OBJECT(rider_data_pointer)->x + spawn_offset_x;
		random_seed = generate_random_seed(random_seed);
		random_seed = (random_seed & 0x20u) >> 5;
		if ((OBJECT(player)->target_angle & shl32(1u, (int)(random_seed))) != 0u)
			random_seed = random_seed ^ 1u;
		OBJECT(rider_data_pointer)->link = (OBJECT(rider_data_pointer)->link & 0xFFFFFF00u) | (random_seed & 0xFFu);
		stack = random_seed;
		count = 0x157u;
		probe_x_8_15 = 0x157u;
		spawn_rider_group_plain(player, &count, p_direction_flags, &ignored_2, p_sprite_attributes, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7);
		*p_next_state = 0x5Au;
		player_spawn_followup_group(player, p_next_state, p_direction_flags, p_sprite_flags, p_sprite_attributes, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &ignored_8);
		OBJECT(player)->counter++;
		side_index = stack;
		if ((OBJECT(player)->target_angle & shl32(1u, (int)(side_index))) != 0u)
		{
			OBJECT(OBJECT(player + 0x80u)->target)->link = (OBJECT(OBJECT(player + 0x80u)->target)->link & 0xFFFFFF00u) | 0x2u;
			spawn_player_rider_third(player, p_sprite_flags, p_sprite_attributes, p_object_slot);
		}
		else if (side_index == 0u)
			spawn_player_rider(player, p_sprite_flags, p_sprite_attributes, p_object_slot);
		else
			spawn_player_rider_variant(player, p_sprite_flags, p_sprite_attributes, p_object_slot);
	}
}

/* Initializes and spawns the player rider when it has not yet spawned, resetting its combat state,
   facing, and sprite group. */
void initialize_player_rider_spawn(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_extra_param, uint32_t *p_source_data)
{
	uint32_t dismount_type = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, object = 0;

	if (OBJECT(player)->frame_time != 0u)
		return;
	object = OBJECT(player + 0x80u)->target;
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFF00FFu) | 0x100u;
	dismount_type = 2u;
	if ((uint8_t)OBJECT(object)->link != 0u)
	{
		dismount_type = 3u;
		if ((uint8_t)OBJECT(object)->link == 2u)
			dismount_type = 1u;
	}
	horse_rider_leave_mount(player, &dismount_type, &ignored, &ignored_2, p_sprite_attributes, p_extra_param, &ignored_3, &ignored_4, p_source_data);
	clear_or_flag_group_slot(player);
	reset_object_combat_state(player);
	OBJECT(player)->animation = 0u;
	OBJECT(player)->ride_state = 0u;
	OBJECT(player)->status = 0u;
	OBJECT(player)->mode = 0u;
	set_object_facing_direction(player);
	OBJECT(player)->colour_override = 1u;
	set_sprite_priority_flags(player);
	OBJECT(player)->state = 3u;
	OBJECT(player)->counter = 0u;
	rider_spawn_with_facing(player, p_spawn_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, &ignored_5, &ignored_6, &ignored_3, &ignored_4, p_source_data);
	OBJECT(player)->status |= 0x100u;
}

/* Checks if the player rider has scrolled far enough left, then updates its attack and sets its state. */
void player_rider_check_distance(uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_sprite_index, uint32_t *p_sprite_y, uint32_t *p_sprite_data, uint32_t *p_player_rider, uint32_t *p_source_data)
{
	uint32_t ignored_5 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	*p_x_position = (*p_x_position & ~0xFFFFu) | OBJECT(*p_player_rider)->x;
	*p_y_position = (*p_y_position & ~0xFFFFu) | 0x1A0u;
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)(*p_y_position - *p_x_position);
	*p_x_position = (*p_x_position & ~0xFFFFu) | layer_a_progress;
	*p_x_position = (*p_x_position & ~0xFFFFu) | (uint16_t)(*p_x_position - *p_y_position);
	if ((uint16_t)*p_x_position >= 0x4D0u)
	{
		OBJECT(*p_player_rider)->flags &= 0xDFu;
		probe_x_8_15 = *p_x_position;
		update_player_scroll_layer(p_x_position, p_y_position, p_sprite_index, p_sprite_y, p_sprite_data, &ignored, &ignored_2, p_player_rider, &ignored_3, &ignored_4, p_source_data, &ignored_5);
		update_player_rider_attack(*p_player_rider, p_x_position, p_y_position, p_sprite_index, p_sprite_y, p_source_data);
		OBJECT(*p_player_rider)->counter = 0x3Au;
		OBJECT(*p_player_rider)->draw_order = 0x20u;
	}
}

/* Clears bit 15 of the player's status, spawns its riders through one of two spawners chosen by its
   facing bit in health, then sets the status bit again. */
void update_player_rider_attack(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint32_t ignored_5 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	OBJECT(player)->status &= 0x7FFFu;
	if ((OBJECT(player)->health & 0x10u) != 0u)
		spawn_riders_with_direction_check(player, p_spawn_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data, &ignored_5);
	else
		player_spawn_riders_with_flags(player, p_spawn_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data, &ignored_5);
	OBJECT(player)->status |= 0x8000u;
}

/* Decrements the player's countdown and when it reaches one resets its combat state, then spawns its
   group and sets its animation and priority. */
void player_launch_group_after_delay(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_source_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(player)->delay_byte;
	OBJECT(player)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	reset_object_combat_state(player);
	OBJECT(player)->animation = 0u;
	OBJECT(player)->angle = 0x40u;
	OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0x40000000u;
	OBJECT(player)->direction = 2u;
	rider_spawn_with_facing(player, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_sprite_count, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
	OBJECT(player)->counter = 0u;
	OBJECT(player)->mode = 0u;
	OBJECT(player)->status &= 0x137Du;
	OBJECT(player)->status |= 0x100u;
	OBJECT(player)->state = 3u;
	OBJECT(player)->colour_override = 1u;
	set_sprite_priority_flags(player);
}

/* Spawns the player's first and follow-up groups facing right, sets the player's velocity and scroll
   position, then checks the vertical range for the next spawn. */
void player_charge_forward(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_followup_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_spawn_data, uint32_t *p_source_data)
{
	uint32_t ignored_7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | 0xAu;
	player_spawn_first_group(player, p_sprite_index, p_followup_sprite_index, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | 9u;
	player_spawn_followup_group(player, p_sprite_index, p_followup_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &ignored_7);
	OBJECT(player)->health &= 0xFF00u;
	OBJECT(player)->angle = 0x40u;
	OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0x28000000u;
	OBJECT(player + 0x80u)->goal_position = 0x140u;
	OBJECT(player)->x_speed = 0x200;
	OBJECT(player)->counter++;
	spawn_player_group_on_vertical_match(player, p_sprite_index, p_followup_sprite_index, p_sprite_flags, p_sprite_attributes, p_spawn_data, p_source_data);
}

/* Checks the player's vertical range and when in range spawns a player group facing right, sets its
   countdown, spawns a wave from the entity and advances the state byte. */
void spawn_player_group_on_vertical_match(uint32_t player, uint32_t *p_vertical_result, uint32_t *p_spawn_flags, uint32_t *p_spawn_data_1, uint32_t *p_spawn_data_2, uint32_t *p_spawn_data_3, uint32_t *p_source_data)
{
	uint32_t near_goal = 0;
	uint32_t count = 0, entity = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	check_vertical_range(player, p_vertical_result, &near_goal);
	if (near_goal)
	{
		OBJECT(player)->x_speed = 0;
		OBJECT(player)->y -= 0x14u;
		OBJECT(player + 0x80u)->tile_position += 0x14u;
		count = 0x21u;
		probe_x_8_15 = 0x21u;
		spawn_rider_group_plain(player, &count, p_spawn_flags, &ignored, p_spawn_data_2, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data);
		rider_group_spawn_facing_right(player, &ignored_6, p_spawn_data_1, p_spawn_data_2, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &near_goal);
		OBJECT(player)->delay_byte = 6u;
		*p_source_data = child_script_057cc8_ADDRESS;
		entity = player;
		spawn_wave_from_entity(entity, p_vertical_result, p_spawn_data_1, p_spawn_data_2, p_spawn_data_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data);
		OBJECT(player)->counter++;
	}
}

/* Decrements the object's timer at offset 0x34, and when it reaches one, increments the counter at
   offset 0x35. */
void player_rider_tick_step_timer(uint32_t object)
{
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(object)->delay_byte;
	OBJECT(object)->delay_byte = delay_byte - 1u;
	if (delay_byte == 1u)
		OBJECT(object)->counter++;
}

/* Advances the player's scroll, spawns both groups, reads a direction-dependent scroll speed from a
   lookup table, sets the player's velocity and scroll, then checks the vertical range. */
void player_scroll_charge(uint32_t player, uint32_t *p_direction_flag, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint32_t ignored_7 = 0;
	uint16_t goal_position = 0, x_speed = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	advance_sprite_scroll(player);
	OBJECT(player + 0x80u)->tile_position = 0xFFDFu;
	*p_direction_flag = (*p_direction_flag & ~0xFFFFu) | 0xAu;
	player_spawn_first_group(player, p_direction_flag, p_sprite_index, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	*p_direction_flag = (*p_direction_flag & ~0xFFFFu) | 9u;
	player_spawn_followup_group(player, p_direction_flag, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7);
	*p_source_data = player_rider_goal_x_by_kind_ADDRESS;
	goal_position = player_rider_goal_x_by_kind[OBJECT(player)->kind & 3u];
	OBJECT(player + 0x80u)->goal_position = goal_position;
	*p_direction_flag = 0u;
	*p_sprite_index = (*p_sprite_index & ~0xFFu) | 0x40u;
	x_speed = 0x200u;
	if (goal_position < OBJECT(player)->x)
	{
		*p_direction_flag = 0x10u;
		*p_sprite_index = (*p_sprite_index & ~0xFFu) | (uint8_t)(0u - *p_sprite_index);
		x_speed = (uint16_t)(0u - x_speed);
	}
	OBJECT(player)->health = (OBJECT(player)->health & 0xFF00u) | (*p_direction_flag & 0xFFu);
	OBJECT(player)->angle = *p_sprite_index;
	OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | ((*p_sprite_index & 0xFFu) << 24u);
	OBJECT(player)->x_speed = x_speed;
	OBJECT(player)->counter++;
	second_probe_x_0_15 = (second_probe_x_0_15 & ~0xFFu) | (x_speed & 0xFFu);
	spawn_player_group_range_check(player, p_direction_flag, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_source_data);
}

/* Checks the player's vertical range and when in range spawns a player group facing right and increments
   the state byte at offset 0x35. */
void spawn_player_group_range_check(uint32_t player, uint32_t *p_vertical_result, uint32_t *p_spawn_flags, uint32_t *p_spawn_data_1, uint32_t *p_spawn_data_2, uint32_t *p_source_data)
{
	uint32_t near_goal = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	check_vertical_range(player, p_vertical_result, &near_goal);
	if (near_goal)
	{
		OBJECT(player)->x_speed = 0;
		OBJECT(player)->y -= 0x14u;
		OBJECT(player + 0x80u)->tile_position += 0x14u;
		count = 0x21u;
		probe_x_8_15 = 0x21u;
		spawn_rider_group_plain(player, &count, p_spawn_flags, &ignored, p_spawn_data_2, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data);
		rider_group_spawn_facing_right(player, p_vertical_result, p_spawn_data_1, p_spawn_data_2, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &near_goal);
		OBJECT(player)->counter++;
	}
}

/* Skips if a flag is set, shifts the player's scroll position, spawns the first and follow-up groups,
   sets the player's velocity and scroll, then advances the spawn state. */
void player_slide_scroll(uint32_t player, uint32_t *p_direction_flag, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint32_t ignored_7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (mem_read8(featured_object + 2u) != 0u)
		return;
	OBJECT(player)->y += 0x14u;
	OBJECT(player + 0x80u)->tile_position -= 0x14u;
	*p_direction_flag = (*p_direction_flag & ~0xFFFFu) | 0xAu;
	player_spawn_first_group(player, p_direction_flag, p_sprite_index, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	*p_direction_flag = (*p_direction_flag & ~0xFFFFu) | 9u;
	player_spawn_followup_group(player, p_direction_flag, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &ignored_7);
	OBJECT(player)->health &= 0xFF00u;
	OBJECT(player)->angle = 0x40u;
	OBJECT(player + 0x80u)->animations = (OBJECT(player + 0x80u)->animations & 0xFFFFFFu) | 0x28000000u;
	OBJECT(player)->x_speed = 0x200;
	OBJECT(player)->counter++;
}

/* Sets the object's counter at offset 0x35 to 0x28 when the value at offset 0x50 reaches 0x1B0 or more. */
void set_timer_on_threshold(uint32_t object)
{
	if (!X_BETWEEN(OBJECT(object)->x, PAST_LEFT(0x70), PAST_RIGHT(0x20)))
		OBJECT(object)->counter = 0x28u;
}

/* Advances the player rider through its movement phases, clearing velocities and respawning or
   transitioning to the attack state as the scroll position changes. */
void update_player_rider_phases(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_extra_param, uint32_t *p_source_data)
{
	uint32_t tile_wrapped = 0;
	uint16_t distance_to_target = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, scroll_offset = 0, tile_position = 0;

	OBJECT(player)->flags |= 2u;
	if (OBJECT(player)->x_speed > 0x200)
		OBJECT(player)->x_speed = 0x200;
	*p_spawn_flags = IN_PAGE(*p_spawn_flags, OBJECT(player)->kind);
	*p_spawn_flags = LINKED(*p_spawn_flags, *p_spawn_flags & 3u);
	*p_spawn_flags = LINKED(*p_spawn_flags, (uint16_t)(*p_spawn_flags << 1));
	*p_spawn_flags = LINKED(*p_spawn_flags, player_rider_map_x_by_kind[(uint16_t)*p_spawn_flags / 2u]);
	*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | layer_a_progress;
	distance_to_target = (uint16_t)(0x1A0u - OBJECT(player)->x);
	second_probe_x_0_15 = distance_to_target;
	*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | (uint16_t)(*p_sprite_index - distance_to_target);
	if ((uint16_t)*p_spawn_flags <= (uint16_t)*p_sprite_index)
	{
		clear_object_velocities(player);
		rider_spawn_with_facing(player, p_spawn_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored, p_source_data);
		OBJECT(player)->counter++;
	}
	else if (OBJECT(player)->x < 0x140u)
	{
		scroll_offset = 8u;
		tile_position = OBJECT(player + 0x80u)->tile_position;
		fetch_scroll_line_full_scroll_layer(player, p_spawn_flags, p_sprite_count, p_sprite_attributes, p_extra_param, &scroll_offset, &tile_position, &ignored, p_source_data, &tile_wrapped);
		if (tile_wrapped == 0u || (uint8_t)*p_sprite_count == 3u)
		{
			OBJECT(player)->state = 3u;
			reset_object_combat_state(player);
			player_spawn_riders_with_flags(player, p_spawn_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored, p_source_data, &tile_wrapped);
			OBJECT(player)->health &= 0xFF00u;
		}
	}
}

/* Sets a flag on the object and writes a position value from a lookup table indexed by the object's
   field at offset 0x20 into offset 0x50. */
void set_object_position_from_table(uint32_t object)
{
	OBJECT(object)->flags |= 2u;
	OBJECT(object)->x = player_rider_map_x_by_kind[OBJECT(object)->kind & 3u] - layer_a_progress + 0x1A0u;
}

/* Sets the object's flag at offset 2, runs the shared handler, then writes the animation state at offset
   0x35. */
void set_flag_and_run_shared_handler(uint32_t object, uint32_t *p_speed_word, uint32_t *p_sub_speed, uint32_t *p_direction, uint32_t *p_animation_state, uint32_t *p_source_data)
{
	uint32_t ignored_5 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	OBJECT(object)->flags |= 2u;
	player_spawn_riders_if_ready(object, p_speed_word, p_sub_speed, p_direction, p_animation_state, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data, &ignored_5);
	OBJECT(object)->counter = 0x47u;
}

/* Decrements the player's countdown timer and, when it reaches one, spawns a group with a sound and sets
   the rider's post-spawn state. */
void player_rider_countdown_then_spawn(uint32_t player, uint32_t *p_action_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data)
{
	uint32_t ignored_5 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t delay_byte = 0;

	OBJECT(player)->flags |= 2u;
	delay_byte = OBJECT(player)->delay_byte;
	OBJECT(player)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	player_spawn_group_with_sound(player, p_action_flags, p_sprite_index, p_sprite_attributes, p_count_3, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data, &ignored_5);
	OBJECT(player)->y_acceleration = -0x40;
	OBJECT(player)->counter = 0x47u;
}

/* Waits for the player rider's timer, then makes it charge or fire and updates its offset position. */
void player_rider_charge_timer(uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_sprite_index, uint32_t *p_sprite_y, uint32_t *p_sprite_data, uint32_t *p_player_rider, uint32_t *p_source_data)
{
	uint32_t ignored_5 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, object = 0;

	OBJECT(*p_player_rider)->flags |= 2u;
	if (OBJECT(*p_player_rider)->y_speed >= 0)
		return;
	clamp_object_timer(*p_player_rider);
	probe_x_8_15 = *p_x_position;
	update_player_scroll_layer(p_x_position, p_y_position, p_sprite_index, p_sprite_y, p_sprite_data, &ignored, &ignored_2, p_player_rider, &ignored_3, &ignored_4, p_source_data, &ignored_5);
	if ((OBJECT(*p_player_rider)->terrain_flags & 0x40u) == 0u)
	{
		return;
	}
	OBJECT(*p_player_rider)->terrain_flags &= 0xEFFFu;
	horse_rider_charge_or_fire(*p_player_rider, p_x_position, p_y_position, p_sprite_index, p_sprite_y, &ignored_2, &ignored_4, p_source_data);
	OBJECT(*p_player_rider)->counter = 0x48u;
	layer_a_scroll_flags &= 0x7Fu;
	layer_b_scroll_flags &= 0x7Fu;
	object = OBJECT(*p_player_rider + 0x80u)->target;
	*p_x_position = (*p_x_position & ~0xFFFFu) | OBJECT(*p_player_rider)->x;
	*p_x_position = (*p_x_position & ~0xFFFFu) | (uint16_t)(*p_x_position - OBJECT(object)->sprite_x);
	OBJECT(*p_player_rider + 0x80u)->link = (OBJECT(*p_player_rider + 0x80u)->link & 0xFFFF00FFu) | ((*p_x_position & 0xFFu) << 8u);
	*p_x_position = (*p_x_position & ~0xFFFFu) | OBJECT(*p_player_rider)->y;
	*p_x_position = (*p_x_position & ~0xFFFFu) | (uint16_t)(*p_x_position - OBJECT(object)->sprite_y);
	OBJECT(*p_player_rider + 0x80u)->link = (OBJECT(*p_player_rider + 0x80u)->link & 0xFFFFFF00u) | (*p_x_position & 0xFFu);
}

/* While the player's countdown has not expired it updates the position from the parent, otherwise spawns
   the group, increments the spawn counter and updates the position. */
void player_spawn_group_while_moving(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_source_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t delay_byte = 0;

	OBJECT(player)->flags |= 2u;
	delay_byte = OBJECT(player)->delay_byte;
	OBJECT(player)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		update_object_position_from_parent(player);
	else
	{
		OBJECT(player)->animation = 0u;
		OBJECT(player + 0x80u)->link &= 0x80FFFFFFu;
		rider_spawn_with_facing(player, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_sprite_count, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
		OBJECT(player)->counter++;
		OBJECT(player)->mode = 0u;
		OBJECT(player)->status &= 0x937Du;
		update_object_position_from_parent(player);
	}
}

/* Reads the object's parent record at offset 0xDC and adds the parent's offset coordinates to the
   object's signed byte offsets to set its position at 0x50 and 0x54. */
void update_object_position_from_parent(uint32_t object)
{
	uint32_t object_2 = 0;

	object_2 = OBJECT(object + 0x80u)->target;
	OBJECT(object)->x = (int8_t)(uint8_t)(OBJECT(object + 0x80u)->link >> 8u) + OBJECT(object_2)->sprite_x;
	OBJECT(object)->y = (int8_t)(uint8_t)OBJECT(object + 0x80u)->link + OBJECT(object_2)->sprite_y;
}

/* Updates the position from the parent until a global stage timer reaches a threshold, then spawns the
   player's group and resets combat state. */
void player_group_spawn_when_stage_ready(uint32_t player, uint32_t *p_sprite_index, uint32_t *p_y_position, uint32_t *p_tile_data, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_source_data)
{
	uint32_t ignored_5 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	OBJECT(player)->flags |= 2u;
	if (layer_a_progress < 0x7B0u)
	{
		update_object_position_from_parent(player);
		return;
	}
	player_group_spawn_and_reset(player, p_sprite_index, p_y_position, p_tile_data, p_tile_offset, p_scroll_offset, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data, &ignored_5);
	OBJECT(player)->counter = 0x4Bu;
	layer_a_scroll_flags &= 0xDFu;
}

/* Decrements the player rider's countdown and spawns a group of riders when it reaches one. */
void player_rider_spawn_group(uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_sprite_index, uint32_t *p_sprite_y, uint32_t *p_sprite_data, uint32_t *p_player_rider, uint32_t *p_source_data)
{
	uint32_t ignored_5 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t delay_byte = 0;

	OBJECT(*p_player_rider)->flags |= 2u;
	probe_x_8_15 = *p_x_position;
	update_player_scroll_layer(p_x_position, p_y_position, p_sprite_index, p_sprite_y, p_sprite_data, &ignored, &ignored_2, p_player_rider, &ignored_3, &ignored_4, p_source_data, &ignored_5);
	delay_byte = OBJECT(*p_player_rider)->delay_byte;
	OBJECT(*p_player_rider)->delay_byte = delay_byte - 1u;
	if (delay_byte == 1u)
	{
		player_group_spawn_and_scroll(*p_player_rider, p_x_position, p_y_position, p_sprite_index, p_sprite_y, p_sprite_data, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
		OBJECT(*p_player_rider)->counter = 0x4Bu;
	}
}

/* Draws the foreground scroll layer for the player, then spawns the player's first group and advances
   the spawn state when the scroll is ready. */
void player_draw_scroll_layer(uint32_t player, uint32_t *p_scroll_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_source_data)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, tile_data_table = 0, tile_position = 0;
	uint16_t y = 0;

	OBJECT(player)->flags |= 2u;
	y = OBJECT(player + 0x80u)->y;
	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | y;
	probe_tile_number_8_15 = *p_sprite_flags;
	if (y == 0u)
	{
		tile_position = 0u;
		fetch_x_offset_0_7 = 0u;
		fetch_x_offset_16_31 = 0u;
		tile_data_table = 0x2Du;
		*p_scroll_flags &= ~0xFFFFu;
		draw_foreground_scroll_layer(*p_scroll_flags, player, p_sprite_flags, p_tile_offset, p_scroll_offset, &tile_position, &tile_data_table, &ignored_4, p_source_data, &carry);
		probe_tile_number_8_15 = *p_sprite_flags;
		if (carry == 0u)
		{
			return;
		}
	}
	OBJECT(player)->y_acceleration = 0;
	OBJECT(player)->y_speed = 0;
	*p_sprite_flags = (*p_sprite_flags & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	OBJECT(player + 0x80u)->terrain_flags = *p_sprite_flags;
	*p_scroll_flags = 2u;
	player_spawn_first_group(player, p_scroll_flags, p_sprite_index, p_sprite_flags, p_tile_offset, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
	OBJECT(player)->counter++;
}

/* Sets the group's flag bit and then applies the velocity to the group. */
uint32_t apply_group_speed_with_flag(uint32_t speed, uint32_t group)
{
	OBJECT(group)->flags |= 2u;
	return apply_object_velocity(speed, group);
}

/* Spawns the first player group when the timer expires, or makes the rider charge or fire when its timer
   runs down. */
void player_rider_spawn_or_charge(uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_sprite_index, uint32_t *p_sprite_y, uint32_t *p_sprite_data, uint32_t *p_player_rider, uint32_t *p_source_data)
{
	uint32_t ignored_5 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	OBJECT(*p_player_rider)->flags |= 2u;
	if (OBJECT(*p_player_rider)->y_speed < 0)
	{
		clamp_object_timer(*p_player_rider);
		probe_x_8_15 = *p_x_position;
		update_player_scroll_layer(p_x_position, p_y_position, p_sprite_index, p_sprite_y, p_sprite_data, &ignored, &ignored_2, p_player_rider, &ignored_3, &ignored_4, p_source_data, &ignored_5);
		if ((OBJECT(*p_player_rider)->terrain_flags & 0x40u) != 0u)
		{
			horse_rider_charge_or_fire(*p_player_rider, p_x_position, p_y_position, p_sprite_index, p_sprite_y, &ignored_2, &ignored_4, p_source_data);
			OBJECT(*p_player_rider)->counter = 0x4Eu;
		}
	}
	else if ((uint16_t)OBJECT(*p_player_rider)->y_speed == 0u)
	{
		*p_x_position = 3u;
		player_spawn_first_group(*p_player_rider, p_x_position, p_y_position, p_sprite_index, p_sprite_y, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
		OBJECT(*p_player_rider)->directions = 0u;
		OBJECT(*p_player_rider)->draw_order = 8u;
	}
}

/* Sets the player's active flag, decrements its timer, and resets the rider when the timer reaches one. */
void player_reset_rider_on_timer(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_source_data)
{
	uint8_t delay_byte = 0;

	OBJECT(player)->flags |= 2u;
	delay_byte = OBJECT(player)->delay_byte;
	OBJECT(player)->delay_byte = delay_byte - 1u;
	if (delay_byte == 1u)
		player_spawn_group_and_reset_rider(player, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_sprite_count, p_source_data);
}

/* Resets the player's combat state and velocity, spawns its group, then resets its facing, animations
   and clears the animation flags. */
void player_spawn_group_and_reset_rider(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_source_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	OBJECT(player)->terrain_flags &= 0x3FFFu;
	OBJECT(player)->flags &= ~2u;
	reset_object_combat_state(player);
	OBJECT(player)->animation = 0u;
	boss_active = 0u;
	OBJECT(player + 0x80u)->link &= 0x80FFFFFFu;
	set_object_facing_direction(player);
	rider_spawn_with_facing(player, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_sprite_count, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
	OBJECT(player)->counter = 0u;
	OBJECT(player)->mode = 0u;
	OBJECT(player)->status &= 0x178u;
	OBJECT(player + 0x80u)->x_acceleration &= 0xFFu;
	OBJECT(player)->state = 3u;
	OBJECT(player)->colour_override = 1u;
	horse_rider_reset_animations(player);
}

/* Sets bit 1 of the flags and an x_speed of -0x200 (leftward); once x is negative or below 0xC0 it snaps
   x to 0xC0, sets state 3, resets combat, spawns riders with the direction check and sets the facing bit
   in health. */
void handle_upward_movement(uint32_t object, uint32_t *p_speed_word, uint32_t *p_sub_speed, uint32_t *p_direction, uint32_t *p_animation_state, uint32_t *p_source_data)
{
	uint32_t ignored_5 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t distance_from_origin = 0;

	OBJECT(object)->flags |= 2u;
	OBJECT(object)->x_speed = -0x200;
	*p_speed_word = (*p_speed_word & ~0xFFFFu) | 0x80u;
	if ((int16_t)OBJECT(object)->x < 0)
	{
		if ((uint16_t)*p_speed_word >= 4u)
			OBJECT(object)->x = 0xC0u;
		OBJECT(object)->state = 3u;
		reset_object_combat_state(object);
		spawn_riders_with_direction_check(object, p_speed_word, p_sub_speed, p_direction, p_animation_state, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data, &ignored_5);
		OBJECT(object)->health = (OBJECT(object)->health & 0xFF00u) | 0x10u;
		return;
	}
	*p_speed_word = (*p_speed_word & ~0xFFFFu) | OBJECT(object)->x;
	distance_from_origin = *p_speed_word;
	*p_speed_word = (*p_speed_word & ~0xFFFFu) | (uint16_t)(distance_from_origin - 0xC0u);
	if (distance_from_origin >= 0xC0u)
	{
		return;
	}
	*p_speed_word = (*p_speed_word & ~0xFFFFu) | (uint16_t)(0u - *p_speed_word);
	if ((uint16_t)*p_speed_word >= 4u)
		OBJECT(object)->x = 0xC0u;
	OBJECT(object)->state = 3u;
	reset_object_combat_state(object);
	spawn_riders_with_direction_check(object, p_speed_word, p_sub_speed, p_direction, p_animation_state, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data, &ignored_5);
	OBJECT(object)->health = (OBJECT(object)->health & 0xFF00u) | 0x10u;
}

/* Sets bit 1 of the flags and an x_speed of 0x200 (rightward); once x reaches 0xA0 it snaps x to 0xA0,
   resets combat, spawns riders with flags and sets x_speed 0x180 and counter 0x52. */
void handle_downward_movement(uint32_t object, uint32_t *p_speed_word, uint32_t *p_sub_speed, uint32_t *p_direction, uint32_t *p_animation_state, uint32_t *p_source_data)
{
	uint32_t ignored_5 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t distance_from_origin = 0;

	OBJECT(object)->flags |= 2u;
	OBJECT(object)->x_speed = 0x200;
	if ((int16_t)OBJECT(object)->x < 0)
		return;
	*p_speed_word = (*p_speed_word & ~0xFFFFu) | OBJECT(object)->x;
	distance_from_origin = *p_speed_word;
	*p_speed_word = (*p_speed_word & ~0xFFFFu) | (uint16_t)(distance_from_origin - 0xA0u);
	if (distance_from_origin < 0xA0u)
	{
		return;
	}
	if ((uint16_t)*p_speed_word >= 4u)
		OBJECT(object)->x = 0xA0u;
	reset_object_combat_state(object);
	player_spawn_riders_with_flags(object, p_speed_word, p_sub_speed, p_direction, p_animation_state, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data, &ignored_5);
	OBJECT(object)->health &= 0xFF00u;
	OBJECT(object)->x_speed = 0x180;
	OBJECT(object)->counter = 0x52u;
}

/* Counts down the player rider's timer and spawns a group of riders with a sound effect when it reaches
   one. */
void player_rider_spawn_with_sound(uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_sprite_index, uint32_t *p_sprite_y, uint32_t *p_sprite_data, uint32_t *p_player_rider, uint32_t *p_source_data)
{
	uint32_t ignored_6 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t delay_byte = 0;

	OBJECT(*p_player_rider)->flags |= 2u;
	delay_byte = OBJECT(*p_player_rider)->delay_byte;
	OBJECT(*p_player_rider)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	probe_x_8_15 = *p_x_position;
	update_player_scroll_layer(&ignored, p_y_position, p_sprite_index, p_sprite_y, p_sprite_data, &ignored_2, &ignored_3, p_player_rider, &ignored_4, &ignored_5, p_source_data, &ignored_6);
	player_spawn_group_with_sound(*p_player_rider, p_x_position, p_y_position, p_sprite_index, p_sprite_y, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &ignored_6);
	OBJECT(*p_player_rider)->y_acceleration = -0x40;
	OBJECT(*p_player_rider)->counter = 0x52u;
}

/* Waits for the player rider's timer and then makes it charge or fire without further state changes. */
void player_rider_charge_only(uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_sprite_index, uint32_t *p_sprite_y, uint32_t *p_sprite_data, uint32_t *p_player_rider, uint32_t *p_source_data)
{
	uint32_t ignored_5 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	OBJECT(*p_player_rider)->flags |= 2u;
	if (OBJECT(*p_player_rider)->y_speed >= 0)
		return;
	clamp_object_timer(*p_player_rider);
	probe_x_8_15 = *p_x_position;
	update_player_scroll_layer(p_x_position, p_y_position, p_sprite_index, p_sprite_y, p_sprite_data, &ignored, &ignored_2, p_player_rider, &ignored_3, &ignored_4, p_source_data, &ignored_5);
	if ((OBJECT(*p_player_rider)->terrain_flags & 0x40u) == 0u)
	{
		return;
	}
	horse_rider_charge_or_fire(*p_player_rider, p_x_position, p_y_position, p_sprite_index, p_sprite_y, &ignored_2, &ignored_4, p_source_data);
	OBJECT(*p_player_rider)->counter = 0x53u;
}

/* Decrements the player's countdown and when it reaches one increments the spawn counter and spawns the
   next group. */
void player_incremental_group_spawn(uint32_t player, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_source_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t delay_byte = 0;

	OBJECT(player)->flags |= 2u;
	delay_byte = OBJECT(player)->delay_byte;
	OBJECT(player)->delay_byte = delay_byte - 1u;
	if (delay_byte != 1u)
		return;
	OBJECT(player)->counter++;
	OBJECT(player)->animation = 0u;
	OBJECT(player + 0x80u)->link &= 0x80FFFFFFu;
	OBJECT(player)->mode = 0u;
	OBJECT(player)->status &= 0x9379u;
	rider_spawn_with_facing(player, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_sprite_count, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
}

/* Sets bit 1 of the object's flags byte at offset 2, marking the object as active. */
void set_object_active_flag(uint32_t object)
{
	OBJECT(object)->flags |= 2u;
}

/* Fetches the scroll tile line for the horse rider and sets its direction and size, or adjusts its
   position and advances its state when the scroll wraps. */
void horse_rider_scroll_and_direction(uint32_t horse_rider, uint32_t *p_size_result, uint32_t *p_direction_flags, uint32_t *p_tile_offset, uint32_t *p_tile_position, uint32_t *p_tile_data)
{
	uint32_t tile_wrapped = 0;
	uint32_t ignored = 0, scroll_offset = 0, tile_position = 0;

	OBJECT(horse_rider)->flags |= 2u;
	scroll_offset = 0u;
	tile_position = OBJECT(horse_rider + 0x80u)->tile_position;
	fetch_scroll_line_full_scroll_layer(horse_rider, p_size_result, p_direction_flags, p_tile_offset, p_tile_position, &scroll_offset, &tile_position, &ignored, p_tile_data, &tile_wrapped);
	if (tile_wrapped == 0u)
	{
		*p_direction_flags = (*p_direction_flags & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		*p_size_result = set_object_colour_priority_and_draw_order(*p_direction_flags, horse_rider);
		return;
	}
	OBJECT(horse_rider)->y += tile_position;
	*p_direction_flags = *p_direction_flags & ~0xF0u;
	if ((uint8_t)*p_direction_flags != 1u)
	{
		*p_direction_flags = (*p_direction_flags & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		*p_size_result = set_object_colour_priority_and_draw_order(*p_direction_flags, horse_rider);
		return;
	}
	OBJECT(horse_rider)->delay_byte = ((OBJECT(horse_rider)->kind & 3u) << 3) - 0x70u;
	OBJECT(horse_rider)->x_speed = 0x180;
	OBJECT(horse_rider)->y_speed = 0x180;
	OBJECT(horse_rider)->counter++;
	*p_direction_flags = (*p_direction_flags & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	*p_size_result = set_object_colour_priority_and_draw_order(*p_direction_flags, horse_rider);
}
