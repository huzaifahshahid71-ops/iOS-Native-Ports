/* Luigi's partners' setting, its old values and the join lines' variants (port/include/port/luigi_setting.h). */
#include "port/luigi_setting.h"
#include "port/gameplus.h"
#include "port/luigi.h"
#include "port/settings.h"
#include "port/superluigi.h"
#include <stdio.h>
#include <stdlib.h>

static int* declared(const char* key, int def, int max) {
    int* v = portSettingsFind(key);
    if (v == NULL) {
        v = portSettingsDeclare(key, def, 0, max);
    }
    return v;
}

int portLuigiPartnersAlias(void) {
    int* v = declared("luigi_partners", 0, 2);
    int* as;
    int wasMario;
    if (v == NULL || *v < 2) {
        return 0;
    }
    portLuigiPartnersLegacySet(2); /* (the members migration reads what the file was played with) */
    *v = 1;
    as = declared("playable_luigi", 0, 6);
    wasMario = as != NULL && *as == PORT_PLAY_AS_MARIO;
    if (wasMario) {
        *as = PORT_PLAY_AS_LUIGI; /* (value 2 played as Luigi) */
    }
    printf("[settings] luigi_partners 2 -> on%s\n", wasMario ? " + play as Luigi" : "");
    fflush(stdout);
    return 1;
}

void portLuigiPartnersCarryOver(void) {
    static int sSaid;
    const int* v = declared("luigi_partners", 0, 2);
    if (v != NULL && *v == 1 && !sSaid && portSettingsExtraWasSet("luigi_partners")) {
        sSaid = 1;
        portLuigiPartnersLegacySet(1);
        printf("[settings] luigi_partners 1 -> on\n");
        fflush(stdout);
    }
    portLuigiPartnersAlias();
}

int portLuigiMetAll(void) {
    const int* v = declared("luigi_met_all", 0, 1);
    return v != NULL && *v != 0;
}

int portLuigiPlayerIsLuigi(void) {
    return portPlayAsText() == PORT_PLAY_AS_LUIGI;
}

const char* portLuigiPlayerName(void) {
    return portPlayAsName();
}

void portLuigiTraceVariant(void) {
    static int sDone;
    const char* e = getenv("TTYD_LUIGI_VARIANT"); /* tests: the variant a join would speak, once, with the hero as picked */
    if (!sDone && e != NULL && e[0] == '1') {
        sDone = 1;
        portLuigiJoinVariant();
    }
}

int portLuigiJoinVariant(void) {
    const int reunion = portLuigiPlayerIsLuigi();
    if (reunion) {
        printf("[luigi] join lines: reunion\n");
    } else {
        printf("[luigi] join lines: friend of %s\n", portLuigiPlayerName());
    }
    fflush(stdout);
    return reunion;
}
