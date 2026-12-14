// Imports the game from the player's own dump on the device (importer.c; GameImport.m drives it for the launcher): an NSP, NSZ, XCI or XCZ and their
// prod.keys in, the game folder's exefs/ and romfs/ out. The launcher runs it off the main thread and shows `job`.
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct ImportJob {
    // progress, read by the launcher while the import runs
    volatile int64_t done, total;  // bytes through the current phase
    volatile const char *phase;    // what it is doing, for the status line
    volatile bool cancel;          // set to stop early (the import then fails with "cancelled")
    char error[512];               // why it failed, for the player
    // checks the exefs it just wrote (the build of the game) before the long RomFS part; false refuses it, with why
    bool (*check_exefs)(const char *exefs_dir, char *why, size_t why_size);
    bool has_update;               // an update was among the files (known once check_exefs is called)
    bool did_game;                 // out_dir/romfs and out_dir/exefs were written (the base game, or the game with its update)
    int dlc;                       // add-ons written, each to out_dir/aoc/<index>
    // the base game imported earlier, which an update picked alone goes onto: its RomFS folder and the romfs.base written beside it then (NULL: none)
    const char *base_romfs, *base_meta;
    // the title this app runs (the program NCA picked from the container must have it) and its name, for the messages
    uint64_t title_id;
    const char *game_name;
} ImportJob;


// True when the name looks like a game dump the importer reads (.nsp .nsz .xci .xcz, any case).
bool import_is_game_file(const char *name);
// Extracts what is in `paths`, in any combination (the base game, its update, its DLC), with the keys in `keys_path` into out_dir/exefs and
// out_dir/romfs, the DLC into out_dir/aoc/<index>. A base game without an update also leaves out_dir/romfs.base, its file table, which lets the update be
// put on it later without the dump. Returns false with job->error set.
bool import_game(const char *const *paths, int npaths, const char *keys_path, const char *out_dir, ImportJob *job);
