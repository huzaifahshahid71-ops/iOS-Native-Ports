/**
 *    Name:        scenes/bonus_stage.c
 *    Description: the bonus stage
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Initializes the bonus stage by building the palette lookup table, setting layer priorities, resetting
   scroll and stage state, setting up wave spawns, and playing the bonus stage sound. */
void init_bonus_stage(void)
{
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0;

	if (jobs_pending == 0u)
	{
		scene_step++;
		entry_list = colour_cycles_010da4_ADDRESS;
		start_colour_cycles(entry_list);
		start_stage_colour_cycles();
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		io_write8(PRIORITY_5C070B, 0x26u);
		board_output &= 0xFu;
		io_write8(IO_1C0301, board_output);
		init_scroll_state(&ignored, &ignored_2);
		reset_scroll_and_stage_state();
		setup_wave_spawn_table();
		play_stage_music();
	}
}

/* Triggers the camera event and advances scene_step once stage_intro_active is 0. */
void advance_camera_after_event(void)
{
	trigger_camera_event();
	if (stage_intro_active == 0u)
		scene_step++;
}

/* Draws the score digit row, loads the waveform data and writes a start value into the wave buffer (with
   a short scene_timer while a game is on, a long scene_timeout otherwise), then advances game_scene and
   resets scene_step and scene_substep. */
void start_waveform_sequence(void)
{
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	draw_all_player_statuses(&ignored, &ignored_2, &ignored_3, &ignored_4);
	load_waveform_data();
	if (game_on != 0u)
	{
		value = 0xF43u;
		enqueue_job_word(value);
		scene_timer = 0x60u;
	}
	else
	{
		value = 0xF49u;
		enqueue_job_word(value);
		scene_timer = 0u;
		scene_timeout = 0x3840u;
	}
	game_scene++;
	scene_step = 0u;
	scene_substep = 0u;
}

/* Loads a waveform table from program ROM into the sound buffer for the sound CPU. */
void load_waveform_data(void)
{
	uint32_t wave_table = 0;

	wave_table = queued_words_004ffe_ADDRESS;
	enqueue_job_words_from_table(wave_table);
}

/* When game_on is set, looks up the music number for stage_number in a table, stores it in stage_music
   and plays it. */
void play_stage_music(void)
{
	uint8_t sound_number = 0, stage_music_number = 0;

	sound_number = stage_number;
	if (game_on != 0u)
	{
		stage_music_number = TABLE16(stage_music_number_pairs, (uint32_t)(int16_t)((uint32_t)(int8_t)sound_number << 1));
		stage_music = stage_music_number;
		queue_or_play_sound(stage_music_number, 0u);
		return;
	}
}

/* Clears the display RAM and test patterns, turns game_on and gameplay_started off, removes the players
   and sets game_mode to 1 with mode_step 7, resetting game_scene, scene_step and scene_substep to 0. */
void stop_bonus_stage(void)
{
	clear_all_display_ram();
	game_on = 0u;
	reset_players_and_stage_state();
	gameplay_started = 0u;
	players_playing = 0u;
	game_mode = 1u;
	mode_step = (mode_step & 0xFF00u) | 0x7u;
	game_scene = 0u;
	scene_step = 0u;
	scene_substep = 0u;
}

/* Dispatches the bonus stage phase: runs the phase step, increments the frame counter, handles the wave
   state transition, or checks for a wave timeout. */
void run_bonus_stage_phase_dispatch(void)
{
	switch (scene_step)
	{
	case 0:
		run_bonus_stage_phase();
		return;
	case 1:
		increment_frame_counter_four();
		return;
	case 2:
		handle_wave_state_transition();
		return;
	case 3:
		check_wave_timeout();
		return;
	}
}

/* Runs the bonus stage phase step chosen by the phase counter, from first frame setup through wave state
   to block transitions and reset. */
void run_bonus_stage_phase(void)
{
	switch (scene_substep)
	{
	case 0:
		begin_bonus_stage_first_frame();
		return;
	case 1:
		setup_first_display_block();
		return;
	case 2:
		run_wave_state_step();
		return;
	case 3:
		advance_to_next_block();
		return;
	case 4:
		setup_second_display_block();
		return;
	case 5:
		reset_frame_and_clear_state();
		return;
	}
}

