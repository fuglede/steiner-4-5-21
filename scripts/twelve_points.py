"""The regular orbit of A4 in an 18-point restriction. See terminal-triples.md."""

from collections import Counter
from itertools import combinations as subsets, permutations


def orbits():
    group = [p for p in permutations(range(4))
             if sum(x > y for x, y in subsets(p, 2)) % 2 == 0]
    assert len(group) == 12
    translations = [tuple(group.index(tuple(g[i] for i in f)) for f in group)
                    for g in group]

    def generate(k):
        for b in subsets(range(12), k):
            orbit = {tuple(sorted(g[i] for i in b)) for g in translations}
            if min(orbit) == b:
                yield orbit

    return [list(generate(k)) for k in (3, 4, 5)]


def count_leaves(triples, available, capacity):
    """Cover each triple the required number of times, allowing terminal slack."""
    cols = []
    for orbit in available:
        d = Counter(t for q in orbit for t in subsets(q, 3))
        cols.append([d[min(o)] for o in triples])
    # Each free triple orbit can be declared terminal, reducing demand by one.
    ordinary = len(cols)
    for i, orbit in enumerate(triples):
        if len(orbit) == 12:
            cols.append([int(j == i) for j in range(len(triples))])

    def visit(need, left, terminals):
        if not any(need):
            yield terminals
            return
        possible = [i for i in left if all(x <= y for x, y in zip(cols[i], need))]
        best = None
        for j, b in enumerate(need):
            if b == 0:
                continue
            candidates = [i for i in possible if cols[i][j]]
            if sum(cols[i][j] for i in candidates) < b:
                return
            if best is None or len(candidates) < len(best):
                best = candidates
        # Include or exclude one column in a shortest remaining row.
        i = best[0]
        possible.remove(i)
        new = [a-b for a, b in zip(need, cols[i])]
        yield from visit(new, possible, terminals+12*(i >= ordinary))
        yield from visit(need, possible, terminals)

    return Counter(visit(capacity, range(len(cols)), 0))


def main():
    triples, quads, fives = orbits()
    assert (len(triples), len(quads), len(fives)) == (21, 45, 66)
    assert all(len(o) == 12 for o in fives)
    admissible = []
    for orbit in fives:
        faces = {q for b in orbit for q in subsets(b, 4)}
        if len(faces) == 60:
            admissible.append((orbit, faces))
    assert len(admissible) == 28
    packings = bounded = 0
    counts = Counter()
    for chosen in subsets(admissible, 4):
        used = set().union(*(faces for _, faces in chosen))
        if len(used) != 240:
            continue
        packings += 1
        d = Counter(t for orbit, _ in chosen for b in orbit for t in subsets(b, 3))
        capacity = [3-d[min(o)] for o in triples]
        if min(capacity) < 0:
            continue
        bounded += 1
        counts.update(count_leaves(triples, [o for o in quads if o.isdisjoint(used)],
                                  capacity))
    assert (packings, bounded) == (116, 96)
    assert counts == {60: 24, 84: 24}
    print(f"{packings} packings, {bounded} pass the degree bound.")
    print("Terminal counts and frequencies:", dict(sorted(counts.items())))
    print("None has the required 36 terminal triples.")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so all certificate checks are active.")
    main()
