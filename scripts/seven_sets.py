"""Small local inequalities used in notes/seven-sets.md."""
from itertools import combinations, product
from math import comb

edges = list(combinations(range(5), 2))
triangles = [tuple(edges.index(edge) for edge in combinations(t, 2))
             for t in combinations(range(5), 3)]


def bad(colours):
    return sum(len({colours[a], colours[b], colours[c]}) == 2
               for a, b, c in triangles)


def main():
    # Normalise the first edge to colour zero.
    assert min(bad((0,) + rest) for rest in product(range(3), repeat=9)
               if any(rest)) == 2
    for u in range(4):
        # If u=3, add back at least six for overlaps.
        n = comb(9, 5) - 35*u + (6 if u == 3 else 0)
        assert 2*n > 15*(15 - 4*u)
    for p in (5, 6, 7):
        # A vertex outside a maximum red clique sees r red, a blue,
        # b green and h missing edges into it.
        choices = [(r, a, b, h) for r in range(p) for h in range(4)
                   for a in range(p+1) for b in [p-r-a-h] if b >= 0]
        if p == 7:
            choices = [c for c in choices if c[0] <= 5]
        cost = min(r*(a+b) + comb(a, 2) + comb(b, 2) + 4*h
                   for r, a, b, h in choices)
        if p == 6:
            assert cost == 4
            assert all(comb(a, 2)+comb(b, 2)+4*h >= 6
                       for r, a, b, h in choices if r == 0)
            assert all(r*(a+b)+comb(a, 2)+comb(b, 2)+4*h >= 8
                       for r, a, b, h in choices if 1 <= r <= 4)
        else:
            assert cost*(9-p) >= 16
        print(f'Clique size {p}, cost at least {cost} per outside vertex')
    # D is a multiple of three.
    d_min = 3*((16*(comb(21, 3) - 21*30) + 20)//21)
    assert d_min == 1602
    print('D >=', d_min, 'and t <=', (47880-d_min)//3)


if __name__ == '__main__':
    main()
