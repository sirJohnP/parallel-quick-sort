#pragma once

#include <random>
#include <vector>

inline thread_local std::mt19937 rnd{42};

inline int get_pivot(std::vector<int>&a, int l, int r) {
    return a[l + rnd() % (r - l)];
}

void quick_sort_seq(std::vector<int>& a);

void quick_sort_seq(std::vector<int>& a, int l, int r);