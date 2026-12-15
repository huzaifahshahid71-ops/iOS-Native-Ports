// Cosmetics (a tab of its own): Mario's cap and shirt and his overalls, the
// partners' colours and the status bar's banners in colours of the player's
// choosing. Each is the game's own texture recoloured as it is drawn: the
// texels the game loaded (port/include/port/cosmetics.h) decoded, and where
// a pixel has the part's colour (its hue, saturation and lightness near the
// original's), moved to the new colour with its shading kept, then given to
// Aurora as that texture's replacement by its address (as button_prompts.cpp
// does). Nothing the game reads is changed, so a game played together plays
// out the same whatever each player picked; a change shows at once.
//
// Mario's emblem looks (the L and W emblems' own texture files) stay as they
// are, and so do his gloves and shoes: their white and brown are the same as
// his eyes' and his hair's, so no mask tells them apart.
//
// The partners' masks are by colour and by place: a part is a colour range
// in some of their textures, or in a part of a texture (a box across it),
// where another part has the same colour (Flurrie's dress is the lavender of
// her face and hands, Bobbery's fuse the gold of his wheel, Ms. Mowz's cape
// the red of her mask). Their textures are known by content
// (cosmetic_textures.inc), so the same mask holds wherever the game draws
// them: the field, battles, the Party page's own models, the menus' and the
// scenes'. Their faces on the status bar and their pictures in the menus are
// icons, with masks of their own. Koops's shell and hoodie, Goombella's hair
// and helmet, Flurrie's hair and dress, Bobbery's body and fuse, Vivian's
// body, hat and hair, Ms. Mowz's mask and cape; Yoshi's colour is the game's
// own choice, changed in the Wardrobe (wardrobe_aurora.c).
#include <dolphin/gx.h> // GXTexObj, for aurora/texture.hpp
#include <aurora/texture.hpp>

#include "port/cosmetics.h"
#include "../settings_ui.h"
#include "port/glitz_career.h"
#include "port/playbill.h"
#include "port/hd_textures.h"
#include "port/labs.h"
#include "port/brothers.h"
#include "port/luigi.h"
#include "port/mem_guard.h"
#include "port/menu3.h"       // portMenu3OpenWardrobe: the Start menu's row opens the Wardrobe's page
#include "port/pause_forms.h" // ... as a form's row (the section's Start menu form)
#include "port/player_menu.h"
#include "port/playbill.h"
#include "port/postgame_extra.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <map>
#include <memory>
#include <random>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

// ------------------------------------------------------------- the palette

struct Named {
  const char* name;
  uint32_t rgb;
};
// 0 the game's own colour; the last, the slot's own colour from the picker
constexpr Named kPalette[] = {
    {"Original", 0},
    {"Red", 0xE62814},
    {"Luigi green", 0x28AA32},
    {"Wario yellow", 0xFAD21E},
    {"Waluigi purple", 0x6E2896},
    {"White", 0xEBEBEB},
    {"Blue", 0x2846E6},
    {"Navy", 0x1E2878},
    {"Sky blue", 0x5AAAF0},
    {"Pink", 0xF56EB4},
    {"Orange", 0xF58214},
    {"Black", 0x282830},
    {"Gold", 0xD7A528},
    {"Brown", 0x824B23},
    {"Custom (the colour picker)", 0},
};
constexpr int kColours = int(sizeof(kPalette) / sizeof(kPalette[0]));
constexpr int kCustom = kColours - 1;
const char* kChoiceNames[kColours];

// ------------------------------------------------------------------ slots

// (the order is the settings' and the Wardrobe's, PORT_COSMETIC_*: new ones at the end)
enum SlotId {
  kCap,
  kOveralls,
  kPartner,
  kHudHp,
  kHudFp,
  kHudSp,
  kKoopsShell,
  kKoopsHoodie,
  kFlurrieHair,
  kBobberyBody,
  kMowzMask,
  kVivian, // (Goombella's and hers were one slot, kPartner: hers starts as it was)
  kGoombellaHelmet,
  kFlurrieDress,
  kBobberyFuse,
  kVivianHat,
  kVivianHair,
  kMowzCape, // (the mask's colour while it is the game's: they were one slot)
  kHudMenu,  // the Start menu's pages (not a texture: their colours, src/window/win_root.c's winBgGX)
  // the Play as picks' own (docs/PLAY_AS.md): Luigi's, Peach's, Bowser's
  kLuigiCap,
  kLuigiOveralls,
  kPeachDress,
  kPeachCrown,
  kPeachHair,
  kPeachGloves,
  kPeachEarrings,
  kPeachShoes,
  kBowserShell,
  kBowserHair,
  kBowserSkin,
  kBowserSpikes,
  kBowserBracelets,
  // the outline: the ink line round every part of one character, one colour each (the outline pass below)
  kMarioOutline,
  kLuigiOutline,
  kPeachOutline,
  kBowserOutline,
  kGoombellaOutline,
  kKoopsOutline,
  kFlurrieOutline,
  kVivianOutline,
  kBobberyOutline,
  kMowzOutline,
  kYoshiOutline,
  kFlurrieJewelry, // her necklace, earrings and bracelets
  kSlots
};
// an outline's Auto (outlineSlot's only, its default): past the palette, so every other choice keeps its number
constexpr int kAuto = kColours;
static_assert(kAuto == PORT_COSMETIC_AUTO, "cosmetics.h's PORT_COSMETIC_AUTO");
static_assert(int(kFlurrieJewelry) == int(PORT_COSMETIC_FLURRIE_JEWELRY), "cosmetics.h's slot order");

bool outlineSlot(int s) { return s >= kMarioOutline && s <= kYoshiOutline; }
// an outline's colour on Auto (slotColour, a look heard): this bit over the one colour of its main part's (autoOutline),
// so the ink pass gives each stretch of the line the shade of the part it borders (autoInk); whatever shows one
// colour for it (the Wardrobe's swatch, another player's older game) takes the low 24 bits
constexpr int64_t kInkAuto = int64_t(1) << 24;
static_assert(kInkAuto == PORT_COSMETIC_INK_AUTO, "cosmetics.h's PORT_COSMETIC_INK_AUTO");

struct Slot {
  const char* key;
  const char* rgbKey;
  const char* label;
  const char* note;
  const char* keywords;
  uint32_t defaultCustom;
  int* choice;
  int* rgb;
};
Slot sSlots[kSlots] = {
    {"cosmetic_cap", "cosmetic_cap_rgb", "Mario's cap and shirt", nullptr, "mario hat cap shirt colour color red",
     0xE62814},
    {"cosmetic_overalls", "cosmetic_overalls_rgb", "Mario's overalls", nullptr, "mario overalls colour color blue",
     0x2846E6},
    {"cosmetic_partner", "cosmetic_partner_rgb", "Goombella's hair", nullptr, "partner goombella hair colour color",
     0xFAD21E},
    {"cosmetic_hud_hp", "cosmetic_hud_hp_rgb", "HP banner", "Mario's and the partner's.",
     "hud status bar hp heart banner colour color", 0xFF8C96},
    {"cosmetic_hud_fp", "cosmetic_hud_fp_rgb", "FP banner", nullptr, "hud status bar fp flower banner colour color",
     0xE18C1E},
    {"cosmetic_hud_sp", "cosmetic_hud_sp_rgb", "Star Power banner", nullptr,
     "hud status bar star power sp banner colour color", 0x6EA5D2},
    {"cosmetic_koops_shell", "cosmetic_koops_shell_rgb", "Koops's shell", nullptr,
     "partner koops shell colour color green", 0x14A01E},
    {"cosmetic_koops_hoodie", "cosmetic_koops_hoodie_rgb", "Koops's hoodie", nullptr,
     "partner koops hoodie colour color blue", 0x94B2D1},
    {"cosmetic_flurrie_hair", "cosmetic_flurrie_hair_rgb", "Flurrie's hair", nullptr,
     "partner flurrie hair colour color purple", 0x8B76DA},
    {"cosmetic_bobbery_body", "cosmetic_bobbery_body_rgb", "Bobbery's body", nullptr,
     "partner bobbery body bomb colour color brown", 0x593F22},
    {"cosmetic_mowz_mask", "cosmetic_mowz_mask_rgb", "Ms. Mowz's mask", nullptr,
     "partner ms mowz mask colour color red", 0xCC2200},
    {"cosmetic_vivian", "cosmetic_vivian_rgb", "Vivian's body", nullptr, "partner vivian body colour color purple",
     0x8C2D8C},
    {"cosmetic_goombella_helmet", "cosmetic_goombella_helmet_rgb", "Goombella's helmet", nullptr,
     "partner goombella helmet hat colour color khaki", 0xBCC29A},
    {"cosmetic_flurrie_dress", "cosmetic_flurrie_dress_rgb", "Flurrie's dress", nullptr,
     "partner flurrie dress body cloud colour color lavender", 0xC4C0EC},
    {"cosmetic_bobbery_fuse", "cosmetic_bobbery_fuse_rgb", "Bobbery's fuse", nullptr,
     "partner bobbery fuse rope colour color gold", 0xD2A532},
    {"cosmetic_vivian_hat", "cosmetic_vivian_hat_rgb", "Vivian's hat", nullptr,
     "partner vivian hat colour color red pink", 0xE0245A},
    {"cosmetic_vivian_hair", "cosmetic_vivian_hair_rgb", "Vivian's hair", nullptr,
     "partner vivian hair colour color pink", 0xF8A8A0},
    {"cosmetic_mowz_cape", "cosmetic_mowz_cape_rgb", "Ms. Mowz's cape", "Its own colour, or the mask's.",
     "partner ms mowz cape colour color red", 0xCC2200},
    {"cosmetic_hud_menu", "cosmetic_hud_menu_rgb", "Menus", "The Start menu's pages, all in one colour.",
     "hud theme menu start pause page window colour color", 0x6E5AB4},
    {"cosmetic_luigi_cap", "cosmetic_luigi_cap_rgb", "Luigi's cap and shirt", nullptr,
     "play as luigi hat cap shirt colour color green", 0x3A9A35},
    {"cosmetic_luigi_overalls", "cosmetic_luigi_overalls_rgb", "Luigi's overalls", nullptr,
     "play as luigi overalls colour color blue", 0x1A50F4},
    {"cosmetic_peach_dress", "cosmetic_peach_dress_rgb", "Peach's dress", nullptr,
     "play as peach dress gown colour color pink", 0xF77CC8},
    {"cosmetic_peach_crown", "cosmetic_peach_crown_rgb", "Peach's crown", nullptr,
     "play as peach crown colour color gold", 0xF0C21A},
    {"cosmetic_peach_hair", "cosmetic_peach_hair_rgb", "Peach's hair", nullptr,
     "play as peach hair colour color blonde yellow", 0xFAD228},
    {"cosmetic_peach_gloves", "cosmetic_peach_gloves_rgb", "Peach's gloves", nullptr,
     "play as peach gloves colour color white", 0xDFE3E8},
    {"cosmetic_peach_earrings", "cosmetic_peach_earrings_rgb", "Peach's earrings", nullptr,
     "play as peach earrings jewels colour color blue", 0x1E7EB8},
    {"cosmetic_peach_shoes", "cosmetic_peach_shoes_rgb", "Peach's shoes", nullptr,
     "play as peach shoes heels colour color pink", 0xE6519B},
    {"cosmetic_bowser_shell", "cosmetic_bowser_shell_rgb", "Bowser's shell", nullptr,
     "play as bowser shell colour color green", 0x158C2E},
    {"cosmetic_bowser_hair", "cosmetic_bowser_hair_rgb", "Bowser's hair", nullptr,
     "play as bowser hair mane colour color red", 0xF2603A},
    {"cosmetic_bowser_skin", "cosmetic_bowser_skin_rgb", "Bowser's skin", nullptr,
     "play as bowser skin scales colour color orange", 0xF08A00},
    {"cosmetic_bowser_spikes", "cosmetic_bowser_spikes_rgb", "Bowser's horns and spikes", nullptr,
     "play as bowser horns spikes colour color yellow", 0xFFD633},
    {"cosmetic_bowser_bracelets", "cosmetic_bowser_bracelets_rgb", "Bowser's bracelets", nullptr,
     "play as bowser bracelets cuffs collar colour color grey gray", 0x808080},
    {"cosmetic_mario_outline", "cosmetic_mario_outline_rgb", "Mario's outline",
     "The ink line round every part of him. Auto: a darker shade of each part's colour.",
     "mario outline ink line edge border colour color brown", 0x31240F},
    {"cosmetic_luigi_outline", "cosmetic_luigi_outline_rgb", "Luigi's outline",
     "The ink line round every part of him. Auto: a darker shade of each part's colour.",
     "play as luigi outline ink line edge border colour color", 0x30300F},
    {"cosmetic_peach_outline", "cosmetic_peach_outline_rgb", "Peach's outline",
     "The ink line round every part of her. Auto: a darker shade of each part's colour.",
     "play as peach outline ink line edge border colour color", 0x582838},
    {"cosmetic_bowser_outline", "cosmetic_bowser_outline_rgb", "Bowser's outline",
     "The ink line round every part of him. Auto: a darker shade of each part's colour.",
     "play as bowser outline ink line edge border colour color", 0x501810},
    {"cosmetic_goombella_outline", "cosmetic_goombella_outline_rgb", "Goombella's outline",
     "The ink line round every part of her. Auto: a darker shade of each part's colour.",
     "partner goombella outline ink line edge border colour color", 0x402810},
    {"cosmetic_koops_outline", "cosmetic_koops_outline_rgb", "Koops's outline",
     "The ink line round every part of him. Auto: a darker shade of each part's colour.",
     "partner koops outline ink line edge border colour color", 0x383818},
    {"cosmetic_flurrie_outline", "cosmetic_flurrie_outline_rgb", "Flurrie's outline",
     "The ink line round every part of her. Auto: a darker shade of each part's colour.",
     "partner flurrie outline ink line edge border colour color", 0x483868},
    {"cosmetic_vivian_outline", "cosmetic_vivian_outline_rgb", "Vivian's outline",
     "The ink line round every part of her. Auto: a darker shade of each part's colour.",
     "partner vivian outline ink line edge border colour color", 0x401840},
    {"cosmetic_bobbery_outline", "cosmetic_bobbery_outline_rgb", "Bobbery's outline",
     "The ink line round every part of him. Auto: a darker shade of each part's colour.",
     "partner bobbery outline ink line edge border colour color", 0x281808},
    {"cosmetic_mowz_outline", "cosmetic_mowz_outline_rgb", "Ms. Mowz's outline",
     "The ink line round every part of her. Auto: a darker shade of each part's colour.",
     "partner ms mowz outline ink line edge border colour color", 0x482020},
    {"cosmetic_yoshi_outline", "cosmetic_yoshi_outline_rgb", "Yoshi's outline",
     "The ink line round every part of him. Auto: a darker shade of each part's colour.",
     "partner yoshi outline ink line edge border colour color", 0x203010},
    {"cosmetic_flurrie_jewelry", "cosmetic_flurrie_jewelry_rgb", "Flurrie's jewelry", nullptr,
     "partner flurrie jewelry jewellery necklace beads earrings bracelets colour color gold green", 0xF0D21E},
};

// whose each slot is: the Play as pick it dresses (0 Mario .. 3 Bowser), or -1
int slotPick(int s) {
  switch (s) {
  case kCap: case kOveralls: case kMarioOutline: return PORT_PLAY_AS_MARIO;
  case kLuigiCap: case kLuigiOveralls: case kLuigiOutline: return PORT_PLAY_AS_LUIGI;
  case kPeachDress: case kPeachCrown: case kPeachHair: case kPeachGloves: case kPeachEarrings: case kPeachShoes:
  case kPeachOutline:
    return PORT_PLAY_AS_PEACH;
  case kBowserShell: case kBowserHair: case kBowserSkin: case kBowserSpikes: case kBowserBracelets:
  case kBowserOutline:
    return PORT_PLAY_AS_BOWSER;
  default: return -1;
  }
}

// The status bar's and the menus' themes: the banners' and the Start menu
// pages' colours together (0 the game's own). A part set in its own row
// keeps its own colour; the rest take the theme's. Each is readable on its
// own (light pages for the black text, banners deep enough for the white
// numbers), and all go through the colour-blind filter as any colour does
// (it is the whole picture's, display_aurora.c); High contrast's banners
// differ in lightness as well as hue, for every kind of colour blindness.
struct Theme {
  const char* name;
  uint32_t hp, fp, sp, menu;
};
constexpr Theme kThemes[] = {
    {"Original", 0, 0, 0, 0},
    {"Night", 0xB04A6E, 0xC07A2E, 0x4A6AB0, 0x3C4A82},
    {"Forest", 0xD0584E, 0xD4A23C, 0x4AA070, 0x3E8A4E},
    {"Ocean", 0xE87896, 0xEAA24E, 0x40A8DC, 0x2A7EB8},
    {"Candy", 0xF070B0, 0xF5B041, 0xA27AE6, 0xD866A8},
    {"High contrast", 0xE01828, 0xF0A800, 0x1C64E0, 0x484848},
    // the Glitz Pit's crimson, gold and purple: the Glitz Pit career's prize (the belt won once on this device,
    // port/include/port/glitz_career.h); locked, it is skipped by the Wardrobe and draws as the game's own
    {"Glitz Pit", 0xC8283C, 0xD8A020, 0x8A4AC8, 0xA02838},
    // a sunset's coral, amber, sky and plum: the weekend goal's reward (port/include/port/community_goal.h, the
    // Playbill's look.community); locked, as the Glitz Pit's
    {"Weekend", 0xE2574C, 0xF2B035, 0x4F8FE8, 0x6A3FA8},
};
constexpr int kThemeCount = int(sizeof(kThemes) / sizeof(kThemes[0]));
const char* kThemeNames[kThemeCount];
int* sTheme;

constexpr int kThemeGlitz = 6;   // (kThemes' order is settings.txt's: new ones only ever go at the end)
constexpr int kThemeWeekend = 7;

// a theme can be worn (the Glitz Pit's once the belt is won: the career's record, or the Playbill's
// look.glitz_theme, which the belt grants)
bool themeOpen(int t) {
  if (t == kThemeWeekend) {
    return portUnlockOwned("look.community") != 0;
  }
  return t != kThemeGlitz || portGlitzCareerBeltEver() != 0 || portUnlockOwned("look.glitz_theme") != 0;
}

// the theme's colour for a slot, or -1 (none, or not one of the theme's)
int64_t themeColour(int s) {
  const int t = sTheme != nullptr ? *sTheme : 0;
  if (t <= 0 || t >= kThemeCount || !themeOpen(t)) {
    return -1;
  }
  switch (s) {
  case kHudHp: return kThemes[t].hp;
  case kHudFp: return kThemes[t].fp;
  case kHudSp: return kThemes[t].sp;
  case kHudMenu: return kThemes[t].menu;
  default: return -1;
  }
}

// Vivian's slot, until it has a value of its own (-1): the one she shared
// with Goombella, so a colour picked before keeps showing
void settle() {
  Slot& v = sSlots[kVivian];
  const Slot& p = sSlots[kPartner];
  if (v.choice != nullptr && *v.choice < 0) {
    const int c = p.choice != nullptr ? *p.choice : 0;
    *v.choice = c >= 0 && c < kColours ? c : 0; // (never a -1 or a value past the list, whatever wrote it)
  }
  if (v.rgb != nullptr && *v.rgb < 0) {
    *v.rgb = p.rgb != nullptr && *p.rgb >= 0 ? *p.rgb & 0xFFFFFF : int(v.defaultCustom);
  }
}

// a slot's choice, settled and inside the list (0, the game's own, for
// anything else: an unknown slot, a -1, a value written past the list)
int choiceOf(int s) {
  if (s < 0 || s >= kSlots || sSlots[s].choice == nullptr) {
    return 0;
  }
  settle();
  const int c = *sSlots[s].choice;
  return c >= 0 && c < kColours ? c : outlineSlot(s) && c == kAuto ? kAuto : 0;
}

// the choices a slot steps through: the palette, and an outline's Auto
int choicesOf(int s) { return outlineSlot(s) ? kColours + 1 : kColours; }

int64_t autoOutline(int s);

// the colour a slot asks for now, or -1: the game's own
int64_t slotColour(int s) {
  const int c = choiceOf(s);
  if (c == kAuto) {
    const int64_t a = autoOutline(s);
    return a >= 0 ? a | kInkAuto : -1;
  }
  if (c <= 0 || c >= kColours) {
    return themeColour(s);
  }
  return c == kCustom ? int64_t(*sSlots[s].rgb & 0xFFFFFF) : int64_t(kPalette[c].rgb);
}

// ---------------------------------------------------------------- colour

struct Hsl {
  float h, s, l; // h in degrees
};

Hsl toHsl(float r, float g, float b) {
  const float mx = std::max(r, std::max(g, b)), mn = std::min(r, std::min(g, b));
  Hsl o{0.f, 0.f, (mx + mn) * 0.5f};
  const float d = mx - mn;
  if (d > 1e-5f) {
    o.s = o.l > 0.5f ? d / (2.f - mx - mn) : d / (mx + mn);
    if (mx == r) {
      o.h = (g - b) / d + (g < b ? 6.f : 0.f);
    } else if (mx == g) {
      o.h = (b - r) / d + 2.f;
    } else {
      o.h = (r - g) / d + 4.f;
    }
    o.h *= 60.f;
  }
  return o;
}

