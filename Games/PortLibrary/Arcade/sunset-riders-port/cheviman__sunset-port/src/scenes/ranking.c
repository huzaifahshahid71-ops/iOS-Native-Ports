/**
 *    Name:        scenes/ranking.c
 *    Description: the ranking: the players' names and scores
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs one frame of game_scene 4: flashes the layer priorities while the screen flash timer runs,
   processes the display list and scroll layers, then by scene_step runs normal play, one of the bounty
   tally steps or the hand-over to the stage-end scene, and finally checks extra lives, the end of play
   and player joins. */
void run_main_game_loop(uint32_t stage_state, uint32_t display_list, uint32_t camera_state)
{
	uint8_t flash_timer_copy = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t flash_timer_snapshot = 0;

	if (screen_flash_hold == 0u)
	{
		flash_timer_snapshot = screen_flash_timer;
		flash_timer_copy = flash_timer_snapshot;
		if (flash_timer_snapshot != 0u)
		{
			screen_flash_timer--;
			if ((flash_timer_copy & 3u) != 0u)
			{
				io_write8(PRIORITY_5C0713, 4u);
				io_write8(PRIORITY_5C0715, 0x25u);
			}
			else
			{
				io_write8(PRIORITY_5C0713, 0xCu);
				io_write8(PRIORITY_5C0715, 0x36u);
			}
			display_list = step_colour_cycles(display_list);
			update_game_controls(0u);
			propagate_pending_flag();
			empty_main_game_loop_hook();
			switch (scene_step)
			{
			case 0:
				run_gameplay_stage(stage_state, display_list, camera_state);
				break;
			case 1:
				compute_bounty_shares(stage_state, display_list, camera_state);
				break;
			case 2:
				run_tally_wait_frame(stage_state, display_list, camera_state);
				break;
			case 3:
				show_bounty_results_screen(stage_state, display_list, camera_state);
				break;
			case 4:
				pay_bounty_to_winner(stage_state, display_list, camera_state);
				break;
			case 5:
				end_bounty_tally_delay(stage_state, display_list, camera_state);
				break;
			case 6:
				finish_bounty_tally();
				break;
			}
			check_extra_lives();
			process_dying_players_and_continues();
			process_player_joins(&ignored, &ignored_2, &ignored_3, &ignored_4);
			return;
		}
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		display_list = step_colour_cycles(display_list);
		update_game_controls(0u);
		propagate_pending_flag();
		empty_main_game_loop_hook();
		switch (scene_step)
		{
		case 0:
			run_gameplay_stage(stage_state, display_list, camera_state);
			break;
		case 1:
			compute_bounty_shares(stage_state, display_list, camera_state);
			break;
		case 2:
			run_tally_wait_frame(stage_state, display_list, camera_state);
			break;
		case 3:
			show_bounty_results_screen(stage_state, display_list, camera_state);
			break;
		case 4:
			pay_bounty_to_winner(stage_state, display_list, camera_state);
			break;
		case 5:
			end_bounty_tally_delay(stage_state, display_list, camera_state);
			break;
		case 6:
			finish_bounty_tally();
			break;
		}
		check_extra_lives();
		process_dying_players_and_continues();
		process_player_joins(&ignored, &ignored_2, &ignored_3, &ignored_4);
		return;
	}
	display_list = step_colour_cycles(display_list);
	update_game_controls(0u);
	propagate_pending_flag();
	empty_main_game_loop_hook();
	switch (scene_step)
	{
	case 0:
		run_gameplay_stage(stage_state, display_list, camera_state);
		break;
	case 1:
		compute_bounty_shares(stage_state, display_list, camera_state);
		break;
	case 2:
		run_tally_wait_frame(stage_state, display_list, camera_state);
		break;
	case 3:
		show_bounty_results_screen(stage_state, display_list, camera_state);
		break;
	case 4:
		pay_bounty_to_winner(stage_state, display_list, camera_state);
		break;
	case 5:
		end_bounty_tally_delay(stage_state, display_list, camera_state);
		break;
	case 6:
		finish_bounty_tally();
		break;
	}
	check_extra_lives();
	process_dying_players_and_continues();
	process_player_joins(&ignored, &ignored_2, &ignored_3, &ignored_4);
}

/* Runs one frame of normal play: draws the score digits, queues job 0xFC3 when scene_timer runs out,
   updates the scroll and camera and runs a stage frame. */
void run_gameplay_stage(uint32_t stage_state, uint32_t display_list, uint32_t camera_state)
{
	uint16_t value = 0;
	uint32_t score_digit_row_base = 0, score_digit_state = 0, scroll_state_a = 0, scroll_state_b = 0;
	uint8_t timer_snapshot = 0;

	draw_all_player_statuses(&display_list, &camera_state, &score_digit_state, &score_digit_row_base);
	if (scene_timer != 0u)
	{
		timer_snapshot = scene_timer;
		scene_timer = timer_snapshot - 1u;
		if (timer_snapshot == 1u)
		{
			value = 0xFC3u;
			enqueue_job_word(value);
		}
	}
	render_scroll_and_camera(&scroll_state_a, &scroll_state_b, &stage_state, &display_list, &camera_state, &score_digit_state, &score_digit_row_base);
	run_stage_frame(scroll_state_a, scroll_state_b, stage_state, display_list, camera_state, score_digit_state, score_digit_row_base);
}

/* Starts the bounty tally: moves to the next step, clears the rider timer flag and scene_timer, runs a
   stage frame, then works out each player's percentage of the damage done to the boss into
   bounty_share_p1 to p4, corrects the rounding so the shares add up to 100 and sets bounty_winner_bit to
   the player with the largest share. */
