# TC2038 — Activity 1.1

Three problems, each solved with a different algorithm design technique
(divide & conquer, greedy, dynamic programming — see `report.md` for which
is which).

## Structure

```
problemA_inversions/    inversion counting
problemB_rooms/         minimum meeting rooms
problemC_knapsack/      0/1 knapsack (budgeted study plan)
report.md               algorithm write-up, complexity analysis
```

Each problem directory has its own `main.c`, a short `README.md`, and a
`tests/` folder with `.in`/`.expected` file pairs.

## Build & run

Each problem compiles standalone with gcc, no dependencies:

```sh
gcc -std=c11 -O2 -o problemA_inversions/main problemA_inversions/main.c
./problemA_inversions/main < problemA_inversions/tests/1.in
```

Same pattern for `problemB_rooms` and `problemC_knapsack`. All programs
read from stdin and write to stdout — see each problem's README for its
exact I/O format.

## Running all tests

```sh
./run_tests.sh
```

Builds all three binaries and diffs their output against every
`tests/*.expected` file.

## About vendor/algolib

This repo carries the same submodule scaffold I plan to use across assignments
(`vendor/algolib`, `.gitmodules`), but none of these three problems
actually use it. I kept it only for consistency with my other repos.
