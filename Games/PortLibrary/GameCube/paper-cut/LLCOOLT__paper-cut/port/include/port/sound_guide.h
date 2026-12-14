#ifndef PORT_SOUND_GUIDE_H
#define PORT_SOUND_GUIDE_H

/* Find your way by sound ("sound_guide", Accessibility > Finding your way; Experimental, off by default): for
 * blind and low-vision players, soft sounds from where things are in the room, and a reading of the room.
 *
 *  - Things nearby: every so often (sound_guide_pace) one short sound for the nearest of each kind of thing within
 *    reach (sound_guide_reach): a way out (a road, a door, a pipe), a person, an enemy, a Save Block, a Heart
 *    Block and an item lying in the field. Each kind has a sound of its own. Left and right is where it is across
 *    the picture (the camera's left and right, as the stick moves Mario); a higher pitch is further up the
 *    picture (away from the camera), a lower one nearer; a quieter one is further off.
 *  - The way on (the choice's third value): between those, a soft two-note tone from the way out of this room that
 *    leads towards the area the story goes to next (the Journal's hint: port/include/port/journal_hint.h), found
 *    over the rooms' exits (port/include/port/area_maps.h). In that area itself, the way to a room of it not yet
 *    visited; none known: no tone. Only an open way out is ever pointed at or sounded: one the map's scripts have
 *    switched off (a locked door, a pipe not usable yet, an exit a story flag keeps closed: BeroSW not 1) or whose
 *    hit object is off never is; with none open towards the next area there is no tone, and Where am I? says so.
 *  - A new area's name is said as Mario comes into it.
 *  - Where am I? (its key, J by default; the Start menu's Settings: the Where am I? key, by a controller, a click or
 *    a tap): the place, the ways out and where they are, the people (the nearest by name, as Who's speaking names
 *    them), enemies, Save Blocks, Heart Blocks and items near, and the way on: said by the system's voice whether
 *    Read text aloud is on or not, and shown as a notice.
 *
 * Silent in battle, in a scene (Mario's controls off) and while a message window is up; nothing at all while it is
 * off (no sound device is even opened). Draw-free: nothing here changes the game or its random numbers.
 * The sounds are made here, not the disc's (port/settings/features/sound_guide.cpp): plain tones and chimes.
 *
 * Tests: "[soundguide] room <map>: ways N, people N, enemies N, saves N, hearts N, items N" once per room,
 * "[soundguide] way <hit> to <map>" each time the way on changes, "[soundguide] where: <text>" for each reading,
 * "[soundguide] area: <name>". $TTYD_SOUND_GUIDE_WHERE=<frames>: a reading asked for that many frames into the
 * field (tests). Plain C. */

#ifdef __cplusplus
extern "C" {
#endif

enum PortSoundGuideSound {
    PORT_GUIDE_WAY_OUT, /* a road, a door or a pipe out */
    PORT_GUIDE_PERSON,
    PORT_GUIDE_ENEMY,
    PORT_GUIDE_SAVE,  /* a Save Block */
    PORT_GUIDE_HEART, /* a Heart Block */
    PORT_GUIDE_ITEM,
    PORT_GUIDE_WAY_ON, /* the way on's tone */
    PORT_GUIDE_SOUND_COUNT
};

/* Once per game frame (port/src/common/practice_pc.c, after the area maps): the room looked at, the sounds due. */
void portSoundGuideFrame(void);
/* Where am I? asked for (its key, the Start menu's key): read on the next field frame. 0: the guide is off. */
int portSoundGuideAskWhere(void);
/* The guide is on (the Start menu's Settings shows its Where am I? key). */
int portSoundGuideOn(void);

/* The sound side (port/settings/features/sound_guide.cpp, Aurora; the headless build has none and only logs):
 * play: a sound from pan (-1 left .. 1 right), pitch (a factor, 1 its own), gain (0-1, the guide's volume
 * already in it); say: a reading (the game's encoding) by the system's voice, and shown (NULL: nothing; a short
 * version, Where am I?'s place and way on) over the picture. Set at start. */
typedef void (*PortSoundGuidePlay)(int sound, float pan, float pitch, float gain);
typedef void (*PortSoundGuideSay)(const char* text, const char* shown);
void portSoundGuideSetOutput(PortSoundGuidePlay play, PortSoundGuideSay say);

#ifdef __cplusplus
}
#endif

#endif
