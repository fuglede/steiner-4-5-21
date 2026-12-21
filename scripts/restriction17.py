"""Exclude order 32 for the automorphism group after four deletions."""

from collections import Counter, defaultdict
from itertools import combinations as subsets, product

from four_extension import Restriction


def sylow(n):
    """Binary tree permutations for n a power of two."""
    if n == 1:
        return [(0,)]
    half = sylow(n//2)
    return [tuple(i ^ a for i in v) + tuple((n//2+j) ^ a for j in w)
            for v, w, a in product(half, half, (0, n//2))]


P = sylow(8)
index = {p: i for i, p in enumerate(P)}
mul = [[index[tuple(g[j] for j in h)] for h in P] for g in P]
inv = [row.index(0) for row in mul]
conj = [[mul[mul[i][j]][inv[i]] for j in range(128)] for i in range(128)]
fixed = [sum(1 << j for j in range(8) if p[j] == j) for p in P]
weight = [bin(x).count("1") for x in range(256)]
action = [[sum(1 << p[j] for j in range(8) if x >> j & 1)
           for x in range(256)] for p in P]


def subgroups():
    """Keep one generating chain per P-conjugacy class at each order."""
    current = {frozenset([0]): ()}
    for _ in range(5):
        result = {}
        seen = set()
        for subgroup, generators in current.items():
            for a in range(1, 128):
                if a in subgroup:
                    continue
                larger = subgroup.union(mul[a][h] for h in subgroup)
                if larger in seen:
                    continue
                if mul[a][a] not in subgroup or any(
                        conj[a][j] not in subgroup for j in generators):
                    continue
                for c in conj:
                    seen.add(frozenset(c[i] for i in larger))
                result[larger] = generators+(a,)
        current = result
        yield result


def kernels():
    words = [i for i in range(1, 256) if weight[i] >= 5]
    return [[(0,)], [(0, i) for i in words],
            [(0, i, j, i ^ j) for i, j in subsets(words, 2)
             if (i ^ j) > j and weight[i ^ j] >= 5]]


def lifts(generators, kernel):
    """Assign a coset of flips to each permutation of the eight pairs."""
    least = [min(x ^ y for y in kernel) for x in range(256)]
    representatives = sorted(set(least))

    def visit(i, translations, cosets):
        if i == len(generators):
            yield [(g, x ^ k) for g, x in cosets.items() for k in kernel]
            return
        a = generators[i]
        # Conjugate only by flips preserving the previous cosets.
        shifts = {least[d ^ action[a][d]] for d in translations}
        remaining = [d for d in translations if not least[d ^ action[a][d]]]
        other = [(mul[a][g], action[a][x]) for g, x in cosets.items()]
        seen = set()
        for y in representatives:
            if y in seen:
                continue
            seen.update(least[z ^ y] for z in shifts)
            if any(weight[fixed[u] & ~(y ^ v ^ k)] > 3
                   for u, v in other for k in kernel):
                continue
            new = cosets.copy()
            new.update((u, y ^ v) for u, v in other)
            # Closure under right multiplication by (a,y).
            if all(not least[v ^ action[u][y] ^ new[mul[u][a]]]
                   for u, v in new.items()):
                yield from visit(i+1, remaining, new)

    yield from visit(0, range(256), {0: 0})


def groups():
    levels = list(subgroups())
    assert [len(z) for z in levels] == [10, 37, 59, 43, 19]
    for i, codes in enumerate(kernels()):
        count = 0
        for image, generators in levels[4-i].items():
            normalizer = [action[j] for j, c in enumerate(conj)
                          if all(c[g] in image for g in generators)]
            for code in codes:
                if any(action[g][v] not in code for g in generators for v in code):
                    continue
                if any(tuple(sorted(w[v] for v in code)) < code for w in normalizer):
                    continue
                count += 1
                for group in lifts(generators, code):
                    perms = [tuple(2*y + (b ^ (x >> y & 1))
                                   for y in P[g] for b in (0, 1)) for g, x in group]
                    members = set(perms)
                    assert len(members) == 32
                    assert all(tuple(p[j] for j in q) in members
                               for p in perms for q in perms)
                    assert all(sum(x == y for x, y in enumerate(p)) <= 6
                               for p in perms if p != tuple(range(16)))
                    yield i, perms
        assert count == [19, 61, 12][i]


def orbits(group, k):
    seen = set()
    for b in subsets(range(16), k):
        if b not in seen:
            orbit = {tuple(sorted(g[x] for x in b)) for g in group}
            seen.update(orbit)
            yield b, orbit


def degrees(blocks):
    return Counter(q for b in blocks for k in range(4) for q in subsets(b, k))


def packings(group, base=None):
    # First choose the internal five-sets. Then choose the quadruples
    # that become blocks with point 16, subject to the given five-sets.
    small = [q for i in range(4) for q, _ in orbits(group, i)]
    if base is None:
        size = 5
        lower = [(256, 80, 20, 4)[len(q)] for q in small]
        upper = [(256, 80, 22, 6)[len(q)] for q in small]
        blocked = set()
    else:
        size = 4
        d = degrees(base)
        lower = [(108, 27, max(5, 26-d[q]), max(0, 5-d[q]))[len(q)] for q in small]
        upper = [(108, 27, 27-d[q], 1)[len(q)] for q in small]
        blocked = {q for b in base for q in subsets(b, 4)}

    cover = defaultdict(list)
    choices = []
    weights = []
    for b, orbit in orbits(group, size):
        if b in blocked:
            continue
        faces = [q for z in orbit for q in subsets(z, size-1)]
        if len(set(faces)) != len(faces):
            continue
        d = degrees(orbit)
        values = [d[q] for q in small]
        if any(w > h for w, h in zip(values, upper)):
            continue
        for q in faces:
            cover[q].append(len(choices))
        choices.append(orbit)
        weights.append(values)
    if not choices:
        return

    cols = [[(i, c) for i, c in enumerate(w) if c] for w in weights]
    rows = [sorted([(c, j) for j, c in enumerate(row) if c], reverse=True)
            for row in zip(*weights)]
    ban = [1 << i for i in range(len(choices))]
    for js in cover.values():
        mask = sum(1 << j for j in js)
        for j in js:
            ban[j] |= mask

    def visit(available, selected, counts):
        if counts[0] == lower[0]:
            if all(a >= b for a, b in zip(counts, lower)):
                yield set().union(*(choices[j] for j in selected))
            return
        best = None
        forced = False
        for row, lo, hi, w in zip(rows, lower, upper, counts):
            space, need = hi-w, lo-w
            if not space:
                for _, j in row:
                    available &= ~(1 << j)
                continue
            if need <= 0:
                continue
            total = largest = length = 0
            for c, j in row:
                if available >> j & 1:
                    if c > space:
                        available ^= 1 << j
                        continue
                    if largest == 0:
                        largest, column = c, j
                    total += c
                    length += 1
            if total < need:
                return
            if total-largest < need:
                chosen, forced = column, True
                break
            # Prefer a short row with little room over its lower bound.
            score = (total-need)*30//need + length
            if best is None or score < best:
                best, chosen = score, column

        # A later row may have removed the tentative branching column.
        if available >> chosen & 1:
            new = counts.copy()
            for i, c in cols[chosen]:
                new[i] += c
                if new[i] > upper[i]:
                    break
            else:
                yield from visit(available & ~ban[chosen], selected+[chosen], new)
            available ^= 1 << chosen
        if not forced:
            yield from visit(available, selected, counts)

    yield from visit((1 << len(choices))-1, [], [0]*len(small))


def main():
    counts = [Counter() for _ in range(3)]
    nullities = Counter()
    for i, group in groups():
        c = counts[i]
        c['groups'] += 1
        for base in packings(group):
            c['bases'] += 1
            for star in packings(group, base):
                c['packings'] += 1
                blocks = base | {q+(16,) for q in star}
                p = Restriction(range(17), blocks)
                nullities[len(p.basis)] += 1
                assert next(p.colourings(), None) is None
    assert [c['groups'] for c in counts] == [10, 128, 2]
    assert sum(c['bases'] for c in counts) == 48
    assert sum(c['packings'] for c in counts) == 16
    assert nullities == {19: 4, 21: 4, 23: 4, 25: 4}
    for i, c in enumerate(counts):
        print(f"Kernel order {2**i}: {c['groups']} groups, {c['bases']} bases, "
              f"{c['packings']} packings.")
    print("Leave nullities:", dict(sorted(nullities.items())), "No colourings.")


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Run without -O so all certificate checks are active.")
    main()
