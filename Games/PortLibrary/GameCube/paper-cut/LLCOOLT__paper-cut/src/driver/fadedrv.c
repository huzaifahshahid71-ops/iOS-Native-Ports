// Fade driver: screen transitions (iris, spot and colour fades, curtains, pipe and page-flip animations,
// story-book frames) and the tec/soft-focus/white-out overlays.
#include "port_hook.h"
#include "driver/fadedrv.h"
#include "driver/animdrv.h"
#include "driver/arcdrv.h"
#include "driver/camdrv.h"
#include "driver/imgdrv.h"
#include "driver/dispdrv.h"
#include "driver/offscreendrv.h"
#include "manager/dvdmgr.h"
#include "manager/evtmgr.h"
#include "pmario_sound.h"
#include "mario/mariost.h"
#include "memory.h"
#include "system.h"
#include <dolphin/dvd.h>
#include "evt/evt_img.h"
#include <string.h>
#include "version.h"
#include "libc_decls.h"
#ifdef PORT_MODS
#include "port/hooks/src_driver_fadedrv.h"
#endif
#ifdef TARGET_PC
#include "wide_x.h"
#include "port/platform.h"
#include "port/labs.h"
#include "port/toggles.h"
#include "port/widescreen.h"
#include "port/screen_live.h"
#include "driver/seqdrv.h"
#include "port/rules.h"
#include "port/remake_3d.h" /* portRemakeModelsOn: the remake's curtain in place of the side curtains */
#include "port/remake_theatre.h" /* portRemake3dStageLvupCurtain: the remake stage's own level-up curtain */
#ifdef TTYD_BACKEND_AURORA
#include "port/remake_fileselect.h" /* portRemakeTitleCurtainDown: the remake's title's curtain */
#include "port/room_offscreen.h"   /* portRemakeOffsPipe: the remake's pipe-link fade set up */
#endif
#include "../../port/settings/hd/remake_3d_api/room_lit_hold.h" /* portRemakeRoomLitHold */
#include <stdio.h>
#include <stdlib.h>
static int portRemakeGcSideCurtain(void) {
    static int on = -1;
    if (on < 0) {
        const char* e = getenv("TTYD_REMAKE_GC_SIDECURTAIN");
        on = e != NULL && e[0] != '\0' && e[0] != '0';
    }
    return on;
}
/* the remake's curtain in place of the side curtains: Remake models on AND a remake folder linked. The setting
   alone (on by default) is not enough: without a folder there is no remake curtain to draw, and the swap drew the
   GameCube's battle-start curtain (OFF_d_maku_up_down) over the file select instead of its side curtains, whose
   longer load and rise kept the file select deaf to buttons (Y: Backups) after it showed */
static int portRemakeCurtainOn(void) {
    return portRemakeModelsOn() && (portRemakeLookParts() & 1) && !portRemakeGcSideCurtain();
}
/* Less flashing (port/include/port/rules.h): the colour fade in slot 0 is a flash, a short fade in from a
 * bright colour (lightning, a laser, a Special's burst: the scripts' FADE_IN_WHITE of a fraction of a second, as
 * the game's longer white fades between rooms are not); drawn at the toned-down alpha */
#define PORT_FLASH_MS 500
static BOOL portFadeFlash;
static BOOL portFadeIsFlash(s32 type, s32 duration, GXColor color) {
    return (type == FADE_IN_BLACK || type == FADE_IN_BLACK_2D || type == FADE_IN_BLACK_3D) && duration > 0 &&
           duration < PORT_FLASH_MS && color.r + color.g + color.b >= 3 * 160;
}
#endif

#if VERSION >= VERSION_US
// US-only named constant (dispdrv reads it by name), followed by a zero word
#pragma force_active on
/** 1.0 and 0.0 kept as named constants: the screen draw (dispdrv) reads the 1.0 for its depth scale. */
const f32 fadeConstOne = 1.0f;
const f32 fadeConstZero = 0.0f;
#pragma force_active reset
#endif

static FadeWork* wp;
#if defined(TARGET_PC) && defined(TTYD_BACKEND_AURORA)
/* the fades' work (interp_regions_aurora.c: their progress blended in a frame drawn between the game's) */
FadeWork* portFadeWork(void) {
    return wp;
}
int portInterp144Fix(void); /* interp_aurora.c ($TTYD_INTERP_144_FIX=0: off) */
int portInterpActive(void); /* interp_aurora.c (Frame rate above 60) */
/* Frame rate above 60: a curtain's pose (the battles' start and end, the level-up's, the file select's, Game
 * Over's) is stepped by the fade's logic (fadeMain: animPoseMain), so a frame drawn between the game's showed it
 * as the last game frame left it, and at 144 Hz it fell in steps of the game frames' uneven 2 and 3 frames shown.
 * Posed at each frame's draw instead, from that frame's clock (an in-between frame's blended one: animdrv.c puts
 * the pose back after it, as imgDisp's). The game's own frames too: posed by the logic, one game frame behind
 * the clock they draw with, they set the curtain back up a step between the in-between frames' (the logic
 * poses it again before it reads it: its timing is the same). At 60 Hz as the game. Not a pose made after the
 * frame's moment (made in the live game frame: its clock would run backwards). */
static void fadePoseInBetween(s32 poseId) {
    AnimationPose* pose;
    OSTime ms;
    if (poseId < 0 || !portInterpActive() || !portInterp144Fix()) {
        return;
    }
    pose = animPoseGetAnimPosePtr(poseId);
    ms = OSTicksToMilliseconds(pose->type == 0 ? gp->renderFieldTime : gp->renderTime);
    if (ms < pose->localTime) {
        return;
    }
    animPoseMain(poseId);
}
#endif

// local prototypes
static void _callback(s32 error, DVDFileInfo* info);
static void disp_texture(CameraId camId, void* param);
static f32 z(void);
static void zFill(void);
static void disp_maku(CameraId camId, void* param);
static void disp_tec(CameraId camId, void* param);
static void disp_dummy_black(CameraId camId, void* param);

/**
 * DVD read callback for the asynchronous fade.tpl load:
 * unpacks the palette, closes the file and marks the fade textures ready.
 */
static void _callback(s32 error, DVDFileInfo* info) {
    DVDEntry* entry = info->cb.userData;
    UnpackTexPalette(wp->texture);
    DVDMgrClose(entry);
    wp->loaded = TRUE;
}

/** Boot setup: allocates the fade work and resets its five fade slots (no animation poses, centred spot, scale 1). */
void PORT_HOOKABLE(fadeInit)(void) {
    FadeEntry* entry;
    int i;

    wp = __memAlloc(HEAP_DEFAULT, sizeof(FadeWork));
    memset(wp, 0, sizeof(FadeWork));

    for (i = 0; i < 5; i++) {
        entry = &wp->entries[i];
        entry->poseId = -1;
        entry->paperPoseId = -1;
        entry->fadeSpotX = 0.0f;
        entry->fadeSpotY = 0.0f;
        entry->animOffsetX = 0.0f;
        entry->animOffsetY = 0.0f;
        entry->scale = 1.0f;
#if VERSION >= VERSION_JP
        entry->delayFrames = 0;
#endif
    }

    wp->lastEntryId = -1;
    wp->texture = NULL;
    wp->loaded = FALSE;
}

/**
 * Loads fade.tpl, the iris, spot and overlay textures:
 * from the startup archive if it holds it, else asynchronously from the disc.
 * Called from the logo sequence at boot.
 */
void PORT_HOOKABLE(fadeTexSetup)(void) {
    DVDEntry* dvd;
    u32 size;
    char path[128];

    wp->texture = NULL;
    wp->texture = arcOpen("fade.tpl", NULL, NULL);
    if (!wp->texture) {
        sprintf(path, "%s/fade.tpl", getMarioStDvdRoot());
        dvd = DVDMgrOpen(path, 2, 0);
        size = OSRoundUp32B(DVDMgrGetLength(dvd));
        wp->texture = __memAlloc(HEAP_DEFAULT, size);
        dvd->info.cb.userData = dvd;
        DVDMgrReadAsync(dvd, wp->texture, size, 0, _callback);
    } else {
        UnpackTexPalette(wp->texture);
        wp->loaded = TRUE;
    }
}

/**
 * Starts screen transition type over duration milliseconds in color.
 * The white fades become the colour fades in light grey; iris and spot fades last at least one second.
 * Slot 0 takes iris, spot and colour fades, slot 1 the curtain and stage animations,
 * slot 2 the pipe transitions, and the later slots the page flips
 * and the story-book frames (Mario, Peach, Bowser), each with the animation file it plays.
 */
