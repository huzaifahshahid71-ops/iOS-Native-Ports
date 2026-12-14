/**
 *    Name:        stage/setup.c
 *    Description: a stage's set-up: its scenes, scenery and display
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the game mode each frame by dispatching game_scene to its scene handlers: stage init, player
   join, the stage screen, stage start-up, the main game loop, the bounty screen, the wave display, the
   wave main phase and the bonus stage; then lets the test switch send the game to the test mode. */
void CONSOLE_ORIGINAL(dispatch_game_mode_scene)(uint32_t input_byte, uint32_t input_word, uint32_t input_word_high, uint32_t input_word_mid, uint32_t input_word_low)
{
	switch (game_scene)
	{
	case 0:
		dispatch_stage_init_state();
		break;
	case 1:
		reset_player_join_state();
		break;
	case 2:
		dispatch_bonus_phase();
		break;
	case 3:
		process_wave_init_sequence();
		break;
	case 4:
		run_main_game_loop(input_word_high, input_word_mid, input_word_low);
		break;
	case 5:
		update_stage_end_scene(input_byte, input_word, input_word_high, input_word_mid, input_word_low);
		break;
	case 6:
		run_play_ended_scene();
		break;
	case 7:
		dispatch_end_screen_step();
		break;
	case 8:
		run_bonus_stage_phase_dispatch();
		break;
	}
	enter_test_mode_on_test_switch();
}

/* Switches to the test mode (game mode 3) and clears every scene step and timer when the test switch
   (board_inputs bit 7) is on and the test mode is not already running. */
void enter_test_mode_on_test_switch(void)
{
	if ((board_inputs & 0x80u) != 0u && game_mode != 3u)
	{
		game_mode = 3u;
		mode_step = 0u;
		mode_timer = 0u;
		game_scene = 0u;
		scene_timer = 0u;
		scene_step = 0u;
		step_timer = 0u;
		scene_substep = 0u;
		substep_timer = 0u;
		scene_subsubstep = 0u;
		subsubstep_timer = 0u;
		scene_minor_step = 0u;
		minor_step_timer = 0u;
		scene_last_step = 0u;
	}
}

/* Runs the test mode (game mode 3): the low byte of mode_step picks between two handlers that each
   dispatch game_scene through their own table, the second after computing a mask. */
void dispatch_test_mode_step(void)
{
	switch ((uint8_t)mode_step)
	{
	case 0:
		dispatch_test_mode_setup_scene();
		return;
	case 1:
		dispatch_test_mode_menu_scene();
		return;
	}
}

/* Appends a word to the job queue at its write pointer and moves the pointer on, wrapping to the start
   of the queue at its end. */
void enqueue_job_word(uint16_t value)
{
	uint32_t queue_write_pointer = 0;

	queue_write_pointer = job_queue_write;
	mem_write16(queue_write_pointer, value);
	queue_write_pointer += 2u;
	if (queue_write_pointer > 0x1046FFu)
		queue_write_pointer = JOB_QUEUE_ENTRY_ADDRESS(0);
	job_queue_write = queue_write_pointer;
}

/* Queues the 16-bit job words of a table one by one until the end mark FFFF. */
void enqueue_job_words_from_table(uint32_t wave_table)
{
	uint16_t job_word = 0;

	for (;;)
	{
		job_word = mem_read16(wave_table);
		wave_table += 2u;
		if (job_word == 0xFFFFu)
			break;
		enqueue_job_word(job_word);
	}
}

/* Unused: Clears test_area_start and exception_pending, then returns from the exception. */
void clear_test_area_start_and_exception_pending_then_rte(void)
{
	test_area_start = 0u;
	exception_pending = 0u;
	return_from_exception();
}

/* Each frame drives the two coin counter outputs (pulse timers and board_output bits 0 and 1), detects
   the coins put in this frame and credits them: coin slots 0 to 3 through the coinage count, slots 4 to
   7 as one credit each, or lives_per_credit lives for a player already in the game. */
void process_coin_inputs(void)
{
	uint8_t coin_counter_bits = 0, counter_index = 0, output_with_counter = 0, wave_index = 0;
	uint32_t accumulator_a = 0, accumulator_b = 0, score_pointer = 0, step_counter = 0, timer_record = 0, unused = 0, value_pointer = 0;

	timer_record = COIN_COUNTER_ADDRESS(0);
	update_coin_counter_pulse(timer_record);
	output_with_counter = board_output & ~1u;
	if (COIN_COUNTER(COIN_COUNTER_ADDRESS(0))->on != 0u)
		output_with_counter |= 1u;
	board_output = output_with_counter;
	io_write8(IO_1C0301, output_with_counter);
	timer_record = COIN_COUNTER_ADDRESS(1);
	update_coin_counter_pulse(timer_record);
	coin_counter_bits = board_output & ~2u;
	if (COIN_COUNTER(COIN_COUNTER_ADDRESS(1))->on != 0u)
		coin_counter_bits |= 2u;
	board_output = coin_counter_bits;
	io_write8(IO_1C0301, coin_counter_bits);
	detect_new_coins();
	if ((new_coins & 1u) != 0u)
	{
		step_counter = COIN_SLOT_ADDRESS(0);
		unused = COIN_COUNTER_ADDRESS(0);
		accumulator_a = COIN_CREDIT_ADDRESS(0);
		accumulator_b = PLAYER_RECORD_ADDRESS(0);
		wave_index = 0u;
		count_coin_toward_credit(wave_index, step_counter, unused, accumulator_a, accumulator_b);
	}
	if ((new_coins & 2u) != 0u)
	{
		step_counter = COIN_SLOT_ADDRESS(1);
		unused = COIN_COUNTER_ADDRESS(0);
		accumulator_a = COIN_CREDIT_ADDRESS(1);
		accumulator_b = PLAYER_RECORD_ADDRESS(1);
		wave_index = 1u;
		count_coin_toward_credit(wave_index, step_counter, unused, accumulator_a, accumulator_b);
	}
	if ((new_coins & 4u) != 0u)
	{
		step_counter = COIN_SLOT_ADDRESS(2);
		unused = COIN_COUNTER_ADDRESS(0);
		accumulator_a = COIN_CREDIT_ADDRESS(2);
		accumulator_b = PLAYER_RECORD_ADDRESS(2);
		wave_index = 2u;
		count_coin_toward_credit(wave_index, step_counter, unused, accumulator_a, accumulator_b);
	}
	if ((new_coins & 8u) != 0u)
	{
		step_counter = COIN_SLOT_ADDRESS(3);
		unused = COIN_COUNTER_ADDRESS(0);
		accumulator_a = COIN_CREDIT_ADDRESS(3);
		accumulator_b = PLAYER_RECORD_ADDRESS(3);
		wave_index = 3u;
		count_coin_toward_credit(wave_index, step_counter, unused, accumulator_a, accumulator_b);
	}
	if ((new_coins & 0x10u) != 0u)
	{
		score_pointer = COIN_CREDIT_ADDRESS(0);
		value_pointer = PLAYER_RECORD_ADDRESS(0);
		counter_index = 0u;
		credit_coin_directly(counter_index, score_pointer, value_pointer);
	}
	if ((new_coins & 0x20u) != 0u)
	{
		score_pointer = COIN_CREDIT_ADDRESS(1);
		value_pointer = PLAYER_RECORD_ADDRESS(1);
		counter_index = 1u;
		credit_coin_directly(counter_index, score_pointer, value_pointer);
	}
	if ((new_coins & 0x40u) != 0u)
	{
		score_pointer = COIN_CREDIT_ADDRESS(2);
		value_pointer = PLAYER_RECORD_ADDRESS(2);
		counter_index = 2u;
		credit_coin_directly(counter_index, score_pointer, value_pointer);
	}
	if ((new_coins & 0x80u) != 0u)
	{
		score_pointer = COIN_CREDIT_ADDRESS(3);
		value_pointer = PLAYER_RECORD_ADDRESS(3);
		counter_index = 3u;
		credit_coin_directly(counter_index, score_pointer, value_pointer);
	}
}

/* Drives one coin counter output: when idle and a pulse is pending it takes one, turns the counter on
   and starts a 60-frame timer, and the counter goes off again when the timer falls to 30. */
void update_coin_counter_pulse(uint32_t timer_record)
{
	uint8_t countdown = 0;
	uint8_t timer_byte = 0;

	timer_byte = COIN_COUNTER(timer_record)->timer;
	countdown = timer_byte;
	if (timer_byte == 0u)
	{
		if (COIN_COUNTER(timer_record)->pulses != 0u)
		{
			COIN_COUNTER(timer_record)->pulses--;
			COIN_COUNTER(timer_record)->on = 1u;
			COIN_COUNTER(timer_record)->timer = 0x3Cu;
		}
	}
	else
	{
		countdown--;
		COIN_COUNTER(timer_record)->timer = countdown;
		if (countdown == 0x1Eu)
			COIN_COUNTER(timer_record)->on = 0u;
	}
}

/* Unless the test mode is running, sets new_coins to the coin switches pressed this frame and not in the
   two frames before, and queues sound command 1 when there is any. */
void detect_new_coins(void)
{
	uint8_t new_coin_mask = 0, value = 0;

	new_coins = 0u;
	if (game_mode != 3u)
	{
		new_coin_mask = ~(coin_inputs_last | coin_inputs_before) & coin_inputs;
		new_coins = new_coin_mask;
		if (new_coin_mask != 0u && game_mode != 3u)
		{
			if (game_on != 0u)
			{
				value = 1u;
				enqueue_sound_byte(value);
			}
			else
			{
				value = 1u;
				enqueue_sound_byte(value);
			}
		}
	}
}

/* Counts one coin of a coin slot toward its coinage and, when the count reaches the coins needed (a
   different amount for the slot's first credit), adds the credits to the player's credits, or
   lives_per_credit times that amount to the lives of a player already in the game, saturating at 255,
   and marks the slot as credited. */
void count_coin_toward_credit(uint8_t wave_index, uint32_t step_counter, uint32_t unused, uint32_t accumulator_a, uint32_t accumulator_b)
{
	uint8_t credits = 0, lives = 0;
	uint16_t coins_needed_offset = 0, credits_given_offset = 0;
	uint8_t credits_before = 0, credits_to_add = 0, lives_before = 0, lives_gained = 0;

	coins_needed_offset = 1u;
	credits_given_offset = 2u;
	if (first_credit_extra_coins != 0u && (slots_credited & shl32(1u, (int)(wave_index))) != 0u)
	{
		coins_needed_offset = 3u;
		credits_given_offset = 4u;
	}
	COIN_COUNTER(unused)->pulses++;
	COIN_SLOT(step_counter)->count++;
	if (COIN_SLOT(step_counter)->count != mem_read8(step_counter + coins_needed_offset))
		return;
	if ((players_in_game & shl32(1u, (int)(wave_index))) == 0u)
	{
		credits_this_frame |= shl32(1u, (int)(wave_index));
		credits_before = COIN_CREDIT(accumulator_a)->credits;
		credits_to_add = mem_read8(step_counter + credits_given_offset);
		credits = (uint8_t)(credits_to_add + credits_before);
		if ((uint8_t)(credits_to_add + credits_before) < credits_to_add)
			credits = 0xFFu;
		COIN_CREDIT(accumulator_a)->credits = credits;
	}
	else
	{
		lives_before = PLAYER_RECORD(accumulator_b)->lives;
		lives_gained = lives_per_credit * mem_read8(step_counter + credits_given_offset);
		lives = (uint8_t)(lives_gained + lives_before);
		if ((uint8_t)(lives_gained + lives_before) < lives_gained)
			lives = 0xFFu;
		PLAYER_RECORD(accumulator_b)->lives = lives;
	}
	COIN_SLOT(step_counter)->count = 0u;
	slots_credited |= shl32(1u, (int)(wave_index));
}

