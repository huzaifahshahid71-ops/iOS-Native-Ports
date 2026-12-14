# Music, headphone 3D audio and the DualSense's speaker

## Soundtrack

Audio > Soundtrack > **Soundtrack** chooses what music plays. Only you hear it: online and in replays everyone keeps their own.

| Choice | What plays |
|---|---|
| The game's | the game's own tracks |
| Your music (the default) | a file in the `music` folder in the user folder plays in place of the track it is named after (`music/tracks.txt` lists the names: `BGM_STG1_NOK1.ogg` plays in Petalburg); the game's tracks everywhere else |
| The game's, shuffled | each room's music is another of the game's: field music for field music, battle music for battle music. Scenes, jingles and fanfares stay as they are |
| Yours and the game's, shuffled | the same, with the folder's files joining in: one named after a field or battle track as that kind, any other as field music (in `music/battle/`, as battle music) |

WAV files always play; OGG, MP3 and FLAC where the build has their decoders. A file loops at its LOOPSTART and LOOPLENGTH (or LOOPEND) tags, or a WAV's sampler loop, otherwise as a whole. Audio > Soundtrack > Music folder opens the folder and looks for files again.

The choice is kept in `settings.txt` as three settings, as before: `music_shuffle` (the shuffle), `custom_music` (your music) and `music_shuffle_custom` (the shuffle picks your files). With the shuffle and your music on but `music_shuffle_custom` off (an older settings file can have that), the row shows Yours and the game's, shuffled; your files then play only in place of the tracks they are named after, and the file stays as it is until the row is changed. Code: `port/settings/features/music.cpp`, `port/src/common/music_pc.c`.


### Paper Mario 64 and Super Paper Mario

