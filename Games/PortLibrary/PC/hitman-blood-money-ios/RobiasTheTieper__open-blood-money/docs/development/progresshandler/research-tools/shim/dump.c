#define qsort msvcrt_qsort
#include "../../../../tools/runtime/msvcrt_qsort.c"
#undef qsort
extern int snprintf(char *, unsigned int, const char *, ...);
extern int write(int, const void *, unsigned int);

#define RANK_FOR_SCHEDULE 0x81f5104UL
#define QTY_COMPARE_1 0x8150bacUL
#define QTY_SUGG_COMPARE_1 0x8150db8UL
#define QTY (*(char **)0x82b2d2c)
#define REG_N_INFO (*(char **)0x835b1c4)
#define MAX_REGNO (*(int *)0x835b1d4)
#define RELOAD_COMPLETED (*(int *)0x8377144)

extern char *getenv(const char *);
extern int atoi(const char *);
static int sched_sorts;
static void force_cross(void) {
    const char *value = getenv("PH_CROSS");
    int reg;
    int **table;
    if (!value)
        return;
    reg = atoi(value);
    if (reg < 70 || reg >= MAX_REGNO)
        return;
    table = (int **)(REG_N_INFO + 16);
    if (table[reg])
        table[reg][8] = 1;
}
static int last_max_regno;

static void force_freq(void) {
    const char *value = getenv("PH_FREQ");
    const char *delta = getenv("PH_FREQ_DELTA");
    int reg;
    int **table;
    if (!value || !delta)
        return;
    reg = atoi(value);
    if (reg < 70 || reg >= MAX_REGNO)
        return;
    table = (int **)(REG_N_INFO + 16);
    if (table[reg])
        table[reg][5] += atoi(delta);
}

static void dump_regs(const char *tag) {
    char buf[200];
    int i, n;
    int max = MAX_REGNO;
    int **table = (int **)(REG_N_INFO + 16);
    n = snprintf(buf, sizeof buf, "REGINFO %s max %d\n", tag, max);
    write(2, buf, n);
    for (i = 70; i < max; i++) {
        int *info = table[i];
        if (!info)
            continue;
        if (info[4] == 0 && info[5] == 0)
            continue;
        n = snprintf(buf, sizeof buf, "R %s %d sets %d refs %d freq %d deaths %d live %d calls %d bb %d\n", tag, i, info[3], info[4], info[5], info[6], info[7], info[8], info[9]);
        write(2, buf, n);
    }
}

static int above_pairs[32][2];
static int above_count = -1;
static void load_above(void) {
    const char *value = getenv("PH_ABOVE");
    int number = 0, digits = 0, slot = 0;
    above_count = 0;
    if (!value)
        return;
    for (;; value++) {
        char c = *value;
        if (c >= '0' && c <= '9') {
            number = number * 10 + (c - '0');
            digits = 1;
            continue;
        }
        if (digits && above_count < 32) {
            above_pairs[above_count][slot] = number;
            if (slot == 1)
                above_count++;
            slot ^= 1;
        }
        number = 0;
        digits = 0;
        if (!c)
            break;
    }
}
static void apply_above(void *base, size_t num) {
    int **ready = (int **)base;
    int pair;
    if (above_count < 0)
        load_above();
    for (pair = 0; pair < above_count; pair++) {
        int a = -1, b = -1;
        size_t i;
        for (i = 0; i < num; i++) {
            if (ready[i][1] == above_pairs[pair][0])
                a = (int)i;
            if (ready[i][1] == above_pairs[pair][1])
                b = (int)i;
        }
        if (a >= 0 && b >= 0 && a < b) {
            int *moved = ready[a];
            for (i = a; i < (size_t)b; i++)
                ready[i] = ready[i + 1];
            ready[b] = moved;
        }
    }
}

static void dump_free_list(const char *tag, size_t num) {
    char buf[200];
    int *node = *(int **)0x82b2d20;
    int total = 0, zero = 0, freeb = 0, n;
    while (node && total < 2000000) {
        total++;
        if ((node[0] >> 24) & 1)
            zero++;
        if ((node[0] >> 25) & 1)
            freeb++;
        node = (int *)node[3];
    }
    n = snprintf(buf, sizeof buf, "FL %s num %u free-list nodes %d zero-flag %d free-flag %d\n", tag, (unsigned)num, total, zero, freeb);
    write(2, buf, n);
}

