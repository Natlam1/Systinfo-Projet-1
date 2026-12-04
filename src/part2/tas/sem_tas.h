#ifndef SEM_TAS_H
#define SEM_TAS_H

#include "tas.h"

typedef struct {
    int value;
    tas_lock_t lock;
} sem_tas_t;

static inline void sem_tas_init(sem_tas_t *s, int value) { // Initialise le semaphore avec une valeur
    s->value =value;
    tas_init(&s->lock);
}

static inline void sem_tas_destroy(sem_tas_t *s) { // termine le verrou
    tas_destroy(&s->lock);
}

static inline void sem_tas_wait(sem_tas_t *s) { //Attend l'autorisation
    while (1) {
        tas_lock(&s->lock); // On verouille pour eviter les acces simultanes

        if (s->value > 0) { //Verifie si une autorisation est dispo
            s->value--;
            tas_unlock(&s->lock);
            return;
        }

        tas_unlock(&s->lock);
    }
}

static inline void sem_tas_post(sem_tas_t *s) { // On ajoute une autorisation
    tas_lock(&s->lock);
    s->value++;
    tas_unlock(&s->lock);
}

#endif