/* Credits a coin of the second group of coin bits directly: adds one credit (saturating at 255) when the
   player is not in the game, otherwise adds lives_per_credit lives, and marks the slot as credited. */
void credit_coin_directly(uint8_t counter_index, uint32_t score_pointer, uint32_t value_pointer)
{
	uint8_t credits = 0, lives = 0;
	uint8_t credits_2 = 0, lives_before = 0, lives_to_add = 0;

	if ((players_in_game & shl32(1u, (int)(counter_index))) == 0u)
	{
		credits_this_frame |= shl32(1u, (int)(counter_index));
		credits_2 = COIN_CREDIT(score_pointer)->credits;
		credits = (uint8_t)(credits_2 + 1u);
		if ((uint8_t)(credits_2 + 1u) < credits_2)
			credits = 0xFFu;
		COIN_CREDIT(score_pointer)->credits = credits;
	}
	else
	{
		lives_before = PLAYER_RECORD(value_pointer)->lives;
		lives_to_add = lives_per_credit;
		lives = (uint8_t)(lives_to_add + lives_before);
		if ((uint8_t)(lives_to_add + lives_before) < lives_to_add)
			lives = 0xFFu;
		PLAYER_RECORD(value_pointer)->lives = lives;
	}
	slots_credited |= shl32(1u, (int)(counter_index));
}

/* Moves to the next step of the game mode (low byte of mode_step) and restarts the scene state at its
   first scene and step. */
void advance_mode_step_and_restart_scene(void)
{
	mode_step = (mode_step & 0xFF00u) | ((uint8_t)mode_step + 1u & 0xFFu);
	game_scene = 0u;
	scene_step = 0u;
	scene_substep = 0u;
}

/* Runs the attract step shown when players have credits, dispatching game_scene: 0 prepares the display
   and layers, 1 loads its palette and job words, 2 draws the credited players' sprites and runs the
   screen's timer. */
void dispatch_wave_display_step(void)
{
	switch (game_scene)
	{
	case 0:
		dispatch_display_state();
		return;
	case 1:
		load_stage_display_data();
		return;
	case 2:
		dispatch_wave_substep();
		return;
	}
}

/* Dispatches scene_step of the screen's first scene: 0 clears the display and queues the job that
   scene_step 1 waits for, 1 resets the layers and either leaves the step when nobody has credits or
   moves on to the next scene. */
void dispatch_display_state(void)
{
	switch (scene_step)
	{
	case 0:
		start_sequence_if_idle();
		return;
	case 1:
		reset_layers_then_check_credits();
		return;
	}
}

/* When the job queue is idle, clears all display RAM, queues job word 7 (counted in jobs_pending), moves
   to the next scene_step and plays sound command 0 if sound is enabled. */
void start_sequence_if_idle(void)
{
	uint8_t sound_byte = 0;
	uint16_t value = 0;

	if (jobs_pending != 0u)
		return;
	clear_all_display_ram();
	jobs_pending++;
	value = 7u;
	enqueue_job_word(value);
	scene_step++;
	sound_byte = 0u;
	play_sound_if_enabled(sound_byte, 0u);
}

/* When the job queue is idle, sets the three layer priority values, clears the dimming bits of
   board_output, resets the scroll state and direction, then ends the attract step if no player has
   credits and free play is off, otherwise moves to the next scene. */
void reset_layers_then_check_credits(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (jobs_pending != 0u)
		return;
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	io_write8(PRIORITY_5C070B, 0x26u);
	board_output &= 0xFu;
	io_write8(IO_1C0301, board_output);
	init_scroll_state(&ignored, &ignored_2);
	apply_screen_flip();
	if ((COIN_CREDIT(COIN_CREDIT_ADDRESS(0))->credits | COIN_CREDIT(COIN_CREDIT_ADDRESS(1))->credits | COIN_CREDIT(COIN_CREDIT_ADDRESS(2))->credits | COIN_CREDIT(COIN_CREDIT_ADDRESS(3))->credits | free_play) == 0u)
	{
		mode_step = (mode_step & 0xFF00u) | ((uint8_t)mode_step + 1u & 0xFFu);
		game_scene = 0u;
		scene_step = 0u;
		return;
	}
	game_scene++;
	scene_step = 0u;
}

/* Moves to the next scene, loads a palette record, builds a palette lookup table, fills the sprite RAM
   with its pattern and queues a table of job words. */
void load_stage_display_data(void)
{
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0, wave_table = 0;

	game_scene++;
	scene_step = 0u;
	record = palette_record_00dbbc_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_2, &ignored_3);
	entry_list = colour_cycles_010da4_ADDRESS;
	start_colour_cycles(entry_list);
	set_ascending_sprite_priorities();
	wave_table = queued_words_002c88_ADDRESS;
	enqueue_job_words_from_table(wave_table);
}

/* Dispatches scene_step of the credits screen's last scene: 0 draws the credited players' sprites, 1
   runs the screen's wait timer. */
void dispatch_wave_substep(void)
{
	switch (scene_step)
	{
	case 0:
		draw_credited_player_sprites();
		return;
	case 1:
		update_screen_wait_timer();
		return;
	}
}

/* Writes the sprite table of each player slot that has credits (or of all when free play is on) into the
   sprite RAM, queues an extra table of job words when region_variant is 0, sets mode_timer to 14 and
   moves to the next scene_step. */
void draw_credited_player_sprites(void)
{
	uint32_t dest_address = 0, source_table = 0, wave_table = 0;

	if ((COIN_CREDIT(COIN_CREDIT_ADDRESS(0))->credits | free_play) != 0u)
	{
		source_table = sprite_list_002b66_ADDRESS;
		dest_address = 0x180000u;
		write_sprite_table_entries(dest_address, source_table);
	}
	if ((COIN_CREDIT(COIN_CREDIT_ADDRESS(1))->credits | free_play) != 0u)
	{
		source_table = sprite_list_002b84_ADDRESS;
		dest_address = SPRITE_RAM + 0x100u;
		write_sprite_table_entries(dest_address, source_table);
	}
	if ((COIN_CREDIT(COIN_CREDIT_ADDRESS(2))->credits | free_play) != 0u)
	{
		source_table = sprite_list_002ba2_ADDRESS;
		dest_address = SPRITE_RAM + 0x200u;
		write_sprite_table_entries(dest_address, source_table);
	}
	if ((COIN_CREDIT(COIN_CREDIT_ADDRESS(3))->credits | free_play) != 0u)
	{
		source_table = sprite_list_002bc0_ADDRESS;
		dest_address = SPRITE_RAM + 0x300u;
		write_sprite_table_entries(dest_address, source_table);
	}
	if (region_variant == 0u)
	{
		wave_table = queued_words_002c94_ADDRESS;
		enqueue_job_words_from_table(wave_table);
	}
	mode_timer = 0xEu;
	scene_timer = 0u;
	scene_step++;
}

/* If a coin was put in this frame, goes back one scene_step so the screen is redrawn; otherwise
   processes the display list and a score digit row and, every 64 frames, counts mode_timer down, ending
   with a cleared sprite RAM and the next mode step. */
void update_screen_wait_timer(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t mode_timer_snapshot = 0;

	if (credits_this_frame != 0u)
	{
		scene_step--;
		return;
	}
	step_colour_cycles(0u);
	draw_all_player_statuses(&ignored, &ignored_2, &ignored_3, &ignored_4);
	if ((vblank_count & 0x3Fu) == 0u)
	{
		mode_timer_snapshot = mode_timer;
		mode_timer = mode_timer_snapshot - 1u;
		if (mode_timer_snapshot == 1u)
		{
			clear_display_entry_table();
			mode_step = (mode_step & 0xFF00u) | ((uint8_t)mode_step + 1u & 0xFFu);
			game_scene = 0u;
			scene_step = 0u;
		}
	}
}

/* Clears the dimming bits of board_output, resets the scene steps and sets the low byte of mode_step to
   1, restarting the attract at its first screen after a coin. */
void restart_attract_on_coin(void)
{
	uint8_t masked_output = 0;

	masked_output = board_output & 0x8Fu;
	board_output = masked_output;
	io_write8(IO_1C0301, masked_output);
	game_scene = 0u;
	scene_step = 0u;
	scene_substep = 0u;
	scene_subsubstep = 0u;
	mode_step = (mode_step & 0xFF00u) | 0x1u;
}

/* Attract step: restarts the attract when a coin was put in this frame, otherwise moves to the next mode
   step with the scene reset. */
void advance_attract_step_or_restart_on_coin(void)
{
	if (credits_this_frame != 0u)
	{
		restart_attract_on_coin();
		return;
	}
	mode_step = (mode_step & 0xFF00u) | ((uint8_t)mode_step + 1u & 0xFFu);
	game_scene = 0u;
	scene_step = 0u;
}

/* Attract step: restarts the attract on a coin; when demo_recording is 0 runs the scene handler,
   otherwise jumps to mode step 5 with all scene steps cleared. */
void run_attract_step_unless_recording(void)
{
	if (credits_this_frame != 0u)
	{
		restart_attract_on_coin();
		return;
	}
	if (demo_recording == 0u)
	{
		switch (game_scene)
		{
		case 0:
			dispatch_score_state();
			break;
		}
		return;
	}
	mode_step = (mode_step & 0xFF00u) | 0x5u;
	game_scene = 0u;
	scene_step = 0u;
	scene_substep = 0u;
	scene_subsubstep = 0u;
	scene_minor_step = 0u;
	scene_last_step = 0u;
}

/* Dispatches scene_step (its only case does nothing) and then always runs the handler that plays the
   scene_subsubstep sequence. */
void dispatch_score_state(void)
{
	switch (scene_step)
	{
	case 0:
		break;
	}
	run_sequence_until_no_boss_encounter();
}

/* Runs the sequence of scene_subsubstep and, once boss_encounter_state is 0, moves to the next mode step
   and clears all scene steps. */
void run_sequence_until_no_boss_encounter(void)
{
	dispatch_wave_sequence();
	if (boss_encounter_state == 0u)
	{
		mode_step = (mode_step & 0xFF00u) | ((uint8_t)mode_step + 1u & 0xFFu);
		game_scene = 0u;
		scene_step = 0u;
		scene_substep = 0u;
		scene_subsubstep = 0u;
		scene_minor_step = 0u;
		scene_last_step = 0u;
	}
}

/* Attract step: restarts the attract on a coin, otherwise dispatches game_scene: 0 clears the display, 1
   sets up the layers and palette, 2 runs the star animation, 3 waits on a countdown, 4 resets the scroll
   state and moves to the next mode step. */
void dispatch_wave_screen_state(void)
{
	if (credits_this_frame != 0u)
	{
		restart_attract_on_coin();
		return;
	}
	switch (game_scene)
	{
	case 0:
		reset_display_for_transition();
		break;
	case 1:
		init_display_if_idle();
		break;
	case 2:
		step_wave_animation();
		break;
	case 3:
		update_display_countdown();
		break;
	case 4:
		reset_score_scroll_state();
		break;
	}
}

/* Moves to the next scene, queues job word 7 (counted in jobs_pending) and clears all display RAM. */
void reset_display_for_transition(void)
{
	uint16_t value = 0;

	game_scene++;
	jobs_pending++;
	value = 7u;
	enqueue_job_word(value);
	clear_all_display_ram();
}

/* When the job queue is idle, clears the dimming bits of board_output, resets the scroll state, loads a
   palette record, fills the sprite RAM with its pattern and moves to the next scene with its step and
   timer cleared. */
