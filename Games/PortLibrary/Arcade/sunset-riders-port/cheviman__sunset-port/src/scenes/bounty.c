/**
 *    Name:        scenes/bounty.c
 *    Description: the WANTED posters and the bounty's tally between stages
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Ends the stage scene once the queued jobs have finished: queues job 0x600, redraws the score digits
   and moves to game_scene 5, the stage-end scene. */
void finish_bounty_tally(void)
{
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if (jobs_pending == 0u)
	{
		value = 0x600u;
		enqueue_job_word(value);
		draw_all_player_statuses(&ignored, &ignored_2, &ignored_3, &ignored_4);
		game_scene = 5u;
		scene_step = 0u;
	}
}

/* While a game is on, runs the score-based extra life check for each player in players_playing. */
void check_extra_lives(void)
{
	uint32_t channel = 0;

	if (game_on == 0u)
		return;
	if ((players_playing & 1u) != 0u)
	{
		channel = PLAYER_RECORD_ADDRESS(0);
		grant_extra_life_for_score(channel);
	}
	if ((players_playing & 2u) != 0u)
	{
		channel = PLAYER_RECORD_ADDRESS(1);
		grant_extra_life_for_score(channel);
	}
	if ((players_playing & 4u) != 0u)
	{
		channel = PLAYER_RECORD_ADDRESS(2);
		grant_extra_life_for_score(channel);
	}
	if ((players_playing & 8u) != 0u)
	{
		channel = PLAYER_RECORD_ADDRESS(3);
		grant_extra_life_for_score(channel);
	}
}

/* Gives a player an extra life when the score reaches the next extend score (at most two times): unless
   the life count would wrap it adds a life and plays sound 0x6E, then it counts the extend and loads the
   further-extend score as the next threshold. */
void grant_extra_life_for_score(uint32_t channel)
{
	uint8_t extends = 0, lives = 0, sound_byte = 0;
	uint8_t lives_2 = 0, extends_2 = 0;

	if (PLAYER_RECORD(channel)->extends >= 2u || PLAYER_RECORD(channel)->score < PLAYER_RECORD(channel)->next_extend)
		return;
	lives_2 = PLAYER_RECORD(channel)->lives;
	lives = (uint8_t)(lives_2 + 1u);
	if (lives_2 <= (uint8_t)(lives_2 + 1u))
	{
		PLAYER_RECORD(channel)->lives = lives;
		sound_byte = 0x6Eu;
		queue_or_play_sound(sound_byte, 0u);
	}
	extends_2 = PLAYER_RECORD(channel)->extends;
	extends = (uint8_t)(extends_2 + 1u);
	if (extends_2 <= (uint8_t)(extends_2 + 1u))
		PLAYER_RECORD(channel)->extends = extends;
	PLAYER_RECORD(channel)->next_extend = (((uint32_t)further_extend_top << 24u) | ((uint32_t)further_extend_high << 16u) | ((uint32_t)further_extend_mid << 8u) | further_extend_low);
}

/* Unused: Adds the further-extend BCD score to the four bytes that end at offset 5 of the given BCD
   number, carrying from the lowest byte up, and sets those four bytes to FF when the sum overflows. */
void advance_next_extra_life_score_by_further_extend_amount(uint32_t bcd_number)
{
	uint32_t carry = 0, extend = 0;
	uint32_t bcd_digit_address = 0;
	uint8_t least_significant_digit = 0, ones_digit_bcd = 0, ones_digit_sum = 0, second_least_significant_digit = 0, tens_digit_bcd = 0, tens_digit_sum = 0, third_least_significant_digit = 0, hundreds_digit_bcd = 0, hundreds_digit_sum = 0, most_significant_digit = 0, highest_byte_bcd = 0;

	extend = 0u;
	least_significant_digit = further_extend_low;
	bcd_digit_address = bcd_number + 5u;
	ones_digit_bcd = mem_read8(bcd_digit_address);
	ones_digit_sum = m68k_abcd(ones_digit_bcd, least_significant_digit, extend);
	extend = m68k_abcd_cy(ones_digit_bcd, least_significant_digit, extend);
	mem_write8(bcd_digit_address, ones_digit_sum);
	second_least_significant_digit = further_extend_mid;
	bcd_digit_address--;
	tens_digit_bcd = mem_read8(bcd_digit_address);
	tens_digit_sum = m68k_abcd(tens_digit_bcd, second_least_significant_digit, extend);
	extend = m68k_abcd_cy(tens_digit_bcd, second_least_significant_digit, extend);
	mem_write8(bcd_digit_address, tens_digit_sum);
	third_least_significant_digit = further_extend_high;
	bcd_digit_address--;
	hundreds_digit_bcd = mem_read8(bcd_digit_address);
	hundreds_digit_sum = m68k_abcd(hundreds_digit_bcd, third_least_significant_digit, extend);
	extend = m68k_abcd_cy(hundreds_digit_bcd, third_least_significant_digit, extend);
	mem_write8(bcd_digit_address, hundreds_digit_sum);
	most_significant_digit = further_extend_top;
	bcd_digit_address--;
	highest_byte_bcd = mem_read8(bcd_digit_address);
	carry = m68k_abcd_cy(highest_byte_bcd, most_significant_digit, extend);
	mem_write8(bcd_digit_address, m68k_abcd(highest_byte_bcd, most_significant_digit, extend));
	if (carry)
		mem_write32(bcd_digit_address, 0xFFFFFFFFu);
}

/* Runs game_scene 5, the stage-end scene: processes the display list and player joins, then by
   scene_step starts the scene, runs the current stage's own end sequence, or moves on to the next stage. */
void update_stage_end_scene(uint32_t player_flags, uint32_t display_state, uint32_t high_score_table, uint32_t score_slot_count, uint32_t extra)
{
	score_slot_count = step_colour_cycles(score_slot_count);
	propagate_pending_flag();
	process_player_joins(&player_flags, &display_state, &score_slot_count, &extra);
	switch (scene_step)
	{
	case 0:
		begin_stage_end_scene();
		return;
	case 1:
		dispatch_stage_end_sequence(player_flags, display_state, high_score_table, score_slot_count, extra);
		return;
	case 2:
		advance_to_next_stage();
		return;
	}
}

/* Redraws the score digits and sends sound command zero, then in a game moves to the stage's end
   sequence (scene_step 1) and clears the sub-steps; in the attract it goes to game_scene 8 instead. */
void begin_stage_end_scene(void)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	draw_all_player_statuses(&ignored, &ignored_2, &ignored_3, &ignored_4);
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
	if (game_on != 0u)
	{
		scene_step++;
		scene_substep = 0u;
		scene_subsubstep = 0u;
		scene_minor_step = 0u;
		return;
	}
	game_scene = 8u;
	scene_step = 0u;
	scene_substep = 0u;
	scene_subsubstep = 0u;
	scene_minor_step = 0u;
}

/* Sets the output latch and priority and sends sound command zero; in a game it adds one to stage_number
   and, after the last stage, goes to game_scene 8, otherwise marks the playing players as entering and
   starts game_scene 2 for the next stage; in the attract it goes to game_scene 8. */
void advance_to_next_stage(void)
{
	uint8_t sound_byte = 0;

	eeprom_port_latch |= 0x10u;
	io_write8(IO_1C0201, eeprom_port_latch);
	io_write8(PRIORITY_5C070D, 0x32u);
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
	if (game_on != 0u)
	{
		stage_number++;
		if (stage_number == 8u)
		{
			game_scene = 8u;
			scene_step = 0u;
			scene_substep = 0u;
			scene_subsubstep = 0u;
			scene_minor_step = 0u;
			return;
		}
		players_entering = players_playing;
		status_advanced = 0u;
		game_scene = 2u;
		scene_step = 0u;
		scene_substep = 0u;
		scene_subsubstep = 0u;
		scene_minor_step = 0u;
		return;
	}
	game_scene = 8u;
	scene_step = 0u;
	scene_substep = 0u;
	scene_subsubstep = 0u;
	scene_minor_step = 0u;
}

/* Runs game_scene 6, which is entered when no player is left playing or the attract times out: processes
   the display list, score digits and player joins, then calls leave_play_ended_scene. */
void run_play_ended_scene(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	step_colour_cycles(0u);
	draw_all_player_statuses(&ignored, &ignored_2, &ignored_3, &ignored_4);
	process_player_joins(&ignored_5, &ignored_6, &ignored, &ignored_2);
	switch (scene_step)
	{
	case 0:
		break;
	}
	leave_play_ended_scene();
}

/* Clears the screen flash, sets the layer priorities and sends sound command zero; in a game it flags
   the status screen and moves to game_scene 7, in the attract it clears players_dying and goes to
   game_scene 8. */
