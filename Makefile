CC = gcc
CFLAGS = -Wall -Wextra -O0
LDLIBS = -pthread

SOURCES = $(wildcard src/part1/*.c) \
          $(wildcard src/part2/*.c) \
          $(wildcard src/part2/tas/*.c) \
          $(wildcard src/part2/tatas/*.c)

PROGRAMS = $(SOURCES:.c=)

all: $(PROGRAMS)

%: %.c
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS)

test: all
	bash experiments.sh

clean:
	rm -f $(PROGRAMS)
	rm -rf results

.PHONY: all test clean