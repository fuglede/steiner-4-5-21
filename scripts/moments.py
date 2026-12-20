"""Exact binomial-moment checks for notes/moments.md, using integer arithmetic."""
from math import comb

N = 1197
replication = (1197, 285, 57, 9, 1)
pair_counts = (256, 540, 320, 80)
# A[j-7] is the constant term of the number of triples with union size j.
A = (0, 526680, 6910680, 34042680, 78491280, 93509640,
     55289430, 14986440, 1372560)


def moments(k, t):
    """Sums over k-sets of binom(b(S),r) for r in 0..3, given a_7=t."""
    m0 = comb(21, k)
    m1 = N * comb(16, 21-k)
    ordered = N * sum(n * comb(11+i, 21-k) for i, n in enumerate(pair_counts))
    assert ordered % 2 == 0
    m2 = ordered // 2
    m3 = sum(n * comb(21-j, 21-k) for j, n in enumerate(A, 7))
    m3 += t * ((comb(6, k-7) if k >= 7 else 0) - (comb(6, k-8) if k >= 8 else 0))
    return m0, m1, m2, m3


def cubic(m, roots):
    """Sum a monic cubic by its forward differences at zero."""
    a, b, c = roots
    diff = [(i-a)*(i-b)*(i-c) for i in range(4)]
    value = 0
    for moment in m:
        value += diff[0] * moment
        diff = [u-v for u, v in zip(diff[1:], diff)]
    return value


def check():
    for k in range(5):
        # Count k-subsets of a fixed block in all other blocks.
        assert sum(comb(i, k)*n for i, n in enumerate(pair_counts)) == (
            comb(5, k)*(replication[k]-1))
    for t in (0, 15960):
        for k in range(11):
            p = sum((-1)**i * comb(k, i) * r for i, r in enumerate(replication))
            m0, m1, m2, m3 = moments(k, t)
            assert m3 + moments(21-k, t)[3] == (
                comb(p, 3)*m0 - comb(p-1, 2)*m1 + (p-2)*m2)
        assert moments(7, t)[2:] == (47880, t)
        m = moments(10, t)
        assert m == (352716, 5228496, 36398376, 158051880 + 5*t)
        low = cubic(m, (14, 16, 17))
        high = cubic(m, (13, 14, 16))
        assert low == -683088 + 30*t
        assert high == 31920 + 30*t
        assert low < 0 < high
        print(f't={t}: low cubic sum {low}, high cubic sum {high}')


if __name__ == '__main__':
    check()
