#ifndef SEM_TATAS_H
#define SEM_TATAS_H

#include "tatas.h"

typedef struct {
    int value;
    tatas_lock_t lock;
} sem_tatas_t;

static inline void sem_tatas_init(sem_tatas_t *s, int value) {
    s->value = value;
    tatas_init(&s->lock);
}

static inline void sem_tatas_destroy(sem_tatas_t *s) {
    tatas_destroy(&s->lock);
}

static inline void sem_tatas_wait(sem_tatas_t *s) {
    while (1) {
        tatas_lock(&s->lock);

        if (s->value > 0) {
            s->value--;
            tatas_unlock(&s->lock);
            return;
        }

        tatas_unlock(&s->lock);
    }
}

static inline void sem_tatas_post(sem_tatas_t *s) {
    tatas_lock(&s->lock);
    s->value++;
    tatas_unlock(&s->lock);
}

#endif
#ifndef SEM_TATAS_H
#define SEM_TATAS_H

#include "tatas.h"

typedef struct {
    int value;
    tatas_lock_t lock;
} sem_tatas_t;

static inline void sem_tatas_init(sem_tatas_t *s, int value) {
    s->value = value;
    tatas_init(&s->lock);
}

static inline void sem_tatas_destroy(sem_tatas_t *s) {
    tatas_destroy(&s->lock);
}

static inline void sem_tatas_wait(sem_tatas_t *s) {
    while (1) {
        tatas_lock(&s->lock);

        if (s->value > 0) {
            s->value--;
            tatas_unlock(&s->lock);
            return;
        }

        tatas_unlock(&s->lock);
    }
}

static inline void sem_tatas_post(sem_tatas_t *s) {
    tatas_lock(&s->lock);
    s->value++;
    tatas_unlock(&s->lock);
}

#endif