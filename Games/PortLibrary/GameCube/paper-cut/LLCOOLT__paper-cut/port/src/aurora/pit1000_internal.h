/* The Pit of 1000's own files' shared parts (port/src/aurora/pit1000_*.c; port/include/port/pit1000.h,
 * docs/PIT_OF_1000.md) */
#ifndef PIT1000_INTERNAL_H
#define PIT1000_INTERNAL_H

#include "port/pit1000.h"
#include "mario/mario_pouch.h"

/* The run as kept in pit1000_run.bin (pit1000_save_aurora.c): written every 10 floors, read to continue */
#define PIT1000_SAVE_MAGIC 0x50313031u /* "P101" */
#define PIT1000_SAVE_VERSION 1
typedef struct Pit1000Save {
    unsigned magic, version, size; /* size: sizeof(Pit1000Save) (another build's layout is refused) */
    unsigned seed;
    int start;                     /* the floor the run began on */
    int next;                      /* the floor to play next */
    int deepest;                   /* the deepest floor reached so far */
    unsigned long long ms;         /* time played so far */
    unsigned char worn[8];         /* the Paper Mario 64 partners worn in the run (portPm64WornGet's) */
    PouchData pouch;               /* the run's pouch */
} Pit1000Save;

/* pit1000_save_aurora.c */
void pit1000SaveInit(void); /* the history's lock, at start */
int pit1000SaveWrite(const Pit1000Save* s);
int pit1000SaveRead(Pit1000Save* s); /* 1: a valid one */
void pit1000SaveRemove(void);
void pit1000HistoryWrite(const PortPit1000Run* r);

/* pit1000_rules_aurora.c: the rule layers and the floor-100 card */
void pit1000RulesInit(void);       /* the battle hook, at start */
void pit1000RulesApply(int floor, int chapter); /* the floor's scaling and rules, as it begins */
void pit1000RulesClear(void);      /* the run over: the player's own again */
void pit1000RulesArm(void);        /* the floor's battle about to start: its starting statuses at its first act */
/* the floor's scaling (the depth's and the rules'), in percent; chapter: the depth the floor's enemy set stands
   for (0..9; the Pit's deepest sets 9) */
void pit1000ScaleFor(int floor, int chapter, int* hpPercent, int* attackPercent);
/* the card a floor that brings a rule shows: opened (1) when floor brings one; up while shown; each frame */
int pit1000CardOpen(int floor);
int pit1000CardUp(void);
void pit1000CardClose(void);
void pit1000CardFrame(void);

#endif
