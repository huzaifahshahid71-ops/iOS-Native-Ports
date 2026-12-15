/**
 *    Name:        bosses/dialog.c
 *    Description: the bosses' lines and the explosions of their defeat
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the explosion animation frame based on whether the explosion type is two, and advances the
   animation counter. */
void set_explosion_state(uint32_t object)
{
	if ((uint8_t)OBJECT(object)->link != 2u)
	{
		OBJECT(object)->animation = 0x16u;
		OBJECT(object)->state += 2u;
	}
	else
	{
		OBJECT(object)->animation = 0x17u;
		OBJECT(object)->wait = 0x40u;
	}
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->state++;
}

/* Counts down the object's wait timer; when it runs out, sets its delay timer to 0x2D0, clears the
   countdown byte and advances the state. */
void update_explosion_duration(uint32_t object)
{
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(object)->delay = 0x2D0u;
		OBJECT(object)->countdown &= 0xFF00u;
		OBJECT(object)->state++;
	}
}

/* Steps through the boss's scripted dialog, playing a sound and showing secret text before moving to the
   next step. */
void advance_boss_dialog_step(uint32_t boss)
{
	uint32_t carry = 0;
	uint8_t countdown = 0, sound_byte = 0;
	uint32_t data_pointer = 0, entry_table = 0, ignored = 0;
	uint8_t wait = 0;
	uint16_t delay = 0;

	countdown = (uint8_t)OBJECT(boss)->countdown;
	carry = countdown == 0u;
	if (countdown == 1u)
	{
		if (OBJECT(boss)->delay == 0x258u)
			boss_encounter_state = 2u;
		delay = OBJECT(boss)->delay;
		OBJECT(boss)->delay = delay - 1u;
		if (delay != 1u)
		{
			end_boss_dialog_step_noop();
			return;
		}
		OBJECT(boss)->animation = 0x16u;
		OBJECT(boss)->animation_flags = 0u;
		OBJECT(boss)->wait = 0x40u;
		OBJECT(boss)->countdown = (OBJECT(boss)->countdown & 0xFF00u) | ((uint8_t)OBJECT(boss)->countdown + 1u & 0xFFu);
		OBJECT(boss)->counter++;
		return;
	}
	if (carry == 0u)
	{
		wait = OBJECT(boss)->wait;
		OBJECT(boss)->wait = wait - 1u;
		if (wait != 1u)
		{
			end_boss_dialog_step_noop();
			return;
		}
		entry_table = rose_secret_text_ADDRESS;
		erase_text_entry(entry_table);
		boss_helper_count++;
		OBJECT(boss)->state++;
		end_boss_dialog_step_noop();
		return;
	}
	OBJECT(boss)->animation = 0x15u;
	OBJECT(boss)->animation_flags = 0u;
	sound_byte = 0x49u;
	queue_or_play_sound(sound_byte, 0u);
	OBJECT(boss)->countdown = (OBJECT(boss)->countdown & 0xFF00u) | ((uint8_t)OBJECT(boss)->countdown + 1u & 0xFFu);
	data_pointer = rose_secret_text_ADDRESS;
	draw_text_entry(&ignored, &data_pointer);
}

/* Empty function that does nothing; the dialog step calls it when it has nothing more to do. */
void end_boss_dialog_step_noop(void)
{
}

/* Dispatches the object's state index through the handler table to run the matching state action. */
void run_state_handler(uint32_t tile_number, uint16_t state_index, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_state_value, uint32_t *p_sprite_flags)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_48_states, 0x14u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case initialise_rider_from_table_ADDRESS:
		initialise_rider_from_table(tile_number, object, p_collision_tile, p_y_distance, p_state_value, p_sprite_flags);
		break;
	case reset_explosion_if_needed_ADDRESS:
		reset_explosion_if_needed(object);
		break;
	case set_explosion_position_ADDRESS:
		set_explosion_position(object);
		break;
	case land_object_at_saved_height_ADDRESS:
		land_object_at_saved_height(object);
		break;
	case finish_train_car_animation_ADDRESS:
		finish_train_car_animation(object);
		break;
	case check_train_car_active_ADDRESS:
		check_train_car_active(object);
		break;
	case skip_state_handler_noop_ADDRESS:
		skip_state_handler_noop();
		break;
	}
}

