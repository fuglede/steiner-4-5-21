"""Flag permutation signs and small examples for notes/star-signs.md."""
from collections import defaultdict
from functools import lru_cache
from itertools import combinations as choose
from math import comb


def parity(items):
    """Bit giving the sign of the permutation to sorted order."""
    position = {x: i for i, x in enumerate(sorted(items))}
    assert len(position) == len(items)
    image = [position[x] for x in items]
    result = 0
    for i in range(len(items)):
        if image[i] < 0:
            continue
        result ^= 1
        j = i
        while image[j] >= 0:
            result ^= 1
            image[j], j = -1, image[j]
    return result


@lru_cache(None)
def flag_bit(n, t):
    if not t or t > n:
        return 0
    return (flag_bit(n-1, t) + flag_bit(n-1, t-1)
            + (n-1)*comb(comb(n-1, t-1), 2)) % 2


def check_flags(n, t):
    flags = [(tuple(sorted(f+(x,))), f) for f in choose(range(n), t-1)
             for x in range(n) if x not in f]
    assert parity(flags) == flag_bit(n, t)
    return flag_bit(n, t)


def signs(quads):
    triples = [t for q in quads for t in choose(q, 3)]
    assert sorted(triples) == list(choose(range(20), 3))
    matchings = defaultdict(list)
    for q in quads:
        for e in choose(q, 2):
            matchings[e].append(tuple(x for x in q if x not in e))
    assert len(matchings) == 190
    local = [0]*20
    bit = 0
    for (x, y), matching in matchings.items():
        p = parity([i for pair in matching for i in pair])
        bit ^= p
        local[x] ^= p
        local[y] ^= p
    assert not any(local)  # 20 instances of the order-19 identity
    assert bit == parity(triples)
    return bit


def orbits(k):
    # Four five-cycles. A reflection negates each coordinate and
    # exchanges the last two cycles.
    group = []
    for sign in [1, -1]:
        for shift in range(5):
            g = []
            for i in range(20):
                a, b = divmod(i, 5)
                if sign == -1 and a >= 2:
                    a = 5-a
                g.append(5*a + (sign*b+shift) % 5)
            group.append(g)
    seen = set()
    for q in choose(range(20), k):
        if q not in seen:
            orbit = sorted({tuple(sorted(g[x] for x in q)) for g in group})
            seen.update(orbit)
            yield orbit


def bits(m):
    while m:
        yield (m & -m).bit_length()-1
        m &= m-1


def examples():
    tris = list(orbits(3))
    index = {x: i for i, orbit in enumerate(tris) for x in orbit}
    by_triple = [0]*len(tris)
    columns, rows = [], []
    for orbit in orbits(4):
        covered = [t for q in orbit for t in choose(q, 3)]
        if len(set(covered)) < len(covered):
            continue
        hit = {index[t] for t in covered}
        for j in hit:
            by_triple[j] |= 1 << len(rows)
        rows.append(orbit)
        columns.append(sum(1 << j for j in hit))
    conflict = [sum(1 << j for j, d in enumerate(columns) if c & d)
                for c in columns]
    assert len(tris) == 123 and len(rows) == 370

    def visit(available, remaining, chosen):
        if not remaining:
            yield chosen
            return
        choices = min((available & by_triple[i] for i in bits(remaining)),
                      key=lambda m: bin(m).count("1"))
        for i in bits(choices):
            yield from visit(available & ~conflict[i], remaining ^ columns[i],
                             chosen + rows[i])

    yield from visit((1 << len(rows))-1, (1 << len(tris))-1, [])


def main():
    for t, n, b in [(2, 19, 57), (3, 20, 285), (4, 21, 1197)]:
        a, c = check_flags(n, t), check_flags(t+1, t)
        assert b == comb(n, t)//(t+1) and (a+b*c) % 2 == 0
        print(f"t = {t}, flag bits {a} and {c}")
    found = set()
    for i, quads in enumerate(examples(), 1):
        bit = signs(quads)
        if bit not in found:
            print(f"Example {i} has sign {(-1)**bit:+d}")
            found.add(bit)
        if len(found) == 2:
            break
    assert len(found) == 2


if __name__ == "__main__":
    main()
