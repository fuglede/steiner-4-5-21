"""Classify the derived quadruple system in notes/klein.md."""

from collections import Counter, defaultdict
from itertools import combinations, product

# Add elements of the Klein group by XOR. Normalize a word up to
# simultaneous translation by setting its first coordinate to zero.
G = range(4)
LABELS = range(5)
SUPPORTS = [tuple(j for j in LABELS if j != i) for i in LABELS]
WORDS = [(0,) + a for a in product(G, repeat=3)]
PAIRS = list(combinations(G, 2))


def encode(a):
    w = 0
    for v in a[1:]:
        w = 4*w + (a[0] ^ v)
    return w


def bits(s):
    while s:
        yield (s & -s).bit_length() - 1
        s &= s-1


def mask(indices):
    result = 0
    for i in indices:
        result |= 1 << i
    return result


def face(a, i):
    return encode(a[:i] + a[i+1:])


def translate(s, v):
    return mask(j ^ v for j in bits(s))


def local_sets():
    """Enumerate sets on a single support which include the zero word."""
    # The 24 items are six pairs of positions times four differences.
    items = [[4*k + (a[i] ^ a[j]) for k, (i, j) in enumerate(PAIRS)]
             for a in WORDS]
    choices = [mask(i for i, row in enumerate(items) if j in row)
               for j in range(24)]
    conflict = [mask(j for j, b in enumerate(WORDS)
                     if any(face(a, k) == face(b, k) for k in G))
                for a in WORDS]

    def visit(selected, available, remaining):
        if not any(remaining):
            assert len(list(bits(selected))) == 8
            yield selected
            return
        k = min((j for j in range(24) if remaining[j]),
                key=lambda j: len(list(bits(available & choices[j]))))
        for i in bits(available & choices[k]):
            # Only try the first new word for item k in increasing order.
            # Later recursion may still choose a second word for k.
            available ^= 1 << i
            allowed = available & ~conflict[i]
            counts = remaining.copy()
            for j in items[i]:
                counts[j] -= 1
                assert counts[j] >= 0
                if not counts[j]:
                    allowed &= ~choices[j]
            yield from visit(selected | (1 << i), allowed, counts)

    yield from visit(1, ((1 << 64)-1) & ~conflict[0],
                     [2 - (j in items[0]) for j in range(24)])


def compatible(local):
    """Match projections of the five supports on their common triples."""
    projection = {s: [mask(face(WORDS[j], k) for j in bits(s)) for k in G]
                  for s in local}
    by_first = defaultdict(list)
    for s, faces in projection.items():
        by_first[faces[0]].append(s)

    def visit(chosen):
        i = len(chosen)
        if i == 5:
            yield tuple(chosen)
            return
        # The support missing i shares a triple with each support
        # missing k < i. Delete position k from the former and i-1
        # from the latter. The two 8-element projections partition 16.
        target = [65535 ^ projection[s][i-1] for s in chosen]
        for s in by_first[target[0]]:
            if projection[s][:i] == target:
                yield from visit(chosen + [s])

    for s in local:
        yield from visit([s])


def relabellings():
    for i in range(4):
        p = list(LABELS)
        p[i], p[i+1] = p[i+1], p[i]
        yield p, G, [0]*5
    for i in (1, 2):
        a = list(G)
        a[i], a[i+1] = a[i+1], a[i]
        yield LABELS, a, [0]*5
    for i in LABELS:
        for j in (1, 2):
            yield LABELS, G, [j if k == i else 0 for k in LABELS]


def orbit(base, local):
    actions = []
    for p, a, shifts in relabellings():
        tables = []
        for support in SUPPORTS:
            order = sorted(G, key=lambda k: p[support[k]])
            word_map = [encode([a[w[k]] ^ shifts[support[k]] for k in order])
                        for w in WORDS]
            tables.append({s: mask(word_map[j] for j in bits(s)) for s in local})
        actions.append((p, tables))
    seen = {base}
    queue = [base]
    for v in queue:
        for p, tables in actions:
            image = [0]*5
            for i, s in enumerate(v):
                image[p[i]] = tables[i][s]
            t = tuple(image)
            if t not in seen:
                seen.add(t)
                queue.append(t)
    return seen


def expand(base):
    """Check all triples in the explicit representative on 20 points."""
    quads = set()
    for d in (1, 2, 3):
        pairs = [(i, i ^ d) for i in range(20) if i < (i ^ d)]
        for x, y in combinations(pairs, 2):
            quads.add(tuple(sorted(x + y)))
    assert len(quads) == 125
    for s, groups in zip(base, SUPPORTS):
        for j in bits(s):
            for d in G:
                quads.add(tuple(4*i + (w ^ d) for i, w in zip(groups, WORDS[j])))
    assert len(quads) == 285
    triples = Counter(t for q in quads for t in combinations(q, 3))
    assert triples == Counter(combinations(range(20), 3))
    return quads


def main():
    anchored = list(local_sets())
    assert len(anchored) == len(set(anchored)) == 72
    local = sorted({translate(s, v) for s in anchored for v in range(64)})
    assert len(local) == 576
    # Each set is a coset of an order-eight translation subgroup.
    for s in local:
        assert sum(translate(s, v) == s for v in range(64)) == 8
    systems = set(compatible(local))
    assert len(systems) == 7680
    base = min(s for s in systems if s[0] & 1)
    assert orbit(base, local) == systems
    expand(base)
    print("72 anchored sets, 576 local sets, 7680 systems, 1 orbit")
    for i, s in enumerate(base):
        print(i, " ".join("".join(map(str, WORDS[j])) for j in bits(s)))


if __name__ == "__main__":
    main()