void qsort(void *base, size_t num, size_t width, int (*comp)(const void *, const void *)) {
    if ((unsigned long)comp == RANK_FOR_SCHEDULE && getenv("PH_FL"))
        dump_free_list(RELOAD_COMPLETED ? "sched2" : "sched1", num);
    msvcrt_qsort(base, num, width, comp);
    if ((unsigned long)comp == RANK_FOR_SCHEDULE && !RELOAD_COMPLETED)
        apply_above(base, num);
    if ((unsigned long)comp == RANK_FOR_SCHEDULE && !RELOAD_COMPLETED) {
        force_cross();
        if (num > 12 && sched_sorts == 0)
            force_freq();
    }
    if ((unsigned long)comp == RANK_FOR_SCHEDULE && !RELOAD_COMPLETED && num > 12) {
        char *hid = *(char **)0x8380c7c;
        int **ready = (int **)base;
        char buf[200];
        size_t i;
        int n;
        if (sched_sorts++ == 0) {
            const char *range = getenv("PH_PRIO");
            dump_regs("sched1");
            if (range) {
                int lo = atoi(range), hi = lo, u;
                const char *q = range;
                while (*q && *q != ':')
                    q++;
                if (*q == ':')
                    hi = atoi(q + 1);
                for (u = lo; u <= hi; u++) {
                    int *h = (int *)(hid + u * 40);
                    int deps = 0;
                    int *link = (int *)h[0];
                    while (link) {
                        deps++;
                        link = (int *)link[3];
                    }
                    n = snprintf(buf, sizeof buf, "RP uid %d prio %d weight %d deps %d luid %d\n", u, h[3], (int)*(short *)((char *)h + 0x24), deps, h[2]);
                    write(2, buf, n);
                }
            }
        }
        n = snprintf(buf, sizeof buf, "RL %d %u\n", sched_sorts, num);
        write(2, buf, n);
        for (i = 0; i < num; i++) {
            int uid = ready[i][1];
            int *h = (int *)(hid + uid * 40);
            int deps = 0;
            int *link = (int *)h[0];
            while (link) {
                deps++;
                link = (int *)link[3];
            }
            n = snprintf(buf, sizeof buf, "RI %d uid %d prio %d weight %d deps %d luid %d\n", sched_sorts, uid, h[3], (int)*(short *)((char *)h + 0x24), deps, h[2]);
            write(2, buf, n);
            if (getenv("PH_DEPS") && sched_sorts <= 12) {
                link = (int *)h[0];
                while (link) {
                    int *target = (int *)link[1];
                    n = snprintf(buf, sizeof buf, "RD %d uid %d -> %d kind %d w %x %x %x %x\n", sched_sorts, uid, target ? target[1] : -1, (link[0] >> 16) & 0xff, link[0], link[1], link[2], link[3]);
                    write(2, buf, n);
                    link = (int *)link[3];
                }
            }
        }
    }
    if ((unsigned long)comp == QTY_COMPARE_1 || (unsigned long)comp == QTY_SUGG_COMPARE_1) {
        char *qty = QTY;
        int *order = (int *)base;
        char buf[200];
        size_t i;
        int n;
        if ((unsigned long)comp == QTY_COMPARE_1 && num > 40)
            dump_regs("lreg");
        n = snprintf(buf, sizeof buf, "QTY-SORT %s %u\n", (unsigned long)comp == QTY_COMPARE_1 ? "pri" : "sugg", num);
        write(2, buf, n);
        for (i = 0; i < num; i++) {
            int *a = (int *)(qty + order[i] * 44);
            n = snprintf(buf, sizeof buf, "Q %d reg %d refs %d freq %d birth %d death %d size %d phys %d\n", order[i], a[6], a[0], a[1], a[2], a[3], a[4], (int)*(short *)(a + 10));
            write(2, buf, n);
        }
        sched_sorts = 0;
    }
}
