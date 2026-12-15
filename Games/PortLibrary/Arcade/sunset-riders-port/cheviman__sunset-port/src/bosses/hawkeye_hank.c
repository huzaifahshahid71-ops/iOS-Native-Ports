/**
 *    Name:        bosses/hawkeye_hank.c
 *    Description: Hawkeye Hank Hatfield
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Dispatches Hawkeye Hank's state to the matching handler, such as initializing parts, stepping, ticking
   entry, or doing nothing. */
uint32_t dispatch_hawkeye_hank_state(uint32_t return_value, uint16_t state_index, uint32_t boss)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(hawkeye_hank_states, 0x8u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case init_hawkeye_hank_parts_ADDRESS:
		return init_hawkeye_hank_parts(boss);
	case hawkeye_hank_step_ADDRESS:
		hawkeye_hank_step(boss);
		return return_value;
	case tick_hawkeye_hank_entry_ADDRESS:
		tick_hawkeye_hank_entry(boss);
		return return_value;
	case skip_hawkeye_hank_state_ADDRESS:
		skip_hawkeye_hank_state();
		return return_value;
	}
	unreachable();
}

/* Initializes Hawkeye Hank's hatfield parts by loading object data from a table, setting the initial
   direction, and starting the boss appearance. */
uint32_t init_hawkeye_hank_parts(uint32_t boss)
{
	uint32_t hatfield_parts_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(boss)->animations = hawkeye_hank_hatfield_first_animation_ADDRESS;
	hatfield_parts_pointer = hawkeye_hank_hatfield_parts_ADDRESS;
	load_object_data_from_table(boss, &parts_remaining, &ignored, &hatfield_parts_pointer);
	set_boss_health_by_player_count(boss, hatfield_parts_pointer);
	OBJECT(boss)->sub_step = 0u;
	OBJECT(boss)->x += 8u;
	OBJECT(boss)->state++;
	start_boss_appearance(boss);
	return parts_remaining;
}

/* When the object's link byte is zero, sets its state to 1 and health to 2; otherwise marks the boss as
   defeated (sets boss_death_cleanup and boss_defeated, advances scene_step, puts it in action 3 with
   draw order 0x40 on its four slots and queues sound 0xFE); then ticks the entry timer. */
void hawkeye_hank_step(uint32_t boss)
{
	uint8_t sound_byte = 0;

	if ((uint8_t)OBJECT(boss)->link == 0u)
	{
		OBJECT(boss)->state = 1u;
		OBJECT(boss)->health = 2u;
		tick_hawkeye_hank_entry(boss);
		return;
	}
	OBJECT(boss)->state--;
	boss_death_cleanup = 1u;
	boss_defeated = 1u;
	scene_step++;
	OBJECT(boss)->action = 3u;
	OBJECT(boss)->step = 0u;
	OBJECT(boss)->draw_order = 0x40u;
	OBJECT(boss + 0x80u)->draw_order = 0x40u;
	OBJECT(boss + 0x100u)->draw_order = 0x40u;
	OBJECT(boss + 0x180u)->draw_order = 0x40u;
	sound_byte = 0xFEu;
	queue_or_play_sound(sound_byte, 0u);
	tick_hawkeye_hank_entry(boss);
}

/* Ticks the boss entry timer for Hawkeye Hank and plays the stored entrance sound when it expires. */
void tick_hawkeye_hank_entry(uint32_t boss)
{
	uint8_t sound_number = 0;

	sound_number = 0x87u;
	tick_boss_entry_timer(sound_number, boss);
	skip_hawkeye_hank_state();
}

/* An empty handler that does nothing; the enemy's state uses it as a no-op or placeholder. */
void skip_hawkeye_hank_state(void)
{
}