float hueToRgb(float p, float q, float t) {
  t -= std::floor(t);
  if (t < 1.f / 6.f) {
    return p + (q - p) * 6.f * t;
  }
  if (t < 0.5f) {
    return q;
  }
  if (t < 2.f / 3.f) {
    return p + (q - p) * (2.f / 3.f - t) * 6.f;
  }
  return p;
}

void toRgb(const Hsl& c, float* rgb) {
  if (c.s <= 1e-5f) {
    rgb[0] = rgb[1] = rgb[2] = c.l;
    return;
  }
  const float q = c.l < 0.5f ? c.l * (1.f + c.s) : c.l + c.s - c.l * c.s;
  const float p = 2.f * c.l - q;
  const float h = c.h / 360.f;
  rgb[0] = hueToRgb(p, q, h + 1.f / 3.f);
  rgb[1] = hueToRgb(p, q, h);
  rgb[2] = hueToRgb(p, q, h - 1.f / 3.f);
}

Hsl hslOf(uint32_t rgb) {
  return toHsl(float((rgb >> 16) & 255) / 255.f, float((rgb >> 8) & 255) / 255.f, float(rgb & 255) / 255.f);
}

// An outline's Auto: each stretch of the line takes the shade of the part it borders (autoInk; the ink pass, kInkAuto),
// the cap's line from the cap's colour, the overalls' from the overalls' (the tester's ask, 11-25); a line beside a
// part in the game's own colour (or one with no Wardrobe colour: skin, shoes) keeps the game's ink. Its one colour
// (autoOutline, what the Wardrobe's swatch shows): the shade of the character's main part, the first of its parts
// recoloured in this order. While none of the parts is recoloured, the game's own line (-1). Yoshi has no part of the
// Wardrobe's (his colour is the game's own, each with its own line already): his Auto is the game's line.
//
// The shade of a part's colour now, as the line round it: as much darker and greyer than the new colour as the game's
// own line is than that part's own colour (each slot's defaultCustom is the game's colour, the outline's its ink):
// Mario's red cap's dark brown line, a blue cap's dark navy. The new colour's hue, so the line reads as its shade,
// never brown round blue. Never lighter than the palest line of the game's (0.32: Flurrie's), so a white part still
// has a dark line.
int64_t autoInk(int outline, int part, int64_t now) {
  if (outline < 0 || outline >= kSlots || part < 0 || part >= kSlots || now < 0) {
    return -1;
  }
  const Hsl fill = hslOf(sSlots[part].defaultCustom), ink = hslOf(sSlots[outline].defaultCustom);
  const Hsl to = hslOf(uint32_t(now & 0xFFFFFF));
  const float lRatio = fill.l > 0.01f ? ink.l / fill.l : 0.3f;
  // (at least 0.7 of the new colour's saturation and 0.55 of its lightness: a line the deeper shade of the part,
  // as its own dark rim is, never a near-black or a brown that hides the colour; the tester's ask, 11-23)
  const float sRatio = fill.s > 0.01f ? std::clamp(ink.s / fill.s, 0.7f, 1.f) : 0.7f;
  const Hsl out{to.h, std::clamp(to.s * sRatio, 0.f, 1.f), std::clamp(to.l * std::max(lRatio, 0.55f), 0.f, 0.32f)};
  float rgb[3];
  toRgb(out, rgb);
  return int64_t(std::lround(rgb[0] * 255.f)) << 16 | int64_t(std::lround(rgb[1] * 255.f)) << 8 |
         int64_t(std::lround(rgb[2] * 255.f));
}

int64_t autoOutline(int s) {
  // (the main parts first, as before: the one colour stays what it was; then the rest of the character's parts, so a
  // line round only Peach's shoes, recoloured alone, still follows them)
  static const struct {
    int outline;
    int parts[6];
  } kMain[] = {
      {kMarioOutline, {kCap, kOveralls, -1}},
      {kLuigiOutline, {kLuigiCap, kLuigiOveralls, -1}},
      {kPeachOutline, {kPeachDress, kPeachHair, kPeachCrown, kPeachGloves, kPeachEarrings, kPeachShoes}},
      {kBowserOutline, {kBowserSkin, kBowserShell, kBowserHair, kBowserSpikes, kBowserBracelets, -1}},
      {kGoombellaOutline, {kPartner, kGoombellaHelmet, -1}},
      {kKoopsOutline, {kKoopsShell, kKoopsHoodie, -1}},
      {kFlurrieOutline, {kFlurrieDress, kFlurrieHair, kFlurrieJewelry, -1}},
      {kVivianOutline, {kVivian, kVivianHat, kVivianHair, -1}},
      {kBobberyOutline, {kBobberyBody, kBobberyFuse, -1}},
      {kMowzOutline, {kMowzMask, kMowzCape, -1}},
  };
  for (const auto& m : kMain) {
    if (m.outline != s) {
      continue;
    }
    for (int part : m.parts) {
      if (part < 0) {
        break;
      }
      const int c = choiceOf(part);
      if (c <= 0 || c >= kColours) {
        continue; // (the game's own: the next part)
      }
      const int64_t now = slotColour(part);
      if (now >= 0) {
        return autoInk(s, part, now);
      }
    }
    return -1;
  }
  return -1;
}

// a: the signed distance between two hues, -180..180
float hueDelta(float a, float b) {
  float d = std::fmod(a - b, 360.f);
  if (d > 180.f) {
    d -= 360.f;
  } else if (d < -180.f) {
    d += 360.f;
  }
  return d;
}

float ramp(float x, float from, float to) { return std::clamp((x - from) / (to - from), 0.f, 1.f); }

// A part of a texture by its colour: the hues within half (fading out over
// soft more), saturated and light enough, and no lighter than lMax (fading
// out over 0.04: a lighter part of the same hue left alone); ref is its usual
// colour, the one a new colour stands in for (the shading around it moves
// with it). areas: where it is, where another part elsewhere has its colour:
// textures by their place in the file (a partner's: in their own file,
// wherever the texture is loaded from) and the part of each (0..1 across and
// down); none, everywhere. fallback: a slot whose colour it takes while its
// own is the game's (a part that had none of its own before).
struct Area {
  int tex;
  float x0 = 0.f, y0 = 0.f, x1 = 1.f, y1 = 1.f;
};

struct Region {
  int slot;
  float hue, half, soft;
  float satMin, lMin;
  Hsl ref;
  float lMax = 1.f;
  std::vector<Area> areas = {};
  int fallback = -1;
  // a part of no colour of its own (white gloves, grey bracelets): no more
  // saturated than satMax, and grey: the new colour's hue and saturation
  // taken whole (a grey's hue is noise), only its shading kept
  float satMax = 1.f;
  bool grey = false;
  // textures of the file it never touches, though they have its colour (Mario's tongue and sweat drops)
  std::vector<int> notTex = {};
  // and boxes of textures it never touches (Goombella's lamp's glass, as gold as her hair)
  std::vector<Area> notAreas = {};
  // no blends taken at its edges (Bowser's skin: the dark lines round it and on his belly are his outline's
  // red-brown, near the orange)
  bool noBlend = false;
};

bool excluded(const Region& r, int index) {
  return std::find(r.notTex.begin(), r.notTex.end(), index) != r.notTex.end();
}

Region without(Region r, std::vector<int> tex, std::vector<Area> boxes = {}) {
  r.notTex = std::move(tex);
  r.notAreas = std::move(boxes);
  return r;
}

Region blendless(Region r) {
  r.noBlend = true;
  return r;
}

// the textures of a list, whole
std::vector<Area> whole(std::initializer_list<int> tex) {
  std::vector<Area> a;
  for (int t : tex) {
    a.push_back(Area{t});
  }
  return a;
}

bool inTexture(const Region& r, int index) {
  if (excluded(r, index)) {
    return false;
  }
  if (r.areas.empty()) {
    return true;
  }
  for (const Area& a : r.areas) {
    if (a.tex == index) {
      return true;
    }
  }
  return false;
}

bool inArea(const Region& r, int index, float u, float v) {
  for (const Area& a : r.notAreas) {
    if (a.tex == index && u >= a.x0 && u < a.x1 && v >= a.y0 && v < a.y1) {
      return false;
    }
  }
  if (r.areas.empty()) {
    return r.notTex.empty() || !excluded(r, index);
  }
  for (const Area& a : r.areas) {
    if (a.tex == index && u >= a.x0 && u < a.x1 && v >= a.y0 && v < a.y1) {
      return true;
    }
  }
  return false;
}

// the colour a region takes now, or -1
int64_t regionColour(const Region& r, const int64_t* colours) {
  return colours[r.slot] >= 0 ? colours[r.slot] : r.fallback >= 0 ? colours[r.fallback] : -1;
}

float regionWeight(const Region& r, const Hsl& p) {
  const float dh = std::fabs(hueDelta(p.h, r.hue));
  const float wh = 1.f - ramp(dh, r.half, r.half + r.soft);
  if (wh <= 0.f) {
    return 0.f;
  }
  const float wl = r.lMax < 1.f ? 1.f - ramp(p.l, r.lMax, r.lMax + 0.04f) : 1.f;
  const float ws = r.satMax < 1.f ? 1.f - ramp(p.s, r.satMax, r.satMax + 0.08f) : 1.f;
  return wh * wl * ws * ramp(p.s, r.satMin - 0.1f, r.satMin) * ramp(p.l, r.lMin - 0.06f, r.lMin);
}

// p moved from r.ref to the colour to: the hue turned by the same amount,
// saturation scaled, lightness offset (its shading's steps kept, a little
// flatter)
// (a dark edge's darkness kept whatever the new colour: a texel as dark as the outline stays as dark,
// shading between that and the part's own lightness eases into the new colour's, so a white or yellow
// part keeps its dark rim against the outline instead of a pale notch in it)
float shiftLightness(const Region& r, const Hsl& p, const Hsl& to) {
  const float moved = std::clamp(to.l + (p.l - r.ref.l) * 0.8f, 0.f, 1.f);
  const float keep = 1.f - ramp(p.l, 0.2f, 0.45f);
  return std::min(moved, moved + (p.l - moved) * keep);
}

Hsl shift(const Region& r, const Hsl& p, const Hsl& to) {
  Hsl o;
  if (r.grey) {
    return Hsl{to.h, to.s, shiftLightness(r, p, to)};
  }
  // (the hue mostly the new colour's, so a shade's or a highlight's hue drift doesn't show the old colour
  // through; the saturation mostly kept, so a shade is the new colour darker, not a muddy grey of it)
  o.h = to.h + hueDelta(p.h, r.ref.h) * 0.25f;
  o.s = std::clamp(to.s * (0.7f + 0.3f * std::min(p.s / r.ref.s, 1.5f)), 0.f, 1.f);
  o.l = shiftLightness(r, p, to);
  return o;
}

// ---------------------------------------------------------- GX decoding

inline uint16_t be16(const uint8_t* p) { return uint16_t(p[0] << 8 | p[1]); }

inline void rgb565(uint16_t v, uint8_t* o) {
  const int r = (v >> 11) & 31, g = (v >> 5) & 63, b = v & 31;
  o[0] = uint8_t(r << 3 | r >> 2);
  o[1] = uint8_t(g << 2 | g >> 4);
  o[2] = uint8_t(b << 3 | b >> 2);
  o[3] = 255;
}

inline void rgb5a3(uint16_t v, uint8_t* o) {
  if (v & 0x8000) {
    const int r = (v >> 10) & 31, g = (v >> 5) & 31, b = v & 31;
    o[0] = uint8_t(r << 3 | r >> 2);
    o[1] = uint8_t(g << 3 | g >> 2);
    o[2] = uint8_t(b << 3 | b >> 2);
    o[3] = 255;
  } else {
    const int a = (v >> 12) & 7;
    o[0] = uint8_t(((v >> 8) & 15) * 17);
    o[1] = uint8_t(((v >> 4) & 15) * 17);
    o[2] = uint8_t((v & 15) * 17);
    o[3] = uint8_t(a << 5 | a << 2 | a >> 1);
  }
}

void paletteEntry(const PortTexInfo& t, unsigned i, uint8_t* o) {
  if (t.tlut == nullptr || i >= unsigned(t.tlutCount)) {
    o[0] = o[1] = o[2] = o[3] = 0;
    return;
  }
  const uint16_t v = be16(static_cast<const uint8_t*>(t.tlut) + i * 2);
  switch (t.tlutFormat) {
  case 0: // IA8
    o[0] = o[1] = o[2] = uint8_t(v & 0xFF);
    o[3] = uint8_t(v >> 8);
    break;
  case 1: rgb565(v, o); break;
  default: rgb5a3(v, o); break;
  }
}

// t's level 0 as RGBA8 rows; false for a format not read here
bool decode(const PortTexInfo& t, std::vector<uint8_t>& out) {
  const int w = t.width, h = t.height;
  if (t.data == nullptr || w <= 0 || h <= 0 || w > 1024 || h > 1024) {
    return false;
  }
  out.assign(size_t(w) * h * 4, 0);
  const uint8_t* src = static_cast<const uint8_t*>(t.data);
  auto px = [&](int x, int y) -> uint8_t* { return (x < w && y < h) ? &out[(size_t(y) * w + x) * 4] : nullptr; };
  int bw, bh;
  switch (t.format) {
  case GX_TF_I4: case GX_TF_C4: case GX_TF_CMPR: bw = 8; bh = 8; break;
  case GX_TF_I8: case GX_TF_IA4: case GX_TF_C8: bw = 8; bh = 4; break;
  case GX_TF_IA8: case GX_TF_RGB565: case GX_TF_RGB5A3: case GX_TF_RGBA8: case GX_TF_C14X2: bw = 4; bh = 4; break;
  default: return false;
  }
  for (int by = 0; by < h; by += bh) {
    for (int bx = 0; bx < w; bx += bw) {
      switch (t.format) {
      case GX_TF_CMPR:
        for (int sub = 0; sub < 4; sub++) {
          const uint8_t* b = src;
          src += 8;
          uint8_t pal[4][4];
          const uint16_t c0 = be16(b), c1 = be16(b + 2);
          rgb565(c0, pal[0]);
          rgb565(c1, pal[1]);
          for (int k = 0; k < 3; k++) {
            if (c0 > c1) {
              pal[2][k] = uint8_t((2 * pal[0][k] + pal[1][k]) / 3);
              pal[3][k] = uint8_t((pal[0][k] + 2 * pal[1][k]) / 3);
            } else {
              pal[2][k] = uint8_t((pal[0][k] + pal[1][k]) / 2);
              pal[3][k] = 0;
            }
          }
          pal[2][3] = 255;
          pal[3][3] = c0 > c1 ? 255 : 0;
          const int ox = bx + (sub & 1) * 4, oy = by + (sub >> 1) * 4;
          for (int y = 0; y < 4; y++) {
            const uint8_t bits = b[4 + y];
            for (int x = 0; x < 4; x++) {
              if (uint8_t* o = px(ox + x, oy + y)) {
                std::memcpy(o, pal[(bits >> (6 - 2 * x)) & 3], 4);
              }
            }
          }
        }
        break;
      case GX_TF_RGBA8:
        for (int i = 0; i < 16; i++) {
          if (uint8_t* o = px(bx + (i & 3), by + (i >> 2))) {
            o[3] = src[i * 2];
            o[0] = src[i * 2 + 1];
            o[1] = src[32 + i * 2];
            o[2] = src[32 + i * 2 + 1];
          }
        }
        src += 64;
        break;
      default:
        for (int y = 0; y < bh; y++) {
          for (int x = 0; x < bw; x++) {
            uint8_t* o = px(bx + x, by + y);
            uint8_t tmp[4];
            if (o == nullptr) {
              o = tmp;
            }
            switch (t.format) {
            case GX_TF_I4: {
              const uint8_t v = src[(y * bw + x) / 2];
              const uint8_t i = uint8_t(((x & 1) ? v & 15 : v >> 4) * 17);
              o[0] = o[1] = o[2] = o[3] = i;
              break;
            }
            case GX_TF_C4: {
              const uint8_t v = src[(y * bw + x) / 2];
              paletteEntry(t, (x & 1) ? v & 15 : v >> 4, o);
              break;
            }
            case GX_TF_I8: o[0] = o[1] = o[2] = o[3] = src[y * bw + x]; break;
            case GX_TF_IA4: {
              const uint8_t v = src[y * bw + x];
              o[0] = o[1] = o[2] = uint8_t((v & 15) * 17);
              o[3] = uint8_t((v >> 4) * 17);
              break;
            }
            case GX_TF_C8: paletteEntry(t, src[y * bw + x], o); break;
            case GX_TF_IA8: {
              const uint8_t* v = src + (y * bw + x) * 2;
              o[0] = o[1] = o[2] = v[1];
              o[3] = v[0];
              break;
            }
            case GX_TF_RGB565: rgb565(be16(src + (y * bw + x) * 2), o); break;
            case GX_TF_RGB5A3: rgb5a3(be16(src + (y * bw + x) * 2), o); break;
            case GX_TF_C14X2: paletteEntry(t, be16(src + (y * bw + x) * 2) & 0x3FFF, o); break;
            default: break;
            }
          }
        }
        src += 32; // (every block of these is 32 bytes)
        break;
      }
    }
  }
  return true;
}

// ------------------------------------------------------------- the sets

// The partners, whose textures are known by their content wherever they're
// loaded from (cosmetic_textures.inc, tools/port/gen_cosmetic_textures.py):
// their own file, the Party page's, the menus' and the scenes'
enum Owner { kGoombella, kKoops, kBobbery, kFlurrie, kVivianOwner, kMowz, kYoshi, kOwners };

struct Known {
  uint64_t hash;
  int owner;
  int index; // its place in the partner's own file
};
#define kVivian kVivianOwner
constexpr Known kKnown[] = {
#include "cosmetic_textures.inc"
};
#undef kVivian

// Where a set's textures come from: an animation texture file, a status bar
// or menu icon (portHudIconTextures's part), or a partner's textures
// wherever they are (owner)
struct Set {
  const char* file; // nullptr: an icon's or a partner's
  int hudPart;
  std::vector<Region> regions;
  int owner = -1;
  int pick = -1; // the disc's own model of a Play as pick: recoloured only while it's the pick (else it's an NPC's)
  int face = -1; // a Play as pick's faces (portPlayAsFaceTextures)

  struct Tex {
    std::vector<uint8_t> pixels;
    int width = 0, height = 0; // the game's texture's, or its HD texture's (HD textures, Labs)
    aurora::texture::ReplacementRegistration reg;
    const void* data = nullptr; // the game's texels it stands for (sRecoloured)
  };
  std::vector<Tex> applied;
  std::string key; // the colours and addresses applied ("": none)
  std::vector<int64_t> wearing; // what it was recoloured with: each slot's colour (-1 none), for the remake's models

  // the outline (the outline pass): the slot whose colour its ink takes (-1: none), how bright the ink
  // is at most (its brightest channel: Mario's dark brown is under 92, Peach's and Flurrie's paler), and
  // the textures and boxes with no outline to colour (eyes, which are ink-dark drawings of their own;
  // dust, sweat, hammers)
  int ink = -1;
  int inkMax = 80;
  int inkStep = 36; // (how far in colour the ink runs from where it started: Peach's dress has two inks)
  int inkLast = -1; // (the last texture with any: after the disc's own come the hammers ours add)
  std::vector<int> inkAll = {}; // (textures that are a line and nothing else: Ms. Mowz's tail)
  std::vector<int> noInk = {};
  std::vector<Area> noInkAreas = {};
  // (boxes whose every opaque texel is the line: a dark piece drawn behind a part, a little larger, so its rim
  // shows as the part's line: the dark copy of Bowser's cheek)
  std::vector<Area> inkAreas = {};
};

constexpr Hsl kMarioRed{10.f, 0.87f, 0.50f};
constexpr Hsl kMarioBlue{233.f, 1.0f, 0.56f};
constexpr Hsl kGoombellaHair{40.f, 0.85f, 0.50f};
constexpr Hsl kVivianPurple{290.f, 0.60f, 0.35f};
constexpr Hsl kKoopsGreen{125.f, 1.0f, 0.30f};
constexpr Hsl kKoopsBlue{212.f, 0.40f, 0.70f};
constexpr Hsl kFlurriePurple{250.f, 0.58f, 0.66f};
constexpr Hsl kBobberyBrown{33.f, 0.45f, 0.24f};
constexpr Hsl kMowzRed{10.f, 1.0f, 0.40f};

// textures first..last of a file, whole
std::vector<Area> span(std::vector<Area> a, int first, int last) {
  for (int t = first; t <= last; t++) {
    a.push_back(Area{t});
  }
  return a;
}

// a part of no colour of its own: any hue, no more saturated than satMax, as
// light as lMin to lMax (its outline and highlights left)
Region greyPart(int slot, float lMin, float lMax, float satMax, Hsl ref, std::vector<Area> areas) {
  Region r{slot, 0.f, 180.f, 1.f, 0.f, lMin, ref, lMax, std::move(areas)};
  r.satMax = satMax;
  r.grey = true;
  return r;
}