/* Loads the rider's object data from the ROM table, updates map collision direction, sets initial facing
   and movement flags, and increments the spawn counter. */
void initialise_rider_from_table(uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_flags, uint32_t *p_sprite_flags)
{
	uint8_t angle = 0;
	uint16_t sprite_flags = 0;
	uint32_t collision_direction = 0, data_pointer = 0, ignored = 0;

	OBJECT(rider)->animations = common_type_minus_3_first_animation_ADDRESS;
	data_pointer = type_minus_48_parts_ADDRESS;
	load_object_data_from_table(rider, p_collision_tile, &ignored, &data_pointer);
	collision_direction = 0u;
	fetch_x_offset_0_7 = 0u;
	sprite_flags = 0xFFEBu;
	set_part_priorities_from_map_tile(tile_number, sprite_flags, rider, p_collision_tile, p_y_distance, &collision_direction, p_sprite_flags);
	OBJECT(rider)->draw_order = 1u;
	OBJECT(rider + 0x80u)->draw_order = 1u;
	OBJECT(rider)->y += 4u;
	angle = 0x40u;
	if (OBJECT(rider)->x >= 0x120u)
		angle = 0xC0u;
	OBJECT(rider)->angle = angle;
	OBJECT(rider + 0x80u)->angle = angle;
	OBJECT(rider)->animation = 0x18u;
	OBJECT(rider)->state++;
	*p_collision_flags = (*p_collision_flags & 0xFFFF0000u) | (collision_direction & 0xFFFFu);
}

/* When boss_death_cleanup is set or the object's link flag byte is set, clears that flag and the combat
   byte and sets the object's state to 0xFF. */
void reset_explosion_if_needed(uint32_t object)
{
	if (boss_death_cleanup != 0u || (uint8_t)(OBJECT(object)->link >> 8u) != 0u)
	{
		OBJECT(object)->link &= 0xFFFF00FFu;
		OBJECT(object)->combat = 0u;
		OBJECT(object)->state = 0xFFu;
	}
}

/* Launches the object upward with y_speed 0x380 and y_acceleration of -0x40, starts animation 0x19, adds
   12 to y, saves that y in the high word of link as the height to come back to and steps the state back
   by one. */
void set_explosion_position(uint32_t object)
{
	OBJECT(object)->y_acceleration = -0x40;
	OBJECT(object)->y_speed = 0x380;
	OBJECT(object)->animation = 0x19u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->y += 0xCu;
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFu) | ((OBJECT(object)->y & 0xFFFFu) << 16u);
	OBJECT(object)->state--;
}

/* Ends the object's jump when its y has come back to the height saved in the high word of link: snaps y
   to it, zeroes y_acceleration and y_speed, clears bit 2 of animation_flags and steps the state back by
   one. */
void land_object_at_saved_height(uint32_t object)
{
	uint16_t link = 0;

	link = (uint16_t)(OBJECT(object)->link >> 16u);
	if (OBJECT(object)->y <= link)
	{
		OBJECT(object)->y = link;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object)->state--;
	}
}

/* Once bit 2 of animation_flags is set, steps the state back by one; when boss_death_cleanup is set it
   also deactivates the train car, otherwise it clears bit 7 of flags on the car and on its next slot. */
void finish_train_car_animation(uint32_t train_car)
{
	if ((OBJECT(train_car)->animation_flags & 4u) == 0u)
		return;
	if (boss_death_cleanup != 0u)
	{
		OBJECT(train_car)->state--;
		deactivate_train_car(train_car);
		return;
	}
	OBJECT(train_car)->flags &= 0x7Fu;
	OBJECT(train_car + 0x80u)->flags &= 0x7Fu;
	OBJECT(train_car)->state--;
}

