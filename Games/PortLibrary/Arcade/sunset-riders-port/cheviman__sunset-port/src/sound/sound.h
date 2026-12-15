/**
 *    Name:        sound.h
 *    Description: the sound program's ports, variables, tables, structures and functions
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the Z80 sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#ifndef SSRIDERS_SOUND_H
#define SSRIDERS_SOUND_H

#include "sound/support.h"

/* registers the whole program keeps (sound_symbols.txt's register lines; defined in tables.c) */
extern uint16_t bc_alt;
extern uint16_t de_alt;
extern uint16_t hl_alt;
extern uint8_t a_alt;

/* the sound program's variables and channel records, in the Z80's RAM (F000-F7FF) */
#define FM_0 0xF000u
#define FM_1 0xF080u
#define FM_2 0xF100u
#define FM_3 0xF180u
#define FM_4 0xF200u
#define FM_5 0xF280u
#define FM_6 0xF300u
#define FM_7 0xF380u
#define PCM_0 0xF400u
#define PCM_1 0xF480u
#define PCM_2 0xF500u
#define PCM_3 0xF580u
#define PCM_SOUND_CHANNEL 0xF600u
#define unk_F000_ADDRESS 0xF000u
#define unk_F000 SOUND_RAM16(unk_F000_ADDRESS)
#define unk_F002_ADDRESS 0xF002u
#define unk_F002 SOUND_RAM8(unk_F002_ADDRESS)
#define unk_F008_ADDRESS 0xF008u
#define unk_F008 SOUND_RAM8(unk_F008_ADDRESS)
#define unk_F009_ADDRESS 0xF009u
#define unk_F009 SOUND_RAM8(unk_F009_ADDRESS)
#define unk_F00A_ADDRESS 0xF00Au
#define unk_F00A SOUND_RAM8(unk_F00A_ADDRESS)
#define unk_F00B_ADDRESS 0xF00Bu
#define unk_F00B SOUND_RAM8(unk_F00B_ADDRESS)
#define unk_F080_ADDRESS 0xF080u
#define unk_F080 SOUND_RAM16(unk_F080_ADDRESS)
#define unk_F088_ADDRESS 0xF088u
#define unk_F088 SOUND_RAM8(unk_F088_ADDRESS)
#define unk_F089_ADDRESS 0xF089u
#define unk_F089 SOUND_RAM8(unk_F089_ADDRESS)
#define unk_F08A_ADDRESS 0xF08Au
#define unk_F08A SOUND_RAM8(unk_F08A_ADDRESS)
#define unk_F08B_ADDRESS 0xF08Bu
#define unk_F08B SOUND_RAM8(unk_F08B_ADDRESS)
#define unk_F100_ADDRESS 0xF100u
#define unk_F100 SOUND_RAM16(unk_F100_ADDRESS)
#define unk_F108_ADDRESS 0xF108u
#define unk_F108 SOUND_RAM8(unk_F108_ADDRESS)
#define unk_F109_ADDRESS 0xF109u
#define unk_F109 SOUND_RAM8(unk_F109_ADDRESS)
#define unk_F10A_ADDRESS 0xF10Au
#define unk_F10A SOUND_RAM8(unk_F10A_ADDRESS)
#define unk_F10B_ADDRESS 0xF10Bu
#define unk_F10B SOUND_RAM8(unk_F10B_ADDRESS)
#define unk_F180_ADDRESS 0xF180u
#define unk_F180 SOUND_RAM16(unk_F180_ADDRESS)
#define unk_F188_ADDRESS 0xF188u
#define unk_F188 SOUND_RAM8(unk_F188_ADDRESS)
#define unk_F189_ADDRESS 0xF189u
#define unk_F189 SOUND_RAM8(unk_F189_ADDRESS)
#define unk_F18A_ADDRESS 0xF18Au
#define unk_F18A SOUND_RAM8(unk_F18A_ADDRESS)
#define unk_F18B_ADDRESS 0xF18Bu
#define unk_F18B SOUND_RAM8(unk_F18B_ADDRESS)
#define unk_F200_ADDRESS 0xF200u
#define unk_F200 SOUND_RAM16(unk_F200_ADDRESS)
#define unk_F208_ADDRESS 0xF208u
#define unk_F208 SOUND_RAM8(unk_F208_ADDRESS)
#define unk_F209_ADDRESS 0xF209u
#define unk_F209 SOUND_RAM8(unk_F209_ADDRESS)
#define unk_F20A_ADDRESS 0xF20Au
#define unk_F20A SOUND_RAM8(unk_F20A_ADDRESS)
#define unk_F20B_ADDRESS 0xF20Bu
#define unk_F20B SOUND_RAM8(unk_F20B_ADDRESS)
#define unk_F280_ADDRESS 0xF280u
#define unk_F280 SOUND_RAM16(unk_F280_ADDRESS)
#define unk_F288_ADDRESS 0xF288u
#define unk_F288 SOUND_RAM8(unk_F288_ADDRESS)
#define unk_F289_ADDRESS 0xF289u
#define unk_F289 SOUND_RAM8(unk_F289_ADDRESS)
#define unk_F28A_ADDRESS 0xF28Au
#define unk_F28A SOUND_RAM8(unk_F28A_ADDRESS)
#define unk_F28B_ADDRESS 0xF28Bu
#define unk_F28B SOUND_RAM8(unk_F28B_ADDRESS)
#define unk_F300_ADDRESS 0xF300u
#define unk_F300 SOUND_RAM8(unk_F300_ADDRESS)
#define unk_F301_ADDRESS 0xF301u
#define unk_F301 SOUND_RAM8(unk_F301_ADDRESS)
#define unk_F308_ADDRESS 0xF308u
#define unk_F308 SOUND_RAM8(unk_F308_ADDRESS)
#define unk_F309_ADDRESS 0xF309u
#define unk_F309 SOUND_RAM8(unk_F309_ADDRESS)
#define unk_F30A_ADDRESS 0xF30Au
#define unk_F30A SOUND_RAM8(unk_F30A_ADDRESS)
#define unk_F30B_ADDRESS 0xF30Bu
#define unk_F30B SOUND_RAM8(unk_F30B_ADDRESS)
#define unk_F380_ADDRESS 0xF380u
#define unk_F380 SOUND_RAM8(unk_F380_ADDRESS)
#define unk_F381_ADDRESS 0xF381u
#define unk_F381 SOUND_RAM8(unk_F381_ADDRESS)
#define unk_F388_ADDRESS 0xF388u
#define unk_F388 SOUND_RAM8(unk_F388_ADDRESS)
#define unk_F389_ADDRESS 0xF389u
#define unk_F389 SOUND_RAM8(unk_F389_ADDRESS)
#define unk_F38A_ADDRESS 0xF38Au
#define unk_F38A SOUND_RAM8(unk_F38A_ADDRESS)
#define unk_F38B_ADDRESS 0xF38Bu
#define unk_F38B SOUND_RAM8(unk_F38B_ADDRESS)
#define unk_F400_ADDRESS 0xF400u
#define unk_F400 SOUND_RAM16(unk_F400_ADDRESS)
#define unk_F480_ADDRESS 0xF480u
#define unk_F480 SOUND_RAM16(unk_F480_ADDRESS)
#define unk_F500_ADDRESS 0xF500u
#define unk_F500 SOUND_RAM16(unk_F500_ADDRESS)
#define unk_F502_ADDRESS 0xF502u
#define unk_F502 SOUND_RAM8(unk_F502_ADDRESS)
#define unk_F580_ADDRESS 0xF580u
#define unk_F580 SOUND_RAM8(unk_F580_ADDRESS)
#define unk_F581_ADDRESS 0xF581u
#define unk_F581 SOUND_RAM8(unk_F581_ADDRESS)
#define unk_F582_ADDRESS 0xF582u
#define unk_F582 SOUND_RAM8(unk_F582_ADDRESS)
#define unk_F600_ADDRESS 0xF600u
#define unk_F600 SOUND_RAM8(unk_F600_ADDRESS)
#define unk_F601_ADDRESS 0xF601u
#define unk_F601 SOUND_RAM8(unk_F601_ADDRESS)
#define global_transpose_ADDRESS 0xF680u
#define global_transpose SOUND_RAM8(global_transpose_ADDRESS)
#define tempo_divider_reload_ADDRESS 0xF681u
#define tempo_divider_reload SOUND_RAM8(tempo_divider_reload_ADDRESS)
#define tempo_divider_counter_ADDRESS 0xF682u
#define tempo_divider_counter SOUND_RAM8(tempo_divider_counter_ADDRESS)
#define current_channel_index_ADDRESS 0xF683u
#define current_channel_index SOUND_RAM8(current_channel_index_ADDRESS)
#define current_voice_mask_ADDRESS 0xF684u
#define current_voice_mask SOUND_RAM8(current_voice_mask_ADDRESS)
#define received_command_ADDRESS 0xF685u
#define received_command SOUND_RAM8(received_command_ADDRESS)
#define voice_key_and_reverse_copy_ADDRESS 0xF687u
#define voice_key_and_reverse_copy SOUND_RAM8(voice_key_and_reverse_copy_ADDRESS)
#define voice_loop_and_adpcm_copy_ADDRESS 0xF688u
#define voice_loop_and_adpcm_copy SOUND_RAM8(voice_loop_and_adpcm_copy_ADDRESS)
#define random_bytes_pointer_ADDRESS 0xF68Bu
#define random_bytes_pointer SOUND_RAM16(random_bytes_pointer_ADDRESS)
#define repeat_lockout_counter_ADDRESS 0xF68Du
#define repeat_lockout_counter SOUND_RAM8(repeat_lockout_counter_ADDRESS)
#define stereo_panning_enabled_ADDRESS 0xF68Eu
#define stereo_panning_enabled SOUND_RAM8(stereo_panning_enabled_ADDRESS)
#define fm_level_offset_ADDRESS 0xF68Fu
#define fm_level_offset SOUND_RAM8(fm_level_offset_ADDRESS)
#define fm_level_offset_sign_ADDRESS 0xF690u
#define fm_level_offset_sign SOUND_RAM8(fm_level_offset_sign_ADDRESS)
#define pcm_volume_offset_low_ADDRESS 0xF691u
#define pcm_volume_offset_low SOUND_RAM8(pcm_volume_offset_low_ADDRESS)
#define pcm_volume_offset_high_ADDRESS 0xF692u
#define pcm_volume_offset_high SOUND_RAM8(pcm_volume_offset_high_ADDRESS)
#define fade_unused_flag_before_ADDRESS 0xF693u
#define fade_unused_flag_before SOUND_RAM8(fade_unused_flag_before_ADDRESS)
#define fade_step_countdown_ADDRESS 0xF694u
#define fade_step_countdown SOUND_RAM8(fade_step_countdown_ADDRESS)
#define fade_unused_flag_after_ADDRESS 0xF695u
#define fade_unused_flag_after SOUND_RAM8(fade_unused_flag_after_ADDRESS)
#define fm_fade_attenuation_ADDRESS 0xF696u
#define fm_fade_attenuation SOUND_RAM8(fm_fade_attenuation_ADDRESS)
#define fade_step_count_ADDRESS 0xF697u
#define fade_step_count SOUND_RAM8(fade_step_count_ADDRESS)
#define first_command_at_reset_ADDRESS 0xF698u
#define first_command_at_reset SOUND_RAM8(first_command_at_reset_ADDRESS)
#define tempo_skip_flag_ADDRESS 0xF699u
#define tempo_skip_flag SOUND_RAM8(tempo_skip_flag_ADDRESS)
#define fast_fade_flag_ADDRESS 0xF69Au
#define fast_fade_flag SOUND_RAM8(fast_fade_flag_ADDRESS)
#define nmi_arm_request_ADDRESS 0xF69Cu
#define nmi_arm_request SOUND_RAM8(nmi_arm_request_ADDRESS)

