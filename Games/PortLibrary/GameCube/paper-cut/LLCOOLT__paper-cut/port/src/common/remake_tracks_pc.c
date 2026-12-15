/* The Switch remake's tracks for the game's (port/include/port/remake_tracks.h, docs/REMAKE_MUSIC.md). The
 * remake's own file names (its music's, as its extracted files name them: each kept as its key, port/remake_names.h)
 * and our places for them; no titles: a track's title is read at run time from the player's own remake files (the Sound Gallery's
 * table and text, through the source portRemakeTrackSetTitleSource is given), by the file name each row names for
 * it. The pairs are our own map, from where the remake plays each track. Only what is sure is here: the tracks left
 * out are listed after the table, with why. */
#include "port/remake_tracks.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* areas (a room name's first three letters): tik Rogueport's underground, hei Petal Meadows and Shhwonk Fortress,
   gon Hooktail Castle, win Boggly Woods, mri the Great Tree, tou Glitzville, gra Twilight Trail, jin Creepy
   Steeple, muj Keelhaul Key, dou Pirate's Grotto, rsh the Excess Express, eki Riverside Station, pik Poshley
   Heights, bom Fahr Outpost and its path, moo the moon, aji the X-Naut Fortress, las the Palace of Shadow, jon the
   Pit of 100 Trials, kpa Bowser's side-scroller. A room's whole name (or more than three letters of it: "las_09")
   names that room only. The first line that fits wins: a room's line goes before its area's. */
/* T(the game's track, the remake's file name's key (the name without "_opus" and its extension), where its title comes from: "=" the
   Sound Gallery's title of that file, another file name: that file's Sound Gallery title (the gallery lists some
   tracks by a sibling file), NULL: no title (not sure), areas or NULL) */
