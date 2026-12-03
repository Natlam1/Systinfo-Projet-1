#!/usr/bin/env python3
# Fichier qui va servier à générer les graphes utiles

import os

# inspiré du cours
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np

# Les nombres de threads mesurés par les scripts de benchmark
THREADS = [2, 4, 8, 16, 32]


# l'objectif est de renvoyer les moyennes et écarts types des temps d'exécution
def lire_csv(fichier, threads):
    donnees = np.loadtxt(fichier, delimiter=",", skiprows=1)
    moyennes = []
    ecarts = []
    for t in threads:
        temps = donnees[donnees[:, 0] == t, 2]
        moyennes.append(np.mean(temps))
        ecarts.append(np.std(temps))
    return moyennes, ecarts


# la fonction qui va tracer le graphe
def tracer(programme, titre, versions, threads):
    # inpiré du cours
    fig1 = plt.figure()

    trouve = False
    for version in versions:
        fichier = "results/" + programme + "_" + version + ".csv"
        if not os.path.exists(fichier):  # pas encore mesuré : on passe
            continue
        trouve = True
        moyennes, ecarts = lire_csv(fichier, threads)
        plt.errorbar(threads, moyennes, yerr=ecarts, linewidth=1.0, linestyle="-",
                     marker="o", capsize=3, label=version.upper())

    if not trouve:
        plt.close()
        return

    #inspiré du cours
    plt.xticks(threads)
    plt.xlabel("Nombre total de threads")
    plt.ylim(bottom=0)
    plt.ylabel("Temps d'exécution [s]")
    plt.title(titre)
    plt.grid(True)
    plt.legend(loc="upper left")
    plt.savefig("results/" + programme + ".png")
    plt.savefig("results/" + programme + ".pdf")
    plt.close()


tracer("philosophes", "Problème des philosophes", ["posix", "tas", "tatas"], THREADS)
tracer("producer_consumer", "Producteurs-consommateurs", ["posix", "tas", "tatas"], THREADS)
tracer("reader_writer", "Lecteurs-écrivains", ["posix", "tas", "tatas"], THREADS)
tracer("compare_lock", "Verrous par attente active (32768 sections critiques)",["tas", "tatas"], [1, 2, 4, 8, 16, 32])