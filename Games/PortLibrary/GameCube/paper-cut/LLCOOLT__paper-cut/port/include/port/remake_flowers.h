#ifndef PORT_REMAKE_FLOWERS_H
#define PORT_REMAKE_FLOWERS_H
/* Remake maps: each GameCube flower's colour, read from the player's own disc at room load (the room's m/<room>/d),
 * for the remake's flowered tuft drawn in its place (remake_3d.cpp decoDraw paints the tuft's key square this colour).
 * Never committed: the colours are the disc's vertex colours. Committed: only our rules, here.
 *
 * The flower sheets hei_ine_hana and nok_ine_03 (the same 64x160 image) hold a grass tuft below and one pure white
 * flower above (rows 0-35, v < 0.225), so a flower's colour is its vertex colour (CLR0). A flower part (a joint) is
 * one with a primitive on a flower sheet (its first sampler) holding a triangle whose UVs' centre lies in the flower
 * band; its colour is the most common vertex colour of those primitives (ties: the first met), guess = 1 when they
 * hold more than one colour (several flowers in one joint). A flower part with no vertex colours draws the white
 * flower as it is: white. Left out (no tuft wanted): the parts under the indoor vase groups S_ie_kabins,
 * S_yad_kabin, S_son_kabin and S_taro_kabin (pink vase flowers on the same sheet). Petalburg's nok_hana_01 bushes are
 * coloured in their texture and are not on a flower sheet. C++ only. */
#ifdef __cplusplus
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

struct PortRemakeFlower {
    std::string part;  // the flower's joint name as the map draws it ("pPlane185_q00121")
    uint8_t r, g, b;   // its petals' colour
    int guess;         // 1: the joint holds petals of more than one colour (the most common is given)
    std::string group; // the joints above it, "/" between ("world_root/S/ZASSOU/hana")
};

/* the flowers of one GameCube map file (the bytes of m/<room>/d); empty when it holds none or isn't a map file */
std::vector<PortRemakeFlower> portRemakeFlowersRead(const uint8_t* file, size_t size);
#endif
#endif
