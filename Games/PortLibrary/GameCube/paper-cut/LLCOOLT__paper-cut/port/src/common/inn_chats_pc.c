/* Partner chats at inns (the Lab "inn_chats"; port/include/port/inn_chats.h; the
 * chats' text is in the lang files).
 *
 * The chats are Paper Cut's own lines, in each partner's voice, about the chapter the story is in
 * (portStatsChapter: from a chapter's start to the next one's, so a chapter's chats also fit the trip back to
 * Rogueport after its boss). A chat names the partners by {1}..{7} (party ids: 1 Goombella, 2 Koops, 3 Bobbery,
 * 4 Yoshi, 5 Flurrie, 6 Vivian, 7 Ms. Mowz), filled with the disc's names; Mario by his name, which the menus'
 * text turns into the Play as pick's (portTrGame). Lines never call Mario "he": the pick may be Peach.
 *
 * Shown as one message of the game's (msgSearch "pc_innchat"), a page a line: the speaker's face (the status
 * bar's partner icon) and name, then up to two lines of text (more pages, each under the face, when it runs on).
 * A normal message: A turns the page, B hurries it, as any other. */
#include "port/inn_chats.h"
#include "port/font_ext.h" /* portTextCharLen */
#include "port/discover.h"
#include "port/labs.h"
#include "port/pm64.h"
#include "port/qol.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/stats.h"
#include "port/statesync.h"
#include "port/tr.h"

#include "driver/msgdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_cmd.h"
#include "icon_ids.h"
#include "port/members.h" /* portIconOwnFace: a named partner's own face */
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "version.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

extern u16 party_icon[8]; /* statuswindow.c: the status bar's partner faces, by party id */

#define CHAT_LINES 6

typedef struct ChatLine {
    int who; /* party id; a Paper Mario 64 partner's: PM64_WHO + his number (port/pm64.h's PM64_PARTNER_*) */
    const char* text;
} ChatLine;

typedef struct Chat {
    int chapter; /* portStatsChapter's: 1-8 */
    int a, b;    /* the two partners (party ids) */
    ChatLine lines[CHAT_LINES];
} Chat;

enum { GOOMBELLA = 1, KOOPS, BOBBERY, YOSHI, FLURRIE, VIVIAN, MOWZ };
#define PM64_WHO 10