typedef struct Row {
    PortRemakeTrack t; /* (title filled from the source) */
    const char* titleFrom;
} Row;
#define T(bgm, file, from, areas) {{bgm, NULL, areas, file}, from}
static Row kTracks[] = {
    /* the usual battles: each area's chapter theme (none elsewhere: the game's). The
       Palace's battle key plays Chapter 1's file, but for its courtyard (las_09) and tower (las_17): Extra */
    T("BGM_ZAKO_BATTLE1", "#h8271208f6fc5929f", "=", "las_09,las_17"),
    T("BGM_ZAKO_BATTLE1", "#h70e8ed1748415b47", "=", "tik,hei,las"),
    T("BGM_ZAKO_BATTLE1", "#h70e8ee1748415cfa", "=", "win,mri"),
    T("BGM_ZAKO_BATTLE1", "#h70e8ef1748415ead", "=", "tou"),
    T("BGM_ZAKO_BATTLE1", "#h70e8e817484152c8", "=", "gra,jin"),
    T("BGM_ZAKO_BATTLE1", "#h70e8e9174841547b", "=", "muj,dou"),
    T("BGM_ZAKO_BATTLE1", "#h70e8ea174841562e", "=", "eki"),
    T("BGM_ZAKO_BATTLE1", "#h70e8eb17484157e1", "=", "bom"),
    T("BGM_ZAKO_BATTLE1", "#h28d390303b09c9f3", "=", "moo,aji"),
    T("BGM_ZAKO_BATTLE1", "#h8271208f6fc5929f", "=", "gon,jon,pik"),
    /* and their win fanfares (the same for both: after a fight whose music was the remake's, its own _Win file
       plays first, remake_music_pc.c) */
    T("BGM_BATTLE_WIN1", "#h4dba5d86806efb6e", NULL, "las_09,las_17"),
    T("BGM_BATTLE_WIN1", "#h8ffc13210efd6a06", NULL, "tik,hei,las"),
    T("BGM_BATTLE_WIN1", "#h4fe1b30ddf61c6b7", NULL, "win,mri"),
    T("BGM_BATTLE_WIN1", "#hfde9053eb58aa220", NULL, "tou"),
    T("BGM_BATTLE_WIN1", "#hf9c8893d9627f689", NULL, "gra,jin"),
    T("BGM_BATTLE_WIN1", "#h6e96f52bef0047a2", NULL, "muj,dou"),
    T("BGM_BATTLE_WIN1", "#hc85aab5a5190fa33", NULL, "eki"),
    T("BGM_BATTLE_WIN1", "#hbf98f52f6f2a9f9c", NULL, "bom"),
    T("BGM_BATTLE_WIN1", "#h145343d23862deca", NULL, "moo,aji"),
    T("BGM_BATTLE_WIN1", "#h4dba5d86806efb6e", NULL, "gon,jon,pik"),
    T("BGM_BATTLE_WIN2", "#h4dba5d86806efb6e", NULL, "las_09,las_17"),
    T("BGM_BATTLE_WIN2", "#h8ffc13210efd6a06", NULL, "tik,hei,las"),
    T("BGM_BATTLE_WIN2", "#h4fe1b30ddf61c6b7", NULL, "win,mri"),
    T("BGM_BATTLE_WIN2", "#hfde9053eb58aa220", NULL, "tou"),
    T("BGM_BATTLE_WIN2", "#hf9c8893d9627f689", NULL, "gra,jin"),
    T("BGM_BATTLE_WIN2", "#h6e96f52bef0047a2", NULL, "muj,dou"),
    T("BGM_BATTLE_WIN2", "#hc85aab5a5190fa33", NULL, "eki"),
    T("BGM_BATTLE_WIN2", "#hbf98f52f6f2a9f9c", NULL, "bom"),
    T("BGM_BATTLE_WIN2", "#h145343d23862deca", NULL, "moo,aji"),
    T("BGM_BATTLE_WIN2", "#h4dba5d86806efb6e", NULL, "gon,jon,pik"),
    T("BGM_BATTLE_WIN3", "#ha5cd689736e0c3fb", "=", NULL),

    /* bosses (Gonbaba Hooktail, Bunbaba Gloomtail, Zombaba Bonetail) */
    T("BGM_BOSS_STG1_GONBABA1", "#hbbac65bc7655869e", "=", "las"),
    T("BGM_BOSS_STG1_GONBABA1", "#h49db60ad2cab44fd", "=", "jon"),
    T("BGM_BOSS_STG1_GONBABA1", "#h2ff0db2e2530a60d", "=", NULL),
    T("BGM_BOSS_STG3_3RDLEADER1", "#h2ff0d52e25309bdb", "=", "aji"),
    T("BGM_BOSS_STG3_3RDLEADER1", "#hbae818258b90bbc0", "=", "muj"),
    T("BGM_BOSS_STG3_3RDLEADER1", "#h2ff0d82e2530a0f4", "=", NULL),
    T("BGM_BOSS_STG3_3WOMEN1", "#h05819729a51c7200", "=", NULL),
    T("BGM_BOSS_STG3_CHAMP1", "#hef79e01678a23246", "=", NULL),
    T("BGM_BOSS_STG3_GANCE1", "#h2ff0d92e2530a2a7", "=", NULL),
    T("BGM_BOSS_STG4_RUNPELL1", "#h2ff0d62e25309d8e", "=", NULL),
    T("BGM_BOSS_STG4_FAKEMARIO1", "#hdec0d313ade73523", "=", NULL),
    T("BGM_BOSS_STG5_KORTESS1", "#h2ff0d72e25309f41", "=", NULL),
    T("BGM_BOSS_STG6_GREAT_MOAMOA1", "#h2ff0d42e25309a28", "=", NULL),
    T("BGM_BOSS_STG8_3RDHEAD1", "#h39511243fa6db4ef", "=", NULL),
    T("BGM_BOSS_STG8_KOOPA", "#h9ed8019950e8f1ce", "=", "tou"),
    T("BGM_BOSS_STG8_KOOPA", "#he2f5c86058d8a61f", "=", NULL),
    T("BGM_BOSS_STG8_WITCH", "#h8df2c692a6c7aa95", "=", NULL),
    T("BGM_BOSS_STG8_LAST_BOSS1", "#h8df2c392a6c7a57c", "=", NULL),
    T("BGM_BOSS_STG8_LAST_BOSS2", "#h8df2c492a6c7a72f", "=", NULL),
    T("BGM_KOBOSS_BATTLE1", "#hf56f8647bef71435", "=", NULL),
    T("BGM_CHUBOSS_BATTLE1", "#hddf307f16cd2fe01", "=", "las"),
    T("BGM_CHUBOSS_BATTLE1", "#ha709d9ca2c45ab9b", "=", "jin"),
    T("BGM_CHUBOSS_BATTLE1", "#h66df5e71fee4a549", "=", NULL),

    /* places */
    T("BGM_STG0_GOR1", "#he03a73a4ee66f031", "=", NULL),
    T("BGM_STG0_CSN1", "#hd69f9addcb7abd80", "=", NULL),
    T("BGM_STG0_TIK1", "#h6c344810aa3acbff", "=", NULL),
    T("BGM_STG0_TIK2", "#h50d2e2940f6fcbc2", "=", NULL),
    T("BGM_STG0_100DN1", "#hf4899b0bd1b61419", "=", NULL),
    T("BGM_STG1_HEI1", "#h2b760fe276e3b214", "=", NULL),
    T("BGM_STG1_NOK1", "#h8b03a30ee0a6b628", "=", NULL),
    T("BGM_STG1_TORIDE1", "#h176e1e74ce4a12c2", "=", NULL),
    T("BGM_STG1_GON1", "#hbd42cb100f6aafca", "=", NULL),
    T("BGM_STG2_WIN1", "#h0b04ccedbb2e0b94", "=", NULL),
    T("BGM_STG2_MRI1", "#h14704a9777d1531a", "=", NULL),
    T("BGM_STG2_MRI2", "#h6bfd56afc0ff043f", "=", NULL),
    T("BGM_STG3_URN1", "#h41ccf1c2a82c5238", "=", NULL),
    T("BGM_STG3_TOU1", "#h447a61c1755a6357", "#hb53bdc718c0375eb", NULL),
    T("BGM_STG3_TOU2", "#hf1026f4bde1ce377", "=", NULL),
    T("BGM_STG4_USU1", "#h41ccf8c2a82c5e1d", "=", NULL),
    T("BGM_STG4_GRA1", "#h2b760ce276e3acfb", "=", NULL),
    T("BGM_STG4_JIN1", "#h3ae93d53ec9b7eea", "=", NULL),
    T("BGM_STG5_MUJ1", "#h6c67f741d5a8be45", "=", NULL),
    T("BGM_STG5_DOU1", "#h60567de552b38909", "=", NULL),
    T("BGM_STG6_RSH1", "#h775d9c8aa9417014", "#hd205227238ec1dfa", NULL),
    T("BGM_STG6_RSH2", "#hbaa5d4499d42ce3c", "#h50426b726b99bea2", NULL),
    T("BGM_STG6_RSH3", "#h621504281ec60102", "#h71a312af83438438", NULL),
    /* (the game plays the platform's track in the station's rooms too; here the premises' plays there) */
    T("BGM_STG6_HOM1", "#h50a9ec6fb797f120", "BGM_FLD_Station_Inside_S6", "eki"),
    T("BGM_STG6_HOM1", "#h84e4f7ba24a06d7d", "=", NULL),
    T("BGM_STG6_PIK1", "#h454df1187350fe6a", "=", NULL),
    T("BGM_STG6_PIK2", "#h1c884575bb707220", "BGM_FLD_Temple_S6_A2", NULL),
    T("BGM_STG7_BOM1", "#h852cc2e35702c15a", "BGM_FLD_Village_S7_A2", NULL),
    T("BGM_STG7_MON1", "#h84843b784c7922a6", NULL, NULL),
    T("BGM_STG7_DUN1", "#h30c19f27d49911dc", "=", NULL),
    T("BGM_STG7_DUN2", "#ha55c41c7734df06b", NULL, NULL),
    T("BGM_STG8_LST1", "#h2c4f4c170d046d41", "=", NULL),
    T("BGM_STG8_LST2", "#h80b6640c178056b6", "=", NULL),
    T("BGM_STG8_LST3", "#h8d7490c5a4482c2b", "=", NULL),
    T("BGM_STGK_CASTLE1", "#hce6a32a09c569467", "=", NULL),
    T("BGM_STGK_FIELD1", "#hfe12c2f5ae83cf64", "=", NULL),
    T("BGM_STGK_FIELD2", "#hd649ab86d8be033f", "=", NULL),
    T("BGM_STGK_FIELD3", "#h0bf992abd5e5aa9a", "=", NULL),
    T("BGM_STGK_FIELD4", "#h18f0101c81eedb00", "=", NULL),
    T("BGM_STGK_FIELD1_UP1", "#hd2c7f0a2fd074cf4", NULL, NULL),
    T("BGM_STGK_FIELD1_UP2", "#h699f93631524832a", NULL, NULL),
    T("BGM_STGK_FIELD3_UP1", "#h64fc27f0861b1742", NULL, NULL),
    T("BGM_STGK_FIELD4_UP1", "#h337ef5e1f596bbe8", NULL, NULL),

    /* the title, the opening, the demos, the endings, the game over (endings 3 and 5 are crossed: the remake's
       fifth stands for the game's third, its third for the game's fifth) */
    T("BGM_TITLE1", "#h1567cfd57a255266", "#h387bb21886ca5ce2", NULL),
    T("BGM_OPENING1", "#h91bb1af6d3cfb711", "=", NULL),
    T("BGM_DEMO1", "#h305ebf5bdc6b97eb", "=", NULL),
    T("BGM_DEMO2", "#h305ec05bdc6b999e", "=", NULL),
    T("BGM_ENDING1", "#h68a1dbe1c179dbd7", "=", NULL),
    T("BGM_ENDING2", "#h68a1dce1c179dd8a", "=", NULL),
    T("BGM_ENDING3", "#h68a1d7e1c179d50b", "#h68a1dde1c179df3d", NULL),
    T("BGM_ENDING4", "#h68a1d6e1c179d358", "=", NULL),
    T("BGM_ENDING5", "#h68a1dde1c179df3d", "#h68a1d7e1c179d50b", NULL),
    /* the credits (sys_stf1, the game's staff roll) */
    T("BGM_STAFF_ROLL1", "#he9db94bba10f8983", NULL, NULL),
    T("BGM_BATTLE_LOSE1", "#h2030f425e1c4b5a0", "=", NULL),

    /* scenes */
    T("BGM_EVT_LECTURE1", "#ha3ff322ef3eb1d4a", "=", NULL),
    T("BGM_EVT_GONBABA_FLY1", "#h8bc90202359a783c", NULL, NULL),
    T("BGM_EVT_GONBABA_FLY2", "#h1be1f36a91bbaabe", "=", "jon"),
    T("BGM_EVT_GONBABA_FLY2", "#h991df7177f42c2b1", "=", NULL),
    T("BGM_EVT_CASTLE1", "#h1557cb5f1a434941", "=", NULL),
    /* the Thwomp's quiz: QUIZ1 its intro, QUIZ2 the thinking time */
    T("BGM_EVT_QUIZ1", "#hfd347f00c965ce83", "=", "aji"),
    T("BGM_EVT_QUIZ1", "#h9c109fc5ff1a0914", "=", NULL),
    T("BGM_EVT_QUIZ2", "#hbc226cc3f8b605e4", "=", "aji"),
    T("BGM_EVT_QUIZ2", "#hd86117da2b17ec11", "=", NULL),
    T("BGM_EVT_DANGER1", "#h80dc650b1b90abcf", "=", NULL),
    T("BGM_EVT_DANGER2", "#h80dc660b1b90ad82", "=", NULL),
    T("BGM_EVT_DANGER3", "#h80dc670b1b90af35", "=", NULL),
    /* the danger theme by chapter: our pick by place (the first of its parts) */
    T("BGM_EVT_DANGER4", "#h86fc24dfd6abe3a7", "=", "las"),
    T("BGM_EVT_DANGER4", "#h6f85978b75699aad", "=", "mri"),
    T("BGM_EVT_DANGER4", "#hb6ab4bd9614ecb35", "=", "muj"),
    T("BGM_EVT_DANGER4", "#h4ee4bb8b638159d9", NULL, "rsh,eki"),
    T("BGM_EVT_DANGER4", "#h80dc600b1b90a350", "=", NULL),
    T("BGM_EVT_CYUCYURINA1", "#he8b46ea4f10e0974", "#h921f8cd467cb74d0", NULL),
    T("BGM_EVT_NOKO_SAIKAI1", "#he45f671d447388a8", "=", "mri"),
    T("BGM_EVT_NOKO_SAIKAI1", "#hd55a6a51b1d4fab0", "=", NULL),
    T("BGM_EVT_HAPPY1", "#he45f671d447388a8", "=", "mri"),
    T("BGM_EVT_MINIGAME1", "#hff93ba38c59a6b65", "=", NULL),
    T("BGM_EVT_FRANKURI1", "#h851fa068e703cff3", "=", NULL),
    T("BGM_EVT_3RD_ENEMY", "#hbba416fb8b23a7a0", "=", NULL),
    T("BGM_EVT_STG2_MORI1", "#h28b7c2233fe89433", "=", NULL),
    T("BGM_EVT_STG2_TAIJU1", "#he15e0c8e50baba01", "=", NULL),
    T("BGM_EVT_WITCH1", "#h41ead8398ea93d03", "=", NULL),
    T("BGM_EVT_CLOUDA1", "#h917f1054d3cdd197", "=", NULL),
    T("BGM_EVT_STG2_PUNI1", "#h9da65100155d4e66", NULL, NULL),
    T("BGM_EVT_STG2_PUNITOGE1", "#h6857a81715ca20f0", "=", NULL),
    T("BGM_EVT_STG3_EGG1", "#h3f34dc0add0e057d", "=", NULL),
    T("BGM_EVT_STG3_GANCE1", "#h17e7d71fabab7dd7", "=", NULL),
    T("BGM_EVT_STG3_GANCE2", "#hbd850931382bc443", "=", NULL),
    T("BGM_EVT_STG4_TRAIN1", "#h55fc7af6a39e489d", "=", NULL),
    T("BGM_EVT_STG5_KORTESS1", "#h70452814da5050fa", "=", NULL),
    T("BGM_EVT_STG5_GHOST1", "#hf8ab26b140b7c74f", "=", NULL),
    T("BGM_EVT_STG7_HUGE_GUN1", "#h107033d18470eabb", "=", NULL),
    T("BGM_EVT_MAGNUM_APP1", "#h0aafbde9a4350992", "=", "aji"),
    T("BGM_EVT_MAGNUM_APP1", "#h99ae6fa1ffa84bf7", "=", NULL),
    T("BGM_EVT_KUPPA1", "#ha11041b78b378956", "=", NULL),
    T("BGM_EVT_KUPPA2", "#ha11041b78b378956", "=", NULL),
    T("BGM_EVT_STG8_3RDHEAD1", "#hf7f257f714c706a6", "=", NULL),
    T("BGM_EVT_STG8_WITCH", "#hd1e31edcf479dcb6", "=", NULL),
    T("BGM_EVT_STAGE_CLEAR1", "#h415fd198621cfdaf", "=", NULL),
    T("BGM_EVT_ORGEL1", "#h20ef1507118208e4", "=", NULL),
    T("BGM_EVT_RUIJI1", "#hb600e7b0b97bafb6", "=", NULL),
    T("BGM_EVT_PEACH_WALTZ1", "#h359ecee709c16b32", "#hb18ca7f83e0eee42", NULL),
    T("BGM_EVT_MARIO_HOUSE1", "#h53e2c00d4ad42a76", "=", NULL),
    T("BGM_EVT_MARIO_HOUSE2", "#h53e2c00d4ad42a76", "=", NULL),
    T("BGM_EVT_PEACH1", "#ha3c5d0ecb8cd8cf9", "=", NULL),
    T("BGM_EVT_COOKING1", "#h3a8c18d4b373a242", "=", "aji"),
    T("BGM_EVT_DOT_MARIO1", "#ha188bbea3d535a29", NULL, NULL),
    T("BGM_EVT_STG3_AIRSHIP1", "#h163c1efff900c6be", "=", NULL),
    T("BGM_EVT_STG8_VOICE1", "#hc9b59347b77d1dba", "=", NULL),
    T("BGM_EVT_STG5_GHOST_SHIP1", "#hf20dffbe3dd2ec35", "=", NULL),
    T("BGM_EVT_PERAMAJIN1", "#hcf8cec4fb20be877", "=", NULL),
    T("BGM_EVT_SAILING1", "#h32101ddc22cbc487", "=", NULL),
    T("BGM_EVT_POWAN1", "#h9e25ef3fef8cae16", "=", NULL),

    /* jingles and fanfares */
    T("BGM_FF_GET_KEYITEM1", "#hf28a484d0623018d", NULL, NULL),
    T("BGM_FF_GET_BADGE1", "#h7d49c3d706c6f552", NULL, NULL),
    T("BGM_FF_GET_ITEM1", "#h848496560deda46a", NULL, NULL),
    T("BGM_FF_GET_PARTY1", "#hb919ce4bef3c866c", NULL, NULL),
    T("BGM_FF_GET_IMPORTANT_ITEM1", "#hb919ce4bef3c866c", NULL, NULL), /* (the remake's Important_Item_Get plays it) */
    T("BGM_FF_GET_STARSTONE1", "#hbac9ba62a46e5085", NULL, NULL),
    T("BGM_FF_GET_STARPIECE1", "#h80388449cbb91086", NULL, NULL),
    T("BGM_FF_STG_START1", "#h277cda52458ccc0e", NULL, NULL),
    T("BGM_FF_ENV_SURPRISED1", "#h5c34cc5f95853c63", NULL, NULL),
    T("BGM_FF_ENV_SURPRISED2", "#h5c34cd5f95853e16", NULL, NULL),
    T("BGM_FF_ENV_SURPRISED3", "#h5c34ce5f95853fc9", NULL, NULL),
    T("BGM_FF_ENV_ADMIRE1", "#h8a4d96c276a80b1c", NULL, NULL),
    T("BGM_FF_ENV_SUCCESS1", "#h8f268ce6e3150ca1", NULL, NULL),
    T("BGM_FF_ENV_SUCCESS2", "#h8f268ce6e3150ca1", NULL, NULL),
    T("BGM_FF_ENV_TOU1", "#h7f300ec1f44e8111", NULL, NULL),
    T("BGM_FF_ENV_TOU2", "#h7519b66798f2cecc", NULL, NULL),
    T("BGM_FF_ENV_TOU3", "#h7d4fa5763771f2e5", NULL, NULL),
    T("BGM_FF_ENV_WITCH_APPEAR1", "#hc7c4658413e03c5c", NULL, NULL),
    T("BGM_FF_MAIL_RECEPTION1", "#hc2aeff5fe1240a9d", NULL, NULL),
    T("BGM_FF_MAIL_RECEPTION2", "#hc2aefc5fe1240584", NULL, NULL),
    /* (the third mail jingle follows the first two by name) */
    T("BGM_FF_MAIL_RECEPTION3", "#hfa4b6a34a831867d", NULL, NULL),
    T("BGM_FF_GO_SLEEPING1", "#hf40766cd13ba1539", NULL, NULL),
    T("BGM_FF_ENV_BOKE1", "#h2d749abc09804e39", NULL, NULL),
    /* (the game's stands for Doopliss's entrance theme, not the remake's jingle of the same name) */
    T("BGM_FF_ENV_RPL_APPEAR1", "#hb8b16ed3605493d5", "=", NULL),
    T("BGM_FF_ENV_OPEN_DOOR1", "#h7eeb4705d269d1c6", "=", NULL),
    T("BGM_FF_KUPPA_GOAL1", "#hb655f7e4f8325e66", NULL, NULL),
    T("BGM_FF_KUPPA_DOWN1", "#hca9ce51458322a29", NULL, NULL),
    /* the power-up and power-down ceremonies (Merlon's in gor_02, Chet Rippo's in tik_11): one jingle for both.
       (These two rows' keys are the 64-bit FNV-1a of the file's portRemakeFileKey form, not of its name.) */
    T("BGM_FF_POWERUP1", "#h536c66745e8f978a", NULL, NULL),
    T("BGM_FF_POWERDOWN1", "#h536c66745e8f978a", NULL, NULL),

    /* the remake's own, with no place in this game: the jukebox's (the battles' Think layers play in battle too,
       while a menu is up: remake_music_pc.c) */
    T(NULL, "#he4ada9b3e30a3380", "=", NULL),
    T(NULL, "#h5411a4f567623d59", "=", NULL),
    T(NULL, "#he033ea74a9026bba", "=", NULL),
    T(NULL, "#h4ae44bf25b29336b", "=", NULL),
    T(NULL, "#h75e9d8bb5742ca7c", "=", NULL),
    T(NULL, "#h185c46d66628dce5", "=", NULL),
    T(NULL, "#hf1fe370102fd75a6", "=", NULL),
    T(NULL, "#he06e809786c10ca4", "=", NULL),
    T(NULL, "#h5272610b109f3048", "=", NULL),
    T(NULL, "#h4bce209f9af9a37c", "=", NULL),
    T(NULL, "#h85b3c310b88946eb", "=", NULL),
    T(NULL, "#h7e508810b4b677a0", "=", NULL),
    T(NULL, "#h6bfd57afc0ff05f2", "=", NULL),
    T(NULL, "#h6bfd58afc0ff07a5", "=", NULL),
    T(NULL, "#h6bfd51afc0fefbc0", "=", NULL),
    T(NULL, "#hf489990bd1b610b3", "=", NULL),
};
#undef T

