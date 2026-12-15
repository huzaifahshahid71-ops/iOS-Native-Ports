/**
 *    Name:        make_apk.h
 *    Description: Sunset Riders APK's work, for its command line and its window alike: the APK from its inputs,
 *                 their defaults, and what the window shows of each
 *    Version:     0.2.0
 *    Created:     10-12-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Paths are as the C library's fopen takes them (on Windows, in the system's code page).
 */
#ifndef SSRIDERS_APK_MAKE_APK_H
#define SSRIDERS_APK_MAKE_APK_H

#include <stddef.h>
#include <stdio.h>

#define APK_PATH_SIZE    1100
#define APK_FILE         "Sunset Riders Most Wanted Edition.apk"
#define APK_OWN_ICON     "icon.jpg"         /* the player's own icon, taken when it is beside the tool */
#define APK_OWN_BANNER   "banner.jpg"       /* the player's own TV banner, taken when it is beside the tool */
#define APK_BASE_FOLDER  "android"
#define APK_BASE_FILE    "ssriders-base.apk"
#define APK_ARCADE_FILE  "Sunset Riders Arcade.apk"    /* (Sunset Riders Arcade's, beside Sunset Riders Most Wanted Edition's) */
#define APK_ARCADE_BASE_FILE "ssriders-arcade-base.apk"
#define APK_ICON_MOST    2048    /* the icon's and the banner's most pixels a side: the launcher draws them from memory */

/* What the APK is made of, and where it goes */
typedef struct
{
	char rom[APK_PATH_SIZE];     /* the arcade ROM set: ssriders.zip, or a folder of its files */
	char icon[APK_PATH_SIZE];    /* the launcher's icon, a square PNG or JPEG of the player's; "" the game's own */
	char banner[APK_PATH_SIZE];  /* the TV's banner (Android TV, Google TV), a PNG or JPEG of the player's wider than
	                                tall, shown as 16:9; "" the game's own */
	char base[APK_PATH_SIZE];    /* Sunset Riders' Android build: ssriders-base.apk, without the assets or a signature;
	                                Sunset Riders Arcade's, ssriders-arcade-base.apk, beside it */
	char out[APK_PATH_SIZE];     /* Sunset Riders Most Wanted Edition's APK to write; Sunset Riders Arcade's beside it */
} apk_inputs;

/* How making it went */
typedef struct
{
	char what[80];                       /* what failed */
	char detail[APK_PATH_SIZE + 128];    /* what it failed on (a file, or what the part that failed tells), or "" */
	size_t size;                         /* the APK's bytes, when it is written */
	int key_made;                        /* the signing key was made for it (else it was kept from before) */
} apk_outcome;

/* Told the step making the APK is at, a name of its own ("taking the assets out of the ROM set") */
typedef void (*apk_step)(void *context, const char *step);

/* A file dropped on the tool, taken by what it is: an .apk the game's Android build, a .png or .jpg the
   icon (the TV's banner if it is wider than tall), anything else the ROM set (ssriders.zip, or a folder of its
   files) */
void apk_take_dropped(apk_inputs *inputs, const char *path);

/* The inputs not given, beside the tool (in the folder 'here', with its separator): ssriders.zip,
   android/ssriders-base.apk, Sunset Riders Most Wanted Edition.apk, and the player's icon.jpg and banner.jpg when they are there (else the
   game's own) */
void apk_defaults(apk_inputs *inputs, const char *here);

/* The APKs, Sunset Riders Most Wanted Edition's and Sunset Riders Arcade's: true when both are written. Each step's lines go to 'log' (the command line's) unless it is NULL;
   'step' (or NULL) is told each step as it starts. What failed is in 'outcome' */
int make_apk(const apk_inputs *inputs, FILE *log, apk_step step, void *context, apk_outcome *outcome);

/* The folder of a path, with its separator: "" for a bare name */
void apk_folder_of(const char *path, char *folder, size_t size);

/* What the window shows of each input: NULL when it is good, else what is wrong with it ("not found") */
const char *apk_icon_problem(const char *path);
const char *apk_banner_problem(const char *path);
const char *apk_base_problem(const char *path);
int apk_base_takes_icon(const char *path);    /* the build has the entries an icon of the player's goes in */
int apk_base_takes_banner(const char *path);  /* ... and a TV banner of the player's */
int apk_file_exists(const char *path);
int apk_folder_exists(const char *path);

#endif