// The Play as picks (docs/PLAY_AS.md), measured over the disc's textures of
// each model by their place in it (ours, c_luigi_pc and the others, keep the
// disc's textures first and add the hammer's after): Luigi's cap and shirt
// (the green of his cap, shirt and sleeves) and overalls (their blue); Peach's
// dress (its pinks, front and back, not her lips' or cheeks'), shoes (the pink
// in her leg's texture), gloves (their white, not the blue-grey outline), hair
// and crown (one gold, told apart by their textures) and earrings (the blue
// of the earring's own texture, not the brooch's gem); Bowser's shell (all of
// his green), hair (the mane's textures), skin (his orange, not his snout's
// or belly's lighter peach), horns and spikes (yellow, not the belly or the
// Star Rod he holds in one scene) and bracelets (their grey: the wrists' and
// collar's, not the claws' or the shell's rim, lighter). The disc's own model
// of each is recoloured only while that one is picked: otherwise it's an NPC.
void playAsSets(std::vector<Set>& sets) {
  const Region luigiCap{kLuigiCap, 117.f, 22.f, 8.f, 0.3f, 0.2f, Hsl{117.f, 0.49f, 0.41f}};
  const Region luigiOveralls{kLuigiOveralls, 232.f, 18.f, 8.f, 0.4f, 0.15f, Hsl{232.f, 0.89f, 0.53f}};
  for (int disc = 0; disc < 2; disc++) {
    sets.push_back(Set{disc ? "a/c_luigi-" : "a/c_luigi_pc-", -1, {luigiCap, luigiOveralls}, -1,
                       disc ? PORT_PLAY_AS_LUIGI : -1});
  }
  // his plane's and boat's pictures: Play as Luigi wears the L Emblem's outfit (mario.c marioBadgeColor), whose paper
  // forms are the green copies (p_hikohki_g, p_hune_g: not the boat's plain sheet, 0, or its star paper, 2); his
  // colours only while he's the pick (else they are Mario's with the L Emblem, which stay as they are)
  sets.push_back(Set{"a/p_hikohki_g-", -1, {luigiCap, luigiOveralls}, -1, PORT_PLAY_AS_LUIGI});
  sets.push_back(Set{"a/p_hune_g-", -1, {without(luigiCap, {0, 2}), without(luigiOveralls, {0, 2})}, -1,
                     PORT_PLAY_AS_LUIGI});

  const Region dress{kPeachDress, 326.f, 26.f, 8.f, 0.3f, 0.1f, Hsl{326.f, 0.9f, 0.75f}};
  const Region shoes{kPeachShoes, 330.f, 22.f, 8.f, 0.4f, 0.1f, Hsl{330.f, 0.8f, 0.7f}};
  const Region hair{kPeachHair, 47.f, 14.f, 6.f, 0.5f, 0.25f, Hsl{47.f, 0.95f, 0.58f}};
  const Region crown{kPeachCrown, 46.f, 14.f, 6.f, 0.5f, 0.3f, Hsl{48.f, 0.9f, 0.55f}};
  const Region earrings{kPeachEarrings, 205.f, 25.f, 8.f, 0.4f, 0.2f, Hsl{205.f, 0.8f, 0.4f}};
  const Region gloves = greyPart(kPeachGloves, 0.45f, 1.f, 0.3f, Hsl{210.f, 0.08f, 0.88f}, {});
  auto in = [](Region r, std::vector<Area> a) {
    r.areas = std::move(a);
    return r;
  };
  // c_peach (front)
  const std::vector<Region> front{
      in(dress, span(span(span({{0}, {32}, {33}}, 4, 14), 50, 55), 90, 101)),
      in(shoes, {{2}}),
      in(gloves, span(span({}, 15, 28), 34, 46)),
      in(hair, span(span({{61}, {62}}, 56, 59), 84, 86)),
      in(crown, {{87}}),
      in(earrings, {{60}}),
  };
  // c_peach_r (back)
  const std::vector<Region> back{
      in(dress, span({{10}, {17}, {18}, {19}}, 0, 3)),
      in(gloves, span(span({}, 4, 7), 11, 14)),
      in(hair, span({}, 20, 26)),
      in(crown, {{30}}),
      in(earrings, {{29}}),
  };
  for (int disc = 0; disc < 2; disc++) {
    const int pick = disc ? PORT_PLAY_AS_PEACH : -1;
    sets.push_back(Set{disc ? "a/c_peach-" : "a/c_peach_pc-", -1, front, -1, pick});
    sets.push_back(Set{disc ? "a/c_peach_r-" : "a/c_peach_r_pc-", -1, back, -1, pick});
  }

  // c_koopa's 41 textures (30: the Star Rod; ours adds his hammers after them, 41 on, never his)
  const std::vector<Area> notRod = span(span({}, 0, 29), 31, 40);
  // (the horns and spikes: not his belly, whose tan lines are near their yellow: texture 40's left half,
  // and the belly in his whole picture, 0)
  const std::vector<Area> horns = span(span({{40, 0.5f, 0.f, 1.f, 1.f},
                                             {0, 0.f, 0.f, 1.f, 0.7f},
                                             {0, 0.f, 0.7f, 0.37f, 1.f},
                                             {0, 0.6f, 0.7f, 1.f, 1.f}},
                                            1, 29),
                                       31, 39);
  const std::vector<Region> bowser{
      Region{kBowserShell, 135.f, 22.f, 8.f, 0.4f, 0.12f, Hsl{135.f, 0.8f, 0.3f}, 1.f, notRod},
      // (his hair's highlights are as orange as his skin: told apart by where they are, the hair's own
      // textures and the top of his whole picture, 0, not its mouth's red; the skin the rest of it)
      Region{kBowserHair, 12.f, 17.f, 5.f, 0.6f, 0.35f, Hsl{12.f, 0.9f, 0.58f}, 0.66f, // (not his paler snout and cheeks)
             span({{0, 0.f, 0.f, 1.f, 0.36f}}, 16, 22)},
      blendless(Region{kBowserSkin, 32.f, 7.f, 4.f, 0.75f, 0.28f, Hsl{32.f, 1.f, 0.48f}, 0.64f,
                       span(span({{15}, {0, 0.f, 0.36f, 1.f, 1.f}}, 1, 9), 31, 40)}),
      Region{kBowserSpikes, 50.f, 9.f, 5.f, 0.6f, 0.3f, Hsl{50.f, 1.f, 0.6f}, 0.74f, horns},
      // (by place in each texture that has them, his wrists' cuffs and his collar: not his claws and
      // spikes beside them, as grey)
      greyPart(kBowserBracelets, 0.3f, 0.64f, 0.15f, Hsl{0.f, 0.f, 0.48f},
               {{0, 0.34f, 0.4f, 0.64f, 0.78f},
                {15, 0.69f, 0.82f, 0.9f, 1.f},
                {15, 0.37f, 0.55f, 0.53f, 0.72f},
                {31, 0.48f, 0.15f, 0.91f, 0.73f},
                {32, 0.48f, 0.15f, 0.91f, 0.73f},
                {33, 0.48f, 0.15f, 0.91f, 0.73f},
                {34, 0.48f, 0.15f, 0.91f, 0.73f},
                {37, 0.42f, 0.15f, 0.86f, 0.72f},
                {38, 0.42f, 0.15f, 0.86f, 0.72f},
                {39, 0.5f, 0.03f, 0.93f, 0.66f},
                {39, 0.1f, 0.36f, 0.33f, 0.9f},
                {40, 0.f, 0.04f, 0.24f, 0.43f}}),
  };
  for (int disc = 0; disc < 2; disc++) {
    sets.push_back(Set{disc ? "a/c_koopa-" : "a/c_koopa_pc-", -1, bowser, -1, disc ? PORT_PLAY_AS_BOWSER : -1});
  }

  // their faces on the status bar and in the menus, cut from those textures
  // (port/assets/luigi/art/recipes): by colour alone
  auto all = [](std::vector<Region> rs) {
    for (Region& r : rs) {
      r.areas.clear();
    }
    return rs;
  };
  Set luigiFaces{nullptr, -1, {luigiCap, luigiOveralls}};
  luigiFaces.face = PORT_PLAY_AS_LUIGI;
  sets.push_back(luigiFaces);
  Set peachFaces{nullptr, -1, all({hair, earrings, dress})};
  peachFaces.face = PORT_PLAY_AS_PEACH;
  sets.push_back(peachFaces);
  Set bowserFaces{nullptr, -1, all({bowser[0], bowser[1], bowser[2], bowser[3]})};
  bowserFaces.face = PORT_PLAY_AS_BOWSER;
  sets.push_back(bowserFaces);
}

std::vector<Set> makeSets() {
  // Mario: the red of his cap and shirt (not the orange of his skin, the
  // browns of his hair and shoes) and the blue of his overalls (not his
  // gloves' grey shading); field, back views, battle and scenes (b_mario and
  // e_mario use a_mario's textures)
  const Region cap{kCap, 4.f, 12.f, 5.f, 0.62f, 0.28f, kMarioRed}; // (as saturated as no shoe is)
  // (and the cap's highlights, more orange: as light as no shoe is)
  const Region capLight{kCap, 19.5f, 5.5f, 3.f, 0.6f, 0.47f, kMarioRed};
  const Region overalls{kOveralls, 228.f, 22.f, 8.f, 0.35f, 0.12f, kMarioBlue};
  const Region hair{kPartner, 40.f, 9.f, 5.f, 0.55f, 0.25f, kGoombellaHair};
  const Region vivian{kVivian, 290.f, 22.f, 8.f, 0.30f, 0.10f, kVivianPurple};
  // The partners (each measured over all of its file's textures, the parts
  // around it left as they are): Koops's green shell, and his hoodie's pale
  // blue (not his shorts' deep blue or the sweat drop's cyan)
  const Region koopsShell{kKoopsShell, 125.f, 20.f, 8.f, 0.4f, 0.08f, kKoopsGreen};
  const Region koopsHoodie{kKoopsHoodie, 212.f, 7.f, 5.f, 0.2f, 0.5f, kKoopsBlue};
  // Flurrie's hair: her lavender's hue, but deeper than her body (her face,
  // arms and cloud are lighter and greyer); its highlights more violet
  const Region flurrieHair{kFlurrieHair, 252.f, 6.f, 2.f, 0.42f, 0.45f, kFlurriePurple, 0.70f};
  const Region flurrieShine{kFlurrieHair, 255.f, 6.f, 2.f, 0.58f, 0.66f, kFlurriePurple, 0.76f};
  // Flurrie's jewelry: the gold of her necklace's beads (the parts sheet, 8) and her bracelets (her hands, 36 to
  // 43), with its dark brown rim, and her earring's green (8, its pale highlight too); no other part of her is of
  // either hue. One colour for all of it, each moved from its own (the earring keeps its darker shade).
  const Region flurrieGold{kFlurrieJewelry, 48.f, 10.f, 5.f, 0.35f, 0.12f, Hsl{50.f, 0.95f, 0.6f}, 1.f,
                           span({{8}}, 36, 43)};
  const Region flurrieGreen{kFlurrieJewelry, 148.f, 30.f, 8.f, 0.25f, 0.12f, Hsl{155.f, 0.6f, 0.42f}, 1.f, {{8}}};
  // Bobbery's body: the bomb's brown, in his face's texture and his body's
  // (4 and 32; the others' wheel and shoe soles are browns of its hue)
  const Region bobberyBody{kBobberyBody, 31.f, 7.f, 2.f, 0.3f, 0.06f, kBobberyBrown, 0.5f, whole({4, 32})};
  // Goombella's helmet: its khaki, in her face pictures (0 and 1) and the
  // head's texture (10) but not her lamp's ring (its grey is of the same hue)
  // or the Tattle book's green
  const Region goombellaHelmet{kGoombellaHelmet, 82.f, 24.f, 8.f, 0.08f, 0.3f, Hsl{70.f, 0.22f, 0.62f}, 1.f,
                               {{0}, {1}, {10, 0.f, 0.f, 1.f, 0.6f}, {10, 0.f, 0.6f, 0.55f, 1.f},
                                {10, 0.72f, 0.75f, 1.f, 1.f}}};
  // Flurrie's dress: her body's lavender, in the textures of her body (44), her whole picture (0) and her bust,
  // the two balls at the bottom left of her parts sheet (8) under the necklace (her chest is her
  // dress's colour), and her shoulders, the upper arm at her side and raised (31 and 32): cut flat where they
  // meet her body, with no line there, they showed as a lavender patch between the necklace and the arm; as
  // sleeves they end at the elbow's line. Not her face's, forearms' (33 to 35) and hands', the same lavender
  const Region flurrieDress{kFlurrieDress, 243.f, 14.f, 6.f, 0.1f, 0.45f, Hsl{243.f, 0.45f, 0.8f}, 1.f,
                            {{0}, {44}, {8, 0.f, 0.68f, 0.42f, 1.f}, {31}, {32}}};
  // Bobbery's fuse: the rope's gold, its own texture (16) and where it is
  // in his whole picture (0), not the wheel's knob under it
  const Region bobberyFuse{kBobberyFuse, 45.f, 12.f, 5.f, 0.3f, 0.2f, Hsl{44.f, 0.7f, 0.5f}, 1.f,
                           {{16}, {0, 0.6f, 0.f, 0.72f, 0.24f}, {0, 0.72f, 0.f, 0.85f, 0.14f}}};
  // Vivian's hat: its deep pink (not her cheeks', greyer) and her hair's
  // curls, lighter, in the head's textures (not her lips')
  const Region vivianHat{kVivianHat, 338.f, 14.f, 5.f, 0.72f, 0.22f, Hsl{340.f, 0.85f, 0.47f}, 0.62f};
  const Region vivianHair{kVivianHair, 5.f, 13.f, 6.f, 0.35f, 0.56f, Hsl{3.f, 0.8f, 0.78f}, 1.f,
                          whole({0, 1, 2, 8})};
  // Ms. Mowz's mask and its eye holes, and her cape: one red (not her ears'
  // pink), told apart by where they are: the mask on her face pictures' left
  // (0, 1) and at the atlas's bottom left (2), the cape's ends beside it
  const Region mowzMask{kMowzMask, 10.f, 6.f, 3.f, 0.8f, 0.24f, kMowzRed, 0.52f, [] {
                          std::vector<Area> a{{0, 0.f, 0.f, 0.6f, 1.f}, {1, 0.f, 0.f, 0.6f, 1.f},
                                              {2, 0.f, 0.5f, 0.42f, 1.f}};
                          for (int t = 21; t <= 42; t++) {
                            a.push_back(Area{t});
                          }
                          return a;
                        }()};
  const Region mowzCape{kMowzCape, 10.f, 6.f, 3.f, 0.8f, 0.24f, kMowzRed, 0.52f,
                        {{0, 0.6f, 0.f, 1.f, 1.f}, {1, 0.6f, 0.f, 1.f, 1.f}, {2, 0.42f, 0.3f, 0.7f, 1.f}}, kMowzMask};
  std::vector<Set> sets;
  // (not his mouths' and tongues' red, his shoes' red-brown shading, his sweat drops' blue or the pale
  // lavender of 53 and 90: their colours are near the cap's and the overalls', and were tinted with them)
  std::vector<int> notMario{53, 90, 111, 112}, notMarioBack{14, 51};
  for (int t = 129; t <= 150; t++) {
    notMario.push_back(t);
  }
  for (int t = 116; t <= 140; t++) {
    notMarioBack.push_back(t);
  }
  sets.push_back(Set{"a/a_mario-", -1, {without(cap, notMario), without(capLight, notMario), without(overalls, notMario)}});
  sets.push_back(Set{"a/a_mario_r-", -1,
                     {without(cap, notMarioBack), without(capLight, notMarioBack), without(overalls, notMarioBack)}});
  // His paper forms drawn from pictures of their own, not from a capture of his model: the plane's fold and flight
  // (p_hikohki, 0 to 5, each a picture of him on the sheet) and the boat's (p_hune: not its plain sheet, 0, or the
  // star paper inside, 2, whose sky blue is the overalls' hue). The other forms (tube, side, spring, spin, pipe)
  // draw a capture of his model, recoloured already. The emblems' copies (_g, _y, _v) stay, as a_mario_l's do.
  sets.push_back(Set{"a/p_hikohki-", -1, {cap, capLight, overalls}});
  sets.push_back(Set{"a/p_hune-", -1, {without(cap, {0, 2}), without(capLight, {0, 2}), without(overalls, {0, 2})}});
  // (her hair, not her Tattle book's label, 2 to 7 and 9, nor her lamp's glass in her face pictures, 0 and 1,
  // and her head's atlas, 10: their gold and peach are her hair's)
  sets.push_back(Set{nullptr, -1,
                     {without(hair, {2, 3, 4, 5, 6, 7, 9},
                              {{0, 0.24f, 0.16f, 0.45f, 0.38f}, {1, 0.24f, 0.16f, 0.45f, 0.38f},
                               {10, 0.6f, 0.6f, 0.74f, 0.74f}}),
                      goombellaHelmet},
                     kGoombella});
  sets.push_back(Set{nullptr, -1, {vivian, vivianHat, vivianHair}, kVivianOwner});
  sets.push_back(Set{nullptr, -1, {koopsShell, koopsHoodie}, kKoops});
  sets.push_back(Set{nullptr, -1, {flurrieHair, flurrieShine, flurrieDress, flurrieGold, flurrieGreen}, kFlurrie});
  sets.push_back(Set{nullptr, -1, {bobberyBody, bobberyFuse}, kBobbery});
  sets.push_back(Set{nullptr, -1, {mowzMask, mowzCape}, kMowz});
  // the banners: all of their colour (the outline is grey)
  sets.push_back(Set{nullptr, 0, {{kHudHp, 355.f, 40.f, 15.f, 0.2f, 0.f, Hsl{355.f, 1.0f, 0.78f}}}});
  sets.push_back(Set{nullptr, 1, {{kHudFp, 30.f, 40.f, 15.f, 0.2f, 0.f, Hsl{32.f, 0.9f, 0.50f}}}});
  sets.push_back(Set{nullptr, 2, {{kHudSp, 205.f, 40.f, 15.f, 0.2f, 0.f, Hsl{205.f, 0.5f, 0.63f}}}});
  // the status bar's faces (their heart, at the top right, left out) and the
  // menus' pictures, as their models where the picture's colours allow
  const std::vector<Area> face{{0, 0.f, 0.42f, 1.f, 1.f}, {0, 0.f, 0.f, 0.52f, 0.42f}};
  auto in = [](Region r, std::vector<Area> a) {
    r.areas = std::move(a);
    return r;
  };
  sets.push_back(Set{nullptr, 3, {cap, capLight}});
  sets.push_back(Set{nullptr, 4, {in(hair, {{0, 0.f, 0.f, 0.42f, 1.f}}), in(goombellaHelmet, face)}});
  sets.push_back(Set{nullptr, 7, {flurrieHair, flurrieShine}});
  sets.push_back(Set{nullptr, 8, {in(vivian, face), in(vivianHat, face), in(vivianHair, face)}});
  sets.push_back(Set{nullptr, 9, {in(mowzMask, face)}});
  const Region spriteHair{kPartner, 43.f, 7.f, 4.f, 0.82f, 0.3f, Hsl{42.f, 0.9f, 0.5f}, 1.f, {{0, 0.55f, 0.f, 1.f, 0.8f}}};
  sets.push_back(Set{nullptr, 10, {spriteHair, in(goombellaHelmet, {})}});
  sets.push_back(Set{nullptr, 11, {in(koopsShell, {})}});
  sets.push_back(Set{nullptr, 13, {flurrieHair, flurrieShine}});
  sets.push_back(Set{nullptr, 14, {vivian, in(vivianHair, {})}});
  sets.push_back(Set{nullptr, 15, {in(mowzMask, {})}});
  playAsSets(sets);
  // The outlines (the outline pass): whose ink each model's textures take, how bright that ink is at most
  // (measured at the silhouette of each file's textures: the ink's brightest channel, and room over it for
  // its blends), and the textures and boxes with no outline to colour: eyes and mouths, which are drawings
  // of their own on the face, and the things held or kicked up (hammers, the Tattle book, dust, sweat).
  // Each list was read off a sheet of the file's textures with the outline in blue.
  auto range = [](std::vector<int> v, int first, int last) {
    for (int t = first; t <= last; t++) {
      v.push_back(t);
    }
    return v;
  };
  // The status bar's faces, the menus' small pictures and the Play as faces keep the game's own line, every
  // one of them: they are stickers a few texels across, with a white rim and a grey shadow of their own, and
  // a line recoloured at that size read as a scribble on some (Bobbery's) and not at all on others.
  sets.push_back(Set{nullptr, -1, {}, kYoshi}); // (no colours of the Wardrobe's: his outline only)
  for (Set& s : sets) {
    const std::string file = s.file != nullptr ? s.file : "";
    const bool ours = file.find("_pc-") != std::string::npos;
    if (file == "a/a_mario-") {
      // (not the dust he kicks up, 15 to 18, the hammers alone, 19 to 30, the moon and the puff, 53 and
      // 90, his sweat drops, 111 and 112, his eyes, 113 to 129, or his open mouths, 130 and 131; and in
      // his whole picture, 0, the eyes, which touch the cap's brim's line)
      s.ink = kMarioOutline;
      s.inkMax = 92;
      s.noInk = range(range({53, 90}, 15, 30), 111, 131);
      s.noInkAreas = {{0, 0.35f, 0.38f, 0.51f, 0.50f}};
    } else if (file == "a/a_mario_r-") {
      // (his back: the puff, 51, the eyes, 54 to 62, the hammers, 84 to 95)
      s.ink = kMarioOutline;
      s.inkMax = 92;
      s.noInk = range(range({51}, 54, 62), 84, 95);
    } else if (file == "a/c_luigi-" || file == "a/c_luigi_pc-") {
      // (not his mouth, 8, or his eyes, 9 and 10)
      s.ink = kLuigiOutline;
      s.inkMax = 80;
      s.noInk = {8, 9, 10};
      s.inkLast = ours ? 26 : -1;
    } else if (file.rfind("a/c_peach_r", 0) == 0) {
      s.ink = kPeachOutline;
      s.inkMax = 176;
      s.inkStep = 70;
      s.noInk = {18};
      s.inkLast = ours ? 30 : -1;
    } else if (file.rfind("a/c_peach", 0) == 0) {
      // (her dress's line is dark maroon at the silhouette and a lighter maroon along its folds and some
      // of its edges: both, by the wider step; not her mouths, 52 and 64 to 69, or her eyes, 70 to 83)
      s.ink = kPeachOutline;
      s.inkMax = 176;
      s.inkStep = 70;
      s.noInk = range({52}, 64, 83);
      s.inkLast = ours ? 101 : -1;
    } else if (file.rfind("a/c_koopa", 0) == 0) {
      // (not his eyes, 12 and 25 to 29, the Star Rod, 30, the inside of his mouth and his tongue in the
      // sheet of his parts, 15, or the eye in his whole picture, 0)
      s.ink = kBowserOutline;
      s.inkMax = 96;
      s.noInk = range({12}, 25, 30);
      s.noInkAreas = {{15, 0.64f, 0.f, 1.f, 0.28f}, {0, 0.19f, 0.2f, 0.27f, 0.33f}};
      // (the dark copy of his cheek in 15, drawn behind the cheek: its rim is the line round his cheek and jaw)
      s.inkAreas = {{15, 0.38f, 0.f, 0.64f, 0.19f}};
      s.inkLast = ours ? 40 : -1;
    } else if (s.owner >= 0) {
      static const struct {
        int slot, inkMax;
      } kOwnerInk[kOwners] = {{kGoombellaOutline, 120}, {kKoopsOutline, 88}, {kBobberyOutline, 72},
                              {kFlurrieOutline, 128}, {kVivianOutline, 80}, {kMowzOutline, 84},
                              {kYoshiOutline, 72}};
      s.ink = kOwnerInk[s.owner].slot;
      s.inkMax = kOwnerInk[s.owner].inkMax;
      switch (s.owner) {
      case kGoombella:
        // (not her Tattle book, 2 to 9, her brows, eyes and mouths, 11 to 41, or the faces of her two whole
        // pictures, 0 and 1)
        s.noInk = range(range({}, 2, 9), 11, 41);
        s.noInkAreas = {{0, 0.09f, 0.36f, 0.66f, 0.88f}, {1, 0.09f, 0.36f, 0.66f, 0.88f}};
        break;
      case kKoops: // (his blush, 3, mouth, 9, eyes, 10 to 17, and eyelids, 18 to 21: their line lies on his eyes)
        s.noInk = range({3}, 9, 21);
        break;
      case kBobbery:
        // (his body is nearly as dark as his line: the body keeps its colour, by its width, and only the
        // line round it changes. Not the blasts, 1 to 3 and 10 to 15, his eyes, 23 to 31, or the eyes in
        // his two whole pictures, 0 and 4, whose dark rims are slivers of his body, and the anchor badge on his
        // cap, in 0 and in his caps, 17 to 19: his emblem)
        s.noInk = range(range(range({}, 1, 3), 10, 15), 23, 31);
        s.noInkAreas = {{0, 0.24f, 0.36f, 0.36f, 0.56f}, {4, 0.3f, 0.4f, 0.72f, 0.68f}, {0, 0.33f, 0.14f, 0.45f, 0.35f},
                        {17, 0.19f, 0.21f, 0.35f, 0.54f}, {18, 0.2f, 0.19f, 0.37f, 0.52f}, {19, 0.19f, 0.29f, 0.35f, 0.55f}};
        break;
      case kFlurrie:
        // (her navy line's blue runs to 127: at 112 the lines round her eyes' openings and one of her body's
        // balls stayed navy. Not her lips, 1 to 7, eyes and eyelids, 9 to 16 and 19 to 24, or lashes, 25 to 30)
        s.noInk = range(range(range({}, 1, 7), 9, 16), 19, 30);
        // (and the rims of the two openings in her face piece, 8, that her eyes show through: they are her
        // eyes' line, not her outline)
        s.noInkAreas = {{8, 0.515f, 0.605f, 0.715f, 0.765f}};
        break;
      case kVivianOwner: // (her mouths, 34 to 45)
        s.noInk = range({}, 34, 45);
        break;
      case kMowz: // (her eyes and mouths, 21 to 42, and her sparkles, 43 to 45; her tail, 3 to 5, is a line alone)
        s.noInk = range({}, 21, 45);
        s.inkAll = {3, 4, 5};
        // (her nose is a dark dot at the tip of her snout, on the silhouette: not the line's)
        s.noInkAreas = {{0, 0.f, 0.55f, 0.12f, 0.73f}, {1, 0.f, 0.55f, 0.12f, 0.73f}, {2, 0.655f, 0.43f, 0.76f, 0.6f}};
        break;
      case kYoshi: // (his mouth, 22, and eyes, 28 to 36)
        s.noInk = range({22}, 28, 36);
        break;
      default:
        break;
      }
    }
  }
  return sets;
}