/* Left to the game:
   - BGM_DIGEST1, BGM_FILE_MENU1, BGM_FF_PEACH_DISCSET1: no remake file plays in those moments, so the game's track
     stays;
   - BGM_STG6_EKI1, BGM_FF_ENV_CRISIS1: the game never plays them (no script or code names them);
   - BGM_EVT_COOKING1 at Zess T.'s: one of six by how the dish turns out (only Peach's is mapped);
   - BGM_FF_ENV_RPL_APPEAR1's second time in the Steeple: the same room;
   - the parts picked by progress or party, not by room (Rogueport, the Pit, Shhwonk Fortress, Hooktail Castle,
     Keelhaul Key, the Palace, the Punies, the Thousand-Year Door by Crystal Stars): the first part plays; the rest
     are in the jukebox.
   A battle's Intro (Intro_Mario on Mario's first strike, Intro_Enemy on the enemy's), Think (while a battle menu
   is up) and Win files play with its music (remake_music_pc.c, music_pc.c). The files carry no loop of their own,
   so they loop whole. The remake's copies of the GameCube's own tracks, which the game plays already, are left
   out. */

#define NTRACKS ((int)(sizeof(kTracks) / sizeof(kTracks[0])))

/* the keys' names (port/remake_names.h rtNameOf, set by the game; tests build this file alone: none, the keys stay) */
static PortRemakeNameOf sNameOf;

