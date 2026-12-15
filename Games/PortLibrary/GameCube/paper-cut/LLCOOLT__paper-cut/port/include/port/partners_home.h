#ifndef PORT_PARTNERS_HOME_H
#define PORT_PARTNERS_HOME_H

/* Partners at home after the story (the setting "partners_home", off by default; Experimental "partners_home";
 * port/src/aurora/partners_home_aurora.c). After the ending, each partner who has joined and isn't the one out
 * with Mario stands somewhere that suits them: Goombella by Professor Frankly's (gor_02), Koops at home in
 * Petalburg (nok_01), Bobbery at the harbour (gor_00), Yoshi in Glitzville's plaza (tou_01), Flurrie by her house
 * (win_03), Vivian in Twilight Town (usu_00), Ms. Mowz on Rogueport's west side (gor_03); port/include/port/
 * world_people.h finds each a spot out of everyone's way. Talking to one: a line of their own that changes with
 * how much of the world is found (the Star Pieces and Shine Sprites, as the tracker counts them: under half, more,
 * all), then "Come along!" swaps them out with Mario at once (the partner who was out goes home in turn) or "See
 * you later". Yoshi stands in green whatever colour he hatched in. Logged "[home] ...". */

#ifdef __cplusplus
extern "C" {
#endif

int portPartnersHomeOn(void);
void portPartnersHomeInit(void);
void portPartnersHomeFrame(void);

#ifdef __cplusplus
}
#endif

#endif