/* The script (append only: a chat's place in the list is its "heard" bit in the file beside the save) */
static const Chat kChats[] = {
    /* 0: chapter 1, the night before the castle (or after it) */
    {1, GOOMBELLA, KOOPS,
     {{GOOMBELLA, "{2}, still awake? It's so quiet tonight."},
      {KOOPS, "I can't sleep. That castle on the hill is all I see when I close my eyes."},
      {GOOMBELLA, "Being scared and going anyway is the bravest kind of brave, you know."},
      {KOOPS, "Th-thanks. I'll try to remember that around the next creaky door."},
      {GOOMBELLA, "Deal. Now hush, or we'll wake Mario."}}},
    /* 1-3: chapter 2, the woods and the giant tree */
    {2, GOOMBELLA, KOOPS,
     {{GOOMBELLA, "That giant tree out in the woods... it's older than any book in the professor's library."},
      {KOOPS, "I felt like an ant standing next to it."},
      {GOOMBELLA, "Something tells me we're going inside it."},
      {KOOPS, "Inside a tree. Sure. Nothing about this trip has been normal anyway."}}},
    {2, GOOMBELLA, FLURRIE,
     {{FLURRIE, "Darling, this pillow is a crime. I've slept on softer clouds. Literally."},
      {GOOMBELLA, "You're a wind spirit. Isn't every pillow lumpy to you?"},
      {FLURRIE, "Ha! Clever girl. But I'd trade every pillow for the stage lights again."},
      {GOOMBELLA, "Stick with us. Mario draws a crowd everywhere we go."},
      {FLURRIE, "Then I need my beauty sleep. Good night, dear!"}}},
    {2, KOOPS, FLURRIE,
     {{KOOPS, "Um, {5}? How did you get so... confident?"},
      {FLURRIE, "Years on the stage, sweetie. You pretend until the pretending comes true."},
      {KOOPS, "Pretend to be brave until I am. Huh."},
      {FLURRIE, "And when your knees shake, make it look like a dance step!"},
      {KOOPS, "My knees are very good at shaking. So, lots of dancing."}}},
    /* 4-6: chapter 3, the fighting ring */
    {3, GOOMBELLA, FLURRIE,
     {{GOOMBELLA, "Mario is fighting under a made-up name now. That's going in my notes."},
      {FLURRIE, "Oh, a stage name is all the rage, darling. I adore it."},
      {GOOMBELLA, "The crowd cheered so loud tonight, the walls were shaking."},
      {FLURRIE, "That sound is the sweetest lullaby there is. Mmm... good night."}}},
    {3, KOOPS, YOSHI,
     {{YOSHI, "Hey, {2}! When do I get a turn in the ring? I'm ready right now!"},
      {KOOPS, "You hatched, like, a few days ago. Shouldn't you be napping?"},
      {YOSHI, "Naps are for eggs. I'm a champion in training!"},
      {KOOPS, "Well, champion, you're sleeping on my shell."},
      {YOSHI, "Oh. Heh. It's comfy, though."}}},
    {3, FLURRIE, YOSHI,
     {{FLURRIE, "Little one, you have star quality. The way you strut into that ring!"},
      {YOSHI, "Star quality? Ha! I knew it! ...What does that mean?"},
      {FLURRIE, "It means everyone watches you. So never let them see you sweat."},
      {YOSHI, "Got it. No sweat. Even when I'm totally sweating."},
      {FLURRIE, "Especially then, darling."}}},
    /* 7-9: chapter 4, the gloomy town */
    {4, GOOMBELLA, KOOPS,
     {{GOOMBELLA, "This town gives me the creeps. Nobody even smiles here."},
      {KOOPS, "And that bell... I swear it rang just for us."},
      {GOOMBELLA, "Old towns have old stories. I'd love to study this one. From far away."},
      {KOOPS, "Far away sounds perfect."}}},
    {4, YOSHI, FLURRIE,
     {{YOSHI, "That tower out in the woods? Not scary. Not even a little."},
      {FLURRIE, "Then why are you hiding under my blanket, dear?"},
      {YOSHI, "It's... a strategy. A very smart strategy."},
      {FLURRIE, "Of course it is. Scoot over, little general."}}},
    {4, GOOMBELLA, VIVIAN,
     {{VIVIAN, "{1}... um, thank you for letting me stay. After everything I did..."},
      {GOOMBELLA, "Hey. You helped Mario when nobody else could. That counts for a lot."},
      {VIVIAN, "My sisters never said anything like that to me."},
      {GOOMBELLA, "Then they were wrong. Get some sleep, OK? You're one of us now."},
      {VIVIAN, "One of us... Hee hee. Good night."}}},
    /* 10-12: chapter 5, the sea and the island */
    {5, BOBBERY, KOOPS,
     {{BOBBERY, "Hear that, lad? The waves. Never thought I'd want to hear them again."},
      {KOOPS, "Is it hard? Being back out on the sea?"},
      {BOBBERY, "Aye. But a sailor who hides from the sea is just a fellow in a hat."},
      {KOOPS, "I hide in my shell a lot. Does that count?"},
      {BOBBERY, "Bwahaha! Not if you poke your head out when it matters, lad."}}},
    {5, VIVIAN, FLURRIE,
     {{FLURRIE, "This jungle heat is simply ruining my complexion."},
      {VIVIAN, "I like it. My flames never go out here."},
      {FLURRIE, "Then lend me some shade, my little shadow."},
      {VIVIAN, "Hee hee. I'm a shadow, not a parasol... but OK."}}},
    {5, GOOMBELLA, BOBBERY,
     {{GOOMBELLA, "Pirate treasure, {3}! This is the field trip of my dreams."},
      {BOBBERY, "Treasure, eh? In my day we found more trouble than gold."},
      {GOOMBELLA, "Trouble is kind of our specialty. Mario attracts it."},
      {BOBBERY, "Then we'd have made a fine crew, the lot of us. Rest well, lass."}}},
    /* 13-16: chapter 6, the train */
    {6, GOOMBELLA, MOWZ,
     {{MOWZ, "A train full of rich passengers and their jewels... it's like a dream."},
      {GOOMBELLA, "Don't you dare, {7}. We're taking a break from stealing, remember?"},
      {MOWZ, "Who said anything about stealing, sweetie? I'm only admiring."},
      {GOOMBELLA, "Admire with your hands in your pockets."},
      {MOWZ, "I don't have pockets. Tee hee."}}},
    {6, BOBBERY, YOSHI,
     {{YOSHI, "{3}, why does this bed keep rocking? I'm getting dizzy."},
      {BOBBERY, "That's the rails, lad. A ship rolls far worse."},
      {YOSHI, "Worse?! How did you ever sleep at sea?"},
      {BOBBERY, "One eye open and a song in my head. Give it a try."},
      {YOSHI, "La la la... nope. Still dizzy."}}},
    {6, VIVIAN, KOOPS,
     {{KOOPS, "{6}, did you hear someone walk past the door just now?"},
      {VIVIAN, "Maybe it's a ghost. Hee hee."},
      {KOOPS, "Not funny! Things keep going missing on this train!"},
      {VIVIAN, "Don't worry. If it's a ghost, I'll ask it nicely to go away."},
      {KOOPS, "...Somehow that's scarier."}}},
    {6, FLURRIE, VIVIAN,
     {{FLURRIE, "A dining car, velvet seats, a conductor in a fine hat... my kind of travel!"},
      {VIVIAN, "It's so fancy. I've never been anywhere this nice."},
      {FLURRIE, "Stick with me, darling. We'll make an entrance at every station."},
      {VIVIAN, "Even if I stay in the shadows?"},
      {FLURRIE, "Especially then. Mystery is glamorous!"}}},
    /* 17-20: chapter 7, the snow and the moon */
    {7, FLURRIE, BOBBERY,
     {{FLURRIE, "Oooh, this cold! My clouds are turning to frost."},
      {BOBBERY, "Bah, a little snow is good for you. Puts a spark in your fuse."},
      {FLURRIE, "I don't have a fuse, dear."},
      {BOBBERY, "Then borrow some of my spark. I've plenty left."}}},
    {7, KOOPS, YOSHI,
     {{YOSHI, "The next Crystal Star is on the moon. The MOON, {2}!"},
      {KOOPS, "Th-there's no air up there! Is there? {1} would know..."},
      {YOSHI, "Who needs air? I'll hold my breath the whole way."},
      {KOOPS, "I'll be holding mine too. For very different reasons."}}},
    {7, GOOMBELLA, VIVIAN,
     {{GOOMBELLA, "That general we're looking for sure gets around for an old guy."},
      {VIVIAN, "Maybe he just likes walking. It's peaceful here, with all the snow."},
      {GOOMBELLA, "Peaceful and freezing. Scoot closer, I'm cold."},
      {VIVIAN, "Hee hee. I run a little warm."}}},
    {7, MOWZ, YOSHI,
     {{MOWZ, "Brr. Even my whiskers are frozen."},
      {YOSHI, "Run in circles! That's what I do. Then you're warm!"},
      {MOWZ, "How athletic. I'll just curl up right here instead, sweetie."},
      {YOSHI, "Suit yourself. More snow for me!"}}},
    /* 21-24: chapter 8, the last night before the palace */
    {8, GOOMBELLA, KOOPS,
     {{GOOMBELLA, "Remember our first night at an inn, way back at the start?"},
      {KOOPS, "I was shaking so much the bed rattled."},
      {GOOMBELLA, "And now look at you, about to walk into the scariest place we've ever seen."},
      {KOOPS, "Still shaking. But I'm going in anyway."},
      {GOOMBELLA, "That's my brave Koopa."}}},
    {8, VIVIAN, BOBBERY,
     {{VIVIAN, "My sisters might be in there... I don't know what I'll say to them."},
      {BOBBERY, "Say what's true, lass. Folks can surprise you when you do."},
      {VIVIAN, "And if they don't listen?"},
      {BOBBERY, "Then you'll still have us. That's a promise from an old sailor."}}},
    {8, YOSHI, FLURRIE,
     {{YOSHI, "We're gonna save Princess Peach, right? Like, for real?"},
      {FLURRIE, "Of course, darling. Every great show ends with a rescue."},
      {YOSHI, "And then a party?"},
      {FLURRIE, "Then a party. With cake. I insist."}}},
    {8, MOWZ, FLURRIE,
     {{MOWZ, "So, after all this... what will you do, {5}?"},
      {FLURRIE, "Return to the stage, of course. And you, my dear thief?"},
      {MOWZ, "Oh, there are always more treasures. Maybe I'll steal a curtain call."},
      {FLURRIE, "Ha! Come to my theater. I'll save you the best seat."},
      {MOWZ, "I'll take it, whether you save it or not."}}},
};
#define CHAT_COUNT ((int)(sizeof(kChats) / sizeof(kChats[0])))
_Static_assert(sizeof(kChats) / sizeof(kChats[0]) <= 48, "a heard bit a chat (portInnChatHeard: 64; the reunions' from 48)");

