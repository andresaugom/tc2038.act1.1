# Problem B — Minimum Meeting Rooms

Minimum rooms = maximum number of meetings overlapping at any instant.
Turns each meeting into a start (+1) and end (-1) event, sorts events by
time (end before start on ties, so back-to-back meetings share a room),
and sweeps to find the peak. O(m log m) time, O(m) space.

## Build & run

```sh
gcc -std=c11 -O2 -o main main.c
./main < tests/1.in
```

## I/O

Input: `m` then `m` lines of `start end`.
Output: one integer, the minimum rooms needed.
