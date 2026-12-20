"""Binary rank obstruction for the zero-sum packing on 17 points."""
from collections import Counter, defaultdict
from itertools import combinations


def rank(rows):
    """Gaussian elimination over F_2, encoding each row as an integer."""
    pivots = {}
    for row in rows:
        while row:
            i = row.bit_length() - 1
            if i not in pivots:
                pivots[i] = row
                break
            row ^= pivots[i]
    return len(pivots)


def main():
    points = range(17)
    blocks = [b for b in combinations(points, 5) if sum(b) % 17 == 0]
    assert len(blocks) == 364
    degrees = Counter(s for b in blocks for k in (2, 3, 4)
                      for s in combinations(b, k))
    assert max(degrees[q] for q in combinations(points, 4)) == 1
    leave = [q for q in combinations(points, 4) if not degrees[q]]
    assert len(leave) == 560
    rows = defaultdict(int)
    for i, q in enumerate(leave):
        for k in (1, 2, 3):
            for s in combinations(q, k):
                rows[s] |= 1 << i
    triples = [rows[t] for t in combinations(points, 3) if degrees[t] == 5]
    pairs = [rows[e] for e in combinations(points, 2) if degrees[e] == 27]
    singles = [rows[x,] for x in points]
    assert (len(triples), len(pairs), len(singles)) == (448, 104, 17)
    dimension = rank(triples + pairs + singles)
    print('Columns:', len(leave), 'Binary rank:', dimension)
    print('Nullity:', len(leave) - dimension, 'Required: at least 3')
    assert dimension == 558


if __name__ == '__main__':
    main()
