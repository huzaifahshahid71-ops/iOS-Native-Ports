/* Scene descriptions (Accessibility > Hearing and reading, "scene_describe", Experimental; off by default):
 * with Read text aloud on, the voice also says in a sentence or two what happens on screen in the story's
 * scenes, between the lines of their text: a chapter's title page, Hooktail landing on the castle roof,
 * Peach slipping out of her room. Paper Cut's own words, translated (port/assets/lang/<code>/scene-describe.txt),
 * never the game's script.
 *
 * A scene is a story step (GSW(0), include/evt/evt_story.h) in the room it plays in (src/event.c's table): the
 * first time the field reaches that room at that step, its description is said, once no message window is up;
 * the message pages that come while it is being said wait for it to end (port/settings/features/speech.cpp).
 * Each is said once until the story goes back (a file loaded). Not in battles, nor in Paper Cut's modes' runs.
 * port/src/aurora/scene_describe_aurora.c (the scenes), port/settings/features/scene_describe.cpp (its row). */
#ifndef PORT_SCENE_DESCRIBE_H
#define PORT_SCENE_DESCRIBE_H

#ifdef __cplusplus
extern "C" {
#endif

/* the frame hook (Aurora's init list, modes_aurora.c) */
void portSceneDescribeInit(void);
/* speech.cpp: text (the game's encoding) said now, with Read text aloud on; the message pages that show while it
 * is being said are held until it ends, then said */
void portSpeechDescribe(const char* gameText);

#ifdef __cplusplus
}
#endif

#endif
