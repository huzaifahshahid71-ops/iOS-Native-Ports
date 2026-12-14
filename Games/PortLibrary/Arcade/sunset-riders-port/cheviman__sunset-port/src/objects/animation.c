/**
 *    Name:        objects/animation.c
 *    Description: the objects' animations and their commands
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the animation phase action selected by the phase code on the object, then clears the object's
   word at offset 0x40. */
void run_animation_phase_action(uint16_t phase_action, uint32_t object, uint32_t *p_sound_number, uint32_t *p_next_object)
{
	switch (phase_action)
	{
	case 0:
		apply_animation_phase(object);
		break;
	case 4:
		*p_sound_number = play_phase_sound_and_advance(*p_sound_number, object);
		break;
	case 8:
		*p_next_object = transition_object_animation(object);
		break;
	case 12:
		stop_object_animation(object);
		break;
	case 16:
		countdown_object_timer(object);
		break;
	}
	OBJECT(object)->link &= 0xFFFFu;
}

/* Reads the object's position index from the top byte of link: with none it just shows animation 3;
   while animation_phase_skip is set it advances its state with a timer of 4; otherwise it shows the
   object and its next part at the table position for its status, starts animation 2 and advances its
   state with a timer of 1 when link bit 4 is newly set. */
void apply_animation_phase(uint32_t object)
{
	uint16_t angle = 0, link_flags = 0, palette_index = 0, sprite_offset = 0, status = 0;
	uint32_t sprite_base_offset = 0;
	uint8_t new_link_bit_four = 0;

	angle = (uint8_t)(OBJECT(object)->link >> 24u) & 0xFu;
	OBJECT(object)->angle = angle;
	if (angle == 0u)
	{
		OBJECT(object)->animations = TABLE32(animation_bases_0078b6, (uint32_t)(int16_t)(OBJECT(object)->status << 2));
		OBJECT(object)->animation = 3u;
		OBJECT(object)->animation_flags = 0u;
		probe_tile_kind_0_15 = angle;
		return;
	}
	if (animation_phase_skip != 0u)
	{
		OBJECT(object)->state++;
		OBJECT(object)->timer = 4u;
		probe_tile_kind_0_15 = angle;
		return;
	}
	OBJECT(object)->flags |= 0x80u;
	OBJECT(object + 0x80u)->flags |= 0x80u;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object + 0x80u)->draw_order = 0x40u;
	status = OBJECT(object)->status;
	sprite_base_offset = TABLE32(appear_position_tables, (uint32_t)(int16_t)(status << 2));
	sprite_offset = object_appear_position_index[angle] << 2;
	OBJECT(object)->x = OBJECT_POSITION(sprite_base_offset + (sprite_offset / 4u) * 0x4u)->x;
	OBJECT(object)->y = OBJECT_POSITION(sprite_base_offset + (sprite_offset / 4u) * 0x4u)->y;
	OBJECT(object)->scale = 0x20u;
	OBJECT(object + 0x80u)->scale = 0x20u;
	palette_index = OBJECT(object)->speed;
	OBJECT(object)->colour_override = TABLE8(object_colour_override_by_speed, (uint32_t)(int16_t)palette_index);
	OBJECT(object + 0x80u)->colour_override = TABLE8(object_colour_override_by_speed, (uint32_t)(int16_t)palette_index);
	OBJECT(object)->animations = TABLE32(animation_bases_0078b6, (uint32_t)(int16_t)(status << 2));
	OBJECT(object)->animation = 2u;
	OBJECT(object)->animation_flags = 0u;
	link_flags = (uint8_t)(OBJECT(object)->link >> 24u);
	link_flags = link_flags ^ (uint8_t)(OBJECT(object)->link >> 16u);
	link_flags = link_flags & (uint8_t)(OBJECT(object)->link >> 16u);
	new_link_bit_four = link_flags & 0x10u;
	probe_tile_kind_0_15 = new_link_bit_four;
	if (new_link_bit_four != 0u)
	{
		OBJECT(object)->state++;
		OBJECT(object)->timer = 1u;
	}
	probe_x_8_15 = status;
	second_probe_x_0_15 = palette_index & 0xFF00u;
}

/* Counts the object's timer down and, when it ends, takes its position index from the link bytes
   (keeping the old angle when there is none), stores the mapped value in angle, plays the sound a table
   gives for its speed and advances its state. */
