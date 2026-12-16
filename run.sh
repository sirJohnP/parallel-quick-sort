#!/bin/bash

set -e

cmake -S . -B "out" -DCMAKE_BUILD_TYPE=Release
cmake --build "out" --config Release --parallel

bin_dir="out/bin/Release"
results_dir=$(mktemp -d "out/quick-sort-results.XXXXXX")

trap 'rm -rf "$results_dir"' EXIT 

cat docs/README_template.md > README.md

for i in 1 2 3 4 5; do
    res_seq=$("$bin_dir/quick_sort" seq)
    echo "$res_seq" >> "$results_dir/seq"

    echo "$i seq: $res_seq"
    
    res_par=$(PARLAY_NUM_THREADS=4 "$bin_dir/quick_sort" par)
    echo "$res_par" >> "$results_dir/blocks"

    echo "$i par: $res_par"

    printf "| %d | %s | %s |\n" $i $res_seq $res_par >> README.md
done

LC_ALL=C awk '
    NF { 
        sum[FILENAME] += $1 
        count[FILENAME]++ 
    }
    END {
        seq = sum[ARGV[1]] / count[ARGV[1]]
        blocks = sum[ARGV[2]] / count[ARGV[2]]

        printf "| Mean | %.2f | %.2f |\n", seq, blocks
        printf "\n"
        printf "Speedup — %.2fx\n", seq / blocks
        
    }
' "$results_dir/seq" "$results_dir/blocks" >> README.md

echo ""
tail -n 11 README.md