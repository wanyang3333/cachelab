#include "solver.h"

static const int elist[] = {1, 2, 3, 4, 5, 6, 8, 12, 16};

static int evict_test(int b, int s, int nfill, int rep)
{
    uint32_t span = 1u << (b + s);
    int i, t;
    for (t = 0; t < rep; t++) {
        cache_flush();
        cache_load(0);
        for (i = 1; i <= nfill; i++)
            cache_load((uint32_t)i * span);
        if (!cache_load(0))
            return 1;
    }
    return 0;
}

void solve(void)
{
    int b = 0, s, E, i, t, pol = POLICY_LRU, wa;
    int fs = 1, fE = 1, found = 0;

    cache_flush();
    cache_load(0);
    while (b < 31 && cache_load(1u << b))
        b++;

    for (s = 9; s >= 1 && !found; s--) {
        for (i = 0; i < 9; i++) {
            E = elist[i];
            if (evict_test(b, s, E, 128) && !evict_test(b, s, E - 1, 128) &&
                (s == 1 || !evict_test(b, s - 1, E, 128))) {
                fs = s;
                fE = E;
                found = 1;
                break;
            }
        }
    }
    s = fs;
    E = fE;

    if (E > 1) {
        uint32_t span = 1u << (b + s);
        int miss = 0, hit = 0;
        for (t = 0; t < 200 && !(miss && hit); t++) {
            cache_flush();
            for (i = 0; i < E; i++)
                cache_load((uint32_t)i * span);
            cache_load(0);
            cache_load((uint32_t)E * span);
            if (!cache_load(span))
                miss++;
            else
                hit++;
        }
        pol = miss ? (hit ? POLICY_RANDOM : POLICY_LRU) : POLICY_FIFO;
    }

    cache_flush();
    cache_store(0);
    wa = cache_load(0);

    report(b, s, E, pol, wa);
}