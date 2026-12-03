# Makefile — LINFO1252 Projet 1
#   make        : compile tous les programmes
#   make test   : lance toutes les expériences (experiments.sh)
#   make clean  : supprime les exécutables et les fichiers générés
CC      = gcc
CFLAGS  = -Wall -Wextra -O0 -pthread
LDFLAGS = -pthread

P1    = src/part1
P2    = src/part2
TAS   = $(P2)/tas
TATAS = $(P2)/tatas

BINS = $(P1)/philosophes $(P1)/producer_consumer $(P1)/reader_writer \
       $(TAS)/philosophes_tas $(TAS)/producer_consumer_tas $(TAS)/reader_writer_tas \
       $(TATAS)/philosophes_tatas $(TATAS)/producer_consumer_tatas $(TATAS)/reader_writer_tatas \
       $(P2)/compare_lock_tas $(P2)/compare_lock_tatas

.PHONY: all test clean

all: $(BINS)

# Partie 1 : foo.c -> foo
$(P1)/%: $(P1)/%.c
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

# Partie 2 : on recompile aussi si un .h change
$(TAS)/%: $(TAS)/%.c $(TAS)/tas.h $(TAS)/sem_tas.h
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

$(TATAS)/%: $(TATAS)/%.c $(TATAS)/tatas.h $(TATAS)/sem_tatas.h
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

# Un seul compare_lock.c, compilé une fois par type de verrou
$(P2)/compare_lock_tas: $(P2)/compare_lock.c $(TAS)/tas.h
	$(CC) $(CFLAGS) -o $@ $< $(LDFLAGS)

$(P2)/compare_lock_tatas: $(P2)/compare_lock.c $(TATAS)/tatas.h
	$(CC) $(CFLAGS) -DUSE_TATAS -o $@ $< $(LDFLAGS)

test: all
	bash experiments.sh

clean:
	rm -f $(BINS)
	rm -rf results