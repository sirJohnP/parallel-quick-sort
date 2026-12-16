#include "quick_sort_par.h"
#include "quick_sort_seq.h"
#include "primitives.h"
#include <vector>

struct SortContext {
    std::vector<int>& a;
    std::vector<int>less;
    std::vector<int>equal;
    std::vector<int> buff;

    SortContext(std::vector<int>&a) 
    : a(a)
    , less(a.size() / MIN_SEGMENT_SIZE)
    , equal(a.size() / MIN_SEGMENT_SIZE)
    , buff(a.size()) {}
};

std::pair<int, int> count_block_info(std::vector<int>&a, int l, int r, int pivot) {
    int less = 0, equal = 0;
    for (int i = l; i < r; i++) {
        less += a[i] < pivot;
        equal += a[i] == pivot;
    }
    return {less, equal};
}

std::pair<int, int> count_less_equal(SortContext&context, int l, int r, int pivot) {
    int blocks = (r - l) / MIN_SEGMENT_SIZE;
    int tmp_begin = l / MIN_SEGMENT_SIZE;

    pfor(0, blocks, [&](int i) {
        int block_begin = l + i * MIN_SEGMENT_SIZE;
        auto [less, equal] = count_block_info(context.a, block_begin, block_begin + MIN_SEGMENT_SIZE, pivot);
        context.less[tmp_begin + i] = less;
        context.equal[tmp_begin + i] = equal;
    });

    int blocks_less = scan(context.less, tmp_begin, tmp_begin + blocks);
    int blocks_equal = scan(context.equal, tmp_begin, tmp_begin + blocks);

    auto [tail_less, tail_equal] = count_block_info(context.a, l + blocks * MIN_SEGMENT_SIZE, r, pivot);

    return {blocks_less + tail_less, blocks_equal + tail_equal};
}

void write_block(SortContext&context, int l, int r, int pivot, int less, int equals, int greater) {
    for (int i = l; i < r; i++) {
        if (context.a[i] == pivot) {
            context.buff[equals++] = context.a[i];
        } else if (context.a[i] < pivot) {
            context.buff[less++] = context.a[i];
        } else {
            context.buff[greater++] = context.a[i];
        }
    }
}

void write_partition(
    SortContext&context,
    int l, 
    int r, 
    int pivot,
    int total_less,
    int total_equal
) {
    int blocks = (r - l) / MIN_SEGMENT_SIZE;
    int tmp_begin = l / MIN_SEGMENT_SIZE;

    pfor(0, blocks, [&](int i) {
        int block_id = tmp_begin + i;

        int s = l + MIN_SEGMENT_SIZE * i;
        int t = (i == blocks - 1) ? r : s + MIN_SEGMENT_SIZE;

        int less = l + context.less[block_id];
        int equal = l + total_less + context.equal[block_id];
        int greater = l + total_less + total_equal 
            + (i * MIN_SEGMENT_SIZE - context.less[block_id] - context.equal[block_id]);
        write_block(context, s, t, pivot, less, equal, greater);
    });

    pfor(l, r, [&](int i) { 
        context.a[i] = context.buff[i]; 
    });
}

void quick_sort_par(SortContext&context, int l, int r) {
    if (r - l <= PARALLEL_SORT_MIN_SIZE) {
        quick_sort_seq(context.a, l, r);
        return;
    }

    int pivot = get_pivot(context.a, l, r);

    std::pair<int, int> count_res = count_less_equal(context, l, r, pivot);
    int less = count_res.first;
    int equal = count_res.second;

    write_partition(context, l, r, pivot, less, equal);

    parlay::par_do(
        [&] { quick_sort_par(context, l, l + less); },
        [&] { quick_sort_par(context, l + less + equal, r); }
    );
}

void quick_sort_par(std::vector<int>&a) {
    SortContext context(a);
    quick_sort_par(context, 0, a.size());
}