void leave_play_ended_scene(void)
{
	uint8_t sound_byte = 0;

	screen_flash_timer = 0u;
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	status_advanced = 1u;
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
	if (game_on != 0u)
	{
		status_screen_shown = 1u;
		game_scene++;
		scene_step = 0u;
		return;
	}
	players_dying = 0u;
	game_scene = 8u;
	scene_step = 0u;
	scene_substep = 0u;
	scene_subsubstep = 0u;
	scene_minor_step = 0u;
}

/* Runs game_scene 7, the screen after play ends, by scene_step: 0 and 1 set it up, 2 waits for a player
   to continue, 3 and 4 show the end and wait for a button or 240 frames, 5 to 7 pass through and clear
   the steps, 8 runs the high score entry and 9 returns to the attract. */
void dispatch_end_screen_step(void)
{
	switch (scene_step)
	{
	case 0:
		start_end_screen();
		return;
	case 1:
		set_up_end_screen();
		return;
	case 2:
		dispatch_end_screen_substep();
		return;
	case 3:
		begin_end_screen_wait();
		return;
	case 4:
		wait_on_end_screen();
		return;
	case 5:
		end_screen_pass_step_five();
		return;
	case 6:
		end_screen_pass_step_six();
		return;
	case 7:
		end_screen_clear_steps();
		return;
	case 8:
		dispatch_ranking_entry_substep();
		return;
	case 9:
		stop_bonus_stage();
		return;
	}
}

/* Starts the end screen: processes the text entries, player joins and score digits, moves to the next
   scene_step and queues job 0xFC3. */
void start_end_screen(void)
{
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	step_first_bank_colour_cycles();
	process_player_joins(&ignored, &ignored_2, &ignored_3, &ignored_4);
	draw_all_player_statuses(&ignored_3, &ignored_4, &ignored_5, &ignored_6);
	scene_step++;
	value = 0xFC3u;
	enqueue_job_word(value);
}

/* Processes the text entries, joins and score digits; in the attract it goes to game_scene 8, in a game
   it sets scene_timer to 20 and subsubstep_timer to 80, dims the screen, clears the text area and moves
   to the next step. */
void set_up_end_screen(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	step_first_bank_colour_cycles();
	process_player_joins(&ignored, &ignored_2, &ignored_3, &ignored_4);
	draw_all_player_statuses(&ignored_3, &ignored_4, &ignored_5, &ignored_6);
	if (game_on == 0u)
	{
		players_dying = 0u;
		game_scene = 8u;
		scene_step = 0u;
		scene_substep = 0u;
		scene_subsubstep = 0u;
		scene_minor_step = 0u;
		return;
	}
	scene_timer = 0x14u;
	step_timer = 0u;
	substep_timer = 0u;
	subsubstep_timer = 0x50u;
	board_output |= 0x70u;
	io_write8(IO_1C0301, board_output);
	fill_three_tile_columns();
	scene_step++;
	scene_substep = 0u;
}

/* Runs the end screen's wait by scene_substep: 0 waits for a player to continue, 1 restarts the stage
   after a continue. */
void dispatch_end_screen_substep(void)
{
	switch (scene_substep)
	{
	case 0:
		wait_for_player_to_continue();
		return;
	case 1:
		restart_stage_after_continue();
		return;
	}
}

/* Waits on the end screen while a continue is possible: flashes the layer priorities every 64 frames and
   counts subsubstep_timer down with a sound at its end; when a player has started playing again it
   queues the jobs that resume play, and once no player is continuing it clears the screens, queues jobs
   and moves to the next step. */
void wait_for_player_to_continue(void)
{
	uint8_t flash_priority_flag = 0, sound_byte = 0;
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint8_t flash_flag_copy = 0, continue_ticks_left = 0;

	step_first_bank_colour_cycles();
	process_player_joins(&ignored, &ignored_2, &ignored_3, &ignored_4);
	draw_all_player_statuses(&ignored_3, &ignored_4, &ignored_5, &ignored_6);
	if (screen_flash_timer == 0u)
	{
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
	}
	else
	{
		screen_flash_timer--;
		flash_flag_copy = flash_priority_flag;
		if (0u != 0u)
		{
			io_write8(PRIORITY_5C0713, 4u);
			io_write8(PRIORITY_5C0715, 0x25u);
		}
		else
		{
			io_write8(PRIORITY_5C0713, 0xCu);
			io_write8(PRIORITY_5C0715, 0x36u);
		}
	}
	if ((vblank_count & 0x3Fu) == 0u)
		screen_flash_timer = 2u;
	if (subsubstep_timer != 0u)
	{
		continue_ticks_left = subsubstep_timer;
		subsubstep_timer = continue_ticks_left - 1u;
		if (continue_ticks_left == 1u)
		{
			sound_byte = 0x85u;
			queue_or_play_sound(sound_byte, 0u);
		}
	}
	if (players_playing != 0u)
	{
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		board_output &= 0x8Fu;
		io_write8(IO_1C0301, board_output);
		status_screen_shown = 0u;
		scene_timer = 0u;
		step_timer = 0u;
		substep_timer = 0u;
		subsubstep_timer = 0u;
		screen_flash_timer = 0u;
		jobs_pending++;
		value = 1u;
		enqueue_job_word(value);
		sound_byte = 0u;
		queue_or_play_sound(sound_byte, ignored_7);
		game_scene = 7u;
		scene_step = 2u;
		scene_substep = 1u;
		return;
	}
	if (players_continuing != 0u)
		return;
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	board_output &= 0x8Fu;
	io_write8(IO_1C0301, board_output);
	scene_step++;
	scene_substep = 0u;
	status_screen_shown = 0u;
	scene_timer = 0u;
	step_timer = 0u;
	substep_timer = 0u;
	subsubstep_timer = 0u;
	screen_flash_timer = 0u;
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, ignored_7);
	clear_display_entry_table();
	clear_all_objects();
	set_ascending_sprite_priorities();
	value = 0x200u;
	enqueue_job_word(value);
	jobs_pending++;
	value = 7u;
	enqueue_job_word(value);
}

/* Once the jobs are done, resumes play after a continue: queues jobs 0x200 and 0x601, clears
   players_dying, round_flags' two low bits and the boss flags, replays the stage music and returns to
   game_scene 4. */
void restart_stage_after_continue(void)
{
	uint8_t sound_byte = 0;
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t stage_music_id = 0;

	step_first_bank_colour_cycles();
	if (jobs_pending != 0u)
		return;
	value = 0x200u;
	enqueue_job_word(value);
	players_dying = 0u;
	value = 0x601u;
	enqueue_job_word(value);
	draw_all_player_statuses(&ignored, &ignored_2, &ignored_3, &ignored_4);
	round_flags &= ~3u;
	boss_defeated = 0u;
	boss_death_cleanup = 0u;
	stage_music_id = stage_music;
	sound_byte = stage_music_id;
	if (stage_music_id != 0u)
		queue_or_play_sound(sound_byte, 0u);
	game_scene = 4u;
	scene_step = 0u;
	scene_substep = 0u;
}

/* Once the jobs are done, undims the screen, sets scene_timer to 240 frames, queues job 0xF41, clears
   players_dying, moves to the next step and plays a sound. */
void begin_end_screen_wait(void)
{
	uint8_t sound_byte = 0;
	uint16_t value = 0;

	step_first_bank_colour_cycles();
	if (jobs_pending == 0u)
	{
		board_output &= 0x8Fu;
		io_write8(IO_1C0301, board_output);
		scene_timer = 0xF0u;
		value = 0xF41u;
		enqueue_job_word(value);
		players_dying = 0u;
		scene_step++;
		sound_byte = 0x86u;
		queue_or_play_sound(sound_byte, 0u);
	}
}

/* Processes the text entries and reads the players' buttons; moves to the next step, with sound command
   zero, when any button is pressed or scene_timer runs out. */