void compute_bounty_shares(uint32_t scroll_command_byte, uint32_t camera_x, uint32_t camera_y)
{
	uint8_t best_share_percent = 0, rounding_remainder = 0;
	uint16_t best_slot_index = 0, player_slot_index = 0, total_boss_damage = 0;
	uint32_t best_share_pointer = 0, frame_scroll_flags = 0, frame_tile_data_table = 0, p1_damage_scaled = 0, p2_damage_scaled = 0, p3_damage_scaled = 0, p4_damage_scaled = 0, scroll_state_a = 0, scroll_state_b = 0, share_pointer = 0;
	uint16_t boss_damage_sum = 0;

	draw_all_player_statuses(&camera_x, &camera_y, &scroll_state_b, &frame_tile_data_table);
	scene_step++;
	rider_timer_expired = 0u;
	scene_timer = 0u;
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	io_write8(PRIORITY_5C070B, 0x26u);
	render_scroll_and_camera(&scroll_state_a, &frame_scroll_flags, &scroll_command_byte, &camera_x, &camera_y, &scroll_state_b, &frame_tile_data_table);
	run_stage_frame(scroll_state_a, frame_scroll_flags, scroll_command_byte, camera_x, camera_y, scroll_state_b, frame_tile_data_table);
	clear_extra_sprite_slots();
	p1_damage_scaled = PLAYER_DAMAGE(PLAYER_DAMAGE_ADDRESS(0))->damage;
	p2_damage_scaled = PLAYER_DAMAGE(PLAYER_DAMAGE_ADDRESS(1))->damage;
	p3_damage_scaled = PLAYER_DAMAGE(PLAYER_DAMAGE_ADDRESS(2))->damage;
	p4_damage_scaled = PLAYER_DAMAGE(PLAYER_DAMAGE_ADDRESS(3))->damage;
	boss_damage_sum = p1_damage_scaled + p2_damage_scaled + p3_damage_scaled + p4_damage_scaled;
	total_boss_damage = boss_damage_sum;
	if (boss_damage_sum == 0u)
	{
		PLAYER_SHARE(PLAYER_SHARE_ADDRESS(0))->scaled = 0u;
		PLAYER_SHARE(PLAYER_SHARE_ADDRESS(1))->scaled = 0u;
		PLAYER_SHARE(PLAYER_SHARE_ADDRESS(2))->scaled = 0u;
		PLAYER_SHARE(PLAYER_SHARE_ADDRESS(3))->scaled = 0u;
		rounding_remainder = 0u;
	}
	else
	{
		p1_damage_scaled = p1_damage_scaled << 8;
		p1_damage_scaled = total_boss_damage == 0u ? p1_damage_scaled : m68k_divu(p1_damage_scaled, total_boss_damage);
		if (total_boss_damage == 0u)
			halt_forever();
		p1_damage_scaled = (uint16_t)p1_damage_scaled * 0x64u;
		PLAYER_SHARE(PLAYER_SHARE_ADDRESS(0))->scaled = p1_damage_scaled;
		p2_damage_scaled = p2_damage_scaled << 8;
		p2_damage_scaled = total_boss_damage == 0u ? p2_damage_scaled : m68k_divu(p2_damage_scaled, total_boss_damage);
		if (total_boss_damage == 0u)
			halt_forever();
		p2_damage_scaled = (uint16_t)p2_damage_scaled * 0x64u;
		PLAYER_SHARE(PLAYER_SHARE_ADDRESS(1))->scaled = p2_damage_scaled;
		p3_damage_scaled = p3_damage_scaled << 8;
		p3_damage_scaled = total_boss_damage == 0u ? p3_damage_scaled : m68k_divu(p3_damage_scaled, total_boss_damage);
		if (total_boss_damage == 0u)
			halt_forever();
		p3_damage_scaled = (uint16_t)p3_damage_scaled * 0x64u;
		PLAYER_SHARE(PLAYER_SHARE_ADDRESS(2))->scaled = p3_damage_scaled;
		p4_damage_scaled = p4_damage_scaled << 8;
		p4_damage_scaled = total_boss_damage == 0u ? p4_damage_scaled : m68k_divu(p4_damage_scaled, total_boss_damage);
		if (total_boss_damage == 0u)
			halt_forever();
		p4_damage_scaled = (uint16_t)p4_damage_scaled * 0x64u;
		PLAYER_SHARE(PLAYER_SHARE_ADDRESS(3))->scaled = p4_damage_scaled;
		rounding_remainder = (uint16_t)(0u - (((uint16_t)p1_damage_scaled >> 8) + ((uint16_t)p2_damage_scaled >> 8) + ((uint16_t)p3_damage_scaled >> 8) + ((uint16_t)p4_damage_scaled >> 8)) + 0x64u);
	}
	player_slot_index = 0u;
	share_pointer = PLAYER_SHARE_ADDRESS(0);
	best_share_pointer = PLAYER_SHARE_ADDRESS(4);
	PLAYER_SHARE(PLAYER_SHARE_ADDRESS(4))->scaled = 0u;
	best_slot_index = 0u;
	do
	{
		if ((players_playing & shl32(1u, (int)(player_slot_index & 7u))) != 0u)
		{
			best_share_percent = PLAYER_SHARE(best_share_pointer)->percent;
			if (best_share_percent <= PLAYER_SHARE(share_pointer)->percent)
			{
				if (best_share_percent < PLAYER_SHARE(share_pointer)->percent)
				{
					best_slot_index = player_slot_index;
					best_share_pointer = share_pointer;
				}
				else if (best_share_percent > 1u)
				{
					if (PLAYER_SHARE(best_share_pointer)->scaled <= PLAYER_SHARE(share_pointer)->scaled)
					{
						PLAYER_SHARE(best_share_pointer)->percent--;
						PLAYER_SHARE(share_pointer)->percent++;
						PLAYER_SHARE(share_pointer)->fraction = 0u;
						best_slot_index = player_slot_index;
						best_share_pointer = share_pointer;
					}
					else
					{
						PLAYER_SHARE(best_share_pointer)->percent++;
						PLAYER_SHARE(best_share_pointer)->fraction = 0u;
						PLAYER_SHARE(share_pointer)->percent--;
					}
				}
				else if (PLAYER_SHARE(best_share_pointer)->scaled <= PLAYER_SHARE(share_pointer)->scaled)
				{
					best_slot_index = player_slot_index;
					best_share_pointer = share_pointer;
				}
			}
		}
		player_slot_index++;
		share_pointer += 2u;
	} while (player_slot_index < 4u);
	PLAYER_SHARE(best_share_pointer)->percent += rounding_remainder;
	bounty_winner_bit = TABLE8(player_slot_bit_masks, (uint32_t)(int16_t)best_slot_index);
}

/* Draws the score digits, updates the scroll and camera and runs a tally frame; this bounty tally step
   only waits, another routine moves scene_step on. */
void run_tally_wait_frame(uint32_t scroll_command_byte, uint32_t camera_x, uint32_t camera_y)
{
	uint32_t camera_x_snapshot = 0, camera_y_snapshot = 0, frame_flags = 0, tile_row_cursor = 0;

	draw_all_player_statuses(&camera_x, &camera_y, &camera_y_snapshot, &tile_row_cursor);
	render_scroll_and_camera(&frame_flags, &camera_x_snapshot, &scroll_command_byte, &camera_x, &camera_y, &camera_y_snapshot, &tile_row_cursor);
	run_tally_frame(frame_flags, camera_x_snapshot, scroll_command_byte, camera_x, camera_y, camera_y_snapshot, tile_row_cursor);
}

/* Once rider_timer_expired is set, counts scene_timer down and darkens the screen, then moves to the
   next step and draws the results: the winner's text, the outlaw's name, the stage's reward and each
   playing player's share of the damage as 1UP to 4UP percentages, and sets the payout to 100 ticks; it
   runs a tally frame on every call. */