/* Deactivates the train car when its link flag byte is set; when the byte is clear it does nothing. */
void check_train_car_active(uint32_t train_car)
{
	if ((uint8_t)(OBJECT(train_car)->link >> 8u) == 0u)
	{
		skip_state_handler_noop();
		return;
	}
	deactivate_train_car(train_car);
}

/* Deactivates a train car by reversing its direction, setting sprite flags, disabling it, and
   decrementing the step counter. */
void deactivate_train_car(uint32_t object)
{
	uint8_t angle = 0;
	uint16_t x_speed = 0;

	OBJECT(object)->animation = 0x13u;
	OBJECT(object)->animation_flags = 0u;
	x_speed = 0xFF00u;
	angle = 0xC0u;
	if (OBJECT(object)->x >= 0x120u)
	{
		x_speed = (uint16_t)(0u - x_speed);
		angle = 0x40u;
	}
	OBJECT(object)->x_speed = x_speed;
	OBJECT(object)->angle = angle;
	OBJECT(object + 0x80u)->angle = angle;
	OBJECT(object)->flags |= 0x80u;
	OBJECT(object + 0x80u)->flags |= 0x80u;
	OBJECT(object)->link &= 0xFFFF00FFu;
	OBJECT(object)->state--;
	probe_y_0_15 = angle;
	skip_state_handler_noop();
}

/* Empty function that does nothing. */
void skip_state_handler_noop(void)
{
}

/* Unused: Decrements the object's active flag at offset 0x42 and calls the stream handler toggle for
   that object. */
void decrement_flag_and_mirror_object_facing(uint32_t object)
{
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFF00FFu) | (((uint8_t)(OBJECT(object)->link >> 8u) - 1u & 0xFFu) << 8u);
	frame_command_turn_three_parts_around(0u, object);
}

/* Toggles bit 7 of the object's angle and writes the result to the angle of that object and of the two
   objects after it, returning it. */
uint32_t frame_command_turn_three_parts_around(uint32_t stream_value, uint32_t object)
{
	stream_value = (stream_value & ~0xFFu) | OBJECT(object)->angle;
	stream_value = stream_value ^ 0x80u;
	OBJECT(object)->angle = stream_value;
	OBJECT(object + 0x80u)->angle = stream_value;
	OBJECT(object + 0x100u)->angle = stream_value;
	return stream_value;
}

/* Dispatches the effect object's step code to spawn an explosion, sync or update the boss dialog, tick
   its countdown, or clear the secondary stream state. */
uint32_t dispatch_effect_step(uint32_t return_value, uint16_t step_code, uint32_t object)
{
	switch (step_code)
	{
	case 0:
		return init_explosion_effect(object);
	case 4:
		sync_boss_sprite_position(object);
		return return_value;
	case 8:
		update_boss_dialog_animation(object);
		return return_value;
	case 12:
		advance_effect_countdown(object);
		return return_value;
	case 16:
		skip_effect_state_noop();
		return return_value;
	}
	unreachable();
}

/* Initializes an explosion effect with sprite type 8, sets its position and speed, marks it as the
   active explosion, and increments its step counter. */