/* Paper Mario 64 partner reunions (the setting "pm64_reunions", on by default; Experimental "pm64_reunions"): with
 * the Paper Mario 64 partners in play (portPm64PartnersActive: the player's own ROM linked), a PM64 partner who has
 * joined and the TTYD partner whose place he takes (his host) meet at the first inn Mario sleeps at once both are
 * there, any chapter: a reunion plays before the chapter's chats, every time one is waiting, once a file. Paper
 * Cut's own lines; {A}..{H} are the PM64 partners' names, read from the player's ROM on the device (A Goombario,
 * B Kooper, C Bombette, D Parakarry, E Watt, F Sushie, G Lakilester, H Bow). Their heard bits are REUNION_BIT and
 * on (append only). */
#define REUNION_BIT 48
static const Chat kReunions[] = {
    /* 0: Goombario and Goombella */
    {0, PM64_WHO + PM64_PARTNER_GOOMBARIO, GOOMBELLA,
     {{PM64_WHO + PM64_PARTNER_GOOMBARIO, "{1}! Mario says you know every enemy by heart. So do I!"},
      {GOOMBELLA, "So you're {A}, the Tattler before me. I've read all about you."},
      {PM64_WHO + PM64_PARTNER_GOOMBARIO, "Ha! Then let's settle it. Tomorrow, whoever Tattles more enemies wins."},
      {GOOMBELLA, "You're on. The loser carries the notebooks."},
      {PM64_WHO + PM64_PARTNER_GOOMBARIO, "Deal. ...Is Mario snoring?"}}},
    /* 1: Kooper and Koops */
    {0, PM64_WHO + PM64_PARTNER_KOOPER, KOOPS,
     {{PM64_WHO + PM64_PARTNER_KOOPER, "So you're {2}. Mario said there was another Koopa with a shell toss."},
      {KOOPS, "Th-that's me. And you're {B}, the one who went all the way to Bowser's castle?"},
      {PM64_WHO + PM64_PARTNER_KOOPER, "Sure was. My knees shook the whole way, if you want the truth."},
      {KOOPS, "Yours too? I thought I was the only one."},
      {PM64_WHO + PM64_PARTNER_KOOPER, "Every Koopa's knees shake. The brave ones keep walking. Sleep well, partner."}}},
    /* 2: Bombette and Bobbery */
    {0, PM64_WHO + PM64_PARTNER_BOMBETTE, BOBBERY,
     {{PM64_WHO + PM64_PARTNER_BOMBETTE, "Mr. {3}? Is it true you sailed across the whole sea?"},
      {BOBBERY, "Aye, lass, more than once. And who might you be?"},
      {PM64_WHO + PM64_PARTNER_BOMBETTE, "{C}! I once blew a hole in a fortress wall to help Mario."},
      {BOBBERY, "Bwahaha! A Bob-omb after my own fuse. You remind me of someone dear."},
      {PM64_WHO + PM64_PARTNER_BOMBETTE, "Then tell me about her tomorrow. I'll listen to every word."}}},
    /* 3: Bow and Vivian */
    {0, PM64_WHO + PM64_PARTNER_BOW, VIVIAN,
     {{PM64_WHO + PM64_PARTNER_BOW, "So. You're the shadow who follows Mario around now. {6}, is it?"},
      {VIVIAN, "Um, yes. And you're {H}, the Boo from the big mansion..."},
      {PM64_WHO + PM64_PARTNER_BOW, "Lady {H}, if you please. Still, ghosts and shadows should stick together."},
      {VIVIAN, "Hee hee. Do you hide Mario too, when things get scary?"},
      {PM64_WHO + PM64_PARTNER_BOW, "Constantly. Our hero would be lost without us. Good night, dear."}}},
};
#define REUNION_COUNT ((int)(sizeof(kReunions) / sizeof(kReunions[0])))
_Static_assert(48 + sizeof(kReunions) / sizeof(kReunions[0]) <= 64, "a heard bit a reunion");