/* data in the program ROM the code reads, which the game loads from its assets */
#define command_kinds_ADDRESS 0x111Bu
#define rom_161C_ADDRESS 0x161Cu
extern const void *rom_161C_data;
#define rom_161C ((const uint8_t *)rom_161C_data)
#define key_codes_ADDRESS 0x161Eu
extern const void *key_codes_data;
#define key_codes ((const uint8_t *)key_codes_data)
#define volume_steps_ADDRESS 0x1697u
extern const void *volume_steps_data;
#define volume_steps ((const uint8_t *)volume_steps_data)
#define octave_steps_ADDRESS 0x195Du
extern const void *octave_steps_data;
#define octave_steps ((const uint8_t *)octave_steps_data)
#define carrier_masks_ADDRESS 0x1B5Fu
extern const void *carrier_masks_data;
#define carrier_masks ((const uint8_t *)carrier_masks_data)
#define track_commands_2_ADDRESS 0x1C05u
extern const void *track_commands_2_data;
#define track_commands_2 ((const uint16_t *)track_commands_2_data)
#define track_commands_ADDRESS 0x2417u
extern const void *track_commands_data;
#define track_commands ((const uint16_t *)track_commands_data)
#define effect_carrier_masks_ADDRESS 0x251Bu
extern const void *effect_carrier_masks_data;
#define effect_carrier_masks ((const uint8_t *)effect_carrier_masks_data)
#define fm_voice_pointers_ADDRESS 0x25BBu
extern const void *fm_voice_pointers_data;
#define fm_voice_pointers ((const uint16_t *)fm_voice_pointers_data)
#define pcm_pitches_ADDRESS 0x460Fu
extern const void *pcm_pitches_data;
#define pcm_pitches ((const uint16_t *)pcm_pitches_data)
#define pcm_volume_steps_ADDRESS 0x482Cu
extern const void *pcm_volume_steps_data;
#define pcm_volume_steps ((const uint8_t *)pcm_volume_steps_data)
#define track_commands_3_ADDRESS 0x4C33u
extern const void *track_commands_3_data;
#define track_commands_3 ((const uint16_t *)track_commands_3_data)
#define pcm_sample_pointers_ADDRESS 0x4FD3u
extern const void *pcm_sample_pointers_data;
#define pcm_sample_pointers ((const uint16_t *)pcm_sample_pointers_data)
#define pcm_drum_kits_ADDRESS 0x503Fu
extern const void *pcm_drum_kits_data;
#define pcm_drum_kits ((const uint16_t *)pcm_drum_kits_data)
#define fm_shapes_ADDRESS 0x55B9u
extern const void *fm_shapes_data;
#define fm_shapes ((const uint16_t *)fm_shapes_data)
#define pcm_shapes_60_ADDRESS 0x55D9u
extern const void *pcm_shapes_60_data;
#define pcm_shapes_60 ((const uint16_t *)pcm_shapes_60_data)
#define pcm_shapes_5e_ADDRESS 0x55F9u
extern const void *pcm_shapes_5e_data;
#define pcm_shapes_5e ((const uint16_t *)pcm_shapes_5e_data)
#define pcm_shapes_62_ADDRESS 0x5603u
extern const void *pcm_shapes_62_data;
#define pcm_shapes_62 ((const uint16_t *)pcm_shapes_62_data)
#define song_pointers_ADDRESS 0x5735u
extern const void *song_pointers_data;
#define song_pointers ((const uint16_t *)song_pointers_data)
#define effect_pointers_ADDRESS 0x594Au
extern const void *effect_pointers_data;
#define effect_pointers ((const uint16_t *)effect_pointers_data)
#define effect_fm_voice_pointers_ADDRESS 0x6531u
extern const void *effect_fm_voice_pointers_data;
#define effect_fm_voice_pointers ((const uint16_t *)effect_fm_voice_pointers_data)

