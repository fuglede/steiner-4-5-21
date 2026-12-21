"""Parity of the transversal coverage equations for cyclic orders 2 and 4."""
from collections import Counter
from itertools import combinations


# Point 4*i+t is at position t of cycle i. The two opposite points
# t and t+2 form one pair, with pair index 2*i + (t mod 2).
def pair(x):
    return 2*(x//4) + x % 2


def turn(x, k):
    return 4*(x//4) + (x+k) % 4


def transversal(x):
    return len(set(map(pair, x))) == len(x)


def image(x, k):
    return tuple(sorted(turn(i, k) for i in x))


def representatives(k, r):
    """Transversal k-sets, up to steps of r (r = 1 or 2)."""
    return [x for x in combinations(range(20), k) if transversal(x)
            and all(x < image(x, a) for a in range(r, 4, r))]


def faces(x):
    return combinations(x, len(x)-1)


def alternating(x):
    bits = [(i//2) % 2 for i in sorted(x, key=pair)]
    return int(all(a != b for a, b in zip(bits, bits[1:])))


def positions(x):
    """Order by cycle and, for two neighbours, in the forward direction."""
    result = []
    for i in range(5):
        seq = [j % 4 for j in x if j//4 == i]
        if len(seq) == 2 and (seq[1]-seq[0]) % 4 != 1:
            seq.reverse()
        result.extend(seq)
    return result


def carry(a, b, c):
    return int((b-a) % 4 + (c-b) % 4 >= 4)


def weight(x):
    a, b, c, d = positions(x)
    return ((b-a) % 2)*carry(b, c, d)


def helper(x):
    a, b, c = positions(x)
    return (a % 2)*carry(a, b, c)


def rank(columns):
    pivots = {}
    for c in columns:
        while c:
            j = c.bit_length()-1
            if j not in pivots:
                pivots[j] = c
                break
            c ^= pivots[j]
    return len(pivots)


def boundary(reps, k, r):
    index = {image(x, s): i for i, x in enumerate(reps[k-1])
             for s in range(0, 4, r)}
    result = []
    for x in reps[k]:
        f = {index[y] for y in faces(x)}
        assert len(f) == k
        result.append(sum(1 << i for i in f))
    return result


def check(r):
    reps = {k: representatives(k, r) for k in range(3, 6)}
    a, b = [boundary(reps, k, r) for k in (4, 5)]
    w = alternating if r == 2 else weight
    for x in reps[4]:
        assert w(x) == w(image(x, r))
        if r == 1:
            assert w(x) == sum(map(helper, faces(x))) % 2
    assert all(sum(map(w, faces(x))) % 2 == 0 for x in reps[5])
    assert sum(map(w, reps[4])) == (210 if r == 2 else 170)
    regular, following = rank(a), rank(b)
    # Append a row that evaluates the parity on 4-sets.
    augmented = rank(c | (w(x) << len(reps[3])) for c, x in zip(a, reps[4]))
    dims = [len(reps[k]) for k in (3, 4, 5)]
    print('order', 4//r, 'dimensions', dims,
          'ranks', regular, following, 'augmented', augmented)
    assert augmented == regular+1 == len(a)-following
    if r == 2:
        for i in range(10):
            # For each 3-set compare insertion of either bit at i
            # with the alternating test on the 3-set itself.
            for x in reps[3]:
                if i in map(pair, x):
                    continue
                total = sum(alternating(x+(z,)) for z in range(20) if pair(z) == i)
                correction = sum(alternating(e) for e in combinations(x, 2)
                                 if all(pair(v) < i for v in e)
                                 or all(pair(v) > i for v in e))
                assert (total+correction) % 2 == alternating(x)
    else:
        vals = [sum(helper(x) for x in representatives(3, 2)
                    if 2*i in map(pair, x)) for i in range(5)]
        assert vals == [4, 16, 22, 22, 16]
        print('contributions from opposite pairs', vals)
    return reps


def example(reps):
    """Make an order-four star containing a switch on the first two cycles."""
    index = {image(x, s): i for i, x in enumerate(reps[3]) for s in range(4)}
    # For finding an example only, interchange the first two cycles,
    # and simultaneously interchange the next two.
    aux = {0: 1, 1: 0, 2: 3, 3: 2, 4: 4}
    options = []
    for x in reps[4]:
        y = tuple(sorted(4*aux[j//4]+j % 4 for j in x))
        y = min(image(y, s) for s in range(4))
        if x > y:
            continue
        quads = sorted({x, y})
        triples = [index[t] for q in quads for t in faces(q)]
        if len(triples) == len(set(triples)):
            options.append((quads, set(triples)))
    rows = [set() for _ in reps[3]]
    for j, (_, ts) in enumerate(options):
        for t in ts:
            rows[t].add(j)
    conflicts = [set().union(*(rows[t] for t in ts)) for _, ts in options]

    def cover(todo, available, quads):
        if not todo:
            return quads
        i = min(sorted(todo), key=lambda t: len(available & rows[t]))
        for j in sorted(available & rows[i]):
            qs, ts = options[j]
            result = cover(todo-ts, available-conflicts[j], quads+qs)
            if result is not None:
                return result
        return None

    local = [q for q in reps[4] if max(q) < 8]
    forced = [q for q in local if sum(i//2 for i in q) % 2 == 0]
    assert len(forced) == 2
    first = set(range(len(rows)))
    allowed = set(range(len(options)))
    for q in forced:
        for t in faces(q):
            first.remove(index[t])
            allowed -= rows[index[t]]
    remainder = cover(first, allowed, [])
    assert remainder is not None
    tests = []
    for bit in (0, 1):
        chosen = remainder + [q for q in local if sum(i//2 for i in q) % 2 == bit]
        assert len(chosen) == 60
        quads = {image(q, s) for q in chosen for s in range(4)}
        pairs = [(x, turn(x, 2)) for x in range(20) if x < turn(x, 2)]
        quads.update(tuple(sorted(a+b)) for a, b in combinations(pairs, 2))
        assert len(quads) == 285
        assert Counter(t for q in quads for t in faces(q)) == Counter(
            combinations(range(20), 3))
        tests.append(sum(map(weight, chosen)))
    assert sum(tests) % 2 == 1
    print('two verified stars, parity test totals', tests)


if __name__ == '__main__':
    check(2)
    example(check(1))
