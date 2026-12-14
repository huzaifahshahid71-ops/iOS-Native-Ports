/* Play as: the pick's voice (port/include/port/play_as_voice.h, docs/PLAY_AS.md "Voices").
 *
 * Every moment the game voices Mario (SFX_VOICE_MARIO_*: a scene's surprise, a nod, a battle jump, the
 * victory pose...) is one row of kMoments: the clips of Peach's and Bowser's own (SFX_VOICE_PEACH_*,
 * SFX_VOICE_KOOPA_*, on every disc) that say the same, taken in turn, or none where nothing of theirs fits.
 * A row can cut its clip short (a bit of a laugh for a jump, faded over a few frames: pmario_sound.c's
 * portSfxCuts) and rest a while after it plays (the pant while in danger, the jumps). Luigi has no voice on
 * the disc: his are Mario's own clips, bent up by the pitch wheel and a little quieter. With the player's
 * Super Paper Mario linked (port/include/port/spm.h), Luigi speaks with that game's own Luigi clips
 * (SE1_P_V_LUIGI_*, kSpmLuigi: the nearest of his for each of Mario's moments, played by spm_sound_pc.c from the
 * linked disc, read where it is); a moment with none of his, or a clip that doesn't play, stays the pitched one.
 *
 * Only what is heard changes. The scripts never wait on a voice (a few keep its id to move or stop it,
 * and -1, "nothing playing", is what they get while effects are off), no random numbers are taken (the
 * turns and rests count on their own), and the pick is each player's own: online and replays are the same.
 * With Mario as the pick every sound passes through untouched. */
#include "port/play_as_voice.h"

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#include "port/brothers.h"
#include "port/luigi.h"
#include "port/char_pack.h"
#include "port/play_as_picks.h"
#include "port/sound_shuffle.h"
#include "port/spm.h"
#include "port/spm_sound.h"
#include "port/toggles.h"
#include "port/versus.h"
#include "battle/battle_unit.h"
#include "mario/mariost.h"
#include "pmario_sound.h"

/* Luigi: Mario's clips up about one and a half semitones, at 15/16 of the volume. Luigi is voiced a little
 * higher than Mario, not much: a bigger bend speeds the clip up and makes him sound chipmunky (three
 * semitones didn't sound like Luigi in the 0.5.0 playtest). The bend's top (0x1FFF) is the effect's whole
 * range, which on the voice clips measures 6-8 semitones (tools/port/voice_wav.py compare on the voices_*
 * captures: 0x1E00 came out +6.4..+7.5), so 3/16 of it */
#define LUIGI_PITCH 0x0600
#define LUIGI_VOLUME 240

enum { PICK_PEACH, PICK_BOWSER, PICKS };

/* rests shared by a few rows (frames, at 60 a second) */
enum { REST_NONE, REST_JUMP, REST_ATTACK, REST_PANT, REST_COUNT };

typedef struct Moment {
    const char* mario;            /* Mario's clip */
    const char* clips[PICKS][4];  /* the pick's for it, in turn; none: nothing plays */
    unsigned char cut[PICKS];     /* frames before the clip fades out (0: all of it) */
    unsigned char rest;           /* REST_*: after one plays, the row's group is quiet this long */
} Moment;

#define P(name) "SFX_VOICE_PEACH_" name
#define K(name) "SFX_VOICE_KOOPA_" name
#define NONE {NULL}