void init_display_if_idle(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, record = 0;

	if (jobs_pending == 0u)
	{
		board_output &= 0xFu;
		io_write8(IO_1C0301, board_output);
		init_scroll_state(&ignored, &ignored_2);
		record = palette_record_00dde0_ADDRESS;
		copy_palette_from_record(record, &ignored_3, &ignored_4, &ignored_5);
		set_ascending_sprite_priorities();
		game_scene++;
		scene_timer = 0u;
		scene_step = 0u;
	}
}

/* Processes the display list, then dispatches scene_step of the star animation: 0 loads the sprite
   table, 1 moves two sprites apart, 2 scales them, 3 loads the final palette, sprites and job words;
   when region_variant is set it skips to the next scene with mode_timer at 1. */
void step_wave_animation(void)
{
	step_colour_cycles(0u);
	if (region_variant != 0u)
	{
		mode_timer = 1u;
		game_scene++;
		return;
	}
	switch (scene_step)
	{
	case 0:
		load_wave_sprite_table();
		return;
	case 1:
		update_star_sprite_position();
		return;
	case 2:
		animate_star_scale();
		return;
	case 3:
		init_wave_palette_and_sprites();
		return;
	}
}

/* Processes the display list and counts mode_timer down; when it reaches 1 it moves to the next scene,
   queues job word 7 and clears all display RAM. */
void update_display_countdown(void)
{
	uint16_t value = 0;
	uint8_t current_timer = 0;

	step_colour_cycles(0u);
	current_timer = mode_timer;
	mode_timer = current_timer - 1u;
	if (current_timer != 1u)
		return;
	game_scene++;
	jobs_pending++;
	value = 7u;
	enqueue_job_word(value);
	clear_all_display_ram();
}

/* When the job queue is idle, moves to the next mode step, restarts the scene and its step and substep,
   and resets the scroll state. */
void reset_score_scroll_state(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (jobs_pending != 0u)
		return;
	mode_step = (mode_step & 0xFF00u) | ((uint8_t)mode_step + 1u & 0xFFu);
	game_scene = 0u;
	scene_step = 0u;
	scene_substep = 0u;
	init_scroll_state(&ignored, &ignored_2);
}

/* Loads a fixed sprite table into the sprite RAM buffer and moves to the next scene_step. */
void load_wave_sprite_table(void)
{
	uint32_t source_table = 0;

	source_table = sprite_list_002f2e_ADDRESS;
	load_sprite_table_to_buffer(source_table);
	scene_step++;
}

/* Moves two star sprites apart horizontally by two pixels each frame, and advances a frame counter when
   one reaches its position. */
void update_star_sprite_position(void)
{
	OBJECT(SPRITE_RAM)->sprite_x -= 2u;
	OBJECT(SPRITE_RAM + 0x80u)->sprite_x += 2u;
	if (OBJECT(SPRITE_RAM)->sprite_x == 0x80u)
	{
		scene_step++;
		scene_timer = 0u;
	}
}

/* Animates two star sprites by scaling them from lookup tables based on a frame counter, advancing the
   counter each frame. */
void animate_star_scale(void)
{
	uint16_t scale_index_x = 0, scale_index_y = 0, scale_step_x = 0, scale_step_y = 0, scale_table_offset_y = 0, star_x_offset = 0, star_y_offset = 0;

	scale_index_y = scene_timer << 1;
	scale_step_x = star_scale_x_steps[scale_index_y / 2u];
	star_x_offset = ((int16_t)scale_step_x * 0x40u) >> 5;
	scale_step_y = star_scale_y_steps[scale_index_y / 2u];
	star_y_offset = ((int16_t)scale_step_y * 0x35u) >> 5;
	OBJECT(SPRITE_RAM)->sprite_x = 0x100u - star_x_offset;
	OBJECT(SPRITE_RAM)->sprite_y = 0xC5u - star_y_offset;
	OBJECT(SPRITE_RAM + 0x80u)->sprite_x = 0x100u + star_x_offset;
	OBJECT(SPRITE_RAM + 0x80u)->sprite_y = 0xC5u - star_y_offset;
	scale_index_x = (uint16_t)(scale_step_x << 1);
	OBJECT(SPRITE_RAM)->sprite_zoom_x = TABLE16(scale_table, (uint32_t)(int16_t)scale_index_x);
	OBJECT(SPRITE_RAM + 0x80u)->sprite_zoom_x = TABLE16(scale_table, (uint32_t)(int16_t)scale_index_x);
	scale_table_offset_y = (uint16_t)(scale_step_y << 1);
	OBJECT(SPRITE_RAM)->sprite_zoom_y = TABLE16(scale_table, (uint32_t)(int16_t)scale_table_offset_y);
	OBJECT(SPRITE_RAM + 0x80u)->sprite_zoom_y = TABLE16(scale_table, (uint32_t)(int16_t)scale_table_offset_y);
	scene_timer++;
	if (scene_timer >= 0x18u)
		scene_step++;
}

/* Builds a palette lookup table, loads a sprite table and queues a table of job words, sets mode_timer
   to 255 and moves to the next scene with its step and timer cleared. */
void init_wave_palette_and_sprites(void)
{
	uint32_t entry_list = 0, source_table = 0, wave_table = 0;

	entry_list = colour_cycles_01116a_ADDRESS;
	start_colour_cycles(entry_list);
	source_table = sprite_list_0030a8_ADDRESS;
	load_sprite_table_to_buffer(source_table);
	wave_table = queued_words_0030d4_ADDRESS;
	enqueue_job_words_from_table(wave_table);
	mode_timer = 0xFFu;
	game_scene++;
	scene_timer = 0u;
	scene_step = 0u;
}

/* Attract step that plays a demo: restarts the attract on a coin, otherwise dispatches game_scene: 0
   sets up the demo, 8 restarts the sequence and 1 to 7 run the same scene handlers as the game mode. */
void dispatch_demo_scene(uint32_t sound_number, uint32_t text_number, uint32_t stage_counter, uint32_t scroll_value, uint32_t direction)
{
	if (credits_this_frame != 0u)
	{
		restart_attract_on_coin();
		return;
	}
	switch (game_scene)
	{
	case 0:
		init_demo_scene();
		return;
	case 8:
		choose_next_attract_demo();
		return;
	case 1:
		reset_player_join_state();
		return;
	case 2:
		dispatch_bonus_phase();
		return;
	case 3:
		process_wave_init_sequence();
		return;
	case 4:
		run_main_game_loop(stage_counter, scroll_value, direction);
		return;
	case 5:
		update_stage_end_scene(sound_number, text_number, stage_counter, scroll_value, direction);
		return;
	case 6:
		run_play_ended_scene();
		return;
	case 7:
		dispatch_end_screen_step();
		return;
	}
}

/* Clears the display and work RAM, fills the four data blocks, points the four players' input logs at
   their buffers, loads the next demo's stage, players, lives, characters and recorded input streams,
   zeroes vblank_count and random_state and moves to the next scene. */
void init_demo_scene(void)
{
	uint16_t demo_index = 0;
	uint32_t demo_data_ptr = 0, ignored = 0, ignored_3 = 0;

	clear_all_display_ram();
	clear_stage_progress_state();
	clear_player_one_state(&ignored, &ignored_3);
	clear_player_two_state(&ignored, &ignored_3);
	clear_player_three_state(&ignored, &ignored_3);
	clear_player_four_state(&ignored, &ignored_3);
	input_log_p1 = 0x107004u;
	input_log_p2 = 0x107404u;
	input_log_p3 = 0x107804u;
	input_log_p4 = 0x107C04u;
	demo_index = demo_number << 2;
	demo_data_ptr = demos[demo_index / 4u];
	stage_number = mem_read8(demo_data_ptr);
	gameplay_started = 1u;
	players_playing = mem_read8(demo_data_ptr + 1u);
	players_entering = mem_read8(demo_data_ptr + 1u);
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(0))->lives = mem_read8(demo_data_ptr + 2u);
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(1))->lives = mem_read8(demo_data_ptr + 3u);
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(2))->lives = mem_read8(demo_data_ptr + 4u);
	PLAYER_RECORD(PLAYER_RECORD_ADDRESS(3))->lives = mem_read8(demo_data_ptr + 5u);
	PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(0))->character = mem_read8(demo_data_ptr + 6u);
	PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(1))->character = mem_read8(demo_data_ptr + 7u);
	PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(2))->character = mem_read8(demo_data_ptr + 8u);
	PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(3))->character = mem_read8(demo_data_ptr + 9u);
	players_spawning = 0u;
	demo_index = (uint16_t)(demo_index << 2);
	p1_demo_stream = demo_inputs[demo_index / 4u];
	p2_demo_stream = demo_input_stream_pointers[demo_index / 4u];
	p3_demo_stream = TABLE32(demo_input_stream_pointers, 0x4u + demo_index);
	p4_demo_stream = TABLE32(demo_input_stream_pointers, 0x8u + demo_index);
	p1_demo_hold = 1u;
	p2_demo_hold = 1u;
	p3_demo_hold = 1u;
	p4_demo_hold = 1u;
	vblank_count = 0u;
	random_state = 0u;
	game_scene++;
	scene_step = 0u;
}

/* Dispatches the stage initialization state and then processes player joins. */
void dispatch_stage_init_state(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	switch (scene_step)
	{
	case 0:
		begin_stage_initialization();
		break;
	case 1:
		reset_scroll_and_clear_state();
		break;
	}
	process_player_joins(&ignored, &ignored_2, &ignored_3, &ignored_4);
}

/* On the first frame, clears the display, fills work RAM, advances the wave buffer, and disables
   interrupts to start the stage. */
void begin_stage_initialization(void)
{
	uint16_t value = 0;

	if (jobs_pending == 0u)
	{
		clear_all_display_ram();
		clear_stage_progress_state();
		scene_step++;
		jobs_pending++;
		value = 7u;
		enqueue_job_word(value);
		empty_stage_start_hook();
	}
}

/* Resets the scroll layers to their base and zeroes the scroll state variables when the reset flag is
   clear. */
void reset_scroll_and_clear_state(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (jobs_pending == 0u)
	{
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		io_write8(PRIORITY_5C070B, 0x26u);
		board_output &= 0xFu;
		io_write8(IO_1C0301, board_output);
		init_scroll_state(&ignored, &ignored_2);
		game_scene++;
		scene_timer = 0u;
		scene_step = 0u;
		step_timer = 0u;
		scene_substep = 0u;
		substep_timer = 0u;
		scene_subsubstep = 0u;
		subsubstep_timer = 0u;
		scene_minor_step = 0u;
		minor_step_timer = 0u;
		scene_last_step = 0u;
	}
}

/* Sets the four players' characters to 0 to 3, moves to the next scene and processes player joins. */
void reset_player_join_state(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(0))->character = 0u;
	PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(1))->character = 1u;
	PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(2))->character = 2u;
	PLAYER_CHARACTER(PLAYER_CHARACTER_ADDRESS(3))->character = 3u;
	game_scene++;
	process_player_joins(&ignored, &ignored_2, &ignored_3, &ignored_4);
}

/* Runs scene 2 of the game by scene_step: 0 plays a sound command and resets the substep, 1 sets up the
   stage's screen (display, layers, palette banks, sprite table and a wait), 2 resets the round state;
   player joins are processed after each step. */
void dispatch_bonus_phase(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	switch (scene_step)
	{
	case 0:
		trigger_score_beep();
		break;
	case 1:
		dispatch_stage_display_state();
		break;
	case 2:
		reset_round_state();
		break;
	}
	process_player_joins(&ignored, &ignored_2, &ignored_3, &ignored_4);
}

