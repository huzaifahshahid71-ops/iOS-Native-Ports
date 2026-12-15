/**
 *    Name:        scenes/screens.c
 *    Description: the screens between the game's phases
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the end sequence of the stage just played, chosen by stage_number: the first, sixth and eighth
   stages use a plain clear-and-reset routine, the second and fifth a scripted sequence, and the third,
   fourth and seventh brighten the screen and run stage frames until boss_encounter_state is zero. */
void dispatch_stage_end_sequence(uint32_t event_data, uint32_t event_data2, uint32_t event_data3, uint32_t event_data4, uint32_t event_data5)
{
	switch (stage_number)
	{
	case 0:
		run_first_stage_end();
		break;
	case 1:
	case 4:
		run_second_and_fifth_stage_end(event_data, event_data3, event_data4, event_data5);
		break;
	case 2:
		run_third_stage_end(event_data, event_data2, event_data3, event_data4, event_data5);
		break;
	case 3:
		run_fourth_stage_end(event_data, event_data2, event_data3, event_data4, event_data5);
		break;
	case 5:
		run_sixth_stage_end();
		break;
	case 6:
		run_seventh_stage_end(event_data, event_data2, event_data3, event_data4, event_data5);
		break;
	case 7:
		run_eighth_stage_end();
		break;
	}
}

/* Runs the first stage's end sequence by scene_substep: clear the screen, reset the scroll state, then
   move scene_step on. */
void run_first_stage_end(void)
{
	switch (scene_substep)
	{
	case 0:
		clear_screen_for_stage_end();
		return;
	case 1:
		reset_scroll_for_stage_end();
		return;
	case 2:
		finish_first_stage_end();
		return;
	}
}

/* Sends sound command zero, queues job 7, moves to the next scene_substep and clears all display RAM. */
void clear_screen_for_stage_end(void)
{
	uint8_t sound_byte = 0;
	uint16_t value = 0;

	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
	jobs_pending++;
	value = 7u;
	enqueue_job_word(value);
	scene_substep++;
	clear_all_display_ram();
}

/* Once the jobs are done, clears the dimming bits of board_output, resets the scroll state and moves to
   the next scene_substep. */
void reset_scroll_for_stage_end(void)
{
	uint8_t output_without_dimming = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if (jobs_pending == 0u)
	{
		output_without_dimming = board_output & 0xFu;
		board_output = output_without_dimming;
		io_write8(IO_1C0301, output_without_dimming);
		init_scroll_state(&ignored, &ignored_2);
		scene_substep++;
	}
}

/* Moves scene_step on by one, ending the first stage's end sequence. */
void finish_first_stage_end(void)
{
	scene_step++;
}

/* Runs the second and fifth stages' end sequence by scene_substep: 0 runs the scripted sequence while
   checking extra lives, 1 moves scene_step on. */
void run_second_and_fifth_stage_end(uint32_t event_data, uint32_t event_data3, uint32_t event_data4, uint32_t event_data5)
{
	switch (scene_substep)
	{
	case 0:
		run_scripted_sequence_with_extra_lives(event_data, event_data3, event_data4, event_data5);
		return;
	case 1:
		finish_second_and_fifth_stage_end();
		return;
	}
}

/* Runs the scripted sequence by its current phase and then checks extra lives for each player. */
void run_scripted_sequence_with_extra_lives(uint32_t event_data, uint32_t event_data3, uint32_t event_data4, uint32_t event_data5)
{
	dispatch_wave_display_state(event_data, event_data3, event_data4, event_data5);
	check_extra_lives();
}

/* Moves scene_step on by one, ending the second or fifth stage's end sequence. */
void finish_second_and_fifth_stage_end(void)
{
	scene_step++;
}

/* Runs the third stage's end sequence by scene_substep: 0 sends sound command zero, 1 brightens the
   screen, 2 runs stage frames with the enemy wave commands until boss_encounter_state is zero. */
void run_third_stage_end(uint32_t event_data, uint32_t event_data2, uint32_t event_data3, uint32_t event_data4, uint32_t event_data5)
{
	switch (scene_substep)
	{
	case 0:
		play_sound_effect_step();
		return;
	case 1:
		brighten_screen_in_steps();
		return;
	case 2:
		draw_score_and_dispatch_wave(event_data, event_data2, event_data3, event_data4, event_data5);
		return;
	}
}

/* Redraws the score digits, sends sound command zero, moves to the next scene_substep and clears
   step_timer. */
void play_sound_effect_step(void)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	draw_all_player_statuses(&ignored, &ignored_2, &ignored_3, &ignored_4);
	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
	scene_substep++;
	step_timer = 0u;
}