void wait_on_end_screen(void)
{
	uint8_t sound_byte = 0;
	uint32_t input_flags = 0, player3_flags = 0;
	uint8_t countdown_ticks_remaining = 0;

	step_first_bank_colour_cycles();
	update_player23_input_flags(&input_flags, &player3_flags);
	if ((uint8_t)((probe_y_0_15 & 0xFFu) | input_flags | player3_flags | (probe_tile_kind_0_15 & 0xFFu)) == 0u)
	{
		countdown_ticks_remaining = scene_timer;
		scene_timer = countdown_ticks_remaining - 1u;
		if (countdown_ticks_remaining == 1u)
		{
			scene_step++;
			sound_byte = 0u;
			queue_or_play_sound(sound_byte, 0u);
		}
		return;
	}
	scene_step++;
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Moves scene_step on by one without doing anything else. */
void end_screen_pass_step_five(void)
{
	scene_step++;
}

/* Moves scene_step on by one without doing anything else. */
void end_screen_pass_step_six(void)
{
	scene_step++;
}

/* Moves scene_step on by one and clears the step, substep, subsubstep and minor step values and their
   timers. */
void end_screen_clear_steps(void)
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

/* Updates the scroll layer values, then by scene_substep runs the ranking set-up and score insertion or
   the ranking screen. */
void dispatch_ranking_entry_substep(void)
{
	update_game_controls(0u);
	empty_scene_dispatch_hook();
	switch (scene_substep)
	{
	case 0:
		dispatch_ranking_setup_step();
		return;
	case 1:
		run_ranking_screen();
		return;
	}
}

/* Runs the scripted sequence of the second and fifth stages' ends by scene_subsubstep: 0 sets it up, 1
   plays the sprite animation, 2 runs normal play frames with the stage's enemy waves, 3 runs the closing
   screen phase. */
void dispatch_wave_display_state(uint32_t extra_one, uint32_t extra_two, uint32_t extra_three, uint32_t extra_four)
{
	empty_scene_dispatch_hook();
	switch (scene_subsubstep)
	{
	case 0:
		dispatch_wave_display(extra_one, extra_two, extra_three, extra_four);
		return;
	case 1:
		advance_wave_display_step(extra_one, extra_two, extra_three, extra_four);
		return;
	case 2:
		advance_wave_frame_substate(extra_one, extra_two, extra_three, extra_four);
		return;
	case 3:
		dispatch_screen_phase();
		return;
	}
}

/* Runs the opening of the scripted sequence by scene_minor_step: clear the screen, load the palettes,
   wait and queue jobs, set up the sprites, wait for the timer. */
void dispatch_wave_display(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number)
{
	switch (scene_minor_step)
	{
	case 0:
		clear_screen_and_next_bounty();
		return;
	case 1:
		load_scripted_scene_palettes();
		return;
	case 2:
		wait_then_queue_scene_jobs();
		return;
	case 3:
		start_wave_display_sequence(flags, extra_one, extra_two, sound_number);
		return;
	case 4:
		tick_wave_display_timer(flags, extra_one, extra_two, sound_number);
		return;
	}
}

/* Queues job 7, clears all display RAM, adds one to bounty_index and moves to the next minor step. */
void clear_screen_and_next_bounty(void)
{
	uint16_t value = 0;

	jobs_pending++;
	value = 7u;
	enqueue_job_word(value);
	clear_all_display_ram();
	bounty_index++;
	scene_minor_step++;
}

/* Once the queued jobs are done, sets a layer priority, dims the screen, resets the scroll state, copies
   two palette records, builds the palette lookup table, sets subsubstep_timer to 80, queues job 0xF5F
   and moves to the next minor step. */
void load_scripted_scene_palettes(void)
{
	uint8_t scroll_mode_flags = 0;
	uint16_t value = 0;
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (jobs_pending == 0u)
	{
		io_write8(PRIORITY_5C070B, 0x26u);
		scroll_mode_flags = (board_output & 0xFu) | 0x70u;
		board_output = scroll_mode_flags;
		io_write8(IO_1C0301, scroll_mode_flags);
		init_scroll_state(&ignored, &ignored_2);
		scene_minor_step++;
		record = palette_record_00d1bc_ADDRESS;
		copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
		record = palette_record_06cff2_ADDRESS;
		copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
		entry_list = colour_cycles_010da4_ADDRESS;
		start_colour_cycles(entry_list);
		subsubstep_timer = 0x50u;
		value = 0xF5Fu;
		enqueue_job_word(value);
	}
}

/* Counts subsubstep_timer down; when it ends queues jobs 0xFDF, 0x601 and 6656, sets screen_building and
   moves to the next minor step. */
void wait_then_queue_scene_jobs(void)
{
	uint16_t value = 0;
	uint8_t remaining_flash_ticks = 0;

	remaining_flash_ticks = subsubstep_timer;
	subsubstep_timer = remaining_flash_ticks - 1u;
	if (remaining_flash_ticks != 1u)
		return;
	scene_minor_step++;
	value = 0xFDFu;
	enqueue_job_word(value);
	value = 0x601u;
	enqueue_job_word(value);
	value = 0x1A00u;
	enqueue_job_word(value);
	screen_building = 1u;
}

/* Draws the score digits; once the screen has been built, sets up the high-priority, linked and player
   sprites, runs the sprite handlers, plays a sound, sets subsubstep_timer to 32 and moves to the next
   minor step. */
void start_wave_display_sequence(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0, sprite_config_pointer = 0;

	draw_all_player_statuses(&extra_two, &sound_number, &ignored, &sprite_config_pointer);
	if (screen_building == 0u)
	{
		scene_minor_step++;
		subsubstep_timer = 0x20u;
		setup_four_sprites_high_priority();
		setup_two_command_objects();
		setup_four_player_sprites();
		init_sprite_slots();
		run_sprite_ram_handlers(flags, extra_one, extra_two, sound_number, sprite_config_pointer);
		sound_byte = 0x8Cu;
		queue_or_play_sound(sound_byte, 0u);
	}
}

/* Draws the score digits and runs the sprite handlers; when subsubstep_timer ends it moves to the next
   scene_subsubstep and clears scene_minor_step. */
void tick_wave_display_timer(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number)
{
	uint32_t ignored = 0, sprite_config_pointer = 0;
	uint8_t countdown_ticks = 0;

	draw_all_player_statuses(&extra_two, &sound_number, &ignored, &sprite_config_pointer);
	countdown_ticks = subsubstep_timer;
	subsubstep_timer = countdown_ticks - 1u;
	if (countdown_ticks == 1u)
	{
		scene_subsubstep++;
		scene_minor_step = 0u;
	}
	run_sprite_ram_handlers(flags, extra_one, extra_two, sound_number, sprite_config_pointer);
}

/* Draws the score digits and runs the sprite animation by scene_minor_step: start it, activate the
   sprites, start an explosion, queue a job, then step the dimming down and load the next sprite pointer. */
void advance_wave_display_step(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number)
{
	uint32_t ignored = 0, sprite_config_pointer = 0;

	draw_all_player_statuses(&extra_two, &sound_number, &ignored, &sprite_config_pointer);
	switch (scene_minor_step)
	{
	case 0:
		start_wave_sprite_sequence(flags, extra_one, extra_two, sound_number, sprite_config_pointer);
		return;
	case 1:
		tick_wave_sprite_countdown(flags, extra_one, extra_two, sound_number, sprite_config_pointer);
		return;
	case 2:
		tick_wave_explosion_delay(flags, extra_one, extra_two, sound_number, sprite_config_pointer);
		return;
	case 3:
		tick_wave_buffer_advance(flags, extra_one, extra_two, sound_number, sprite_config_pointer);
		return;
	case 4:
		tick_sprite_wave_timer(flags, extra_one, extra_two, sound_number, sprite_config_pointer);
		return;
	}
}

/* Queues job 0xF60, sets subsubstep_timer to 128, moves to the next minor step and runs the sprite
   handlers. */
void start_wave_sprite_sequence(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number, uint32_t next_object)
{
	uint16_t value = 0;

	value = 0xF60u;
	enqueue_job_word(value);
	scene_minor_step++;
	subsubstep_timer = 0x80u;
	run_sprite_ram_handlers(flags, extra_one, extra_two, sound_number, next_object);
}

/* When subsubstep_timer ends, sets eight sprite objects to state 1 with target angles 0, 1 and 2, moves
   to the next minor step with a one-frame timer; it always runs the sprite handlers. */
void tick_wave_sprite_countdown(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number, uint32_t next_object)
{
	uint8_t countdown_ticks = 0;

	countdown_ticks = subsubstep_timer;
	subsubstep_timer = countdown_ticks - 1u;
	if (countdown_ticks != 1u)
		return;
	OBJECT(SPRITE_RAM)->state = 1u;
	OBJECT(SPRITE_RAM)->target_angle = 0u;
	OBJECT(SPRITE_RAM + 0x100u)->state = 1u;
	OBJECT(SPRITE_RAM + 0x100u)->target_angle = 1u;
	OBJECT(SPRITE_RAM + 0x200u)->state = 1u;
	OBJECT(SPRITE_RAM + 0x200u)->target_angle = 2u;
	OBJECT(SPRITE_RAM + 0x300u)->state = 1u;
	OBJECT(SPRITE_RAM + 0x300u)->target_angle = 0u;
	OBJECT(SPRITE_RAM + 0x400u)->state = 1u;
	OBJECT(SPRITE_RAM + 0x400u)->target_angle = 1u;
	OBJECT(SPRITE_RAM + 0x500u)->state = 1u;
	OBJECT(SPRITE_RAM + 0x500u)->target_angle = 2u;
	OBJECT(SPRITE_RAM + 0x600u)->state = 1u;
	OBJECT(SPRITE_RAM + 0x600u)->target_angle = 0u;
	OBJECT(SPRITE_RAM + 0x700u)->state = 1u;
	OBJECT(SPRITE_RAM + 0x700u)->target_angle = 2u;
	scene_minor_step++;
	subsubstep_timer = 1u;
	run_sprite_ram_handlers(flags, extra_one, extra_two, sound_number, next_object);
}

/* Counts subsubstep_timer down; when it ends sets up an explosion sprite pair, moves to the next minor
   step with a timer of 248 frames; it always runs the sprite handlers. */
void tick_wave_explosion_delay(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number, uint32_t next_object)
{
	uint8_t countdown_ticks = 0;

	countdown_ticks = subsubstep_timer;
	subsubstep_timer = countdown_ticks - 1u;
	if (countdown_ticks == 1u)
	{
		setup_event_object_pair();
		scene_minor_step++;
		subsubstep_timer = 0xF8u;
	}
	run_sprite_ram_handlers(flags, extra_one, extra_two, sound_number, next_object);
}

/* Counts subsubstep_timer down; when it ends queues job 0xFE0, increments a sprite field and moves to
   the next minor step; it always runs the sprite handlers. */
void tick_wave_buffer_advance(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number, uint32_t next_object)
{
	uint16_t value = 0;
	uint8_t countdown_ticks = 0;

	countdown_ticks = subsubstep_timer;
	subsubstep_timer = countdown_ticks - 1u;
	if (countdown_ticks == 1u)
	{
		value = 0xFE0u;
		enqueue_job_word(value);
		advance_event_object_state();
		scene_minor_step++;
	}
	run_sprite_ram_handlers(flags, extra_one, extra_two, sound_number, next_object);
}

/* Counts subsubstep_timer down; when it ends it either loads the next sprite pointer and moves to the
   next scene_subsubstep once board_output's dimming is at zero, or steps the dimming down by one level
   and waits 8 frames; it always runs the sprite handlers. */
void tick_sprite_wave_timer(uint32_t palette_value, uint32_t sprite_flags, uint32_t extra_one, uint32_t extra_two, uint32_t next_object)
{
	uint8_t countdown_ticks = 0;

	countdown_ticks = subsubstep_timer;
	subsubstep_timer = countdown_ticks - 1u;
	if (countdown_ticks > 1u)
	{
		run_sprite_ram_handlers(palette_value, sprite_flags, extra_one, extra_two, next_object);
		return;
	}
	if (board_output <= 0xFu)
	{
		start_timed_spawn_script();
		scene_subsubstep++;
		scene_minor_step = 0u;
	}
	else
	{
		board_output -= 0x10u;
		io_write8(IO_1C0301, board_output);
		subsubstep_timer = 8u;
	}
	run_sprite_ram_handlers(palette_value, sprite_flags, extra_one, extra_two, next_object);
}

/* Draws the score digits, then by scene_minor_step runs a normal play frame, a play frame with a timer
   that plays a sound, or a frame with a countdown to the next scene_subsubstep. */
void advance_wave_frame_substate(uint32_t flags, uint32_t extra_one, uint32_t extra_two, uint32_t sound_number)
{
	uint16_t step_byte_offset = 0;
	uint32_t ignored = 0, sprite_config_pointer = 0;

	draw_all_player_statuses(&extra_two, &sound_number, &ignored, &sprite_config_pointer);
	step_byte_offset = (uint16_t)((uint32_t)(int8_t)scene_minor_step << 2);
	switch (step_byte_offset)
	{
	case 0:
		run_normal_game_frame(flags, extra_one, extra_two, sound_number, step_byte_offset, sprite_config_pointer);
		return;
	case 4:
		run_game_frame_with_timer(flags, extra_one, extra_two, sound_number, step_byte_offset, sprite_config_pointer);
		return;
	case 8:
		run_frame_and_countdown(flags, extra_one, extra_two, sound_number, sprite_config_pointer);
		return;
	}
}

/* Updates the scroll layer values, loads the sprite block data, schedules the next enemy wave event and
   runs the sprite handlers. */
void run_normal_game_frame(uint32_t palette_value, uint32_t sprite_flags, uint32_t extra_one, uint32_t extra_two, uint16_t event_data, uint32_t next_object)
{
	palette_value = update_game_controls(palette_value);
	copy_controls_to_player_objects();
	schedule_next_wave_event(event_data);
	run_sprite_ram_handlers(palette_value, sprite_flags, extra_one, extra_two, next_object);
}

/* Runs a normal play frame, then counts subsubstep_timer down; when it ends it moves to the next minor
   step, sets the timer to 64 and plays sound command 0xFE. */
void run_game_frame_with_timer(uint32_t palette_value, uint32_t sprite_flags, uint32_t extra_one, uint32_t extra_two, uint16_t event_data, uint32_t next_object)
{
	uint8_t sound_byte = 0;
	uint8_t countdown_ticks = 0;

	palette_value = update_game_controls(palette_value);
	copy_controls_to_player_objects();
	schedule_next_wave_event(event_data);
	run_sprite_ram_handlers(palette_value, sprite_flags, extra_one, extra_two, next_object);
	countdown_ticks = subsubstep_timer;
	subsubstep_timer = countdown_ticks - 1u;
	if (countdown_ticks == 1u)
	{
		scene_minor_step++;
		subsubstep_timer = 0x40u;
		sound_byte = 0xFEu;
		queue_or_play_sound(sound_byte, 0u);
	}
}

/* Runs the sprite handlers and counts subsubstep_timer down; when it ends it moves to the next
   scene_subsubstep and clears scene_minor_step. */
void run_frame_and_countdown(uint32_t palette_value, uint32_t sprite_flags, uint32_t extra_one, uint32_t extra_two, uint32_t next_object)
{
	uint8_t countdown_ticks = 0;

	run_sprite_ram_handlers(palette_value, sprite_flags, extra_one, extra_two, next_object);
	countdown_ticks = subsubstep_timer;
	subsubstep_timer = countdown_ticks - 1u;
	if (countdown_ticks == 1u)
	{
		scene_subsubstep++;
		scene_minor_step = 0u;
	}
}

/* Unused: Entry of the sprite editor left in the program: after a short delay it sets the code step to 1
   if it is zero, then runs the key handler of the editor's current page (sprite number, priority, flags
   and size, code, colour, x, y, vertical zoom, horizontal zoom, effect or code step). */
void delay_then_run_sprite_editor_page_handler(void)
{
	uint16_t count = 0;
	uint16_t delay_count = 0;

	count = 0xFFu;
	do
	{
		delay_count = count - 1u;
		count = delay_count;
	} while (delay_count != 0xFFFFu);
	if (sprite_editor_code_step == 0u)
		sprite_editor_code_step = 1u;
	switch ((uint16_t)(sprite_editor_page << 2))
	{
	case 0:
		sprite_editor_index_page();
		return;
	case 4:
		sprite_editor_priority_page();
		return;
	case 8:
		sprite_editor_attributes_page();
		return;
	case 12:
		sprite_editor_code_page();
		return;
	case 16:
		sprite_editor_colour_page();
		return;
	case 20:
		sprite_editor_x_page();
		return;
	case 24:
		sprite_editor_y_page();
		return;
	case 28:
		sprite_editor_zoom_y_page();
		return;
	case 32:
		sprite_editor_zoom_x_page();
		return;
	case 36:
		sprite_editor_effect_page();
		return;
	case 40:
		sprite_editor_code_step_page();
		return;
	}
}

/* Handles the sprite editor's first page, the number of the sprite being edited: reads that sprite's
   flags byte on the first call, then reads the keys and runs the handler for no key, next sprite,
   previous sprite, next page or last page. */
void sprite_editor_index_page(void)
{
	uint32_t handler_address = 0, step_amount = 0;

	if (sprite_editor_opened == 0u)
	{
		read_edited_sprite_flags();
		sprite_editor_opened++;
	}
	handler_address = sprite_editor_index_key_handlers_ADDRESS;
	select_sprite_editor_handler(&step_amount, &handler_address);
	switch (handler_address)
	{
	case sprite_editor_blink_sprite_ADDRESS:
		sprite_editor_blink_sprite();
		return;
	case sprite_editor_next_sprite_ADDRESS:
		sprite_editor_next_sprite(step_amount);
		return;
	case sprite_editor_previous_sprite_ADDRESS:
		sprite_editor_previous_sprite(step_amount);
		return;
	case sprite_editor_index_next_page_ADDRESS:
		sprite_editor_index_next_page();
		return;
	case sprite_editor_index_last_page_ADDRESS:
		sprite_editor_index_last_page();
		return;
	}
}

/* Reads the edited sprite's fields and keeps its flags byte up to date: it writes it back, or while the
   blink key is held makes the sprite's visible bit blink every other frame, then redraws the editor's
   fields. */
void sprite_editor_blink_sprite(void)
{
	read_edited_sprite_fields();
	blink_edited_sprite();
	draw_sprite_editor_fields();
}

/* Writes the flags byte back to the sprite being left, moves the edited sprite number forward by the
   amount (wrapping at 128), reads the new sprite's fields and flags and redraws the editor. */
void sprite_editor_next_sprite(uint8_t amount)
{
	write_edited_sprite_flags();
	sprite_editor_index = (sprite_editor_index + amount) & 0x7Fu;
	read_edited_sprite_fields();
	read_edited_sprite_flags();
	draw_sprite_editor_fields();
}

/* Writes the flags byte back to the sprite being left, moves the edited sprite number back by the amount
   (wrapping at 128), reads the new sprite's fields and flags and redraws the editor. */
void sprite_editor_previous_sprite(uint8_t amount)
{
	write_edited_sprite_flags();
	sprite_editor_index = (sprite_editor_index - amount) & 0x7Fu;
	read_edited_sprite_fields();
	read_edited_sprite_flags();
	draw_sprite_editor_fields();
}

/* Writes the flags byte back, moves the editor to the next page, clears sprite_editor_opened so the next
   frame reads the flags again, and redraws. */
void sprite_editor_index_next_page(void)
{
	write_edited_sprite_flags();
	sprite_editor_page++;
	sprite_editor_opened = 0u;
	draw_sprite_editor_fields();
}

/* Writes the flags byte back, sets the editor's page to 10 (the code step), clears sprite_editor_opened
   and redraws. */
void sprite_editor_index_last_page(void)
{
	write_edited_sprite_flags();
	sprite_editor_page = 0xAu;
	sprite_editor_opened = 0u;
	draw_sprite_editor_fields();
}

/* Handles the sprite editor's priority page by the keys read: no key reloads the display, then increase,
   decrease, next page or previous page. */
void sprite_editor_priority_page(void)
{
	uint32_t handler_address = 0, step_amount = 0;

	handler_address = sprite_editor_priority_key_handlers_ADDRESS;
	select_sprite_editor_handler(&step_amount, &handler_address);
	switch (handler_address)
	{
	case sprite_editor_reload_and_draw_ADDRESS:
		sprite_editor_reload_and_draw();
		return;
	case sprite_editor_priority_increase_ADDRESS:
		sprite_editor_priority_increase(step_amount);
		return;
	case sprite_editor_priority_decrease_ADDRESS:
		sprite_editor_priority_decrease(step_amount);
		return;
	case sprite_editor_priority_next_page_ADDRESS:
		sprite_editor_priority_next_page();
		return;
	case sprite_editor_priority_previous_page_ADDRESS:
		sprite_editor_priority_previous_page();
		return;
	}
}

/* Reads the edited sprite's fields from sprite RAM and redraws the editor's fields; it is the no-key
   handler of every page but the first and the code page. */
void sprite_editor_reload_and_draw(void)
{
	read_edited_sprite_fields();
	draw_sprite_editor_fields();
}

/* Adds the amount to the edited sprite's priority (kept to 0-127), writes the sprite's fields back and
   redraws. */
void sprite_editor_priority_increase(uint8_t amount)
{
	sprite_editor_priority = (sprite_editor_priority + amount) & 0x7Fu;
	write_edited_sprite_fields();
	draw_sprite_editor_fields();
}

/* Subtracts the amount from the edited sprite's priority (kept to 0-127), writes the sprite's fields
   back and redraws. */
void sprite_editor_priority_decrease(uint8_t amount)
{
	sprite_editor_priority = (sprite_editor_priority - amount) & 0x7Fu;
	write_edited_sprite_fields();
	draw_sprite_editor_fields();
}

/* Moves the editor to the next page and redraws. */
void sprite_editor_priority_next_page(void)
{
	sprite_editor_page++;
	draw_sprite_editor_fields();
}

/* Moves the editor to the previous page and redraws. */
void sprite_editor_priority_previous_page(void)
{
	sprite_editor_page--;
	draw_sprite_editor_fields();
}

/* Handles the sprite editor's flags and size page by the keys read: no key reloads the display, then
   increase, decrease, next page or previous page. */
void sprite_editor_attributes_page(void)
{
	uint32_t handler_address = 0, step_amount = 0;

	handler_address = sprite_editor_attributes_key_handlers_ADDRESS;
	select_sprite_editor_handler(&step_amount, &handler_address);
	switch (handler_address)
	{
	case sprite_editor_reload_and_draw_ADDRESS:
		sprite_editor_reload_and_draw();
		return;
	case sprite_editor_attributes_increase_ADDRESS:
		sprite_editor_attributes_increase(step_amount);
		return;
	case sprite_editor_attributes_decrease_ADDRESS:
		sprite_editor_attributes_decrease(step_amount);
		return;
	case sprite_editor_attributes_next_page_ADDRESS:
		sprite_editor_attributes_next_page();
		return;
	case sprite_editor_attributes_previous_page_ADDRESS:
		sprite_editor_attributes_previous_page();
		return;
	}
}

/* Adds the amount to the edited sprite's flags and size byte, writes the sprite's fields back and
   redraws. */
void sprite_editor_attributes_increase(uint8_t amount)
{
	sprite_editor_attributes = (sprite_editor_attributes + amount) & 0xFFu;
	write_edited_sprite_fields();
	draw_sprite_editor_fields();
}

/* Subtracts the amount from the edited sprite's flags and size byte, writes the sprite's fields back and
   redraws. */
void sprite_editor_attributes_decrease(uint8_t amount)
{
	sprite_editor_attributes = (sprite_editor_attributes - amount) & 0xFFu;
	write_edited_sprite_fields();
	draw_sprite_editor_fields();
}

/* Moves the editor to the next page and redraws. */
void sprite_editor_attributes_next_page(void)
{
	sprite_editor_page++;
	draw_sprite_editor_fields();
}

/* Moves the editor to the previous page and redraws. */
void sprite_editor_attributes_previous_page(void)
{
	sprite_editor_page--;
	draw_sprite_editor_fields();
}

/* Handles the sprite editor's code page by the keys read: no key reloads the display, then increase or
   decrease the code by the code step (or by 256 while the first key is held), next page or previous
   page. */
void sprite_editor_code_page(void)
{
	uint16_t offset = 0;
	uint32_t handler_address = 0, scroll_state = 0;

	handler_address = sprite_editor_code_key_handlers_ADDRESS;
	select_sprite_editor_handler(&scroll_state, &handler_address);
	if ((uint16_t)scroll_state == 1u)
		offset = sprite_editor_code_step;
	else
		offset = 0x100u;
	switch (handler_address)
	{
	case sprite_editor_code_reload_and_draw_ADDRESS:
		sprite_editor_code_reload_and_draw();
		return;
	case sprite_editor_code_increase_ADDRESS:
		sprite_editor_code_increase(offset);
		return;
	case sprite_editor_code_decrease_ADDRESS:
		sprite_editor_code_decrease(offset);
		return;
	case sprite_editor_code_next_page_ADDRESS:
		sprite_editor_code_next_page();
		return;
	case sprite_editor_code_previous_page_ADDRESS:
		sprite_editor_code_previous_page();
		return;
	}
}

/* Reads the edited sprite's fields from sprite RAM and redraws the editor's fields; it is the code
   page's no-key handler. */
void sprite_editor_code_reload_and_draw(void)
{
	read_edited_sprite_fields();
	draw_sprite_editor_fields();
}

/* Adds the offset to the edited sprite's code after masking it with the negated code step, writes the
   sprite's fields back and redraws. */
void sprite_editor_code_increase(uint16_t offset)
{
	sprite_editor_code = (sprite_editor_code & (0u - sprite_editor_code_step)) + offset;
	write_edited_sprite_fields();
	draw_sprite_editor_fields();
}

/* Subtracts the offset from the edited sprite's code after masking it with the negated code step, writes
   the sprite's fields back and redraws. */
void sprite_editor_code_decrease(uint16_t offset)
{
	sprite_editor_code = (sprite_editor_code & (0u - sprite_editor_code_step)) - offset;
	write_edited_sprite_fields();
	draw_sprite_editor_fields();
}

/* Moves the editor to the next page and redraws. */
void sprite_editor_code_next_page(void)
{
	sprite_editor_page++;
	draw_sprite_editor_fields();
}

/* Moves the editor to the previous page and redraws. */
void sprite_editor_code_previous_page(void)
{
	sprite_editor_page--;
	draw_sprite_editor_fields();
}

/* Handles the sprite editor's colour page by the keys read: no key reloads the display, then increase,
   decrease, next page or previous page. */
void sprite_editor_colour_page(void)
{
	uint32_t command_address = 0, step_amount = 0;

	command_address = sprite_editor_colour_key_handlers_ADDRESS;
	select_sprite_editor_handler(&step_amount, &command_address);
	switch (command_address)
	{
	case sprite_editor_reload_and_draw_ADDRESS:
		sprite_editor_reload_and_draw();
		return;
	case sprite_editor_colour_increase_ADDRESS:
		sprite_editor_colour_increase(step_amount);
		return;
	case sprite_editor_colour_decrease_ADDRESS:
		sprite_editor_colour_decrease(step_amount);
		return;
	case sprite_editor_colour_next_page_ADDRESS:
		sprite_editor_colour_next_page();
		return;
	case sprite_editor_colour_previous_page_ADDRESS:
		sprite_editor_colour_previous_page();
		return;
	}
}

/* Adds the amount to the edited sprite's colour byte, writes the sprite's fields back and redraws. */
void sprite_editor_colour_increase(uint8_t amount)
{
	sprite_editor_colour = (sprite_editor_colour + amount) & 0xFFu;
	write_edited_sprite_fields();
	draw_sprite_editor_fields();
}

/* Subtracts the amount from the edited sprite's colour byte, writes the sprite's fields back and
   redraws. */
void sprite_editor_colour_decrease(uint8_t amount)
{
	sprite_editor_colour = (sprite_editor_colour - amount) & 0xFFu;
	write_edited_sprite_fields();
	draw_sprite_editor_fields();
}

/* Moves the editor to the next page and redraws. */
void sprite_editor_colour_next_page(void)
{
	sprite_editor_page++;
	draw_sprite_editor_fields();
}

/* Moves the editor to the previous page and redraws. */
void sprite_editor_colour_previous_page(void)
{
	sprite_editor_page--;
	draw_sprite_editor_fields();
}

/* Handles the sprite editor's x position page by the keys read: no key reloads the display, then
   increase, decrease, next page or previous page. */
void sprite_editor_x_page(void)
{
	uint32_t command_address = 0, step_amount = 0;

	command_address = sprite_editor_x_key_handlers_ADDRESS;
	select_sprite_editor_handler(&step_amount, &command_address);
	switch (command_address)
	{
	case sprite_editor_reload_and_draw_ADDRESS:
		sprite_editor_reload_and_draw();
		return;
	case sprite_editor_x_increase_ADDRESS:
		sprite_editor_x_increase(step_amount);
		return;
	case sprite_editor_x_decrease_ADDRESS:
		sprite_editor_x_decrease(step_amount);
		return;
	case sprite_editor_x_next_page_ADDRESS:
		sprite_editor_x_next_page();
		return;
	case sprite_editor_x_previous_page_ADDRESS:
		sprite_editor_x_previous_page();
		return;
	}
}

/* Adds the amount to the edited sprite's x position (kept to 10 bits), writes the sprite's fields back
   and redraws. */
void sprite_editor_x_increase(uint16_t amount)
{
	sprite_editor_x = (sprite_editor_x + amount) & 0x3FFu;
	write_edited_sprite_fields();
	draw_sprite_editor_fields();
}

/* Subtracts the amount from the edited sprite's x position (kept to 10 bits), writes the sprite's fields
   back and redraws. */
void sprite_editor_x_decrease(uint16_t amount)
{
	sprite_editor_x = (sprite_editor_x - amount) & 0x3FFu;
	write_edited_sprite_fields();
	draw_sprite_editor_fields();
}

/* Moves the editor to the next page and redraws. */
void sprite_editor_x_next_page(void)
{
	sprite_editor_page++;
	draw_sprite_editor_fields();
}

/* Moves the editor to the previous page and redraws. */
void sprite_editor_x_previous_page(void)
{
	sprite_editor_page--;
	draw_sprite_editor_fields();
}

/* Handles the sprite editor's y position page by the keys read: no key reloads the display, then
   increase, decrease, next page or previous page. */
void sprite_editor_y_page(void)
{
	uint32_t command_address = 0, step_amount = 0;

	command_address = sprite_editor_y_key_handlers_ADDRESS;
	select_sprite_editor_handler(&step_amount, &command_address);
	switch (command_address)
	{
	case sprite_editor_reload_and_draw_ADDRESS:
		sprite_editor_reload_and_draw();
		return;
	case sprite_editor_y_increase_ADDRESS:
		sprite_editor_y_increase(step_amount);
		return;
	case sprite_editor_y_decrease_ADDRESS:
		sprite_editor_y_decrease(step_amount);
		return;
	case sprite_editor_y_next_page_ADDRESS:
		sprite_editor_y_next_page();
		return;
	case sprite_editor_y_previous_page_ADDRESS:
		sprite_editor_y_previous_page();
		return;
	}
}

/* Adds the amount to the edited sprite's y position (kept to 10 bits), writes the sprite's fields back
   and redraws. */
void sprite_editor_y_increase(uint16_t amount)
{
	sprite_editor_y = (sprite_editor_y + amount) & 0x3FFu;
	write_edited_sprite_fields();
	draw_sprite_editor_fields();
}

/* Subtracts the amount from the edited sprite's y position (kept to 10 bits), writes the sprite's fields
   back and redraws. */
void sprite_editor_y_decrease(uint16_t amount)
{
	sprite_editor_y = (sprite_editor_y - amount) & 0x3FFu;
	write_edited_sprite_fields();
	draw_sprite_editor_fields();
}

/* Moves the editor to the next page and redraws. */
void sprite_editor_y_next_page(void)
{
	sprite_editor_page++;
	draw_sprite_editor_fields();
}

/* Moves the editor to the previous page and redraws. */
void sprite_editor_y_previous_page(void)
{
	sprite_editor_page--;
	draw_sprite_editor_fields();
}

/* Handles the sprite editor's vertical zoom page by the keys read: no key reloads the display, then
   increase, decrease, next page or previous page. */
void sprite_editor_zoom_y_page(void)
{
	uint32_t command_address = 0, step_amount = 0;

	command_address = sprite_editor_zoom_y_key_handlers_ADDRESS;
	select_sprite_editor_handler(&step_amount, &command_address);
	switch (command_address)
	{
	case sprite_editor_reload_and_draw_ADDRESS:
		sprite_editor_reload_and_draw();
		return;
	case sprite_editor_zoom_y_increase_ADDRESS:
		sprite_editor_zoom_y_increase(step_amount);
		return;
	case sprite_editor_zoom_y_decrease_ADDRESS:
		sprite_editor_zoom_y_decrease(step_amount);
		return;
	case sprite_editor_zoom_y_next_page_ADDRESS:
		sprite_editor_zoom_y_next_page();
		return;
	case sprite_editor_zoom_y_previous_page_ADDRESS:
		sprite_editor_zoom_y_previous_page();
		return;
	}
}

/* Adds the amount to the edited sprite's vertical zoom (kept to 9 bits), writes the sprite's fields back
   and redraws. */
void sprite_editor_zoom_y_increase(uint16_t amount)
{
	sprite_editor_zoom_y = (sprite_editor_zoom_y + amount) & 0x1FFu;
	write_edited_sprite_fields();
	draw_sprite_editor_fields();
}

/* Subtracts the amount from the edited sprite's vertical zoom (kept to 9 bits), writes the sprite's
   fields back and redraws. */
void sprite_editor_zoom_y_decrease(uint16_t amount)
{
	sprite_editor_zoom_y = (sprite_editor_zoom_y - amount) & 0x1FFu;
	write_edited_sprite_fields();
	draw_sprite_editor_fields();
}

/* Moves the editor to the next page and redraws. */
void sprite_editor_zoom_y_next_page(void)
{
	sprite_editor_page++;
	draw_sprite_editor_fields();
}

/* Moves the editor to the previous page and redraws. */
void sprite_editor_zoom_y_previous_page(void)
{
	sprite_editor_page--;
	draw_sprite_editor_fields();
}

/* Handles the sprite editor's horizontal zoom page by the keys read: no key reloads the display, then
   increase, decrease, next page or previous page. */
void sprite_editor_zoom_x_page(void)
{
	uint32_t command_address = 0, step_amount = 0;

	command_address = sprite_editor_zoom_x_key_handlers_ADDRESS;
	select_sprite_editor_handler(&step_amount, &command_address);
	switch (command_address)
	{
	case sprite_editor_reload_and_draw_ADDRESS:
		sprite_editor_reload_and_draw();
		return;
	case sprite_editor_zoom_x_increase_ADDRESS:
		sprite_editor_zoom_x_increase(step_amount);
		return;
	case sprite_editor_zoom_x_decrease_ADDRESS:
		sprite_editor_zoom_x_decrease(step_amount);
		return;
	case sprite_editor_zoom_x_next_page_ADDRESS:
		sprite_editor_zoom_x_next_page();
		return;
	case sprite_editor_zoom_x_previous_page_ADDRESS:
		sprite_editor_zoom_x_previous_page();
		return;
	}
}

/* Adds the amount to the edited sprite's horizontal zoom (kept to 9 bits), writes the sprite's fields
   back and redraws. */
void sprite_editor_zoom_x_increase(uint16_t amount)
{
	sprite_editor_zoom_x = (sprite_editor_zoom_x + amount) & 0x1FFu;
	write_edited_sprite_fields();
	draw_sprite_editor_fields();
}

/* Subtracts the amount from the edited sprite's horizontal zoom (kept to 9 bits), writes the sprite's
   fields back and redraws. */
void sprite_editor_zoom_x_decrease(uint16_t amount)
{
	sprite_editor_zoom_x = (sprite_editor_zoom_x - amount) & 0x1FFu;
	write_edited_sprite_fields();
	draw_sprite_editor_fields();
}

/* Moves the editor to the next page and redraws. */
void sprite_editor_zoom_x_next_page(void)
{
	sprite_editor_page++;
	draw_sprite_editor_fields();
}

/* Moves the editor to the previous page and redraws. */
void sprite_editor_zoom_x_previous_page(void)
{
	sprite_editor_page--;
	draw_sprite_editor_fields();
}

/* Handles the sprite editor's effect page by the keys read: no key reloads the display, then increase,
   decrease, next page or previous page. */
void sprite_editor_effect_page(void)
{
	uint32_t handler_address = 0, step_amount = 0;

	handler_address = sprite_editor_effect_key_handlers_ADDRESS;
	select_sprite_editor_handler(&step_amount, &handler_address);
	switch (handler_address)
	{
	case sprite_editor_reload_and_draw_ADDRESS:
		sprite_editor_reload_and_draw();
		return;
	case sprite_editor_effect_increase_ADDRESS:
		sprite_editor_effect_increase(step_amount);
		return;
	case sprite_editor_effect_decrease_ADDRESS:
		sprite_editor_effect_decrease(step_amount);
		return;
	case sprite_editor_effect_next_page_ADDRESS:
		sprite_editor_effect_next_page();
		return;
	case sprite_editor_effect_previous_page_ADDRESS:
		sprite_editor_effect_previous_page();
		return;
	}
}

/* Adds the count to the edited sprite's effect value (kept to 0-3), writes the sprite's fields back and
   redraws. */
void sprite_editor_effect_increase(uint8_t count)
{
	sprite_editor_effect = (sprite_editor_effect + count) & 3u;
	write_edited_sprite_fields();
	draw_sprite_editor_fields();
}

/* Subtracts the count from the edited sprite's effect value (kept to 0-3), writes the sprite's fields
   back and redraws. */
void sprite_editor_effect_decrease(uint8_t count)
{
	sprite_editor_effect = (sprite_editor_effect - count) & 3u;
	write_edited_sprite_fields();
	draw_sprite_editor_fields();
}

/* Moves the editor to the next page and redraws. */
void sprite_editor_effect_next_page(void)
{
	sprite_editor_page++;
	draw_sprite_editor_fields();
}

/* Moves the editor to the previous page and redraws. */
void sprite_editor_effect_previous_page(void)
{
	sprite_editor_page--;
	draw_sprite_editor_fields();
}

/* Handles the sprite editor's code step page by the keys read: no key reloads the display, then increase
   or decrease the code step, go back to the first page or go to the previous page. */
void sprite_editor_code_step_page(void)
{
	uint32_t handler_address = 0, step_amount = 0;

	handler_address = sprite_editor_code_step_key_handlers_ADDRESS;
	select_sprite_editor_handler(&step_amount, &handler_address);
	switch (handler_address)
	{
	case sprite_editor_reload_and_draw_ADDRESS:
		sprite_editor_reload_and_draw();
		return;
	case sprite_editor_code_step_increase_ADDRESS:
		sprite_editor_code_step_increase(step_amount);
		return;
	case sprite_editor_code_step_decrease_ADDRESS:
		sprite_editor_code_step_decrease(step_amount);
		return;
	case sprite_editor_code_step_first_page_ADDRESS:
		sprite_editor_code_step_first_page();
		return;
	case sprite_editor_code_step_previous_page_ADDRESS:
		sprite_editor_code_step_previous_page();
		return;
	}
}

/* Adds the step to the editor's code step (kept to 1-255, a result of zero becomes 1), writes the
   sprite's fields back and redraws. */
void sprite_editor_code_step_increase(uint8_t step)
{
	uint16_t new_code_step = 0;
	uint16_t stepped_index = 0;

	stepped_index = (sprite_editor_code_step + step) & 0xFFu;
	new_code_step = stepped_index;
	if (stepped_index == 0u)
		new_code_step = 1u;
	sprite_editor_code_step = new_code_step;
	write_edited_sprite_fields();
	draw_sprite_editor_fields();
}

/* Subtracts the step from the editor's code step (kept to 1-255, a result of zero becomes 255), writes
   the sprite's fields back and redraws. */
void sprite_editor_code_step_decrease(uint8_t step)
{
	uint16_t new_code_step = 0;
	uint16_t stepped_index = 0;

	stepped_index = (sprite_editor_code_step - step) & 0xFFu;
	new_code_step = stepped_index;
	if (stepped_index == 0u)
		new_code_step = 0xFFu;
	sprite_editor_code_step = new_code_step;
	write_edited_sprite_fields();
	draw_sprite_editor_fields();
}

/* Sets the editor's page back to the first page and redraws. */
void sprite_editor_code_step_first_page(void)
{
	sprite_editor_page = 0u;
	draw_sprite_editor_fields();
}

/* Moves the editor to the previous page and redraws. */
void sprite_editor_code_step_previous_page(void)
{
	sprite_editor_page--;
	draw_sprite_editor_fields();
}

/* Reads player 1's keys for the sprite editor into the step amount and the pressed key number, and
   replaces the table pointer with the handler address in the table's entry for that key. */
void select_sprite_editor_handler(uint32_t *p_scroll_state, uint32_t *p_table)
{
	uint32_t pressed_key_number = 0;

	sprite_editor_blink = 0u;
	*p_scroll_state = 1u;
	pressed_key_number = 0u;
	read_sprite_editor_controls(p_scroll_state, &pressed_key_number);
	*p_table = mem_read32(*p_table + (uint16_t)(pressed_key_number << 2));
}

/* Reads player 1's controls for the sprite editor: the first button makes the amount 16 instead of 1,
   the second makes the sprite blink, and the four directions give a key number 1 to 4 on the first
   press, repeating every 10 or 12 frames while held. */
void read_sprite_editor_controls(uint32_t *p_scroll_state, uint32_t *p_scroll_step)
{
	uint16_t scroll_state = (uint16_t)*p_scroll_state;
	uint16_t scroll_step = (uint16_t)*p_scroll_step;
	uint16_t repeat_left_key_one = 0, repeat_left_key_two = 0, repeat_left_key_three = 0, repeat_left_key_four = 0;

	if ((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons & 0x10u) != 0u)
		scroll_state = 0x10u;
	if ((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons & 0x20u) != 0u)
		sprite_editor_blink = 1u;
	if ((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons & 4u) != 0u)
	{
		if ((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(4))->buttons & 4u) == 0u)
		{
			scroll_step = 1u;
			sprite_editor_repeat = 0xAu;
		}
		else
		{
			repeat_left_key_one = sprite_editor_repeat;
			sprite_editor_repeat = repeat_left_key_one - 1u;
			if (repeat_left_key_one == 1u)
			{
				scroll_step = 1u;
				sprite_editor_repeat = 0xAu;
			}
		}
	}
	else if ((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons & 8u) != 0u)
	{
		if ((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(4))->buttons & 8u) == 0u)
		{
			scroll_step = 2u;
			sprite_editor_repeat = 0xAu;
		}
		else
		{
			repeat_left_key_two = sprite_editor_repeat;
			sprite_editor_repeat = repeat_left_key_two - 1u;
			if (repeat_left_key_two == 1u)
			{
				scroll_step = 2u;
				sprite_editor_repeat = 0xAu;
			}
		}
	}
	else if ((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons & 2u) != 0u)
	{
		if ((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(4))->buttons & 2u) == 0u)
		{
			scroll_step = 3u;
			sprite_editor_repeat = 0xCu;
		}
		else
		{
			repeat_left_key_three = sprite_editor_repeat;
			sprite_editor_repeat = repeat_left_key_three - 1u;
			if (repeat_left_key_three == 1u)
			{
				scroll_step = 3u;
				sprite_editor_repeat = 0xCu;
			}
		}
	}
	else if ((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(0))->buttons & 1u) != 0u)
	{
		if ((CONTROLS_BYTE(CONTROLS_BYTE_ADDRESS(4))->buttons & 1u) == 0u)
		{
			scroll_step = 4u;
			sprite_editor_repeat = 0xCu;
		}
		else
		{
			repeat_left_key_four = sprite_editor_repeat;
			sprite_editor_repeat = repeat_left_key_four - 1u;
			if (repeat_left_key_four == 1u)
			{
				scroll_step = 4u;
				sprite_editor_repeat = 0xCu;
			}
		}
	}
	*p_scroll_state = (*p_scroll_state & 0xFFFF0000u) | scroll_state;
	*p_scroll_step = (*p_scroll_step & 0xFFFF0000u) | scroll_step;
}