uint32_t init_explosion_effect(uint32_t object)
{
	uint32_t animation_data_size = 0, data_pointer = 0, ignored = 0;

	OBJECT(object)->animations = chief_scalpem_first_animation_ADDRESS;
	OBJECT(object)->mirrored = 1u;
	data_pointer = type_minus_66_parts_ADDRESS;
	load_object_data_from_table(object, &animation_data_size, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 8u;
	OBJECT(object + 0x80u)->draw_order = 8u;
	OBJECT(object + 0x100u)->draw_order = 8u;
	OBJECT(object + 0x180u)->draw_order = 8u;
	OBJECT(object)->animation = 0xCu;
	OBJECT(object)->x = PAST_RIGHT(0x10);
	OBJECT(object)->y = 0x38u;
	OBJECT(object)->x_speed = -0x180;
	featured_object = object;
	OBJECT(object)->state++;
	OBJECT(object)->wait = 3u;
	return animation_data_size;
}

/* Plays the boss dialog lines, then syncs the boss's position and sprite slot to a shared reference
   object and advances its animation step. */
void sync_boss_sprite_position(uint32_t boss)
{
	uint32_t ignored = 0;
	uint8_t animation_frame = 0;
	uint32_t reference_object = 0, sprite_slot = 0;

	play_boss_dialog_lines(boss);
	reference_object = shared_object;
	nearby_player = reference_object;
	if ((uint16_t)(OBJECT(boss)->x - OBJECT(reference_object)->x + 2u) >= 5u)
		return;
	OBJECT(boss)->x = OBJECT(reference_object)->x;
	OBJECT(boss)->mirrored = OBJECT(reference_object)->mirrored;
	OBJECT(boss)->x_speed = 0;
	find_idle_sprite_slot(&sprite_slot, &ignored);
	nearby_player = sprite_slot;
	animation_frame = 0xAu;
	probe_y_0_15 = 0xAu;
	if (OBJECT(boss)->x < OBJECT(nearby_player)->x)
	{
		animation_frame++;
		probe_y_0_15 = animation_frame;
	}
	OBJECT(boss)->animation = animation_frame;
	OBJECT(boss)->link = (OBJECT(boss)->link & 0xFFFFFFu) | ((animation_frame & 0xFFu) << 24u);
	OBJECT(boss)->animation_flags = 0u;
	OBJECT(boss)->state++;
}

/* Plays the boss dialog lines; once all lines are played (wait goes negative), clears bit 2 of
   animation_flags of the object three slots on and advances the state. */
void update_boss_dialog_animation(uint32_t boss)
{
	play_boss_dialog_lines(boss);
	if ((int8_t)OBJECT(boss)->wait < 0)
	{
		OBJECT(boss + 0x180u)->animation_flags &= ~4u;
		OBJECT(boss)->state++;
		return;
	}
}

/* Plays a sequence of dialog sounds from a table, counting down a delay between each line. */
void play_boss_dialog_lines(uint32_t boss)
{
	uint8_t sound = 0;
	uint32_t dialog_line_entry = 0;
	uint32_t stack = 0;
	uint8_t action_time_byte = 0;

	if (OBJECT(boss)->action_time_byte != 0u)
	{
		action_time_byte = OBJECT(boss)->action_time_byte;
		OBJECT(boss)->action_time_byte = action_time_byte - 1u;
		if (action_time_byte == 1u)
		{
			if ((int8_t)OBJECT(boss)->wait >= 0)
			{
				dialog_line_entry = 0x26B17u + (int16_t)((int8_t)OBJECT(boss)->wait * 0xCu);
				OBJECT(boss)->action_time_byte = BOSS_DIALOG_LINE(dialog_line_entry)->time;
				dialog_line_entry++;
				sound = BOSS_DIALOG_LINE(dialog_line_entry - 0x1u)->sound;
				stack = dialog_line_entry + 2u;
				queue_or_play_sound(sound, 0u);
				script_arguments = stack;
				OBJECT(boss)->wait--;
			}
		}
		return;
	}
	if ((int8_t)OBJECT(boss)->wait >= 0)
	{
		dialog_line_entry = 0x26B17u + (int16_t)((int8_t)OBJECT(boss)->wait * 0xCu);
		OBJECT(boss)->action_time_byte = BOSS_DIALOG_LINE(dialog_line_entry)->time;
		dialog_line_entry++;
		sound = BOSS_DIALOG_LINE(dialog_line_entry - 0x1u)->sound;
		stack = dialog_line_entry + 2u;
		queue_or_play_sound(sound, 0u);
		script_arguments = stack;
		OBJECT(boss)->wait--;
	}
}

/* Counts down the object's action_time_byte; when it runs out, restores the animation saved in the top
   byte of link, clears animation_flags and advances the state. */
void advance_effect_countdown(uint32_t object)
{
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(object)->action_time_byte;
	OBJECT(object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte != 1u)
		return;
	OBJECT(object)->animation = (uint8_t)(OBJECT(object)->link >> 24u);
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->state++;
	skip_effect_state_noop();
}

/* Empty function that does nothing. */
void skip_effect_state_noop(void)
{
}