std::vector<Set> sSets;
// the game's textures recoloured now, by address, and how many sets have each (portCosmeticsTexRecoloured: the
// remake's models leave a recoloured character to the GameCube's)
std::unordered_map<const void*, int> sRecoloured;
// and the set that recoloured each (the last one: portCosmeticsTexColours)
std::unordered_map<const void*, const Set*> sRecolouredBy;

void clearSet(Set& s) {
  for (auto& t : s.applied) {
    if (t.reg.id != 0) {
      aurora::texture::unregister_replacement(t.reg);
    }
    if (const auto it = sRecoloured.find(t.data); t.data != nullptr && it != sRecoloured.end() && --it->second <= 0) {
      sRecoloured.erase(it);
      sRecolouredBy.erase(t.data);
    }
  }
  s.applied.clear();
  s.key.clear();
  s.wearing.clear();
}

// TTYD_COSMETIC_PROBE=owner:index,index...: those textures of that partner
// (Owner's order) painted in hues around the wheel, the first red, wherever
// they're drawn: which texture is which part, for writing a mask
struct Probe {
  int owner = -1;
  std::vector<int> tex;
};
const Probe& probe() {
  static const Probe p = [] {
    Probe o;
    const char* e = SDL_getenv("TTYD_COSMETIC_PROBE");
    if (e == nullptr || std::strchr(e, ':') == nullptr) {
      return o;
    }
    o.owner = std::atoi(e);
    for (const char* q = std::strchr(e, ':') + 1; *q != '\0';) {
      o.tex.push_back(std::atoi(q));
      while (*q != '\0' && *q != ',') {
        q++;
      }
      if (*q == ',') {
        q++;
      }
    }
    return o;
  }();
  return p;
}

int probeIndex(const Set& s, int index) {
  const Probe& p = probe();
  if (s.owner < 0 || s.owner != p.owner) {
    return -1;
  }
  for (size_t k = 0; k < p.tex.size(); k++) {
    if (p.tex[k] == index) {
      return int(k);
    }
  }
  return -1;
}

// a red part, or a part of one (Mario's cap's highlights: their ref is his red)
bool redPart(const Region& r) {
  return !r.grey && (std::fabs(hueDelta(r.hue, 355.f)) < 16.f || std::fabs(hueDelta(r.ref.h, 355.f)) < 16.f);
}

// The outline round everything, which no part takes: near black, or the figure's own dark brown-red
// outline (Mario's 5/56/14); a part's own dark edge (Mario's overalls' navy, Luigi's cap's dark green)
// is its hue, well saturated, and so the part's. A red part (Mario's cap and shirt) has the outline's
// own hue: there the outline is what is darker than 0.2, or as dark as 0.3 and greyer (the sleeve's
// thick outline, 358/43/22), and the part's dark rim the saturated rest (7/73/24).
bool outlineFor(const Region& r, const Hsl& p) {
  const bool outlineRed = redPart(r);
  if (p.l < 0.07f) {
    return true;
  }
  if (outlineRed) {
    return p.l < 0.2f || (p.l < 0.3f && p.s < 0.5f);
  }
  if (p.l >= 0.2f) {
    return false;
  }
  return r.grey || std::fabs(hueDelta(p.h, r.hue)) > r.half + r.soft || p.s < 0.3f;
}

// Texel p (rgb pc) is shading of part r grown from texel f (rgb fc) beside it: 1 of the part's hue band,
// darker or greyer than its test asks; 2 a blend at its edge, further off in hue (with the outline,
// darker; with the next part, a hue between, as a seam's purple between red and blue), never as light
// as a pale part beside it (skin); 0 neither. Never lighter than its lMax, never the outline, and no
// further in colour from f than a shading's step (a big step is another part's edge). A grey part's:
// as grey.
int shadeOf(const Region& r, const Hsl& p, const uint8_t* pc, const uint8_t* fc) {
  if ((r.lMax < 1.f && p.l > r.lMax + 0.04f) || outlineFor(r, p)) {
    return 0;
  }
  int step = 0;
  for (int k = 0; k < 3; k++) {
    step = std::max(step, std::abs(int(pc[k]) - int(fc[k])));
  }
  if (r.grey) {
    return step <= 80 && p.s <= r.satMax + 0.12f && p.l >= r.lMin - 0.15f ? 1 : 0;
  }
  const float dh = std::fabs(hueDelta(p.h, r.hue));
  if (step <= 140 && dh <= r.half + r.soft && p.s >= std::max(r.satMin * 0.6f, 0.2f)) {
    return 1;
  }
  // (a red part's blends only toward purple: from red toward yellow are the skin's, hair's, shoes' and the
  // buttons' own colours, never a blend of the red)
  const float toward = hueDelta(p.h, r.hue);
  const bool redToYellow = redPart(r) && toward > r.half + r.soft;
  if (!r.noBlend && !redToYellow && step <= 130 && dh <= r.half + r.soft + 40.f && p.s >= 0.25f &&
      p.l <= std::max(0.66f, r.ref.l + 0.1f)) {
    return 2;
  }
  return 0;
}

// TTYD_COSMETIC_DUMP=<folder>: each texture recoloured written there as it was and as it is now
// (<set>_<index>_was.png, _now.png), and a log line of its texels taken whole and in part: to see that
// a part is covered and nothing else is
const char* dumping() {
  static const char* sDir = SDL_getenv("TTYD_COSMETIC_DUMP");
  return sDir != nullptr && sDir[0] != '\0' ? sDir : nullptr;
}
int sDumpStats[3]; // (texels taken whole, in part, and spots: left out beside a part, of its colour)

void dumpPng(const std::string& path, const std::vector<uint8_t>& rgba, int w, int h) {
  SDL_Surface* s = SDL_CreateSurfaceFrom(w, h, SDL_PIXELFORMAT_RGBA32, const_cast<uint8_t*>(rgba.data()), w * 4);
  if (s != nullptr) {
    SDL_SavePNG(s, path.c_str());
    SDL_DestroySurface(s);
  }
}

std::string setName(const Set& s) {
  std::string n = s.file != nullptr ? s.file
                  : s.face >= 0     ? "face" + std::to_string(s.face)
                  : s.owner >= 0    ? "owner" + std::to_string(s.owner)
                                    : "hud" + std::to_string(s.hudPart);
  for (char& c : n) {
    if (c == '/' || c == '-') {
      c = '_';
    }
  }
  return n;
}

// ------------------------------------------------------------ the outline
//
// The ink line round each part, in a colour of the player's choosing (one for each character). The game
// draws every part with a dark line round it, in an ink of the part's own (Mario's head and shoes dark
// brown, his sleeves dark red, his overalls navy, his gloves dark grey), and his moustache, eyes and the
// shadow under his cap's brim nearly as dark. The outline is told from those by shape:
//  1. ink starts at the silhouette: the opaque texels beside a transparent one that are darker than the
//     set's inkMax (their brightest channel), and runs from there over the dark texels near the colour it
//     started as (kInkStep): round the part and along the lines inside that join it (the cap's brim, the
//     hairline, a glove's fingers). A dark drawing it doesn't touch (an eye in the middle of the face, the
//     ear's line) or of another dark colour (a black eye beside the brown line) is never reached;
//  2. a stroke is thin: ink wider than twice kInkRim is a dark part (the moustache, a shadow), which keeps
//     its colour but for a band of kInkBand along the silhouette, where the line round it runs;
//  3. every other line, wherever it is: a valley darker than the texels on both sides of it (kLineContrast),
//     a line inside a piece that the silhouette's ink doesn't run to, in an ink of its own (Bowser's belly
//     plates, hair and claws, a glove's fingers); but a little dot or ring on its own (kDetail: an eye, a
//     button, a bolt) is the game's own drawing;
//  4. an island that is mostly ink is a dark thing with no line round it (an eye's own texture, a hole).
// The ink takes the new colour whole; the texels between it and the part beside it (their blend, which
// keeps the line's edge smooth) take as much of it as they had of the ink, so no fringe of the old line is
// left. Nothing else changes: with the game's own outline (the slot at 0) this pass isn't run at all.
//
// A line in a colour near the parts it bounds would vanish (white round Mario's gloves, Ms. Mowz or Yoshi's
// belly; red round Mario's cap), and with it the fingers, the arm over the body, the eye's rim. So where the
// colour is near the parts beside a line (kInkNear, in CIE L*a*b*, three in four of them), only the line's
// outer half at the silhouette takes it, and the rest of it keeps the game's ink: the edge of the character
// is always in the colour, and nothing drawn inside is lost. A line with a far part on one side takes the
// colour. (inkKeep)
constexpr int kInkRim = 3, kInkBand = 3, kInkSpeck = 14;
constexpr float kInkSolid = 0.85f;
// (ink runs on over texels this much brighter than inkMax, if they are still its colour: Flurrie's navy
// line's blue is at 96 to 127, on both sides of her 112, and the line came out in dashes; never past
// kInkSoftTop, where the pale grey lines of white things begin: Peach's petticoat's lace took the colour)
constexpr int kInkSoft = 24, kInkSoftTop = 160;
constexpr int kInkReach = 4;     // (how far from a line's texel the part beside it is looked for)
// (a colour this near a part, as L*a*b* distance, doesn't show as its line; nor one up to kInkNearHue away whose
// lightness is within kInkNearL of the part's, a hue alone: white on Bowser's cream belly is 31 away, 0.7 in L*,
// blue on Flurrie's purple hair 43, 16 in L*, and shows)
constexpr float kInkNear = 30.f, kInkNearHue = 40.f, kInkNearL = 10.f;
// (a line inside: darker, as L*, by kLineContrast than the brightest texel within kLineReach on either side)
constexpr int kLineReach = 4;
constexpr float kLineContrast = 25.f;
// (a closed little drawing inside a part, no wider or taller than kDetail: a button, a bolt, an eye)
constexpr int kDetail = 14;
int sInkStats; // (the dump's: texels given the outline's colour, whole or in part)
// (and on Auto, the line's texels each part's shade took, by part and colour: "auto ink" in the dump's log, the
// cosmetic_outline_auto_* rows)
std::map<std::pair<int, int64_t>, int> sAutoInkStats;
void toLab(const float rgb[3], float lab[3]);

// (fn(m) for each of texel at's neighbours in the texture)
template <typename Fn>
void around(size_t at, int w, int h, Fn&& fn) {
  const int x = int(at % size_t(w)), y = int(at / size_t(w));
  for (int dy = -1; dy <= 1; dy++) {
    for (int dx = -1; dx <= 1; dx++) {
      const int nx = x + dx, ny = y + dy;
      if ((dx != 0 || dy != 0) && nx >= 0 && ny >= 0 && nx < w && ny < h) {
        fn(size_t(ny) * size_t(w) + size_t(nx));
      }
    }
  }
}

// m grown by n texels; past the texture's edge counts as edge
void growMask(std::vector<uint8_t>& m, int w, int h, int n, bool edge) {
  std::vector<uint8_t> g(m.size());
  for (int k = 0; k < n; k++) {
    for (int y = 0; y < h; y++) {
      for (int x = 0; x < w; x++) {
        bool on = m[size_t(y) * size_t(w) + size_t(x)] != 0;
        for (int dy = -1; dy <= 1 && !on; dy++) {
          for (int dx = -1; dx <= 1 && !on; dx++) {
            const int nx = x + dx, ny = y + dy;
            on = (nx < 0 || ny < 0 || nx >= w || ny >= h) ? edge : m[size_t(ny) * size_t(w) + size_t(nx)] != 0;
          }
        }
        g[size_t(y) * size_t(w) + size_t(x)] = on;
      }
    }
    m.swap(g);
  }
}

