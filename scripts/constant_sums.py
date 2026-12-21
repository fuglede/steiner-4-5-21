"""Rule out nonconstant labellings with equal block sums on 17 points."""
from itertools import combinations, combinations_with_replacement
from math import comb, prod

import four_deletions


def partitions(size, limit=None):
    """Integer partitions, largest part first."""
    if size == 0:
        yield ()
        return
    for i in range(1, min(size, limit or size) + 1):
        for rest in partitions(size-i, i):
            yield (i,) + rest


def width(m):
    """Lower bound on the number of triple sums, truncated at p in the proof."""
    r, s, t = (sum(x >= j for x in m) for j in (1, 2, 3))
    options = []
    if r >= 3:
        options.append(3*r - 8)
    if r >= 2 and s:
        options.append(2*r + s - 4)
    if t:
        options.append(r + s + t - 2)
    return max(options)


def capacity(m):
    """Sum over residues of maximum matching sizes on all points."""
    return (sum(min(x, y) for x, y in combinations(m, 2))
            + sum(x//2 for x in m))


def place(p, m):
    """Put two largest parts at 0,1. Place equal remaining parts together."""
    n = [m[0], m[1]] + [0]*(p-2)

    def visit(i, free):
        if i == len(m):
            yield tuple(n)
            return
        k = m[i:].count(m[i])
        for labels in combinations(sorted(free), k):
            for a in labels:
                n[a] = m[i]
            yield from visit(i+k, free.difference(labels))
            for a in labels:
                n[a] = 0

    yield from visit(2, set(range(2, p)))


def weight(n):
    return sum(i*v for i, v in enumerate(n))


def possibilities(n):
    """Yield the exceptional point label z and block sum c."""
    p = len(n)
    total = weight(n) % p
    if p > 3:
        # After subtracting z, both total and c must vanish.
        if p == 17 and total:
            return
        labels = range(p) if p == 17 else [total*pow(17, -1, p) % p]
        for z in labels:
            if n[z]:
                yield z, 5*z % p
    else:
        for z, count in enumerate(n):
            if count:
                for c in range(p):
                    if ((107*total + z - 364*c) % p == 0
                            and (81*z + 27*total - 108*c) % p == 0):
                        yield z, c


def matching(n, target):
    """Maximum number of disjoint pairs with this sum."""
    result = 0
    for i, v in enumerate(n):
        j = (target - i) % len(n)
        if i < j:
            result += min(v, n[j])
        elif i == j:
            result += v//2
    return result


def test_triples(n, c, need=5):
    """Remove each triple of points in turn, then test the remaining labels."""
    labels = [i for i, x in enumerate(n) if x]
    free = list(n)
    for i, j, k in combinations_with_replacement(labels, 3):
        free[i] -= 1
        free[j] -= 1
        free[k] -= 1
        if min(free[i], free[j], free[k]) >= 0:
            if matching(free, c-i-j-k) < need:
                return False
        free[i] += 1
        free[j] += 1
        free[k] += 1
    return True


def ways(b, t):
    return prod(comb(x, y) for x, y in zip(b, t))


def types(n, k):
    for labels in combinations_with_replacement(range(len(n)), k):
        t = tuple(labels.count(i) for i in range(len(n)))
        if ways(n, t):
            yield t


def degree_rows(n, z, c):
    """Aggregate all degrees by the label multiplicities of the subset."""
    p = len(n)
    blocks = [b for b in types(n, 5) if weight(b) % p == c]
    ordinary = list(n)
    ordinary[z] -= 1
    for k in range(5):
        for t in types(n, k):
            q = ways(n, t)
            lo = (364, 107, 26, 5, 0)[k]*q
            hi = (364, 107, 27, 7, 1)[k]*q
            if k == 1:
                lo += t[z]
                hi += t[z]
            if k == 2:
                # A pair through the exceptional point has degree 27.
                lo += q - ways(ordinary, t)
            yield lo, [ways(b, t) for b in blocks], hi


def feasible(rows):
    """Solve nonnegative integer interval constraints, for p = 2 or 3 only."""
    size = len(rows[0][1])

    def visit(low, high):
        changed = True
        while changed:
            changed = False
            for lo, row, hi in rows:
                a = sum(w*x for w, x in zip(row, low))
                b = sum(w*x for w, x in zip(row, high))
                if a > hi or b < lo:
                    return False
                for i, w in enumerate(row):
                    if not w:
                        continue
                    # Compare with putting all other variables at their
                    # upper bounds or all at their lower bounds.
                    x = high[i] - (b-lo)//w
                    y = low[i] + (hi-a)//w
                    if x > low[i]:
                        low[i] = x
                        changed = True
                    if y < high[i]:
                        high[i] = y
                        changed = True
                    if low[i] > high[i]:
                        return False
        if low == high:
            return True
        i = min((i for i in range(size) if low[i] < high[i]),
                key=lambda i: high[i]-low[i])
        mid = (low[i] + high[i])//2
        left, right = high[:], low[:]
        left[i] = mid
        right[i] = mid + 1
        return visit(low[:], left) or visit(right, high[:])

    return visit([0]*size, [364]*size)


def main():
    parts = [m for m in partitions(17) if len(m) > 1]
    assert len(parts) == 296
    assert all(5*width(m) > capacity(m) for m in parts)
    assert max(map(capacity, parts)) == 136

    print('prime, histograms, choices of (histogram,z,c), passing triples')
    final = []
    for p in range(2, 28):
        if any(p % d == 0 for d in range(2, p)):
            continue
        histograms = choices = passed = 0
        for m in parts:
            if len(m) > p or 5*p > capacity(m):
                continue
            for n in place(p, m):
                histograms += 1
                for z, c in possibilities(n):
                    choices += 1
                    if not test_triples(n, c):
                        continue
                    passed += 1
                    if p in (2, 3):
                        assert not feasible(list(degree_rows(n, z, c)))
                    else:
                        assert n == (1,)*17 and (5*z-c) % p == 0
        print(p, histograms, choices, passed)
        final.append(passed)
    assert final == [3, 4, 0, 0, 0, 0, 17, 0, 0]
    # The last case has all distinct labels in F_17.
    four_deletions.main()


if __name__ == '__main__':
    main()
