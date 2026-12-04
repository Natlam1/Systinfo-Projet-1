#ifndef TATAS_H
#define TATAS_H

typedef struct {
    volatile int locked;
} tatas_lock_t;

static inline int tatas_xchg(volatile int *addr, int val) {
    __asm__ __volatile__(
        "xchgl %0, %1"
        : "+r"(val), "+m"(*addr)
        :
        : "memory");

    return val;
}

static inline void tatas_init(tatas_lock_t *l) {
    l->locked = 0;
}

static inline void tatas_destroy(tatas_lock_t *l) {
    (void)l;
}

static inline void tatas_lock(tatas_lock_t *l) {
    while (tatas_xchg(&l->locked, 1) != 0) {
        while (l->locked) { // Attend que le verrou soit libre avant de reessayer
        }
    }
}

static inline void tatas_unlock(tatas_lock_t *l) {
    tatas_xchg(&l->locked, 0);
}

#endif