void portRemakeTrackSetNameOf(PortRemakeNameOf nameOf) {
    sNameOf = nameOf;
}

static const char* nameOf(const char* s) {
    return s != NULL && sNameOf != NULL ? sNameOf(s) : s;
}

/* 1 when s is a key alone ("#h" + 16 hex digits), its value in *k */
static int keyIs(const char* s, uint64_t* k) {
    uint64_t v = 0;
    int i;
    if (s == NULL || s[0] != '#' || s[1] != 'h') {
        return 0;
    }
    for (i = 2; i < 18; i++) {
        const char c = s[i];
        const int d = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1;
        if (d < 0) {
            return 0;
        }
        v = (v << 4) | (uint64_t)d;
    }
    if (s[18] != '\0') {
        return 0;
    }
    *k = v;
    return 1;
}

/* FNV-1a 64 (the keys' hash) of n bytes of s, on from h (the hash's state is its value: a name's key goes on into
   the key of the name with more after it) */
static uint64_t fnvOn(uint64_t h, const char* s, size_t n) {
    size_t i;
    for (i = 0; i < n; i++) {
        h = (h ^ (unsigned char)s[i]) * 0x100000001B3ull;
    }
    return h;
}
#define FNV_START 0xCBF29CE484222325ull

void portRemakeFileKeyTail(const char* file, const char* tail, char out[20]) {
    uint64_t h;
    if (!keyIs(file, &h)) {
        h = fnvOn(FNV_START, file != NULL ? file : "", file != NULL ? strlen(file) : 0);
    }
    h = fnvOn(h, tail != NULL ? tail : "", tail != NULL ? strlen(tail) : 0);
    snprintf(out, 20, "#h%016llx", (unsigned long long)h);
}

