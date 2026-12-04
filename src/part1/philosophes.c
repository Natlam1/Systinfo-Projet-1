#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NB_CYCLES 1000000

typedef struct {
    int id;
    int n;
    pthread_mutex_t *fourchettes;
} philosophe_t;

void *philosopher(void *arg) { // Fct executee par chaque thread
    philosophe_t *p = arg;

    //Numero de la fourchette a gauche et a droite
    int g = p->id;
    int d = (p->id + 1) % p->n;
    
    //On prend toujours la fourchette avec le + petit nb en 1er
    int prem = g < d ? g : d;
    int deux = g < d ? d : g;

    for (int i = 0; i < NB_CYCLES; i++) {

        pthread_mutex_lock(&p->fourchettes[prem]);
        pthread_mutex_lock(&p->fourchettes[deux]);
        pthread_mutex_unlock(&p->fourchettes[prem]);
        pthread_mutex_unlock(&p->fourchettes[deux]);
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc !=2) {
        return 1;
    }

    int n = atoi(argv[1]);

    if (n < 2) {
        return 1;
    }

    pthread_t *threads = malloc(n * sizeof(pthread_t));
    pthread_mutex_t *fourchettes = malloc(n * sizeof(pthread_mutex_t));
    philosophe_t *philosophes = malloc(n * sizeof(philosophe_t));

    if (threads == NULL || fourchettes == NULL || philosophes == NULL) { // Verifie les allocs
        free(threads);
        free(fourchettes);
        free(philosophes);
        return 1;
    }

    for (int i = 0; i < n; i++) {
        pthread_mutex_init(&fourchettes[i], NULL);
    }

    for (int i = 0; i < n; i++){ // Initialise les infos et cree les threads
        philosophes[i].id = i;
        philosophes[i].n = n;
        philosophes[i].fourchettes = fourchettes;

        pthread_create(&threads[i], NULL, philosopher, &philosophes[i]);
    }

    for (int i = 0; i < n; i++) {
        pthread_join(threads[i], NULL);
    }
    for (int i = 0; i < n; i++) {
        pthread_mutex_destroy(&fourchettes[i]);
    }
    free(threads);
    free(fourchettes);
    free(philosophes);
    return 0;
}