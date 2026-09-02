# Problem C — Budgeted Study Plan (0/1 Knapsack)

Standard 0/1 knapsack dynamic programming, rolled into a 1D array of size
`T + 1` (iterating the budget downward per item keeps each item used at
most once). O(n·T) time, O(T) space.

## Build & run

```sh
gcc -std=c11 -O2 -o main main.c
./main < tests/1.in
```

## I/O

Input: `n T` then `n` lines of `time value`.
Output: one integer, the maximum achievable value.

`first_attempt.c` is my complete original branch-and-bound CLI-args version, kept for reference only — not built or tested.

## First attempt

See `first_attempt.c`, this was my first implementation. 
