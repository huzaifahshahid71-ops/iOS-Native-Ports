#ifndef PORT_PLAY_AS_PICKS_H
#define PORT_PLAY_AS_PICKS_H

/* Play as's picks as a table (port/src/common/play_as_picks_pc.c, docs/PLAY_AS.md, docs/CHARACTER_PACKS.md):
 * Mario, Luigi, Peach and Bowser built in (PORT_PLAY_AS_*, port/include/port/luigi.h), then the character
 * packs the player installed (port/include/port/char_pack.h), each a look on top of a built-in "base" pick.
 *
 * Two numbers name a pick. portPlayAs() is always a built-in (0..3): it decides how the game plays (the
 * hammer's look and Bowser's fire breath, Peach's float, Luigi's jump, the Wardrobe's colours, what online
 * peers and replays see). portPlayAsLook() is the one drawn and named: the character pack shown on top of
 * that built-in, or the built-in itself. A pack never changes play. */

#ifdef __cplusplus
extern "C" {
#endif

/* the built-ins, then up to this many packs */
#define PORT_PICKS_MAX 20
#define PORT_PICK_PACK_FIRST 4

/* one of Mario's animations a pick has a version of (luigi_pc.c charAnim): back, from its back-facing model */
typedef struct PortPickAnim {
    const char* mario;
    const char* to;
    int back;
} PortPickAnim;

/* what a pick does where neither its model nor its map has Mario's animation: the nearest of its plain
 * moves, by the kind of Mario's (luigi_pc.c plainMove) */
typedef struct PortPickPlain {
    const char *idle, *stand, *walk, *run, *talk, *up, *down, *hurt, *attack;
} PortPickPlain;

/* field sounds of Mario's a pick has its own of (luigi_pc.c portLuigiSfx) */
enum { PORT_PICK_SFX_STEP_L, PORT_PICK_SFX_STEP_R, PORT_PICK_SFX_JUMP, PORT_PICK_SFX_LAND, PORT_PICK_SFX_HIP_DROP,
       PORT_PICK_SFX_HIP_DROP2, PORT_PICK_SFX_COUNT };
/* the faces Mario's head icons are drawn from (luigi_faces_aurora.c) */
enum { PORT_PICK_FACE_HUD, PORT_PICK_FACE_HEAD, PORT_PICK_FACE_EMBLEM, PORT_PICK_FACES };

typedef struct PortPick {
    const char* key;   /* "mario", "luigi", "peach", "bowser", or the pack's id */
    int base;          /* PORT_PLAY_AS_*: the built-in it plays as and takes what it lacks from */
    int pack;          /* its character pack (char_pack.h), -1 built in */
    /* --- the model (luigi_pc.c) */
    const char* model;   /* the disc's (a pack's: its own, as the game loads it) */
    const char* pcModel; /* ours, made at startup with our animations (NULL: none) */
    const char* back;    /* the back-facing model (NULL: the front's R names, or the front) */
    const char* pcBack;  /* ours of it (NULL: none; with no back of the disc's, the back view is ours alone) */
    const PortPickAnim* map;
    int mapCount;
    float scale;     /* drawn at this size in Mario's place */
    float menuScale; /* and in the menus' figures (the pause menu, the journal map) */
    int always;      /* never falls back to Mario's model (or a pack's: to its base's) */
    int frontOnly;   /* never shown from behind: Mario's R animations play as the front ones */
    PortPickPlain front, rear;
    const char* const* npcModels; /* the disc's models of the character (NULL-ended): its NPCs drawn as Mario */
    /* --- the text (luigi_pc.c, docs/PLAY_AS.md "Text") */
    const char* name;       /* its name in English, ASCII ("Luigi"); a pack's in UTF-8 */
    const char* nameUpper;  /* "LUIGI" */
    char stretch, stretchUpper; /* the letter a shout draws out ("LUIGIII!") */
    const char* nameSjis;   /* in Japanese, Shift-JIS (the game's text) */
    const char* nameJpUtf8; /* and UTF-8 (the menus) */
    int hers;               /* Mario's pronouns become hers where he is named (Peach's grammar) */
    /* --- the faces and the pause tabs' lettering */
    const char* faces[PORT_PICK_FACES]; /* art assets (port/assets/luigi), a pack's "charpack:<n>/<file>" */
    const char* mapFlag;    /* "#luigi": the map-scoped texture sets of its lettering (mod_game_aurora.c) */
    /* --- sounds (SFX names; NULL: Mario's) */
    const char* sfx[PORT_PICK_SFX_COUNT];
    /* --- the Wardrobe */
    float wardrobeStage; /* the figure's size on its stage */
    int colourRows;      /* the built-in whose colour rows and recolours fit it (-1: none: a pack's model) */
    /* a Bowser pick's Fire Breath: his mouth's height over his feet in the field (a pack's breath_up); 0: the
     * built-in's (last: the built-ins' tables leave it 0) */
    float breathUp;
} PortPick;

/* the picks (built-ins, then the packs that loaded) */
int portPickCount(void);
/* pick i (NULL past the end) */
const PortPick* portPick(int i);
/* the built-in pick i plays as (Mario for an unknown i) */
int portPickBase(int i);
/* a pack's pick added (char_pack_pc.c, at startup): its index, or -1 when the table is full */
int portPickAdd(const PortPick* pick);

/* the pick drawn and named now: the character pack on top of portPlayAs(), or portPlayAs() itself */
int portPlayAsLook(void);
/* the character pack shown now (char_pack.h's index), -1 none */
int portPlayAsPack(void);

/* a pick's name in a language of tr.h's (0 English .. 5 Japanese; others: English), upper: its capitals,
 * utf8: in UTF-8 (else Latin-1, the game's European text; Japanese: Shift-JIS). NULL: none in that form. */
const char* portPickName(int i, int lang, int upper, int utf8);

#ifdef __cplusplus
}
#endif

#endif