void PORT_HOOKABLE(fadeEntry)(s32 type, s32 duration, GXColor color) {
    FadeEntry* entry;
    s32 id;

    if (!type) {
        return;
    }
#ifdef TARGET_PC
    /* Remake models: the remake has no side curtains (it uses only OFF_d_maku, _up and _down; ui/cmn has
       OFF_d_maku_up_down and _center, no _left_right), so the plain side curtains (the file select and Continue:
       closing over the title, opening on the loaded room; a few scenes) are its curtain falling and rising
       instead, OFF_d_maku_up_down as the battles' start: drawn as the remake's own model. As the side curtains
       they were the battle stage's drape model with its stage front over the room (a GameCube and remake mix,
       part of it untextured, a phone). The 3D kinds outside battles too (the Save Block's
       way to the file select, evt_memcard.c: close, then held shut). The remake's fade table
       (data/param/data_param_fade.elf) has no side curtain at all, only OFF_d_maku_down/_up and the _center
       kinds. Held shut (Z_1) after a fall is the fall's last frame, which the curtain keeps; after any other
       close (the title's _TOP sides, which stay) it stays the held side curtains, so the title's closed sides
       don't vanish into a second, falling curtain. In battle (the level-up, battle_seq_end.c) the 3D sides
       close at the stage's depth behind Mario (evt_fade_set_anim_virtual_pos 0 0 80, raised 130): the remake
       closes its battle stage's own curtain there (curtain_b, SE_BTL_CMN_LvUp_Curtain_Close), a part of the
       stage model, not a fade; the front curtain in their place showed only its hem as a dark band across the
       stage once the camera moved in. So there they draw nothing: no drape model, the stage stays open.
       Only when that stage is the remake's, though: with the remake rooms off (or no theatre loaded) the battle
       stands on the GameCube's stage, which has no curtain_b, and the level-up came and went with no curtain at all
       (playtest, 12-07): there the side curtains close and open as the game's own, not swapped.
       $TTYD_REMAKE_GC_SIDECURTAIN=1 keeps the side curtains. */
    {
        /* (the level-up's 3D sides in battle: on the remake's stage nothing, on the GameCube's the game's own) */
        const int lvupSides =
            (type == FADE_CURTAIN_SIDES_A1_3D || type == FADE_CURTAIN_SIDES_A2_3D || type == FADE_CURTAIN_SIDES_Z1_3D) &&
            gp != NULL && gp->inBattle && portRemakeCurtainOn();
        if (lvupSides && portRemake3dStageLvupCurtain()) {
            return; /* (the level-up on the remake's stage: its curtain_b, no drape) */
        }
        if (lvupSides) {
            printf("[curtain] level-up on the GameCube's stage: its own side curtains (fade %d)\n", (int)type);
            fflush(stdout);
        } else {
            if (type == FADE_CURTAIN_SIDES_Z1_3D && portRemakeCurtainOn() && wp != NULL &&
                wp->entries[1].type == FADE_CURTAIN_VERTICAL_A1) {
                return; /* (already shut by the remake's curtain) */
            }
            if ((type == FADE_CURTAIN_SIDES_A1 || type == FADE_CURTAIN_SIDES_A2 || type == FADE_CURTAIN_SIDES_A1_3D ||
                 type == FADE_CURTAIN_SIDES_A2_3D) &&
                portRemakeCurtainOn()) {
                type = type == FADE_CURTAIN_SIDES_A2 || type == FADE_CURTAIN_SIDES_A2_3D ? FADE_CURTAIN_VERTICAL_A2
                                                                                        : FADE_CURTAIN_VERTICAL_A1;
            }
        }
    }
#endif
    if (type == FADE_IN_WHITE) { // the white fades are the colour fades in (240, 240, 240)
        type = FADE_IN_BLACK;
        color = (GXColor){0xF0, 0xF0, 0xF0, 0xFF};
    }
    if (type == FADE_OUT_WHITE) {
        type = FADE_OUT_BLACK;
        color = (GXColor){0xF0, 0xF0, 0xF0, 0xFF};
    }
    if (type == FADE_IN_WHITE_2D) {
        type = FADE_IN_BLACK_2D;
        color = (GXColor){0xF0, 0xF0, 0xF0, 0xFF};
    }
    if (type == FADE_OUT_WHITE_2D) {
        type = FADE_OUT_BLACK_2D;
        color = (GXColor){0xF0, 0xF0, 0xF0, 0xFF};
    }
    if (type == FADE_IN_WHITE_3D) {
        type = FADE_IN_BLACK_3D;
        color = (GXColor){0xF0, 0xF0, 0xF0, 0xFF};
    }
    if (type == FADE_OUT_WHITE_3D) {
        type = FADE_OUT_BLACK_3D;
        color = (GXColor){0xF0, 0xF0, 0xF0, 0xFF};
    }
    if ((type == FADE_IN_IRIS || type == FADE_OUT_IRIS) && duration < 1000) {
        duration = 1000;
    }
#if VERSION >= VERSION_JP
    if (type == FADE_IN_SPOT2) {
        type = FADE_IN_SPOT;
    } else if (type == FADE_OUT_SPOT2) {
        type = FADE_OUT_SPOT;
    } else
#endif
        if (((u32)(type - FADE_IN_SPOT) <= FADE_IN_SPOT_3D - FADE_IN_SPOT || type == FADE_OUT_SPOT_3D) && duration < 1000) {
        duration = 1000;
    }
    // no default: a type without a case here would go on with entry and id uninitialised
#ifdef TARGET_PC
    entry = NULL; /* (an unknown type from a script or a mod: no fade, not a write through the stack) */
    id = 0;
#endif
    switch (type) {
        case FADE_IN_IRIS:
        case FADE_OUT_IRIS:
        case FADE_IN_SPOT:
        case FADE_OUT_SPOT:
        case FADE_IN_SPOT_3D:
        case FADE_OUT_SPOT_3D:
        case FADE_IN_BLACK:
        case FADE_OUT_BLACK:
        case FADE_IN_BLACK_2D:
        case FADE_OUT_BLACK_2D:
        case FADE_COVER_BLACK_2D:
        case FADE_IN_BLACK_3D:
        case FADE_OUT_BLACK_3D:
            id = 0;
            entry = &wp->entries[0];
            fadeReset(2);
#if VERSION >= VERSION_JP
            entry->delayFrames = 0;
            switch (type) {
                case FADE_IN_IRIS:
                case FADE_IN_SPOT:
                case FADE_IN_SPOT_3D:
                case FADE_IN_BLACK:
                case FADE_IN_BLACK_2D:
                case FADE_IN_BLACK_3D:
                    if (duration) {
                        entry->delayFrames = 2;
                    }
                    break;
            }
#endif
            break;
        case FADE_CURTAIN_VERTICAL_A1:
        case FADE_CURTAIN_VERTICAL_A2:
        case FADE_CURTAIN_SIDES_A1_3D:
        case FADE_CURTAIN_SIDES_A2_3D:
        case FADE_CURTAIN_SIDES_Z1_3D:
        case FADE_CURTAIN_SIDES_A1:
        case FADE_CURTAIN_SIDES_A2:
        case FADE_CURTAIN_CENTER_A1_3D:
        case FADE_CURTAIN_CENTER_A2_3D:
        case FADE_CURTAIN_CENTER_Z2_3D:
        case FADE_CURTAIN_CENTER_Z1_3D:
        case FADE_CURTAIN_LEAVE_3D:
        case FADE_CURTAIN_ENTER_3D:
        case FADE_CURTAIN_CENTER_A1:
        case FADE_CURTAIN_CENTER_A2:
        case FADE_CURTAIN_CENTER_Z2:
        case FADE_CURTAIN_CENTER_Z1:
        case FADE_CURTAIN_LEAVE:
        case FADE_CURTAIN_ENTER:
        case FADE_PAGE_FLIP_FOUR:
            id = 1;
            entry = &wp->entries[1];
            break;
        case FADE_PIPE_UP_A1:
        case FADE_PIPE_UP_A2:
        case FADE_PIPE_DOWN_A1:
        case FADE_PIPE_DOWN_A2:
        case FADE_PIPE_LEFT_A1:
        case FADE_PIPE_LEFT_A2:
        case FADE_PIPE_RIGHT_A1:
        case FADE_PIPE_RIGHT_A2:
            id = 2;
            entry = &wp->entries[2];
            fadeReset(0);
            break;
        case FADE_PAGE_FLIP_Z1:
        case FADE_PAGE_FLIP_A1:
        case FADE_PAGE_FLIP_Z1_OFFSCREEN:
        case FADE_PAGE_FLIP_A1_OFFSCREEN:
        case FADE_STORY_MARIO_A3:
        case FADE_STORY_MARIO_A1:
        case FADE_STORY_PEACH_A3:
        case FADE_STORY_PEACH_A1:
        case FADE_STORY_BOWSER_A3:
        case FADE_STORY_BOWSER_A1:
        case FADE_STORY_MARIO_A2:
        case FADE_STORY_PEACH_A2:
        case FADE_STORY_BOWSER_A2:
            id = 3;
            entry = &wp->entries[3];
            switch (type) {
                case FADE_PAGE_FLIP_A1:
                case FADE_PAGE_FLIP_A1_OFFSCREEN:
                case FADE_STORY_MARIO_A3:
                case FADE_STORY_PEACH_A3:
                case FADE_STORY_BOWSER_A3:
                    fadeReset(0);
                    break;
            }
            break;
        case FADE_CURTAIN_SIDES_A1_TOP:
        case FADE_CURTAIN_SIDES_A2_TOP:
            id = 4;
            entry = &wp->entries[4];
            break;
    }
#ifdef TARGET_PC
    if (entry == NULL) {
        return;
    }
    if (id == 0) {
        const BOOL flash = portFadeIsFlash(type, duration, color);
        portFadeFlash = flash && portLabOn("fewer_flashes");
        if (portFadeFlash && portRulesFlashAlpha(255) != 255) {
            printf("[rules] less flashing: a %d ms flash toned down\n", (int)duration); /* (tests read it) */
            fflush(stdout);
        } else if (flash) {
            /* (tests read it: a flash left as the game has it, with Calmer fades or Less flashing off) */
            printf("[rules] less flashing: a %d ms flash at full strength\n", (int)duration);
            fflush(stdout);
        }
    }
#endif
    entry->flags = 0;
    entry->flags |= FADE_ENTRY_ACTIVE;
    entry->type = type;
    entry->duration = duration;
    entry->color = color;
    entry->progress = 0.0f;
    entry->rotation = 0.0f;
    entry->elapsed = 0.0f;
    entry->state = 0;
    entry->animOffsetX = 0.0f;
    entry->animOffsetY = 0.0f;
    entry->scale = 1.0f;
    if (type != FADE_PAGE_FLIP_A1 && type != FADE_PAGE_FLIP_A1_OFFSCREEN) {
        entry->callback = NULL;
    }
    wp->lastEntryId = id;
    if (type == FADE_CURTAIN_ENTER_3D || type == FADE_CURTAIN_ENTER) {
        entry->scale = 3.0f;
    }
    switch (type) {
        case FADE_PIPE_DOWN_A1:
            entry->animFile = "OFF_d_dokan_down";
            entry->animName = "A_1";
            entry->imageType = 2;
            break;
        case FADE_PIPE_DOWN_A2:
            entry->animFile = "OFF_d_dokan_down";
            entry->animName = "A_2";
            entry->imageType = 2;
            break;
        case FADE_PIPE_UP_A1:
            entry->animFile = "OFF_d_dokan_up";
            entry->animName = "A_1";
            entry->imageType = 2;
            break;
        case FADE_PIPE_UP_A2:
            entry->animFile = "OFF_d_dokan_up";
            entry->animName = "A_2";
            entry->imageType = 2;
            break;
        case FADE_PIPE_LEFT_A1:
            entry->animFile = "OFF_d_dokan_left";
            entry->animName = "A_1";
            entry->imageType = 2;
            break;
        case FADE_PIPE_LEFT_A2:
            entry->animFile = "OFF_d_dokan_left";
            entry->animName = "A_2";
            entry->imageType = 2;
            break;
        case FADE_PIPE_RIGHT_A1:
            entry->animFile = "OFF_d_dokan_right";
            entry->animName = "A_1";
            entry->imageType = 2;
            break;
        case FADE_PIPE_RIGHT_A2:
            entry->animFile = "OFF_d_dokan_right";
            entry->animName = "A_2";
            entry->imageType = 2;
            break;
        case FADE_CURTAIN_VERTICAL_A1:
            entry->animFile = "OFF_d_maku_up_down";
            entry->animName = "A_1";
            entry->imageType = 2;
            break;
        case FADE_CURTAIN_VERTICAL_A2:
            entry->animFile = "OFF_d_maku_up_down";
            entry->animName = "A_2";
            entry->imageType = 2;
            break;
        case FADE_CURTAIN_SIDES_A1_3D:
        case FADE_CURTAIN_SIDES_A1:
        case FADE_CURTAIN_SIDES_A1_TOP:
            entry->animFile = "OFF_d_maku_left_right";
            entry->animName = "A_1";
            entry->imageType = 2;
            break;
        case FADE_CURTAIN_SIDES_Z1_3D:
            entry->animFile = "OFF_d_maku_left_right";
            entry->animName = "Z_1";
            entry->imageType = 2;
            break;
        case FADE_CURTAIN_SIDES_A2_3D:
        case FADE_CURTAIN_SIDES_A2:
        case FADE_CURTAIN_SIDES_A2_TOP:
            entry->animFile = "OFF_d_maku_left_right";
            entry->animName = "A_2";
            entry->imageType = 2;
            break;
        case FADE_CURTAIN_CENTER_A1_3D:
        case FADE_CURTAIN_CENTER_A1:
            entry->animFile = "OFF_d_maku_center";
            entry->animName = "A_1";
            entry->imageType = 2;
            break;
        case FADE_CURTAIN_CENTER_A2_3D:
        case FADE_CURTAIN_CENTER_A2:
            entry->animFile = "OFF_d_maku_center";
            entry->animName = "A_2";
            entry->imageType = 2;
#ifdef TTYD_BACKEND_AURORA
            if (type == FADE_CURTAIN_CENTER_A2 && portRemakeTitleCurtainDown()) {
                /* the remake's title into the file select (port/include/port/remake_fileselect.h): the curtain's own
                   close, down from where the title has it raised, over the title (the remake's way) */
                const char* e = getenv("TTYD_REMAKE_TITLE_CURTAIN"); /* (tests: another of its clips) */
                entry->animName = e != NULL && e[0] != '\0' ? e : "A_3";
            }
#endif
            break;
        case FADE_CURTAIN_CENTER_Z2_3D:
        case FADE_CURTAIN_ENTER_3D:
        case FADE_CURTAIN_CENTER_Z2:
        case FADE_CURTAIN_ENTER:
            entry->animFile = "OFF_d_maku_center";
            entry->animName = "Z_2";
            entry->imageType = 2;
            break;
        case FADE_CURTAIN_CENTER_Z1_3D:
        case FADE_CURTAIN_CENTER_Z1:
            entry->animFile = "OFF_d_maku_center";
            entry->animName = "Z_1";
            entry->imageType = 2;
            break;
        case FADE_PAGE_FLIP_Z1:
        case FADE_PAGE_FLIP_Z1_OFFSCREEN:
            entry->animFile = "OFF_d_meku";
            entry->animName = "Z_1";
            entry->imageType = 2;
#ifdef TARGET_PC
            entry->animFile = portPageTurnFile(entry->animFile); /* page-turn transitions: the page chosen (port/toggles.h) */
#endif
            break;
        case FADE_PAGE_FLIP_A1:
        case FADE_PAGE_FLIP_A1_OFFSCREEN:
            entry->animFile = "OFF_d_meku";
            entry->animName = "A_1";
            entry->imageType = 2;
#ifdef TARGET_PC
            entry->animFile = portPageTurnFile(entry->animFile);
#endif
            break;
        case FADE_PAGE_FLIP_FOUR:
            entry->animFile = "OFF_d_four_meku_5sec";
            entry->animName = "A_1";
            entry->imageType = 2;
            break;
        case FADE_STORY_MARIO_A3:
            entry->animFile = "OFF_f_in_out_mario";
            entry->animName = "A_3";
            entry->imageType = 2;
            break;
        case FADE_STORY_MARIO_A1:
            entry->animFile = "OFF_f_in_out_mario";
            entry->animName = "A_1";
            entry->imageType = 2;
            break;
        case FADE_STORY_PEACH_A3:
            entry->animFile = "OFF_f_in_out_peach";
            entry->animName = "A_3";
            entry->imageType = 2;
            break;
        case FADE_STORY_PEACH_A1:
            entry->animFile = "OFF_f_in_out_peach";
            entry->animName = "A_1";
            entry->imageType = 2;
            break;
        case FADE_STORY_BOWSER_A3:
            entry->animFile = "OFF_f_in_out_kuppa";
            entry->animName = "A_3";
            entry->imageType = 2;
            break;
        case FADE_STORY_BOWSER_A1:
            entry->animFile = "OFF_f_in_out_kuppa";
            entry->animName = "A_1";
            entry->imageType = 2;
            break;
        case FADE_STORY_MARIO_A2:
            entry->animFile = "OFF_f_in_out_mario";
            entry->animName = "A_2";
            entry->imageType = 2;
            break;
        case FADE_STORY_PEACH_A2:
            entry->animFile = "OFF_f_in_out_peach";
            entry->animName = "A_2";
            entry->imageType = 2;
            break;
        case FADE_STORY_BOWSER_A2:
            entry->animFile = "OFF_f_in_out_kuppa";
            entry->animName = "A_2";
            entry->imageType = 2;
            break;
    }
}