/* the titles: read from the source once it is set (again after each set: a new remake folder) */
static PortRemakeTitleSource sTitleSource;
static int sTitlesRead;

static void titles(void) {
    int i;
    if (sTitlesRead || sTitleSource == NULL) {
        return;
    }
    sTitlesRead = 1;
    for (i = 0; i < NTRACKS; i++) {
        Row* r = &kTracks[i];
        const char* from = r->titleFrom;
        const char* t;
        if (from == NULL) {
            continue;
        }
        t = sTitleSource(nameOf(strcmp(from, "=") == 0 ? r->t.file : from));
        if (t != NULL && t[0] != '\0') {
            const size_t n = strlen(t) + 1;
            char* c = (char*)malloc(n);
            if (c != NULL) {
                memcpy(c, t, n);
            }
            r->t.title = c;
        }
    }
}

void portRemakeTrackSetTitleSource(PortRemakeTitleSource source) {
    int i;
    for (i = 0; i < NTRACKS; i++) {
        free((void*)kTracks[i].t.title);
        kTracks[i].t.title = NULL;
    }
    sTitleSource = source;
    sTitlesRead = 0;
}

int portRemakeTrackCount(void) {
    return NTRACKS;
}

const PortRemakeTrack* portRemakeTrackAt(int i) {
    titles();
    return i >= 0 && i < NTRACKS ? &kTracks[i].t : NULL;
}