/* Once jobs_pending is 0, advances scene_substep, clears the display RAM, queues a job and writes 7 into
   the wave buffer. */
void begin_bonus_stage_first_frame(void)
{
	uint16_t value = 0;

	if (jobs_pending == 0u)
	{
		scene_substep++;
		clear_all_display_ram();
		jobs_pending++;
		value = 7u;
		enqueue_job_word(value);
	}
}

/* Once jobs_pending is 0, advances scene_substep, clears scene_subsubstep, sets the layer priorities and
   board output, resets the scroll state and copies the palette from the first palette record. */
void setup_first_display_block(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (jobs_pending == 0u)
	{
		scene_substep++;
		scene_subsubstep = 0u;
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		io_write8(PRIORITY_5C070B, 0x26u);
		board_output &= 0xFu;
		io_write8(IO_1C0301, board_output);
		init_scroll_state(&ignored, &ignored_2);
		record = palette_record_00e056_ADDRESS;
		copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
	}
}

/* When boss_helper_count is non-zero and any player presses the 0x10 button, plays sound 0 and advances
   scene_substep; otherwise dispatches scene_subsubstep to the display steps (wave cues, palette cycles,
   text lines, stage wave handlers), then updates the scroll accumulators and active sprite objects. */
void run_wave_state_step(void)
{
	uint8_t player_input_mask = 0, sound_byte = 0;

	if (boss_helper_count != 0u)
	{
		player_input_mask = 0x10u;
		if ((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons & 0x10u) != 0u || (CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(1))->buttons & player_input_mask) != 0u || (CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(2))->buttons & player_input_mask) != 0u || (CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(3))->buttons & player_input_mask) != 0u)
		{
			sound_byte = 0u;
			play_sound_if_enabled(sound_byte, 0u);
			scene_substep++;
			return;
		}
	}
	switch (scene_subsubstep)
	{
	case 0:
		play_stage_start_cue();
		break;
	case 1:
	case 8:
	case 20:
		append_wave_stop_command();
		break;
	case 2:
	case 9:
	case 21:
		clear_frame_transition_flag();
		break;
	case 3:
	case 10:
	case 22:
		advance_palette_wave();
		break;
	case 4:
	case 11:
	case 23:
		play_wave_sound_command();
		break;
	case 5:
		apply_wave_fade_palette();
		break;
	case 6:
		flush_wave_sprite_ram();
		break;
	case 7:
		finish_wave_colour_cycle();
		break;
	case 12:
		start_wave_colour_cycle();
		break;
	case 13:
		advance_display_list_countdown();
		break;
	case 14:
		update_text_scroll_position();
		break;
	case 15:
		advance_wave_text_display();
		break;
	case 16:
		wait_for_text_palette_fade();
		break;
	case 17:
		advance_wave_palette_display();
		break;
	case 18:
		erase_text_and_start_next();
		break;
	case 19:
		advance_wave_fade_display();
		break;
	case 24:
		init_wave_display();
		break;
	case 25:
		run_stage_wave_handler();
		break;
	case 26:
		tick_wave_scroll_sequence();
		break;
	case 27:
		run_stage_wave_handler_alt();
		break;
	case 28:
		tick_wave_wait_clear();
		break;
	case 29:
		update_wave_sprite_scroll();
		break;
	}
	update_scroll_accumulators();
	update_active_sprite_objects();
}

/* Advances the frame counter, marks the first block as done, pushes a wave-buffer marker, and clears all
   display RAM. */
void advance_to_next_block(void)
{
	uint16_t value = 0;

	scene_substep++;
	jobs_pending++;
	value = 7u;
	enqueue_job_word(value);
	clear_all_display_ram();
}

/* Once jobs_pending is 0, advances scene_substep, clears screen_flash_timer, sets the layer priorities
   and board output, resets the scroll state and copies the palette from the second palette record. */