/**
 * Turns on the tec screen overlay: disp_tec draws a dark blue-grey (25, 35, 42) layer over the 2D camera,
 * shaped by the alpha of fade.tpl image 2.
 * Scripts set it with evt_fade_tec_onoff in Peach's X-Naut Fortress scenes (aji_10 Grodus's room,
 * aji_16 her room, aji_17 TEC's room). Guess: named after TEC.
 */
void PORT_HOOKABLE(fadeTecOn)(void) {
    wp->flags |= FADE_WORK_TEC;
}

/** Turns the tec overlay off at once. */
void PORT_HOOKABLE(fadeTecOff)(void) {
    wp->flags &= ~FADE_WORK_TEC;
}

/** Turns the tec overlay on, fading it in over about 25 frames. */
void PORT_HOOKABLE(fadeTecSoftOn)(void) {
    wp->flags |= FADE_WORK_TEC | FADE_WORK_TEC_SOFT_IN;
    wp->softness = 0.0f;
}

/** Fades the tec overlay out over about 25 frames. */
void PORT_HOOKABLE(fadeTecSoftOff)(void) {
    wp->flags |= FADE_WORK_TEC | FADE_WORK_TEC_SOFT_OUT;
    wp->softness = 1.0f;
}

/** Turns on the soft-focus overlay (fade.tpl image 3 over the 2D layer), used by the evt_fade helpers. */
void PORT_HOOKABLE(fadeSoftFocusOn)(void) {
    wp->flags |= FADE_WORK_SOFT_FOCUS;
}

/** Turns the soft-focus overlay off. */
void PORT_HOOKABLE(fadeSoftFocusOff)(void) {
    wp->flags &= ~FADE_WORK_SOFT_FOCUS;
}

/** Covers the 3D scene with white (no fade in this driver); no caller in this tree. */
void PORT_HOOKABLE(fadeWhiteOutOn)(void) {
    wp->flags |= FADE_WORK_WHITE_OUT;
}

/** Removes the white cover from fadeWhiteOutOn. */
void PORT_HOOKABLE(fadeWhiteOutOff)(void) {
    wp->flags &= ~FADE_WORK_WHITE_OUT;
}

/**
 * Sets the screen position the spot fades close on or open from (e.g. where Mario stands);
 * used by the evt_fade helpers.
 */
void PORT_HOOKABLE(fadeSetSpotPos)(f32 x, f32 y) {
    FadeEntry* entry = &wp->entries[0];
    entry->fadeSpotX = x;
    entry->fadeSpotY = y;
}

/** Sets the screen offset of the curtain and stage animations in slot 1. */
void PORT_HOOKABLE(fadeSetAnimOfsPos)(f32 x, f32 y) {
    FadeEntry* entry = &wp->entries[1];
    entry->animOffsetX = x;
    entry->animOffsetY = y;
}

/** Places the curtain and stage animation of slot 1 at a world position, so it sorts in depth with the 3D scene. */
void PORT_HOOKABLE(fadeSetAnimVirtualPos)(f32 x, f32 y, f32 z) {
    FadeEntry* entry = &wp->entries[1];
    entry->VirtualPos = (Vec){x, y, z};
    entry->flags |= FADE_ENTRY_VIRTUAL_POS;
}

/**
 * Sets the callback slot 3's page-flip transitions call to draw into the offscreen image;
 * used by the E3 demo sequence.
 */
void PORT_HOOKABLE(fadeSetOffscreenCallback)(OffscreenCallback callback, void* param) {
    FadeEntry* entry = &wp->entries[3];
    entry->callback = callback;
    entry->offparam = param;
}

#ifdef TARGET_PC
/* port/include/port/widescreen.h: a story fade is up (mirror mode keeps the
 * fade cameras unflipped for its printed card) */
int portFadeStory(void) {
    s32 i;
    if (wp == NULL) {
        return 0;
    }
    for (i = 0; i < 5; i++) {
        const FadeEntry* entry = &wp->entries[i];
        if (!(entry->flags & FADE_ENTRY_ACTIVE) || entry->image == NULL) {
            continue; /* (a story fade done: its card released) */
        }
        switch (entry->type) {
            case FADE_STORY_MARIO_A1:
            case FADE_STORY_MARIO_A2:
            case FADE_STORY_MARIO_A3:
            case FADE_STORY_PEACH_A1:
            case FADE_STORY_PEACH_A2:
            case FADE_STORY_PEACH_A3:
            case FADE_STORY_BOWSER_A1:
            case FADE_STORY_BOWSER_A2:
            case FADE_STORY_BOWSER_A3:
                return 1;
            default:
                break;
        }
    }
    return 0;
}

/* room_lit_hold.h: the picture is hidden now behind a fade: a fade out that ended, or a fade in still at its start
 * (closed, or nearly: its first tenth), so a draw left out of this frame is never seen (the custom draws' pipelines are
 * built off the game thread then, and the fade in held for them: portWorkerPipelinesCoverHold) */
int portFadeCovered(void) {
    s32 i;
    if (wp == NULL) {
        return 0;
    }
    if (wp->flags & FADE_WORK_BLACK_SCREEN) {
        return 1;
    }
    for (i = 0; i < 5; i++) {
        const FadeEntry* entry = &wp->entries[i];
        if (!(entry->flags & FADE_ENTRY_ACTIVE)) {
            continue;
        }
        switch (entry->type) {
            case FADE_OUT_IRIS:
            case FADE_OUT_SPOT:
            case FADE_OUT_SPOT_3D:
            case FADE_OUT_BLACK:
            case FADE_OUT_BLACK_2D:
            case FADE_COVER_BLACK_2D:
            case FADE_OUT_BLACK_3D:
                if ((entry->flags & FADE_ENTRY_FINISHED) && i == wp->lastEntryId) {
                    return 1;
                }
                break;
            case FADE_IN_IRIS:
            case FADE_IN_SPOT:
            case FADE_IN_SPOT_3D:
            case FADE_IN_BLACK:
            case FADE_IN_BLACK_2D:
            case FADE_IN_BLACK_3D:
                if (entry->state == 0 && entry->elapsed <= 0.1f * (f32)entry->duration) {
                    return 1;
                }
                break;
            default:
                break;
        }
    }
    return 0;
}

/* the fade in held closed for the custom draws' pipelines (portWorkerPipelinesCoverHold), unless the player presses:
 * the game goes on behind a fade (a battle's menu, Mario's control), never played blind */
static int portFadePipelinesHold(void) {
    if (!portWorkerPipelinesCoverHold()) {
        return 0;
    }
    if (keyGetButtonTrg(0) != 0 || keyGetDirTrg(0) != 0) {
        portWorkerPipelinesCoverLetGo();
        return 0;
    }
    return 1;
}

/* port/include/port/screen_live.h: the field on screen now, or what hides it */
int portScreenLive(char* out, size_t size) {
#if VERSION >= VERSION_JP
    extern BOOL disableMapDraw; /* mapdrv.c (N_mapDispOff) */
    const BOOL mapOff = disableMapDraw;
#else
    const BOOL mapOff = FALSE;
#endif
    const CameraEntry* cam = camGetPtr(CAMERA_3D);
    const FadeEntry* last =
        wp != NULL && wp->lastEntryId >= 0 && wp->lastEntryId < 5 ? &wp->entries[wp->lastEntryId] : NULL;
    int covering = 0;
    if (last != NULL && (last->flags & FADE_ENTRY_ACTIVE) && (last->flags & FADE_ENTRY_FINISHED)) {
        switch (last->type) {
            case FADE_OUT_IRIS:
            case FADE_OUT_SPOT:
            case FADE_OUT_SPOT_3D:
            case FADE_OUT_BLACK:
            case FADE_OUT_BLACK_2D:
            case FADE_COVER_BLACK_2D:
            case FADE_OUT_BLACK_3D:
            case FADE_OUT_WHITE:
            case FADE_OUT_WHITE_2D:
            case FADE_OUT_WHITE_3D:
                covering = 1; /* (a fade out that ended: the picture is its colour until a fade in) */
                break;
            default:
                break;
        }
    }
    if (seqGetSeq() != SEQ_GAME || seqCheckSeq()) {
        snprintf(out, size, "not the field (sequence %d%s)", (int)seqGetSeq(), seqCheckSeq() ? ", changing" : "");
    } else if (cam == NULL || (cam->flags & CAM_FLAG_HIDDEN)) {
        snprintf(out, size, "black: the 3D camera is off");
    } else if (mapOff) {
        snprintf(out, size, "black: the map isn't drawn");
    } else if (wp != NULL && (wp->flags & (FADE_WORK_BLACK_SCREEN | FADE_WORK_WHITE_OUT))) {
        snprintf(out, size, "covered: %s", (wp->flags & FADE_WORK_BLACK_SCREEN) ? "the pipe's black" : "the white-out");
    } else if (covering) {
        snprintf(out, size, "covered: fade %d ended out", (int)last->type);
    } else if (!fadeIsFinish()) {
        snprintf(out, size, "fading (fade %d)", last != NULL ? (int)last->type : -1);
    } else {
        snprintf(out, size, "live");
        return 1;
    }
    return 0;
}
#endif

/**
 * Captures the current frame (608x480) into image name through the evt_img capture helper,
 * for the pipe and page-flip transitions to animate.
 */
static inline void fadeCapture(const char* name, const char* off, s32 mode) {
    EventEntry evt;
    EvtWord args[10];

    evt.args = args;
    args[0] = (EvtWord)name;
    args[1] = 0;
    args[2] = (EvtWord)off;
    args[3] = mode;
    args[4] = 0;
    args[5] = 0;
    args[6] = 608;
    args[7] = 480;
    evt_img_alloc_capture(&evt, TRUE);
}

/**
 * Once per frame: advances every active fade slot (progress from the render clock,
 * the pipe and page-flip sounds and captures, posing the curtain and story-book animations),
 * marks fades finished, and queues their draw callbacks plus the tec,
 * soft-focus and black or white cover overlays.
 */
