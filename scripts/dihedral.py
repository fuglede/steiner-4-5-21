"""Check the possible restrictions to X for the dihedral action of order 10.

Uses only the Python standard library. The 36 cases here specify internal
blocks only. No global existence or nonexistence conclusion follows.
"""
from collections import Counter
from itertools import combinations, product

star = 20
X = frozenset(range(10)) | {star}
Y = frozenset(range(10, 20))
group = list(product(range(5), (False, True)))


def image(point, shift, reflect):
    if point == star:
        return star
    part, i = divmod(point, 5)
    if reflect:
        i = -i
        if part >= 2:
            part = 5 - part
    return 5 * part + (shift + i) % 5


def orbit(subset):
    return {frozenset(image(v, *g) for v in subset) for g in group}


def subsets(s, n):
    return set(map(frozenset, combinations(s, n)))


def profile(family):
    return Counter(len(orbit(s)) for s in family)


def internal(word):
    blocks = {frozenset(range(5)), frozenset(range(5, 10))}
    fixed = {'A': 0, 'B': 5, '*': star}
    for base, d in product((0, 5), (1, 2)):
        blocks.update(orbit({0, 5, star, base + d, base + 5 - d}))
    for (i, j), letter in zip(product((1, 2), repeat=2), word):
        blocks.update(orbit({i, 5 - i, 5 + j, 10 - j, fixed[letter]}))
    return blocks


def equivalent(word):
    a, b, c, d = word.translate(str.maketrans('AB', 'BA'))
    swapped = a + c + b + d
    return {word, word[::-1], swapped, swapped[::-1]}


def main():
    assert profile(subsets(Y, 4)) == {5: 50, 10: 160}
    assert profile(subsets(Y, 3)) == {10: 120}
    assert profile(subsets(X, 3)) == {5: 65, 10: 100}
    good = set()
    for letters in product('AB', 'AB*', 'AB*', 'AB'):
        word = ''.join(letters)
        blocks = internal(word)
        assert len(blocks) == 42
        assert all(b <= X and len(b) == 5 for b in blocks)
        covered = Counter(q for b in blocks for q in subsets(b, 4))
        if max(covered.values()) > 1:
            continue
        leave = subsets(X, 4) - covered.keys()
        assert profile(leave) == {10: 120}
        good.add(word)
    assert len(good) == 28
    assert all(equivalent(word) <= good for word in good)
    reps = sorted({min(equivalent(word)) for word in good})
    assert len(reps) == 9
    print('28 packings, 9 representatives')
    print('word   orbit  degrees (*, A_0, B_0)')
    for word in reps:
        blocks = internal(word)
        degrees = [sum(x in b for b in blocks) for x in (star, 0, 5)]
        print(word, '   ', len(equivalent(word)), '   ', *degrees)


if __name__ == '__main__':
    main()