/* Increments the score beep counter, clears the beep phase, and plays the score beep sound. */
void trigger_score_beep(void)
{
	uint8_t sound_byte = 0;

	scene_step++;
	scene_substep = 0u;
	sound_byte = 0x8Eu;
	queue_or_play_sound(sound_byte, 0u);
}

/* Stops the main loop and dispatches the stage display state through its steps. */
void dispatch_stage_display_state(void)
{
	empty_stage_display_hook();
	switch (scene_substep)
	{
	case 0:
		advance_stage_step();
		return;
	case 1:
		reset_scroll_and_increment_timer();
		return;
	case 2:
		advance_palette_and_scroll();
		return;
	case 3:
		decode_current_palette_block();
		return;
	case 4:
		tick_score_beep_timer();
		return;
	}
}

/* Queues job word 7 (counted in jobs_pending), clears all display RAM and moves to the next
   scene_substep. */
void advance_stage_step(void)
{
	uint16_t value = 0;

	jobs_pending++;
	value = 7u;
	enqueue_job_word(value);
	clear_all_display_ram();
	scene_substep++;
}

/* When the job queue is idle, sets the layer priority values, clears the dimming bits of board_output,
   resets the scroll state and palette bank counter and moves to the next scene_substep. */
void reset_scroll_and_increment_timer(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (jobs_pending == 0u)
	{
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		io_write8(PRIORITY_5C070B, 0x26u);
		board_output &= 0xFu;
		io_write8(IO_1C0301, board_output);
		init_scroll_state(&ignored, &ignored_2);
		palette_load_step = 0u;
		scene_substep++;
	}
}

/* Copies one palette bank per frame while banks remain, then queues the scroll data of the stage (stage
   number capped at 4), fills the sprite RAM with its pattern, loads the stage's sprite table and moves
   to the next scene_substep. */
void advance_palette_and_scroll(void)
{
	uint32_t more_palette_banks = 0;
	uint16_t clamped_stage_index = 0;

	more_palette_banks = load_next_palette_bank();
	if (more_palette_banks)
		return;
	clamped_stage_index = stage_number;
	if (clamped_stage_index >= 5u)
		clamped_stage_index = 4u;
	queue_init_scroll_layer_job(clamped_stage_index);
	set_ascending_sprite_priorities();
	load_current_sprite_table();
	scene_substep++;
}

/* Looks up the sprite table of the current stage in a per-stage list and, unless the entry is negative,
   loads it into the sprite RAM buffer. */
void load_current_sprite_table(void)
{
	uint16_t sprite_list_index = 0, sprite_list_offset = 0;
	uint32_t source_table = 0;
	uint8_t table_entry = 0;

	sprite_list_index = stage_number;
	table_entry = area_bytes_004cf4[sprite_list_index];
	sprite_list_offset = table_entry;
	if ((int8_t)table_entry < 0)
		return;
	source_table = sprite_list_table_004cfc[sprite_list_offset & 0x3FFFu];
	load_sprite_table_to_buffer(source_table);
}

/* Waits until screen_building is clear, then moves to the next scene_substep, starts a 272-frame
   countdown in substep_timer and scene_subsubstep and decodes the stage's palette entry list. */
void decode_current_palette_block(void)
{
	uint32_t entry_list = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if (screen_building != 0u)
		return;
	scene_substep++;
	substep_timer = 1u;
	scene_subsubstep = 0x10u;
	entry_list = palette_table_00d8e2[stage_number];
	start_palette_fade(entry_list, &ignored, &ignored_2, &ignored_3, &ignored_4);
}

/* Decrements the score beep countdown each frame, plays the beep when it reaches zero, and checks for
   player input to cancel it early. */
void tick_score_beep_timer(void)
{
	uint32_t ignored_4 = 0;
	uint8_t idle_input_flags = 0, sound_byte = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, input_flags = 0, player3_flags = 0;
	uint16_t beep_countdown = 0;
	uint32_t substep_timer_halfword = 0, substep_timer_halfword_2 = 0;

	if ((((uint32_t)substep_timer << 8u) | scene_subsubstep) <= 0x100u)
		step_palette_fade(&ignored, &ignored_2, &ignored_3, &ignored_4);
	if ((((uint32_t)substep_timer << 8u) | scene_subsubstep) <= 0xD0u && game_on != 0u)
	{
		update_player23_input_flags(&input_flags, &player3_flags);
		idle_input_flags = probe_tile_kind_0_15 & 0xFFu;
		if ((probe_y_0_15 & 0xFFu) == 0u && (uint8_t)input_flags == 0u && (uint8_t)player3_flags == 0u && idle_input_flags == 0u)
		{
			beep_countdown = (((uint32_t)substep_timer << 8u) | scene_subsubstep);
			substep_timer_halfword = beep_countdown - 1u;
			substep_timer = (uint8_t)(substep_timer_halfword >> 8u);
			scene_subsubstep = (uint8_t)substep_timer_halfword;
			if (beep_countdown == 1u)
			{
				sound_byte = 0xFDu;
				queue_or_play_sound(sound_byte, 0u);
				scene_step++;
				scene_substep = 0u;
				substep_timer = 0u;
				scene_subsubstep = 0u;
			}
			return;
		}
		sound_byte = 0xFDu;
		queue_or_play_sound(sound_byte, 0u);
		scene_step++;
		scene_substep = 0u;
		substep_timer = 0u;
		scene_subsubstep = 0u;
		return;
	}
	beep_countdown = (((uint32_t)substep_timer << 8u) | scene_subsubstep);
	substep_timer_halfword_2 = beep_countdown - 1u;
	substep_timer = (uint8_t)(substep_timer_halfword_2 >> 8u);
	scene_subsubstep = (uint8_t)substep_timer_halfword_2;
	if (beep_countdown == 1u)
	{
		sound_byte = 0xFDu;
		queue_or_play_sound(sound_byte, 0u);
		scene_step++;
		scene_substep = 0u;
		substep_timer = 0u;
		scene_subsubstep = 0u;
	}
}

/* Moves to the next scene with its step and substep cleared and zeroes round_flags, stage_music and the
   enemy counts of the eight enemy groups. */
void reset_round_state(void)
{
	game_scene++;
	scene_step = 0u;
	scene_substep = 0u;
	round_flags = 0u;
	stage_music = 0u;
	enemy_group_counts(0) = 0u;
	group1_enemy_count = 0u;
	group2_enemy_count = 0u;
	group3_enemy_count = 0u;
	group4_enemy_count = 0u;
	group5_enemy_count = 0u;
	group6_enemy_count = 0u;
	group7_enemy_count = 0u;
}

/* Runs scene 3 of the game: propagates the pending flag, then by scene_step clears the stage's boss and
   control state, loads the palette bank by bank and runs the start-up steps (init_bonus_stage,
   advance_camera_after_event, start_waveform_sequence); player joins are processed every frame. */
void process_wave_init_sequence(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	propagate_pending_flag();
	switch (scene_step)
	{
	case 0:
		init_stage_frame_data();
		break;
	case 1:
		init_stage_palette();
		break;
	case 2:
		advance_palette_bank_step();
		break;
	case 3:
		init_bonus_stage();
		break;
	case 4:
		advance_camera_after_event();
		break;
	case 5:
		start_waveform_sequence();
		break;
	}
	process_player_joins(&ignored, &ignored_2, &ignored_3, &ignored_4);
}

/* When the job queue is idle, queues job word 7, clears all display RAM, the boss flags, the halted
   timed spawns and the four players' game controls, then moves to the next scene_step and plays sound
   command 0. */
void init_stage_frame_data(void)
{
	uint8_t sound_byte = 0;
	uint16_t value = 0;

	if (jobs_pending == 0u)
	{
		jobs_pending++;
		value = 7u;
		enqueue_job_word(value);
		clear_all_display_ram();
		boss_defeated = 0u;
		boss_active = 0u;
		timed_spawns_halted = 0u;
		boss_death_cleanup = 0u;
		p1_game_controls = 0u;
		p1_game_controls_last = 0u;
		p2_game_controls = 0u;
		p2_game_controls_last = 0u;
		p3_game_controls = 0u;
		p3_game_controls_last = 0u;
		p4_game_controls = 0u;
		p4_game_controls_last = 0u;
		scene_step++;
		sound_byte = 0u;
		queue_or_play_sound(sound_byte, 0u);
	}
}

/* On the first frame, loads the stage's palette from its record and resets the palette bank counter. */
void init_stage_palette(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, record = 0;

	if (jobs_pending == 0u)
	{
		scene_step++;
		record = palette_record_00d1bc_ADDRESS;
		copy_palette_from_record(record, &ignored, &ignored_2, &ignored_3);
		palette_load_step = 0u;
	}
}

/* Copies one palette bank per frame from the alternate table; when none are left it moves to the next
   scene_step and sets the scroll direction. */
void advance_palette_bank_step(void)
{
	uint32_t palette_steps_left = 0;

	palette_steps_left = load_next_palette_bank_alt();
	if (palette_steps_left == 0u)
	{
		scene_step++;
		apply_screen_flip();
	}
}

/* Dispatches a scenery object step by type, spawning part records, loading the layer background, or
   counting down the object's timer. */
void scenery_step_handler(uint16_t step, uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_result, uint32_t *p_table_index, uint32_t *p_tile_offset, uint32_t *p_source_data)
{
	switch (step)
	{
	case 0:
		*p_result = spawn_scenery_part_object(object);
		break;
	case 4:
		load_layer_background(object, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset, p_source_data);
		break;
	case 8:
		clear_enemy_slot_on_expiry(object);
		break;
	}
}

/* Dispatches a stage object step by type, spawning part records, loading stage map blocks, or counting
   down the object's timer. */
void stage_step_handler(uint16_t step, uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_result, uint32_t *p_table_index, uint32_t *p_tile_offset, uint32_t *p_source_data)
{
	switch (step)
	{
	case 0:
		*p_result = spawn_scenery_part_object(object);
		break;
	case 4:
		load_stage_map_blocks(object, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset, p_source_data);
		break;
	case 8:
		clear_enemy_slot_on_expiry(object);
		break;
	}
}

/* Starts a scenery part: sets its animation set and draw order, loads its data from the part records
   table, gives it a speed of 128 in X and -192 in Y and a 32-frame action timer, and moves it to the
   next state; returns the loader's result. */
uint32_t spawn_scenery_part_object(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, spawned_object_index = 0;

	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	OBJECT(object)->animation = 0x2Du;
	OBJECT(object)->draw_order = 2u;
	OBJECT(object + 0x80u)->draw_order = 2u;
	data_pointer = part_records_0256be_ADDRESS;
	load_object_data_from_table(object, &spawned_object_index, &ignored, &data_pointer);
	OBJECT(object)->x_speed = 0x80;
	OBJECT(object)->y_speed = -0xC0;
	OBJECT(object)->action_time_byte = 0x20u;
	OBJECT(object)->state++;
	return spawned_object_index;
}

/* Counts down the object's action timer and when it expires loads four map blocks at offsets from the
   object's X to build the layer background, clears bit 7 of the flags of the following object, moves to
   the next state and restarts the timer at 32. */
