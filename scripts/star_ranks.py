"""Generate nonsplit SQS(20) with at least five exceptional pair deletions."""
from collections import Counter, defaultdict
from functools import lru_cache
from itertools import combinations, permutations, product
from math import comb, factorial

from four_deletions import rank


def bits(w):
    while w:
        yield (w & -w).bit_length() - 1
        w &= w-1


def mask(values):
    return sum(1 << x for x in values)


def parity(w):
    return bin(w).count('1') % 2


def faces(q):
    return [q ^ (1 << x) for x in bits(q)]


def check_tables():
    # The 17-point table and the analogous 16-point test.
    for n, lower in [(17, 140), (16, 107)]:
        survivors = []
        for a in combinations_with_zeros(4, n, 10):
            if a[-1] + a[-2] > 10:
                continue
            one = sum((0, 0, 0, 0, 1, 1, 3, 7)[i] for i in a)
            two = sum(min(comb(i, 2)*(j//2), comb(j, 2)*(i//2))
                      for i, j in combinations(a, 2))
            four = a[0]*a[1]*a[2]
            if one + two + four >= lower:
                survivors.append(a)
        assert survivors == [(4, 4, 4, n-12)]


def combinations_with_zeros(k, total, maximum, first=0):
    if k == 0:
        if total == 0:
            yield ()
        return
    for i in range(first, min(maximum, total//k)+1):
        for rest in combinations_with_zeros(k-1, total-i, maximum, i):
            yield (i,) + rest


V = tuple(range(9))
FULL = mask(V)
PAIRS = list(combinations(V, 2))
INDEX = {e: i for i, e in enumerate(PAIRS)}
ADJACENT = [[j for j, f in enumerate(PAIRS) if e != f and set(e) & set(f)]
            for e in PAIRS]


def complete(k, taken=()):
    """Cover k-subsets of nine points by (k+1)-subsets, skipping taken items."""
    choices = defaultdict(list)
    for b in combinations(V, k+1):
        cover = set(combinations(b, k))
        for t in cover:
            choices[t].append((b, cover))

    def visit(free, result):
        if not free:
            yield result
            return
        for b, cover in choices[min(free)]:
            if cover <= free:
                yield from visit(free-cover, result + [b])

    yield from visit(set(combinations(V, k)) - set(taken), [])


def nine_points():
    """SQS(10) with one point deleted. Verify uniqueness and compute its group."""
    triples = list(complete(2))
    t = set(triples[0])
    extensions = list(complete(3, t))
    q = set(extensions[0])
    assert len(triples) == 840 and len(extensions) == 3

    def preserves(f, edges):
        return all(tuple(sorted(f[i] for i in b)) in edges for b in edges)

    stabilizer = [f for f in permutations(V) if preserves(f, t)]
    group = [f for f in stabilizer if preserves(f, q)]
    assert len(stabilizer)*840 == factorial(9)
    assert len(group)*3 == len(stabilizer)
    assert len(group) == 144

    # Delete one more point u. There is a unique binary split into two fours.
    blocks = sorted(mask(b) for b in q)
    half = []
    for u in V:
        remaining = FULL ^ (1 << u)
        splits = [s for s in range(1, remaining)
                  if (s & remaining) == s
                  and all(not parity(s & b) for b in blocks if b >> u & 1 == 0)]
        a, b = splits
        assert a ^ b == remaining and a in blocks and b in blocks
        half.append(a)
    for i, j in PAIRS:
        common = FULL ^ (1 << i) ^ (1 << j)
        assert (half[i] ^ half[j]) & common not in (0, common)
    return blocks, half, group


def marked_cases(group):
    """Four disjoint pairs, each running from the first nine to the second."""
    label = {}
    for u in permutations(V, 4):
        if u not in label:
            for g in group:
                label[tuple(g[i] for i in u)] = u
    orbits = sorted(set(label.values()))
    assert len(orbits) == 21

    def reorder(u, p):
        return label[tuple(u[i] for i in p)]

    for u, v in product(orbits, repeat=2):
        if (u, v) == min((reorder(u, p), reorder(v, p))
                         for p in permutations(range(4))):
            yield tuple(zip(u, v))


@lru_cache(None)
def matchings(available):
    """Pair all but at most one available vertex. A bit indicates a pair."""
    if available == 0:
        return (0,)
    i = next(bits(available))
    rest = available ^ (1 << i)
    result = list(matchings(rest)) if parity(available) else []
    for j in bits(rest):
        for m in matchings(rest ^ (1 << j)):
            result.append(m | (1 << INDEX[i, j]))
    return tuple(result)


def missed(m):
    used = mask(i for k in bits(m) for i in PAIRS[k])
    assert bin(FULL ^ used).count('1') == 1
    return next(bits(FULL ^ used))


MATCH = matchings(FULL)
MISS = {m: missed(m) for m in MATCH}
assert len(MATCH) == len(MISS) == 945


def propagate(domains):
    """Enforce agreement of rows and columns, and the distinct missed points."""
    changed = True
    while changed:
        changed = False
        for a in range(2):
            for i, choices in enumerate(domains[a]):
                if not choices:
                    return False
                must = may = choices[0]
                for m in choices[1:]:
                    must &= m
                    may |= m
                for j in bits(must | (((1 << 36)-1) ^ may)):
                    value = must >> j & 1
                    old = domains[1-a][j]
                    new = [m for m in old if m >> i & 1 == value]
                    if not new:
                        return False
                    if len(new) < len(old):
                        changed = True
                        domains[1-a][j] = new
                w = MISS[choices[0]]
                if all(MISS[m] == w for m in choices):
                    for j in ADJACENT[i]:
                        old = domains[a][j]
                        new = [m for m in old if MISS[m] != w]
                        if not new:
                            return False
                        if len(new) < len(old):
                            changed = True
                            domains[a][j] = new
    return True


def mixed(marked, half):
    def possible(e, f):
        for u, v in marked:
            if u not in e and v not in f:
                if parity(half[u] & mask(e)) != parity(half[v] & mask(f)):
                    return False
        return True

    cells = [[possible(e, f) for f in PAIRS] for e in PAIRS]

    def domain(row):
        allowed = mask(i for i, ok in enumerate(row) if ok)
        return [m for m in MATCH if not m & ~allowed]

    def visit(d):
        if not propagate(d):
            return
        choice = min(((len(x), a, i) for a in range(2)
                      for i, x in enumerate(d[a]) if len(x) > 1), default=None)
        if choice is None:
            yield [mask(PAIRS[i]) | (mask(PAIRS[j]) << 9)
                   for i, (m,) in enumerate(d[0]) for j in bits(m)]
            return
        _, a, i = choice
        for m in d[a][i]:
            child = [rows[:] for rows in d]
            child[a][i] = [m]
            yield from visit(child)

    yield from visit([list(map(domain, cells)), list(map(domain, zip(*cells)))])


def recover(packing, marked, half):
    """Adjoin 18 and 19 by two-colouring the leave triples on 0 through 17."""
    used = {t for q in packing for t in faces(q)}
    assert len(packing) == 180 and len(used) == 720
    leave = [mask(t) for t in combinations(range(18), 3) if mask(t) not in used]
    by_pair = defaultdict(list)
    for t in leave:
        for e in faces(t):
            by_pair[e].append(t)
    common = [mask(e) for e in combinations(range(18), 2) if mask(e) not in by_pair]
    # These conditions hold for every extendible packing.
    if len(common) != 9 or len({i for e in common for i in bits(e)}) != 18:
        return
    if any(len(v) != 2 for v in by_pair.values()):
        return
    fixed = packing + [e | (3 << 18) for e in common]
    neighbors = defaultdict(set)
    for s, t in by_pair.values():
        if parity(s >> 9) == parity(t >> 9):
            return
        neighbors[s].add(t)
        neighbors[t].add(s)
    components = []
    todo = set(leave)
    while todo:
        comp = [min(todo)]
        todo.remove(comp[0])
        for t in comp:
            for w in neighbors[t] & todo:
                todo.remove(w)
                comp.append(w)
        components.append(comp)

    # After deleting u,v the two new points have opposite bits.
    # Give point 19 bit one. Each half on eight points can be complemented.
    tests = []
    for u, v in marked:
        excluded = (1 << u) | (1 << (9+v))
        masks = [a | (b << 9) | (1 << 19)
                 for a in (half[u], half[u] ^ FULL)
                 for b in (half[v], half[v] ^ FULL)]
        tests.append((excluded, masks))

    def visit(i, blocks, remaining, switched):
        reduced = []
        for e, choices in remaining:
            ok = [s for s in choices if all(q & e or not parity(q & s) for q in blocks)]
            if not ok:
                return
            reduced.append((e, ok))
        if i == len(components):
            if switched:
                yield blocks
            return
        for swap in range(1 if i == 0 else 2):
            extra = [t | (1 << (18 + (parity(t >> 9) ^ swap))) for t in components[i]]
            yield from visit(i+1, blocks + extra, reduced, switched or swap)

    yield from visit(0, fixed, tests, False)


def triangle_count(system):
    family = set(system)
    total = 0
    for e in combinations(range(20), 2):
        p = mask(e)
        adj = [q ^ p for q in system if q & p == p]
        total += sum((a | b) in family for a, b in combinations(adj, 2))
    assert total % 3 == 0
    return total//3


def generate():
    check_tables()
    small, half, group = nine_points()
    pure = small + [q << 9 for q in small]
    cases = list(marked_cases(group))
    assert len(cases) == 26
    counts = Counter()
    for marked in cases:
        for cross in mixed(marked, half):
            counts['18 points'] += 1
            for z in recover(pure + cross, marked, half):
                assert len(z) == 285 and len({t for q in z for t in faces(q)}) == 1140
                assert rank(z) == 19
                assert all(rank(q ^ (1 << i) for q in z if q >> i & 1) == 19
                           for i in range(20))
                pairs = Counter(rank(q for q in z if not q & mask(e))
                                for e in combinations(range(20), 2))
                h = triangle_count(z)
                assert pairs[16] == (10 if h == 1320 else 6)
                counts[h] += 1
                yield h, z
    print('Marked cases:', len(cases), 'counts:', dict(counts))
    assert counts == {'18 points': 17, 1064: 2, 1160: 6, 1224: 6, 1320: 3}


if __name__ == '__main__':
    list(generate())