/* Redraws the score digits and counts step_timer down; every 8 frames it steps board_output's dimming
   down by one level, and once it is zero it moves to the next scene_substep. */
void brighten_screen_in_steps(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t frames_left = 0;

	draw_all_player_statuses(&ignored, &ignored_2, &ignored_3, &ignored_4);
	frames_left = step_timer;
	step_timer = frames_left - 1u;
	if (frames_left > 1u)
		return;
	if (board_output <= 0xFu)
	{
		scene_substep++;
		return;
	}
	board_output -= 0x10u;
	io_write8(IO_1C0301, board_output);
	step_timer = 8u;
}

/* Redraws the score digits, runs the next enemy wave command and a stage frame, and moves scene_step on
   once boss_encounter_state is zero. */
void draw_score_and_dispatch_wave(uint32_t event_data, uint32_t event_data2, uint32_t event_data3, uint32_t event_data4, uint32_t event_data5)
{
	uint32_t ignored = 0, score_digit_count = 0, wave_spawn_timer = 0;

	draw_all_player_statuses(&event_data4, &event_data5, &wave_spawn_timer, &score_digit_count);
	dispatch_wave_command(&event_data, &event_data4, &event_data5, &wave_spawn_timer, &score_digit_count, &ignored);
	run_stage_frame(event_data, event_data2, event_data3, event_data4, event_data5, wave_spawn_timer, score_digit_count);
	if (boss_encounter_state == 0u)
		scene_step++;
}

/* Runs the fourth stage's end sequence by scene_substep: 0 sends sound command zero, 1 removes the
   dimming, 2 runs the boss wave sequence, 3 moves scene_step on. */
void run_fourth_stage_end(uint32_t event_data, uint32_t event_data2, uint32_t event_data3, uint32_t event_data4, uint32_t event_data5)
{
	switch (scene_substep)
	{
	case 0:
		play_sound_effect_step();
		return;
	case 1:
		remove_dimming_and_clear_latch_bit();
		return;
	case 2:
		run_boss_wave_sequence_step(event_data, event_data2, event_data3, event_data4, event_data5);
		return;
	case 3:
		finish_fourth_stage_end();
		return;
	}
}

/* Redraws the score digits, clears all dimming in board_output, clears bit 4 of the output latch, sets a
   layer priority and moves to the next scene_substep. */
void remove_dimming_and_clear_latch_bit(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	draw_all_player_statuses(&ignored, &ignored_2, &ignored_3, &ignored_4);
	board_output &= 0xFu;
	io_write8(IO_1C0301, board_output);
	eeprom_port_latch &= 0xEFu;
	io_write8(IO_1C0201, eeprom_port_latch);
	io_write8(PRIORITY_5C070D, 0x20u);
	scene_substep++;
}

/* Redraws the score digits, updates the boss wave state and runs a stage frame; once
   boss_encounter_state is zero it sets bit 4 of the output latch, sets a layer priority, moves to the
   next scene_substep and clears step_timer. */
void run_boss_wave_sequence_step(uint32_t wave_entity, uint32_t extra_one, uint32_t extra_two, uint32_t spawn_delay, uint32_t speed_x)
{
	uint32_t score_digit_offset = 0, wave_speed_offset = 0;

	draw_all_player_statuses(&spawn_delay, &speed_x, &wave_speed_offset, &score_digit_offset);
	update_boss_wave_state(&wave_entity, &spawn_delay, &speed_x, &wave_speed_offset, &score_digit_offset);
	run_stage_frame(wave_entity, extra_one, extra_two, spawn_delay, speed_x, wave_speed_offset, score_digit_offset);
	if (boss_encounter_state == 0u)
	{
		eeprom_port_latch |= 0x10u;
		io_write8(IO_1C0201, eeprom_port_latch);
		io_write8(PRIORITY_5C070D, 0x32u);
		scene_substep++;
		step_timer = 0u;
	}
}

/* Moves scene_step on by one, ending the fourth stage's end sequence. */
void finish_fourth_stage_end(void)
{
	scene_step++;
}

/* Runs the sixth stage's end sequence by scene_substep: clear the screen, reset the scroll state, then
   move scene_step on. */
void run_sixth_stage_end(void)
{
	switch (scene_substep)
	{
	case 0:
		clear_screen_for_stage_end();
		return;
	case 1:
		reset_scroll_for_stage_end();
		return;
	case 2:
		finish_sixth_stage_end();
		return;
	}
}

/* Moves scene_step on by one, ending the sixth stage's end sequence. */
void finish_sixth_stage_end(void)
{
	scene_step++;
}

