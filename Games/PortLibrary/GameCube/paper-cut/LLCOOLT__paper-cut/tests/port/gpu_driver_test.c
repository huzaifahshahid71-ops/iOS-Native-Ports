/* gpu_driver_test: a GPU driver package's meta.json, the state file and the start's decision with its fallback
 * (port/include/port/gpu_driver.h), from texts made up here (no driver, no device). */
#include "port/gpu_driver.h"

#include <stdio.h>
#include <string.h>

static int sFailures;

#define CHECK(cond)                                                                                                    \
    do {                                                                                                               \
        if (!(cond)) {                                                                                                 \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);                                                    \
            sFailures++;                                                                                               \
        }                                                                                                              \
    } while (0)

static int parse(const char* json, PortGpuDriverMeta* m, char* why) {
    return portGpuDriverParseMeta(json, strlen(json), m, why, 200);
}

static void testMeta(void) {
    PortGpuDriverMeta m;
    char why[200], slug[96], label[160];
    /* a Turnip package's meta.json, as the driver packages for emulators have it */
    const char* turnip = "\xef\xbb\xbf{\n"
                         "  \"schemaVersion\": 1,\n"
                         "  \"name\": \"Turnip\",\n"
                         "  \"description\": \"Open-source Vulkan driver for Adreno \\\"6xx/7xx\\\" \\u00e9\",\n"
                         "  \"author\": \"Mesa\",\n"
                         "  \"packageVersion\": \"3\",\n"
                         "  \"vendor\": \"Mesa\",\n"
                         "  \"driverVersion\": \"Vulkan 1.3.284\",\n"
                         "  \"minApi\": 27,\n"
                         "  \"libraryName\": \"vulkan.ad07XX.so\",\n"
                         "  \"extra\": {\"nested\": [1, 2, {\"x\": \"}\"}]}\n"
                         "}\n";
    CHECK(parse(turnip, &m, why) == 1);
    CHECK(strcmp(m.name, "Turnip") == 0);
    CHECK(strcmp(m.version, "Vulkan 1.3.284") == 0);
    CHECK(strcmp(m.vendor, "Mesa") == 0);
    CHECK(strcmp(m.library, "vulkan.ad07XX.so") == 0);
    CHECK(m.minApi == 27);
    CHECK(strstr(m.description, "\"6xx/7xx\" ?") != NULL);
    portGpuDriverSlug(&m, slug, sizeof(slug));
    CHECK(strcmp(slug, "turnip-vulkan-1-3-284") == 0);
    portGpuDriverLabel(&m, label, sizeof(label));
    CHECK(strcmp(label, "Turnip (Vulkan 1.3.284)") == 0);

    /* no driverVersion: packageVersion, also as a number */
    CHECK(parse("{\"name\":\"Qualcomm 744\",\"packageVersion\":2,\"libraryName\":\"vulkan.adreno.so\"}", &m, why));
    CHECK(strcmp(m.version, "2") == 0);
    portGpuDriverSlug(&m, slug, sizeof(slug));
    CHECK(strcmp(slug, "qualcomm-744-2") == 0);
    /* a name with nothing a folder could use */
    CHECK(parse("{\"name\":\"***\",\"libraryName\":\"a.so\"}", &m, why));
    portGpuDriverSlug(&m, slug, sizeof(slug));
    CHECK(strcmp(slug, "driver") == 0);
    /* a slug kept within its size */
    CHECK(parse("{\"name\":\"Averyveryverylongname\",\"libraryName\":\"a.so\"}", &m, why));
    portGpuDriverSlug(&m, slug, 8);
    CHECK(strlen(slug) == 7);

    /* refused: no name, no library, a library with a path, not JSON, broken JSON */
    CHECK(parse("{\"libraryName\":\"vulkan.so\"}", &m, why) == 0 && strstr(why, "no name") != NULL);
    CHECK(parse("{\"name\":\"X\"}", &m, why) == 0 && strstr(why, "libraryName") != NULL);
    CHECK(parse("{\"name\":\"X\",\"libraryName\":\"../../lib/evil.so\"}", &m, why) == 0);
    CHECK(parse("{\"name\":\"X\",\"libraryName\":\"/system/lib64/libvulkan.so\"}", &m, why) == 0);
    CHECK(parse("{\"name\":\"X\",\"libraryName\":\"sub\\\\a.so\"}", &m, why) == 0);
    CHECK(parse("{\"name\":\"X\",\"libraryName\":\"vulkan.txt\"}", &m, why) == 0);
    CHECK(parse("not json", &m, why) == 0);
    CHECK(parse("{\"name\":\"X\",\"libraryName\":\"a.so\"", &m, why) == 0);
    CHECK(parse("{\"name\":\"X\" \"libraryName\":\"a.so\"}", &m, why) == 0);
    CHECK(parse("{\"name\":\"unterminated}", &m, why) == 0);
    CHECK(portGpuDriverParseMeta(NULL, 0, &m, why, sizeof(why)) == 0);

    CHECK(portGpuDriverLibraryNameOk("vulkan.ad07XX.so"));
    CHECK(!portGpuDriverLibraryNameOk(".so"));
    CHECK(!portGpuDriverLibraryNameOk(".hidden.so"));
    CHECK(!portGpuDriverLibraryNameOk("a..b.so"));
    CHECK(!portGpuDriverLibraryNameOk("C:a.so"));
    CHECK(!portGpuDriverLibraryNameOk("a\n.so"));
    CHECK(!portGpuDriverLibraryNameOk(NULL));
}