void setup_second_display_block(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (jobs_pending == 0u)
	{
		scene_substep++;
		screen_flash_timer = 0u;
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		io_write8(PRIORITY_5C070B, 0x26u);
		board_output &= 0xFu;
		io_write8(IO_1C0301, board_output);
		init_scroll_state(&ignored, &ignored_2);
		record = palette_record_00d1aa_ADDRESS;
		copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
	}
}

/* Increments the global frame counter and clears the eight following state bytes to zero. */
void reset_frame_and_clear_state(void)
{
	scene_step++;
	step_timer = 0u;
	scene_substep = 0u;
	substep_timer = 0u;
	scene_subsubstep = 0u;
	subsubstep_timer = 0u;
	scene_minor_step = 0u;
	minor_step_timer = 0u;
	scene_last_step = 0u;
}

/* Increments the global frame counter by one. */
void increment_frame_counter_four(void)
{
	scene_step++;
}

/* Plays sound 0 and, when power_on_shown is 0 or second_loop is 0 (which it then sets to 8), resets
   stage_number, round_marker and bounty_index, copies players_playing into players_entering and returns
   to game_scene 2. Otherwise clears all players' lives and players_in_game, writes 0xF41 into the wave
   buffer, sets scene_timer to 0xF0, advances scene_step and plays sound 0x86. */
void handle_wave_state_transition(void)
{
	uint8_t sound_byte = 0;
	uint16_t value = 0;
	uint32_t ignored = 0;

	if (power_on_shown == 0u)
	{
		sound_byte = 0u;
		queue_or_play_sound(sound_byte, 0u);
		stage_number = 0u;
		round_marker = 0u;
		bounty_index = 0u;
		players_entering = players_playing;
		status_advanced = 0u;
		game_scene = 2u;
		scene_step = 0u;
		scene_substep = 0u;
		scene_subsubstep = 0u;
		scene_minor_step = 0u;
		return;
	}
	if (second_loop == 0u)
	{
		second_loop = 8u;
		sound_byte = 0u;
		queue_or_play_sound(sound_byte, 0u);
		stage_number = 0u;
		round_marker = 0u;
		bounty_index = 0u;
		players_entering = players_playing;
		status_advanced = 0u;
		game_scene = 2u;
		scene_step = 0u;
		scene_substep = 0u;
		scene_subsubstep = 0u;
		scene_minor_step = 0u;
		return;
	}
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
	players_dying = 0u;
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(0))->lives = 0u;
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(1))->lives = 0u;
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(2))->lives = 0u;
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(3))->lives = 0u;
	players_in_game = 0u;
	value = 0xF41u;
	enqueue_job_word(value);
	scene_timer = 0xF0u;
	scene_step++;
	sound_byte = 0x86u;
	queue_or_play_sound(sound_byte, ignored);
}

/* Once jobs_pending is 0, counts scene_timer down unless a player presses a button; on a button press or
   when the timer expires, sets game_scene 7, scene_step 6 and scene_substep 0 and plays sound 0. */
