#include "primitives.h"


void up_sweep(std::vector<int>& a, int s, int t) {
    if (t - s <= 1) {
        return;
    }

    int m = (t + s) / 2;
    parlay::par_do(
        [&] { up_sweep(a, s, m); },
        [&] { up_sweep(a, m, t); }
    );

    a[t - 1] = a[m - 1] + a[t - 1];
}

void down_sweep(std::vector<int>& a, int s, int t, int p) {
    if (s >= t) {
        return;
    }

    if (t - s == 1) {
        a[s] = p;
        return;
    }

    int m = (t + s) / 2;
    int right_prefix = p + a[m - 1];
    parlay::par_do(
        [&] { down_sweep(a, s, m, p); },
        [&] { down_sweep(a, m, t, right_prefix); }
    );
}

int scan(std::vector<int>& a, int l, int r) {
    if (r <= l) {
        return 0;
    }
    up_sweep(a, l, r);
    int total = a[r - 1];
    down_sweep(a, l, r, 0);
    return total;
}