static PortGpuDriverGates gatesAll(void) {
    PortGpuDriverGates g;
    g.labOn = 1;
    g.adreno = 1;
    g.vulkan = 1;
    g.safe = 0;
    g.packagePresent = 1;
    return g;
}

static void roundTrip(PortGpuDriverState* st) {
    char text[4096];
    const size_t n = portGpuDriverStateWrite(st, text, sizeof(text));
    CHECK(n > 0);
    portGpuDriverStateParse(text, st);
}

static void testState(void) {
    PortGpuDriverState st;
    PortGpuDriverGates g = gatesAll();
    char crashed[96], text[4096];
    int reason = -1;

    /* nothing picked: the system driver */
    portGpuDriverStateInit(&st);
    CHECK(portGpuDriverDecide(&st, &g, crashed, sizeof(crashed), &reason) == PORT_GPU_DRIVER_USE_SYSTEM);
    CHECK(reason == PORT_GPU_DRIVER_WHY_PICKED && crashed[0] == '\0');

    /* picked, all gates open: custom, the "starting" line set (written before the driver loads) */
    portGpuDriverStateSelect(&st, "turnip-1");
    CHECK(portGpuDriverDecide(&st, &g, crashed, sizeof(crashed), &reason) == PORT_GPU_DRIVER_USE_CUSTOM);
    CHECK(strcmp(st.starting, "turnip-1") == 0);
    roundTrip(&st);
    CHECK(strcmp(st.selected, "turnip-1") == 0 && strcmp(st.starting, "turnip-1") == 0);

    /* that run crashed (the line still there): the next start marks it failed and uses the system driver */
    CHECK(portGpuDriverDecide(&st, &g, crashed, sizeof(crashed), &reason) == PORT_GPU_DRIVER_USE_SYSTEM);
    CHECK(strcmp(crashed, "turnip-1") == 0);
    CHECK(reason == PORT_GPU_DRIVER_WHY_FAILED_BEFORE);
    CHECK(portGpuDriverStateFailed(&st, "turnip-1") && st.starting[0] == '\0');
    roundTrip(&st);
    /* and every start after it, without telling again */
    CHECK(portGpuDriverDecide(&st, &g, crashed, sizeof(crashed), &reason) == PORT_GPU_DRIVER_USE_SYSTEM);
    CHECK(crashed[0] == '\0' && reason == PORT_GPU_DRIVER_WHY_FAILED_BEFORE);
    /* until the player picks it again */
    portGpuDriverStateSelect(&st, "turnip-1");
    CHECK(!portGpuDriverStateFailed(&st, "turnip-1"));
    CHECK(portGpuDriverDecide(&st, &g, crashed, sizeof(crashed), &reason) == PORT_GPU_DRIVER_USE_CUSTOM);

    /* a good start: the line dropped after its frames, then custom again every start */
    portGpuDriverStartDone(&st);
    roundTrip(&st);
    CHECK(st.starting[0] == '\0');
    CHECK(portGpuDriverDecide(&st, &g, crashed, sizeof(crashed), &reason) == PORT_GPU_DRIVER_USE_CUSTOM);
    CHECK(crashed[0] == '\0');

    /* no Vulkan device with it (Aurora fell back to OpenGL ES): failed, system from the next start */
    portGpuDriverStartFailed(&st);
    CHECK(portGpuDriverStateFailed(&st, "turnip-1") && st.starting[0] == '\0');
    CHECK(portGpuDriverDecide(&st, &g, crashed, sizeof(crashed), &reason) == PORT_GPU_DRIVER_USE_SYSTEM);
    CHECK(crashed[0] == '\0' && reason == PORT_GPU_DRIVER_WHY_FAILED_BEFORE);

    /* each gate alone keeps the system driver, and sets no "starting" line */
    portGpuDriverStateSelect(&st, "turnip-1");
    {
        struct {
            int which;
            int why;
        } cases[] = {
            {0, PORT_GPU_DRIVER_WHY_LAB_OFF}, {1, PORT_GPU_DRIVER_WHY_NOT_ADRENO}, {2, PORT_GPU_DRIVER_WHY_NOT_VULKAN},
            {3, PORT_GPU_DRIVER_WHY_SAFE},    {4, PORT_GPU_DRIVER_WHY_MISSING},
        };
        size_t i;
        for (i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
            PortGpuDriverGates c = gatesAll();
            switch (cases[i].which) {
            case 0: c.labOn = 0; break;
            case 1: c.adreno = 0; break;
            case 2: c.vulkan = 0; break;
            case 3: c.safe = 1; break;
            default: c.packagePresent = 0; break;
            }
            CHECK(portGpuDriverDecide(&st, &c, crashed, sizeof(crashed), &reason) == PORT_GPU_DRIVER_USE_SYSTEM);
            CHECK(reason == cases[i].why);
            CHECK(st.starting[0] == '\0');
            CHECK(!portGpuDriverStateFailed(&st, "turnip-1")); /* (a gate is no failure) */
        }
    }

    /* the game closed on purpose while it started: not blamed */
    CHECK(portGpuDriverDecide(&st, &g, crashed, sizeof(crashed), &reason) == PORT_GPU_DRIVER_USE_CUSTOM);
    portGpuDriverStartDone(&st);
    CHECK(portGpuDriverDecide(&st, &g, crashed, sizeof(crashed), &reason) == PORT_GPU_DRIVER_USE_CUSTOM);
    CHECK(crashed[0] == '\0');

    /* a crash with the lab turned off since: still marked failed and told, the system driver */
    g.labOn = 0;
    CHECK(portGpuDriverDecide(&st, &g, crashed, sizeof(crashed), &reason) == PORT_GPU_DRIVER_USE_SYSTEM);
    CHECK(strcmp(crashed, "turnip-1") == 0);
    g.labOn = 1;

    /* removing a package forgets it */
    portGpuDriverStateSelect(&st, "turnip-1");
    portGpuDriverStateMarkFailed(&st, "other");
    portGpuDriverStateForget(&st, "turnip-1");
    CHECK(st.selected[0] == '\0' && portGpuDriverStateFailed(&st, "other"));
    portGpuDriverStateForget(&st, "other");
    CHECK(st.failedCount == 0);

    /* the failed list keeps its newest */
    {
        int k;
        char id[16];
        for (k = 0; k < PORT_GPU_DRIVER_MAX_FAILED + 3; k++) {
            snprintf(id, sizeof(id), "d%d", k);
            portGpuDriverStateMarkFailed(&st, id);
        }
        CHECK(st.failedCount == PORT_GPU_DRIVER_MAX_FAILED);
        CHECK(!portGpuDriverStateFailed(&st, "d0") && portGpuDriverStateFailed(&st, "d18"));
    }

    /* a damaged or hand-edited file: bad lines ignored, nothing leaves the folder */
    portGpuDriverStateParse("selected=../../evil\nstarting=a/b\nfailed=\nfailed=ok-1\r\njunk\nselected=good-2\r\n",
                            &st);
    CHECK(strcmp(st.selected, "good-2") == 0 && st.starting[0] == '\0');
    CHECK(st.failedCount == 1 && portGpuDriverStateFailed(&st, "ok-1"));
    portGpuDriverStateParse("", &st);
    CHECK(st.selected[0] == '\0' && st.failedCount == 0);
    /* too small a buffer: 0, nothing half-written used */
    portGpuDriverStateSelect(&st, "turnip-1");
    CHECK(portGpuDriverStateWrite(&st, text, 20) == 0);
}

