/* Paper Tower: the look each floor's room gives itself.
 *
 * A tower floor is one of the game's rooms under a host map of the tower's (portModsAddHostMap), so the room's
 * own init script never runs: its people, items and story stay out, but so did what that script sets up to
 * look at (las_00's twelve wall torches stood unlit as their bare stand-in models, mri's waterfalls and rivers
 * stood still, gon_03 drew the sky behind its walls). These scripts are those parts of each room's init, copied
 * from rels/<area>/src/<room>.c in the same order: map animations, ambient effects, the stand-in objects the
 * room hides, its draw flags. Collision is left as the tower's floors were checked with (no hit object changes),
 * and story-state looks (gates, rocks Bobbery blows up) keep the room's default models.
 * tower_floor_init and tower_set_init run the floor's look after its ways (portTowerRoomLook). */

#include "port/paper_tower_looks.h"

#include <string.h>

#include "driver/envdrv.h"
#include "driver/mapdrv.h"
#include "evt/evt_bg.h"
#include "evt/evt_cmd.h"
#include "evt/evt_eff.h"
#include "evt/evt_map.h"
#include "evt/evt_sub.h"

/* hei_02: the wheat sways */
static EVT_BEGIN(look_hei_02)
    CALL(evt_map_playanim, STRING("anm_mugi_1"), 1, 0)
    RETURN
EVT_END()

/* hei_03, hei_05: the dust in the light */
static EVT_BEGIN(look_hei_dust)
    CALL(evt_map_playanim, STRING("anm_hokori"), 1, 0)
    RETURN
EVT_END()

/* hei_04: the trees always drawn (no bounding-box culling) */
static EVT_BEGIN(look_hei_04)
    CALL(evt_mapobj_flag_onoff, MAPOBJ_GROUP, 0, STRING("group1"), MAPOBJ_FLAG_BBOX_CULL)
    RETURN
EVT_END()

/* nok_00: the river flows, butterflies over the flowers */
static EVT_BEGIN(look_nok_00)
    CALL(evt_map_playanim, STRING("S_kawa"), 1, 0)
    LOOP(5)
        CALL(evt_sub_random, 10, LW(0))
        CALL(evt_eff, 0, STRING("butterfly"), LW(0), -395, 20, 250, 0, 0, 0, 0, 0, 0, 0, 0)
    END_LOOP
    LOOP(5)
        CALL(evt_sub_random, 10, LW(0))
        CALL(evt_eff, 0, STRING("butterfly"), LW(0), -80, 20, 270, 0, 0, 0, 0, 0, 0, 0, 0)
    END_LOOP
    LOOP(2)
        CALL(evt_sub_random, 10, LW(0))
        CALL(evt_eff, 0, STRING("butterfly"), LW(0), -40, 20, 470, 0, 0, 0, 0, 0, 0, 0, 0)
    END_LOOP
    LOOP(2)
        CALL(evt_sub_random, 10, LW(0))
        CALL(evt_eff, 0, STRING("butterfly"), LW(0), 375, 20, 250, 0, 0, 0, 0, 0, 0, 0, 0)
    END_LOOP
    RETURN
EVT_END()

/* gon_03: no sky behind the castle's walls, the dust */
static EVT_BEGIN(look_gon_03)
    CALL(evt_bg_disp_onoff, 0)
    CALL(evt_map_playanim, STRING("hokori"), 1, 0)
    RETURN
EVT_END()

/* gon_01 (the plane set piece; its moat's water is the set table's): the bridge and walls always drawn */
static EVT_BEGIN(look_gon_01)
    CALL(evt_mapobj_flag_onoff, MAPOBJ_GROUP, 0, STRING("S_hasj"), MAPOBJ_FLAG_BBOX_CULL)
    CALL(evt_mapobj_flag_onoff, MAPOBJ_GROUP, 0, STRING("kabe_l"), MAPOBJ_FLAG_BBOX_CULL)
    CALL(evt_mapobj_flag_onoff, MAPOBJ_GROUP, 0, STRING("kabe_r"), MAPOBJ_FLAG_BBOX_CULL)
    RETURN
EVT_END()

/* win_04: the glow's stand-in hidden */
static EVT_BEGIN(look_win_04)
    CALL(evt_mapobj_flag_onoff, MAPOBJ_GROUP, 1, STRING("hika_"), MAPOBJ_FLAG_HIDE)
    RETURN
EVT_END()

/* mri: the waterfall's spray, as mri.c's mri_waterfall_effect (LW(0..2) the fall's foot, LW(3) its size) */
static EVT_BEGIN(look_mri_falls)
    ADD(LW(1), -10)
    LOOP(0)
        CALL(evt_eff64, STRING(""), STRING("water_damage_n64"), 15, LW(0), LW(1), LW(2), LW(3), 18, 0, 0, 0, 0, 0, 0)
        WAIT_MS(150)
    END_LOOP
    RETURN