int portInnReunionCount(void) {
    return REUNION_COUNT;
}

int portInnChatCount(void) {
    return CHAT_COUNT;
}

/* --- the message ----------------------------------------------------------------------------------------------- */

#define TEXT_COLS 30 /* a line of the speech window, as the game's own (battlex_aurora.c's SPEECH_COLS) */
#define PAGE_LINES 2 /* under the face and name */
#define STAR_COLS 2  /* the next-page star at the window's bottom right (battlex_aurora.c's gameLayout alike) */

static char sMsg[8192];
static size_t sLen;

static void put(const char* s, size_t n) {
    if (sLen + n + 1 < sizeof(sMsg)) {
        memcpy(sMsg + sLen, s, n);
        sLen += n;
        sMsg[sLen] = '\0';
    }
}

static void puts_(const char* s) {
    put(s, strlen(s));
}

static int jp(void) {
#if VERSION == VERSION_JP
    return 1;
#else
    return 0;
#endif
}

/* the disc's name for a partner, in the game's encoding (Yoshi: the name he was given) */
static const char* partnerName(int who) {
    static const char* const kTags[8] = {"", "name_party0", "name_party1", "name_party2", "",
                                         "name_party4", "name_party5", "name_party6"};
    const char* name;
    if (who > PM64_WHO) {
        name = portPm64PartnerGameName(who - PM64_WHO); /* (the player's ROM's name for him, the game's encoding) */
        return name != NULL ? name : "";
    }
    if (who == YOSHI) {
        name = pouchGetYoshiName();
        if (name != NULL && name[0] != '\0') {
            return name;
        }
        name = msgSearch("name_party3");
    } else {
        name = who >= 1 && who <= 7 ? msgSearch(kTags[who]) : NULL;
    }
    return name != NULL ? name : "";
}

