# DSA Tracker

Log every attempt here. This is what turns 200 problems seen into 200 problems you can actually solve — without it, the schedule alone doesn't work.

Fill in one row per attempt (Sunday redos and Saturday timed-redos get their own row too, linked back to the original).

**Current anchor: restarted from the first problem on 2027-01-01.** Mon W1 = Jan 1. Earlier runs are under the "Attempt history" headings below.

## Attempts (from 2027-01-01)

| Date | Day | Problem | Pattern | Solved Unaided (Y/N) | Time Taken | Peeked at Solution (Y/N) | Revisit Date | Notes / Trick |
|---|---|---|---|---|---|---|---|---|

## Weakest patterns (update as you go)

Running list of patterns that keep needing revisits — pull from here for catch-up days and the Weeks 27–28 mock-interview pool.

- Arrays & Hashing (from attempts before the 2027 restart): Contains Duplicate and Valid Anagram were both not solved unaided — pay extra attention to this pattern in Weeks 1–2 (from Jan 1).

## Revisit queue

Problems flagged "revisit in 4 days" — check this before starting each day's new problem. Emptied on the 2027-01-01 restart.

| Problem | Flagged on | Revisit by | Done? |
|---|---|---|---|

## Attempt history (2026-10-05 to 2026-10-28)

| Date | Day | Problem | Pattern | Solved Unaided (Y/N) | Time Taken | Peeked at Solution (Y/N) | Revisit Date | Notes / Trick |
|---|---|---|---|---|---|---|---|---|
| 2026-10-08 | Day 1 (Mon W1) | Contains Duplicate | Arrays & Hashing | N (user had the set idea; assistant explained approach and filled notebook at user's request) | — | Y | 2026-10-12 | Hash set for "seen before?": O(1) membership. Check before add, so you can return early. One-liner: `len(set(nums)) < len(nums)`. O(n) time / O(n) space. |
| 2026-10-27 | Revisit | Contains Duplicate | Arrays & Hashing | Self-reported Y (not saved to repo) | — | — | — | Revisit from the 2026-10-08 attempt. |
| 2026-10-27 | Wed W1 | Two Sum | Arrays & Hashing | N (notebook written by assistant at user's request) | — | Y | 2026-10-31 | Hash map value → index. For each x, check whether `target - x` is already in the map *before* storing x. That handles the same-element case. O(n) time / O(n) space. |
| 2026-10-27 | Thu W1 | Group Anagrams | Arrays & Hashing | Y (brute force, own code) | — | N | 2026-10-31 | Correct but O(n^2 * k log k): about 200 s at n = 10^4, so TLE. Redo with the sorted word as a dict key, one pass. |
| 2026-10-28 | Fri W1 | Top K Frequent Elements | Arrays & Hashing | Y (own code) | — | N | — | Frequency dict, then `sorted(freq, key=freq.get, reverse=True)[:k]`. O(n + m log m). The follow-up wants O(n): bucket sort by count. |

Still open in the revisit queue at the restart: Two Sum, Group Anagrams (optimal version).

## Attempt history (first run, abandoned 2026-09-22)

Kept for reference — these are still useful data on what didn't stick (Arrays & Hashing frequency-counting pattern), even though the streak reset.

| Date | Day | Problem | Pattern | Solved Unaided (Y/N) | Time Taken | Peeked at Solution (Y/N) | Revisit Date | Notes / Trick |
|---|---|---|---|---|---|---|---|---|
| 2026-09-16 | Mon W1 | Contains Duplicate | Arrays & Hashing | SKIPPED | — | — | catch-up | Never attempted before streak reset |
| 2026-09-18 | Day 1 (re-anchored) | Valid Anagram | Arrays & Hashing | N (assistant-provided) | — | Y | 2026-09-22 | O(1) length-mismatch rejection; fixed 26-slot counter array gives O(1) space instead of O(n) hash map for bounded alphabets. Never redone unaided before streak reset. |
