"""Reproduce the orbit counts and rigidity test in notes/projective-star.md."""
from collections import Counter
from itertools import combinations, permutations, product

P = 19
POINTS = range(P + 1)  # 19 denotes the point at infinity.


def mobius(a, b, c, d):
    def ratio(x, y):
        return x * pow(y, -1, P) % P if y % P else P
    return tuple(ratio(a*x+b, c*x+d) for x in range(P)) + (ratio(a, c),)


def projective_group():
    # Scale the bottom row to (0,1) or (1,d).
    squares = {x*x % P for x in range(1, P)}
    affine = [mobius(a, b, 0, 1) for a in squares for b in range(P)]
    other = [mobius(a, b, 1, d) for a, b, d in product(range(P), repeat=3)
             if (a*d-b) % P in squares]
    return affine + other


def orbits(group, size):
    index = {}
    representatives = []
    for t in combinations(POINTS, size):
        if t in index:
            continue
        orbit = {tuple(sorted(g[x] for x in t)) for g in group}
        for u in orbit:
            assert u not in index
            index[u] = len(representatives)
        representatives.append((t, len(orbit)))
    return representatives, index


def extend(third, images):
    """Propagate the images of 0, 1, 2 under a triple-system automorphism."""
    f = dict(enumerate(images))
    while True:
        old = f.copy()
        for a, b in combinations(old, 2):
            c, z = third[a, b], third[f[a], f[b]]
            if f.setdefault(c, z) != z:
                return None
        if len(set(f.values())) != len(f):
            return None
        if f == old:
            return f


def main():
    group = projective_group()
    assert len(set(group)) == len(group) == 3420
    assert all(sorted(g) == list(POINTS) for g in group)

    q, idx = orbits(group, 4)
    assert q == [((0, 1, 2, i), n) for i, n in
                 [(3, 1710), (4, 1710), (6, 285), (7, 855), (15, 285)]]
    for j in (2, 4):
        triples = [t for u, i in idx.items() if i == j for t in combinations(u, 3)]
        assert len(triples) == len(set(triples)) == 1140
    negate = lambda x: -x % P if x != P else P
    assert all(idx[tuple(sorted(map(negate, u)))] == 4 for u, i in idx.items() if i == 2)

    third = {(a, b): c for u, i in idx.items() if i == 2 and P in u
             for a, b, c in permutations(x for x in u if x != P)}
    assert len(third) == P*(P-1)
    possibilities = []
    for a, b in [(0, 1), (1, 0)]:
        for c in range(2, P):
            f = extend(third, (a, b, c))
            if f is not None:
                assert len(f) == P
                possibilities.append((a, b, c))
    assert possibilities == [(0, 1, 2)]
    print('Images of 0,1,2 when {0,1} is fixed setwise:', possibilities)

    blocks, _ = orbits(group, 5)
    assert len(blocks) == 6
    table = []
    for t, n in blocks:
        faces = Counter(idx[u] for u in combinations(t, 4))
        if not faces[2]:
            table.append((t, n, tuple(faces[i] for i in [0, 1, 3, 4])))
    assert table == [
        ((0, 1, 2, 3, 4), 3420, (2, 3, 0, 0)),
        ((0, 1, 2, 3, 9), 684, (5, 0, 0, 0)),
        ((0, 1, 2, 3, 10), 3420, (2, 1, 1, 1)),
        ((0, 1, 2, 3, 11), 3420, (1, 2, 2, 0)),
    ]
    assert [sum(n//12 * row[i] for _, n, row in table) for i in range(4)] == [
        1710, 1710, 855, 285]
    print('Required orbit counts:', [n//12 for _, n, _ in table])


if __name__ == '__main__':
    if not __debug__:
        raise SystemExit('Run without -O so all checks are active.')
    main()
