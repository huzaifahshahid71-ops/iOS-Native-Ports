/**
 *    Name:        video/screen_commands.c
 *    Description: the commands that draw and clear parts of the screen
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs one screen script command: a command number from 1 up to 23 picks a handler from a table of
   camera, scroll layer, boss and palette commands and calls it, passing axis_value to the two camera
   ones and the palette variables to load_palette_cycle_record; any other number does nothing. */
void dispatch_screen_command(uint8_t command, uint32_t axis_value, uint32_t *p_palette_entry_count, uint32_t *p_palette_entry_pointer)
{
	uint8_t axis_and_sign = 0;
	uint16_t command_index = 0;
	uint32_t command_handler_address = 0;
	uint16_t command_byte = 0;

	command_byte = command & 0xFFu;
	command_index = command_byte;
	if (command_byte == 0u || command_index >= 0x18u)
		skip_camera_command();
	else
	{
		command_handler_address = code_table_04e1fa[command_index & 0x3FFFu];
		script_arguments = command_handler_address;
		switch (command_handler_address)
		{
		case start_push_scroll_drift_ADDRESS:
			start_push_scroll_drift();
			break;
		case clear_push_scroll_mode_ADDRESS:
			clear_push_scroll_mode();
			break;
		case make_layer_b_follow_layer_a_ADDRESS:
			make_layer_b_follow_layer_a();
			break;
		case start_camera_axis_move_ADDRESS:
			start_camera_axis_move(axis_value);
			break;
		case set_camera_axis_table_ADDRESS:
			axis_and_sign = probe_y_0_15 & 0xFFu;
			set_camera_axis_table(axis_and_sign, axis_value);
			break;
		case skip_camera_command_ADDRESS:
			skip_camera_command();
			return;
		case stop_camera_ADDRESS:
			stop_camera();
			break;
		case request_dismount_line_up_ADDRESS:
			request_dismount_line_up();
			break;
		case set_go_prompt_ready_ADDRESS:
			set_go_prompt_ready();
			break;
		case update_scroll_layer_params_ADDRESS:
			update_scroll_layer_params();
			break;
		case request_horse_dismount_ADDRESS:
			request_horse_dismount();
			break;
		case set_boss_active_ADDRESS:
			set_boss_active();
			break;
		case set_layer_scroll_high_flags_ADDRESS:
			set_layer_scroll_high_flags();
			break;
		case clear_layer_a_high_flag_and_layer_b_low_flags_ADDRESS:
			clear_layer_a_high_flag_and_layer_b_low_flags();
			break;
		case request_layer_a_pan_ADDRESS:
			request_layer_a_pan();
			break;
		case clear_forced_redraw_ADDRESS:
			clear_forced_redraw();
			break;
		case load_palette_cycle_record_ADDRESS:
			load_palette_cycle_record(p_palette_entry_count, p_palette_entry_pointer);
			break;
		case set_camera_follow_players_ADDRESS:
			set_camera_follow_players();
			break;
		case clear_camera_follow_players_ADDRESS:
			clear_camera_follow_players();
			break;
		case set_display_flags_ADDRESS:
			set_display_flags();
			break;
		case clear_display_flags_ADDRESS:
			clear_display_flags();
			break;
		case enable_overlay_flag_ADDRESS:
			enable_overlay_flag();
			break;
		case disable_overlay_flag_ADDRESS:
			disable_overlay_flag();
			break;
		case set_camera_stop_pending_ADDRESS:
			set_camera_stop_pending();
			break;
		}
	}
}

/* Sets layer B's x speed and x rate to the same fixed drift of minus half a pixel per frame and turns
   push_scroll_mode on. */
void start_push_scroll_drift(void)
{
	layer_b_speed_x = -0x8000;
	layer_b_rate_x = 0xFFFF8000u;
	push_scroll_mode = 1u;
}

/* Sets push_scroll_mode to zero, so the camera path scrolls again instead of the players pushing the
   screen along. */
void clear_push_scroll_mode(void)
{
	push_scroll_mode = 0u;
}

/* Sets push_scroll_mode to the value that moves layer B along with layer A and sets bit 1 of
   layer_b_scroll_flags (layer B follows layer A). */
void make_layer_b_follow_layer_a(void)
{
	push_scroll_mode = 0x81u;
	layer_b_scroll_flags |= 2u;
}

/* Starts a camera move on layer B unless the scroll flags byte it is given already has bit 0 (rate
   ramping) set: sets push_scroll_mode to 1, sets bit 2 of scroll_direction_flags and
   next_scroll_direction, and loads layer B's rate step and target from the camera table through
   set_camera_axis_table. */
void start_camera_axis_move(uint32_t axis_config)
{
	uint8_t axis_and_sign = 0;

	if ((mem_read8(axis_config) & 1u) != 0u)
	{
		skip_camera_command();
		return;
	}
	push_scroll_mode = 1u;
	scroll_direction_flags |= 4u;
	next_scroll_direction |= 4u;
	axis_and_sign = 3u;
	set_camera_axis_table(axis_and_sign, axis_config);
}

/* Loads one entry of the camera table (a rate step word and a rate target word), chosen by axis_and_sign
   without its low bit, into layer B's rate step and target when the low bit is 1 or layer A's when it is
   0, and sets bit 0 (rate ramping) in the scroll flags byte at the address it is given. */