/* Copies the edited sprite's priority, flags and size, code, colour, x, y, vertical zoom, horizontal
   zoom and effect from sprite RAM into the editor's variables. */
void read_edited_sprite_fields(void)
{
	uint32_t scroll_address = 0;

	scroll_address = get_edited_sprite_address();
	sprite_editor_priority = (sprite_editor_priority & 0xFF00u) | (mem_read8(scroll_address + 1u) & 0xFFu);
	sprite_editor_attributes = (sprite_editor_attributes & 0xFF00u) | (mem_read8(scroll_address) & 0xFFu);
	sprite_editor_code = mem_read16(scroll_address + 4u);
	sprite_editor_colour = (sprite_editor_colour & 0xFF00u) | (mem_read8(scroll_address + 0x19u) & 0xFFu);
	sprite_editor_x = mem_read16(scroll_address + 0xCu);
	sprite_editor_y = mem_read16(scroll_address + 8u);
	sprite_editor_zoom_y = mem_read16(scroll_address + 0x10u);
	sprite_editor_zoom_x = mem_read16(scroll_address + 0x14u);
	sprite_editor_effect = (sprite_editor_effect & 0xFF00u) | (mem_read8(scroll_address + 0x18u) & 0xFFu);
}

/* Writes the editor's variables for priority, flags and size, code, colour, x, y, vertical zoom,
   horizontal zoom and effect back into the edited sprite in sprite RAM. */