void show_bounty_results_screen(uint32_t camera_x, uint32_t camera_y, uint32_t vertical_speed)
{
	uint8_t percent = 0;
	uint16_t name_record_offset = 0, winner_index = 0, winner_table_offset = 0;
	uint32_t a4 = 0, camera_x_snapshot = 0, camera_y_snapshot = 0, data_pointer = 0, frame_flags = 0, ignored = 0, ignored_2 = 0, ratio_tile_position = 0, record = 0, share_row_tile_position = 0, text_entry_tile_position = 0, tile_row_cursor = 0;
	uint8_t countdown_ticks = 0;

	draw_all_player_statuses(&camera_y, &vertical_speed, &camera_y_snapshot, &tile_row_cursor);
	if (rider_timer_expired != 0u)
	{
		countdown_ticks = scene_timer;
		scene_timer = countdown_ticks - 1u;
		if (countdown_ticks > 1u)
		{
			render_scroll_and_camera(&frame_flags, &camera_x_snapshot, &camera_x, &camera_y, &vertical_speed, &camera_y_snapshot, &tile_row_cursor);
			run_tally_frame(frame_flags, camera_x_snapshot, camera_x, camera_y, vertical_speed, camera_y_snapshot, tile_row_cursor);
			return;
		}
		if (board_output < 0x70u)
		{
			board_output += 0x10u;
			io_write8(IO_1C0301, board_output);
			scene_timer = 8u;
			render_scroll_and_camera(&frame_flags, &camera_x_snapshot, &camera_x, &camera_y, &vertical_speed, &camera_y_snapshot, &tile_row_cursor);
			run_tally_frame(frame_flags, camera_x_snapshot, camera_x, camera_y, vertical_speed, camera_y_snapshot, tile_row_cursor);
			return;
		}
		scene_step++;
		winner_index = bounty_winner_bit & 0xFu;
		record = tally_player_texts[bounty_winner_player_text_index[winner_index]];
		draw_mixed_score_record(record, &ignored, &ignored_2);
		winner_table_offset = bounty_winner_bit & 0xFu;
		name_record_offset = (uint16_t)(bounty_winner_player_text_index[winner_table_offset] << 2);
		record = tally_name_texts[((name_record_offset & ~0xFFu) | mem_read8(bounty_winner_name_record_offset[name_record_offset / 4u])) & 0x3FFFu];
		draw_mixed_score_record(record, &ignored, &ignored_2);
		record = tally_reward_texts[stage_number];
		draw_mixed_score_record(record, &ignored, &tile_row_cursor);
		scene_timer = 0u;
		if (PLAYER_SHARE(PLAYER_SHARE_ADDRESS(0))->scaled != 0u || (players_playing & 1u) != 0u)
		{
			scene_timer++;
			data_pointer = tally_ratio_1up_text_ADDRESS;
			draw_text_entry(&ratio_tile_position, &data_pointer);
			percent = PLAYER_SHARE(PLAYER_SHARE_ADDRESS(0))->percent;
			ratio_tile_position = (ratio_tile_position & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
			write_score_digit_row(percent, ratio_tile_position, &camera_y_snapshot, &tile_row_cursor);
		}
		if (PLAYER_SHARE(PLAYER_SHARE_ADDRESS(1))->scaled != 0u || (players_playing & 2u) != 0u)
		{
			scene_timer++;
			data_pointer = tally_ratio_2up_text_ADDRESS;
			draw_text_entry(&share_row_tile_position, &data_pointer);
			percent = PLAYER_SHARE(PLAYER_SHARE_ADDRESS(1))->percent;
			share_row_tile_position = (share_row_tile_position & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
			write_score_digit_row(percent, share_row_tile_position, &camera_y_snapshot, &tile_row_cursor);
		}
		if (PLAYER_SHARE(PLAYER_SHARE_ADDRESS(2))->scaled != 0u || (players_playing & 4u) != 0u)
		{
			scene_timer++;
			data_pointer = tally_ratio_3up_text_ADDRESS;
			draw_text_entry(&text_entry_tile_position, &data_pointer);
			percent = PLAYER_SHARE(PLAYER_SHARE_ADDRESS(2))->percent;
			text_entry_tile_position = (text_entry_tile_position & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
			write_score_digit_row(percent, text_entry_tile_position, &camera_y_snapshot, &tile_row_cursor);
		}
		if (PLAYER_SHARE(PLAYER_SHARE_ADDRESS(3))->scaled != 0u || (players_playing & 8u) != 0u)
		{
			scene_timer++;
			data_pointer = tally_ratio_4up_text_ADDRESS;
			draw_text_entry(&a4, &data_pointer);
			percent = PLAYER_SHARE(PLAYER_SHARE_ADDRESS(3))->percent;
			a4 = (a4 & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu);
			write_score_digit_row(percent, a4, &camera_y_snapshot, &tile_row_cursor);
		}
		if (scene_timer != 0u)
		{
			data_pointer = tally_ratio_text_ADDRESS;
			draw_text_entry(&ignored, &data_pointer);
		}
		scene_timer = 0u;
		bounty_ticks_left = 0x64u;
		bounty_tick_delay = 0x20u;
	}
	render_scroll_and_camera(&frame_flags, &camera_x_snapshot, &camera_x, &camera_y, &vertical_speed, &camera_y_snapshot, &tile_row_cursor);
	run_tally_frame(frame_flags, camera_x_snapshot, camera_x, camera_y, vertical_speed, camera_y_snapshot, tile_row_cursor);
}

/* Writes a text record for one player's percentage into the text buffer: a start command, the digits of
   the value and an end command. */
void write_score_digit_row(uint8_t digit_count, uint32_t output_buffer, uint32_t *p_vram_pointer, uint32_t *p_bcd_result)
{
	uint8_t digit_value = 0;

	mem_write8(output_buffer, 0x81u);
	output_buffer++;
	mem_write8(output_buffer, 0xF5u);
	digit_value = 4u;
	output_buffer++;
	write_digit_row_without_blanking(digit_value, digit_count, p_vram_pointer, &output_buffer, p_bcd_result);
	output_buffer = LINKED(output_buffer, tile_ram_cursor & 0xFFFFu);
	mem_write8(output_buffer, 0x81u);
	mem_write8(output_buffer + 1u, 0xF7u);
}

/* Pays the bounty out in 100 ticks: every 2 frames it queues a job built from bounty_winner_bit and the
   stage's reward entry, with a coin sound on every other tick; after the last tick it sets scene_timer
   to 32, moves to the next step and plays sound command 0xFE; it runs a tally frame on every call. */
void pay_bounty_to_winner(uint32_t camera_x, uint32_t camera_y, uint32_t vertical_speed)
{
	uint8_t sound_byte = 0;
	uint16_t payout_job = 0;
	uint32_t camera_x_snapshot = 0, camera_y_snapshot = 0, frame_flags = 0, ignored = 0, tile_row_cursor = 0;
	uint8_t tick_delay_counter = 0;
	uint16_t ticks_remaining = 0;

	draw_all_player_statuses(&camera_y, &vertical_speed, &camera_y_snapshot, &tile_row_cursor);
	tick_delay_counter = bounty_tick_delay;
	bounty_tick_delay = tick_delay_counter - 1u;
	if (tick_delay_counter > 1u)
	{
		render_scroll_and_camera(&frame_flags, &camera_x_snapshot, &camera_x, &camera_y, &vertical_speed, &camera_y_snapshot, &tile_row_cursor);
		run_tally_frame(frame_flags, camera_x_snapshot, camera_x, camera_y, vertical_speed, camera_y_snapshot, tile_row_cursor);
		return;
	}
	fetch_x_offset_16_31 = 0u;
	payout_job = (uint8_t)(bounty_winner_bit << 4);
	payout_job = payout_job | bounty_stage_reward_codes[stage_number] | 0x400u;
	enqueue_job_word(payout_job);
	if ((bounty_ticks_left & 1u) == 0u)
	{
		sound_byte = 0x25u;
		queue_or_play_sound(sound_byte, 0u);
	}
	bounty_tick_delay = 2u;
	ticks_remaining = bounty_ticks_left;
	bounty_ticks_left = ticks_remaining - 1u;
	if (ticks_remaining == 1u)
	{
		scene_timer = 0x20u;
		scene_step++;
		sound_byte = 0xFEu;
		queue_or_play_sound(sound_byte, ignored);
	}
	render_scroll_and_camera(&frame_flags, &camera_x_snapshot, &camera_x, &camera_y, &vertical_speed, &camera_y_snapshot, &tile_row_cursor);
	run_tally_frame(frame_flags, camera_x_snapshot, camera_x, camera_y, vertical_speed, camera_y_snapshot, tile_row_cursor);
}

/* Counts scene_timer down while running tally frames; when it ends it moves to the next step and queues
   job 1 (counted in jobs_pending). */
void end_bounty_tally_delay(uint32_t camera_x, uint32_t camera_y, uint32_t vertical_speed)
{
	uint16_t value = 0;
	uint32_t camera_x_snapshot = 0, camera_y_snapshot = 0, frame_flags = 0, tile_row_cursor = 0;
	uint8_t countdown_ticks = 0;

	draw_all_player_statuses(&camera_y, &vertical_speed, &camera_y_snapshot, &tile_row_cursor);
	countdown_ticks = scene_timer;
	scene_timer = countdown_ticks - 1u;
	if (countdown_ticks <= 1u)
	{
		scene_step++;
		jobs_pending++;
		value = 1u;
		enqueue_job_word(value);
	}
	render_scroll_and_camera(&frame_flags, &camera_x_snapshot, &camera_x, &camera_y, &vertical_speed, &camera_y_snapshot, &tile_row_cursor);
	run_tally_frame(frame_flags, camera_x_snapshot, camera_x, camera_y, vertical_speed, camera_y_snapshot, tile_row_cursor);
}

/* Inserts the first player's score into the high-score table at the correct position. */
void insert_player_one_high_score(uint32_t *p_high_score_table, uint32_t *p_slot_count)
{
	uint32_t ignored = 0, ignored_2 = 0, score = 0;

	score = PLAYER_RECORD(PLAYER_RECORD_ADDRESS(0))->score;
	insert_high_score(score, &ignored, &ignored_2, p_high_score_table, p_slot_count);
}

/* Inserts the second player's score into the high-score table at the correct position. */
void insert_player_two_high_score(uint32_t *p_high_score_table, uint32_t *p_slot_count)
{
	uint32_t ignored = 0, ignored_2 = 0, score = 0;

	score = PLAYER_RECORD(PLAYER_RECORD_ADDRESS(1))->score;
	insert_high_score(score, &ignored, &ignored_2, p_high_score_table, p_slot_count);
}

/* Inserts the third player's score into the high-score table at the correct position. */
void insert_player_three_high_score(uint32_t *p_high_score_table, uint32_t *p_slot_count)
{
	uint32_t ignored = 0, ignored_2 = 0, score = 0;

	score = PLAYER_RECORD(PLAYER_RECORD_ADDRESS(2))->score;
	insert_high_score(score, &ignored, &ignored_2, p_high_score_table, p_slot_count);
}

/* Inserts the fourth player's score into the high-score table at the correct position. */
void insert_player_four_high_score(uint32_t *p_last_score_count, uint32_t *p_score_slot_count)
{
	uint32_t ignored = 0, ignored_2 = 0, score = 0;

	score = PLAYER_RECORD(PLAYER_RECORD_ADDRESS(3))->score;
	insert_high_score(score, &ignored, &ignored_2, p_last_score_count, p_score_slot_count);
}

/* Runs the ranking set-up by scene_subsubstep: 0 inserts the players' scores into the table, 1 sets up
   the ranking screen, 2 moves on once the screen has been built. */
void dispatch_ranking_setup_step(void)
{
	switch (scene_subsubstep)
	{
	case 0:
		insert_scores_into_ranking();
		return;
	case 1:
		set_up_ranking_screen();
		return;
	case 2:
		enter_ranking_screen_when_built();
		return;
	}
}

/* Sends sound command zero, clears the display RAM and inserts each player's score into the high-score
   table, keeping their ranks right when a later score pushes an earlier one down; if nobody made the
   table it queues four jobs and moves to the next scene_step, otherwise it queues job 7 and goes on to
   the screen set-up. */
void insert_scores_into_ranking(void)
{
	uint8_t sound_byte = 0;
	uint16_t value = 0;
	uint32_t any_score_inserted = 0, ignored = 0, ignored_3 = 0, ignored_4 = 0, score = 0, slot_index = 0;

	sound_byte = 0u;
	queue_or_play_sound(sound_byte, 0u);
	clear_all_display_ram();
	any_score_inserted = 0u;
	score = PLAYER_RECORD(PLAYER_RECORD_ADDRESS(0))->score;
	insert_high_score(score, &any_score_inserted, &slot_index, &ignored_3, &ignored_4);
	hiscore_rank_p1 = slot_index;
	score = PLAYER_RECORD(PLAYER_RECORD_ADDRESS(1))->score;
	insert_high_score(score, &any_score_inserted, &slot_index, &ignored_3, &ignored_4);
	hiscore_rank_p2 = slot_index;
	if ((uint8_t)slot_index <= hiscore_rank_p1)
		hiscore_rank_p1++;
	score = PLAYER_RECORD(PLAYER_RECORD_ADDRESS(2))->score;
	insert_high_score(score, &any_score_inserted, &slot_index, &ignored_3, &ignored_4);
	hiscore_rank_p3 = slot_index;
	if ((uint8_t)slot_index <= hiscore_rank_p1)
		hiscore_rank_p1++;
	if ((uint8_t)slot_index <= hiscore_rank_p2)
		hiscore_rank_p2++;
	score = PLAYER_RECORD(PLAYER_RECORD_ADDRESS(3))->score;
	insert_high_score(score, &any_score_inserted, &slot_index, &ignored_3, &ignored_4);
	hiscore_rank_p4 = slot_index;
	if ((uint8_t)slot_index <= hiscore_rank_p1)
		hiscore_rank_p1++;
	if ((uint8_t)slot_index <= hiscore_rank_p2)
		hiscore_rank_p2++;
	if ((uint8_t)slot_index <= hiscore_rank_p3)
		hiscore_rank_p3++;
	if (any_score_inserted == 0u)
	{
		value = 0x501u;
		enqueue_job_word(value);
		value = 0x502u;
		enqueue_job_word(value);
		value = 0x504u;
		enqueue_job_word(value);
		value = 0x508u;
		enqueue_job_word(value);
		scene_step++;
		scene_timer = 0u;
		step_timer = 0u;
		scene_substep = 0u;
		substep_timer = 0u;
		scene_subsubstep = 0u;
		return;
	}
	jobs_pending++;
	value = 7u;
	enqueue_job_word(value);
	scene_subsubstep++;
	sound_byte = 0x96u;
	queue_or_play_sound(sound_byte, ignored);
}

/* Inserts a score into the ten-entry high-score table at its place by score, shifting the lower entries
   down and giving the new entry the default initials; it reports whether it was inserted and its slot. */
void insert_high_score(uint32_t score, uint32_t *p_inserted, uint32_t *p_slot_index, uint32_t *p_slot_count, uint32_t *p_last_score)
{
	uint16_t slot_index = 0;
	uint32_t displaced_score = 0, initials_to_shift = 0, table_cursor = 0;

	table_cursor = 0x104400u;
	*p_slot_count = 0u;
	for (;;)
	{
		if (HIGH_SCORE(table_cursor)->score < score)
		{
			*p_inserted = 1u;
			slot_index = *p_slot_count;
			second_probe_x_0_15 = slot_index;
			initials_to_shift = 0x4141413Fu;
			do
			{
				*p_last_score = HIGH_SCORE(table_cursor)->initials;
				displaced_score = HIGH_SCORE(table_cursor)->score;
				HIGH_SCORE(table_cursor)->initials = initials_to_shift;
				HIGH_SCORE(table_cursor)->score = score;
				initials_to_shift = *p_last_score;
				score = displaced_score;
				table_cursor += 8u;
				*p_slot_count = (uint16_t)(*p_slot_count + 1u);
			} while (*p_slot_count < 0xAu);
			probe_tile_number_8_15 = *p_slot_count;
			probe_tile_kind_0_15 = *p_last_score;
			break;
		}
		table_cursor += 8u;
		*p_slot_count = (uint16_t)(*p_slot_count + 1u);
		if (*p_slot_count >= 0xAu)
		{
			slot_index = *p_slot_count;
			second_probe_x_0_15 = slot_index;
			probe_tile_number_8_15 = *p_slot_count;
			break;
		}
	}
	*p_slot_index = (*p_slot_index & 0xFFFF0000u) | slot_index;
}

/* Once the jobs are done, sets the layer priorities, resets the dimming and scroll state, loads the
   ranking palette and two colour cycle tables, queues job 6912, sets screen_building and moves to the
   next scene_subsubstep. */
void set_up_ranking_screen(void)
{
	uint8_t output_mask = 0;
	uint16_t job_value = 0;
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (jobs_pending != 0u)
		return;
	io_write8(PRIORITY_5C0705, 0x24u);
	io_write8(PRIORITY_5C0709, 0x34u);
	io_write8(PRIORITY_5C0707, 0x2Cu);
	io_write8(PRIORITY_5C070B, 0x26u);
	output_mask = board_output & 0xFu;
	board_output = output_mask;
	io_write8(IO_1C0301, output_mask);
	init_scroll_state(&ignored, &ignored_2);
	scene_subsubstep++;
	record = palette_record_00da40_ADDRESS;
	copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
	entry_list = colour_cycles_010da4_ADDRESS;
	start_colour_cycles(entry_list);
	entry_list = wave_screen_colour_cycles_ADDRESS;
	start_colour_cycles(entry_list);
	job_value = 0u;
	job_value += 0x1B00u;
	enqueue_job_word(job_value);
	screen_building = 1u;
}

/* Once the screen has been built, moves to the next scene_substep and clears substep_timer and
   scene_subsubstep. */
void enter_ranking_screen_when_built(void)
{
	if (screen_building == 0u)
	{
		scene_substep++;
		substep_timer = 0u;
		scene_subsubstep = 0u;
	}
}

/* Processes the display list, then by scene_subsubstep draws the initials entry screen, runs the
   initials entry or finishes it. */
void run_ranking_screen(void)
{
	step_colour_cycles(0u);
	switch (scene_subsubstep)
	{
	case 0:
		start_initials_entry();
		return;
	case 1:
		run_initials_entry();
		return;
	case 2:
		finish_initials_entry();
		return;
	}
}

/* Draws the enter-initials text and, for each player whose rank is in the top ten, flags them in
   initials_entry_active and draws their 1UP to 4UP label, rank and score; then sets the time limit to 20
   and moves to the next scene_subsubstep. */
void start_initials_entry(void)
{
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, label_tile_cursor = 0, rank_label_tile_position = 0, record = 0, text_tile_position = 0;

	record = enter_initials_text_ADDRESS;
	draw_mixed_score_record(record, &ignored, &ignored_2);
	if (hiscore_rank_p1 < 0xAu)
	{
		initials_entry_active |= 1u;
		record = initials_1up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		text_tile_position = p1_rank_label_tile_position;
		tile_ram_cursor = text_tile_position;
		record = ranking_texts[hiscore_rank_p1];
		draw_mixed_digit_record(record, &text_tile_position, &ignored_2);
		record = p1_score_ADDRESS;
		label_tile_cursor = p1_score_display_tile_position;
		tile_ram_cursor = label_tile_cursor;
		draw_score_digits_with_glyphs(label_tile_cursor, record, &ignored_3, &ignored_4, &ignored_2);
	}
	if (hiscore_rank_p2 < 0xAu)
	{
		initials_entry_active |= 2u;
		record = initials_2up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		rank_label_tile_position = p2_rank_label_tile_position;
		tile_ram_cursor = rank_label_tile_position;
		record = ranking_texts[hiscore_rank_p2];
		draw_mixed_digit_record(record, &rank_label_tile_position, &ignored_2);
		record = p2_score_ADDRESS;
		a4 = p2_score_display_tile_position;
		tile_ram_cursor = a4;
		draw_score_digits_with_glyphs(a4, record, &ignored_3, &ignored_4, &ignored_2);
	}
	if (hiscore_rank_p3 < 0xAu)
	{
		initials_entry_active |= 4u;
		record = initials_3up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		a4 = p3_rank_label_tile_position;
		tile_ram_cursor = a4;
		record = ranking_texts[hiscore_rank_p3];
		draw_mixed_digit_record(record, &a4, &ignored_2);
		record = p3_score_ADDRESS;
		a4 = p3_score_display_tile_position;
		tile_ram_cursor = a4;
		draw_score_digits_with_glyphs(a4, record, &ignored_3, &ignored_4, &ignored_2);
	}
	if (hiscore_rank_p4 < 0xAu)
	{
		initials_entry_active |= 8u;
		record = initials_4up_text_ADDRESS;
		draw_mixed_score_record(record, &ignored, &ignored_2);
		a4 = p4_rank_label_tile_position;
		tile_ram_cursor = a4;
		record = ranking_texts[hiscore_rank_p4];
		draw_mixed_digit_record(record, &a4, &ignored_2);
		record = p4_score_ADDRESS;
		a4 = p4_score_display_tile_position;
		tile_ram_cursor = a4;
		draw_score_digits_with_glyphs(a4, record, &ignored_3, &ignored_4, &ignored_2);
	}
	scene_subsubstep++;
	subsubstep_timer = 0u;
	scene_minor_step = 0x14u;
	minor_step_timer = 0u;
}

/* Runs the initials entry for each player who made the table, redrawing their letters; when everyone has
   finished or the 20 second limit (counted down once per 60 frames and drawn) runs out it plays a sound
   and moves to the next scene_subsubstep. */
void run_initials_entry(void)
{
	uint8_t character = 0, down_buttons = 0, priority = 0, score_value = 0, sound_byte = 0, up_buttons = 0;
	uint32_t a0 = 0, a4 = 0, entry_record_pointer = 0, ignored = 0, ignored_2 = 0, initials_entry = 0, initials_entry_record = 0, initials_label_position = 0, label_tile_position = 0, player_label_position = 0, record = 0;
	uint8_t frame_in_second = 0;
	uint16_t seconds_left = 0;
	uint32_t subsubstep_timer_halfword = 0;

	if (hiscore_rank_p1 < 0xAu)
	{
		initials_entry = initials_entry_p1_ADDRESS;
		character = PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(0))->character;
		up_buttons = p1_game_controls;
		down_buttons = p1_game_controls_last;
		update_initials_entry(character, up_buttons, down_buttons, initials_entry);
		if (initials_entry_p1 < 0)
			initials_entry_active &= ~1u;
		label_tile_position = p1_initials_display_tile_position;
		tile_ram_cursor = label_tile_position;
		draw_initials_text(initials_entry, label_tile_position);
	}
	if (hiscore_rank_p2 < 0xAu)
	{
		entry_record_pointer = initials_entry_p2_ADDRESS;
		character = PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(1))->character;
		up_buttons = p2_game_controls;
		down_buttons = p2_game_controls_last;
		update_initials_entry(character, up_buttons, down_buttons, entry_record_pointer);
		if (initials_entry_p2 < 0)
			initials_entry_active &= ~2u;
		initials_label_position = p2_initials_display_tile_position;
		tile_ram_cursor = initials_label_position;
		draw_initials_text(entry_record_pointer, initials_label_position);
	}
	if (hiscore_rank_p3 < 0xAu)
	{
		initials_entry_record = initials_entry_p3_ADDRESS;
		character = PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(2))->character;
		up_buttons = p3_game_controls;
		down_buttons = p3_game_controls_last;
		update_initials_entry(character, up_buttons, down_buttons, initials_entry_record);
		if (initials_entry_p3 < 0)
			initials_entry_active &= ~4u;
		player_label_position = p3_initials_display_tile_position;
		tile_ram_cursor = player_label_position;
		draw_initials_text(initials_entry_record, player_label_position);
	}
	if (hiscore_rank_p4 < 0xAu)
	{
		a0 = initials_entry_p4_ADDRESS;
		character = PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(3))->character;
		up_buttons = p4_game_controls;
		down_buttons = p4_game_controls_last;
		update_initials_entry(character, up_buttons, down_buttons, a0);
		if (initials_entry_p4 < 0)
			initials_entry_active &= ~8u;
		a4 = p4_initials_display_tile_position;
		tile_ram_cursor = a4;
		draw_initials_text(a0, a4);
	}
	if (initials_entry_active == 0u)
	{
		scene_subsubstep++;
		subsubstep_timer = 0u;
		scene_minor_step = 0x40u;
		sound_byte = 0xFDu;
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	frame_in_second = minor_step_timer;
	minor_step_timer = frame_in_second - 1u;
	if (frame_in_second <= 1u)
	{
		minor_step_timer = 0x3Bu;
		seconds_left = (((uint32_t)subsubstep_timer << 8u) | scene_minor_step);
		subsubstep_timer_halfword = seconds_left - 1u;
		subsubstep_timer = (uint8_t)(subsubstep_timer_halfword >> 8u);
		scene_minor_step = (uint8_t)subsubstep_timer_halfword;
		if (seconds_left == 0u)
		{
			scene_subsubstep++;
			subsubstep_timer = 0u;
			scene_minor_step = 0x40u;
			sound_byte = 0xFDu;
			queue_or_play_sound(sound_byte, 0u);
			return;
		}
	}
	record = text_00aa5a_ADDRESS;
	draw_mixed_score_record(record, &ignored, &ignored_2);
	a4 = initials_countdown_display_tile_position;
	tile_ram_cursor = a4;
	score_value = (((uint32_t)subsubstep_timer << 8u) | scene_minor_step);
	priority = 4u;
	draw_score_with_font(priority, score_value, a4);
}

