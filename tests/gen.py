"""Random tests: python3 gen.py SEED T N M XMIN XMAX [lines]

With "lines", numbered balls are only placed on lines that lead to a pocket,
which keeps most part 1 cases solvable.
"""
import random
import sys

seed, t, n, m, lo, hi = map(int, sys.argv[1:7])
lines = len(sys.argv) > 7
rng = random.Random(seed)
print(t)
for _ in range(t):
    cells = [(r, c) for r in range(n) for c in range(m)
             if not (r in (0, n - 1) and c in (0, m - 1))]
    good = [(r, c) for r, c in cells
            if r in (0, n - 1) or c in (0, m - 1)
            or r in (c, m - 1 - c) or n - 1 - r in (c, m - 1 - c)]
    balls = rng.sample(good if lines else cells, 8)
    white = rng.choice([p for p in cells if p not in balls])
    print(n, m)
    print(*(v for p in [white] + balls for v in p))
    print(rng.randint(lo, hi))
