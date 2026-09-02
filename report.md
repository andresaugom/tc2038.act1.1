# Report

## Problem A — Inversion Counter (Divide & Conquer)

**Summary.** Count pairs `(i, j)`, `i < j`, `A[i] > A[j]`, for `n` up to
2·10^5. Brute force is O(n²) and explicitly too slow.

**Algorithm.** Modified merge sort. Recursively sort the two halves, then
merge them; every time an element from the right half is placed before
the left half is exhausted, that right element is smaller than *all*
remaining left elements, so it forms `(mid - i)` inversions in one step.
Summing these across the recursion gives the total count.

**Pseudocode.**
```
count(A, lo, hi):
    if hi - lo <= 1: return 0
    mid = lo + (hi - lo) / 2
    inv = count(A, lo, mid) + count(A, mid, hi)
    inv += merge(A, lo, mid, hi)   # counts cross-inversions, sorts A[lo:hi]
    return inv

merge(A, lo, mid, hi):
    i = lo, j = mid, inv = 0
    for k in lo..hi:
        if i < mid and (j >= hi or A[i] <= A[j]):
            tmp[k] = A[i]; i += 1
        else:
            inv += mid - i         # A[j] is smaller than A[i..mid)
            tmp[k] = A[j]; j += 1
    A[lo:hi] = tmp[lo:hi]
    return inv
```

**Example.** `A = [2, 4, 1, 3, 5]`. Splitting into `[2,4]` and `[1,3,5]`:
merging finds `1` jumps ahead of `2,4` (+2 inversions), `3` jumps ahead of
`4` (+1). Total = 3, matching the expected output.

**Complexity.** Recurrence `T(n) = 2T(n/2) + O(n)` → **O(n log n)** time
(same as merge sort itself, plus O(1) extra work per merge step).
**Space:** O(n) for the temporary merge buffer, plus O(log n) recursion
stack.

---

## Problem B — Minimum Meeting Rooms (Greedy)

**Summary.** Given `m` intervals `(s_i, e_i)`, find the minimum number of
rooms so no two concurrent meetings share a room.

**Algorithm.** The minimum room count equals the maximum number of
meetings overlapping at any single instant. Convert each meeting into a
start event (+1 room) and an end event (−1 room), sort all `2m` events by
time — with end events ordered before start events at the same timestamp,
since a room freed at `t` can immediately host a meeting starting at `t`
— then sweep left to right tracking a running count; the greedy
choice is to always reuse a just-freed room rather than opening a new
one, which is optimal because it never leaves rooms idle. The peak value
is the answer.

**Pseudocode.**
```
events = []
for (s, e) in meetings:
    events.append((s, +1))
    events.append((e, -1))
sort events by (time, delta)   # delta=-1 sorts before +1 on ties

curr = 0, rooms = 0
for (t, d) in events:
    curr += d
    rooms = max(rooms, curr)
return rooms
```

**Example.** `(0,30), (5,10), (15,20)` → events sorted:
`0:+1, 5:+1, 10:-1, 15:+1, 20:-1, 30:-1`. Running count peaks at 2
(after `5:+1`), so the answer is 2.

**Complexity.** Dominated by sorting `2m` events: **O(m log m)** time.
**Space:** O(m) for the event array.

---

## Problem C — Budgeted Study Plan (Dynamic Programming)

**Summary.** Classic 0/1 knapsack: `n` modules each with `time[i]` and
`value[i]`, budget `T`, maximize total value without exceeding `T`.
Brute-force subset search is exponential and infeasible.

**Algorithm.** DP over budget. Let `dp[t]` = best value achievable with
time used ≤ `t`, considering modules processed so far. For each module,
update `dp` for `t` from `T` down to `time[i]` so each module is applied
at most once (the 0/1 constraint — an invariant maintained inductively:
after processing module `i`, `dp[t]` reflects the optimal subset of the
first `i` modules within budget `t`, using an untouched `dp[t]` from the
same pass whenever a smaller-index update hasn't yet reached it).

**Pseudocode.**
```
dp[0..T] = 0
for i in 0..n-1:
    for t from T downto time[i]:
        dp[t] = max(dp[t], dp[t - time[i]] + value[i])
return dp[T]
```

**Example.** Modules `(3,4), (4,5), (7,10)`, `T=10`. Taking modules 1 and
3: time 3+7=10, value 4+10=14 — better than any other combination within
budget, matching the expected output.

**Complexity.** Two nested loops over `n` and `T`: **O(n·T)** time. With
`n ≤ 2000`, `T ≤ 5000` that's ≤ 10^7 operations. **Space:** O(T) using
the rolled 1D `dp` array (vs. O(n·T) for the naive 2D table).
