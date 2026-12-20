"""Rigidity and overlap checks for the 16-point packing in notes/residues.md."""
from collections import Counter
from itertools import combinations

POINTS = frozenset(range(17))
BLOCKS = {frozenset(b) for b in combinations(POINTS, 5) if sum(b) % 17 == 0}


def rank(rows, p):
    """Sparse Gaussian elimination modulo the prime p."""
    pivots = {}
    for support in rows:
        row = dict.fromkeys(support, 1)
        while row:
            i = min(row)
            c = row[i]
            if i not in pivots:
                inv = pow(c, -1, p)
                pivots[i] = {j: (x*inv) % p for j, x in row.items()}
                break
            for j, x in pivots[i].items():
                a = (row.get(j, 0) - c*x) % p
                if a:
                    row[j] = a
                else:
                    row.pop(j, None)
    return len(pivots)


def representatives(size):
    for s in combinations(range(17), size):
        if all(tuple(sorted(k*x % 17 for x in s)) >= s for k in range(1, 17)):
            yield frozenset(s)


def rigidity():
    n = 0
    for s in representatives(11):
        n += 1
        assert rank((b for b in BLOCKS if b <= s), 17) == 10
        for x in POINTS - s:
            assert any(b - s == {x} for b in BLOCKS)
    assert n == 777
    print(n, 'eleven-set representatives, all rigid')


def degrees(blocks, k):
    return Counter(frozenset(s) for b in blocks for s in combinations(b, k))


def changes(pair):
    """Enumerate possible replacements among blocks containing the pair."""
    old = {s-pair for s in BLOCKS if pair <= s}
    new = set()
    for t in combinations(POINTS-pair, 3):
        s = frozenset(t)
        if s in old:
            continue
        if all((-sum(t)-x) % 17 in s | pair for x in pair):
            new.add(s)
    conflicts = {t: {s for s in old if len(s & t) >= 2} for t in new}

    def visit(available, added, removed):
        if len(removed) > len(added) + len(available):
            return
        if added and len(removed) <= len(added):
            for extra in combinations(old-removed, len(added)-len(removed)):
                out = removed | set(extra)
                yield (BLOCKS - {s | pair for s in out}) | {t | pair for t in added}
        while available:
            t = max(available, key=lambda u: len(conflicts[u]-removed))
            available = available - {t}
            compatible = {s for s in available if len(s & t) < 2}
            yield from visit(compatible, added | {t}, removed | conflicts[t])

    yield from visit(new, set(), set())


def check_changed(blocks):
    assert len(blocks) == 364
    d1, d2, d3, d4 = (degrees(blocks, k) for k in range(1, 5))
    assert max(d4.values()) == 1
    if len(d1) != 17 or not set(d1.values()) <= {107, 108}:
        return False
    if len(d2) != 136 or not set(d2.values()) <= {26, 27}:
        return False
    leave = [frozenset(q) for q in combinations(POINTS, 4) if not d4[frozenset(q)]]
    rows = list(d1) + [s for s in d2 if d2[s] == 27] + [s for s in d3 if d3[s] == 5]
    matrix = [[i for i, q in enumerate(leave) if s <= q] for s in rows]
    assert len(leave) == 560
    assert rank(matrix, 3) == 559
    return True


def main():
    assert len(BLOCKS) == 364
    assert degrees(BLOCKS, 1)[frozenset({0})] == 108
    rigidity()
    pairs = list(representatives(2))
    assert len(pairs) == 9
    tested = survivors = 0
    for pair in pairs:
        for blocks in changes(pair):
            tested += 1
            if check_changed(blocks):
                survivors += 1
                print('Pair', sorted(pair), 'passes degrees but gives ternary rank 559')
    print(tested, 'changes tested,', survivors, 'passed degrees, none passed rank')
    assert survivors == 2


if __name__ == '__main__':
    if not __debug__:
        raise SystemExit('Run without -O so all checks are active.')
    main()
