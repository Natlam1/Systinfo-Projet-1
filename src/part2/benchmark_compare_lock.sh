#!/bin/bash

set -e

cd "$(dirname "$0")/../.."

PROGRAM="./src/part2/compare_lock"

#Verifie la compilation du programme
if [ ! -x "$PROGRAM" ]; then
    echo "Erreur : compile d'abord avec make."
    exit 1
fi

mkdir -p results

FICHIER_TAS="results/compare_lock_tas.csv"
FICHIER_TATAS="results/compare_lock_tatas.csv"

echo "threads,mesure,temps" > "$FICHIER_TAS"
echo "threads,mesure,temps" > "$FICHIER_TATAS"

#On repete avec different nombre de threads
for n in 1 2 4 8 16 32
do
    echo "Test avec $n threads..."

    for mesure in 1 2 3 4 5
    do
        resultat=$("$PROGRAM" "$n")

        IFS=',' read -r temps_tas temps_tatas <<< "$resultat"

        echo "$n,$mesure,$temps_tas" >> "$FICHIER_TAS"
        echo "$n,$mesure,$temps_tatas" >> "$FICHIER_TATAS"
    done
done

echo "Expériences terminées."
echo "Résultats enregistrés dans $FICHIER_TAS et $FICHIER_TATAS."