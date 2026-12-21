"""Possible abelian label groups for constant block sums on 16 points."""
from functools import lru_cache, reduce
from itertools import combinations, product
from operator import xor

from constant_sums import (capacity, feasible, matching, partitions, place,
                           test_triples, types, ways, weight, width)


def pair_width(m):
    """Lower bound on two-point sums, before truncating at p."""
    r = len(m)
    s = sum(x >= 2 for x in m)
    return max(2*r-3, r+s-1 if s else 0)


def threshold(p, m):
    """Return a necessary minimum matching size, or zero to reject m."""
    r = len(m)
    if r > p or capacity(m) < 4*p:
        return 0
    for x in set(m):
        v = list(m)
        v.remove(x)
        if x > 1:
            v.append(x-1)
        if capacity(v) < 4*min(p, pair_width(v)):
            return 0
    if 2*r-5 >= p and m[0] <= 8:
        return 5 if capacity(m) >= 5*p else 0
    return 4


def canonical(n):
    p = len(n)
    return n == min(tuple(n[(i*u+v) % p] for i in range(p))
                    for v in range(p) if n[v] == n[0]
                    for u in range(1, p) if n[(u+v) % p] == n[1])


@lru_cache(None)
def bound(n, b):
    """Upper bound on a packing of type b with class sizes n."""
    result = ways(n, b)
    for i, (r, k) in enumerate(zip(n, b)):
        if not 0 < k < r:
            continue
        if k == 1 or k == r-1:
            result = min(result, ways(n, b)//r)
        smaller = n[:i] + (r-1,) + n[i+1:]
        through = b[:i] + (k-1,) + b[i+1:]
        result = min(result, r*bound(smaller, through)//k,
                     r*bound(smaller, b)//(r-k))
    return result


def degree_constraints(n, blocks, d=None):
    """Rows for aggregate degrees and upper bounds on each type."""
    for b in blocks:
        yield 0, [int(b == y) for y in blocks], bound(n, b)
    for k in range(5):
        for t in types(n, k):
            count = ways(n, t)
            lo = (d or 256, 80, 20, 4, 0)[k]*count
            hi = (d or 257, 81, 22, 6, 1)[k]*count
            if k == 1 and d:
                hi = min(hi, lo + 5*(d-256))
            yield lo, [ways(b, t) for b in blocks], hi


def possible(n, c, d):
    p = len(n)
    blocks = [b for b in types(n, 5) if weight(b) % p == c]
    rows = list(degree_constraints(n, blocks, d))
    for t in types(n, 3):
        q = ways(n, t)
        rest = [a-v for a, v in zip(n, t)]
        hi = matching(rest, c-weight(t))*q
        rows.append((4*q, [ways(b, t) for b in blocks], hi))
    if not feasible(rows):
        return False
    if n == (6, 6, 4):
        # Either one pair in the last class has degree at least 21
        # or that class contains at most one point of degree 81.
        edges = [ways(b, (0, 0, 2)) for b in blocks]
        points = [b[2] for b in blocks]
        return (feasible(rows + [(121, edges, 132)]) or
                feasible(rows + [(320, points, 321)]))
    return True


def primes():
    parts = [m for m in partitions(16) if len(m) > 1]
    assert len(parts) == 230 and max(map(capacity, parts)) == 120
    assert {m for m in parts if 4*width(m) <= capacity(m)} == {(8, 8), (15, 1)}
    print('prime, histograms, canonical after matching, passing triples')
    final = set()
    for p in (2, 3, 5, 7, 11, 13, 17, 19, 23, 29):
        histograms = reduced = passed = 0
        for m in parts:
            if m == (15, 1) or (m == (8, 8) and p >= 5):
                continue
            need = threshold(p, m)
            if not need:
                continue
            for n in place(p, m):
                histograms += 1
                if any(matching(n, k) < need for k in range(p)):
                    continue
                if not canonical(n):
                    continue
                reduced += 1
                for c in range(p):
                    if not test_triples(n, c, 4):
                        continue
                    passed += 1
                    if p == 17:
                        assert max(n) == 1
                        continue
                    for d in (256, 257):
                        if possible(n, c, d):
                            final.add((n, c, d))
        print(p, histograms, reduced, passed)
    assert final == ({((8, 8), c, d) for c in range(2) for d in (256, 257)}
                     | {((6, 5, 5), c, 257) for c in range(3)}
                     | {((6, 5, 5), 0, 256)})

    # Deleting one of 257 zero-sum blocks would have to remove
    # precisely the five points with degree 81.
    points = set(range(17)) - {1}
    zero = [b for b in combinations(points, 5) if sum(b) % 17 == 0]
    high = {i for i in points if sum(i in b for b in zero) == 81}
    assert len(zero) == 257 and high == {0, 4, 5, 7, 13}
    assert sum(high) % 17 != 0


def compositions(k, r):
    if r == 1:
        yield (k,)
    else:
        for i in range(k+1):
            for tail in compositions(k-i, r-1):
                yield (i,) + tail


def lifts(p, q, base):
    """Lift multiplicities mod p to multiplicities mod pq."""
    for m in base:
        for rows in product(*(compositions(k, q) for k in m)):
            n = tuple(rows[j][i] for i in range(q) for j in range(p))
            if (p, q) == (2, 3) and sorted(sum(n[i::3]) for i in range(3)) != [5, 5, 6]:
                continue
            yield n


def composite():
    n = (4,)*4
    klein = [b for b in types(n, 5)
             if not reduce(xor, (i for i, v in enumerate(b) if v % 2), 0)]
    assert not feasible(list(degree_constraints(n, klein)))
    print('order, lifts, passing triples, total capacity at least 256')
    binary = [(8, 8)]
    ternary = [(6, 5, 5), (5, 6, 5), (5, 5, 6)]
    for p, q, base in ((2, 2, binary), (2, 3, binary),
                       (3, 3, ternary), (4, 2, [(4,)*4])):
        tested = passed = 0
        left = []
        for n in lifts(p, q, base):
            tested += 1
            if not test_triples(n, 0, 4):
                continue
            passed += 1
            size = sum(bound(n, b) for b in types(n, 5)
                       if weight(b) % (p*q) == 0)
            if size >= 256:
                left.append(n)
        print(p*q, tested, passed, len(left))
        expected = {4: [(4,)*4], 6: [], 9: [], 8: [(2,)*8]}
        assert left == expected[p*q]

    # Separate the two points labelled 0, indexing one by 8.
    n = (1,) + (2,)*7 + (1,)
    blocks = [b for b in types(n, 5) if weight(b) % 8 == 0]
    assert len(blocks) == 84
    assert not feasible(list(degree_constraints(n, blocks)))


if __name__ == '__main__':
    primes()
    composite()