void check_wave_timeout(void)
{
	uint8_t sound_byte = 0;
	uint32_t input_flags = 0, player3_flags = 0;
	uint8_t wave_countdown = 0;

	if (jobs_pending != 0u)
		return;
	update_player23_input_flags(&input_flags, &player3_flags);
	if ((uint8_t)((probe_y_0_15 & 0xFFu) | input_flags | player3_flags | (probe_tile_kind_0_15 & 0xFFu)) == 0u)
	{
		wave_countdown = scene_timer;
		scene_timer = wave_countdown - 1u;
		if (wave_countdown != 1u)
			return;
	}
	game_scene = 7u;
	scene_step = 6u;
	scene_substep = 0u;
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Sets up the character-select screen: plays sound 0x98, fills the sprite rows, starts the 20-second
   bonus_stage_timer, assigns characters 0 to 3 to players 1 to 4, copies the palette, sets the layer
   priorities, numbers the sprite RAM objects' priorities, writes the four portrait sprite entries and
   refreshes the portraits. */
void init_character_select_scene(void)
{
	uint8_t sound_byte = 0, sprite_priority = 0;
	uint16_t count = 0, source_offset = 0, x_position = 0;
	uint32_t ignored = 0, ignored_3 = 0, ignored_4 = 0, object = 0, record = 0, source_data = 0, sprite_row_base = 0, table_pointer = 0;
	uint16_t rows_left = 0;

	sound_byte = 0x98u;
	queue_or_play_sound(sound_byte, 0u);
	table_pointer = character_select_display_list_ADDRESS;
	fill_sprite_row_normal(table_pointer);
	bonus_stage_timer = 0x4B0;
	PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(0))->character = 0u;
	PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(1))->character = 1u;
	PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(2))->character = 2u;
	PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(3))->character = 3u;
	record = palette_record_00dcce_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_3, &ignored_4);
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	scene_minor_step = 1u;
	substep_timer = 0u;
	subsubstep_timer = 0u;
	scene_subsubstep++;
	sprite_priority = 0u;
	object = SPRITE_RAM;
	do
	{
		OBJECT(object)->sprite_priority = sprite_priority;
		object += 0x80u;
		sprite_priority++;
	} while (sprite_priority < 0x80u);
	sprite_row_base = 0x180000u;
	source_data = character_select_portrait_sprite_offsets_ADDRESS;
	source_offset = 0x94u;
	x_position = 0x68u;
	count = 3u;
	do
	{
		source_data = write_sprite_entry(source_offset, x_position, source_data, sprite_row_base);
		source_offset += 0x48u;
		sprite_row_base += 0x100u;
		rows_left = count - 1u;
		count = rows_left;
	} while (rows_left != 0xFFFFu);
	refresh_character_select_sprites();
}

/* Counts bonus_stage_timer down and, when it expires, ends the screen with clear_scene_minor_step;
   otherwise updates the character-select cursors of players 1 and 2. */
void update_character_select_cursors(void)
{
	uint8_t lives = 0, lives_2 = 0;
	uint16_t map_index = 0;
	uint32_t compare_byte = 0, current_direction = 0, direction_byte = 0, mask_byte = 0, sprite_ram = 0, transition_flag = 0;
	uint16_t select_countdown = 0;

	select_countdown = bonus_stage_timer;
	bonus_stage_timer = select_countdown - 1u;
	if (select_countdown == 1u)
	{
		clear_scene_minor_step();
		return;
	}
	direction_byte = PLAYER_CHARACTER_ADDRESS(0);
	current_direction = PLAYER_CHARACTER_ADDRESS(1);
	mask_byte = CONTROLS_BYTE_ADDRESS(0);
	compare_byte = CONTROLS_BYTE_ADDRESS(4);
	transition_flag = substep_timer_ADDRESS;
	sprite_ram = SPRITE_RAM + 0x80u;
	map_index = 0u;
	lives = PLAYER_RECORD(PLAYER_RECORD_ADDRESS(0))->lives;
	lives_2 = PLAYER_RECORD(PLAYER_RECORD_ADDRESS(1))->lives;
	update_character_select_cursor(map_index, lives_2, lives, direction_byte, current_direction, mask_byte, compare_byte, transition_flag, sprite_ram);
	direction_byte = PLAYER_CHARACTER_ADDRESS(1);
	current_direction = PLAYER_CHARACTER_ADDRESS(0);
	mask_byte = CONTROLS_BYTE_ADDRESS(1);
	compare_byte = CONTROLS_BYTE_ADDRESS(5);
	transition_flag = subsubstep_timer_ADDRESS;
	sprite_ram = SPRITE_RAM + 0x180u;
	map_index = 1u;
	lives = PLAYER_RECORD(PLAYER_RECORD_ADDRESS(1))->lives;
	lives_2 = PLAYER_RECORD(PLAYER_RECORD_ADDRESS(0))->lives;
	update_character_select_cursor(map_index, lives_2, lives, direction_byte, current_direction, mask_byte, compare_byte, transition_flag, sprite_ram);
}