With your own Paper Mario 64 ROM or Super Paper Mario disc linked, the music folder replaces their songs too, wherever Paper Cut plays them: their bosses' battles in Star Haven and the modes, the places' music with Soundtrack set to Paper Mario 64's or Super Paper Mario's, Star Haven's room, a Super Block's upgrade jingle. Name the file as below (any case, any of the formats above): `PM64_JR_TROOPA_BATTLE.ogg` plays for Jr. Troopa's fights, `SPM_FRACKTAIL_BATTLE.flac` for Fracktail's. Loops work as for the game's tracks (LOOPSTART with LOOPLENGTH or LOOPEND, or a WAV's sampler loop; else the whole file); a song that plays once (a jingle, a fanfare) plays the file once. Your file wins over the linked game's song, and over a file named after the game's own track it plays for (`BGM_CHUBOSS_BATTLE1.ogg`, the battle track the linked bosses use): a boss's own song is the more particular one. With no file for a song, the linked game's own plays, as before. Nothing is downloaded or comes with Paper Cut: the files are yours. Soundtrack set to The game's turns these off with the rest of your music, and these files never join the shuffle. `music/tracks.txt` lists every name (a `tracks.txt` written by an older Paper Cut gets them added at its end). The log says which file played and its loop: `[music] BGM_CHUBOSS_BATTLE1: your PM64_JR_TROOPA_BATTLE.ogg in place of Paper Mario 64's Jr. Troopa Battle (44100 Hz, its loop 88200 to 1323000)`.

Paper Mario 64 (73 songs). "Plays for": the bosses and places it is picked for, and the game's tracks it stands in for with Soundtrack set to Paper Mario 64's (by area, in about half the areas).

| File name | Song | Plays for |
|---|---|---|
| `PM64_TOAD_TOWN` | Toad Town | `BGM_STG0_GOR1` |
| `PM64_BATTLE` | Battle | the dojo's first two fights; `BGM_ZAKO_BATTLE1` |
| `PM64_SPECIAL_BATTLE` | Special Battle | Bowser's first PM64 fight; `BGM_KOBOSS_BATTLE1` |
| `PM64_JR_TROOPA_BATTLE` | Jr. Troopa Battle | Jr. Troopa's fights; `BGM_BOSS_STG5_SHIP1` |
| `PM64_FINAL_BOWSER_BATTLE` | Final Bowser Battle | Bowser's last PM64 fight; `BGM_BOSS_STG8_LAST_BOSS1`, `BGM_BOSS_STG8_LAST_BOSS2` |
| `PM64_GOOMBA_KING_BATTLE` | Goomba King Battle | `BGM_BOSS_STG3_GANCE1` |
| `PM64_KOOPA_BROS_BATTLE` | Koopa Bros. Battle | the Koopa Bros.' fight; `BGM_BOSS_STG3_CHAMP1` |
| `PM64_FAKE_BOWSER_BATTLE` | Fake Bowser Battle | `BGM_BOSS_STG4_FAKEMARIO1` |
| `PM64_TUTANKOOPA_BATTLE` | Tutankoopa Battle | Tutankoopa's fight; `BGM_BOSS_STG3_3WOMEN1` |
| `PM64_TUBBA_BLUBBA_BATTLE` | Tubba Blubba Battle | Tubba Blubba's fight; `BGM_BOSS_STG4_RUNPELL1` |
| `PM64_GENERAL_GUY_BATTLE` | General Guy Battle | General Guy's fight; `BGM_BOSS_STG3_3RDLEADER1` |
| `PM64_LAVA_PIRANHA_BATTLE` | Lava Piranha Battle | Lava Piranha's fight; `BGM_BOSS_STG1_GONBABA1`, `BGM_BOSS_STG8_3RDHEAD1` |
| `PM64_HUFF_N_PUFF_BATTLE` | Huff N. Puff Battle | Huff N. Puff's fight; `BGM_BOSS_STG6_GREAT_MOAMOA1` |
| `PM64_CRYSTAL_KING_BATTLE` | Crystal King Battle | the Crystal King's fight; `BGM_BOSS_STG5_KORTESS1` |
| `PM64_PLEASANT_PATH` | Pleasant Path | `BGM_STG1_HEI1`, `BGM_STGK_FIELD1`, `BGM_STGK_FIELD1_UP1`, `BGM_STGK_FIELD1_UP2` |
| `PM64_KOOPA_VILLAGE` | Koopa Village | `BGM_STG1_NOK1` |
| `PM64_KOOPA_BROS_FORTRESS` | Koopa Bros. Fortress | `BGM_STG1_GON1` |
| `PM64_DRY_DRY_OUTPOST` | Dry Dry Outpost | `BGM_STG6_HOM1`, `BGM_STGK_FIELD4`, `BGM_STGK_FIELD4_UP1` |
| `PM64_DRY_DRY_RUINS` | Dry Dry Ruins | `BGM_STG1_TORIDE1`, `BGM_STG5_DOU1` |
| `PM64_RUINS_BASEMENT` | Ruins Basement | `BGM_STG0_TIK2` |
| `PM64_FOREVER_FOREST` | Forever Forest | `BGM_STG2_WIN1`, `BGM_STG4_GRA1` |
| `PM64_BOOS_MANSION` | Boo's Mansion | `BGM_STG4_JIN1` |
| `PM64_GUSTY_GULCH` | Gusty Gulch | `BGM_STG4_USU1` |
| `PM64_SHY_GUYS_TOY_BOX` | Shy Guy's Toy Box | `BGM_STG3_URN1` |
| `PM64_TOY_BOX_TRAIN` | Toy Box Train | `BGM_STG3_TOU1` |
| `PM64_JADE_JUNGLE` | Jade Jungle | `BGM_STG5_MUJ1`, `BGM_STGK_FIELD3`, `BGM_STGK_FIELD3_UP1` |
| `PM64_DEEP_JUNGLE` | Deep Jungle | `BGM_STG2_MRI1` |
| `PM64_YOSHIS_VILLAGE` | Yoshi's Village | `BGM_STG2_MRI2` |
| `PM64_YOSHIS_PANIC` | Yoshi's Panic | `BGM_EVT_DANGER2` |
| `PM64_MASTER_BATTLE` | Master Battle | The Master's fights (the dojo); `BGM_BOSS_STG8_WITCH` |
| `PM64_FLOWER_FIELDS` | Flower Fields | `BGM_STG6_PIK1` |
| `PM64_SUN_TOWER` | Sun Tower | `BGM_STG6_PIK2` |
| `PM64_CRYSTAL_PALACE` | Crystal Palace | `BGM_STG7_DUN1` |
| `PM64_SHIVER_CITY` | Shiver City | `BGM_STG7_BOM1` |
| `PM64_PENGUIN_MYSTERY` | Penguin Mystery | `BGM_STG6_RSH3` |
| `PM64_STARBORN_VALLEY` | Starborn Valley | `BGM_STG6_EKI1` |
| `PM64_PEACHS_CASTLE_PARTY` | Peach's Castle Party | `BGM_ENDING1` |
| `PM64_CHAPTER_END` | Chapter End | `BGM_EVT_STAGE_CLEAR1`, `BGM_FF_GET_STARSTONE1`, `BGM_FF_KUPPA_GOAL1` |
| `PM64_CHAPTER_START` | Chapter Start | `BGM_FF_STG_START1` |
| `PM64_ITEM_UPGRADE` | Item Upgrade | a Super Block's upgrade |
| `PM64_KAMMY_KOOPA` | Kammy Koopa | `BGM_EVT_WITCH1` |
| `PM64_TOAD_TOWN_TUNNELS` | Toad Town Tunnels | `BGM_STG0_TIK1` |
| `PM64_MINIBOSS_BATTLE` | Miniboss Battle | `BGM_CHUBOSS_BATTLE1` |
| `PM64_CLUB_64` | Club 64 | `BGM_STG0_CSN1` |
| `PM64_BOWSERS_CASTLE_FALLS` | Bowser's Castle Falls | `BGM_STG8_LST3` |
| `PM64_STAR_HAVEN` | Star Haven | Star Haven's own room |
| `PM64_SHOOTING_STAR_SUMMIT` | Shooting Star Summit | `BGM_STG7_MON1` |
| `PM64_STARSHIP` | Starship | `BGM_STG7_DUN2` |
| `PM64_BOWSERS_CASTLE` | Bowser's Castle | `BGM_STG8_LST1` |
| `PM64_BOWSERS_CASTLE_CAVES` | Bowser's Castle Caves | `BGM_STG0_100DN1`, `BGM_STG8_LST2` |
| `PM64_BOWSERS_THEME` | Bowser's Theme | `BGM_STGK_CASTLE1`, `BGM_STGK_FIELD2`, `BGM_EVT_KUPPA1`, `BGM_EVT_KUPPA2` |
| `PM64_BOWSER_BATTLE` | Bowser Battle | `BGM_BOSS_STG8_KOOPA` |
| `PM64_PEACHS_WISHES` | Peach's Wishes | `BGM_EVT_PEACH_WALTZ1` |
| `PM64_FILE_SELECT` | File Select | `BGM_FILE_MENU1` |
| `PM64_MAIN_THEME` | Main Theme | Star Haven, while a partner talks; `BGM_TITLE1` |
| `PM64_BOWSER_ATTACKS` | Bowser Attacks | `BGM_EVT_DANGER1` |
| `PM64_THE_END` | The End | `BGM_STAFF_ROLL1` |
| `PM64_STIRRING_THE_CAKE` | Stirring the Cake | `BGM_EVT_COOKING1` |
| `PM64_PRISONER_PEACH` | Prisoner Peach | `BGM_EVT_PEACH1` |
| `PM64_PEACHS_QUIZ` | Peach's Quiz | `BGM_EVT_QUIZ1`, `BGM_EVT_QUIZ2` |
| `PM64_WHODUNIT` | Whodunit | `BGM_STG6_RSH2` |
| `PM64_SUNSHINE_RETURNS` | Sunshine Returns | `BGM_EVT_HAPPY1` |
| `PM64_RIDING_THE_RAILS` | Riding the Rails | `BGM_STG6_RSH1`, `BGM_EVT_STG4_TRAIN1` |
| `PM64_RIDING_THE_WHALE` | Riding the Whale | `BGM_EVT_SAILING1` |
| `PM64_NEW_PARTNER` | New Partner | `BGM_FF_GET_PARTY1` |
| `PM64_PLAYROOM` | Playroom | `BGM_STG3_TOU2`, `BGM_EVT_DOT_MARIO1` |
| `PM64_GAME_OVER` | Game Over | `BGM_BATTLE_LOSE1`, `BGM_FF_KUPPA_DOWN1` |
| `PM64_TAKING_A_REST` | Taking a Rest | `BGM_EVT_REST1`, `BGM_FF_GO_SLEEPING1` |
| `PM64_BATTLE_WON` | Battle Won | `BGM_BATTLE_WIN1`, `BGM_BATTLE_WIN2`, `BGM_BATTLE_WIN3` |
| `PM64_BOO_MINIGAME` | Boo Minigame | `BGM_EVT_MINIGAME1` |
| `PM64_LEVEL_UP` | Level Up | `BGM_FF_POWERUP1` |
| `PM64_MARIO_BROS_HOUSE` | Mario Bros.' House | `BGM_EVT_MARIO_HOUSE1`, `BGM_EVT_MARIO_HOUSE2` |
| `PM64_STORY` | Story | `BGM_OPENING1` |

Super Paper Mario: its streams play for the bosses waiting in Star Haven and, with Soundtrack set to Super Paper Mario's, for the game's tracks as `spm/tracks.txt` in the user folder pairs them. The streams Paper Cut picks itself have names of their own (28):

| File name | Stream | Plays for |
|---|---|---|
| `SPM_FRACKTAIL_BATTLE` | `btl_boss_stg1...` | Fracktail's fight |
| `SPM_OCHUNKS_BATTLE` | `btl_dodontas...` | O'Chunks's fight |
| `SPM_FRANCIS_BATTLE` | `btl_boss_stg3...` | Francis's fight |
| `SPM_MIMI_BATTLE` | `btl_manera...` | Mimi's fight |
| `SPM_MR_L_BATTLE` | `btl_boss_stg4...` | Mr. L's fight |
| `SPM_DIMENTIO_BATTLE` | `btl_demen1...` | Dimentio's fight |
| `SPM_BONECHILL_BATTLE` | `btl_boss_stg7...` | Bonechill's fight |
| `SPM_COUNT_BLECK_BATTLE` | `btl_mr_zigen1...` | Count Bleck's fight |
| `SPM_BOWSER_BATTLE` | `btl_koopa1...` | Bowser's fights (`BGM_BOSS_STG8_KOOPA`) |
| `SPM_LINELAND_ROAD` | `map_stg1_1_44k_e_lp` | Bowser's first side-scrolling stage; Riverside Station |
| `SPM_THE_BITLANDS` | `map_stg3_1_e6_44k_lp` | Petal Meadows and the Shhwonk Fortress |
| `SPM_TILE_POOL` | `map_stg3_water1_22k_lp` | Bowser's second side-scrolling stage |
| `SPM_OUTER_SPACE` | `map_stg4_44k_lp` | the Moon; Twilight Town |
| `SPM_WHOA_ZONE` | `map_stg4_4d1_44k_lp` | the X-Naut Fortress |
| `SPM_SAMMERS_KINGDOM` | `map_stg6_44k_lp` | Glitzville and the Glitz Pit |
| `SPM_SAMMER_GUY_DUEL` | `map_stg6_2_44k_lp` | the Glitz Pit's arena and its fights |
| `SPM_CASTLE_BLECK` | `map_stg8_1_44k_lp` | the Palace of Shadow |
| `SPM_IN_THE_DARKNESS` | `evt_peach_hen1_44k_lp` | the Palace of Shadow's depths |
| `SPM_FLIPSIDE_PIT` | `map_100f_44k_lp` | the Pit of 100 Trials |
| `SPM_FLIPSIDE_ARCADE` | `map_yuugizyou1_e4_32k_lp` | the Pianta Parlor's games |
| `SPM_FLIPSIDE_ARCADE_HALL` | `map_yuugizyou_e8_lp_32k` | the Pianta Parlor's hall in Rogueport |
| `SPM_MARIO_BROS_HOUSE` | `evt_mario_house1_44k_lp` | Mario's house |
| `SPM_BOWSERS_CASTLE` | `evt_koopa_catsle_44k_lp` | Bowser's Castle |
| `SPM_MEGA_STAR` | `evt_star1_44k_lp` | Bowser's stages while he's invincible |
| `SPM_LEVEL_START` | `ff_areastart_44k_lp` | a chapter's start |
| `SPM_INN` | `ff_yado1_44k_lp` | inns and beds |
| `SPM_CHAPTER_CLEAR` | `sys_stage_clear_E3_lp` | a Bowser stage cleared |
| `SPM_GAME_OVER` | `sys_gameover1_44k_lp` | Bowser downed in a stage |

Every other stream: `SPM_` and its name as `spm/tracks.txt` lists it (`SPM_MAP_STG2_44K_LP.ogg`); the boss and place streams above answer to that name too. Code: `port/src/common/music_pc.c` (`pm64File`, `spmFile`), the names in `pm64_music_pc.c` (`portPm64SongFileName`) and `spm_pc.c` (`portSpmMusicFileNames`).


## Headphones (3D)

Audio > Output > Speakers > **Headphones (3D)** plays the game's surround mix on headphones as if from speakers around your head: the front pair 30 degrees left and right, the rear (the game's surround and Pro Logic II rear channels, which 5.1 and 7.1 send to the rear speakers) 110 degrees behind. It takes effect from the next start, as the other speaker choices do. Code: `port/src/common/hrtf_pc.c`, from `libs/musyx/src/musyx/runtime/hw_pc.c`.

The sound reaches each ear through a small head model built into the code, with no measured data and nothing downloaded: C. P. Brown and R. O. Duda's structural model (*A structural model for binaural sound synthesis*, IEEE Transactions on Speech and Audio Processing 6(5), 1998). A sphere's head shadow (a one-pole, one-zero filter: brighter for the ear facing the sound, duller for the far one) and its time delay between the ears, plus a gentle high-frequency roll-off for sounds behind. It changes only what you hear: replays and online play are unaffected.

## Sound from the DualSense

Audio → Output → **Sound from the DualSense** (on by default): with a DualSense connected by a USB cable, the action commands' blips and ratings, the Superguard's clink and coins also play from the controller's own speaker. Code: `port/settings/features/dualsense_speaker.cpp`.

A DualSense on a cable is also a sound device with four channels; Paper Cut opens it, tells the controller (through its output report, as for the adaptive triggers) to play the first pair from its speaker, and plays short tones made in the code (none of the game's sounds) when the game plays the matching sound. Over Bluetooth the controller has no sound device the system can use, so nothing plays there. Turning the setting off gives the controller's audio back to its headset jack.

## Output rate

Audio > Output > **Output rate**: 48 kHz (the default) or 32 kHz, from the next start. The game mixes at 32 kHz, as the GameCube's DSP does, and most sound devices run at 48 kHz, so something resamples it. With 48 kHz Paper Cut does that itself, before the sound leaves the game: exactly 3 output frames for every 2, through a polyphase windowed-sinc filter (16 taps per phase, a Kaiser window, cut-off at 15 kHz), which keeps the highs and doesn't add the aliasing of a linear resampler. The device then takes the sound as it is. 32 kHz hands the game's own rate to the system, as before. The mix itself is the same either way, so replays, online play and recordings of the mix ($TTYD_SURROUND_WAV, still 32 kHz) don't change. Code: `resample48` in `libs/musyx/src/musyx/runtime/hw_pc.c`.