/* Runs the seventh stage's end sequence by scene_substep: 0 sends sound command zero, 1 brightens the
   screen, 2 runs the boss group step. */
void run_seventh_stage_end(uint32_t extra_one, uint32_t extra_two, uint32_t extra_three, uint32_t extra_four, uint32_t extra_five)
{
	switch (scene_substep)
	{
	case 0:
		play_sound_effect_step();
		return;
	case 1:
		brighten_screen_in_steps();
		return;
	case 2:
		step_boss_group_wave(extra_one, extra_two, extra_three, extra_four, extra_five);
		return;
	}
}

/* Redraws the score digits, processes the boss group state, runs a stage frame and moves scene_step on
   once boss_encounter_state is zero. */
void step_boss_group_wave(uint32_t extra_one, uint32_t extra_two, uint32_t extra_three, uint32_t extra_four, uint32_t extra_five)
{
	uint32_t score_digit_x_offset = 0, score_digit_y_offset = 0;

	draw_all_player_statuses(&extra_four, &extra_five, &score_digit_x_offset, &score_digit_y_offset);
	process_boss_group_state();
	run_stage_frame(extra_one, extra_two, extra_three, extra_four, extra_five, score_digit_x_offset, score_digit_y_offset);
	if (boss_encounter_state == 0u)
		scene_step++;
}

/* Runs the eighth stage's end sequence by scene_substep: clear the screen, reset the scroll state, then
   move scene_step on. */
void run_eighth_stage_end(void)
{
	switch (scene_substep)
	{
	case 0:
		clear_screen_for_stage_end();
		return;
	case 1:
		reset_scroll_for_stage_end();
		return;
	case 2:
		advance_event_frame();
		return;
	}
}

/* Moves the scene on to its next step by incrementing scene_step. */
void advance_event_frame(void)
{
	scene_step++;
}

/* Draws the score digit row, then runs the bonus stage results step chosen by scene_minor_step: raise
   the screen dimming, draw the total labels, show each player's hits, show the rewards, pay the bonus
   into the scores, and move on to the next scene substep. */
void dispatch_screen_phase(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	draw_all_player_statuses(&ignored, &ignored_2, &ignored_3, &ignored_4);
	switch (scene_minor_step)
	{
	case 0:
		raise_screen_dimming_step();
		return;
	case 1:
		draw_bonus_total_labels();
		return;
	case 2:
		draw_bonus_hit_results();
		return;
	case 3:
		draw_bonus_reward_scores();
		return;
	case 4:
		pay_out_bonus_to_scores();
		return;
	case 5:
		reset_stage_subcounters();
		return;
	}
}

/* Counts down subsubstep_timer; when it runs out, raises the screen dimming in board_output by one step
   (4 frames per step) and, once the dimming is at its highest, moves to the next minor step with an
   8-frame wait. */
void raise_screen_dimming_step(void)
{
	uint8_t remaining = 0;

	remaining = subsubstep_timer;
	subsubstep_timer = remaining - 1u;
	if (remaining > 1u)
		return;
	if (board_output >= 0x70u)
	{
		scene_minor_step++;
		subsubstep_timer = 8u;
		return;
	}
	board_output += 0x10u;
	io_write8(IO_1C0301, board_output);
	subsubstep_timer = 4u;
}

/* On a timer expiry, draws the total score and one-up text labels for all four players, then increments
   the bonus sub-step and resets the timer. */
void draw_bonus_total_labels(void)
{
	uint32_t ignored = 0, ignored_2 = 0, record = 0;
	uint8_t timer_countdown = 0;

	timer_countdown = subsubstep_timer;
	subsubstep_timer = timer_countdown - 1u;
	if (timer_countdown == 1u)
	{
		record = bonus_total_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		record = bonus_1up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		record = bonus_2up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		record = bonus_3up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		record = bonus_4up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		scene_minor_step++;
		subsubstep_timer = 0xA0u;
	}
}

/* Counts down subsubstep_timer, moving to the next minor step when it runs out; meanwhile it blinks each
   playing player's hits line, clearing it for part of every 16 frames and otherwise drawing the hit
   count, or the perfect text when the player hit 50. */