/* Handles one player's choice on the character-select screen: does nothing if the player is not in the
   game, only redraws the portrait cursor once the choice is locked, and otherwise cycles the character
   forwards or backwards on a joystick press (skipping the other player's). A button press locks the
   choice, plays its sound, marks the portrait, and ends the screen once both players are locked (or
   assigns an absent player the opposite character). */
void update_character_select_cursor(uint16_t map_index, uint8_t check_match, uint8_t enabled, uint32_t direction_byte, uint32_t current_direction, uint32_t mask_byte, uint32_t compare_byte, uint32_t transition_flag, uint32_t sprite_ram)
{
	uint8_t input_mask = 0, newly_pressed_buttons = 0, sound_byte = 0;
	uint16_t selected_character = 0, x_position = 0, y_position = 0;
	uint32_t object = 0, source_data = 0;

	if (enabled == 0u)
	{
		noop_camera_placeholder();
		return;
	}
	if (mem_read8(transition_flag) != 0u)
	{
		selected_character = PLAYER_CHARACTER(direction_byte)->character & 3u;
		y_position = (uint16_t)(selected_character * 0x48u + 0x94u);
		x_position = 0xB4u;
		source_data = character_select_cursor_sprite_data_ADDRESS + (uint16_t)(map_index << 4) + (uint16_t)(selected_character << 2);
		write_sprite_entry(y_position, x_position, source_data, sprite_ram);
		refresh_character_select_sprites();
		return;
	}
	input_mask = CONTROLS_BYTE(mask_byte)->buttons;
	newly_pressed_buttons = (CONTROLS_BYTE(compare_byte)->buttons ^ input_mask) & input_mask;
	if ((newly_pressed_buttons & 0x30u) == 0u)
	{
		switch ((newly_pressed_buttons & 3u) << 2)
		{
		case 0:
		case 12:
			noop_camera_placeholder();
			break;
		case 4:
			select_previous_character(check_match, direction_byte, current_direction);
			break;
		case 8:
			select_next_character(check_match, direction_byte, current_direction);
			break;
		}
		selected_character = PLAYER_CHARACTER(direction_byte)->character & 3u;
		y_position = (uint16_t)(selected_character * 0x48u + 0x94u);
		x_position = 0xB4u;
		source_data = character_select_cursor_sprite_data_ADDRESS + (uint16_t)(map_index << 4) + (uint16_t)(selected_character << 2);
		write_sprite_entry(y_position, x_position, source_data, sprite_ram);
		refresh_character_select_sprites();
		return;
	}
	sound_byte = character_select_confirm_sounds[PLAYER_CHARACTER(direction_byte)->character];
	queue_or_play_sound(sound_byte, sprite_ram);
	object = 0x180000u + (int16_t)(PLAYER_CHARACTER(direction_byte)->character << 8);
	OBJECT(object)->contact_mask |= 0x80u;
	mem_write8(transition_flag, 1u);
	if (check_match != 0u)
	{
		if ((uint8_t)(substep_timer + subsubstep_timer) < 2u)
			return;
		clear_scene_minor_step();
		return;
	}
	clear_scene_minor_step();
	if (map_index != 0u)
	{
		if (PLAYER_RECORD(PLAYER_RECORD_ADDRESS(0))->lives != 0u)
			return;
		PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(0))->character = (PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(1))->character + 2u) & 3u;
		return;
	}
	if (PLAYER_RECORD(PLAYER_RECORD_ADDRESS(1))->lives != 0u)
		return;
	PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(1))->character = (PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(0))->character + 2u) & 3u;
}

/* Refreshes the four character portraits: they blink once locked, take the colour and a larger or
   smaller zoom depending on whether a player holds them, and the two-digit seconds left of
   bonus_stage_timer are copied from the digit font table into the pattern data. */
