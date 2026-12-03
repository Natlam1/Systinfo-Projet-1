#ifndef TAS_H
#define TAS_H

typedef struct {
    volatile int locked;
} tas_lock_t;

static inline int tas_xchg(int *addr, int val) {
    __asm__ __volatile__(
        "xchgl %0, %1"
        : "+r"(val), "+m"(*addr)
        :
        : "memory");

    return val;
}

static inline void tas_init(tas_lock_t *l) {
    l->locked= 0;
}

static inline void tas_destroy(tas_lock_t *l) {
    (void)l;
}

static inline void tas_lock(tas_lock_t *l){
    while (tas_xchg(&l->locked, 1) != 0) {
    }
}

static inline void tas_unlock(tas_lock_t *l) {
    tas_xchg(&l->locked, 0);
}

#endif