/* the partner's face on the status bar (Yoshi's in his colour): the speaker's own, never the Paper Mario 64
   partner, Pixl or Luigi's partner worn in her place (PORT_ICON_OWN_FACE, port/members.h) */
static int partnerIcon(int who) {
    if (who == YOSHI) {
        int color = pouchGetPartyColor(PARTNER_YOSHI);
        if (color < 0 || color > 6) {
            color = 6;
        }
        return (int)portIconOwnFace(party_icon[YOSHI] + color);
    }
    return (int)portIconOwnFace(party_icon[who >= 1 && who <= 7 ? who : 1]);
}

/* a page's first line: the face and the name, on every page of the line, so the name stands in one place from
 * page to page (a second page without the face had it a face's width further left). The icon's offset is up from
 * the line's foot (msgdrv.c draws icons with y up): 30 sets it beside the name. The line break is inside the colour:
 * the window drops a "\n" right after a tag. */
static int sReunion; /* the chat playing is a reunion (its faces: reunionIcon) */

/* a reunion's faces: the party menu's partner icons (ICON_155..., by party id), the PM64 partner's drawn as his face
 * from the ROM while his line shows (portPm64IconFace, as the battle's partner list draws a PM64 row), so each speaker
 * has his own face whoever is worn now (a host's status bar face shows the PM64 partner in his place) */
static int reunionIcon(int who) {
    static const int kMenu[8] = {ICON_155, ICON_155, ICON_156, ICON_157, ICON_158, ICON_15F, ICON_160, ICON_161};
    const int host = who > PM64_WHO ? portPm64PartnerHost(who - PM64_WHO) : who;
    portPm64IconFace(who > PM64_WHO ? who - PM64_WHO : 0);
    /* (a TTYD speaker: her own, whatever is worn in her place, PORT_ICON_OWN_FACE) */
    return who > PM64_WHO ? kMenu[host >= 1 && host <= 7 ? host : 1] : (int)portIconOwnFace(kMenu[host >= 1 && host <= 7 ? host : 1]);
}

static void header(int who) {
    char buf[160];
    snprintf(buf, sizeof(buf), "<icon %d 0.55 0 30 4>", sReunion ? reunionIcon(who) : partnerIcon(who));
    puts_(buf);
    snprintf(buf, sizeof(buf), "<col 1c4fa8ff>%s\n</col>", partnerName(who));
    puts_(buf);
}

/* one unit of text in the game's encoding: a word (to a space), or on the JP release a run of full-width letters
 * (to a full-width space); its bytes and columns */
