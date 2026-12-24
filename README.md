# Cute Ball

*La – Code-A-Challenge, by Parasmani*

![Board sketch](Untitled.jpg)

Shane Wighton loves to play pool. He is playing a version in which he has to put
all 8 numbered balls in the pockets, but there is a catch. Every shot needs some
force on the cue, and Shane is very lazy: he does not want to spend more than `X`
units of force in total.

Find the **least number of shots** that clears the table within that force.

## The table

- The table is a grid of `N` rows and `M` columns. Cell `(r, c)` is row `r`,
  column `c`, counted from 0.
- The four corner cells are the pockets (`A`, `B`, `C`, `D` in the sketch).
- There is one white ball (`W`) and 8 numbered balls. All 9 start in different
  cells, and none starts in a pocket.

## A shot

Shane picks one of the 8 directions (horizontal, vertical or diagonal) and a real
force `Y > 0`. The cue passes all of it to the white ball. The shot then has
exactly `D = floor(2Y)` moves, and `D` must be at least 1. One ball moves at a
time, one cell per move:

1. **Cushion.** If the next cell is off the table, the ball reverses its direction
   and moves back the way it came. This also applies to diagonal moves. Reversing
   costs no move.
2. **Strike.** If the ball enters a cell that holds another ball, it stops there.
   The struck ball becomes the moving ball, with the same direction and the moves
   that are left. If no moves are left, two balls would share a cell, so the shot
   is **illegal**.
3. **Pocket.** If a numbered ball enters a pocket, it leaves the table and the shot
   ends at once. The unused moves are lost, but their force still counts. If the
   white ball enters a pocket, the shot is **illegal**.
4. Otherwise the shot ends when all `D` moves are used.

Illegal shots may not be played. The next shot starts from wherever the white ball
stopped. The forces of all shots must add up to at most `X`.

## The two parts

**Part 1.** Numbered balls may not hit each other. In each shot, either no ball is
struck, or the white ball strikes exactly one numbered ball and that ball goes into
a pocket in the same shot without touching any other ball, white included.

**Part 2.** Balls may hit each other freely, the white ball included, and a struck
ball does not have to reach a pocket.

## Input

The first line contains `T`, the number of test cases. Each test case has three
lines:

- `N M`
- 18 integers `r0 c0 r1 c1 ... r8 c8`: the cell of the white ball, then the cells
  of balls 1 to 8
- `X`

## Output

For each test case print the least number of shots, or `-1` if the table cannot be
cleared.

## Constraints

| | Part 1 | Part 2 |
|---|---|---|
| Test cases | `1 <= T <= 10` | `1 <= T <= 5` |
| Table | `3 <= N <= M <= 20` | `3 <= N <= M <= 5` |
| Time limit | 2 seconds | 10 seconds |

In both parts:

- `N * M >= 13`, so that 9 balls and 4 pockets fit
- `0 <= r < N` and `0 <= c < M`
- `8 <= X <= 5005`, and `X` is an integer

## Samples

### Part 1

Input ([samples/part1.in](samples/part1.in))

```
4
4 5
0 2 1 2 0 3 1 3 3 1 0 1 3 3 2 3 2 2
11
5 5
0 2 1 2 0 3 1 3 3 1 0 1 3 3 2 3 2 2
5005
4 5
0 3 1 3 1 4 1 1 0 1 2 1 1 2 3 1 3 3
12
4 5
0 3 1 3 1 4 1 1 0 1 2 1 1 2 3 1 3 3
13
```

Output

```
9
-1
11
10
```

**Case 1.** The table starts like this, with `#` for a pocket:

```
#  5  W  2  #
.  .  1  3  .
.  .  8  7  .
#  4  .  6  #
```

These 9 shots use 21 moves, which is a force of 10.5:

| Shot | White from | Direction | Moves | Result |
|---|---|---|---|---|
| 1 | (0,2) | left | 2 | ball 5 potted, white at (0,1) |
| 2 | (0,1) | right | 3 | ball 2 potted, white at (0,3) |
| 3 | (0,3) | down-left | 3 | ball 1 potted, white at (1,2) |
| 4 | (1,2) | down-right | 2 | ball 7 potted, white at (2,3) |
| 5 | (2,3) | down-left | 1 | nothing struck, white at (3,2) |
| 6 | (3,2) | left | 2 | ball 4 potted, white at (3,1) |
| 7 | (3,1) | right | 3 | ball 6 potted, white at (3,3) |
| 8 | (3,3) | up-left | 3 | ball 8 potted, white at (2,2) |
| 9 | (2,2) | up-right | 2 | ball 3 potted, white at (1,3) |

**Case 2.** On a 5x5 table, no straight line from ball 1 at (1,2) leads to a pocket,
so in part 1 it can never be potted.

**Cases 3 and 4.** The balls are the same. With `X = 13` there is a 10-shot
solution, but with `X = 12` an extra shot is needed to save force.

### Part 2

Input ([samples/part2.in](samples/part2.in))

```
4
5 5
0 2 1 2 0 3 1 3 3 1 0 1 3 3 2 3 2 2
5005
3 5
1 4 1 2 1 3 2 1 1 0 2 3 0 1 1 1 0 3
8
3 5
1 4 1 2 1 3 2 1 1 0 2 3 0 1 1 1 0 3
17
3 5
1 4 1 2 1 3 2 1 1 0 2 3 0 1 1 1 0 3
18
```

Output

```
13
-1
18
17
```

Case 1 is the table that was impossible in part 1.

<details>
<summary><b>Solution (spoiler)</b></summary>

Using a force of exactly `D / 2` is always best, so the force limit is a limit of
`2X` moves in total.

**Shots.** A shot pots at most one ball, so the answer is `8 + k`, where `k` is the
number of shots that pot nothing. Try `k = 0, 1, 2, ...` and keep, for every state,
the least number of moves that reaches it. Within one `k`, potting shots only go to
states with fewer balls, so states are processed from 8 balls down to 0. The other
shots lead to round `k + 1`. The first `k` that clears the table gives the answer.
If a round has no new or cheaper state, the answer is `-1`.

**Pruning.** Each ball left needs at least 2 moves, one to reach it and one to pot
it. A state with `b` balls left is dropped if its moves plus `2b` exceed `2X`.

**Part 1 states.** Balls never move without being potted, so a state is the set of
balls left and the white cell: at most `2^8 * 400 = 102,400`.

**Part 2 states.** The numbers on the balls do not matter, so a state is the set of
occupied cells and the white cell. A 5x5 table has 21 playable cells, which gives at
most `21 * (C(20,0) + ... + C(20,8)) = 5,542,950` states. On a 20x20 table the same
count is above `10^15`, which is why part 2 is limited to 5x5.

**Code:** [part1.cpp](part1.cpp) and [part2.cpp](part2.cpp).
`sh tests/compare.sh` runs the samples and compares both programs with a simple
reference solver on random small tables.

</details>

## Notes

1. The question is inspired by StuffMadeHere.
2. Tags: implicit graph, shortest path, bitmask.
3. For more contact: parasmani.thakur321@gmail.com