void PORT_HOOKABLE(fadeMain)(void) {
    FadeEntry* entry;
    s32 i;

    entry = &wp->entries[0];
    for (i = 0; i < 5; i++, entry++) {
        if (!(entry->flags & FADE_ENTRY_ACTIVE)) {
            continue;
        }
        switch (entry->type) {
            case FADE_IN_IRIS:
            case FADE_IN_SPOT:
            case FADE_IN_SPOT_3D:
            case FADE_IN_BLACK:
            case FADE_IN_BLACK_2D:
            case FADE_IN_BLACK_3D:
                switch (entry->state) {
                    case 0:
#if VERSION <= VERSION_DEMO_JP
                        entry->elapsed += VERSION_PICK(16.666666f, 1000.0f / gp->framerate);
                        entry->progress = entry->elapsed / entry->duration;
                        entry->progress = 1.0f - entry->progress;
                        entry->rotation += 10.0f;
                        if (entry->progress < 0.0f) {
                            entry->progress = 0.0f;
                            entry->flags |= FADE_ENTRY_FINISHED;
                            entry->state++;
                        }
#else
                        if (entry->duration != 0) {
#ifdef TARGET_PC
                            if (portRemakeRoomLitHold()) {
                                /* the remake rooms: the fade into the room held closed until its light is drawn,
                                   a few seconds at most (room_lit_hold.h): never an unlit room lit on screen */
                            } else if (entry->elapsed <= 0.1f * (f32)entry->duration && portFadePipelinesHold()) {
                                /* any room: the custom draws' pipelines its first frames asked for, built off the
                                   game thread behind the fade, closed until they are (room_lit_hold.h); the fade
                                   then plays whole */
                                entry->elapsed = 0.0f;
                            } else
#endif
                            if ((s32)entry->delayFrames != 0) {
                                entry->delayFrames--;
                            } else {
                                entry->elapsed += VERSION_PICK(16.666666f, 1000.0f / gp->framerate);
                            }
                            entry->progress = entry->elapsed / entry->duration;
                            entry->progress = 1.0f - entry->progress;
                            entry->rotation += 10.0f;
                            if (entry->progress < 0.0f) {
                                entry->progress = 0.0f;
                                entry->flags |= FADE_ENTRY_FINISHED;
                                entry->state++;
                            }
                        } else
#ifdef TARGET_PC
                        if (portRemakeRoomLitHold() || portFadePipelinesHold()) {
                            entry->progress = 1.0f; /* (an instant fade into a remake room: closed until it is lit;
                                                       any room: until its first frames' custom pipelines are built) */
                        } else
#endif
                        {
                            entry->progress = 0.0f;
                            entry->flags |= FADE_ENTRY_FINISHED;
                            entry->state++;
                        }
#endif
                        break;
                }
                break;
            case FADE_OUT_IRIS:
            case FADE_OUT_SPOT:
            case FADE_OUT_SPOT_3D:
            case FADE_OUT_BLACK:
            case FADE_OUT_BLACK_2D:
            case FADE_COVER_BLACK_2D:
            case FADE_OUT_BLACK_3D:
                switch (entry->state) {
                    case 0:
#if VERSION <= VERSION_DEMO_JP
                        entry->elapsed += VERSION_PICK(16.666666f, 1000.0f / gp->framerate);
                        entry->progress = entry->elapsed / entry->duration;
                        entry->rotation -= 10.0f;
                        if (entry->progress > 1.0f) {
                            entry->progress = 1.0f;
                            entry->flags |= FADE_ENTRY_FINISHED;
                            entry->state++;
                        }
#else
                        if (entry->duration != 0) {
                            entry->elapsed += VERSION_PICK(16.666666f, 1000.0f / gp->framerate);
                            entry->progress = entry->elapsed / entry->duration;
                            entry->rotation -= 10.0f;
                            if (entry->progress > 1.0f) {
                                entry->progress = 1.0f;
                                entry->flags |= FADE_ENTRY_FINISHED;
                                entry->state++;
                            }
                        } else {
                            entry->progress = 1.0f;
                            entry->flags |= FADE_ENTRY_FINISHED;
                            entry->state++;
                        }
#endif
                        break;
                }
                break;
            case FADE_PIPE_UP_A1:
            case FADE_PIPE_UP_A2:
            case FADE_PIPE_DOWN_A1:
            case FADE_PIPE_DOWN_A2:
            case FADE_PIPE_LEFT_A1:
            case FADE_PIPE_LEFT_A2:
            case FADE_PIPE_RIGHT_A1:
            case FADE_PIPE_RIGHT_A2:
                switch (entry->state) {
                    case 0:
                        if ((s32)animGroupBaseAsync(entry->animFile, entry->imageType, NULL) == 0
#ifdef TARGET_PC
                            /* (the pipe out into a remake room: held on its black until the room is lit,
                               room_lit_hold.h) */
                            || ((entry->type == FADE_PIPE_UP_A2 || entry->type == FADE_PIPE_DOWN_A2 ||
                                 entry->type == FADE_PIPE_LEFT_A2 || entry->type == FADE_PIPE_RIGHT_A2) &&
                                entry->paperPoseId < 0 && portRemakeRoomLitHold())
#endif
                        ) {
                            if (entry->paperPoseId < 0 && (entry->type == FADE_PIPE_UP_A2 || entry->type == FADE_PIPE_DOWN_A2 || entry->type == FADE_PIPE_LEFT_A2 || entry->type == FADE_PIPE_RIGHT_A2)) {
                                wp->flags |= FADE_WORK_BLACK_SCREEN;
                            }
                            break;
                        }
                        wp->flags &= ~FADE_WORK_BLACK_SCREEN;
                        if (entry->paperPoseId >= 0) {
                            imgRelease(entry->image, entry->imageType);
                            animPaperPoseRelease(entry->paperPoseId);
                            entry->paperPoseId = -1;
                            entry->image = NULL;
                        }
                        entry->paperPoseId = animPaperPoseEntry(entry->animFile, entry->imageType);
                        imgEntry("fImg_dokan", entry->imageType);
                        entry->image = imgNameToPtr("fImg_dokan", entry->imageType);
                        entry->image->poseId = animPaperPoseGetId(entry->animFile, entry->imageType);
                        entry->image->animTime = animTimeGetTime(entry->imageType);
                        entry->image->animName = entry->animName;
                        imgClearVirtualPoint(entry->image);
                        fadeCapture("fImg_dokan", NULL, 0);
#if defined(TARGET_PC) && defined(TTYD_BACKEND_AURORA)
                        /* the remake look: its off-screen scene and drop shadow set up for this pipe (up, down,
                           left, right; A_1 closing), on the GameCube's timing */
                        if (portRemakeMapsOn()) { /* (only with the remake rooms drawn) */
                            portRemakeOffsPipe((entry->type - FADE_PIPE_UP_A1) / 2,
                                               ((entry->type - FADE_PIPE_UP_A1) & 1) == 0);
                        }
#endif
                        switch (entry->type) {
                            case FADE_PIPE_LEFT_A1:
#if VERSION <= VERSION_DEMO_JP
                                entry->sfxId = psndSFXOn(SFX_NAME_WORD("SFX_OFF_CHANGE_MAP_DOKAN1"));
#else
                                entry->sfxId = psndSFXOn(SFX_NAME_WORD(0x403AB));
#endif
                                break;
                            case FADE_PIPE_RIGHT_A1:
#if VERSION <= VERSION_DEMO_JP
                                entry->sfxId = psndSFXOn(SFX_NAME_WORD("SFX_OFF_CHANGE_MAP_DOKAN2"));
#else
                                entry->sfxId = psndSFXOn(SFX_NAME_WORD(0x403AC));
#endif
                                break;
                            case FADE_PIPE_UP_A1:
#if VERSION <= VERSION_DEMO_JP
                                entry->sfxId = psndSFXOn(SFX_NAME_WORD("SFX_OFF_CHANGE_MAP_DOKAN3"));
#else
                                entry->sfxId = psndSFXOn(SFX_NAME_WORD(0x403AD));
#endif
                                break;
                            case FADE_PIPE_DOWN_A1:
#if VERSION <= VERSION_DEMO_JP
                                entry->sfxId = psndSFXOn(SFX_NAME_WORD("SFX_OFF_CHANGE_MAP_DOKAN4"));
#else
                                entry->sfxId = psndSFXOn(SFX_NAME_WORD(0x403AE));
#endif
                                break;
                            case FADE_PIPE_LEFT_A2:
#if VERSION <= VERSION_DEMO_JP
                                entry->sfxId = psndSFXOn(SFX_NAME_WORD("SFX_OFF_CHANGE_MAP_DOKAN5"));
#else
                                entry->sfxId = psndSFXOn(SFX_NAME_WORD(0x403AF));
#endif
                                break;
                            case FADE_PIPE_RIGHT_A2:
#if VERSION <= VERSION_DEMO_JP
                                entry->sfxId = psndSFXOn(SFX_NAME_WORD("SFX_OFF_CHANGE_MAP_DOKAN6"));
#else
                                entry->sfxId = psndSFXOn(SFX_NAME_WORD(0x403B0));
#endif
                                break;
                            case FADE_PIPE_UP_A2:
#if VERSION <= VERSION_DEMO_JP
                                entry->sfxId = psndSFXOn(SFX_NAME_WORD("SFX_OFF_CHANGE_MAP_DOKAN7"));
#else
                                entry->sfxId = psndSFXOn(SFX_NAME_WORD(0x403B1));
#endif
                                break;
                            case FADE_PIPE_DOWN_A2:
#if VERSION <= VERSION_DEMO_JP
                                entry->sfxId = psndSFXOn(SFX_NAME_WORD("SFX_OFF_CHANGE_MAP_DOKAN8"));
#else
                                entry->sfxId = psndSFXOn(SFX_NAME_WORD(0x403B2));
#endif
                                break;
                        }
                        entry->state++;
                        break;
                    case 1:
                        if (entry->image->loopTimes >= 1.0f) {
                            entry->flags |= FADE_ENTRY_FINISHED;
                            switch (entry->type) {
                                case FADE_PIPE_UP_A2:
                                case FADE_PIPE_DOWN_A2:
                                case FADE_PIPE_LEFT_A2:
                                case FADE_PIPE_RIGHT_A2:
                                    imgRelease(entry->image, entry->imageType);
                                    animPaperPoseRelease(entry->paperPoseId);
                                    entry->paperPoseId = -1;
                                    entry->image = NULL;
                                    break;
                            }
                            entry->state++;
                        }
                        break;
                }
                break;
            case FADE_PAGE_FLIP_Z1:
            case FADE_PAGE_FLIP_Z1_OFFSCREEN:
            case FADE_STORY_MARIO_A1:
            case FADE_STORY_PEACH_A1:
            case FADE_STORY_BOWSER_A1:
            case FADE_STORY_MARIO_A2:
            case FADE_STORY_PEACH_A2:
            case FADE_STORY_BOWSER_A2:
                switch (entry->state) {
                    case 0:
                        if ((s32)animGroupBaseAsync(entry->animFile, entry->imageType, NULL) == 0) {
                            break;
                        }
                        if (entry->paperPoseId >= 0) {
                            imgRelease(entry->image, entry->imageType);
                            animPaperPoseRelease(entry->paperPoseId);
                            entry->paperPoseId = -1;
                            entry->image = NULL;
                        }
                        entry->paperPoseId = animPaperPoseEntry(entry->animFile, entry->imageType);
                        animPoseSetMaterialFlagOn(entry->paperPoseId, ANIM_MATERIAL_FLAG_NO_BLEND | ANIM_MATERIAL_FLAG_NO_BLEND2);
                        imgEntry("fImg_peron", entry->imageType);
                        entry->image = imgNameToPtr("fImg_peron", entry->imageType);
                        entry->image->poseId = animPaperPoseGetId(entry->animFile, entry->imageType);
                        entry->image->animTime = animTimeGetTime(entry->imageType);
                        entry->image->animName = entry->animName;
                        imgClearVirtualPoint(entry->image);
                        switch (entry->type) {
                            case FADE_PAGE_FLIP_Z1_OFFSCREEN:
                                offscreenEntry("fOff_peron");
                                fadeCapture("fImg_peron", "fOff_peron", 0);
                                break;
                            case FADE_STORY_MARIO_A1:
                            case FADE_STORY_PEACH_A1:
                            case FADE_STORY_BOWSER_A1:
                                fadeCapture("fImg_peron", NULL, 2);
                                entry->image->camId = 10;
                                entry->image->dispCamId = 10;
#if VERSION <= VERSION_DEMO_JP
                                psndSFXOn(SFX_NAME_WORD("SFX_OFF_CHANGE_STORY1"));
#else
                                psndSFXOn(SFX_NAME_WORD(0x403B4));
#endif
                                break;
                            case FADE_STORY_MARIO_A2:
                            case FADE_STORY_PEACH_A2:
                            case FADE_STORY_BOWSER_A2:
                                fadeCapture("fImg_peron", NULL, 2);
                                entry->image->camId = 9;
                                entry->image->dispCamId = 9;
                                break;
                            default:
                                fadeCapture("fImg_peron", NULL, 2);
                                break;
                        }
                        entry->state++;
                        break;
                    case 1:
                        if (entry->image->loopTimes >= 1.0f) {
                            switch (entry->type) {
                                case FADE_STORY_MARIO_A1:
                                case FADE_STORY_PEACH_A1:
                                case FADE_STORY_BOWSER_A1:
                                case FADE_STORY_MARIO_A2:
                                case FADE_STORY_PEACH_A2:
                                case FADE_STORY_BOWSER_A2:
                                    entry->image->animTime = animTimeGetTime(entry->imageType);
                                    entry->image->animName = "A_2";
                                    break;
                                default:
                                    entry->flags |= FADE_ENTRY_FINISHED;
                                    break;
                            }
                            entry->state++;
                        }
                        break;
                    case 2:
                        if (entry->image->loopTimes >= 1.0f) {
                            entry->flags |= FADE_ENTRY_FINISHED;
                            entry->state++;
                        }
                        break;
                }
                break;
            case FADE_PAGE_FLIP_A1:
            case FADE_PAGE_FLIP_A1_OFFSCREEN:
            case FADE_STORY_MARIO_A3:
            case FADE_STORY_PEACH_A3:
            case FADE_STORY_BOWSER_A3:
                switch (entry->state) {
                    case 0:
#ifdef TARGET_PC
                        if (portRemakeRoomLitHold()) {
                            break; /* (the page turning onto a remake room: the last page kept up until it is lit) */
                        }
#endif
                        entry->image = imgNameToPtr("fImg_peron", entry->imageType);
                        entry->image->poseId = animPaperPoseGetId(entry->animFile, entry->imageType);
                        entry->image->animTime = animTimeGetTime(entry->imageType);
                        entry->image->animName = entry->animName;
                        imgClearVirtualPoint(entry->image);
                        switch (entry->type) {
                            case FADE_STORY_MARIO_A3:
                            case FADE_STORY_PEACH_A3:
                            case FADE_STORY_BOWSER_A3:
#if VERSION <= VERSION_DEMO_JP
                                psndSFXOn(SFX_NAME_WORD("SFX_OFF_CHANGE_STORY2"));
#else
                                psndSFXOn(SFX_NAME_WORD(0x403B5));
#endif
                                break;
                            case FADE_PAGE_FLIP_A1:
                            case FADE_PAGE_FLIP_A1_OFFSCREEN:
#if VERSION <= VERSION_DEMO_JP
                                psndSFXOn(SFX_NAME_WORD("SFX_OFF3_MAP_CHANGE1"));
#else
                                psndSFXOn(SFX_NAME_WORD(0x40365));
#endif
                                break;
                        }
                        entry->state++;
                        break;
                    case 1:
                        if (entry->image->loopTimes >= 1.0f) {
                            entry->flags |= FADE_ENTRY_FINISHED;
                            imgRelease(entry->image, entry->imageType);
                            animPaperPoseRelease(entry->paperPoseId);
                            entry->paperPoseId = -1;
                            entry->image = NULL;
                            if (entry->type == FADE_PAGE_FLIP_A1_OFFSCREEN) {
                                offscreenDelete("fOff_peron");
                            }
                            entry->state++;
                        }
                        break;
                }
                break;
            case FADE_CURTAIN_VERTICAL_A1:
                switch (entry->state) {
                    case 0:
                        if ((s32)animGroupBaseAsync(entry->animFile, entry->imageType, NULL) == 0) {
                            break;
                        }
                        if (entry->poseId >= 0) {
                            animPoseRelease(entry->poseId);
                        }
                        entry->poseId = animPoseEntry(entry->animFile, entry->imageType);
                        animPoseSetMaterialFlagOn(entry->poseId, ANIM_MATERIAL_FLAG_NO_BLEND | ANIM_MATERIAL_FLAG_NO_BLEND2);
                        animPoseSetAnim(entry->poseId, entry->animName, TRUE);
                        entry->animColor = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
                        animPoseSetMaterialFlagOff(entry->poseId, ANIM_MATERIAL_FLAG_EVT_COLOR);
                        entry->state++;
                    case 1:
                        animPoseMain(entry->poseId);
                        if (animPoseGetLoopTimes(entry->poseId) >= 1.0f) {
                            entry->flags |= FADE_ENTRY_FINISHED;
                            entry->state++;
                        }
                        break;
                    case 2:
                        animPoseMain(entry->poseId);
                        break;
                }
                break;
            case FADE_CURTAIN_VERTICAL_A2:
                switch (entry->state) {
                    case 0:
                        if ((s32)animGroupBaseAsync(entry->animFile, entry->imageType, NULL) == 0
#ifdef TARGET_PC
                            || portRemakeRoomLitHold() /* (the last curtain kept closed: room_lit_hold.h) */
#endif
                        ) {
                            break;
                        }
                        if (entry->poseId >= 0) {
                            animPoseRelease(entry->poseId);
                        }
                        entry->poseId = animPoseEntry(entry->animFile, entry->imageType);
                        animPoseSetMaterialFlagOn(entry->poseId, ANIM_MATERIAL_FLAG_NO_BLEND | ANIM_MATERIAL_FLAG_NO_BLEND2);
                        animPoseSetAnim(entry->poseId, entry->animName, TRUE);
                        entry->animColor = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
                        animPoseSetMaterialFlagOff(entry->poseId, ANIM_MATERIAL_FLAG_EVT_COLOR);
                        entry->state++;
                    case 1:
                        if (animPoseGetLoopTimes(entry->poseId) >= 0.5f) {
                            entry->animColor.r *= 0.98f;
                            entry->animColor.g *= 0.98f;
                            entry->animColor.b *= 0.98f;
                            animPoseSetMaterialEvtColor(entry->poseId, entry->animColor);
                            animPoseSetMaterialFlagOn(entry->poseId, ANIM_MATERIAL_FLAG_EVT_COLOR);
                        }
                        animPoseMain(entry->poseId);
                        if (animPoseGetLoopTimes(entry->poseId) >= 1.0f) {
                            entry->flags |= FADE_ENTRY_FINISHED;
                            entry->state++;
                            animPoseRelease(entry->poseId);
                            entry->poseId = -1;
                        }
                        break;
                }
                break;
            case FADE_CURTAIN_SIDES_A1_3D:
            case FADE_CURTAIN_SIDES_A2_3D:
            case FADE_CURTAIN_SIDES_Z1_3D:
            case FADE_CURTAIN_SIDES_A1:
            case FADE_CURTAIN_SIDES_A2:
            case FADE_CURTAIN_CENTER_A1_3D:
            case FADE_CURTAIN_CENTER_A2_3D:
            case FADE_CURTAIN_CENTER_Z2_3D:
            case FADE_CURTAIN_CENTER_Z1_3D:
            case FADE_CURTAIN_ENTER_3D:
            case FADE_CURTAIN_CENTER_A1:
            case FADE_CURTAIN_CENTER_A2:
            case FADE_CURTAIN_CENTER_Z2:
            case FADE_CURTAIN_CENTER_Z1:
            case FADE_CURTAIN_ENTER:
            case FADE_PAGE_FLIP_FOUR:
            case FADE_CURTAIN_SIDES_A1_TOP:
            case FADE_CURTAIN_SIDES_A2_TOP:
                switch (entry->state) {
                    case 0:
                        if ((s32)animGroupBaseAsync(entry->animFile, entry->imageType, NULL) == 0
#ifdef TARGET_PC
                            /* (a curtain opening onto a remake room: the last one kept closed until the room is
                               lit, room_lit_hold.h) */
                            || ((entry->type == FADE_CURTAIN_SIDES_A2 || entry->type == FADE_CURTAIN_SIDES_A2_3D ||
                                 entry->type == FADE_CURTAIN_SIDES_A2_TOP || entry->type == FADE_CURTAIN_CENTER_A1 ||
                                 entry->type == FADE_CURTAIN_CENTER_A1_3D) &&
                                portRemakeRoomLitHold())
#endif
                        ) {
                            break;
                        }
                        switch (entry->type) {
                            case FADE_CURTAIN_SIDES_A1_3D:
                            case FADE_CURTAIN_SIDES_A1:
                            case FADE_CURTAIN_SIDES_A1_TOP:
#if VERSION <= VERSION_DEMO_JP
                                entry->sfxId = psndSFXOn(SFX_NAME_WORD("SFX_OFF_BTL_KORTESS_CHANGE1"));
#else
                                entry->sfxId = psndSFXOn(SFX_NAME_WORD(0x40325));
#endif
                                break;
                            case FADE_CURTAIN_SIDES_A2_3D:
                            case FADE_CURTAIN_SIDES_A2:
                            case FADE_CURTAIN_SIDES_A2_TOP:
#if VERSION <= VERSION_DEMO_JP
                                entry->sfxId = psndSFXOn(SFX_NAME_WORD("SFX_OFF_BTL_KORTESS_CHANGE2"));
#else
                                entry->sfxId = psndSFXOn(SFX_NAME_WORD(0x40326));
#endif
                                break;
                            case FADE_CURTAIN_CENTER_A1_3D:
                            case FADE_CURTAIN_CENTER_A1:
#if VERSION <= VERSION_DEMO_JP
                                entry->sfxId = psndSFXOn(SFX_NAME_WORD("SFX_OFF_STG_START_CURTAIN_UP1"));
#else
                                entry->sfxId = psndSFXOn(SFX_NAME_WORD(0x40321));
#endif
                                break;
                            case FADE_CURTAIN_CENTER_A2_3D:
                            case FADE_CURTAIN_CENTER_A2:
#if VERSION <= VERSION_DEMO_JP
                                entry->sfxId = psndSFXOn(SFX_NAME_WORD("SFX_OFF_STG_START_CURTAIN_DOWN1"));
#else
                                entry->sfxId = psndSFXOn(SFX_NAME_WORD(0x40322));
#endif
                                break;
                        }
                        if (entry->poseId >= 0) {
                            animPoseRelease(entry->poseId);
                        }
                        entry->poseId = animPoseEntry(entry->animFile, entry->imageType);
                        animPoseSetMaterialFlagOn(entry->poseId, ANIM_MATERIAL_FLAG_NO_BLEND | ANIM_MATERIAL_FLAG_NO_BLEND2);
                        animPoseSetAnim(entry->poseId, entry->animName, TRUE);
                        entry->state++;
                        if (entry->type == FADE_CURTAIN_ENTER_3D || entry->type == FADE_CURTAIN_ENTER) {
                            entry->scale = 3.0f;
                            entry->scaleTimer = 0;
                        }
                    case 1:
                        animPoseMain(entry->poseId);
                        if (entry->type == FADE_CURTAIN_ENTER_3D || entry->type == FADE_CURTAIN_ENTER) {
                            if (!(entry->flags & FADE_ENTRY_FAST)) {
                                if (entry->scaleTimer < FPS_FRAMES(180)) {
                                    entry->scale = intplGetValue(12, 3.0f, 1.0f, ++entry->scaleTimer, FPS_FRAMES(180));
                                }
                            } else {
                                if (entry->scaleTimer < FPS_FRAMES(90)) {
                                    entry->scale = intplGetValue(12, 1.5f, 1.0f, ++entry->scaleTimer, FPS_FRAMES(90));
                                }
                            }
                        }
                        if (animPoseGetLoopTimes(entry->poseId) >= 1.0f) {
                            if (entry->type == FADE_CURTAIN_ENTER_3D || entry->type == FADE_CURTAIN_ENTER) {
                                if (!(entry->flags & FADE_ENTRY_FAST)) {
                                    if (entry->scaleTimer == FPS_FRAMES(180)) {
                                        entry->flags |= FADE_ENTRY_FINISHED;
                                        entry->state++;
                                    }
                                } else {
                                    if (entry->scaleTimer == FPS_FRAMES(90)) {
                                        entry->flags |= FADE_ENTRY_FINISHED;
                                        entry->state++;
                                    }
                                }
                            } else {
                                entry->flags |= FADE_ENTRY_FINISHED;
                                entry->state++;
                                psndSFXOff(entry->sfxId);
                                if (entry->type == FADE_CURTAIN_SIDES_A2_3D || entry->type == FADE_CURTAIN_SIDES_A2 || entry->type == FADE_CURTAIN_SIDES_A2_TOP) {
                                    animPoseRelease(entry->poseId);
                                    entry->poseId = -1;
                                }
                            }
                        }
                        break;
                    case 2:
                        if (entry->poseId >= 0) {
                            animPoseMain(entry->poseId);
                        }
                        break;
                }
                break;
            case FADE_CURTAIN_LEAVE_3D:
            case FADE_CURTAIN_LEAVE:
                switch (entry->state) {
                    case 0:
                        entry->scale = 1.0f;
                        entry->scaleTimer = 0;
                        entry->state++;
                    case 1:
                        animPoseMain(entry->poseId);
                        if (entry->scaleTimer < FPS_FRAMES(120)) {
                            entry->scale = intplGetValue(12, 1.0f, 3.0f, ++entry->scaleTimer, FPS_FRAMES(120));
                        } else {
                            entry->flags |= FADE_ENTRY_FINISHED;
                            entry->state++;
                            animPoseRelease(entry->poseId);
                            entry->poseId = -1;
                        }
                        break;
                }
                break;
        }
        switch (entry->type) {
            case FADE_CURTAIN_VERTICAL_A1:
            case FADE_CURTAIN_VERTICAL_A2:
            case FADE_CURTAIN_CENTER_A1:
            case FADE_CURTAIN_CENTER_A2:
            case FADE_CURTAIN_CENTER_Z2:
            case FADE_CURTAIN_CENTER_Z1:
            case FADE_CURTAIN_LEAVE:
            case FADE_CURTAIN_ENTER:
                dispEntry(CAMERA_FADE, 0.0f, 0, disp_maku, entry);
                break;
            case FADE_CURTAIN_SIDES_A1:
            case FADE_CURTAIN_SIDES_A2:
            case FADE_CURTAIN_SIDES_A1_TOP:
            case FADE_CURTAIN_SIDES_A2_TOP:
                dispEntry(CAMERA_FADE2, 0.0f, 0, disp_maku, entry);
                break;
            case FADE_CURTAIN_SIDES_A1_3D:
            case FADE_CURTAIN_SIDES_A2_3D:
            case FADE_CURTAIN_SIDES_Z1_3D:
            case FADE_CURTAIN_CENTER_A1_3D:
            case FADE_CURTAIN_CENTER_A2_3D:
            case FADE_CURTAIN_CENTER_Z2_3D:
            case FADE_CURTAIN_CENTER_Z1_3D:
            case FADE_CURTAIN_LEAVE_3D:
            case FADE_CURTAIN_ENTER_3D:
            case FADE_PAGE_FLIP_FOUR:
                dispEntry(CAMERA_3D_IMAGE, 0.0f, 0, disp_maku, entry);
                break;
            case FADE_PAGE_FLIP_Z1:
            case FADE_PAGE_FLIP_A1:
            case FADE_PAGE_FLIP_Z1_OFFSCREEN:
            case FADE_PAGE_FLIP_A1_OFFSCREEN:
            case FADE_STORY_MARIO_A3:
            case FADE_STORY_MARIO_A1:
            case FADE_STORY_PEACH_A3:
            case FADE_STORY_PEACH_A1:
            case FADE_STORY_BOWSER_A3:
            case FADE_STORY_BOWSER_A1:
            case FADE_STORY_MARIO_A2:
            case FADE_STORY_PEACH_A2:
            case FADE_STORY_BOWSER_A2:
                if (entry->paperPoseId >= 0 && entry->callback) {
                    dispEntry(CAMERA_OFFSCREEN2, 0.0f, 0, entry->callback, entry->offparam);
                }
                break;
            case FADE_IN_BLACK_2D:
            case FADE_OUT_BLACK_2D:
            case FADE_COVER_BLACK_2D:
                dispEntry(CAMERA_2D, 1000.0f, 0, disp_texture, wp);
                break;
            case FADE_IN_SPOT_3D:
            case FADE_OUT_SPOT_3D:
            case FADE_IN_BLACK_3D:
            case FADE_OUT_BLACK_3D:
#if defined(TARGET_PC) && defined(TTYD_BACKEND_AURORA)
                /* PC port: the scene's depth passes run under it, not over it (include/driver/dispdrv.h) */
                portDispBeforePasses(disp_texture);
#endif
                dispEntry(CAMERA_3D, 0.0f, 7, disp_texture, wp);
                break;
            case FADE_PIPE_UP_A1:
            case FADE_PIPE_UP_A2:
            case FADE_PIPE_DOWN_A1:
            case FADE_PIPE_DOWN_A2:
            case FADE_PIPE_LEFT_A1:
            case FADE_PIPE_LEFT_A2:
            case FADE_PIPE_RIGHT_A1:
            case FADE_PIPE_RIGHT_A2:
                break;
            default:
                dispEntry(CAMERA_FADE, 0.0f, 0, disp_texture, wp);
                break;
        }
    }
    if (wp->flags & (FADE_WORK_TEC | FADE_WORK_SOFT_FOCUS)) {
        dispEntry(CAMERA_2D, 999.0f, 0, disp_tec, wp);
    }
    if (wp->flags & FADE_WORK_BLACK_SCREEN) {
        dispEntry(CAMERA_FADE, -100.0f, 0, disp_dummy_black, wp);
    }
    if (wp->flags & FADE_WORK_WHITE_OUT) {
#if defined(TARGET_PC) && defined(TTYD_BACKEND_AURORA)
        portDispBeforePasses(disp_dummy_black); /* PC port: as the 3D fades above */
#endif
        dispEntry(CAMERA_3D, 1000.0f, 7, disp_dummy_black, wp);
    }
}