static size_t unit(const char* s, int* cols) {
    size_t n = 0;
    *cols = 0;
    while (s[n] != '\0') {
        const unsigned char c = (unsigned char)s[n];
        if (c == ' ') {
            break;
        }
        if (portTextCharLen(s + n) == 2) { /* (a Shift-JIS letter, or one of Paper Cut's own: font_ext.h) */
            const int wide = portTextCharWide(s + n);
            if (jp() && c == 0x81 && (unsigned char)s[n + 1] == 0x40) {
                break; /* a full-width space */
            }
            if (!jp() && wide && n > 0) {
                break; /* (Chinese, written without spaces: a line may break before any of its letters) */
            }
            n += 2;
            *cols += wide ? 2 : 1;
            if (!jp() && wide) {
                break;
            }
            continue;
        }
        n++;
        *cols += 1;
    }
    return n;
}

/* a speaker's line, a message of its own: pages of PAGE_LINES lines under the header. A page ends where a
 * sentence does when the rest needs another page, and the line's last page is never a word or two (a playtest
 * still: "clouds. Literally." alone on a page after "...I've slept on softer"): its break moves back a word at a
 * time until the tail is a fair line (12 columns or more), as battlex_aurora.c's speech pages do */
#define SPEECH_WORDS 160
#define TAIL_COLS 12

typedef struct Word {
    const char* s;
    size_t n;
    int cols;
    int spaced; /* (a space before it: none inside a run of Chinese letters) */
} Word;

static Word sWords[SPEECH_WORDS];

/* the word ends a sentence: ". ! ?" (a closing quote after one too), or the full-width ones */
static int sentenceEnd(const Word* w) {
    const unsigned char* e = (const unsigned char*)w->s + w->n;
    if (w->n >= 2 && portTextCharLen(w->s + w->n - 2) == 2 && e[-2] == 0x81 &&
        (e[-1] == 0x42 || e[-1] == 0x48 || e[-1] == 0x49)) {
        return 1; /* (Shift-JIS) */
    }
    if (w->n >= 2 && (e[-1] == '"' || e[-1] == '\'' || e[-1] == ')')) {
        e--;
    }
    return e[-1] == '.' || e[-1] == '!' || e[-1] == '?';
}

/* words [from, to) laid on one page: its lines, or PAGE_LINES + 1 when they don't fit; *lastCols the last line's */
static int pageLines(int from, int to, int* lastCols) {
    int line = 0, lines = 1, i;
    for (i = from; i < to; i++) {
        const int gap = line > 0 && sWords[i].spaced ? (jp() ? 2 : 1) : 0;
        const int room = lines >= PAGE_LINES ? TEXT_COLS - STAR_COLS : TEXT_COLS;
        if (line > 0 && line + gap + sWords[i].cols > room) {
            if (++lines > PAGE_LINES) {
                return PAGE_LINES + 1;
            }
            line = sWords[i].cols;
        } else {
            line += gap + sWords[i].cols;
        }
    }
    if (lastCols != NULL) {
        *lastCols = line;
    }
    return lines;
}

/* words [from, to) as one page's text (the window wraps nothing itself: each line's break put here) */
static void putPage(int from, int to) {
    int line = 0, lines = 1, i;
    for (i = from; i < to; i++) {
        const int gap = line > 0 && sWords[i].spaced ? (jp() ? 2 : 1) : 0;
        const int room = lines >= PAGE_LINES ? TEXT_COLS - STAR_COLS : TEXT_COLS;
        if (line > 0 && line + gap + sWords[i].cols > room) {
            puts_("\n");
            lines++;
            line = 0;
        } else if (gap > 0) {
            puts_(jp() ? "\x81\x40" : " ");
            line += gap;
        }
        put(sWords[i].s, sWords[i].n);
        line += sWords[i].cols;
    }
}

static void speech(int who, const char* text) {
    int count = 0, spaced = 0, from = 0;
    header(who);
    while (*text != '\0' && count < SPEECH_WORDS) {
        if (*text == ' ') {
            text++;
            spaced = 1;
            continue;
        }
        if (jp() && (unsigned char)text[0] == 0x81 && (unsigned char)text[1] == 0x40) {
            text += 2;
            spaced = 1;
            continue;
        }
        sWords[count].s = text;
        sWords[count].n = unit(text, &sWords[count].cols);
        sWords[count].spaced = spaced;
        text += sWords[count].n;
        spaced = 0;
        count++;
    }
    while (from < count) {
        int to = from + 1, i, tail = 0;
        while (to < count && pageLines(from, to + 1, NULL) <= PAGE_LINES) {
            to++; /* (the most words this page holds: at least one, however long) */
        }
        if (to < count) {
            /* more pages: the last sentence end on this page, if any */
            for (i = to; i > from + 1; i--) {
                if (sentenceEnd(&sWords[i - 1])) {
                    break;
                }
            }
            if (i > from + 1) {
                to = i;
            }
            /* the rest a word or two on a last page of its own: words carried down until it's a fair line */
            while (to - from > 1 && pageLines(to, count, &tail) == 1 && tail < TAIL_COLS &&
                   pageLines(to - 1, count, NULL) <= PAGE_LINES) {
                to--;
            }
        }
        if (from > 0) {
            puts_("\n<k>\n<p>\n");
            header(who);
        }
        putPage(from, to);
        from = to;
    }
}