/* the board's registers on the Z80's bus: the YM2151, the K053260 with the ports between the two
   CPUs, and FC00 (the NMI's arming) */
#define FM_F800 0xF800u
#define PCM_FA00 0xFA00u
#define PCM_FA02 0xFA02u
#define PCM_FA03 0xFA03u
#define PCM_FA0C 0xFA0Cu
#define PCM_FA0D 0xFA0Du
#define PCM_FA0E 0xFA0Eu
#define PCM_FA28 0xFA28u
#define PCM_FA29 0xFA29u
#define PCM_FA2A 0xFA2Au
#define PCM_FA2E 0xFA2Eu
#define PCM_FA2F 0xFA2Fu
#define NMI_ARM_FC00 0xFC00u

/* data in the program ROM sound_symbols.txt labels */
#define random_bytes_ADDRESS 0x093Cu
#define pcm_drums_0_ADDRESS 0x5045u
#define pcm_drums_1_ADDRESS 0x505Fu
#define unused_effect_track_5c03_ADDRESS 0x5C03u
#define unused_effect_track_5cae_ADDRESS 0x5CAEu
#define unused_effect_track_5cbb_ADDRESS 0x5CBBu
#define unused_effect_track_5cc8_ADDRESS 0x5CC8u
#define unused_effect_track_5cd5_ADDRESS 0x5CD5u
#define unused_effect_track_5d25_ADDRESS 0x5D25u
#define unused_effect_track_5d42_ADDRESS 0x5D42u
#define unused_effect_track_5d53_ADDRESS 0x5D53u
#define unused_effect_track_5d70_ADDRESS 0x5D70u
#define unused_effect_track_5da9_ADDRESS 0x5DA9u
#define unused_effect_track_5dac_ADDRESS 0x5DACu
#define unused_effect_track_5ebb_ADDRESS 0x5EBBu
#define unused_effect_track_5ecf_ADDRESS 0x5ECFu
#define unused_effect_track_615d_ADDRESS 0x615Du
#define unused_effect_track_6209_ADDRESS 0x6209u
#define unused_effect_track_622c_ADDRESS 0x622Cu
#define unused_effect_track_634e_ADDRESS 0x634Eu
#define unused_effect_track_6440_ADDRESS 0x6440u
#define unused_effect_track_6451_ADDRESS 0x6451u
#define unused_effect_track_6462_ADDRESS 0x6462u
#define unused_effect_track_647c_ADDRESS 0x647Cu
#define unused_effect_track_6497_ADDRESS 0x6497u
#define unused_effect_track_64e6_ADDRESS 0x64E6u
#define unused_effect_track_6515_ADDRESS 0x6515u
#define song_00_pcm_1_unreached_end_ADDRESS 0x765Cu
#define song_02_pcm_1_unreached_end_ADDRESS 0x854Bu
#define song_04_pcm_0_unreached_notes_ADDRESS 0xACB2u

