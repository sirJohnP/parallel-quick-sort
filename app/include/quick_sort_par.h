#pragma once

#include <vector>

inline constexpr int PARALLEL_SORT_MIN_SIZE=100'000;

void quick_sort_par(std::vector<int>& a);
