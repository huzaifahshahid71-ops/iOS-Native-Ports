/**
 *    Name:        table.c
 *    Description: the code the board runs by address (the vectors' handlers), the reset entry, and the tables the game loads by name
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* what the code carries in its registers (game.h) */
uint32_t memory_sp = 0x104E00u, test_page_high_word = 0u, nearby_player = 0u, script_arguments = 0u, stage_script_place = 0u, tile_ram_cursor = 0u, probe_x_0_7 = 0u, probe_x_8_15 = 0u, probe_x_16_31 = 0u, probe_y_0_15 = 0u, probe_y_16_31 = 0u, second_probe_x_0_15 = 0u, second_probe_x_16_31 = 0u, probe_tile_number_0_7 = 0u, probe_tile_number_8_15 = 0u, probe_tile_number_16_31 = 0u, probe_tile_kind_0_15 = 0u, probe_tile_kind_16_31 = 0u, ground_distance_0_7 = 0u, ground_distance_8_31 = 0u, fetch_x_offset_0_7 = 0u, fetch_x_offset_8_15 = 0u, fetch_x_offset_16_31 = 0u;

/* the same, for the runtime to put back what an interrupt's handler found there when it returns, as the
   handler does */
uint32_t *const game_context[] = { &memory_sp, &test_page_high_word, &nearby_player, &script_arguments, &stage_script_place, &tile_ram_cursor, &probe_x_0_7, &probe_x_8_15, &probe_x_16_31, &probe_y_0_15, &probe_y_16_31, &second_probe_x_0_15, &second_probe_x_16_31, &probe_tile_number_0_7, &probe_tile_number_8_15, &probe_tile_number_16_31, &probe_tile_kind_0_15, &probe_tile_kind_16_31, &ground_distance_0_7, &ground_distance_8_31, &fetch_x_offset_0_7, &fetch_x_offset_8_15, &fetch_x_offset_16_31 };
const size_t game_context_count = 23;

/* How call_code() runs reset_and_run_hardware_test from a slot that holds its address: with 0 for what
   it takes, and what it hands back dropped. */
static void call_001EA4(void)
{
	uint32_t out_d0 = 0, buffer = 0;
	reset_and_run_hardware_test(&out_d0, &buffer);
}

/* How call_code() runs reset_and_run_game_init from a slot that holds its address: with 0 for what it
   takes, and what it hands back dropped. */
static void call_001EBC(void)
{
	uint32_t out_d0 = 0, buffer = 0;
	reset_and_run_game_init(&out_d0, &buffer);
}

/* the handlers of the vectors (the reset, the exceptions, the interrupts), by address */
const game_code_entry game_code[] =
{
	{ 0x001000u, init_video_and_palette },
	{ 0x001E90u, set_interrupt_mask_six },
	{ 0x001E9Au, set_interrupt_mask_zero },
	{ 0x001EA4u, call_001EA4 },
	{ 0x001EBCu, call_001EBC },
	{ 0x001ED4u, halt_forever },
	{ 0x001EF2u, handle_frame_interrupt },
};

const size_t game_code_count = 7;

/* the code at the reset vector */
void game_entry(void)
{
	init_video_and_palette();
}

