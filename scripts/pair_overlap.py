"""Verify the overlap and cycle bounds in notes/pair-overlap.md."""

from itertools import combinations
from math import ceil, comb, factorial

from block_moments import BASIS, ZERO, add, on_sets, solve, square
from matchings import disjoint


# Two certificates use the same shapes and recipes. Each weight list
# gives one square for the first bound and one for the second bound.
WITNESSES = [
    ((16, 4, 1), ['002110'], [1], [1]),
    ((16, 2, 2, 1), ['002000'], [1], [1]),
    ((15, 6), ['001220', '002300'], [-13, 3], [-89, 20]),
    ((15, 6), ['001220', '002300'], [-147, 34], [-138, 31]),
    ((14, 7), ['000230', '001310'], [71, 3], [24, 1]),
    ((14, 7), ['000230', '001310'], [118, 5], [143, 6]),
    ((14, 6, 1), ['000130', '001210'], [79, -48], [19, -12]),
    ((13, 8), ['000320', '001400'], [-87, 22], [-137, 35]),
    ((13, 8), ['000320', '001400'], [-91, 23], [-141, 36]),
    ((11, 10), ['000500'], [1], [1]),
]


def check_types():
    # Distinguish two pairs and two common triples. Swap the pairs
    # and the triples independently, then permute inside each cell.
    e, f, u = {0, 1}, {2, 3}, {4, 5, 6}
    for common, index, multiplicity in [(0, 1, 1), (1, 7, 2)]:
        v = set(range(7-common, 10-common))
        row = on_sets(e | u, f | u, e | v, f | v)
        factor = (4 * factorial(2)**2 * factorial(3-common)**2
                  * factorial(11+common))
        assert row == add(ZERO, BASIS[index], multiplicity*factor)


def certificate(target, second):
    rows = [BASIS[i] for i in (4, 13, 14)]
    for shape, recipes, first, last in WITNESSES:
        rows.append(square(shape, [list(map(int, s)) for s in recipes],
                           last if second else first))
    matching = disjoint(4)
    slope, *weights = solve([add(ZERO, matching, -1)] + rows, target)
    total = ZERO
    for row, w in zip(rows, weights):
        assert w > 0
        total = add(total, row, w)
    bound = slope*matching[0] - total[0]
    assert total == add(add(target, matching, slope), BASIS[0], -bound)
    return slope, bound


def main():
    check_types()
    incidences = comb(21, 3)*comb(9, 2)
    assert incidences == 47880
    assert 9*256 + 3*48*80 == 13824
    assert 256 + 4*8*80 + 3*(40*22 - 24) == 5384
    assert 153216*comb(10, 4) + incidences == 5384*comb(21, 4)
    assert 153216*comb(10, 3) == 13824*comb(21, 3)

    slope, bound = certificate(add(BASIS[1], BASIS[7], 2), False)
    assert 0 < slope and 148034 < bound < 148035
    excess = [comb(a, 2) - 3*a for a in range(41)]
    assert max(excess[:8]) == 0 and max(excess) == 660
    assert ceil((bound - 3*incidences)/max(excess)) == 7
    assert ceil((bound - 3*incidences)/slope) == 1365
    assert all(comb(a, 3) >= 4*comb(a, 2) - 7*a for a in range(41))
    assert 4*ceil(bound) - 7*incidences == 256980
    print("Overlap bound:", bound, "slope:", slope)
    print("M = 0 requires at least seven overlaps of size eight or more.")
    print("Overlaps at most seven require at least 1365 matchings.")

    slope, bound = certificate(BASIS[7], True)
    assert 0 < slope < 1 and 18920 < bound < 18921
    assert ceil(bound/21) == 901
    print("Cycle bound:", bound, "slope:", slope)
    print("M = 0 requires at least 901 four-cycles in some star.")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so all certificate checks are active.")
    main()
