"""Reconstruct an S(4,5,n) from its restriction to n-3 points.

With no arguments, run controls at n=11 and 23. With one filename,
read a JSON list of 504 blocks on 0..17 and try to extend it to 0..20.
The output on success is a JSON list of all 1,197 blocks.
"""

import json
import sys
from collections import Counter, defaultdict
from itertools import combinations as subsets
from math import comb


def require(condition, message):
    if not condition:
        raise ValueError(message)


def verify(points, blocks):
    require(len(blocks) * 5 == comb(len(points), 4), "wrong number of blocks")
    faces = Counter(q for b in blocks for q in subsets(b, 4))
    require(all(faces[q] == 1 for q in subsets(points, 4)), "coverage failure")


def restriction(points, blocks):
    """Check degrees and return the leave, its triple rows, and the matching."""
    m = len(points)
    d2 = m * (m - 8) // 6 + 3
    d3 = m // 2 - 3
    degrees = Counter(s for b in blocks for k in (2, 3, 4) for s in subsets(b, k))
    require(all(degrees[q] <= 1 for q in subsets(points, 4)), "repeated quadruple")
    require(all(d2-1 <= degrees[e] <= d2 for e in subsets(points, 2)), "pair degree")
    require(all(d3 <= degrees[t] <= d3+1 for t in subsets(points, 3)), "triple degree")
    matching = [e for e in subsets(points, 2) if degrees[e] == d2-1]
    require(sorted(x for e in matching for x in e) == list(points), "matching failure")

    leave = [q for q in subsets(points, 4) if not degrees[q]]
    rows = defaultdict(list)
    for i, q in enumerate(leave):
        for t in subsets(q, 3):
            rows[t].append(i)
    require(all(len(rows[t]) in (1, 3) for t in subsets(points, 3)), "leave degree")
    return leave, rows, matching


def kernel(rows, length):
    """Binary kernel basis, with a vector represented by its support mask."""
    pivots = {}
    for indices in rows:
        a = sum(1 << i for i in indices)
        while a:
            i = a.bit_length() - 1
            if i not in pivots:
                pivots[i] = a
                break
            a ^= pivots[i]
    basis = []
    order = sorted(pivots)
    for i in range(length):
        if i not in pivots:
            v = 1 << i
            for j in order:
                if bin(pivots[j] & v).count("1") % 2:
                    v |= 1 << j
            basis.append(v)
    return basis


def colourings(basis, length):
    """Send every coordinate column to a nonzero binary pair.

    Each basis vector has a private free coordinate, so its image must
    be nonzero. Order new colours by first appearance to remove S_3.
    """
    columns = [sum(((v >> i) & 1) << j for j, v in enumerate(basis))
               for i in range(length)]
    if not all(columns):
        return
    tests = [[] for _ in basis]
    for v in set(columns):
        tests[v.bit_length()-1].append(v)

    def visit(j, a, b, used):
        if j == len(basis):
            yield [((a >> i) & 1) + 2 * ((b >> i) & 1) for i in range(length)]
            return
        for c in range(1, min(used+1, 3)+1):
            x = a ^ (basis[j] if c & 1 else 0)
            y = b ^ (basis[j] if c & 2 else 0)
            # All coordinates with highest basis index j are now final.
            if all((x | y) & positions[v] for v in tests[j]):
                yield from visit(j+1, x, y, max(used, c))

    positions = {v: 1 << i for i, v in enumerate(columns)}
    yield from visit(0, 0, 0, 0)


def extensions(points, outside, blocks):
    leave, rows, matching = restriction(points, blocks)
    basis = kernel((r for r in rows.values() if len(r) == 3), len(leave))
    print(f"{len(points)} points, {len(leave)} columns, nullity {len(basis)}",
          file=sys.stderr)
    for colours in colourings(basis, len(leave)):
        result = set(blocks)
        for q, c in zip(leave, colours):
            result.add(tuple(sorted((*q, outside[c-1]))))
        for t, indices in rows.items():
            if len(indices) == 1:
                a = outside[colours[indices[0]]-1]
                result.add(tuple(sorted((*t, *(b for b in outside if b != a)))))
        for e in matching:
            result.add(tuple(sorted((*e, *outside))))
        verify(sorted((*points, *outside)), result)
        yield result


def examples():
    # Generate the two examples by affine maps with square multipliers.
    # Directly check their quadruples before using them as test inputs.
    seeds = {
        11: [(0, 1, 2, 3, 5), (0, 1, 2, 6, 9)],
        23: [(0, 1, 2, 3, 12), (0, 1, 2, 5, 14), (0, 1, 2, 7, 19),
             (0, 1, 2, 8, 18), (0, 1, 2, 9, 21), (0, 1, 2, 10, 16),
             (0, 1, 3, 7, 10)],
    }
    for n, representatives in seeds.items():
        def orbit(t, n=n):
            return {tuple(sorted((a*a*x + b) % n for x in t))
                    for a in range(1, (n+1)//2) for b in range(n)}

        full = set().union(*(orbit(t) for t in representatives))
        verify(range(n), full)
        yield n, orbit, full


def controls():
    # The seven nonzero binary columns in dimension three cannot all
    # have a nonzero image in dimension two. Dropping one allows one map
    # up to relabelling the colours.
    basis = [0b1010101, 0b1100110, 0b1111000]
    assert not list(colourings(basis, 7))
    assert len(list(colourings([v & 63 for v in basis], 6))) == 1

    for n, orbit, full in examples():
        seen = set()
        for f in subsets(range(n), 3):
            if f in seen:
                continue
            seen.update(orbit(f))
            points = [x for x in range(n) if x not in f]
            packing = {b for b in full if set(f).isdisjoint(b)}
            results = list(extensions(points, f, packing))
            assert len(results) == 1
            found = results[0]
            # The reconstruction can permute the three deleted points.
            original = {q: a for b in full if len(set(f).intersection(b)) == 1
                        for q in [tuple(x for x in b if x not in f)]
                        for a in set(b).intersection(f)}
            relabel = {}
            for b in found:
                if len(set(f).intersection(b)) == 1:
                    q = tuple(x for x in b if x not in f)
                    a, = set(b).intersection(f)
                    relabel[a] = original[q]
            assert set(relabel.values()) == set(f)
            assert {tuple(sorted(relabel.get(x, x) for x in b)) for b in found} == full
        print(f"Order {n} passed for all {len(seen)} deletions up to the affine action.")


def solve(path):
    with open(path, encoding="utf-8") as file:
        data = json.load(file)
    require(isinstance(data, list) and len(data) == 504, "expected 504 blocks")
    require(all(isinstance(b, list) and len(b) == 5 and
                all(type(x) is int and 0 <= x < 18 for x in b) and
                len(set(b)) == 5 for b in data), "expected five distinct points in 0..17")
    packing = [tuple(sorted(b)) for b in data]
    result = next(extensions(range(18), (18, 19, 20), packing), None)
    if result is None:
        sys.exit("This packing has no extension.")
    print(json.dumps(sorted(result)))


if __name__ == "__main__":
    if len(sys.argv) == 1:
        controls()
    elif len(sys.argv) == 2:
        try:
            solve(sys.argv[1])
        except (ValueError, OSError) as exc:
            sys.exit(str(exc))
    else:
        sys.exit("Usage: python3 scripts/three_deletions.py [packing.json]")