const void *code_table_00158e_data;
const void *eeprom_signature_entries_data;
const void *eeprom_signature_bytes_data;
const void *star_scale_x_steps_data;
const void *star_scale_y_steps_data;
const void *demos_data;
const void *demo_inputs_data;
const void *demo_input_stream_pointers_data;
const void *player_credits_addresses_data;
const void *code_table_004844_data;
const void *player_join_text_tile_addresses_data;
const void *area_bytes_004cf4_data;
const void *sprite_list_table_004cfc_data;
const void *bounty_winner_player_text_index_data;
const void *tally_player_texts_data;
const void *bounty_winner_name_record_offset_data;
const void *tally_name_texts_data;
const void *tally_reward_texts_data;
const void *bounty_stage_reward_codes_data;
const void *bonus_hits_1up_text_data;
const void *bonus_hits_p1_text_priority_data;
const void *bonus_hits_2up_text_data;
const void *bonus_hits_p2_text_priority_data;
const void *bonus_hits_3up_text_data;
const void *bonus_hits_p3_text_priority_data;
const void *bonus_hits_4up_text_data;
const void *bonus_hits_p4_text_priority_data;
const void *appear_position_tables_data;
const void *object_appear_position_index_data;
const void *bonus_hit_counters_data;
const void *object_by_status_data;
const void *object_transition_scale_by_index_data;
const void *object_transition_x_by_angle_data;
const void *transition_object_y_by_angle_data;
const void *transition_position_tables_data;
const void *horse_rider_colour_by_target_angle_data;
const void *horse_rider_colour_bits_by_angle_data;
const void *horse_rider_draw_order_by_angle_data;
const void *horse_rider_status_by_angle_data;
const void *horse_rider_scale_by_status_data;
const void *horse_rider_y_speed_by_angle_data;
const void *horse_rider_x_by_angle_data;
const void *horse_rider_start_y_by_angle_data;
const void *horse_rider_phase_timers_by_angle_data;
const void *boss_score_places_data;
const void *code_table_0087a6_data;
const void *rom_test_texts_7_data;
const void *first_extend_line_tile_position_data;
const void *font_table_0090e4_data;
const void *text_colour_pairs_data;
const void *char_group_background_fill_bytes_data;
const void *continue_panel_tile_addresses_data;
const void *big_digit_tile_codes_data;
const void *game_texts_data;
const void *score_points_bcd_amounts_data;
const void *rom_test_texts_data;
const void *rom_test_texts_0_data;
const void *stage_texts_data;
const void *stage_texts_2_data;
const void *stage_header_text_attribute_data;
const void *stage_texts_33_data;
const void *p1_rank_label_tile_position_data;
const void *p2_rank_label_tile_position_data;
const void *p3_rank_label_tile_position_data;
const void *p4_rank_label_tile_position_data;
const void *ranking_texts_data;
const void *p1_score_display_tile_position_data;
const void *p2_score_display_tile_position_data;
const void *p3_score_display_tile_position_data;
const void *p4_score_display_tile_position_data;
const void *initials_accept_sound_by_player_data;
const void *initials_countdown_display_tile_position_data;
const void *p1_initials_display_tile_position_data;
const void *p2_initials_display_tile_position_data;
const void *p3_initials_display_tile_position_data;
const void *p4_initials_display_tile_position_data;
const void *initials_letter_font_map_data;
const void *default_best_high_score_data;
const void *high_score_texts_data;
const void *colour_editor_palette_field_position_data;
const void *colour_editor_entry_field_position_data;
const void *colour_editor_red_field_position_data;
const void *colour_editor_green_field_position_data;
const void *colour_editor_blue_field_position_data;
const void *colour_editor_test_label_data;
const void *sprite_editor_index_field_position_data;
const void *sprite_editor_priority_field_position_data;
const void *sprite_editor_attributes_field_position_data;
const void *sprite_editor_code_field_position_data;
const void *sprite_editor_colour_field_position_data;
const void *sprite_editor_x_field_position_data;
const void *sprite_editor_y_field_position_data;
const void *sprite_editor_zoom_y_field_position_data;
const void *sprite_editor_zoom_x_field_position_data;
const void *sprite_editor_effect_field_position_data;
const void *sprite_editor_code_step_field_position_data;
const void *tile_row_base_offsets_data;
const void *countdown_digit_vram_base_data;
const void *palette_banks_00ce52_data;
const void *palette_step_bits_00d000_data;
const void *palette_step_bits_00d046_data;
const void *palette_table_00d16a_data;
const void *palette_table_00d18a_data;
const void *palette_table_00d3c2_data;
const void *palette_table_00d8e2_data;
const void *rank_bases_data;
const void *rank_steps_data;
const void *area_bytes_012fbc_data;
const void *scale_table_data;
const void *code_table_013956_data;
const void *object_slot_run_starts_data;
const void *object_slot_run_ends_data;
const void *damage_player_by_hit_mask_data;
const void *player_object_addresses_data;
const void *angle_table_data;
const void *object_part_counts_data;
const void *wave_scripts_data;
const void *code_table_0179ca_data;
const void *code_table_0179e8_data;
const void *code_table_017aea_data;
const void *code_table_017b24_data;
const void *code_table_017c8c_data;
const void *difficulty_level_font_pointers_data;
const void *test_mode_item_handlers_data;
const void *extend_setting_scores_data;
const void *first_extend_score_by_setting_data;
const void *cabinet_type_option_values_data;
const void *fourth_option_extra_values_data;
const void *code_table_01821c_data;
const void *code_table_018686_data;
const void *coin_setting_coins_credits_data;
const void *code_table_018a58_data;
const void *code_table_018aa6_data;
const void *code_table_018ae2_data;
const void *joystick_pattern_tile_addresses_data;
const void *code_table_018e5a_data;
const void *code_table_018f50_data;
const void *code_table_019384_data;
const void *code_table_019394_data;
const void *code_table_0193a4_data;
const void *code_table_0193b4_data;
const void *factory_defaults_last_word_data;
const void *eeprom_image_checksum_last_byte_data;
const void *text_block_pointers_data;
const void *bit_masks_01e57a_data;
const void *player_slot_addresses_data;
const void *blink_visibility_mask_data;
const void *code_table_020f52_data;
const void *boss_substep_by_player_count_data;
const void *code_table_021a86_data;
const void *code_table_0222be_data;
const void *target_search_window_x_data;
const void *target_search_window_offsets_data;
const void *walk_countdown_by_difficulty_data;
const void *enemy_walk_fall_probe_x_data;
const void *enemy_walk_fall_probe_offsets_data;
const void *dynamite_hit_countdown_tables_data;
const void *boss_wave_probe_x_data;
const void *boss_wave_probe_offsets_data;
const void *code_table_023080_data;
const void *enemy_aim_pattern_tables_data;
const void *enemy_sprite_frame_pointers_data;
const void *enemy_aim_angle_lookup_data;
const void *code_table_023352_data;
const void *enemy_pattern_init_angles_data;
const void *scale_steps_0238d2_data;
const void *pick_random_x_range_base_values_data;
const void *random_x_band_ends_data;
const void *palette_flash_colour_entries_data;
const void *code_table_0276a6_data;
const void *code_table_02794c_data;
const void *code_table_02879c_data;
const void *brother_spawn_delay_table_data;
const void *code_table_0292ba_data;
const void *spawned_object_default_flags_data;
const void *spawned_object_rest_y_data;
const void *code_table_029b1c_data;
const void *scale_step_table_04133c_data;
const void *scenery_zoom_wobble_indexes_data;
const void *code_table_0416ba_data;
const void *object_color_cycle_values_data;
const void *part_group_y_offsets_data;
const void *part_release_timer_reload_values_data;
const void *child_script_table_0428a8_data;
const void *start_values_044a2e_data;
const void *object_start_rest_y_data;
const void *object_start_attack_data;
const void *object_flags_and_contact_mask_data;
const void *table_setup_object_rest_y_data;
const void *table_setup_object_attack_data;
const void *projectile_flags_and_contact_mask_data;
const void *projectile_rest_y_data;
const void *projectile_attack_data;
const void *rider_physics_probe_x_data;
const void *rider_physics_probe_offsets_data;
const void *code_table_0459de_data;
const void *enemy_spawn_position_offset_data;
const void *enemy_spawn_y_offset_data;
const void *rider_mount_point_offsets_data;
const void *rider_mount_y_by_facing_data;
const void *rider_draw_order_by_facing_data;
const void *bit_masks_0489b2_data;
const void *rider_collision_probe_x_data;
const void *rider_collision_probe_offsets_data;
const void *code_table_049136_data;
const void *rider_flicker_bit_pattern_data;
const void *enemy_action_probe_x_data;
const void *enemy_action_probe_offsets_data;
const void *code_table_04afc6_data;
const void *explosion_flicker_bit_pattern_data;
const void *rider_state_probe_x_data;
const void *rider_state_probe_offsets_data;
const void *code_table_04b8c8_data;
const void *rider_random_aim_angles_data;
const void *platform_contact_flicker_bit_pattern_data;
const void *code_table_04e1fa_data;
const void *camera_rate_step_by_axis_data;
const void *camera_rate_targets_data;
const void *code_table_04e5ce_data;
const void *player_rider_slot_spawn_records_data;
const void *code_table_04ff78_data;
const void *code_table_0515e4_data;
const void *player_phase_angle_poses_data;
const void *horse_rider_substate_handlers_data;
const void *player_first_group_angle_poses_data;
const void *code_table_055418_data;
const void *code_table_0558f2_data;
const void *animation_pairs_055b30_data;
const void *player_rider_direction_sprites_data;
const void *code_table_056564_data;
const void *code_table_0569fa_data;
const void *player_rider_goal_x_by_kind_data;
const void *player_rider_map_x_by_kind_data;
const void *code_table_05846a_data;
const void *horse_x_tables_data;
const void *rider_spawn_x_by_kind_data;
const void *player_shot_part_poses_data;
const void *player_shot_part_nudges_data;
const void *player_shot_part_spreads_data;
const void *palette_banks_05c358_data;
const void *code_table_05d124_data;
const void *character_select_confirm_sounds_data;
const void *full_screen_tile_map_destination_data;
const void *metatile_attributes_05e1da_data;
const void *attribute_words_05e9da_data;
const void *sprite_stream_table_0673a4_data;
const void *player_records_data;
const void *mounted_player_x_by_kind_data;
const void *mounted_player_y_by_kind_data;
const void *horse_goal_tables_data;
const void *horse_y_tables_data;
const void *mounted_player_rest_y_by_kind_data;
const void *stage_direction_table_pointers_data;
const void *palette_table_06d6c0_data;

