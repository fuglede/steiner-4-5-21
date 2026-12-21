"""Isomorphisms and common quadruples for the four stars in star-ranks.md."""
from collections import Counter
from itertools import combinations, permutations

from star_ranks import bits, generate, mask


class Rooted:
    """An SQS with one distinguished point. Keep the original point labels."""

    def __init__(self, blocks, root):
        self.root = root
        self.points = [x for x in range(20) if x != root]
        self.other = {q for q in blocks if not (q >> root & 1)}
        self.third = {}
        for q in blocks:
            if q >> root & 1:
                for a, b, c in permutations(bits(q ^ (1 << root))):
                    self.third[a, b] = c
        assert len(self.third) == 19*18 and len(self.other) == 228
        self.cycles = {(a, b): self.signature(a, b)
                       for a, b in permutations(self.points, 2)}
        self.types = {a: sorted(self.cycles[a, b] for b in self.points if a != b)
                      for a in self.points}

    def signature(self, a, b):
        """Alternating half-cycle lengths of two matchings on 16 points."""
        free = set(self.points) - {a, b, self.third[a, b]}
        lengths = []
        while free:
            i = x = min(free)
            length = 0
            while True:
                y = self.third[a, i]
                free.remove(i)
                free.remove(y)
                length += 1
                i = self.third[b, y]
                if i == x:
                    break
            lengths.append(length)
        assert sum(lengths) == 8
        return sorted(lengths)

    def maps(self, target):
        """All isomorphisms of the triple systems, with roots matched."""
        allowed = {a: {b for b in target.points if self.types[a] == target.types[b]}
                   for a in self.points}

        def extend(f, used, pending):
            while pending:
                a, b = pending.pop()
                if a in f:
                    if f[a] != b:
                        return
                    continue
                if b in used or b not in allowed[a]:
                    return
                for x, y in f.items():
                    if self.cycles[a, x] != target.cycles[b, y]:
                        return
                    pending.append((self.third[a, x], target.third[b, y]))
                f[a] = b
                used.add(b)
            if len(f) == 19:
                f[self.root] = target.root
                yield f
                return
            a = min((a for a in self.points if a not in f),
                    key=lambda a: len(allowed[a] - used))
            for b in sorted(allowed[a] - used):
                yield from extend(f.copy(), used.copy(), [(a, b)])

        yield from extend({}, set(), [])

    def overlap(self, target, f):
        return sum(mask(f[i] for i in bits(q)) in target.other for q in self.other)

    def equivalent(self, target):
        return any(self.overlap(target, f) == 228 for f in self.maps(target))


def classify():
    classes = {}
    for h, blocks in generate():
        if h not in classes:
            classes[h] = blocks, [Rooted(blocks, x) for x in range(20)]
        else:
            root = Rooted(blocks, 0)
            assert any(root.equivalent(s) for s in classes[h][1])
    return classes


def group_data(blocks, roots):
    # The images of point zero distinguish the 20 cases.
    family = set(blocks)
    order = involutions = eligible = 0
    for target in roots:
        for f in roots[0].maps(target):
            if roots[0].overlap(target, f) != 228:
                continue
            order += 1
            if all(f[f[x]] == x for x in range(20)):
                moved = [x for x in range(20) if f[x] != x]
                if not moved:
                    continue
                involutions += 1
                if len(moved) == 18:
                    eligible += 1
                if len(moved) == 20:
                    pairs = [mask((x, f[x])) for x in moved if x < f[x]]
                    if all((e | g) in family for e, g in combinations(pairs, 2)):
                        eligible += 1
    return order, involutions, eligible


def main():
    classes = classify()
    types = []
    data = {}
    for h in sorted(classes):
        blocks, roots = classes[h]
        multiplicities = Counter()
        for r in roots:
            j = next((i for i, t in enumerate(types) if r.equivalent(t)), len(types))
            if j == len(types):
                types.append(r)
            multiplicities[j] += 1
        data[h] = group_data(blocks, roots)
        print(h, 'root class sizes', sorted(multiplicities.values()), 'group data', data[h])
    assert len(types) == 9
    assert data == {1064: (96, 39, 0), 1160: (32, 23, 0),
                    1224: (32, 23, 0), 1320: (2880, 151, 1)}

    # For distinct centres of a proposed design there must be a map
    # of the common triple system with overlap zero.
    totals = Counter()
    for i, a in enumerate(types):
        for b in types[:i+1]:
            for f in a.maps(b):
                totals[a.overlap(b, f)] += 1
    print('Triple-system maps:', sum(totals.values()), 'minimum overlap:', min(totals))
    assert sum(totals.values()) == 2196 and min(totals) == 183


if __name__ == '__main__':
    main()