/* the sound program's structures in the shared RAM */
#pragma pack(push, 1)
struct channel
{
	uint8_t priority;
	uint8_t sound;
	uint8_t flags;
	union
	{
		struct
		{
			uint8_t stretch_period;
			uint16_t wait;
			uint16_t track;
			uint8_t m1_release;
			uint8_t c1_release;
			uint8_t m2_release;
			uint8_t c2_release;
			uint8_t shape_loop_start;
			uint8_t shape_loop_count;
			uint8_t lfo_sensitivity;
			uint8_t lfo_ramp_timer;
			uint8_t shape_timer;
			uint8_t shape_index;
			uint8_t shape_delay;
			uint8_t shape_delay_timer;
			uint8_t lfo_delay;
			uint8_t lfo_delay_timer;
			uint8_t octave;
			uint8_t transposition;
			uint8_t sweep_pitch;
			uint16_t detune;
			uint16_t note_pitch;
			uint8_t shape_number;
			uint8_t glide_rate;
			uint16_t glide_pitch;
			uint16_t shape_offset;
			uint16_t pitch;
			uint8_t volume;
			uint8_t dynamic;
			uint8_t sweep_volume;
			uint8_t connection;
			uint8_t c2_total_level;
			uint8_t c1_total_level;
			uint8_t m2_total_level;
			uint8_t m1_total_level;
			uint8_t dynamic_scale;
			uint8_t sweep_count;
			uint16_t repeat_start;
			uint16_t repeat_2_start;
			uint16_t call_return;
			uint16_t call_2_return;
			uint8_t segment_pass;
			uint8_t length_base;
			uint8_t saved_unit;
			uint8_t lfo_ramp_period;
			uint8_t stretch_timer;
			uint8_t gate;
			uint8_t length_unit;
			uint8_t sweep_pitch_step;
			uint8_t sweep_volume_step;
			uint8_t sweep_period;
			uint8_t sweep_timer;
			uint16_t sweep_return;
			uint8_t repeat_count;
			uint8_t repeat_2_count;
			uint16_t segment_start;
			uint16_t segment_end;
			uint16_t gate_ticks;
			uint8_t shape_depth;
			uint16_t shape;
			uint8_t shape_period;
			uint8_t grace_ticks;
			uint8_t glide_active;
			uint16_t unk_52;
			uint16_t unk_54;
			uint8_t unk_56;
			uint8_t unk_57;
			uint8_t unk_58;
			uint16_t unk_59;
			uint16_t unk_5B;
			uint8_t unk_5D;
			uint16_t unk_5E;
			uint16_t unk_60;
			uint16_t unk_62;
			uint8_t unk_64;
			uint8_t unk_65;
			uint8_t unk_66;
			uint8_t unk_67;
			uint8_t unk_68;
			uint8_t track_pan;
			uint8_t pad_6A[0x16];
		};
		struct
		{
			uint8_t priority_step;
			uint8_t tick_period;
			uint8_t tick_timer;
			uint8_t pad_06[0x2];
			uint16_t base_pitch;
			uint8_t shape_loop_start;
			uint8_t shape_loop_count;
			uint8_t lfo_sensitivity;
			uint8_t random_timer;
			uint8_t slide_timer;
			uint8_t shape_timer;
			uint8_t lfo_ramp_timer;
			uint8_t shape_index;
			uint8_t shape_delay;
			uint8_t shape_delay_timer;
			uint8_t lfo_delay;
			uint8_t lfo_delay_timer;
			uint16_t detune;
			uint16_t sweep_pitch;
			uint16_t note_pitch;
			uint8_t slide_period;
			uint16_t slide_offset;
			uint8_t shape_number;
			uint16_t shape_offset;
			uint8_t random_period;
			uint16_t random_offset;
			uint8_t glide_rate;
			uint16_t pitch;
			uint16_t key_pitch;
			uint8_t fade_step;
			uint8_t fade;
			uint8_t volume;
			uint8_t sweep_volume;
			uint8_t dynamic;
			uint8_t connection;
			uint8_t c2_total_level;
			uint8_t c1_total_level;
			uint8_t m2_total_level;
			uint8_t m1_total_level;
			uint8_t dynamic_scale;
			uint16_t repeat_start;
			uint16_t repeat_2_start;
			uint16_t call_return;
			uint16_t call_2_return;
			uint8_t segment_pass;
			uint8_t sweep_count;
			uint8_t fade_timer;
			uint8_t m1_release;
			uint8_t c1_release;
			uint8_t m2_release;
			uint8_t c2_release;
			uint8_t shape_period;
			uint16_t shape;
			uint8_t shape_depth;
			uint16_t random_mask;
			uint16_t random_base;
			uint16_t slide_step;
			uint8_t fade_period;
			uint8_t lfo_ramp_period;
			uint8_t sweep_timer;
			uint8_t sweep_period;
			uint16_t sweep_pitch_step;
			uint8_t sweep_volume_step;
			uint16_t sweep_return;
			uint8_t repeat_count;
			uint8_t repeat_2_count;
			uint16_t segment_start;
			uint16_t segment_end;
			uint8_t glide_active;
		} fm_effect;
		struct
		{
			uint8_t pad_03[0x5];
			uint8_t volume_shape_loop_start;
			uint8_t volume_shape_loop_count;
			uint8_t pitch_shape_loop_start;
			uint8_t pitch_shape_loop_count;
			uint8_t pan_shape_loop_start;
			uint8_t pan_shape_loop_count;
			uint8_t volume_shape_timer;
			uint8_t pitch_shape_timer;
			uint8_t pan_shape_timer;
			uint8_t pad_11[0x1];
			uint8_t release_timer;
			uint8_t volume_shape_index;
			uint8_t pitch_shape_index;
			uint8_t pan_shape_index;
			uint8_t pitch_shape_delay;
			uint8_t pitch_shape_delay_timer;
			uint8_t octave;
			uint8_t transposition;
			uint8_t sweep_pitch;
			uint16_t detune;
			uint16_t note_pitch;
			uint8_t glide_rate;
			uint16_t glide_pitch;
			uint8_t pitch_shape_number;
			uint16_t pitch_shape_offset;
			uint16_t pitch;
			uint8_t level;
			uint8_t volume;
			uint8_t dynamic;
			uint16_t sweep_volume;
			uint8_t unused_attenuation;
			uint8_t release_level;
			uint8_t pan;
			uint8_t sample_flags;
			uint16_t length;
			uint16_t start;
			uint8_t bank;
			uint16_t loop_length;
			uint16_t loop_start;
			uint16_t repeat_start;
			uint16_t repeat_2_start;
			uint8_t call_return_high;
			uint8_t call_return_low;
			uint16_t call_2_return;
			uint8_t segment_pass;
			uint8_t sweep_count;
			uint8_t dynamic_scale;
			uint8_t length_base;
			uint8_t saved_unit;
			uint8_t stretch_timer;
			uint16_t unreached_end;
			uint8_t pitch_shape_period;
			uint8_t pitch_shape_depth;
			uint8_t repeat_count;
			uint8_t repeat_2_count;
			uint16_t segment_start;
			uint16_t segment_end;
			uint8_t sweep_pitch_step;
			uint16_t sweep_volume_step;
			uint16_t sweep_return;
			uint8_t sweep_timer;
			uint8_t sweep_period;
			uint8_t hold;
			uint16_t hold_ticks;
			uint8_t volume_shape_period;
			uint8_t release_period;
			uint8_t release_step;
			uint16_t volume_shape;
			uint16_t pitch_shape;
			uint16_t pan_shape;
			uint8_t length_unit;
			uint8_t pan_shape_period;
			uint8_t grace_ticks;
			uint8_t saved_level;
			uint8_t glide_active;
		} pcm;
		struct
		{
			uint8_t priority_step;
			uint8_t pad_04[0x2];
			uint16_t record;
			uint8_t volume_shape_loop_start;
			uint8_t volume_shape_loop_count;
			uint8_t pitch_shape_loop_start;
			uint8_t pitch_shape_loop_count;
			uint8_t pan_shape_loop_start;
			uint8_t pan_shape_loop_count;
			uint8_t volume_shape_timer;
			uint8_t pitch_shape_timer;
			uint8_t pan_shape_timer;
			uint8_t pad_11[0x1];
			uint8_t release_timer;
			uint8_t volume_shape_index;
			uint8_t pitch_shape_index;
			uint8_t pan_shape_index;
			uint8_t pitch_shape_delay;
			uint8_t pitch_shape_delay_timer;
			uint8_t octave;
			uint8_t transposition;
			uint8_t sweep_pitch;
			uint16_t detune;
			uint16_t note_pitch;
			uint8_t glide_rate;
			uint16_t glide_pitch;
			uint8_t pitch_shape_number;
			uint16_t pitch_shape_offset;
			uint16_t pitch;
			uint8_t level;
			uint8_t volume;
			uint8_t dynamic;
			uint16_t sweep_volume;
			uint8_t unused_attenuation;
			uint8_t release_level;
			uint8_t pan;
			uint8_t sample_flags;
			uint16_t length;
			uint16_t start;
			uint8_t bank;
			uint16_t loop_length;
			uint16_t loop_start;
			uint16_t repeat_start;
			uint16_t repeat_2_start;
			uint8_t call_return_high;
			uint8_t call_return_low;
			uint16_t call_2_return;
			uint8_t segment_pass;
			uint8_t sweep_count;
			uint8_t dynamic_scale;
			uint8_t length_base;
			uint8_t saved_unit;
			uint8_t stretch_timer;
			uint16_t unreached_end;
			uint8_t pitch_shape_period;
			uint8_t pitch_shape_depth;
			uint8_t repeat_count;
			uint8_t repeat_2_count;
			uint16_t segment_start;
			uint16_t segment_end;
			uint8_t sweep_pitch_step;
			uint16_t sweep_volume_step;
			uint16_t sweep_return;
			uint8_t sweep_timer;
			uint8_t sweep_period;
			uint8_t hold;
			uint16_t hold_ticks;
			uint8_t volume_shape_period;
			uint8_t release_period;
			uint8_t release_step;
			uint16_t volume_shape;
			uint16_t pitch_shape;
			uint16_t pan_shape;
			uint8_t length_unit;
			uint8_t pan_shape_period;
			uint8_t grace_ticks;
			uint8_t saved_level;
			uint8_t glide_active;
		} pcm_sound;
	};
};