/**
 * Draws slot 0's fade on the fade camera: the iris
 * or spot texture scaled around the spot position (growing with the fifth power of progress) or a flat colour,
 * and nothing more once a fade-in has finished.
 */
static void disp_texture(CameraId camId, void* param) {
    static u8 i4tex[1] ATTRIBUTE_ALIGN(32) = {0xFF}; // GX texture data; 32-aligned in every version
    FadeWork* work;
    CameraEntry* camera;
    f32 scale;
    f32 p;
    f32 size;
    Mtx mtx1;
    Mtx mtx2;
    Mtx mtx3;
    Mtx mtx4;
    GXTexObj obj;
    f32 proj[7];

    camera = camGetPtr(CAMERA_2D);
    work = wp;
    switch (work->entries[0].type) {
        case FADE_IN_IRIS:
        case FADE_IN_SPOT:
        case FADE_IN_SPOT_3D:
        case FADE_IN_BLACK:
        case FADE_IN_BLACK_2D:
        case FADE_IN_BLACK_3D:
            if (work->entries[0].flags & FADE_ENTRY_FINISHED) {
                return;
            }
    }
    GXGetProjectionv(proj);
    GXSetProjection(camera->projection, camera->projType);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, (GXLogicOp)7);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_C0, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_A0, GX_CA_TEXA, GX_CA_ZERO);
    GXSetCullMode(GX_CULL_BACK);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    switch (work->entries[0].type) {
        case FADE_IN_IRIS:
        case FADE_OUT_IRIS:
            GXLoadPosMtxImm(camera->view, 0);
            GXSetCurrentMtx(0);
            TEXGetGXTexObjFromPalette(wp->texture, &obj, 0);
            GXLoadTexObj(&obj, GX_TEXMAP0);
            if (!(work->entries[0].flags & FADE_ENTRY_FINISHED)) {
                p = work->entries[0].progress;
                scale = p * (p * (p * (100.0f * p * p)));
                PSMTXTrans(mtx1, 0.5f, 0.5f, 0.0f);
                PSMTXScale(mtx3, scale, scale, 1.0f);
                PSMTXTrans(mtx2, -0.5f, -0.5f, 0.0f);
                PSMTXConcat(mtx1, mtx3, mtx3);
                PSMTXConcat(mtx3, mtx2, work->entries[0].texMtx);
            } else if (work->entries[0].type == FADE_OUT_IRIS) {
                PSMTXTrans(work->entries[0].texMtx, 1.0f, 1.0f, 0.0f);
            }
            break;
        case FADE_IN_SPOT:
        case FADE_OUT_SPOT:
        case FADE_IN_SPOT_3D:
        case FADE_OUT_SPOT_3D:
            GXLoadPosMtxImm(camera->view, 0);
            GXSetCurrentMtx(0);
            TEXGetGXTexObjFromPalette(wp->texture, &obj, 1);
            GXLoadTexObj(&obj, GX_TEXMAP0);
            if (!(work->entries[0].flags & FADE_ENTRY_FINISHED)) {
                p = work->entries[0].progress;
                scale = p * (p * (p * (100.0f * p * p)));
                PSMTXTrans(mtx1, 0.5f, 0.5f, 0.0f);
                PSMTXScale(mtx3, scale, scale, 1.0f);
                PSMTXRotRad(mtx4, 'z', 0.017453292f * work->entries[0].rotation);
                PSMTXTrans(mtx2, -0.5f - work->entries[0].fadeSpotX / gp->fbWidth,
                           -0.5f + work->entries[0].fadeSpotY / gp->efbHeight, 0.0f);
                PSMTXConcat(mtx1, mtx3, mtx3);
                PSMTXConcat(mtx3, mtx4, mtx3);
                PSMTXConcat(mtx3, mtx2, work->entries[0].texMtx);
            } else if (work->entries[0].type == FADE_OUT_SPOT || work->entries[0].type == FADE_OUT_SPOT_3D) {
                PSMTXTrans(work->entries[0].texMtx, 1.0f, 1.0f, 0.0f);
            }
            break;
        case FADE_IN_BLACK:
        case FADE_OUT_BLACK:
        case FADE_IN_BLACK_2D:
        case FADE_OUT_BLACK_2D:
        case FADE_IN_BLACK_3D:
        case FADE_OUT_BLACK_3D:
            GXLoadPosMtxImm(camera->view, 0);
            GXSetCurrentMtx(0);
            GXInitTexObj(&obj, i4tex, 1, 1, GX_TF_I4, GX_CLAMP, GX_CLAMP, GX_FALSE);
            GXLoadTexObj(&obj, GX_TEXMAP0);
            PSMTXIdentity(work->entries[0].texMtx);
            work->entries[0].color.a = 255.0f * work->entries[0].progress;
#ifdef TARGET_PC
            if (portFadeFlash) { /* Less flashing: a flash's fade toned down (above) */
                work->entries[0].color.a = (u8)portRulesFlashAlpha(work->entries[0].color.a);
            }
#endif
            break;
        case FADE_COVER_BLACK_2D:
            GXLoadPosMtxImm(camera->view, 0);
            GXSetCurrentMtx(0);
            GXInitTexObj(&obj, i4tex, 1, 1, GX_TF_I4, GX_CLAMP, GX_CLAMP, GX_FALSE);
            GXLoadTexObj(&obj, GX_TEXMAP0);
            PSMTXIdentity(work->entries[0].texMtx);
            break;
    }
    GXLoadTexMtxImm(work->entries[0].texMtx, GX_TEXMTX0, GX_MTX2x4);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0);
    GXSetTevColor(GX_TEVREG0, work->entries[0].color);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    size = 304.0f;
