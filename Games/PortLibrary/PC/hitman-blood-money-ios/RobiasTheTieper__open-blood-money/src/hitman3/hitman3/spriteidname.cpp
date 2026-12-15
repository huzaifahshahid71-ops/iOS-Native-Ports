#include "hitman3/hitman3/spriteidname.h"
#include "engine/drawing/zprimcontrolbase.h"

static const uint32 OSD_SPRITE_DRAWMODE_ALPHA =
    PRIMDRAWMODE_FORCE_NO_ZWRITE | PRIMDRAWMODE_NO_ZTEST | PRIMDRAWMODE_ALPHA_BLEND;
static const uint32 OSD_SPRITE_DRAWMODE_MULTIPLY =
    PRIMDRAWMODE_MULTIPLY | PRIMDRAWMODE_FORCE_NO_ZWRITE | PRIMDRAWMODE_NO_ZTEST;

SSpriteIdName g_asSpriteIdName[17] = {
    { SI_W_M4A1_COSTUM, "tex:UserInterface/OSD/UI_all_weapons#M4A1_costum", OSD_SPRITE_DRAWMODE_ALPHA, true, SPRITETYPE_ARRAY_UV },
    { SI_W_MP5_COSTUM, "tex:UserInterface/OSD/UI_all_weapons#MP5_costum", OSD_SPRITE_DRAWMODE_ALPHA, true, SPRITETYPE_ARRAY_UV },
    { SI_W_PISTOL_COSTUM, "tex:UserInterface/OSD/UI_all_weapons#PISTOL_costum", OSD_SPRITE_DRAWMODE_ALPHA, true, SPRITETYPE_ARRAY_UV },
    { SI_W_WA2000_COSTUM, "tex:UserInterface/OSD/UI_all_weapons#WA2000_costum", OSD_SPRITE_DRAWMODE_ALPHA, true, SPRITETYPE_ARRAY_UV },
    { SI_W_SPAS_12_COSTUM, "tex:UserInterface/OSD/UI_all_weapons#SPAS12_costum", OSD_SPRITE_DRAWMODE_ALPHA, true, SPRITETYPE_ARRAY_UV },
    { SI_HEALTH_BAR, "tex:UserInterface/OSD/ui_health_stealth_bars#health_bar", OSD_SPRITE_DRAWMODE_ALPHA, true, SPRITETYPE_ARRAY_RAW },
    { SI_TENSE_BAR, "tex:UserInterface/OSD/ui_health_stealth_bars#tricolor_bar_01", OSD_SPRITE_DRAWMODE_ALPHA, true, SPRITETYPE_ARRAY_RAW },
    { SI_COMPASS, "tex:UserInterface/OSD/ui_compass#CompassScale", OSD_SPRITE_DRAWMODE_ALPHA, true, SPRITETYPE_ARRAY_RAW },
    { SI_SECOVERLAY1, "tex:UserInterface/OSD/UI_SecuritycamOverlay#Blue", OSD_SPRITE_DRAWMODE_MULTIPLY, true, SPRITETYPE_ARRAY_RAW },
    { SI_SECOVERLAY2, "tex:UserInterface/OSD/UI_SecuritycamOverlay#Green", OSD_SPRITE_DRAWMODE_MULTIPLY, true, SPRITETYPE_ARRAY_RAW },
    { SI_SECOVERLAY3, "tex:UserInterface/OSD/UI_SecuritycamOverlay#Red", OSD_SPRITE_DRAWMODE_MULTIPLY, true, SPRITETYPE_ARRAY_RAW },
    { SI_ITEM, "tex:UserInterface/OSD/UI_all_weapons#item_01", OSD_SPRITE_DRAWMODE_ALPHA, true, SPRITETYPE_ARRAY_UV },
    { SI_CLOSECOMBAT, "tex:UserInterface/OSD/UI_all_weapons#close_combat_icon_01", OSD_SPRITE_DRAWMODE_ALPHA, true, SPRITETYPE_ARRAY_UV },
    { SI_CROSSHAIRS, "tex:Bitmaps/OSD/Pointers_01_OSD_H3#Ingame Pointers", OSD_SPRITE_DRAWMODE_ALPHA, true, SPRITETYPE_ARRAY_RAW },
    { SI_XBOXL_FRIENDREQUEST, "tex:UserInterface/Icons/Xbox_live_icons#FriendInviteReceived_v1", OSD_SPRITE_DRAWMODE_ALPHA, true, SPRITETYPE_ARRAY_UV },
    { SI_XBOXL_GAMEINVITE, "tex:UserInterface/Icons/Xbox_live_icons#GameInviteReceived_v1", OSD_SPRITE_DRAWMODE_ALPHA, true, SPRITETYPE_ARRAY_UV },
    { SI_W_M4A1_COSTUM, 0, 0, false }
};

