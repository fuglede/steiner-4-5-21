# Equal block sums on seventeen points force equal labels

**Theorem.** Take any 17 points $U$ of an $S(4,5,21)$. Label them by
elements of any abelian group, allowing repetitions. If every block
contained in $U$ has the same sum of labels, all 17 labels are equal.

Equivalently, the integer span of differences of internal block
vectors is the full lattice of integer vectors on $U$ with coordinate
sum zero. In particular the internal block vectors themselves span
**all** integer vectors with coordinate sum divisible by five. These
conclusions also hold on every larger subset, by applying the theorem
to its 17-subsets.

Indeed, write $L$ for the sum-zero lattice and $D$ for the span of
block differences. If $L/D$ is nonzero it has a quotient of prime
order, since it is finitely generated. In that quotient use the
images of $e_i-e_0$ as labels, with $0$ any reference point. They
are nonconstant because the differences generate $L$, and all block
sums agree. Conversely $D=L$ forces equality of the labels in every
abelian group. Adjoining one block vector gives the second lattice
claim. Thus it suffices to rule out nonconstant labellings in each
prime field.

## Local restrictions

The [degree counts after four deletions](four-deletions.md) give
364 internal blocks. Write $z$ for the point completing the four
deleted points. The internal degrees satisfy

| Size | Degree |
|---:|---|
| 1 | 107, except 108 at $z$ |
| 2 | 26 or 27, always 27 through $z$ |
| 3 | 5, 6 or 7 |
| 4 | 0 or 1 |

A pair through $z$ cannot be completed by three deleted points,
since their union with $z$ is already covered. The upper bound on
triple degree follows by pairing the remaining 14 points.

Let $c$ be the common sum in $\mathbb F_p$, $a$ the label of $z$,
and $S$ the sum of all 17 labels. Summing over all blocks, and then
over the blocks through $z$, gives
$$
   364c=107S+a,\qquad 108c=81a+27S.
$$
For $p>3$ these equations give $S=17a$ and $c=5a$. In fact after
subtracting $a$ from every label we have $S'=4c'$ and $64c'=0$.

For every triple of points of sum $u$, there are at least five
disjoint pairs of sum $c-u$ outside the triple. Even if we allow
all 17 points in the pairs, this gives a useful bound. Let
$m_1,\ldots,m_r$ be the positive label multiplicities. The sum of
the maximum matching sizes over all possible pair sums is
$$
   K=\sum_{i<j}\min(m_i,m_j)+\sum_i\lfloor m_i/2\rfloor.
$$
For a specified sum, each label has a unique possible partner label.
The contributions are therefore disjoint. In particular there are at
most $K/5$ different sums of triples of distinct points.

## Bounding the prime

Let $s,t$ count the labels of multiplicity at least two and at least
three respectively. The number of triple sums is at least
$\min(p,w)$, where $w$ is the maximum of the applicable entries below.

| Condition | Entry | Choice of the three labels |
|---|---:|---|
| $r\ge3$ | $3r-8$ | Three distinct labels |
| $r\ge2,\ s\ge1$ | $2r+s-4$ | Two distinct labels, then one of multiplicity at least two |
| $t\ge1$ | $r+s+t-2$ | One each from the three nested sets of labels |

Here is a polynomial proof of all three bounds. Let $A_1,A_2,A_3$
be the sets used for the choices and require the first $k$ labels
to be distinct, for $k=3,2,1$ respectively. The first $k$ sets
coincide. Each allowed selection can be made on distinct points.
If the sum set $H$ had size $h$ below the claimed bound, then
$$
   F=\prod_{v\in H}(X_1+X_2+X_3-v)
       \prod_{1\le i<j\le k}(X_j-X_i)
$$
would vanish on the product of the three sets. Choose exponents
$0\le d_i<|A_i|$ summing to $h+\binom k2$, strictly increasing on
the first $k$ positions. Such totals run from $\binom k2$ through
$\sum_i(|A_i|-1)-\binom k2$, with no gaps. Starting at the minimum,
increase the first $k$ entries from right to left to their maxima,
then the remaining entries.

The coefficient of $\prod_i X_i^{d_i}$ is
$$
   \frac{h!}{\prod_i d_i!} \prod_{1\le i<j\le k}(d_j-d_i)\ne0.
$$
Expanding the Vandermonde determinant gives this formula, since after
factoring out the factorials the new determinant uses the monic falling
factorials of degrees $0,\ldots,k-1$. All factorial arguments are
below $p$. On the other hand, take $d_i+1$ points of each $A_i$.
The product of the three univariate Lagrange coefficient formulas
recovers this coefficient from values on that grid. Indeed any other
monomial of at most the same total degree is below $d_i$ in some
coordinate, where the corresponding formula kills it. This contradicts
vanishing on the grid.

For all **296** partitions of 17 into at least two parts the integer
check gives $5w>K$. Hence $5p\le K\le136$ and **$p\le 27$**.

## Finite check

Run [constant_sums.py](../scripts/constant_sums.py) from the project root.

~~~sh
python3 scripts/constant_sums.py
~~~

For each prime take the partitions with $r\le p$ and $K\ge5p$.
By an affine change of labels place two largest parts at 0 and 1.
For the remaining parts, choose distinct labels in groups of equal
multiplicity. For each resulting histogram the checker takes every
choice of $(a,c)$ consistent with the two degree equations. It then
deletes every possible triple of labels in turn and tests whether
at least five disjoint pairs of the required sum remain.

| Prime | Histograms | Including choices of $(a,c)$ | Passing all triples |
|---:|---:|---:|---:|
| 2 | 7 | 14 | 3 |
| 3 | 20 | 58 | 4 |
| 5 | 159 | 145 | 0 |
| 7 | 942 | 835 | 0 |
| 11 | 8,227 | 6,981 | 0 |
| 13 | 40,747 | 32,688 | 0 |
| 17 | 81,671 | 63,238 | 17 |
| 19 | 79,832 | 59,076 | 0 |
| 23 | 170,544 | 121,000 | 0 |

For $p=2,3$ the checker uses one integer variable $x_b$ for the
number of blocks of each label multiplicity vector $b$ with the
required sum. For a vector $q$ of size at most four, the degree sum
over all subsets with those multiplicities is
$$
     \sum_b x_b\prod_j\binom{b_j}{q_j}.
$$
Bound this sum by the degree table, taking account of the number of
subsets containing $z$. Each variable starts between 0 and 364. Each
row tightens a variable's interval by putting all other variables
at their current extremes. If necessary the checker bisects an
interval and tests both halves. None of the seven systems is feasible.

For $p=17$ every surviving histogram has all labels distinct.
The 364 blocks then have to be the entire prescribed-sum packing.
The [binary rank test on the leave](four-deletions.md) rules it out.
The script reruns that check as its final step.