void draw_bonus_hit_results(void)
{
	uint8_t priority = 0, score_value = 0;
	uint32_t a4 = 0, command_data = 0, hit_count_cursor = 0, hits_row_cursor = 0, hits_text_cursor = 0, ignored = 0, ignored_2 = 0, record = 0;
	uint8_t substep_countdown = 0;

	substep_countdown = subsubstep_timer;
	subsubstep_timer = substep_countdown - 1u;
	if (substep_countdown == 1u)
	{
		scene_minor_step++;
		return;
	}
	if ((subsubstep_timer & 0xFu) < 4u)
	{
		if ((players_playing & 1u) != 0u)
		{
			command_data = bonus_hits_1up_text_ADDRESS;
			clear_score_display(command_data);
		}
		if ((players_playing & 2u) != 0u)
		{
			command_data = bonus_hits_2up_text_ADDRESS;
			clear_score_display(command_data);
		}
		if ((players_playing & 4u) != 0u)
		{
			command_data = bonus_hits_3up_text_ADDRESS;
			clear_score_display(command_data);
		}
		if ((players_playing & 8u) != 0u)
		{
			command_data = bonus_hits_4up_text_ADDRESS;
			clear_score_display(command_data);
		}
		return;
	}
	if ((players_playing & 1u) != 0u)
	{
		if (bonus_hits_p1 != 0x32u)
		{
			record = bonus_hits_1up_text_ADDRESS;
			draw_mixed_score_record(record, &ignored, &ignored_2);
			priority = bonus_hits_p1_text_priority[0];
			score_value = bonus_hits_p1;
			hit_count_cursor = bonus_hits_1up_text + 0x10u;
			tile_ram_cursor = hit_count_cursor;
			clear_text_tile_and_draw_row(priority, score_value, hit_count_cursor);
		}
		else
		{
			record = bonus_perfect_1up_text_ADDRESS;
			draw_mixed_score_record(record, &ignored, &ignored_2);
		}
	}
	if ((players_playing & 2u) != 0u)
	{
		if (bonus_hits_p2 != 0x32u)
		{
			record = bonus_hits_2up_text_ADDRESS;
			draw_mixed_score_record(record, &ignored, &ignored_2);
			priority = bonus_hits_p2_text_priority[0];
			score_value = bonus_hits_p2;
			hits_text_cursor = bonus_hits_2up_text + 0x10u;
			tile_ram_cursor = hits_text_cursor;
			clear_text_tile_and_draw_row(priority, score_value, hits_text_cursor);
		}
		else
		{
			record = bonus_perfect_2up_text_ADDRESS;
			draw_mixed_score_record(record, &ignored, &ignored_2);
		}
	}
	if ((players_playing & 4u) != 0u)
	{
		if (bonus_hits_p3 != 0x32u)
		{
			record = bonus_hits_3up_text_ADDRESS;
			draw_mixed_score_record(record, &ignored, &ignored_2);
			priority = bonus_hits_p3_text_priority[0];
			score_value = bonus_hits_p3;
			hits_row_cursor = bonus_hits_3up_text + 0x10u;
			tile_ram_cursor = hits_row_cursor;
			clear_text_tile_and_draw_row(priority, score_value, hits_row_cursor);
		}
		else
		{
			record = bonus_perfect_3up_text_ADDRESS;
			draw_mixed_score_record(record, &ignored, &ignored_2);
		}
	}
	if ((players_playing & 8u) == 0u)
		return;
	if (bonus_hits_p4 != 0x32u)
	{
		record = bonus_hits_4up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		priority = bonus_hits_p4_text_priority[0];
		score_value = bonus_hits_p4;
		a4 = bonus_hits_4up_text + 0x10u;
		tile_ram_cursor = a4;
		clear_text_tile_and_draw_row(priority, score_value, a4);
	}
	else
	{
		record = bonus_perfect_4up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
	}
}

/* Draws the bonus reward text and, for each playing player, the bonus of 300 points per hit (a perfect
   50 hits counts double), and stores the amount to pay out as hits times 3 in bonus_payout; then moves
   to the next minor step. */
