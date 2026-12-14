#ifndef PORT_GLITZ_CAREER_H
#define PORT_GLITZ_CAREER_H

/* The Glitz Pit career (Lab "glitz_career"; port/src/aurora/glitz_career_aurora.c, the Modes tab's
 * port/settings/features/glitz_career.cpp): a fighter of the career's own from the Glitz Pit's 20th place to the
 * champion's belt, then four title defences against remixed fighters, ending with Macho Grubba: about an hour.
 *
 *   - The ladder is the game's roster and battle setups (exhibition_aurora.c's teams: portExhibitionTeamSetup).
 *     Each visit Grubba offers a choice: the next in line, a step-up three places at once (always with one of his
 *     conditions from the game's rule sets, a double purse), a rival's grudge match; each with a crowd request.
 *   - Between matches: the locker room with Grubba and Jolene: one free turn a match (training, a sponsor deal for
 *     the next match, a free rest), the shop, a paid rest, the career record, sparring, leave or retire.
 *   - Fans grow with style, the crowd's requests and win streaks; sponsors sign on at fan counts with badges.
 *   - Mario is the career's own (its own pouch, kept in <user>/glitz_career.bin): the story file is lent out and
 *     back. What comes home to it is bounded: a fifth of each purse as savings, a Life Shroom (the major league),
 *     Super Appeal (the belt), Happy Flower (the Hall of Fame), coins instead of a badge the file holds. The
 *     device's record (<user>/glitz_record.bin) outlives a career: the trophy shelf, the Wardrobe's Glitz Pit
 *     theme. Not online or in a replay.
 * Calls are safe from the settings page's thread (starts and leaves are done on the game's frame). */

#ifdef __cplusplus
extern "C" {
#endif

enum { GLITZ_CAREER_EASY, GLITZ_CAREER_NORMAL, GLITZ_CAREER_HARD };
/* the fighting style picked at the start */
enum { GLITZ_CAREER_STYLE_SLUGGER, GLITZ_CAREER_STYLE_BALANCED, GLITZ_CAREER_STYLE_STRATEGIST };
/* a career over */
enum { GLITZ_CAREER_RUNNING, GLITZ_CAREER_RETIRED, GLITZ_CAREER_HALL };

#define GLITZ_CAREER_RANKS 20    /* the ranking's places: 20th to the champion's seat */
#define GLITZ_CAREER_DEFENCES 4  /* the title defences after the belt, the last Macho Grubba */
#define GLITZ_CAREER_STEPS (GLITZ_CAREER_RANKS + GLITZ_CAREER_DEFENCES)
#define GLITZ_CAREER_PERKS 8

typedef struct PortGlitzCareerInfo {
    int kept;        /* a career is kept (glitz_career.bin) */
    int active;      /* playing it now */
    int step;        /* the next match: 0..GLITZ_CAREER_STEPS-1, GLITZ_CAREER_STEPS when it is complete */
    int rank;        /* the place it holds: 21 (unranked) .. 1 (the champion's) */
    int defences;    /* title defences won */
    int fans, bestFans;
    int wins, losses;
    int perks;       /* sponsors signed */
    int difficulty;  /* GLITZ_CAREER_* */
    int level;       /* the career Mario's */
    unsigned long long ms; /* time played */
    char next[64];   /* the next opponent's name (UTF-8, the disc's), "" none */
    int streak, bestStreak; /* wins in a row */
    int freeTurn;    /* a free turn waits in the locker room */
    int savings;     /* coins to send home when the career is left */
    int sentHome;    /* coins sent home so far */
    int finished;    /* GLITZ_CAREER_RUNNING, _RETIRED, _HALL */
    int style;       /* GLITZ_CAREER_STYLE_*, -1 not picked yet */
    int inLocker;    /* in the locker room now (the Start menu's talk rows) */
    /* the device's record, every career's */
    int recordRank, recordDefences, recordFans, recordCareers, recordBelt, recordHall;
} PortGlitzCareerInfo;

/* The career as it is now (kept or played). 0 when none is kept or played. */
int portGlitzCareerInfo(PortGlitzCareerInfo* out);
/* A new career (fresh 1: the kept one is given up; at the difficulty "glitz_career_difficulty") or the kept one
 * continued (0); 0 and why (English) when it can't now. */
int portGlitzCareerStart(int fresh, const char** why);
/* Back to the room the career began from, the file's own Mario back; the career stays kept. */
void portGlitzCareerLeave(void);
/* Grubba (1) or Jolene (2) talked to at the next free frame in the locker room, as A in front of them does (the
 * Start menu's rows: the mouse doesn't walk). */
void portGlitzCareerTalk(int who);
int portGlitzCareerActive(void);

/* The sponsors: the fans each needs and its badge's name (UTF-8: the disc's once a game is loaded, else
 * English). */
int portGlitzCareerPerkFans(int i);
const char* portGlitzCareerPerkName(int i);

/* The belt has been won on this device (the Wardrobe's Glitz Pit theme). */
int portGlitzCareerBeltEver(void);
/* What the last leave sent home to the file (UTF-8, the menu language: "Glitz Pit career: 40 coins sent home, Life
 * Shroom") and a count that changes with each (0: none yet), for the result card. */
unsigned portGlitzCareerHomeResult(char* out, int size);

/* The game side: maps, hooks, texts (modes_aurora.c at start); what it lends (port/include/port/mode_lending.h) */
void portGlitzCareerInit(void);
int portGlitzCareerLending(void);

#ifdef __cplusplus
}
#endif

#endif