// the outline's texels of px (w by h, RGBA), or false: it has none
bool inkMask(const std::vector<uint8_t>& px, int w, int h, const Set& s, bool all, std::vector<uint8_t>& ink) {
  const int inkMax = s.inkMax, inkStep = s.inkStep;
  const int softMax = std::max(inkMax, std::min(inkMax + kInkSoft, kInkSoftTop));
  const size_t n = size_t(w) * size_t(h);
  std::vector<uint8_t> op(n), dark(n), soft(n);
  std::vector<uint32_t> queue;
  for (size_t i = 0; i < n; i++) {
    op[i] = px[i * 4 + 3] >= 128;
  }
  for (size_t i = 0; i < n; i++) {
    const uint8_t* p = &px[i * 4];
    const int hi = std::max(p[0], std::max(p[1], p[2]));
    dark[i] = op[i] && hi < inkMax;
    soft[i] = op[i] && hi < softMax;
  }
  ink.assign(n, 0);
  std::vector<int16_t> origin(n * 3);
  for (size_t i = 0; i < n; i++) {
    if (!dark[i]) {
      continue;
    }
    bool edge = false;
    int sum[3] = {px[i * 4], px[i * 4 + 1], px[i * 4 + 2]}, count = 1;
    around(i, w, h, [&](size_t m) {
      if (!op[m]) {
        edge = true;
      } else if (dark[m]) {
        for (int k = 0; k < 3; k++) {
          sum[k] += px[m * 4 + k];
        }
        count++;
      }
    });
    if (edge) {
      ink[i] = 1;
      for (int k = 0; k < 3; k++) {
        origin[i * 3 + k] = int16_t(sum[k] / count); // (the ink there, its texels' noise evened out)
      }
      queue.push_back(uint32_t(i));
    }
  }
  if (queue.empty()) {
    return false;
  }
  for (size_t q = 0; q < queue.size(); q++) {
    const size_t at = queue[q];
    around(at, w, h, [&](size_t m) {
      if (!soft[m] || ink[m]) {
        return;
      }
      for (int k = 0; k < 3; k++) {
        if (std::abs(int(px[m * 4 + k]) - int(origin[at * 3 + k])) > inkStep) {
          return;
        }
      }
      ink[m] = 1;
      for (int k = 0; k < 3; k++) {
        origin[m * 3 + k] = origin[at * 3 + k];
      }
      queue.push_back(uint32_t(m));
    });
  }
  if (all) {
    return true; // (a line alone: all of it)
  }
  // 3. every other line (found here, joined after the opening, which it would widen past a stroke): a texel
  // darker than the part round it by kLineContrast (L*) and no brighter than the line's top: the lines inside
  // a paper piece that the silhouette's ink doesn't run to, in an ink of their own (Bowser's belly plates and
  // hair, a glove's fingers)
  std::vector<uint8_t> line(n, 0);
  {
    const int lineTop = std::max(inkMax, kInkSoftTop);
    std::vector<float> lum(n, 0.f);
    for (size_t i = 0; i < n; i++) {
      if (op[i]) {
        const float rgb[3] = {float(px[i * 4]), float(px[i * 4 + 1]), float(px[i * 4 + 2])};
        float lab[3];
        toLab(rgb, lab);
        lum[i] = lab[0];
      }
    }
    for (size_t i = 0; i < n; i++) {
      const uint8_t* p = &px[i * 4];
      if (!op[i] || ink[i] || std::max(p[0], std::max(p[1], p[2])) >= lineTop) {
        continue;
      }
      // (a valley: brighter by kLineContrast on both sides of it along one of the four directions, so the
      // darker side of two parts that meet, or a part's shading, isn't taken for a line)
      const int x = int(i % size_t(w)), y = int(i / size_t(w));
      static const int kDir[4][2] = {{1, 0}, {0, 1}, {1, 1}, {1, -1}};
      for (const auto& d : kDir) {
        float side[2] = {0.f, 0.f};
        for (int e = 0; e < 2; e++) {
          const int sx = e == 0 ? d[0] : -d[0], sy = e == 0 ? d[1] : -d[1];
          for (int k = 1; k <= kLineReach; k++) {
            const int nx = x + sx * k, ny = y + sy * k;
            if (nx < 0 || ny < 0 || nx >= w || ny >= h) {
              break;
            }
            side[e] = std::max(side[e], lum[size_t(ny) * size_t(w) + size_t(nx)]);
          }
        }
        if (std::min(side[0], side[1]) - lum[i] >= kLineContrast) {
          line[i] = 1;
          break;
        }
      }
    }
  }
  // 2. the dark parts: the ink opened by a square of 2 * kInkRim + 1
  const std::vector<uint8_t> whole = ink;
  std::vector<uint8_t> part(n), silhouette(n);
  for (size_t i = 0; i < n; i++) {
    part[i] = !ink[i];
    silhouette[i] = !op[i];
  }
  growMask(part, w, h, kInkRim, true);
  for (size_t i = 0; i < n; i++) {
    part[i] = !part[i];
  }
  growMask(part, w, h, kInkRim, false);
  growMask(silhouette, w, h, kInkBand, false);
  for (size_t i = 0; i < n; i++) {
    part[i] = part[i] && whole[i];
    if (part[i] && !silhouette[i]) {
      ink[i] = 0;
    }
  }
  // (bits of a dark part's ragged edge the opening left: the part's, not strokes)
  std::vector<uint8_t> seen(n, 0);
  for (size_t start = 0; start < n; start++) {
    if (!ink[start] || seen[start]) {
      continue;
    }
    queue.clear();
    queue.push_back(uint32_t(start));
    seen[start] = 1;
    bool atEdge = false, byPart = false;
    for (size_t q = 0; q < queue.size(); q++) {
      const size_t at = queue[q];
      atEdge |= silhouette[at] != 0;
      around(at, w, h, [&](size_t m) {
        byPart |= part[m] && !silhouette[m];
        if (ink[m] && !seen[m]) {
          seen[m] = 1;
          queue.push_back(uint32_t(m));
        }
      });
    }
    if (int(queue.size()) < kInkSpeck && !atEdge && byPart) {
      for (uint32_t m : queue) {
        ink[m] = 0;
      }
    }
  }
  // (the lines inside join now: after the opening, which they would have widened past a stroke)
  for (size_t i = 0; i < n; i++) {
    if (line[i] && !part[i]) {
      ink[i] = 1;
    }
  }
  // (a little drawing on its own inside a part, no wider or taller than kDetail, that is a dot (half or
  // more of its box ink: an eye, a nostril) or a ring round something (a button, a bolt, an eye's rim):
  // the game's own, not a line)
  std::fill(seen.begin(), seen.end(), uint8_t(0));
  for (size_t start = 0; start < n; start++) {
    if (!ink[start] || seen[start]) {
      continue;
    }
    queue.clear();
    queue.push_back(uint32_t(start));
    seen[start] = 1;
    bool atEdge = false;
    int x0 = w, y0 = h, x1 = -1, y1 = -1;
    for (size_t q = 0; q < queue.size(); q++) {
      const size_t at = queue[q];
      atEdge |= silhouette[at] != 0;
      const int x = int(at % size_t(w)), y = int(at / size_t(w));
      x0 = std::min(x0, x), y0 = std::min(y0, y), x1 = std::max(x1, x), y1 = std::max(y1, y);
      around(at, w, h, [&](size_t m) {
        if (ink[m] && !seen[m]) {
          seen[m] = 1;
          queue.push_back(uint32_t(m));
        }
      });
    }
    const int bw = x1 - x0 + 1, bh = y1 - y0 + 1;
    if (atEdge || bw > kDetail || bh > kDetail) {
      continue;
    }
    bool detail = 2 * queue.size() >= size_t(bw * bh);
    if (!detail) {
      // (a ring: texels inside its box that aren't ink and can't reach the box's border round the ink)
      const int fw = bw + 2, fh = bh + 2;
      std::vector<uint8_t> reached(size_t(fw * fh), 0);
      std::vector<int> fq;
      auto inkAt = [&](int fx, int fy) {
        const int x = x0 + fx - 1, y = y0 + fy - 1;
        return x >= x0 && y >= y0 && x <= x1 && y <= y1 && ink[size_t(y) * size_t(w) + size_t(x)] != 0;
      };
      reached[0] = 1;
      fq.push_back(0);
      for (size_t q = 0; q < fq.size(); q++) {
        const int fx = fq[q] % fw, fy = fq[q] / fw;
        static const int kStep[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        for (const auto& d : kStep) {
          const int nx = fx + d[0], ny = fy + d[1];
          if (nx >= 0 && ny >= 0 && nx < fw && ny < fh && !reached[size_t(ny * fw + nx)] && !inkAt(nx, ny)) {
            reached[size_t(ny * fw + nx)] = 1;
            fq.push_back(ny * fw + nx);
          }
        }
      }
      for (int fy = 1; fy <= bh && !detail; fy++) {
        for (int fx = 1; fx <= bw && !detail; fx++) {
          detail = !reached[size_t(fy * fw + fx)] && !inkAt(fx, fy);
        }
      }
    }
    if (detail) {
      for (uint32_t m : queue) {
        ink[m] = 0;
      }
    }
  }
  // 4. islands mostly ink
  std::fill(seen.begin(), seen.end(), uint8_t(0));
  bool any = false;
  for (size_t start = 0; start < n; start++) {
    if (!op[start] || seen[start]) {
      continue;
    }
    queue.clear();
    queue.push_back(uint32_t(start));
    seen[start] = 1;
    size_t inked = 0;
    for (size_t q = 0; q < queue.size(); q++) {
      const size_t at = queue[q];
      inked += whole[at];
      around(at, w, h, [&](size_t m) {
        if (op[m] && !seen[m]) {
          seen[m] = 1;
          queue.push_back(uint32_t(m));
        }
      });
    }
    const bool solid = float(inked) > kInkSolid * float(queue.size());
    for (uint32_t m : queue) {
      if (solid) {
        ink[m] = 0;
      }
      any |= ink[m] != 0;
    }
  }
  return any;
}

// (sRGB to CIE L*a*b*, D65)
void toLab(const float rgb[3], float lab[3]) {
  float c[3];
  for (int k = 0; k < 3; k++) {
    const float v = rgb[k] / 255.f;
    c[k] = v <= 0.04045f ? v / 12.92f : std::pow((v + 0.055f) / 1.055f, 2.4f);
  }
  const float xyz[3] = {(0.4124f * c[0] + 0.3576f * c[1] + 0.1805f * c[2]) / 0.9505f,
                        0.2126f * c[0] + 0.7152f * c[1] + 0.0722f * c[2],
                        (0.0193f * c[0] + 0.1192f * c[1] + 0.9505f * c[2]) / 1.089f};
  float f[3];
  for (int k = 0; k < 3; k++) {
    f[k] = xyz[k] > 0.008856f ? std::cbrt(xyz[k]) : 7.787f * xyz[k] + 16.f / 116.f;
  }
  lab[0] = 116.f * f[1] - 16.f;
  lab[1] = 500.f * (f[0] - f[1]);
  lab[2] = 200.f * (f[1] - f[2]);
}

// each texel's distance from mask m, in texels, up to far (255: further)
std::vector<uint8_t> inkDistance(std::vector<uint8_t> m, int w, int h, int far) {
  std::vector<uint8_t> d(m.size(), 255);
  for (size_t i = 0; i < m.size(); i++) {
    if (m[i]) {
      d[i] = 0;
    }
  }
  for (int k = 1; k <= far; k++) {
    growMask(m, w, h, 1, false);
    for (size_t i = 0; i < m.size(); i++) {
      if (m[i] && d[i] == 255) {
        d[i] = uint8_t(k);
      }
    }
  }
  return d;
}

// The ink that keeps the game's colour when the outline is each ink texel's colour to (0xRRGGBB, -1 none): the
// lines whose colour would be near the part beside them (parts: the texture with its parts recoloured), but for the
// outer half of the line at the silhouette, which always takes it.
std::vector<uint8_t> inkKeep(const std::vector<uint8_t>& ink, const std::vector<uint8_t>& was,
                             const std::vector<uint8_t>& parts, int w, int h, const std::vector<int64_t>& to) {
  const size_t n = size_t(w) * size_t(h);
  std::vector<uint8_t> keep(n, 0), outside(n), fill(n);
  float toLab3[3] = {0.f, 0.f, 0.f};
  int64_t labOf = -1;
  for (size_t i = 0; i < n; i++) {
    outside[i] = was[i * 4 + 3] < 128;
    fill[i] = !outside[i] && !ink[i];
  }
  // (the part beside a line's texel: the texels round it that aren't ink or its blend; near, if three in
  // four of them are: a line between a near part and a far one still shows against the far one, so it takes
  // the colour (Bowser in white: the line between his face and his shell))
  std::vector<uint8_t> near(n, 0);
  bool any = false;
  for (size_t i = 0; i < n; i++) {
    if (!ink[i] || to[i] < 0) {
      continue;
    }
    if (to[i] != labOf) {
      labOf = to[i];
      const float rgb3[3] = {float((labOf >> 16) & 255), float((labOf >> 8) & 255), float(labOf & 255)};
      toLab(rgb3, toLab3);
    }
    const int x = int(i % size_t(w)), y = int(i / size_t(w));
    int total = 0, close = 0;
    for (int ny = std::max(y - kInkReach, 0); ny <= std::min(y + kInkReach, h - 1); ny++) {
      for (int nx = std::max(x - kInkReach, 0); nx <= std::min(x + kInkReach, w - 1); nx++) {
        const size_t m = size_t(ny) * size_t(w) + size_t(nx);
        if (!fill[m]) {
          continue;
        }
        float d = 0.f, rgb[3], lab[3];
        for (int k = 0; k < 3; k++) {
          d += (float(was[m * 4 + k]) - float(was[i * 4 + k])) * (float(was[m * 4 + k]) - float(was[i * 4 + k]));
          rgb[k] = float(parts[m * 4 + k]);
        }
        if (d <= 40.f * 40.f) {
          continue;
        }
        toLab(rgb, lab);
        const float e = (lab[0] - toLab3[0]) * (lab[0] - toLab3[0]) + (lab[1] - toLab3[1]) * (lab[1] - toLab3[1]) +
                        (lab[2] - toLab3[2]) * (lab[2] - toLab3[2]);
        total++;
        close += e < kInkNear * kInkNear ||
                 (e < kInkNearHue * kInkNearHue && std::abs(lab[0] - toLab3[0]) < kInkNearL);
      }
    }
    near[i] = total > 0 && close * 4 >= total * 3;
    any |= near[i] != 0;
  }
  if (!any) {
    return keep;
  }
  // (along a line the part's shading wavers in and out of near: the same answer for two texels on, so the
  // line isn't left in dashes)
  growMask(near, w, h, 2, false);
  const std::vector<uint8_t> out = inkDistance(outside, w, h, kInkBand), in = inkDistance(fill, w, h, kInkBand + 1);
  for (size_t i = 0; i < n; i++) {
    const bool edge = out[i] <= kInkBand && out[i] < in[i];
    keep[i] = ink[i] && near[i] && !edge;
  }
  return keep;
}

// The outline of was (the texture as the game has it) in colour rgb, written onto px (the same texture
// with its parts recoloured); false: it has none. A texel between the ink and a part is their blend: as
// far from the part's colour beside it toward the ink as it was, now toward the new colour from that
// part's colour as it is now. On Auto (rgb has kInkAuto; who: each texel's region as recolour gave it, -1 none;
// regionInk: each region's shade, autoInk) each texel of the line takes the shade of the part nearest it, within
// kAutoReach: the cap's line the cap's, the overalls' the overalls'; one nearest a part in no colour of the
// Wardrobe's (skin, shoes, a part left the game's own) keeps the game's ink, and one with no part near (a texture
// that is a line alone) takes rgb's one colour.
constexpr int kAutoReach = 7;
bool inkPass(const Set& s, int index, const std::vector<uint8_t>& was, std::vector<uint8_t>& px, int w, int h,
             int64_t rgb, const std::vector<int8_t>* who = nullptr, const std::vector<int64_t>* regionInk = nullptr) {
  std::vector<uint8_t> ink;
  if (!inkMask(was, w, h, s, std::find(s.inkAll.begin(), s.inkAll.end(), index) != s.inkAll.end(), ink)) {
    return false;
  }
  const size_t n = size_t(w) * size_t(h);
  bool any = false;
  for (size_t i = 0; i < n && (!s.noInkAreas.empty() || !s.inkAreas.empty()); i++) {
    const float u = (float(i % size_t(w)) + 0.5f) / float(w), v = (float(i / size_t(w)) + 0.5f) / float(h);
    for (const Area& a : s.inkAreas) {
      if (a.tex == index && u >= a.x0 && u < a.x1 && v >= a.y0 && v < a.y1 && was[i * 4 + 3] >= 128) {
        ink[i] = 1;
      }
    }
    for (const Area& a : s.noInkAreas) {
      if (a.tex == index && u >= a.x0 && u < a.x1 && v >= a.y0 && v < a.y1) {
        ink[i] = 0;
      }
    }
  }
  // each ink texel's colour (-1: the game's ink kept there)
  std::vector<int64_t> inkRgb(n, -1);
  std::vector<int16_t> inkSlot(n, -1); // (on Auto, the part whose shade it took: the dump's stats)
  const bool perPart = (rgb & kInkAuto) != 0 && who != nullptr && regionInk != nullptr;
  std::vector<int> nearest;
  if (perPart) {
    // (the part nearest each texel of the line: grown in from the parts' texels over the line, a ring at a time, the
    // parts in a colour of the Wardrobe's first, so at the same distance theirs wins and a line between two parts
    // isn't left half the game's; -1 a part in none, -2 none within kAutoReach)
    std::vector<int> region(n, -2);
    std::vector<uint8_t> depth(n, 0);
    std::vector<uint32_t> queue;
    for (int pass = 0; pass < 2; pass++) {
      for (size_t i = 0; i < n; i++) {
        if (ink[i] || was[i * 4 + 3] < 128) {
          continue; // (a part's texel: opaque, not the line)
        }
        const int r = (*who)[i] >= 0 && (*regionInk)[size_t((*who)[i])] >= 0 ? (*who)[i] : -1;
        if ((r >= 0) == (pass == 0)) {
          region[i] = r;
          queue.push_back(uint32_t(i));
        }
      }
    }
    for (size_t q = 0; q < queue.size(); q++) {
      const uint32_t at = queue[q];
      if (depth[at] >= kAutoReach) {
        continue;
      }
      around(at, w, h, [&](size_t m) {
        if (ink[m] && region[m] == -2) {
          region[m] = region[at];
          depth[m] = uint8_t(depth[at] + 1);
          queue.push_back(uint32_t(m));
        }
      });
    }
    nearest.swap(region);
  }
  for (size_t i = 0; i < n; i++) {
    if (!ink[i]) {
      continue;
    }
    if (!perPart || nearest[i] == -2) {
      inkRgb[i] = rgb & 0xFFFFFF; // (or on Auto, no part near: a texture that is a line alone)
    } else if (nearest[i] >= 0) {
      inkRgb[i] = (*regionInk)[size_t(nearest[i])];
      inkSlot[i] = int16_t(s.regions[size_t(nearest[i])].slot);
    }
  }
  const std::vector<uint8_t> parts = px; // (the parts as recoloured, before any blend is written)
  std::vector<uint8_t> keep = inkKeep(ink, was, parts, w, h, inkRgb);
  for (size_t i = 0; i < n; i++) {
    if (ink[i] && inkRgb[i] < 0) {
      keep[i] = 1;
    }
    if (keep[i]) {
      ink[i] = 0; // (the game's ink there: neither the colour nor a part to blend from)
    }
  }
  for (size_t i = 0; i < n; i++) {
    if (ink[i]) {
      const int64_t c = inkRgb[i];
      px[i * 4 + 0] = uint8_t((c >> 16) & 255);
      px[i * 4 + 1] = uint8_t((c >> 8) & 255);
      px[i * 4 + 2] = uint8_t(c & 255);
      sInkStats++;
      if (perPart && dumping()) {
        sAutoInkStats[{inkSlot[i], c}]++;
      }
      any = true;
      continue;
    }
    if (was[i * 4 + 3] < 128 || keep[i]) {
      continue;
    }
    // the ink beside it (and the colour it takes now), and the texel beside it furthest from that ink in colour:
    // the part
    float ink3[3] = {0.f, 0.f, 0.f}, to[3] = {0.f, 0.f, 0.f};
    int inks = 0;
    around(i, w, h, [&](size_t m) {
      if (ink[m]) {
        for (int k = 0; k < 3; k++) {
          ink3[k] += float(was[m * 4 + k]);
          to[k] += float((inkRgb[m] >> (16 - 8 * k)) & 255);
        }
        inks++;
      }
    });
    if (inks == 0) {
      continue;
    }
    for (int k = 0; k < 3; k++) {
      ink3[k] /= float(inks);
      to[k] /= float(inks);
    }
    size_t best = n;
    float furthest = 40.f * 40.f;
    around(i, w, h, [&](size_t m) {
      if (ink[m] || keep[m] || was[m * 4 + 3] < 128) {
        return;
      }
      float d = 0.f;
      for (int k = 0; k < 3; k++) {
        d += (float(was[m * 4 + k]) - ink3[k]) * (float(was[m * 4 + k]) - ink3[k]);
      }
      if (d > furthest) {
        furthest = d;
        best = m;
      }
    });
    if (best == n) {
      continue;
    }
    float t = 0.f, off = 0.f;
    for (int k = 0; k < 3; k++) {
      const float ab = ink3[k] - float(was[best * 4 + k]);
      t += (float(was[i * 4 + k]) - float(was[best * 4 + k])) * ab;
    }
    t /= furthest;
    for (int k = 0; k < 3; k++) {
      const float p = float(was[best * 4 + k]);
      const float e = float(was[i * 4 + k]) - (p + t * (ink3[k] - p));
      off += e * e;
    }
    if (t < 0.15f || off > 36.f * 36.f) {
      continue; // (the part's own colour, or another's)
    }
    t = std::min(t, 1.f);
    for (int k = 0; k < 3; k++) {
      const float p = float(parts[best * 4 + k]);
      px[i * 4 + k] = uint8_t(std::lround(std::clamp(p + t * (to[k] - p), 0.f, 255.f)));
    }
    sInkStats++;
    any = true;
  }
  return any;
}

// the outline colour a set's texture index takes now, or -1
int64_t inkColour(const Set& s, int index, const int64_t* colours) {
  if (s.ink < 0 || colours[s.ink] < 0 || (s.inkLast >= 0 && index > s.inkLast) ||
      std::find(s.noInk.begin(), s.noInk.end(), index) != s.noInk.end()) {
    return -1;
  }
  return colours[s.ink];
}

// one texture recoloured by the set's regions, or false: nothing of it changes
bool recolour(const Set& s, int index, const PortTexInfo& t, const int64_t* colours, std::vector<uint8_t>& px) {
  const int probed = probeIndex(s, index);
  const int64_t outline = inkColour(s, index, colours);
  bool in = probed >= 0 || outline >= 0;
  for (const Region& r : s.regions) {
    in |= regionColour(r, colours) >= 0 && inTexture(r, index);
  }
  if (!in || !decode(t, px)) {
    return false;
  }
  std::vector<uint8_t> was;
  if (outline >= 0 && probed < 0) {
    was = px;
  }
  if (probed >= 0) {
    const float hue = float(probed) * 360.f / float(probe().tex.size());
    for (size_t i = 0; i < px.size(); i += 4) {
      const Hsl c = toHsl(px[i] / 255.f, px[i + 1] / 255.f, px[i + 2] / 255.f);
      float out[3];
      toRgb(Hsl{hue, 1.f, std::clamp(c.l, 0.25f, 0.75f)}, out);
      for (int k = 0; k < 3; k++) {
        px[i + k] = uint8_t(std::lround(out[k] * 255.f));
      }
    }
    return true;
  }
  const size_t n = s.regions.size();
  std::vector<Hsl> to(n);
  for (size_t i = 0; i < n; i++) {
    const int64_t c = regionColour(s.regions[i], colours);
    if (c >= 0) {
      to[i] = toHsl(float((c >> 16) & 255) / 255.f, float((c >> 8) & 255) / 255.f, float(c & 255) / 255.f);
    }
  }
  // Each texel goes to the region whose colour test it matches best (not the first that matches at
  // all: a cap's highlight in the cap's soft edge and the highlight's middle takes the highlight's),
  // then the parts are completed (1-3 below): what the test only half took or just missed (an edge's
  // anti-aliasing, a fold's dark shade, a highlight's paler one, the dark rim against the outline, the
  // blend of a seam between two parts) is its part's whole. Without that those texels kept the old
  // colour, or half of it, and the parts came out spotty (GitHub discussion #15). The outline, a paler
  // part of the same hue, another part's colours (skin, hair, gold) and stray texels of the colour
  // elsewhere are never taken.
  const int w = t.width, h = t.height;
  const size_t texels = size_t(w) * size_t(h);
  std::vector<int8_t> who(texels, -1);
  std::vector<float> wt(texels, 0.f);
  std::vector<Hsl> hsl(texels);
  const float iw = 1.f / float(w), ih = 1.f / float(h);
  auto uOf = [&](size_t texel) { return (float(texel % size_t(w)) + 0.5f) * iw; };
  auto vOf = [&](size_t texel) { return (float(texel / size_t(w)) + 0.5f) * ih; };
  for (size_t texel = 0; texel < texels; texel++) {
    const uint8_t* p = &px[texel * 4];
    if (p[3] == 0) {
      continue;
    }
    hsl[texel] = toHsl(p[0] / 255.f, p[1] / 255.f, p[2] / 255.f);
    for (size_t ri = 0; ri < n; ri++) {
      const Region& r = s.regions[ri];
      if (regionColour(r, colours) < 0 || !inArea(r, index, uOf(texel), vOf(texel))) {
        continue;
      }
      const float rw = regionWeight(r, hsl[texel]);
      if (rw > wt[texel]) {
        wt[texel] = rw;
        who[texel] = int8_t(ri);
      }
    }
  }
  // (a texel's 8 neighbours, each once, for fn(neighbour); fn says whether to go on from it)
  std::vector<uint32_t> queue;
  std::vector<uint8_t> seen(texels);
  auto grow = [&](auto&& take) -> void {
    for (size_t q = 0; q < queue.size(); q++) {
      const uint32_t at = queue[q];
      const int x = int(at % uint32_t(w)), y = int(at / uint32_t(w));
      for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
          const int nx = x + dx, ny = y + dy;
          if ((dx == 0 && dy == 0) || nx < 0 || ny < 0 || nx >= w || ny >= h) {
            continue;
          }
          const size_t m = size_t(ny) * size_t(w) + size_t(nx);
          if (!seen[m] && px[m * 4 + 3] != 0 && take(at, m)) {
            seen[m] = 1;
            queue.push_back(uint32_t(m));
          }
        }
      }
    }
  };
  // 1. Patches: what each part's test took, 8-connected (whole or in part). A patch with fewer than
  // kMinWhole texels taken whole is a few texels of another part near the colour (Vivian's lips by her
  // body's purple, a tan line on Bowser's belly): given back, its own colour kept. In a patch, what was
  // taken in part is the part's whole (a highlight at the edge of the part's hue, an edge's blend), but
  // for one lighter than the part's lightest (a paler part of the same hue beside it).
  constexpr int kMinWhole = 12;
  std::vector<float> full(texels); // (each texel's weight as the test gave it)
  for (size_t texel = 0; texel < texels; texel++) {
    full[texel] = wt[texel];
  }
  // (a small patch within kNear texels of a big one, of any part, is a bit of a seam's dither, as a few
  // red texels in the purple between Mario's shirt and overalls: kept)
  constexpr int kNear = 3;
  std::vector<uint8_t> big(texels, 0);
  std::vector<std::vector<uint32_t>> small;
  for (size_t start = 0; start < texels; start++) {
    if (seen[start] || who[start] < 0) {
      continue;
    }
    const int8_t ri = who[start];
    queue.clear();
    queue.push_back(uint32_t(start));
    seen[start] = 1;
    grow([&](uint32_t, size_t m) { return who[m] == ri; });
    int whole = 0;
    for (uint32_t m : queue) {
      whole += full[m] >= 1.f;
    }
    if (whole >= kMinWhole) {
      for (uint32_t m : queue) {
        big[m] = 1;
      }
    } else {
      small.push_back(queue);
    }
  }
  for (const auto& patch : small) {
    bool near = false;
    for (size_t i = 0; i < patch.size() && !near; i++) {
      const int x = int(patch[i] % uint32_t(w)), y = int(patch[i] / uint32_t(w));
      for (int dy = -kNear; dy <= kNear && !near; dy++) {
        for (int dx = -kNear; dx <= kNear && !near; dx++) {
          const int nx = x + dx, ny = y + dy;
          near = nx >= 0 && ny >= 0 && nx < w && ny < h && big[size_t(ny) * size_t(w) + size_t(nx)];
        }
      }
    }
    for (uint32_t m : patch) {
      if (!near) {
        who[m] = -1;
      } else {
        big[m] = 1;
      }
    }
  }
  for (size_t m = 0; m < texels; m++) {
    if (!big[m] || who[m] < 0) {
      continue;
    }
    const Region& r = s.regions[size_t(who[m])];
    if (outlineFor(r, hsl[m])) {
      who[m] = -1; // (the outline itself, which the test half took)
    } else if (hsl[m].l <= r.lMax) {
      wt[m] = 1.f;
    }
  }
  // 2. Then each part grows over its own shading, a ring of texels at a time from what it has, all the
  // parts at once (so where two meet, each takes its side): a texel goes to the touching part whose hue
  // is nearest it, when it is that part's shading (part of its hue family, darker or greyer, not much
  // further in colour from the texel it grows from than shading steps are) and not the outline; and its
  // edge's blends (shadeOf's 2), at most kBlendReach texels deep. kReach rings at most.
  constexpr int kReach = 12, kBlendReach = 5;
  std::vector<uint8_t> ring(texels, 0), blend(texels, 0);
  std::vector<uint32_t> frontier, next;
  for (size_t texel = 0; texel < texels; texel++) {
    if (who[texel] >= 0) {
      frontier.push_back(uint32_t(texel));
    }
  }
  std::vector<uint8_t> asked(texels, 0);
  // a blend is between the part's texel q and another texel beside it in colour: the part's colour mixed
  // with the outline's or the next part's (a texel as the other side's colour isn't: the next part itself)
  // (a texel as the one beside it already taken: the same band of a blend, a texel further along)
  auto same = [&](size_t m, size_t q) {
    int step = 0;
    for (int k = 0; k < 3; k++) {
      step = std::max(step, std::abs(int(px[m * 4 + k]) - int(px[q * 4 + k])));
    }
    return step <= 16;
  };
  auto between = [&](size_t m, size_t q) {
    const int mx = int(m % size_t(w)), my = int(m / size_t(w));
    const uint8_t* a = &px[q * 4];
    const uint8_t* c = &px[m * 4];
    for (int ey = -1; ey <= 1; ey++) {
      for (int ex = -1; ex <= 1; ex++) {
        const int nx = mx + ex, ny = my + ey;
        if ((ex == 0 && ey == 0) || nx < 0 || ny < 0 || nx >= w || ny >= h) {
          continue;
        }
        const size_t o = size_t(ny) * size_t(w) + size_t(nx);
        const uint8_t* b = &px[o * 4];
        if (o == q || b[3] == 0) {
          continue;
        }
        float ab2 = 0.f, t = 0.f;
        for (int k = 0; k < 3; k++) {
          ab2 += float(b[k] - a[k]) * float(b[k] - a[k]);
          t += float(c[k] - a[k]) * float(b[k] - a[k]);
        }
        if (ab2 < 40.f * 40.f) {
          continue; // (the other side as the part's colour: no blend of two)
        }
        t /= ab2;
        float off = 0.f;
        for (int k = 0; k < 3; k++) {
          const float e = float(c[k]) - (float(a[k]) + t * float(b[k] - a[k]));
          off += e * e;
        }
        if (t >= 0.12f && t <= 0.88f && off <= 36.f * 36.f) {
          return true;
        }
      }
    }
    return false;
  };
  for (int d = 1; d <= kReach && !frontier.empty(); d++) {
    next.clear();
    for (uint32_t f : frontier) {
      const int fx = int(f % uint32_t(w)), fy = int(f / uint32_t(w));
      for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
          const int nx = fx + dx, ny = fy + dy;
          if ((dx == 0 && dy == 0) || nx < 0 || ny < 0 || nx >= w || ny >= h) {
            continue;
          }
          const size_t m = size_t(ny) * size_t(w) + size_t(nx);
          if (who[m] >= 0 || px[m * 4 + 3] == 0 || asked[m] == d) {
            continue;
          }
          asked[m] = uint8_t(d);
          // (the parts touching it from the last ring or before)
          int best = -1, bestBlend = 0;
          float bestHue = 1e9f;
          for (int ey = -1; ey <= 1; ey++) {
            for (int ex = -1; ex <= 1; ex++) {
              const int qx = nx + ex, qy = ny + ey;
              if ((ex == 0 && ey == 0) || qx < 0 || qy < 0 || qx >= w || qy >= h) {
                continue;
              }
              const size_t q = size_t(qy) * size_t(w) + size_t(qx);
              if (who[q] < 0 || ring[q] >= d) {
                continue;
              }
              const Region& r = s.regions[size_t(who[q])];
              const int kind = inArea(r, index, uOf(m), vOf(m)) ? shadeOf(r, hsl[m], px.data() + m * 4,
                                                                          px.data() + q * 4)
                                                                : 0;
              // (along a band of blend, as the one taken; never far from the part's hue, so a blend at a
              // button's rim doesn't lead over the button)
              const bool along = kind == 2 && same(m, q) &&
                                 (r.grey || std::fabs(hueDelta(hsl[m].h, r.hue)) <= r.half + r.soft + 15.f);
              const int deep = kind == 2 ? blend[q] + 1 : 0;
              if (kind == 0 || deep > kBlendReach || (kind == 2 && !along && !between(m, q))) {
                continue;
              }
              const float dh = r.grey ? 0.f : std::fabs(hueDelta(hsl[m].h, r.hue));
              if (dh < bestHue) {
                bestHue = dh;
                best = who[q];
                bestBlend = deep;
              }
            }
          }
          if (best >= 0) {
            next.push_back(uint32_t(m));
          }
          ring[m] = uint8_t(d);
          who[m] = int8_t(best); // (-1 stays -1; ring keeps it from being asked twice this ring)
          if (best >= 0) {
            wt[m] = 1.f;
            blend[m] = uint8_t(bestBlend);
          } else {
            ring[m] = 0;
          }
        }
      }
    }
    frontier.swap(next);
  }
  // 3. A texel still left out but mostly surrounded by one part (five of its eight neighbours or more: a
  // speck in a seam's blend, a lone texel of an odd colour in the middle) is that part's, when it is
  // of its hue family and not the outline; twice, for specks two texels wide.
  for (int pass = 0; pass < 2; pass++) {
    std::vector<std::pair<uint32_t, int8_t>> fills;
    for (size_t m = 0; m < texels; m++) {
      if (who[m] >= 0 || px[m * 4 + 3] == 0) {
        continue;
      }
      const int mx = int(m % size_t(w)), my = int(m / size_t(w));
      int count[16] = {}, around = 0, most = -1;
      for (int ey = -1; ey <= 1; ey++) {
        for (int ex = -1; ex <= 1; ex++) {
          const int nx = mx + ex, ny = my + ey;
          if ((ex == 0 && ey == 0) || nx < 0 || ny < 0 || nx >= w || ny >= h) {
            continue;
          }
          const int8_t o = who[size_t(ny) * size_t(w) + size_t(nx)];
          if (o >= 0 && o < 16) {
            around++;
            count[o]++;
          }
        }
      }
      for (int k = 0; k < 16; k++) {
        if (count[k] > 0 && (most < 0 || count[k] > count[most])) {
          most = k;
        }
      }
      if (around < 5 || most < 0) {
        continue;
      }
      const Region& r = s.regions[size_t(most)];
      // (its colour as shadeOf takes a part's shading or blend, but for the step: it is surrounded)
      if (!inArea(r, index, uOf(m), vOf(m)) || shadeOf(r, hsl[m], px.data() + m * 4, px.data() + m * 4) == 0) {
        continue;
      }
      fills.emplace_back(uint32_t(m), int8_t(most));
    }
    for (const auto& f : fills) {
      who[f.first] = f.second;
      wt[f.first] = 1.f;
    }
  }
  if (dumping()) {
    // (the check: a texel left out that touches a part and is of its colour, as the test would see it:
    // a spot. ~0 but for the outline's own blends)
    for (size_t texel = 0; texel < texels; texel++) {
      if (who[texel] >= 0 || px[texel * 4 + 3] == 0 || hsl[texel].l < 0.2f) {
        continue;
      }
      const int x = int(texel % size_t(w)), y = int(texel / size_t(w));
      bool spot = false;
      for (int dy = -1; dy <= 1 && !spot; dy++) {
        for (int dx = -1; dx <= 1 && !spot; dx++) {
          const int nx = x + dx, ny = y + dy;
          if (nx < 0 || ny < 0 || nx >= w || ny >= h || who[size_t(ny) * size_t(w) + size_t(nx)] < 0) {
            continue;
          }
          const Region& r = s.regions[size_t(who[size_t(ny) * size_t(w) + size_t(nx)])];
          spot = !r.grey && std::fabs(hueDelta(hsl[texel].h, r.hue)) <= r.half && hsl[texel].s >= r.satMin &&
                 hsl[texel].l <= r.lMax && !outlineFor(r, hsl[texel]) && inArea(r, index, uOf(texel), vOf(texel));
        }
      }
      sDumpStats[2] += spot;
    }
  }
  bool any = false;
  for (size_t texel = 0; texel < texels; texel++) {
    if (who[texel] < 0 || wt[texel] <= 0.f) {
      continue;
    }
    uint8_t* p = &px[texel * 4];
    const float rgb[3] = {p[0] / 255.f, p[1] / 255.f, p[2] / 255.f};
    float out[3];
    toRgb(shift(s.regions[size_t(who[texel])], hsl[texel], to[size_t(who[texel])]), out);
    for (int k = 0; k < 3; k++) {
      p[k] = uint8_t(std::lround(std::clamp(rgb[k] + (out[k] - rgb[k]) * wt[texel], 0.f, 1.f) * 255.f));
    }
    if (dumping()) {
      sDumpStats[wt[texel] >= 1.f ? 0 : 1]++;
    }
    any = true;
  }
  if (outline >= 0) {
    std::vector<int64_t> regionInk(n, -1); // (on Auto: each region's shade, the line beside it)
    if (outline & kInkAuto) {
      for (size_t i = 0; i < n; i++) {
        regionInk[i] = autoInk(s.ink, s.regions[i].slot, regionColour(s.regions[i], colours));
      }
    }
    for (size_t texel = 0; texel < texels; texel++) {
      if (who[texel] >= 0 && wt[texel] <= 0.f) {
        who[texel] = -1; // (taken by no part in the end)
      }
    }
    any |= inkPass(s, index, was, px, w, h, outline, &who, &regionInk);
  }
  return any;
}