/* text (the game's encoding) with {1}..{7} as the partners' names */
static void fill(const char* text, char* out, size_t size) {
    size_t n = 0;
    while (*text != '\0' && n + 1 < size) {
        if (text[0] == '{' && ((text[1] >= '1' && text[1] <= '7') || (text[1] >= 'A' && text[1] <= 'H')) &&
            text[2] == '}') {
            const char* name = partnerName(text[1] <= '7' ? text[1] - '0' : PM64_WHO + 1 + (text[1] - 'A'));
            const size_t len = strlen(name);
            if (n + len + 1 < size) {
                memcpy(out + n, name, len);
                n += len;
            }
            text += 3;
            continue;
        }
        out[n++] = *text++;
    }
    out[n] = '\0';
}

static int sChat = -1, sLine; /* the chat playing (kChats', or REUNION_BIT + a reunion's) and its line shown */
static char sTag[16];

/* the chat's line i as the message, or 0 past its last; the message's tag ("pc_innchat<i>") */
static const Chat* playing(void) {
    if (sChat >= REUNION_BIT && sChat < REUNION_BIT + REUNION_COUNT) {
        return &kReunions[sChat - REUNION_BIT];
    }
    return sChat >= 0 && sChat < CHAT_COUNT ? &kChats[sChat] : NULL;
}

static const char* compose(int i) {
    const Chat* c = playing();
    char text[1024];
    sReunion = sChat >= REUNION_BIT;
    if (c == NULL || i >= CHAT_LINES || c->lines[i].text == NULL) {
        sLen = 0;
        if (sReunion) {
            portPm64IconFace(0);
        }
        sReunion = 0;
        return NULL;
    }
    sLen = 0;
    sMsg[0] = '\0';
    fill(portTrGame(c->lines[i].text), text, sizeof(text));
    speech(c->lines[i].who, text);
    puts_("\n<k>");
    snprintf(sTag, sizeof(sTag), "pc_innchat%d", i);
    if (getenv("TTYD_INN_CHAT") != NULL) {
        printf("[inn-chat] line %d: %s\n", i, sMsg);
        fflush(stdout);
    }
    return sTag;
}

const char* portInnChatMsg(const char* tag) {
    if (tag == NULL || strncmp(tag, "pc_innchat", 10) != 0 || sLen == 0 || strcmp(tag, sTag) != 0) {
        return NULL;
    }
    return sMsg;
}

int portInnChatShowing(const char* msg) {
    const char* nl;
    if (msg == NULL || sLen == 0 || sChat < 0) {
        return 0;
    }
    if (msg == sMsg) {
        return 1;
    }
    /* (a copy, Play as's name put in: the same header, the speaker's face and name, up to its line break) */
    nl = strchr(sMsg, '\n');
    return nl != NULL && strncmp(msg, sMsg, (size_t)(nl - sMsg) + 1) == 0;
}

/* --- which chat, if any --------------------------------------------------------------------------------------- */

/* Paper Cut's own coin toss: never the game's random numbers */
static unsigned toss(void) {
    static unsigned s;
    if (s == 0) {
        s = (unsigned)time(NULL) * 2654435761u | 1u;
    }
    s ^= s << 13;
    s ^= s >> 17;
    s ^= s << 5;
    return s;
}

static int fits(const Chat* c, int chapter) {
    return c->chapter == chapter && partyChkJoin((PartyId)c->a) && partyChkJoin((PartyId)c->b);
}

static void logf_(const char* test, const char* fmt, int a, int b, int c) {
    if (test != NULL) {
        printf("[inn-chat] ");
        printf(fmt, a, b, c);
        printf("\n");
        fflush(stdout);
    }
}

