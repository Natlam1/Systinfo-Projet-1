#ifndef TAS_H
#define TAS_H

typedef struct {
    volatile int locked;
} tas_lock_t;

static inline int tas_xchg(volatile int *addr, int val) { //on echange les valeurs de *addr et val entre eux et on retourne l'ancienne valeur de addr
    __asm__ __volatile__(
        "xchgl %0, %1"
        : "+r"(val), "+m"(*addr)
        :
        : "memory");

    return val;
}

static inline void tas_init(tas_lock_t *l) { // initialise le verrou
    l->locked= 0;
}

static inline void tas_destroy(tas_lock_t *l) { //termine le verrou
    (void)l;
}

static inline void tas_lock(tas_lock_t *l){ // Ferme le verrou et boucle si le verrou est deja fermé
    while (tas_xchg(&l->locked, 1) != 0) {
    }
}

static inline void tas_unlock(tas_lock_t *l) { // Ouvre le verrou
    tas_xchg(&l->locked, 0);
}

#endif