uint32_t play_phase_sound_and_advance(uint32_t fallback_sound, uint32_t object)
{
	uint8_t sound_byte = 0;
	uint32_t link_bits_both = 0;
	uint8_t timer = 0, position_index = 0;

	timer = OBJECT(object)->timer;
	OBJECT(object)->timer = timer - 1u;
	if (timer != 1u)
		return fallback_sound;
	link_bits_both = (uint8_t)(OBJECT(object)->link >> 24u);
	link_bits_both = link_bits_both & (uint8_t)(OBJECT(object)->link >> 16u);
	position_index = link_bits_both & 0xFu;
	fallback_sound = position_index;
	probe_tile_kind_0_15 = fallback_sound;
	if (position_index == 0u)
	{
		fallback_sound = OBJECT(object)->angle;
		probe_tile_kind_0_15 = fallback_sound;
	}
	OBJECT(object)->angle = fallback_sound;
	OBJECT(object)->angle = object_appear_position_index[fallback_sound];
	sound_byte = TABLE16(object_phase_sound_pairs, (uint32_t)(int16_t)(OBJECT(object)->speed << 1));
	queue_or_play_sound(sound_byte, 0u);
	OBJECT(object)->state++;
	return fallback_sound;
}

/* Transitions the object to its next animation state by selecting sprite offsets and animation bases
   from lookup tables, returning the related object address. */
uint32_t transition_object_animation(uint32_t object)
{
	uint16_t angle_table_offset = 0, colour_palette_index = 0, position_table_offset = 0, scale_table_index = 0, scale_table_index_from_angle = 0, speed = 0, status = 0, table_index = 0;
	uint32_t object_2 = 0, object_position = 0, position_table = 0;

	object_2 = 0x180000u + (int16_t)(OBJECT(object)->angle << 8);
	if (OBJECT(object_2)->countdown_byte == 0u)
	{
		OBJECT(object)->state++;
		OBJECT(object)->flags |= 0x80u;
		OBJECT(object + 0x80u)->flags |= 0x80u;
		OBJECT(object)->draw_order = 0x20u;
		OBJECT(object + 0x80u)->draw_order = 0x20u;
		status = OBJECT(object)->status;
		object_position = TABLE32(transition_position_tables, (uint32_t)(int16_t)(status << 2));
		position_table_offset = OBJECT(object)->angle << 2;
		OBJECT(object)->x = OBJECT_POSITION(object_position + (position_table_offset / 4u) * 0x4u)->x;
		OBJECT(object)->y = OBJECT_POSITION(object_position + (position_table_offset / 4u) * 0x4u)->y;
		scale_table_index_from_angle = horse_rider_status_by_angle[OBJECT(object)->angle];
		OBJECT(object)->scale = object_transition_scale_by_index[scale_table_index_from_angle];
		OBJECT(object + 0x80u)->scale = object_transition_scale_by_index[scale_table_index_from_angle];
		speed = OBJECT(object)->speed;
		OBJECT(object)->colour_override = TABLE8(object_colour_override_by_speed, (uint32_t)(int16_t)speed);
		OBJECT(object + 0x80u)->colour_override = TABLE8(object_colour_override_by_speed, (uint32_t)(int16_t)speed);
		OBJECT(object)->animations = TABLE32(animation_bases_0078b6, (uint32_t)(int16_t)(status << 2));
		OBJECT(object)->animation = 1u;
		OBJECT(object)->animation_flags = 0u;
		probe_x_8_15 = status;
		second_probe_x_0_15 = speed & 0xFF00u;
		return object_2;
	}
	OBJECT(object)->state++;
	OBJECT(object)->flags |= 0x80u;
	OBJECT(object + 0x80u)->flags &= 0x7Fu;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object + 0x80u)->draw_order = 0x40u;
	angle_table_offset = OBJECT(object)->angle << 2;
	OBJECT(object)->x = object_transition_x_by_angle[angle_table_offset / 2u];
	OBJECT(object)->y = transition_object_y_by_angle[angle_table_offset / 2u];
	table_index = horse_rider_status_by_angle[OBJECT(object)->angle];
	OBJECT(object)->scale = object_transition_scale_by_index[table_index];
	OBJECT(object + 0x80u)->scale = object_transition_scale_by_index[table_index];
	colour_palette_index = OBJECT(object)->speed;
	OBJECT(object)->colour_override = TABLE8(object_colour_override_by_speed, (uint32_t)(int16_t)colour_palette_index);
	OBJECT(object + 0x80u)->colour_override = TABLE8(object_colour_override_by_speed, (uint32_t)(int16_t)colour_palette_index);
	status = OBJECT(object)->status;
	scale_table_index = (uint16_t)(status << 2);
	OBJECT(object)->animations = TABLE32(animation_bases_0078b6, (uint32_t)(int16_t)scale_table_index);
	OBJECT(object)->animation = 0u;
	OBJECT(object)->animation_flags = 0u;
	position_table = TABLE32(bonus_hit_counters, (uint32_t)(int16_t)scale_table_index);
	BONUS_HIT_COUNTER(position_table)->hits++;
	OBJECT(TABLE32(object_by_status, (uint32_t)(int16_t)scale_table_index))->state = 2u;
	OBJECT(object_2)->state = 0xFFu;
	OBJECT(object_2)->countdown_byte = 0u;
	probe_x_8_15 = status;
	second_probe_x_0_15 = colour_palette_index & 0xFF00u;
	return object_2;
}