struct fm_voice
{
	uint8_t connection;
	uint8_t m1_detune_multiple;
	uint8_t m1_total_level;
	uint8_t m1_attack;
	uint8_t m1_decay_1;
	uint8_t m1_decay_2;
	uint8_t m1_release;
	uint8_t c1_detune_multiple;
	uint8_t c1_total_level;
	uint8_t c1_attack;
	uint8_t c1_decay_1;
	uint8_t c1_decay_2;
	uint8_t c1_release;
	uint8_t m2_detune_multiple;
	uint8_t m2_total_level;
	uint8_t m2_attack;
	uint8_t m2_decay_1;
	uint8_t m2_decay_2;
	uint8_t m2_release;
	uint8_t c2_detune_multiple;
	uint8_t c2_total_level;
	uint8_t c2_attack;
	uint8_t c2_decay_1;
	uint8_t c2_decay_2;
	uint8_t c2_release;
};

struct pcm_sample
{
	uint8_t flags;
	uint16_t length;
	uint16_t start;
	uint8_t bank;
	uint8_t volume;
	uint8_t hold;
	uint8_t release;
	uint8_t pan;
};

struct pcm_sound
{
	uint16_t pitch;
	uint8_t pitch_shape;
	uint8_t flags;
	uint16_t length;
	uint16_t start;
	uint8_t bank;
	uint8_t volume;
	uint16_t hold;
	uint8_t release;
	uint8_t pan;
};