EVT_END()

#define MRI_WATER                                                                                                     \
    CALL(evt_map_playanim, STRING("mizu_01"), 1, 0)                                                                   \
    CALL(evt_map_playanim, STRING("mizu_02"), 1, 0)                                                                   \
    CALL(evt_map_playanim, STRING("awa_01"), 1, 0)                                                                    \
    CALL(evt_map_playanim, STRING("awa_02"), 1, 0)                                                                    \
    CALL(evt_map_playanim, STRING("kawa_01"), 1, 0)                                                                   \
    CALL(evt_map_playanim, STRING("kawa_02"), 1, 0)                                                                   \
    CALL(evt_map_playanim, STRING("kawa_sibu_01"), 1, 0)

/* mri_08, mri_11: the pools and rivers flow, the waterfall sprays */
static EVT_BEGIN(look_mri_08)
    MRI_WATER
    SET_VALUE(LW(0), -107)
    SET_VALUE(LW(1), 0)
    SET_VALUE(LW(2), -150)
    SET_FLOAT_VALUE(LW(3), FLOAT(1.0f))
    SPAWN_EVENT(look_mri_falls)
    RETURN
EVT_END()

static EVT_BEGIN(look_mri_11)
    MRI_WATER
    SET_VALUE(LW(0), 110)
    SET_VALUE(LW(1), 0)
    SET_VALUE(LW(2), -150)
    SET_FLOAT_VALUE(LW(3), FLOAT(1.0f))
    SPAWN_EVENT(look_mri_falls)
    RETURN
EVT_END()

/* usu_01: the trees always drawn; the shop's shelf items (mi02_S_items) not drawn */
static EVT_BEGIN(look_usu_01)
    CALL(evt_mapobj_flag_onoff, MAPOBJ_GROUP, 1, STRING("mi02_S_items"), MAPOBJ_FLAG_DISABLE)
    CALL(evt_mapobj_flag_onoff, MAPOBJ_GROUP, 0, STRING("ki1"), MAPOBJ_FLAG_BBOX_CULL)
    CALL(evt_mapobj_flag_onoff, MAPOBJ_GROUP, 0, STRING("ki2"), MAPOBJ_FLAG_BBOX_CULL)
    CALL(evt_mapobj_flag_onoff, MAPOBJ_GROUP, 0, STRING("ki3"), MAPOBJ_FLAG_BBOX_CULL)
    CALL(evt_mapobj_flag_onoff, MAPOBJ_GROUP, 0, STRING("ki4"), MAPOBJ_FLAG_BBOX_CULL)
    CALL(evt_mapobj_flag_onoff, MAPOBJ_GROUP, 0, STRING("ki5"), MAPOBJ_FLAG_BBOX_CULL)
    RETURN
EVT_END()