/* When the object's animation has finished, hides it and its next part (flags bit 7), clears its
   animations pointer, advances its state and sets its timer to 1. */
void stop_object_animation(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->flags &= 0x7Fu;
		OBJECT(object + 0x80u)->flags &= 0x7Fu;
		OBJECT(object)->animations &= 0xFFFF0000u;
		OBJECT(object)->animations &= 0xFFFFu;
		OBJECT(object)->state++;
		OBJECT(object)->timer = 1u;
	}
}

/* Counts the object's timer down and sets its state back to 0 when it runs out. */
void countdown_object_timer(uint32_t object)
{
	uint8_t timer = 0;

	timer = OBJECT(object)->timer;
	OBJECT(object)->timer = timer - 1u;
	if (timer == 1u)
		OBJECT(object)->state = 0u;
}

/* Dispatches an object command: 0 loads the object's record, 4 does nothing. */
void dispatch_object_command(uint16_t command, uint32_t object)
{
	switch (command)
	{
	case 0:
		load_object_record(object);
		return;
	case 4:
		empty_object_command();
		return;
	}
}

/* Takes the record for the object's status from a table, sets one part, copies the record's draw order,
   x, y and animations pointer into the object and advances its state. */
void load_object_record(uint32_t object)
{
	uint32_t record_pointer = 0;

	record_pointer = TABLE32(base_records_007dea, (uint32_t)(int16_t)(OBJECT(object)->status << 2));
	OBJECT(object)->parts = 1u;
	OBJECT(object)->draw_order = mem_read16(record_pointer);
	record_pointer += 2u;
	OBJECT(object)->x = mem_read16(record_pointer);
	record_pointer += 2u;
	OBJECT(object)->y = mem_read16(record_pointer);
	OBJECT(object)->animations = mem_read32(record_pointer + 2u);
	OBJECT(object)->state++;
}

/* Does nothing: an empty command handler (a bare return). */
void empty_object_command(void)
{
}

/* Dispatches an object event, initializing the object's default state, updating its state, or running a
   sub-action depending on the event value. */
void dispatch_object_event(uint16_t event, uint32_t object)
{
	switch (event)
	{
	case 0:
		init_object_default_state(object);
		return;
	case 4:
		empty_object_event();
		return;
	case 8:
		clear_object_offset_two(object);
		return;
	}
}

/* Places the object at x 0x100, y 0x68 with draw_order 0x40 on it and its next part, points its
   animations at a fixed table, sets sprite_mirror to 1 and advances its state. */
void init_object_default_state(uint32_t object)
{
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object + 0x80u)->draw_order = 0x40u;
	OBJECT(object)->x = 0x100u;
	OBJECT(object)->y = 0x68u;
	OBJECT(object)->animations = animation_table_00801c_ADDRESS + 0x4u;
	OBJECT(object)->sprite_mirror = 1u;
	OBJECT(object)->state++;
}

/* Does nothing: an empty event handler (a bare return). */
void empty_object_event(void)
{
}

/* Writes zero to the word at offset two of the object, clearing it. */
void clear_object_offset_two(uint32_t object)
{
	OBJECT(object)->flags = 0u;
	OBJECT(object)->contact_mask = 0u;
}