void set_camera_axis_table(uint8_t axis_and_sign, uint32_t register_address)
{
	uint16_t camera_rate_step = 0, camera_rate_target = 0, camera_rate_target_word = 0;
	uint32_t camera_table_base = 0;
	uint8_t layer_select = 0;

	camera_rate_target = (axis_and_sign & 0xFEu) << 1;
	camera_table_base = camera_rate_step_by_axis_ADDRESS;
	camera_rate_step = camera_rate_step_by_axis[camera_rate_target / 2u];
	camera_rate_target_word = camera_rate_targets[camera_rate_target / 2u];
	layer_select = axis_and_sign & 1u;
	probe_y_0_15 = layer_select;
	if (layer_select != 0u)
	{
		layer_b_rate_step = camera_rate_step;
		layer_b_rate_target = camera_rate_target_word;
	}
	else
	{
		layer_a_rate_step = camera_rate_step;
		layer_a_rate_target = camera_rate_target_word;
	}
	mem_write8(register_address, mem_read8(register_address) | 1u);
	script_arguments = camera_table_base;
	probe_x_8_15 = camera_rate_target_word;
	second_probe_x_0_15 = camera_rate_step;
	skip_camera_command();
}

/* Does nothing: the camera and screen commands' empty step. */
void skip_camera_command(void)
{
}

/* Sets camera_stopped and camera_stop_pending to 1, locking the scroll where it is. */
void stop_camera(void)
{
	camera_stopped = 1u;
	camera_stop_pending = 1u;
}

/* Sets horse_dismount_request to 1: the riding players ride to their places to get off. */
void request_dismount_line_up(void)
{
	horse_dismount_request = 1u;
}

/* Sets go_prompt_ready to 1. */
void set_go_prompt_ready(void)
{
	go_prompt_ready = 1u;
}

/* Writes layer A's x scroll (its high and low bytes) to the tile chip's scroll registers, clears the low
   two bits of one of its control registers, and clears bit 2 (parallax rows) of layer_a_scroll_flags. */
void update_scroll_layer_params(void)
{
	io_write8(TILES_603402, layer_a_scroll_x_high);
	io_write8(TILES_603400, layer_a_scroll_x_low);
	io_write8(TILES_603900, io_read8(TILES_603900) & ~3u);
	layer_a_scroll_flags &= ~4u;
}

/* Sets bit 7 of horse_dismount_request: the players jump off their horses. */
void request_horse_dismount(void)
{
	horse_dismount_request |= 0x80u;
}

/* Sets boss_active to 1, marking the stage's boss as on the screen. */
void set_boss_active(void)
{
	boss_active = 1u;
}

/* Sets bit 7 of both layer_a_scroll_flags and layer_b_scroll_flags. */
void set_layer_scroll_high_flags(void)
{
	layer_a_scroll_flags |= 0x80u;
	layer_b_scroll_flags |= 0x80u;
}

/* Clears bit 7 of layer_a_scroll_flags and clears every bit of layer_b_scroll_flags except bit 7. */
void clear_layer_a_high_flag_and_layer_b_low_flags(void)
{
	layer_a_scroll_flags &= 0x7Fu;
	layer_b_scroll_flags &= 0x80u;
}

/* Sets bit 6 of layer_a_scroll_flags, the pan pending bit of layer A. */
void request_layer_a_pan(void)
{
	layer_a_scroll_flags |= 0x40u;
}

/* Clears bits 0 and 4 of layer_control_flags, the forced redraw bits. */
void clear_forced_redraw(void)
{
	layer_control_flags &= 0xEEu;
}

/* Removes the old palette lookup entries and copies the palette cycle record into the palette RAM banks. */
void load_palette_cycle_record(uint32_t *p_entry_count, uint32_t *p_first_entry)
{
	uint32_t entry_list = 0, ignored = 0, record = 0;

	entry_list = colour_cycles_011c56_ADDRESS;
	*p_first_entry = stop_colour_cycles(entry_list);
	record = palette_record_0107b8_ADDRESS;
	copy_palette_from_record(record, p_entry_count, &ignored, p_first_entry);
}

/* Sets bit 3 of layer_a_scroll_flags, so the camera follows the players. */
void set_camera_follow_players(void)
{
	layer_a_scroll_flags |= 8u;
}

/* Clears bit 3 of layer_a_scroll_flags, so the camera stops following the players. */
void clear_camera_follow_players(void)
{
	layer_a_scroll_flags &= ~8u;
}

/* Sets bit 5 of layer_b_scroll_flags and bits 0 and 4 of layer_control_flags (the forced redraw bits). */
void set_display_flags(void)
{
	layer_b_scroll_flags |= 0x20u;
	layer_control_flags |= 0x11u;
}

/* Clears bit 5 of layer_b_scroll_flags and bits 0 and 4 of layer_control_flags (the forced redraw bits). */
void clear_display_flags(void)
{
	layer_b_scroll_flags &= 0xDFu;
	layer_control_flags &= 0xEEu;
}

/* Sets bit 4 of layer_b_scroll_flags. */
void enable_overlay_flag(void)
{
	layer_b_scroll_flags |= 0x10u;
}

/* Clears bit 4 of layer_b_scroll_flags. */
void disable_overlay_flag(void)
{
	layer_b_scroll_flags &= 0xEFu;
}

/* Starts a screen shake that runs until it is stopped (shake_timer with its bit 7 set, shake_phase 1)
   and queues the sound that goes with it. */
void start_screen_shake_with_sound(void)
{
	uint8_t sound_byte = 0;

	shake_timer = 0x80u;
	shake_phase = 1u;
	sound_byte = 0x54u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Stops the screen shake by clearing shake_timer and shake_phase. */
void stop_screen_shake(void)
{
	shake_timer = 0u;
	shake_phase = 0u;
}
