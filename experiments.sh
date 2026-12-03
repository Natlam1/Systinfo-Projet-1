#!/bin/bash
#c'est le fichier qui sera laancé depuis inginious qui nous servira à lancer les benchmarks des différents programmes et à afficher les résultats
make -k
mkdir -p results


bash src/part1/benchmark_part1.sh
# bash src/part2/tas/benchmark_tas.sh
# bash src/part2/tatas/benchmark_tatas.sh
# bash src/part2/benchmark_compare_lock.sh

for f in results/*.csv; do
    echo "=== $f"
    cat "$f"
done