int portInnReunionsOn(void) {
    static int* sKey;
    if (sKey == NULL) {
        sKey = portSettingsDeclare("pm64_reunions", 1, 0, 1);
    }
    return portLabOn("pm64_reunions") && sKey != NULL && *sKey != 0 && portPm64PartnersActive();
}

/* the PM64 partner and his host have both joined */
static int reunionFits(const Chat* c) {
    const int p = c->a - PM64_WHO;
    return portPm64PartnerAvailable(p) && partyChkJoin((PartyId)c->b) && portPm64PartnerHost(p) == c->b;
}

/* the reunion to play now (REUNION_BIT + its number), or -1: the first unheard one that fits, every time */
static int pickReunion(const char* test) {
    int i;
    if (!portInnReunionsOn()) {
        return -1;
    }
    portDiscoverReady("pm64_reunions");
    if (test != NULL && test[0] == 'r' && test[1] >= '0' && test[1] <= '9') {
        i = atoi(test + 1); /* (a test's "r<n>": that reunion, whoever has joined) */
        return i >= 0 && i < REUNION_COUNT ? REUNION_BIT + i : -1;
    }
    for (i = 0; i < REUNION_COUNT; i++) {
        if (reunionFits(&kReunions[i]) && !portInnChatHeard(REUNION_BIT + i, 0)) {
            return REUNION_BIT + i;
        }
    }
    return -1;
}

/* the chat to play now, or -1 */
static int pick(void) {
    const char* test = getenv("TTYD_INN_CHAT");
    const int chapter = portStatsChapter(swStoryPeek());
    int i, fitting = 0, choice = -1;
    if (portStateSyncOn() || portReplayActive()) {
        logf_(test, "none: online or a replay", 0, 0, 0);
        return -1;
    }
    if (test != NULL && strcmp(test, "never") == 0) {
        logf_(test, "none: never", 0, 0, 0);
        return -1;
    }
    {
        const int r = pickReunion(test);
        if (r >= 0) {
            return r;
        }
    }
    if (!portLabOn("inn_chats")) {
        logf_(test, "none: the Lab is off", 0, 0, 0);
        return -1;
    }
    if (test != NULL && test[0] >= '0' && test[0] <= '9') {
        i = atoi(test);
        return i >= 0 && i < CHAT_COUNT ? i : -1;
    }
    for (i = 0; i < CHAT_COUNT; i++) {
        if (fits(&kChats[i], chapter) && !portInnChatHeard(i, 0)) {
            fitting++;
            /* each of the fitting ones as likely (one pass: keep the n-th with a chance of 1 in n); a test's
             * "always": the first */
            if (choice < 0 || (test == NULL && toss() % (unsigned)fitting == 0)) {
                choice = i;
            }
        }
    }
    if (choice < 0) {
        logf_(test, "none: no unheard chat for chapter %d with these partners", chapter, 0, 0);
        return -1;
    }
    if ((test == NULL || strcmp(test, "always") != 0) && toss() % 2 != 0) {
        logf_(test, "none: not this time (chapter %d, %d to hear)", chapter, fitting, 0);
        return -1;
    }
    return choice;
}

int portEvtInnChat(struct EventEntry* event, int isFirstCall) {
    const int i = pick();
    (void)isFirstCall;
    if (i < 0) {
        evtSetValue(event, event->args[0], 0);
        return EVT_RETURN_DONE;
    }
    portInnChatHeard(i, 1);
    sChat = i;
    if (getenv("TTYD_INN_CHAT") != NULL) {
        if (i >= REUNION_BIT) {
            printf("[inn-chat] reunion %d: Paper Mario 64 partner %d and partner %d\n", i - REUNION_BIT,
                   playing()->a - PM64_WHO, playing()->b);
        } else {
            printf("[inn-chat] played %d: chapter %d, partners %d and %d\n", i, kChats[i].chapter, kChats[i].a,
                   kChats[i].b);
        }
        fflush(stdout);
    }
    sLine = 0;
    evtSetValue(event, event->args[0], (EvtWord)(intptr_t)compose(0));
    return EVT_RETURN_DONE;
}

int portEvtInnChatNext(struct EventEntry* event, int isFirstCall) {
    const char* tag;
    (void)isFirstCall;
    tag = sChat >= 0 ? compose(++sLine) : NULL;
    if (tag == NULL) {
        sChat = -1;
    }
    evtSetValue(event, event->args[0], (EvtWord)(intptr_t)tag);
    return EVT_RETURN_DONE;
}
