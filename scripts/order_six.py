"""Reproduce the two reductions in notes/order-six.md."""

from collections import Counter
from itertools import combinations, permutations, product


def cyclic():
    # The nine transpositions are labelled by three triples.
    # A shift of the index within every triple adds 1 to the colour.
    def shift(i, t):
        return 3*(i//3) + (i+t) % 3

    edges = list(combinations(range(9), 2))
    def move(e, t):
        return tuple(sorted(shift(i, t) for i in e))

    reps = [e for e in edges if e == min(move(e, t) for t in range(3))]
    assert len(reps) == 12

    def colour(word):
        return {move(e, t): (a+t) % 3
                for e, a in zip(reps, word) for t in range(3)}

    # For each possible value at a representative edge, tabulate
    # the endpoints of the translate of colour zero.
    parity = [[sum(1 << i for i in move(e, -a)) for a in range(3)]
              for e in reps]

    def words(j, v, odd):
        if j == len(reps):
            if not odd:
                yield v
            return
        for a in range(3):
            yield from words(j+1, v+(a,), odd ^ parity[j][a])

    def images(word):
        c = colour(word)
        for p in permutations(range(3)):
            for u, v, m in product(range(3), range(3), (1, -1)):
                offsets = (0, u, v)
                f = [3*p[i//3] + (m*i+offsets[i//3]) % 3 for i in range(9)]
                out = [m*c[tuple(sorted(f[i] for i in e))] for e in reps]
                yield tuple((a-out[0]) % 3 for a in out)

    valid = set(words(1, (0,), parity[0][0]))
    assert len(valid) == 2754
    unseen = valid.copy()
    sizes = Counter()
    while unseen:
        orbit = set(images(min(unseen)))
        assert orbit <= unseen
        sizes[len(orbit)] += 1
        unseen -= orbit
    assert sizes == {108: 24, 54: 2, 36: 1, 18: 1}
    print("C6:", 3*len(valid), "even colourings,", sum(sizes.values()), "classes")


def symmetric():
    # Each of the two regular orbits has labels (side, index) in
    # {0,1} x Z/3. Rotation adds 1. Reflection swaps sides and negates.
    points = range(12)
    def action(x, t, s):
        return 6*(x//6) + 3*((x//3 % 2) ^ s) + (t + (-x if s else x)) % 3

    def orbit(block):
        return {tuple(sorted(action(x, t, s) for x in block))
                for t in range(3) for s in range(2)}

    blocks = []
    quadr = []
    index = {}
    seen = set()
    for b in combinations(points, 5):
        if b in seen:
            continue
        members = orbit(b)
        seen.update(members)
        faces = {q for z in members for q in combinations(z, 4)}
        if len(faces) != 30:
            continue
        for z in members:
            index[z] = len(blocks)
        blocks.append(b)
        quadr.append(faces)
    assert len(blocks) == 72

    # A commuting permutation is determined by the two images of 0,6,
    # chosen in different regular orbits.
    maps = []
    for u, v in product(points, repeat=2):
        if u//6 == v//6:
            continue
        f = {action(i, t, s): action(j, t, s)
             for i, j in [(0, u), (6, v)] for t in range(3) for s in range(2)}
        maps.append([index[tuple(sorted(f[x] for x in b))] for b in blocks])
    assert len(maps) == 72

    def canonical(v):
        return all(sorted(g[i] for i in v) >= v for g in maps)

    def visit(v, candidates):
        if len(v) == 6:
            if canonical(v):
                yield v
            return
        for j, i in enumerate(candidates):
            if len(candidates)-j < 6-len(v):
                break
            w = v+[i]
            # Every prefix of a lexicographically least list is least.
            if len(w) <= 3 and not canonical(w):
                continue
            yield from visit(w, [k for k in candidates[j+1:]
                                 if quadr[i].isdisjoint(quadr[k])])

    counts = Counter()
    swaps = [tuple(sorted((i, action(i, 0, 1)))) for i in (0, 1, 2, 6, 7, 8)]
    for v in visit([], list(range(len(blocks)))):
        counts["all"] += 1
        left = sum(x < 6 for i in v for x in blocks[i])
        if min(left, 30-left) < 12:
            continue
        counts["points"] += 1
        degrees = Counter(e for i in v for z in orbit(blocks[i]) for e in combinations(z, 2))
        if max(degrees[e] for e in swaps) > 8:
            continue
        counts["pairs"] += 1
    assert counts == {"all": 8812, "points": 8809, "pairs": 8703}
    print("S3:", counts["all"], "classes,", counts["points"], "pass the point test,",
          counts["pairs"], "pass both tests")


if __name__ == "__main__":
    cyclic()
    symmetric()