void load_layer_background(uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_offset, uint32_t *p_source_data_pointer)
{
	uint8_t tile_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, source_pointer = 0, tile_index = 0, tile_offset_3 = 0;
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(object)->action_time_byte;
	OBJECT(object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte != 1u)
		return;
	source_pointer = type_minus_91_left_block_ADDRESS;
	tile_offset = 0xA0u;
	tile_index = (uint16_t)(0xFFD0u + OBJECT(object)->x);
	load_map_block_tiles_and_attributes(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = layer_background_map_block_ADDRESS;
	tile_offset = 0x80u;
	tile_index = (uint16_t)(0xFFF0u + OBJECT(object)->x);
	load_map_block_tiles_and_attributes(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = type_minus_91_right_block_ADDRESS;
	tile_offset = 0x60u;
	tile_index = (uint16_t)(0x50u + OBJECT(object)->x);
	load_map_block_tiles_and_attributes(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = type_minus_91_vertical_strip_block_ADDRESS;
	tile_offset_3 = 0x20u;
	*p_tile_offset = (uint16_t)(0xFFD0u + OBJECT(object)->x);
	load_map_block_attributes_only(source_pointer, &ignored_6, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset, &tile_offset_3, p_source_data_pointer);
	OBJECT(object + 0x80u)->flags &= 0x7Fu;
	OBJECT(object)->state++;
	OBJECT(object)->action_time_byte = 0x20u;
}

/* When the countdown reaches one, loads five map blocks from their tables at offsets from the scroll
   position, clears a flag, steps the object, and resets the countdown. */
void load_stage_map_blocks(uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_offset, uint32_t *p_source_data_pointer)
{
	uint8_t tile_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, source_pointer = 0, tile_index = 0, tile_offset_3 = 0;
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(object)->action_time_byte;
	OBJECT(object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte != 1u)
		return;
	source_pointer = type_minus_92_left_block_ADDRESS;
	tile_offset = 0xA0u;
	tile_index = (uint16_t)(0xFFD0u + OBJECT(object)->x);
	load_map_block_tiles_and_attributes(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = stage_map_block_data_ADDRESS;
	tile_offset = 0x80u;
	tile_index = (uint16_t)(0xFFF0u + OBJECT(object)->x);
	load_map_block_tiles_and_attributes(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = type_minus_92_middle_block_ADDRESS;
	tile_offset = 0x80u;
	tile_index = (uint16_t)(0x10u + OBJECT(object)->x);
	load_map_block_tiles_and_attributes(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = type_minus_92_right_block_ADDRESS;
	tile_offset = 0x80u;
	tile_index = (uint16_t)(0x50u + OBJECT(object)->x);
	load_map_block_tiles_and_attributes(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = type_minus_92_vertical_strip_block_ADDRESS;
	tile_offset_3 = 0x20u;
	*p_tile_offset = (uint16_t)(0xFFD0u + OBJECT(object)->x);
	load_map_block_attributes_only(source_pointer, &ignored_6, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset, &tile_offset_3, p_source_data_pointer);
	OBJECT(object + 0x80u)->flags &= 0x7Fu;
	OBJECT(object)->state++;
	OBJECT(object)->action_time_byte = 0x20u;
}

/* Decrements the object's timer byte at offset 0x74 and clears its enemy slot table when the timer
   reaches zero. */
void clear_enemy_slot_on_expiry(uint32_t object)
{
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(object)->action_time_byte;
	OBJECT(object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
		clear_enemy_slot_table(object);
}

/* Dispatches a part scenery object step, loading part records or clearing hidden enemies, then checks
   the object against the group bounds. */
uint32_t part_scenery_step_handler(uint32_t result, uint16_t step, uint32_t object)
{
	uint32_t bounds = 0;

	switch (step)
	{
	case 0:
		result = load_part_records(object);
		break;
	case 4:
		clear_enemy_position_if_hidden(object);
		break;
	}
	bounds = spawn_group_bounds_box_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Dispatches a type-minus-97 scenery object step, loading its parts or clearing hidden enemies, then
   checks the object against the group bounds. */
uint32_t type_minus_97_step_handler(uint32_t result, uint16_t step, uint32_t object)
{
	uint32_t bounds = 0;

	switch (step)
	{
	case 0:
		result = spawn_type_minus_97_parts(object);
		break;
	case 4:
		clear_enemy_position_if_hidden(object);
		break;
	}
	bounds = spawn_group_bounds_box_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Loads the object's data from its part records table and starts the screen flash and shake, returning
   what the loader returned. */
uint32_t load_part_records(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, loaded_data_size = 0;

	data_pointer = part_records_0258d2_ADDRESS;
	load_object_data_from_table(object, &loaded_data_size, &ignored, &data_pointer);
	start_screen_flash_and_shake(object);
	return loaded_data_size;
}

/* Loads the object's data from the type-minus-97 parts table, ORs carried_part_flags into its
   combat_detail and starts the screen flash and shake, returning what the loader returned. */
uint32_t spawn_type_minus_97_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, object_id = 0;

	data_pointer = type_minus_97_parts_ADDRESS;
	load_object_data_from_table(object, &object_id, &ignored, &data_pointer);
	OBJECT(object)->combat_detail |= carried_part_flags;
	start_screen_flash_and_shake(object);
	return object_id;
}

/* Switches the object to its second animation set with a high draw order, starts a 32-frame screen
   flash, moves it to the next state, plays sound command 3 and starts a 48-frame screen shake when
   shake_timer is not negative. */
void start_screen_flash_and_shake(uint32_t entity)
{
	uint8_t sound_byte = 0;

	OBJECT(entity)->animations = types_11_40_minus_97_first_animation_ADDRESS;
	OBJECT(entity)->draw_order = 0x40u;
	OBJECT(entity + 0x80u)->draw_order = 0x40u;
	screen_flash_timer = 0x20u;
	OBJECT(entity)->state++;
	sound_byte = 3u;
	queue_or_play_sound(sound_byte, 0u);
	if ((int8_t)shake_timer >= 0)
	{
		shake_timer = 0x30u;
		shake_phase = 1u;
	}
}

/* When bit 2 of the enemy's animation_flags is set, clears its sprite control, flags, contact mask, rest
   height, draw order, frame extra and status, which takes it out of play. */
void clear_enemy_position_if_hidden(uint32_t enemy)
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

/* Dispatches the scenery object's state to spawn_scenery_state_one or to an empty handler, returning the
   result. */
uint32_t scenery_state_handler_one(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_25_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_scenery_state_one_ADDRESS:
		return spawn_scenery_state_one(object);
	case placeholder_empty_a_ADDRESS:
		placeholder_empty_a();
		return return_value;
	case placeholder_empty_b_ADDRESS:
		placeholder_empty_b();
		return return_value;
	case placeholder_empty_c_ADDRESS:
		placeholder_empty_c();
		return return_value;
	}
	unreachable();
}

/* Looks up the state handler for the scenery object and spawns the type-minus-26 variant, then checks
   whether it has left the screen bounds. */
uint32_t handle_scenery_spawn_state(uint32_t result, uint16_t state, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_54_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_type_minus_26_part2_ADDRESS:
		result = spawn_type_minus_26_part2(object);
		break;
	case placeholder_empty_a_ADDRESS:
		placeholder_empty_a();
		break;
	case placeholder_empty_b_ADDRESS:
		placeholder_empty_b();
		break;
	case placeholder_empty_c_ADDRESS:
		placeholder_empty_c();
		break;
	}
	bounds = scenery_part_bounds_box_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Dispatches the scenery object's state to spawn_scenery_state_three or to an empty handler, returning
   the result. */
uint32_t scenery_state_handler_three(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_95_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_scenery_state_three_ADDRESS:
		return spawn_scenery_state_three(object);
	case placeholder_empty_a_ADDRESS:
		placeholder_empty_a();
		return return_value;
	case placeholder_empty_b_ADDRESS:
		placeholder_empty_b();
		return return_value;
	case placeholder_empty_c_ADDRESS:
		placeholder_empty_c();
		return return_value;
	}
	unreachable();
}

/* Dispatches the scenery object to its state handler, spawning the type-minus-26 variant for the first
   state and returning the result. */
uint32_t dispatch_scenery_state(uint32_t result, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_26_states, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_animated_type_minus_26_ADDRESS:
		return spawn_animated_type_minus_26(object);
	case placeholder_empty_a_ADDRESS:
		placeholder_empty_a();
		return result;
	case placeholder_empty_b_ADDRESS:
		placeholder_empty_b();
		return result;
	case placeholder_empty_c_ADDRESS:
		placeholder_empty_c();
		return result;
	}
	unreachable();
}

/* Sets the second byte of the object's link to 1 and spawns it through spawn_static_type_minus_26. */
uint32_t spawn_scenery_state_one(uint32_t object)
{
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFF00FFu) | 0x100u;
	return spawn_static_type_minus_26(object);
}

/* Sets the object's link to variant 2 with target 0x4D, its animation to 1 and its animation set, loads
   its parts from the second type-minus-26 parts table, moves it to the next state and gives the
   following object a 900-frame action time. */
uint32_t spawn_type_minus_26_part2(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, part_data_offset = 0;

	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFF00FFu) | 0x200u;
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFF00u) | 0x4Du;
	OBJECT(object)->animation = 1u;
	OBJECT(object)->animations = common_type_minus_26_first_animation_ADDRESS;
	data_pointer = type_minus_26_parts_2_ADDRESS;
	load_object_data_from_table(object, &part_data_offset, &ignored, &data_pointer);
	OBJECT(object)->state++;
	OBJECT(object + 0x80u)->action_time = 0x384u;
	return part_data_offset;
}

/* Sets the second byte of the object's link to 3 and spawns it through spawn_static_type_minus_26. */
uint32_t spawn_scenery_state_three(uint32_t object)
{
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFF00FFu) | 0x300u;
	return spawn_static_type_minus_26(object);
}

/* Sets the low byte of the object's link to 0x4D, its animation to 1 and its animation set, loads its
   parts from the type-minus-26 parts table, moves it to the next state and gives the following object a
   900-frame action time. */
uint32_t spawn_static_type_minus_26(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, spawned_object_index = 0;

	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFF00u) | 0x4Du;
	OBJECT(object)->animation = 1u;
	OBJECT(object)->animations = common_type_minus_26_first_animation_ADDRESS;
	data_pointer = type_minus_26_parts_ADDRESS;
	load_object_data_from_table(object, &spawned_object_index, &ignored, &data_pointer);
	OBJECT(object)->state++;
	OBJECT(object + 0x80u)->action_time = 0x384u;
	return spawned_object_index;
}

/* Sets the low byte of the object's link to 0x4C, its animation to 2 and its animation set, loads its
   parts from the type-minus-26 parts table, moves it to the next state and gives the following object a
   900-frame action time. */
uint32_t spawn_animated_type_minus_26(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, spawned_object_index = 0;

	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFF00u) | 0x4Cu;
	OBJECT(object)->animation = 2u;
	OBJECT(object)->animations = common_type_minus_26_first_animation_ADDRESS;
	data_pointer = type_minus_26_parts_ADDRESS;
	load_object_data_from_table(object, &spawned_object_index, &ignored, &data_pointer);
	OBJECT(object)->state++;
	OBJECT(object + 0x80u)->action_time = 0x384u;
	return spawned_object_index;
}

/* Empty function that does nothing. */
void placeholder_empty_a(void)
{
}

/* Empty function that does nothing. */
void placeholder_empty_b(void)
{
}

/* Empty function that does nothing. */
void placeholder_empty_c(void)
{
}

/* Copies the low byte of the source object's link field into the destination object's colour_override. */
void frame_command_copy_link_byte_to_colour_override(uint32_t source_object, uint32_t destination_object)
{
	OBJECT(destination_object)->colour_override = (uint8_t)OBJECT(source_object)->link;
}

/* Plays sound 20 through queue_or_play_sound with the stream pointer, then clears the object's
   colour_override through script_clear_colour_override. */