#pragma pack(pop)

_Static_assert(sizeof(struct channel) == 0x80, "struct channel has the size of the game's blocks");
_Static_assert(sizeof(struct fm_voice) == 0x19, "struct fm_voice has the size of the program ROM's records");
_Static_assert(sizeof(struct pcm_sample) == 0xA, "struct pcm_sample has the size of the program ROM's records");
_Static_assert(sizeof(struct pcm_sound) == 0xE, "struct pcm_sound has the size of the program ROM's records");

#define CHANNEL(address) ((struct channel *)sound_ram_at(address))
#define FM_VOICE(address) ((const struct fm_voice *)sound_rom_at(address))
#define PCM_SAMPLE(address) ((const struct pcm_sample *)sound_rom_at(address))
#define PCM_SOUND(address) ((const struct pcm_sound *)sound_rom_at(address))
#define SHAPE(address) ((const uint8_t *)sound_rom_at(address))
#define FM_EFFECT_TRACK(address) ((const uint8_t *)sound_rom_at(address))
#define PCM_TRACK(address) ((const uint8_t *)sound_rom_at(address))
#define CHANNEL_ADDRESS(n) (0xF000u + (n) * 0x80u)    /* the 13 of them, from 0 */

/* chips.c: the YM2151's register writes, each after the chip's busy flag, and the voices' operators */
void write_when_ready(uint8_t register_value, uint16_t fm_address_port, uint16_t fm_data_port, uint8_t register_number);
void short_wait(void);
void write_register_fast_release(uint16_t fm_address_port, uint16_t fm_data_port, uint16_t *p_release_byte_pointer, uint8_t *p_register_number);
void write_fm_register(uint8_t register_value, uint16_t fm_address_port, uint16_t fm_data_port, uint8_t register_number);
uint16_t track_store_pair_after_run(uint16_t register_number_pair, uint16_t fm_address_port, uint8_t register_value);
void write_byte_when_ready(uint16_t fm_address_port, uint16_t fm_data_port, uint16_t *p_register_value, uint8_t *p_register_number);
void apply_next_voice_byte(uint16_t fm_address_port, uint16_t fm_data_port, uint16_t *p_voice_pointer, uint8_t *p_register_number);
uint8_t fm_voice_write_register(uint16_t voice_pointer, uint16_t fm_address_port, uint16_t fm_data_port, uint8_t register_number);
void advance_fm_voice_byte(uint16_t voice_pointer, uint16_t fm_address_port, uint16_t fm_data_port, uint8_t register_number);
uint8_t fm_chip_byte_write(uint16_t voice_pointer, uint16_t fm_address_port, uint16_t fm_data_port, uint8_t register_number);
void fm_voice_write_byte(uint16_t fm_address_port, uint16_t fm_data_port, uint16_t *p_voice_pointer, uint8_t *p_register_number);
void write_fm_chip_when_ready(uint16_t *p_channel_number_pair, uint16_t *p_track_word_pointer, uint16_t *p_release_byte_pointer, uint8_t *p_register_number);
void fm_write_when_ready(uint16_t fm_address_port, uint16_t fm_data_port, uint16_t *p_register_number_pair, uint8_t *p_release_byte);
uint8_t write_when_chip_ready(uint16_t fm_address_port, uint16_t fm_data_port, uint8_t register_number);
void wait_ready_and_write_value(uint8_t level_step, uint16_t fm_data_port, uint16_t *p_operator_level_pointer, uint8_t *p_register_number);
void fm_operator_level_step(uint16_t fm_data_port, uint16_t *p_operator_mask_and_level_step, uint16_t *p_operator_level_pointer, uint8_t *p_register_number);
uint16_t fm_write_register_and_clear(uint16_t operator_mask_and_level_step, uint16_t fm_data_port, uint8_t register_number);