void write_edited_sprite_fields(void)
{
	uint32_t scroll_address = 0;

	scroll_address = get_edited_sprite_address();
	mem_write8(scroll_address + 1u, (uint8_t)sprite_editor_priority);
	mem_write8(scroll_address, (uint8_t)sprite_editor_attributes);
	mem_write16(scroll_address + 4u, sprite_editor_code);
	mem_write8(scroll_address + 0x19u, (uint8_t)sprite_editor_colour);
	mem_write16(scroll_address + 0xCu, sprite_editor_x);
	mem_write16(scroll_address + 8u, sprite_editor_y);
	mem_write16(scroll_address + 0x10u, sprite_editor_zoom_y);
	mem_write16(scroll_address + 0x14u, sprite_editor_zoom_x);
	mem_write8(scroll_address + 0x18u, (uint8_t)sprite_editor_effect);
}

/* Reads the edited sprite's flags byte from sprite RAM into sprite_editor_flags. */
void read_edited_sprite_flags(void)
{
	uint32_t scroll_address = 0;

	scroll_address = get_edited_sprite_address();
	sprite_editor_flags = mem_read8(scroll_address);
}

/* When the sprite's flags byte had its visible bit set, writes the saved flags back, or while the blink
   key is held clears the visible bit and sets it again on odd frames so the sprite blinks. */
