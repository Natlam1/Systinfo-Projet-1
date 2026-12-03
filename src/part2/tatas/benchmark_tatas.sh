#!/bin/bash
# sert à mesurer les trois programmes avec les verrous TATAS
#l'énoncer demande de mesurer jusqu'a 32 threads et d'utiliser 5 essais pour chaque configuration
THREADS=(2 4 8 16 32)
nombreessais=5
OUT=results
mkdir -p "$OUT"

# Mesure un programme et écrit les temps dans un fichier CSV
mesurer() {
    prog=$1
    csv=$2
    deux_types=$3

    # colonnes : nombre total de threads, numéro de l'essai, temps en secondes
    echo "threads,essai,temps" > "$csv"    
    for t in "${THREADS[@]}"; do
        if [ "$deux_types" = 1 ]; then
            args="$((t / 2)) $((t / 2))"
        else
            args="$t"
        fi
        for essai in $(seq 1 $nombreessais); do
            # %e est le temps écoulé en secondes, -o "$OUT/temps.tmp" va écrere le résultat dans un fichier
            /usr/bin/time -f "%e" -o "$OUT/temps.tmp" $prog $args > /dev/null
            echo "$t,$essai,$(cat "$OUT/temps.tmp")" >> "$csv"
        done
        echo "$prog : $t threads mesurés" >&2   
    done
    rm -f "$OUT/temps.tmp"
}

#mesurer src/part2/tatas/philosophes_tatas       "$OUT/philosophes_tatas.csv"       0
mesurer src/part2/tatas/producer_consumer_tatas "$OUT/producer_consumer_tatas.csv" 1
mesurer src/part2/tatas/reader_writer_tatas     "$OUT/reader_writer_tatas.csv"     1