"""Exact certificate for the seven-set bound in notes/four-blocks.md."""
from collections import defaultdict
from fractions import Fraction
from functools import lru_cache
from itertools import combinations, permutations
from math import factorial, gcd

# Canonical cell sizes of the configurations used without a private point.
# Each character is a hexadecimal digit. The last type has three blocks.
TYPES = [tuple(int(c, 16) for c in word) for word in """
b000023003200000 b001013003101000 b001022002201000 c000011202201000
c000012102111000 c000012102200100 c000022002200001 c001011101112000
c001012002101001 d000001201111100 d000011101110110 d000011101111001
d001011001101002 e0020221
""".split()]
N = len(TYPES) + 1
BASIS = [tuple(int(i == j) for j in range(N)) for i in range(N)]
ZERO = (0,) * N


def add(a, b, weight=1):
    assert len(a) == len(b)
    return tuple(x + weight*y for x, y in zip(a, b))


@lru_cache(None)
def relabellings(r):
    return [tuple(sum(1 << p[i] for i in range(r) if j >> i & 1)
                  for j in range(1 << r)) for p in permutations(range(r))]


def delete(v, i):
    # Merge cells differing only at bit i.
    return tuple(v[k] + v[k | i] for k in range(len(v)) if not k & i)


@lru_cache(None)
def embeddings(v):
    """Number of permutations taking all the indicated sets to blocks."""
    assert sum(v) == 21
    r = len(v).bit_length() - 1
    if r == 0:
        return add(ZERO, BASIS[0], factorial(21))
    bits = [1 << i for i in range(r)]
    for i in bits:
        assert sum(a for k, a in enumerate(v) if k & i) == 5
    for i, j in combinations(bits, 2):
        overlap = sum(x for k, x in enumerate(v) if k & i and k & j)
        if overlap == 5:
            return embeddings(delete(v, i))
        if overlap == 4:
            return ZERO

    for i in bits:
        if v[i] == 0:
            continue
        # The four fixed points of block i have a unique completion.
        res = embeddings(delete(v, i))
        for k, number in enumerate(v):
            if k and number and not k & i:
                # Swap the private point with a point of cell k.
                w = list(v)
                w[i] -= 1
                w[0] += 1
                w[k] -= 1
                w[k | i] += 1
                res = add(res, embeddings(tuple(w)), -number)
        assert all(x % (v[0]+1) == 0 for x in res)
        return tuple(x // (v[0]+1) for x in res)

    images = [tuple(v[k] for k in p) for p in relabellings(r)]
    index = TYPES.index(min(images))
    multiplicity = images.count(v)
    for x in v:
        multiplicity *= factorial(x)
    return add(ZERO, BASIS[1+index], multiplicity)


def on_sets(*blocks):
    v = [0] * (1 << len(blocks))
    for p in range(21):
        v[sum(1 << i for i, b in enumerate(blocks) if p in b)] += 1
    return embeddings(tuple(v))


def anchored(h):
    shared = set(range(h))
    a = set(range(h, 5))
    b = set(range(5, 10-h))
    anchors = (shared | a, shared | b)
    tests = []
    for c in combinations(a | b | shared, 5):
        c = set(c)
        if h == 1 and not c & shared and len(c & a) in (2, 3):
            tests.append((c, 1))
        if h == 2 and len(c & a) == len(c & b) == 2:
            tests.append((c, 1 if 0 in c else -1))
    res = ZERO
    for c, x in tests:
        for d, y in tests:
            res = add(res, on_sets(*anchors, c, d), x*y)
    if h == 1:  # (z-3)(z-4)
        res = add(res, on_sets(*anchors), 12)
        for c, _ in tests:
            res = add(res, on_sets(*anchors, c), -7)
    return res


# Polynomials in z[i,j], encoded by 16 exponents at indices i + 4*j.
def seed(shape):
    poly = {(0,) * 16: 1}
    for col in range(max(shape)):
        size = sum(w > col for w in shape)
        new = defaultdict(int)
        for p in permutations(range(size)):
            inversions = sum(a > b for a, b in combinations(p, 2))
            sign = (-1)**inversions
            for key, c in poly.items():
                v = list(key)
                for i, j in enumerate(p):
                    v[i + 4*j] += 1
                new[tuple(v)] += c*sign
        poly = new
    return poly


def change(poly, recipe, right):
    # Replace r occurrences of symbol i by j on one side at a time.
    for (i, j), r in reversed(list(zip(combinations(range(4), 2), recipe))):
        for step in range(1, r+1):
            new = defaultdict(int)
            for key, c in poly.items():
                for h in range(4):
                    a, b = (h + 4*i, h + 4*j) if right else (i + 4*h, j + 4*h)
                    if key[a]:
                        v = list(key)
                        v[a] -= 1
                        v[b] += 1
                        new[tuple(v)] += c * key[a]
            assert all(x % step == 0 for x in new.values())
            poly = {k: x // step for k, x in new.items() if x}
    return poly


def square(shape, recipes, weights):
    assert sum(shape) == 21 and len(recipes) == len(weights)
    assert all(len(s) == 6 for s in recipes)
    poly = seed(shape)
    result = ZERO
    for i, recipe in enumerate(recipes):
        left = change(poly, recipe, False)
        for j in range(i+1):
            factor = weights[i]*weights[j]*(1 if i == j else 2)
            for key, value in change(left, recipes[j], True).items():
                result = add(result, embeddings(key), value*factor)
    return result


# Each six-digit string is a sequence of replacement counts in the
# order 01, 02, 03, 12, 13, 23. Apply the replacements from right to left.
WITNESSES = [
    ((17, 2, 2), ['221000'], [1]),
    ((16, 3, 2), ['211100'], [1]),
    ((15, 4, 2), ['111100', '120010', '210201'], [-1100, 273, 1820]),
    ((16, 5), ['400410', '211300'], [-39, 131]),
    ((15, 6), ['111300', '210310'], [12, 67]),
    ((14, 6, 1), ['001301', '100311'], [116, 53]),
    ((14, 7), ['110310', '101400'], [133, -16]),
    ((14, 7), ['110310', '101400'], [25, -3]),
    ((13, 8), ['110400', '001400'], [130, 31]),
    ((11, 10), ['000500'], [1]),
]


def solve(rows, target):
    """Solve for multipliers giving the target's nonconstant coefficients."""
    assert len(rows) == N-1 and len(target) == N
    a = [[Fraction(x) for x in col] + [Fraction(target[i])]
         for i, col in enumerate(list(zip(*rows))[1:], 1)]
    for i in range(N-1):
        p = next(j for j in range(i, N-1) if a[j][i])
        a[i], a[p] = a[p], a[i]
        a[i] = [x/a[i][i] for x in a[i]]
        for j in range(N-1):
            if i != j:
                a[j] = list(add(a[j], a[i], -a[j][i]))
    return [r[-1] for r in a]


def main():
    rows = [BASIS[4], BASIS[10], anchored(1), anchored(2)]
    for shape, recipes, weights in WITNESSES:
        rows.append(square(shape, [list(map(int, s)) for s in recipes], weights))
    assert len(rows) == N-1
    rows = [tuple(x // gcd(*row) for x in row) for row in rows]
    multipliers = solve(rows, add(ZERO, BASIS[-1], -1))
    total = ZERO
    for row, u in zip(rows, multipliers):
        assert u > 0
        total = add(total, row, u)
    assert total[1:] == (0,) * (N-2) + (-1,)
    assert 11341 < total[0] < 11342
    print('Upper bound:', total[0])
    print('At most', int(total[0]), 'seven-sets contain three blocks.')
    print('At least', 47880-3*int(total[0]), 'seven-sets contain exactly two blocks.')


if __name__ == '__main__':
    if not __debug__:
        raise SystemExit('Run without -O so all certificate checks are active.')
    main()