void blink_edited_sprite(void)
{
	uint32_t scroll_address = 0;

	if ((sprite_editor_flags & 0x80u) == 0u)
		return;
	if (sprite_editor_blink == 0u)
	{
		write_edited_sprite_flags();
		return;
	}
	scroll_address = get_edited_sprite_address();
	mem_write8(scroll_address, mem_read8(scroll_address) & 0x7Fu);
	if ((vblank_count & 1u) != 0u)
		mem_write8(scroll_address, mem_read8(scroll_address) | 0x80u);
}

/* Writes sprite_editor_flags back to the edited sprite's flags byte in sprite RAM. */
void write_edited_sprite_flags(void)
{
	uint32_t scroll_address = 0;

	scroll_address = get_edited_sprite_address();
	mem_write8(scroll_address, sprite_editor_flags);
}

/* Returns the sprite RAM address of the edited sprite (128 bytes per sprite) and its number's ninth bit. */
uint32_t get_edited_sprite_address(void)
{
	uint32_t edited_sprite_number = 0, scroll_address = 0;

	edited_sprite_number = sprite_editor_index;
	edited_sprite_number = (uint16_t)(edited_sprite_number << 7);
	scroll_address = 0x180000u + edited_sprite_number;
	return scroll_address;
}

/* Reads the editor's text template, then draws the value of each field (sprite number, priority, flags
   and size, code, colour, x, y, zooms, effect, code step) at its place, leaving out the current page's
   field on some frames so it blinks. */
