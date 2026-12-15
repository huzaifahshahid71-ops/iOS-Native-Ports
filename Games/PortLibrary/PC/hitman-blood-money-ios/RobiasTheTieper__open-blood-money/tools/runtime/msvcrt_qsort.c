typedef unsigned int size_t;

static void swap_bytes(char *a, char *b, size_t width)
{
    if (a != b) {
        while (width--) {
            char tmp = *a;
            *a++ = *b;
            *b++ = tmp;
        }
    }
}

static void shortsort(char *lo, char *hi, size_t width, int (*comp)(const void *, const void *))
{
    while (hi > lo) {
        char *max = lo;
        char *p;
        for (p = lo + width; p <= hi; p += width) {
            if (comp(p, max) > 0)
                max = p;
        }
        swap_bytes(max, hi, width);
        hi -= width;
    }
}

void qsort(void *base, size_t num, size_t width, int (*comp)(const void *, const void *))
{
    char *lo, *hi, *mid, *loguy, *higuy;
    size_t size;
    char *lostk[30], *histk[30];
    int stkptr;

    if (num < 2 || width == 0)
        return;
    stkptr = 0;
    lo = base;
    hi = (char *)base + width * (num - 1);
recurse:
    size = (hi - lo) / width + 1;
    if (size <= 8) {
        shortsort(lo, hi, width, comp);
    } else {
        mid = lo + (size / 2) * width;
        swap_bytes(mid, lo, width);
        loguy = lo;
        higuy = hi + width;
        for (;;) {
            do {
                loguy += width;
            } while (loguy <= hi && comp(loguy, lo) <= 0);
            do {
                higuy -= width;
            } while (higuy > lo && comp(higuy, lo) >= 0);
            if (higuy < loguy)
                break;
            swap_bytes(loguy, higuy, width);
        }
        swap_bytes(lo, higuy, width);
        if (higuy - 1 - lo >= hi - loguy) {
            if (lo + width < higuy) {
                lostk[stkptr] = lo;
                histk[stkptr] = higuy - width;
                ++stkptr;
            }
            if (loguy < hi) {
                lo = loguy;
                goto recurse;
            }
        } else {
            if (loguy < hi) {
                lostk[stkptr] = loguy;
                histk[stkptr] = hi;
                ++stkptr;
            }
            if (lo + width < higuy) {
                hi = higuy - width;
                goto recurse;
            }
        }
    }
    --stkptr;
    if (stkptr >= 0) {
        lo = lostk[stkptr];
        hi = histk[stkptr];
        goto recurse;
    }
}
