#!/bin/bash

set -e

cd "$(dirname "$0")/../.."

PROGRAM="./src/part2/compare_lock"

if [ ! -x "$PROGRAM" ]; then
    echo "Erreur: compile d'abord avec make."
    exit 1
fi

mkdir -p results

FICHIER="results/compare_lock.csv"

echo "threads,mesure,tas,tatas" > "$FICHIER"

for n in 1 2 4 8 16 32
do
    echo "Test avec $n threads..."
    for mesure in 1 2 3 4 5
    do
        resultat=$("$PROGRAM" "$n")

        IFS=',' read -r temps_tas temps_tatas <<< "$resultat"

        echo "$n,$mesure,$temps_tas,$temps_tatas" >> "$FICHIER"
    done
done

echo "Tests finis."
echo "Résultats sont dans $FICHIER."