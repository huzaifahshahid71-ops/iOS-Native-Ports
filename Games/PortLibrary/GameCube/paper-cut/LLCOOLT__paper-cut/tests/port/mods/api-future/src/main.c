/* A test mod (tests/port/testpass/modsdk_api_refused.json): built for a mod
 * API newer than any Paper Cut's, so the game must refuse it before its init
 * runs. If the init ever runs, the log says so and the scenario fails. */
#define PCMOD_API_VERSION_WANTED 99
#include "papercut_mod_api.h"

PCMOD_ENTRY(host) {
    host->core->log(host, "api-future: init ran (it must not)");
    return 0;
}
