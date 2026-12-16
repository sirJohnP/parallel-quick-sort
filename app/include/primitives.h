#pragma once

#include <parlay/parallel.h>
#include <vector>

inline constexpr int MIN_SEGMENT_SIZE = 1'000;

template <typename Body>
void pfor(int l, int r, const Body& body) {
    if (r - l <= MIN_SEGMENT_SIZE) {
        for (int i = l; i < r; ++i) {
            body(i);
        }
        return;
    }

    int m = (r + l) / 2;
    parlay::par_do(
        [&] { pfor(l, m, body); },
        [&] { pfor(m, r, body); }
    );
}

int scan(std::vector<int>& a, int l, int r);