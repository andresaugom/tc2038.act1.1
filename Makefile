CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -O2

PROBLEMS = problemA_inversions problemB_rooms problemC_knapsack

.PHONY: all test clean

all:
	@for p in $(PROBLEMS); do \
		$(CC) $(CFLAGS) -o $$p/main $$p/main.c; \
	done

test: all
	./run_tests.sh

clean:
	@for p in $(PROBLEMS); do rm -f $$p/main; done
