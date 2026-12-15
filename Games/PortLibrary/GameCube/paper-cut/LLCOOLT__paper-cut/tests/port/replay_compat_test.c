/* replay_compat_test: replays across versions (port/include/port/replay_compat.h): which releases'
 * files play here, which say why not, and the shipped formats placed by their version strings.
 *   ninja -C <build> replay_compat_test && <build>/replay_compat_test */
#include "port/replay_compat.h"

#include <stdio.h>
#include <string.h>

static int sFailed;

#define CHECK(cond)                                                                                                    \
    do {                                                                                                               \
        if (!(cond)) {                                                                                                 \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);                                                     \
            sFailed++;                                                                                                 \
        }                                                                                                              \
    } while (0)

int main(void) {
    /* the shipped releases, by their version strings (files without the VERS trailer) */
    CHECK(portReplayLogicOf("0.3.0") == 1);
    CHECK(portReplayLogicOf("0.4.0") == 2);
    CHECK(portReplayLogicOf("0.4.1") == 3);
    CHECK(portReplayLogicOf("v0.4.1") == 3);
    CHECK(portReplayLogicOf("0.5.0") == 4);
    CHECK(portReplayLogicOf("0.5.0-rc1") == 4);
    CHECK(portReplayLogicOf("0.5.1+abc") == 5);
    CHECK(portReplayLogicOf("dev") == 0);
    CHECK(portReplayLogicOf("dev+b9424b37a") == 0);
    CHECK(portReplayLogicOf("0.4") == 0);
    CHECK(portReplayLogicOf("0.4.1.2") == 0);
    CHECK(portReplayLogicOf("") == 0);
    CHECK(portReplayLogicOf(NULL) == 0);
    CHECK(portReplayLogicOf("0.2.0") == 0); /* (no replays then) */
    CHECK(portReplayFormatOf("0.3.0") == PORT_REPLAY_FORMAT_030);
    CHECK(portReplayFormatOf("0.4.1") == PORT_REPLAY_FORMAT_040);
    CHECK(portReplayFormatOf("dev+abc") == PORT_REPLAY_FORMAT_040);

    /* this build's: the same logic plays, whatever its version string */
    CHECK(portReplayCompat(PORT_REPLAY_FORMAT, PORT_GAME_LOGIC, "0.6.0", "0.6.0") == PORT_REPLAY_SAME);
    CHECK(portReplayCompat(PORT_REPLAY_FORMAT, PORT_GAME_LOGIC, "dev+1234567", "0.6.0") == PORT_REPLAY_SAME);
    CHECK(portReplayCompat(PORT_REPLAY_FORMAT, PORT_GAME_LOGIC, "0.6.0", "dev+7654321") == PORT_REPLAY_SAME);
    /* an earlier release's file, no trailer: refused, by its version string */
    CHECK(portReplayCompat(PORT_REPLAY_FORMAT_040, 0, "0.4.1", "0.6.0") == PORT_REPLAY_OLDER_LOGIC);
    CHECK(portReplayCompat(PORT_REPLAY_FORMAT_040, 0, "0.5.0", "0.6.0") == PORT_REPLAY_OLDER_LOGIC);
    CHECK(portReplayCompat(PORT_REPLAY_FORMAT_030, 0, "0.3.0", "0.6.0") == PORT_REPLAY_OLDER_LOGIC);
    /* an earlier logic named in the trailer */
    CHECK(portReplayCompat(PORT_REPLAY_FORMAT, PORT_GAME_LOGIC - 1, "dev+aaa", "dev+bbb") == PORT_REPLAY_OLDER_LOGIC);
    /* a dev build's file before the trailer: unknown (plays, may go out of step) */
    CHECK(portReplayCompat(PORT_REPLAY_FORMAT_040, 0, "dev+b9424b37a", "0.6.0") == PORT_REPLAY_UNKNOWN);
    /* ... unless it is this very build's */
    CHECK(portReplayCompat(PORT_REPLAY_FORMAT_040, 0, "dev+b9424b37a", "dev+b9424b37a") == PORT_REPLAY_SAME);
    CHECK(portReplayCompat(PORT_REPLAY_FORMAT_040, 0, "", "") == PORT_REPLAY_UNKNOWN);
    /* a later release's */
    CHECK(portReplayCompat(PORT_REPLAY_FORMAT, PORT_GAME_LOGIC + 1, "0.7.0", "0.6.0") == PORT_REPLAY_NEWER_LOGIC);
    CHECK(portReplayCompat(PORT_REPLAY_FORMAT + 1, PORT_GAME_LOGIC, "0.7.0", "0.6.0") == PORT_REPLAY_NEWER_FORMAT);
    CHECK(portReplayCompat(PORT_REPLAY_FORMAT + 1, PORT_GAME_LOGIC, "0.6.0", "0.6.0") == PORT_REPLAY_NEWER_FORMAT);

    /* the magic */
    CHECK(portReplayMagicNumber((const unsigned char*)"PCRPLAY1xxxx", 12) == 1);
    CHECK(portReplayMagicNumber((const unsigned char*)"PCRPLAY2", 8) == 2);
    CHECK(portReplayMagicNumber((const unsigned char*)"PCRPLAY3", 8) == 3);
    CHECK(portReplayMagicNumber((const unsigned char*)"PCRPLAY", 7) == 0);
    CHECK(portReplayMagicNumber((const unsigned char*)"PCRPLAYX", 8) == 0);
    CHECK(portReplayMagicNumber((const unsigned char*)"GHSTxxxx", 8) == 0);
    CHECK(portReplayMagicNumber(NULL, 8) == 0);

    if (sFailed) {
        printf("replay_compat_test: %d failed\n", sFailed);
        return 1;
    }
    printf("replay_compat_test: ok\n");
    return 0;
}