/* commands.c: the 68000's sound commands: their dispatch and the starts of the music's and the effects' tracks */
void sound_command(uint8_t command, uint16_t *p_handed_back_pair, uint16_t *p_sound_entry, uint16_t *p_pcm_channel);
void silence_fm_channel(uint16_t channel_record, uint16_t *p_channel_and_sound, uint16_t *p_sound_entry);
uint16_t start_channel_track(uint8_t sound, uint16_t sound_entry, uint16_t channel, uint16_t channel_2);
void fm_effect_begin(uint16_t channel, uint16_t *p_step_and_priority, uint16_t *p_sound_entry, uint16_t *p_pcm_channel);
void pcm_sound_begin(uint16_t priority, uint16_t channel, uint16_t *p_sound_entry, uint16_t *p_channel_2);
void command_kind_plus_15(uint8_t register_value, uint16_t fm_address_port, uint16_t fm_data_port, uint8_t register_number);

/* main.c: the program's frame: the reset, the interrupts, sound_main and its main loop, the silence of every channel */
void sound_reset(void);
void BOARD_ORIGINAL(sound_reset)(void);
void sound_interrupt(void);
void sound_nmi(void);
void sound_main(uint16_t *p_stop_result_pair, uint16_t *p_fm_address_port);
void BOARD_ORIGINAL(sound_main)(uint16_t *p_stop_result_pair, uint16_t *p_fm_address_port);
void stop_everything(uint16_t *p_register_number_pair, uint16_t *p_fm_address_port);
uint16_t silence_all_channels(void);
void sound_main_loop(void);

/* music.c: the FM channels' tracks: their notes, commands, voices, volumes, pitch slides and random modulation */
uint16_t run_fm_channel(uint16_t fm_address_port, uint16_t channel, uint16_t channel_2, uint8_t fm_channel_number);
void copy_fm_voice_release_rates(uint8_t fm_channel_number, uint16_t fm_address_port, uint16_t fm_data_port, uint16_t channel_record);
void music_shape_step(uint16_t channel, uint16_t *p_shape_stepped, uint16_t *p_working_pitch, uint16_t *p_field_pointer);
void music_glide_start(uint16_t shape_stepped, uint16_t channel, uint8_t glide_fraction, uint16_t *p_working_pitch, uint16_t *p_field_pointer);
void music_glide(uint16_t channel, uint16_t *p_shape_stepped, uint16_t *p_working_pitch, uint16_t *p_field_pointer, uint8_t *p_glide_fraction);
void set_channel_operator_volume(uint16_t channel, uint8_t volume_update_flags, uint16_t *p_channel_flags_pair, uint16_t *p_fm_address_port, uint16_t *p_fm_data_port);
uint16_t load_fm_voice(uint16_t parked_register_pair, uint16_t track_pointer, uint16_t parked_data_port, uint16_t channel);
uint16_t fm_effect_run(uint16_t fm_address_port, uint16_t channel, uint16_t channel_2);
void fm_effect_slide_step(uint16_t channel, uint16_t *p_pitch, uint16_t *p_field_pointer);
void fm_effect_random_step(uint16_t channel, uint8_t random_timer, uint16_t *p_pitch, uint16_t *p_field_pointer);
void fm_effect_shape_step(uint16_t pitch_slide_offset, uint16_t channel, uint16_t *p_pitch, uint16_t *p_field_pointer);
void fm_effect_glide_start(uint16_t channel, uint8_t glide_fraction, uint16_t *p_pitch_random_offset, uint16_t *p_pitch, uint16_t *p_field_pointer);
void fm_effect_glide(uint16_t channel, uint8_t glide_fraction, uint16_t *p_pitch_random_offset, uint16_t *p_pitch, uint16_t *p_field_pointer);
void fm_effect_set_volume(uint16_t channel, uint8_t volume_flags, uint16_t *p_caller_pair, uint16_t *p_fm_address_port, uint16_t *p_fm_data_port);
void fm_effect_load_voice(uint16_t channel, uint16_t *p_command_table_offset, uint16_t *p_track_pointer, uint16_t *p_command_address);