/* muj_03: the sunlight through the palms */
static EVT_BEGIN(look_muj_03)
    CALL(evt_eff64, STRING("sunlight"), STRING("sunlight_n64"), 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
    RETURN
EVT_END()

/* muj_05: the sea moves, the skull's gem stand-in hidden (no gem placed), the sunlight */
static EVT_BEGIN(look_muj_05)
    CALL(evt_map_playanim, STRING("S_mizu"), 1, 0)
    CALL(evt_mapobj_flag_onoff, MAPOBJ_GROUP, 1, STRING("S_jel"), MAPOBJ_FLAG_HIDE)
    CALL(evt_eff64, STRING("sunlight"), STRING("sunlight_n64"), 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
    RETURN
EVT_END()

/* dou_00: the waves, the pool's surface drawn as water (dou_00.c's water_tev) */
static void look_dou_water_tev(MapTevCallbackInfo* info) {
    envSetWater(info);
}

static EVT_BEGIN(look_dou_00)
    WAIT_FRAMES(1)
    CALL(evt_map_playanim, STRING("nami"), 1, 0)
    CALL(evt_map_set_tevcallback, 1, PTR(look_dou_water_tev))
    CALL(evt_mapobj_flag_onoff, MAPOBJ_GROUP, 1, STRING("s00_suimen"), MAPOBJ_TEV_CALLBACK(1))
    CALL(evt_mapobj_flag_onoff, MAPOBJ_GROUP, 0, STRING("s00_suimen"), MAPOBJ_FLAG_DISPLAY_LIST)
    RETURN
EVT_END()

/* dou_08 (the boat set piece; its waves are the set table's): the smoke and pots move, the wall's crack
   stand-ins hidden */
static EVT_BEGIN(look_dou_08)
    WAIT_FRAMES(1)
    CALL(evt_map_playanim, STRING("moku"), 1, 0)
    CALL(evt_map_playanim, STRING("tubo"), 1, 0)
    CALL(evt_mapobj_flag_onoff, MAPOBJ_GROUP, 1, STRING("S_ana_before"), MAPOBJ_FLAG_HIDE)
    CALL(evt_mapobj_flag_onoff, MAPOBJ_GROUP, 1, STRING("S_ana_hibi"), MAPOBJ_FLAG_HIDE)
    RETURN
EVT_END()

/* bom_03: the snow falls (bom_00.c's evt_bom_snowfall) */
static EVT_BEGIN(look_bom_03)
    CALL(evt_eff64, 0, STRING("snowfall_n64"), 0, 64, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
    RETURN
EVT_END()

/* moo_00, moo_01, moo_05, aji_00: the stars twinkle */
static EVT_BEGIN(look_stars)
    CALL(evt_map_playanim, STRING("hosi_01"), 1, 0)
    CALL(evt_map_playanim, STRING("hosi_02"), 1, 0)
    CALL(evt_map_playanim, STRING("hosi_03"), 1, 0)
    RETURN
EVT_END()

/* las_00: the twelve wall torches lit (las_00.c's shan_init: each stand-in hidden, a flame 9 below it) */
#define LAS_TORCH(name)                                                                                               \
    CALL(evt_mapobj_flag_onoff, MAPOBJ_GROUP, 1, STRING(name), MAPOBJ_FLAG_HIDE)                                      \
    CALL(evt_mapobj_get_position, STRING(name), LW(2), LW(3), LW(4))                                                  \
    SUBTRACT_FLOAT(LW(3), FLOAT(9.0f))                                                                                \
    CALL(evt_eff, 0, STRING("fire"), 3, LW(2), LW(3), LW(4), FLOAT(1.0f), 1000, 0, 0, 0, 0, 0, 0)

/* (the game's names: make_name prints "S_shan_rou_0%d", so the last three are "..._010" to "..._012") */
static EVT_BEGIN(look_las_00)
    LAS_TORCH("S_shan_rou_01")
    LAS_TORCH("S_shan_rou_02")
    LAS_TORCH("S_shan_rou_03")
    LAS_TORCH("S_shan_rou_04")
    LAS_TORCH("S_shan_rou_05")
    LAS_TORCH("S_shan_rou_06")
    LAS_TORCH("S_shan_rou_07")
    LAS_TORCH("S_shan_rou_08")
    LAS_TORCH("S_shan_rou_09")
    LAS_TORCH("S_shan_rou_010")
    LAS_TORCH("S_shan_rou_011")
    LAS_TORCH("S_shan_rou_012")
    RETURN
EVT_END()

/* las_01: the ripples */
static EVT_BEGIN(look_las_01)
    CALL(evt_map_playanim, STRING("hamon"), 1, 0)
    RETURN
EVT_END()

/* las_04: the water and its ripples */
static EVT_BEGIN(look_las_04)
    CALL(evt_map_playanim, STRING("mizu"), 1, 0)
    CALL(evt_map_playanim, STRING("hamon"), 1, 0)
    RETURN
EVT_END()

/* Rooms whose init sets up nothing to look at beyond people, items, blocks, gates and story: win_00, gra_00,
   aji_16 (its red alarm light is the story's last mail only). */
static const struct {
    const char* room;
    const EvtWord* look;
} kLooks[] = {
    {"hei_02", look_hei_02}, {"hei_03", look_hei_dust}, {"hei_04", look_hei_04}, {"hei_05", look_hei_dust},
    {"nok_00", look_nok_00}, {"gon_03", look_gon_03},   {"gon_01", look_gon_01}, {"win_04", look_win_04},
    {"mri_08", look_mri_08}, {"mri_11", look_mri_11},   {"usu_01", look_usu_01}, {"muj_03", look_muj_03},
    {"muj_05", look_muj_05}, {"dou_00", look_dou_00},   {"dou_08", look_dou_08}, {"bom_03", look_bom_03},
    {"moo_00", look_stars},  {"moo_01", look_stars},    {"moo_05", look_stars},  {"aji_00", look_stars},
    {"las_00", look_las_00}, {"las_01", look_las_01},   {"las_04", look_las_04},
};

const void* portTowerRoomLook(const char* room) {
    size_t i;
    if (room == NULL) {
        return NULL;
    }
    for (i = 0; i < sizeof(kLooks) / sizeof(kLooks[0]); i++) {
        if (strcmp(kLooks[i].room, room) == 0) {
            return kLooks[i].look;
        }
    }
    return NULL;
}