void frame_command_play_sound_and_clear_colour_override(uint32_t object, uint32_t *p_data, uint32_t *p_sound_number)
{
	uint8_t sound_byte = 0;

	sound_byte = 0x14u;
	*p_data = *p_sound_number;
	queue_or_play_sound(sound_byte, *p_sound_number);
	*p_sound_number = *p_data;
	frame_command_clear_colour_override(object);
}

/* Clears the destination object's colour_override to zero. */
void frame_command_clear_colour_override(uint32_t destination_object)
{
	OBJECT(destination_object)->colour_override = 0u;
}

/* Dispatches a scenery variant's state to the matching handler, such as spawning, checking train-car
   ground, or incrementing its timer. */
void run_scenery_b28_state_handler(uint32_t tile_number, uint16_t state_index, uint32_t object, uint32_t *p_result, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	switch (state_index)
	{
	case 0:
		*p_result = spawn_scenery_variant_b28(object);
		break;
	case 4:
		check_train_car_ground(tile_number, object, p_result, p_tile_line, p_y_distance, p_target_slot);
		break;
	case 8:
		advance_b28_timer(object);
		break;
	case 12:
		clear_object_group_state();
		break;
	}
}

/* Dispatches a scenery variant's state to the matching handler, such as spawning, checking train-car
   ground, or incrementing its timer. */
void run_scenery_94_state_handler(uint32_t tile_number, uint16_t state_index, uint32_t object, uint32_t *p_result, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	switch (state_index)
	{
	case 0:
		*p_result = spawn_scenery_variant_94(object);
		break;
	case 4:
		check_train_car_ground(tile_number, object, p_result, p_tile_line, p_y_distance, p_target_slot);
		break;
	case 8:
		advance_b28_timer(object);
		break;
	case 12:
		clear_object_group_state();
		break;
	}
}

/* Dispatches a type-minus-94 object's state to the matching handler, such as spawning, checking
   train-car ground, or incrementing its timer. */
void run_type_minus_94_state_handler(uint32_t tile_number, uint16_t state_index, uint32_t object, uint32_t *p_result, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	switch (state_index)
	{
	case 0:
		*p_result = spawn_type_minus_94(object);
		break;
	case 4:
		check_train_car_ground(tile_number, object, p_result, p_tile_line, p_y_distance, p_target_slot);
		break;
	case 8:
		advance_b28_timer(object);
		break;
	case 12:
		clear_object_group_state();
		break;
	}
}

/* Spawns a type-minus-26 scenery variant using the part records table. */
uint32_t spawn_scenery_variant_b28(uint32_t object)
{
	uint32_t parts_table = 0;

	parts_table = part_records_025b28_ADDRESS;
	return spawn_type_minus_26_variant(object, parts_table);
}

/* Spawns a type-minus-26 scenery variant using the parts table for type minus 94. */
uint32_t spawn_scenery_variant_94(uint32_t object)
{
	uint32_t parts_table = 0;

	parts_table = type_minus_94_parts_ADDRESS;
	return spawn_type_minus_26_variant(object, parts_table);
}

/* Loads the object's data from the given parts table and launches it: sets its animation set and draw
   order, a speed of (-128, 768), an acceleration of (0, -64) and moves it to the next state. */
uint32_t spawn_type_minus_26_variant(uint32_t object, uint32_t parts_table)
{
	uint32_t ignored = 0, object_id = 0;

	load_object_data_from_table(object, &object_id, &ignored, &parts_table);
	OBJECT(object)->animations = common_type_minus_26_first_animation_ADDRESS;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->x_speed = -0x80;
	OBJECT(object)->y_speed = 0x300;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	OBJECT(object)->state++;
	return object_id;
}

/* Loads the object's data from the type-minus-94 parts table and launches it: sets its animation set and
   draw order, a speed of (-256, 896), an acceleration of (0, -64) and moves it to the next state. */
uint32_t spawn_type_minus_94(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, part_index = 0;

	data_pointer = type_minus_94_parts_ADDRESS;
	load_object_data_from_table(object, &part_index, &ignored, &data_pointer);
	OBJECT(object)->animations = common_type_minus_26_first_animation_ADDRESS;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->x_speed = -0x100;
	OBJECT(object)->y_speed = 0x380;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	OBJECT(object)->state++;
	return part_index;
}

/* Clears bit 2 of the object's animation_flags when its vertical speed is 0, clamps its Y and checks the
   ground below; when it touches a tile of the right kind (bit 0x800 of the tile kind clear, or set when
   contact_mask bit 0x20 is set) it snaps to the ground, stops its speed and acceleration, clears bit 7
   of the flags of it and the following object, moves to the next state and plays sound command 0x15. */
void check_train_car_ground(uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t ground_found = 0, ignored = 0;
	uint8_t sound_byte = 0;
	uint32_t y_position = 0;
	uint16_t tile_kind_0 = 0, contact_tile_kind_0 = 0;

	if ((uint16_t)OBJECT(object)->y_speed == 0u)
		OBJECT(object)->animation_flags &= ~4u;
	limit_object_fall_speed(object);
	*p_x_position = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	y_position = 0xFFF7u;
	check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, p_x_position, &y_position, p_target_slot, &ground_found, &ignored);
	probe_tile_kind_0_15 = *p_tile_line;
	if (ground_found)
	{
		if ((OBJECT(object)->contact_mask & 0x20u) == 0u)
		{
			tile_kind_0 = probe_tile_kind_0_15 & 0x800u;
			probe_tile_kind_0_15 = tile_kind_0;
			if (tile_kind_0 == 0u)
			{
				*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(object)->y += *p_y_distance;
				OBJECT(object)->x_acceleration = 0;
				OBJECT(object)->x_speed = 0;
				OBJECT(object)->y_acceleration = 0;
				OBJECT(object)->y_speed = 0;
				OBJECT(object)->animation_flags &= ~4u;
				OBJECT(object)->flags &= 0x7Fu;
				OBJECT(object + 0x80u)->flags &= 0x7Fu;
				OBJECT(object)->state++;
				sound_byte = 0x15u;
				queue_or_play_sound(sound_byte, 0u);
			}
		}
		else
		{
			contact_tile_kind_0 = probe_tile_kind_0_15 & 0x800u;
			probe_tile_kind_0_15 = contact_tile_kind_0;
			if (contact_tile_kind_0 != 0u)
			{
				*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(object)->y += *p_y_distance;
				OBJECT(object)->x_acceleration = 0;
				OBJECT(object)->x_speed = 0;
				OBJECT(object)->y_acceleration = 0;
				OBJECT(object)->y_speed = 0;
				OBJECT(object)->animation_flags &= ~4u;
				OBJECT(object)->flags &= 0x7Fu;
				OBJECT(object + 0x80u)->flags &= 0x7Fu;
				OBJECT(object)->state++;
				sound_byte = 0x15u;
				queue_or_play_sound(sound_byte, 0u);
			}
		}
	}
}

/* Increments the byte at offset 0x31 of the object when bit 2 of the byte at offset 0x16 is set. */
void advance_b28_timer(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
		OBJECT(object)->state++;
}

/* Empty function; does nothing when called. */
void clear_object_group_state(void)
{
}

/* Dispatches the scenery object's state through the type 1 handler table, setting up the scenery or
   clearing its slot when it scrolls off screen. */