#ifdef TARGET_PC
    {
        /* widescreen: every fade here reaches the widened frame's edges, on
         * the cameras whose x is scaled (the white flash before the title, the
         * 3D spot wipe) and on the fade cameras that are not. The iris and
         * spot ones keep a round hole where the 4:3 frame had it: the quad's
         * texture runs past 0..1 by as much as the frame is wider (clamped:
         * the wipe's own black), measured in the game's picture, which an
         * unscaled camera's 608 units stretch across the whole frame */
        const f32 sx = WIDE_X(size);
        f32 u0 = 0.0f, u1 = 1.0f;
        switch (work->entries[0].type) {
            case FADE_IN_IRIS:
            case FADE_OUT_IRIS:
            case FADE_IN_SPOT:
            case FADE_OUT_SPOT:
            case FADE_IN_SPOT_3D:
            case FADE_OUT_SPOT_3D: {
                const f32 scaled = portWidescreenScaleX();
                f32 span = WIDE_X(1.0f); /* the quad's half width over the game's picture's */
                if (scaled > 0.999f || scaled < -0.999f) {
                    span *= WIDE_X(1.0f); /* unscaled camera: its 608 units are the whole frame */
                }
                u0 = 0.5f - 0.5f * span;
                u1 = 0.5f + 0.5f * span;
                break;
            }
        }
        GXPosition3f32(-sx, size, 0.0f);
        GXTexCoord2f32(u0, 0.0f);
        GXPosition3f32(sx, size, 0.0f);
        GXTexCoord2f32(u1, 0.0f);
        GXPosition3f32(sx, -size, 0.0f);
        GXTexCoord2f32(u1, 1.0f);
        GXPosition3f32(-sx, -size, 0.0f);
        GXTexCoord2f32(u0, 1.0f);
        GXSetProjectionv(proj);
        return;
    }
