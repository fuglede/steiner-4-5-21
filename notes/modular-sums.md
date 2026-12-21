# How often can block sums coincide modulo 21?

Label the points of a putative system bijectively by $\mathbb Z/21$.
For a set $H$ of residues let $N(H)$ count the blocks whose point
labels sum to an element of $H$.

**Theorem.** For every labelling and every $H$ the following bounds
hold. No group action on the blocks is assumed.

| Size of $H$ | Upper bound on $N(H)$ | Blocks outside $H$ at least | Affine classes checked |
|---:|---:|---:|---:|
| 1 | 597 | 600 | 1 |
| 2 | 726 | 471 | 3 |
| 3 | 848 | 349 | 10 |
| 4 | 961 | 236 | 33 |
| 5 | 1,061 | 136 | 94 |
| 6 | 1,139 | 58 | 245 |
| 7 | 1,180 | 17 | 497 |

In particular the blocks must realize at least eight different sums.
Taking all five-sets of one prescribed sum gives a packing with 969
blocks. Indeed a quadruple determines its possible fifth label, and
translation of all points by $b$ shifts the sum by $5b$, so all 21
sums are equally frequent among the $\binom{21}5$ five-sets. Any
construction starting with that packing must discard **at least 372**
of its blocks.

The allowed relabellings $x\mapsto ax+b$ with $a$ a unit act on sums
by $s\mapsto as+5b$. Since 5 is a unit, we may use the entire affine
group on sums. The checker groups the choices of $H$ into orbits by
these maps. It suffices to check a single representative of each orbit.

## The weight argument

Assign integer weights $w_Q$ to all 5,985 quadruples. Write
$W=\sum_Q w_Q$ and let $v(B)$ be the sum of the five weights on
the faces of a five-set $B$. In a solution the sum of $v(B)$ over
its blocks is exactly $W$.

For $2\le |H|\le 7$ let $i$ and $o$ be the maxima of $v(B)$ over
all five-sets having sum inside and outside $H$, respectively.
To prove that at least $r$ blocks have sum outside $H$, it suffices to
give weights such that

$$
 o>i,\qquad W>1197i+(r-1)(o-i).
$$

Indeed each of the 1,197 blocks contributes at most $i$ plus an
allowance of $o-i$ when its sum is outside $H$. This proof works
even for nonnegative fractional block weights covering each quadruple
once, with the final rounding up reserved for the integral case.

## The stronger certificate for one sum

Take $H=\{0\}$. A six-set contains at most one block. A seven-set
contains at most three, because the complementary pairs must be
disjoint. Call these bounds $c(S)$. In addition to $w_Q$ use
nonnegative integer weights $a_S$ on sets of sizes six and seven.
The [explicit weights](../scripts/data/sum_weights.inc) satisfy

$$
 v(B)+\sum_{S\supset B} a_S \ \ge\
 100000\,\mathbf1_{\sum_{x\in B}x=0\pmod{21}}
$$

for every five-set $B$. Summing over the blocks gives

$$
 100000\,N(\{0\}) \le W+\sum_S c(S)a_S=59787789.
$$

The weights were found by linear programming with the variables
grouped by multiplication by units. To read the certificate, encode
a set as the sum of $2^x$ over its members. The 528 quadruple weights
are listed in order of increasing least encoding in each multiplicative
orbit. Each entry $(m,w)$ of the second list adds $w$ to the weight
of each of the 12 unit multiples of the set encoded by $m$, including
repetitions.

## Reproducing the proof

From the repository root run

```sh
c++ -std=c++20 -O3 -march=native -fopenmp scripts/modular_sums.cpp -o /tmp/check-sums
OMP_NUM_THREADS=5 /tmp/check-sums
```

Omit `-fopenmp` for serial execution. The [checker](../scripts/modular_sums.cpp)
expands the first certificate and tests all 20,349 five-sets. For
the other rows it generates weights as follows. Let $A$ be the
quadruple by five-set incidence matrix, and let $d_B$ be 1 for a
sum outside $H$ and 0 otherwise. The fractional problem minimizes
$d^T x$ subject to $x\ge0$ and $Ax=\mathbf1$.

Start with $x_B=1/17$ and two zero vectors $y,g$ on quadruples.
Use the primal-dual iteration

$$
 z=\max(0,x+0.32(A^T y-d)),\qquad
 y\gets y+0.039(\mathbf1-A(2z-x)),\qquad
 x\gets z,\qquad g\gets g+0.03(y-g).
$$

Every 50 steps round $10^{10}g$ to integers and test the weight
inequalities above. Floating point is used only to suggest weights.
The checker requires an integer certificate for every representative,
checks its entries have magnitude at most $10^{12}$, and uses signed
64-bit arithmetic for every comparison in the proof. It stops with
an error if no certificate is found.