constexpr int kMaxTextures = 1024;
PortTexInfo sInfo[kMaxTextures];

// --- the partners' textures, wherever they are loaded

constexpr uint64_t kFnvOffset = 0xCBF29CE484222325ull, kFnvPrime = 0x100000001B3ull; // FNV-1a 64

uint64_t fnv(const void* data, size_t n, uint64_t h = kFnvOffset) {
  const uint8_t* p = static_cast<const uint8_t*>(data);
  for (size_t i = 0; i < n; i++) {
    h = (h ^ p[i]) * kFnvPrime;
  }
  return h;
}

// the bytes a GX texture's level 0 takes (gen_cosmetic_textures.py's texel_bytes)
size_t texelBytes(const PortTexInfo& t) {
  int bw, bh, bb = 32;
  switch (t.format) {
  case GX_TF_I4: case GX_TF_C4: case GX_TF_CMPR: bw = 8; bh = 8; break;
  case GX_TF_I8: case GX_TF_IA4: case GX_TF_C8: bw = 8; bh = 4; break;
  case GX_TF_IA8: case GX_TF_RGB565: case GX_TF_RGB5A3: case GX_TF_C14X2: bw = 4; bh = 4; break;
  case GX_TF_RGBA8: bw = 4; bh = 4; bb = 64; break;
  default: return 0;
  }
  return size_t((t.width + bw - 1) / bw) * size_t((t.height + bh - 1) / bh) * size_t(bb);
}

// a texture's content: its size and format, texels and palette (as the
// generator hashes the disc's)
uint64_t textureHash(const PortTexInfo& t) {
  const uint8_t head[3] = {uint8_t(t.width), uint8_t(t.height), uint8_t(t.format)};
  uint64_t h = fnv(head, 3);
  h = fnv(t.data, texelBytes(t), h);
  if (t.tlut != nullptr && (t.format == GX_TF_C4 || t.format == GX_TF_C8 || t.format == GX_TF_C14X2)) {
    h = fnv(t.tlut, size_t(t.tlutCount) * 2, h);
  }
  return h;
}

// what each texture seen is, by its address; checked against its first
// bytes, as another texture can be loaded where one was
struct Seen {
  int width, height, format;
  const void* tlut;
  uint64_t quick;
  int owner, index; // owner -1: none of theirs
};
std::unordered_map<const void*, Seen> sSeen;

struct Found {
  PortTexInfo info;
  int index;
};
std::vector<Found> sFound[kOwners];

void identify(const PortTexInfo& t) {
  const size_t bytes = texelBytes(t);
  if (t.data == nullptr || bytes == 0) {
    return;
  }
  const uint64_t quick = fnv(t.data, std::min<size_t>(bytes, 64));
  auto it = sSeen.find(t.data);
  if (it == sSeen.end() || it->second.width != t.width || it->second.height != t.height ||
      it->second.format != t.format || it->second.tlut != t.tlut || it->second.quick != quick) {
    if (sSeen.size() > 16384) {
      sSeen.clear();
    }
    Seen seen{t.width, t.height, t.format, t.tlut, quick, -1, -1};
    const uint64_t h = textureHash(t);
    const Known* k = std::lower_bound(std::begin(kKnown), std::end(kKnown), h,
                                      [](const Known& a, uint64_t v) { return a.hash < v; });
    if (k != std::end(kKnown) && k->hash == h) {
      seen.owner = k->owner;
      seen.index = k->index;
    }
    it = sSeen.insert_or_assign(t.data, seen).first;
  }
  if (it->second.owner >= 0) {
    sFound[it->second.owner].push_back(Found{t, it->second.index});
  }
}

// every loaded texture file's textures, the partners' among them found
void scanOwners() {
  for (auto& f : sFound) {
    f.clear();
  }
  for (int slot = 0;; slot++) {
    const int n = portAnimTexturesAt(slot, sInfo, kMaxTextures);
    if (n < 0) {
      break;
    }
    for (int i = 0; i < n; i++) {
      identify(sInfo[i]);
    }
  }
}

// a set's colours, as its key's start: each region's ("-1," the game's own)
std::string coloursKey(const Set& s, const int64_t* colours, bool* any = nullptr) {
  std::string key;
  for (const Region& r : s.regions) {
    const int64_t c = regionColour(r, colours);
    if (any != nullptr) {
      *any |= c >= 0;
    }
    key += std::to_string(c) + ",";
  }
  if (s.ink >= 0) { // (the outline's colour)
    if (any != nullptr) {
      *any |= colours[s.ink] >= 0;
    }
    key += "o" + std::to_string(colours[s.ink]) + ",";
  }
  return key;
}

// a set's textures as loaded now, each with its place (in the partner's own file, for theirs)
void gather(const Set& s, std::vector<Found>& list) {
  list.clear();
  if (s.owner >= 0) {
    list = sFound[s.owner];
    return;
  }
  int n = s.face >= 0       ? portPlayAsFaceTextures(s.face, sInfo, kMaxTextures)
          : s.file != nullptr ? portAnimTextures(s.file, sInfo, kMaxTextures)
                              : portHudIconTextures(s.hudPart, sInfo, kMaxTextures);
  if (n == 0 && s.file != nullptr) {
    n = portAnimTextures((std::string("/") + s.file).c_str(), sInfo, kMaxTextures); // (ours, made as /a/...)
  }
  for (int i = 0; i < n; i++) {
    list.push_back(Found{sInfo[i], i});
  }
}

// the addresses are part of a set's key: the file loaded again, or moved
std::string addressKey(const std::vector<Found>& list) {
  uint64_t h = kFnvOffset;
  for (const Found& f : list) {
    h = (h ^ uint64_t(reinterpret_cast<uintptr_t>(f.info.data))) * kFnvPrime;
  }
  return std::to_string(list.size()) + "@" + std::to_string(h);
}

int worldPick(); // (below: the hero of the world on screen, the host's while playing together)

// the colours a set's textures wear with colours: each of its regions' slots (a region with no colour of its own
// takes its fallback's: Ms. Mowz's cape the mask's) and its outline's; -1 the rest (the remake's models,
// portCosmeticsTexColours)
std::vector<int64_t> wearingOf(const Set& s, const int64_t* colours) {
  std::vector<int64_t> w(kSlots, -1);
  for (const Region& r : s.regions) {
    const int64_t c = regionColour(r, colours);
    if (c >= 0) {
      w[size_t(r.slot)] = c;
    }
  }
  if (s.ink >= 0 && colours[s.ink] >= 0) {
    w[size_t(s.ink)] = colours[s.ink];
  }
  return w;
}

