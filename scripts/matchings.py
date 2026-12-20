"""Exact certificate for the matching inequality in notes/matchings.md."""
from fractions import Fraction
from math import ceil, factorial

from block_moments import BASIS, ZERO, add, embeddings, solve, square

WITNESSES = [
    ((17, 2, 2), ['221000'], [1]),
    ((16, 4, 1), ['111201'], [1]),
    ((15, 4, 2), ['111100', '120010', '210201'], [4, 40, 5]),
    ((15, 4, 2), ['111100', '120010', '210201'], [231, 2331, 296]),
    ((16, 5), ['400410', '211300'], [-2, 27]),
    ((15, 6), ['111300', '210310'], [7, 22]),
    ((14, 7), ['110310', '101400'], [106, -87]),
    ((13, 7, 1), ['100401'], [1]),
    ((13, 8), ['110400', '001400'], [577, 288]),
    ((13, 8), ['110400', '001400'], [2, 1]),
    ((11, 10), ['000500'], [1]),
]


def disjoint(r):
    v = [21 - 5*r] + [5 if i & (i-1) == 0 else 0 for i in range(1, 1 << r)]
    m = factorial(r) * factorial(5)**r * factorial(v[0])
    row = embeddings(tuple(v))
    assert all(x % m == 0 for x in row)
    return tuple(x // m for x in row)


def main():
    pairs = disjoint(2)
    assert pairs == add(ZERO, BASIS[0], 153216)
    matching = disjoint(4)
    rows = [BASIS[4], BASIS[-1]]
    for shape, recipes, weights in WITNESSES:
        rows.append(square(shape, [list(map(int, s)) for s in recipes], weights))

    # The first row is a free parameter for the slope, not an inequality.
    slope, *weights = solve([add(ZERO, matching, -1)] + rows, BASIS[1])
    total = ZERO
    for row, w in zip(rows, weights):
        assert w > 0
        total = add(total, row, w)
    bound = slope * matching[0] - total[0]
    assert total == add(add(BASIS[1], matching, slope), BASIS[0], -bound)
    assert slope == Fraction(239925552858861534289570090, 188274420463711337478400017)
    assert bound == Fraction(75114703257220145392155233579106, 690339541700274904087466729)
    assert 0 < slope < Fraction(51, 40)
    assert Fraction(10880834, 100) < bound < 108809
    print('Slope:', slope)
    print('Lower bound:', bound)
    print('If M = 0, at least', ceil(bound), 'pairs of splittings.')
    print('If M = 0, at least', ceil(Fraction(2*ceil(bound)-pairs[0], 3)), 'triples of splittings.')
    print('If h <= 2, at least', ceil((bound-pairs[0]//2)/slope), 'four-block matchings.')
    print('If h <= 1, at least', ceil(bound/slope), 'four-block matchings.')


if __name__ == '__main__':
    if not __debug__:
        raise SystemExit('Run without -O so all certificate checks are active.')
    main()