void dispatch_scenery_type_1_state(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(scenery_animation_1_states, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case setup_scenery_type_1_ADDRESS:
		setup_scenery_type_1(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case clear_slot_table_if_offscreen_ADDRESS:
		clear_slot_table_if_offscreen(object);
		break;
	}
}

/* Dispatches the scenery object's state through the type 2 handler table, setting up the scenery or
   clearing its slot when it scrolls off screen. */
void dispatch_scenery_type_2_state(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(scenery_animation_2_states, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case setup_scenery_type_2_ADDRESS:
		setup_scenery_type_2(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case clear_slot_table_if_offscreen_ADDRESS:
		clear_slot_table_if_offscreen(object);
		break;
	}
}

/* Dispatches the object's state to set up scenery type 3 or to clear the slot table when the object is
   offscreen. */
void run_scenery_type_3_states(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(scenery_animation_3_states, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case setup_scenery_type_3_ADDRESS:
		setup_scenery_type_3(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case clear_slot_table_if_offscreen_ADDRESS:
		clear_slot_table_if_offscreen(object);
		break;
	}
}

/* Dispatches the object's state to set up scenery type 4 or to clear the slot table when the object is
   offscreen. */
void run_scenery_type_4_states(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(scenery_animation_4_states, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case setup_scenery_type_4_ADDRESS:
		setup_scenery_type_4(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case clear_slot_table_if_offscreen_ADDRESS:
		clear_slot_table_if_offscreen(object);
		break;
	}
}

/* Dispatches the object's state to set up scenery type 5 or to clear the slot table when the object is
   offscreen. */
void run_scenery_type_5_states(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(scenery_animation_5_states, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case setup_scenery_type_5_ADDRESS:
		setup_scenery_type_5(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case clear_slot_table_if_offscreen_ADDRESS:
		clear_slot_table_if_offscreen(object);
		break;
	}
}

/* Dispatches the object's state to set up scenery type 6 or to clear the slot table when the object is
   offscreen. */
void run_scenery_type_6_states(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(scenery_animation_6_states, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case setup_scenery_type_6_ADDRESS:
		setup_scenery_type_6(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case clear_slot_table_if_offscreen_ADDRESS:
		clear_slot_table_if_offscreen(object);
		break;
	}
}

/* Dispatches the object's state to set up a generic scenery object or to clear the slot table when it is
   offscreen. */
void run_generic_object_states(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(scenery_animation_7_states, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case setup_generic_object_ADDRESS:
		setup_generic_object(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case clear_slot_table_if_offscreen_ADDRESS:
		clear_slot_table_if_offscreen(object);
		break;
	}
}

/* Sets up a scenery object of type 1, loads its part data from the table, and updates its collision
   state. */
void setup_scenery_type_1(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	OBJECT(object)->animation = 1u;
	OBJECT(object)->scale = 0x20u;
	OBJECT(object)->state++;
	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Sets up a scenery object of type 2, loads its part data from the table, and updates its collision
   state. */
void setup_scenery_type_2(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	OBJECT(object)->animation = 2u;
	OBJECT(object)->scale = 0x1Cu;
	OBJECT(object)->state++;
	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Sets up a scenery object of type 3, loads its part data from the table, and updates its collision
   state. */
void setup_scenery_type_3(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	OBJECT(object)->animation = 3u;
	OBJECT(object)->scale = 0x18u;
	OBJECT(object)->state++;
	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Sets up a scenery object of type 4, loads its part data from the table, and updates its collision
   state. */
void setup_scenery_type_4(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	OBJECT(object)->animation = 4u;
	OBJECT(object)->scale = 0x14u;
	OBJECT(object)->state++;
	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Sets up a scenery object of type 5, loads its part data from the table, and updates its collision
   state. */
void setup_scenery_type_5(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	OBJECT(object)->animation = 5u;
	OBJECT(object)->scale = 0x10u;
	OBJECT(object)->state++;
	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Sets up a scenery object of type 6, loads its part data from the table, and updates its collision
   state. */
void setup_scenery_type_6(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	OBJECT(object)->animation = 6u;
	OBJECT(object)->scale = 0x24u;
	OBJECT(object)->state++;
	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Loads object data from a scenery table, sets the object's state and animation counter, and updates its
   map collision. */
void setup_generic_object(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_pointer = 0, ignored = 0;

	OBJECT(object)->animation = 7u;
	OBJECT(object)->scale = 0x28u;
	OBJECT(object)->state++;
	OBJECT(object)->animations = common_type_minus_3_first_animation_ADDRESS;
	data_pointer = part_records_025cfe_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	update_scenery_collision_state(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Clears the Y position and X offset, runs the map-collision animation update for the object, then sets
   its draw_order to 16 when contact_mask bit 0x20 is set and to 64 otherwise. */
void update_scenery_collision_state(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint8_t draw_order = 0;
	uint32_t sprite_flags = 0;

	*p_y_position = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	sprite_flags = 0xFFDCu;
	update_map_collision_animations(tile_number, object, p_collision_tile, p_y_distance, p_y_position, &sprite_flags, p_target_slot);
	draw_order = 0x10u;
	if ((OBJECT(object)->contact_mask & 0x20u) == 0u)
		draw_order = 0x40u;
	OBJECT(object)->draw_order = draw_order;
}

/* Clears the enemy slot table when the object's scroll offset has moved it past the left edge of the
   screen. */
void clear_slot_table_if_offscreen(uint32_t object)
{
	if ((int16_t)(OBJECT(object)->x + WIDER_LEFT(0x10)) < 0)
		clear_enemy_slot_table(object);
}

/* Increments the object's timer at offset 0x71 only when its state byte at offset 0x31 equals 3. */
void advance_object_timer(uint32_t object)
{
	if (OBJECT(object)->state == 3u)
		OBJECT(object)->script_position++;
}

/* Starts the object's action timer at 12 when it is 0; otherwise counts it down and, when it runs out,
   advances the object's script_position. */
void count_down_object_repeat_timer(uint32_t object)
{
	uint8_t action_time_byte = 0;

	if (OBJECT(object)->action_time_byte == 0u)
	{
		OBJECT(object)->action_time_byte = 0xCu;
		return;
	}
	action_time_byte = OBJECT(object)->action_time_byte;
	OBJECT(object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
		OBJECT(object)->script_position++;
}

/* Unused: Decreases the object's word value at offset 0x50 by eighty, increments the byte at offset
   0x71, and sets a global flag. */
void step_record_subtract_80_and_continue_script(uint32_t object)
{
	OBJECT(object)->x -= 0x50u;
	OBJECT(object)->script_position++;
	object_script_continue |= 1u;
}

/* Dispatches the scenery object's state to rider init, facing, scroll, or motion handlers, then checks
   group bounds. */
void dispatch_scenery_state_table(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(type_minus_55_states, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case init_rider_object_ADDRESS:
		init_rider_object(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case update_rider_facing_and_land_ADDRESS:
		update_rider_facing_and_land(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case advance_scenery_state_after_delay_ADDRESS:
		advance_scenery_state_after_delay(object);
		break;
	case update_object_scroll_motion_ADDRESS:
		update_object_scroll_motion(object);
		break;
	case update_scenery_scroll_state_ADDRESS:
		update_scenery_scroll_state(object);
		break;
	}
	bounds = scenery_state_bounds_box_ADDRESS;
	check_group_bounds(object, bounds);
}

/* Copies the palette from the stored record and fills the screen tile background with the loaded palette
   colours. */
void load_palette_and_clear_screen(uint32_t *p_fill_mask, uint32_t *p_record_base)
{
	uint8_t clear_flags = 0;
	uint32_t ignored = 0, ignored_2 = 0, record = 0;

	record = palette_record_06d82c_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_2, p_fill_mask);
	clear_flags = 0x81u;
	*p_record_base = fill_screen_tile_background(clear_flags);
	screen_fill_done = 0u;
}

/* Sets two work RAM pointers to the pose table at 0x8000. */
void set_pose_table_pointers(void)
{
	layer_b_speed_x = 0x8000;
	layer_b_speed_y = half_fraction_value_ADDRESS;
}

/* Parses a map block command from the picture script at the first command stream address. */
void parse_picture_block_fc(uint32_t *p_map_block_result, uint32_t *p_record_base, uint32_t *p_command_stream)
{
	*p_command_stream = picture_script_06fcb6_ADDRESS;
	parse_map_block_command(p_map_block_result, p_record_base, p_command_stream);
}

/* Parses a map block command from the picture script at the second command stream address. */
void parse_picture_block_fd(uint32_t *p_map_block_result, uint32_t *p_record_base, uint32_t *p_command_stream)
{
	*p_command_stream = picture_script_06fcc0_ADDRESS;
	parse_map_block_command(p_map_block_result, p_record_base, p_command_stream);
}

/* Clears the palette RAM and then parses a map block command from the picture script at the third
   command stream address. */
void clear_and_parse_picture_block(uint32_t *p_map_block_result, uint32_t *p_record_base, uint32_t *p_command_stream)
{
	clear_palette_ram();
	*p_command_stream = picture_script_06fcd2_ADDRESS;
	parse_map_block_command(p_map_block_result, p_record_base, p_command_stream);
}

/* Sets the sprite RAM base and object count, then loads the stage objects from the first batch table. */
void load_first_object_batch(uint32_t *p_speed_result, uint32_t *p_data_pointer)
{
	uint32_t object_table = 0;

	object_table = object_list_070bf0_ADDRESS;
	load_stage_object_batch_setup(object_table, p_speed_result, p_data_pointer);
}

/* Sets the sprite RAM base and object count, then loads the stage objects from the second batch table. */
void load_second_object_batch(uint32_t *p_speed_result, uint32_t *p_data_pointer)
{
	uint32_t object_table = 0;

	object_table = object_list_070c12_ADDRESS;
	load_stage_object_batch_setup(object_table, p_speed_result, p_data_pointer);
}

/* Clears the palette RAM, sets the script pointer to the picture script, and parses the first map block
   command from the stream. */
void load_picture_script_with_palette_clear(uint32_t *p_command_stream, uint32_t *p_record_base, uint32_t *p_script_pointer)
{
	clear_palette_ram();
	*p_script_pointer = picture_script_06fd00_ADDRESS;
	parse_map_block_command(p_command_stream, p_record_base, p_script_pointer);
}

/* Clears the palette, sets the scene flags, parses the map block command from the picture script, then
   loads the stage objects from the third batch table. */
void load_third_object_batch(uint32_t *p_map_block_result, uint32_t *p_speed_result, uint32_t *p_data_pointer)
{
	uint32_t command_stream = 0, ignored = 0, object_table = 0;

	clear_palette_ram();
	subsubstep_timer = 4u;
	scene_minor_step = 0u;
	command_stream = picture_script_06fd1c_ADDRESS;
	parse_map_block_command(p_map_block_result, &ignored, &command_stream);
	object_table = object_list_070c4e_ADDRESS;
	load_stage_object_batch_setup(object_table, p_speed_result, p_data_pointer);
}

/* Clears the palette, sets the scene flags, parses the map block command from the picture script, then
   loads the stage objects from the fourth batch table. */
void load_fourth_object_batch(uint32_t *p_map_block_result, uint32_t *p_speed_result, uint32_t *p_data_pointer)
{
	uint32_t command_stream = 0, ignored = 0, object_table = 0;

	clear_palette_ram();
	subsubstep_timer = 0x1Eu;
	scene_minor_step = 0u;
	command_stream = picture_script_06fd52_ADDRESS;
	parse_map_block_command(p_map_block_result, &ignored, &command_stream);
	object_table = object_list_070cc0_ADDRESS;
	load_stage_object_batch_setup(object_table, p_speed_result, p_data_pointer);
}

/* Sets the script pointer to the picture script and parses the first map block command from the stream. */
void load_picture_script(uint32_t *p_command_stream, uint32_t *p_record_base, uint32_t *p_script_pointer)
{
	*p_script_pointer = picture_script_06fd88_ADDRESS;
	parse_map_block_command(p_command_stream, p_record_base, p_script_pointer);
}

/* Queues the job word made of the value plus 5120 (the scroll layer display setup job) and sets
   screen_building. */
void queue_init_scroll_layer_job(uint16_t wave_value)
{
	wave_value += 0x1400u;
	enqueue_job_word(wave_value);
	screen_building = 1u;
}

/* Unused: Queues the job word made of the value plus 6144 (the stage display setup job) and sets
   screen_building. */
void write_biased_wave_value_and_flag_screen_building(uint16_t wave_value)
{
	wave_value += 0x1800u;
	enqueue_job_word(wave_value);
	screen_building = 1u;
}

/* Queues the job word made of the value ORed with 5376 (the scene setup job) and sets screen_building. */
void queue_scene_setup_job(uint16_t wave_value)
{
	wave_value |= 0x1500u;
	enqueue_job_word(wave_value);
	screen_building = 1u;
}

/* Unused: Queues the scene setup job word 5395 and sets screen_building and screen_fill_done. */
void write_fixed_wave_value_and_flag_screen_fill_done(void)
{
	uint16_t value = 0;

	value = 0x1513u;
	enqueue_job_word(value);
	screen_building = 1u;
	screen_fill_done = 1u;
}

/* Queues the job word made of the value ORed with 5632 (the screen tile fill job, the value being its
   flags) and sets screen_building so the scenes wait until the screen is built. */
void queue_screen_fill_job(uint16_t sound_number)
{
	sound_number |= 0x1600u;
	enqueue_job_word(sound_number);
	screen_building = 1u;
}

/* Resets the scroll of both layers: clears bit 2 of their scroll flags, zeroes the band scroll and
   parallax variables and writes zero into 32 entries, 0x20 bytes apart, of the tile chip's scroll area. */
void clear_scroll_layer_tiles(uint16_t count)
{
	uint8_t second_tile_data_byte = 0, tile_data_byte = 0;
	uint32_t layer_a_write_address = 0, layer_b_write_address = 0;
	uint16_t rows_remaining = 0;

	io_write8(TILES_603900, 0u);
	layer_a_scroll_flags &= ~4u;
	layer_b_scroll_flags &= ~4u;
	tile_data_byte = 0u;
	second_tile_data_byte = 0u;
	a_band_one_scroll = 0u;
	b_band_one_scroll = 0u;
	a_band_one_delayed = 0u;
	b_band_one_delayed = 0u;
	a_band_one_delayed_more = 0u;
	b_band_one_delayed_more = 0u;
	a_parallax_divisor_one = 0u;
	a_parallax_divisor_two = 0u;
	a_parallax_divisor_one = 0u;
	a_parallax_divisor_two = 0u;
	count = (count & ~0xFFu) | 0x1Fu;
	layer_a_write_address = TILES_603400;
	layer_b_write_address = TILES_603401;
	do
	{
		io_write8(layer_a_write_address, tile_data_byte);
		io_write8(layer_a_write_address + 2u, tile_data_byte);
		io_write8(layer_b_write_address, second_tile_data_byte);
		io_write8(layer_b_write_address + 2u, second_tile_data_byte);
		layer_b_write_address += 0x20u;
		rows_remaining = count - 1u;
		count = rows_remaining;
		layer_a_write_address += 0x20u;
	} while (rows_remaining != 0xFFFFu);
	stage_script_place = layer_a_write_address;
}

/* Writes the bytes 00 and 90 alternately into the first 28 and last 28 bytes of each of 32 consecutive
   128-byte blocks of tile RAM. */
uint32_t init_tile_ram_pattern(void)
{
	uint16_t count = 0;
	uint32_t even_byte_pattern = 0, odd_byte_pattern = 0, tile_ram_ptr = 0;
	uint16_t blocks_remaining = 0;

	tile_ram_ptr = TILE_RAM;
	even_byte_pattern = 0u;
	odd_byte_pattern = 0x90909090u;
	count = 0x1Fu;
	do
	{
		io_write8(tile_ram_ptr, even_byte_pattern >> 24);
		io_write8(tile_ram_ptr + 2u, even_byte_pattern >> 16);
		io_write8(tile_ram_ptr + 4u, even_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 6u, even_byte_pattern);
		io_write8(tile_ram_ptr + 1u, odd_byte_pattern >> 24);
		io_write8(tile_ram_ptr + 3u, odd_byte_pattern >> 16);
		io_write8(tile_ram_ptr + 5u, odd_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 7u, odd_byte_pattern);
		io_write8(tile_ram_ptr + 8u, even_byte_pattern >> 24);
		io_write8(tile_ram_ptr + 0xAu, even_byte_pattern >> 16);
		io_write8(tile_ram_ptr + 0xCu, even_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0xEu, even_byte_pattern);
		io_write8(tile_ram_ptr + 9u, odd_byte_pattern >> 24);
		io_write8(tile_ram_ptr + 0xBu, odd_byte_pattern >> 16);
		io_write8(tile_ram_ptr + 0xDu, odd_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0xFu, odd_byte_pattern);
		io_write8(tile_ram_ptr + 0x10u, even_byte_pattern >> 24);
		io_write8(tile_ram_ptr + 0x12u, even_byte_pattern >> 16);
		io_write8(tile_ram_ptr + 0x14u, even_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0x16u, even_byte_pattern);
		io_write8(tile_ram_ptr + 0x11u, odd_byte_pattern >> 24);
		io_write8(tile_ram_ptr + 0x13u, odd_byte_pattern >> 16);
		io_write8(tile_ram_ptr + 0x15u, odd_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0x17u, odd_byte_pattern);
		io_write8(tile_ram_ptr + 0x18u, even_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0x1Au, even_byte_pattern);
		io_write8(tile_ram_ptr + 0x19u, odd_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0x1Bu, odd_byte_pattern);
		io_write8(tile_ram_ptr + 0x64u, even_byte_pattern >> 24);
		io_write8(tile_ram_ptr + 0x66u, even_byte_pattern >> 16);
		io_write8(tile_ram_ptr + 0x68u, even_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0x6Au, even_byte_pattern);
		io_write8(tile_ram_ptr + 0x65u, odd_byte_pattern >> 24);
		io_write8(tile_ram_ptr + 0x67u, odd_byte_pattern >> 16);
		io_write8(tile_ram_ptr + 0x69u, odd_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0x6Bu, odd_byte_pattern);
		io_write8(tile_ram_ptr + 0x6Cu, even_byte_pattern >> 24);
		io_write8(tile_ram_ptr + 0x6Eu, even_byte_pattern >> 16);
		io_write8(tile_ram_ptr + 0x70u, even_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0x72u, even_byte_pattern);
		io_write8(tile_ram_ptr + 0x6Du, odd_byte_pattern >> 24);
		io_write8(tile_ram_ptr + 0x6Fu, odd_byte_pattern >> 16);
		io_write8(tile_ram_ptr + 0x71u, odd_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0x73u, odd_byte_pattern);
		io_write8(tile_ram_ptr + 0x74u, even_byte_pattern >> 24);
		io_write8(tile_ram_ptr + 0x76u, even_byte_pattern >> 16);
		io_write8(tile_ram_ptr + 0x78u, even_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0x7Au, even_byte_pattern);
		io_write8(tile_ram_ptr + 0x75u, odd_byte_pattern >> 24);
		io_write8(tile_ram_ptr + 0x77u, odd_byte_pattern >> 16);
		io_write8(tile_ram_ptr + 0x79u, odd_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0x7Bu, odd_byte_pattern);
		io_write8(tile_ram_ptr + 0x7Cu, even_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0x7Eu, even_byte_pattern);
		io_write8(tile_ram_ptr + 0x7Du, odd_byte_pattern >> 8);
		io_write8(tile_ram_ptr + 0x7Fu, odd_byte_pattern);
		tile_ram_ptr += 0x80u;
		blocks_remaining = count - 1u;
		count = blocks_remaining;
	} while (blocks_remaining != 0xFFFFu);
	probe_y_0_15 = even_byte_pattern;
	second_probe_x_0_15 = odd_byte_pattern;
	probe_tile_number_8_15 = count;
	return tile_ram_ptr;
}

/* Copies a graphics data table from ROM into work RAM in interleaved row blocks and stores the table
   pointers. */
void load_graphics_table(uint32_t *p_count, uint32_t *p_source_address)
{
	uint16_t count = 0;
	uint32_t work_ram_dest = 0;
	uint16_t remaining_columns = 0, remaining_rows = 0;

	work_ram_dest = full_screen_tile_map_destination;
	count = 0x1Bu;
	*p_source_address = full_screen_tile_map_words_ADDRESS;
	do
	{
		*p_count = 0x23u;
		do
		{
			mem_write8(work_ram_dest, TILE_MAP_WORD_BYTE(*p_source_address));
			(*p_source_address)++;
			work_ram_dest++;
			mem_write8(work_ram_dest, TILE_MAP_WORD_BYTE(*p_source_address));
			remaining_columns = *p_count - 1u;
			*p_count = remaining_columns;
			(*p_source_address)++;
			work_ram_dest++;
		} while (remaining_columns != 0xFFFFu);
		remaining_rows = count - 1u;
		count = remaining_rows;
		work_ram_dest += 0x38u;
	} while (remaining_rows != 0xFFFFu);
	jobs_pending = 0u;
	tile_ram_cursor = work_ram_dest;
	probe_x_0_7 = *p_count;
	probe_x_8_15 = *p_count;
	probe_y_0_15 = count;
}

/* Raises the interrupt mask, stops sound, computes a block checksum and sends wave parameters and wave
   table data to the sound CPU, then restores the interrupt mask and video mode. */
void send_wave_intro_data(uint32_t *p_command_byte, uint32_t *p_data_pointer, uint32_t *p_next_state)
{
	uint32_t ignored = 0;
	uint8_t parameter_four = 0, parameter_three = 0;
	uint32_t block_checksum = 0, checksum_address = 0, data_table = 0;

	set_interrupt_mask_six();
	tile_chip_control &= ~4u;
	io_write8(TILES_603A00, tile_chip_control);
	unlock_eeprom();
	checksum_address = sound_wave_block_ADDRESS;
	compute_block_checksum(&block_checksum, &checksum_address);
	parameter_three = script_arguments & 0xFFu;
	parameter_four = stage_script_place & 0xFFu;
	write_eeprom_checksum(block_checksum, 0u, checksum_address, parameter_three, parameter_four);
	wait_for_eeprom_idle();
	tile_ram_cursor = after_sound_wave_table_sent_ADDRESS;
	data_table = sound_wave_block_ADDRESS;
	write_settings_to_eeprom(data_table);
	wait_for_eeprom_idle();
	*p_next_state = after_sound_wave_data_sent_ADDRESS;
	lock_eeprom(p_command_byte, p_data_pointer, &ignored);
	set_interrupt_mask_zero();
	tile_chip_control |= 4u;
	io_write8(TILES_603A00, tile_chip_control);
	jobs_pending = 0u;
}

/* Masks interrupts and the tile chip, stores the command id in protection_argument, clears
   protection_command, reads the protection chip's word and hands it to the routine that reads the dip
   switches for the test page. */
void run_protection_command(uint16_t command_id, uint32_t *p_command_stream, uint32_t *p_table_address, uint32_t *p_result)
{
	uint16_t test_mode = 0;
	uint32_t test_page_address = 0;

	set_interrupt_mask_six();
	tile_chip_control &= ~4u;
	io_write8(TILES_603A00, tile_chip_control);
	protection_argument = command_id;
	protection_command = 0u;
	test_mode = io_read16(PROTECTION_1C0800);
	test_page_address = store_settings_status_and_enable_tile_interrupt_ADDRESS;
	verify_eeprom_for_test_page(test_mode, test_page_address, p_command_stream, p_table_address, p_result);
}

/* Runs the current stage setup step chosen by the phase counter, then updates all active sprite objects. */
void run_stage_setup_step(void)
{
	switch (scene_subsubstep)
	{
	case 0:
		setup_bonus_stage();
		break;
	case 1:
		load_stage_palette_on_ready();
		break;
	case 2:
		setup_stage_objects();
		break;
	case 3:
		advance_map_script_step();
		break;
	case 4:
		execute_final_map_command();
		break;
	case 5:
		wait_then_clear_boss_encounter_state();
		break;
	}
	update_active_sprite_objects();
}

/* Sets boss_encounter_state to 1, writes two tile chip control values, resets the scroll state, clears
   the sprite RAM, points shared_object at its object frames, queues job word 7 (counted in jobs_pending)
   and moves to the next scene_subsubstep. */
void setup_bonus_stage(void)
{
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	boss_encounter_state = 1u;
	io_write8(TILES_603B00, 0x70u);
	io_write8(TILES_603E00, 0x98u);
	init_scroll_state(&ignored, &ignored_2);
	clear_all_sprite_ram();
	shared_object = object_frames_06fc08_ADDRESS;
	jobs_pending++;
	value = 7u;
	enqueue_job_word(value);
	scene_subsubstep++;
}

/* When the job queue is idle, restarts the palette bank counter, loads the stage palette, clears a
   palette bank and moves to the next scene_subsubstep. */
void load_stage_palette_on_ready(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if (jobs_pending == 0u)
	{
		palette_load_step = 0u;
		load_stage_palette();
		clear_palette_bank(&ignored, &ignored_2);
		scene_subsubstep++;
	}
}

/* Fills a block of tile RAM, loads a batch of stage objects from a list, moves to the next
   scene_subsubstep and clears scene_minor_step. */
void setup_stage_objects(void)
{
	uint32_t ignored = 0, ignored_2 = 0, object_table = 0;

	fill_tile_ram_block();
	object_table = object_list_06fbe0_ADDRESS;
	load_stage_object_batch_setup(object_table, &ignored, &ignored_2);
	scene_subsubstep++;
	scene_minor_step = 0u;
}

/* Fills a block of tile RAM starting at offset 0x1118 with alternating colour bytes in a nested loop. */
void fill_tile_ram_block(void)
{
	uint8_t colour_alternate = 0, tile_colour = 0;
	uint16_t count = 0, count_2 = 0;
	uint32_t tile_ram_ptr = 0;
	uint16_t inner_count = 0, outer_count = 0;

	tile_ram_ptr = TILE_RAM + 0x1118u;
	tile_colour = 0u;
	colour_alternate = 0x31u;
	count = 0x1Bu;
	do
	{
		count_2 = 0x27u;
		do
		{
			io_write8(tile_ram_ptr, tile_colour);
			tile_ram_ptr++;
			io_write8(tile_ram_ptr, colour_alternate);
			inner_count = count_2 - 1u;
			count_2 = inner_count;
			tile_ram_ptr++;
		} while (inner_count != 0xFFFFu);
		tile_ram_ptr += 0x30u;
		outer_count = count - 1u;
		count = outer_count;
	} while (outer_count != 0xFFFFu);
}

/* Dispatches sprite scroll actions and, if none are pending, parses the next map block command from the
   picture script to continue the stage sequence. */
void advance_map_script_step(void)
{
	uint32_t carry = 0;
	uint32_t command_stream = 0, ignored = 0, ignored_2 = 0;

	carry = dispatch_first_object_motion_step();
	if (carry == 0u)
	{
		command_stream = picture_script_0710a6_ADDRESS;
		parse_map_block_command(&ignored, &ignored_2, &command_stream);
		scene_subsubstep++;
	}
}

/* Executes the next map command and plays a sound effect to signal the end of the stage sequence when no
   further commands remain. */
void execute_final_map_command(void)
{
	uint8_t sound_byte = 0;

	execute_next_map_command();
	if ((uint8_t)map_command_delay == 0u)
	{
		sound_byte = 0x6Au;
		queue_or_play_sound(sound_byte, 0u);
		substep_timer = 0x96u;
		scene_subsubstep++;
	}
}