void updateSet(Set& s, const int64_t* colours) {
  bool wanted = probe().owner >= 0 && probe().owner == s.owner;
  std::string key = coloursKey(s, colours, &wanted);
  static std::vector<Found> sList;
  sList.clear();
  if (s.pick >= 0 && worldPick() != s.pick) {
    wanted = false; // (the disc's model of someone not picked: an NPC's)
  }
  if (wanted) {
    gather(s, sList);
  }
  if (sList.empty()) {
    if (!s.key.empty()) {
      clearSet(s);
    }
    return;
  }
  key += addressKey(sList);
  if (key == s.key) {
    return;
  }
  clearSet(s);
  s.applied.reserve(sList.size()); // the pixels stay where Aurora was told they are
  for (const Found& f : sList) {
    Set::Tex tex;
    sDumpStats[0] = sDumpStats[1] = sDumpStats[2] = 0;
    sInkStats = 0;
    sAutoInkStats.clear();
    if (!recolour(s, f.index, f.info, colours, tex.pixels)) {
      continue;
    }
    if (const char* dir = dumping()) {
      std::vector<uint8_t> was;
      const std::string base = std::string(dir) + "/" + setName(s) + "_" + std::to_string(f.index);
      if (decode(f.info, was)) {
        dumpPng(base + "_was.png", was, f.info.width, f.info.height);
      }
      dumpPng(base + "_now.png", tex.pixels, f.info.width, f.info.height);
      std::printf("[cosmetics] dump %s #%d: %d texels whole, %d in part, %d spots, %d outline\n", setName(s).c_str(),
                  f.index, sDumpStats[0], sDumpStats[1], sDumpStats[2], sInkStats);
      for (const auto& [part, count] : sAutoInkStats) { // (the line on Auto: each part's shade, part -1 none)
        std::printf("[cosmetics] dump %s #%d: auto ink part %d %06X %d texels\n", setName(s).c_str(), f.index,
                    part.first, unsigned(part.second), count);
      }
      for (const Area& b : s.noInkAreas) {
        if (b.tex == f.index) { // (the boxes kept out of the outline, for tools/port/outline_check.py)
          std::printf("[cosmetics] dump %s #%d: no outline in %.3f %.3f %.3f %.3f\n", setName(s).c_str(), f.index,
                      double(b.x0), double(b.y0), double(b.x1), double(b.y1));
        }
      }
      std::fflush(stdout);
    }
    tex.width = f.info.width;
    tex.height = f.info.height;
    {
      // with HD textures prepared, the recolour goes onto the HD texture (else this, by the texels' address, would
      // hide it: a pointer replacement wins over a texture pack's)
      std::vector<uint8_t> was, hd;
      int hdW = 0, hdH = 0;
      if (decode(f.info, was) && portHdRecolour(f.info.data, f.info.width, f.info.height, f.info.format,
                                                texelBytes(f.info), was, tex.pixels, hd, hdW, hdH)) {
        tex.pixels.swap(hd);
        tex.width = hdW;
        tex.height = hdH;
      }
    }
    tex.data = f.info.data;
    sRecoloured[f.info.data]++;
    sRecolouredBy[f.info.data] = &s;
    s.applied.push_back(std::move(tex));
    Set::Tex& a = s.applied.back();
    a.reg = aurora::texture::register_replacement(
        aurora::texture::TexturePointerKey{f.info.data},
        aurora::texture::RawTextureReplacement{
            .bytes = a.pixels,
            .width = static_cast<uint32_t>(a.width),
            .height = static_cast<uint32_t>(a.height),
            .mipCount = 1,
            .gxFormat = GX_TF_RGBA8_PC,
            .label = "Cosmetics",
        },
        aurora::texture::ReplacementOptions{.priority = -1});
  }
  s.key = key;
  s.wearing = wearingOf(s, colours);
}

// ------------------------------------------- other players' colours (0.6.0)
//
// A look: a player's colour for every slot that isn't the game's own, heard
// from their game (port/include/port/cosmetics.h; online play's M_LOOK). Two
// ways it reaches the picture (docs/ONLINE_COLOURS.md):
// - playing together (co-op, or watching one): every character on screen is a
//   different one, so each slot takes the colour of the player who plays its
//   character (ownedColours), recoloured by address as this player's own are;
// - a ghost of another player beside this player's own character (each in
//   their own game): its draw wears copies of the textures recoloured for
//   that player (the variants, below).

constexpr int kPlayers = 4;
constexpr Uint64 kLookEveryMs = 500; // a player's new look is taken at most this often (the newest wins)

bool hudSlot(int s) { return s == kHudHp || s == kHudFp || s == kHudSp || s == kHudMenu; }

struct Look {
  bool known = false;
  int64_t colours[kSlots];
  bool waiting = false; // one heard, not taken yet
  int64_t next[kSlots];
  Uint64 takenAt = 0;
  int heard = 0; // how many different looks of this player's came (a test's wait: wait_peer look=P,N)
};
Look sLooks[kPlayers + 1];
int* sOthers; // cosmetic_others: other players' colours shown

// the colour player wears in slot s on this screen (-1 the game's own: the setting off, nothing heard)
int64_t othersColour(int player, int s) {
  if (sOthers == nullptr || *sOthers == 0 || player < 1 || player > kPlayers || !sLooks[player].known) {
    return -1;
  }
  return sLooks[player].colours[s];
}

void takeLooks() {
  const Uint64 now = SDL_GetTicks();
  for (Look& l : sLooks) {
    if (l.waiting && (!l.known || now - l.takenAt >= kLookEveryMs)) {
      std::memcpy(l.colours, l.next, sizeof(l.colours));
      l.known = true;
      l.waiting = false;
      l.takenAt = now;
    }
  }
}

// this screen shows one world with a player for each character (the host's, a co-op guest's, a watcher's)
// The host: a guest who holds a seat counts while linked (portStateSyncCoopSeatTaken), not only while heard from in
// the last 2 s (portStateSyncCoopHost's present()): both games load a shared battle at once and the guest says
// nothing for longer than that, so the host's world stopped being shared and the guest's Goombella took the host's
// own pink in the battle (r62_tint1b remaketint_online_battle: "player 2 is here" again only at f1241, after the
// battle's first draw at f1238). docs/ONLINE_COLOURS.md: a character wears its player's colours in battles too.
bool sharedWorld() {
  return portStateSyncLinked() && (portStateSyncCoopHost() || portStateSyncCoopSeatTaken(0) ||
                                   portStateSyncCoopGuest() || portStateSyncWatcher());
}

// the hero of the world on screen: this game's Play as pick, the host's while this game follows its world
int worldPick() {
  if (portStateSyncLinked() && (portStateSyncCoopGuest() || portStateSyncWatcher())) {
    const int p = portStateSyncHostPick();
    if (p >= 0) {
      return p;
    }
  }
  return portPlayAs();
}

// the party member a partner's slot dresses (PARTY_MEMBER_*: 1 Goombella, 2 Koops, 3 Bobbery, 4 Yoshi,
// 5 Flurrie, 6 Vivian, 7 Ms. Mowz), its outline included, 0 for a slot that isn't a partner's
int slotMember(int s) {
  switch (s) {
  case kPartner: case kGoombellaHelmet: case kGoombellaOutline: return 1;
  case kKoopsShell: case kKoopsHoodie: case kKoopsOutline: return 2;
  case kBobberyBody: case kBobberyFuse: case kBobberyOutline: return 3;
  case kYoshiOutline: return 4;
  case kFlurrieHair: case kFlurrieDress: case kFlurrieOutline: case kFlurrieJewelry: return 5;
  case kVivian: case kVivianHat: case kVivianHair: case kVivianOutline: return 6;
  case kMowzMask: case kMowzCape: case kMowzOutline: return 7;
  default: return 0;
  }
}

// the player (1-4) whose look slot s shows in a shared world: the one who plays its character
int slotOwner(int s) {
  int first = portStateSyncSeatPlayer(1);
  first = first >= 1 && first <= kPlayers ? first : 1;
  auto seated = [first](int seat) {
    const int p = portStateSyncSeatPlayer(seat);
    return p >= 1 && p <= kPlayers ? p : first;
  };
  const int hero = worldPick();
  const int pick = slotPick(s);
  if (pick >= 0) {
    // the hero's, or (Brothers mode) the other brother's, player 2's
    const int brother = hero == PORT_PLAY_AS_LUIGI ? PORT_PLAY_AS_MARIO : PORT_PLAY_AS_LUIGI;
    return pick != hero && pick == brother && portBrothersOn() ? seated(2) : first;
  }
  const int member = slotMember(s);
  if (member == 0) {
    return first;
  }
  for (int seat = 2; seat <= 4; seat++) {
    const int c = portStateSyncCoopGuest() || portStateSyncWatcher() ? portStateSyncWorldSeatCharacter(seat)
                                                                      : portCoopCharacterOf(seat - 1);
    if (c == member) {
      return seated(seat);
    }
  }
  return first;
}

// this frame's colours: this player's own, and in a shared world each character's player's
void ownedColours(int64_t* colours) {
  for (int i = 0; i < kSlots; i++) {
    colours[i] = slotColour(i);
  }
  if (!sharedWorld()) {
    return;
  }
  const int me = portStateSyncMe();
  for (int i = 0; i < kSlots; i++) {
    if (hudSlot(i)) {
      continue;
    }
    const int owner = slotOwner(i);
    if (owner != me) {
      colours[i] = othersColour(owner, i);
    }
  }
}

// --- the variants: a set's textures copied and recoloured for another player

constexpr uint64_t kVariantIdleFrames = 120; // unused this long: freed
constexpr size_t kVariantBudget = 48u << 20; // all the variants' bytes at most
struct Variant {
  int set;
  std::string key; // the colours and the addresses
  struct Tex {
    std::vector<uint8_t> raw;    // the game's texels, copied: the address the copy is drawn by
    std::vector<uint8_t> pixels; // recoloured (empty: the game's own picture)
    aurora::texture::ReplacementRegistration reg;
  };
  std::vector<std::unique_ptr<Tex>> tex;
  std::unordered_map<const void*, const void*> alias; // the game's texels -> the copy's
  uint64_t used = 0;
  size_t bytes = 0;
};
std::vector<std::unique_ptr<Variant>> sVariants;
size_t sVariantBytes;
uint64_t sFrame = 1, sScanned;
// what a wearer may draw from: a set whose colours for them aren't this screen's, its textures as loaded now,
// and its variant once one of them is drawn (made then: a file loaded but never drawn costs nothing)
struct Worn {
  int set;
  std::string key;
  std::vector<Found> list;
  Variant* made = nullptr;
};
struct Wearer {
  uint64_t checked = 0;
  int player = 0;
  int64_t colours[kSlots];
  std::vector<Worn> worn;
};
Wearer sWearers[kPlayers + 1];
Wearer* sWearing;

void freeVariant(Variant& v) {
  for (auto& t : v.tex) {
    if (t->reg.id != 0) {
      aurora::texture::unregister_replacement(t->reg);
    }
  }
  sVariantBytes -= std::min(sVariantBytes, v.bytes);
}

std::unique_ptr<Variant> makeVariant(int set, const std::string& key, const std::vector<Found>& list,
                                     const int64_t* colours) {
  const Set& s = sSets[set];
  auto v = std::make_unique<Variant>();
  v->set = set;
  v->key = key;
  for (const Found& f : list) {
    const size_t bytes = texelBytes(f.info);
    if (f.info.data == nullptr || bytes == 0 || f.info.mipmap) {
      continue; // (drawn from the game's own texels: more levels than the copy would hold)
    }
    auto t = std::make_unique<Variant::Tex>();
    const uint8_t* src = static_cast<const uint8_t*>(f.info.data);
    t->raw.assign(src, src + bytes);
    int w = f.info.width, h = f.info.height;
    if (recolour(s, f.index, f.info, colours, t->pixels)) {
      std::vector<uint8_t> was, hd;
      int hdW = 0, hdH = 0;
      if (decode(f.info, was) && portHdRecolour(f.info.data, f.info.width, f.info.height, f.info.format, bytes, was,
                                                t->pixels, hd, hdW, hdH)) {
        t->pixels.swap(hd);
        w = hdW;
        h = hdH;
      }
      t->reg = aurora::texture::register_replacement(
          aurora::texture::TexturePointerKey{t->raw.data()},
          aurora::texture::RawTextureReplacement{
              .bytes = t->pixels,
              .width = static_cast<uint32_t>(w),
              .height = static_cast<uint32_t>(h),
              .mipCount = 1,
              .gxFormat = GX_TF_RGBA8_PC,
              .label = "Cosmetics (another player's)",
          },
          aurora::texture::ReplacementOptions{.priority = -1});
    } else {
      t->pixels.clear();
    }
    v->bytes += t->raw.size() + t->pixels.size();
    v->alias[f.info.data] = t->raw.data();
    v->tex.push_back(std::move(t));
  }
  sVariantBytes += v->bytes;
  return v;
}

// what player wears now (pick: their Play as pick): a variant for each set whose colours for them aren't the
// ones this screen has on it; none when memory is short (they're drawn from the textures already loaded)
void refreshWearer(int player, int pick) {
  Wearer& w = sWearers[player];
  w.checked = sFrame;
  w.worn.clear();
  static bool sShort;
  if (portMemGuardLow()) {
    if (!sShort) {
      sShort = true;
      std::printf("[cosmetics] others: memory is short, other players' colours not made (the guard)\n");
      std::fflush(stdout);
    }
    return;
  }
  int64_t none[kSlots];
  int64_t* colours = w.colours;
  w.player = player;
  for (int i = 0; i < kSlots; i++) {
    colours[i] = hudSlot(i) ? -1 : othersColour(player, i);
    none[i] = -1;
  }
  static std::vector<Found> sList;
  for (size_t i = 0; i < sSets.size(); i++) {
    const Set& s = sSets[i];
    if ((s.file == nullptr && s.owner < 0) || (s.pick >= 0 && s.pick != pick)) {
      continue; // (the status bar's and menus' pictures are this player's; a pick's own model only on its player)
    }
    const std::string theirs = coloursKey(s, colours);
    // (what this screen has on the set: its key's start, or nothing applied, the game's own)
    if ((s.key.empty() ? coloursKey(s, none) : s.key.substr(0, theirs.size())) == theirs) {
      continue;
    }
    if (s.owner >= 0 && sScanned != sFrame) {
      scanOwners();
      sScanned = sFrame;
    }
    gather(s, sList);
    if (sList.empty()) {
      continue;
    }
    Worn worn{int(i), theirs + addressKey(sList), sList};
    for (auto& v : sVariants) {
      if (v->set == worn.set && v->key == worn.key) {
        worn.made = v.get();
        break;
      }
    }
    w.worn.push_back(std::move(worn));
  }
}

// a wearer's set's variant, made at the first texture of it drawn (nullptr: memory is short)
Variant* wornVariant(Wearer& w, Worn& worn) {
  if (worn.made != nullptr) {
    return worn.made;
  }
  if (sVariantBytes >= kVariantBudget) {
    static bool sFull;
    if (!sFull) {
      sFull = true;
      std::printf("[cosmetics] others: memory is short, other players' colours not made (%zu MB of copies)\n",
                  sVariantBytes >> 20);
      std::fflush(stdout);
    }
    return nullptr;
  }
  sVariants.push_back(makeVariant(worn.set, worn.key, worn.list, w.colours));
  worn.made = sVariants.back().get();
  std::printf("[cosmetics] others: player %d's %s: %zu textures in their colours (%zu KB)\n", w.player,
              setName(sSets[worn.set]).c_str(), worn.made->tex.size(), worn.made->bytes >> 10);
  std::fflush(stdout);
  return worn.made;
}

// each frame: the variants nobody wore lately let go (a player gone, another room, another colour)
void sweepVariants() {
  bool any = false;
  for (auto& v : sVariants) {
    any |= sFrame - v->used > kVariantIdleFrames;
  }
  if (!any) {
    return;
  }
  for (Wearer& w : sWearers) {
    w.checked = 0;
    w.worn.clear();
  }
  sWearing = nullptr;
  for (size_t i = 0; i < sVariants.size();) {
    if (sFrame - sVariants[i]->used > kVariantIdleFrames) {
      std::printf("[cosmetics] others: %s's copies (%zu KB) let go\n", setName(sSets[sVariants[i]->set]).c_str(),
                  sVariants[i]->bytes >> 10);
      std::fflush(stdout);
      freeVariant(*sVariants[i]);
      sVariants.erase(sVariants.begin() + long(i));
    } else {
      i++;
    }
  }
}

// each frame: the textures can move or load again at any room change; a
// colour being picked is recoloured a few times a second
void tick(int) {
  if (sSets.empty()) {
    sSets = makeSets();
  }
  sFrame++;
  takeLooks();
  sweepVariants();
  int64_t colours[kSlots];
  ownedColours(colours);
  static int64_t sLastColours[kSlots];
  static Uint64 sLastRecolour;
  const Uint64 now = SDL_GetTicks();
  if (std::memcmp(colours, sLastColours, sizeof(colours)) != 0) {
    if (now - sLastRecolour < 120) {
      std::memcpy(colours, sLastColours, sizeof(colours)); // (the next one soon)
    } else {
      std::memcpy(sLastColours, colours, sizeof(colours));
      sLastRecolour = now;
    }
  }
  // the partners' textures looked for only while one of theirs is coloured
  bool owners = probe().owner >= 0;
  for (const Set& s : sSets) {
    for (const Region& r : s.regions) {
      owners |= s.owner >= 0 && regionColour(r, colours) >= 0;
    }
    owners |= s.owner >= 0 && s.ink >= 0 && colours[s.ink] >= 0;
  }
  if (owners) {
    scanOwners();
    sScanned = sFrame;
  } else {
    for (auto& f : sFound) {
      f.clear();
    }
    sScanned = 0;
  }
  for (Set& s : sSets) {
    updateSet(s, colours);
  }
}

// ---------------------------------------------------------------- the page

void setAll(const int* choices) {
  for (int i = 0; i < kSlots; i++) {
    if (sSlots[i].choice != nullptr) {
      *sSlots[i].choice = choices[i] >= 0 && choices[i] < choicesOf(i) ? choices[i] : 0;
    }
  }
  portSettingsSave();
}

int paletteIndex(const char* name) {
  for (int i = 0; i < kColours; i++) {
    if (std::strcmp(kPalette[i].name, name) == 0) {
      return i;
    }
  }
  return 0;
}

// the looks of the brothers and the others, in one press (the partner and the
// banners as they are); the first, the game's own (the Start menu's Wardrobe)
struct Preset {
  const char* label;
  const char* cap;
  const char* overalls;
  // a colour of its own for the overalls, none of the palette's (0: none): worn as the slot's Custom one
  // (a new palette colour would move Custom's saved number)
  uint32_t overallsRgb = 0;
};
constexpr Preset kPresets[] = {{"Original", "Original", "Original"},
                               {"Luigi", "Luigi green", "Navy"},
                               {"Wario", "Wario yellow", "Waluigi purple"},
                               {"Waluigi", "Waluigi purple", "Black"},
                               {"Fire Mario", "White", "Red"},
                               // the Gold Medal's (postgame_extra.h): listed once the file has it
                               {"Gold Mario", "Gold", "Gold"}};
constexpr int kPresetCount = int(sizeof(kPresets) / sizeof(kPresets[0]));

void section(int) {
  settle();
  // the Play as pick's looks, as the Wardrobe's (Luigi's own colours while he is picked: Mario's then would
  // change nothing seen); the gold look with the Gold Medal (portCosmeticsLookCount)
  for (int i = 1; i < portCosmeticsLookCount(); i++) {
    if (i > 1) {
      ImGui::SameLine();
    }
    if (ImGui::Button(portTrLabel(portCosmeticsLookName(i)))) {
      portCosmeticsSetLook(i);
    }
  }
  if (portCosmeticsLookCount() == 0) {
    ImGui::TextDisabled("%s", portTr("Looks are for Mario and Luigi: change the parts below."));
  }
  if (ImGui::Button(portTrLabel("Random"))) {
    static std::mt19937 sRng{std::random_device{}()};
    std::uniform_int_distribution<int> pick(1, kCustom - 1);
    int c[kSlots];
    for (int i = 0; i < kSlots; i++) {
      c[i] = outlineSlot(i) ? kAuto : pick(sRng); // (the lines follow the random parts)
    }
    setAll(c);
  }
  portui::sameLineOrButton(portTrLabel("Reset all"));
  if (ImGui::Button(portTrLabel("Reset all"))) {
    int c[kSlots] = {};
    for (int i = 0; i < kSlots; i++) {
      c[i] = outlineSlot(i) ? kAuto : 0; // (the outlines' default)
    }
    *sTheme = 0;
    setAll(c);
  }
  // each part's own colour (Custom): picking one chooses it
  for (int i = 0; i < kSlots; i++) {
    ImGui::PushID(i);
    const uint32_t v = uint32_t(*sSlots[i].rgb);
    float col[3] = {float((v >> 16) & 255) / 255.f, float((v >> 8) & 255) / 255.f, float(v & 255) / 255.f};
    if (ImGui::ColorEdit3("##rgb", col, ImGuiColorEditFlags_NoInputs)) {
      *sSlots[i].rgb = int(std::lround(col[0] * 255.f)) << 16 | int(std::lround(col[1] * 255.f)) << 8 |
                       int(std::lround(col[2] * 255.f));
      *sSlots[i].choice = kCustom;
    }
    if (ImGui::IsItemDeactivatedAfterEdit()) {
      portSettingsSave();
    }
    ImGui::SameLine();
    ImGui::TextUnformatted(portTr(sSlots[i].label));
    ImGui::PopID();
  }
}

// --- The Start menu's "Looks and colour picker": one row; {A} opens the Wardrobe's page over the Settings page
// (port/include/port/menu3.h: the same page the Mario and Party tabs open, {B} comes back). The full settings page
// keeps its own section above.

int looksRows(PortPauseRow* out, int max) {
  if (max < 1) {
    return 0;
  }
  out[0] = portPauseRow("Looks and colour picker",
                        "Mario's, the partners' and the status bar's colours, shown on them as you pick. {A}: open "
                        "the Wardrobe.",
                        nullptr, 0);
  return 1;
}

const char* looksAct(int, int dir) {
  if (dir == 0) {
    portMenu3OpenWardrobe(nullptr);
  }
  return nullptr;
}

const PortPauseForm kLooksForm = {"Cosmetics", "Looks and colour picker", looksRows, looksAct, 0};