/* Mario's moments, by what the scripts use them for. */
static const Moment kMoments[] = {
    /* surprise: a scene's start, a fright, a discovery */
    {"SFX_VOICE_MARIO_SURPRISED1", {{P("SURPRISED1_1")}, {K("SURPRISED1_1")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_SURPRISED1_2", {{P("SURPRISED1_2")}, {K("SURPRISED1_2")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_SURPRISED2", {{P("SURPRISED2_1")}, {K("SURPRISED2_1")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_SURPRISED2_2", {{P("SURPRISED2_2")}, {K("SURPRISED2_2")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_SURPRISED2_3", {{P("SURPRISED1_3")}, {K("SURPRISED1_1")}}, {0, 0}, REST_NONE},
    /* noticing something ("Oh!") */
    {"SFX_VOICE_MARIO_FIND1", {{P("SURPRISED1_3")}, {K("QUESTION1")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_FIND1_2", {{P("SURPRISED1_3")}, {K("QUESTION1")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_FIND1_3", {{P("SURPRISED1_3")}, {K("SURPRISED1_2")}}, {0, 0}, REST_NONE},
    /* a nod, yes */
    {"SFX_VOICE_MARIO_NOD1", {{P("HAPPY1_1")}, {K("HAPPY1_1")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_NOD1_2", {{P("HAPPY1_2")}, {K("HAPPY1_2")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_NOD1_3", {{P("HAPPY1_1")}, {K("HAPPY1_1")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_NOD1_4", {{P("HAPPY1_1"), P("HAPPY1_2")}, {K("HAPPY1_1"), K("HAPPY1_2")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_NOD1_5", {{P("HAPPY1_2")}, {K("HAPPY1_2")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_NOD1_6", {{P("HAPPY1_1")}, {K("HAPPY1_1")}}, {0, 0}, REST_NONE},
    /* a shake of the head, no */
    {"SFX_VOICE_MARIO_NO1", {{P("SAD1_1")}, {K("VEXATIOUS1_1")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_NO2", {{P("SAD1_2")}, {K("VEXATIOUS1_2")}}, {0, 0}, REST_NONE},
    /* a question, a thought */
    {"SFX_VOICE_MARIO_QUESTION1", {{P("QUESTION1")}, {K("QUESTION1")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_QUESTION1_2", {{P("QUESTION1")}, {K("QUESTION1")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_THINK1", {{P("QUESTION1")}, {K("THINK1_1")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_THINK1_2", {{P("QUESTION1")}, {K("THINK2_1")}}, {0, 0}, REST_NONE},
    /* a hand raised, a cheer; happy (a Star Piece or a crystal star got) */
    {"SFX_VOICE_MARIO_HAND_UP1_1", {{P("HAPPY2_1")}, {K("HAPPY2_1")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_HAND_UP1_2", {{P("HAPPY2_2")}, {K("HAPPY2_2")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_HAND_UP1_3", {{P("HAPPY2_1")}, {K("HAPPY2_1")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_HAND_UP1_4", {{P("HAPPY2_1"), P("HAPPY2_2")}, {K("HAPPY2_1"), K("HAPPY2_2")}}, {0, 0},
     REST_NONE},
    {"SFX_VOICE_MARIO_HAPPY1", {{P("HAPPY2_1")}, {K("LAUGH2_1")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_HAPPY2", {{P("LAUGH1_1")}, {K("LAUGH1_1")}}, {0, 0}, REST_NONE},
    /* a scene's jumps */
    {"SFX_VOICE_MARIO_FLD_JUMP1", {{P("HAPPY1_1")}, {K("ANGRY1_1")}}, {20, 20}, REST_JUMP},
    {"SFX_VOICE_MARIO_FLD_JUMP2", {{P("HAPPY1_2")}, {K("ANGRY2_1")}}, {20, 20}, REST_JUMP},
    {"SFX_VOICE_MARIO_FLD_JUMP3", {{P("HAPPY1_1")}, {K("ANGRY1_1")}}, {20, 20}, REST_JUMP},
    {"SFX_VOICE_MARIO_FLD_JUMP4", {{P("HAPPY1_2")}, {K("ANGRY2_1")}}, {20, 20}, REST_JUMP},
    {"SFX_VOICE_MARIO_FLD_JUMP5", {{P("HAPPY1_1")}, {K("ANGRY1_1")}}, {20, 20}, REST_JUMP},
    /* battle: the jump, the hammer, an attack's and a Stylish's shout */
    {"SFX_VOICE_MARIO_BATTLE_JUMP1", {{P("HAPPY1_1"), P("HAPPY1_2")}, {K("ANGRY1_1"), K("ANGRY2_1")}}, {20, 20},
     REST_JUMP},
    {"SFX_VOICE_MARIO_POWER1", {{P("HAPPY1_2")}, {K("ANGRY2_1")}}, {20, 24}, REST_ATTACK},
    {"SFX_VOICE_MARIO_POWER2", {{P("HAPPY1_1")}, {K("ANGRY1_1")}}, {20, 24}, REST_ATTACK},
    {"SFX_VOICE_MARIO_AC1_1", {{P("HAPPY1_1")}, {K("ANGRY1_1")}}, {20, 24}, REST_ATTACK},
    {"SFX_VOICE_MARIO_AC1_2", {{P("HAPPY1_2")}, {K("ANGRY2_1")}}, {20, 24}, REST_ATTACK},
    {"SFX_VOICE_MARIO_AC1_3", {{P("HAPPY1_1")}, {K("ANGRY1_2")}}, {20, 24}, REST_ATTACK},
    {"SFX_VOICE_MARIO_AC1_4", {{P("HAPPY1_2")}, {K("ANGRY2_2")}}, {20, 24}, REST_ATTACK},
    {"SFX_VOICE_MARIO_AC1_5", {{P("HAPPY1_1")}, {K("ANGRY1_1")}}, {20, 24}, REST_ATTACK},
    {"SFX_VOICE_MARIO_AC2_1", {{P("HAPPY1_2")}, {K("ANGRY2_1")}}, {20, 24}, REST_ATTACK},
    {"SFX_VOICE_MARIO_AC2_2", {{P("HAPPY1_1")}, {K("ANGRY1_2")}}, {20, 24}, REST_ATTACK},
    {"SFX_VOICE_MARIO_AC2_3", {{P("HAPPY1_2")}, {K("ANGRY2_2")}}, {20, 24}, REST_ATTACK},
    {"SFX_VOICE_MARIO_AC2_4", {{P("HAPPY1_1")}, {K("ANGRY1_1")}}, {20, 24}, REST_ATTACK},
    {"SFX_VOICE_MARIO_AC2_5", {{P("HAPPY1_2")}, {K("ANGRY2_1")}}, {20, 24}, REST_ATTACK},
    {"SFX_VOICE_MARIO_AC3_1", {{P("LAUGH1_1")}, {K("LAUGH1_1")}}, {30, 30}, REST_ATTACK},
    {"SFX_VOICE_MARIO_AC3_2", {{P("LAUGH1_2")}, {K("LAUGH1_2")}}, {30, 30}, REST_ATTACK},
    {"SFX_VOICE_MARIO_AC3_3", {{P("LAUGH2_1")}, {K("LAUGH2_1")}}, {30, 30}, REST_ATTACK},
    {"SFX_VOICE_MARIO_AC3_4", {{P("LAUGH2_2")}, {K("LAUGH2_2")}}, {30, 30}, REST_ATTACK},
    {"SFX_VOICE_MARIO_AC3_5", {{P("LAUGH1_1")}, {K("LAUGH1_1")}}, {30, 30}, REST_ATTACK},
    /* hurt: landing on spikes or fire, a hit, a fall; out of HP */
    {"SFX_VOICE_MARIO_LAND_DAMAGE1", {{P("SURPRISED2_1")}, {K("SURPRISED2_1")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_LAND_DAMAGE2", {{P("SURPRISED2_2")}, {K("SURPRISED2_2")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_DAMAGED1", {{P("SURPRISED2_1")}, {K("SURPRISED2_1")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_DAMAGED2", {{P("SURPRISED2_2")}, {K("SURPRISED2_2")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_DOWN1", {{P("SAD2_1")}, {K("VEXATIOUS2_1")}}, {0, 0}, REST_NONE},
    /* the battle won: the victory pose; won in danger, the pant in danger */
    {"SFX_VOICE_MARIO_PAUSE1", {{P("LAUGH2_1")}, {K("LAUGH2_1")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_PAUSE2", {{P("HAPPY2_1")}, {K("LAUGH2_2")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_PAUSE3", {{P("LAUGH1_1")}, {K("LAUGH1_1")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_RELIEF1", {{P("SAD2_2")}, {K("SATIATED1_1")}}, {0, 0}, REST_PANT},
    {"SFX_VOICE_MARIO_RELIEF2", {{P("SAD2_2")}, {K("SATIATED2_1")}}, {0, 0}, REST_PANT},
    /* the inn: a snore, a yawn, waking up */
    {"SFX_VOICE_MARIO_SLEEP1", {NONE, NONE}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_YAWN1", {NONE, {K("SATIATED1_2")}}, {0, 0}, REST_NONE},
    {"SFX_VOICE_MARIO_AWAKE1", {{P("QUESTION1")}, {K("QUESTION1")}}, {0, 0}, REST_NONE},
};
#define MOMENTS (int)(sizeof(kMoments) / sizeof(kMoments[0]))

/* how long a group rests after one of its rows played */
static const int kRest[REST_COUNT] = {0, 45, 30, 720};

/* Luigi with Super Paper Mario linked: its own Luigi clips (the archive's labels) for Mario's moments, taken in
 * turn; a moment not here keeps Mario's pitched clip. The row's rest is kMoments' (these are whole clips, a shout
 * where TTYD's jump is a short "hup"). */
#define L(name) "SE1_P_V_LUIGI_" name
typedef struct SpmClip {
    const char* mario;
    const char* luigi[4];
} SpmClip;
static const SpmClip kSpmLuigi[] = {
    {"SFX_VOICE_MARIO_SURPRISED1", {L("BIKKURI1")}},
    {"SFX_VOICE_MARIO_SURPRISED1_2", {L("BIKKURI1")}},
    {"SFX_VOICE_MARIO_SURPRISED2", {L("PANIC1")}},
    {"SFX_VOICE_MARIO_SURPRISED2_2", {L("PANIC1")}},
    {"SFX_VOICE_MARIO_SURPRISED2_3", {L("BIKKURI1")}},
    {"SFX_VOICE_MARIO_FIND1", {L("BIKKURI1")}},
    {"SFX_VOICE_MARIO_FIND1_2", {L("BIKKURI1")}},
    {"SFX_VOICE_MARIO_FIND1_3", {L("BIKKURI1")}},
    {"SFX_VOICE_MARIO_NOD1", {L("NODS1")}},
    {"SFX_VOICE_MARIO_NOD1_2", {L("NODS2")}},
    {"SFX_VOICE_MARIO_NOD1_3", {L("NODS1")}},
    {"SFX_VOICE_MARIO_NOD1_4", {L("NODS1"), L("NODS2")}},
    {"SFX_VOICE_MARIO_NOD1_5", {L("NODS2")}},
    {"SFX_VOICE_MARIO_NOD1_6", {L("NODS1")}},
    {"SFX_VOICE_MARIO_NO1", {L("NO1")}},
    {"SFX_VOICE_MARIO_NO2", {L("NO2")}},
    {"SFX_VOICE_MARIO_QUESTION1", {L("GIMON1")}},
    {"SFX_VOICE_MARIO_QUESTION1_2", {L("GIMON1")}},
    {"SFX_VOICE_MARIO_THINK1", {L("DOUBTFUL1")}},
    {"SFX_VOICE_MARIO_THINK1_2", {L("DOUBTFUL1")}},
    {"SFX_VOICE_MARIO_HAND_UP1_1", {L("PLEASURE1")}},
    {"SFX_VOICE_MARIO_HAND_UP1_2", {L("HI1")}},
    {"SFX_VOICE_MARIO_HAND_UP1_3", {L("PLEASURE1")}},
    {"SFX_VOICE_MARIO_HAND_UP1_4", {L("PLEASURE1"), L("HI1")}},
    {"SFX_VOICE_MARIO_HAPPY1", {L("PLEASURE1")}},
    {"SFX_VOICE_MARIO_HAPPY2", {L("PLEASURE1")}},
    {"SFX_VOICE_MARIO_FLD_JUMP1", {L("ATTACK1")}},
    {"SFX_VOICE_MARIO_FLD_JUMP2", {L("ATTACK2")}},
    {"SFX_VOICE_MARIO_FLD_JUMP3", {L("ATTACK1")}},
    {"SFX_VOICE_MARIO_FLD_JUMP4", {L("ATTACK2")}},
    {"SFX_VOICE_MARIO_FLD_JUMP5", {L("ATTACK1")}},
    {"SFX_VOICE_MARIO_BATTLE_JUMP1", {L("ATTACK1"), L("ATTACK2")}},
    {"SFX_VOICE_MARIO_POWER1", {L("ATTACK3")}},
    {"SFX_VOICE_MARIO_POWER2", {L("ATTACK4")}},
    {"SFX_VOICE_MARIO_AC1_1", {L("ATTACK1")}},
    {"SFX_VOICE_MARIO_AC1_2", {L("ATTACK2")}},
    {"SFX_VOICE_MARIO_AC1_3", {L("ATTACK3")}},
    {"SFX_VOICE_MARIO_AC1_4", {L("ATTACK4")}},
    {"SFX_VOICE_MARIO_AC1_5", {L("ATTACK1")}},
    {"SFX_VOICE_MARIO_AC2_1", {L("ATTACK2")}},
    {"SFX_VOICE_MARIO_AC2_2", {L("ATTACK3")}},
    {"SFX_VOICE_MARIO_AC2_3", {L("ATTACK4")}},
    {"SFX_VOICE_MARIO_AC2_4", {L("ATTACK1")}},
    {"SFX_VOICE_MARIO_AC2_5", {L("ATTACK2")}},
    {"SFX_VOICE_MARIO_AC3_1", {L("ACRO1")}},
    {"SFX_VOICE_MARIO_AC3_2", {L("ACRO2")}},
    {"SFX_VOICE_MARIO_AC3_3", {L("ACRO3")}},
    {"SFX_VOICE_MARIO_AC3_4", {L("ACRO4")}},
    {"SFX_VOICE_MARIO_AC3_5", {L("ACRO1")}},
    {"SFX_VOICE_MARIO_LAND_DAMAGE1", {L("DAMEGE1")}},
    {"SFX_VOICE_MARIO_LAND_DAMAGE2", {L("DAMEGE2")}},
    {"SFX_VOICE_MARIO_DAMAGED1", {L("DAMEGE1"), L("DAMEGE3")}},
    {"SFX_VOICE_MARIO_DAMAGED2", {L("DAMEGE2")}},
    {"SFX_VOICE_MARIO_DOWN1", {L("DOWN1")}},
    {"SFX_VOICE_MARIO_PAUSE1", {L("ACRO1")}},
    {"SFX_VOICE_MARIO_PAUSE2", {L("PLEASURE1")}},
    {"SFX_VOICE_MARIO_PAUSE3", {L("ACRO2")}},
    {"SFX_VOICE_MARIO_RELIEF1", {L("DANGER1")}},
    {"SFX_VOICE_MARIO_RELIEF2", {L("DANGER1")}},
    {"SFX_VOICE_MARIO_SLEEP1", {L("DOZE1")}},
    {"SFX_VOICE_MARIO_YAWN1", {L("YAWN1")}},
    {"SFX_VOICE_MARIO_AWAKE1", {L("GIMON1")}},
};
#define SPM_CLIPS (int)(sizeof(kSpmLuigi) / sizeof(kSpmLuigi[0]))
/* a clip still playing when his next starts (a Stylish's or the victory pose's, about a second long) fades out over
 * this, under the new one: no hard cut, and no two lines of his heard at full level at once */
#define SPM_HANDOVER_MS 80

/* Each clip's level trim (dB) against the TTYD clips it replaces: measured 11-25 (headless captures of every one of
 * Mario's moments, 2.5 s apart, music and ambience off: Luigi's pitched clip and his Super Paper Mario one, the
 * gated RMS of each, -40 dBFS gate; the target is the power mean of the moments that clip plays for). SPM's "hm?",
 * "no", "hi", nods, yawn and snore were mixed far louder than TTYD's (up to 15 dB), so those are cut; a clip within
 * about 2 dB, and the attack shouts and Stylish cheers (the measure swung both ways across moments, so no boost:
 * the cut only ever lowers), play as they are. Applied as the clip's start volume. */
typedef struct SpmTrim {
    const char* label;
    float db;
} SpmTrim;
static const SpmTrim kSpmTrim[] = {
    {L("ACRO2"), -2.7f},   {L("BIKKURI1"), -6.6f}, {L("DAMEGE2"), -2.8f}, {L("DANGER1"), -9.1f},
    {L("DOUBTFUL1"), -13.4f}, {L("DOWN1"), -5.6f}, {L("DOZE1"), -8.1f},  {L("GIMON1"), -8.3f},
    {L("HI1"), -9.2f},     {L("NO1"), -14.3f},     {L("NO2"), -7.2f},     {L("NODS1"), -6.1f},
    {L("PANIC1"), -3.5f},  {L("YAWN1"), -7.5f},
};

static float spmTrim(const char* label) {
    int k;
    for (k = 0; k < (int)(sizeof(kSpmTrim) / sizeof(kSpmTrim[0])); k++) {
        if (!strcmp(kSpmTrim[k].label, label)) {
            return powf(10.0f, kSpmTrim[k].db / 20.0f);
        }
    }
    return 1.0f;
}

/* The other way: while Peach or Bowser is the pick, Mario plays their part (docs/PLAY_AS.md), and their own
 * clips there are Mario's: the closest of his, or none (Bowser's anger and fire, Peach's humming). */
typedef struct Back {
    const char* own;
    const char* mario;
} Back;
static const Back kBack[PICKS][32] = {
    {
        {P("SURPRISED1_1"), "SFX_VOICE_MARIO_SURPRISED1"},
        {P("SURPRISED1_2"), "SFX_VOICE_MARIO_SURPRISED1_2"},
        {P("SURPRISED1_3"), "SFX_VOICE_MARIO_SURPRISED2_3"},
        {P("SURPRISED2_1"), "SFX_VOICE_MARIO_SURPRISED2"},
        {P("SURPRISED2_2"), "SFX_VOICE_MARIO_SURPRISED2_2"},
        {P("HAPPY1_1"), "SFX_VOICE_MARIO_NOD1_4"},
        {P("HAPPY1_2"), "SFX_VOICE_MARIO_NOD1_2"},
        {P("HAPPY2_1"), "SFX_VOICE_MARIO_HAND_UP1_1"},
        {P("HAPPY2_2"), "SFX_VOICE_MARIO_HAND_UP1_4"},
        {P("LAUGH1_1"), "SFX_VOICE_MARIO_HAPPY2"},
        {P("LAUGH1_2"), "SFX_VOICE_MARIO_HAPPY2"},
        {P("LAUGH2_1"), "SFX_VOICE_MARIO_HAPPY1"},
        {P("LAUGH2_2"), "SFX_VOICE_MARIO_HAPPY1"},
        {P("QUESTION1"), "SFX_VOICE_MARIO_QUESTION1"},
        {P("SAD1_1"), "SFX_VOICE_MARIO_NO1"},
        {P("SAD1_2"), "SFX_VOICE_MARIO_NO2"},
        {P("SAD2_1"), "SFX_VOICE_MARIO_RELIEF1"},
        {P("SAD2_2"), "SFX_VOICE_MARIO_RELIEF2"},
        {P("HAMMING1"), NULL},
        {P("HAMMING2"), NULL},
        {P("HAMMING3"), NULL},
        {NULL, NULL},
    },
    {
        {K("SURPRISED1_1"), "SFX_VOICE_MARIO_SURPRISED1"},
        {K("SURPRISED1_2"), "SFX_VOICE_MARIO_SURPRISED1_2"},
        {K("SURPRISED2_1"), "SFX_VOICE_MARIO_SURPRISED2"},
        {K("SURPRISED2_2"), "SFX_VOICE_MARIO_SURPRISED2_2"},
        {K("HAPPY1_1"), "SFX_VOICE_MARIO_NOD1_4"},
        {K("HAPPY1_2"), "SFX_VOICE_MARIO_NOD1_2"},
        {K("HAPPY2_1"), "SFX_VOICE_MARIO_HAND_UP1_1"},
        {K("HAPPY2_2"), "SFX_VOICE_MARIO_HAND_UP1_4"},
        {K("LAUGH1_1"), "SFX_VOICE_MARIO_HAPPY2"},
        {K("LAUGH1_2"), "SFX_VOICE_MARIO_HAPPY2"},
        {K("LAUGH2_1"), "SFX_VOICE_MARIO_HAPPY1"},
        {K("LAUGH2_2"), "SFX_VOICE_MARIO_HAPPY1"},
        {K("QUESTION1"), "SFX_VOICE_MARIO_QUESTION1"},
        {K("THINK1_1"), "SFX_VOICE_MARIO_THINK1"},
        {K("THINK1_2"), "SFX_VOICE_MARIO_THINK1_2"},
        {K("THINK2_1"), "SFX_VOICE_MARIO_THINK1"},
        {K("THINK2_2"), "SFX_VOICE_MARIO_THINK1_2"},
        {K("SATIATED1_1"), "SFX_VOICE_MARIO_RELIEF1"},
        {K("SATIATED1_2"), "SFX_VOICE_MARIO_RELIEF2"},
        {K("SATIATED2_1"), "SFX_VOICE_MARIO_RELIEF1"},
        {K("SATIATED2_2"), "SFX_VOICE_MARIO_RELIEF2"},
        {K("VEXATIOUS1_1"), "SFX_VOICE_MARIO_NO1"},
        {K("VEXATIOUS1_2"), "SFX_VOICE_MARIO_NO2"},
        {K("VEXATIOUS2_1"), "SFX_VOICE_MARIO_NO1"},
        {K("VEXATIOUS2_2"), "SFX_VOICE_MARIO_NO2"},
        {K("ANGRY1_1"), NULL},
        {K("ANGRY1_2"), NULL},
        {K("ANGRY2_1"), NULL},
        {K("ANGRY2_2"), NULL},
        {NULL, NULL},
    },
};

/* the sound ids (searchPSSFXList's: the release's own table), found once */
static int sReady;
static int sMario[MOMENTS];
static int sClip[PICKS][MOMENTS][4];
static int sBackOwn[PICKS][32];
static int sBackMario[PICKS][32];
/* each row's turn, each group's next frame it may play */
static unsigned char sTurn[MOMENTS];
static unsigned int sRestUntil[REST_COUNT];
/* the battle unit speaking (portPlayAsVoiceUnit): its pick, or -1 for the player's */
static int sUnitChr = -1;
/* Luigi with Super Paper Mario linked: the moment portPlayAsVoice just gave Luigi's pitched clip (-1 none), each
 * moment's kSpmLuigi row (-1 none) and turn, and the clip of his playing now (one voice: a new one stops it) */
static int sSpmPending = -1;
static int sSpmRow[MOMENTS];
static unsigned char sSpmTurn[MOMENTS];
static int sSpmHandle;

static int trace(void) {
    static int sTrace = -1;
    if (sTrace < 0) {
        sTrace = getenv("TTYD_LUIGI_TRACE") != NULL || getenv("TTYD_VOICE_TRACE") != NULL;
    }
    return sTrace;
}

/* a name's id, 0 when the release's table hasn't it (searchPSSFXList's "not found") */
static int find(const char* name) {
    int id;
    if (name == NULL) {
        return 0;
    }
    id = searchPSSFXList(name);
    return id > 0 && !strcmp(portPsndSfxName(id), name) ? id : 0;
}

static void prepare(void) {
    int m, c, k;
    for (m = 0; m < MOMENTS; m++) {
        sMario[m] = find(kMoments[m].mario);
        sSpmRow[m] = -1;
        for (k = 0; k < SPM_CLIPS; k++) {
            if (!strcmp(kSpmLuigi[k].mario, kMoments[m].mario)) {
                sSpmRow[m] = k;
            }
        }
        for (c = 0; c < PICKS; c++) {
            for (k = 0; k < 4; k++) {
                sClip[c][m][k] = find(kMoments[m].clips[c][k]);
            }
        }
    }
    for (c = 0; c < PICKS; c++) {
        for (k = 0; k < 32 && kBack[c][k].own != NULL; k++) {
            sBackOwn[c][k] = find(kBack[c][k].own);
            sBackMario[c][k] = find(kBack[c][k].mario);
        }
    }
    sReady = 1;
}

void portPlayAsVoiceUnit(const void* unit) {
    const BattleUnit* u = (const BattleUnit*)unit;
    sUnitChr = -1;
    if (u == NULL) {
        return;
    }
    if (portBrothersLuigiUnit(unit) || (u->currentKind == UNIT_MARIO && u->alliance == 1)) {
        sUnitChr = PORT_PLAY_AS_LUIGI; /* (Brothers mode's Luigi; a versus battle's Luigi side) */
    } else if (u->currentKind == UNIT_MARIO && portVersusOn()) {
        sUnitChr = PORT_PLAY_AS_MARIO; /* (a versus battle is the brothers', whoever is the pick) */
    }
}

static void say(const char* what, int from, int to) {
    if (trace()) {
        printf("[play-as] voice %s: %s for %s\n", what, to > 0 ? portPsndSfxName(to) : "nothing",
               portPsndSfxName(from));
        fflush(stdout);
    }
}

void portPlayAsVoiceStarted(int asked, int id, const PortVoice* v) {
    static const char* const kPick[] = {"Mario", "Luigi", "Peach", "Bowser"};
    const char* name;
    const char* from;
    int chr;
    if (!trace()) {
        return;
    }
    name = portPsndSfxName(id & 0x1FFF);
    from = asked >= 0 ? portPsndSfxName(asked & 0x1FFF) : "";
    if (strstr(name, "VOICE_") == NULL && strstr(from, "VOICE_") == NULL) {
        return;
    }
    chr = sUnitChr >= 0 ? sUnitChr : portPlayAs();
    printf("[voice] %s for %s (pick %s, pitch %+d, volume %d/256, cut %d)\n", name, from,
           chr >= 0 && chr < 4 ? kPick[chr] : "a pack", v->pitch, v->volume, v->cut);
    fflush(stdout);
}

int portPlayAsVoice(int id, PortVoice* v) {
    const int sid = id & 0x1FFF;
    int chr = sUnitChr >= 0 ? sUnitChr : portPlayAs();
    int c, m, k, n;

    v->pitch = 0;
    v->volume = 256;
    v->cut = 0;
    sSpmPending = -1;
    if (sUnitChr < 0 && sid != 0 && portPlayAsPack() >= 0) {
        /* a character pack's voice (docs/CHARACTER_PACKS.md): its own mapping of Mario's clips to the game's
         * sounds where it has one, else its base's below */
        int to = 0, pitch = 0, volume = 256;
        if (portCharPackVoice(portPlayAsPack(), sid, &to, &pitch, &volume)) {
            say("pack", sid, to);
            if (to == 0) {
                return -1;
            }
            v->pitch = pitch;
            v->volume = volume;
            return (id & ~0x1FFF) | to;
        }
    }
    if (chr == PORT_PLAY_AS_MARIO || sid == 0) {
        return id;
    }
    if (!sReady) {
        prepare();
    }
    if (chr == PORT_PLAY_AS_LUIGI) {
        for (m = 0; m < MOMENTS; m++) {
            if (sMario[m] == sid) {
                sSpmPending = m; /* (portPlayAsVoiceSpm: his Super Paper Mario clip, once effects may play) */
                v->pitch = LUIGI_PITCH;
                v->volume = LUIGI_VOLUME;
                say("Luigi", sid, sid);
                return id;
            }
        }
        return id;
    }
    if (chr != PORT_PLAY_AS_PEACH && chr != PORT_PLAY_AS_BOWSER) {
        return id; /* (no pick of that number: Mario's own) */
    }
    c = chr == PORT_PLAY_AS_PEACH ? PICK_PEACH : PICK_BOWSER;
    for (m = 0; m < MOMENTS; m++) {
        const Moment* mo = &kMoments[m];
        if (sMario[m] != sid) {
            continue;
        }
        for (n = 0; n < 4 && sClip[c][m][n] != 0; n++) {
        }
        if (n == 0) {
            say("none", sid, 0);
            return -1;
        }
        if (mo->rest != REST_NONE) {
            const unsigned int now = gp->retraceCount;
            const int left = (int)(sRestUntil[mo->rest] - now);
            if (left > 0 && left <= kRest[mo->rest]) { /* (more left than a rest: a save state went back) */
                say("resting", sid, 0);
                return -1;
            }
            sRestUntil[mo->rest] = now + (unsigned int)kRest[mo->rest];
        }
        k = sClip[c][m][sTurn[m] % n];
        sTurn[m]++;
        v->cut = mo->cut[c];
        say(c == PICK_PEACH ? "Peach" : "Bowser", sid, k);
        return (id & ~0x1FFF) | k;
    }
    /* their own clips, while Mario plays their part */
    for (k = 0; k < 32 && kBack[c][k].own != NULL; k++) {
        if (sBackOwn[c][k] == sid) {
            say("Mario", sid, sBackMario[c][k]);
            return sBackMario[c][k] != 0 ? (id & ~0x1FFF) | sBackMario[c][k] : -1;
        }
    }
    return id;
}

int portPlayAsVoiceSpm(int id, int vol, int pan) {
    const int m = sSpmPending;
    const SpmClip* row;
    const char* label;
    int n, handle;
    float trim;
    sSpmPending = -1;
    if (m < 0 || m >= MOMENTS || sMario[m] != (id & 0x1FFF) || sSpmRow[m] < 0 || !portSpmSfxReady()) {
        return 0; /* (not Luigi's moment, the sound shuffle made it another sound, or nothing linked) */
    }
    row = &kSpmLuigi[sSpmRow[m]];
    for (n = 0; n < 4 && row->luigi[n] != NULL; n++) {
    }
    if (kMoments[m].rest != REST_NONE) {
        const unsigned int now = gp->retraceCount;
        const int left = (int)(sRestUntil[kMoments[m].rest] - now);
        if (left > 0 && left <= kRest[kMoments[m].rest]) {
            say("resting", id & 0x1FFF, 0);
            return 1;
        }
    }
    label = row->luigi[sSpmTurn[m] % n];
    if (sSpmHandle != 0 && portSpmSfxPlaying(sSpmHandle)) {
        portSpmSfxFadeOut(sSpmHandle, SPM_HANDOVER_MS); /* (one Luigi: his last line fades under the next) */
    }
    trim = spmTrim(label);
    if (vol > 127) {
        vol = 127;
    }
    handle = portSpmSfxPlay(label, (int)(vol * trim + 0.5f), pan > 127 ? 127 : pan, 1.0f);
    if (handle == 0) {
        return 0; /* (a clip that doesn't play: the pitched one) */
    }
    sSpmHandle = handle;
    sSpmTurn[m]++;
    if (kMoments[m].rest != REST_NONE) {
        sRestUntil[kMoments[m].rest] = gp->retraceCount + (unsigned int)kRest[kMoments[m].rest];
    }
    if (trace()) {
        printf("[voice] spm %s for %s (pick Luigi)\n", label, kMoments[m].mario);
        fflush(stdout);
    }
    return 1;
}