void draw_sprite_editor_fields(void)
{
	uint8_t digit = 0;
	uint16_t score_value = 0;
	uint32_t buffer_pointer = 0, data_pointer = 0, ignored = 0;

	data_pointer = text_00c1c8_ADDRESS;
	draw_text_entry(&ignored, &data_pointer);
	if (sprite_editor_page != 0u || (vblank_count & 7u) != 0u)
	{
		score_value = sprite_editor_index;
		buffer_pointer = sprite_editor_index_field_position;
		write_two_digit_value_cells(score_value, buffer_pointer);
	}
	if (sprite_editor_page != 1u || (vblank_count & 7u) != 0u)
	{
		score_value = sprite_editor_priority;
		buffer_pointer = sprite_editor_priority_field_position;
		write_two_digit_value_cells(score_value, buffer_pointer);
	}
	if (sprite_editor_page != 2u || (vblank_count & 7u) != 0u)
	{
		score_value = sprite_editor_attributes;
		buffer_pointer = sprite_editor_attributes_field_position;
		write_two_digit_value_cells(score_value, buffer_pointer);
	}
	if (sprite_editor_page != 3u || (vblank_count & 7u) != 0u)
	{
		score_value = sprite_editor_code;
		buffer_pointer = sprite_editor_code_field_position;
		write_four_digit_value_cells(score_value, buffer_pointer);
	}
	if (sprite_editor_page != 4u || (vblank_count & 7u) != 0u)
	{
		score_value = sprite_editor_colour;
		buffer_pointer = sprite_editor_colour_field_position;
		write_two_digit_value_cells(score_value, buffer_pointer);
	}
	if (sprite_editor_page != 5u || (vblank_count & 7u) != 0u)
	{
		score_value = sprite_editor_x;
		buffer_pointer = sprite_editor_x_field_position;
		write_three_digit_value_cells(score_value, buffer_pointer);
	}
	if (sprite_editor_page != 6u || (vblank_count & 7u) != 0u)
	{
		score_value = sprite_editor_y;
		buffer_pointer = sprite_editor_y_field_position;
		write_three_digit_value_cells(score_value, buffer_pointer);
	}
	if (sprite_editor_page != 7u || (vblank_count & 7u) != 0u)
	{
		score_value = sprite_editor_zoom_y;
		buffer_pointer = sprite_editor_zoom_y_field_position;
		write_three_digit_value_cells(score_value, buffer_pointer);
	}
	if (sprite_editor_page != 8u || (vblank_count & 7u) != 0u)
	{
		score_value = sprite_editor_zoom_x;
		buffer_pointer = sprite_editor_zoom_x_field_position;
		write_three_digit_value_cells(score_value, buffer_pointer);
	}
	if (sprite_editor_page != 9u || (vblank_count & 7u) != 0u)
	{
		digit = sprite_editor_effect;
		buffer_pointer = sprite_editor_effect_field_position;
		write_one_digit_value_cell(digit, buffer_pointer);
	}
	if (sprite_editor_page != 0xAu || (vblank_count & 7u) != 0u)
	{
		score_value = sprite_editor_code_step;
		buffer_pointer = sprite_editor_code_step_field_position;
		write_two_digit_value_cells(score_value, buffer_pointer);
	}
}