void refresh_character_select_sprites(void)
{
	uint8_t layer_slot_index = 0;
	uint16_t portrait_zoom = 0;
	uint32_t digit_font_source_cursor = 0, digit_font_write_cursor = 0, object = 0, seconds_left = 0;
	uint32_t digit_pattern_byte = 0, digit_pattern_byte_1 = 0, digit_pattern_byte_2 = 0, digit_pattern_byte_3 = 0, digit_pattern_byte_4 = 0, digit_pattern_byte_5 = 0, digit_pattern_byte_6 = 0, digit_pattern_byte_7 = 0;

	object = SPRITE_RAM;
	layer_slot_index = 0u;
	do
	{
		if ((OBJECT(object)->contact_mask & 0x80u) == 0u || (vblank_count & 4u) != 0u)
			OBJECT(object)->sprite_flags |= 0x80u;
		else
			OBJECT(object)->sprite_flags &= 0x7Fu;
		if ((PLAYER_RECORD(PLAYER_RECORD_ADDRESS(0))->lives == 0u || layer_slot_index != PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(0))->character) && (PLAYER_RECORD(PLAYER_RECORD_ADDRESS(1))->lives == 0u || layer_slot_index != PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(1))->character))
		{
			OBJECT(object)->colour &= 0xE0u;
			OBJECT(object)->colour |= layer_slot_index + 0xCu;
			portrait_zoom = 0x80u;
		}
		else
		{
			OBJECT(object)->colour &= 0xE0u;
			OBJECT(object)->colour |= layer_slot_index + 4u;
			portrait_zoom = 0x40u;
		}
		OBJECT(object)->sprite_zoom_y = portrait_zoom;
		OBJECT(object)->sprite_zoom_x = portrait_zoom;
		layer_slot_index++;
		object += 0x100u;
	} while (layer_slot_index < 4u);
	seconds_left = bonus_stage_timer;
	seconds_left = 0x3Cu == 0u ? seconds_left : seconds_left / 0x3Cu;
	if (0x3Cu == 0u)
		halt_forever();
	digit_font_source_cursor = TABLE32(character_select_countdown_digits, (uint32_t)(int16_t)(seconds_left << 2));
	digit_font_write_cursor = mem_read32(digit_font_source_cursor);
	digit_pattern_byte = digit_font_write_cursor;
	digit_font_write_cursor++;
	digit_font_source_cursor += 4u;
	mem_write8(digit_pattern_byte, mem_read8(digit_font_source_cursor));
	digit_pattern_byte_1 = digit_font_write_cursor;
	digit_font_write_cursor++;
	digit_font_source_cursor++;
	mem_write8(digit_pattern_byte_1, mem_read8(digit_font_source_cursor));
	digit_pattern_byte_2 = digit_font_write_cursor;
	digit_font_write_cursor++;
	digit_font_source_cursor++;
	mem_write8(digit_pattern_byte_2, mem_read8(digit_font_source_cursor));
	digit_pattern_byte_3 = digit_font_write_cursor;
	digit_font_write_cursor++;
	digit_font_source_cursor++;
	mem_write8(digit_pattern_byte_3, mem_read8(digit_font_source_cursor));
	digit_pattern_byte_4 = digit_font_write_cursor;
	digit_font_write_cursor++;
	digit_font_source_cursor++;
	mem_write8(digit_pattern_byte_4, mem_read8(digit_font_source_cursor));
	digit_pattern_byte_5 = digit_font_write_cursor;
	digit_font_write_cursor++;
	digit_font_source_cursor++;
	mem_write8(digit_pattern_byte_5, mem_read8(digit_font_source_cursor));
	digit_pattern_byte_6 = digit_font_write_cursor;
	digit_font_write_cursor++;
	digit_font_source_cursor++;
	mem_write8(digit_pattern_byte_6, mem_read8(digit_font_source_cursor));
	digit_pattern_byte_7 = digit_font_write_cursor;
	digit_font_source_cursor++;
	mem_write8(digit_pattern_byte_7, mem_read8(digit_font_source_cursor));
	digit_font_source_cursor++;
	digit_font_write_cursor += 0x79u;
	mem_write8(digit_font_write_cursor, mem_read8(digit_font_source_cursor));
	digit_font_source_cursor++;
	digit_font_write_cursor++;
	mem_write8(digit_font_write_cursor, mem_read8(digit_font_source_cursor));
	digit_font_source_cursor++;
	digit_font_write_cursor++;
	mem_write8(digit_font_write_cursor, mem_read8(digit_font_source_cursor));
	digit_font_source_cursor++;
	digit_font_write_cursor++;
	mem_write8(digit_font_write_cursor, mem_read8(digit_font_source_cursor));
	digit_font_source_cursor++;
	digit_font_write_cursor++;
	mem_write8(digit_font_write_cursor, mem_read8(digit_font_source_cursor));
	digit_font_source_cursor++;
	digit_font_write_cursor++;
	mem_write8(digit_font_write_cursor, mem_read8(digit_font_source_cursor));
	digit_font_source_cursor++;
	digit_font_write_cursor++;
	mem_write8(digit_font_write_cursor, mem_read8(digit_font_source_cursor));
	mem_write8(digit_font_write_cursor + 1u, mem_read8(digit_font_source_cursor + 1u));
}