/* the tables the game loads from its assets: their names, addresses, pointers and the bytes of
   their elements (the loader puts each element in the host's byte order) */
const game_table game_tables[] =
{
	{ "code_table_00158e", 0x00158Eu, &code_table_00158e_data, 4 },
	{ "eeprom_signature_entries", 0x001DC6u, &eeprom_signature_entries_data, 1 },
	{ "eeprom_signature_bytes", 0x001DC7u, &eeprom_signature_bytes_data, 1 },
	{ "star_scale_x_steps", 0x003012u, &star_scale_x_steps_data, 2 },
	{ "star_scale_y_steps", 0x003042u, &star_scale_y_steps_data, 2 },
	{ "demos", 0x00324Au, &demos_data, 4 },
	{ "demo_inputs", 0x003266u, &demo_inputs_data, 4 },
	{ "demo_input_stream_pointers", 0x00326Au, &demo_input_stream_pointers_data, 4 },
	{ "player_credits_addresses", 0x004834u, &player_credits_addresses_data, 4 },
	{ "code_table_004844", 0x004844u, &code_table_004844_data, 4 },
	{ "player_join_text_tile_addresses", 0x0049E8u, &player_join_text_tile_addresses_data, 4 },
	{ "area_bytes_004cf4", 0x004CF4u, &area_bytes_004cf4_data, 1 },
	{ "sprite_list_table_004cfc", 0x004CFCu, &sprite_list_table_004cfc_data, 4 },
	{ "bounty_winner_player_text_index", 0x0054E4u, &bounty_winner_player_text_index_data, 1 },
	{ "tally_player_texts", 0x0054F4u, &tally_player_texts_data, 4 },
	{ "bounty_winner_name_record_offset", 0x00552Cu, &bounty_winner_name_record_offset_data, 4 },
	{ "tally_name_texts", 0x00553Cu, &tally_name_texts_data, 4 },
	{ "tally_reward_texts", 0x00558Cu, &tally_reward_texts_data, 4 },
	{ "bounty_stage_reward_codes", 0x005720u, &bounty_stage_reward_codes_data, 1 },
	{ "bonus_hits_1up_text", 0x006DDCu, &bonus_hits_1up_text_data, 4 },
	{ "bonus_hits_p1_text_priority", 0x006DE0u, &bonus_hits_p1_text_priority_data, 1 },
	{ "bonus_hits_2up_text", 0x006DEAu, &bonus_hits_2up_text_data, 4 },
	{ "bonus_hits_p2_text_priority", 0x006DEEu, &bonus_hits_p2_text_priority_data, 1 },
	{ "bonus_hits_3up_text", 0x006DF8u, &bonus_hits_3up_text_data, 4 },
	{ "bonus_hits_p3_text_priority", 0x006DFCu, &bonus_hits_p3_text_priority_data, 1 },
	{ "bonus_hits_4up_text", 0x006E06u, &bonus_hits_4up_text_data, 4 },
	{ "bonus_hits_p4_text_priority", 0x006E0Au, &bonus_hits_p4_text_priority_data, 1 },
	{ "appear_position_tables", 0x0076F4u, &appear_position_tables_data, 4 },
	{ "object_appear_position_index", 0x0077CEu, &object_appear_position_index_data, 1 },
	{ "bonus_hit_counters", 0x0078C6u, &bonus_hit_counters_data, 4 },
	{ "object_by_status", 0x0078D6u, &object_by_status_data, 4 },
	{ "object_transition_scale_by_index", 0x0078E6u, &object_transition_scale_by_index_data, 1 },
	{ "object_transition_x_by_angle", 0x0078ECu, &object_transition_x_by_angle_data, 2 },
	{ "transition_object_y_by_angle", 0x0078EEu, &transition_object_y_by_angle_data, 2 },
	{ "transition_position_tables", 0x0079A8u, &transition_position_tables_data, 4 },
	{ "horse_rider_colour_by_target_angle", 0x007B42u, &horse_rider_colour_by_target_angle_data, 1 },
	{ "horse_rider_colour_bits_by_angle", 0x007B46u, &horse_rider_colour_bits_by_angle_data, 1 },
	{ "horse_rider_draw_order_by_angle", 0x007B4Eu, &horse_rider_draw_order_by_angle_data, 1 },
	{ "horse_rider_status_by_angle", 0x007B56u, &horse_rider_status_by_angle_data, 1 },
	{ "horse_rider_scale_by_status", 0x007B5Eu, &horse_rider_scale_by_status_data, 1 },
	{ "horse_rider_y_speed_by_angle", 0x007B64u, &horse_rider_y_speed_by_angle_data, 2 },
	{ "horse_rider_x_by_angle", 0x007B74u, &horse_rider_x_by_angle_data, 2 },
	{ "horse_rider_start_y_by_angle", 0x007B76u, &horse_rider_start_y_by_angle_data, 2 },
	{ "horse_rider_phase_timers_by_angle", 0x007BD4u, &horse_rider_phase_timers_by_angle_data, 1 },
	{ "boss_score_places", 0x007CEAu, &boss_score_places_data, 4 },
	{ "code_table_0087a6", 0x0087A6u, &code_table_0087a6_data, 4 },
	{ "rom_test_texts_7", 0x008FB4u, &rom_test_texts_7_data, 4 },
	{ "first_extend_line_tile_position", 0x008FD4u, &first_extend_line_tile_position_data, 4 },
	{ "font_table_0090e4", 0x0090E4u, &font_table_0090e4_data, 4 },
	{ "text_colour_pairs", 0x009858u, &text_colour_pairs_data, 1 },
	{ "char_group_background_fill_bytes", 0x009859u, &char_group_background_fill_bytes_data, 1 },
	{ "continue_panel_tile_addresses", 0x009940u, &continue_panel_tile_addresses_data, 4 },
	{ "big_digit_tile_codes", 0x00995Au, &big_digit_tile_codes_data, 1 },
	{ "game_texts", 0x00999Au, &game_texts_data, 4 },
	{ "score_points_bcd_amounts", 0x009B8Eu, &score_points_bcd_amounts_data, 4 },
	{ "rom_test_texts", 0x009C0Au, &rom_test_texts_data, 4 },
	{ "rom_test_texts_0", 0x009C4Au, &rom_test_texts_0_data, 4 },
	{ "stage_texts", 0x009D74u, &stage_texts_data, 4 },
	{ "stage_texts_2", 0x009E22u, &stage_texts_2_data, 4 },
	{ "stage_header_text_attribute", 0x009E26u, &stage_header_text_attribute_data, 1 },
	{ "stage_texts_33", 0x009F94u, &stage_texts_33_data, 4 },
	{ "p1_rank_label_tile_position", 0x00A768u, &p1_rank_label_tile_position_data, 4 },
	{ "p2_rank_label_tile_position", 0x00A76Cu, &p2_rank_label_tile_position_data, 4 },
	{ "p3_rank_label_tile_position", 0x00A770u, &p3_rank_label_tile_position_data, 4 },
	{ "p4_rank_label_tile_position", 0x00A774u, &p4_rank_label_tile_position_data, 4 },
	{ "ranking_texts", 0x00A778u, &ranking_texts_data, 4 },
	{ "p1_score_display_tile_position", 0x00A7DCu, &p1_score_display_tile_position_data, 4 },
	{ "p2_score_display_tile_position", 0x00A7E0u, &p2_score_display_tile_position_data, 4 },
	{ "p3_score_display_tile_position", 0x00A7E4u, &p3_score_display_tile_position_data, 4 },
	{ "p4_score_display_tile_position", 0x00A7E8u, &p4_score_display_tile_position_data, 4 },
	{ "initials_accept_sound_by_player", 0x00AA52u, &initials_accept_sound_by_player_data, 2 },
	{ "initials_countdown_display_tile_position", 0x00AA68u, &initials_countdown_display_tile_position_data, 4 },
	{ "p1_initials_display_tile_position", 0x00AA6Cu, &p1_initials_display_tile_position_data, 4 },
	{ "p2_initials_display_tile_position", 0x00AA70u, &p2_initials_display_tile_position_data, 4 },
	{ "p3_initials_display_tile_position", 0x00AA74u, &p3_initials_display_tile_position_data, 4 },
	{ "p4_initials_display_tile_position", 0x00AA78u, &p4_initials_display_tile_position_data, 4 },
	{ "initials_letter_font_map", 0x00AA7Cu, &initials_letter_font_map_data, 1 },
	{ "default_best_high_score", 0x00AC80u, &default_best_high_score_data, 4 },
	{ "high_score_texts", 0x00AF0Au, &high_score_texts_data, 4 },
	{ "colour_editor_palette_field_position", 0x00B8B2u, &colour_editor_palette_field_position_data, 4 },
	{ "colour_editor_entry_field_position", 0x00B8B6u, &colour_editor_entry_field_position_data, 4 },
	{ "colour_editor_red_field_position", 0x00B8BAu, &colour_editor_red_field_position_data, 4 },
	{ "colour_editor_green_field_position", 0x00B8BEu, &colour_editor_green_field_position_data, 4 },
	{ "colour_editor_blue_field_position", 0x00B8C2u, &colour_editor_blue_field_position_data, 4 },
	{ "colour_editor_test_label", 0x00B8C6u, &colour_editor_test_label_data, 4 },
	{ "sprite_editor_index_field_position", 0x00C2B8u, &sprite_editor_index_field_position_data, 4 },
	{ "sprite_editor_priority_field_position", 0x00C2BCu, &sprite_editor_priority_field_position_data, 4 },
	{ "sprite_editor_attributes_field_position", 0x00C2C0u, &sprite_editor_attributes_field_position_data, 4 },
	{ "sprite_editor_code_field_position", 0x00C2C4u, &sprite_editor_code_field_position_data, 4 },
	{ "sprite_editor_colour_field_position", 0x00C2C8u, &sprite_editor_colour_field_position_data, 4 },
	{ "sprite_editor_x_field_position", 0x00C2CCu, &sprite_editor_x_field_position_data, 4 },
	{ "sprite_editor_y_field_position", 0x00C2D0u, &sprite_editor_y_field_position_data, 4 },
	{ "sprite_editor_zoom_y_field_position", 0x00C2D4u, &sprite_editor_zoom_y_field_position_data, 4 },
	{ "sprite_editor_zoom_x_field_position", 0x00C2D8u, &sprite_editor_zoom_x_field_position_data, 4 },
	{ "sprite_editor_effect_field_position", 0x00C2DCu, &sprite_editor_effect_field_position_data, 4 },
	{ "sprite_editor_code_step_field_position", 0x00C2E0u, &sprite_editor_code_step_field_position_data, 4 },
	{ "tile_row_base_offsets", 0x00C6C4u, &tile_row_base_offsets_data, 4 },
	{ "countdown_digit_vram_base", 0x00CA54u, &countdown_digit_vram_base_data, 4 },
	{ "palette_banks_00ce52", 0x00CE52u, &palette_banks_00ce52_data, 4 },
	{ "palette_step_bits_00d000", 0x00D000u, &palette_step_bits_00d000_data, 2 },
	{ "palette_step_bits_00d046", 0x00D046u, &palette_step_bits_00d046_data, 2 },
	{ "palette_table_00d16a", 0x00D16Au, &palette_table_00d16a_data, 4 },
	{ "palette_table_00d18a", 0x00D18Au, &palette_table_00d18a_data, 4 },
	{ "palette_table_00d3c2", 0x00D3C2u, &palette_table_00d3c2_data, 4 },
	{ "palette_table_00d8e2", 0x00D8E2u, &palette_table_00d8e2_data, 4 },
	{ "rank_bases", 0x011D8Cu, &rank_bases_data, 1 },
	{ "rank_steps", 0x011D94u, &rank_steps_data, 4 },
	{ "area_bytes_012fbc", 0x012FBCu, &area_bytes_012fbc_data, 1 },
	{ "scale_table", 0x0134C0u, &scale_table_data, 2 },
	{ "code_table_013956", 0x013956u, &code_table_013956_data, 4 },
	{ "object_slot_run_starts", 0x013FB4u, &object_slot_run_starts_data, 4 },
	{ "object_slot_run_ends", 0x013FB8u, &object_slot_run_ends_data, 4 },
	{ "damage_player_by_hit_mask", 0x014132u, &damage_player_by_hit_mask_data, 1 },
	{ "player_object_addresses", 0x0146ACu, &player_object_addresses_data, 4 },
	{ "angle_table", 0x0147FAu, &angle_table_data, 1 },
	{ "object_part_counts", 0x015128u, &object_part_counts_data, 1 },
	{ "wave_scripts", 0x015FECu, &wave_scripts_data, 4 },
	{ "code_table_0179ca", 0x0179CAu, &code_table_0179ca_data, 4 },
	{ "code_table_0179e8", 0x0179E8u, &code_table_0179e8_data, 4 },
	{ "code_table_017aea", 0x017AEAu, &code_table_017aea_data, 4 },
	{ "code_table_017b24", 0x017B24u, &code_table_017b24_data, 4 },
	{ "code_table_017c8c", 0x017C8Cu, &code_table_017c8c_data, 4 },
	{ "difficulty_level_font_pointers", 0x017ED0u, &difficulty_level_font_pointers_data, 4 },
	{ "test_mode_item_handlers", 0x01800Cu, &test_mode_item_handlers_data, 4 },
	{ "extend_setting_scores", 0x0180B4u, &extend_setting_scores_data, 4 },
	{ "first_extend_score_by_setting", 0x0180B8u, &first_extend_score_by_setting_data, 4 },
	{ "cabinet_type_option_values", 0x01814Cu, &cabinet_type_option_values_data, 1 },
	{ "fourth_option_extra_values", 0x01814Du, &fourth_option_extra_values_data, 1 },
	{ "code_table_01821c", 0x01821Cu, &code_table_01821c_data, 4 },
	{ "code_table_018686", 0x018686u, &code_table_018686_data, 4 },
	{ "coin_setting_coins_credits", 0x01879Eu, &coin_setting_coins_credits_data, 2 },
	{ "code_table_018a58", 0x018A58u, &code_table_018a58_data, 4 },
	{ "code_table_018aa6", 0x018AA6u, &code_table_018aa6_data, 4 },
	{ "code_table_018ae2", 0x018AE2u, &code_table_018ae2_data, 4 },
	{ "joystick_pattern_tile_addresses", 0x018C50u, &joystick_pattern_tile_addresses_data, 4 },
	{ "code_table_018e5a", 0x018E5Au, &code_table_018e5a_data, 4 },
	{ "code_table_018f50", 0x018F50u, &code_table_018f50_data, 4 },
	{ "code_table_019384", 0x019384u, &code_table_019384_data, 4 },
	{ "code_table_019394", 0x019394u, &code_table_019394_data, 4 },
	{ "code_table_0193a4", 0x0193A4u, &code_table_0193a4_data, 4 },
	{ "code_table_0193b4", 0x0193B4u, &code_table_0193b4_data, 4 },
	{ "factory_defaults_last_word", 0x019AD0u, &factory_defaults_last_word_data, 1 },
	{ "eeprom_image_checksum_last_byte", 0x019AD1u, &eeprom_image_checksum_last_byte_data, 1 },
	{ "text_block_pointers", 0x019AD2u, &text_block_pointers_data, 4 },
	{ "bit_masks_01e57a", 0x01E57Au, &bit_masks_01e57a_data, 2 },
	{ "player_slot_addresses", 0x01E910u, &player_slot_addresses_data, 4 },
	{ "blink_visibility_mask", 0x0203A2u, &blink_visibility_mask_data, 2 },
	{ "code_table_020f52", 0x020F52u, &code_table_020f52_data, 4 },
	{ "boss_substep_by_player_count", 0x0210A0u, &boss_substep_by_player_count_data, 1 },
	{ "code_table_021a86", 0x021A86u, &code_table_021a86_data, 4 },
	{ "code_table_0222be", 0x0222BEu, &code_table_0222be_data, 4 },
	{ "target_search_window_x", 0x0225A0u, &target_search_window_x_data, 2 },
	{ "target_search_window_offsets", 0x0225A2u, &target_search_window_offsets_data, 2 },
	{ "walk_countdown_by_difficulty", 0x02269Eu, &walk_countdown_by_difficulty_data, 1 },
	{ "enemy_walk_fall_probe_x", 0x02279Au, &enemy_walk_fall_probe_x_data, 2 },
	{ "enemy_walk_fall_probe_offsets", 0x02279Cu, &enemy_walk_fall_probe_offsets_data, 2 },
	{ "dynamite_hit_countdown_tables", 0x022900u, &dynamite_hit_countdown_tables_data, 4 },
	{ "boss_wave_probe_x", 0x022A62u, &boss_wave_probe_x_data, 2 },
	{ "boss_wave_probe_offsets", 0x022A64u, &boss_wave_probe_offsets_data, 2 },
	{ "code_table_023080", 0x023080u, &code_table_023080_data, 4 },
	{ "enemy_aim_pattern_tables", 0x023282u, &enemy_aim_pattern_tables_data, 4 },
	{ "enemy_sprite_frame_pointers", 0x0232A2u, &enemy_sprite_frame_pointers_data, 4 },
	{ "enemy_aim_angle_lookup", 0x0232DEu, &enemy_aim_angle_lookup_data, 1 },
	{ "code_table_023352", 0x023352u, &code_table_023352_data, 4 },
	{ "enemy_pattern_init_angles", 0x0234EEu, &enemy_pattern_init_angles_data, 1 },
	{ "scale_steps_0238d2", 0x0238D2u, &scale_steps_0238d2_data, 1 },
	{ "pick_random_x_range_base_values", 0x0246C8u, &pick_random_x_range_base_values_data, 2 },
	{ "random_x_band_ends", 0x0246CAu, &random_x_band_ends_data, 2 },
	{ "palette_flash_colour_entries", 0x02711Cu, &palette_flash_colour_entries_data, 4 },
	{ "code_table_0276a6", 0x0276A6u, &code_table_0276a6_data, 4 },
	{ "code_table_02794c", 0x02794Cu, &code_table_02794c_data, 4 },
	{ "code_table_02879c", 0x02879Cu, &code_table_02879c_data, 4 },
	{ "brother_spawn_delay_table", 0x02895Eu, &brother_spawn_delay_table_data, 1 },
	{ "code_table_0292ba", 0x0292BAu, &code_table_0292ba_data, 4 },
	{ "spawned_object_default_flags", 0x029990u, &spawned_object_default_flags_data, 2 },
	{ "spawned_object_rest_y", 0x029992u, &spawned_object_rest_y_data, 2 },
	{ "code_table_029b1c", 0x029B1Cu, &code_table_029b1c_data, 4 },
	{ "scale_step_table_04133c", 0x04133Cu, &scale_step_table_04133c_data, 4 },
	{ "scenery_zoom_wobble_indexes", 0x041348u, &scenery_zoom_wobble_indexes_data, 1 },
	{ "code_table_0416ba", 0x0416BAu, &code_table_0416ba_data, 4 },
	{ "object_color_cycle_values", 0x04175Eu, &object_color_cycle_values_data, 1 },
	{ "part_group_y_offsets", 0x04246Cu, &part_group_y_offsets_data, 1 },
	{ "part_release_timer_reload_values", 0x0424B6u, &part_release_timer_reload_values_data, 1 },
	{ "child_script_table_0428a8", 0x0428A8u, &child_script_table_0428a8_data, 4 },
	{ "start_values_044a2e", 0x044A2Eu, &start_values_044a2e_data, 2 },
	{ "object_start_rest_y", 0x044A30u, &object_start_rest_y_data, 2 },
	{ "object_start_attack", 0x044A32u, &object_start_attack_data, 1 },
	{ "object_flags_and_contact_mask", 0x044AF6u, &object_flags_and_contact_mask_data, 2 },
	{ "table_setup_object_rest_y", 0x044AF8u, &table_setup_object_rest_y_data, 2 },
	{ "table_setup_object_attack", 0x044AFAu, &table_setup_object_attack_data, 1 },
	{ "projectile_flags_and_contact_mask", 0x044D3Au, &projectile_flags_and_contact_mask_data, 2 },
	{ "projectile_rest_y", 0x044D3Cu, &projectile_rest_y_data, 2 },
	{ "projectile_attack", 0x044D3Eu, &projectile_attack_data, 1 },
	{ "rider_physics_probe_x", 0x0459D6u, &rider_physics_probe_x_data, 2 },
	{ "rider_physics_probe_offsets", 0x0459D8u, &rider_physics_probe_offsets_data, 2 },
	{ "code_table_0459de", 0x0459DEu, &code_table_0459de_data, 4 },
	{ "enemy_spawn_position_offset", 0x047E52u, &enemy_spawn_position_offset_data, 2 },
	{ "enemy_spawn_y_offset", 0x047E54u, &enemy_spawn_y_offset_data, 2 },
	{ "rider_mount_point_offsets", 0x0483B4u, &rider_mount_point_offsets_data, 1 },
	{ "rider_mount_y_by_facing", 0x0483B5u, &rider_mount_y_by_facing_data, 1 },
	{ "rider_draw_order_by_facing", 0x0483D4u, &rider_draw_order_by_facing_data, 1 },
	{ "bit_masks_0489b2", 0x0489B2u, &bit_masks_0489b2_data, 2 },
	{ "rider_collision_probe_x", 0x04912Eu, &rider_collision_probe_x_data, 2 },
	{ "rider_collision_probe_offsets", 0x049130u, &rider_collision_probe_offsets_data, 2 },
	{ "code_table_049136", 0x049136u, &code_table_049136_data, 4 },
	{ "rider_flicker_bit_pattern", 0x04AC88u, &rider_flicker_bit_pattern_data, 2 },
	{ "enemy_action_probe_x", 0x04AFBEu, &enemy_action_probe_x_data, 2 },
	{ "enemy_action_probe_offsets", 0x04AFC0u, &enemy_action_probe_offsets_data, 2 },
	{ "code_table_04afc6", 0x04AFC6u, &code_table_04afc6_data, 4 },
	{ "explosion_flicker_bit_pattern", 0x04B612u, &explosion_flicker_bit_pattern_data, 2 },
	{ "rider_state_probe_x", 0x04B8C0u, &rider_state_probe_x_data, 2 },
	{ "rider_state_probe_offsets", 0x04B8C2u, &rider_state_probe_offsets_data, 2 },
	{ "code_table_04b8c8", 0x04B8C8u, &code_table_04b8c8_data, 4 },
	{ "rider_random_aim_angles", 0x04D296u, &rider_random_aim_angles_data, 1 },
	{ "platform_contact_flicker_bit_pattern", 0x04D71Cu, &platform_contact_flicker_bit_pattern_data, 2 },
	{ "code_table_04e1fa", 0x04E1FAu, &code_table_04e1fa_data, 4 },
	{ "camera_rate_step_by_axis", 0x04E430u, &camera_rate_step_by_axis_data, 2 },
	{ "camera_rate_targets", 0x04E432u, &camera_rate_targets_data, 2 },
	{ "code_table_04e5ce", 0x04E5CEu, &code_table_04e5ce_data, 4 },
	{ "player_rider_slot_spawn_records", 0x04FF14u, &player_rider_slot_spawn_records_data, 4 },
	{ "code_table_04ff78", 0x04FF78u, &code_table_04ff78_data, 4 },
	{ "code_table_0515e4", 0x0515E4u, &code_table_0515e4_data, 4 },
	{ "player_phase_angle_poses", 0x053E22u, &player_phase_angle_poses_data, 4 },
	{ "horse_rider_substate_handlers", 0x053EC4u, &horse_rider_substate_handlers_data, 4 },
	{ "player_first_group_angle_poses", 0x0546F8u, &player_first_group_angle_poses_data, 4 },
	{ "code_table_055418", 0x055418u, &code_table_055418_data, 4 },
	{ "code_table_0558f2", 0x0558F2u, &code_table_0558f2_data, 4 },
	{ "animation_pairs_055b30", 0x055B30u, &animation_pairs_055b30_data, 4 },
	{ "player_rider_direction_sprites", 0x055B8Cu, &player_rider_direction_sprites_data, 4 },
	{ "code_table_056564", 0x056564u, &code_table_056564_data, 4 },
	{ "code_table_0569fa", 0x0569FAu, &code_table_0569fa_data, 4 },
	{ "player_rider_goal_x_by_kind", 0x057D6Au, &player_rider_goal_x_by_kind_data, 2 },
	{ "player_rider_map_x_by_kind", 0x057E4Eu, &player_rider_map_x_by_kind_data, 2 },
	{ "code_table_05846a", 0x05846Au, &code_table_05846a_data, 4 },
	{ "horse_x_tables", 0x05866Cu, &horse_x_tables_data, 4 },
	{ "rider_spawn_x_by_kind", 0x0586B4u, &rider_spawn_x_by_kind_data, 2 },
	{ "player_shot_part_poses", 0x058F9Au, &player_shot_part_poses_data, 10 },
	{ "player_shot_part_nudges", 0x058FEAu, &player_shot_part_nudges_data, 4 },
	{ "player_shot_part_spreads", 0x05900Au, &player_shot_part_spreads_data, 4 },
	{ "palette_banks_05c358", 0x05C358u, &palette_banks_05c358_data, 4 },
	{ "code_table_05d124", 0x05D124u, &code_table_05d124_data, 4 },
	{ "character_select_confirm_sounds", 0x05D1ECu, &character_select_confirm_sounds_data, 2 },
	{ "full_screen_tile_map_destination", 0x05D4FEu, &full_screen_tile_map_destination_data, 4 },
	{ "metatile_attributes_05e1da", 0x05E1DAu, &metatile_attributes_05e1da_data, 1 },
	{ "attribute_words_05e9da", 0x05E9DAu, &attribute_words_05e9da_data, 2 },
	{ "sprite_stream_table_0673a4", 0x0673A4u, &sprite_stream_table_0673a4_data, 4 },
	{ "player_records", 0x06797Eu, &player_records_data, 4 },
	{ "mounted_player_x_by_kind", 0x067A06u, &mounted_player_x_by_kind_data, 2 },
	{ "mounted_player_y_by_kind", 0x067A08u, &mounted_player_y_by_kind_data, 2 },
	{ "horse_goal_tables", 0x067A16u, &horse_goal_tables_data, 4 },
	{ "horse_y_tables", 0x067A76u, &horse_y_tables_data, 4 },
	{ "mounted_player_rest_y_by_kind", 0x0682D6u, &mounted_player_rest_y_by_kind_data, 2 },
	{ "stage_direction_table_pointers", 0x06831Eu, &stage_direction_table_pointers_data, 4 },
	{ "palette_table_06d6c0", 0x06D6C0u, &palette_table_06d6c0_data, 4 },
};

const size_t game_table_count = 254;