const bool sAdded = [] {
  portPauseAddForm(&kLooksForm);
  for (int i = 0; i < kColours; i++) {
    kChoiceNames[i] = kPalette[i].name;
  }
  for (Slot& s : sSlots) {
    const bool unset = &s == &sSlots[kVivian]; // (settle)
    const int i = int(&s - sSlots);
    // (an outline starts on Auto: the game's own line until its character's main part is recoloured)
    s.choice = portSettingsDeclare(s.key, unset ? -1 : outlineSlot(i) ? kAuto : 0, unset ? -1 : 0, choicesOf(i) - 1);
    s.rgb = portSettingsDeclare(s.rgbKey, unset ? -1 : int(s.defaultCustom), unset ? -1 : 0, 0xFFFFFF);
    // (an outline's colour is picked in the Wardrobe beside that character's other colours, or as a Custom one in
    // Looks and colour picker: no row of its own on the page, settings merge 4; the setting stays as saved)
    if (std::strstr(s.key, "_outline") == nullptr) {
      portSettingsAddChoice("Cosmetics", s.label, s.note, 0, s.key, kChoiceNames, kColours, s.keywords);
    }
  }
  // Not settled here: settings.txt isn't read yet, and Vivian would take the
  // partner's default instead of the colour a player picked before her slot
  // existed (then saved as hers). Settled where it's used (each frame's tick,
  // the Wardrobe), and as the page shows her row, so it never shows a -1.
  portSettingsSetShown(sSlots[kVivian].key, [] {
    settle();
    return 1;
  });
  for (int i = 0; i < kThemeCount; i++) {
    kThemeNames[i] = kThemes[i].name;
  }
  sTheme = portSettingsDeclare("hud_theme", 0, 0, kThemeCount - 1);
  portSettingsAddChoice("Cosmetics", "Theme",
                        "The status bar's banners and the menus' pages in colours that go together. A part with "
                        "a colour of its own keeps it.",
                        0, "hud_theme", kThemeNames, kThemeCount,
                        "hud theme status bar menu banner skin colour color night forest ocean candy contrast");
  portSettingsAddSection("Cosmetics", "Looks and colour picker",
                         "Mario as his brother or his rivals in one press, every colour at random or back to the "
                         "game's own, and each part's Custom colour. Only how things look. Online, the other players "
                         "see the colours you picked on the characters you play.",
                         0, section, "cosmetics skin outfit palette random reset luigi wario waluigi fire colour color");
  // other players' colours (online: docs/ONLINE_COLOURS.md); "cosmetic": each player's own choice
  // (port/include/port/online_local.h)
  sOthers = portSettingsDeclare("cosmetic_others", 1, 0, 1);
  portSettingsAddToggle("Multiplayer", "Show other players' colours",
                        "Online, the characters other players play wear the Wardrobe colours those players picked. "
                        "Off: they are drawn in the game's own colours on this screen. Yours are not affected.",
                        0, "cosmetic_others",
                        "wardrobe colours colors online co-op coop other players cosmetics streamer hide");
  portSettingsAddOverlay(tick, nullptr);
  return true;
}();

} // namespace

// the achievements' icons (achievements.cpp): a game texture as RGBA8 rows, false for a format not read here
bool portCosmeticsDecode(const PortTexInfo& t, std::vector<uint8_t>& out) { return decode(t, out); }

// --- Other players' colours (port/include/port/cosmetics.h)

// (an entry of slot kLookAutoEntry: the outlines on Auto, a bit for each from kMarioOutline, so the other games draw
// each stretch of the line in its part's shade as this one does; an older game skips it as a slot of a later
// version and draws the outline's one colour, sent as its own entry)
constexpr int kLookAutoEntry = 0xFE;
static_assert(kSlots < kLookAutoEntry && kYoshiOutline - kMarioOutline < 24, "the Auto entry's slot and bits");

extern "C" int portCosmeticsLookWrite(unsigned char* out, int cap) {
  int n = 0;
  int64_t autoBits = 0;
  for (int i = 0; i < kSlots && i < 256 && n / 4 < PORT_COSMETIC_LOOK_MAX && n + 4 <= cap; i++) {
    const int64_t c = hudSlot(i) ? -1 : slotColour(i);
    if (c < 0) {
      continue;
    }
    if (outlineSlot(i) && (c & kInkAuto) != 0) {
      autoBits |= int64_t(1) << (i - kMarioOutline);
    }
    out[n++] = static_cast<unsigned char>(i);
    out[n++] = static_cast<unsigned char>((c >> 16) & 0xFF);
    out[n++] = static_cast<unsigned char>((c >> 8) & 0xFF);
    out[n++] = static_cast<unsigned char>(c & 0xFF);
  }
  if (autoBits != 0 && n / 4 < PORT_COSMETIC_LOOK_MAX && n + 4 <= cap) {
    out[n++] = static_cast<unsigned char>(kLookAutoEntry);
    out[n++] = static_cast<unsigned char>((autoBits >> 16) & 0xFF);
    out[n++] = static_cast<unsigned char>((autoBits >> 8) & 0xFF);
    out[n++] = static_cast<unsigned char>(autoBits & 0xFF);
  }
  return n;
}

extern "C" void portCosmeticsLookHeard(int player, const unsigned char* p, int n) {
  if (player < 1 || player > kPlayers) {
    return;
  }
  Look& l = sLooks[player];
  if (n < 0 || p == nullptr) {
    if (l.known || l.waiting) {
      std::printf("[cosmetics] others: player %d's look forgotten\n", player);
      std::fflush(stdout);
    }
    l.known = l.waiting = false;
    l.takenAt = 0;
    return;
  }
  if (n % 4 != 0 || n / 4 > PORT_COSMETIC_LOOK_MAX) {
    return; // (the message's reader lets none of these through: statesync_modes_pc.inc)
  }
  int64_t next[kSlots];
  int count = 0;
  for (int i = 0; i < kSlots; i++) {
    next[i] = -1;
  }
  int64_t autoBits = 0;
  for (int at = 0; at + 4 <= n; at += 4) {
    const int slot = p[at];
    if (slot == kLookAutoEntry) {
      autoBits = int64_t(p[at + 1]) << 16 | int64_t(p[at + 2]) << 8 | int64_t(p[at + 3]);
      continue;
    }
    if (slot >= kSlots || hudSlot(slot)) {
      continue; // (a slot of a later version, or the status bar's: never another player's)
    }
    count += next[slot] < 0;
    next[slot] = int64_t(p[at + 1]) << 16 | int64_t(p[at + 2]) << 8 | int64_t(p[at + 3]);
  }
  for (int s = kMarioOutline; s <= kYoshiOutline; s++) {
    if ((autoBits >> (s - kMarioOutline)) & 1 && next[s] >= 0) {
      next[s] |= kInkAuto; // (their outline on Auto: each stretch in its part's shade)
    }
  }
  if ((l.known || l.waiting) && std::memcmp(l.waiting ? l.next : l.colours, next, sizeof(next)) == 0) {
    return; // (said again, the same)
  }
  std::memcpy(l.next, next, sizeof(next));
  l.waiting = true;
  l.heard++;
  std::printf("[cosmetics] others: player %d's look heard: %d colours\n", player, count);
  std::fflush(stdout);
}

extern "C" int portCosmeticsLookTaken(int player) {
  // (one that came and isn't on the picture yet doesn't count: two within half a second are taken as one)
  return player >= 1 && player <= kPlayers ? sLooks[player].heard - (sLooks[player].waiting ? 1 : 0) : 0;
}

extern "C" int portCosmeticsSlotPlayer(int s) {
  if (s < 0 || s >= kSlots || hudSlot(s) || !sharedWorld()) {
    return 0;
  }
  const int owner = slotOwner(s);
  return owner != portStateSyncMe() ? owner : 0;
}

extern "C" int portCosmeticsOthersShown(void) { return sOthers != nullptr && *sOthers != 0; }

extern "C" void portCosmeticsWearBegin(int player, int pick) {
  sWearing = nullptr;
  if (player < 1 || player > kPlayers || sSets.empty() || sharedWorld()) {
    return; // (in a shared world each character has one player: recoloured where it is, ownedColours)
  }
  Wearer& w = sWearers[player];
  if (w.checked != sFrame) {
    refreshWearer(player, pick);
  }
  if (!w.worn.empty()) {
    sWearing = &w;
  }
}

extern "C" void portCosmeticsWearEnd(void) { sWearing = nullptr; }

extern "C" const void* portCosmeticsWornTex(const void* data) {
  if (sWearing == nullptr) {
    return data;
  }
  for (Worn& worn : sWearing->worn) {
    if (worn.made == nullptr &&
        std::none_of(worn.list.begin(), worn.list.end(), [data](const Found& f) { return f.info.data == data; })) {
      continue;
    }
    Variant* v = wornVariant(*sWearing, worn);
    if (v == nullptr) {
      return data;
    }
    const auto it = v->alias.find(data);
    if (it != v->alias.end()) {
      v->used = sFrame;
      return it->second;
    }
  }
  return data;
}

extern "C" int portCosmeticsAnyRecoloured(void) { return !sRecoloured.empty() || sWearing != nullptr ? 1 : 0; }

extern "C" int portCosmeticsTexRecoloured(const void* data) {
  if (data == nullptr) {
    return 0;
  }
  if (sRecoloured.count(data) != 0) {
    return 1;
  }
  return sWearing != nullptr && portCosmeticsWornTex(data) != data ? 1 : 0;
}

// the GameCube part a slot recolours, as its region (the remake's generic tint, remake_tint.cpp): the first region
// of the slot in a model's set (not the status bar's or the menus' pictures)
extern "C" int portCosmeticsSlotPart(int slot, float* v) {
  static const std::vector<Set> sets = makeSets();
  if (v == nullptr) {
    return 0;
  }
  for (int pass = 0; pass < 2; pass++) {
    for (const Set& set : sets) {
      if (pass == 0 && (set.hudPart >= 0 || set.face >= 0)) {
        continue;
      }
      for (const Region& r : set.regions) {
        if (r.slot != slot) {
          continue;
        }
        const float out[PORT_COSMETIC_PART_N] = {r.hue,    r.half,   r.soft,    r.satMin, r.lMin,           r.lMax,
                                                 r.ref.h,  r.ref.s,  r.ref.l,   r.satMax, r.grey ? 1.f : 0.f};
        std::memcpy(v, out, sizeof(out));
        return 1;
      }
    }
  }
  return 0;
}

extern "C" int portCosmeticsTexColours(const void* data, int* rgb, int n) {
  if (data == nullptr || rgb == nullptr) {
    return 0;
  }
  auto put = [rgb, n](const std::vector<int64_t>& w) {
    for (int i = 0; i < n && i < int(w.size()); i++) {
      if (w[size_t(i)] >= 0) {
        rgb[i] = int(w[size_t(i)]);
      }
    }
  };
  // a ghost's worn copy: the colours its wearer's set has for them
  if (sWearing != nullptr && portCosmeticsWornTex(data) != data) {
    for (const Worn& worn : sWearing->worn) {
      if (std::any_of(worn.list.begin(), worn.list.end(), [data](const Found& f) { return f.info.data == data; })) {
        put(wearingOf(sSets[size_t(worn.set)], sWearing->colours));
        return 1;
      }
    }
  }
  const auto it = sRecolouredBy.find(data);
  if (it == sRecolouredBy.end() || it->second == nullptr) {
    return 0;
  }
  put(it->second->wearing);
  return 1;
}

// --- The Start menu's Wardrobe (port/include/port/cosmetics.h)

extern "C" int portCosmeticsSlotCount(void) { return kSlots; }
extern "C" int portCosmeticsSlotPick(int s) { return slotPick(s); }
extern "C" const char* portCosmeticsSlotLabel(int s) { return s >= 0 && s < kSlots ? sSlots[s].label : ""; }
extern "C" const char* portCosmeticsSlotNote(int s) { return s >= 0 && s < kSlots ? sSlots[s].note : nullptr; }
extern "C" int portCosmeticsChoice(int s) { return choiceOf(s); }

extern "C" void portCosmeticsStep(int s, int dir) {
  if (s < 0 || s >= kSlots || sSlots[s].choice == nullptr) {
    return;
  }
  // (an outline's Auto comes first: Auto, Original, the named ones, Custom, round again)
  const int n = choicesOf(s), c = choiceOf(s);
  const int at = outlineSlot(s) ? (c == kAuto ? 0 : c + 1) : c;
  const int next = ((at + dir) % n + n) % n;
  *sSlots[s].choice = outlineSlot(s) ? (next == 0 ? kAuto : next - 1) : next;
  portSettingsSave();
}

extern "C" const char* portCosmeticsColourName(int c) {
  return c == kAuto ? "Auto" : c == kCustom ? "Custom" : c >= 0 && c < kColours ? kPalette[c].name : "?";
}

extern "C" unsigned portCosmeticsSlotRgb(int s) {
  if (s < 0 || s >= kSlots) {
    return 0;
  }
  const int64_t c = slotColour(s);
  // (an outline on Auto: its one colour, the main part's shade)
  return c >= 0 ? unsigned(c & 0xFFFFFF) : sSlots[s].defaultCustom; // (the custom colour starts as the game's own)
}

extern "C" int portCosmeticsAutoInk(int outline, int part, int rgb) {
  return outline >= kMarioOutline && outline <= kYoshiOutline && rgb >= 0
             ? int(autoInk(outline, part, int64_t(rgb & 0xFFFFFF)))
             : -1;
}

extern "C" void portCosmeticsSetRgb(int s, unsigned rgb) {
  if (s < 0 || s >= kSlots || sSlots[s].choice == nullptr || sSlots[s].rgb == nullptr) {
    return;
  }
  *sSlots[s].rgb = int(rgb & 0xFFFFFF);
  *sSlots[s].choice = kCustom;
  portSettingsSave();
}

// The Wardrobe's looks are the Play as pick's: Mario's above, or Luigi's (his
// own, then as his brother, the rivals, Fire Luigi and Mr. L); Peach and
// Bowser have none (their parts are their own rows). Mr. L (Super Paper
// Mario's) is a colour scheme on Luigi's own model, as the others are: the
// black of his cap and shirt (the cap's L, its own texture of the cap's green,
// goes dark with it, on the white of the cap's circle) and dark teal overalls,
// a colour of its own (worn as the overalls' Custom one). His mask and
// neckerchief are left out: Luigi's eyes are cards of their own with nothing
// round them to colour, and no part of him is a neckerchief.
constexpr uint32_t kMrLTeal = 0x1C5A50;
constexpr Preset kLuigiPresets[] = {{"Original", "Original", "Original"},
                                    {"Mario", "Red", "Blue"},
                                    {"Wario", "Wario yellow", "Waluigi purple"},
                                    {"Waluigi", "Waluigi purple", "Black"},
                                    {"Fire Luigi", "White", "Luigi green"},
                                    {"Mr. L", "Black", "Custom (the colour picker)", kMrLTeal},
                                    // (the last, as Mario's: only with the Gold Medal)
                                    {"Gold Luigi", "Gold", "Gold"}};
// the same without Mr. L, while his Lab is off (port/include/port/labs.h)
constexpr Preset kLuigiPresetsNoMrL[] = {{"Original", "Original", "Original"},
                                         {"Mario", "Red", "Blue"},
                                         {"Wario", "Wario yellow", "Waluigi purple"},
                                         {"Waluigi", "Waluigi purple", "Black"},
                                         {"Fire Luigi", "White", "Luigi green"},
                                         {"Gold Luigi", "Gold", "Gold"}};
struct Looks {
  const Preset* presets;
  int count;
  int cap, overalls;
};

static Looks looksOf(int who) {
  switch (who) {
  // (the last, the gold look, only with the Gold Medal: every Tattle, badge and recipe)
  case PORT_PLAY_AS_MARIO: return Looks{kPresets, kPresetCount - (portGoldMedal() ? 0 : 1), kCap, kOveralls};
  case PORT_PLAY_AS_LUIGI:
    if (!portLabOn("mr_l")) {
      return Looks{kLuigiPresetsNoMrL,
                   int(sizeof(kLuigiPresetsNoMrL) / sizeof(kLuigiPresetsNoMrL[0])) - (portGoldMedal() ? 0 : 1),
                   kLuigiCap, kLuigiOveralls};
    }
    return Looks{kLuigiPresets, int(sizeof(kLuigiPresets) / sizeof(kLuigiPresets[0])) - (portGoldMedal() ? 0 : 1),
                 kLuigiCap, kLuigiOveralls};
  default: return Looks{nullptr, 0, kCap, kOveralls};
  }
}

// whether the overalls wear the preset's colour (a palette one, or its own as the slot's Custom)
static bool overallsWorn(const Looks& l, const Preset& p) {
  if (p.overallsRgb != 0) {
    return portCosmeticsChoice(l.overalls) == kCustom && sSlots[l.overalls].rgb != nullptr &&
           uint32_t(*sSlots[l.overalls].rgb & 0xFFFFFF) == p.overallsRgb;
  }
  return portCosmeticsChoice(l.overalls) == paletteIndex(p.overalls);
}

extern "C" int portCosmeticsLookCountOf(int who) { return looksOf(who).count; }
extern "C" const char* portCosmeticsLookNameOf(int who, int i) {
  const Looks l = looksOf(who);
  return i >= 0 && i < l.count ? l.presets[i].label : "?";
}

extern "C" int portCosmeticsLookOf(int who) {
  const Looks l = looksOf(who);
  for (int i = 0; i < l.count; i++) {
    if (portCosmeticsChoice(l.cap) == paletteIndex(l.presets[i].cap) && overallsWorn(l, l.presets[i])) {
      return i;
    }
  }
  return -1;
}

extern "C" void portCosmeticsSetLookOf(int who, int i) {
  const Looks l = looksOf(who);
  if (i < 0 || i >= l.count || sSlots[l.cap].choice == nullptr || sSlots[l.overalls].choice == nullptr) {
    return;
  }
  *sSlots[l.cap].choice = paletteIndex(l.presets[i].cap);
  if (l.presets[i].overallsRgb != 0 && sSlots[l.overalls].rgb != nullptr) {
    *sSlots[l.overalls].rgb = int(l.presets[i].overallsRgb);
    *sSlots[l.overalls].choice = kCustom;
  } else {
    *sSlots[l.overalls].choice = paletteIndex(l.presets[i].overalls);
  }
  // (the tests' record: whose slots the look wrote)
  std::printf("[cosmetics] look %s: %s %s, %s %s\n", l.presets[i].label, sSlots[l.cap].label,
              kPalette[choiceOf(l.cap)].name, sSlots[l.overalls].label, kPalette[choiceOf(l.overalls)].name);
  std::fflush(stdout);
  portSettingsSave();
}

extern "C" int portCosmeticsLookCount(void) { return portCosmeticsLookCountOf(portPlayAs()); }
extern "C" const char* portCosmeticsLookName(int i) { return portCosmeticsLookNameOf(portPlayAs(), i); }
extern "C" int portCosmeticsLook(void) { return portCosmeticsLookOf(portPlayAs()); }
extern "C" void portCosmeticsSetLook(int i) { portCosmeticsSetLookOf(portPlayAs(), i); }

// The Wardrobe's saved looks (port/include/port/wardrobe_looks.h): a slot's choice and its own colour
// as kept, and both put back at once (saved once, by the caller)
extern "C" int portCosmeticsSlotOwnRgb(int s) {
  settle();
  return s >= 0 && s < kSlots && sSlots[s].rgb != nullptr ? *sSlots[s].rgb : -1;
}

extern "C" void portCosmeticsSetSlot(int s, int choice, int rgb) {
  if (s < 0 || s >= kSlots || sSlots[s].choice == nullptr || choice < 0 || choice >= choicesOf(s)) {
    return;
  }
  settle();
  *sSlots[s].choice = choice;
  if (rgb >= 0 && sSlots[s].rgb != nullptr) {
    *sSlots[s].rgb = rgb & 0xFFFFFF;
  }
}

extern "C" void portCosmeticsSetTheme(int t) {
  if (sTheme != nullptr && t >= 0 && t < kThemeCount) {
    *sTheme = t;
  }
}

extern "C" int portCosmeticsThemeCount(void) { return kThemeCount; }
extern "C" const char* portCosmeticsThemeName(int t) { return t >= 0 && t < kThemeCount ? kThemes[t].name : "?"; }
extern "C" int portCosmeticsTheme(void) {
  return sTheme != nullptr && *sTheme >= 0 && *sTheme < kThemeCount ? *sTheme : 0;
}

extern "C" void portCosmeticsStepTheme(int dir) {
  if (sTheme == nullptr) {
    return;
  }
  int t = portCosmeticsTheme();
  do {
    t = ((t + dir) % kThemeCount + kThemeCount) % kThemeCount;
  } while (!themeOpen(t) && t != 0);
  *sTheme = t;
  portSettingsSave();
}

extern "C" int portCosmeticsSlotThemed(int s) {
  return s >= 0 && s < kSlots && sSlots[s].choice != nullptr && choiceOf(s) == 0 && themeColour(s) >= 0;
}

// The Start menu's page colours (win_root.c's winBgGX): the menus' colour as
// the game's three shades of a page, deep, middle and light; the light ones
// light whatever the colour, for the black text on them
extern "C" int portCosmeticsMenuShades(unsigned* rgb) {
  const int64_t c = slotColour(kHudMenu);
  if (c < 0) {
    return 0;
  }
  const Hsl base = toHsl(float((c >> 16) & 255) / 255.f, float((c >> 8) & 255) / 255.f, float(c & 255) / 255.f);
  const Hsl shades[3] = {
      {base.h, std::min(base.s, 0.7f), std::clamp(base.l, 0.3f, 0.55f)},
      {base.h, std::min(base.s, 0.7f) * 0.8f, 0.73f},
      {base.h, std::min(base.s, 0.7f) * 0.6f, 0.87f},
  };
  for (int i = 0; i < 3; i++) {
    float o[3];
    toRgb(shades[i], o);
    rgb[i] = unsigned(std::lround(o[0] * 255.f)) << 16 | unsigned(std::lround(o[1] * 255.f)) << 8 |
             unsigned(std::lround(o[2] * 255.f));
  }
  return 1;
}
