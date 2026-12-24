"""Slow reference solver: python3 brute.py {1|2} < input

Follows the statement literally. It plays every shot cell by cell, trying
every length, and keeps the least distance per layout after each number of shots.
"""
import sys


def play(n, m, white, balls, dr, dc, limit, part):
    """Yield (length, white, balls) for every legal length of one shot."""
    rest = set(balls)
    r, c = white
    moving = "W"
    white = None
    strikes = 0
    for dist in range(1, limit + 1):
        if not (0 <= r + dr < n and 0 <= c + dc < m):
            dr, dc = -dr, -dc
        r, c = r + dr, c + dc
        if r in (0, n - 1) and c in (0, m - 1):
            if moving == "B" and (part == 2 or strikes == 1):
                yield dist, white, frozenset(rest)
            return
        if (r, c) in rest or (r, c) == white:
            # Stopping here would leave two balls in one cell.
            strikes += 1
            struck = "W" if (r, c) == white else "B"
            if struck == "W":
                white = None
            else:
                rest.remove((r, c))
            if moving == "W":
                white = (r, c)
            else:
                rest.add((r, c))
            moving = struck
        elif part == 2 or strikes == 0:
            if moving == "W":
                yield dist, (r, c), frozenset(rest)
            else:
                yield dist, white, frozenset(rest | {(r, c)})


def solve(n, m, white, balls, x, part):
    best = {(white, frozenset(balls)): 0}
    layer = dict(best)
    shots = 0
    while layer:
        if any(not b for _, b in layer):
            return shots
        shots += 1
        new = {}
        for (w, b), used in layer.items():
            for dr in (-1, 0, 1):
                for dc in (-1, 0, 1):
                    if dr == dc == 0:
                        continue
                    for dist, *s in play(n, m, w, b, dr, dc, 2 * x - used, part):
                        s = tuple(s)
                        if used + dist < best.get(s, 10**9):
                            best[s] = new[s] = used + dist
        layer = new
    return -1


def main():
    part = int(sys.argv[1])
    data = iter(map(int, sys.stdin.read().split()))
    for _ in range(next(data)):
        n, m = next(data), next(data)
        pts = [(next(data), next(data)) for _ in range(9)]
        print(solve(n, m, pts[0], pts[1:], next(data), part), flush=True)


if __name__ == "__main__":
    main()