#endif
    GXPosition3f32(-size, size, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(size, size, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXPosition3f32(size, -size, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(-size, -size, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXSetProjectionv(proj);
}

// FAKE: #pragma dont_inline on: keeps z out of line as in the target; without it z is inlined into disp_maku (206 -> 258 instructions)
#pragma dont_inline on
/**
 * Depth scale for the curtain animation drawn at a world position:
 * how its depth on the 3D camera compares with its depth on the fade camera, so it hides behind closer scenery.
 * 1 when the 3D camera is perspective.
 */
static f32 z(void) {
    FadeWork* work = wp;
    CameraEntry* camera;
    Vec pos;
    f32 base;
    f32 one = 1.0f;
    f32 pz;

    camera = camGetPtr(CAMERA_3D);
    if (camera->projType == GX_PERSPECTIVE) {
        return 1.0f;
    }
    camera = camGetPtr(CAMERA_FADE);
    PSMTXMultVec(camera->view, &work->entries[1].VirtualPos, &pos);
    pz = pos.z;
    base = camera->viewport[5] + (camera->viewport[5] - camera->viewport[4]) *
                                     ((1.0f / -pz) * (camera->projection[2][2] * pz + camera->projection[2][3]));
    camera = camGetPtr(CAMERA_3D);
    PSMTXMultVec(camera->view, &work->entries[1].VirtualPos, &pos);
    return (camera->viewport[5] + (camera->viewport[5] - camera->viewport[4]) *
                                      (one * (camera->projection[2][2] * pos.z + camera->projection[2][3]))) /
           base;
}

#pragma dont_inline reset

/**
 * Writes the far depth into the depth buffer over the whole camera view without touching colour,
 * so an animation drawn afterwards is never hidden by the scene.
 */
static void zFill(void) {
    static s32 depth_image[32] __attribute__((aligned(32))) = {
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};
    CameraEntry* camera;
    f32 y0, y1, x0, x1;
    f32 zpos;
    GXTexObj obj;
    Mtx mtx;

    camera = camGetCurPtr();
    y0 = (camera->near + camera->far) / 2.0f;
    y0 = y0 * (f32)tan(0.5f * ((6.2831855f * camera->fovY) / 360.0f));
    x1 = y0 * camera->aspect;
#ifdef TARGET_PC
    /* widescreen: the depth cleared to the widened frame's edges, not the 4:3 middle's (a little past them at
     * 16:9): wider, the curtain drawn after it failed its depth test past about 2.05:1 against what the scene
     * left there (the title's stage, its valance cut short of both edges) */
    x1 = WIDE_X(x1);
#endif
    y1 = -y0;
    x0 = -x1;
    GXInitTexObj(&obj, depth_image, 4, 4, GX_TF_Z8, GX_REPEAT, GX_REPEAT, GX_FALSE);
    GXLoadTexObj(&obj, GX_TEXMAP0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetZTexture(GX_ZT_REPLACE, GX_TF_Z8, 0);
    GXSetNumChans(0);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_OR, GX_ALWAYS, 0);
    GXSetZCompLoc(GX_TRUE);
    GXSetBlendMode(GX_BM_LOGIC, GX_BL_ONE, GX_BL_ZERO, GX_LO_COPY);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    GXSetColorUpdate(GX_FALSE);
    GXSetAlphaUpdate(GX_FALSE);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U8, 0);
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    PSMTXIdentity(mtx);
    GXLoadPosMtxImm(camera->view, 0);
    GXSetCurrentMtx(0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    zpos = -10000.0f;
    GXPosition3f32(x0, y0, zpos);
    GXTexCoord2u8(0, 0);
    GXPosition3f32(x1, y0, zpos);
    GXTexCoord2u8(1, 0);
    GXPosition3f32(x1, y1, zpos);
    GXTexCoord2u8(1, 1);
    GXPosition3f32(x0, y1, zpos);
    GXTexCoord2u8(0, 1);
    GXSetZTexture(GX_ZT_DISABLE, GX_TF_Z8, 0);
    GXSetColorUpdate(GX_TRUE);
}

/** Returns a * b + c; an inline helper of disp_maku. */
static inline f32 fadeMadd(f32 a, f32 b, f32 c) {
    return a * b + c;
}
/**
 * Draws slot 1's curtain or stage animation (maku is Japanese for curtain) on its camera,
 * scaled to the screen and offset by fadeSetAnimOfsPos or placed at the virtual world position,
 * with the depth set up by z or zFill.
 */
static void disp_maku(CameraId camId, void* param) {
    FadeEntry* entry = param;
    CameraEntry* camera;
    f32 scale, depth, sx, mag;
    Mtx mtx;
    Mtx mtx2;
    Vec dist;
    Vec dir;

    camera = camGetPtr(camId);
    switch (entry->type) {
        case FADE_CURTAIN_VERTICAL_A2:
        case FADE_CURTAIN_SIDES_A2_3D:
        case FADE_CURTAIN_SIDES_A2:
        case FADE_CURTAIN_SIDES_A2_TOP:
            if (entry->flags & FADE_ENTRY_FINISHED) {
                return;
            }
    }
    switch (entry->type) {
        case FADE_CURTAIN_VERTICAL_A1:
        case FADE_CURTAIN_VERTICAL_A2:
        case FADE_CURTAIN_SIDES_A1_3D:
        case FADE_CURTAIN_SIDES_A2_3D:
        case FADE_CURTAIN_SIDES_Z1_3D:
        case FADE_CURTAIN_SIDES_A1:
        case FADE_CURTAIN_SIDES_A2:
        case FADE_CURTAIN_CENTER_A1_3D:
        case FADE_CURTAIN_CENTER_A2_3D:
        case FADE_CURTAIN_CENTER_Z2_3D:
        case FADE_CURTAIN_CENTER_Z1_3D:
        case FADE_CURTAIN_LEAVE_3D:
        case FADE_CURTAIN_ENTER_3D:
        case FADE_CURTAIN_CENTER_A1:
        case FADE_CURTAIN_CENTER_A2:
        case FADE_CURTAIN_CENTER_Z2:
        case FADE_CURTAIN_CENTER_Z1:
        case FADE_CURTAIN_LEAVE:
        case FADE_CURTAIN_ENTER:
        case FADE_PAGE_FLIP_FOUR:
        case FADE_CURTAIN_SIDES_A1_TOP:
        case FADE_CURTAIN_SIDES_A2_TOP:
            break;
        default:
            return;
    }
    if (entry->poseId < 0) {
        return;
    }
#if defined(TARGET_PC) && defined(TTYD_BACKEND_AURORA)
    fadePoseInBetween(entry->poseId); /* (at 144 Hz: posed at the in-between moment, above) */
#endif
    if (entry->flags & FADE_ENTRY_VIRTUAL_POS) {
        camera = camGetPtr(CAMERA_3D);
        depth = camera->fovY;
        depth *= 0.5f;
        mag = depth / 180.0f; // half the vertical field of view, in units of pi
        depth = tan(3.141592f * mag);
        depth = 24.0f / depth;
        PSVECSubtract(&camGetPtr(CAMERA_3D)->cameraPos, &entry->VirtualPos, &dist);
        camera = camGetPtr(CAMERA_3D);
        dir = *(Vec*)camera->view[2];
        PSVECNormalize(&dir, &dir);
        dist.x *= dir.x;
        dist.y *= dir.y;
        dist.z *= dir.z;
        mag = PSVECMag(&dist);
        scale = mag / depth;
        depth = depth - mag;
        animPoseSetGXFunc(entry->poseId, NULL, FALSE);
        GXSetZScaleOffset(z(), 0.0f);
    } else {
        scale = entry->scale;
        depth = 0.0f;
        zFill();
    }
    PSMTXTrans(mtx, 64.0f * (fadeMadd(entry->animOffsetX, scale, 0.0f) / gp->fbWidth),
               48.0f * (fadeMadd(entry->animOffsetY, scale, 0.0f) / gp->efbHeight), depth);
    PSMTXTrans(mtx2, -32.0f, 24.0f, 0.0f);
    PSMTXConcat(mtx, mtx2, mtx);
    sx = 608.0f / gp->fbWidth;
    /* (PC port, widescreen: the 3D curtains reach the frame's edges by the WIDE_X scale below, once; a second
     * stretch here made their pleats wider than the fade camera's curtains) */
    PSMTXScale(mtx2, sx, 480.0f / gp->efbHeight, sx);
    PSMTXConcat(mtx, mtx2, mtx);
    PSMTXTrans(mtx2, 32.0f, -24.0f, 0.0f);
    PSMTXConcat(mtx, mtx2, mtx);
#ifdef TARGET_PC
    /* widescreen: the 3D curtains (the closed curtain behind the memory card
     * and file screens, the stage curtains) are drawn on the image camera,
     * whose x is scaled: widened by the edge scale (include/wide_x.h), they
     * span the widened frame as on the unscaled fade cameras, pleats a
     * little wider, instead of a 4:3 curtain between black bars. Not the
     * page flip, nor curtains placed in the world. */
    if (camId == CAMERA_3D_IMAGE && entry->type != FADE_PAGE_FLIP_FOUR && !(entry->flags & FADE_ENTRY_VIRTUAL_POS)) {
        PSMTXScale(mtx2, WIDE_X(1.0f), 1.0f, 1.0f);
        PSMTXConcat(mtx2, mtx, mtx);
    }
#endif
#if defined(TARGET_PC) && defined(TTYD_BACKEND_AURORA)
    /* widescreen: the title's side curtains (on the unscaled fade camera) reach the frame's edges at 16:9 but
     * end short of them wider than that (21:9 and on): moved out from the middle with the frame's width past
     * 16:9, so they keep reaching the edges */
    if (camId == CAMERA_FADE2 &&
        (entry->type == FADE_CURTAIN_SIDES_A1_TOP || entry->type == FADE_CURTAIN_SIDES_A2_TOP)) {
        const f32 k = portWidescreenAspect() / (16.0f / 9.0f);
        if (k > 1.0f) {
            PSMTXScale(mtx2, k, 1.0f, 1.0f);
            PSMTXConcat(mtx2, mtx, mtx);
        }
    }
#endif
    animPoseDrawMtx(entry->poseId, mtx, 1, 0.0f, scale);
    animPoseDrawMtx(entry->poseId, mtx, 2, 0.0f, scale);
    animPoseDrawMtx(entry->poseId, mtx, 3, 0.0f, scale);
    sysWaitDrawSync();
}

/**
 * Stand-in for a function the linker stripped: it is in no version's symbols and nothing calls it,
 * so the link drops it; it only creates pi in the file's float pool at this point.
 */
// FAKE: uncalled stand-in for a stripped function; puts pi ahead of 0.5f and 180.0f in .sdata2
void fadeStrippedPool(f32* f) {
    f[0] = 3.141592f;
}

/** The colour whose alpha is a (0..1 scaled to 0..255), used for the tec overlay's fade. */
static inline GXColor fadeTecAlpha(f32 a) {
    GXColor c = (GXColor){0, 0, 0, 0};
    c.a = 255.0f * a;
    return c;
}

/**
 * Draws the tec or soft-focus overlay as a full-screen texture on the 2D camera,
 * fading the tec overlay in or out by 0.04 per frame when asked to.
 */
static void disp_tec(CameraId camId, void* param) {
    CameraEntry* camera;
    GXTexObj obj;

    camera = camGetPtr(camId);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, (GXLogicOp)7);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    if (wp->flags & FADE_WORK_TEC) {
        TEXGetGXTexObjFromPalette(wp->texture, &obj, 2);
        GXLoadTexObj(&obj, GX_TEXMAP0);
    } else {
        TEXGetGXTexObjFromPalette(wp->texture, &obj, 3);
        GXLoadTexObj(&obj, GX_TEXMAP0);
    }
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_A0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_ZERO);
    if (wp->flags & FADE_WORK_TEC) {
        GXSetTevColor(GX_TEVREG0, (GXColor){0x19, 0x23, 0x2A, 0xFF});
    } else {
        GXSetTevColor(GX_TEVREG0, (GXColor){0xE6, 0xE6, 0xE6, 0xFF});
    }
    if (wp->flags & (FADE_WORK_TEC_SOFT_IN | FADE_WORK_TEC_SOFT_OUT)) {
#ifdef TARGET_PC
        /* the soft edge fades in each draw: as it was after a frame drawn between the game's (else twice as fast) */
        portInterpKeep(&wp->softness, sizeof(wp->softness));
        portInterpKeep(&wp->flags, sizeof(wp->flags));
        /* and the steps of the game frames left undrawn since the one drawn before (port/toggles.h portDrawFrames) */
        wp->softness += (wp->flags & FADE_WORK_TEC_SOFT_IN ? 0.04f : -0.04f) * (f32)(portDrawFrames() - 1);
#endif
        if (wp->flags & FADE_WORK_TEC_SOFT_IN) {
            wp->softness += 0.04f;
            if (wp->softness > 1.0f) {
                wp->softness = 1.0f;
                wp->flags &= ~FADE_WORK_TEC_SOFT_IN;
            }
        } else {
            wp->softness -= 0.04f;
            if (wp->softness < 0.0f) {
                wp->softness = 0.0f;
                wp->flags &= ~FADE_WORK_TEC_SOFT_OUT;
                wp->flags &= ~(FADE_WORK_TEC | FADE_WORK_SOFT_FOCUS);
            }
        }
        GXSetTevColor(GX_TEVREG1, fadeTecAlpha(wp->softness));
        GXSetNumTevStages(2);
        GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
        GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_CPREV);
        GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_APREV, GX_CA_A1, GX_CA_ZERO);
    }
    GXSetCullMode(GX_CULL_BACK);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXLoadPosMtxImm(camera->view, 0);
    GXSetCurrentMtx(0);
