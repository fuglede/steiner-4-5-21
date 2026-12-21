"""Check the two generalized dihedral actions on 18 surviving points."""

from collections import Counter, defaultdict
from itertools import combinations as subsets, product

from three_deletions import colourings, kernel


def check(cyclic):
    points = range(18)
    group = range(9)
    matching = {(i, i+9) for i in group}

    def add(i, j):
        if cyclic:
            return (i+j) % 9
        return (i+j) % 3 + 3*((i//3+j//3) % 3)

    def negate(i):
        if cyclic:
            return (-i) % 9
        return (-i) % 3 + 3*((-(i//3)) % 3)

    def move(block, shift, reflect=False):
        def f(x):
            z = x % 9
            return 9*(x//9) + add(shift, negate(z) if reflect else z)
        return tuple(sorted(map(f, block)))

    def orbit(block):
        return {move(block, k, r) for k in group for r in (False, True)}

    # For each transposition e of inversion at zero, exactly one of
    # e+0 and e+9 is terminal. Include all translates of that choice.
    choices = []
    for side in (0, 9):
        for i in group:
            if i >= negate(i):
                continue
            e = (side+i, side+negate(i))
            pair = [orbit(e+(x,)) for x in (0, 9)]
            choices.append([o for o in pair if len(o)==9])
    assert len(choices)==8
    short = [set().union(*parts) for parts in product(*choices)]
    assert all(len(s)==72 for s in short)
    free = []
    for t in subsets(points, 3):
        if any(e in matching for e in subsets(t, 2)):
            continue
        o = orbit(t)
        if t==min(o) and len(o)==18:
            free.append(o)

    # Meet on the degrees of the 12 pair orbits outside the matching.
    edges = [e for e in subsets(points, 2) if e not in matching and e==min(orbit(e))]
    assert len(edges)==12

    def profile(family):
        d = Counter(e for t in family for e in subsets(t, 2))
        return tuple(d[e] for e in edges)

    targets = defaultdict(list)
    for s in short:
        targets[tuple(3-x for x in profile(s))].append(s)
    profiles = list(map(profile, free))
    nullities = Counter()
    for indices in subsets(range(len(free)), 4):
        key = tuple(map(sum, zip(*(profiles[i] for i in indices))))
        for s in targets.get(key, ()):
            terminals = sorted(s.union(*(free[i] for i in indices)))
            assert len(terminals)==144
            rows = defaultdict(list)
            forced = defaultdict(list)
            for i, t in enumerate(terminals):
                for e in subsets(t, 2):
                    rows[e].append(i)
                if t in s:
                    centers = [x for x in group if move(t, add(x, x), True)==t]
                    assert len(centers)==1
                    x = centers[0]
                    q = tuple(sorted(set(t) | {x, x+9}))
                    assert len(q)==4
                    for u in subsets(q, 3):
                        forced[u].append(i)

            assert len(rows)==144 and all(len(r)==3 for r in rows.values())
            assert matching.isdisjoint(rows)
            assert all(len(forced.get(t, ()))<=1 for t in terminals)
            assert all(len(r) in (1, 3) for r in forced.values())
            extra = [r for r in forced.values() if len(r)==3]
            assert len(extra)==(6 if cyclic else 24)
            basis = kernel(list(rows.values())+extra, len(terminals))
            nullities[len(basis)] += 1
            assert next(colourings(basis, len(terminals)), None) is None
    if cyclic:
        assert (len(short), len(free))==(64, 30)
        assert nullities=={13: 48, 15: 54, 16: 12, 21: 30}
    else:
        assert (len(short), len(free))==(1, 32)
        assert nullities=={6: 24}
    name = "C9" if cyclic else "C3 x C3"
    print(f"{name}: {sum(nullities.values())} terminal families, "
          f"nullities {dict(sorted(nullities.items()))}. No colourings.")


if __name__=="__main__":
    if not __debug__:
        raise SystemExit("Run without -O so all certificate checks are active.")
    for case in (False, True):
        check(case)
