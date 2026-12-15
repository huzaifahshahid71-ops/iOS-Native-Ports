/* Paper Cut's own hooks in the headless build (no mods there: port/mods is Aurora's). A few game files define
 * PORT_HEADLESS_HOOKS before include/port_hook.h, so their hookable functions get the generated dispatchers
 * (port/include/port/hooks/<file>.inc) here too, and a feature in port/src/common that hooks them
 * (portModHostAddHook) runs headless as it does on Aurora: Luigi's partners' field jobs and moves
 * (luigi_partners_pc.c and the friends' files) and the host jobs (host_jobs_pc.c). A slot whose file isn't one of
 * those has no dispatcher here: its hook is refused, said once. */
#include "port/hook_list.h"
#include "port/hook_slot.h"
#include "port/mod_host.h"

#include <stdio.h>

PortHookSlot portHookSlots[PORT_HOOK_COUNT];

/* the files with PORT_HEADLESS_HOOKS (their dispatchers' bodies) */
void portHookInit_src_mario_mariost(void);
void portHookInit_src_driver_npcdrv(void);
void portHookInit_src_party_party_bomhei(void);
void portHookInit_src_party_party_vivian(void);
void portHookInit_src_party_party_nokonoko(void);
void portHookInit_src_party_party_cloud(void);
void portHookInit_src_battle_battle_damage(void);

static void hooksInit(void) {
    static int sDone;
    if (sDone) {
        return;
    }
    sDone = 1;
    portHookInit_src_mario_mariost();
    portHookInit_src_driver_npcdrv();
    portHookInit_src_party_party_bomhei();
    portHookInit_src_party_party_vivian();
    portHookInit_src_party_party_nokonoko();
    portHookInit_src_party_party_cloud();
    portHookInit_src_battle_battle_damage();
}

void portModHostAddHook(int kind, int slot, void* fn) {
    PortHookSlot* s;
    hooksInit();
    if (slot < 0 || slot >= PORT_HOOK_COUNT || fn == NULL) {
        return;
    }
    s = &portHookSlots[slot];
    if (s->body == NULL) {
        printf("[hooks] headless: slot %d has no dispatcher here (its file has no PORT_HEADLESS_HOOKS): not added\n",
               slot);
        fflush(stdout);
        return;
    }
    if (kind == 0 || kind == 1) {
        int* count = kind == 0 ? &s->preCount : &s->postCount;
        if (*count >= PORT_HOOK_MAX) {
            fprintf(stderr, "[hooks] FULL: Paper Cut's own hook (kind %d) on slot %d not added (PORT_HOOK_MAX %d)\n",
                    kind, slot, PORT_HOOK_MAX);
            return;
        }
        (kind == 0 ? s->pre : s->post)[(*count)++] = fn;
    } else if (s->replace == NULL) {
        s->replace = fn;
    }
    s->active = 1;
}

/* the text and mods hosts' calls the common code makes (Aurora: port/settings/tr.cpp, port/mods/mods.cpp): none
   headless, the English and nothing to apply */
const char* portTrGameNoPlayAs(const char* english) {
    return english;
}

void portModsHostFilesApply(void) {
}