/* pcm.c: the K053260's voices: their tracks, samples, and volume, pitch and pan shapes, and the PCM sound */
uint16_t pcm_voice_update(uint16_t held_pointer, uint16_t channel, uint16_t channel_2, uint16_t pcm_voice);
void pcm_key_on_with_end(uint16_t field_pointer, uint16_t channel_record, uint16_t pcm_voice);
void pcm_volume_shape_step(uint16_t channel, uint16_t *p_word, uint16_t *p_voice_pitch, uint16_t *p_field_pointer, uint8_t *p_volume_level);
void pcm_volume_shape_next(uint16_t channel, uint16_t *p_word, uint16_t *p_voice_pitch, uint16_t *p_shape_pointer, uint8_t *p_shape_index);
void pcm_volume_shape_read(uint16_t channel, uint16_t *p_word, uint16_t *p_voice_pitch, uint16_t *p_shape_pointer, uint8_t *p_shape_index);
void pcm_pitch_shape_step(uint16_t word, uint16_t channel, uint16_t *p_voice_pitch, uint16_t *p_field_pointer);
void pcm_pitch_shape_tick(uint16_t word, uint16_t channel, uint16_t *p_voice_pitch, uint16_t *p_field_pointer);
void pcm_pitch_shape_next(uint8_t shape_period, uint16_t channel, uint8_t pitch_shape_position, uint16_t *p_voice_pitch, uint16_t *p_shape_pointer);
void pcm_pitch_shape_read(uint8_t shape_period, uint16_t channel, uint8_t pitch_shape_position, uint16_t *p_voice_pitch, uint16_t *p_shape_pointer);
void pcm_glide_start(uint16_t channel, uint16_t *p_word, uint16_t *p_voice_pitch, uint16_t *p_field_pointer, uint8_t *p_glide_amount);
void pcm_glide(uint16_t channel, uint16_t *p_word, uint16_t *p_voice_pitch, uint16_t *p_field_pointer, uint8_t *p_glide_amount);
void pcm_pan_shape_step(uint16_t channel, uint16_t *p_held_word, uint16_t *p_held_pointer, uint16_t *p_held_cursor, uint8_t *p_pan);
void pcm_pan_shape_next(uint16_t channel, uint16_t *p_held_word, uint16_t *p_held_pointer, uint16_t *p_held_cursor, uint8_t *p_shape_index);
void pcm_pan_shape_read(uint16_t channel, uint16_t *p_held_word, uint16_t *p_held_pointer, uint16_t *p_shape_pointer, uint8_t *p_start_index);
void pcm_write_pan(uint16_t held_word, uint8_t pan, uint16_t *p_held_pointer, uint16_t *p_held_cursor);
void pcm_load_sample(uint16_t channel, uint16_t *p_held_word, uint16_t *p_track_pointer);
void pcm_sound_volume(uint16_t channel, uint16_t *p_held_word, uint16_t *p_held_pointer, uint16_t *p_held_cursor, uint8_t *p_incoming_volume);
void pcm_sound_run(uint16_t held_pointer, uint16_t channel, uint16_t channel_record, uint16_t pcm_voice_registers);
uint16_t pcm_sound_play(uint16_t held_pointer, uint16_t channel, uint16_t channel_record, uint16_t pcm_voice_registers);
uint16_t pcm_sound_start(uint16_t sound_record_pointer, uint16_t channel, uint16_t pcm_voice_registers);
uint16_t pcm_sound_update(uint16_t held_pointer, uint16_t channel, uint16_t channel_2, uint16_t pcm_voice_registers);
void pcm_sound_set_pitch_shape(uint16_t channel, uint8_t pitch_shape_number, uint16_t *p_held_word, uint16_t *p_held_pointer, uint16_t *p_held_cursor);
void pcm_sound_pitch_step(uint16_t channel, uint16_t pcm_voice_registers, uint16_t *p_held_word, uint16_t *p_held_pointer, uint16_t *p_held_cursor);
void pcm_sound_set_volume_shape(uint16_t channel, uint16_t *p_held_word, uint16_t *p_held_pointer, uint16_t *p_held_cursor, uint8_t *p_volume_shape_number);
void pcm_sound_set_pan_shape(uint16_t channel, uint16_t *p_held_word, uint16_t *p_held_pointer, uint16_t *p_held_cursor, uint8_t *p_pan_shape_number);
uint16_t pcm_sound_pan_step(uint16_t held_word, uint16_t held_pointer, uint16_t held_cursor, uint16_t channel, uint8_t pan);

#endif