void draw_bonus_reward_scores(void)
{
	uint8_t priority = 0;
	uint16_t bonus_hits_counted = 0, bonus_points = 0, d7 = 0, hits_for_payout = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, record = 0, record_tile_position = 0, reward_row_tile_cursor = 0, score_row_tile_cursor = 0;

	record = bonus_reward_text_ADDRESS;
	draw_mixed_score_record(record, &ignored, &ignored_2);
	if ((players_playing & 1u) != 0u)
	{
		record = text_006fae_ADDRESS;
		draw_mixed_score_record(record, &record_tile_position, &ignored_2);
		bonus_points = bonus_hits_p1;
		if (bonus_points == 0x32u)
		{
			bonus_points = (uint8_t)(bonus_points << 1);
			bonus_hits_p1 = bonus_points;
		}
		bonus_points = bonus_points * 0x12Cu;
		priority = 3u;
		draw_bonus_score_row(priority, bonus_points, record_tile_position);
		bonus_payout_p1 = bonus_hits_p1 * 3u;
	}
	if ((players_playing & 2u) != 0u)
	{
		record = text_006fb6_ADDRESS;
		draw_mixed_score_record(record, &score_row_tile_cursor, &ignored_2);
		bonus_hits_counted = bonus_hits_p2;
		if (bonus_hits_counted == 0x32u)
		{
			bonus_hits_counted = (uint8_t)(bonus_hits_counted << 1);
			bonus_hits_p2 = bonus_hits_counted;
		}
		bonus_hits_counted = bonus_hits_counted * 0x12Cu;
		priority = 3u;
		draw_bonus_score_row(priority, bonus_hits_counted, score_row_tile_cursor);
		bonus_payout_p2 = bonus_hits_p2 * 3u;
	}
	if ((players_playing & 4u) != 0u)
	{
		record = text_006fbe_ADDRESS;
		draw_mixed_score_record(record, &reward_row_tile_cursor, &ignored_2);
		hits_for_payout = bonus_hits_p3;
		if (hits_for_payout == 0x32u)
		{
			hits_for_payout = (uint8_t)(hits_for_payout << 1);
			bonus_hits_p3 = hits_for_payout;
		}
		hits_for_payout = hits_for_payout * 0x12Cu;
		priority = 3u;
		draw_bonus_score_row(priority, hits_for_payout, reward_row_tile_cursor);
		bonus_payout_p3 = bonus_hits_p3 * 3u;
	}
	if ((players_playing & 8u) == 0u)
	{
		scene_minor_step++;
		subsubstep_timer = 0x20u;
		minor_step_timer = 0u;
		return;
	}
	record = text_006fc6_ADDRESS;
	draw_mixed_score_record(record, &a4, &ignored_2);
	d7 = bonus_hits_p4;
	if (d7 == 0x32u)
	{
		d7 = (uint8_t)(d7 << 1);
		bonus_hits_p4 = d7;
	}
	d7 = d7 * 0x12Cu;
	priority = 3u;
	draw_bonus_score_row(priority, d7, a4);
	bonus_payout_p4 = bonus_hits_p4 * 3u;
	scene_minor_step++;
	subsubstep_timer = 0x20u;
	minor_step_timer = 0u;
}

/* Every 2 frames queues a score update job for each playing player whose bonus_payout is not empty and
   counts that payout down, plays a tick sound on every other pass, and moves to the next minor step once
   all four payouts are zero. */
void pay_out_bonus_to_scores(void)
{
	uint8_t sound_byte = 0;
	uint16_t value = 0;
	uint8_t subsubstep_countdown = 0;

	subsubstep_countdown = subsubstep_timer;
	subsubstep_timer = subsubstep_countdown - 1u;
	if (subsubstep_countdown > 1u)
		return;
	if ((players_playing & 1u) != 0u && bonus_payout_p1 != 0u)
	{
		value = 0x412u;
		enqueue_job_word(value);
		bonus_payout_p1--;
	}
	if ((players_playing & 2u) != 0u && bonus_payout_p2 != 0u)
	{
		value = 0x422u;
		enqueue_job_word(value);
		bonus_payout_p2--;
	}
	if ((players_playing & 4u) != 0u && bonus_payout_p3 != 0u)
	{
		value = 0x442u;
		enqueue_job_word(value);
		bonus_payout_p3--;
	}
	if ((players_playing & 8u) != 0u && bonus_payout_p4 != 0u)
	{
		value = 0x482u;
		enqueue_job_word(value);
		bonus_payout_p4--;
	}
	if ((minor_step_timer & 1u) == 0u)
	{
		sound_byte = 0x25u;
		queue_or_play_sound(sound_byte, 0u);
	}
	subsubstep_timer = 2u;
	minor_step_timer--;
	if ((uint16_t)(bonus_payout_p1 + bonus_payout_p2 + bonus_payout_p3 + bonus_payout_p4) == 0u)
	{
		scene_minor_step++;
		subsubstep_timer = 0x10u;
	}
}

/* Counts down subsubstep_timer; when it runs out, moves the scene on to its next substep and clears
   scene_subsubstep and scene_minor_step. */
void reset_stage_subcounters(void)
{
	uint8_t saved_subsubstep_timer = 0;

	saved_subsubstep_timer = subsubstep_timer;
	subsubstep_timer = saved_subsubstep_timer - 1u;
	if (saved_subsubstep_timer == 1u)
	{
		scene_substep++;
		scene_subsubstep = 0u;
		scene_minor_step = 0u;
	}
}
