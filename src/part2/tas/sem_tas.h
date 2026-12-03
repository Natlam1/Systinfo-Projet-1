#ifndef SEM_TAS_H
#define SEM_TAS_H

#include "tas.h"

typedef struct {
    int value;
    tas_lock_t lock;
} sem_tas_t;

static inline void sem_tas_init(sem_tas_t *s, int value) {
    s->value =value;
    tas_init(&s->lock);
}

static inline void sem_tas_destroy(sem_tas_t *s) {
    tas_destroy(&s->lock);
}

static inline void sem_tas_wait(sem_tas_t *s) {
    while (1) {
        tas_lock(&s->lock);

        if (s->value > 0) {
            s->value--;
            tas_unlock(&s->lock);
            return;
        }

        tas_unlock(&s->lock);
    }
}

static inline void sem_tas_post(sem_tas_t *s) {
    tas_lock(&s->lock);
    s->value++;
    tas_unlock(&s->lock);
}

#endif
#ifndef SEM_TAS_H
#define SEM_TAS_H

#include "tas.h"

typedef struct {
    int value;
    tas_lock_t lock;
} sem_tas_t;

static inline void sem_tas_init(sem_tas_t *s, int value) {
    s->value =value;
    tas_init(&s->lock);
}

static inline void sem_tas_destroy(sem_tas_t *s) {
    tas_destroy(&s->lock);
}

static inline void sem_tas_wait(sem_tas_t *s) {
    while (1) {
        tas_lock(&s->lock);

        if (s->value > 0) {
            s->value--;
            tas_unlock(&s->lock);
            return;
        }

        tas_unlock(&s->lock);
    }
}

static inline void sem_tas_post(sem_tas_t *s) {
    tas_lock(&s->lock);
    s->value++;
    tas_unlock(&s->lock);
}

#endif