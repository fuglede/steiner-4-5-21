"""Reconstruct the order-16 cases and test every split and extension.

Supply a file produced by restriction18.cpp. A line gives the group type,
16 five-set representatives, two triple representatives, then quadruple
representatives. The sets are bit masks, one bit per point.
"""

import sys
from collections import Counter, defaultdict
from functools import lru_cache
from itertools import combinations as subsets, product

from three_deletions import kernel, restriction


def step(x, twist, generator):
    a = 2*(x & 1) + ((x >> 2) & 1)
    b = (x & 2) + (x >> 3)
    if generator == 0:
        a = (a+1) % 4
    else:
        if twist:
            a = -a % 4
        b = (b+1) % 4
    return 4*(a % 2) + a//2 + 8*(b % 2) + 2*(b//2)


@lru_cache(None)
def orbit(twist, mask):
    work = [tuple(i for i in range(16) if mask >> i & 1)]
    for b in work:
        for i in range(2):
            c = tuple(sorted(step(x, twist, i) for x in b))
            if c not in work:
                work.append(c)
    return set(work)


def components(quads):
    """Components under triple overlap, each with its two colour classes."""
    through = defaultdict(list)
    for q in quads:
        for t in subsets(q, 3):
            through[t].append(q)
    edges = defaultdict(list)
    for qs in through.values():
        assert len(qs) <= 2
        if len(qs) == 2:
            q, r = qs
            edges[q].append(r)
            edges[r].append(q)
    labels = {}
    pieces = []
    for root in sorted(quads):
        if root in labels:
            continue
        labels[root] = 0
        work = [root]
        pair = (set(), set())
        for q in work:
            pair[labels[q]].add(q)
            for r in edges[q]:
                if r not in labels:
                    labels[r] = 1-labels[q]
                    work.append(r)
                elif labels[r] == labels[q]:
                    return None
        pieces.append(pair)
    return pieces


def check(line, stats):
    twist, *data = map(int, line.split())
    s = stats[twist]
    s['cases'] += 1
    base, triples, quads = (set().union(*(orbit(twist, x) for x in part))
                            for part in (data[:16], data[16:18], data[18:]))
    assert (len(base), len(triples), len(quads)) == (256, 32, 216)
    for k, sets in [(5, base), (3, triples), (4, quads)]:
        assert all(len(b) == k for b in sets)
    faces = {q for b in base for q in subsets(b, 4)}
    assert len(faces) == 1280 and faces.isdisjoint(quads)
    pairs = {e for t in triples for e in subsets(t, 2)}
    assert len(pairs) == 96
    assert all(t not in triples for q in quads for t in subsets(q, 3))
    parts = components(quads)
    if parts is None:
        return
    s['bipartite'] += 1
    # Ignore all symmetry requirements on the split. Quotient only by x <-> y.
    for tail in product(range(2), repeat=len(parts)-1):
        left = set().union(*(p[c] for p, c in zip(parts, (0,)+tail)))
        if len(left) != 108:
            continue
        right = quads-left
        valid = True
        for side in (left, right):
            d = Counter(e for q in side | triples for e in subsets(q, 2))
            if any(d[e] not in (6, 7) for e in subsets(range(16), 2)):
                valid = False
        if not valid:
            continue
        pack = base | {t+(16, 17) for t in triples}
        pack.update(q+(16,) for q in left)
        pack.update(q+(17,) for q in right)
        leave, rows, _ = restriction(range(18), pack)
        assert len(pack) == 504 and len(leave) == 540
        basis = kernel((r for r in rows.values() if len(r) == 3), len(leave))
        s[len(basis)] += 1
        supported = 0
        for v in basis:
            supported |= v
        assert len(leave) - bin(supported).count("1") >= 164


def main():
    stats = [Counter(), Counter()]
    with open(sys.argv[1]) as cases:
        for line in cases:
            check(line, stats)
    for twist, s in enumerate(stats):
        print(f"Twist {twist}: {s['cases']} families, {s['bipartite']} bipartite, "
              f"nullities {sorted(k for k in s if isinstance(k, int) for _ in range(s[k]))}.")
    assert stats[0] == {'cases': 217, 'bipartite': 8, 0: 1, 1: 1, 12: 1}
    assert stats[1] == {'cases': 668, 'bipartite': 25, 1: 1, 2: 1, 5: 1, 6: 1}
    print("No extensions.")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so all certificate checks are active.")
    main()
