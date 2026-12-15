#ifndef PORT_REMAKE_MODELS_H
#define PORT_REMAKE_MODELS_H
/* The remake's model tables at run time (data/model/data_model_<family>.elf, its s_model<Family> table), read
 * from the player's own remake files through port/remake_elf.h, never shipped: every model entry's files and its
 * states -> faces -> groups -> animation aliases (a GameCube anim name or the remake's JP action name -> the remake
 * clip). One reader for the remake bridge and the animation code.
 * Layout (GAME_DATA.md "Remake tables: actors"): ModelData 0x98 {+0 key; +8 size w; +0xC size h; +0x78 ModelFile*,
 * +0x80 n; +0x88 State*, +0x90 n}; ModelFile 0x20 {dir, name}; State 0x18 {name, Face*, n}; Face 0x18 {u32 face,
 * Group*, n}; Group 0x18 {u32 file index, Alias*, n}; Alias 0x10 {from, to}. */
#ifdef __cplusplus
extern "C" {
#endif

typedef struct RtModelAlias {
    const char* family; /* "npc" "battle" "player" "gobj" "item" "mobj" */
    const char* key;    /* the model entry's key (JP tribe name, "c_koura", the player's, "ITEM_*") */
    const char* state;  /* the state's name (JP: 通常, ペーパーモード ...) */
    int face;           /* 0 front, 1 back */
    const char* file;   /* the group's model file basename (a model code) */
    const char* from;   /* the GameCube anim / JP action / "*Name" */
    const char* to;     /* the remake clip */
} RtModelAlias;

typedef struct RtModelEntry {
    const char* family;
    const char* key;
    const char* files; /* the ModelFile basenames, space-separated, in order */
    const char* dirs;  /* their folders ("character/pera"), space-separated, same order */
    float sizeW, sizeH;
    int firstAlias, aliasCount; /* its rows in the alias list */
    const char* front; /* the first state's front-face (face 0) group files, space-separated, first use order */
    const char* back;  /* the same for the back face (face 1) */
} RtModelEntry;

/* reads the six families once: from <userDir>/remake_models.tsv when it was made from the same files (their sizes),
 * else from the remake's files, then writes that cache. remakeRoot NULL: the remake folder the port already uses
 * (port/remake_music.h); userDir NULL: no cache. The number of aliases; 0 none (no remake files, or no Zstandard in
 * this build). Again: returns the same. Game thread or one worker, not both at once */
int rtModelsLoad(const char* remakeRoot, const char* userDir);
int rtModelAliasCount(void);
const RtModelAlias* rtModelAliasAt(int i); /* in the tables' order (model_anim_aliases.csv's) */
int rtModelEntryCount(void);
const RtModelEntry* rtModelEntryAt(int i);
const RtModelEntry* rtModelFind(const char* family, const char* key);

#ifdef __cplusplus
}
#endif
#endif