/* Writes a single sprite entry into sprite RAM from source data at the given position, setting
   coordinates and colour attributes. */
uint32_t write_sprite_entry(uint16_t y_position, uint16_t x_position, uint32_t source_data, uint32_t sprite_ram)
{
	OBJECT(sprite_ram)->sprite_flags = mem_read8(source_data);
	source_data++;
	OBJECT(sprite_ram)->colour = mem_read8(source_data);
	source_data++;
	OBJECT(sprite_ram)->sprite_code = mem_read16(source_data);
	OBJECT(sprite_ram)->sprite_x = y_position;
	OBJECT(sprite_ram)->sprite_y = x_position;
	OBJECT(sprite_ram)->sprite_zoom_y = 0x40u;
	OBJECT(sprite_ram)->sprite_zoom_x = 0x40u;
	source_data += 2u;
	noop_camera_placeholder();
	return source_data;
}

/* An empty function that does nothing, likely a stub or placeholder for camera behaviour. */
void noop_camera_placeholder(void)
{
}

/* Plays the cursor sound and steps a player's character choice back by one, wrapping from 0 to 3; when
   the other player is playing too it keeps stepping until the choice differs from theirs, otherwise it
   sets the other player's choice to the character two places away. */
void select_previous_character(uint8_t check_match, uint32_t direction_byte, uint32_t current_direction)
{
	uint8_t sound_byte = 0;
	uint8_t character_before_step = 0;

	sound_byte = 0x70u;
	queue_or_play_sound(sound_byte, 0u);
	do
	{
		character_before_step = PLAYER_CHARACTER(direction_byte)->character;
		PLAYER_CHARACTER(direction_byte)->character = character_before_step - 1u;
		if (character_before_step == 0u)
			PLAYER_CHARACTER(direction_byte)->character = 3u;
		if (check_match == 0u)
		{
			PLAYER_CHARACTER(current_direction)->character = (PLAYER_CHARACTER(direction_byte)->character + 2u) & 3u;
			return;
		}
	} while (PLAYER_CHARACTER(current_direction)->character == PLAYER_CHARACTER(direction_byte)->character);
}

/* Plays the cursor sound and steps a player's character choice forward by one, wrapping from 3 to 0;
   when the other player is playing too it keeps stepping until the choice differs from theirs, otherwise
   it sets the other player's choice to the character two places away. */
void select_next_character(uint8_t check_match, uint32_t direction_byte, uint32_t current_direction)
{
	uint8_t sound_byte = 0;

	sound_byte = 0x70u;
	queue_or_play_sound(sound_byte, 0u);
	do
	{
		PLAYER_CHARACTER(direction_byte)->character++;
		if (PLAYER_CHARACTER(direction_byte)->character >= 4u)
			PLAYER_CHARACTER(direction_byte)->character = 0u;
		if (check_match == 0u)
		{
			PLAYER_CHARACTER(current_direction)->character = (PLAYER_CHARACTER(direction_byte)->character + 2u) & 3u;
			return;
		}
	} while (PLAYER_CHARACTER(current_direction)->character == PLAYER_CHARACTER(direction_byte)->character);
}