#ifdef TARGET_PC
    {
        /* widescreen: the monitor's frame (the texture's left half, mirrored for the right) at the widened
         * frame's edges, its corners unstretched, and the clear middle column (u 1) across the gap between
         * them: the whole frame seen through TEC's monitor, not a 4:3 monitor with the room beside it
         * (include/wide_x.h). The game's own quad with the 4:3 frame. */
        const s16 e = (s16)(WIDE_X(308.0f) + 1.0f);
        if (e > 309) {
            const s16 in = (s16)(e - 308);
            GXBegin(GX_QUADS, GX_VTXFMT0, 12);
            GXPosition3s16(-e, 244, 0);
            GXTexCoord2f32(0.0f, 0.0f);
            GXPosition3s16(-in, 244, 0);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3s16(-in, -244, 0);
            GXTexCoord2f32(1.0f, 2.0f);
            GXPosition3s16(-e, -244, 0);
            GXTexCoord2f32(0.0f, 2.0f);
            GXPosition3s16(-in, 244, 0);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3s16(in, 244, 0);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3s16(in, -244, 0);
            GXTexCoord2f32(1.0f, 2.0f);
            GXPosition3s16(-in, -244, 0);
            GXTexCoord2f32(1.0f, 2.0f);
            GXPosition3s16(in, 244, 0);
            GXTexCoord2f32(1.0f, 0.0f);
            GXPosition3s16(e, 244, 0);
            GXTexCoord2f32(2.0f, 0.0f);
            GXPosition3s16(e, -244, 0);
            GXTexCoord2f32(2.0f, 2.0f);
            GXPosition3s16(in, -244, 0);
            GXTexCoord2f32(1.0f, 2.0f);
            GXEnd();
            return;
        }
    }
#endif
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3s16(-308, 244, 0);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3s16(308, 244, 0);
    GXTexCoord2f32(2.0f, 0.0f);
    GXPosition3s16(308, -244, 0);
    GXTexCoord2f32(2.0f, 2.0f);
    GXPosition3s16(-308, -244, 0);
    GXTexCoord2f32(0.0f, 2.0f);
}

/**
 * Draws a black (while a pipe transition holds the screen black) or white rectangle over the whole camera view,
 * for the black screen and the white-out cover.
 */
static void disp_dummy_black(CameraId camId, void* param) {
    CameraEntry* camera;
    f32 proj[7];

    camera = camGetPtr(CAMERA_FADE);
    GXGetProjectionv(proj);
    GXSetProjection(camera->projection, camera->projType);
    GXSetZCompLoc(GX_FALSE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, (GXLogicOp)7);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    if (wp->flags & FADE_WORK_BLACK_SCREEN) {
        GXSetChanMatColor(GX_COLOR0A0, (GXColor){0x00, 0x00, 0x00, 0xFF});
    } else {
        GXSetChanMatColor(GX_COLOR0A0, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    }
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXLoadPosMtxImm(camera->view, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(GX_CULL_BACK);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
#ifdef TARGET_PC
    {
        /* widescreen: the white-out is drawn on the 3D camera, whose x is
         * scaled; it reaches the widened frame's edges (include/wide_x.h) */
        const s16 x = (s16)(WIDE_X(32.0f) + 1.0f);
        GXPosition3s16(-x, 24, 0);
        GXPosition3s16(x, 24, 0);
        GXPosition3s16(x, -24, 0);
        GXPosition3s16(-x, -24, 0);
    }
#else
    GXPosition3s16(-32, 24, 0);
    GXPosition3s16(32, 24, 0);
    GXPosition3s16(32, -24, 0);
    GXPosition3s16(-32, -24, 0);
#endif
    GXSetProjectionv(proj);
}

/**
 * Tells whether the most recently started fade has finished (TRUE when none was started);
 * scripts and sequences wait on it.
 */
BOOL PORT_HOOKABLE(fadeIsFinish)(void) {
    FadeEntry* entry;

    if (wp->lastEntryId == -1) {
        return TRUE;
    }
    entry = &wp->entries[wp->lastEntryId];
    return (entry->flags >> 1) & 1; // FADE_ENTRY_FINISHED
}

#ifdef TARGET_PC
/* PC port: the file select's buttons (seq_load.c's loadMain and loadMouse) wait for the menu to show, not for the
 * curtain over it to finish: the latest fade is done, or it is a curtain opening (the side curtains, or the
 * remake's rising curtain in their place, fadeEntry above) at least half open. The remake's curtain rises
 * slower than the side curtains part, so waiting for it to finish kept the menu deaf for longer than the
 * GameCube look (Y: Backups dropped). */
BOOL portFadeMenuShown(void) {
    FadeEntry* entry;

    if (fadeIsFinish()) {
        return TRUE;
    }
    entry = &wp->entries[wp->lastEntryId];
    switch (entry->type) {
        case FADE_CURTAIN_SIDES_A2:
        case FADE_CURTAIN_SIDES_A2_3D:
        case FADE_CURTAIN_VERTICAL_A2:
        case FADE_CURTAIN_CENTER_A1: /* (the remake's title's way in: port/include/port/remake_fileselect.h) */
            return entry->state >= 1 && entry->poseId >= 0 && animPoseGetLoopTimes(entry->poseId) >= 0.5f;
        case FADE_CURTAIN_CENTER_A2: /* (its border lifting after it: the files are open already) */
            return TRUE;
        default:
            return FALSE;
    }
}

/* a loaded file's room live, the fade into it over (seq_mapchange.c's key_off): a curtain of the file select's
 * closing kinds (the side curtains or the remake's falling curtain in their place, the stage curtain's A_2, which the
 * GameCube's model plays as a fall, the title's top sides) still up over the room is lifted, and said. A file's room
 * opens with its own curtain (continueGame: the side curtains' opening) in the same slot, so this finds one only
 * when something closed it again after (0.6.0: the stage curtain's fall on the file select, Android) */
void portFadeCurtainOpenGuard(void) {
    static const s32 ids[] = {1, 4};
    s32 i;
    if (wp == NULL) {
        return;
    }
    for (i = 0; i < 2; i++) {
        const FadeEntry* entry = &wp->entries[ids[i]];
        if (!(entry->flags & FADE_ENTRY_ACTIVE)) {
            continue;
        }
        switch (entry->type) {
            case FADE_CURTAIN_SIDES_A1:
            case FADE_CURTAIN_SIDES_A1_TOP:
            case FADE_CURTAIN_SIDES_Z1_3D:
            case FADE_CURTAIN_VERTICAL_A1:
            case FADE_CURTAIN_CENTER_A2:
                printf("[curtain] a loaded file's room under a closed curtain (fade %d, slot %d): raised\n",
                       (int)entry->type, (int)ids[i]);
                fflush(stdout);
                fadeReset(ids[i]);
                if (wp->lastEntryId == ids[i]) {
                    wp->lastEntryId = -1; /* (a reset slot never finishes: fadeIsFinish's "no fade" instead) */
                }
                break;
            default:
                break;
        }
    }
}
#endif

/** Stops fade slot id at once: releases its animation poses and captured image and resets it to the defaults. */
void PORT_HOOKABLE(fadeReset)(s32 id) {
    FadeEntry* entry;

    entry = &wp->entries[id];
    if (entry->poseId >= 0) {
        animPoseRelease(entry->poseId);
    }
    if (entry->paperPoseId >= 0) {
        animPaperPoseRelease(entry->paperPoseId);
    }
    if (entry->image) {
        imgRelease(entry->image, entry->imageType);
    }
    memset(entry, 0, sizeof(FadeEntry));
    entry->poseId = -1;
    entry->paperPoseId = -1;
    entry->fadeSpotX = 0.0f;
    entry->fadeSpotY = 0.0f;
    entry->animOffsetX = 0.0f;
    entry->animOffsetY = 0.0f;
    entry->scale = 1.0f;
}

/** Returns fade.tpl; the name entry screen draws its frame textures from it. */
TEXPalette* PORT_HOOKABLE(fadeGetTpl)(void) {
    return wp->texture;
}

/** Makes the next curtain or stage animation in slot 1 play fast; used by the title screen. */
void PORT_HOOKABLE(fadeSetNarrowFast)(void) {
    wp->entries[1].flags |= FADE_ENTRY_FAST;
}

#ifdef PORT_MODS
#include "port/hooks/src_driver_fadedrv.inc"
#endif
