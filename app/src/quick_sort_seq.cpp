#include "quick_sort_seq.h"

void quick_sort_seq(std::vector<int>& a) {
    quick_sort_seq(a, 0, a.size());
}

static int partition(std::vector<int>& a, int l, int r, int pivot) {
    int i = l, j = r - 1;
    while (i <= j) {
        while (i <= j && a[i] < pivot) {
            i++;
        }
        while (i <= j && a[j] > pivot) {
            j--;
        }
        if (i >= j) {
            break;
        }
        std::swap(a[i++], a[j--]);
    }
    return i;
}

void quick_sort_seq(std::vector<int>& a, int l, int r) {
    if (r - l <= 1) {
        return;
    }

    int pivot = get_pivot(a, l, r);

    int q = partition(a, l, r, pivot);

    quick_sort_seq(a, l, q);
    quick_sort_seq(a, q, r);
}
