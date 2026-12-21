"""Reconstruct a system from 17 points. See notes/four-extension.md."""

import json
import sys
from collections import Counter, defaultdict
from itertools import combinations as subsets, permutations
from math import comb

from three_deletions import examples, kernel, require, verify


COLOURS = frozenset(range(4))
EDGES = frozenset(subsets(range(4), 2))
FACTORS = {d: frozenset(e for e in EDGES if e[0] ^ e[1] == d)
           for d in (1, 2, 3)}


def pairs(points):
    return subsets(points, 2)


def parity(v):
    return bin(v).count("1") % 2


class Restriction:
    def __init__(self, points, blocks):
        self.points = points
        self.blocks = blocks
        n = len(points)+4
        r = (n-3)//2
        h = (n-2)*(n-3)//6 - 4*r + 6
        d = Counter(s for b in blocks for k in range(1, 5) for s in subsets(b, k))
        require(all(d[q] <= 1 for q in subsets(points, 4)), "repeated quadruple")
        require(all(d[e] in (h, h-1) for e in pairs(points)), "pair degree")
        require(all(d[t] in (r-4, r-3, r-2) for t in subsets(points, 3)),
                "triple degree")
        self.low = {e for e in pairs(points) if d[e] == h-1}
        degrees = Counter(x for e in self.low for x in e)
        require(sorted(degrees[x] for x in points) == [0] + [4]*(n-5),
                "degree pattern of deficient pairs")
        self.z, = (x for x in points if not degrees[x])
        self.leave = [q for q in subsets(points, 4) if not d[q]]
        rows = defaultdict(list)
        for i, q in enumerate(self.leave):
            for k in (1, 2, 3):
                for s in subsets(q, k):
                    rows[s].append(i)
        self.faces = {t: rows[t] for t in subsets(points, 3)}
        self.full = [t for t, row in self.faces.items() if not row]
        self.incidence = {e: [] for e in pairs(points)}
        for i, t in enumerate(self.full):
            for e in pairs(t):
                self.incidence[e].append(i)
        require(not any(self.incidence[e] for e in self.low),
                "saturated triple on a deficient pair")
        equations = [rows[x,] for x in points]
        equations.extend(rows[e] for e in pairs(points) if e not in self.low)
        equations.extend(row for row in self.faces.values() if len(row) == 4)
        self.basis = kernel(equations, len(self.leave))
        self.collisions = sum(comb(len(v), 2) for v in self.incidence.values())

    def colourings(self):
        # All ones belongs to the kernel. Its coordinate in each
        # free column is one, so translate the first free colour to 0.
        if len(self.basis) < 3:
            return
        basis = self.basis[1:]
        columns = [sum(((v >> i) & 1) << j for j, v in enumerate(basis))
                   for i in range(len(self.leave))]
        differences = {columns[i] ^ columns[j]
                       for row in self.faces.values() for i, j in pairs(row)}
        if 0 in differences:
            return
        tests = [[] for _ in basis]
        for v in differences:
            tests[v.bit_length()-1].append(v)

        def visit(j, a, b, used):
            if j == len(basis):
                if used >= 2:
                    yield [parity(a & v) + 2*parity(b & v) for v in columns]
                return
            # The linear part of an affine change permutes 1, 2, 3.
            for c in range(min(used+1, 3)+1):
                x = a | ((c & 1) << j)
                y = b | ((c >> 1) << j)
                if all(parity(x & v) or parity(y & v) for v in tests[j]):
                    yield from visit(j+1, x, y, max(used, c))

        yield from visit(0, 0, 0, 0)

    def finish(self, colours, outside):
        def extend(s, labels):
            return tuple(sorted((*s, *(outside[i] for i in labels))))

        result = set(self.blocks)
        result.add(extend((self.z,), COLOURS))
        for q, c in zip(self.leave, colours):
            result.add(extend(q, [c]))
        used = defaultdict(set)
        for t, row in self.faces.items():
            if len(row) != 2:
                continue
            missing = tuple(sorted(COLOURS - {colours[i] for i in row}))
            for e in pairs(t):
                if missing in used[e]:
                    return
                used[e].add(missing)
            result.add(extend(t, missing))

        equations = []
        omitted = defaultdict(set)
        for e, indices in self.incidence.items():
            remaining = EDGES - used[e]
            if e in self.low:
                triple = {x for p in remaining for x in p}
                if len(triple) != 3 or len(remaining) != 3:
                    return
                a, = COLOURS - triple
                for x in e:
                    if a in omitted[x]:
                        return
                    omitted[x].add(a)
                result.add(extend(e, triple))
            else:
                directions = [d for d, group in FACTORS.items() if group <= remaining]
                if len(directions) != len(indices) or len(remaining) != 2*len(indices):
                    return
                rhs = 0
                for d in directions:
                    rhs ^= d
                equations.append((sum(1 << i for i in indices), rhs))

        for choice in nonzero_solutions(equations, len(self.full)):
            full = result.copy()
            for t, d in zip(self.full, choice):
                for pair in FACTORS[d]:
                    full.add(extend(t, pair))
            verify(sorted((*self.points, *outside)), full)
            yield full

    def extensions(self, outside):
        for colours in self.colourings():
            yield from self.finish(colours, outside)