void portRemakeTitleKey(const char* name, char* out, size_t size) {
    size_t n = 0;
    const char* p = name;
    if (size == 0) {
        return;
    }
    out[0] = '\0';
    if (p == NULL) {
        return;
    }
    /* a leading track number ("047 ", "12-", "3."), when letters follow it */
    {
        const char* q = p;
        while (*q >= '0' && *q <= '9') {
            q++;
        }
        if (q != p && (*q == ' ' || *q == '_' || *q == '-' || *q == '.')) {
            while (*q == ' ' || *q == '_' || *q == '-' || *q == '.') {
                q++;
            }
            if (*q != '\0') {
                p = q;
            }
        }
    }
    for (; *p != '\0' && n + 1 < size; p++) {
        const char c = *p;
        if (c >= 'A' && c <= 'Z') {
            out[n++] = (char)(c + 32);
        } else if ((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9')) {
            out[n++] = c;
        }
    }
    out[n] = '\0';
}

int portRemakeAreaHas(const char* areas, const char* map) {
    const char* p = areas;
    if (areas == NULL) {
        return 1;
    }
    if (map == NULL || strlen(map) < 3) {
        return 0;
    }
    while (*p != '\0') {
        const size_t len = strcspn(p, ",");
        /* an area ("las": its rooms' first three letters), or a room ("las_09") or the start of rooms' names */
        if (len >= 3 && strncmp(p, map, len) == 0) {
            return 1;
        }
        p += len;
        if (*p == ',') {
            p++;
        }
    }
    return 0;
}

const PortRemakeTrack* portRemakeEntryFor(const char* bgm, const char* map, int areaOnly) {
    int i;
    if (bgm == NULL) {
        return NULL;
    }
    titles();
    for (i = 0; i < portRemakeTrackCount(); i++) {
        const PortRemakeTrack* t = &kTracks[i].t;
        if (t->bgm == NULL || strcmp(t->bgm, bgm) != 0) {
            continue;
        }
        if (areaOnly ? (t->areas != NULL && portRemakeAreaHas(t->areas, map)) : t->areas == NULL) {
            return t;
        }
    }
    return NULL;
}

const char* portRemakeTitleFor(const char* bgm, const char* map, int areaOnly) {
    const PortRemakeTrack* t = portRemakeEntryFor(bgm, map, areaOnly);
    return t != NULL ? t->title : NULL;
}

/* "BGM_X_Y_opus" -> "bgmxy": a remake file's name as portRemakeTitleKey compares it, without its "_opus" */
static void fileKey(const char* name, char* out, size_t size) {
    char tmp[96];
    size_t n = strlen(name);
    if (n >= sizeof(tmp)) {
        n = sizeof(tmp) - 1;
    }
    memcpy(tmp, name, n);
    tmp[n] = '\0';
    if (n > 5 && (strcmp(tmp + n - 5, "_opus") == 0 || strcmp(tmp + n - 5, "_OPUS") == 0)) {
        tmp[n - 5] = '\0';
    }
    portRemakeTitleKey(tmp, out, size);
}

void portRemakeFileKey(const char* name, char* out, size_t size) {
    if (size == 0) {
        return;
    }
    if (name == NULL) {
        out[0] = '\0';
        return;
    }
    fileKey(name, out, size);
}

int portRemakeNameIs(const PortRemakeTrack* t, const char* name) {
    char want[96], have[96];
    if (t == NULL || name == NULL) {
        return 0;
    }
    fileKey(name, want, sizeof(want));
    if (want[0] == '\0') {
        return 0;
    }
    if (t->file != NULL) {
        const char* file = nameOf(t->file);
        uint64_t k, h;
        if (!keyIs(file, &k)) {
            /* the row's name (known): compared as file names are */
            fileKey(file, have, sizeof(have));
            if (strcmp(want, have) == 0) {
                return 1;
            }
        } else {
            size_t n = strlen(name);
            /* a key no name answers yet: the file's name as it is, without its "_opus", is the key's name... */
            if (n > 5 && (strcmp(name + n - 5, "_opus") == 0 || strcmp(name + n - 5, "_OPUS") == 0)) {
                n -= 5;
            }
            if (fnvOn(FNV_START, name, n) == k) {
                return 1;
            }
            /* ...or the row's key is the hash of the file name's key form (the power-up rows) */
            if (fnvOn(FNV_START, want, strlen(want)) == k) {
                return 1;
            }
        }
        /* a file named by its key (the key of its whole name: "<key>.opus"), as a log names it */
        if (keyIs(name, &h)) {
            portRemakeFileKeyTail(t->file, "_opus", have);
            if (strcmp(name, have) == 0 || strcmp(name, t->file) == 0) {
                return 1;
            }
        }
    }
    if (t->title != NULL) {
        portRemakeTitleKey(t->title, have, sizeof(have));
        if (strcmp(want, have) == 0) {
            return 1;
        }
    }
    return 0;
}

const PortRemakeTrack* portRemakeTrackTitled(const char* name) {
    int i;
    titles();
    for (i = 0; i < portRemakeTrackCount(); i++) {
        if (portRemakeNameIs(&kTracks[i].t, name)) {
            return &kTracks[i].t;
        }
    }
    return NULL;
}