/* Get drivers...: which projects, and which of their release files may be offered and downloaded */
static void testOffers(void) {
    const char* k11 = "K11MCH1/AdrenoToolsDrivers";
    const char* url = "https://github.com/K11MCH1/AdrenoToolsDrivers/releases/download/v26.0.0-rc08/Turnip_v26.0.0_R8.zip";
    char backslash[160], quote[160];
    int i;
    for (i = 0; portGpuDriverRepo(i) != NULL; i++) {
        CHECK(portGpuDriverRepoAllowed(portGpuDriverRepo(i)));
    }
    CHECK(i == PORT_GPU_DRIVER_REPO_COUNT && portGpuDriverRepo(-1) == NULL);
    CHECK(portGpuDriverRepoAllowed(k11) && portGpuDriverRepoAllowed("MrPurple666/purple-turnip"));
    CHECK(!portGpuDriverRepoAllowed("k11mch1/AdrenoToolsDrivers") && !portGpuDriverRepoAllowed("K11MCH1/AdrenoToolsDrivers/") &&
          !portGpuDriverRepoAllowed("evil/AdrenoToolsDrivers") && !portGpuDriverRepoAllowed("") &&
          !portGpuDriverRepoAllowed(NULL));

    /* a Turnip release file, as K11MCH1's releases have them */
    CHECK(portGpuDriverOfferOk(k11, "Turnip_v26.0.0_R8.zip", url, 3478359));
    CHECK(portGpuDriverOfferOk(k11, "turnip_a8xx.ZIP", url, 1));
    CHECK(portGpuDriverOfferOk("MrPurple666/purple-turnip", "turnip_mrpurple_T30-toasted.adpkg.zip",
                               "https://github.com/MrPurple666/purple-turnip/releases/download/"
                               "vturnip_mrpurple_T30-toasted.adpkg/turnip_mrpurple_T30-toasted.adpkg.zip",
                               3713730));
    /* the size: something, and at most 50 MB */
    CHECK(portGpuDriverOfferOk(k11, "Turnip_v26.0.0_R8.zip", url, PORT_GPU_DRIVER_MAX_DOWNLOAD));
    CHECK(!portGpuDriverOfferOk(k11, "Turnip_v26.0.0_R8.zip", url, PORT_GPU_DRIVER_MAX_DOWNLOAD + 1));
    CHECK(!portGpuDriverOfferOk(k11, "Turnip_v26.0.0_R8.zip", url, 0));
    /* the name: a .zip with "turnip" in it (Qualcomm's own drivers left out), nothing that leaves a folder */
    CHECK(!portGpuDriverOfferOk(k11, "Qualcomm_840_adpkg.zip", url, 17385120));
    CHECK(!portGpuDriverOfferOk(k11, "Turnip_v26.0.0_R8.tar.gz", url, 100));
    CHECK(!portGpuDriverOfferOk(k11, "Turnip_v26.0.0_R8.zip.exe", url, 100));
    CHECK(!portGpuDriverOfferOk(k11, "../turnip.zip", url, 100));
    CHECK(!portGpuDriverOfferOk(k11, ".turnip.zip", url, 100));
    CHECK(!portGpuDriverOfferOk(k11, "a/turnip.zip", url, 100));
    snprintf(backslash, sizeof(backslash), "a%cturnip.zip", 92);
    CHECK(!portGpuDriverOfferOk(k11, backslash, url, 100));
    CHECK(!portGpuDriverOfferOk(k11, "turnip:x.zip", url, 100));
    CHECK(!portGpuDriverOfferOk(k11, NULL, url, 100));
    /* the address: the same project's own release files on github.com, over https */
    CHECK(!portGpuDriverOfferOk("MrPurple666/purple-turnip", "Turnip_v26.0.0_R8.zip", url, 100));
    CHECK(!portGpuDriverOfferOk("evil/repo", "Turnip_v26.0.0_R8.zip",
                                "https://github.com/evil/repo/releases/download/x/Turnip.zip", 100));
    CHECK(!portGpuDriverOfferOk(k11, "Turnip.zip", "http://github.com/K11MCH1/AdrenoToolsDrivers/releases/download/x/Turnip.zip", 100));
    CHECK(!portGpuDriverOfferOk(k11, "Turnip.zip", "https://evil.example/K11MCH1/AdrenoToolsDrivers/releases/download/x/Turnip.zip", 100));
    CHECK(!portGpuDriverOfferOk(k11, "Turnip.zip", "https://github.com/K11MCH1/AdrenoToolsDrivers/archive/x/Turnip.zip", 100));
    CHECK(!portGpuDriverOfferOk(k11, "Turnip.zip",
                                "https://github.com/K11MCH1/AdrenoToolsDrivers/releases/download/../../evil/Turnip.zip", 100));
    CHECK(!portGpuDriverOfferOk(k11, "Turnip.zip", "https://github.com/K11MCH1/AdrenoToolsDrivers/releases/download/x y/Turnip.zip", 100));
    snprintf(quote, sizeof(quote), "https://github.com/K11MCH1/AdrenoToolsDrivers/releases/download/x%c/Turnip.zip", 34);
    CHECK(!portGpuDriverOfferOk(k11, "Turnip.zip", quote, 100));
    CHECK(!portGpuDriverOfferOk(k11, "Turnip.zip", NULL, 100));
}

/* the release lists' reading (tests/port/gpu_driver_feed_test.cpp, C++): its failures */
int gpuDriverFeedTest(const char* fixtures);

int main(void) {
    testMeta();
    testState();
    testOffers();
    sFailures += gpuDriverFeedTest(GPU_DRIVER_FIXTURES);
    if (sFailures != 0) {
        printf("gpu_driver_test: %d failed\n", sFailures);
        return 1;
    }
    printf("gpu_driver_test: all passed\n");
    return 0;
}
