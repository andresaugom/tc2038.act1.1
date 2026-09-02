# Problem A — Inversion Counter

Counts pairs `(i, j)` with `i < j` and `A[i] > A[j]`, via merge sort
(counts cross-inversions during each merge). O(n log n) time, O(n) space.

## Build & run

```sh
gcc -std=c11 -O2 -o main main.c
./main < tests/1.in
```

## I/O

Input: `n` then `n` integers (whitespace/newline separated).
Output: one integer, the inversion count.

`first_attempt.c` is my original O(n²) CLI-args version, kept for reference only — not built or tested.

## First attempt

See `first_attempt.c`, this was my first implementation. 
