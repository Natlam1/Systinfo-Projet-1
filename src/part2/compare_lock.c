#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include "tas/tas.h"
#include "tatas/tatas.h"

#define TOTAL_SECTIONS 32768
#define DUREE_SECTION 10000

typedef struct { // Structure pour les threads tas
    int nb_sections;
    tas_lock_t *verrou;
} tas_args_t;

typedef struct { // Structure pour les threads tatas
    int nb_sections;
    tatas_lock_t *verrou;
} tatas_args_t;

void *thread_tas(void *arg){ //Fonction pour chaque thread tas
    tas_args_t *args = (tas_args_t *)arg;

    for (int i = 0; i < args->nb_sections; i++) {
        tas_lock(args->verrou);
        for (volatile int j = 0; j < DUREE_SECTION; j++) {
        }
        tas_unlock(args->verrou);
    }
    return NULL;
}

void *thread_tatas(void *arg) { //Fonction pour chaque thread tatas
    tatas_args_t *args = (tatas_args_t *)arg;

    for (int i = 0; i < args->nb_sections; i++) {
        tatas_lock(args->verrou);
        for (volatile int j = 0; j < DUREE_SECTION; j++) {
        }
        tatas_unlock(args->verrou);
    }

    return NULL;
}

double mesurer(int n, int utiliser_tatas) { // Mesure le temps d'execution avec tas ou tatas
    pthread_t *threads = malloc(n * sizeof(pthread_t));

    if (threads == NULL) { //verifie l'allocation des threads
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    struct timespec debut;
    struct timespec fin;

    tas_lock_t verrou_tas;
    tatas_lock_t verrou_tatas;

    if (utiliser_tatas) { //initialise le verrou utilise
        tatas_init(&verrou_tatas);
    } else {
        tas_init(&verrou_tas);
    }

    int sections = TOTAL_SECTIONS / n;

    tas_args_t args_tas = { // prepare les arguments tas
        .nb_sections = sections,
        .verrou = &verrou_tas
    };

    tatas_args_t args_tatas = { //prepare les arguments tatas
        .nb_sections = sections,
        .verrou = &verrou_tatas
    };
    clock_gettime(CLOCK_MONOTONIC, &debut); //debut de l'enregistrement

    for (int i = 0; i < n; i++) {
        int resultat;

        if (utiliser_tatas) {
            resultat = pthread_create(
                &threads[i], NULL, thread_tatas, &args_tatas
            );
        } else {
            resultat = pthread_create(
                &threads[i], NULL, thread_tas, &args_tas
            );
        }

        if (resultat != 0) { //verifie que le thread a bien ete cree
            fprintf(stderr, "Erreur pthread_create\n");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < n; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            fprintf(stderr, "Erreur pthread_join\n");
            exit(EXIT_FAILURE);
        }
    }

    clock_gettime(CLOCK_MONOTONIC, &fin); // fin de l'enregistrement

    if (utiliser_tatas) {
        tatas_destroy(&verrou_tatas);
    } else {
        tas_destroy(&verrou_tas);
    }

    free(threads);

    return (fin.tv_sec - debut.tv_sec)+ (fin.tv_nsec - debut.tv_nsec) / 1000000000.0;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Utilisation : %s nombre_threads\n", argv[0]);
        return EXIT_FAILURE;
    }

    int n = atoi(argv[1]);

    if (n <= 0 || n > TOTAL_SECTIONS) {
        fprintf(stderr, "Nombre de threads invalide\n");
        return EXIT_FAILURE;
    }

    double temps_tas = mesurer(n, 0);
    double temps_tatas = mesurer(n, 1);
    printf("%.6f,%.6f\n", temps_tas, temps_tatas);
    return EXIT_SUCCESS;
}