def nonzero_solutions(equations, count):
    # Each right side is a two-bit vector, so carry both coordinates
    # together through elimination and back substitution.
    pivots = {}
    for row, rhs in equations:
        while row:
            j = row.bit_length()-1
            if j not in pivots:
                pivots[j] = row ^ (1 << j), rhs
                break
            row ^= (1 << j) | pivots[j][0]
            rhs ^= pivots[j][1]
        if not row and rhs:
            return

    def visit(values):
        j = len(values)
        if j == count:
            yield tuple(values)
        elif j in pivots:
            row, d = pivots[j]
            while row:
                i = row.bit_length()-1
                d ^= values[i]
                row ^= 1 << i
            if d:
                yield from visit(values+[d])
        else:
            for d in FACTORS:
                yield from visit(values+[d])

    yield from visit([])


def controls():
    assert set(nonzero_solutions([(7, 0)], 3)) == set(permutations((1, 2, 3)))
    assert not list(nonzero_solutions([(3, 1), (3, 2)], 2))
    for n, orbit, full in examples():
        seen = set()
        stats = Counter()
        for f in subsets(range(n), 4):
            if f in seen:
                continue
            seen.update(orbit(f))
            points = [x for x in range(n) if x not in f]
            packing = {b for b in full if set(f).isdisjoint(b)}
            p = Restriction(points, packing)
            results = list(p.extensions(f))
            assert results
            relabelled = set()
            for perm in permutations(f):
                move = dict(zip(f, perm))
                relabelled.add(frozenset(tuple(sorted(move.get(x, x) for x in b))
                                         for b in full))
            assert sum(frozenset(r) in relabelled for r in results) == 1
            remaining = kernel(p.incidence.values(), len(p.full))
            stats[len(p.basis), len(remaining), len(results)] += 1
        print(f"Order {n}, {len(seen)} deletions, (nullities, extensions):", stats)
        assert len(seen) == comb(n, 4)
        assert stats == ({(6, 0, 2): 6} if n == 11 else {(3, 0, 1): 35})

    # A packing of the right size with a first kernel too small.
    residues = [b for b in subsets(range(17), 5) if sum(b) % 17 == 0]
    p = Restriction(range(17), residues)
    assert len(p.basis) == 2 and not list(p.extensions(range(17, 21)))
    print("Order 21 residue packing rejected.")


def solve(path):
    with open(path, encoding="utf-8") as file:
        data = json.load(file)
    require(isinstance(data, list) and len(data) == 364, "expected 364 blocks")
    require(all(isinstance(b, list) and len(b) == 5 and
                all(type(x) is int and 0 <= x < 17 for x in b) and
                len(set(b)) == 5 for b in data), "expected five distinct points in 0..16")
    p = Restriction(range(17), [tuple(sorted(b)) for b in data])
    print(f"Leave nullity {len(p.basis)}, {len(p.full)} saturated triples, "
          f"{p.collisions} collisions.", file=sys.stderr)
    result = next(p.extensions(range(17, 21)), None)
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
        sys.exit("Usage: python3 scripts/four_extension.py [packing.json]")