/* Reads one player's controls for the initials entry: a button press accepts the current letter and
   moves to the next one (the entry is done after the third), and the two joystick bits raise or lower
   the current letter through 32 values, repeating every 12 frames while held, with a sound each time; it
   does nothing once the entry is done. */
void update_initials_entry(uint8_t sound_table_index, uint8_t up_buttons, uint8_t down_buttons, uint32_t object)
{
	uint8_t newly_pressed_directions = 0, newly_pressed_keys = 0, sound_byte = 0;
	uint16_t cursor = 0, letter_slot = 0;
	uint8_t letter_before_step = 0, repeat_frames_up = 0, repeat_frames_down = 0;
	uint32_t letter_address = 0, lower_letter_address = 0;

	if ((int8_t)INITIALS_ENTRY(object)->cursor < 0)
		return;
	newly_pressed_keys = (up_buttons ^ down_buttons) & up_buttons;
	newly_pressed_directions = newly_pressed_keys;
	if ((newly_pressed_keys & 0x30u) != 0u)
	{
		INITIALS_ENTRY(object)->cursor++;
		if (INITIALS_ENTRY(object)->cursor >= 3u)
			INITIALS_ENTRY(object)->cursor = 0xFFu;
		sound_byte = initials_accept_sound_by_player[sound_table_index & 3u];
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	if ((newly_pressed_directions & 4u) != 0u)
	{
		INITIALS_ENTRY(object)->repeat_frames = 0xCu;
		letter_slot = INITIALS_ENTRY(object)->cursor;
		letter_address = object + 1u + letter_slot;
		mem_write8(letter_address, mem_read8(letter_address) + 1u);
		if (mem_read8(object + 1u + letter_slot) > 0x1Fu)
			mem_write8(object + 1u + letter_slot, 0u);
		sound_byte = 0x25u;
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	if ((newly_pressed_directions & 8u) != 0u)
	{
		INITIALS_ENTRY(object)->repeat_frames = 0xCu;
		cursor = INITIALS_ENTRY(object)->cursor;
		lower_letter_address = object + 1u + cursor;
		letter_before_step = mem_read8(lower_letter_address);
		mem_write8(lower_letter_address, letter_before_step - 1u);
		if (letter_before_step == 0u)
			mem_write8(object + 1u + cursor, 0x1Fu);
		sound_byte = 0x25u;
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	if ((up_buttons & 4u) != 0u)
	{
		repeat_frames_up = INITIALS_ENTRY(object)->repeat_frames;
		INITIALS_ENTRY(object)->repeat_frames = repeat_frames_up - 1u;
		if (repeat_frames_up > 1u)
			return;
		INITIALS_ENTRY(object)->repeat_frames = 0xCu;
		letter_slot = INITIALS_ENTRY(object)->cursor;
		letter_address = object + 1u + letter_slot;
		mem_write8(letter_address, mem_read8(letter_address) + 1u);
		if (mem_read8(object + 1u + letter_slot) > 0x1Fu)
			mem_write8(object + 1u + letter_slot, 0u);
		sound_byte = 0x25u;
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	if ((up_buttons & 8u) == 0u)
		return;
	repeat_frames_down = INITIALS_ENTRY(object)->repeat_frames;
	INITIALS_ENTRY(object)->repeat_frames = repeat_frames_down - 1u;
	if (repeat_frames_down > 1u)
		return;
	INITIALS_ENTRY(object)->repeat_frames = 0xCu;
	cursor = INITIALS_ENTRY(object)->cursor;
	lower_letter_address = object + 1u + cursor;
	letter_before_step = mem_read8(lower_letter_address);
	mem_write8(lower_letter_address, letter_before_step - 1u);
	if (letter_before_step == 0u)
		mem_write8(object + 1u + cursor, 0x1Fu);
	sound_byte = 0x25u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Copies the three entered letters of an initials entry through a table into a text buffer with a
   terminator, blanks the letter under the entry's cursor on alternate frames while the entry is active,
   and draws the text at the given position. */
void draw_initials_text(uint32_t label_data, uint32_t vram_position)
{
	uint8_t font_index = 0, is_sprite = 0;
	uint16_t count = 0;
	uint32_t data_stream = 0, ignored = 0, label_buffer_cursor = 0, label_source_cursor = 0;
	uint16_t loop_counter = 0;

	label_source_cursor = label_data + 1u;
	label_buffer_cursor = score_label_text_ADDRESS;
	count = 2u;
	do
	{
		mem_write8(label_buffer_cursor, initials_letter_font_map[mem_read8(label_source_cursor)]);
		loop_counter = count - 1u;
		count = loop_counter;
		label_source_cursor++;
		label_buffer_cursor++;
	} while (loop_counter != 0xFFFFu);
	mem_write8(label_buffer_cursor, 0x3Fu);
	if ((int8_t)INITIALS_ENTRY(label_data)->cursor >= 0 && (vblank_count & 2u) != 0u)
		score_label_text(INITIALS_ENTRY(label_data)->cursor) = 0x40u;
	data_stream = score_label_text_ADDRESS;
	is_sprite = 3u;
	font_index = 1u;
	draw_mixed_digit_string(is_sprite, font_index, data_stream, &vram_position, &ignored);
}

/* Draws the time as zero, marks each ranked player's entry as done and redraws it, and after a pause of
   64 frames stores each player's initials in the table, queues jobs 0x501 to 0x508, moves to the next
   scene_step and clears the step values and timers. */
void finish_initials_entry(void)
{
	uint8_t d0 = 0, hiscore_rank = 0, later_player_hiscore_rank = 0, player_hiscore_rank = 0, priority = 0, score_value = 0;
	uint16_t value = 0;
	uint32_t a4 = 0, finish_label_tile_position = 0, ignored = 0, ignored_2 = 0, initials_display_tile_position = 0, label_data = 0, label_tile_position = 0, record = 0, score_data = 0;
	uint16_t pause_frames_left = 0;
	uint32_t subsubstep_timer_halfword = 0;

	record = text_00aa5a_ADDRESS;
	draw_mixed_score_record(record, &ignored, &ignored_2);
	label_tile_position = initials_countdown_display_tile_position;
	tile_ram_cursor = label_tile_position;
	score_value = 0u;
	priority = 4u;
	draw_score_with_font(priority, score_value, label_tile_position);
	if (hiscore_rank_p1 < 0xAu)
	{
		label_data = initials_entry_p1_ADDRESS;
		initials_entry_p1 = -1;
		initials_display_tile_position = p1_initials_display_tile_position;
		tile_ram_cursor = initials_display_tile_position;
		draw_initials_text(label_data, initials_display_tile_position);
	}
	if (hiscore_rank_p2 < 0xAu)
	{
		label_data = initials_entry_p2_ADDRESS;
		initials_entry_p2 = -1;
		finish_label_tile_position = p2_initials_display_tile_position;
		tile_ram_cursor = finish_label_tile_position;
		draw_initials_text(label_data, finish_label_tile_position);
	}
	if (hiscore_rank_p3 < 0xAu)
	{
		label_data = initials_entry_p3_ADDRESS;
		initials_entry_p3 = -1;
		a4 = p3_initials_display_tile_position;
		tile_ram_cursor = a4;
		draw_initials_text(label_data, a4);
	}
	if (hiscore_rank_p4 < 0xAu)
	{
		label_data = initials_entry_p4_ADDRESS;
		initials_entry_p4 = -1;
		a4 = p4_initials_display_tile_position;
		tile_ram_cursor = a4;
		draw_initials_text(label_data, a4);
	}
	pause_frames_left = (((uint32_t)subsubstep_timer << 8u) | scene_minor_step);
	subsubstep_timer_halfword = pause_frames_left - 1u;
	subsubstep_timer = (uint8_t)(subsubstep_timer_halfword >> 8u);
	scene_minor_step = (uint8_t)subsubstep_timer_halfword;
	if (pause_frames_left > 1u)
		return;
	hiscore_rank = hiscore_rank_p1;
	if (hiscore_rank < 0xAu)
	{
		score_data = initials_entry_p1_ADDRESS;
		store_initials_in_table(hiscore_rank, score_data);
	}
	player_hiscore_rank = hiscore_rank_p2;
	if (player_hiscore_rank < 0xAu)
	{
		score_data = initials_entry_p2_ADDRESS;
		store_initials_in_table(player_hiscore_rank, score_data);
	}
	later_player_hiscore_rank = hiscore_rank_p3;
	if (later_player_hiscore_rank < 0xAu)
	{
		score_data = initials_entry_p3_ADDRESS;
		store_initials_in_table(later_player_hiscore_rank, score_data);
	}
	d0 = hiscore_rank_p4;
	if (d0 < 0xAu)
	{
		score_data = initials_entry_p4_ADDRESS;
		store_initials_in_table(d0, score_data);
	}
	value = 0x501u;
	enqueue_job_word(value);
	value = 0x502u;
	enqueue_job_word(value);
	value = 0x504u;
	enqueue_job_word(value);
	value = 0x508u;
	enqueue_job_word(value);
	scene_step++;
	scene_timer = 0u;
	step_timer = 0u;
	scene_substep = 0u;
	substep_timer = 0u;
	scene_subsubstep = 0u;
	subsubstep_timer = 0u;
	scene_minor_step = 0u;
	minor_step_timer = 0u;
	scene_last_step = 0u;
}

/* Writes a player's three entered letters, converted to characters, into the high-score table entry at
   the given rank and ends them with a terminator. */
void store_initials_in_table(uint8_t entry_index, uint32_t score_data)
{
	uint16_t count = 0;
	uint32_t entry_buffer_cursor = 0, score_source_cursor = 0;
	uint16_t loop_counter = 0;

	entry_buffer_cursor = 0x104400u + (uint16_t)(8u * entry_index);
	score_source_cursor = score_data + 1u;
	count = 2u;
	do
	{
		mem_write8(entry_buffer_cursor, initials_letter_font_map[mem_read8(score_source_cursor)]);
		loop_counter = count - 1u;
		count = loop_counter;
		score_source_cursor++;
		entry_buffer_cursor++;
	} while (loop_counter != 0xFFFFu);
	mem_write8(entry_buffer_cursor, 0x3Fu);
}

/* Copies the ten default high-score entries into the high-score table in work RAM and sets top_score to
   the best one. */
void load_default_high_scores(void)
{
	uint16_t count = 0;
	uint32_t default_score_source = 0, work_ram_write_cursor = 0;
	uint16_t remaining_score_count = 0;

	work_ram_write_cursor = 0x104400u;
	count = 9u;
	do
	{
		default_score_source = TABLE32(default_scores, (uint32_t)(int16_t)(count << 2));
		mem_write8(work_ram_write_cursor, mem_read8(default_score_source));
		default_score_source++;
		work_ram_write_cursor++;
		mem_write8(work_ram_write_cursor, mem_read8(default_score_source));
		default_score_source++;
		work_ram_write_cursor++;
		mem_write8(work_ram_write_cursor, mem_read8(default_score_source));
		default_score_source++;
		work_ram_write_cursor++;
		mem_write8(work_ram_write_cursor, mem_read8(default_score_source));
		default_score_source++;
		work_ram_write_cursor++;
		mem_write8(work_ram_write_cursor, mem_read8(default_score_source));
		default_score_source++;
		work_ram_write_cursor++;
		mem_write8(work_ram_write_cursor, mem_read8(default_score_source));
		default_score_source++;
		work_ram_write_cursor++;
		mem_write8(work_ram_write_cursor, mem_read8(default_score_source));
		work_ram_write_cursor++;
		mem_write8(work_ram_write_cursor, mem_read8(default_score_source + 1u));
		remaining_score_count = count - 1u;
		count = remaining_score_count;
		work_ram_write_cursor++;
	} while (remaining_score_count != 0xFFFFu);
	top_score = default_best_high_score[0];
}

/* Runs the set-up of the high score list display by scene_subsubstep: 0 clears the screen, 1 sets up the
   video, 2 moves on once the screen has been built. */
void dispatch_high_score_display_setup(void)
{
	switch (scene_subsubstep)
	{
	case 0:
		start_high_score_display();
		return;
	case 1:
		set_up_high_score_display();
		return;
	case 2:
		enter_high_score_display_when_built();
		return;
	}
}

/* Queues job 7, clears all display RAM and moves to the next scene_subsubstep. */
void start_high_score_display(void)
{
	uint16_t value = 0;

	jobs_pending++;
	value = 7u;
	enqueue_job_word(value);
	clear_all_display_ram();
	scene_subsubstep++;
}

/* Once the jobs are done, sets the layer priorities, resets the dimming and scroll state, loads the
   list's palette and two colour cycle tables, queues job 6912, sets screen_building and moves to the
   next scene_subsubstep. */
void set_up_high_score_display(void)
{
	uint8_t saved_output_flags = 0;
	uint16_t job_value = 0;
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (jobs_pending != 0u)
		return;
	io_write8(PRIORITY_5C0705, 0x24u);
	io_write8(PRIORITY_5C0709, 0x34u);
	io_write8(PRIORITY_5C0707, 0x2Cu);
	io_write8(PRIORITY_5C070B, 0x26u);
	saved_output_flags = board_output & 0xFu;
	board_output = saved_output_flags;
	io_write8(IO_1C0301, saved_output_flags);
	init_scroll_state(&ignored, &ignored_2);
	scene_subsubstep++;
	record = palette_record_00da40_ADDRESS;
	copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
	entry_list = colour_cycles_010da4_ADDRESS;
	start_colour_cycles(entry_list);
	entry_list = wave_screen_colour_cycles_ADDRESS;
	start_colour_cycles(entry_list);
	job_value = 0u;
	job_value += 0x1B00u;
	enqueue_job_word(job_value);
	screen_building = 1u;
}

/* Once the screen has been built, moves to the next scene_substep and clears substep_timer and
   scene_subsubstep. */
void enter_high_score_display_when_built(void)
{
	if (screen_building == 0u)
	{
		scene_substep++;
		substep_timer = 0u;
		scene_subsubstep = 0u;
	}
}

/* Processes the display list and then runs one step of the high score list display. */
void run_high_score_display(void)
{
	step_colour_cycles(0u);
	switch (scene_subsubstep)
	{
	case 0:
		break;
	}
	step_high_score_display();
}

/* Draws the next line of the high score list, advances the sound buffer base and, once substep_timer
   passes 20, moves to the next game_scene and clears the step values. */
void step_high_score_display(void)
{
	draw_next_high_score_line();
	scroll_layer_b_one_pixel();
	if (substep_timer > 0x14u)
	{
		game_scene++;
		scene_timer = 0u;
		scene_step = 0u;
		step_timer = 0u;
		scene_substep = 0u;
		substep_timer = 0u;
		scene_subsubstep = 0u;
	}
}

/* When the scrolling layer is on a line boundary, draws the text record for the current line
   (substep_timer) and, for the lines that are table entries, the entry's initials and its score; then
   moves to the next line. */
void draw_next_high_score_line(void)
{
	uint8_t entry_slot_index = 0, font_index = 0, is_sprite = 0, priority = 0;
	uint32_t data_stream = 0, digit_data = 0, ignored = 0, record = 0, tile_ram_cursor_copy = 0;
	uint16_t entry_slot_count = 0;

	if ((layer_b_scroll_y & 0x1FFFFFu) != 0u)
		return;
	record = high_score_texts[substep_timer];
	draw_mixed_score_record(record, &tile_ram_cursor_copy, &ignored);
	entry_slot_count = substep_timer - 3u;
	entry_slot_index = entry_slot_count;
	if ((int16_t)entry_slot_count >= 0 && entry_slot_index <= 9u)
	{
		tile_ram_cursor_copy = ((tile_ram_cursor_copy & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) - 0x38u;
		tile_ram_cursor = tile_ram_cursor_copy;
		data_stream = 0x104400u + (int16_t)((substep_timer - 3u) << 3);
		is_sprite = 6u;
		font_index = 1u;
		draw_mixed_digit_string(is_sprite, font_index, data_stream, &tile_ram_cursor_copy, &ignored);
		tile_ram_cursor_copy = ((tile_ram_cursor_copy & ~0xFFFFu) | (tile_ram_cursor & 0xFFFFu)) + 4u;
		tile_ram_cursor = tile_ram_cursor_copy;
		digit_data = 0x104408u + (int16_t)((substep_timer - 3u) << 3);
		priority = 3u;
		draw_high_score_value(priority, tile_ram_cursor_copy, digit_data);
	}
	substep_timer++;
}

/* Draws a high score value as sprites: unpacks the eight BCD digits, skips the leading zeros and draws
   each digit as a sprite quad row, with a separator after every three digits from the right. */
void draw_high_score_value(uint8_t priority, uint32_t tile_ram, uint32_t digit_data)
{
	uint8_t sprite_index = 0;
	uint16_t count = 0, count_2 = 0;
	uint32_t digit_stack_pointer = 0, tile_data = 0;
	uint8_t glyph_code = 0;
	uint16_t digit_count = 0, sprite_column_count = 0, sprite_column_remaining = 0;

	digit_stack_pointer = memory_sp - 4u;
	count = 3u;
	do
	{
		digit_data--;
		digit_stack_pointer--;
		mem_write8(digit_stack_pointer, mem_read8(digit_data) & 0xFu);
		digit_stack_pointer--;
		mem_write8(digit_stack_pointer, mem_read8(digit_data) >> 4);
		digit_count = count - 1u;
		count = digit_count;
	} while (digit_count != 0xFFFFu);
	priority = (uint8_t)(priority << 5);
	sprite_index = 0x2Eu;
	tile_data = font_0091b0_ADDRESS;
	tile_ram = draw_big_font_glyph(priority, sprite_index, tile_ram, tile_data);
	count_2 = 7u;
	for (;;)
	{
		glyph_code = mem_read8(digit_stack_pointer);
		sprite_index = glyph_code;
		if (glyph_code != 0u)
		{
			do
			{
				sprite_index = mem_read8(digit_stack_pointer);
				tile_data = font_0091b0_ADDRESS;
				digit_stack_pointer++;
				tile_ram = draw_big_font_glyph(priority, sprite_index, tile_ram, tile_data);
				if (count_2 == 6u || count_2 == 3u)
				{
					sprite_index = 0xFCu;
					tile_data = font_0091b0_ADDRESS;
					tile_ram = draw_big_font_glyph(priority, sprite_index, tile_ram, tile_data);
				}
				sprite_column_count = count_2 - 1u;
				count_2 = sprite_column_count;
			} while (sprite_column_count != 0xFFFFu);
			break;
		}
		digit_stack_pointer++;
		sprite_column_remaining = count_2 - 1u;
		count_2 = sprite_column_remaining;
		if (sprite_column_remaining == 0xFFFFu)
		{
			tile_data = font_0091b0_ADDRESS;
			draw_big_font_glyph(priority, sprite_index, tile_ram, tile_data);
			break;
		}
	}
	memory_sp = digit_stack_pointer + 4u;
}

/* Resets stage object counters and sets up wave spawn table pointers and shift values for the current
   stage. */
void setup_wave_spawn_table(void)
{
	init_wave_spawn_pointers();
}

/* Runs one frame of the stage: updates the score differences, calculates the difficulty rank, steps the
   wave entities and all game objects, updates the riders' mounts, checks riding and boss spawns and the
   camera bounds, draws the sprites, writes the protection word and resolves sprite overlaps. */
void run_stage_frame(uint32_t score, uint32_t scroll_flags, uint32_t map_base, uint32_t frame_value, uint32_t tile_index, uint32_t tile_offset, uint32_t tile_data_table)
{
	uint32_t tile_data_scratch = 0;

	empty_scene_dispatch_hook();
	compute_layer_movement();
	score = calculate_difficulty_rank(score);
	run_wave_entity_step_loop(&score, &scroll_flags, &map_base, &frame_value, &tile_index, &tile_offset, &tile_data_scratch, &tile_data_table);
	tick_game_objects_and_clear_flag(score, map_base, &scroll_flags, &frame_value, &tile_index, &tile_offset, &tile_data_scratch, &tile_data_table);
	update_riding_and_draw(scroll_flags, frame_value, tile_index, tile_offset, tile_data_scratch, tile_data_table);
	write_protection_word();
	resolve_all_sprite_overlaps();
}

/* Runs one frame of the bounty tally: the same as run_stage_frame but it only applies the mount speeds
   and draws, without the riding check, boss spawn or camera bounds. */
void run_tally_frame(uint32_t score, uint32_t scroll_flags, uint32_t map_base, uint32_t frame_value, uint32_t tile_index, uint32_t tile_offset, uint32_t tile_data_table)
{
	uint32_t tile_data_scratch = 0;

	empty_scene_dispatch_hook();
	compute_layer_movement();
	score = calculate_difficulty_rank(score);
	run_wave_entity_step_loop(&score, &scroll_flags, &map_base, &frame_value, &tile_index, &tile_offset, &tile_data_scratch, &tile_data_table);
	tick_game_objects_and_clear_flag(score, map_base, &scroll_flags, &frame_value, &tile_index, &tile_offset, &tile_data_scratch, &tile_data_table);
	update_mounts_and_draw(scroll_flags, frame_value, tile_index, tile_offset, tile_data_scratch, tile_data_table);
	write_protection_word();
	resolve_all_sprite_overlaps();
}

/* Counts the players in play into player_count, adds up the lives they have lost (capped at 8), takes
   the base from the difficulty setting and adds the rank step for the stage (plus 8 on the second loop),
   clamps it, uses zero in the attract and stores the result divided by 16 in difficulty_rank. */
uint32_t CONSOLE_ORIGINAL(calculate_difficulty_rank)(uint32_t score)
{
	uint8_t lives_lost_total = 0, players_playing_mask = 0;
	uint16_t d7 = 0, difficulty_index = 0, lives_lost_capped = 0, lives_lost_running_sum = 0;
	uint32_t rank_step_pointer = 0;
	uint8_t p2_lives_lost_val = 0, lives_lost_p1 = 0, p3_lives_lost_val = 0, lives_lost_to_p2 = 0, rank_step_score = 0, rank_score_before_step = 0, p4_lives_lost_val = 0, lives_lost_to_p3 = 0;

	players_playing_mask = players_playing;
	lives_lost_total = 0u;
	if ((players_playing_mask & 1u) != 0u)
		lives_lost_total++;
	if ((players_playing_mask & 2u) != 0u)
		lives_lost_total++;
	if ((players_playing_mask & 4u) != 0u)
		lives_lost_total++;
	if ((players_playing_mask & 8u) != 0u)
		lives_lost_total++;
	player_count = lives_lost_total;
	difficulty_index = difficulty_in_use;
	score = (score & ~0xFFu) | rank_bases[difficulty_index];
	lives_lost_running_sum = p1_lives_lost;
	p2_lives_lost_val = p2_lives_lost;
	lives_lost_p1 = lives_lost_running_sum;
	lives_lost_capped = (uint8_t)(lives_lost_p1 + p2_lives_lost_val);
	if ((uint8_t)(lives_lost_p1 + p2_lives_lost_val) < lives_lost_p1)
		d7 = 8u;
	else
	{
		p3_lives_lost_val = p3_lives_lost;
		lives_lost_to_p2 = lives_lost_capped;
		d7 = (uint8_t)(lives_lost_to_p2 + p3_lives_lost_val);
		if ((uint8_t)(lives_lost_to_p2 + p3_lives_lost_val) < lives_lost_to_p2)
		{
			d7 = 8u;
			rank_step_pointer = rank_steps[d7 & 0x3FFFu];
			d7 = stage_number;
			d7 = (uint8_t)(d7 + second_loop);
			rank_step_score = RANK_STEP_BY_STAGE(rank_step_pointer + d7);
			rank_score_before_step = score;
			score = (score & ~0xFFu) | (uint8_t)(rank_score_before_step + rank_step_score);
			if ((uint8_t)(rank_score_before_step + rank_step_score) < rank_score_before_step)
				score = (score & ~0xFFu) | 0xF0u;
			if (game_on == 0u)
				score = 0u;
			score = (score & ~0xFFu) | ((uint8_t)score >> 4);
			difficulty_rank = score;
			return score;
		}
		p4_lives_lost_val = p4_lives_lost;
		lives_lost_to_p3 = d7;
		d7 = (uint8_t)(lives_lost_to_p3 + p4_lives_lost_val);
		if ((uint8_t)(lives_lost_to_p3 + p4_lives_lost_val) < lives_lost_to_p3 || d7 > 8u)
		{
			d7 = 8u;
			rank_step_pointer = rank_steps[d7 & 0x3FFFu];
			d7 = stage_number;
			d7 = (uint8_t)(d7 + second_loop);
			rank_step_score = RANK_STEP_BY_STAGE(rank_step_pointer + d7);
			rank_score_before_step = score;
			score = (score & ~0xFFu) | (uint8_t)(rank_score_before_step + rank_step_score);
			if ((uint8_t)(rank_score_before_step + rank_step_score) < rank_score_before_step)
				score = (score & ~0xFFu) | 0xF0u;
			if (game_on == 0u)
				score = 0u;
			score = (score & ~0xFFu) | ((uint8_t)score >> 4);
			difficulty_rank = score;
			return score;
		}
	}
	rank_step_pointer = rank_steps[d7 & 0x3FFFu];
	d7 = stage_number;
	d7 = (uint8_t)(d7 + second_loop);
	rank_step_score = RANK_STEP_BY_STAGE(rank_step_pointer + d7);
	rank_score_before_step = score;
	score = (score & ~0xFFu) | (uint8_t)(rank_score_before_step + rank_step_score);
	if ((uint8_t)(rank_score_before_step + rank_step_score) < rank_score_before_step)
		score = (score & ~0xFFu) | 0xF0u;
	if (game_on == 0u)
		score = 0u;
	score = (score & ~0xFFu) | ((uint8_t)score >> 4);
	difficulty_rank = score;
	return score;
}

/* Once the sprite RAM update is complete, draws Steve's name text as sprites, sets substep_timer to 180
   frames and moves to the next scene_subsubstep. */
void draw_steve_name_text(void)
{
	uint32_t update_complete = 0;
	uint32_t data_stream = 0, data_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	step_palette_fade(&ignored, &ignored_2, &ignored_3, &update_complete);
	if (update_complete)
	{
		data_stream = steve_name_text_ADDRESS;
		data_table = font_0091b0_ADDRESS;
		draw_font_string_records(data_table, &ignored_4, &data_stream);
		substep_timer = 0xB4u;
		scene_subsubstep++;
	}
}

/* Once the sprite RAM update is complete, draws Billy's name text as sprites, sets substep_timer to 180
   frames and moves to the next scene_subsubstep. */
void draw_billy_name_text(void)
{
	uint32_t update_complete = 0;
	uint32_t data_stream = 0, data_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	step_palette_fade(&ignored, &ignored_2, &ignored_3, &update_complete);
	if (update_complete)
	{
		data_stream = billy_name_text_ADDRESS;
		data_table = font_0091b0_ADDRESS;
		draw_font_string_records(data_table, &ignored_4, &data_stream);
		substep_timer = 0xB4u;
		scene_subsubstep++;
	}
}

/* Once the sprite RAM update is complete, draws Bob's name text as sprites, sets substep_timer to 180
   frames and moves to the next scene_subsubstep. */
void draw_bob_name_text(void)
{
	uint32_t update_complete = 0;
	uint32_t data_stream = 0, data_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	step_palette_fade(&ignored, &ignored_2, &ignored_3, &update_complete);
	if (update_complete)
	{
		data_stream = bob_name_text_ADDRESS;
		data_table = font_0091b0_ADDRESS;
		draw_font_string_records(data_table, &ignored_4, &data_stream);
		substep_timer = 0xB4u;
		scene_subsubstep++;
	}
}

/* Counts substep_timer down; when it ends clears the sprites of Bob's name text, decompresses a fade
   palette, sets substep_timer to 30 and moves to the next scene_subsubstep. */
void clear_bob_name_and_change_palette(void)
{
	uint32_t data_stream = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, source = 0;
	uint8_t timer_count = 0;

	timer_count = substep_timer;
	substep_timer = timer_count - 1u;
	if (timer_count == 1u)
	{
		data_stream = bob_name_text_ADDRESS;
		clear_font_string_records(&ignored, &data_stream);
		source = fade_06ebbc_ADDRESS;
		start_palette_fade_from_records(source, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
		scene_subsubstep++;
		substep_timer = 0x1Eu;
	}
}

/* Once the sprite RAM update is complete, sets substep_timer to 30 frames and moves to the next
   scene_subsubstep. */
void flush_sprites_and_set_short_delay(void)
{
	uint32_t update_complete = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	step_palette_fade(&ignored, &ignored_2, &ignored_3, &update_complete);
	if (update_complete)
	{
		substep_timer = 0x1Eu;
		scene_subsubstep++;
	}
}

/* Runs the next map block command and, once none is pending, decompresses a fade palette and moves to
   the next scene_subsubstep. */
void run_map_commands_then_change_palette(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, source = 0;

	execute_next_map_command();
	if ((uint8_t)map_command_delay == 0u)
	{
		source = fade_06eeca_ADDRESS;
		start_palette_fade_from_records(source, &ignored, &ignored_2, &ignored_3, &ignored_4);
		scene_subsubstep++;
	}
}

/* Once the sprite RAM update is complete, draws Cormano's name text as sprites, sets substep_timer to
   180 frames and moves to the next scene_subsubstep. */
void draw_cormano_name_text(void)
{
	uint32_t update_complete = 0;
	uint32_t data_stream = 0, data_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	step_palette_fade(&ignored, &ignored_2, &ignored_3, &update_complete);
	if (update_complete)
	{
		data_stream = cormano_name_text_ADDRESS;
		data_table = font_0091b0_ADDRESS;
		draw_font_string_records(data_table, &ignored_4, &data_stream);
		substep_timer = 0xB4u;
		scene_subsubstep++;
	}
}
