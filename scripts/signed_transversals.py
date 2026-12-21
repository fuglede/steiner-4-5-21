"""Integer image of the transversal coverage equations for C2 and C4."""
from collections import Counter
from itertools import combinations

from antipodal import (alternating, check, faces, image, pair, rank,
                       representatives, weight)


def columns(reps, k, l, r):
    """Lists of row indices for the inclusion matrix from l-sets to k-sets."""
    index = {image(x, s): i for i, x in enumerate(reps[k])
             for s in range(0, 4, r)}
    return [[index[y] for y in combinations(x, k)] for x in reps[l]]


def rank3(cols):
    """Eliminate over F3, representing a vector by its 1 and 2 positions."""
    basis = {}
    for c in cols:
        u = v = 0
        for i in c:
            z = 1 << i
            if u & z:
                u ^= z
                v ^= z
            elif v & z:
                v ^= z
            else:
                u |= z
        while u or v:
            i = (u | v).bit_length()-1
            if v >> i:
                u, v = v, u
            if i not in basis:
                basis[i] = u, v
                break
            x, y = basis[i]
            # Subtract the pivot (x,y). 1-2 = 2 and 2-1 = 1.
            a, b = u | v, x | y
            u, v = ((u & ~b) | (y & ~a) | (v & x),
                    (v & ~b) | (x & ~a) | (u & y))
            assert not (u & v) and (u | v).bit_length() <= i
    return len(basis)


def weight4(x, r):
    if r == 1:
        return sum(x) % 4
    j = sum(v//2 % 2 for v in x)
    return min(j, 4-j)


def nine_points():
    """Rank over F5 for the ordinary 4 vs 5 inclusion matrix on nine points."""
    index = {x: i for i, x in enumerate(combinations(range(9), 4))}
    basis = {}
    for y in combinations(range(9), 5):
        row = [0]*len(index)
        for t in faces(y):
            row[index[t]] = 1
        for i in range(len(row)):
            if not row[i]:
                continue
            if i not in basis:
                basis[i] = [a*pow(row[i], -1, 5) % 5 for a in row]
                break
            row = [(a-row[i]*b) % 5 for a, b in zip(row, basis[i])]
    assert len(basis) == 125


def ranks(r):
    reps = check(r)
    reps[1] = representatives(1, r)
    reps[2] = representatives(2, r)
    a = columns(reps, 4, 5, r)
    m = len(reps[4])
    b = rank3(columns(reps, 2, 4, r))
    c = rank3(a)
    print('order', 4//r, 'modulo 3 ranks', b, c)
    assert b+c == m

    w = weight if r == 1 else alternating
    v = [weight4(x, r) for x in reps[4]]
    assert all(v[i] == weight4(image(x, r), r) for i, x in enumerate(reps[4]))
    assert all(sum(v[i] for i in col) % 4 == 0 for col in a)
    assert sum(v) % 4 == 0
    points = columns(reps, 1, 4, r)
    extra = rank(sum_toggle(t) | ((v[j] % 2) << len(reps[1]))
                 for j, t in enumerate(points))
    d = columns(reps, 3, 5, r)
    stacked = []
    for col, triples in zip(a, d):
        s = sum(w(reps[4][i]) for i in col)
        assert s % 2 == 0
        packed = sum_toggle(col) | (sum_toggle(triples) << m)
        stacked.append(packed | ((s//2 % 2) << (m+len(reps[3]))))
    k = rank(stacked)
    print('order', 4//r, 'binary ranks for the lift', k, extra)
    assert k+extra == m
    return reps


def sum_toggle(row):
    x = 0
    for i in row:
        x ^= 1 << i
    return x


def cyclic_stars(reps):
    """Classify paired stars invariant under a particular regular C20."""
    index = {image(t, s): i for i, t in enumerate(reps[3]) for s in range(4)}
    # In addition to turning each cycle, shift the cycle labels by one.
    def shift(x, k):
        y = tuple((i+4*k) % 20 for i in x)
        return min(image(y, s) for s in range(4))

    options = []
    rows = [set() for _ in reps[3]]
    for x in reps[4]:
        qs = [shift(x, j) for j in range(5)]
        if min(qs) != x:
            continue
        assert len(set(qs)) == 5
        ts = {index[t] for q in qs for t in faces(q)}
        if len(ts) == 20:
            for t in ts:
                rows[t].add(len(options))
            options.append((ts, qs))
    conflicts = [set().union(*(rows[t] for t in ts)) for ts, _ in options]

    def visit(todo, available, quads):
        if not todo:
            yield quads
            return
        i = min(todo, key=lambda t: len(rows[t] & available))
        for j in sorted(rows[i] & available):
            ts, qs = options[j]
            yield from visit(todo-ts, available-conflicts[j], quads+qs)

    counts = Counter()
    for quads in visit(set(range(len(rows))), set(range(len(options))), []):
        assert len(quads) == 60
        expanded = {image(q, s) for q in quads for s in range(4)}
        assert len(expanded) == 240
        assert Counter(t for q in expanded for t in faces(q)) == Counter(
            t for t in combinations(range(20), 3) if len(set(map(pair, t))) == 3)
        w = sum(map(weight, quads)) % 2
        v = sum(weight4(q, 1) for q in quads) % 4
        mono = sum(all(i % 4 < 2 for i in q) for q in expanded)
        counts[w, v, mono % 2] += 1
    print('paired C20 stars by binary test, mod 4 test, section parity', counts)
    assert counts == {(0, 0, 0): 8, (0, 2, 1): 10}


if __name__ == '__main__':
    nine_points()
    ranks(2)
    cyclic_stars(ranks(1))