/* Sets scene_minor_step to zero, which ends the character select's wait; it is called when the choosing
   time runs out or the players in the game have all picked. */
void clear_scene_minor_step(void)
{
	scene_minor_step = 0u;
}

/* Unused: Moves on to the next scene_subsubstep and sets substep_timer to 40 frames. */
void bonus_stage_advance_subsubstep_and_set_40_frame_timer(void)
{
	scene_subsubstep++;
	substep_timer = 0x28u;
}

/* Counts substep_timer down by one each call and clears scene_minor_step on the call that brings it to
   zero. */
void tick_delay_frame_counter(void)
{
	uint8_t current_delay_frame = 0;

	current_delay_frame = substep_timer;
	substep_timer = current_delay_frame - 1u;
	if (current_delay_frame == 1u)
		scene_minor_step = 0u;
}

/* Fills sprite RAM from a data table in normal mode by calling fill_sprite_row_from_table with fill mode
   zero. */
void fill_sprite_row_normal(uint32_t table_pointer)
{
	uint8_t fill_mode = 0;

	fill_mode = 0u;
	fill_sprite_row_from_table(fill_mode, table_pointer);
}

/* Unused: Blanks the sprite rows listed in a data table by calling fill_sprite_row_from_table with a
   nonzero fill mode. */
void fill_sprite_rows_inverted_from_table(uint32_t table_pointer)
{
	uint8_t fill_mode = 0;

	fill_mode = 0xFFu;
	fill_sprite_row_from_table(fill_mode, table_pointer);
}

/* Reads sprite row definitions from a data table and fills sprite RAM using fill_sprite_row_pair until a
   terminator is reached. */
void fill_sprite_row_from_table(uint8_t fill_mode, uint32_t table_pointer)
{
	uint8_t colour = 0, colour_high_bits = 0, y_position = 0;
	uint16_t row_entry = 0;
	uint32_t sprite_ram = 0;

	for (;;)
	{
		sprite_ram = mem_read32(table_pointer);
		table_pointer += 4u;
		colour_high_bits = (uint8_t)(mem_read16(table_pointer) << 5);
		table_pointer += 2u;
		for (;;)
		{
			row_entry = mem_read16(table_pointer);
			table_pointer += 2u;
			if (row_entry == 0xFFFFu)
				return;
			if (row_entry == 0u)
				break;
			colour = mem_read8(table_pointer - 2u) | colour_high_bits;
			y_position = mem_read8(table_pointer - 1u);
			sprite_ram = fill_sprite_row_pair(fill_mode, colour, y_position, sprite_ram);
		}
	}
}

/* Writes sprite entries into sprite RAM, either a fixed blank pattern or a coloured pair of cells, and
   advances the pointer by four. */
uint32_t fill_sprite_row_pair(uint8_t fill_mode, uint8_t colour, uint8_t y_position, uint32_t sprite_ram)
{
	if (fill_mode != 0u)
	{
		mem_write8(sprite_ram, 0u);
		mem_write8(sprite_ram + 1u, 0x10u);
		mem_write8(sprite_ram + 2u, 0u);
		mem_write8(sprite_ram + 3u, 0x10u);
		mem_write8(sprite_ram + 0x80u, 0u);
		mem_write8(sprite_ram + 0x81u, 0x10u);
		mem_write8(sprite_ram + 0x82u, 0u);
		mem_write8(sprite_ram + 0x83u, 0x10u);
		sprite_ram += 4u;
		return sprite_ram;
	}
	mem_write8(sprite_ram, colour);
	mem_write8(sprite_ram + 1u, y_position);
	y_position++;
	mem_write8(sprite_ram + 2u, colour);
	mem_write8(sprite_ram + 3u, y_position);
	y_position += 0xFu;
	mem_write8(sprite_ram + 0x80u, colour);
	mem_write8(sprite_ram + 0x81u, y_position);
	mem_write8(sprite_ram + 0x82u, colour);
	mem_write8(sprite_ram + 0x83u, y_position + 1u);
	sprite_ram += 4u;
	return sprite_ram;
}
