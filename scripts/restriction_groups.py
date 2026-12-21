"""Small fixed-set counts and a self-contained order-19 check."""
from collections import Counter
from itertools import combinations
from math import comb


def complements(m):
    return 1197 - 285*m + 57*comb(m, 2) - 9*comb(m, 3) + comb(m, 4)


def fixed_bounds():
    upper = {6: 1, 7: 3, 8: 8, 9: 18, 10: 36}
    for f in (7, 9):
        lower = comb(f, 4) - 4*upper[f] + f*(f-1)//6
        bound = 18 if f == 7 else complements(10)
        print(f"19 points, f={f}: {lower} > {bound}")
        assert lower > bound
    for f in (8, 10, 12, 14, 16):
        # The first two cases here have prime order different from 3.
        bound_y = upper[f] if f <= 10 else complements(21-f)
        terminals = (comb(f, 2)-f//2+2)//3 if f <= 10 else 0
        lower = comb(f, 4) - 4*bound_y + f//2 + terminals
        bound = complements(18-f)
        print(f"18 points, f={f}: {lower} > {bound}")
        assert lower > bound


def bits(mask):
    while mask:
        yield (mask & -mask).bit_length() - 1
        mask &= mask - 1


def orbits(k):
    reps, index = [], {}
    for q in combinations(range(19), k):
        if q in index:
            continue
        for t in range(19):
            index[tuple(sorted((x+t) % 19 for x in q))] = len(reps)
        reps.append(q)
    assert 19*len(reps) == len(index)
    return reps, index


class Covers:
    """Choose (k+1)-orbits covering the requested k-orbits once."""

    def __init__(self, lower, upper):
        reps, index = lower
        self.all = (1 << len(reps)) - 1
        self.columns = [0] * len(reps)
        self.rows = {}
        for j, b in enumerate(upper[0]):
            indices = {index[q] for q in combinations(b, len(b)-1)}
            if len(indices) != len(b):
                continue
            self.rows[j] = sum(1 << i for i in indices)
            for i in indices:
                self.columns[i] |= 1 << j
        self.conflicts = {j: self.meeting(row) for j, row in self.rows.items()}

    def meeting(self, rows):
        result = 0
        for i in bits(rows):
            result |= self.columns[i]
        return result

    def covers(self, omit=0):
        def visit(left, available, chosen):
            if not left:
                yield chosen
                return
            best = len(self.rows) + 1
            for i in bits(left):
                options = self.columns[i] & available
                if not options:
                    return
                size = bin(options).count("1")
                if size < best:
                    best, branch = size, options
                    if size == 1:
                        break
            for j in bits(branch):
                yield from visit(left ^ self.rows[j],
                                 available & ~self.conflicts[j],
                                 chosen | (1 << j))

        yield from visit(self.all ^ omit, self.meeting(self.all) & ~self.meeting(omit), 0)


def order_nineteen():
    pairs, triples, quads, quints = map(orbits, range(2, 6))
    first = Covers(pairs, triples)
    second = Covers(triples, quads)
    third = Covers(quads, quints)
    reps, index = triples

    def representative(mask):
        return min(sum(1 << index[tuple(sorted(a*x % 19 for x in reps[i]))]
                       for i in bits(mask)) for a in range(1, 19))

    types = Counter(representative(m) for m in first.covers())
    results = []
    for m, size in types.items():
        choices = list(second.covers(m))
        tested = 0
        for p, q in combinations(choices, 2):
            if p & q:
                continue
            tested += 1
            if next(third.covers(p | q), None) is not None:
                raise ValueError("found an order-19 completion")
        results.append((size, len(choices), tested))
    print("Order 19 (multiplicity, extensions, disjoint pairs):", sorted(results))
    assert sorted(results) == [(2, 1, 0), (6, 6, 6), (6, 12, 30), (18, 10, 20)]


if __name__ == "__main__":
    fixed_bounds()
    order_nineteen()
